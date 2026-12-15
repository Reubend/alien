% [Alien pure view (erlang) | 191 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xaire_hp_init/0, xaire_tc_init/0, xaire_val_to_word64/1, xaire_word64_to_val/1, xaire_fix_word_to_val/1, xaire_word_as_u64/1, xaire_word_as_val/1, xaire_read_byte/2, xaire_write_byte/3, xaire_read_bytes_le_loop/5, xaire_write_bytes_le_loop/5, xaire_mem_load/3, xaire_mem_store/4, xaire_mem_store_safe/5, xaire_check_addr_live/3, xaire_base_addr/3, xaire_memcpy_words_loop/5, xaire_zero_mem_loop/4, xaire_memcpy_words_rev_loop/4, xaire_memcpy_loop/5, xaire_memcpy_rev_loop/4, xaire_memcpy/4, xaire_memset_loop/5, xaire_ok/1, xaire_err/1, xaire_err_p/1, xaire_parse_map_loop/3, xaire_safe_parse_lisp/1, xaire_scalar_type_p/1, xaire_vec_elem_p/1, xaire_parse_type/1, xaire_fact_valid_str_p/1, xaire_parse_fact/1, xaire_parse_len_lin/1, xaire_parse_len_lin_terms/2, xaire_parse_facts_loop/2, xaire_parse_param/1, xaire_parse_params_loop/2, xaire_parse_rets_loop/2, xaire_hex_imm_p/1, xaire_scan_digits/3, xaire_fl_lit_valid_p/1, xaire_parse_f64_str/1, xaire_parse_f_operand/1, xaire_parse_simple_op/1, xaire_parse_blk_ref_args/2, xaire_parse_blk_ref/1, xaire_parse_operand/1, xaire_parse_op_list/2, xaire_op_takes_type0_p/1, xaire_op_takes_sym0_p/1, xaire_type_form_p/1, xaire_parse_type_arg0/1, xaire_parse_sym_arg0/1, xaire_parse_kind_arg0/1, xaire_parse_fact_arg/1, xaire_parse_sw_key/1, xaire_sw_key_tag_list_p/1, xaire_parse_sw_key_group/3, xaire_parse_sw_arm/1, xaire_parse_sw_arms/2, xaire_all_sw_arms_p/1, xaire_grouped_sw_arms_p/1, xaire_default_clause_p/1, xaire_op_tag_hd_p/1, xaire_parse_hcase_flat/2, xaire_parse_hcase_tail/1, xaire_parse_typed0_rest/2, xaire_parse_sym0_rest/2, xaire_parse_op_args/2, xaire_clause_head_p/1, xaire_split_tail_clauses/2, xaire_parse_clauses/4, xaire_parse_dst_spec/1, xaire_parse_dsts_loop/2, xaire_single_typed_dst_p/1, xaire_parse_dsts/1, xaire_parse_inst/1, xaire_split_switch_flat/2, xaire_parse_term/1, xaire_parse_blk_body/2, xaire_parse_block/1, xaire_reg_params_types/2, xaire_reg_dsts_types/4, xaire_reg_insts_types/4, xaire_parse_blocks_loop/4, xaire_parse_func/1, xaire_byte_int_p/1, xaire_byte_list_ok_p/1, xaire_byte_vec_to_list/4, xaire_extract_byte_list/1, xaire_byte_list_to_str_loop/2, xaire_str_to_cbytes_loop/4, xaire_resolve_data_val/2, xaire_parse_mod_items/4, xaire_parse_module/1, xaire_req_int/2, xaire_req_f64/2, xaire_op_val_type/2, xaire_check_params_facts/5, xaire_bind_params_loop/7, xaire_jump_to_blk/4, xaire_drop_catches_for_frame/2, xaire_unwind_arenas_to/3, xaire_str_hash56_loop/4, xaire_str_hash56/1, xaire_boxed_f64_binop/4, xaire_boxed_f64_cmp/3, xaire_rt_fold_base/1, xaire_rt_num_binop/5, xaire_rt_num_cmp/4, xaire_check_str_range/5, xaire_href_totb/2, xaire_href_vec_to_list/5, xaire_rt_unbox_f64/3, xaire_req_fixnum/3, xaire_rt_string_find/2, xaire_clamp_str_idx/2, xaire_rt_nth_loop/4, xaire_rt_reverse_loop/4, xaire_rt_f64_to_int/2, xaire_packed_rt_spec/1, xaire_packed_deref/4, xaire_packed_list/5, xaire_packed_args/5, xaire_packed_apply/5, xaire_call_packed_rt/4, xaire_byte_op/1, xaire_byte_xxh/5, xaire_byte_concat/4, xaire_byte_indexed/7, xaire_call_byte_op/3, xaire_deref_live_href/3, xaire_rt_pair_p/1, xaire_rt_string_eq_at/3, xaire_rt_join_loop/7, xaire_rt_string_join/4, xaire_rt_sequence/5, xaire_rt_type_name/2, xaire_rt_pair_field/4, xaire_rt_accessor/4, xaire_rt_list_search/5, xaire_rt_append_prefix/2, xaire_rt_append_loop/6, xaire_rt_map_op/6, xaire_rt_map_pairs/6, xaire_fmt_fn_sentinel/1, xaire_fmt_raw_tag/1, xaire_href_opaque_sexp/3, xaire_reify_collect_spine/5, xaire_reify_sexp_loop/7, xaire_reify_sexp_val/4, xaire_collect_reified_pair/2, xaire_reify_proper_list_p/1, xaire_format_sexp_loop/2, xaire_format_sexp_reified/1, xaire_fresh_raw_prefix/2, xaire_str_replace_loop/5, xaire_apply_raw_subs/2, xaire_subst_raw_loop/6, xaire_format_program_reified/2, xaire_rt_text_op/6, xaire_rt_fx/3, xaire_rt_fx_name/1]).
-export_type([xaae_state/0]).

%% Engine state is private to the interpreter; AIR values never observe this representation.
-type xaae_state() :: list(any()).

%% Initial virtual heap bump pointer (0x10000000) above the raw data segment.
% -spec xaire_hp_init() -> integer().
xaire_hp_init() ->
    268435456.

%% Initializes the simulated Thread Context map with nursery bounds, caps-mask, and virtual stack pointer.
% -spec xaire_tc_init() -> xaae_mem_map().
xaire_tc_init() ->
    Tc = #{},
    Tc_1 = al_put(Tc, 0, 0),
    Tc_2 = al_put(Tc_1, 16, 268435456),
    Tc_3 = al_put(Tc_2, 24, 268500992),
    Tc_4 = al_put(Tc_3, 32, 65536),
    Tc_5 = al_put(Tc_4, 200, 0),
    Tc_6 = al_put(Tc_5, 208, 0),
    Tc_7 = al_put(Tc_6, 216, 0),
    Tc_8 = al_put(Tc_7, 496, 1023),
    Tc_9 = al_put(Tc_8, 65496, 0),
    Tc_10 = al_put(Tc_9, -1, 268500992),
    Tc_11 = al_put(Tc_10, -2, 536870912),
    Tc_11.

%% Encodes a runtime value into its 64-bit tagged Alien machine word representation (nil=7, t=19, fixnum<<3, href|tag).
xaire_val_to_word64(V) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-href')) of
        true -> xaire_uwrap((al_nth(1, V) + al_nth(2, V)), 64);
        false -> case al_truthy(xaire_tag_head_p(V, 'xaire-ptr')) of
            true -> al_nth(1, V);
            false -> case al_truthy(xaire_tag_head_p(V, 'xaire-i64')) of
                true -> xaire_uwrap(al_nth(1, V), 64);
                false -> case al_truthy(xaire_tag_head_p(V, 'xaire-f64')) of
                    true -> xaire_f64_to_bits(al_nth(1, V));
                    false -> case al_truthy(xaire_tag_head_p(V, 'xaire-b1')) of
                        true -> case al_truthy(al_nth(1, V)) of
                            true -> 1;
                            false -> 0
                        end;
                        false -> case (V =:= nil orelse V =:= []) of
                            true -> 7;
                            false -> case (V =:= true) of
                                true -> 19;
                                false -> case al_truthy(xaire_fixnum_p(V)) of
                                    true -> xaire_uwrap((V * 8), 64);
                                    false -> case is_float(V) of
                                        true -> xaire_f64_to_bits(V);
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

%% Decodes a 64-bit tagged Alien machine word back into nil, t, a signed fixnum, or a tagged heap href.
xaire_word64_to_val(U64) ->
    Tg = al_mod(U64, 8),
    case (U64 == 7) of
        true -> nil;
        false -> case (U64 == 19) of
            true -> true;
            false -> case (Tg == 0) of
                true -> al_div(xaire_i64_wrap(U64), 8);
                false -> xaire_mk_href((U64 - Tg), Tg)
            end
        end
    end.

%% Decode as a signed word, then arithmetically shift past the three tag bits.
%% This also discards nonzero tag bits on inputs that were not already aligned.
xaire_fix_word_to_val(W) ->
    N = xaire_i64_wrap(W),
    case al_truthy(xaire_fixnum_p(N)) of
        true -> (N bsr 3);
        false -> al_div(N, 8)
    end.

%% Extracts a 64-bit unsigned integer from a virtual-memory word cell (wraw, wval, or bare int).
xaire_word_as_u64(W) ->
    case (W =:= nil orelse W =:= []) of
        true -> 0;
        false -> case al_truthy(xaire_tag_head_p(W, wraw)) of
            true -> al_nth(1, W);
            false -> case al_truthy(xaire_tag_head_p(W, wval)) of
                true -> xaire_val_to_word64(al_nth(1, W));
                false -> case is_number(W) of
                    true -> xaire_uwrap(W, 64);
                    false -> 0
                end
            end
        end
    end.

%% Extracts a boxed runtime value from a virtual-memory word cell, preserving host objects stored as wval.
xaire_word_as_val(W) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case al_truthy(xaire_tag_head_p(W, wval)) of
            true -> al_nth(1, W);
            false -> case al_truthy(xaire_tag_head_p(W, wraw)) of
                true -> xaire_word64_to_val(al_nth(1, W));
                false -> case is_number(W) of
                    true -> xaire_word64_to_val(xaire_uwrap(W, 64));
                    false -> W
                end
            end
        end
    end.

%% Reads a single byte from an arbitrary byte address inside the 8-byte-aligned word memory map.
% -spec xaire_read_byte(xaae_mem_map(), any()) -> integer().
xaire_read_byte(Mem, Addr) ->
    Off = al_mod(Addr, 8),
    Waddr = (Addr - Off),
    U = xaire_word_as_u64(maps:get(Waddr, Mem, nil)),
    al_mod(al_div(U, xaire_pow2((Off * 8))), 256).

%% Updates a single byte inside an 8-byte word cell, converting the touched word into raw wraw bits.
% -spec xaire_write_byte(xaae_mem_map(), any(), any()) -> xaae_mem_map().
xaire_write_byte(Mem, Addr, B) ->
    Off = al_mod(Addr, 8),
    Waddr = (Addr - Off),
    U = xaire_word_as_u64(maps:get(Waddr, Mem, nil)),
    Sh = xaire_pow2((Off * 8)),
    Oldb = al_mod(al_div(U, Sh), 256),
    Nu = ((U - (Oldb * Sh)) + (al_mod(B, 256) * Sh)),
    al_put(Mem, Waddr, [wraw, Nu]).

%% Tail-recursively reads n little-endian bytes from virtual memory into an unsigned integer.
% -spec xaire_read_bytes_le_loop(xaae_mem_map(), any(), integer(), integer(), any()) -> any().
xaire_read_bytes_le_loop(Mem, Addr, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = xaire_read_byte(Mem, (Addr + I)),
            xaire_read_bytes_le_loop(Mem, Addr, al_wrap((I + 1)), N, (Acc + (B * xaire_pow2((I * 8)))))
    end.

%% Tail-recursively writes the low n little-endian bytes of an unsigned integer into virtual memory.
% -spec xaire_write_bytes_le_loop(xaae_mem_map(), any(), any(), integer(), integer()) -> xaae_mem_map().
xaire_write_bytes_le_loop(Mem, Addr, U, I, N) ->
    case (I >= N) of
        true -> Mem;
        false ->
            xaire_write_bytes_le_loop(
                xaire_write_byte(Mem, (Addr + I), al_mod(U, 256)),
                Addr,
                al_div(U, 256),
                al_wrap((I + 1)),
                N
            )
    end.

%% Loads a typed AIR value (val, ptr, f64, f32, b1, i64..i8) from virtual memory, preserving wval on aligned val loads.
% -spec xaire_mem_load(xaae_mem_map(), any(), any()) -> any().
xaire_mem_load(Mem, Addr, Ty) ->
    case ((Ty =:= "val") andalso (al_mod(Addr, 8) == 0)) of
        true -> xaire_word_as_val(maps:get(Addr, Mem, nil));
        false -> case (Ty =:= "val") of
            true -> xaire_word64_to_val(xaire_read_bytes_le_loop(Mem, Addr, 0, 8, 0));
            false -> case (Ty =:= "ptr") of
                true -> U = case (al_mod(Addr, 8) == 0) of
                    true -> xaire_word_as_u64(maps:get(Addr, Mem, nil));
                    false -> xaire_read_bytes_le_loop(Mem, Addr, 0, 8, 0)
                end,
                xaire_mk_ptr(U);
                false -> case (Ty =:= "f64") of
                    true -> U_1 = case (al_mod(Addr, 8) == 0) of
                        true -> xaire_word_as_u64(maps:get(Addr, Mem, nil));
                        false -> xaire_read_bytes_le_loop(Mem, Addr, 0, 8, 0)
                    end,
                    xaire_mk_f64(xaire_bits_to_f64(U_1));
                    false -> case (Ty =:= "f32") of
                        true -> U_2 = xaire_read_bytes_le_loop(Mem, Addr, 0, 4, 0),
                        xaire_mk_f64(xaire_bits32_to_f64(U_2));
                        false -> case (Ty =:= "b1") of
                            true -> B = xaire_read_byte(Mem, Addr),
                            xaire_mk_b1((not (B == 0)));
                            false -> case (Ty =:= "i64") of
                                true -> U_3 = case (al_mod(Addr, 8) == 0) of
                                    true -> xaire_word_as_u64(maps:get(Addr, Mem, nil));
                                    false -> xaire_read_bytes_le_loop(Mem, Addr, 0, 8, 0)
                                end,
                                xaire_mk_i64(U_3);
                                false -> case ((Ty =:= "i32") orelse (Ty =:= "i16") orelse (Ty =:= "i8")) of
                                    true -> W = xaire_type_bits(Ty),
                                    Nb = al_div(W, 8),
                                    U_4 = xaire_read_bytes_le_loop(Mem, Addr, 0, Nb, 0),
                                    xaire_mk_int_typed(U_4, Ty);
                                    false -> xaire_mk_i64(xaire_read_bytes_le_loop(Mem, Addr, 0, 8, 0))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Stores a typed AIR value into virtual memory, using wval for aligned val stores and little-endian bytes otherwise.
% -spec xaire_mem_store(xaae_mem_map(), any(), any(), any()) -> xaae_mem_map().
xaire_mem_store(Mem, Addr, Ty, V) ->
    case ((Ty =:= "val") andalso (al_mod(Addr, 8) == 0)) of
        true -> al_put(Mem, Addr, [wval, V]);
        false -> case (Ty =:= "val") of
            true -> xaire_write_bytes_le_loop(Mem, Addr, xaire_val_to_word64(V), 0, 8);
            false -> case (Ty =:= "ptr") of
                true -> U = xaire_uwrap(xaire_unwrap_int(V), 64),
                case (al_mod(Addr, 8) == 0) of
                    true -> al_put(Mem, Addr, [wraw, U]);
                    false -> xaire_write_bytes_le_loop(Mem, Addr, U, 0, 8)
                end;
                false -> case (Ty =:= "f64") of
                    true -> U_1 = xaire_f64_to_bits(xaire_unwrap_f64(V)),
                    case (al_mod(Addr, 8) == 0) of
                        true -> al_put(Mem, Addr, [wraw, U_1]);
                        false -> xaire_write_bytes_le_loop(Mem, Addr, U_1, 0, 8)
                    end;
                    false -> case (Ty =:= "f32") of
                        true -> U_2 = xaire_f64_to_bits32(xaire_unwrap_f64(V)),
                        xaire_write_bytes_le_loop(Mem, Addr, U_2, 0, 4);
                        false -> case (Ty =:= "b1") of
                            true -> xaire_write_byte(
                                Mem,
                                Addr,
                                case al_truthy(xaire_b1_true_p(V)) of
                                    true -> 1;
                                    false -> 0
                                end
                            );
                            false -> case (Ty =:= "i64") of
                                true -> U_3 = xaire_uwrap(xaire_unwrap_int(V), 64),
                                case (al_mod(Addr, 8) == 0) of
                                    true -> al_put(Mem, Addr, [wraw, U_3]);
                                    false -> xaire_write_bytes_le_loop(Mem, Addr, U_3, 0, 8)
                                end;
                                false -> case ((Ty =:= "i32") orelse (Ty =:= "i16") orelse (Ty =:= "i8")) of
                                    true -> W = xaire_type_bits(Ty),
                                    Nb = al_div(W, 8),
                                    U_4 = xaire_uwrap(xaire_unwrap_int(V), W),
                                    xaire_write_bytes_le_loop(Mem, Addr, U_4, 0, Nb);
                                    false -> xaire_write_bytes_le_loop(Mem, Addr, xaire_uwrap(xaire_unwrap_int(V), 64), 0, 8)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates that the stored value matches the float or integer/pointer memory type before calling xaire-mem-store.
% -spec xaire_mem_store_safe(xaae_mem_map(), any(), any(), any(), string()) -> any().
xaire_mem_store_safe(Mem, Addr, Ty, V, Op) ->
    case ((Ty =:= "f64") orelse (Ty =:= "f32")) of
        true -> Fv = xaire_unwrap_f64(V),
        case is_float(Fv) of
            true -> {values, true, xaire_mem_store(Mem, Addr, Ty, V)};
            false -> {values, nil, [trap, "type", (Op ++ ": expected f64 for " ++ (Ty ++ " store"))]}
        end;
        false -> case ((Ty =:= "ptr") orelse
            (Ty =:= "i64") orelse
            (Ty =:= "i32") orelse
            (Ty =:= "i16") orelse
            (Ty =:= "i8")) of
            true -> Iv = xaire_unwrap_int(V),
            case is_number(Iv) of
                true -> {values, true, xaire_mem_store(Mem, Addr, Ty, V)};
                false -> {values, nil, [trap, "type", (Op ++ ": expected int/ptr for " ++ (Ty ++ " store"))]}
            end;
            false -> {values, true, xaire_mem_store(Mem, Addr, Ty, V)}
        end
    end.

%% Checks whether the 8-byte word containing an address belongs to a dead arena generation, trapping on UAF.
% -spec xaire_check_addr_live(any(), xaae_gen_set(), xaae_int_map()) -> any().
xaire_check_addr_live(Addr, DeadGens, AllocGens) ->
    Aligned = (Addr - al_mod(Addr, 8)),
    Agen = maps:get(Aligned, AllocGens, nil),
    case (is_number(Agen) andalso maps:is_key(Agen, DeadGens)) of
        true -> {values, nil, [trap, "arena-use-after-free", ("access to dead arena address 0x" ++ xaire_to_hex(Addr))]};
        false -> {values, true, Addr}
    end.

%% Extracts an effective base address from a ptr, tag-folded href (base + tag), or int and verifies arena liveness.
% -spec xaire_base_addr(any(), xaae_gen_set(), xaae_int_map()) -> any().
xaire_base_addr(Base, DeadGens, AllocGens) ->
    {values, Ok, Dv} = xaire_deref(Base, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false ->
            Addr = case al_truthy(xaire_tag_head_p(Dv, 'xaire-ptr')) of
                true -> al_nth(1, Dv);
                false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
                    true -> (al_nth(1, Dv) + al_nth(2, Dv));
                    false -> case is_number(Dv) of
                        true -> Dv;
                        false -> nil
                    end
                end
            end,
            case (Addr =:= nil orelse Addr =:= []) of
                true -> {values, nil, [trap, "type", ("expected ptr/val address, got " ++ xaire_format_val(Base))]};
                false -> xaire_check_addr_live(Addr, DeadGens, AllocGens)
            end
    end.

%% Forward word-granularity copy loop preserving wval boxed entries when src, dst, and length are 8-byte aligned.
% -spec xaire_memcpy_words_loop(xaae_mem_map(), any(), any(), any(), any()) -> xaae_mem_map().
xaire_memcpy_words_loop(Mem, Dst, Src, I, N) ->
    case (I >= N) of
        true -> Mem;
        false ->
            W = maps:get((Src + I), Mem, nil),
            Nm = case (W =:= nil orelse W =:= []) of
                true -> maps:remove((Dst + I), Mem);
                false -> al_put(Mem, (Dst + I), W)
            end,
            xaire_memcpy_words_loop(Nm, Dst, Src, (I + 8), N)
    end.

%% Zero-initializes 8-byte words across an allocated stack buffer for l.alloca.
% -spec xaire_zero_mem_loop(xaae_mem_map(), any(), integer(), integer()) -> xaae_mem_map().
xaire_zero_mem_loop(Mem, Base, Off, Limit) ->
    case (Off >= Limit) of
        true -> Mem;
        false -> xaire_zero_mem_loop(al_put(Mem, (Base + Off), [wraw, 0]), Base, (Off + 8), Limit)
    end.

%% Backward word-granularity copy loop preserving wval entries for overlapping aligned regions.
% -spec xaire_memcpy_words_rev_loop(xaae_mem_map(), any(), any(), any()) -> xaae_mem_map().
xaire_memcpy_words_rev_loop(Mem, Dst, Src, I) ->
    case (I < 0) of
        true -> Mem;
        false ->
            W = maps:get((Src + I), Mem, nil),
            Nm = case (W =:= nil orelse W =:= []) of
                true -> maps:remove((Dst + I), Mem);
                false -> al_put(Mem, (Dst + I), W)
            end,
            xaire_memcpy_words_rev_loop(Nm, Dst, Src, (I - 8))
    end.

%% Forward byte-by-byte memory copy loop for unaligned transfers.
% -spec xaire_memcpy_loop(xaae_mem_map(), any(), any(), any(), any()) -> xaae_mem_map().
xaire_memcpy_loop(Mem, Dst, Src, I, N) ->
    case (I >= N) of
        true -> Mem;
        false ->
            B = xaire_read_byte(Mem, (Src + I)),
            xaire_memcpy_loop(xaire_write_byte(Mem, (Dst + I), B), Dst, Src, (I + 1), N)
    end.

%% Backward byte-by-byte memory copy loop handling overlapping unaligned transfers safely.
% -spec xaire_memcpy_rev_loop(xaae_mem_map(), any(), any(), any()) -> xaae_mem_map().
xaire_memcpy_rev_loop(Mem, Dst, Src, I) ->
    case (I < 0) of
        true -> Mem;
        false ->
            B = xaire_read_byte(Mem, (Src + I)),
            xaire_memcpy_rev_loop(xaire_write_byte(Mem, (Dst + I), B), Dst, Src, (I - 1))
    end.

%% Copies n bytes in virtual memory, preserving wval objects on aligned copies and handling overlap safely.
% -spec xaire_memcpy(xaae_mem_map(), any(), any(), any()) -> xaae_mem_map().
xaire_memcpy(Mem, Dst, Src, N) ->
    case (N =< 0) of
        true -> Mem;
        false -> case ((al_mod(Dst, 8) == 0) andalso (al_mod(Src, 8) == 0) andalso (al_mod(N, 8) == 0)) of
            true -> case ((Dst > Src) andalso (Dst < (Src + N))) of
                true -> xaire_memcpy_words_rev_loop(Mem, Dst, Src, (N - 8));
                false -> xaire_memcpy_words_loop(Mem, Dst, Src, 0, N)
            end;
            false -> case ((Dst > Src) andalso (Dst < (Src + N))) of
                true -> xaire_memcpy_rev_loop(Mem, Dst, Src, (N - 1));
                false -> xaire_memcpy_loop(Mem, Dst, Src, 0, N)
            end
        end
    end.

%% Tail-recursive byte fill loop implementing AIR-L l.memset.
% -spec xaire_memset_loop(xaae_mem_map(), any(), any(), any(), any()) -> xaae_mem_map().
xaire_memset_loop(Mem, Dst, Bytev, I, N) ->
    case (I >= N) of
        true -> Mem;
        false -> xaire_memset_loop(xaire_write_byte(Mem, (Dst + I), Bytev), Dst, Bytev, (I + 1), N)
    end.

%% Wraps a successful parser result as (t . value).
% -spec xaire_ok(any()) -> xaae_parse_res().
xaire_ok(V) ->
    al_cons(true, V).

%% Wraps a parser failure diagnostic as (nil . message).
% -spec xaire_err(string()) -> xaae_parse_res().
xaire_err(Msg) ->
    al_cons(nil, Msg).

%% Tests whether a parser result pair represents an error.
% -spec xaire_err_p(xaae_parse_res()) -> boolean().
xaire_err_p(R) ->
    al_null(al_car(R)).

%% Tail-recursively maps an effect-polymorphic fallible parser function over a list, short-circuiting on the first error.
% !caps: !e
% -spec xaire_parse_map_loop(fun((A) -> xaae_parse_res()), list(A), xaae_any_list()) -> xaae_parse_res().
xaire_parse_map_loop(ParseFn, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_ok(lists:reverse(Acc));
        false ->
            R = ParseFn(al_car(Xs)),
            case al_truthy(xaire_err_p(R)) of
                true -> R;
                false -> xaire_parse_map_loop(ParseFn, al_cdr(Xs), al_cons(al_cdr(R), Acc))
            end
    end.

%% Parses S-expressions non-trappingly via `try-parse-lisp` (skipping an optional `#!` shebang),
%% returning `(t . forms)` on success or `(nil . msg)` on syntax error.
% -spec xaire_safe_parse_lisp(string()) -> xaae_parse_res().
xaire_safe_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true -> xaire_ok(al_at(R, 1));
        false -> xaire_err(al_at(R, 1))
    end.

%% Recognizes valid AIR scalar type names (val, i64/i32/i16/i8, f64/f32, ptr, b1).
% -spec xaire_scalar_type_p(any()) -> boolean().
xaire_scalar_type_p(Ty) ->
    ((Ty =:= "val") orelse
        (Ty =:= "i64") orelse
        (Ty =:= "i32") orelse
        (Ty =:= "i16") orelse
        (Ty =:= "i8") orelse
        (Ty =:= "f64") orelse
        (Ty =:= "f32") orelse
        (Ty =:= "ptr") orelse
        (Ty =:= "b1")).

%% Recognizes valid SIMD vector lane element types (i64..i8, f64, f32).
% -spec xaire_vec_elem_p(any()) -> boolean().
xaire_vec_elem_p(Ty) ->
    ((Ty =:= "i64") orelse
        (Ty =:= "i32") orelse
        (Ty =:= "i16") orelse
        (Ty =:= "i8") orelse
        (Ty =:= "f64") orelse
        (Ty =:= "f32")).

%% Parses an AIR scalar type name or SIMD vector type form `(v|vec ELEM LANES)`.
% -spec xaire_parse_type(any()) -> xaae_parse_res().
xaire_parse_type(Form) ->
    case is_atom(Form) of
        true -> S = al_str(Form),
        case al_truthy(xaire_scalar_type_p(S)) of
            true -> xaire_ok(S);
            false -> xaire_err(("invalid type " ++ S))
        end;
        false -> case is_list(Form) of
            true -> case al_truthy(xaire_scalar_type_p(Form)) of
                true -> xaire_ok(Form);
                false -> xaire_err(("invalid type " ++ Form))
            end;
            false -> case ((is_list(Form) andalso Form =/= []) andalso
                al_truthy(xaire_proper_list_p(Form)) andalso
                (xaire_list_len(Form) == 3)) of
                true -> Hd = xaire_ident_str(al_car(Form)),
                El = xaire_ident_str(al_nth(1, Form)),
                Lanes = al_nth(2, Form),
                case (((Hd =:= "v") orelse (Hd =:= "vec")) andalso
                    is_list(El) andalso
                    al_truthy(xaire_vec_elem_p(El)) andalso
                    is_number(Lanes) andalso
                    (Lanes >= 1) andalso
                    (Lanes =< 65536)) of
                    true -> xaire_ok([vec, El, Lanes]);
                    false -> xaire_err("invalid vector type")
                end;
                false -> xaire_err("invalid type form")
            end
        end
    end.

%% Recognizes valid bare symbolic AIR §4.2 fact names (fix, nonzero, immutable, unique, young, noescape).
% -spec xaire_fact_valid_str_p(any()) -> boolean().
xaire_fact_valid_str_p(S) ->
    ((S =:= "fix") orelse
        (S =:= "nonzero") orelse
        (S =:= "immutable") orelse
        (S =:= "unique") orelse
        (S =:= "young") orelse
        (S =:= "noescape")).

%% Parses a single AIR fact annotation: bare fact name or structured `(kind K)`, `(tag N)`, `(range LO HI)`, `(len-of V)`,
%% and the W13-C claims `(len-lin K (C P) ...)` and `(shape NAME)`; the internal `(cert ...)` wrapper is rejected.
% -spec xaire_parse_fact(any()) -> xaae_parse_res().
xaire_parse_fact(Form) ->
    case is_atom(Form) of
        true -> S = al_str(Form),
        case al_truthy(xaire_fact_valid_str_p(S)) of
            true -> xaire_ok(S);
            false -> xaire_err(("invalid fact " ++ S))
        end;
        false -> case is_list(Form) of
            true -> case al_truthy(xaire_fact_valid_str_p(Form)) of
                true -> xaire_ok(Form);
                false -> xaire_err(("invalid fact " ++ Form))
            end;
            false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xaire_proper_list_p(Form))) of
                true -> Hd = xaire_ident_str(al_car(Form)),
                N = xaire_list_len(Form),
                case ((Hd =:= "kind") andalso (N == 2)) of
                    true -> K = xaire_ident_str(al_nth(1, Form)),
                    case (is_list(K) andalso ((K =:= "list") orelse (not al_null(xaire_kind_info(K))))) of
                        true -> xaire_ok(["kind", K]);
                        false -> xaire_err("invalid kind in fact")
                    end;
                    false -> case ((Hd =:= "tag") andalso (N == 2)) of
                        true -> Tg = al_nth(1, Form),
                        case (is_number(Tg) andalso (Tg >= 0) andalso (Tg =< 7)) of
                            true -> xaire_ok(["tag", Tg]);
                            false -> xaire_err("invalid tag in fact")
                        end;
                        false -> case ((Hd =:= "range") andalso (N == 3)) of
                            true -> Lo = al_nth(1, Form),
                            Hi = al_nth(2, Form),
                            case (is_number(Lo) andalso is_number(Hi) andalso (Lo =< Hi)) of
                                true -> xaire_ok(["range", Lo, Hi]);
                                false -> xaire_err("invalid range in fact")
                            end;
                            false -> case ((Hd =:= "len-of") andalso (N == 2)) of
                                true -> Vn = xaire_val_ident_str(al_nth(1, Form)),
                                case is_list(Vn) of
                                    true -> xaire_ok(["len-of", Vn]);
                                    false -> xaire_err("invalid len-of in fact")
                                end;
                                false -> case ((Hd =:= "len-is") andalso (N == 2)) of
                                    true -> K_1 = al_nth(1, Form),
                                    case (is_number(K_1) andalso (not is_float(K_1)) andalso (K_1 >= 0) andalso (K_1 =< 1048576)) of
                                        true -> xaire_ok(["len-is", K_1]);
                                        false -> xaire_err("invalid len-is in fact")
                                    end;
                                    false -> case ((Hd =:= "len-class") andalso (N == 2)) of
                                        true -> C = xaire_ident_str(al_nth(1, Form)),
                                        case (is_list(C) andalso (al_len(C) > 0)) of
                                            true -> xaire_ok(["len-class", C]);
                                            false -> xaire_err("invalid len-class in fact")
                                        end;
                                        false -> case ((Hd =:= "len-lin") andalso (N >= 2)) of
                                            true -> xaire_parse_len_lin(Form);
                                            false -> case ((Hd =:= "shape") andalso (N == 2)) of
                                                true -> Nm = xaire_ident_str(al_nth(1, Form)),
                                                case (is_list(Nm) andalso (al_len(Nm) > 0)) of
                                                    true -> xaire_ok(["shape", Nm]);
                                                    false -> xaire_err("invalid shape in fact")
                                                end;
                                                false -> case (Hd =:= "cert") of
                                                    true -> xaire_err("air-parse: reserved (cert ...) fact");
                                                    false -> xaire_err("invalid fact form")
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> xaire_err("invalid fact form")
            end
        end
    end.

%% Parses a W13-C `(len-lin K (C P) ...)` claim (Section 7.2 schema: integer `|K| < 2^40`, `K >= 0` without peers, at
%% most 4 peer terms with `1 <= C <= 2^16` naming SSA values) into `("len-lin" K (C "P") ...)`; the claim is inert
%% and only checked dynamically under `--check-facts`.
% -spec xaire_parse_len_lin(any()) -> xaae_parse_res().
xaire_parse_len_lin(Form) ->
    K = al_nth(1, Form),
    Ts = xaire_parse_len_lin_terms(al_cdr(al_cdr(Form)), nil),
    case (is_number(K) andalso
        (not is_float(K)) andalso
        (K < 1099511627776) andalso
        (K > -1099511627776) andalso
        (not (Ts =:= bad)) andalso
        ((is_list(Ts) andalso Ts =/= []) orelse (K >= 0)) andalso
        (xaire_list_len(Ts) =< 4)) of
        true -> xaire_ok(["len-lin" | al_cons(K, Ts)]);
        false -> xaire_err("invalid len-lin in fact")
    end.

%% `(C "P")` peer terms of a parsed `len-lin` form, or 'bad.
% -spec xaire_parse_len_lin_terms(any(), any()) -> any().
xaire_parse_len_lin_terms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_car(Xs)) andalso
            al_truthy(xaire_proper_list_p(al_car(Xs))) andalso
            (xaire_list_len(al_car(Xs)) == 2) andalso
            is_number(al_nth(0, al_car(Xs))) andalso
            (not is_float(al_nth(0, al_car(Xs)))) andalso
            (al_nth(0, al_car(Xs)) >= 1) andalso
            (al_nth(0, al_car(Xs)) =< 65536) andalso
            is_list(xaire_val_ident_str(al_nth(1, al_car(Xs))))) of
            true -> xaire_parse_len_lin_terms(
                al_cdr(Xs),
                al_cons([al_nth(0, al_car(Xs)), xaire_val_ident_str(al_nth(1, al_car(Xs)))], Acc)
            );
            false -> bad
        end
    end.

