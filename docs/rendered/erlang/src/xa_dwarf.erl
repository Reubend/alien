% [Alien pure view (erlang) | 191 fns, 0 structs | 7 effectful]
-module(alien_mod).
-export([xa_dw_u8/1, xa_dw_u16/1, xa_dw_u32/1, xa_dw_u64/1, xa_dw_cstr/1, xa_dw_uleb/1, xa_dw_sleb_rev/2, xa_dw_sleb/1, xa_dw_join/1, xa_dw_pad/2, xa_dw_zeros/1, xa_dw_zeros_loop/2, xa_dw_prefix_p/2, xa_dw_digits/2, xa_dw_digits_loop/4, xa_dw_skip_ws/3, xa_dw_skip_delim/4, xa_dw_skip_datum/4, xa_dw_unbar/4, xa_dw_read_sym/3, xa_dw_read_def_name/3, xa_dw_def_head_p/1, xa_dw_decl_head_p/1, xa_dw_struct_names/3, xa_dw_struct_fields/4, xa_dw_add_names/4, xa_dw_form_entries/7, xa_dw_data_names/4, xa_dw_variant_names/3, xa_dw_impl_entries/4, xa_dw_impl_methods/6, xa_dw_scan_module/5, xa_dw_scan_top/6, xa_dw_offs_lines/5, xa_dw_lines_map/4, xa_dw_scan_source/3, xa_dw_forms_offs/2, xa_dw_forms_lines/3, xa_dw_ents_offs/2, xa_dw_ents_names/2, xa_dw_ents_lines/3, xa_dw_off_line_map/3, xa_dw_fn_label_p/1, xa_dw_lbl_addr/1, xa_dw_code_labels/5, xa_dw_fid_names/3, xa_dw_chunk_split/1, xa_dw_lam_owners/2, xa_dw_lam_key/2, xa_dw_user_name/3, xa_dw_strip_lam/3, xa_dw_strip_twin/1, xa_dw_line_key/1, xa_dw_seed_kind/1, xa_dw_primary_label/2, xa_dw_str_less_p/3, xa_dw_rt_line/3, xa_dw_fn_records/4, xa_dw_user_fl/2, xa_dw_get2/3, xa_dw_rec_fid/1, xa_dw_known_fids/2, xa_dw_below/3, xa_dw_above/2, xa_dw_form_between/3, xa_dw_fallback_line/4, xa_dw_with_line/2, xa_dw_fill_pass/6, xa_dw_name_lines/2, xa_dw_fill_lines/2, xa_dw_scan_sources/1, xa_dw_scan_files/5, xa_dw_min_pos/2, xa_dw_rt_entries/5, xa_dw_scan_rt_source/4, xa_dw_scan_rt_sources/4, xa_dw_norm_path/1, xa_dw_norm_segs/4, xa_dw_norm_join/2, xa_dw_norm_all/2, xa_dw_resolve_maps/3, xa_dw_map_find/2, xa_dw_dir_prefix_p/2, xa_dw_map_path/2, xa_dw_map_all/3, xa_dw_rel_all/3, xa_dw_display/1, xa_dw_producer/0, xa_dw_lang/0, xa_dw_strtab_new/0, xa_dw_strtab_add/2, xa_dw_strtab_bytes/1, xa_dw_mod_pfx/3, xa_dw_resolve_alias/4, xa_dw_field_ty/3, xa_dw_builtin_ty_p/1, xa_dw_texpr_sym_p/4, xa_dw_all_field_ty_p/2, xa_dw_list_items/4, xa_dw_tparams_map/2, xa_dw_untyped_items/2, xa_dw_struct_field_specs/9, xa_dw_make_field_recs/4, xa_dw_data_struct_specs/7, xa_dw_form_structs/8, xa_dw_tdecl_form/6, xa_dw_tdecl_mod/5, xa_dw_tdecl_top/4, xa_dw_scan_structs_mod/7, xa_dw_scan_structs_top/6, xa_dw_read_texts/2, xa_dw_tdecl_texts/2, xa_dw_scan_structs_texts/4, xa_dw_dedup_structs/3, xa_dw_scan_structs/1, xa_dw_abbrev/0, xa_dw_one_base_type/7, xa_dw_base_types_st/5, xa_dw_struct_members/7, xa_dw_struct_types_st/9, xa_dw_collect_inl_callees_kids/3, xa_dw_collect_inl_callees/3, xa_dw_all_inl_callees/4, xa_dw_abstract_subs_st/9, xa_dw_param_ty/2, xa_dw_param_loc/1, xa_dw_param_dies/4, xa_dw_var_dies/4, xa_dw_inl_dies_kids/2, xa_dw_inl_dies/3, xa_dw_subprogram_die/2, xa_dw_inl_ranges/2, xa_dw_range_overlaps_p/3, xa_dw_filter_var_blocks/3, xa_dw_subprogram_die_kids/7, xa_dw_subprogram_dies/8, xa_dw_cu_info/7, xa_dw_runs/4, xa_dw_ranges/2, xa_dw_aranges/2, xa_dw_aranges_tuples/2, xa_dw_line_close/1, xa_dw_line_row_at/4, xa_dw_line_row/2, xa_dw_rows_from/2, xa_dw_stmt_rows/4, xa_dw_line_rows/4, xa_dw_line_files/2, xa_dw_line/3, xa_dw_debug_sections/8, xa_dw_sec/11, xa_dw_shstrtab/4, xa_dw_shdr/2, xa_dw_place/4, xa_dw_shdrs/3, xa_dw_symtab/5, xa_dw_fn_syms/2, xa_dw_label_syms/4, xa_dw_patch_ehdr/4, xa_dw_assemble/2, xa_dw_butlast/2, xa_dw_last/1, xa_dw_set_data/2, xa_dw_word_str/1, xa_dw_pvec_str/7, xa_dw_chunk_str/1, xa_dw_flatten/4, xa_dwarf_finish_elf/5, xa_dw_filter_user/3, xa_dw_cfi_funcs/3, xa_dw_x64_ffi_pro_p/4, xa_dw_x64_ffi_find_pro/4, xa_dw_x64_ffi_bit/1, xa_dw_x64_ffi_merge/2, xa_dw_x64_ffi_body/2, xa_dw_x64_ffi_emit_cm/4, xa_dw_x64_ffi_emit_rule/5, xa_dw_x64_ffi_edge/5, xa_dw_x64_ffi_sweep/13, xa_dw_x64_ffi_fix/7, xa_dw_x64_ffi_fn_ops/3, xa_dw_fn_ops/5, xa_dw_frames_loop/9, xa_dw_debug_frame/4, xa_dw_eh_cie/1, xa_dw_eh_fde/3, xa_dw_eh_frames_loop/8, xa_dw_eh_frame/3, xa_dw_elf_sections/4, xa_dwarf_elf_from_capture/3, xa_compile_air_m4b_elf_dbg/9]).

%% One-byte string.
xa_dw_u8(V) ->
    bytes_byte((V band 255)).

%% Little-endian 16-bit string.
xa_dw_u16(V) ->
    al_sub(bytes_u32((V band 65535)), 0, 2).

%% Little-endian 32-bit string.
xa_dw_u32(V) ->
    bytes_u32((V band 4294967295)).

%% Little-endian 64-bit string of a non-negative fixnum.
xa_dw_u64(V) ->
    bytes_u64(V).

%% NUL-terminated copy of a string.
xa_dw_cstr(S) ->
    (S ++ bytes_byte(0)).

%% ULEB128 encoding of a non-negative integer.
xa_dw_uleb(V) ->
    xa_dwc_bytes(xa_dwc_uleb(V, nil)).

%% Push the SLEB128 encoding of an integer onto a reversed byte list.
xa_dw_sleb_rev(V, Acc) ->
    Lo = (V band 127),
    Hi = (V bsr 7),
    Done = (((Hi =:= 0) andalso ((Lo band 64) =:= 0)) orelse
        ((Hi =:= -1) andalso (not ((Lo band 64) =:= 0)))),
    case al_truthy(Done) of
        true -> al_cons(Lo, Acc);
        false -> xa_dw_sleb_rev(Hi, al_cons((Lo bor 128), Acc))
    end.

%% SLEB128 encoding of an integer.
xa_dw_sleb(V) ->
    xa_dwc_bytes(xa_dw_sleb_rev(V, nil)).

%% Concatenate a list of strings (the empty string for an empty list).
xa_dw_join(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> bytes_concat(Xs)
    end.

%% Zero bytes that pad `n` up to a multiple of `a`.
xa_dw_pad(N, A) ->
    R = al_mod(N, A),
    case (R =:= 0) of
        true -> "";
        false -> xa_dw_zeros(al_wrap((A - R)))
    end.

%% String of `n` zero bytes.
xa_dw_zeros(N) ->
    case (N =< 0) of
        true -> "";
        false -> xa_dw_zeros_loop(N, bytes_u64(0))
    end.

%% Grow a zero string geometrically until it covers `n` bytes.
xa_dw_zeros_loop(N, Z) ->
    case (al_len(Z) >= N) of
        true -> al_sub(Z, 0, N);
        false -> xa_dw_zeros_loop(N, (Z ++ Z))
    end.

%% True when `s` starts with `p`.
xa_dw_prefix_p(S, P) ->
    case (al_len(S) >= al_len(P)) of true -> string_eq_at(S, 0, P); false -> nil end.

%% Parse the decimal digits of `s` from `i` to the end (nil when any byte is not a digit or there are none).
xa_dw_digits(S, I) ->
    N = al_len(S),
    case (I >= N) of
        true -> nil;
        false -> xa_dw_digits_loop(S, I, N, 0)
    end.

%% Accumulate decimal digits of `s[i..n)` into `acc`.
xa_dw_digits_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            D = al_wrap((al_at(S, I) - 48)),
            case ((D >= 0) andalso (D =< 9)) of
                true -> xa_dw_digits_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)));
                false -> nil
            end
    end.

%% Skip whitespace and `;` comments from `i`.
xa_dw_skip_ws(S, I, N) ->
    J = xa_std_skip_ws(S, I, N),
    case ((J < N) andalso (al_at(S, J) =:= 59)) of
        true -> xa_dw_skip_ws(S, xa_std_skip_comment(S, al_wrap((J + 1)), N), N);
        false -> J
    end.

%% Index just past the terminator `term` of a string or bar symbol whose body starts at `i` (escapes skip a byte).
xa_dw_skip_delim(S, I, N, Term) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) =:= 92) of
            true -> xa_dw_skip_delim(S, al_wrap((I + 2)), N, Term);
            false -> case (al_at(S, I) =:= Term) of
                true -> al_wrap((I + 1));
                false -> xa_dw_skip_delim(S, al_wrap((I + 1)), N, Term)
            end
        end
    end.

%% Index just past the complete datum that starts at or after `i` (`depth` open lists so far); n at end of text.
xa_dw_skip_datum(S, I, N, Depth) ->
    J = xa_dw_skip_ws(S, I, N),
    case (J >= N) of
        true -> N;
        false ->
            C = al_at(S, J),
            case (C =:= 40) of
                true -> xa_dw_skip_datum(S, al_wrap((J + 1)), N, al_wrap((Depth + 1)));
                false -> case ((C =:= 35) andalso (al_wrap((J + 1)) < N) andalso (al_at(S, al_wrap((J + 1))) =:= 40)) of
                    true -> xa_dw_skip_datum(S, al_wrap((J + 2)), N, al_wrap((Depth + 1)));
                    false -> case (C =:= 41) of
                        true -> case (Depth =< 1) of
                            true -> al_wrap((J + 1));
                            false -> xa_dw_skip_datum(S, al_wrap((J + 1)), N, al_wrap((Depth - 1)))
                        end;
                        false -> case ((C =:= 39) orelse (C =:= 96)) of
                            true -> xa_dw_skip_datum(S, al_wrap((J + 1)), N, Depth);
                            false -> case (C =:= 44) of
                                true -> xa_dw_skip_datum(
                                    S,
                                    case ((al_wrap((J + 1)) < N) andalso (al_at(S, al_wrap((J + 1))) =:= 64)) of
                                        true -> al_wrap((J + 2));
                                        false -> al_wrap((J + 1))
                                    end,
                                    N,
                                    Depth
                                );
                                false -> case ((C =:= 34) orelse (C =:= 124)) of
                                    true -> E = xa_dw_skip_delim(S, al_wrap((J + 1)), N, C),
                                    case (Depth =:= 0) of
                                        true -> E;
                                        false -> xa_dw_skip_datum(S, E, N, Depth)
                                    end;
                                    false -> E_1 = xa_std_scan_atom(S, al_wrap((J + 1)), N),
                                    case (Depth =:= 0) of
                                        true -> E_1;
                                        false -> xa_dw_skip_datum(S, E_1, N, Depth)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Decode the escapes of a bar-symbol body as the reader does (`xa-std-unesc`: `\n`, `\t`, `\r`, else the byte itself).
xa_dw_unbar(S, I, N, Acc) ->
    case (I >= N) of
        true -> xa_dw_join(lists:reverse(Acc));
        false -> case ((al_at(S, I) =:= 92) andalso (al_wrap((I + 1)) < N)) of
            true -> xa_dw_unbar(
                S,
                al_wrap((I + 2)),
                N,
                al_cons(xa_std_unesc(al_sub(S, al_wrap((I + 1)), al_wrap((I + 2)))), Acc)
            );
            false -> xa_dw_unbar(S, al_wrap((I + 1)), N, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc))
        end
    end.

%% The symbol token at or after `i` as `(downcased-text . end)`, or nil when the next datum is not a symbol.
xa_dw_read_sym(S, I, N) ->
    J = xa_dw_skip_ws(S, I, N),
    case (J >= N) of
        true -> nil;
        false -> case (al_at(S, J) =:= 124) of
            true -> E = xa_dw_skip_delim(S, al_wrap((J + 1)), N, 124),
            al_cons(string:lowercase(xa_dw_unbar(S, al_wrap((J + 1)), al_wrap((E - 1)), nil)), E);
            false -> case al_truthy(xa_std_is_delim(al_at(S, J))) of
                true -> nil;
                false -> E_1 = xa_std_scan_atom(S, al_wrap((J + 1)), N),
                al_cons(string:lowercase(al_sub(S, J, E_1)), E_1)
            end
        end
    end.

%% The name of a definition whose header follows `i`: a plain symbol, or the first symbol of a generic header list.
xa_dw_read_def_name(S, I, N) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J < N) andalso (al_at(S, J) =:= 40)) of
        true ->
            R = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> al_car(R)
            end;
        false ->
            R_1 = xa_dw_read_sym(S, J, N),
            case (R_1 =:= nil orelse R_1 =:= []) of
                true -> nil;
                false -> al_car(R_1)
            end
    end.

%% True for a head that defines one compiled function named by the form's second element.
xa_dw_def_head_p(Hd) ->
    ((Hd =:= "def") orelse (Hd =:= "def-") orelse (Hd =:= "defun") orelse (Hd =:= "defun-local")).

%% True for a head that declares rather than runs code (it does not start the top-level init code).
xa_dw_decl_head_p(Hd) ->
    case xa_dw_def_head_p(Hd) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Hd =:= "defmacro") orelse
                (Hd =:= "struct") orelse
                (Hd =:= "defstruct") orelse
                (Hd =:= "data") orelse
                (Hd =:= "type") orelse
                (Hd =:= "module") orelse
                (Hd =:= "import") orelse
                (Hd =:= "export") orelse
                (Hd =:= "trait") orelse
                (Hd =:= "impl") orelse
                (Hd =:= "newtype") orelse
                (Hd =:= "declare") orelse
                (Hd =:= "extern") orelse
                (Hd =:= "ffi-extern"))
    end.

