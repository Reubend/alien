% [Alien pure view (erlang) | 213 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_lv_u8_idx_off/4, xa_air_opt_lv_u8_loadx_off/4, xa_air_opt_lv_u8_zext_off/5, xa_air_opt_lv_s8_term/5, xa_air_opt_lv_match_u8_mul/6, xa_air_opt_lv_u8_chk_off/10, xa_air_opt_lv_u8_chk_term/9, xa_air_opt_lv_emit_u8_sdot/5, xa_air_opt_lv_u8_sdot_body/10, xa_air_opt_lv_u8_sdot_exit/5, xa_air_opt_gvn_store_only_p/2, xa_air_opt_gvn_on_barrier/5, xa_air_opt_l_idx_disp_fn/1, xa_air_opt_l_ovf_cse_fn/1, xa_air_opt_l_fabs_fn/1, xa_air_opt_l_ubnd_fuse_fn/1, xa_air_opt_l_lut_bce_fn/1, xa_air_opt_l_o2_pre/1, xa_air_opt_l_o2_post/1, xa_air_opt_h_mv_attach_literals/2, xa_air_opt_h_mv_stamp_fns/1, xa_air_opt_h_mv_map_of/2, xa_air_opt_h_mv_seed_loop/3, xa_air_opt_h_mv_seed_fm/6, xa_word_loop_unroll_factor/6, xa_word_l_bce_sar_fn/1, xa_word_loop_strip_range_params/2, xa_word_loop_post_opt/1, xa_word_loop_post_selftest/0, xa_air_opt_h_inline_build_data_kinds/2, xa_air_opt_h_mv_stamp_fns_dk/2, xa_air_s3_inst_uw/4, xa_air_s3_fits60_p/4, xa_air_s3_try_rw/4, xa_air_opt_sar3_cancel_fn/1, xa_air_opt_lv_mmt_i32_sel/5, xa_air_opt_lv_mmt_i32_dm/5, xa_air_opt_lv_mv_cache_map/3, xa_air_opt_lv_unbox_f64_fn/2, xa_air_opt_lv_fr_sum_invs/7, xa_air_opt_lv_fr_chk_lds/10, xa_air_opt_lv_fr_bcast/7, xa_air_opt_lv_match_beq_sel/5]).

%% Matches an `i8` load index as unit-stride `(cons 'zero nil)` or offset `(cons 'tag off)` / `(cons 'raw off)`.
xa_air_opt_lv_u8_idx_off(Idx, Lp, Iv, Fx) ->
    Pn = al_at(Iv, 1),
    Pval = al_at(Iv, 2),
    Op = xa_air_opt_loop_def_op(Idx, Fx),
    Args = xa_air_opt_loop_def_args(Idx, Fx),
    case al_truthy(xa_air_opt_loop_u_p(Idx, Pn, Pval, Fx)) of
        true -> [zero];
        false -> case (al_truthy(Pval) andalso
            (Op =:= "l.sar") andalso
            (xa_list_len(Args) =:= 2) andalso
            (xa_air_opt_loop_imm(al_nth(1, Args)) =:= 3) andalso
            (xa_air_opt_loop_def_op(al_nth(0, Args), Fx) =:= "l.add")) of
            true -> Aa = xa_air_opt_loop_def_args(al_nth(0, Args), Fx),
            case (al_truthy(xa_air_opt_loop_x_p(al_nth(0, Aa), Pn, true, Fx)) andalso
                al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(1, Aa), Lp, Fx))) of
                true -> al_cons(tag, al_nth(1, Aa));
                false -> case (al_truthy(xa_air_opt_loop_x_p(al_nth(1, Aa), Pn, true, Fx)) andalso
                    al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(0, Aa), Lp, Fx))) of
                    true -> al_cons(tag, al_nth(0, Aa));
                    false -> nil
                end
            end;
            false -> case ((Op =:= "l.add") andalso (xa_list_len(Args) =:= 2)) of
                true -> case (al_truthy(xa_air_opt_loop_u_p(al_nth(0, Args), Pn, Pval, Fx)) andalso
                    al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(1, Args), Lp, Fx))) of
                    true -> al_cons(raw, al_nth(1, Args));
                    false -> case (al_truthy(xa_air_opt_loop_u_p(al_nth(1, Args), Pn, Pval, Fx)) andalso
                        al_truthy(xa_air_opt_loop_inv_i64_p(al_nth(0, Args), Lp, Fx))) of
                        true -> al_cons(raw, al_nth(0, Args));
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Matches `(l.loadx (type i8) base idx 1 11)` from invariant `u8-vec` with unit-stride or offset index.
xa_air_opt_lv_u8_loadx_off(A, Lp, Iv, Fx) ->
    Ins = case al_truthy(xa_air_opt_licm_var_p(A)) of
        true -> xa_air_opt_loop_def(al_nth(1, A), Fx);
        false -> nil
    end,
    Args = case ((not (Ins =:= nil orelse Ins =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.loadx")) of
        true -> xa_air_inst_args(Ins);
        false -> nil
    end,
    Io = case ((xa_list_len(Args) =:= 5) andalso
        al_pairp(al_nth(0, Args)) andalso
        (al_car(al_nth(0, Args)) =:= 'imm-type') andalso
        (al_str(al_nth(1, al_nth(0, Args))) =:= "i8") andalso
        (xa_air_opt_loop_imm(al_nth(3, Args)) =:= 1) andalso
        (xa_air_opt_loop_imm(al_nth(4, Args)) =:= 11) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(1, Args))) andalso
        al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, al_nth(1, Args)), al_at(Fx, 2)), "u8-vec")) andalso
        al_truthy(xa_air_opt_loop_inv_p(al_nth(1, Args), Lp, Fx))) of
        true -> xa_air_opt_lv_u8_idx_off(al_nth(2, Args), Lp, Iv, Fx);
        false -> nil
    end,
    case (Io =:= nil orelse Io =:= []) of
        true -> nil;
        false -> al_cons(al_nth(1, Args), Io)
    end.

%% Matches `(l.zext i64 ld)` (untagged) or `(l.shl (l.zext i64 ld) 3)` (tagged) over `u8-vec`: `(base . off)` or nil.
xa_air_opt_lv_u8_zext_off(A, TagP, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Args = xa_air_opt_loop_def_args(A, Fx),
    Z = case (not al_truthy(TagP)) of
        true -> A;
        false -> case ((Op =:= "l.shl") andalso
            (xa_list_len(Args) =:= 2) andalso
            (xa_air_opt_loop_imm(al_nth(1, Args)) =:= 3)) of
            true -> al_nth(0, Args);
            false -> nil
        end
    end,
    Za = case ((not (Z =:= nil orelse Z =:= [])) andalso (xa_air_opt_loop_def_op(Z, Fx) =:= "l.zext")) of
        true -> xa_air_opt_loop_def_args(Z, Fx);
        false -> nil
    end,
    case ((is_list(Za) andalso Za =/= []) andalso (xa_list_len(Za) =:= 2)) of
        true -> xa_air_opt_lv_u8_loadx_off(al_nth(1, Za), Lp, Iv, Fx);
        false -> nil
    end.

%% Matches a signed byte `s8` or masked u7 (`b & m`, `0 <= m <= 127`) `u8-vec` operand: `(list kind base off mask)`.
xa_air_opt_lv_s8_term(A, TagP, Lp, Iv, Fx) ->
    Op = xa_air_opt_loop_def_op(A, Fx),
    Args = xa_air_opt_loop_def_args(A, Fx),
    Bias = case al_truthy(TagP) of
        true -> 1024;
        false -> 128
    end,
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_nth(0, Args);
        false -> nil
    end,
    A1 = case (xa_list_len(Args) >= 2) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    K1 = case (A1 =:= nil orelse A1 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_imm(A1)
    end,
    case ((not al_truthy(TagP)) andalso (Op =:= "l.sar") andalso (K1 =:= 3)) of
        true -> xa_air_opt_lv_s8_term(A0, true, Lp, Iv, Fx);
        false -> case (al_truthy(TagP) andalso (Op =:= "l.shl") andalso (K1 =:= 3)) of
            true -> xa_air_opt_lv_s8_term(A0, nil, Lp, Iv, Fx);
            false -> case ((Op =:= "l.sub") andalso (K1 =:= Bias) andalso (xa_air_opt_loop_def_op(A0, Fx) =:= "l.xor")) of
                true -> Xa = xa_air_opt_loop_def_args(A0, Fx),
                Y = case (xa_air_opt_loop_imm(al_nth(1, Xa)) =:= Bias) of
                    true -> al_nth(0, Xa);
                    false -> case (xa_air_opt_loop_imm(al_nth(0, Xa)) =:= Bias) of
                        true -> al_nth(1, Xa);
                        false -> nil
                    end
                end,
                Ld = case (Y =:= nil orelse Y =:= []) of
                    true -> nil;
                    false -> xa_air_opt_lv_u8_zext_off(Y, TagP, Lp, Iv, Fx)
                end,
                case (Ld =:= nil orelse Ld =:= []) of
                    true -> nil;
                    false -> [s8, al_car(Ld), al_cdr(Ld), nil]
                end;
                false -> case ((not al_truthy(TagP)) andalso (Op =:= "l.sext") andalso (xa_list_len(Args) =:= 2)) of
                    true -> Ld_1 = xa_air_opt_lv_u8_loadx_off(A1, Lp, Iv, Fx),
                    case (Ld_1 =:= nil orelse Ld_1 =:= []) of
                        true -> nil;
                        false -> [s8, al_car(Ld_1), al_cdr(Ld_1), nil]
                    end;
                    false -> case ((not al_truthy(TagP)) andalso
                        (Op =:= "l.sar") andalso
                        (K1 =:= 56) andalso
                        (xa_air_opt_loop_def_op(A0, Fx) =:= "l.shl") andalso
                        (xa_air_opt_loop_imm(al_nth(1, xa_air_opt_loop_def_args(A0, Fx))) =:= 56)) of
                        true -> Ld_2 = xa_air_opt_lv_u8_zext_off(al_nth(0, xa_air_opt_loop_def_args(A0, Fx)), nil, Lp, Iv, Fx),
                        case (Ld_2 =:= nil orelse Ld_2 =:= []) of
                            true -> nil;
                            false -> [s8, al_car(Ld_2), al_cdr(Ld_2), nil]
                        end;
                        false -> case ((Op =:= "l.and") andalso (xa_list_len(Args) =:= 2)) of
                            true -> K = case is_number(K1) of
                                true -> K1;
                                false -> xa_air_opt_loop_imm(A0)
                            end,
                            Y_1 = case is_number(K1) of
                                true -> A0;
                                false -> A1
                            end,
                            M = case (not is_number(K)) of
                                true -> -1;
                                false -> case al_truthy(TagP) of
                                    true -> case ((K band 7) =:= 0) of
                                        true -> (K bsr 3);
                                        false -> -1
                                    end;
                                    false -> K
                                end
                            end,
                            Ld_3 = case ((M >= 0) andalso (M =< 127)) of
                                true -> xa_air_opt_lv_u8_zext_off(Y_1, TagP, Lp, Iv, Fx);
                                false -> nil
                            end,
                            case (Ld_3 =:= nil orelse Ld_3 =:= []) of
                                true -> nil;
                                false -> [mask, al_car(Ld_3), al_cdr(Ld_3), M]
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Matches `l.mul` operands `ma` of a Family-4 dot loop as signed-byte / masked-u7 `v.sdot` terms.
xa_air_opt_lv_match_u8_mul(Ma, K, Aval, Lp, Iv, Fx) ->
    S0 = xa_air_opt_lv_s8_term(al_nth(0, Ma), nil, Lp, Iv, Fx),
    S1 = case (S0 =:= nil orelse S0 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_s8_term(al_nth(1, Ma), Aval, Lp, Iv, Fx)
    end,
    T0 = case (al_truthy(Aval) andalso ((S0 =:= nil orelse S0 =:= []) orelse (S1 =:= nil orelse S1 =:= []))) of
        true -> xa_air_opt_lv_s8_term(al_nth(0, Ma), true, Lp, Iv, Fx);
        false -> nil
    end,
    T1 = case (T0 =:= nil orelse T0 =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_s8_term(al_nth(1, Ma), nil, Lp, Iv, Fx)
    end,
    case ((not (S0 =:= nil orelse S0 =:= [])) andalso (not (S1 =:= nil orelse S1 =:= []))) of
        true -> al_vec([u8sdot, S0, S1, K, Aval]);
        false -> case ((not (T0 =:= nil orelse T0 =:= [])) andalso (not (T1 =:= nil orelse T1 =:= []))) of
            true -> al_vec([u8sdot, T0, T1, K, Aval]);
            false -> nil
        end
    end.

%% Emits overflow-free sum `(mo + hi)` and `(mo + lo)` bounds checks for an offset-indexed `u8-vec` term.
xa_air_opt_lv_u8_chk_off(Mb, Os, Pr, B0, Lm1, Iv, Lp, Fx, Am, Ms) ->
    Mo = xa_air_opt_loop_mat(al_cdr(Os), Lp, Fx, Am, Ms, 0),
    case (Mo =:= nil orelse Mo =:= []) of
        true -> nil;
        false ->
            TagP = (al_car(Os) =:= tag),
            U0 = case ((not al_truthy(TagP)) andalso al_truthy(al_at(Iv, 2))) of
                true -> xa_air_opt_loop_emit(al_cdr(Mo), "lv_u0", "i64", "l.sar", [B0, ['imm-i', 3]], Fx);
                false -> al_cons(B0, al_cdr(Mo))
            end,
            LoR = xa_air_opt_loop_emit2(
                al_cdr(U0),
                "lv_ol",
                "i64",
                "lv_ov0",
                "b1",
                "l.add.ovf",
                [al_car(Mo), al_car(U0)],
                Fx
            ),
            HiR = xa_air_opt_loop_emit2(
                al_nth(2, LoR),
                "lv_oh",
                "i64",
                "lv_ov1",
                "b1",
                "l.add.ovf",
                [
                    al_car(Mo),
                    case al_truthy(TagP) of
                        true -> Lm1;
                        false -> al_at(Pr, 3)
                    end
                ],
                Fx
            ),
            Z0 = xa_air_opt_loop_emit(
                al_nth(2, HiR),
                "lv_z0",
                "i64",
                "l.zext",
                [['imm-type', "i64"], al_nth(1, LoR)],
                Fx
            ),
            Z1 = xa_air_opt_loop_emit(
                al_cdr(Z0),
                "lv_z1",
                "i64",
                "l.zext",
                [['imm-type', "i64"], al_nth(1, HiR)],
                Fx
            ),
            Zo = xa_air_opt_loop_emit(al_cdr(Z1), "lv_zo", "i64", "l.or", [al_car(Z0), al_car(Z1)], Fx),
            COv = xa_air_opt_loop_emit(al_cdr(Zo), "lv_no", "b1", "l.eq", [al_car(Zo), ['imm-i', 0]], Fx),
            Ilo = case al_truthy(TagP) of
                true -> xa_air_opt_loop_emit(al_cdr(COv), "lv_il", "i64", "l.sar", [al_nth(0, LoR), ['imm-i', 3]], Fx);
                false -> al_cons(al_nth(0, LoR), al_cdr(COv))
            end,
            Ihi = case al_truthy(TagP) of
                true -> xa_air_opt_loop_emit(al_cdr(Ilo), "lv_ih", "i64", "l.sar", [al_nth(0, HiR), ['imm-i', 3]], Fx);
                false -> al_cons(al_nth(0, HiR), al_cdr(Ilo))
            end,
            CGe = xa_air_opt_loop_emit(al_cdr(Ihi), "lv_ge", "b1", "l.ge", [al_car(Ilo), ['imm-i', 0]], Fx),
            CLt = xa_air_opt_lv_chk_len(Mb, 3, al_car(Ihi), al_cdr(CGe), Fx),
            Ob = case al_truthy(TagP) of
                true -> xa_air_opt_loop_emit(al_cdr(CLt), "lv_ou", "i64", "l.sar", [al_car(Mo), ['imm-i', 3]], Fx);
                false -> al_cons(al_car(Mo), al_cdr(CLt))
            end,
            Boff = xa_air_opt_loop_emit(al_cdr(Ob), "lv_bo", "i64", "l.add", [al_car(Ob), ['imm-i', 11]], Fx),
            Cs0 = [al_car(COv), al_car(CGe), al_car(CLt)],
            case al_truthy(TagP) of
                true ->
                    Al = xa_air_opt_loop_emit(al_cdr(Boff), "lv_oa", "i64", "l.and", [al_car(Mo), ['imm-i', 7]], Fx),
                    CAl = xa_air_opt_loop_emit(al_cdr(Al), "lv_oc", "b1", "l.eq", [al_car(Al), ['imm-i', 0]], Fx),
                    [al_car(Boff), al_cons(al_car(CAl), Cs0), al_cdr(CAl)];
                false -> [al_car(Boff), Cs0, al_cdr(Boff)]
            end
    end.

%% Materializes base, preheader bounds/overflow guards, byte offset and optional mask broadcast for one `v.sdot` term.
xa_air_opt_lv_u8_chk_term(Term, Pr, B0, Lm1, Iv, Lp, Fx, Am, Ms) ->
    Mb = xa_air_opt_loop_mat(al_nth(1, Term), Lp, Fx, Am, Ms, 0),
    Os = al_nth(2, Term),
    Vbty = [vec, "i8", 16],
    Prep = case (Mb =:= nil orelse Mb =:= []) of
        true -> nil;
        false -> case (al_car(Os) =:= zero) of
            true -> Cl = xa_air_opt_lv_chk_len(al_car(Mb), 3, al_at(Pr, 3), al_cdr(Mb), Fx),
            [nil, [al_car(Cl)], al_cdr(Cl)];
            false -> xa_air_opt_lv_u8_chk_off(al_car(Mb), Os, Pr, B0, Lm1, Iv, Lp, Fx, Am, al_cdr(Mb))
        end
    end,
    case (Prep =:= nil orelse Prep =:= []) of
        true -> nil;
        false -> case (al_car(Term) =:= mask) of
            true -> Vm = xa_air_opt_loop_emit(
                al_nth(2, Prep),
                "lv_vm",
                Vbty,
                "v.broadcast",
                [['imm-type', Vbty], ['imm-i', al_nth(3, Term)]],
                Fx
            ),
            [al_car(Mb), al_nth(0, Prep), al_car(Vm), al_nth(1, Prep), al_cdr(Vm)];
            false -> [al_car(Mb), al_nth(0, Prep), nil, al_nth(1, Prep), al_nth(2, Prep)]
        end
    end.

%% Checks `b0 >= 0`, `(b0 & 7) == 0`, and `tc <= max_tc`, then builds the 16-wide `v.sdot` loop: `(fn . vhdr)` or nil.
xa_air_opt_lv_emit_u8_sdot(Fn, Fx, Lp, Iv, Spec) ->
    Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
    Am = al_at(Dk, 2),
    Pr = xa_air_opt_lv_pre_range(Lp, Iv, Fx, Dk, 16),
    B0 = case (Pr =:= nil orelse Pr =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_b0(Iv, Dk, al_at(Pr, 4), Fx)
    end,
    Lm1 = case (B0 =:= nil orelse B0 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_emit(al_cdr(B0), "lv_lm", "i64", "l.sub", [al_at(Pr, 2), ['imm-i', 1]], Fx)
    end,
    Tc = case (Lm1 =:= nil orelse Lm1 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_emit(al_cdr(Lm1), "lv_tc", "i64", "l.sub", [al_at(Pr, 2), al_car(B0)], Fx)
    end,
    CTc = case (Tc =:= nil orelse Tc =:= []) of
        true -> nil;
        false ->
            xa_air_opt_loop_emit(
                al_cdr(Tc),
                "lv_cm",
                "b1",
                "l.le",
                [
                    al_car(Tc),
                    [
                        'imm-i',
                        case al_truthy(al_at(Iv, 2)) of
                            true -> 4194176;
                            false -> 524272
                        end
                    ]
                ],
                Fx
            )
    end,
    CAl = case (CTc =:= nil orelse CTc =:= []) of
        true -> nil;
        false -> case al_truthy(al_at(Iv, 2)) of
            true -> Ba = xa_air_opt_loop_emit(al_cdr(CTc), "lv_ba", "i64", "l.and", [al_car(B0), ['imm-i', 7]], Fx),
            xa_air_opt_loop_emit(al_cdr(Ba), "lv_bc", "b1", "l.eq", [al_car(Ba), ['imm-i', 0]], Fx);
            false -> al_cons(nil, al_cdr(CTc))
        end
    end,
    Ta = case (CAl =:= nil orelse CAl =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_u8_chk_term(al_at(Spec, 1), Pr, al_car(B0), al_car(Lm1), Iv, Lp, Fx, Am, al_cdr(CAl))
    end,
    Tb = case (Ta =:= nil orelse Ta =:= []) of
        true -> nil;
        false ->
            xa_air_opt_lv_u8_chk_term(
                al_at(Spec, 2),
                Pr,
                al_car(B0),
                al_car(Lm1),
                Iv,
                Lp,
                Fx,
                Am,
                al_nth(4, Ta)
            )
    end,
    case (Tb =:= nil orelse Tb =:= []) of
        true -> nil;
        false ->
            Vty = [vec, "i32", 4],
            Vz = xa_air_opt_loop_emit(
                al_nth(4, Tb),
                "lv_vz",
                Vty,
                "v.broadcast",
                [['imm-type', Vty], ['imm-i', 0]],
                Fx
            ),
            Cs0 = (al_nth(3, Ta) ++ (al_nth(3, Tb) ++ al_cons(al_car(CTc), al_at(Pr, 0)))),
            All = xa_air_opt_loop_all(
                case al_null(al_car(CAl)) of
                    true -> Cs0;
                    false -> al_cons(al_car(CAl), Cs0)
                end,
                al_cdr(Vz),
                Fx
            ),
            Tk0 = al_at(al_cdr(All), 1),
            VbNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_vb", 0, al_at(Fx, 1), Tk0),
            VeNm = xa_air_opt_loop_fresh_blk(al_at(Lp, 5), "_ve", 0, al_at(Fx, 1), al_put(Tk0, VbNm, true)),
            Tk1 = al_put(al_put(Tk0, VbNm, true), VeNm, true),
            VaN = xa_air_opt_licm_fresh("lv_va", "_", 0, al_at(Fx, 2), Tk1),
            Vh = xa_air_opt_lv_mk_vhdr(Lp, Iv, Fx, al_at(Pr, 1), [[VaN, Vty]], VbNm, VeNm, al_put(Tk1, VaN, true)),
            Vbody = xa_air_opt_lv_u8_sdot_body(
                VbNm,
                al_nth(1, Vh),
                al_nth(2, Vh),
                al_nth(3, Vh),
                al_nth(4, Vh),
                Ta,
                Tb,
                Iv,
                Fx,
                al_nth(5, Vh)
            ),
            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
            Dterm = xa_air_mk_term(
                "br",
                [al_car(All), ['blk-ref', al_nth(1, Vh), (Dps ++ [al_car(Vz)])], ['blk-ref', al_at(Lp, 5), Dps]],
                nil,
                nil
            ),
            al_cons(xa_air_opt_loop_assemble(
    Fn,
    Fx,
    Lp,
    #{},
    [
        xa_air_opt_loop_disp_blk(Dk, al_cdr(All), Dterm),
        al_nth(0, Vh),
        al_car(Vbody),
        xa_air_opt_lv_u8_sdot_exit(VeNm, Lp, Spec, Fx, al_cdr(Vbody))
    ],
    al_at(Dk, 0)
), al_nth(1, Vh))
    end.

%% Builds the 16-wide `v.sdot` loop body block: returns `(blk . taken)`.
xa_air_opt_lv_u8_sdot_body(VbNm, VhNm, Hvars, Evars, Xv, Ta, Tb, Iv, Fx, Taken) ->
    Vbty = [vec, "i8", 16],
    Vty = [vec, "i32", 4],
    Ms0 = xa_air_opt_loop_ms(Taken),
    U = case al_truthy(al_at(Iv, 2)) of
        true -> xa_air_opt_loop_emit(Ms0, "lv_vu", "i64", "l.sar", [Xv, ['imm-i', 3]], Fx);
        false -> al_cons(Xv, Ms0)
    end,
    Oa = xa_air_opt_loop_emit(
        al_cdr(U),
        "lv_oa",
        "i64",
        "l.add",
        [
            al_car(U),
            case al_null(al_nth(1, Ta)) of
                true -> ['imm-i', 11];
                false -> al_nth(1, Ta)
            end
        ],
        Fx
    ),
    Ob = case (al_null(al_nth(1, Ta)) andalso al_null(al_nth(1, Tb))) of
        true -> Oa;
        false ->
            xa_air_opt_loop_emit(
                al_cdr(Oa),
                "lv_ob",
                "i64",
                "l.add",
                [
                    al_car(U),
                    case al_null(al_nth(1, Tb)) of
                        true -> ['imm-i', 11];
                        false -> al_nth(1, Tb)
                    end
                ],
                Fx
            )
    end,
    La0 = xa_air_opt_loop_emit(
        al_cdr(Ob),
        "lv_la",
        Vbty,
        "v.load",
        [['imm-type', Vbty], al_nth(0, Ta), al_car(Oa)],
        Fx
    ),
    La = case al_null(al_nth(2, Ta)) of
        true -> La0;
        false -> xa_air_opt_loop_emit(al_cdr(La0), "lv_ma", Vbty, "v.and", [al_car(La0), al_nth(2, Ta)], Fx)
    end,
    Lb0 = xa_air_opt_loop_emit(
        al_cdr(La),
        "lv_lb",
        Vbty,
        "v.load",
        [['imm-type', Vbty], al_nth(0, Tb), al_car(Ob)],
        Fx
    ),
    Lb = case al_null(al_nth(2, Tb)) of
        true -> Lb0;
        false -> xa_air_opt_loop_emit(al_cdr(Lb0), "lv_mb", Vbty, "v.and", [al_car(Lb0), al_nth(2, Tb)], Fx)
    end,
    Va2 = xa_air_opt_loop_emit(
        al_cdr(Lb),
        "lv_vd",
        Vty,
        "v.sdot",
        [al_nth(0, Evars), al_car(La), al_car(Lb)],
        Fx
    ),
    In = xa_air_opt_lv_step_iv(Xv, Iv, 16, al_cdr(Va2), Fx),
    Blk = xa_air_mk_blk(
        -1,
        VbNm,
        nil,
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(In), 0))),
        xa_air_opt_loop_jump(['blk-ref', VhNm, (xa_air_opt_lv_set_nth(Hvars, al_at(Iv, 0), al_car(In), 0, nil) ++ [al_car(Va2)])]),
        nil
    ),
    al_cons(Blk, al_at(al_cdr(In), 1)).

%% Builds the `v.sdot` horizontal reduction exit block jumping to the scalar remainder loop.
xa_air_opt_lv_u8_sdot_exit(VeNm, Lp, Spec, Fx, Taken) ->
    Vty = [vec, "i32", 4],
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    R = xa_air_opt_loop_name_vals(Hps, Fx, #{}, Taken),
    Eps0 = xa_air_opt_loop_ren_params(Hps, al_car(R), nil),
    Hvs = xa_air_opt_loop_param_vars(Eps0, nil),
    VaN = xa_air_opt_licm_fresh("lv_ea", "_", 0, al_at(Fx, 2), al_cdr(R)),
    Sm = xa_air_opt_lv_red4_i32([var, VaN], "l.add", xa_air_opt_loop_ms(al_put(al_cdr(R), VaN, true)), Fx),
    Aidx = al_at(Spec, 3),
    Comb = xa_air_opt_lv_add_acc(al_car(Sm), al_nth(Aidx, Hvs), al_at(Spec, 4), al_cdr(Sm), Fx),
    xa_air_mk_blk(
        -1,
        VeNm,
        (Eps0 ++ [[VaN, Vty]]),
        xa_air_list_to_vec(lists:reverse(al_at(al_cdr(Comb), 0))),
        xa_air_opt_loop_jump(['blk-ref', al_at(Lp, 5), xa_air_opt_lv_set_nth(Hvs, Aidx, al_car(Comb), 0, nil)]),
        nil
    ).

%% True when `op` with `attrs` is a plain non-safepoint memory store that cannot allocate, move objects, or run GC.
xa_air_opt_gvn_store_only_p(Op, Attrs) ->
    ((not al_truthy(xa_air_opt_gvn_special_attrs_p(Attrs))) andalso
        ((Op =:= "l.store") orelse (Op =:= "l.storex") orelse (Op =:= "v.store"))).

%% True when GVN key `k` remains valid across a plain non-safepoint store.
% local
xa_air_opt_gvn_store_keep_p(K, Valtbl) ->
    case (not al_truthy(xa_air_opt_gvn_key_mem_p(K))) of
        true -> true;
        false -> case ((al_len(K) > 17) andalso al_truthy(string_eq_at(K, 0, "l.load:var:6:i64:"))) of
            true -> xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(al_sub(K, 17, al_len(K)), Valtbl));
            false -> case ((al_len(K) > 17) andalso al_truthy(string_eq_at(K, 0, "l.load:var:3:i64:"))) of
                true -> xa_air_opt_licm_pvec_kind_p(xa_air_v_val_facts(al_sub(K, 17, al_len(K)), Valtbl));
                false -> nil
            end
        end
    end.

%% True when every key of `ks` survives a plain store, letting the caller reuse `av` without allocation.
% local
xa_air_opt_gvn_store_all_p(Ks, Valtbl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_gvn_store_keep_p(al_car(Ks), Valtbl)) of
            true -> xa_air_opt_gvn_store_all_p(al_cdr(Ks), Valtbl);
            false -> nil
        end
    end.

%% Rebuilds a GVN pmap keeping only keys that survive a plain non-safepoint store.
% local
xa_air_opt_gvn_store_rebuild(Ks, Src, Valtbl, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            Keep = xa_air_opt_gvn_store_keep_p(K, Valtbl),
            xa_air_opt_gvn_store_rebuild(
                al_cdr(Ks),
                Src,
                Valtbl,
                case al_truthy(Keep) of
                    true -> xa_air_opt_pmap_put(Acc, K, maps:get(K, Src, nil));
                    false -> Acc
                end
            )
    end.

%% Handles a GVN barrier in `xa-air-opt-gvn-insts`.
xa_air_opt_gvn_on_barrier(Op, Attrs, Av, Vctx, Valtbl) ->
    case ((not (Vctx =:= nil orelse Vctx =:= [])) andalso
        al_truthy(xa_air_opt_gvn_store_only_p(Op, Attrs))) of
        true ->
            M = al_at(Av, 0),
            Ks = maps:keys(M),
            case al_truthy(xa_air_opt_gvn_store_all_p(Ks, Valtbl)) of
                true -> Av;
                false ->
                    Pm = xa_air_opt_gvn_store_rebuild(Ks, M, Valtbl, xa_air_opt_pmap_empty()),
                    al_vec([al_at(Pm, 0), al_at(Pm, 1), al_at(Pm, 2), xa_air_opt_gvn_av_safe(Av)])
            end;
        false -> xa_air_opt_gvn_filter_pure(Av)
    end.

%% Extracts `(root-var . delta)` when `ins` is `(= (d i64) (l.add/l.sub (var x) (imm-i k)))` with `x : i64`, flattening `add-m`.
% local
xa_air_opt_l_idx_add_entry(Op, Args, AddM, Valtbl) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> nil;
        false ->
            A0 = al_nth(0, Args),
            A1 = al_nth(1, Args),
            T0 = xa_air_v_op_tag(A0),
            T1 = xa_air_v_op_tag(A1),
            Pair = case ((Op =:= "l.add") andalso (T0 =:= var) andalso (T1 =:= 'imm-i')) of
                true -> al_cons(xa_air_v_op_arg1(A0), xa_air_v_op_arg1(A1));
                false -> case ((Op =:= "l.add") andalso (T0 =:= 'imm-i') andalso (T1 =:= var)) of
                    true -> al_cons(xa_air_v_op_arg1(A1), xa_air_v_op_arg1(A0));
                    false -> case ((Op =:= "l.sub") andalso (T0 =:= var) andalso (T1 =:= 'imm-i')) of
                        true -> K = xa_air_v_op_arg1(A1),
                        case (is_number(K) andalso (not is_float(K)) andalso al_truthy(xa_air_l_fixnum_fits(K))) of
                            true -> al_cons(xa_air_v_op_arg1(A0), (0 - K));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end,
            case ((Pair =:= nil orelse Pair =:= []) orelse
                (not is_number(al_cdr(Pair))) orelse
                is_float(al_cdr(Pair)) orelse
                (not al_truthy(xa_air_l_fixnum_fits(al_cdr(Pair)))) orelse
                (not al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(al_car(Pair), Valtbl), "i64")))) of
                true -> nil;
                false ->
                    Prev = maps:get(al_car(Pair), AddM, nil),
                    case ((Prev =:= nil orelse Prev =:= []) orelse (al_car(Prev) =:= shl)) of
                        true -> Pair;
                        false ->
                            Sum = (al_cdr(Prev) + al_cdr(Pair)),
                            case al_truthy(xa_air_l_fixnum_fits(Sum)) of
                                true -> al_cons(al_car(Prev), Sum);
                                false -> Pair
                            end
                    end
            end
    end.

%% Returns native scaled-index byte scale `4` (`i32`, `k=2`) or `8` (`i64`/`val`/`ptr`/`f64`, `k=3`) for `(l.shl x k)`, else 0.
% local
% -spec xa_air_opt_l_idx_shl_scale(any(), integer()) -> integer().
xa_air_opt_l_idx_shl_scale(Tyop, K) ->
    Ts = al_str(xa_air_v_op_arg1(Tyop)),
    case ((K =:= 2) andalso (Ts =:= "i32")) of
        true -> 4;
        false -> case ((K =:= 3) andalso
            ((Ts =:= "i64") orelse (Ts =:= "val") orelse (Ts =:= "ptr") orelse (Ts =:= "f64"))) of
            true -> 8;
            false -> 0
        end
    end.

%% Folds `(l.loadx (type T) base (l.add x k) sc [d])` into `(l.loadx (type T) base x sc (d + k*sc))` when disp is 0..
% local
xa_air_opt_l_idx_fold_loadx(Ins, Args, AddM) ->
    N = xa_list_len(Args),
    case ((N < 4) orelse
        (N > 5) orelse
        (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Args)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(3, Args)) =:= 'imm-i'))) of
        true -> nil;
        false ->
            Hit = maps:get(xa_air_v_op_arg1(al_nth(2, Args)), AddM, nil),
            Sc = xa_air_v_op_arg1(al_nth(3, Args)),
            D = case (N =:= 4) of
                true -> 0;
                false -> case (xa_air_v_op_tag(al_nth(4, Args)) =:= 'imm-i') of
                    true -> xa_air_v_op_arg1(al_nth(4, Args));
                    false -> nil
                end
            end,
            case ((Hit =:= nil orelse Hit =:= []) orelse
                (D =:= nil orelse D =:= []) orelse
                (not is_number(Sc)) orelse
                is_float(Sc) orelse
                (not al_truthy(xa_air_l_fixnum_fits(Sc))) orelse
                (not is_number(D)) orelse
                is_float(D)) of
                true -> nil;
                false -> case (al_car(Hit) =:= shl) of
                    true -> Nsc = case (Sc =:= 1) of
                        true -> xa_air_opt_l_idx_shl_scale(al_nth(0, Args), al_nth(2, Hit));
                        false -> 0
                    end,
                    case (Nsc > 0) of
                        true ->
                            xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                "l.loadx",
                                case (N =:= 5) of
                                    true -> [al_nth(0, Args), al_nth(1, Args), [var, al_nth(1, Hit)], ['imm-i', Nsc], al_nth(4, Args)];
                                    false -> [al_nth(0, Args), al_nth(1, Args), [var, al_nth(1, Hit)], ['imm-i', Nsc]]
                                end,
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            );
                        false -> nil
                    end;
                    false -> case (not ((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8))) of
                        true -> nil;
                        false -> Nd = (D + (al_cdr(Hit) * Sc)),
                        case ((Nd >= 0) andalso (Nd =< 4095)) of
                            true ->
                                xa_air_mk_inst(
                                    xa_air_inst_dsts(Ins),
                                    "l.loadx",
                                    [al_nth(0, Args), al_nth(1, Args), [var, al_car(Hit)], al_nth(3, Args), ['imm-i', Nd]],
                                    xa_air_inst_facts(Ins),
                                    xa_air_inst_src(Ins),
                                    xa_air_inst_attrs(Ins)
                                );
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Folds `(l.storex (type T) base (l.add x k) sc [d] val)` into `(l.storex (type T) base x sc (d + k*sc) val)`.
% local
xa_air_opt_l_idx_fold_storex(Ins, Args, AddM) ->
    N = xa_list_len(Args),
    case ((N < 5) orelse
        (N > 6) orelse
        (not (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type')) orelse
        (not (xa_air_v_op_tag(al_nth(2, Args)) =:= var)) orelse
        (not (xa_air_v_op_tag(al_nth(3, Args)) =:= 'imm-i'))) of
        true -> nil;
        false ->
            Hit = maps:get(xa_air_v_op_arg1(al_nth(2, Args)), AddM, nil),
            Sc = xa_air_v_op_arg1(al_nth(3, Args)),
            D = case (N =:= 5) of
                true -> 0;
                false -> case (xa_air_v_op_tag(al_nth(4, Args)) =:= 'imm-i') of
                    true -> xa_air_v_op_arg1(al_nth(4, Args));
                    false -> nil
                end
            end,
            Vop = case (N =:= 6) of
                true -> al_nth(5, Args);
                false -> al_nth(4, Args)
            end,
            case ((Hit =:= nil orelse Hit =:= []) orelse
                (al_car(Hit) =:= shl) orelse
                (D =:= nil orelse D =:= []) orelse
                (not is_number(Sc)) orelse
                is_float(Sc) orelse
                (not al_truthy(xa_air_l_fixnum_fits(Sc))) orelse
                (not is_number(D)) orelse
                is_float(D) orelse
                (not ((Sc =:= 1) orelse (Sc =:= 2) orelse (Sc =:= 4) orelse (Sc =:= 8)))) of
                true -> nil;
                false ->
                    Nd = (D + (al_cdr(Hit) * Sc)),
                    case ((Nd >= 0) andalso (Nd =< 4095)) of
                        true ->
                            xa_air_mk_inst(
                                nil,
                                "l.storex",
                                [al_nth(0, Args), al_nth(1, Args), [var, al_car(Hit)], al_nth(3, Args), ['imm-i', Nd], Vop],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            );
                        false -> nil
                    end
            end
    end.

%% Rewrites one block's indexed loads and stores without crossing any safepoint barrier.
% local
% -spec xa_air_opt_l_idx_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_idx_insts(Insts, I, N, Valtbl, AddM, Sar3M, BsarM, SafeM, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Rw0 = case (al_len(AddM) =:= 0) of
                true -> nil;
                false -> case (Op =:= "l.loadx") of
                    true -> xa_air_opt_l_idx_fold_loadx(Ins, Args, AddM);
                    false -> case (Op =:= "l.storex") of
                        true -> xa_air_opt_l_idx_fold_storex(Ins, Args, AddM);
                        false -> nil
                    end
                end
            end,
            Sr = case ((Rw0 =:= nil orelse Rw0 =:= []) andalso
                (al_len(Sar3M) > 0) andalso
                ((Op =:= "l.loadx") orelse (Op =:= "l.storex"))) of
                true -> xa_air_opt_l_idx_fold_sar3(Ins, Op, Args, Sar3M, BsarM, SafeM, Valtbl);
                false -> al_cons(nil, BsarM)
            end,
            Rw = case (Rw0 =:= nil orelse Rw0 =:= []) of
                true -> al_car(Sr);
                false -> Rw0
            end,
            Bsar1 = al_cdr(Sr),
            Ins1 = case (Rw =:= nil orelse Rw =:= []) of
                true -> Ins;
                false -> Rw
            end,
            Chg1 = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Rw =:= nil orelse Rw =:= []))
            end,
            Nacc = case al_truthy(Chg) of
                true -> al_cons(Ins1, Acc);
                false -> case (not (Rw =:= nil orelse Rw =:= [])) of
                    true -> al_cons(Ins1, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            IsBar = case (Op =:= "h.arena.exit") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(xa_air_opt_gvn_barrier_p(Op, Attrs)) of
                        true ->
                            (not al_truthy(xa_air_opt_gvn_store_only_p(Op, Attrs)));
                        false -> nil
                    end
            end,
            Nadd = case al_truthy(IsBar) of
                true -> #{};
                false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(al_cdr(Dsts)) andalso
                    (xa_air_v_dst_type(al_car(Dsts)) =:= "i64")) of
                    true -> E = xa_air_opt_l_idx_add_entry(Op, Args, AddM, Valtbl),
                    case (E =:= nil orelse E =:= []) of
                        true -> AddM;
                        false -> al_put(AddM, xa_air_v_dst_name(al_car(Dsts)), E)
                    end;
                    false -> case ((Op =:= "l.shl") andalso
                        (Attrs =:= nil orelse Attrs =:= []) andalso
                        (is_list(Dsts) andalso Dsts =/= []) andalso
                        al_null(al_cdr(Dsts)) andalso
                        (xa_air_v_dst_type(al_car(Dsts)) =:= "i64") andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args)) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                        al_truthy(xa_air_v_type_is_p(xa_air_v_val_type(xa_air_v_op_arg1(al_nth(0, Args)), Valtbl), "i64")) andalso
                        al_truthy(begin
                            K = xa_air_v_op_arg1(al_nth(1, Args)),
                            (is_number(K) andalso (not is_float(K)) andalso ((K == 2) orelse (K == 3)))
                        end)) of
                        true -> al_put(AddM, xa_air_v_dst_name(al_car(Dsts)), [shl, xa_air_v_op_arg1(al_nth(0, Args)), xa_air_v_op_arg1(al_nth(1, Args))]);
                        false -> AddM
                    end
                end
            end,
            Nsar3 = case al_truthy(IsBar) of
                true -> #{};
                false -> case ((Op =:= "l.sar") andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_null(al_cdr(Dsts)) andalso
                    (xa_air_v_dst_type(al_car(Dsts)) =:= "i64")) of
                    true -> Se = xa_air_opt_l_idx_sar3_entry(Args, AddM, Valtbl),
                    case (Se =:= nil orelse Se =:= []) of
                        true -> Sar3M;
                        false -> al_put(Sar3M, xa_air_v_dst_name(al_car(Dsts)), Se)
                    end;
                    false -> Sar3M
                end
            end,
            Nsafe = xa_air_opt_l_idx_safe_track(Op, Args, Dsts, SafeM, Valtbl),
            Nbsar = case al_truthy(IsBar) of
                true -> #{};
                false -> Bsar1
            end,
            xa_air_opt_l_idx_insts(Insts, al_wrap((I + 1)), N, Valtbl, Nadd, Nsar3, Nbsar, Nsafe, Nacc, Chg1)
    end.