%% Tail-recursively parses a list of AIR fact annotations, short-circuiting on the first error.
% -spec xaire_parse_facts_loop(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_facts_loop(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_fact/1, Xs, Acc).

%% Parses a function or block parameter as bare `name` (default val) or `(name type [facts...])`.
% -spec xaire_parse_param(any()) -> xaae_parse_res().
xaire_parse_param(Form) ->
    case is_atom(Form) of
        true -> Nm = xaire_val_ident_str(Form),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> xaire_err("invalid param name");
            false -> xaire_ok([Nm, "val", nil])
        end;
        false -> case ((is_list(Form) andalso Form =/= []) andalso
            al_truthy(xaire_proper_list_p(Form)) andalso
            (xaire_list_len(Form) >= 2)) of
            true -> Nm_1 = xaire_val_ident_str(al_car(Form)),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> xaire_err("invalid param name");
                false ->
                    Tr = xaire_parse_type(al_nth(1, Form)),
                    case al_truthy(xaire_err_p(Tr)) of
                        true -> Tr;
                        false ->
                            Rest = al_cdr(al_cdr(Form)),
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> xaire_ok([Nm_1, al_cdr(Tr), nil]);
                                false -> case al_null(al_cdr(Rest)) of
                                    true -> F1 = al_car(Rest),
                                    case (F1 =:= nil orelse F1 =:= []) of
                                        true -> xaire_ok([Nm_1, al_cdr(Tr), nil]);
                                        false ->
                                            Sfr = xaire_parse_fact(F1),
                                            case (not al_truthy(xaire_err_p(Sfr))) of
                                                true -> xaire_ok([Nm_1, al_cdr(Tr), [al_cdr(Sfr)]]);
                                                false -> case ((is_list(F1) andalso F1 =/= []) andalso al_truthy(xaire_proper_list_p(F1))) of
                                                    true -> Lfr = xaire_parse_facts_loop(F1, nil),
                                                    case al_truthy(xaire_err_p(Lfr)) of
                                                        true -> Lfr;
                                                        false -> xaire_ok([Nm_1, al_cdr(Tr), al_cdr(Lfr)])
                                                    end;
                                                    false -> Sfr
                                                end
                                            end
                                    end;
                                    false -> Fr = xaire_parse_facts_loop(Rest, nil),
                                    case al_truthy(xaire_err_p(Fr)) of
                                        true -> Fr;
                                        false -> xaire_ok([Nm_1, al_cdr(Tr), al_cdr(Fr)])
                                    end
                                end
                            end
                    end
            end;
            false -> xaire_err("malformed parameter")
        end
    end.

%% Parses a parameter list into `(name type facts)` triples.
% -spec xaire_parse_params_loop(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_params_loop(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_param/1, Xs, Acc).

%% Parses the return type list following `->` in a function signature.
% -spec xaire_parse_rets_loop(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_rets_loop(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_type/1, Xs, Acc).

%% Checks whether a string uses the `#x...` / `#X...` 64-bit IEEE-754 hex float literal prefix.
% -spec xaire_hex_imm_p(string()) -> boolean().
xaire_hex_imm_p(S) ->
    N = al_len(S),
    case ((N < 3) orelse (N > 18)) of
        true -> nil;
        false -> ((al_at(S, 0) =:= 35) andalso ((al_at(S, 1) =:= 120) orelse (al_at(S, 1) =:= 88)))
    end.

%% Advances an index past contiguous ASCII decimal digits for float literal validation.
% -spec xaire_scan_digits(string(), integer(), integer()) -> integer().
xaire_scan_digits(S, I, N) ->
    case ((I >= N) orelse (al_at(S, I) < 48) orelse (al_at(S, I) > 57)) of
        true -> I;
        false -> xaire_scan_digits(S, al_wrap((I + 1)), N)
    end.

%% Validates decimal/scientific float literal syntax so invalid text traps cleanly before calling host `f64`.
% -spec xaire_fl_lit_valid_p(string()) -> boolean().
xaire_fl_lit_valid_p(S) ->
    N = al_len(S),
    C0 = case (N > 0) of
        true -> al_at(S, 0);
        false -> 0
    end,
    I1 = case ((C0 =:= 45) orelse (C0 =:= 43)) of
        true -> 1;
        false -> 0
    end,
    E1 = xaire_scan_digits(S, I1, N),
    case (E1 =:= I1) of
        true -> nil;
        false ->
            Dot = ((E1 < N) andalso (al_at(S, E1) =:= 46)),
            E2 = case al_truthy(Dot) of
                true -> xaire_scan_digits(S, al_wrap((E1 + 1)), N);
                false -> E1
            end,
            case (al_truthy(Dot) andalso (E2 =:= al_wrap((E1 + 1)))) of
                true -> nil;
                false ->
                    E3 = case ((E2 < N) andalso ((al_at(S, E2) =:= 101) orelse (al_at(S, E2) =:= 69))) of
                        true ->
                            J = case ((al_wrap((E2 + 1)) < N) andalso
                                ((al_at(S, al_wrap((E2 + 1))) =:= 45) orelse (al_at(S, al_wrap((E2 + 1))) =:= 43))) of
                                true -> al_wrap((E2 + 2));
                                false -> al_wrap((E2 + 1))
                            end,
                            K = xaire_scan_digits(S, J, N),
                            case (K =:= J) of
                                true -> -1;
                                false -> K
                            end;
                        false -> E2
                    end,
                    (E3 =:= N)
            end
    end.

%% Parses a float token string supporting `#x` IEEE-754 bit patterns, +/-inf, nan, and validated decimal literals.
% -spec xaire_parse_f64_str(string()) -> any().
xaire_parse_f64_str(S) ->
    Low = string:lowercase(S),
    case al_truthy(xaire_hex_imm_p(S)) of
        true -> U = xaire_parse_hex(al_sub(S, 2, al_len(S))),
        case (U =:= nil orelse U =:= []) of
            true -> nil;
            false -> xaire_bits_to_f64(U)
        end;
        false -> case ((Low =:= "inf") orelse (Low =:= "+inf")) of
            true -> xaire_f64_inf();
            false -> case (Low =:= "-inf") of
                true -> xaire_f64_ninf();
                false -> case (Low =:= "nan") of
                    true -> xaire_f64_nan();
                    false -> case al_truthy(xaire_fl_lit_valid_p(S)) of
                        true -> al_f64(S);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Parses the argument of an `(f ...)` immediate float operand into an `imm-f` AST node.
% -spec xaire_parse_f_operand(any()) -> xaae_parse_res().
xaire_parse_f_operand(V) ->
    case is_float(V) of
        true -> xaire_ok(['imm-f', V]);
        false -> case is_number(V) of
            true -> xaire_ok(['imm-f', al_f64(V)]);
            false -> case (is_atom(V) orelse is_list(V)) of
                true -> S = case is_atom(V) of
                    true -> al_str(V);
                    false -> V
                end,
                Fv = xaire_parse_f64_str(S),
                case is_float(Fv) of
                    true -> xaire_ok(['imm-f', Fv]);
                    false -> xaire_err(("invalid float literal " ++ S))
                end;
                false -> xaire_err("invalid (f ...) operand")
            end
        end
    end.

%% Parses a non-block AIR operand: variable, literal, or tagged form (quote, i, f, sym, str, data, type, kind, fact, vec).
% -spec xaire_parse_simple_op(any()) -> xaae_parse_res().
xaire_parse_simple_op(Form) ->
    case (Form =:= nil orelse Form =:= []) of
        true -> xaire_ok(['imm-nil']);
        false -> case (Form =:= true) of
            true -> xaire_ok(['imm-t']);
            false -> case is_atom(Form) of
                true -> S = al_str(Form),
                case (al_len(S) > 0) of
                    true -> xaire_ok([var, S]);
                    false -> xaire_err("empty var name")
                end;
                false -> case is_number(Form) of
                    true -> xaire_ok(['imm-i', Form]);
                    false -> case is_float(Form) of
                        true -> xaire_ok(['imm-f', Form]);
                        false -> case is_list(Form) of
                            true -> xaire_ok(['imm-str', Form]);
                            false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xaire_proper_list_p(Form))) of
                                true -> Hd = xaire_ident_str(al_car(Form)),
                                N = xaire_list_len(Form),
                                case ((Hd =:= "quote") andalso (N == 2)) of
                                    true -> xaire_ok(['imm-quote', al_nth(1, Form)]);
                                    false -> case ((Hd =:= "i") andalso (N == 2) andalso is_number(al_nth(1, Form))) of
                                        true -> xaire_ok(['imm-i', al_nth(1, Form)]);
                                        false -> case ((Hd =:= "f") andalso (N == 2)) of
                                            true -> xaire_parse_f_operand(al_nth(1, Form));
                                            false -> case ((Hd =:= "sym") andalso (N == 2)) of
                                                true -> V = al_nth(1, Form),
                                                case is_atom(V) of
                                                    true -> xaire_ok(['imm-sym', al_str(V)]);
                                                    false -> case is_list(V) of
                                                        true -> xaire_ok(['imm-sym', string:lowercase(V)]);
                                                        false -> xaire_err("invalid (sym ...)")
                                                    end
                                                end;
                                                false -> case ((Hd =:= "str") andalso (N == 2) andalso is_list(al_nth(1, Form))) of
                                                    true -> xaire_ok(['imm-str', al_nth(1, Form)]);
                                                    false -> case ((Hd =:= "data") andalso (N == 2)) of
                                                        true -> Lbl = xaire_ident_str(al_nth(1, Form)),
                                                        case (Lbl =:= nil orelse Lbl =:= []) of
                                                            true -> xaire_err("invalid (data ...)");
                                                            false -> xaire_ok(['imm-data', Lbl])
                                                        end;
                                                        false -> case ((Hd =:= "type") andalso (N == 2)) of
                                                            true -> Tr = xaire_parse_type(al_nth(1, Form)),
                                                            case al_truthy(xaire_err_p(Tr)) of
                                                                true -> Tr;
                                                                false -> xaire_ok(['imm-type', al_cdr(Tr)])
                                                            end;
                                                            false -> case ((Hd =:= "kind") andalso (N == 2)) of
                                                                true -> K = xaire_ident_str(al_nth(1, Form)),
                                                                case al_truthy(xaire_guard_kind_p(K)) of
                                                                    true -> xaire_ok(['imm-kind', K]);
                                                                    false -> xaire_err("unknown kind")
                                                                end;
                                                                false -> case ((Hd =:= "fact") andalso (N == 2)) of
                                                                    true -> Fr = xaire_parse_fact(al_nth(1, Form)),
                                                                    case al_truthy(xaire_err_p(Fr)) of
                                                                        true -> Fr;
                                                                        false -> xaire_ok(['imm-fact', al_cdr(Fr)])
                                                                    end;
                                                                    false -> case ((Hd =:= "v") orelse (Hd =:= "vec")) of
                                                                        true -> Tr_1 = xaire_parse_type(Form),
                                                                        case al_truthy(xaire_err_p(Tr_1)) of
                                                                            true -> Tr_1;
                                                                            false -> xaire_ok(['imm-type', al_cdr(Tr_1)])
                                                                        end;
                                                                        false -> xaire_err("malformed operand form")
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
                                false -> xaire_err("malformed operand")
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parses the edge-argument operand list of a block target reference.
% -spec xaire_parse_blk_ref_args(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_blk_ref_args(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_simple_op/1, Xs, Acc).

%% Parses a block target reference `bname` or `(bname arg...)` into a `blk-ref` AST node.
% -spec xaire_parse_blk_ref(any()) -> xaae_parse_res().
xaire_parse_blk_ref(Form) ->
    case (is_atom(Form) orelse is_list(Form)) of
        true -> Bn = xaire_ident_str(Form),
        case (Bn =:= nil orelse Bn =:= []) of
            true -> xaire_err("empty block ref");
            false -> xaire_ok(['blk-ref', Bn, nil])
        end;
        false -> case ((is_list(Form) andalso Form =/= []) andalso al_truthy(xaire_proper_list_p(Form))) of
            true -> Bn_1 = xaire_ident_str(al_car(Form)),
            case (Bn_1 =:= nil orelse Bn_1 =:= []) of
                true -> xaire_err("empty block ref");
                false ->
                    Ar = xaire_parse_blk_ref_args(al_cdr(Form), nil),
                    case al_truthy(xaire_err_p(Ar)) of
                        true -> Ar;
                        false -> xaire_ok(['blk-ref', Bn_1, al_cdr(Ar)])
                    end
            end;
            false -> xaire_err("malformed block ref")
        end
    end.

%% Parse `(blk name ...)` specially; avoid walking other operand lists twice.
% -spec xaire_parse_operand(any()) -> xaae_parse_res().
xaire_parse_operand(Form) ->
    case ((is_list(Form) andalso Form =/= []) andalso
        al_pairp(al_cdr(Form)) andalso
        (xaire_ident_str(al_car(Form)) =:= "blk") andalso
        al_truthy(xaire_proper_list_p(al_cdr(Form)))) of
        true -> xaire_parse_blk_ref(al_cdr(Form));
        false -> xaire_parse_simple_op(Form)
    end.

%% Tail-recursively parses a sequence of general AIR operands.
% -spec xaire_parse_op_list(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_op_list(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_operand/1, Xs, Acc).

%% Identifies memory, atomic, and SIMD load/store ops that accept an optional leading type operand.
% -spec xaire_op_takes_type0_p(string()) -> boolean().
xaire_op_takes_type0_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc") orelse
        (Op =:= "l.cas") orelse
        (Op =:= "l.xchg") orelse
        (Op =:= "l.xadd") orelse
        (Op =:= "v.load") orelse
        (Op =:= "v.store")).

%% Identifies call, closure, CPU, syscall, symbol-address, and trap ops whose first operand is a bare symbol name.
% -spec xaire_op_takes_sym0_p(string()) -> boolean().
xaire_op_takes_sym0_p(Op) ->
    ((Op =:= "call") orelse
        (Op =:= "call.u") orelse
        (Op =:= "call.rt") orelse
        (Op =:= "call.ext") orelse
        (Op =:= "call.ext.raw") orelse
        (Op =:= "tailcall") orelse
        (Op =:= "tailcall.u") orelse
        (Op =:= "tailcall.rt") orelse
        (Op =:= "h.clo.new") orelse
        (Op =:= "l.cpu.has") orelse
        (Op =:= "l.sys") orelse
        (Op =:= "l.sym.addr") orelse
        (Op =:= "trap")).

%% Tests whether a raw S-expression form is an explicit `(type ...)` wrapper or valid bare AIR type.
% -spec xaire_type_form_p(any()) -> boolean().
xaire_type_form_p(X) ->
    case case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xaire_proper_list_p(X)) of
                true ->
                    (xaire_ident_str(al_car(X)) =:= "type");
                false -> nil
            end;
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not al_truthy(xaire_err_p(xaire_parse_type(X))))
    end.

%% Parses a leading type operand (explicit `(type T)` or bare `T`) into an `imm-type` node.
% -spec xaire_parse_type_arg0(any()) -> xaae_parse_res().
xaire_parse_type_arg0(A0) ->
    case ((is_list(A0) andalso A0 =/= []) andalso
        al_truthy(xaire_proper_list_p(A0)) andalso
        (xaire_ident_str(al_car(A0)) =:= "type")) of
        true -> xaire_parse_simple_op(A0);
        false ->
            Tr = xaire_parse_type(A0),
            case al_truthy(xaire_err_p(Tr)) of
                true -> Tr;
                false -> xaire_ok(['imm-type', al_cdr(Tr)])
            end
    end.

%% Parses a leading bare symbol or string name as an `imm-sym` node, falling back to general operand parsing.
% -spec xaire_parse_sym_arg0(any()) -> xaae_parse_res().
xaire_parse_sym_arg0(A0) ->
    case (is_atom(A0) andalso (not (A0 =:= true))) of
        true -> S = al_str(A0),
        case (al_len(S) > 0) of
            true -> xaire_ok(['imm-sym', S]);
            false -> xaire_err("empty sym arg0")
        end;
        false -> case is_list(A0) of
            true -> case (al_len(A0) > 0) of
                true -> xaire_ok(['imm-sym', A0]);
                false -> xaire_err("empty str arg0")
            end;
            false -> xaire_parse_operand(A0)
        end
    end.

%% Parses the kind operand of `h.is` / `h.check` (bare kind or `(kind K)`), including `fix`, `nil`, `number`, and `list`.
% -spec xaire_parse_kind_arg0(any()) -> xaae_parse_res().
xaire_parse_kind_arg0(A0) ->
    case ((is_list(A0) andalso A0 =/= []) andalso
        al_truthy(xaire_proper_list_p(A0)) andalso
        (xaire_ident_str(al_car(A0)) =:= "kind")) of
        true -> xaire_parse_simple_op(A0);
        false ->
            K = xaire_ident_str(A0),
            case al_truthy(xaire_guard_kind_p(K)) of
                true -> xaire_ok(['imm-kind', K]);
                false -> xaire_err("unknown kind")
            end
    end.

%% Parses the fact operand of `h.refine` (bare fact or `(fact F)`) into an `imm-fact` node.
% -spec xaire_parse_fact_arg(any()) -> xaae_parse_res().
xaire_parse_fact_arg(A1) ->
    case ((is_list(A1) andalso A1 =/= []) andalso
        al_truthy(xaire_proper_list_p(A1)) andalso
        (xaire_ident_str(al_car(A1)) =:= "fact")) of
        true -> xaire_parse_simple_op(A1);
        false ->
            Fr = xaire_parse_fact(A1),
            case al_truthy(xaire_err_p(Fr)) of
                true -> Fr;
                false -> xaire_ok(['imm-fact', al_cdr(Fr)])
            end
    end.

%% Parses a `switch` / `h.case` dispatch key (nil, t, int, symbol, string, or tagged `(i|sym|str ...)`).
% -spec xaire_parse_sw_key(any()) -> xaae_parse_res().
xaire_parse_sw_key(K) ->
    case (K =:= nil orelse K =:= []) of
        true -> xaire_ok(['k-nil']);
        false -> case (K =:= true) of
            true -> xaire_ok(['k-t']);
            false -> case is_number(K) of
                true -> xaire_ok(['k-int', K]);
                false -> case is_atom(K) of
                    true -> xaire_ok(['k-sym', al_str(K)]);
                    false -> case is_list(K) of
                        true -> xaire_ok(['k-str', K]);
                        false -> case ((is_list(K) andalso K =/= []) andalso
                            al_truthy(xaire_proper_list_p(K)) andalso
                            (xaire_list_len(K) == 2)) of
                            true -> Hd = xaire_ident_str(al_car(K)),
                            case ((Hd =:= "i") andalso is_number(al_nth(1, K))) of
                                true -> xaire_ok(['k-int', al_nth(1, K)]);
                                false -> case (Hd =:= "sym") of
                                    true -> S = xaire_ident_str(al_nth(1, K)),
                                    case is_list(S) of
                                        true -> xaire_ok(['k-sym', S]);
                                        false -> xaire_err("invalid switch key")
                                    end;
                                    false -> case ((Hd =:= "str") andalso is_list(al_nth(1, K))) of
                                        true -> xaire_ok(['k-str', al_nth(1, K)]);
                                        false -> xaire_err("invalid switch key")
                                    end
                                end
                            end;
                            false -> xaire_err("invalid switch key")
                        end
                    end
                end
            end
        end
    end.