%% Generated function names of a struct with fields `fields`: constructor, predicate, accessors and updaters.
xa_dw_struct_names(Nm, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> [("make-" ++ Nm) | al_cons((Nm ++ "-p"), Acc)];
        false ->
            F = al_car(Fields),
            xa_dw_struct_names(Nm, al_cdr(Fields), [(Nm ++ ("-with-" ++ F)) | al_cons((Nm ++ ("-" ++ F)), Acc)])
    end.

%% Field names of the struct field specs from `i` up to the form's closing parenthesis.
xa_dw_struct_fields(S, I, N, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> lists:reverse(Acc);
        false -> case (al_at(S, J) =:= 40) of
            true -> R = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_struct_fields(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons(al_car(R), Acc)
                end
            );
            false -> R_1 = xa_dw_read_sym(S, J, N),
            xa_dw_struct_fields(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                case (R_1 =:= nil orelse R_1 =:= []) of
                    true -> Acc;
                    false -> al_cons(al_car(R_1), Acc)
                end
            )
        end
    end.

%% Record `(name . off)` for every name in `names`, each qualified by `pfx`.
xa_dw_add_names(Names, Pfx, Off, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_dw_add_names(al_cdr(Names), Pfx, Off, al_cons(al_cons((Pfx ++ al_car(Names)), Off), Acc))
    end.

%% Entries of one list form starting at `j` whose head symbol `hd` ends at `he`: a definition's name, a struct's
%% generated names, or nothing.
xa_dw_form_entries(S, N, J, Hd, He, Pfx, Acc) ->
    case al_truthy(xa_dw_def_head_p(Hd)) of
        true -> Nm = xa_dw_read_def_name(S, He, N),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> Acc;
            false -> al_cons(al_cons((Pfx ++ Nm), J), Acc)
        end;
        false -> case ((Hd =:= "struct") orelse (Hd =:= "defstruct")) of
            true -> K = xa_dw_skip_ws(S, He, N),
            Nm_1 = xa_dw_read_def_name(S, He, N),
            After = xa_dw_skip_datum(S, K, N, 0),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> Acc;
                false -> xa_dw_add_names(xa_dw_struct_names(Nm_1, xa_dw_struct_fields(S, After, N, nil), nil), Pfx, J, Acc)
            end;
            false -> case (Hd =:= "data") of
                true -> K_1 = xa_dw_skip_ws(S, He, N),
                Nm_2 = xa_dw_read_def_name(S, He, N),
                case (Nm_2 =:= nil orelse Nm_2 =:= []) of
                    true -> Acc;
                    false ->
                        xa_dw_add_names(
                            al_cons((Nm_2 ++ "-p"), xa_dw_data_names(S, xa_dw_skip_datum(S, K_1, N, 0), N, nil)),
                            Pfx,
                            J,
                            Acc
                        )
                end;
                false -> case (Hd =:= "impl") of
                    true -> xa_dw_impl_entries(S, N, He, Acc);
                    false -> Acc
                end
            end
        end
    end.

%% Generated function names of the variants of a `data` form from `i` to its closing parenthesis: each variant's
%% constructor and `-p` predicate, and a `<variant>-<field>` accessor per field.
xa_dw_data_names(S, I, N, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> Acc;
        false -> case (al_at(S, J) =:= 40) of
            true -> R = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_data_names(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false ->
                        xa_dw_variant_names(
                            al_car(R),
                            xa_dw_struct_fields(S, al_cdr(R), N, nil),
                            [al_car(R) | al_cons((al_car(R) ++ "-p"), Acc)]
                        )
                end
            );
            false -> R_1 = xa_dw_read_sym(S, J, N),
            xa_dw_data_names(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                case (R_1 =:= nil orelse R_1 =:= []) of
                    true -> Acc;
                    false -> [al_car(R_1) | al_cons((al_car(R_1) ++ "-p"), Acc)]
                end
            )
        end
    end.

%% Accessor names `<variant>-<field>` of a variant's fields.
xa_dw_variant_names(V, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Acc;
        false -> xa_dw_variant_names(V, al_cdr(Fields), al_cons((V ++ ("-" ++ al_car(Fields))), Acc))
    end.

%% Entries of an `(impl (Trait type) (def method ...) ...)` form whose header follows `he`: each method's
%% `__xat_impl_<trait>_<type>_<method>` helper (named by the compiler's own `xa-tr-impl-name`) at its `def`. A
%% structured target type, or any other shape, adds nothing (the unnamed-function fallback lines those helpers).
xa_dw_impl_entries(S, N, He, Acc) ->
    K = xa_dw_skip_ws(S, He, N),
    case (not ((K < N) andalso (al_at(S, K) =:= 40))) of
        true -> Acc;
        false ->
            Tr = xa_dw_read_sym(S, al_wrap((K + 1)), N),
            Ty = case (Tr =:= nil orelse Tr =:= []) of
                true -> nil;
                false -> xa_dw_read_sym(S, al_cdr(Tr), N)
            end,
            case ((Tr =:= nil orelse Tr =:= []) orelse (Ty =:= nil orelse Ty =:= [])) of
                true -> Acc;
                false -> xa_dw_impl_methods(S, xa_dw_skip_datum(S, K, N, 0), N, al_car(Tr), al_car(Ty), Acc)
            end
    end.

%% Method entries of an impl body from `i` to its closing parenthesis.
xa_dw_impl_methods(S, I, N, Tr, Ty, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> Acc;
        false -> case (al_at(S, J) =:= 40) of
            true -> H = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            Nm = case (al_truthy(H) andalso al_truthy(xa_dw_def_head_p(al_car(H)))) of
                true -> xa_dw_read_def_name(S, al_cdr(H), N);
                false -> nil
            end,
            xa_dw_impl_methods(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                Tr,
                Ty,
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(xa_tr_impl_name(Tr, Ty, Nm), J), Acc)
                end
            );
            false -> xa_dw_impl_methods(S, xa_dw_skip_datum(S, J, N, 0), N, Tr, Ty, Acc)
        end
    end.

%% Scan the body forms of `(module m ...)` from `i` to its closing parenthesis, qualifying names with `pfx`.
xa_dw_scan_module(S, I, N, Pfx, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> Acc;
        false -> case (al_at(S, J) =:= 40) of
            true -> H = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_scan_module(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                Pfx,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> xa_dw_form_entries(S, N, J, al_car(H), al_cdr(H), Pfx, Acc)
                end
            );
            false -> xa_dw_scan_module(S, xa_dw_skip_datum(S, J, N, 0), N, Pfx, Acc)
        end
    end.

%% Scan the top-level data from `i`: returns `#(entries first-init-offset forms)`, entries being reversed
%% `(name . offset)` pairs, first-init-offset the first top-level datum that is not a declaration (or -1), and
%% forms every top-level datum as reversed `(offset . declaration-p)` pairs.
xa_dw_scan_top(S, I, N, Acc, Init, Forms) ->
    J = xa_dw_skip_ws(S, I, N),
    case (J >= N) of
        true -> al_vec([Acc, Init, Forms]);
        false ->
            E = xa_dw_skip_datum(S, J, N, 0),
            H = case (al_at(S, J) =:= 40) of
                true -> xa_dw_read_sym(S, al_wrap((J + 1)), N);
                false -> nil
            end,
            Hd = case (H =:= nil orelse H =:= []) of
                true -> "";
                false -> al_car(H)
            end,
            Decl = xa_dw_decl_head_p(Hd),
            Init2 = case ((Init < 0) andalso (not al_truthy(Decl))) of
                true -> J;
                false -> Init
            end,
            Forms2 = al_cons(al_cons(J, Decl), Forms),
            case (Hd =:= "module") of
                true -> M = xa_dw_read_sym(S, al_cdr(H), N),
                xa_dw_scan_top(
                    S,
                    E,
                    N,
                    case (M =:= nil orelse M =:= []) of
                        true -> Acc;
                        false -> xa_dw_scan_module(S, al_cdr(M), N, (al_car(M) ++ "/"), Acc)
                    end,
                    Init2,
                    Forms2
                );
                false -> case (H =:= nil orelse H =:= []) of
                    true -> xa_dw_scan_top(S, E, N, Acc, Init2, Forms2);
                    false -> xa_dw_scan_top(S, E, N, xa_dw_form_entries(S, N, J, Hd, al_cdr(H), "", Acc), Init2, Forms2)
                end
            end
    end.

%% One-based line of each ascending byte offset in `offs` (a single forward pass over the newlines of `s`).
xa_dw_offs_lines(S, Offs, Pos, Line, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nl = string_find(S, "\n", Pos),
            case ((Nl >= 0) andalso (Nl < al_car(Offs))) of
                true -> xa_dw_offs_lines(S, Offs, al_wrap((Nl + 1)), al_wrap((Line + 1)), Acc);
                false -> xa_dw_offs_lines(S, al_cdr(Offs), Pos, Line, al_cons(Line, Acc))
            end
    end.

%% Add each name of `names` with the matching line of `lines` to the name -> `(file . line)` map `m`. The last
%% definition of a name wins, as in the compiler, which keeps the later of two same-named definitions.
xa_dw_lines_map(Names, Lines, File, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            xa_dw_lines_map(
                al_cdr(Names),
                al_cdr(Lines),
                File,
                al_put(M, al_car(Names), al_cons(File, al_car(Lines)))
            )
    end.

%% Scan source text `s` of file index `file` into the name -> `(file . line)` map `m`; returns
%% `#(m init-line forms)` where init-line is the line of the first top-level code form (or -1) and forms lists every
%% top-level form as ascending `(line . declaration-p)` pairs.
xa_dw_scan_source(S, File, M) ->
    N = al_len(S),
    Start = case ((N >= 2) andalso al_truthy(string_eq_at(S, 0, "#!"))) of
        true -> xa_std_tok_comment(S, 2, N);
        false -> 0
    end,
    R = xa_dw_scan_top(S, Start, N, nil, -1, nil),
    Ents = lists:reverse(al_at(R, 0)),
    Fofs = lists:reverse(al_at(R, 2)),
    Offs = (xa_dw_ents_offs(Ents, nil) ++ xa_dw_forms_offs(Fofs, nil)),
    Sorted = xa_dwc_dedup(xa_dwc_isort(Offs), -1, nil),
    Lm = xa_dw_off_line_map(Sorted, xa_dw_offs_lines(S, Sorted, 0, 1, nil), #{}),
    al_vec([
        xa_dw_lines_map(xa_dw_ents_names(Ents, nil), xa_dw_ents_lines(Ents, Lm, nil), File, M),
        case (al_at(R, 1) < 0) of
            true -> -1;
            false -> maps:get(al_at(R, 1), Lm, nil)
        end,
        xa_dw_forms_lines(Fofs, Lm, nil)
    ]).

%% Offsets of `(offset . declaration-p)` forms, in order.
xa_dw_forms_offs(Fofs, Acc) ->
    case (Fofs =:= nil orelse Fofs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_forms_offs(al_cdr(Fofs), al_cons(al_car(al_car(Fofs)), Acc))
    end.

%% `(line . declaration-p)` of each `(offset . declaration-p)` form, in order.
xa_dw_forms_lines(Fofs, Lm, Acc) ->
    case (Fofs =:= nil orelse Fofs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dw_forms_lines(
                al_cdr(Fofs),
                Lm,
                al_cons(al_cons(maps:get(al_car(al_car(Fofs)), Lm, nil), al_cdr(al_car(Fofs))), Acc)
            )
    end.

%% Offsets of scanner entries, in order.
xa_dw_ents_offs(Ents, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_ents_offs(al_cdr(Ents), al_cons(al_cdr(al_car(Ents)), Acc))
    end.

%% Names of scanner entries, in order.
xa_dw_ents_names(Ents, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_ents_names(al_cdr(Ents), al_cons(al_car(al_car(Ents)), Acc))
    end.

%% Lines of scanner entries, in order, through an offset -> line map.
xa_dw_ents_lines(Ents, Lm, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_ents_lines(al_cdr(Ents), Lm, al_cons(maps:get(al_cdr(al_car(Ents)), Lm, nil), Acc))
    end.

%% Map each offset to its line.
xa_dw_off_line_map(Offs, Lines, M) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> M;
        false -> xa_dw_off_line_map(al_cdr(Offs), al_cdr(Lines), al_put(M, al_car(Offs), al_car(Lines)))
    end.

%% True for a code label that starts a function (not a local block, jump-table landing or `-g` statement label).
xa_dw_fn_label_p(Lbl) ->
    (is_list(Lbl) andalso
        (al_len(Lbl) > 0) andalso
        (not (al_at(Lbl, 0) =:= 46)) andalso
        (not al_truthy(xa_dw_prefix_p(Lbl, "xjta_"))) andalso
        (not al_truthy(xa_dw_prefix_p(Lbl, "xjtb_"))) andalso
        (not al_truthy(xa_dw_prefix_p(Lbl, "xjtd_"))) andalso
        (not al_truthy(xa_dw_prefix_p(Lbl, "xdbg_")))).

%% Address of a label-table value: a number (x86-64) or `(address . code-p)` (AArch64).
xa_dw_lbl_addr(V) ->
    case (is_list(V) andalso V =/= []) of
        true -> al_car(V);
        false -> V
    end.

%% Group the function labels of `lbls` whose address lies in `[lo, hi)` into an address -> labels map.
xa_dw_code_labels(Lbls, Tbl, Lo, Hi, M) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> M;
        false ->
            L = al_car(Lbls),
            A = case is_list(L) of
                true -> xa_dw_lbl_addr(maps:get(L, Tbl, nil));
                false -> nil
            end,
            case (is_number(A) andalso (A >= Lo) andalso (A < Hi) andalso al_truthy(xa_dw_fn_label_p(L))) of
                true -> xa_dw_code_labels(al_cdr(Lbls), Tbl, Lo, Hi, al_put(M, A, al_cons(L, maps:get(A, M, nil))));
                false -> xa_dw_code_labels(al_cdr(Lbls), Tbl, Lo, Hi, M)
            end
    end.

%% fid -> name map inverting the module function table `funs` (name -> (fid arity ...)).
xa_dw_fid_names(Names, Funs, M) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> M;
        false ->
            Rec = xa_sb_get_val(al_car(Names), Funs),
            xa_dw_fid_names(
                al_cdr(Names),
                Funs,
                case ((is_list(Rec) andalso Rec =/= []) andalso is_number(al_car(Rec))) of
                    true -> al_put(M, al_car(Rec), al_car(Names));
                    false -> M
                end
            )
    end.

%% `(chunk-prefix . rest)` of a lifted-lambda label: the parallel lowering workers of programs with 64 or more
%% definitions prefix their lambda labels with `_c<k>_` (each numbering its lambdas from 0), else the prefix is "".
xa_dw_chunk_split(L) ->
    case (al_truthy(xa_dw_prefix_p(L, "_c")) andalso (al_len(L) > 3)) of
        true ->
            Us = string_find(L, "_", 2),
            case ((Us > 2) andalso (not al_null(xa_dw_digits(al_sub(L, 0, Us), 2)))) of
                true -> al_cons(al_sub(L, 0, al_wrap((Us + 1))), al_sub(L, al_wrap((Us + 1)), al_len(L)));
                false -> al_cons("", L)
            end;
        false -> al_cons("", L)
    end.

%% Lambda key (chunk prefix and index) -> owner fid map (-1 for a top-level lambda) from the `xclo_lam_f<fid>_<idx>` /
%% `xclo_lam_t_<idx>` closure labels of the label table, chunk-prefixed or not.
xa_dw_lam_owners(Lbls, M) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> M;
        false ->
            L = al_car(Lbls),
            Cs = case is_list(L) of
                true -> xa_dw_chunk_split(L);
                false -> al_cons("", "")
            end,
            R = al_cdr(Cs),
            case al_truthy(xa_dw_prefix_p(R, "xclo_lam_t_")) of
                true -> Idx = xa_dw_digits(R, 11),
                xa_dw_lam_owners(
                    al_cdr(Lbls),
                    case (Idx =:= nil orelse Idx =:= []) of
                        true -> M;
                        false -> al_put(M, xa_dw_lam_key(al_car(Cs), Idx), -1)
                    end
                );
                false -> case al_truthy(xa_dw_prefix_p(R, "xclo_lam_f")) of
                    true -> Us = string_find(R, "_", 10),
                    Fid = case (Us < 0) of
                        true -> nil;
                        false -> xa_dw_digits(al_sub(R, 0, Us), 10)
                    end,
                    Idx_1 = case (Us < 0) of
                        true -> nil;
                        false -> xa_dw_digits(R, al_wrap((Us + 1)))
                    end,
                    xa_dw_lam_owners(
                        al_cdr(Lbls),
                        case ((Fid =:= nil orelse Fid =:= []) orelse (Idx_1 =:= nil orelse Idx_1 =:= [])) of
                            true -> M;
                            false -> al_put(M, xa_dw_lam_key(al_car(Cs), Idx_1), Fid)
                        end
                    );
                    false -> xa_dw_lam_owners(al_cdr(Lbls), M)
                end
            end
    end.

%% Key of lambda `idx` of the lowering chunk with label prefix `pfx`.
xa_dw_lam_key(Pfx, Idx) ->
    (Pfx ++ al_str(Idx)).

%% Source name of a user-code label (`xfn_<fid>`, `[_c<k>_]xfn_lam_<idx>`, the top-level init, `xfn:<name>`), or nil
%% for any other label. Lifted lambdas are named `<owner>.lambda<idx>`, like a compiler-generated part of their owner.
xa_dw_user_name(Lbl, Fidn, Lamo) ->
    case (Lbl =:= "xfn___air_top_init") of
        true -> "__air_top_init";
        false -> case al_truthy(xa_dw_prefix_p(al_cdr(xa_dw_chunk_split(Lbl)), "xfn_lam_")) of
            true -> Cs = xa_dw_chunk_split(Lbl),
            Idx = xa_dw_digits(al_cdr(Cs), 8),
            Ofid = case (Idx =:= nil orelse Idx =:= []) of
                true -> nil;
                false -> maps:get(xa_dw_lam_key(al_car(Cs), Idx), Lamo, nil)
            end,
            Owner = case (Ofid =:= nil orelse Ofid =:= []) of
                true -> nil;
                false -> case (Ofid < 0) of
                    true -> "toplevel";
                    false -> maps:get(Ofid, Fidn, nil)
                end
            end,
            case (Idx =:= nil orelse Idx =:= []) of
                true -> nil;
                false ->
                    (case (Owner =:= nil orelse Owner =:= []) of
    true -> "lambda";
    false -> Owner
end ++ (".lambda" ++ al_str(Idx)))
            end;
            false -> case al_truthy(xa_dw_prefix_p(Lbl, "xfn_")) of
                true -> Fid = xa_dw_digits(Lbl, 4),
                case (Fid =:= nil orelse Fid =:= []) of
                    true -> nil;
                    false -> maps:get(Fid, Fidn, nil)
                end;
                false -> case al_truthy(xa_dw_prefix_p(Lbl, "xfn:")) of
                    true -> al_sub(Lbl, 4, al_len(Lbl));
                    false -> nil
                end
            end
        end
    end.

%% `name` without the `.lambda<digits>` suffix `xa-dw-user-name` gives a lifted lambda: only the last `.lambda` (index
%% `best` once the scan from `i` ends, -1 when none) is cut, and only when digits alone follow it.
xa_dw_strip_lam(Name, I, Best) ->
    D = string_find(Name, ".lambda", I),
    case (D < 0) of
        true ->
            case ((Best > 0) andalso al_truthy(xa_dw_digits(Name, al_wrap((Best + 7))))) of
                true -> al_sub(Name, 0, Best);
                false -> Name
            end;
        false -> xa_dw_strip_lam(Name, al_wrap((D + 1)), D)
    end.

%% Strip IPA fixnum/PTW twin suffixes (`__fx`, `__fx_<digits>`, `__pwf`) from `name`, leaving other names unchanged.
xa_dw_strip_twin(Name) ->
    N = al_len(Name),
    Fx = string_find(Name, "__fx", 0),
    case ((Fx > 0) andalso
        ((al_wrap((Fx + 4)) =:= N) orelse
            ((al_wrap((Fx + 5)) < N) andalso
                (al_at(Name, al_wrap((Fx + 4))) =:= 95) andalso
                al_truthy(xa_dw_digits(Name, al_wrap((Fx + 5))))))) of
        true -> al_sub(Name, 0, Fx);
        false -> case ((N > 5) andalso al_truthy(string_eq_at(Name, al_wrap((N - 5)), "__pwf"))) of
            true -> al_sub(Name, 0, al_wrap((N - 5)));
            false -> Name
        end
    end.

%% Source owner of a user name for line lookup: a lifted lambda's owner (`xa-dw-strip-lam`), then for a trait
%% specialization (`<fn>__xat_<type>`, `<fn>__xat__chk`) or IPA twin (`__fx`, `__pwf`) its base function.
xa_dw_line_key(Name) ->
    Base = xa_dw_strip_twin(xa_dw_strip_lam(Name, 0, -1)),
    X = string_find(Base, "__xat_", 0),
    case (X > 0) of
        true -> al_sub(Base, 0, X);
        false -> Base
    end.

%% CFI seed kind of a function whose labels are `lbls`: 2 for the process entry `_start` and the `--acr` green-stack
%% entry trampolines (no return address), 1 for the trampoline continuation labels entered inside an established rbp
%% frame, else 0.
xa_dw_seed_kind(Lbls) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> 0;
        false -> case ((al_car(Lbls) =:= "_start") orelse
            (al_car(Lbls) =:= "rt_acr_ctx_trampoline") orelse
            (al_car(Lbls) =:= "rt_acr_a64_ctx_trampoline")) of
            true -> 2;
            false -> case ((al_car(Lbls) =:= "rt_tail_guard_ret") orelse (al_car(Lbls) =:= "rt_try_catch")) of
                true -> 1;
                false -> xa_dw_seed_kind(al_cdr(Lbls))
            end
        end
    end.

%% Preferred display label among aliases: a user-code label first, else the shortest (then alphabetically first).
xa_dw_primary_label(Lbls, Best) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Best;
        false -> case (Best =:= nil orelse Best =:= []) of
            true -> xa_dw_primary_label(al_cdr(Lbls), al_car(Lbls));
            false -> case (al_truthy(xa_dw_prefix_p(al_car(Lbls), "xfn")) andalso
                (not al_truthy(xa_dw_prefix_p(Best, "xfn")))) of
                true -> xa_dw_primary_label(al_cdr(Lbls), al_car(Lbls));
                false -> case (al_truthy(xa_dw_prefix_p(Best, "xfn")) andalso
                    (not al_truthy(xa_dw_prefix_p(al_car(Lbls), "xfn")))) of
                    true -> xa_dw_primary_label(al_cdr(Lbls), Best);
                    false -> case (al_len(al_car(Lbls)) < al_len(Best)) of
                        true -> xa_dw_primary_label(al_cdr(Lbls), al_car(Lbls));
                        false -> case ((al_len(al_car(Lbls)) =:= al_len(Best)) andalso
                            al_truthy(xa_dw_str_less_p(al_car(Lbls), Best, 0))) of
                            true -> xa_dw_primary_label(al_cdr(Lbls), al_car(Lbls));
                            false -> xa_dw_primary_label(al_cdr(Lbls), Best)
                        end
                    end
                end
            end
        end
    end.

%% Byte-wise lexicographic order of two strings of equal length from index `i`.
xa_dw_str_less_p(A, B, I) ->
    case (I >= al_len(A)) of
        true -> nil;
        false -> case (al_at(A, I) < al_at(B, I)) of
            true -> true;
            false -> case (al_at(A, I) > al_at(B, I)) of
                true -> nil;
                false -> xa_dw_str_less_p(A, B, al_wrap((I + 1)))
            end
        end
    end.

%% First `(file . line)` of the runtime map `m` for any of the labels `lbls`, else `(pseudo . 1)`.
xa_dw_rt_line(Lbls, M, Pseudo) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> al_cons(Pseudo, 1);
        false -> case maps:is_key(al_car(Lbls), M) of
            true -> maps:get(al_car(Lbls), M, nil);
            false -> xa_dw_rt_line(al_cdr(Lbls), M, Pseudo)
        end
    end.

%% Build the function records from ascending start addresses `starts` (the last ends at `hi`). `ctx` is
%% `#(addr->labels fid->name lambda->owner name->(file . line) init-line rt-name->(file . line) rt-pseudo-file)`;
%% user records take file indices of the program's sources, runtime records those of the runtime CU.
xa_dw_fn_records(Starts, Hi, Ctx, Acc) ->
    case (Starts =:= nil orelse Starts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Starts),
            End = case al_null(al_cdr(Starts)) of
                true -> Hi;
                false -> al_car(al_cdr(Starts))
            end,
            Lbls = maps:get(A, al_at(Ctx, 0), nil),
            Prim = xa_dw_primary_label(Lbls, nil),
            Uname = xa_dw_user_name(Prim, al_at(Ctx, 1), al_at(Ctx, 2)),
            TopP = (Prim =:= "xfn___air_top_init"),
            Kf = case (Uname =:= nil orelse Uname =:= []) of
                true -> al_cons(nil, xa_dw_rt_line(Lbls, al_at(Ctx, 5), al_at(Ctx, 6)));
                false -> case al_truthy(TopP) of
                    true -> al_cons(true, case (al_at(Ctx, 4) < 0) of
    true -> nil;
    false -> al_cons(1, al_at(Ctx, 4))
end);
                    false -> xa_dw_user_fl(Uname, Ctx)
                end
            end,
            Fl = al_cdr(Kf),
            xa_dw_fn_records(
                al_cdr(Starts),
                Hi,
                Ctx,
                al_cons(al_vec([
                    A,
                    End,
                    case (Uname =:= nil orelse Uname =:= []) of
                        true -> Prim;
                        false -> Uname
                    end,
                    al_car(Kf),
                    case (Fl =:= nil orelse Fl =:= []) of
                        true -> 0;
                        false -> al_car(Fl)
                    end,
                    case (Fl =:= nil orelse Fl =:= []) of
                        true -> 0;
                        false -> al_cdr(Fl)
                    end,
                    xa_dw_seed_kind(Lbls),
                    Lbls
                ]), Acc)
            )
    end.

%% `(kind . (file . line))` of the user-code function `uname`: its definition in the program sources (kind t), else
%% its embedded standard library definition (`pvec-push`, `get-or`, `xa-std-*`, ...) in the runtime sources (kind
%% `rt`: the runtime CU lines it, still under its source name), else kind t without a line for `xa-dw-fill-lines`.
%% The exact name goes first, so a real function named like a lifted lambda (`f.lambda0`) keeps its own definition.
xa_dw_user_fl(Uname, Ctx) ->
    Key = xa_dw_line_key(Uname),
    Ufl = xa_dw_get2(al_at(Ctx, 3), Uname, Key),
    Sfl = case (Ufl =:= nil orelse Ufl =:= []) of
        true -> xa_dw_get2(al_at(Ctx, 5), Uname, Key);
        false -> nil
    end,
    case (Sfl =:= nil orelse Sfl =:= []) of
        true -> al_cons(true, Ufl);
        false -> al_cons(rt, Sfl)
    end.

%% Value of key `a` in map `m`, else of key `b` (nil when neither is present).
xa_dw_get2(M, A, B) ->
    V = maps:get(A, M, nil),
    case (V =:= nil orelse V =:= []) of
        true -> maps:get(B, M, nil);
        false -> V
    end.

%% Function id of a record's `xfn_<fid>` label, or -1.
xa_dw_rec_fid(Lbls) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> -1;
        false -> case (al_truthy(xa_dw_prefix_p(al_car(Lbls), "xfn_")) andalso
            al_truthy(xa_dw_digits(al_car(Lbls), 4))) of
            true -> xa_dw_digits(al_car(Lbls), 4);
            false -> xa_dw_rec_fid(al_cdr(Lbls))
        end
    end.

%% fid -> `(file . line)` of the user records with a line.
xa_dw_known_fids(Fs, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false ->
            F = al_car(Fs),
            Fid = xa_dw_rec_fid(al_at(F, 7)),
            xa_dw_known_fids(
                al_cdr(Fs),
                case ((al_at(F, 3) =:= true) andalso (al_at(F, 5) > 0) andalso (Fid >= 0)) of
                    true -> al_put(M, Fid, al_cons(al_at(F, 4), al_at(F, 5)));
                    false -> M
                end
            )
    end.

%% Largest key of ascending `ks` below `u` (-1 when none).
xa_dw_below(Ks, U, Best) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (al_car(Ks) >= U)) of
        true -> Best;
        false -> xa_dw_below(al_cdr(Ks), U, al_car(Ks))
    end.

%% Smallest key of ascending `ks` above `u` (-1 when none).
xa_dw_above(Ks, U) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> -1;
        false -> case (al_car(Ks) > U) of
            true -> al_car(Ks);
            false -> xa_dw_above(al_cdr(Ks), U)
        end
    end.

%% Line of the first non-declaration form strictly between lines `lo` and `hi`, or 0.
xa_dw_form_between(Forms, Lo, Hi) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> 0;
        false -> case ((al_car(al_car(Forms)) > Lo) andalso
            (al_car(al_car(Forms)) < Hi) andalso
            (not al_truthy(al_cdr(al_car(Forms))))) of
            true -> al_car(al_car(Forms));
            false -> xa_dw_form_between(al_cdr(Forms), Lo, Hi)
        end
    end.

%% `(file . line)` for the unnamed user function with id `u`, from the known fid map `km`, its ascending keys `ks`
%% and the file -> forms map `fm`; 1073741823 (past any source line) stands for "no upper neighbor in this file".
xa_dw_fallback_line(U, Km, Ks, Fm) ->
    Lo = xa_dw_below(Ks, U, -1),
    Hi = xa_dw_above(Ks, U),
    Lof = case (Lo < 0) of
        true -> nil;
        false -> maps:get(Lo, Km, nil)
    end,
    Hif = case (Hi < 0) of
        true -> nil;
        false -> maps:get(Hi, Km, nil)
    end,
    File = case al_truthy(Lof) of
        true -> al_car(Lof);
        false -> case al_truthy(Hif) of
            true -> al_car(Hif);
            false -> 1
        end
    end,
    Lol = case (al_truthy(Lof) andalso (al_car(Lof) =:= File)) of
        true -> al_cdr(Lof);
        false -> 0
    end,
    Hil = case (al_truthy(Hif) andalso (al_car(Hif) =:= File)) of
        true -> al_cdr(Hif);
        false -> 1073741823
    end,
    Between = xa_dw_form_between(maps:get(File, Fm, nil), Lol, Hil),
    al_cons(File, case (Between > 0) of
    true -> Between;
    false -> case (Lol > 0) of
        true -> Lol;
        false -> case (Hil < 1073741823) of
            true -> Hil;
            false -> Fs = maps:get(File, Fm, nil),
            case (Fs =:= nil orelse Fs =:= []) of
                true -> 1;
                false -> al_car(al_car(Fs))
            end
        end
    end
end).

%% Copy of record `f` with file and line.
xa_dw_with_line(F, Fl) ->
    al_vec([
        al_at(F, 0),
        al_at(F, 1),
        al_at(F, 2),
        al_at(F, 3),
        al_car(Fl),
        al_cdr(Fl),
        al_at(F, 6),
        al_at(F, 7)
    ]).

%% Fill the lines of unnamed user records with an id (first pass) or a lambda owner (second pass, `nm` maps
%% names to `(file . line)`).
xa_dw_fill_pass(Fs, Km, Ks, Fm, Nm, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Fid = xa_dw_rec_fid(al_at(F, 7)),
            Owner = case (Nm =:= nil orelse Nm =:= []) of
                true -> nil;
                false -> maps:get(xa_dw_line_key(al_at(F, 2)), Nm, nil)
            end,
            xa_dw_fill_pass(
                al_cdr(Fs),
                Km,
                Ks,
                Fm,
                Nm,
                al_cons(case ((not al_truthy(al_at(F, 3))) orelse (al_at(F, 5) > 0)) of
                    true -> F;
                    false -> case ((Nm =:= nil orelse Nm =:= []) andalso (Fid >= 0)) of
                        true -> xa_dw_with_line(F, xa_dw_fallback_line(Fid, Km, Ks, Fm));
                        false -> case (Nm =:= nil orelse Nm =:= []) of
                            true -> F;
                            false -> case al_truthy(Owner) of
                                true -> xa_dw_with_line(F, Owner);
                                false -> xa_dw_with_line(
                                    F,
                                    al_cons(1, begin
                                        Fs1 = maps:get(1, Fm, nil),
                                        case (Fs1 =:= nil orelse Fs1 =:= []) of
                                            true -> 1;
                                            false -> al_car(al_car(Fs1))
                                        end
                                    end)
                                )
                            end
                        end
                    end
                end, Acc)
            )
    end.

%% name -> `(file . line)` of the lined user records.
xa_dw_name_lines(Fs, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false ->
            xa_dw_name_lines(
                al_cdr(Fs),
                case ((al_at(al_car(Fs), 3) =:= true) andalso (al_at(al_car(Fs), 5) > 0)) of
                    true -> al_put(M, al_at(al_car(Fs), 2), al_cons(al_at(al_car(Fs), 4), al_at(al_car(Fs), 5)));
                    false -> M
                end
            )
    end.

%% Records with a line for every user function (see the section comment).
xa_dw_fill_lines(Fs, Fm) ->
    Km = xa_dw_known_fids(Fs, #{}),
    Ks = xa_dwc_isort(maps:keys(Km)),
    P1 = xa_dw_fill_pass(Fs, Km, Ks, Fm, nil, nil),
    xa_dw_fill_pass(P1, Km, Ks, Fm, xa_dw_name_lines(P1, #{}), nil).

%% Scan every readable program source of `paths` (file indices from 1) into one name -> `(file . line)` map;
%% returns `#(map init-line forms)` with the init line of the first (main) source and a file -> forms map. The
%% main source is scanned last, so its definitions win over same-named ones of the files it imports.
% !caps: (!fs-ro !try)
xa_dw_scan_sources(Paths) ->
    R = xa_dw_scan_files(al_cdr(Paths), 2, #{}, -1, #{}),
    M = xa_dw_scan_files(
        case (Paths =:= nil orelse Paths =:= []) of
            true -> nil;
            false -> [al_car(Paths)]
        end,
        1,
        al_at(R, 0),
        -1,
        al_at(R, 2)
    ),
    M.

%% Scan `paths` with file indices from `file` into the map `m` and the file -> forms map `fm`; `init` is the init
%% line found for file 1. Returns `#(map init-line forms)`.
% !caps: (!fs-ro !try)
xa_dw_scan_files(Paths, File, M, Init, Fm) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> al_vec([M, Init, Fm]);
        false ->
            R = al_try(fun() -> read_file(al_car(Paths)) end),
            Txt = case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
                true -> al_at(R, 1);
                false -> nil
            end,
            Sr = case (Txt =:= nil orelse Txt =:= []) of
                true -> nil;
                false -> xa_dw_scan_source(Txt, File, M)
            end,
            xa_dw_scan_files(
                al_cdr(Paths),
                al_wrap((File + 1)),
                case (Sr =:= nil orelse Sr =:= []) of
                    true -> M;
                    false -> al_at(Sr, 0)
                end,
                case (al_truthy(Sr) andalso (File =:= 1)) of
                    true -> al_at(Sr, 1);
                    false -> Init
                end,
                case (Sr =:= nil orelse Sr =:= []) of
                    true -> Fm;
                    false -> al_put(Fm, File, al_at(Sr, 2))
                end
            )
    end.

%% Earliest of two `string-find` results (-1 = absent).
xa_dw_min_pos(A, B) ->
    case (A < 0) of
        true -> B;
        false -> case (B < 0) of
            true -> A;
            false -> case (A < B) of
                true -> A;
                false -> B
            end
        end
    end.

%% Record every runtime definition site of runtime source `s` from byte `i` as `(name . offset)` entries: Alien-S
%% v2 routines (`routine "NAME"`, built literally or with `(list 'routine "NAME" ...)`), target-matching ASM labels
%% (`(label "NAME"` on x86-64; indented `(list 'lbl "NAME"` and `(cons '(lbl "NAME"` on AArch64), Typed Alien-S
%% definitions (`(def rt_NAME`) and embedded standard library functions (`(defun NAME` / `(defun-local NAME`).
xa_dw_rt_entries(S, I, N, A64, Acc) ->
    R = string_find(S, "routine \"", I),
    L = case al_truthy(A64) of
        true -> -1;
        false -> string_find(S, "(label \"", I)
    end,
    A = case al_truthy(A64) of
        true -> string_find(S, "\n    (list 'lbl \"", I);
        false -> -1
    end,
    C = case al_truthy(A64) of
        true -> string_find(S, "(cons '(lbl \"", I);
        false -> -1
    end,
    D = string_find(S, "(def rt_", I),
    U = string_find(S, "(defun ", I),
    K = string_find(S, "(defun-local ", I),
    J = xa_dw_min_pos(
        xa_dw_min_pos(xa_dw_min_pos(R, L), xa_dw_min_pos(A, C)),
        xa_dw_min_pos(D, xa_dw_min_pos(U, K))
    ),
    case (J < 0) of
        true -> lists:reverse(Acc);
        false -> case ((J =:= D) orelse (J =:= U) orelse (J =:= K)) of
            true -> B = al_wrap((J + case (J =:= D) of
    true -> 5;
    false -> case (J =:= U) of
        true -> 7;
        false -> 13
    end
end)),
            E = case (B < N) of
                true -> xa_std_scan_atom(S, al_wrap((B + 1)), N);
                false -> B
            end,
            xa_dw_rt_entries(
                S,
                E,
                N,
                A64,
                case ((B >= N) orelse al_truthy(xa_std_is_delim(al_at(S, B)))) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_sub(S, B, E), J), Acc)
                end
            );
            false -> Q = al_wrap((string_find(S, "\"", J) + 1)),
            E_1 = string_find(S, "\"", Q),
            Off = case (J =:= A) of
                true -> al_wrap((J + 1));
                false -> J
            end,
            case (E_1 < 0) of
                true -> lists:reverse(Acc);
                false -> xa_dw_rt_entries(S, al_wrap((E_1 + 1)), N, A64, al_cons(al_cons(al_sub(S, Q, E_1), Off), Acc))
            end
        end
    end.

%% Scan runtime source `s` of file index `file` into the name -> `(file . line)` map `m` for target `a64`
%% (a later definition of a name replaces an earlier one, as `xa-dw-lines-map` adds them).
xa_dw_scan_rt_source(S, File, M, A64) ->
    Ents = xa_dw_rt_entries(S, 0, al_len(S), A64, nil),
    Offs = xa_dw_ents_offs(Ents, nil),
    Lm = xa_dw_off_line_map(Offs, xa_dw_offs_lines(S, Offs, 0, 1, nil), #{}),
    xa_dw_lines_map(xa_dw_ents_names(Ents, nil), xa_dw_ents_lines(Ents, Lm, nil), File, M).

%% Scan every readable runtime source of `paths` (file indices from 1) into one name -> `(file . line)` map for `a64`.
% !caps: (!fs-ro !try)
xa_dw_scan_rt_sources(Paths, File, M, A64) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> M;
        false ->
            R = al_try(fun() -> read_file(al_car(Paths)) end),
            Txt = case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
                true -> al_at(R, 1);
                false -> nil
            end,
            xa_dw_scan_rt_sources(
                al_cdr(Paths),
                al_wrap((File + 1)),
                case (Txt =:= nil orelse Txt =:= []) of
                    true -> M;
                    false -> xa_dw_scan_rt_source(Txt, File, M, A64)
                end,
                A64
            )
    end.

%% Lexically normalized form of absolute path `p` (other paths unchanged): empty and `.` segments dropped, each `..`
%% removing the segment before it (never above the root), no trailing slash ("/" for the root itself).
xa_dw_norm_path(P) ->
    case (not (is_list(P) andalso (al_len(P) > 0) andalso (al_at(P, 0) =:= 47))) of
        true -> P;
        false ->
            Segs = xa_dw_norm_segs(P, 1, al_len(P), nil),
            case (Segs =:= nil orelse Segs =:= []) of
                true -> "/";
                false -> xa_dw_join(xa_dw_norm_join(lists:reverse(Segs), nil))
            end
    end.

%% Push the segments of `p[i..n)` onto the reversed stack `acc`, applying the `.`, empty and `..` rules.
xa_dw_norm_segs(P, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            J = string_find(P, "/", I),
            E = case (J < 0) of
                true -> N;
                false -> J
            end,
            Seg = al_sub(P, I, E),
            xa_dw_norm_segs(
                P,
                al_wrap((E + 1)),
                N,
                case ((al_len(Seg) =:= 0) orelse (Seg =:= ".")) of
                    true -> Acc;
                    false -> case (Seg =:= "..") of
                        true -> case (Acc =:= nil orelse Acc =:= []) of
                            true -> Acc;
                            false -> al_cdr(Acc)
                        end;
                        false -> al_cons(Seg, Acc)
                    end
                end
            )
    end.

%% `("/" a "/" b ...)` from the segments `(a b ...)`.
xa_dw_norm_join(Segs, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_norm_join(al_cdr(Segs), [al_car(Segs) | al_cons("/", Acc)])
    end.

%% `xa-dw-norm-path` over a list of paths.
xa_dw_norm_all(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_norm_all(al_cdr(Ps), al_cons(xa_dw_norm_path(al_car(Ps)), Acc))
    end.

%% The prefix maps with each old prefix made absolute against the compilation directory `cdir` and normalized.
xa_dw_resolve_maps(Maps, Cdir, Acc) ->
    case (Maps =:= nil orelse Maps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Old = al_car(al_car(Maps)),
            Abs = case ((al_len(Old) > 0) andalso (al_at(Old, 0) =:= 47)) of
                true -> Old;
                false -> (Cdir ++ ("/" ++ Old))
            end,
            xa_dw_resolve_maps(
                al_cdr(Maps),
                Cdir,
                al_cons(al_cons(xa_dw_norm_path(Abs), al_cdr(al_car(Maps))), Acc)
            )
    end.

%% The first `(old . new)` of `maps` whose old is `p` itself or a directory prefix of it, or nil.
xa_dw_map_find(Maps, P) ->
    case (Maps =:= nil orelse Maps =:= []) of
        true -> nil;
        false -> case al_truthy(xa_dw_dir_prefix_p(P, al_car(al_car(Maps)))) of
            true -> al_car(Maps);
            false -> xa_dw_map_find(al_cdr(Maps), P)
        end
    end.

%% True when the non-empty `old` equals `p` or is a prefix of it ending at a `/` boundary.
xa_dw_dir_prefix_p(P, Old) ->
    N = al_len(Old),
    case (N > 0) of
        true ->
            case al_truthy(xa_dw_prefix_p(P, Old)) of
                true ->
                    ((N =:= al_len(P)) orelse (al_at(Old, al_wrap((N - 1))) =:= 47) orelse (al_at(P, N) =:= 47));
                false -> nil
            end;
        false -> nil
    end.

%% `p` with the prefix of its first matching map replaced, else `p`. The remainder keeps exactly one `/` between
%% the new prefix and the rest of the path (the old prefix may be the root, the new one may end in `/`).
xa_dw_map_path(Maps, P) ->
    M = xa_dw_map_find(Maps, P),
    case (M =:= nil orelse M =:= []) of
        true -> P;
        false ->
            Rest0 = al_sub(P, al_len(al_car(M)), al_len(P)),
            Rest = case ((al_len(Rest0) > 0) andalso (not (al_at(Rest0, 0) =:= 47))) of
                true -> ("/" ++ Rest0);
                false -> Rest0
            end,
            Nw = al_cdr(M),
            Nn = al_len(Nw),
            Nw2 = case ((Nn > 0) andalso (al_at(Nw, al_wrap((Nn - 1))) =:= 47) andalso (al_len(Rest) > 0)) of
                true -> al_sub(Nw, 0, al_wrap((Nn - 1)));
                false -> Nw
            end,
            (Nw2 ++ Rest)
    end.

%% `xa-dw-map-path` over a list of paths.
xa_dw_map_all(Maps, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_dw_map_all(Maps, al_cdr(Ps), al_cons(xa_dw_map_path(Maps, al_car(Ps)), Acc))
    end.

%% Paths relative to `root` (each `root/...` loses that prefix; others stay as they are).
xa_dw_rel_all(Root, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            R = case is_list(Root) of
                true -> (Root ++ "/");
                false -> nil
            end,
            xa_dw_rel_all(
                Root,
                al_cdr(Ps),
                al_cons(case (al_truthy(R) andalso al_truthy(xa_dw_prefix_p(P, R))) of
                    true -> al_sub(P, al_len(R), al_len(P));
                    false -> P
                end, Acc)
            )
    end.

%% Displayed names of the `-g` source description `(comp-dir programs runtimes maps runtime-root)`:
%% `#(comp-dir programs runtime-comp-dir runtimes)`, normalized and mapped (relative map prefixes resolved against
%% comp-dir). The runtime compilation directory is the mapped checkout root when a map covers it, else "." (runtime
%% file names are then `src/...` relative to wherever the debugger runs).
xa_dw_display(Dbg) ->
    Cdir = xa_dw_norm_path(al_nth(0, Dbg)),
    Maps = xa_dw_resolve_maps(
        al_nth(3, Dbg),
        case is_list(Cdir) of
            true -> Cdir;
            false -> "/"
        end,
        nil
    ),
    Root = case is_list(al_nth(4, Dbg)) of
        true -> xa_dw_norm_path(al_nth(4, Dbg));
        false -> nil
    end,
    al_vec([
        xa_dw_map_path(Maps, Cdir),
        xa_dw_map_all(Maps, xa_dw_norm_all(al_nth(1, Dbg), nil), nil),
        case (is_list(Root) andalso al_truthy(xa_dw_map_find(Maps, Root))) of
            true -> xa_dw_map_path(Maps, Root);
            false -> "."
        end,
        xa_dw_rel_all(al_nth(4, Dbg), al_nth(2, Dbg), nil)
    ]).

%% Producer string of the compile units.
xa_dw_producer() ->
    "Alien compiler (alien -g, DWARF 4 statement lines)".

%% DWARF language code of the CUs: the start of the user range (0x8000), so consumers treat the source as an
%% unknown language instead of applying C or assembler conventions.
xa_dw_lang() ->
    32768.

%% Initialize a deduplicated `.debug_str` builder `#(str->off chunks-rev next-off)` with the empty string at 0.
xa_dw_strtab_new() ->
    al_vec([al_put(#{}, "", 0), [xa_dw_u8(0)], 1]).

%% Intern string `s` in `.debug_str` builder `st`, returning `(offset . new-st)`.
xa_dw_strtab_add(S, St) ->
    M = al_at(St, 0),
    Hit = maps:get(S, M, nil),
    case is_number(Hit) of
        true -> al_cons(Hit, St);
        false ->
            Off = al_at(St, 2),
            al_cons(Off, al_vec([
    al_put(M, S, Off),
    al_cons(xa_dw_cstr(S), al_at(St, 1)),
    al_wrap((Off + al_wrap((al_len(S) + 1))))
]))
    end.

%% Finalize `.debug_str` builder `st` into one byte string.
xa_dw_strtab_bytes(St) ->
    xa_dw_join(lists:reverse(al_at(St, 1))).

%% Module prefix up to and including the last `/` in `s`, or `""` when unqualified.
xa_dw_mod_pfx(S, I, Last) ->
    case (I >= al_len(S)) of
        true ->
            case (Last < 0) of
                true -> "";
                false -> al_sub(S, 0, al_wrap((Last + 1)))
            end;
        false ->
            xa_dw_mod_pfx(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Resolve non-generic `(type Name Target)` alias chains up to `depth` steps (cycle-safe), honoring module prefix `pfx`.
xa_dw_resolve_alias(Nm, Aliases, Pfx, Depth) ->
    case ((Depth =< 0) orelse (Aliases =:= nil orelse Aliases =:= [])) of
        true -> Nm;
        false ->
            Q = ((al_len(Pfx) > 0) andalso (string_find(Nm, "/", 0) < 0)),
            Hit = case al_truthy(Q) of
                true -> maps:get((Pfx ++ Nm), Aliases, nil);
                false -> nil
            end,
            Tgt = case is_list(Hit) of
                true -> Hit;
                false -> maps:get(Nm, Aliases, nil)
            end,
            case ((not is_list(Tgt)) orelse (Tgt =:= Nm)) of
                true -> Nm;
                false ->
                    Npfx = case (string_find(Nm, "/", 0) >= 0) of
                        true -> xa_dw_mod_pfx(Nm, 0, -1);
                        false -> Pfx
                    end,
                    xa_dw_resolve_alias(Tgt, Aliases, Npfx, al_wrap((Depth - 1)))
            end
    end.

%% Map a declared struct field type name (resolving `(type ...)` aliases) to a raw-unbox key (`"i64"`, `"f64"`, `"val"`).
xa_dw_field_ty(Tname, Aliases, Pfx) ->
    S = xa_dw_resolve_alias(string:lowercase(Tname), Aliases, Pfx, 16),
    case ((S =:= "i64") orelse (S =:= "fixnum")) of
        true -> "i64";
        false -> case ((S =:= "f64") orelse (S =:= "float")) of
            true -> "f64";
            false -> "val"
        end
    end.

%% True when lowercased symbol `s` is a built-in type name or `!T` unique container type.
xa_dw_builtin_ty_p(S) ->
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true -> xa_type_fbip_base_p(al_sub(S, 1, al_len(S)));
        false -> case al_truthy(xa_num_prim_name_p(S)) of
            true -> true;
            false -> case al_truthy(xa_builtin_type_name_p(S)) of
                true -> (not ((S =:= "values") orelse
    (S =:= "struct") orelse
    (S =:= "data") orelse
    (S =:= "type") orelse
    (S =:= "module") orelse
    (S =:= "import") orelse
    (S =:= "t") orelse
    (S =:= "nil") orelse
    (S =:= "_") orelse
    (S =:= "?") orelse
    (S =:= "or") orelse
    (S =:= "tuple")));
                false -> nil
            end
        end
    end.

%% True when lowercased symbol `s` is a type expression in a 2-element struct field spec `(a b)`.
%% Mirrors `xa-mac-field-texpr-p-in`: built-in type, qualified `mod/Type`, generic type param, or declared type name.
xa_dw_texpr_sym_p(S, Tnames, Tpset, Pfx) ->
    case xa_dw_builtin_ty_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((string_find(S, "/", 0) >= 0) orelse
                maps:is_key(S, Tpset) orelse
                maps:is_key(S, Tnames) orelse
                ((al_len(Pfx) > 0) andalso maps:is_key((Pfx ++ S), Tnames)))
    end.

%% True when every `(fname . fty)` pair in `fs` has field type `want`.
xa_dw_all_field_ty_p(Fs, Want) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Fs)) =:= Want) of
            true -> xa_dw_all_field_ty_p(al_cdr(Fs), Want);
            false -> nil
        end
    end.

%% Read items inside a parenthesized list from `i` up to `)` as forward `(sym-str . is-list-p)` pairs.
xa_dw_list_items(S, I, N, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> lists:reverse(Acc);
        false -> case (al_at(S, J) =:= 40) of
            true -> R = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_list_items(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                al_cons(al_cons(case (R =:= nil orelse R =:= []) of
                    true -> "any";
                    false -> al_car(R)
                end, true), Acc)
            );
            false -> R_1 = xa_dw_read_sym(S, J, N),
            xa_dw_list_items(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                case (R_1 =:= nil orelse R_1 =:= []) of
                    true -> Acc;
                    false -> al_cons([al_car(R_1)], Acc)
                end
            )
        end
    end.

%% Build a map of generic type parameter names from `(Name a ...)` header items `cdr-items`.
xa_dw_tparams_map(Items, M) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> M;
        false -> xa_dw_tparams_map(al_cdr(Items), al_put(M, al_car(al_car(Items)), true))
    end.

%% Append untyped `(name . "val")` pairs for each `(sym . is-list-p)` item in `xs` onto `acc`.
xa_dw_untyped_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_dw_untyped_items(al_cdr(Xs), al_cons(al_cons(al_car(al_car(Xs)), "val"), Acc))
    end.

%% Parse struct/variant field specs from `i` to `)` into ordered `(field-name . type-key)` pairs.
%% Mirrors `xa-mac-field-texpr-p-in`: a sole parenthesized form `(a b ...)` is a single typed field only when
%% its tail is empty or a refinement list and `b` is a list or recognized type name; otherwise it is a grouped
%% untyped field list `(defstruct pt (x y))`. ADT variants (`data-p` non-nil) never use grouped lists.
xa_dw_struct_field_specs(S, I, N, DataP, Tnames, Aliases, Tpset, Pfx, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> lists:reverse(Acc);
        false -> case (al_at(S, J) =:= 40) of
            true -> Nxt = xa_dw_skip_datum(S, J, N, 0),
            More = begin
                K = xa_dw_skip_ws(S, Nxt, N),
                ((K < N) andalso (not (al_at(S, K) =:= 41)))
            end,
            Items = xa_dw_list_items(S, al_wrap((J + 1)), N, nil),
            Nxs = al_len(Items),
            TailOk = case (Nxs =:= 2) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (Nxs =:= 3) of true -> al_cdr(al_nth(2, Items)); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((Nxs >= 3) andalso (al_car(al_nth(2, Items)) =:= ":where"))
                    end
            end,
            TexprOk = case (Nxs >= 2) of
                true ->
                    case al_cdr(al_nth(1, Items)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_dw_texpr_sym_p(al_car(al_nth(1, Items)), Tnames, Tpset, Pfx)
                    end;
                false -> nil
            end,
            case (Items =:= nil orelse Items =:= []) of
                true -> xa_dw_struct_field_specs(S, Nxt, N, DataP, Tnames, Aliases, Tpset, Pfx, Acc);
                false -> case al_truthy(DataP) of
                    true -> xa_dw_struct_field_specs(
                        S,
                        Nxt,
                        N,
                        DataP,
                        Tnames,
                        Aliases,
                        Tpset,
                        Pfx,
                        al_cons(al_cons(al_car(al_nth(0, Items)), "val"), Acc)
                    );
                    false -> case (al_truthy(More) orelse
                        (not (Acc =:= nil orelse Acc =:= [])) orelse
                        (al_truthy(TailOk) andalso al_truthy(TexprOk))) of
                        true -> xa_dw_struct_field_specs(
                            S,
                            Nxt,
                            N,
                            DataP,
                            Tnames,
                            Aliases,
                            Tpset,
                            Pfx,
                            al_cons(al_cons(al_car(al_nth(0, Items)), case al_pairp(al_cdr(Items)) of
                                true -> xa_dw_field_ty(al_car(al_nth(1, Items)), Aliases, Pfx);
                                false -> "val"
                            end), Acc)
                        );
                        false -> xa_dw_struct_field_specs(
                            S,
                            Nxt,
                            N,
                            DataP,
                            Tnames,
                            Aliases,
                            Tpset,
                            Pfx,
                            xa_dw_untyped_items(Items, Acc)
                        )
                    end
                end
            end;
            false -> R = xa_dw_read_sym(S, J, N),
            xa_dw_struct_field_specs(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                DataP,
                Tnames,
                Aliases,
                Tpset,
                Pfx,
                case (R =:= nil orelse R =:= []) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_car(R), "val"), Acc)
                end
            )
        end
    end.

%% Convert `(fname . fty)` pairs into `#(fname fty byte-offset)` records starting at `off` (8-byte stride).
%% When `force-val` is non-nil (boxed structs and ADTs), every field has type `"val"` (`aln_value`).
xa_dw_make_field_recs(Fs, Off, ForceVal, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fty = case al_truthy(ForceVal) of
                true -> "val";
                false -> al_cdr(al_car(Fs))
            end,
            xa_dw_make_field_recs(
                al_cdr(Fs),
                al_wrap((Off + 8)),
                ForceVal,
                al_cons(al_vec([al_car(al_car(Fs)), Fty, Off]), Acc)
            )
    end.

%% Collect compound struct specs for a `data` ADT's variants from `i` to `)`.
xa_dw_data_struct_specs(S, I, N, Pfx, Tnames, Aliases, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> Acc;
        false -> case (al_at(S, J) =:= 40) of
            true -> Nxt = xa_dw_skip_datum(S, J, N, 0),
            R = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            case (R =:= nil orelse R =:= []) of
                true -> xa_dw_data_struct_specs(S, Nxt, N, Pfx, Tnames, Aliases, Acc);
                false ->
                    Vn = (Pfx ++ al_car(R)),
                    Fs = xa_dw_struct_field_specs(S, al_cdr(R), N, true, Tnames, Aliases, #{}, Pfx, nil),
                    Frecs = al_cons(al_vec(["_tag", "val", 16]), xa_dw_make_field_recs(Fs, 24, true, nil)),
                    Bsz = al_wrap((24 + al_wrap((8 * al_len(Fs))))),
                    xa_dw_data_struct_specs(
                        S,
                        Nxt,
                        N,
                        Pfx,
                        Tnames,
                        Aliases,
                        al_cons(al_vec([Vn, ("data-var:" ++ string:lowercase(Vn)), Bsz, Frecs]), Acc)
                    )
            end;
            false -> xa_dw_data_struct_specs(S, xa_dw_skip_datum(S, J, N, 0), N, Pfx, Tnames, Aliases, Acc)
        end
    end.

%% Extract struct/ADT specs from one list form starting at `j` with head `hd` ending at `he`.
%% Non-generic structs with 1..6 all-`i64` or all-`f64` fields (after resolving `(type ...)` aliases) use
%% unboxed layout at offset 16; all other structs and ADTs use boxed `vec` layout at offset 24 (ADT `_tag` at 16).
xa_dw_form_structs(S, N, Hd, He, Pfx, Tnames, Aliases, Acc) ->
    case ((Hd =:= "struct") orelse (Hd =:= "defstruct")) of
        true -> K = xa_dw_skip_ws(S, He, N),
        IsGen = ((K < N) andalso (al_at(S, K) =:= 40)),
        Nm = xa_dw_read_def_name(S, He, N),
        Tpset = case al_truthy(IsGen) of
            true -> xa_dw_tparams_map(al_cdr(xa_dw_list_items(S, al_wrap((K + 1)), N, nil)), #{});
            false -> #{}
        end,
        After = xa_dw_skip_datum(S, K, N, 0),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> Acc;
            false ->
                Qn = (Pfx ++ Nm),
                Fs = xa_dw_struct_field_specs(S, After, N, nil, Tnames, Aliases, Tpset, Pfx, nil),
                Nf = al_len(Fs),
                IsRaw = case (not al_truthy(IsGen)) of
                    true ->
                        case (Nf >= 1) of
                            true ->
                                case (Nf =< 6) of
                                    true ->
                                        case xa_dw_all_field_ty_p(Fs, "i64") of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                xa_dw_all_field_ty_p(Fs, "f64")
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                Frecs = case al_truthy(IsRaw) of
                    true -> xa_dw_make_field_recs(Fs, 16, nil, nil);
                    false -> xa_dw_make_field_recs(Fs, 24, true, nil)
                end,
                Bsz = al_wrap((case al_truthy(IsRaw) of
    true -> 16;
    false -> 24
end + al_wrap((8 * Nf)))),
                al_cons(al_vec([Qn, ("struct:" ++ string:lowercase(Qn)), Bsz, Frecs]), Acc)
        end;
        false -> case (Hd =:= "data") of
            true -> K_1 = xa_dw_skip_ws(S, He, N),
            Nm_1 = xa_dw_read_def_name(S, He, N),
            After_1 = xa_dw_skip_datum(S, K_1, N, 0),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> Acc;
                false ->
                    Qn_1 = (Pfx ++ Nm_1),
                    Base = al_vec([Qn_1, ("struct:" ++ string:lowercase(Qn_1)), 24, [al_vec(["_tag", "val", 16])]]),
                    xa_dw_data_struct_specs(S, After_1, N, Pfx, Tnames, Aliases, al_cons(Base, Acc))
            end;
            false -> Acc
        end
    end.

%% Record declared type names (`struct`/`defstruct`/`data`/`newtype`/`type`) and non-generic `(type Name Target)`
%% aliases from one list form into `(tnames . aliases)`.
xa_dw_tdecl_form(S, N, Hd, He, Pfx, St) ->
    case ((Hd =:= "struct") orelse (Hd =:= "defstruct") orelse (Hd =:= "data") orelse (Hd =:= "newtype")) of
        true -> Nm = xa_dw_read_def_name(S, He, N),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> St;
            false -> al_cons(al_put(al_car(St), (Pfx ++ Nm), true), al_cdr(St))
        end;
        false -> case (Hd =:= "type") of
            true -> K = xa_dw_skip_ws(S, He, N),
            IsGen = ((K < N) andalso (al_at(S, K) =:= 40)),
            Nm_1 = xa_dw_read_def_name(S, He, N),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> St;
                false ->
                    Qn = (Pfx ++ Nm_1),
                    Tn1 = al_put(al_car(St), Qn, true),
                    After = xa_dw_skip_datum(S, K, N, 0),
                    Tgt = case al_truthy(IsGen) of
                        true -> nil;
                        false -> xa_dw_read_def_name(S, After, N)
                    end,
                    al_cons(Tn1, case is_list(Tgt) of
    true -> al_put(al_cdr(St), Qn, Tgt);
    false -> al_cdr(St)
end)
            end;
            false -> St
        end
    end.

%% Scan `(module m ...)` body forms from `i` to `)` for type declarations and aliases into `(tnames . aliases)`.
xa_dw_tdecl_mod(S, I, N, Pfx, St) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> St;
        false -> case (al_at(S, J) =:= 40) of
            true -> H = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_tdecl_mod(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                Pfx,
                case (H =:= nil orelse H =:= []) of
                    true -> St;
                    false -> xa_dw_tdecl_form(S, N, al_car(H), al_cdr(H), Pfx, St)
                end
            );
            false -> xa_dw_tdecl_mod(S, xa_dw_skip_datum(S, J, N, 0), N, Pfx, St)
        end
    end.

%% Scan top-level forms of source text `s` from `i` for type declarations and aliases into `(tnames . aliases)`.
xa_dw_tdecl_top(S, I, N, St) ->
    J = xa_dw_skip_ws(S, I, N),
    case (J >= N) of
        true -> St;
        false ->
            E = xa_dw_skip_datum(S, J, N, 0),
            H = case (al_at(S, J) =:= 40) of
                true -> xa_dw_read_sym(S, al_wrap((J + 1)), N);
                false -> nil
            end,
            Hd = case (H =:= nil orelse H =:= []) of
                true -> "";
                false -> al_car(H)
            end,
            case (Hd =:= "module") of
                true -> M = xa_dw_read_sym(S, al_cdr(H), N),
                xa_dw_tdecl_top(
                    S,
                    E,
                    N,
                    case (M =:= nil orelse M =:= []) of
                        true -> St;
                        false -> xa_dw_tdecl_mod(S, al_cdr(M), N, (al_car(M) ++ "/"), St)
                    end
                );
                false -> case (H =:= nil orelse H =:= []) of
                    true -> xa_dw_tdecl_top(S, E, N, St);
                    false -> xa_dw_tdecl_top(S, E, N, xa_dw_tdecl_form(S, N, Hd, al_cdr(H), "", St))
                end
            end
    end.

%% Scan `(module m ...)` body forms from `i` to `)` for `defstruct`/`struct`/`data` declarations.
xa_dw_scan_structs_mod(S, I, N, Pfx, Tnames, Aliases, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case ((J >= N) orelse (al_at(S, J) =:= 41)) of
        true -> Acc;
        false -> case (al_at(S, J) =:= 40) of
            true -> H = xa_dw_read_sym(S, al_wrap((J + 1)), N),
            xa_dw_scan_structs_mod(
                S,
                xa_dw_skip_datum(S, J, N, 0),
                N,
                Pfx,
                Tnames,
                Aliases,
                case (H =:= nil orelse H =:= []) of
                    true -> Acc;
                    false -> xa_dw_form_structs(S, N, al_car(H), al_cdr(H), Pfx, Tnames, Aliases, Acc)
                end
            );
            false -> xa_dw_scan_structs_mod(S, xa_dw_skip_datum(S, J, N, 0), N, Pfx, Tnames, Aliases, Acc)
        end
    end.

%% Scan top-level forms of source text `s` from `i` for `defstruct`/`struct`/`data` declarations.
xa_dw_scan_structs_top(S, I, N, Tnames, Aliases, Acc) ->
    J = xa_dw_skip_ws(S, I, N),
    case (J >= N) of
        true -> Acc;
        false ->
            E = xa_dw_skip_datum(S, J, N, 0),
            H = case (al_at(S, J) =:= 40) of
                true -> xa_dw_read_sym(S, al_wrap((J + 1)), N);
                false -> nil
            end,
            Hd = case (H =:= nil orelse H =:= []) of
                true -> "";
                false -> al_car(H)
            end,
            case (Hd =:= "module") of
                true -> M = xa_dw_read_sym(S, al_cdr(H), N),
                xa_dw_scan_structs_top(
                    S,
                    E,
                    N,
                    Tnames,
                    Aliases,
                    case (M =:= nil orelse M =:= []) of
                        true -> Acc;
                        false -> xa_dw_scan_structs_mod(S, al_cdr(M), N, (al_car(M) ++ "/"), Tnames, Aliases, Acc)
                    end
                );
                false -> case (H =:= nil orelse H =:= []) of
                    true -> xa_dw_scan_structs_top(S, E, N, Tnames, Aliases, Acc);
                    false -> xa_dw_scan_structs_top(
                        S,
                        E,
                        N,
                        Tnames,
                        Aliases,
                        xa_dw_form_structs(S, N, Hd, al_cdr(H), "", Tnames, Aliases, Acc)
                    )
                end
            end
    end.

%% Read readable source files from `paths` into a forward list of texts.
% !caps: (!fs-ro !try)
xa_dw_read_texts(Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_try(fun() -> read_file(al_car(Paths)) end),
            Txt = case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
                true -> al_at(R, 1);
                false -> nil
            end,
            xa_dw_read_texts(
                al_cdr(Paths),
                case (Txt =:= nil orelse Txt =:= []) of
                    true -> Acc;
                    false -> al_cons(Txt, Acc)
                end
            )
    end.

%% Pass 1 over source texts `txts`: collect `(tnames . aliases)`.
xa_dw_tdecl_texts(Txts, St) ->
    case (Txts =:= nil orelse Txts =:= []) of
        true -> St;
        false ->
            Txt = al_car(Txts),
            N = al_len(Txt),
            S0 = case ((N >= 2) andalso al_truthy(string_eq_at(Txt, 0, "#!"))) of
                true -> xa_std_tok_comment(Txt, 2, N);
                false -> 0
            end,
            xa_dw_tdecl_texts(al_cdr(Txts), xa_dw_tdecl_top(Txt, S0, N, St))
    end.

%% Pass 2 over source texts `txts`: collect reversed `#(name key byte-size fields)` struct/ADT specs.
xa_dw_scan_structs_texts(Txts, Tnames, Aliases, Acc) ->
    case (Txts =:= nil orelse Txts =:= []) of
        true -> Acc;
        false ->
            Txt = al_car(Txts),
            N = al_len(Txt),
            S0 = case ((N >= 2) andalso al_truthy(string_eq_at(Txt, 0, "#!"))) of
                true -> xa_std_tok_comment(Txt, 2, N);
                false -> 0
            end,
            xa_dw_scan_structs_texts(
                al_cdr(Txts),
                Tnames,
                Aliases,
                xa_dw_scan_structs_top(Txt, S0, N, Tnames, Aliases, Acc)
            )
    end.

%% Deduplicate reversed struct/ADT specs by key (later definition wins) and return in declaration order.
xa_dw_dedup_structs(Rev, Seen, Acc) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Acc;
        false ->
            Sp = al_car(Rev),
            K = al_at(Sp, 1),
            case maps:is_key(K, Seen) of
                true -> xa_dw_dedup_structs(al_cdr(Rev), Seen, Acc);
                false -> xa_dw_dedup_structs(al_cdr(Rev), al_put(Seen, K, true), al_cons(Sp, Acc))
            end
    end.

%% Scan all program source files `paths` for `defstruct`/`struct`/`data` specs (main source last so it wins).
% !caps: (!fs-ro !try)
xa_dw_scan_structs(Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            Ordered = (al_cdr(Paths) ++ [al_car(Paths)]),
            Txts = xa_dw_read_texts(Ordered, nil),
            Td = xa_dw_tdecl_texts(Txts, al_cons(#{}, #{})),
            A2 = xa_dw_scan_structs_texts(Txts, al_car(Td), al_cdr(Td), nil),
            xa_dw_dedup_structs(A2, #{}, nil)
    end.

%% The abbreviation table (all string attributes use `DW_FORM_strp` = 14 into `.debug_str`):
%% 1 CU, 2 subprogram (decl, no kids), 3 subprogram (no decl, no kids), 4 subprogram (decl, frame_base, kids),
%% 5 formal_parameter (loclist), 6 formal_parameter (no loc), 7 base_type,
%% 8 variable (loclist), 9 variable (exprloc), 10 abstract subprogram (DW_INL_inlined),
%% 11 inlined_subroutine (no kids), 12 inlined_subroutine (with kids), 13 lexical_block (with kids),
%% 14 structure_type (with member kids), 15 member, 16 pointer_type.
xa_dw_abbrev() ->
    xa_dwc_bytes(
        lists:reverse([
            1,
            17,
            1,
            37,
            14,
            19,
            5,
            3,
            14,
            27,
            14,
            17,
            1,
            85,
            23,
            16,
            23,
            0,
            0,
            2,
            46,
            0,
            3,
            14,
            58,
            15,
            59,
            15,
            17,
            1,
            18,
            6,
            0,
            0,
            3,
            46,
            0,
            3,
            14,
            17,
            1,
            18,
            6,
            0,
            0,
            4,
            46,
            1,
            3,
            14,
            58,
            15,
            59,
            15,
            17,
            1,
            18,
            6,
            64,
            24,
            0,
            0,
            5,
            5,
            0,
            3,
            14,
            73,
            19,
            2,
            23,
            0,
            0,
            6,
            5,
            0,
            3,
            14,
            73,
            19,
            0,
            0,
            7,
            36,
            0,
            3,
            14,
            62,
            11,
            11,
            11,
            0,
            0,
            8,
            52,
            0,
            3,
            14,
            58,
            15,
            59,
            15,
            73,
            19,
            2,
            23,
            0,
            0,
            9,
            52,
            0,
            3,
            14,
            58,
            15,
            59,
            15,
            73,
            19,
            2,
            24,
            0,
            0,
            10,
            46,
            0,
            3,
            14,
            58,
            15,
            59,
            15,
            32,
            11,
            0,
            0,
            11,
            29,
            0,
            49,
            19,
            17,
            1,
            18,
            6,
            88,
            15,
            89,
            15,
            0,
            0,
            12,
            29,
            1,
            49,
            19,
            17,
            1,
            18,
            6,
            88,
            15,
            89,
            15,
            0,
            0,
            13,
            11,
            1,
            17,
            1,
            18,
            6,
            0,
            0,
            14,
            19,
            1,
            3,
            14,
            11,
            15,
            0,
            0,
            15,
            13,
            0,
            3,
            14,
            73,
            19,
            56,
            15,
            0,
            0,
            16,
            15,
            0,
            11,
            11,
            73,
            19,
            0,
            0,
            0
        ])
    ).

%% Emit one DWARF 4 base type (`DW_TAG_base_type`, abbrev 7) into `st`, returning `#(bytes st1 rels1)`.
xa_dw_one_base_type(Name, Enc, Sz, Pos, St, ElfRel, Rels) ->
    Sr = xa_dw_strtab_add(Name, St),
    B = xa_dw_join([xa_dw_u8(7), xa_dw_u32(al_car(Sr)), xa_dw_u8(Enc), xa_dw_u8(Sz)]),
    R1 = case al_truthy(ElfRel) of
        true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], Rels);
        false -> Rels
    end,
    al_vec([B, al_cdr(Sr), R1]).

%% Emit the four Alien DWARF base types (`aln_value`, `i64`, `f64`, `b1`) starting at CU offset `off` (section
%% offset `pos`): returns `#(bytes type-key->cu-offset-map st1 rels1)`.
xa_dw_base_types_st(Off, Pos, St, ElfRel, Rels) ->
    R0 = xa_dw_one_base_type("aln_value", 5, 8, Pos, St, ElfRel, Rels),
    O1 = al_wrap((Off + 7)),
    P1 = al_wrap((Pos + 7)),
    R1 = xa_dw_one_base_type("i64", 5, 8, P1, al_at(R0, 1), ElfRel, al_at(R0, 2)),
    O2 = al_wrap((O1 + 7)),
    P2 = al_wrap((P1 + 7)),
    R2 = xa_dw_one_base_type("f64", 4, 8, P2, al_at(R1, 1), ElfRel, al_at(R1, 2)),
    O3 = al_wrap((O2 + 7)),
    P3 = al_wrap((P2 + 7)),
    R3 = xa_dw_one_base_type("b1", 2, 1, P3, al_at(R2, 1), ElfRel, al_at(R2, 2)),
    Tm = al_put(al_put(al_put(al_put(#{}, "val", Off), "i64", O1), "f64", O2), "b1", O3),
    al_vec([
        xa_dw_join([al_at(R0, 0), al_at(R1, 0), al_at(R2, 0), al_at(R3, 0)]),
        Tm,
        al_at(R3, 1),
        al_at(R3, 2)
    ]).

%% Emit `DW_TAG_member` DIEs (abbrev 15) for struct fields `fs` at section offset `pos`, returning `#(bytes st1 rels1)`.
xa_dw_struct_members(Fs, TyMap, Pos, St, ElfRel, Rels, Parts) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Parts)), St, Rels]);
        false ->
            F = al_car(Fs),
            Sr = xa_dw_strtab_add(al_at(F, 0), St),
            T0 = maps:get(al_at(F, 1), TyMap, nil),
            Ty = case is_number(T0) of
                true -> T0;
                false -> maps:get("val", TyMap, nil)
            end,
            Die = xa_dw_join([xa_dw_u8(15), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty), xa_dw_uleb(al_at(F, 2))]),
            R1 = case al_truthy(ElfRel) of
                true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], Rels);
                false -> Rels
            end,
            xa_dw_struct_members(
                al_cdr(Fs),
                TyMap,
                al_wrap((Pos + al_len(Die))),
                al_cdr(Sr),
                ElfRel,
                R1,
                al_cons(Die, Parts)
            )
    end.

%% Emit `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs for struct/ADT specs `specs`
%% starting at CU offset `off` (section offset `pos`), updating `ty-map` with `key -> ptr-die-off`.
%% Returns `#(bytes ty-map1 st1 rels1)`.
xa_dw_struct_types_st(Specs, TyMap, Off, Pos, PtrSz, St, ElfRel, Rels, Parts) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Parts)), TyMap, St, Rels]);
        false ->
            Sp = al_car(Specs),
            Sr = xa_dw_strtab_add(al_at(Sp, 0), St),
            Head = xa_dw_join([xa_dw_u8(14), xa_dw_u32(al_car(Sr)), xa_dw_uleb(al_at(Sp, 2))]),
            R1 = case al_truthy(ElfRel) of
                true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], Rels);
                false -> Rels
            end,
            Mr = xa_dw_struct_members(
                al_at(Sp, 3),
                TyMap,
                al_wrap((Pos + al_len(Head))),
                al_cdr(Sr),
                ElfRel,
                R1,
                nil
            ),
            Sdie = xa_dw_join([Head, al_at(Mr, 0), xa_dw_u8(0)]),
            Slen = al_len(Sdie),
            Poff = al_wrap((Off + Slen)),
            Pdie = xa_dw_join([xa_dw_u8(16), xa_dw_u8(PtrSz), xa_dw_u32(Off)]),
            Tlen = al_wrap((Slen + al_len(Pdie))),
            Tm1 = al_put(TyMap, al_at(Sp, 1), Poff),
            xa_dw_struct_types_st(
                al_cdr(Specs),
                Tm1,
                al_wrap((Off + Tlen)),
                al_wrap((Pos + Tlen)),
                PtrSz,
                al_at(Mr, 1),
                ElfRel,
                al_at(Mr, 2),
                [Pdie | al_cons(Sdie, Parts)]
            )
    end.

%% Collect all distinct callee names from an inline node list (using mutual helper for nested children).
xa_dw_collect_inl_callees_kids(Kids, Seen, Acc) ->
    case (Kids =:= nil orelse Kids =:= []) of
        true -> al_cons(Seen, Acc);
        false -> xa_dw_collect_inl_callees(Kids, Seen, Acc)
    end.

%% Collect all distinct callee names referenced by inline span nodes `nodes`.
xa_dw_collect_inl_callees(Nodes, Seen, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Nd = al_car(Nodes),
            Nm = al_at(Nd, 0),
            S1 = case maps:is_key(Nm, Seen) of
                true -> Seen;
                false -> al_put(Seen, Nm, true)
            end,
            A1 = case maps:is_key(Nm, Seen) of
                true -> Acc;
                false -> al_cons(Nm, Acc)
            end,
            Kr = xa_dw_collect_inl_callees_kids(al_at(Nd, 5), S1, A1),
            xa_dw_collect_inl_callees(al_cdr(Nodes), al_car(Kr), al_cdr(Kr))
    end.

%% Collect all distinct callee names across all functions in `inl-spans` (`fn-start -> node-list`).
xa_dw_all_inl_callees(Ks, InlSpans, Seen, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = xa_dw_collect_inl_callees(maps:get(al_car(Ks), InlSpans, nil), Seen, Acc),
            xa_dw_all_inl_callees(al_cdr(Ks), InlSpans, al_car(R), al_cdr(R))
    end.

%% Emit abstract `DW_TAG_subprogram` DIEs (abbrev 10, `DW_INL_inlined`) for `callees` starting at CU offset `off`
%% (section offset `pos`): returns `#(bytes callee-name->cu-offset-map st1 rels1)`.
xa_dw_abstract_subs_st(Callees, Lmap, Off, Pos, St, ElfRel, Rels, Parts, M) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Parts)), M, St, Rels]);
        false ->
            Nm = al_car(Callees),
            Fl = case is_map(Lmap) of
                true -> xa_dw_get2(Lmap, Nm, xa_dw_line_key(Nm));
                false -> nil
            end,
            File = case (is_list(Fl) andalso Fl =/= []) of
                true -> al_car(Fl);
                false -> 1
            end,
            Line = case (is_list(Fl) andalso Fl =/= []) of
                true -> al_cdr(Fl);
                false -> 1
            end,
            Sr = xa_dw_strtab_add(Nm, St),
            Die = xa_dw_join([xa_dw_u8(10), xa_dw_u32(al_car(Sr)), xa_dw_uleb(File), xa_dw_uleb(Line), xa_dw_u8(1)]),
            R1 = case al_truthy(ElfRel) of
                true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], Rels);
                false -> Rels
            end,
            Dlen = al_len(Die),
            xa_dw_abstract_subs_st(
                al_cdr(Callees),
                Lmap,
                al_wrap((Off + Dlen)),
                al_wrap((Pos + Dlen)),
                al_cdr(Sr),
                ElfRel,
                R1,
                al_cons(Die, Parts),
                al_put(M, Nm, Off)
            )
    end.

%% Resolve a parameter entry `(list name loc-off ty-key)` or legacy `(name . loc-off)` into its CU type offset.
xa_dw_param_ty(P, TyMap) ->
    Tk = case (al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
        true -> al_nth(2, P);
        false -> "val"
    end,
    Hit = maps:get(Tk, TyMap, nil),
    case is_number(Hit) of
        true -> Hit;
        false -> maps:get("val", TyMap, nil)
    end.

%% Extract the optional `.debug_loc` offset from a parameter entry `(list name loc-off ty-key)` or `(name . loc-off)`.
xa_dw_param_loc(P) ->
    case al_pairp(al_cdr(P)) of
        true -> al_nth(1, P);
        false -> al_cdr(P)
    end.

%% DIEs of parameter entries `ps`, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
xa_dw_param_dies(Ps, TyMap, St, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Acc)), St);
        false ->
            P = al_car(Ps),
            Sr = xa_dw_strtab_add(al_car(P), St),
            Ty = xa_dw_param_ty(P, TyMap),
            Lo = xa_dw_param_loc(P),
            xa_dw_param_dies(
                al_cdr(Ps),
                TyMap,
                al_cdr(Sr),
                al_cons(case (Lo =:= nil orelse Lo =:= []) of
                    true -> xa_dw_join([xa_dw_u8(6), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty)]);
                    false -> xa_dw_join([xa_dw_u8(5), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty), xa_dw_u32(Lo)])
                end, Acc)
            )
    end.

%% DIEs of local variable entries `vs`, wrapping shadowed inner bindings in `DW_TAG_lexical_block` (abbrev 13),
%% threading `.debug_str` builder `st`; returns `(bytes . st1)`.
xa_dw_var_dies(Vs, TyMap, St, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Acc)), St);
        false ->
            V = al_car(Vs),
            Sr = xa_dw_strtab_add(al_at(V, 0), St),
            Ty0 = maps:get(al_at(V, 3), TyMap, nil),
            Ty = case is_number(Ty0) of
                true -> Ty0;
                false -> maps:get("val", TyMap, nil)
            end,
            File = case (al_at(V, 1) > 0) of
                true -> al_at(V, 1);
                false -> 1
            end,
            Line = case (al_at(V, 2) > 0) of
                true -> al_at(V, 2);
                false -> 1
            end,
            Expr = al_at(V, 5),
            Vdie = case is_list(Expr) of
                true ->
                    xa_dw_join(
                        [
                            xa_dw_u8(9),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_uleb(File),
                            xa_dw_uleb(Line),
                            xa_dw_u32(Ty),
                            xa_dw_uleb(al_len(Expr)),
                            Expr
                        ]
                    );
                false ->
                    xa_dw_join(
                        [
                            xa_dw_u8(8),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_uleb(File),
                            xa_dw_uleb(Line),
                            xa_dw_u32(Ty),
                            xa_dw_u32(al_at(V, 4))
                        ]
                    )
            end,
            Die = case ((al_len(V) > 8) andalso al_truthy(al_at(V, 6))) of
                true ->
                    xa_dw_join(
                        [
                            xa_dw_u8(13),
                            xa_dw_u64(al_at(V, 7)),
                            xa_dw_u32(al_wrap((al_at(V, 8) - al_at(V, 7)))),
                            Vdie,
                            xa_dw_u8(0)
                        ]
                    );
                false -> Vdie
            end,
            xa_dw_var_dies(al_cdr(Vs), TyMap, al_cdr(Sr), al_cons(Die, Acc))
    end.

%% Mutual helper for nested `DW_TAG_inlined_subroutine` children.
xa_dw_inl_dies_kids(Kids, AbsMap) ->
    xa_dw_inl_dies(Kids, AbsMap, nil).

%% DIEs of `DW_TAG_inlined_subroutine` nodes `#(callee call-file call-line lo hi kids)`.
xa_dw_inl_dies(Nodes, AbsMap, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            Nd = al_car(Nodes),
            Aoff = maps:get(al_at(Nd, 0), AbsMap, nil),
            Kids = al_at(Nd, 5),
            Cf = case (al_at(Nd, 1) > 0) of
                true -> al_at(Nd, 1);
                false -> 1
            end,
            Cl = case (al_at(Nd, 2) > 0) of
                true -> al_at(Nd, 2);
                false -> 1
            end,
            Lo = al_at(Nd, 3),
            Hi = al_at(Nd, 4),
            case ((not is_number(Aoff)) orelse (Lo >= Hi)) of
                true -> xa_dw_inl_dies(al_cdr(Nodes), AbsMap, Acc);
                false ->
                    xa_dw_inl_dies(
                        al_cdr(Nodes),
                        AbsMap,
                        al_cons(case (Kids =:= nil orelse Kids =:= []) of
                            true ->
                                xa_dw_join(
                                    [
                                        xa_dw_u8(11),
                                        xa_dw_u32(Aoff),
                                        xa_dw_u64(Lo),
                                        xa_dw_u32(al_wrap((Hi - Lo))),
                                        xa_dw_uleb(Cf),
                                        xa_dw_uleb(Cl)
                                    ]
                                );
                            false ->
                                xa_dw_join(
                                    [
                                        xa_dw_u8(12),
                                        xa_dw_u32(Aoff),
                                        xa_dw_u64(Lo),
                                        xa_dw_u32(al_wrap((Hi - Lo))),
                                        xa_dw_uleb(Cf),
                                        xa_dw_uleb(Cl),
                                        xa_dw_inl_dies_kids(Kids, AbsMap),
                                        xa_dw_u8(0)
                                    ]
                                )
                        end, Acc)
                    )
            end
    end.

%% DIE bytes of one function record without children, threading `.debug_str` builder `st`; returns `(bytes . st1)`.
xa_dw_subprogram_die(F, St) ->
    Sr = xa_dw_strtab_add(al_at(F, 2), St),
    al_cons(case (al_at(F, 5) > 0) of
    true ->
        xa_dw_join(
            [
                xa_dw_u8(2),
                xa_dw_u32(al_car(Sr)),
                xa_dw_uleb(al_at(F, 4)),
                xa_dw_uleb(al_at(F, 5)),
                xa_dw_u64(al_at(F, 0)),
                xa_dw_u32(al_wrap((al_at(F, 1) - al_at(F, 0))))
            ]
        );
    false ->
        xa_dw_join(
            [
                xa_dw_u8(3),
                xa_dw_u32(al_car(Sr)),
                xa_dw_u64(al_at(F, 0)),
                xa_dw_u32(al_wrap((al_at(F, 1) - al_at(F, 0))))
            ]
        )
end, al_cdr(Sr)).

%% Collect top-level `(lo . hi)` PC intervals of inline nodes `inls`.
xa_dw_inl_ranges(Inls, Acc) ->
    case (Inls =:= nil orelse Inls =:= []) of
        true -> Acc;
        false ->
            Nd = al_car(Inls),
            xa_dw_inl_ranges(al_cdr(Inls), al_cons(al_cons(al_at(Nd, 3), al_at(Nd, 4)), Acc))
    end.

%% True when `[s, e)` overlaps any `(lo . hi)` interval in `rs`.
xa_dw_range_overlaps_p(S, E, Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case ((S < al_cdr(al_car(Rs))) andalso (E > al_car(al_car(Rs)))) of
            true -> true;
            false -> xa_dw_range_overlaps_p(S, E, al_cdr(Rs))
        end
    end.

%% Clear `block-p` on any shadowed local variable whose `[saddr, eaddr)` overlaps an inline range or an earlier
%% lexical block in the same subprogram so sibling DWARF scope ranges are strictly disjoint.
xa_dw_filter_var_blocks(Vs, Used, Acc) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = al_car(Vs),
            case ((al_len(V) > 8) andalso al_truthy(al_at(V, 6))) of
                true ->
                    S = al_at(V, 7),
                    E = al_at(V, 8),
                    case al_truthy(xa_dw_range_overlaps_p(S, E, Used)) of
                        true ->
                            xa_dw_filter_var_blocks(
                                al_cdr(Vs),
                                Used,
                                al_cons(al_vec([al_at(V, 0), al_at(V, 1), al_at(V, 2), al_at(V, 3), al_at(V, 4), al_at(V, 5), nil, S, E]), Acc)
                            );
                        false -> xa_dw_filter_var_blocks(al_cdr(Vs), al_cons(al_cons(S, E), Used), al_cons(V, Acc))
                    end;
                false -> xa_dw_filter_var_blocks(al_cdr(Vs), Used, al_cons(V, Acc))
            end
    end.

%% DIE of a function record with children (`ps`, `vs`, `inls`), threading `.debug_str` builder `st`: `(bytes . st1)`.
xa_dw_subprogram_die_kids(F, Ps, Vs, Inls, TyMap, AbsMap, St) ->
    Vs1 = case (Vs =:= nil orelse Vs =:= []) of
        true -> nil;
        false -> xa_dw_filter_var_blocks(Vs, xa_dw_inl_ranges(Inls, nil), nil)
    end,
    Sr = xa_dw_strtab_add(al_at(F, 2), St),
    Pr = case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons("", al_cdr(Sr));
        false -> xa_dw_param_dies(Ps, TyMap, al_cdr(Sr), nil)
    end,
    Vr = case (Vs1 =:= nil orelse Vs1 =:= []) of
        true -> al_cons("", al_cdr(Pr));
        false -> xa_dw_var_dies(Vs1, TyMap, al_cdr(Pr), nil)
    end,
    al_cons(xa_dw_join(
    [
        xa_dw_u8(4),
        xa_dw_u32(al_car(Sr)),
        xa_dw_uleb(al_at(F, 4)),
        xa_dw_uleb(al_at(F, 5)),
        xa_dw_u64(al_at(F, 0)),
        xa_dw_u32(al_wrap((al_at(F, 1) - al_at(F, 0)))),
        xa_dw_u8(1),
        xa_dw_u8(156),
        al_car(Pr),
        al_car(Vr),
        case (Inls =:= nil orelse Inls =:= []) of
            true -> "";
            false -> xa_dw_inl_dies(Inls, AbsMap, nil)
        end,
        xa_dw_u8(0)
    ]
), al_cdr(Vr)).

%% DIE byte strings of the function records, threading `.debug_str` builder `st`: `(bytes-list . st1)`.
xa_dw_subprogram_dies(Fs, Pm, Vm, Inlm, TyMap, AbsMap, St, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            F = al_car(Fs),
            HasLine = (al_at(F, 5) > 0),
            Ps = case (al_truthy(HasLine) andalso is_map(Pm)) of
                true -> maps:get(al_at(F, 0), Pm, nil);
                false -> nil
            end,
            Vs = case (al_truthy(HasLine) andalso is_map(Vm)) of
                true -> maps:get(al_at(F, 0), Vm, nil);
                false -> nil
            end,
            Inls = case (al_truthy(HasLine) andalso is_map(Inlm)) of
                true -> maps:get(al_at(F, 0), Inlm, nil);
                false -> nil
            end,
            R = case ((Ps =:= nil orelse Ps =:= []) andalso
                (Vs =:= nil orelse Vs =:= []) andalso
                (Inls =:= nil orelse Inls =:= [])) of
                true -> xa_dw_subprogram_die(F, St);
                false -> xa_dw_subprogram_die_kids(F, Ps, Vs, Inls, TyMap, AbsMap, St)
            end,
            xa_dw_subprogram_dies(al_cdr(Fs), Pm, Vm, Inlm, TyMap, AbsMap, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% One compile unit of `.debug_info` threading `.debug_str` builder `st`: returns `(bytes . st1)`.
%% `extra` is `#(pm vm inlm lmap loc-bytes structs)` (or nil for runtime CU).
xa_dw_cu_info(Fs, Name, CompDir, RangesOff, LineOff, Extra, St) ->
    Sp0 = xa_dw_strtab_add(xa_dw_producer(), St),
    Sp1 = xa_dw_strtab_add(Name, al_cdr(Sp0)),
    Sp2 = xa_dw_strtab_add(CompDir, al_cdr(Sp1)),
    Cu = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u32(al_car(Sp0)),
            xa_dw_u16(xa_dw_lang()),
            xa_dw_u32(al_car(Sp1)),
            xa_dw_u32(al_car(Sp2)),
            xa_dw_u64(0),
            xa_dw_u32(RangesOff),
            xa_dw_u32(LineOff)
        ]
    ),
    Pm = case (is_tuple(Extra) andalso element(1, Extra) =:= al_vec) of
        true -> al_at(Extra, 0);
        false -> nil
    end,
    Vm = case (is_tuple(Extra) andalso element(1, Extra) =:= al_vec) of
        true -> al_at(Extra, 1);
        false -> nil
    end,
    Inlm = case (is_tuple(Extra) andalso element(1, Extra) =:= al_vec) of
        true -> al_at(Extra, 2);
        false -> nil
    end,
    Lmap = case (is_tuple(Extra) andalso element(1, Extra) =:= al_vec) of
        true -> al_at(Extra, 3);
        false -> nil
    end,
    Structs = case ((is_tuple(Extra) andalso element(1, Extra) =:= al_vec) andalso (al_len(Extra) > 5)) of
        true -> al_at(Extra, 5);
        false -> nil
    end,
    Off0 = al_wrap((11 + al_len(Cu))),
    NeedBt = ((not (Structs =:= nil orelse Structs =:= [])) orelse
        (is_map(Pm) andalso (al_len(Pm) > 0)) orelse
        (is_map(Vm) andalso (al_len(Vm) > 0))),
    Bt = case al_truthy(NeedBt) of
        true -> xa_dw_base_types_st(Off0, 0, al_cdr(Sp2), nil, nil);
        false -> al_vec(["", #{}, al_cdr(Sp2), nil])
    end,
    Off1 = al_wrap((Off0 + al_len(al_at(Bt, 0)))),
    StTy = case (Structs =:= nil orelse Structs =:= []) of
        true -> al_vec(["", al_at(Bt, 1), al_at(Bt, 2), nil]);
        false -> xa_dw_struct_types_st(Structs, al_at(Bt, 1), Off1, 0, 8, al_at(Bt, 2), nil, nil, nil)
    end,
    Off2 = al_wrap((Off1 + al_len(al_at(StTy, 0)))),
    Callees = case (is_map(Inlm) andalso (al_len(Inlm) > 0)) of
        true -> xa_dw_all_inl_callees(xa_dwc_isort(maps:keys(Inlm)), Inlm, #{}, nil);
        false -> nil
    end,
    Ab = case (Callees =:= nil orelse Callees =:= []) of
        true -> al_vec(["", #{}, al_at(StTy, 2), nil]);
        false -> xa_dw_abstract_subs_st(Callees, Lmap, Off2, 0, al_at(StTy, 2), nil, nil, nil, #{})
    end,
    Sr = xa_dw_subprogram_dies(Fs, Pm, Vm, Inlm, al_at(StTy, 1), al_at(Ab, 1), al_at(Ab, 2), nil),
    Body = xa_dw_join([Cu | [al_at(Bt, 0) | [al_at(StTy, 0) | al_cons(al_at(Ab, 0), (al_car(Sr) ++ [xa_dw_u8(0)]))]]]),
    Hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)]),
    al_cons(xa_dw_join([xa_dw_u32(al_wrap((al_len(Hdr) + al_len(Body)))), Hdr, Body]), al_cdr(Sr)).

%% Maximal contiguous runs `(start . end)` of the records `fs` (ascending), keeping only those passing `keep`
%% (0 = all, 1 = with a known line).
xa_dw_runs(Fs, Keep, Cur, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(case (Cur =:= nil orelse Cur =:= []) of
    true -> Acc;
    false -> al_cons(Cur, Acc)
end);
        false -> case ((Keep =:= 1) andalso (al_at(al_car(Fs), 5) =:= 0)) of
            true -> xa_dw_runs(
                al_cdr(Fs),
                Keep,
                nil,
                case (Cur =:= nil orelse Cur =:= []) of
                    true -> Acc;
                    false -> al_cons(Cur, Acc)
                end
            );
            false -> case ((is_list(Cur) andalso Cur =/= []) andalso (al_cdr(Cur) =:= al_at(al_car(Fs), 0))) of
                true -> xa_dw_runs(al_cdr(Fs), Keep, al_cons(al_car(Cur), al_at(al_car(Fs), 1)), Acc);
                false -> xa_dw_runs(
                    al_cdr(Fs),
                    Keep,
                    al_cons(al_at(al_car(Fs), 0), al_at(al_car(Fs), 1)),
                    case (Cur =:= nil orelse Cur =:= []) of
                        true -> Acc;
                        false -> al_cons(Cur, Acc)
                    end
                )
            end
        end
    end.

%% One `.debug_ranges` list: the CU's address ranges (absolute, base 0) and the end-of-list entry.
xa_dw_ranges(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> xa_dw_join(lists:reverse([xa_dw_u64(0) | al_cons(xa_dw_u64(0), Acc)]));
        false ->
            xa_dw_ranges(
                al_cdr(Runs),
                [xa_dw_u64(al_cdr(al_car(Runs))) | al_cons(xa_dw_u64(al_car(al_car(Runs))), Acc)]
            )
    end.

%% One `.debug_aranges` set for the CU at `.debug_info` offset `cu-off` (header padded to 16 bytes), its
%% `(address, length)` tuples and the terminator.
xa_dw_aranges(Runs, CuOff) ->
    Tuples = xa_dw_aranges_tuples(Runs, nil),
    Body = xa_dw_join(
        [
            xa_dw_u16(2),
            xa_dw_u32(CuOff),
            xa_dw_u8(8),
            xa_dw_u8(0),
            xa_dw_u32(0),
            Tuples,
            xa_dw_u64(0),
            xa_dw_u64(0)
        ]
    ),
    (xa_dw_u32(al_len(Body)) ++ Body).

%% `(address, length)` tuple bytes of the runs.
xa_dw_aranges_tuples(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            xa_dw_aranges_tuples(
                al_cdr(Runs),
                al_cons((xa_dw_u64(al_car(al_car(Runs))) ++ xa_dw_u64(al_wrap((al_cdr(al_car(Runs)) - al_car(al_car(Runs)))))), Acc)
            )
    end.

%% Bytes closing the current line sequence `st` (`(addr file line end)`): advance to its end, end_sequence.
xa_dw_line_close(St) ->
    xa_dw_join(
        [
            xa_dw_u8(2),
            xa_dw_uleb(al_wrap((al_nth(3, St) - al_car(St)))),
            xa_dw_u8(0),
            xa_dw_uleb(1),
            xa_dw_u8(1)
        ]
    ).

%% Bytes of a row at `addr` for `file`:`line` given the open sequence `st` (nil to start one there).
xa_dw_line_row_at(Addr, File, Line, St) ->
    File0 = case (St =:= nil orelse St =:= []) of
        true -> 1;
        false -> al_nth(1, St)
    end,
    Line0 = case (St =:= nil orelse St =:= []) of
        true -> 1;
        false -> al_nth(2, St)
    end,
    xa_dw_join(
        [
            case (St =:= nil orelse St =:= []) of
                true -> xa_dw_join([xa_dw_u8(0), xa_dw_uleb(9), xa_dw_u8(2), xa_dw_u64(Addr)]);
                false -> (xa_dw_u8(2) ++ xa_dw_uleb(al_wrap((Addr - al_car(St)))))
            end,
            case (File0 =:= File) of
                true -> "";
                false -> (xa_dw_u8(4) ++ xa_dw_uleb(File))
            end,
            case (Line0 =:= Line) of
                true -> "";
                false -> (xa_dw_u8(3) ++ xa_dw_sleb(al_wrap((Line - Line0))))
            end,
            xa_dw_u8(1)
        ]
    ).

%% Bytes of the row for record `f` given the open sequence `st` (nil to start one at `f`).
xa_dw_line_row(F, St) ->
    xa_dw_line_row_at(al_at(F, 0), al_at(F, 4), al_at(F, 5), St).

%% Statement rows `ss` (ascending `(addr . src)`) from the first one at or after `lo`.
xa_dw_rows_from(Ss, Lo) ->
    case ((is_list(Ss) andalso Ss =/= []) andalso (al_car(al_car(Ss)) < Lo)) of
        true -> xa_dw_rows_from(al_cdr(Ss), Lo);
        false -> Ss
    end.

%% Emit the statement rows of `ss` below `end` into the open sequence `st` (one row wherever the position moves to
%% another line); returns `(remaining-rows st acc)`.
xa_dw_stmt_rows(Ss, End, St, Acc) ->
    case ((Ss =:= nil orelse Ss =:= []) orelse (al_car(al_car(Ss)) >= End)) of
        true -> [Ss, St, Acc];
        false ->
            A = al_car(al_car(Ss)),
            File = xa_dws_src_file(al_cdr(al_car(Ss))),
            Line = xa_dws_src_line(al_cdr(al_car(Ss))),
            case ((A =< al_car(St)) orelse ((File =:= al_nth(1, St)) andalso (Line =:= al_nth(2, St)))) of
                true -> xa_dw_stmt_rows(al_cdr(Ss), End, St, Acc);
                false ->
                    xa_dw_stmt_rows(
                        al_cdr(Ss),
                        End,
                        [A, File, Line, al_nth(3, St)],
                        al_cons(xa_dw_line_row_at(A, File, Line, St), Acc)
                    )
            end
    end.

%% Line-program rows for the records `fs` (ascending) and statement rows `ss`: one sequence per contiguous run of
%% records with a known line, each record's definition row followed by its statement rows. `st` is nil outside a
%% sequence, else `(addr file line end)`; returns the reversed list of byte strings.
xa_dw_line_rows(Fs, Ss, St, Acc) ->
    case ((Fs =:= nil orelse Fs =:= []) andalso (St =:= nil orelse St =:= [])) of
        true -> Acc;
        false -> case ((Fs =:= nil orelse Fs =:= []) orelse
            (al_at(al_car(Fs), 5) =:= 0) orelse
            ((is_list(St) andalso St =/= []) andalso (not (al_nth(3, St) =:= al_at(al_car(Fs), 0))))) of
            true -> case (St =:= nil orelse St =:= []) of
                true -> xa_dw_line_rows(al_cdr(Fs), Ss, nil, Acc);
                false -> xa_dw_line_rows(Fs, Ss, nil, al_cons(xa_dw_line_close(St), Acc))
            end;
            false -> F = al_car(Fs),
            St1 = [al_at(F, 0), al_at(F, 4), al_at(F, 5), al_at(F, 1)],
            R = xa_dw_stmt_rows(
                xa_dw_rows_from(Ss, al_wrap((al_at(F, 0) + 1))),
                al_at(F, 1),
                St1,
                al_cons(xa_dw_line_row(F, St), Acc)
            ),
            xa_dw_line_rows(al_cdr(Fs), al_car(R), al_car(al_cdr(R)), al_nth(2, R))
        end
    end.

%% File-name entries of a line-program header (directory 0 = the compilation directory).
xa_dw_line_files(Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> xa_dw_join(lists:reverse(al_cons(xa_dw_u8(0), Acc)));
        false ->
            xa_dw_line_files(
                al_cdr(Paths),
                al_cons(xa_dw_join([xa_dw_cstr(al_car(Paths)), xa_dw_uleb(0), xa_dw_uleb(0), xa_dw_uleb(0)]), Acc)
            )
    end.

%% One `.debug_line` program (version 4): header with line base -5, line range 14, opcode base 13, no include
%% directories and the source files `paths`, then the rows of `fs` and the statement rows `ss`.
xa_dw_line(Fs, Paths, Ss) ->
    Fixed = xa_dwc_bytes(lists:reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0])),
    Hrest = (Fixed ++ xa_dw_line_files(Paths, nil)),
    Prog = xa_dw_join(lists:reverse(xa_dw_line_rows(Fs, Ss, nil, nil))),
    AfterLen = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(Hrest)), Hrest, Prog]),
    (xa_dw_u32(al_len(AfterLen)) ++ AfterLen).

%% The DWARF sections for the program CU (records `ufs`, statement rows `uss`, extra `#(pm vm inlm lmap loc-bytes structs)`
%% or nil, displayed sources `usrcs`, directory `comp-dir`) and the runtime CU (records `rfs`, displayed sources
%% `rsrcs`, directory `rt-comp-dir`): `#(info line ranges aranges loc str)`.
xa_dw_debug_sections(Ufs, Uss, Uext, Usrcs, Rfs, Rsrcs, CompDir, RtCompDir) ->
    L1 = xa_dw_line(Ufs, Usrcs, Uss),
    L2 = xa_dw_line(Rfs, Rsrcs, nil),
    URuns = xa_dw_runs(Ufs, 0, nil, nil),
    RRuns = xa_dw_runs(Rfs, 0, nil, nil),
    Rg1 = xa_dw_ranges(URuns, nil),
    I1r = xa_dw_cu_info(
        Ufs,
        case (Usrcs =:= nil orelse Usrcs =:= []) of
            true -> "<unknown>";
            false -> al_car(Usrcs)
        end,
        CompDir,
        0,
        0,
        Uext,
        xa_dw_strtab_new()
    ),
    I1 = al_car(I1r),
    I2r = xa_dw_cu_info(Rfs, "<alien-runtime>", RtCompDir, al_len(Rg1), al_len(L1), nil, al_cdr(I1r)),
    I2 = al_car(I2r),
    al_vec([
        (I1 ++ I2),
        (L1 ++ L2),
        (Rg1 ++ xa_dw_ranges(RRuns, nil)),
        (xa_dw_aranges(URuns, 0) ++ xa_dw_aranges(RRuns, al_len(I1))),
        case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
            true -> al_at(Uext, 4);
            false -> ""
        end,
        xa_dw_strtab_bytes(al_cdr(I2r))
    ]).

%% Section record constructor.
xa_dw_sec(Name, Type, Flags, Addr, Off, Size, Link, Info, Align, Entsize, Data) ->
    al_vec([Name, Type, Flags, Addr, Off, Size, Link, Info, Align, Entsize, Data]).

%% `.shstrtab` bytes and the name offset of each section, in order: `(bytes . offsets)`.
xa_dw_shstrtab(Secs, Pos, Parts, Offs) ->
    case (Secs =:= nil orelse Secs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Parts)), lists:reverse(Offs));
        false ->
            Nm = xa_dw_cstr(al_at(al_car(Secs), 0)),
            xa_dw_shstrtab(al_cdr(Secs), al_wrap((Pos + al_len(Nm))), al_cons(Nm, Parts), al_cons(Pos, Offs))
    end.

%% One 64-byte section header.
xa_dw_shdr(Sec, NameOff) ->
    xa_dw_join(
        [
            xa_dw_u32(NameOff),
            xa_dw_u32(al_at(Sec, 1)),
            xa_dw_u64(al_at(Sec, 2)),
            xa_dw_u64(al_at(Sec, 3)),
            xa_dw_u64(al_at(Sec, 4)),
            xa_dw_u64(al_at(Sec, 5)),
            xa_dw_u32(al_at(Sec, 6)),
            xa_dw_u32(al_at(Sec, 7)),
            xa_dw_u64(al_at(Sec, 8)),
            xa_dw_u64(al_at(Sec, 9))
        ]
    ).

%% Place the data of appended sections from file offset `pos`: returns `(blob . placed-secs)` where blob is the
%% padded bytes to append and every appended section has its final offset and size.
xa_dw_place(Secs, Pos, Parts, Acc) ->
    case (Secs =:= nil orelse Secs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Parts)), lists:reverse(Acc));
        false ->
            S = al_car(Secs),
            case al_null(al_at(S, 10)) of
                true -> xa_dw_place(al_cdr(Secs), Pos, Parts, al_cons(S, Acc));
                false ->
                    Pad = xa_dw_pad(Pos, al_at(S, 8)),
                    Off = al_wrap((Pos + al_len(Pad))),
                    D = al_at(S, 10),
                    xa_dw_place(
                        al_cdr(Secs),
                        al_wrap((Off + al_len(D))),
                        [D | al_cons(Pad, Parts)],
                        al_cons(xa_dw_sec(
                            al_at(S, 0),
                            al_at(S, 1),
                            al_at(S, 2),
                            al_at(S, 3),
                            Off,
                            al_len(D),
                            al_at(S, 6),
                            al_at(S, 7),
                            al_at(S, 8),
                            al_at(S, 9),
                            nil
                        ), Acc)
                    )
            end
    end.

%% Section header table bytes for placed sections with their `.shstrtab` name offsets.
xa_dw_shdrs(Secs, Offs, Acc) ->
    case (Secs =:= nil orelse Secs =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false -> xa_dw_shdrs(al_cdr(Secs), al_cdr(Offs), al_cons(xa_dw_shdr(al_car(Secs), al_car(Offs)), Acc))
    end.

%% `.symtab` and `.strtab` for local function symbols `(name addr size)` in section `shndx`: `(symtab . strtab)`.
xa_dw_symtab(Syms, Shndx, Pos, Sparts, Nparts) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Sparts)), xa_dw_join(lists:reverse(Nparts)));
        false ->
            S = al_car(Syms),
            Nm = xa_dw_cstr(al_nth(0, S)),
            Ent = xa_dw_join(
                [
                    xa_dw_u32(Pos),
                    xa_dw_u8(2),
                    xa_dw_u8(0),
                    xa_dw_u16(Shndx),
                    xa_dw_u64(al_nth(1, S)),
                    xa_dw_u64(al_nth(2, S))
                ]
            ),
            xa_dw_symtab(
                al_cdr(Syms),
                Shndx,
                al_wrap((Pos + al_len(Nm))),
                al_cons(Ent, Sparts),
                al_cons(Nm, Nparts)
            )
    end.

%% Function symbols of the records: one per label (aliases share an address), user functions named by source name.
xa_dw_fn_syms(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            xa_dw_fn_syms(
                al_cdr(Fs),
                case al_truthy(al_at(F, 3)) of
                    true -> al_cons([al_at(F, 2), al_at(F, 0), al_wrap((al_at(F, 1) - al_at(F, 0)))], Acc);
                    false -> xa_dw_label_syms(al_at(F, 7), al_at(F, 0), al_wrap((al_at(F, 1) - al_at(F, 0))), Acc)
                end
            )
    end.

%% One symbol per label of a non-user function.
xa_dw_label_syms(Lbls, Addr, Size, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Acc;
        false -> xa_dw_label_syms(al_cdr(Lbls), Addr, Size, al_cons([al_car(Lbls), Addr, Size], Acc))
    end.

%% Patch the section-table fields of the ELF header of `img` (e_shoff, e_shentsize 64, e_shnum, e_shstrndx).
xa_dw_patch_ehdr(Img, Shoff, Shnum, Shstrndx) ->
    xa_dw_join(
        [
            al_sub(Img, 0, 40),
            xa_dw_u64(Shoff),
            al_sub(Img, 48, 58),
            xa_dw_u16(64),
            xa_dw_u16(Shnum),
            xa_dw_u16(Shstrndx),
            al_sub(Img, 64, al_len(Img))
        ]
    ).

%% Append the sections to the image: lay out the appended data after the last image byte, the section header table
%% after it (8-aligned), and patch the ELF header to point at the table. The last section must be `.shstrtab`.
xa_dw_assemble(Img, Secs0) ->
    Names = xa_dw_shstrtab(Secs0, 0, nil, nil),
    Secs1 = (xa_dw_butlast(Secs0, nil) ++ [xa_dw_set_data(xa_dw_last(Secs0), al_car(Names))]),
    Pl = xa_dw_place(Secs1, al_len(Img), nil, nil),
    Endpos = al_wrap((al_len(Img) + al_len(al_car(Pl)))),
    Pad = xa_dw_pad(Endpos, 8),
    Shoff = al_wrap((Endpos + al_len(Pad))),
    Table = xa_dw_shdrs(al_cdr(Pl), al_cdr(Names), nil),
    xa_dw_join([xa_dw_patch_ehdr(Img, Shoff, al_len(Secs1), al_wrap((al_len(Secs1) - 1))), al_car(Pl), Pad, Table]).

%% All but the last element of a list.
xa_dw_butlast(Xs, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> lists:reverse(Acc);
        false -> xa_dw_butlast(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Last element of a non-empty list.
xa_dw_last(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xa_dw_last(al_cdr(Xs))
    end.

%% Copy of a section record with new appended data.
xa_dw_set_data(S, D) ->
    xa_dw_sec(
        al_at(S, 0),
        al_at(S, 1),
        al_at(S, 2),
        al_at(S, 3),
        al_at(S, 4),
        al_at(S, 5),
        al_at(S, 6),
        al_at(S, 7),
        al_at(S, 8),
        al_at(S, 9),
        D
    ).

%% Bytes of one packed scalar chunk: a raw string, a negative zero run, or a word whose top byte holds its length.
xa_dw_word_str(Ch) ->
    case is_list(Ch) of
        true -> Ch;
        false -> case (Ch < 0) of
            true -> xa_dw_zeros(al_wrap((0 - Ch)));
            false -> N = (Ch bsr 56),
            al_sub(bytes_u64((Ch band 72057594037927935)), 0, N)
        end
    end.

%% Bytes of a parallel-chunk vector: its packed words with the patched relocation words spliced in index order.
xa_dw_pvec_str(Pv, Plen, Rv, Rlen, Pi, Ri, Acc) ->
    case (Pi >= Plen) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            Hit = ((Ri < Rlen) andalso (Pi =:= al_at(Rv, Ri))),
            W = case al_truthy(Hit) of
                true -> al_at(Rv, al_wrap((Ri + 1)));
                false -> al_at(Pv, Pi)
            end,
            xa_dw_pvec_str(
                Pv,
                Plen,
                Rv,
                Rlen,
                al_wrap((Pi + 1)),
                case al_truthy(Hit) of
                    true -> al_wrap((Ri + 2));
                    false -> Ri
                end,
                al_cons(xa_dw_word_str(W), Acc)
            )
    end.

%% Bytes of any chunk form of the packed ELF writer.
xa_dw_chunk_str(Ch) ->
    case (is_tuple(Ch) andalso element(1, Ch) =:= al_vec) of
        true -> xa_dw_pvec_str(al_at(Ch, 0), al_len(al_at(Ch, 0)), al_at(Ch, 1), al_len(al_at(Ch, 1)), 0, 0, nil);
        false -> xa_dw_word_str(Ch)
    end.

%% Flatten a forward chunk list in blocks of 1024 chunks, so no list ever holds one string per image byte.
xa_dw_flatten(Chunks, Blk, Nblk, Done) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> xa_dw_join(
            lists:reverse(case (Blk =:= nil orelse Blk =:= []) of
                true -> Done;
                false -> al_cons(xa_dw_join(lists:reverse(Blk)), Done)
            end)
        );
        false -> case (Nblk >= 1024) of
            true -> xa_dw_flatten(Chunks, nil, 0, al_cons(xa_dw_join(lists:reverse(Blk)), Done));
            false -> xa_dw_flatten(
                al_cdr(Chunks),
                al_cons(xa_dw_chunk_str(al_car(Chunks)), Blk),
                al_wrap((Nblk + 1)),
                Done
            )
        end
    end.

%% ELF finisher of every M4b x86-64 codegen path: an ordinary build gets `xa-stream-finish-elf-opts` unchanged; a
%% module flagged `:dbg` gets `#(xa-dwarf-capture layout funs ftypes dbg-ctx)` instead, carrying the finisher's
%% layout, function table, type table, and `:dbg` metadata up to `xa-compile-air-m4b-elf-dbg`.
xa_dwarf_finish_elf(Cmod, Sst, Rtdata, Udata, NoteDesc) ->
    case al_null(xa_cmod_xcmdbg(Cmod)) of
        true -> xa_stream_finish_elf_opts(Sst, Rtdata, Udata, 0, NoteDesc);
        false ->
            al_vec([
                'xa-dwarf-capture',
                xa_stream_finish_elf_parts(Sst, Rtdata, Udata, 0, NoteDesc),
                xa_cmod_xcmfuns(Cmod),
                begin
                    Tt = xa_cmod_typtbl(Cmod),
                    case (is_list(Tt) andalso Tt =/= []) of
                        true -> al_car(Tt);
                        false -> nil
                    end
                end,
                xa_cmod_xcmdbg(Cmod)
            ])
    end.

%% The user-code records (`want` t) or the other records (`want` nil), in order.
xa_dw_filter_user(Fs, Want, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dw_filter_user(
                al_cdr(Fs),
                Want,
                case ((al_at(al_car(Fs), 3) =:= true) =:= Want) of
                    true -> al_cons(al_car(Fs), Acc);
                    false -> Acc
                end
            )
    end.

%% `(code-offset length seed-kind)` CFI inputs of the records, offsets relative to the code start `lo`.
xa_dw_cfi_funcs(Fs, Lo, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            xa_dw_cfi_funcs(
                al_cdr(Fs),
                Lo,
                al_cons([al_wrap((al_at(F, 0) - Lo)), al_wrap((al_at(F, 1) - al_at(F, 0))), al_at(F, 6)], Acc)
            )
    end.

%% True when `[off + p, off + p + 10)` of `s` is `push rbx; push rbp; push r12; push r13; push r14; push r15`.
xa_dw_x64_ffi_pro_p(S, Off, Fnlen, P) ->
    ((al_wrap((P + 10)) =< Fnlen) andalso
        (al_at(S, al_wrap((Off + P))) =:= 83) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 1))))) =:= 85) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 2))))) =:= 65) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 3))))) =:= 84) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 4))))) =:= 65) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 5))))) =:= 85) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 6))))) =:= 65) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 7))))) =:= 86) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 8))))) =:= 65) andalso
        (al_at(S, al_wrap((Off + al_wrap((P + 9))))) =:= 87)).