%% Applies `xa-air-opt-l-idx-insts` and `xa-air-opt-l-sink-cmp-sel` across blocks `b..nb-1`, returning `(blocks . changed)`.
% local
% -spec xa_air_opt_l_idx_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_idx_blks(Blocks, B, Nb, Valtbl, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R0 = xa_air_opt_l_idx_insts(Insts, 0, al_len(Insts), Valtbl, #{}, #{}, #{}, #{}, nil, nil),
            R1 = xa_air_opt_l_sink_cmp_sel(al_car(R0), 0, al_len(al_car(R0)), nil, nil),
            Bchg = case al_cdr(R0) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R1) end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R1),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_opt_l_idx_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Valtbl,
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Post-loop `-O2` pass folding intra-block `(l.add x k)` offsets directly into `l.loadx`/`l.storex` displacements.
xa_air_opt_l_idx_disp_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            R = xa_air_opt_l_idx_blks(Blocks, 0, al_len(Blocks), xa_air_fn_valtbl(Fn), nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, al_car(R), xa_air_fn_blkidx(Fn)))
            end
    end.

%% True when `insts[i..n)` contains an overflow-checked arithmetic op (`l.add.ovf`, `l.sub.ovf`.
% local
% -spec xa_air_opt_l_has_ovf_p(list(), integer(), integer()) -> any().
xa_air_opt_l_has_ovf_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))),
            case ((Op =:= "l.add.ovf") orelse (Op =:= "l.sub.ovf") orelse (Op =:= "l.mul.ovf")) of
                true -> true;
                false -> xa_air_opt_l_has_ovf_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Canonical string representation of one scalar operand (`var` or `imm-i`) for intra-block CSE keys, else nil.
% local
xa_air_opt_l_ovf_op_str(Opnd) ->
    Tg = xa_air_v_op_tag(Opnd),
    case (Tg =:= var) of
        true -> Vn = xa_air_v_op_arg1(Opnd),
        ("v" ++ al_str(al_len(Vn)) ++ ":" ++ Vn);
        false -> case (Tg =:= 'imm-i') of
            true -> ("i:" ++ al_str(xa_air_v_op_arg1(Opnd)));
            false -> case (Tg =:= 'imm-type') of
                true -> ("t:" ++ al_str(xa_air_v_op_arg1(Opnd)));
                false -> nil
            end
        end
    end.

%% Lexicographic `a > b` over strings in pure Stage-0 Lisp for canonicalizing commutative CSE keys.
% local
% -spec xa_air_opt_l_ovf_str_gt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
xa_air_opt_l_ovf_str_gt_loop(A, B, I, Na, Nb) ->
    case (I >= Na) of
        true -> nil;
        false -> case (I >= Nb) of
            true -> true;
            false -> Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca > Cb) of
                true -> true;
                false -> case (Ca < Cb) of
                    true -> nil;
                    false -> xa_air_opt_l_ovf_str_gt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                end
            end
        end
    end.

%% Builds a canonical key for a 1- or 2-arg pure op, ordering commutative operands lexicographically.
% local
xa_air_opt_l_ovf_key(Op, Args, CommP) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> nil;
        false -> case al_null(al_cdr(Args)) of
            true -> S0 = xa_air_opt_l_ovf_op_str(al_car(Args)),
            case (S0 =:= nil orelse S0 =:= []) of
                true -> nil;
                false -> (Op ++ "|" ++ S0)
            end;
            false -> case al_null(al_cdr(al_cdr(Args))) of
                true -> S0_1 = xa_air_opt_l_ovf_op_str(al_nth(0, Args)),
                S1 = xa_air_opt_l_ovf_op_str(al_nth(1, Args)),
                case ((S0_1 =:= nil orelse S0_1 =:= []) orelse (S1 =:= nil orelse S1 =:= [])) of
                    true -> nil;
                    false -> case (al_truthy(CommP) andalso
                        al_truthy(xa_air_opt_l_ovf_str_gt_loop(S0_1, S1, 0, al_len(S0_1), al_len(S1)))) of
                        true -> (Op ++ "|" ++ S1 ++ "|" ++ S0_1);
                        false -> (Op ++ "|" ++ S0_1 ++ "|" ++ S1)
                    end
                end;
                false -> nil
            end
        end
    end.

%% Merges two small variable sets (maps `v -> t`) up to cap 48 for `l.and`/`l.or` idempotence tracking.
% local
xa_air_opt_l_ovf_set_merge(Ks, M, Cap) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (al_len(M) >= Cap)) of
        true -> M;
        false -> xa_air_opt_l_ovf_set_merge(al_cdr(Ks), al_put(M, al_car(Ks), true), Cap)
    end.

%% Returns the combined operand set of `(op va vb)` for associative/idempotent `l.and` or `l.or`.
% local
xa_air_opt_l_ovf_chain_set(Va, Vb, Cm) ->
    Sa = maps:get(Va, Cm, nil),
    Sb = maps:get(Vb, Cm, nil),
    M0 = al_put(al_put(case (Sa =:= nil orelse Sa =:= []) of
    true -> #{};
    false -> Sa
end, Va, true), Vb, true),
    case (Sb =:= nil orelse Sb =:= []) of
        true -> M0;
        false -> xa_air_opt_l_ovf_set_merge(maps:keys(Sb), M0, 48)
    end.

%% Checks whether `(l.and va vb)` or `(l.or va vb)` is redundant with a same-typed operand already folded into the chain.
% local
xa_air_opt_l_ovf_idemp(A0, A1, D0ty, Cm, Valtbl) ->
    case ((xa_air_v_op_tag(A0) =:= var) andalso (xa_air_v_op_tag(A1) =:= var)) of
        true ->
            Va = xa_air_v_op_arg1(A0),
            Vb = xa_air_v_op_arg1(A1),
            Sa = maps:get(Va, Cm, nil),
            Sb = maps:get(Vb, Cm, nil),
            R = case (Va =:= Vb) of
                true -> A0;
                false -> case ((not (Sa =:= nil orelse Sa =:= [])) andalso maps:is_key(Vb, Sa)) of
                    true -> A0;
                    false -> case ((not (Sb =:= nil orelse Sb =:= [])) andalso maps:is_key(Va, Sb)) of
                        true -> A1;
                        false -> nil
                    end
                end
            end,
            case ((not (R =:= nil orelse R =:= [])) andalso
                al_truthy(xa_air_type_eq_p(D0ty, xa_air_v_val_type(xa_air_v_op_arg1(R), Valtbl)))) of
                true -> R;
                false -> nil
            end;
        false -> nil
    end.

%% Classifies pure 1-result ops eligible for intra-block CSE alongside `*.ovf` dispatch deduplication.
% local
xa_air_opt_l_ovf_pure_comm(Op) ->
    case ((Op =:= "l.add") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne")) of
        true -> comm;
        false -> case ((Op =:= "l.zext") orelse
            (Op =:= "l.sub") orelse
            (Op =:= "l.lt") orelse
            (Op =:= "l.le") orelse
            (Op =:= "l.gt") orelse
            (Op =:= "l.ge") orelse
            (Op =:= "l.ult") orelse
            (Op =:= "l.ule") orelse
            (Op =:= "l.ugt") orelse
            (Op =:= "l.uge") orelse
            (Op =:= "l.sar") orelse
            (Op =:= "l.shl")) of
            true -> ord;
            false -> nil
        end
    end.

%% Deduplicates 2-result `*.ovf`, 1-result pure ops, and redundant `l.and`/`l.or` chain ops inside one block.
% local
% -spec xa_air_opt_l_ovf_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_ovf_insts(Insts, I, N, Valtbl, Subst, OvfM, PureM, AndM, OrM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Subst,
                Chg
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(Subst) =:= 0) of
                true -> Orig;
                false -> xa_air_opt_subst_inst(Orig, Subst)
            end,
            SubChg = (not (Ins =:= Orig)),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Facts = xa_air_inst_facts(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            NaccKeep = case al_truthy(Chg) of
                true -> al_cons(Ins, Acc);
                false -> case al_truthy(SubChg) of
                    true -> al_cons(Ins, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            ChgKeep = case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> SubChg end,
            case ((Op =:= "h.arena.exit") orelse
                (al_truthy(xa_air_opt_gvn_barrier_p(Op, Attrs)) andalso
                    (not al_truthy(xa_air_opt_gvn_store_only_p(Op, Attrs))))) of
                true -> xa_air_opt_l_ovf_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Valtbl,
                    Subst,
                    #{},
                    #{},
                    #{},
                    #{},
                    NaccKeep,
                    ChgKeep
                );
                false -> case ((Attrs =:= nil orelse Attrs =:= []) andalso
                    ((Op =:= "l.add.ovf") orelse (Op =:= "l.sub.ovf") orelse (Op =:= "l.mul.ovf")) andalso
                    (is_list(Dsts) andalso Dsts =/= []) andalso
                    al_pairp(al_cdr(Dsts)) andalso
                    al_null(al_cdr(al_cdr(Dsts)))) of
                    true -> K = xa_air_opt_l_ovf_key(Op, Args, (not (Op =:= "l.sub.ovf"))),
                    Hit = case (K =:= nil orelse K =:= []) of
                        true -> nil;
                        false -> maps:get(K, OvfM, nil)
                    end,
                    D0 = xa_air_v_dst_name(al_nth(0, Dsts)),
                    D1 = xa_air_v_dst_name(al_nth(1, Dsts)),
                    case ((not (Hit =:= nil orelse Hit =:= [])) andalso
                        ((Facts =:= nil orelse Facts =:= []) orelse (Facts =:= al_nth(2, Hit)))) of
                        true ->
                            xa_air_opt_l_ovf_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                al_put(al_put(Subst, D0, [var, al_nth(0, Hit)]), D1, [var, al_nth(1, Hit)]),
                                OvfM,
                                PureM,
                                AndM,
                                OrM,
                                case al_truthy(Chg) of
                                    true -> Acc;
                                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                end,
                                true
                            );
                        false ->
                            xa_air_opt_l_ovf_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                Subst,
                                case ((K =:= nil orelse K =:= []) orelse (not (Hit =:= nil orelse Hit =:= []))) of
                                    true -> OvfM;
                                    false -> al_put(OvfM, K, [D0, D1, Facts])
                                end,
                                PureM,
                                AndM,
                                OrM,
                                NaccKeep,
                                ChgKeep
                            )
                    end;
                    false -> case ((Attrs =:= nil orelse Attrs =:= []) andalso
                        (is_list(Dsts) andalso Dsts =/= []) andalso
                        al_null(al_cdr(Dsts))) of
                        true -> D0_1 = xa_air_v_dst_name(al_car(Dsts)),
                        D0ty = xa_air_v_dst_type(al_car(Dsts)),
                        IsAnd = ((Op =:= "l.and") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))),
                        IsOr = ((Op =:= "l.or") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))),
                        Idemp = case (not (Facts =:= nil orelse Facts =:= [])) of
                            true -> nil;
                            false -> case al_truthy(IsAnd) of
                                true -> xa_air_opt_l_ovf_idemp(al_nth(0, Args), al_nth(1, Args), D0ty, AndM, Valtbl);
                                false -> case al_truthy(IsOr) of
                                    true -> xa_air_opt_l_ovf_idemp(al_nth(0, Args), al_nth(1, Args), D0ty, OrM, Valtbl);
                                    false -> nil
                                end
                            end
                        end,
                        Pk = case (not (Idemp =:= nil orelse Idemp =:= [])) of
                            true -> nil;
                            false -> xa_air_opt_l_ovf_pure_comm(Op)
                        end,
                        K0 = case (Pk =:= nil orelse Pk =:= []) of
                            true -> nil;
                            false -> xa_air_opt_l_ovf_key(Op, Args, (Pk =:= comm))
                        end,
                        K_1 = case (K0 =:= nil orelse K0 =:= []) of
                            true -> nil;
                            false -> (al_str(D0ty) ++ "|" ++ K0)
                        end,
                        Hit_1 = case (K_1 =:= nil orelse K_1 =:= []) of
                            true -> nil;
                            false -> maps:get(K_1, PureM, nil)
                        end,
                        case (not (Idemp =:= nil orelse Idemp =:= [])) of
                            true -> xa_air_opt_l_ovf_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Valtbl,
                                al_put(Subst, D0_1, Idemp),
                                OvfM,
                                PureM,
                                AndM,
                                OrM,
                                case al_truthy(Chg) of
                                    true -> Acc;
                                    false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                end,
                                true
                            );
                            false -> case ((not (Hit_1 =:= nil orelse Hit_1 =:= [])) andalso
                                al_truthy(xa_air_type_eq_p(D0ty, al_nth(1, Hit_1))) andalso
                                ((Facts =:= nil orelse Facts =:= []) orelse (Facts =:= al_nth(2, Hit_1)))) of
                                true -> xa_air_opt_l_ovf_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    al_put(Subst, D0_1, [var, al_nth(0, Hit_1)]),
                                    OvfM,
                                    PureM,
                                    AndM,
                                    OrM,
                                    case al_truthy(Chg) of
                                        true -> Acc;
                                        false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
                                    end,
                                    true
                                );
                                false -> Npure = case ((K_1 =:= nil orelse K_1 =:= []) orelse (not (Hit_1 =:= nil orelse Hit_1 =:= []))) of
                                    true -> PureM;
                                    false -> al_put(PureM, K_1, [D0_1, D0ty, Facts])
                                end,
                                VvSame = case (al_truthy(IsAnd) orelse al_truthy(IsOr)) of
                                    true ->
                                        case (xa_air_v_op_tag(al_nth(0, Args)) =:= var) of
                                            true ->
                                                case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                                                    true ->
                                                        case al_truthy(xa_air_type_eq_p(D0ty, xa_air_v_val_type(xa_air_v_op_arg1(al_nth(0, Args)), Valtbl))) of
                                                            true ->
                                                                xa_air_type_eq_p(D0ty, xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, Args)), Valtbl));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                Nand = case (al_truthy(IsAnd) andalso al_truthy(VvSame)) of
                                    true ->
                                        al_put(AndM, D0_1, xa_air_opt_l_ovf_chain_set(
    xa_air_v_op_arg1(al_nth(0, Args)),
    xa_air_v_op_arg1(al_nth(1, Args)),
    AndM
));
                                    false -> AndM
                                end,
                                Nor = case (al_truthy(IsOr) andalso al_truthy(VvSame)) of
                                    true ->
                                        al_put(OrM, D0_1, xa_air_opt_l_ovf_chain_set(
    xa_air_v_op_arg1(al_nth(0, Args)),
    xa_air_v_op_arg1(al_nth(1, Args)),
    OrM
));
                                    false -> OrM
                                end,
                                xa_air_opt_l_ovf_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    Valtbl,
                                    Subst,
                                    OvfM,
                                    Npure,
                                    Nand,
                                    Nor,
                                    NaccKeep,
                                    ChgKeep
                                )
                            end
                        end;
                        false -> xa_air_opt_l_ovf_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Valtbl,
                            Subst,
                            OvfM,
                            PureM,
                            AndM,
                            OrM,
                            NaccKeep,
                            ChgKeep
                        )
                    end
                end
            end
    end.

%% Walks blocks `b..nb-1`, running `xa-air-opt-l-ovf-insts` on any block that contains a `*.ovf` instruction.
% local
% -spec xa_air_opt_l_ovf_blks(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_l_ovf_blks(Blocks, B, Nb, Valtbl, Gsubst, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blocks
                end,
                Gsubst,
                Chg
            ];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            case (not al_truthy(xa_air_opt_l_has_ovf_p(Insts, 0, Ni))) of
                true -> xa_air_opt_l_ovf_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, Gsubst, al_cons(Blk, Acc), Chg);
                false ->
                    R = xa_air_opt_l_ovf_insts(Insts, 0, Ni, Valtbl, Gsubst, #{}, #{}, #{}, #{}, nil, nil),
                    Nsubst = al_nth(1, R),
                    Term0 = xa_air_blk_term(Blk),
                    Nterm = case (al_len(Nsubst) =:= 0) of
                        true -> Term0;
                        false -> xa_air_opt_subst_term(Term0, Nsubst)
                    end,
                    Bchg = case al_nth(2, R) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (not (Nterm =:= Term0))
                    end,
                    Nblk = case al_truthy(Bchg) of
                        true ->
                            xa_air_mk_blk(
                                xa_air_blk_id(Blk),
                                xa_air_blk_name(Blk),
                                xa_air_blk_params(Blk),
                                al_nth(0, R),
                                Nterm,
                                xa_air_blk_attrs(Blk)
                            );
                        false -> Blk
                    end,
                    xa_air_opt_l_ovf_blks(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Valtbl,
                        Nsubst,
                        al_cons(Nblk, Acc),
                        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
                    )
            end
    end.

%% Post-loop `-O2` pass deduplicating 2-result `*.ovf` arithmetic and redundant `l.and`/`l.or` chains in dispatch blocks.
xa_air_opt_l_ovf_cse_fn(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            R = xa_air_opt_l_ovf_blks(Blocks, 0, Nb, xa_air_fn_valtbl(Fn), #{}, nil, nil),
            case (not al_truthy(al_nth(2, R))) of
                true -> Fn;
                false ->
                    B1 = al_nth(0, R),
                    Gs = al_nth(1, R),
                    B2 = case (al_len(Gs) > 0) of
                        true -> xa_air_opt_apply_subst_blks(B1, 0, Nb, Gs, nil);
                        false -> B1
                    end,
                    xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, B2, xa_air_fn_blkidx(Fn)))
            end
    end.

%% True when any block of `blocks[b..nb)` contains an `l.fcmp` instruction (fast gate.
% local
% -spec xa_air_opt_l_fabs_has_fcmp_p(list(), integer(), integer()) -> any().
xa_air_opt_l_fabs_has_fcmp_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_l_fabs_insts_fcmp_p(Insts, 0, al_len(Insts))) of
                true -> true;
                false -> xa_air_opt_l_fabs_has_fcmp_p(Blocks, al_wrap((B + 1)), Nb)
            end
    end.

%% True when `insts[i..n)` contains an `l.fcmp` instruction.
% local
% -spec xa_air_opt_l_fabs_insts_fcmp_p(list(), integer(), integer()) -> any().
xa_air_opt_l_fabs_insts_fcmp_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Insts, I))) =:= "l.fcmp") of
            true -> true;
            false -> xa_air_opt_l_fabs_insts_fcmp_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% True when `op` is a `var` defined by `(l.bitcast (type f64) (i 0))` (exact IEEE-754 +0.0).
% local
xa_air_opt_l_fabs_zero_p(Op, Valtbl, Blocks) ->
    case (not (xa_air_v_op_tag(Op) =:= var)) of
        true -> nil;
        false ->
            Ins = xa_air_opt_l_kgf_def(xa_air_v_op_arg1(Op), Valtbl, Blocks),
            case (not (Ins =:= nil orelse Ins =:= [])) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.bitcast") of
                        true ->
                            begin
                                As = xa_air_inst_args(Ins),
                                ((is_list(As) andalso As =/= []) andalso
                                    al_pairp(al_cdr(As)) andalso
                                    al_null(al_cdr(al_cdr(As))) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                                    (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "f64") andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                    (xa_air_v_op_arg1(al_nth(1, As)) =:= 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Returns `(x-var z-var)` when `ins` is `(= (c b1) (l.fcmp (sym pred) (var x) (var z)))` with `z == +0.0`.
% local
xa_air_opt_l_fabs_match_cmp(Ins, Pred, Valtbl, Blocks) ->
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.fcmp"))) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            case ((is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                al_pairp(al_cdr(al_cdr(As))) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= Pred) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                al_truthy(xa_air_opt_l_fabs_zero_p(al_nth(2, As), Valtbl, Blocks))) of
                true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), xa_air_v_op_arg1(al_nth(2, As)));
                false -> nil
            end
    end.

%% True when `ins` is `(= (nx f64) (l.fsub (var z) (var x)))`, returning `nx` or nil.
% local
xa_air_opt_l_fabs_fsub_dst(Ins, X, Z) ->
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.fsub"))) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, As)) =:= Z) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, As)) =:= X)) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end
    end.

%% True when `ins` is `(= (nv val) (h.const nil))`, returning `nv` or nil.
% local
xa_air_opt_l_fabs_nil_dst(Ins) ->
    case ((Ins =:= nil orelse Ins =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "h.const"))) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-nil')) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end
    end.

%% Returns index where `xs` equals `(var vx)` and `ys` equals `(var vy)` with all other elements equal, else -1.
% local
% -spec xa_air_opt_l_fabs_diff_pos(any(), any(), any(), any(), integer(), integer()) -> integer().
xa_air_opt_l_fabs_diff_pos(Xs, Ys, Vx, Vy, I, Pos) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> Pos;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> -1;
            false -> case (al_car(Xs) =:= al_car(Ys)) of
                true -> xa_air_opt_l_fabs_diff_pos(al_cdr(Xs), al_cdr(Ys), Vx, Vy, al_wrap((I + 1)), Pos);
                false -> case ((Pos < 0) andalso (al_car(Xs) =:= [var, Vx]) andalso (al_car(Ys) =:= [var, Vy])) of
                    true -> xa_air_opt_l_fabs_diff_pos(al_cdr(Xs), al_cdr(Ys), Vx, Vy, al_wrap((I + 1)), I);
                    false -> -1
                end
            end
        end
    end.

%% Replaces element `pos` of list `xs` with `nv`.
% local
% -spec xa_air_opt_l_fabs_set_nth(any(), integer(), any(), integer(), any()) -> any().
xa_air_opt_l_fabs_set_nth(Xs, Pos, Nv, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_l_fabs_set_nth(
                al_cdr(Xs),
                Pos,
                Nv,
                al_wrap((I + 1)),
                al_cons(case (I =:= Pos) of
                    true -> Nv;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% True when operand list `ops` references variable `vn` (directly, not inside blk-refs).
% local
xa_air_opt_l_fabs_ops_has_p(Ops, Vn) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Ops)) =:= var) andalso (xa_air_v_op_arg1(al_car(Ops)) =:= Vn)) of
            true -> true;
            false -> xa_air_opt_l_fabs_ops_has_p(al_cdr(Ops), Vn)
        end
    end.

%% Collects target block parameter names that receive `vn` across `blk-ref` args in `ops`, or `'bad` on non-f64/other use.
% local
xa_air_opt_l_fabs_bref_targets(Bargs, Params, Vn, Acc) ->
    case ((Bargs =:= nil orelse Bargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> Acc;
        false -> case ((xa_air_v_op_tag(al_car(Bargs)) =:= var) andalso (xa_air_v_op_arg1(al_car(Bargs)) =:= Vn)) of
            true -> case (xa_air_v_param_type(al_car(Params)) =:= "f64") of
                true ->
                    xa_air_opt_l_fabs_bref_targets(
                        al_cdr(Bargs),
                        al_cdr(Params),
                        Vn,
                        al_cons(xa_air_v_param_name(al_car(Params)), Acc)
                    );
                false -> bad
            end;
            false -> xa_air_opt_l_fabs_bref_targets(al_cdr(Bargs), al_cdr(Params), Vn, Acc)
        end
    end.

%% Walks `insts[i..n)` checking that every use of `vn` is an `l.fcmp` instruction.
% local
% -spec xa_air_opt_l_fabs_insts_fcmp_only_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_l_fabs_insts_fcmp_only_p(Insts, I, N, Vn) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            case (al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(Ins), Vn)) andalso
                (not (Op =:= "l.fcmp"))) of
                true -> nil;
                false -> xa_air_opt_l_fabs_insts_fcmp_only_p(Insts, al_wrap((I + 1)), N, Vn)
            end
    end.

%% Checks terminator uses of `vn` in block `blk`, pushing receiving `f64` block params onto `wl`, or returning `'bad`.
% local
xa_air_opt_l_fabs_term_flow(Term, Vn, Blocks, Blkidx, Wl) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> Wl;
        false ->
            Op = xa_air_opt_licm_opstr(xa_air_term_op(Term)),
            Args = xa_air_term_args(Term),
            case ((Op =:= "jump") orelse (Op =:= "br")) of
                true -> xa_air_opt_l_fabs_term_brefs(Args, Vn, Blocks, Blkidx, Wl);
                false -> case al_truthy(xa_air_opt_licm_str_in_p(Vn, xa_air_opt_licm_term_vars(Args, nil))) of
                    true -> bad;
                    false -> Wl
                end
            end
    end.

%% Walks `blk-ref` operands of a `jump`/`br` terminator collecting `f64` params receiving `vn`.
% local
xa_air_opt_l_fabs_term_brefs(Args, Vn, Blocks, Blkidx, Wl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Wl;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') of
            true -> Tid = maps:get(xa_air_v_op_arg1(al_car(Args)), Blkidx, nil),
            Tblk = case (Tid =:= nil orelse Tid =:= []) of
                true -> nil;
                false -> al_at(Blocks, Tid)
            end,
            R = case (Tblk =:= nil orelse Tblk =:= []) of
                true -> bad;
                false -> xa_air_opt_l_fabs_bref_targets(xa_air_v_op_arg2(al_car(Args)), xa_air_blk_params(Tblk), Vn, Wl)
            end,
            case (R =:= bad) of
                true -> bad;
                false -> xa_air_opt_l_fabs_term_brefs(al_cdr(Args), Vn, Blocks, Blkidx, R)
            end;
            false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= Vn)) of
                true -> bad;
                false -> xa_air_opt_l_fabs_term_brefs(al_cdr(Args), Vn, Blocks, Blkidx, Wl)
            end
        end
    end.

%% Scans all blocks `b..nb-1` checking that `vn` only feeds `l.fcmp` and `f64` block params (returning new `wl` or `'bad`).
% local
% -spec xa_air_opt_l_fabs_scan_one(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_fabs_scan_one(Blocks, B, Nb, Blkidx, Vn, Wl) ->
    case (B >= Nb) of
        true -> Wl;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            case (not al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(Insts, 0, al_len(Insts), Vn))) of
                true -> bad;
                false ->
                    Wl1 = xa_air_opt_l_fabs_term_flow(xa_air_blk_term(Blk), Vn, Blocks, Blkidx, Wl),
                    case (Wl1 =:= bad) of
                        true -> bad;
                        false -> xa_air_opt_l_fabs_scan_one(Blocks, al_wrap((B + 1)), Nb, Blkidx, Vn, Wl1)
                    end
            end
    end.

%% True when `vn` (and every `f64` block parameter it flows into) is ONLY ever used by `l.fcmp` (bit-exact for -0.0 & -NaN).
% local
% -spec xa_air_opt_l_fabs_fcmp_only_p(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_fabs_fcmp_only_p(Wl, Seen, Blocks, Blkidx, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> case maps:is_key(al_car(Wl), Seen) of
                true -> xa_air_opt_l_fabs_fcmp_only_p(al_cdr(Wl), Seen, Blocks, Blkidx, Fuel);
                false -> R = xa_air_opt_l_fabs_scan_one(Blocks, 0, al_len(Blocks), Blkidx, al_car(Wl), al_cdr(Wl)),
                case (R =:= bad) of
                    true -> nil;
                    false ->
                        xa_air_opt_l_fabs_fcmp_only_p(
                            R,
                            al_put(Seen, al_car(Wl), true),
                            Blocks,
                            Blkidx,
                            al_wrap((Fuel - 1))
                        )
                end
            end
        end
    end.

%% True when `cvar` in `blk` is an ordered `l.fcmp` (`olt`/`ole`/`ogt`/`oge`/`oeq`) involving `vn` (so NaN is always false).
% local
xa_air_opt_l_fabs_ord_cmp_p(Blk, Cvar, Vn) ->
    Insts = xa_air_blk_insts(Blk),
    Ci = xa_air_opt_l_fmm_def(Insts, al_wrap((al_len(Insts) - 1)), Cvar),
    case ((Ci =:= nil orelse Ci =:= []) orelse
        (not (xa_air_opt_licm_opstr(xa_air_inst_op(Ci)) =:= "l.fcmp"))) of
        true -> nil;
        false ->
            As = xa_air_inst_args(Ci),
            Pr = case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_nth(0, As)));
                false -> ""
            end,
            (((Pr =:= "ogt") orelse
                    (Pr =:= "oge") orelse
                    (Pr =:= "olt") orelse
                    (Pr =:= "ole") orelse
                    (Pr =:= "oeq")) andalso
                ((al_nth(1, As) =:= [var, Vn]) orelse (al_nth(2, As) =:= [var, Vn])))
    end.

%% True when every use of `vn` in blocks `b..nb-1` is `l.fcmp` or on the TRUE arm of an ordered `l.fcmp` of `vn`.
% local
% -spec xa_air_opt_l_fabs_no_nan_blks_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_l_fabs_no_nan_blks_p(Blocks, B, Nb, Vn) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            case (not al_truthy(xa_air_opt_l_fabs_insts_fcmp_only_p(Insts, 0, al_len(Insts), Vn))) of
                true -> nil;
                false ->
                    Op = case (Term =:= nil orelse Term =:= []) of
                        true -> "";
                        false -> xa_air_opt_licm_opstr(xa_air_term_op(Term))
                    end,
                    As = case (Term =:= nil orelse Term =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Term)
                    end,
                    Ok = case (Term =:= nil orelse Term =:= []) of
                        true -> true;
                        false -> case ((Op =:= "br") andalso
                            (xa_list_len(As) =:= 3) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'blk-ref') andalso
                            (xa_air_v_op_tag(al_nth(2, As)) =:= 'blk-ref')) of
                            true -> InT = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(al_nth(1, As)), Vn),
                            InF = xa_air_opt_l_fabs_ops_has_p(xa_air_v_op_arg2(al_nth(2, As)), Vn),
                            case (not al_truthy(InF)) of
                                true ->
                                    case (not al_truthy(InT)) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_air_opt_l_fabs_ord_cmp_p(Blk, xa_air_v_op_arg1(al_nth(0, As)), Vn)
                                    end;
                                false -> nil
                            end;
                            false -> (not al_truthy(xa_air_opt_licm_str_in_p(Vn, xa_air_opt_licm_term_vars(As, nil))))
                        end
                    end,
                    case al_truthy(Ok) of
                        true -> xa_air_opt_l_fabs_no_nan_blks_p(Blocks, al_wrap((B + 1)), Nb, Vn);
                        false -> nil
                    end
            end
    end.

%% True when `b1` is the exact 3-inst f64-boxing return block storing companion `fvar`.
% local
xa_air_opt_l_fabs_box_ret_p(B1, Fvar) ->
    Ins = xa_air_blk_insts(B1),
    Tm = xa_air_blk_term(B1),
    case (not ((al_len(Ins) =:= 3) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "ret"))) of
        true -> nil;
        false ->
            I0 = al_at(Ins, 0),
            I1 = al_at(Ins, 1),
            I2 = al_at(Ins, 2),
            P0 = xa_air_sroa_dst1(I0),
            R2 = xa_air_sroa_dst1(I2),
            case (not (P0 =:= nil orelse P0 =:= [])) of
                true ->
                    case (not (R2 =:= nil orelse R2 =:= [])) of
                        true ->
                            case (xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.alloc") of
                                true ->
                                    case (xa_air_inst_args(I0) =:= [['imm-i', 16], ['imm-i', 4312]]) of
                                        true ->
                                            case (xa_air_opt_licm_opstr(xa_air_inst_op(I1)) =:= "l.store") of
                                                true ->
                                                    case al_truthy(begin
                                                        A1 = xa_air_inst_args(I1),
                                                        ((xa_list_len(A1) =:= 4) andalso
                                                            (xa_air_v_op_tag(al_nth(0, A1)) =:= 'imm-type') andalso
                                                            (al_str(xa_air_v_op_arg1(al_nth(0, A1))) =:= "f64") andalso
                                                            (al_nth(1, A1) =:= [var, P0]) andalso
                                                            (al_nth(2, A1) =:= ['imm-i', 8]) andalso
                                                            (al_nth(3, A1) =:= [var, Fvar]))
                                                    end) of
                                                        true ->
                                                            ((xa_air_opt_licm_opstr(xa_air_inst_op(I2)) =:= "l.tag") andalso
                                                                (xa_air_inst_args(I2) =:= [[var, P0], ['imm-i', 5]]) andalso
                                                                (xa_air_term_args(Tm) =:= [[var, R2]]));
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

%% True when `blk` is a shadow-box nil-check block.
% local
xa_air_opt_l_fabs_nil_check_blk_p(Blk, Fvar, Sb, Blocks, Blkidx, PredCnt) ->
    Insts = xa_air_blk_insts(Blk),
    Ni = al_len(Insts),
    Term = xa_air_blk_term(Blk),
    case (not ((Ni =:= 2) andalso
        (not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            D0 = xa_air_sroa_dst1(I0),
            D1 = xa_air_sroa_dst1(I1),
            Ta = xa_air_term_args(Term),
            T1 = case ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Ta)))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, Ta)), Blkidx, nil);
                false -> nil
            end,
            T2 = case ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Ta)))) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(2, Ta)), Blkidx, nil);
                false -> nil
            end,
            case (xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.val.bits") of
                true ->
                    case (xa_air_inst_args(I0) =:= [[var, Sb]]) of
                        true ->
                            case (xa_air_opt_licm_opstr(xa_air_inst_op(I1)) =:= "l.eq") of
                                true ->
                                    case (xa_air_inst_args(I1) =:= [[var, D0], ['imm-i', 7]]) of
                                        true ->
                                            case (al_nth(0, Ta) =:= [var, D1]) of
                                                true ->
                                                    case (not (T1 =:= nil orelse T1 =:= [])) of
                                                        true ->
                                                            case (not (T2 =:= nil orelse T2 =:= [])) of
                                                                true ->
                                                                    case (maps:get(T2, PredCnt, nil) =:= 1) of
                                                                        true ->
                                                                            begin
                                                                                B1 = al_at(Blocks, T1),
                                                                                B2 = al_at(Blocks, T2),
                                                                                Tm2 = xa_air_blk_term(B2),
                                                                                case (al_len(xa_air_blk_insts(B2)) =:= 0) of
                                                                                    true ->
                                                                                        case (not (Tm2 =:= nil orelse Tm2 =:= [])) of
                                                                                            true ->
                                                                                                case (xa_air_opt_licm_opstr(xa_air_term_op(Tm2)) =:= "ret") of
                                                                                                    true ->
                                                                                                        case (xa_air_term_args(Tm2) =:= [[var, Sb]]) of
                                                                                                            true ->
                                                                                                                xa_air_opt_l_fabs_box_ret_p(B1, Fvar);
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                            false -> nil
                                                                                        end;
                                                                                    false -> nil
                                                                                end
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

%% True when `blk` is a bare `(ret sb)` block entered solely as the non-nil return arm of a verified nil-check block.
% local
xa_air_opt_l_fabs_sb_ret_blk_p(Blk, Fvar, Sb, Blocks, Blkidx, PredCnt) ->
    Tm = xa_air_blk_term(Blk),
    case (al_len(xa_air_blk_insts(Blk)) =:= 0) of
        true ->
            case (not (Tm =:= nil orelse Tm =:= [])) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "ret") of
                        true ->
                            case (xa_air_term_args(Tm) =:= [[var, Sb]]) of
                                true ->
                                    xa_air_opt_l_fabs_any_nil_check_for_p(
                                        Blocks,
                                        0,
                                        al_len(Blocks),
                                        xa_air_blk_name(Blk),
                                        Fvar,
                                        Sb,
                                        Blkidx,
                                        PredCnt
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when some block.
% local
% -spec xa_air_opt_l_fabs_any_nil_check_for_p(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fabs_any_nil_check_for_p(Blocks, B, Nb, Rname, Fvar, Sb, Blkidx, PredCnt) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            case ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
                (xa_air_v_op_arg1(al_nth(2, Ta)) =:= Rname) andalso
                al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(Blk, Fvar, Sb, Blocks, Blkidx, PredCnt))) of
                true -> true;
                false ->
                    xa_air_opt_l_fabs_any_nil_check_for_p(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Rname,
                        Fvar,
                        Sb,
                        Blkidx,
                        PredCnt
                    )
            end
    end.