%% Distinguishes a single tagged switch key `(i|sym|str V)` from a grouped list of multiple keys sharing one arm.
% -spec xaire_sw_key_tag_list_p(any()) -> boolean().
xaire_sw_key_tag_list_p(K) ->
    case (is_list(K) andalso K =/= []) of
        true ->
            case al_truthy(xaire_proper_list_p(K)) of
                true ->
                    case (xaire_list_len(K) == 2) of
                        true ->
                            begin
                                Hd = xaire_ident_str(al_car(K)),
                                ((Hd =:= "i") orelse (Hd =:= "sym") orelse (Hd =:= "str"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Expands a multi-key arm `((k1 k2 ...) target)` into individual `sw-arm` nodes targeting the same block.
% -spec xaire_parse_sw_key_group(xaae_any_list(), any(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_sw_key_group(Ks, Bref, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xaire_ok(lists:reverse(Acc));
        false ->
            Kr = xaire_parse_sw_key(al_car(Ks)),
            case al_truthy(xaire_err_p(Kr)) of
                true -> Kr;
                false -> xaire_parse_sw_key_group(al_cdr(Ks), Bref, al_cons(['sw-arm', al_cdr(Kr), Bref], Acc))
            end
    end.

%% Parses a single `(key-or-keys target)` arm of a `switch` or `h.case` dispatch.
% -spec xaire_parse_sw_arm(any()) -> xaae_parse_res().
xaire_parse_sw_arm(Arm) ->
    case (not ((is_list(Arm) andalso Arm =/= []) andalso
        al_truthy(xaire_proper_list_p(Arm)) andalso
        (xaire_list_len(Arm) == 2))) of
        true -> xaire_err("malformed switch arm");
        false ->
            Kform = al_car(Arm),
            Br = xaire_parse_blk_ref(al_nth(1, Arm)),
            case al_truthy(xaire_err_p(Br)) of
                true -> Br;
                false -> case ((is_list(Kform) andalso Kform =/= []) andalso
                    al_truthy(xaire_proper_list_p(Kform)) andalso
                    (not al_truthy(xaire_sw_key_tag_list_p(Kform)))) of
                    true -> xaire_parse_sw_key_group(Kform, al_cdr(Br), nil);
                    false -> Kr = xaire_parse_sw_key(Kform),
                    case al_truthy(xaire_err_p(Kr)) of
                        true -> Kr;
                        false -> xaire_ok([['sw-arm', al_cdr(Kr), al_cdr(Br)]])
                    end
                end
            end
    end.

%% Parses switch arms in order and accumulates their flattened keys in reverse for a single final reversal.
% -spec xaire_parse_sw_arms(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_sw_arms(Xs, RevArms) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_ok(lists:reverse(RevArms));
        false ->
            Ar = xaire_parse_sw_arm(al_car(Xs)),
            case al_truthy(xaire_err_p(Ar)) of
                true -> Ar;
                false -> xaire_parse_sw_arms(al_cdr(Xs), xaire_rev_append(al_cdr(Ar), RevArms))
            end
    end.

%% Checks whether every element of a list has the 2-element shape of a switch arm.
% -spec xaire_all_sw_arms_p(xaae_any_list()) -> boolean().
xaire_all_sw_arms_p(Xs) ->
    xaire_list_every(
        fun(X) -> case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xaire_proper_list_p(X)) of true -> (xaire_list_len(X) == 2); false -> nil end;
                false -> nil
            end end,
        Xs
    ).

%% Detects grouped `((k1 b1) (k2 b2) ...)` switch-arm syntax without misclassifying a tagged `(i|sym|str ...)` operand.
% -spec xaire_grouped_sw_arms_p(any()) -> boolean().
xaire_grouped_sw_arms_p(R1) ->
    case (R1 =:= nil orelse R1 =:= []) of
        true -> true;
        false -> case ((is_list(R1) andalso R1 =/= []) andalso
            al_truthy(xaire_proper_list_p(R1)) andalso
            al_truthy(xaire_all_sw_arms_p(R1))) of
            true -> A0 = al_car(R1),
            Hd = xaire_ident_str(al_car(A0)),
            (((not (Hd =:= "i")) andalso (not (Hd =:= "sym")) andalso (not (Hd =:= "str"))) orelse
                al_pairp(al_nth(1, A0)));
            false -> nil
        end
    end.

%% Recognizes a `(default target)` clause in `switch` and `h.case`.
% -spec xaire_default_clause_p(any()) -> boolean().
xaire_default_clause_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xaire_proper_list_p(X)) of
                true ->
                    ((xaire_list_len(X) == 2) andalso (xaire_ident_str(al_car(X)) =:= "default"));
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes head tags of structured operands (i, f, sym, str, data, type, kind, fact, blk) to disambiguate flat `h.case` arms.
% -spec xaire_op_tag_hd_p(any()) -> boolean().
xaire_op_tag_hd_p(Hd) ->
    ((Hd =:= "i") orelse
        (Hd =:= "f") orelse
        (Hd =:= "sym") orelse
        (Hd =:= "str") orelse
        (Hd =:= "data") orelse
        (Hd =:= "type") orelse
        (Hd =:= "kind") orelse
        (Hd =:= "fact") orelse
        (Hd =:= "blk")).

%% Parses ungrouped `h.case` tail entries supporting `(default ...)`, `(key target)` arms, and bare trailing default targets.
% -spec xaire_parse_hcase_flat(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_hcase_flat(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_ok(Acc);
        false ->
            X = al_car(Xs),
            Rem = al_cdr(Xs),
            case ((is_list(X) andalso X =/= []) andalso
                al_truthy(xaire_proper_list_p(X)) andalso
                (xaire_list_len(X) == 2)) of
                true -> Hd = xaire_ident_str(al_car(X)),
                X1 = al_nth(1, X),
                case (Hd =:= "default") of
                    true -> Dr = xaire_parse_blk_ref(X1),
                    case al_truthy(xaire_err_p(Dr)) of
                        true -> Dr;
                        false -> xaire_parse_hcase_flat(Rem, xaire_append(Acc, [al_cdr(Dr)]))
                    end;
                    false -> case (al_truthy(xaire_op_tag_hd_p(Hd)) andalso (not (is_list(X1) andalso X1 =/= []))) of
                        true -> Or1 = xaire_parse_operand(X),
                        case al_truthy(xaire_err_p(Or1)) of
                            true -> Or1;
                            false -> xaire_parse_hcase_flat(Rem, xaire_append(Acc, [al_cdr(Or1)]))
                        end;
                        false -> Ar = xaire_parse_sw_arm(X),
                        case al_truthy(xaire_err_p(Ar)) of
                            true -> Ar;
                            false -> xaire_parse_hcase_flat(Rem, xaire_append(Acc, al_cdr(Ar)))
                        end
                    end
                end;
                false -> case ((Rem =:= nil orelse Rem =:= []) andalso (is_atom(X) orelse is_list(X))) of
                    true -> Dr_1 = xaire_parse_blk_ref(X),
                    case al_truthy(xaire_err_p(Dr_1)) of
                        true -> Dr_1;
                        false -> xaire_parse_hcase_flat(Rem, xaire_append(Acc, [al_cdr(Dr_1)]))
                    end;
                    false -> Or1_1 = xaire_parse_operand(X),
                    case al_truthy(xaire_err_p(Or1_1)) of
                        true -> Or1_1;
                        false -> xaire_parse_hcase_flat(Rem, xaire_append(Acc, [al_cdr(Or1_1)]))
                    end
                end
            end
    end.

%% Parses the arm list and optional `(default ...)` clause of an `h.case` instruction or terminator.
% -spec xaire_parse_hcase_tail(xaae_any_list()) -> xaae_parse_res().
xaire_parse_hcase_tail(Rest) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> xaire_ok(nil);
        false ->
            R1 = al_car(Rest),
            Tail = al_cdr(Rest),
            case (al_truthy(xaire_grouped_sw_arms_p(R1)) andalso
                ((Tail =:= nil orelse Tail =:= []) orelse al_truthy(xaire_default_clause_p(al_car(Tail))))) of
                true ->
                    Ar = xaire_parse_sw_arms(R1, nil),
                    case al_truthy(xaire_err_p(Ar)) of
                        true -> Ar;
                        false -> case (Tail =:= nil orelse Tail =:= []) of
                            true -> xaire_ok(al_cdr(Ar));
                            false -> Dr = xaire_parse_blk_ref(al_nth(1, al_car(Tail))),
                            Rr = xaire_parse_op_list(al_cdr(Tail), nil),
                            case al_truthy(xaire_err_p(Dr)) of
                                true -> Dr;
                                false -> case al_truthy(xaire_err_p(Rr)) of
                                    true -> Rr;
                                    false -> xaire_ok(xaire_append(al_cdr(Ar), al_cons(al_cdr(Dr), al_cdr(Rr))))
                                end
                            end
                        end
                    end;
                false -> xaire_parse_hcase_flat(Rest, nil)
            end
    end.

%% Parses a leading type operand followed by ordinary operands for typed AIR-L instructions.
% -spec xaire_parse_typed0_rest(any(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_typed0_rest(A0, Rest) ->
    R0 = xaire_parse_type_arg0(A0),
    case al_truthy(xaire_err_p(R0)) of
        true -> R0;
        false ->
            Rr = xaire_parse_op_list(Rest, nil),
            case al_truthy(xaire_err_p(Rr)) of
                true -> Rr;
                false -> xaire_ok(al_cons(al_cdr(R0), al_cdr(Rr)))
            end
    end.

%% Parses a leading symbol operand followed by ordinary operands for named-target instructions.
% -spec xaire_parse_sym0_rest(any(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_sym0_rest(A0, Rest) ->
    R0 = xaire_parse_sym_arg0(A0),
    case al_truthy(xaire_err_p(R0)) of
        true -> R0;
        false ->
            Rr = xaire_parse_op_list(Rest, nil),
            case al_truthy(xaire_err_p(Rr)) of
                true -> Rr;
                false -> xaire_ok(al_cons(al_cdr(R0), al_cdr(Rr)))
            end
    end.

%% Dispatches op-specific argument parsing rules (types, symbols, kinds, facts, TC slots, predicates, and `h.case`).
% -spec xaire_parse_op_args(string(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_op_args(Op, RawArgs) ->
    case (RawArgs =:= nil orelse RawArgs =:= []) of
        true -> xaire_ok(nil);
        false ->
            A0 = al_car(RawArgs),
            Rest = al_cdr(RawArgs),
            N = xaire_list_len(RawArgs),
            case al_truthy(xaire_op_takes_type0_p(Op)) of
                true -> case al_truthy(xaire_type_form_p(A0)) of
                    true -> xaire_parse_typed0_rest(A0, Rest);
                    false -> xaire_parse_op_list(RawArgs, nil)
                end;
                false -> case ((Op =:= "l.tc.load") orelse (Op =:= "l.tc.store")) of
                    true -> case ((((Op =:= "l.tc.load") andalso (N >= 2)) orelse ((Op =:= "l.tc.store") andalso (N >= 3))) andalso
                        al_truthy(xaire_type_form_p(A0))) of
                        true ->
                            R0 = xaire_parse_type_arg0(A0),
                            R1 = xaire_parse_sym_arg0(al_car(Rest)),
                            Rr = xaire_parse_op_list(al_cdr(Rest), nil),
                            case al_truthy(xaire_err_p(R0)) of
                                true -> R0;
                                false -> case al_truthy(xaire_err_p(R1)) of
                                    true -> R1;
                                    false -> case al_truthy(xaire_err_p(Rr)) of
                                        true -> Rr;
                                        false -> xaire_ok([al_cdr(R0) | al_cons(al_cdr(R1), al_cdr(Rr))])
                                    end
                                end
                            end;
                        false -> xaire_parse_sym0_rest(A0, Rest)
                    end;
                    false -> case ((Op =:= "l.store.wb") andalso (N == 4) andalso al_truthy(xaire_type_form_p(A0))) of
                        true -> xaire_parse_typed0_rest(A0, Rest);
                        false -> case (((Op =:= "l.zext") orelse
                                (Op =:= "l.sext") orelse
                                (Op =:= "l.trunc") orelse
                                (Op =:= "l.bitcast") orelse
                                (Op =:= "v.broadcast") orelse
                                (Op =:= "v.movemask") orelse
                                (Op =:= "v.widen")) andalso
                            (N == 2) andalso
                            al_truthy(xaire_type_form_p(A0))) of
                            true -> xaire_parse_typed0_rest(A0, Rest);
                            false -> case ((Op =:= "v.extract") andalso (N == 3) andalso al_truthy(xaire_type_form_p(A0))) of
                                true -> xaire_parse_typed0_rest(A0, Rest);
                                false -> case al_truthy(xaire_op_takes_sym0_p(Op)) of
                                    true -> xaire_parse_sym0_rest(A0, Rest);
                                    false -> case ((Op =:= "h.is") orelse (Op =:= "h.check")) of
                                        true -> R0_1 = xaire_parse_kind_arg0(A0),
                                        Rr_1 = xaire_parse_op_list(Rest, nil),
                                        case al_truthy(xaire_err_p(R0_1)) of
                                            true -> R0_1;
                                            false -> case al_truthy(xaire_err_p(Rr_1)) of
                                                true -> Rr_1;
                                                false -> xaire_ok(al_cons(al_cdr(R0_1), al_cdr(Rr_1)))
                                            end
                                        end;
                                        false -> case ((Op =:= "h.refine") andalso (N == 2)) of
                                            true -> R0_2 = xaire_parse_operand(A0),
                                            R1_1 = xaire_parse_fact_arg(al_nth(1, RawArgs)),
                                            case al_truthy(xaire_err_p(R0_2)) of
                                                true -> R0_2;
                                                false -> case al_truthy(xaire_err_p(R1_1)) of
                                                    true -> R1_1;
                                                    false -> xaire_ok([al_cdr(R0_2), al_cdr(R1_1)])
                                                end
                                            end;
                                            false -> case ((Op =:= "h.catch.enter") andalso (N == 1)) of
                                                true -> Br1 = case ((is_list(A0) andalso A0 =/= []) andalso
                                                    al_truthy(xaire_proper_list_p(A0)) andalso
                                                    (xaire_ident_str(al_car(A0)) =:= "blk")) of
                                                    true -> xaire_parse_blk_ref(al_cdr(A0));
                                                    false -> xaire_parse_blk_ref(A0)
                                                end,
                                                case al_truthy(xaire_err_p(Br1)) of
                                                    true -> Br1;
                                                    false -> xaire_ok([al_cdr(Br1)])
                                                end;
                                                false -> case ((Op =:= "l.fcmp") andalso
                                                    (N == 3) andalso
                                                    (is_atom(A0) orelse
                                                        is_list(A0) orelse
                                                        ((is_list(A0) andalso A0 =/= []) andalso
                                                            al_truthy(xaire_proper_list_p(A0)) andalso
                                                            (xaire_ident_str(al_car(A0)) =:= "sym")))) of
                                                    true -> xaire_parse_sym0_rest(A0, Rest);
                                                    false -> case ((Op =:= "v.reduce") andalso
                                                        ((N == 2) orelse (N == 3)) andalso
                                                        (is_atom(A0) orelse
                                                            is_list(A0) orelse
                                                            ((is_list(A0) andalso A0 =/= []) andalso
                                                                al_truthy(xaire_proper_list_p(A0)) andalso
                                                                (xaire_ident_str(al_car(A0)) =:= "sym")))) of
                                                        true -> xaire_parse_sym0_rest(A0, Rest);
                                                        false -> case ((Op =:= "l.fence") andalso (N == 1) andalso is_atom(A0)) of
                                                            true -> xaire_ok([['imm-sym', al_str(A0)]]);
                                                            false -> case ((Op =:= "h.struct.new") orelse ((Op =:= "h.struct.get") andalso (N == 3))) of
                                                                true -> K0 = xaire_ident_str(A0),
                                                                case (is_list(K0) andalso (not al_null(xaire_kind_info(K0)))) of
                                                                    true ->
                                                                        Rr_2 = xaire_parse_op_list(Rest, nil),
                                                                        case al_truthy(xaire_err_p(Rr_2)) of
                                                                            true -> Rr_2;
                                                                            false -> xaire_ok(al_cons(['imm-kind', K0], al_cdr(Rr_2)))
                                                                        end;
                                                                    false -> xaire_parse_op_list(RawArgs, nil)
                                                                end;
                                                                false -> case (Op =:= "h.case") of
                                                                    true -> R0_3 = xaire_parse_operand(A0),
                                                                    Rr_3 = xaire_parse_hcase_tail(Rest),
                                                                    case al_truthy(xaire_err_p(R0_3)) of
                                                                        true -> R0_3;
                                                                        false -> case al_truthy(xaire_err_p(Rr_3)) of
                                                                            true -> Rr_3;
                                                                            false -> xaire_ok(al_cons(al_cdr(R0_3), al_cdr(Rr_3)))
                                                                        end
                                                                    end;
                                                                    false -> xaire_parse_op_list(RawArgs, nil)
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

%% Identifies trailing instruction metadata clauses: `facts`, `src`, `ord`, `reuse`, `cap`, `eff`, `attr`.
% -spec xaire_clause_head_p(any()) -> boolean().
xaire_clause_head_p(X) ->
    case ((is_list(X) andalso X =/= []) andalso al_truthy(xaire_proper_list_p(X))) of
        true ->
            Hd = xaire_ident_str(al_car(X)),
            ((Hd =:= "facts") orelse
                (Hd =:= "src") orelse
                (Hd =:= "ord") orelse
                (Hd =:= "reuse") orelse
                (Hd =:= "cap") orelse
                (Hd =:= "eff") orelse
                (Hd =:= "attr"));
        false -> nil
    end.

%% Peels recognized trailing metadata clauses off a reversed argument list, preserving operand order.
% -spec xaire_split_tail_clauses(xaae_any_list(), xaae_any_list()) -> {xaae_any_list(), xaae_any_list()}.
xaire_split_tail_clauses(RevXs, Clauses) ->
    case ((is_list(RevXs) andalso RevXs =/= []) andalso al_truthy(xaire_clause_head_p(al_car(RevXs)))) of
        true -> xaire_split_tail_clauses(al_cdr(RevXs), al_cons(al_car(RevXs), Clauses));
        false -> al_cons(lists:reverse(RevXs), Clauses)
    end.

%% Parses trailing metadata clauses into `(facts src attrs)` for instructions and terminators.
% -spec xaire_parse_clauses(xaae_any_list(), xaae_any_list(), any(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_clauses(Xs, Facts, Src, Attrs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_ok([Facts, Src, lists:reverse(Attrs)]);
        false ->
            Cl = al_car(Xs),
            case (not ((is_list(Cl) andalso Cl =/= []) andalso al_truthy(xaire_proper_list_p(Cl)))) of
                true -> xaire_err("malformed trailing clause");
                false ->
                    Hd = xaire_ident_str(al_car(Cl)),
                    case (Hd =:= "facts") of
                        true -> Fr = xaire_parse_facts_loop(al_cdr(Cl), nil),
                        case al_truthy(xaire_err_p(Fr)) of
                            true -> Fr;
                            false -> xaire_parse_clauses(al_cdr(Xs), xaire_append(Facts, al_cdr(Fr)), Src, Attrs)
                        end;
                        false -> case (Hd =:= "src") of
                            true -> xaire_parse_clauses(al_cdr(Xs), Facts, al_nth(1, Cl), Attrs);
                            false -> case (Hd =:= "ord") of
                                true -> xaire_parse_clauses(al_cdr(Xs), Facts, Src, al_cons(["ord", xaire_ident_str(al_nth(1, Cl))], Attrs));
                                false -> case (Hd =:= "reuse") of
                                    true -> Rv = case (xaire_list_len(Cl) == 2) of
                                        true -> al_nth(1, Cl);
                                        false -> true
                                    end,
                                    xaire_parse_clauses(
                                        al_cdr(Xs),
                                        Facts,
                                        Src,
                                        al_cons(["reuse", (not (Rv =:= nil orelse Rv =:= []))], Attrs)
                                    );
                                    false -> case (Hd =:= "attr") of
                                        true -> xaire_parse_clauses(
                                            al_cdr(Xs),
                                            Facts,
                                            Src,
                                            al_cons([xaire_ident_str(al_nth(1, Cl)), al_nth(2, Cl)], Attrs)
                                        );
                                        false -> xaire_parse_clauses(al_cdr(Xs), Facts, Src, Attrs)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Parses one SSA destination binding as `name` (default val) or `(name type)`.
% -spec xaire_parse_dst_spec(any()) -> xaae_parse_res().
xaire_parse_dst_spec(Spec) ->
    case (is_atom(Spec) orelse is_list(Spec)) of
        true -> Nm = xaire_val_ident_str(Spec),
        case (Nm =:= nil orelse Nm =:= []) of
            true -> xaire_err("invalid dst name");
            false -> xaire_ok([Nm, "val"])
        end;
        false -> case ((is_list(Spec) andalso Spec =/= []) andalso
            al_truthy(xaire_proper_list_p(Spec)) andalso
            (xaire_list_len(Spec) == 2)) of
            true -> Nm_1 = xaire_val_ident_str(al_car(Spec)),
            Tr = xaire_parse_type(al_nth(1, Spec)),
            case (Nm_1 =:= nil orelse Nm_1 =:= []) of
                true -> xaire_err("invalid dst name");
                false -> case al_truthy(xaire_err_p(Tr)) of
                    true -> Tr;
                    false -> xaire_ok([Nm_1, al_cdr(Tr)])
                end
            end;
            false -> xaire_err("malformed dst spec")
        end
    end.

%% Parses a list of SSA destination specifications for multi-result instructions.
% -spec xaire_parse_dsts_loop(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_dsts_loop(Xs, Acc) ->
    xaire_parse_map_loop(fun xaire_parse_dst_spec/1, Xs, Acc).

%% Disambiguates a single typed destination `(x i64)` from a 2-destination list `(x y)` where `y` is not a type.
% -spec xaire_single_typed_dst_p(any()) -> boolean().
xaire_single_typed_dst_p(DstForm) ->
    case (is_list(DstForm) andalso DstForm =/= []) of
        true ->
            case al_truthy(xaire_proper_list_p(DstForm)) of
                true ->
                    ((xaire_list_len(DstForm) == 2) andalso
                        (not al_null(xaire_val_ident_str(al_car(DstForm)))) andalso
                        (not al_truthy(xaire_err_p(xaire_parse_type(al_nth(1, DstForm))))));
                false -> nil
            end;
        false -> nil
    end.

%% Parses the LHS destination specification of `(= dsts (op ...))` (empty, single bare/typed, or multi-result list).
% -spec xaire_parse_dsts(any()) -> xaae_parse_res().
xaire_parse_dsts(DstForm) ->
    case (DstForm =:= nil orelse DstForm =:= []) of
        true -> xaire_ok(nil);
        false -> case is_atom(DstForm) of
            true -> Nm = xaire_val_ident_str(DstForm),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xaire_err("invalid dst");
                false -> xaire_ok([[Nm, "val"]])
            end;
            false -> case al_truthy(xaire_single_typed_dst_p(DstForm)) of
                true -> Tr = xaire_parse_type(al_nth(1, DstForm)),
                xaire_ok([[xaire_val_ident_str(al_car(DstForm)), al_cdr(Tr)]]);
                false -> case ((is_list(DstForm) andalso DstForm =/= []) andalso al_truthy(xaire_proper_list_p(DstForm))) of
                    true -> xaire_parse_dsts_loop(DstForm, nil);
                    false -> xaire_err("malformed dst list")
                end
            end
        end
    end.

%% Cache the opcode for case dispatch while retaining the spelling for traps and sub-operations.
% local
% -spec xaire_inst_tag(any(), string() | nil) -> any().
xaire_inst_tag(Head, Op) ->
    case is_atom(Head) of
        true -> Head;
        false -> case (Op =:= nil orelse Op =:= []) of
            true -> nil;
            false -> Tag = al_sym(Op),
            case (al_str(Tag) =:= Op) of
                true -> Tag;
                false -> nil
            end
        end
    end.

%% Parses a non-terminator AIR instruction (`(= dsts (op ...))` or void `(op ...)`) with trailing clauses.
% -spec xaire_parse_inst(any()) -> xaae_parse_res().
xaire_parse_inst(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xaire_proper_list_p(Form)))) of
        true -> xaire_err("malformed instruction");
        false ->
            Hd = xaire_ident_str(al_car(Form)),
            case (Hd =:= "=") of
                true ->
                    case (xaire_list_len(Form) < 3) of
                        true -> xaire_err("(= dst (op ...)) requires dst and op");
                        false ->
                            Dr = xaire_parse_dsts(al_nth(1, Form)),
                            Opform = al_nth(2, Form),
                            Clauses = al_cdr(al_cdr(al_cdr(Form))),
                            case al_truthy(xaire_err_p(Dr)) of
                                true -> Dr;
                                false -> case (not ((is_list(Opform) andalso Opform =/= []) andalso al_truthy(xaire_proper_list_p(Opform)))) of
                                    true -> xaire_err("expected (op ...) in =");
                                    false -> Op = xaire_ident_str(al_car(Opform)),
                                    Ar = case (Op =:= nil orelse Op =:= []) of
                                        true -> xaire_err("empty op");
                                        false -> xaire_parse_op_args(Op, al_cdr(Opform))
                                    end,
                                    Cr = xaire_parse_clauses(Clauses, nil, nil, nil),
                                    case al_truthy(xaire_err_p(Ar)) of
                                        true -> Ar;
                                        false -> case al_truthy(xaire_err_p(Cr)) of
                                            true -> Cr;
                                            false -> Ci = al_cdr(Cr),
                                            xaire_ok(
                                                [
                                                    xaire_inst_tag(al_car(Opform), Op),
                                                    al_cdr(Dr),
                                                    Op,
                                                    al_cdr(Ar),
                                                    al_nth(0, Ci),
                                                    al_nth(1, Ci),
                                                    al_nth(2, Ci)
                                                ]
                                            )
                                        end
                                    end
                                end
                            end
                    end;
                false ->
                    Split = xaire_split_tail_clauses(lists:reverse(al_cdr(Form)), nil),
                    RawArgs = al_car(Split),
                    Clauses_1 = al_cdr(Split),
                    Ar_1 = case (Hd =:= nil orelse Hd =:= []) of
                        true -> xaire_err("empty op");
                        false -> xaire_parse_op_args(Hd, RawArgs)
                    end,
                    Cr_1 = xaire_parse_clauses(Clauses_1, nil, nil, nil),
                    case al_truthy(xaire_err_p(Ar_1)) of
                        true -> Ar_1;
                        false -> case al_truthy(xaire_err_p(Cr_1)) of
                            true -> Cr_1;
                            false -> Ci_1 = al_cdr(Cr_1),
                            xaire_ok(
                                [
                                    xaire_inst_tag(al_car(Form), Hd),
                                    nil,
                                    Hd,
                                    al_cdr(Ar_1),
                                    al_nth(0, Ci_1),
                                    al_nth(1, Ci_1),
                                    al_nth(2, Ci_1)
                                ]
                            )
                        end
                    end
            end
    end.

%% Splits flat ungrouped `switch` arms from the mandatory `(default target)` clause.
% -spec xaire_split_switch_flat(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_split_switch_flat(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_err("switch missing (default ...)");
        false -> case al_truthy(xaire_default_clause_p(al_car(Xs))) of
            true -> xaire_ok([lists:reverse(Acc), al_car(Xs), al_cdr(Xs)]);
            false -> xaire_split_switch_flat(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Parses a block terminator (`br`, `jump`, `switch`, `ret`, `tailcall*`, `h.catch-ret`, `trap`, `h.case`, `unreachable`).
% -spec xaire_parse_term(any()) -> xaae_parse_res().
xaire_parse_term(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso al_truthy(xaire_proper_list_p(Form)))) of
        true -> xaire_err("malformed terminator");
        false ->
            Op = xaire_ident_str(al_car(Form)),
            case (Op =:= nil orelse Op =:= []) of
                true -> xaire_err("empty terminator op");
                false -> case (Op =:= "br") of
                    true -> Raw = al_cdr(Form),
                    case (xaire_list_len(Raw) < 3) of
                        true -> xaire_err("br requires cond and 2 targets");
                        false ->
                            Cnd = xaire_parse_operand(al_nth(0, Raw)),
                            B1 = xaire_parse_blk_ref(al_nth(1, Raw)),
                            B2 = xaire_parse_blk_ref(al_nth(2, Raw)),
                            Cr = xaire_parse_clauses(al_cdr(al_cdr(al_cdr(Raw))), nil, nil, nil),
                            case al_truthy(xaire_err_p(Cnd)) of
                                true -> Cnd;
                                false -> case al_truthy(xaire_err_p(B1)) of
                                    true -> B1;
                                    false -> case al_truthy(xaire_err_p(B2)) of
                                        true -> B2;
                                        false -> case al_truthy(xaire_err_p(Cr)) of
                                            true -> Cr;
                                            false -> xaire_ok([xaire_inst_tag(al_car(Form), Op), Op, [al_cdr(Cnd), al_cdr(B1), al_cdr(B2)]])
                                        end
                                    end
                                end
                            end
                    end;
                    false -> case (Op =:= "jump") of
                        true -> Raw_1 = al_cdr(Form),
                        case (Raw_1 =:= nil orelse Raw_1 =:= []) of
                            true -> xaire_err("jump requires target");
                            false ->
                                Split = xaire_split_tail_clauses(lists:reverse(al_cdr(Raw_1)), nil),
                                Ra = al_cons(al_car(Raw_1), al_car(Split)),
                                Cr_1 = xaire_parse_clauses(al_cdr(Split), nil, nil, nil),
                                Br1 = case ((xaire_list_len(Ra) == 1) andalso al_pairp(al_car(Ra))) of
                                    true -> xaire_parse_blk_ref(al_car(Ra));
                                    false ->
                                        Bn = xaire_ident_str(al_car(Ra)),
                                        Ar = xaire_parse_blk_ref_args(al_cdr(Ra), nil),
                                        case (Bn =:= nil orelse Bn =:= []) of
                                            true -> xaire_err("invalid jump target");
                                            false -> case al_truthy(xaire_err_p(Ar)) of
                                                true -> Ar;
                                                false -> xaire_ok(['blk-ref', Bn, al_cdr(Ar)])
                                            end
                                        end
                                end,
                                case al_truthy(xaire_err_p(Br1)) of
                                    true -> Br1;
                                    false -> case al_truthy(xaire_err_p(Cr_1)) of
                                        true -> Cr_1;
                                        false -> xaire_ok([xaire_inst_tag(al_car(Form), Op), Op, [al_cdr(Br1)], al_nth(2, al_cdr(Cr_1))])
                                    end
                                end
                        end;
                        false -> case (Op =:= "switch") of
                            true -> Raw_2 = al_cdr(Form),
                            case (xaire_list_len(Raw_2) < 2) of
                                true -> xaire_err("switch requires value, arms, default");
                                false ->
                                    Vr = xaire_parse_operand(al_car(Raw_2)),
                                    Rest = al_cdr(Raw_2),
                                    case al_truthy(xaire_err_p(Vr)) of
                                        true -> Vr;
                                        false ->
                                            R1 = al_car(Rest),
                                            case (al_truthy(xaire_grouped_sw_arms_p(R1)) andalso
                                                (xaire_list_len(Rest) >= 2) andalso
                                                al_truthy(xaire_default_clause_p(al_nth(1, Rest)))) of
                                                true ->
                                                    Ar_1 = xaire_parse_sw_arms(R1, nil),
                                                    Dr = xaire_parse_blk_ref(al_nth(1, al_nth(1, Rest))),
                                                    case al_truthy(xaire_err_p(Ar_1)) of
                                                        true -> Ar_1;
                                                        false -> case al_truthy(xaire_err_p(Dr)) of
                                                            true -> Dr;
                                                            false -> xaire_ok(
                                                                [
                                                                    xaire_inst_tag(al_car(Form), Op),
                                                                    Op,
                                                                    al_cons(al_cdr(Vr), xaire_append(al_cdr(Ar_1), [al_cdr(Dr)]))
                                                                ]
                                                            )
                                                        end
                                                    end;
                                                false ->
                                                    Sr = xaire_split_switch_flat(Rest, nil),
                                                    case al_truthy(xaire_err_p(Sr)) of
                                                        true -> Sr;
                                                        false ->
                                                            Si = al_cdr(Sr),
                                                            Ar_2 = xaire_parse_sw_arms(al_nth(0, Si), nil),
                                                            Dr_1 = xaire_parse_blk_ref(al_nth(1, al_nth(1, Si))),
                                                            case al_truthy(xaire_err_p(Ar_2)) of
                                                                true -> Ar_2;
                                                                false -> case al_truthy(xaire_err_p(Dr_1)) of
                                                                    true -> Dr_1;
                                                                    false -> xaire_ok(
                                                                        [
                                                                            xaire_inst_tag(al_car(Form), Op),
                                                                            Op,
                                                                            al_cons(al_cdr(Vr), xaire_append(al_cdr(Ar_2), [al_cdr(Dr_1)]))
                                                                        ]
                                                                    )
                                                                end
                                                            end
                                                    end
                                            end
                                    end
                            end;
                            false -> Split_1 = xaire_split_tail_clauses(lists:reverse(al_cdr(Form)), nil),
                            Ar_3 = xaire_parse_op_args(Op, al_car(Split_1)),
                            Cr_2 = xaire_parse_clauses(al_cdr(Split_1), nil, nil, nil),
                            case al_truthy(xaire_err_p(Ar_3)) of
                                true -> Ar_3;
                                false -> case al_truthy(xaire_err_p(Cr_2)) of
                                    true -> Cr_2;
                                    false -> xaire_ok([xaire_inst_tag(al_car(Form), Op), Op, al_cdr(Ar_3), al_nth(2, al_cdr(Cr_2))])
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parses a block's instruction sequence and final terminator, rejecting empty blocks without a terminator.
% -spec xaire_parse_blk_body(xaae_any_list(), xaae_any_list()) -> xaae_parse_res().
xaire_parse_blk_body(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xaire_err("block missing terminator");
        false -> case al_null(al_cdr(Xs)) of
            true -> Tr = xaire_parse_term(al_car(Xs)),
            case al_truthy(xaire_err_p(Tr)) of
                true -> Tr;
                false -> xaire_ok(al_cons(lists:reverse(Acc), al_cdr(Tr)))
            end;
            false -> Ir = xaire_parse_inst(al_car(Xs)),
            case al_truthy(xaire_err_p(Ir)) of
                true -> Ir;
                false -> xaire_parse_blk_body(al_cdr(Xs), al_cons(al_cdr(Ir), Acc))
            end
        end
    end.

%% Parses `(block name (params...) [(attrs ...)] insts... term)` into a `blk` record with a vector of instructions.
% -spec xaire_parse_block(any()) -> xaae_parse_res().
xaire_parse_block(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xaire_proper_list_p(Form)) andalso
        (xaire_list_len(Form) >= 4))) of
        true -> xaire_err("malformed block");
        false ->
            Hd = xaire_ident_str(al_car(Form)),
            Bname = xaire_ident_str(al_nth(1, Form)),
            Pforms = al_nth(2, Form),
            Rest = al_cdr(al_cdr(al_cdr(Form))),
            case (not (Hd =:= "block")) of
                true -> xaire_err("expected (block ...)");
                false -> case (Bname =:= nil orelse Bname =:= []) of
                    true -> xaire_err("invalid block name");
                    false -> case (not al_truthy(xaire_proper_list_p(Pforms))) of
                        true -> xaire_err("block params must be list");
                        false -> Pr = xaire_parse_params_loop(Pforms, nil),
                        case al_truthy(xaire_err_p(Pr)) of
                            true -> Pr;
                            false ->
                                HasAttrs = case (is_list(Rest) andalso Rest =/= []) of
                                    true ->
                                        case al_pairp(al_car(Rest)) of
                                            true ->
                                                case al_truthy(xaire_proper_list_p(al_car(Rest))) of
                                                    true ->
                                                        (xaire_ident_str(al_car(al_car(Rest))) =:= "attrs");
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end,
                                Body = case al_truthy(HasAttrs) of
                                    true -> al_cdr(Rest);
                                    false -> Rest
                                end,
                                Br1 = xaire_parse_blk_body(Body, nil),
                                case al_truthy(xaire_err_p(Br1)) of
                                    true -> Br1;
                                    false -> xaire_ok([blk, Bname, al_cdr(Pr), xaire_list_to_vec(al_car(al_cdr(Br1))), al_cdr(al_cdr(Br1))])
                                end
                        end
                    end
                end
            end
    end.

%% Records declared parameter types into a function's `valtypes` map for width-sensitive AIR-L ops.
% -spec xaire_reg_params_types(xaae_any_list(), xaae_str_map()) -> xaae_str_map().
xaire_reg_params_types(Params, Valtypes) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Valtypes;
        false ->
            P = al_car(Params),
            xaire_reg_params_types(al_cdr(Params), al_put(Valtypes, al_nth(0, P), al_nth(1, P)))
    end.

%% Records declared SSA destination types into a function's `valtypes` map.
% -spec xaire_reg_dsts_types(xaae_any_list(), string(), xaae_any_list(), xaae_str_map()) -> xaae_str_map().
xaire_reg_dsts_types(Dsts, Op, Args, Valtypes) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Valtypes;
        false ->
            D = al_car(Dsts),
            Dname = al_nth(0, D),
            _Th1 = D,
            _Th2 = al_nth(1, _Th1),
            _Th3 = al_put(Valtypes, Dname, _Th2),
            xaire_reg_dsts_types(al_cdr(Dsts), Op, Args, _Th3)
    end.

%% Walks a block's instruction vector to register all SSA destination types in `valtypes`.
% -spec xaire_reg_insts_types(xaae_any_vec(), integer(), integer(), xaae_str_map()) -> xaae_str_map().
xaire_reg_insts_types(Insts, I, N, Valtypes) ->
    case (I >= N) of
        true -> Valtypes;
        false ->
            Ins = al_at(Insts, I),
            xaire_reg_insts_types(
                Insts,
                al_wrap((I + 1)),
                N,
                xaire_reg_dsts_types(al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), Valtypes)
            )
    end.

%% Parses all basic blocks of a function into a block list, tracking the entry block name and accumulated `valtypes`.
% -spec xaire_parse_blocks_loop(xaae_any_list(), xaae_any_list(), any(), xaae_str_map()) -> xaae_parse_res().
xaire_parse_blocks_loop(Bforms, BlksRev, FirstBlk, Valtypes) ->
    case (Bforms =:= nil orelse Bforms =:= []) of
        true -> xaire_ok([lists:reverse(BlksRev), FirstBlk, Valtypes]);
        false ->
            Br1 = xaire_parse_block(al_car(Bforms)),
            case al_truthy(xaire_err_p(Br1)) of
                true -> Br1;
                false ->
                    Blk = al_cdr(Br1),
                    Bn = al_nth(1, Blk),
                    Fb = case (FirstBlk =:= nil orelse FirstBlk =:= []) of
                        true -> Bn;
                        false -> FirstBlk
                    end,
                    Vt1 = xaire_reg_params_types(al_nth(2, Blk), Valtypes),
                    Insts = al_nth(3, Blk),
                    Vt2 = xaire_reg_insts_types(Insts, 0, al_len(Insts), Vt1),
                    xaire_parse_blocks_loop(al_cdr(Bforms), al_cons(Blk, BlksRev), Fb, Vt2)
            end
    end.

%% Parses `(func name (params...) [-> (rets...)] [(attrs ...)] blocks...)` into a compiled `fn` vector.
% -spec xaire_parse_func(any()) -> xaae_parse_res().
xaire_parse_func(Form) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xaire_proper_list_p(Form)) andalso
        (xaire_list_len(Form) >= 4))) of
        true -> xaire_err("malformed func");
        false ->
            Hd = xaire_ident_str(al_car(Form)),
            Fname = xaire_ident_str(al_nth(1, Form)),
            Pforms = al_nth(2, Form),
            AfterP = al_cdr(al_cdr(al_cdr(Form))),
            case (not (Hd =:= "func")) of
                true -> xaire_err("expected (func ...)");
                false -> case (Fname =:= nil orelse Fname =:= []) of
                    true -> xaire_err("invalid func name");
                    false -> case (not al_truthy(xaire_proper_list_p(Pforms))) of
                        true -> xaire_err("func params must be list");
                        false -> Pr = xaire_parse_params_loop(Pforms, nil),
                        case al_truthy(xaire_err_p(Pr)) of
                            true -> Pr;
                            false ->
                                HasArrow = ((is_list(AfterP) andalso AfterP =/= []) andalso (xaire_ident_str(al_car(AfterP)) =:= "->")),
                                Rr = case al_truthy(HasArrow) of
                                    true ->
                                        case (al_pairp(al_cdr(AfterP)) andalso al_truthy(xaire_proper_list_p(al_nth(1, AfterP)))) of
                                            true -> xaire_parse_rets_loop(al_nth(1, AfterP), nil);
                                            false -> xaire_err("-> must be followed by return types")
                                        end;
                                    false -> xaire_ok(nil)
                                end,
                                Body0 = case al_truthy(HasArrow) of
                                    true -> al_cdr(al_cdr(AfterP));
                                    false -> AfterP
                                end,
                                case al_truthy(xaire_err_p(Rr)) of
                                    true -> Rr;
                                    false ->
                                        HasAttrs = case (is_list(Body0) andalso Body0 =/= []) of
                                            true ->
                                                case al_pairp(al_car(Body0)) of
                                                    true ->
                                                        case al_truthy(xaire_proper_list_p(al_car(Body0))) of
                                                            true ->
                                                                (xaire_ident_str(al_car(al_car(Body0))) =:= "attrs");
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end,
                                        Bforms = case al_truthy(HasAttrs) of
                                            true -> al_cdr(Body0);
                                            false -> Body0
                                        end,
                                        case (Bforms =:= nil orelse Bforms =:= []) of
                                            true -> xaire_err("func requires at least one block");
                                            false ->
                                                Br1 = xaire_parse_blocks_loop(Bforms, nil, nil, xaire_reg_params_types(al_cdr(Pr), #{})),
                                                case al_truthy(xaire_err_p(Br1)) of
                                                    true -> Br1;
                                                    false ->
                                                        Bi = al_cdr(Br1),
                                                        xaire_ok(
                                                            al_vec([
                                                                fn,
                                                                Fname,
                                                                al_cdr(Pr),
                                                                al_cdr(Rr),
                                                                nil,
                                                                al_nth(1, Bi),
                                                                al_nth(2, Bi),
                                                                case al_truthy(HasAttrs) of
                                                                    true -> al_cdr(al_car(Body0));
                                                                    false -> nil
                                                                end,
                                                                nil,
                                                                -1,
                                                                al_nth(0, Bi),
                                                                nil,
                                                                nil
                                                            ])
                                                        )
                                                end
                                        end
                                end
                        end
                    end
                end
            end
    end.

%% Checks that a data payload element is an integer byte in 0..255.
% -spec xaire_byte_int_p(any()) -> boolean().
xaire_byte_int_p(X) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= 0) andalso (X =< 255)).

%% Validates that a list contains only integer byte values 0..255.
% -spec xaire_byte_list_ok_p(any()) -> boolean().
xaire_byte_list_ok_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xaire_byte_int_p(al_car(Xs))) of
                true -> xaire_byte_list_ok_p(al_cdr(Xs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Validates and extracts byte elements 0..255 from a vector data payload.
% -spec xaire_byte_vec_to_list(xaae_any_vec(), integer(), integer(), xaae_int_list()) -> any().
xaire_byte_vec_to_list(V, I, N, Acc) ->
    case (I >= N) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            B = al_at(V, I),
            case al_truthy(xaire_byte_int_p(B)) of
                true -> xaire_byte_vec_to_list(V, al_wrap((I + 1)), N, al_cons(B, Acc));
                false -> {values, nil, "invalid byte in vector"}
            end
    end.

%% Accepts either a list or vector of bytes 0..255 for `bytes` and `raw` data declarations.
% -spec xaire_extract_byte_list(any()) -> any().
xaire_extract_byte_list(Payload) ->
    case al_truthy(xaire_byte_list_ok_p(Payload)) of
        true -> {values, true, Payload};
        false -> case (is_tuple(Payload) andalso element(1, Payload) =:= al_vec) of
            true -> xaire_byte_vec_to_list(Payload, 0, al_len(Payload), nil);
            false -> {values, nil, "expected list or vector of bytes 0..255"}
        end
    end.

%% Converts a list of byte integers into a host byte-string.
% -spec xaire_byte_list_to_str_loop(xaae_int_list(), xaae_str_list()) -> string().
xaire_byte_list_to_str_loop(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xaire_byte_list_to_str_loop(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

%% Encodes a host string as a NUL-terminated list of byte integers for `raw` data materialization.
% -spec xaire_str_to_cbytes_loop(string(), integer(), integer(), xaae_int_list()) -> xaae_int_list().
xaire_str_to_cbytes_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(0, Acc));
        false -> xaire_str_to_cbytes_loop(S, al_wrap((I + 1)), N, al_cons(al_at(S, I), Acc))
    end.

%% Resolves a `(data label kind payload)` declaration into its runtime value or deferred `xaire-raw-bytes` buffer.
% -spec xaire_resolve_data_val(string(), any()) -> any().
xaire_resolve_data_val(Kind, Payload) ->
    case (Kind =:= "string") of
        true -> {values, true, case is_list(Payload) of
    true -> Payload;
    false -> al_str(Payload)
end};
        false -> case (Kind =:= "bytes") of
            true -> case is_list(Payload) of
                true -> {values, true, Payload};
                false ->
                    {values, Ok, Bs} = xaire_extract_byte_list(Payload),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, ("invalid bytes payload: " ++ Bs)};
                        false -> {values, true, xaire_byte_list_to_str_loop(Bs, nil)}
                    end
            end;
            false -> case (Kind =:= "raw") of
                true -> case (is_number(Payload) andalso (not is_float(Payload))) of
                    true -> {values, true, xaire_mk_i64(Payload)};
                    false -> case is_list(Payload) of
                        true -> {values, true, ['xaire-raw-bytes', xaire_str_to_cbytes_loop(Payload, 0, al_len(Payload), nil)]};
                        false -> {values, Ok_1, Bs_1} = xaire_extract_byte_list(Payload),
                        case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                            true -> {values, nil, ("invalid raw payload: " ++ Bs_1)};
                            false -> {values, true, ['xaire-raw-bytes', Bs_1]}
                        end
                    end
                end;
                false -> case (Kind =:= "symbol") of
                    true -> {values, true, case is_atom(Payload) of
    true -> Payload;
    false -> al_sym(al_str(Payload))
end};
                    false -> case (Kind =:= "bigint") of
                        true -> case (is_number(Payload) andalso (not is_float(Payload))) of
                            true -> {values, true, Payload};
                            false -> case is_list(Payload) of
                                true -> Iv = xaire_parse_int_str(Payload),
                                case is_number(Iv) of
                                    true -> {values, true, Iv};
                                    false -> {values, nil, ("invalid bigint payload: " ++ Payload)}
                                end;
                                false -> {values, nil, "invalid bigint payload"}
                            end
                        end;
                        false -> case (Kind =:= "f64") of
                            true -> case is_float(Payload) of
                                true -> {values, true, Payload};
                                false -> case is_number(Payload) of
                                    true -> {values, true, al_f64(Payload)};
                                    false -> case (is_list(Payload) orelse is_atom(Payload)) of
                                        true -> S = case is_atom(Payload) of
                                            true -> al_str(Payload);
                                            false -> Payload
                                        end,
                                        Fv = xaire_parse_f64_str(S),
                                        case is_float(Fv) of
                                            true -> {values, true, Fv};
                                            false -> {values, nil, ("invalid f64 payload: " ++ S)}
                                        end;
                                        false -> {values, nil, "invalid f64 payload"}
                                    end
                                end
                            end;
                            false -> case (Kind =:= "vec") of
                                true -> {values, true, case (is_tuple(Payload) andalso element(1, Payload) =:= al_vec) of
    true -> Payload;
    false -> case (Payload =:= nil orelse Payload =:= []) of
        true -> al_vec([]);
        false -> case al_truthy(xaire_proper_list_p(Payload)) of
            true -> xaire_list_to_vec(Payload);
            false -> al_vec([Payload])
        end
    end
end};
                                false -> case (Kind =:= "pair") of
                                    true -> {values, true, Payload};
                                    false -> {values, true, Payload}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parses top-level `(air-module ...)` items (`attrs`, `data`, `func`) into data/function maps and declaration order.
% -spec xaire_parse_mod_items(xaae_any_list(), xaae_str_map(), xaae_str_map(), xaae_str_list()) -> xaae_parse_res().
xaire_parse_mod_items(Items, DataMap, FnMap, FnOrder) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xaire_ok([DataMap, FnMap, lists:reverse(FnOrder)]);
        false ->
            It = al_car(Items),
            case (not ((is_list(It) andalso It =/= []) andalso al_truthy(xaire_proper_list_p(It)))) of
                true -> xaire_err("malformed module item");
                false ->
                    Hd = xaire_ident_str(al_car(It)),
                    case (Hd =:= "attrs") of
                        true -> xaire_parse_mod_items(al_cdr(Items), DataMap, FnMap, FnOrder);
                        false -> case (Hd =:= "data") of
                            true -> case (not (xaire_list_len(It) == 4)) of
                                true -> xaire_err("(data LABEL KIND PAYLOAD) expects 3 args");
                                false ->
                                    Lbl = xaire_ident_str(al_nth(1, It)),
                                    Kind = xaire_ident_str(al_nth(2, It)),
                                    Pl = al_nth(3, It),
                                    case ((Lbl =:= nil orelse Lbl =:= []) orelse (Kind =:= nil orelse Kind =:= [])) of
                                        true -> xaire_err("invalid data label/kind");
                                        false ->
                                            {values, Ok, Dv} = xaire_resolve_data_val(Kind, Pl),
                                            case (Ok =:= nil orelse Ok =:= []) of
                                                true -> xaire_err(Dv);
                                                false -> xaire_parse_mod_items(al_cdr(Items), al_put(DataMap, Lbl, Dv), FnMap, FnOrder)
                                            end
                                    end
                            end;
                            false -> case (Hd =:= "func") of
                                true -> Fr = xaire_parse_func(It),
                                case al_truthy(xaire_err_p(Fr)) of
                                    true -> Fr;
                                    false ->
                                        Fn = al_cdr(Fr),
                                        xaire_parse_mod_items(
                                            al_cdr(Items),
                                            DataMap,
                                            al_put(FnMap, al_at(Fn, 1), Fn),
                                            al_cons(al_at(Fn, 1), FnOrder)
                                        )
                                end;
                                false -> xaire_err(
                                    ("unknown module item " ++ case is_list(Hd) of
                                        true -> Hd;
                                        false -> ""
                                    end)
                                )
                            end
                        end
                    end
            end
    end.

%% Parses a full AIR-H/AIR-L module string into a `mod` record, reporting syntax or schema errors without crashing.
% -spec xaire_parse_module(any()) -> xaae_parse_res().
xaire_parse_module(Src) ->
    case (not is_list(Src)) of
        true -> xaire_err("expected string AIR source");
        false ->
            Pr = xaire_safe_parse_lisp(Src),
            case al_truthy(xaire_err_p(Pr)) of
                true -> Pr;
                false ->
                    Forms = al_cdr(Pr),
                    case (Forms =:= nil orelse Forms =:= []) of
                        true -> xaire_err("empty AIR source");
                        false -> case al_pairp(al_cdr(Forms)) of
                            true -> xaire_err("expected single (air-module ...) form");
                            false -> M = al_car(Forms),
                            case (not ((is_list(M) andalso M =/= []) andalso
                                al_truthy(xaire_proper_list_p(M)) andalso
                                (xaire_list_len(M) >= 2) andalso
                                (xaire_ident_str(al_car(M)) =:= "air-module"))) of
                                true -> xaire_err("expected (air-module NAME ...)");
                                false ->
                                    Ir = xaire_parse_mod_items(al_cdr(al_cdr(M)), #{}, #{}, nil),
                                    case al_truthy(xaire_err_p(Ir)) of
                                        true -> Ir;
                                        false ->
                                            Info = al_cdr(Ir),
                                            xaire_ok([mod, xaire_ident_str(al_nth(1, M)), al_nth(0, Info), al_nth(1, Info), al_nth(2, Info)])
                                    end
                            end
                        end
                    end
            end
    end.

%% Reads slot 0 of engine state: the currently executing function record.
% @macro
xaire_st_fn(St) ->
    ['vec-ref', St, 0].

%% Reads slot 1 of engine state: the currently executing basic block record.
% @macro
xaire_st_blk(St) ->
    ['vec-ref', St, 1].

%% Reads slot 2 of engine state: the instruction index within the current block.
% @macro
xaire_st_pc(St) ->
    ['vec-ref', St, 2].

%% Reads slot 3 of engine state: the SSA variable environment map (plus symbol-keyed MV result-count tables).
% @macro
xaire_st_env(St) ->
    ['vec-ref', St, 3].

%% Reads slot 4 of engine state: the explicit call-return frame stack.
% local
% -spec xaire_st_cstk(xaae_state()) -> xaae_any_list().
xaire_st_cstk(St) ->
    al_at(St, 4).

%% Reads slot 5 of engine state: the dynamic `h.catch.enter` handler stack.
% local
% -spec xaire_st_kstk(xaae_state()) -> xaae_any_list().
xaire_st_kstk(St) ->
    al_at(St, 5).

%% Reads slot 6 of engine state: the active arena stack of `(gen-id . owner-fid)` pairs.
% @macro
xaire_st_astk(St) ->
    ['vec-ref', St, 6].

%% Reads slot 7 of engine state: the next monotonic arena generation counter.
% @macro
xaire_st_ngen(St) ->
    ['vec-ref', St, 7].

%% Reads slot 8 of engine state: the map of exited/dead arena generations for UAF detection.
% @macro
xaire_st_dgen(St) ->
    ['vec-ref', St, 8].

%% Reads slot 9 of engine state: the map from 8-byte aligned heap addresses to owning arena generations.
% local
% -spec xaire_st_agen(xaae_state()) -> xaae_int_map().
xaire_st_agen(St) ->
    al_at(St, 9).

%% Reads slot 10 of engine state: the virtual memory map of 8-byte aligned addresses to words.
% @macro
xaire_st_mem(St) ->
    ['vec-ref', St, 10].

%% Reads slot 11 of engine state: the virtual heap bump pointer.
% local
% -spec xaire_st_hp(xaae_state()) -> any().
xaire_st_hp(St) ->
    al_at(St, 11).

%% Reads slot 12 of engine state: the simulated Thread Context slot map.
% @macro
xaire_st_tc(St) ->
    ['vec-ref', St, 12].

%% Reads slot 13 of engine state: remaining execution fuel before trapping with `fuel`.
% @macro
xaire_st_fuel(St) ->
    ['vec-ref', St, 13].

%% Reads slot 14 of engine state: the monotonic cycle counter returned by `l.cycles`.
% local
% -spec xaire_st_cyc(xaae_state()) -> any().
xaire_st_cyc(St) ->
    al_at(St, 14).

%% Reads slot 15 of engine state: the module `(data ...)` label-to-value map.
% @macro
xaire_st_data(St) ->
    ['vec-ref', St, 15].

%% Reads slot 16 of engine state: the module function-name-to-record map.
% @macro
xaire_st_fmap(St) ->
    ['vec-ref', St, 16].

%% Reads slot 17 of engine state: the `--check-facts` dynamic verification toggle.
% @macro
xaire_st_chkf(St) ->
    ['vec-ref', St, 17].

%% Reads slot 18 of engine state: the next monotonic call frame id counter.
% local
% -spec xaire_st_nfid(xaae_state()) -> integer().
xaire_st_nfid(St) ->
    al_at(St, 18).

%% Reads slot 19 of engine state: the current call frame id used to scope catch/arena frames and O(1) TCO.
% local
% -spec xaire_st_cfid(xaae_state()) -> integer().
xaire_st_cfid(St) ->
    al_at(St, 19).

%% Reads slot 20 of engine state: the map from heap allocation base addresses to byte sizes for evacuation.
% local
% -spec xaire_st_asize(xaae_state()) -> xaae_int_map().
xaire_st_asize(St) ->
    al_at(St, 20).

%% Reads slot 21 of engine state: the active closure value exposed by `l.clo.self`.
% local
% -spec xaire_st_cur_clo(xaae_state()) -> any().
xaire_st_cur_clo(St) ->
    al_at(St, 21).

%% Advances engine state to the next block/PC/environment while decrementing fuel and incrementing cycles by 1.
% local
% -spec xaire_st_with_pc(xaae_state(), list(), list(), integer(), xaae_env_map()) -> xaae_state().
xaire_st_with_pc(St, Fn, Blk, Pc, Env) ->
    al_vec([
        Fn,
        Blk,
        Pc,
        Env,
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        al_at(St, 8),
        al_at(St, 9),
        al_at(St, 10),
        al_at(St, 11),
        al_at(St, 12),
        (al_at(St, 13) - 1),
        (al_at(St, 14) + 1),
        al_at(St, 15),
        al_at(St, 16),
        al_at(St, 17),
        al_at(St, 18),
        al_at(St, 19),
        al_at(St, 20),
        al_at(St, 21)
    ]).

%% Updates engine state after a memory, heap, or TC mutation while charging the operation's fuel cost.
% local
% -spec xaire_st_with_mem(xaae_state(), integer(), xaae_env_map(), xaae_int_map(), xaae_mem_map(), any(), xaae_mem_map(), any(), xaae_int_map()) -> xaae_state().
xaire_st_with_mem(St, Pc, Env, Agen, Mem, Hp, Tc, FuelCost, Asize) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        Pc,
        Env,
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        al_at(St, 8),
        Agen,
        Mem,
        Hp,
        Tc,
        (al_at(St, 13) - FuelCost),
        (al_at(St, 14) + FuelCost),
        al_at(St, 15),
        al_at(St, 16),
        al_at(St, 17),
        al_at(St, 18),
        al_at(St, 19),
        Asize,
        al_at(St, 21)
    ]).

%% Unwraps an integer/pointer operand or returns a `type` trap naming the instruction.
% -spec xaire_req_int(any(), string()) -> any().
xaire_req_int(V, Op) ->
    N = xaire_unwrap_int(V),
    case is_number(N) of
        true -> {values, true, N};
        false -> {values, nil, [trap, "type", (Op ++ ": expected integer/ptr, got " ++ xaire_format_val(V))]}
    end.

%% Unwraps an f64 operand or returns a `type` trap naming the instruction.
% -spec xaire_req_f64(any(), string()) -> any().
xaire_req_f64(V, Op) ->
    X = xaire_unwrap_f64(V),
    case is_float(X) of
        true -> {values, true, X};
        false -> {values, nil, [trap, "type", (Op ++ ": expected f64, got " ++ xaire_format_val(V))]}
    end.

%% Evaluates a parsed AIR operand via dense O(1) register-file indexing, preserving bound nil and operand traps.
% local
% -spec xaire_eval_op(xaae_any_list(), xaae_env_map(), xaae_str_map(), xaae_str_map()) -> any().
xaire_eval_op(Op, Env, ModData, Valtypes) ->
    case al_car(Op) of
        var -> R1 = al_cdr(Op),
        Nm = al_car(R1),
        V = case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
            true ->
                R2 = al_cdr(R1),
                Sl = case (is_list(R2) andalso R2 =/= []) of
                    true -> al_car(R2);
                    false -> al_map_get_or(al_at(Env, 1), Nm, -1)
                end,
                case (Sl >= 2) of
                    true -> al_at(Env, Sl);
                    false -> 'xaire-missing-operand'
                end;
            false -> al_map_get_or(Env, Nm, 'xaire-missing-operand')
        end,
        case (V =:= 'xaire-missing-operand') of
            true -> {values, nil, [trap, "user", ("undefined SSA variable: " ++ Nm)]};
            false -> {values, true, V}
        end;
        'imm-i' -> {values, true, xaire_mk_i64(al_car(al_cdr(Op)))};
        'imm-f' -> {values, true, xaire_mk_f64(al_car(al_cdr(Op)))};
        'imm-nil' -> {values, true, nil};
        'imm-t' -> {values, true, true};
        'imm-sym' -> {values, true, al_sym(al_car(al_cdr(Op)))};
        AlCase_1 when AlCase_1 =:= 'imm-str'; AlCase_1 =:= 'imm-quote' -> {values, true, al_car(al_cdr(Op))};
        'imm-data' -> Lbl = al_car(al_cdr(Op)),
        V_1 = al_map_get_or(ModData, Lbl, 'xaire-missing-operand'),
        case (V_1 =:= 'xaire-missing-operand') of
            true -> {values, nil, [trap, "user", ("unknown data label: " ++ Lbl)]};
            false -> {values, true, V_1}
        end;
        _ -> {values, nil, [trap, "user", ("cannot evaluate operand " ++ format_sexp(Op))]}
    end.

%% Collects long operand lists without growing the host stack, trapping at the first undefined operand.
% local
% -spec xaire_eval_ops_loop(xaae_any_list(), xaae_env_map(), xaae_str_map(), xaae_str_map(), xaae_any_list()) -> any().
xaire_eval_ops_loop(Ops, Env, ModData, Valtypes, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            {values, Ok, V} = xaire_eval_op(al_car(Ops), Env, ModData, Valtypes),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V};
                false -> xaire_eval_ops_loop(al_cdr(Ops), Env, ModData, Valtypes, al_cons(V, Acc))
            end
    end.

%% Build the common zero-, one- and two-operand lists directly, preserving left-to-right traps.
% local
% -spec xaire_eval_ops(xaae_any_list(), xaae_env_map(), xaae_str_map(), xaae_str_map()) -> any().
xaire_eval_ops(Ops, Env, ModData, Valtypes) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> {values, true, nil};
        false ->
            {values, Ok, A} = xaire_eval_op(al_car(Ops), Env, ModData, Valtypes),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, A};
                false ->
                    Rest = al_cdr(Ops),
                    case (Rest =:= nil orelse Rest =:= []) of
                        true -> {values, true, [A]};
                        false ->
                            {values, Ok2, B} = xaire_eval_op(al_car(Rest), Env, ModData, Valtypes),
                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                true -> {values, nil, B};
                                false ->
                                    Tail = al_cdr(Rest),
                                    case (Tail =:= nil orelse Tail =:= []) of
                                        true -> {values, true, [A, B]};
                                        false -> xaire_eval_ops_loop(Tail, Env, ModData, Valtypes, [B, A])
                                    end
                            end
                    end
            end
    end.

%% Determines an operand's static AIR type from `valtypes` (or immediate tag) for width-sensitive ops like `l.sext`/`l.store`.
% -spec xaire_op_val_type(xaae_any_list(), xaae_str_map()) -> any().
xaire_op_val_type(Op, Valtypes) ->
    Tag = al_car(Op),
    case (Tag =:= var) of
        true -> al_map_get_or(Valtypes, al_nth(1, Op), "val");
        false -> case (Tag =:= 'imm-i') of
            true -> "i64";
            false -> case (Tag =:= 'imm-f') of
                true -> "f64";
                false -> "val"
            end
        end
    end.

%% Writes parameter bindings in place into a thawed register-file `!vec` with arity checking.
% local
% !unique: Regs: (!vec any)
% -spec xaire_bind_params_mut(xaae_any_list(), xaae_any_list(), list(any()), string()) -> any().
xaire_bind_params_mut(Params, Vals, Regs, Ctx) ->
    case ((Params =:= nil orelse Params =:= []) andalso (Vals =:= nil orelse Vals =:= [])) of
        true -> {values, true, Regs};
        false -> case ((Params =:= nil orelse Params =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": parameter arity mismatch")]};
            false -> P = al_car(Params),
            Sl = al_nth(3, P),
            xaire_bind_params_mut(
                al_cdr(Params),
                al_cdr(Vals),
                case (Sl >= 2) of
                    true -> al_put(Regs, Sl, al_car(Vals));
                    false -> Regs
                end,
                Ctx
            )
        end
    end.

%% Writes parameter bindings into a string-keyed environment map in O(arity) with zero vector copies.
% local
% -spec xaire_bind_params_map(xaae_any_list(), xaae_any_list(), map(), string()) -> any().
xaire_bind_params_map(Params, Vals, Env, Ctx) ->
    case ((Params =:= nil orelse Params =:= []) andalso (Vals =:= nil orelse Vals =:= [])) of
        true -> {values, true, Env};
        false -> case ((Params =:= nil orelse Params =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": parameter arity mismatch")]};
            false -> xaire_bind_params_map(
                al_cdr(Params),
                al_cdr(Vals),
                al_put(Env, al_car(al_car(Params)), al_car(Vals)),
                Ctx
            )
        end
    end.

%% Binds all parameter names to argument values in parallel before fact checks so cross-param `(len-of ...)` sees new bindings.
% local
% -spec xaire_bind_params_env(xaae_any_list(), xaae_any_list(), xaae_env_map(), string()) -> any().
xaire_bind_params_env(Params, Vals, Env, Ctx) ->
    case ((Params =:= nil orelse Params =:= []) andalso (Vals =:= nil orelse Vals =:= [])) of
        true -> {values, true, Env};
        false -> case ((Params =:= nil orelse Params =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": parameter arity mismatch")]};
            false -> case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
                true -> xaire_bind_params_mut(Params, Vals, xaire_thaw_regs(Env), Ctx);
                false -> xaire_bind_params_map(Params, Vals, Env, Ctx)
            end
        end
    end.

%% Runs `--check-facts` assertions on every parameter after the full parameter environment has been bound.
% -spec xaire_check_params_facts(xaae_any_list(), xaae_env_map(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_check_params_facts(Params, Env, DeadGens, Mem, Ctx) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, true, nil};
        false ->
            P = al_car(Params),
            Nm = al_nth(0, P),
            Facts = al_nth(2, P),
            case (Facts =:= nil orelse Facts =:= []) of
                true -> xaire_check_params_facts(al_cdr(Params), Env, DeadGens, Mem, Ctx);
                false ->
                    Pv = case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
                        true -> al_at(Env, al_nth(3, P));
                        false -> al_map_get_or(Env, Nm, 'xaire-missing-operand')
                    end,
                    {values, Ok, Err} = xaire_check_facts_list(Pv, Facts, Env, DeadGens, Mem, (Ctx ++ " param " ++ Nm)),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Err};
                        false -> xaire_check_params_facts(al_cdr(Params), Env, DeadGens, Mem, Ctx)
                    end
            end
    end.

%% Binds function or block parameters with arity checking and optional `--check-facts` verification.
% -spec xaire_bind_params_loop(xaae_any_list(), xaae_any_list(), xaae_env_map(), boolean(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_bind_params_loop(Params, Vals, Env, ChkFacts, DeadGens, Mem, Ctx) ->
    {values, Ok, Nenv} = xaire_bind_params_env(Params, Vals, Env, Ctx),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Nenv};
        false -> case (ChkFacts =:= nil orelse ChkFacts =:= []) of
            true -> {values, true, Nenv};
            false -> {values, Ok2, Err} = xaire_check_params_facts(Params, Nenv, DeadGens, Mem, Ctx),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true -> {values, nil, Err};
                false -> {values, true, Nenv}
            end
        end
    end.

%% Writes multi-destination bindings into a thawed register-file `!vec` in place.
% local
% !unique: Regs: (!vec any)
% -spec xaire_bind_dsts_mut(xaae_any_list(), xaae_any_list(), list(any()), string()) -> any().
xaire_bind_dsts_mut(Dsts, Vals, Regs, Ctx) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> {values, true, Regs};
        false -> case (Vals =:= nil orelse Vals =:= []) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": missing return value")]};
            false -> Sl = al_nth(2, al_car(Dsts)),
            xaire_bind_dsts_mut(
                al_cdr(Dsts),
                al_cdr(Vals),
                case (Sl >= 2) of
                    true -> al_put(Regs, Sl, al_car(Vals));
                    false -> Regs
                end,
                Ctx
            )
        end
    end.

%% Writes multi-destination bindings into a string-keyed environment map in O(k).
% local
% -spec xaire_bind_dsts_map(xaae_any_list(), xaae_any_list(), map(), string()) -> any().
xaire_bind_dsts_map(Dsts, Vals, Env, Ctx) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> {values, true, Env};
        false -> case (Vals =:= nil orelse Vals =:= []) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": missing return value")]};
            false -> xaire_bind_dsts_map(
                al_cdr(Dsts),
                al_cdr(Vals),
                al_put(Env, al_car(al_car(Dsts)), al_car(Vals)),
                Ctx
            )
        end
    end.

%% Binds instruction SSA destinations to result values and checks trailing `(facts ...)` on dst0 only.
% local
% -spec xaire_bind_dsts_loop(xaae_any_list(), xaae_any_list(), xaae_env_map(), xaae_any_list(), boolean(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_bind_dsts_loop(Dsts, Vals, Env, Facts, ChkFacts, DeadGens, Mem, Ctx) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> {values, true, Env};
        false -> case (Vals =:= nil orelse Vals =:= []) of
            true -> {values, nil, [trap, "arity", (Ctx ++ ": missing return value")]};
            false -> case al_null(al_cdr(Dsts)) of
                true -> D = al_car(Dsts),
                Nm = al_car(D),
                V = al_car(Vals),
                Env1 = case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
                    true ->
                        Sl = al_nth(2, D),
                        case (Sl >= 2) of
                            true -> vec_set(Env, Sl, V);
                            false -> Env
                        end;
                    false -> al_put(Env, Nm, V)
                end,
                case (al_truthy(ChkFacts) andalso (not (Facts =:= nil orelse Facts =:= []))) of
                    true ->
                        {values, Ok, Err} = xaire_check_facts_list(V, Facts, Env1, DeadGens, Mem, (Ctx ++ " dst " ++ Nm)),
                        case (Ok =:= nil orelse Ok =:= []) of
                            true -> {values, nil, Err};
                            false -> {values, true, Env1}
                        end;
                    false -> {values, true, Env1}
                end;
                false -> D0 = al_car(Dsts),
                Nm0 = al_car(D0),
                V0 = al_car(Vals),
                {values, Ok1, Env1_1} = case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
                    true -> xaire_bind_dsts_mut(Dsts, Vals, xaire_thaw_regs(Env), Ctx);
                    false -> xaire_bind_dsts_map(Dsts, Vals, Env, Ctx)
                end,
                case (Ok1 =:= nil orelse Ok1 =:= []) of
                    true -> {values, nil, Env1_1};
                    false -> case (al_truthy(ChkFacts) andalso (not (Facts =:= nil orelse Facts =:= []))) of
                        true -> {values, Ok2, Err_1} = xaire_check_facts_list(V0, Facts, Env1_1, DeadGens, Mem, (Ctx ++ " dst " ++ Nm0)),
                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                            true -> {values, nil, Err_1};
                            false -> {values, true, Env1_1}
                        end;
                        false -> {values, true, Env1_1}
                    end
                end
            end
        end
    end.

%% Evaluates edge arguments, binds target block parameters (with parallel swap semantics), and transfers control.
% -spec xaire_jump_to_blk(xaae_state(), list(), string(), xaae_any_list()) -> any().
xaire_jump_to_blk(St, Fn, Bname, EdgeArgOps) ->
    BlkMap = al_at(Fn, 4),
    Tblk = maps:get(Bname, BlkMap, nil),
    case (Tblk =:= nil orelse Tblk =:= []) of
        true -> {values, nil, [trap, "user", ("unknown block: " ++ Bname)]};
        false ->
            Env = xaire_st_env(St),
            Vt = al_at(Fn, 6),
            Mdata = xaire_st_data(St),
            {values, Ok, Eargs} = xaire_eval_ops(EdgeArgOps, Env, Mdata, Vt),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Eargs};
                false ->
                    {values, Ok2, Nenv} = xaire_bind_params_loop(
                        al_at(Tblk, 2),
                        Eargs,
                        Env,
                        xaire_st_chkf(St),
                        xaire_st_dgen(St),
                        xaire_st_mem(St),
                        (al_at(Fn, 1) ++ ":" ++ Bname)
                    ),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Nenv};
                        false -> {values, true, xaire_st_with_pc(St, Fn, Tblk, 0, Nenv)}
                    end
            end
    end.

%% Pops any stale `h.catch.enter` entries owned by frames deeper than the returning frame id.
% -spec xaire_drop_catches_for_frame(xaae_any_list(), integer()) -> xaae_any_list().
xaire_drop_catches_for_frame(Kstk, Rfid) ->
    case (Kstk =:= nil orelse Kstk =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Kstk)) > Rfid) of
            true -> xaire_drop_catches_for_frame(al_cdr(Kstk), Rfid);
            false -> Kstk
        end
    end.