%% Find the offset of the x86-64 6-push C-ABI trampoline prologue in `evs`, or -1.
xa_dw_x64_ffi_find_pro(S, Off, Fnlen, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> -1;
        false -> case al_truthy(begin
            P = al_car(al_car(Evs)),
            case (xa_dwc_pk_kind(al_cdr(al_car(Evs))) =:= 1) of
                true ->
                    xa_dw_x64_ffi_pro_p(S, Off, Fnlen, P);
                false -> nil
            end
        end) of
            true -> al_car(al_car(Evs));
            false -> xa_dw_x64_ffi_find_pro(S, Off, Fnlen, al_cdr(Evs))
        end
    end.

%% Bit (0..4) in the 5-bit C callee-saved mask for x86-64 hardware reg `r` (`rbx/r12..r15`), or -1.
xa_dw_x64_ffi_bit(R) ->
    case (R =:= 3) of
        true -> 1;
        false -> case (R =:= 12) of
            true -> 2;
            false -> case (R =:= 13) of
                true -> 4;
                false -> case (R =:= 14) of
                    true -> 8;
                    false -> case (R =:= 15) of
                        true -> 16;
                        false -> 0
                    end
                end
            end
        end
    end.

%% Merge two `(cfa-st . cmask)` states with the same strong/weak priority as `xa-dwc-merge`.
xa_dw_x64_ffi_merge(Old, New) ->
    case (Old =:= nil orelse Old =:= []) of
        true -> New;
        false -> case (New =:= nil orelse New =:= []) of
            true -> Old;
            false -> Ow = xa_dwc_st_weak_p(al_car(Old)),
            Nw = xa_dwc_st_weak_p(al_car(New)),
            case (al_truthy(Nw) andalso (not al_truthy(Ow))) of
                true -> Old;
                false -> case (al_truthy(Ow) andalso (not al_truthy(Nw))) of
                    true -> New;
                    false -> al_cons(xa_dwc_merge(al_car(Old), al_car(New)), (al_cdr(Old) band al_cdr(New)))
                end
            end
        end
    end.

%% Update fallback `body` state `(cfa-st . cmask)` for unreached catch-handler blocks.
xa_dw_x64_ffi_body(In, Body) ->
    C = al_car(In),
    case (xa_dwc_st_fp(C) < 0) of
        true -> Body;
        false -> case ((not (al_cdr(Body) =:= 0)) andalso (al_cdr(In) =:= 0)) of
            true -> Body;
            false -> case (not al_truthy(xa_dwc_st_weak_p(C))) of
                true -> al_cons(xa_dwc_st_strip(C), al_cdr(In));
                false -> case (xa_dwc_st_fp(al_car(Body)) < 0) of
                    true -> al_cons(xa_dwc_st_strip(C), al_cdr(In));
                    false -> Body
                end
            end
        end
    end.

%% Emit `DW_CFA_offset` / `DW_CFA_restore` diffs between `prev-cm` and `cur-cm` for `rbx/r12..r15`.
xa_dw_x64_ffi_emit_cm(PrevCm, CurCm, Specs, Ops) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Ops;
        false ->
            Sp = al_car(Specs),
            B = al_nth(0, Sp),
            Was = (not ((PrevCm band B) =:= 0)),
            Now = (not ((CurCm band B) =:= 0)),
            Ops1 = case (Was =:= Now) of
                true -> Ops;
                false -> case al_truthy(Now) of
                    true -> xa_dwc_uleb(al_nth(2, Sp), al_cons((128 bor al_nth(1, Sp)), Ops));
                    false -> al_cons((192 bor al_nth(1, Sp)), Ops)
                end
            end,
            xa_dw_x64_ffi_emit_cm(PrevCm, CurCm, al_cdr(Specs), Ops1)
    end.

%% Emit CFI rule + C callee-saved register changes from `(prev-r . prev-cm)` to `(cur-r . cur-cm)`.
xa_dw_x64_ffi_emit_rule(PrevR, PrevCm, CurR, CurCm, Ops) ->
    Specs = [[1, 3, 2], [2, 12, 4], [4, 13, 5], [8, 14, 6], [16, 15, 7]],
    Cm2 = case (CurR =:= 0) of
        true -> 0;
        false -> CurCm
    end,
    O1 = case (PrevR =:= CurR) of
        true -> Ops;
        false -> xa_dwc_emit_rule(PrevR, CurR, Ops, nil, nil)
    end,
    xa_dw_x64_ffi_emit_cm(PrevCm, Cm2, Specs, O1).

%% Record a branch edge `(cfa . cmask)` into `pending` map: `(pending1 . changed-p)`.
xa_dw_x64_ffi_edge(Pending, Ev, Fnlen, P, Out) ->
    Tg = xa_dwc_ev_target(Ev, Fnlen, nil),
    case (Tg < 0) of
        true -> [Pending];
        false ->
            Ov = maps:get(Tg, Pending, nil),
            Nv = xa_dw_x64_ffi_merge(Ov, Out),
            case (Ov =:= Nv) of
                true -> [Pending];
                false -> al_cons(al_put(Pending, Tg, Nv), (Tg =< P))
            end
    end.

%% One forward CFI sweep over an x86-64 C-ABI FFI wrapper: `#(ops pending changed)`.
xa_dw_x64_ffi_sweep(Pts, Evs, All, Pending, Fnlen, Pro, Cur, PrevR, PrevCm, Loc, Body, Changed, Ops) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> al_vec([Ops, Pending, Changed]);
        false ->
            P = al_car(Pts),
            In0 = xa_dw_x64_ffi_merge(Cur, maps:get(P, Pending, nil)),
            In = case (In0 =:= nil orelse In0 =:= []) of
                true -> al_cons(xa_dwc_st_weak(al_car(Body)), al_cdr(Body));
                false -> In0
            end,
            Rule = xa_dwc_rule(al_car(In)),
            Cm = case (Rule =:= 0) of
                true -> 0;
                false -> al_cdr(In)
            end,
            Moved = ((not (Rule =:= PrevR)) orelse (not (Cm =:= PrevCm))),
            Ops2 = case al_truthy(Moved) of
                true -> xa_dw_x64_ffi_emit_rule(PrevR, PrevCm, Rule, Cm, xa_dwc_emit_advance(al_wrap((P - Loc)), Ops));
                false -> Ops
            end,
            Body2 = xa_dw_x64_ffi_body(In, Body),
            case (not ((is_list(Evs) andalso Evs =/= []) andalso (al_car(al_car(Evs)) =:= P))) of
                true ->
                    xa_dw_x64_ffi_sweep(
                        al_cdr(Pts),
                        Evs,
                        All,
                        Pending,
                        Fnlen,
                        Pro,
                        In,
                        Rule,
                        Cm,
                        case al_truthy(Moved) of
                            true -> P;
                            false -> Loc
                        end,
                        Body2,
                        Changed,
                        Ops2
                    );
                false ->
                    Pk = al_cdr(al_car(Evs)),
                    Kind = xa_dwc_pk_kind(Pk),
                    Arg = xa_dwc_pk_arg(Pk),
                    Cfa1 = xa_dwc_step_ev(al_car(In), Pk, Kind, al_cdr(Evs), All, Fnlen, nil),
                    Bit = xa_dw_x64_ffi_bit(Arg),
                    ExpSp = case (Arg =:= 3) of
                        true -> 16;
                        false -> case (Arg =:= 12) of
                            true -> 32;
                            false -> case (Arg =:= 13) of
                                true -> 40;
                                false -> case (Arg =:= 14) of
                                    true -> 48;
                                    false -> case (Arg =:= 15) of
                                        true -> 56;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end,
                    Cm1 = case ((Kind =:= 1) andalso
                        (P >= Pro) andalso
                        (P < al_wrap((Pro + 10))) andalso
                        (not (Bit =:= 0)) andalso
                        (xa_dwc_st_sp(Cfa1) =:= ExpSp)) of
                        true -> (al_cdr(In) bor Bit);
                        false -> case ((Kind =:= 2) andalso (not (Bit =:= 0))) of
                            true -> (al_cdr(In) band (Bit bxor 31));
                            false -> al_cdr(In)
                        end
                    end,
                    Out = al_cons(Cfa1, Cm1),
                    Rec = xa_dw_x64_ffi_edge(Pending, al_car(Evs), Fnlen, P, Out),
                    Cur2 = case al_truthy(xa_dwc_path_end_p(Kind)) of
                        true -> nil;
                        false -> case (Kind =:= 18) of
                            true -> al_cons(xa_dwc_st_weak(Cfa1), Cm1);
                            false -> Out
                        end
                    end,
                    xa_dw_x64_ffi_sweep(
                        al_cdr(Pts),
                        al_cdr(Evs),
                        All,
                        al_car(Rec),
                        Fnlen,
                        Pro,
                        Cur2,
                        Rule,
                        Cm,
                        case al_truthy(Moved) of
                            true -> P;
                            false -> Loc
                        end,
                        Body2,
                        case Changed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Rec) end,
                        Ops2
                    )
            end
    end.