%% Collects paired `(f64-param . val-param)` targets receiving `(fvar . sb)` across `blk-ref`s, or `'bad` on any other use.
% local
% -spec xa_air_opt_l_fabs_sb_scan(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fabs_sb_scan(Blocks, B, Nb, Blkidx, PredCnt, Fvar, Sb, Wl) ->
    case (B >= Nb) of
        true -> Wl;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            UsedI = xa_air_opt_l_fabs_insts_has_p(Insts, 0, Ni, Sb),
            case (al_truthy(UsedI) andalso
                (not al_truthy(xa_air_opt_l_fabs_nil_check_blk_p(Blk, Fvar, Sb, Blocks, Blkidx, PredCnt)))) of
                true -> bad;
                false -> case al_truthy(UsedI) of
                    true -> xa_air_opt_l_fabs_sb_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, Fvar, Sb, Wl);
                    false -> case al_truthy(xa_air_opt_l_fabs_sb_ret_blk_p(Blk, Fvar, Sb, Blocks, Blkidx, PredCnt)) of
                        true -> xa_air_opt_l_fabs_sb_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, Fvar, Sb, Wl);
                        false -> Term = xa_air_blk_term(Blk),
                        Op = case (Term =:= nil orelse Term =:= []) of
                            true -> "";
                            false -> xa_air_opt_licm_opstr(xa_air_term_op(Term))
                        end,
                        As = case (Term =:= nil orelse Term =:= []) of
                            true -> nil;
                            false -> xa_air_term_args(Term)
                        end,
                        case ((Term =:= nil orelse Term =:= []) orelse (Op =:= "jump") orelse (Op =:= "br")) of
                            true -> Wl1 = xa_air_opt_l_fabs_sb_brefs(As, Fvar, Sb, Blocks, Blkidx, Wl),
                            case (Wl1 =:= bad) of
                                true -> bad;
                                false -> xa_air_opt_l_fabs_sb_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, Fvar, Sb, Wl1)
                            end;
                            false -> case al_truthy(xa_air_opt_licm_str_in_p(Sb, xa_air_opt_licm_term_vars(As, nil))) of
                                true -> bad;
                                false -> xa_air_opt_l_fabs_sb_scan(Blocks, al_wrap((B + 1)), Nb, Blkidx, PredCnt, Fvar, Sb, Wl)
                            end
                        end
                    end
                end
            end
    end.

%% True when any instruction.
% local
% -spec xa_air_opt_l_fabs_insts_has_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_l_fabs_insts_has_p(Insts, I, N, Vn) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_l_fabs_ops_has_p(xa_air_inst_args(al_at(Insts, I)), Vn)) of
            true -> true;
            false -> xa_air_opt_l_fabs_insts_has_p(Insts, al_wrap((I + 1)), N, Vn)
        end
    end.

%% Finds an `f64` block parameter receiving `(var fvar)` on an edge, else nil.
% local
xa_air_opt_l_fabs_find_fparam(Bargs, Params, Fvar) ->
    case ((Bargs =:= nil orelse Bargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Bargs)) =:= var) andalso
            (xa_air_v_op_arg1(al_car(Bargs)) =:= Fvar) andalso
            (xa_air_v_param_type(al_car(Params)) =:= "f64")) of
            true -> xa_air_v_param_name(al_car(Params));
            false -> xa_air_opt_l_fabs_find_fparam(al_cdr(Bargs), al_cdr(Params), Fvar)
        end
    end.

%% Collects paired `(f64 . val)` block params receiving `(fvar . sb)` across `blk-ref` operands.
% local
xa_air_opt_l_fabs_sb_brefs(Args, Fvar, Sb, Blocks, Blkidx, Wl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Wl;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'blk-ref') of
            true -> Tid = maps:get(xa_air_v_op_arg1(al_car(Args)), Blkidx, nil),
            Tblk = case (Tid =:= nil orelse Tid =:= []) of
                true -> nil;
                false -> al_at(Blocks, Tid)
            end,
            Bargs = xa_air_v_op_arg2(al_car(Args)),
            Ps = case (Tblk =:= nil orelse Tblk =:= []) of
                true -> nil;
                false -> xa_air_blk_params(Tblk)
            end,
            Pf = case (Tblk =:= nil orelse Tblk =:= []) of
                true -> nil;
                false -> xa_air_opt_l_fabs_find_fparam(Bargs, Ps, Fvar)
            end,
            R = case (Tblk =:= nil orelse Tblk =:= []) of
                true -> bad;
                false -> xa_air_opt_l_fabs_sb_params(Bargs, Ps, Sb, Pf, Wl)
            end,
            case (R =:= bad) of
                true -> bad;
                false -> xa_air_opt_l_fabs_sb_brefs(al_cdr(Args), Fvar, Sb, Blocks, Blkidx, R)
            end;
            false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso (xa_air_v_op_arg1(al_car(Args)) =:= Sb)) of
                true -> bad;
                false -> xa_air_opt_l_fabs_sb_brefs(al_cdr(Args), Fvar, Sb, Blocks, Blkidx, Wl)
            end
        end
    end.

%% Collects paired `(pf . val-param)` entries for every `val` param receiving `sb` in one edge argument list.
% local
xa_air_opt_l_fabs_sb_params(Bargs, Params, Sb, Pf, Wl) ->
    case ((Bargs =:= nil orelse Bargs =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> Wl;
        false -> case ((xa_air_v_op_tag(al_car(Bargs)) =:= var) andalso (xa_air_v_op_arg1(al_car(Bargs)) =:= Sb)) of
            true -> case ((not (Pf =:= nil orelse Pf =:= [])) andalso (xa_air_v_param_type(al_car(Params)) =:= "val")) of
                true ->
                    xa_air_opt_l_fabs_sb_params(
                        al_cdr(Bargs),
                        al_cdr(Params),
                        Sb,
                        Pf,
                        al_cons(al_cons(Pf, xa_air_v_param_name(al_car(Params))), Wl)
                    );
                false -> bad
            end;
            false -> xa_air_opt_l_fabs_sb_params(al_cdr(Bargs), al_cdr(Params), Sb, Pf, Wl)
        end
    end.

%% True when every `(fvar . sb)` pair is strictly a shadow-box phi only checked against `nil` before boxing `fvar`.
% local
% -spec xa_air_opt_l_fabs_shadow_nil_p(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_l_fabs_shadow_nil_p(Wl, Seen, Blocks, Blkidx, PredCnt, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> It = al_car(Wl),
            Fv = al_car(It),
            Sb = al_cdr(It),
            Sk = (Fv ++ "|" ++ Sb),
            case maps:is_key(Sk, Seen) of
                true -> xa_air_opt_l_fabs_shadow_nil_p(al_cdr(Wl), Seen, Blocks, Blkidx, PredCnt, Fuel);
                false ->
                    R = xa_air_opt_l_fabs_sb_scan(Blocks, 0, al_len(Blocks), Blkidx, PredCnt, Fv, Sb, al_cdr(Wl)),
                    case (R =:= bad) of
                        true -> nil;
                        false ->
                            xa_air_opt_l_fabs_shadow_nil_p(
                                R,
                                al_put(Seen, Sk, true),
                                Blocks,
                                Blkidx,
                                PredCnt,
                                al_wrap((Fuel - 1))
                            )
                    end
            end
        end
    end.

%% Matches Pattern A (2-arm `x < 0 ? 0 - x : x` with `fcmp`-only uses) or Pattern B.
% local
xa_air_opt_l_fabs_match(Blk, Blocks, Blkidx, Valtbl, PredCnt) ->
    Term = xa_air_blk_term(Blk),
    Ta = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Term)) =:= "br")) of
        true -> xa_air_term_args(Term);
        false -> nil
    end,
    Cvar = case ((xa_list_len(Ta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
        (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref')) of
        true -> xa_air_v_op_arg1(al_nth(0, Ta));
        false -> nil
    end,
    Insts = xa_air_blk_insts(Blk),
    Ci = case (Cvar =:= nil orelse Cvar =:= []) of
        true -> nil;
        false -> xa_air_opt_l_fmm_def(Insts, al_wrap((al_len(Insts) - 1)), Cvar)
    end,
    Xz = xa_air_opt_l_fabs_match_cmp(Ci, "olt", Valtbl, Blocks),
    Tref = case (Xz =:= nil orelse Xz =:= []) of
        true -> nil;
        false -> al_nth(1, Ta)
    end,
    Fref = case (Xz =:= nil orelse Xz =:= []) of
        true -> nil;
        false -> al_nth(2, Ta)
    end,
    Tid = case ((not (Tref =:= nil orelse Tref =:= [])) andalso al_null(xa_air_v_op_arg2(Tref))) of
        true -> maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil);
        false -> nil
    end,
    Tblk = case ((not (Tid =:= nil orelse Tid =:= [])) andalso
        (not (Tid =:= xa_air_blk_id(Blk))) andalso
        (maps:get(Tid, PredCnt, nil) =:= 1) andalso
        al_null(xa_air_blk_params(al_at(Blocks, Tid)))) of
        true -> al_at(Blocks, Tid);
        false -> nil
    end,
    case (Tblk =:= nil orelse Tblk =:= []) of
        true -> nil;
        false ->
            X = al_car(Xz),
            Z = al_cdr(Xz),
            Tins = xa_air_blk_insts(Tblk),
            Tni = al_len(Tins),
            Ttm = xa_air_blk_term(Tblk),
            Tjump = ((not (Ttm =:= nil orelse Ttm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Ttm)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Ttm)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Ttm))) =:= 'blk-ref')),
            Tjref = case al_truthy(Tjump) of
                true -> al_car(xa_air_term_args(Ttm));
                false -> nil
            end,
            Nx = case (al_truthy(Tjump) andalso (Tni >= 1) andalso (Tni =< 2)) of
                true -> xa_air_opt_l_fabs_fsub_dst(al_at(Tins, 0), X, Z);
                false -> nil
            end,
            case (Nx =:= nil orelse Nx =:= []) of
                true -> nil;
                false -> case ((Tni =:= 1) andalso (xa_air_v_op_arg1(Tjref) =:= xa_air_v_op_arg1(Fref))) of
                    true -> Pos = xa_air_opt_l_fabs_diff_pos(xa_air_v_op_arg2(Tjref), xa_air_v_op_arg2(Fref), Nx, X, 0, -1),
                    Jid = case (Pos >= 0) of
                        true -> maps:get(xa_air_v_op_arg1(Tjref), Blkidx, nil);
                        false -> nil
                    end,
                    Jp = case (Jid =:= nil orelse Jid =:= []) of
                        true -> nil;
                        false -> al_nth(Pos, xa_air_blk_params(al_at(Blocks, Jid)))
                    end,
                    case ((not (Jp =:= nil orelse Jp =:= [])) andalso
                        (xa_air_v_param_type(Jp) =:= "f64") andalso
                        al_truthy(xa_air_opt_l_fabs_fcmp_only_p([xa_air_v_param_name(Jp)], #{}, Blocks, Blkidx, 64))) of
                        true -> [a, X, xa_air_v_op_arg1(Tjref), xa_air_v_op_arg2(Fref), Pos];
                        false -> nil
                    end;
                    false -> case al_null(xa_air_v_op_arg2(Fref)) of
                        true -> xa_air_opt_l_fabs_match_b(
                            xa_air_blk_id(Blk),
                            Tid,
                            X,
                            Z,
                            Nx,
                            Tins,
                            Tni,
                            Tjref,
                            Fref,
                            Blocks,
                            Blkidx,
                            Valtbl,
                            PredCnt
                        );
                        false -> nil
                    end
                end
            end
    end.

%% True when `zblk`'s 1-inst shadow-box value `zb` is either `(h.const nil)` or a proven `+0.0` `(h.const (data ...))`.
% local
xa_air_opt_l_fabs_zbox_ok_p(Zblk, Zargs) ->
    case (not ((is_list(Zargs) andalso Zargs =/= []) andalso
        al_pairp(al_cdr(Zargs)) andalso
        al_null(al_cdr(al_cdr(Zargs))) andalso
        (xa_air_v_op_tag(al_nth(1, Zargs)) =:= var))) of
        true -> nil;
        false ->
            Zins = xa_air_blk_insts(Zblk),
            Zni = al_len(Zins),
            Zbv = xa_air_v_op_arg1(al_nth(1, Zargs)),
            case (not (Zni =:= 1)) of
                true -> nil;
                false ->
                    I0 = al_at(Zins, 0),
                    As = xa_air_inst_args(I0),
                    case (xa_air_sroa_dst1(I0) =:= Zbv) of
                        true ->
                            case (xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "h.const") of
                                true ->
                                    case (is_list(As) andalso As =/= []) of
                                        true ->
                                            case (xa_air_v_op_tag(al_car(As)) =:= 'imm-nil') of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    case (xa_air_v_op_tag(al_car(As)) =:= 'imm-data') of
                                                        true ->
                                                            xa_air_v_has_attr_p(xa_air_inst_attrs(I0), "f64-zero");
                                                        false -> nil
                                                    end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Matches Pattern B (`els_blk` testing `x == 0.0` -> `zero_blk` -> `J`) and checks NaN non-escape + shadow box.
% local
% -spec xa_air_opt_l_fabs_match_b(integer(), integer(), any(), any(), any(), list(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fabs_match_b(Bid, Tid, X, Z, Nx, Tins, Tni, Tjref, Fref, Blocks, Blkidx, Valtbl, PredCnt) ->
    Fid = maps:get(xa_air_v_op_arg1(Fref), Blkidx, nil),
    Fblk = case ((not (Fid =:= nil orelse Fid =:= [])) andalso
        (not (Fid =:= Bid)) andalso
        (not (Fid =:= Tid)) andalso
        (maps:get(Fid, PredCnt, nil) =:= 1) andalso
        al_null(xa_air_blk_params(al_at(Blocks, Fid)))) of
        true -> al_at(Blocks, Fid);
        false -> nil
    end,
    Fins = case (Fblk =:= nil orelse Fblk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Fblk)
    end,
    Fni = case (Fins =:= nil orelse Fins =:= []) of
        true -> 0;
        false -> al_len(Fins)
    end,
    Ftm = case (Fblk =:= nil orelse Fblk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Fblk)
    end,
    Fta = case ((not (Ftm =:= nil orelse Ftm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Ftm)) =:= "br")) of
        true -> xa_air_term_args(Ftm);
        false -> nil
    end,
    EqXz = case ((Fni >= 1) andalso
        (Fni =< 2) andalso
        (xa_list_len(Fta) =:= 3) andalso
        (xa_air_v_op_tag(al_nth(0, Fta)) =:= var)) of
        true -> xa_air_opt_l_fabs_match_cmp(al_at(Fins, 0), "oeq", Valtbl, Blocks);
        false -> nil
    end,
    C2v = case (EqXz =:= nil orelse EqXz =:= []) of
        true -> nil;
        false -> xa_air_sroa_dst1(al_at(Fins, 0))
    end,
    Zref = case ((not (C2v =:= nil orelse C2v =:= [])) andalso
        (xa_air_v_op_arg1(al_nth(0, Fta)) =:= C2v) andalso
        (al_car(EqXz) =:= X) andalso
        (al_cdr(EqXz) =:= Z) andalso
        (xa_air_v_op_tag(al_nth(1, Fta)) =:= 'blk-ref') andalso
        al_null(xa_air_v_op_arg2(al_nth(1, Fta))) andalso
        (xa_air_v_op_tag(al_nth(2, Fta)) =:= 'blk-ref')) of
        true -> al_nth(1, Fta);
        false -> nil
    end,
    Jnm = xa_air_v_op_arg1(Tjref),
    Zid = case ((not (Zref =:= nil orelse Zref =:= [])) andalso (xa_air_v_op_arg1(al_nth(2, Fta)) =:= Jnm)) of
        true -> maps:get(xa_air_v_op_arg1(Zref), Blkidx, nil);
        false -> nil
    end,
    Zblk = case ((not (Zid =:= nil orelse Zid =:= [])) andalso
        (not (Zid =:= Bid)) andalso
        (not (Zid =:= Tid)) andalso
        (not (Zid =:= Fid)) andalso
        (maps:get(Zid, PredCnt, nil) =:= 1) andalso
        al_null(xa_air_blk_params(al_at(Blocks, Zid)))) of
        true -> al_at(Blocks, Zid);
        false -> nil
    end,
    Ztm = case (Zblk =:= nil orelse Zblk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Zblk)
    end,
    Zjref = case ((not (Ztm =:= nil orelse Ztm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Ztm)) =:= "jump") andalso
        al_pairp(xa_air_term_args(Ztm)) andalso
        (xa_air_v_op_tag(al_car(xa_air_term_args(Ztm))) =:= 'blk-ref')) of
        true -> al_car(xa_air_term_args(Ztm));
        false -> nil
    end,
    Jid = case ((not (Zjref =:= nil orelse Zjref =:= [])) andalso (xa_air_v_op_arg1(Zjref) =:= Jnm)) of
        true -> maps:get(Jnm, Blkidx, nil);
        false -> nil
    end,
    Jps = case (Jid =:= nil orelse Jid =:= []) of
        true -> nil;
        false -> xa_air_blk_params(al_at(Blocks, Jid))
    end,
    case (Jps =:= nil orelse Jps =:= []) of
        true -> nil;
        false -> case ((Tni =:= 1) andalso
            (Fni =:= 1) andalso
            (al_len(xa_air_blk_insts(Zblk)) =:= 0) andalso
            (xa_list_len(Jps) =:= 1) andalso
            (xa_air_v_param_type(al_car(Jps)) =:= "f64") andalso
            (xa_air_v_op_arg2(Tjref) =:= [[var, Nx]]) andalso
            (xa_air_v_op_arg2(al_nth(2, Fta)) =:= [[var, X]]) andalso
            (xa_air_v_op_arg2(Zjref) =:= [[var, Z]]) andalso
            al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(Blocks, 0, al_len(Blocks), xa_air_v_param_name(al_car(Jps))))) of
            true -> [b1, X, Jnm, nil, 0];
            false -> case ((Tni =:= 2) andalso
                (Fni =:= 2) andalso
                (al_len(xa_air_blk_insts(Zblk)) =:= 1) andalso
                (xa_list_len(Jps) =:= 2) andalso
                (xa_air_v_param_type(al_nth(0, Jps)) =:= "f64") andalso
                (xa_air_v_param_type(al_nth(1, Jps)) =:= "val") andalso
                al_truthy(begin
                    Tn = xa_air_opt_l_fabs_nil_dst(al_at(Tins, 1)),
                    Fn = xa_air_opt_l_fabs_nil_dst(al_at(Fins, 1)),
                    case (not (Tn =:= nil orelse Tn =:= [])) of
                        true ->
                            case (not (Fn =:= nil orelse Fn =:= [])) of
                                true ->
                                    case (xa_air_v_op_arg2(Tjref) =:= [[var, Nx], [var, Tn]]) of
                                        true ->
                                            case (xa_air_v_op_arg2(al_nth(2, Fta)) =:= [[var, X], [var, Fn]]) of
                                                true ->
                                                    case al_pairp(xa_air_v_op_arg2(Zjref)) of
                                                        true ->
                                                            case (al_car(xa_air_v_op_arg2(Zjref)) =:= [var, Z]) of
                                                                true ->
                                                                    xa_air_opt_l_fabs_zbox_ok_p(Zblk, xa_air_v_op_arg2(Zjref));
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
                end) andalso
                al_truthy(xa_air_opt_l_fabs_no_nan_blks_p(Blocks, 0, al_len(Blocks), xa_air_v_param_name(al_nth(0, Jps)))) andalso
                al_truthy(xa_air_opt_l_fabs_shadow_nil_p(
                    [al_cons(xa_air_v_param_name(al_nth(0, Jps)), xa_air_v_param_name(al_nth(1, Jps)))],
                    #{},
                    Blocks,
                    Blkidx,
                    PredCnt,
                    64
                ))) of
                true -> [b2, X, Jnm, nil, 0];
                false -> nil
            end
        end
    end.

%% Emits branchless sign-bit clear (`l.bitcast i64`, `l.and 0x7fffffffffffffff`, `l.bitcast f64`) on block `blk`.
% local
xa_air_opt_l_fabs_rewrite(Blk, M, Valtbl, Taken) ->
    Kind = al_nth(0, M),
    X = al_nth(1, M),
    Jnm = al_nth(2, M),
    Vi = xa_air_opt_licm_fresh("fa_i", "_", 0, Valtbl, Taken),
    T1 = al_put(Taken, Vi, true),
    Va = xa_air_opt_licm_fresh("fa_a", "_", 0, Valtbl, T1),
    T2 = al_put(T1, Va, true),
    Vr = xa_air_opt_licm_fresh("fa_r", "_", 0, Valtbl, T2),
    T3 = al_put(T2, Vr, true),
    Vn = case (Kind =:= b2) of
        true -> xa_air_opt_licm_fresh("fa_n", "_", 0, Valtbl, T3);
        false -> nil
    end,
    T4 = case (Vn =:= nil orelse Vn =:= []) of
        true -> T3;
        false -> al_put(T3, Vn, true)
    end,
    I1 = xa_air_mk_inst([[Vi, "i64"]], "l.bitcast", [['imm-type', "i64"], [var, X]], nil, nil, nil),
    I2 = xa_air_mk_inst([[Va, "i64"]], "l.and", [[var, Vi], ['imm-i', 9223372036854775807]], nil, nil, nil),
    I3 = xa_air_mk_inst([[Vr, "f64"]], "l.bitcast", [['imm-type', "f64"], [var, Va]], nil, nil, nil),
    Added = case (Vn =:= nil orelse Vn =:= []) of
        true -> [I1, I2, I3];
        false -> [I1, I2, I3, xa_air_mk_inst([[Vn, "val"]], "h.const", [['imm-nil']], nil, nil, nil)]
    end,
    Jargs = case (Kind =:= a) of
        true -> xa_air_opt_l_fabs_set_nth(al_nth(3, M), al_nth(4, M), [var, Vr], 0, nil);
        false -> case (Kind =:= b1) of
            true -> [[var, Vr]];
            false -> [[var, Vr], [var, Vn]]
        end
    end,
    Insts = xa_air_blk_insts(Blk),
    Nblk = xa_air_mk_blk(
        xa_air_blk_id(Blk),
        xa_air_blk_name(Blk),
        xa_air_blk_params(Blk),
        xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), Added, nil),
        xa_air_mk_term("jump", [['blk-ref', Jnm, Jargs]], nil, nil),
        xa_air_blk_attrs(Blk)
    ),
    al_cons(Nblk, T4).

%% Scans blocks `b..nb-1` rewriting every verified branchless `f64-abs` diamond.
% local
% -spec xa_air_opt_l_fabs_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_fabs_scan(Blocks, B, Nb, Blkidx, Valtbl, PredCnt, Taken, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            M = xa_air_opt_l_fabs_match(Blk, Blocks, Blkidx, Valtbl, PredCnt),
            case (M =:= nil orelse M =:= []) of
                true ->
                    xa_air_opt_l_fabs_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        PredCnt,
                        Taken,
                        al_cons(Blk, Acc),
                        Chg
                    );
                false ->
                    Rw = xa_air_opt_l_fabs_rewrite(Blk, M, Valtbl, Taken),
                    xa_air_opt_l_fabs_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        PredCnt,
                        al_cdr(Rw),
                        al_cons(al_car(Rw), Acc),
                        true
                    )
            end
    end.

%% Counts incoming CFG edges per block id across.
% local
% !unique: Pm: !map, -> !map
% -spec xa_air_opt_l_fabs_count_preds(list(), integer(), integer(), any(), map()) -> map().
xa_air_opt_l_fabs_count_preds(Blocks, B, Nb, Blkidx, Pm) ->
    case (B >= Nb) of
        true -> Pm;
        false ->
            Tm = xa_air_blk_term(al_at(Blocks, B)),
            xa_air_opt_l_fabs_count_preds(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                case (Tm =:= nil orelse Tm =:= []) of
                    true -> Pm;
                    false -> xa_air_opt_l_dp_count_ops(xa_air_term_args(Tm), Blkidx, Pm)
                end
            )
    end.

%% `-O2` branchless `f64-abs` lowering.
xa_air_opt_l_fabs_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 3) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks)) orelse
        (not al_truthy(xa_air_opt_l_fabs_has_fcmp_p(Blocks, 0, Nb)))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            Pc = xa_air_opt_l_fabs_count_preds(Blocks, 0, Nb, Blkidx, #{}),
            R = xa_air_opt_l_fabs_scan(Blocks, 0, Nb, Blkidx, Valtbl, Pc, #{}, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(Fn, al_car(R))))
            end
    end.

%% Matches a 2-instruction upper-bound check block.
% local
xa_air_opt_l_ubnd_match_b2(Blk) ->
    Insts = xa_air_blk_insts(Blk),
    Tm = xa_air_blk_term(Blk),
    case (not (al_null(xa_air_blk_params(Blk)) andalso
        (al_len(Insts) =:= 2) andalso
        (not (Tm =:= nil orelse Tm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            Ik = xa_air_sroa_dst1(I0),
            C2 = xa_air_sroa_dst1(I1),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            Ta = xa_air_term_args(Tm),
            case (not ((not (Ik =:= nil orelse Ik =:= [])) andalso
                (not (C2 =:= nil orelse C2 =:= [])) andalso
                al_null(xa_air_inst_attrs(I0)) andalso
                al_null(xa_air_inst_attrs(I1)) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(I0)) =:= "l.add") andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(I1)) =:= "l.ult") andalso
                (xa_list_len(A0) =:= 2) andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_list_len(Ta) =:= 3) andalso
                (al_nth(0, Ta) =:= [var, C2]) andalso
                (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
                (al_nth(0, A1) =:= [var, Ik]) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var))) of
                true -> nil;
                false ->
                    P0 = al_nth(0, A0),
                    P1 = al_nth(1, A0),
                    Ivk = case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= 'imm-i')) of
                        true -> al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1));
                        false -> case ((xa_air_v_op_tag(P0) =:= 'imm-i') andalso (xa_air_v_op_tag(P1) =:= var)) of
                            true -> al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0));
                            false -> nil
                        end
                    end,
                    case ((not (Ivk =:= nil orelse Ivk =:= [])) andalso
                        is_number(al_cdr(Ivk)) andalso
                        (not is_float(al_cdr(Ivk))) andalso
                        al_truthy(xa_air_l_fixnum_fits(al_cdr(Ivk))) andalso
                        (al_cdr(Ivk) >= 1) andalso
                        (al_cdr(Ivk) =< 64)) of
                        true -> [al_car(Ivk), al_cdr(Ivk), xa_air_v_op_arg1(al_nth(1, A1)), Ik, C2, al_nth(1, Ta), al_nth(2, Ta)];
                        false -> nil
                    end
            end
    end.

%% Fast scan: true when any block.
% local
% -spec xa_air_opt_l_ubnd_has_cand_p(list(), integer(), integer()) -> any().
xa_air_opt_l_ubnd_has_cand_p(Blocks, B, Nb) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (not al_null(xa_air_opt_l_ubnd_match_b2(al_at(Blocks, B)))) of
            true -> true;
            false -> xa_air_opt_l_ubnd_has_cand_p(Blocks, al_wrap((B + 1)), Nb)
        end
    end.

%% Runs the KB abstract walk on `fn` and returns its `av-m` map (`var -> (src s m lo hi)`).
% local
xa_air_opt_l_run_kb_av(Blocks, Blkidx, Valtbl) ->
    Rr = xa_air_opt_blks_rpo_opt(Blocks, Blkidx, nil),
    Rpo = al_car(Rr),
    Rn = al_cdr(Rr),
    BackM = xa_air_opt_kb_back(Rpo, Blocks, Rn, Blkidx, #{}),
    Wr = xa_air_opt_kb_walk(Rpo, Blocks, Blkidx, Rn, Valtbl, #{}, #{}, #{}, #{}, #{}, BackM, #{}, nil),
    al_car(Wr).

%% Returns a proven non-negative upper bound `<= max-hi` from KB abstract value `(src s m lo hi)`, using.
% local
xa_air_opt_l_kb_nonneg_hi(Av, MaxHi) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false ->
            M = al_nth(2, Av),
            Lo0 = al_nth(3, Av),
            Hi0 = al_nth(4, Av),
            MOk = (is_number(M) andalso (not is_float(M)) andalso (M >= 0)),
            LoOk = (is_number(Lo0) andalso (not is_float(Lo0))),
            HiOk = (is_number(Hi0) andalso (not is_float(Hi0))),
            Lo = case (al_truthy(LoOk) andalso (Lo0 >= 0)) of
                true -> Lo0;
                false -> case al_truthy(MOk) of
                    true -> 0;
                    false -> nil
                end
            end,
            Hi = case (al_truthy(HiOk) andalso al_truthy(MOk)) of
                true -> case (Hi0 < M) of
                    true -> Hi0;
                    false -> M
                end;
                false -> case al_truthy(HiOk) of
                    true -> Hi0;
                    false -> case al_truthy(MOk) of
                        true -> M;
                        false -> nil
                    end
                end
            end,
            case ((not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                (Lo >= 0) andalso
                (Hi >= Lo) andalso
                (Hi =< MaxHi)) of
                true -> Hi;
                false -> nil
            end
    end.

%% Scans blocks `b..nb-1` fusing redundant `br (l.ult idx slen) B2 Trap` + `B2: br (l.ult (idx+K) slen) B_load Trap`.
% local
% -spec xa_air_opt_l_ubnd_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_ubnd_scan(Blocks, B, Nb, Blkidx, Valtbl, PredCnt, AvM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            B2id = case ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Ta))) andalso
                (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref')) of
                true -> maps:get(xa_air_v_op_arg1(al_nth(1, Ta)), Blkidx, nil);
                false -> nil
            end,
            B2 = case ((not (B2id =:= nil orelse B2id =:= [])) andalso
                (not (B2id =:= B)) andalso
                (maps:get(B2id, PredCnt, nil) =:= 1)) of
                true -> al_at(Blocks, B2id);
                false -> nil
            end,
            M2 = case (B2 =:= nil orelse B2 =:= []) of
                true -> nil;
                false -> xa_air_opt_l_ubnd_match_b2(B2)
            end,
            Insts = xa_air_blk_insts(Blk),
            C1i = case (M2 =:= nil orelse M2 =:= []) of
                true -> nil;
                false -> xa_air_opt_l_fmm_def_inst(xa_air_v_op_arg1(al_nth(0, Ta)), Blocks, Valtbl)
            end,
            Ok = ((not (M2 =:= nil orelse M2 =:= [])) andalso
                (not (C1i =:= nil orelse C1i =:= [])) andalso
                al_null(xa_air_inst_attrs(C1i)) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(C1i)) =:= "l.ult") andalso
                (xa_air_inst_args(C1i) =:= [[var, al_nth(0, M2)], [var, al_nth(2, M2)]]) andalso
                (al_nth(6, M2) =:= al_nth(2, Ta)) andalso
                (not al_null(xa_air_opt_l_kb_nonneg_hi(maps:get(al_nth(0, M2), AvM, nil), 4611686018427387903))) andalso
                (not al_truthy(xa_air_opt_l_ubnd_used_outside_p(Blocks, 0, Nb, B2id, al_nth(3, M2), al_nth(4, M2))))),
            case (not al_truthy(Ok)) of
                true ->
                    xa_air_opt_l_ubnd_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        PredCnt,
                        AvM,
                        al_cons(Blk, Acc),
                        Chg
                    );
                false ->
                    B2i = xa_air_blk_insts(B2),
                    Nblk = xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        xa_air_opt_licm_vec_append(Insts, 0, al_len(Insts), [al_at(B2i, 0), al_at(B2i, 1)], nil),
                        xa_air_blk_term(B2),
                        xa_air_blk_attrs(Blk)
                    ),
                    xa_air_opt_l_ubnd_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        PredCnt,
                        AvM,
                        al_cons(Nblk, Acc),
                        true
                    )
            end
    end.

%% True when either `v1` or `v2` (defined in block `skip-b`) is referenced in any other block.
% local
% -spec xa_air_opt_l_ubnd_used_outside_p(list(), integer(), integer(), integer(), any(), any()) -> any().
xa_air_opt_l_ubnd_used_outside_p(Blocks, B, Nb, SkipB, V1, V2) ->
    case (B >= Nb) of
        true -> nil;
        false -> case (B =:= SkipB) of
            true -> xa_air_opt_l_ubnd_used_outside_p(Blocks, al_wrap((B + 1)), Nb, SkipB, V1, V2);
            false -> Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Tm = xa_air_blk_term(Blk),
            Tvs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_opt_licm_term_vars(xa_air_term_args(Tm), nil)
            end,
            case (al_truthy(xa_air_opt_l_fabs_insts_has_p(Insts, 0, Ni, V1)) orelse
                al_truthy(xa_air_opt_l_fabs_insts_has_p(Insts, 0, Ni, V2)) orelse
                al_truthy(xa_air_opt_licm_str_in_p(V1, Tvs)) orelse
                al_truthy(xa_air_opt_licm_str_in_p(V2, Tvs))) of
                true -> true;
                false -> xa_air_opt_l_ubnd_used_outside_p(Blocks, al_wrap((B + 1)), Nb, SkipB, V1, V2)
            end
        end
    end.

%% `-O2` KnownBits double-bounds-check fusion.
xa_air_opt_l_ubnd_fuse_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 3) orelse
        (Nb > 1500) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks)) orelse
        (not al_truthy(xa_air_opt_l_ubnd_has_cand_p(Blocks, 0, Nb)))) of
        true -> Fn;
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            AvM = xa_air_opt_l_run_kb_av(Blocks, Blkidx, Valtbl),
            Pc = xa_air_opt_l_fabs_count_preds(Blocks, 0, Nb, Blkidx, #{}),
            R = xa_air_opt_l_ubnd_scan(Blocks, 0, Nb, Blkidx, Valtbl, Pc, AvM, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false -> xa_air_opt_dce_fn(xa_air_opt_prune_unreachable(xa_air_opt_rebuild_fn(Fn, al_car(R))))
            end
    end.

%% True when variable `v` is loop-invariant for header `h`.
% local
% -spec xa_air_opt_l_lut_inv_var_p(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_lut_inv_var_p(V, H, Body, Largs, Fx) ->
    Db = xa_air_opt_loop_dblk(V, Fx),
    case (Db =:= nil orelse Db =:= []) of
        true -> nil;
        false -> case (not maps:is_key(Db, Body)) of
            true -> true;
            false -> case (Db =:= H) of
                true -> Pi = xa_air_opt_bw_pidx(xa_air_blk_params(al_at(al_at(Fx, 0), H)), V, 0),
                case (not (Pi =:= nil orelse Pi =:= [])) of
                    true ->
                        case (is_list(Largs) andalso Largs =/= []) of
                            true ->
                                xa_air_opt_licm_all_pass_p(Largs, Pi, V);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Matches `len-op` as a direct `l.load` of an immutable string (`'str6`) or packed-vector (`'pvec3`) length word.
% local
% -spec xa_air_opt_l_lut_load_spec(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_lut_load_spec(LenOp, H, Body, Largs, Fx) ->
    case (not (xa_air_v_op_tag(LenOp) =:= var)) of
        true -> nil;
        false ->
            Valtbl = al_at(Fx, 2),
            Ins = xa_air_opt_loop_def(xa_air_v_op_arg1(LenOp), Fx),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Op =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, As))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, As)) =:= 'imm-i')) of
                true ->
                    V = xa_air_v_op_arg1(al_nth(1, As)),
                    Off = xa_air_v_op_arg1(al_nth(2, As)),
                    Fs = xa_air_v_val_facts(V, Valtbl),
                    case (not al_truthy(xa_air_opt_l_lut_inv_var_p(V, H, Body, Largs, Fx))) of
                        true -> nil;
                        false -> case ((Off =:= 6) andalso al_truthy(xa_air_opt_licm_str_kind_p(Fs))) of
                            true -> al_cons(V, str6);
                            false -> case ((Off =:= 3) andalso al_truthy(xa_air_opt_licm_pvec_kind_p(Fs))) of
                                true -> al_cons(V, pvec3);
                                false -> nil
                            end
                        end
                    end;
                false -> nil
            end
    end.

