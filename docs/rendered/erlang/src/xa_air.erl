% [Alien pure view (erlang) | 292 fns, 0 structs | 0 effectful]
% effects: pmap=3
-module(alien_mod).
-export([xa_air_ok/1, xa_air_err/1, xa_air_err_p/1, xa_air_list_to_vec/1, xa_air_list_to_vec_long/2, xa_air_map_list_loop/3, xa_air_proper_list_p/1, xa_air_ident_str/1, xa_air_val_ident_str/1, xa_air_sym_repr/1, xa_air_hex_char_p/1, xa_air_hex_digits_loop/3, xa_air_hex_imm_p/1, xa_air_join_sp_loop/2, xa_air_join_sp/1, xa_air_mk_mod/4, xa_air_mod_name/1, xa_air_mod_data/1, xa_air_mod_funcs/1, xa_air_mod_attrs/1, xa_air_mk_fn/10, xa_air_fn_name/1, xa_air_fn_params/1, xa_air_fn_rets/1, xa_air_fn_effects/1, xa_air_fn_caps/1, xa_air_fn_blocks/1, xa_air_fn_valtbl/1, xa_air_fn_valord/1, xa_air_fn_blkidx/1, xa_air_fn_attrs/1, xa_air_mk_blk/6, xa_air_blk_id/1, xa_air_blk_name/1, xa_air_blk_params/1, xa_air_blk_insts/1, xa_air_blk_term/1, xa_air_blk_attrs/1, xa_air_mk_inst/6, xa_air_inst_dsts/1, xa_air_inst_op/1, xa_air_inst_args/1, xa_air_inst_facts/1, xa_air_inst_src/1, xa_air_inst_attrs/1, xa_air_mk_term/4, xa_air_term_op/1, xa_air_term_args/1, xa_air_term_src/1, xa_air_term_attrs/1, xa_air_young_max/0, xa_air_scalar_type_bytes/1, xa_air_vec_elem_type_p/1, xa_air_type_valid_p/1, xa_air_type_eq_p/2, xa_air_type_bytes/1, xa_air_eff_bit/1, xa_air_eff_names/1, xa_air_cap_bit/1, xa_air_cap_names/1, xa_air_cap_allowed_p/2, xa_tgt_cap_deny_ios/0, xa_tgt_cap_deny_win64/0, xa_tgt_cap_deny_android/0, xa_tgt_cap_deny_wasm_unknown/0, xa_tgt_cap_deny_wasm_wasi/0, xa_tgt_cap_deny_freestanding/0, xa_tgt_lookup/1, xa_tgt_name/1, xa_tgt_isa/1, xa_tgt_os/1, xa_tgt_obj_fmt/1, xa_tgt_sym_pfx/1, xa_tgt_caps_deny/1, xa_tgt_impl_chain/1, xa_tgt_apple_p/1, xa_tgt_darwin_p/1, xa_tgt_ios_p/1, xa_tgt_linux_p/1, xa_tgt_android_p/1, xa_tgt_linux_kernel_p/1, xa_tgt_windows_p/1, xa_tgt_win64_abi_p/1, xa_tgt_impl_has_p/2, xa_tgt_tc_r15_p/1, xa_tgt_wasm_p/1, xa_tgt_wasi_p/1, xa_tgt_coff_p/1, xa_tgt_x64_p/1, xa_tgt_a64_p/1, xa_tgt_freestanding_p/1, xa_air_trap_valid_p/1, xa_air_io_ord_p/1, xa_air_ord_valid_p/1, xa_air_kind_info_lo/1, xa_air_kind_info_hi/1, xa_air_kind_info/1, xa_air_tc_slot_info_lo/1, xa_air_tc_slot_info_mid/1, xa_air_tc_slot_info_hi/1, xa_air_tc_slot_info/1, xa_air_tc_slot_public_p/1, xa_air_tc_slot_qwords/1, xa_air_fact_valid_p/1, xa_air_fact_len_lin_term_ok_p/1, xa_air_fact_len_lin_ok_p/2, xa_air_fact_len_lin_terms_ok_p/1, xa_air_fact_peer_p/1, xa_air_fact_dyn_p/1, xa_air_op_info_h_fx/1, xa_air_op_info_h_c/1, xa_air_op_info_h_am/1, xa_air_op_info_h_nz/1, xa_air_op_info_h/1, xa_air_op_info_l_ae/1, xa_air_op_info_l_fl/1, xa_air_op_info_l_mp/1, xa_air_op_info_l_rs/1, xa_air_op_info_l_tz/1, xa_air_op_info_l/1, xa_air_op_info_v/1, xa_air_op_info_call/1, xa_air_op_info_term/1, xa_air_op_info/1, xa_air_v_err_fmt/4, xa_air_v_push_err/5, xa_air_v_nblks/1, xa_air_v_blk_at/2, xa_air_v_ninsts/1, xa_air_v_inst_at/2, xa_air_v_param_name/1, xa_air_v_param_type/1, xa_air_v_param_facts/1, xa_air_v_dst_name/1, xa_air_v_op_tag/1, xa_air_v_op_arg1/1, xa_air_v_op_arg2/1, xa_air_v_in_list_p/2, xa_air_v_dedup_ints_loop/3, xa_air_v_dedup_ints/1, xa_air_v_has_tag_p/2, xa_air_v_get_tag_val/2, xa_air_v_count_tag/3, xa_air_v_has_attr_p/2, xa_air_v_get_attr/2, xa_air_v_has_fact_p/2, xa_air_v_get_fact/2, xa_air_v_set_del/2, xa_air_v_set_del_params/2, xa_air_v_set_del_dsts/2, xa_air_v_set_union/3, xa_air_v_set_keys_sub_p/2, xa_air_v_set_inter_loop/4, xa_air_v_set_inter/3, xa_air_v_set_eq_p/3, xa_air_v_set_grew_p/2, xa_air_v_wl_push/3, xa_air_v_wl_push_list/3, xa_air_v_wl_init_loop/3, xa_air_v_collect_all_vars_dsts/3, xa_air_v_collect_all_vars_params/3, xa_air_v_collect_all_vars_insts/5, xa_air_v_collect_all_vars_blks/5, xa_air_v_ordered_vars/1, xa_air_v_val_entry/2, xa_air_v_val_type/2, xa_air_v_val_facts/2, xa_air_v_op_type/2, xa_air_v_type_is_p/2, xa_air_v_data_kind_val_p/1, xa_air_v_op_is_val_p/3, xa_air_v_raw_int_type_p/1, xa_air_v_float_type_p/1, xa_air_v_vec_type_p/1, xa_air_v_typing_w13_op_p/1, xa_air_v_vec_shape_p/3, xa_air_v_check_inst_typing_w13/5, xa_air_v_extract_part_bytes_ok_p/1, xa_air_v_fp_type_p/1, xa_air_v_check_mv_counts/7, xa_air_v_count_mv_types/3, xa_air_v_count_mv_ops/4, xa_air_v_count_mv_dsts/3, xa_air_v_extra_qwords_params/4, xa_air_v_extra_qwords_ops/5, xa_air_v_check_extra_args/6, xa_air_v_collect_vars_wl/2, xa_air_v_inst_vars/1, xa_air_v_term_vars/1, xa_air_v_op_flags/1, xa_air_v_op_eff/1, xa_air_v_op_extra_cap/1, xa_air_v_callee_name/1, xa_air_v_call_op_p/1, xa_air_v_eff_dep/3, xa_air_v_clo_builtin_name_p/1, xa_air_v_clo_local/2, xa_air_v_clo_ext/2, xa_air_v_dyn_thunk_p/1, xa_air_v_cap_mask_p/1, xa_air_v_clo_decl_mask/3, xa_air_v_attr_allowed/4, xa_air_v_cap_minus/2, xa_air_v_attach_eff_caps/3, xa_air_v_req_mask/2, xa_air_v_cap_atom_mask/1, xa_air_v_attrs_req_mask/2, xa_air_v_eff_seed/2, xa_air_v_eff_fp/2, xa_air_v_eff_sweep/3, xa_air_v_eff_deps_or/3, xa_air_v_eff_summs/3, xa_air_v_eff_caps_map/2, xa_air_v_fn_eff_caps/3, xa_air_v_any_call_op_p/1, xa_air_v_tailcall_op_p/1, xa_air_v_attr_eff_mask/3, xa_air_v_safepoint_op_p/5, xa_air_v_is_safepoint_p/3, xa_air_v_consuming_op_p/3, xa_air_v_is_consuming_p/1, xa_air_v_refine_info/3, xa_air_v_chain_get_fact_loop/6, xa_air_v_chain_has_fact_loop/6, xa_air_v_val_const_origin_loop/5, xa_air_v_val_immutable_p/3, xa_air_v_refine_root/5, xa_air_v_has_imm_data_arg_p/1, xa_air_rot_half/2, xa_air_rot_comb/3, xa_air_rotl_match/4, xa_air_v_term_edges_loop/3, xa_air_v_inst_handler_edges_args/3, xa_air_v_catch_edges_insts/6, xa_air_v_edges_to_succs/2, xa_air_v_add_preds/3, xa_air_v_add_in_edges/3, xa_air_v_rev_map_lists/3, xa_air_v_build_cfg_loop/9, xa_air_v_build_cfg_opts/10, xa_air_v_dfs_rpo_loop/4, xa_air_v_build_rpo_num/3, xa_air_v_chk_up/4, xa_air_v_chk_intersect/4, xa_air_v_chk_first_pred/2, xa_air_v_chk_merge_preds/4, xa_air_v_chk_pass/5, xa_air_v_compute_idom_loop/4, xa_air_v_dom_p/3, xa_air_v_check_var_dom/10, xa_air_v_check_dom_insts/10, xa_air_v_check_dom_blks/9, xa_air_v_check_unique_edge_params/9, xa_air_v_check_unique_edges_loop/8, xa_air_v_check_unique_blks_uses/8, xa_air_l_ident_find/3, xa_air_l_ident_bkey/2, xa_air_l_ident_data/5, xa_air_ffi_nogc_p/1, xa_air_isa_info/1, xa_air_a64_sysreg_info/1, xa_air_v_check_isa_inst/5, xa_air_mk_vec_fill/2]).
-export_type([xa_air_str_list/0, xa_air_int_list/0, xa_air_str_map/0, xa_air_id_map/0, xa_air_set/0, xa_air_int_set/0, xa_air_int_pair/0, xa_air_res/0, xa_air_mapper/2]).

%% List of AIR identifiers, names, tokens, or verifier diagnostic messages.
-type xa_air_str_list() :: list(string()).

%% List of AIR integer block IDs or indices.
-type xa_air_int_list() :: list(integer()).

%% String-to-string AIR lookup map alias.
-type xa_air_str_map() :: #{string() => string()}.

%% String-to-integer AIR index map alias (e.g., block-name to block-ID maps).
-type xa_air_id_map() :: #{string() => integer()}.

%% String membership set alias for AIR passes.
-type xa_air_set() :: #{string() => boolean()}.

%% Integer membership set alias for AIR CFG and verifier passes.
-type xa_air_int_set() :: #{integer() => boolean()}.

%% Pair of fixnum integers for AIR bounds and counts.
-type xa_air_int_pair() :: {integer(), integer()}.

%% Tagged AIR parse/verify result pair: `(t . val)` on success, `(nil . msg)` on error.
-type xa_air_res() :: {any(), any()}.

%% Checked unary mapping function type for AIR list transformers.
-type xa_air_mapper(A, B) :: fun((A) -> B).

%% Wraps a successful AIR parse or verification result in a (t . value) pair.
% -spec xa_air_ok(any()) -> xa_air_res().
xa_air_ok(V) ->
    al_cons(true, V).

%% Constructs a tagged AIR error result (nil . msg) for uniform failure propagation.
% -spec xa_air_err(any()) -> xa_air_res().
xa_air_err(Msg) ->
    al_cons(nil, Msg).

%% Tests whether an AIR result pair represents an error (car is nil).
% -spec xa_air_err_p(xa_air_res()) -> boolean().
xa_air_err_p(Res) ->
    al_null(al_car(Res)).