%% Fixed-point wrapper for `xa-dw-x64-ffi-sweep` (at most `left` iterations).
xa_dw_x64_ffi_fix(Pts, Evs, Pending, Fnlen, Pro, Seed, Left) ->
    R = xa_dw_x64_ffi_sweep(
        Pts,
        Evs,
        Evs,
        Pending,
        Fnlen,
        Pro,
        Seed,
        xa_dwc_rule_entry(nil),
        0,
        0,
        Seed,
        nil,
        nil
    ),
    case (not al_truthy(al_at(R, 2))) of
        true -> case al_null(al_at(R, 0)) of
            true -> [0];
            false -> al_at(R, 0)
        end;
        false -> case (Left =< 0) of
            true -> nil;
            false -> xa_dw_x64_ffi_fix(Pts, Evs, al_at(R, 1), Fnlen, Pro, Seed, al_wrap((Left - 1)))
        end
    end.

%% Reversed CFI instructions for an x86-64 `export-c` / `ffi-callback` wrapper `[off, off+fnlen)`, or nil if not one.
xa_dw_x64_ffi_fn_ops(S, Off, Fnlen) ->
    Dec = xa_dwc_fn_decode(S, Off, al_wrap((Off + Fnlen)), Off, nil, nil),
    Evs = case al_truthy(al_car(Dec)) of
        true -> lists:reverse(al_cdr(Dec));
        false -> nil
    end,
    Pro = case (Evs =:= nil orelse Evs =:= []) of
        true -> -1;
        false -> xa_dw_x64_ffi_find_pro(S, Off, Fnlen, Evs)
    end,
    case (Pro < 0) of
        true -> nil;
        false ->
            Tgts = xa_dwc_dedup(xa_dwc_isort(xa_dwc_fn_targets(Evs, Fnlen, nil, nil)), -1, nil),
            case (not al_truthy(xa_dwc_fn_check_targets(S, Off, al_wrap((Off + Fnlen)), Off, Tgts, nil))) of
                true -> nil;
                false ->
                    Pts = xa_dwc_dedup(xa_dwc_merge_asc(al_cons(0, xa_dwc_ev_points(Evs, Fnlen, nil)), Tgts, nil), -1, nil),
                    xa_dw_x64_ffi_fix(Pts, Evs, #{}, Fnlen, Pro, al_cons(xa_dwc_st_entry(), 0), 8)
            end
    end.

%% Reversed CFI instructions for one function, using FFI C callee-saved CFI for `export-c` / `ffi-callback` wrappers;
%% a precomputed op list in the seed slot (a Wave 4A-1 leaf fast body's descriptor-driven CFI) is used as is.
xa_dw_fn_ops(S, Off, Fnlen, SeedKind, A64) ->
    case (is_list(SeedKind) andalso SeedKind =/= []) of
        true -> SeedKind;
        false -> case ((SeedKind =:= 0) andalso (Fnlen > 0)) of
            true -> Ffi = case al_truthy(A64) of
                true -> xa_dwa_ffi_fn_ops(S, Off, Fnlen);
                false -> xa_dw_x64_ffi_fn_ops(S, Off, Fnlen)
            end,
            case (not (Ffi =:= nil orelse Ffi =:= [])) of
                true -> Ffi;
                false -> xa_dwc_fn_ops(S, Off, Fnlen, SeedKind, A64)
            end;
            false -> xa_dwc_fn_ops(S, Off, Fnlen, SeedKind, A64)
        end
    end.

%% Build `.debug_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed relocs)`.
xa_dw_frames_loop(S, Base, Funcs, Pos, Acc, Rel, Nf, Nbad, A64) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            al_vec([
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Acc))
                end,
                Nf,
                Nbad,
                lists:reverse(Rel)
            ]);
        false ->
            F = al_car(Funcs),
            Off = al_nth(0, F),
            Flen = al_nth(1, F),
            Ops = case (Flen =< 0) of
                true -> nil;
                false -> xa_dw_fn_ops(S, Off, Flen, al_nth(2, F), A64)
            end,
            case (Ops =:= nil orelse Ops =:= []) of
                true ->
                    xa_dw_frames_loop(
                        S,
                        Base,
                        al_cdr(Funcs),
                        Pos,
                        Acc,
                        Rel,
                        Nf,
                        case (Flen =< 0) of
                            true -> Nbad;
                            false -> al_wrap((Nbad + 1))
                        end,
                        A64
                    );
                false ->
                    Fde = xa_dwc_fde(al_wrap((Base + Off)), Flen, Ops),
                    xa_dw_frames_loop(
                        S,
                        Base,
                        al_cdr(Funcs),
                        al_wrap((Pos + al_len(Fde))),
                        al_cons(Fde, Acc),
                        al_cons(al_cons(al_wrap((Pos + 8)), Off), Rel),
                        al_wrap((Nf + 1)),
                        Nbad,
                        A64
                    )
            end
    end.

