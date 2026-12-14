% [Alien pure view (erlang) | 144 fns, 0 structs | 49 effectful]
% effects: sys-exec=7
-module(alien_mod).
-export([xal_mac_tolower/1, xal_mac_delim_p/1, xal_mac_skip_cmt/3, xal_mac_skip_str/3, xal_mac_match_at_p/3, xal_mac_bar_unesc/1, xal_mac_defmacro_byte/1, xal_mac_scan_bar/5, xal_may_have_defmacro_loop/4, xal_any_has_defmacro_loop_with/2, xal_package_unit_srcs_loop_with/4, xal_package_unit_srcs_loop/3, xal_prelude_macro_names_loop/2, xal_prelude_macro_names/1, xal_unit_needs_mexp_loop/4, xal_unit_needs_mexp_p/2, xal_xme_path_narrow/7, xal_index_pre_mod_entries/2, xal_split_prelude_parts/5, xal_split_prelude/2, xal_unit_mod_refs_loop/8, xal_unit_narrow_pre_shas/2, xal_ref_mod_entries_loop/3, xal_xme_collect_loop_ex/16, xal_xme_collect_loop/14, xal_xme_load_fstats/7, xal_upre_path/5, xal_parse_upre/1, xal_cleanup_upre_tmps/2, xal_exec_upre_job_nt/2, xal_upre_collect_loop/10, xal_upre_merge_types/2, xal_upre_types_list/3, xal_upre_put_strs/2, xal_upre_put_mod_pubs/2, xal_upre_put_mod_exps/3, xal_upre_refs_hit_pub_p/2, xal_upre_merge_mods/3, xal_upre_merge_items/4, xal_format_sexp_lines/2, xal_prepare_macro_fstats_with/8, xal_prelude_memo_path/3, xal_package_all_src/2, xal_extract_macro_prelude/4, xal_macro_fstats_from_prelude/11, xal_prepare_macro_fstats_full/10, xal_prepare_macro_fstats/7, xal_plan_user_objs/23, xal_plan_all_objs/7, xal_ns_to_ms10/1, xal_fmt_ms10/1, xal_cleanup_stage_info/1, xal_finish_build_staged/8, xal_reap_stale_tmps_script/0, xal_reap_old_format_script/0, xal_hex_run_p/3, xal_legacy_hex16_before_p/2, xal_may_be_legacy_entry_p/1, xal_scan_reap_needs_loop/3, xal_cache_reap_needs/1, xal_check_cache_entries_script/0, xal_has_bad_ctrl_loop/3, xal_has_bad_ctrl_p/1, xal_abs_path_p/1, xal_has_dot_seg_p/1, xal_lstat_symlink_p/1, xal_dir_p/1, xal_match_at_loop/5, xal_proc_env_find_loop/5, xal_getenv/1, xal_current_dir/0, xal_realpath_f_loop/4, xal_realpath_f/1, xal_logical_cwd/0, xal_walk_abs_symlink_stack/2, xal_check_abs_symlink_hit/1, xal_path_symlink_hit/1, xal_prepare_cache_dir/1, xal_strip_trail_slashes_loop/2, xal_strip_trail_slashes/1, xal_split_segs_loop/5, xal_split_segs/1, xal_abs_parent/1, xal_realpath_m_loop/3, xal_realpath_missing/1, xal_resolve_out_native/1, xal_in_dir_p/2, xal_stat_may_be_ef_p/2, xal_read_proc_env/0, xal_env_get_loop/5, xal_env_get/2, xal_default_key_from_env/1, xal_trim_trail_lf/2, xal_sh_resolve_out_script/0, xal_format_cache_alias/1, xal_output_cache_alias_sh/5, xal_native_same_p/4, xal_native_in_dir_p/5, xal_output_cache_alias/5, xal_output_input_alias_loop/3, xal_output_input_alias_native_loop/5, xal_output_input_alias/2, xal_norm_target/1]).

%% Fold an ASCII uppercase byte to lowercase during fast defmacro prescanning.
% -spec xal_mac_tolower(integer()) -> integer().
xal_mac_tolower(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        true -> al_wrap((C + 32));
        false -> C
    end.

%% Check whether a byte terminates a Lisp symbol token during defmacro prescanning.
% -spec xal_mac_delim_p(integer()) -> boolean().
xal_mac_delim_p(C) ->
    ((C =< 32) orelse
        (C =:= 40) orelse
        (C =:= 41) orelse
        (C =:= 59) orelse
        (C =:= 34) orelse
        (C =:= 39) orelse
        (C =:= 44) orelse
        (C =:= 96)).

%% Skip from ';' to the end of the line during defmacro prescanning using vectorized byte search.
% -spec xal_mac_skip_cmt(string(), integer(), integer()) -> integer().
xal_mac_skip_cmt(S, I, N) ->
    Nl = bytes_find_byte(S, I, 10),
    case (Nl < 0) of
        true -> N;
        false -> Nl
    end.

%% Skip a double-quoted string literal (respecting backslash escapes) during defmacro prescanning.
% -spec xal_mac_skip_str(string(), integer(), integer()) -> integer().
xal_mac_skip_str(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(S, I),
            case (C =:= 34) of
                true -> al_wrap((I + 1));
                false -> case ((C =:= 92) andalso (al_wrap((I + 1)) < N)) of
                    true -> xal_mac_skip_str(S, al_wrap((I + 2)), N);
                    false -> xal_mac_skip_str(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Test whether index i begins a delimiter-terminated case-insensitive 'defmacro' keyword.
% -spec xal_mac_match_at_p(string(), integer(), integer()) -> boolean().
xal_mac_match_at_p(S, I, N) ->
    case (al_wrap((I + 8)) =< N) of
        true ->
            case (xal_mac_tolower(al_at(S, I)) =:= 100) of
                true ->
                    case (xal_mac_tolower(al_at(S, al_wrap((I + 1)))) =:= 101) of
                        true ->
                            case (xal_mac_tolower(al_at(S, al_wrap((I + 2)))) =:= 102) of
                                true ->
                                    case (xal_mac_tolower(al_at(S, al_wrap((I + 3)))) =:= 109) of
                                        true ->
                                            case (xal_mac_tolower(al_at(S, al_wrap((I + 4)))) =:= 97) of
                                                true ->
                                                    case (xal_mac_tolower(al_at(S, al_wrap((I + 5)))) =:= 99) of
                                                        true ->
                                                            case (xal_mac_tolower(al_at(S, al_wrap((I + 6)))) =:= 114) of
                                                                true ->
                                                                    case (xal_mac_tolower(al_at(S, al_wrap((I + 7)))) =:= 111) of
                                                                        true ->
                                                                            case (al_wrap((I + 8)) =:= N) of
                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                _ ->
                                                                                    xal_mac_delim_p(al_at(S, al_wrap((I + 8))))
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

%% Decode a backslash escape inside a '|...|' escaped symbol during defmacro prescanning.
% -spec xal_mac_bar_unesc(integer()) -> integer().
xal_mac_bar_unesc(C) ->
    case (C =:= 110) of
        true -> 10;
        false -> case (C =:= 116) of
            true -> 9;
            false -> case (C =:= 114) of
                true -> 13;
                false -> case (C =:= 34) of
                    true -> 34;
                    false -> case (C =:= 92) of
                        true -> 92;
                        false -> C
                    end
                end
            end
        end
    end.

%% Return the expected lowercase ASCII byte at offset pos of 'defmacro'.
% -spec xal_mac_defmacro_byte(integer()) -> integer().
xal_mac_defmacro_byte(Pos) ->
    case (Pos =:= 0) of
        true -> 100;
        false -> case (Pos =:= 1) of
            true -> 101;
            false -> case (Pos =:= 2) of
                true -> 102;
                false -> case (Pos =:= 3) of
                    true -> 109;
                    false -> case (Pos =:= 4) of
                        true -> 97;
                        false -> case (Pos =:= 5) of
                            true -> 99;
                            false -> case (Pos =:= 6) of
                                true -> 114;
                                false -> case (Pos =:= 7) of
                                    true -> 111;
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan a '|...|' escaped symbol token to test whether its unescaped spelling is 'defmacro'.
% -spec xal_mac_scan_bar(string(), integer(), integer(), integer(), boolean()) -> {boolean(), integer()}.
xal_mac_scan_bar(S, Idx, N, Pos, Ok) ->
    case (Idx >= N) of
        true -> al_cons(nil, N);
        false ->
            C = al_at(S, Idx),
            case (C =:= 124) of
                true -> al_cons(case al_truthy(Ok) of true -> (Pos =:= 8); false -> nil end, al_wrap((Idx + 1)));
                false -> case (C =:= 92) of
                    true -> case (al_wrap((Idx + 1)) >= N) of
                        true -> al_cons(nil, N);
                        false ->
                            Uc = xal_mac_bar_unesc(al_at(S, al_wrap((Idx + 1)))),
                            Nok = case al_truthy(Ok) of
                                true ->
                                    ((Pos < 8) andalso (xal_mac_tolower(Uc) =:= xal_mac_defmacro_byte(Pos)));
                                false -> nil
                            end,
                            xal_mac_scan_bar(S, al_wrap((Idx + 2)), N, al_wrap((Pos + 1)), Nok)
                    end;
                    false -> Nok_1 = case al_truthy(Ok) of
                        true ->
                            ((Pos < 8) andalso (xal_mac_tolower(C) =:= xal_mac_defmacro_byte(Pos)));
                        false -> nil
                    end,
                    xal_mac_scan_bar(S, al_wrap((Idx + 1)), N, al_wrap((Pos + 1)), Nok_1)
                end
            end
    end.

%% Lexically scan source text (skipping comments and strings) for any plain or '|...|'-escaped defmacro.
% -spec xal_may_have_defmacro_loop(string(), integer(), integer(), boolean()) -> boolean().
xal_may_have_defmacro_loop(S, I, N, PrevDelim) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case (C =:= 59) of
                true -> xal_may_have_defmacro_loop(S, xal_mac_skip_cmt(S, al_wrap((I + 1)), N), N, true);
                false -> case (C =:= 34) of
                    true -> xal_may_have_defmacro_loop(S, xal_mac_skip_str(S, al_wrap((I + 1)), N), N, true);
                    false -> case (al_truthy(PrevDelim) andalso (C =:= 124)) of
                        true -> Res = xal_mac_scan_bar(S, al_wrap((I + 1)), N, 0, true),
                        case al_truthy(al_car(Res)) of
                            true -> true;
                            false -> xal_may_have_defmacro_loop(S, al_cdr(Res), N, true)
                        end;
                        false -> case al_truthy(xal_mac_delim_p(C)) of
                            true -> xal_may_have_defmacro_loop(S, al_wrap((I + 1)), N, true);
                            false -> case (al_truthy(PrevDelim) andalso al_truthy(xal_mac_match_at_p(S, I, N))) of
                                true -> true;
                                false -> xal_may_have_defmacro_loop(S, al_wrap((I + 1)), N, nil)
                            end
                        end
                    end
                end
            end
    end.

%% Rule out ordinary macro-free units with native byte search before the exact lexical scan.
%% A vertical bar keeps the slow path: escapes can spell defmacro without that byte substring.
% local
% -spec xal_may_have_defmacro_p(string() | nil) -> boolean().
xal_may_have_defmacro_p(S) ->
    case al_truthy(S) of
        true ->
            case ((bytes_find_byte(S, 0, 124) >= 0) orelse
                (string_find(string:lowercase(S), "defmacro", 0) >= 0)) of
                true ->
                    begin
                        N = al_len(S),
                        xal_may_have_defmacro_loop(S, xal_skip_shebang(S, N), N, true)
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check all TOCTOU-verified manifest sources (reusing in-memory src-map when present) to see if any unit contains a defmacro.
% !caps: (!fs-ro !try)
xal_any_has_defmacro_loop_with(Fstats, SrcMap) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> {values, nil, nil};
        false ->
            Fs = al_car(Fstats),
            Idx = al_at(Fs, 0),
            P = al_at(Fs, 1),
            H16 = al_at(Fs, 4),
            Cached = case al_truthy(SrcMap) of
                true -> maps:get(Idx, SrcMap, nil);
                false -> nil
            end,
            Src = case Cached of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_matching_source(P, H16)
            end,
            case (Src =:= nil orelse Src =:= []) of
                true -> {values, nil, ("Source changed during XAO build: " ++ P)};
                false -> case al_truthy(xal_may_have_defmacro_p(Src)) of
                    true -> {values, true, nil};
                    false -> xal_any_has_defmacro_loop_with(al_cdr(Fstats), SrcMap)
                end
            end
    end.

%% Read every manifest unit source (reusing in-memory src-map when present, verified against scan-time SHA-256), returning digests and sources in order.
% !caps: (!fs-ro !try)
% -spec xal_package_unit_srcs_loop_with(xal_veclist(), any(), xal_strlist(), xal_strlist()) -> any().
xal_package_unit_srcs_loop_with(Fstats, SrcMap, ShasRev, SrcsRev) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> {values, lists:reverse(ShasRev), lists:reverse(SrcsRev), nil};
        false ->
            Fs = al_car(Fstats),
            Idx = al_at(Fs, 0),
            P = al_at(Fs, 1),
            H16 = al_at(Fs, 4),
            Cached = case al_truthy(SrcMap) of
                true -> maps:get(Idx, SrcMap, nil);
                false -> nil
            end,
            Src = case Cached of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_matching_source(P, H16)
            end,
            case (Src =:= nil orelse Src =:= []) of
                true -> {values, nil, nil, ("Source changed during XAO build: " ++ P)};
                false ->
                    xal_package_unit_srcs_loop_with(
                        al_cdr(Fstats),
                        SrcMap,
                        al_cons(H16, ShasRev),
                        al_cons(Src, SrcsRev)
                    )
            end
    end.

%% Read every manifest unit source (verified against its scan-time SHA-256), returning the digests and sources in order.
% !caps: (!fs-ro !try)
% -spec xal_package_unit_srcs_loop(xal_veclist(), xal_strlist(), xal_strlist()) -> any().
xal_package_unit_srcs_loop(Fstats, ShasRev, SrcsRev) ->
    xal_package_unit_srcs_loop_with(Fstats, nil, ShasRev, SrcsRev).

%% Extract all lowercase macro names defined inside parsed XAO macro prelude items, returning nil on non-standard items.
xal_prelude_macro_names_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso is_atom(al_car(It))) of
                true ->
                    Tag = string:lowercase(al_str(al_car(It))),
                    case ((Tag =:= "xao-pre-item") andalso
                        al_pairp(al_cdr(It)) andalso
                        al_pairp(al_cdr(al_cdr(It))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(It))))) of
                        true -> Form = al_nth(2, It),
                        case ((is_list(Form) andalso Form =/= []) andalso
                            is_atom(al_car(Form)) andalso
                            (string:lowercase(al_str(al_car(Form))) =:= "defmacro") andalso
                            al_pairp(al_cdr(Form)) andalso
                            is_atom(al_nth(1, Form))) of
                            true ->
                                xal_prelude_macro_names_loop(
                                    al_cdr(Items),
                                    al_put(Acc, string:lowercase(al_str(al_nth(1, Form))), true)
                                );
                            false -> xal_prelude_macro_names_loop(al_cdr(Items), Acc)
                        end;
                        false -> case ((Tag =:= "xao-pre-alias") orelse
                            ((Tag =:= "xao-pre-types") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It)))) orelse
                            ((Tag =:= "xao-pre-mods") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It))))) of
                            true -> xal_prelude_macro_names_loop(al_cdr(Items), Acc);
                            false -> nil
                        end
                    end;
                false -> nil
            end
    end.

%% Parse cached macro prelude text into a lowercase macro-name set, or return nil to force conservative full expansion.
% !caps: !try
xal_prelude_macro_names(PreTxt) ->
    Pr = xal_dup_parse(PreTxt),
    case al_truthy(al_car(Pr)) of
        true -> xal_prelude_macro_names_loop(al_cdr(Pr), #{});
        false -> nil
    end.

%% Conservatively scan a unit's source for defmacro/module/import/__xam_*/escapes/control bytes or any macro name in pmset.
xal_unit_needs_mexp_loop(S, I, N, Pmset) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_unit_needs_mexp_loop(S, bytes_skip_ws(S, al_wrap((I + 1))), N, Pmset);
                false -> case (C < 32) of
                    true -> true;
                    false -> case (C =:= 59) of
                        true -> xal_unit_needs_mexp_loop(S, xal_mac_skip_cmt(S, al_wrap((I + 1)), N), N, Pmset);
                        false -> case (C =:= 34) of
                            true -> xal_unit_needs_mexp_loop(S, xal_mac_skip_str(S, al_wrap((I + 1)), N), N, Pmset);
                            false -> case ((C =:= 124) orelse (C =:= 92)) of
                                true -> true;
                                false -> case al_truthy(xal_prescan_delim_p(C)) of
                                    true -> xal_unit_needs_mexp_loop(S, al_wrap((I + 1)), N, Pmset);
                                    false -> E = xal_prescan_atom_end(S, I, N),
                                    case ((E < N) andalso
                                        ((al_at(S, E) =:= 124) orelse
                                            (al_at(S, E) =:= 92) orelse
                                            ((al_at(S, E) < 32) andalso
                                                (not ((al_at(S, E) =:= 9) orelse (al_at(S, E) =:= 10) orelse (al_at(S, E) =:= 13)))))) of
                                        true -> true;
                                        false ->
                                            Tok = string:lowercase(al_sub(S, I, E)),
                                            Tl = al_len(Tok),
                                            case ((Tok =:= "defmacro") orelse (Tok =:= "module") orelse (Tok =:= "import")) of
                                                true -> true;
                                                false -> case ((Tl >= 6) andalso al_truthy(string_eq_at(Tok, 0, "__xam_"))) of
                                                    true -> true;
                                                    false -> case maps:is_key(Tok, Pmset) of
                                                        true -> true;
                                                        false -> xal_unit_needs_mexp_loop(S, E, N, Pmset)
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

%% Return true if a unit may require xa-xao-expand-unit against prelude macro set pmset (nil pmset forces conservative true).
xal_unit_needs_mexp_p(Src, Pmset) ->
    case ((Pmset =:= nil orelse Pmset =:= []) orelse (Src =:= nil orelse Src =:= [])) of
        true -> true;
        false ->
            N = al_len(Src),
            xal_unit_needs_mexp_loop(Src, xal_skip_shebang(Src, N), N, Pmset)
    end.

%% Compute the content-addressed cache path ('xme_<sha256>.xme') for one macro-expanded unit using narrow keys.
% -spec xal_xme_path_narrow(string(), string(), integer(), string(), string(), string(), string()) -> string().
xal_xme_path_narrow(CacheDir, CompKey, Idx, SrcSha, TypesSha, MacSha, ModsSha) ->
    xal_path_join(
        CacheDir,
        ("xme_" ++ xal_sha256_multi_hex([CompKey, "xme6", al_str(Idx), SrcSha, TypesSha, MacSha, ModsSha]) ++ ".xme")
    ).

%% Index `(mname exps typs nullaries macs)` entries of `(xao-pre-mods (...))` into `lowercase-mname -> formatted-entry`.
xal_index_pre_mod_entries(Ents, Acc) ->
    case (not (is_list(Ents) andalso Ents =/= [])) of
        true -> Acc;
        false ->
            E = al_car(Ents),
            xal_index_pre_mod_entries(
                al_cdr(Ents),
                case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                    true -> al_put(Acc, string:lowercase(al_car(E)), format_sexp(E));
                    false -> Acc
                end
            )
    end.

%% Partition parsed macro prelude forms into `(types-sha mod-map all-mods-sha mac-items-sha)` for narrow `.xme` keys.
xal_split_prelude_parts(Items, TypesSha, ModMap, AllModsSha, MacAcc) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> al_vec([TypesSha, ModMap, AllModsSha, xal_sha256_multi_hex(lists:reverse(MacAcc))]);
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso is_atom(al_car(It))) of
                true ->
                    Tag = string:lowercase(al_str(al_car(It))),
                    case ((Tag =:= "xao-pre-types") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It)))) of
                        true -> xal_split_prelude_parts(al_cdr(Items), xal_sha256_hex(format_sexp(It)), ModMap, AllModsSha, MacAcc);
                        false -> case ((Tag =:= "xao-pre-mods") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It)))) of
                            true -> xal_split_prelude_parts(
                                al_cdr(Items),
                                TypesSha,
                                xal_index_pre_mod_entries(al_car(al_cdr(It)), ModMap),
                                xal_sha256_hex(format_sexp(It)),
                                MacAcc
                            );
                            false -> xal_split_prelude_parts(
                                al_cdr(Items),
                                TypesSha,
                                ModMap,
                                AllModsSha,
                                al_cons(format_sexp(It), MacAcc)
                            )
                        end
                    end;
                false ->
                    xal_split_prelude_parts(
                        al_cdr(Items),
                        TypesSha,
                        ModMap,
                        AllModsSha,
                        al_cons(format_sexp(It), MacAcc)
                    )
            end
    end.