%% Unwinds the arena stack down to a saved catch depth, marking all unwound arena generations dead.
% -spec xaire_unwind_arenas_to(xaae_arena_stack(), integer(), xaae_gen_set()) -> {xaae_arena_stack(), xaae_gen_set()}.
xaire_unwind_arenas_to(Astk, TargetDepth, Dgen) ->
    case (xaire_list_len(Astk) =< TargetDepth) of
        true -> al_cons(Astk, Dgen);
        false -> xaire_unwind_arenas_to(al_cdr(Astk), TargetDepth, al_put(Dgen, al_car(al_car(Astk)), true))
    end.

%% Tail-recursive 56-bit polynomial hash loop used to synthesize non-aliasing pseudo-addresses.
% -spec xaire_str_hash56_loop(string(), integer(), integer(), integer()) -> integer().
xaire_str_hash56_loop(S, I, N, H) ->
    case (I >= N) of
        true -> (1 + al_mod(H, 72057594037927935));
        false ->
            xaire_str_hash56_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_mod(((H * 131) + (al_at(S, I) + 1)), 72057594037927936)
            )
    end.

%% Computes a deterministic nonzero 56-bit hash for `l.val.bits` and `l.sym.addr` synthetic pointers.
% -spec xaire_str_hash56(string()) -> integer().
xaire_str_hash56(S) ->
    xaire_str_hash56_loop(S, 0, al_len(S), 2166136261).