%% Converts a Lisp list into a fixed-length vector, handling the empty-list case. Lists of up to 16 elements build the
%% vector with one direct `vec` call: `apply` on the variadic `vec` walks the list twice and allocates twice.
% -spec xa_air_list_to_vec(list()) -> list().
xa_air_list_to_vec(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([]);
        false ->
            T1 = al_cdr(Xs),
            case (T1 =:= nil orelse T1 =:= []) of
                true -> al_vec([al_car(Xs)]);
                false ->
                    T2 = al_cdr(T1),
                    case (T2 =:= nil orelse T2 =:= []) of
                        true -> al_vec([al_car(Xs), al_car(T1)]);
                        false ->
                            T3 = al_cdr(T2),
                            case (T3 =:= nil orelse T3 =:= []) of
                                true -> al_vec([al_car(Xs), al_car(T1), al_car(T2)]);
                                false ->
                                    T4 = al_cdr(T3),
                                    case (T4 =:= nil orelse T4 =:= []) of
                                        true -> al_vec([al_car(Xs), al_car(T1), al_car(T2), al_car(T3)]);
                                        false ->
                                            T5 = al_cdr(T4),
                                            case (T5 =:= nil orelse T5 =:= []) of
                                                true -> al_vec([al_car(Xs), al_car(T1), al_car(T2), al_car(T3), al_car(T4)]);
                                                false ->
                                                    T6 = al_cdr(T5),
                                                    case (T6 =:= nil orelse T6 =:= []) of
                                                        true -> al_vec([al_car(Xs), al_car(T1), al_car(T2), al_car(T3), al_car(T4), al_car(T5)]);
                                                        false ->
                                                            T7 = al_cdr(T6),
                                                            case (T7 =:= nil orelse T7 =:= []) of
                                                                true -> al_vec([al_car(Xs), al_car(T1), al_car(T2), al_car(T3), al_car(T4), al_car(T5), al_car(T6)]);
                                                                false -> case al_null(al_cdr(T7)) of
                                                                    true -> al_vec([
                                                                        al_car(Xs),
                                                                        al_car(T1),
                                                                        al_car(T2),
                                                                        al_car(T3),
                                                                        al_car(T4),
                                                                        al_car(T5),
                                                                        al_car(T6),
                                                                        al_car(T7)
                                                                    ]);
                                                                    false -> xa_air_list_to_vec_long(Xs, al_cdr(T7))
                                                                end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% xa-air-list-to-vec for a list of more than 8 elements (`t8`: the cell of its ninth): one direct `vec` call up to 16
%% elements, `apply` beyond.
% -spec xa_air_list_to_vec_long(list(), any()) -> list().
xa_air_list_to_vec_long(Xs, T8) ->
    C1 = al_cdr(Xs),
    C2 = al_cdr(C1),
    C3 = al_cdr(C2),
    C4 = al_cdr(C3),
    C5 = al_cdr(C4),
    C6 = al_cdr(C5),
    C7 = al_cdr(C6),
    T9 = al_cdr(T8),
    case (T9 =:= nil orelse T9 =:= []) of
        true ->
            al_vec([
                al_car(Xs),
                al_car(C1),
                al_car(C2),
                al_car(C3),
                al_car(C4),
                al_car(C5),
                al_car(C6),
                al_car(C7),
                al_car(T8)
            ]);
        false ->
            T10 = al_cdr(T9),
            case (T10 =:= nil orelse T10 =:= []) of
                true ->
                    al_vec([
                        al_car(Xs),
                        al_car(C1),
                        al_car(C2),
                        al_car(C3),
                        al_car(C4),
                        al_car(C5),
                        al_car(C6),
                        al_car(C7),
                        al_car(T8),
                        al_car(T9)
                    ]);
                false ->
                    T11 = al_cdr(T10),
                    case (T11 =:= nil orelse T11 =:= []) of
                        true ->
                            al_vec([
                                al_car(Xs),
                                al_car(C1),
                                al_car(C2),
                                al_car(C3),
                                al_car(C4),
                                al_car(C5),
                                al_car(C6),
                                al_car(C7),
                                al_car(T8),
                                al_car(T9),
                                al_car(T10)
                            ]);
                        false ->
                            T12 = al_cdr(T11),
                            case (T12 =:= nil orelse T12 =:= []) of
                                true ->
                                    al_vec([
                                        al_car(Xs),
                                        al_car(C1),
                                        al_car(C2),
                                        al_car(C3),
                                        al_car(C4),
                                        al_car(C5),
                                        al_car(C6),
                                        al_car(C7),
                                        al_car(T8),
                                        al_car(T9),
                                        al_car(T10),
                                        al_car(T11)
                                    ]);
                                false ->
                                    T13 = al_cdr(T12),
                                    case (T13 =:= nil orelse T13 =:= []) of
                                        true ->
                                            al_vec([
                                                al_car(Xs),
                                                al_car(C1),
                                                al_car(C2),
                                                al_car(C3),
                                                al_car(C4),
                                                al_car(C5),
                                                al_car(C6),
                                                al_car(C7),
                                                al_car(T8),
                                                al_car(T9),
                                                al_car(T10),
                                                al_car(T11),
                                                al_car(T12)
                                            ]);
                                        false ->
                                            T14 = al_cdr(T13),
                                            case (T14 =:= nil orelse T14 =:= []) of
                                                true ->
                                                    al_vec([
                                                        al_car(Xs),
                                                        al_car(C1),
                                                        al_car(C2),
                                                        al_car(C3),
                                                        al_car(C4),
                                                        al_car(C5),
                                                        al_car(C6),
                                                        al_car(C7),
                                                        al_car(T8),
                                                        al_car(T9),
                                                        al_car(T10),
                                                        al_car(T11),
                                                        al_car(T12),
                                                        al_car(T13)
                                                    ]);
                                                false ->
                                                    T15 = al_cdr(T14),
                                                    case (T15 =:= nil orelse T15 =:= []) of
                                                        true -> al_vec([
                                                            al_car(Xs),
                                                            al_car(C1),
                                                            al_car(C2),
                                                            al_car(C3),
                                                            al_car(C4),
                                                            al_car(C5),
                                                            al_car(C6),
                                                            al_car(C7),
                                                            al_car(T8),
                                                            al_car(T9),
                                                            al_car(T10),
                                                            al_car(T11),
                                                            al_car(T12),
                                                            al_car(T13),
                                                            al_car(T14)
                                                        ]);
                                                        false -> case al_null(al_cdr(T15)) of
                                                            true -> al_vec([
                                                                al_car(Xs),
                                                                al_car(C1),
                                                                al_car(C2),
                                                                al_car(C3),
                                                                al_car(C4),
                                                                al_car(C5),
                                                                al_car(C6),
                                                                al_car(C7),
                                                                al_car(T8),
                                                                al_car(T9),
                                                                al_car(T10),
                                                                al_car(T11),
                                                                al_car(T12),
                                                                al_car(T13),
                                                                al_car(T14),
                                                                al_car(T15)
                                                            ]);
                                                            false -> al_apply(vec, Xs)
                                                        end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Tail-recursively maps a unary function over a list into an accumulator, preserving order.
% -spec xa_air_map_list_loop(xa_air_mapper(A, B), list(A), list(B)) -> list(B).
xa_air_map_list_loop(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_map_list_loop(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Validates that an S-expression is nil-terminated rather than an improper dotted pair.
% -spec xa_air_proper_list_p(any()) -> boolean().
xa_air_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_air_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Normalizes a non-empty symbol or string into an AIR identifier string (downcasing strings).
xa_air_ident_str(X) ->
    case is_atom(X) of
        true -> S = al_str(X),
        case (al_len(S) > 0) of
            true -> S;
            false -> nil
        end;
        false -> case is_list(X) of
            true -> case (al_len(X) > 0) of
                true -> string:lowercase(X);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Extracts a valid SSA value identifier, rejecting empty names and the reserved boolean t.
xa_air_val_ident_str(X) ->
    S = xa_air_ident_str(X),
    case ((S =:= nil orelse S =:= []) orelse (S =:= "t")) of
        true -> nil;
        false -> S
    end.

%% Formats a symbol name for canonical AIR printing, bar-escaping nil and t so they round-trip.
% -spec xa_air_sym_repr(any()) -> string().
xa_air_sym_repr(S) ->
    case (not is_list(S)) of
        true -> xa_std_format_sexp(S);
        false ->
            Low = string:lowercase(S),
            case ((Low =:= "nil") orelse (Low =:= "t")) of
                true -> xa_std_sym_bar_esc(S, 0, al_len(S), ["|"]);
                false -> xa_std_sym_repr(S)
            end
    end.

%% Tests whether an ASCII byte code is a valid hexadecimal digit (0-9, a-f, A-F).
% -spec xa_air_hex_char_p(integer()) -> boolean().
xa_air_hex_char_p(C) ->
    (((C >= 48) andalso (C =< 57)) orelse
        ((C >= 97) andalso (C =< 102)) orelse
        ((C >= 65) andalso (C =< 70))).

%% Tail-recursively checks that all remaining characters from the given index are hex digits.
% -spec xa_air_hex_digits_loop(string(), integer(), integer()) -> boolean().
xa_air_hex_digits_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_air_hex_char_p(al_at(S, I))) of
            true -> xa_air_hex_digits_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Recognizes #x... / #X... hexadecimal float bit-pattern immediates of 1 to 16 digits.
% -spec xa_air_hex_imm_p(string()) -> boolean().
xa_air_hex_imm_p(S) ->
    N = al_len(S),
    case ((N < 3) orelse (N > 18)) of
        true -> nil;
        false ->
            C0 = al_at(S, 0),
            C1 = al_at(S, 1),
            case ((C0 =:= 35) andalso ((C1 =:= 120) orelse (C1 =:= 88))) of
                true -> xa_air_hex_digits_loop(S, 2, N);
                false -> nil
            end
    end.

%% Tail-recursively accumulates string tokens separated by single spaces in reverse order.
% -spec xa_air_join_sp_loop(xa_air_str_list(), xa_air_str_list()) -> string().
xa_air_join_sp_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_join_rev(Acc);
        false ->
            Nxt = al_cdr(Xs),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> xa_join_rev(al_cons(al_car(Xs), Acc));
                false -> xa_air_join_sp_loop(Nxt, [" " | al_cons(al_car(Xs), Acc)])
            end
    end.

%% Joins a list of string tokens with single spaces for canonical AIR rendering.
% -spec xa_air_join_sp(xa_air_str_list()) -> string().
xa_air_join_sp(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> xa_air_join_sp_loop(Xs, nil)
    end.

%% Module: (list 'air-mod name data funcs attrs)
xa_air_mk_mod(Name, Data, Funcs, Attrs) ->
    ['air-mod', Name, Data, Funcs, Attrs].

%% Extracts the module name string from an air-mod record.
xa_air_mod_name(M) ->
    al_nth(1, M).

%% Extracts the list of static data definitions from an air-mod record.
xa_air_mod_data(M) ->
    al_nth(2, M).

%% Extracts the list of air-fn function records from an air-mod record.
xa_air_mod_funcs(M) ->
    al_nth(3, M).

%% Extracts the module-level attribute list from an air-mod record.
xa_air_mod_attrs(M) ->
    al_nth(3, case (is_list(M) andalso M =/= []) of
    true -> al_cdr(M);
    false -> nil
end).

%% Function: (list 'air-fn name params rets effects caps blocks valtbl valord blkidx attrs)
xa_air_mk_fn(Name, Params, Rets, Effects, Caps, Blocks, Valtbl, Valord, Blkidx, Attrs) ->
    ['air-fn', Name, Params, Rets, Effects, Caps, Blocks, Valtbl, Valord, Blkidx, Attrs].

%% Extracts the function symbol name from an air-fn record.
xa_air_fn_name(F) ->
    al_nth(1, F).

%% Extracts the parameter specification list from an air-fn record.
xa_air_fn_params(F) ->
    al_nth(2, F).

%% Extracts the declared return type list from an air-fn record.
xa_air_fn_rets(F) ->
    al_nth(3, F).

%% Extracts the declared effect bitmask from an air-fn record.
xa_air_fn_effects(F) ->
    al_nth(3, case (is_list(F) andalso F =/= []) of
    true -> al_cdr(F);
    false -> nil
end).

%% Extracts the declared capability bitmask from an air-fn record.
xa_air_fn_caps(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    al_nth(3, T2).

%% Extracts the ordered list of air-blk basic blocks from an air-fn record.
xa_air_fn_blocks(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    al_nth(3, T3).

%% Extracts the SSA value table mapping names to type and definition metadata.
xa_air_fn_valtbl(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    T4 = case (is_list(T3) andalso T3 =/= []) of
        true -> al_cdr(T3);
        false -> nil
    end,
    al_nth(3, T4).

%% Extracts the canonical definition-order list of SSA value names in a function.
xa_air_fn_valord(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    T4 = case (is_list(T3) andalso T3 =/= []) of
        true -> al_cdr(T3);
        false -> nil
    end,
    T5 = case (is_list(T4) andalso T4 =/= []) of
        true -> al_cdr(T4);
        false -> nil
    end,
    al_nth(3, T5).

%% Extracts the block-name-to-index map used for fast CFG target lookups.
xa_air_fn_blkidx(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    T4 = case (is_list(T3) andalso T3 =/= []) of
        true -> al_cdr(T3);
        false -> nil
    end,
    T5 = case (is_list(T4) andalso T4 =/= []) of
        true -> al_cdr(T4);
        false -> nil
    end,
    T6 = case (is_list(T5) andalso T5 =/= []) of
        true -> al_cdr(T5);
        false -> nil
    end,
    al_nth(3, T6).

%% Extracts the function-level attribute list from an air-fn record.
xa_air_fn_attrs(F) ->
    T1 = case (is_list(F) andalso F =/= []) of
        true -> al_cdr(F);
        false -> nil
    end,
    T2 = case (is_list(T1) andalso T1 =/= []) of
        true -> al_cdr(T1);
        false -> nil
    end,
    T3 = case (is_list(T2) andalso T2 =/= []) of
        true -> al_cdr(T2);
        false -> nil
    end,
    T4 = case (is_list(T3) andalso T3 =/= []) of
        true -> al_cdr(T3);
        false -> nil
    end,
    T5 = case (is_list(T4) andalso T4 =/= []) of
        true -> al_cdr(T4);
        false -> nil
    end,
    T6 = case (is_list(T5) andalso T5 =/= []) of
        true -> al_cdr(T5);
        false -> nil
    end,
    T7 = case (is_list(T6) andalso T6 =/= []) of
        true -> al_cdr(T6);
        false -> nil
    end,
    al_nth(3, T7).

%% Block: `#('air-blk id name params insts term attrs)`, flat 7-slot vector (1 GC object vs 7 cons cells, O(1) reads).
xa_air_mk_blk(Id, Name, Params, Insts, Term, Attrs) ->
    al_vec(['air-blk', Id, Name, Params, Insts, Term, Attrs]).

%% Extracts the numeric block index from an air-blk record.
xa_air_blk_id(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 1);
        false -> al_nth(1, B)
    end.

%% Extracts the label string from an air-blk record.
xa_air_blk_name(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 2);
        false -> al_nth(2, B)
    end.

%% Extracts the block-argument (SSA phi) parameter list from an air-blk record.
xa_air_blk_params(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 3);
        false -> al_nth(3, B)
    end.

%% Extracts the sequential air-inst instruction vector from an air-blk record.
xa_air_blk_insts(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 4);
        false ->
            al_nth(3, case (is_list(B) andalso B =/= []) of
    true -> al_cdr(B);
    false -> nil
end)
    end.

%% Extracts the terminating air-term record that ends a basic block.
xa_air_blk_term(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 5);
        false ->
            T1 = case (is_list(B) andalso B =/= []) of
                true -> al_cdr(B);
                false -> nil
            end,
            T2 = case (is_list(T1) andalso T1 =/= []) of
                true -> al_cdr(T1);
                false -> nil
            end,
            al_nth(3, T2)
    end.

%% Extracts the block-level attribute list from an air-blk record.
xa_air_blk_attrs(B) ->
    case (is_tuple(B) andalso element(1, B) =:= al_vec) of
        true -> al_at(B, 6);
        false ->
            T1 = case (is_list(B) andalso B =/= []) of
                true -> al_cdr(B);
                false -> nil
            end,
            T2 = case (is_list(T1) andalso T1 =/= []) of
                true -> al_cdr(T1);
                false -> nil
            end,
            T3 = case (is_list(T2) andalso T2 =/= []) of
                true -> al_cdr(T2);
                false -> nil
            end,
            al_nth(3, T3)
    end.

%% Inst: `#('air-inst dsts op args facts src attrs)`, flat 7-slot vector (1 GC object vs 4-7 cons cells, O(1) reads).
xa_air_mk_inst(Dsts, Op, Args, Facts, Src, Attrs) ->
    al_vec(['air-inst', Dsts, Op, Args, Facts, Src, Attrs]).

%% Extracts the list of (name type) SSA destinations defined by an instruction.
xa_air_inst_dsts(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 1);
        false -> al_nth(1, Ins)
    end.

%% Extracts the operation mnemonic string from an air-inst record.
xa_air_inst_op(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 2);
        false -> al_nth(2, Ins)
    end.

%% Extracts the parsed operand list from an air-inst record.
xa_air_inst_args(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 3);
        false -> al_nth(3, Ins)
    end.

%% Extracts the refinement facts attached to an instruction's result.
xa_air_inst_facts(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 4);
        false ->
            al_nth(3, case (is_list(Ins) andalso Ins =/= []) of
    true -> al_cdr(Ins);
    false -> nil
end)
    end.

%% Extracts the optional source-location span tag from an air-inst record.
xa_air_inst_src(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 5);
        false ->
            T1 = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_cdr(Ins);
                false -> nil
            end,
            T2 = case (is_list(T1) andalso T1 =/= []) of
                true -> al_cdr(T1);
                false -> nil
            end,
            al_nth(3, T2)
    end.

%% Extracts the trailing (key value) attribute alist from an air-inst record.
xa_air_inst_attrs(Ins) ->
    case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> al_at(Ins, 6);
        false ->
            T1 = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_cdr(Ins);
                false -> nil
            end,
            T2 = case (is_list(T1) andalso T1 =/= []) of
                true -> al_cdr(T1);
                false -> nil
            end,
            T3 = case (is_list(T2) andalso T2 =/= []) of
                true -> al_cdr(T2);
                false -> nil
            end,
            al_nth(3, T3)
    end.

%% Term: `#('air-term op args src attrs)`, flat 5-slot vector (1 GC object vs 3-5 cons cells, O(1) reads).
xa_air_mk_term(Op, Args, Src, Attrs) ->
    al_vec(['air-term', Op, Args, Src, Attrs]).

%% Extracts the terminator mnemonic string from an air-term record.
xa_air_term_op(Tm) ->
    case (is_tuple(Tm) andalso element(1, Tm) =:= al_vec) of
        true -> al_at(Tm, 1);
        false -> al_nth(1, Tm)
    end.

%% Extracts the parsed operand and branch-target list from an air-term record.
xa_air_term_args(Tm) ->
    case (is_tuple(Tm) andalso element(1, Tm) =:= al_vec) of
        true -> al_at(Tm, 2);
        false -> al_nth(2, Tm)
    end.

%% Extracts the optional source-location span tag from an air-term record.
xa_air_term_src(Tm) ->
    case (is_tuple(Tm) andalso element(1, Tm) =:= al_vec) of
        true -> al_at(Tm, 3);
        false -> al_nth(3, Tm)
    end.

%% Extracts the trailing (key value) attribute alist from an air-term record.
xa_air_term_attrs(Tm) ->
    case (is_tuple(Tm) andalso element(1, Tm) =:= al_vec) of
        true -> al_at(Tm, 4);
        false ->
            al_nth(3, case (is_list(Tm) andalso Tm =/= []) of
    true -> al_cdr(Tm);
    false -> nil
end)
    end.

%% Maximum object byte size (32 KiB) eligible for young-generation nursery allocation.
% -spec xa_air_young_max() -> integer().
xa_air_young_max() ->
    32768.

%% Maps each AIR scalar type name to its byte width (0 for b1, -1 if unknown).
% -spec xa_air_scalar_type_bytes(string()) -> integer().
xa_air_scalar_type_bytes(Ty) ->
    case (Ty =:= "val") of
        true -> 8;
        false -> case (Ty =:= "i64") of
            true -> 8;
            false -> case (Ty =:= "f64") of
                true -> 8;
                false -> case (Ty =:= "ptr") of
                    true -> 8;
                    false -> case (Ty =:= "i32") of
                        true -> 4;
                        false -> case (Ty =:= "f32") of
                            true -> 4;
                            false -> case (Ty =:= "i16") of
                                true -> 2;
                                false -> case (Ty =:= "i8") of
                                    true -> 1;
                                    false -> case (Ty =:= "b1") of
                                        true -> 0;
                                        false -> -1
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether a scalar type is a valid SIMD vector lane element (i8..i64, f32, f64).
% -spec xa_air_vec_elem_type_p(string()) -> boolean().
xa_air_vec_elem_type_p(Ty) ->
    ((Ty =:= "i64") orelse
        (Ty =:= "i32") orelse
        (Ty =:= "i16") orelse
        (Ty =:= "i8") orelse
        (Ty =:= "f64") orelse
        (Ty =:= "f32")).

%% Validates that an AIR type is a known scalar or a (vec elem lanes) with 1..65536 lanes.
% -spec xa_air_type_valid_p(any()) -> boolean().
xa_air_type_valid_p(Ty) ->
    case is_list(Ty) of
        true -> (xa_air_scalar_type_bytes(Ty) >= 0);
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            (al_car(Ty) =:= vec) andalso
            al_pairp(al_cdr(Ty)) andalso
            al_pairp(al_cdr(al_cdr(Ty))) andalso
            al_null(al_cdr(al_cdr(al_cdr(Ty))))) of
            true -> Elem = al_nth(1, Ty),
            Lanes = al_nth(2, Ty),
            case is_list(Elem) of
                true ->
                    case al_truthy(xa_air_vec_elem_type_p(Elem)) of
                        true ->
                            (is_number(Lanes) andalso (Lanes >= 1) andalso (Lanes =< 65536));
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Checks structural equality between two normalized AIR scalar or vector types.
% -spec xa_air_type_eq_p(any(), any()) -> boolean().
xa_air_type_eq_p(T1, T2) ->
    case (is_list(T1) andalso is_list(T2)) of
        true -> (T1 =:= T2);
        false -> case ((is_list(T1) andalso T1 =/= []) andalso
            (is_list(T2) andalso T2 =/= []) andalso
            (al_car(T1) =:= vec) andalso
            (al_car(T2) =:= vec)) of
            true -> ((al_nth(1, T1) =:= al_nth(1, T2)) andalso (al_nth(2, T1) =:= al_nth(2, T2)));
            false -> nil
        end
    end.

%% Computes the total storage size in bytes for a scalar or SIMD vector AIR type.
% -spec xa_air_type_bytes(any()) -> integer().
xa_air_type_bytes(Ty) ->
    case is_list(Ty) of
        true -> B = xa_air_scalar_type_bytes(Ty),
        case (B >= 0) of
            true -> B;
            false -> 0
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso
            (al_car(Ty) =:= vec) andalso
            al_pairp(al_cdr(Ty)) andalso
            al_pairp(al_cdr(al_cdr(Ty))) andalso
            al_null(al_cdr(al_cdr(al_cdr(Ty))))) of
            true -> Eb = case is_list(al_nth(1, Ty)) of
                true -> xa_air_scalar_type_bytes(al_nth(1, Ty));
                false -> -1
            end,
            Lanes = al_nth(2, Ty),
            case ((Eb > 0) andalso is_number(Lanes) andalso (Lanes >= 1) andalso (Lanes =< 65536)) of
                true -> (Eb * Lanes);
                false -> 0
            end;
            false -> 0
        end
    end.

%% Maps a canonical AIR effect name (read..noreturn) to its single-bit mask value.
% -spec xa_air_eff_bit(string()) -> integer().
xa_air_eff_bit(Name) ->
    case (Name =:= "read") of
        true -> 1;
        false -> case (Name =:= "write") of
            true -> 2;
            false -> case (Name =:= "alloc") of
                true -> 4;
                false -> case (Name =:= "move") of
                    true -> 8;
                    false -> case (Name =:= "hp") of
                        true -> 16;
                        false -> case (Name =:= "trap") of
                            true -> 32;
                            false -> case (Name =:= "div") of
                                true -> 64;
                                false -> case (Name =:= "sync") of
                                    true -> 128;
                                    false -> case (Name =:= "noreturn") of
                                        true -> 256;
                                        false -> 0
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Decodes a 9-bit effect bitmask into its canonical ordered list of effect names.
% -spec xa_air_eff_names(any()) -> xa_air_str_list().
xa_air_eff_names(Mask) ->
    case ((not is_number(Mask)) orelse (Mask < 0) orelse (Mask > 511)) of
        true -> nil;
        false ->
            E8 = case (not ((Mask band 256) =:= 0)) of
                true -> ["noreturn"];
                false -> nil
            end,
            E7 = case (not ((Mask band 128) =:= 0)) of
                true -> al_cons("sync", E8);
                false -> E8
            end,
            E6 = case (not ((Mask band 64) =:= 0)) of
                true -> al_cons("div", E7);
                false -> E7
            end,
            E5 = case (not ((Mask band 32) =:= 0)) of
                true -> al_cons("trap", E6);
                false -> E6
            end,
            E4 = case (not ((Mask band 16) =:= 0)) of
                true -> al_cons("hp", E5);
                false -> E5
            end,
            E3 = case (not ((Mask band 8) =:= 0)) of
                true -> al_cons("move", E4);
                false -> E4
            end,
            E2 = case (not ((Mask band 4) =:= 0)) of
                true -> al_cons("alloc", E3);
                false -> E3
            end,
            E1 = case (not ((Mask band 2) =:= 0)) of
                true -> al_cons("write", E2);
                false -> E2
            end,
            case (not ((Mask band 1) =:= 0)) of
                true -> al_cons("read", E1);
                false -> E1
            end
    end.

%% Maps a capability name (io, fs-ro, fs-rw, fs, net, ..., ffi) to its bitmask value.
% -spec xa_air_cap_bit(string()) -> integer().
xa_air_cap_bit(Name) ->
    case (Name =:= "io") of
        true -> 1;
        false -> case (Name =:= "fs-ro") of
            true -> 2;
            false -> case (Name =:= "fs-rw") of
                true -> 4;
                false -> case (Name =:= "fs") of
                    true -> 6;
                    false -> case (Name =:= "net") of
                        true -> 8;
                        false -> case (Name =:= "exec") of
                            true -> 16;
                            false -> case (Name =:= "actors") of
                                true -> 32;
                                false -> case (Name =:= "jit") of
                                    true -> 64;
                                    false -> case (Name =:= "try") of
                                        true -> 128;
                                        false -> case (Name =:= "dyn") of
                                            true -> 256;
                                            false -> case (Name =:= "ffi") of
                                                true -> 512;
                                                false -> case (Name =:= "io+ffi") of
                                                    true -> 513;
                                                    false -> case (Name =:= "io+fs-ro") of
                                                        true -> 3;
                                                        false -> case (Name =:= "io+fs-rw") of
                                                            true -> 5;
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
                end
            end
        end
    end.

%% Decodes a 10-bit capability bitmask (0..1023) into its canonical ordered list of capability names.
% -spec xa_air_cap_names(any()) -> xa_air_str_list().
xa_air_cap_names(Mask) ->
    case ((not is_number(Mask)) orelse (Mask < 0) orelse (Mask > 1023)) of
        true -> nil;
        false ->
            C9 = case (not ((Mask band 512) =:= 0)) of
                true -> ["ffi"];
                false -> nil
            end,
            C8 = case (not ((Mask band 256) =:= 0)) of
                true -> al_cons("dyn", C9);
                false -> C9
            end,
            C7 = case (not ((Mask band 128) =:= 0)) of
                true -> al_cons("try", C8);
                false -> C8
            end,
            C6 = case (not ((Mask band 64) =:= 0)) of
                true -> al_cons("jit", C7);
                false -> C7
            end,
            C5 = case (not ((Mask band 32) =:= 0)) of
                true -> al_cons("actors", C6);
                false -> C6
            end,
            C4 = case (not ((Mask band 16) =:= 0)) of
                true -> al_cons("exec", C5);
                false -> C5
            end,
            C3 = case (not ((Mask band 8) =:= 0)) of
                true -> al_cons("net", C4);
                false -> C4
            end,
            C2 = case (not ((Mask band 4) =:= 0)) of
                true -> al_cons("fs-rw", C3);
                false -> C3
            end,
            C1 = case (not ((Mask band 2) =:= 0)) of
                true -> al_cons("fs-ro", C2);
                false -> C2
            end,
            case (not ((Mask band 1) =:= 0)) of
                true -> al_cons("io", C1);
                false -> C1
            end
    end.

%% Checks whether required capabilities are permitted, treating fs-rw as implying fs-ro.
% -spec xa_air_cap_allowed_p(any(), any()) -> boolean().
xa_air_cap_allowed_p(Req, Allowed) ->
    case ((not is_number(Req)) orelse
        (not is_number(Allowed)) orelse
        (Req < 0) orelse
        (Req > 1023) orelse
        (Allowed < 0) orelse
        (Allowed > 1023)) of
        true -> nil;
        false ->
            Eff = case (not ((Allowed band 4) =:= 0)) of
                true -> (Allowed bor 2);
                false -> Allowed
            end,
            ((Req band Eff) =:= Req)
    end.

%% Named target capability-deny bitmasks derived directly from canonical capability bits (io=1..ffi=512).
% -spec xa_tgt_cap_deny_ios() -> integer().
xa_tgt_cap_deny_ios() ->
    (xa_air_cap_bit("exec") bor xa_air_cap_bit("jit")).

%% Return the Windows x64 denied capability bitmask (!jit until W^X JIT support is added).
% -spec xa_tgt_cap_deny_win64() -> integer().
xa_tgt_cap_deny_win64() ->
    xa_air_cap_bit("jit").

%% Return the Android NDK denied capability bitmask (!exec | !jit): app sandboxes forbid exec and W^X JIT pages, while
%% actors run on Bionic pthreads (stock OS-thread actors and the --acr epoll green-actor runtime).
% -spec xa_tgt_cap_deny_android() -> integer().
xa_tgt_cap_deny_android() ->
    (xa_air_cap_bit("exec") bor xa_air_cap_bit("jit")).

%% Reject capabilities without a runtime implementation on browser wasm32.
% -spec xa_tgt_cap_deny_wasm_unknown() -> integer().
xa_tgt_cap_deny_wasm_unknown() ->
    (xa_air_cap_bit("try") bor (xa_air_cap_bit("fs-ro") bor (xa_air_cap_bit("fs-rw") bor (xa_air_cap_bit("net") bor (xa_air_cap_bit("exec") bor (xa_air_cap_bit("actors") bor xa_air_cap_bit("jit"))))))).

%% WASI implements stdio and clocks but not filesystem access or xa-try, so use the same deny mask.
% -spec xa_tgt_cap_deny_wasm_wasi() -> integer().
xa_tgt_cap_deny_wasm_wasi() ->
    xa_tgt_cap_deny_wasm_unknown().

%% Return the freestanding denied capability bitmask covering all 10 canonical capability bits (io=1..ffi=512).
% -spec xa_tgt_cap_deny_freestanding() -> integer().
xa_tgt_cap_deny_freestanding() ->
    1023.

%% Lookup canonical target descriptor (name isa os obj-fmt sym-pfx macho-plat caps-deny impl-chain) or nil.
xa_tgt_lookup(RawName) ->
    case (not is_list(RawName)) of
        true -> nil;
        false ->
            S = string:lowercase(RawName),
            case ((S =:= "x86-64-linux") orelse (S =:= "x86_64-linux") orelse (S =:= "x86-64")) of
                true -> [
                    "x86-64-linux",
                    "x86-64",
                    "linux",
                    "elf64",
                    "",
                    0,
                    0,
                    ["x86-64-linux", "linux-glibc", "linux", "linux-kernel", "x86-64", "portable"]
                ];
                false -> case ((S =:= "aarch64-linux") orelse (S =:= "arm64-linux") orelse (S =:= "aarch64")) of
                    true -> [
                        "aarch64-linux",
                        "aarch64",
                        "linux",
                        "elf64",
                        "",
                        0,
                        0,
                        ["aarch64-linux", "linux-glibc", "linux", "linux-kernel", "aarch64", "portable"]
                    ];
                    false -> case ((S =:= "aarch64-apple-darwin") orelse
                        (S =:= "arm64-apple-darwin") orelse
                        (S =:= "arm64-macos") orelse
                        (S =:= "aarch64-darwin")) of
                        true -> [
                            "aarch64-apple-darwin",
                            "aarch64",
                            "darwin",
                            "macho64",
                            "_",
                            1,
                            0,
                            ["aarch64-apple-darwin", "darwin", "apple", "aarch64", "portable"]
                        ];
                        false -> case ((S =:= "aarch64-apple-ios") orelse (S =:= "arm64-ios")) of
                            true -> [
                                "aarch64-apple-ios",
                                "aarch64",
                                "ios",
                                "macho64",
                                "_",
                                2,
                                xa_tgt_cap_deny_ios(),
                                ["aarch64-apple-ios", "ios", "apple", "aarch64", "portable"]
                            ];
                            false -> case ((S =:= "aarch64-apple-ios-sim") orelse (S =:= "arm64-ios-sim")) of
                                true -> [
                                    "aarch64-apple-ios-sim",
                                    "aarch64",
                                    "ios-sim",
                                    "macho64",
                                    "_",
                                    7,
                                    xa_tgt_cap_deny_ios(),
                                    ["aarch64-apple-ios-sim", "ios-sim", "ios", "apple", "aarch64", "portable"]
                                ];
                                false -> case ((S =:= "aarch64-linux-android") orelse
                                    (S =:= "aarch64-android") orelse
                                    (S =:= "arm64-android") orelse
                                    (S =:= "android-arm64")) of
                                    true -> [
                                        "aarch64-linux-android",
                                        "aarch64",
                                        "android",
                                        "elf64",
                                        "",
                                        0,
                                        xa_tgt_cap_deny_android(),
                                        ["aarch64-linux-android", "android", "linux-kernel", "aarch64", "portable"]
                                    ];
                                    false -> case ((S =:= "x86-64-linux-android") orelse
                                        (S =:= "x86_64-linux-android") orelse
                                        (S =:= "android-x64")) of
                                        true -> [
                                            "x86-64-linux-android",
                                            "x86-64",
                                            "android",
                                            "elf64",
                                            "",
                                            0,
                                            xa_tgt_cap_deny_android(),
                                            ["x86-64-linux-android", "android", "linux-kernel", "x86-64", "portable"]
                                        ];
                                        false -> case ((S =:= "x86-64-pc-windows-msvc") orelse
                                            (S =:= "x86_64-pc-windows-msvc") orelse
                                            (S =:= "x86-64-windows") orelse
                                            (S =:= "win64")) of
                                            true -> [
                                                "x86-64-pc-windows-msvc",
                                                "x86-64",
                                                "windows",
                                                "coff64",
                                                "",
                                                0,
                                                xa_tgt_cap_deny_win64(),
                                                ["x86-64-pc-windows-msvc", "windows", "x86-64", "portable"]
                                            ];
                                            false -> case ((S =:= "wasm32-unknown-unknown") orelse (S =:= "wasm32") orelse (S =:= "wasm32-web")) of
                                                true -> [
                                                    "wasm32-unknown-unknown",
                                                    "wasm32",
                                                    "wasm",
                                                    "wasm32",
                                                    "",
                                                    0,
                                                    xa_tgt_cap_deny_wasm_unknown(),
                                                    ["wasm32-unknown-unknown", "wasm32", "portable"]
                                                ];
                                                false -> case ((S =:= "wasm32-wasi") orelse (S =:= "wasm32-wasip1")) of
                                                    true -> [
                                                        "wasm32-wasi",
                                                        "wasm32",
                                                        "wasi",
                                                        "wasm32",
                                                        "",
                                                        0,
                                                        xa_tgt_cap_deny_wasm_wasi(),
                                                        ["wasm32-wasi", "wasi", "wasm32", "portable"]
                                                    ];
                                                    false -> case ((S =:= "x86-64-none") orelse
                                                        (S =:= "x86_64-none") orelse
                                                        (S =:= "x86_64-unknown-none") orelse
                                                        (S =:= "x86-64-unknown-none") orelse
                                                        (S =:= "x86_64-none-elf")) of
                                                        true -> [
                                                            "x86-64-none",
                                                            "x86-64",
                                                            "none",
                                                            "elf64",
                                                            "",
                                                            0,
                                                            xa_tgt_cap_deny_freestanding(),
                                                            ["x86-64-none", "freestanding", "x86-64", "portable"]
                                                        ];
                                                        false -> case ((S =:= "aarch64-none") orelse
                                                            (S =:= "arm64-none") orelse
                                                            (S =:= "aarch64-unknown-none") orelse
                                                            (S =:= "aarch64-none-elf")) of
                                                            true -> [
                                                                "aarch64-none",
                                                                "aarch64",
                                                                "none",
                                                                "elf64",
                                                                "",
                                                                0,
                                                                xa_tgt_cap_deny_freestanding(),
                                                                ["aarch64-none", "freestanding", "aarch64", "portable"]
                                                            ];
                                                            false -> nil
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

%% Return the canonical triple name string of a target descriptor.
xa_tgt_name(Td) ->
    al_nth(0, Td).

%% Return the ISA string ("x86-64", "aarch64", or "wasm32") of a target descriptor.
xa_tgt_isa(Td) ->
    al_nth(1, Td).

%% Return the OS string ("linux", "darwin", "ios", "ios-sim", "android", "windows", "wasm", or "wasi").
xa_tgt_os(Td) ->
    al_nth(2, Td).

%% Return the object format string ("elf64", "macho64", "coff64", or "wasm32") of a target descriptor.
xa_tgt_obj_fmt(Td) ->
    al_nth(3, Td).

%% Return the C symbol prefix string ("" on Linux/Android/Win64/Wasm32, "_" on Apple).
xa_tgt_sym_pfx(Td) ->
    al_nth(4, Td).

%% Return the bitmask of capabilities denied at compile time on this target.
xa_tgt_caps_deny(Td) ->
    al_nth(6, Td).

%% Return the ordered (impl ...) fallback key chain for this target descriptor.
xa_tgt_impl_chain(Td) ->
    al_nth(7, Td).

%% Return true when target descriptor represents any Apple OS (macOS, iOS, or iOS Simulator).
xa_tgt_apple_p(Td) ->
    (al_nth(3, Td) =:= "macho64").

%% Return true when target descriptor represents macOS (aarch64-apple-darwin).
xa_tgt_darwin_p(Td) ->
    (al_nth(2, Td) =:= "darwin").

%% Return true when target descriptor represents iOS device or iOS Simulator.
xa_tgt_ios_p(Td) ->
    ((al_nth(2, Td) =:= "ios") orelse (al_nth(2, Td) =:= "ios-sim")).

%% Return true when target descriptor represents pure GNU/static Linux (x86-64 or AArch64).
xa_tgt_linux_p(Td) ->
    (al_nth(2, Td) =:= "linux").

%% Return true when target descriptor represents Android NDK (aarch64 or x86-64).
xa_tgt_android_p(Td) ->
    (al_nth(2, Td) =:= "android").

%% Return true when target descriptor uses the Linux kernel ABI (Linux or Android).
xa_tgt_linux_kernel_p(Td) ->
    case xa_tgt_linux_p(Td) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_tgt_android_p(Td)
    end.

%% Return true when target descriptor represents Windows x64.
xa_tgt_windows_p(Td) ->
    (al_nth(2, Td) =:= "windows").

%% Return true when target descriptor uses the Windows x64 ABI.
xa_tgt_win64_abi_p(Td) ->
    case al_truthy(xa_tgt_x64_p(Td)) of true -> xa_tgt_windows_p(Td); false -> nil end.

%% Return true when target impl-chain list contains tag string.
xa_tgt_impl_has_p(Xs, Tag) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Tag) of
            true -> true;
            false -> xa_tgt_impl_has_p(al_cdr(Xs), Tag)
        end
    end.

%% Return true when x86-64 target pins r15 as TC instead of gs: (Win64, Android x64, or Linux --lib-tc=r15).
xa_tgt_tc_r15_p(Td) ->
    case xa_tgt_win64_abi_p(Td) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_tgt_x64_p(Td)) of
                true ->
                    case xa_tgt_android_p(Td) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_tgt_impl_has_p(al_nth(7, Td), "tc-r15")
                    end;
                false -> nil
            end
    end.

%% Return true when target descriptor uses the WebAssembly 32-bit ISA.
xa_tgt_wasm_p(Td) ->
    (al_nth(1, Td) =:= "wasm32").

%% Return true when target descriptor represents WASI Preview 1 (wasm32-wasi).
xa_tgt_wasi_p(Td) ->
    (al_nth(2, Td) =:= "wasi").

%% Return true when target descriptor emits PE/COFF x86-64 relocatable objects.
xa_tgt_coff_p(Td) ->
    (al_nth(3, Td) =:= "coff64").

%% Return true when target descriptor uses the x86-64 ISA.
xa_tgt_x64_p(Td) ->
    (al_nth(1, Td) =:= "x86-64").

%% Return true when target descriptor uses the AArch64 ISA.
xa_tgt_a64_p(Td) ->
    (al_nth(1, Td) =:= "aarch64").

%% Return true when target descriptor represents a freestanding bare-metal target (os = "none").
xa_tgt_freestanding_p(Td) ->
    (al_nth(2, Td) =:= "none").

%% Validates that a trap reason name belongs to the fixed set of AIR runtime traps.
% -spec xa_air_trap_valid_p(string()) -> boolean().
xa_air_trap_valid_p(Name) ->
    ((Name =:= "type") orelse
        (Name =:= "pair") orelse
        (Name =:= "int") orelse
        (Name =:= "i64") orelse
        (Name =:= "bounds") orelse
        (Name =:= "div0") orelse
        (Name =:= "arity") orelse
        (Name =:= "overflow") orelse
        (Name =:= "cap") orelse
        (Name =:= "stack") orelse
        (Name =:= "fuel") orelse
        (Name =:= "oom") orelse
        (Name =:= "user")).

%% Recognizes explicit hardware I/O orderings, which are valid only on l.fence.
% -spec xa_air_io_ord_p(any()) -> boolean().
xa_air_io_ord_p(Name) ->
    ((Name =:= "io-acq") orelse (Name =:= "io-rel") orelse (Name =:= "io-seq")).

%% Recognizes the shared AIR ordering vocabulary; the verifier enforces per-op legality.
% -spec xa_air_ord_valid_p(any()) -> boolean().
xa_air_ord_valid_p(Name) ->
    case (Name =:= "rlx") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Name =:= "acq") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Name =:= "rel") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Name =:= "acqrel") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Name =:= "sc") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_air_io_ord_p(Name)
                                    end
                            end
                    end
            end
    end.

%% Returns (list kind-num tag min-off max-off var-size-p) or nil
xa_air_kind_info_lo(Name) ->
    case (Name =:= "bigint") of
        true -> [48, 6, -6, -1, true];
        false -> case (Name =:= "cell") of
            true -> [40, 5, -5, 3, nil];
            false -> case (Name =:= "closure") of
                true -> [32, 4, -4, -1, true];
                false -> case (Name =:= "ext-bytes") of
                    true -> [64, 5, -5, 35, nil];
                    false -> case (Name =:= "f32-vec") of
                        true -> [88, 5, -5, -1, true];
                        false -> case (Name =:= "f64") of
                            true -> [216, 5, -5, 3, nil];
                            false -> case (Name =:= "f64-vec") of
                                true -> [56, 5, -5, -1, true];
                                false -> case (Name =:= "future") of
                                    true -> [176, 5, -5, 11, nil];
                                    false -> case (Name =:= "hnode") of
                                        true -> [232, 5, -5, -1, true];
                                        false -> case (Name =:= "i32-vec") of
                                            true -> [184, 5, -5, -1, true];
                                            false -> case (Name =:= "i64-vec") of
                                                true -> [136, 5, -5, -1, true];
                                                false -> case (Name =:= "map") of
                                                    true -> [168, 5, -5, 11, nil];
                                                    false -> case (Name =:= "mut-bytes") of
                                                        true -> [96, 5, -5, 27, nil];
                                                        false -> nil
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

%% Upper lookup partition (pair..vec) mapping heap header kinds to (kind-num tag min-off max-off var-size-p).
xa_air_kind_info_hi(Name) ->
    case (Name =:= "pair") of
        true -> [8, 1, -1, 15, nil];
        false -> case (Name =:= "pid") of
            true -> [72, 5, -5, 3, nil];
            false -> case (Name =:= "raw-f64-struct") of
                true -> [120, 5, -5, -1, true];
                false -> case (Name =:= "raw-i64-struct") of
                    true -> [152, 5, -5, -1, true];
                    false -> case (Name =:= "slice") of
                        true -> [200, 5, -5, 19, nil];
                        false -> case (Name =:= "strbuf") of
                            true -> [208, 5, -5, -1, true];
                            false -> case (Name =:= "string") of
                                true -> [16, 2, -2, -1, true];
                                false -> case (Name =:= "symbol") of
                                    true -> [24, 3, -3, 21, nil];
                                    false -> case (Name =:= "u8-vec") of
                                        true -> [248, 5, -5, -1, true];
                                        false -> case (Name =:= "vec") of
                                            true -> [104, 5, -5, -1, true];
                                            false -> nil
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

%% Dispatches heap object header kind metadata lookup across the split alphabetical tables.
xa_air_kind_info(Name) ->
    case ((not is_list(Name)) orelse (al_len(Name) =:= 0)) of
        true -> nil;
        false -> case (al_at(Name, 0) < 112) of
            true -> xa_air_kind_info_lo(Name);
            false -> xa_air_kind_info_hi(Name)
        end
    end.

%% Returns (list off scanned-p) or nil
xa_air_tc_slot_info_lo(Name) ->
    case (Name =:= "arena-base") of
        true -> [65488, nil];
        false -> case (Name =:= "arena-depth") of
            true -> [65496, nil];
            false -> case (Name =:= "arena-epoch") of
                true -> [70112, nil];
                false -> case (Name =:= "arena-epoch-gen") of
                    true -> [70120, nil];
                    false -> case (Name =:= "arena-epochs") of
                        true -> [72192, nil];
                        false -> case (Name =:= "arena-stack") of
                            true -> [63424, nil];
                            false -> case (Name =:= "base") of
                                true -> [0, nil];
                                false -> case (Name =:= "caps-mask") of
                                    true -> [496, nil];
                                    false -> case (Name =:= "catch-records") of
                                        true -> [8704, nil];
                                        false -> case (Name =:= "catch-top") of
                                            true -> [208, nil];
                                            false -> case (Name =:= "efw") of
                                                true -> [66560, nil];
                                                false -> case (Name =:= "equal-depth") of
                                                    true -> [440, nil];
                                                    false -> case (Name =:= "errbuf") of
                                                        true -> [65536, nil];
                                                        false -> case (Name =:= "extra-argc") of
                                                            true -> [200, nil];
                                                            false -> case (Name =:= "extra-args") of
                                                                true -> [512, true];
                                                                false -> case (Name =:= "ext-bytes-live-cnt") of
                                                                    true -> [73752, nil];
                                                                    false -> case (Name =:= "ext-bytes-owner-id") of
                                                                        true -> [73728, nil];
                                                                        false -> case (Name =:= "ext-bytes-tab-cap") of
                                                                            true -> [73744, nil];
                                                                            false -> case (Name =:= "ext-bytes-tab-ptr") of
                                                                                true -> [73736, nil];
                                                                                false -> case (Name =:= "ffi-cleanup-top") of
                                                                                    true -> [70064, nil];
                                                                                    false -> case (Name =:= "ffi-depth") of
                                                                                        true -> [70040, nil];
                                                                                        false -> case (Name =:= "ffi-host-gs") of
                                                                                            true -> [70032, nil];
                                                                                            false -> case (Name =:= "ffi-last-err") of
                                                                                                true -> [70048, nil];
                                                                                                false -> case (Name =:= "ffi-saved-fp") of
                                                                                                    true -> [70056, nil];
                                                                                                    false -> case (Name =:= "ffi-saved-hl") of
                                                                                                        true -> [70024, nil];
                                                                                                        false -> case (Name =:= "ffi-saved-hp") of
                                                                                                            true -> [70016, nil];
                                                                                                            false -> case (Name =:= "ffi-tramp-prev") of
                                                                                                                true -> [70072, nil];
                                                                                                                false -> case (Name =:= "fmt-depth") of
                                                                                                                    true -> [448, nil];
                                                                                                                    false -> case (Name =:= "gc-bytes-alloc") of
                                                                                                                        true -> [160, nil];
                                                                                                                        false -> case (Name =:= "gc-bytes-live") of
                                                                                                                            true -> [168, nil];
                                                                                                                            false -> case (Name =:= "gc-major-cnt") of
                                                                                                                                true -> [152, nil];
                                                                                                                                false -> case (Name =:= "gc-minor-cnt") of
                                                                                                                                    true -> [144, nil];
                                                                                                                                    false -> nil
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
        end
    end.

%% Middle lookup partition (is-major..old-start) mapping TC slot names to (offset scanned-p).
xa_air_tc_slot_info_mid(Name) ->
    case (Name =:= "is-major") of
        true -> [96, nil];
        false -> case (Name =:= "jit-chain") of
            true -> [400, true];
            false -> case (Name =:= "jit-roots") of
                true -> [280, true];
                false -> case (Name =:= "mv-count") of
                    true -> [216, nil];
                    false -> case (Name =:= "mv-marker") of
                        true -> [224, nil];
                        false -> case (Name =:= "mv-roots") of
                            true -> [232, true];
                            false -> case (Name =:= "non-main") of
                                true -> [272, nil];
                                false -> case (Name =:= "nursery-end") of
                                    true -> [24, nil];
                                    false -> case (Name =:= "nursery-size") of
                                        true -> [32, nil];
                                        false -> case (Name =:= "nursery-start") of
                                            true -> [16, nil];
                                            false -> case (Name =:= "old-alt-end") of
                                                true -> [72, nil];
                                                false -> case (Name =:= "old-alt-start") of
                                                    true -> [64, nil];
                                                    false -> case (Name =:= "old-bump") of
                                                        true -> [56, nil];
                                                        false -> case (Name =:= "old-end") of
                                                            true -> [48, nil];
                                                            false -> case (Name =:= "old-start") of
                                                                true -> [40, nil];
                                                                false -> nil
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

%% Upper lookup partition (remset-buf..weak-sym-head) mapping TC slot names to (offset scanned-p).
xa_air_tc_slot_info_hi(Name) ->
    case (Name =:= "remset-buf") of
        true -> [120, nil];
        false -> case (Name =:= "remset-cap") of
            true -> [136, nil];
            false -> case (Name =:= "remset-count") of
                true -> [128, nil];
                false -> case (Name =:= "root-stash") of
                    true -> [65480, true];
                    false -> case (Name =:= "sandbox") of
                        true -> [320, nil];
                        false -> case (Name =:= "sb-stack-limit") of
                            true -> [65472, nil];
                            false -> case (Name =:= "semi-size") of
                                true -> [80, nil];
                                false -> case (Name =:= "stack-limit") of
                                    true -> [504, nil];
                                    false -> case (Name =:= "thread-kind") of
                                        true -> [8, nil];
                                        false -> case (Name =:= "weak-sym-dirty") of
                                            true -> [112, nil];
                                            false -> case (Name =:= "weak-sym-head") of
                                                true -> [104, nil];
                                                false -> nil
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

%% Dispatches thread-context (TC) slot metadata lookup by first character across three partitions.
xa_air_tc_slot_info(Name) ->
    case ((not is_list(Name)) orelse (al_len(Name) =:= 0)) of
        true -> nil;
        false ->
            C0 = al_at(Name, 0),
            case (C0 < 105) of
                true -> xa_air_tc_slot_info_lo(Name);
                false -> case (C0 < 114) of
                    true -> xa_air_tc_slot_info_mid(Name);
                    false -> xa_air_tc_slot_info_hi(Name)
                end
            end
    end.

%% Identifies the small set of TC slots accessible to non-privileged AIR code (extra-args and mv slots).
xa_air_tc_slot_public_p(Slot) ->
    ((Slot =:= "extra-args") orelse
        (Slot =:= "mv-roots") orelse
        (Slot =:= "extra-argc") orelse
        (Slot =:= "mv-count") orelse
        (Slot =:= "mv-marker")).

%% Returns the 64-bit word count of a named TC slot for bounds-checking indexed TC accesses.
xa_air_tc_slot_qwords(Slot) ->
    case (Slot =:= "mv-roots") of
        true -> 4;
        false -> case (Slot =:= "extra-args") of
            true -> 1024;
            false -> case (Slot =:= "jit-roots") of
                true -> 2;
                false -> case (Slot =:= "sandbox") of
                    true -> 10;
                    false -> case (Slot =:= "catch-records") of
                        true -> 6836;
                        false -> case (Slot =:= "arena-stack") of
                            true -> 256;
                            false -> case (Slot =:= "arena-epochs") of
                                true -> 64;
                                false -> case (Slot =:= "errbuf") of
                                    true -> 128;
                                    false -> case (Slot =:= "efw") of
                                        true -> 8;
                                        false -> case (not al_null(xa_air_tc_slot_info(Slot))) of
                                            true -> 1;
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
    end.

%% Validates an atomic or structured AIR refinement fact (fix, kind, tag, range, len-of, len-is, len-class, etc.).
xa_air_fact_valid_p(F) ->
    case is_list(F) of
        true -> ((F =:= "fix") orelse
            (F =:= "nonzero") orelse
            (F =:= "immutable") orelse
            (F =:= "unique") orelse
            (F =:= "young") orelse
            (F =:= "noescape") orelse
            (F =:= "nogc-imm"));
        false -> case ((is_list(F) andalso F =/= []) andalso al_truthy(xa_air_proper_list_p(F))) of
            true -> Hd = al_car(F),
            N = xa_list_len(F),
            case ((Hd =:= "kind") andalso (N =:= 2)) of
                true -> (is_list(al_nth(1, F)) andalso
                    ((al_nth(1, F) =:= "list") orelse (not al_null(xa_air_kind_info(al_nth(1, F))))));
                false -> case ((Hd =:= "tag") andalso (N =:= 2)) of
                    true -> Tg = al_nth(1, F),
                    (is_number(Tg) andalso (Tg >= 0) andalso (Tg =< 7));
                    false -> case ((Hd =:= "range") andalso (N =:= 3)) of
                        true -> Lo = al_nth(1, F),
                        Hi = al_nth(2, F),
                        (is_number(Lo) andalso is_number(Hi) andalso (Lo =< Hi));
                        false -> case ((Hd =:= "len-of") andalso (N =:= 2)) of
                            true -> (is_list(al_nth(1, F)) andalso (al_len(al_nth(1, F)) > 0));
                            false -> case ((Hd =:= "len-is") andalso (N =:= 2)) of
                                true -> K = al_nth(1, F),
                                (is_number(K) andalso al_null(is_float(K)) andalso (K >= 0) andalso (K =< 1048576));
                                false -> case ((Hd =:= "len-class") andalso (N =:= 2)) of
                                    true -> (is_list(al_nth(1, F)) andalso (al_len(al_nth(1, F)) > 0));
                                    false -> case ((Hd =:= "len-lin") andalso (N >= 2) andalso (N =< 6)) of
                                        true -> xa_air_fact_len_lin_ok_p(al_nth(1, F), al_cdr(al_cdr(F)));
                                        false -> case ((Hd =:= "shape") andalso (N =:= 2)) of
                                            true -> (is_list(al_nth(1, F)) andalso (al_len(al_nth(1, F)) > 0));
                                            false -> nil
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
    end.

%% True for one `(C P)` term of a `len-lin` fact: integer coefficient `1 <= C <= 2^16` over a named peer `P`.
xa_air_fact_len_lin_term_ok_p(Tm) ->
    case (is_list(Tm) andalso Tm =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(Tm)) of
                true ->
                    case (xa_list_len(Tm) =:= 2) of
                        true ->
                            begin
                                C = al_nth(0, Tm),
                                P = al_nth(1, Tm),
                                (is_number(C) andalso
                                    al_null(is_float(C)) andalso
                                    (C >= 1) andalso
                                    (C =< 65536) andalso
                                    is_list(P) andalso
                                    (al_len(P) > 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates the `len-lin` schema of Section 7.2: integer `K` with `|K| < 2^40` (`K >= 0` without terms) and
%% 0..4 well-formed peer terms.
xa_air_fact_len_lin_ok_p(K, Terms) ->
    case is_number(K) of
        true ->
            case al_null(is_float(K)) of
                true ->
                    case (K < 1099511627776) of
                        true ->
                            case (K > -1099511627776) of
                                true ->
                                    case ((is_list(Terms) andalso Terms =/= []) orelse (K >= 0)) of
                                        true ->
                                            case (xa_list_len(Terms) =< 4) of
                                                true ->
                                                    xa_air_fact_len_lin_terms_ok_p(Terms);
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

%% True when every element of a proper `len-lin` term list passes `xa-air-fact-len-lin-term-ok-p`.
xa_air_fact_len_lin_terms_ok_p(Terms) ->
    case (Terms =:= nil orelse Terms =:= []) of
        true -> true;
        false -> case (not (is_list(Terms) andalso Terms =/= [])) of
            true -> nil;
            false -> case al_truthy(xa_air_fact_len_lin_term_ok_p(al_car(Terms))) of
                true -> xa_air_fact_len_lin_terms_ok_p(al_cdr(Terms));
                false -> nil
            end
        end
    end.

%% True for a valid fact that names another value of the same function (`len-of`, `len-lin` with peer terms);
%% such facts must be dropped or renamed whenever their carrier is copied out of that function.
xa_air_fact_peer_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xa_air_fact_valid_p(F)) of
                true ->
                    ((al_car(F) =:= "len-of") orelse
                        ((al_car(F) =:= "len-lin") andalso al_pairp(al_cdr(al_cdr(F)))));
                false -> nil
            end;
        false -> nil
    end.

%% Tests whether a valid AIR fact is dynamically checkable at runtime vs. static ownership metadata.
xa_air_fact_dyn_p(F) ->
    case (not al_truthy(xa_air_fact_valid_p(F))) of
        true -> nil;
        false -> case is_list(F) of
            true -> ((F =:= "fix") orelse (F =:= "nonzero"));
            false -> case ((al_car(F) =:= "len-is") orelse (al_car(F) =:= "len-class") orelse (al_car(F) =:= "len-lin")) of
                true -> nil;
                false -> case (al_car(F) =:= "shape") of
                    true -> true;
                    false -> true
                end
            end
        end
    end.

%% Operation metadata table for AIR-H fixnum arithmetic, bitwise, and comparison ops (h.fx.*).
xa_air_op_info_h_fx(Op) ->
    case (Op =:= "h.fx.add") of
        true -> ["h", "op", 2, 2, 32, 0];
        false -> case (Op =:= "h.fx.sub") of
            true -> ["h", "op", 2, 2, 32, 0];
            false -> case (Op =:= "h.fx.mul") of
                true -> ["h", "op", 2, 2, 32, 0];
                false -> case (Op =:= "h.fx.div") of
                    true -> ["h", "op", 2, 2, 32, 0];
                    false -> case (Op =:= "h.fx.mod") of
                        true -> ["h", "op", 2, 2, 32, 0];
                        false -> case (Op =:= "h.fx.and") of
                            true -> ["h", "op", 2, 2, 32, 0];
                            false -> case (Op =:= "h.fx.or") of
                                true -> ["h", "op", 2, 2, 32, 0];
                                false -> case (Op =:= "h.fx.xor") of
                                    true -> ["h", "op", 2, 2, 32, 0];
                                    false -> case (Op =:= "h.fx.shl") of
                                        true -> ["h", "op", 2, 2, 32, 0];
                                        false -> case (Op =:= "h.fx.shr") of
                                            true -> ["h", "op", 2, 2, 32, 0];
                                            false -> case (Op =:= "h.fx.eq") of
                                                true -> ["h", "op", 2, 2, 32, 0];
                                                false -> case (Op =:= "h.fx.lt") of
                                                    true -> ["h", "op", 2, 2, 32, 0];
                                                    false -> case (Op =:= "h.fx.le") of
                                                        true -> ["h", "op", 2, 2, 32, 0];
                                                        false -> case (Op =:= "h.fx.gt") of
                                                            true -> ["h", "op", 2, 2, 32, 0];
                                                            false -> case (Op =:= "h.fx.ge") of
                                                                true -> ["h", "op", 2, 2, 32, 0];
                                                                false -> nil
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

%% Operation metadata table for AIR-H h.c* ops (constants, checks, pairs, closures, catches, cases).
xa_air_op_info_h_c(Op) ->
    case (Op =:= "h.const") of
        true -> ["h", "op", 1, 1, 0, 0];
        false -> case (Op =:= "h.check") of
            true -> ["h", "op", 2, 2, 32, 0];
            false -> case (Op =:= "h.cons") of
                true -> ["h", "op", 2, 2, 28, 17];
                false -> case (Op =:= "h.car") of
                    true -> ["h", "op", 1, 1, 33, 16];
                    false -> case (Op =:= "h.cdr") of
                        true -> ["h", "op", 1, 1, 33, 16];
                        false -> case (Op =:= "h.clo.new") of
                            true -> ["h", "op", 1, -1, 28, 17];
                            false -> case (Op =:= "h.catch.enter") of
                                true -> ["h", "op", 1, 1, 56, 128];
                                false -> case (Op =:= "h.catch.exit") of
                                    true -> ["h", "op", 0, -1, 24, 273];
                                    false -> case (Op =:= "h.catch-ret") of
                                        true -> ["h", "term", 0, -1, 280, 17];
                                        false -> case (Op =:= "h.case") of
                                            true -> ["h", "op", 2, -1, 32, 0];
                                            false -> nil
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

%% Operation metadata table for AIR-H h.a*..h.m* ops (generic arithmetic, arenas, f64 box, maps, mv-call).
xa_air_op_info_h_am(Op) ->
    case (Op =:= "h.add") of
        true -> ["h", "op", 2, 2, 60, 17];
        false -> case (Op =:= "h.arena.enter") of
            true -> ["h", "op", 0, 0, 48, 32];
            false -> case (Op =:= "h.arena.exit") of
                true -> ["h", "op", 1, -1, 60, 65];
                false -> case (Op =:= "h.div") of
                    true -> ["h", "op", 2, 2, 60, 17];
                    false -> case (Op =:= "h.eq") of
                        true -> ["h", "op", 2, 2, 0, 0];
                        false -> case (Op =:= "h.equal") of
                            true -> ["h", "op", 2, 2, 1, 16];
                            false -> case (Op =:= "h.f64.box") of
                                true -> ["h", "op", 1, 1, 28, 17];
                                false -> case (Op =:= "h.f64.unbox") of
                                    true -> ["h", "op", 1, 1, 32, 0];
                                    false -> case (Op =:= "h.fuel") of
                                        true -> ["h", "op", 0, 1, 32, 16];
                                        false -> case (Op =:= "h.ge") of
                                            true -> ["h", "op", 2, 2, 32, 0];
                                            false -> case (Op =:= "h.gt") of
                                                true -> ["h", "op", 2, 2, 32, 0];
                                                false -> case (Op =:= "h.is") of
                                                    true -> ["h", "op", 2, 2, 0, 0];
                                                    false -> case (Op =:= "h.le") of
                                                        true -> ["h", "op", 2, 2, 32, 0];
                                                        false -> case (Op =:= "h.lt") of
                                                            true -> ["h", "op", 2, 2, 32, 0];
                                                            false -> case (Op =:= "h.mul") of
                                                                true -> ["h", "op", 2, 2, 60, 17];
                                                                false -> case (Op =:= "h.mod") of
                                                                    true -> ["h", "op", 2, 2, 60, 17];
                                                                    false -> case (Op =:= "h.map.get") of
                                                                        true -> ["h", "op", 2, 2, 33, 16];
                                                                        false -> case (Op =:= "h.map.put") of
                                                                            true -> ["h", "op", 3, 3, 60, 17];
                                                                            false -> case (Op =:= "h.map.put.reuse") of
                                                                                true -> ["h", "op", 3, 3, 62, 19];
                                                                                false -> case (Op =:= "h.mv.call") of
                                                                                    true -> ["h", "op", 1, -1, 127, 17];
                                                                                    false -> nil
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
                    end
                end
            end
        end
    end.

%% Operation metadata table for AIR-H h.n*..h.z* ops (predicates, refinement, strings, structs, vectors).
xa_air_op_info_h_nz(Op) ->
    case (Op =:= "h.null?") of
        true -> ["h", "op", 1, 1, 0, 0];
        false -> case (Op =:= "h.num.eq") of
            true -> ["h", "op", 2, 2, 32, 0];
            false -> case (Op =:= "h.ne") of
                true -> ["h", "op", 2, 2, 0, 0];
                false -> case (Op =:= "h.refine") of
                    true -> ["h", "op", 2, 2, 0, 4];
                    false -> case (Op =:= "h.rev.reuse") of
                        true -> ["h", "op", 1, 2, 62, 19];
                        false -> case (Op =:= "h.sub") of
                            true -> ["h", "op", 2, 2, 60, 17];
                            false -> case (Op =:= "h.str.len") of
                                true -> ["h", "op", 1, 1, 32, 0];
                                false -> case (Op =:= "h.str.byte") of
                                    true -> ["h", "op", 2, 2, 32, 0];
                                    false -> case (Op =:= "h.str.cat") of
                                        true -> ["h", "op", 2, -1, 60, 17];
                                        false -> case (Op =:= "h.struct.new") of
                                            true -> ["h", "op", 1, -1, 60, 17];
                                            false -> case (Op =:= "h.struct.get") of
                                                true -> ["h", "op", 2, 3, 32, 0];
                                                false -> case (Op =:= "h.vec.new") of
                                                    true -> ["h", "op", 0, -1, 60, 17];
                                                    false -> case (Op =:= "h.vec.ref") of
                                                        true -> ["h", "op", 2, 2, 33, 16];
                                                        false -> case (Op =:= "h.vec.len") of
                                                            true -> ["h", "op", 1, 1, 32, 0];
                                                            false -> case (Op =:= "h.vec.set") of
                                                                true -> ["h", "op", 3, 3, 60, 17];
                                                                false -> case (Op =:= "h.vec.set.reuse") of
                                                                    true -> ["h", "op", 3, 3, 62, 19];
                                                                    false -> nil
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

%% Dispatches AIR-H operation descriptor lookup by prefix character to keep Stage-0 cond chains shallow.
xa_air_op_info_h(Op) ->
    case ((al_len(Op) < 3) orelse (not (al_at(Op, 1) =:= 46))) of
        true -> nil;
        false ->
            C2 = al_at(Op, 2),
            case (C2 =:= 99) of
                true -> xa_air_op_info_h_c(Op);
                false -> case (C2 =:= 102) of
                    true -> case ((al_len(Op) >= 4) andalso (al_at(Op, 3) =:= 120)) of
                        true -> xa_air_op_info_h_fx(Op);
                        false -> xa_air_op_info_h_am(Op)
                    end;
                    false -> case (C2 =< 109) of
                        true -> xa_air_op_info_h_am(Op);
                        false -> xa_air_op_info_h_nz(Op)
                    end
                end
            end
    end.

%% Operation metadata table for AIR-L l.a*..l.e* ops (integer arithmetic, alloc, bitcasts, CAS, casts).
xa_air_op_info_l_ae(Op) ->
    case (Op =:= "l.add") of
        true -> ["l", "op", 2, 2, 0, 0];
        false -> case (Op =:= "l.add.ovf") of
            true -> ["l", "op", 2, 2, 0, 0];
            false -> case (Op =:= "l.add.c") of
                true -> ["l", "op", 2, 2, 0, 0];
                false -> case (Op =:= "l.and") of
                    true -> ["l", "op", 2, 2, 0, 0];
                    false -> case (Op =:= "l.alloc") of
                        true -> ["l", "op", 2, 2, 28, 17];
                        false -> case (Op =:= "l.alloc.fill") of
                            true -> ["l", "op", 3, 3, 28, 17];
                            false -> case (Op =:= "l.addr") of
                                true -> ["l", "op", 1, 1, 0, 0];
                                false -> case (Op =:= "l.alloca") of
                                    true -> ["l", "op", 1, 1, 0, 1024];
                                    false -> case (Op =:= "l.bitcast") of
                                        true -> ["l", "op", 1, 2, 0, 0];
                                        false -> case (Op =:= "l.bswap") of
                                            true -> ["l", "op", 1, 1, 0, 0];
                                            false -> case (Op =:= "l.cas") of
                                                true -> ["l", "op", 5, 5, 131, 24];
                                                false -> case (Op =:= "l.clz") of
                                                    true -> ["l", "op", 1, 1, 0, 0];
                                                    false -> case (Op =:= "l.ctz") of
                                                        true -> ["l", "op", 1, 1, 0, 0];
                                                        false -> case (Op =:= "l.cycles") of
                                                            true -> ["l", "op", 0, 0, 129, 528];
                                                            false -> case (Op =:= "l.clo.self") of
                                                                true -> ["l", "op", 0, 0, 0, 0];
                                                                false -> case (Op =:= "l.cpu.has") of
                                                                    true -> ["l", "op", 1, 1, 0, 0];
                                                                    false -> case (Op =:= "l.cvt.i64.f64") of
                                                                        true -> ["l", "op", 1, 1, 0, 0];
                                                                        false -> case (Op =:= "l.cvt.f64.i64") of
                                                                            true -> ["l", "op", 1, 1, 0, 0];
                                                                            false -> case (Op =:= "l.cvt.f32.f64") of
                                                                                true -> ["l", "op", 1, 1, 0, 0];
                                                                                false -> case (Op =:= "l.cvt.f64.f32") of
                                                                                    true -> ["l", "op", 1, 1, 0, 0];
                                                                                    false -> case (Op =:= "l.eq") of
                                                                                        true -> ["l", "op", 2, 2, 0, 0];
                                                                                        false -> nil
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
                        end
                    end
                end
            end
        end
    end.

%% Operation metadata table for AIR-L l.f*..l.l* ops (floats, fences, heap/frame pointers, loads).
xa_air_op_info_l_fl(Op) ->
    case (Op =:= "l.fadd") of
        true -> ["l", "op", 2, 2, 0, 0];
        false -> case (Op =:= "l.fsub") of
            true -> ["l", "op", 2, 2, 0, 0];
            false -> case (Op =:= "l.fmul") of
                true -> ["l", "op", 2, 2, 0, 0];
                false -> case (Op =:= "l.fdiv") of
                    true -> ["l", "op", 2, 2, 0, 0];
                    false -> case ((Op =:= "l.fsqrt") orelse
                        (Op =:= "l.ffloor") orelse
                        (Op =:= "l.fceil") orelse
                        (Op =:= "l.ftrunc")) of
                        true -> ["l", "op", 1, 1, 0, 0];
                        false -> case (Op =:= "l.fma") of
                            true -> ["l", "op", 3, 3, 0, 0];
                            false -> case (Op =:= "l.fmsub") of
                                true -> ["l", "op", 3, 3, 0, 0];
                                false -> case (Op =:= "l.f16.widen") of
                                    true -> ["l", "op", 1, 1, 0, 0];
                                    false -> case (Op =:= "l.f16.narrow") of
                                        true -> ["l", "op", 1, 1, 0, 0];
                                        false -> case (Op =:= "l.fcmp") of
                                            true -> ["l", "op", 2, 3, 0, 0];
                                            false -> case (Op =:= "l.fmin") of
                                                true -> ["l", "op", 2, 2, 0, 0];
                                                false -> case (Op =:= "l.fmax") of
                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                    false -> case (Op =:= "l.fence") of
                                                        true -> ["l", "op", 0, 1, 128, 24];
                                                        false -> case (Op =:= "l.fp.get") of
                                                            true -> ["l", "op", 0, 0, 1, 1040];
                                                            false -> case (Op =:= "l.fix.word") of
                                                                true -> ["l", "op", 1, 1, 0, 0];
                                                                false -> case (Op =:= "l.ge") of
                                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                                    false -> case (Op =:= "l.gt") of
                                                                        true -> ["l", "op", 2, 2, 0, 0];
                                                                        false -> case (Op =:= "l.hp.get") of
                                                                            true -> ["l", "op", 0, 0, 1, 1040];
                                                                            false -> case (Op =:= "l.hp.set") of
                                                                                true -> ["l", "op", 1, 1, 16, 1040];
                                                                                false -> case (Op =:= "l.hl.get") of
                                                                                    true -> ["l", "op", 0, 0, 1, 1040];
                                                                                    false -> case (Op =:= "l.hl.set") of
                                                                                        true -> ["l", "op", 1, 1, 16, 1040];
                                                                                        false -> case (Op =:= "l.i64.to.ptr") of
                                                                                            true -> ["l", "op", 1, 1, 0, 1024];
                                                                                            false -> case (Op =:= "l.icache.flush") of
                                                                                                true -> ["l", "op", 2, 2, 128, 1024];
                                                                                                false -> case (Op =:= "l.isa") of
                                                                                                    true -> ["l", "op", 0, 4, 131, 1552];
                                                                                                    false -> case (Op =:= "l.le") of
                                                                                                        true -> ["l", "op", 2, 2, 0, 0];
                                                                                                        false -> case (Op =:= "l.lt") of
                                                                                                            true -> ["l", "op", 2, 2, 0, 0];
                                                                                                            false -> case (Op =:= "l.load") of
                                                                                                                true -> ["l", "op", 3, 3, 1, 16];
                                                                                                                false -> case (Op =:= "l.load.imm") of
                                                                                                                    true -> ["l", "op", 3, 3, 0, 0];
                                                                                                                    false -> case (Op =:= "l.load.vol") of
                                                                                                                        true -> ["l", "op", 3, 3, 129, 528];
                                                                                                                        false -> case (Op =:= "l.loadx") of
                                                                                                                            true -> ["l", "op", 4, 5, 1, 16];
                                                                                                                            false -> case (Op =:= "l.load.acq") of
                                                                                                                                true -> ["l", "op", 3, 3, 129, 24];
                                                                                                                                false -> case (Op =:= "l.load.sc") of
                                                                                                                                    true -> ["l", "op", 3, 3, 129, 24];
                                                                                                                                    false -> nil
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
        end
    end.

%% Operation metadata table for AIR-L l.m*..l.p* ops (memcpy/memset, multiply, bitwise, raw pointer math).
xa_air_op_info_l_mp(Op) ->
    case (Op =:= "l.memcpy") of
        true -> ["l", "op", 3, 3, 3, 16];
        false -> case (Op =:= "l.memset") of
            true -> ["l", "op", 3, 3, 2, 16];
            false -> case (Op =:= "l.mul") of
                true -> ["l", "op", 2, 2, 0, 0];
                false -> case (Op =:= "l.mul.ovf") of
                    true -> ["l", "op", 2, 2, 0, 0];
                    false -> case (Op =:= "l.mulh") of
                        true -> ["l", "op", 2, 2, 0, 0];
                        false -> case (Op =:= "l.ne") of
                            true -> ["l", "op", 2, 2, 0, 0];
                            false -> case (Op =:= "l.neg") of
                                true -> ["l", "op", 1, 1, 0, 0];
                                false -> case (Op =:= "l.not") of
                                    true -> ["l", "op", 1, 1, 0, 0];
                                    false -> case (Op =:= "l.or") of
                                        true -> ["l", "op", 2, 2, 0, 0];
                                        false -> case (Op =:= "l.popcnt") of
                                            true -> ["l", "op", 1, 1, 0, 0];
                                            false -> case (Op =:= "l.ptr.to.i64") of
                                                true -> ["l", "op", 1, 1, 0, 1024];
                                                false -> case (Op =:= "l.ptr.add") of
                                                    true -> ["l", "op", 2, 2, 0, 1024];
                                                    false -> nil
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

%% Operation metadata table for AIR-L l.r*..l.s* ops (shifts, signed div/rem, select, stores, syscalls).
xa_air_op_info_l_rs(Op) ->
    case (Op =:= "l.rotr32") of
        true -> ["l", "op", 2, 2, 0, 0];
        false -> case (Op =:= "l.sar") of
            true -> ["l", "op", 2, 2, 0, 0];
            false -> case (Op =:= "l.sdiv") of
                true -> ["l", "op", 2, 2, 32, 0];
                false -> case (Op =:= "l.select") of
                    true -> ["l", "op", 3, 3, 0, 0];
                    false -> case (Op =:= "l.sext") of
                        true -> ["l", "op", 1, 2, 0, 0];
                        false -> case (Op =:= "l.shl") of
                            true -> ["l", "op", 2, 2, 0, 0];
                            false -> case (Op =:= "l.shr") of
                                true -> ["l", "op", 2, 2, 0, 0];
                                false -> case (Op =:= "l.spin-hint") of
                                    true -> ["l", "op", 0, 0, 128, 24];
                                    false -> case (Op =:= "l.srem") of
                                        true -> ["l", "op", 2, 2, 32, 0];
                                        false -> case (Op =:= "l.store") of
                                            true -> ["l", "op", 4, 4, 2, 16];
                                            false -> case (Op =:= "l.store.vol") of
                                                true -> ["l", "op", 4, 4, 130, 528];
                                                false -> case (Op =:= "l.storex") of
                                                    true -> ["l", "op", 5, 6, 2, 16];
                                                    false -> case (Op =:= "l.store.wb") of
                                                        true -> ["l", "op", 3, 4, 2, 16];
                                                        false -> case (Op =:= "l.store.rel") of
                                                            true -> ["l", "op", 4, 4, 130, 24];
                                                            false -> case (Op =:= "l.store.sc") of
                                                                true -> ["l", "op", 4, 4, 130, 24];
                                                                false -> case (Op =:= "l.sub") of
                                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                                    false -> case (Op =:= "l.sub.ovf") of
                                                                        true -> ["l", "op", 2, 2, 0, 0];
                                                                        false -> case (Op =:= "l.sub.c") of
                                                                            true -> ["l", "op", 2, 2, 0, 0];
                                                                            false -> case (Op =:= "l.sym.addr") of
                                                                                true -> ["l", "op", 1, 1, 0, 1024];
                                                                                false -> case (Op =:= "l.sys") of
                                                                                    true -> ["l", "op", 1, 7, 227, 16];
                                                                                    false -> nil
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
                    end
                end
            end
        end
    end.

%% Operation metadata table for AIR-L l.t*..l.z* ops (tagging, TC access, unsigned div/rem, atomics, casts).
xa_air_op_info_l_tz(Op) ->
    case (Op =:= "l.tag") of
        true -> ["l", "op", 2, 2, 0, 0];
        false -> case (Op =:= "l.tc.load") of
            true -> ["l", "op", 1, 3, 1, 16];
            false -> case (Op =:= "l.tc.store") of
                true -> ["l", "op", 2, 4, 2, 16];
                false -> case (Op =:= "l.trunc") of
                    true -> ["l", "op", 1, 2, 0, 0];
                    false -> case (Op =:= "l.udiv") of
                        true -> ["l", "op", 2, 2, 32, 0];
                        false -> case (Op =:= "l.uge") of
                            true -> ["l", "op", 2, 2, 0, 0];
                            false -> case (Op =:= "l.ugt") of
                                true -> ["l", "op", 2, 2, 0, 0];
                                false -> case (Op =:= "l.ule") of
                                    true -> ["l", "op", 2, 2, 0, 0];
                                    false -> case (Op =:= "l.ult") of
                                        true -> ["l", "op", 2, 2, 0, 0];
                                        false -> case (Op =:= "l.umulh") of
                                            true -> ["l", "op", 2, 2, 0, 0];
                                            false -> case (Op =:= "l.urem") of
                                                true -> ["l", "op", 2, 2, 32, 0];
                                                false -> case (Op =:= "l.val.bits") of
                                                    true -> ["l", "op", 1, 1, 0, 0];
                                                    false -> case (Op =:= "l.val.from.i64") of
                                                        true -> ["l", "op", 1, 1, 0, 1024];
                                                        false -> case (Op =:= "l.xadd") of
                                                            true -> ["l", "op", 4, 4, 131, 24];
                                                            false -> case (Op =:= "l.xchg") of
                                                                true -> ["l", "op", 4, 4, 131, 24];
                                                                false -> case (Op =:= "l.xor") of
                                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                                    false -> case (Op =:= "l.zext") of
                                                                        true -> ["l", "op", 1, 2, 0, 0];
                                                                        false -> nil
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
        end
    end.

%% Dispatches AIR-L operation descriptor lookup across the five alphabetical sub-tables.
xa_air_op_info_l(Op) ->
    case ((al_len(Op) < 3) orelse (not (al_at(Op, 1) =:= 46))) of
        true -> nil;
        false ->
            C2 = al_at(Op, 2),
            case (C2 =< 101) of
                true -> xa_air_op_info_l_ae(Op);
                false -> case (C2 =< 108) of
                    true -> xa_air_op_info_l_fl(Op);
                    false -> case (C2 =< 112) of
                        true -> xa_air_op_info_l_mp(Op);
                        false -> case (C2 =< 115) of
                            true -> xa_air_op_info_l_rs(Op);
                            false -> xa_air_op_info_l_tz(Op)
                        end
                    end
                end
            end
    end.

%% Operation metadata table for AIR-L SIMD vector ops (v.*). `v.widen` widens the low lanes of a vector to
%% double-width lanes (f32 -> f64 exactly, i32 -> i64 sign-extended); `v.or` is the lane-wise bitwise OR; `v.extract` reads lane k (scalar type) or the k-th narrower sub-vector (vector type);
%% `v.div` / `v.sqrt` are the lane-wise IEEE-754 `(vec f64 2)` (or x86-64 `(vec f64 4)`) quotient and square root (each
%% lane exactly `l.fdiv` / `l.fsqrt`); `v.zeroupper` marks the end of a 256-bit region (x86-64 `vzeroupper`, a no-op elsewhere).
%% `v.sdot` accumulates signed i16/i8 dot products in i32 lanes; FP16 conversions have separate width and lane rules.
xa_air_op_info_v(Op) ->
    case (Op =:= "v.load") of
        true -> ["l", "op", 3, 3, 1, 16];
        false -> case (Op =:= "v.store") of
            true -> ["l", "op", 4, 4, 2, 16];
            false -> case (Op =:= "v.add") of
                true -> ["l", "op", 2, 2, 0, 0];
                false -> case (Op =:= "v.sub") of
                    true -> ["l", "op", 2, 2, 0, 0];
                    false -> case (Op =:= "v.mul") of
                        true -> ["l", "op", 2, 2, 0, 0];
                        false -> case (Op =:= "v.div") of
                            true -> ["l", "op", 2, 2, 0, 0];
                            false -> case (Op =:= "v.sqrt") of
                                true -> ["l", "op", 1, 1, 0, 0];
                                false -> case (Op =:= "v.min") of
                                    true -> ["l", "op", 2, 2, 0, 0];
                                    false -> case (Op =:= "v.max") of
                                        true -> ["l", "op", 2, 2, 0, 0];
                                        false -> case (Op =:= "v.or") of
                                            true -> ["l", "op", 2, 2, 0, 0];
                                            false -> case (Op =:= "v.and") of
                                                true -> ["l", "op", 2, 2, 0, 0];
                                                false -> case (Op =:= "v.xor") of
                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                    false -> case (Op =:= "v.fma") of
                                                        true -> ["l", "op", 3, 3, 0, 0];
                                                        false -> case (Op =:= "v.sdot") of
                                                            true -> ["l", "op", 3, 3, 0, 0];
                                                            false -> case (Op =:= "v.f16.widen") of
                                                                true -> ["l", "op", 2, 2, 0, 0];
                                                                false -> case (Op =:= "v.f16.narrow") of
                                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                                    false -> case (Op =:= "v.broadcast") of
                                                                        true -> ["l", "op", 1, 2, 0, 0];
                                                                        false -> case (Op =:= "v.pack") of
                                                                            true -> ["l", "op", 3, 3, 0, 0];
                                                                            false -> case (Op =:= "v.packh") of
                                                                                true -> ["l", "op", 3, 3, 0, 0];
                                                                                false -> case (Op =:= "v.cmpeq") of
                                                                                    true -> ["l", "op", 2, 2, 0, 0];
                                                                                    false -> case (Op =:= "v.cmpgt") of
                                                                                        true -> ["l", "op", 2, 2, 0, 0];
                                                                                        false -> case (Op =:= "v.movemask") of
                                                                                            true -> ["l", "op", 1, 2, 0, 0];
                                                                                            false -> case (Op =:= "v.reduce") of
                                                                                                true -> ["l", "op", 1, 3, 0, 0];
                                                                                                false -> case (Op =:= "v.widen") of
                                                                                                    true -> ["l", "op", 1, 2, 0, 0];
                                                                                                    false -> case (Op =:= "v.extract") of
                                                                                                        true -> ["l", "op", 3, 3, 0, 0];
                                                                                                        false -> case (Op =:= "v.zeroupper") of
                                                                                                            true -> ["l", "op", 0, 0, 128, 0];
                                                                                                            false -> nil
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

%% Operation metadata table for direct, unboxed, closure, runtime, and external C call instructions.
xa_air_op_info_call(Op) ->
    case (Op =:= "call") of
        true -> ["both", "op", 1, -1, 127, 17];
        false -> case (Op =:= "call.u") of
            true -> ["both", "op", 1, -1, 127, 17];
            false -> case (Op =:= "call.clo") of
                true -> ["both", "op", 1, -1, 127, 17];
                false -> case (Op =:= "call.rt") of
                    true -> ["both", "op", 1, -1, 127, 17];
                    false -> case (Op =:= "call.ext") of
                        true -> ["l", "op", 2, -1, 127, 1041];
                        false -> case (Op =:= "call.ext.raw") of
                            true -> ["l", "op", 2, -1, 35, 1040];
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Operation metadata table for all AIR block terminators (jump, br, switch, ret, tailcalls, trap, etc.).
xa_air_op_info_term(Op) ->
    case (Op =:= "jump") of
        true -> ["both", "term", 1, -1, 0, 0];
        false -> case (Op =:= "br") of
            true -> ["both", "term", 3, 3, 0, 0];
            false -> case (Op =:= "switch") of
                true -> ["both", "term", 2, -1, 0, 0];
                false -> case (Op =:= "ret") of
                    true -> ["both", "term", 0, -1, 0, 0];
                    false -> case (Op =:= "tailcall") of
                        true -> ["both", "term", 1, -1, 127, 16];
                        false -> case (Op =:= "tailcall.u") of
                            true -> ["both", "term", 1, -1, 127, 16];
                            false -> case (Op =:= "tailcall.clo") of
                                true -> ["both", "term", 1, -1, 127, 16];
                                false -> case (Op =:= "tailcall.rt") of
                                    true -> ["both", "term", 1, -1, 127, 16];
                                    false -> case (Op =:= "h.catch-ret") of
                                        true -> ["h", "term", 0, -1, 280, 17];
                                        false -> case (Op =:= "trap") of
                                            true -> ["both", "term", 1, -1, 288, 16];
                                            false -> case (Op =:= "unreachable") of
                                                true -> ["both", "term", 0, 0, 256, 0];
                                                false -> nil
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

%% Top-level operation table lookup returning (level cat min-args max-args eff-mask flags) for any opcode.
xa_air_op_info(Op) ->
    case ((not is_list(Op)) orelse (al_len(Op) =:= 0)) of
        true -> nil;
        false ->
            C0 = al_at(Op, 0),
            case (C0 =:= 104) of
                true -> xa_air_op_info_h(Op);
                false -> case (C0 =:= 108) of
                    true -> xa_air_op_info_l(Op);
                    false -> case (C0 =:= 118) of
                        true -> xa_air_op_info_v(Op);
                        false -> case (C0 =:= 99) of
                            true -> xa_air_op_info_call(Op);
                            false -> xa_air_op_info_term(Op)
                        end
                    end
                end
            end
    end.

%% Formats a verifier diagnostic prefixed with [AIR verify], function name, optional block, and src span.
% -spec xa_air_v_err_fmt(any(), any(), any(), string()) -> string().
xa_air_v_err_fmt(FnName, BlkName, Src, Msg) ->
    P0 = ("[AIR verify] " ++ al_str(FnName)),
    P1 = case (BlkName =:= nil orelse BlkName =:= []) of
        true -> P0;
        false -> xa_cat4(P0, " (", al_str(BlkName), ")")
    end,
    Spos = case is_number(Src) of
        true -> Src;
        false -> case ((is_tuple(Src) andalso element(1, Src) =:= al_vec) andalso
            (al_len(Src) >= 2) andalso
            (al_at(Src, 0) =:= inl)) of
            true -> al_at(Src, 1);
            false -> Src
        end
    end,
    P2 = case (Spos =:= nil orelse Spos =:= []) of
        true -> P1;
        false -> xa_cat4(P1, " (src ", al_str(Spos), ")")
    end,
    xa_cat3(P2, ": ", Msg).

%% Prepends a formatted AIR verifier diagnostic message to the accumulated error list.
% -spec xa_air_v_push_err(xa_air_str_list(), any(), any(), any(), string()) -> xa_air_str_list().
xa_air_v_push_err(Errs, FnName, BlkName, Src, Msg) ->
    al_cons(xa_air_v_err_fmt(FnName, BlkName, Src, Msg), Errs).

%% Returns the number of basic blocks whether stored as a vector or a plain list.
% -spec xa_air_v_nblks(any()) -> integer().
xa_air_v_nblks(Blocks) ->
    case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> xa_list_len(Blocks)
    end.

%% Indexes the i-th basic block in the compiler's vector representation or in a list fixture.
% -spec xa_air_v_blk_at(any(), integer()) -> any().
xa_air_v_blk_at(Blocks, I) ->
    case (is_list(Blocks) andalso Blocks =/= []) of
        true -> al_nth(I, Blocks);
        false -> case (Blocks =:= nil orelse Blocks =:= []) of
            true -> nil;
            false -> al_at(Blocks, I)
        end
    end.

%% Returns the instruction count of a block whether stored as a vector or a list.
% -spec xa_air_v_ninsts(any()) -> integer().
xa_air_v_ninsts(Insts) ->
    case (is_tuple(Insts) andalso element(1, Insts) =:= al_vec) of
        true -> al_len(Insts);
        false -> xa_list_len(Insts)
    end.

%% Indexes the i-th instruction in the compiler's vector representation or in a list fixture.
% -spec xa_air_v_inst_at(any(), integer()) -> any().
xa_air_v_inst_at(Insts, I) ->
    case (is_list(Insts) andalso Insts =/= []) of
        true -> al_nth(I, Insts);
        false -> case (Insts =:= nil orelse Insts =:= []) of
            true -> nil;
            false -> al_at(Insts, I)
        end
    end.

%% Safely extracts the SSA name from a (name type [facts]) parameter entry.
xa_air_v_param_name(P) ->
    case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> nil
    end.

%% Safely extracts the AIR type from a parameter entry.
xa_air_v_param_type(P) ->
    case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true -> al_nth(1, P);
        false -> nil
    end.

%% Safely extracts the refinement fact list from a parameter entry.
xa_air_v_param_facts(P) ->
    case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
        true -> al_nth(2, P);
        false -> nil
    end.

%% Safely extracts the SSA variable name from a (name type) instruction destination.
xa_air_v_dst_name(D) ->
    case (is_list(D) andalso D =/= []) of
        true -> al_car(D);
        false -> nil
    end.

%% Safely extracts the leading tag symbol (var, imm-i, blk-ref, etc.) from a parsed operand.
xa_air_v_op_tag(Op) ->
    case (is_list(Op) andalso Op =/= []) of
        true -> al_car(Op);
        false -> nil
    end.

%% Reads the first payload field, returning nil on a short or malformed operand (inline cadr, zero `rt_b_nth` call).
xa_air_v_op_arg1(Op) ->
    case (is_list(Op) andalso Op =/= []) of
        true ->
            D = al_cdr(Op),
            case (is_list(D) andalso D =/= []) of
                true -> al_car(D);
                false -> nil
            end;
        false -> nil
    end.

%% Reads the second payload field, returning nil on a short or malformed operand (inline caddr, zero `rt_b_nth` call).
xa_air_v_op_arg2(Op) ->
    case (is_list(Op) andalso Op =/= []) of
        true ->
            D = al_cdr(Op),
            case (is_list(D) andalso D =/= []) of
                true ->
                    D2 = al_cdr(D),
                    case (is_list(D2) andalso D2 =/= []) of
                        true -> al_car(D2);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Linearly tests whether a value is equal to any element of a list.
% -spec xa_air_v_in_list_p(A, list(A)) -> boolean().
xa_air_v_in_list_p(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xa_air_v_in_list_p(X, al_cdr(Xs))
        end
    end.

%% Tail-recursively deduplicates a list of integer block IDs while preserving first-seen order.
% -spec xa_air_v_dedup_ints_loop(xa_air_int_list(), any(), xa_air_int_list()) -> xa_air_int_list().
xa_air_v_dedup_ints_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (not al_truthy(xa_sb_has_p(X, Seen))) of
                true -> xa_air_v_dedup_ints_loop(al_cdr(Xs), xa_sb_put(X, true, Seen), al_cons(X, Acc));
                false -> xa_air_v_dedup_ints_loop(al_cdr(Xs), Seen, Acc)
            end
    end.

%% Removes duplicate integer IDs from a list while preserving order.
% -spec xa_air_v_dedup_ints(xa_air_int_list()) -> xa_air_int_list().
xa_air_v_dedup_ints(Xs) ->
    xa_air_v_dedup_ints_loop(Xs, nil, nil).

%% Tests bare tags and pair heads without formatting the whole pair for a normal tag key.
% -spec xa_air_v_has_tag_p(list(), string()) -> boolean().
xa_air_v_has_tag_p(Items, Key) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            It = al_car(Items),
            case al_truthy(case (is_list(It) andalso It =/= []) of
                true ->
                    case (al_str(al_car(It)) =:= Key) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (al_truthy(string_eq_at(Key, 0, "(")) orelse al_truthy(string_eq_at(Key, 0, "'"))) of
                                true ->
                                    (al_str(It) =:= Key);
                                false -> nil
                            end
                    end;
                false -> (al_str(It) =:= Key)
            end) of
                true -> true;
                false -> xa_air_v_has_tag_p(al_cdr(Items), Key)
            end
    end.

%% Looks up a (key val) pair in an attribute or fact list, returning (t . val) or nil.
% -spec xa_air_v_get_tag_val(list(), string()) -> any().
xa_air_v_get_tag_val(Items, Key) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false ->
            It = al_car(Items),
            Tail = case (is_list(It) andalso It =/= []) of
                true -> al_cdr(It);
                false -> nil
            end,
            case ((is_list(Tail) andalso Tail =/= []) andalso (al_str(al_car(It)) =:= Key)) of
                true -> al_cons(true, al_car(Tail));
                false -> xa_air_v_get_tag_val(al_cdr(Items), Key)
            end
    end.

%% Counts how many (key ...) pair entries in a list match a given tag name.
% -spec xa_air_v_count_tag(list(), string(), integer()) -> integer().
xa_air_v_count_tag(Items, Key, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            It = al_car(Items),
            case ((is_list(It) andalso It =/= []) andalso (al_str(al_car(It)) =:= Key)) of
                true -> xa_air_v_count_tag(al_cdr(Items), Key, al_wrap((Acc + 1)));
                false -> xa_air_v_count_tag(al_cdr(Items), Key, Acc)
            end
    end.

%% Tests whether an attribute list contains a given attribute key.
% -spec xa_air_v_has_attr_p(list(), string()) -> boolean().
xa_air_v_has_attr_p(Attrs, Key) ->
    xa_air_v_has_tag_p(Attrs, Key).

%% Retrieves the value associated with a key in an attribute list as (t . val) or nil.
% -spec xa_air_v_get_attr(list(), string()) -> any().
xa_air_v_get_attr(Attrs, Key) ->
    xa_air_v_get_tag_val(Attrs, Key).

%% Tests whether a refinement fact list contains a given fact name.
% -spec xa_air_v_has_fact_p(list(), string()) -> boolean().
xa_air_v_has_fact_p(Facts, Fname) ->
    xa_air_v_has_tag_p(Facts, Fname).

%% Retrieves the payload of a structured refinement fact as (t . val) or nil.
% -spec xa_air_v_get_fact(list(), string()) -> any().
xa_air_v_get_fact(Facts, Fname) ->
    xa_air_v_get_tag_val(Facts, Fname).

%% Removes a key from a map-backed verifier set, treating nil as the empty set.
xa_air_v_set_del(K, M) ->
    case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> maps:remove(K, M)
    end.

%% Removes all block parameter SSA names from a map set (killing block-entry definitions).
xa_air_v_set_del_params(Params, M) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> M;
        false -> xa_air_v_set_del_params(al_cdr(Params), xa_air_v_set_del(xa_air_v_param_name(al_car(Params)), M))
    end.

%% Removes all instruction destination SSA names from a map set (killing instruction definitions).
xa_air_v_set_del_dsts(Dsts, M) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> M;
        false -> xa_air_v_set_del_dsts(al_cdr(Dsts), xa_air_v_set_del(xa_air_v_dst_name(al_car(Dsts)), M))
    end.

%% Computes the union of two map-backed verifier sets with first-map values winning: one native unsorted `map-merge`
%% (m2 overwritten by m1), avoiding a redundant pre-merge subset allocation.
xa_air_v_set_union(M1, M2, OrderedKeys) ->
    case ((M1 =:= nil orelse M1 =:= []) orelse (al_len(M1) =:= 0)) of
        true -> case (M2 =:= nil orelse M2 =:= []) of
            true -> #{};
            false -> M2
        end;
        false -> case ((M2 =:= nil orelse M2 =:= []) orelse (al_len(M2) =:= 0) orelse (M1 =:= M2)) of
            true -> M1;
            false -> map_merge(M2, M1)
        end
    end.

%% True when every key of the non-empty map `m1` is a key of the map `m2` (one native unsorted merge).
xa_air_v_set_keys_sub_p(M1, M2) ->
    ((M1 =:= M2) orelse (al_len(map_merge(M2, M1)) =:= al_len(M2))).

%% Retains keys present in both maps while keeping values from the first map.
xa_air_v_set_inter_loop(Keys, M1, M2, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            K = al_car(Keys),
            H1 = xa_sb_get(K, M1),
            case ((not (H1 =:= nil orelse H1 =:= [])) andalso al_truthy(xa_sb_has_p(K, M2))) of
                true -> xa_air_v_set_inter_loop(al_cdr(Keys), M1, M2, xa_sb_put(K, al_cdr(H1), Acc));
                false -> xa_air_v_set_inter_loop(al_cdr(Keys), M1, M2, Acc)
            end
    end.

%% Computes the intersection of two map-backed verifier sets (values from the first map): `m1` itself when its keys
%% all lie in `m2`, else a scan of the smaller map's keys.
xa_air_v_set_inter(M1, M2, OrderedKeys) ->
    case ((M1 =:= nil orelse M1 =:= []) orelse (al_len(M1) =:= 0)) of
        true -> #{};
        false -> case ((M2 =:= nil orelse M2 =:= []) orelse (al_len(M2) =:= 0)) of
            true -> #{};
            false -> case (al_len(M1) =< al_len(M2)) of
                true -> case al_truthy(xa_air_v_set_keys_sub_p(M1, M2)) of
                    true -> M1;
                    false -> xa_air_v_set_inter_loop(maps:keys(M1), M1, M2, #{})
                end;
                false -> xa_air_v_set_inter_loop(maps:keys(M2), M1, M2, #{})
            end
        end
    end.

%% Tests set equality between two map-backed sets via cardinality and key containment.
xa_air_v_set_eq_p(M1, M2, OrderedKeys) ->
    N1 = case (M1 =:= nil orelse M1 =:= []) of
        true -> 0;
        false -> al_len(M1)
    end,
    N2 = case (M2 =:= nil orelse M2 =:= []) of
        true -> 0;
        false -> al_len(M2)
    end,
    case (not (N1 =:= N2)) of
        true -> nil;
        false -> case (N1 =:= 0) of
            true -> true;
            false -> xa_air_v_set_keys_sub_p(M1, M2)
        end
    end.

%% True when `new`, the xa-air-v-set-union of the set `old` (nil for empty) with another set, has more members than
%% `old`: a union contains `old`, so equal sizes mean equal sets and no key scan is needed.
xa_air_v_set_grew_p(Old, New) ->
    (not (case (Old =:= nil orelse Old =:= []) of
    true -> 0;
    false -> al_len(Old)
end =:= case (New =:= nil orelse New =:= []) of
    true -> 0;
    false -> al_len(New)
end)).

%% Pushes a block ID onto a dataflow worklist if not already queued, updating the membership map.
xa_air_v_wl_push(B, Wl, InWl) ->
    case (not al_truthy(xa_sb_has_p(B, InWl))) of
        true -> al_cons(al_cons(B, Wl), xa_sb_put(B, true, InWl));
        false -> al_cons(Wl, InWl)
    end.

%% Enqueues a list of block IDs onto a deduplicated dataflow worklist.
xa_air_v_wl_push_list(Bs, Wl, InWl) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(Wl, InWl);
        false ->
            P = xa_air_v_wl_push(al_car(Bs), Wl, InWl),
            xa_air_v_wl_push_list(al_cdr(Bs), al_car(P), al_cdr(P))
    end.

%% Initializes a deduplicated dataflow worklist and membership map from an ordered block list.
xa_air_v_wl_init_loop(Bs, Wl, InWl) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(lists:reverse(Wl), InWl);
        false ->
            B = al_car(Bs),
            case (not al_truthy(xa_sb_has_p(B, InWl))) of
                true -> xa_air_v_wl_init_loop(al_cdr(Bs), al_cons(B, Wl), xa_sb_put(B, true, InWl));
                false -> xa_air_v_wl_init_loop(al_cdr(Bs), Wl, InWl)
            end
    end.

%% Records unique SSA destination names of an instruction into a seen-set and ordered list.
xa_air_v_collect_all_vars_dsts(Dsts, Seen, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            case (not al_truthy(xa_sb_has_p(Nm, Seen))) of
                true -> xa_air_v_collect_all_vars_dsts(al_cdr(Dsts), xa_sb_put(Nm, true, Seen), al_cons(Nm, Acc));
                false -> xa_air_v_collect_all_vars_dsts(al_cdr(Dsts), Seen, Acc)
            end
    end.

%% Records unique SSA parameter names into a seen-set and ordered list.
xa_air_v_collect_all_vars_params(Params, Seen, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Nm = xa_air_v_param_name(al_car(Params)),
            case (not al_truthy(xa_sb_has_p(Nm, Seen))) of
                true -> xa_air_v_collect_all_vars_params(al_cdr(Params), xa_sb_put(Nm, true, Seen), al_cons(Nm, Acc));
                false -> xa_air_v_collect_all_vars_params(al_cdr(Params), Seen, Acc)
            end
    end.

%% Collects unique SSA variable names defined across a block's instruction array.
xa_air_v_collect_all_vars_insts(Insts, I, N, Seen, Acc) ->
    case (I >= N) of
        true -> al_cons(Seen, Acc);
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Res = xa_air_v_collect_all_vars_dsts(xa_air_inst_dsts(Inst), Seen, Acc),
            xa_air_v_collect_all_vars_insts(Insts, al_wrap((I + 1)), N, al_car(Res), al_cdr(Res))
    end.

%% Collects all SSA variable names defined across every block when valord is not pre-populated.
xa_air_v_collect_all_vars_blks(Blocks, B, Nb, Seen, Acc) ->
    case (B >= Nb) of
        true -> lists:reverse(Acc);
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            R1 = xa_air_v_collect_all_vars_params(xa_air_blk_params(Blk), Seen, Acc),
            Insts = xa_air_blk_insts(Blk),
            R2 = xa_air_v_collect_all_vars_insts(Insts, 0, xa_air_v_ninsts(Insts), al_car(R1), al_cdr(R1)),
            xa_air_v_collect_all_vars_blks(Blocks, al_wrap((B + 1)), Nb, al_car(R2), al_cdr(R2))
    end.

%% Returns the function's canonical SSA variable order, scanning blocks if valord is absent.
xa_air_v_ordered_vars(Fn) ->
    Vo = xa_air_fn_valord(Fn),
    case (not (Vo =:= nil orelse Vo =:= [])) of
        true -> Vo;
        false ->
            Blocks = xa_air_fn_blocks(Fn),
            xa_air_v_collect_all_vars_blks(Blocks, 0, xa_air_v_nblks(Blocks), nil, nil)
    end.

%% Looks up an SSA variable's metadata tuple (vid ty facts blk idx op) in valtbl (nil when absent or without a table).
xa_air_v_val_entry(Vname, Valtbl) ->
    case (Valtbl =:= nil orelse Valtbl =:= []) of
        true -> nil;
        false -> maps:get(Vname, Valtbl, nil)
    end.

%% Looks up an SSA variable's declared AIR type from valtbl; nth already handles an absent entry.
xa_air_v_val_type(Vname, Valtbl) ->
    al_nth(1, case (Valtbl =:= nil orelse Valtbl =:= []) of
    true -> nil;
    false -> maps:get(Vname, Valtbl, nil)
end).

%% Looks up an SSA variable's declared refinement facts from valtbl.
xa_air_v_val_facts(Vname, Valtbl) ->
    al_nth(2, case (Valtbl =:= nil orelse Valtbl =:= []) of
    true -> nil;
    false -> maps:get(Vname, Valtbl, nil)
end).

%% Infers an operand's AIR type from valtbl for SSA vars or from immediate literal tags.
xa_air_v_op_type(Op, Valtbl) ->
    Tag = xa_air_v_op_tag(Op),
    case (Tag =:= var) of
        true -> xa_air_v_val_type(xa_air_v_op_arg1(Op), Valtbl);
        false -> case (Tag =:= 'imm-i') of
            true -> "i64";
            false -> case (Tag =:= 'imm-f') of
                true -> "f64";
                false -> case (Tag =:= 'imm-nil') of
                    true -> "val";
                    false -> case (Tag =:= 'imm-t') of
                        true -> "val";
                        false -> case (Tag =:= 'imm-sym') of
                            true -> "val";
                            false -> case (Tag =:= 'imm-str') of
                                true -> "val";
                                false -> case (Tag =:= 'imm-data') of
                                    true -> "val";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tests whether a non-nil AIR type equals a given scalar type name.
xa_air_v_type_is_p(Ty, Name) ->
    ((not (Ty =:= nil orelse Ty =:= [])) andalso (al_str(Ty) =:= Name)).

%% Checks whether a static data kind represents a tagged heap `val` constant.
xa_air_v_data_kind_val_p(Kind) ->
    ((Kind =:= "string") orelse
        (Kind =:= "bytes") orelse
        (Kind =:= "symbol") orelse
        (Kind =:= "bigint") orelse
        (Kind =:= "u8-vec") orelse
        (Kind =:= "i32-vec") orelse
        (Kind =:= "i64-vec") orelse
        (Kind =:= "pair") orelse
        (Kind =:= "vec") orelse
        (Kind =:= "map")).

%% Checks whether an operand evaluates to a tagged `val`, resolving `imm-data` via the module data-kind map.
xa_air_v_op_is_val_p(Op, Valtbl, DataMap) ->
    case (xa_air_v_op_tag(Op) =:= 'imm-data') of
        true ->
            Kind = xa_sb_get_val(xa_air_v_op_arg1(Op), DataMap),
            xa_air_v_data_kind_val_p(Kind);
        false -> xa_air_v_type_is_p(xa_air_v_op_type(Op, Valtbl), "val")
    end.

%% Tests whether a type is one of the unboxed raw integer types (i8, i16, i32, i64).
xa_air_v_raw_int_type_p(Ty) ->
    S = case is_list(Ty) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_str(Ty);
            false -> ""
        end
    end,
    ((S =:= "i64") orelse (S =:= "i32") orelse (S =:= "i16") orelse (S =:= "i8")).

%% Tests whether a type is an unboxed scalar float type (f32 or f64).
xa_air_v_float_type_p(Ty) ->
    S = case is_list(Ty) of
        true -> Ty;
        false -> case is_atom(Ty) of
            true -> al_str(Ty);
            false -> ""
        end
    end,
    ((S =:= "f64") orelse (S =:= "f32")).

%% Tests whether a type is a structured (vec elem lanes) SIMD vector type.
xa_air_v_vec_type_p(Ty) ->
    ((is_list(Ty) andalso Ty =/= []) andalso
        (al_car(Ty) =:= vec) andalso
        al_pairp(al_cdr(Ty)) andalso
        al_pairp(al_cdr(al_cdr(Ty)))).

%% Identifies the signed-dot and FP16 conversion ops that use the W13-D operand shape checks.
% -spec xa_air_v_typing_w13_op_p(any()) -> boolean().
xa_air_v_typing_w13_op_p(Opstr) ->
    ((Opstr =:= "v.sdot") orelse
        (Opstr =:= "v.f16.widen") orelse
        (Opstr =:= "v.f16.narrow") orelse
        (Opstr =:= "l.f16.widen") orelse
        (Opstr =:= "l.f16.narrow")).

%% True when `ty` is exactly the vector type `(vec EL N)`.
% -spec xa_air_v_vec_shape_p(any(), string(), integer()) -> boolean().
xa_air_v_vec_shape_p(Ty, El, N) ->
    case al_truthy(xa_air_v_vec_type_p(Ty)) of
        true ->
            ((al_str(al_nth(1, Ty)) =:= El) andalso (al_nth(2, Ty) =:= N));
        false -> nil
    end.

%% Operand and result types of the W13-D ops (Section 8.1): `v.sdot` into `(vec i32 4)` from i16x8 or i8x16 pairs,
%% the f16 widen/narrow lane forms between `(vec i16 8)` and `(vec f32 4)`, and the scalar `i64` <-> `f32` forms.
xa_air_v_check_inst_typing_w13(Inst, Valtbl, FnName, BlkName, Errs) ->
    Opstr = al_str(xa_air_inst_op(Inst)),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    D0ty = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> xa_air_v_param_type(al_car(Dsts));
        false -> nil
    end,
    Nargs = xa_list_len(Args),
    T0 = case (Nargs >= 1) of
        true -> xa_air_v_op_type(al_nth(0, Args), Valtbl);
        false -> nil
    end,
    T1 = case (Nargs >= 2) of
        true -> xa_air_v_op_type(al_nth(1, Args), Valtbl);
        false -> nil
    end,
    T2 = case (Nargs >= 3) of
        true -> xa_air_v_op_type(al_nth(2, Args), Valtbl);
        false -> nil
    end,
    Ok = case (Opstr =:= "v.sdot") of
        true -> case (Nargs =:= 3) of
            true ->
                case al_truthy(xa_air_v_vec_shape_p(D0ty, "i32", 4)) of
                    true ->
                        case al_truthy(xa_air_v_vec_shape_p(T0, "i32", 4)) of
                            true ->
                                case case al_truthy(xa_air_v_vec_shape_p(T1, "i16", 8)) of
                                    true ->
                                        xa_air_v_vec_shape_p(T2, "i16", 8);
                                    false -> nil
                                end of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case al_truthy(xa_air_v_vec_shape_p(T1, "i8", 16)) of
                                            true ->
                                                xa_air_v_vec_shape_p(T2, "i8", 16);
                                            false -> nil
                                        end
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        false -> case (Opstr =:= "v.f16.widen") of
            true -> H = al_nth(1, Args),
            case (Nargs =:= 2) of
                true ->
                    case al_truthy(xa_air_v_vec_shape_p(D0ty, "f32", 4)) of
                        true ->
                            case al_truthy(xa_air_v_vec_shape_p(T0, "i16", 8)) of
                                true ->
                                    ((xa_air_v_op_tag(H) =:= 'imm-i') andalso
                                        ((xa_air_v_op_arg1(H) =:= 0) orelse (xa_air_v_op_arg1(H) =:= 1)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Opstr =:= "v.f16.narrow") of
                true -> case (Nargs =:= 2) of
                    true ->
                        case al_truthy(xa_air_v_vec_shape_p(D0ty, "i16", 8)) of
                            true ->
                                case al_truthy(xa_air_v_vec_shape_p(T0, "f32", 4)) of
                                    true ->
                                        xa_air_v_vec_shape_p(T1, "f32", 4);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Opstr =:= "l.f16.widen") of
                    true -> case (Nargs =:= 1) of
                        true ->
                            case al_truthy(xa_air_v_type_is_p(D0ty, "f32")) of
                                true ->
                                    xa_air_v_type_is_p(T0, "i64");
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case (Nargs =:= 1) of
                        true ->
                            case al_truthy(xa_air_v_type_is_p(D0ty, "i64")) of
                                true ->
                                    xa_air_v_type_is_p(T0, "f32");
                                false -> nil
                            end;
                        false -> nil
                    end
                end
            end
        end
    end,
    case al_truthy(Ok) of
        true -> Errs;
        false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, (Opstr ++ " has invalid operand or result types"))
    end.

%% Whether a `v.extract` sub-vector result is 4, 8 or 16 bytes (the part sizes both backends move as one unit).
xa_air_v_extract_part_bytes_ok_p(Vty) ->
    Ety = al_str(al_nth(1, Vty)),
    Eb = case ((Ety =:= "i8") orelse (Ety =:= "u8")) of
        true -> 1;
        false -> case (Ety =:= "i16") of
            true -> 2;
            false -> case ((Ety =:= "i32") orelse (Ety =:= "f32")) of
                true -> 4;
                false -> 8
            end
        end
    end,
    Nb = (Eb * al_nth(2, Vty)),
    ((Nb == 4) orelse (Nb == 8) orelse (Nb == 16)).

%% Tests whether a type belongs to the FP/SIMD register class (scalar float or vector).
xa_air_v_fp_type_p(Ty) ->
    case xa_air_v_float_type_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_vec_type_p(Ty)
    end.

%% Enforces the ABI limit of at most 8 GPR-class and 8 FP-class multi-value returns.
xa_air_v_check_mv_counts(Gcnt, Fcnt, Ctx, FnName, BlkName, Src, Errs) ->
    E1 = case (Gcnt > 8) of
        true ->
            xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                xa_cat4(Ctx, " exceeds max 8 GPR-class return values (got ", al_str(Gcnt), ")")
            );
        false -> Errs
    end,
    case (Fcnt > 8) of
        true ->
            xa_air_v_push_err(
                E1,
                FnName,
                BlkName,
                Src,
                xa_cat4(Ctx, " exceeds max 8 FP-class return values (got ", al_str(Fcnt), ")")
            );
        false -> E1
    end.

%% Tallies GPR-class vs. FP-class return slots across a function's return type signature.
xa_air_v_count_mv_types(Tys, Gcnt, Fcnt) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> al_cons(Gcnt, Fcnt);
        false -> case al_truthy(xa_air_v_fp_type_p(al_car(Tys))) of
            true -> xa_air_v_count_mv_types(al_cdr(Tys), Gcnt, al_wrap((Fcnt + 1)));
            false -> xa_air_v_count_mv_types(al_cdr(Tys), al_wrap((Gcnt + 1)), Fcnt)
        end
    end.

%% Tallies GPR-class vs. FP-class return slots across the operands of a ret terminator.
xa_air_v_count_mv_ops(Ops, Valtbl, Gcnt, Fcnt) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Gcnt, Fcnt);
        false ->
            Ty = xa_air_v_op_type(al_car(Ops), Valtbl),
            case al_truthy(xa_air_v_fp_type_p(Ty)) of
                true -> xa_air_v_count_mv_ops(al_cdr(Ops), Valtbl, Gcnt, al_wrap((Fcnt + 1)));
                false -> xa_air_v_count_mv_ops(al_cdr(Ops), Valtbl, al_wrap((Gcnt + 1)), Fcnt)
            end
    end.

%% Tallies GPR-class vs. FP-class return slots across the destinations of a multi-value call.
xa_air_v_count_mv_dsts(Dsts, Gcnt, Fcnt) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> al_cons(Gcnt, Fcnt);
        false ->
            Ty = xa_air_v_param_type(al_car(Dsts)),
            case al_truthy(xa_air_v_fp_type_p(Ty)) of
                true -> xa_air_v_count_mv_dsts(al_cdr(Dsts), Gcnt, al_wrap((Fcnt + 1)));
                false -> xa_air_v_count_mv_dsts(al_cdr(Dsts), al_wrap((Gcnt + 1)), Fcnt)
            end
    end.

%% Counts overflow qwords spilled into TC extra-args beyond 6 GPR and 8 XMM parameter registers.
xa_air_v_extra_qwords_params(Params, Gidx, Fidx, Eidx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Eidx;
        false ->
            Ty = xa_air_v_param_type(al_car(Params)),
            case al_truthy(xa_air_v_vec_type_p(Ty)) of
                true -> case (Fidx < 8) of
                    true -> xa_air_v_extra_qwords_params(al_cdr(Params), Gidx, al_wrap((Fidx + 1)), Eidx);
                    false -> xa_air_v_extra_qwords_params(al_cdr(Params), Gidx, al_wrap((Fidx + 1)), al_wrap((Eidx + 2)))
                end;
                false -> case al_truthy(xa_air_v_float_type_p(Ty)) of
                    true -> case (Fidx < 8) of
                        true -> xa_air_v_extra_qwords_params(al_cdr(Params), Gidx, al_wrap((Fidx + 1)), Eidx);
                        false -> xa_air_v_extra_qwords_params(al_cdr(Params), Gidx, al_wrap((Fidx + 1)), al_wrap((Eidx + 1)))
                    end;
                    false -> case (Gidx < 6) of
                        true -> xa_air_v_extra_qwords_params(al_cdr(Params), al_wrap((Gidx + 1)), Fidx, Eidx);
                        false -> xa_air_v_extra_qwords_params(al_cdr(Params), al_wrap((Gidx + 1)), Fidx, al_wrap((Eidx + 1)))
                    end
                end
            end
    end.

%% Counts overflow qwords needed in TC extra-args for a call site's argument operands.
xa_air_v_extra_qwords_ops(Ops, Valtbl, Gidx, Fidx, Eidx) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Eidx;
        false ->
            Ty = xa_air_v_op_type(al_car(Ops), Valtbl),
            case al_truthy(xa_air_v_vec_type_p(Ty)) of
                true -> case (Fidx < 8) of
                    true -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, Gidx, al_wrap((Fidx + 1)), Eidx);
                    false -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, Gidx, al_wrap((Fidx + 1)), al_wrap((Eidx + 2)))
                end;
                false -> case al_truthy(xa_air_v_float_type_p(Ty)) of
                    true -> case (Fidx < 8) of
                        true -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, Gidx, al_wrap((Fidx + 1)), Eidx);
                        false -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, Gidx, al_wrap((Fidx + 1)), al_wrap((Eidx + 1)))
                    end;
                    false -> case (Gidx < 6) of
                        true -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, al_wrap((Gidx + 1)), Fidx, Eidx);
                        false -> xa_air_v_extra_qwords_ops(al_cdr(Ops), Valtbl, al_wrap((Gidx + 1)), Fidx, al_wrap((Eidx + 1)))
                    end
                end
            end
    end.

%% Verifies that overflow call arguments fit within the 1024-qword TC extra-args buffer.
xa_air_v_check_extra_args(Eidx, Ctx, FnName, BlkName, Src, Errs) ->
    case (Eidx > 1024) of
        true ->
            xa_air_v_push_err(
                Errs,
                FnName,
                BlkName,
                Src,
                (Ctx ++ ": Too many call arguments (max 1030; extra-args exceeds 1024 qwords)")
            );
        false -> Errs
    end.

%% Extracts all referenced SSA variable names from operands, descending into blk-ref and sw-arm args.
xa_air_v_collect_vars_wl(Wl, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(Wl),
            Rem = al_cdr(Wl),
            Tag = xa_air_v_op_tag(Op),
            case (Tag =:= var) of
                true -> xa_air_v_collect_vars_wl(Rem, al_cons(xa_air_v_op_arg1(Op), Acc));
                false -> case (Tag =:= 'blk-ref') of
                    true -> xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(Op), Rem), Acc);
                    false -> case (Tag =:= 'sw-arm') of
                        true -> Bref = xa_air_v_op_arg2(Op),
                        case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                            true -> xa_air_v_collect_vars_wl(xa_append_fast(xa_air_v_op_arg2(Bref), Rem), Acc);
                            false -> xa_air_v_collect_vars_wl(Rem, Acc)
                        end;
                        false -> xa_air_v_collect_vars_wl(Rem, Acc)
                    end
                end
            end
    end.

%% Returns all SSA variable names read by an instruction's operands.
xa_air_v_inst_vars(Inst) ->
    xa_air_v_collect_vars_wl(xa_air_inst_args(Inst), nil).

%% Returns all SSA variable names read by a block terminator's operands and branch arguments.
xa_air_v_term_vars(Term) ->
    xa_air_v_collect_vars_wl(xa_air_term_args(Term), nil).

%% Extracts the flags bitmask (field 5) from an xa-air-op-info descriptor.
xa_air_v_op_flags(Info) ->
    case (is_list(Info) andalso Info =/= []) of
        true ->
            T5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Info))))),
            case (is_list(T5) andalso T5 =/= []) of
                true -> al_car(T5);
                false -> 0
            end;
        false -> 0
    end.