%% Assemble `.debug_frame` (including C callee-saved CFI for FFI wrappers): `#(section fde-count failed-count loc-relocs)`.
xa_dw_debug_frame(S, Base, Funcs, A64) ->
    Cie = xa_dwc_cie(A64),
    R = xa_dw_frames_loop(S, Base, Funcs, al_len(Cie), nil, nil, 0, 0, A64),
    al_vec([bytes_concat([Cie, al_at(R, 0)]), al_at(R, 1), al_at(R, 2), al_at(R, 3)]).

%% Assemble `.eh_frame` CIE (version 1, augmentation `"zR"`, FDE encoding `DW_EH_PE_pcrel | DW_EH_PE_sdata4` = 0x1b).
xa_dw_eh_cie(A64) ->
    Body = lists:reverse(case al_truthy(A64) of
    true -> [0, 0, 0, 0, 1, 122, 82, 0, 4, 120, 30, 1, 27, 12, 31, 0, 8, 30];
    false -> [0, 0, 0, 0, 1, 122, 82, 0, 1, 120, 16, 1, 27, 12, 7, 8, 144, 1]
end),
    N = al_wrap((4 + al_len(Body))),
    Padded = xa_dwc_pad8(N, Body),
    Total = al_wrap((N + al_wrap((al_len(Padded) - al_len(Body))))),
    xa_dwc_bytes((Padded ++ xa_dwc_uint(al_wrap((Total - 4)), 4, nil))).