%% Share boxed f64 arithmetic between AIR-H instructions and AIR-L runtime fallbacks.
% -spec xaire_boxed_f64_binop(string(), float(), float(), xaae_arena_stack()) -> any().
xaire_boxed_f64_binop(Op, A, B, Astk) ->
    xaire_wrap_arena(
        case ((Op =:= "h.add") orelse (Op =:= "rt_add2") orelse (Op =:= "rt_b_add")) of
            true -> (A + B);
            false -> case ((Op =:= "h.sub") orelse (Op =:= "rt_sub2") orelse (Op =:= "rt_b_sub")) of
                true -> (A - B);
                false -> case ((Op =:= "h.mul") orelse (Op =:= "rt_mul2") orelse (Op =:= "rt_b_mul")) of
                    true -> (A * B);
                    false -> (A / B)
                end
            end
        end,
        Astk
    ).

%% Share the IEEE ordered comparisons admitted by the dynamic numeric operations.
% -spec xaire_boxed_f64_cmp(string(), float(), float()) -> boolean().
xaire_boxed_f64_cmp(Op, A, B) ->
    case ((Op =:= "h.lt") orelse (Op =:= "rt_b_lt")) of
        true -> (A < B);
        false -> case ((Op =:= "h.gt") orelse (Op =:= "rt_b_gt")) of
            true -> (A > B);
            false -> (A == B)
        end
    end.

%% Map a later direct-fold step's slow path (`rt_add2_fold`, `rt_sub2_fold`, `rt_mul2_fold`) to its binary routine:
%% both trap on a mixed f64/non-f64 pair (only the native diagnostic text differs), so they share one implementation.
% -spec xaire_rt_fold_base(string()) -> string().
xaire_rt_fold_base(Rname) ->
    case (Rname =:= "rt_add2_fold") of
        true -> "rt_add2";
        false -> case (Rname =:= "rt_sub2_fold") of
            true -> "rt_sub2";
            false -> case (Rname =:= "rt_mul2_fold") of
                true -> "rt_mul2";
                false -> Rname
            end
        end
    end.

%% Implements runtime numeric binary routines (`rt_add2`, `rt_b_add`, etc.) with BigInt arena wrapping and div0 traps.
% -spec xaire_rt_num_binop(string(), xaae_any_list(), xaae_gen_set(), xaae_arena_stack(), xaae_mem_map()) -> any().
xaire_rt_num_binop(Rname, Vals, Dgen, Astk, Mem) ->
    case (not (xaire_list_len(Vals) == 2)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects 2 args")]};
        false ->
            {values, Ok1, A} = xaire_deref_mem(al_nth(0, Vals), Dgen, Mem),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, A};
                false ->
                    {values, Ok2, B} = xaire_deref_mem(al_nth(1, Vals), Dgen, Mem),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, B};
                        false -> case (is_number(A) andalso is_number(B)) of
                            true -> case (((Rname =:= "rt_div2") orelse (Rname =:= "rt_mod2")) andalso (B == 0)) of
                                true -> {values, nil, [trap, "div0", (Rname ++ ": division by zero")]};
                                false -> R = case ((Rname =:= "rt_add2") orelse (Rname =:= "rt_b_add")) of
                                    true -> (A + B);
                                    false -> case ((Rname =:= "rt_sub2") orelse (Rname =:= "rt_b_sub")) of
                                        true -> (A - B);
                                        false -> case ((Rname =:= "rt_mul2") orelse (Rname =:= "rt_b_mul")) of
                                            true -> (A * B);
                                            false -> case (Rname =:= "rt_div2") of
                                                true -> al_div(A, B);
                                                false -> al_mod(A, B)
                                            end
                                        end
                                    end
                                end,
                                {values, true, [
    case al_truthy(xaire_fixnum_p(R)) of
        true -> R;
        false -> xaire_wrap_arena(R, Astk)
    end
]}
                            end;
                            false -> case (is_float(A) andalso is_float(B) andalso (not (Rname =:= "rt_mod2"))) of
                                true -> {values, true, [xaire_boxed_f64_binop(Rname, A, B, Astk)]};
                                false -> {values, nil, [trap, "type", (Rname ++ " expects matching numbers")]}
                            end
                        end
                    end
            end
    end.

%% Implements runtime numeric comparisons (`rt_b_lt`..`rt_b_num_eq`) over matching integers or f64s.
% -spec xaire_rt_num_cmp(string(), xaae_any_list(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_num_cmp(Rname, Vals, Dgen, Mem) ->
    case (not (xaire_list_len(Vals) == 2)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects 2 args")]};
        false ->
            {values, Ok1, A} = xaire_deref_mem(al_nth(0, Vals), Dgen, Mem),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, A};
                false ->
                    {values, Ok2, B} = xaire_deref_mem(al_nth(1, Vals), Dgen, Mem),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, B};
                        false -> case (is_number(A) andalso is_number(B)) of
                            true -> Res = case (Rname =:= "rt_b_lt") of
                                true -> (A < B);
                                false -> case (Rname =:= "rt_b_le") of
                                    true -> (A =< B);
                                    false -> case (Rname =:= "rt_b_gt") of
                                        true -> (A > B);
                                        false -> case (Rname =:= "rt_b_ge") of
                                            true -> (A >= B);
                                            false -> (A == B)
                                        end
                                    end
                                end
                            end,
                            {values, true, [
    case al_truthy(Res) of
        true -> true;
        false -> nil
    end
]};
                            false -> case (is_float(A) andalso
                                is_float(B) andalso
                                (not ((Rname =:= "rt_b_le") orelse (Rname =:= "rt_b_ge")))) of
                                true -> {values, true, [
    case al_truthy(xaire_boxed_f64_cmp(Rname, A, B)) of
        true -> true;
        false -> nil
    end
]};
                                false -> {values, nil, [trap, "type", (Rname ++ " expects matching numbers")]}
                            end
                        end
                    end
            end
    end.

%% Dereferences and bounds-checks `(str/slice, i, j)` arguments for `rt_slice_chk` and `rt_str_range_*` routines.
% -spec xaire_check_str_range(any(), any(), any(), xaae_gen_set(), string()) -> any().
xaire_check_str_range(SOp, IOp, JOp, Dgen, Opname) ->
    {values, Ok1, Ds} = xaire_deref(SOp, Dgen),
    case (Ok1 =:= nil orelse Ok1 =:= []) of
        true -> {values, nil, Ds};
        false -> case (not (is_list(Ds) orelse al_truthy(slicep(Ds)))) of
            true -> {values, nil, [trap, "type", (Opname ++ ": expected string or slice")]};
            false -> S0 = case al_truthy(slicep(Ds)) of
                true -> slice_to_string(Ds);
                false -> Ds
            end,
            Slen = al_len(S0),
            {values, Ok2, Di} = xaire_deref(IOp, Dgen),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true -> {values, nil, Di};
                false ->
                    {values, Ok3, Dj} = xaire_deref(JOp, Dgen),
                    case (Ok3 =:= nil orelse Ok3 =:= []) of
                        true -> {values, nil, Dj};
                        false -> case ((not al_truthy(xaire_fixnum_p(Di))) orelse
                            (not al_truthy(xaire_fixnum_p(Dj))) orelse
                            (Di < 0) orelse
                            (Di > Dj) orelse
                            (Dj > Slen)) of
                            true -> {values, nil, [trap, "bounds", (Opname ++ ": range out of bounds")]};
                            false -> {values, true, [S0, Di, Dj]}
                        end
                    end
            end
        end
    end.

%% Extracts total allocation byte size from the upper bits of an AIR-L heap object's header word.
% -spec xaire_href_totb(any(), xaae_mem_map()) -> any().
xaire_href_totb(Addr, Mem) ->
    W = maps:get(Addr, Mem, nil),
    case al_truthy(xaire_tag_head_p(W, wraw)) of
        true -> al_div(al_nth(1, W), 256);
        false -> case is_number(W) of
            true -> al_div(W, 256);
            false -> 0
        end
    end.

%% Reads all boxed `val` elements of a tag-5 heap vector href (header kind 104) into a host list.
% -spec xaire_href_vec_to_list(xaae_mem_map(), any(), integer(), integer(), xaae_any_list()) -> xaae_any_list().
xaire_href_vec_to_list(Mem, Addr, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            xaire_href_vec_to_list(
                Mem,
                Addr,
                al_wrap((I + 1)),
                N,
                al_cons(xaire_mem_load(Mem, ((Addr + 16) + (I * 8)), "val"), Acc)
            )
    end.

%% Unboxes an f64 from a host float, integer, tag-5 kind-216 heap f64 href, or tag-6 heap BigInt href.
% -spec xaire_rt_unbox_f64(any(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_unbox_f64(V, Dgen, Mem) ->
    {values, Okd, Dv} = xaire_deref(V, Dgen),
    case (Okd =:= nil orelse Okd =:= []) of
        true -> {values, nil, Dv};
        false -> case is_float(Dv) of
            true -> {values, true, Dv};
            false -> case is_number(Dv) of
                true -> {values, true, al_f64(Dv)};
                false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 5)) of
                    true -> Hk = xaire_href_hdr_kind(al_nth(1, Dv), Mem),
                    case (is_number(Hk) andalso (Hk == 216)) of
                        true -> {values, true, xaire_unwrap_f64(xaire_mem_load(Mem, (al_nth(1, Dv) + 8), "f64"))};
                        false -> {values, nil, [trap, "type", "expected f64 or number"]}
                    end;
                    false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 6)) of
                        true -> Iv = xaire_href_bigint_val(al_nth(1, Dv), Mem),
                        case is_number(Iv) of
                            true ->
                                Sign = xaire_unwrap_int(xaire_mem_load(Mem, (al_nth(1, Dv) + 8), "i64")),
                                {values, true, case ((Iv == 0) andalso is_number(Sign) andalso (Sign < 0)) of
    true -> xaire_f64_neg_zero();
    false -> al_f64(Iv)
end};
                            false -> {values, nil, [trap, "type", "expected f64 or number"]}
                        end;
                        false -> {values, nil, [trap, "type", "expected f64 or number"]}
                    end
                end
            end
        end
    end.

%% Dereferences an index argument and requires a 61-bit fixnum (or raw i64), rejecting BigInts and non-integers.
% -spec xaire_req_fixnum(any(), xaae_gen_set(), string()) -> any().
xaire_req_fixnum(V, Dgen, Opname) ->
    {values, Ok, Dv} = xaire_deref(V, Dgen),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-i64')) of
            true -> {values, true, al_nth(1, Dv)};
            false -> case al_truthy(xaire_fixnum_p(Dv)) of
                true -> {values, true, Dv};
                false -> {values, nil, [trap, "type", (Opname ++ ": index must be fixnum")]}
            end
        end
    end.

%% Evaluate string-find with the same index boundaries as the native runtime.
% -spec xaire_rt_string_find(xaae_any_list(), xaae_gen_set()) -> any().
xaire_rt_string_find(Vals, Dgen) ->
    case (not (xaire_list_len(Vals) == 3)) of
        true -> {values, nil, [trap, "arity", "rt_b_string_find expects 3 args"]};
        false ->
            {values, Okh, Hay} = xaire_deref(al_nth(0, Vals), Dgen),
            case (Okh =:= nil orelse Okh =:= []) of
                true -> {values, nil, Hay};
                false ->
                    {values, Okn, Needle} = xaire_deref(al_nth(1, Vals), Dgen),
                    case (Okn =:= nil orelse Okn =:= []) of
                        true -> {values, nil, Needle};
                        false -> case (not (is_list(Hay) andalso is_list(Needle))) of
                            true -> {values, nil, [trap, "type", "rt_b_string_find expects strings"]};
                            false -> {values, Oki, Start} = xaire_req_fixnum(al_nth(2, Vals), Dgen, "rt_b_string_find"),
                            case (Oki =:= nil orelse Oki =:= []) of
                                true -> {values, nil, Start};
                                false -> case (Start > al_len(Hay)) of
                                    true -> {values, true, [-1]};
                                    false -> From = case (Start < 0) of
                                        true -> 0;
                                        false -> Start
                                    end,
                                    {values, true, [string_find(Hay, Needle, From)]}
                                end
                            end
                        end
                    end
            end
    end.

%% Wraps a negative string index by adding length and clamps the result into [0, slen] for `rt_b_substring`.
% -spec xaire_clamp_str_idx(integer(), integer()) -> integer().
xaire_clamp_str_idx(Idx, Slen) ->
    I1 = case (Idx < 0) of
        true -> (Idx + Slen);
        false -> Idx
    end,
    case (I1 < 0) of
        true -> 0;
        false -> case (I1 > Slen) of
            true -> Slen;
            false -> I1
        end
    end.

%% Cycle-guarded helper indexing a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
% local
% -spec xaire_rt_nth_vis(integer(), any(), xaae_gen_set(), xaae_mem_map(), xaae_gen_set()) -> any().
xaire_rt_nth_vis(I, Xs, Dgen, Mem, Vis) ->
    {values, Ok0, Dv0} = xaire_deref(Xs, Dgen),
    case (Ok0 =:= nil orelse Ok0 =:= []) of
        true -> {values, nil, Dv0};
        false -> case (al_truthy(xaire_tag_head_p(Dv0, 'xaire-href')) andalso
            (al_nth(2, Dv0) == 1) andalso
            (not (Mem =:= nil orelse Mem =:= []))) of
            true -> Addr = al_nth(1, Dv0),
            case (I == 0) of
                true -> {values, true, [xaire_mem_load(Mem, (Addr + 8), "val")]};
                false -> case maps:is_key(Addr, Vis) of
                    true -> {values, nil, [trap, "fuel", "cyclic heap list in nth"]};
                    false -> xaire_rt_nth_vis(
                        (I - 1),
                        xaire_mem_load(Mem, (Addr + 16), "val"),
                        Dgen,
                        Mem,
                        al_put(Vis, Addr, true)
                    )
                end
            end;
            false -> case ((is_list(Dv0) andalso Dv0 =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv0))) andalso
                (not al_truthy(xaire_special_val_p(Dv0)))) of
                true -> case (I == 0) of
                    true -> {values, true, [al_car(Dv0)]};
                    false -> xaire_rt_nth_vis((I - 1), al_cdr(Dv0), Dgen, Mem, Vis)
                end;
                false -> {values, true, [nil]}
            end
        end
    end.