%% Extracts the default effect bitmask (field 4) from an xa-air-op-info descriptor.
xa_air_v_op_eff(Info) ->
    case (is_list(Info) andalso Info =/= []) of
        true ->
            T4 = al_cdr(al_cdr(al_cdr(al_cdr(Info)))),
            case (is_list(T4) andalso T4 =/= []) of
                true -> al_car(T4);
                false -> 0
            end;
        false -> 0
    end.

%% Extracts an optional extra capability tag (field 6) from an op descriptor if present.
xa_air_v_op_extra_cap(Info) ->
    case (is_list(Info) andalso Info =/= []) of
        true ->
            T5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Info))))),
            case ((is_list(T5) andalso T5 =/= []) andalso al_pairp(al_cdr(T5))) of
                true -> al_car(al_cdr(T5));
                false -> nil
            end;
        false -> nil
    end.

%% Extracts the target function or runtime symbol name from the leading argument of a call op.
xa_air_v_callee_name(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false ->
            A0 = al_car(Args),
            Tag = xa_air_v_op_tag(A0),
            case ((Tag =:= 'imm-sym') orelse (Tag =:= 'imm-str')) of
                true -> al_str(xa_air_v_op_arg1(A0));
                false -> case is_list(A0) of
                    true -> A0;
                    false -> case is_atom(A0) of
                        true -> al_str(A0);
                        false -> nil
                    end
                end
            end
    end.

%% Tests whether an opcode is a direct function call or tailcall (call, call.u, tailcall, tailcall.u).
xa_air_v_call_op_p(Opstr) ->
    ((Opstr =:= "call") orelse
        (Opstr =:= "call.u") orelse
        (Opstr =:= "tailcall") orelse
        (Opstr =:= "tailcall.u")).

%% Module function an op charges at its effective mask: a direct call's callee, or the module function an h.clo.new
%% packs (xa-air-v-clo-local) other than a (dyn Trait) thunk (whose packing charges nothing); nil for anything else.
xa_air_v_eff_dep(Opstr, Args, FnMap) ->
    Clo = (Opstr =:= "h.clo.new"),
    Cn = case (al_truthy(Clo) orelse al_truthy(xa_air_v_call_op_p(Opstr))) of
        true -> xa_air_v_callee_name(Args);
        false -> nil
    end,
    case (is_list(Cn) andalso
        (not (al_truthy(Clo) andalso al_truthy(xa_air_v_dyn_thunk_p(Cn)))) andalso
        (not al_null(case al_truthy(Clo) of
            true -> xa_air_v_clo_local(Cn, FnMap);
            false -> xa_sb_get_val(Cn, FnMap)
        end))) of
        true -> Cn;
        false -> nil
    end.

%% True for an h.clo.new target name that never denotes a module function: a `__xa_b_*` builtin alias, which every
%% backend resolves to the builtin's closure first, or an `__acr_b_*` ACR builtin closure, which the ACR backends' label
%% map (xa-acr-all-bclo-fn-lbls) binds over any module function of that name.
xa_air_v_clo_builtin_name_p(Name) ->
    case string_eq_at(Name, 0, "__xa_b_") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            string_eq_at(Name, 0, "__acr_b_")
    end.

%% Module function record an h.clo.new of `name` packs, resolved as the backends' closure labels are: nil for a builtin
%% closure name (xa-air-v-clo-builtin-name-p), even when a module function has that name.
xa_air_v_clo_local(Name, FnMap) ->
    case (is_list(Name) andalso (not al_truthy(xa_air_v_clo_builtin_name_p(Name)))) of
        true -> xa_sb_get_val(Name, FnMap);
        false -> nil
    end.

%% Compiler-validated sibling signature `(arity rets caps)` an h.clo.new of `name` packs when it names neither a module
%% function nor a builtin closure, or nil.
xa_air_v_clo_ext(Name, FnMap) ->
    case (is_list(Name) andalso
        (not al_truthy(xa_air_v_clo_builtin_name_p(Name))) andalso
        al_null(xa_sb_get_val(Name, FnMap))) of
        true -> xa_sb_get_val(Name, xa_sb_get_val('xa-verify-extern-sigs', FnMap));
        false -> nil
    end.

%% True when `nm` is a compiler-generated `(dyn Trait)` vtable thunk (`__xat_dyn_*`): user source cannot name it,
%% and packing a dyn value does not charge the thunk's capabilities (each dyn method call charges its own effects).
xa_air_v_dyn_thunk_p(Nm) ->
    (is_list(Nm) andalso (al_len(Nm) > 10) andalso (al_sub(Nm, 0, 10) =:= "__xat_dyn_")).

%% True for a capability mask, a fixnum in 0..1023.
xa_air_v_cap_mask_p(M) ->
    (is_number(M) andalso (M >= 0) andalso (M =< 1023)).

%% Declared caps of the module function an h.clo.new charges at its effective mask (xa-air-v-eff-dep): the lowering
%% copies them onto the op's (cap ...) / (caps ...) attrs, so those attrs may name them too; 0 for any other op.
xa_air_v_clo_decl_mask(Opstr, Args, FnMap) ->
    Dep = case (Opstr =:= "h.clo.new") of
        true -> xa_air_v_eff_dep(Opstr, Args, FnMap);
        false -> nil
    end,
    D = case (Dep =:= nil orelse Dep =:= []) of
        true -> nil;
        false -> xa_air_fn_caps(xa_sb_get_val(Dep, FnMap))
    end,
    case al_truthy(xa_air_v_cap_mask_p(D)) of
        true -> D;
        false -> 0
    end.

%% Capabilities an op's (cap ...) / (caps ...) attrs may name: the function's own, plus, once the module's effective
%% masks are attached to `fn-map`, the declared caps of the module function an h.clo.new packs (xa-air-v-clo-decl-mask).
%% Unknown names and bits beyond both still fail, and the target's effective mask is charged separately.
xa_air_v_attr_allowed(Opstr, Args, FnCaps, FnMap) ->
    case ((Opstr =:= "h.clo.new") andalso
        al_truthy(xa_air_v_cap_mask_p(FnCaps)) andalso
        (not al_null(xa_sb_get_val('xa-verify-eff-caps', FnMap)))) of
        true -> (FnCaps bor xa_air_v_clo_decl_mask(Opstr, Args, FnMap));
        false -> FnCaps
    end.

%% Bits of the mask `req` that `allowed` does not grant (fs-rw also granting fs-ro, as xa-air-cap-allowed-p reads it).
xa_air_v_cap_minus(Req, Allowed) ->
    al_wrap((Req - (Req band case ((Allowed band 4) =:= 0) of
    true -> Allowed;
    false -> (Allowed bor 2)
end))).

%% The function map a module's functions are verified against, with an unprivileged module's effective capability masks
%% (xa-air-v-eff-caps-map) attached; every module-level verifier entry builds it this way, so they agree.
xa_air_v_attach_eff_caps(Funcs, FnMap, PrivP) ->
    case al_truthy(PrivP) of
        true -> FnMap;
        false -> al_put(FnMap, 'xa-verify-eff-caps', xa_air_v_eff_caps_map(Funcs, FnMap))
    end.

%% Mask a capability requirement charges (nil, a mask, a name or a list of them) OR'ed onto `acc`.
xa_air_v_req_mask(Req, Acc) ->
    case (Req =:= nil orelse Req =:= []) of
        true -> Acc;
        false -> case (is_list(Req) andalso Req =/= []) of
            true -> xa_air_v_req_mask(al_cdr(Req), (Acc bor xa_air_v_cap_atom_mask(al_car(Req))));
            false -> (Acc bor xa_air_v_cap_atom_mask(Req))
        end
    end.

%% Mask one capability (a mask or a name) charges; an unknown name or a nested list, which the verifier's own check
%% rejects, charges all 10 bits.
xa_air_v_cap_atom_mask(R) ->
    case is_number(R) of
        true -> R;
        false -> case (is_list(R) andalso R =/= []) of
            true -> 1023;
            false -> B = xa_air_cap_bit(al_str(R)),
            case (B =:= 0) of
                true -> 1023;
                false -> B
            end
        end
    end.

%% Mask of the (cap ...) / (caps ...) attrs of an op, as the AIR verifier checks them, OR'ed onto `acc`.
xa_air_v_attrs_req_mask(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> Acc;
        false ->
            A = al_car(Attrs),
            xa_air_v_attrs_req_mask(
                al_cdr(Attrs),
                case (not (is_list(A) andalso A =/= [])) of
                    true -> Acc;
                    false -> case ((al_str(al_car(A)) =:= "cap") andalso al_pairp(al_cdr(A))) of
                        true -> xa_air_v_req_mask(al_nth(1, A), Acc);
                        false -> case (al_str(al_car(A)) =:= "caps") of
                            true -> xa_air_v_req_mask(al_cdr(A), Acc);
                            false -> Acc
                        end
                    end
                end
            )
    end.

%% Seed map of xa-air-v-eff-fp: the name of each `(name own . deps)` summary of `ss` to its own mask (OR'ed when a
%% name repeats).
xa_air_v_eff_seed(Ss, Em) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> Em;
        false ->
            S = al_car(Ss),
            xa_air_v_eff_seed(
                al_cdr(Ss),
                al_put(Em, al_car(S), (case maps:is_key(al_car(S), Em) of
                    true -> maps:get(al_car(S), Em, nil);
                    false -> 0
                end bor al_nth(1, S)))
            )
    end.

%% Least fixpoint of the capability summaries `ss` from the seed `em`: each mask grows by its dependencies' masks until a
%% sweep changes none (masks only grow, so it ends); an unknown dependency charges all 10 bits.
xa_air_v_eff_fp(Ss, Em) ->
    R = xa_air_v_eff_sweep(Ss, Em, nil),
    case al_truthy(al_cdr(R)) of
        true -> xa_air_v_eff_fp(Ss, al_car(R));
        false -> al_car(R)
    end.

%% One sweep of xa-air-v-eff-fp over `ss`, returning `(em . changed)`.
xa_air_v_eff_sweep(Ss, Em, Chg) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> al_cons(Em, Chg);
        false ->
            S = al_car(Ss),
            Old = maps:get(al_car(S), Em, nil),
            New = xa_air_v_eff_deps_or(al_cdr(al_cdr(S)), Em, Old),
            case (New =:= Old) of
                true -> xa_air_v_eff_sweep(al_cdr(Ss), Em, Chg);
                false -> xa_air_v_eff_sweep(al_cdr(Ss), al_put(Em, al_car(S), New), true)
            end
    end.

%% `acc` OR'ed with the masks in `em` of the names `deps`.
xa_air_v_eff_deps_or(Deps, Em, Acc) ->
    case (Deps =:= nil orelse Deps =:= []) of
        true -> Acc;
        false ->
            xa_air_v_eff_deps_or(
                al_cdr(Deps),
                Em,
                (Acc bor case maps:is_key(al_car(Deps), Em) of
                    true -> maps:get(al_car(Deps), Em, nil);
                    false -> 1023
                end)
            )
    end.

%% `(name own . deps)` summaries of `funcs` onto `acc`: own is the body's charges plus the declared !dyn, or the declared
%% caps alone (every bit when not a mask) for a body with a direct call out of the module.
xa_air_v_eff_summs(Funcs, FnMap, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Funcs),
            D = xa_air_fn_caps(F),
            Bs = xa_air_fn_blocks(F),
            S = case is_number(D) of
                true -> xa_air_v_eff_blks(Bs, 0, xa_air_v_nblks(Bs), FnMap, [(D band 256)]);
                false -> unk
            end,
            xa_air_v_eff_summs(
                al_cdr(Funcs),
                FnMap,
                al_cons(al_cons(xa_air_fn_name(F), case (S =:= unk) of
                    true ->
                        [
                            case is_number(D) of
                                true -> D;
                                false -> 1023
                            end
                        ];
                    false -> S
                end), Acc)
            )
    end.

%% Effective capability masks (name -> mask) of `funcs`, the least fixpoint the frontend's transitive inference
%% (xa-fncap-fp-loop) computes: calling or packing a function that declares more than it uses needs only what it uses.
xa_air_v_eff_caps_map(Funcs, FnMap) ->
    Ss = xa_air_v_eff_summs(Funcs, FnMap, nil),
    xa_air_v_eff_fp(Ss, xa_air_v_eff_seed(Ss, #{})).

%% Capability mask a call or closure of module function `name` (record `f`) needs: its effective mask when the module's
%% xa-air-v-eff-caps-map is attached to `fn-map`, else its declared caps.
xa_air_v_fn_eff_caps(Name, F, FnMap) ->
    Em = xa_sb_get_val('xa-verify-eff-caps', FnMap),
    M = case ((not (Em =:= nil orelse Em =:= [])) andalso maps:is_key(Name, Em)) of
        true -> maps:get(Name, Em, nil);
        false -> nil
    end,
    case is_number(M) of
        true -> M;
        false -> xa_air_fn_caps(F)
    end.

%% Tests whether an instruction opcode is any non-tail call (call, call.u, call.clo, call.rt, call.ext, call.ext.raw, h.mv.call).
xa_air_v_any_call_op_p(Opstr) ->
    ((Opstr =:= "call") orelse
        (Opstr =:= "call.u") orelse
        (Opstr =:= "call.clo") orelse
        (Opstr =:= "call.rt") orelse
        (Opstr =:= "call.ext") orelse
        (Opstr =:= "call.ext.raw") orelse
        (Opstr =:= "h.mv.call")).

%% Tests whether a terminator opcode is any tailcall variant.
xa_air_v_tailcall_op_p(Opstr) ->
    ((Opstr =:= "tailcall") orelse
        (Opstr =:= "tailcall.u") orelse
        (Opstr =:= "tailcall.clo") orelse
        (Opstr =:= "tailcall.rt")).

%% Extracts and ORs numeric (eff ...)/(effects ...) override masks from an instruction's attributes.
xa_air_v_attr_eff_mask(Attrs, Acc, FoundP) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> al_cons(FoundP, Acc);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso
                ((al_str(al_car(A)) =:= "eff") orelse (al_str(al_car(A)) =:= "effects")) andalso
                al_pairp(al_cdr(A))) of
                true ->
                    V = al_nth(1, A),
                    case is_number(V) of
                        true -> xa_air_v_attr_eff_mask(al_cdr(Attrs), (Acc bor V), true);
                        false -> xa_air_v_attr_eff_mask(al_cdr(Attrs), Acc, FoundP)
                    end;
                false -> xa_air_v_attr_eff_mask(al_cdr(Attrs), Acc, FoundP)
            end
    end.

%% Shares the safepoint rules with callers that have already decoded the opcode flags.
xa_air_v_safepoint_op_p(Inst, Opstr, Flags, FnMap, PrivP) ->
    case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
        true -> Cname = xa_air_v_callee_name(xa_air_inst_args(Inst)),
        Callee = case (Cname =:= nil orelse Cname =:= []) of
            true -> nil;
            false -> xa_sb_get_val(Cname, FnMap)
        end,
        case (Callee =:= nil orelse Callee =:= []) of
            true -> true;
            false ->
                Ceff = xa_air_fn_effects(Callee),
                case (not (Ceff =:= nil orelse Ceff =:= [])) of
                    true ->
                        case (not ((Ceff band 28) =:= 0)) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_v_has_attr_p(xa_air_inst_attrs(Inst), "safepoint")
                        end;
                    false -> nil
                end
        end;
        false -> case ((Opstr =:= "call.clo") orelse (Opstr =:= "h.mv.call")) of
            true -> true;
            false -> case (Opstr =:= "call.ext") of
                true -> true;
                false -> case (Opstr =:= "call.ext.raw") of
                    true -> nil;
                    false -> case (Opstr =:= "call.rt") of
                        true -> case (PrivP =:= nil orelse PrivP =:= []) of
                            true -> true;
                            false ->
                                Attrs = xa_air_inst_attrs(Inst),
                                Ng = xa_air_v_get_attr(Attrs, "nogc"),
                                (not ((not (Ng =:= nil orelse Ng =:= [])) andalso
    (not al_null(al_cdr(Ng))) andalso
    ((al_cdr(xa_air_v_attr_eff_mask(Attrs, 0, nil)) band 28) =:= 0) andalso
    al_null(xa_air_v_has_attr_p(Attrs, "safepoint"))))
                        end;
                        false -> case ((Opstr =:= "l.alloc") orelse (Opstr =:= "l.alloc.fill")) of
                            true -> true;
                            false -> ((not ((Flags band 65) =:= 0)) orelse (Opstr =:= "h.arena.exit"))
                        end
                    end
                end
            end
        end
    end.

%% Determines whether an instruction can trigger GC, honoring callee effects and privileged nogc attrs.
xa_air_v_is_safepoint_p(Inst, FnMap, PrivP) ->
    Op = xa_air_inst_op(Inst),
    xa_air_v_safepoint_op_p(Inst, al_str(Op), xa_air_v_op_flags(xa_air_op_info(Op)), FnMap, PrivP).

%% Determines whether the opcode or its attributes consume a unique operand in place.
xa_air_v_consuming_op_p(Opstr, Flags, Attrs) ->
    case (not ((Flags band 2) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Opstr =:= "h.vec.set.reuse") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Opstr =:= "h.map.put.reuse") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Opstr =:= "h.rev.reuse") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (not (Attrs =:= nil orelse Attrs =:= [])) of
                                        true ->
                                            begin
                                                Rattr = xa_air_v_get_attr(Attrs, "reuse"),
                                                case ((not (Rattr =:= nil orelse Rattr =:= [])) andalso (not al_null(al_cdr(Rattr)))) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case xa_air_v_in_list_p("reuse", Attrs) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                xa_air_v_in_list_p(reuse, Attrs)
                                                        end
                                                end
                                            end;
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Determines whether an instruction consumes a unique operand in place (reuse flag, op, or attr).
xa_air_v_is_consuming_p(Inst) ->
    Op = xa_air_inst_op(Inst),
    xa_air_v_consuming_op_p(al_str(Op), xa_air_v_op_flags(xa_air_op_info(Op)), xa_air_inst_attrs(Inst)).

%% For an SSA value defined by h.refine, returns (parent-var . refined-fact) for refinement-chain walks.
xa_air_v_refine_info(Vname, Valtbl, Blocks) ->
    Ve = xa_air_v_val_entry(Vname, Valtbl),
    case (Ve =:= nil orelse Ve =:= []) of
        true -> nil;
        false ->
            DefOp = al_str(al_nth(5, Ve)),
            DefBlk = al_nth(3, Ve),
            DefIdx = al_nth(4, Ve),
            case ((DefOp =:= "h.refine") andalso (DefBlk >= 0) andalso (DefIdx >= 0)) of
                true ->
                    Blk = xa_air_v_blk_at(Blocks, DefBlk),
                    Inst = xa_air_v_inst_at(xa_air_blk_insts(Blk), DefIdx),
                    Args = xa_air_inst_args(Inst),
                    POp = case (is_list(Args) andalso Args =/= []) of
                        true -> al_car(Args);
                        false -> nil
                    end,
                    FOp = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> al_nth(1, Args);
                        false -> nil
                    end,
                    Pname = case (xa_air_v_op_tag(POp) =:= var) of
                        true -> xa_air_v_op_arg1(POp);
                        false -> nil
                    end,
                    Rfact = case (xa_air_v_op_tag(FOp) =:= 'imm-fact') of
                        true -> xa_air_v_op_arg1(FOp);
                        false -> nil
                    end,
                    al_cons(Pname, Rfact);
                false -> nil
            end
    end.

%% Walks an SSA value's h.refine chain (up to 64 steps, cycle-guarded) to fetch a structured fact by key.
xa_air_v_chain_get_fact_loop(Vname, Key, Valtbl, Blocks, Visited, Steps) ->
    case ((Vname =:= nil orelse Vname =:= []) orelse
        (Steps >= 64) orelse
        al_truthy(xa_sb_has_p(Vname, Visited))) of
        true -> nil;
        false ->
            Vf = xa_air_v_val_facts(Vname, Valtbl),
            H0 = xa_air_v_get_fact(Vf, Key),
            case (not (H0 =:= nil orelse H0 =:= [])) of
                true -> H0;
                false ->
                    Ri = xa_air_v_refine_info(Vname, Valtbl, Blocks),
                    case (Ri =:= nil orelse Ri =:= []) of
                        true -> nil;
                        false ->
                            Rf = al_cdr(Ri),
                            H1 = case (Rf =:= nil orelse Rf =:= []) of
                                true -> nil;
                                false -> xa_air_v_get_fact([Rf], Key)
                            end,
                            case (not (H1 =:= nil orelse H1 =:= [])) of
                                true -> H1;
                                false ->
                                    xa_air_v_chain_get_fact_loop(
                                        al_car(Ri),
                                        Key,
                                        Valtbl,
                                        Blocks,
                                        xa_sb_put(Vname, true, Visited),
                                        al_wrap((Steps + 1))
                                    )
                            end
                    end
            end
    end.

%% Walks an SSA value's h.refine chain to test whether a named refinement fact holds on it or an ancestor.
xa_air_v_chain_has_fact_loop(Vname, Key, Valtbl, Blocks, Visited, Steps) ->
    case ((Vname =:= nil orelse Vname =:= []) orelse
        (Steps >= 64) orelse
        al_truthy(xa_sb_has_p(Vname, Visited))) of
        true -> nil;
        false ->
            Vf = xa_air_v_val_facts(Vname, Valtbl),
            case al_truthy(xa_air_v_has_fact_p(Vf, Key)) of
                true -> true;
                false ->
                    Ri = xa_air_v_refine_info(Vname, Valtbl, Blocks),
                    case (Ri =:= nil orelse Ri =:= []) of
                        true -> nil;
                        false ->
                            Rf = al_cdr(Ri),
                            case ((not (Rf =:= nil orelse Rf =:= [])) andalso al_truthy(xa_air_v_has_fact_p([Rf], Key))) of
                                true -> true;
                                false ->
                                    xa_air_v_chain_has_fact_loop(
                                        al_car(Ri),
                                        Key,
                                        Valtbl,
                                        Blocks,
                                        xa_sb_put(Vname, true, Visited),
                                        al_wrap((Steps + 1))
                                    )
                            end
                    end
            end
    end.

%% Follows h.refine parents to test whether an SSA value originates from h.const or static imm-data.
xa_air_v_val_const_origin_loop(Vname, Valtbl, Blocks, Visited, Steps) ->
    case ((Vname =:= nil orelse Vname =:= []) orelse
        (Steps >= 64) orelse
        al_truthy(xa_sb_has_p(Vname, Visited))) of
        true -> nil;
        false ->
            Ve = xa_air_v_val_entry(Vname, Valtbl),
            case (Ve =:= nil orelse Ve =:= []) of
                true -> nil;
                false ->
                    DefOp = al_str(al_nth(5, Ve)),
                    case ((DefOp =:= "h.const") orelse (DefOp =:= "imm-data")) of
                        true -> true;
                        false -> case (DefOp =:= "h.refine") of
                            true -> Ri = xa_air_v_refine_info(Vname, Valtbl, Blocks),
                            case (Ri =:= nil orelse Ri =:= []) of
                                true -> nil;
                                false ->
                                    xa_air_v_val_const_origin_loop(
                                        al_car(Ri),
                                        Valtbl,
                                        Blocks,
                                        xa_sb_put(Vname, true, Visited),
                                        al_wrap((Steps + 1))
                                    )
                            end;
                            false -> nil
                        end
                    end
            end
    end.

%% Checks whether an SSA value is guaranteed immutable via an immutable fact or constant/static-data origin.
xa_air_v_val_immutable_p(Vname, Valtbl, Blocks) ->
    case xa_air_v_chain_has_fact_loop(Vname, "immutable", Valtbl, Blocks, #{}, 0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_v_val_const_origin_loop(Vname, Valtbl, Blocks, #{}, 0)
    end.

%% Walks h.refine links back to the underlying root SSA value for aliasing and ownership tracking.
xa_air_v_refine_root(Vname, Valtbl, Blocks, Visited, Steps) ->
    case ((Vname =:= nil orelse Vname =:= []) orelse
        (Steps >= 64) orelse
        al_truthy(xa_sb_has_p(Vname, Visited))) of
        true -> Vname;
        false ->
            Ri = xa_air_v_refine_info(Vname, Valtbl, Blocks),
            case ((Ri =:= nil orelse Ri =:= []) orelse al_null(al_car(Ri))) of
                true -> Vname;
                false ->
                    xa_air_v_refine_root(
                        al_car(Ri),
                        Valtbl,
                        Blocks,
                        xa_sb_put(Vname, true, Visited),
                        al_wrap((Steps + 1))
                    )
            end
    end.

%% Tests whether an instruction's operand list contains any static imm-data reference.
xa_air_v_has_imm_data_arg_p(Args) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case (xa_air_v_op_tag(al_car(Args)) =:= 'imm-data') of
            true -> true;
            false -> xa_air_v_has_imm_data_arg_p(al_cdr(Args))
        end
    end.

%% `(kind x k dst)` for `dst = l.shl|l.shr x k` with an i64 var x and dst and a constant count 1..63 (kind 'shl or
%% 'shr), else nil: one half of the 64-bit rotate idiom `xa-air-rotl-match` recognizes. The count is compared with
%% generic `>=`/`<=` because an `imm-i` past the fixnum range (a BigInt such as 2^62) is a valid i64 immediate.
xa_air_rot_half(Ins, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case (((Op =:= "l.shl") orelse (Op =:= "l.shr")) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_param_type(al_car(Ds)), "i64")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_op_type(al_car(Args), Valtbl), "i64")) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
        is_number(xa_air_v_op_arg1(al_nth(1, Args))) andalso
        (xa_air_v_op_arg1(al_nth(1, Args)) >= 1) andalso
        (xa_air_v_op_arg1(al_nth(1, Args)) =< 63)) of
        true ->
            [
                case (Op =:= "l.shl") of
                    true -> shl;
                    false -> shr
                end,
                xa_air_v_op_arg1(al_car(Args)),
                xa_air_v_op_arg1(al_nth(1, Args)),
                xa_air_v_dst_name(al_car(Ds))
            ];
        false -> nil
    end.

%% Destination of `d = l.or|l.xor|l.add a b` (either operand order, i64 d), else nil. The two rotate halves have
%% disjoint bits, so all three combine ops give the same word.
xa_air_rot_comb(Ins, A, B) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Ds = xa_air_inst_dsts(Ins),
    case (((Op =:= "l.or") orelse (Op =:= "l.xor") orelse (Op =:= "l.add")) andalso
        (is_list(Ds) andalso Ds =/= []) andalso
        al_null(al_cdr(Ds)) andalso
        al_truthy(xa_air_type_eq_p(xa_air_v_param_type(al_car(Ds)), "i64")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= var) andalso
        (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
        (((xa_air_v_op_arg1(al_car(Args)) =:= A) andalso (xa_air_v_op_arg1(al_nth(1, Args)) =:= B)) orelse
            ((xa_air_v_op_arg1(al_car(Args)) =:= B) andalso (xa_air_v_op_arg1(al_nth(1, Args)) =:= A)))) of
        true -> xa_air_v_dst_name(al_car(Ds));
        false -> nil
    end.

%% The 64-bit rotate idiom in the three adjacent instructions at index i: `a = l.shl x k` and `b = l.shr x (64 - k)`
%% in either order, then `d = l.or|l.xor|l.add a b`. Returns `(x k d a b)` (d = rotl(x, k) = rotr(x, 64 - k)) or
%% nil; a backend may emit one rotate for the three only after proving a and b have no other use.
xa_air_rotl_match(Insts, I, N, Valtbl) ->
    case (al_wrap((I + 3)) > N) of
        true -> nil;
        false ->
            H0 = xa_air_rot_half(xa_air_v_inst_at(Insts, I), Valtbl),
            H1 = case (H0 =:= nil orelse H0 =:= []) of
                true -> nil;
                false -> xa_air_rot_half(xa_air_v_inst_at(Insts, al_wrap((I + 1))), Valtbl)
            end,
            case ((H1 =:= nil orelse H1 =:= []) orelse
                (al_car(H0) =:= al_car(H1)) orelse
                (not (al_nth(1, H0) =:= al_nth(1, H1))) orelse
                (not (al_wrap((al_nth(2, H0) + al_nth(2, H1))) =:= 64))) of
                true -> nil;
                false ->
                    D = xa_air_rot_comb(xa_air_v_inst_at(Insts, al_wrap((I + 2))), al_nth(3, H0), al_nth(3, H1)),
                    case (D =:= nil orelse D =:= []) of
                        true -> nil;
                        false ->
                            [
                                al_nth(1, H0),
                                al_nth(2, case (al_car(H0) =:= shl) of
                                    true -> H0;
                                    false -> H1
                                end),
                                D,
                                al_nth(3, H0),
                                al_nth(3, H1)
                            ]
                    end
            end
    end.

%% Extracts outgoing CFG edges (target-bid arg-ops nil) from a terminator's blk-ref and sw-arm arguments.
xa_air_v_term_edges_loop(Args, Blkidx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            Tag = xa_air_v_op_tag(A),
            case (Tag =:= 'blk-ref') of
                true -> Bid = xa_sb_get_val(xa_air_v_op_arg1(A), Blkidx),
                case (Bid =:= nil orelse Bid =:= []) of
                    true -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, Acc);
                    false -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, al_cons([Bid, xa_air_v_op_arg2(A), nil], Acc))
                end;
                false -> case (Tag =:= 'sw-arm') of
                    true -> Bref = xa_air_v_op_arg2(A),
                    case (xa_air_v_op_tag(Bref) =:= 'blk-ref') of
                        true ->
                            Bid_1 = xa_sb_get_val(xa_air_v_op_arg1(Bref), Blkidx),
                            case (Bid_1 =:= nil orelse Bid_1 =:= []) of
                                true -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, Acc);
                                false -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, al_cons([Bid_1, xa_air_v_op_arg2(Bref), nil], Acc))
                            end;
                        false -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, Acc)
                    end;
                    false -> xa_air_v_term_edges_loop(al_cdr(Args), Blkidx, Acc)
                end
            end
    end.