%% One `.eh_frame` FDE (self-relative `cie-ptr`, 4-byte PC-relative `pc_begin` zeroed for RELA, 4-byte `flen`, aug len 0).
xa_dw_eh_fde(CiePtr, Flen, Ops) ->
    N = al_wrap((17 + al_len(Ops))),
    Pad = (al_wrap((8 - (N band 7))) band 7),
    Hdr = xa_dwc_uint(
        0,
        1,
        xa_dwc_uint(
            Flen,
            4,
            xa_dwc_uint(0, 4, xa_dwc_uint(CiePtr, 4, xa_dwc_uint(al_wrap((al_wrap((N + Pad)) - 4)), 4, nil)))
        )
    ),
    xa_dwc_bytes(xa_dwc_pad8(N, (Ops ++ Hdr))).

%% Build `.eh_frame` FDEs using `xa-dw-fn-ops`: `#(fde-bytes count failed pc32-relocs)`.
xa_dw_eh_frames_loop(S, Funcs, Pos, Acc, Rel, Nf, Nbad, A64) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true ->
            al_vec([
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Acc))
                end,
                Nf,
                Nbad,
                lists:reverse(Rel)
            ]);
        false ->
            F = al_car(Funcs),
            Off = al_nth(0, F),
            Flen = al_nth(1, F),
            Ops = case (Flen =< 0) of
                true -> nil;
                false -> xa_dw_fn_ops(S, Off, Flen, al_nth(2, F), A64)
            end,
            case (Ops =:= nil orelse Ops =:= []) of
                true ->
                    xa_dw_eh_frames_loop(
                        S,
                        al_cdr(Funcs),
                        Pos,
                        Acc,
                        Rel,
                        Nf,
                        case (Flen =< 0) of
                            true -> Nbad;
                            false -> al_wrap((Nbad + 1))
                        end,
                        A64
                    );
                false ->
                    Fde = xa_dw_eh_fde(al_wrap((Pos + 4)), Flen, Ops),
                    xa_dw_eh_frames_loop(
                        S,
                        al_cdr(Funcs),
                        al_wrap((Pos + al_len(Fde))),
                        al_cons(Fde, Acc),
                        al_cons([al_wrap((Pos + 8)), 2, text, Off], Rel),
                        al_wrap((Nf + 1)),
                        Nbad,
                        A64
                    )
            end
    end.