%% Matches `len-op` as an immutable length word of a loop-invariant string (`'str6`), packed vec (`'pvec3`).
% local
% -spec xa_air_opt_l_lut_len_spec(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_l_lut_len_spec(LenOp, H, Body, Largs, Fx) ->
    Direct = xa_air_opt_l_lut_load_spec(LenOp, H, Body, Largs, Fx),
    case (not (Direct =:= nil orelse Direct =:= [])) of
        true -> Direct;
        false -> case (not (xa_air_v_op_tag(LenOp) =:= var)) of
            true -> nil;
            false -> Ins = xa_air_opt_loop_def(xa_air_v_op_arg1(LenOp), Fx),
            Op = case (Ins =:= nil orelse Ins =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
            end,
            As = case (Ins =:= nil orelse Ins =:= []) of
                true -> nil;
                false -> xa_air_inst_args(Ins)
            end,
            case ((Op =:= "l.shl") andalso (xa_list_len(As) =:= 2) andalso (al_nth(1, As) =:= ['imm-i', 3])) of
                true ->
                    Sub = xa_air_opt_l_lut_load_spec(al_nth(0, As), H, Body, Largs, Fx),
                    case ((not (Sub =:= nil orelse Sub =:= [])) andalso (al_cdr(Sub) =:= pvec3)) of
                        true -> al_cons(al_car(Sub), pvec3s);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Computes KnownBits upper bound `hi >= 0` for index operand `idx-op` (including `(l.add X K)` over KB-bounded `X`).
% local
% -spec xa_air_opt_l_lut_idx_hi(any(), any(), any(), integer()) -> any().
xa_air_opt_l_lut_idx_hi(IdxOp, AvM, Fx, MaxHi) ->
    case (not (xa_air_v_op_tag(IdxOp) =:= var)) of
        true -> nil;
        false ->
            Vn = xa_air_v_op_arg1(IdxOp),
            H0 = xa_air_opt_l_kb_nonneg_hi(maps:get(Vn, AvM, nil), MaxHi),
            case (not (H0 =:= nil orelse H0 =:= [])) of
                true -> H0;
                false ->
                    Ins = xa_air_opt_loop_def(Vn, Fx),
                    Op = case (Ins =:= nil orelse Ins =:= []) of
                        true -> "";
                        false -> xa_air_opt_licm_opstr(xa_air_inst_op(Ins))
                    end,
                    As = case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Ins)
                    end,
                    case ((Op =:= "l.add") andalso (xa_list_len(As) =:= 2)) of
                        true ->
                            P0 = al_nth(0, As),
                            P1 = al_nth(1, As),
                            Vk = case ((xa_air_v_op_tag(P0) =:= var) andalso (xa_air_v_op_tag(P1) =:= 'imm-i')) of
                                true -> al_cons(xa_air_v_op_arg1(P0), xa_air_v_op_arg1(P1));
                                false -> case ((xa_air_v_op_tag(P0) =:= 'imm-i') andalso (xa_air_v_op_tag(P1) =:= var)) of
                                    true -> al_cons(xa_air_v_op_arg1(P1), xa_air_v_op_arg1(P0));
                                    false -> nil
                                end
                            end,
                            Hx = case ((not (Vk =:= nil orelse Vk =:= [])) andalso
                                is_number(al_cdr(Vk)) andalso
                                (not is_float(al_cdr(Vk))) andalso
                                al_truthy(xa_air_l_fixnum_fits(al_cdr(Vk))) andalso
                                (al_cdr(Vk) >= 0) andalso
                                (al_cdr(Vk) =< 65536)) of
                                true -> xa_air_opt_l_kb_nonneg_hi(maps:get(al_car(Vk), AvM, nil), MaxHi);
                                false -> nil
                            end,
                            case ((not (Hx =:= nil orelse Hx =:= [])) andalso ((Hx + al_cdr(Vk)) =< MaxHi)) of
                                true -> (Hx + al_cdr(Vk));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Collects KnownBits-bounded LUT bounds-check blocks in `bids` grouped by `container|form -> (v form umax bids)`.
% local
% -spec xa_air_opt_l_lut_collect(any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_opt_l_lut_collect(Bids, H, Body, Largs, Fx, AvM, Grp) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Grp;
        false ->
            B = al_car(Bids),
            Blk = al_at(al_at(Fx, 0), B),
            Tm = xa_air_blk_term(Blk),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            Ci = case ((xa_list_len(Ta) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Ta)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Ta)) =:= 'blk-ref') andalso
                (not (xa_air_v_op_arg1(al_nth(1, Ta)) =:= xa_air_v_op_arg1(al_nth(2, Ta))))) of
                true -> xa_air_opt_loop_def(xa_air_v_op_arg1(al_nth(0, Ta)), Fx);
                false -> nil
            end,
            Cas = case ((not (Ci =:= nil orelse Ci =:= [])) andalso
                al_null(xa_air_inst_attrs(Ci)) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Ci)) =:= "l.ult")) of
                true -> xa_air_inst_args(Ci);
                false -> nil
            end,
            Ls = case (xa_list_len(Cas) =:= 2) of
                true -> xa_air_opt_l_lut_len_spec(al_nth(1, Cas), H, Body, Largs, Fx);
                false -> nil
            end,
            Hi = case (Ls =:= nil orelse Ls =:= []) of
                true -> nil;
                false ->
                    xa_air_opt_l_lut_idx_hi(
                        al_nth(0, Cas),
                        AvM,
                        Fx,
                        case (al_cdr(Ls) =:= pvec3s) of
                            true -> 8388608;
                            false -> 1048576
                        end
                    )
            end,
            case (Hi =:= nil orelse Hi =:= []) of
                true -> xa_air_opt_l_lut_collect(al_cdr(Bids), H, Body, Largs, Fx, AvM, Grp);
                false ->
                    Gk = (al_car(Ls) ++ "|" ++ al_str(al_cdr(Ls))),
                    Old = maps:get(Gk, Grp, nil),
                    Ne = case (Old =:= nil orelse Old =:= []) of
                        true -> [al_car(Ls), al_cdr(Ls), Hi, [B]];
                        false ->
                            [
                                al_car(Ls),
                                al_cdr(Ls),
                                case (Hi > al_nth(2, Old)) of
                                    true -> Hi;
                                    false -> al_nth(2, Old)
                                end,
                                al_cons(B, al_nth(3, Old))
                            ]
                    end,
                    xa_air_opt_l_lut_collect(al_cdr(Bids), H, Body, Largs, Fx, AvM, al_put(Grp, Gk, Ne))
            end
    end.

%% Versions one natural loop header `h` for KnownBits-bounded LUT bounds checks, returning `new-fn` or nil.
% local
xa_air_opt_l_lut_try_hdr(H, Fn, Fx, AvM) ->
    Blocks = al_at(Fx, 0),
    PredsM = al_at(Fx, 3),
    Latches = maps:get(H, al_at(Fx, 6), nil),
    Body = xa_air_opt_licm_body_wl(Latches, al_put(#{}, H, true), PredsM, al_at(Fx, 7)),
    Bids = xa_air_opt_licm_body_order(al_at(Fx, 4), Body, nil),
    Outs = xa_air_opt_licm_outside_preds(maps:get(H, PredsM, nil), Body, nil),
    Hname = xa_air_blk_name(al_at(Blocks, H)),
    Pre = case ((is_list(Outs) andalso Outs =/= []) andalso al_null(al_cdr(Outs))) of
        true -> al_car(Outs);
        false -> nil
    end,
    case ((Pre =:= nil orelse Pre =:= []) orelse
        (xa_list_len(Bids) > 160) orelse
        (string_find(Hname, "_lut", 0) >= 0)) of
        true -> nil;
        false ->
            Lp = al_vec([H, Body, Bids, al_car(Latches), Pre, Hname, nil, nil]),
            Rg = xa_air_opt_loop_region(Lp, Fx),
            Defs = xa_air_opt_loop_defs(al_cdr(Rg), Blocks, #{}),
            OutUs = maps:keys(xa_air_opt_loop_out_uses(Blocks, 0, al_len(Blocks), al_car(Rg), Defs, #{})),
            case (not (OutUs =:= nil orelse OutUs =:= [])) of
                true -> nil;
                false ->
                    Largs = xa_air_opt_licm_edge_args(Latches, Blocks, Hname, nil),
                    Grp = xa_air_opt_l_lut_collect(Bids, H, Body, Largs, Fx, AvM, #{}),
                    Gs = xa_air_opt_l_lut_pick_groups(maps:keys(Grp), Grp, nil, 0, 0),
                    case (Gs =:= nil orelse Gs =:= []) of
                        true -> nil;
                        false ->
                            CkBids = xa_air_opt_l_lut_all_bids(Gs, nil),
                            Dk = xa_air_opt_loop_disp(Lp, Fx, #{}),
                            Am = al_at(Dk, 2),
                            Ms0 = xa_air_opt_loop_ms(al_at(Dk, 3)),
                            Ok = xa_air_opt_l_lut_emit_conds(Gs, Am, Ms0, nil, Fx),
                            Cl = xa_air_opt_loop_clone(
                                xa_air_opt_loop_cur_blks(al_cdr(Rg), #{}, Blocks, nil),
                                Fx,
                                "_lut",
                                al_at(al_cdr(Ok), 1)
                            ),
                            Bmap = al_at(Cl, 1),
                            Cblks = xa_air_opt_loop_force(al_at(Cl, 0), CkBids, Blocks, Bmap, 1),
                            Fh = maps:get(Hname, Bmap, nil),
                            Dps = xa_air_opt_loop_param_vars(al_at(Dk, 1), nil),
                            Dterm = xa_air_mk_term("br", [al_car(Ok), ['blk-ref', Fh, Dps], ['blk-ref', Hname, Dps]], nil, nil),
                            Dblk = xa_air_opt_loop_disp_blk(Dk, al_cdr(Ok), Dterm),
                            Nfn = xa_air_opt_loop_assemble(Fn, Fx, Lp, #{}, al_cons(Dblk, Cblks), al_at(Dk, 0)),
                            case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                                true -> Nfn;
                                false -> nil
                            end
                    end
            end
    end.

%% Walks loop headers trying LUT versioning; canonicalizes an entry header (block 0) on demand.
% local
xa_air_opt_l_lut_loop_hdrs(Hdrs, Fn, Fx, AvM) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            H = al_car(Hdrs),
            case (H =:= 0) of
                true ->
                    Fn1 = xa_air_opt_loop_canon_entry(Fn, Fx),
                    Fx1 = xa_air_opt_loop_fcx(Fn1),
                    case (Fx1 =:= nil orelse Fx1 =:= []) of
                        true -> nil;
                        false ->
                            Av1 = xa_air_opt_l_run_kb_av(al_at(Fx1, 0), al_at(Fx1, 1), al_at(Fx1, 2)),
                            R = xa_air_opt_l_lut_try_hdr(1, Fn1, Fx1, Av1),
                            case (not (R =:= nil orelse R =:= [])) of
                                true -> R;
                                false -> xa_air_opt_l_lut_loop_hdrs(al_cdr(Hdrs), Fn, Fx, AvM)
                            end
                    end;
                false ->
                    R_1 = xa_air_opt_l_lut_try_hdr(H, Fn, Fx, AvM),
                    case (not (R_1 =:= nil orelse R_1 =:= [])) of
                        true -> R_1;
                        false -> xa_air_opt_l_lut_loop_hdrs(al_cdr(Hdrs), Fn, Fx, AvM)
                    end
            end
    end.

%% `-O2` KnownBits-bounded LUT loop versioning.
xa_air_opt_l_lut_bce_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb < 3) orelse
        (Nb > 250) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) orelse
        (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks)) orelse
        (not al_truthy(xa_air_opt_bw_has_checks_p(Blocks, 0, 3)))) of
        true -> Fn;
        false ->
            Fx = xa_air_opt_loop_fcx(Fn),
            case (Fx =:= nil orelse Fx =:= []) of
                true -> Fn;
                false ->
                    AvM = xa_air_opt_l_run_kb_av(al_at(Fx, 0), al_at(Fx, 1), al_at(Fx, 2)),
                    Hdrs = xa_air_opt_licm_headers(al_at(Fx, 4), al_at(Fx, 6), nil),
                    R = xa_air_opt_l_lut_loop_hdrs(Hdrs, Fn, Fx, AvM),
                    case (R =:= nil orelse R =:= []) of
                        true -> Fn;
                        false -> xa_air_opt_l_fn_core(R)
                    end
            end
    end.

%% Pre-loop `-O2` AIR-L passes (branchless `f64-abs`, KB double-bounds-check fusion, KB LUT loop versioning).
xa_air_opt_l_o2_pre(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_opt_l_lut_bce_fn(xa_air_opt_l_ubnd_fuse_fn(xa_air_opt_l_fabs_fn(Fn)))
    end.

%% Post-loop `-O2` AIR-L passes (shift-through-bitwise factoring, 2-result `*.ovf` CSE, `l.loadx`/`l.storex` disp fold).
xa_air_opt_l_o2_post(Fn) ->
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false -> xa_air_opt_l_demanded_mask_fn(xa_air_opt_l_idx_disp_fn(xa_air_opt_l_ovf_cse_fn(xa_air_opt_l_shl_factor_fn(xa_air_opt_l_norm_idx_fn(Fn)))))
    end.

%% Extracts a single verified scalar/container fact ("fix" or (kind K)) from a `ret` operand, else nil.
% local
xa_air_opt_h_mv_op_fact(Opnd, Valtbl) ->
    Tag = xa_air_v_op_tag(Opnd),
    case (Tag =:= 'imm-i') of
        true -> V = xa_air_v_op_arg1(Opnd),
        case (is_number(V) andalso (not is_float(V)) andalso al_truthy(xa_air_l_fixnum_fits(V))) of
            true -> "fix";
            false -> nil
        end;
        false -> case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-t')) of
            true -> ["kind", "symbol"];
            false -> case (Tag =:= var) of
                true -> xa_air_opt_h_mv_pick_fact(xa_air_v_val_facts(xa_air_v_op_arg1(Opnd), Valtbl));
                false -> nil
            end
        end
    end.

%% Picks "fix" or a concrete container `(kind K)` from a verified AIR fact list, else nil.
% local
xa_air_opt_h_mv_pick_fact(Fl) ->
    case (Fl =:= nil orelse Fl =:= []) of
        true -> nil;
        false -> case (al_car(Fl) =:= "fix") of
            true -> "fix";
            false -> case (al_pairp(al_car(Fl)) andalso
                (al_car(al_car(Fl)) =:= "kind") andalso
                al_pairp(al_cdr(al_car(Fl))) andalso
                al_truthy(xa_air_opt_licm_str_in_p(
                    al_nth(1, al_car(Fl)),
                    [
                        "string",
                        "map",
                        "vec",
                        "f64-vec",
                        "i64-vec",
                        "i32-vec",
                        "f32-vec",
                        "u8-vec",
                        "strbuf",
                        "pair",
                        "symbol"
                    ]
                ))) of
                true -> al_car(Fl);
                false -> xa_air_opt_h_mv_pick_fact(al_cdr(Fl))
            end
        end
    end.

%% Lattice meet of two slot facts ('top = seed, nil = unknown, else exact fact match).
% local
xa_air_opt_h_mv_meet1(A, B) ->
    case (A =:= top) of
        true -> B;
        false -> case (B =:= top) of
            true -> A;
            false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                true -> nil;
                false -> case (A =:= B) of
                    true -> A;
                    false -> nil
                end
            end
        end
    end.

%% Elementwise meet of two equal-length slot fact lists.
% local
xa_air_opt_h_mv_meet(Xs, Ys, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_h_mv_meet(
                al_cdr(Xs),
                al_cdr(Ys),
                al_cons(xa_air_opt_h_mv_meet1(al_car(Xs), al_car(Ys)), Acc)
            )
    end.

%% Extracts per-slot facts for a `ret` operand list of length `nrets`.
% local
% -spec xa_air_opt_h_mv_ret_args(any(), any(), integer(), integer(), any()) -> any().
xa_air_opt_h_mv_ret_args(Args, Valtbl, I, Nrets, Acc) ->
    case (I >= Nrets) of
        true -> lists:reverse(Acc);
        false ->
            A = case (I < xa_list_len(Args)) of
                true -> al_nth(I, Args);
                false -> nil
            end,
            xa_air_opt_h_mv_ret_args(
                Args,
                Valtbl,
                al_wrap((I + 1)),
                Nrets,
                al_cons(case (A =:= nil orelse A =:= []) of
                    true -> nil;
                    false -> xa_air_opt_h_mv_op_fact(A, Valtbl)
                end, Acc)
            )
    end.

%% Per-slot facts for one returning terminator (`ret` or direct `tailcall`/`tailcall.u`), else nil.
% local
% -spec xa_air_opt_h_mv_term_facts(any(), any(), any(), integer()) -> any().
xa_air_opt_h_mv_term_facts(Term, Valtbl, Fm, Nrets) ->
    Op = al_str(xa_air_term_op(Term)),
    Args = xa_air_term_args(Term),
    case (Op =:= "ret") of
        true -> xa_air_opt_h_mv_ret_args(Args, Valtbl, 0, Nrets, nil);
        false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
            true -> Cn = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym')) of
                true -> al_str(xa_air_v_op_arg1(al_car(Args)));
                false -> nil
            end,
            Entry = case (Cn =:= nil orelse Cn =:= []) of
                true -> nil;
                false -> maps:get(Cn, Fm, nil)
            end,
            case ((not (Entry =:= nil orelse Entry =:= [])) andalso (xa_list_len(Entry) =:= Nrets)) of
                true -> Entry;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Visits blocks `b..nb-1` of one function meeting per-slot facts across returning exits (`trap` never returns).
% local
% -spec xa_air_opt_h_mv_visit_blks(list(), integer(), integer(), any(), any(), integer(), any()) -> any().
xa_air_opt_h_mv_visit_blks(Blocks, B, Nb, Valtbl, Fm, Nrets, Acc) ->
    case (B >= Nb) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> xa_air_opt_h_mkbs(Nrets, nil, nil);
                false -> Acc
            end;
        false ->
            Term = xa_air_blk_term(al_at(Blocks, B)),
            Op = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> al_str(xa_air_term_op(Term))
            end,
            case ((Op =:= nil orelse Op =:= []) orelse
                (Op =:= "jump") orelse
                (Op =:= "br") orelse
                (Op =:= "switch") orelse
                (Op =:= "trap")) of
                true -> xa_air_opt_h_mv_visit_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, Fm, Nrets, Acc);
                false -> case ((Op =:= "ret") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) of
                    true -> This = xa_air_opt_h_mv_term_facts(Term, Valtbl, Fm, Nrets),
                    This2 = case (This =:= nil orelse This =:= []) of
                        true -> xa_air_opt_h_mkbs(Nrets, nil, nil);
                        false -> This
                    end,
                    Nacc = case (Acc =:= nil orelse Acc =:= []) of
                        true -> This2;
                        false -> xa_air_opt_h_mv_meet(Acc, This2, nil)
                    end,
                    xa_air_opt_h_mv_visit_blks(Blocks, al_wrap((B + 1)), Nb, Valtbl, Fm, Nrets, Nacc);
                    false -> xa_air_opt_h_mkbs(Nrets, nil, nil)
                end
            end
    end.

%% Seeds GFP map with `'top` per slot for every local multi-value function lacking `dynamic-ret`.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_opt_h_mv_init(any(), map()) -> map().
xa_air_opt_h_mv_init(Funcs, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            Fn = al_car(Funcs),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            xa_air_opt_h_mv_init(
                al_cdr(Funcs),
                case ((Nrets >= 2) andalso (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "dynamic-ret")))) of
                    true -> al_put(Acc, xa_air_fn_name(Fn), xa_air_opt_h_mkbs(Nrets, top, nil));
                    false -> Acc
                end
            )
    end.

%% One GFP iteration over multi-value functions `funcs`.
% local
% !unique: Acc: !map
% -spec xa_air_opt_h_mv_iter(any(), map(), any(), any()) -> any().
xa_air_opt_h_mv_iter(Funcs, Acc, Chg, Prev) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            Fn = al_car(Funcs),
            Name = xa_air_fn_name(Fn),
            Nrets = xa_list_len(xa_air_fn_rets(Fn)),
            case (not maps:is_key(Name, Prev)) of
                true -> xa_air_opt_h_mv_iter(al_cdr(Funcs), Acc, Chg, Prev);
                false ->
                    Blks = xa_air_fn_blocks(Fn),
                    Bs = xa_air_opt_h_mv_visit_blks(Blks, 0, al_len(Blks), xa_air_fn_valtbl(Fn), Prev, Nrets, nil),
                    xa_air_opt_h_mv_iter(
                        al_cdr(Funcs),
                        al_put(Acc, Name, Bs),
                        case Chg of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                (not (maps:get(Name, Prev, nil) =:= Bs))
                        end,
                        Prev
                    )
            end
    end.

%% Replaces any unconverged `'top` slot with nil and reports whether any slot holds a concrete fact.
% local
xa_air_opt_h_mv_clean_slots(Xs, Acc, Any) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case al_truthy(Any) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            V = case (al_car(Xs) =:= top) of
                true -> nil;
                false -> al_car(Xs)
            end,
            xa_air_opt_h_mv_clean_slots(
                al_cdr(Xs),
                al_cons(V, Acc),
                case Any of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not (V =:= nil orelse V =:= []))
                end
            )
    end.

%% Filters converged GFP map `m` to entries with at least one proven slot fact.
% local
% !unique: Acc: !map, -> !map
% -spec xa_air_opt_h_mv_prune(any(), any(), map()) -> map().
xa_air_opt_h_mv_prune(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Cs = xa_air_opt_h_mv_clean_slots(maps:get(al_car(Ks), M, nil), nil, nil),
            xa_air_opt_h_mv_prune(
                al_cdr(Ks),
                M,
                case (Cs =:= nil orelse Cs =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, al_car(Ks), Cs)
                end
            )
    end.

%% Bounded GFP (<=8 sweeps) computing verified per-slot return facts for local multi-value functions.
% local
% -spec xa_air_opt_h_mv_fp(any(), any(), integer()) -> any().
xa_air_opt_h_mv_fp(Funcs, Prev, Iter) ->
    case (Iter >= 8) of
        true -> nil;
        false ->
            R = xa_air_opt_h_mv_iter(Funcs, #{}, nil, Prev),
            case (not al_truthy(al_cdr(R))) of
                true ->
                    P = xa_air_opt_h_mv_prune(maps:keys(al_car(R)), al_car(R), #{}),
                    case (al_len(P) > 0) of
                        true -> P;
                        false -> nil
                    end;
                false -> xa_air_opt_h_mv_fp(Funcs, al_car(R), al_wrap((Iter + 1)))
            end
    end.

%% Attaches `-O2` multi-value return-slot facts onto `literals` under key `'mv-fix-m` when `loop-opt` fns exist.
xa_air_opt_h_mv_attach_literals(Literals, Funcs) ->
    case (not al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs))) of
        true -> Literals;
        false ->
            Init = xa_air_opt_h_mv_init(Funcs, #{}),
            case (al_len(Init) =:= 0) of
                true -> Literals;
                false ->
                    MvM = xa_air_opt_h_mv_fp(Funcs, Init, 0),
                    case (MvM =:= nil orelse MvM =:= []) of
                        true -> Literals;
                        false ->
                            al_put(case (Literals =:= nil orelse Literals =:= []) of
    true -> #{};
    false -> Literals
end, 'mv-fix-m', MvM)
                    end
            end
    end.

%% True when `insts[i..n)` contains a direct multi-value `call` targeting a callee in `mv-m`.
% local
% -spec xa_air_opt_h_mv_insts_has_call_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_h_mv_insts_has_call_p(Insts, I, N, MvM) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            case ((Opstr =:= "call") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_pairp(al_cdr(Dsts)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
                (not al_truthy(xa_air_v_has_attr_p(xa_air_inst_attrs(Ins), "ret-guard"))) andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(Args))), MvM)) of
                true -> true;
                false -> xa_air_opt_h_mv_insts_has_call_p(Insts, al_wrap((I + 1)), N, MvM)
            end
    end.

%% True when any block in `blocks[b..nb)` calls a multi-value callee in `mv-m`.
% local
% -spec xa_air_opt_h_mv_blks_has_call_p(list(), integer(), integer(), any()) -> any().
xa_air_opt_h_mv_blks_has_call_p(Blocks, B, Nb, MvM) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_h_mv_insts_has_call_p(Insts, 0, al_len(Insts), MvM)) of
                true -> true;
                false -> xa_air_opt_h_mv_blks_has_call_p(Blocks, al_wrap((B + 1)), Nb, MvM)
            end
    end.

%% Applies multi-value return-slot fact narrowing to every `loop-opt` caller in `funcs` with a call into `mv-m`.
% local
xa_air_opt_h_mv_stamp_loop(Funcs, Orig, MvM, Acc, Chg) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Funcs),
            Blks = xa_air_fn_blocks(Fn),
            Hit = case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) of
                true ->
                    case (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final"))) of
                        true ->
                            xa_air_opt_h_mv_blks_has_call_p(Blks, 0, al_len(Blks), MvM);
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Hit)) of
                true -> xa_air_opt_h_mv_stamp_loop(al_cdr(Funcs), Orig, MvM, al_cons(Fn, Acc), Chg);
                false ->
                    Pt = xa_air_opt_h_passthru_core(Blks),
                    Fr = xa_air_opt_h_facts_with_rpo_mv(al_car(Pt), xa_air_fn_blkidx(Fn), MvM),
                    Fchg = case al_cdr(Pt) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_nth(1, Fr)
                    end,
                    Nfn = case al_truthy(Fchg) of
                        true -> xa_air_opt_rebuild_fn(Fn, al_nth(0, Fr));
                        false -> Fn
                    end,
                    xa_air_opt_h_mv_stamp_loop(
                        al_cdr(Funcs),
                        Orig,
                        MvM,
                        al_cons(Nfn, Acc),
                        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Fchg end
                    )
            end
    end.

%% Runs intra-function AIR-H fact narrowing on multi-value candidate callees in `init` so `h.fx.*` results.
% local
xa_air_opt_h_mv_prefact_loop(Funcs, Orig, Init, Acc, Chg) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Funcs),
            Hit = case maps:is_key(xa_air_fn_name(Fn), Init) of
                true ->
                    case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) of
                        true ->
                            (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final")));
                        false -> nil
                    end;
                false -> nil
            end,
            case (not al_truthy(Hit)) of
                true -> xa_air_opt_h_mv_prefact_loop(al_cdr(Funcs), Orig, Init, al_cons(Fn, Acc), Chg);
                false ->
                    Pt = xa_air_opt_h_passthru_core(xa_air_fn_blocks(Fn)),
                    Fr = xa_air_opt_h_facts_with_rpo_mv(al_car(Pt), xa_air_fn_blkidx(Fn), nil),
                    Fchg = case al_cdr(Pt) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_nth(1, Fr)
                    end,
                    Nfn = case al_truthy(Fchg) of
                        true -> xa_air_opt_rebuild_fn(Fn, al_nth(0, Fr));
                        false -> Fn
                    end,
                    xa_air_opt_h_mv_prefact_loop(
                        al_cdr(Funcs),
                        Orig,
                        Init,
                        al_cons(Nfn, Acc),
                        case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Fchg end
                    )
            end
    end.

%% Module-level `-O2` multi-value return-slot fact propagation for native pipelines.
xa_air_opt_h_mv_stamp_fns(Funcs) ->
    case (not al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs))) of
        true -> Funcs;
        false ->
            Init = xa_air_opt_h_mv_init(Funcs, #{}),
            case (al_len(Init) =:= 0) of
                true -> Funcs;
                false ->
                    Funcs1 = xa_air_opt_h_mv_prefact_loop(Funcs, Funcs, Init, nil, nil),
                    MvM = xa_air_opt_h_mv_fp(Funcs1, Init, 0),
                    case (MvM =:= nil orelse MvM =:= []) of
                        true -> Funcs1;
                        false -> xa_air_opt_h_mv_stamp_loop(Funcs1, Funcs1, MvM, nil, nil)
                    end
            end
    end.

%% Extracts the module multi-value return-slot fact map for `fn` when `fn` carries `loop-opt`, else nil.
xa_air_opt_h_mv_map_of(Fn, Literals) ->
    case ((not (Literals =:= nil orelse Literals =:= [])) andalso
        al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt"))) of
        true -> maps:get('mv-fix-m', Literals, nil);
        false -> nil
    end.

%% Seeds `fm` with verified per-slot facts for `val` destinations of a direct multi-value `call`.
xa_air_opt_h_mv_seed_loop(Dsts, Fs, Fm) ->
    case ((Dsts =:= nil orelse Dsts =:= []) orelse (Fs =:= nil orelse Fs =:= [])) of
        true -> Fm;
        false ->
            D = al_car(Dsts),
            F = al_car(Fs),
            Nfm = case ((not (F =:= nil orelse F =:= [])) andalso (xa_air_v_dst_type(D) =:= "val")) of
                true -> xa_air_opt_fmap_add(Fm, xa_air_v_dst_name(D), F);
                false -> Fm
            end,
            xa_air_opt_h_mv_seed_loop(al_cdr(Dsts), al_cdr(Fs), Nfm)
    end.

%% Enriches `fm` with verified return-slot facts when `opstr` is a direct multi-value `call` in `mv-m`.
xa_air_opt_h_mv_seed_fm(Opstr, Dsts, Args, Attrs, MvM, Fm) ->
    case ((not (MvM =:= nil orelse MvM =:= [])) andalso
        (Opstr =:= "call") andalso
        (is_list(Dsts) andalso Dsts =/= []) andalso
        al_pairp(al_cdr(Dsts)) andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
        (not al_truthy(xa_air_v_has_attr_p(Attrs, "ret-guard")))) of
        true ->
            Fs = maps:get(al_str(xa_air_v_op_arg1(al_car(Args))), MvM, nil),
            case ((is_list(Fs) andalso Fs =/= []) andalso (xa_list_len(Fs) =:= xa_list_len(Dsts))) of
                true -> xa_air_opt_h_mv_seed_loop(Dsts, Fs, Fm);
                false -> Fm
            end;
        false -> Fm
    end.

%% Rewrite `(l.sar (l.add x (i 8*k)) (i 3))` -> `(l.add idx0 (i k))` inside one block when `x` is proven.
% local
% -spec xa_word_l_fold_sar_insts(list(), integer(), integer(), any(), integer(), any(), any(), any(), any()) -> any().
xa_word_l_fold_sar_insts(Insts, I, N, Xnm, MaxC, Idx0, AddM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Idx0,
                AddM,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64")) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                (Op =:= "l.sar") andalso
                (xa_list_len(Args) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                (al_nth(1, Args) =:= ['imm-i', 3])) of
                true -> Sn = xa_air_v_op_arg1(al_nth(0, Args)),
                case (Sn =:= Xnm) of
                    true -> xa_word_l_fold_sar_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Xnm,
                        MaxC,
                        case (Idx0 =:= nil orelse Idx0 =:= []) of
                            true -> Dn;
                            false -> Idx0
                        end,
                        AddM,
                        al_cons(Ins, Acc),
                        Chg
                    );
                    false -> case ((not (Idx0 =:= nil orelse Idx0 =:= [])) andalso maps:is_key(Sn, AddM)) of
                        true -> Nins = xa_air_mk_inst(
                            Dsts,
                            "l.add",
                            [[var, Idx0], ['imm-i', al_div(maps:get(Sn, AddM, nil), 8)]],
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_word_l_fold_sar_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Xnm,
                            MaxC,
                            Idx0,
                            AddM,
                            al_cons(Nins, Acc),
                            true
                        );
                        false -> xa_word_l_fold_sar_insts(Insts, al_wrap((I + 1)), N, Xnm, MaxC, Idx0, AddM, al_cons(Ins, Acc), Chg)
                    end
                end;
                false -> case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                    (Op =:= "l.add") andalso
                    (xa_list_len(Args) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, Args)) =:= Xnm) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                    true -> C = xa_air_v_op_arg1(al_nth(1, Args)),
                    case (is_number(C) andalso
                        (not is_float(C)) andalso
                        (C > 0) andalso
                        (C =< MaxC) andalso
                        (al_mod(C, 8) == 0)) of
                        true ->
                            xa_word_l_fold_sar_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Xnm,
                                MaxC,
                                Idx0,
                                al_put(AddM, Dn, C),
                                al_cons(Ins, Acc),
                                Chg
                            );
                        false -> xa_word_l_fold_sar_insts(Insts, al_wrap((I + 1)), N, Xnm, MaxC, Idx0, AddM, al_cons(Ins, Acc), Chg)
                    end;
                    false -> xa_word_l_fold_sar_insts(Insts, al_wrap((I + 1)), N, Xnm, MaxC, Idx0, AddM, al_cons(Ins, Acc), Chg)
                end
            end
    end.

%% Unroll factor of a canonical call/store/trap-free loop.
% -spec xa_word_loop_unroll_factor(any(), any(), integer(), any(), any(), any()) -> any().
xa_word_loop_unroll_factor(Bids, Blocks, N, Sum, Lp, Fx) ->
    Nb = xa_list_len(Bids),
    case ((Nb > 4) orelse
        al_truthy(al_nth(0, Sum)) orelse
        al_truthy(al_nth(1, Sum)) orelse
        al_truthy(al_nth(2, Sum))) of
        true -> 0;
        false -> case (not al_truthy(xa_air_opt_loop_no_cold_p(Bids, Blocks))) of
            true -> 0;
            false -> case (not al_truthy(xa_air_opt_loop_closed_p(Bids, al_at(Lp, 0), al_at(Lp, 1), Blocks, al_at(Fx, 1)))) of
                true -> 0;
                false -> case ((N =< 10) orelse ((Nb =< 2) andalso (N =< 12))) of
                    true -> 4;
                    false -> case ((N =< 16) orelse ((Nb =< 2) andalso (N =< 36))) of
                        true -> 2;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Walk single-predecessor unrolled chain starting at `b`, folding `(l.sar (l.add x 8*m) 3)` for `0 < 8*m <= max-c`.
% local
% -spec xa_word_l_unroll_sar_chain(any(), any(), any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_word_l_unroll_sar_chain(B, Blocks, Blkidx, InCnt, Xnm, MaxC, Idx0, AddM, Bm, Chg) ->
    Blk = al_at(Blocks, B),
    Insts = xa_air_blk_insts(Blk),
    R = xa_word_l_fold_sar_insts(Insts, 0, al_len(Insts), Xnm, MaxC, Idx0, AddM, nil, nil),
    Nbm = case al_truthy(al_nth(3, R)) of
        true ->
            al_put(Bm, B, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
        false -> Bm
    end,
    Term = xa_air_blk_term(Blk),
    Nxt = case ((not (Term =:= nil orelse Term =:= [])) andalso
        (al_str(xa_air_term_op(Term)) =:= "jump") andalso
        al_pairp(xa_air_term_args(Term)) andalso
        (xa_air_v_op_tag(al_car(xa_air_term_args(Term))) =:= 'blk-ref')) of
        true -> maps:get(xa_air_v_op_arg1(al_car(xa_air_term_args(Term))), Blkidx, nil);
        false -> nil
    end,
    case (is_number(Nxt) andalso
        (not (Nxt =:= B)) andalso
        (maps:get(Nxt, InCnt, nil) =:= 1) andalso
        (not maps:is_key(Nxt, Nbm))) of
        true ->
            xa_word_l_unroll_sar_chain(
                Nxt,
                Blocks,
                Blkidx,
                InCnt,
                Xnm,
                MaxC,
                al_nth(1, R),
                al_nth(2, R),
                Nbm,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(3, R) end
            );
        false -> al_cons(Nbm, case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_nth(3, R) end)
    end.

%% Scan `blocks` for unroll-guard `lv_lm = l.sub lim k` definitions (`var -> (lim k)`) and block in-degrees.
% local
% -spec xa_word_l_unroll_scan_lm(list(), integer(), integer(), any(), any(), any()) -> any().
xa_word_l_unroll_scan_lm(Blocks, B, Nb, Blkidx, LmM, InCnt) ->
    case (B >= Nb) of
        true -> al_cons(LmM, InCnt);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Lm1 = xa_word_l_unroll_scan_lm_insts(Insts, 0, al_len(Insts), LmM),
            Term = xa_air_blk_term(Blk),
            Ic1 = case (Term =:= nil orelse Term =:= []) of
                true -> InCnt;
                false -> xa_word_l_unroll_inc_refs(xa_air_term_args(Term), Blkidx, InCnt)
            end,
            xa_word_l_unroll_scan_lm(Blocks, al_wrap((B + 1)), Nb, Blkidx, Lm1, Ic1)
    end.

%% Collect `lv_lm = l.sub lim k` instructions (positive 8-aligned `k`) inside one block.
% local
% -spec xa_word_l_unroll_scan_lm_insts(list(), integer(), integer(), any()) -> any().
xa_word_l_unroll_scan_lm_insts(Insts, I, N, LmM) ->
    case (I >= N) of
        true -> LmM;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            case ((Op =:= "l.sub") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (xa_list_len(Args) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                al_truthy(begin
                    C = xa_air_v_op_arg1(al_nth(1, Args)),
                    (is_number(C) andalso (not is_float(C)) andalso (C > 0) andalso (al_mod(C, 8) == 0))
                end)) of
                true ->
                    xa_word_l_unroll_scan_lm_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_put(LmM, xa_air_v_dst_name(al_car(Dsts)), [al_nth(0, Args), xa_air_v_op_arg1(al_nth(1, Args))])
                    );
                false -> xa_word_l_unroll_scan_lm_insts(Insts, al_wrap((I + 1)), N, LmM)
            end
    end.

%% Increment target block in-degree counts across a terminator's operand list (including `sw-arm` nested `blk-ref`s).
% local
xa_word_l_unroll_inc_refs(Ops, Blkidx, InCnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> InCnt;
        false ->
            A = al_car(Ops),
            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= 'blk-ref')) of
                true -> Id = maps:get(al_nth(1, A), Blkidx, nil),
                case is_number(Id) of
                    true ->
                        xa_word_l_unroll_inc_refs(
                            al_cdr(Ops),
                            Blkidx,
                            al_put(InCnt, Id, al_wrap((case maps:is_key(Id, InCnt) of
                                true -> maps:get(Id, InCnt, nil);
                                false -> 0
                            end + 1)))
                        );
                    false -> xa_word_l_unroll_inc_refs(al_cdr(Ops), Blkidx, InCnt)
                end;
                false -> case ((is_list(A) andalso A =/= []) andalso
                    (al_car(A) =:= 'sw-arm') andalso
                    al_pairp(al_cdr(A)) andalso
                    al_pairp(al_cdr(al_cdr(A)))) of
                    true -> xa_word_l_unroll_inc_refs(al_cons(al_nth(2, A), al_cdr(Ops)), Blkidx, InCnt);
                    false -> xa_word_l_unroll_inc_refs(al_cdr(Ops), Blkidx, InCnt)
                end
            end
    end.

%% True when `cur` (the true target of `br (l.lt lv_lm lim)`) exclusively dominates `tgt` via single-pred `jump`.
% local
% -spec xa_word_l_unroll_guard_reaches_p(any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_word_l_unroll_guard_reaches_p(Cur, Tgt, Tbid, Blocks, Blkidx, InCnt, Fuel) ->
    case (Cur =:= Tgt) of
        true -> Inc = maps:get(Tgt, InCnt, nil),
        ((Inc =:= 1) orelse
            ((Inc =:= 2) andalso
                is_number(Tbid) andalso
                (not (Tbid =:= Tgt)) andalso
                (not al_null(xa_word_loop_pair_chain(
                    Tbid,
                    Blocks,
                    Blkidx,
                    InCnt,
                    xa_air_blk_name(al_at(Blocks, Tgt)),
                    nil,
                    #{},
                    8
                )))));
        false -> case ((Fuel =< 0) orelse (not (maps:get(Cur, InCnt, nil) =:= 1))) of
            true -> nil;
            false -> Bt = xa_air_blk_term(al_at(Blocks, Cur)),
            Bref = case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                (al_str(xa_air_term_op(Bt)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Bt)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Bt))) =:= 'blk-ref')) of
                true -> al_car(xa_air_term_args(Bt));
                false -> nil
            end,
            Nxt = case (Bref =:= nil orelse Bref =:= []) of
                true -> nil;
                false -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil)
            end,
            case (is_number(Nxt) andalso (not (Nxt =:= Cur))) of
                true -> xa_word_l_unroll_guard_reaches_p(Nxt, Tgt, Tbid, Blocks, Blkidx, InCnt, al_wrap((Fuel - 1)));
                false -> nil
            end
        end
    end.

