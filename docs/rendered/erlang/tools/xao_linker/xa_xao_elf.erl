% [Alien pure view (erlang) | 173 fns, 0 structs | 21 effectful]
% effects: spawn=2, pmap=2
-module(alien_mod).
-export([xal_is_lisp_ws/1, xal_is_lisp_delim/1, xal_skip_lisp_str/3, xal_skip_bar_sym/3, xal_bar_name/1, xal_scan_lisp_atom/4, xal_cap_name_mask/1, xal_cap_tok_mask/1, xal_put_nonzero_mask/3, xal_rec_defun/7, xal_finalize_mod_defs_loop/8, xal_mdefs_raw_map/2, xal_flush_mod_refs_loop/3, xal_flush_mod_refs/1, xal_rec_form_def/9, xal_push_decl_tok/2, xal_push_mask_decls_loop/4, xal_decl_start/2, xal_finish_scan_decls/3, xal_scan_in_hdr_p/1, xal_scan_loop/14, xal_skip_shebang/2, xal_scan_sigs/1, xal_pack_top_ord_loop/2, xal_pack_ext_cands_loop/6, xal_pack_pruned_refs_loop/6, xal_pack_imports_loop/3, xal_sig_scanner_ver/0, xal_sig_entry_hash/1, xal_scan_summary/4, xal_enc_sig_entries/3, xal_save_sig_cache/3, xal_dec_sig_entries/5, xal_load_sig_cache/2, xal_fmt_extern_items/2, xal_format_externs/1, xal_read_manifest_loop/5, xal_dup_def_name/1, xal_dup_scan_files/3, xal_dup_parse/1, xal_dup_extract_defs/2, xal_dup_skip_str/3, xal_dup_skip_bar/3, xal_dup_fast_loop/8, xal_dup_defs_for_src/1, xal_dup_worker_loop/1, xal_spawn_dup_workers/3, xal_dup_pool_loop/4, xal_dup_merge_one/4, xal_dup_merge_all/5, xal_dup_scan_srcs_seq/5, xal_manifest_dup_err_with_srcs/3, xal_manifest_dup_err_par/2, xal_read_manifest/1, xal_pack_ehdr_arch/2, xal_pack_phdr_align/6, xal_reg_defs_loop/8, xal_reg_defs/5, xal_idx_list/3, xal_detect_arch_loop/3, xal_detect_arch/1, xal_collect_top_syms/3, xal_p1_text/9, xal_p1_text_start/3, xal_a64_add_veneer/4, xal_a64_outside_thresh/2, xal_a64_text_vas_loop/5, xal_a64_scan_obj_rels/9, xal_a64_scan_objs/7, xal_a64_scan_inits/7, xal_collect_a64_veneers/7, xal_map_fx_keys_eq/3, xal_map_fx_eq/2, xal_p1_layout_a64_loop/4, xal_p1_layout_text/3, xal_p1_cdata_loop/5, xal_p1_cdata/5, xal_p1_gmdata_loop/8, xal_p1_gmdata_start/5, xal_read_exp_va_or_sym/5, xal_collect_exps_obj/9, xal_exports_term_bytes/1, xal_collect_exps_all/8, xal_collect_exps_fast/3, xal_read_btbl_va_or_sym/5, xal_obj_barrier_va/5, xal_collect_btbl_bin/8, xal_collect_btbl_exp_fallback/7, xal_collect_btbl_all/8, xal_collect_btbl_fast/5, xal_resolve_obj_syms_loop/8, xal_resolve_obj/4, xal_resolve_all_objs_loop/6, xal_resolve_all_objs/2, xal_has_xclo_sym/1, xal_scan_xclo_defs_loop/7, xal_resolve_lazy_xclo/4, xal_reresolve_missed_objs/5, xal_check_sym_list/4, xal_collect_ext_exp_obj/7, xal_collect_ext_exp_all/5, xal_build_exps_slow_obj/10, xal_build_exps_slow_all/9, xal_build_exps_slow/5, xal_collect_ext_btbl_bin/7, xal_collect_ext_btbl_all/5, xal_build_btbl_slow_bin/8, xal_build_btbl_slow_exp/8, xal_build_btbl_slow_all/9, xal_build_btbl_slow/5, xal_take_n/3, xal_format_missing/1, xal_resolve_target/3, xal_patch_text_loop/12, xal_patch_text_a64_loop/14, xal_patch_cdata_loop/10, xal_patch_job_text/9, xal_exec_patch_job/1, xal_patch_worker_loop/1, xal_patch_pool_loop/4, xal_patch_seq_loop/2, xal_spawn_patch_workers/3, xal_sum_patch_work/2, xal_run_patch_jobs/2, xal_build_patch_jobs/9, xal_emit_texts_patched/7, xal_emit_init_calls/4, xal_emit_init_calls_a64/6, xal_emit_a64_veneers/3, xal_emit_cdatas_patched/4, xal_emit_gmdatas/5, xal_count_rels_loop/3, xal_collect_all_uexp_bin/5, xal_collect_all_uexp/2, xal_opt_strip_u/1, xal_parse_rel_sym/1, xal_check_one_uniq/6, xal_check_obj_uniq_rels/7, xal_verify_abi_rels/2, xal_verify_uniq_links_loop/2, xal_verify_uniq_links/1, xal_collect_cap_info/4, xal_check_one_cap/7, xal_check_obj_cap_rels/8, xal_verify_cap_links_loop/2, xal_verify_cap_links/1, xal_link_xao_objects_with_thresh_staged/6, xal_link_xao_objects_with_thresh/5, xal_link_xao_objects_staged/5, xal_link_xao_objects/4, xal_link_emit_elf64/1, xal_dbg_patch_elf_bss_size/2]).

%% Check whether a byte is Lisp whitespace recognized by the signature scanner (matches parse-lisp).
% -spec xal_is_lisp_ws(integer()) -> boolean().
xal_is_lisp_ws(C) ->
    ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)).

%% Check whether a byte delimits a Lisp atom token in the signature scanner.
% -spec xal_is_lisp_delim(integer()) -> boolean().
xal_is_lisp_delim(C) ->
    case xal_is_lisp_ws(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((C =:= 40) orelse
                (C =:= 41) orelse
                (C =:= 34) orelse
                (C =:= 39) orelse
                (C =:= 59) orelse
                (C =:= 44) orelse
                (C =:= 96))
    end.

%% Skip a double-quoted Lisp string literal while respecting backslash escapes.
% -spec xal_skip_lisp_str(string(), integer(), integer()) -> integer().
xal_skip_lisp_str(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(S, I),
            case (C =:= 34) of
                true -> al_wrap((I + 1));
                false -> case (C =:= 92) of
                    true -> xal_skip_lisp_str(S, al_wrap((I + 2)), N);
                    false -> xal_skip_lisp_str(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% |...| symbol token (only at a token start, like the compiler's reader): runs to the matching unescaped `|`
%% (backslash escapes the next byte); an unterminated one runs to the end of the text.
% -spec xal_skip_bar_sym(string(), integer(), integer()) -> integer().
xal_skip_bar_sym(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(S, I),
            case (C =:= 124) of
                true -> al_wrap((I + 1));
                false -> case (C =:= 92) of
                    true -> xal_skip_bar_sym(S, al_wrap((I + 2)), N);
                    false -> xal_skip_bar_sym(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Symbol name of a |...| token, decoded by the compiler's own reader (case folding and escapes included).
%% An unreadable token (unterminated) keeps its raw text.
% -spec xal_bar_name(string()) -> string().
xal_bar_name(Raw) ->
    R = al_try_parse_lisp(Raw),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1)) andalso is_atom(al_car(al_at(R, 1)))) of
        true -> al_str(al_car(al_at(R, 1)));
        false -> Raw
    end.

%% Scan to the end of a Lisp atom and track whether any uppercase ASCII letter requires downcasing.
% -spec xal_scan_lisp_atom(string(), integer(), integer(), boolean()) -> any().
xal_scan_lisp_atom(S, I, N, HasUp) ->
    case (I >= N) of
        true -> {values, I, HasUp};
        false ->
            C = al_at(S, I),
            case al_truthy(xal_is_lisp_delim(C)) of
                true -> {values, I, HasUp};
                false ->
                    xal_scan_lisp_atom(
                        S,
                        al_wrap((I + 1)),
                        N,
                        case HasUp of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                ((C >= 65) andalso (C =< 90))
                        end
                    )
            end
    end.

%% Map a capability name string (io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, dyn, ffi) to its bitmask.
% -spec xal_cap_name_mask(string()) -> integer().
xal_cap_name_mask(C) ->
    case (C =:= "io") of
        true -> 1;
        false -> case (C =:= "fs-ro") of
            true -> 2;
            false -> case (C =:= "fs-rw") of
                true -> 4;
                false -> case (C =:= "fs") of
                    true -> 6;
                    false -> case (C =:= "net") of
                        true -> 8;
                        false -> case (C =:= "exec") of
                            true -> 16;
                            false -> case (C =:= "actors") of
                                true -> 32;
                                false -> case (C =:= "jit") of
                                    true -> 64;
                                    false -> case (C =:= "try") of
                                        true -> 128;
                                        false -> case (C =:= "dyn") of
                                            true -> 256;
                                            false -> case (C =:= "ffi") of
                                                true -> 512;
                                                false -> 0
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

%% Convert a '!cap' token into its capability bitmask, or 0 if not a capability annotation.
% -spec xal_cap_tok_mask(string()) -> integer().
xal_cap_tok_mask(Tok) ->
    N = al_len(Tok),
    case ((N >= 2) andalso (al_at(Tok, 0) =:= 33)) of
        true -> xal_cap_name_mask(al_sub(Tok, 1, N));
        false -> 0
    end.

%% Store a positive uniqueness/capability bitmask for name, deleting any stale zero entry.
% -spec xal_put_nonzero_mask(xal_intmap(), string(), integer()) -> xal_intmap().
xal_put_nonzero_mask(Mp, Nm, Mask) ->
    case (Mask > 0) of
        true -> al_put(Mp, Nm, Mask);
        false -> case maps:is_key(Nm, Mp) of
            true -> maps:remove(Nm, Mp);
            false -> Mp
        end
    end.

%% Record a top-level public or private defun signature and its uniqueness/capability masks.
% -spec xal_rec_defun(list(), integer(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), list()) -> any().
xal_rec_defun(Meta, Umask, Cmask, Defuns, Ldefuns, TopOrd, Mst) ->
    Kind = al_at(Meta, 0),
    Name = al_at(Meta, 1),
    Pc = al_at(Meta, 2),
    case (Kind =:= 1) of
        true ->
            Uq1 = xal_put_nonzero_mask(al_at(Mst, 9), Name, Umask),
            Cp1 = xal_put_nonzero_mask(al_at(Mst, 11), Name, Cmask),
            {values, al_put(Defuns, Name, Pc), Ldefuns, al_cons(al_cons(Name, Pc), TopOrd), al_put(al_put(Mst, 9, Uq1), 11, Cp1)};
        false -> {values, Defuns, al_put(Ldefuns, Name, Pc), TopOrd, Mst}
    end.

%% Qualify module-local definitions as '<mod>/<name>' and promote exported defs to public signatures.
% -spec xal_finalize_mod_defs_loop(string(), xal_strset(), xal_veclist(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_intmap(), xal_intmap()) -> any().
xal_finalize_mod_defs_loop(CurMod, Mexp, Mdefs, Defuns, Ldefuns, TopOrd, Uniqs, Caps) ->
    case (Mdefs =:= nil orelse Mdefs =:= []) of
        true -> {values, Defuns, Ldefuns, TopOrd, Uniqs, Caps};
        false ->
            Ent = al_car(Mdefs),
            Kind = al_at(Ent, 0),
            Raw = al_at(Ent, 1),
            Ar = al_at(Ent, 2),
            Umask = al_at(Ent, 3),
            Cmask = al_at(Ent, 4),
            Mangled = (CurMod ++ "/" ++ Raw),
            IsExp = (maps:is_key(Raw, Mexp) orelse maps:is_key("*", Mexp) orelse maps:is_key(":all", Mexp)),
            case ((Kind =:= 1) andalso al_truthy(IsExp)) of
                true ->
                    xal_finalize_mod_defs_loop(
                        CurMod,
                        Mexp,
                        al_cdr(Mdefs),
                        al_put(Defuns, Mangled, Ar),
                        Ldefuns,
                        al_cons(al_cons(Mangled, Ar), TopOrd),
                        xal_put_nonzero_mask(Uniqs, Mangled, Umask),
                        xal_put_nonzero_mask(Caps, Mangled, Cmask)
                    );
                false ->
                    xal_finalize_mod_defs_loop(
                        CurMod,
                        Mexp,
                        al_cdr(Mdefs),
                        Defuns,
                        al_put(Ldefuns, Mangled, Ar),
                        TopOrd,
                        Uniqs,
                        Caps
                    )
            end
    end.

%% Build a set of raw unqualified function names defined inside the current (module ...) block.
% -spec xal_mdefs_raw_map(xal_veclist(), xal_uniqstrset()) -> xal_uniqstrset().
xal_mdefs_raw_map(Mdefs, Acc) ->
    case (Mdefs =:= nil orelse Mdefs =:= []) of
        true -> Acc;
        false -> xal_mdefs_raw_map(al_cdr(Mdefs), al_put(Acc, al_at(al_car(Mdefs), 1), true))
    end.

%% Propagate unresolved module-body symbol references to top-level refs after excluding module-local defs.
% -spec xal_flush_mod_refs_loop(xal_strlist(), xal_strset(), xal_strset()) -> xal_strset().
xal_flush_mod_refs_loop(Ks, Mraw, Tr) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Tr;
        false ->
            K = al_car(Ks),
            xal_flush_mod_refs_loop(
                al_cdr(Ks),
                Mraw,
                case maps:is_key(K, Mraw) of
                    true -> Tr;
                    false -> al_put(Tr, K, true)
                end
            )
    end.

%% Flush deferred symbol references recorded inside a closed (module ...) block into unit-level references.
% -spec xal_flush_mod_refs(list()) -> xal_strset().
xal_flush_mod_refs(Mst) ->
    Mrefs = al_at(Mst, 13),
    case (al_len(Mrefs) =:= 0) of
        true -> al_at(Mst, 12);
        false -> xal_flush_mod_refs_loop(maps:keys(Mrefs), xal_mdefs_raw_map(al_at(Mst, 2), #{}), al_at(Mst, 12))
    end.

%% Record a parsed defun signature either at file scope or inside the active (module ...) accumulator.
% -spec xal_rec_form_def(integer(), string(), integer(), integer(), integer(), list(), xal_intmap(), xal_intmap(), list(xal_strintpair())) -> any().
xal_rec_form_def(Kind, Name, Pc, Umask, Cmask, Mst, Defuns, Ldefuns, TopOrd) ->
    CurMod = al_at(Mst, 0),
    Bmask = al_at(Mst, 14),
    Mst0 = al_put(al_put(al_put(al_put(Mst, 7, 0), 8, 0), 10, 0), 14, 0),
    case (al_len(CurMod) =:= 0) of
        true ->
            xal_rec_defun(
                al_vec([Kind, Name, Pc]),
                Umask,
                Cmask,
                Defuns,
                Ldefuns,
                TopOrd,
                case (Kind =:= 1) of
                    true -> al_put(Mst0, 15, xal_put_nonzero_mask(al_at(Mst0, 15), Name, Bmask));
                    false -> Mst0
                end
            );
        false ->
            Nm2 = al_put(al_put(Mst0, 2, al_cons(al_vec([Kind, Name, Pc, Umask, Cmask, Bmask]), al_at(Mst0, 2))), 3, al_put(al_at(Mst0, 3), Name, true)),
            {values, Defuns, Ldefuns, TopOrd, Nm2}
    end.

%% Append a length-prefixed token to the structural declaration fingerprint stream for cache invalidation.
% -spec xal_push_decl_tok(list(), string()) -> list().
xal_push_decl_tok(Mst, Tok) ->
    Acc = al_at(Mst, 6),
    al_put(Mst, 6, [Tok | al_cons(bytes_u32(al_len(Tok)), Acc)]).

%% Append sorted '<pfx><name>:<mask>' tokens into the declaration hash stream so mask changes invalidate caches.
% -spec xal_push_mask_decls_loop(string(), xal_strlist(), xal_intmap(), xal_strlist()) -> xal_strlist().
xal_push_mask_decls_loop(Pfx, Keys, Mp, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            Tok = (Pfx ++ K ++ ":" ++ al_str(al_map_get_or(Mp, K, 0))),
            xal_push_mask_decls_loop(Pfx, al_cdr(Keys), Mp, [Tok | al_cons(bytes_u32(al_len(Tok)), Acc)])
    end.

%% Mark the start of a structural top-level declaration (macro/struct/data/import/export) in the fingerprint stream.
% -spec xal_decl_start(list(), string()) -> list().
xal_decl_start(Mst, Kind) ->
    CurMod = al_at(Mst, 0),
    xal_push_decl_tok(xal_push_decl_tok(Mst, ("@" ++ CurMod)), ("(" ++ Kind)).

%% Append sorted uniqueness and capability mask tokens to the declaration stream and return its SHA-256 hash.
% -spec xal_finish_scan_decls(xal_intmap(), xal_intmap(), list()) -> string().
xal_finish_scan_decls(U2, C2, Mst) ->
    Ukeys = maps:keys(U2),
    Drev1 = case (Ukeys =:= nil orelse Ukeys =:= []) of
        true -> al_at(Mst, 6);
        false -> xal_push_mask_decls_loop("!u:", xal_sort_str_list(Ukeys), U2, al_at(Mst, 6))
    end,
    Ckeys = maps:keys(C2),
    Drev2 = case (Ckeys =:= nil orelse Ckeys =:= []) of
        true -> Drev1;
        false -> xal_push_mask_decls_loop("!c:", xal_sort_str_list(Ckeys), C2, Drev1)
    end,
    B2 = al_at(Mst, 15),
    Bkeys = maps:keys(B2),
    Drev3 = case (Bkeys =:= nil orelse Bkeys =:= []) of
        true -> Drev2;
        false -> xal_push_mask_decls_loop("!b:", xal_sort_str_list(Bkeys), B2, Drev2)
    end,
    case (Drev3 =:= nil orelse Drev3 =:= []) of
        true -> "";
        false -> xal_hash16(bytes_concat(lists:reverse(Drev3)))
    end.

%% Check whether the signature scanner state is currently inspecting a defun's return-type or capability header.
% -spec xal_scan_in_hdr_p(integer()) -> boolean().
xal_scan_in_hdr_p(Hst) ->
    ((Hst =:= 9) orelse
        (Hst =:= 10) orelse
        (Hst =:= 12) orelse
        (Hst =:= 13) orelse
        (Hst =:= 14) orelse
        (Hst =:= 17)).

%% Skip a string while preserving declaration tokens and closing any pending signature.
% local
% -spec xal_scan_string(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer()) -> list().
xal_scan_string(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth) ->
    Ni = xal_skip_lisp_str(S, al_wrap((I + 1)), N),
    case (Depth =:= Bdepth) of
        true -> xal_scan_loop(S, Ni, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Refs, Mst);
        false -> case (Hst =:= 10) of
            true -> xal_scan_loop(S, Ni, N, Depth, nil, 12, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst);
            false -> case al_truthy(xal_scan_in_hdr_p(Hst)) of
                true -> {values, D2, Ld2, To2, Nmst} = xal_rec_form_def(
                    Hkind,
                    Hname,
                    Pc,
                    al_at(Mst, 7),
                    case ((Hst =:= 14) orelse (Hst =:= 17)) of
                        true -> al_at(Mst, 10);
                        false -> 0
                    end,
                    Mst,
                    Defuns,
                    Ldefuns,
                    TopOrd
                ),
                xal_scan_loop(S, Ni, N, Depth, nil, 0, 0, "", 0, D2, Ld2, To2, Refs, Nmst);
                false -> Nmst0 = case ((Hst =:= 8) orelse (Hst =:= 7)) of
                    true -> xal_push_decl_tok(Mst, al_sub(S, I, Ni));
                    false -> Mst
                end,
                Nmst_1 = case ((Hst =:= 4) andalso (Depth =:= al_wrap((Bdepth + 3)))) of
                    true ->
                        Ptok = al_at(Nmst0, 8),
                        K = al_wrap((Pc - 1)),
                        IsBang = ((Ptok =:= 1) andalso
                            (al_wrap((Ni - I)) >= 4) andalso
                            (al_at(S, al_wrap((I + 1))) =:= 33) andalso
                            (K >= 0) andalso
                            (K < 60)),
                        Um0 = al_at(Nmst0, 7),
                        Um1 = case (al_truthy(IsBang) andalso ((Um0 band al_wrap((1 bsl (K band 63)))) =:= 0)) of
                            true -> (Um0 bor al_wrap((1 bsl (K band 63))));
                            false -> Um0
                        end,
                        al_put(al_put(Nmst0, 7, Um1), 8, al_wrap((Ptok + 1)));
                    false -> Nmst0
                end,
                Nhst = case ((Hst =:= 4) orelse (Hst =:= 7) orelse (Hst =:= 8) orelse (Hst =:= 11)) of
                    true -> Hst;
                    false -> 0
                end,
                xal_scan_loop(S, Ni, N, Depth, nil, Nhst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Nmst_1)
            end
        end
    end.

%% Advance over quote prefixes and record the implicit proper-list reference for splicing.
% local
% -spec xal_scan_quote(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer(), integer(), boolean()) -> list().
xal_scan_quote(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth, C, InMod) ->
    IsSpl = ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)),
    Ni = case al_truthy(IsSpl) of
        true -> al_wrap((I + 2));
        false -> al_wrap((I + 1))
    end,
    Nrefs = case al_truthy(IsSpl) of
        true -> al_put(Refs, "xa-std-proper-list-p", true);
        false -> Refs
    end,
    MstS = case al_truthy(IsSpl) of
        true ->
            case al_truthy(InMod) of
                true -> al_put(Mst, 13, al_put(al_at(Mst, 13), "xa-std-proper-list-p", true));
                false -> al_put(Mst, 12, al_put(al_at(Mst, 12), "xa-std-proper-list-p", true))
            end;
        false -> Mst
    end,
    case (Depth =:= Bdepth) of
        true -> xal_scan_loop(
            S,
            Ni,
            N,
            Depth,
            ((C =:= 39) orelse (C =:= 96)),
            0,
            0,
            "",
            0,
            Defuns,
            Ldefuns,
            TopOrd,
            Nrefs,
            MstS
        );
        false -> case al_truthy(xal_scan_in_hdr_p(Hst)) of
            true -> {values, D2, Ld2, To2, Nmst} = xal_rec_form_def(
                Hkind,
                Hname,
                Pc,
                al_at(MstS, 7),
                case ((Hst =:= 14) orelse (Hst =:= 17)) of
                    true -> al_at(MstS, 10);
                    false -> 0
                end,
                MstS,
                Defuns,
                Ldefuns,
                TopOrd
            ),
            xal_scan_loop(S, Ni, N, Depth, nil, 0, 0, "", 0, D2, Ld2, To2, Nrefs, Nmst);
            false -> Nmst0 = case ((Hst =:= 8) orelse (Hst =:= 7)) of
                true -> xal_push_decl_tok(MstS, al_sub(S, I, Ni));
                false -> MstS
            end,
            Nmst_1 = case ((Hst =:= 4) andalso (Depth =:= al_wrap((Bdepth + 3)))) of
                true -> al_put(Nmst0, 8, al_wrap((al_at(Nmst0, 8) + 1)));
                false -> Nmst0
            end,
            Nhst = case ((Hst =:= 4) orelse (Hst =:= 7) orelse (Hst =:= 8) orelse (Hst =:= 11)) of
                true -> Hst;
                false -> 0
            end,
            xal_scan_loop(S, Ni, N, Depth, nil, Nhst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, Nmst_1)
        end
    end.

%% Advance past a vector opener without treating it as an executable form head.
% local
% -spec xal_scan_vector(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer()) -> list().
xal_scan_vector(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth) ->
    case (Depth =:= Bdepth) of
        true -> xal_scan_loop(
            S,
            al_wrap((I + 2)),
            N,
            al_wrap((Depth + 1)),
            nil,
            0,
            0,
            "",
            0,
            Defuns,
            Ldefuns,
            TopOrd,
            Refs,
            Mst
        );
        false -> case al_truthy(xal_scan_in_hdr_p(Hst)) of
            true -> {values, D2, Ld2, To2, Nmst} = xal_rec_form_def(
                Hkind,
                Hname,
                Pc,
                al_at(Mst, 7),
                case (Hst =:= 17) of
                    true -> al_at(Mst, 10);
                    false -> 0
                end,
                Mst,
                Defuns,
                Ldefuns,
                TopOrd
            ),
            xal_scan_loop(
                S,
                al_wrap((I + 2)),
                N,
                al_wrap((Depth + 1)),
                nil,
                0,
                0,
                "",
                0,
                D2,
                Ld2,
                To2,
                Refs,
                Nmst
            );
            false -> Nmst0 = case ((Hst =:= 7) orelse (Hst =:= 8)) of
                true -> xal_push_decl_tok(Mst, "#(");
                false -> Mst
            end,
            Nmst_1 = case ((Hst =:= 4) andalso (Depth =:= al_wrap((Bdepth + 3)))) of
                true -> al_put(Nmst0, 8, al_wrap((al_at(Nmst0, 8) + 1)));
                false -> Nmst0
            end,
            Nhst = case ((Hst =:= 4) orelse (Hst =:= 7) orelse (Hst =:= 8) orelse (Hst =:= 11)) of
                true -> Hst;
                false -> 0
            end,
            xal_scan_loop(
                S,
                al_wrap((I + 2)),
                N,
                al_wrap((Depth + 1)),
                nil,
                Nhst,
                Hkind,
                Hname,
                Pc,
                Defuns,
                Ldefuns,
                TopOrd,
                Refs,
                Nmst_1
            )
        end
    end.

%% Enter a list and advance the form-head, parameter or capability scan state.
% local
% -spec xal_scan_open(string(), integer(), integer(), integer(), boolean(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer()) -> list().
xal_scan_open(S, I, N, Depth, Tq, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth) ->
    case (Depth =:= Bdepth) of
        true -> case al_truthy(Tq) of
            true ->
                xal_scan_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Depth + 1)),
                    nil,
                    0,
                    0,
                    "",
                    0,
                    Defuns,
                    Ldefuns,
                    TopOrd,
                    Refs,
                    Mst
                );
            false ->
                xal_scan_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Depth + 1)),
                    nil,
                    1,
                    0,
                    "",
                    0,
                    Defuns,
                    Ldefuns,
                    TopOrd,
                    Refs,
                    Mst
                )
        end;
        false -> case ((Depth =:= al_wrap((Bdepth + 1))) andalso (Hst =:= 2)) of
            true -> xal_scan_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_wrap((Depth + 1)),
                nil,
                15,
                Hkind,
                "",
                0,
                Defuns,
                Ldefuns,
                TopOrd,
                Refs,
                al_put(al_put(al_put(Mst, 7, 0), 8, 0), 10, 0)
            );
            false -> case ((Depth =:= al_wrap((Bdepth + 2))) andalso (Hst =:= 16)) of
                true -> xal_scan_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Depth + 1)),
                    nil,
                    18,
                    Hkind,
                    Hname,
                    0,
                    Defuns,
                    Ldefuns,
                    TopOrd,
                    Refs,
                    Mst
                );
                false -> case ((Depth =:= al_wrap((Bdepth + 1))) andalso (Hst =:= 3)) of
                    true -> xal_scan_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((Depth + 1)),
                        nil,
                        4,
                        Hkind,
                        Hname,
                        0,
                        Defuns,
                        Ldefuns,
                        TopOrd,
                        Refs,
                        al_put(al_put(al_put(Mst, 7, 0), 8, 0), 10, 0)
                    );
                    false -> case ((Depth =:= al_wrap((Bdepth + 2))) andalso (Hst =:= 4)) of
                        true -> xal_scan_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((Depth + 1)),
                            nil,
                            4,
                            Hkind,
                            Hname,
                            al_wrap((Pc + 1)),
                            Defuns,
                            Ldefuns,
                            TopOrd,
                            Refs,
                            al_put(Mst, 8, 0)
                        );
                        false -> case ((Depth =:= al_wrap((Bdepth + 1))) andalso ((Hst =:= 9) orelse (Hst =:= 12))) of
                            true -> xal_scan_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((Depth + 1)),
                                nil,
                                13,
                                Hkind,
                                Hname,
                                Pc,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Refs,
                                al_put(Mst, 10, 0)
                            );
                            false -> case ((Depth =:= al_wrap((Bdepth + 1))) andalso (Hst =:= 10)) of
                                true -> xal_scan_loop(
                                    S,
                                    al_wrap((I + 1)),
                                    N,
                                    al_wrap((Depth + 1)),
                                    nil,
                                    11,
                                    Hkind,
                                    Hname,
                                    Pc,
                                    Defuns,
                                    Ldefuns,
                                    TopOrd,
                                    Refs,
                                    Mst
                                );
                                false -> case ((Hst =:= 13) orelse (Hst =:= 14) orelse (Hst =:= 17)) of
                                    true -> {values, D2, Ld2, To2, Nmst} = xal_rec_form_def(
                                        Hkind,
                                        Hname,
                                        Pc,
                                        al_at(Mst, 7),
                                        case (Hst =:= 17) of
                                            true -> al_at(Mst, 10);
                                            false -> 0
                                        end,
                                        Mst,
                                        Defuns,
                                        Ldefuns,
                                        TopOrd
                                    ),
                                    xal_scan_loop(
                                        S,
                                        al_wrap((I + 1)),
                                        N,
                                        al_wrap((Depth + 1)),
                                        nil,
                                        0,
                                        0,
                                        "",
                                        0,
                                        D2,
                                        Ld2,
                                        To2,
                                        Refs,
                                        Nmst
                                    );
                                    false -> Nmst0 = case ((Hst =:= 7) orelse (Hst =:= 8)) of
                                        true -> xal_push_decl_tok(Mst, "(");
                                        false -> Mst
                                    end,
                                    Nmst_1 = case ((Hst =:= 4) andalso (Depth =:= al_wrap((Bdepth + 3)))) of
                                        true -> al_put(Nmst0, 8, al_wrap((al_at(Nmst0, 8) + 1)));
                                        false -> Nmst0
                                    end,
                                    Nhst = case ((Hst =:= 4) orelse (Hst =:= 7) orelse (Hst =:= 8) orelse (Hst =:= 11)) of
                                        true -> Hst;
                                        false -> 0
                                    end,
                                    xal_scan_loop(
                                        S,
                                        al_wrap((I + 1)),
                                        N,
                                        al_wrap((Depth + 1)),
                                        nil,
                                        Nhst,
                                        Hkind,
                                        Hname,
                                        Pc,
                                        Defuns,
                                        Ldefuns,
                                        TopOrd,
                                        Refs,
                                        Nmst_1
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Close a list, recording the completed header or flushing a completed module.
% local
% -spec xal_scan_close(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer(), boolean(), string()) -> list().
xal_scan_close(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth, InMod, CurMod) ->
    case (Depth =:= 0) of
        true -> xal_scan_loop(S, al_wrap((I + 1)), N, 0, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Refs, Mst);
        false -> case ((Depth =:= 1) andalso al_truthy(InMod)) of
            true -> {values, D2, Ld2, To2, U2, C2} = xal_finalize_mod_defs_loop(
                CurMod,
                al_at(Mst, 1),
                lists:reverse(al_at(Mst, 2)),
                Defuns,
                Ldefuns,
                TopOrd,
                al_at(Mst, 9),
                al_at(Mst, 11)
            ),
            Tr2 = xal_flush_mod_refs(Mst),
            _Th1 = xal_t18c_mod_bor(CurMod, al_at(Mst, 1), al_at(Mst, 2), al_at(Mst, 15)),
            _Th2 = al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(al_put(Mst, 0, ""), 1, #{}), 2, nil), 7, 0), 8, 0), 9, U2), 10, 0), 11, C2), 12, Tr2), 13, #{}), 15, _Th1),
            xal_scan_loop(S, al_wrap((I + 1)), N, 0, nil, 0, 0, "", 0, D2, Ld2, To2, Refs, _Th2);
            false -> case ((Depth =:= al_wrap((Bdepth + 2))) andalso (Hst =:= 16)) of
                true -> xal_scan_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((Depth - 1)),
                    nil,
                    3,
                    Hkind,
                    Hname,
                    0,
                    Defuns,
                    Ldefuns,
                    TopOrd,
                    Refs,
                    al_put(al_put(al_put(Mst, 7, 0), 8, 0), 10, 0)
                );
                false -> case ((Depth =:= al_wrap((Bdepth + 3))) andalso (Hst =:= 18)) of
                    true -> xal_scan_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((Depth - 1)),
                        nil,
                        16,
                        Hkind,
                        Hname,
                        0,
                        Defuns,
                        Ldefuns,
                        TopOrd,
                        Refs,
                        Mst
                    );
                    false -> case ((Depth =:= al_wrap((Bdepth + 2))) andalso (Hst =:= 4)) of
                        true -> xal_scan_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((Depth - 1)),
                            nil,
                            9,
                            Hkind,
                            Hname,
                            Pc,
                            Defuns,
                            Ldefuns,
                            TopOrd,
                            Refs,
                            al_put(Mst, 10, 0)
                        );
                        false -> case ((Depth =:= al_wrap((Bdepth + 1))) andalso
                            ((Hst =:= 9) orelse (Hst =:= 10) orelse (Hst =:= 12) orelse (Hst =:= 17))) of
                            true -> {values, D2_1, Ld2_1, To2_1, Nmst} = xal_rec_form_def(Hkind, Hname, Pc, al_at(Mst, 7), 0, Mst, Defuns, Ldefuns, TopOrd),
                            xal_scan_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((Depth - 1)),
                                nil,
                                0,
                                0,
                                "",
                                0,
                                D2_1,
                                Ld2_1,
                                To2_1,
                                Refs,
                                Nmst
                            );
                            false -> case ((Depth =:= al_wrap((Bdepth + 2))) andalso ((Hst =:= 13) orelse (Hst =:= 14))) of
                                true -> Cm = case (Hst =:= 14) of
                                    true -> al_at(Mst, 10);
                                    false -> 0
                                end,
                                case (Cm > 0) of
                                    true ->
                                        xal_scan_loop(
                                            S,
                                            al_wrap((I + 1)),
                                            N,
                                            al_wrap((Depth - 1)),
                                            nil,
                                            17,
                                            Hkind,
                                            Hname,
                                            Pc,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Refs,
                                            al_put(Mst, 10, Cm)
                                        );
                                    false ->
                                        {values, D2_2, Ld2_2, To2_2, Nmst_1} = xal_rec_form_def(Hkind, Hname, Pc, al_at(Mst, 7), 0, Mst, Defuns, Ldefuns, TopOrd),
                                        xal_scan_loop(
                                            S,
                                            al_wrap((I + 1)),
                                            N,
                                            al_wrap((Depth - 1)),
                                            nil,
                                            0,
                                            0,
                                            "",
                                            0,
                                            D2_2,
                                            Ld2_2,
                                            To2_2,
                                            Refs,
                                            Nmst_1
                                        )
                                end;
                                false -> Nd = al_wrap((Depth - 1)),
                                InDecl = ((Hst =:= 6) orelse (Hst =:= 7) orelse (Hst =:= 8)),
                                Nmst_2 = case al_truthy(InDecl) of
                                    true -> xal_push_decl_tok(Mst, ")");
                                    false -> Mst
                                end,
                                Nhst = case ((Hst =:= 4) andalso (Nd >= al_wrap((Bdepth + 2)))) of
                                    true -> 4;
                                    false -> case (Hst =:= 11) of
                                        true -> case (Nd >= al_wrap((Bdepth + 2))) of
                                            true -> 11;
                                            false -> 12
                                        end;
                                        false -> case ((Hst =:= 7) andalso (Nd >= al_wrap((Bdepth + 1)))) of
                                            true -> 7;
                                            false -> case ((Hst =:= 8) andalso (Nd >= al_wrap((Bdepth + 1)))) of
                                                true -> 8;
                                                false -> 0
                                            end
                                        end
                                    end
                                end,
                                xal_scan_loop(
                                    S,
                                    al_wrap((I + 1)),
                                    N,
                                    Nd,
                                    nil,
                                    Nhst,
                                    Hkind,
                                    Hname,
                                    Pc,
                                    Defuns,
                                    Ldefuns,
                                    TopOrd,
                                    Refs,
                                    Nmst_2
                                )
                            end
                        end
                    end
                end
            end
        end
    end.