%% Assemble `.eh_frame` for ELF64 relocatable objects (Linux and Android): `#(section fde-count failed-count pc32-relocs)`.
xa_dw_eh_frame(S, Funcs, A64) ->
    Cie = xa_dw_eh_cie(A64),
    R = xa_dw_eh_frames_loop(S, Funcs, al_len(Cie), nil, nil, 0, 0, A64),
    al_vec([bytes_concat([Cie, al_at(R, 0)]), al_at(R, 1), al_at(R, 2), al_at(R, 3)]).

%% Section list of a `-g` static ELF: headers over the image's .text/.data/.bss, then the DWARF sections `dw`
%% (`#(info line ranges aranges)`), CFI, `.symtab`/`.strtab` and `.shstrtab` (filled in by `xa-dw-assemble`).
%% `lay` is `#(code-off code-end data-off data-size data-memsize data-vaddr)`, vbase 0x400000.
xa_dw_elf_sections(Lay, Dw, Fs, Frames) ->
    Codeoff = al_at(Lay, 0),
    Dataoff = al_at(Lay, 2),
    Datasz = al_at(Lay, 3),
    Dva = al_at(Lay, 5),
    Vb = 4194304,
    Syms = xa_dw_fn_syms(Fs, nil),
    St = xa_dw_symtab(Syms, 1, 1, [xa_dw_zeros(24)], [xa_dw_u8(0)]),
    [
        xa_dw_sec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, nil),
        xa_dw_sec(
            ".text",
            1,
            6,
            al_wrap((Vb + Codeoff)),
            Codeoff,
            al_wrap((al_at(Lay, 1) - Codeoff)),
            0,
            0,
            32,
            0,
            nil
        ),
        xa_dw_sec(".data", 1, 3, Dva, Dataoff, Datasz, 0, 0, 16, 0, nil),
        xa_dw_sec(
            ".bss",
            8,
            3,
            al_wrap((Dva + Datasz)),
            al_wrap((Dataoff + Datasz)),
            al_wrap((al_at(Lay, 4) - Datasz)),
            0,
            0,
            16,
            0,
            nil
        ),
        xa_dw_sec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xa_dw_abbrev()),
        xa_dw_sec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 0)),
        xa_dw_sec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 1)),
        xa_dw_sec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 2)),
        xa_dw_sec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 3)),
        xa_dw_sec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, Frames),
        xa_dw_sec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 4)),
        xa_dw_sec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, al_at(Dw, 5)),
        xa_dw_sec(".symtab", 2, 0, 0, 0, 0, 13, al_wrap((al_len(Syms) + 1)), 8, 24, al_car(St)),
        xa_dw_sec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, al_cdr(St)),
        xa_dw_sec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, "")
    ].