%% Find the instruction defining single destination `vn` inside.
% local
% -spec xa_word_l_find_def(list(), integer(), integer(), any()) -> any().
xa_word_l_find_def(Insts, I, N, Vn) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_v_dst_name(al_car(Ds)) =:= Vn)) of
                true -> Ins;
                false -> xa_word_l_find_def(Insts, al_wrap((I + 1)), N, Vn)
            end
    end.

%% Fold `(l.sar (l.add x 8*m) 3)` along every unrolled body guarded by `br (l.lt x lv_lm) T ...` with non-underflowing `lv_lm`.
% local
% -spec xa_word_l_unroll_sar_loop(list(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_word_l_unroll_sar_loop(Blocks, B, Nb, Blkidx, LmM, OkLm, InCnt, Bm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case ((Ni > 0) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Term)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Term))) =:= var)) of
                true ->
                    Targs = xa_air_term_args(Term),
                    Last = xa_word_l_find_def(Insts, 0, Ni, xa_air_v_op_arg1(al_nth(0, Targs))),
                    Lop = case (Last =:= nil orelse Last =:= []) of
                        true -> "";
                        false -> al_str(xa_air_inst_op(Last))
                    end,
                    Largs = case (Last =:= nil orelse Last =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Last)
                    end,
                    Tref = al_nth(1, Targs),
                    Tbid = case (xa_air_v_op_tag(Tref) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil);
                        false -> nil
                    end,
                    OkTbid = case ((Lop =:= "l.lt") andalso
                        (xa_list_len(Largs) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, Largs)) =:= var)) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Largs)), OkLm, nil);
                        false -> nil
                    end,
                    case (is_number(OkTbid) andalso
                        (xa_air_v_op_tag(al_nth(0, Largs)) =:= var) andalso
                        is_number(Tbid) andalso
                        (maps:get(Tbid, InCnt, nil) =:= 1) andalso
                        al_truthy(xa_word_l_unroll_guard_reaches_p(OkTbid, B, Tbid, Blocks, Blkidx, InCnt, 8))) of
                        true ->
                            K = al_nth(1, maps:get(xa_air_v_op_arg1(al_nth(1, Largs)), LmM, nil)),
                            Cr = xa_word_l_unroll_sar_chain(
                                Tbid,
                                Blocks,
                                Blkidx,
                                InCnt,
                                xa_air_v_op_arg1(al_nth(0, Largs)),
                                K,
                                nil,
                                #{},
                                Bm,
                                Chg
                            ),
                            xa_word_l_unroll_sar_loop(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                LmM,
                                OkLm,
                                InCnt,
                                al_car(Cr),
                                al_cdr(Cr)
                            );
                        false -> xa_word_l_unroll_sar_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, LmM, OkLm, InCnt, Bm, Chg)
                    end;
                false -> xa_word_l_unroll_sar_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, LmM, OkLm, InCnt, Bm, Chg)
            end
    end.

%% Collect `lv_lm -> true_target_bid` for `lv_lm` variables guarded by `br (l.lt lv_lm lim) T F`.
% local
% -spec xa_word_l_unroll_ok_lm(list(), integer(), integer(), any(), any(), any()) -> any().
xa_word_l_unroll_ok_lm(Blocks, B, Nb, Blkidx, LmM, OkM) ->
    case (B >= Nb) of
        true -> OkM;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case ((Ni > 0) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Term)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_term_args(Term))) =:= var)) of
                true ->
                    Targs = xa_air_term_args(Term),
                    Last = xa_word_l_find_def(Insts, 0, Ni, xa_air_v_op_arg1(al_nth(0, Targs))),
                    Largs = case (Last =:= nil orelse Last =:= []) of
                        true -> nil;
                        false -> xa_air_inst_args(Last)
                    end,
                    Tref = al_nth(1, Targs),
                    Tbid = case (xa_air_v_op_tag(Tref) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil);
                        false -> nil
                    end,
                    case (is_number(Tbid) andalso
                        (not (Last =:= nil orelse Last =:= [])) andalso
                        (al_str(xa_air_inst_op(Last)) =:= "l.lt") andalso
                        (xa_list_len(Largs) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Largs)) =:= var) andalso
                        al_truthy(begin
                            Ent = maps:get(xa_air_v_op_arg1(al_nth(0, Largs)), LmM, nil),
                            ((not (Ent =:= nil orelse Ent =:= [])) andalso (al_nth(0, Ent) =:= al_nth(1, Largs)))
                        end)) of
                        true ->
                            xa_word_l_unroll_ok_lm(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                LmM,
                                al_put(OkM, xa_air_v_op_arg1(al_nth(0, Largs)), Tbid)
                            );
                        false -> xa_word_l_unroll_ok_lm(Blocks, al_wrap((B + 1)), Nb, Blkidx, LmM, OkM)
                    end;
                false -> xa_word_l_unroll_ok_lm(Blocks, al_wrap((B + 1)), Nb, Blkidx, LmM, OkM)
            end
    end.

%% Fold unroll-guarded `(l.sar (l.add x 8*m) 3)` chains across `fn`, returning the rebuilt function or `fn`.
% local
xa_word_l_unroll_sar_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sc = xa_word_l_unroll_scan_lm(Blocks, 0, Nb, Blkidx, #{}, al_put(#{}, 0, 1)),
    LmM = al_car(Sc),
    case (al_len(LmM) =:= 0) of
        true -> Fn;
        false ->
            OkLm = xa_word_l_unroll_ok_lm(Blocks, 0, Nb, Blkidx, LmM, #{}),
            case (al_len(OkLm) =:= 0) of
                true -> Fn;
                false ->
                    R = xa_word_l_unroll_sar_loop(Blocks, 0, Nb, Blkidx, LmM, OkLm, al_cdr(Sc), #{}, nil),
                    case al_truthy(al_cdr(R)) of
                        true -> xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil));
                        false -> Fn
                    end
            end
    end.

%% Scan one block's instructions for `l.val.bits`, `l.add lim c` + `l.gt lc lim` guard facts, and conjunction propagation.
% local
% -spec xa_word_l_bce_scan_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_word_l_bce_scan_insts(Insts, I, N, VbM, AddM, GtM) ->
    case (I >= N) of
        true -> [VbM, AddM, GtM];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            Dn = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (Dn =:= nil orelse Dn =:= []) of
                true -> xa_word_l_bce_scan_insts(Insts, al_wrap((I + 1)), N, VbM, AddM, GtM);
                false -> case ((Op =:= "l.val.bits") andalso
                    (is_list(Args) andalso Args =/= []) andalso
                    (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                    true -> xa_word_l_bce_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_put(VbM, Dn, xa_air_v_op_arg1(al_car(Args))),
                        AddM,
                        GtM
                    );
                    false -> case ((Op =:= "l.add") andalso
                        (xa_list_len(Args) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i')) of
                        true -> C = xa_air_v_op_arg1(al_nth(1, Args)),
                        case (is_number(C) andalso (not is_float(C)) andalso (C > 0) andalso (al_mod(C, 8) == 0)) of
                            true ->
                                xa_word_l_bce_scan_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    VbM,
                                    al_put(AddM, Dn, al_cons(xa_air_v_op_arg1(al_nth(0, Args)), C)),
                                    GtM
                                );
                            false -> xa_word_l_bce_scan_insts(Insts, al_wrap((I + 1)), N, VbM, AddM, GtM)
                        end;
                        false -> case ((Op =:= "l.gt") andalso
                            (xa_list_len(Args) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) of
                            true -> Ad = maps:get(xa_air_v_op_arg1(al_nth(0, Args)), AddM, nil),
                            case ((is_list(Ad) andalso Ad =/= []) andalso (al_car(Ad) =:= xa_air_v_op_arg1(al_nth(1, Args)))) of
                                true -> xa_word_l_bce_scan_insts(Insts, al_wrap((I + 1)), N, VbM, AddM, al_put(GtM, Dn, Ad));
                                false -> xa_word_l_bce_scan_insts(Insts, al_wrap((I + 1)), N, VbM, AddM, GtM)
                            end;
                            false -> case ((Op =:= "l.and") andalso (xa_list_len(Args) =:= 2)) of
                                true -> G0 = case (xa_air_v_op_tag(al_nth(0, Args)) =:= var) of
                                    true -> maps:get(xa_air_v_op_arg1(al_nth(0, Args)), GtM, nil);
                                    false -> nil
                                end,
                                G1 = case (xa_air_v_op_tag(al_nth(1, Args)) =:= var) of
                                    true -> maps:get(xa_air_v_op_arg1(al_nth(1, Args)), GtM, nil);
                                    false -> nil
                                end,
                                xa_word_l_bce_scan_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    VbM,
                                    AddM,
                                    case (not (G0 =:= nil orelse G0 =:= [])) of
                                        true -> al_put(GtM, Dn, G0);
                                        false -> case (not (G1 =:= nil orelse G1 =:= [])) of
                                            true -> al_put(GtM, Dn, G1);
                                            false -> GtM
                                        end
                                    end
                                );
                                false -> case (((Op =:= "l.zext") andalso
                                        (xa_list_len(Args) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(1, Args)) =:= var)) orelse
                                    ((Op =:= "l.ne") andalso
                                        (xa_list_len(Args) =:= 2) andalso
                                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                                        (al_nth(1, Args) =:= ['imm-i', 0]))) of
                                    true -> Sv = xa_air_v_op_arg1(
                                        case (Op =:= "l.zext") of
                                            true -> al_nth(1, Args);
                                            false -> al_nth(0, Args)
                                        end
                                    ),
                                    G0_1 = maps:get(Sv, GtM, nil),
                                    xa_word_l_bce_scan_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        VbM,
                                        AddM,
                                        case (G0_1 =:= nil orelse G0_1 =:= []) of
                                            true -> GtM;
                                            false -> al_put(GtM, Dn, G0_1)
                                        end
                                    );
                                    false -> xa_word_l_bce_scan_insts(Insts, al_wrap((I + 1)), N, VbM, AddM, GtM)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Scan all blocks for `vb-m`, `gt-m`, and block in-degrees.
% local
% -spec xa_word_l_bce_scan_blks(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_word_l_bce_scan_blks(Blocks, B, Nb, Blkidx, VbM, AddM, GtM, InCnt) ->
    case (B >= Nb) of
        true -> [VbM, GtM, InCnt];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_word_l_bce_scan_insts(Insts, 0, al_len(Insts), VbM, AddM, GtM),
            Term = xa_air_blk_term(Blk),
            Ic1 = case (Term =:= nil orelse Term =:= []) of
                true -> InCnt;
                false -> xa_word_l_unroll_inc_refs(xa_air_term_args(Term), Blkidx, InCnt)
            end,
            xa_word_l_bce_scan_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R),
                Ic1
            )
    end.

%% Find 0-based parameter index of `pname` in `params`, or -1.
% local
% -spec xa_word_l_bce_param_idx(any(), any(), integer()) -> any().
xa_word_l_bce_param_idx(Params, Pname, K) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Params)) =:= Pname) of
            true -> K;
            false -> xa_word_l_bce_param_idx(al_cdr(Params), Pname, al_wrap((K + 1)))
        end
    end.

%% True when `lim2` matches `lim-v` directly, via the same `fix` `val`, or via a loop-invariant header parameter.
% local
xa_word_l_bce_lim_eq_p(Lim2, LimV, VbM, Hblk, DArgs, BArgs, Valtbl, Blocks) ->
    case (Lim2 =:= LimV) of
        true -> true;
        false -> case (maps:is_key(Lim2, VbM) andalso maps:is_key(LimV, VbM)) of
            true -> S1 = maps:get(LimV, VbM, nil),
            S2 = maps:get(Lim2, VbM, nil),
            case ((S1 =:= S2) andalso al_truthy(xa_air_opt_l_val_has_fix_p([var, S2], Valtbl, Blocks))) of
                true -> true;
                false -> K = xa_word_l_bce_param_idx(xa_air_blk_params(Hblk), S2, 0),
                case (K >= 0) of
                    true ->
                        case (K < xa_list_len(DArgs)) of
                            true ->
                                case (K < xa_list_len(BArgs)) of
                                    true ->
                                        case (al_nth(K, DArgs) =:= [var, S1]) of
                                            true ->
                                                case (al_nth(K, BArgs) =:= [var, S2]) of
                                                    true ->
                                                        xa_air_opt_l_val_has_fix_p([var, S1], Valtbl, Blocks);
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
            end;
            false -> nil
        end
    end.

%% Check whether header `hblk` branches on `x < lim` (`l.ge` false-edge or `l.lt` true-edge), returning.
% local
xa_word_l_bce_hdr_match(Hblk, Blkidx) ->
    Insts = xa_air_blk_insts(Hblk),
    Ni = al_len(Insts),
    Term = xa_air_blk_term(Hblk),
    case ((Ni =< 0) orelse
        (Term =:= nil orelse Term =:= []) orelse
        (not (al_str(xa_air_term_op(Term)) =:= "br")) orelse
        (not (xa_list_len(xa_air_term_args(Term)) =:= 3))) of
        true -> nil;
        false ->
            Last = al_at(Insts, al_wrap((Ni - 1))),
            Lop = al_str(xa_air_inst_op(Last)),
            Largs = xa_air_inst_args(Last),
            Ldsts = xa_air_inst_dsts(Last),
            Targs = xa_air_term_args(Term),
            case (not (((Lop =:= "l.ge") orelse (Lop =:= "l.lt")) andalso
                (is_list(Ldsts) andalso Ldsts =/= []) andalso
                (xa_list_len(Largs) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Targs)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Targs)) =:= xa_air_v_dst_name(al_car(Ldsts))) andalso
                (xa_air_v_op_tag(al_nth(0, Largs)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, Largs)) =:= var))) of
                true -> nil;
                false ->
                    Bref = case (Lop =:= "l.ge") of
                        true -> al_nth(2, Targs);
                        false -> al_nth(1, Targs)
                    end,
                    Bid = case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Bref), Blkidx, nil);
                        false -> nil
                    end,
                    case is_number(Bid) of
                        true -> [xa_air_v_op_arg1(al_nth(0, Largs)), Bid, xa_air_v_op_arg1(al_nth(1, Largs))];
                        false -> nil
                    end
            end
    end.

%% Fold `(l.sar (l.add x 8*k) 3)` in merged BCE fast loops whose dispatch verified `lim + c > lim`.
% local
% -spec xa_word_l_bce_sar_loop(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_word_l_bce_sar_loop(Blocks, B, Nb, Blkidx, Valtbl, VbM, GtM, InCnt, Bm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Targs = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_term_args(Term)
            end,
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(Targs) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Targs)) =:= var) andalso
                maps:is_key(xa_air_v_op_arg1(al_nth(0, Targs)), GtM) andalso
                (xa_air_v_op_tag(al_nth(1, Targs)) =:= 'blk-ref') andalso
                (xa_air_v_op_tag(al_nth(2, Targs)) =:= 'blk-ref')) of
                true ->
                    Gc = maps:get(xa_air_v_op_arg1(al_nth(0, Targs)), GtM, nil),
                    Hnm = xa_air_v_op_arg1(al_nth(1, Targs)),
                    Hid = maps:get(Hnm, Blkidx, nil),
                    Hblk = case (is_number(Hid) andalso
                        (not (Hid =:= B)) andalso
                        (not (Hnm =:= xa_air_v_op_arg1(al_nth(2, Targs)))) andalso
                        (maps:get(Hid, InCnt, nil) =:= 2)) of
                        true -> al_at(Blocks, Hid);
                        false -> nil
                    end,
                    Hm = case (Hblk =:= nil orelse Hblk =:= []) of
                        true -> nil;
                        false -> xa_word_l_bce_hdr_match(Hblk, Blkidx)
                    end,
                    Bid = case (is_list(Hm) andalso Hm =/= []) of
                        true -> al_nth(1, Hm);
                        false -> nil
                    end,
                    Bblk = case (is_number(Bid) andalso
                        (not (Bid =:= B)) andalso
                        (not (Bid =:= Hid)) andalso
                        (maps:get(Bid, InCnt, nil) =:= 1)) of
                        true -> al_at(Blocks, Bid);
                        false -> nil
                    end,
                    Bt = case (Bblk =:= nil orelse Bblk =:= []) of
                        true -> nil;
                        false -> xa_air_blk_term(Bblk)
                    end,
                    Bref = case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                        (al_str(xa_air_term_op(Bt)) =:= "jump") andalso
                        al_pairp(xa_air_term_args(Bt)) andalso
                        (xa_air_v_op_tag(al_car(xa_air_term_args(Bt))) =:= 'blk-ref') andalso
                        (xa_air_v_op_arg1(al_car(xa_air_term_args(Bt))) =:= Hnm)) of
                        true -> al_car(xa_air_term_args(Bt));
                        false -> nil
                    end,
                    LimOk = case (not (Bref =:= nil orelse Bref =:= [])) of
                        true ->
                            xa_word_l_bce_lim_eq_p(
                                al_nth(2, Hm),
                                al_car(Gc),
                                VbM,
                                Hblk,
                                xa_air_v_op_arg2(al_nth(1, Targs)),
                                xa_air_v_op_arg2(Bref),
                                Valtbl,
                                Blocks
                            );
                        false -> nil
                    end,
                    case (not al_truthy(LimOk)) of
                        true -> xa_word_l_bce_sar_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, VbM, GtM, InCnt, Bm, Chg);
                        false ->
                            Bi = xa_air_blk_insts(Bblk),
                            R = xa_word_l_fold_sar_insts(Bi, 0, al_len(Bi), al_nth(0, Hm), al_cdr(Gc), nil, #{}, nil, nil),
                            case al_truthy(al_nth(3, R)) of
                                true ->
                                    xa_word_l_bce_sar_loop(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Blkidx,
                                        Valtbl,
                                        VbM,
                                        GtM,
                                        InCnt,
                                        al_put(Bm, Bid, xa_air_mk_blk(
                                            xa_air_blk_id(Bblk),
                                            xa_air_blk_name(Bblk),
                                            xa_air_blk_params(Bblk),
                                            al_nth(0, R),
                                            Bt,
                                            xa_air_blk_attrs(Bblk)
                                        )),
                                        true
                                    );
                                false -> xa_word_l_bce_sar_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, VbM, GtM, InCnt, Bm, Chg)
                            end
                    end;
                false -> xa_word_l_bce_sar_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, VbM, GtM, InCnt, Bm, Chg)
            end
    end.

%% Post-BCE sar-offset fold: runs after `fn-core` merges BCE clone blocks so all `l.val.bits i` are deduplicated.
xa_word_l_bce_sar_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sc = xa_word_l_bce_scan_blks(Blocks, 0, Nb, Blkidx, #{}, #{}, #{}, al_put(#{}, 0, 1)),
    case (al_len(al_nth(1, Sc)) =:= 0) of
        true -> Fn;
        false ->
            R = xa_word_l_bce_sar_loop(
                Blocks,
                0,
                Nb,
                Blkidx,
                xa_air_fn_valtbl(Fn),
                al_nth(0, Sc),
                al_nth(1, Sc),
                al_nth(2, Sc),
                #{},
                nil
            ),
            case al_truthy(al_cdr(R)) of
                true -> xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil));
                false -> Fn
            end
    end.

%% Post-loop-pass cleanup.
% local
% -spec xa_word_loop_post_iter(any(), integer()) -> any().
xa_word_loop_post_iter(Fn, Rem) ->
    case (Rem =< 0) of
        true -> Fn;
        false ->
            F1 = xa_air_opt_l_fn_core(Fn),
            F2 = xa_word_l_unroll_sar_fn(F1),
            case ((F1 =:= Fn) andalso (F2 =:= F1)) of
                true -> F2;
                false -> xa_word_loop_post_iter(F2, al_wrap((Rem - 1)))
            end
    end.

%% Strip `(range ...)` facts from non-entry unrolled copy block parameters (`j >= 1`) so single-pred CFG.
% local
xa_word_loop_strip_range_facts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Fs)) andalso (al_str(al_car(al_car(Fs))) =:= "range")) of
            true -> xa_word_loop_strip_range_facts(al_cdr(Fs), Acc);
            false -> xa_word_loop_strip_range_facts(al_cdr(Fs), al_cons(al_car(Fs), Acc))
        end
    end.

%% Apply `xa-word-loop-strip-range-facts` across every parameter in list `ps`.
xa_word_loop_strip_range_params(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Fs = xa_air_v_param_facts(P),
            Nfs = case (Fs =:= nil orelse Fs =:= []) of
                true -> nil;
                false -> xa_word_loop_strip_range_facts(Fs, nil)
            end,
            Np = case (Nfs =:= nil orelse Nfs =:= []) of
                true -> [xa_air_v_param_name(P), xa_air_v_param_type(P)];
                false -> [xa_air_v_param_name(P), xa_air_v_param_type(P), Nfs]
            end,
            xa_word_loop_strip_range_params(al_cdr(Ps), al_cons(Np, Acc))
    end.

%% Count occurrences of `(var vn)` across.
% local
% -spec xa_word_loop_count_var_uses(list(), integer(), integer(), any(), integer(), integer()) -> any().
xa_word_loop_count_var_uses(Insts, I, N, Vn, Cnt, Last) ->
    case (I >= N) of
        true -> al_cons(Cnt, Last);
        false -> case al_truthy(xa_word_l_ops_has_var_p(xa_air_inst_args(al_at(Insts, I)), Vn)) of
            true -> xa_word_loop_count_var_uses(Insts, al_wrap((I + 1)), N, Vn, al_wrap((Cnt + 1)), I);
            false -> xa_word_loop_count_var_uses(Insts, al_wrap((I + 1)), N, Vn, Cnt, Last)
        end
    end.

%% Substitute `(var old-vn)` -> `(var new-vn)` in operand list `ops`.
% local
xa_word_loop_subst_one(Ops, OldVn, NewVn, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Ops),
            xa_word_loop_subst_one(
                al_cdr(Ops),
                OldVn,
                NewVn,
                al_cons(case ((xa_air_v_op_tag(A) =:= var) andalso (xa_air_v_op_arg1(A) =:= OldVn)) of
                    true -> [var, NewVn];
                    false -> A
                end, Acc)
            )
    end.

%% Rebuild `insts[i..n)` inserting `(=)` immediately before index `k` and replacing `old-vn` at `k`.
% local
% -spec xa_word_loop_insert_remat(list(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_word_loop_insert_remat(Insts, I, N, K, P, OldVn, Rn, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Insts, I),
            case (I =:= K) of
                true ->
                    Ri = xa_air_mk_inst([[Rn, "i64"]], "l.val.bits", [[var, P]], nil, nil, nil),
                    Ni = xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        xa_air_inst_op(Ins),
                        xa_word_loop_subst_one(xa_air_inst_args(Ins), OldVn, Rn, nil),
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    xa_word_loop_insert_remat(Insts, al_wrap((I + 1)), N, K, P, OldVn, Rn, [Ni | al_cons(Ri, Acc)]);
                false -> xa_word_loop_insert_remat(Insts, al_wrap((I + 1)), N, K, P, OldVn, Rn, al_cons(Ins, Acc))
            end
    end.

%% Follow a single-predecessor unconditional-jump chain from `cur` back to header `hnm` (up to `fuel` hops).
% local
% -spec xa_word_loop_remat_chain(any(), any(), any(), any(), any(), any(), integer(), integer()) -> any().
xa_word_loop_remat_chain(Cur, Blocks, Blkidx, InCnt, Hnm, Lx, Tot, Fuel) ->
    case ((Fuel =< 0) orelse (not (maps:get(Cur, InCnt, nil) =:= 1))) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, Cur),
            Bi = xa_air_blk_insts(Blk),
            Bni = al_len(Bi),
            Ntot = al_wrap((Tot + Bni)),
            Bt = xa_air_blk_term(Blk),
            Bref = case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                (al_str(xa_air_term_op(Bt)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Bt)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Bt))) =:= 'blk-ref')) of
                true -> al_car(xa_air_term_args(Bt));
                false -> nil
            end,
            case (Bref =:= nil orelse Bref =:= []) of
                true -> nil;
                false ->
                    Tnm = xa_air_v_op_arg1(Bref),
                    U = xa_word_loop_count_var_uses(Bi, 0, Bni, Lx, 0, -1),
                    InTerm = xa_word_l_ops_has_var_p(xa_air_v_op_arg2(Bref), Lx),
                    case al_truthy(InTerm) of
                        true -> nil;
                        false -> case (Tnm =:= Hnm) of
                            true -> case ((Ntot >= 10) andalso (al_car(U) =:= 1)) of
                                true -> [Cur, al_cdr(U), Ntot];
                                false -> nil
                            end;
                            false -> case (al_car(U) > 0) of
                                true -> nil;
                                false -> Nxt = maps:get(Tnm, Blkidx, nil),
                                case (is_number(Nxt) andalso (not (Nxt =:= Cur))) of
                                    true -> xa_word_loop_remat_chain(Nxt, Blocks, Blkidx, InCnt, Hnm, Lx, Ntot, al_wrap((Fuel - 1)));
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Rematerialize header `(l.val.bits fix_param)` at the bottom IV increment of long call-free unrolled loop chains.
% local
% -spec xa_word_loop_remat_iv_loop(list(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_word_loop_remat_iv_loop(Blocks, B, Nb, Blkidx, Valtbl, InCnt, Bm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Ni = al_len(Insts),
            Term = xa_air_blk_term(Blk),
            case ((Ni >= 2) andalso
                (not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Term)) =:= 3)) of
                true ->
                    I0 = al_at(Insts, 0),
                    Op0 = al_str(xa_air_inst_op(I0)),
                    D0s = xa_air_inst_dsts(I0),
                    A0s = xa_air_inst_args(I0),
                    Tref = al_nth(1, xa_air_term_args(Term)),
                    Tbid = case (xa_air_v_op_tag(Tref) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil);
                        false -> nil
                    end,
                    case (is_number(Tbid) andalso
                        (not (Tbid =:= B)) andalso
                        (Op0 =:= "l.val.bits") andalso
                        (is_list(D0s) andalso D0s =/= []) andalso
                        al_null(al_cdr(D0s)) andalso
                        (is_list(A0s) andalso A0s =/= []) andalso
                        (xa_air_v_op_tag(al_car(A0s)) =:= var) andalso
                        al_truthy(xa_air_opt_l_val_has_fix_p(al_car(A0s), Valtbl, Blocks))) of
                        true ->
                            Lx = xa_air_v_dst_name(al_car(D0s)),
                            Pv = xa_air_v_op_arg1(al_car(A0s)),
                            Ch = xa_word_loop_remat_chain(Tbid, Blocks, Blkidx, InCnt, xa_air_blk_name(Blk), Lx, 0, 8),
                            case ((not (Ch =:= nil orelse Ch =:= [])) andalso (not maps:is_key(al_nth(0, Ch), Bm))) of
                                true ->
                                    Lbid = al_nth(0, Ch),
                                    Lblk = al_at(Blocks, Lbid),
                                    Bi = xa_air_blk_insts(Lblk),
                                    Rn = xa_air_opt_licm_fresh(Lx, "_rm", 0, Valtbl, #{}),
                                    Nbi = xa_word_loop_insert_remat(Bi, 0, al_len(Bi), al_nth(1, Ch), Pv, Lx, Rn, nil),
                                    xa_word_loop_remat_iv_loop(
                                        Blocks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Blkidx,
                                        Valtbl,
                                        InCnt,
                                        al_put(Bm, Lbid, xa_air_mk_blk(
                                            xa_air_blk_id(Lblk),
                                            xa_air_blk_name(Lblk),
                                            xa_air_blk_params(Lblk),
                                            Nbi,
                                            xa_air_blk_term(Lblk),
                                            xa_air_blk_attrs(Lblk)
                                        )),
                                        true
                                    );
                                false -> xa_word_loop_remat_iv_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, InCnt, Bm, Chg)
                            end;
                        false -> xa_word_loop_remat_iv_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, InCnt, Bm, Chg)
                    end;
                false -> xa_word_loop_remat_iv_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, Valtbl, InCnt, Bm, Chg)
            end
    end.

%% Function-level driver rematerializing header `(l.val.bits fix_param)` at unrolled loop latches.
% local
xa_word_loop_remat_iv_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sc = xa_word_l_unroll_scan_lm(Blocks, 0, Nb, Blkidx, #{}, al_put(#{}, 0, 1)),
    R = xa_word_loop_remat_iv_loop(Blocks, 0, Nb, Blkidx, xa_air_fn_valtbl(Fn), al_cdr(Sc), #{}, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil));
        false -> Fn
    end.

%% Collect distinct non-imm32 `imm-i` constants across.
% local
% -spec xa_word_loop_imm64_insts(list(), integer(), integer(), any()) -> any().
xa_word_loop_imm64_insts(Insts, I, N, Cm) ->
    case (I >= N) of
        true -> Cm;
        false ->
            Ins = al_at(Insts, I),
            Args = xa_air_inst_args(Ins),
            Cm1 = case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                al_truthy(begin
                    C = xa_air_v_op_arg1(al_nth(1, Args)),
                    (is_number(C) andalso (not is_float(C)) andalso (not al_truthy(xa_air_opt_kb_imm32_p(C))))
                end)) of
                true -> al_put(Cm, al_str(xa_air_v_op_arg1(al_nth(1, Args))), true);
                false -> Cm
            end,
            xa_word_loop_imm64_insts(Insts, al_wrap((I + 1)), N, Cm1)
    end.

%% Collect single-predecessor unrolled chain block IDs starting at `cur` ending at backedge to `hnm`, plus distinct imm64s.
% local
% -spec xa_word_loop_pair_chain(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_word_loop_pair_chain(Cur, Blocks, Blkidx, InCnt, Hnm, Acc, Cm, Fuel) ->
    case ((Fuel =< 0) orelse (not (maps:get(Cur, InCnt, nil) =:= 1))) of
        true -> nil;
        false ->
            Blk = al_at(Blocks, Cur),
            Bi = xa_air_blk_insts(Blk),
            Cm1 = xa_word_loop_imm64_insts(Bi, 0, al_len(Bi), Cm),
            Acc1 = al_cons(Cur, Acc),
            Bt = xa_air_blk_term(Blk),
            Bref = case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                (al_str(xa_air_term_op(Bt)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Bt)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Bt))) =:= 'blk-ref')) of
                true -> al_car(xa_air_term_args(Bt));
                false -> nil
            end,
            case (Bref =:= nil orelse Bref =:= []) of
                true -> nil;
                false ->
                    Tnm = xa_air_v_op_arg1(Bref),
                    case (Tnm =:= Hnm) of
                        true -> al_cons(lists:reverse(Acc1), Cm1);
                        false ->
                            Nxt = maps:get(Tnm, Blkidx, nil),
                            case (is_number(Nxt) andalso (not (Nxt =:= Cur))) of
                                true -> xa_word_loop_pair_chain(Nxt, Blocks, Blkidx, InCnt, Hnm, Acc1, Cm1, al_wrap((Fuel - 1)));
                                false -> nil
                            end
                    end
            end
    end.

%% Pair consecutive 64-bit constant stride additions `a1 = a0 + K; a2 = a1 + K` into `a2 = a0 + 2*K` across.
% local
% -spec xa_word_loop_pair_add_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_word_loop_pair_add_insts(Insts, I, N, AkM, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                AkM,
                Chg
            ];
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.add") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                true ->
                    Dn = xa_air_v_dst_name(al_car(Ds)),
                    Sn = xa_air_v_op_arg1(al_nth(0, As)),
                    K = xa_air_v_op_arg1(al_nth(1, As)),
                    case ((not is_number(K)) orelse is_float(K) orelse al_truthy(xa_air_opt_kb_imm32_p(K))) of
                        true -> xa_word_loop_pair_add_insts(Insts, al_wrap((I + 1)), N, AkM, al_cons(Ins, Acc), Chg);
                        false ->
                            Prev = maps:get(Sn, AkM, nil),
                            case ((is_list(Prev) andalso Prev =/= []) andalso (al_cdr(Prev) == K)) of
                                true ->
                                    S0 = (K + K),
                                    K2 = case (S0 < -9223372036854775808) of
                                        true -> (S0 + 18446744073709551616);
                                        false -> case (S0 > 9223372036854775807) of
                                            true -> (S0 - 18446744073709551616);
                                            false -> S0
                                        end
                                    end,
                                    Nins = xa_air_mk_inst(
                                        Ds,
                                        "l.add",
                                        [[var, al_car(Prev)], ['imm-i', K2]],
                                        xa_air_inst_facts(Ins),
                                        xa_air_inst_src(Ins),
                                        xa_air_inst_attrs(Ins)
                                    ),
                                    xa_word_loop_pair_add_insts(Insts, al_wrap((I + 1)), N, AkM, al_cons(Nins, Acc), true);
                                false ->
                                    xa_word_loop_pair_add_insts(
                                        Insts,
                                        al_wrap((I + 1)),
                                        N,
                                        al_put(AkM, Dn, al_cons(Sn, K)),
                                        al_cons(Ins, Acc),
                                        Chg
                                    )
                            end
                    end;
                false -> xa_word_loop_pair_add_insts(Insts, al_wrap((I + 1)), N, AkM, al_cons(Ins, Acc), Chg)
            end
    end.

%% Walk chain blocks `bids`, applying 2-step `add K` pairing across consecutive unrolled copies.
% local
xa_word_loop_pair_add_blks(Bids, Blocks, AkM, Bm, Chg) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(Bm, Chg);
        false ->
            Bid = al_car(Bids),
            Blk = al_at(Blocks, Bid),
            Bi = xa_air_blk_insts(Blk),
            R = xa_word_loop_pair_add_insts(Bi, 0, al_len(Bi), AkM, nil, nil),
            Nbm = case al_truthy(al_nth(2, R)) of
                true ->
                    al_put(Bm, Bid, xa_air_mk_blk(
    xa_air_blk_id(Blk),
    xa_air_blk_name(Blk),
    xa_air_blk_params(Blk),
    al_nth(0, R),
    xa_air_blk_term(Blk),
    xa_air_blk_attrs(Blk)
));
                false -> Bm
            end,
            xa_word_loop_pair_add_blks(
                al_cdr(Bids),
                Blocks,
                al_nth(1, R),
                Nbm,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

%% Apply 2-step `add K` pairing across unrolled loop chains that hold <= 2 distinct non-imm32 constants (no register spill).
% local
% -spec xa_word_loop_pair_add_loop(list(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_word_loop_pair_add_loop(Blocks, B, Nb, Blkidx, InCnt, Bm, Chg) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_list_len(xa_air_term_args(Term)) =:= 3)) of
                true ->
                    Tref = al_nth(1, xa_air_term_args(Term)),
                    Tbid = case (xa_air_v_op_tag(Tref) =:= 'blk-ref') of
                        true -> maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil);
                        false -> nil
                    end,
                    Ch = case (is_number(Tbid) andalso (not (Tbid =:= B))) of
                        true -> xa_word_loop_pair_chain(Tbid, Blocks, Blkidx, InCnt, xa_air_blk_name(Blk), nil, #{}, 8);
                        false -> nil
                    end,
                    case ((is_list(Ch) andalso Ch =/= []) andalso
                        (xa_list_len(al_car(Ch)) >= 2) andalso
                        (al_len(al_cdr(Ch)) =< 2)) of
                        true ->
                            Pr = xa_word_loop_pair_add_blks(al_car(Ch), Blocks, #{}, Bm, Chg),
                            xa_word_loop_pair_add_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, InCnt, al_car(Pr), al_cdr(Pr));
                        false -> xa_word_loop_pair_add_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, InCnt, Bm, Chg)
                    end;
                false -> xa_word_loop_pair_add_loop(Blocks, al_wrap((B + 1)), Nb, Blkidx, InCnt, Bm, Chg)
            end
    end.

%% Function-level driver pairing consecutive 64-bit constant stride additions across unrolled loop chains.
% local
xa_word_loop_pair_add_k_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Sc = xa_word_l_unroll_scan_lm(Blocks, 0, Nb, Blkidx, #{}, al_put(#{}, 0, 1)),
    R = xa_word_loop_pair_add_loop(Blocks, 0, Nb, Blkidx, al_cdr(Sc), #{}, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_opt_rebuild_fn(Fn, xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil));
        false -> Fn
    end.

%% Collect constant tagged fixnum definitions (`l.fix.word (i c0)` or `h.const (i k)`) into map `vname -> raw_bits`.
% local
% -spec xa_word_ziv_fix_consts_insts(list(), integer(), integer(), any()) -> any().
xa_word_ziv_fix_consts_insts(Insts, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            M1 = case ((Op =:= "l.fix.word") andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= 'imm-i')) of
                true -> C = xa_air_v_op_arg1(al_car(As)),
                case (is_number(C) andalso
                    (not is_float(C)) andalso
                    (C >= 0) andalso
                    (C =< 1152921504606846968) andalso
                    ((C band 7) =:= 0)) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), C);
                    false -> M
                end;
                false -> case ((Op =:= "h.const") andalso
                    (is_list(Ds) andalso Ds =/= []) andalso
                    al_null(al_cdr(Ds)) andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_null(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_car(As)) =:= 'imm-i')) of
                    true -> K = xa_air_v_op_arg1(al_car(As)),
                    case (is_number(K) andalso (not is_float(K)) andalso (K >= 0) andalso (K =< 144115188075855871)) of
                        true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), al_wrap((K * 8)));
                        false -> M
                    end;
                    false -> M
                end
            end,
            xa_word_ziv_fix_consts_insts(Insts, al_wrap((I + 1)), N, M1)
    end.

%% Collect constant non-negative fixnum definitions across all blocks `b..nb-1`.
% local
% -spec xa_word_ziv_fix_consts(list(), integer(), integer(), any()) -> any().
xa_word_ziv_fix_consts(Blocks, B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Bi = xa_air_blk_insts(al_at(Blocks, B)),
            xa_word_ziv_fix_consts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                xa_word_ziv_fix_consts_insts(Bi, 0, al_len(Bi), M)
            )
    end.

%% True when any operand in `ops` (including `blk-ref` and `sw-arm` argument lists) references a var in `ban-m`.
% local
xa_word_ziv_ops_ref_p(Ops, BanM) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ops),
            Tg = xa_air_v_op_tag(Op),
            case ((Tg =:= var) andalso maps:is_key(xa_air_v_op_arg1(Op), BanM)) of
                true -> true;
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_word_ziv_ops_ref_p(xa_append_fast(xa_air_v_op_arg2(Op), al_cdr(Ops)), BanM);
                    false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_cdr(Op)) andalso al_pairp(al_cdr(al_cdr(Op)))) of
                        true -> xa_word_ziv_ops_ref_p(al_cons(al_nth(2, Op), al_cdr(Ops)), BanM);
                        false -> xa_word_ziv_ops_ref_p(al_cdr(Ops), BanM)
                    end
                end
            end
    end.

