% [Alien pure view (erlang) | 173 fns, 0 structs | 19 effectful]
% effects: sys-exec=1
-module(alien_mod).
-export([xa_xao_text_rel5/8, xa_xao_text_jcc/8, xa_xao_text_jcc_ext/8, xa_xao_text_ripop/9, xa_xao_text_ripop_ext/9, xa_xao_text_movdqu_xrip/8, xa_xao_text_loop/6, xa_xao_text_lbl/7, xa_xao_enc_text_chs/1, xa_xao_enc_text/1, xa_xao_enc_text_bin/1, xa_xao_data_loop/5, xa_xao_data_lbl/6, xa_xao_enc_data_chs/1, xa_xao_enc_data/1, xa_xao_enc_data_bin/1, xa_xao_esc_rep/1, xa_xao_esc_loop/5, xa_xao_esc/1, xa_xao_fmt_defs/3, xa_xao_fmt_rels/3, xa_xao_fmt_exports/3, xa_xao_extract_user_text_end/3, xa_xao_fmt_btbl_funs/3, xa_xao_fmt_btbl_lams/3, xa_xao_fmt_user_text_end/2, xa_xao_pu_mask/3, xa_xao_fmt_uniq_exports/3, xa_xao_ins_pair_loop/3, xa_xao_sort_pairs/2, xa_xao_collect_checked_uniq/3, xa_xao_emit_uniq_checked/2, xa_xao_fmt_uniq_checked/2, xa_xao_fmt_cap_exports/3, xa_xao_collect_checked_caps_map/3, xa_xao_map_to_pairs/3, xa_xao_collect_checked_caps/3, xa_xao_emit_cap_checked/2, xa_xao_fmt_cap_checked/2, xa_xao_fmt_glob_flag/4, xa_xao_format/9, xa_xao_gen_std_refs/1, xa_xao_seed_gen_refs/2, xa_xao_gen_ref_externs/3, xa_xao_seed_externs/2, xa_xao_ext_name/1, xa_zero_bytes_loop/2, xa_pk_bytes_loop/3, xa_chunks_to_bytes_loop/2, xa_chunks_to_bytes/1, xa_xao6_str_cmp_loop/4, xa_xao6_str_lt_/2, xa_xao6_merge_str/3, xa_xao6_merge_str_pass/2, xa_xao6_runs_str/3, xa_xao6_msort_str_runs/1, xa_xao6_sort_str_list/1, xa_xao6_merge_fx/3, xa_xao6_merge_fx_pass/2, xa_xao6_runs_fx/3, xa_xao6_msort_fx_runs/1, xa_xao6_sort_by_car_fx/1, xa_xao6_has_start_def/1, xa_xao6_obj_has_local_pfx/1, xa_xao6_is_private_sym/4, xa_xao6_split_defs_loop/7, xa_xao6_split_cdata_defs_loop/8, xa_xao6_a64_rel_kind/1, xa_xao6_pack_a64_trels/2, xa_xao6_intern_rels_loop/6, xa_xao6_pack_rel_pairs_loop/2, xa_xao6_pack_rel_pairs/1, xa_xao6_tag_off29/2, xa_xao6_untag_rel_pairs/2, xa_xao6_pack_rel_pairs_a64/1, xa_xao6_pack_syms_loop/2, xa_xao6_pack_exports_loop/5, xa_xao6_pack_u64_map_loop/3, xa_xao6_pack_u64_map/1, xa_xao6_collect_uexp/3, xa_xao6_pairs_to_map/2, xa_xao6_collect_uchk/1, xa_xao6_collect_cexp/3, xa_xao6_collect_cchk/1, xa_xao6_glob_flag_p/2, xa_xao7_build_cdata_map/2, xa_xao7_pack_btbl_field/5, xa_xao7_pack_btbl_funs/5, xa_xao7_pack_btbl_lams/5, xa_xao7_format/11, xa_xao_mv_bnd_names/2, xa_xao_mk_eta_params/3, xa_xao_effpoly_param_mask/3, xa_xao_fn_cap_mask/2, xa_xao_eff_fn_arity/4, xa_xao_eta_wrap_fn/4, xa_xao_eta_wrap_call_args/6, xa_xao_eta_wrap_apply_args/7, xa_xao_callee_eff_mask/5, xa_xao_eta_eval/6, xa_xao_eta_cond_start/7, xa_xao_eta_case_start/9, xa_xao_eta_cont/5, xa_xao_eta_expr_list/6, xa_xao_eta_funs_loop/5, xa_xao_eta_wrap_effpoly_mod/1, xa_xao_std_conflict/2, xa_xao_chk_reserved_defs/1, xa_xao_has_xa_def_p/1, xa_xao_chk_extalist/1, xa_xao_dbase_pin_ok_p/1, xa_xao_t21_vec_head_p/1, xa_xao_t21_lenvec_head_p/1, xa_xao_t21_rec_head_p/1, xa_xao_t21_direct_vlin_len/1, xa_xao_t21_rec_fields_push/2, xa_xao_t21_dyn_push/2, xa_xao_t21_desc_str_p/1, xa_xao_t21_types_chk/2, xa_xao_t21_where_types/2, xa_xao_t21_def_types/2, xa_xao_t21_tmethods_types/2, xa_xao_t21_binds_types/2, xa_xao_t21_data_types/3, xa_xao_t21_defs_links_types/3, xa_xao_t21_meta_types/1, xa_xao_t21_meta_needs_p/1, xa_xao_t21_stub_needs_p/1, xa_xao_t21_unit_ok_p/1, xa_xao_t21_chk_marker/4, xa_xao_chk_meta_item_p/3, xa_xao_chk_ifitems_grp/5, xa_xao_chk_ifitems/1, xa_xao_drop_unit_items/2, xa_xao_unpack_extforms/1, xa_xao_fmt_rels_a64/2, xa_xao_format_a64/9, xa_xao_a64_mv_ret_map/3, xa_xao_a64_ext_sigs_loop/4, xa_xao_a64_ext_lbls_loop/3, xa_xao_a64_overlay_map/3, xa_xao_opt_hooks_a64/2, xa_compile_xao_a64_core_fmt/7, xa_compile_xao_a64_core/5, xa_compile_xao7_a64_core/5, xa_compile_rt_xao_a64_fmt/1, xa_compile_rt_xao_a64/0, xa_compile_rt_xao7_a64/0, xa_compile_stdlib_xao_a64/0, xa_compile_stdlib_xao7_a64/0, xa_compile_xao_a64/3, xa_compile_xao7_a64/3, xa_cli_fp_contract/0, xa_cli_fp_contract_loop/2, xa_xao_fp_contract_key/1, xa_xao_cmod_fp_contract_mode/2, xa_xao_cmod_fp_contract/1, xa_xao_cflags_put11/4, xa_cmod_fp_contract_key/1, xa_xao_abi_desc_emit/4, xa_xao_abi_entry_stale_rebuild/1, xa_mc_hex64_loop/2, xa_mc_valid_fp_p/1, xa_mc_dir_safe_p/1, xa_mc_rand_uuid/0, xa_modcache_read/2, xa_modcache_write/4, xa_modcache_read_forms_file/3, xa_modcache_read_forms_loop/4]).