%% Extracts exception handler CFG edges (target-bid arg-ops t) from h.catch.enter arguments.
xa_air_v_inst_handler_edges_args(Args, Blkidx, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Acc;
        false ->
            A = al_car(Args),
            case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true ->
                    Bid = xa_sb_get_val(xa_air_v_op_arg1(A), Blkidx),
                    case (Bid =:= nil orelse Bid =:= []) of
                        true -> xa_air_v_inst_handler_edges_args(al_cdr(Args), Blkidx, Acc);
                        false ->
                            xa_air_v_inst_handler_edges_args(
                                al_cdr(Args),
                                Blkidx,
                                al_cons([Bid, xa_air_v_op_arg2(A), true], Acc)
                            )
                    end;
                false -> xa_air_v_inst_handler_edges_args(al_cdr(Args), Blkidx, Acc)
            end
    end.

%% Scans for the sole catch-enter opcode, collecting handler CFG edges and target IDs.
xa_air_v_catch_edges_insts(Insts, I, N, Blkidx, Acc, TargetsM) ->
    case (I >= N) of
        true -> al_cons(lists:reverse(Acc), TargetsM);
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Inst),
            case (case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end =:= "h.catch.enter") of
                true ->
                    Hes = xa_air_v_inst_handler_edges_args(xa_air_inst_args(Inst), Blkidx, nil),
                    Ntm = case (is_list(Hes) andalso Hes =/= []) of
                        true -> xa_sb_put(al_car(al_car(Hes)), true, TargetsM);
                        false -> TargetsM
                    end,
                    xa_air_v_catch_edges_insts(Insts, al_wrap((I + 1)), N, Blkidx, xa_rev_prepend(Hes, Acc), Ntm);
                false -> xa_air_v_catch_edges_insts(Insts, al_wrap((I + 1)), N, Blkidx, Acc, TargetsM)
            end
    end.