%% True when any block in `blocks` outside `skip-m` mentions any var in `ban-m`.
% local
% -spec xa_word_ziv_other_ref_p(list(), integer(), integer(), any(), any()) -> any().
xa_word_ziv_other_ref_p(Blocks, B, Nb, SkipM, BanM) ->
    case (B >= Nb) of
        true -> nil;
        false -> case maps:is_key(B, SkipM) of
            true -> xa_word_ziv_other_ref_p(Blocks, al_wrap((B + 1)), Nb, SkipM, BanM);
            false -> Blk = al_at(Blocks, B),
            Bi = xa_air_blk_insts(Blk),
            Ni = al_len(Bi),
            Bt = xa_air_blk_term(Blk),
            case (al_truthy(xa_word_ziv_insts_ref_p(Bi, 0, Ni, BanM)) orelse
                ((not (Bt =:= nil orelse Bt =:= [])) andalso
                    al_truthy(xa_word_ziv_ops_ref_p(xa_air_term_args(Bt), BanM)))) of
                true -> true;
                false -> xa_word_ziv_other_ref_p(Blocks, al_wrap((B + 1)), Nb, SkipM, BanM)
            end
        end
    end.

%% True when any instruction.
% local
% -spec xa_word_ziv_insts_ref_p(list(), integer(), integer(), any()) -> any().
xa_word_ziv_insts_ref_p(Insts, I, N, BanM) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(xa_word_ziv_ops_ref_p(xa_air_inst_args(al_at(Insts, I)), BanM)) of
            true -> true;
            false -> xa_word_ziv_insts_ref_p(Insts, al_wrap((I + 1)), N, BanM)
        end
    end.

%% Locate and extract the pure IV increment sequence `(val.bits i_p)? + (l.add ib step) + (l.fix.word ib_next)`.
% local
% -spec xa_word_ziv_split_latch(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_word_ziv_split_latch(Insts, I, N, Ip, Ib, Inext, RemV, AddV, Step, SeenFix, Oth, Ivs) ->
    case (I >= N) of
        true ->
            case (al_truthy(SeenFix) andalso
                is_number(Step) andalso
                (Step > 0) andalso
                (not (AddV =:= nil orelse AddV =:= [])) andalso
                (is_list(Ivs) andalso Ivs =/= [])) of
                true ->
                    Ban = al_put(al_put(al_put(al_put(case (RemV =:= nil orelse RemV =:= []) of
    true -> #{};
    false -> al_put(#{}, RemV, true)
end, Ip, true), Ib, true), AddV, true), Inext, true),
                    Ov = xa_air_list_to_vec(lists:reverse(Oth)),
                    case al_truthy(xa_word_ziv_insts_ref_p(Ov, 0, al_len(Ov), Ban)) of
                        true -> nil;
                        false -> [Ov, lists:reverse(Ivs), Step, Ban]
                    end;
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((Op =:= "l.val.bits") andalso
                (not (Dn =:= nil orelse Dn =:= [])) andalso
                (RemV =:= nil orelse RemV =:= []) andalso
                (is_list(As) andalso As =/= []) andalso
                al_null(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                (xa_air_v_op_arg1(al_car(As)) =:= Ip)) of
                true -> xa_word_ziv_split_latch(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    Ip,
                    Ib,
                    Inext,
                    Dn,
                    AddV,
                    Step,
                    SeenFix,
                    Oth,
                    al_cons(Ins, Ivs)
                );
                false -> case ((Op =:= "l.add") andalso
                    (not (Dn =:= nil orelse Dn =:= [])) andalso
                    (AddV =:= nil orelse AddV =:= []) andalso
                    (xa_list_len(As) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                    ((xa_air_v_op_arg1(al_nth(0, As)) =:= Ib) orelse
                        ((not (RemV =:= nil orelse RemV =:= [])) andalso (xa_air_v_op_arg1(al_nth(0, As)) =:= RemV))) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                    true -> St = xa_air_v_op_arg1(al_nth(1, As)),
                    case (is_number(St) andalso
                        (not is_float(St)) andalso
                        (St >= 8) andalso
                        (St =< 1048576) andalso
                        ((St band 7) =:= 0)) of
                        true ->
                            xa_word_ziv_split_latch(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Ip,
                                Ib,
                                Inext,
                                RemV,
                                Dn,
                                St,
                                SeenFix,
                                Oth,
                                al_cons(Ins, Ivs)
                            );
                        false -> nil
                    end;
                    false -> case ((not al_truthy(SeenFix)) andalso
                        (Op =:= "l.fix.word") andalso
                        (Dn =:= Inext) andalso
                        (not (AddV =:= nil orelse AddV =:= [])) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_null(al_cdr(As)) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= var) andalso
                        (xa_air_v_op_arg1(al_car(As)) =:= AddV) andalso
                        al_truthy(xa_air_opt_kd_attr_true_p(xa_air_inst_attrs(Ins), "tag0"))) of
                        true -> xa_word_ziv_split_latch(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Ip,
                            Ib,
                            Inext,
                            RemV,
                            AddV,
                            Step,
                            true,
                            Oth,
                            al_cons(Ins, Ivs)
                        );
                        false -> xa_word_ziv_split_latch(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Ip,
                            Ib,
                            Inext,
                            RemV,
                            AddV,
                            Step,
                            SeenFix,
                            al_cons(Ins, Oth),
                            Ivs
                        )
                    end
                end
            end
    end.

%% Find the index of parameter `nm` in `params`, or -1.
% local
% -spec xa_word_ziv_param_idx(any(), any(), integer()) -> any().
xa_word_ziv_param_idx(Params, Nm, Idx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> -1;
        false -> case (xa_air_v_param_name(al_car(Params)) =:= Nm) of
            true -> Idx;
            false -> xa_word_ziv_param_idx(al_cdr(Params), Nm, al_wrap((Idx + 1)))
        end
    end.

%% Replace element `idx` in list `xs` with `val`.
% local
% -spec xa_word_ziv_list_set(any(), integer(), any(), any()) -> any().
xa_word_ziv_list_set(Xs, Idx, Val, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Idx =:= 0) of
            true -> xa_rev_prepend(Acc, al_cons(Val, al_cdr(Xs)));
            false -> xa_word_ziv_list_set(al_cdr(Xs), al_wrap((Idx - 1)), Val, al_cons(al_car(Xs), Acc))
        end
    end.

%% Replace every `(var old)` in `ops` with `(var new)`.
% local
xa_word_ziv_subst_ops(Ops, Old, New, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false ->
            O = al_car(Ops),
            xa_word_ziv_subst_ops(
                al_cdr(Ops),
                Old,
                New,
                al_cons(case ((xa_air_v_op_tag(O) =:= var) andalso (xa_air_v_op_arg1(O) =:= Old)) of
                    true -> [var, New];
                    false -> O
                end, Acc)
            )
    end.

%% Retain only the `"fix"` fact from fact list `fs` (dropping stale `(range ...)`, `"nonzero"`, etc.).
% local
xa_word_ziv_keep_fix_facts(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not al_pairp(al_car(Fs))) andalso (al_str(al_car(Fs)) =:= "fix")) of
            true -> xa_word_ziv_keep_fix_facts(al_cdr(Fs), al_cons(al_car(Fs), Acc));
            false -> xa_word_ziv_keep_fix_facts(al_cdr(Fs), Acc)
        end
    end.

%% Replace parameter `pidx` facts with `"fix"`-only facts, leaving all other parameters unchanged.
% local
% -spec xa_word_ziv_strip_param_range(any(), integer(), any()) -> any().
xa_word_ziv_strip_param_range(Params, Pidx, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            Np = case (Pidx =:= 0) of
                true ->
                    Nfs = xa_word_ziv_keep_fix_facts(xa_air_v_param_facts(P), nil),
                    case (Nfs =:= nil orelse Nfs =:= []) of
                        true -> [xa_air_v_param_name(P), xa_air_v_param_type(P)];
                        false -> [xa_air_v_param_name(P), xa_air_v_param_type(P), Nfs]
                    end;
                false -> P
            end,
            xa_word_ziv_strip_param_range(al_cdr(Params), al_wrap((Pidx - 1)), al_cons(Np, Acc))
    end.

%% Clear stale value facts on shifted IV instructions in `xs`.
% local
xa_word_ziv_strip_insts_facts(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            xa_word_ziv_strip_insts_facts(
                al_cdr(Xs),
                al_cons(xa_air_mk_inst(
                    xa_air_inst_dsts(Ins),
                    xa_air_inst_op(Ins),
                    xa_air_inst_args(Ins),
                    nil,
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ), Acc)
            )
    end.

%% Find the unique non-latch preheader block `pbid` jumping directly to `hnm` (returns `pbid` or -1).
% local
% -spec xa_word_ziv_find_pre(list(), integer(), integer(), any(), any(), any()) -> any().
xa_word_ziv_find_pre(Blocks, B, Nb, Hnm, Lbid, Found) ->
    case (B >= Nb) of
        true -> Found;
        false -> case (B =:= Lbid) of
            true -> xa_word_ziv_find_pre(Blocks, al_wrap((B + 1)), Nb, Hnm, Lbid, Found);
            false -> Bt = xa_air_blk_term(al_at(Blocks, B)),
            Hit = ((not (Bt =:= nil orelse Bt =:= [])) andalso
                (al_str(xa_air_term_op(Bt)) =:= "jump") andalso
                al_pairp(xa_air_term_args(Bt)) andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Bt))) =:= 'blk-ref') andalso
                (xa_air_v_op_arg1(al_car(xa_air_term_args(Bt))) =:= Hnm)),
            case al_truthy(Hit) of
                true ->
                    case (Found >= 0) of
                        true -> -1;
                        false -> xa_word_ziv_find_pre(Blocks, al_wrap((B + 1)), Nb, Hnm, Lbid, B)
                    end;
                false -> xa_word_ziv_find_pre(Blocks, al_wrap((B + 1)), Nb, Hnm, Lbid, Found)
            end
        end
    end.

%% Last element of a non-empty list.
% local
xa_word_ziv_last(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_word_ziv_last(al_cdr(Xs))
    end.

%% Convert vector slice.
% local
% -spec xa_word_ziv_v2l(list(), integer(), integer(), any()) -> any().
xa_word_ziv_v2l(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_word_ziv_v2l(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Acc))
    end.

%% Build the transformed preheader, header, latch, and optional exit trampoline for a matched zero-IV loop.
% local
xa_word_loop_zero_iv_build(Blocks, Nb, Hbid, Pbid, Lbid, Hblk, Pblk, Lblk, Ip, Pidx, C0, Lim, D1, I0, I1, Ta, Tref, Fref, Pargs, Sp, Valtbl, Blkidx, Bm, Extra, Used) ->
    Sfx = ("_" ++ al_str(Hbid)),
    Hnm = xa_air_blk_name(Hblk),
    Ht = xa_air_blk_term(Hblk),
    Pt = xa_air_blk_term(Pblk),
    Lt = xa_air_blk_term(Lblk),
    Vn = xa_air_opt_licm_fresh("_ziv_v", Sfx, 0, Valtbl, Used),
    U1 = al_put(Used, Vn, true),
    VIns = xa_air_mk_inst(
        [[Vn, "val"]],
        "l.fix.word",
        [['imm-i', al_wrap((C0 - Lim))]],
        nil,
        nil,
        [["tag0", true]]
    ),
    Pi = xa_air_blk_insts(Pblk),
    Npi = xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(Pi, 0, al_len(Pi), nil), [VIns])),
    Npt = xa_air_mk_term(
        "jump",
        [['blk-ref', Hnm, xa_word_ziv_list_set(Pargs, Pidx, [var, Vn], nil)]],
        xa_air_term_src(Pt),
        xa_air_term_attrs(Pt)
    ),
    Npblk = xa_air_mk_blk(
        xa_air_blk_id(Pblk),
        xa_air_blk_name(Pblk),
        xa_air_blk_params(Pblk),
        Npi,
        Npt,
        xa_air_blk_attrs(Pblk)
    ),
    Ib = xa_air_v_dst_name(al_car(xa_air_inst_dsts(I0))),
    Ni0 = xa_air_mk_inst(
        xa_air_inst_dsts(I0),
        xa_air_inst_op(I0),
        xa_air_inst_args(I0),
        nil,
        xa_air_inst_src(I0),
        xa_air_inst_attrs(I0)
    ),
    Nhi = al_vec([
        Ni0,
        xa_air_mk_inst(
            D1,
            "l.lt",
            [[var, Ib], ['imm-i', 0]],
            nil,
            xa_air_inst_src(I1),
            xa_air_inst_attrs(I1)
        )
    ]),
    Fargs = xa_air_v_op_arg2(Fref),
    NeedEx = xa_word_ziv_ops_ref_p(Fargs, al_put(#{}, Ip, true)),
    ExNm = case al_truthy(NeedEx) of
        true -> xa_air_opt_licm_fresh("_ziv_ex", Sfx, 0, Blkidx, U1);
        false -> ""
    end,
    U2 = case al_truthy(NeedEx) of
        true -> al_put(U1, ExNm, true);
        false -> U1
    end,
    Xb = case al_truthy(NeedEx) of
        true -> xa_air_opt_licm_fresh("_ziv_xb", Sfx, 0, Valtbl, U2);
        false -> ""
    end,
    U3 = case al_truthy(NeedEx) of
        true -> al_put(U2, Xb, true);
        false -> U2
    end,
    Xr = case al_truthy(NeedEx) of
        true -> xa_air_opt_licm_fresh("_ziv_xr", Sfx, 0, Valtbl, U3);
        false -> ""
    end,
    U4 = case al_truthy(NeedEx) of
        true -> al_put(U3, Xr, true);
        false -> U3
    end,
    Xv = case al_truthy(NeedEx) of
        true -> xa_air_opt_licm_fresh("_ziv_xv", Sfx, 0, Valtbl, U4);
        false -> ""
    end,
    U5 = case al_truthy(NeedEx) of
        true -> al_put(U4, Xv, true);
        false -> U4
    end,
    ExBlk = case al_truthy(NeedEx) of
        true ->
            Ei0 = xa_air_mk_inst([[Xb, "i64"]], "l.val.bits", [[var, Ip]], nil, nil, nil),
            Ei1 = xa_air_mk_inst([[Xr, "i64"]], "l.add", [[var, Xb], ['imm-i', Lim]], nil, nil, nil),
            Ei2 = xa_air_mk_inst([[Xv, "val"]], "l.fix.word", [[var, Xr]], nil, nil, [["tag0", true]]),
            Et = xa_air_mk_term(
                "jump",
                [['blk-ref', xa_air_v_op_arg1(Fref), xa_word_ziv_subst_ops(Fargs, Ip, Xv, nil)]],
                nil,
                nil
            ),
            xa_air_mk_blk(al_wrap((Nb + xa_list_len(Extra))), ExNm, nil, al_vec([Ei0, Ei1, Ei2]), Et, ["cold"]);
        false -> nil
    end,
    Nht = case al_truthy(NeedEx) of
        true ->
            xa_air_mk_term(
                "br",
                [al_nth(0, Ta), Tref, ['blk-ref', ExNm, nil]],
                xa_air_term_src(Ht),
                xa_air_term_attrs(Ht)
            );
        false -> Ht
    end,
    Nhblk = xa_air_mk_blk(
        xa_air_blk_id(Hblk),
        Hnm,
        xa_word_ziv_strip_param_range(xa_air_blk_params(Hblk), Pidx, nil),
        Nhi,
        Nht,
        xa_air_blk_attrs(Hblk)
    ),
    Ov = al_nth(0, Sp),
    Nli = xa_air_list_to_vec(
        xa_append_fast(
            xa_word_ziv_v2l(Ov, 0, al_len(Ov), nil),
            xa_word_ziv_strip_insts_facts(al_nth(1, Sp), nil)
        )
    ),
    Nlblk = xa_air_mk_blk(
        xa_air_blk_id(Lblk),
        xa_air_blk_name(Lblk),
        xa_air_blk_params(Lblk),
        Nli,
        Lt,
        xa_air_blk_attrs(Lblk)
    ),
    Bm1 = al_put(al_put(al_put(Bm, Pbid, Npblk), Hbid, Nhblk), Lbid, Nlblk),
    [
        Bm1,
        case (ExBlk =:= nil orelse ExBlk =:= []) of
            true -> Extra;
            false -> al_cons(ExBlk, Extra)
        end,
        U5
    ].

%% Shift pure trip-counter loop IVs.
% local
% -spec xa_word_loop_zero_iv_try(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_word_loop_zero_iv_try(Blocks, Nb, Hbid, Blkidx, Valtbl, InCnt, Fconsts, Bm, Extra, Used) ->
    Hblk = al_at(Blocks, Hbid),
    Hnm = xa_air_blk_name(Hblk),
    Hi = xa_air_blk_insts(Hblk),
    Ht = xa_air_blk_term(Hblk),
    case (not ((Hbid > 0) andalso
        (maps:get(Hbid, InCnt, nil) =:= 2) andalso
        (al_len(Hi) =:= 2) andalso
        (not (Ht =:= nil orelse Ht =:= [])) andalso
        (al_str(xa_air_term_op(Ht)) =:= "br") andalso
        (xa_list_len(xa_air_term_args(Ht)) =:= 3))) of
        true -> nil;
        false ->
            I0 = al_at(Hi, 0),
            I1 = al_at(Hi, 1),
            D0 = xa_air_inst_dsts(I0),
            A0 = xa_air_inst_args(I0),
            D1 = xa_air_inst_dsts(I1),
            A1 = xa_air_inst_args(I1),
            Ta = xa_air_term_args(Ht),
            Tref = al_nth(1, Ta),
            Fref = al_nth(2, Ta),
            case (not ((al_str(xa_air_inst_op(I0)) =:= "l.val.bits") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                al_null(al_cdr(D0)) andalso
                (is_list(A0) andalso A0 =/= []) andalso
                al_null(al_cdr(A0)) andalso
                (xa_air_v_op_tag(al_car(A0)) =:= var) andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.lt") andalso
                (is_list(D1) andalso D1 =/= []) andalso
                al_null(al_cdr(D1)) andalso
                (xa_list_len(A1) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A1)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_tag(al_nth(0, Ta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ta)) =:= xa_air_v_dst_name(al_car(D1))) andalso
                (xa_air_v_op_tag(Tref) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(Tref)) andalso
                (xa_air_v_op_tag(Fref) =:= 'blk-ref'))) of
                true -> nil;
                false ->
                    Ip = xa_air_v_op_arg1(al_car(A0)),
                    Ib = xa_air_v_dst_name(al_car(D0)),
                    Lim = xa_air_v_op_arg1(al_nth(1, A1)),
                    Pidx = xa_word_ziv_param_idx(xa_air_blk_params(Hblk), Ip, 0),
                    Tbid = maps:get(xa_air_v_op_arg1(Tref), Blkidx, nil),
                    case (not (is_number(Lim) andalso
                        (not is_float(Lim)) andalso
                        (Lim >= 8) andalso
                        (Lim =< 1152921504606846968) andalso
                        ((Lim band 7) =:= 0) andalso
                        (Pidx >= 0) andalso
                        (al_str(xa_air_v_param_type(al_nth(Pidx, xa_air_blk_params(Hblk)))) =:= "val") andalso
                        is_number(Tbid) andalso
                        (not (Tbid =:= Hbid)))) of
                        true -> nil;
                        false ->
                            Ch = xa_word_loop_pair_chain(Tbid, Blocks, Blkidx, InCnt, Hnm, nil, #{}, 8),
                            case ((Ch =:= nil orelse Ch =:= []) orelse al_null(al_car(Ch))) of
                                true -> nil;
                                false ->
                                    Cids = al_car(Ch),
                                    Lbid = xa_word_ziv_last(Cids),
                                    Pbid = xa_word_ziv_find_pre(Blocks, 0, Nb, Hnm, Lbid, -1),
                                    case ((Pbid < 0) orelse
                                        maps:is_key(Pbid, Bm) orelse
                                        maps:is_key(Hbid, Bm) orelse
                                        maps:is_key(Lbid, Bm)) of
                                        true -> nil;
                                        false ->
                                            Pblk = al_at(Blocks, Pbid),
                                            Pt = xa_air_blk_term(Pblk),
                                            Pargs = xa_air_v_op_arg2(al_car(xa_air_term_args(Pt))),
                                            InitOp = al_nth(Pidx, Pargs),
                                            C0 = case (xa_air_v_op_tag(InitOp) =:= var) of
                                                true -> maps:get(xa_air_v_op_arg1(InitOp), Fconsts, nil);
                                                false -> nil
                                            end,
                                            Lblk = al_at(Blocks, Lbid),
                                            Lt = xa_air_blk_term(Lblk),
                                            Largs = xa_air_v_op_arg2(al_car(xa_air_term_args(Lt))),
                                            NextOp = al_nth(Pidx, Largs),
                                            case (not (is_number(C0) andalso (xa_air_v_op_tag(NextOp) =:= var))) of
                                                true -> nil;
                                                false ->
                                                    Inext = xa_air_v_op_arg1(NextOp),
                                                    Sp = xa_word_ziv_split_latch(
                                                        xa_air_blk_insts(Lblk),
                                                        0,
                                                        al_len(xa_air_blk_insts(Lblk)),
                                                        Ip,
                                                        Ib,
                                                        Inext,
                                                        nil,
                                                        nil,
                                                        0,
                                                        nil,
                                                        nil,
                                                        nil
                                                    ),
                                                    SkipM = al_put(al_put(#{}, Hbid, true), Lbid, true),
                                                    case ((Sp =:= nil orelse Sp =:= []) orelse
                                                        al_truthy(xa_word_ziv_other_ref_p(Blocks, 0, Nb, SkipM, al_nth(3, Sp))) orelse
                                                        al_truthy(xa_word_ziv_ops_ref_p(xa_air_v_op_arg2(Fref), al_put(#{}, Ib, true))) orelse
                                                        al_truthy(xa_word_ziv_ops_ref_p(xa_word_ziv_list_set(Largs, Pidx, ['imm-i', 0], nil), al_nth(3, Sp)))) of
                                                        true -> nil;
                                                        false ->
                                                            xa_word_loop_zero_iv_build(
                                                                Blocks,
                                                                Nb,
                                                                Hbid,
                                                                Pbid,
                                                                Lbid,
                                                                Hblk,
                                                                Pblk,
                                                                Lblk,
                                                                Ip,
                                                                Pidx,
                                                                C0,
                                                                Lim,
                                                                D1,
                                                                I0,
                                                                I1,
                                                                Ta,
                                                                Tref,
                                                                Fref,
                                                                Pargs,
                                                                Sp,
                                                                Valtbl,
                                                                Blkidx,
                                                                Bm,
                                                                Extra,
                                                                Used
                                                            )
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Scan blocks `b..nb-1`, shifting eligible pure counted-loop IVs to zero-based `rem = i - L`.
% local
% -spec xa_word_loop_zero_iv_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_word_loop_zero_iv_scan(Blocks, B, Nb, Blkidx, Valtbl, InCnt, Fconsts, Bm, Extra, Used) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Extra);
        false ->
            R = xa_word_loop_zero_iv_try(Blocks, Nb, B, Blkidx, Valtbl, InCnt, Fconsts, Bm, Extra, Used),
            case (R =:= nil orelse R =:= []) of
                true ->
                    xa_word_loop_zero_iv_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        InCnt,
                        Fconsts,
                        Bm,
                        Extra,
                        Used
                    );
                false ->
                    xa_word_loop_zero_iv_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        Valtbl,
                        InCnt,
                        Fconsts,
                        al_nth(0, R),
                        al_nth(1, R),
                        al_nth(2, R)
                    )
            end
    end.

%% Function-level driver applying zero-based trip-counter IV shifting across `fn`.
% local
xa_word_loop_zero_iv_fn(Fn) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    Blkidx = xa_air_fn_blkidx(Fn),
    Valtbl = xa_air_fn_valtbl(Fn),
    Sc = xa_word_l_unroll_scan_lm(Blocks, 0, Nb, Blkidx, #{}, al_put(#{}, 0, 1)),
    Fc = xa_word_ziv_fix_consts(Blocks, 0, Nb, #{}),
    R = xa_word_loop_zero_iv_scan(Blocks, 0, Nb, Blkidx, Valtbl, al_cdr(Sc), Fc, #{}, nil, #{}),
    case (al_len(al_car(R)) =:= 0) of
        true -> Fn;
        false ->
            Bl0 = xa_air_opt_h_merge_blks(Blocks, 0, Nb, al_car(R), nil),
            Bl1 = case al_null(al_cdr(R)) of
                true -> Bl0;
                false -> xa_air_list_to_vec(xa_append_fast(xa_word_ziv_v2l(Bl0, 0, al_len(Bl0), nil), lists:reverse(al_cdr(R))))
            end,
            xa_air_opt_rebuild_fn(Fn, Bl1)
    end.

%% Public post-loop-pass cleanup driver called at the end of `xa-air-opt-loop-fn`, verified by `xa-air-opt-loop-fn-ok-p`.
xa_word_loop_post_opt(Fn) ->
    Out = xa_word_loop_zero_iv_fn(xa_word_loop_remat_iv_fn(xa_air_opt_licm_fn(xa_word_loop_pair_add_k_fn(xa_word_loop_post_iter(Fn, 4))))),
    case al_truthy(xa_air_opt_loop_fn_ok_p(Out)) of
        true -> Out;
        false -> Fn
    end.

%% Helper for `xa-word-loop-post-selftest`: parse one single-function AIR-L module, run `fn-op`, and return printed IR.
% local
xa_word_loop_st_run(Src, UseBce) ->
    Pr = xa_air_parse_str(Src),
    case (not al_truthy(al_car(Pr))) of
        true -> "";
        false ->
            Fn0 = al_car(xa_air_mod_funcs(al_cdr(Pr))),
            Out = case al_truthy(UseBce) of
                true -> xa_word_l_bce_sar_fn(Fn0);
                false -> xa_word_loop_post_opt(Fn0)
            end,
            xa_air_print_fn(Out)
    end.

%% Soundness self-test for zero-IV, unroll/BCE sar folding (`in-cnt[0] = 1`, `seen-fix`, `largs` ban) and `mv-exact`.
xa_word_loop_post_selftest() ->
    Z1 = xa_word_loop_st_run(
        "(air-module m (func f ((i val (fix)) (m i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((i val (fix)) (m i64)) (= (ib i64) (l.val.bits i)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (m2 i64) (l.add m (i 1))) (jump entry inext m2))\n                  (block done () (= (c2 b1) (l.eq m (i 0))) (br c2 pre retblk))\n                  (block pre () (= (z val) (h.const (i 0)) (facts fix)) (jump entry z (i 1)))\n                  (block retblk () (ret m))))",
        nil
    ),
    Z2 = xa_word_loop_st_run(
        "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t)) (jump hdr inext ib2))\n                  (block done () (ret k))))",
        nil
    ),
    Z3 = xa_word_loop_st_run(
        "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (= (c1 val) (h.const (i 10)) (facts fix)) (jump hdr z (i 0)))\n                  (block hdr ((ip val (fix)) (k i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (jump hdr c1 ib2))\n                  (block done () (ret k))))",
        nil
    ),
    Zp = xa_word_loop_st_run(
        "(air-module m (func f () -> (i64) (attrs (effects div) loop-opt)\n                  (block entry () (= (z val) (h.const (i 0)) (facts fix)) (jump hdr z (i 1)))\n                  (block hdr ((ip val (fix)) (acc i64)) (= (ib i64) (l.val.bits ip)) (= (c b1) (l.lt ib (i 80))) (br c latch done))\n                  (block latch () (= (ib2 i64) (l.add ib (i 8))) (= (inext val) (l.fix.word ib2) (attr tag0 t))\n                    (= (acc2 i64) (l.add acc (i 13))) (jump hdr inext acc2))\n                  (block done () (ret acc))))",
        nil
    ),
    U1 = xa_word_loop_st_run(
        "(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (lv i64) (l.sub lim (i 16))) (= (c b1) (l.lt x lv)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (= (g b1) (l.lt lv lim)) (br g (entry lim d) (done2 d)))\n                  (block done () (ret (i 0))) (block done2 ((r i64)) (ret r))))",
        nil
    ),
    B1 = xa_word_loop_st_run(
        "(air-module m (func f ((lim i64) (x i64)) -> (i64) (attrs (effects div) loop-opt)\n                  (block entry ((lim i64) (x i64)) (= (c b1) (l.lt x lim)) (br c body done))\n                  (block body () (= (i0 i64) (l.sar x (i 3))) (= (x16 i64) (l.add x (i 16))) (= (i1 i64) (l.sar x16 (i 3)))\n                    (= (d i64) (l.sub i1 i0)) (jump entry lim d))\n                  (block done () (= (lc i64) (l.add lim (i 16))) (= (g b1) (l.gt lc lim)) (br g (entry lim x) retblk))\n                  (block retblk () (ret x))))",
        true
    ),
    Mp = xa_air_parse_str("(air-module m\n                  (func g ((x val)) -> (val val) (attrs noinline (effects div))\n                    (block entry ((x val)) (= (c val) (h.const (i 1))) (ret x c)))\n                  (func mid ((x val)) -> (val val) (attrs (effects div))\n                    (block entry ((x val)) (= (k b1) (h.null? x)) (br k fast slow))\n                    (block fast () (= (c val) (h.const (i 2))) (ret x c))\n                    (block slow () (tailcall (sym g) x)))\n                  (func top ((x val)) -> (val) (attrs (effects div))\n                    (block entry ((x val)) (= ((a val) (b val)) (call (sym mid) x) (attr mv-exact t)) (ret b))))"),
    Mo = case al_truthy(al_car(Mp)) of
        true -> xa_air_opt_h_mod(al_cdr(Mp));
        false -> [nil]
    end,
    Mt = case al_truthy(al_car(Mo)) of
        true -> xa_air_print_fn(al_nth(2, xa_air_mod_funcs(al_cdr(Mo))));
        false -> ""
    end,
    ((string_find(Z1, "(l.lt ib (i 80))", 0) >= 0) andalso
        (string_find(Z2, "(l.lt ib (i 80))", 0) >= 0) andalso
        (string_find(Z3, "(l.lt ib (i 80))", 0) >= 0) andalso
        (string_find(Zp, "(l.lt ib (i 0))", 0) >= 0) andalso
        (string_find(U1, "(l.sar x16 (i 3))", 0) >= 0) andalso
        (string_find(B1, "(l.sar x16 (i 3))", 0) >= 0) andalso
        (string_find(Mt, "(call (sym g)", 0) >= 0) andalso
        (string_find(Mt, "(attr mv-exact t)", 0) >= 0)).

%% True when a static `f64` data payload represents exact IEEE-754 `+0.0` (never `-0.0` or non-zero).
% local
xa_air_opt_h_f64_pos_zero_p(Payload) ->
    case is_float(Payload) of
        true -> ((Payload == 0.0) andalso (al_str(Payload) =:= "0.0"));
        false -> case is_list(Payload) of
            true -> ((Payload =:= "0.0") orelse (Payload =:= "0") orelse (Payload =:= "+0.0"));
            false -> nil
        end
    end.

%% Records extra static-data metadata (`literal-vecs` and exact `+0.0` `f64-zeros`) into `data-kinds`.
% local
xa_air_opt_h_dk_extra(Next, Acc, Name, Kind, Payload) ->
    case ((Kind =:= "vec") andalso (is_tuple(Payload) andalso element(1, Payload) =:= al_vec)) of
        true -> Old = maps:get('literal-vecs', Acc, nil),
        al_put(Next, 'literal-vecs', al_put(case (Old =:= nil orelse Old =:= []) of
    true -> #{};
    false -> Old
end, Name, Payload));
        false -> case ((Kind =:= "f64") andalso al_truthy(xa_air_opt_h_f64_pos_zero_p(Payload))) of
            true -> Old_1 = maps:get('f64-zeros', Acc, nil),
            al_put(Next, 'f64-zeros', al_put(case (Old_1 =:= nil orelse Old_1 =:= []) of
    true -> #{};
    false -> Old_1
end, Name, true));
            false -> Next
        end
    end.

%% Indexes static data kinds for cloning, boxed literal payloads, `+0.0` labels, and symbol escapes (`'data-esc`).
xa_air_opt_h_inline_build_data_kinds(DataList, Acc) ->
    case (DataList =:= nil orelse DataList =:= []) of
        true -> Acc;
        false ->
            D = al_car(DataList),
            Name = al_str(al_nth(0, D)),
            Kind = al_str(al_nth(1, D)),
            Payload = al_nth(2, D),
            Acc0 = case al_null(maps:get('data-esc', Acc, nil)) of
                true -> al_put(Acc, 'data-esc', xa_air_ipa2_scan_data(DataList, #{}));
                false -> Acc
            end,
            Next = al_put(Acc0, Name, Kind),
            xa_air_opt_h_inline_build_data_kinds(
                al_cdr(DataList),
                xa_air_opt_h_dk_extra(Next, Acc0, Name, Kind, Payload)
            )
    end.

%% Stamps `(attr f64-zero t)` onto `(h.const (data lbl))` instructions whose label is in `f0m`.
% local
% -spec xa_air_opt_h_stamp_f0_insts(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_h_stamp_f0_insts(Insts, I, N, F0m, Acc, Chg) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Insts
end, Chg);
        false ->
            Ins = al_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Args = xa_air_inst_args(Ins),
            Attrs = xa_air_inst_attrs(Ins),
            Hit = ((Opstr =:= "h.const") andalso
                (is_list(Args) andalso Args =/= []) andalso
                (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') andalso
                maps:is_key(al_str(xa_air_v_op_arg1(al_car(Args))), F0m) andalso
                (not al_truthy(xa_air_v_has_attr_p(Attrs, "f64-zero")))),
            Ins1 = case al_truthy(Hit) of
                true ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Ins),
                        Op,
                        Args,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        al_cons(["f64-zero", true], Attrs)
                    );
                false -> Ins
            end,
            Nacc = case al_truthy(Chg) of
                true -> al_cons(Ins1, Acc);
                false -> case al_truthy(Hit) of
                    true -> al_cons(Ins1, xa_air_opt_gvn_prefix(Insts, 0, I, nil));
                    false -> nil
                end
            end,
            xa_air_opt_h_stamp_f0_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                F0m,
                Nacc,
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Hit end
            )
    end.

%% Applies `xa-air-opt-h-stamp-f0-insts` across blocks `b..nb-1`, returning `(blocks . changed)`.
% local
% -spec xa_air_opt_h_stamp_f0_blks(list(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_h_stamp_f0_blks(Blocks, B, Nb, F0m, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            al_cons(case al_truthy(Chg) of
    true -> xa_air_list_to_vec(lists:reverse(Acc));
    false -> Blocks
end, Chg);
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_opt_h_stamp_f0_insts(Insts, 0, al_len(Insts), F0m, nil, nil),
            Nblk = case al_truthy(al_cdr(R)) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_car(R),
                        xa_air_blk_term(Blk),
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_opt_h_stamp_f0_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                F0m,
                al_cons(Nblk, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(R) end
            )
    end.

%% Stamps verified `+0.0` data attributes on `loop-opt` functions for branchless `fabs` shadow-box soundness.
% local
xa_air_opt_h_stamp_f0_fns(Funcs, Orig, F0m, Acc, Chg) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            case al_truthy(Chg) of
                true -> lists:reverse(Acc);
                false -> Orig
            end;
        false ->
            Fn = al_car(Funcs),
            Ok = case al_truthy(xa_air_opt_licm_tag_p(xa_air_fn_attrs(Fn), "loop-opt")) of
                true ->
                    (not al_truthy(xa_air_v_has_attr_p(xa_air_fn_attrs(Fn), "h-final")));
                false -> nil
            end,
            R = case al_truthy(Ok) of
                true -> xa_air_opt_h_stamp_f0_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), F0m, nil, nil);
                false -> nil
            end,
            Fchg = case (not (R =:= nil orelse R =:= [])) of true -> al_cdr(R); false -> nil end,
            Nfn = case al_truthy(Fchg) of
                true -> xa_air_opt_rebuild_fn_bi(Fn, al_car(R), xa_air_fn_blkidx(Fn));
                false -> Fn
            end,
            xa_air_opt_h_stamp_f0_fns(
                al_cdr(Funcs),
                Orig,
                F0m,
                al_cons(Nfn, Acc),
                case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Fchg end
            )
    end.

%% Runs `-O2` multi-value return-slot fact stamping and exact `+0.0` `f64` data tagging with zero `-O1` allocation.
xa_air_opt_h_mv_stamp_fns_dk(Funcs, DataKinds) ->
    case (not al_truthy(xa_air_opt_par_any_loop_opt_p(Funcs))) of
        true -> Funcs;
        false ->
            F1 = xa_air_opt_h_mv_stamp_fns(Funcs),
            F0m = case is_map(DataKinds) of
                true -> maps:get('f64-zeros', DataKinds, nil);
                false -> nil
            end,
            case ((F0m =:= nil orelse F0m =:= []) orelse (al_len(F0m) =:= 0)) of
                true -> F1;
                false -> xa_air_opt_h_stamp_f0_fns(F1, F1, F0m, nil, nil)
            end
    end.

%% ---------------------------------------------------------------------------- Bit-Exact `(l.sar x (i 3))`.
% -spec xa_air_s3_inst_uw(any(), any(), any(), any()) -> integer().
xa_air_s3_inst_uw(Op, As, UwM, Valtbl) ->
    case ((Op =:= "l.ctz") orelse (Op =:= "l.clz") orelse (Op =:= "l.popcnt")) of
        true -> 7;
        false -> case ((Op =:= "l.zext") andalso
            (is_list(As) andalso As =/= []) andalso
            al_pairp(al_cdr(As)) andalso
            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
            true -> St = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Valtbl),
            case al_truthy(xa_air_v_type_is_p(St, "i8")) of
                true -> 8;
                false -> case al_truthy(xa_air_v_type_is_p(St, "i16")) of
                    true -> 16;
                    false -> case al_truthy(xa_air_v_type_is_p(St, "i32")) of
                        true -> 32;
                        false -> 64
                    end
                end
            end;
            false -> case ((Op =:= "l.shr") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                true -> K = xa_air_v_op_arg1(al_nth(1, As)),
                case (al_truthy(xa_air_s3_fixnum_p(K)) andalso (K >= 1) andalso (K =< 63)) of
                    true -> al_wrap((64 - K));
                    false -> 64
                end;
                false -> case ((Op =:= "l.and") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                    true -> M = xa_air_v_op_arg1(al_nth(1, As)),
                    case ((not is_number(M)) orelse is_float(M) orelse (M < 0)) of
                        true -> 64;
                        false -> case (M =< 255) of
                            true -> 8;
                            false -> case (M =< 65535) of
                                true -> 16;
                                false -> case (M =< 4294967295) of
                                    true -> 32;
                                    false -> case (M =< 1152921504606846975) of
                                        true -> 60;
                                        false -> 64
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (((Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true -> U0 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), UwM, nil),
                        U1 = maps:get(xa_air_v_op_arg1(al_nth(1, As)), UwM, nil),
                        W0 = case ((not (U0 =:= nil orelse U0 =:= [])) andalso (U0 >= 0) andalso (U0 =< 64)) of
                            true -> U0;
                            false -> 64
                        end,
                        W1 = case ((not (U1 =:= nil orelse U1 =:= [])) andalso (U1 >= 0) andalso (U1 =< 64)) of
                            true -> U1;
                            false -> 64
                        end,
                        case (W0 > W1) of
                            true -> W0;
                            false -> W1
                        end;
                        false -> case ((Op =:= "l.shl") andalso
                            (is_list(As) andalso As =/= []) andalso
                            al_pairp(al_cdr(As)) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                            true -> K_1 = xa_air_v_op_arg1(al_nth(1, As)),
                            U0_1 = maps:get(xa_air_v_op_arg1(al_nth(0, As)), UwM, nil),
                            W0_1 = case ((not (U0_1 =:= nil orelse U0_1 =:= [])) andalso (U0_1 >= 0) andalso (U0_1 =< 64)) of
                                true -> U0_1;
                                false -> 64
                            end,
                            case (al_truthy(xa_air_s3_fixnum_p(K_1)) andalso
                                (K_1 >= 0) andalso
                                (K_1 =< 63) andalso
                                (al_wrap((W0_1 + K_1)) < 64)) of
                                true -> al_wrap((W0_1 + K_1));
                                false -> 64
                            end;
                            false -> 64
                        end
                    end
                end
            end
        end
    end.

%% True when `(l.sar (l.shl v (i 3)) (i 3)) === v` for all values of `v` (signed or unsigned <= 60 bits).
xa_air_s3_fits60_p(V, DefM, UwM, Valtbl) ->
    U = maps:get(V, UwM, nil),
    case ((not (U =:= nil orelse U =:= [])) andalso (U >= 0) andalso (U =< 60)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ins = maps:get(V, DefM, nil),
                case (Ins =:= nil orelse Ins =:= []) of
                    true -> nil;
                    false ->
                        Op = al_str(xa_air_inst_op(Ins)),
                        As = xa_air_inst_args(Ins),
                        case case (Op =:= "l.sext") of
                            true ->
                                case (is_list(As) andalso As =/= []) of
                                    true ->
                                        case al_pairp(al_cdr(As)) of
                                            true ->
                                                case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                                    true ->
                                                        begin
                                                            St = xa_air_v_val_type(xa_air_v_op_arg1(al_nth(1, As)), Valtbl),
                                                            case xa_air_v_type_is_p(St, "i32") of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case xa_air_v_type_is_p(St, "i16") of
                                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                        _ ->
                                                                            xa_air_v_type_is_p(St, "i8")
                                                                    end
                                                            end
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                case (Op =:= "l.sar") of
                                    true ->
                                        case (is_list(As) andalso As =/= []) of
                                            true ->
                                                case al_pairp(al_cdr(As)) of
                                                    true ->
                                                        case (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') of
                                                            true ->
                                                                begin
                                                                    K = xa_air_v_op_arg1(al_nth(1, As)),
                                                                    case al_truthy(xa_air_s3_fixnum_p(K)) of true -> ((K >= 3) andalso (K =< 63)); false -> nil end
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
                end
            end
    end.

%% Rewrite `(l.sar v (i 3))` in one block using intra-block `def-m`/`uw-m`.
xa_air_s3_try_rw(V, DefM, UwM, Valtbl) ->
    Ins = maps:get(V, DefM, nil),
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.shl") andalso
                (is_list(As) andalso As =/= []) andalso
                al_pairp(al_cdr(As)) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                true ->
                    X = xa_air_v_op_arg1(al_nth(0, As)),
                    K = xa_air_v_op_arg1(al_nth(1, As)),
                    Ux = maps:get(X, UwM, nil),
                    Wx = case ((not (Ux =:= nil orelse Ux =:= [])) andalso (Ux >= 0) andalso (Ux =< 64)) of
                        true -> Ux;
                        false -> 64
                    end,
                    case ((K =:= 3) andalso al_truthy(xa_air_s3_fits60_p(X, DefM, UwM, Valtbl))) of
                        true -> [copy, X];
                        false -> case (al_truthy(xa_air_s3_fixnum_p(K)) andalso
                            (K > 3) andalso
                            (K =< 60) andalso
                            (al_wrap((Wx + K)) =< 63)) of
                            true -> [shl, X, al_wrap((K - 3))];
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

% local
% -spec xa_air_s3_rw_insts(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_s3_rw_insts(Insts, I, N, DefM, UwM, Valtbl, Pfx, SubM, Taken, Acc, Chg) ->
    case (I >= N) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Insts
                end,
                Chg,
                Taken,
                SubM
            ];
        false ->
            Orig = al_at(Insts, I),
            Ins = case (al_len(SubM) =:= 0) of
                true -> Orig;
                false ->
                    xa_air_mk_inst(
                        xa_air_inst_dsts(Orig),
                        xa_air_inst_op(Orig),
                        xa_air_opt_subst_ops(xa_air_inst_args(Orig), SubM, nil),
                        xa_air_inst_facts(Orig),
                        xa_air_inst_src(Orig),
                        xa_air_inst_attrs(Orig)
                    )
            end,
            SubC = case Chg of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Orig =:= Ins))
            end,
            Op = al_str(xa_air_inst_op(Ins)),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            One = ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (al_str(xa_air_v_dst_type(al_car(Ds))) =:= "i64")),
            D0 = case al_truthy(One) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            IsSar3 = case al_truthy(One) of
                true ->
                    ((Op =:= "l.sar") andalso
                        (is_list(As) andalso As =/= []) andalso
                        al_pairp(al_cdr(As)) andalso
                        al_null(al_cdr(al_cdr(As))) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, As)) =:= 3));
                false -> nil
            end,
            R0 = case al_truthy(IsSar3) of
                true -> xa_air_s3_try_op(al_nth(0, As), DefM, UwM, Valtbl, 2);
                false -> nil
            end,
            BaseAcc = case al_truthy(Chg) of
                true -> Acc;
                false -> xa_air_opt_gvn_prefix(Insts, 0, I, nil)
            end,
            Cr = case (not (R0 =:= nil orelse R0 =:= [])) of
                true -> nil;
                false -> xa_air_s3_try_cmp(Ins, Op, Ds, As, DefM, UwM, Valtbl, (Pfx ++ al_str(I)), Taken, BaseAcc)
            end,
            case ((not (R0 =:= nil orelse R0 =:= [])) andalso (al_car(R0) =:= copy)) of
                true -> Xn = al_nth(1, R0),
                Nins = xa_air_mk_inst(
                    Ds,
                    "l.add",
                    [[var, Xn], ['imm-i', 0]],
                    xa_air_inst_facts(Ins),
                    xa_air_inst_src(Ins),
                    xa_air_inst_attrs(Ins)
                ),
                Ux = maps:get(Xn, UwM, nil),
                xa_air_s3_rw_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(DefM, D0, Nins),
                    case (Ux =:= nil orelse Ux =:= []) of
                        true -> UwM;
                        false -> al_put(UwM, D0, Ux)
                    end,
                    Valtbl,
                    Pfx,
                    al_put(SubM, D0, [var, Xn]),
                    Taken,
                    al_cons(Nins, BaseAcc),
                    true
                );
                false -> case ((not (R0 =:= nil orelse R0 =:= [])) andalso (al_car(R0) =:= shl)) of
                    true -> Nins_1 = xa_air_mk_inst(
                        Ds,
                        "l.shl",
                        [[var, al_nth(1, R0)], ['imm-i', al_nth(2, R0)]],
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_inst_attrs(Ins)
                    ),
                    Nw = xa_air_s3_inst_uw("l.shl", xa_air_inst_args(Nins_1), UwM, Valtbl),
                    xa_air_s3_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_put(DefM, D0, Nins_1),
                        case (Nw < 64) of
                            true -> al_put(UwM, D0, Nw);
                            false -> UwM
                        end,
                        Valtbl,
                        Pfx,
                        SubM,
                        Taken,
                        al_cons(Nins_1, BaseAcc),
                        true
                    );
                    false -> case ((not (R0 =:= nil orelse R0 =:= [])) andalso (al_car(R0) =:= bw)) of
                        true -> Ipfx = (Pfx ++ al_str(I)),
                        Ea = xa_air_s3_emit_r(al_nth(2, R0), (Ipfx ++ "a"), Valtbl, Taken, BaseAcc),
                        Eb = xa_air_s3_emit_r(al_nth(3, R0), (Ipfx ++ "b"), Valtbl, al_nth(2, Ea), al_nth(1, Ea)),
                        Nins_2 = xa_air_mk_inst(
                            Ds,
                            al_nth(1, R0),
                            [al_nth(0, Ea), al_nth(0, Eb)],
                            xa_air_inst_facts(Ins),
                            xa_air_inst_src(Ins),
                            xa_air_inst_attrs(Ins)
                        ),
                        xa_air_s3_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_put(DefM, D0, Nins_2),
                            UwM,
                            Valtbl,
                            Pfx,
                            SubM,
                            al_nth(2, Eb),
                            al_cons(Nins_2, al_nth(1, Eb)),
                            true
                        );
                        false -> case (not (Cr =:= nil orelse Cr =:= [])) of
                            true -> xa_air_s3_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                DefM,
                                UwM,
                                Valtbl,
                                Pfx,
                                SubM,
                                al_nth(1, Cr),
                                al_nth(0, Cr),
                                true
                            );
                            false -> xa_air_s3_rw_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                DefM,
                                UwM,
                                Valtbl,
                                Pfx,
                                SubM,
                                Taken,
                                case al_truthy(Chg) of
                                    true -> al_cons(Ins, Acc);
                                    false -> case al_truthy(SubC) of
                                        true -> al_cons(Ins, BaseAcc);
                                        false -> nil
                                    end
                                end,
                                SubC
                            )
                        end
                    end
                end
            end
    end.

% local
% -spec xa_air_s3_rw_blks(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_s3_rw_blks(Blocks, B, Nb, DefM, UwM, Valtbl, Taken, SubM, Acc, Chg) ->
    case (B >= Nb) of
        true ->
            [
                case al_truthy(Chg) of
                    true -> xa_air_list_to_vec(lists:reverse(Acc));
                    false -> Blocks
                end,
                Chg,
                SubM
            ];
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_air_s3_rw_insts(
                Insts,
                0,
                al_len(Insts),
                DefM,
                UwM,
                Valtbl,
                ("_s3_" ++ al_str(B) ++ "_"),
                SubM,
                Taken,
                nil,
                nil
            ),
            Tm0 = xa_air_blk_term(Blk),
            Sm1 = al_nth(3, R),
            Tm1 = case ((Tm0 =:= nil orelse Tm0 =:= []) orelse (al_len(Sm1) =:= 0)) of
                true -> Tm0;
                false ->
                    xa_air_mk_term(
                        xa_air_term_op(Tm0),
                        xa_air_opt_subst_ops(xa_air_term_args(Tm0), Sm1, nil),
                        xa_air_term_src(Tm0),
                        xa_air_term_attrs(Tm0)
                    )
            end,
            Bchg = case al_nth(1, R) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not (Tm0 =:= Tm1))
            end,
            Nblk = case al_truthy(Bchg) of
                true ->
                    xa_air_mk_blk(
                        xa_air_blk_id(Blk),
                        xa_air_blk_name(Blk),
                        xa_air_blk_params(Blk),
                        al_nth(0, R),
                        Tm1,
                        xa_air_blk_attrs(Blk)
                    );
                false -> Blk
            end,
            xa_air_s3_rw_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                DefM,
                UwM,
                Valtbl,
                al_nth(2, R),
                Sm1,
                al_cons(Nblk, Acc),
                case Chg of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Bchg end
            )
    end.

%% Public entry: Bit-exact cross-block `(l.sar x 3)` / `l.cmp (l.shl x 3)` cancel + BCE pair merge + raw IV unbox.
xa_air_opt_sar3_cancel_fn(Fn0) ->
    Fn = xa_air_opt_unbox_sar_fn(xa_air_opt_bce_pair_fn(Fn0)),
    case (not al_truthy(xa_air_opt_loop_enabled_p(Fn))) of
        true -> Fn;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blocks),
            Vt = xa_air_fn_valtbl(Fn),
            DefM = xa_air_s3_collect_defs(Blocks, 0, Nb, #{}),
            UwM = xa_air_s3_prop_uw(Blocks, 3, #{}, Vt),
            R = xa_air_s3_rw_blks(Blocks, 0, Nb, DefM, UwM, Vt, #{}, #{}, nil, nil),
            case (not al_truthy(al_nth(1, R))) of
                true -> Fn;
                false ->
                    Blks1 = al_nth(0, R),
                    Sm = al_nth(2, R),
                    Blks2 = case (al_len(Sm) =:= 0) of
                        true -> Blks1;
                        false -> xa_air_opt_apply_subst_blks(Blks1, 0, Nb, Sm, nil)
                    end,
                    xa_air_opt_dce_fn(xa_air_opt_rebuild_fn_bi(Fn, Blks2, xa_air_fn_blkidx(Fn)))
            end
    end.

%% Match an `i32` min/max `l.select` node (`tag-p = nil`, untagged `i64`), returning `('mm vop A B)` or nil.
% -spec xa_air_opt_lv_mmt_i32_sel(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_i32_sel(B, D, Lp, Iv, Fx) ->
    Sa = case ((D > 0) andalso (xa_air_opt_loop_def_op(B, Fx) =:= "l.select")) of
        true -> xa_air_opt_loop_def_args(B, Fx);
        false -> nil
    end,
    Cm = case (xa_list_len(Sa) =:= 3) of
        true -> xa_air_opt_lv_mmt_cmp(al_nth(0, Sa), Fx);
        false -> nil
    end,
    C0 = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> al_nth(1, Cm)
    end,
    C1 = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> al_nth(2, Cm)
    end,
    Ta = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> al_nth(1, Sa)
    end,
    Fa = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> al_nth(2, Sa)
    end,
    Ct = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_lv_mmt_sel_same_p(Ta, C0, Lp, Fx)) of
            true -> C0;
            false -> case al_truthy(xa_air_opt_lv_mmt_sel_same_p(Ta, C1, Lp, Fx)) of
                true -> C1;
                false -> nil
            end
        end
    end,
    Cf = case (Ct =:= nil orelse Ct =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_opt_lv_mmt_sel_same_p(Fa, C0, Lp, Fx)) of
            true -> C0;
            false -> case al_truthy(xa_air_opt_lv_mmt_sel_same_p(Fa, C1, Lp, Fx)) of
                true -> C1;
                false -> nil
            end
        end
    end,
    Dir = case ((Cf =:= nil orelse Cf =:= []) orelse (Ct =:= Cf)) of
        true -> nil;
        false -> xa_air_opt_lv_mm_dir(al_nth(0, Cm), C0, C1, Ct, Cf, true)
    end,
    Na = case (Dir =:= nil orelse Dir =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_i32(Ta, al_wrap((D - 1)), nil, Lp, Iv, Fx)
    end,
    Nb = case (Na =:= nil orelse Na =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_i32(Fa, al_wrap((D - 1)), nil, Lp, Iv, Fx)
    end,
    case (Nb =:= nil orelse Nb =:= []) of
        true -> nil;
        false -> [mm, al_car(Dir), Na, Nb]
    end.

%% `('mm vop A B)` of an `i32` diamond dm (children resolved by xa-air-opt-lv-mmt-i32 at depth d - 1), or nil.
% -spec xa_air_opt_lv_mmt_i32_dm(any(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_mmt_i32_dm(Dm, D, Lp, Iv, Fx) ->
    Ct = xa_air_opt_lv_mmt_corr(al_nth(3, Dm), al_nth(1, Dm), al_nth(2, Dm), Fx),
    Cf = xa_air_opt_lv_mmt_corr(al_nth(4, Dm), al_nth(1, Dm), al_nth(2, Dm), Fx),
    Dir = case ((Ct =:= nil orelse Ct =:= []) orelse (Cf =:= nil orelse Cf =:= []) orelse (Ct =:= Cf)) of
        true -> nil;
        false -> xa_air_opt_lv_mm_dir(al_nth(0, Dm), al_nth(1, Dm), al_nth(2, Dm), Ct, Cf, true)
    end,
    Na = case (Dir =:= nil orelse Dir =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_i32(Ct, al_wrap((D - 1)), true, Lp, Iv, Fx)
    end,
    Nb = case (Na =:= nil orelse Na =:= []) of
        true -> nil;
        false -> xa_air_opt_lv_mmt_i32(Cf, al_wrap((D - 1)), true, Lp, Iv, Fx)
    end,
    case (Nb =:= nil orelse Nb =:= []) of
        true -> nil;
        false -> [mm, al_car(Dir), Na, Nb]
    end.

%% True when `bid` is a 3-inst `f64` rebox block of `anm` jumping to `jnm` with the fresh box, or returning it if `jnm` nil.
% local
xa_air_opt_lv_mv_box_blk_p(Bid, Anm, Jnm, Blocks) ->
    Blk = case is_number(Bid) of
        true -> al_at(Blocks, Bid);
        false -> nil
    end,
    Ins = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Blk)
    end,
    Term = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Blk)
    end,
    P = case ((not (Ins =:= nil orelse Ins =:= [])) andalso (al_len(Ins) =:= 3)) of
        true -> [var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 0))))];
        false -> nil
    end,
    Sa = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> xa_air_inst_args(al_at(Ins, 1))
    end,
    Bx = case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> [var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 2))))]
    end,
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_term_op(Term))
    end,
    Tas = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case (not (P =:= nil orelse P =:= [])) of
        true ->
            case al_null(xa_air_blk_params(Blk)) of
                true ->
                    case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 0))) =:= "l.alloc") of
                        true ->
                            case (xa_air_inst_args(al_at(Ins, 0)) =:= [['imm-i', 16], ['imm-i', 4312]]) of
                                true ->
                                    case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 1))) =:= "l.store") of
                                        true ->
                                            case (xa_list_len(Sa) =:= 4) of
                                                true ->
                                                    case al_pairp(al_nth(0, Sa)) of
                                                        true ->
                                                            case (al_str(al_nth(1, al_nth(0, Sa))) =:= "f64") of
                                                                true ->
                                                                    case (al_nth(1, Sa) =:= P) of
                                                                        true ->
                                                                            case (xa_air_opt_loop_imm(al_nth(2, Sa)) =:= 8) of
                                                                                true ->
                                                                                    case (al_nth(3, Sa) =:= [var, Anm]) of
                                                                                        true ->
                                                                                            case (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 2))) =:= "l.tag") of
                                                                                                true ->
                                                                                                    case (xa_air_inst_args(al_at(Ins, 2)) =:= [P, ['imm-i', 5]]) of
                                                                                                        true ->
                                                                                                            case (Jnm =:= nil orelse Jnm =:= []) of
                                                                                                                true -> ((Top =:= "ret") andalso (Tas =:= [Bx]));
                                                                                                                false ->
                                                                                                                    case (Top =:= "jump") of
                                                                                                                        true ->
                                                                                                                            case (xa_list_len(Tas) =:= 1) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_air_opt_loop_ref_p(al_car(Tas))) of
                                                                                                                                        true ->
                                                                                                                                            ((al_nth(1, al_car(Tas)) =:= Jnm) andalso (al_nth(2, al_car(Tas)) =:= [Bx]));
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end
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
    end.