%% Tail-recursively indexes a list (host pairs or tag-1 hrefs) for `rt_b_nth`, returning nil past the end.
% -spec xaire_rt_nth_loop(integer(), any(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_nth_loop(I, Xs, Dgen, Mem) ->
    xaire_rt_nth_vis(I, Xs, Dgen, Mem, #{}).

%% Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
% local
% -spec xaire_rt_reverse_vis(any(), xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_gen_set()) -> any().
xaire_rt_reverse_vis(Xs, Acc, Dgen, Mem, Vis) ->
    {values, Ok0, Dv0} = xaire_deref(Xs, Dgen),
    case (Ok0 =:= nil orelse Ok0 =:= []) of
        true -> {values, nil, Dv0};
        false -> case (al_truthy(xaire_tag_head_p(Dv0, 'xaire-href')) andalso
            (al_nth(2, Dv0) == 1) andalso
            (not (Mem =:= nil orelse Mem =:= []))) of
            true -> Addr = al_nth(1, Dv0),
            case maps:is_key(Addr, Vis) of
                true -> {values, nil, [trap, "fuel", "cyclic heap list in reverse"]};
                false ->
                    xaire_rt_reverse_vis(
                        xaire_mem_load(Mem, (Addr + 16), "val"),
                        al_cons(xaire_mem_load(Mem, (Addr + 8), "val"), Acc),
                        Dgen,
                        Mem,
                        al_put(Vis, Addr, true)
                    )
            end;
            false -> case ((is_list(Dv0) andalso Dv0 =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv0))) andalso
                (not al_truthy(xaire_special_val_p(Dv0)))) of
                true -> xaire_rt_reverse_vis(al_cdr(Dv0), al_cons(al_car(Dv0), Acc), Dgen, Mem, Vis);
                false -> {values, true, Acc}
            end
        end
    end.

%% Tail-recursively reverses a list (host pairs or tag-1 hrefs) stopping at any non-pair, matching `rt_b_reverse`.
% -spec xaire_rt_reverse_loop(any(), xaae_any_list(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_reverse_loop(Xs, Acc, Dgen, Mem) ->
    xaire_rt_reverse_vis(Xs, Acc, Dgen, Mem, #{}).

%% Converts an f64 to a signed 64-bit integer with exact IEEE-754 range checks matching `rt_b_f64_to_int`.
% -spec xaire_rt_f64_to_int(float(), xaae_arena_stack()) -> any().
xaire_rt_f64_to_int(Fv, Astk) ->
    Bits = xaire_f64_to_bits(Fv),
    AbsBits = al_mod(Bits, xaire_i64_half()),
    case (AbsBits >= 4890909195324358656) of
        true -> case (Bits == 14114281232179134464) of
            true -> {values, true, [xaire_wrap_arena(xaire_i64_min(), Astk)]};
            false -> {values, nil, [trap, "overflow", "f64->int: value is NaN, infinite, or outside the 64-bit integer range"]}
        end;
        false -> Iv = trunc(Fv),
        {values, true, [
    case al_truthy(xaire_fixnum_p(Iv)) of
        true -> Iv;
        false -> xaire_wrap_arena(Iv, Astk)
    end
]}
    end.

%% Resolve packed-vector, slice and builder entries to the trusted host builtins and their arities.
% -spec xaire_packed_rt_spec(string()) -> any().
xaire_packed_rt_spec(Rname) ->
    case Rname of
        "rt_b_i64_vec_from_list" -> al_cons(1, 'i64-vec-from-list');
        "rt_b_i64_vec_make" -> al_cons(2, 'i64-vec-make');
        "rt_b_i64_vecp" -> al_cons(1, 'i64-vecp');
        "rt_b_i64_vec_len" -> al_cons(1, 'i64-vec-len');
        "rt_b_i64_vec_ref" -> al_cons(2, 'i64-vec-ref');
        AlCase_1 when AlCase_1 =:= "rt_b_i64_vec_set"; AlCase_1 =:= "rt_fbip_i64_vec_set" -> al_cons(3, 'i64-vec-set');
        "rt_b_i64_vec_sum" -> al_cons(1, 'i64-vec-sum');
        "rt_b_f64_vec_from_list" -> al_cons(1, 'f64-vec-from-list');
        "rt_b_f64_vecp" -> al_cons(1, 'f64-vecp');
        "rt_b_f64_vec_len" -> al_cons(1, 'f64-vec-len');
        "rt_b_f64_vec_ref" -> al_cons(2, 'f64-vec-ref');
        AlCase_2 when AlCase_2 =:= "rt_b_f64_vec_set"; AlCase_2 =:= "rt_fbip_f64_vec_set" -> al_cons(3, 'f64-vec-set');
        "rt_b_f64_vec_sum" -> al_cons(1, 'f64-vec-sum');
        "rt_b_f64_vec_dot" -> al_cons(2, 'f64-vec-dot');
        "rt_b_f64_vec_add" -> al_cons(2, 'f64-vec-add');
        "rt_b_f64_vec_mul" -> al_cons(2, 'f64-vec-mul');
        "rt_b_f64_vec_scale" -> al_cons(2, 'f64-vec-scale');
        AlCase_3 when AlCase_3 =:= "rt_b_f64_vec_axpy"; AlCase_3 =:= "rt_fbip_f64_vec_axpy" -> al_cons(3, 'f64-vec-axpy');
        "rt_b_f32_vec_from_list" -> al_cons(1, 'f32-vec-from-list');
        "rt_b_f32_vec_make" -> al_cons(2, 'f32-vec-make');
        "rt_b_f64_vec_make" -> al_cons(2, 'f64-vec-make');
        "rt_b_f32_vecp" -> al_cons(1, 'f32-vecp');
        "rt_b_f32_vec_len" -> al_cons(1, 'f32-vec-len');
        "rt_b_f32_vec_ref" -> al_cons(2, 'f32-vec-ref');
        AlCase_4 when AlCase_4 =:= "rt_b_f32_vec_set"; AlCase_4 =:= "rt_fbip_f32_vec_set" -> al_cons(3, 'f32-vec-set');
        "rt_b_f32_vec_sum" -> al_cons(1, 'f32-vec-sum');
        "rt_b_f32_vec_dot" -> al_cons(2, 'f32-vec-dot');
        "rt_b_f32_vec_add" -> al_cons(2, 'f32-vec-add');
        "rt_b_f32_vec_scale" -> al_cons(2, 'f32-vec-scale');
        "rt_b_i32_vec_from_list" -> al_cons(1, 'i32-vec-from-list');
        "rt_b_i32_vec_make" -> al_cons(2, 'i32-vec-make');
        "rt_b_i32_vecp" -> al_cons(1, 'i32-vecp');
        "rt_b_i32_vec_len" -> al_cons(1, 'i32-vec-len');
        "rt_b_i32_vec_ref" -> al_cons(2, 'i32-vec-ref');
        AlCase_5 when AlCase_5 =:= "rt_b_i32_vec_set"; AlCase_5 =:= "rt_fbip_i32_vec_set" -> al_cons(3, 'i32-vec-set');
        "rt_b_i32_vec_sum" -> al_cons(1, 'i32-vec-sum');
        "rt_b_i32_vec_dot" -> al_cons(2, 'i32-vec-dot');
        "rt_b_i32_vec_add" -> al_cons(2, 'i32-vec-add');
        "rt_b_u8_vec_from_list" -> al_cons(1, 'u8-vec-from-list');
        "rt_b_u8_vec_make" -> al_cons(2, 'u8-vec-make');
        "rt_b_u8_vecp" -> al_cons(1, 'u8-vecp');
        "rt_b_u8_vec_len" -> al_cons(1, 'u8-vec-len');
        "rt_b_u8_vec_ref" -> al_cons(2, 'u8-vec-ref');
        AlCase_6 when AlCase_6 =:= "rt_b_u8_vec_set"; AlCase_6 =:= "rt_fbip_u8_vec_set" -> al_cons(3, 'u8-vec-set');
        "rt_b_u8_vec_u16_at" -> al_cons(2, 'u8-vec-u16-at');
        "rt_b_u8_vec_u32_at" -> al_cons(2, 'u8-vec-u32-at');
        "rt_b_u8_vec_u56_at" -> al_cons(2, 'u8-vec-u56-at');
        AlCase_7 when AlCase_7 =:= "rt_b_u8_vec_set_u16"; AlCase_7 =:= "rt_fbip_u8_vec_set_u16" -> al_cons(3, 'u8-vec-set-u16');
        AlCase_8 when AlCase_8 =:= "rt_b_u8_vec_set_u32"; AlCase_8 =:= "rt_fbip_u8_vec_set_u32" -> al_cons(3, 'u8-vec-set-u32');
        AlCase_9 when AlCase_9 =:= "rt_b_u8_vec_set_u56"; AlCase_9 =:= "rt_fbip_u8_vec_set_u56" -> al_cons(3, 'u8-vec-set-u56');
        AlCase_10 when AlCase_10 =:= "rt_b_u8_vec_copy"; AlCase_10 =:= "rt_fbip_u8_vec_copy" -> al_cons(5, 'u8-vec-copy');
        AlCase_11 when AlCase_11 =:= "rt_b_u8_vec_fill"; AlCase_11 =:= "rt_fbip_u8_vec_fill" -> al_cons(4, 'u8-vec-fill');
        "rt_b_u8_vec_eq_range" -> al_cons(5, 'u8-vec-eq-range');
        "rt_b_u8_vec_sum" -> al_cons(1, 'u8-vec-sum');
        "rt_b_u8_vec_find" -> al_cons(3, 'u8-vec-find');
        "rt_b_slice" -> al_cons(3, slice);
        "rt_b_slicep" -> al_cons(1, slicep);
        "rt_b_slice_len" -> al_cons(1, 'slice-len');
        "rt_b_slice_ref" -> al_cons(2, 'slice-ref');
        "rt_b_slice_to_string" -> al_cons(1, 'slice-to-string');
        "rt_b_slice_to_symbol" -> al_cons(1, 'slice-to-symbol');
        "rt_b_slice_eq" -> al_cons(2, 'slice-eq');
        "rt_b_strbuf_new" -> al_cons(1, 'strbuf-new');
        "rt_b_strbuf_len" -> al_cons(1, 'strbuf-len');
        AlCase_12 when AlCase_12 =:= "rt_b_strbuf_to_str"; AlCase_12 =:= "rt_fbip_strbuf_to_str" -> al_cons(1, 'strbuf-to-str');
        AlCase_13 when AlCase_13 =:= "rt_b_strbuf_push_byte"; AlCase_13 =:= "rt_fbip_strbuf_push_byte" -> al_cons(2, 'strbuf-push-byte!');
        AlCase_14 when AlCase_14 =:= "rt_b_strbuf_push_str"; AlCase_14 =:= "rt_fbip_strbuf_push_str" -> al_cons(2, 'strbuf-push-str!');
        AlCase_15 when AlCase_15 =:= "rt_b_strbuf_push_slice"; AlCase_15 =:= "rt_fbip_strbuf_push_slice" -> al_cons(4, 'strbuf-push-slice!');
        AlCase_16 when AlCase_16 =:= "rt_b_strbuf_push_backref"; AlCase_16 =:= "rt_fbip_strbuf_push_backref" -> al_cons(3, 'strbuf-push-backref!');
        AlCase_17 when AlCase_17 =:= "rt_b_strbuf_push_i64"; AlCase_17 =:= "rt_fbip_strbuf_push_i64" -> al_cons(2, 'strbuf-push-i64!');
        AlCase_18 when AlCase_18 =:= "rt_b_strbuf_push_u16"; AlCase_18 =:= "rt_fbip_strbuf_push_u16" -> al_cons(2, 'strbuf-push-u16!');
        AlCase_19 when AlCase_19 =:= "rt_b_strbuf_push_u32"; AlCase_19 =:= "rt_fbip_strbuf_push_u32" -> al_cons(2, 'strbuf-push-u32!');
        AlCase_20 when AlCase_20 =:= "rt_b_strbuf_push_u56"; AlCase_20 =:= "rt_fbip_strbuf_push_u56" -> al_cons(2, 'strbuf-push-u56!');
        AlCase_21 when AlCase_21 =:= "rt_b_strbuf_push_u64"; AlCase_21 =:= "rt_fbip_strbuf_push_u64" -> al_cons(2, 'strbuf-push-u64!');
        AlCase_22 when AlCase_22 =:= "rt_b_strbuf_push_f64"; AlCase_22 =:= "rt_fbip_strbuf_push_f64" -> al_cons(2, 'strbuf-push-f64!');
        AlCase_23 when AlCase_23 =:= "rt_b_strbuf_push_f32"; AlCase_23 =:= "rt_fbip_strbuf_push_f32" -> al_cons(2, 'strbuf-push-f32!');
        AlCase_24 when AlCase_24 =:= "rt_b_strbuf_clear"; AlCase_24 =:= "rt_fbip_strbuf_clear" -> al_cons(1, 'strbuf-clear!');
        "rt_b_f64_to_bits" -> al_cons(1, 'f64->bits');
        "rt_b_bits_to_f64" -> al_cons(1, 'bits->f64');
        "rt_b_i64_popcnt" -> al_cons(1, 'i64-popcnt');
        "rt_b_i64_ctz" -> al_cons(1, 'i64-ctz');
        "rt_b_i64_clz" -> al_cons(1, 'i64-clz');
        "rt_b_crc32_ieee_str" -> al_cons(4, 'crc32-ieee-str');
        "rt_b_crc32_ieee_u8_vec" -> al_cons(4, 'crc32-ieee-u8-vec');
        "rt_b_adler32_update" -> al_cons(4, 'adler32-update');
        "rt_b_adler32_combine" -> al_cons(3, 'adler32-combine');
        _ -> xaire_packed_rt_spec_ext(Rname)
    end.

%% Resolve u64 word-arithmetic, u8-vec blit/copy-str, and sha256-slice runtime entries to host builtins.
% local
% -spec xaire_packed_rt_spec_ext(string()) -> any().
xaire_packed_rt_spec_ext(Rname) ->
    case Rname of
        AlCase_1 when AlCase_1 =:= "rt_b_u8_vec_copy_str"; AlCase_1 =:= "rt_fbip_u8_vec_copy_str" -> al_cons(3, 'u8-vec-copy-str');
        AlCase_2 when AlCase_2 =:= "rt_b_u8_vec_copy_str_2d"; AlCase_2 =:= "rt_fbip_u8_vec_copy_str_2d" -> al_cons(5, 'u8-vec-copy-str-2d');
        AlCase_3 when AlCase_3 =:= "rt_b_u8_vec_blit_2d"; AlCase_3 =:= "rt_fbip_u8_vec_blit_2d" -> al_cons(8, 'u8-vec-blit-2d');
        "rt_b_bytes_sha256_slice" -> al_cons(4, 'bytes-sha256-slice');
        "rt_b_u64" -> al_cons(1, u64);
        "rt_b_u64_to_i64" -> al_cons(1, 'u64->i64');
        "rt_b_u64_not" -> al_cons(1, 'u64-not');
        "rt_b_u64_bswap" -> al_cons(1, 'u64-bswap');
        "rt_b_u64_add" -> al_cons(2, 'u64+');
        "rt_b_u64_sub" -> al_cons(2, 'u64-');
        "rt_b_u64_mul" -> al_cons(2, 'u64*');
        "rt_b_u64_mulhi" -> al_cons(2, 'u64-mulhi');
        "rt_b_u64_div" -> al_cons(2, 'u64-div');
        "rt_b_u64_rem" -> al_cons(2, 'u64-rem');
        "rt_b_u64_add_carry" -> al_cons(2, 'u64-add-carry');
        "rt_b_u64_sub_borrow" -> al_cons(2, 'u64-sub-borrow');
        "rt_b_u64_and" -> al_cons(2, 'u64-and');
        "rt_b_u64_or" -> al_cons(2, 'u64-or');
        "rt_b_u64_xor" -> al_cons(2, 'u64-xor');
        "rt_b_u64_shl" -> al_cons(2, 'u64-shl');
        "rt_b_u64_shr" -> al_cons(2, 'u64-shr');
        "rt_b_u64_sar" -> al_cons(2, 'u64-sar');
        "rt_b_u64_rotl" -> al_cons(2, 'u64-rotl');
        "rt_b_u64_rotr" -> al_cons(2, 'u64-rotr');
        "rt_b_u64_eq" -> al_cons(2, 'u64=');
        "rt_b_u64_lt" -> al_cons(2, 'u64<');
        "rt_b_u64_le" -> al_cons(2, 'u64<=');
        "rt_b_u64_gt" -> al_cons(2, 'u64>');
        "rt_b_u64_ge" -> al_cons(2, 'u64>=');
        _ -> nil
    end.

%% Check arena liveness before reifying a tag-1 heap cell or boxed lane from AIR-L memory.
% -spec xaire_packed_deref(any(), xaae_gen_set(), xaae_int_map(), xaae_mem_map()) -> any().
xaire_packed_deref(X, Dgen, Agen, Mem) ->
    {values, Ok, Dv} = xaire_deref_live_href(X, Dgen, Agen),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> xaire_deref_mem(Dv, Dgen, Mem)
    end.

%% Dismantle the VM list spine first (including AIR-L heap pairs); never send VM wrappers to the host builtin.
% -spec xaire_packed_list(any(), xaae_gen_set(), xaae_int_map(), xaae_mem_map(), xaae_any_list()) -> any().
xaire_packed_list(Xs, Dgen, Agen, Mem, Acc) ->
    {values, Ok, Dv} = xaire_packed_deref(Xs, Dgen, Agen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (Dv =:= nil orelse Dv =:= []) of
            true -> {values, true, lists:reverse(Acc)};
            false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv))) andalso
                (not al_truthy(xaire_special_val_p(Dv)))) of
                true -> xaire_packed_list(al_cdr(Dv), Dgen, Agen, Mem, al_cons(al_car(Dv), Acc));
                false -> {values, nil, [trap, "pair", "Expected pair"]}
            end
        end
    end.

%% Dereference argument values, reifying boxed f64 and preserving any VM arena-lifetime trap.
% -spec xaire_packed_args(xaae_any_list(), xaae_gen_set(), xaae_int_map(), xaae_mem_map(), xaae_any_list()) -> any().
xaire_packed_args(Xs, Dgen, Agen, Mem, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            {values, Ok, Dv} = xaire_packed_deref(al_car(Xs), Dgen, Agen, Mem),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dv};
                false -> xaire_packed_args(al_cdr(Xs), Dgen, Agen, Mem, al_cons(Dv, Acc))
            end
    end.

%% Recover the native error type name for a virtual value passed to the host as a wrapper.
% local
% -spec xaire_virtual_type_name(any(), xaae_mem_map()) -> string() | nil.
xaire_virtual_type_name(V, Mem) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-clo')) of
        true -> "function";
        false -> case al_truthy(xaire_tag_head_p(V, 'xaire-struct')) of
            true -> case (al_nth(1, V) =:= "vec") of
                true -> "vec";
                false -> "struct"
            end;
            false -> case (al_truthy(xaire_tag_head_p(V, 'xaire-fut')) orelse
                al_truthy(xaire_tag_head_p(V, 'xaire-hamt-fallback'))) of
                true -> "object";
                false -> case al_truthy(xaire_tag_head_p(V, 'xaire-href')) of
                    true -> case al_nth(2, V) of
                        1 -> "pair";
                        2 -> "string";
                        3 -> "symbol";
                        4 -> "function";
                        6 -> "integer";
                        5 -> case xaire_href_hdr_kind(al_nth(1, V), Mem) of
                            56 -> "f64-vec";
                            72 -> "pid";
                            88 -> "f32-vec";
                            104 -> "vec";
                            AlCase_1 when AlCase_1 =:= 120; AlCase_1 =:= 152 -> "struct";
                            136 -> "i64-vec";
                            168 -> "map";
                            184 -> "i32-vec";
                            200 -> "slice";
                            216 -> "f64";
                            248 -> "u8-vec";
                            _ -> "object"
                        end;
                        _ -> "object"
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Run a checked host builtin and translate its native error into a catchable interpreter trap.
% !caps: !try
% -spec xaire_packed_apply(string(), any(), xaae_any_list(), xaae_arena_stack(), xaae_mem_map()) -> any().
xaire_packed_apply(Rname, F, Args, Astk, Mem) ->
    R = al_try(fun() -> al_apply(F, Args) end),
    case (al_at(R, 0) =:= ok) of
        true ->
            V = al_at(R, 1),
            {values, true, [
    case ((V =:= nil orelse V =:= []) orelse is_atom(V) orelse al_truthy(xaire_fixnum_p(V))) of
        true -> V;
        false -> xaire_wrap_arena(V, Astk)
    end
]};
        false ->
            Raw = al_at(R, 1),
            N = case is_list(Raw) of
                true -> al_len(Raw);
                false -> 0
            end,
            Msg = case ((N > 0) andalso (al_at(Raw, al_wrap((N - 1))) =:= 10)) of
                true -> al_sub(Raw, 0, al_wrap((N - 1)));
                false -> Raw
            end,
            Kind = case ((Msg =:= "Index out of bounds") orelse
                (is_list(Msg) andalso
                    (al_len(Msg) >= 24) andalso
                    (al_sub(Msg, 0, 24) =:= "Vector size out of range"))) of
                true -> "bounds";
                false -> case (Msg =:= "Expected pair") of
                    true -> "pair";
                    false -> case (Msg =:= "Division by zero") of
                        true -> "div0";
                        false -> "type"
                    end
                end
            end,
            BitsOp = ((Rname =:= "rt_b_f64_to_bits") orelse (Rname =:= "rt_b_bits_to_f64")),
            StrbufOp = case BitsOp of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case string_eq_at(Rname, 0, "rt_b_strbuf_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            string_eq_at(Rname, 0, "rt_fbip_strbuf_")
                    end
            end,
            Prefix = case (not (al_truthy(StrbufOp) andalso is_list(Msg))) of
                true -> nil;
                false -> case al_truthy(string_eq_at(Msg, 0, "strbuf: expected builder, got ")) of
                    true -> "strbuf: expected builder, got ";
                    false -> case (al_truthy(string_eq_at(Msg, 0, "expected an f64 value, got ")) andalso
                        (al_truthy(BitsOp) orelse al_pairp(al_cdr(Args)))) of
                        true -> "expected an f64 value, got ";
                        false -> nil
                    end
                end
            end,
            VirtualType = case (Prefix =:= nil orelse Prefix =:= []) of
                true -> nil;
                false -> case (al_truthy(BitsOp) orelse al_truthy(string_eq_at(Prefix, 0, "strbuf"))) of
                    true -> xaire_virtual_type_name(al_car(Args), Mem);
                    false -> xaire_virtual_type_name(al_car(al_cdr(Args)), Mem)
                end
            end,
            {values, nil, [
    trap,
    Kind,
    case al_truthy(VirtualType) of
        true -> (Prefix ++ VirtualType ++ "\n");
        false -> case al_truthy(StrbufOp) of
            true -> Raw;
            false -> Msg
        end
    end
]}
    end.

%% Dispatch constructor and accessor calls through the same fallback for AIR-H, AIR-L and builtin closures.
% !caps: !try
% -spec xaire_call_packed_rt(string(), any(), xaae_any_list(), xaae_state()) -> any().
xaire_call_packed_rt(Rname, Spec, Vals, St) ->
    Argc = al_car(Spec),
    F = al_cdr(Spec),
    Dgen = xaire_st_dgen(St),
    Agen = xaire_st_agen(St),
    Mem = xaire_st_mem(St),
    Astk = xaire_st_astk(St),
    case (not (xaire_list_len(Vals) == Argc)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects " ++ al_str(Argc) ++ " args")]};
        false -> case ((al_len(Rname) >= 10) andalso
            (al_sub(Rname, al_wrap((al_len(Rname) - 10)), al_len(Rname)) =:= "_from_list")) of
            true -> {values, Ok, Xs} = xaire_packed_list(al_car(Vals), Dgen, Agen, Mem, nil),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Xs};
                false ->
                    {values, Ok2, Elems} = xaire_packed_args(Xs, Dgen, Agen, Mem, nil),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Elems};
                        false -> xaire_packed_apply(Rname, F, [Elems], Astk, Mem)
                    end
            end;
            false -> {values, Ok_1, Args} = xaire_packed_args(Vals, Dgen, Agen, Mem, nil),
            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                true -> {values, nil, Args};
                false -> xaire_packed_apply(Rname, F, Args, Astk, Mem)
            end
        end
    end.

%% Recognize the same byte primitives from a direct runtime call or a first-class builtin closure.
% -spec xaire_byte_op(string()) -> any().
xaire_byte_op(Key) ->
    case Key of
        AlCase_1 when AlCase_1 =:= "bytes-byte"; AlCase_1 =:= "rt_b_bytes_byte" -> ["rt_b_bytes_byte", 1, byte];
        AlCase_2 when AlCase_2 =:= "bytes-u32"; AlCase_2 =:= "rt_b_bytes_u32" -> ["rt_b_bytes_u32", 1, u32];
        AlCase_3 when AlCase_3 =:= "bytes-u64"; AlCase_3 =:= "rt_b_bytes_u64" -> ["rt_b_bytes_u64", 1, u64];
        AlCase_4 when AlCase_4 =:= "bytes-concat"; AlCase_4 =:= "rt_b_bytes_concat" -> ["rt_b_bytes_concat", 1, concat];
        AlCase_5 when AlCase_5 =:= "bytes-u32-at"; AlCase_5 =:= "rt_b_bytes_u32_at" -> ["rt_b_bytes_u32_at", 2, 'u32-at', 4];
        AlCase_6 when AlCase_6 =:= "bytes-u16-at"; AlCase_6 =:= "rt_b_bytes_u16_at" -> ["rt_b_bytes_u16_at", 2, 'u16-at', 2];
        AlCase_7 when AlCase_7 =:= "bytes-u56-at"; AlCase_7 =:= "rt_b_bytes_u56_at" -> ["rt_b_bytes_u56_at", 2, 'u56-at', 7];
        AlCase_8 when AlCase_8 =:= "bytes-u16be-at"; AlCase_8 =:= "rt_b_bytes_u16be_at" -> ["rt_b_bytes_u16be_at", 2, 'u16be-at', 2];
        AlCase_9 when AlCase_9 =:= "bytes-u32be-at"; AlCase_9 =:= "rt_b_bytes_u32be_at" -> ["rt_b_bytes_u32be_at", 2, 'u32be-at', 4];
        AlCase_10 when AlCase_10 =:= "bytes-f64-at"; AlCase_10 =:= "rt_b_bytes_f64_at" -> ["rt_b_bytes_f64_at", 2, 'f64-at', 8];
        AlCase_11 when AlCase_11 =:= "bytes-f32-at"; AlCase_11 =:= "rt_b_bytes_f32_at" -> ["rt_b_bytes_f32_at", 2, 'f32-at', 4];
        AlCase_12 when AlCase_12 =:= "bytes-f64be-at"; AlCase_12 =:= "rt_b_bytes_f64be_at" -> ["rt_b_bytes_f64be_at", 2, 'f64be-at', 8];
        AlCase_13 when AlCase_13 =:= "bytes-u64-at"; AlCase_13 =:= "rt_b_bytes_u64_at" -> ["rt_b_bytes_u64_at", 2, 'u64-at', 8];
        AlCase_14 when AlCase_14 =:= "bytes-i64-at"; AlCase_14 =:= "rt_b_bytes_i64_at" -> ["rt_b_bytes_i64_at", 2, 'i64-at', 8];
        AlCase_15 when AlCase_15 =:= "bytes-patch-u32"; AlCase_15 =:= "rt_b_bytes_patch_u32" -> ["rt_b_bytes_patch_u32", 3, patch, 4];
        AlCase_16 when AlCase_16 =:= "bytes-skip-ws"; AlCase_16 =:= "rt_b_bytes_skip_ws" -> ["rt_b_bytes_skip_ws", 2, ws];
        AlCase_17 when AlCase_17 =:= "bytes-scan-atom"; AlCase_17 =:= "rt_b_bytes_scan_atom" -> ["rt_b_bytes_scan_atom", 2, atom];
        AlCase_18 when AlCase_18 =:= "bytes-find-byte"; AlCase_18 =:= "rt_b_bytes_find_byte" -> ["rt_b_bytes_find_byte", 3, find];
        AlCase_19 when AlCase_19 =:= "bytes-find-non-ascii"; AlCase_19 =:= "rt_b_bytes_find_non_ascii" -> ["rt_b_bytes_find_non_ascii", 2, 'non-ascii'];
        AlCase_20 when AlCase_20 =:= "bytes-find-html-special"; AlCase_20 =:= "rt_b_bytes_find_html_special" -> ["rt_b_bytes_find_html_special", 2, html];
        AlCase_21 when AlCase_21 =:= "bytes-find-byte-in"; AlCase_21 =:= "rt_b_bytes_find_byte_in" -> ["rt_b_bytes_find_byte_in", 4, 'find-in'];
        AlCase_22 when AlCase_22 =:= "bytes-find-json-special"; AlCase_22 =:= "rt_b_bytes_find_json_special" -> ["rt_b_bytes_find_json_special", 3, special];
        AlCase_23 when AlCase_23 =:= "bytes-skip-json-ws"; AlCase_23 =:= "rt_b_bytes_skip_json_ws" -> ["rt_b_bytes_skip_json_ws", 3, 'json-ws'];
        AlCase_24 when AlCase_24 =:= "bytes-write-file"; AlCase_24 =:= "rt_b_bytes_write_file" -> ["rt_b_bytes_write_file", 3, write];
        AlCase_25 when AlCase_25 =:= "bytes-xxh32"; AlCase_25 =:= "rt_b_bytes_xxh32" -> ["rt_b_bytes_xxh32", 4, xxh32];
        AlCase_26 when AlCase_26 =:= "bytes-xxh64"; AlCase_26 =:= "rt_b_bytes_xxh64" -> ["rt_b_bytes_xxh64", 4, xxh64];
        AlCase_27 when AlCase_27 =:= "bytes-xxh64-low"; AlCase_27 =:= "rt_b_bytes_xxh64_low" -> ["rt_b_bytes_xxh64_low", 4, 'xxh64-low'];
        _ -> nil
    end.

%% Interpret the range hashes like the native rt_w1d_xxh_entry: a string ("Expected string"), then three exact
%% integers ("Expected integer"), then 0 <= start <= end <= (len s); the host builtin hashes the range and a BigInt
%% XXH64 is arena-wrapped like every interpreted allocation.
% -spec xaire_byte_xxh(atom(), xaae_any_list(), xaae_gen_set(), xaae_arena_stack(), xaae_mem_map()) -> any().
xaire_byte_xxh(Op, Args, Dgen, Astk, Mem) ->
    {values, OkS, S} = xaire_deref_mem(al_nth(0, Args), Dgen, Mem),
    {values, OkA, A} = xaire_deref_mem(al_nth(1, Args), Dgen, Mem),
    {values, OkB, B} = xaire_deref_mem(al_nth(2, Args), Dgen, Mem),
    {values, OkK, K} = xaire_deref_mem(al_nth(3, Args), Dgen, Mem),
    case (OkS =:= nil orelse OkS =:= []) of
        true -> {values, nil, S};
        false -> case (OkA =:= nil orelse OkA =:= []) of
            true -> {values, nil, A};
            false -> case (OkB =:= nil orelse OkB =:= []) of
                true -> {values, nil, B};
                false -> case (OkK =:= nil orelse OkK =:= []) of
                    true -> {values, nil, K};
                    false -> case (not is_list(S)) of
                        true -> {values, nil, [trap, "type", "Expected string"]};
                        false -> case (not (al_truthy(integerp(A)) andalso al_truthy(integerp(B)) andalso al_truthy(integerp(K)))) of
                            true -> {values, nil, [trap, "type", "Expected integer"]};
                            false -> case ((not al_truthy(fixnump(A))) orelse
                                (not al_truthy(fixnump(B))) orelse
                                (A < 0) orelse
                                (B < A) orelse
                                (B > al_len(S))) of
                                true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                false -> H = case Op of
                                    xxh32 -> bytes_xxh32(S, A, B, K);
                                    xxh64 -> bytes_xxh64(S, A, B, K);
                                    _ -> bytes_xxh64_low(S, A, B, K)
                                end,
                                {values, true, [
    case al_truthy(fixnump(H)) of
        true -> H;
        false -> xaire_wrap_arena(H, Astk)
    end
]}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Resolve the interpreted cons spine and each arena-wrapped string before concatenating.
% -spec xaire_byte_concat(any(), xaae_gen_set(), xaae_mem_map(), xaae_str_list()) -> any().
xaire_byte_concat(Xs, Dgen, Mem, Acc) ->
    {values, Ok, Rest} = xaire_deref_mem(Xs, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Rest};
        false -> case (Rest =:= nil orelse Rest =:= []) of
            true -> {values, true, bytes_concat(lists:reverse(Acc))};
            false -> case ((not (is_list(Rest) andalso Rest =/= [])) orelse
                al_truthy(xaire_raw_p(Rest)) orelse
                al_truthy(xaire_special_val_p(Rest))) of
                true -> {values, nil, [trap, "type", "Expected pair"]};
                false -> {values, OkItem, Item} = xaire_deref_mem(al_car(Rest), Dgen, Mem),
                case (OkItem =:= nil orelse OkItem =:= []) of
                    true -> {values, nil, Item};
                    false -> case (not is_list(Item)) of
                        true -> {values, nil, [trap, "type", "Expected string"]};
                        false -> xaire_byte_concat(al_cdr(Rest), Dgen, Mem, al_cons(Item, Acc))
                    end
                end
            end
        end
    end.

%% Distinguish reader/patch range checks from scanner offsets (which clamp in the native primitive).
% -spec xaire_byte_indexed(atom(), any(), string(), xaae_any_list(), xaae_gen_set(), xaae_arena_stack(), xaae_mem_map()) -> any().
xaire_byte_indexed(Op, Width, Text, Args, Dgen, Astk, Mem) ->
    {values, Ok, I} = xaire_deref_mem(al_car(Args), Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, I};
        false -> case ((not al_truthy(xaire_fixnum_p(I))) orelse
            (al_truthy(Width) andalso ((I < 0) orelse ((I + Width) > al_len(Text))))) of
            true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
            false -> case (Op =:= ws) of
                true -> {values, true, [bytes_skip_ws(Text, I)]};
                false -> case (Op =:= atom) of
                    true -> {values, true, [bytes_scan_atom(Text, I)]};
                    false -> case (Op =:= html) of
                        true -> {values, true, [bytes_find_html_special(Text, I)]};
                        false -> case (Op =:= 'non-ascii') of
                            true -> case ((I < 0) orelse (I > al_len(Text))) of
                                true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                false -> {values, true, [bytes_find_non_ascii(Text, I)]}
                            end;
                            false -> case (Op =:= patch) of
                                true -> {values, OkValue, N} = xaire_deref_mem(al_car(al_cdr(Args)), Dgen, Mem),
                                case (OkValue =:= nil orelse OkValue =:= []) of
                                    true -> {values, nil, N};
                                    false -> case (not is_number(N)) of
                                        true -> {values, nil, [trap, "type", "Expected integer"]};
                                        false -> {values, true, [xaire_wrap_arena(bytes_patch_u32(Text, I, al_mod(N, 4294967296)), Astk)]}
                                    end
                                end;
                                false -> case ((Op =:= 'find-in') orelse (Op =:= special) orelse (Op =:= 'json-ws')) of
                                    true -> {values, OkEnd, End} = xaire_deref_mem(al_car(al_cdr(Args)), Dgen, Mem),
                                    case (OkEnd =:= nil orelse OkEnd =:= []) of
                                        true -> {values, nil, End};
                                        false -> case (not al_truthy(xaire_fixnum_p(End))) of
                                            true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                            false -> case (Op =:= special) of
                                                true -> {values, true, [bytes_find_json_special(Text, I, End)]};
                                                false -> case (Op =:= 'json-ws') of
                                                    true -> {values, true, [bytes_skip_json_ws(Text, I, End)]};
                                                    false -> {values, OkByte, N_1} = xaire_deref_mem(al_nth(2, Args), Dgen, Mem),
                                                    case (OkByte =:= nil orelse OkByte =:= []) of
                                                        true -> {values, nil, N_1};
                                                        false -> case (not al_truthy(xaire_fixnum_p(N_1))) of
                                                            true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                                            false -> {values, true, [bytes_find_byte_in(Text, I, End, N_1)]}
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> case (Op =:= find) of
                                        true -> {values, OkByte_1, N_2} = xaire_deref_mem(al_car(al_cdr(Args)), Dgen, Mem),
                                        case (OkByte_1 =:= nil orelse OkByte_1 =:= []) of
                                            true -> {values, nil, N_2};
                                            false -> case (not al_truthy(xaire_fixnum_p(N_2))) of
                                                true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                                false -> {values, true, [bytes_find_byte(Text, I, N_2)]}
                                            end
                                        end;
                                        false -> N_3 = case Op of
                                            'u32-at' -> bytes_u32_at(Text, I);
                                            'u64-at' -> bytes_u64_at(Text, I);
                                            'u16-at' -> bytes_u16_at(Text, I);
                                            'u56-at' -> bytes_u56_at(Text, I);
                                            'u16be-at' -> bytes_u16be_at(Text, I);
                                            'u32be-at' -> bytes_u32be_at(Text, I);
                                            'f64-at' -> bytes_f64_at(Text, I);
                                            'f32-at' -> bytes_f32_at(Text, I);
                                            'f64be-at' -> bytes_f64be_at(Text, I);
                                            _ -> bytes_i64_at(Text, I)
                                        end,
                                        {values, true, [
    case al_truthy(xaire_fixnum_p(N_3)) of
        true -> N_3;
        false -> xaire_wrap_arena(N_3, Astk)
    end
]}
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Interpret pure binary primitives without bypassing the interpreter's ban on host filesystem writes.
% -spec xaire_call_byte_op(xaae_any_list(), xaae_any_list(), xaae_state()) -> any().
xaire_call_byte_op(Spec, Args, St) ->
    Rname = al_car(Spec),
    Arity = al_nth(1, Spec),
    Op = al_nth(2, Spec),
    Dgen = xaire_st_dgen(St),
    Mem = xaire_st_mem(St),
    Astk = xaire_st_astk(St),
    case (not (xaire_list_len(Args) == Arity)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects " ++ al_str(Arity) ++ " args")]};
        false -> case (Op =:= write) of
            true -> {values, nil, [trap, "cap", "bytes-write-file not permitted in interpreter"]};
            false -> case (Op =:= concat) of
                true -> {values, Ok, Text} = xaire_byte_concat(al_car(Args), Dgen, Mem, nil),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> {values, nil, Text};
                    false -> {values, true, [xaire_wrap_arena(Text, Astk)]}
                end;
                false -> case ((Op =:= xxh32) orelse (Op =:= xxh64) orelse (Op =:= 'xxh64-low')) of
                    true -> xaire_byte_xxh(Op, Args, Dgen, Astk, Mem);
                    false -> case (Op =:= 'find-in') of
                        true -> {values, OkByte, N} = xaire_deref_mem(al_nth(3, Args), Dgen, Mem),
                        case (OkByte =:= nil orelse OkByte =:= []) of
                            true -> {values, nil, N};
                            false -> case (not al_truthy(xaire_fixnum_p(N))) of
                                true -> {values, nil, [trap, "bounds", "Index out of bounds"]};
                                false -> {values, Ok_1, V} = xaire_deref_mem(al_car(Args), Dgen, Mem),
                                case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                    true -> {values, nil, V};
                                    false -> case (not is_list(V)) of
                                        true -> {values, nil, [trap, "type", "Expected string"]};
                                        false -> xaire_byte_indexed(Op, al_nth(3, Spec), V, al_cdr(Args), Dgen, Astk, Mem)
                                    end
                                end
                            end
                        end;
                        false -> {values, Ok_2, V_1} = xaire_deref_mem(al_car(Args), Dgen, Mem),
                        case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                            true -> {values, nil, V_1};
                            false -> case (Arity == 1) of
                                true -> case (not is_number(V_1)) of
                                    true -> {values, nil, [trap, "type", "Expected integer"]};
                                    false ->
                                        Text_1 = case Op of
                                            byte -> bytes_byte(al_mod(V_1, 256));
                                            u32 -> bytes_u32(al_mod(V_1, 4294967296));
                                            _ -> bytes_u64(al_mod(V_1, 18446744073709551616))
                                        end,
                                        {values, true, [
    case (Op =:= byte) of
        true -> Text_1;
        false -> xaire_wrap_arena(Text_1, Astk)
    end
]}
                                end;
                                false -> case (not is_list(V_1)) of
                                    true -> {values, nil, [trap, "type", "Expected string"]};
                                    false -> xaire_byte_indexed(Op, al_nth(3, Spec), V_1, al_cdr(Args), Dgen, Astk, Mem)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Reads a runtime operand without following references past the lifetime of their arena.
% -spec xaire_deref_live_href(any(), xaae_gen_set(), xaae_int_map()) -> any().
xaire_deref_live_href(V, Dgen, Agen) ->
    {values, Ok, Dv} = xaire_deref(V, Dgen),
    case (al_truthy(Ok) andalso al_truthy(xaire_tag_head_p(Dv, 'xaire-href'))) of
        true ->
            {values, Okl, Res} = xaire_check_addr_live(al_nth(1, Dv), Dgen, Agen),
            case al_truthy(Okl) of
                true -> {values, true, Dv};
                false -> {values, nil, Res}
            end;
        false -> {values, Ok, Dv}
    end.

%% Recognizes a user pair after shallow dereferencing (including AIR-L heap cons cells).
% -spec xaire_rt_pair_p(any()) -> boolean().
xaire_rt_pair_p(V) ->
    ((is_list(V) andalso V =/= []) andalso
        (not al_truthy(xaire_raw_p(V))) andalso
        (not al_truthy(xaire_special_val_p(V)))).

%% Checks for a byte match using boxed source arguments and the public runtime errors.
% -spec xaire_rt_string_eq_at(xaae_any_list(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_string_eq_at(Vals, Dgen, Mem) ->
    case (not (xaire_list_len(Vals) == 3)) of
        true -> {values, nil, [trap, "arity", "rt_b_string_eq_at expects 3 args"]};
        false ->
            {values, Ok1, S} = xaire_deref_mem(al_nth(0, Vals), Dgen, Mem),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, S};
                false ->
                    {values, Ok2, I} = xaire_deref_mem(al_nth(1, Vals), Dgen, Mem),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, I};
                        false ->
                            {values, Ok3, Pat} = xaire_deref_mem(al_nth(2, Vals), Dgen, Mem),
                            case (Ok3 =:= nil orelse Ok3 =:= []) of
                                true -> {values, nil, Pat};
                                false -> case ((not is_list(S)) orelse (not is_list(Pat))) of
                                    true -> {values, nil, [trap, "type", "Expected string\n"]};
                                    false -> case (not is_number(I)) of
                                        true -> {values, nil, [trap, "type", "Expected integer\n"]};
                                        false -> {values, true, [
    case al_truthy(xaire_fixnum_p(I)) of
        true ->
            case (I >= 0) of true -> string_eq_at(S, I, Pat); false -> nil end;
        false -> nil
    end
]}
                                    end
                                end
                            end
                    end
            end
    end.

%% Validates each cons cell and string independently, retaining the original first element for singleton joins.
% -spec xaire_rt_join_loop(any(), string(), xaae_gen_set(), xaae_mem_map(), xaae_arena_stack(), any(), xaae_str_list()) -> any().
xaire_rt_join_loop(Xs, Sep, Dgen, Mem, Astk, First, Rev) ->
    {values, Ok, V} = xaire_deref_mem(Xs, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, V};
        false -> case (V =:= nil orelse V =:= []) of
            true -> {values, true, [
    case (Rev =:= nil orelse Rev =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Rev)) of
            true -> First;
            false -> xaire_wrap_arena(string_join(lists:reverse(Rev), Sep), Astk)
        end
    end
]};
            false -> case (not al_truthy(xaire_rt_pair_p(V))) of
                true -> {values, nil, [trap, "type", "Expected pair\n"]};
                false -> {values, Oks, S} = xaire_deref(al_car(V), Dgen),
                case (Oks =:= nil orelse Oks =:= []) of
                    true -> {values, nil, S};
                    false -> case (not is_list(S)) of
                        true -> {values, nil, [trap, "type", "Expected string\n"]};
                        false -> xaire_rt_join_loop(
                            al_cdr(V),
                            Sep,
                            Dgen,
                            Mem,
                            Astk,
                            case (Rev =:= nil orelse Rev =:= []) of
                                true -> al_car(V);
                                false -> First
                            end,
                            al_cons(S, Rev)
                        )
                    end
                end
            end
        end
    end.

%% Validates separator and list elements for `rt_b_string_join` (both direct calls and closures).
% -spec xaire_rt_string_join(xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_rt_string_join(Vals, Dgen, Mem, Astk) ->
    case (not (xaire_list_len(Vals) == 2)) of
        true -> {values, nil, [trap, "arity", "rt_b_string_join expects 2 args"]};
        false ->
            {values, Ok, Sep} = xaire_deref(al_nth(1, Vals), Dgen),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Sep};
                false -> case (not is_list(Sep)) of
                    true -> {values, nil, [trap, "type", "Expected string\n"]};
                    false -> xaire_rt_join_loop(al_car(Vals), Sep, Dgen, Mem, Astk, nil, nil)
                end
            end
    end.

%% Dispatches boxed sequence operations (`len`, `at`, `elt`), delegating packed vectors and slices to `xaire-call-packed-rt`.
% !caps: !try
% -spec xaire_rt_sequence(string(), xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_state()) -> any().
xaire_rt_sequence(Rname, Vals, Dgen, Mem, St) ->
    LenP = (Rname =:= "rt_b_len"),
    EltP = (Rname =:= "rt_b_elt"),
    N = case al_truthy(LenP) of
        true -> 1;
        false -> 2
    end,
    case (not (xaire_list_len(Vals) == N)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects " ++ al_str(N) ++ " args")]};
        false ->
            {values, Ok, V} = xaire_deref_live_href(al_car(Vals), Dgen, xaire_st_agen(St)),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V};
                false ->
                    Href = xaire_tag_head_p(V, 'xaire-href'),
                    Addr = case al_truthy(Href) of
                        true -> al_nth(1, V);
                        false -> 0
                    end,
                    Hk = case (al_truthy(Href) andalso (al_nth(2, V) == 5) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                        true -> xaire_href_hdr_kind(Addr, Mem);
                        false -> nil
                    end,
                    Hkm = case is_number(Hk) of
                        true -> Hk;
                        false -> -1
                    end,
                    VecLike = case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xaire_tag_head_p(V, 'xaire-struct') of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((Hkm == 104) orelse (Hkm == 120) orelse (Hkm == 152))
                            end
                    end,
                    ListLike = case (V =:= nil orelse V =:= []) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xaire_rt_pair_p(V) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case al_truthy(Href) of true -> (al_nth(2, V) == 1); false -> nil end
                            end
                    end,
                    case al_truthy(LenP) of
                        true -> case is_list(V) of
                            true -> {values, true, [al_len(V)]};
                            false -> case al_truthy(slicep(V)) of
                                true -> {values, true, [al_len(V)]};
                                false -> case is_map(V) of
                                    true -> {values, true, [xaire_map_count(V)]};
                                    false -> case (Hkm == 168) of
                                        true -> xaire_call_rt("rt_b_map_len", Vals, St);
                                        false -> case ((Hkm == 56) orelse (Hkm == 88) orelse (Hkm == 136) orelse (Hkm == 184) orelse (Hkm == 248)) of
                                            true -> {values, true, [xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64"))]};
                                            false -> case (Hkm == 200) of
                                                true -> {values, true, [xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 24), "i64"))]};
                                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                    true -> {values, true, [al_len(V)]};
                                                    false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                        true -> {values, true, [al_len(V)]};
                                                        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                            true -> {values, true, [al_len(V)]};
                                                            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                true -> {values, true, [al_len(V)]};
                                                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                    true -> {values, true, [al_len(V)]};
                                                                    false -> case al_truthy(VecLike) of
                                                                        true -> xaire_call_rt("rt_b_vec_len", Vals, St);
                                                                        false -> case al_truthy(ListLike) of
                                                                            true -> xaire_rt_list_length(V, Dgen, Mem, 0);
                                                                            false -> {values, nil, [
    trap,
    "type",
    ("len expects str, vec, map, slice, or list, got " ++ xaire_rt_type_name(V, Mem) ++ "\n")
]}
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
                        end;
                        false -> case is_list(V) of
                            true -> xaire_call_rt(
                                case al_truthy(EltP) of
                                    true -> "rt_b_string_ref";
                                    false -> "rt_b_char_code_at"
                                end,
                                Vals,
                                St
                            );
                            false -> case al_truthy(VecLike) of
                                true -> xaire_call_rt("rt_b_vec_ref", Vals, St);
                                false -> case ((not al_truthy(EltP)) andalso al_truthy(slicep(V))) of
                                    true -> xaire_call_rt("rt_b_slice_ref", Vals, St);
                                    false -> case ((not al_truthy(EltP)) andalso (is_tuple(V) andalso element(1, V) =:= al_vec)) of
                                        true -> xaire_call_rt("rt_b_i64_vec_ref", Vals, St);
                                        false -> case ((not al_truthy(EltP)) andalso (is_tuple(V) andalso element(1, V) =:= al_vec)) of
                                            true -> xaire_call_rt("rt_b_f64_vec_ref", Vals, St);
                                            false -> case ((not al_truthy(EltP)) andalso (is_tuple(V) andalso element(1, V) =:= al_vec)) of
                                                true -> xaire_call_rt("rt_b_f32_vec_ref", Vals, St);
                                                false -> case ((not al_truthy(EltP)) andalso (is_tuple(V) andalso element(1, V) =:= al_vec)) of
                                                    true -> xaire_call_rt("rt_b_i32_vec_ref", Vals, St);
                                                    false -> case ((not al_truthy(EltP)) andalso (is_tuple(V) andalso element(1, V) =:= al_vec)) of
                                                        true -> xaire_call_rt("rt_b_u8_vec_ref", Vals, St);
                                                        false -> case (al_truthy(ListLike) orelse al_truthy(EltP)) of
                                                            true -> xaire_call_rt("rt_b_nth", [al_nth(1, Vals), V], St);
                                                            false -> {values, nil, [
    trap,
    "type",
    ("at expects str, list, vec, typed vec, or slice, got " ++ xaire_rt_type_name(V, Mem) ++ "\n")
]}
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

%% Names boxed values (including AIR-L heap f64, BigInt, and map hrefs) in polymorphic collection diagnostics.
% -spec xaire_rt_type_name(any(), xaae_mem_map()) -> string().
xaire_rt_type_name(V, Mem) ->
    case is_number(V) of
        true -> "integer";
        false -> case is_float(V) of
            true -> "f64";
            false -> case is_atom(V) of
                true -> "symbol";
                false -> case is_map(V) of
                    true -> "map";
                    false -> case al_truthy(strbufp(V)) of
                        true -> "strbuf";
                        false -> case al_truthy(xaire_tag_head_p(V, 'xaire-clo')) of
                            true -> "function";
                            false -> case al_truthy(xaire_tag_head_p(V, 'xaire-href')) of
                                true -> Tg = al_nth(2, V),
                                case (Tg == 6) of
                                    true -> "integer";
                                    false -> case (Tg == 4) of
                                        true -> "function";
                                        false -> case ((Tg == 5) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                                            true -> Hk = xaire_href_hdr_kind(al_nth(1, V), Mem),
                                            case (Hk =:= 216) of
                                                true -> "f64";
                                                false -> case (Hk =:= 168) of
                                                    true -> "map";
                                                    false -> case (Hk =:= 208) of
                                                        true -> "strbuf";
                                                        false -> "object"
                                                    end
                                                end
                                            end;
                                            false -> "object"
                                        end
                                    end
                                end;
                                false -> "object"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Reads either field without losing access to virtual heap-backed pairs.
% -spec xaire_rt_pair_field(any(), boolean(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_pair_field(V, CarP, Dgen, Mem) ->
    {values, Ok, P} = xaire_deref_mem(V, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, P};
        false -> case (P =:= nil orelse P =:= []) of
            true -> {values, true, nil};
            false -> case (not al_truthy(xaire_rt_pair_p(P))) of
                true -> {values, nil, [trap, "type", "Expected pair\n"]};
                false -> {values, true, case al_truthy(CarP) of
    true -> al_car(P);
    false -> al_cdr(P)
end}
            end
        end
    end.

%% Implements pair accessors for both runtime calls and first-class closures.
% -spec xaire_rt_accessor(string(), xaae_any_list(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_accessor(Rname, Vals, Dgen, Mem) ->
    case (not (xaire_list_len(Vals) == 1)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects 1 arg")]};
        false ->
            {values, Ok, V} = xaire_rt_pair_field(
                al_car(Vals),
                ((Rname =:= "rt_b_car") orelse (Rname =:= "rt_b_caar") orelse (Rname =:= "rt_b_cdar")),
                Dgen,
                Mem
            ),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V};
                false -> case ((Rname =:= "rt_b_car") orelse (Rname =:= "rt_b_cdr")) of
                    true -> {values, true, [V]};
                    false -> {values, Ok2, W} = xaire_rt_pair_field(V, ((Rname =:= "rt_b_caar") orelse (Rname =:= "rt_b_cadr")), Dgen, Mem),
                    case al_truthy(Ok2) of
                        true -> {values, true, [W]};
                        false -> {values, nil, W}
                    end
                end
            end
    end.

%% Finds a member tail or association entry without copying it, preserving object identity.
% -spec xaire_rt_list_search(any(), any(), boolean(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rt_list_search(Needle, Xs, AssocP, Dgen, Mem) ->
    {values, Ok, V} = xaire_deref_mem(Xs, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, V};
        false -> case (not al_truthy(xaire_rt_pair_p(V))) of
            true -> {values, true, [nil]};
            false -> {values, Oke, Entry} = case al_truthy(AssocP) of
                true -> xaire_deref_mem(al_car(V), Dgen, Mem);
                false -> {values, true, nil}
            end,
            case (Oke =:= nil orelse Oke =:= []) of
                true -> {values, nil, Entry};
                false -> case (al_truthy(AssocP) andalso (not al_truthy(xaire_rt_pair_p(Entry)))) of
                    true -> xaire_rt_list_search(Needle, al_cdr(V), AssocP, Dgen, Mem);
                    false -> {values, Okm, Hit} = xaire_deep_equal_wl(
                        [
                            al_cons(Needle, case al_truthy(AssocP) of
                                true -> al_car(Entry);
                                false -> al_car(V)
                            end)
                        ],
                        Dgen,
                        Mem
                    ),
                    case (Okm =:= nil orelse Okm =:= []) of
                        true -> {values, nil, Hit};
                        false -> case al_truthy(Hit) of
                            true -> {values, true, [
    case al_truthy(AssocP) of
        true -> al_car(V);
        false -> Xs
    end
]};
                            false -> xaire_rt_list_search(Needle, al_cdr(V), AssocP, Dgen, Mem)
                        end
                    end
                end
            end
        end
    end.

%% Moves a reversed prefix onto an arbitrary (possibly dotted) list tail.
% -spec xaire_rt_append_prefix(xaae_any_list(), any()) -> any().
xaire_rt_append_prefix(Rev, Tail) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Tail;
        false -> xaire_rt_append_prefix(al_cdr(Rev), al_cons(al_car(Rev), Tail))
    end.

%% Copies the cons prefixes of each argument except the final tail, which may be any value.
% -spec xaire_rt_append_loop(any(), xaae_any_list(), xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_rt_append_loop(Cur, Rest, Rev, Dgen, Mem, Astk) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true ->
            {values, true, [
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Cur;
        false -> xaire_wrap_arena(xaire_rt_append_prefix(Rev, Cur), Astk)
    end
]};
        false ->
            {values, Ok, V} = xaire_deref_mem(Cur, Dgen, Mem),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, V};
                false -> case al_truthy(xaire_rt_pair_p(V)) of
                    true -> xaire_rt_append_loop(al_cdr(V), Rest, al_cons(al_car(V), Rev), Dgen, Mem, Astk);
                    false -> xaire_rt_append_loop(al_car(Rest), al_cdr(Rest), Rev, Dgen, Mem, Astk)
                end
            end
    end.

%% Applies the pure collection calls whose result can be represented as a host map or list.
% -spec xaire_rt_map_op(string(), xaae_any_list(), xaae_gen_set(), xaae_int_map(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_rt_map_op(Rname, Vals, Dgen, Agen, Mem, Astk) ->
    KeysP = (Rname =:= "rt_b_map_keys"),
    PairsP = (Rname =:= "rt_b_map_from_pairs"),
    MergeP = (Rname =:= "rt_b_map_merge"),
    N = case (al_truthy(KeysP) orelse al_truthy(PairsP)) of
        true -> 1;
        false -> 2
    end,
    case (not (xaire_list_len(Vals) == N)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects " ++ al_str(N) ++ " args")]};
        false -> case al_truthy(PairsP) of
            true -> xaire_rt_map_pairs(al_car(Vals), #{}, Dgen, Agen, Mem, Astk);
            false -> {values, Ok, M} = xaire_deref_mem(al_car(Vals), Dgen, Mem),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, M};
                false -> case (not is_map(M)) of
                    true -> {values, nil, [trap, "type", "Expected map\n"]};
                    false -> case al_truthy(KeysP) of
                        true -> {values, true, [xaire_wrap_arena(xaire_map_orig_keys(M), Astk)]};
                        false -> {values, Ok2, K} = xaire_deref_mem(al_nth(1, Vals), Dgen, Mem),
                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                            true -> {values, nil, K};
                            false -> case al_truthy(MergeP) of
                                true -> case (not is_map(K)) of
                                    true -> {values, nil, [trap, "type", "Expected map\n"]};
                                    false -> {values, true, [xaire_wrap_arena(xaire_map_merge(M, K), Astk)]}
                                end;
                                false -> {values, Ok3, Err} = xaire_check_no_dead_wl([al_nth(1, Vals)], Dgen, Agen),
                                case al_truthy(Ok3) of
                                    true -> {values, true, [xaire_wrap_arena(maps:remove(xaire_map_key(K, Mem), M), Astk)]};
                                    false -> {values, nil, Err}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Builds the map in source order so the last occurrence of each key wins.
% -spec xaire_rt_map_pairs(any(), xaae_any_map(), xaae_gen_set(), xaae_int_map(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_rt_map_pairs(Xs, M, Dgen, Agen, Mem, Astk) ->
    {values, Ok, V} = xaire_deref_mem(Xs, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, V};
        false -> case (not al_truthy(xaire_rt_pair_p(V))) of
            true -> {values, true, [xaire_wrap_arena(M, Astk)]};
            false -> {values, Oke, Entry} = xaire_deref_mem(al_car(V), Dgen, Mem),
            case (Oke =:= nil orelse Oke =:= []) of
                true -> {values, nil, Entry};
                false -> case (not al_truthy(xaire_rt_pair_p(Entry))) of
                    true -> {values, nil, [trap, "type", "Expected pair\n"]};
                    false -> {values, Okc, Err} = xaire_check_no_dead_wl([al_car(Entry)], Dgen, Agen),
                    case (Okc =:= nil orelse Okc =:= []) of
                        true -> {values, nil, Err};
                        false ->
                            {values, Okk, Key} = xaire_deref_mem(al_car(Entry), Dgen, Mem),
                            case al_truthy(Okk) of
                                true -> xaire_rt_map_pairs(al_cdr(V), xaire_map_put_key(M, Key, al_cdr(Entry), Mem), Dgen, Agen, Mem, Astk);
                                false -> {values, nil, Key}
                            end
                    end
                end
            end
        end
    end.

%% Host closure sentinel substituted for VM closures during format-sexp/format-program so nested functions print as #<fn>.
xaire_fmt_fn_sentinel(X) ->
    X.

%% Unforgeable private closure tag marking pre-formatted opaque AIR-L heap values (e.g. kind-168 maps of any length).
xaire_fmt_raw_tag(X) ->
    [X].

%% Formats non-structural tag-5 AIR-L heap objects (#<map:N>, packed vecs, pid, future, or #<obj>) in O(1).
% -spec xaire_href_opaque_sexp(any(), integer(), xaae_mem_map()) -> string().
xaire_href_opaque_sexp(Addr, Hk, Mem) ->
    case (Hk == 168) of
        true -> Mlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
        case (is_number(Mlen) andalso (Mlen >= 0)) of
            true -> ("#<map:" ++ (al_str(Mlen) ++ ">"));
            false -> "#<obj>"
        end;
        false -> case ((Hk == 136) orelse (Hk == 56) orelse (Hk == 88) orelse (Hk == 184) orelse (Hk == 248)) of
            true -> Vlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
            Pfx = case (Hk == 136) of
                true -> "#<i64-vec:";
                false -> case (Hk == 56) of
                    true -> "#<f64-vec:";
                    false -> case (Hk == 88) of
                        true -> "#<f32-vec:";
                        false -> case (Hk == 184) of
                            true -> "#<i32-vec:";
                            false -> "#<u8-vec:"
                        end
                    end
                end
            end,
            case (is_number(Vlen) andalso (Vlen >= 0)) of
                true -> (Pfx ++ (al_str(Vlen) ++ ">"));
                false -> "#<obj>"
            end;
            false -> case (Hk == 176) of
                true -> "#<future>";
                false -> case (Hk == 72) of
                    true -> Pv = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
                    case is_number(Pv) of
                        true ->
                            U = xaire_uwrap(Pv, 64),
                            Hi = al_div(U, 4294967296),
                            Lo = al_mod(U, 4294967296),
                            ("#<pid:" ++ (al_str(Hi) ++ ("." ++ (al_str(Lo) ++ ">"))));
                        false -> "#<obj>"
                    end;
                    false -> "#<obj>"
                end
            end
        end
    end.

%% Walks a cons spine (host pairs or tag-1 heap hrefs) while checking arena liveness at each link.
%% Returns (values ok elems-in-order dotted-tail), with dotted-tail nil for proper lists.
% -spec xaire_reify_collect_spine(any(), xaae_mem_map(), xaae_gen_set(), xaae_int_map(), xaae_any_list()) -> any().
xaire_reify_collect_spine(Cur, Mem, Dgen, Agen, RevAcc) ->
    {values, Ok, Dv} = xaire_deref_live_href(Cur, Dgen, Agen),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv, nil};
        false -> case (Dv =:= nil orelse Dv =:= []) of
            true -> {values, true, lists:reverse(RevAcc), nil};
            false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso
                (al_nth(2, Dv) == 1) andalso
                (not (Mem =:= nil orelse Mem =:= []))) of
                true -> Addr = al_nth(1, Dv),
                xaire_reify_collect_spine(
                    xaire_mem_load(Mem, (Addr + 16), "val"),
                    Mem,
                    Dgen,
                    Agen,
                    al_cons(xaire_mem_load(Mem, (Addr + 8), "val"), RevAcc)
                );
                false -> case al_truthy(xaire_rt_pair_p(Dv)) of
                    true -> xaire_reify_collect_spine(al_cdr(Dv), Mem, Dgen, Agen, al_cons(al_car(Dv), RevAcc));
                    false -> {values, true, lists:reverse(RevAcc), Dv}
                end
            end
        end
    end.

%% Explicit-stack iterative state machine reifying VM wrappers, closures, and AIR-L heap values at arbitrary depth.
%% Returns (values ok reified-val has-raw-p) without host-stack recursion.
% -spec xaire_reify_sexp_loop(atom(), any(), xaae_any_list(), boolean(), xaae_mem_map(), xaae_gen_set(), xaae_int_map()) -> any().
xaire_reify_sexp_loop(Mode, V, Stk, HasRaw, Mem, Dgen, Agen) ->
    case (Mode =:= enter) of
        true -> {values, Ok, Dv} = xaire_deref_live_href(V, Dgen, Agen),
        case (Ok =:= nil orelse Ok =:= []) of
            true -> {values, nil, Dv, nil};
            false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-clo')) of
                true -> {values, Okc, Err} = xaire_check_no_dead_wl(al_nth(2, Dv), Dgen, Agen),
                case (Okc =:= nil orelse Okc =:= []) of
                    true -> {values, nil, Err, nil};
                    false -> xaire_reify_sexp_loop(ret, fun xaire_fmt_fn_sentinel/1, Stk, HasRaw, Mem, Dgen, Agen)
                end;
                false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-fut')) of
                    true -> {values, Okc_1, Err_1} = xaire_check_no_dead_wl([al_nth(1, Dv)], Dgen, Agen),
                    case (Okc_1 =:= nil orelse Okc_1 =:= []) of
                        true -> {values, nil, Err_1, nil};
                        false ->
                            xaire_reify_sexp_loop(
                                ret,
                                al_cons(fun xaire_fmt_raw_tag/1, "#<future>"),
                                Stk,
                                true,
                                Mem,
                                Dgen,
                                Agen
                            )
                    end;
                    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                        true -> Sk = al_nth(1, Dv),
                        case ((Sk =:= "vec") orelse (Sk =:= "raw-f64-struct") orelse (Sk =:= "raw-i64-struct")) of
                            true ->
                                Items = al_nth(2, Dv),
                                case (Items =:= nil orelse Items =:= []) of
                                    true -> xaire_reify_sexp_loop(ret, al_vec([]), Stk, HasRaw, Mem, Dgen, Agen);
                                    false ->
                                        xaire_reify_sexp_loop(
                                            enter,
                                            al_car(Items),
                                            al_cons(['vec-items', al_cdr(Items), nil], Stk),
                                            HasRaw,
                                            Mem,
                                            Dgen,
                                            Agen
                                        )
                                end;
                            false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                        end;
                        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
                            true -> Addr = al_nth(1, Dv),
                            Htag = al_nth(2, Dv),
                            case ((Htag == 1) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                                true -> {values, Oks, Elems, Tail} = xaire_reify_collect_spine(Dv, Mem, Dgen, Agen, nil),
                                case (Oks =:= nil orelse Oks =:= []) of
                                    true -> {values, nil, Elems, nil};
                                    false ->
                                        xaire_reify_sexp_loop(
                                            enter,
                                            al_car(Elems),
                                            al_cons(['list-elems', al_cdr(Elems), nil, (not (Tail =:= nil orelse Tail =:= [])), Tail], Stk),
                                            HasRaw,
                                            Mem,
                                            Dgen,
                                            Agen
                                        )
                                end;
                                false -> case (Htag == 4) of
                                    true -> xaire_reify_sexp_loop(ret, fun xaire_fmt_fn_sentinel/1, Stk, HasRaw, Mem, Dgen, Agen);
                                    false -> case ((Htag == 5) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                                        true -> Hk = xaire_href_hdr_kind(Addr, Mem),
                                        case (is_number(Hk) andalso (Hk == 104)) of
                                            true -> Vlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
                                            case (is_number(Vlen) andalso (Vlen >= 0)) of
                                                true ->
                                                    Items_1 = xaire_href_vec_to_list(Mem, Addr, 0, Vlen, nil),
                                                    case (Items_1 =:= nil orelse Items_1 =:= []) of
                                                        true -> xaire_reify_sexp_loop(ret, al_vec([]), Stk, HasRaw, Mem, Dgen, Agen);
                                                        false ->
                                                            xaire_reify_sexp_loop(
                                                                enter,
                                                                al_car(Items_1),
                                                                al_cons(['vec-items', al_cdr(Items_1), nil], Stk),
                                                                HasRaw,
                                                                Mem,
                                                                Dgen,
                                                                Agen
                                                            )
                                                    end;
                                                false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                                            end;
                                            false -> case (is_number(Hk) andalso ((Hk == 120) orelse (Hk == 152))) of
                                                true -> Totb = xaire_href_totb(Addr, Mem),
                                                case (Totb >= 16) of
                                                    true ->
                                                        Fs = xaire_href_raw_struct_fields(Mem, Addr, 16, Totb, (Hk == 120), nil),
                                                        xaire_reify_sexp_loop(
                                                            enter,
                                                            xaire_mem_load(Mem, (Addr + 8), "val"),
                                                            al_cons(['raw-struct', Fs], Stk),
                                                            HasRaw,
                                                            Mem,
                                                            Dgen,
                                                            Agen
                                                        );
                                                    false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                                                end;
                                                false -> case (is_number(Hk) andalso (Hk == 216)) of
                                                    true -> xaire_reify_sexp_loop(
                                                        ret,
                                                        xaire_unwrap_f64(xaire_mem_load(Mem, (Addr + 8), "f64")),
                                                        Stk,
                                                        HasRaw,
                                                        Mem,
                                                        Dgen,
                                                        Agen
                                                    );
                                                    false -> case is_number(Hk) of
                                                        true -> xaire_reify_sexp_loop(
                                                            ret,
                                                            al_cons(fun xaire_fmt_raw_tag/1, xaire_href_opaque_sexp(Addr, Hk, Mem)),
                                                            Stk,
                                                            true,
                                                            Mem,
                                                            Dgen,
                                                            Agen
                                                        );
                                                        false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                                                    end
                                                end
                                            end
                                        end;
                                        false -> case ((Htag == 6) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                                            true -> Iv = xaire_href_bigint_val(Addr, Mem),
                                            case is_number(Iv) of
                                                true -> xaire_reify_sexp_loop(ret, Iv, Stk, HasRaw, Mem, Dgen, Agen);
                                                false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                                            end;
                                            false -> xaire_reify_sexp_loop(ret, al_cons(fun xaire_fmt_raw_tag/1, "#<obj>"), Stk, true, Mem, Dgen, Agen)
                                        end
                                    end
                                end
                            end;
                            false -> case al_truthy(xaire_rt_pair_p(Dv)) of
                                true -> {values, Oks_1, Elems_1, Tail_1} = xaire_reify_collect_spine(Dv, Mem, Dgen, Agen, nil),
                                case (Oks_1 =:= nil orelse Oks_1 =:= []) of
                                    true -> {values, nil, Elems_1, nil};
                                    false ->
                                        xaire_reify_sexp_loop(
                                            enter,
                                            al_car(Elems_1),
                                            al_cons(['list-elems', al_cdr(Elems_1), nil, (not (Tail_1 =:= nil orelse Tail_1 =:= [])), Tail_1], Stk),
                                            HasRaw,
                                            Mem,
                                            Dgen,
                                            Agen
                                        )
                                end;
                                false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                    true -> Items_2 = xaire_vec_to_list(Dv),
                                    case (Items_2 =:= nil orelse Items_2 =:= []) of
                                        true -> xaire_reify_sexp_loop(ret, al_vec([]), Stk, HasRaw, Mem, Dgen, Agen);
                                        false ->
                                            xaire_reify_sexp_loop(
                                                enter,
                                                al_car(Items_2),
                                                al_cons(['vec-items', al_cdr(Items_2), nil], Stk),
                                                HasRaw,
                                                Mem,
                                                Dgen,
                                                Agen
                                            )
                                    end;
                                    false -> case is_map(Dv) of
                                        true -> {values, Okm, Err_2} = xaire_check_no_dead_wl([Dv], Dgen, Agen),
                                        case (Okm =:= nil orelse Okm =:= []) of
                                            true -> {values, nil, Err_2, nil};
                                            false -> xaire_reify_sexp_loop(ret, xaire_map_plain(Dv), Stk, HasRaw, Mem, Dgen, Agen)
                                        end;
                                        false -> xaire_reify_sexp_loop(ret, Dv, Stk, HasRaw, Mem, Dgen, Agen)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> {values, true, V, HasRaw};
            false -> Fr = al_car(Stk),
            Rest = al_cdr(Stk),
            Ftag = al_car(Fr),
            case (Ftag =:= 'vec-items') of
                true -> Rem = al_nth(1, Fr),
                Ndone = al_cons(V, al_nth(2, Fr)),
                case (Rem =:= nil orelse Rem =:= []) of
                    true -> xaire_reify_sexp_loop(ret, xaire_list_to_vec(lists:reverse(Ndone)), Rest, HasRaw, Mem, Dgen, Agen);
                    false ->
                        xaire_reify_sexp_loop(
                            enter,
                            al_car(Rem),
                            al_cons(['vec-items', al_cdr(Rem), Ndone], Rest),
                            HasRaw,
                            Mem,
                            Dgen,
                            Agen
                        )
                end;
                false -> case (Ftag =:= 'raw-struct') of
                    true -> xaire_reify_sexp_loop(
                        ret,
                        xaire_list_to_vec(al_cons(V, al_nth(1, Fr))),
                        Rest,
                        HasRaw,
                        Mem,
                        Dgen,
                        Agen
                    );
                    false -> case (Ftag =:= 'list-elems') of
                        true -> Rem_1 = al_nth(1, Fr),
                        Ndone_1 = al_cons(V, al_nth(2, Fr)),
                        HasTail = al_nth(3, Fr),
                        RawTail = al_nth(4, Fr),
                        case (not (Rem_1 =:= nil orelse Rem_1 =:= [])) of
                            true -> xaire_reify_sexp_loop(
                                enter,
                                al_car(Rem_1),
                                al_cons(['list-elems', al_cdr(Rem_1), Ndone_1, HasTail, RawTail], Rest),
                                HasRaw,
                                Mem,
                                Dgen,
                                Agen
                            );
                            false -> case al_truthy(HasTail) of
                                true -> xaire_reify_sexp_loop(
                                    enter,
                                    RawTail,
                                    al_cons(['list-tail', Ndone_1], Rest),
                                    HasRaw,
                                    Mem,
                                    Dgen,
                                    Agen
                                );
                                false -> xaire_reify_sexp_loop(ret, lists:reverse(Ndone_1), Rest, HasRaw, Mem, Dgen, Agen)
                            end
                        end;
                        false -> xaire_reify_sexp_loop(ret, xaire_rt_append_prefix(al_nth(1, Fr), V), Rest, HasRaw, Mem, Dgen, Agen)
                    end
                end
            end
        end
    end.

%% Reifies VM wrappers, nested closures, and AIR-L heap objects iteratively for S-expression and program formatting.
% -spec xaire_reify_sexp_val(any(), xaae_mem_map(), xaae_gen_set(), xaae_int_map()) -> any().
xaire_reify_sexp_val(V, Mem, Dgen, Agen) ->
    xaire_reify_sexp_loop(enter, V, nil, nil, Mem, Dgen, Agen).

%% Collects elements along a reified cons spine while stopping before any opaque `(xaire-fmt-raw-tag . text)` tail.
% -spec xaire_collect_reified_pair(any(), xaae_any_list()) -> {xaae_any_list(), any()}.
xaire_collect_reified_pair(P, Acc) ->
    case ((is_list(P) andalso P =/= []) andalso (not (al_car(P) =:= fun xaire_fmt_raw_tag/1))) of
        true -> xaire_collect_reified_pair(al_cdr(P), al_cons(al_car(P), Acc));
        false -> al_cons(Acc, P)
    end.

%% Verifies that a reified host value is a nil-terminated proper list without treating raw-tag cells as pairs.
% -spec xaire_reify_proper_list_p(any()) -> boolean().
xaire_reify_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso (not (al_car(Xs) =:= fun xaire_fmt_raw_tag/1))) of
            true -> xaire_reify_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Explicit-stack formatter matching native `format-sexp` at arbitrary nesting depth, including opaque AIR-L heap tags.
% -spec xaire_format_sexp_loop(xaae_fmt_stk(), xaae_str_list()) -> string().
xaire_format_sexp_loop(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> bytes_concat(lists:reverse(Out));
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            Item = al_cdr(Top),
            case (Tag == 0) of
                true -> xaire_format_sexp_loop(Rem, al_cons(Item, Out));
                false -> case ((is_list(Item) andalso Item =/= []) andalso (al_car(Item) =:= fun xaire_fmt_raw_tag/1)) of
                    true -> xaire_format_sexp_loop(Rem, al_cons(al_cdr(Item), Out));
                    false -> case (is_list(Item) andalso Item =/= []) of
                        true -> Col = xaire_collect_reified_pair(Item, nil),
                        xaire_format_sexp_loop(
                            xaire_push_sep_items(
                                lists:reverse(al_car(Col)),
                                case al_null(al_cdr(Col)) of
                                    true -> al_cons(al_cons(0, ")"), Rem);
                                    false -> [al_cons(0, " . ") | [al_cons(1, al_cdr(Col)) | al_cons(al_cons(0, ")"), Rem)]]
                                end
                            ),
                            al_cons("(", Out)
                        );
                        false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                            true -> Es = xaire_vec_to_list(Item),
                            xaire_format_sexp_loop(xaire_push_sep_items(Es, al_cons(al_cons(0, ")"), Rem)), al_cons("#(", Out));
                            false -> xaire_format_sexp_loop(Rem, al_cons(format_sexp(Item), Out))
                        end
                    end
                end
            end
    end.

%% Formats a reified value into its canonical native S-expression string representation.
% -spec xaire_format_sexp_reified(any()) -> string().
xaire_format_sexp_reified(Rv) ->
    xaire_format_sexp_loop([al_cons(1, Rv)], nil).

%% Picks a lowercase alphanumeric prefix absent from `flat` so placeholder symbols cannot collide with program text.
% -spec xaire_fresh_raw_prefix(string(), string()) -> string().
xaire_fresh_raw_prefix(Flat, Pfx) ->
    case (string_find(Flat, Pfx, 0) < 0) of
        true -> Pfx;
        false -> xaire_fresh_raw_prefix(Flat, (Pfx ++ "x"))
    end.

%% Replaces all occurrences of `needle` in `s` with `rep` tail-recursively.
% -spec xaire_str_replace_loop(string(), string(), string(), integer(), xaae_str_list()) -> string().
xaire_str_replace_loop(S, Needle, Rep, Pos, Acc) ->
    Hit = string_find(S, Needle, Pos),
    case (Hit < 0) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(S, Pos, al_len(S)), Acc)));
        false ->
            xaire_str_replace_loop(
                S,
                Needle,
                Rep,
                (Hit + al_len(Needle)),
                [Rep | al_cons(al_sub(S, Pos, Hit), Acc)]
            )
    end.

%% Substitutes recorded `(placeholder . raw-text)` pairs back into formatted program output.
% -spec xaire_apply_raw_subs(string(), xaae_pair_list(string(), string())) -> string().
xaire_apply_raw_subs(Text, Subs) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> Text;
        false ->
            Pr = al_car(Subs),
            xaire_apply_raw_subs(xaire_str_replace_loop(Text, al_car(Pr), al_cdr(Pr), 0, nil), al_cdr(Subs))
    end.

%% Iteratively replaces `(xaire-fmt-raw-tag . text)` leaves with collision-free lowercase symbols for `format-program`.
% -spec xaire_subst_raw_loop(atom(), any(), xaae_any_list(), string(), integer(), xaae_pair_list(string(), string())) -> any().
xaire_subst_raw_loop(Mode, V, Stk, Pfx, Idx, Subs) ->
    case (Mode =:= enter) of
        true -> case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= fun xaire_fmt_raw_tag/1)) of
            true -> Tok = (Pfx ++ (al_str(Idx) ++ "z")),
            xaire_subst_raw_loop(
                ret,
                al_sym(Tok),
                Stk,
                Pfx,
                al_wrap((Idx + 1)),
                al_cons(al_cons(Tok, al_cdr(V)), Subs)
            );
            false -> case (is_list(V) andalso V =/= []) of
                true -> Col = xaire_collect_reified_pair(V, nil),
                Elems = lists:reverse(al_car(Col)),
                Tail = al_cdr(Col),
                xaire_subst_raw_loop(
                    enter,
                    al_car(Elems),
                    al_cons(['list-elems', al_cdr(Elems), nil, (not (Tail =:= nil orelse Tail =:= [])), Tail], Stk),
                    Pfx,
                    Idx,
                    Subs
                );
                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                    true -> Items = xaire_vec_to_list(V),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> xaire_subst_raw_loop(ret, al_vec([]), Stk, Pfx, Idx, Subs);
                        false ->
                            xaire_subst_raw_loop(
                                enter,
                                al_car(Items),
                                al_cons(['vec-items', al_cdr(Items), nil], Stk),
                                Pfx,
                                Idx,
                                Subs
                            )
                    end;
                    false -> xaire_subst_raw_loop(ret, V, Stk, Pfx, Idx, Subs)
                end
            end
        end;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> {values, V, Subs};
            false -> Fr = al_car(Stk),
            Rest = al_cdr(Stk),
            Ftag = al_car(Fr),
            case (Ftag =:= 'vec-items') of
                true -> Rem = al_nth(1, Fr),
                Ndone = al_cons(V, al_nth(2, Fr)),
                case (Rem =:= nil orelse Rem =:= []) of
                    true -> xaire_subst_raw_loop(ret, xaire_list_to_vec(lists:reverse(Ndone)), Rest, Pfx, Idx, Subs);
                    false ->
                        xaire_subst_raw_loop(
                            enter,
                            al_car(Rem),
                            al_cons(['vec-items', al_cdr(Rem), Ndone], Rest),
                            Pfx,
                            Idx,
                            Subs
                        )
                end;
                false -> case (Ftag =:= 'list-elems') of
                    true -> Rem_1 = al_nth(1, Fr),
                    Ndone_1 = al_cons(V, al_nth(2, Fr)),
                    HasTail = al_nth(3, Fr),
                    RawTail = al_nth(4, Fr),
                    case (not (Rem_1 =:= nil orelse Rem_1 =:= [])) of
                        true -> xaire_subst_raw_loop(
                            enter,
                            al_car(Rem_1),
                            al_cons(['list-elems', al_cdr(Rem_1), Ndone_1, HasTail, RawTail], Rest),
                            Pfx,
                            Idx,
                            Subs
                        );
                        false -> case al_truthy(HasTail) of
                            true -> xaire_subst_raw_loop(enter, RawTail, al_cons(['list-tail', Ndone_1], Rest), Pfx, Idx, Subs);
                            false -> xaire_subst_raw_loop(ret, lists:reverse(Ndone_1), Rest, Pfx, Idx, Subs)
                        end
                    end;
                    false -> xaire_subst_raw_loop(ret, xaire_rt_append_prefix(al_nth(1, Fr), V), Rest, Pfx, Idx, Subs)
                end
            end
        end
    end.

%% Formats a reified proper list of forms via host `format-program`, preserving any opaque AIR-L heap summaries.
% -spec xaire_format_program_reified(any(), boolean()) -> string().
xaire_format_program_reified(Rv, HasRaw) ->
    case (HasRaw =:= nil orelse HasRaw =:= []) of
        true -> format_program(Rv);
        false ->
            Pfx = xaire_fresh_raw_prefix(xaire_format_sexp_reified(Rv), "xairerawtok"),
            {values, Clean, Subs} = xaire_subst_raw_loop(enter, Rv, nil, Pfx, 0, nil),
            xaire_apply_raw_subs(format_program(Clean), Subs)
    end.

%% Runs public conversion, reader, and digest builtins on dereferenced arguments with source-style traps.
% -spec xaire_rt_text_op(string(), xaae_any_list(), xaae_gen_set(), xaae_int_map(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_rt_text_op(Rname, Vals, Dgen, Agen, Mem, Astk) ->
    HmacP = (Rname =:= "rt_b_hmac_sha256"),
    N = case al_truthy(HmacP) of
        true -> 2;
        false -> 1
    end,
    Op = al_car(Vals),
    case (not (xaire_list_len(Vals) == N)) of
        true -> {values, nil, [trap, "arity", (Rname ++ " expects " ++ al_str(N) ++ " args")]};
        false ->
            {values, Okl, Lv} = xaire_deref_live_href(Op, Dgen, Agen),
            case (Okl =:= nil orelse Okl =:= []) of
                true -> {values, nil, Lv};
                false ->
                    {values, Ok, V} = xaire_deref_mem(Lv, Dgen, Mem),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, V};
                        false -> case (Rname =:= "rt_b_number_to_string") of
                            true -> case is_number(V) of
                                true -> {values, true, [xaire_wrap_arena(al_str(V), Astk)]};
                                false -> {values, nil, [trap, "type", "Expected integer\n"]}
                            end;
                            false -> case (Rname =:= "rt_b_symbol_to_string") of
                                true -> case ((V =:= nil orelse V =:= []) orelse is_atom(V)) of
                                    true ->
                                        {values, true, [
    case (V =:= nil orelse V =:= []) of
        true -> "nil";
        false -> al_str(V)
    end
]};
                                    false -> {values, nil, [trap, "type", "Runtime type error\n"]}
                                end;
                                false -> case ((Rname =:= "rt_b_str") andalso is_list(V)) of
                                    true -> {values, true, [Op]};
                                    false -> case ((Rname =:= "rt_b_str") andalso
                                        (is_number(V) orelse
                                            is_float(V) orelse
                                            al_truthy(slicep(V)) orelse
                                            (V =:= nil orelse V =:= []) orelse
                                            is_atom(V))) of
                                        true -> {values, true, [xaire_wrap_arena(al_str(V), Astk)]};
                                        false -> case ((Rname =:= "rt_b_format_sexp") orelse
                                            (Rname =:= "rt_b_str") orelse
                                            (Rname =:= "rt_b_format_program")) of
                                            true -> {values, Okc, Err} = xaire_check_no_dead_wl([Op], Dgen, Agen),
                                            case (Okc =:= nil orelse Okc =:= []) of
                                                true -> {values, nil, Err};
                                                false ->
                                                    {values, Okr, Rv, HasRaw} = xaire_reify_sexp_val(Op, Mem, Dgen, Agen),
                                                    case (Okr =:= nil orelse Okr =:= []) of
                                                        true -> {values, nil, Rv};
                                                        false -> case (Rname =:= "rt_b_format_program") of
                                                            true -> case al_truthy(xaire_reify_proper_list_p(Rv)) of
                                                                true -> {values, true, [xaire_wrap_arena(xaire_format_program_reified(Rv, HasRaw), Astk)]};
                                                                false -> {values, nil, [trap, "type", "Expected pair\n"]}
                                                            end;
                                                            false -> {values, true, [xaire_wrap_arena(xaire_format_sexp_reified(Rv), Astk)]}
                                                        end
                                                    end
                                            end;
                                            false -> case (not is_list(V)) of
                                                true -> {values, nil, [trap, "type", "Expected string\n"]};
                                                false -> case (Rname =:= "rt_b_parse_lisp") of
                                                    true -> R = xaire_safe_parse_lisp(V),
                                                    case al_truthy(xaire_err_p(R)) of
                                                        true -> {values, nil, [trap, "user", al_cdr(R)]};
                                                        false -> {values, true, [xaire_wrap_arena(al_cdr(R), Astk)]}
                                                    end;
                                                    false -> case al_truthy(HmacP) of
                                                        true -> {values, Ok2, S} = xaire_deref_mem(al_nth(1, Vals), Dgen, Mem),
                                                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                            true -> {values, nil, S};
                                                            false -> case (not is_list(S)) of
                                                                true -> {values, nil, [trap, "type", "Expected string\n"]};
                                                                false -> {values, true, [xaire_wrap_arena(hmac_sha256(V, S), Astk)]}
                                                            end
                                                        end;
                                                        false -> {values, true, [xaire_wrap_arena(sha256(V), Astk)]}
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

%% Uses the host fixnum operations after checking source-level arity and operand types.
% -spec xaire_rt_fx(string(), xaae_any_list(), xaae_gen_set()) -> any().
xaire_rt_fx(Op, Vals, Dgen) ->
    N = xaire_list_len(Vals),
    Unary = ((N == 1) andalso (Op =:= "fx-")),
    case (not (al_truthy(Unary) orelse (N == 2))) of
        true -> {values, nil, [trap, "arity", "Arity mismatch\n"]};
        false ->
            {values, Ok, Vs} = xaire_deref_list(Vals, Dgen, nil),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Vs};
                false ->
                    A = case al_truthy(Unary) of
                        true -> 0;
                        false -> al_car(Vs)
                    end,
                    B = case al_truthy(Unary) of
                        true -> al_car(Vs);
                        false -> al_nth(1, Vs)
                    end,
                    case (not (al_truthy(xaire_fixnum_p(A)) andalso al_truthy(xaire_fixnum_p(B)))) of
                        true -> {values, nil, [trap, "type", "Expected integer\n"]};
                        false -> case ((B == 0) andalso ((Op =:= "fx/") orelse (Op =:= "fxmod"))) of
                            true -> {values, nil, [trap, "div0", "Division by zero\n"]};
                            false -> {values, true, [
    case (Op =:= "fx+") of
        true -> al_wrap((A + B));
        false -> case (Op =:= "fx-") of
            true -> al_wrap((A - B));
            false -> case (Op =:= "fx*") of
                true -> al_wrap((A * B));
                false -> case (Op =:= "fx/") of
                    true -> al_wrap(al_div(A, B));
                    false -> case (Op =:= "fxmod") of
                        true -> al_mod(A, B);
                        false -> case (Op =:= "fx<") of
                            true -> (A < B);
                            false -> case (Op =:= "fx>") of
                                true -> (A > B);
                                false -> case (Op =:= "fx<=") of
                                    true -> (A =< B);
                                    false -> case (Op =:= "fx>=") of
                                        true -> (A >= B);
                                        false -> case (Op =:= "fx=") of
                                            true -> (A =:= B);
                                            false -> case (Op =:= "fxand") of
                                                true -> (A band B);
                                                false -> case (Op =:= "fxor") of
                                                    true -> (A bor B);
                                                    false -> case (Op =:= "fxxor") of
                                                        true -> (A bxor B);
                                                        false -> case (Op =:= "fxshl") of
                                                            true -> al_wrap((A bsl (B band 63)));
                                                            false -> case (Op =:= "fxmulhi") of
                                                                true -> fxmulhi(A, B);
                                                                false -> (A bsr (B band 63))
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
]}
                        end
                    end
            end
    end.

%% Maps each fixnum runtime entry point to its source-level builtin name.
% -spec xaire_rt_fx_name(string()) -> any().
xaire_rt_fx_name(Rname) ->
    case (Rname =:= "rt_b_fx_add") of
        true -> "fx+";
        false -> case ((Rname =:= "rt_b_fx_sub") orelse (Rname =:= "rt_b_fx_sub_v")) of
            true -> "fx-";
            false -> case (Rname =:= "rt_b_fx_mul") of
                true -> "fx*";
                false -> case (Rname =:= "rt_b_fx_div") of
                    true -> "fx/";
                    false -> case (Rname =:= "rt_b_fx_mod") of
                        true -> "fxmod";
                        false -> case (Rname =:= "rt_b_fx_lt") of
                            true -> "fx<";
                            false -> case (Rname =:= "rt_b_fx_gt") of
                                true -> "fx>";
                                false -> case (Rname =:= "rt_b_fx_le") of
                                    true -> "fx<=";
                                    false -> case (Rname =:= "rt_b_fx_ge") of
                                        true -> "fx>=";
                                        false -> case (Rname =:= "rt_b_fx_eq") of
                                            true -> "fx=";
                                            false -> case (Rname =:= "rt_b_fxand") of
                                                true -> "fxand";
                                                false -> case (Rname =:= "rt_b_fxor") of
                                                    true -> "fxor";
                                                    false -> case (Rname =:= "rt_b_fxxor") of
                                                        true -> "fxxor";
                                                        false -> case (Rname =:= "rt_b_fxshl") of
                                                            true -> "fxshl";
                                                            false -> case (Rname =:= "rt_b_fxshr") of
                                                                true -> "fxshr";
                                                                false -> case (Rname =:= "rt_b_fxmulhi") of
                                                                    true -> "fxmulhi";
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

%% Extracts the element count of a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, returning `nil` otherwise.
% local
% -spec xaire_vec_len_val(any(), xaae_mem_map()) -> any().
xaire_vec_len_val(Dv, Mem) ->
    case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
        true -> al_len(Dv);
        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
            true -> xaire_list_len(al_nth(2, Dv));
            false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 5)) of
                true -> Addr = al_nth(1, Dv),
                Hk = xaire_href_hdr_kind(Addr, Mem),
                case (Hk =:= 104) of
                    true -> xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64"));
                    false -> case ((Hk =:= 120) orelse (Hk =:= 152)) of
                        true -> al_div((xaire_href_totb(Addr, Mem) - 8), 8);
                        false -> nil
                    end
                end;
                false -> nil
            end
        end
    end.

%% Reads element `idx-v` from a host vec, AIR-H struct, or tag-5 heap vec/raw-struct href, boxing raw fields in `astk`.
% local
% -spec xaire_vec_ref_val(any(), any(), string(), xaae_mem_map(), xaae_arena_stack()) -> any().
xaire_vec_ref_val(Dv, IdxV, Op, Mem, Astk) ->
    case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
        true -> xaire_ok_star_((idx(xaire_resolve_idx(IdxV, al_len(Dv), Op)))(), {values, true, al_at(Dv, idx)});
        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
            true -> Fs = al_nth(2, Dv),
            xaire_ok_star_(
                (idx(xaire_resolve_idx(IdxV, xaire_list_len(Fs), Op)))(),
                {values, true, al_nth(idx, Fs)}
            );
            false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 5)) of
                true -> Addr = al_nth(1, Dv),
                Hk = xaire_href_hdr_kind(Addr, Mem),
                case (Hk =:= 104) of
                    true -> Vlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
                    xaire_ok_star_(
                        (idx(xaire_resolve_idx(IdxV, Vlen, Op)))(),
                        {values, true, xaire_mem_load(Mem, ((Addr + 16) + (idx * 8)), "val")}
                    );
                    false -> case ((Hk =:= 120) orelse (Hk =:= 152)) of
                        true -> Nfields = al_div((xaire_href_totb(Addr, Mem) - 8), 8),
                        xaire_ok_star_(
                            (idx(xaire_resolve_idx(IdxV, Nfields, Op)))(),
                            {values, true, case (idx == 0) of
                                true -> xaire_mem_load(Mem, (Addr + 8), "val");
                                false -> case (Hk == 120) of
                                    true -> xaire_wrap_arena(
                                        xaire_unwrap_f64(xaire_mem_load(Mem, ((Addr + 16) + ((idx - 1) * 8)), "f64")),
                                        Astk
                                    );
                                    false -> Iv = xaire_unwrap_int(xaire_mem_load(Mem, ((Addr + 16) + ((idx - 1) * 8)), "i64")),
                                    case al_truthy(xaire_fixnum_p(Iv)) of
                                        true -> Iv;
                                        false -> xaire_wrap_arena(Iv, Astk)
                                    end
                                end
                            end}
                        );
                        false -> xaire_trap("type", (Op ++ " expects vec or struct"))
                    end
                end;
                false -> xaire_trap("type", (Op ++ " expects vec or struct"))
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

al_int(X) when is_integer(X) -> X;
al_int(X) when is_float(X) -> trunc(X);
al_int(S) when is_list(S) ->
    case string:to_integer(string:trim(S, leading)) of
        {N, _} when is_integer(N) -> N;
        _ -> 0
    end.

al_f64(X) when is_float(X) -> X;
al_f64(X) when is_integer(X) ->
    try float(X)
    catch
        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;
        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end
    end;
al_f64(S) when is_list(S) ->
    case string:to_float(S) of
        {F, _} when is_float(F) -> F;
        _ -> al_f64(al_int(S))
    end.

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