%% Projects an edge list to unique successors in first-seen order, without a map for ordinary branches.
xa_air_v_edges_to_succs(Edges, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> xa_air_v_dedup_ints(lists:reverse(Acc));
        false -> case ((Acc =:= nil orelse Acc =:= []) andalso al_null(al_cdr(Edges))) of
            true -> [al_car(al_car(Edges))];
            false -> case ((Acc =:= nil orelse Acc =:= []) andalso al_null(al_cdr(al_cdr(Edges)))) of
                true -> First = al_car(al_car(Edges)),
                Second = al_car(al_car(al_cdr(Edges))),
                case (First =:= Second) of
                    true -> [First];
                    false -> [First, Second]
                end;
                false -> xa_air_v_edges_to_succs(al_cdr(Edges), al_cons(al_car(al_car(Edges)), Acc))
            end
        end
    end.

%% Records a source block as a predecessor of each target block in the CFG predecessor map.
xa_air_v_add_preds(FromB, Tos, PredsMap) ->
    case (Tos =:= nil orelse Tos =:= []) of
        true -> PredsMap;
        false ->
            ToB = al_car(Tos),
            Cur = xa_sb_get_val(ToB, PredsMap),
            xa_air_v_add_preds(FromB, al_cdr(Tos), xa_sb_put(ToB, al_cons(FromB, Cur), PredsMap))
    end.

%% Records outgoing edges (from-b arg-ops handler-p) into each target block's incoming-edge list.
xa_air_v_add_in_edges(FromB, Edges, InEdgesMap) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> InEdgesMap;
        false ->
            Ed = al_car(Edges),
            ToB = al_car(Ed),
            ArgOps = al_nth(1, Ed),
            HandlerP = al_nth(2, Ed),
            Cur = xa_sb_get_val(ToB, InEdgesMap),
            xa_air_v_add_in_edges(
                FromB,
                al_cdr(Edges),
                xa_sb_put(ToB, al_cons([FromB, ArgOps, HandlerP], Cur), InEdgesMap)
            )
    end.

%% Reverses accumulated predecessor or incoming-edge lists across all blocks to restore block order.
xa_air_v_rev_map_lists(B, Nb, M) ->
    case (B >= Nb) of
        true -> M;
        false ->
            Xs = xa_sb_get_val(B, M),
            case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
                true -> xa_air_v_rev_map_lists(al_wrap((B + 1)), Nb, M);
                false -> xa_air_v_rev_map_lists(al_wrap((B + 1)), Nb, xa_sb_put(B, lists:reverse(Xs), M))
            end
    end.

%% Builds the full CFG representation (edges, succs, preds, in-edges, handler-targets) across all blocks.
%% A fresh build can prepend from the last block down; incremental callers retain the original accumulation order.
xa_air_v_build_cfg_loop(Blocks, B, Nb, Blkidx, EdgesM, SuccsM, PredsM, InEdgesM, HtargetsM) ->
    case ((B =:= 0) andalso
        is_map(EdgesM) andalso
        is_map(SuccsM) andalso
        is_map(PredsM) andalso
        is_map(InEdgesM) andalso
        is_map(HtargetsM) andalso
        (al_len(EdgesM) =:= 0) andalso
        (al_len(SuccsM) =:= 0) andalso
        (al_len(PredsM) =:= 0) andalso
        (al_len(InEdgesM) =:= 0) andalso
        (al_len(HtargetsM) =:= 0)) of
        true ->
            xa_air_v_build_cfg_desc(
                Blocks,
                al_wrap((Nb - 1)),
                Blkidx,
                EdgesM,
                SuccsM,
                PredsM,
                InEdgesM,
                HtargetsM,
                true
            );
        false -> xa_air_v_build_cfg_opts(Blocks, B, Nb, Blkidx, EdgesM, SuccsM, PredsM, InEdgesM, HtargetsM, true)
    end.

%% Build fresh predecessor and incoming-edge tables directly in canonical order. Reverse just a source's
%% edges when it has more than one: duplicate-target switch arms and handler edges must keep their order.
% local
xa_air_v_build_cfg_desc(Blocks, B, Blkidx, EdgesM, SuccsM, PredsM, InEdgesM, HtargetsM, CatchP) ->
    case (B < 0) of
        true -> [EdgesM, SuccsM, PredsM, InEdgesM, HtargetsM];
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Tedges = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_v_term_edges_loop(xa_air_term_args(Term), Blkidx, nil)
            end,
            Cres = case al_truthy(CatchP) of
                true ->
                    Insts = xa_air_blk_insts(Blk),
                    xa_air_v_catch_edges_insts(Insts, 0, xa_air_v_ninsts(Insts), Blkidx, nil, HtargetsM);
                false -> nil
            end,
            Alledges = case (Cres =:= nil orelse Cres =:= []) of
                true -> Tedges;
                false -> xa_append_fast(Tedges, al_car(Cres))
            end,
            Succs = xa_air_v_edges_to_succs(Alledges, nil),
            Incoming = case ((is_list(Alledges) andalso Alledges =/= []) andalso al_pairp(al_cdr(Alledges))) of
                true -> lists:reverse(Alledges);
                false -> Alledges
            end,
            xa_air_v_build_cfg_desc(
                Blocks,
                al_wrap((B - 1)),
                Blkidx,
                xa_sb_put(B, Alledges, EdgesM),
                xa_sb_put(B, Succs, SuccsM),
                xa_air_v_add_preds(B, Succs, PredsM),
                xa_air_v_add_in_edges(B, Incoming, InEdgesM),
                case (Cres =:= nil orelse Cres =:= []) of
                    true -> HtargetsM;
                    false -> al_cdr(Cres)
                end,
                CatchP
            )
    end.

%% Shares the CFG construction path while eliding the catch-edge rescan for a known catch-free function.
xa_air_v_build_cfg_opts(Blocks, B, Nb, Blkidx, EdgesM, SuccsM, PredsM, InEdgesM, HtargetsM, CatchP) ->
    case (B >= Nb) of
        true ->
            [
                EdgesM,
                SuccsM,
                xa_air_v_rev_map_lists(0, Nb, PredsM),
                xa_air_v_rev_map_lists(0, Nb, InEdgesM),
                HtargetsM
            ];
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Term = xa_air_blk_term(Blk),
            Tedges = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_v_term_edges_loop(xa_air_term_args(Term), Blkidx, nil)
            end,
            Cres = case al_truthy(CatchP) of
                true ->
                    Insts = xa_air_blk_insts(Blk),
                    xa_air_v_catch_edges_insts(Insts, 0, xa_air_v_ninsts(Insts), Blkidx, nil, HtargetsM);
                false -> nil
            end,
            Alledges = case (Cres =:= nil orelse Cres =:= []) of
                true -> Tedges;
                false -> xa_append_fast(Tedges, al_car(Cres))
            end,
            Succs = xa_air_v_edges_to_succs(Alledges, nil),
            xa_air_v_build_cfg_opts(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                xa_sb_put(B, Alledges, EdgesM),
                xa_sb_put(B, Succs, SuccsM),
                xa_air_v_add_preds(B, Succs, PredsM),
                xa_air_v_add_in_edges(B, Alledges, InEdgesM),
                case (Cres =:= nil orelse Cres =:= []) of
                    true -> HtargetsM;
                    false -> al_cdr(Cres)
                end,
                CatchP
            )
    end.

%% Iterative DFS computing reverse postorder (RPO) over reachable CFG blocks from the entry block.
xa_air_v_dfs_rpo_loop(Stk, Visited, Post, SuccsM) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Post;
        false ->
            Top = al_car(Stk),
            xa_air_v_dfs_rpo_cursor(al_car(Top), al_cdr(Top), al_cdr(Stk), Visited, Post, SuccsM)
    end.

%% Keep the current DFS frame in arguments. Only descent saves a frame; already-visited edges
%% advance their cursor without allocating, preserving the original successor and RPO order.
% local
xa_air_v_dfs_rpo_cursor(B, RemS, Parents, Visited, Post, SuccsM) ->
    case (RemS =:= nil orelse RemS =:= []) of
        true ->
            Next = al_cons(B, Post),
            case (Parents =:= nil orelse Parents =:= []) of
                true -> Next;
                false ->
                    Top = al_car(Parents),
                    xa_air_v_dfs_rpo_cursor(al_car(Top), al_cdr(Top), al_cdr(Parents), Visited, Next, SuccsM)
            end;
        false ->
            S = al_car(RemS),
            Rest = al_cdr(RemS),
            case al_truthy(xa_sb_has_p(S, Visited)) of
                true -> xa_air_v_dfs_rpo_cursor(B, Rest, Parents, Visited, Post, SuccsM);
                false ->
                    xa_air_v_dfs_rpo_cursor(
                        S,
                        xa_sb_get_val(S, SuccsM),
                        al_cons(al_cons(B, Rest), Parents),
                        xa_sb_put(S, true, Visited),
                        Post,
                        SuccsM
                    )
            end
    end.

%% Maps each reachable block ID to its 0-based RPO index for Cooper-Harvey-Kennedy dominator computation.
xa_air_v_build_rpo_num(Rpo, Idx, M) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> M;
        false -> xa_air_v_build_rpo_num(al_cdr(Rpo), al_wrap((Idx + 1)), xa_sb_put(al_car(Rpo), Idx, M))
    end.

%% Walks a dominator-tree finger upward along idom links until its RPO index is at or before the target.
xa_air_v_chk_up(F, Target, Idom, RpoNum) ->
    Rf = xa_sb_get_val(F, RpoNum),
    Rt = xa_sb_get_val(Target, RpoNum),
    case (Rf > Rt) of
        true -> xa_air_v_chk_up(xa_sb_get_val(F, Idom), Target, Idom, RpoNum);
        false -> F
    end.

%% Computes the nearest common dominator of two blocks using the Cooper-Harvey-Kennedy two-finger algorithm.
xa_air_v_chk_intersect(B1, B2, Idom, RpoNum) ->
    case (B1 =:= B2) of
        true -> B1;
        false ->
            F1 = xa_air_v_chk_up(B1, B2, Idom, RpoNum),
            F2 = xa_air_v_chk_up(B2, F1, Idom, RpoNum),
            xa_air_v_chk_intersect(F1, F2, Idom, RpoNum)
    end.

%% Finds the first predecessor of a block that already has a computed idom entry.
xa_air_v_chk_first_pred(Preds, Idom) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> nil;
        false -> case (not al_truthy(xa_sb_has_p(al_car(Preds), Idom))) of
            true -> xa_air_v_chk_first_pred(al_cdr(Preds), Idom);
            false -> al_cons(al_car(Preds), al_cdr(Preds))
        end
    end.

%% Intersects all processed predecessors' dominator chains to compute a block's new immediate dominator.
xa_air_v_chk_merge_preds(Preds, CurIdom, Idom, RpoNum) ->
    case (Preds =:= nil orelse Preds =:= []) of
        true -> CurIdom;
        false ->
            P = al_car(Preds),
            case (not al_truthy(xa_sb_has_p(P, Idom))) of
                true -> xa_air_v_chk_merge_preds(al_cdr(Preds), CurIdom, Idom, RpoNum);
                false ->
                    xa_air_v_chk_merge_preds(
                        al_cdr(Preds),
                        xa_air_v_chk_intersect(P, CurIdom, Idom, RpoNum),
                        Idom,
                        RpoNum
                    )
            end
    end.

%% Runs one iterative Cooper-Harvey-Kennedy pass over RPO blocks, returning updated idom map and changed flag.
xa_air_v_chk_pass(Rpo, PredsM, Idom, RpoNum, Changed) ->
    case (Rpo =:= nil orelse Rpo =:= []) of
        true -> al_cons(Idom, Changed);
        false ->
            B = al_car(Rpo),
            case (B =:= 0) of
                true -> xa_air_v_chk_pass(al_cdr(Rpo), PredsM, Idom, RpoNum, Changed);
                false ->
                    Ps = xa_sb_get_val(B, PredsM),
                    Fp = xa_air_v_chk_first_pred(Ps, Idom),
                    case (Fp =:= nil orelse Fp =:= []) of
                        true -> xa_air_v_chk_pass(al_cdr(Rpo), PredsM, Idom, RpoNum, Changed);
                        false ->
                            NewId = xa_air_v_chk_merge_preds(al_cdr(Fp), al_car(Fp), Idom, RpoNum),
                            OldId = xa_sb_get_val(B, Idom),
                            case ((OldId =:= nil orelse OldId =:= []) orelse (not (OldId =:= NewId))) of
                                true -> xa_air_v_chk_pass(al_cdr(Rpo), PredsM, xa_sb_put(B, NewId, Idom), RpoNum, true);
                                false -> xa_air_v_chk_pass(al_cdr(Rpo), PredsM, Idom, RpoNum, Changed)
                            end
                    end
            end
    end.

%% Iterates CHK dominator passes until convergence to produce the exact immediate-dominator tree.
xa_air_v_compute_idom_loop(Rpo, PredsM, Idom, RpoNum) ->
    Res = xa_air_v_chk_pass(Rpo, PredsM, Idom, RpoNum, nil),
    case al_null(al_cdr(Res)) of
        true -> al_car(Res);
        false -> xa_air_v_compute_idom_loop(Rpo, PredsM, al_car(Res), RpoNum)
    end.

%% Tests whether block a dominates block b by walking idom links toward the entry block.
xa_air_v_dom_p(A, B, Idom) ->
    case (A =:= B) of
        true -> true;
        false -> case (B =:= 0) of
            true -> nil;
            false -> P = xa_sb_get_val(B, Idom),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false -> case (P =:= B) of
                    true -> nil;
                    false -> xa_air_v_dom_p(A, P, Idom)
                end
            end
        end
    end.

%% Verifies that every SSA variable used at (b, idx) is strictly dominated by its defining site.
xa_air_v_check_var_dom(Vars, B, Idx, ReachableP, Valtbl, Idom, FnName, BlkName, Src, Errs) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Errs;
        false ->
            Vn = al_car(Vars),
            Ve = xa_air_v_val_entry(Vn, Valtbl),
            case (Ve =:= nil orelse Ve =:= []) of
                true -> xa_air_v_check_var_dom(al_cdr(Vars), B, Idx, ReachableP, Valtbl, Idom, FnName, BlkName, Src, Errs);
                false ->
                    DefBlk = al_nth(3, Ve),
                    DefIdx = al_nth(4, Ve),
                    DefOp = al_str(al_nth(5, Ve)),
                    Ok = case (DefBlk =:= B) of
                        true -> ((DefIdx < 0) orelse (DefIdx < Idx) orelse (DefOp =:= "param"));
                        false -> case (ReachableP =:= nil orelse ReachableP =:= []) of
                            true -> true;
                            false -> xa_air_v_dom_p(DefBlk, B, Idom)
                        end
                    end,
                    case al_truthy(Ok) of
                        true -> xa_air_v_check_var_dom(al_cdr(Vars), B, Idx, ReachableP, Valtbl, Idom, FnName, BlkName, Src, Errs);
                        false ->
                            xa_air_v_check_var_dom(
                                al_cdr(Vars),
                                B,
                                Idx,
                                ReachableP,
                                Valtbl,
                                Idom,
                                FnName,
                                BlkName,
                                Src,
                                xa_air_v_push_err(
                                    Errs,
                                    FnName,
                                    BlkName,
                                    Src,
                                    xa_cat5(
                                        "SSA dominance violation: use of ",
                                        al_str(Vn),
                                        " (defined in blk ",
                                        al_str(DefBlk),
                                        xa_cat3(" idx ", al_str(DefIdx), ") not dominated")
                                    )
                                )
                            )
                    end
            end
    end.

%% Checks SSA dominance for all operand uses across a block's instruction sequence.
xa_air_v_check_dom_insts(Insts, I, N, B, ReachableP, Valtbl, Idom, FnName, BlkName, Errs) ->
    case (I >= N) of
        true -> Errs;
        false ->
            Inst = xa_air_v_inst_at(Insts, I),
            Vars = xa_air_v_inst_vars(Inst),
            E1 = xa_air_v_check_var_dom(
                Vars,
                B,
                I,
                ReachableP,
                Valtbl,
                Idom,
                FnName,
                BlkName,
                xa_air_inst_src(Inst),
                Errs
            ),
            xa_air_v_check_dom_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                B,
                ReachableP,
                Valtbl,
                Idom,
                FnName,
                BlkName,
                E1
            )
    end.