%% Walk a `raw-mv` exit chain from block `bid` collecting `(c-name . u-name)` pairs into `acc` (depth <= 6); else nil.
% local
% -spec xa_air_opt_lv_mv_exit_walk(any(), any(), any(), any(), integer(), any()) -> any().
xa_air_opt_lv_mv_exit_walk(Bid, Blocks, Blkidx, Hps, D, Acc) ->
    Blk = case (is_number(Bid) andalso (D =< 6)) of
        true -> al_at(Blocks, Bid);
        false -> nil
    end,
    Ins = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_insts(Blk)
    end,
    Term = case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> xa_air_blk_term(Blk)
    end,
    Top = case (Term =:= nil orelse Term =:= []) of
        true -> "";
        false -> xa_air_opt_licm_opstr(xa_air_term_op(Term))
    end,
    Ta = case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false -> xa_air_term_args(Term)
    end,
    case (Blk =:= nil orelse Blk =:= []) of
        true -> nil;
        false -> case ((al_len(Ins) =:= 0) andalso (Top =:= "ret")) of
            true -> Acc;
            false -> case ((al_len(Ins) =:= 2) andalso
                (Top =:= "br") andalso
                (xa_list_len(Ta) =:= 3) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 0))) =:= "l.val.bits") andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(al_at(Ins, 1))) =:= "l.eq") andalso
                al_truthy(xa_air_opt_licm_var_p(al_car(xa_air_inst_args(al_at(Ins, 0))))) andalso
                (xa_air_inst_args(al_at(Ins, 1)) =:= [[var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 0))))], ['imm-i', 7]]) andalso
                (al_nth(0, Ta) =:= [var, al_nth(0, al_car(xa_air_inst_dsts(al_at(Ins, 1))))]) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(1, Ta))) andalso
                al_truthy(xa_air_opt_loop_ref_p(al_nth(2, Ta))) andalso
                al_null(al_nth(2, al_nth(1, Ta)))) of
                true -> Cnm = al_nth(1, al_car(xa_air_inst_args(al_at(Ins, 0)))),
                Bbid = maps:get(al_nth(1, al_nth(1, Ta)), Blkidx, nil),
                Jnm = al_nth(1, al_nth(2, Ta)),
                Jbid = maps:get(Jnm, Blkidx, nil),
                Jargs = al_nth(2, al_nth(2, Ta)),
                Bblk = case is_number(Bbid) of
                    true -> al_at(Blocks, Bbid);
                    false -> nil
                end,
                Bins = case (Bblk =:= nil orelse Bblk =:= []) of
                    true -> nil;
                    false -> xa_air_blk_insts(Bblk)
                end,
                Uop = case ((not (Bins =:= nil orelse Bins =:= [])) andalso (al_len(Bins) =:= 3)) of
                    true -> al_nth(3, xa_air_inst_args(al_at(Bins, 1)));
                    false -> nil
                end,
                Unm = case al_truthy(xa_air_opt_licm_var_p(Uop)) of
                    true -> al_nth(1, Uop);
                    false -> nil
                end,
                case ((Unm =:= nil orelse Unm =:= []) orelse (not is_number(Jbid))) of
                    true -> nil;
                    false -> case ((Jargs =:= [[var, Cnm]]) andalso
                        (xa_list_len(xa_air_blk_params(al_at(Blocks, Jbid))) =:= 1) andalso
                        al_truthy(xa_air_opt_lv_mv_box_blk_p(Bbid, Unm, Jnm, Blocks))) of
                        true -> xa_air_opt_lv_mv_exit_walk(
                            Jbid,
                            Blocks,
                            Blkidx,
                            Hps,
                            al_wrap((D + 1)),
                            al_cons(al_cons(Cnm, Unm), Acc)
                        );
                        false -> case ((Jargs =:= nil orelse Jargs =:= []) andalso
                            al_truthy(xa_air_opt_lv_ret_blk_p(Jbid, [var, Cnm], Blocks)) andalso
                            al_truthy(xa_air_opt_lv_mv_box_blk_p(Bbid, Unm, nil, Blocks))) of
                            true -> al_cons(al_cons(Cnm, Unm), Acc);
                            false -> nil
                        end
                    end
                end;
                false -> nil
            end
        end
    end.

%% Count operand occurrences of `cv` across blocks OUTSIDE `body` set.
% local
% -spec xa_air_opt_lv_out_uses(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_opt_lv_out_uses(Blocks, B, Nb, Body, Cv, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            xa_air_opt_lv_out_uses(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Body,
                Cv,
                case maps:is_key(B, Body) of
                    true -> Acc;
                    false ->
                        xa_air_opt_lv_term_uses(
                            case (Term =:= nil orelse Term =:= []) of
                                true -> nil;
                                false -> xa_air_term_args(Term)
                            end,
                            Cv,
                            xa_air_opt_lv_inst_uses(Insts, 0, al_len(Insts), Cv, Acc)
                        )
                end
            )
    end.

%% Validate `(cnm . unm)` pairs from exit walk against header params and preheader entry: map `cidx -> uidx`.
% local
xa_air_opt_lv_mv_cache_val(Prs, Hps, Lp, Iv, Fx, M) ->
    case (Prs =:= nil orelse Prs =:= []) of
        true -> M;
        false ->
            Cnm = al_car(al_car(Prs)),
            Unm = al_cdr(al_car(Prs)),
            Cidx = xa_air_opt_loop_param_idx(Hps, Cnm, 0),
            Uidx = xa_air_opt_loop_param_idx(Hps, Unm, 0),
            Blocks = al_at(Fx, 0),
            Nb = al_len(Blocks),
            Pc = case (Cidx >= 0) of
                true -> al_nth(Cidx, al_at(Lp, 7));
                false -> nil
            end,
            Pu = case (Uidx >= 0) of
                true -> al_nth(Uidx, al_at(Lp, 7));
                false -> nil
            end,
            La = case (Pu =:= nil orelse Pu =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_def_args(Pu, Fx)
            end,
            PreOk = case ((xa_air_opt_loop_def_op(Pc, Fx) =:= "h.const") andalso
                (xa_air_opt_loop_def_args(Pc, Fx) =:= [['imm-nil']])) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_air_opt_licm_var_p(Pc)) of
                        true ->
                            ((xa_air_opt_loop_def_op(Pu, Fx) =:= "l.load") andalso
                                (xa_list_len(La) =:= 3) andalso
                                al_pairp(al_nth(0, La)) andalso
                                (al_str(al_nth(1, al_nth(0, La))) =:= "f64") andalso
                                (al_nth(1, La) =:= Pc) andalso
                                (xa_air_opt_loop_imm(al_nth(2, La)) =:= 3));
                        false -> nil
                    end
            end,
            IvIdx = case (Iv =:= nil orelse Iv =:= []) of
                true -> -1;
                false -> al_at(Iv, 0)
            end,
            OutU = case ((Cidx >= 0) andalso
                (Uidx >= 0) andalso
                (not (Cidx =:= IvIdx)) andalso
                (not (Uidx =:= IvIdx)) andalso
                (al_nth(1, al_nth(Cidx, Hps)) =:= "val") andalso
                (al_nth(1, al_nth(Uidx, Hps)) =:= "f64") andalso
                al_truthy(PreOk)) of
                true -> xa_air_opt_lv_out_uses(Blocks, 0, Nb, al_at(Lp, 1), [var, Cnm], 0);
                false -> -1
            end,
            xa_air_opt_lv_mv_cache_val(
                al_cdr(Prs),
                Hps,
                Lp,
                Iv,
                Fx,
                case (OutU =:= 2) of
                    true -> al_put(M, Cidx, Uidx);
                    false -> M
                end
            )
    end.

%% Extract the exit `blk-ref` of header `H` (from `iv` if given, else the `br` arm outside `lp`'s body set).
% local
xa_air_opt_lv_mv_eref(Lp, Iv, Fx) ->
    case (not (Iv =:= nil orelse Iv =:= [])) of
        true -> al_at(Iv, 7);
        false ->
            Tm = xa_air_blk_term(al_at(al_at(Fx, 0), al_at(Lp, 0))),
            Ta = case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "br")) of
                true -> xa_air_term_args(Tm);
                false -> nil
            end,
            R1 = case (xa_list_len(Ta) =:= 3) of
                true -> al_nth(1, Ta);
                false -> nil
            end,
            R2 = case (xa_list_len(Ta) =:= 3) of
                true -> al_nth(2, Ta);
                false -> nil
            end,
            B1 = case al_truthy(xa_air_opt_loop_ref_p(R1)) of
                true -> maps:get(al_nth(1, R1), al_at(Fx, 1), nil);
                false -> nil
            end,
            B2 = case al_truthy(xa_air_opt_loop_ref_p(R2)) of
                true -> maps:get(al_nth(1, R2), al_at(Fx, 1), nil);
                false -> nil
            end,
            case (is_number(B1) andalso (not maps:is_key(B1, al_at(Lp, 1)))) of
                true -> R1;
                false -> case (is_number(B2) andalso (not maps:is_key(B2, al_at(Lp, 1)))) of
                    true -> R2;
                    false -> nil
                end
            end
    end.

%% Proven lazy-rebox `f64` cache map `cidx -> uidx` of loop `lp` (supports 1..6 `(values f64 ...)` exit chains).
xa_air_opt_lv_mv_cache_map(Lp, Iv, Fx) ->
    Eref = xa_air_opt_lv_mv_eref(Lp, Iv, Fx),
    Eb = case ((not (Eref =:= nil orelse Eref =:= [])) andalso al_null(al_nth(2, Eref))) of
        true -> maps:get(al_nth(1, Eref), al_at(Fx, 1), nil);
        false -> nil
    end,
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Eblk = case is_number(Eb) of
        true -> al_at(al_at(Fx, 0), Eb);
        false -> nil
    end,
    Prs = case ((not (Eblk =:= nil orelse Eblk =:= [])) andalso al_null(xa_air_blk_params(Eblk))) of
        true -> xa_air_opt_lv_mv_exit_walk(Eb, al_at(Fx, 0), al_at(Fx, 1), Hps, 0, nil);
        false -> nil
    end,
    xa_air_opt_lv_mv_cache_val(Prs, Hps, Lp, Iv, Fx, #{}).

%% True when every attr in `ats` is an `alloc-batch-*` hint safe to strip when a batch member is deleted.
% local
xa_air_opt_lv_alloc_attrs_ok_p(Ats) ->
    case (Ats =:= nil orelse Ats =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Ats)) andalso
            al_truthy(begin
                K = al_str(al_car(al_car(Ats))),
                ((K =:= "alloc-batch-total") orelse (K =:= "alloc-batch-member"))
            end)) of
            true -> xa_air_opt_lv_alloc_attrs_ok_p(al_cdr(Ats));
            false -> nil
        end
    end.

%% Strip `alloc-batch-*` attrs from `ats` so surviving `l.alloc`s in the block keep standalone heap-limit checks.
% local
xa_air_opt_lv_strip_batch(Ats, Acc) ->
    case (Ats =:= nil orelse Ats =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Ats)) andalso
            al_truthy(begin
                K = al_str(al_car(al_car(Ats))),
                ((K =:= "alloc-batch-total") orelse (K =:= "alloc-batch-member"))
            end)) of
            true -> xa_air_opt_lv_strip_batch(al_cdr(Ats), Acc);
            false -> xa_air_opt_lv_strip_batch(al_cdr(Ats), al_cons(al_car(Ats), Acc))
        end
    end.

%% Match a fresh 16-byte `f64` box `(alloc 16 4312; store f64 +8 fv; tag 5)` defining `rnm`: `(list pnm fv bid)` or nil.
% local
xa_air_opt_lv_box_triple(Rnm, Lp, Fx) ->
    Blocks = al_at(Fx, 0),
    Nb = al_len(Blocks),
    Tins = xa_air_opt_loop_def(Rnm, Fx),
    Ta = case ((not (Tins =:= nil orelse Tins =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Tins)) =:= "l.tag")) of
        true -> xa_air_inst_args(Tins);
        false -> nil
    end,
    Pnm = case ((xa_list_len(Ta) =:= 2) andalso
        al_truthy(xa_air_opt_licm_var_p(al_nth(0, Ta))) andalso
        (xa_air_opt_loop_imm(al_nth(1, Ta)) =:= 5)) of
        true -> al_nth(1, al_nth(0, Ta));
        false -> nil
    end,
    Ains = case (Pnm =:= nil orelse Pnm =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_def(Pnm, Fx)
    end,
    Asite = case (Pnm =:= nil orelse Pnm =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_site(Pnm, al_at(Fx, 2), Blocks)
    end,
    Tsite = case (Pnm =:= nil orelse Pnm =:= []) of
        true -> nil;
        false -> xa_air_opt_licm_site(Rnm, al_at(Fx, 2), Blocks)
    end,
    case (not ((not (Ains =:= nil orelse Ains =:= [])) andalso
        (is_list(Asite) andalso Asite =/= []) andalso
        (is_list(Tsite) andalso Tsite =/= []) andalso
        (al_nth(0, Asite) =:= al_nth(0, Tsite)) andalso
        maps:is_key(al_nth(0, Asite), al_at(Lp, 1)) andalso
        al_truthy(xa_air_opt_lv_alloc_attrs_ok_p(xa_air_inst_attrs(Ains))) andalso
        (xa_air_opt_licm_opstr(xa_air_inst_op(Ains)) =:= "l.alloc") andalso
        (xa_air_inst_args(Ains) =:= [['imm-i', 16], ['imm-i', 4312]]) andalso
        (xa_air_opt_lv_var_uses(Blocks, 0, Nb, [var, Pnm], 0) =:= 2))) of
        true -> nil;
        false ->
            Fv = xa_air_opt_lv_box_find_st(xa_air_blk_insts(al_at(Blocks, al_nth(0, Asite))), 0, Pnm),
            case (Fv =:= nil orelse Fv =:= []) of
                true -> nil;
                false -> [Pnm, Fv, al_nth(0, Asite)]
            end
    end.

%% Find `(l.store (type f64) (var pnm) (i 8) fv)` in `insts[i..)` returning `fv` (var of type `f64`), else nil.
% local
% -spec xa_air_opt_lv_box_find_st(any(), integer(), any()) -> any().
xa_air_opt_lv_box_find_st(Insts, I, Pnm) ->
    case (I >= al_len(Insts)) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Sa = xa_air_inst_args(Ins),
            case ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.store") andalso
                (xa_list_len(Sa) =:= 4) andalso
                al_pairp(al_nth(0, Sa)) andalso
                (al_str(al_nth(1, al_nth(0, Sa))) =:= "f64") andalso
                (al_nth(1, Sa) =:= [var, Pnm]) andalso
                (xa_air_opt_loop_imm(al_nth(2, Sa)) =:= 8) andalso
                al_truthy(xa_air_opt_licm_var_p(al_nth(3, Sa)))) of
                true -> al_nth(3, Sa);
                false -> xa_air_opt_lv_box_find_st(Insts, al_wrap((I + 1)), Pnm)
            end
    end.

%% True when no instruction or block param in `blocks[b..nb)` holds a fact naming any var in `drop-m`.
% local
% -spec xa_air_opt_lv_facts_clean_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_facts_clean_p(Blocks, B, Nb, DropM) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = al_at(Blocks, B),
            Iv = xa_air_blk_insts(Blk),
            case al_truthy(xa_air_opt_lv_pfacts_clean_p(xa_air_blk_params(Blk), DropM)) of
                true ->
                    case al_truthy(xa_air_opt_lv_ifacts_clean_p(Iv, 0, al_len(Iv), DropM)) of
                        true ->
                            xa_air_opt_lv_facts_clean_p(Blocks, al_wrap((B + 1)), Nb, DropM);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when no param fact in `ps` references a var in `drop-m`.
% local
xa_air_opt_lv_pfacts_clean_p(Ps, DropM) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            case al_truthy(xa_air_opt_lv_flist_clean_p(xa_air_v_param_facts(al_car(Ps)), DropM)) of
                true ->
                    xa_air_opt_lv_pfacts_clean_p(al_cdr(Ps), DropM);
                false -> nil
            end
    end.

%% True when no instruction fact in `iv[i..n)` references a var in `drop-m`.
% local
% -spec xa_air_opt_lv_ifacts_clean_p(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_ifacts_clean_p(Iv, I, N, DropM) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(xa_air_opt_lv_flist_clean_p(xa_air_inst_facts(al_at(Iv, I)), DropM)) of
                true ->
                    xa_air_opt_lv_ifacts_clean_p(Iv, al_wrap((I + 1)), N, DropM);
                false -> nil
            end
    end.

%% True when no compound fact in `fs` (e.g. `(len-of v)`) names a var in `drop-m`.
% local
xa_air_opt_lv_flist_clean_p(Fs, DropM) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Fs)) andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            is_list(al_nth(1, al_car(Fs))) andalso
            maps:is_key(al_nth(1, al_car(Fs)), DropM)) of
            true -> nil;
            false -> xa_air_opt_lv_flist_clean_p(al_cdr(Fs), DropM)
        end
    end.