%% Build the `-g` ELF from a capture: the unchanged image (its header's section-table fields aside) followed by the
%% debug sections. `dbg` is `(comp-dir (program-sources ...) (runtime-sources ...) ((old . new) ...) runtime-root)`,
%% main program source first (see `xa-dw-display`); `a64` selects AArch64 code (CFI decoder and registers).
% !caps: (!fs-ro !try)
xa_dwarf_elf_from_capture(Cap, Dbg, A64) ->
    Parts = al_at(Cap, 1),
    Funs = al_at(Cap, 2),
    Usrcs = al_nth(1, Dbg),
    Rsrcs = al_nth(2, Dbg),
    Img = xa_dw_flatten(al_cdr(al_at(Parts, 0)), nil, 0, nil),
    Tbl = al_at(Parts, 1),
    Codeoff = case al_truthy(al_at(Parts, 6)) of
        true -> xa_elf_air_jit_code_off();
        false -> xa_elf_code_off()
    end,
    Lo = al_wrap((4194304 + Codeoff)),
    Hi = al_wrap((4194304 + al_at(Parts, 2))),
    Lmap = xa_dw_code_labels(maps:keys(Tbl), Tbl, Lo, Hi, #{}),
    Sc = xa_dw_scan_sources(Usrcs),
    Ctx = al_vec([
        Lmap,
        xa_dw_fid_names(
            case (Funs =:= nil orelse Funs =:= []) of
                true -> nil;
                false -> maps:keys(Funs)
            end,
            Funs,
            #{}
        ),
        xa_dw_lam_owners(maps:keys(Tbl), #{}),
        al_at(Sc, 0),
        al_at(Sc, 1),
        xa_dw_scan_rt_sources(Rsrcs, 1, #{}, A64),
        al_wrap((al_len(Rsrcs) + 1))
    ]),
    Fs = xa_dw_fill_lines(xa_dw_fn_records(xa_dwc_isort(maps:keys(Lmap)), Hi, Ctx, nil), al_at(Sc, 2)),
    Frames = xa_dw_debug_frame(al_sub(Img, Codeoff, al_at(Parts, 2)), Lo, xa_dw_cfi_funcs(Fs, Lo, nil), A64),
    Disp = xa_dw_display(Dbg),
    Ufs = xa_dw_filter_user(Fs, true, nil),
    Dctx = case (al_len(Cap) > 4) of
        true -> al_at(Cap, 4);
        false -> nil
    end,
    InlMap = case ((is_tuple(Dctx) andalso element(1, Dctx) =:= al_vec) andalso
        (al_len(Dctx) > 3) andalso
        al_vecp(al_at(Dctx, 3))) of
        true -> al_at(al_at(Dctx, 3), 1);
        false -> nil
    end,
    FnLocs = case ((is_tuple(Dctx) andalso element(1, Dctx) =:= al_vec) andalso (al_len(Dctx) > 4)) of
        true -> al_at(Dctx, 4);
        false -> nil
    end,
    Vstarts = xa_dws_var_starts(maps:keys(Tbl), Tbl, Lo, Hi, #{}),
    Jts = xa_dwl_jt_addrs(maps:keys(Tbl), Tbl, Lo, Hi, nil),
    Inlm = xa_dws_inline_spans(Tbl, InlMap, Ufs, Lo, Hi),
    Va = xa_dwl_cu_all(
        Ufs,
        Funs,
        case (al_len(Cap) > 3) of
            true -> al_at(Cap, 3);
            false -> nil
        end,
        Img,
        4194304,
        FnLocs,
        Vstarts,
        Jts,
        A64,
        nil,
        #{},
        #{},
        0,
        nil,
        nil
    ),
    Uext = al_vec([al_at(Va, 0), al_at(Va, 1), Inlm, al_at(Sc, 0), al_at(Va, 2), xa_dw_scan_structs(Usrcs)]),
    Dw = xa_dw_debug_sections(
        Ufs,
        xa_dws_label_rows(Tbl, Lo, Hi),
        Uext,
        al_at(Disp, 1),
        xa_dw_filter_user(Fs, nil, nil),
        (al_at(Disp, 3) ++ ["<alien-runtime>"]),
        al_at(Disp, 0),
        al_at(Disp, 2)
    ),
    Lay = al_vec([
        Codeoff,
        al_at(Parts, 2),
        al_at(Parts, 3),
        al_at(Parts, 4),
        al_at(Parts, 5),
        case (al_len(Parts) > 7) of
            true -> al_at(Parts, 7);
            false -> al_wrap((4194304 + al_at(Parts, 3)))
        end
    ]),
    xa_dw_assemble(Img, xa_dw_elf_sections(Lay, Dw, Fs, al_at(Frames, 0))).

%% `-g` twin of `xa-compile-air-m4b-elf-full-prof`: compiles exactly as it does, with the module flagged `:dbg`,
%% then appends DWARF 4 debug info, CFI and a symbol table to the unchanged image. `dbg` is the source description
%% of `xa-dwarf-elf-from-capture`; the result is the finished ELF as one byte string.
% !caps: (!jit !io !fs-ro !try)
xa_compile_air_m4b_elf_dbg(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn, Dbg) ->
    Hd = xa_air_prep_cmod_head(
        Forms,
        CapsStr,
        Shk,
        Prof,
        Pure,
        O2,
        Contracts,
        TraceFn,
        true,
        xa_air_cli_tc_mode(),
        nil,
        nil,
        nil
    ),
    Mod1c = xa_cmod_upd(al_at(Hd, 0), ':dbg', xa_dws_ctx(al_nth(1, Dbg))),
    Cap = xa_air_m4b_elf_from_prep(Mod1c, al_at(Hd, 1), O2, Prof),
    case ((is_tuple(Cap) andalso element(1, Cap) =:= al_vec) andalso
        (al_at(Cap, 0) =:= 'xa-dwarf-capture')) of
        true -> xa_dwarf_elf_from_capture(Cap, Dbg, nil);
        false -> error("-g: internal error: the M4b pipeline dropped the debug-info request")
    end.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