%% Checks SSA dominance across all blocks and rejects orphan handler blocks untargeted by reachable h.catch.enter.
xa_air_v_check_dom_blks(Blocks, B, Nb, RpoNum, Valtbl, Idom, HtargetsM, FnName, Errs) ->
    case (B >= Nb) of
        true -> Errs;
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            N = xa_air_v_ninsts(Insts),
            ReachableP = xa_sb_has_p(B, RpoNum),
            IsH = xa_air_v_has_attr_p(xa_air_blk_attrs(Blk), "handler"),
            E0 = case (al_truthy(IsH) andalso
                ((ReachableP =:= nil orelse ReachableP =:= []) orelse
                    (not al_truthy(xa_sb_has_p(B, HtargetsM))))) of
                true ->
                    xa_air_v_push_err(
                        Errs,
                        FnName,
                        Bname,
                        nil,
                        "Orphan handler block not targeted by any reachable h.catch.enter"
                    );
                false -> Errs
            end,
            E1 = xa_air_v_check_dom_insts(Insts, 0, N, B, ReachableP, Valtbl, Idom, FnName, Bname, E0),
            Term = xa_air_blk_term(Blk),
            E2 = case (Term =:= nil orelse Term =:= []) of
                true -> E1;
                false ->
                    xa_air_v_check_var_dom(
                        xa_air_v_term_vars(Term),
                        B,
                        N,
                        ReachableP,
                        Valtbl,
                        Idom,
                        FnName,
                        Bname,
                        xa_air_term_src(Term),
                        E1
                    )
            end,
            xa_air_v_check_dom_blks(Blocks, al_wrap((B + 1)), Nb, RpoNum, Valtbl, Idom, HtargetsM, FnName, E2)
    end.