%% Collect all `(l.load (type f64) (var bp) (i 3))` dst names in `blocks[b..nb)` into `lm`; nil if any has facts/attrs.
% local
% -spec xa_air_opt_lv_f64_lds(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_f64_lds(Blocks, B, Nb, Bp, Lm) ->
    case (B >= Nb) of
        true -> Lm;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_opt_lv_f64_lds_i(Iv, 0, al_len(Iv), Bp, Lm),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_f64_lds(Blocks, al_wrap((B + 1)), Nb, Bp, R)
            end
    end.

%% Scan `iv[i..n)` for `(l.load (type f64) (var bp) (i 3))` instructions, adding dst names to `lm`.
% local
% -spec xa_air_opt_lv_f64_lds_i(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_f64_lds_i(Iv, I, N, Bp, Lm) ->
    case (I >= N) of
        true -> Lm;
        false ->
            Ins = al_at(Iv, I),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            case ((xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.load") andalso
                (xa_list_len(As) =:= 3) andalso
                al_pairp(al_nth(0, As)) andalso
                (al_str(al_nth(1, al_nth(0, As))) =:= "f64") andalso
                (al_nth(1, As) =:= [var, Bp]) andalso
                (xa_air_opt_loop_imm(al_nth(2, As)) =:= 3) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds))) of
                true ->
                    case ((not al_null(xa_air_inst_facts(Ins))) orelse (not al_null(xa_air_inst_attrs(Ins)))) of
                        true -> nil;
                        false -> xa_air_opt_lv_f64_lds_i(Iv, al_wrap((I + 1)), N, Bp, al_put(Lm, al_nth(0, al_car(Ds)), true))
                    end;
                false -> xa_air_opt_lv_f64_lds_i(Iv, al_wrap((I + 1)), N, Bp, Lm)
            end
    end.

%% Drop instructions whose dst is in `dd` or which are `(l.store ... (var pnm) ...)` from `iv[i..n)`.
% local
% -spec xa_air_opt_lv_unbox_drop_i(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_unbox_drop_i(Iv, I, N, Dd, Pnm, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Iop = xa_air_opt_licm_opstr(xa_air_inst_op(Ins)),
            DropP = (((is_list(Ds) andalso Ds =/= []) andalso maps:is_key(al_nth(0, al_car(Ds)), Dd)) orelse
                ((not (Pnm =:= nil orelse Pnm =:= [])) andalso
                    (Iop =:= "l.store") andalso
                    (xa_list_len(As) =:= 4) andalso
                    (al_nth(1, As) =:= [var, Pnm]))),
            Ins2 = case ((not al_truthy(DropP)) andalso (Iop =:= "l.alloc") andalso al_pairp(xa_air_inst_attrs(Ins))) of
                true ->
                    xa_air_mk_inst(
                        Ds,
                        xa_air_inst_op(Ins),
                        As,
                        xa_air_inst_facts(Ins),
                        xa_air_inst_src(Ins),
                        xa_air_opt_lv_strip_batch(xa_air_inst_attrs(Ins), nil)
                    );
                false -> Ins
            end,
            xa_air_opt_lv_unbox_drop_i(
                Iv,
                al_wrap((I + 1)),
                N,
                Dd,
                Pnm,
                case al_truthy(DropP) of
                    true -> Acc;
                    false -> al_cons(Ins2, Acc)
                end
            )
    end.

%% Rewrite terminator args `as`, replacing arg `k` of any `blk-ref` targeting `hnm` with `nv`.
% local
% -spec xa_air_opt_lv_unbox_rw_ta(any(), any(), integer(), any(), any()) -> any().
xa_air_opt_lv_unbox_rw_ta(As, Hnm, K, Nv, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(As),
            xa_air_opt_lv_unbox_rw_ta(
                al_cdr(As),
                Hnm,
                K,
                Nv,
                al_cons(case (al_truthy(xa_air_opt_loop_ref_p(A)) andalso (al_nth(1, A) =:= Hnm)) of
                    true -> ['blk-ref', Hnm, xa_air_opt_lv_set_nth(al_nth(2, A), K, Nv, 0, nil)];
                    false -> A
                end, Acc)
            )
    end.

%% Replace operand `oldv` with `newv` in a flat operand list `as`.
% local
xa_air_opt_lv_unbox_rw_ret(As, Oldv, Newv, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_lv_unbox_rw_ret(
                al_cdr(As),
                Oldv,
                Newv,
                al_cons(case (al_car(As) =:= Oldv) of
                    true -> Newv;
                    false -> al_car(As)
                end, Acc)
            )
    end.

%% Find single external `ret` block id returning `(var bp)` once: returns `bid` or `-1` (none) or `-2` (multiple).
% local
% -spec xa_air_opt_lv_unbox_find_ret(any(), integer(), integer(), any(), any(), integer()) -> any().
xa_air_opt_lv_unbox_find_ret(Blocks, B, Nb, Body, Bp, Found) ->
    case (B >= Nb) of
        true -> Found;
        false ->
            Blk = al_at(Blocks, B),
            Tm = xa_air_blk_term(Blk),
            Cnt = case ((not maps:is_key(B, Body)) andalso
                (not (Tm =:= nil orelse Tm =:= [])) andalso
                (xa_air_opt_licm_opstr(xa_air_term_op(Tm)) =:= "ret")) of
                true -> xa_air_opt_lv_flat_uses(xa_air_term_args(Tm), [var, Bp], 0);
                false -> 0
            end,
            case (Cnt =:= 0) of
                true -> xa_air_opt_lv_unbox_find_ret(Blocks, al_wrap((B + 1)), Nb, Body, Bp, Found);
                false -> case ((Cnt =:= 1) andalso (Found < 0)) of
                    true -> xa_air_opt_lv_unbox_find_ret(Blocks, al_wrap((B + 1)), Nb, Body, Bp, B);
                    false -> -2
                end
            end
    end.

%% Rewrite one block for Pattern 1A boxed-`f64` unboxing (`info = #(hb pb lb rb k hnm bp bpu inu rbp rbx pa fv dd pnm)`).
% local
% -spec xa_air_opt_lv_unbox_1a_blk(any(), integer(), any()) -> any().
xa_air_opt_lv_unbox_1a_blk(Blk, B, Info) ->
    Hb = al_at(Info, 0),
    Pb = al_at(Info, 1),
    Lb = al_at(Info, 2),
    Rb = al_at(Info, 3),
    K = al_at(Info, 4),
    Hnm = al_at(Info, 5),
    Bp = al_at(Info, 6),
    Bpu = al_at(Info, 7),
    Inu = al_at(Info, 8),
    Rbp = al_at(Info, 9),
    Rbx = al_at(Info, 10),
    Ps = case (B =:= Hb) of
        true -> xa_air_opt_lv_set_nth(xa_air_blk_params(Blk), K, [Bpu, "f64", nil], 0, nil);
        false -> xa_air_blk_params(Blk)
    end,
    Iv0 = xa_air_opt_lv_unbox_drop_i(
        xa_air_blk_insts(Blk),
        0,
        al_len(xa_air_blk_insts(Blk)),
        al_at(Info, 13),
        al_at(Info, 14),
        nil
    ),
    Iv = case (B =:= Pb) of
        true -> xa_air_opt_licm_vec_append(
            Iv0,
            0,
            al_len(Iv0),
            [
                xa_air_mk_inst(
                    [[Inu, "f64"]],
                    "l.load",
                    [['imm-type', "f64"], al_at(Info, 11), ['imm-i', 3]],
                    nil,
                    nil,
                    nil
                )
            ],
            nil
        );
        false -> case ((Rb >= 0) andalso (B =:= Rb)) of
            true -> xa_air_opt_licm_vec_append(
                Iv0,
                0,
                al_len(Iv0),
                [
                    xa_air_mk_inst([[Rbp, "ptr"]], "l.alloc", [['imm-i', 16], ['imm-i', 4312]], nil, nil, nil),
                    xa_air_mk_inst(
                        nil,
                        "l.store",
                        [['imm-type', "f64"], [var, Rbp], ['imm-i', 8], [var, Bpu]],
                        nil,
                        nil,
                        nil
                    ),
                    xa_air_mk_inst([[Rbx, "val"]], "l.tag", [[var, Rbp], ['imm-i', 5]], nil, nil, nil)
                ],
                nil
            );
            false -> Iv0
        end
    end,
    Tm0 = xa_air_blk_term(Blk),
    Ta = case (Tm0 =:= nil orelse Tm0 =:= []) of
        true -> nil;
        false -> xa_air_term_args(Tm0)
    end,
    Tm = case ((B =:= Pb) andalso (not (Tm0 =:= nil orelse Tm0 =:= []))) of
        true -> xa_air_mk_term(
            xa_air_term_op(Tm0),
            xa_air_opt_lv_unbox_rw_ta(Ta, Hnm, K, [var, Inu], nil),
            xa_air_term_src(Tm0),
            xa_air_term_attrs(Tm0)
        );
        false -> case ((B =:= Lb) andalso
            (is_list(Ta) andalso Ta =/= []) andalso
            al_truthy(xa_air_opt_loop_ref_p(al_car(Ta)))) of
            true -> xa_air_opt_loop_jump(['blk-ref', Hnm, xa_air_opt_lv_set_nth(al_nth(2, al_car(Ta)), K, al_at(Info, 12), 0, nil)]);
            false -> case ((Rb >= 0) andalso (B =:= Rb) andalso (not (Tm0 =:= nil orelse Tm0 =:= []))) of
                true -> xa_air_mk_term(
                    "ret",
                    xa_air_opt_lv_unbox_rw_ret(Ta, [var, Bp], [var, Rbx], nil),
                    xa_air_term_src(Tm0),
                    xa_air_term_attrs(Tm0)
                );
                false -> Tm0
            end
        end
    end,
    xa_air_mk_blk(B, xa_air_blk_name(Blk), Ps, Iv, Tm, xa_air_blk_attrs(Blk)).

%% Try Pattern 1A unboxing on header param `k` of canonical loop `lp` (`jump` or `br` preheader; optional exit `ret` rebox).
% local
% -spec xa_air_opt_lv_unbox_1a_param(any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_unbox_1a_param(Fn, Fx, Lp, Hps, K) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> nil;
        false ->
            P = al_car(Hps),
            Bp = al_nth(0, P),
            Pre = al_at(Lp, 4),
            Blocks = al_at(Fx, 0),
            Nb = al_len(Blocks),
            Pblk = case is_number(Pre) of
                true -> al_at(Blocks, Pre);
                false -> nil
            end,
            Ptm = case (Pblk =:= nil orelse Pblk =:= []) of
                true -> nil;
                false -> xa_air_blk_term(Pblk)
            end,
            Ptop = case (Ptm =:= nil orelse Ptm =:= []) of
                true -> "";
                false -> xa_air_opt_licm_opstr(xa_air_term_op(Ptm))
            end,
            PreArg = al_nth(K, al_at(Lp, 7)),
            LatArg = al_nth(K, al_at(Lp, 6)),
            Rnm = case al_truthy(xa_air_opt_licm_var_p(LatArg)) of
                true -> al_nth(1, LatArg);
                false -> nil
            end,
            Ok0 = case (al_nth(1, P) =:= "val") of
                true ->
                    case ((Ptop =:= "jump") orelse (Ptop =:= "br")) of
                        true ->
                            case al_truthy(xa_air_opt_licm_var_p(PreArg)) of
                                true ->
                                    case (not (Rnm =:= nil orelse Rnm =:= [])) of
                                        true ->
                                            case al_truthy(xa_air_opt_loop_kind_p(xa_air_opt_licm_facts_of(al_nth(1, PreArg), al_at(Fx, 2)), "f64")) of
                                                true ->
                                                    (xa_air_opt_lv_var_uses(Blocks, 0, Nb, [var, Rnm], 0) =:= 1);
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
            Bt = case al_truthy(Ok0) of
                true -> xa_air_opt_lv_box_triple(Rnm, Lp, Fx);
                false -> nil
            end,
            Lds = case (Bt =:= nil orelse Bt =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_f64_lds(Blocks, 0, Nb, Bp, #{})
            end,
            Rb = case (Lds =:= nil orelse Lds =:= []) of
                true -> -2;
                false -> xa_air_opt_lv_unbox_find_ret(Blocks, 0, Nb, al_at(Lp, 1), Bp, -1)
            end,
            RbOk = case (Rb < 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xa_air_opt_licm_tag_p(xa_air_blk_attrs(al_at(Blocks, al_at(Lp, 0))), "lv-bce-fh")) of
                        true ->
                            xa_air_opt_lv_closed_or_trap_p(al_at(Lp, 2), al_at(Lp, 0), al_at(Lp, 1), Blocks, al_at(Fx, 1));
                        false -> nil
                    end
            end,
            Ok = case (not (Lds =:= nil orelse Lds =:= [])) of
                true ->
                    case (al_len(Lds) > 0) of
                        true ->
                            case (not (Rb =:= -2)) of
                                true ->
                                    case al_truthy(RbOk) of
                                        true ->
                                            case (al_wrap((al_len(Lds) + case (Rb >= 0) of
                                                true -> 1;
                                                false -> 0
                                            end)) =:= xa_air_opt_lv_var_uses(Blocks, 0, Nb, [var, Bp], 0)) of
                                                true ->
                                                    case (xa_air_opt_licm_type_of(al_nth(1, al_nth(1, Bt)), al_at(Fx, 2)) =:= "f64") of
                                                        true ->
                                                            xa_air_opt_lv_facts_clean_p(
                                                                Blocks,
                                                                0,
                                                                Nb,
                                                                al_put(al_put(al_put(#{}, Bp, true), Rnm, true), al_nth(0, Bt), true)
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
            end,
            case (not al_truthy(Ok)) of
                true -> xa_air_opt_lv_unbox_1a_param(Fn, Fx, Lp, al_cdr(Hps), al_wrap((K + 1)));
                false ->
                    Vt = al_at(Fx, 2),
                    Bpu = xa_air_opt_licm_fresh("lv_uf", "_", K, Vt, #{}),
                    T1 = al_put(#{}, Bpu, true),
                    Inu = xa_air_opt_licm_fresh("lv_ui", "_", K, Vt, T1),
                    T2 = al_put(T1, Inu, true),
                    Rbp = xa_air_opt_licm_fresh("lv_up", "_", K, Vt, T2),
                    Rbx = xa_air_opt_licm_fresh("lv_ub", "_", K, Vt, al_put(T2, Rbp, true)),
                    Dd = al_put(al_put(Lds, al_nth(0, Bt), true), Rnm, true),
                    Sm = xa_air_opt_lv_unbox_sm(maps:keys(Lds), [var, Bpu], #{}),
                    Info = al_vec([
                        al_at(Lp, 0),
                        Pre,
                        al_at(Lp, 3),
                        Rb,
                        K,
                        al_at(Lp, 5),
                        Bp,
                        Bpu,
                        Inu,
                        Rbp,
                        Rbx,
                        PreArg,
                        al_nth(1, Bt),
                        Dd,
                        al_nth(0, Bt)
                    ]),
                    Blks1 = xa_air_opt_lv_unbox_1a_blks(Blocks, 0, Nb, Info, nil),
                    Blks2 = xa_air_opt_apply_subst_blks(Blks1, 0, Nb, Sm, nil),
                    Nfn = xa_air_opt_rebuild_fn(Fn, Blks2),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                        true -> Nfn;
                        false -> nil
                    end
            end
    end.

%% Build substitution map mapping every key in `ks` to `v`.
% local
xa_air_opt_lv_unbox_sm(Ks, V, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_air_opt_lv_unbox_sm(al_cdr(Ks), V, al_put(M, al_car(Ks), V))
    end.

%% Map `xa-air-opt-lv-unbox-1a-blk` over `blocks[b..nb)`.
% local
% -spec xa_air_opt_lv_unbox_1a_blks(any(), integer(), integer(), any(), any()) -> any().
xa_air_opt_lv_unbox_1a_blks(Blocks, B, Nb, Info, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_opt_lv_unbox_1a_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Info,
                al_cons(xa_air_opt_lv_unbox_1a_blk(al_at(Blocks, B), B, Info), Acc)
            )
    end.

%% Count `(l.select c rnm cnm)` uses of `rnm = box(fv)` matching `unm`'s update in `lset`.
% local
% -spec xa_air_opt_lv_1b_sel_cnt(any(), integer(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_1b_sel_cnt(Blocks, B, Nb, Rnm, Fv, Lset, Fx, Cnt) ->
    case (B >= Nb) of
        true -> Cnt;
        false ->
            Iv = xa_air_blk_insts(al_at(Blocks, B)),
            C1 = xa_air_opt_lv_1b_sel_i(Iv, 0, al_len(Iv), Rnm, Fv, Lset, Fx, Cnt),
            xa_air_opt_lv_1b_sel_cnt(Blocks, al_wrap((B + 1)), Nb, Rnm, Fv, Lset, Fx, C1)
    end.

%% Scan `iv[i..n)` for `l.select` instructions whose dst is in `lset` and whose condition/value match `unm`'s latch arg.
% local
% -spec xa_air_opt_lv_1b_sel_i(any(), integer(), integer(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_lv_1b_sel_i(Iv, I, N, Rnm, Fv, Lset, Fx, Cnt) ->
    case (I >= N) of
        true -> Cnt;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            As = xa_air_inst_args(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            Ent = case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                maps:is_key(Dn, Lset) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.select") andalso
                (xa_list_len(As) =:= 3)) of
                true -> maps:get(Dn, Lset, nil);
                false -> nil
            end,
            Rt = ((is_list(Ent) andalso Ent =/= []) andalso
                (al_nth(1, As) =:= [var, Rnm]) andalso
                (al_nth(2, As) =:= [var, al_nth(0, Ent)])),
            Rf = ((is_list(Ent) andalso Ent =/= []) andalso
                (al_nth(2, As) =:= [var, Rnm]) andalso
                (al_nth(1, As) =:= [var, al_nth(0, Ent)])),
            Hit = case (al_truthy(Rt) orelse al_truthy(Rf)) of
                true ->
                    xa_air_opt_lv_cache_sel_match_p(al_nth(0, As), Rt, Fv, al_nth(1, Ent), al_nth(2, Ent), Fx);
                false -> nil
            end,
            xa_air_opt_lv_1b_sel_i(
                Iv,
                al_wrap((I + 1)),
                N,
                Rnm,
                Fv,
                Lset,
                Fx,
                case al_truthy(Hit) of
                    true -> al_wrap((Cnt + 1));
                    false -> Cnt
                end
            )
    end.

%% Build map `lnm -> (cnm unm ula)` of single-use cache latch vars whose cache param `cnm` has only 3 total uses.
% local
xa_air_opt_lv_1b_sets(Cks, Cm, Hps, Lp, Blocks, Nb, Lset) ->
    case (Cks =:= nil orelse Cks =:= []) of
        true -> Lset;
        false ->
            Ci = al_car(Cks),
            Cnm = al_nth(0, al_nth(Ci, Hps)),
            Ui = maps:get(Ci, Cm, nil),
            La = al_nth(Ci, al_at(Lp, 6)),
            Lnm = case al_truthy(xa_air_opt_licm_var_p(La)) of
                true -> al_nth(1, La);
                false -> nil
            end,
            L1 = case ((not (Lnm =:= nil orelse Lnm =:= [])) andalso
                (xa_air_opt_lv_var_uses(Blocks, 0, Nb, La, 0) =:= 1) andalso
                (xa_air_opt_lv_var_uses(Blocks, 0, Nb, [var, Cnm], 0) =:= 3)) of
                true -> al_put(Lset, Lnm, [Cnm, al_nth(0, al_nth(Ui, Hps)), al_nth(Ui, al_at(Lp, 6))]);
                false -> Lset
            end,
            xa_air_opt_lv_1b_sets(al_cdr(Cks), Cm, Hps, Lp, Blocks, Nb, L1)
    end.

%% Try Pattern 1B lazy-cache `l.alloc` elimination on body blocks `bids` of loop `lp`: returns rewritten `fn` or nil.
% local
xa_air_opt_lv_unbox_1b_bids(Bids, Fn, Fx, Lp, Lset) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> nil;
        false ->
            Bid = al_car(Bids),
            Blk = al_at(al_at(Fx, 0), Bid),
            Hit = xa_air_opt_lv_unbox_1b_scan(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Lp, Fx, Lset),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_air_opt_lv_unbox_1b_bids(al_cdr(Bids), Fn, Fx, Lp, Lset);
                false ->
                    Pnm = al_nth(0, Hit),
                    Rnm = al_nth(1, Hit),
                    Blocks = al_at(Fx, 0),
                    Nb = al_len(Blocks),
                    Nln = xa_air_opt_licm_fresh("lv_cn", "_", 0, al_at(Fx, 2), #{}),
                    Dd = al_put(al_put(#{}, Pnm, true), Rnm, true),
                    Blks1 = xa_air_opt_lv_unbox_1b_blks(Blocks, 0, Nb, Bid, Nln, Dd, Pnm, nil),
                    Blks2 = xa_air_opt_apply_subst_blks(Blks1, 0, Nb, al_put(#{}, Rnm, [var, Nln]), nil),
                    Nfn = xa_air_opt_rebuild_fn(Fn, Blks2),
                    case al_truthy(xa_air_opt_loop_fn_ok_p(Nfn)) of
                        true -> Nfn;
                        false -> nil
                    end
            end
    end.

%% Find a fresh `f64` box `rnm` in `iv[i..n)` used only in a matching cache-update `l.select`: `(list pnm rnm)` or nil.
% local
% -spec xa_air_opt_lv_unbox_1b_scan(any(), integer(), integer(), any(), any(), any()) -> any().
xa_air_opt_lv_unbox_1b_scan(Iv, I, N, Lp, Fx, Lset) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Iv, I),
            Ds = xa_air_inst_dsts(Ins),
            Rnm = case ((is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds)) andalso
                (xa_air_opt_licm_opstr(xa_air_inst_op(Ins)) =:= "l.tag")) of
                true -> al_nth(0, al_car(Ds));
                false -> nil
            end,
            Bt = case (Rnm =:= nil orelse Rnm =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_box_triple(Rnm, Lp, Fx)
            end,
            Blocks = al_at(Fx, 0),
            Nb = al_len(Blocks),
            Tu = case (Bt =:= nil orelse Bt =:= []) of
                true -> 0;
                false -> xa_air_opt_lv_var_uses(Blocks, 0, Nb, [var, Rnm], 0)
            end,
            Su = case (Tu =:= 1) of
                true -> xa_air_opt_lv_1b_sel_cnt(Blocks, 0, Nb, Rnm, al_nth(1, Bt), Lset, Fx, 0);
                false -> -1
            end,
            case ((Tu =:= 1) andalso
                (Tu =:= Su) andalso
                al_truthy(xa_air_opt_lv_facts_clean_p(Blocks, 0, Nb, al_put(al_put(#{}, al_nth(0, Bt), true), Rnm, true)))) of
                true -> [al_nth(0, Bt), Rnm];
                false -> xa_air_opt_lv_unbox_1b_scan(Iv, al_wrap((I + 1)), N, Lp, Fx, Lset)
            end
    end.

%% Drop dead box triple and prepend `(= (nln val) (h.const nil))` into block `tbid` across `blocks[b..nb)`.
% local
% -spec xa_air_opt_lv_unbox_1b_blks(any(), integer(), integer(), integer(), any(), any(), any(), any()) -> any().
xa_air_opt_lv_unbox_1b_blks(Blocks, B, Nb, Tbid, Nln, Dd, Pnm, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Blk = al_at(Blocks, B),
            Iv0 = xa_air_opt_lv_unbox_drop_i(xa_air_blk_insts(Blk), 0, al_len(xa_air_blk_insts(Blk)), Dd, Pnm, nil),
            Iv = case (B =:= Tbid) of
                true -> xa_air_list_to_vec(al_cons(xa_air_mk_inst([[Nln, "val"]], "h.const", [['imm-nil']], nil, nil, nil), xa_air_opt_lv_vec_to_list(Iv0, 0, al_len(Iv0), nil)));
                false -> Iv0
            end,
            xa_air_opt_lv_unbox_1b_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Tbid,
                Nln,
                Dd,
                Pnm,
                al_cons(xa_air_mk_blk(
                    B,
                    xa_air_blk_name(Blk),
                    xa_air_blk_params(Blk),
                    Iv,
                    xa_air_blk_term(Blk),
                    xa_air_blk_attrs(Blk)
                ), Acc)
            )
    end.

%% Convert instruction vector `iv[i..n)` to a list.
% local
% -spec xa_air_opt_lv_vec_to_list(any(), integer(), integer(), any()) -> any().
xa_air_opt_lv_vec_to_list(Iv, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_air_opt_lv_vec_to_list(Iv, al_wrap((I + 1)), N, al_cons(al_at(Iv, I), Acc))
    end.

%% Try Pattern 1A or 1B unboxing across loop headers `hdrs`: returns rewritten `fn` or nil.
% local
xa_air_opt_lv_unbox_hdrs(Hdrs, Fn, Fx) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> nil;
        false ->
            Lp = xa_air_opt_loop_rec(al_car(Hdrs), Fx),
            Iv = case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_iv(Lp, Fx)
            end,
            Hps = case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false -> xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0)))
            end,
            R1 = case (Lp =:= nil orelse Lp =:= []) of
                true -> nil;
                false -> xa_air_opt_lv_unbox_1a_param(Fn, Fx, Lp, Hps, 0)
            end,
            case (not (R1 =:= nil orelse R1 =:= [])) of
                true -> R1;
                false ->
                    Cm = case (Lp =:= nil orelse Lp =:= []) of
                        true -> #{};
                        false -> xa_air_opt_lv_mv_cache_map(Lp, Iv, Fx)
                    end,
                    Lset = case (al_len(Cm) =:= 0) of
                        true -> nil;
                        false -> xa_air_opt_lv_1b_sets(maps:keys(Cm), Cm, Hps, Lp, al_at(Fx, 0), al_len(al_at(Fx, 0)), #{})
                    end,
                    R2 = case ((Lset =:= nil orelse Lset =:= []) orelse (al_len(Lset) =:= 0)) of
                        true -> nil;
                        false -> xa_air_opt_lv_unbox_1b_bids(al_at(Lp, 2), Fn, Fx, Lp, Lset)
                    end,
                    case (not (R2 =:= nil orelse R2 =:= [])) of
                        true -> R2;
                        false -> xa_air_opt_lv_unbox_hdrs(al_cdr(Hdrs), Fn, Fx)
                    end
            end
    end.

%% Unbox loop-carried boxed-`f64` accumulators (Pattern 1A) and `raw-mv` lazy-cache boxes (Pattern 1B), up to `rem` rounds.
% -spec xa_air_opt_lv_unbox_f64_fn(any(), integer()) -> any().
xa_air_opt_lv_unbox_f64_fn(Fn, Rem) ->
    Fx = case ((Rem =< 0) orelse (al_len(xa_air_fn_blocks(Fn)) > 400)) of
        true -> nil;
        false -> xa_air_opt_loop_fcx(Fn)
    end,
    case (Fx =:= nil orelse Fx =:= []) of
        true -> Fn;
        false ->
            Nfn = xa_air_opt_lv_unbox_hdrs(xa_air_opt_licm_headers(al_at(Fx, 4), al_at(Fx, 6), nil), Fn, Fx),
            case (Nfn =:= nil orelse Nfn =:= []) of
                true -> Fn;
                false -> xa_air_opt_lv_unbox_f64_fn(Nfn, al_wrap((Rem - 1)))
            end
    end.

%% Sum invariant offset list `invs` via `l.add.ovf`: returns `(list mo ovfs ms)` or nil.
xa_air_opt_lv_fr_sum_invs(Invs, Lp, Fx, Am, Ms, Cur, Ovfs) ->
    case (Invs =:= nil orelse Invs =:= []) of
        true -> [Cur, Ovfs, Ms];
        false ->
            M = xa_air_opt_loop_mat(al_car(Invs), Lp, Fx, Am, Ms, 0),
            case (M =:= nil orelse M =:= []) of
                true -> nil;
                false -> case (Cur =:= nil orelse Cur =:= []) of
                    true -> xa_air_opt_lv_fr_sum_invs(al_cdr(Invs), Lp, Fx, Am, al_cdr(M), al_car(M), Ovfs);
                    false -> Ad = xa_air_opt_loop_emit2(al_cdr(M), "lv_mo", "i64", "lv_mv", "b1", "l.add.ovf", [Cur, al_car(M)], Fx),
                    xa_air_opt_lv_fr_sum_invs(
                        al_cdr(Invs),
                        Lp,
                        Fx,
                        Am,
                        al_nth(2, Ad),
                        al_nth(0, Ad),
                        al_cons(al_nth(1, Ad), Ovfs)
                    )
                end
            end
    end.

%% Emit bounds/overflow guards for each load `(base . invs)` in `lds`: `(list conds lmap ms)` or nil.
xa_air_opt_lv_fr_chk_lds(Lds, X0, Hlim, Iv, Lp, Fx, Am, Conds, Lmap, Ms) ->
    case (Lds =:= nil orelse Lds =:= []) of
        true -> [Conds, Lmap, Ms];
        false ->
            Lk = al_car(Lds),
            Mb = xa_air_opt_loop_mat(al_car(Lk), Lp, Fx, Am, Ms, 0),
            Pval = al_at(Iv, 2),
            case (Mb =:= nil orelse Mb =:= []) of
                true -> nil;
                false ->
                    Ln = xa_air_opt_loop_emit(
                        al_cdr(Mb),
                        "lv_ln",
                        "i64",
                        "l.load",
                        [['imm-type', "i64"], al_car(Mb), ['imm-i', 3]],
                        Fx
                    ),
                    Lm = case al_truthy(Pval) of
                        true -> xa_air_opt_loop_emit(al_cdr(Ln), "lv_l8", "i64", "l.shl", [al_car(Ln), ['imm-i', 3]], Fx);
                        false -> Ln
                    end,
                    case al_null(al_cdr(Lk)) of
                        true ->
                            C0 = xa_air_opt_loop_emit(al_cdr(Lm), "lv_g0", "b1", "l.ge", [X0, ['imm-i', 0]], Fx),
                            C1 = xa_air_opt_loop_emit(al_cdr(C0), "lv_lt", "b1", "l.lt", [Hlim, al_car(Lm)], Fx),
                            xa_air_opt_lv_fr_chk_lds(
                                al_cdr(Lds),
                                X0,
                                Hlim,
                                Iv,
                                Lp,
                                Fx,
                                Am,
                                [al_car(C1) | al_cons(al_car(C0), Conds)],
                                al_put(Lmap, al_str(Lk), [al_car(Mb)]),
                                al_cdr(C1)
                            );
                        false ->
                            Sm = xa_air_opt_lv_fr_sum_invs(al_cdr(Lk), Lp, Fx, Am, al_cdr(Lm), nil, nil),
                            case (Sm =:= nil orelse Sm =:= []) of
                                true -> nil;
                                false ->
                                    Mo = al_nth(0, Sm),
                                    Lo = xa_air_opt_loop_emit2(al_nth(2, Sm), "lv_lo", "i64", "lv_o0", "b1", "l.add.ovf", [Mo, X0], Fx),
                                    Hi = xa_air_opt_loop_emit2(al_nth(2, Lo), "lv_hi", "i64", "lv_o1", "b1", "l.add.ovf", [Mo, Hlim], Fx),
                                    Ovfs = [al_nth(1, Hi) | al_cons(al_nth(1, Lo), al_nth(1, Sm))],
                                    Nf = xa_air_opt_lv_u_noflags(Ovfs, al_nth(2, Hi), Fx, Conds),
                                    C0_1 = xa_air_opt_loop_emit(al_cdr(Nf), "lv_g0", "b1", "l.ge", [al_nth(0, Lo), ['imm-i', 0]], Fx),
                                    C1_1 = xa_air_opt_loop_emit(al_cdr(C0_1), "lv_lt", "b1", "l.lt", [al_nth(0, Hi), al_car(Lm)], Fx),
                                    Al = case al_truthy(Pval) of
                                        true ->
                                            An = xa_air_opt_loop_emit(al_cdr(C1_1), "lv_an", "i64", "l.and", [al_nth(0, Lo), ['imm-i', 7]], Fx),
                                            Az = xa_air_opt_loop_emit(al_cdr(An), "lv_az", "b1", "l.eq", [al_car(An), ['imm-i', 0]], Fx),
                                            al_cons([al_car(Az) | [al_car(C1_1) | al_cons(al_car(C0_1), al_car(Nf))]], al_cdr(Az));
                                        false -> al_cons([al_car(C1_1) | al_cons(al_car(C0_1), al_car(Nf))], al_cdr(C1_1))
                                    end,
                                    Mob = case al_truthy(Pval) of
                                        true -> al_cons(Mo, al_cdr(Al));
                                        false -> xa_air_opt_loop_emit(al_cdr(Al), "lv_mb", "i64", "l.shl", [Mo, ['imm-i', 3]], Fx)
                                    end,
                                    xa_air_opt_lv_fr_chk_lds(
                                        al_cdr(Lds),
                                        X0,
                                        Hlim,
                                        Iv,
                                        Lp,
                                        Fx,
                                        Am,
                                        al_car(Al),
                                        al_put(Lmap, al_str(Lk), al_cons(al_car(Mb), al_car(Mob))),
                                        al_cdr(Mob)
                                    )
                            end
                    end
            end
    end.

%% Materialize & broadcast invariant `f64` scalar leaves `scs` into `smap` at `(vec f64 2)`: `(smap . ms)` or nil.
xa_air_opt_lv_fr_bcast(Scs, Vty, Lp, Fx, Am, Smap, Ms) ->
    case (Scs =:= nil orelse Scs =:= []) of
        true -> al_cons(Smap, Ms);
        false ->
            Sc = al_car(Scs),
            M = case ((xa_air_opt_loop_def_op(Sc, Fx) =:= "l.bitcast") andalso
                (xa_list_len(xa_air_opt_loop_def_args(Sc, Fx)) =:= 2) andalso
                is_number(xa_air_opt_loop_imm(al_nth(1, xa_air_opt_loop_def_args(Sc, Fx))))) of
                true -> xa_air_opt_loop_emit(Ms, "lv_kf", "f64", "l.bitcast", xa_air_opt_loop_def_args(Sc, Fx), Fx);
                false -> xa_air_opt_loop_mat(Sc, Lp, Fx, Am, Ms, 0)
            end,
            case (M =:= nil orelse M =:= []) of
                true -> nil;
                false ->
                    Vb = xa_air_opt_loop_emit(al_cdr(M), "lv_vs", Vty, "v.broadcast", [['imm-type', Vty], al_car(M)], Fx),
                    xa_air_opt_lv_fr_bcast(
                        al_cdr(Scs),
                        Vty,
                        Lp,
                        Fx,
                        Am,
                        al_put(Smap, al_str(Sc), al_car(Vb)),
                        al_cdr(Vb)
                    )
            end
    end.

%% Finds the unique non-IV header parameter index modified on the latch edge of `lp`, or -1.
% local
% -spec xa_air_opt_lv_beq_sel_aidx(any(), integer(), integer(), any(), integer()) -> integer().
xa_air_opt_lv_beq_sel_aidx(Hps, J, IvIdx, Largs, Found) ->
    case (Hps =:= nil orelse Hps =:= []) of
        true -> Found;
        false -> case ((J =:= IvIdx) orelse (al_car(Largs) =:= [var, al_nth(0, al_car(Hps))])) of
            true -> xa_air_opt_lv_beq_sel_aidx(al_cdr(Hps), al_wrap((J + 1)), IvIdx, al_cdr(Largs), Found);
            false -> case (Found >= 0) of
                true -> -1;
                false -> xa_air_opt_lv_beq_sel_aidx(al_cdr(Hps), al_wrap((J + 1)), IvIdx, al_cdr(Largs), J)
            end
        end
    end.

%% Recognizes a 2-block if-converted (`l.select`) byte-equal-count loop: returns `#(src tgt tagged-cmp off loff acc-idx acc-val)` or nil.
xa_air_opt_lv_match_beq_sel(Lp, Iv, Fx, Tblk, Tterm) ->
    Hps = xa_air_blk_params(al_at(al_at(Fx, 0), al_at(Lp, 0))),
    Aidx = case ((not (Tblk =:= nil orelse Tblk =:= [])) andalso
        al_truthy(xa_air_opt_lv_pure_blk_p(Tblk)) andalso
        (not (Tterm =:= nil orelse Tterm =:= [])) andalso
        (xa_air_opt_licm_opstr(xa_air_term_op(Tterm)) =:= "jump") andalso
        (xa_air_opt_lv_mem_counts(xa_air_blk_insts(Tblk), 0, al_len(xa_air_blk_insts(Tblk)), 0, 0) =:= al_cons(1, 0))) of
        true -> xa_air_opt_lv_beq_sel_aidx(Hps, 0, al_at(Iv, 0), al_at(Lp, 6), -1);
        false -> -1
    end,
    case (Aidx < 0) of
        true -> nil;
        false ->
            Hp = al_nth(Aidx, Hps),
            Anm = al_nth(0, Hp),
            Aty = al_nth(1, Hp),
            Aval = (Aty =:= "val"),
            La = al_nth(Aidx, al_at(Lp, 6)),
            Sa = case (xa_air_opt_loop_def_op(La, Fx) =:= "l.select") of
                true -> xa_air_opt_loop_def_args(La, Fx);
                false -> nil
            end,
            Cop = case ((is_list(Sa) andalso Sa =/= []) andalso (xa_list_len(Sa) =:= 3)) of
                true -> xa_air_opt_loop_def_op(al_nth(0, Sa), Fx);
                false -> ""
            end,
            Inc = case ((Cop =:= "l.eq") andalso (al_nth(2, Sa) =:= [var, Anm])) of
                true -> al_nth(1, Sa);
                false -> case ((Cop =:= "l.ne") andalso (al_nth(1, Sa) =:= [var, Anm])) of
                    true -> al_nth(2, Sa);
                    false -> nil
                end
            end,
            Eqa = case (Inc =:= nil orelse Inc =:= []) of
                true -> nil;
                false -> xa_air_opt_loop_def_args(al_nth(0, Sa), Fx)
            end,
            Ok2 = ((is_list(Eqa) andalso Eqa =/= []) andalso (xa_list_len(Eqa) =:= 2)),
            B0 = case al_truthy(Ok2) of
                true -> xa_air_opt_lv_byte_op(al_nth(0, Eqa), "u8-vec", 11, Lp, Iv, Fx);
                false -> nil
            end,
            B1 = case (al_truthy(Ok2) andalso (B0 =:= nil orelse B0 =:= [])) of
                true -> xa_air_opt_lv_byte_op(al_nth(0, Eqa), "string", 14, Lp, Iv, Fx);
                false -> nil
            end,
            B2 = case (al_truthy(Ok2) andalso (B0 =:= nil orelse B0 =:= []) andalso (B1 =:= nil orelse B1 =:= [])) of
                true -> xa_air_opt_lv_byte_op(al_nth(1, Eqa), "u8-vec", 11, Lp, Iv, Fx);
                false -> nil
            end,
            B3 = case (al_truthy(Ok2) andalso
                (B0 =:= nil orelse B0 =:= []) andalso
                (B1 =:= nil orelse B1 =:= []) andalso
                (B2 =:= nil orelse B2 =:= [])) of
                true -> xa_air_opt_lv_byte_op(al_nth(1, Eqa), "string", 14, Lp, Iv, Fx);
                false -> nil
            end,
            Bt = case (not (B0 =:= nil orelse B0 =:= [])) of
                true -> B0;
                false -> case (not (B1 =:= nil orelse B1 =:= [])) of
                    true -> B1;
                    false -> case (not (B2 =:= nil orelse B2 =:= [])) of
                        true -> B2;
                        false -> B3
                    end
                end
            end,
            StrP = ((not (B1 =:= nil orelse B1 =:= [])) orelse (not (B3 =:= nil orelse B3 =:= []))),
            Tgt = case ((not (B0 =:= nil orelse B0 =:= [])) orelse (not (B1 =:= nil orelse B1 =:= []))) of
                true -> al_nth(1, Eqa);
                false -> al_nth(0, Eqa)
            end,
            case ((not (Bt =:= nil orelse Bt =:= [])) andalso
                al_truthy(xa_air_opt_loop_inv_i64_p(Tgt, Lp, Fx)) andalso
                ((Aty =:= "i64") orelse
                    (al_truthy(Aval) andalso al_truthy(xa_air_opt_loop_fix_param_p(Anm, Lp, Fx)))) andalso
                (xa_air_opt_loop_plain_step(Inc, Anm, Aval, Fx) =:= case al_truthy(Aval) of
                    true -> 8;
                    false -> 1
                end)) of
                true ->
                    al_vec([
                        al_car(Bt),
                        Tgt,
                        al_cdr(Bt),
                        case al_truthy(StrP) of
                            true -> 14;
                            false -> 11
                        end,
                        case al_truthy(StrP) of
                            true -> 6;
                            false -> 3
                        end,
                        Aidx,
                        Aval
                    ]);
                false -> nil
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

al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    M = A rem B,
    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of
        true -> M + B;
        false -> M
    end.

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