%% Consume an atom in a return, capability or generic header, or resume scanning the body.
% local
% -spec xal_scan_atom_tail(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), boolean(), string()) -> list().
xal_scan_atom_tail(S, E, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr, IsSym, Tok) ->
    case (Hst =:= 9) of
        true -> case (al_truthy(IsSym) andalso (Tok =:= "->")) of
            true -> xal_scan_loop(S, E, N, Depth, nil, 10, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
            false ->
                Cm = case al_truthy(IsSym) of
                    true -> xal_cap_tok_mask(Tok);
                    false -> 0
                end,
                case (Cm > 0) of
                    true ->
                        xal_scan_loop(
                            S,
                            E,
                            N,
                            Depth,
                            nil,
                            17,
                            Hkind,
                            Hname,
                            Pc,
                            Defuns,
                            Ldefuns,
                            TopOrd,
                            Nrefs,
                            al_put(MstTr, 10, Cm)
                        );
                    false ->
                        {values, D2, Ld2, To2, Nmst} = xal_rec_form_def(Hkind, Hname, Pc, al_at(MstTr, 7), 0, MstTr, Defuns, Ldefuns, TopOrd),
                        xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, D2, Ld2, To2, Nrefs, Nmst)
                end
        end;
        false -> case (Hst =:= 10) of
            true -> xal_scan_loop(S, E, N, Depth, nil, 12, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
            false -> case (Hst =:= 11) of
                true -> xal_scan_loop(S, E, N, Depth, nil, 11, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                false -> case (Hst =:= 12) of
                    true -> Cm_1 = case al_truthy(IsSym) of
                        true -> xal_cap_tok_mask(Tok);
                        false -> 0
                    end,
                    case (Cm_1 > 0) of
                        true ->
                            xal_scan_loop(
                                S,
                                E,
                                N,
                                Depth,
                                nil,
                                17,
                                Hkind,
                                Hname,
                                Pc,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Nrefs,
                                al_put(MstTr, 10, Cm_1)
                            );
                        false ->
                            {values, D2_1, Ld2_1, To2_1, Nmst_1} = xal_rec_form_def(Hkind, Hname, Pc, al_at(MstTr, 7), 0, MstTr, Defuns, Ldefuns, TopOrd),
                            xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, D2_1, Ld2_1, To2_1, Nrefs, Nmst_1)
                    end;
                    false -> case (Hst =:= 13) of
                        true -> Cm_2 = case (al_truthy(IsSym) andalso (al_len(Tok) >= 2) andalso (al_at(Tok, 0) =:= 33)) of
                            true -> xal_cap_tok_mask(Tok);
                            false -> -1
                        end,
                        case (Cm_2 >= 0) of
                            true ->
                                xal_scan_loop(
                                    S,
                                    E,
                                    N,
                                    Depth,
                                    nil,
                                    14,
                                    Hkind,
                                    Hname,
                                    Pc,
                                    Defuns,
                                    Ldefuns,
                                    TopOrd,
                                    Nrefs,
                                    al_put(MstTr, 10, Cm_2)
                                );
                            false ->
                                {values, D2_2, Ld2_2, To2_2, Nmst_2} = xal_rec_form_def(Hkind, Hname, Pc, al_at(MstTr, 7), 0, MstTr, Defuns, Ldefuns, TopOrd),
                                xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, D2_2, Ld2_2, To2_2, Nrefs, Nmst_2)
                        end;
                        false -> case (Hst =:= 14) of
                            true -> Cm_3 = case al_truthy(IsSym) of
                                true -> (al_at(MstTr, 10) bor xal_cap_tok_mask(Tok));
                                false -> al_at(MstTr, 10)
                            end,
                            xal_scan_loop(
                                S,
                                E,
                                N,
                                Depth,
                                nil,
                                14,
                                Hkind,
                                Hname,
                                Pc,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Nrefs,
                                al_put(MstTr, 10, Cm_3)
                            );
                            false -> case (Hst =:= 15) of
                                true -> case (not al_truthy(IsSym)) of
                                    true -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                                    false ->
                                        xal_scan_loop(
                                            S,
                                            E,
                                            N,
                                            Depth,
                                            nil,
                                            16,
                                            Hkind,
                                            Tok,
                                            0,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Nrefs,
                                            al_put(al_put(al_put(MstTr, 7, 0), 8, 0), 10, 0)
                                        )
                                end;
                                false -> case (Hst =:= 16) of
                                    true -> case al_truthy(IsSym) of
                                        true -> xal_scan_loop(S, E, N, Depth, nil, 16, Hkind, Hname, 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                                        false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
                                    end;
                                    false -> case (Hst =:= 18) of
                                        true -> case al_truthy(IsSym) of
                                            true -> xal_scan_loop(S, E, N, Depth, nil, 18, Hkind, Hname, 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                                            false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
                                        end;
                                        false -> case (Hst =:= 17) of
                                            true -> {values, D2_3, Ld2_3, To2_3, Nmst_3} = xal_rec_form_def(
                                                Hkind,
                                                Hname,
                                                Pc,
                                                al_at(MstTr, 7),
                                                al_at(MstTr, 10),
                                                MstTr,
                                                Defuns,
                                                Ldefuns,
                                                TopOrd
                                            ),
                                            xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, D2_3, Ld2_3, To2_3, Nrefs, Nmst_3);
                                            false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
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

%% Process form heads, parameters and module declarations after collecting atom references.
% local
% -spec xal_scan_atom_head(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), boolean(), string(), integer(), boolean(), boolean(), integer()) -> list().
xal_scan_atom_head(S, E, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr, IsSym, Tok, Bdepth, InMod, IsInt, C) ->
    case (Depth =:= Bdepth) of
        true -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
        false -> case (Hst =:= 1) of
            true -> case ((Tok =:= "defun") orelse (Tok =:= "def")) of
                true -> xal_scan_loop(S, E, N, Depth, nil, 2, 1, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                false -> case ((Tok =:= "defun-local") orelse (Tok =:= "def-")) of
                    true -> xal_scan_loop(S, E, N, Depth, nil, 2, 2, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                    false -> case ((not al_truthy(InMod)) andalso (Tok =:= "module")) of
                        true -> xal_scan_loop(S, E, N, Depth, nil, 5, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                        false -> case (Tok =:= "import") of
                            true -> xal_scan_loop(
                                S,
                                E,
                                N,
                                Depth,
                                nil,
                                6,
                                0,
                                "",
                                0,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Nrefs,
                                xal_decl_start(MstTr, "import")
                            );
                            false -> case (al_truthy(InMod) andalso (Tok =:= "export")) of
                                true -> xal_scan_loop(
                                    S,
                                    E,
                                    N,
                                    Depth,
                                    nil,
                                    7,
                                    0,
                                    "",
                                    0,
                                    Defuns,
                                    Ldefuns,
                                    TopOrd,
                                    Nrefs,
                                    xal_decl_start(MstTr, "export")
                                );
                                false -> case ((Tok =:= "struct") orelse
                                    (Tok =:= "defstruct") orelse
                                    (Tok =:= "newtype") orelse
                                    (Tok =:= "data") orelse
                                    (Tok =:= "type") orelse
                                    (Tok =:= "trait") orelse
                                    (Tok =:= "impl") orelse
                                    (Tok =:= "defmacro") orelse
                                    (Tok =:= "extern-c") orelse
                                    (Tok =:= "export-c")) of
                                    true -> xal_scan_loop(
                                        S,
                                        E,
                                        N,
                                        Depth,
                                        nil,
                                        8,
                                        0,
                                        "",
                                        0,
                                        Defuns,
                                        Ldefuns,
                                        TopOrd,
                                        Nrefs,
                                        xal_decl_start(MstTr, Tok)
                                    );
                                    false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
                                end
                            end
                        end
                    end
                end
            end;
            false -> case (Hst =:= 2) of
                true -> case al_truthy(IsInt) of
                    true -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                    false ->
                        xal_scan_loop(
                            S,
                            E,
                            N,
                            Depth,
                            nil,
                            3,
                            Hkind,
                            Tok,
                            0,
                            Defuns,
                            Ldefuns,
                            TopOrd,
                            Nrefs,
                            al_put(al_put(al_put(al_put(MstTr, 7, 0), 8, 0), 10, 0), 14, 0)
                        )
                end;
                false -> case (Hst =:= 3) of
                    true -> case ((not (C =:= 124)) andalso (Tok =:= "nil")) of
                        true ->
                            xal_scan_loop(
                                S,
                                E,
                                N,
                                Depth,
                                nil,
                                9,
                                Hkind,
                                Hname,
                                0,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Nrefs,
                                al_put(al_put(al_put(MstTr, 7, 0), 8, 0), 10, 0)
                            );
                        false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
                    end;
                    false -> case (Hst =:= 4) of
                        true -> case (Depth =:= al_wrap((Bdepth + 2))) of
                            true ->
                                Npc = case (al_truthy(IsSym) andalso (not (Tok =:= "&rest"))) of
                                    true -> al_wrap((Pc + 1));
                                    false -> Pc
                                end,
                                xal_scan_loop(S, E, N, Depth, nil, 4, Hkind, Hname, Npc, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
                            false ->
                                Nmst = case (Depth =:= al_wrap((Bdepth + 3))) of
                                    true -> Ptok = al_at(MstTr, 8),
                                    K = al_wrap((Pc - 1)),
                                    IsBang = case (Ptok =:= 1) of
                                        true ->
                                            case al_truthy(IsSym) of
                                                true ->
                                                    ((al_len(Tok) >= 2) andalso (al_at(Tok, 0) =:= 33) andalso (K >= 0) andalso (K < 60));
                                                false -> nil
                                            end;
                                        false -> nil
                                    end,
                                    Um0 = al_at(MstTr, 7),
                                    Um1 = case (al_truthy(IsBang) andalso ((Um0 band al_wrap((1 bsl (K band 63)))) =:= 0)) of
                                        true -> (Um0 bor al_wrap((1 bsl (K band 63))));
                                        false -> Um0
                                    end,
                                    al_put(al_put(MstTr, 7, Um1), 8, al_wrap((Ptok + 1)));
                                    false -> case ((Depth =:= al_wrap((Bdepth + 4))) andalso
                                        al_truthy(IsSym) andalso
                                        ((Tok =:= "!unique") orelse
                                            (Tok =:= "!vec") orelse
                                            (Tok =:= "!map") orelse
                                            (Tok =:= "!record") orelse
                                            (Tok =:= "!i64-vec") orelse
                                            (Tok =:= "!f64-vec") orelse
                                            (Tok =:= "!f32-vec") orelse
                                            (Tok =:= "!i32-vec") orelse
                                            (Tok =:= "!u8-vec")) andalso
                                        (al_at(MstTr, 8) =:= 2)) of
                                        true -> K_1 = al_wrap((Pc - 1)),
                                        Um0_1 = al_at(MstTr, 7),
                                        Um1_1 = case ((K_1 >= 0) andalso (K_1 < 60) andalso ((Um0_1 band al_wrap((1 bsl (K_1 band 63)))) =:= 0)) of
                                            true -> (Um0_1 bor al_wrap((1 bsl (K_1 band 63))));
                                            false -> Um0_1
                                        end,
                                        al_put(MstTr, 7, Um1_1);
                                        false -> MstTr
                                    end
                                end,
                                xal_scan_loop(
                                    S,
                                    E,
                                    N,
                                    Depth,
                                    nil,
                                    4,
                                    Hkind,
                                    Hname,
                                    Pc,
                                    Defuns,
                                    Ldefuns,
                                    TopOrd,
                                    Nrefs,
                                    al_put(Nmst, 14, xal_t18c_scan_bor_bit(MstTr, al_wrap((Depth - Bdepth)), Pc, IsSym, Tok))
                                )
                        end;
                        false -> case (Hst =:= 5) of
                            true -> case (al_truthy(IsSym) andalso (not (Tok =:= "nil")) andalso (not (Tok =:= "t"))) of
                                true ->
                                    Nmst_1 = al_put(al_put(al_put(al_put(al_put(MstTr, 0, Tok), 1, #{}), 2, nil), 5, al_put(al_at(MstTr, 5), Tok, true)), 13, #{}),
                                    xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, Nmst_1);
                                false -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr)
                            end;
                            false -> case (Hst =:= 6) of
                                true -> Nmst0 = xal_push_decl_tok(MstTr, Tok),
                                Nmst_2 = case (al_truthy(IsSym) andalso (not (Tok =:= "nil")) andalso (not (Tok =:= "t"))) of
                                    true -> al_put(Nmst0, 4, al_put(al_at(Nmst0, 4), Tok, true));
                                    false -> Nmst0
                                end,
                                xal_scan_loop(S, E, N, Depth, nil, 8, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, Nmst_2);
                                false -> case (Hst =:= 7) of
                                    true -> Nmst0_1 = xal_push_decl_tok(MstTr, Tok),
                                    Nmst_3 = case (al_truthy(IsSym) andalso
                                        (Depth =:= al_wrap((Bdepth + 1))) andalso
                                        (not (Tok =:= "nil")) andalso
                                        (not (Tok =:= "t"))) of
                                        true -> al_put(Nmst0_1, 1, al_put(al_at(Nmst0_1, 1), Tok, true));
                                        false -> Nmst0_1
                                    end,
                                    xal_scan_loop(S, E, N, Depth, nil, 7, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, Nmst_3);
                                    false -> case (Hst =:= 8) of
                                        true -> xal_scan_loop(
                                            S,
                                            E,
                                            N,
                                            Depth,
                                            nil,
                                            8,
                                            0,
                                            "",
                                            0,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Nrefs,
                                            xal_push_decl_tok(MstTr, Tok)
                                        );
                                        false -> xal_scan_atom_tail(
                                            S,
                                            E,
                                            N,
                                            Depth,
                                            Hst,
                                            Hkind,
                                            Hname,
                                            Pc,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Nrefs,
                                            MstTr,
                                            IsSym,
                                            Tok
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

%% Classify an atom and collect its global and module-scoped references before dispatching its header state.
% local
% -spec xal_scan_atom(string(), integer(), integer(), integer(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list(), integer(), boolean(), integer()) -> list().
xal_scan_atom(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth, InMod, C) ->
    {values, E, HasUp} = case (C =:= 124) of
        true -> {values, xal_skip_bar_sym(S, al_wrap((I + 1)), N), nil};
        false -> xal_scan_lisp_atom(S, al_wrap((I + 1)), N, ((C >= 65) andalso (C =< 90)))
    end,
    IsDot = ((al_wrap((E - I)) =:= 1) andalso (C =:= 46)),
    IsInt = case (not al_truthy(IsDot)) of
        true ->
            case ((C =:= 45) orelse ((C >= 48) andalso (C =< 57))) of
                true ->
                    xal_is_int_slice(S, I, E);
                false -> nil
            end;
        false -> nil
    end,
    IsSym = ((not al_truthy(IsDot)) andalso (not al_truthy(IsInt))),
    RawTok = case (al_truthy(IsSym) orelse (not (Hst =:= 0))) of
        true ->
            case (C =:= 124) of
                true -> xal_bar_name(al_sub(S, I, E));
                false -> al_sub(S, I, E)
            end;
        false -> ""
    end,
    Tok = case al_truthy(HasUp) of
        true -> string:lowercase(RawTok);
        false -> RawTok
    end,
    IsUspl = case al_truthy(IsSym) of true -> (Tok =:= "unquote-splicing"); false -> nil end,
    Nrefs0 = case al_truthy(IsSym) of
        true -> al_put(Refs, Tok, true);
        false -> Refs
    end,
    Nrefs = case al_truthy(IsUspl) of
        true -> al_put(Nrefs0, "xa-std-proper-list-p", true);
        false -> Nrefs0
    end,
    MstTr0 = case al_truthy(IsSym) of
        true ->
            case al_truthy(InMod) of
                true -> al_put(Mst, 13, al_put(al_at(Mst, 13), Tok, true));
                false -> al_put(Mst, 12, al_put(al_at(Mst, 12), Tok, true))
            end;
        false -> Mst
    end,
    MstTr = case al_truthy(IsUspl) of
        true ->
            case al_truthy(InMod) of
                true -> al_put(MstTr0, 13, al_put(al_at(MstTr0, 13), "xa-std-proper-list-p", true));
                false -> al_put(MstTr0, 12, al_put(al_at(MstTr0, 12), "xa-std-proper-list-p", true))
            end;
        false -> MstTr0
    end,
    case (Hst =:= 0) of
        true -> xal_scan_loop(S, E, N, Depth, nil, 0, 0, "", 0, Defuns, Ldefuns, TopOrd, Nrefs, MstTr);
        false ->
            xal_scan_atom_head(
                S,
                E,
                N,
                Depth,
                Hst,
                Hkind,
                Hname,
                Pc,
                Defuns,
                Ldefuns,
                TopOrd,
                Nrefs,
                MstTr,
                IsSym,
                Tok,
                Bdepth,
                InMod,
                IsInt,
                C
            )
    end.

%% Single-pass tail-recursive Lisp scanner collecting defun arities, module exports, imports, refs, decl hashes, and !unique/cap masks.
% -spec xal_scan_loop(string(), integer(), integer(), integer(), boolean(), integer(), integer(), string(), integer(), xal_intmap(), xal_intmap(), list(xal_strintpair()), xal_uniqstrset(), list()) -> list().
xal_scan_loop(S, I, N, Depth, Tq, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst) ->
    CurMod = al_at(Mst, 0),
    InMod = (not (al_len(CurMod) =:= 0)),
    Bdepth = case al_truthy(InMod) of
        true -> 1;
        false -> 0
    end,
    case (I >= N) of
        true ->
            case al_truthy(InMod) of
                true ->
                    {values, D2, Ld2, To2, U2, C2} = xal_finalize_mod_defs_loop(
                        CurMod,
                        al_at(Mst, 1),
                        lists:reverse(al_at(Mst, 2)),
                        Defuns,
                        Ldefuns,
                        TopOrd,
                        al_at(Mst, 9),
                        al_at(Mst, 11)
                    ),
                    Mstb = al_put(Mst, 15, xal_t18c_mod_bor(CurMod, al_at(Mst, 1), al_at(Mst, 2), al_at(Mst, 15))),
                    Dh16 = xal_finish_scan_decls(U2, C2, Mstb),
                    Tr2 = xal_flush_mod_refs(Mst),
                    al_vec([
                        D2,
                        Ld2,
                        lists:reverse(To2),
                        Refs,
                        al_at(Mst, 4),
                        al_at(Mst, 5),
                        al_at(Mst, 3),
                        Dh16,
                        U2,
                        C2,
                        Tr2,
                        al_at(Mstb, 15)
                    ]);
                false ->
                    U2_1 = al_at(Mst, 9),
                    C2_1 = al_at(Mst, 11),
                    Dh16_1 = xal_finish_scan_decls(U2_1, C2_1, Mst),
                    al_vec([
                        Defuns,
                        Ldefuns,
                        lists:reverse(TopOrd),
                        Refs,
                        al_at(Mst, 4),
                        al_at(Mst, 5),
                        al_at(Mst, 3),
                        Dh16_1,
                        U2_1,
                        C2_1,
                        al_at(Mst, 12),
                        al_at(Mst, 15)
                    ])
            end;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_scan_loop(
                    S,
                    bytes_skip_ws(S, al_wrap((I + 1))),
                    N,
                    Depth,
                    Tq,
                    Hst,
                    Hkind,
                    Hname,
                    Pc,
                    Defuns,
                    Ldefuns,
                    TopOrd,
                    Refs,
                    Mst
                );
                false -> case (C =:= 59) of
                    true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                    Ni = case (Nl < 0) of
                        true -> N;
                        false -> al_wrap((Nl + 1))
                    end,
                    xal_scan_loop(S, Ni, N, Depth, Tq, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst);
                    false -> case (C =:= 34) of
                        true -> xal_scan_string(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth);
                        false -> case ((C =:= 39) orelse (C =:= 96) orelse (C =:= 44)) of
                            true -> xal_scan_quote(
                                S,
                                I,
                                N,
                                Depth,
                                Hst,
                                Hkind,
                                Hname,
                                Pc,
                                Defuns,
                                Ldefuns,
                                TopOrd,
                                Refs,
                                Mst,
                                Bdepth,
                                C,
                                InMod
                            );
                            false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                true -> xal_scan_vector(S, I, N, Depth, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth);
                                false -> case (C =:= 40) of
                                    true -> xal_scan_open(S, I, N, Depth, Tq, Hst, Hkind, Hname, Pc, Defuns, Ldefuns, TopOrd, Refs, Mst, Bdepth);
                                    false -> case (C =:= 41) of
                                        true -> xal_scan_close(
                                            S,
                                            I,
                                            N,
                                            Depth,
                                            Hst,
                                            Hkind,
                                            Hname,
                                            Pc,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Refs,
                                            Mst,
                                            Bdepth,
                                            InMod,
                                            CurMod
                                        );
                                        false -> xal_scan_atom(
                                            S,
                                            I,
                                            N,
                                            Depth,
                                            Hst,
                                            Hkind,
                                            Hname,
                                            Pc,
                                            Defuns,
                                            Ldefuns,
                                            TopOrd,
                                            Refs,
                                            Mst,
                                            Bdepth,
                                            InMod,
                                            C
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
% -spec xal_skip_shebang(string(), integer()) -> integer().
xal_skip_shebang(S, N) ->
    case ((N >= 2) andalso (al_at(S, 0) =:= 35) andalso (al_at(S, 1) =:= 33)) of
        true ->
            Nl = bytes_find_byte(S, 2, 10),
            case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end;
        false -> 0
    end.

%% Run the single-pass signature scanner over a source string to produce module/signature metadata.
% -spec xal_scan_sigs(string()) -> list().
xal_scan_sigs(Src) ->
    N = al_len(Src),
    xal_scan_loop(
        Src,
        xal_skip_shebang(Src, N),
        N,
        0,
        nil,
        0,
        0,
        "",
        0,
        #{},
        #{},
        nil,
        #{},
        al_vec(["", #{}, nil, #{}, #{}, #{}, nil, 0, 0, #{}, 0, #{}, #{}, #{}, 0, #{}])
    ).

%% Pack ordered (name . arity) public definitions into binary [u32 slen, name, u32 arity] records.
% -spec xal_pack_top_ord_loop(list(xal_strintpair()), xal_strlist()) -> string().
xal_pack_top_ord_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            P = al_car(Xs),
            Nm = al_car(P),
            Ar = al_cdr(P),
            xal_pack_top_ord_loop(al_cdr(Xs), [bytes_u32(Ar) | [Nm | al_cons(bytes_u32(al_len(Nm)), Acc)]])
    end.

%% Pack candidate external symbol references (excluding locally defined functions) for dependency resolution.
% -spec xal_pack_ext_cands_loop(xal_strlist(), xal_intmap(), xal_intmap(), xal_strset(), xal_strset(), xal_strlist()) -> string().
xal_pack_ext_cands_loop(Keys, Defuns, Ldefuns, ModRaw, TopRefs, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            K = al_car(Keys),
            case (maps:is_key(K, Defuns) orelse
                maps:is_key(K, Ldefuns) orelse
                (maps:is_key(K, ModRaw) andalso (not maps:is_key(K, TopRefs)))) of
                true -> xal_pack_ext_cands_loop(al_cdr(Keys), Defuns, Ldefuns, ModRaw, TopRefs, Acc);
                false ->
                    xal_pack_ext_cands_loop(
                        al_cdr(Keys),
                        Defuns,
                        Ldefuns,
                        ModRaw,
                        TopRefs,
                        [K | al_cons(bytes_u32(al_len(K)), Acc)]
                    )
            end
    end.

%% Pack referenced symbols pruned by local defuns/module-locals so XIF meta lookup still sees sibling type names.
% -spec xal_pack_pruned_refs_loop(xal_strlist(), xal_intmap(), xal_intmap(), xal_strset(), xal_strset(), xal_strlist()) -> string().
xal_pack_pruned_refs_loop(Keys, Defuns, Ldefuns, ModRaw, TopRefs, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            K = al_car(Keys),
            case (maps:is_key(K, Defuns) orelse
                maps:is_key(K, Ldefuns) orelse
                (maps:is_key(K, ModRaw) andalso (not maps:is_key(K, TopRefs)))) of
                true ->
                    xal_pack_pruned_refs_loop(
                        al_cdr(Keys),
                        Defuns,
                        Ldefuns,
                        ModRaw,
                        TopRefs,
                        [K | al_cons(bytes_u32(al_len(K)), Acc)]
                    );
                false -> xal_pack_pruned_refs_loop(al_cdr(Keys), Defuns, Ldefuns, ModRaw, TopRefs, Acc)
            end
    end.

%% Pack external module import names (excluding inline-defined modules) into binary records.
% -spec xal_pack_imports_loop(xal_strlist(), xal_strset(), xal_strlist()) -> string().
xal_pack_imports_loop(Keys, SelfMods, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            K = al_car(Keys),
            case maps:is_key(K, SelfMods) of
                true -> xal_pack_imports_loop(al_cdr(Keys), SelfMods, Acc);
                false -> xal_pack_imports_loop(al_cdr(Keys), SelfMods, [K | al_cons(bytes_u32(al_len(K)), Acc)])
            end
    end.

%% Compact cached signature summary vec (12 slots: top-ord, ext-cands, imports, decls-h16, uniq-bin, cap-bin, pruned-refs, bor-bin):
%% 0:size 1:mtime 2:sig-entry-hash 3:has-std-parse 4:top-ord-bin 5:ext-cands-bin 6:imports-bin 7:decls-h16 8:uniq-bin 9:cap-bin 10:pruned-refs-bin
%% 11:bor-bin (Wave-T18 exported `&` borrow masks)
%% Scanner-semantics version mixed into XSG8 entry hashes and XPL2 plan keys; bump whenever xal-scan-sigs changes.
% -spec xal_sig_scanner_ver() -> string().
xal_sig_scanner_ver() ->
    "xsg8-scan-v10".

%% Mix the active signature scanner version with a source file's SHA-256 so scanner upgrades invalidate stale _sigs_v8.bin entries.
% -spec xal_sig_entry_hash(string()) -> string().
xal_sig_entry_hash(SrcHash16) ->
    xal_hash16_multi([xal_sig_scanner_ver(), SrcHash16]).

%% Scan a source file inside a temporary arena and pack its 12-slot XSG8 cached signature summary vector.
% -spec xal_scan_summary(string(), any(), any(), string()) -> list().
xal_scan_summary(Src, Sz, Mt, Hash16) ->
    % with-arena
    Sig = xal_scan_sigs(Src),
    Defuns = al_at(Sig, 0),
    Ldefuns = al_at(Sig, 1),
    TopOrd = al_at(Sig, 2),
    Refs = al_at(Sig, 3),
    Imports = al_at(Sig, 4),
    SelfMods = al_at(Sig, 5),
    ModRaw = al_at(Sig, 6),
    Dbin = al_at(Sig, 7),
    Ubin = xal_pack_u64_map(al_at(Sig, 8)),
    CbinCaps = xal_pack_u64_map(al_at(Sig, 9)),
    HasStd = (maps:is_key("xa-std-parse-lisp", Defuns) orelse maps:is_key("xa-std-parse-lisp", Ldefuns)),
    Tbin = xal_pack_top_ord_loop(TopOrd, nil),
    RefKeys = xal_sort_str_list(maps:keys(Refs)),
    Cbin = xal_pack_ext_cands_loop(RefKeys, Defuns, Ldefuns, ModRaw, al_at(Sig, 10), nil),
    Pbin = xal_pack_pruned_refs_loop(RefKeys, Defuns, Ldefuns, ModRaw, al_at(Sig, 10), nil),
    Ibin = xal_pack_imports_loop(xal_sort_str_list(maps:keys(Imports)), SelfMods, nil),
    al_vec([
        Sz,
        Mt,
        xal_sig_entry_hash(Hash16),
        HasStd,
        Tbin,
        Cbin,
        Ibin,
        Dbin,
        Ubin,
        CbinCaps,
        Pbin,
        xal_pack_u64_map(al_at(Sig, 11))
    ]).

%% Binary Sig Cache (_sigs_v8.bin, magic "XSG8": zero-decode-loop O(1) entry slicing!)
%% Serialize sorted signature cache map entries into the XSG8 binary blob.
% -spec xal_enc_sig_entries(xal_strlist(), xal_vecmap(), xal_strlist()) -> string().
xal_enc_sig_entries(Keys, Cmap, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            P = al_car(Keys),
            Ent = maps:get(P, Cmap, nil),
            Sz = al_at(Ent, 0),
            Mt = al_at(Ent, 1),
            H16 = al_at(Ent, 2),
            Hstd = case al_truthy(al_at(Ent, 3)) of
                true -> 1;
                false -> 0
            end,
            Tbin = al_at(Ent, 4),
            Cbin = al_at(Ent, 5),
            Ibin = al_at(Ent, 6),
            Dbin = al_at(Ent, 7),
            Ubin = al_at(Ent, 8),
            Cpbin = al_at(Ent, 9),
            Pbin = al_at(Ent, 10),
            Bbin = xal_t18c_sum_bor(Ent),
            A1 = [P | al_cons(bytes_u32(al_len(P)), Acc)],
            _Th1 = [bytes_u32(Hstd) | [H16 | [bytes_u64(Mt) | al_cons(bytes_u64(Sz), A1)]]],
            _Th2 = al_cons(bytes_u32(al_len(Tbin)), _Th1),
            _Th3 = al_cons(Tbin, _Th2),
            _Th4 = al_cons(bytes_u32(al_len(Cbin)), _Th3),
            _Th5 = al_cons(Cbin, _Th4),
            _Th6 = al_cons(bytes_u32(al_len(Ibin)), _Th5),
            _Th7 = al_cons(Ibin, _Th6),
            _Th8 = al_cons(bytes_u32(al_len(Dbin)), _Th7),
            _Th9 = al_cons(Dbin, _Th8),
            _Th10 = al_cons(bytes_u32(al_len(Ubin)), _Th9),
            _Th11 = al_cons(Ubin, _Th10),
            _Th12 = al_cons(bytes_u32(al_len(Cpbin)), _Th11),
            _Th13 = al_cons(Cpbin, _Th12),
            _Th14 = al_cons(bytes_u32(al_len(Pbin)), _Th13),
            _Th15 = al_cons(Pbin, _Th14),
            _Th16 = al_cons(bytes_u32(al_len(Bbin)), _Th15),
            _Th17 = al_cons(Bbin, _Th16),
            xal_enc_sig_entries(al_cdr(Keys), Cmap, _Th17)
    end.

%% Atomically write and HMAC-sign the _sigs_v8.bin (XSG8) signature cache file.
% !caps: (!io !fs)
% -spec xal_save_sig_cache(string(), string(), xal_vecmap()) -> boolean().
xal_save_sig_cache(Key, CachePath, Cmap) ->
    Keys = xal_sort_str_list(maps:keys(Cmap)),
    Hdr = [bytes_u32(xal_list_len(Keys)), "XSG8"],
    Blob = xal_enc_sig_entries(Keys, Cmap, Hdr),
    xal_atomic_write_auth(Key, Blob, CachePath, 420, "sigs").

%% Decode XSG8 binary signature cache entries into a path->summary-vector map with strict bounds checking.
% -spec xal_dec_sig_entries(string(), integer(), integer(), integer(), xal_uniqvecmap()) -> xal_uniqvecmap().
xal_dec_sig_entries(Buf, Pos, N, Rem, Cmap) ->
    case (Rem =< 0) of
        true -> case (Pos =:= N) of
            true -> Cmap;
            false -> error("Trailing bytes in XSG8 sig cache")
        end;
        false -> case (Pos >= N) of
            true -> error("Truncated XSG8 sig cache");
            false -> {values, P, P1} = xal_read_str_at(Buf, Pos),
            Sz = xal_read_u64_at(Buf, P1),
            Mt = xal_read_u64_at(Buf, al_wrap((P1 + 8))),
            H16 = xal_read_slice_at(Buf, al_wrap((P1 + 16)), 64, "XSG8 hash16"),
            Hstd = (not (xal_read_u32_at(Buf, al_wrap((P1 + 80))) =:= 0)),
            Tl = xal_read_u32_at(Buf, al_wrap((P1 + 84))),
            T0 = al_wrap((P1 + 88)),
            Tbin = xal_read_slice_at(Buf, T0, Tl, "XSG8 top-ord"),
            T1 = al_wrap((T0 + Tl)),
            Cl = xal_read_u32_at(Buf, T1),
            C0 = al_wrap((T1 + 4)),
            Cbin = xal_read_slice_at(Buf, C0, Cl, "XSG8 ext-cands"),
            C1 = al_wrap((C0 + Cl)),
            Il = xal_read_u32_at(Buf, C1),
            I0 = al_wrap((C1 + 4)),
            Ibin = xal_read_slice_at(Buf, I0, Il, "XSG8 imports"),
            I1 = al_wrap((I0 + Il)),
            Dl = xal_read_u32_at(Buf, I1),
            D0 = al_wrap((I1 + 4)),
            Dbin = xal_read_slice_at(Buf, D0, Dl, "XSG8 decls"),
            D1 = al_wrap((D0 + Dl)),
            Ul = xal_read_u32_at(Buf, D1),
            U0 = al_wrap((D1 + 4)),
            Ubin = xal_read_slice_at(Buf, U0, Ul, "XSG8 uniqs"),
            U1 = al_wrap((U0 + Ul)),
            Cpl = xal_read_u32_at(Buf, U1),
            Cp0 = al_wrap((U1 + 4)),
            Cpbin = xal_read_slice_at(Buf, Cp0, Cpl, "XSG8 caps"),
            Cp1 = al_wrap((Cp0 + Cpl)),
            Pl = xal_read_u32_at(Buf, Cp1),
            P0 = al_wrap((Cp1 + 4)),
            Pbin = xal_read_slice_at(Buf, P0, Pl, "XSG8 pruned-refs"),
            P2 = al_wrap((P0 + Pl)),
            Bl = xal_read_u32_at(Buf, P2),
            B0 = al_wrap((P2 + 4)),
            Bbin = xal_read_slice_at(Buf, B0, Bl, "XSG8 borrows"),
            B1 = al_wrap((B0 + Bl)),
            xal_dec_sig_entries(
                Buf,
                B1,
                N,
                al_wrap((Rem - 1)),
                al_put(Cmap, P, al_vec([Sz, Mt, H16, Hstd, Tbin, Cbin, Ibin, Dbin, Ubin, Cpbin, Pbin, Bbin]))
            )
        end
    end.

%% Authenticate via HMAC-SHA256 and decode the XSG8 signature cache, returning an empty map on miss.
% !caps: (!fs-ro !try)
% -spec xal_load_sig_cache(string(), string()) -> xal_vecmap().
xal_load_sig_cache(Key, CachePath) ->
    Buf = xal_read_authentic(Key, CachePath),
    case (Buf =:= nil orelse Buf =:= []) of
        true -> #{};
        false -> case (al_len(Buf) < 8) of
            true -> error("Truncated XSG8 sig cache header");
            false -> case (not al_truthy(string_eq_at(Buf, 0, "XSG8"))) of
                true -> error("Invalid XSG8 sig cache header");
                false -> Cnt = xal_read_u32_at(Buf, 4),
                case ((Cnt < 0) orelse (Cnt > 1000000)) of
                    true -> error("Invalid XSG8 sig cache entry count");
                    false ->
                        R = al_try(fun() -> xal_dec_sig_entries(Buf, 8, al_len(Buf), Cnt, #{}) end),
                        case (al_at(R, 0) =:= ok) of
                            true -> al_at(R, 1);
                            false -> #{}
                        end
                end
            end
        end
    end.

%% Format externs alist
%% Format extern signature alist entries (arity plus optional uniqueness and capability masks) as safely quoted S-expression strings.
% -spec xal_fmt_extern_items(list(xal_stranypair()), xal_strlist()) -> xal_strlist().
xal_fmt_extern_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Xs),
            Nm = format_sexp(al_car(E)),
            V = al_cdr(E),
            Item = case (is_list(V) andalso V =/= []) of
                true ->
                    Ar = al_car(V),
                    Rest = al_cdr(V),
                    case ((is_list(Rest) andalso Rest =/= []) andalso al_pairp(al_cdr(Rest))) of
                        true -> bytes_concat(
                            [
                                "(",
                                Nm,
                                " ",
                                al_str(Ar),
                                " ",
                                al_str(al_car(Rest)),
                                " ",
                                al_str(al_car(al_cdr(Rest))),
                                " . ",
                                al_str(al_cdr(al_cdr(Rest))),
                                ")"
                            ]
                        );
                        false -> case (is_list(Rest) andalso Rest =/= []) of
                            true -> bytes_concat(["(", Nm, " ", al_str(Ar), " ", al_str(al_car(Rest)), " . ", al_str(al_cdr(Rest)), ")"]);
                            false -> bytes_concat(["(", Nm, " ", al_str(Ar), " . ", al_str(Rest), ")"])
                        end
                    end;
                false -> bytes_concat(["(", Nm, " . ", al_str(V), ")"])
            end,
            xal_fmt_extern_items(al_cdr(Xs), al_cons(Item, Acc))
    end.

%% Render the externs signature list written to temporary compiler externs files.
% -spec xal_format_externs(list(xal_stranypair())) -> string().
xal_format_externs(Externs) ->
    case (Externs =:= nil orelse Externs =:= []) of
        true -> "()\n";
        false -> bytes_concat(["(", string_join(xal_fmt_extern_items(Externs, nil), " "), ")\n"])
    end.

%% Parse non-comment manifest lines, resolving each entry relative to CWD or the manifest directory.
% !caps: (!fs-ro !try)
% -spec xal_read_manifest_loop(string(), integer(), integer(), string(), xal_strlist()) -> any().
xal_read_manifest_loop(Text, Pos, N, ManDir, Acc) ->
    case (Pos >= N) of
        true -> {values, lists:reverse(Acc), nil};
        false ->
            Nl = bytes_find_byte(Text, Pos, 10),
            RawEnd = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            L0 = xal_skip_ws_l(Text, Pos, RawEnd),
            L1 = xal_trim_ws_r(Text, L0, RawEnd),
            case ((L0 >= L1) orelse (al_at(Text, L0) =:= 35)) of
                true -> xal_read_manifest_loop(Text, Nxt, N, ManDir, Acc);
                false ->
                    Line = al_sub(Text, L0, L1),
                    case al_truthy(xal_reg_stat_p(xal_stat_quiet(Line))) of
                        true -> xal_read_manifest_loop(Text, Nxt, N, ManDir, al_cons(Line, Acc));
                        false ->
                            Rel = xal_path_join(ManDir, Line),
                            case al_truthy(xal_reg_stat_p(xal_stat_quiet(Rel))) of
                                true -> xal_read_manifest_loop(Text, Nxt, N, ManDir, al_cons(Rel, Acc));
                                false -> {values, nil, ("Manifest entry not found or not a regular file: " ++ Line)}
                            end
                    end
            end
    end.

%% Cross-file duplicate top-level definitions (`def`/`defun`/`def-`/`defun-local` directly at file level; forms inside
%% `module` are namespaced and never collide) are a compile error in every build mode. Repeats inside one file keep
%% their historical meaning (the later definition wins). Unparsable files are left to the compiler to diagnose.
%% The linker gives each file its own scope for `def-`/`defun-local` helpers (a private helper may shadow a public name of
%% another file inside its own unit), so only two PUBLIC definitions of one name in different files are an error here
%% (the whole-program CLI path rejects private collisions too, since it has one flat scope).
%% Extract (name . is-public) from a top-level def/defun/def-/defun-local form (plain or generic), or nil otherwise.
xal_dup_def_name(F) ->
    case ((is_list(F) andalso F =/= []) andalso
        al_pairp(al_cdr(F)) andalso
        is_atom(al_car(F)) andalso
        ((al_str(al_car(F)) =:= "def") orelse
            (al_str(al_car(F)) =:= "defun") orelse
            (al_str(al_car(F)) =:= "def-") orelse
            (al_str(al_car(F)) =:= "defun-local"))) of
        true ->
            Hdr = al_nth(1, F),
            Nm = case is_atom(Hdr) of
                true -> Hdr;
                false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso is_atom(al_car(Hdr))) of
                    true -> al_car(Hdr);
                    false -> nil
                end
            end,
            case al_truthy(Nm) of
                true -> al_cons(al_str(Nm), ((al_str(al_car(F)) =:= "def") orelse (al_str(al_car(F)) =:= "defun")));
                false -> nil
            end;
        false -> nil
    end.

%% Parse and check a list of manifest source files for cross-file duplicate definitions.
% !caps: (!fs-ro !try)
% -spec xal_dup_scan_files(xal_strlist(), #{string() => {string(), any()}}, boolean()) -> any().
xal_dup_scan_files(Paths, Seen, Strict) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            Src = xal_read_input(al_car(Paths)),
            case (Src =:= nil orelse Src =:= []) of
                true -> ("Cannot read source during duplicate check: " ++ al_car(Paths));
                false ->
                    Pr = xal_dup_parse(Src),
                    R = case al_truthy(al_car(Pr)) of
                        true -> xal_dup_merge_one(xal_dup_extract_defs(al_cdr(Pr), nil), al_car(Paths), Seen, Strict);
                        false -> Seen
                    end,
                    case is_list(R) of
                        true -> R;
                        false -> xal_dup_scan_files(al_cdr(Paths), R, Strict)
                    end
            end
    end.

%% Parse Alien source via pure try-parse-lisp for duplicate-definition checking, returning (nil . nil) on parse error.
% -spec xal_dup_parse(string()) -> {boolean(), list(any())}.
xal_dup_parse(Src) ->
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true -> al_cons(true, al_at(R, 1));
        false -> [nil]
    end.

%% Extract `(name . is-pub)` top-level definition entries from parsed forms in source order.
xal_dup_extract_defs(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = xal_dup_def_name(al_car(Forms)),
            xal_dup_extract_defs(
                al_cdr(Forms),
                case al_truthy(D) of
                    true -> al_cons(D, Acc);
                    false -> Acc
                end
            )
    end.

%% Skip a double-quoted string returning the index after its closing quote, or -1 if unterminated.
xal_dup_skip_str(S, I, N) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case (C =:= 34) of
                true -> al_wrap((I + 1));
                false -> case (C =:= 92) of
                    true -> case (al_wrap((I + 1)) >= N) of
                        true -> -1;
                        false -> xal_dup_skip_str(S, al_wrap((I + 2)), N)
                    end;
                    false -> xal_dup_skip_str(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Skip a '|...|' escaped symbol returning the index after its closing bar, or -1 if unterminated.
xal_dup_skip_bar(S, I, N) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case (C =:= 124) of
                true -> al_wrap((I + 1));
                false -> case (C =:= 92) of
                    true -> case (al_wrap((I + 1)) >= N) of
                        true -> -1;
                        false -> xal_dup_skip_bar(S, al_wrap((I + 2)), N)
                    end;
                    false -> xal_dup_skip_bar(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Fast zero-AST depth-0 scanner extracting top-level `(def|defun|def-|defun-local name ...)` entries,
%% returning `(t . defs)` or `(nil . nil)` when rare escapes, `#(`, dotted pairs, dangling quotes, or syntax require full `parse-lisp` fallback.
xal_dup_fast_loop(S, I, N, Depth, St, IsPub, Qp, Acc) ->
    case (I >= N) of
        true ->
            case ((Depth =:= 0) andalso (not al_truthy(Qp))) of
                true -> al_cons(true, lists:reverse(Acc));
                false -> [nil]
            end;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_dup_fast_loop(S, bytes_skip_ws(S, al_wrap((I + 1))), N, Depth, St, IsPub, Qp, Acc);
                false -> case (C < 32) of
                    true -> [nil];
                    false -> case (C =:= 59) of
                        true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                        xal_dup_fast_loop(
                            S,
                            case (Nl < 0) of
                                true -> N;
                                false -> al_wrap((Nl + 1))
                            end,
                            N,
                            Depth,
                            St,
                            IsPub,
                            Qp,
                            Acc
                        );
                        false -> case (C =:= 34) of
                            true -> Ni = xal_dup_skip_str(S, al_wrap((I + 1)), N),
                            case (Ni < 0) of
                                true -> [nil];
                                false ->
                                    xal_dup_fast_loop(
                                        S,
                                        Ni,
                                        N,
                                        Depth,
                                        case ((St =:= 1) orelse (St =:= 2)) of
                                            true -> 0;
                                            false -> St
                                        end,
                                        case ((St =:= 1) orelse (St =:= 2)) of
                                            true -> nil;
                                            false -> IsPub
                                        end,
                                        nil,
                                        Acc
                                    )
                            end;
                            false -> case (C =:= 124) of
                                true -> case ((St =:= 1) orelse (St =:= 2)) of
                                    true -> [nil];
                                    false ->
                                        Ni_1 = xal_dup_skip_bar(S, al_wrap((I + 1)), N),
                                        case (Ni_1 < 0) of
                                            true -> [nil];
                                            false -> xal_dup_fast_loop(S, Ni_1, N, Depth, St, IsPub, nil, Acc)
                                        end
                                end;
                                false -> case ((C =:= 39) orelse (C =:= 96)) of
                                    true -> case ((St =:= 1) orelse (St =:= 2) orelse (Depth =:= 0)) of
                                        true -> [nil];
                                        false -> xal_dup_fast_loop(S, al_wrap((I + 1)), N, Depth, St, IsPub, true, Acc)
                                    end;
                                    false -> case (C =:= 44) of
                                        true -> case ((St =:= 1) orelse (St =:= 2) orelse (Depth =:= 0)) of
                                            true -> [nil];
                                            false ->
                                                Ni_2 = case ((al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                                    true -> al_wrap((I + 2));
                                                    false -> al_wrap((I + 1))
                                                end,
                                                xal_dup_fast_loop(S, Ni_2, N, Depth, St, IsPub, true, Acc)
                                        end;
                                        false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 40)) of
                                            true -> [nil];
                                            false -> case (C =:= 40) of
                                                true -> case (Depth =:= 0) of
                                                    true -> xal_dup_fast_loop(S, al_wrap((I + 1)), N, 1, 1, nil, nil, Acc);
                                                    false -> case (St =:= 2) of
                                                        true -> [nil];
                                                        false -> xal_dup_fast_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), 0, nil, nil, Acc)
                                                    end
                                                end;
                                                false -> case (C =:= 41) of
                                                    true -> case ((Depth =< 0) orelse al_truthy(Qp)) of
                                                        true -> [nil];
                                                        false -> xal_dup_fast_loop(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)), 0, nil, nil, Acc)
                                                    end;
                                                    false -> E = bytes_scan_atom(S, al_wrap((I + 1))),
                                                    case ((al_wrap((E - I)) =:= 1) andalso (C =:= 46)) of
                                                        true -> [nil];
                                                        false -> case (St =:= 1) of
                                                            true -> Tok = string:lowercase(al_sub(S, I, E)),
                                                            case ((Tok =:= "def") orelse (Tok =:= "defun")) of
                                                                true -> xal_dup_fast_loop(S, E, N, Depth, 2, true, nil, Acc);
                                                                false -> case ((Tok =:= "def-") orelse (Tok =:= "defun-local")) of
                                                                    true -> xal_dup_fast_loop(S, E, N, Depth, 2, nil, nil, Acc);
                                                                    false -> xal_dup_fast_loop(S, E, N, Depth, 0, nil, nil, Acc)
                                                                end
                                                            end;
                                                            false -> case (St =:= 2) of
                                                                true -> Nm = string:lowercase(al_sub(S, I, E)),
                                                                case ((al_len(Nm) =:= 0) orelse
                                                                    (C =:= 35) orelse
                                                                    (Nm =:= ".") orelse
                                                                    (Nm =:= "nil") orelse
                                                                    ((C >= 48) andalso (C =< 57)) orelse
                                                                    (((C =:= 45) orelse (C =:= 43)) andalso
                                                                        (al_len(Nm) > 1) andalso
                                                                        ((al_at(S, al_wrap((I + 1))) =:= 46) orelse
                                                                            ((al_at(S, al_wrap((I + 1))) >= 48) andalso (al_at(S, al_wrap((I + 1))) =< 57))))) of
                                                                    true -> [nil];
                                                                    false -> xal_dup_fast_loop(S, E, N, Depth, 0, nil, nil, al_cons(al_cons(Nm, IsPub), Acc))
                                                                end;
                                                                false -> xal_dup_fast_loop(S, E, N, Depth, 0, nil, nil, Acc)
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
                    end
                end
            end
    end.

%% Extract top-level def entries using the zero-AST fast scanner, falling back to full `parse-lisp` on rare syntax.
% !caps: !try
xal_dup_defs_for_src(Src) ->
    N = al_len(Src),
    Start = xal_skip_shebang(Src, N),
    Fr = xal_dup_fast_loop(Src, Start, N, 0, 0, nil, nil, nil),
    case al_truthy(al_car(Fr)) of
        true -> al_cdr(Fr);
        false ->
            Pr = xal_dup_parse(Src),
            case al_truthy(al_car(Pr)) of
                true -> xal_dup_extract_defs(al_cdr(Pr), nil);
                false -> nil
            end
    end.

%% Actor worker scanning manifest source files in parallel to extract top-level definition lists (catching I/O errors cleanly).
% !caps: (!fs-ro !actors !try)
xal_dup_worker_loop(Parent) ->
    Cont = receive
        nil -> nil;
        Job -> Src = xal_read_input(al_cdr(Job)),
        case (Src =:= nil orelse Src =:= []) of
            true -> (Parent ! al_vec([err, self(), al_car(Job), ("Cannot read " ++ al_cdr(Job))]));
            false -> (Parent ! al_vec([ok, self(), al_car(Job), xal_dup_defs_for_src(Src)]))
        end,
        true
    end,
    case al_truthy(Cont) of
        true -> xal_dup_worker_loop(Parent);
        false -> nil
    end.

%% Spawn n actor workers for parallel duplicate-definition parsing.
% !caps: (!fs-ro !actors !try)
xal_spawn_dup_workers(Parent, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xal_spawn_dup_workers(
                Parent,
                al_wrap((N - 1)),
                al_cons(spawn(fun() -> xal_dup_worker_loop(Parent) end), Acc)
            )
    end.

%% Coordinator loop feeding indexed file paths to duplicate-scan workers, draining cleanly on worker errors.
% !caps: !actors
xal_dup_pool_loop(RemJobs, Pending, ResMap, FirstErr) ->
    case (Pending =< 0) of
        true -> {values, ResMap, FirstErr};
        false ->
            Msg = receive
                {al_vec, [ok, Wpid, Idx, Defs]} -> al_vec([ok, Wpid, Idx, Defs]);
                {al_vec, [err, Wpid_1, Idx_1, Err]} -> al_vec([err, Wpid_1, Idx_1, Err])
            end,
            Tag = al_at(Msg, 0),
            Wpid_2 = al_at(Msg, 1),
            Idx_2 = al_at(Msg, 2),
            Val = al_at(Msg, 3),
            Nerr = case ((FirstErr =:= nil orelse FirstErr =:= []) andalso (Tag =:= err)) of
                true ->
                    case is_list(Val) of
                        true -> Val;
                        false -> format_sexp(Val)
                    end;
                false -> FirstErr
            end,
            Nmap = case (Tag =:= ok) of
                true -> al_put(ResMap, Idx_2, Val);
                false -> ResMap
            end,
            case ((RemJobs =:= nil orelse RemJobs =:= []) orelse (not (Nerr =:= nil orelse Nerr =:= []))) of
                true ->
                    (Wpid_2 ! nil),
                    xal_dup_pool_loop(nil, al_wrap((Pending - 1)), Nmap, Nerr);
                false ->
                    (Wpid_2 ! al_car(RemJobs)),
                    xal_dup_pool_loop(al_cdr(RemJobs), Pending, Nmap, Nerr)
            end
    end.

%% Merge one file's extracted `(name . is-pub)` list into `seen`, returning an error string on collision. A source
%% definition taking the `__xat_` namespace the trait lowering owns is refused outright: it would stand in for an
%% impl helper or specialization another unit links against.
xal_dup_merge_one(Defs, Path, Seen, Strict) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Seen;
        false ->
            D = al_car(Defs),
            Nm = al_car(D),
            Prev = maps:get(Nm, Seen, nil),
            PubPath = case al_truthy(Prev) of
                true -> al_cdr(Prev);
                false -> nil
            end,
            case (string_find(string:lowercase(Nm), "__xat_", 0) >= 0) of
                true -> ("Link error: forbidden internal compiler name " ++ string:lowercase(Nm) ++ " in " ++ Path ++ ": the __xat_ prefix is reserved for trait lowering");
                false -> case (al_truthy(Strict) andalso al_truthy(Prev) andalso (not (al_car(Prev) =:= Path))) of
                    true -> ("Duplicate definition of " ++ Nm ++ " (in " ++ al_car(Prev) ++ " and " ++ Path ++ ")");
                    false -> case (al_truthy(al_cdr(D)) andalso al_truthy(PubPath) andalso (not (PubPath =:= Path))) of
                        true -> ("Duplicate definition of " ++ Nm ++ " (in " ++ PubPath ++ " and " ++ Path ++ ")");
                        false -> xal_dup_merge_one(
                            al_cdr(Defs),
                            Path,
                            al_put(Seen, Nm, al_cons(case al_truthy(Prev) of
                                true -> al_car(Prev);
                                false -> Path
                            end, case al_truthy(al_cdr(D)) of
                                true -> case PubPath of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Path end;
                                false -> PubPath
                            end)),
                            Strict
                        )
                    end
                end
            end
    end.

%% Merge per-file extracted definition lists in deterministic manifest order to detect cross-file duplicates.
xal_dup_merge_all(Paths, Idx, ResMap, Seen, Strict) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            R = xal_dup_merge_one(maps:get(Idx, ResMap, nil), al_car(Paths), Seen, Strict),
            case is_list(R) of
                true -> R;
                false -> xal_dup_merge_all(al_cdr(Paths), al_wrap((Idx + 1)), ResMap, R, Strict)
            end
    end.

%% Check manifest source files for cross-file duplicate public definitions, reusing preloaded src-map and avoiding actor overhead on small manifests.
% !caps: (!fs-ro !try)
xal_dup_scan_srcs_seq(Paths, Idx, SrcMap, Seen, Strict) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            P = al_car(Paths),
            Cached = case al_truthy(SrcMap) of
                true -> maps:get(Idx, SrcMap, nil);
                false -> nil
            end,
            Src = case Cached of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_input(P)
            end,
            case (Src =:= nil orelse Src =:= []) of
                true -> ("Cannot read source during duplicate check: " ++ P);
                false ->
                    R = xal_dup_merge_one(xal_dup_defs_for_src(Src), P, Seen, Strict),
                    case is_list(R) of
                        true -> R;
                        false -> xal_dup_scan_srcs_seq(al_cdr(Paths), al_wrap((Idx + 1)), SrcMap, R, Strict)
                    end
            end
    end.

%% Check manifest source files for cross-file duplicate public definitions, fast-pathing in-memory src-map sequentially.
% !caps: (!fs-ro !actors !try)
xal_manifest_dup_err_with_srcs(Paths, Workers, SrcMap) ->
    case ((not (SrcMap =:= nil orelse SrcMap =:= [])) orelse
        (Workers =< 1) orelse
        (Paths =:= nil orelse Paths =:= []) orelse
        al_null(al_cdr(Paths))) of
        true -> xal_dup_scan_srcs_seq(Paths, 0, SrcMap, #{}, nil);
        false -> xal_manifest_dup_err_par(Paths, Workers)
    end.

%% Check manifest source files for cross-file duplicate public definitions in parallel when workers > 1.
% !caps: (!fs-ro !actors !try)
xal_manifest_dup_err_par(Paths, Workers) ->
    case ((Workers =< 1) orelse (Paths =:= nil orelse Paths =:= []) orelse al_null(al_cdr(Paths))) of
        true -> xal_dup_scan_files(Paths, #{}, nil);
        false ->
            Jobs = xal_mk_idx_path_jobs(Paths, 0, nil),
            Nw = xal_min2(Workers, xal_list_len(Jobs)),
            Pids = xal_spawn_dup_workers(self(), Nw, nil),
            {values, Rem, Pend} = xal_dispatch_init(Pids, Jobs, 0),
            {values, ResMap, Werr} = xal_dup_pool_loop(Rem, Pend, #{}, nil),
            case (not (Werr =:= nil orelse Werr =:= [])) of
                true -> ("Cannot read source during duplicate check: " ++ Werr);
                false -> xal_dup_merge_all(Paths, 0, ResMap, #{}, nil)
            end
    end.

%% Read and resolve all source file paths from a regular Alien manifest file.
% !caps: (!fs-ro !try)
% -spec xal_read_manifest(string()) -> any().
xal_read_manifest(ManifestPath) ->
    Text = xal_read_regular(ManifestPath),
    case (Text =:= nil orelse Text =:= []) of
        true -> {values, nil, ("Manifest file not found or unreadable: " ++ ManifestPath)};
        false -> xal_read_manifest_loop(Text, 0, al_len(Text), xal_path_dirname(ManifestPath), nil)
    end.

%% Construct the 64-byte ELF64 ET_EXEC header for x86-64 (EM_X86_64) or AArch64 (EM_AARCH64).
% -spec xal_pack_ehdr_arch(integer(), boolean()) -> string().
xal_pack_ehdr_arch(EntryVa, IsA64) ->
    bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(2),
            bytes_byte(1),
            bytes_byte(1),
            bytes_byte(0),
            bytes_u64(0),
            bytes_u32(
                case al_truthy(IsA64) of
                    true -> 11993090;
                    false -> 4063234
                end
            ),
            bytes_u32(1),
            bytes_u64(EntryVa),
            bytes_u64(64),
            bytes_u64(0),
            bytes_u32(0),
            bytes_u32(3670080),
            bytes_u32(2),
            bytes_u32(0)
        ]
    ).

%% Construct a 56-byte PT_LOAD ELF64 program header with explicit alignment (4 KiB x86-64, 64 KiB AArch64).
% -spec xal_pack_phdr_align(integer(), integer(), integer(), integer(), integer(), integer()) -> string().
xal_pack_phdr_align(Flags, Off, Vaddr, Filesz, Memsz, Palign) ->
    bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(Flags),
            bytes_u64(Off),
            bytes_u64(Vaddr),
            bytes_u64(Vaddr),
            bytes_u64(Filesz),
            bytes_u64(Memsz),
            bytes_u64(Palign)
        ]
    ).

%% Register packed definitions into the symbol map, preserving wire order and offset diagnostics; a COMDAT template
%% instance keeps its first definition (`xal-check-dup-syms` already verified every duplicate agrees).
% -spec xal_reg_defs_loop(string(), integer(), integer(), integer(), integer(), string(), string(), xal_intmap()) -> list().
xal_reg_defs_loop(DefsBin, Pos, N, BaseVa, SecLen, ObjId, Kind, SymVa) ->
    case (Pos >= N) of
        true -> al_vec([SymVa, nil]);
        false -> case (al_wrap((Pos + 8)) > N) of
            true -> error("Truncated or malformed binary u32");
            false -> DefOff = bytes_u32_at(DefsBin, Pos),
            Slen = bytes_u32_at(DefsBin, al_wrap((Pos + 4))),
            S0 = al_wrap((Pos + 8)),
            S1 = al_wrap((S0 + Slen)),
            case ((S1 > N) orelse (Slen > 268435456)) of
                true -> error("Truncated or malformed binary def sym");
                false ->
                    Sym = al_sub(DefsBin, S0, S1),
                    case (DefOff > SecLen) of
                        true ->
                            al_vec([
                                nil,
                                bytes_concat(["Object ", ObjId, ": ", Kind, " ", Sym, " offset ", al_str(DefOff), " out of range"])
                            ]);
                        false ->
                            xal_reg_defs_loop(
                                DefsBin,
                                S1,
                                N,
                                BaseVa,
                                SecLen,
                                ObjId,
                                Kind,
                                case (al_truthy(xal_comdat_sym_p(Sym)) andalso maps:is_key(Sym, SymVa)) of
                                    true -> SymVa;
                                    false -> al_put(SymVa, Sym, al_wrap((BaseVa + DefOff)))
                                end
                            )
                    end
            end
        end
    end.

%% Register a section's packed global definitions into the global symbol-to-VA map.
% -spec xal_reg_defs(string(), integer(), integer(), list(), xal_intmap()) -> any().
xal_reg_defs(DefsBin, BaseVa, SecLen, Meta, SymVa) ->
    R = xal_reg_defs_loop(
        DefsBin,
        0,
        al_len(DefsBin),
        BaseVa,
        SecLen,
        al_at(Meta, 0),
        al_at(Meta, 1),
        SymVa
    ),
    {values, al_at(R, 0), al_at(R, 1)}.

%% Index objects as (idx . obj)
% -spec xal_idx_list(list(A), integer(), list({integer(), A})) -> list({integer(), A}).
xal_idx_list(Xs, Idx, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_idx_list(al_cdr(Xs), al_wrap((Idx + 1)), al_cons(al_cons(Idx, al_car(Xs)), Acc))
    end.

%% Detect and validate homogeneous target architecture across input objects
% -spec xal_detect_arch_loop(xal_veclist(), boolean(), boolean()) -> any().
xal_detect_arch_loop(Objs, SeenX64, SeenA64) ->
    case (Objs =:= nil orelse Objs =:= []) of
        true ->
            case (al_truthy(SeenX64) andalso al_truthy(SeenA64)) of
                true -> {values, nil, "Cannot link mixed x86-64 and aarch64 objects"};
                false -> {values, SeenA64, nil}
            end;
        false ->
            Obj = al_car(Objs),
            A64 = al_vec_get_or(Obj, 22, nil),
            Nx64 = case SeenX64 of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (not al_truthy(A64))
            end,
            Na64 = case SeenA64 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> A64 end,
            case (al_truthy(Nx64) andalso al_truthy(Na64)) of
                true -> {values, nil, "Cannot link mixed x86-64 and aarch64 objects"};
                false -> xal_detect_arch_loop(al_cdr(Objs), Nx64, Na64)
            end
    end.

%% Verify all input XaoObjects share one target architecture (x86-64 or aarch64), rejecting mixed links.
% -spec xal_detect_arch(xal_veclist()) -> any().
xal_detect_arch(Objs) ->
    xal_detect_arch_loop(Objs, nil, nil).

%% Collect matching `xa_top_<suffix>` symbols present in `sym-va` for each `xa_init_<suffix>` entry in object order.
xal_collect_top_syms(InitSyms, SymVa, Acc) ->
    case (InitSyms =:= nil orelse InitSyms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Isym = al_car(InitSyms),
            N = al_len(Isym),
            case ((N >= 8) andalso al_truthy(string_eq_at(Isym, 0, "xa_init_"))) of
                true ->
                    Tsym = ("xa_top_" ++ al_sub(Isym, 8, N)),
                    xal_collect_top_syms(
                        al_cdr(InitSyms),
                        SymVa,
                        case al_truthy(maps:get(Tsym, SymVa, nil)) of
                            true -> al_cons(Tsym, Acc);
                            false -> Acc
                        end
                    );
                false -> xal_collect_top_syms(al_cdr(InitSyms), SymVa, Acc)
            end
    end.

%% Pass 1a: Lay out .text & register global text_defs, recording per-idx text-off
% -spec xal_p1_text(list(xal_idxobjpair()), integer(), xal_intmap(), xal_idxintmap(), xal_strlist(), list(xal_idxobjpair()), list(xal_idxobjpair()), boolean(), any()) -> list().
xal_p1_text(Iobjs, CurOff, SymVa, ToffsMap, InitSymsRev, RtRev, NonrtRev, IsA64, VenCounts) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true ->
            Pad = xal_align_pad(
                CurOff,
                case al_truthy(IsA64) of
                    true -> 32;
                    false -> 64
                end
            ),
            InitOff = al_wrap((CurOff + Pad)),
            BaseInitSyms = lists:reverse(InitSymsRev),
            TopSyms = xal_collect_top_syms(BaseInitSyms, SymVa, nil),
            InitSyms = case (TopSyms =:= nil orelse TopSyms =:= []) of
                true -> BaseInitSyms;
                false -> case al_truthy(maps:get("rt_freeze_const_globals", SymVa, nil)) of
                    true -> (BaseInitSyms ++ al_cons("rt_freeze_const_globals", TopSyms));
                    false -> (BaseInitSyms ++ TopSyms)
                end
            end,
            NInit = xal_list_len(InitSyms),
            SymVa2 = al_put(SymVa, "xa_init_program", al_wrap((4194304 + InitOff))),
            InitEnd = case al_truthy(IsA64) of
                true -> al_wrap((InitOff + al_wrap((28 + al_wrap((NInit * 4))))));
                false -> al_wrap((InitOff + al_wrap((10 + al_wrap((NInit * 5))))))
            end,
            NInitVen = case (al_truthy(IsA64) andalso al_truthy(VenCounts)) of
                true -> al_map_get_or(VenCounts, -1, 0);
                false -> 0
            end,
            Codeend = al_wrap((InitEnd + al_wrap((NInitVen * 16)))),
            case (al_truthy(IsA64) andalso (al_wrap((Codeend - InitOff)) > 134217724)) of
                true ->
                    al_vec([
                        nil,
                        nil,
                        0,
                        0,
                        nil,
                        nil,
                        nil,
                        "xa_init_program: AArch64 .text + veneers exceeds 134217724 bytes",
                        0
                    ]);
                false ->
                    al_vec([
                        ToffsMap,
                        InitSyms,
                        InitOff,
                        InitEnd,
                        SymVa2,
                        lists:reverse(RtRev),
                        lists:reverse(NonrtRev),
                        nil,
                        Codeend
                    ])
            end;
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            ObjId = al_at(Obj, 0),
            InitSym = al_at(Obj, 1),
            IsRt = al_at(Obj, 2),
            Tlen = al_len(al_at(Obj, 3)),
            Tdefs = al_at(Obj, 7),
            NVen = case (al_truthy(IsA64) andalso al_truthy(VenCounts)) of
                true -> al_map_get_or(VenCounts, Idx, 0);
                false -> 0
            end,
            Vbytes = al_wrap((NVen * 16)),
            case (al_truthy(IsA64) andalso (not ((Tlen band 3) =:= 0))) of
                true -> al_vec([
                    nil,
                    nil,
                    0,
                    0,
                    nil,
                    nil,
                    nil,
                    ("Object " ++ ObjId ++ ": malformed AArch64 .text length (not a multiple of 4)"),
                    0
                ]);
                false -> case (al_truthy(IsA64) andalso (al_wrap((Tlen + Vbytes)) > 134217724)) of
                    true -> al_vec([
                        nil,
                        nil,
                        0,
                        0,
                        nil,
                        nil,
                        nil,
                        ("Object " ++ ObjId ++ ": AArch64 .text + veneers exceeds 134217724 bytes"),
                        0
                    ]);
                    false -> Pad_1 = xal_align_pad(
                        CurOff,
                        case al_truthy(IsA64) of
                            true -> 32;
                            false -> 64
                        end
                    ),
                    ObjOff = al_wrap((CurOff + Pad_1)),
                    {values, SymVa2_1, Err} = xal_reg_defs(Tdefs, al_wrap((4194304 + ObjOff)), Tlen, al_vec([ObjId, "TEXT_DEF"]), SymVa),
                    case al_truthy(Err) of
                        true -> al_vec([nil, nil, 0, 0, nil, nil, nil, Err, 0]);
                        false ->
                            NInits = case (al_truthy(InitSym) andalso
                                (not (InitSym =:= "")) andalso
                                (not (InitSym =:= "NONE")) andalso
                                (not (InitSym =:= "_start"))) of
                                true -> al_cons(InitSym, InitSymsRev);
                                false -> InitSymsRev
                            end,
                            NRt = case al_truthy(IsRt) of
                                true -> al_cons(Pair, RtRev);
                                false -> RtRev
                            end,
                            NNrt = case al_truthy(IsRt) of
                                true -> NonrtRev;
                                false -> al_cons(Pair, NonrtRev)
                            end,
                            xal_p1_text(
                                al_cdr(Iobjs),
                                al_wrap((ObjOff + al_wrap((Tlen + Vbytes)))),
                                SymVa2_1,
                                al_put(ToffsMap, Idx, ObjOff),
                                NInits,
                                NRt,
                                NNrt,
                                IsA64,
                                VenCounts
                            )
                    end
                end
            end
    end.

%% Start Pass 1a .text layout after the 176-byte ELF64 header and two program headers (first object aligns up to 192 = 0x4000c0).
% -spec xal_p1_text_start(list(xal_idxobjpair()), boolean(), any()) -> list().
xal_p1_text_start(Iobjs, IsA64, VenCounts) ->
    xal_p1_text(Iobjs, 176, #{}, #{}, nil, nil, nil, IsA64, VenCounts).

%% AArch64 per-object x16 veneer island planner (deduplicated by target VA per object)
%% Reserve a 16-byte deduplicated x16 branch veneer slot when an AArch64 branch target exceeds threshold distance.
% -spec xal_a64_add_veneer(integer(), xal_idxintmap(), xal_intlist(), integer()) -> any().
xal_a64_add_veneer(Tva, Vmap, VlistRev, NextVoff) ->
    case al_truthy(maps:get(Tva, Vmap, nil)) of
        true -> {values, Vmap, VlistRev, NextVoff};
        false ->
            Vva = al_wrap((4194304 + NextVoff)),
            {values, al_put(Vmap, Tva, Vva), al_cons(Tva, VlistRev), al_wrap((NextVoff + 16))}
    end.

%% Test the inclusive veneer threshold in either direction without taking an absolute value.
% -spec xal_a64_outside_thresh(integer(), integer()) -> boolean().
xal_a64_outside_thresh(Delta, Thresh) ->
    ((Delta >= Thresh) orelse (Delta =< al_wrap((0 - Thresh)))).

%% Pack the current text addresses for an object's external symbols. Zero means unresolved at layout time.
% -spec xal_a64_text_vas_loop(string(), integer(), integer(), xal_intmap(), xal_strlist()) -> string().
xal_a64_text_vas_loop(Bin, Pos, N, SymVa, Chunks) ->
    case (Pos >= N) of
        true -> bytes_concat(lists:reverse(Chunks));
        false ->
            {values, Sym, Next} = xal_read_str_at(Bin, Pos),
            Va = maps:get(Sym, SymVa, nil),
            xal_a64_text_vas_loop(
                Bin,
                Next,
                N,
                SymVa,
                al_cons(bytes_u64(case Va of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> 0 end), Chunks)
            )
    end.

%% Plan out-of-range CALL26/JUMP26 veneer slots using one packed text-address lookup per branch.
% -spec xal_a64_scan_obj_rels(string(), integer(), integer(), integer(), string(), integer(), xal_idxintmap(), xal_intlist(), integer()) -> any().
xal_a64_scan_obj_rels(Tr, Pos, Rlen, TextVa, TextVas, Thresh, Vmap, VlistRev, NextVoff) ->
    case (Pos >= Rlen) of
        true -> {values, Vmap, VlistRev, NextVoff};
        false ->
            RawOff = bytes_u32_at(Tr, Pos),
            case (RawOff < 1073741824) of
                true ->
                    Tc = bytes_u32_at(Tr, al_wrap((Pos + 4))),
                    Tva = case (Tc >= 2684354560) of
                        true -> 0;
                        false -> case (Tc >= 2147483648) of
                            true -> al_wrap((TextVa + (Tc band 536870911)));
                            false -> case (Tc < (al_len(TextVas) bsr 3)) of
                                true -> bytes_u64_at(TextVas, al_wrap((Tc bsl 3)));
                                false -> error("Relocation symbol index out of bounds")
                            end
                        end
                    end,
                    Pc = al_wrap((TextVa + (RawOff band 536870911))),
                    case ((not (Tva =:= 0)) andalso al_truthy(xal_a64_outside_thresh(al_wrap((Tva - Pc)), Thresh))) of
                        true ->
                            {values, Vm2, Vl2, Nv2} = xal_a64_add_veneer(Tva, Vmap, VlistRev, NextVoff),
                            xal_a64_scan_obj_rels(Tr, al_wrap((Pos + 8)), Rlen, TextVa, TextVas, Thresh, Vm2, Vl2, Nv2);
                        false ->
                            xal_a64_scan_obj_rels(
                                Tr,
                                al_wrap((Pos + 8)),
                                Rlen,
                                TextVa,
                                TextVas,
                                Thresh,
                                Vmap,
                                VlistRev,
                                NextVoff
                            )
                    end;
                false ->
                    xal_a64_scan_obj_rels(
                        Tr,
                        al_wrap((Pos + 8)),
                        Rlen,
                        TextVa,
                        TextVas,
                        Thresh,
                        Vmap,
                        VlistRev,
                        NextVoff
                    )
            end
    end.

%% Compute per-object AArch64 veneer tables and slot counts across all linked objects.
% -spec xal_a64_scan_objs(list(xal_idxobjpair()), xal_idxintmap(), xal_intmap(), integer(), #{integer() => xal_idxintmap()}, #{integer() => xal_intlist()}, xal_idxintmap()) -> any().
xal_a64_scan_objs(Iobjs, ToffsMap, SymVa, Thresh, ObjVmaps, ObjVlists, VenCounts) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, ObjVmaps, ObjVlists, VenCounts};
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Tr = al_at(Obj, 11),
            Rlen = al_len(Tr),
            case (Rlen =:= 0) of
                true -> xal_a64_scan_objs(al_cdr(Iobjs), ToffsMap, SymVa, Thresh, ObjVmaps, ObjVlists, VenCounts);
                false ->
                    Rs = al_at(Obj, 13),
                    TextVas = xal_a64_text_vas_loop(Rs, 0, al_len(Rs), SymVa, nil),
                    ObjOff = maps:get(Idx, ToffsMap, nil),
                    VenStart = al_wrap((ObjOff + al_len(al_at(Obj, 3)))),
                    {values, Vm2, VlRev, _Nv2} = xal_a64_scan_obj_rels(Tr, 0, Rlen, al_wrap((4194304 + ObjOff)), TextVas, Thresh, #{}, nil, VenStart),
                    case (VlRev =:= nil orelse VlRev =:= []) of
                        true -> xal_a64_scan_objs(al_cdr(Iobjs), ToffsMap, SymVa, Thresh, ObjVmaps, ObjVlists, VenCounts);
                        false ->
                            Vl = lists:reverse(VlRev),
                            xal_a64_scan_objs(
                                al_cdr(Iobjs),
                                ToffsMap,
                                SymVa,
                                Thresh,
                                al_put(ObjVmaps, Idx, Vm2),
                                al_put(ObjVlists, Idx, Vl),
                                al_put(VenCounts, Idx, xal_list_len(Vl))
                            )
                    end
            end
    end.

%% Scan synthesized xa_init_program AArch64 BL calls and reserve veneer slots for out-of-range init targets.
% -spec xal_a64_scan_inits(xal_strlist(), integer(), xal_intmap(), integer(), xal_idxintmap(), xal_intlist(), integer()) -> any().
xal_a64_scan_inits(InitSyms, CurOff, SymVa, Thresh, Vmap, VlistRev, NextVoff) ->
    case (InitSyms =:= nil orelse InitSyms =:= []) of
        true -> {values, Vmap, VlistRev, NextVoff};
        false ->
            Tva = maps:get(al_car(InitSyms), SymVa, nil),
            Pc = al_wrap((4194304 + CurOff)),
            case (al_truthy(Tva) andalso al_truthy(xal_a64_outside_thresh(al_wrap((Tva - Pc)), Thresh))) of
                true ->
                    {values, Vm2, Vl2, Nv2} = xal_a64_add_veneer(Tva, Vmap, VlistRev, NextVoff),
                    xal_a64_scan_inits(al_cdr(InitSyms), al_wrap((CurOff + 4)), SymVa, Thresh, Vm2, Vl2, Nv2);
                false -> xal_a64_scan_inits(al_cdr(InitSyms), al_wrap((CurOff + 4)), SymVa, Thresh, Vmap, VlistRev, NextVoff)
            end
    end.

%% Plan all per-object and xa_init_program AArch64 veneers for the current .text layout iteration.
% -spec xal_collect_a64_veneers(list(xal_idxobjpair()), xal_idxintmap(), xal_intmap(), integer(), xal_strlist(), integer(), integer()) -> list().
xal_collect_a64_veneers(Iobjs, ToffsMap, SymVa, InitOff, InitSyms, InitEnd, Thresh) ->
    {values, ObjVmaps, ObjVlists, Vc1} = xal_a64_scan_objs(Iobjs, ToffsMap, SymVa, Thresh, #{}, #{}, #{}),
    {values, InitVmap, InitVlRev, Codeend} = xal_a64_scan_inits(InitSyms, al_wrap((InitOff + 16)), SymVa, Thresh, #{}, nil, InitEnd),
    InitVl = lists:reverse(InitVlRev),
    Vc2 = case (InitVl =:= nil orelse InitVl =:= []) of
        true -> Vc1;
        false -> al_put(Vc1, -1, xal_list_len(InitVl))
    end,
    al_vec([ObjVmaps, ObjVlists, InitVmap, InitVl, Codeend, Vc2]).

%% Check whether two fixnum-keyed maps hold equal values for every listed key.
% -spec xal_map_fx_keys_eq(xal_intlist(), xal_idxintmap(), xal_idxintmap()) -> boolean().
xal_map_fx_keys_eq(Ks, M1, M2) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            K = al_car(Ks),
            case (maps:get(K, M1, nil) =:= maps:get(K, M2, nil)) of
                true -> xal_map_fx_keys_eq(al_cdr(Ks), M1, M2);
                false -> nil
            end
    end.

%% Test structural equality of two per-object veneer-count maps for fixed-point convergence.
% -spec xal_map_fx_eq(xal_idxintmap(), xal_idxintmap()) -> boolean().
xal_map_fx_eq(M1, M2) ->
    case (al_len(M1) =:= al_len(M2)) of
        true ->
            xal_map_fx_keys_eq(maps:keys(M1), M1, M2);
        false -> nil
    end.

%% Iterate AArch64 .text layout and veneer planning (up to 64 rounds) until veneer counts reach a fixed point.
% -spec xal_p1_layout_a64_loop(list(xal_idxobjpair()), integer(), xal_idxintmap(), integer()) -> list().
xal_p1_layout_a64_loop(Iobjs, Thresh, VenCounts, Iter) ->
    case (Iter >= 64) of
        true ->
            al_vec([
                nil,
                nil,
                0,
                0,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                0,
                "AArch64 veneer layout failed to converge"
            ]);
        false ->
            R = xal_p1_text_start(Iobjs, true, VenCounts),
            Err1 = al_at(R, 7),
            case al_truthy(Err1) of
                true -> al_vec([nil, nil, 0, 0, nil, nil, nil, nil, nil, nil, nil, 0, Err1]);
                false ->
                    ToffsMap = al_at(R, 0),
                    InitSyms = al_at(R, 1),
                    InitOff = al_at(R, 2),
                    InitEnd = al_at(R, 3),
                    SymVa1 = al_at(R, 4),
                    RtIobjs = al_at(R, 5),
                    NonrtIobjs = al_at(R, 6),
                    Codeend0 = al_at(R, 8),
                    Vres = xal_collect_a64_veneers(Iobjs, ToffsMap, SymVa1, InitOff, InitSyms, InitEnd, Thresh),
                    NewVc = al_at(Vres, 5),
                    case al_truthy(xal_map_fx_eq(VenCounts, NewVc)) of
                        true ->
                            al_vec([
                                ToffsMap,
                                InitSyms,
                                InitOff,
                                InitEnd,
                                SymVa1,
                                RtIobjs,
                                NonrtIobjs,
                                al_at(Vres, 0),
                                al_at(Vres, 1),
                                al_at(Vres, 2),
                                al_at(Vres, 3),
                                Codeend0,
                                nil
                            ]);
                        false -> xal_p1_layout_a64_loop(Iobjs, Thresh, NewVc, al_wrap((Iter + 1)))
                    end
            end
    end.

%% Execute Pass 1a .text layout, running iterative veneer convergence on AArch64 or a single pass on x86-64.
% -spec xal_p1_layout_text(list(xal_idxobjpair()), boolean(), integer()) -> list().
xal_p1_layout_text(Iobjs, IsA64, VeneerThresh) ->
    case al_truthy(IsA64) of
        true -> xal_p1_layout_a64_loop(Iobjs, VeneerThresh, #{}, 0);
        false ->
            R = xal_p1_text_start(Iobjs, nil, nil),
            al_vec([
                al_at(R, 0),
                al_at(R, 1),
                al_at(R, 2),
                al_at(R, 3),
                al_at(R, 4),
                al_at(R, 5),
                al_at(R, 6),
                nil,
                nil,
                nil,
                nil,
                al_at(R, 8),
                al_at(R, 7)
            ])
    end.

%% Pass 1b: Lay out cdata sections (registers ONLY non-xclo cdata defs; xclo defs resolve lazily!)
% -spec xal_p1_cdata_loop(list(xal_idxobjpair()), integer(), integer(), xal_intmap(), xal_idxintmap()) -> list().
xal_p1_cdata_loop(Iobjs, CurDlen, Datavaddr, SymVa, CvaMap) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> al_vec([CurDlen, SymVa, CvaMap, nil]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            ObjId = al_at(Obj, 0),
            Clen = al_len(al_at(Obj, 6)),
            Cdefs = al_at(Obj, 10),
            Crels = al_at(Obj, 12),
            Xdefs = al_at(Obj, 15),
            case ((Clen =:= 0) andalso
                (al_len(Cdefs) =:= 0) andalso
                (al_len(Xdefs) =:= 0) andalso
                (al_len(Crels) =:= 0)) of
                true -> xal_p1_cdata_loop(al_cdr(Iobjs), CurDlen, Datavaddr, SymVa, al_put(CvaMap, Idx, 0));
                false ->
                    Base = al_wrap((CurDlen + xal_align_pad(CurDlen, 8))),
                    Cva = al_wrap((Datavaddr + Base)),
                    {values, SymVa2, Err} = xal_reg_defs(Cdefs, Cva, Clen, al_vec([ObjId, "CDATA_DEF"]), SymVa),
                    case al_truthy(Err) of
                        true -> al_vec([0, nil, nil, Err]);
                        false ->
                            xal_p1_cdata_loop(
                                al_cdr(Iobjs),
                                al_wrap((Base + Clen)),
                                Datavaddr,
                                SymVa2,
                                al_put(CvaMap, Idx, Cva)
                            )
                    end
            end
    end.

%% Lay out a group of objects' .cdata sections (8-byte aligned) and register non-xclo global symbols.
% -spec xal_p1_cdata(list(xal_idxobjpair()), integer(), integer(), xal_intmap(), xal_idxintmap()) -> any().
xal_p1_cdata(Iobjs, CurDlen, Datavaddr, SymVa, CvaMap) ->
    R = xal_p1_cdata_loop(Iobjs, CurDlen, Datavaddr, SymVa, CvaMap),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Pass 1c: Lay out GDATA or MDATA sections, recording base VA per idx
% -spec xal_p1_gmdata_loop(list(xal_idxobjpair()), integer(), integer(), string(), integer(), integer(), xal_intmap(), xal_idxintmap()) -> list().
xal_p1_gmdata_loop(Iobjs, ByteSlot, DefSlot, Kind, CurDlen, Datavaddr, SymVa, VaMap) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> al_vec([CurDlen, SymVa, VaMap, nil]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            ObjId = al_at(Obj, 0),
            Slen = al_len(al_at(Obj, ByteSlot)),
            Defs = al_at(Obj, DefSlot),
            case ((Slen =:= 0) andalso (al_len(Defs) =:= 0)) of
                true ->
                    xal_p1_gmdata_loop(
                        al_cdr(Iobjs),
                        ByteSlot,
                        DefSlot,
                        Kind,
                        CurDlen,
                        Datavaddr,
                        SymVa,
                        al_put(VaMap, Idx, 0)
                    );
                false ->
                    Base = al_wrap((CurDlen + xal_align_pad(CurDlen, 8))),
                    Bva = al_wrap((Datavaddr + Base)),
                    {values, SymVa2, Err} = xal_reg_defs(Defs, Bva, Slen, al_vec([ObjId, Kind]), SymVa),
                    case al_truthy(Err) of
                        true -> al_vec([0, nil, nil, Err]);
                        false ->
                            xal_p1_gmdata_loop(
                                al_cdr(Iobjs),
                                ByteSlot,
                                DefSlot,
                                Kind,
                                al_wrap((Base + Slen)),
                                Datavaddr,
                                SymVa2,
                                al_put(VaMap, Idx, Bva)
                            )
                    end
            end
    end.

%% Lay out contiguous .gdata or .mdata sections across all objects and register their global symbol VAs.
% -spec xal_p1_gmdata_start(list(xal_idxobjpair()), list(), integer(), integer(), xal_intmap()) -> any().
xal_p1_gmdata_start(Iobjs, Spec, CurDlen, Datavaddr, SymVa) ->
    R = xal_p1_gmdata_loop(
        Iobjs,
        al_at(Spec, 0),
        al_at(Spec, 1),
        al_at(Spec, 2),
        CurDlen,
        Datavaddr,
        SymVa,
        #{}
    ),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Pass 1d: Single-pass direct exports collector (ZERO exp-map HAMT & ZERO sym-va lookups on local exports!)
%% Decode a packed closure/cstring field into a resolved .cdata VA (requiring at least need bytes) or an external
%% symbol string; an out-of-range local offset raises "<table> cdata offset out of range".
% local
% -spec xal_read_va_or_sym(string(), integer(), integer(), integer(), integer(), string()) -> any().
xal_read_va_or_sym(Bin, Pos, CdataVa, CdataLen, Need, Table) ->
    Off = xal_read_u32_at(Bin, Pos),
    case (Off =:= 4294967295) of
        true -> xal_read_str_at(Bin, al_wrap((Pos + 4)));
        false -> case ((Off < 0) orelse (al_wrap((Off + Need)) > CdataLen)) of
            true -> error((Table ++ " cdata offset out of range"));
            false -> {values, al_wrap((CdataVa + Off)), al_wrap((Pos + 4))}
        end
    end.

%% Decode an EXPORT closure/cstring field into a resolved .cdata VA or an external symbol string.
% -spec xal_read_exp_va_or_sym(string(), integer(), integer(), integer(), integer()) -> any().
xal_read_exp_va_or_sym(Bin, Pos, CdataVa, CdataLen, Need) ->
    xal_read_va_or_sym(Bin, Pos, CdataVa, CdataLen, Need, "export").

%% Scan one object's packed EXPORT table, emitting fast-path 24-byte entries unless duplicates or external refs appear.
% -spec xal_collect_exps_obj(string(), integer(), integer(), xal_intpair(), xal_strset(), xal_vecmap(), boolean(), integer(), xal_strlist()) -> list().
xal_collect_exps_obj(Bin, Pos, N, Cinfo, Seen, Dups, HasExt, NExps, Chunks) ->
    case (Pos >= N) of
        true -> al_vec([Seen, Dups, HasExt, NExps, Chunks]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((fn(p1))(xal_read_str_at(Bin, Pos)))((clo_v(p2))(xal_read_exp_va_or_sym(Bin, p1, CdataVa, CdataLen, 16)), (cstr_v(p3))(xal_read_exp_va_or_sym(Bin, p2, CdataVa, CdataLen, 8))),
                begin
                    Ar = xal_u32_to_i32(xal_read_u32_at(Bin, p3)),
                    Np = al_wrap((p3 + 4)),
                    ExtNow = case HasExt of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (is_list('clo-v') orelse is_list('cstr-v'))
                    end,
                    case al_truthy(maps:get(fn, Seen, nil)) of
                        true ->
                            xal_collect_exps_obj(
                                Bin,
                                Np,
                                N,
                                Cinfo,
                                Seen,
                                al_put(Dups, fn, al_vec(['clo-v', 'cstr-v', Ar])),
                                ExtNow,
                                NExps,
                                nil
                            );
                        false ->
                            Nseen = al_put(Seen, fn, true),
                            Nch = case (al_truthy(ExtNow) orelse (al_len(Dups) > 0)) of
                                true -> nil;
                                false -> [bytes_u64(Ar) | [bytes_u64('clo-v') | al_cons(bytes_u64('cstr-v'), Chunks)]]
                            end,
                            xal_collect_exps_obj(Bin, Np, N, Cinfo, Nseen, Dups, ExtNow, al_wrap((NExps + 1)), Nch)
                    end
                end
            )
    end.

%% Pair an object's resolved .cdata base VA with its .cdata length for packed-table field decoding.
% local
% -spec xal_obj_cinfo(xal_idxintmap(), integer(), list()) -> xal_intpair().
xal_obj_cinfo(CvaMap, Idx, Obj) ->
    al_cons(maps:get(Idx, CvaMap, nil), al_len(al_at(Obj, 6))).

%% Return an object's packed BTBL section (slot 23), or "" for objects decoded from formats without one.
% local
% -spec xal_obj_btbl(list()) -> string().
xal_obj_btbl(Obj) ->
    case (al_len(Obj) > 23) of
        true -> al_at(Obj, 23);
        false -> ""
    end.

%% Build the 24-byte public xa_exports_table terminator (carrying BTBL magic 1112817986 when BTBL follows).
% -spec xal_exports_term_bytes(boolean()) -> string().
xal_exports_term_bytes(HasBtbl) ->
    case al_truthy(HasBtbl) of
        true -> bytes_concat([bytes_u64(0), bytes_u64(1112817986), bytes_u64(0)]);
        false -> xal_zeros(24)
    end.

%% Collect all objects' exports in a single pass, producing finished xa_exports_table bytes on the fast path.
% -spec xal_collect_exps_all(list(xal_idxobjpair()), xal_idxintmap(), boolean(), xal_strset(), xal_vecmap(), boolean(), integer(), xal_strlist()) -> list().
xal_collect_exps_all(Iobjs, CvaMap, HasBtbl, Seen, Dups, HasExt, NExps, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true ->
            FastBytes = case (al_truthy(HasExt) orelse (al_len(Dups) > 0)) of
                true -> nil;
                false -> bytes_concat(lists:reverse(al_cons(xal_exports_term_bytes(HasBtbl), Chunks)))
            end,
            al_vec([NExps, Dups, HasExt, FastBytes]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            case (Elen =:= 0) of
                true -> xal_collect_exps_all(al_cdr(Iobjs), CvaMap, HasBtbl, Seen, Dups, HasExt, NExps, Chunks);
                false ->
                    R = xal_collect_exps_obj(
                        Ebin,
                        0,
                        Elen,
                        xal_obj_cinfo(CvaMap, Idx, Obj),
                        Seen,
                        Dups,
                        HasExt,
                        NExps,
                        Chunks
                    ),
                    xal_collect_exps_all(
                        al_cdr(Iobjs),
                        CvaMap,
                        HasBtbl,
                        al_at(R, 0),
                        al_at(R, 1),
                        al_at(R, 2),
                        al_at(R, 3),
                        al_at(R, 4)
                    )
            end
    end.

%% Run the fast single-pass export collector and report duplicate/external flags for slow-path fallback.
% -spec xal_collect_exps_fast(list(xal_idxobjpair()), xal_idxintmap(), boolean()) -> any().
xal_collect_exps_fast(Iobjs, CvaMap, HasBtbl) ->
    R = xal_collect_exps_all(Iobjs, CvaMap, HasBtbl, #{}, #{}, nil, 0, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Decode a BTBL closure/cstring field into a resolved .cdata VA or an external symbol string.
% -spec xal_read_btbl_va_or_sym(string(), integer(), integer(), integer(), integer()) -> any().
xal_read_btbl_va_or_sym(Bin, Pos, CdataVa, CdataLen, Need) ->
    xal_read_va_or_sym(Bin, Pos, CdataVa, CdataLen, Need, "btbl").

%% Resolve a decoded field: local VAs pass through, external names map through sym-va (nil when unresolved).
% local
% -spec xal_field_va(any(), xal_intmap()) -> any().
xal_field_va(V, SymVa) ->
    case is_list(V) of
        true -> maps:get(V, SymVa, nil);
        false -> V
    end.

%% Record v as a missing symbol (once, in first-seen order) when its resolved va is nil.
% local
% -spec xal_note_missing(any(), any(), xal_strset(), xal_strlist()) -> any().
xal_note_missing(V, Va, Mm, Mr) ->
    case (al_truthy(Va) orelse al_truthy(maps:get(V, Mm, nil))) of
        true -> {values, Mm, Mr};
        false -> {values, al_put(Mm, V, true), al_cons(V, Mr)}
    end.

%% Record the two fields of one table row as missing symbols, in the given order, when they did not resolve.
% local
% -spec xal_note_missing2(any(), any(), any(), any(), xal_strset(), xal_strlist()) -> any().
xal_note_missing2(V1, Va1, V2, Va2, Mm, Mr) ->
    {values, Mm1, Mr1} = xal_note_missing(V1, Va1, Mm, Mr),
    xal_note_missing(V2, Va2, Mm1, Mr1).

%% Slow-path row emitter: append the resolved (tag clo cstr) u64 row, or record the unresolved fields as missing.
%% Returns (values mm mr chunks); once any symbol is missing, rows are no longer accumulated.
% local
% -spec xal_slow_row(integer(), any(), any(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> any().
xal_slow_row(Tag, Cv, Sv, SymVa, Mm, Mr, Chunks) ->
    CloVa = xal_field_va(Cv, SymVa),
    CstrVa = xal_field_va(Sv, SymVa),
    case (al_truthy(CloVa) andalso al_truthy(CstrVa)) of
        true ->
            {values, Mm, Mr, case al_truthy(Mr) of
    true -> Chunks;
    false -> [bytes_u64(Tag) | [bytes_u64(CloVa) | al_cons(bytes_u64(CstrVa), Chunks)]]
end};
        false ->
            {values, Mm2, Mr2} = xal_note_missing2(Sv, CstrVa, Cv, CloVa, Mm, Mr),
            {values, Mm2, Mr2, Chunks}
    end.

%% Compute the non-user code barrier VA for one object (covering runtime, init/top/hooks, and veneers), or nil if none.
% -spec xal_obj_barrier_va(list(), integer(), xal_idxintmap(), boolean(), any()) -> any().
xal_obj_barrier_va(Obj, Idx, ToffsMap, IsA64, ObjVlists) ->
    Tlen = al_len(al_at(Obj, 3)),
    Vlist = case (al_truthy(IsA64) andalso al_truthy(ObjVlists)) of
        true -> maps:get(Idx, ObjVlists, nil);
        false -> nil
    end,
    Vbytes = case (Vlist =:= nil orelse Vlist =:= []) of
        true -> 0;
        false -> al_wrap((xal_list_len(Vlist) * 16))
    end,
    TotTlen = al_wrap((Tlen + Vbytes)),
    Ute = case (al_len(Obj) > 24) of
        true -> al_at(Obj, 24);
        false -> nil
    end,
    EffUte = case (not (Ute =:= nil orelse Ute =:= [])) of
        true -> Ute;
        false -> case al_truthy(al_at(Obj, 2)) of
            true -> 0;
            false -> case (Vbytes > 0) of
                true -> Tlen;
                false -> nil
            end
        end
    end,
    case ((not (EffUte =:= nil orelse EffUte =:= [])) andalso (EffUte < TotTlen)) of
        true -> al_wrap((4194304 + al_wrap((maps:get(Idx, ToffsMap, nil) + EffUte))));
        false -> nil
    end.

%% Emit fixed-width local BTBL rows directly and fall back to the symbolic decoder for external fields.
% -spec xal_collect_btbl_bin(string(), integer(), integer(), xal_intpair(), boolean(), integer(), xal_strlist(), string()) -> list().
xal_collect_btbl_bin(Bin, Pos, N, Cinfo, HasExt, NBt, Chunks, Zero) ->
    case (Pos >= N) of
        true -> al_vec([HasExt, NBt, Chunks]);
        false -> case (al_wrap((Pos + 8)) > N) of
            true -> error("Truncated or malformed binary u32");
            false -> Clo = bytes_u32_at(Bin, Pos),
            Name = bytes_u32_at(Bin, al_wrap((Pos + 4))),
            Cva = al_car(Cinfo),
            Clen = al_cdr(Cinfo),
            case ((not (Clo =:= 4294967295)) andalso (not (Name =:= 4294967295))) of
                true ->
                    case ((al_wrap((Clo + 16)) > Clen) orelse (Name >= Clen)) of
                        true -> error("btbl cdata offset out of range");
                        false ->
                            Nch = case al_truthy(HasExt) of
                                true -> nil;
                                false -> [Zero | [bytes_u64(al_wrap((Cva + Clo))) | al_cons(bytes_u64(al_wrap((Cva + Name))), Chunks)]]
                            end,
                            xal_collect_btbl_bin(Bin, al_wrap((Pos + 8)), N, Cinfo, HasExt, al_wrap((NBt + 1)), Nch, Zero)
                    end;
                false ->
                    {values, _Clo, P1} = xal_read_btbl_va_or_sym(Bin, Pos, Cva, Clen, 16),
                    {values, _Name, P2} = xal_read_btbl_va_or_sym(Bin, P1, Cva, Clen, 1),
                    xal_collect_btbl_bin(Bin, P2, N, Cinfo, true, al_wrap((NBt + 1)), nil, Zero)
            end
        end
    end.

%% Scan a legacy non-runtime object's EXPORT table as fallback BTBL entries when the object carries no BTBL section.
% -spec xal_collect_btbl_exp_fallback(string(), integer(), integer(), xal_intpair(), boolean(), integer(), xal_strlist()) -> list().
xal_collect_btbl_exp_fallback(Bin, Pos, N, Cinfo, HasExt, NBt, Chunks) ->
    case (Pos >= N) of
        true -> al_vec([HasExt, NBt, Chunks]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((a__fn(p1))(xal_read_str_at(Bin, Pos)))((clo_v(p2))(xal_read_btbl_va_or_sym(Bin, p1, CdataVa, CdataLen, 16)), (cstr_v(p3))(xal_read_btbl_va_or_sym(Bin, p2, CdataVa, CdataLen, 1))),
                begin
                    _Chk = xal_check_range(Bin, p3, 4, "btbl fallback arity"),
                    ExtNow = case HasExt of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (is_list('clo-v') orelse is_list('cstr-v'))
                    end,
                    Nch = case al_truthy(ExtNow) of
                        true -> nil;
                        false -> [bytes_u64(0) | [bytes_u64('clo-v') | al_cons(bytes_u64('cstr-v'), Chunks)]]
                    end,
                    xal_collect_btbl_exp_fallback(Bin, al_wrap((p3 + 4)), N, Cinfo, ExtNow, al_wrap((NBt + 1)), Nch)
                end
            )
    end.

%% Collect all objects' BTBL entries and non-user code barriers in a single pass, building finished BTBL bytes on the fast path.
% -spec xal_collect_btbl_all(list(xal_idxobjpair()), xal_idxintmap(), xal_idxintmap(), boolean(), any(), boolean(), integer(), xal_strlist()) -> list().
xal_collect_btbl_all(Iobjs, CvaMap, ToffsMap, IsA64, ObjVlists, HasExt, NBt, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true ->
            FastBytes = case (NBt =:= 0) of
                true -> "";
                false -> case al_truthy(HasExt) of
                    true -> nil;
                    false -> bytes_concat(lists:reverse(al_cons(xal_zeros(24), Chunks)))
                end
            end,
            al_vec([NBt, HasExt, FastBytes]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Cinfo = xal_obj_cinfo(CvaMap, Idx, Obj),
            Btbin = xal_obj_btbl(Obj),
            Btlen = al_len(Btbin),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            R = case (Btlen > 0) of
                true -> xal_collect_btbl_bin(Btbin, 0, Btlen, Cinfo, HasExt, NBt, Chunks, bytes_u64(0));
                false -> case ((not al_truthy(al_at(Obj, 2))) andalso (Elen > 0)) of
                    true -> xal_collect_btbl_exp_fallback(Ebin, 0, Elen, Cinfo, HasExt, NBt, Chunks);
                    false -> al_vec([HasExt, NBt, Chunks])
                end
            end,
            Ext1 = al_at(R, 0),
            N1 = al_at(R, 1),
            Ch1 = al_at(R, 2),
            BarVa = xal_obj_barrier_va(Obj, Idx, ToffsMap, IsA64, ObjVlists),
            N2 = case al_truthy(BarVa) of
                true -> al_wrap((N1 + 1));
                false -> N1
            end,
            Ch2 = case ((BarVa =:= nil orelse BarVa =:= []) orelse al_truthy(Ext1)) of
                true -> Ch1;
                false -> [bytes_u64(BarVa) | [bytes_u64(0) | al_cons(bytes_u64(1), Ch1)]]
            end,
            xal_collect_btbl_all(al_cdr(Iobjs), CvaMap, ToffsMap, IsA64, ObjVlists, Ext1, N2, Ch2)
    end.

%% Run the fast single-pass BTBL collector across all objects, returning entry count, external-ref flag, and optional finished bytes.
% -spec xal_collect_btbl_fast(list(xal_idxobjpair()), xal_idxintmap(), xal_idxintmap(), boolean(), any()) -> any().
xal_collect_btbl_fast(Iobjs, CvaMap, ToffsMap, IsA64, ObjVlists) ->
    R = xal_collect_btbl_all(Iobjs, CvaMap, ToffsMap, IsA64, ObjVlists, nil, 0, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2)}.

%% Pass 2a: Resolve external rel-syms-bin -> flat u64 VA string, with lazy xclo:* fallback!
%% Resolve one object's interned external symbols into a packed u64 VA table, recording any missing symbols.
% -spec xal_resolve_obj_syms_loop(string(), integer(), integer(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist(), boolean()) -> list().
xal_resolve_obj_syms_loop(Bin, Pos, N, SymVa, MissMap, MissRev, VasRev, HadMiss) ->
    case (Pos >= N) of
        true ->
            al_vec([
                case (VasRev =:= nil orelse VasRev =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(VasRev))
                end,
                MissMap,
                MissRev,
                HadMiss
            ]);
        false ->
            {values, Sym, Npos} = xal_read_str_at(Bin, Pos),
            Va = maps:get(Sym, SymVa, nil),
            case al_truthy(Va) of
                true -> xal_resolve_obj_syms_loop(
                    Bin,
                    Npos,
                    N,
                    SymVa,
                    MissMap,
                    MissRev,
                    al_cons(bytes_u64(Va), VasRev),
                    HadMiss
                );
                false -> case al_truthy(maps:get(Sym, MissMap, nil)) of
                    true -> xal_resolve_obj_syms_loop(
                        Bin,
                        Npos,
                        N,
                        SymVa,
                        MissMap,
                        MissRev,
                        al_cons(bytes_u64(0), VasRev),
                        true
                    );
                    false -> xal_resolve_obj_syms_loop(
                        Bin,
                        Npos,
                        N,
                        SymVa,
                        al_put(MissMap, Sym, true),
                        al_cons(Sym, MissRev),
                        al_cons(bytes_u64(0), VasRev),
                        true
                    )
                end
            end
    end.

%% Resolve an object's rel-syms binary against global sym-va and accumulate unresolved symbol names.
% -spec xal_resolve_obj(string(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_resolve_obj(Rbin, SymVa, MissMap, MissRev) ->
    R = xal_resolve_obj_syms_loop(Rbin, 0, al_len(Rbin), SymVa, MissMap, MissRev, nil, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Resolve external symbol VA tables for all objects, tracking which objects had unresolved symbols.
% -spec xal_resolve_all_objs_loop(list(xal_idxobjpair()), xal_intmap(), xal_strset(), xal_strlist(), xal_idxstrmap(), list(xal_idxobjpair())) -> list().
xal_resolve_all_objs_loop(Iobjs, SymVa, MissMap, MissRev, VasMap, MissIobjs) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> al_vec([VasMap, MissMap, MissRev, lists:reverse(MissIobjs)]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Rbin = al_at(al_cdr(Pair), 13),
            case (al_len(Rbin) =:= 0) of
                true ->
                    xal_resolve_all_objs_loop(
                        al_cdr(Iobjs),
                        SymVa,
                        MissMap,
                        MissRev,
                        al_put(VasMap, Idx, ""),
                        MissIobjs
                    );
                false ->
                    {values, Vbin, Mm2, Mr2, Hmiss} = xal_resolve_obj(Rbin, SymVa, MissMap, MissRev),
                    xal_resolve_all_objs_loop(
                        al_cdr(Iobjs),
                        SymVa,
                        Mm2,
                        Mr2,
                        al_put(VasMap, Idx, Vbin),
                        case al_truthy(Hmiss) of
                            true -> al_cons(Pair, MissIobjs);
                            false -> MissIobjs
                        end
                    )
            end
    end.

%% Run Pass 2a symbol resolution across all objects to produce per-object VA tables and missing-symbol lists.
% -spec xal_resolve_all_objs(list(xal_idxobjpair()), xal_intmap()) -> any().
xal_resolve_all_objs(Iobjs, SymVa) ->
    R = xal_resolve_all_objs_loop(Iobjs, SymVa, #{}, nil, #{}, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Check whether any unresolved symbol starts with 'xclo:', triggering lazy closure symbol registration.
% -spec xal_has_xclo_sym(xal_strlist()) -> boolean().
xal_has_xclo_sym(Syms) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> nil;
        false ->
            S = al_car(Syms),
            case ((al_len(S) >= 5) andalso al_truthy(string_eq_at(S, 0, "xclo:"))) of
                true -> true;
                false -> xal_has_xclo_sym(al_cdr(Syms))
            end
    end.

%% Scan xclo-defs-bin in forward object order (last-defun-wins, except first-wins for a COMDAT template instance),
%% inserting ONLY syms needed in need-map!
% -spec xal_scan_xclo_defs_loop(string(), integer(), integer(), integer(), integer(), xal_strset(), xal_intmap()) -> xal_intmap().
xal_scan_xclo_defs_loop(Xbin, Pos, N, Cva, CdataLen, NeedMap, SymVa) ->
    case (Pos >= N) of
        true -> SymVa;
        false ->
            Off = xal_read_u32_at(Xbin, Pos),
            Slen = xal_read_u32_at(Xbin, al_wrap((Pos + 4))),
            S0 = al_wrap((Pos + 8)),
            Sym = xal_read_slice_at(Xbin, S0, Slen, "xclo def sym"),
            S1 = al_wrap((S0 + Slen)),
            case ((Off < 0) orelse (al_wrap((Off + 16)) > CdataLen)) of
                true -> error("xclo def offset out of range");
                false -> case (al_truthy(maps:get(Sym, NeedMap, nil)) andalso
                    (not (al_truthy(xal_comdat_sym_p(Sym)) andalso maps:is_key(Sym, SymVa)))) of
                    true -> xal_scan_xclo_defs_loop(
                        Xbin,
                        S1,
                        N,
                        Cva,
                        CdataLen,
                        NeedMap,
                        al_put(SymVa, Sym, al_wrap((Cva + Off)))
                    );
                    false -> xal_scan_xclo_defs_loop(Xbin, S1, N, Cva, CdataLen, NeedMap, SymVa)
                end
            end
    end.

%% Lazily register only the deferred xclo:* closure VAs actually referenced by relocations or exports.
% -spec xal_resolve_lazy_xclo(list(xal_idxobjpair()), xal_idxintmap(), xal_strset(), xal_intmap()) -> xal_intmap().
xal_resolve_lazy_xclo(Iobjs, CvaMap, NeedMap, SymVa) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> SymVa;
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Xbin = al_at(Obj, 15),
            Xlen = al_len(Xbin),
            case (Xlen =:= 0) of
                true -> xal_resolve_lazy_xclo(al_cdr(Iobjs), CvaMap, NeedMap, SymVa);
                false ->
                    xal_resolve_lazy_xclo(
                        al_cdr(Iobjs),
                        CvaMap,
                        NeedMap,
                        xal_scan_xclo_defs_loop(
                            Xbin,
                            0,
                            Xlen,
                            maps:get(Idx, CvaMap, nil),
                            al_len(al_at(Obj, 6)),
                            NeedMap,
                            SymVa
                        )
                    )
            end
    end.

%% Re-resolve only objects that previously missed symbols after lazy xclo:* registration populates sym-va.
% -spec xal_reresolve_missed_objs(list(xal_idxobjpair()), xal_intmap(), xal_idxstrmap(), xal_strset(), xal_strlist()) -> any().
xal_reresolve_missed_objs(MissIobjs, SymVa, VasMap, Mm, Mr) ->
    case (MissIobjs =:= nil orelse MissIobjs =:= []) of
        true -> {values, VasMap, Mm, Mr};
        false ->
            Pair = al_car(MissIobjs),
            Idx = al_car(Pair),
            Rbin = al_at(al_cdr(Pair), 13),
            {values, Vbin, Mm2, Mr2, _Hm} = xal_resolve_obj(Rbin, SymVa, Mm, Mr),
            xal_reresolve_missed_objs(al_cdr(MissIobjs), SymVa, al_put(VasMap, Idx, Vbin), Mm2, Mr2)
    end.

%% Verify every symbol in a list (such as init_syms) is defined in sym-va, recording any missing entries.
% -spec xal_check_sym_list(xal_strlist(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_check_sym_list(Syms, SymVa, MissMap, MissRev) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> {values, MissMap, MissRev};
        false ->
            S = al_car(Syms),
            case (al_truthy(maps:get(S, SymVa, nil)) orelse al_truthy(maps:get(S, MissMap, nil))) of
                true -> xal_check_sym_list(al_cdr(Syms), SymVa, MissMap, MissRev);
                false -> xal_check_sym_list(al_cdr(Syms), SymVa, al_put(MissMap, S, true), al_cons(S, MissRev))
            end
    end.

%% Collect any external string symbols referenced by exports (only called when has-ext=t)
% -spec xal_collect_ext_exp_obj(string(), integer(), integer(), xal_intpair(), xal_intmap(), xal_strset(), xal_strlist()) -> list().
xal_collect_ext_exp_obj(Bin, Pos, N, Cinfo, SymVa, Mm, Mr) ->
    case (Pos >= N) of
        true -> al_vec([Mm, Mr]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((a__fn(p1))(xal_read_str_at(Bin, Pos)))((clo_v(p2))(xal_read_exp_va_or_sym(Bin, p1, CdataVa, CdataLen, 16)), (cstr_v(p3))(xal_read_exp_va_or_sym(Bin, p2, CdataVa, CdataLen, 8))),
                begin
                    _Chk = xal_check_range(Bin, p3, 4, "export arity"),
                    {values, Mm2, Mr2} = xal_note_missing2(
                        'clo-v',
                        xal_field_va('clo-v', SymVa),
                        'cstr-v',
                        xal_field_va('cstr-v', SymVa),
                        Mm,
                        Mr
                    ),
                    xal_collect_ext_exp_obj(Bin, al_wrap((p3 + 4)), N, Cinfo, SymVa, Mm2, Mr2)
                end
            )
    end.

%% Collect unresolved external closure/cstring symbols referenced by EXPORT tables across all objects.
% -spec xal_collect_ext_exp_all(list(xal_idxobjpair()), xal_idxintmap(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_collect_ext_exp_all(Iobjs, CvaMap, SymVa, Mm, Mr) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, Mm, Mr};
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            case (Elen =:= 0) of
                true -> xal_collect_ext_exp_all(al_cdr(Iobjs), CvaMap, SymVa, Mm, Mr);
                false ->
                    R = xal_collect_ext_exp_obj(Ebin, 0, Elen, xal_obj_cinfo(CvaMap, Idx, Obj), SymVa, Mm, Mr),
                    xal_collect_ext_exp_all(al_cdr(Iobjs), CvaMap, SymVa, al_at(R, 0), al_at(R, 1))
            end
    end.

%% Slow-path export table builder (only used when duplicate exports OR external export syms exist!)
%% Preserves EXACT first-seen insertion order with last-defun-wins via tiny dups & dup-done maps!
% -spec xal_build_exps_slow_obj(string(), integer(), integer(), xal_intpair(), xal_vecmap(), xal_strset(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> list().
xal_build_exps_slow_obj(Bin, Pos, N, Cinfo, Dups, DupDone, SymVa, Mm, Mr, Chunks) ->
    case (Pos >= N) of
        true -> al_vec([DupDone, Mm, Mr, Chunks]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((fn(p1))(xal_read_str_at(Bin, Pos)))((clo_v(p2))(xal_read_exp_va_or_sym(Bin, p1, CdataVa, CdataLen, 16)), (cstr_v(p3))(xal_read_exp_va_or_sym(Bin, p2, CdataVa, CdataLen, 8))),
                begin
                    Ar = xal_u32_to_i32(xal_read_u32_at(Bin, p3)),
                    Np = al_wrap((p3 + 4)),
                    Drec = maps:get(fn, Dups, nil),
                    case (al_truthy(Drec) andalso al_truthy(maps:get(fn, DupDone, nil))) of
                        true -> xal_build_exps_slow_obj(Bin, Np, N, Cinfo, Dups, DupDone, SymVa, Mm, Mr, Chunks);
                        false ->
                            Ndone = case al_truthy(Drec) of
                                true -> al_put(DupDone, fn, true);
                                false -> DupDone
                            end,
                            Row = case Drec of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    al_vec(['clo-v', 'cstr-v', Ar])
                            end,
                            {values, Mm2, Mr2, Ch2} = xal_slow_row(al_at(Row, 2), al_at(Row, 0), al_at(Row, 1), SymVa, Mm, Mr, Chunks),
                            xal_build_exps_slow_obj(Bin, Np, N, Cinfo, Dups, Ndone, SymVa, Mm2, Mr2, Ch2)
                    end
                end
            )
    end.

%% Build the null-terminated xa_exports_table on the slow path when duplicate exports or external refs exist.
% -spec xal_build_exps_slow_all(list(xal_idxobjpair()), xal_idxintmap(), boolean(), xal_vecmap(), xal_strset(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> list().
xal_build_exps_slow_all(Iobjs, CvaMap, HasBtbl, Dups, DupDone, SymVa, Mm, Mr, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true ->
            al_vec([
                case al_truthy(Mr) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(al_cons(xal_exports_term_bytes(HasBtbl), Chunks)))
                end,
                Mm,
                Mr
            ]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            case (Elen =:= 0) of
                true -> xal_build_exps_slow_all(al_cdr(Iobjs), CvaMap, HasBtbl, Dups, DupDone, SymVa, Mm, Mr, Chunks);
                false ->
                    R = xal_build_exps_slow_obj(
                        Ebin,
                        0,
                        Elen,
                        xal_obj_cinfo(CvaMap, Idx, Obj),
                        Dups,
                        DupDone,
                        SymVa,
                        Mm,
                        Mr,
                        Chunks
                    ),
                    xal_build_exps_slow_all(
                        al_cdr(Iobjs),
                        CvaMap,
                        HasBtbl,
                        Dups,
                        al_at(R, 0),
                        SymVa,
                        al_at(R, 1),
                        al_at(R, 2),
                        al_at(R, 3)
                    )
            end
    end.

%% Entrypoint for slow-path xa_exports_table construction preserving first-seen order with last-definition-wins.
% -spec xal_build_exps_slow(list(xal_idxobjpair()), list(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_build_exps_slow(Iobjs, Cfg, SymVa, Mm, Mr) ->
    R = xal_build_exps_slow_all(Iobjs, al_at(Cfg, 0), al_at(Cfg, 2), al_at(Cfg, 1), #{}, SymVa, Mm, Mr, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2)}.

%% Collect unresolved external closure/cstring symbols from one object's packed BTBL section.
% -spec xal_collect_ext_btbl_bin(string(), integer(), integer(), xal_intpair(), xal_intmap(), xal_strset(), xal_strlist()) -> list().
xal_collect_ext_btbl_bin(Bin, Pos, N, Cinfo, SymVa, Mm, Mr) ->
    case (Pos >= N) of
        true -> al_vec([Mm, Mr]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((clo_v(p1))(xal_read_btbl_va_or_sym(Bin, Pos, CdataVa, CdataLen, 16)))((cstr_v(p2))(xal_read_btbl_va_or_sym(Bin, p1, CdataVa, CdataLen, 1)), (mm2(mr2))(xal_note_missing2(
                    'clo-v',
                    xal_field_va('clo-v', SymVa),
                    'cstr-v',
                    xal_field_va('cstr-v', SymVa),
                    Mm,
                    Mr
                ))),
                xal_collect_ext_btbl_bin(Bin, p2, N, Cinfo, SymVa, mm2, mr2)
            )
    end.

%% Collect unresolved external closure/cstring symbols referenced by BTBL entries across all objects.
% -spec xal_collect_ext_btbl_all(list(xal_idxobjpair()), xal_idxintmap(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_collect_ext_btbl_all(Iobjs, CvaMap, SymVa, Mm, Mr) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, Mm, Mr};
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Cinfo = xal_obj_cinfo(CvaMap, Idx, Obj),
            Btbin = xal_obj_btbl(Obj),
            Btlen = al_len(Btbin),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            case (Btlen > 0) of
                true -> R = xal_collect_ext_btbl_bin(Btbin, 0, Btlen, Cinfo, SymVa, Mm, Mr),
                xal_collect_ext_btbl_all(al_cdr(Iobjs), CvaMap, SymVa, al_at(R, 0), al_at(R, 1));
                false -> case ((not al_truthy(al_at(Obj, 2))) andalso (Elen > 0)) of
                    true -> R_1 = xal_collect_ext_exp_obj(Ebin, 0, Elen, Cinfo, SymVa, Mm, Mr),
                    xal_collect_ext_btbl_all(al_cdr(Iobjs), CvaMap, SymVa, al_at(R_1, 0), al_at(R_1, 1));
                    false -> xal_collect_ext_btbl_all(al_cdr(Iobjs), CvaMap, SymVa, Mm, Mr)
                end
            end
    end.

%% Resolve and emit one object's packed BTBL records on the slow path (when external symbol refs exist).
% -spec xal_build_btbl_slow_bin(string(), integer(), integer(), xal_intpair(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> list().
xal_build_btbl_slow_bin(Bin, Pos, N, Cinfo, SymVa, Mm, Mr, Chunks) ->
    case (Pos >= N) of
        true -> al_vec([Mm, Mr, Chunks]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((clo_v(p1))(xal_read_btbl_va_or_sym(Bin, Pos, CdataVa, CdataLen, 16)))((cstr_v(p2))(xal_read_btbl_va_or_sym(Bin, p1, CdataVa, CdataLen, 1)), (mm2(mr2, ch2))(xal_slow_row(0, 'clo-v', 'cstr-v', SymVa, Mm, Mr, Chunks))),
                xal_build_btbl_slow_bin(Bin, p2, N, Cinfo, SymVa, mm2, mr2, ch2)
            )
    end.

%% Resolve and emit a legacy non-runtime object's EXPORT records as BTBL entries on the slow path.
% -spec xal_build_btbl_slow_exp(string(), integer(), integer(), xal_intpair(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> list().
xal_build_btbl_slow_exp(Bin, Pos, N, Cinfo, SymVa, Mm, Mr, Chunks) ->
    case (Pos >= N) of
        true -> al_vec([Mm, Mr, Chunks]);
        false ->
            CdataVa = al_car(Cinfo),
            CdataLen = al_cdr(Cinfo),
            xal_binds(
                ((a__fn(p1))(xal_read_str_at(Bin, Pos)))((clo_v(p2))(xal_read_btbl_va_or_sym(Bin, p1, CdataVa, CdataLen, 16)), (cstr_v(p3))(xal_read_btbl_va_or_sym(Bin, p2, CdataVa, CdataLen, 1))),
                begin
                    _Chk = xal_check_range(Bin, p3, 4, "btbl slow fallback arity"),
                    {values, Mm2, Mr2, Ch2} = xal_slow_row(0, 'clo-v', 'cstr-v', SymVa, Mm, Mr, Chunks),
                    xal_build_btbl_slow_exp(Bin, al_wrap((p3 + 4)), N, Cinfo, SymVa, Mm2, Mr2, Ch2)
                end
            )
    end.

%% Build the null-terminated BTBL section across all objects on the slow path when external BTBL symbol refs exist.
% -spec xal_build_btbl_slow_all(list(xal_idxobjpair()), xal_idxintmap(), xal_idxintmap(), boolean(), any(), xal_intmap(), xal_strset(), xal_strlist(), xal_strlist()) -> list().
xal_build_btbl_slow_all(Iobjs, CvaMap, ToffsMap, IsA64, ObjVlists, SymVa, Mm, Mr, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true ->
            al_vec([
                case al_truthy(Mr) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(al_cons(xal_zeros(24), Chunks)))
                end,
                Mm,
                Mr
            ]);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Cinfo = xal_obj_cinfo(CvaMap, Idx, Obj),
            Btbin = xal_obj_btbl(Obj),
            Btlen = al_len(Btbin),
            Ebin = al_at(Obj, 14),
            Elen = al_len(Ebin),
            R = case (Btlen > 0) of
                true -> xal_build_btbl_slow_bin(Btbin, 0, Btlen, Cinfo, SymVa, Mm, Mr, Chunks);
                false -> case ((not al_truthy(al_at(Obj, 2))) andalso (Elen > 0)) of
                    true -> xal_build_btbl_slow_exp(Ebin, 0, Elen, Cinfo, SymVa, Mm, Mr, Chunks);
                    false -> al_vec([Mm, Mr, Chunks])
                end
            end,
            Mm1 = al_at(R, 0),
            Mr1 = al_at(R, 1),
            Ch1 = al_at(R, 2),
            BarVa = xal_obj_barrier_va(Obj, Idx, ToffsMap, IsA64, ObjVlists),
            Ch2 = case ((BarVa =:= nil orelse BarVa =:= []) orelse al_truthy(Mr1)) of
                true -> Ch1;
                false -> [bytes_u64(BarVa) | [bytes_u64(0) | al_cons(bytes_u64(1), Ch1)]]
            end,
            xal_build_btbl_slow_all(al_cdr(Iobjs), CvaMap, ToffsMap, IsA64, ObjVlists, SymVa, Mm1, Mr1, Ch2)
    end.

%% Entrypoint for slow-path BTBL construction resolving external symbol references and appending per-object barriers.
% -spec xal_build_btbl_slow(list(xal_idxobjpair()), list(), xal_intmap(), xal_strset(), xal_strlist()) -> any().
xal_build_btbl_slow(Iobjs, Cfg, SymVa, Mm, Mr) ->
    R = xal_build_btbl_slow_all(
        Iobjs,
        al_at(Cfg, 0),
        al_at(Cfg, 1),
        al_at(Cfg, 2),
        al_at(Cfg, 3),
        SymVa,
        Mm,
        Mr,
        nil
    ),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2)}.

%% Take at most the first k elements from a list (used to bound missing-symbol diagnostics).
% -spec xal_take_n(list(A), integer(), list(A)) -> list(A).
xal_take_n(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> lists:reverse(Acc);
        false -> xal_take_n(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Format up to 20 unresolved symbol names (plus remaining count) into a link error message.
% -spec xal_format_missing(xal_strlist()) -> string().
xal_format_missing(MissList) ->
    Tot = xal_list_len(MissList),
    Prev = string_join(xal_take_n(MissList, 20, nil), ", "),
    More = case (Tot > 20) of
        true -> (" (+" ++ al_str(al_wrap((Tot - 20))) ++ " more)");
        false -> ""
    end,
    bytes_concat(["Unresolved symbols (", al_str(Tot), "): ", Prev, More]).

%% Pass 2b: Per-object and split-slice relocation patching (local bit31 or packed external VA index)
%% Resolve a local relocation from its section VA, or index the packed external VA table directly.
% -spec xal_resolve_target(integer(), list(integer()), string()) -> any().
xal_resolve_target(Tc, BaseVas, VasBin) ->
    case (Tc >= 2147483648) of
        true -> Bva = al_at(BaseVas, ((Tc bsr 29) band 3)),
        case (Bva =:= 0) of
            true -> nil;
            false -> al_wrap((Bva + (Tc band 536870911)))
        end;
        false -> case (Tc < (al_len(VasBin) bsr 3)) of
            true -> bytes_u64_at(VasBin, al_wrap((Tc bsl 3)));
            false -> error("Relocation symbol index out of bounds")
        end
    end.

%% Apply sorted x86-64 PC-relative relocations. The bias translates object offsets into a job's text slice.
% -spec xal_patch_text_loop(string(), integer(), integer(), string(), integer(), integer(), list(integer()), string(), integer(), integer(), xal_strlist(), string()) -> list().
xal_patch_text_loop(Tbytes, Tlim, PcBase, RelBin, Pos, Rend, BaseVas, VasBin, Bias, Prev, Chunks, ObjId) ->
    case (Pos >= Rend) of
        true ->
            C2 = case (Prev < Tlim) of
                true -> al_cons(al_sub(Tbytes, Prev, Tlim), Chunks);
                false -> Chunks
            end,
            al_vec([bytes_concat(lists:reverse(C2)), nil]);
        false ->
            RelOff = al_wrap((bytes_u32_at(RelBin, Pos) - Bias)),
            End = al_wrap((RelOff + 4)),
            case (End > Tlim) of
                true -> al_vec([nil, ("Object " ++ ObjId ++ ": TEXT_REL32 offset out of range")]);
                false -> case (RelOff < Prev) of
                    true -> al_vec([nil, ("Object " ++ ObjId ++ ": overlapping or unsorted TEXT_REL32")]);
                    false -> Tc = bytes_u32_at(RelBin, al_wrap((Pos + 4))),
                    Tva = xal_resolve_target(Tc, BaseVas, VasBin),
                    case (Tva =:= nil orelse Tva =:= []) of
                        true -> al_vec([nil, ("Object " ++ ObjId ++ ": local relocation targets unallocated section")]);
                        false ->
                            Rel = al_wrap((Tva - al_wrap((PcBase + RelOff)))),
                            case ((Rel < -2147483648) orelse (Rel > 2147483647)) of
                                true -> al_vec([nil, ("Object " ++ ObjId ++ ": TEXT_REL32 overflow")]);
                                false ->
                                    C1 = case (RelOff > Prev) of
                                        true -> al_cons(al_sub(Tbytes, Prev, RelOff), Chunks);
                                        false -> Chunks
                                    end,
                                    C2_1 = al_cons(bytes_u32(Rel), C1),
                                    xal_patch_text_loop(
                                        Tbytes,
                                        Tlim,
                                        PcBase,
                                        RelBin,
                                        al_wrap((Pos + 8)),
                                        Rend,
                                        BaseVas,
                                        VasBin,
                                        Bias,
                                        End,
                                        C2_1,
                                        ObjId
                                    )
                            end
                    end
                end
            end
    end.

%% Apply sorted AArch64 relocations (CALL26/JUMP26 with veneers, ADRP+ADD ADR21, and ABS64) to a .text slice.
% -spec xal_patch_text_a64_loop(string(), integer(), integer(), string(), integer(), integer(), list(integer()), string(), any(), integer(), integer(), integer(), xal_strlist(), string()) -> list().
xal_patch_text_a64_loop(Tbytes, Tlim, TextVa, RelBin, Pos, Rend, BaseVas, VasBin, VeneerMap, Thresh, Bias, Prev, Chunks, ObjId) ->
    case (Pos >= Rend) of
        true ->
            C2 = case (Prev < Tlim) of
                true -> al_cons(al_sub(Tbytes, Prev, Tlim), Chunks);
                false -> Chunks
            end,
            al_vec([bytes_concat(lists:reverse(C2)), nil]);
        false ->
            RawOff = bytes_u32_at(RelBin, Pos),
            Kind = (RawOff bsr 29),
            RelOff = al_wrap(((RawOff band 536870911) - Bias)),
            End = al_wrap((RelOff + case (Kind >= 2) of
    true -> 8;
    false -> 4
end)),
            case (Kind > 3) of
                true -> al_vec([nil, ("Object " ++ ObjId ++ ": unknown AArch64 relocation kind")]);
                false -> case ((Kind < 3) andalso (not (((RawOff band 536870911) band 3) =:= 0))) of
                    true -> al_vec([nil, ("Object " ++ ObjId ++ ": unaligned AArch64 text relocation")]);
                    false -> case (End > Tlim) of
                        true -> al_vec([nil, ("Object " ++ ObjId ++ ": AArch64 text relocation offset out of range")]);
                        false -> case (RelOff < Prev) of
                            true -> al_vec([nil, ("Object " ++ ObjId ++ ": overlapping or unsorted AArch64 text relocation")]);
                            false -> Tc = bytes_u32_at(RelBin, al_wrap((Pos + 4))),
                            Tva = xal_resolve_target(Tc, BaseVas, VasBin),
                            case (Tva =:= nil orelse Tva =:= []) of
                                true -> al_vec([nil, ("Object " ++ ObjId ++ ": local relocation targets unallocated section")]);
                                false ->
                                    Pc = al_wrap((TextVa + RelOff)),
                                    C1 = case (RelOff > Prev) of
                                        true -> al_cons(al_sub(Tbytes, Prev, RelOff), Chunks);
                                        false -> Chunks
                                    end,
                                    case (Kind < 2) of
                                        true -> RawD = al_wrap((Tva - Pc)),
                                        UseV = xal_a64_outside_thresh(RawD, Thresh),
                                        EffTva = case al_truthy(UseV) of
                                            true -> case al_truthy(VeneerMap) of true -> maps:get(Tva, VeneerMap, nil); false -> nil end;
                                            false -> Tva
                                        end,
                                        case (EffTva =:= nil orelse EffTva =:= []) of
                                            true -> al_vec([nil, ("Object " ++ ObjId ++ ": missing AArch64 veneer for target")]);
                                            false ->
                                                Delta = case al_truthy(UseV) of
                                                    true -> al_wrap((EffTva - Pc));
                                                    false -> RawD
                                                end,
                                                case ((not ((Delta band 3) =:= 0)) orelse (Delta < -134217728) orelse (Delta > 134217724)) of
                                                    true -> al_vec([nil, ("Object " ++ ObjId ++ ": AArch64 CALL26/JUMP26 overflow")]);
                                                    false ->
                                                        BaseOp = case (Kind =:= 0) of
                                                            true -> 2483027968;
                                                            false -> 335544320
                                                        end,
                                                        Word = (BaseOp bor ((Delta bsr 2) band 67108863)),
                                                        C2_1 = al_cons(bytes_u32(Word), C1),
                                                        xal_patch_text_a64_loop(
                                                            Tbytes,
                                                            Tlim,
                                                            TextVa,
                                                            RelBin,
                                                            al_wrap((Pos + 8)),
                                                            Rend,
                                                            BaseVas,
                                                            VasBin,
                                                            VeneerMap,
                                                            Thresh,
                                                            Bias,
                                                            End,
                                                            C2_1,
                                                            ObjId
                                                        )
                                                end
                                        end;
                                        false -> case (Kind =:= 2) of
                                            true -> W0 = bytes_u32_at(Tbytes, RelOff),
                                            W1 = bytes_u32_at(Tbytes, al_wrap((RelOff + 4))),
                                            Rd = (W0 band 31),
                                            case (not (((W0 band 2667577344) =:= 2415919104) andalso
                                                ((W1 band 4290772992) =:= 2432696320) andalso
                                                ((W1 band 31) =:= Rd) andalso
                                                (((W1 bsr 5) band 31) =:= Rd) andalso
                                                (not (Rd =:= 31)))) of
                                                true -> al_vec([nil, ("Object " ++ ObjId ++ ": invalid AArch64 ADR21 template or rd=31")]);
                                                false ->
                                                    Pdelta = al_wrap(((Tva bsr 12) - (Pc bsr 12))),
                                                    case ((Pdelta < -1048576) orelse (Pdelta > 1048575)) of
                                                        true -> al_vec([nil, ("Object " ++ ObjId ++ ": AArch64 ADR21 overflow")]);
                                                        false ->
                                                            Immlo = (Pdelta band 3),
                                                            Immhi = ((Pdelta bsr 2) band 524287),
                                                            AdrpW = (2415919104 bor (al_wrap((Immlo bsl 29)) bor (al_wrap((Immhi bsl 5)) bor Rd))),
                                                            Lo12 = (Tva band 4095),
                                                            AddW = (2432696320 bor (al_wrap((Lo12 bsl 10)) bor (al_wrap((Rd bsl 5)) bor Rd))),
                                                            C2_2 = al_cons((bytes_u32(AdrpW) ++ bytes_u32(AddW)), C1),
                                                            xal_patch_text_a64_loop(
                                                                Tbytes,
                                                                Tlim,
                                                                TextVa,
                                                                RelBin,
                                                                al_wrap((Pos + 8)),
                                                                Rend,
                                                                BaseVas,
                                                                VasBin,
                                                                VeneerMap,
                                                                Thresh,
                                                                Bias,
                                                                End,
                                                                C2_2,
                                                                ObjId
                                                            )
                                                    end
                                            end;
                                            false -> C2_3 = al_cons(bytes_u64(Tva), C1),
                                            xal_patch_text_a64_loop(
                                                Tbytes,
                                                Tlim,
                                                TextVa,
                                                RelBin,
                                                al_wrap((Pos + 8)),
                                                Rend,
                                                BaseVas,
                                                VasBin,
                                                VeneerMap,
                                                Thresh,
                                                Bias,
                                                End,
                                                C2_3,
                                                ObjId
                                            )
                                        end
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Apply sorted 64-bit absolute relocations (CDATA_REL64) to a .cdata buffer.
% -spec xal_patch_cdata_loop(string(), integer(), string(), integer(), integer(), list(integer()), string(), integer(), xal_strlist(), string()) -> list().
xal_patch_cdata_loop(Cbytes, Clen, RelBin, Pos, Rlen, BaseVas, VasBin, Prev, Chunks, ObjId) ->
    case (Pos >= Rlen) of
        true ->
            C2 = case (Prev < Clen) of
                true -> al_cons(al_sub(Cbytes, Prev, Clen), Chunks);
                false -> Chunks
            end,
            al_vec([bytes_concat(lists:reverse(C2)), nil]);
        false ->
            RelOff = bytes_u32_at(RelBin, Pos),
            Tc = bytes_u32_at(RelBin, al_wrap((Pos + 4))),
            case ((RelOff < 0) orelse (al_wrap((RelOff + 8)) > Clen)) of
                true -> al_vec([nil, ("Object " ++ ObjId ++ ": CDATA_REL64 offset out of range")]);
                false -> case (RelOff < Prev) of
                    true -> al_vec([nil, ("Object " ++ ObjId ++ ": overlapping or unsorted CDATA_REL64")]);
                    false -> Tva = xal_resolve_target(Tc, BaseVas, VasBin),
                    case (Tva =:= nil orelse Tva =:= []) of
                        true -> al_vec([nil, ("Object " ++ ObjId ++ ": local relocation targets unallocated section")]);
                        false ->
                            C1 = case (RelOff > Prev) of
                                true -> al_cons(al_sub(Cbytes, Prev, RelOff), Chunks);
                                false -> Chunks
                            end,
                            C2_1 = al_cons(bytes_u64(Tva), C1),
                            xal_patch_cdata_loop(
                                Cbytes,
                                Clen,
                                RelBin,
                                al_wrap((Pos + 8)),
                                Rlen,
                                BaseVas,
                                VasBin,
                                al_wrap((RelOff + 8)),
                                C2_1,
                                ObjId
                            )
                    end
                end
            end
    end.

%% Patch a job's private .text slice using object-relative relocation offsets and the original section bases.
% -spec xal_patch_job_text(string(), string(), integer(), integer(), integer(), list(integer()), string(), any(), string()) -> list().
xal_patch_job_text(Tb, Tr, Rstart, Rend, Bias, Bvas, VasBin, A64Cfg, Oid) ->
    case (Rstart =:= Rend) of
        true -> al_vec([Tb, nil]);
        false ->
            TextVa = al_wrap((al_at(Bvas, 0) + Bias)),
            Tlim = al_len(Tb),
            case al_truthy(A64Cfg) of
                true ->
                    xal_patch_text_a64_loop(
                        Tb,
                        Tlim,
                        TextVa,
                        Tr,
                        Rstart,
                        Rend,
                        Bvas,
                        VasBin,
                        al_at(A64Cfg, 0),
                        al_at(A64Cfg, 1),
                        Bias,
                        0,
                        nil,
                        Oid
                    );
                false ->
                    xal_patch_text_loop(
                        Tb,
                        Tlim,
                        al_wrap((TextVa + 4)),
                        Tr,
                        Rstart,
                        Rend,
                        Bvas,
                        VasBin,
                        Bias,
                        0,
                        nil,
                        Oid
                    )
            end
    end.

%% Patch job vec (11 slots):
%% kind=0 (whole obj): #(0 idx tb tr cb cr bvas vbin oid work-size a64-cfg)
%% kind=1 (text slice): #(1 key tb tr (vec text-bias r0 r1) nil bvas vbin oid work-size a64-cfg)
%% kind=2 (cdata only): #(2 key nil nil cb cr bvas vbin oid work-size a64-cfg)
%% Execute one relocation-patching job (whole object, split .text slice, or .cdata-only) inside a temporary arena.
% -spec xal_exec_patch_job(list()) -> list().
xal_exec_patch_job(Job) ->
    % with-arena
    Kind = al_at(Job, 0),
    Key = al_at(Job, 1),
    Bvas = al_at(Job, 6),
    VasBin = al_at(Job, 7),
    _VasCheck = case ((al_len(VasBin) band 7) =:= 0) of
        true -> nil;
        false -> error("Truncated u64 table")
    end,
    Oid = al_at(Job, 8),
    A64Cfg = al_vec_get_or(Job, 10, nil),
    case (Kind =:= 0) of
        true -> Tb = al_at(Job, 2),
        Tr = al_at(Job, 3),
        Cb = al_at(Job, 4),
        Cr = al_at(Job, 5),
        PtRes = xal_patch_job_text(Tb, Tr, 0, al_len(Tr), 0, Bvas, VasBin, A64Cfg, Oid),
        case al_truthy(al_at(PtRes, 1)) of
            true -> al_vec([err, Key, al_at(PtRes, 1)]);
            false ->
                PcRes = case (al_len(Cr) =:= 0) of
                    true -> al_vec([Cb, nil]);
                    false -> xal_patch_cdata_loop(Cb, al_len(Cb), Cr, 0, al_len(Cr), Bvas, VasBin, 0, nil, Oid)
                end,
                case al_truthy(al_at(PcRes, 1)) of
                    true -> al_vec([err, Key, al_at(PcRes, 1)]);
                    false -> al_vec([ok, Key, al_cons(al_at(PtRes, 0), al_at(PcRes, 0))])
                end
        end;
        false -> case (Kind =:= 1) of
            true -> Tb_1 = al_at(Job, 2),
            Tr_1 = al_at(Job, 3),
            Rng = al_at(Job, 4),
            PtRes_1 = xal_patch_job_text(
                Tb_1,
                Tr_1,
                al_at(Rng, 1),
                al_at(Rng, 2),
                al_at(Rng, 0),
                Bvas,
                VasBin,
                A64Cfg,
                Oid
            ),
            case al_truthy(al_at(PtRes_1, 1)) of
                true -> al_vec([err, Key, al_at(PtRes_1, 1)]);
                false -> al_vec([ok, Key, al_at(PtRes_1, 0)])
            end;
            false -> Cb_1 = al_at(Job, 4),
            Cr_1 = al_at(Job, 5),
            PcRes_1 = xal_patch_cdata_loop(Cb_1, al_len(Cb_1), Cr_1, 0, al_len(Cr_1), Bvas, VasBin, 0, nil, Oid),
            case al_truthy(al_at(PcRes_1, 1)) of
                true -> al_vec([err, Key, al_at(PcRes_1, 1)]);
                false -> al_vec([ok, Key, al_at(PcRes_1, 0)])
            end
        end
    end.

%% Actor worker loop receiving relocation patch jobs and returning tagged patched byte chunks until nil shutdown.
% !caps: !actors
% -spec xal_patch_worker_loop(pid()) -> any().
xal_patch_worker_loop(Parent) ->
    Cont = receive
        nil -> nil;
        Job -> (Parent ! al_cons(self(), xal_exec_patch_job(Job))),
        true
    end,
    case al_truthy(Cont) of
        true -> xal_patch_worker_loop(Parent);
        false -> nil
    end.

%% Coordinator loop collecting parallel relocation patch results and draining workers cleanly on completion or error.
% !caps: !actors
% -spec xal_patch_pool_loop(xal_veclist(), integer(), #{integer() => any()}, any()) -> any().
xal_patch_pool_loop(RemJobs, Pending, Pmap, FirstErr) ->
    case (Pending =< 0) of
        true -> {values, Pmap, FirstErr};
        false ->
            Wrap = receive AlMsg_1 -> AlMsg_1 end,
            Wpid = al_car(Wrap),
            Res = al_cdr(Wrap),
            Tag = al_at(Res, 0),
            Key = al_at(Res, 1),
            Npmap = case (Tag =:= ok) of
                true -> al_put(Pmap, Key, al_at(Res, 2));
                false -> Pmap
            end,
            Nerr = case ((Tag =:= err) andalso (FirstErr =:= nil orelse FirstErr =:= [])) of
                true -> al_at(Res, 2);
                false -> FirstErr
            end,
            case ((RemJobs =:= nil orelse RemJobs =:= []) orelse al_truthy(Nerr)) of
                true ->
                    (Wpid ! nil),
                    xal_patch_pool_loop(RemJobs, al_wrap((Pending - 1)), Npmap, Nerr);
                false ->
                    (Wpid ! al_car(RemJobs)),
                    xal_patch_pool_loop(al_cdr(RemJobs), Pending, Npmap, Nerr)
            end
    end.

%% Run relocation patch jobs sequentially when workers <= 1 or only one job exists.
% -spec xal_patch_seq_loop(xal_veclist(), #{integer() => any()}) -> any().
xal_patch_seq_loop(Jobs, Pmap) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> {values, Pmap, nil};
        false ->
            Res = xal_exec_patch_job(al_car(Jobs)),
            case (al_at(Res, 0) =:= err) of
                true -> {values, nil, al_at(Res, 2)};
                false -> xal_patch_seq_loop(al_cdr(Jobs), al_put(Pmap, al_at(Res, 1), al_at(Res, 2)))
            end
    end.

%% Spawn n actor workers for parallel relocation patching.
% !caps: !actors
% -spec xal_spawn_patch_workers(pid(), integer(), list(pid())) -> list(pid()).
xal_spawn_patch_workers(Parent, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xal_spawn_patch_workers(
                Parent,
                al_wrap((N - 1)),
                al_cons(spawn(fun() -> xal_patch_worker_loop(Parent) end), Acc)
            )
    end.

%% Sum relocation work bytes across patch jobs to avoid actor-spawn overhead on small links.
% -spec xal_sum_patch_work(xal_veclist(), integer()) -> integer().
xal_sum_patch_work(Jobs, Acc) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> Acc;
        false -> xal_sum_patch_work(al_cdr(Jobs), al_wrap((Acc + al_at(al_car(Jobs), 9))))
    end.

%% Execute relocation patch jobs sequentially for small links (<256 KiB reloc work) or across a work-stealing LPT actor pool.
% !caps: !actors
% -spec xal_run_patch_jobs(xal_veclist(), integer()) -> any().
xal_run_patch_jobs(Jobs, Workers) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> {values, #{}, nil};
        false -> case ((Workers =< 1) orelse al_null(al_cdr(Jobs)) orelse (xal_sum_patch_work(Jobs, 0) < 262144)) of
            true -> xal_patch_seq_loop(Jobs, #{});
            false -> Sorted = xal_sort_vdesc(Jobs, 9),
            Nw = xal_min2(Workers, xal_list_len(Sorted)),
            Pids = xal_spawn_patch_workers(self(), Nw, nil),
            {values, Rem, Pend} = xal_dispatch_init(Pids, Sorted, 0),
            xal_patch_pool_loop(Rem, Pend, #{}, nil)
        end
    end.

%% Split huge .text (>= 32KB rel32 = 4096 relocs) into 4 parallel slices across workers!
% -spec xal_build_patch_jobs(list(xal_idxobjpair()), xal_idxintmap(), xal_idxintmap(), xal_idxintmap(), xal_idxintmap(), xal_idxstrmap(), integer(), any(), xal_veclist()) -> xal_veclist().
xal_build_patch_jobs(Iobjs, ToffsMap, GvaMap, MvaMap, CvaMap, VasMap, Workers, A64Cfg, Acc) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Tr = al_at(Obj, 11),
            Cr = al_at(Obj, 12),
            Trlen = al_len(Tr),
            Crlen = al_len(Cr),
            Work = al_wrap((Trlen + Crlen)),
            case (Work =:= 0) of
                true -> xal_build_patch_jobs(al_cdr(Iobjs), ToffsMap, GvaMap, MvaMap, CvaMap, VasMap, Workers, A64Cfg, Acc);
                false ->
                    Bvas = al_vec([
                        al_wrap((4194304 + maps:get(Idx, ToffsMap, nil))),
                        maps:get(Idx, GvaMap, nil),
                        maps:get(Idx, MvaMap, nil),
                        maps:get(Idx, CvaMap, nil)
                    ]),
                    Tb = al_at(Obj, 3),
                    Cb = al_at(Obj, 6),
                    Vbin = maps:get(Idx, VasMap, nil),
                    Oid = al_at(Obj, 0),
                    Basek = al_wrap((Idx bsl 3)),
                    JobA64 = case al_truthy(A64Cfg) of
                        true -> al_vec([maps:get(Idx, al_at(A64Cfg, 0), nil), al_at(A64Cfg, 1)]);
                        false -> nil
                    end,
                    case ((Workers > 1) andalso (Trlen >= 32768)) of
                        true ->
                            Tlen = al_len(Tb),
                            Q1 = ((Trlen bsr 2) band -8),
                            Q2 = ((Trlen bsr 1) band -8),
                            Q3 = (al_wrap((Q2 + Q1)) band -8),
                            R1 = xal_read_u32_at(Tr, Q1),
                            R2 = xal_read_u32_at(Tr, Q2),
                            R3 = xal_read_u32_at(Tr, Q3),
                            O1 = case al_truthy(A64Cfg) of
                                true -> (R1 band 536870911);
                                false -> R1
                            end,
                            O2 = case al_truthy(A64Cfg) of
                                true -> (R2 band 536870911);
                                false -> R2
                            end,
                            O3 = case al_truthy(A64Cfg) of
                                true -> (R3 band 536870911);
                                false -> R3
                            end,
                            case ((O1 =< O2) andalso (O2 =< O3) andalso (O3 =< Tlen)) of
                                true ->
                                    J0 = al_vec([
                                        1,
                                        al_wrap((Basek + 1)),
                                        al_sub(Tb, 0, O1),
                                        al_sub(Tr, 0, Q1),
                                        al_vec([0, 0, Q1]),
                                        nil,
                                        Bvas,
                                        Vbin,
                                        Oid,
                                        Q1,
                                        JobA64
                                    ]),
                                    J1 = al_vec([
                                        1,
                                        al_wrap((Basek + 2)),
                                        al_sub(Tb, O1, O2),
                                        al_sub(Tr, Q1, Q2),
                                        al_vec([O1, 0, al_wrap((Q2 - Q1))]),
                                        nil,
                                        Bvas,
                                        Vbin,
                                        Oid,
                                        al_wrap((Q2 - Q1)),
                                        JobA64
                                    ]),
                                    J2 = al_vec([
                                        1,
                                        al_wrap((Basek + 3)),
                                        al_sub(Tb, O2, O3),
                                        al_sub(Tr, Q2, Q3),
                                        al_vec([O2, 0, al_wrap((Q3 - Q2))]),
                                        nil,
                                        Bvas,
                                        Vbin,
                                        Oid,
                                        al_wrap((Q3 - Q2)),
                                        JobA64
                                    ]),
                                    J3 = al_vec([
                                        1,
                                        al_wrap((Basek + 4)),
                                        al_sub(Tb, O3, Tlen),
                                        al_sub(Tr, Q3, Trlen),
                                        al_vec([O3, 0, al_wrap((Trlen - Q3))]),
                                        nil,
                                        Bvas,
                                        Vbin,
                                        Oid,
                                        al_wrap((Trlen - Q3)),
                                        JobA64
                                    ]),
                                    A1 = [J3 | [J2 | [J1 | al_cons(J0, Acc)]]],
                                    A2 = case (Crlen > 0) of
                                        true -> al_cons(al_vec([2, al_wrap((Basek + 5)), nil, nil, Cb, Cr, Bvas, Vbin, Oid, Crlen, JobA64]), A1);
                                        false -> A1
                                    end,
                                    xal_build_patch_jobs(al_cdr(Iobjs), ToffsMap, GvaMap, MvaMap, CvaMap, VasMap, Workers, A64Cfg, A2);
                                false ->
                                    Job = al_vec([0, Basek, Tb, Tr, Cb, Cr, Bvas, Vbin, Oid, Work, JobA64]),
                                    xal_build_patch_jobs(
                                        al_cdr(Iobjs),
                                        ToffsMap,
                                        GvaMap,
                                        MvaMap,
                                        CvaMap,
                                        VasMap,
                                        Workers,
                                        A64Cfg,
                                        al_cons(Job, Acc)
                                    )
                            end;
                        false ->
                            Job_1 = al_vec([0, Basek, Tb, Tr, Cb, Cr, Bvas, Vbin, Oid, Work, JobA64]),
                            xal_build_patch_jobs(
                                al_cdr(Iobjs),
                                ToffsMap,
                                GvaMap,
                                MvaMap,
                                CvaMap,
                                VasMap,
                                Workers,
                                A64Cfg,
                                al_cons(Job_1, Acc)
                            )
                    end
            end
    end.

%% Final chunk assembly helpers (only ~250 whole-section chunks!)
%% Assemble aligned patched .text buffers (reassembling 4-way split slices) and AArch64 veneer islands in order.
% -spec xal_emit_texts_patched(list(xal_idxobjpair()), xal_idxintmap(), integer(), #{integer() => any()}, boolean(), any(), xal_strlist()) -> any().
xal_emit_texts_patched(Iobjs, ToffsMap, CurOff, Pmap, IsA64, ObjVlists, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, CurOff, Chunks};
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            ObjOff = maps:get(Idx, ToffsMap, nil),
            Pad = al_wrap((ObjOff - CurOff)),
            C0 = case (Pad > 0) of
                true ->
                    al_cons(case al_truthy(IsA64) of
    true -> xal_a64_nops(Pad);
    false -> xal_nops(Pad)
end, Chunks);
                false -> Chunks
            end,
            Basek = al_wrap((Idx bsl 3)),
            S0 = maps:get(al_wrap((Basek + 1)), Pmap, nil),
            Tlen = al_len(al_at(Obj, 3)),
            C1 = case al_truthy(S0) of
                true ->
                    S1 = maps:get(al_wrap((Basek + 2)), Pmap, nil),
                    S2 = maps:get(al_wrap((Basek + 3)), Pmap, nil),
                    S3 = maps:get(al_wrap((Basek + 4)), Pmap, nil),
                    [S3 | [S2 | [S1 | al_cons(S0, C0)]]];
                false ->
                    Pr = maps:get(Basek, Pmap, nil),
                    Tb = case al_truthy(Pr) of
                        true -> al_car(Pr);
                        false -> al_at(Obj, 3)
                    end,
                    case (Tlen > 0) of
                        true -> al_cons(Tb, C0);
                        false -> C0
                    end
            end,
            EndOff = al_wrap((ObjOff + Tlen)),
            Vlist = case al_truthy(IsA64) of
                true ->
                    case al_truthy(ObjVlists) of true -> maps:get(Idx, ObjVlists, nil); false -> nil end;
                false -> nil
            end,
            case al_truthy(Vlist) of
                true ->
                    {values, ToffV, C2} = xal_emit_a64_veneers(Vlist, EndOff, C1),
                    xal_emit_texts_patched(al_cdr(Iobjs), ToffsMap, ToffV, Pmap, IsA64, ObjVlists, C2);
                false -> xal_emit_texts_patched(al_cdr(Iobjs), ToffsMap, EndOff, Pmap, IsA64, ObjVlists, C1)
            end
    end.

%% Emit x86-64 relative CALL instructions for each unit init routine followed by leave/ret in xa_init_program.
% -spec xal_emit_init_calls(xal_strlist(), integer(), xal_intmap(), xal_strlist()) -> any().
xal_emit_init_calls(InitSyms, CurOff, SymVa, Chunks) ->
    case (InitSyms =:= nil orelse InitSyms =:= []) of
        true -> {values, al_wrap((CurOff + 2)), al_cons(xal_bytes_of([201, 195]), Chunks), nil};
        false ->
            Isym = al_car(InitSyms),
            Tva = maps:get(Isym, SymVa, nil),
            Rel = al_wrap((Tva - al_wrap((4194304 + al_wrap((CurOff + 5)))))),
            case ((Rel < -2147483648) orelse (Rel > 2147483647)) of
                true -> {values, 0, nil, ("xa_init_program TEXT_REL32 overflow for " ++ Isym)};
                false ->
                    xal_emit_init_calls(
                        al_cdr(InitSyms),
                        al_wrap((CurOff + 5)),
                        SymVa,
                        [bytes_u32(Rel) | al_cons(bytes_byte(232), Chunks)]
                    )
            end
    end.

%% Emit AArch64 BL calls (via veneers when out of range) for each unit init routine plus epilogue in xa_init_program.
% -spec xal_emit_init_calls_a64(xal_strlist(), integer(), xal_intmap(), any(), integer(), xal_strlist()) -> any().
xal_emit_init_calls_a64(InitSyms, CurOff, SymVa, VeneerMap, VeneerThresh, Chunks) ->
    case (InitSyms =:= nil orelse InitSyms =:= []) of
        true ->
            C1 = [bytes_u32(3596551104) | [bytes_u32(2831252477) | al_cons(bytes_u32(2432697279), Chunks)]],
            {values, al_wrap((CurOff + 12)), C1, nil};
        false ->
            Isym = al_car(InitSyms),
            Tva = maps:get(Isym, SymVa, nil),
            Pc = al_wrap((4194304 + CurOff)),
            RawD = al_wrap((Tva - Pc)),
            AbsD = case (RawD < 0) of
                true -> al_wrap((0 - RawD));
                false -> RawD
            end,
            UseV = (AbsD >= VeneerThresh),
            EffTva = case al_truthy(UseV) of
                true -> case al_truthy(VeneerMap) of true -> maps:get(Tva, VeneerMap, nil); false -> nil end;
                false -> Tva
            end,
            case (EffTva =:= nil orelse EffTva =:= []) of
                true -> {values, 0, nil, ("xa_init_program AArch64 veneer missing for " ++ Isym)};
                false ->
                    Delta = al_wrap((EffTva - Pc)),
                    case ((not ((Delta band 3) =:= 0)) orelse (Delta < -134217728) orelse (Delta > 134217724)) of
                        true -> {values, 0, nil, ("xa_init_program AArch64 CALL26 overflow for " ++ Isym)};
                        false ->
                            Word = (2483027968 bor ((Delta bsr 2) band 67108863)),
                            xal_emit_init_calls_a64(
                                al_cdr(InitSyms),
                                al_wrap((CurOff + 4)),
                                SymVa,
                                VeneerMap,
                                VeneerThresh,
                                al_cons(bytes_u32(Word), Chunks)
                            )
                    end
            end
    end.

%% Emit 16-byte AArch64 x16 absolute-branch veneer trampolines (movz/movk/movk/br x16) for each target VA.
% -spec xal_emit_a64_veneers(xal_intlist(), integer(), xal_strlist()) -> any().
xal_emit_a64_veneers(Tvas, CurOff, Chunks) ->
    case (Tvas =:= nil orelse Tvas =:= []) of
        true -> {values, CurOff, Chunks};
        false ->
            Tva = al_car(Tvas),
            W0 = (3531603984 bor al_wrap(((Tva band 65535) bsl 5))),
            W1 = (4070572048 bor al_wrap((((Tva bsr 16) band 65535) bsl 5))),
            W2 = (4072669200 bor al_wrap((((Tva bsr 32) band 65535) bsl 5))),
            W3 = 3592356352,
            C1 = [bytes_u32(W3) | [bytes_u32(W2) | [bytes_u32(W1) | al_cons(bytes_u32(W0), Chunks)]]],
            xal_emit_a64_veneers(al_cdr(Tvas), al_wrap((CurOff + 16)), C1)
    end.

%% Assemble 8-byte-aligned patched .cdata sections into the ELF data segment chunk list.
% -spec xal_emit_cdatas_patched(list(xal_idxobjpair()), integer(), #{integer() => any()}, xal_strlist()) -> any().
xal_emit_cdatas_patched(Iobjs, CurDlen, Pmap, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, CurDlen, Chunks};
        false ->
            Pair = al_car(Iobjs),
            Idx = al_car(Pair),
            Obj = al_cdr(Pair),
            Basek = al_wrap((Idx bsl 3)),
            COnly = maps:get(al_wrap((Basek + 5)), Pmap, nil),
            Pr = case al_truthy(COnly) of
                true -> nil;
                false -> maps:get(Basek, Pmap, nil)
            end,
            Cb = case al_truthy(COnly) of
                true -> COnly;
                false -> case al_truthy(Pr) of
                    true -> al_cdr(Pr);
                    false -> al_at(Obj, 6)
                end
            end,
            Clen = al_len(Cb),
            Cdefs = al_at(Obj, 10),
            Crels = al_at(Obj, 12),
            Xdefs = al_at(Obj, 15),
            case ((Clen =:= 0) andalso
                (al_len(Cdefs) =:= 0) andalso
                (al_len(Xdefs) =:= 0) andalso
                (al_len(Crels) =:= 0)) of
                true -> xal_emit_cdatas_patched(al_cdr(Iobjs), CurDlen, Pmap, Chunks);
                false ->
                    Pad = xal_align_pad(CurDlen, 8),
                    C0 = case (Pad > 0) of
                        true -> al_cons(xal_zeros(Pad), Chunks);
                        false -> Chunks
                    end,
                    C1 = case (Clen > 0) of
                        true -> al_cons(Cb, C0);
                        false -> C0
                    end,
                    xal_emit_cdatas_patched(al_cdr(Iobjs), al_wrap((CurDlen + al_wrap((Pad + Clen)))), Pmap, C1)
            end
    end.

%% Assemble 8-byte-aligned .gdata or .mdata sections into the ELF data segment chunk list.
% -spec xal_emit_gmdatas(list(xal_idxobjpair()), integer(), integer(), integer(), xal_strlist()) -> any().
xal_emit_gmdatas(Iobjs, ByteSlot, DefSlot, CurDlen, Chunks) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> {values, CurDlen, Chunks};
        false ->
            Obj = al_cdr(al_car(Iobjs)),
            B = al_at(Obj, ByteSlot),
            Blen = al_len(B),
            Defs = al_at(Obj, DefSlot),
            case ((Blen =:= 0) andalso (al_len(Defs) =:= 0)) of
                true -> xal_emit_gmdatas(al_cdr(Iobjs), ByteSlot, DefSlot, CurDlen, Chunks);
                false ->
                    Pad = xal_align_pad(CurDlen, 8),
                    C0 = case (Pad > 0) of
                        true -> al_cons(xal_zeros(Pad), Chunks);
                        false -> Chunks
                    end,
                    C1 = case (Blen > 0) of
                        true -> al_cons(B, C0);
                        false -> C0
                    end,
                    xal_emit_gmdatas(al_cdr(Iobjs), ByteSlot, DefSlot, al_wrap((CurDlen + al_wrap((Pad + Blen)))), C1)
            end
    end.

%% Sum total packed 8-byte relocation entries across all objects for link statistics.
% -spec xal_count_rels_loop(xal_veclist(), integer(), integer()) -> integer().
xal_count_rels_loop(Objs, Slot, Acc) ->
    case (Objs =:= nil orelse Objs =:= []) of
        true -> Acc;
        false -> xal_count_rels_loop(al_cdr(Objs), Slot, al_wrap((Acc + (al_len(al_at(al_car(Objs), Slot)) bsr 3))))
    end.

%% Unpack one object's UNIQ_EXPORT or CAP_EXPORT binary table into a global fn -> (owner-idx . mask) map.
% -spec xal_collect_all_uexp_bin(string(), integer(), integer(), integer(), xal_uniqownermaskmap()) -> xal_uniqownermaskmap().
xal_collect_all_uexp_bin(Bin, Pos, N, Oi, Mp) ->
    case (Pos >= N) of
        true -> Mp;
        false ->
            {values, Nm, P1} = xal_read_str_at(Bin, Pos),
            Um = xal_read_u64_at(Bin, P1),
            xal_collect_all_uexp_bin(Bin, al_wrap((P1 + 8)), N, Oi, al_put(Mp, Nm, al_cons(Oi, Um)))
    end.

%% Collect all exported !unique parameter bitmasks across all linked objects.
% -spec xal_collect_all_uexp(list(xal_idxobjpair()), xal_uniqownermaskmap()) -> xal_uniqownermaskmap().
xal_collect_all_uexp(Iobjs, Mp) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> Mp;
        false ->
            Pair = al_car(Iobjs),
            Oi = al_car(Pair),
            Ue = al_at(al_cdr(Pair), 16),
            Ulen = al_len(Ue),
            xal_collect_all_uexp(
                al_cdr(Iobjs),
                case (Ulen =:= 0) of
                    true -> Mp;
                    false -> xal_collect_all_uexp_bin(Ue, 0, Ulen, Oi, Mp)
                end
            )
    end.

%% Return the base name without a trailing '$u' unchecked-entry suffix, or nil if absent.
% -spec xal_opt_strip_u(string()) -> any().
xal_opt_strip_u(S) ->
    N = al_len(S),
    case ((N >= 3) andalso al_truthy(string_eq_at(S, al_wrap((N - 2)), "$u"))) of
        true -> al_sub(S, 0, al_wrap((N - 2)));
        false -> nil
    end.

%% Classify a relocation symbol as #(kind raw stripped-or-nil); closures never strip '$u' so '*$u' names cannot evade checks.
% -spec xal_parse_rel_sym(string()) -> any().
xal_parse_rel_sym(Sym) ->
    N = al_len(Sym),
    case ((N >= 5) andalso al_truthy(string_eq_at(Sym, 0, "xfn:"))) of
        true -> Raw = string:lowercase(al_sub(Sym, 4, N)),
        al_vec([fn, Raw, xal_opt_strip_u(Raw)]);
        false -> case ((N >= 7) andalso al_truthy(string_eq_at(Sym, 0, "xa_fn_"))) of
            true -> Raw_1 = string:lowercase(al_sub(Sym, 6, N)),
            al_vec([fn, Raw_1, xal_opt_strip_u(Raw_1)]);
            false -> case ((N >= 6) andalso al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
                true -> al_vec([clo, string:lowercase(al_sub(Sym, 5, N)), nil]);
                false -> case ((N >= 8) andalso al_truthy(string_eq_at(Sym, 0, "xa_clo_"))) of
                    true -> al_vec([clo, string:lowercase(al_sub(Sym, 7, N)), nil]);
                    false -> nil
                end
            end
        end
    end.

%% Verify one candidate function name against global UNIQ_EXPORT masks and the caller's UNIQ_CHECKED set.
% -spec xal_check_one_uniq(atom(), string(), integer(), xal_intmap(), xal_ownermaskmap(), xal_intmap()) -> any().
xal_check_one_uniq(Kind, Fn, Oi, ObjUchk, AllUexp, OwnUexp) ->
    Exp = maps:get(Fn, AllUexp, nil),
    case (Exp =:= nil orelse Exp =:= []) of
        true -> nil;
        false -> case ((string_find(Fn, "__xat_", 0) >= 0) andalso
            maps:is_key(Fn, OwnUexp) andalso
            (not (Kind =:= clo))) of
            true -> nil;
            false -> case (Kind =:= clo) of
                true -> ("Link error: !unique function " ++ Fn ++ " cannot escape as closure across .xao2");
                false -> case (not (al_car(Exp) =:= Oi)) of
                    true -> Want = al_cdr(Exp),
                    Got = maps:get(Fn, ObjUchk, nil),
                    case (al_truthy(Got) andalso (Got =:= Want)) of
                        true -> nil;
                        false -> ("Link error: cross-unit !unique contract mismatch for " ++ Fn)
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Enforce that no !unique function escapes as a cross-unit closure and that every cross-unit caller matches UNIQ_EXPORT.
% -spec xal_check_obj_uniq_rels(string(), integer(), integer(), integer(), xal_intmap(), xal_ownermaskmap(), xal_intmap()) -> any().
xal_check_obj_uniq_rels(Rbin, Pos, N, Oi, ObjUchk, AllUexp, OwnUexp) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            {values, Sym, Npos} = xal_read_str_at(Rbin, Pos),
            Parsed = xal_parse_rel_sym(Sym),
            case (Parsed =:= nil orelse Parsed =:= []) of
                true -> xal_check_obj_uniq_rels(Rbin, Npos, N, Oi, ObjUchk, AllUexp, OwnUexp);
                false ->
                    Kind = al_at(Parsed, 0),
                    Raw = al_at(Parsed, 1),
                    Alt = al_at(Parsed, 2),
                    E1 = xal_check_one_uniq(Kind, Raw, Oi, ObjUchk, AllUexp, OwnUexp),
                    case al_truthy(E1) of
                        true -> E1;
                        false ->
                            E2 = case al_truthy(Alt) of
                                true -> xal_check_one_uniq(Kind, Alt, Oi, ObjUchk, AllUexp, OwnUexp);
                                false -> nil
                            end,
                            case al_truthy(E2) of
                                true -> E2;
                                false -> xal_check_obj_uniq_rels(Rbin, Npos, N, Oi, ObjUchk, AllUexp, OwnUexp)
                            end
                    end
            end
    end.

%% Full XIF1 `abi-entry` link check (worker alias owners and the shape of every relocation against one), owned by the
%% W13-C shard xa-xao-abi-entry-verify-links; returns the first diagnostic or nil.
% -spec xal_verify_abi_rels(list(xal_idxobjpair()), boolean()) -> any().
xal_verify_abi_rels(Iobjs, IsA64) ->
    xa_xao_abi_entry_verify_links(Iobjs, IsA64).

%% Verify !unique contract consistency for every object's external relocations.
% -spec xal_verify_uniq_links_loop(list(xal_idxobjpair()), xal_ownermaskmap()) -> any().
xal_verify_uniq_links_loop(Iobjs, AllUexp) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> nil;
        false ->
            Pair = al_car(Iobjs),
            Oi = al_car(Pair),
            Obj = al_cdr(Pair),
            Rbin = al_at(Obj, 13),
            Rlen = al_len(Rbin),
            case (Rlen =:= 0) of
                true -> xal_verify_uniq_links_loop(al_cdr(Iobjs), AllUexp);
                false ->
                    ObjUchk = xal_unpack_u64_map(al_at(Obj, 17)),
                    Err = xal_check_obj_uniq_rels(Rbin, 0, Rlen, Oi, ObjUchk, AllUexp, xal_unpack_u64_map(al_at(Obj, 16))),
                    case al_truthy(Err) of
                        true -> Err;
                        false -> xal_verify_uniq_links_loop(al_cdr(Iobjs), AllUexp)
                    end
            end
    end.

%% Run cross-unit !unique contract and non-escaping closure verification across all linked XaoObjects.
% -spec xal_verify_uniq_links(list(xal_idxobjpair())) -> any().
xal_verify_uniq_links(Iobjs) ->
    % with-arena
    AllUexp = xal_collect_all_uexp(Iobjs, #{}),
    case (al_len(AllUexp) =:= 0) of
        true -> nil;
        false -> xal_verify_uniq_links_loop(Iobjs, AllUexp)
    end.

%% Aggregate all CAP_EXPORT masks plus global EFF_ESCAPE and PURE_IND_CALL flags across all linked objects.
% -spec xal_collect_cap_info(list(xal_idxobjpair()), xal_uniqownermaskmap(), boolean(), boolean()) -> list().
xal_collect_cap_info(Iobjs, AllCexp, AnyEe, AnyPic) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> al_vec([AllCexp, AnyEe, AnyPic]);
        false ->
            Pair = al_car(Iobjs),
            Oi = al_car(Pair),
            Obj = al_cdr(Pair),
            Ce = al_at(Obj, 18),
            Clen = al_len(Ce),
            Nce = case (Clen =:= 0) of
                true -> AllCexp;
                false -> xal_collect_all_uexp_bin(Ce, 0, Clen, Oi, AllCexp)
            end,
            Nee = case AnyEe of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(Obj, 20) end,
            Npic = case AnyPic of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_at(Obj, 21) end,
            xal_collect_cap_info(al_cdr(Iobjs), Nce, Nee, Npic)
    end.

%% Verify one external call or closure reference against the global CAP_EXPORT masks. A cross-unit reference must
%% carry the target's exact mask in CAP_CHECKED (the unit was compiled against it, so the effect was charged), and a
%% CAP_CHECKED word built from undefined bits fails closed before any ownership test. Whether a closure escapes is
%% the compiler's per-unit decision, exported as EFF_ESCAPE for the global EFF_ESCAPE/PURE_IND_CALL rule: a closure
%% passed to a typed-effect `(fn ... eff)` parameter or used as a `spawn` target is charged to its caller like a
%% direct call (the callee flags any escape of it), so it needs neither EFF_ESCAPE nor !dyn, exactly as in a
%% whole-program build. An effectful closure taken without a CAP_CHECKED entry or EFF_ESCAPE flag is an unaccounted
%% escape and fails closed.
% -spec xal_check_one_cap(atom(), string(), integer(), boolean(), xal_intmap(), xal_ownermaskmap(), xal_intmap()) -> any().
xal_check_one_cap(Kind, Fn, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp) ->
    Exp = maps:get(Fn, AllCexp, nil),
    Raw = maps:get(Fn, ObjCchk, nil),
    case ((not (Raw =:= nil orelse Raw =:= [])) andalso (not al_truthy(xal_cchk_mask_valid_p(Raw)))) of
        true -> ("Link error: invalid CAP_CHECKED mask for " ++ Fn);
        false -> case ((Exp =:= nil orelse Exp =:= []) orelse (al_car(Exp) =:= Oi)) of
            true -> nil;
            false -> case ((string_find(Fn, "__xat_", 0) >= 0) andalso maps:is_key(Fn, OwnCexp)) of
                true -> nil;
                false -> Cmask = al_cdr(Exp),
                Got = case (Raw =:= nil orelse Raw =:= []) of
                    true -> nil;
                    false -> (Raw band 65535)
                end,
                case (Got =:= Cmask) of
                    true -> nil;
                    false -> case ((Kind =:= clo) andalso
                        (Got =:= nil orelse Got =:= []) andalso
                        (not al_truthy(ObjEe)) andalso
                        (Cmask > 0)) of
                        true -> ("Link error: effectful function " ++ Fn ++ " cannot escape as closure across .xao2 without !dyn");
                        false -> ("Link error: cross-unit capability mismatch for " ++ Fn)
                    end
                end
            end
        end
    end.

%% Verify cross-unit capability masks and reject effectful closure escapes without !dyn.
% -spec xal_check_obj_cap_rels(string(), integer(), integer(), integer(), boolean(), xal_intmap(), xal_ownermaskmap(), xal_intmap()) -> any().
xal_check_obj_cap_rels(Rbin, Pos, N, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            {values, Sym, Npos} = xal_read_str_at(Rbin, Pos),
            Parsed = xal_parse_rel_sym(Sym),
            case (Parsed =:= nil orelse Parsed =:= []) of
                true -> xal_check_obj_cap_rels(Rbin, Npos, N, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp);
                false ->
                    Kind = al_at(Parsed, 0),
                    Raw = al_at(Parsed, 1),
                    Alt = al_at(Parsed, 2),
                    E1 = xal_check_one_cap(Kind, Raw, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp),
                    case al_truthy(E1) of
                        true -> E1;
                        false ->
                            E2 = case al_truthy(Alt) of
                                true -> xal_check_one_cap(Kind, Alt, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp);
                                false -> nil
                            end,
                            case al_truthy(E2) of
                                true -> E2;
                                false -> xal_check_obj_cap_rels(Rbin, Npos, N, Oi, ObjEe, ObjCchk, AllCexp, OwnCexp)
                            end
                    end
            end
    end.

%% Verify capability contract consistency for every object's external relocations.
% -spec xal_verify_cap_links_loop(list(xal_idxobjpair()), xal_ownermaskmap()) -> any().
xal_verify_cap_links_loop(Iobjs, AllCexp) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> nil;
        false ->
            Pair = al_car(Iobjs),
            Oi = al_car(Pair),
            Obj = al_cdr(Pair),
            Rbin = al_at(Obj, 13),
            Rlen = al_len(Rbin),
            case (Rlen =:= 0) of
                true -> xal_verify_cap_links_loop(al_cdr(Iobjs), AllCexp);
                false ->
                    ObjEe = al_at(Obj, 20),
                    ObjCchk = xal_unpack_u64_map(al_at(Obj, 19)),
                    Err = xal_check_obj_cap_rels(
                        Rbin,
                        0,
                        Rlen,
                        Oi,
                        ObjEe,
                        ObjCchk,
                        AllCexp,
                        xal_unpack_u64_map(al_at(Obj, 18))
                    ),
                    case al_truthy(Err) of
                        true -> Err;
                        false -> xal_verify_cap_links_loop(al_cdr(Iobjs), AllCexp)
                    end
            end
    end.

%% Enforce cross-unit static capability safety, rejecting pure dynamic closure calls combined with escaping effectful closures.
% -spec xal_verify_cap_links(list(xal_idxobjpair())) -> any().
xal_verify_cap_links(Iobjs) ->
    % with-arena
    Info = xal_collect_cap_info(Iobjs, #{}, nil, nil),
    AllCexp = al_at(Info, 0),
    AnyEe = al_at(Info, 1),
    AnyPic = al_at(Info, 2),
    case (al_truthy(AnyEe) andalso al_truthy(AnyPic)) of
        true -> "Link error: cannot link pure dynamic closure call with escaping effectful closure";
        false -> case (al_len(AllCexp) =:= 0) of
            true -> nil;
            false -> xal_verify_cap_links_loop(Iobjs, AllCexp)
        end
    end.

%% Main Linker Entry: returns (values stats-vec err-or-nil)
%% stats-vec: #(out-elf elf-bytes code-bytes data-bytes bss-bytes symbols exports rel32 rel64)
%% Link XaoObjects into an ELF64 executable using explicit veneer threshold and optional preflight output staging info.
% !caps: (!fs !exec !actors !try)
% -spec xal_link_xao_objects_with_thresh_staged(xal_veclist(), string(), integer(), integer(), integer(), any()) -> any().
xal_link_xao_objects_with_thresh_staged(Objs, OutElf, BssSize, Workers, VeneerThresh, StageInfo) ->
    case (Objs =:= nil orelse Objs =:= []) of
        true -> {values, nil, "Cannot link empty object list"};
        false -> case ((BssSize < 0) orelse (BssSize > 268435456)) of
            true -> {values, nil, "Invalid bss-size (must be 0..268435456)"};
            false -> case ((Workers < 0) orelse (Workers > 64)) of
                true -> {values, nil, "Invalid workers (must be 0..64)"};
                false -> xal_let_chain(
                    nil,
                    (bind_ok(is_a64('arch-err'), xal_detect_arch(Objs)))(iobjs(xal_idx_list(Objs, 0, nil)), fail_if(
                        case xal_check_dup_syms(iobjs) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case xal_verify_uniq_links(iobjs) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case xal_verify_abi_rels(iobjs, 'is-a64') of
                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                            _ ->
                                                case xal_verify_borrow_links(iobjs) of
                                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                    _ ->
                                                        xal_verify_cap_links(iobjs)
                                                end
                                        end
                                end
                        end
                    ), tlay(xal_p1_layout_text(iobjs, 'is-a64', VeneerThresh)), fail_if(al_at(tlay, 12)), toffs_map(al_at(tlay, 0)), init_syms(al_at(tlay, 1)), init_off(al_at(tlay, 2)), sym_va1(al_at(tlay, 4)), rt_iobjs(al_at(tlay, 5)), nonrt_iobjs(al_at(tlay, 6)), obj_vmaps(al_at(tlay, 7)), obj_vlists(al_at(tlay, 8)), init_vmap(al_at(tlay, 9)), init_vlist(al_at(tlay, 10)), codeend(al_at(tlay, 11)), dataoff(
                        case al_truthy('is-a64') of
                            true -> (al_wrap((codeend + 65535)) band -65536);
                            false -> xal_page_align_4096(codeend)
                        end
                    ), datavaddr(al_wrap((4194304 + dataoff))), a64_cfg(
                        case al_truthy('is-a64') of
                            true -> al_vec(['obj-vmaps', VeneerThresh]);
                            false -> nil
                        end
                    ), bind_ok(d1('sym-va2', 'cva-map1', err2), xal_p1_cdata('rt-iobjs', 0, datavaddr, 'sym-va1', #{})), d1a(al_wrap((d1 + xal_align_pad(d1, 8)))), const_start_va(al_wrap((datavaddr + d1a))), sv2b(al_put(al_put('sym-va2', "xa_user_globals_start", 'const-start-va'), "xa_const_globals_start", 'const-start-va')), bind_ok(
                        d2('sym-va3', 'gva-map', err3),
                        xal_p1_gmdata_start(iobjs, al_vec([4, 8, "GDATA_DEF"]), d1a, datavaddr, sv2b)
                    ), d2a(al_wrap((d2 + xal_align_pad(d2, 8)))), const_end_va(al_wrap((datavaddr + d2a))), sv3b(al_put(al_put('sym-va3', "xa_const_globals_end", 'const-end-va'), "xa_mut_globals_start", 'const-end-va')), bind_ok(
                        d3('sym-va4', 'mva-map', err4),
                        xal_p1_gmdata_start(iobjs, al_vec([5, 9, "MDATA_DEF"]), d2a, datavaddr, sv3b)
                    ), d3a(al_wrap((d3 + xal_align_pad(d3, 8)))), mut_end_va(al_wrap((datavaddr + d3a))), sv4b(al_put(al_put('sym-va4', "xa_mut_globals_end", 'mut-end-va'), "xa_user_globals_end", 'mut-end-va')), bind_ok(
                        d4('sym-va5', 'cva-map', err5),
                        xal_p1_cdata('nonrt-iobjs', d3a, datavaddr, sv4b, 'cva-map1')
                    ), begin
                        {values, NBtbl, HasBtExt, FastBtBytes} = xal_collect_btbl_fast(iobjs, 'cva-map', 'toffs-map', 'is-a64', 'obj-vlists'),
                        nil
                    end, has_btbl(('n-btbl' > 0)), begin
                        {values, NExps, Dups, HasExt, FastExpBytes} = xal_collect_exps_fast(iobjs, 'cva-map', 'has-btbl'),
                        nil
                    end, d4a(al_wrap((d4 + xal_align_pad(d4, 8)))), sv5b(al_put('sym-va5', "xa_exports_table", al_wrap((datavaddr + d4a)))), exp_tbl_bytes(
                        al_wrap((al_wrap((al_wrap(('n-exps' + 1)) * 24)) + case al_truthy('has-btbl') of
                            true -> al_wrap((al_wrap(('n-btbl' + 1)) * 24));
                            false -> 0
                        end))
                    ), d5(al_wrap((d4a + 'exp-tbl-bytes'))), d5a(al_wrap((d5 + xal_align_pad(d5, 8)))), need_prof((not al_truthy(maps:get("xa_prof_table", sv5b, nil)))), sv5c(
                        case al_truthy('need-prof') of
                            true -> al_put(sv5b, "xa_prof_table", al_wrap((datavaddr + d5a)));
                            false -> sv5b
                        end
                    ), datasz(
                        case al_truthy('need-prof') of
                            true -> al_wrap((d5a + 8));
                            false -> d5a
                        end
                    ), bsspad(xal_align_pad(datasz, 8)), sym_va0(al_put(sv5c, "xa_bss_base", al_wrap((datavaddr + al_wrap((datasz + bsspad)))))), dmemsz(al_wrap((datasz + al_wrap((bsspad + BssSize))))), start_va(maps:get("_start", 'sym-va0', nil)), fail_when(('start-va' =:= nil orelse 'start-va' =:= []), "Missing entry symbol '_start'"), begin
                        {values, VasMap0, Mm1, Mr1, MissIobjs} = xal_resolve_all_objs(iobjs, 'sym-va0'),
                        nil
                    end, begin
                        {values, Mm1e0, Mr1e0} = case al_truthy('has-ext') of
                            true -> xal_collect_ext_exp_all(iobjs, 'cva-map', 'sym-va0', mm1, mr1);
                            false -> {values, mm1, mr1}
                        end,
                        nil
                    end, begin
                        {values, Mm1e, Mr1e} = case al_truthy('has-bt-ext') of
                            true -> xal_collect_ext_btbl_all(iobjs, 'cva-map', 'sym-va0', mm1e0, mr1e0);
                            false -> {values, mm1e0, mr1e0}
                        end,
                        nil
                    end, need_lazy(case (not (mr1e =:= nil orelse mr1e =:= [])) of true -> xal_has_xclo_sym(mr1e); false -> nil end), sym_va(
                        case al_truthy('need-lazy') of
                            true -> xal_resolve_lazy_xclo(iobjs, 'cva-map', mm1e, 'sym-va0');
                            false -> 'sym-va0'
                        end
                    ), begin
                        {values, VasMap, Mm2, Mr2} = case al_truthy('need-lazy') of
                            true -> xal_reresolve_missed_objs('miss-iobjs', 'sym-va', 'vas-map0', #{}, nil);
                            false -> {values, 'vas-map0', mm1, mr1}
                        end,
                        nil
                    end, begin
                        {values, Mm3, Mr3} = xal_check_sym_list('init-syms', 'sym-va', mm2, mr2),
                        nil
                    end, begin
                        {values, PubExpBytes, Mm4a, Mr4a} = case al_truthy('fast-exp-bytes') of
                            true -> {values, 'fast-exp-bytes', mm3, mr3};
                            false -> xal_build_exps_slow(iobjs, al_vec(['cva-map', dups, 'has-btbl']), 'sym-va', mm3, mr3)
                        end,
                        nil
                    end, begin
                        {values, BtBytes, _Mm4, Mr4} = case (not al_truthy('has-btbl')) of
                            true -> {values, "", mm4a, mr4a};
                            false -> case al_truthy('fast-bt-bytes') of
                                true -> {values, 'fast-bt-bytes', mm4a, mr4a};
                                false -> xal_build_btbl_slow(
                                    iobjs,
                                    al_vec(['cva-map', 'toffs-map', 'is-a64', 'obj-vlists']),
                                    'sym-va',
                                    mm4a,
                                    mr4a
                                )
                            end
                        end,
                        nil
                    end, fail_when(mr4, xal_format_missing(lists:reverse(mr4))), elf_tables(al_cons('pub-exp-bytes', 'bt-bytes')), pjobs(
                        xal_build_patch_jobs(
                            iobjs,
                            'toffs-map',
                            'gva-map',
                            'mva-map',
                            'cva-map',
                            'vas-map',
                            Workers,
                            'a64-cfg',
                            nil
                        )
                    ), bind_ok(pmap(perr), xal_run_patch_jobs(pjobs, Workers))),
                    xal_link_emit_elf64(
                        al_vec([
                            'start-va',
                            codeend,
                            dataoff,
                            datavaddr,
                            datasz,
                            dmemsz,
                            iobjs,
                            'toffs-map',
                            pmap,
                            'init-off',
                            'init-syms',
                            'sym-va',
                            'rt-iobjs',
                            'nonrt-iobjs',
                            'elf-tables',
                            'n-exps',
                            'need-prof',
                            Objs,
                            BssSize,
                            OutElf,
                            'is-a64',
                            'obj-vlists',
                            'init-vmap',
                            'init-vlist',
                            VeneerThresh,
                            StageInfo
                        ])
                    )
                )
            end
        end
    end.

%% Link XaoObjects into an ELF64 executable (verify arch/!unique/caps, Pass 1 layout, lazy xclo, Pass 2 parallel patch, emit).
% !caps: (!fs !exec !actors !try)
xal_link_xao_objects_with_thresh(Objs, OutElf, BssSize, Workers, VeneerThresh) ->
    xal_link_xao_objects_with_thresh_staged(Objs, OutElf, BssSize, Workers, VeneerThresh, nil).

%% Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold and optional preflight staging.
% !caps: (!fs !exec !actors !try)
xal_link_xao_objects_staged(Objs, OutElf, BssSize, Workers, StageInfo) ->
    xal_link_xao_objects_with_thresh_staged(Objs, OutElf, BssSize, Workers, 134217728, StageInfo).

%% Link XaoObjects into an ELF64 executable using the default 128 MiB AArch64 veneer threshold.
% !caps: (!fs !exec !actors !try)
% -spec xal_link_xao_objects(xal_veclist(), string(), integer(), integer()) -> any().
xal_link_xao_objects(Objs, OutElf, BssSize, Workers) ->
    xal_link_xao_objects_with_thresh_staged(Objs, OutElf, BssSize, Workers, 134217728, nil).

%% Concatenate ELF64 headers, patched .text, synthesized xa_init_program, .data segments, and atomically publish the binary.
% !caps: (!fs !exec !try)
% -spec xal_link_emit_elf64(list()) -> any().
xal_link_emit_elf64(St) ->
    xal_let_chain(
        nil,
        (start_va(al_at(St, 0)))(codeend(al_at(St, 1)), dataoff(al_at(St, 2)), datavaddr(al_at(St, 3)), datasz(al_at(St, 4)), dmemsz(al_at(St, 5)), iobjs(al_at(St, 6)), toffs_map(al_at(St, 7)), pmap(al_at(St, 8)), init_off(al_at(St, 9)), init_syms(al_at(St, 10)), sym_va(al_at(St, 11)), rt_iobjs(al_at(St, 12)), nonrt_iobjs(al_at(St, 13)), tables(al_at(St, 14)), n_exps(al_at(St, 15)), need_prof(al_at(St, 16)), objs(al_at(St, 17)), bss_size(al_at(St, 18)), out_elf(al_at(St, 19)), is_a64(al_at(St, 20)), obj_vlists(al_at(St, 21)), init_vmap(al_at(St, 22)), init_vlist(al_at(St, 23)), veneer_thresh(al_at(St, 24)), stage_info(
            case (al_len(St) > 25) of
                true -> al_at(St, 25);
                false -> nil
            end
        ), palign(
            case al_truthy('is-a64') of
                true -> 65536;
                false -> 4096
            end
        ), ehdr(xal_pack_ehdr_arch('start-va', 'is-a64')), pht(xal_pack_phdr_align(5, 0, 4194304, codeend, codeend, palign)), phd(xal_pack_phdr_align(6, dataoff, datavaddr, datasz, dmemsz, palign)), ch0([phd, pht, ehdr]), begin
            {values, Toff1, Ch1} = xal_emit_texts_patched(iobjs, 'toffs-map', 176, pmap, 'is-a64', 'obj-vlists', ch0),
            nil
        end, ipad(al_wrap(('init-off' - toff1))), ch2(
            case (ipad > 0) of
                true ->
                    al_cons(case al_truthy('is-a64') of
                true -> xal_a64_nops(ipad);
                false -> xal_nops(ipad)
            end, ch1);
                false -> ch1
            end
        ), ch3(
            case al_truthy('is-a64') of
                true -> [bytes_u32(2835382271) | [bytes_u32(3506455551) | [bytes_u32(2432697341) | al_cons(bytes_u32(2847898621), ch2)]]];
                false -> al_cons(xal_bytes_of([85, 72, 137, 229, 106, 0, 106, 0]), ch2)
            end
        ), bind_ok(
            toff2a(ch4a, 'err-i'),
            case al_truthy('is-a64') of
                true ->
                    xal_emit_init_calls_a64(
                        'init-syms',
                        al_wrap(('init-off' + 16)),
                        'sym-va',
                        'init-vmap',
                        'veneer-thresh',
                        ch3
                    );
                false -> xal_emit_init_calls('init-syms', al_wrap(('init-off' + 8)), 'sym-va', ch3)
            end
        ), begin
            {values, Toff2, Ch4} = case (al_truthy('is-a64') andalso al_truthy('init-vlist')) of
                true -> xal_emit_a64_veneers('init-vlist', toff2a, ch4a);
                false -> {values, toff2a, ch4a}
            end,
            nil
        end, ppad(al_wrap((dataoff - toff2))), ch5(
            case (ppad > 0) of
                true -> al_cons(xal_zeros(ppad), ch4);
                false -> ch4
            end
        ), begin
            {values, Dl1, Ch6} = xal_emit_cdatas_patched('rt-iobjs', 0, pmap, ch5),
            nil
        end, gp0(xal_align_pad(dl1, 8)), ch6a(
            case (gp0 > 0) of
                true -> al_cons(xal_zeros(gp0), ch6);
                false -> ch6
            end
        ), begin
            {values, Dl2, Ch7} = xal_emit_gmdatas(iobjs, 4, 8, al_wrap((dl1 + gp0)), ch6a),
            nil
        end, mp0(xal_align_pad(dl2, 8)), ch7a(
            case (mp0 > 0) of
                true -> al_cons(xal_zeros(mp0), ch7);
                false -> ch7
            end
        ), begin
            {values, Dl3, Ch8} = xal_emit_gmdatas(iobjs, 5, 9, al_wrap((dl2 + mp0)), ch7a),
            nil
        end, np0(xal_align_pad(dl3, 8)), ch8a(
            case (np0 > 0) of
                true -> al_cons(xal_zeros(np0), ch8);
                false -> ch8
            end
        ), begin
            {values, Dl4, Ch9} = xal_emit_cdatas_patched('nonrt-iobjs', al_wrap((dl3 + np0)), pmap, ch8a),
            nil
        end, ep0(xal_align_pad(dl4, 8)), ch9a(
            case (ep0 > 0) of
                true -> al_cons(xal_zeros(ep0), ch9);
                false -> ch9
            end
        ), ch10([al_cdr(tables) | al_cons(al_car(tables), ch9a)]), dl5(al_wrap((dl4 + al_wrap((ep0 + al_wrap((al_len(al_car(tables)) + al_len(al_cdr(tables))))))))), pp1(xal_align_pad(dl5, 8)), ch10a(
            case (pp1 > 0) of
                true -> al_cons(xal_zeros(pp1), ch10);
                false -> ch10
            end
        ), ch11(
            case al_truthy('need-prof') of
                true -> al_cons(bytes_u64(0), ch10a);
                false -> ch10a
            end
        ), elf_bytes(bytes_concat(lists:reverse(ch11))), n_rel32(al_wrap((xal_count_rels_loop(objs, 11, 0) + xal_list_len('init-syms')))), n_rel64(al_wrap((xal_count_rels_loop(objs, 12, 0) + al_wrap(('n-exps' * 2)))))),
        case (not (al_len('elf-bytes') =:= al_wrap((dataoff + datasz)))) of
            true -> {values, nil, "Internal ELF64 size mismatch"};
            false -> case al_truthy(xal_publish_elf_with_stage('elf-bytes', 'out-elf', 'stage-info')) of
                true -> {values, al_vec([
            'out-elf',
            al_len('elf-bytes'),
            al_wrap((codeend - 176)),
            datasz,
            'bss-size',
            al_len('sym-va'),
            'n-exps',
            'n-rel32',
            'n-rel64'
        ]), nil};
                false -> {values, nil, ("Failed to write ELF64 atomically to " ++ 'out-elf')}
            end
        end
    ).

%% Read a little-endian unsigned 16-bit integer from `bs` at byte offset `off`.
% local
% -spec xal_elf_u16le(string(), integer()) -> integer().
xal_elf_u16le(Bs, Off) ->
    (al_at(Bs, Off) bor al_wrap((al_at(Bs, al_wrap((Off + 1))) bsl 8))).

%% Read a little-endian unsigned 64-bit integer from `bs` at byte offset `off`, returning -1 when >= 2^60
%% so hostile high-bit ELF64 offsets/sizes fail closed instead of wrapping in 61-bit fixnum arithmetic.
% local
% -spec xal_elf_u64le(string(), integer()) -> integer().
xal_elf_u64le(Bs, Off) ->
    Hi = xal_u32_le(Bs, al_wrap((Off + 4))),
    case (Hi >= 268435456) of
        true -> -1;
        false -> (xal_u32_le(Bs, Off) bor al_wrap((Hi bsl 32)))
    end.

%% True when the NUL-terminated `.shstrtab` entry at `pos` (bounded by `lim`) equals `".bss"`.
% local
% -spec xal_elf_shstr_eq_bss_p(string(), integer(), integer()) -> boolean().
xal_elf_shstr_eq_bss_p(Bs, Pos, Lim) ->
    ((Pos >= 0) andalso
        (al_wrap((Pos + 5)) =< Lim) andalso
        (al_at(Bs, Pos) =:= 46) andalso
        (al_at(Bs, al_wrap((Pos + 1))) =:= 98) andalso
        (al_at(Bs, al_wrap((Pos + 2))) =:= 115) andalso
        (al_at(Bs, al_wrap((Pos + 3))) =:= 115) andalso
        (al_at(Bs, al_wrap((Pos + 4))) =:= 0)).

%% Scan section headers `i..shnum-1` for the `SHT_NOBITS` (8) `".bss"` section, returning its byte offset or -1.
% local
% -spec xal_elf_find_bss_shdr_loop(string(), integer(), integer(), integer(), integer(), integer()) -> integer().
xal_elf_find_bss_shdr_loop(Bs, Shoff, I, Shnum, StrOff, StrEnd) ->
    case (I >= Shnum) of
        true -> -1;
        false ->
            Hdr = al_wrap((Shoff + al_wrap((I * 64)))),
            ShName = xal_u32_le(Bs, Hdr),
            ShType = xal_u32_le(Bs, al_wrap((Hdr + 4))),
            case ((ShType =:= 8) andalso
                al_truthy(xal_elf_shstr_eq_bss_p(Bs, al_wrap((StrOff + ShName)), StrEnd))) of
                true -> Hdr;
                false -> xal_elf_find_bss_shdr_loop(Bs, Shoff, al_wrap((I + 1)), Shnum, StrOff, StrEnd)
            end
    end.

%% Locate the `.bss` `Elf64_Shdr` byte offset via `e_shoff` and `e_shstrndx`, returning -1 if absent or invalid.
% local
% -spec xal_elf_find_bss_shdr(string()) -> integer().
xal_elf_find_bss_shdr(Bs) ->
    N = al_len(Bs),
    case (N < 176) of
        true -> -1;
        false ->
            Shoff = xal_elf_u64le(Bs, 40),
            Shent = xal_elf_u16le(Bs, 58),
            Shnum = xal_elf_u16le(Bs, 60),
            Shstr = xal_elf_u16le(Bs, 62),
            TblSz = al_wrap((Shnum * 64)),
            case ((not (Shent =:= 64)) orelse
                (Shnum =< 0) orelse
                (Shstr >= Shnum) orelse
                (Shoff < 176) orelse
                (Shoff > al_wrap((N - TblSz)))) of
                true -> -1;
                false ->
                    ShstrHdr = al_wrap((Shoff + al_wrap((Shstr * 64)))),
                    StrType = xal_u32_le(Bs, al_wrap((ShstrHdr + 4))),
                    StrOff = xal_elf_u64le(Bs, al_wrap((ShstrHdr + 24))),
                    StrSz = xal_elf_u64le(Bs, al_wrap((ShstrHdr + 32))),
                    case ((not (StrType =:= 3)) orelse
                        (StrOff < 0) orelse
                        (StrSz < 0) orelse
                        (StrOff > N) orelse
                        (StrSz > al_wrap((N - StrOff)))) of
                        true -> -1;
                        false -> xal_elf_find_bss_shdr_loop(Bs, Shoff, 0, Shnum, StrOff, al_wrap((StrOff + StrSz)))
                    end
            end
    end.

%% True when `bs` begins with a valid little-endian ELF64 header and RW `PT_LOAD` at offset 120.
% local
% -spec xal_elf64_rw_hdr_ok_p(string()) -> boolean().
xal_elf64_rw_hdr_ok_p(Bs) ->
    ((al_len(Bs) >= 176) andalso
        (al_at(Bs, 0) =:= 127) andalso
        (al_at(Bs, 1) =:= 69) andalso
        (al_at(Bs, 2) =:= 76) andalso
        (al_at(Bs, 3) =:= 70) andalso
        (al_at(Bs, 4) =:= 2) andalso
        (al_at(Bs, 5) =:= 1) andalso
        (xal_u32_le(Bs, 120) =:= 1) andalso
        (xal_u32_le(Bs, 124) =:= 6)).

%% Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` by `bss-size - 180224` on `-g` ELF64.
% -spec xal_dbg_patch_elf_bss_size(string(), integer()) -> string() | nil.
xal_dbg_patch_elf_bss_size(Bs, BssSize) ->
    case (BssSize =:= 180224) of
        true -> Bs;
        false -> case ((BssSize < 180224) orelse (not al_truthy(xal_elf64_rw_hdr_ok_p(Bs)))) of
            true -> nil;
            false -> BssHdr = xal_elf_find_bss_shdr(Bs),
            case ((BssHdr < 176) orelse (al_wrap((BssHdr + 64)) > al_len(Bs))) of
                true -> nil;
                false ->
                    Max60 = 1152921504606846975,
                    PVaddr = xal_elf_u64le(Bs, 136),
                    PMemsz = xal_elf_u64le(Bs, 160),
                    ShAddr = xal_elf_u64le(Bs, al_wrap((BssHdr + 16))),
                    ShSzOff = al_wrap((BssHdr + 32)),
                    ShSz = xal_elf_u64le(Bs, ShSzOff),
                    Delta = al_wrap((BssSize - 180224)),
                    case (not ((PVaddr >= 0) andalso
                        (PMemsz >= 0) andalso
                        (ShAddr >= PVaddr) andalso
                        (ShSz >= 0) andalso
                        (ShSz =< al_wrap((Max60 - ShAddr))) andalso
                        (PMemsz =< al_wrap((Max60 - PVaddr))) andalso
                        (al_wrap((ShAddr + ShSz)) =:= al_wrap((PVaddr + PMemsz))) andalso
                        (Delta =< al_wrap((Max60 - al_wrap((PVaddr + PMemsz))))))) of
                        true -> nil;
                        false ->
                            NewMemsz = al_wrap((PMemsz + Delta)),
                            NewShSz = al_wrap((ShSz + Delta)),
                            bytes_concat(
                                [
                                    al_sub(Bs, 0, 160),
                                    bytes_u64(NewMemsz),
                                    al_sub(Bs, 168, ShSzOff),
                                    bytes_u64(NewShSz),
                                    al_sub(Bs, al_wrap((ShSzOff + 8)), al_len(Bs))
                                ]
                            )
                    end
            end
        end
    end.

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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