%% Enforces that edges into a unique block param pass a single-use, non-constant unique variable.
xa_air_v_check_unique_edge_params(ArgOps, Bparams, Idx, Valtbl, Blocks, UsesM, FnName, BlkName, Errs) ->
    case ((ArgOps =:= nil orelse ArgOps =:= []) orelse (Bparams =:= nil orelse Bparams =:= [])) of
        true -> Errs;
        false ->
            Bp = al_car(Bparams),
            Aop = al_car(ArgOps),
            Bfacts = xa_air_v_param_facts(Bp),
            Bname = xa_air_v_param_name(Bp),
            IsU = case xa_air_v_has_fact_p(Bfacts, "unique") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_has_fact_p(xa_air_v_val_facts(Bname, Valtbl), "unique")
            end,
            case (IsU =:= nil orelse IsU =:= []) of
                true -> xa_air_v_check_unique_edge_params(
                    al_cdr(ArgOps),
                    al_cdr(Bparams),
                    al_wrap((Idx + 1)),
                    Valtbl,
                    Blocks,
                    UsesM,
                    FnName,
                    BlkName,
                    Errs
                );
                false -> case ((xa_air_v_op_tag(Aop) =:= var) andalso
                    al_truthy(begin
                        Anm = xa_air_v_op_arg1(Aop),
                        case al_truthy(xa_air_v_has_fact_p(xa_air_v_val_facts(Anm, Valtbl), "unique")) of
                            true ->
                                al_null(xa_air_v_val_const_origin_loop(Anm, Valtbl, Blocks, #{}, 0));
                            false -> nil
                        end
                    end)) of
                    true -> Anm_1 = xa_air_v_op_arg1(Aop),
                    Aroot = xa_air_v_refine_root(Anm_1, Valtbl, Blocks, #{}, 0),
                    Uc = begin
                        U = xa_sb_get_val(Aroot, UsesM),
                        case (U =:= nil orelse U =:= []) of
                            true -> 0;
                            false -> U
                        end
                    end,
                    E1 = case (Uc > 1) of
                        true ->
                            xa_air_v_push_err(
                                Errs,
                                FnName,
                                BlkName,
                                nil,
                                ("Block param " ++ (al_str(Bname) ++ (" carries unique fact but edge arg " ++ (al_str(Anm_1) ++ " has multiple uses"))))
                            );
                        false -> Errs
                    end,
                    xa_air_v_check_unique_edge_params(
                        al_cdr(ArgOps),
                        al_cdr(Bparams),
                        al_wrap((Idx + 1)),
                        Valtbl,
                        Blocks,
                        UsesM,
                        FnName,
                        BlkName,
                        E1
                    );
                    false -> xa_air_v_check_unique_edge_params(
                        al_cdr(ArgOps),
                        al_cdr(Bparams),
                        al_wrap((Idx + 1)),
                        Valtbl,
                        Blocks,
                        UsesM,
                        FnName,
                        BlkName,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            nil,
                            ("Block param " ++ (al_str(Bname) ++ " carries unique fact but edge passes non-unique or constant arg"))
                        )
                    )
                end
            end
    end.

%% Checks all incoming CFG edges to a block against its unique block parameters.
xa_air_v_check_unique_edges_loop(InEdges, Bparams, Valtbl, Blocks, UsesM, FnName, BlkName, Errs) ->
    case (InEdges =:= nil orelse InEdges =:= []) of
        true -> Errs;
        false ->
            Ed = al_car(InEdges),
            xa_air_v_check_unique_edges_loop(
                al_cdr(InEdges),
                Bparams,
                Valtbl,
                Blocks,
                UsesM,
                FnName,
                BlkName,
                xa_air_v_check_unique_edge_params(
                    al_nth(1, Ed),
                    Bparams,
                    0,
                    Valtbl,
                    Blocks,
                    UsesM,
                    FnName,
                    BlkName,
                    Errs
                )
            )
    end.

%% Audits unique block-parameter ownership transfer across all non-entry blocks using root use counts.
xa_air_v_check_unique_blks_uses(Blocks, B, Nb, InEdgesM, Valtbl, UsesM, FnName, Errs) ->
    case (B >= Nb) of
        true -> Errs;
        false ->
            Blk = xa_air_v_blk_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Bparams = xa_air_blk_params(Blk),
            Ies = xa_sb_get_val(B, InEdgesM),
            E1 = case ((B =:= 0) orelse (Ies =:= nil orelse Ies =:= [])) of
                true -> Errs;
                false -> xa_air_v_check_unique_edges_loop(Ies, Bparams, Valtbl, Blocks, UsesM, FnName, Bname, Errs)
            end,
            xa_air_v_check_unique_blks_uses(Blocks, al_wrap((B + 1)), Nb, InEdgesM, Valtbl, UsesM, FnName, E1)
    end.

%% Find the data label recorded for the identical source datum object `src` in bucket `ents`, scanning at most `lim`
%% recent entries to stay linear on pathological identical-content tables, or nil.
xa_air_l_ident_find(Ents, Src, Lim) ->
    case ((Ents =:= nil orelse Ents =:= []) orelse (Lim =< 0)) of
        true -> nil;
        false -> case (al_car(al_car(Ents)) =:= Src) of
            true -> al_cdr(al_car(Ents));
            false -> xa_air_l_ident_find(al_cdr(Ents), Src, al_wrap((Lim - 1)))
        end
    end.

%% Compute a cheap deterministic `datatbl` bucket key for source-identity lookup so distinct literals do not trigger
%% O(n^2) linear scans and large (>128-node) literals avoid megabyte formatting.
xa_air_l_ident_bkey(Kind, Payload) ->
    case (Kind =:= "vec") of
        true -> case al_truthy(xa_air_l_small_sexp_p(Payload, nil, 128)) of
            true -> ("QV:" ++ xa_std_format_sexp(Payload));
            false -> ("QVL:" ++ al_str(al_len(Payload)))
        end;
        false -> case al_truthy(xa_air_l_small_sexp_p(Payload, nil, 128)) of
            true -> ("QP:" ++ xa_std_format_sexp(Payload));
            false -> case is_atom(al_car(Payload)) of
                true -> ("QPL:S:" ++ al_str(al_car(Payload)));
                false -> "QPL:"
            end
        end
    end.

%% Reuse the module data label recorded for the identical source datum object `src` (bucketed by `kind` and compact
%% content or coarse shape, checking the newest 256 entries), or allocate a fresh label preserving per-occurrence identity.
xa_air_l_ident_data(Pfx, Kind, Src, Payload, St) ->
    Tbl = xa_air_l_st_datatbl(St),
    Bkey = xa_air_l_ident_bkey(Kind, Payload),
    Ents = maps:get(Bkey, Tbl, nil),
    Hit = xa_air_l_ident_find(Ents, Src, 256),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Did = xa_air_l_st_dataid(St),
            Lbl = (Pfx ++ al_str(Did)),
            Ntbl = al_put(Tbl, Bkey, al_cons(al_cons(Src, Lbl), Ents)),
            Ndata = al_cons([Lbl, Kind, Payload], xa_air_l_st_datarev(St)),
            St1 = xa_air_l_st_set_data(St, Ntbl, Ndata, al_wrap((Did + 1))),
            al_cons(Lbl, St1)
    end.

%% Classify portable non-allocating FFI runtime helpers shared by x86-64, AArch64, and wasm32 call.rt sites so they
%% omit safepoint flags and avoid forcing counted GC frames.
xa_air_ffi_nogc_p(Nm) ->
    case (Nm =:= "rt_ffi_find_json_special") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Nm =:= "rt_ffi_skip_json_ws") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Nm =:= "rt_ffi_span_eq") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Nm =:= "rt_ffi_memeq") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Nm =:= "rt_ffi_copy_at") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Nm =:= "rt_ffi_memcpy") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Nm =:= "rt_ffi_memset") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Nm =:= "rt_ffi_read_u8") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Nm =:= "rt_ffi_write_u8") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Nm =:= "rt_ffi_read_i64_fx") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Nm =:= "rt_ffi_read_i32") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Nm =:= "rt_ffi_read_u32") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Nm =:= "rt_ffi_write_i32") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Nm =:= "rt_ffi_write_i64") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Nm =:= "rt_ffi_write_f64") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Nm =:= "rt_ffi_write_f32") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Nm =:= "rt_ffi_read_u32_be") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Nm =:= "rt_ffi_write_u32_be") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Nm =:= "rt_ffi_write_u64_be") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Nm =:= "rt_ffi_f64_dot_ptr_u") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Nm =:= "rt_ffi_scan_copy_json_str") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Nm =:= "rt_ffi_parse_i64_to") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Nm =:= "rt_ffi_parse_f64_to") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Nm =:= "rt_ffi_read_leb128_to") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Nm =:= "rt_ffi_read_zigzag_to") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Nm =:= "rt_ffi_read_zigzag_array") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Nm =:= "rt_ffi_write_leb128") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Nm =:= "rt_ffi_write_zigzag") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Nm =:= "rt_ffi_write_zigzag_from") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Nm =:= "rt_ffi_write_zigzag_array") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Nm =:= "rt_ffi_write_bytes") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Nm =:= "rt_ffi_write_i64_dec") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    xa_word_rt_zc_ffi_p(Nm)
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
            end
    end.

%% Returns `(arch nargs ndsts sysreg-dir)` for a known privileged `l.isa` intrinsic kind, or nil when unknown.
xa_air_isa_info(Kind) ->
    case ((Kind =:= "x64-in8") orelse
        (Kind =:= "x64-in16") orelse
        (Kind =:= "x64-in32") orelse
        (Kind =:= "x64-rdmsr")) of
        true -> ["x64", 1, 1, nil];
        false -> case ((Kind =:= "x64-out8") orelse
            (Kind =:= "x64-out16") orelse
            (Kind =:= "x64-out32") orelse
            (Kind =:= "x64-wrmsr")) of
            true -> ["x64", 2, 0, nil];
            false -> case (Kind =:= "x64-cpuid") of
                true -> ["x64", 2, 4, nil];
                false -> case (Kind =:= "x64-rdtsc") of
                    true -> ["x64", 0, 1, nil];
                    false -> case ((Kind =:= "x64-rdrand") orelse (Kind =:= "x64-rdseed")) of
                        true -> ["x64", 0, 2, nil];
                        false -> case (Kind =:= "x64-hlt") of
                            true -> ["x64", 0, 0, nil];
                            false -> case (Kind =:= "a64-mrs") of
                                true -> ["a64", 0, 1, "r"];
                                false -> case (Kind =:= "a64-msr") of
                                    true -> ["a64", 1, 0, "w"];
                                    false -> case ((Kind =:= "a64-rndr") orelse (Kind =:= "a64-rndrrs")) of
                                        true -> ["a64", 0, 2, nil];
                                        false -> case ((Kind =:= "a64-hvc0") orelse (Kind =:= "a64-smc0")) of
                                            true -> ["a64", 4, 4, nil];
                                            false -> case ((Kind =:= "a64-wfi") orelse
                                                (Kind =:= "a64-dsb-sy") orelse
                                                (Kind =:= "a64-dsb-ish") orelse
                                                (Kind =:= "a64-dsb-ishst") orelse
                                                (Kind =:= "a64-isb")) of
                                                true -> ["a64", 0, 0, nil];
                                                false -> case ((Kind =:= "a64-dc-cvac") orelse
                                                    (Kind =:= "a64-dc-civac") orelse
                                                    (Kind =:= "a64-dc-ivac") orelse
                                                    (Kind =:= "a64-ic-ivau")) of
                                                    true -> ["a64", 1, 0, nil];
                                                    false -> nil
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

%% Tail-recursively compares two strings of equal length ASCII case-insensitively.
% local
xa_air_ascii_eq_ci_loop(A, B, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ca = al_at(A, I),
            Cb = al_at(B, I),
            Ua = case ((Ca >= 97) andalso (Ca =< 122)) of
                true -> al_wrap((Ca - 32));
                false -> Ca
            end,
            Ub = case ((Cb >= 97) andalso (Cb =< 122)) of
                true -> al_wrap((Cb - 32));
                false -> Cb
            end,
            case (Ua =:= Ub) of
                true -> xa_air_ascii_eq_ci_loop(A, B, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% True when string `a` equals ASCII uppercase string `b` case-insensitively.
% local
xa_air_ascii_eq_ci(A, B) ->
    case is_list(A) of
        true ->
            case (al_len(A) =:= al_len(B)) of
                true ->
                    xa_air_ascii_eq_ci_loop(A, B, 0, al_len(B));
                false -> nil
            end;
        false -> nil
    end.

%% Returns `(enc15 access)` (`"ro"`, `"wo"`, or `"rw"`) for an allowlisted AArch64 system register, or nil.
xa_air_a64_sysreg_info(Name) ->
    case al_truthy(xa_air_ascii_eq_ci(Name, "CNTVCT_EL0")) of
        true -> [24322, "ro"];
        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "CNTFRQ_EL0")) of
            true -> [24320, "ro"];
            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "CNTV_CTL_EL0")) of
                true -> [24345, "rw"];
                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "CNTV_CVAL_EL0")) of
                    true -> [24346, "rw"];
                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "CNTV_TVAL_EL0")) of
                        true -> [24344, "rw"];
                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "MPIDR_EL1")) of
                            true -> [16389, "ro"];
                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ID_AA64ISAR0_EL1")) of
                                true -> [16432, "ro"];
                                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "RNDR")) of
                                    true -> [22816, "ro"];
                                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "RNDRRS")) of
                                        true -> [22817, "ro"];
                                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_PMR_EL1")) of
                                            true -> [16944, "rw"];
                                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_IAR0_EL1")) of
                                                true -> [17984, "ro"];
                                                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_EOIR0_EL1")) of
                                                    true -> [17985, "wo"];
                                                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_HPPIR0_EL1")) of
                                                        true -> [17986, "ro"];
                                                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_BPR0_EL1")) of
                                                            true -> [17987, "rw"];
                                                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_DIR_EL1")) of
                                                                true -> [18009, "wo"];
                                                                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_RPR_EL1")) of
                                                                    true -> [18011, "ro"];
                                                                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_SGI1R_EL1")) of
                                                                        true -> [18013, "wo"];
                                                                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_ASGI1R_EL1")) of
                                                                            true -> [18014, "wo"];
                                                                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_SGI0R_EL1")) of
                                                                                true -> [18015, "wo"];
                                                                                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_IAR1_EL1")) of
                                                                                    true -> [18016, "ro"];
                                                                                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_EOIR1_EL1")) of
                                                                                        true -> [18017, "wo"];
                                                                                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_HPPIR1_EL1")) of
                                                                                            true -> [18018, "ro"];
                                                                                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_BPR1_EL1")) of
                                                                                                true -> [18019, "rw"];
                                                                                                false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_CTLR_EL1")) of
                                                                                                    true -> [18020, "rw"];
                                                                                                    false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_SRE_EL1")) of
                                                                                                        true -> [18021, "rw"];
                                                                                                        false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_IGRPEN0_EL1")) of
                                                                                                            true -> [18022, "rw"];
                                                                                                            false -> case al_truthy(xa_air_ascii_eq_ci(Name, "ICC_IGRPEN1_EL1")) of
                                                                                                                true -> [18023, "rw"];
                                                                                                                false -> nil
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

%% Checks that every operand in `args` has type `i64` for `l.isa`.
% local
xa_air_v_check_isa_args(Args, Valtbl, FnName, BlkName, Src, Errs) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> Errs;
        false ->
            Ty = xa_air_v_op_type(al_car(Args), Valtbl),
            E1 = case ((not (Ty =:= nil orelse Ty =:= [])) andalso al_truthy(xa_air_v_type_is_p(Ty, "i64"))) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.isa operands must have type i64")
            end,
            xa_air_v_check_isa_args(al_cdr(Args), Valtbl, FnName, BlkName, Src, E1)
    end.

%% Checks that every destination in `dsts` has type `i64` for `l.isa`.
% local
xa_air_v_check_isa_dsts(Dsts, FnName, BlkName, Src, Errs) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Errs;
        false ->
            Ty = xa_air_v_param_type(al_car(Dsts)),
            E1 = case al_truthy(xa_air_v_type_is_p(Ty, "i64")) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.isa destinations must have type i64")
            end,
            xa_air_v_check_isa_dsts(al_cdr(Dsts), FnName, BlkName, Src, E1)
    end.

%% Fail-closed AIR verifier check for privileged `l.isa` instructions (kind, arity, i64 types, and sysreg allowlist).
xa_air_v_check_isa_inst(Inst, Valtbl, FnName, BlkName, Errs) ->
    Attrs = xa_air_inst_attrs(Inst),
    Args = xa_air_inst_args(Inst),
    Dsts = xa_air_inst_dsts(Inst),
    Src = xa_air_inst_src(Inst),
    Ka = xa_air_v_get_attr(Attrs, "isa"),
    Kind = case ((not (Ka =:= nil orelse Ka =:= [])) andalso is_list(al_cdr(Ka))) of
        true -> al_cdr(Ka);
        false -> nil
    end,
    Info = case (Kind =:= nil orelse Kind =:= []) of
        true -> nil;
        false -> xa_air_isa_info(Kind)
    end,
    case (Info =:= nil orelse Info =:= []) of
        true -> xa_air_v_push_err(Errs, FnName, BlkName, Src, "l.isa requires valid (attr isa ...) kind");
        false ->
            Nargs = al_nth(1, Info),
            Ndsts = al_nth(2, Info),
            Sdir = al_nth(3, Info),
            E1 = case (xa_list_len(Args) =:= Nargs) of
                true -> Errs;
                false -> xa_air_v_push_err(Errs, FnName, BlkName, Src, ("l.isa wrong arg count for " ++ Kind))
            end,
            E2 = case (xa_list_len(Dsts) =:= Ndsts) of
                true -> E1;
                false -> xa_air_v_push_err(E1, FnName, BlkName, Src, ("l.isa wrong dst count for " ++ Kind))
            end,
            E3 = xa_air_v_check_isa_args(Args, Valtbl, FnName, BlkName, Src, E2),
            E4 = xa_air_v_check_isa_dsts(Dsts, FnName, BlkName, Src, E3),
            Sa = xa_air_v_get_attr(Attrs, "sysreg"),
            case (Sdir =:= nil orelse Sdir =:= []) of
                true ->
                    case (Sa =:= nil orelse Sa =:= []) of
                        true -> E4;
                        false -> xa_air_v_push_err(E4, FnName, BlkName, Src, ("l.isa unexpected sysreg attr for " ++ Kind))
                    end;
                false ->
                    Sname = case ((not (Sa =:= nil orelse Sa =:= [])) andalso is_list(al_cdr(Sa))) of
                        true -> al_cdr(Sa);
                        false -> nil
                    end,
                    Sinfo = case (Sname =:= nil orelse Sname =:= []) of
                        true -> nil;
                        false -> xa_air_a64_sysreg_info(Sname)
                    end,
                    case (Sinfo =:= nil orelse Sinfo =:= []) of
                        true -> xa_air_v_push_err(E4, FnName, BlkName, Src, "l.isa unknown or disallowed AArch64 sysreg");
                        false -> case ((Sdir =:= "r") andalso (al_nth(1, Sinfo) =:= "wo")) of
                            true -> xa_air_v_push_err(E4, FnName, BlkName, Src, ("l.isa cannot read write-only sysreg " ++ Sname));
                            false -> case ((Sdir =:= "w") andalso (al_nth(1, Sinfo) =:= "ro")) of
                                true -> xa_air_v_push_err(E4, FnName, BlkName, Src, ("l.isa cannot write read-only sysreg " ++ Sname));
                                false -> E4
                            end
                        end
                    end
            end
    end.

%% True when every word of multi-word bitset `bs` is zero.
% local
% -spec xa_air_v_bs_zero_loop(list(integer()), integer(), integer()) -> boolean().
xa_air_v_bs_zero_loop(Bs, I, Nw) ->
    case (I >= Nw) of
        true -> true;
        false -> case (not (al_at(Bs, I) =:= 0)) of
            true -> nil;
            false -> xa_air_v_bs_zero_loop(Bs, al_wrap((I + 1)), Nw)
        end
    end.

%% True when bitset `bs` (single `i64` for `nw = 1`, else `i64-vec` of `nw` words) is empty.
% local
% -spec xa_air_v_bs_empty_p(any(), integer()) -> boolean().
xa_air_v_bs_empty_p(Bs, Nw) ->
    case (Nw =:= 1) of
        true -> (Bs =:= 0);
        false -> xa_air_v_bs_zero_loop(Bs, 0, Nw)
    end.

%% True when bit `bit` is set in bitset `bs`.
% local
% -spec xa_air_v_bs_has_p(any(), integer(), integer()) -> boolean().
xa_air_v_bs_has_p(Bs, Bit, Nw) ->
    case (Nw =:= 1) of
        true -> (not ((Bs band al_wrap((1 bsl (Bit band 63)))) =:= 0));
        false -> (not ((al_at(Bs, al_wrap(al_div(Bit, 58))) band al_wrap((1 bsl (al_mod(Bit, 58) band 63)))) =:= 0))
    end.

%% Returns bitset `bs` with `bit` set (reusing `bs` when already set).
% local
% -spec xa_air_v_bs_set(any(), integer(), integer()) -> any().
xa_air_v_bs_set(Bs, Bit, Nw) ->
    case (Nw =:= 1) of
        true -> (Bs bor al_wrap((1 bsl (Bit band 63))));
        false ->
            W = al_wrap(al_div(Bit, 58)),
            M = al_wrap((1 bsl (al_mod(Bit, 58) band 63))),
            Old = al_at(Bs, W),
            case (not ((Old band M) =:= 0)) of
                true -> Bs;
                false -> i64_vec_set(Bs, W, (Old bor M))
            end
    end.

%% Returns bitset `bs` with `bit` cleared (reusing `bs` when already clear).
% local
% -spec xa_air_v_bs_del(any(), integer(), integer()) -> any().
xa_air_v_bs_del(Bs, Bit, Nw) ->
    case (Nw =:= 1) of
        true -> (Bs band (-1 bxor al_wrap((1 bsl (Bit band 63)))));
        false ->
            W = al_wrap(al_div(Bit, 58)),
            M = al_wrap((1 bsl (al_mod(Bit, 58) band 63))),
            Old = al_at(Bs, W),
            case ((Old band M) =:= 0) of
                true -> Bs;
                false -> i64_vec_set(Bs, W, (Old band (-1 bxor M)))
            end
    end.

%% True when every bit of `b` is already set in `a`.
% local
% -spec xa_air_v_bs_sub_loop(list(integer()), list(integer()), integer(), integer()) -> boolean().
xa_air_v_bs_sub_loop(A, B, I, Nw) ->
    case (I >= Nw) of
        true -> true;
        false -> case (not ((al_at(B, I) band (-1 bxor al_at(A, I))) =:= 0)) of
            true -> nil;
            false -> xa_air_v_bs_sub_loop(A, B, al_wrap((I + 1)), Nw)
        end
    end.

%% Fills `!i64-vec` `dst` with word-wise OR of `a` and `b`.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec xa_air_v_bs_or_loop(list(integer()), list(integer()), integer(), integer(), list(integer())) -> list(integer()).
xa_air_v_bs_or_loop(A, B, I, Nw, Dst) ->
    case (I >= Nw) of
        true -> Dst;
        false -> xa_air_v_bs_or_loop(A, B, al_wrap((I + 1)), Nw, i64_vec_set(Dst, I, (al_at(A, I) bor al_at(B, I))))
    end.

%% Union of bitsets `a` and `b`, returning `a` identically (zero allocation) whenever `b` is a subset of `a`.
% local
% -spec xa_air_v_bs_or(any(), any(), integer()) -> any().
xa_air_v_bs_or(A, B, Nw) ->
    case (Nw =:= 1) of
        true -> (A bor B);
        false -> case (A =:= B) of
            true -> A;
            false -> case al_truthy(xa_air_v_bs_sub_loop(A, B, 0, Nw)) of
                true -> A;
                false -> xa_air_v_bs_or_loop(A, B, 0, Nw, al_vec(lists:duplicate(Nw, 0)))
            end
        end
    end.