%% Encode a 5-byte relative `jmp`/`call` in an XAO `.text` stream, emitting a 32-bit relocation when `lbl` is external.
xa_xao_text_rel5(Opc, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    case (not al_truthy(xa_sb_has_p(Lbl, Tbl))) of
        true ->
            xa_xao_text_loop(
                Rem,
                (Pos + 5),
                Tbl,
                al_cons(xa_pk1_u32(Opc, 0), Chs),
                Defs,
                al_cons(al_cons((Pos + 1), Lbl), Rels)
            );
        false -> xa_xao_text_loop(Rem, (Pos + 5), Tbl, xa_enc_rel5_raw(Opc, Lbl, Pos, Tbl, Chs), Defs, Rels)
    end.

%% Encode a 6-byte conditional `jcc` in an XAO `.text` stream, deferring unresolved external labels to relocations.
xa_xao_text_jcc(Cc, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    case (not al_truthy(xa_sb_has_p(Lbl, Tbl))) of
        true -> xa_xao_text_jcc_ext(Cc, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels);
        false -> xa_xao_text_loop(Rem, (Pos + 6), Tbl, xa_enc_jcc_raw(Cc, Lbl, Pos, Tbl, Chs), Defs, Rels)
    end.

%% Emit a placeholder 6-byte `jcc rel32` instruction with an external `TEXT_REL32` relocation entry.
xa_xao_text_jcc_ext(Cc, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    Ccnum = xa_cc_code(Cc),
    Opc2 = (128 + Ccnum),
    Pk = xa_pk2_u32(15, Opc2, 0),
    xa_xao_text_loop(
        Rem,
        (Pos + 6),
        Tbl,
        al_cons(Pk, Chs),
        Defs,
        al_cons(al_cons((Pos + 2), Lbl), Rels)
    ).

%% Encode a 7-byte RIP-relative `lea`/`mov` in an XAO `.text` stream, emitting a relocation when `lbl` is external.
xa_xao_text_ripop(Opc, R, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    case (not al_truthy(xa_sb_has_p(Lbl, Tbl))) of
        true -> xa_xao_text_ripop_ext(Opc, R, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels);
        false -> xa_xao_text_loop(Rem, (Pos + 7), Tbl, xa_enc_ripop_raw(Opc, R, Lbl, Pos, Tbl, Chs), Defs, Rels)
    end.

%% Emit a placeholder 7-byte RIP-relative instruction with an external `TEXT_REL32` relocation entry.
xa_xao_text_ripop_ext(Opc, R, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    Rex = xa_rex(1, xa_reg_hi(R), 0, 0),
    Mrm = xa_modrm(0, xa_reg_lo(R), 5),
    Pk = xa_pk3_u32(Rex, Opc, Mrm, 0),
    xa_xao_text_loop(
        Rem,
        (Pos + 7),
        Tbl,
        al_cons(Pk, Chs),
        Defs,
        al_cons(al_cons((Pos + 3), Lbl), Rels)
    ).

%% Encode an 8/9-byte RIP-relative `movdqu` (op 180) in XAO `.text`, emitting a relocation when `lbl` is external.
xa_xao_text_movdqu_xrip(Xmm, Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    Sz = case (xa_reg_hi(xa_chk_reg16(Xmm, "movdqu-xrip")) =:= 1) of
        true -> 9;
        false -> 8
    end,
    case (not al_truthy(xa_sb_has_p(Lbl, Tbl))) of
        true ->
            xa_xao_text_loop(
                Rem,
                (Pos + Sz),
                Tbl,
                xa_enc_movdqu_xrip_ext(Xmm, Chs),
                Defs,
                al_cons(al_cons((Pos + (Sz - 4)), Lbl), Rels)
            );
        false -> xa_xao_text_loop(Rem, (Pos + Sz), Tbl, xa_enc_movdqu_xrip_raw(Xmm, Lbl, Pos, Tbl, Chs), Defs, Rels)
    end.

%% Assemble relaxed code IR into an XAO `.text` chunk list, recording local symbol definitions and external 32-bit relocations.
xa_xao_text_loop(Insts, Pos, Tbl, Chs, Defs, Rels) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Pos, lists:reverse(Chs), lists:reverse(Defs), lists:reverse(Rels)];
        false ->
            Ins = al_car(Insts),
            Rem = al_cdr(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> xa_xao_text_lbl(al_nth(1, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                false -> case (Op =:= 7) of
                    true -> xa_xao_text_rel5(233, al_nth(1, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                    false -> case (Op =:= 9) of
                        true -> xa_xao_text_rel5(232, al_nth(1, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                        false -> case (Op =:= 5) of
                            true -> xa_xao_text_jcc(al_nth(1, Ins), al_nth(2, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                            false -> case (Op =:= 15) of
                                true -> xa_xao_text_ripop(141, al_nth(1, Ins), al_nth(2, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                                false -> case (Op =:= 16) of
                                    true -> xa_xao_text_ripop(139, al_nth(1, Ins), al_nth(2, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                                    false -> case (Op =:= 17) of
                                        true -> xa_xao_text_ripop(137, al_nth(2, Ins), al_nth(1, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                                        false -> case (Op =:= 180) of
                                            true -> xa_xao_text_movdqu_xrip(al_nth(1, Ins), al_nth(2, Ins), Pos, Rem, Tbl, Chs, Defs, Rels);
                                            false -> Sz = xa_inst_size(Ins, Pos),
                                            Nchs = xa_enc_inst_raw(Ins, Pos, Tbl, Chs),
                                            xa_xao_text_loop(Rem, (Pos + Sz), Tbl, Nchs, Defs, Rels)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Record a string-named label's `.text` byte offset into the XAO symbol-definition list.
xa_xao_text_lbl(Lbl, Pos, Rem, Tbl, Chs, Defs, Rels) ->
    case is_list(Lbl) of
        true -> xa_xao_text_loop(Rem, Pos, Tbl, Chs, al_cons(al_cons(Lbl, Pos), Defs), Rels);
        false -> xa_xao_text_loop(Rem, Pos, Tbl, Chs, Defs, Rels)
    end.

%% Relax code IR at offset 0 and encode it into XAO `.text` chunks, definitions, and relocations.
xa_xao_enc_text_chs(Codeinsts) ->
    Rel = xa_relax_code_chunk(Codeinsts, 0, 0, nil),
    Tbl = al_nth(1, Rel),
    Rcode = al_nth(2, Rel),
    xa_xao_text_loop(Rcode, 0, Tbl, nil, nil, nil).

%% Encode XAO `.text` IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
xa_xao_enc_text(Codeinsts) ->
    R = xa_xao_enc_text_chs(Codeinsts),
    [al_nth(0, R), xa_chunks_to_hex_loop(al_nth(1, R), nil), al_nth(2, R), al_nth(3, R)].

%% Encode XAO `.text` IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
xa_xao_enc_text_bin(Codeinsts) ->
    R = xa_xao_enc_text_chs(Codeinsts),
    [al_nth(0, R), xa_chunks_to_bytes(al_nth(1, R)), al_nth(2, R), al_nth(3, R)].

%% Assemble normalized data IR into XAO section chunks, recording label definitions and 64-bit pointer relocations.
xa_xao_data_loop(Insts, Pos, Chs, Defs, Rels) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> [Pos, lists:reverse(Chs), lists:reverse(Defs), lists:reverse(Rels)];
        false ->
            Ins = al_car(Insts),
            Rem = al_cdr(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true -> xa_xao_data_lbl(al_nth(1, Ins), Pos, Rem, Chs, Defs, Rels);
                false -> case (Op =:= 47) of
                    true -> xa_xao_data_loop(
                        Rem,
                        (Pos + 8),
                        al_cons(-8, Chs),
                        Defs,
                        al_cons(al_cons(Pos, al_nth(1, Ins)), Rels)
                    );
                    false -> Sz = xa_inst_size(Ins, Pos),
                    Nchs = xa_enc_inst_raw(Ins, Pos, nil, Chs),
                    xa_xao_data_loop(Rem, (Pos + Sz), Nchs, Defs, Rels)
                end
            end
    end.

%% Record a string-named label's data-section byte offset into the XAO symbol-definition list.
xa_xao_data_lbl(Lbl, Pos, Rem, Chs, Defs, Rels) ->
    case is_list(Lbl) of
        true -> xa_xao_data_loop(Rem, Pos, Chs, al_cons(al_cons(Lbl, Pos), Defs), Rels);
        false -> xa_xao_data_loop(Rem, Pos, Chs, Defs, Rels)
    end.

%% Normalize data IR and encode it into XAO data chunks, definitions, and 64-bit relocations.
xa_xao_enc_data_chs(Datainsts) ->
    Dnorm = xa_norm_insts(Datainsts),
    xa_xao_data_loop(Dnorm, 0, nil, nil, nil).

%% Encode XAO data IR into `(length hex-string defs rels)` for text-format `XAO1` objects.
xa_xao_enc_data(Datainsts) ->
    R = xa_xao_enc_data_chs(Datainsts),
    [al_nth(0, R), xa_chunks_to_hex_loop(al_nth(1, R), nil), al_nth(2, R), al_nth(3, R)].

%% Encode XAO data IR into `(length raw-bytes defs rels)` for binary-format `XAO7` objects.
xa_xao_enc_data_bin(Datainsts) ->
    R = xa_xao_enc_data_chs(Datainsts),
    [al_nth(0, R), xa_chunks_to_bytes(al_nth(1, R)), al_nth(2, R), al_nth(3, R)].

%% XAO1 names are whitespace-delimited tokens: escape backslash, space, tab, LF, CR as \\ \s \t \n \r and the empty name as \e
%% (tools/xa_xao_linker.aln xal-unesc-slice reverses it). Names without those characters are emitted unchanged.
xa_xao_esc_rep(C) ->
    case (C =:= 92) of
        true -> "\\\\";
        false -> case (C =:= 32) of
            true -> "\\s";
            false -> case (C =:= 9) of
                true -> "\\t";
                false -> case (C =:= 10) of
                    true -> "\\n";
                    false -> case (C =:= 13) of
                        true -> "\\r";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Iteratively escape whitespace/backslash characters in an XAO1 symbol token.
xa_xao_esc_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> xa_join_rev(al_cons(al_sub(S, Start, N), Acc));
        false ->
            R = xa_xao_esc_rep(al_at(S, I)),
            case (R =:= nil orelse R =:= []) of
                true -> xa_xao_esc_loop(S, (I + 1), N, Start, Acc);
                false -> xa_xao_esc_loop(S, (I + 1), N, (I + 1), [R | al_cons(al_sub(S, Start, I), Acc)])
            end
    end.

%% Escape a symbol name for whitespace-delimited `XAO1` records (encoding empty strings as `\e`).
xa_xao_esc(S) ->
    case (al_len(S) =:= 0) of
        true -> "\\e";
        false -> xa_xao_esc_loop(S, 0, al_len(S), 0, nil)
    end.

%% Format `(sym . offset)` section definitions as `TEXT_DEF`/`GDATA_DEF`/`MDATA_DEF`/`CDATA_DEF` XAO1 lines.
xa_xao_fmt_defs(Tag, Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Ln = xa_cat5(Tag, " ", xa_xao_esc(al_car(D)), " ", (al_str(al_cdr(D)) ++ "\n")),
            xa_xao_fmt_defs(Tag, al_cdr(Defs), al_cons(Ln, Acc))
    end.

%% Format `(offset . sym)` relocations as `TEXT_REL32` or `CDATA_REL64` XAO1 lines.
xa_xao_fmt_rels(Tag, Rels, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rels),
            Ln = xa_cat5(Tag, " ", al_str(al_car(R)), " ", (xa_xao_esc(al_cdr(R)) ++ "\n")),
            xa_xao_fmt_rels(Tag, al_cdr(Rels), al_cons(Ln, Acc))
    end.

%% Format module exports as `EXPORT <name> <clbl> <elbl> <arity>` XAO1 lines.
xa_xao_fmt_exports(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Arity = al_nth(1, Frec),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            P1 = xa_cat4("EXPORT ", xa_xao_esc(Fname), " ", xa_xao_esc(Clbl)),
            P2 = xa_cat5(" ", xa_xao_esc(Elbl), " ", al_str(Arity), "\n"),
            xa_xao_fmt_exports(al_cdr(Names), Mod, al_cons((P1 ++ P2), Acc))
    end.

%% Extract the byte offset of the synthetic `xbt_end` boundary label from `tdefs` and strip it from exported defs.
xa_xao_extract_user_text_end(Defs, Lbl, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(nil, lists:reverse(Acc));
        false ->
            D = al_car(Defs),
            case (al_car(D) =:= Lbl) of
                true -> al_cons(al_cdr(D), xa_rev_prepend(Acc, al_cdr(Defs)));
                false -> xa_xao_extract_user_text_end(al_cdr(Defs), Lbl, al_cons(D, Acc))
            end
    end.

%% Format `BTBL <clbl> <elbl>` XAO1 lines for every module function (public and private `def-`).
xa_xao_fmt_btbl_funs(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            Ln = xa_cat5("BTBL ", xa_xao_esc(Clbl), " ", xa_xao_esc(Elbl), "\n"),
            xa_xao_fmt_btbl_funs(al_cdr(Names), Mod, al_cons(Ln, Acc))
    end.

%% Format `BTBL <clbl> <elbl>` XAO1 lines for lifted-lambda closure labels owned by module functions.
xa_xao_fmt_btbl_lams(Items, Mod, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                (al_car(It) =:= 0) andalso
                al_pairp(al_cdr(It)) andalso
                is_list(al_nth(1, It))) of
                true ->
                    Clbl = al_nth(1, It),
                    Fid = xa_parse_lam_btbl_fid(Clbl, xa_cmod_xcmobjpfx(Mod)),
                    case (Fid =:= nil orelse Fid =:= []) of
                        true -> xa_xao_fmt_btbl_lams(al_cdr(Items), Mod, Acc);
                        false ->
                            Elbl = xa_obj_sym("xen_", Fid, Mod),
                            Ln = xa_cat5("BTBL ", xa_xao_esc(Clbl), " ", xa_xao_esc(Elbl), "\n"),
                            xa_xao_fmt_btbl_lams(al_cdr(Items), Mod, al_cons(Ln, Acc))
                    end;
                false -> xa_xao_fmt_btbl_lams(al_cdr(Items), Mod, Acc)
            end
    end.

%% Conditionally format a `USER_TEXT_END <off>` XAO1 directive when a non-user tail boundary is recorded.
xa_xao_fmt_user_text_end(Ute, Acc) ->
    case (Ute =:= nil orelse Ute =:= []) of
        true -> Acc;
        false -> al_cons(xa_cat3("USER_TEXT_END ", al_str(Ute), "\n"), Acc)
    end.

%% Pack a function's per-parameter uniqueness flags into a 60-bit fixnum bitmask for cross-module XAO metadata. Only
%% `!` slots (base strings) count: a `(bor . base)` borrow slot is published by `xa-bor-mask` instead.
xa_xao_pu_mask(Pu, Idx, Acc) ->
    case (Pu =:= nil orelse Pu =:= []) of
        true -> Acc;
        false ->
            Nacc = case ((Idx < 60) andalso is_list(al_car(Pu))) of
                true -> (Acc bor al_wrap((1 bsl (Idx band 63))));
                false -> Acc
            end,
            xa_xao_pu_mask(al_cdr(Pu), (Idx + 1), Nacc)
    end.

%% Emit `UNIQ_EXPORT` XAO1 lines advertising exported functions that require unique (`!`) parameters.
xa_xao_fmt_uniq_exports(Names, Utbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Uhit = case (Utbl =:= nil orelse Utbl =:= []) of
                true -> nil;
                false ->
                    H1 = xa_sb_get(Fname, Utbl),
                    case (H1 =:= nil orelse H1 =:= []) of
                        true -> xa_sb_get(string:lowercase(Fname), Utbl);
                        false -> H1
                    end
            end,
            case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                true -> xa_xao_fmt_uniq_exports(al_cdr(Names), Utbl, Acc);
                false ->
                    Umask = xa_xao_pu_mask(al_car(al_cdr(Uhit)), 0, 0),
                    case (Umask > 0) of
                        true ->
                            Ln = xa_cat5("UNIQ_EXPORT ", xa_xao_esc(string:lowercase(Fname)), " ", al_str(Umask), "\n"),
                            xa_xao_fmt_uniq_exports(al_cdr(Names), Utbl, al_cons(Ln, Acc));
                        false -> xa_xao_fmt_uniq_exports(al_cdr(Names), Utbl, Acc)
                    end
            end
    end.

%% Insertion-sort helper placing a `(key . val)` pair in lexicographical key order.
% -spec xa_xao_ins_pair_loop({string(), V}, xa_comp_str_alist(V), xa_comp_str_alist(V)) -> xa_comp_str_alist(V).
xa_xao_ins_pair_loop(P, Xs, Revpfx) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (xa_str_cmp(al_car(P), al_car(al_car(Xs))) =< 0)) of
        true -> xa_rev_prepend(Revpfx, al_cons(P, Xs));
        false -> xa_xao_ins_pair_loop(P, al_cdr(Xs), al_cons(al_car(Xs), Revpfx))
    end.

%% Sort `(key . val)` pairs deterministically by key name so XAO metadata output is reproducible.
% -spec xa_xao_sort_pairs(xa_comp_str_alist(V), xa_comp_str_alist(V)) -> xa_comp_str_alist(V).
xa_xao_sort_pairs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_xao_sort_pairs(al_cdr(Xs), xa_xao_ins_pair_loop(al_car(Xs), Acc, nil))
    end.

%% Collect `?xu <name>` cross-module checked uniqueness masks stored in the module's globals map.
xa_xao_collect_checked_uniq(Ks, Globs, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case ((al_len(K) >= 6) andalso (al_sub(K, 0, 5) =:= " ?xu ")) of
                true ->
                    Vhit = xa_sb_get(K, Globs),
                    Umask = case (Vhit =:= nil orelse Vhit =:= []) of
                        true -> 0;
                        false -> al_cdr(Vhit)
                    end,
                    case (is_number(Umask) andalso (Umask > 0)) of
                        true ->
                            xa_xao_collect_checked_uniq(
                                al_cdr(Ks),
                                Globs,
                                al_cons(al_cons(al_sub(K, 5, al_len(K)), Umask), Acc)
                            );
                        false -> xa_xao_collect_checked_uniq(al_cdr(Ks), Globs, Acc)
                    end;
                false -> xa_xao_collect_checked_uniq(al_cdr(Ks), Globs, Acc)
            end
    end.

%% Format sorted `(name . umask)` entries as `UNIQ_CHECKED` XAO1 lines.
xa_xao_emit_uniq_checked(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            Ln = xa_cat5("UNIQ_CHECKED ", xa_xao_esc(al_car(P)), " ", al_str(al_cdr(P)), "\n"),
            xa_xao_emit_uniq_checked(al_cdr(Pairs), al_cons(Ln, Acc))
    end.

%% Emit all `UNIQ_CHECKED` XAO1 lines recording caller-verified unique-parameter masks for externs.
xa_xao_fmt_uniq_checked(Mod, Acc) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> Acc;
        false ->
            Pairs = xa_xao_collect_checked_uniq(maps:keys(Globs), Globs, nil),
            case (Pairs =:= nil orelse Pairs =:= []) of
                true -> Acc;
                false -> xa_xao_emit_uniq_checked(xa_xao_sort_pairs(Pairs, nil), Acc)
            end
    end.

%% Emit `CAP_EXPORT` XAO1 lines recording each exported function's required capability bitmask.
xa_xao_fmt_cap_exports(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Low = string:lowercase(Fname),
            Globs = xa_cmod_xcmglobs(Mod),
            Xhit = case (Globs =:= nil orelse Globs =:= []) of
                true -> nil;
                false -> xa_sb_get((" ?xf " ++ Low), Globs)
            end,
            Xmask = case (Xhit =:= nil orelse Xhit =:= []) of
                true -> 0;
                false -> al_cdr(Xhit)
            end,
            Fchit = xa_sb_get(Fname, xa_cmod_fncaps(Mod)),
            Dcaps = case ((Fchit =:= nil orelse Fchit =:= []) orelse al_null(al_cdr(Fchit))) of
                true -> nil;
                false -> al_car(al_cdr(Fchit))
            end,
            Cmask = (Xmask bor xa_caps_to_mask(Dcaps)),
            case (Cmask > 0) of
                true ->
                    Ln = xa_cat5("CAP_EXPORT ", xa_xao_esc(Low), " ", al_str(Cmask), "\n"),
                    xa_xao_fmt_cap_exports(al_cdr(Names), Mod, al_cons(Ln, Acc));
                false -> xa_xao_fmt_cap_exports(al_cdr(Names), Mod, Acc)
            end
    end.

%% Collect `?xc <name>` and `?xcok <name>` (setting bit 65536 for compiler-verified effect-poly/typed closure args) into a map.
xa_xao_collect_checked_caps_map(Ks, Globs, Mp) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Mp;
        false ->
            K = al_car(Ks),
            case ((al_len(K) >= 6) andalso (al_sub(K, 0, 5) =:= " ?xc ")) of
                true -> Vhit = xa_sb_get(K, Globs),
                Cmask = case (Vhit =:= nil orelse Vhit =:= []) of
                    true -> 0;
                    false -> al_cdr(Vhit)
                end,
                case (is_number(Cmask) andalso (Cmask > 0)) of
                    true ->
                        Nm = al_sub(K, 5, al_len(K)),
                        Prev = maps:get(Nm, Mp, nil),
                        Nv = case (Prev =:= nil orelse Prev =:= []) of
                            true -> Cmask;
                            false -> (Prev bor Cmask)
                        end,
                        xa_xao_collect_checked_caps_map(al_cdr(Ks), Globs, al_put(Mp, Nm, Nv));
                    false -> xa_xao_collect_checked_caps_map(al_cdr(Ks), Globs, Mp)
                end;
                false -> case ((al_len(K) >= 8) andalso (al_sub(K, 0, 7) =:= " ?xcok ")) of
                    true -> Vhit_1 = xa_sb_get(K, Globs),
                    Cmask_1 = case (Vhit_1 =:= nil orelse Vhit_1 =:= []) of
                        true -> 0;
                        false -> al_cdr(Vhit_1)
                    end,
                    case (is_number(Cmask_1) andalso (Cmask_1 > 0)) of
                        true ->
                            Nm_1 = al_sub(K, 7, al_len(K)),
                            Prev_1 = maps:get(Nm_1, Mp, nil),
                            Nv_1 = (65536 bor case (Prev_1 =:= nil orelse Prev_1 =:= []) of
    true -> Cmask_1;
    false -> (Prev_1 bor Cmask_1)
end),
                            xa_xao_collect_checked_caps_map(al_cdr(Ks), Globs, al_put(Mp, Nm_1, Nv_1));
                        false -> xa_xao_collect_checked_caps_map(al_cdr(Ks), Globs, Mp)
                    end;
                    false -> xa_xao_collect_checked_caps_map(al_cdr(Ks), Globs, Mp)
                end
            end
    end.

%% Convert a checked-cap map back into `(name . mask)` pairs for `XAO1` serialization.
xa_xao_map_to_pairs(Ks, Mp, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xa_xao_map_to_pairs(al_cdr(Ks), Mp, al_cons(al_cons(K, maps:get(K, Mp, nil)), Acc))
    end.

%% Collect `?xc <name>` and `?xcok <name>` cross-module capability masks into `(name . mask)` pairs.
xa_xao_collect_checked_caps(Ks, Globs, Acc) ->
    Mp = xa_xao_collect_checked_caps_map(Ks, Globs, #{}),
    xa_xao_map_to_pairs(maps:keys(Mp), Mp, Acc).

%% Format sorted `(name . cmask)` entries as `CAP_CHECKED` XAO1 lines.
xa_xao_emit_cap_checked(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pairs),
            Ln = xa_cat5("CAP_CHECKED ", xa_xao_esc(al_car(P)), " ", al_str(al_cdr(P)), "\n"),
            xa_xao_emit_cap_checked(al_cdr(Pairs), al_cons(Ln, Acc))
    end.

%% Emit all `CAP_CHECKED` XAO1 lines recording capability requirements assumed for external callees.
xa_xao_fmt_cap_checked(Mod, Acc) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> Acc;
        false ->
            Pairs = xa_xao_collect_checked_caps(maps:keys(Globs), Globs, nil),
            case (Pairs =:= nil orelse Pairs =:= []) of
                true -> Acc;
                false -> xa_xao_emit_cap_checked(xa_xao_sort_pairs(Pairs, nil), Acc)
            end
    end.

%% Conditionally emit a boolean XAO1 header flag line (`EFF_ESCAPE` / `PURE_IND_CALL`) when marked in globals.
xa_xao_fmt_glob_flag(Mod, Key, Line, Acc) ->
    Globs = xa_cmod_xcmglobs(Mod),
    Hit = case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_sb_get(Key, Globs)
    end,
    case ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= 1)) of
        true -> al_cons(Line, Acc);
        false -> Acc
    end.

%% Serialize x86-64 compiled text, data, relocations, exports, backtrace table, uniqueness, and capability metadata into `XAO1`.
xa_xao_format(Objid, Initsym, Tres, Gres, Mres, Cres, Expnames, Mod, UserTextEnd) ->
    A0 = [xa_cat3("XAO1 ", Objid, "\n")],
    A1 = al_cons(xa_cat3("INIT ", Initsym, "\n"), A0),
    A2 = al_cons(xa_cat3("TEXT_LEN ", al_str(al_car(Tres)), "\n"), A1),
    A3 = al_cons(xa_cat3("TEXT_HEX ", al_nth(1, Tres), "\n"), A2),
    A4 = xa_xao_fmt_defs("TEXT_DEF", al_nth(2, Tres), A3),
    A5 = xa_xao_fmt_rels("TEXT_REL32", al_nth(3, Tres), A4),
    A6 = al_cons(xa_cat3("GDATA_LEN ", al_str(al_car(Gres)), "\n"), A5),
    A7 = al_cons(xa_cat3("GDATA_HEX ", al_nth(1, Gres), "\n"), A6),
    A8 = xa_xao_fmt_defs("GDATA_DEF", al_nth(2, Gres), A7),
    A8b = al_cons(xa_cat3("MDATA_LEN ", al_str(al_car(Mres)), "\n"), A8),
    A8c = al_cons(xa_cat3("MDATA_HEX ", al_nth(1, Mres), "\n"), A8b),
    A8d = xa_xao_fmt_defs("MDATA_DEF", al_nth(2, Mres), A8c),
    A9 = al_cons(xa_cat3("CDATA_LEN ", al_str(al_car(Cres)), "\n"), A8d),
    A10 = al_cons(xa_cat3("CDATA_HEX ", al_nth(1, Cres), "\n"), A9),
    A11 = xa_xao_fmt_defs("CDATA_DEF", al_nth(2, Cres), A10),
    A12 = xa_xao_fmt_rels("CDATA_REL64", al_nth(3, Cres), A11),
    A13 = xa_xao_fmt_exports(Expnames, Mod, A12),
    A13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(Mod), Mod, A13),
    A13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(Mod), Mod, A13b),
    A13d = xa_xao_fmt_user_text_end(UserTextEnd, A13c),
    Pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil),
    _Th1 = A13d,
    _Th2 = xa_xao_fmt_uniq_exports(Pubs, xa_cmod_utbl(Mod), _Th1),
    _Th3 = xa_xao_fmt_uniq_checked(Mod, _Th2),
    _Th4 = xa_bor_fmt_xao(Pubs, Mod, _Th3),
    _Th5 = xa_trmp_fmt_cap_gid(Pubs, Mod, Objid, _Th4),
    _Th6 = xa_xao_fmt_cap_checked(Mod, _Th5),
    _Th7 = xa_xao_fmt_glob_flag(Mod, " ?xe ", "EFF_ESCAPE 1\n", _Th6),
    _Th8 = xa_xao_fmt_glob_flag(Mod, " ?xi ", "PURE_IND_CALL 1\n", _Th7),
    _Th9 = al_cons("END\n", _Th8),
    xa_join_rev(_Th9).

%% Embedded-stdlib functions that compiler-generated code calls although the unit's source need not name them, so
%% `alien-link`'s reference scan cannot list them as externs, as `(name . arity)` for a unit whose function table is
%% `funs`: the variadic `apply` proper-list guard, and, when the unit defines the refined-container `pvec` loop, the
%% private `pvec` readers that loop calls (`xa-ref-ctr-helper`).
xa_xao_gen_std_refs(Funs) ->
    Plp = [al_cons("xa-std-proper-list-p", 1)],
    case al_null(xa_sb_get("__xa_ref_all_pvec_l", Funs)) of
        true -> Plp;
        false -> [al_cons("xa-pvec-len", 1) | al_cons(al_cons("xa-pvec-ref", 2), Plp)]
    end.

%% Seeds each generated stdlib callee of `refs` (`xa-xao-gen-std-refs`) that the module neither defines nor already
%% imports as an extern.
xa_xao_seed_gen_refs(Refs, Mod) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Mod;
        false -> case (not al_null(xa_sb_get(al_car(al_car(Refs)), xa_cmod_xcmfuns(Mod)))) of
            true -> xa_xao_seed_gen_refs(al_cdr(Refs), Mod);
            false -> xa_xao_seed_gen_refs(al_cdr(Refs), xa_xao_seed_externs([al_car(Refs)], Mod))
        end
    end.

%% `extalist` with each generated stdlib callee of `refs` that `local-set` does not define added in front.
xa_xao_gen_ref_externs(Refs, LocalSet, Extalist) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Extalist;
        false -> case (not al_null(xa_sb_get(al_car(al_car(Refs)), LocalSet))) of
            true -> xa_xao_gen_ref_externs(al_cdr(Refs), LocalSet, Extalist);
            false -> xa_xao_gen_ref_externs(al_cdr(Refs), LocalSet, al_cons(al_car(Refs), Extalist))
        end
    end.

%% Pre-populate the module's function and metadata tables with external sibling-module symbols, arities, uniqueness, and cap masks.
%% An extern value is `ar`, `(ar . umask)`, `(ar umask . cmask)` or (Wave-T18) `(ar umask cmask . bmask)`, whose borrow
%% mask is recorded under ` ?xb <name>` (cmask may then be 0).
xa_xao_seed_externs(Extlist, Mod) ->
    case (Extlist =:= nil orelse Extlist =:= []) of
        true -> Mod;
        false ->
            Ent = al_car(Extlist),
            Sym = al_car(Ent),
            Raw = al_cdr(Ent),
            Ar = case (is_list(Raw) andalso Raw =/= []) of
                true -> al_car(Raw);
                false -> Raw
            end,
            Rest = case (is_list(Raw) andalso Raw =/= []) of
                true -> al_cdr(Raw);
                false -> 0
            end,
            Umask = case (is_list(Rest) andalso Rest =/= []) of
                true -> al_car(Rest);
                false -> Rest
            end,
            Crest = case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cdr(Rest);
                false -> 0
            end,
            Cmask0 = case (is_list(Crest) andalso Crest =/= []) of
                true -> al_car(Crest);
                false -> Crest
            end,
            Cmask = case is_number(Cmask0) of
                true -> Cmask0;
                false -> 0
            end,
            Bmask0 = case (is_list(Crest) andalso Crest =/= []) of
                true -> al_cdr(Crest);
                false -> 0
            end,
            Bmask = case is_number(Bmask0) of
                true -> Bmask0;
                false -> 0
            end,
            Nm = xa_xao_ext_name(Sym),
            case (Ar =:= -2) of
                true -> error(("Pure error: extern mutable globals are not supported: " ++ Nm));
                false ->
                    Rec = [0, Ar, nil, nil],
                    Nfuns = xa_sb_put(Nm, Rec, xa_cmod_xcmfuns(Mod)),
                    Nglobs0 = case ((Ar > 0) andalso is_number(Umask) andalso (Umask > 0)) of
                        true -> xa_sb_put((" ?xu " ++ Nm), Umask, xa_cmod_xcmglobs(Mod));
                        false -> xa_cmod_xcmglobs(Mod)
                    end,
                    Nglobs1 = xa_sb_put((" ?xc " ++ Nm), Cmask, Nglobs0),
                    Nglobs = case ((Ar > 0) andalso (Bmask > 0)) of
                        true -> xa_sb_put((" ?xb " ++ Nm), Bmask, Nglobs1);
                        false -> Nglobs1
                    end,
                    Mod2 = xa_cmod_upd(Mod, ':funs', Nfuns, ':globs', Nglobs),
                    xa_xao_seed_externs(al_cdr(Extlist), Mod2)
            end
    end.

%% Normalize an external symbol or string name to lowercase for XAO extern table lookup.
xa_xao_ext_name(Sym) ->
    case is_atom(Sym) of
        true -> string:lowercase(al_str(Sym));
        false -> string:lowercase(Sym)
    end.

%% Emit `n` zero bytes using 8-byte, 4-byte, and 1-byte chunks for binary `XAO7` payloads.
xa_zero_bytes_loop(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> case (N >= 8) of
            true -> xa_zero_bytes_loop(al_wrap((N - 8)), al_cons(bytes_u64(0), Acc));
            false -> case (N >= 4) of
                true -> xa_zero_bytes_loop(al_wrap((N - 4)), al_cons(bytes_u32(0), Acc));
                false -> xa_zero_bytes_loop(al_wrap((N - 1)), al_cons(bytes_byte(0), Acc))
            end
        end
    end.

%% Unpack a little-endian packed machine-code integer word (`cnt` bytes) into raw byte chunks.
xa_pk_bytes_loop(Val, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> case (Cnt >= 4) of
            true -> xa_pk_bytes_loop((Val bsr 32), al_wrap((Cnt - 4)), al_cons(bytes_u32((Val band 4294967295)), Acc));
            false -> xa_pk_bytes_loop((Val bsr 8), al_wrap((Cnt - 1)), al_cons(bytes_byte((Val band 255)), Acc))
        end
    end.

%% Unpack an XAO/template `#(pvec rvec)` chunk into raw byte chunks in reverse order.
% local
xa_pvec_chunk_bytes_loop(Pvec, Plen, Rvec, Rlen, Pi, Ri, Acc) ->
    case (Pi >= Plen) of
        true -> Acc;
        false ->
            HasRel = ((Ri < Rlen) andalso (Pi =:= al_at(Rvec, Ri))),
            V = case al_truthy(HasRel) of
                true -> al_at(Rvec, al_wrap((Ri + 1)));
                false -> al_at(Pvec, Pi)
            end,
            Nri = case al_truthy(HasRel) of
                true -> al_wrap((Ri + 2));
                false -> Ri
            end,
            Acc1 = case (V < 0) of
                true -> xa_zero_bytes_loop((0 - V), Acc);
                false -> xa_pk_bytes_loop(V, (V bsr 56), Acc)
            end,
            xa_pvec_chunk_bytes_loop(Pvec, Plen, Rvec, Rlen, al_wrap((Pi + 1)), Nri, Acc1)
    end.

%% Convert mixed string, XAO patch vector, negative zero-run, and packed-word assembler chunks into a flat raw byte string.
xa_chunks_to_bytes_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            Ch = al_car(Xs),
            case is_list(Ch) of
                true -> xa_chunks_to_bytes_loop(al_cdr(Xs), al_cons(Ch, Acc));
                false -> case (is_tuple(Ch) andalso element(1, Ch) =:= al_vec) of
                    true -> Pvec = al_at(Ch, 0),
                    Rvec = al_at(Ch, 1),
                    xa_chunks_to_bytes_loop(
                        al_cdr(Xs),
                        xa_pvec_chunk_bytes_loop(Pvec, al_len(Pvec), Rvec, al_len(Rvec), 0, 0, Acc)
                    );
                    false -> case (Ch < 0) of
                        true -> xa_chunks_to_bytes_loop(al_cdr(Xs), xa_zero_bytes_loop((0 - Ch), Acc));
                        false -> Cnt = (Ch bsr 56),
                        case (Cnt =:= 4) of
                            true -> xa_chunks_to_bytes_loop(al_cdr(Xs), al_cons(bytes_u32((Ch band 4294967295)), Acc));
                            false -> xa_chunks_to_bytes_loop(al_cdr(Xs), xa_pk_bytes_loop(Ch, Cnt, Acc))
                        end
                    end
                end
            end
    end.

%% Entry point materializing an assembler chunk list into a contiguous raw binary string.
xa_chunks_to_bytes(Xs) ->
    xa_chunks_to_bytes_loop(Xs, nil).

%% Lexicographically compare two strings byte-by-byte up to `lim`.
xa_xao6_str_cmp_loop(A, B, I, Lim) ->
    case (I >= Lim) of
        true -> 0;
        false ->
            Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca =:= Cb) of
                true -> xa_xao6_str_cmp_loop(A, B, al_wrap((I + 1)), Lim);
                false -> case (Ca < Cb) of
                    true -> -1;
                    false -> 1
                end
            end
    end.

%% Strict lexicographical `<` predicate on strings for deterministic `XAO7` table sorting.
xa_xao6_str_lt_(A, B) ->
    La = al_len(A),
    Lb = al_len(B),
    Lim = case (La < Lb) of
        true -> La;
        false -> Lb
    end,
    C = xa_xao6_str_cmp_loop(A, B, 0, Lim),
    case (C =:= 0) of
        true -> (La < Lb);
        false -> (C < 0)
    end.

%% Merge two sorted lists of strings in ascending lexicographical order.
% -spec xa_xao6_merge_str(xa_comp_str_list(), xa_comp_str_list(), xa_comp_str_list()) -> xa_comp_str_list().
xa_xao6_merge_str(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case al_truthy(xa_xao6_str_lt_(al_car(B), al_car(A))) of
                true -> xa_xao6_merge_str(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xa_xao6_merge_str(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Perform one bottom-up natural merge-sort pass over sorted string runs.
% -spec xa_xao6_merge_str_pass(list(xa_comp_str_list()), list(xa_comp_str_list())) -> list(xa_comp_str_list()).
xa_xao6_merge_str_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_xao6_merge_str_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_xao6_merge_str(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Partition a string list into ascending runs for bottom-up natural merge sort.
% -spec xa_xao6_runs_str(xa_comp_str_list(), xa_comp_str_list(), list(xa_comp_str_list())) -> list(xa_comp_str_list()).
xa_xao6_runs_str(Xs, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse
                (not al_truthy(xa_xao6_str_lt_(X, al_car(CurRev))))) of
                true -> xa_xao6_runs_str(al_cdr(Xs), al_cons(X, CurRev), Runs);
                false -> xa_xao6_runs_str(al_cdr(Xs), [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end.

%% Repeatedly merge string runs until a single sorted list remains.
% -spec xa_xao6_msort_str_runs(list(xa_comp_str_list())) -> xa_comp_str_list().
xa_xao6_msort_str_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_xao6_msort_str_runs(xa_xao6_merge_str_pass(Runs, nil))
        end
    end.

%% Deterministically sort a list of strings via natural merge sort for `XAO7` binary maps.
% -spec xa_xao6_sort_str_list(xa_comp_str_list()) -> xa_comp_str_list().
xa_xao6_sort_str_list(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_xao6_msort_str_runs(xa_xao6_runs_str(Xs, nil, nil))
    end.

%% Merge two lists of `(fixnum-key . val)` pairs sorted ascending by `car`.
% -spec xa_xao6_merge_fx(xa_comp_fx_alist(V), xa_comp_fx_alist(V), xa_comp_fx_alist(V)) -> xa_comp_fx_alist(V).
xa_xao6_merge_fx(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(al_car(B)) < al_car(al_car(A))) of
                true -> xa_xao6_merge_fx(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xa_xao6_merge_fx(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Perform one pairwise merge pass over sorted fixnum-keyed runs.
% -spec xa_xao6_merge_fx_pass(list(xa_comp_fx_alist(V)), list(xa_comp_fx_alist(V))) -> list().
xa_xao6_merge_fx_pass(Runs, Acc) ->
    Result_1 = case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_xao6_merge_fx_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_xao6_merge_fx(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end,
    al_assert(al_truthy(xa_comp_fx_alist(v)), "ensures"),
    Result_1.

%% Split a fixnum-keyed pair list into ascending runs for natural merge sort.
% -spec xa_xao6_runs_fx(xa_comp_fx_alist(V), xa_comp_fx_alist(V), list(xa_comp_fx_alist(V))) -> list().
xa_xao6_runs_fx(Xs, CurRev, Runs) ->
    Result_1 = case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse (al_car(X) >= al_car(al_car(CurRev)))) of
                true -> xa_xao6_runs_fx(al_cdr(Xs), al_cons(X, CurRev), Runs);
                false -> xa_xao6_runs_fx(al_cdr(Xs), [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end,
    al_assert(al_truthy(xa_comp_fx_alist(v)), "ensures"),
    Result_1.

%% Iteratively merge fixnum-keyed runs until one sorted list remains.
% -spec xa_xao6_msort_fx_runs(list(xa_comp_fx_alist(V))) -> xa_comp_fx_alist(V).
xa_xao6_msort_fx_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_xao6_msort_fx_runs(xa_xao6_merge_fx_pass(Runs, nil))
        end
    end.

%% Sort relocation pairs ascending by byte offset via natural merge sort.
% -spec xa_xao6_sort_by_car_fx(xa_comp_fx_alist(V)) -> xa_comp_fx_alist(V).
xa_xao6_sort_by_car_fx(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xa_xao6_msort_fx_runs(xa_xao6_runs_fx(Xs, nil, nil))
    end.

%% Detect whether a `.text` symbol table defines `_start` (identifying the runtime object).
xa_xao6_has_start_def(Defs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Defs)) =:= "_start") of
            true -> true;
            false -> xa_xao6_has_start_def(al_cdr(Defs))
        end
    end.

%% Check whether an object ID has the `o*_` prefix used to distinguish module-private symbols in `XAO7`.
xa_xao6_obj_has_local_pfx(ObjId) ->
    N = al_len(ObjId),
    ((N >= 3) andalso
        (not (ObjId =:= "_runtime")) andalso
        (al_at(ObjId, 0) =:= 111) andalso
        (al_at(ObjId, al_wrap((N - 1))) =:= 95)).

%% Check whether a symbol is internal to the current object (prefixed by `obj-id` or a text `xbody:` label).
xa_xao6_is_private_sym(Sym, ObjId, HasPfx, IsText) ->
    case case al_truthy(HasPfx) of true -> string_eq_at(Sym, 0, ObjId); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(IsText) of true -> string_eq_at(Sym, 0, "xbody:"); false -> nil end
    end.

%% Split section definitions into binary public entries and an internal local-offset map (`bit31 | sec<<29 | off`) for `XAO7`.
xa_xao6_split_defs_loop(Defs, ObjId, HasPfx, Sec, SecLen, LocMap, Gacc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            al_cons(case (Gacc =:= nil orelse Gacc =:= []) of
    true -> "";
    false -> bytes_concat(lists:reverse(Gacc))
end, LocMap);
        false ->
            D = al_car(Defs),
            Sym = al_car(D),
            Off = al_cdr(D),
            case ((Off < 0) orelse
                (Off > SecLen) orelse
                (Off >= 536870912) orelse
                (((Sec =:= 1) orelse (Sec =:= 2)) andalso (SecLen =:= 0))) of
                true -> error(("Object " ++ (ObjId ++ (": def " ++ (Sym ++ (" offset " ++ (al_str(Off) ++ " out of range")))))));
                false -> case al_truthy(xa_xao6_is_private_sym(Sym, ObjId, HasPfx, (Sec =:= 0))) of
                    true -> Code = (2147483648 bor (al_wrap((Sec bsl 29)) bor Off)),
                    xa_xao6_split_defs_loop(al_cdr(Defs), ObjId, HasPfx, Sec, SecLen, al_put(LocMap, Sym, Code), Gacc);
                    false -> xa_xao6_split_defs_loop(
                        al_cdr(Defs),
                        ObjId,
                        HasPfx,
                        Sec,
                        SecLen,
                        LocMap,
                        [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Gacc)]]
                    )
                end
            end
    end.

%% Split `.cdata` definitions into private locals, separate `xclo:` closure exports, and ordinary global data defs.
xa_xao6_split_cdata_defs_loop(Defs, ObjId, HasPfx, Clen, LocMap, XcloMap, Gacc, Xacc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            [
                case (Gacc =:= nil orelse Gacc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Gacc))
                end,
                case (Xacc =:= nil orelse Xacc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Xacc))
                end,
                LocMap,
                XcloMap
            ];
        false ->
            D = al_car(Defs),
            Sym = al_car(D),
            Off = al_cdr(D),
            case ((Off < 0) orelse (Off > Clen) orelse (Off >= 536870912) orelse (Clen =:= 0)) of
                true -> error(("Object " ++ (ObjId ++ (": CDATA_DEF " ++ (Sym ++ (" offset " ++ (al_str(Off) ++ " out of range")))))));
                false -> case al_truthy(xa_xao6_is_private_sym(Sym, ObjId, HasPfx, nil)) of
                    true -> Code = (2147483648 bor (1610612736 bor Off)),
                    xa_xao6_split_cdata_defs_loop(
                        al_cdr(Defs),
                        ObjId,
                        HasPfx,
                        Clen,
                        al_put(LocMap, Sym, Code),
                        XcloMap,
                        Gacc,
                        Xacc
                    );
                    false -> case ((al_len(Sym) >= 5) andalso al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
                        true -> xa_xao6_split_cdata_defs_loop(
                            al_cdr(Defs),
                            ObjId,
                            HasPfx,
                            Clen,
                            LocMap,
                            al_put(XcloMap, Sym, Off),
                            Gacc,
                            [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Xacc)]]
                        );
                        false -> xa_xao6_split_cdata_defs_loop(
                            al_cdr(Defs),
                            ObjId,
                            HasPfx,
                            Clen,
                            LocMap,
                            XcloMap,
                            [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Gacc)]],
                            Xacc
                        )
                    end
                end
            end
    end.

%% Map AArch64 relocation tag strings (`CALL26`/`JUMP26`/`ADR21`/`ABS64`) to their 2-bit `XAO7` kind codes (0..3).
xa_xao6_a64_rel_kind(Tag) ->
    case (Tag =:= "TEXT_REL_A64_CALL26") of
        true -> 0;
        false -> case (Tag =:= "TEXT_REL_A64_JUMP26") of
            true -> 1;
            false -> case (Tag =:= "TEXT_REL_A64_ADR21") of
                true -> 2;
                false -> case (Tag =:= "TEXT_REL_A64_ABS64") of
                    true -> 3;
                    false -> error(("Unknown AArch64 reloc tag: " ++ Tag))
                end
            end
        end
    end.

%% Pack AArch64 relocation kind and 29-bit byte offset into a single 32-bit word `(kind<<29 | off)` for `XAO7`.
xa_xao6_pack_a64_trels(Rels, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Rels),
            Kind = xa_xao6_a64_rel_kind(al_nth(0, R)),
            Off = al_nth(1, R),
            Sym = al_nth(2, R),
            case ((Off >= 0) andalso (Off < 536870912) andalso ((Kind =:= 3) orelse ((Off band 3) =:= 0))) of
                true -> xa_xao6_pack_a64_trels(al_cdr(Rels), al_cons(al_cons((al_wrap((Kind bsl 29)) bor Off), Sym), Acc));
                false -> error(("Malformed AArch64 XAO7 text reloc offset: " ++ al_str(Off)))
            end
    end.

%% Resolve relocations against local definitions or intern external symbol names into a compact index table for `XAO7`.
xa_xao6_intern_rels_loop(Rels, LocMap, Smap, Srev, Cnt, Out) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> [lists:reverse(Out), Smap, Srev, Cnt];
        false ->
            R = al_car(Rels),
            Off = al_car(R),
            Sym = al_cdr(R),
            Lv = maps:get(Sym, LocMap, nil),
            case al_truthy(Lv) of
                true -> xa_xao6_intern_rels_loop(al_cdr(Rels), LocMap, Smap, Srev, Cnt, al_cons(al_cons(Off, Lv), Out));
                false ->
                    Sv = maps:get(Sym, Smap, nil),
                    case al_truthy(Sv) of
                        true -> xa_xao6_intern_rels_loop(al_cdr(Rels), LocMap, Smap, Srev, Cnt, al_cons(al_cons(Off, Sv), Out));
                        false ->
                            xa_xao6_intern_rels_loop(
                                al_cdr(Rels),
                                LocMap,
                                al_put(Smap, Sym, Cnt),
                                al_cons(Sym, Srev),
                                al_wrap((Cnt + 1)),
                                al_cons(al_cons(Off, Cnt), Out)
                            )
                    end
            end
    end.

%% Serialize `(offset . sym-or-local-code)` relocation pairs as packed little-endian `(u32, u32)` records.
xa_xao6_pack_rel_pairs_loop(Rps, Acc) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            P = al_car(Rps),
            xa_xao6_pack_rel_pairs_loop(
                al_cdr(Rps),
                [bytes_u32(al_cdr(P)) | al_cons(bytes_u32(al_car(P)), Acc)]
            )
    end.

%% Sort x86-64 relocations by offset and serialize them into `XAO7` binary format.
xa_xao6_pack_rel_pairs(Rps) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> "";
        false -> xa_xao6_pack_rel_pairs_loop(xa_xao6_sort_by_car_fx(Rps), nil)
    end.

%% Extract the 29-bit byte offset from packed AArch64 relocation words as a sort key.
xa_xao6_tag_off29(Rps, Acc) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Rps),
            xa_xao6_tag_off29(al_cdr(Rps), al_cons(al_cons((al_car(P) band 536870911), P), Acc))
    end.

%% Strip the temporary 29-bit sort-key wrapper after sorting AArch64 relocations.
xa_xao6_untag_rel_pairs(Tagged, Acc) ->
    case (Tagged =:= nil orelse Tagged =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_xao6_untag_rel_pairs(al_cdr(Tagged), al_cons(al_cdr(al_car(Tagged)), Acc))
    end.

%% Sort AArch64 relocations by their 29-bit byte offset and pack them into `XAO7` binary format.
xa_xao6_pack_rel_pairs_a64(Rps) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> "";
        false ->
            xa_xao6_pack_rel_pairs_loop(
                xa_xao6_untag_rel_pairs(xa_xao6_sort_by_car_fx(xa_xao6_tag_off29(Rps, nil)), nil),
                nil
            )
    end.

%% Serialize the deduplicated external relocation symbol table as length-prefixed binary strings.
xa_xao6_pack_syms_loop(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = al_car(Syms),
            xa_xao6_pack_syms_loop(al_cdr(Syms), [S | al_cons(bytes_u32(al_len(S)), Acc)])
    end.

%% Serialize exported function records into `XAO7` binary format, replacing local closure/name refs with direct offsets when possible.
xa_xao6_pack_exports_loop(Names, Mod, LocMap, XcloMap, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            Fn = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fn, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Ar = al_nth(1, Frec),
            Clo = xa_clo_lbl_of(Fid, Fn, Mod),
            Cstr = xa_obj_sym("xen_", Fid, Mod),
            A0 = [Fn | al_cons(bytes_u32(al_len(Fn)), Acc)],
            Xoff = maps:get(Clo, XcloMap, nil),
            A1 = case al_truthy(Xoff) of
                true -> al_cons(bytes_u32(Xoff), A0);
                false -> [Clo | [bytes_u32(al_len(Clo)) | al_cons(bytes_u32(4294967295), A0)]]
            end,
            Lv = maps:get(Cstr, LocMap, nil),
            case (al_truthy(Lv) andalso (((Lv bsr 29) band 3) =:= 3)) of
                true ->
                    Coff = (Lv band 536870911),
                    xa_xao6_pack_exports_loop(
                        al_cdr(Names),
                        Mod,
                        LocMap,
                        XcloMap,
                        [bytes_u32(Ar) | al_cons(bytes_u32(Coff), A1)]
                    );
                false ->
                    xa_xao6_pack_exports_loop(
                        al_cdr(Names),
                        Mod,
                        LocMap,
                        XcloMap,
                        [bytes_u32(Ar) | [Cstr | [bytes_u32(al_len(Cstr)) | al_cons(bytes_u32(4294967295), A1)]]]
                    )
            end
    end.

%% Serialize sorted `(string-key -> u64-mask)` map entries into length-prefixed binary records.
% -spec xa_xao6_pack_u64_map_loop(xa_comp_str_list(), xa_comp_u64_map(), xa_comp_str_list()) -> string().
xa_xao6_pack_u64_map_loop(Keys, Mp, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            K = al_car(Keys),
            xa_xao6_pack_u64_map_loop(
                al_cdr(Keys),
                Mp,
                [bytes_u64(maps:get(K, Mp, nil)) | [K | al_cons(bytes_u32(al_len(K)), Acc)]]
            )
    end.

%% Sort and serialize a string-to-u64 metadata map for `XAO7` uniqueness/capability sections.
% -spec xa_xao6_pack_u64_map(xa_comp_u64_map()) -> string().
xa_xao6_pack_u64_map(Mp) ->
    Keys = maps:keys(Mp),
    case (Keys =:= nil orelse Keys =:= []) of
        true -> "";
        false -> xa_xao6_pack_u64_map_loop(xa_xao6_sort_str_list(Keys), Mp, nil)
    end.

%% Collect exported functions' unique-parameter bitmasks into a map for `XAO7`.
xa_xao6_collect_uexp(Names, Utbl, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Uhit = case (Utbl =:= nil orelse Utbl =:= []) of
                true -> nil;
                false ->
                    H1 = xa_sb_get(Fname, Utbl),
                    case (H1 =:= nil orelse H1 =:= []) of
                        true -> xa_sb_get(string:lowercase(Fname), Utbl);
                        false -> H1
                    end
            end,
            case ((Uhit =:= nil orelse Uhit =:= []) orelse al_null(al_cdr(Uhit))) of
                true -> xa_xao6_collect_uexp(al_cdr(Names), Utbl, Acc);
                false ->
                    Umask = xa_xao_pu_mask(al_car(al_cdr(Uhit)), 0, 0),
                    xa_xao6_collect_uexp(
                        al_cdr(Names),
                        Utbl,
                        case (Umask > 0) of
                            true -> al_put(Acc, string:lowercase(Fname), Umask);
                            false -> Acc
                        end
                    )
            end
    end.

%% Convert `(name . mask)` pairs into a lowercased map for `XAO7` serialization.
% -spec xa_xao6_pairs_to_map(xa_comp_str_alist(V), #{string() => V}) -> #{string() => V}.
xa_xao6_pairs_to_map(Pairs, Mp) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Mp;
        false ->
            P = al_car(Pairs),
            xa_xao6_pairs_to_map(al_cdr(Pairs), al_put(Mp, string:lowercase(al_car(P)), al_cdr(P)))
    end.

%% Collect caller-checked extern uniqueness bitmasks into a map for `XAO7`.
xa_xao6_collect_uchk(Mod) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> #{};
        false -> xa_xao6_pairs_to_map(xa_xao_collect_checked_uniq(maps:keys(Globs), Globs, nil), #{})
    end.

%% Collect exported functions' required capability bitmasks into a map for `XAO7`.
xa_xao6_collect_cexp(Names, Mod, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Low = string:lowercase(Fname),
            Globs = xa_cmod_xcmglobs(Mod),
            Xhit = case (Globs =:= nil orelse Globs =:= []) of
                true -> nil;
                false -> xa_sb_get((" ?xf " ++ Low), Globs)
            end,
            Xmask = case (Xhit =:= nil orelse Xhit =:= []) of
                true -> 0;
                false -> al_cdr(Xhit)
            end,
            Fchit = xa_sb_get(Fname, xa_cmod_fncaps(Mod)),
            Dcaps = case ((Fchit =:= nil orelse Fchit =:= []) orelse al_null(al_cdr(Fchit))) of
                true -> nil;
                false -> al_car(al_cdr(Fchit))
            end,
            Cmask = (Xmask bor xa_caps_to_mask(Dcaps)),
            xa_xao6_collect_cexp(
                al_cdr(Names),
                Mod,
                case (Cmask > 0) of
                    true -> al_put(Acc, Low, Cmask);
                    false -> Acc
                end
            )
    end.

%% Collect caller-checked extern capability bitmasks into a map for `XAO7`.
xa_xao6_collect_cchk(Mod) ->
    Globs = xa_cmod_xcmglobs(Mod),
    case (Globs =:= nil orelse Globs =:= []) of
        true -> #{};
        false -> xa_xao6_pairs_to_map(xa_xao_collect_checked_caps(maps:keys(Globs), Globs, nil), #{})
    end.

%% Query whether an integer flag key (`?xe` or `?xi`) is set to 1 in the module's globals map.
xa_xao6_glob_flag_p(Mod, Key) ->
    Globs = xa_cmod_xcmglobs(Mod),
    Hit = case (Globs =:= nil orelse Globs =:= []) of
        true -> nil;
        false -> xa_sb_get(Key, Globs)
    end,
    ((not (Hit =:= nil orelse Hit =:= [])) andalso (al_cdr(Hit) =:= 1)).

%% Build a lookup map from every `.cdata` label to its local byte offset for compact `XAO7` `btbl` packing.
xa_xao7_build_cdata_map(Defs, Mp) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Mp;
        false ->
            D = al_car(Defs),
            xa_xao7_build_cdata_map(al_cdr(Defs), al_put(Mp, al_car(D), al_cdr(D)))
    end.

%% Pack one `BTBL` symbol field as a direct `.cdata` offset when local (rejecting out-of-bounds local defs), else as an external symbol name.
xa_xao7_pack_btbl_field(Sym, Cmap, Clen, Need, Acc) ->
    Off = maps:get(Sym, Cmap, nil),
    case (not (Off =:= nil orelse Off =:= [])) of
        true ->
            case ((Off >= 0) andalso (al_wrap((Off + Need)) =< Clen)) of
                true -> al_cons(bytes_u32(Off), Acc);
                false -> error(("Malformed XAO7 BTBL local .cdata offset: " ++ Sym))
            end;
        false -> [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(4294967295), Acc)]]
    end.

%% Pack `BTBL` `(clo, cstr)` records for all module functions (public and private `def-`) into `XAO7` binary chunks.
xa_xao7_pack_btbl_funs(Names, Mod, Cmap, Clen, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Fid = al_car(Frec),
            Clbl = xa_clo_lbl_of(Fid, Fname, Mod),
            Elbl = xa_obj_sym("xen_", Fid, Mod),
            _Th1 = Acc,
            _Th2 = xa_xao7_pack_btbl_field(Clbl, Cmap, Clen, 16, _Th1),
            _Th3 = xa_xao7_pack_btbl_field(Elbl, Cmap, Clen, 1, _Th2),
            xa_xao7_pack_btbl_funs(al_cdr(Names), Mod, Cmap, Clen, _Th3)
    end.

%% Pack `BTBL` `(clo, cstr)` records for lifted-lambda closure labels owned by module functions into `XAO7` binary chunks.
xa_xao7_pack_btbl_lams(Items, Mod, Cmap, Clen, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso
                (al_car(It) =:= 0) andalso
                al_pairp(al_cdr(It)) andalso
                is_list(al_nth(1, It))) of
                true ->
                    Clbl = al_nth(1, It),
                    Fid = xa_parse_lam_btbl_fid(Clbl, xa_cmod_xcmobjpfx(Mod)),
                    case (Fid =:= nil orelse Fid =:= []) of
                        true -> xa_xao7_pack_btbl_lams(al_cdr(Items), Mod, Cmap, Clen, Acc);
                        false ->
                            Elbl = xa_obj_sym("xen_", Fid, Mod),
                            _Th1 = Acc,
                            _Th2 = xa_xao7_pack_btbl_field(Clbl, Cmap, Clen, 16, _Th1),
                            _Th3 = xa_xao7_pack_btbl_field(Elbl, Cmap, Clen, 1, _Th2),
                            xa_xao7_pack_btbl_lams(al_cdr(Items), Mod, Cmap, Clen, _Th3)
                    end;
                false -> xa_xao7_pack_btbl_lams(al_cdr(Items), Mod, Cmap, Clen, Acc)
            end
    end.

%% Assemble the complete binary `XAO7` object container (header, flags, section bytes, defs, relocs, exports, btbl, and uniq/cap maps).
xa_xao7_format(Objid, Initsym, IsRt, Tres, Gres, Mres, Cres, Expnames, Mod, IsA64, UserTextEnd) ->
    Tb = al_nth(1, Tres),
    Tdefs = al_nth(2, Tres),
    Trels0 = al_nth(3, Tres),
    Gb = al_nth(1, Gres),
    Gdefs = al_nth(2, Gres),
    Mb = al_nth(1, Mres),
    Mdefs = al_nth(2, Mres),
    Cb = al_nth(1, Cres),
    Cdefs = al_nth(2, Cres),
    Crels = al_nth(3, Cres),
    Rt = case IsRt of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Objid =:= "_runtime") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Objid =:= "rt") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Objid =:= "runtime") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_xao6_has_start_def(Tdefs)
                            end
                    end
            end
    end,
    HasPfx = case (not al_truthy(Rt)) of true -> xa_xao6_obj_has_local_pfx(Objid); false -> nil end,
    TdPr = xa_xao6_split_defs_loop(Tdefs, Objid, HasPfx, 0, al_len(Tb), #{}, nil),
    GdPr = xa_xao6_split_defs_loop(Gdefs, Objid, HasPfx, 1, al_len(Gb), al_cdr(TdPr), nil),
    MdPr = xa_xao6_split_defs_loop(Mdefs, Objid, HasPfx, 2, al_len(Mb), al_cdr(GdPr), nil),
    CdRes = xa_xao6_split_cdata_defs_loop(Cdefs, Objid, HasPfx, al_len(Cb), al_cdr(MdPr), #{}, nil, nil),
    Lm4 = al_nth(2, CdRes),
    XcloMap = al_nth(3, CdRes),
    Trels = case al_truthy(IsA64) of
        true -> xa_xao6_pack_a64_trels(Trels0, nil);
        false -> Trels0
    end,
    Ir1 = xa_xao6_intern_rels_loop(Trels, Lm4, #{}, nil, 0, nil),
    Ir2 = xa_xao6_intern_rels_loop(Crels, Lm4, al_nth(1, Ir1), al_nth(2, Ir1), al_nth(3, Ir1), nil),
    TrBin = case al_truthy(IsA64) of
        true -> xa_xao6_pack_rel_pairs_a64(al_nth(0, Ir1));
        false -> xa_xao6_pack_rel_pairs(al_nth(0, Ir1))
    end,
    CrBin = xa_xao6_pack_rel_pairs(al_nth(0, Ir2)),
    Srev2 = al_nth(2, Ir2),
    RsBin = case (Srev2 =:= nil orelse Srev2 =:= []) of
        true -> "";
        false -> xa_xao6_pack_syms_loop(lists:reverse(Srev2), nil)
    end,
    ExBin = case (Expnames =:= nil orelse Expnames =:= []) of
        true -> "";
        false -> xa_xao6_pack_exports_loop(Expnames, Mod, Lm4, XcloMap, nil)
    end,
    Cmap = xa_xao7_build_cdata_map(Cdefs, #{}),
    BtAcc0 = xa_xao7_pack_btbl_funs(xa_cmod_xcmfunord(Mod), Mod, Cmap, al_len(Cb), nil),
    BtAcc1 = xa_xao7_pack_btbl_lams(xa_cmod_xcmdata(Mod), Mod, Cmap, al_len(Cb), BtAcc0),
    BtBin = case (BtAcc1 =:= nil orelse BtAcc1 =:= []) of
        true -> "";
        false -> bytes_concat(lists:reverse(BtAcc1))
    end,
    UteU32 = case (UserTextEnd =:= nil orelse UserTextEnd =:= []) of
        true -> 4294967295;
        false -> UserTextEnd
    end,
    TdBin = al_car(TdPr),
    GdBin = al_car(GdPr),
    MdBin = al_car(MdPr),
    CdBin = al_nth(0, CdRes),
    XcBin = al_nth(1, CdRes),
    Pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil),
    UeBin = xa_xao6_pack_u64_map(xa_xao6_collect_uexp(Pubs, xa_cmod_utbl(Mod), #{})),
    UcBin = xa_xao6_pack_u64_map(xa_xao6_collect_uchk(Mod)),
    CeBin = xa_xao6_pack_u64_map(xa_trmp_cexp_gid(Pubs, Mod, Objid)),
    CcBin = xa_xao6_pack_u64_map(xa_xao6_collect_cchk(Mod)),
    BeBin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_collect_bexp(Pubs, xa_cmod_utbl(Mod), nil), #{})),
    BcBin = xa_xao6_pack_u64_map(xa_xao6_pairs_to_map(xa_bor_mod_bchk(Mod), #{})),
    Is8 = ((al_len(BeBin) > 0) orelse (al_len(BcBin) > 0)),
    EffEsc = xa_xao6_glob_flag_p(Mod, " ?xe "),
    PureInd = xa_xao6_glob_flag_p(Mod, " ?xi "),
    InitS = case al_truthy(Initsym) of
        true -> Initsym;
        false -> ""
    end,
    Flags = (case al_truthy(Rt) of
    true -> 1;
    false -> 0
end bor (case al_truthy(Initsym) of
    true -> 2;
    false -> 0
end bor (case al_truthy(EffEsc) of
    true -> 4;
    false -> 0
end bor (case al_truthy(PureInd) of
    true -> 8;
    false -> 0
end bor case al_truthy(IsA64) of
    true -> 16;
    false -> 0
end)))),
    bytes_concat(
        [
            case al_truthy(Is8) of
                true -> "XAO8";
                false -> "XAO7"
            end,
            bytes_u32(Flags),
            bytes_u32(al_len(Objid)),
            bytes_u32(al_len(InitS)),
            bytes_u32(al_len(Tb)),
            bytes_u32(al_len(Gb)),
            bytes_u32(al_len(Mb)),
            bytes_u32(al_len(Cb)),
            bytes_u32(al_len(TdBin)),
            bytes_u32(al_len(GdBin)),
            bytes_u32(al_len(MdBin)),
            bytes_u32(al_len(CdBin)),
            bytes_u32(al_len(TrBin)),
            bytes_u32(al_len(CrBin)),
            bytes_u32(al_len(RsBin)),
            bytes_u32(al_len(ExBin)),
            bytes_u32(al_len(XcBin)),
            bytes_u32(al_len(UeBin)),
            bytes_u32(al_len(UcBin)),
            bytes_u32(al_len(CeBin)),
            bytes_u32(al_len(CcBin)),
            bytes_u32(al_len(BtBin)),
            case al_truthy(Is8) of
                true -> bytes_concat([bytes_u32(al_len(BeBin)), bytes_u32(al_len(BcBin))]);
                false -> ""
            end,
            bytes_u32(UteU32),
            Objid,
            InitS,
            Tb,
            Gb,
            Mb,
            Cb,
            TdBin,
            GdBin,
            MdBin,
            CdBin,
            TrBin,
            CrBin,
            RsBin,
            ExBin,
            XcBin,
            UeBin,
            UcBin,
            CeBin,
            CcBin,
            BtBin,
            BeBin,
            BcBin
        ]
    ).

%% Extracts variable symbols from a `mv-let`/`bind` binder list (supporting bare `x` and typed `(x T)` binders).
xa_xao_mv_bnd_names(Bnds, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bnds),
            case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
                true -> xa_xao_mv_bnd_names(al_cdr(Bnds), al_cons(B, Acc));
                false -> case ((is_list(B) andalso B =/= []) andalso is_atom(al_car(B)) andalso (not al_null(al_car(B)))) of
                    true -> xa_xao_mv_bnd_names(al_cdr(Bnds), al_cons(al_car(B), Acc));
                    false -> xa_xao_mv_bnd_names(al_cdr(Bnds), Acc)
                end
            end
    end.

%% Builds `(list __xa_ep0 ... __xa_ep{n-1})` parameter symbols for XAO effect-poly eta-wrapping.
xa_xao_mk_eta_params(Idx, N, Acc) ->
    case (Idx >= N) of
        true -> lists:reverse(Acc);
        false -> xa_xao_mk_eta_params((Idx + 1), N, al_cons(al_sym(("__xa_ep" ++ al_str(Idx))), Acc))
    end.

%% Returns a parallel boolean mask marking parameter slots typed as effectful or effect-polymorphic `(fn ... !cap/!e)`, or `nil` if none.
xa_xao_effpoly_param_mask(Rawps, Anyp, Acc) ->
    case (Rawps =:= nil orelse Rawps =:= []) of
        true ->
            case al_truthy(Anyp) of
                true -> lists:reverse(Acc);
                false -> nil
            end;
        false ->
            Ef = xa_fncap_rawt_fn_eff(al_car(Rawps)),
            Isep = ((not (Ef =:= nil orelse Ef =:= [])) andalso
                ((al_nth(1, Ef) > 0) orelse (not al_null(al_nth(2, Ef))))),
            xa_xao_effpoly_param_mask(
                al_cdr(Rawps),
                case Anyp of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Isep end,
                al_cons(Isep, Acc)
            )
    end.

%% Looks up a function's capability mask from XAO module `globs` (` ?xf ` local or ` ?xc ` extern).
xa_xao_fn_cap_mask(Nm, Globs) ->
    Low = string:lowercase(Nm),
    Lh = xa_sb_get((" ?xf " ++ Low), Globs),
    case (not (Lh =:= nil orelse Lh =:= [])) of
        true -> al_cdr(Lh);
        false ->
            Xh = xa_fncap_ext_lookup(Nm, Globs),
            case (Xh =:= nil orelse Xh =:= []) of
                true -> 0;
                false -> al_cdr(Xh)
            end
    end.

%% Returns the arity (`>= 0`) of an unshadowed effectful user/external function symbol, or `-1` if not eligible.
xa_xao_eff_fn_arity(Arg, Shad, Funs, Globs) ->
    case (al_null(is_atom(Arg)) orelse (Arg =:= nil orelse Arg =:= []) orelse (Arg =:= true)) of
        true -> -1;
        false ->
            Nm = al_str(Arg),
            Low = string:lowercase(Nm),
            case (al_truthy(xa_sb_has_p(Nm, Shad)) orelse al_truthy(xa_sb_has_p(Low, Shad))) of
                true -> -1;
                false ->
                    Frec = begin
                        H = xa_sb_get_val(Nm, Funs),
                        case (H =:= nil orelse H =:= []) of
                            true -> xa_sb_get_val(Low, Funs);
                            false -> H
                        end
                    end,
                    case ((Frec =:= nil orelse Frec =:= []) orelse
                        al_null(is_number(al_nth(1, Frec))) orelse
                        (al_nth(1, Frec) < 0)) of
                        true -> -1;
                        false -> case (xa_xao_fn_cap_mask(Nm, Globs) > 0) of
                            true -> al_nth(1, Frec);
                            false -> -1
                        end
                    end
            end
    end.

%% Builds a local eta-lambda `(lambda (__xa_ep0 ...) (fn __xa_ep0 ...))` for an eligible effectful function symbol, else returns `arg`.
xa_xao_eta_wrap_fn(Arg, Shad, Funs, Globs) ->
    Ar = xa_xao_eff_fn_arity(Arg, Shad, Funs, Globs),
    case (Ar >= 0) of
        true ->
            Ps = xa_xao_mk_eta_params(0, Ar, nil),
            [lambda, Ps, al_cons(Arg, Ps)];
        false -> Arg
    end.

%% Wraps any direct effectful function symbol in an effect-typed or effect-polymorphic argument slot with a local eta-lambda so XAO emits `xfn:` instead of `xclo:`.
xa_xao_eta_wrap_call_args(Args, Epmask, Shad, Funs, Globs, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Isep = case (is_list(Epmask) andalso Epmask =/= []) of true -> al_car(Epmask); false -> nil end,
            Na = case al_truthy(Isep) of
                true -> xa_xao_eta_wrap_fn(A, Shad, Funs, Globs);
                false -> A
            end,
            xa_xao_eta_wrap_call_args(
                al_cdr(Args),
                case (is_list(Epmask) andalso Epmask =/= []) of
                    true -> al_cdr(Epmask);
                    false -> nil
                end,
                Shad,
                Funs,
                Globs,
                al_cons(Na, Acc)
            )
    end.

%% Wraps only the leading `npos` positional arguments of an `apply` call (leaving the trailing list argument untouched).
xa_xao_eta_wrap_apply_args(Args, Npos, Epmask, Shad, Funs, Globs, Acc) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Npos =< 0)) of
        true -> xa_rev_prepend(Acc, Args);
        false ->
            A = al_car(Args),
            Isep = case (is_list(Epmask) andalso Epmask =/= []) of true -> al_car(Epmask); false -> nil end,
            Na = case al_truthy(Isep) of
                true -> xa_xao_eta_wrap_fn(A, Shad, Funs, Globs);
                false -> A
            end,
            xa_xao_eta_wrap_apply_args(
                al_cdr(Args),
                (Npos - 1),
                case (is_list(Epmask) andalso Epmask =/= []) of
                    true -> al_cdr(Epmask);
                    false -> nil
                end,
                Shad,
                Funs,
                Globs,
                al_cons(Na, Acc)
            )
    end.

%% Looks up the effect-parameter boolean mask for an unshadowed callee `cname` when `nargs` matches (or is <= arity for `apply`).
xa_xao_callee_eff_mask(Cname, Nargs, IsApply, Shad, Stypes) ->
    Low = string:lowercase(Cname),
    case (al_truthy(xa_sb_has_p(Cname, Shad)) orelse
        al_truthy(xa_sb_has_p(Low, Shad)) orelse
        (Stypes =:= nil orelse Stypes =:= [])) of
        true -> nil;
        false ->
            Gh = xa_sb_get_val((" ?gfn:" ++ Low), Stypes),
            case ((not (Gh =:= nil orelse Gh =:= [])) andalso
                al_truthy(case al_truthy(IsApply) of
                    true -> (Nargs =< xa_list_len(al_car(Gh)));
                    false -> (Nargs =:= xa_list_len(al_car(Gh)))
                end)) of
                true -> xa_xao_effpoly_param_mask(al_car(Gh), nil, nil);
                false -> nil
            end
    end.

%% Explicit-stack AST rewriter eta-wrapping direct effectful function args passed to effect-polymorphic callees in XAO units.
xa_xao_eta_eval(Expr, Shad, Funs, Globs, Stypes, Kstk) ->
    case al_null((is_list(Expr) andalso Expr =/= [])) of
        true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
        false ->
            Hd = al_car(Expr),
            Args = al_cdr(Expr),
            case al_null(is_atom(Hd)) of
                true -> xa_xao_eta_eval(Hd, Shad, Funs, Globs, Stypes, al_cons([0, Shad, nil, Args, nil], Kstk));
                false ->
                    Hn = al_str(Hd),
                    case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                        true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                        false -> case ((Hn =:= "let") orelse (Hn =:= "par-let")) of
                            true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                al_null(al_pairp(al_cdr(Args))) orelse
                                al_null(xa_proper_list_p(al_car(Args)))) of
                                true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                false ->
                                    Bnds = al_car(Args),
                                    Bnames = xa_o2_let_bnd_names(Bnds, nil),
                                    Nshad = xa_sym_set_add_list(Bnames, Shad),
                                    case (Bnds =:= nil orelse Bnds =:= []) of
                                        true ->
                                            xa_xao_eta_eval(
                                                al_car(al_cdr(Args)),
                                                Nshad,
                                                Funs,
                                                Globs,
                                                Stypes,
                                                al_cons([2, Hd, nil, Nshad, nil, al_cdr(al_cdr(Args))], Kstk)
                                            );
                                        false ->
                                            B0 = al_car(Bnds),
                                            case ((is_list(B0) andalso B0 =/= []) andalso al_pairp(al_cdr(B0))) of
                                                true ->
                                                    xa_xao_eta_eval(
                                                        al_nth(1, B0),
                                                        Shad,
                                                        Funs,
                                                        Globs,
                                                        Stypes,
                                                        al_cons([1, Hd, nil, al_car(B0), al_cdr(Bnds), Shad, Nshad, al_cdr(Args), nil], Kstk)
                                                    );
                                                false -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk)
                                            end
                                    end
                            end;
                            false -> case (Hn =:= "let*") of
                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                    al_null(al_pairp(al_cdr(Args))) orelse
                                    al_null(xa_proper_list_p(al_car(Args)))) of
                                    true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                    false ->
                                        Bnds_1 = al_car(Args),
                                        case (Bnds_1 =:= nil orelse Bnds_1 =:= []) of
                                            true ->
                                                xa_xao_eta_eval(
                                                    al_car(al_cdr(Args)),
                                                    Shad,
                                                    Funs,
                                                    Globs,
                                                    Stypes,
                                                    al_cons([2, Hd, nil, Shad, nil, al_cdr(al_cdr(Args))], Kstk)
                                                );
                                            false ->
                                                B0_1 = al_car(Bnds_1),
                                                case ((is_list(B0_1) andalso B0_1 =/= []) andalso al_pairp(al_cdr(B0_1))) of
                                                    true ->
                                                        xa_xao_eta_eval(
                                                            al_nth(1, B0_1),
                                                            Shad,
                                                            Funs,
                                                            Globs,
                                                            Stypes,
                                                            al_cons([1, Hd, nil, al_car(B0_1), al_cdr(Bnds_1), Shad, Shad, al_cdr(Args), true], Kstk)
                                                        );
                                                    false -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk)
                                                end
                                        end
                                end;
                                false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                                    true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse
                                        al_null(al_pairp(al_cdr(Args))) orelse
                                        al_null(al_pairp(al_cdr(al_cdr(Args))))) of
                                        true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                        false ->
                                            Bvars = al_car(Args),
                                            Bnames_1 = case al_truthy(xa_proper_list_p(Bvars)) of
                                                true -> xa_xao_mv_bnd_names(Bvars, nil);
                                                false -> nil
                                            end,
                                            Nshad_1 = xa_sym_set_add_list(Bnames_1, Shad),
                                            xa_xao_eta_eval(
                                                al_nth(1, Args),
                                                Shad,
                                                Funs,
                                                Globs,
                                                Stypes,
                                                al_cons([3, Hd, Bvars, Nshad_1, al_cdr(al_cdr(Args))], Kstk)
                                            )
                                    end;
                                    false -> case (Hn =:= "lambda") of
                                        true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                            true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                            false ->
                                                Lh = xa_parse_lambda_hdr(Args),
                                                Nshad_2 = xa_sym_set_add_list(al_nth(1, Lh), Shad),
                                                Body = al_nth(4, Lh),
                                                Pfx = case al_truthy(al_nth(2, Lh)) of
                                                    true -> [Hd, al_car(Args), '->', al_nth(3, Lh)];
                                                    false -> [Hd, al_car(Args)]
                                                end,
                                                case (Body =:= nil orelse Body =:= []) of
                                                    true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                                    false ->
                                                        xa_xao_eta_eval(
                                                            al_car(Body),
                                                            Nshad_2,
                                                            Funs,
                                                            Globs,
                                                            Stypes,
                                                            al_cons([4, Pfx, Nshad_2, nil, al_cdr(Body)], Kstk)
                                                        )
                                                end
                                        end;
                                        false -> case (Hn =:= "cond") of
                                            true -> case (Args =:= nil orelse Args =:= []) of
                                                true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                                false -> xa_xao_eta_cond_start(Args, Shad, nil, Funs, Globs, Stypes, Kstk)
                                            end;
                                            false -> case (Hn =:= "case") of
                                                true -> case (al_null((is_list(Args) andalso Args =/= [])) orelse al_null(al_pairp(al_cdr(Args)))) of
                                                    true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                                    false -> xa_xao_eta_eval(al_car(Args), Shad, Funs, Globs, Stypes, al_cons([6, Hd, Shad, al_cdr(Args)], Kstk))
                                                end;
                                                false -> Lowhn = string:lowercase(Hn),
                                                Args1 = case (((Lowhn =:= "funcall") orelse (Lowhn =:= "__xa_b_funcall")) andalso
                                                    al_null(xa_sb_has_p(Hn, Shad)) andalso
                                                    al_null(xa_sb_has_p(Lowhn, Shad)) andalso
                                                    (is_list(Args) andalso Args =/= []) andalso
                                                    is_atom(al_car(Args)) andalso
                                                    (not al_null(al_car(Args)))) of
                                                    true -> Callee = al_car(Args),
                                                    Cargs = al_cdr(Args),
                                                    Epmask = xa_xao_callee_eff_mask(al_str(Callee), xa_list_len(Cargs), nil, Shad, Stypes),
                                                    Wcallee = xa_xao_eta_wrap_fn(Callee, Shad, Funs, Globs),
                                                    Wcargs = case (Epmask =:= nil orelse Epmask =:= []) of
                                                        true -> Cargs;
                                                        false -> xa_xao_eta_wrap_call_args(Cargs, Epmask, Shad, Funs, Globs, nil)
                                                    end,
                                                    al_cons(Wcallee, Wcargs);
                                                    false -> case (((Lowhn =:= "apply") orelse (Lowhn =:= "__xa_b_apply")) andalso
                                                        al_null(xa_sb_has_p(Hn, Shad)) andalso
                                                        al_null(xa_sb_has_p(Lowhn, Shad)) andalso
                                                        (is_list(Args) andalso Args =/= []) andalso
                                                        al_pairp(al_cdr(Args)) andalso
                                                        is_atom(al_car(Args)) andalso
                                                        (not al_null(al_car(Args)))) of
                                                        true -> Callee_1 = al_car(Args),
                                                        Cargs_1 = al_cdr(Args),
                                                        Npos = (xa_list_len(Cargs_1) - 1),
                                                        Epmask_1 = case (Npos > 0) of
                                                            true -> xa_xao_callee_eff_mask(al_str(Callee_1), Npos, true, Shad, Stypes);
                                                            false -> nil
                                                        end,
                                                        Wcallee_1 = xa_xao_eta_wrap_fn(Callee_1, Shad, Funs, Globs),
                                                        Wcargs_1 = case (Epmask_1 =:= nil orelse Epmask_1 =:= []) of
                                                            true -> Cargs_1;
                                                            false -> xa_xao_eta_wrap_apply_args(Cargs_1, Npos, Epmask_1, Shad, Funs, Globs, nil)
                                                        end,
                                                        al_cons(Wcallee_1, Wcargs_1);
                                                        false -> Epmask_2 = xa_xao_callee_eff_mask(Hn, xa_list_len(Args), nil, Shad, Stypes),
                                                        case (Epmask_2 =:= nil orelse Epmask_2 =:= []) of
                                                            true -> Args;
                                                            false -> xa_xao_eta_wrap_call_args(Args, Epmask_2, Shad, Funs, Globs, nil)
                                                        end
                                                    end
                                                end,
                                                case (Args1 =:= nil orelse Args1 =:= []) of
                                                    true -> xa_xao_eta_cont(Expr, Funs, Globs, Stypes, Kstk);
                                                    false ->
                                                        xa_xao_eta_eval(
                                                            al_car(Args1),
                                                            Shad,
                                                            Funs,
                                                            Globs,
                                                            Stypes,
                                                            al_cons([0, Shad, [Hd], al_cdr(Args1), true], Kstk)
                                                        )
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

%% Starts rewriting the next `cond` clause in `xa-xao-eta-eval`.
xa_xao_eta_cond_start(Cls, Shad, Done, Funs, Globs, Stypes, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_xao_eta_cont(al_cons('cond', lists:reverse(Done)), Funs, Globs, Stypes, Kstk);
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xa_proper_list_p(Cl))) of
                true ->
                    xa_xao_eta_eval(
                        al_car(Cl),
                        Shad,
                        Funs,
                        Globs,
                        Stypes,
                        al_cons([5, Shad, Done, al_cdr(Cls), nil, al_cdr(Cl)], Kstk)
                    );
                false -> xa_xao_eta_cond_start(al_cdr(Cls), Shad, al_cons(Cl, Done), Funs, Globs, Stypes, Kstk)
            end
    end.

%% Starts rewriting the next `case` clause body while leaving its datum keys untouched.
xa_xao_eta_case_start(Hd, Scrut, Cls, Shad, Done, Funs, Globs, Stypes, Kstk) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> xa_xao_eta_cont([Hd | al_cons(Scrut, lists:reverse(Done))], Funs, Globs, Stypes, Kstk);
        false ->
            Cl = al_car(Cls),
            case ((is_list(Cl) andalso Cl =/= []) andalso al_pairp(al_cdr(Cl))) of
                true ->
                    xa_xao_eta_eval(
                        al_nth(1, Cl),
                        Shad,
                        Funs,
                        Globs,
                        Stypes,
                        al_cons([7, Hd, Scrut, Shad, Done, al_cdr(Cls), al_car(Cl), nil, al_cdr(al_cdr(Cl))], Kstk)
                    );
                false -> xa_xao_eta_case_start(Hd, Scrut, al_cdr(Cls), Shad, al_cons(Cl, Done), Funs, Globs, Stypes, Kstk)
            end
    end.

%% Continuation step for `xa-xao-eta-eval` rebuilding transformed expressions bottom-up.
xa_xao_eta_cont(Val, Funs, Globs, Stypes, Kstk) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> Val;
        false ->
            Fr = al_car(Kstk),
            Rem = al_cdr(Kstk),
            K = al_car(Fr),
            case (K =:= 0) of
                true -> Shad = al_nth(1, Fr),
                Ndone = al_cons(Val, al_nth(2, Fr)),
                Todo = al_nth(3, Fr),
                case (Todo =:= nil orelse Todo =:= []) of
                    true -> xa_xao_eta_cont(lists:reverse(Ndone), Funs, Globs, Stypes, Rem);
                    false ->
                        xa_xao_eta_eval(
                            al_car(Todo),
                            Shad,
                            Funs,
                            Globs,
                            Stypes,
                            al_cons([0, Shad, Ndone, al_cdr(Todo), al_nth(4, Fr)], Rem)
                        )
                end;
                false -> case (K =:= 1) of
                    true -> Hd = al_nth(1, Fr),
                    Bdone = al_cons([al_nth(3, Fr), Val], al_nth(2, Fr)),
                    Btodo = al_nth(4, Fr),
                    Isstar = al_nth(8, Fr),
                    Evalshad = case al_truthy(Isstar) of
                        true -> xa_sym_set_add_list(xa_o2_let_bnd_names([[al_nth(3, Fr), nil]], nil), al_nth(5, Fr));
                        false -> al_nth(5, Fr)
                    end,
                    Nshad = case al_truthy(Isstar) of
                        true -> Evalshad;
                        false -> al_nth(6, Fr)
                    end,
                    Body = al_nth(7, Fr),
                    case (Btodo =:= nil orelse Btodo =:= []) of
                        true ->
                            xa_xao_eta_eval(
                                al_car(Body),
                                Nshad,
                                Funs,
                                Globs,
                                Stypes,
                                al_cons([2, Hd, lists:reverse(Bdone), Nshad, nil, al_cdr(Body)], Rem)
                            );
                        false ->
                            B0 = al_car(Btodo),
                            case ((is_list(B0) andalso B0 =/= []) andalso al_pairp(al_cdr(B0))) of
                                true ->
                                    xa_xao_eta_eval(
                                        al_nth(1, B0),
                                        Evalshad,
                                        Funs,
                                        Globs,
                                        Stypes,
                                        al_cons([1, Hd, Bdone, al_car(B0), al_cdr(Btodo), Evalshad, Nshad, Body, Isstar], Rem)
                                    );
                                false -> xa_xao_eta_cont([Hd | al_cons(lists:reverse(Bdone), Body)], Funs, Globs, Stypes, Rem)
                            end
                    end;
                    false -> case (K =:= 2) of
                        true -> Ndone_1 = al_cons(Val, al_nth(4, Fr)),
                        Todo_1 = al_nth(5, Fr),
                        case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                            true ->
                                xa_xao_eta_cont(
                                    [al_nth(1, Fr) | al_cons(al_nth(2, Fr), lists:reverse(Ndone_1))],
                                    Funs,
                                    Globs,
                                    Stypes,
                                    Rem
                                );
                            false ->
                                xa_xao_eta_eval(
                                    al_car(Todo_1),
                                    al_nth(3, Fr),
                                    Funs,
                                    Globs,
                                    Stypes,
                                    al_cons([2, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ndone_1, al_cdr(Todo_1)], Rem)
                                )
                        end;
                        false -> case (K =:= 3) of
                            true -> Body_1 = al_nth(4, Fr),
                            xa_xao_eta_eval(
                                al_car(Body_1),
                                al_nth(3, Fr),
                                Funs,
                                Globs,
                                Stypes,
                                al_cons([4, [al_nth(1, Fr), al_nth(2, Fr), Val], al_nth(3, Fr), nil, al_cdr(Body_1)], Rem)
                            );
                            false -> case (K =:= 4) of
                                true -> Ndone_2 = al_cons(Val, al_nth(3, Fr)),
                                Todo_2 = al_nth(4, Fr),
                                case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                    true -> xa_xao_eta_cont(xa_append_fast(al_nth(1, Fr), lists:reverse(Ndone_2)), Funs, Globs, Stypes, Rem);
                                    false ->
                                        xa_xao_eta_eval(
                                            al_car(Todo_2),
                                            al_nth(2, Fr),
                                            Funs,
                                            Globs,
                                            Stypes,
                                            al_cons([4, al_nth(1, Fr), al_nth(2, Fr), Ndone_2, al_cdr(Todo_2)], Rem)
                                        )
                                end;
                                false -> case (K =:= 5) of
                                    true -> Ndone_3 = al_cons(Val, al_nth(4, Fr)),
                                    Todo_3 = al_nth(5, Fr),
                                    case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                        true ->
                                            xa_xao_eta_cond_start(
                                                al_nth(3, Fr),
                                                al_nth(1, Fr),
                                                al_cons(lists:reverse(Ndone_3), al_nth(2, Fr)),
                                                Funs,
                                                Globs,
                                                Stypes,
                                                Rem
                                            );
                                        false ->
                                            xa_xao_eta_eval(
                                                al_car(Todo_3),
                                                al_nth(1, Fr),
                                                Funs,
                                                Globs,
                                                Stypes,
                                                al_cons([5, al_nth(1, Fr), al_nth(2, Fr), al_nth(3, Fr), Ndone_3, al_cdr(Todo_3)], Rem)
                                            )
                                    end;
                                    false -> case (K =:= 6) of
                                        true -> xa_xao_eta_case_start(
                                            al_nth(1, Fr),
                                            Val,
                                            al_nth(3, Fr),
                                            al_nth(2, Fr),
                                            nil,
                                            Funs,
                                            Globs,
                                            Stypes,
                                            Rem
                                        );
                                        false -> Ndone_4 = al_cons(Val, al_nth(7, Fr)),
                                        Todo_4 = al_nth(8, Fr),
                                        case (Todo_4 =:= nil orelse Todo_4 =:= []) of
                                            true ->
                                                xa_xao_eta_case_start(
                                                    al_nth(1, Fr),
                                                    al_nth(2, Fr),
                                                    al_nth(5, Fr),
                                                    al_nth(3, Fr),
                                                    al_cons(al_cons(al_nth(6, Fr), lists:reverse(Ndone_4)), al_nth(4, Fr)),
                                                    Funs,
                                                    Globs,
                                                    Stypes,
                                                    Rem
                                                );
                                            false ->
                                                xa_xao_eta_eval(
                                                    al_car(Todo_4),
                                                    al_nth(3, Fr),
                                                    Funs,
                                                    Globs,
                                                    Stypes,
                                                    al_cons([
                                                        7,
                                                        al_nth(1, Fr),
                                                        al_nth(2, Fr),
                                                        al_nth(3, Fr),
                                                        al_nth(4, Fr),
                                                        al_nth(5, Fr),
                                                        al_nth(6, Fr),
                                                        Ndone_4,
                                                        al_cdr(Todo_4)
                                                    ], Rem)
                                                )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Rewrites a list of expressions under lexical shadow set `shad` via `xa-xao-eta-eval`.
xa_xao_eta_expr_list(Exprs, Shad, Funs, Globs, Stypes, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_xao_eta_expr_list(
                al_cdr(Exprs),
                Shad,
                Funs,
                Globs,
                Stypes,
                al_cons(xa_xao_eta_eval(al_car(Exprs), Shad, Funs, Globs, Stypes, nil), Acc)
            )
    end.

%% Applies `xa-xao-eta-expr-list` across every local function body in `names`.
xa_xao_eta_funs_loop(Names, Funs, Globs, Stypes, Nfuns) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Nfuns;
        false ->
            Fn = al_car(Names),
            Frec = xa_sb_get_val(Fn, Funs),
            case ((Frec =:= nil orelse Frec =:= []) orelse al_null(al_nth(3, Frec))) of
                true -> xa_xao_eta_funs_loop(al_cdr(Names), Funs, Globs, Stypes, Nfuns);
                false ->
                    Shad = xa_sym_set_add_list(al_nth(2, Frec), nil),
                    Nbody = xa_xao_eta_expr_list(al_nth(3, Frec), Shad, Funs, Globs, Stypes, nil),
                    Nrec = [al_nth(0, Frec), al_nth(1, Frec), al_nth(2, Frec), Nbody],
                    xa_xao_eta_funs_loop(al_cdr(Names), Funs, Globs, Stypes, xa_sb_put(Fn, Nrec, Nfuns))
            end
    end.

%% Eta-wraps direct effectful function arguments passed to effect-polymorphic callees in an XAO module so cross-unit linking emits `xfn:` instead of `xclo:`.
xa_xao_eta_wrap_effpoly_mod(Mod) ->
    Tt = xa_cmod_typtbl(Mod),
    Stypes = case (Tt =:= nil orelse Tt =:= []) of
        true -> nil;
        false -> al_car(al_cdr(Tt))
    end,
    case (Stypes =:= nil orelse Stypes =:= []) of
        true -> Mod;
        false ->
            Funs = xa_cmod_xcmfuns(Mod),
            Globs = xa_cmod_xcmglobs(Mod),
            Nfuns = xa_xao_eta_funs_loop(xa_cmod_xcmfunord(Mod), Funs, Globs, Stypes, Funs),
            Ntops = xa_xao_eta_expr_list(xa_cmod_xcmtops(Mod), nil, Funs, Globs, Stypes, nil),
            xa_cmod_upd(Mod, ':funs', Nfuns, ':tops', Ntops)
    end.

%% Find a user definition owned by the embedded parser/stdlib, not merely a name sharing its prefix.
xa_xao_std_conflict(Std, Defs) ->
    case (Std =:= nil orelse Std =:= []) of
        true -> nil;
        false ->
            F = al_car(Std),
            case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso is_atom(al_nth(1, F))) of
                true ->
                    Nm = string:lowercase(al_str(al_nth(1, F))),
                    case (al_truthy(xa_prep_std_name_p(Nm)) andalso al_truthy(xa_sb_has_p(Nm, Defs))) of
                        true -> Nm;
                        false -> xa_xao_std_conflict(al_cdr(Std), Defs)
                    end;
                false -> xa_xao_std_conflict(al_cdr(Std), Defs)
            end
    end.

%% Reject private embedded helpers in user units (after struct/data expansion). A unit that carries the complete
%% self-hosted stdlib may supply its xa-std-* names; other compiler modules can still use unrelated xa-std-* names.
xa_xao_chk_reserved_defs(Forms) ->
    case al_null(xa_xao_has_xa_def_p(Forms)) of
        true -> true;
        false ->
            Defs = xa_prep_user_std_defs(Forms, nil),
            Std = xa_std_embedded_forms(),
            Pdef = xa_prep_first_private_def(Forms, xa_prep_std_private_names(Std, nil)),
            Conflict = case (Defs =:= nil orelse Defs =:= []) of
                true -> nil;
                false -> xa_xao_std_conflict(Std, Defs)
            end,
            case al_truthy(Pdef) of
                true -> error(("Reserved internal name: " ++ Pdef));
                false -> case (al_truthy(Conflict) andalso al_truthy(xa_prep_std_missing(Std, Defs))) of
                    true -> error(("Reserved internal name: " ++ Conflict));
                    false -> true
                end
            end
    end.

%% Cheap pre-filter for `xa-xao-chk-reserved-defs`: does any top-level definition name start with `xa-`?
xa_xao_has_xa_def_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            Nm = case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                al_truthy(xa_prep_def_head_p(string:lowercase(al_str(al_car(F)))))) of
                true -> xa_def_hdr_name(al_nth(1, F));
                false -> nil
            end,
            Ns = case (Nm =:= nil orelse Nm =:= []) of
                true -> "";
                false -> string:lowercase(al_str(Nm))
            end,
            case ((al_len(Ns) >= 3) andalso (al_sub(Ns, 0, 3) =:= "xa-")) of
                true -> true;
                false -> xa_xao_has_xa_def_p(al_cdr(Forms))
            end
    end.

%% Validate that every entry of an XAO externs alist is a well-formed `(name . arity|mask-spec)` pair.
xa_xao_chk_extalist(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> error("Malformed XAO externs list");
            false -> E = al_car(Xs),
            case (not (is_list(E) andalso E =/= [])) of
                true -> error("Malformed XAO externs entry");
                false ->
                    K = al_car(E),
                    V = al_cdr(E),
                    Kok = ((is_atom(K) andalso (not (K =:= nil orelse K =:= []))) orelse is_list(K)),
                    Vok = case is_number(V) of
                        true -> true;
                        false -> case ((is_list(V) andalso V =/= []) andalso is_number(al_car(V))) of
                            true -> R = al_cdr(V),
                            (is_number(R) orelse
                                ((is_list(R) andalso R =/= []) andalso is_number(al_car(R)) andalso is_number(al_cdr(R))) orelse
                                ((is_list(R) andalso R =/= []) andalso
                                    is_number(al_car(R)) andalso
                                    al_pairp(al_cdr(R)) andalso
                                    is_number(al_car(al_cdr(R))) andalso
                                    is_number(al_cdr(al_cdr(R)))));
                            false -> nil
                        end
                    end,
                    case (al_truthy(Kok) andalso al_truthy(Vok)) of
                        true -> xa_xao_chk_extalist(al_cdr(Xs));
                        false -> error("Malformed XAO externs entry")
                    end
            end
        end
    end.

%% Validate a linker `(__xa_data_base "name" base)` pin: a nonempty type name and a fixnum base on the ADT tag grid
%% (1000 + 64 * h, 0 <= h < 100000) that `xa-data-alloc-base-loop` could have produced.
xa_xao_dbase_pin_ok_p(M) ->
    case al_pairp(al_cdr(M)) of
        true ->
            case al_pairp(al_cdr(al_cdr(M))) of
                true ->
                    case al_null(al_cdr(al_cdr(al_cdr(M)))) of
                        true ->
                            case is_list(al_nth(1, M)) of
                                true ->
                                    case (al_len(al_nth(1, M)) > 0) of
                                        true ->
                                            case is_number(al_nth(2, M)) of
                                                true ->
                                                    case al_truthy(xa_fixnum_fits(al_nth(2, M))) of
                                                        true ->
                                                            ((al_nth(2, M) >= 1000) andalso
                                                                (al_nth(2, M) < 6401000) andalso
                                                                (al_mod((al_nth(2, M) - 1000), 64) =:= 0));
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

%% Recognizes parameterized `vec` heads (bare, unique `!`, borrowed `&`) whose 3-element form carries a length slot.
xa_xao_t21_vec_head_p(Hs) ->
    ((Hs =:= "vec") orelse (Hs =:= "!vec") orelse (Hs =:= "&vec")).

%% Recognizes the five packed length-indexed vector heads in bare, unique `!`, and borrowed `&` spellings.
xa_xao_t21_lenvec_head_p(Hs) ->
    ((Hs =:= "f64-vec") orelse
        (Hs =:= "i64-vec") orelse
        (Hs =:= "f32-vec") orelse
        (Hs =:= "i32-vec") orelse
        (Hs =:= "u8-vec") orelse
        (Hs =:= "!f64-vec") orelse
        (Hs =:= "!i64-vec") orelse
        (Hs =:= "!f32-vec") orelse
        (Hs =:= "!i32-vec") orelse
        (Hs =:= "!u8-vec") orelse
        (Hs =:= "&f64-vec") orelse
        (Hs =:= "&i64-vec") orelse
        (Hs =:= "&f32-vec") orelse
        (Hs =:= "&i32-vec") orelse
        (Hs =:= "&u8-vec")).

%% Recognizes structural record type heads (bare, unique `!`, borrowed `&`).
xa_xao_t21_rec_head_p(Hs) ->
    ((Hs =:= "record") orelse (Hs =:= "!record") orelse (Hs =:= "&record")).

%% Returns the compound length AST of a direct length-indexed vector type, or nil when atomic or not a vector type.
xa_xao_t21_direct_vlin_len(Ty) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        al_truthy(xa_proper_list_p(Ty)) andalso
        is_atom(al_car(Ty)) andalso
        (not al_null(al_car(Ty)))) of
        true ->
            Hs = string:lowercase(al_str(al_car(Ty))),
            case (al_truthy(xa_xao_t21_vec_head_p(Hs)) andalso
                (xa_list_len(Ty) =:= 3) andalso
                al_pairp(al_nth(2, Ty))) of
                true -> al_nth(2, Ty);
                false -> case (al_truthy(xa_xao_t21_lenvec_head_p(Hs)) andalso
                    (xa_list_len(Ty) =:= 2) andalso
                    al_pairp(al_nth(1, Ty))) of
                    true -> al_nth(1, Ty);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Pushes record field types onto `stk`, rejecting any direct compound vector length in a record field with C9.
xa_xao_t21_rec_fields_push(Items, Stk) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (is_atom(al_car(Items)) andalso
            (not al_null(al_car(Items))) andalso
            (string:lowercase(al_str(al_car(Items))) =:= "&open")) of
            true -> Stk;
            false -> It = al_car(Items),
            Fty = case al_null(((is_list(It) andalso It =/= []) andalso al_pairp(al_cdr(It)))) of
                true -> nil;
                false -> case al_pairp(al_cdr(al_cdr(It))) of
                    true -> al_nth(2, It);
                    false -> al_nth(1, It)
                end
            end,
            Bad = xa_xao_t21_direct_vlin_len(Fty),
            case (not (Bad =:= nil orelse Bad =:= [])) of
                true -> error(("Type error: record field length " ++ (xa_std_format_sexp(Bad) ++ " must be a length variable or a literal")));
                false ->
                    xa_xao_t21_rec_fields_push(
                        al_cdr(Items),
                        case (Fty =:= nil orelse Fty =:= []) of
                            true -> Stk;
                            false -> al_cons(Fty, Stk)
                        end
                    )
            end
        end
    end.

%% Pushes associated-type RHS types of a `(dyn (Trait ...))` spec onto `stk`.
xa_xao_t21_dyn_push(Items, Stk) ->
    case al_null((is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Items)) andalso
            al_truthy(xa_proper_list_p(al_car(Items))) andalso
            (xa_list_len(al_car(Items)) =:= 3) andalso
            is_atom(al_car(al_car(Items))) andalso
            (al_str(al_car(al_car(Items))) =:= "=")) of
            true -> xa_xao_t21_dyn_push(al_cdr(Items), al_cons(al_nth(2, al_car(Items)), Stk));
            false -> xa_xao_t21_dyn_push(al_cdr(Items), Stk)
        end
    end.

%% Validates and reports whether a descriptor string carries an internal `#L:` compound linear length suffix.
xa_xao_t21_desc_str_p(S) ->
    Idx = string_find(S, "#L:", 0),
    case (Idx < 0) of
        true -> nil;
        false ->
            Slot = xa_vlin_desc_parse(al_sub(S, Idx, al_len(S))),
            case (Slot =:= nil orelse Slot =:= []) of
                true -> error("Malformed XAO interface meta item");
                false -> true
            end
    end.

%% Walks a type worklist, re-validating every compound length via `xa-vlin-parse` and returning true if any Wave-T21 length occurs.
xa_xao_t21_types_chk(Stk, Found) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Found;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_list(X) of
                true -> xa_xao_t21_types_chk(
                    Rem,
                    case Found of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_xao_t21_desc_str_p(X)
                    end
                );
                false -> case al_null(case (is_list(X) andalso X =/= []) of true -> xa_proper_list_p(X); false -> nil end) of
                    true -> xa_xao_t21_types_chk(Rem, Found);
                    false -> case al_null((is_atom(al_car(X)) andalso (not al_null(al_car(X))))) of
                        true -> xa_xao_t21_types_chk(xa_append_fast(X, Rem), Found);
                        false -> Hs = string:lowercase(al_str(al_car(X))),
                        case (Hs =:= "quote") of
                            true -> xa_xao_t21_types_chk(Rem, Found);
                            false -> case (al_truthy(xa_xao_t21_vec_head_p(Hs)) andalso (xa_list_len(X) =:= 3)) of
                                true -> case al_pairp(al_nth(2, X)) of
                                    true ->
                                        _V = xa_vlin_parse(al_nth(2, X)),
                                        xa_xao_t21_types_chk(al_cons(al_nth(1, X), Rem), true);
                                    false -> xa_xao_t21_types_chk(al_cons(al_nth(1, X), Rem), Found)
                                end;
                                false -> case (al_truthy(xa_xao_t21_lenvec_head_p(Hs)) andalso (xa_list_len(X) =:= 2)) of
                                    true -> case al_pairp(al_nth(1, X)) of
                                        true ->
                                            _V_1 = xa_vlin_parse(al_nth(1, X)),
                                            xa_xao_t21_types_chk(Rem, true);
                                        false -> xa_xao_t21_types_chk(Rem, Found)
                                    end;
                                    false -> case al_truthy(xa_xao_t21_rec_head_p(Hs)) of
                                        true -> xa_xao_t21_types_chk(xa_xao_t21_rec_fields_push(al_cdr(X), Rem), Found);
                                        false -> case ((Hs =:= "fn") andalso al_pairp(al_cdr(X)) andalso al_pairp(al_cdr(al_cdr(X)))) of
                                            true -> Rem1 = al_cons(al_nth(2, X), Rem),
                                            xa_xao_t21_types_chk(
                                                case al_truthy(xa_proper_list_p(al_nth(1, X))) of
                                                    true -> xa_append_fast(al_nth(1, X), Rem1);
                                                    false -> Rem1
                                                end,
                                                Found
                                            );
                                            false -> case ((Hs =:= "dyn") andalso al_pairp(al_cdr(X)) andalso al_pairp(al_nth(1, X))) of
                                                true -> xa_xao_t21_types_chk(xa_xao_t21_dyn_push(al_cdr(al_nth(1, X)), Rem), Found);
                                                false -> xa_xao_t21_types_chk(xa_append_fast(al_cdr(X), Rem), Found)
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

%% Collects `:where` constraint type arguments from a generic `def` header tail onto `acc`.
xa_xao_t21_where_types(Xs, Acc) ->
    case al_null((is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case (is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":where")) of
            true -> xa_append_fast(al_cdr(Xs), Acc);
            false -> xa_xao_t21_where_types(al_cdr(Xs), Acc)
        end
    end.

%% Collects parameter types, return type, and `:where` constraint types of one `def`/`defun` form onto `acc`.
xa_xao_t21_def_types(F, Acc) ->
    case al_null(((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F))))) of
        true -> Acc;
        false ->
            Hdr = al_nth(1, F),
            A1 = case (is_list(Hdr) andalso Hdr =/= []) of
                true -> xa_xao_t21_where_types(al_cdr(Hdr), Acc);
                false -> Acc
            end,
            A2 = xa_xif_param_raw_types(al_nth(2, F), A1),
            Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(F)))),
            case (al_truthy(al_car(Sig)) andalso (not is_list(al_nth(1, Sig)))) of
                true -> al_cons(al_nth(1, Sig), A2);
                false -> A2
            end
    end.

%% Collects parameter and return types from every method tuple of a `__xa_trait_meta` or `__xa_trait_meta2` record.
xa_xao_t21_tmethods_types(Ms, Acc) ->
    case al_null((is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            M = al_car(Ms),
            xa_xao_t21_tmethods_types(
                al_cdr(Ms),
                case ((is_list(M) andalso M =/= []) andalso al_pairp(al_cdr(M)) andalso al_pairp(al_cdr(al_cdr(M)))) of
                    true -> xa_xif_param_raw_types(al_nth(1, M), al_cons(al_nth(2, M), Acc));
                    false -> Acc
                end
            )
    end.

%% Collects associated-type RHS types from `__xa_impl_meta2` bindings onto `acc`.
xa_xao_t21_binds_types(Bs, Acc) ->
    case al_null((is_list(Bs) andalso Bs =/= [])) of
        true -> Acc;
        false ->
            xa_xao_t21_binds_types(
                al_cdr(Bs),
                case (al_pairp(al_car(Bs)) andalso al_pairp(al_cdr(al_car(Bs)))) of
                    true -> al_cons(al_nth(1, al_car(Bs)), Acc);
                    false -> Acc
                end
            )
    end.

%% Collects descriptor codes from `__xa_data_meta` variant records and raw field types from `rawvars`.
xa_xao_t21_data_types(Vmeta, Rawvars, Acc) ->
    case (is_list(Vmeta) andalso Vmeta =/= []) of
        true -> V = al_car(Vmeta),
        xa_xao_t21_data_types(
            al_cdr(Vmeta),
            Rawvars,
            case ((is_list(V) andalso V =/= []) andalso (xa_list_len(V) >= 4) andalso al_pairp(al_nth(3, V))) of
                true -> xa_append_fast(al_nth(3, V), Acc);
                false -> Acc
            end
        );
        false -> case (is_list(Rawvars) andalso Rawvars =/= []) of
            true -> V_1 = al_car(Rawvars),
            xa_xao_t21_data_types(
                nil,
                al_cdr(Rawvars),
                case ((is_list(V_1) andalso V_1 =/= []) andalso al_pairp(al_cdr(V_1))) of
                    true -> xa_append_fast(al_cdr(V_1), Acc);
                    false -> Acc
                end
            );
            false -> Acc
        end
    end.

%% Collects signature types from a list of `def`/`defun` forms and a template `links` stub table onto `acc`.
xa_xao_t21_defs_links_types(Defs, Links, Acc) ->
    case (is_list(Defs) andalso Defs =/= []) of
        true -> xa_xao_t21_defs_links_types(al_cdr(Defs), Links, xa_xao_t21_def_types(al_car(Defs), Acc));
        false -> case (is_list(Links) andalso Links =/= []) of
            true -> E = al_car(Links),
            xa_xao_t21_defs_links_types(
                nil,
                al_cdr(Links),
                case ((is_list(E) andalso E =/= []) andalso (xa_list_len(E) >= 6) andalso al_pairp(al_nth(5, E))) of
                    true -> xa_xao_t21_def_types(al_nth(5, E), Acc);
                    false -> Acc
                end
            );
            false -> Acc
        end
    end.

%% Extracts the type-position worklist of one XIF1 metadata record `m` (a `__xa_newtype_meta` contributes its base type) for Pillar C validation and `t21` marker checks.
xa_xao_t21_meta_types(M) ->
    Mh = string:lowercase(al_str(al_car(M))),
    Ml = xa_list_len(M),
    case (Mh =:= "__xa_type_meta") of
        true -> A0 = case (Ml >= 5) of
            true -> [al_nth(4, M)];
            false -> nil
        end,
        case ((Ml =:= 6) andalso
            al_pairp(al_nth(5, M)) andalso
            is_atom(al_car(al_nth(5, M))) andalso
            (string:lowercase(al_str(al_car(al_nth(5, M)))) =:= "ctr") andalso
            al_pairp(al_cdr(al_nth(5, M)))) of
            true -> al_cons(al_nth(1, al_nth(5, M)), A0);
            false -> A0
        end;
        false -> case (Mh =:= "__xa_struct_meta") of
            true -> A0_1 = case ((Ml >= 4) andalso al_pairp(al_nth(3, M))) of
                true -> al_nth(3, M);
                false -> nil
            end,
            case ((Ml >= 6) andalso al_pairp(al_nth(5, M))) of
                true -> xa_append_fast(al_nth(5, M), A0_1);
                false -> A0_1
            end;
            false -> case (Mh =:= "__xa_data_meta") of
                true -> xa_xao_t21_data_types(
                    case (Ml >= 4) of
                        true -> al_nth(3, M);
                        false -> nil
                    end,
                    case (Ml >= 7) of
                        true -> al_nth(6, M);
                        false -> nil
                    end,
                    nil
                );
                false -> case ((Mh =:= "__xa_trait_meta") orelse (Mh =:= "__xa_trait_meta2")) of
                    true -> case (Ml >= 5) of
                        true -> xa_xao_t21_tmethods_types(al_nth(4, M), nil);
                        false -> nil
                    end;
                    false -> case (Mh =:= "__xa_impl_meta2") of
                        true -> case (Ml >= 6) of
                            true -> xa_xao_t21_binds_types(al_nth(5, M), nil);
                            false -> nil
                        end;
                        false -> case (Mh =:= "__xa_tgen_meta") of
                            true -> xa_xao_t21_defs_links_types(
                                case (Ml >= 4) of
                                    true -> [al_nth(3, M)];
                                    false -> nil
                                end,
                                case (Ml >= 5) of
                                    true -> al_nth(4, M);
                                    false -> nil
                                end,
                                nil
                            );
                            false -> case (Mh =:= "__xa_pimpl_meta") of
                                true -> xa_xao_t21_defs_links_types(
                                    case (Ml >= 7) of
                                        true -> al_nth(6, M);
                                        false -> nil
                                    end,
                                    case (Ml >= 8) of
                                        true -> al_nth(7, M);
                                        false -> nil
                                    end,
                                    nil
                                );
                                false -> case (Mh =:= "__xa_tdef_meta") of
                                    true -> xa_xao_t21_defs_links_types(
                                        case (Ml >= 5) of
                                            true -> [al_nth(4, M)];
                                            false -> nil
                                        end,
                                        case (Ml >= 6) of
                                            true -> al_nth(5, M);
                                            false -> nil
                                        end,
                                        nil
                                    );
                                    false -> case (Mh =:= "__xa_newtype_meta") of
                                        true -> case (Ml >= 5) of
                                            true -> [al_nth(4, M)];
                                            false -> nil
                                        end;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates any Pillar C compound lengths in metadata form `m` and returns true when `m` requires the `t21` marker.
xa_xao_t21_meta_needs_p(M) ->
    xa_xao_t21_types_chk(xa_xao_t21_meta_types(M), nil).

%% Validates any Pillar C compound lengths in signature stub `st` and returns true when `st` requires the `t21` marker.
xa_xao_t21_stub_needs_p(St) ->
    xa_xao_t21_types_chk(xa_xao_t21_def_types(St, nil), nil).

%% Validates a `(xif-unit <index> <t21-p>)` producer boundary item.
xa_xao_t21_unit_ok_p(It) ->
    (al_pairp(al_cdr(It)) andalso
        al_pairp(al_cdr(al_cdr(It))) andalso
        al_null(al_cdr(al_cdr(al_cdr(It)))) andalso
        is_number(al_nth(1, It)) andalso
        al_null(is_float(al_nth(1, It))) andalso
        (al_nth(1, It) >= 0) andalso
        ((al_nth(2, It) =:= true) orelse al_null(al_nth(2, It)))).

%% Enforces that a Wave-T21 record belongs to a `(xif-unit <id> t)` producer group.
xa_xao_t21_chk_marker(Need, InGrp, GrpId, GrpT21) ->
    case (al_truthy(Need) andalso
        ((InGrp =:= nil orelse InGrp =:= []) orelse (GrpT21 =:= nil orelse GrpT21 =:= []))) of
        true ->
            error(("cross-unit interface of " ++ (case al_truthy(InGrp) of
    true -> GrpId;
    false -> "unknown"
end ++ " uses Wave-T21 records without the t21 marker")));
        false -> true
    end.

%% Validates one `(xif-meta m)` payload and rejects forged `t21` markers inside a `nil`-boundary group.
xa_xao_chk_meta_item_p(It, InGrp, GrpT21) ->
    case al_pairp(al_cdr(It)) of
        true ->
            case al_null(al_cdr(al_cdr(It))) of
                true ->
                    begin
                        M = al_nth(1, It),
                        case (is_list(M) andalso M =/= []) of
                            true ->
                                case is_atom(al_car(M)) of
                                    true ->
                                        begin
                                            Mh = string:lowercase(al_str(al_car(M))),
                                            case (not (al_truthy(InGrp) andalso
                                                (GrpT21 =:= nil orelse GrpT21 =:= []) andalso
                                                (Mh =:= "__xa_xif_feat") andalso
                                                (al_cdr(M) =:= ["t21"]))) of
                                                true ->
                                                    case (Mh =:= "__xa_struct_meta") of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case (Mh =:= "__xa_data_meta") of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case case (Mh =:= "__xa_data_base") of true -> xa_xao_dbase_pin_ok_p(M); false -> nil end of
                                                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                        _ ->
                                                                            case case (Mh =:= "__xa_type_meta") of true -> xa_ta_valid_meta_p(M); false -> nil end of
                                                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                                                _ ->
                                                                                    case case (Mh =:= "__xa_mod_meta") of true -> xa_mod_valid_meta_p(M); false -> nil end of
                                                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                                                        _ ->
                                                                                            case case al_truthy(xa_trmp_trait_meta_head_p(Mh)) of true -> xa_tr_valid_meta_p(M); false -> nil end of
                                                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                                                _ ->
                                                                                                    case case (Mh =:= "__xa_tgen_meta") of true -> xa_tgx_valid_meta_p(M); false -> nil end of
                                                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                                                        _ ->
                                                                                                            case case (Mh =:= "__xa_tgen_none") of true -> xa_tgx_valid_none_p(M); false -> nil end of
                                                                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                                                _ ->
                                                                                                                    case case al_truthy(xa_trxu_meta_p(M)) of true -> xa_trxu_valid_meta_p(M); false -> nil end of
                                                                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                                                        _ ->
                                                                                                                            case case (Mh =:= "__xa_newtype_meta") of true -> xa_nte_valid_meta_p(M); false -> nil end of
                                                                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                                                                _ ->
                                                                                                                                    ((Mh =:= "__xa_xif_feat") andalso
                                                                                                                                        ((al_cdr(M) =:= ["t15"]) orelse (al_cdr(M) =:= ["t18"]) orelse (al_cdr(M) =:= ["t21"])))
                                                                                                                            end
                                                                                                                    end
                                                                                                            end
                                                                                                    end
                                                                                            end
                                                                                    end
                                                                            end
                                                                    end
                                                            end
                                                    end;
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Group-by-group validator for `xa-xao-chk-ifitems`: checks item shapes, grammar, and per-producer `t21` provenance.
xa_xao_chk_ifitems_grp(Xs, InGrp, GrpId, GrpT21, SeenPre) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> error("Malformed XAO interface items");
            false -> It = al_car(Xs),
            case al_truthy(xa_xif_item_kind_p(It, "xif-unit")) of
                true -> case al_null(xa_xao_t21_unit_ok_p(It)) of
                    true -> error("Malformed XAO interface unit item");
                    false -> case al_truthy(SeenPre) of
                        true -> error("Malformed XAO interface items: item before first xif-unit boundary");
                        false -> xa_xao_chk_ifitems_grp(al_cdr(Xs), true, al_str(al_nth(1, It)), (not al_null(al_nth(2, It))), nil)
                    end
                end;
                false -> case al_truthy(xa_xif_item_kind_p(It, "xif-meta")) of
                    true -> case al_truthy(xa_xao_chk_meta_item_p(It, InGrp, GrpT21)) of
                        true ->
                            Neutral = xa_xif_dbase_pin_item_p(It),
                            _T21 = case al_truthy(Neutral) of
                                true -> true;
                                false -> xa_xao_t21_chk_marker(xa_xao_t21_meta_needs_p(al_nth(1, It)), InGrp, GrpId, GrpT21)
                            end,
                            xa_xao_chk_ifitems_grp(
                                al_cdr(Xs),
                                InGrp,
                                GrpId,
                                GrpT21,
                                case (al_truthy(InGrp) orelse al_truthy(Neutral)) of
                                    true -> SeenPre;
                                    false -> true
                                end
                            );
                        false -> error("Malformed XAO interface meta item")
                    end;
                    false -> case al_truthy(xa_xif_item_kind_p(It, "xif-sig")) of
                        true -> case (al_pairp(al_cdr(It)) andalso
                            al_pairp(al_cdr(al_cdr(It))) andalso
                            al_pairp(al_cdr(al_cdr(al_cdr(It)))) andalso
                            al_null(al_cdr(al_cdr(al_cdr(al_cdr(It))))) andalso
                            is_list(al_nth(1, It)) andalso
                            is_number(al_nth(2, It)) andalso
                            al_truthy(begin
                                St = al_nth(3, It),
                                case (is_list(St) andalso St =/= []) of
                                    true ->
                                        case is_atom(al_car(St)) of
                                            true ->
                                                case al_truthy(begin
                                                    Sh = string:lowercase(al_str(al_car(St))),
                                                    ((Sh =:= "def") orelse (Sh =:= "defun"))
                                                end) of
                                                    true ->
                                                        case al_pairp(al_cdr(St)) of
                                                            true ->
                                                                case al_pairp(al_cdr(al_cdr(St))) of
                                                                    true ->
                                                                        begin
                                                                            Hdn = xa_def_hdr_name(al_nth(1, St)),
                                                                            (is_atom(Hdn) andalso (string:lowercase(al_str(Hdn)) =:= string:lowercase(al_nth(1, It))))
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
                            true ->
                                _T21_1 = xa_xao_t21_chk_marker(xa_xao_t21_stub_needs_p(al_nth(3, It)), InGrp, GrpId, GrpT21),
                                xa_xao_chk_ifitems_grp(
                                    al_cdr(Xs),
                                    InGrp,
                                    GrpId,
                                    GrpT21,
                                    case al_truthy(InGrp) of
                                        true -> SeenPre;
                                        false -> true
                                    end
                                );
                            false -> error("Malformed XAO interface sig item")
                        end;
                        false -> case al_truthy(xa_xif_item_kind_p(It, "xif-ustd")) of
                            true -> case (al_pairp(al_cdr(It)) andalso
                                al_null(al_cdr(al_cdr(It))) andalso
                                is_list(al_nth(1, It)) andalso
                                (al_len(al_nth(1, It)) > 0)) of
                                true -> xa_xao_chk_ifitems_grp(al_cdr(Xs), InGrp, GrpId, GrpT21, SeenPre);
                                false -> error("Malformed XAO interface ustd item")
                            end;
                            false -> error("Unknown XAO interface item")
                        end
                    end
                end
            end
        end
    end.

%% Validate that every XAO interface item is a well-formed `(xif-unit ...)`, `(xif-meta ...)`, `(xif-sig ...)`, or `(xif-ustd ...)` tuple.
xa_xao_chk_ifitems(Xs) ->
    xa_xao_chk_ifitems_grp(Xs, nil, nil, nil, nil).

%% Drops `(xif-unit ...)` boundary items after group validation so downstream consumers see one flat item list.
xa_xao_drop_unit_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xa_xif_item_kind_p(al_car(Xs), "xif-unit")) of
            true -> xa_xao_drop_unit_items(al_cdr(Xs), Acc);
            false -> xa_xao_drop_unit_items(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Validate and unpack `(externs-alist [interface-items])`, failing closed on trailing forms or malformed items.
xa_xao_unpack_extforms(Extforms) ->
    case (Extforms =:= nil orelse Extforms =:= []) of
        true -> [nil];
        false -> case (not (is_list(Extforms) andalso Extforms =/= [])) of
            true -> error("Malformed XAO extforms");
            false -> case al_null(al_cdr(Extforms)) of
                true -> _Ok = xa_xao_chk_extalist(al_car(Extforms)),
                [al_car(Extforms)];
                false -> case (al_pairp(al_cdr(Extforms)) andalso al_null(al_cdr(al_cdr(Extforms)))) of
                    true -> _Ok1 = xa_xao_chk_extalist(al_car(Extforms)),
                    RawItems = al_car(al_cdr(Extforms)),
                    _Ok2 = xa_xao_chk_ifitems(RawItems),
                    Items = xa_xao_abi_entry_stale_rebuild(xa_nte_items(RawItems)),
                    _T18 = xa_tref_chk_items_t18(Items, nil, nil),
                    al_cons(al_car(Extforms), Items);
                    false -> error("Malformed XAO extforms: unexpected trailing forms")
                end
            end
        end
    end.

%% Format AArch64 `(tag offset sym)` relocations as `XAO1` text lines.
xa_xao_fmt_rels_a64(Rels, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rels),
            Ln = xa_cat5(al_nth(0, R), " ", al_str(al_nth(1, R)), " ", (xa_xao_esc(al_nth(2, R)) ++ "\n")),
            xa_xao_fmt_rels_a64(al_cdr(Rels), al_cons(Ln, Acc))
    end.

%% Serialize an AArch64 compiled object (with `ARCH aarch64` header) into `XAO1` text format.
xa_xao_format_a64(Objid, Initsym, Tres, Gres, Mres, Cres, Expnames, Mod, UserTextEnd) ->
    A0 = [xa_cat3("XAO1 ", Objid, "\n")],
    A0a = al_cons("ARCH aarch64\n", A0),
    A1 = al_cons(xa_cat3("INIT ", Initsym, "\n"), A0a),
    A2 = al_cons(xa_cat3("TEXT_LEN ", al_str(al_car(Tres)), "\n"), A1),
    A3 = al_cons(xa_cat3("TEXT_HEX ", al_nth(1, Tres), "\n"), A2),
    A4 = xa_xao_fmt_defs("TEXT_DEF", al_nth(2, Tres), A3),
    A5 = xa_xao_fmt_rels_a64(al_nth(3, Tres), A4),
    A6 = al_cons(xa_cat3("GDATA_LEN ", al_str(al_car(Gres)), "\n"), A5),
    A7 = al_cons(xa_cat3("GDATA_HEX ", al_nth(1, Gres), "\n"), A6),
    A8 = xa_xao_fmt_defs("GDATA_DEF", al_nth(2, Gres), A7),
    A8b = al_cons(xa_cat3("MDATA_LEN ", al_str(al_car(Mres)), "\n"), A8),
    A8c = al_cons(xa_cat3("MDATA_HEX ", al_nth(1, Mres), "\n"), A8b),
    A8d = xa_xao_fmt_defs("MDATA_DEF", al_nth(2, Mres), A8c),
    A9 = al_cons(xa_cat3("CDATA_LEN ", al_str(al_car(Cres)), "\n"), A8d),
    A10 = al_cons(xa_cat3("CDATA_HEX ", al_nth(1, Cres), "\n"), A9),
    A11 = xa_xao_fmt_defs("CDATA_DEF", al_nth(2, Cres), A10),
    A12 = xa_xao_fmt_rels("CDATA_REL64", al_nth(3, Cres), A11),
    A13 = xa_xao_fmt_exports(Expnames, Mod, A12),
    A13b = xa_xao_fmt_btbl_funs(xa_cmod_xcmfunord(Mod), Mod, A13),
    A13c = xa_xao_fmt_btbl_lams(xa_cmod_xcmdata(Mod), Mod, A13b),
    A13d = xa_xao_fmt_user_text_end(UserTextEnd, A13c),
    Pubs = xa_shake_collect_pub(xa_cmod_xcmfunord(Mod), xa_cmod_xcmlocals(Mod), nil),
    _Th1 = A13d,
    _Th2 = xa_xao_fmt_uniq_exports(Pubs, xa_cmod_utbl(Mod), _Th1),
    _Th3 = xa_xao_fmt_uniq_checked(Mod, _Th2),
    _Th4 = xa_bor_fmt_xao(Pubs, Mod, _Th3),
    _Th5 = xa_trmp_fmt_cap_gid(Pubs, Mod, Objid, _Th4),
    _Th6 = xa_xao_fmt_cap_checked(Mod, _Th5),
    _Th7 = xa_xao_fmt_glob_flag(Mod, " ?xe ", "EFF_ESCAPE 1\n", _Th6),
    _Th8 = xa_xao_fmt_glob_flag(Mod, " ?xi ", "PURE_IND_CALL 1\n", _Th7),
    _Th9 = al_cons("END\n", _Th8),
    xa_join_rev(_Th9).

%% Extract the declared return counts (including single-value `-> T`) from sibling `xif-sig` interface stubs (expanding
%% `alias-metas` first) so AIR lowering knows extern arities; a stub without `->` records nothing (its count stays unknown).
xa_xao_a64_mv_ret_map(Items, AliasMetas, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case al_truthy(xa_xif_item_kind_p(It, "xif-sig")) of
                true ->
                    Nm = string:lowercase(al_nth(1, It)),
                    Stub0 = al_nth(3, It),
                    Stub = case (AliasMetas =:= nil orelse AliasMetas =:= []) of
                        true -> Stub0;
                        false ->
                            Ex = xa_expand_type_aliases_if([Stub0], AliasMetas),
                            case (is_list(Ex) andalso Ex =/= []) of
                                true -> al_car(Ex);
                                false -> Stub0
                            end
                    end,
                    Sig = xa_split_defun_sig(al_cdr(al_cdr(al_cdr(Stub)))),
                    Rawret = case al_truthy(al_car(Sig)) of
                        true -> al_nth(1, Sig);
                        false -> nil
                    end,
                    Rc = case al_truthy(al_car(Sig)) of
                        true -> xa_air_l_ret_count_from_type(Rawret);
                        false -> 1
                    end,
                    Sname = case (al_pairp(al_cdr(Stub)) andalso is_atom(al_nth(1, Stub))) of
                        true -> string:lowercase(al_str(al_nth(1, Stub)));
                        false -> Nm
                    end,
                    Acc1 = case al_truthy(al_car(Sig)) of
                        true -> xa_sb_put(Nm, Rc, Acc);
                        false -> Acc
                    end,
                    Acc2 = case (al_truthy(al_car(Sig)) andalso (not (Sname =:= Nm))) of
                        true -> xa_sb_put(Sname, Rc, Acc1);
                        false -> Acc1
                    end,
                    xa_xao_a64_mv_ret_map(al_cdr(Items), AliasMetas, Acc2);
                false -> xa_xao_a64_mv_ret_map(al_cdr(Items), AliasMetas, Acc)
            end
    end.

%% Build the extern `(arity retcnt capmask)` signature table consumed by AIR lowering. An extern without a declared
%% return count (an untyped sibling whose inferred `values` arity is not exported) is dynamic (-1): its callers receive
%% through the MV marker exactly as for `funcall`, so a cross-unit `bind` sees every value a whole-program build does.
xa_xao_a64_ext_sigs_loop(Extlist, LocalSet, MvRetMap, Acc) ->
    case (Extlist =:= nil orelse Extlist =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Extlist),
            Sym = al_car(Ent),
            Raw = al_cdr(Ent),
            Ar = case (is_list(Raw) andalso Raw =/= []) of
                true -> al_car(Raw);
                false -> Raw
            end,
            Rest = case (is_list(Raw) andalso Raw =/= []) of
                true -> al_cdr(Raw);
                false -> 0
            end,
            Crest = case (is_list(Rest) andalso Rest =/= []) of
                true -> al_cdr(Rest);
                false -> 0
            end,
            Cmask0 = case (is_list(Crest) andalso Crest =/= []) of
                true -> al_car(Crest);
                false -> Crest
            end,
            Cmask = case is_number(Cmask0) of
                true -> Cmask0;
                false -> 0
            end,
            Nm = xa_xao_ext_name(Sym),
            case (not al_null(xa_sb_get(Nm, LocalSet))) of
                true -> xa_xao_a64_ext_sigs_loop(al_cdr(Extlist), LocalSet, MvRetMap, Acc);
                false ->
                    Mvh = xa_sb_get(Nm, MvRetMap),
                    Rc = case (Mvh =:= nil orelse Mvh =:= []) of
                        true -> -1;
                        false -> al_cdr(Mvh)
                    end,
                    xa_xao_a64_ext_sigs_loop(al_cdr(Extlist), LocalSet, MvRetMap, xa_sb_put(Nm, [Ar, Rc, Cmask], Acc))
            end
    end.

%% Map external sibling function names to their cross-object `xfn:<name>` and `xclo:<name>` labels.
xa_xao_a64_ext_lbls_loop(Extlist, LocalSet, Acc) ->
    case (Extlist =:= nil orelse Extlist =:= []) of
        true -> Acc;
        false ->
            Ent = al_car(Extlist),
            Sym = al_car(Ent),
            Raw = al_cdr(Ent),
            Ar = case (is_list(Raw) andalso Raw =/= []) of
                true -> al_car(Raw);
                false -> Raw
            end,
            Nm = xa_xao_ext_name(Sym),
            case (not al_null(xa_sb_get(Nm, LocalSet))) of
                true -> xa_xao_a64_ext_lbls_loop(al_cdr(Extlist), LocalSet, Acc);
                false ->
                    xa_xao_a64_ext_lbls_loop(
                        al_cdr(Extlist),
                        LocalSet,
                        xa_sb_put(Nm, [("xfn:" ++ Nm), ("xclo:" ++ Nm), Ar], Acc)
                    )
            end
    end.

%% Overlay local module function labels on top of the extern label map so local definitions shadow externs.
% -spec xa_xao_a64_overlay_map(list(Tk), #{Tk => Tv}, #{Tk => Tv}) -> #{Tk => Tv}.
xa_xao_a64_overlay_map(Keys, Src, Dst) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Dst;
        false ->
            K = al_car(Keys),
            H = xa_sb_get(K, Src),
            xa_xao_a64_overlay_map(
                al_cdr(Keys),
                Src,
                case (H =:= nil orelse H =:= []) of
                    true -> Dst;
                    false -> xa_sb_put(K, al_cdr(H), Dst)
                end
            )
    end.

%% Emit AArch64 branch trampolines for the five runtime-to-stdlib hooks when building the stdlib object.
xa_xao_opt_hooks_a64(LocalSet, Force) ->
    case (not (al_truthy(Force) orelse (not al_null(xa_sb_get("xa-std-parse-lisp", LocalSet))))) of
        true -> nil;
        false ->
            [
                [lbl, "xfn___xa_parse_lisp"],
                [b, "xfn:xa-std-parse-lisp"],
                [lbl, "xfn___xa_format_sexp"],
                [b, "xfn:xa-std-format-sexp"],
                [lbl, "xfn___xa_format_program"],
                [b, "xfn:xa-std-format-program"],
                [lbl, "xfn___xa_sort_keys"],
                [b, "xfn:xa-std-sort-keys"],
                [lbl, "xfn___xa_f64_parse"],
                [b, "xfn:xa-std-f64-parse"]
            ]
    end.

%% Compile AArch64 XAO functions sequentially for verified builds or below 32 functions, else via 8-way `pmap-vec`.
% local
xa_air_xao_a64_compile_par(Funcs, ModData, FnLblMap, DataMap, Cmod, CheckP) ->
    case (al_truthy(CheckP) orelse (xa_list_len(Funcs) < 32)) of
        true -> xa_be_a64_compile_mod_loop_opts(Funcs, FnLblMap, DataMap, Cmod, nil, CheckP, nil);
        false ->
            Cmodp = case (ModData =:= nil orelse ModData =:= []) of
                true -> Cmod;
                false -> xa_air_preintern_data_loop(ModData, Cmod)
            end,
            xa_be_a64_compile_mod_par(Funcs, FnLblMap, DataMap, Cmodp, nil, CheckP)
    end.

%% Compile one AArch64 incremental module through AIR lowering and AArch64 codegen into `XAO1` or `XAO7`.
% !caps: (!jit !io !try)
xa_compile_xao_a64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, Xao7P, XmeP) ->
    Ifm = xa_xif_pick_item_metas(Ifitems, nil),
    Unit = xa_nt_unit(Forms0, XmeP),
    Mforms = xa_expand_program_if(al_car(Unit), Ifm),
    Privmap = xa_mod_unit_privmap(al_car(Unit), Ifm, al_cdr(Unit)),
    _Pchk = xa_check_pure_syntax(Mforms),
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = case (Objid =:= "std_") of
        true -> nil;
        false -> xa_cli_strict_types_p()
    end,
    O2 = xa_cli_o2_p(),
    Mod0a = xa_cmod_new(),
    Cflags = case (al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cflags_with_tc(nil, NoTc, StrictTc);
        false -> nil
    end,
    Mod0b = case (al_truthy(O2) orelse al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cmod_upd(Mod0a, ':o2', [O2, nil, nil, Cflags]);
        false -> Mod0a
    end,
    Mod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(
            xa_xao_cmod_fp_contract(xa_cmod_upd(Mod0b, ':objpfx', Objid)),
            xa_be_a64_cli_lse_p()
        ),
        xa_be_a64_cli_dotprod_p()
    ),
    Mod0e = xa_xao_seed_externs(Extalist, Mod0),
    Mod1a = xa_xif_scan_unit(Mforms, Objid, xa_tgx_ext_items(Ifitems), Ifm, Privmap, Mod0e),
    _Ffi = xa_ffi_validate_mod(Mod1a),
    GenRefs = xa_xao_gen_std_refs(xa_cmod_xcmfuns(Mod1a)),
    Mod1 = xa_rstl_lower_cmod(xa_xao_seed_gen_refs(GenRefs, Mod1a)),
    Mod1u = xa_check_unique_mod(xa_check_fn_caps_mod(Mod1, nil)),
    Mod1s0 = xa_shake_mod(xa_trm_keep_impls(Mod1u), nil),
    Mod1s = case (xa_cmod_xcmfunord(Mod1s0) =:= xa_cmod_xcmfunord(Mod1u)) of
        true -> Mod1s0;
        false -> xa_check_fn_caps_mod(Mod1s0, nil)
    end,
    Mod1f = xa_infer_fixparams(Mod1s),
    Mres0 = case al_truthy(O2) of
        true -> xa_o2_mres_build(xa_cmod_xcmfunord(Mod1f), xa_cmod_xcmfuns(Mod1f), nil);
        false -> nil
    end,
    Mod1ty0 = case al_truthy(O2) of
        true -> xa_air_prep_cmod_canon_tail(Mod1f, Mres0, true);
        false -> xa_infer_types_mod(Mod1f)
    end,
    Mod1ty = xa_xao_eta_wrap_effpoly_mod(Mod1ty0),
    LocalSet = xa_build_name_set(xa_cmod_xcmfunord(Mod1ty), nil),
    Extalist1 = xa_xao_gen_ref_externs(GenRefs, LocalSet, Extalist),
    AliasMetas = xa_append_fast(Ifm, xa_ta_own_metas(Mforms, Ifm)),
    MvRetMap = xa_xao_a64_mv_ret_map(xa_tgx_ext_items(Ifitems), AliasMetas, #{}),
    ExtSigs = xa_xao_a64_ext_sigs_loop(Extalist1, LocalSet, MvRetMap, #{}),
    FnLblMapExt = xa_xao_a64_ext_lbls_loop(Extalist1, LocalSet, #{}),
    TopFn = xa_air_pick_top_fn_pfx(xa_cmod_xcmfuns(Mod1ty), FnLblMapExt, ("xa_top_" ++ Objid), 0),
    Lr = xa_air_l_lower_mod_cmod_opts(Mod1ty, TopFn, [("xao_" ++ Objid), true, ExtSigs]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    ModData = xa_air_mod_data(Hmod),
    FnLblMapLoc = xa_air_build_fn_lbl_map(Mod1ty, TopFn),
    FnLblMap0 = xa_xao_a64_overlay_map(maps:keys(FnLblMapLoc), FnLblMapLoc, FnLblMapExt),
    DataMap = xa_be_a64_build_data_map_loop(ModData, #{}),
    Lmod = xa_air_opt_compile_hmod(nil, Hmod),
    VerifyIr = xa_cli_verify_ir_p(),
    _Verify = case al_truthy(VerifyIr) of
        true -> xa_air_m4b_require_verified(xa_air_verify_mod_ext_opts(Lmod, nil, ExtSigs));
        false -> true
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_pfx_loop(Lfuncs, FnLblMap0, Objid, 0),
    LamDacc = xa_air_emit_lam_clos_loop(Lfuncs, FnLblMap, TopFn, xa_cmod_xcmfuns(Mod1ty), xa_cmod_xcmdata(Mod1ty)),
    Cmod0b = xa_be_a64_cmod_set_data(Mod1ty, LamDacc),
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0b), nil, nil),
    URes = xa_air_xao_a64_compile_par(al_car(FSp), ModData, FnLblMap, DataMap, Cmod0b, VerifyIr),
    UPl = case al_truthy(xa_air_err_p(URes)) of
        true -> error(al_cdr(URes));
        false -> al_cdr(URes)
    end,
    UIrs = al_nth(0, UPl),
    Cmod0c1 = xa_be_a64_cmod_reset_code(al_nth(1, UPl)),
    TRes = case al_null(al_cdr(FSp)) of
        true -> xa_air_ok([nil, Cmod0c1]);
        false -> xa_air_xao_a64_compile_par(al_cdr(FSp), ModData, FnLblMap, DataMap, Cmod0c1, VerifyIr)
    end,
    TPl = case al_truthy(xa_air_err_p(TRes)) of
        true -> error(al_cdr(TRes));
        false -> al_cdr(TRes)
    end,
    TIrs = al_nth(0, TPl),
    Cmod0c = xa_be_a64_cmod_reset_code(al_nth(1, TPl)),
    HookIr = xa_xao_opt_hooks_a64(LocalSet, Forcehooks),
    Initlbl = ("xa_init_" ++ Objid),
    Ipr = xa_be_a64_init_program_ir_as(Initlbl, true, Cmod0c, TopFn, FnLblMap),
    Mod5 = al_car(Ipr),
    InitIr = al_cdr(Ipr),
    BtEndLbl = (Objid ++ "xbt_end"),
    CodeForms = lists:reverse(xa_rev_prepend(
    InitIr,
    xa_rev_prepend(
        HookIr,
        xa_be_a64_flatten_irs(TIrs, al_cons([lbl, BtEndLbl], xa_be_a64_flatten_irs(UIrs, nil)))
    )
)),
    Tres0 = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_text_xao_bin(CodeForms);
        false -> xa_be_a64_enc_text_xao(CodeForms)
    end,
    UtePr = xa_xao_extract_user_text_end(al_nth(2, Tres0), BtEndLbl, nil),
    UserTextEnd = al_car(UtePr),
    Tres = [al_nth(0, Tres0), al_nth(1, Tres0), al_cdr(UtePr), al_nth(3, Tres0)],
    G2 = xa_emit_data_bigslots(lists:reverse(xa_cmod_xcmbigord(Mod5)), Mod5, nil),
    G3 = xa_emit_data_quoslots(lists:reverse(xa_cmod_xcmquos(Mod5)), Mod5, G2),
    G4 = xa_emit_data_symslots(lists:reverse(xa_cmod_xcmsymord(Mod5)), Mod5, G3),
    Ga = xa_be_a64_x86data_to_a64_loop(lists:reverse(G4), nil),
    Gres = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_data_xao_bin(Ga);
        false -> xa_be_a64_enc_data_xao(Ga)
    end,
    M1 = xa_emit_data_globs(lists:reverse(xa_cmod_xcmglobord(Mod5)), Mod5, nil),
    Ma = xa_be_a64_x86data_to_a64_loop(lists:reverse(M1), nil),
    Mres = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_data_xao_bin(Ma);
        false -> xa_be_a64_enc_data_xao(Ma)
    end,
    C1 = xa_emit_data_symstrs(lists:reverse(xa_cmod_xcmsymord(Mod5)), Mod5, nil),
    C2 = xa_emit_data_bigstrs(lists:reverse(xa_cmod_xcmbigord(Mod5)), Mod5, C1),
    C3 = xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Mod5)), Mod5, C2),
    C4 = xa_rev_prepend(lists:reverse(xa_cmod_xcmdata(Mod5)), C3),
    C5 = xa_emit_data_fnclos(xa_cmod_xcmfunord(Mod5), Mod5, C4),
    Ca = xa_be_a64_x86data_to_a64_loop(lists:reverse(C5), nil),
    Cres = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_data_xao_bin(Ca);
        false -> xa_be_a64_enc_data_xao(Ca)
    end,
    Expnames = xa_export_names_for(Mod5),
    xa_xao_abi_desc_emit(
        Mod5,
        Lmod,
        Xao7P,
        case al_truthy(Xao7P) of
            true -> xa_xao7_format(Objid, Initlbl, nil, Tres, Gres, Mres, Cres, Expnames, Mod5, true, UserTextEnd);
            false -> xa_xao_format_a64(Objid, Initlbl, Tres, Gres, Mres, Cres, Expnames, Mod5, UserTextEnd)
        end
    ).

%% Compile one AArch64 module into `XAO1` text format.
% !caps: (!jit !io !try)
xa_compile_xao_a64_core(Forms0, Objid, Extalist, Forcehooks, Ifitems) ->
    xa_compile_xao_a64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, nil, nil).

%% Compile one AArch64 module into `XAO7` binary format.
% !caps: (!jit !io !try)
xa_compile_xao7_a64_core(Forms0, Objid, Extalist, Forcehooks, Ifitems) ->
    xa_compile_xao_a64_core_fmt(Forms0, Objid, Extalist, Forcehooks, Ifitems, true, nil).

%% Compile the AIR-based AArch64 runtime (with trampolines and JIT symtab) into `_runtime` `XAO1` or `XAO7`.
% !caps: (!io !try)
xa_compile_rt_xao_a64_fmt(Xao7P) ->
    RtPr = xa_air_rt_full_mod_and_lbl_map("aarch64"),
    RtMod = al_car(RtPr),
    RtFnLblMap = al_cdr(RtPr),
    Cmod0 = xa_be_a64_cmod_with_dotprod(
        xa_be_a64_cmod_with_lse(xa_cmod_upd(xa_cmod_new(), ':objpfx', "_rt_"), xa_be_a64_cli_lse_p()),
        xa_be_a64_cli_dotprod_p()
    ),
    RtRes = xa_be_a64_compile_mod_par_opts(RtMod, RtFnLblMap, Cmod0, nil, true, nil, nil),
    RtPl = case al_truthy(xa_air_err_p(RtRes)) of
        true -> error(al_cdr(RtRes));
        false -> al_cdr(RtRes)
    end,
    RtIrs = al_nth(0, RtPl),
    Cmod1 = xa_be_a64_cmod_reset_code(al_nth(1, RtPl)),
    RtCode = lists:reverse(xa_be_a64_flatten_irs(RtIrs, xa_rev_prepend(xa_be_a64_trampoline_ir(), nil))),
    BcloRefs = maps:keys(xa_air_rt_bclo_table()),
    ExtraC = xa_be_a64_x86data_to_a64_loop(
        lists:reverse(xa_rev_prepend(
            lists:reverse(xa_cmod_xcmdata(Cmod1)),
            xa_emit_data_strs(lists:reverse(xa_cmod_xcmstrord(Cmod1)), Cmod1, nil)
        )),
        nil
    ),
    RtData0 = xa_append_fast(xa_be_a64_rt_data_for_opts(BcloRefs, nil), ExtraC),
    DefLbls = begin
        _Th1 = xa_sb_put("xa_bss_base", true, #{}),
        _Th2 = xa_be_a64_collect_lbls_into(RtCode, _Th1),
        xa_be_a64_collect_lbls_into(RtData0, _Th2)
    end,
    JitSyms = xa_air_rt_filter_defined_syms(xa_air_rt_jit_syms_from(RtFnLblMap), DefLbls, nil),
    RtData = xa_append_fast(xa_be_a64_rt_data_for_opts(BcloRefs, JitSyms), ExtraC),
    Tres = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_text_xao_bin(RtCode);
        false -> xa_be_a64_enc_text_xao(RtCode)
    end,
    Gres = [0, "", nil, nil],
    Mres = [0, "", nil, nil],
    Cres = case al_truthy(Xao7P) of
        true -> xa_be_a64_enc_data_xao_bin(RtData);
        false -> xa_be_a64_enc_data_xao(RtData)
    end,
    case al_truthy(Xao7P) of
        true -> xa_xao7_format("_runtime", nil, true, Tres, Gres, Mres, Cres, nil, xa_cmod_new(), true, 0);
        false -> xa_xao_format_a64("_runtime", "NONE", Tres, Gres, Mres, Cres, nil, xa_cmod_new(), 0)
    end.

%% Compile the AArch64 runtime into `XAO1` text format.
% !caps: (!io !try)
xa_compile_rt_xao_a64() ->
    xa_compile_rt_xao_a64_fmt(nil).

%% Compile the AArch64 runtime into `XAO7` binary format.
% !caps: (!io !try)
xa_compile_rt_xao7_a64() ->
    xa_compile_rt_xao_a64_fmt(true).

%% Compile the embedded standard library for AArch64 into a `std_` `XAO1` object.
% !caps: (!jit !io !try)
xa_compile_stdlib_xao_a64() ->
    xa_compile_xao_a64_core(xa_std_embedded_forms(), "std_", nil, true, nil).

%% Compile the embedded standard library for AArch64 into a `std_` `XAO7` object.
% !caps: (!jit !io !try)
xa_compile_stdlib_xao7_a64() ->
    xa_compile_xao7_a64_core(xa_std_embedded_forms(), "std_", nil, true, nil).

%% Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO1` object.
% !caps: (!jit !io !try)
xa_compile_xao_a64(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao_a64_core(Forms, Objid, al_car(U), nil, al_cdr(U)).

%% Public entrypoint compiling user forms and optional extern/interface metadata into an AArch64 `XAO7` object.
% !caps: (!jit !io !try)
xa_compile_xao7_a64(Forms, Objid, Extforms) ->
    U = xa_xao_unpack_extforms(Extforms),
    xa_compile_xao7_a64_core(Forms, Objid, al_car(U), nil, al_cdr(U)).

%% `--fp-contract=fast|off` value after the compiler's `--` delimiter, "fast" or "off", or nil when absent (also in
%% Stage-0, where sys-argv is unavailable).
% !caps: (!io !try)
xa_cli_fp_contract() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_cli_fp_contract_loop(xa_obj_cli_after_dd(al_cdr(al_at(R, 1))), nil);
        false -> nil
    end.

%% Last `--fp-contract=` value among the delimited driver flags `av`, or `v`.
xa_cli_fp_contract_loop(Av, V) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> V;
        false -> case (al_car(Av) =:= "--fp-contract=fast") of
            true -> xa_cli_fp_contract_loop(al_cdr(Av), "fast");
            false -> case (al_car(Av) =:= "--fp-contract=off") of
                true -> xa_cli_fp_contract_loop(al_cdr(Av), "off");
                false -> xa_cli_fp_contract_loop(al_cdr(Av), V)
            end
        end
    end.

%% Cache-key and cmod record component of the float-contraction mode: "" for the default (off), so every existing key
%% and object stays byte-identical, else `fp-contract=fast` (alien-link adds the same text as its `+fp-contract=fast`
%% build-mode suffix, which keys the XAO cache).
xa_xao_fp_contract_key(Mode) ->
    case (Mode =:= "fast") of
        true -> "fp-contract=fast";
        false -> ""
    end.

%% Apply explicit float-contraction mode (`"fast"` or `"off"`, nil falls back to `xa-cli-fp-contract`) to `cmod`.
% !caps: (!io !try)
xa_xao_cmod_fp_contract_mode(Cmod, Mode) ->
    Eff = case is_list(Mode) of
        true -> Mode;
        false -> xa_cli_fp_contract()
    end,
    K = xa_xao_fp_contract_key(Eff),
    case (K =:= "") of
        true -> Cmod;
        false -> xa_cmod_set_cflags(Cmod, xa_xao_cflags_put11(xa_cmod_cflags(Cmod), 0, K, nil))
    end.

%% XAO unit module `cmod` carrying the `--fp-contract` key as slot 11 of its compiler flags (read back by
%% xa-cmod-fp-contract-key); the default (off) returns `cmod` itself, so every object stays byte-identical.
% !caps: (!io !try)
xa_xao_cmod_fp_contract(Cmod) ->
    xa_xao_cmod_fp_contract_mode(Cmod, nil).

%% Compiler flags `cf` padded with nil to 11 slots, then `k` as slot 11 (any later slots are dropped).
xa_xao_cflags_put11(Cf, I, K, Acc) ->
    case (I =:= 11) of
        true -> lists:reverse(al_cons(K, Acc));
        false ->
            xa_xao_cflags_put11(
                case (is_list(Cf) andalso Cf =/= []) of
                    true -> al_cdr(Cf);
                    false -> nil
                end,
                al_wrap((I + 1)),
                K,
                al_cons(case (is_list(Cf) andalso Cf =/= []) of
                    true -> al_car(Cf);
                    false -> nil
                end, Acc)
            )
    end.

%% Float-contraction key a module was compiled under: `fp-contract=fast`, or "" for the default (off).
xa_cmod_fp_contract_key(Cmod) ->
    K = xa_nth_safe(11, xa_cmod_cflags(Cmod)),
    case is_list(K) of
        true -> K;
        false -> ""
    end.

%% Formatted XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) extended with the `(abi-desc ...)` records of the
%% finalized guard-eliding workers of `lmod`, through B's xa-air-dual-abi-desc; returns `obj` itself while none exist.
xa_xao_abi_desc_emit(Cmod, Lmod, Xao7P, Obj) ->
    xa_air_dual_abi_desc(Cmod, Lmod, Xao7P, Obj).

%% Interface items an XAO unit compiles against, after C's stale-record check (src/xa_comp_mod_iface.aln) drops every
%% XIF1 `abi-entry` record that went stale, so the importer is rebuilt once with the record disabled; the stub keeps all.
xa_xao_abi_entry_stale_rebuild(Items) ->
    xa_xif_abi_entry_stale_items(Items).

%% Verify that `s` is a valid 64-character lowercase hexadecimal digest.
xa_mc_hex64_loop(S, I) ->
    case (I >= 64) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 48) andalso (C =< 57)) orelse ((C >= 97) andalso (C =< 102))) of
                true -> xa_mc_hex64_loop(S, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% Return true when `s` is a 64-char lowercase hex string (verified compiler fingerprint).
xa_mc_valid_fp_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) =:= 64) of true -> xa_mc_hex64_loop(S, 0); false -> nil end;
        false -> nil
    end.

%% Verify that `mc-dir` is a private, searchable mode-0700 non-symlink directory.
% !caps: (!fs-ro !try)
xa_mc_dir_safe_p(McDir) ->
    R = al_try(fun() -> St = sys_lstat(McDir),
    case (is_list(St) andalso St =/= []) of
        true ->
            case al_truthy(al_nth(3, St)) of
                true ->
                    (((al_nth(2, St) band 4095) =:= 448) andalso al_pairp(sys_lstat((McDir ++ "/."))));
                false -> nil
            end;
        false -> nil
    end end),
    ((al_at(R, 0) =:= ok) andalso (not al_null(al_at(R, 1)))).

%% Read a random kernel UUID for unpredictable private temp filenames, or nil if unavailable.
% !caps: (!fs-ro !try)
xa_mc_rand_uuid() ->
    R = al_try(fun() -> read_file("/proc/sys/kernel/random/uuid") end),
    case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)) andalso (al_len(al_at(R, 1)) >= 36)) of
        true -> al_sub(al_at(R, 1), 0, 36);
        false -> nil
    end.

%% Read and verify a private 0600 `ALNMC2` cache entry bound to `key`; returns `(hit . forms)` or nil.
% !caps: (!fs-ro !try)
xa_modcache_read(Path, Key) ->
    Sr = al_try(fun() -> sys_lstat(Path) end),
    case (not ((al_at(Sr, 0) =:= ok) andalso
        al_pairp(al_at(Sr, 1)) andalso
        (al_nth(2, al_at(Sr, 1)) =:= 33152) andalso
        (al_car(al_at(Sr, 1)) =< 33554432))) of
        true -> nil;
        false ->
            R = al_try(fun() -> read_file(Path) end),
            case (not ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)))) of
                true -> nil;
                false ->
                    Raw = al_at(R, 1),
                    N = al_len(Raw),
                    case ((N < 74) orelse (not (al_sub(Raw, 0, 7) =:= "ALNMC2\n")) orelse (not (al_at(Raw, 71) =:= 10))) of
                        true -> nil;
                        false ->
                            Csum = al_sub(Raw, 7, 71),
                            Payload = al_sub(Raw, 72, N),
                            Want = xa_xif_sha256_hex(("ALNMC2-SUM\n" ++ (Key ++ ("\n" ++ Payload)))),
                            case (not (Want =:= Csum)) of
                                true -> nil;
                                false ->
                                    Pr = xa_std_parse_lisp_try(Payload),
                                    case ((al_at(Pr, 0) =:= ok) andalso al_pairp(al_at(Pr, 1)) andalso al_null(al_cdr(al_at(Pr, 1)))) of
                                        true -> al_cons(hit, al_car(al_at(Pr, 1)));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Atomically write a key-bound mode-0600 `ALNMC2` cache entry via random UUID temp inside private `mc-dir`.
% !caps: (!fs !exec !try)
xa_modcache_write(McDir, Path, Key, Payload) ->
    Id = xa_mc_rand_uuid(),
    case (Id =:= nil orelse Id =:= []) of
        true -> nil;
        false ->
            Csum = xa_xif_sha256_hex(("ALNMC2-SUM\n" ++ (Key ++ ("\n" ++ Payload)))),
            Body = ("ALNMC2\n" ++ (Csum ++ ("\n" ++ Payload))),
            Tmp = (McDir ++ ("/.tmp." ++ (Id ++ ".mc2"))),
            Wr = al_try(fun() -> R = sys_exec(
        ["/bin/sh", "-c", "umask 077; cat > \"$1\" && mv -f -- \"$1\" \"$2\"", "_", Tmp, Path],
        Body
    ),
    (al_car(R) =:= 0) end),
            case ((al_at(Wr, 0) =:= ok) andalso al_truthy(al_at(Wr, 1))) of
                true -> true;
                false ->
                    al_try(fun() -> sys_unlink(Tmp) end),
                    nil
            end
    end.

%% Scan a vector's elements onto the explicit non-finite `f64` check worklist.
% local
xa_mc_push_vec(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xa_mc_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Return true if `stk` contains any non-finite `f64` (`+Inf`, `-Inf`, `NaN`) that `xa-std-format-sexp` cannot round-trip.
% local
xa_mc_nonfinite_f64_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_float(X) of
                true -> case ((X - X) == 0.0) of
                    true -> xa_mc_nonfinite_f64_p(Rem);
                    false -> true
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_mc_nonfinite_f64_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_mc_nonfinite_f64_p(xa_mc_push_vec(X, 0, al_len(X), Rem));
                        false -> xa_mc_nonfinite_f64_p(Rem)
                    end
                end
            end
    end.

%% Read parsed forms for one file `fpath`, using the SHA-256 content-addressed cache under `mc-dir`.
% !caps: (!fs !exec !try)
xa_modcache_read_forms_file(McDir, CompFp, Fpath) ->
    Raw = read_file(Fpath),
    SrcH = xa_xif_sha256_hex(Raw),
    Key = xa_xif_sha256_hex(("ALNMC2-FORMS\n" ++ (CompFp ++ ("\n" ++ (al_str(al_len(Raw)) ++ ("\n" ++ SrcH)))))),
    Cpath = (McDir ++ ("/pf_" ++ (Key ++ ".mc2"))),
    Hit = xa_modcache_read(Cpath, Key),
    case ((is_list(Hit) andalso Hit =/= []) andalso (al_car(Hit) =:= hit)) of
        true -> al_cdr(Hit);
        false ->
            Forms = xa_std_parse_lisp(Raw),
            case al_null(xa_mc_nonfinite_f64_p([Forms])) of
                true -> xa_modcache_write(McDir, Cpath, Key, xa_std_format_sexp(Forms));
                false -> nil
            end,
            Forms
    end.

%% Read and concatenate parsed forms across `paths`, using the content-addressed `mc-dir` cache per file.
% !caps: (!fs !exec !try)
xa_modcache_read_forms_loop(McDir, CompFp, Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Acc;
        false ->
            Fs = xa_modcache_read_forms_file(McDir, CompFp, al_car(Paths)),
            xa_modcache_read_forms_loop(McDir, CompFp, al_cdr(Paths), xa_append_fast(Acc, Fs))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