%% Parse `pre-txt` into its narrow-key prelude components; falls back cleanly to hashing full `pre-txt` if unparsable.
% !caps: !try
% -spec xal_split_prelude(string(), string()) -> list().
xal_split_prelude(PreTxt, PreSha) ->
    Pr = xal_dup_parse(PreTxt),
    case al_truthy(al_car(Pr)) of
        true -> xal_split_prelude_parts(al_cdr(Pr), "", #{}, "", nil);
        false -> al_vec([PreSha, #{}, PreSha, PreSha])
    end.

%% Scan a unit's source for `(module ...)`, `(import M ...)`, and `M/...` references to modules in `mod-map`.
%% Returns `(values has-mod-imp ref-set conservative-p)`.
% -spec xal_unit_mod_refs_loop(string(), integer(), integer(), #{string() => string()}, boolean(), boolean(), boolean(), xal_strset()) -> any().
xal_unit_mod_refs_loop(S, I, N, ModMap, AfterLp, WantImp, HasMi, Refs) ->
    case (I >= N) of
        true -> {values, HasMi, Refs, nil};
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_unit_mod_refs_loop(
                    S,
                    bytes_skip_ws(S, al_wrap((I + 1))),
                    N,
                    ModMap,
                    AfterLp,
                    WantImp,
                    HasMi,
                    Refs
                );
                false -> case (C < 32) of
                    true -> {values, true, Refs, true};
                    false -> case (C =:= 59) of
                        true -> xal_unit_mod_refs_loop(
                            S,
                            xal_mac_skip_cmt(S, al_wrap((I + 1)), N),
                            N,
                            ModMap,
                            AfterLp,
                            WantImp,
                            HasMi,
                            Refs
                        );
                        false -> case (C =:= 34) of
                            true -> xal_unit_mod_refs_loop(
                                S,
                                xal_mac_skip_str(S, al_wrap((I + 1)), N),
                                N,
                                ModMap,
                                nil,
                                nil,
                                HasMi,
                                Refs
                            );
                            false -> case ((C =:= 124) orelse (C =:= 92)) of
                                true -> {values, true, Refs, true};
                                false -> case (C =:= 40) of
                                    true -> xal_unit_mod_refs_loop(S, al_wrap((I + 1)), N, ModMap, true, nil, HasMi, Refs);
                                    false -> case al_truthy(xal_prescan_delim_p(C)) of
                                        true -> xal_unit_mod_refs_loop(S, al_wrap((I + 1)), N, ModMap, nil, nil, HasMi, Refs);
                                        false -> E = xal_prescan_atom_end(S, I, N),
                                        case ((E < N) andalso
                                            ((al_at(S, E) =:= 124) orelse
                                                (al_at(S, E) =:= 92) orelse
                                                ((al_at(S, E) < 32) andalso
                                                    (not ((al_at(S, E) =:= 9) orelse (al_at(S, E) =:= 10) orelse (al_at(S, E) =:= 13)))))) of
                                            true -> {values, true, Refs, true};
                                            false ->
                                                Tok = string:lowercase(al_sub(S, I, E)),
                                                Sl = string_find(Tok, "/", 0),
                                                Pfx = case (Sl > 0) of
                                                    true -> al_sub(Tok, 0, Sl);
                                                    false -> ""
                                                end,
                                                Refs1 = case al_truthy(WantImp) of
                                                    true -> al_put(Refs, Tok, true);
                                                    false -> Refs
                                                end,
                                                Refs2 = case ((Sl > 0) andalso maps:is_key(Pfx, ModMap)) of
                                                    true -> al_put(Refs1, Pfx, true);
                                                    false -> Refs1
                                                end,
                                                IsImp = case al_truthy(AfterLp) of true -> (Tok =:= "import"); false -> nil end,
                                                IsMod = case al_truthy(AfterLp) of true -> (Tok =:= "module"); false -> nil end,
                                                xal_unit_mod_refs_loop(
                                                    S,
                                                    E,
                                                    N,
                                                    ModMap,
                                                    nil,
                                                    IsImp,
                                                    case HasMi of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case IsImp of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsMod end
                                                    end,
                                                    Refs2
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

%% Compute narrow `(values unit-types-sha unit-mods-sha)` for one unit against `pre-parts`.
% -spec xal_unit_narrow_pre_shas(string(), list()) -> any().
xal_unit_narrow_pre_shas(Src, PreParts) ->
    TypesSha = al_at(PreParts, 0),
    ModMap = al_at(PreParts, 1),
    AllModsSha = al_at(PreParts, 2),
    N = al_len(Src),
    {values, HasMi, Refs, ConsP} = xal_unit_mod_refs_loop(Src, xal_skip_shebang(Src, N), N, ModMap, nil, nil, nil, #{}),
    case (not al_truthy(HasMi)) of
        true -> {values, "", ""};
        false -> case al_truthy(ConsP) of
            true -> {values, TypesSha, AllModsSha};
            false -> Ks = xal_sort_str_list(maps:keys(Refs)),
            Ms = xal_ref_mod_entries_loop(Ks, ModMap, nil),
            {values, TypesSha, case (Ms =:= nil orelse Ms =:= []) of
    true -> "";
    false -> xal_sha256_multi_hex(Ms)
end}
        end
    end.

%% Collect deterministic `"mname:entry"` strings for sorted referenced module names `ks`.
% -spec xal_ref_mod_entries_loop(xal_strlist(), #{string() => string()}, xal_strlist()) -> xal_strlist().
xal_ref_mod_entries_loop(Ks, ModMap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xal_ref_mod_entries_loop(
                al_cdr(Ks),
                ModMap,
                al_cons((K ++ ":" ++ al_map_get_or(ModMap, K, "")), Acc)
            )
    end.

%% Return the index of the first `/` byte in `s[i..n)`, or -1 if absent.
% local
% -spec xal_first_slash(string(), integer(), integer()) -> integer().
xal_first_slash(S, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xal_first_slash(S, al_wrap((I + 1)), N)
        end
    end.

%% Insert lowercased macro name `nm` plus its suffixes after the first and last `/` (if qualified) into `acc`.
% local
% -spec xal_pre_add_mac_name(string(), xal_strset()) -> xal_strset().
xal_pre_add_mac_name(Nm, Acc) ->
    Low = string:lowercase(Nm),
    N = al_len(Low),
    A1 = al_put(Acc, Low, true),
    Sf = xal_first_slash(Low, 0, N),
    A2 = case ((Sf > 0) andalso (al_wrap((Sf + 1)) < N)) of
        true -> al_put(A1, al_sub(Low, al_wrap((Sf + 1)), N), true);
        false -> A1
    end,
    Sl = xal_xif_last_slash(Low, 0, N, -1),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N) andalso (not (Sl =:= Sf))) of
        true -> al_put(A2, al_sub(Low, al_wrap((Sl + 1)), N), true);
        false -> A2
    end.

%% Insert all exported macro names of one module `mnm` into `acc` (both `mnm/mac` and bare `mac`).
% local
% -spec xal_pre_add_mod_macs(string(), any(), xal_strset()) -> xal_strset().
xal_pre_add_mod_macs(Mnm, Macs, Acc) ->
    case (not (is_list(Macs) andalso Macs =/= [])) of
        true -> Acc;
        false ->
            M = al_car(Macs),
            xal_pre_add_mod_macs(
                Mnm,
                al_cdr(Macs),
                case is_list(M) of
                    true -> xal_pre_add_mac_name((Mnm ++ "/" ++ M), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect all exported macro names from `(xao-pre-mods (...))` entries into `acc`.
% local
% -spec xal_pre_collect_mods_macs(any(), xal_strset()) -> xal_strset().
xal_pre_collect_mods_macs(Ms, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> Acc;
        false ->
            E = al_car(Ms),
            Mnm = case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                true -> string:lowercase(al_car(E));
                false -> ""
            end,
            Macs = case ((is_list(E) andalso E =/= []) andalso (xal_list_len(E) >= 5)) of
                true -> al_nth(4, E);
                false -> nil
            end,
            xal_pre_collect_mods_macs(
                al_cdr(Ms),
                case ((al_len(Mnm) > 0) andalso (is_list(Macs) andalso Macs =/= [])) of
                    true -> xal_pre_add_mod_macs(Mnm, Macs, Acc);
                    false -> Acc
                end
            )
    end.

%% Scan parsed prelude forms to build a header-only prelude `(xao-pre-types + xao-pre-mods)` and the complete set of
%% prelude macro names (qualified and bare); fails closed returning nil on `xao-pre-alias`, non-`__xam_` helper defs,
%% or any unrecognized prelude form.
% local
% -spec xal_pre_hdr_scan(any(), any(), xal_strset(), boolean()) -> any().
xal_pre_hdr_scan(Items, HdrRev, Mnames, HasItems) ->
    case (Items =:= nil orelse Items =:= []) of
        true ->
            case (al_truthy(HasItems) andalso (not (HdrRev =:= nil orelse HdrRev =:= []))) of
                true -> al_vec([xal_format_sexp_lines(lists:reverse(HdrRev), nil), Mnames]);
                false -> nil
            end;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso is_atom(al_car(It))) of
                true ->
                    Tag = string:lowercase(al_str(al_car(It))),
                    case ((Tag =:= "xao-pre-types") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It)))) of
                        true -> xal_pre_hdr_scan(al_cdr(Items), al_cons(It, HdrRev), Mnames, HasItems);
                        false -> case ((Tag =:= "xao-pre-mods") andalso al_pairp(al_cdr(It)) andalso al_null(al_cdr(al_cdr(It)))) of
                            true -> xal_pre_hdr_scan(
                                al_cdr(Items),
                                al_cons(It, HdrRev),
                                xal_pre_collect_mods_macs(al_car(al_cdr(It)), Mnames),
                                HasItems
                            );
                            false -> case ((Tag =:= "xao-pre-item") andalso
                                al_pairp(al_cdr(It)) andalso
                                al_pairp(al_cdr(al_cdr(It))) andalso
                                al_null(al_cdr(al_cdr(al_cdr(It))))) of
                                true -> Fm = al_nth(2, It),
                                case ((is_list(Fm) andalso Fm =/= []) andalso
                                    is_atom(al_car(Fm)) andalso
                                    al_pairp(al_cdr(Fm)) andalso
                                    is_atom(al_nth(1, Fm))) of
                                    true ->
                                        Ft = string:lowercase(al_str(al_car(Fm))),
                                        Fn = string:lowercase(al_str(al_nth(1, Fm))),
                                        case (Ft =:= "defmacro") of
                                            true -> xal_pre_hdr_scan(al_cdr(Items), HdrRev, xal_pre_add_mac_name(Fn, Mnames), true);
                                            false -> case (((Ft =:= "def") orelse (Ft =:= "def-") orelse (Ft =:= "defun")) andalso
                                                (al_len(Fn) >= 6) andalso
                                                al_truthy(string_eq_at(Fn, 0, "__xam_"))) of
                                                true -> xal_pre_hdr_scan(al_cdr(Items), HdrRev, Mnames, true);
                                                false -> nil
                                            end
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

%% Build `#(hdr-pre-txt mnames)` for macro-free unit fast-path expansion, or nil to stay on the full prelude.
% local
% !caps: !try
% -spec xal_pre_hdr_info(string()) -> any().
xal_pre_hdr_info(PreTxt) ->
    Pr = xal_dup_parse(PreTxt),
    case al_truthy(al_car(Pr)) of
        true -> xal_pre_hdr_scan(al_cdr(Pr), nil, #{}, nil);
        false -> nil
    end.

%% Return true when `tok` (or its suffix after its first or last `/`) matches a prelude macro name in `mnames`.
% local
% -spec xal_tok_hits_mac_p(string(), integer(), xal_strset()) -> boolean().
xal_tok_hits_mac_p(Tok, Tl, Mnames) ->
    case maps:is_key(Tok, Mnames) of
        true -> true;
        false ->
            Sf = xal_first_slash(Tok, 0, Tl),
            case (Sf =< 0) of
                true -> nil;
                false ->
                    case ((al_wrap((Sf + 1)) < Tl) andalso maps:is_key(al_sub(Tok, al_wrap((Sf + 1)), Tl), Mnames)) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                Sl = xal_xif_last_slash(Tok, 0, Tl, -1),
                                ((Sl > Sf) andalso
                                    (al_wrap((Sl + 1)) < Tl) andalso
                                    maps:is_key(al_sub(Tok, al_wrap((Sl + 1)), Tl), Mnames))
                            end
                    end
            end
    end.

%% Fail-closed lexical scan testing whether a unit may invoke any prelude macro in `mnames` in head position `(<mac> ...)`
%% (or in any position if the unit uses `(->> ...)` or `(progn ...)`), or contains `defmacro`, `macroexpand`,
%% `load`/`include`/`require`, `__xam_*`, `|...|`, `#|`, `\`, or control bytes. Non-head tokens like return-type `->`
%% never trigger false positives unless `(->> ...)` or `(progn ...)` also appears.
% local
% -spec xal_unit_uses_pre_macros_loop(string(), integer(), integer(), xal_strset(), boolean(), boolean(), boolean()) -> boolean().
xal_unit_uses_pre_macros_loop(S, I, N, Mnames, AfterLp, HasThr, AnyHit) ->
    case (I >= N) of
        true -> case al_truthy(HasThr) of true -> AnyHit; false -> nil end;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 10) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xal_unit_uses_pre_macros_loop(
                    S,
                    bytes_skip_ws(S, al_wrap((I + 1))),
                    N,
                    Mnames,
                    AfterLp,
                    HasThr,
                    AnyHit
                );
                false -> case (C < 32) of
                    true -> true;
                    false -> case (C =:= 59) of
                        true -> xal_unit_uses_pre_macros_loop(
                            S,
                            xal_mac_skip_cmt(S, al_wrap((I + 1)), N),
                            N,
                            Mnames,
                            AfterLp,
                            HasThr,
                            AnyHit
                        );
                        false -> case (C =:= 34) of
                            true -> xal_unit_uses_pre_macros_loop(
                                S,
                                xal_mac_skip_str(S, al_wrap((I + 1)), N),
                                N,
                                Mnames,
                                nil,
                                HasThr,
                                AnyHit
                            );
                            false -> case ((C =:= 35) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 124)) of
                                true -> true;
                                false -> case ((C =:= 124) orelse (C =:= 92)) of
                                    true -> true;
                                    false -> case ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                        true -> xal_unit_uses_pre_macros_loop(S, al_wrap((I + 2)), N, Mnames, nil, HasThr, AnyHit);
                                        false -> case (C =:= 40) of
                                            true -> xal_unit_uses_pre_macros_loop(S, al_wrap((I + 1)), N, Mnames, true, HasThr, AnyHit);
                                            false -> case al_truthy(xal_prescan_delim_p(C)) of
                                                true -> xal_unit_uses_pre_macros_loop(S, al_wrap((I + 1)), N, Mnames, nil, HasThr, AnyHit);
                                                false -> E = xal_prescan_atom_end(S, I, N),
                                                case ((E < N) andalso
                                                    ((al_at(S, E) =:= 124) orelse
                                                        (al_at(S, E) =:= 92) orelse
                                                        ((al_at(S, E) < 32) andalso
                                                            (not ((al_at(S, E) =:= 9) orelse (al_at(S, E) =:= 10) orelse (al_at(S, E) =:= 13)))))) of
                                                    true -> true;
                                                    false ->
                                                        Tok = string:lowercase(al_sub(S, I, E)),
                                                        Tl = al_len(Tok),
                                                        Mhit = xal_tok_hits_mac_p(Tok, Tl, Mnames),
                                                        case ((Tok =:= "defmacro") orelse (Tok =:= "macroexpand")) of
                                                            true -> true;
                                                            false -> case (al_truthy(AfterLp) andalso
                                                                ((Tok =:= "load") orelse (Tok =:= "include") orelse (Tok =:= "require"))) of
                                                                true -> true;
                                                                false -> case ((Tl >= 6) andalso al_truthy(string_eq_at(Tok, 0, "__xam_"))) of
                                                                    true -> true;
                                                                    false -> case (al_truthy(Mhit) andalso (al_truthy(AfterLp) orelse al_truthy(HasThr))) of
                                                                        true -> true;
                                                                        false -> case (al_truthy(AfterLp) andalso ((Tok =:= "->>") orelse (Tok =:= "progn"))) of
                                                                            true -> case al_truthy(AnyHit) of
                                                                                true -> true;
                                                                                false -> xal_unit_uses_pre_macros_loop(S, E, N, Mnames, nil, true, nil)
                                                                            end;
                                                                            false -> xal_unit_uses_pre_macros_loop(
                                                                                S,
                                                                                E,
                                                                                N,
                                                                                Mnames,
                                                                                nil,
                                                                                HasThr,
                                                                                case AnyHit of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Mhit end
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
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return true if `src` may reference any macro in `mnames` (nil `mnames` forces conservative true).
% local
% -spec xal_unit_uses_pre_macros_p(any(), any()) -> boolean().
xal_unit_uses_pre_macros_p(Src, Mnames) ->
    case ((Mnames =:= nil orelse Mnames =:= []) orelse (Src =:= nil orelse Src =:= [])) of
        true -> true;
        false ->
            N = al_len(Src),
            xal_unit_uses_pre_macros_loop(Src, xal_skip_shebang(Src, N), N, Mnames, nil, nil, nil)
    end.

%% Probe HMAC-authenticated .xme expanded units (keyed narrowly on imported module sigs + macro items, using the
%% header-only prelude `hdr-ctx` for provably macro-free units to avoid JIT-compiling unused prelude macros) and enqueue parallel 'mexp' jobs for misses.
% !caps: (!fs-ro !try)
% -spec xal_xme_collect_loop_ex(xal_veclist(), xal_strlist(), xal_strlist(), any(), string(), string(), list(), any(), string(), string(), string(), string(), xal_strset(), xal_veclist(), list(), boolean()) -> any().
xal_xme_collect_loop_ex(Fstats, SrcShas, Srcs, Pmset, PrePath, PreSha, PreParts, HdrCtx, CompKey, CacheDir, CompilerBin, Secret, Queued, JobsRev, EntriesRev, NeedHdr) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> {values, lists:reverse(JobsRev), lists:reverse(EntriesRev), NeedHdr};
        false ->
            Fs = al_car(Fstats),
            Idx = al_at(Fs, 0),
            P = al_at(Fs, 1),
            Sz = al_at(Fs, 2),
            H16 = al_at(Fs, 4),
            SrcSha = al_car(SrcShas),
            Src = al_car(Srcs),
            case (not al_truthy(xal_unit_needs_mexp_p(Src, Pmset))) of
                true ->
                    xal_xme_collect_loop_ex(
                        al_cdr(Fstats),
                        al_cdr(SrcShas),
                        al_cdr(Srcs),
                        Pmset,
                        PrePath,
                        PreSha,
                        PreParts,
                        HdrCtx,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Queued,
                        JobsRev,
                        al_cons(al_cons(nil, Fs), EntriesRev),
                        NeedHdr
                    );
                false ->
                    {values, UTypesSha, UModsSha} = xal_unit_narrow_pre_shas(Src, PreParts),
                    UseHdr = ((not (HdrCtx =:= nil orelse HdrCtx =:= [])) andalso
                        (not al_truthy(xal_unit_uses_pre_macros_p(Src, al_at(HdrCtx, 2))))),
                    EffMacSha = case al_truthy(UseHdr) of
                        true -> "nomac";
                        false -> al_at(PreParts, 3)
                    end,
                    EffPrePath = case al_truthy(UseHdr) of
                        true -> al_at(HdrCtx, 0);
                        false -> PrePath
                    end,
                    EffPreSha = case al_truthy(UseHdr) of
                        true -> al_at(HdrCtx, 1);
                        false -> PreSha
                    end,
                    Xp = xal_xme_path_narrow(CacheDir, CompKey, Idx, SrcSha, UTypesSha, EffMacSha, UModsSha),
                    Need = ((not maps:is_key(Xp, Queued)) andalso (not al_truthy(xal_authentic_p(Secret, Xp)))),
                    Queued2 = case al_truthy(Need) of
                        true -> al_put(Queued, Xp, true);
                        false -> Queued
                    end,
                    Jobs2 = case al_truthy(Need) of
                        true ->
                            al_cons(al_vec([
    mexp,
    CompilerBin,
    P,
    EffPrePath,
    al_vec([CacheDir, Idx, H16, SrcSha, EffPreSha, CompKey]),
    Xp,
    Sz,
    Secret
]), JobsRev);
                        false -> JobsRev
                    end,
                    xal_xme_collect_loop_ex(
                        al_cdr(Fstats),
                        al_cdr(SrcShas),
                        al_cdr(Srcs),
                        Pmset,
                        PrePath,
                        PreSha,
                        PreParts,
                        HdrCtx,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Queued2,
                        Jobs2,
                        al_cons(al_cons(true, Xp), EntriesRev),
                        case NeedHdr of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case al_truthy(Need) of true -> UseHdr; false -> nil end
                        end
                    )
            end
    end.

%% Probe HMAC-authenticated .xme expanded units (compatibility wrapper without header-only prelude fast path).
% !caps: (!fs-ro !try)
% -spec xal_xme_collect_loop(xal_veclist(), xal_strlist(), xal_strlist(), any(), string(), string(), list(), string(), string(), string(), string(), xal_strset(), xal_veclist(), list()) -> any().
xal_xme_collect_loop(Fstats, SrcShas, Srcs, Pmset, PrePath, PreSha, PreParts, CompKey, CacheDir, CompilerBin, Secret, Queued, JobsRev, EntriesRev) ->
    {values, Jobs, Entries, _Nh} = xal_xme_collect_loop_ex(
        Fstats,
        SrcShas,
        Srcs,
        Pmset,
        PrePath,
        PreSha,
        PreParts,
        nil,
        CompKey,
        CacheDir,
        CompilerBin,
        Secret,
        Queued,
        JobsRev,
        EntriesRev,
        nil
    ),
    {values, Jobs, Entries}.

%% Authenticate and hash cached .xme expanded units while collecting per-unit wave-defined macro and unqualified
%% import owners from each authenticated `.xme` header and passing skipped no-op unit fstats through directly.
% !caps: (!fs-ro !try)
% -spec xal_xme_load_fstats(list(), string(), integer(), xal_strlist(), xal_veclist(), #{string() => integer()}, #{string() => integer()}) -> any().
xal_xme_load_fstats(Entries, Secret, Idx, PathsRev, FstatsRev, Mowners, Iowners) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, lists:reverse(PathsRev), lists:reverse(FstatsRev), Mowners, Iowners, nil};
        false ->
            Ent = al_car(Entries),
            case al_null(al_car(Ent)) of
                true ->
                    Fs = al_cdr(Ent),
                    xal_xme_load_fstats(
                        al_cdr(Entries),
                        Secret,
                        al_wrap((Idx + 1)),
                        al_cons(al_at(Fs, 1), PathsRev),
                        al_cons(Fs, FstatsRev),
                        Mowners,
                        Iowners
                    );
                false ->
                    Xp = al_cdr(Ent),
                    Txt = xal_read_authentic(Secret, Xp),
                    case (Txt =:= nil orelse Txt =:= []) of
                        true -> {values, nil, nil, #{}, #{}, ("Cannot read cached macro expansion: " ++ Xp)};
                        false ->
                            Meta = xal_parse_xme_meta(Txt),
                            case (Meta =:= nil orelse Meta =:= []) of
                                true -> {values, nil, nil, #{}, #{}, ("Malformed cached macro expansion metadata: " ++ Xp)};
                                false ->
                                    xal_xme_load_fstats(
                                        al_cdr(Entries),
                                        Secret,
                                        al_wrap((Idx + 1)),
                                        al_cons(Xp, PathsRev),
                                        al_cons(al_vec([Idx, Xp, al_len(Txt), 0, xal_hash16(Txt)]), FstatsRev),
                                        xal_put_owner(al_car(Meta), Idx, Mowners),
                                        xal_put_owner(al_cdr(Meta), Idx, Iowners)
                                    )
                            end
                    end
            end
    end.

%% Compute the per-unit prelude slice cache path (`xpu_<sha256>.xpu`), mixing unit index only when `defmacro` may appear.
% -spec xal_upre_path(string(), string(), integer(), string(), boolean()) -> string().
xal_upre_path(CacheDir, CompKey, Idx, SrcSha, MayMac) ->
    Parts = case al_truthy(MayMac) of
        true -> [CompKey, "xpu4", al_str(Idx), SrcSha];
        false -> [CompKey, "xpu4", SrcSha]
    end,
    xal_path_join(CacheDir, ("xpu_" ++ xal_sha256_multi_hex(Parts) ++ ".xpu")).

%% Validate and parse one cached `(xao-unit-pre types mods has-exp self-items need-full pub-defs ext-refs)` record.
% !caps: !try
% -spec xal_parse_upre(string()) -> any().
xal_parse_upre(Txt) ->
    R = al_try_parse_lisp(Txt),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1)) andalso al_null(al_cdr(al_at(R, 1)))) of
        true ->
            F = al_car(al_at(R, 1)),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_xif_proper_list_p(F)) andalso
                (xal_list_len(F) =:= 8) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "xao-unit-pre")) of
                true -> F;
                false -> nil
            end;
        false -> nil
    end.

%% Clean up temporary files created by a failed or aborted `'upre` job.
% !caps: !fs
% -spec xal_cleanup_upre_tmps(list(), string()) -> any().
xal_cleanup_upre_tmps(Job, Ts) ->
    Meta = al_at(Job, 4),
    Cdir = al_at(Meta, 0),
    Idx = al_at(Meta, 1),
    Suffix = ("p" ++ al_str(Idx) ++ "_" ++ Ts ++ ".aln"),
    sys_unlink(xal_path_join(Cdir, (".tmp_upresrc_" ++ Suffix))),
    sys_unlink(xal_path_join(Cdir, (".tmp_upreout_" ++ Suffix))),
    xal_cleanup_atomic_tmps(al_at(Job, 5), ("upre" ++ al_str(Idx)), Ts).

%% Execute a `'upre` job: verify source, run `xa-xao-unit-prelude-slice`, validate, and HMAC-cache `.xpu`.
% !caps: (!io !fs !exec)
% -spec xal_exec_upre_job_nt(list(), string()) -> any().
xal_exec_upre_job_nt(Job, Ts) ->
    Comp = al_at(Job, 1),
    SrcPath = al_at(Job, 2),
    Meta = al_at(Job, 4),
    Out = al_at(Job, 5),
    Secret = al_at(Job, 7),
    Cdir = al_at(Meta, 0),
    Idx = al_at(Meta, 1),
    SrcH16 = al_at(Meta, 2),
    SrcSha = al_at(Meta, 3),
    Source = xal_read_matching_source_notry(SrcPath, SrcH16),
    Suffix = ("p" ++ al_str(Idx) ++ "_" ++ Ts ++ ".aln"),
    SrcTmp = xal_path_join(Cdir, (".tmp_upresrc_" ++ Suffix)),
    OutTmp = xal_path_join(Cdir, (".tmp_upreout_" ++ Suffix)),
    case ((Source =:= nil orelse Source =:= []) orelse (not (xal_sha256_hex(Source) =:= SrcSha))) of
        true -> ("Source changed during XAO build: " ++ SrcPath);
        false ->
            bytes_write_file(Source, SrcTmp, 420),
            Res = sys_exec(
                [
                    Comp,
                    "--call",
                    "xa-xao-unit-prelude-slice",
                    "--aln-file-arg",
                    SrcTmp,
                    "--arg",
                    al_str(Idx),
                    "--format-program",
                    "--out",
                    OutTmp
                ],
                ""
            ),
            Rc = al_car(Res),
            sys_unlink(SrcTmp),
            case (not (Rc =:= 0)) of
                true ->
                    sys_unlink(OutTmp),
                    case al_truthy(xal_xao6_missing_err_p(al_car(al_cdr(Res)), al_nth(2, Res))) of
                        true -> "__xal_upre_unsupported__";
                        false ->
                            bytes_concat(
                                [
                                    "Compiler failed for ",
                                    SrcPath,
                                    " (prelude slice, rc=",
                                    al_str(Rc),
                                    "):\nstdout: ",
                                    xal_tail_str(al_car(al_cdr(Res)), 800),
                                    "\nstderr: ",
                                    xal_tail_str(al_nth(2, Res), 800)
                                ]
                            )
                    end;
                false ->
                    St = sys_stat(OutTmp),
                    case ((St =:= nil orelse St =:= []) orelse (al_car(St) =< 0)) of
                        true ->
                            sys_unlink(OutTmp),
                            ("Compiler produced empty prelude slice for " ++ SrcPath);
                        false ->
                            Txt = read_file(OutTmp),
                            sys_unlink(OutTmp),
                            case al_null(xal_parse_upre(Txt)) of
                                true -> ("Compiler produced malformed prelude slice for " ++ SrcPath);
                                false -> case al_truthy(xal_atomic_write_auth_ts(Secret, Txt, Out, 420, ("upre" ++ al_str(Idx)), Ts)) of
                                    true -> nil;
                                    false -> ("Failed writing prelude slice for " ++ SrcPath)
                                end
                            end
                    end
            end
    end.

%% Probe cached per-unit `.xpu` slices and queue parallel `'upre` jobs for misses.
% !caps: (!fs-ro !try)
% -spec xal_upre_collect_loop(xal_veclist(), xal_strlist(), xal_strlist(), string(), string(), string(), string(), xal_strset(), xal_veclist(), list()) -> any().
xal_upre_collect_loop(Fstats, SrcShas, Srcs, CompKey, CacheDir, CompilerBin, Secret, Queued, JobsRev, EntriesRev) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> {values, lists:reverse(JobsRev), lists:reverse(EntriesRev)};
        false ->
            Fs = al_car(Fstats),
            Idx = al_at(Fs, 0),
            P = al_at(Fs, 1),
            Sz = al_at(Fs, 2),
            H16 = al_at(Fs, 4),
            SrcSha = al_car(SrcShas),
            Src = al_car(Srcs),
            Xp = xal_upre_path(CacheDir, CompKey, Idx, SrcSha, xal_may_have_defmacro_p(Src)),
            Hit = xal_read_authentic(Secret, Xp),
            case al_truthy(Hit) of
                true ->
                    xal_upre_collect_loop(
                        al_cdr(Fstats),
                        al_cdr(SrcShas),
                        al_cdr(Srcs),
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Queued,
                        JobsRev,
                        al_cons(al_cons(hit, Hit), EntriesRev)
                    );
                false ->
                    Need = (not maps:is_key(Xp, Queued)),
                    Queued2 = case al_truthy(Need) of
                        true -> al_put(Queued, Xp, true);
                        false -> Queued
                    end,
                    Jobs2 = case al_truthy(Need) of
                        true -> al_cons(al_vec([upre, CompilerBin, P, nil, al_vec([CacheDir, Idx, H16, SrcSha]), Xp, Sz, Secret]), JobsRev);
                        false -> JobsRev
                    end,
                    xal_upre_collect_loop(
                        al_cdr(Fstats),
                        al_cdr(SrcShas),
                        al_cdr(Srcs),
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Queued2,
                        Jobs2,
                        al_cons(al_cons(miss, Xp), EntriesRev)
                    )
            end
    end.

%% Merge `(name arity)` type pairs into `tmap` (last definition wins, matching `xa-xao-prescan-types`).
xal_upre_merge_types(Ts, Tmap) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> Tmap;
        false ->
            E = al_car(Ts),
            Nm = case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                true -> string:lowercase(al_car(E));
                false -> ""
            end,
            xal_upre_merge_types(
                al_cdr(Ts),
                case (al_len(Nm) =:= 0) of
                    true -> Tmap;
                    false -> al_put(Tmap, Nm, E)
                end
            )
    end.

%% Convert a merged type-entry map into a deterministically sorted list of `(name arity)` pairs.
% -spec xal_upre_types_list(xal_strlist(), any(), any()) -> any().
xal_upre_types_list(Ks, Tmap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_upre_types_list(al_cdr(Ks), Tmap, al_cons(maps:get(al_car(Ks), Tmap, nil), Acc))
    end.

%% Insert a list of lowercase symbol names into a set map.
xal_upre_put_strs(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false ->
            xal_upre_put_strs(
                al_cdr(Xs),
                case is_list(al_car(Xs)) of
                    true -> al_put(Acc, string:lowercase(al_car(Xs)), true);
                    false -> Acc
                end
            )
    end.

%% Insert qualified `mname/exp` names for each module's export list into `pub-set`.
xal_upre_put_mod_pubs(Ms, PubSet) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> PubSet;
        false ->
            E = al_car(Ms),
            Mnm = case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                true -> string:lowercase(al_car(E));
                false -> ""
            end,
            Exps = case ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E))) of
                true -> al_car(al_cdr(E));
                false -> nil
            end,
            xal_upre_put_mod_pubs(
                al_cdr(Ms),
                case (al_len(Mnm) =:= 0) of
                    true -> PubSet;
                    false -> xal_upre_put_mod_exps(Mnm, Exps, PubSet)
                end
            )
    end.

%% Insert `mnm/exp` and `@t:mnm/exp` entries for one module's export list into `pub-set`.
% -spec xal_upre_put_mod_exps(string(), any(), any()) -> any().
xal_upre_put_mod_exps(Mnm, Exps, PubSet) ->
    case (not (is_list(Exps) andalso Exps =/= [])) of
        true -> PubSet;
        false ->
            xal_upre_put_mod_exps(
                Mnm,
                al_cdr(Exps),
                case is_list(al_car(Exps)) of
                    true ->
                        Q = (Mnm ++ "/" ++ string:lowercase(al_car(Exps))),
                        al_put(al_put(PubSet, Q, true), ("@t:" ++ Q), true);
                    false -> PubSet
                end
            )
    end.

%% Return true if any external macro reference in `refs` matches a public definition in `pub-set`.
% -spec xal_upre_refs_hit_pub_p(xal_strlist(), any()) -> boolean().
xal_upre_refs_hit_pub_p(Refs, PubSet) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> nil;
        false -> case maps:is_key(al_car(Refs), PubSet) of
            true -> true;
            false -> xal_upre_refs_hit_pub_p(al_cdr(Refs), PubSet)
        end
    end.

%% Merge `(mname exps typs nullaries macs)` entries from one unit slice, rejecting duplicate module names.
xal_upre_merge_mods(Ms, Seen, AccRev) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> {values, Seen, AccRev, nil};
        false ->
            E = al_car(Ms),
            Nm = case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                true -> string:lowercase(al_car(E));
                false -> ""
            end,
            case (al_len(Nm) =:= 0) of
                true -> xal_upre_merge_mods(al_cdr(Ms), Seen, AccRev);
                false -> case maps:is_key(Nm, Seen) of
                    true -> {values, Seen, AccRev, ("Module error: duplicate module " ++ Nm)};
                    false -> xal_upre_merge_mods(al_cdr(Ms), al_put(Seen, Nm, true), al_cons(E, AccRev))
                end
            end
    end.

%% Merge self-contained `xao-pre-item`/`xao-pre-alias` items, flagging duplicate exported macro names as `dup-p`.
xal_upre_merge_items(Items, Mseen, AccRev, DupP) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> {values, Mseen, AccRev, DupP};
        false ->
            It = al_car(Items),
            IsMac = case (is_list(It) andalso It =/= []) of
                true ->
                    case is_atom(al_car(It)) of
                        true ->
                            case (string:lowercase(al_str(al_car(It))) =:= "xao-pre-item") of
                                true ->
                                    case al_pairp(al_cdr(It)) of
                                        true ->
                                            case al_pairp(al_cdr(al_cdr(It))) of
                                                true ->
                                                    begin
                                                        Fm = al_nth(2, It),
                                                        ((is_list(Fm) andalso Fm =/= []) andalso
                                                            is_atom(al_car(Fm)) andalso
                                                            (string:lowercase(al_str(al_car(Fm))) =:= "defmacro") andalso
                                                            al_pairp(al_cdr(Fm)) andalso
                                                            is_atom(al_nth(1, Fm)))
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
            Mnm = case al_truthy(IsMac) of
                true -> string:lowercase(al_str(al_nth(1, al_nth(2, It))));
                false -> ""
            end,
            case (al_truthy(IsMac) andalso maps:is_key(Mnm, Mseen)) of
                true -> xal_upre_merge_items(al_cdr(Items), Mseen, al_cons(It, AccRev), true);
                false ->
                    xal_upre_merge_items(
                        al_cdr(Items),
                        case al_truthy(IsMac) of
                            true -> al_put(Mseen, Mnm, true);
                            false -> Mseen
                        end,
                        al_cons(It, AccRev),
                        DupP
                    )
            end
    end.

%% Format a list of S-expressions separated by newlines.
% -spec xal_format_sexp_lines(any(), any()) -> string().
xal_format_sexp_lines(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_format_sexp_lines(al_cdr(Xs), ["\n" | al_cons(format_sexp(al_car(Xs)), Acc)])
    end.

%% Load and merge all cached `.xpu` slices; returns `(values status pre-txt err upres-info)` where `upres-info` is
%% `#(upres-list types-list mods-list)` when `status` is `'full`, else nil.
% local
% !caps: (!fs-ro !try)
xal_upre_load_merge_ex(Entries, Secret, Tmap, Mseen, ModsRev, Macseen, ItemsRev, PubSet, ExtSet, HasExp, NeedFull, UpresRev) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true ->
            TypesList = case (al_len(Tmap) =:= 0) of
                true -> nil;
                false -> xal_upre_types_list(xal_sort_str_list(maps:keys(Tmap)), Tmap, nil)
            end,
            ModsList = lists:reverse(ModsRev),
            HitPub = xal_upre_refs_hit_pub_p(maps:keys(ExtSet), PubSet),
            case (al_truthy(NeedFull) orelse al_truthy(HitPub)) of
                true -> {values, full, "", nil, al_vec([lists:reverse(UpresRev), TypesList, ModsList])};
                false -> case (not al_truthy(HasExp)) of
                    true -> I1 = case (ModsList =:= nil orelse ModsList =:= []) of
                        true -> nil;
                        false -> [['xao-pre-mods', ModsList]]
                    end,
                    I2 = case (TypesList =:= nil orelse TypesList =:= []) of
                        true -> I1;
                        false -> al_cons(['xao-pre-types', TypesList], I1)
                    end,
                    case (I2 =:= nil orelse I2 =:= []) of
                        true -> {values, empty, "", nil, nil};
                        false -> {values, 'priv-only', xal_format_sexp_lines(I2, nil), nil, nil}
                    end;
                    false -> I0 = lists:reverse(ItemsRev),
                    I1_1 = case (ModsList =:= nil orelse ModsList =:= []) of
                        true -> I0;
                        false -> al_cons(['xao-pre-mods', ModsList], I0)
                    end,
                    I2_1 = case (TypesList =:= nil orelse TypesList =:= []) of
                        true -> I1_1;
                        false -> al_cons(['xao-pre-types', TypesList], I1_1)
                    end,
                    {values, ok, xal_format_sexp_lines(I2_1, nil), nil, nil}
                end
            end;
        false ->
            Ent = al_car(Entries),
            Txt = case (al_car(Ent) =:= hit) of
                true -> al_cdr(Ent);
                false -> xal_read_authentic(Secret, al_cdr(Ent))
            end,
            case (Txt =:= nil orelse Txt =:= []) of
                true ->
                    {values, full, "", ("Cannot read cached prelude slice: " ++ case (al_car(Ent) =:= hit) of
    true -> "<hit>";
    false -> al_cdr(Ent)
end), nil};
                false ->
                    F = xal_parse_upre(Txt),
                    case (F =:= nil orelse F =:= []) of
                        true -> {values, full, "", "Malformed cached prelude slice", nil};
                        false ->
                            Tmap2 = xal_upre_merge_types(al_nth(1, F), Tmap),
                            {values, Mseen2, Mods2, Merr} = xal_upre_merge_mods(al_nth(2, F), Mseen, ModsRev),
                            case al_truthy(Merr) of
                                true -> {values, full, "", Merr, nil};
                                false ->
                                    {values, Macseen2, Items2, DupP} = xal_upre_merge_items(al_nth(4, F), Macseen, ItemsRev, nil),
                                    Pub2 = xal_upre_put_mod_pubs(al_nth(2, F), xal_upre_put_strs(al_nth(6, F), PubSet)),
                                    Ext2 = xal_upre_put_strs(al_nth(7, F), ExtSet),
                                    xal_upre_load_merge_ex(
                                        al_cdr(Entries),
                                        Secret,
                                        Tmap2,
                                        Mseen2,
                                        Mods2,
                                        Macseen2,
                                        Items2,
                                        Pub2,
                                        Ext2,
                                        case HasExp of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                (not al_null(al_nth(3, F)))
                                        end,
                                        case NeedFull of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (not al_null(al_nth(5, F))) of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        DupP
                                                end
                                        end,
                                        al_cons(F, UpresRev)
                                    )
                            end
                    end
            end
    end.

%% Insert a lowercased token (plus `@t:` and slash-split components for `mod/sym`) into `tok-set`.
% local
% -spec xal_pre_add_tok(string(), xal_strset()) -> xal_strset().
xal_pre_add_tok(Tok, TokSet) ->
    Low = string:lowercase(Tok),
    S1 = al_put(al_put(TokSet, Low, true), ("@t:" ++ Low), true),
    Sl = string_find(Low, "/", 0),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < al_len(Low))) of
        true ->
            Mod = al_sub(Low, 0, Sl),
            Mem = al_sub(Low, al_wrap((Sl + 1)), al_len(Low)),
            al_put(al_put(al_put(S1, Mod, true), Mem, true), ("@t:" ++ Mem), true);
        false -> S1
    end.

%% Linearly scan all symbol tokens in Alien source `s` (skipping comments and string literals) into `tok-set`.
% local
% -spec xal_pre_scan_toks(string(), integer(), integer(), xal_strset()) -> xal_strset().
xal_pre_scan_toks(S, I, N, TokSet) ->
    case (I >= N) of
        true -> TokSet;
        false ->
            C = al_at(S, I),
            case al_truthy(xal_is_lisp_ws(C)) of
                true -> xal_pre_scan_toks(S, bytes_skip_ws(S, I), N, TokSet);
                false -> case (C =:= 59) of
                    true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                    case (Nl < 0) of
                        true -> TokSet;
                        false -> xal_pre_scan_toks(S, al_wrap((Nl + 1)), N, TokSet)
                    end;
                    false -> case (C =:= 34) of
                        true -> xal_pre_scan_toks(S, xal_skip_lisp_str(S, al_wrap((I + 1)), N), N, TokSet);
                        false -> case (C =:= 124) of
                            true -> E = xal_skip_bar_sym(S, al_wrap((I + 1)), N),
                            Raw = al_sub(S, I, E),
                            Nm = xal_bar_name(Raw),
                            xal_pre_scan_toks(
                                S,
                                E,
                                N,
                                case (al_len(Nm) > 0) of
                                    true -> xal_pre_add_tok(Nm, TokSet);
                                    false -> TokSet
                                end
                            );
                            false -> case ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                true -> xal_pre_scan_toks(S, al_wrap((I + 2)), N, TokSet);
                                false -> case al_truthy(xal_is_lisp_delim(C)) of
                                    true -> xal_pre_scan_toks(S, al_wrap((I + 1)), N, TokSet);
                                    false -> {values, E_1, HasUp} = xal_scan_lisp_atom(S, I, N, nil),
                                    Tok = al_sub(S, I, E_1),
                                    xal_pre_scan_toks(
                                        S,
                                        E_1,
                                        N,
                                        case (al_len(Tok) > 0) of
                                            true ->
                                                xal_pre_add_tok(
                                                    case al_truthy(HasUp) of
                                                        true -> string:lowercase(Tok);
                                                        false -> Tok
                                                    end,
                                                    TokSet
                                                );
                                            false -> TokSet
                                        end
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Return true if any symbol in AST worklist `stk` equals `target` (case-insensitively).
% local
% -spec xal_pre_ast_has_sym_p(list(), string()) -> boolean().
xal_pre_ast_has_sym_p(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(X) andalso
                (not (X =:= nil orelse X =:= [])) andalso
                (string:lowercase(al_str(X)) =:= Target)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xal_pre_ast_has_sym_p([al_car(X) | al_cons(al_cdr(X), Rem)], Target);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xal_pre_ast_has_sym_p(xal_pre_push_vec(X, 0, al_len(X), Rem), Target);
                        false -> xal_pre_ast_has_sym_p(Rem, Target)
                    end
                end
            end
    end.

%% Push vector elements onto an iterative AST worklist.
% local
% -spec xal_pre_push_vec(list(), integer(), integer(), list()) -> list().
xal_pre_push_vec(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xal_pre_push_vec(V, al_wrap((I + 1)), N, al_cons(al_at(V, I), Stk))
    end.

%% Collect exported names of a `(module ...)` body from its `(export ...)` clauses (`'*` sentinel if wildcard).
% local
xal_pre_mod_exp_set(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true ->
                    Syms = al_cdr(F),
                    case ((is_list(Syms) andalso Syms =/= []) andalso
                        is_atom(al_car(Syms)) andalso
                        (al_str(al_car(Syms)) =:= "*")) of
                        true -> star;
                        false -> xal_pre_mod_exp_set(al_cdr(Body), xal_pre_put_syms(Syms, Acc))
                    end;
                false -> xal_pre_mod_exp_set(al_cdr(Body), Acc)
            end
    end.

%% Insert lowercased symbols from `syms` into `acc`.
% local
xal_pre_put_syms(Syms, Acc) ->
    case (not (is_list(Syms) andalso Syms =/= [])) of
        true -> Acc;
        false ->
            S = al_car(Syms),
            xal_pre_put_syms(
                al_cdr(Syms),
                case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
                    true -> al_put(Acc, string:lowercase(al_str(S)), true);
                    false -> Acc
                end
            )
    end.

%% Push elements of proper or dotted list `xs` onto AST worklist `stk` without treating list tails as call heads.
% local
% -spec xal_pre_push_list(any(), list()) -> list().
xal_pre_push_list(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xal_pre_push_list(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% True when lowercased call head `hn` can dynamically synthesize symbols from strings at macro-expand time.
% local
% -spec xal_pre_dyn_sym_fn_p(string()) -> boolean().
xal_pre_dyn_sym_fn_p(Hn) ->
    ((Hn =:= "sym") orelse
        (Hn =:= "string-to-symbol") orelse
        (Hn =:= "parse-lisp") orelse
        (Hn =:= "try-parse-lisp")).

%% Return true if AST worklist `stk` calls `sym`/`string-to-symbol`/`parse-lisp`/`try-parse-lisp`
%% (or passes any of them to `apply`/`funcall`), ignoring `sym` in type positions like `((name sym))` or `(list sym)`.
% local
% -spec xal_pre_ast_calls_sym_p(list()) -> boolean().
xal_pre_ast_calls_sym_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> Hd = al_car(X),
                case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                    true ->
                        Hn = string:lowercase(al_str(Hd)),
                        case al_truthy(xal_pre_dyn_sym_fn_p(Hn)) of
                            true -> true;
                            false -> case ((Hn =:= "funcall") orelse (Hn =:= "apply")) of
                                true -> case (al_pairp(al_cdr(X)) andalso
                                    is_atom(al_car(al_cdr(X))) andalso
                                    (not al_null(al_car(al_cdr(X)))) andalso
                                    al_truthy(xal_pre_dyn_sym_fn_p(string:lowercase(al_str(al_car(al_cdr(X))))))) of
                                    true -> true;
                                    false -> xal_pre_ast_calls_sym_p(xal_pre_push_list(al_cdr(X), Rem))
                                end;
                                false -> xal_pre_ast_calls_sym_p(xal_pre_push_list(al_cdr(X), Rem))
                            end
                        end;
                    false -> xal_pre_ast_calls_sym_p(al_cons(Hd, xal_pre_push_list(al_cdr(X), Rem)))
                end;
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> xal_pre_ast_calls_sym_p(xal_pre_push_vec(X, 0, al_len(X), Rem));
                    false -> xal_pre_ast_calls_sym_p(Rem)
                end
            end
    end.

%% Verify a macro-bearing unit has no macro-generating `defmacro` and track `(has-priv . has-sym)` across top-level & `(module ...)` forms.
% local
% -spec xal_pre_forms_safe_p(any(), any(), boolean(), boolean(), boolean()) -> {boolean(), {boolean(), boolean()}}.
xal_pre_forms_safe_p(Forms, ExpSet, InMod, HasPriv, HasSym) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> [(not (al_truthy(HasPriv) andalso al_truthy(HasSym))) | al_cons(HasPriv, HasSym)];
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true ->
                    xal_pre_forms_safe_p(
                        al_cdr(Forms),
                        ExpSet,
                        InMod,
                        HasPriv,
                        case HasSym of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xal_pre_ast_calls_sym_p([F])
                        end
                    );
                false ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(F))) of
                        true -> Es = xal_pre_mod_exp_set(al_cdr(al_cdr(F)), #{}),
                        Sub = xal_pre_forms_safe_p(al_cdr(al_cdr(F)), Es, true, nil, nil),
                        Hp2 = case HasPriv of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                al_car(al_cdr(Sub))
                        end,
                        Hs2 = case HasSym of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                al_cdr(al_cdr(Sub))
                        end,
                        case ((not al_truthy(al_car(Sub))) orelse (al_truthy(Hp2) andalso al_truthy(Hs2))) of
                            true -> [nil | al_cons(true, true)];
                            false -> xal_pre_forms_safe_p(al_cdr(Forms), ExpSet, InMod, Hp2, Hs2)
                        end;
                        false -> case (Hn =:= "defmacro") of
                            true -> Body = case (al_pairp(al_cdr(F)) andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> al_cdr(al_cdr(al_cdr(F)));
                                false -> nil
                            end,
                            Mn = case (al_pairp(al_cdr(F)) andalso
                                is_atom(al_car(al_cdr(F))) andalso
                                (not al_null(al_car(al_cdr(F))))) of
                                true -> string:lowercase(al_str(al_car(al_cdr(F))));
                                false -> ""
                            end,
                            IsPriv = case al_truthy(InMod) of
                                true ->
                                    ((not (ExpSet =:= star)) andalso (not maps:is_key(Mn, ExpSet)));
                                false -> nil
                            end,
                            Hp2_1 = case HasPriv of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> IsPriv end,
                            Hs2_1 = case HasSym of
                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                _ ->
                                    xal_pre_ast_calls_sym_p([Body])
                            end,
                            case (al_truthy(xal_pre_ast_has_sym_p([Body], "defmacro")) orelse
                                (al_truthy(Hp2_1) andalso al_truthy(Hs2_1))) of
                                true -> [nil | al_cons(true, true)];
                                false -> xal_pre_forms_safe_p(al_cdr(Forms), ExpSet, InMod, Hp2_1, Hs2_1)
                            end;
                            false -> Hs2_2 = case HasSym of
                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                _ ->
                                    xal_pre_ast_calls_sym_p([F])
                            end,
                            case (al_truthy(HasPriv) andalso al_truthy(Hs2_2)) of
                                true -> [nil | al_cons(true, true)];
                                false -> xal_pre_forms_safe_p(al_cdr(Forms), ExpSet, InMod, HasPriv, Hs2_2)
                            end
                        end
                    end
            end
    end.

%% Classify unit source `src` for filtered prelude extraction: returns `(cons safe-p (cons has-priv has-sym))`.
% local
% -spec xal_unit_pre_safety(string()) -> {boolean(), {boolean(), boolean()}}.
xal_unit_pre_safety(Src) ->
    case al_truthy(xal_may_have_defmacro_p(Src)) of
        true ->
            Pr = al_try_parse_lisp(Src),
            case (al_at(Pr, 0) =:= ok) of
                true -> xal_pre_forms_safe_p(al_at(Pr, 1), star, nil, nil, nil);
                false -> [nil | al_cons(true, true)]
            end;
        false ->
            Low = string:lowercase(Src),
            case ((string_find(Low, "sym", 0) < 0) andalso (string_find(Low, "parse-lisp", 0) < 0)) of
                true -> [true | [nil]];
                false ->
                    Pr_1 = al_try_parse_lisp(Src),
                    case (al_at(Pr_1, 0) =:= ok) of
                        true -> [true | al_cons(nil, xal_pre_ast_calls_sym_p(al_at(Pr_1, 1)))];
                        false -> [nil | al_cons(true, true)]
                    end
            end
    end.

%% True when any `(name arity)` pair in `types` matches `tok-set`.
% local
% -spec xal_pre_types_hit_p(any(), xal_strset()) -> boolean().
xal_pre_types_hit_p(Ts, TokSet) ->
    case (not (is_list(Ts) andalso Ts =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Ts)) andalso
            is_list(al_car(al_car(Ts))) andalso
            al_truthy(begin
                Nm = string:lowercase(al_car(al_car(Ts))),
                (maps:is_key(Nm, TokSet) orelse maps:is_key(("@t:" ++ Nm), TokSet))
            end)) of
            true -> true;
            false -> xal_pre_types_hit_p(al_cdr(Ts), TokSet)
        end
    end.

%% True when any module name or exported member in `mods` matches `tok-set`.
% local
% -spec xal_pre_mods_hit_p(any(), xal_strset()) -> boolean().
xal_pre_mods_hit_p(Ms, TokSet) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> nil;
        false ->
            E = al_car(Ms),
            Mnm = case ((is_list(E) andalso E =/= []) andalso is_list(al_car(E))) of
                true -> string:lowercase(al_car(E));
                false -> ""
            end,
            Exps = case ((is_list(E) andalso E =/= []) andalso al_pairp(al_cdr(E))) of
                true -> al_car(al_cdr(E));
                false -> nil
            end,
            case (((al_len(Mnm) > 0) andalso maps:is_key(Mnm, TokSet)) orelse
                al_truthy(xal_pre_mod_exps_hit_p(Mnm, Exps, TokSet))) of
                true -> true;
                false -> xal_pre_mods_hit_p(al_cdr(Ms), TokSet)
            end
    end.

%% True when any exported symbol name in `exps` (bare or `mnm/exp`) hits `tok-set`.
% local
% -spec xal_pre_mod_exps_hit_p(string(), any(), xal_strset()) -> boolean().
xal_pre_mod_exps_hit_p(Mnm, Exps, TokSet) ->
    case (not (is_list(Exps) andalso Exps =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Exps)) andalso
            al_truthy(begin
                Nm = string:lowercase(al_car(Exps)),
                (maps:is_key(Nm, TokSet) orelse
                    maps:is_key((Mnm ++ "/" ++ Nm), TokSet) orelse
                    maps:is_key(("@t:" ++ Mnm ++ "/" ++ Nm), TokSet))
            end)) of
            true -> true;
            false -> xal_pre_mod_exps_hit_p(Mnm, al_cdr(Exps), TokSet)
        end
    end.

%% True when any public definition name in `pdefs` hits `tok-set`.
% local
% -spec xal_pre_pdefs_hit_p(any(), xal_strset()) -> boolean().
xal_pre_pdefs_hit_p(Pdefs, TokSet) ->
    case (not (is_list(Pdefs) andalso Pdefs =/= [])) of
        true -> nil;
        false -> case (is_list(al_car(Pdefs)) andalso maps:is_key(string:lowercase(al_car(Pdefs)), TokSet)) of
            true -> true;
            false -> xal_pre_pdefs_hit_p(al_cdr(Pdefs), TokSet)
        end
    end.

%% True when cached `.xpu` record `u` exposes any type, module, or public definition referenced in `tok-set`.
% local
% -spec xal_upre_hits_toks_p(any(), xal_strset()) -> boolean().
xal_upre_hits_toks_p(U, TokSet) ->
    case xal_pre_types_hit_p(al_nth(1, U), TokSet) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xal_pre_mods_hit_p(al_nth(2, U), TokSet) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xal_pre_pdefs_hit_p(al_nth(6, U), TokSet)
            end
    end.

%% Build index map `idx -> (cons src upre)` and seed initial macro-active unit indices from verified `.xpu` slices.
% local
% -spec xal_pre_seed_active(xal_strlist(), list(), integer(), #{integer() => any()}, #{integer() => boolean()}, xal_intlist()) -> list().
xal_pre_seed_active(Srcs, Upres, Idx, Umap, Rset, Wl) ->
    case ((Srcs =:= nil orelse Srcs =:= []) orelse (Upres =:= nil orelse Upres =:= [])) of
        true -> al_vec([Umap, Rset, Wl, Idx]);
        false ->
            S = al_car(Srcs),
            U = al_car(Upres),
            Act = ((not al_null(al_nth(3, U))) orelse
                al_pairp(al_nth(4, U)) orelse
                (not al_null(al_nth(5, U))) orelse
                al_pairp(al_nth(7, U))),
            Umap1 = al_put(Umap, Idx, al_cons(S, U)),
            Rset1 = case al_truthy(Act) of
                true -> al_put(Rset, Idx, true);
                false -> Rset
            end,
            Wl1 = case al_truthy(Act) of
                true -> al_cons(Idx, Wl);
                false -> Wl
            end,
            xal_pre_seed_active(al_cdr(Srcs), al_cdr(Upres), al_wrap((Idx + 1)), Umap1, Rset1, Wl1)
    end.

%% Add exact compiler-computed `ext-refs` from a `need-full = nil` `.xpu` slice into `tok-set`.
% local
% -spec xal_pre_add_ext_refs(any(), xal_strset()) -> xal_strset().
xal_pre_add_ext_refs(Refs, TokSet) ->
    case (not (is_list(Refs) andalso Refs =/= [])) of
        true -> TokSet;
        false ->
            xal_pre_add_ext_refs(
                al_cdr(Refs),
                case is_list(al_car(Refs)) of
                    true -> xal_pre_add_tok(al_car(Refs), TokSet);
                    false -> TokSet
                end
            )
    end.

%% Add every symbol occurring anywhere in AST worklist `stk` (including inside quotes, matching `xa-xao-reach-all-ext` line 996) into `tok-set`.
% local
% -spec xal_pre_add_ast_syms(list(), xal_strset()) -> xal_strset().
xal_pre_add_ast_syms(Stk, TokSet) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> TokSet;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
                true -> xal_pre_add_ast_syms(Rem, xal_pre_add_tok(al_str(X), TokSet));
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xal_pre_add_ast_syms([al_car(X) | al_cons(al_cdr(X), Rem)], TokSet);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xal_pre_add_ast_syms(xal_pre_push_vec(X, 0, al_len(X), Rem), TokSet);
                        false -> xal_pre_add_ast_syms(Rem, TokSet)
                    end
                end
            end
    end.

%% Collect imported module names and all symbols inside every `(defmacro ...)` body (for cross-unit macro chains) into `tok-set`.
% local
% -spec xal_pre_add_form_imps_macs(any(), xal_strset()) -> xal_strset().
xal_pre_add_form_imps_macs(Forms, TokSet) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> TokSet;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "import") andalso is_atom(al_car(al_cdr(F))) andalso (not al_null(al_car(al_cdr(F))))) of
                        true -> xal_pre_add_form_imps_macs(
                            al_cdr(Forms),
                            al_put(TokSet, string:lowercase(al_str(al_car(al_cdr(F)))), true)
                        );
                        false -> case (Hn =:= "module") of
                            true -> xal_pre_add_form_imps_macs(al_cdr(Forms), xal_pre_add_form_imps_macs(al_cdr(al_cdr(F)), TokSet));
                            false -> case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(al_cdr(F)))) of
                                true -> xal_pre_add_form_imps_macs(al_cdr(Forms), xal_pre_add_ast_syms([al_cdr(al_cdr(al_cdr(F)))], TokSet));
                                false -> xal_pre_add_form_imps_macs(al_cdr(Forms), TokSet)
                            end
                        end
                    end;
                false -> xal_pre_add_form_imps_macs(al_cdr(Forms), TokSet)
            end
    end.

%% Collect `(import <mod> ...)` names and `defmacro` body symbols of `s` into `tok-set`.
% local
% -spec xal_pre_add_src_imps(string(), xal_strset()) -> xal_strset().
xal_pre_add_src_imps(S, TokSet) ->
    Pr = al_try_parse_lisp(S),
    case (al_at(Pr, 0) =:= ok) of
        true -> xal_pre_add_form_imps_macs(al_at(Pr, 1), TokSet);
        false -> TokSet
    end.

%% Scan tokens of every unit index in `wl` into `tok-set` and check cross-unit filtered-prelude safety `(has-priv, has-sym)`.
%% Units with a complete `.xpu` slice (`need-full = nil`) contribute their exact compiler-computed `ext-refs`
%% plus their imported module names instead of blindly scanning quoted datums (e.g. HTML5 tag lists containing `'main`).
% local
% -spec xal_pre_scan_wl(xal_intlist(), #{integer() => any()}, xal_strset(), boolean(), boolean(), boolean()) -> list().
xal_pre_scan_wl(Wl, Umap, TokSet, SeedP, HasPriv, HasSym) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_vec([true, TokSet, HasPriv, HasSym]);
        false ->
            Ent = maps:get(al_car(Wl), Umap, nil),
            S = al_car(Ent),
            U = al_cdr(Ent),
            Sf = xal_unit_pre_safety(S),
            Hp2 = case HasPriv of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    al_car(al_cdr(Sf))
            end,
            Hs2 = case HasSym of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    al_cdr(al_cdr(Sf))
            end,
            case ((not al_truthy(al_car(Sf))) orelse (al_truthy(Hp2) andalso al_truthy(Hs2))) of
                true -> al_vec([nil, TokSet, true, true]);
                false ->
                    Ts1 = case (al_truthy(SeedP) andalso al_null(al_nth(5, U))) of
                        true -> xal_pre_add_src_imps(S, xal_pre_add_ext_refs(al_nth(7, U), TokSet));
                        false -> xal_pre_scan_toks(S, xal_skip_shebang(S, al_len(S)), al_len(S), TokSet)
                    end,
                    xal_pre_scan_wl(al_cdr(Wl), Umap, Ts1, SeedP, Hp2, Hs2)
            end
    end.

%% Pull any non-`rset` unit `i..n-1` whose `.xpu` intersects `tok-set` into `rset` and `new-wl`.
% local
% -spec xal_pre_pull_deps(integer(), integer(), #{integer() => any()}, xal_strset(), #{integer() => boolean()}, xal_intlist()) -> {#{integer() => boolean()}, xal_intlist()}.
xal_pre_pull_deps(I, N, Umap, TokSet, Rset, NewWl) ->
    case (I >= N) of
        true -> al_cons(Rset, NewWl);
        false -> case maps:is_key(I, Rset) of
            true -> xal_pre_pull_deps(al_wrap((I + 1)), N, Umap, TokSet, Rset, NewWl);
            false -> U = al_cdr(maps:get(I, Umap, nil)),
            case al_truthy(xal_upre_hits_toks_p(U, TokSet)) of
                true -> xal_pre_pull_deps(al_wrap((I + 1)), N, Umap, TokSet, al_put(Rset, I, true), al_cons(I, NewWl));
                false -> xal_pre_pull_deps(al_wrap((I + 1)), N, Umap, TokSet, Rset, NewWl)
            end
        end
    end.

%% Compute the exact fixed-point syntactic token closure `rset`, or nil when all units are relevant or a macro-generator/dynamic-sym is present.
% local
% -spec xal_pre_closure_loop(xal_intlist(), integer(), #{integer() => any()}, xal_strset(), #{integer() => boolean()}, boolean(), boolean(), boolean()) -> any().
xal_pre_closure_loop(Wl, N, Umap, TokSet, Rset, SeedP, HasPriv, HasSym) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true ->
            case (al_len(Rset) < N) of
                true -> Rset;
                false -> nil
            end;
        false ->
            Sc = xal_pre_scan_wl(Wl, Umap, TokSet, SeedP, HasPriv, HasSym),
            case (not al_truthy(al_at(Sc, 0))) of
                true -> nil;
                false ->
                    Pr = xal_pre_pull_deps(0, N, Umap, al_at(Sc, 1), Rset, nil),
                    xal_pre_closure_loop(al_cdr(Pr), N, Umap, al_at(Sc, 1), al_car(Pr), nil, al_at(Sc, 2), al_at(Sc, 3))
            end
    end.

%% Skip one balanced S-expression starting at `(` at index `i`, returning index after matching `)` or -1.
% local
% -spec xal_pre_skip_balanced(string(), integer(), integer(), integer()) -> integer().
xal_pre_skip_balanced(S, I, N, Depth) ->
    case (I >= N) of
        true -> -1;
        false ->
            C = al_at(S, I),
            case al_truthy(xal_is_lisp_ws(C)) of
                true -> xal_pre_skip_balanced(S, bytes_skip_ws(S, I), N, Depth);
                false -> case (C =:= 59) of
                    true -> Nl = bytes_find_byte(S, al_wrap((I + 1)), 10),
                    case (Nl < 0) of
                        true -> -1;
                        false -> xal_pre_skip_balanced(S, al_wrap((Nl + 1)), N, Depth)
                    end;
                    false -> case (C =:= 34) of
                        true -> xal_pre_skip_balanced(S, xal_skip_lisp_str(S, al_wrap((I + 1)), N), N, Depth);
                        false -> case (C =:= 124) of
                            true -> xal_pre_skip_balanced(S, xal_skip_bar_sym(S, al_wrap((I + 1)), N), N, Depth);
                            false -> case (C =:= 40) of
                                true -> xal_pre_skip_balanced(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)));
                                false -> case (C =:= 41) of
                                    true -> case (Depth =< 1) of
                                        true -> al_wrap((I + 1));
                                        false -> xal_pre_skip_balanced(S, al_wrap((I + 1)), N, al_wrap((Depth - 1)))
                                    end;
                                    false -> case ((C =:= 44) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 64)) of
                                        true -> xal_pre_skip_balanced(S, al_wrap((I + 2)), N, Depth);
                                        false -> case al_truthy(xal_is_lisp_delim(C)) of
                                            true -> xal_pre_skip_balanced(S, al_wrap((I + 1)), N, Depth);
                                            false -> {values, E, _Up} = xal_scan_lisp_atom(S, I, N, nil),
                                            xal_pre_skip_balanced(
                                                S,
                                                case (E > I) of
                                                    true -> E;
                                                    false -> al_wrap((I + 1))
                                                end,
                                                N,
                                                Depth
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

%% Strip leading `(xao-pre-types ...)` and `(xao-pre-mods ...)` forms from `raw-pre`, returning remaining `items0` text or nil on parse issue.
% local
% -spec xal_pre_strip_hdrs(string(), integer(), integer()) -> any().
xal_pre_strip_hdrs(S, I, N) ->
    P = bytes_skip_ws(S, I),
    case (P >= N) of
        true -> "";
        false -> case (((al_wrap((P + 15)) =< N) andalso al_truthy(string_eq_at(S, P, "(xao-pre-types "))) orelse
            ((al_wrap((P + 14)) =< N) andalso al_truthy(string_eq_at(S, P, "(xao-pre-mods ")))) of
            true -> End = xal_pre_skip_balanced(S, al_wrap((P + 1)), N, 1),
            case (End < 0) of
                true -> nil;
                false -> xal_pre_strip_hdrs(S, End, N)
            end;
            false -> al_sub(S, P, N)
        end
    end.

%% Build filtered source list (`src_k` when `k` is in `rset`, `""` otherwise) and narrow memo key parts.
% local
% -spec xal_pre_filter_inputs(xal_strlist(), xal_strlist(), integer(), #{integer() => boolean()}, xal_strlist(), xal_strlist()) -> {xal_strlist(), xal_strlist()}.
xal_pre_filter_inputs(Srcs, Shas, Idx, Rset, FsrcsRev, KpartsRev) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> al_cons(lists:reverse(FsrcsRev), lists:reverse(KpartsRev));
        false -> case maps:is_key(Idx, Rset) of
            true -> xal_pre_filter_inputs(
                al_cdr(Srcs),
                al_cdr(Shas),
                al_wrap((Idx + 1)),
                Rset,
                al_cons(al_car(Srcs), FsrcsRev),
                al_cons((al_str(Idx) ++ ":" ++ al_car(Shas)), KpartsRev)
            );
            false -> xal_pre_filter_inputs(
                al_cdr(Srcs),
                al_cdr(Shas),
                al_wrap((Idx + 1)),
                Rset,
                al_cons("", FsrcsRev),
                KpartsRev
            )
        end
    end.

%% Extract or reuse the filtered macro prelude memo over relevant subset `rset`, then splice full `.xpu` types/mods headers.
% local
% !caps: (!io !fs !exec !actors !try)
% -spec xal_prepare_macro_fstats_filtered(#{integer() => boolean()}, list(), list(), xal_strlist(), xal_veclist(), xal_strlist(), xal_strlist(), string(), string(), string(), string(), integer(), string()) -> any().
xal_prepare_macro_fstats_filtered(Rset, AllTypes, AllMods, UserPaths, Fstats, SrcShas, Srcs, CompKey, CacheDir, CompilerBin, Secret, Nw, Ts) ->
    Fi = xal_pre_filter_inputs(Srcs, SrcShas, 0, Rset, nil, nil),
    Fsrcs = al_car(Fi),
    MemoPath = xal_path_join(
        CacheDir,
        ("xmq_" ++ xal_sha256_multi_hex([CompKey | ["xmpq2" | al_cons(al_str(xal_list_len(Srcs)), al_cdr(Fi))]]) ++ ".xmq")
    ),
    Memo = xal_read_authentic(Secret, MemoPath),
    {values, RawPre, Perr} = case (not (Memo =:= nil orelse Memo =:= [])) of
        true -> {values, Memo, nil};
        false ->
            {values, Pt, Err} = xal_extract_macro_prelude(Fsrcs, CompilerBin, CacheDir, Ts),
            case al_truthy(Err) of
                true -> {values, nil, Err};
                false ->
                    Mw = al_try(fun() -> xal_atomic_write_auth_ts(Secret, Pt, MemoPath, 420, "xmq", Ts) end),
                    case ((al_at(Mw, 0) =:= ok) andalso al_truthy(al_at(Mw, 1))) of
                        true -> nil;
                        false -> xal_cleanup_atomic_tmps(MemoPath, "xmq", Ts)
                    end,
                    {values, Pt, nil}
            end
    end,
    case al_truthy(Perr) of
        true -> {values, nil, nil, "", #{}, #{}, Perr};
        false -> case (al_len(RawPre) =:= 0) of
            true -> xal_macro_fstats_from_prelude(
                "",
                UserPaths,
                Fstats,
                SrcShas,
                Srcs,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                Nw,
                Ts
            );
            false -> ItemsTxt = xal_pre_strip_hdrs(RawPre, 0, al_len(RawPre)),
            case (ItemsTxt =:= nil orelse ItemsTxt =:= []) of
                true -> xal_prepare_macro_fstats_full(
                    UserPaths,
                    Fstats,
                    SrcShas,
                    Srcs,
                    CompKey,
                    CacheDir,
                    CompilerBin,
                    Secret,
                    Nw,
                    Ts
                );
                false -> case (al_len(ItemsTxt) =:= 0) of
                    true -> xal_macro_fstats_from_prelude(
                        "",
                        UserPaths,
                        Fstats,
                        SrcShas,
                        Srcs,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Nw,
                        Ts
                    );
                    false -> THdr = case (AllTypes =:= nil orelse AllTypes =:= []) of
                        true -> "";
                        false -> (format_sexp(['xao-pre-types', AllTypes]) ++ "\n")
                    end,
                    MHdr = case (AllMods =:= nil orelse AllMods =:= []) of
                        true -> "";
                        false -> (format_sexp(['xao-pre-mods', AllMods]) ++ "\n")
                    end,
                    PreTxt = bytes_concat([THdr, MHdr, ItemsTxt]),
                    xal_macro_fstats_from_prelude(
                        PreTxt,
                        UserPaths,
                        Fstats,
                        SrcShas,
                        Srcs,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Nw,
                        Ts
                    )
                end
            end
        end
    end.

%% When any manifest file has a defmacro, build or assemble the prelude from cached per-unit slices (falling back to
%% filtered or whole-manifest extraction only when exported macros reference manifest-defined helpers/overrides or macro generators)
%% and expand affected units in parallel (.xme).
% !caps: (!io !fs !exec !actors !try)
xal_prepare_macro_fstats_with(UserPaths, Fstats, SrcMap, CompKey, CacheDir, CompilerBin, Secret, Nw) ->
    {values, HasMac, Herr} = xal_any_has_defmacro_loop_with(Fstats, SrcMap),
    case al_truthy(Herr) of
        true -> {values, nil, nil, nil, "", #{}, #{}, Herr};
        false -> case (HasMac =:= nil orelse HasMac =:= []) of
            true -> {values, UserPaths, Fstats, SrcMap, "", #{}, #{}, nil};
            false -> {values, SrcShas, Srcs, Cerr} = xal_package_unit_srcs_loop_with(Fstats, SrcMap, nil, nil),
            case al_truthy(Cerr) of
                true -> {values, nil, nil, nil, "", #{}, #{}, Cerr};
                false ->
                    Ts = al_str(sys_time_ns()),
                    {values, Ujobs, Uentries} = xal_upre_collect_loop(Fstats, SrcShas, Srcs, CompKey, CacheDir, CompilerBin, Secret, #{}, nil, nil),
                    Uerr = xal_run_compile_jobs(Ujobs, Nw),
                    case (al_truthy(Uerr) andalso (Uerr =:= "__xal_upre_unsupported__")) of
                        true -> {values, EffP, EffF, PreTxt, XmeM, XmeI, Err} = xal_prepare_macro_fstats_full(
                            UserPaths,
                            Fstats,
                            SrcShas,
                            Srcs,
                            CompKey,
                            CacheDir,
                            CompilerBin,
                            Secret,
                            Nw,
                            Ts
                        ),
                        {values, EffP, EffF, case (al_len(PreTxt) =:= 0) of
    true -> SrcMap;
    false -> nil
end, PreTxt, XmeM, XmeI, Err};
                        false -> case al_truthy(Uerr) of
                            true -> {values, nil, nil, nil, "", #{}, #{}, Uerr};
                            false -> {values, Ust, PreTxt_1, Merr, Uinfo} = xal_upre_load_merge_ex(Uentries, Secret, #{}, #{}, nil, #{}, nil, #{}, #{}, nil, nil, nil),
                            case al_truthy(Merr) of
                                true -> {values, nil, nil, nil, "", #{}, #{}, Merr};
                                false -> case (Ust =:= empty) of
                                    true -> {values, UserPaths, Fstats, SrcMap, "", #{}, #{}, nil};
                                    false -> case ((Ust =:= ok) orelse (Ust =:= 'priv-only')) of
                                        true -> {values, EffP_1, EffF_1, Pt, XmeM_1, XmeI_1, Err_1} = xal_macro_fstats_from_prelude(
                                            PreTxt_1,
                                            UserPaths,
                                            Fstats,
                                            SrcShas,
                                            Srcs,
                                            CompKey,
                                            CacheDir,
                                            CompilerBin,
                                            Secret,
                                            Nw,
                                            Ts
                                        ),
                                        {values, EffP_1, EffF_1, nil, Pt, XmeM_1, XmeI_1, Err_1};
                                        false -> Seed = case al_truthy(Uinfo) of
                                            true -> xal_pre_seed_active(Srcs, al_at(Uinfo, 0), 0, #{}, #{}, nil);
                                            false -> nil
                                        end,
                                        Rset = case al_truthy(Seed) of
                                            true ->
                                                xal_pre_closure_loop(
                                                    al_at(Seed, 2),
                                                    al_at(Seed, 3),
                                                    al_at(Seed, 0),
                                                    #{},
                                                    al_at(Seed, 1),
                                                    true,
                                                    nil,
                                                    nil
                                                );
                                            false -> nil
                                        end,
                                        {values, EffP_2, EffF_2, Pt_1, XmeM_2, XmeI_2, Err_2} = case al_truthy(Rset) of
                                            true ->
                                                xal_prepare_macro_fstats_filtered(
                                                    Rset,
                                                    al_at(Uinfo, 1),
                                                    al_at(Uinfo, 2),
                                                    UserPaths,
                                                    Fstats,
                                                    SrcShas,
                                                    Srcs,
                                                    CompKey,
                                                    CacheDir,
                                                    CompilerBin,
                                                    Secret,
                                                    Nw,
                                                    Ts
                                                );
                                            false ->
                                                xal_prepare_macro_fstats_full(
                                                    UserPaths,
                                                    Fstats,
                                                    SrcShas,
                                                    Srcs,
                                                    CompKey,
                                                    CacheDir,
                                                    CompilerBin,
                                                    Secret,
                                                    Nw,
                                                    Ts
                                                )
                                        end,
                                        {values, EffP_2, EffF_2, case (al_len(Pt_1) =:= 0) of
    true -> SrcMap;
    false -> nil
end, Pt_1, XmeM_2, XmeI_2, Err_2}
                                    end
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Path of the authenticated memo of the macro prelude extracted from one exact ordered list of unit sources: the
%% extraction is a pure function of the compiler and those sources, so a plan miss over unchanged sources (warm objects)
%% skips re-parsing every unit in a compiler process.
% -spec xal_prelude_memo_path(string(), string(), xal_strlist()) -> string().
xal_prelude_memo_path(CacheDir, CompKey, SrcShas) ->
    xal_path_join(
        CacheDir,
        ("xmq_" ++ xal_sha256_multi_hex([CompKey | al_cons("xmpq1", SrcShas)]) ++ ".xmq")
    ).

%% Package the unit sources (one quoted string per unit, in manifest order) as the macro-prelude extractor's input.
% -spec xal_package_all_src(xal_strlist(), xal_strlist()) -> string().
xal_package_all_src(Srcs, Acc) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_package_all_src(al_cdr(Srcs), ["\n" | al_cons(format_sexp(al_car(Srcs)), Acc)])
    end.

%% Run the compiler's whole-manifest macro-prelude extraction over the packaged unit sources, returning
%% (values prelude-text nil) or (values nil error).
% !caps: (!fs !exec !try)
% -spec xal_extract_macro_prelude(xal_strlist(), string(), string(), string()) -> any().
xal_extract_macro_prelude(Srcs, CompilerBin, CacheDir, Ts) ->
    AllTmp = xal_path_join(CacheDir, (".tmp_mall_" ++ Ts ++ ".aln")),
    PreTmp = xal_path_join(CacheDir, (".tmp_mpre_out_" ++ Ts ++ ".aln")),
    Wr = al_try(fun() -> bytes_write_file(xal_package_all_src(Srcs, nil), AllTmp, 420) end),
    case (not (al_at(Wr, 0) =:= ok)) of
        true ->
            sys_unlink(AllTmp),
            {values, nil, ("Failed writing macro prelude input: " ++ al_at(Wr, 1))};
        false ->
            Res = sys_exec(
                [
                    CompilerBin,
                    "--call",
                    "xa-xao-macro-prelude-srcs",
                    "--aln-file-arg",
                    AllTmp,
                    "--format-program",
                    "--out",
                    PreTmp
                ],
                ""
            ),
            Rc = al_car(Res),
            sys_unlink(AllTmp),
            case (not (Rc =:= 0)) of
                true ->
                    sys_unlink(PreTmp),
                    {values, nil, bytes_concat(
    [
        "Compiler failed extracting manifest macro prelude (rc=",
        al_str(Rc),
        "):\nstdout: ",
        xal_tail_str(al_car(al_cdr(Res)), 800),
        "\nstderr: ",
        xal_tail_str(al_nth(2, Res), 800)
    ]
)};
                false ->
                    St = sys_stat(PreTmp),
                    case ((St =:= nil orelse St =:= []) orelse (al_car(St) < 0)) of
                        true ->
                            sys_unlink(PreTmp),
                            {values, nil, "Compiler produced no macro prelude output"};
                        false ->
                            Rd = case (al_car(St) =:= 0) of
                                true -> al_vec([ok, ""]);
                                false -> al_try(fun() -> read_file(PreTmp) end)
                            end,
                            sys_unlink(PreTmp),
                            case (not (al_at(Rd, 0) =:= ok)) of
                                true -> {values, nil, ("Failed reading macro prelude output: " ++ al_at(Rd, 1))};
                                false -> case (not (al_at(al_try_parse_lisp(al_at(Rd, 1)), 0) =:= ok)) of
                                    true -> {values, nil, "Compiler produced malformed manifest macro prelude"};
                                    false -> {values, al_at(Rd, 1), nil}
                                end
                            end
                    end
            end
    end.

%% Cache the extracted prelude (.xmp) and expand only the units that use its macros (.xme), in parallel, using narrow per-unit keys.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_macro_fstats_from_prelude(string(), xal_strlist(), xal_veclist(), xal_strlist(), xal_strlist(), string(), string(), string(), string(), integer(), string()) -> any().
xal_macro_fstats_from_prelude(PreTxt, UserPaths, Fstats, SrcShas, Srcs, CompKey, CacheDir, CompilerBin, Secret, Nw, Ts) ->
    case (al_len(PreTxt) =:= 0) of
        true -> {values, UserPaths, Fstats, "", #{}, #{}, nil};
        false ->
            PreSha = xal_sha256_multi_hex([CompKey, "xmac2", PreTxt]),
            PrePath = xal_path_join(CacheDir, ("xmp_" ++ PreSha ++ ".xmp")),
            ExistingPre = xal_read_authentic(Secret, PrePath),
            PreRes = case ((not (ExistingPre =:= nil orelse ExistingPre =:= [])) andalso (ExistingPre =:= PreTxt)) of
                true -> al_vec([ok, true]);
                false -> al_try(fun() -> xal_atomic_write_auth_ts(Secret, PreTxt, PrePath, 420, "xmp", Ts) end)
            end,
            case (not (al_at(PreRes, 0) =:= ok)) of
                true -> xal_cleanup_atomic_tmps(PrePath, "xmp", Ts),
                {values, nil, nil, "", #{}, #{}, ("Failed writing macro prelude cache: " ++ PrePath ++ " (" ++ al_at(PreRes, 1) ++ ")")};
                false -> case (not al_truthy(al_at(PreRes, 1))) of
                    true -> {values, nil, nil, "", #{}, #{}, ("Failed writing macro prelude cache: " ++ PrePath)};
                    false -> Pmset = xal_prelude_macro_names(PreTxt),
                    PreParts = xal_split_prelude(PreTxt, PreSha),
                    Hinfo = xal_pre_hdr_info(PreTxt),
                    HdrCtx = case (Hinfo =:= nil orelse Hinfo =:= []) of
                        true -> nil;
                        false ->
                            Htxt = al_at(Hinfo, 0),
                            Hsha = xal_sha256_multi_hex([CompKey, "xmac2", Htxt]),
                            Hpath = xal_path_join(CacheDir, ("xmp_" ++ Hsha ++ ".xmp")),
                            al_vec([Hpath, Hsha, al_at(Hinfo, 1), Htxt])
                    end,
                    {values, Jobs, Entries, NeedHdr} = xal_xme_collect_loop_ex(
                        Fstats,
                        SrcShas,
                        Srcs,
                        Pmset,
                        PrePath,
                        PreSha,
                        PreParts,
                        HdrCtx,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        #{},
                        nil,
                        nil,
                        nil
                    ),
                    Hres = case (al_truthy(NeedHdr) andalso (not (HdrCtx =:= nil orelse HdrCtx =:= []))) of
                        true ->
                            Hpath_1 = al_at(HdrCtx, 0),
                            Htxt_1 = al_at(HdrCtx, 3),
                            ExH = xal_read_authentic(Secret, Hpath_1),
                            case ((not (ExH =:= nil orelse ExH =:= [])) andalso (ExH =:= Htxt_1)) of
                                true -> al_vec([ok, true]);
                                false -> al_try(fun() -> xal_atomic_write_auth_ts(Secret, Htxt_1, Hpath_1, 420, "xmh", Ts) end)
                            end;
                        false -> al_vec([ok, true])
                    end,
                    case ((not (al_at(Hres, 0) =:= ok)) orelse (not al_truthy(al_at(Hres, 1)))) of
                        true -> case al_truthy(HdrCtx) of
                            true -> xal_cleanup_atomic_tmps(al_at(HdrCtx, 0), "xmh", Ts);
                            false -> nil
                        end,
                        {values, nil, nil, "", #{}, #{}, "Failed writing header-only macro prelude cache"};
                        false -> Jerr = xal_run_compile_jobs(Jobs, Nw),
                        case al_truthy(Jerr) of
                            true -> {values, nil, nil, "", #{}, #{}, Jerr};
                            false ->
                                {values, EffPaths, EffFstats, XmeM, XmeI, Lerr} = xal_xme_load_fstats(Entries, Secret, 0, nil, nil, #{}, #{}),
                                case al_truthy(Lerr) of
                                    true -> {values, nil, nil, "", #{}, #{}, Lerr};
                                    false -> {values, EffPaths, EffFstats, PreTxt, XmeM, XmeI, nil}
                                end
                        end
                    end
                end
            end
    end.

%% Fallback whole-manifest prelude extraction (used only when a unit has cross-unit macro helpers/generators).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_prepare_macro_fstats_full(xal_strlist(), xal_veclist(), xal_strlist(), xal_strlist(), string(), string(), string(), string(), integer(), string()) -> any().
xal_prepare_macro_fstats_full(UserPaths, Fstats, SrcShas, Srcs, CompKey, CacheDir, CompilerBin, Secret, Nw, Ts) ->
    MemoPath = xal_prelude_memo_path(CacheDir, CompKey, SrcShas),
    Memo = xal_read_authentic(Secret, MemoPath),
    case (not (Memo =:= nil orelse Memo =:= [])) of
        true ->
            xal_macro_fstats_from_prelude(
                Memo,
                UserPaths,
                Fstats,
                SrcShas,
                Srcs,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                Nw,
                Ts
            );
        false ->
            {values, PreTxt, Perr} = xal_extract_macro_prelude(Srcs, CompilerBin, CacheDir, Ts),
            case al_truthy(Perr) of
                true -> {values, nil, nil, "", #{}, #{}, Perr};
                false ->
                    Mw = al_try(fun() -> xal_atomic_write_auth_ts(Secret, PreTxt, MemoPath, 420, "xmq", Ts) end),
                    case ((al_at(Mw, 0) =:= ok) andalso al_truthy(al_at(Mw, 1))) of
                        true -> nil;
                        false -> xal_cleanup_atomic_tmps(MemoPath, "xmq", Ts)
                    end,
                    xal_macro_fstats_from_prelude(
                        PreTxt,
                        UserPaths,
                        Fstats,
                        SrcShas,
                        Srcs,
                        CompKey,
                        CacheDir,
                        CompilerBin,
                        Secret,
                        Nw,
                        Ts
                    )
            end
    end.

%% When any manifest file has a defmacro, extract (or reuse per-unit slices) shared macro prelude (.xmp) and expand only
%% affected units in parallel (.xme).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_prepare_macro_fstats(xal_strlist(), xal_veclist(), string(), string(), string(), string(), integer()) -> any().
xal_prepare_macro_fstats(UserPaths, Fstats, CompKey, CacheDir, CompilerBin, Secret, Nw) ->
    {values, EffP, EffF, _Sm, PreTxt, XmeM, XmeI, Err} = xal_prepare_macro_fstats_with(UserPaths, Fstats, nil, CompKey, CacheDir, CompilerBin, Secret, Nw),
    {values, EffP, EffF, PreTxt, XmeM, XmeI, Err}.

%% Compute each unit's obj-id, externs + XIF1 slice, and content cache key, keeping authenticated hit .xao2 bytes in raws-map and queuing parallel 'user' compile jobs for misses.
% !caps: (!fs-ro !try)
xal_plan_user_objs(OrigPaths, Paths, Hashes, Sizes, Sums, Idx, CompilerBin, CompilerKey, CacheDir, Secret, Gmap, Umap, Cmap, ModSigMap, GlobalDeclsH16, Ictx, TgtTag, UsedIds, X2pathsRev, JobsRev, Uhits, Umisses, RawsMap) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> al_vec([lists:reverse(X2pathsRev), lists:reverse(JobsRev), Uhits, Umisses, RawsMap]);
        false ->
            OrigPath = al_car(OrigPaths),
            SrcPath = al_car(Paths),
            SrcH16 = al_car(Hashes),
            SrcSz = al_car(Sizes),
            Sum = al_car(Sums),
            BaseId = ("o" ++ xal_hash8(OrigPath) ++ "_"),
            ObjId = case maps:is_key(BaseId, UsedIds) of
                true -> (BaseId ++ al_str(Idx) ++ "_");
                false -> BaseId
            end,
            Nused = al_put(UsedIds, ObjId, true),
            Cbin = al_at(Sum, 5),
            Pbin = al_at(Sum, 10),
            Ibin = al_at(Sum, 6),
            Xms = xal_xif_mods_for(Idx, Cbin, Pbin, Ibin, Ictx),
            Xcbin = case (al_len(al_at(Xms, 2)) =:= 0) of
                true -> Cbin;
                false -> (Cbin ++ al_at(Xms, 2))
            end,
            ExtsRaw = case (al_len(Ibin) =:= 0) of
                true -> xal_collect_externs_bin(Xcbin, 0, al_len(Xcbin), Gmap, Umap, Cmap, nil);
                false ->
                    SelfSigs = xal_collect_tbin_set(al_at(Sum, 4), 0, al_len(al_at(Sum, 4)), #{}),
                    Em0 = xal_collect_externs_map(Xcbin, 0, al_len(Xcbin), Gmap, Umap, Cmap, #{}),
                    Em1 = xal_collect_import_externs(Ibin, 0, al_len(Ibin), ModSigMap, SelfSigs, Em0),
                    xal_map_to_alist(maps:keys(Em1), Em1, nil)
            end,
            Selfrec = maps:get(Idx, al_at(Ictx, 0), nil),
            Exts = xal_sort_by_car_str(
                xal_xif_drop_self(
                    xal_tgen_add_externs(ExtsRaw, al_at(Xms, 3)),
                    xal_xif_self_names(al_at(Selfrec, 2), #{}),
                    nil
                )
            ),
            ExtBytes = (xal_format_externs(Exts) ++ xal_xif_items_with_pins(xal_xif_text_of(Xms, Xcbin, Ictx), xal_xif_pin_for(Ictx, Idx))),
            KeyParts = case (al_len(GlobalDeclsH16) =:= 0) of
                true -> [CompilerKey, "xif5", ObjId, SrcH16, ExtBytes];
                false -> [CompilerKey, "xif5", ObjId, SrcH16, ExtBytes, GlobalDeclsH16]
            end,
            Key16 = xal_hash16_multi(KeyParts),
            RawStem = xal_strip_ext(xal_path_basename(OrigPath)),
            Stem = xal_safe_stem(RawStem, ("eng" ++ al_str(Idx))),
            X2path = xal_path_join(CacheDir, (Stem ++ "_" ++ Key16 ++ ".xao2")),
            RawHit = xal_read_authentic(Secret, X2path),
            case al_truthy(RawHit) of
                true ->
                    xal_plan_user_objs(
                        al_cdr(OrigPaths),
                        al_cdr(Paths),
                        al_cdr(Hashes),
                        al_cdr(Sizes),
                        al_cdr(Sums),
                        al_wrap((Idx + 1)),
                        CompilerBin,
                        CompilerKey,
                        CacheDir,
                        Secret,
                        Gmap,
                        Umap,
                        Cmap,
                        ModSigMap,
                        GlobalDeclsH16,
                        Ictx,
                        TgtTag,
                        Nused,
                        al_cons(X2path, X2pathsRev),
                        JobsRev,
                        al_wrap((Uhits + 1)),
                        Umisses,
                        al_put(RawsMap, X2path, RawHit)
                    );
                false ->
                    TcMode = case (is_list(TgtTag) andalso TgtTag =/= []) of
                        true -> al_cdr(TgtTag);
                        false -> ""
                    end,
                    RealTgt = case (is_list(TgtTag) andalso TgtTag =/= []) of
                        true -> al_car(TgtTag);
                        false -> TgtTag
                    end,
                    Job = al_vec([
                        user,
                        CompilerBin,
                        SrcPath,
                        ObjId,
                        al_vec([Stem, ExtBytes, CacheDir, Idx, SrcH16, OrigPath, RealTgt, TcMode]),
                        X2path,
                        SrcSz,
                        Secret
                    ]),
                    xal_plan_user_objs(
                        al_cdr(OrigPaths),
                        al_cdr(Paths),
                        al_cdr(Hashes),
                        al_cdr(Sizes),
                        al_cdr(Sums),
                        al_wrap((Idx + 1)),
                        CompilerBin,
                        CompilerKey,
                        CacheDir,
                        Secret,
                        Gmap,
                        Umap,
                        Cmap,
                        ModSigMap,
                        GlobalDeclsH16,
                        Ictx,
                        TgtTag,
                        Nused,
                        al_cons(X2path, X2pathsRev),
                        al_cons(Job, JobsRev),
                        Uhits,
                        al_wrap((Umisses + 1)),
                        RawsMap
                    )
            end
    end.

%% Plan all manifest user .xao2 objects using merged signatures, module index, global decl hash, and XIF1 context, returning hit raw bytes in raws-map.
% !caps: (!fs-ro !try)
xal_plan_all_objs(OrigPaths, Paths, Hashes, Sizes, Sums, Cfg, RawsMap) ->
    Gmap = al_at(Cfg, 3),
    Umap = al_at(Cfg, 4),
    Cmap = al_at(Cfg, 5),
    TgtTag = al_vec_get_or(Cfg, 8, nil),
    ModSigMap = xal_build_mod_sig_map(Sums, Gmap, Umap, Cmap),
    Gdecls = xal_collect_global_decls_h16(Sums, nil, nil),
    R = xal_plan_user_objs(
        OrigPaths,
        Paths,
        Hashes,
        Sizes,
        Sums,
        0,
        al_at(Cfg, 0),
        al_at(Cfg, 1),
        al_at(Cfg, 2),
        al_at(Cfg, 6),
        Gmap,
        Umap,
        Cmap,
        ModSigMap,
        Gdecls,
        al_at(Cfg, 7),
        TgtTag,
        #{},
        nil,
        nil,
        0,
        0,
        RawsMap
    ),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3), al_at(R, 4)}.

%% Convert nanoseconds to rounded tenths of a millisecond for build timing summaries.
% -spec xal_ns_to_ms10(integer()) -> integer().
xal_ns_to_ms10(Ns) ->
    al_wrap(al_div(al_wrap((Ns + 50000)), 100000)).

%% Format tenths of a millisecond as '<whole>.<frac>'.
% -spec xal_fmt_ms10(integer()) -> string().
xal_fmt_ms10(Ms10) ->
    (al_str(al_wrap(al_div(Ms10, 10))) ++ "." ++ al_str(al_mod(Ms10, 10))).

%% Clean up an unused preflight staging directory when a build aborts before ELF publication.
% !caps: !exec
xal_cleanup_stage_info(StageInfo) ->
    case (al_truthy(StageInfo) andalso (al_at(StageInfo, 0) =:= stage)) of
        true -> xal_rm_empty_stage(al_at(StageInfo, 1));
        false -> nil
    end.

%% Abort a build: drop the preflight staging dir (if any) and return `(values nil err)`.
% local
% !caps: !exec
xal_fail_staged(StageInfo, Err) ->
    xal_cleanup_stage_info(StageInfo),
    {values, nil, Err}.

%% Shared load+link tail for both plan-hit fast path and full incremental build path
% !caps: (!io !fs !exec !actors !try)
xal_finish_build_staged(AllX2s, VerifiedRaws, RawsMap, Meta, TTot0, ScanNs, CompNs, StageInfo) ->
    OutElf = al_at(Meta, 0),
    ManifestPath = al_at(Meta, 1),
    CompilerBin = al_at(Meta, 2),
    CacheDir = al_at(Meta, 3),
    NUser = al_at(Meta, 4),
    IncludeStdlib = al_at(Meta, 5),
    Hits = al_at(Meta, 6),
    MissesTot = al_at(Meta, 7),
    Uhits = al_at(Meta, 8),
    Umisses = al_at(Meta, 9),
    RtHit = al_at(Meta, 10),
    StdHit = al_at(Meta, 11),
    Nw = al_at(Meta, 12),
    BssSize = al_at(Meta, 13),
    TLoad0 = sys_time_ns(),
    EffStage = case (al_truthy(StageInfo) andalso (al_at(StageInfo, 0) =:= priv)) of
        true -> al_vec([priv, al_at(StageInfo, 1), al_str(sys_time_ns())]);
        false -> StageInfo
    end,
    {values, Loaded, Lerr} = xal_load_xao2_seq_map(al_at(Meta, 14), AllX2s, VerifiedRaws, RawsMap, nil),
    case al_truthy(Lerr) of
        true -> xal_fail_staged(StageInfo, Lerr);
        false ->
            RtObj = al_put(al_car(Loaded), 2, true),
            AllObjs = al_cons(RtObj, al_cdr(Loaded)),
            LoadNs = al_wrap((sys_time_ns() - TLoad0)),
            TLink0 = sys_time_ns(),
            {values, Lstats, Lkerr} = xal_link_xao_objects_staged(AllObjs, OutElf, BssSize, Nw, EffStage),
            case al_truthy(Lkerr) of
                true -> xal_fail_staged(StageInfo, Lkerr);
                false ->
                    LinkNs = al_wrap((sys_time_ns() - TLink0)),
                    TotNs = al_wrap((sys_time_ns() - TTot0)),
                    {values, al_vec([
    OutElf,
    ManifestPath,
    CompilerBin,
    CacheDir,
    xal_list_len(AllObjs),
    NUser,
    IncludeStdlib,
    Hits,
    MissesTot,
    Uhits,
    Umisses,
    RtHit,
    StdHit,
    xal_ns_to_ms10(ScanNs),
    xal_ns_to_ms10(CompNs),
    xal_ns_to_ms10(LoadNs),
    xal_ns_to_ms10(LinkNs),
    xal_ns_to_ms10(TotNs),
    al_at(Lstats, 1),
    al_at(Lstats, 2),
    al_at(Lstats, 3),
    al_at(Lstats, 5),
    al_at(Lstats, 6),
    al_at(Lstats, 7),
    al_at(Lstats, 8)
]), nil}
            end
    end.

%% Main incremental build entry: returns (values stats-vec err-or-nil)
%% Reap temp files orphaned by a killed link: ONLY regular, user-owned, non-symlink files named
%% `.tmp_*` directly inside the validated cache dir and older than ALIEN_XAO_TMP_AGE_MIN minutes
%% (default 60; a non-numeric value falls back to 60). Live links keep their temps younger than that.
% -spec xal_reap_stale_tmps_script() -> string().
xal_reap_stale_tmps_script() ->
    ("age=${ALIEN_XAO_TMP_AGE_MIN:-60}; case \"$age\" in ''|*[!0-9]*) age=60;; esac; " ++ "if xp_bsd; then (cd -P -- \"$directory\" && /usr/bin/find . ! -name . -prune -type f -user \"$me\" " ++ "-name '.tmp_*' -mmin \"+$age\" -exec /bin/rm -f -- {} +) 2>/dev/null || true; else " ++ "/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" " ++ "-name '.tmp_*' -mmin \"+$age\" -delete 2>/dev/null || true; fi; ").

%% Remove cache files of the pre-SHA-256 formats (exact names this tool used to generate, never produced by
%% the current formats): `_sigs_v1..v5.bin`, `_plan_v1.bin`, `<stem>_<16 hex>.xao2` (current objects carry a 64-hex
%% key, so the last `_` is followed by 64 hex digits and cannot match), `xif_<16 hex>.xif`, `xme_<16 hex>.xme`.
%% Every file this tool ever wrote carries an HMAC sidecar `<file>.mac`, so a name match alone is not enough: an
%% old-format file is removed ONLY together with its regular, user-owned, non-symlink sidecar (look-alike user files
%% without a sidecar stay), and an old-format sidecar whose data file is gone is removed as an orphan.
%% Regular, user-owned, non-symlink files directly inside the validated cache dir only.
% -spec xal_reap_old_format_script() -> string().
xal_reap_old_format_script() ->
    ("(if xp_bsd; then cd -P -- \"$directory\" || exit 1; set -- -E . ! -name . -prune -type f -user \"$me\"; else " ++ "set -- \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 -type f -user \"$me\" -regextype posix-extended; fi; " ++ "/usr/bin/find \"$@\" -regex '.*/(_sigs_v[1-5][.]bin|_plan_v1[.]bin|[^/]+_[0-9a-f]{16}[.]xao2|xif_[0-9a-f]{16}[.]xif|xme_[0-9a-f]{16}[.]xme)([.]mac)?' " ++ "-exec /bin/sh -c 'for f; do case \"$f\" in " ++ "*.mac) d=${f%.mac}; if [ ! -e \"$d\" ] && [ ! -L \"$d\" ]; then /bin/rm -f -- \"$f\"; fi;; " ++ "*) m=\"$f.mac\"; if [ -f \"$m\" ] && [ ! -L \"$m\" ] && [ -O \"$m\" ]; then /bin/rm -f -- \"$f\" \"$m\"; fi;; " ++ "esac; done' _ {} +) 2>/dev/null || true; ").

%% Return true if string `s` contains `rem` consecutive lowercase hex bytes starting at `i`.
xal_hex_run_p(S, I, Rem) ->
    case (Rem =< 0) of
        true -> true;
        false ->
            B = al_at(S, I),
            case (((B >= 48) andalso (B =< 57)) orelse ((B >= 97) andalso (B =< 102))) of
                true -> xal_hex_run_p(S, al_wrap((I + 1)), al_wrap((Rem - 1)));
                false -> nil
            end
    end.

%% Return true if `s` has `_<16 lowercase hex>` immediately before `end` (matching legacy 16-hex cache keys, not 64-hex SHA-256 keys).
xal_legacy_hex16_before_p(S, End) ->
    case (End >= 18) of
        true ->
            case (al_at(S, al_wrap((End - 17))) =:= 95) of
                true ->
                    xal_hex_run_p(S, al_wrap((End - 16)), 16);
                false -> nil
            end;
        false -> nil
    end.

%% Test whether a filename matches a pre-SHA-256 legacy cache file (_sigs_v1..5, _plan_v1, or _<16 hex>.{xao2,xif,xme}[.mac]).
xal_may_be_legacy_entry_p(Name) ->
    N = al_len(Name),
    case ((N >= 12) andalso
        al_truthy(string_eq_at(Name, 0, "_sigs_v")) andalso
        (al_at(Name, 7) >= 49) andalso
        (al_at(Name, 7) =< 53)) of
        true -> true;
        false -> case ((N >= 12) andalso al_truthy(string_eq_at(Name, 0, "_plan_v1.bin"))) of
            true -> true;
            false -> case ((N >= 23) andalso al_truthy(string_eq_at(Name, al_wrap((N - 5)), ".xao2"))) of
                true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 5)));
                false -> case ((N >= 27) andalso al_truthy(string_eq_at(Name, al_wrap((N - 9)), ".xao2.mac"))) of
                    true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 9)));
                    false -> case ((N >= 22) andalso al_truthy(string_eq_at(Name, al_wrap((N - 4)), ".xif"))) of
                        true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 4)));
                        false -> case ((N >= 26) andalso al_truthy(string_eq_at(Name, al_wrap((N - 8)), ".xif.mac"))) of
                            true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 8)));
                            false -> case ((N >= 22) andalso al_truthy(string_eq_at(Name, al_wrap((N - 4)), ".xme"))) of
                                true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 4)));
                                false -> case ((N >= 26) andalso al_truthy(string_eq_at(Name, al_wrap((N - 8)), ".xme.mac"))) of
                                    true -> xal_legacy_hex16_before_p(Name, al_wrap((N - 8)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Scan sys-readdir entries of a cache directory to decide whether stale-.tmp_ or legacy-format reaping is needed.
xal_scan_reap_needs_loop(Ents, NeedTmp, NeedOld) ->
    case ((Ents =:= nil orelse Ents =:= []) orelse (al_truthy(NeedTmp) andalso al_truthy(NeedOld))) of
        true -> {values, NeedTmp, NeedOld};
        false ->
            Nm = al_car(Ents),
            Nt = case NeedTmp of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_len(Nm) >= 5) of true -> string_eq_at(Nm, 0, ".tmp_"); false -> nil end
            end,
            No = case NeedOld of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xal_may_be_legacy_entry_p(Nm)
            end,
            xal_scan_reap_needs_loop(al_cdr(Ents), Nt, No)
    end.

%% Inspect a directory natively with sys-readdir to skip unnecessary reap find subprocesses on clean caches.
% !caps: (!fs-ro !try)
xal_cache_reap_needs(Dir) ->
    Rd = al_try(fun() -> sys_readdir(Dir) end),
    case (al_at(Rd, 0) =:= ok) of
        true -> xal_scan_reap_needs_loop(al_at(Rd, 1), nil, nil);
        false -> {values, true, true}
    end.

%% POSIX shell snippet verifying every direct child of $directory is a regular, user-owned, non-group/world-writable, nlink==1 file
%% using one batched stat call (<=200 entries) with automatic /usr/bin/find fallback for large directories or concurrent races.
xal_check_cache_entries_script() ->
    ("_ce_find() { if xp_bsd; then for _ce in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " ++ "[ -e \"$_ce\" ] || [ -L \"$_ce\" ] || continue; _cs=$(st '%u %a %h %F' \"$_ce\") || return 1; _ce_check || return 1; done; return 0; fi; " ++ "bad=$(/usr/bin/find \"$directory\" -ignore_readdir_race -mindepth 1 -maxdepth 1 \\( ! -type f -o ! -uid \"$me\" -o -perm /022 -o -links +1 \\) -print -quit); [ -z \"$bad\" ]; }; " ++ "_ce_check() ( _nl=$(printf '\\n_'); _nl=${_nl%_}; " ++ "set -f; IFS=$_nl; for _ln in $_cs; do " ++ "_eu=${_ln%% *}; _r=${_ln#* }; _ea=${_r%% *}; _r=${_r#* }; _eh=${_r%% *}; _ef=${_r#* }; " ++ "[ \"$_eu\" = \"$me\" ] && [ $((0$_ea & 022)) -eq 0 ] && [ \"$_eh\" = 1 ] && " ++ "{ [ \"$_ef\" = 'regular file' ] || [ \"$_ef\" = 'regular empty file' ]; } || exit 1; " ++ "done; ); " ++ "set --; _cnt=0; _over=0; for _e in \"$directory\"/* \"$directory\"/.[!.]* \"$directory\"/..?*; do " ++ "[ -e \"$_e\" ] || [ -L \"$_e\" ] || continue; _cnt=$((_cnt+1)); if [ \"$_cnt\" -gt 200 ]; then _over=1; break; fi; " ++ "set -- \"$@\" \"$_e\"; done; if [ \"$_over\" -eq 1 ]; then _ce_find; elif [ $# -gt 0 ]; then " ++ "if _cs=$(st '%u %a %h %F' \"$@\" 2>/dev/null); then _ce_check; else _ce_find; fi; fi; ").

%% Tail-recursively scan a string for disallowed ASCII control bytes (NUL..US or DEL).
xal_has_bad_ctrl_loop(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case ((al_at(S, I) < 32) orelse (al_at(S, I) =:= 127)) of
            true -> true;
            false -> xal_has_bad_ctrl_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Return true if a path contains unsafe ASCII control bytes.
xal_has_bad_ctrl_p(S) ->
    case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> xal_has_bad_ctrl_loop(S, 0, al_len(S))
    end.

%% Check whether a path is non-empty and begins with '/'.
xal_abs_path_p(P) ->
    ((not (P =:= nil orelse P =:= [])) andalso (al_len(P) > 0) andalso (al_at(P, 0) =:= 47)).

%% Check whether a path segment list contains "." or ".." dot segments.
xal_has_dot_seg_p(Segs) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> nil;
        false -> case ((al_car(Segs) =:= ".") orelse (al_car(Segs) =:= "..")) of
            true -> true;
            false -> xal_has_dot_seg_p(al_cdr(Segs))
        end
    end.

%% Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK); an entry that cannot be probed
%% (EACCES, ENOTDIR, ELOOP) counts as one, so prefix walks over user-supplied cache paths fail closed.
% !caps: (!fs-ro !try)
xal_lstat_symlink_p(P) ->
    St = xal_lstat_or_err(P),
    ((St =:= err) orelse
        ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960))).

%% Check via sys-stat whether a path exists and resolves to a directory.
% !caps: (!fs-ro !try)
xal_dir_p(P) ->
    St = xal_stat_quiet(P),
    ((not (St =:= nil orelse St =:= [])) andalso (not al_null(al_nth(3, St)))).

%% Compare needle bytes against haystack starting at byte offset pos.
xal_match_at_loop(Hay, Pos, Needle, J, Nlen) ->
    case (J >= Nlen) of
        true -> true;
        false -> case (al_at(Hay, al_wrap((Pos + J))) =:= al_at(Needle, J)) of
            true -> xal_match_at_loop(Hay, Pos, Needle, al_wrap((J + 1)), Nlen);
            false -> nil
        end
    end.

%% Scan NUL-delimited KEY=VAL entries in /proc/self/environ for an exact variable name match.
xal_proc_env_find_loop(Buf, Pos, N, Name, Nlen) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Nul = bytes_find_byte(Buf, Pos, 0),
            End = case (Nul < 0) of
                true -> N;
                false -> Nul
            end,
            Elen = al_wrap((End - Pos)),
            case ((Elen > Nlen) andalso
                (al_at(Buf, al_wrap((Pos + Nlen))) =:= 61) andalso
                al_truthy(xal_match_at_loop(Buf, Pos, Name, 0, Nlen))) of
                true -> al_cons(true, al_sub(Buf, al_wrap((Pos + al_wrap((Nlen + 1)))), End));
                false -> xal_proc_env_find_loop(Buf, al_wrap((End + 1)), N, Name, Nlen)
            end
    end.

%% Look up an environment variable via /proc/self/environ without forking, falling back to /bin/sh if procfs is absent.
% !caps: (!fs-ro !exec !try)
xal_getenv(Name) ->
    Pr = al_try(fun() -> read_file("/proc/self/environ") end),
    case (al_at(Pr, 0) =:= ok) of
        true ->
            Buf = al_at(Pr, 1),
            Hit = xal_proc_env_find_loop(Buf, 0, al_len(Buf), Name, al_len(Name)),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> nil;
                false -> al_cdr(Hit)
            end;
        false ->
            ShCmd = "case \"$1\" in ''|[!A-Za-z_]*|*[!A-Za-z0-9_]*) exit 2;; esac; eval \"if [ \\\"\\${$1+x}\\\" = x ]; then printf '%s' \\\"\\$$1\\\"; exit 0; else exit 1; fi\"",
            Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
            case (al_nth(0, Ex) =:= 0) of
                true -> al_nth(1, Ex);
                false -> nil
            end
    end.

%% Read physical current working directory via sys-getcwd under xa-try, returning nil on failure.
% !caps: (!fs-ro !try)
xal_current_dir() ->
    R = al_try(fun() -> sys_getcwd() end),
    case ((al_at(R, 0) =:= ok) andalso al_truthy(xal_abs_path_p(al_at(R, 1)))) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Iteratively resolve path segments via sys-lstat and sys-readlink up to 40 symlink hops (matching readlink -f);
%% a component that cannot be probed resolves to nil like a missing one.
% !caps: (!fs-ro !try)
xal_realpath_f_loop(Cur, Segs, Hops, WantDir) ->
    case (Hops > 40) of
        true -> nil;
        false -> case (Segs =:= nil orelse Segs =:= []) of
            true -> case (al_truthy(WantDir) andalso
                al_truthy(begin
                    St = xal_lstat_quiet(Cur),
                    ((St =:= nil orelse St =:= []) orelse al_null(al_nth(3, St)))
                end)) of
                true -> nil;
                false -> Cur
            end;
            false -> Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xal_realpath_f_loop(Cur, Rem, Hops, WantDir);
                false -> case (Seg =:= "..") of
                    true -> Cst = xal_lstat_quiet(Cur),
                    case ((Cst =:= nil orelse Cst =:= []) orelse al_null(al_nth(3, Cst))) of
                        true -> nil;
                        false -> xal_realpath_f_loop(xal_abs_parent(Cur), Rem, Hops, WantDir)
                    end;
                    false -> Next = case (Cur =:= "/") of
                        true -> ("/" ++ Seg);
                        false -> (Cur ++ "/" ++ Seg)
                    end,
                    St_1 = xal_lstat_quiet(Next),
                    case ((not (St_1 =:= nil orelse St_1 =:= [])) andalso ((al_nth(2, St_1) band 61440) =:= 40960)) of
                        true -> Tgt = xal_readlink_quiet(Next),
                        case ((Tgt =:= nil orelse Tgt =:= []) orelse
                            (al_len(Tgt) =:= 0) orelse
                            al_truthy(xal_has_bad_ctrl_p(Tgt))) of
                            true -> nil;
                            false ->
                                Ttrail = ((al_len(Tgt) > 1) andalso (al_at(Tgt, al_wrap((al_len(Tgt) - 1))) =:= 47)),
                                Nwant = case (Rem =:= nil orelse Rem =:= []) of
                                    true -> case WantDir of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Ttrail end;
                                    false -> WantDir
                                end,
                                Tsegs = xal_split_segs(Tgt),
                                Base = case al_truthy(xal_abs_path_p(Tgt)) of
                                    true -> "/";
                                    false -> Cur
                                end,
                                xal_realpath_f_loop(Base, (Tsegs ++ Rem), al_wrap((Hops + 1)), Nwant)
                        end;
                        false -> case (Rem =:= nil orelse Rem =:= []) of
                            true -> case (al_truthy(WantDir) andalso ((St_1 =:= nil orelse St_1 =:= []) orelse al_null(al_nth(3, St_1)))) of
                                true -> nil;
                                false -> Next
                            end;
                            false -> case ((not (St_1 =:= nil orelse St_1 =:= [])) andalso (not al_null(al_nth(3, St_1)))) of
                                true -> xal_realpath_f_loop(Next, Rem, Hops, WantDir);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Resolve canonical absolute path via native syscalls without forking, or return nil on failure.
% !caps: (!fs-ro !try)
xal_realpath_f(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse
        (al_len(Path) =:= 0) orelse
        al_truthy(xal_has_bad_ctrl_p(Path))) of
        true -> nil;
        false ->
            WantDir = ((al_len(Path) > 1) andalso (al_at(Path, al_wrap((al_len(Path) - 1))) =:= 47)),
            AbsP = case al_truthy(xal_abs_path_p(Path)) of
                true -> Path;
                false ->
                    Cwd = xal_current_dir(),
                    case (Cwd =:= nil orelse Cwd =:= []) of
                        true -> nil;
                        false -> xal_path_join(Cwd, Path)
                    end
            end,
            case (AbsP =:= nil orelse AbsP =:= []) of
                true -> nil;
                false -> xal_realpath_f_loop("/", xal_split_segs(AbsP), 0, WantDir)
            end
    end.

%% Return POSIX logical CWD ($PWD when valid existing dir resolving to physical CWD, else physical CWD) or nil.
% !caps: (!fs-ro !exec !try)
xal_logical_cwd() ->
    Phys = xal_current_dir(),
    case (Phys =:= nil orelse Phys =:= []) of
        true -> nil;
        false ->
            PwdRaw = xal_getenv("PWD"),
            case ((not (PwdRaw =:= nil orelse PwdRaw =:= [])) andalso
                al_truthy(xal_abs_path_p(PwdRaw)) andalso
                (not al_truthy(xal_has_bad_ctrl_p(PwdRaw)))) of
                true ->
                    PwdClean = xal_strip_trail_slashes(PwdRaw),
                    case ((not al_truthy(xal_has_dot_seg_p(xal_split_segs(PwdClean)))) andalso
                        al_truthy(xal_dir_p(PwdClean)) andalso
                        (xal_realpath_f(PwdClean) =:= Phys)) of
                        true -> PwdClean;
                        false -> Phys
                    end;
                false -> Phys
            end
    end.

%% Only the protected Apple /tmp and /var aliases can be crossed by a writable cache path.
% local
% !caps: !exec
% -spec xal_os_link_p(string()) -> boolean().
xal_os_link_p(Path) ->
    (((Path =:= "/tmp") orelse (Path =:= "/var")) andalso
        (al_car(sys_exec(["/bin/sh", "-c", (xal_bsd_host_script() ++ "os_lnk \"$1\""), "_", Path], "")) =:= 0)).

%% Incrementally walk an absolute path's segments with a normalized prefix stack, lstat-checking every pushed component before any '..' can pop it.
% !caps: (!fs-ro !exec !try)
xal_walk_abs_symlink_stack(Segs, Stk) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> nil;
        false ->
            Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xal_walk_abs_symlink_stack(Rem, Stk);
                false -> case (Seg =:= "..") of
                    true -> xal_walk_abs_symlink_stack(
                        Rem,
                        case (Stk =:= nil orelse Stk =:= []) of
                            true -> nil;
                            false -> al_cdr(Stk)
                        end
                    );
                    false -> Next = case (Stk =:= nil orelse Stk =:= []) of
                        true -> ("/" ++ Seg);
                        false -> (al_car(Stk) ++ "/" ++ Seg)
                    end,
                    case (not al_truthy(xal_lstat_symlink_p(Next))) of
                        true -> xal_walk_abs_symlink_stack(Rem, al_cons(Next, Stk));
                        false -> case al_truthy(xal_os_link_p(Next)) of
                            true -> xal_walk_abs_symlink_stack(Rem, [("/private" ++ Next), "/private"]);
                            false -> Next
                        end
                    end
                end
            end
    end.

%% Check every incrementally-pushed prefix of an absolute path so ghost/../sym/.. traversal cannot bypass symlink checks.
% !caps: (!fs-ro !exec !try)
xal_check_abs_symlink_hit(AbsPath) ->
    xal_walk_abs_symlink_stack(xal_split_segs(AbsPath), nil).

%% Walk every prefix of a writable cache path (expanding logical $PWD for relative paths) and return the first symlink found.
% !caps: (!fs-ro !exec !try)
xal_path_symlink_hit(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse (al_len(Path) =:= 0)) of
        true -> nil;
        false -> case al_truthy(xal_has_bad_ctrl_p(Path)) of
            true -> Path;
            false -> P = xal_strip_trail_slashes(Path),
            case al_truthy(xal_abs_path_p(P)) of
                true -> xal_check_abs_symlink_hit(P);
                false ->
                    Lcwd = xal_logical_cwd(),
                    case (Lcwd =:= nil orelse Lcwd =:= []) of
                        true -> Path;
                        false -> xal_check_abs_symlink_hit(xal_path_join(Lcwd, P))
                    end
            end
        end
    end.

%% Verify symlink-free prefixes, ancestor ownership/permissions, and 0700 private cache directory integrity, then reap stale temps and legacy cache files.
% !caps: (!fs-ro !exec !try)
xal_prepare_cache_dir(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse
        (al_len(Path) =:= 0) orelse
        al_truthy(xal_has_bad_ctrl_p(Path)) orelse
        (not al_null(xal_path_symlink_hit(Path)))) of
        true -> nil;
        false ->
            Cpath = xal_strip_trail_slashes(Path),
            Lst = xal_lstat_or_err(Cpath),
            case ((Lst =:= err) orelse (al_truthy(Lst) andalso ((al_nth(2, Lst) band 61440) =:= 40960))) of
                true -> nil;
                false ->
                    {values, NeedTmp, NeedOld} = case (al_truthy(Lst) andalso al_truthy(al_nth(3, Lst))) of
                        true -> xal_cache_reap_needs(Cpath);
                        false -> {values, nil, nil}
                    end,
                    Check = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " ++ xal_bsd_host_script() ++ xal_bsd_stat_script() ++ xal_bsd_realpath_script() ++ xal_chk_pfx_script() ++ "chk_pfx \"$1\"; [ ! -L \"$1\" ]; directory=$(_rp_m \"$1\"); chk_pfx \"$directory\"; " ++ xal_sh_me_script() ++ xal_check_ancestors_script() ++ "[ -d \"$directory\" ] || _mkdir \"$directory\"; chk_pfx \"$directory\"; [ ! -L \"$directory\" ]; " ++ "_ds=$(st '%u %a' \"$directory\"); set -- $_ds; [ \"$1\" = \"$me\" ]; { [ \"$2\" = 700 ] || [ \"$2\" = 2700 ]; }; " ++ xal_check_cache_entries_script() ++ case al_truthy(NeedTmp) of
    true -> xal_reap_stale_tmps_script();
    false -> ""
end ++ case al_truthy(NeedOld) of
    true -> xal_reap_old_format_script();
    false -> ""
end ++ "printf %s \"$directory\""),
                    Res = sys_exec(["/bin/sh", "-c", Check, "_", Cpath], ""),
                    case (al_car(Res) =:= 0) of
                        true -> al_car(al_cdr(Res));
                        false -> nil
                    end
            end
    end.

%% Strip trailing '/' bytes from a non-root path.
xal_strip_trail_slashes_loop(P, Hi) ->
    case ((Hi > 1) andalso (al_at(P, al_wrap((Hi - 1))) =:= 47)) of
        true -> xal_strip_trail_slashes_loop(P, al_wrap((Hi - 1)));
        false -> al_sub(P, 0, Hi)
    end.

%% Return path with redundant trailing '/' characters removed while preserving "/".
xal_strip_trail_slashes(P) ->
    N = al_len(P),
    case (N =< 1) of
        true -> P;
        false -> xal_strip_trail_slashes_loop(P, N)
    end.

%% Tail-recursively split a POSIX path string on '/' into non-empty segments.
xal_split_segs_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(case (I > Start) of
    true -> al_cons(al_sub(S, Start, I), Acc);
    false -> Acc
end);
        false -> case (al_at(S, I) =:= 47) of
            true -> Acc2 = case (I > Start) of
                true -> al_cons(al_sub(S, Start, I), Acc);
                false -> Acc
            end,
            xal_split_segs_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Acc2);
            false -> xal_split_segs_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Split a POSIX path on '/' into non-empty components.
xal_split_segs(S) ->
    xal_split_segs_loop(S, 0, al_len(S), 0, nil).

%% Pop the last segment of an absolute canonical path, clamping at "/".
xal_abs_parent(Cur) ->
    N = al_len(Cur),
    case (N =< 1) of
        true -> "/";
        false ->
            Idx = xal_rfind_byte(Cur, 47, al_wrap((N - 1))),
            case (Idx =< 0) of
                true -> "/";
                false -> al_sub(Cur, 0, Idx)
            end
    end.

%% Walk canonical path segments via sys-lstat and sys-readlink (up to 40 symlink hops), matching realpath -m; a
%% component that cannot be probed (EACCES, ENOTDIR, ELOOP) yields nil, so callers take the /bin/sh fallback.
% !caps: (!fs-ro !try)
xal_realpath_m_loop(Cur, Segs, Hops) ->
    case (Hops > 40) of
        true -> nil;
        false -> case (Segs =:= nil orelse Segs =:= []) of
            true -> Cur;
            false -> Seg = al_car(Segs),
            Rem = al_cdr(Segs),
            case ((Seg =:= "") orelse (Seg =:= ".")) of
                true -> xal_realpath_m_loop(Cur, Rem, Hops);
                false -> case (Seg =:= "..") of
                    true -> xal_realpath_m_loop(xal_abs_parent(Cur), Rem, Hops);
                    false -> NextP = case (Cur =:= "/") of
                        true -> ("/" ++ Seg);
                        false -> (Cur ++ "/" ++ Seg)
                    end,
                    St = xal_lstat_or_err(NextP),
                    case (St =:= err) of
                        true -> nil;
                        false -> case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960)) of
                            true -> Target = xal_readlink_quiet(NextP),
                            case ((Target =:= nil orelse Target =:= []) orelse
                                (al_len(Target) =:= 0) orelse
                                al_truthy(xal_has_nul_p(Target, 0, al_len(Target)))) of
                                true -> nil;
                                false ->
                                    Base = case (al_at(Target, 0) =:= 47) of
                                        true -> "/";
                                        false -> Cur
                                    end,
                                    xal_realpath_m_loop(Base, (xal_split_segs(Target) ++ Rem), al_wrap((Hops + 1)))
                            end;
                            false -> xal_realpath_m_loop(NextP, Rem, Hops)
                        end
                    end
                end
            end
        end
    end.

%% Canonicalize path using native syscalls without forking (matching realpath -m), returning nil on symlink loop, NUL,
%% an unreadable working directory, or a component that cannot be probed.
% !caps: (!fs-ro !try)
xal_realpath_missing(Path) ->
    case ((Path =:= nil orelse Path =:= []) orelse
        (al_len(Path) =:= 0) orelse
        al_truthy(xal_has_nul_p(Path, 0, al_len(Path)))) of
        true -> nil;
        false ->
            AbsP = case (al_at(Path, 0) =:= 47) of
                true -> Path;
                false ->
                    Cwd = xal_current_dir(),
                    case ((Cwd =:= nil orelse Cwd =:= []) orelse (al_len(Cwd) =:= 0)) of
                        true -> nil;
                        false -> case (Cwd =:= "/") of
                            true -> ("/" ++ Path);
                            false -> (Cwd ++ "/" ++ Path)
                        end
                    end
            end,
            case (AbsP =:= nil orelse AbsP =:= []) of
                true -> nil;
                false -> xal_realpath_m_loop("/", xal_split_segs(AbsP), 0)
            end
    end.

%% Natively compute (values out_r out_p out_d) matching xal-sh-resolve-out-script without forking.
% !caps: (!fs-ro !try)
xal_resolve_out_native(Out) ->
    case ((Out =:= nil orelse Out =:= []) orelse (al_len(Out) =:= 0)) of
        true -> {values, nil, nil, nil};
        false ->
            OutR = xal_realpath_missing(Out),
            case (OutR =:= nil orelse OutR =:= []) of
                true -> {values, nil, nil, nil};
                false ->
                    Tpath = xal_strip_trail_slashes(Out),
                    Tn = al_len(Tpath),
                    Sl = xal_rfind_byte(Tpath, 47, al_wrap((Tn - 1))),
                    case (Tpath =:= "/") of
                        true -> {values, OutR, "/", "/"};
                        false -> case (Sl >= 0) of
                            true -> D = case (Sl =:= 0) of
                                true -> "/";
                                false -> al_sub(Tpath, 0, Sl)
                            end,
                            B = al_sub(Tpath, al_wrap((Sl + 1)), Tn),
                            OutP = xal_realpath_missing(D),
                            case (OutP =:= nil orelse OutP =:= []) of
                                true -> {values, nil, nil, nil};
                                false ->
                                    OutD = case ((al_len(B) =:= 0) orelse (B =:= ".")) of
                                        true -> OutP;
                                        false -> case (B =:= "..") of
                                            true -> xal_realpath_missing((OutP ++ "/.."));
                                            false -> case (OutP =:= "/") of
                                                true -> ("/" ++ B);
                                                false -> (OutP ++ "/" ++ B)
                                            end
                                        end
                                    end,
                                    case (OutD =:= nil orelse OutD =:= []) of
                                        true -> {values, nil, nil, nil};
                                        false -> {values, OutR, OutP, OutD}
                                    end
                            end;
                            false -> case ((Tpath =:= ".") orelse (Tpath =:= "..")) of
                                true -> OutP_1 = xal_realpath_missing("."),
                                case (OutP_1 =:= nil orelse OutP_1 =:= []) of
                                    true -> {values, nil, nil, nil};
                                    false -> {values, OutR, OutP_1, OutR}
                                end;
                                false -> OutP_2 = xal_realpath_missing("."),
                                case (OutP_2 =:= nil orelse OutP_2 =:= []) of
                                    true -> {values, nil, nil, nil};
                                    false ->
                                        {values, OutR, OutP_2, case (OutP_2 =:= "/") of
    true -> ("/" ++ Tpath);
    false -> (OutP_2 ++ "/" ++ Tpath)
end}
                                end
                            end
                        end
                    end
            end
    end.

%% Check whether canonical path a equals or lies inside canonical directory b.
xal_in_dir_p(A, B) ->
    La = al_len(A),
    Lb = al_len(B),
    case (A =:= B) of
        true -> true;
        false -> case (B =:= "/") of
            true -> true;
            false -> case ((La > Lb) andalso al_truthy(string_eq_at(A, 0, B)) andalso (al_at(A, Lb) =:= 47)) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Return true only if both stat records exist and match on size, mtime, mode, and is-dir (necessary condition for hardlink -ef).
xal_stat_may_be_ef_p(St1, St2) ->
    ((not (St1 =:= nil orelse St1 =:= [])) andalso
        (not (St2 =:= nil orelse St2 =:= [])) andalso
        (al_car(St1) =:= al_car(St2)) andalso
        (al_car(al_cdr(St1)) =:= al_car(al_cdr(St2))) andalso
        (al_nth(2, St1) =:= al_nth(2, St2)) andalso
        (al_nth(3, St1) =:= al_nth(3, St2))).

%% Read /proc/self/environ under xa-try, returning the raw NUL-delimited buffer or nil.
% !caps: (!fs-ro !try)
xal_read_proc_env() ->
    R = al_try(fun() -> read_file("/proc/self/environ") end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Scan a NUL-delimited /proc/self/environ buffer for 'KEY=' and return its value or nil.
xal_env_get_loop(Buf, Pos, N, Pfx, Plen) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Nul = bytes_find_byte(Buf, Pos, 0),
            End = case (Nul < 0) of
                true -> N;
                false -> Nul
            end,
            Nxt = case (Nul < 0) of
                true -> N;
                false -> al_wrap((Nul + 1))
            end,
            case ((al_wrap((End - Pos)) >= Plen) andalso al_truthy(string_eq_at(Buf, Pos, Pfx))) of
                true -> al_sub(Buf, al_wrap((Pos + Plen)), End);
                false -> xal_env_get_loop(Buf, Nxt, N, Pfx, Plen)
            end
    end.

%% Look up an environment variable name in a /proc/self/environ buffer, returning nil if absent.
xal_env_get(EnvBuf, Name) ->
    case (EnvBuf =:= nil orelse EnvBuf =:= []) of
        true -> nil;
        false ->
            Pfx = (Name ++ "="),
            xal_env_get_loop(EnvBuf, 0, al_len(EnvBuf), Pfx, al_len(Pfx))
    end.

%% Derive (values key-file-path explicit-p) from /proc/self/environ matching xal-cache-secret-script.
xal_default_key_from_env(EnvBuf) ->
    Akf = xal_env_get(EnvBuf, "ALIEN_XAO_KEY_FILE"),
    case (al_truthy(Akf) andalso (al_len(Akf) > 0)) of
        true -> {values, Akf, true};
        false ->
            Xdg = xal_env_get(EnvBuf, "XDG_CONFIG_HOME"),
            case (al_truthy(Xdg) andalso (al_len(Xdg) > 0)) of
                true -> {values, (Xdg ++ "/alien/xao-cache.key"), nil};
                false ->
                    Hm = xal_env_get(EnvBuf, "HOME"),
                    case (al_truthy(Hm) andalso (al_len(Hm) > 0)) of
                        true -> {values, (Hm ++ "/.config/alien/xao-cache.key"), nil};
                        false -> {values, nil, nil}
                    end
            end
    end.

%% Strip trailing LF bytes from a key file read natively so it matches POSIX $(cat -- "$kf").
xal_trim_trail_lf(S, Hi) ->
    case ((Hi > 0) andalso (al_at(S, al_wrap((Hi - 1))) =:= 10)) of
        true -> xal_trim_trail_lf(S, al_wrap((Hi - 1)));
        false -> al_sub(S, 0, Hi)
    end.

%% Return the POSIX shell snippet canonicalizing --out-elf into target realpath (out_r), parent realpath (out_p), and symlink-preserving path (out_d).
% -spec xal_sh_resolve_out_script() -> string().
xal_sh_resolve_out_script() ->
    (xal_bsd_host_script() ++ xal_bsd_realpath_script() ++ "[ -n \"$out\" ] || exit 2; " ++ "out_r=$(_rp_m \"$out\") || exit 2; t=$out; while [ \"${t%/}\" != \"$t\" ] && [ \"$t\" != \"/\" ]; do t=${t%/}; done; " ++ "case \"$t\" in /) out_p=/; out_d=/ ;; */*) d=${t%/*}; d=${d:-/}; b=${t##*/}; out_p=$(_rp_m \"$d\") || exit 2; " ++ "case \"$b\" in ''|.) out_d=$out_p ;; ..) out_d=$(_rp_m \"$out_p/..\") || exit 2 ;; *) out_d=${out_p%/}/$b ;; esac ;; " ++ ".|..) out_p=$(_rp_m .) || exit 2; out_d=$out_r ;; *) out_p=$(_rp_m .) || exit 2; out_d=${out_p%/}/$t ;; esac; ").

%% Turn a tagged cache-alias probe result (key:/plan:/cache:/stage:) into a clear error message.
% -spec xal_format_cache_alias(string()) -> string().
xal_format_cache_alias(Raw) ->
    case ((al_len(Raw) >= 4) andalso (al_sub(Raw, 0, 4) =:= "key:")) of
        true -> ("XAO output aliases the XAO cache key file: " ++ al_sub(Raw, 4, al_len(Raw)));
        false -> case ((al_len(Raw) >= 5) andalso (al_sub(Raw, 0, 5) =:= "plan:")) of
            true -> ("XAO output aliases the XAO cache plan file: " ++ al_sub(Raw, 5, al_len(Raw)));
            false -> case ((al_len(Raw) >= 6) andalso (al_sub(Raw, 0, 6) =:= "cache:")) of
                true -> ("XAO output aliases the XAO cache directory or a file inside it: " ++ al_sub(Raw, 6, al_len(Raw)));
                false -> case ((al_len(Raw) >= 6) andalso (al_sub(Raw, 0, 6) =:= "stage:")) of
                    true -> ("XAO output aliases the XAO private staging directory: " ++ al_sub(Raw, 6, al_len(Raw)));
                    false -> ("XAO output aliases an XAO cache path: " ++ Raw)
                end
            end
        end
    end.

%% Shell fallback for xal-output-cache-alias used only on symlink loops, missing /proc/self/environ, or hardlink stat collisions.
% !caps: !exec
xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir) ->
    Check = ("out=$1; cdir=$2; kf=$3; pf=$4; sdir=$5; " ++ xal_sh_resolve_out_script() ++ "in_dir() { [ \"$1\" = \"$2\" ] && return 0; case \"$2\" in /) return 0;; *) case \"$1\" in \"$2\"/*) return 0;; esac;; esac; return 1; }; " ++ "same_p() { [ \"$out\" -ef \"$1\" ] && return 0; r=$(_rp_m \"$1\") || exit 2; [ \"$out_r\" = \"$r\" ] || [ \"$out_d\" = \"$r\" ]; }; " ++ "if [ -z \"$kf\" ]; then " ++ "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; " ++ "elif [ -n \"${XDG_CONFIG_HOME:-}\" ]; then kf=$XDG_CONFIG_HOME/alien/xao-cache.key; " ++ "elif [ -n \"${HOME:-}\" ]; then kf=$HOME/.config/alien/xao-cache.key; fi; fi; " ++ "if [ -n \"$kf\" ] && same_p \"$kf\"; then printf 'key:%s' \"$kf\" || exit 2; exit 0; fi; " ++ "if [ -n \"$pf\" ] && same_p \"$pf\"; then printf 'plan:%s' \"$pf\" || exit 2; exit 0; fi; " ++ "if [ -n \"$cdir\" ]; then cr=$(_rp_m \"$cdir\") || exit 2; " ++ "if [ \"$out\" -ef \"$cdir\" ] || in_dir \"$out_r\" \"$cr\" || in_dir \"$out_d\" \"$cr\" || in_dir \"$out_p\" \"$cr\"; then printf 'cache:%s' \"$cr\" || exit 2; exit 0; fi; fi; " ++ "if [ -n \"$sdir\" ]; then sr=$(_rp_m \"$sdir\") || exit 2; " ++ "if [ \"$out\" -ef \"$sdir\" ] || in_dir \"$out_r\" \"$sr\" || in_dir \"$out_d\" \"$sr\" || in_dir \"$out_p\" \"$sr\"; then printf 'stage:%s' \"$sr\" || exit 2; exit 0; fi; fi; " ++ "exit 1"),
    Res = sys_exec(
        [
            "/bin/sh",
            "-c",
            Check,
            "_",
            Output,
            case (CacheDir =:= nil orelse CacheDir =:= []) of
                true -> "";
                false -> CacheDir
            end,
            case (KeyPath =:= nil orelse KeyPath =:= []) of
                true -> "";
                false -> KeyPath
            end,
            case (PlanPath =:= nil orelse PlanPath =:= []) of
                true -> "";
                false -> PlanPath
            end,
            case (StagingDir =:= nil orelse StagingDir =:= []) of
                true -> "";
                false -> StagingDir
            end
        ],
        ""
    ),
    case (al_car(Res) =:= 0) of
        true -> {values, xal_format_cache_alias(al_car(al_cdr(Res))), nil};
        false -> case (al_car(Res) =:= 1) of
            true -> {values, nil, nil};
            false -> {values, nil, "Cannot check XAO output against XAO cache paths"}
        end
    end.

%% Check whether a single target path aliases output natively (returns 'yes, 'no, or 'fallback for hardlink/symlink-loop).
% !caps: (!fs-ro !try)
xal_native_same_p(OutR, OutD, OutSt, Target) ->
    Tr = xal_realpath_missing(Target),
    case (Tr =:= nil orelse Tr =:= []) of
        true -> fallback;
        false -> case ((OutR =:= Tr) orelse (OutD =:= Tr)) of
            true -> yes;
            false -> case (al_truthy(OutSt) andalso al_truthy(xal_stat_may_be_ef_p(OutSt, xal_stat_quiet(Target)))) of
                true -> fallback;
                false -> no
            end
        end
    end.

%% Check whether a directory target aliases or encloses output natively (returns (values 'yes|'no|'fallback canon-dir)).
% !caps: (!fs-ro !try)
xal_native_in_dir_p(OutR, OutP, OutD, OutSt, Dir) ->
    Dr = xal_realpath_missing(Dir),
    case (Dr =:= nil orelse Dr =:= []) of
        true -> {values, fallback, nil};
        false -> case (al_truthy(xal_in_dir_p(OutR, Dr)) orelse
            al_truthy(xal_in_dir_p(OutD, Dr)) orelse
            al_truthy(xal_in_dir_p(OutP, Dr))) of
            true -> {values, yes, Dr};
            false -> case (al_truthy(OutSt) andalso al_truthy(xal_stat_may_be_ef_p(OutSt, xal_stat_quiet(Dir)))) of
                true -> {values, fallback, Dr};
                false -> {values, no, Dr}
            end
        end
    end.

%% Refuse --out-elf aliasing the cache key file, plan file, cache dir (or any path inside it),
%% or the private staging dir: natively with zero forks, falling back to /bin/sh only on symlink loops or hardlink stat collisions.
% !caps: (!fs-ro !exec !try)
xal_output_cache_alias(Output, CacheDir, KeyPath, PlanPath, StagingDir) ->
    {values, OutR, OutP, OutD} = xal_resolve_out_native(Output),
    case (OutR =:= nil orelse OutR =:= []) of
        true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
        false ->
            EnvBuf = case ((KeyPath =:= nil orelse KeyPath =:= []) orelse (al_len(KeyPath) =:= 0)) of
                true -> xal_read_proc_env();
                false -> nil
            end,
            Kf = case (al_truthy(KeyPath) andalso (al_len(KeyPath) > 0)) of
                true -> KeyPath;
                false -> case (EnvBuf =:= nil orelse EnvBuf =:= []) of
                    true -> nil;
                    false -> {values, Dkf, _Exp} = xal_default_key_from_env(EnvBuf),
                    case Dkf of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end
                end
            end,
            case (Kf =:= nil orelse Kf =:= []) of
                true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
                false ->
                    OutSt = xal_stat_quiet(Output),
                    Kres = case (al_len(Kf) > 0) of
                        true -> xal_native_same_p(OutR, OutD, OutSt, Kf);
                        false -> no
                    end,
                    case (Kres =:= yes) of
                        true -> {values, xal_format_cache_alias(("key:" ++ Kf)), nil};
                        false -> case (Kres =:= fallback) of
                            true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
                            false -> Pres = case (al_truthy(PlanPath) andalso (al_len(PlanPath) > 0)) of
                                true -> xal_native_same_p(OutR, OutD, OutSt, PlanPath);
                                false -> no
                            end,
                            case (Pres =:= yes) of
                                true -> {values, xal_format_cache_alias(("plan:" ++ PlanPath)), nil};
                                false -> case (Pres =:= fallback) of
                                    true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
                                    false -> {values, Cres, Cr} = case (al_truthy(CacheDir) andalso (al_len(CacheDir) > 0)) of
                                        true -> xal_native_in_dir_p(OutR, OutP, OutD, OutSt, CacheDir);
                                        false -> {values, no, nil}
                                    end,
                                    case (Cres =:= yes) of
                                        true -> {values, xal_format_cache_alias(("cache:" ++ Cr)), nil};
                                        false -> case (Cres =:= fallback) of
                                            true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
                                            false -> {values, Sres, Sr} = case (al_truthy(StagingDir) andalso (al_len(StagingDir) > 0)) of
                                                true -> xal_native_in_dir_p(OutR, OutP, OutD, OutSt, StagingDir);
                                                false -> {values, no, nil}
                                            end,
                                            case (Sres =:= yes) of
                                                true -> {values, xal_format_cache_alias(("stage:" ++ Sr)), nil};
                                                false -> case (Sres =:= fallback) of
                                                    true -> xal_output_cache_alias_sh(Output, CacheDir, KeyPath, PlanPath, StagingDir);
                                                    false -> {values, nil, nil}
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

%% Check in bounded argv batches (falling back to size 1 on E2BIG) whether --out-elf aliases any build input file.
% !caps: !exec
% -spec xal_output_input_alias_loop(string(), xal_strlist(), integer()) -> any().
xal_output_input_alias_loop(Output, Inputs, BatchSize) ->
    case (Inputs =:= nil orelse Inputs =:= []) of
        true -> {values, nil, nil};
        false ->
            {values, Batch, Remaining} = xal_split_prefix(Inputs, BatchSize, nil),
            Check = ("out=$1; shift; " ++ xal_sh_resolve_out_script() ++ case al_pairp(al_cdr(Batch)) of
    true -> ("check_batch() { resolved=$(_rp_m \"$@\" && printf .) || return; " ++ "nl='\n'; alias=; for input do case $resolved in *\"$nl\"*) ;; *) return;; esac; " ++ "in_r=${resolved%%\"$nl\"*}; resolved=${resolved#*\"$nl\"}; " ++ "if [ -z \"$alias\" ] && { [ \"$out\" -ef \"$input\" ] || [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; }; then alias=$input; fi; " ++ "done; [ \"$resolved\" = . ] || return; [ -n \"$alias\" ] || exit 1; printf %s \"$alias\" || exit 2; exit 0; }; " ++ "check_batch \"$@\"; ");
    false -> ""
end ++ "for input do if [ \"$out\" -ef \"$input\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; " ++ "in_r=$(_rp_m \"$input\") || exit 2; if [ \"$out_r\" = \"$in_r\" ] || [ \"$out_d\" = \"$in_r\" ]; then printf %s \"$input\" || exit 2; exit 0; fi; done; exit 1"),
            Res = sys_exec(["/bin/sh" | ["-c" | [Check | ["_" | al_cons(Output, Batch)]]]], ""),
            case (al_car(Res) =:= 0) of
                true -> {values, al_car(al_cdr(Res)), nil};
                false -> case (al_car(Res) =:= 1) of
                    true -> xal_output_input_alias_loop(Output, Remaining, BatchSize);
                    false -> case al_pairp(al_cdr(Batch)) of
                        true -> xal_output_input_alias_loop(Output, Inputs, 1);
                        false -> {values, nil, "Cannot check XAO output against build inputs"}
                    end
                end
            end
    end.

%% Scan input paths natively against resolved output path, collecting only hardlink stat-collision candidates for shell -ef verification.
% !caps: (!fs-ro !try)
xal_output_input_alias_native_loop(Inputs, OutR, OutD, OutSt, NeedEf) ->
    case (Inputs =:= nil orelse Inputs =:= []) of
        true -> {values, nil, lists:reverse(NeedEf), nil};
        false ->
            Inp = al_car(Inputs),
            InR = xal_realpath_missing(Inp),
            case (InR =:= nil orelse InR =:= []) of
                true -> {values, nil, Inputs, true};
                false -> case ((OutR =:= InR) orelse (OutD =:= InR)) of
                    true -> {values, Inp, nil, nil};
                    false -> case (al_truthy(OutSt) andalso al_truthy(xal_stat_may_be_ef_p(OutSt, xal_stat_quiet(Inp)))) of
                        true -> xal_output_input_alias_native_loop(al_cdr(Inputs), OutR, OutD, OutSt, al_cons(Inp, NeedEf));
                        false -> xal_output_input_alias_native_loop(al_cdr(Inputs), OutR, OutD, OutSt, NeedEf)
                    end
                end
            end
    end.

%% Verify --out-elf does not alias the compiler binary, manifest, or any manifest source file (zero forks unless hardlink stat match or symlink loop).
% !caps: (!fs-ro !exec !try)
xal_output_input_alias(Output, Inputs) ->
    {values, OutR, _OutP, OutD} = xal_resolve_out_native(Output),
    case (OutR =:= nil orelse OutR =:= []) of
        true -> xal_output_input_alias_loop(Output, Inputs, 16);
        false ->
            {values, Hit, NeedEf, FullFb} = xal_output_input_alias_native_loop(Inputs, OutR, OutD, xal_stat_quiet(Output), nil),
            case al_truthy(Hit) of
                true -> {values, Hit, nil};
                false -> case al_truthy(FullFb) of
                    true -> xal_output_input_alias_loop(Output, Inputs, 16);
                    false -> case (NeedEf =:= nil orelse NeedEf =:= []) of
                        true -> {values, nil, nil};
                        false -> xal_output_input_alias_loop(Output, Inputs, 16)
                    end
                end
            end
    end.

%% Normalize target triples (x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios,
%% aarch64-apple-ios-sim, x86_64-pc-windows-msvc) or return nil on invalid targets.
% -spec xal_norm_target(string()) -> any().
xal_norm_target(Tgt) ->
    case ((Tgt =:= "x86_64-linux") orelse (Tgt =:= "x86-64-linux")) of
        true -> "x86_64-linux";
        false -> case ((Tgt =:= "aarch64-linux") orelse
            (Tgt =:= "arm64-linux") orelse
            (Tgt =:= "aarch64") orelse
            (Tgt =:= "arm64")) of
            true -> "aarch64-linux";
            false -> case ((Tgt =:= "aarch64-apple-darwin") orelse
                (Tgt =:= "arm64-darwin") orelse
                (Tgt =:= "macos-arm64") orelse
                (Tgt =:= "arm64-apple-darwin")) of
                true -> "aarch64-apple-darwin";
                false -> case ((Tgt =:= "aarch64-apple-ios") orelse (Tgt =:= "arm64-ios") orelse (Tgt =:= "arm64-apple-ios")) of
                    true -> "aarch64-apple-ios";
                    false -> case ((Tgt =:= "aarch64-apple-ios-sim") orelse
                        (Tgt =:= "arm64-ios-sim") orelse
                        (Tgt =:= "arm64-apple-ios-sim")) of
                        true -> "aarch64-apple-ios-sim";
                        false -> case ((Tgt =:= "x86_64-pc-windows-msvc") orelse
                            (Tgt =:= "x86-64-pc-windows-msvc") orelse
                            (Tgt =:= "x86-64-windows") orelse
                            (Tgt =:= "x86_64-windows") orelse
                            (Tgt =:= "win64")) of
                            true -> "x86_64-pc-windows-msvc";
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