%% Registers `ptr` fparams, all block params, and `ptr` inst dsts into `(pmap nid has-ptr)` in one `!map` tail loop.
% local
% !unique: Pmap: !map
% -spec xa_air_v_p1_col_all(any(), any(), integer(), integer(), any(), boolean(), integer(), any(), integer(), any(), any(), map(), integer(), any()) -> any().
xa_air_v_p1_col_all(Fparams, Blocks, B, Nb, Bparams, B0P, I, Insts, Ni, Dsts, Valtbl, Pmap, Nid, HasPtr) ->
    case (is_list(Fparams) andalso Fparams =/= []) of
        true -> P = al_car(Fparams),
        Nm = xa_air_v_param_name(P),
        IsP = case xa_air_v_type_is_p(xa_air_v_param_type(P), "ptr") of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                xa_air_v_type_is_p(xa_air_v_val_type(Nm, Valtbl), "ptr")
        end,
        case (al_truthy(IsP) andalso (not maps:is_key(Nm, Pmap))) of
            true ->
                xa_air_v_p1_col_all(
                    al_cdr(Fparams),
                    Blocks,
                    B,
                    Nb,
                    Bparams,
                    B0P,
                    I,
                    Insts,
                    Ni,
                    Dsts,
                    Valtbl,
                    al_put(Pmap, Nm, Nid),
                    al_wrap((Nid + 1)),
                    true
                );
            false ->
                xa_air_v_p1_col_all(
                    al_cdr(Fparams),
                    Blocks,
                    B,
                    Nb,
                    Bparams,
                    B0P,
                    I,
                    Insts,
                    Ni,
                    Dsts,
                    Valtbl,
                    Pmap,
                    Nid,
                    case HasPtr of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> IsP end
                )
        end;
        false -> case (is_list(Bparams) andalso Bparams =/= []) of
            true -> P_1 = al_car(Bparams),
            Nm_1 = xa_air_v_param_name(P_1),
            IsP_1 = case al_truthy(B0P) of
                true ->
                    case xa_air_v_type_is_p(xa_air_v_param_type(P_1), "ptr") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xa_air_v_type_is_p(xa_air_v_val_type(Nm_1, Valtbl), "ptr")
                    end;
                false -> nil
            end,
            case (not maps:is_key(Nm_1, Pmap)) of
                true ->
                    xa_air_v_p1_col_all(
                        nil,
                        Blocks,
                        B,
                        Nb,
                        al_cdr(Bparams),
                        B0P,
                        I,
                        Insts,
                        Ni,
                        Dsts,
                        Valtbl,
                        al_put(Pmap, Nm_1, Nid),
                        al_wrap((Nid + 1)),
                        case HasPtr of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> IsP_1 end
                    );
                false ->
                    xa_air_v_p1_col_all(
                        nil,
                        Blocks,
                        B,
                        Nb,
                        al_cdr(Bparams),
                        B0P,
                        I,
                        Insts,
                        Ni,
                        Dsts,
                        Valtbl,
                        Pmap,
                        Nid,
                        case HasPtr of AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5; _ -> IsP_1 end
                    )
            end;
            false -> case (is_list(Dsts) andalso Dsts =/= []) of
                true -> D = al_car(Dsts),
                IsP_2 = xa_air_v_type_is_p(xa_air_v_param_type(D), "ptr"),
                Nm_2 = case al_truthy(IsP_2) of
                    true -> xa_air_v_dst_name(D);
                    false -> nil
                end,
                case (al_truthy(IsP_2) andalso (not maps:is_key(Nm_2, Pmap))) of
                    true ->
                        xa_air_v_p1_col_all(
                            nil,
                            Blocks,
                            B,
                            Nb,
                            nil,
                            nil,
                            I,
                            Insts,
                            Ni,
                            al_cdr(Dsts),
                            Valtbl,
                            al_put(Pmap, Nm_2, Nid),
                            al_wrap((Nid + 1)),
                            true
                        );
                    false ->
                        xa_air_v_p1_col_all(
                            nil,
                            Blocks,
                            B,
                            Nb,
                            nil,
                            nil,
                            I,
                            Insts,
                            Ni,
                            al_cdr(Dsts),
                            Valtbl,
                            Pmap,
                            Nid,
                            case HasPtr of AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6; _ -> IsP_2 end
                        )
                end;
                false -> case (I < Ni) of
                    true -> Ds = xa_air_inst_dsts(al_at(Insts, I)),
                    xa_air_v_p1_col_all(
                        nil,
                        Blocks,
                        B,
                        Nb,
                        nil,
                        nil,
                        al_wrap((I + 1)),
                        Insts,
                        Ni,
                        Ds,
                        Valtbl,
                        Pmap,
                        Nid,
                        HasPtr
                    );
                    false -> case (B >= Nb) of
                        true -> [Pmap, Nid, HasPtr];
                        false -> Blk = al_at(Blocks, B),
                        Is = xa_air_blk_insts(Blk),
                        xa_air_v_p1_col_all(
                            nil,
                            Blocks,
                            al_wrap((B + 1)),
                            Nb,
                            xa_air_blk_params(Blk),
                            (B =:= 0),
                            0,
                            Is,
                            al_len(Is),
                            nil,
                            Valtbl,
                            Pmap,
                            Nid,
                            HasPtr
                        )
                    end
                end
            end
        end
    end.

%% Seeds entry bitset with `ptr`-typed function or entry-block parameters.
% local
% -spec xa_air_v_p1_bs_seed(any(), any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_seed(Params, Valtbl, Pmap, Bs, Nw) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Bs;
        false ->
            P = al_car(Params),
            Nm = xa_air_v_param_name(P),
            IsP = case xa_air_v_type_is_p(xa_air_v_param_type(P), "ptr") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_air_v_type_is_p(xa_air_v_val_type(Nm, Valtbl), "ptr")
            end,
            Bit = case al_truthy(IsP) of
                true -> maps:get(Nm, Pmap, nil);
                false -> nil
            end,
            xa_air_v_p1_bs_seed(
                al_cdr(Params),
                Valtbl,
                Pmap,
                case (Bit =:= nil orelse Bit =:= []) of
                    true -> Bs;
                    false -> xa_air_v_bs_set(Bs, Bit, Nw)
                end,
                Nw
            )
    end.

%% Clears all names in `dsts` from bitset `bs`.
% local
% -spec xa_air_v_p1_bs_del_dsts(any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_del_dsts(Dsts, Bs, Pmap, Nw) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Bs;
        false ->
            Bit = maps:get(xa_air_v_dst_name(al_car(Dsts)), Pmap, nil),
            xa_air_v_p1_bs_del_dsts(
                al_cdr(Dsts),
                case (Bit =:= nil orelse Bit =:= []) of
                    true -> Bs;
                    false -> xa_air_v_bs_del(Bs, Bit, Nw)
                end,
                Pmap,
                Nw
            )
    end.

%% Clears all names in `params` from bitset `bs`.
% local
% -spec xa_air_v_p1_bs_del_params(any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_del_params(Params, Bs, Pmap, Nw) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Bs;
        false ->
            Bit = maps:get(xa_air_v_param_name(al_car(Params)), Pmap, nil),
            xa_air_v_p1_bs_del_params(
                al_cdr(Params),
                case (Bit =:= nil orelse Bit =:= []) of
                    true -> Bs;
                    false -> xa_air_v_bs_del(Bs, Bit, Nw)
                end,
                Pmap,
                Nw
            )
    end.

%% Adds all `ptr`-typed names in `dsts` to bitset `bs`.
% local
% -spec xa_air_v_p1_bs_add_ptrs(any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_add_ptrs(Dsts, Bs, Pmap, Nw) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Bs;
        false ->
            D = al_car(Dsts),
            Bit = case al_truthy(xa_air_v_type_is_p(xa_air_v_param_type(D), "ptr")) of
                true -> maps:get(xa_air_v_dst_name(D), Pmap, nil);
                false -> nil
            end,
            xa_air_v_p1_bs_add_ptrs(
                al_cdr(Dsts),
                case (Bit =:= nil orelse Bit =:= []) of
                    true -> Bs;
                    false -> xa_air_v_bs_set(Bs, Bit, Nw)
                end,
                Pmap,
                Nw
            )
    end.

%% True when any top-level `var` operand of `args` is set in bitset `bs`.
% local
% -spec xa_air_v_p1_bs_args_any_p(any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_args_any_p(Args, Bs, Pmap, Nw) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case ((xa_air_v_op_tag(al_car(Args)) =:= var) andalso
            al_truthy(begin
                Bit = maps:get(xa_air_v_op_arg1(al_car(Args)), Pmap, nil),
                case (not (Bit =:= nil orelse Bit =:= [])) of
                    true ->
                        xa_air_v_bs_has_p(Bs, Bit, Nw);
                    false -> nil
                end
            end)) of
            true -> true;
            false -> xa_air_v_p1_bs_args_any_p(al_cdr(Args), Bs, Pmap, Nw)
        end
    end.

%% True when a store or atomic writes a live SSA `ptr` (set in `defd`) into memory.
% local
% -spec xa_air_v_p1_bs_stores_ptr_p(any(), any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_stores_ptr_p(Opstr, Args, Defd, Pmap, Nw) ->
    case al_truthy(xa_air_v_ptr_mem_store_op_p(Opstr)) of
        true ->
            begin
                V = xa_air_v_last_arg(Args),
                case (xa_air_v_op_tag(V) =:= var) of
                    true ->
                        begin
                            Bit = maps:get(xa_air_v_op_arg1(V), Pmap, nil),
                            case (not (Bit =:= nil orelse Bit =:= [])) of
                                true ->
                                    xa_air_v_bs_has_p(Defd, Bit, Nw);
                                false -> nil
                            end
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Emits Rule P1 errors for any variable in `vars` set in `poisoned`.
% local
% -spec xa_air_v_p1_bs_chk_vars(any(), any(), any(), integer(), any(), any(), any(), any()) -> any().
xa_air_v_p1_bs_chk_vars(Vars, Poisoned, Pmap, Nw, FnName, BlkName, Src, Errs) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Errs;
        false ->
            Vn = al_car(Vars),
            Bit = maps:get(Vn, Pmap, nil),
            case ((not (Bit =:= nil orelse Bit =:= [])) andalso al_truthy(xa_air_v_bs_has_p(Poisoned, Bit, Nw))) of
                true ->
                    xa_air_v_p1_bs_chk_vars(
                        al_cdr(Vars),
                        Poisoned,
                        Pmap,
                        Nw,
                        FnName,
                        BlkName,
                        Src,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            ("Rule P1 violation: ptr " ++ (al_str(Vn) ++ " used after a safepoint"))
                        )
                    );
                false -> xa_air_v_p1_bs_chk_vars(al_cdr(Vars), Poisoned, Pmap, Nw, FnName, BlkName, Src, Errs)
            end
    end.

%% Emits Rule P1 errors for any live heap `ptr` in `vars` passed to a safepointing unknown call.
% local
% -spec xa_air_v_p1_bs_chk_call(any(), any(), any(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_v_p1_bs_chk_call(Vars, Defd, Pmap, Nw, Opstr, FnName, BlkName, Src, Errs) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> Errs;
        false ->
            Vn = al_car(Vars),
            Bit = maps:get(Vn, Pmap, nil),
            case ((not (Bit =:= nil orelse Bit =:= [])) andalso al_truthy(xa_air_v_bs_has_p(Defd, Bit, Nw))) of
                true ->
                    xa_air_v_p1_bs_chk_call(
                        al_cdr(Vars),
                        Defd,
                        Pmap,
                        Nw,
                        Opstr,
                        FnName,
                        BlkName,
                        Src,
                        xa_air_v_push_err(
                            Errs,
                            FnName,
                            BlkName,
                            Src,
                            xa_cat4("Rule P1 violation: live heap ptr ", al_str(Vn), " passed to safepointing ", Opstr)
                        )
                    );
                false -> xa_air_v_p1_bs_chk_call(al_cdr(Vars), Defd, Pmap, Nw, Opstr, FnName, BlkName, Src, Errs)
            end
    end.

%% Transfers live and poisoned `ptr` bits from edge arguments `arg-ops` to block parameters `params`.
% local
% -spec xa_air_v_p1_bs_edge_params(any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_v_p1_bs_edge_params(ArgOps, Params, Dout, Pout, Dacc, Pacc, Pmap, Nw) ->
    case ((ArgOps =:= nil orelse ArgOps =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> al_cons(Dacc, Pacc);
        false ->
            Aop = al_car(ArgOps),
            case (xa_air_v_op_tag(Aop) =:= var) of
                true ->
                    Abit = maps:get(xa_air_v_op_arg1(Aop), Pmap, nil),
                    Pbit = maps:get(xa_air_v_param_name(al_car(Params)), Pmap, nil),
                    case ((Abit =:= nil orelse Abit =:= []) orelse (Pbit =:= nil orelse Pbit =:= [])) of
                        true -> xa_air_v_p1_bs_edge_params(al_cdr(ArgOps), al_cdr(Params), Dout, Pout, Dacc, Pacc, Pmap, Nw);
                        false ->
                            xa_air_v_p1_bs_edge_params(
                                al_cdr(ArgOps),
                                al_cdr(Params),
                                Dout,
                                Pout,
                                case al_truthy(xa_air_v_bs_has_p(Dout, Abit, Nw)) of
                                    true -> xa_air_v_bs_set(Dacc, Pbit, Nw);
                                    false -> Dacc
                                end,
                                case al_truthy(xa_air_v_bs_has_p(Pout, Abit, Nw)) of
                                    true -> xa_air_v_bs_set(Pacc, Pbit, Nw);
                                    false -> Pacc
                                end,
                                Pmap,
                                Nw
                            )
                    end;
                false -> xa_air_v_p1_bs_edge_params(al_cdr(ArgOps), al_cdr(Params), Dout, Pout, Dacc, Pacc, Pmap, Nw)
            end
    end.

%% Bitset twin of `xa-air-v-step-p1-insts`: skips `inst-vars` when `emit-p` is nil and operates on 58-bit word bitsets.
% local
% -spec xa_air_v_p1_bs_step(any(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_v_p1_bs_step(Insts, I, N, Rstk, Defd, Poisoned, Ctx, EmitP, BlkName, Errs, Hs) ->
    case (I >= N) of
        true -> [Rstk, Defd, Poisoned, Errs, Hs];
        false ->
            Inst = al_at(Insts, I),
            Op = xa_air_inst_op(Inst),
            Opstr = case is_list(Op) of
                true -> Op;
                false -> al_str(Op)
            end,
            Args = xa_air_inst_args(Inst),
            Dsts = xa_air_inst_dsts(Inst),
            Pmap = al_at(Ctx, 0),
            Nw = al_at(Ctx, 1),
            Zbs = al_at(Ctx, 2),
            FnMap = al_at(Ctx, 5),
            PrivP = al_at(Ctx, 6),
            Blkidx = al_at(Ctx, 4),
            PEmpty = xa_air_v_bs_empty_p(Poisoned, Nw),
            DEmpty = xa_air_v_bs_empty_p(Defd, Nw),
            Ivars = case (al_truthy(EmitP) andalso ((not al_truthy(PEmpty)) orelse (not al_truthy(DEmpty)))) of
                true -> xa_air_v_inst_vars(Inst);
                false -> nil
            end,
            E1 = case ((not al_truthy(EmitP)) orelse al_truthy(PEmpty)) of
                true -> Errs;
                false ->
                    xa_air_v_p1_bs_chk_vars(
                        Ivars,
                        Poisoned,
                        Pmap,
                        Nw,
                        al_at(Ctx, 8),
                        BlkName,
                        xa_air_inst_src(Inst),
                        Errs
                    )
            end,
            SpP = xa_air_v_is_safepoint_p(Inst, FnMap, PrivP),
            IsCall = xa_air_v_any_call_op_p(Opstr),
            CalleeKnown = case al_truthy(SpP) of
                true ->
                    case al_truthy(IsCall) of
                        true ->
                            case ((Opstr =:= "call") orelse (Opstr =:= "call.u")) of
                                true ->
                                    begin
                                        Cn = xa_air_v_callee_name(Args),
                                        case (not (Cn =:= nil orelse Cn =:= [])) of true -> xa_sb_has_p(Cn, FnMap); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            E2 = case (al_truthy(EmitP) andalso
                al_truthy(SpP) andalso
                al_truthy(IsCall) andalso
                (CalleeKnown =:= nil orelse CalleeKnown =:= []) andalso
                (not al_truthy(DEmpty))) of
                true ->
                    xa_air_v_p1_bs_chk_call(
                        Ivars,
                        Defd,
                        Pmap,
                        Nw,
                        Opstr,
                        al_at(Ctx, 8),
                        BlkName,
                        xa_air_inst_src(Inst),
                        E1
                    );
                false -> E1
            end,
            P1 = case (al_truthy(SpP) andalso (not al_truthy(DEmpty))) of
                true -> xa_air_v_bs_or(Poisoned, Defd, Nw);
                false -> Poisoned
            end,
            P2 = case ((Dsts =:= nil orelse Dsts =:= []) orelse al_truthy(xa_air_v_bs_empty_p(P1, Nw))) of
                true -> P1;
                false -> xa_air_v_p1_bs_del_dsts(Dsts, P1, Pmap, Nw)
            end,
            D0 = case (Dsts =:= nil orelse Dsts =:= []) of
                true ->
                    case al_truthy(SpP) of
                        true -> Zbs;
                        false -> Defd
                    end;
                false ->
                    xa_air_v_p1_bs_add_ptrs(
                        Dsts,
                        case al_truthy(SpP) of
                            true -> Zbs;
                            false -> Defd
                        end,
                        Pmap,
                        Nw
                    )
            end,
            D1 = case ((not al_truthy(DEmpty)) andalso
                al_truthy(xa_air_v_p1_bs_stores_ptr_p(Opstr, Args, Defd, Pmap, Nw))) of
                true -> xa_air_v_bs_set(D0, 0, Nw);
                false -> D0
            end,
            P3 = case ((not (Dsts =:= nil orelse Dsts =:= [])) andalso
                (not al_truthy(PEmpty)) andalso
                (al_truthy(xa_air_v_p1_bs_args_any_p(Args, Poisoned, Pmap, Nw)) orelse
                    (al_truthy(xa_air_v_ptr_mem_load_op_p(Opstr)) andalso
                        al_truthy(xa_air_v_bs_has_p(Poisoned, 0, Nw))))) of
                true -> xa_air_v_p1_bs_add_ptrs(Dsts, P2, Pmap, Nw);
                false -> P2
            end,
            Flags = xa_air_v_op_flags(xa_air_op_info(Op)),
            Cf = xa_air_v_stack_catch_frame(Rstk),
            IsCe = ((not ((Flags band 128) =:= 0)) orelse (Opstr =:= "h.catch.enter")),
            NeedHs = case IsCe of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (Cf =:= nil orelse Cf =:= [])) of
                        true ->
                            case (not al_null(al_nth(1, Cf))) of true -> IsCall; false -> nil end;
                        false -> nil
                    end
            end,
            P3c = case (al_truthy(NeedHs) andalso (not al_truthy(xa_air_v_bs_empty_p(D1, Nw)))) of
                true -> xa_air_v_bs_or(P3, D1, Nw);
                false -> P3
            end,
            Hs1 = case ((not (Cf =:= nil orelse Cf =:= [])) andalso
                (not al_null(al_nth(1, Cf))) andalso
                al_truthy(IsCall)) of
                true -> al_cons([[[al_nth(1, Cf), nil, true]], D1, P3c], Hs);
                false -> Hs
            end,
            case al_truthy(IsCe) of
                true -> Hes = xa_air_v_inst_handler_edges_args(Args, Blkidx, nil),
                Hid = case (is_list(Hes) andalso Hes =/= []) of
                    true -> al_car(al_car(Hes));
                    false -> nil
                end,
                xa_air_v_p1_bs_step(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_cons(['catch', Hid, 0, 0], Rstk),
                    D1,
                    P3,
                    Ctx,
                    EmitP,
                    BlkName,
                    E2,
                    al_cons([Hes, D1, P3c], Hs1)
                );
                false -> case ((not ((Flags band 256) =:= 0)) orelse (Opstr =:= "h.catch.exit")) of
                    true -> Nr = case ((is_list(Rstk) andalso Rstk =/= []) andalso
                        al_pairp(al_car(Rstk)) andalso
                        (al_car(al_car(Rstk)) =:= 'catch')) of
                        true -> al_cdr(Rstk);
                        false -> Rstk
                    end,
                    xa_air_v_p1_bs_step(Insts, al_wrap((I + 1)), N, Nr, D1, P3, Ctx, EmitP, BlkName, E2, Hs1);
                    false -> case ((not ((Flags band 32) =:= 0)) orelse (Opstr =:= "h.arena.enter")) of
                        true -> xa_air_v_p1_bs_step(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            al_cons(arena, Rstk),
                            D1,
                            P3,
                            Ctx,
                            EmitP,
                            BlkName,
                            E2,
                            Hs1
                        );
                        false -> case ((not ((Flags band 64) =:= 0)) orelse (Opstr =:= "h.arena.exit")) of
                            true -> Nr_1 = case ((is_list(Rstk) andalso Rstk =/= []) andalso (al_car(Rstk) =:= arena)) of
                                true -> al_cdr(Rstk);
                                false -> Rstk
                            end,
                            xa_air_v_p1_bs_step(Insts, al_wrap((I + 1)), N, Nr_1, D1, P3, Ctx, EmitP, BlkName, E2, Hs1);
                            false -> xa_air_v_p1_bs_step(Insts, al_wrap((I + 1)), N, Rstk, D1, P3, Ctx, EmitP, BlkName, E2, Hs1)
                        end
                    end
                end
            end
    end.

%% Propagates all queued `(edges dout pout)` groups into dense `!vec`/`!i64-vec` tables, then resumes `xa-air-v-p1-bs-df`.
% local
% !unique: Din: !vec, Pin: !vec, Seen: !i64-vec, InWl: !i64-vec
% -spec xa_air_v_p1_bs_prop(any(), any(), any(), any(), any(), any(), list(), list(), list(integer()), list(integer())) -> any().
xa_air_v_p1_bs_prop(Edges, Dout, Pout, Pending, Wl, Ctx, Din, Pin, Seen, InWl) ->
    case (is_list(Edges) andalso Edges =/= []) of
        true -> Ed = al_car(Edges),
        Tb = al_car(Ed),
        Blocks = al_at(Ctx, 3),
        Pmap = al_at(Ctx, 0),
        Nw = al_at(Ctx, 1),
        Tparams = xa_air_blk_params(al_at(Blocks, Tb)),
        Ep = case (Tparams =:= nil orelse Tparams =:= []) of
            true -> al_cons(Dout, Pout);
            false ->
                xa_air_v_p1_bs_edge_params(
                    al_nth(1, Ed),
                    Tparams,
                    Dout,
                    Pout,
                    xa_air_v_p1_bs_del_params(Tparams, Dout, Pmap, Nw),
                    xa_air_v_p1_bs_del_params(Tparams, Pout, Pmap, Nw),
                    Pmap,
                    Nw
                )
        end,
        EdD = al_car(Ep),
        EdP = al_cdr(Ep),
        WasSeen = (not (al_at(Seen, Tb) =:= 0)),
        OldD = al_at(Din, Tb),
        OldP = al_at(Pin, Tb),
        NewD = case al_truthy(WasSeen) of
            true -> xa_air_v_bs_or(OldD, EdD, Nw);
            false -> EdD
        end,
        NewP = case al_truthy(WasSeen) of
            true -> xa_air_v_bs_or(OldP, EdP, Nw);
            false -> EdP
        end,
        Chg = case (not al_truthy(WasSeen)) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Nw =:= 1) of
                    true -> ((not (OldD =:= NewD)) orelse (not (OldP =:= NewP)));
                    false -> ((not (OldD =:= NewD)) orelse (not (OldP =:= NewP)))
                end
        end,
        PushP = case al_truthy(Chg) of true -> (al_at(InWl, Tb) =:= 0); false -> nil end,
        xa_air_v_p1_bs_prop(
            al_cdr(Edges),
            Dout,
            Pout,
            Pending,
            case al_truthy(PushP) of
                true -> al_cons(Tb, Wl);
                false -> Wl
            end,
            Ctx,
            case al_truthy(Chg) of
                true -> vec_set(Din, Tb, NewD);
                false -> Din
            end,
            case al_truthy(Chg) of
                true -> vec_set(Pin, Tb, NewP);
                false -> Pin
            end,
            case al_truthy(WasSeen) of
                true -> Seen;
                false -> i64_vec_set(Seen, Tb, 1)
            end,
            case al_truthy(PushP) of
                true -> i64_vec_set(InWl, Tb, 1);
                false -> InWl
            end
        );
        false -> case (is_list(Pending) andalso Pending =/= []) of
            true -> Hs = al_car(Pending),
            Raw = al_car(Hs),
            Hedges = case ((is_list(Raw) andalso Raw =/= []) andalso
                al_pairp(al_car(Raw)) andalso
                is_number(al_car(al_car(Raw)))) of
                true -> Raw;
                false -> xa_air_v_inst_handler_edges_args(Raw, al_at(Ctx, 4), nil)
            end,
            xa_air_v_p1_bs_prop(
                Hedges,
                al_nth(1, Hs),
                al_nth(2, Hs),
                al_cdr(Pending),
                Wl,
                Ctx,
                Din,
                Pin,
                Seen,
                InWl
            );
            false -> xa_air_v_p1_bs_df(Wl, Ctx, Din, Pin, Seen, InWl)
        end
    end.

%% Dense bitset forward fixpoint computing per-block Rule P1 live and poisoned `ptr` sets.
% local
% !unique: Din: !vec, Pin: !vec, Seen: !i64-vec, InWl: !i64-vec
% -spec xa_air_v_p1_bs_df(any(), any(), list(), list(), list(integer()), list(integer())) -> any().
xa_air_v_p1_bs_df(Wl, Ctx, Din, Pin, Seen, InWl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [Din, Pin, Seen];
        false ->
            B = al_car(Wl),
            Blocks = al_at(Ctx, 3),
            Nw = al_at(Ctx, 1),
            Rh = xa_sb_get(B, al_at(Ctx, 7)),
            Rstk = case (Rh =:= nil orelse Rh =:= []) of
                true -> nil;
                false -> al_cdr(Rh)
            end,
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Sres = xa_air_v_p1_bs_step(
                Insts,
                0,
                al_len(Insts),
                Rstk,
                al_at(Din, B),
                al_at(Pin, B),
                Ctx,
                nil,
                nil,
                nil,
                nil
            ),
            Orstk = al_car(Sres),
            Dout = al_nth(1, Sres),
            Pout = al_nth(2, Sres),
            Hs0 = al_nth(4, Sres),
            Term = xa_air_blk_term(Blk),
            Cf = xa_air_v_stack_catch_frame(Orstk),
            Hs = case ((not (Term =:= nil orelse Term =:= [])) andalso
                (not (Cf =:= nil orelse Cf =:= [])) andalso
                (not al_null(al_nth(1, Cf))) andalso
                (begin
                    To = xa_air_term_op(Term),
                    case is_list(To) of
                        true -> To;
                        false -> al_str(To)
                    end
                end =:= "h.catch-ret")) of
                true ->
                    al_cons([
    [[al_nth(1, Cf), nil, true]],
    Dout,
    case al_truthy(xa_air_v_bs_empty_p(Dout, Nw)) of
        true -> Pout;
        false -> xa_air_v_bs_or(Pout, Dout, Nw)
    end
], Hs0);
                false -> Hs0
            end,
            Tedges = case (Term =:= nil orelse Term =:= []) of
                true -> nil;
                false -> xa_air_v_term_edges_loop(xa_air_term_args(Term), al_at(Ctx, 4), nil)
            end,
            xa_air_v_p1_bs_prop(
                Tedges,
                Dout,
                Pout,
                Hs,
                al_cdr(Wl),
                Ctx,
                Din,
                Pin,
                Seen,
                i64_vec_set(InWl, B, 0)
            )
    end.

%% Emits final Rule P1 diagnostics over all blocks using the converged dense bitsets `din`, `pin`, and `seen`.
% local
% -spec xa_air_v_p1_bs_emit(any(), integer(), integer(), any(), any(), any(), any(), any(), any()) -> any().
xa_air_v_p1_bs_emit(Blocks, B, Nb, RpoNum, Din, Pin, Seen, Ctx, Errs) ->
    case (B >= Nb) of
        true -> Errs;
        false ->
            Blk = al_at(Blocks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Rh = xa_sb_get(B, al_at(Ctx, 7)),
            Rstk = case (Rh =:= nil orelse Rh =:= []) of
                true -> nil;
                false -> al_cdr(Rh)
            end,
            Zbs = al_at(Ctx, 2),
            Ok = case al_truthy(xa_sb_has_p(B, RpoNum)) of true -> (not (al_at(Seen, B) =:= 0)); false -> nil end,
            Sres = xa_air_v_p1_bs_step(
                Insts,
                0,
                al_len(Insts),
                Rstk,
                case al_truthy(Ok) of
                    true -> al_at(Din, B);
                    false -> Zbs
                end,
                case al_truthy(Ok) of
                    true -> al_at(Pin, B);
                    false -> Zbs
                end,
                Ctx,
                true,
                Bname,
                Errs,
                nil
            ),
            Dout = al_nth(1, Sres),
            Pout = al_nth(2, Sres),
            E1 = al_nth(3, Sres),
            Term = xa_air_blk_term(Blk),
            case (Term =:= nil orelse Term =:= []) of
                true -> xa_air_v_p1_bs_emit(Blocks, al_wrap((B + 1)), Nb, RpoNum, Din, Pin, Seen, Ctx, E1);
                false ->
                    Pmap = al_at(Ctx, 0),
                    Nw = al_at(Ctx, 1),
                    FnMap = al_at(Ctx, 5),
                    PEmpty = xa_air_v_bs_empty_p(Pout, Nw),
                    DEmpty = xa_air_v_bs_empty_p(Dout, Nw),
                    Tvars = case (al_truthy(PEmpty) andalso al_truthy(DEmpty)) of
                        true -> nil;
                        false -> xa_air_v_term_vars(Term)
                    end,
                    E2 = case al_truthy(PEmpty) of
                        true -> E1;
                        false -> xa_air_v_p1_bs_chk_vars(Tvars, Pout, Pmap, Nw, al_at(Ctx, 8), Bname, xa_air_term_src(Term), E1)
                    end,
                    To = xa_air_term_op(Term),
                    TcOp = case is_list(To) of
                        true -> To;
                        false -> al_str(To)
                    end,
                    TcKnown = case (not al_truthy(DEmpty)) of
                        true ->
                            case ((TcOp =:= "tailcall") orelse (TcOp =:= "tailcall.u")) of
                                true ->
                                    begin
                                        Cn = xa_air_v_callee_name(xa_air_term_args(Term)),
                                        case (not (Cn =:= nil orelse Cn =:= [])) of true -> xa_sb_has_p(Cn, FnMap); false -> nil end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    E3 = case ((not al_truthy(DEmpty)) andalso
                        (TcKnown =:= nil orelse TcKnown =:= []) andalso
                        al_truthy(xa_air_v_tailcall_safepoint_p(Term, FnMap, al_at(Ctx, 6)))) of
                        true ->
                            xa_air_v_p1_bs_chk_call(
                                Tvars,
                                Dout,
                                Pmap,
                                Nw,
                                TcOp,
                                al_at(Ctx, 8),
                                Bname,
                                xa_air_term_src(Term),
                                E2
                            );
                        false -> E2
                    end,
                    xa_air_v_p1_bs_emit(Blocks, al_wrap((B + 1)), Nb, RpoNum, Din, Pin, Seen, Ctx, E3)
            end
    end.

%% Builds an `n`-element list repeating `v`, tail-recursively.
% local
% -spec xa_air_rep_val(integer(), any(), any()) -> list().
xa_air_rep_val(N, V, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_air_rep_val(al_wrap((N - 1)), V, al_cons(V, Acc))
    end.

%% Allocates a fresh unique `n`-element vector filled with `v` (Stage-0 safe alternative to `vec-make`).
% !unique: -> !vec
% -spec xa_air_mk_vec_fill(integer(), any()) -> list().
xa_air_mk_vec_fill(N, V) ->
    al_apply(vec, xa_air_rep_val(N, V, nil)).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

