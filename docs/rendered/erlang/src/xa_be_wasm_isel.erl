% [Alien pure view (erlang) | 172 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_be_wasm_loc/2, xa_be_wasm_kconst_of/2, xa_be_wasm_lvt/2, xa_be_wasm_conv/3, xa_be_wasm_load_cell/2, xa_be_wasm_fbits/1, xa_be_wasm_new_lbl/2, xa_be_wasm_emit_data/2, xa_be_wasm_static_f64_box/3, xa_be_wasm_str_const/3, xa_be_wasm_sym_const/3, xa_be_wasm_int_val/3, xa_be_wasm_tvec_const/4, xa_be_wasm_data_const/5, xa_be_wasm_bytes_to_str/2, xa_be_wasm_op/6, xa_be_wasm_ops/5, xa_be_wasm_set/4, xa_be_wasm_wrap/2, xa_be_wasm_zmask/1, xa_be_wasm_mem_width/1, xa_be_wasm_chk_stub/1, xa_be_wasm_chk_addr/4, xa_be_wasm_chk_addr_b/4, xa_be_wasm_bias_p/1, xa_be_wasm_moff/1, xa_be_wasm_chk_limit/3, xa_be_wasm_oob_br/1, xa_be_wasm_chk_span/2, xa_be_wasm_chk_range/4, xa_be_wasm_addr/6, xa_be_wasm_vmem_addr/5, xa_be_wasm_addr_b/6, xa_be_wasm_addrx_b/8, xa_be_wasm_addrx/8, xa_be_wasm_load_ty/2, xa_be_wasm_load_ty_o/3, xa_be_wasm_store_ty/2, xa_be_wasm_store_ty_o/3, xa_be_wasm_mem_vt/1, xa_be_wasm_imm_type/1, xa_be_wasm_fn_info/2, xa_be_wasm_thunk_slot/2, xa_be_wasm_code_lbl_name/2, xa_be_wasm_spill/3, xa_be_wasm_reload/3, xa_be_wasm_reload_at/5, xa_be_wasm_any_local_val_p/2, xa_be_wasm_any_local_val_loop/2, xa_be_wasm_across/3, xa_be_wasm_unsynced/4, xa_be_wasm_ssync_drop/3, xa_be_wasm_stage/5, xa_be_wasm_argv32/2, xa_be_wasm_clear_stage/3, xa_be_wasm_recv/5, xa_be_wasm_recv_extra/5, xa_be_wasm_native_rets_p/3, xa_be_wasm_native_pops/3, xa_be_wasm_native_recv/3, xa_be_wasm_native_pad/4, xa_be_wasm_native_to_mv/3, xa_be_wasm_call_legacy/2, xa_be_wasm_info_rvts/1, xa_be_wasm_info_pvts/1, xa_be_wasm_tys_to_vts/2, xa_be_wasm_info_rvt/1, xa_be_wasm_info_nres/1, xa_be_wasm_variadic_p/2, xa_be_wasm_emit_call_core/5, xa_be_wasm_emit_call/6, xa_be_wasm_clo_callee/6, xa_be_wasm_clo_argv/3, xa_be_wasm_emit_call_clo/6, xa_be_wasm_emit_alloc/6, xa_be_wasm_emit_alloc_fill/6, xa_be_wasm_emit_clo_new/6, xa_be_wasm_clo_fill/5, xa_be_wasm_op2/5, xa_be_wasm_alu/6, xa_be_wasm_cmp_vt/2, xa_be_wasm_cmp/6, xa_be_wasm_shift/5, xa_be_wasm_mul_ovf/4, xa_be_wasm_ovf/5, xa_be_wasm_divrem/5, xa_be_wasm_divrem_fallback/5, xa_be_wasm_sdiv_m1_fix/2, xa_be_wasm_fbin/6, xa_be_wasm_fminmax/4, xa_be_wasm_fcmp/4, xa_be_wasm_opty/2, xa_be_wasm_move/4, xa_be_wasm_ld64_off_stub/1, xa_be_wasm_st64_off_stub/1, xa_be_wasm_emit_load/4, xa_be_wasm_emit_store/4, xa_be_wasm_emit_loadx/4, xa_be_wasm_emit_storex/4, xa_be_wasm_emit_store_wb/4, xa_be_wasm_tc_addr/5, xa_be_wasm_emit_tc_load/4, xa_be_wasm_emit_tc_store/4, xa_be_wasm_emit_mem_bulk/5, xa_be_wasm_emit_atomic/5, xa_be_wasm_sys_routine_p/1, xa_be_wasm_sys_const/1, xa_be_wasm_unsup_sys_msg/2, xa_be_wasm_emit_sys/6, xa_be_wasm_take_pad/3, xa_be_wasm_scrub/3, xa_be_wasm_slot_ids/3, xa_be_wasm_scrub_loop/5, xa_be_wasm_emit_arena_exit/6, xa_be_wasm_scrub_keep_stage/3, xa_be_wasm_keep_range/3, xa_be_wasm_unstage/4, xa_be_wasm_emit_unary/5, xa_be_wasm_emit_rotr32/4, xa_be_wasm_emit_select/4, xa_be_wasm_emit_sym_addr/4, xa_be_wasm_emit_nullary_call/6, xa_be_wasm_lower_inst/6, xa_be_wasm_ffi_vt/1, xa_be_wasm_emit_call_ext/6, xa_be_wasm_ext_args/5, xa_be_wasm_host_enter/3, xa_be_wasm_wslot_id/2, xa_be_wasm_ld_k_body/5, xa_be_wasm_ld_o_body/4, xa_be_wasm_st_k_body/5, xa_be_wasm_st_o_body/4, xa_be_wasm_ldx_k_body/6, xa_be_wasm_stx_k_body/6, xa_be_wasm_ldx_o_body/5, xa_be_wasm_stx_o_body/5, xa_be_wasm_ldx_spec_stub/4, xa_be_wasm_ldx_gen_stub/3, xa_be_wasm_stx_spec_stub/4, xa_be_wasm_stx_gen_stub/3, xa_be_wasm_shl3_chk_body/1, xa_be_wasm_tag_chk_body/2, xa_be_wasm_vec_wr_body/1, xa_be_wasm_stub_peep_live/2, xa_be_wasm_stub_peep_map/1, xa_be_wasm_peep_stub_loads/3, xa_be_wasm_peep_push_drop/2, xa_be_wasm_peep_copy_fwd/2, xa_be_wasm_pcp_ext/3]).

%% Local index of an SSA value in the current function (error when unknown).
xa_be_wasm_loc(Name, Fx) ->
    I = maps:get(Name, maps:get("loc", Fx, nil), nil),
    case (I =:= nil orelse I =:= []) of
        true -> error(("xa-be-wasm: unknown SSA value " ++ al_str(Name) ++ " in " ++ al_str(maps:get("name", Fx, nil))));
        false -> I
    end.

%% Tagged word of SSA value name when it is a rematerialized constant (xa-be-wasm-kconst-map), else nil.
xa_be_wasm_kconst_of(Name, Fx) ->
    Km = maps:get("kconst", Fx, nil),
    case (Km =:= nil orelse Km =:= []) of
        true -> nil;
        false -> maps:get(Name, Km, nil)
    end.

%% Wasm valtype of an SSA value's local.
xa_be_wasm_lvt(Name, Fx) ->
    V = maps:get(Name, maps:get("lvt", Fx, nil), nil),
    case (V =:= nil orelse V =:= []) of
        true -> 126;
        false -> V
    end.

%% Convert the value on the wasm stack from valtype `from` to valtype `to` (bit-preserving moves).
xa_be_wasm_conv(From, To, Acc) ->
    case (From =:= To) of
        true -> Acc;
        false -> case ((From =:= 127) andalso (To =:= 126)) of
            true -> al_cons(173, Acc);
            false -> case ((From =:= 126) andalso (To =:= 127)) of
                true -> al_cons(167, Acc);
                false -> case ((From =:= 126) andalso (To =:= 124)) of
                    true -> al_cons(191, Acc);
                    false -> case ((From =:= 124) andalso (To =:= 126)) of
                        true -> al_cons(189, Acc);
                        false -> case ((From =:= 126) andalso (To =:= 125)) of
                            true -> [190 | al_cons(167, Acc)];
                            false -> case ((From =:= 125) andalso (To =:= 126)) of
                                true -> [172 | al_cons(188, Acc)];
                                false -> case ((From =:= 127) andalso (To =:= 125)) of
                                    true -> al_cons(190, Acc);
                                    false -> case ((From =:= 125) andalso (To =:= 127)) of
                                        true -> al_cons(188, Acc);
                                        false -> case ((From =:= 124) andalso (To =:= 125)) of
                                            true -> al_cons(182, Acc);
                                            false -> case ((From =:= 125) andalso (To =:= 124)) of
                                                true -> al_cons(187, Acc);
                                                false -> case ((From =:= 127) andalso (To =:= 124)) of
                                                    true -> [191 | al_cons(173, Acc)];
                                                    false -> case ((From =:= 124) andalso (To =:= 127)) of
                                                        true -> [167 | al_cons(189, Acc)];
                                                        false -> error(("xa-be-wasm: unsupported value conversion " ++ al_str(From) ++ " -> " ++ al_str(To)))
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

%% Load an 8-byte cell at a data label (`i32.const addr; i64.load`).
xa_be_wasm_load_cell(Lbl, Acc) ->
    xa_obj_wasm_mem(41, 3, 0, xa_be_wasm_addr32(Lbl, 0, Acc)).

%% Decode an imm-f payload string into its IEEE-754 64-bit pattern.
xa_be_wasm_fbits(A1) ->
    Sp = xa_be_a64_float_special_bits(A1),
    case (not (Sp =:= nil orelse Sp =:= [])) of
        true -> Sp;
        false -> case al_truthy(xa_air_hex_imm_p(A1)) of
            true -> xa_be_a64_parse_hex_i64(A1);
            false -> xa_be_a64_f64_to_bits(al_f64(A1))
        end
    end.

%% Allocate a fresh data label with prefix through the cmod id counter, returning (lbl . mc).
xa_be_wasm_new_lbl(Pfx, Mc) ->
    Lp = xa_cmod_next_id(maps:get("cmod", Mc, nil)),
    Cm = al_cdr(Lp),
    al_cons(xa_obj_sym(Pfx, al_car(Lp), Cm), al_put(Mc, "cmod", Cm)).

%% Append one data IR record to the cmod data section held in mc.
xa_be_wasm_emit_data(Rec, Mc) ->
    al_put(Mc, "cmod", xa_cmod_emit_data(Rec, maps:get("cmod", Mc, nil))).

%% Push a boxed f64 constant (static 16-byte box object, tag 5) as an i64 val, deduplicated by raw bits.
xa_be_wasm_static_f64_box(Bits, Mc, Acc) ->
    Fmap = maps:get("f64-lbls", Mc, nil),
    Hit = case (Fmap =:= nil orelse Fmap =:= []) of
        true -> nil;
        false -> maps:get(Bits, Fmap, nil)
    end,
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(xa_be_wasm_addr64(Hit, 5, Acc), Mc);
        false ->
            Lp = xa_be_wasm_new_lbl("xbw_df64_", Mc),
            Lbl = al_car(Lp),
            Mc1 = begin
                _Th1 = al_cdr(Lp),
                _Th2 = xa_be_wasm_emit_data([50], _Th1),
                _Th3 = xa_be_wasm_emit_data([0, Lbl], _Th2),
                _Th4 = xa_be_wasm_emit_data([46, 4312], _Th3),
                xa_be_wasm_emit_data([46, Bits], _Th4)
            end,
            Mc2 = case (Fmap =:= nil orelse Fmap =:= []) of
                true -> Mc1;
                false -> al_put(Mc1, "f64-lbls", al_put(Fmap, Bits, Lbl))
            end,
            al_cons(xa_be_wasm_addr64(Lbl, 5, Acc), Mc2)
    end.

%% Push a static string object pointer (tag 2), using the empty-string singleton for "".
xa_be_wasm_str_const(S, Mc, Acc) ->
    case (al_len(S) =:= 0) of
        true -> al_cons(xa_be_wasm_load_cell("rt_val_empty_str", Acc), Mc);
        false ->
            Pr = xa_cmod_intern_str(S, maps:get("cmod", Mc, nil)),
            Cm = al_cdr(Pr),
            Lbl = xa_obj_sym("xstr_", al_car(Pr), Cm),
            al_cons(xa_be_wasm_addr64(Lbl, 2, Acc), al_put(Mc, "cmod", Cm))
    end.

%% Push an interned symbol value (loaded from its startup-initialized xsym_ slot, or rt_val_t for t).
xa_be_wasm_sym_const(S, Mc, Acc) ->
    Low = string:lowercase(S),
    case (Low =:= "t") of
        true -> al_cons(xa_be_wasm_load_cell("rt_val_t", Acc), Mc);
        false ->
            Pr = xa_cmod_intern_sym(Low, maps:get("cmod", Mc, nil)),
            Cm = al_cdr(Pr),
            Lbl = xa_obj_sym("xsym_", al_car(Pr), Cm),
            al_cons(xa_be_wasm_load_cell(Lbl, Acc), al_put(Mc, "cmod", Cm))
    end.

%% Push an integer as a tagged val: inline fixnum or a startup-parsed BigInt slot.
xa_be_wasm_int_val(N, Mc, Acc) ->
    case al_truthy(xa_be_a64_fixnum_fits(N)) of
        true -> al_cons(xa_obj_wasm_i64_const((N * 8), Acc), Mc);
        false ->
            Pr = xa_cmod_intern_big(al_str(N), maps:get("cmod", Mc, nil)),
            Cm = al_cdr(Pr),
            Lbl = xa_obj_sym("xbig_", al_car(Pr), Cm),
            al_cons(xa_be_wasm_load_cell(Lbl, Acc), al_put(Mc, "cmod", Cm))
    end.

%% Push a static typed-vector object (u8/i32/i64) built from payload as a tagged val.
xa_be_wasm_tvec_const(Kind, Payload, Mc, Acc) ->
    Lp = xa_be_wasm_new_lbl("xbw_dtv_", Mc),
    Lbl = al_car(Lp),
    Xs = case (Payload =:= nil orelse Payload =:= []) of
        true -> nil;
        false -> xa_be_a64_vec_to_list(Payload)
    end,
    N = xa_list_len(Xs),
    Knum = case (Kind =:= "u8-vec") of
        true -> 248;
        false -> case (Kind =:= "i32-vec") of
            true -> 184;
            false -> 136
        end
    end,
    Eb = case (Kind =:= "u8-vec") of
        true -> 1;
        false -> case (Kind =:= "i32-vec") of
            true -> 4;
            false -> 8
        end
    end,
    Aligned = xa_be_a64_align_up((16 + (N * Eb)), 8),
    Hdr = (Knum + (Aligned * 256)),
    Mc1 = begin
        _Th1 = al_cdr(Lp),
        _Th2 = xa_be_wasm_emit_data([50], _Th1),
        _Th3 = xa_be_wasm_emit_data([0, Lbl], _Th2),
        _Th4 = xa_be_wasm_emit_data([46, Hdr], _Th3),
        xa_be_wasm_emit_data([46, N], _Th4)
    end,
    Cm = maps:get("cmod", Mc1, nil),
    Cm2 = case (Kind =:= "u8-vec") of
        true -> xa_be_a64_emit_byte_list_data(Xs, Cm);
        false -> case (Kind =:= "i32-vec") of
            true -> xa_be_a64_emit_i32_list_data(Xs, Cm);
            false -> xa_be_a64_emit_i64_list_data(Xs, Cm)
        end
    end,
    al_cons(xa_be_wasm_addr64(Lbl, 5, Acc), al_put(Mc1, "cmod", Cm2)).

%% Push the value of a (data LABEL) operand according to its data-map kind (port of the AArch64 kit's rules).
xa_be_wasm_data_const(Lbl, Boxed, Fx, Mc, Acc) ->
    Dm = maps:get("dm", Fx, nil),
    Entry = case (Dm =:= nil orelse Dm =:= []) of
        true -> nil;
        false -> maps:get(Lbl, Dm, nil)
    end,
    case (Entry =:= nil orelse Entry =:= []) of
        true -> error(("unsupported on wasm32: unresolved AIR data label " ++ al_str(Lbl)));
        false ->
            Kind = al_nth(0, Entry),
            Payload = al_nth(1, Entry),
            case (Kind =:= "string") of
                true -> xa_be_wasm_str_const(Payload, Mc, Acc);
                false -> case (Kind =:= "bytes") of
                    true -> case is_list(Payload) of
                        true -> xa_be_wasm_str_const(Payload, Mc, Acc);
                        false -> xa_be_wasm_str_const(xa_be_wasm_bytes_to_str(xa_be_a64_vec_to_list(Payload), nil), Mc, Acc)
                    end;
                    false -> case (Kind =:= "raw") of
                        true -> case is_number(Payload) of
                            true -> al_cons(xa_obj_wasm_i64_const(Payload, Acc), Mc);
                            false -> case (is_list(Payload) orelse
                                (is_list(Payload) andalso Payload =/= []) orelse
                                (is_tuple(Payload) andalso element(1, Payload) =:= al_vec)) of
                                true -> Rmap = maps:get("raw-lbls", Mc, nil),
                                Rkey = case (Rmap =:= nil orelse Rmap =:= []) of
                                    true -> nil;
                                    false ->
                                        (case al_truthy(maps:get("rt-p", Fx, nil)) of
    true -> "r:";
    false -> "u:"
end ++ al_str(Lbl))
                                end,
                                Hit = case (Rkey =:= nil orelse Rkey =:= []) of
                                    true -> nil;
                                    false -> maps:get(Rkey, Rmap, nil)
                                end,
                                case (not (Hit =:= nil orelse Hit =:= [])) of
                                    true ->
                                        case (al_car(Hit) =:= Payload) of
                                            true -> al_cons(xa_be_wasm_addr64(al_cdr(Hit), 0, Acc), Mc);
                                            false -> error(("xa-be-wasm: conflicting raw data payload for label " ++ Rkey))
                                        end;
                                    false ->
                                        Lp = xa_be_wasm_new_lbl("xbw_dr_", Mc),
                                        L2 = al_car(Lp),
                                        Mc1 = al_cdr(Lp),
                                        Mc2 = case is_list(Payload) of
                                            true -> al_put(Mc1, "cmod", xa_be_a64_emit_raw_str_data(L2, Payload, maps:get("cmod", Mc1, nil)));
                                            false ->
                                                M1 = begin
                                                    _Th1 = Mc1,
                                                    _Th2 = xa_be_wasm_emit_data([50], _Th1),
                                                    xa_be_wasm_emit_data([0, L2], _Th2)
                                                end,
                                                Cm = xa_be_a64_emit_byte_list_data(xa_be_a64_vec_to_list(Payload), maps:get("cmod", M1, nil)),
                                                al_put(M1, "cmod", Cm)
                                        end,
                                        Mc3 = case (Rkey =:= nil orelse Rkey =:= []) of
                                            true -> Mc2;
                                            false -> al_put(Mc2, "raw-lbls", al_put(Rmap, Rkey, al_cons(Payload, L2)))
                                        end,
                                        al_cons(xa_be_wasm_addr64(L2, 0, Acc), Mc3)
                                end;
                                false -> al_cons(xa_obj_wasm_i64_const(0, Acc), Mc)
                            end
                        end;
                        false -> case (Kind =:= "symbol") of
                            true -> xa_be_wasm_sym_const(al_str(Payload), Mc, Acc);
                            false -> case (Kind =:= "bigint") of
                                true -> Dec = case is_list(Payload) of
                                    true -> Payload;
                                    false -> al_str(Payload)
                                end,
                                Pr = xa_cmod_intern_big(Dec, maps:get("cmod", Mc, nil)),
                                Cm_1 = al_cdr(Pr),
                                al_cons(xa_be_wasm_load_cell(xa_obj_sym("xbig_", al_car(Pr), Cm_1), Acc), al_put(Mc, "cmod", Cm_1));
                                false -> case (Kind =:= "f64") of
                                    true -> Bits = xa_be_wasm_fbits(
                                        case is_float(Payload) of
                                            true -> al_str(Payload);
                                            false -> al_str(Payload)
                                        end
                                    ),
                                    case al_truthy(Boxed) of
                                        true -> xa_be_wasm_static_f64_box(Bits, Mc, Acc);
                                        false -> al_cons(xa_obj_wasm_i64_const(Bits, Acc), Mc)
                                    end;
                                    false -> case ((Kind =:= "u8-vec") orelse (Kind =:= "i32-vec") orelse (Kind =:= "i64-vec")) of
                                        true -> xa_be_wasm_tvec_const(Kind, Payload, Mc, Acc);
                                        false -> case ((Kind =:= "pair") orelse (Kind =:= "vec") orelse (Kind =:= "map")) of
                                            true -> Pr_1 = xa_be_a64_data_quote(Kind, Lbl, Payload, maps:get("cmod", Mc, nil)),
                                            Cm_2 = al_cdr(Pr_1),
                                            al_cons(xa_be_wasm_load_cell(xa_obj_sym("xq_", al_car(Pr_1), Cm_2), Acc), al_put(Mc, "cmod", Cm_2));
                                            false -> al_cons(xa_obj_wasm_i64_const(7, Acc), Mc)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Convert a list of byte integers into a byte string.
xa_be_wasm_bytes_to_str(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_be_wasm_bytes_to_str(al_cdr(Xs), al_cons(bytes_byte(al_car(Xs)), Acc))
    end.

%% Push operand `op` converted to valtype `want` (126/127/124/125/123); `boxed` selects val immediates
%% (fixnum ints, boxed floats) as for h.const. Returns (acc . mc).
xa_be_wasm_op(Op, Want, Boxed, Fx, Mc, Acc) ->
    Tag = xa_air_v_op_tag(Op),
    A1 = xa_air_v_op_arg1(Op),
    case (Tag =:= var) of
        true -> Tr = xa_be_wasm_tree_of(A1, Fx),
        case (not (Tr =:= nil orelse Tr =:= [])) of
            true -> xa_be_wasm_emit_tree(Tr, Want, Fx, Mc, Acc);
            false ->
                Kw = xa_be_wasm_kconst_of(A1, Fx),
                case (not (Kw =:= nil orelse Kw =:= [])) of
                    true -> al_cons(xa_be_wasm_conv(126, Want, xa_obj_wasm_i64_const(Kw, Acc)), Mc);
                    false ->
                        Srm = maps:get("slot-res", Fx, nil),
                        Sk = case (Srm =:= nil orelse Srm =:= []) of
                            true -> nil;
                            false -> maps:get(A1, Srm, nil)
                        end,
                        case (not (Sk =:= nil orelse Sk =:= [])) of
                            true ->
                                Rm = maps:get("rslot-m", Fx, nil),
                                Rf = case (Rm =:= nil orelse Rm =:= []) of
                                    true -> nil;
                                    false -> maps:get(Sk, Rm, nil)
                                end,
                                al_cons(xa_be_wasm_conv(
    126,
    Want,
    case (not (Rf =:= nil orelse Rf =:= [])) of
        true -> xa_obj_wasm_call(Rf, Acc);
        false -> xa_obj_wasm_mem(41, 3, al_wrap((8 * Sk)), xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc))
    end
), Mc);
                            false -> al_cons(xa_be_wasm_conv(xa_be_wasm_lvt(A1, Fx), Want, xa_obj_wasm_local_get(xa_be_wasm_loc(A1, Fx), Acc)), Mc)
                        end
                end
        end;
        false -> case (Tag =:= 'imm-i') of
            true -> case al_truthy(Boxed) of
                true -> R = xa_be_wasm_int_val(A1, Mc, Acc),
                al_cons(xa_be_wasm_conv(126, Want, al_car(R)), al_cdr(R));
                false -> case (Want =:= 127) of
                    true -> al_cons(xa_obj_wasm_i32_const(A1, Acc), Mc);
                    false -> case (Want =:= 124) of
                        true -> al_cons(xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(al_f64(A1)), Acc), Mc);
                        false -> case (Want =:= 125) of
                            true -> al_cons(al_cons(182, xa_obj_wasm_f64_const_bits(xa_be_a64_f64_to_bits(al_f64(A1)), Acc)), Mc);
                            false -> al_cons(xa_obj_wasm_i64_const(A1, Acc), Mc)
                        end
                    end
                end
            end;
            false -> case (Tag =:= 'imm-f') of
                true -> Bits = xa_be_wasm_fbits(A1),
                case al_truthy(Boxed) of
                    true -> R_1 = xa_be_wasm_static_f64_box(Bits, Mc, Acc),
                    al_cons(xa_be_wasm_conv(126, Want, al_car(R_1)), al_cdr(R_1));
                    false -> case (Want =:= 124) of
                        true -> al_cons(xa_obj_wasm_f64_const_bits(Bits, Acc), Mc);
                        false -> case (Want =:= 125) of
                            true -> Fb = xa_be_wasm_f32_exact_bits(Bits),
                            al_cons(case (Fb =:= nil orelse Fb =:= []) of
    true -> al_cons(182, xa_obj_wasm_f64_const_bits(Bits, Acc));
    false -> xa_obj_wasm_f32_const_bits(Fb, Acc)
end, Mc);
                            false -> case (Want =:= 127) of
                                true -> al_cons(xa_obj_wasm_i32_const(al_mod(Bits, 4294967296), Acc), Mc);
                                false -> al_cons(xa_obj_wasm_i64_const(Bits, Acc), Mc)
                            end
                        end
                    end
                end;
                false -> case (Tag =:= 'imm-nil') of
                    true -> al_cons(xa_be_wasm_conv(126, Want, xa_obj_wasm_i64_const(7, Acc)), Mc);
                    false -> case (Tag =:= 'imm-t') of
                        true -> al_cons(xa_be_wasm_conv(126, Want, xa_be_wasm_load_cell("rt_val_t", Acc)), Mc);
                        false -> case (Tag =:= 'imm-sym') of
                            true -> R_2 = xa_be_wasm_sym_const(al_str(A1), Mc, Acc),
                            al_cons(xa_be_wasm_conv(126, Want, al_car(R_2)), al_cdr(R_2));
                            false -> case (Tag =:= 'imm-str') of
                                true -> R_3 = xa_be_wasm_str_const(A1, Mc, Acc),
                                al_cons(xa_be_wasm_conv(126, Want, al_car(R_3)), al_cdr(R_3));
                                false -> case (Tag =:= 'imm-data') of
                                    true -> R_4 = xa_be_wasm_data_const(A1, Boxed, Fx, Mc, Acc),
                                    al_cons(xa_be_wasm_conv(126, Want, al_car(R_4)), al_cdr(R_4));
                                    false -> error(("xa-be-wasm: unsupported operand " ++ al_str(Op)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Push a list of operands converted to the given valtype list (raw immediates).
xa_be_wasm_ops(Ops, Wants, Fx, Mc, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(Acc, Mc);
        false -> case (Wants =:= nil orelse Wants =:= []) of
            true -> error(("xa-be-wasm: too many call arguments in " ++ al_str(maps:get("name", Fx, nil))));
            false -> R = xa_be_wasm_op(al_car(Ops), al_car(Wants), nil, Fx, Mc, Acc),
            xa_be_wasm_ops(al_cdr(Ops), al_cdr(Wants), Fx, al_cdr(R), al_car(R))
        end
    end.

%% Store the i64/f64/... value on the stack (valtype `from`) into SSA destination `name` (or its shadow slot when slot-resident).
xa_be_wasm_set(Name, From, Fx, Acc) ->
    Srm = maps:get("slot-res", Fx, nil),
    Sk = case (Srm =:= nil orelse Srm =:= []) of
        true -> nil;
        false -> maps:get(Name, Srm, nil)
    end,
    case (not (Sk =:= nil orelse Sk =:= [])) of
        true ->
            Wm = maps:get("wslot-m", Fx, nil),
            Wf = case (Wm =:= nil orelse Wm =:= []) of
                true -> nil;
                false -> maps:get(Sk, Wm, nil)
            end,
            A0 = xa_be_wasm_conv(From, 126, Acc),
            case (not (Wf =:= nil orelse Wf =:= [])) of
                true -> xa_obj_wasm_call(Wf, A0);
                false ->
                    Ta = maps:get("ta", Fx, nil),
                    _Th1 = A0,
                    _Th2 = xa_obj_wasm_local_set(Ta, _Th1),
                    _Th3 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th2),
                    _Th4 = xa_obj_wasm_local_get(Ta, _Th3),
                    xa_obj_wasm_mem(55, 3, al_wrap((8 * Sk)), _Th4)
            end;
        false ->
            xa_obj_wasm_local_set(
                xa_be_wasm_loc(Name, Fx),
                xa_be_wasm_conv(From, xa_be_wasm_lvt(Name, Fx), Acc)
            )
    end.

%% Sign-extend the i64 on the stack to the canonical form of a narrow integer type (no-op for 64-bit types).
xa_be_wasm_wrap(Ty, Acc) ->
    case (Ty =:= "i8") of
        true -> al_cons(194, Acc);
        false -> case (Ty =:= "i16") of
            true -> al_cons(195, Acc);
            false -> case (Ty =:= "i32") of
                true -> al_cons(196, Acc);
                false -> Acc
            end
        end
    end.

%% Byte mask for zero-extending a narrow source type (nil for 64-bit types).
xa_be_wasm_zmask(Ty) ->
    case (Ty =:= "i8") of
        true -> 255;
        false -> case (Ty =:= "i16") of
            true -> 65535;
            false -> case (Ty =:= "i32") of
                true -> 4294967295;
                false -> nil
            end
        end
    end.

%% Byte span of one load or store of AIR memory type ty (i8/b1 1, i16 2, i32/f32 4, vec 16, else 8).
xa_be_wasm_mem_width(Ty) ->
    case ((Ty =:= "i8") orelse (Ty =:= "b1")) of
        true -> 1;
        false -> case (Ty =:= "i16") of
            true -> 2;
            false -> case ((Ty =:= "i32") orelse (Ty =:= "f32")) of
                true -> 4;
                false -> case (Ty =:= "vec") of
                    true -> 16;
                    false -> 8
                end
            end
        end
    end.

%% Name of the outlined bounds-check helper for access width nb, or nil.
xa_be_wasm_chk_stub(Nb) ->
    case (Nb =:= 1) of
        true -> "__wasm_chk1";
        false -> case (Nb =:= 2) of
            true -> "__wasm_chk2";
            false -> case (Nb =:= 4) of
                true -> "__wasm_chk4";
                false -> case (Nb =:= 8) of
                    true -> "__wasm_chk8";
                    false -> case (Nb =:= 16) of
                        true -> "__wasm_chk16";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Turn the i64 address on the stack into a bounds-checked i32 address for an access of nb bytes. Calls the low-index
%% outlined `__wasm_chkN` helper when present, falling back to inline checking for custom widths or unit fixtures.
xa_be_wasm_chk_addr(Nb, Fx, Mc, Acc) ->
    Snm = xa_be_wasm_chk_stub(Nb),
    Info = case (Snm =:= nil orelse Snm =:= []) of
        true -> nil;
        false -> xa_be_wasm_fn_info(Snm, Mc)
    end,
    case (not (Info =:= nil orelse Info =:= [])) of
        true -> xa_obj_wasm_call(al_nth(0, Info), Acc);
        false ->
            Ta = maps:get("ta", Fx, nil),
            Lim = xa_be_wasm_g_lim(Nb),
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_local_tee(Ta, _Th1),
            _Th3 = xa_obj_wasm_i64_const(4096, _Th2),
            _Th4 = xa_obj_wasm_op(125, _Th3),
            _Th5 = xa_be_wasm_chk_limit(Nb, Lim, _Th4),
            _Th6 = xa_be_wasm_oob_br(_Th5),
            _Th7 = xa_obj_wasm_local_get(Ta, _Th6),
            xa_obj_wasm_op(167, _Th7)
    end.

%% Biased form of xa-be-wasm-chk-addr: the i64 on the stack is already addr - 4096, and the checked i32 it leaves
%% is that biased value, so the access adds 4096 back through its memarg offset (xa-be-wasm-moff).
xa_be_wasm_chk_addr_b(Nb, Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    _Th1 = Acc,
    _Th2 = xa_obj_wasm_local_tee(Ta, _Th1),
    _Th3 = xa_be_wasm_chk_limit(Nb, xa_be_wasm_g_lim(Nb), _Th2),
    _Th4 = xa_be_wasm_oob_br(_Th3),
    _Th5 = xa_obj_wasm_local_get(Ta, _Th4),
    xa_obj_wasm_op(167, _Th5).

%% Does a load or store with offset operand off use the biased address form? Only a nonzero immediate offset folds
%% the -4096 bias into its own constant for free; the access then carries memarg offset 4096.
xa_be_wasm_bias_p(Off) ->
    ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (not (xa_air_v_op_arg1(Off) == 0))).

%% Memarg offset of a load or store addressed by xa-be-wasm-addr-b / xa-be-wasm-addrx-b with offset operand off.
xa_be_wasm_moff(Off) ->
    case al_truthy(xa_be_wasm_bias_p(Off)) of
        true -> 4096;
        false -> 0
    end.

%% Compare addr - 4096 (on the stack) against the nb-byte access limit, from global lim when present.
xa_be_wasm_chk_limit(Nb, Lim, Acc) ->
    case (Lim =:= nil orelse Lim =:= []) of
        true -> xa_be_wasm_chk_span(Nb, xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), Acc));
        false -> xa_obj_wasm_op(86, xa_obj_wasm_global_get(Lim, Acc))
    end.

%% Branch to the function's shared memory-fault trap block (rt_wasm_oob_trap) when the i32 on the stack is nonzero:
%% a `(tbr)` placeholder that xa-obj-wasm-pp-body turns into `br_if` once the body's nesting depth is known.
xa_be_wasm_oob_br(Acc) ->
    al_cons([tbr], Acc).

%% Finish the bounds compare of xa-be-wasm-chk-addr ($memlim4k is on the stack above addr - 4096): a one-byte access
%% traps on (addr - 4096) >=u $memlim4k, a wider one on (addr - 4096) >u ($memlim4k - nb).
xa_be_wasm_chk_span(Nb, Acc) ->
    case (Nb =< 1) of
        true -> xa_obj_wasm_op(90, Acc);
        false ->
            _Th1 = Acc,
            _Th2 = xa_obj_wasm_i64_const(Nb, _Th1),
            _Th3 = xa_obj_wasm_op(125, _Th2),
            xa_obj_wasm_op(86, _Th3)
    end.

%% Raise the memory-fault error unless [ta, ta + n) stays inside linear memory, given that xa-be-wasm-chk-addr has just
%% accepted ta and the i64 local n holds a count already known to be <= $memlim4k (so the sum cannot wrap).
xa_be_wasm_chk_range(N, Fx, Mc, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_wasm_local_get(maps:get("ta", Fx, nil), _Th1),
    _Th3 = xa_obj_wasm_i64_const(4096, _Th2),
    _Th4 = xa_obj_wasm_op(125, _Th3),
    _Th5 = xa_obj_wasm_local_get(N, _Th4),
    _Th6 = xa_obj_wasm_op(124, _Th5),
    _Th7 = xa_obj_wasm_global_get(xa_be_wasm_g_memlim(), _Th6),
    _Th8 = xa_obj_wasm_op(86, _Th7),
    xa_be_wasm_oob_br(_Th8).

%% Push the i32 address base + off (both operands, off typically immediate), checked for an nb-byte access.
xa_be_wasm_addr(Base, Off, Nb, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    R1 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
        true -> R0;
        false ->
            R = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0), al_car(R0)),
            al_cons(al_cons(124, al_car(R)), al_cdr(R))
    end,
    al_cons(xa_be_wasm_chk_addr(Nb, Fx, al_cdr(R1), al_car(R1)), al_cdr(R1)).

%% Fold 1..4096 into a SIMD memarg: a passing biased check proves base did not wrap and fits wasm32.
xa_be_wasm_vmem_addr(Base, Off, Fx, Mc, Acc) ->
    K = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Off);
        false -> 0
    end,
    Info = xa_be_wasm_fn_info("__wasm_chk16_off", Mc),
    case ((not (Info =:= nil orelse Info =:= [])) andalso (1 =< K) andalso (K =< 4096)) of
        true ->
            R = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            [xa_obj_wasm_call(al_nth(0, Info), xa_obj_wasm_i64_const((4096 - K), al_car(R))), al_cdr(R), K];
        false ->
            R_1 = xa_be_wasm_addr(Base, Off, 16, Fx, Mc, Acc),
            [al_car(R_1), al_cdr(R_1), 0]
    end.

%% Load/store addressing: like xa-be-wasm-addr, but a nonzero immediate offset k is pushed as k - 4096 and checked
%% biased (xa-be-wasm-chk-addr-b), saving the separate bias subtraction; pair with memarg offset xa-be-wasm-moff.
xa_be_wasm_addr_b(Base, Off, Nb, Fx, Mc, Acc) ->
    case al_truthy(xa_be_wasm_bias_p(Off)) of
        true ->
            R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_chk_addr_b(
    Nb,
    Fx,
    al_cdr(R0),
    al_cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(Off) - 4096), al_car(R0)))
), al_cdr(R0));
        false -> xa_be_wasm_addr(Base, Off, Nb, Fx, Mc, Acc)
    end.

%% Indexed form of xa-be-wasm-addr-b: base + idx*scale + off (a zero immediate offset adds nothing).
xa_be_wasm_addrx_b(Base, Idx, Scale, Off, Nb, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(Idx, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    R2 = xa_be_wasm_op(Scale, 126, nil, Fx, al_cdr(R1), al_car(R1)),
    A2 = [124 | al_cons(126, al_car(R2))],
    case al_truthy(xa_be_wasm_bias_p(Off)) of
        true -> al_cons(xa_be_wasm_chk_addr_b(
    Nb,
    Fx,
    al_cdr(R2),
    al_cons(124, xa_obj_wasm_i64_const((xa_air_v_op_arg1(Off) - 4096), A2))
), al_cdr(R2));
        false -> case (xa_air_v_op_tag(Off) =:= 'imm-i') of
            true -> al_cons(xa_be_wasm_chk_addr(Nb, Fx, al_cdr(R2), A2), al_cdr(R2));
            false -> R3 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R2), A2),
            al_cons(xa_be_wasm_chk_addr(Nb, Fx, al_cdr(R3), al_cons(124, al_car(R3))), al_cdr(R3))
        end
    end.

%% Push the i32 address base + idx*scale + off, checked for an nb-byte access (skips `* 1` and `+ 0`).
xa_be_wasm_addrx(Base, Idx, Scale, Off, Nb, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(Base, 126, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(Idx, 126, nil, Fx, al_cdr(R0), al_car(R0)),
    Sk = case (xa_air_v_op_tag(Scale) =:= 'imm-i') of
        true -> xa_air_v_op_arg1(Scale);
        false -> 0
    end,
    R2 = case (Sk == 1) of
        true -> R1;
        false -> case (Sk == 2) of
            true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(1, al_car(R1))), al_cdr(R1));
            false -> case (Sk == 4) of
                true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(2, al_car(R1))), al_cdr(R1));
                false -> case (Sk == 8) of
                    true -> al_cons(al_cons(134, xa_obj_wasm_i64_const(3, al_car(R1))), al_cdr(R1));
                    false -> Rs = xa_be_wasm_op(Scale, 126, nil, Fx, al_cdr(R1), al_car(R1)),
                    al_cons(al_cons(126, al_car(Rs)), al_cdr(Rs))
                end
            end
        end
    end,
    A2 = al_cons(124, al_car(R2)),
    R3 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
        true -> al_cons(A2, al_cdr(R2));
        false ->
            Ro = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R2), A2),
            al_cons(al_cons(124, al_car(Ro)), al_cdr(Ro))
    end,
    al_cons(xa_be_wasm_chk_addr(Nb, Fx, al_cdr(R3), al_car(R3)), al_cdr(R3)).

%% Emit a typed load from the i32 address on the stack, leaving the value in its natural valtype.
xa_be_wasm_load_ty(Ty, Acc) ->
    xa_be_wasm_load_ty_o(Ty, 0, Acc).

%% xa-be-wasm-load-ty with static memarg offset mo.
xa_be_wasm_load_ty_o(Ty, Mo, Acc) ->
    case (Ty =:= "f64") of
        true -> xa_obj_wasm_mem(43, 3, Mo, Acc);
        false -> case (Ty =:= "f32") of
            true -> xa_obj_wasm_mem(42, 2, Mo, Acc);
            false -> case (Ty =:= "i32") of
                true -> xa_obj_wasm_mem(52, 2, Mo, Acc);
                false -> case (Ty =:= "i16") of
                    true -> xa_obj_wasm_mem(50, 1, Mo, Acc);
                    false -> case (Ty =:= "i8") of
                        true -> xa_obj_wasm_mem(48, 0, Mo, Acc);
                        false -> case (Ty =:= "b1") of
                            true -> _Th1 = Acc,
                            _Th2 = xa_obj_wasm_mem(45, 0, Mo, _Th1),
                            _Th3 = xa_obj_wasm_i32_const(0, _Th2),
                            xa_obj_wasm_op(71, _Th3);
                            false -> case (Ty =:= "vec") of
                                true -> xa_obj_wasm_uleb(Mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(0, al_cons(253, Acc))));
                                false -> xa_obj_wasm_mem(41, 3, Mo, Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Emit a typed store of (i32 address, value) on the stack.
xa_be_wasm_store_ty(Ty, Acc) ->
    xa_be_wasm_store_ty_o(Ty, 0, Acc).

%% xa-be-wasm-store-ty with static memarg offset mo.
xa_be_wasm_store_ty_o(Ty, Mo, Acc) ->
    case (Ty =:= "f64") of
        true -> xa_obj_wasm_mem(57, 3, Mo, Acc);
        false -> case (Ty =:= "f32") of
            true -> xa_obj_wasm_mem(56, 2, Mo, Acc);
            false -> case (Ty =:= "i32") of
                true -> xa_obj_wasm_mem(62, 2, Mo, Acc);
                false -> case (Ty =:= "i16") of
                    true -> xa_obj_wasm_mem(61, 1, Mo, Acc);
                    false -> case (Ty =:= "i8") of
                        true -> xa_obj_wasm_mem(60, 0, Mo, Acc);
                        false -> case (Ty =:= "b1") of
                            true -> xa_obj_wasm_mem(58, 0, Mo, Acc);
                            false -> case (Ty =:= "vec") of
                                true -> xa_obj_wasm_uleb(Mo, xa_obj_wasm_uleb(4, xa_obj_wasm_uleb(11, al_cons(253, Acc))));
                                false -> xa_obj_wasm_mem(55, 3, Mo, Acc)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Valtype produced by xa-be-wasm-load-ty for an AIR memory type.
xa_be_wasm_mem_vt(Ty) ->
    case (Ty =:= "f64") of
        true -> 124;
        false -> case (Ty =:= "f32") of
            true -> 125;
            false -> case (Ty =:= "b1") of
                true -> 127;
                false -> case (Ty =:= "vec") of
                    true -> 123;
                    false -> 126
                end
            end
        end
    end.

%% Extract the AIR type name of an (imm-type T) first operand, or nil.
xa_be_wasm_imm_type(Args) ->
    case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
        true -> xa_be_wasm_tyname(xa_air_v_op_arg1(al_car(Args)));
        false -> nil
    end.

%% Look up a callable function's record (idx param-air-types ret-air-types var-results-p) by AIR name.
xa_be_wasm_fn_info(Name, Mc) ->
    maps:get(Name, maps:get("fns", Mc, nil), nil).

%% Allocate (or reuse) the table slot of the closure thunk for function `name`, returning (slot . mc).
xa_be_wasm_thunk_slot(Name, Mc) ->
    Hit = maps:get(Name, maps:get("thunks", Mc, nil), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, Mc);
        false -> case al_null(xa_be_wasm_fn_info(Name, Mc)) of
            true -> error(("xa-be-wasm: address of unknown function " ++ al_str(Name)));
            false -> K = al_wrap((maps:get("nthunk", Mc, nil) + 1)),
            al_cons(K, begin
    _Th1 = Mc,
    _Th2 = xa_be_wasm_mput("nthunk", K, _Th1),
    _Th3 = xa_be_wasm_mput("thunks", al_put(maps:get("thunks", Mc, nil), Name, K), _Th2),
    xa_be_wasm_mput("thunk-ord", al_cons(Name, maps:get("thunk-ord", Mc, nil)), _Th3)
end)
        end
    end.

%% Resolve a code label (xfn_N / runtime routine label) to its AIR function name, or nil for data labels.
xa_be_wasm_code_lbl_name(Lbl, Mc) ->
    Nm = maps:get(Lbl, maps:get("lbl2name", Mc, nil), nil),
    case (not (Nm =:= nil orelse Nm =:= [])) of
        true -> Nm;
        false -> case (not al_null(xa_be_wasm_fn_info(Lbl, Mc))) of
            true -> Lbl;
            false -> nil
        end
    end.

%% Spill the given val names to their shadow slots (skipping slot-resident vals, already written on definition).
xa_be_wasm_spill(Names, Fx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Srm = maps:get("slot-res", Fx, nil),
            case ((not (Srm =:= nil orelse Srm =:= [])) andalso (not al_null(maps:get(Nm, Srm, nil)))) of
                true -> xa_be_wasm_spill(al_cdr(Names), Fx, Acc);
                false ->
                    K = maps:get(Nm, maps:get("slots", Fx, nil), nil),
                    Wm = maps:get("wslot-m", Fx, nil),
                    Wf = case (Wm =:= nil orelse Wm =:= []) of
                        true -> nil;
                        false -> maps:get(K, Wm, nil)
                    end,
                    xa_be_wasm_spill(
                        al_cdr(Names),
                        Fx,
                        case (not (Wf =:= nil orelse Wf =:= [])) of
                            true -> xa_obj_wasm_call(Wf, xa_obj_wasm_local_get(xa_be_wasm_loc(Nm, Fx), Acc));
                            false ->
                                _Th1 = Acc,
                                _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
                                _Th3 = xa_obj_wasm_local_get(xa_be_wasm_loc(Nm, Fx), _Th2),
                                xa_obj_wasm_mem(55, 3, al_wrap((8 * K)), _Th3)
                        end
                    )
            end
    end.

%% Reload the given val names from their shadow slots (skipping slot-resident vals, always read directly from their slot).
xa_be_wasm_reload(Names, Fx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Names),
            Srm = maps:get("slot-res", Fx, nil),
            case ((not (Srm =:= nil orelse Srm =:= [])) andalso (not al_null(maps:get(Nm, Srm, nil)))) of
                true -> xa_be_wasm_reload(al_cdr(Names), Fx, Acc);
                false ->
                    K = maps:get(Nm, maps:get("slots", Fx, nil), nil),
                    Rm = maps:get("rslot-m", Fx, nil),
                    Rf = case (Rm =:= nil orelse Rm =:= []) of
                        true -> nil;
                        false -> maps:get(K, Rm, nil)
                    end,
                    xa_be_wasm_reload(
                        al_cdr(Names),
                        Fx,
                        case (not (Rf =:= nil orelse Rf =:= [])) of
                            true -> xa_obj_wasm_local_set(xa_be_wasm_loc(Nm, Fx), xa_obj_wasm_call(Rf, Acc));
                            false ->
                                _Th1 = Acc,
                                _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
                                _Th3 = xa_obj_wasm_mem(41, 3, al_wrap((8 * K)), _Th2),
                                xa_obj_wasm_local_set(xa_be_wasm_loc(Nm, Fx), _Th3)
                        end
                    )
            end
    end.

%% Reload non-skipped, non-slot-resident val names live across safepoint `(bi, ii)` from their shadow slots.
xa_be_wasm_reload_at(Bi, Ii, Names, Fx, Acc) ->
    Rs = maps:get("rskip", Fx, nil),
    Sk = case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> maps:get(al_wrap((al_wrap((Bi * 100000)) + Ii)), Rs, nil)
    end,
    xa_be_wasm_reload(
        case (Sk =:= nil orelse Sk =:= []) of
            true -> Names;
            false -> xa_be_wasm_ssync_drop(Names, Sk, nil)
        end,
        Fx,
        Acc
    ).

%% True when at least one name in `names` is NOT slot-resident (needs local spill/reload around a safepoint).
xa_be_wasm_any_local_val_p(Names, Fx) ->
    Srm = maps:get("slot-res", Fx, nil),
    xa_be_wasm_any_local_val_loop(Names, Srm).

%% Tail-recursive check of xa-be-wasm-any-local-val-p.
xa_be_wasm_any_local_val_loop(Names, Srm) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false -> case ((Srm =:= nil orelse Srm =:= []) orelse al_null(maps:get(al_car(Names), Srm, nil))) of
            true -> true;
            false -> xa_be_wasm_any_local_val_loop(al_cdr(Names), Srm)
        end
    end.

%% Val names live across the safepoint at (bi, ii).
xa_be_wasm_across(Bi, Ii, Fx) ->
    maps:get(al_wrap((al_wrap((Bi * 100000)) + Ii)), maps:get("across", Fx, nil), nil).

%% The names of xs to spill at safepoint (bi, ii): those whose slot does not already hold their current local value
%% on every path there (xa-be-wasm-ssync-skip), in order.
xa_be_wasm_unsynced(Bi, Ii, Xs, Fx) ->
    Sk = maps:get(al_wrap((al_wrap((Bi * 100000)) + Ii)), maps:get("ssync", Fx, nil), nil),
    case (Sk =:= nil orelse Sk =:= []) of
        true -> Xs;
        false -> xa_be_wasm_ssync_drop(Xs, Sk, nil)
    end.

%% Names of xs that set map sk does not hold, in order.
xa_be_wasm_ssync_drop(Xs, Sk, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(maps:get(al_car(Xs), Sk, nil)) of
            true -> xa_be_wasm_ssync_drop(al_cdr(Xs), Sk, al_cons(al_car(Xs), Acc));
            false -> xa_be_wasm_ssync_drop(al_cdr(Xs), Sk, Acc)
        end
    end.

%% Store each operand (as an i64 word) into consecutive stage slots starting at frame slot K.
xa_be_wasm_stage(Args, J, Fx, Mc, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            A0 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), Acc),
            R = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, A0),
            A1 = xa_obj_wasm_mem(55, 3, al_wrap((8 * al_wrap((maps:get("K", Fx, nil) + J)))), al_car(R)),
            xa_be_wasm_stage(al_cdr(Args), al_wrap((J + 1)), Fx, al_cdr(R), A1)
    end.

%% Push the i32 argv pointer of the stage area.
xa_be_wasm_argv32(Fx, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
    _Th3 = xa_obj_wasm_i32_const(al_wrap((8 * maps:get("K", Fx, nil))), _Th2),
    xa_obj_wasm_op(106, _Th3).

%% Clear expired stage roots after their consumer returns, without disturbing the primary result.
xa_be_wasm_clear_stage(N, Fx, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            _Th1 = Acc,
            _Th2 = xa_be_wasm_argv32(Fx, _Th1),
            _Th3 = xa_obj_wasm_i32_const(0, _Th2),
            _Th4 = xa_obj_wasm_i32_const(al_wrap((N * 8)), _Th3),
            xa_obj_wasm_memory_fill(_Th4)
    end.

%% Store received results: primary (valtype pvt, or none) into dst 0, extras from $mv globals.
xa_be_wasm_recv(Dsts, Pvt, FixedN, Fx, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true ->
            case (Pvt =:= nil orelse Pvt =:= []) of
                true -> Acc;
                false -> xa_obj_wasm_drop(Acc)
            end;
        false ->
            A0 = case (Pvt =:= nil orelse Pvt =:= []) of
                true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, xa_obj_wasm_i64_const(7, Acc));
                false -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), Pvt, Fx, Acc)
            end,
            xa_be_wasm_recv_extra(al_cdr(Dsts), 1, FixedN, Fx, A0)
    end.

%% Receive extra results k.. from $mv_k (guarded by $mvn unless the callee has a fixed result count > k).
xa_be_wasm_recv_extra(Dsts, K, FixedN, Fx, Acc) ->
    case ((Dsts =:= nil orelse Dsts =:= []) orelse (K > 7)) of
        true -> Acc;
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            A1 = case ((not (FixedN =:= nil orelse FixedN =:= [])) andalso (FixedN > K)) of
                true -> xa_obj_wasm_global_get(xa_be_wasm_g_mv(K), Acc);
                false ->
                    _Th1 = Acc,
                    _Th2 = xa_obj_wasm_global_get(xa_be_wasm_g_mvn(), _Th1),
                    _Th3 = xa_obj_wasm_i32_const(K, _Th2),
                    _Th4 = xa_obj_wasm_op(74, _Th3),
                    _Th5 = xa_obj_wasm_if(126, _Th4),
                    _Th6 = xa_obj_wasm_global_get(xa_be_wasm_g_mv(K), _Th5),
                    _Th7 = xa_obj_wasm_else(_Th6),
                    _Th8 = xa_obj_wasm_i64_const(7, _Th7),
                    xa_obj_wasm_end(_Th8)
            end,
            xa_be_wasm_recv_extra(al_cdr(Dsts), al_wrap((K + 1)), FixedN, Fx, xa_be_wasm_set(Nm, 126, Fx, A1))
    end.

%% Require explicit, fixed-arity returns; tail forwarding still uses the legacy result ABI.
xa_be_wasm_native_rets_p(Blks, I, N) ->
    case (I >= xa_air_v_nblks(Blks)) of
        true -> true;
        false ->
            Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, I)),
            Op = al_str(xa_air_term_op(Tm)),
            case al_truthy(case (Op =:= "ret") of
                true -> (N =:= xa_list_len(xa_air_term_args(Tm)));
                false -> ((Op =:= "br") orelse
                    (Op =:= "jump") orelse
                    (Op =:= "switch") orelse
                    (Op =:= "trap") orelse
                    (Op =:= "unreachable"))
            end) of
                true ->
                    xa_be_wasm_native_rets_p(Blks, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Plan stack pops in reverse order; also collect destinations that need nil padding.
xa_be_wasm_native_pops(Vts, Ds, Acc) ->
    case (Vts =:= nil orelse Vts =:= []) of
        true -> al_cons(Acc, Ds);
        false ->
            xa_be_wasm_native_pops(
                al_cdr(Vts),
                case (Ds =:= nil orelse Ds =:= []) of
                    true -> nil;
                    false -> al_cdr(Ds)
                end,
                al_cons([
                    al_car(Vts),
                    case (Ds =:= nil orelse Ds =:= []) of
                        true -> nil;
                        false -> xa_air_v_dst_name(al_car(Ds))
                    end
                ], Acc)
            )
    end.

%% Consume native results before any safepoint, rooting tagged results exactly as for single-result calls.
xa_be_wasm_native_recv(Pops, Fx, Acc) ->
    case (Pops =:= nil orelse Pops =:= []) of
        true -> Acc;
        false ->
            P = al_car(Pops),
            xa_be_wasm_native_recv(
                al_cdr(Pops),
                Fx,
                case al_null(al_nth(1, P)) of
                    true -> xa_obj_wasm_drop(Acc);
                    false -> xa_be_wasm_set(al_nth(1, P), al_car(P), Fx, Acc)
                end
            )
    end.

%% Pad missing fixed results without reading or mutating the legacy multiple-value state.
xa_be_wasm_native_pad(Ds, K, Fx, Acc) ->
    case ((Ds =:= nil orelse Ds =:= []) orelse (K > 7)) of
        true -> Acc;
        false ->
            xa_be_wasm_native_pad(
                al_cdr(Ds),
                al_wrap((K + 1)),
                Fx,
                xa_be_wasm_set(xa_air_v_dst_name(al_car(Ds)), 126, Fx, xa_obj_wasm_i64_const(7, Acc))
            )
    end.

%% Stash typed extra results into the legacy globals, leaving the primary result on the stack.
xa_be_wasm_native_to_mv(Vts, K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false ->
            xa_be_wasm_native_to_mv(
                al_cdr(Vts),
                al_wrap((K - 1)),
                xa_obj_wasm_global_set(xa_be_wasm_g_mv(K), xa_be_wasm_conv(al_car(Vts), 126, Acc))
            )
    end.

%% Bridge native results at legacy tail calls, closure thunks, and generated entry points.
xa_be_wasm_call_legacy(Info, Acc) ->
    case (not al_truthy(al_nth(4, Info))) of
        true -> Acc;
        false ->
            Vts = xa_be_wasm_info_rvts(Info),
            N = xa_list_len(Vts),
            _Th1 = Acc,
            _Th2 = xa_be_wasm_native_to_mv(lists:reverse(Vts), al_wrap((N - 1)), _Th1),
            _Th3 = xa_obj_wasm_i32_const(N, _Th2),
            xa_obj_wasm_global_set(xa_be_wasm_g_mvn(), _Th3)
    end.

%% Actual Wasm result vector of a callable, including all fixed native results when enabled.
xa_be_wasm_info_rvts(Info) ->
    case al_truthy(al_nth(4, Info)) of
        true -> xa_be_wasm_tys_to_vts(al_nth(2, Info), nil);
        false -> xa_be_wasm_res_vts(al_nth(2, Info))
    end.

%% Wasm param valtypes of a callable record.
xa_be_wasm_info_pvts(Info) ->
    xa_be_wasm_tys_to_vts(al_nth(1, Info), nil).

%% Map a list of AIR types to valtypes.
xa_be_wasm_tys_to_vts(Tys, Acc) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_wasm_tys_to_vts(al_cdr(Tys), al_cons(xa_be_wasm_vt(al_car(Tys)), Acc))
    end.

%% Wasm primary result valtype of a callable record (nil when void).
xa_be_wasm_info_rvt(Info) ->
    Rs = al_nth(2, Info),
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> xa_be_wasm_vt(al_car(Rs))
    end.

%% Fixed result count of a callable record (nil when var-results).
xa_be_wasm_info_nres(Info) ->
    case al_truthy(al_nth(3, Info)) of
        true -> nil;
        false -> xa_list_len(al_nth(2, Info))
    end.

%% Is runtime routine `nm` called with the variadic (argc, argv) ABI?
xa_be_wasm_variadic_p(Nm, Mc) ->
    Info = xa_be_wasm_fn_info(Nm, Mc),
    case (not (Info =:= nil orelse Info =:= [])) of
        true ->
            case al_truthy(xa_be_a64_rt_variadic_p(Nm)) of
                true ->
                    (xa_list_len(al_nth(1, Info)) =:= 2);
                false -> nil
            end;
        false -> nil
    end.

%% Emit a non-tail call to callable `nm` with operands `cargs` (variadic runtime ABI staged in frame slots).
%% Leaves the primary result on the stack; returns (acc mc pvt info).
xa_be_wasm_emit_call_core(Nm, Cargs, Fx, Mc, Acc) ->
    Info = xa_be_wasm_fn_info(Nm, Mc),
    case (Info =:= nil orelse Info =:= []) of
        true -> error(("unsupported on wasm32: call to unknown function " ++ al_str(Nm)));
        false -> case al_truthy(xa_be_wasm_variadic_p(Nm, Mc)) of
            true -> R = xa_be_wasm_stage(Cargs, 0, Fx, Mc, Acc),
            A1 = begin
                _Th1 = al_car(R),
                _Th2 = xa_obj_wasm_i64_const(xa_list_len(Cargs), _Th1),
                _Th3 = xa_be_wasm_argv32(Fx, _Th2),
                _Th4 = xa_obj_wasm_op(173, _Th3),
                xa_obj_wasm_call(al_nth(0, Info), _Th4)
            end,
            [xa_be_wasm_clear_stage(xa_list_len(Cargs), Fx, A1), al_cdr(R), xa_be_wasm_info_rvt(Info), Info];
            false -> Pv = xa_be_wasm_info_pvts(Info),
            _ = case (not (xa_list_len(Pv) =:= xa_list_len(Cargs))) of
                true -> error(("xa-be-wasm: arity mismatch calling " ++ (al_str(Nm) ++ (" from " ++ al_str(maps:get("name", Fx, nil))))));
                false -> true
            end,
            R_1 = xa_be_wasm_ops(Cargs, Pv, Fx, Mc, Acc),
            [xa_obj_wasm_call(al_nth(0, Info), al_car(R_1)), al_cdr(R_1), xa_be_wasm_info_rvt(Info), Info]
        end
    end.

%% Lower call / call.u / call.rt: inline hot writable/nursery probes when eligible, else spill, call, receive, reload.
xa_be_wasm_emit_call(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Inl = xa_be_wasm_emit_call_inline(Ins, Bi, Fx, Mc, Acc),
    case (not (Inl =:= nil orelse Inl =:= [])) of
        true -> Inl;
        false ->
            Args = xa_air_inst_args(Ins),
            Nm = xa_air_v_callee_name(Args),
            Sp = xa_be_wasm_safepoint_p(Ins, maps:get("nogc", Mc, nil)),
            Xs = case al_truthy(Sp) of
                true -> xa_be_wasm_across(Bi, Ii, Fx);
                false -> nil
            end,
            A0 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
            Ds = xa_air_inst_dsts(Ins),
            Info0 = xa_be_wasm_fn_info(Nm, Mc),
            Dsk = case ((not (Info0 =:= nil orelse Info0 =:= [])) andalso
                (not al_truthy(al_nth(4, Info0))) andalso
                (not al_null(xa_be_wasm_info_rvt(Info0))) andalso
                (is_list(Ds) andalso Ds =/= []) andalso
                al_null(al_cdr(Ds))) of
                true -> xa_be_wasm_slot_of(xa_air_v_dst_name(al_car(Ds)), Fx);
                false -> nil
            end,
            Cr = xa_be_wasm_emit_call_core(Nm, al_cdr(Args), Fx, Mc, xa_be_wasm_slot_pre(Dsk, Fx, A0)),
            Info = al_nth(3, Cr),
            A1 = case (not (Dsk =:= nil orelse Dsk =:= [])) of
                true -> xa_be_wasm_set_pre(xa_air_v_dst_name(al_car(Ds)), Dsk, al_nth(2, Cr), Fx, al_nth(0, Cr));
                false -> case al_truthy(al_nth(4, Info)) of
                    true -> P = xa_be_wasm_native_pops(xa_be_wasm_info_rvts(Info), Ds, nil),
                    xa_be_wasm_native_pad(
                        al_cdr(P),
                        xa_be_wasm_info_nres(Info),
                        Fx,
                        xa_be_wasm_native_recv(al_car(P), Fx, al_nth(0, Cr))
                    );
                    false -> xa_be_wasm_recv(Ds, al_nth(2, Cr), nil, Fx, al_nth(0, Cr))
                end
            end,
            al_cons(xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, A1), al_nth(1, Cr))
    end.

%% Push the closure-call operands (env, argv, argc, table index) for closure operand `clo` with staged args.
xa_be_wasm_clo_callee(Clo, Argc, TailP, Fx, Mc, Acc) ->
    R = xa_be_wasm_op(Clo, 126, nil, Fx, Mc, Acc),
    Ta = maps:get("ta", Fx, nil),
    A1 = xa_be_wasm_asm(
        al_car(R),
        ltee(Ta),
        i64(7),
        op(131),
        i64(4),
        op(82),
        nil,
        call(al_nth(0, xa_be_wasm_fn_info("rt_err_notfn", Mc))),
        unreach(),
        end_(),
        lget(Ta),
        xa_be_wasm_clo_argv(TailP, Fx),
        i32(Argc),
        xa_be_wasm_load_clo_index(Ta, Fx, Mc)
    ),
    al_cons(A1, al_cdr(R)).

%% Tail calls use a dedicated handoff buffer; ordinary calls retain their counted shadow frame.
xa_be_wasm_clo_argv(TailP, Fx, Acc) ->
    case al_truthy(TailP) of
        true -> xa_be_wasm_addr32("rt_wasm_tail_argv", 0, Acc);
        false -> xa_be_wasm_argv32(Fx, Acc)
    end.

%% Lower call.clo / h.mv.call through the uniform closure signature.
xa_be_wasm_emit_call_clo(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Cargs = al_cdr(Args),
    Ds = xa_air_inst_dsts(Ins),
    Dsk = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
        true -> xa_be_wasm_slot_of(xa_air_v_dst_name(al_car(Ds)), Fx);
        false -> nil
    end,
    Xs = xa_be_wasm_across(Bi, Ii, Fx),
    A0 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
    R1 = xa_be_wasm_stage(Cargs, 0, Fx, Mc, A0),
    R2 = xa_be_wasm_clo_callee(
        al_car(Args),
        xa_list_len(Cargs),
        nil,
        Fx,
        al_cdr(R1),
        xa_be_wasm_slot_pre(Dsk, Fx, al_car(R1))
    ),
    A3 = xa_be_wasm_clear_stage(
        xa_list_len(Cargs),
        Fx,
        xa_obj_wasm_call_indirect(xa_be_wasm_clo_type(), al_car(R2))
    ),
    A4 = case (not (Dsk =:= nil orelse Dsk =:= [])) of
        true -> xa_be_wasm_set_pre(xa_air_v_dst_name(al_car(Ds)), Dsk, 126, Fx, A3);
        false -> xa_be_wasm_recv(Ds, 126, nil, Fx, A3)
    end,
    al_cons(xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, A4), al_cdr(R2)).

%% Lower l.alloc: outlined bump fast path via `__wasm_alloc_hdr` (empty live-set) or `__wasm_try_alloc`, storing hdr.
%% Writes directly to `dn`'s i64 local when non-slot-resident to avoid redundant `tb -> dn` copies.
xa_be_wasm_emit_alloc(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    OpN = al_nth(0, Args),
    OpH = al_nth(1, Args),
    Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Xs = xa_be_wasm_across(Bi, Ii, Fx),
    Ta = maps:get("ta", Fx, nil),
    Tb = maps:get("tb", Fx, nil),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    DirectP = ((Sk =:= nil orelse Sk =:= []) andalso (xa_be_wasm_lvt(Dn, Fx) =:= 126)),
    Dl = case al_truthy(DirectP) of
        true -> maps:get(Dn, maps:get("loc", Fx, nil), nil);
        false -> Tb
    end,
    ImmP = xa_be_wasm_alloc_imm_p(OpN),
    TryInfo = xa_be_wasm_fn_info("__wasm_try_alloc", Mc),
    HdrInfo = xa_be_wasm_fn_info("__wasm_alloc_hdr", Mc),
    SlowIdx = al_nth(0, xa_be_wasm_fn_info("rt_alloc_slow", Mc)),
    case (al_truthy(ImmP) andalso
        (xa_air_v_op_tag(OpH) =:= 'imm-i') andalso
        (not al_truthy(xa_be_wasm_any_local_val_p(Xs, Fx))) andalso
        (not (HdrInfo =:= nil orelse HdrInfo =:= []))) of
        true ->
            Sz = xa_be_wasm_align(xa_air_v_op_arg1(OpN), 8),
            R1 = xa_be_wasm_op(OpH, 126, nil, Fx, Mc, xa_obj_wasm_i64_const(Sz, xa_be_wasm_slot_pre(Sk, Fx, Acc))),
            al_cons(xa_be_wasm_set_pre(Dn, Sk, 126, Fx, xa_obj_wasm_call(al_nth(0, HdrInfo), al_car(R1))), al_cdr(R1));
        false ->
            R0 = case al_truthy(ImmP) of
                true ->
                    Sz_1 = xa_be_wasm_align(xa_air_v_op_arg1(OpN), 8),
                    case (not (TryInfo =:= nil orelse TryInfo =:= [])) of
                        true ->
                            al_cons(xa_be_wasm_asm(
    Acc,
    i64(Sz_1),
    call(al_nth(0, TryInfo)),
    ltee(Dl),
    op(80),
    nil,
    xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx),
    i64(Sz_1),
    call(SlowIdx),
    lset(Dl),
    xa_be_wasm_reload_at(Bi, Ii, Xs, Fx),
    end_(),
    lget(Dl),
    op(167)
), Mc);
                        false ->
                            al_cons(xa_be_wasm_asm(
    Acc,
    gget(xa_be_wasm_g_hp()),
    i64(Sz_1),
    op(124),
    ltee(Ta),
    gget(xa_be_wasm_g_hl()),
    op(88),
    gget(xa_be_wasm_g_gc_stress()),
    op(69),
    op(113),
    nil,
    gget(xa_be_wasm_g_hp()),
    lget(Ta),
    gset(xa_be_wasm_g_hp()),
    else_(),
    xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx),
    i64(Sz_1),
    call(SlowIdx),
    xa_be_wasm_reload_at(Bi, Ii, Xs, Fx),
    end_(),
    ltee(Dl),
    op(167)
), Mc)
                    end;
                false ->
                    A1 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
                    R = xa_be_wasm_op(OpN, 126, nil, Fx, Mc, A1),
                    al_cons(xa_be_wasm_asm(
    xa_be_wasm_reload_at(
        Bi,
        Ii,
        Xs,
        Fx,
        xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_alloc", Mc)), al_car(R))
    ),
    ltee(Dl),
    op(167)
), al_cdr(R))
            end,
            R3 = xa_be_wasm_op(OpH, 126, nil, Fx, al_cdr(R0), al_car(R0)),
            A4 = xa_obj_wasm_mem(55, 3, 0, al_car(R3)),
            al_cons(case al_truthy(DirectP) of
    true -> A4;
    false -> xa_be_wasm_set_from_local(Dn, Dl, Fx, A4)
end, al_cdr(R3))
    end.

%% Lower l.alloc.fill N HDR v: allocate through rt_alloc, store the header, then fill and barrier via rt_wasm_alloc_fill.
xa_be_wasm_emit_alloc_fill(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    OpN = al_nth(0, Args),
    OpH = al_nth(1, Args),
    OpV = al_nth(2, Args),
    Xs = xa_be_wasm_across(Bi, Ii, Fx),
    Tb = maps:get("tb", Fx, nil),
    Vfill = case (xa_air_v_op_tag(OpV) =:= var) of
        true ->
            xa_be_wasm_val_p(xa_air_v_op_arg1(OpV), maps:get("lvtbl", Fx, nil));
        false -> nil
    end,
    Wbs = case ((xa_air_v_op_tag(OpH) =:= 'imm-i') andalso (al_mod(xa_air_v_op_arg1(OpH), 256) == 104)) of
        true -> 16;
        false -> 8
    end,
    A1 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
    R1 = xa_be_wasm_op(OpN, 126, nil, Fx, Mc, A1),
    A2 = begin
        _Th1 = al_car(R1),
        _Th2 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_alloc", Mc)), _Th1),
        _Th3 = xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, _Th2),
        _Th4 = xa_obj_wasm_local_tee(Tb, _Th3),
        xa_obj_wasm_op(167, _Th4)
    end,
    R2 = xa_be_wasm_op(OpH, 126, nil, Fx, al_cdr(R1), A2),
    A3 = xa_obj_wasm_local_get(Tb, xa_obj_wasm_mem(55, 3, 0, al_car(R2))),
    R3 = xa_be_wasm_op(OpN, 126, nil, Fx, al_cdr(R2), A3),
    R4 = xa_be_wasm_op(OpV, 126, Vfill, Fx, al_cdr(R3), al_car(R3)),
    A5 = begin
        _Th1_1 = al_car(R4),
        _Th2_1 = xa_obj_wasm_i64_const(Wbs, _Th1_1),
        _Th3_1 = xa_obj_wasm_i64_const(
            case al_truthy(Vfill) of
                true -> 1;
                false -> 0
            end,
            _Th2_1
        ),
        xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_wasm_alloc_fill", al_cdr(R4))), _Th3_1)
    end,
    al_cons(xa_be_wasm_set_from_local(xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))), Tb, Fx, A5), al_cdr(R4)).

%% Lower h.clo.new: static closure for capture-free functions, else rt_alloc_clo + capture stores with barriers.
xa_be_wasm_emit_clo_new(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Fname = xa_air_v_callee_name(Args),
    Envs = al_cdr(Args),
    Dname = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    case (Envs =:= nil orelse Envs =:= []) of
        true ->
            Clbl = xa_be_a64_clo_lbl(Fname, maps:get("flm", Fx, nil)),
            case (Clbl =:= nil orelse Clbl =:= []) of
                true -> error(("unsupported on wasm32: unknown builtin closure " ++ al_str(Fname)));
                false ->
                    Sk = xa_be_wasm_slot_of(Dname, Fx),
                    al_cons(xa_be_wasm_set_pre(Dname, Sk, 126, Fx, xa_be_wasm_addr64(Clbl, 4, xa_be_wasm_slot_pre(Sk, Fx, Acc))), Mc)
            end;
        false ->
            Nenv = xa_list_len(Envs),
            H = maps:get(Fname, maps:get("flm", Fx, nil), nil),
            Arity = case (H =:= nil orelse H =:= []) of
                true -> 0;
                false -> al_nth(2, H)
            end,
            Tnm = case ((not al_null(xa_be_wasm_fn_info(Fname, Mc))) orelse (H =:= nil orelse H =:= [])) of
                true -> Fname;
                false -> xa_be_wasm_code_lbl_name(al_nth(0, H), Mc)
            end,
            Tfnm = case (Tnm =:= nil orelse Tnm =:= []) of
                true -> Fname;
                false -> Tnm
            end,
            Xs = xa_be_wasm_across(Bi, Ii, Fx),
            Tb = maps:get("tb", Fx, nil),
            A1 = begin
                _Th1 = Acc,
                _Th2 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, _Th1),
                _Th3 = al_cons([tslot, Tfnm], _Th2),
                _Th4 = xa_obj_wasm_i64_const(Arity, _Th3),
                _Th5 = xa_obj_wasm_i64_const(Nenv, _Th4),
                _Th6 = xa_obj_wasm_i64_const(7, _Th5),
                _Th7 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_alloc_clo", Mc)), _Th6),
                _Th8 = xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, _Th7),
                xa_obj_wasm_local_set(Tb, _Th8)
            end,
            R = xa_be_wasm_clo_fill(Envs, 0, Fx, Mc, A1),
            al_cons(xa_be_wasm_set_from_local(Dname, Tb, Fx, al_car(R)), al_cdr(R))
    end.

%% Store closure captures at tagged offset 36+8i through `rt_rem_slot` (which stores and records 2-gen/arena barriers).
xa_be_wasm_clo_fill(Envs, I, Fx, Mc, Acc) ->
    case (Envs =:= nil orelse Envs =:= []) of
        true -> al_cons(Acc, Mc);
        false ->
            Tb = maps:get("tb", Fx, nil),
            Off = al_wrap((36 + al_wrap((8 * I)))),
            A0 = begin
                _Th1 = Acc,
                _Th2 = xa_obj_wasm_local_get(Tb, _Th1),
                _Th3 = xa_obj_wasm_i64_const(Off, _Th2),
                xa_obj_wasm_op(124, _Th3)
            end,
            R = xa_be_wasm_op(al_car(Envs), 126, nil, Fx, Mc, A0),
            A2 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_rem_slot", Mc)), al_car(R)),
            xa_be_wasm_clo_fill(al_cdr(Envs), al_wrap((I + 1)), Fx, al_cdr(R), A2)
    end.

%% Push both operands of a binary op converted to valtype vt.
xa_be_wasm_op2(Args, Vt, Fx, Mc, Acc) ->
    R0 = xa_be_wasm_op(al_nth(0, Args), Vt, nil, Fx, Mc, Acc),
    xa_be_wasm_op(al_nth(1, Args), Vt, nil, Fx, al_cdr(R0), al_car(R0)).

%% Lower a two-operand integer ALU op (delegates to `xa-be-wasm-push-alu` for `& 0xffffffff` and `+/- 0` peepholes).
xa_be_wasm_alu(Ins, Op64, Op32, Fx, Mc, Acc) ->
    Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    R = xa_be_wasm_push_alu(Ins, Op64, Op32, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
    al_cons(xa_be_wasm_set_pre(Dn, Sk, al_nth(2, R), Fx, al_nth(0, R)), al_nth(1, R)).

%% Operand valtype used for an integer compare (i32 when an operand is a b1 value).
xa_be_wasm_cmp_vt(Args, Fx) ->
    A = al_nth(0, Args),
    B = al_nth(1, Args),
    case (((xa_air_v_op_tag(A) =:= var) andalso (xa_be_wasm_lvt(xa_air_v_op_arg1(A), Fx) =:= 127)) orelse
        ((xa_air_v_op_tag(B) =:= var) andalso (xa_be_wasm_lvt(xa_air_v_op_arg1(B), Fx) =:= 127))) of
        true -> 127;
        false -> 126
    end.

%% Lower an integer compare producing b1 (uses `xa-be-wasm-push-cmp` for 1-byte `i64.eqz`/`i32.eqz`).
xa_be_wasm_cmp(Ins, Op64, Op32, Fx, Mc, Acc) ->
    R = xa_be_wasm_push_cmp(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins), nil, Fx, Mc, Acc),
    Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    al_cons(xa_be_wasm_set(Dn, 127, Fx, al_car(R)), al_cdr(R)).

%% Lower l.shl/l.shr/l.sar with the AArch64 kit's narrow-type semantics (pre-extend for right shifts, re-wrap).
xa_be_wasm_shift(Ins, Kind, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    R0 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
    Zm = xa_be_wasm_zmask(Dt),
    A1 = case ((Kind =:= "shr") andalso (not (Zm =:= nil orelse Zm =:= []))) of
        true -> al_cons(131, xa_obj_wasm_i64_const(Zm, al_car(R0)));
        false -> case ((Kind =:= "sar") andalso (not (Zm =:= nil orelse Zm =:= []))) of
            true -> xa_be_wasm_wrap(Dt, al_car(R0));
            false -> al_car(R0)
        end
    end,
    R1 = xa_be_wasm_op(al_nth(1, Args), 126, nil, Fx, al_cdr(R0), A1),
    Opc = case (Kind =:= "shl") of
        true -> 134;
        false -> case (Kind =:= "shr") of
            true -> 136;
            false -> 135
        end
    end,
    al_cons(xa_be_wasm_set_pre(Dn, Sk, 126, Fx, xa_be_wasm_wrap(Dt, al_cons(Opc, al_car(R1)))), al_cdr(R1)).

%% Lower l.mul.ovf through fast constant-range, power-of-two, and squaring overflow paths.
xa_be_wasm_mul_ovf(Ins, Fx, Mc, Acc) ->
    xa_be_wasm_mul_ovf_fast(Ins, Fx, Mc, Acc).

%% Lower overflow-checked and carry ops producing (result, flag) via constant-RHS and zero-temp fast paths.
xa_be_wasm_ovf(Ins, Kind, Fx, Mc, Acc) ->
    xa_be_wasm_ovf_fast(Ins, Kind, Fx, Mc, Acc).

%% Lower l.sdiv/l.udiv/l.srem/l.urem via compact constant-divisor fast path or outlined stubs.
xa_be_wasm_divrem(Ins, Kind, Fx, Mc, Acc) ->
    xa_be_wasm_divrem_diet(Ins, Kind, Fx, Mc, Acc).

%% Inline fallback for l.sdiv/l.udiv/l.srem/l.urem when outlined stubs are absent (unit fixtures).
xa_be_wasm_divrem_fallback(Ins, Kind, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    Zm = xa_be_wasm_zmask(Dt),
    Unsigned = ((Kind =:= "udiv") orelse (Kind =:= "urem")),
    Ta = maps:get("ta", Fx, nil),
    Tb = maps:get("tb", Fx, nil),
    R0 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, Mc, Acc),
    A0 = xa_obj_wasm_local_set(Ta, xa_be_wasm_divrem_norm(Unsigned, Dt, Zm, al_car(R0))),
    R1 = xa_be_wasm_op(al_nth(1, Args), 126, nil, Fx, al_cdr(R0), A0),
    A1 = xa_obj_wasm_local_set(Tb, xa_be_wasm_divrem_norm(Unsigned, Dt, Zm, al_car(R1))),
    A2 = xa_be_wasm_asm(
        A1,
        lget(Tb),
        op(80),
        nil,
        call(al_nth(0, xa_be_wasm_fn_info("rt_div_zero", Mc))),
        unreach(),
        end_()
    ),
    A3 = xa_be_wasm_str_case(
        Kind,
        ("udiv")(xa_be_wasm_asm(A2, lget(Ta), lget(Tb), op(128))),
        ("urem")(xa_be_wasm_asm(A2, lget(Ta), lget(Tb), op(130))),
        else_(
            xa_be_wasm_asm(
                A2,
                lget(Tb),
                i64(-1),
                op(81),
                nil,
                i64(0),
                lget(Ta),
                op(125),
                xa_be_wasm_sdiv_m1_fix(Kind),
                else_(),
                lget(Ta),
                lget(Tb),
                op(
                    case (Kind =:= "sdiv") of
                        true -> 127;
                        false -> 129
                    end
                ),
                end_()
            )
        )
    ),
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 126, Fx, xa_be_wasm_wrap(Dt, A3)), al_cdr(R1)).

%% For srem by -1 the result is 0: replace the negation result with 0 (sdiv keeps 0 - a, wrapping MIN).
xa_be_wasm_sdiv_m1_fix(Kind, Acc) ->
    case (Kind =:= "srem") of
        true -> xa_obj_wasm_i64_const(0, xa_obj_wasm_drop(Acc));
        false -> Acc
    end.

%% Lower a float binary op on f64 or f32 by destination type.
xa_be_wasm_fbin(Ins, O64, O32, Fx, Mc, Acc) ->
    D = al_car(xa_air_inst_dsts(Ins)),
    F32p = (xa_be_wasm_tyname(xa_air_v_dst_type(D)) =:= "f32"),
    Vt = case al_truthy(F32p) of
        true -> 125;
        false -> 124
    end,
    R = xa_be_wasm_op2(xa_air_inst_args(Ins), Vt, Fx, Mc, Acc),
    al_cons(xa_be_wasm_set(
    xa_air_v_dst_name(D),
    Vt,
    Fx,
    al_cons(case al_truthy(F32p) of
        true -> O32;
        false -> O64
    end, al_car(R))
), al_cdr(R)).

%% Lower l.fmin / l.fmax (exact `(a < b) ? a : b` / `(a > b) ? a : b`) as `select a b (f64.lt|f64.gt a b)`: the
%% ordered compare is false on NaN, so NaN and equal (signed-zero) operands pick `b` as on x86-64 and AArch64 (never
%% the NaN-propagating, zero-ordering `f64.min` / `f64.max`).
xa_be_wasm_fminmax(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Tf = maps:get("tf", Fx, nil),
    Tf2 = maps:get("tf2", Fx, nil),
    R0 = xa_be_wasm_op(al_nth(0, Args), 124, nil, Fx, Mc, Acc),
    A0 = xa_obj_wasm_local_set(Tf, al_car(R0)),
    R1 = xa_be_wasm_op(al_nth(1, Args), 124, nil, Fx, al_cdr(R0), A0),
    A1 = xa_obj_wasm_local_set(Tf2, al_car(R1)),
    Ab = xa_obj_wasm_local_get(Tf2, xa_obj_wasm_local_get(Tf, A1)),
    Cmp = al_cons(case (al_str(xa_air_inst_op(Ins)) =:= "l.fmin") of
    true -> 99;
    false -> 100
end, xa_obj_wasm_local_get(Tf2, xa_obj_wasm_local_get(Tf, Ab))),
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 124, Fx, xa_obj_wasm_select(Cmp)), al_cdr(R1)).

%% Lower l.fcmp (pred a b) producing b1 (delegates to stack-direct `xa-be-wasm-fcmp-diet`).
xa_be_wasm_fcmp(Ins, Fx, Mc, Acc) ->
    xa_be_wasm_fcmp_diet(Ins, Fx, Mc, Acc).

%% AIR type name of an operand (vars from the value table, immediates by tag).
xa_be_wasm_opty(Op, Fx) ->
    case (xa_air_v_op_tag(Op) =:= var) of
        true -> xa_be_wasm_vty(xa_air_v_op_arg1(Op), maps:get("valtbl", Fx, nil));
        false -> xa_be_wasm_tyname(xa_air_v_op_type(Op, nil))
    end.

%% Lower a plain move-like op (val.bits, ptr<->i64, refine, fix.word with tag0) into the destination.
xa_be_wasm_move(Ins, Fx, Mc, Acc) ->
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    Vt = xa_be_wasm_lvt(Dn, Fx),
    R = xa_be_wasm_op(al_car(xa_air_inst_args(Ins)), Vt, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
    al_cons(xa_be_wasm_set_pre(Dn, Sk, Vt, Fx, al_car(R)), al_cdr(R)).

%% Name of the specialized 1-arg 64-bit load helper for constant offset `k`, or nil.
xa_be_wasm_ld64_off_stub(K) ->
    case (K == 0) of
        true -> "__wasm_ld64";
        false -> case (K == -5) of
            true -> "__wasm_ld64_m5";
            false -> case (K == 3) of
                true -> "__wasm_ld64_3";
                false -> case (K == 6) of
                    true -> "__wasm_ld64_6";
                    false -> case (K == 7) of
                        true -> "__wasm_ld64_7";
                        false -> case (K == 8) of
                            true -> "__wasm_ld64_8";
                            false -> case (K == 11) of
                                true -> "__wasm_ld64_11";
                                false -> case (K == 14) of
                                    true -> "__wasm_ld64_14";
                                    false -> case (K == 15) of
                                        true -> "__wasm_ld64_15";
                                        false -> case (K == 16) of
                                            true -> "__wasm_ld64_16";
                                            false -> case (K == 19) of
                                                true -> "__wasm_ld64_19";
                                                false -> case (K == 24) of
                                                    true -> "__wasm_ld64_24";
                                                    false -> case (K == 27) of
                                                        true -> "__wasm_ld64_27";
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

%% Name of the specialized 2-arg 64-bit store helper for constant offset `k`, or nil.
xa_be_wasm_st64_off_stub(K) ->
    case (K == 0) of
        true -> "__wasm_st64";
        false -> case (K == 8) of
            true -> "__wasm_st64_8";
            false -> case (K == 16) of
                true -> "__wasm_st64_16";
                false -> case (K == 24) of
                    true -> "__wasm_st64_24";
                    false -> case (K == 32) of
                        true -> "__wasm_st64_32";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Lower l.load family: (type T) base off. Outlines 64-bit and i8 loads to low-index helpers.
xa_be_wasm_emit_load(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    A0 = xa_be_wasm_slot_pre(Sk, Fx, Acc),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_tyname(xa_air_v_dst_type(D));
        false -> Ty
    end,
    Off = case al_pairp(al_cdr(Rest)) of
        true -> al_nth(1, Rest);
        false -> ['imm-i', 0]
    end,
    LdInfo = xa_be_wasm_fn_info("__wasm_ld64_o", Mc),
    Ld8Info = xa_be_wasm_fn_info("__wasm_ld8_o", Mc),
    ChkP = (not al_null(xa_be_wasm_fn_info("__wasm_chk8", Mc))),
    case ((not (LdInfo =:= nil orelse LdInfo =:= [])) andalso
        (xa_be_wasm_mem_vt(Mty) =:= 126) andalso
        (xa_be_wasm_mem_width(Mty) =:= 8)) of
        true -> Spec = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
            true -> xa_be_wasm_ld64_off_stub(xa_air_v_op_arg1(Off));
            false -> nil
        end,
        R0 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, A0),
        case (not (Spec =:= nil orelse Spec =:= [])) of
            true -> al_cons(xa_be_wasm_set_pre(Dn, Sk, 126, Fx, xa_obj_wasm_call(xa_be_wasm_fidx(Spec, al_cdr(R0)), al_car(R0))), al_cdr(R0));
            false ->
                R1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0), al_car(R0)),
                al_cons(xa_be_wasm_set_pre(Dn, Sk, 126, Fx, xa_obj_wasm_call(al_nth(0, LdInfo), al_car(R1))), al_cdr(R1))
        end;
        false -> case ((not (Ld8Info =:= nil orelse Ld8Info =:= [])) andalso (Mty =:= "i8")) of
            true -> R0_1 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, A0),
            case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                true ->
                    al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    126,
    Fx,
    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld8", al_cdr(R0_1)), al_car(R0_1))
), al_cdr(R0_1));
                false ->
                    R1_1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
                    al_cons(xa_be_wasm_set_pre(Dn, Sk, 126, Fx, xa_obj_wasm_call(al_nth(0, Ld8Info), al_car(R1_1))), al_cdr(R1_1))
            end;
            false -> case ((not al_null(xa_be_wasm_fn_info("__wasm_ld32_o", Mc))) andalso (Mty =:= "i32")) of
                true -> R0_2 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, A0),
                case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                    true ->
                        al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    126,
    Fx,
    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32", al_cdr(R0_2)), al_car(R0_2))
), al_cdr(R0_2));
                    false ->
                        R1_2 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_2), al_car(R0_2)),
                        al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    126,
    Fx,
    xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_ld32_o", al_cdr(R1_2)), al_car(R1_2))
), al_cdr(R1_2))
                end;
                false -> case al_truthy(ChkP) of
                    true -> R = xa_be_wasm_addr(al_nth(0, Rest), Off, xa_be_wasm_mem_width(Mty), Fx, Mc, A0),
                    al_cons(xa_be_wasm_set_pre(Dn, Sk, xa_be_wasm_mem_vt(Mty), Fx, xa_be_wasm_load_ty(Mty, al_car(R))), al_cdr(R));
                    false -> R_1 = xa_be_wasm_addr_b(al_nth(0, Rest), Off, xa_be_wasm_mem_width(Mty), Fx, Mc, A0),
                    al_cons(xa_be_wasm_set_pre(
    Dn,
    Sk,
    xa_be_wasm_mem_vt(Mty),
    Fx,
    xa_be_wasm_load_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R_1))
), al_cdr(R_1))
                end
            end
        end
    end.

%% Lower l.store family: (type T) base off val. Outlines 64-bit and i8 stores to low-index helpers.
xa_be_wasm_emit_store(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rest = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    Off = al_nth(1, Rest),
    Vop = al_nth(2, Rest),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_opty(Vop, Fx);
        false -> Ty
    end,
    StInfo = xa_be_wasm_fn_info("__wasm_st64_o", Mc),
    St8Info = xa_be_wasm_fn_info("__wasm_st8_o", Mc),
    ChkP = (not al_null(xa_be_wasm_fn_info("__wasm_chk8", Mc))),
    case ((not (StInfo =:= nil orelse StInfo =:= [])) andalso
        (xa_be_wasm_mem_vt(Mty) =:= 126) andalso
        (xa_be_wasm_mem_width(Mty) =:= 8)) of
        true -> Spec = case (xa_air_v_op_tag(Off) =:= 'imm-i') of
            true -> xa_be_wasm_st64_off_stub(xa_air_v_op_arg1(Off));
            false -> nil
        end,
        R0 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, Acc),
        case (not (Spec =:= nil orelse Spec =:= [])) of
            true ->
                R1 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R0), al_car(R0)),
                al_cons(xa_obj_wasm_call(xa_be_wasm_fidx(Spec, al_cdr(R1)), al_car(R1)), al_cdr(R1));
            false ->
                R1_1 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0), al_car(R0)),
                R2 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R1_1), al_car(R1_1)),
                al_cons(xa_obj_wasm_call(al_nth(0, StInfo), al_car(R2)), al_cdr(R2))
        end;
        false -> case ((not (St8Info =:= nil orelse St8Info =:= [])) andalso (Mty =:= "i8")) of
            true -> R0_1 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, Acc),
            case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                true ->
                    R1_2 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
                    al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st8", al_cdr(R1_2)), al_car(R1_2)), al_cdr(R1_2));
                false ->
                    R1_3 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_1), al_car(R0_1)),
                    R2_1 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R1_3), al_car(R1_3)),
                    al_cons(xa_obj_wasm_call(al_nth(0, St8Info), al_car(R2_1)), al_cdr(R2_1))
            end;
            false -> case ((not al_null(xa_be_wasm_fn_info("__wasm_st32_o", Mc))) andalso (Mty =:= "i32")) of
                true -> R0_2 = xa_be_wasm_op(al_nth(0, Rest), 126, nil, Fx, Mc, Acc),
                case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
                    true ->
                        R1_4 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R0_2), al_car(R0_2)),
                        al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32", al_cdr(R1_4)), al_car(R1_4)), al_cdr(R1_4));
                    false ->
                        R1_5 = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0_2), al_car(R0_2)),
                        R2_2 = xa_be_wasm_op(Vop, 126, nil, Fx, al_cdr(R1_5), al_car(R1_5)),
                        al_cons(xa_obj_wasm_call(xa_be_wasm_fidx("__wasm_st32_o", al_cdr(R2_2)), al_car(R2_2)), al_cdr(R2_2))
                end;
                false -> case al_truthy(ChkP) of
                    true -> R0_3 = xa_be_wasm_addr(al_nth(0, Rest), Off, xa_be_wasm_mem_width(Mty), Fx, Mc, Acc),
                    R1_6 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_3), al_car(R0_3)),
                    al_cons(xa_be_wasm_store_ty(Mty, al_car(R1_6)), al_cdr(R1_6));
                    false -> R0_4 = xa_be_wasm_addr_b(al_nth(0, Rest), Off, xa_be_wasm_mem_width(Mty), Fx, Mc, Acc),
                    R1_7 = xa_be_wasm_op(Vop, xa_be_wasm_mem_vt(Mty), nil, Fx, al_cdr(R0_4), al_car(R0_4)),
                    al_cons(xa_be_wasm_store_ty_o(Mty, xa_be_wasm_moff(Off), al_car(R1_7)), al_cdr(R1_7))
                end
            end
        end
    end.

%% Lower l.loadx: (type T) base idx scale off (delegates to outlined `x8`/`x4` stubs when available).
xa_be_wasm_emit_loadx(Ins, Fx, Mc, Acc) ->
    xa_be_wasm_emit_loadx_diet(Ins, Fx, Mc, Acc).

%% Lower l.storex: (type T) base idx scale off val (delegates to outlined `x8`/`x4` stubs when available).
xa_be_wasm_emit_storex(Ins, Fx, Mc, Acc) ->
    xa_be_wasm_emit_storex_diet(Ins, Fx, Mc, Acc).

%% Lower l.store.wb obj off v: single `rt_rem_slot` call (performs the store and records 2-gen/arena barriers).
xa_be_wasm_emit_store_wb(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Obj = al_nth(0, Args),
    Off = al_nth(1, Args),
    V = al_nth(2, Args),
    R0 = xa_be_wasm_op(Obj, 126, nil, Fx, Mc, Acc),
    R1 = case ((xa_air_v_op_tag(Off) =:= 'imm-i') andalso (xa_air_v_op_arg1(Off) == 0)) of
        true -> R0;
        false ->
            Ro = xa_be_wasm_op(Off, 126, nil, Fx, al_cdr(R0), al_car(R0)),
            al_cons(al_cons(124, al_car(Ro)), al_cdr(Ro))
    end,
    R2 = xa_be_wasm_op(V, 126, nil, Fx, al_cdr(R1), al_car(R1)),
    al_cons(xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_rem_slot", al_cdr(R2))), al_car(R2)), al_cdr(R2)).

%% Push the i32 address of a TC slot (+ optional index*8, bounds-checked when dynamic).
xa_be_wasm_tc_addr(Sname, Idx, Fx, Mc, Acc) ->
    Sinfo = xa_air_tc_slot_info(Sname),
    _ = case (Sinfo =:= nil orelse Sinfo =:= []) of
        true -> error(("unsupported on wasm32: unknown TC slot " ++ al_str(Sname)));
        false -> true
    end,
    Off = (xa_be_wasm_tc_base() + al_nth(0, Sinfo)),
    case (Idx =:= nil orelse Idx =:= []) of
        true -> al_cons(xa_obj_wasm_i32_const(Off, Acc), Mc);
        false -> case (xa_air_v_op_tag(Idx) =:= 'imm-i') of
            true -> al_cons(xa_obj_wasm_i32_const((Off + (8 * xa_air_v_op_arg1(Idx))), Acc), Mc);
            false -> R = xa_be_wasm_op(Idx, 126, nil, Fx, Mc, xa_obj_wasm_i64_const(Off, Acc)),
            al_cons(xa_be_wasm_chk_addr(8, Fx, al_cdr(R), [124 | al_cons(134, xa_obj_wasm_i64_const(3, al_car(R)))]), al_cdr(R))
        end
    end.

%% Lower l.tc.load: [(type T)] slot [idx] (folds fixed `base` = 4096 and Wasm32 `sandbox` = 0).
xa_be_wasm_emit_tc_load(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rem = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Sn = xa_air_v_tc_slot_name(al_car(Rem)),
    HasIdx = al_pairp(al_cdr(Rem)),
    Mty = case al_truthy(xa_air_v_float_type_p(xa_air_v_dst_type(D))) of
        true -> "f64";
        false -> "i64"
    end,
    case ((not al_truthy(HasIdx)) andalso (Sn =:= "base")) of
        true -> al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 126, Fx, xa_obj_wasm_i64_const(xa_be_wasm_tc_base(), Acc)), Mc);
        false -> case ((not al_truthy(HasIdx)) andalso (Sn =:= "sandbox")) of
            true -> al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 126, Fx, xa_obj_wasm_i64_const(0, Acc)), Mc);
            false -> R = xa_be_wasm_tc_addr(
                Sn,
                case al_truthy(HasIdx) of
                    true -> al_nth(1, Rem);
                    false -> nil
                end,
                Fx,
                Mc,
                Acc
            ),
            al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), xa_be_wasm_mem_vt(Mty), Fx, xa_be_wasm_load_ty(Mty, al_car(R))), al_cdr(R))
        end
    end.

%% Lower l.tc.store: [(type T)] slot [idx] value.
xa_be_wasm_emit_tc_store(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rem = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    N = xa_list_len(Rem),
    Mty0 = case (Ty =:= nil orelse Ty =:= []) of
        true -> "i64";
        false -> Ty
    end,
    Mty = case (Mty0 =:= "f64") of
        true -> "f64";
        false -> "i64"
    end,
    R0 = xa_be_wasm_tc_addr(
        xa_air_v_tc_slot_name(al_car(Rem)),
        case (N =:= 3) of
            true -> al_nth(1, Rem);
            false -> nil
        end,
        Fx,
        Mc,
        Acc
    ),
    R1 = xa_be_wasm_op(
        al_nth(al_wrap((N - 1)), Rem),
        xa_be_wasm_mem_vt(Mty),
        nil,
        Fx,
        al_cdr(R0),
        al_car(R0)
    ),
    al_cons(xa_be_wasm_store_ty(Mty, al_car(R1)), al_cdr(R1)).

%% Lower l.memcpy dst src n / l.memset dst byte n: calls outlined `__wasm_memcpy`/`__wasm_memset` when present.
xa_be_wasm_emit_mem_bulk(Ins, CopyP, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Sinfo = xa_be_wasm_fn_info(
        case al_truthy(CopyP) of
            true -> "__wasm_memcpy";
            false -> "__wasm_memset"
        end,
        Mc
    ),
    case (not (Sinfo =:= nil orelse Sinfo =:= [])) of
        true ->
            R0 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, Mc, Acc),
            R1 = xa_be_wasm_op(
                al_nth(1, Args),
                case al_truthy(CopyP) of
                    true -> 126;
                    false -> 127
                end,
                nil,
                Fx,
                al_cdr(R0),
                al_car(R0)
            ),
            R2 = xa_be_wasm_op(al_nth(2, Args), 126, nil, Fx, al_cdr(R1), al_car(R1)),
            al_cons(xa_obj_wasm_call(al_nth(0, Sinfo), al_car(R2)), al_cdr(R2));
        false ->
            Tc = maps:get("tc", Fx, nil),
            R0_1 = xa_be_wasm_op(al_nth(2, Args), 126, nil, Fx, Mc, Acc),
            A0 = xa_be_wasm_asm(
                al_car(R0_1),
                ltee(Tc),
                i64(0),
                op(85),
                nil,
                lget(Tc),
                gget(xa_be_wasm_g_memlim()),
                op(86),
                xa_be_wasm_oob_br()
            ),
            R1_1 = xa_be_wasm_op(al_nth(0, Args), 126, nil, Fx, al_cdr(R0_1), A0),
            A1 = xa_be_wasm_chk_range(
                Tc,
                Fx,
                al_cdr(R1_1),
                xa_be_wasm_chk_addr(
                    1,
                    Fx,
                    al_cdr(R1_1),
                    xa_obj_wasm_local_tee(maps:get("ta", Fx, nil), al_car(R1_1))
                )
            ),
            R2_1 = case al_truthy(CopyP) of
                true ->
                    R = xa_be_wasm_op(al_nth(1, Args), 126, nil, Fx, al_cdr(R1_1), A1),
                    al_cons(xa_be_wasm_chk_range(
    Tc,
    Fx,
    al_cdr(R),
    xa_be_wasm_chk_addr(1, Fx, al_cdr(R), xa_obj_wasm_local_tee(maps:get("ta", Fx, nil), al_car(R)))
), al_cdr(R));
                false -> xa_be_wasm_op(al_nth(1, Args), 127, nil, Fx, al_cdr(R1_1), A1)
            end,
            A3 = xa_be_wasm_asm(al_car(R2_1), lget(Tc), op(167)),
            A4 = case al_truthy(CopyP) of
                true -> xa_obj_wasm_memory_copy(A3);
                false -> xa_obj_wasm_memory_fill(A3)
            end,
            al_cons(xa_obj_wasm_end(A4), al_cdr(R2_1))
    end.

%% Lower l.cas / l.xadd / l.xchg as plain read-modify-write (wasm32 modules are single-threaded).
xa_be_wasm_emit_atomic(Ins, Kind, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Rem = case (Ty =:= nil orelse Ty =:= []) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    Dsts = xa_air_inst_dsts(Ins),
    Mty = case (Ty =:= nil orelse Ty =:= []) of
        true -> xa_be_wasm_tyname(xa_air_v_dst_type(al_car(Dsts)));
        false -> Ty
    end,
    Mvt = xa_be_wasm_mem_vt(Mty),
    Ta = maps:get("ta", Fx, nil),
    Ti = maps:get("ti", Fx, nil),
    Tb = maps:get("tb", Fx, nil),
    R0 = xa_be_wasm_addr(al_nth(0, Rem), al_nth(1, Rem), xa_be_wasm_mem_width(Mty), Fx, Mc, Acc),
    A0 = xa_obj_wasm_local_set(Ti, al_car(R0)),
    OldA = xa_be_wasm_load_ty(Mty, xa_obj_wasm_local_get(Ti, A0)),
    A1 = xa_obj_wasm_local_set(Tb, xa_be_wasm_conv(Mvt, 126, OldA)),
    case (Kind =:= "cas") of
        true -> R1 = xa_be_wasm_op(al_nth(2, Rem), 126, nil, Fx, al_cdr(R0), xa_obj_wasm_local_get(Tb, A1)),
        A2 = begin
            _Th1 = xa_be_wasm_wrap(Mty, al_car(R1)),
            _Th2 = xa_obj_wasm_op(81, _Th1),
            _Th3 = xa_obj_wasm_local_tee(maps:get("ti2", Fx, nil), _Th2),
            _Th4 = xa_obj_wasm_if(64, _Th3),
            xa_obj_wasm_local_get(Ti, _Th4)
        end,
        R2 = xa_be_wasm_op(al_nth(3, Rem), Mvt, nil, Fx, al_cdr(R1), A2),
        A3 = begin
            _Th1_1 = al_car(R2),
            _Th2_1 = xa_be_wasm_store_ty(Mty, _Th1_1),
            xa_obj_wasm_end(_Th2_1)
        end,
        A4 = case (is_list(Dsts) andalso Dsts =/= []) of
            true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, xa_obj_wasm_local_get(Tb, A3));
            false -> A3
        end,
        A5 = case (xa_list_len(Dsts) >= 2) of
            true ->
                xa_be_wasm_set(
                    xa_air_v_dst_name(al_nth(1, Dsts)),
                    127,
                    Fx,
                    xa_obj_wasm_local_get(maps:get("ti2", Fx, nil), A4)
                );
            false -> A4
        end,
        al_cons(A5, al_cdr(R2));
        false -> A2_1 = xa_obj_wasm_local_get(Ti, A1),
        R1_1 = xa_be_wasm_op(
            al_nth(2, Rem),
            126,
            nil,
            Fx,
            al_cdr(R0),
            case (Kind =:= "xadd") of
                true -> xa_obj_wasm_local_get(Tb, A2_1);
                false -> A2_1
            end
        ),
        A3_1 = case (Kind =:= "xadd") of
            true -> al_cons(124, al_car(R1_1));
            false -> al_car(R1_1)
        end,
        A4_1 = xa_be_wasm_store_ty(Mty, xa_be_wasm_conv(126, Mvt, A3_1)),
        A5_1 = case (is_list(Dsts) andalso Dsts =/= []) of
            true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, xa_obj_wasm_local_get(Tb, A4_1));
            false -> A4_1
        end,
        al_cons(A5_1, al_cdr(R1_1))
    end.

%% Syscall names emulated by `rt_wasm_sys_<name>` routines.
xa_be_wasm_sys_routine_p(Nm) ->
    ((Nm =:= "mmap") orelse
        (Nm =:= "munmap") orelse
        (Nm =:= "write") orelse
        (Nm =:= "read") orelse
        (Nm =:= "exit_group") orelse
        (Nm =:= "exit") orelse
        (Nm =:= "clock_gettime")).

%% Model the few portable runtime probes with defined single-instance behavior.
xa_be_wasm_sys_const(Nm) ->
    xa_be_wasm_str_case(
        Nm,
        (("futex")("sched_yield", "nanosleep", "madvise", "mprotect", "rt_sigaction", "rt_sigprocmask", "sigaltstack", "close", "fsync", "membarrier", "set_robust_list", "munlock", "mlock", "getuid", "geteuid", "getgid", "getegid"))(0),
        (("getpid")("gettid", "getppid"))(1),
        else_(nil)
    ).

%% Format a user-facing diagnostic for an unsupported syscall on wasm32.
xa_be_wasm_unsup_sys_msg(Nm, Wasi) ->
    case ((Nm =:= "openat") orelse
        (Nm =:= "open") orelse
        (Nm =:= "statx") orelse
        (Nm =:= "newfstatat") orelse
        (Nm =:= "fstat") orelse
        (Nm =:= "stat") orelse
        (Nm =:= "lstat") orelse
        (Nm =:= "unlinkat") orelse
        (Nm =:= "unlink") orelse
        (Nm =:= "mkdirat") orelse
        (Nm =:= "mkdir") orelse
        (Nm =:= "renameat") orelse
        (Nm =:= "rename") orelse
        (Nm =:= "getdents64") orelse
        (Nm =:= "readlinkat") orelse
        (Nm =:= "getcwd") orelse
        (Nm =:= "ftruncate") orelse
        (Nm =:= "fallocate") orelse
        (Nm =:= "lseek")) of
        true ->
            ("unsupported on " ++ case al_truthy(Wasi) of
    true -> "wasm32-wasi";
    false -> "wasm32"
end ++ ": filesystem access (" ++ case (Nm =:= "openat") of
    true -> "open";
    false -> case (Nm =:= "statx") of
        true -> "stat";
        false -> Nm
    end
end ++ ")");
        false -> ("unsupported on wasm32: syscall " ++ Nm)
    end.

%% Lower a supported syscall to emulation or a documented probe result.
xa_be_wasm_emit_sys(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Nm = string:lowercase(al_str(xa_air_v_op_arg1(al_car(Args)))),
    Dsts = xa_air_inst_dsts(Ins),
    Rnm = ("rt_wasm_sys_" ++ Nm),
    case (al_truthy(xa_be_wasm_sys_routine_p(Nm)) andalso (not al_null(xa_be_wasm_fn_info(Rnm, Mc)))) of
        true ->
            Info = xa_be_wasm_fn_info(Rnm, Mc),
            Np = xa_list_len(al_nth(1, Info)),
            Cargs = xa_be_wasm_take_pad(al_cdr(Args), Np, nil),
            R = xa_be_wasm_ops(Cargs, xa_be_wasm_info_pvts(Info), Fx, Mc, Acc),
            A1 = xa_obj_wasm_call(al_nth(0, Info), al_car(R)),
            al_cons(case (is_list(Dsts) andalso Dsts =/= []) of
    true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, A1);
    false -> xa_obj_wasm_drop(A1)
end, al_cdr(R));
        false ->
            V = xa_be_wasm_sys_const(Nm),
            case (V =:= nil orelse V =:= []) of
                true -> error(xa_be_wasm_unsup_sys_msg(Nm, maps:get("wasi", Mc, nil)));
                false ->
                    al_cons(case (is_list(Dsts) andalso Dsts =/= []) of
    true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, xa_obj_wasm_i64_const(V, Acc));
    false -> Acc
end, Mc)
            end
    end.

%% Take exactly n operands, padding with (imm-i 0).
xa_be_wasm_take_pad(Xs, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> xa_be_wasm_take_pad(nil, al_wrap((N - 1)), al_cons(['imm-i', 0], Acc));
            false -> xa_be_wasm_take_pad(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
        end
    end.

%% Store nil into every shadow slot not holding a value live across safepoint (bi, ii) (arena-exit scrub).
xa_be_wasm_scrub(Live, Fx, Acc) ->
    xa_be_wasm_scrub_loop(
        0,
        maps:get("N", Fx, nil),
        xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(Live, Fx, nil), #{}),
        Fx,
        Acc
    ).

%% Map live names to their slot indices.
xa_be_wasm_slot_ids(Names, Fx, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_slot_ids(
                al_cdr(Names),
                Fx,
                al_cons(maps:get(al_car(Names), maps:get("slots", Fx, nil), nil), Acc)
            )
    end.

%% Scrub loop over slot indices.
xa_be_wasm_scrub_loop(K, N, Keep, Fx, Acc) ->
    case (K >= N) of
        true -> Acc;
        false ->
            xa_be_wasm_scrub_loop(
                al_wrap((K + 1)),
                N,
                Keep,
                Fx,
                case (not al_null(maps:get(K, Keep, nil))) of
                    true -> Acc;
                    false ->
                        _Th1 = Acc,
                        _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
                        _Th3 = xa_obj_wasm_i64_const(7, _Th2),
                        xa_obj_wasm_mem(55, 3, al_wrap((8 * K)), _Th3)
                end
            )
    end.

%% Lower h.arena.exit: scrub dead slots, then rt_arena_exit (one value) or rt_arena_exit_mv (staged values).
xa_be_wasm_emit_arena_exit(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    Xs = xa_be_wasm_across(Bi, Ii, Fx),
    A0 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
    case (xa_list_len(Dsts) =< 1) of
        true ->
            R = case (is_list(Args) andalso Args =/= []) of
                true -> xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, A0);
                false -> al_cons(xa_obj_wasm_i64_const(7, A0), Mc)
            end,
            A1 = begin
                _Th1 = al_car(R),
                _Th2 = xa_obj_wasm_local_set(maps:get("ta", Fx, nil), _Th1),
                _Th3 = xa_be_wasm_scrub(Xs, Fx, _Th2),
                _Th4 = xa_obj_wasm_local_get(maps:get("ta", Fx, nil), _Th3),
                xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_arena_exit", Mc)), _Th4)
            end,
            A2 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, A1);
                false -> xa_obj_wasm_drop(A1)
            end,
            al_cons(xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, A2), al_cdr(R));
        false ->
            R_1 = xa_be_wasm_stage(Args, 0, Fx, Mc, A0),
            Keep = xa_be_wasm_scrub_keep_stage(Xs, xa_list_len(Args), Fx),
            A1_1 = begin
                _Th1_1 = al_car(R_1),
                _Th2_1 = xa_be_wasm_scrub_loop(0, maps:get("N", Fx, nil), Keep, Fx, _Th1_1),
                xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_arena_exit_mv", Mc)), _Th2_1)
            end,
            A2_1 = xa_be_wasm_clear_stage(xa_list_len(Args), Fx, xa_be_wasm_unstage(Dsts, 0, Fx, A1_1)),
            al_cons(xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, A2_1), al_cdr(R_1))
    end.

%% Keep-set for multi-value arena exit: live slots plus the staged result slots.
xa_be_wasm_scrub_keep_stage(Live, N, Fx) ->
    xa_be_wasm_keep_range(
        maps:get("K", Fx, nil),
        N,
        xa_be_wasm_set_add_list(xa_be_wasm_slot_ids(Live, Fx, nil), #{})
    ).

%% Add slot indices base..base+n-1 to a keep set.
xa_be_wasm_keep_range(Base, N, M) ->
    case (N =< 0) of
        true -> M;
        false -> xa_be_wasm_keep_range(al_wrap((Base + 1)), al_wrap((N - 1)), al_put(M, Base, true))
    end.

%% Move staged stage-slot values back into destinations.
xa_be_wasm_unstage(Dsts, J, Fx, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> Acc;
        false ->
            xa_be_wasm_unstage(
                al_cdr(Dsts),
                al_wrap((J + 1)),
                Fx,
                xa_be_wasm_set(
                    xa_air_v_dst_name(al_car(Dsts)),
                    126,
                    Fx,
                    begin
                        _Th1 = Acc,
                        _Th2 = xa_obj_wasm_local_get(maps:get("tsb", Fx, nil), _Th1),
                        xa_obj_wasm_mem(41, 3, al_wrap((8 * al_wrap((maps:get("K", Fx, nil) + J)))), _Th2)
                    end
                )
            )
    end.

%% Lower conversion/bit ops with a single operand.
xa_be_wasm_emit_unary(Ins, Op, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Ty = xa_be_wasm_imm_type(Args),
    Src = case (Ty =:= nil orelse Ty =:= []) of
        true -> al_car(Args);
        false -> al_nth(1, Args)
    end,
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Dt = xa_be_wasm_tyname(xa_air_v_dst_type(D)),
    Sty = xa_be_wasm_opty(Src, Fx),
    xa_be_wasm_str_case(
        Op,
        ("l.zext")(case (Sty =:= "b1") of
            true ->
                R = xa_be_wasm_op(Src, 127, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(Dn, 126, Fx, al_cons(173, al_car(R))), al_cdr(R));
            false ->
                R_1 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                Zm = xa_be_wasm_zmask(Sty),
                al_cons(xa_be_wasm_set(
            Dn,
            126,
            Fx,
            case (Zm =:= nil orelse Zm =:= []) of
                true -> al_car(R_1);
                false -> case (Zm == 4294967295) of
                    true -> [173 | al_cons(167, al_car(R_1))];
                    false -> al_cons(131, xa_obj_wasm_i64_const(Zm, al_car(R_1)))
                end
            end
        ), al_cdr(R_1))
        end),
        ("l.sext")(case (Sty =:= "b1") of
            true ->
                R_2 = xa_be_wasm_op(Src, 127, nil, Fx, Mc, xa_obj_wasm_i64_const(0, Acc)),
                al_cons(xa_be_wasm_set(Dn, 126, Fx, [125 | al_cons(173, al_car(R_2))]), al_cdr(R_2));
            false ->
                R_3 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(Dn, 126, Fx, xa_be_wasm_wrap(Dt, xa_be_wasm_wrap(Sty, al_car(R_3)))), al_cdr(R_3))
        end),
        ("l.trunc")(case (Dt =:= "b1") of
            true ->
                R_4 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(Dn, 127, Fx, al_cons(113, xa_obj_wasm_i32_const(1, al_cons(167, al_car(R_4))))), al_cdr(R_4));
            false ->
                R_5 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(Dn, 126, Fx, xa_be_wasm_wrap(Dt, al_car(R_5))), al_cdr(R_5))
        end),
        ("l.bitcast")(begin
            Svt = xa_be_wasm_vt(Sty),
            Dvt = xa_be_wasm_vt(Dt),
            case ((xa_air_v_op_tag(Src) =:= 'imm-i') andalso (Dvt =:= 124)) of
                true -> al_cons(xa_be_wasm_set(Dn, 124, Fx, xa_obj_wasm_f64_const_bits(xa_air_v_op_arg1(Src), Acc)), Mc);
                false -> case ((xa_air_v_op_tag(Src) =:= 'imm-i') andalso (Dvt =:= 125)) of
                    true -> al_cons(xa_be_wasm_set(Dn, 125, Fx, xa_obj_wasm_f32_const_bits(xa_air_v_op_arg1(Src), Acc)), Mc);
                    false -> R_6 = xa_be_wasm_op(Src, Svt, nil, Fx, Mc, Acc),
                    A1 = case ((Svt =:= 125) andalso (Dvt =:= 126)) of
                        true -> [172 | al_cons(188, al_car(R_6))];
                        false -> case ((Svt =:= 126) andalso (Dvt =:= 125)) of
                            true -> [190 | al_cons(167, al_car(R_6))];
                            false -> xa_be_wasm_conv(Svt, Dvt, al_car(R_6))
                        end
                    end,
                    A2 = case ((Dvt =:= 126) andalso (Dt =:= "i32") andalso (not (Svt =:= 125))) of
                        true -> al_cons(196, A1);
                        false -> A1
                    end,
                    al_cons(xa_be_wasm_set(Dn, Dvt, Fx, A2), al_cdr(R_6))
                end
            end
        end),
        ("l.not")(case (Dt =:= "b1") of
            true ->
                R_7 = xa_be_wasm_op(Src, 127, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(Dn, 127, Fx, al_cons(69, al_car(R_7))), al_cdr(R_7));
            false ->
                R_8 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
                al_cons(xa_be_wasm_set(
            Dn,
            126,
            Fx,
            xa_be_wasm_wrap(Dt, al_cons(133, xa_obj_wasm_i64_const(-1, al_car(R_8))))
        ), al_cdr(R_8))
        end),
        ("l.neg")(begin
            R_9 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, xa_obj_wasm_i64_const(0, Acc)),
            al_cons(xa_be_wasm_set(Dn, 126, Fx, xa_be_wasm_wrap(Dt, al_cons(125, al_car(R_9)))), al_cdr(R_9))
        end),
        ("l.clz")(begin
            R_10 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(Dn, 126, Fx, al_cons(121, al_car(R_10))), al_cdr(R_10))
        end),
        ("l.ctz")(begin
            R_11 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(Dn, 126, Fx, al_cons(122, al_car(R_11))), al_cdr(R_11))
        end),
        ("l.popcnt")(begin
            R_12 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            Zm_1 = xa_be_wasm_zmask(Dt),
            A1_1 = case (Zm_1 =:= nil orelse Zm_1 =:= []) of
                true -> al_car(R_12);
                false -> al_cons(131, xa_obj_wasm_i64_const(Zm_1, al_car(R_12)))
            end,
            al_cons(xa_be_wasm_set(Dn, 126, Fx, al_cons(123, A1_1)), al_cdr(R_12))
        end),
        ("l.bswap")(begin
            R_13 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            A1_2 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info("rt_wasm_bswap64", Mc)), al_car(R_13)),
            A2_1 = xa_be_wasm_str_case(
                Dt,
                ("i8")(al_cons(194, al_car(R_13))),
                ("i16")([195 | al_cons(135, xa_obj_wasm_i64_const(48, A1_2))]),
                ("i32")([196 | al_cons(135, xa_obj_wasm_i64_const(32, A1_2))]),
                else_(A1_2)
            ),
            al_cons(xa_be_wasm_set(Dn, 126, Fx, A2_1), al_cdr(R_13))
        end),
        ("l.fsqrt")(begin
            F32p = (Dt =:= "f32"),
            R_14 = xa_be_wasm_op(
                Src,
                case al_truthy(F32p) of
                    true -> 125;
                    false -> 124
                end,
                nil,
                Fx,
                Mc,
                Acc
            ),
            al_cons(xa_be_wasm_set(
            Dn,
            case al_truthy(F32p) of
                true -> 125;
                false -> 124
            end,
            Fx,
            al_cons(case al_truthy(F32p) of
                true -> 145;
                false -> 159
            end, al_car(R_14))
        ), al_cdr(R_14))
        end),
        (("l.ffloor")("l.fceil", "l.ftrunc"))(begin
            R_15 = xa_be_wasm_op(Src, 124, nil, Fx, Mc, Acc),
            Wop = case (Op =:= "l.fceil") of
                true -> 155;
                false -> case (Op =:= "l.ffloor") of
                    true -> 156;
                    false -> 157
                end
            end,
            al_cons(xa_be_wasm_set(Dn, 124, Fx, al_cons(Wop, al_car(R_15))), al_cdr(R_15))
        end),
        ("l.cvt.i64.f64")(begin
            Sinfo = xa_be_wasm_fn_info("__wasm_f64_to_i64", Mc),
            R_16 = xa_be_wasm_op(Src, 124, nil, Fx, Mc, Acc),
            case (not (Sinfo =:= nil orelse Sinfo =:= [])) of
                true -> al_cons(xa_be_wasm_set(Dn, 126, Fx, xa_obj_wasm_call(al_nth(0, Sinfo), al_car(R_16))), al_cdr(R_16));
                false ->
                    Tf = maps:get("tf", Fx, nil),
                    A1_3 = xa_be_wasm_asm(
                        al_car(R_16),
                        ltee(Tf),
                        lget(Tf),
                        Op(97),
                        lget(Tf),
                        f64b(-4332462841530417152),
                        Op(102),
                        Op(113),
                        lget(Tf),
                        f64b(4890909195324358656),
                        Op(99),
                        Op(113),
                        nil,
                        lget(Tf),
                        Op(176),
                        else_(),
                        i64(-9223372036854775808),
                        end_()
                    ),
                    al_cons(xa_be_wasm_set(Dn, 126, Fx, A1_3), al_cdr(R_16))
            end
        end),
        ("l.cvt.f64.i64")(begin
            F32p_1 = (Dt =:= "f32"),
            R_17 = xa_be_wasm_op(Src, 126, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(
            Dn,
            case al_truthy(F32p_1) of
                true -> 125;
                false -> 124
            end,
            Fx,
            al_cons(case al_truthy(F32p_1) of
                true -> 180;
                false -> 185
            end, al_car(R_17))
        ), al_cdr(R_17))
        end),
        ("l.cvt.f32.f64")(begin
            R_18 = xa_be_wasm_op(Src, 124, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(Dn, 125, Fx, al_cons(182, al_car(R_18))), al_cdr(R_18))
        end),
        ("l.cvt.f64.f32")(begin
            R_19 = xa_be_wasm_op(Src, 125, nil, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(Dn, 124, Fx, al_cons(187, al_car(R_19))), al_cdr(R_19))
        end),
        else_(error(("unsupported on wasm32: " ++ Op)))
    ).

%% Lower l.rotr32 x k (32-bit rotate; sign-extended for i32 destinations, zero-extended otherwise).
xa_be_wasm_emit_rotr32(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    R0 = xa_be_wasm_op(al_nth(0, Args), 127, nil, Fx, Mc, Acc),
    R1 = xa_be_wasm_op(al_nth(1, Args), 127, nil, Fx, al_cdr(R0), al_car(R0)),
    A2 = [case (xa_be_wasm_tyname(xa_air_v_dst_type(D)) =:= "i32") of
    true -> 172;
    false -> 173
end | al_cons(120, al_car(R1))],
    al_cons(xa_be_wasm_set(xa_air_v_dst_name(D), 126, Fx, A2), al_cdr(R1)).

%% Lower l.select c a b with numeric wasm `select`.
xa_be_wasm_emit_select(Ins, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    D = al_car(xa_air_inst_dsts(Ins)),
    Dn = xa_air_v_dst_name(D),
    Sk = xa_be_wasm_slot_of(Dn, Fx),
    Vt = xa_be_wasm_lvt(Dn, Fx),
    R0 = xa_be_wasm_op(al_nth(1, Args), Vt, nil, Fx, Mc, xa_be_wasm_slot_pre(Sk, Fx, Acc)),
    R1 = xa_be_wasm_op(al_nth(2, Args), Vt, nil, Fx, al_cdr(R0), al_car(R0)),
    R2 = xa_be_wasm_op(al_nth(0, Args), 127, nil, Fx, al_cdr(R1), al_car(R1)),
    al_cons(xa_be_wasm_set_pre(Dn, Sk, Vt, Fx, xa_obj_wasm_select(al_car(R2))), al_cdr(R2)).

%% Lower l.sym.addr: function symbols become closure-thunk table slots, data symbols their linear address.
xa_be_wasm_emit_sym_addr(Ins, Fx, Mc, Acc) ->
    Lbl = al_str(xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins)))),
    Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Ins))),
    Fnm = xa_be_wasm_code_lbl_name(Lbl, Mc),
    case (Fnm =:= nil orelse Fnm =:= []) of
        true -> al_cons(xa_be_wasm_set(Dn, 126, Fx, xa_be_wasm_addr64(Lbl, 0, Acc)), Mc);
        false -> al_cons(xa_be_wasm_set(Dn, 126, Fx, al_cons([tslot, Fnm], Acc)), Mc)
    end.

%% Lower a call to the named intrinsic with no operands, storing an i64 result into the first destination.
xa_be_wasm_emit_nullary_call(Ins, Nm, Pre, Fx, Mc, Acc) ->
    A1 = xa_obj_wasm_call(al_nth(0, xa_be_wasm_fn_info(Nm, Mc)), xa_be_wasm_acc_append(Pre, Acc)),
    Dsts = xa_air_inst_dsts(Ins),
    al_cons(case (is_list(Dsts) andalso Dsts =/= []) of
    true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, A1);
    false -> xa_obj_wasm_drop(A1)
end, Mc).

%% Main per-instruction AIR-L -> wasm lowering dispatcher (every opcode lowered or rejected explicitly).
xa_be_wasm_lower_inst(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    D0 = case (is_list(Dsts) andalso Dsts =/= []) of
        true -> xa_air_v_dst_name(al_car(Dsts));
        false -> nil
    end,
    xa_be_wasm_str_case(
        Op,
        (("h.const")("l.fix.word", "l.tag", "l.addr"))(xa_be_wasm_emit_slot_op(Ins, Op, D0, Fx, Mc, Acc)),
        (("l.add")("l.ptr.add"))(xa_be_wasm_alu(Ins, 124, 106, Fx, Mc, Acc)),
        ("l.sub")(xa_be_wasm_alu(Ins, 125, 107, Fx, Mc, Acc)),
        ("l.mul")(xa_be_wasm_alu(Ins, 126, 108, Fx, Mc, Acc)),
        ("l.and")(xa_be_wasm_alu(Ins, 131, 113, Fx, Mc, Acc)),
        ("l.or")(xa_be_wasm_alu(Ins, 132, 114, Fx, Mc, Acc)),
        ("l.xor")(xa_be_wasm_alu(Ins, 133, 115, Fx, Mc, Acc)),
        ("l.eq")(xa_be_wasm_cmp(Ins, 81, 70, Fx, Mc, Acc)),
        ("l.ne")(xa_be_wasm_cmp(Ins, 82, 71, Fx, Mc, Acc)),
        ("l.lt")(xa_be_wasm_cmp(Ins, 83, 72, Fx, Mc, Acc)),
        ("l.le")(xa_be_wasm_cmp(Ins, 87, 76, Fx, Mc, Acc)),
        ("l.gt")(xa_be_wasm_cmp(Ins, 85, 74, Fx, Mc, Acc)),
        ("l.ge")(xa_be_wasm_cmp(Ins, 89, 78, Fx, Mc, Acc)),
        ("l.ult")(xa_be_wasm_cmp(Ins, 84, 73, Fx, Mc, Acc)),
        ("l.ule")(xa_be_wasm_cmp(Ins, 88, 77, Fx, Mc, Acc)),
        ("l.ugt")(xa_be_wasm_cmp(Ins, 86, 75, Fx, Mc, Acc)),
        ("l.uge")(xa_be_wasm_cmp(Ins, 90, 79, Fx, Mc, Acc)),
        ("l.shl")(xa_be_wasm_shift(Ins, "shl", Fx, Mc, Acc)),
        ("l.shr")(xa_be_wasm_shift(Ins, "shr", Fx, Mc, Acc)),
        ("l.sar")(xa_be_wasm_shift(Ins, "sar", Fx, Mc, Acc)),
        ("l.add.ovf")(xa_be_wasm_ovf(Ins, "add", Fx, Mc, Acc)),
        ("l.sub.ovf")(xa_be_wasm_ovf(Ins, "sub", Fx, Mc, Acc)),
        ("l.mul.ovf")(xa_be_wasm_mul_ovf(Ins, Fx, Mc, Acc)),
        ("l.add.c")(xa_be_wasm_ovf(Ins, "addc", Fx, Mc, Acc)),
        ("l.sub.c")(xa_be_wasm_ovf(Ins, "subc", Fx, Mc, Acc)),
        ("l.sdiv")(xa_be_wasm_divrem(Ins, "sdiv", Fx, Mc, Acc)),
        ("l.udiv")(xa_be_wasm_divrem(Ins, "udiv", Fx, Mc, Acc)),
        ("l.srem")(xa_be_wasm_divrem(Ins, "srem", Fx, Mc, Acc)),
        ("l.urem")(xa_be_wasm_divrem(Ins, "urem", Fx, Mc, Acc)),
        (("l.mulh")("l.umulh"))(begin
            R = xa_be_wasm_op2(Args, 126, Fx, Mc, Acc),
            al_cons(xa_be_wasm_set(
            D0,
            126,
            Fx,
            xa_obj_wasm_call(
                al_nth(0, xa_be_wasm_fn_info(
                    case (Op =:= "l.mulh") of
                        true -> "rt_wasm_mulh";
                        false -> "rt_wasm_umulh"
                    end,
                    Mc
                )),
                al_car(R)
            )
        ), al_cdr(R))
        end),
        ("l.select")(xa_be_wasm_emit_select(Ins, Fx, Mc, Acc)),
        (("l.val.bits")("l.ptr.to.i64", "l.i64.to.ptr", "l.val.from.i64", "h.refine"))(xa_be_wasm_move(Ins, Fx, Mc, Acc)),
        (("l.load")("l.load.imm", "l.load.acq", "l.load.sc"))(xa_be_wasm_emit_load_opt(Ins, Bi, Ii, Fx, Mc, Acc)),
        (("l.store")("l.store.rel", "l.store.sc"))(xa_be_wasm_emit_store_opt(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("l.loadx")(xa_be_wasm_emit_loadx_opt(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("l.storex")(xa_be_wasm_emit_storex_opt(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("l.store.wb")(xa_be_wasm_emit_store_wb(Ins, Fx, Mc, Acc)),
        ("l.alloc")(xa_be_wasm_emit_alloc(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("l.alloc.fill")(xa_be_wasm_emit_alloc_fill(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("l.alloca")(begin
            Off = maps:get(D0, maps:get("alloca", Fx, nil), nil),
            al_cons(xa_be_wasm_set(
            D0,
            126,
            Fx,
            case (Off == 0) of
                true -> xa_be_wasm_asm(Acc, lget(maps:get("tlow", Fx, nil)), Op(173));
                false -> xa_be_wasm_asm(Acc, lget(maps:get("tlow", Fx, nil)), Op(173), i64(Off), Op(124))
            end
        ), Mc)
        end),
        ("l.hp.get")(al_cons(xa_be_wasm_set(D0, 126, Fx, xa_obj_wasm_global_get(xa_be_wasm_g_hp(), Acc)), Mc)),
        ("l.hl.get")(al_cons(xa_be_wasm_set(D0, 126, Fx, xa_obj_wasm_global_get(xa_be_wasm_g_hl(), Acc)), Mc)),
        ("l.fp.get")(al_cons(xa_be_wasm_set(D0, 126, Fx, xa_obj_wasm_global_get(xa_be_wasm_g_fp(), Acc)), Mc)),
        ("l.clo.self")(al_cons(xa_be_wasm_set(D0, 126, Fx, xa_obj_wasm_global_get(xa_be_wasm_g_clo(), Acc)), Mc)),
        ("l.hp.set")(begin
            R_1 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, Acc),
            al_cons(xa_obj_wasm_global_set(xa_be_wasm_g_hp(), al_car(R_1)), al_cdr(R_1))
        end),
        ("l.hl.set")(begin
            R_2 = xa_be_wasm_op(al_car(Args), 126, nil, Fx, Mc, Acc),
            al_cons(xa_obj_wasm_global_set(xa_be_wasm_g_hl(), al_car(R_2)), al_cdr(R_2))
        end),
        ("l.sym.addr")(xa_be_wasm_emit_sym_addr(Ins, Fx, Mc, Acc)),
        ("l.tc.load")(xa_be_wasm_emit_tc_load(Ins, Fx, Mc, Acc)),
        ("l.tc.store")(xa_be_wasm_emit_tc_store(Ins, Fx, Mc, Acc)),
        ("l.memcpy")(xa_be_wasm_emit_mem_bulk(Ins, true, Fx, Mc, Acc)),
        ("l.memset")(xa_be_wasm_emit_mem_bulk(Ins, nil, Fx, Mc, Acc)),
        ("l.cas")(xa_be_wasm_emit_atomic(Ins, "cas", Fx, Mc, Acc)),
        ("l.xadd")(xa_be_wasm_emit_atomic(Ins, "xadd", Fx, Mc, Acc)),
        ("l.xchg")(xa_be_wasm_emit_atomic(Ins, "xchg", Fx, Mc, Acc)),
        ("l.fadd")(xa_be_wasm_fbin(Ins, 160, 146, Fx, Mc, Acc)),
        ("l.fsub")(xa_be_wasm_fbin(Ins, 161, 147, Fx, Mc, Acc)),
        ("l.fmul")(xa_be_wasm_fbin(Ins, 162, 148, Fx, Mc, Acc)),
        ("l.fdiv")(xa_be_wasm_fbin(Ins, 163, 149, Fx, Mc, Acc)),
        ("l.fma")(xa_be_wasm_emit_fma(Ins, nil, Fx, Mc, Acc)),
        ("l.fmsub")(xa_be_wasm_emit_fma(Ins, true, Fx, Mc, Acc)),
        ("l.f16.widen")(xa_be_wasm_emit_f16(Ins, true, Fx, Mc, Acc)),
        ("l.f16.narrow")(xa_be_wasm_emit_f16(Ins, nil, Fx, Mc, Acc)),
        ("l.fcmp")(xa_be_wasm_fcmp(Ins, Fx, Mc, Acc)),
        (("l.fmin")("l.fmax"))(xa_be_wasm_fminmax(Ins, Fx, Mc, Acc)),
        (("l.zext")("l.sext", "l.trunc", "l.bitcast", "l.not", "l.neg", "l.clz", "l.ctz", "l.popcnt", "l.bswap", "l.fsqrt", "l.ffloor", "l.fceil", "l.ftrunc", "l.cvt.i64.f64", "l.cvt.f64.i64", "l.cvt.f32.f64", "l.cvt.f64.f32"))(xa_be_wasm_emit_unary(Ins, Op, Fx, Mc, Acc)),
        ("l.rotr32")(xa_be_wasm_emit_rotr32(Ins, Fx, Mc, Acc)),
        ("l.cycles")(xa_be_wasm_emit_nullary_call(Ins, "rt_wasm_clock_ns", xa_obj_wasm_i64_const(1, nil), Fx, Mc, Acc)),
        ("l.cpu.has")(al_cons(xa_be_wasm_set(D0, 126, Fx, xa_obj_wasm_i64_const(0, Acc)), Mc)),
        ("l.fence")(case al_truthy(xa_air_v_io_fence_ord(Args, xa_air_inst_attrs(Ins))) of
            true -> error("unsupported on wasm32: native hardware I/O fence");
            false -> al_cons(Acc, Mc)
        end),
        (("l.spin-hint")("l.icache.flush", "v.zeroupper"))(al_cons(Acc, Mc)),
        ("l.sys")(xa_be_wasm_emit_sys(Ins, Bi, Ii, Fx, Mc, Acc)),
        (("call")("call.u", "call.rt"))(xa_be_wasm_emit_call(Ins, Bi, Ii, Fx, Mc, Acc)),
        (("call.clo")("h.mv.call"))(xa_be_wasm_emit_call_clo(Ins, Bi, Ii, Fx, Mc, Acc)),
        (("call.ext")("call.ext.raw"))(xa_be_wasm_emit_call_ext(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("h.clo.new")(xa_be_wasm_emit_clo_new(Ins, Bi, Ii, Fx, Mc, Acc)),
        ("h.arena.enter")(begin
            Xs = xa_be_wasm_across(Bi, Ii, Fx),
            al_cons(xa_be_wasm_asm(
            Acc,
            xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx),
            call(al_nth(0, xa_be_wasm_fn_info("rt_arena_enter", Mc))),
            xa_be_wasm_reload_at(Bi, Ii, Xs, Fx)
        ), Mc)
        end),
        ("h.arena.exit")(xa_be_wasm_emit_arena_exit(Ins, Bi, Ii, Fx, Mc, Acc)),
        (("v.add")("v.sub", "v.mul", "v.div", "v.min", "v.max", "v.and", "v.or", "v.xor", "v.cmpeq", "v.cmpgt"))(xa_be_wasm_emit_vbin(Ins, Op, Fx, Mc, Acc)),
        ("v.sqrt")(xa_be_wasm_emit_vsqrt(Ins, Fx, Mc, Acc)),
        ("v.fma")(xa_be_wasm_emit_vfma(Ins, Fx, Mc, Acc)),
        ("v.f16.widen")(xa_be_wasm_emit_vf16(Ins, true, Fx, Mc, Acc)),
        ("v.f16.narrow")(xa_be_wasm_emit_vf16(Ins, nil, Fx, Mc, Acc)),
        ("v.sdot")(xa_be_wasm_emit_vsdot(Ins, Fx, Mc, Acc)),
        (("v.pack")("v.packh"))(xa_be_wasm_emit_vpack(Ins, Fx, Mc, Acc)),
        ("v.broadcast")(xa_be_wasm_emit_vbcast(Ins, Fx, Mc, Acc)),
        ("v.extract")(xa_be_wasm_emit_vextract(Ins, Fx, Mc, Acc)),
        ("v.movemask")(xa_be_wasm_emit_vmovemask(Ins, Fx, Mc, Acc)),
        ("v.widen")(xa_be_wasm_emit_vwiden(Ins, Fx, Mc, Acc)),
        ("v.reduce")(xa_be_wasm_emit_vreduce(Ins, Fx, Mc, Acc)),
        ("v.load")(xa_be_wasm_emit_vmem(Ins, Bi, Ii, nil, Fx, Mc, Acc)),
        ("v.store")(xa_be_wasm_emit_vmem(Ins, Bi, Ii, true, Fx, Mc, Acc)),
        else_(error(("unsupported on wasm32: AIR-L op " ++ Op)))
    ).

%% Wasm valtype of an FFI scalar type at the host boundary (i64/u64/int -> i64, f64, f32, else i32).
xa_be_wasm_ffi_vt(Ty) ->
    S = al_str(Ty),
    case ((S =:= "i64") orelse (S =:= "u64") orelse (S =:= "int")) of
        true -> 126;
        false -> case (S =:= "f64") of
            true -> 124;
            false -> case (S =:= "f32") of
                true -> 125;
                false -> 127
            end
        end
    end.

%% Lower call.ext / call.ext.raw to a declared extern-c host import (fail closed for any other symbol). The import runs
%% inside a host import record, so an export the host re-enters can roll back to this call site and the caller resumes
%% on its own shadow frame and arena state even if the host caught a trap of a nested export.
xa_be_wasm_emit_call_ext(Ins, Bi, Ii, Fx, Mc, Acc) ->
    Args = xa_air_inst_args(Ins),
    Sym = al_str(xa_air_v_op_arg1(al_car(Args))),
    Imp = maps:get(Sym, maps:get("imports", Mc, nil), nil),
    case (Imp =:= nil orelse Imp =:= []) of
        true -> error(("unsupported on wasm32: call.ext " ++ Sym ++ " (only declared extern-c host imports are callable)"));
        false ->
            Cargs = al_cdr(al_cdr(Args)),
            Pvts = al_nth(1, Imp),
            Xs = xa_be_wasm_across(Bi, Ii, Fx),
            A0 = xa_be_wasm_spill(xa_be_wasm_unsynced(Bi, Ii, Xs, Fx), Fx, Acc),
            R = xa_be_wasm_ext_args(Cargs, Pvts, Fx, Mc, A0),
            A1 = begin
                _Th1 = al_car(R),
                _Th2 = xa_be_wasm_host_enter(Fx, Mc, _Th1),
                _Th3 = xa_obj_wasm_call(al_nth(0, Imp), _Th2),
                xa_obj_wasm_call(xa_be_wasm_fidx("rt_wasm_host_return", Mc), _Th3)
            end,
            Rvt = al_nth(2, Imp),
            Dsts = xa_air_inst_dsts(Ins),
            A2 = case (Dsts =:= nil orelse Dsts =:= []) of
                true -> case (Rvt =:= nil orelse Rvt =:= []) of
                    true -> A1;
                    false -> xa_obj_wasm_drop(A1)
                end;
                false -> case (Rvt =:= nil orelse Rvt =:= []) of
                    true -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), 126, Fx, xa_obj_wasm_i64_const(0, A1));
                    false -> case (Rvt =:= 127) of
                        true -> xa_be_wasm_set(
                            xa_air_v_dst_name(al_car(Dsts)),
                            126,
                            Fx,
                            al_cons(case al_truthy(al_nth(3, Imp)) of
                                true -> 172;
                                false -> 173
                            end, A1)
                        );
                        false -> xa_be_wasm_set(xa_air_v_dst_name(al_car(Dsts)), Rvt, Fx, A1)
                    end
                end
            end,
            al_cons(xa_be_wasm_reload_at(Bi, Ii, Xs, Fx, A2), al_cdr(R))
    end.

%% Push extern-call arguments converted to their host valtypes (i64 raw words wrap to i32 where needed).
xa_be_wasm_ext_args(Ops, Vts, Fx, Mc, Acc) ->
    case ((Ops =:= nil orelse Ops =:= []) orelse (Vts =:= nil orelse Vts =:= [])) of
        true -> al_cons(Acc, Mc);
        false -> R = xa_be_wasm_op(
            al_car(Ops),
            case (al_car(Vts) =:= 127) of
                true -> 126;
                false -> al_car(Vts)
            end,
            nil,
            Fx,
            Mc,
            Acc
        ),
        xa_be_wasm_ext_args(
            al_cdr(Ops),
            al_cdr(Vts),
            Fx,
            al_cdr(R),
            case (al_car(Vts) =:= 127) of
                true -> al_cons(167, al_car(R));
                false -> al_car(R)
            end
        )
    end.

%% Push a host import record ({previous record, $fp, arena depth, FFI cleanup head, c-str scratch top, $act}) below
%% $ssp, publish it as $imp_rec and clear the in-wasm flag for the host call; the call arguments stay on the operand
%% stack. A record that would reach the 64 KiB red zone raises the recoverable Stack overflow error instead.
%% rt_wasm_host_return pops the record once the import returns.
xa_be_wasm_host_enter(Fx, Mc, Acc) ->
    Ta = maps:get("ta", Fx, nil),
    xa_be_wasm_asm(
        Acc,
        gget(xa_be_wasm_g_ssp()),
        i64(xa_be_wasm_host_rec_size()),
        op(125),
        ltee(Ta),
        i64(xa_be_wasm_shadow_soft_mc(Mc)),
        op(83),
        trap_if("rt_sb_stack_err", Mc),
        lget(Ta),
        gset(xa_be_wasm_g_ssp()),
        lget(Ta),
        op(167),
        gget(xa_be_wasm_g_imp_rec()),
        mem(55, 3, 0),
        lget(Ta),
        op(167),
        gget(xa_be_wasm_g_fp()),
        mem(55, 3, 8),
        lget(Ta),
        op(167),
        i32(xa_be_wasm_tc_arena_depth()),
        mem(41, 3, 0),
        mem(55, 3, 16),
        lget(Ta),
        op(167),
        i32(xa_be_wasm_tc_ffi_top()),
        mem(41, 3, 0),
        mem(55, 3, 24),
        lget(Ta),
        op(167),
        i32(xa_be_wasm_tc_cstr_top()),
        mem(41, 3, 0),
        mem(55, 3, 32),
        lget(Ta),
        op(167),
        gget(xa_be_wasm_g_act()),
        op(173),
        mem(55, 3, 40),
        lget(Ta),
        gset(xa_be_wasm_g_imp_rec()),
        i32(0),
        gset(xa_be_wasm_g_act())
    ).

%% Return the `__wasm_w<sk>` stub index when slot `sk` has an outlined compact store stub outside hot loop blocks.
xa_be_wasm_wslot_id(Sk, Fx) ->
    case (Sk =:= nil orelse Sk =:= []) of
        true -> nil;
        false ->
            Wm = maps:get("wslot-m", Fx, nil),
            Ilb = maps:get("in-loop-blks", Fx, nil),
            Bi = maps:get("cur-bi", Fx, nil),
            case ((Wm =:= nil orelse Wm =:= []) orelse
                ((not (Ilb =:= nil orelse Ilb =:= [])) andalso
                    (not (Bi =:= nil orelse Bi =:= [])) andalso
                    (not al_null(maps:get(Bi, Ilb, nil))))) of
                true -> nil;
                false -> maps:get(Sk, Wm, nil)
            end
    end.

%% Single-level biased-memarg load stub `(base: i64) -> i64` at constant offset `off` for width `nb`.
xa_be_wasm_ld_k_body(Off, Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            i64((Off - 4096)),
            op(124),
            ltee(1),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(1),
            op(167),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg load stub `(base: i64, off: i64) -> i64` for width `nb`.
xa_be_wasm_ld_o_body(Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(2),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(2),
            op(167),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg store stub `(base: i64, val: i64) -> ()` at constant offset `off` for width `nb`.
xa_be_wasm_st_k_body(Off, Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            i64((Off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(2),
            op(167),
            lget(1),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg store stub `(base: i64, off: i64, val: i64) -> ()` for width `nb`.
xa_be_wasm_st_o_body(Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            lget(1),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(3),
            op(167),
            lget(2),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg indexed load stub `(base: i64, idx: i64) -> i64` with shift `sh` and offset `off`.
xa_be_wasm_ldx_k_body(Sh, Off, Nb, Memop, Al, Mc) ->
    IdxA = case (Sh =:= 0) of
        true -> xa_be_wasm_asm(nil, lget(0), lget(1), op(124));
        false -> xa_be_wasm_asm(nil, lget(0), lget(1), i64(Sh), op(134), op(124))
    end,
    [
        [126],
        xa_be_wasm_asm(
            IdxA,
            i64((Off - 4096)),
            op(124),
            ltee(2),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(2),
            op(167),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg indexed store stub `(base: i64, idx: i64, val: i64) -> ()` with shift `sh` and offset `off`.
xa_be_wasm_stx_k_body(Sh, Off, Nb, Memop, Al, Mc) ->
    IdxA = case (Sh =:= 0) of
        true -> xa_be_wasm_asm(nil, lget(0), lget(1), op(124));
        false -> xa_be_wasm_asm(nil, lget(0), lget(1), i64(Sh), op(134), op(124))
    end,
    [
        [126],
        xa_be_wasm_asm(
            IdxA,
            i64((Off - 4096)),
            op(124),
            ltee(3),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(3),
            op(167),
            lget(2),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg indexed load stub `(base: i64, idx: i64, off: i64) -> i64` with shift `sh`.
xa_be_wasm_ldx_o_body(Sh, Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            lget(1),
            i64(Sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(3),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(3),
            op(167),
            mem(Memop, Al, 4096)
        )
    ].

%% Single-level biased-memarg indexed store stub `(base: i64, idx: i64, off: i64, val: i64) -> ()` with shift `sh`.
xa_be_wasm_stx_o_body(Sh, Nb, Memop, Al, Mc) ->
    [
        [126],
        xa_be_wasm_asm(
            nil,
            lget(0),
            lget(1),
            i64(Sh),
            op(134),
            op(124),
            lget(2),
            op(124),
            i64(4096),
            op(125),
            ltee(4),
            gget(xa_be_wasm_g_lim(Nb)),
            op(86),
            trap_if("rt_wasm_oob_trap", Mc),
            lget(4),
            op(167),
            lget(3),
            mem(Memop, Al, 4096)
        )
    ].

%% Resolve a specialized fixed-offset indexed load stub info for `(mty, scale, const-off)`, or nil.
xa_be_wasm_ldx_spec_stub(Mty, Sk, Ok, Mc) ->
    case (Ok =:= nil orelse Ok =:= []) of
        true -> nil;
        false -> case ((Sk =:= 4) andalso (Mty =:= "i32") andalso (Ok == 11)) of
            true -> xa_be_wasm_fn_info("__wasm_ld32_x4_11", Mc);
            false -> case ((Sk =:= 8) andalso
                (xa_be_wasm_mem_vt(Mty) =:= 126) andalso
                (xa_be_wasm_mem_width(Mty) =:= 8) andalso
                (Ok == 11)) of
                true -> xa_be_wasm_fn_info("__wasm_ld64_x8_11", Mc);
                false -> case ((Sk =:= 1) andalso (Mty =:= "i8") andalso (Ok == 14)) of
                    true -> xa_be_wasm_fn_info("__wasm_ld8_x1_14", Mc);
                    false -> case ((Sk =:= 1) andalso (Mty =:= "i8") andalso (Ok == 11)) of
                        true -> xa_be_wasm_fn_info("__wasm_ld8_x1_11", Mc);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Resolve a general indexed load stub info for `(mty, scale)`, or nil.
xa_be_wasm_ldx_gen_stub(Mty, Sk, Mc) ->
    case ((Sk =:= 8) andalso (xa_be_wasm_mem_vt(Mty) =:= 126) andalso (xa_be_wasm_mem_width(Mty) =:= 8)) of
        true -> xa_be_wasm_fn_info("__wasm_ld64_x8", Mc);
        false -> case ((Sk =:= 4) andalso (Mty =:= "i32")) of
            true -> xa_be_wasm_fn_info("__wasm_ld32_x4", Mc);
            false -> nil
        end
    end.

%% Resolve a specialized fixed-offset indexed store stub info for `(mty, scale, const-off)`, or nil.
xa_be_wasm_stx_spec_stub(Mty, Sk, Ok, Mc) ->
    case (Ok =:= nil orelse Ok =:= []) of
        true -> nil;
        false -> case ((Sk =:= 4) andalso (Mty =:= "i32") andalso (Ok == 11)) of
            true -> xa_be_wasm_fn_info("__wasm_st32_x4_11", Mc);
            false -> case ((Sk =:= 8) andalso
                (xa_be_wasm_mem_vt(Mty) =:= 126) andalso
                (xa_be_wasm_mem_width(Mty) =:= 8) andalso
                (Ok == 11)) of
                true -> xa_be_wasm_fn_info("__wasm_st64_x8_11", Mc);
                false -> case ((Sk =:= 1) andalso (Mty =:= "i8") andalso (Ok == 11)) of
                    true -> xa_be_wasm_fn_info("__wasm_st8_x1_11", Mc);
                    false -> case ((Sk =:= 1) andalso (Mty =:= "i8") andalso (Ok == 19)) of
                        true -> xa_be_wasm_fn_info("__wasm_st8_x1_19", Mc);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Resolve a general indexed store stub info for `(mty, scale)`, or nil.
xa_be_wasm_stx_gen_stub(Mty, Sk, Mc) ->
    case ((Sk =:= 8) andalso (xa_be_wasm_mem_vt(Mty) =:= 126) andalso (xa_be_wasm_mem_width(Mty) =:= 8)) of
        true -> xa_be_wasm_fn_info("__wasm_st64_x8", Mc);
        false -> case ((Sk =:= 4) andalso (Mty =:= "i32")) of
            true -> xa_be_wasm_fn_info("__wasm_st32_x4", Mc);
            false -> nil
        end
    end.

%% Record a named stub entry `(tag . aux)` into `m` when `nm` is registered in `mc`.
% local
xa_be_wasm_sp_put(Nm, Tag, AuxNm, Mc, M) ->
    I0 = xa_be_wasm_fn_info(Nm, Mc),
    case (I0 =:= nil orelse I0 =:= []) of
        true -> M;
        false ->
            Aux = case (AuxNm =:= nil orelse AuxNm =:= []) of
                true -> nil;
                false ->
                    Ia = xa_be_wasm_fn_info(AuxNm, Mc),
                    case (Ia =:= nil orelse Ia =:= []) of
                        true -> nil;
                        false -> al_nth(0, Ia)
                    end
            end,
            al_put(M, al_nth(0, I0), al_cons(Tag, Aux))
    end.

%% Populate `__wasm_r0..15` rslot entries into stub-peephole map `m`.
% local
xa_be_wasm_sp_rslots(K, Mc, M) ->
    case (K >= 16) of
        true -> M;
        false ->
            xa_be_wasm_sp_rslots(
                al_wrap((K + 1)),
                Mc,
                xa_be_wasm_sp_put(("__wasm_r" ++ al_str(K)), rslot, nil, Mc, M)
            )
    end.

%% Pure leaf body for multi-value fixnum-tag + overflow check `(x: i64) -> (cmp_i32, x << 3)` (`cmp` = 82 ne or 81 eq).
xa_be_wasm_shl3_chk_body(Cmp) ->
    [
        [126],
        xa_be_wasm_asm(nil, lget(0), i64(3), op(134), ltee(1), i64(3), op(135), lget(0), op(Cmp), lget(1))
    ].

%% Pure leaf body for outlined tag check `(x & 7) <cmp> k` (`cmp` = 81 eq or 82 ne).
xa_be_wasm_tag_chk_body(K, Cmp) ->
    [nil, xa_be_wasm_asm(nil, lget(0), i64(7), op(131), i64(K), op(Cmp))].

%% Outlined tagged-vector writability wrapper `(v: i64) -> i64`: calls `rt_w1d_vec_writable(v - 5)`.
xa_be_wasm_vec_wr_body(Mc) ->
    Wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", Mc),
    case (Wi =:= nil orelse Wi =:= []) of
        true -> [nil, xa_obj_wasm_unreachable(nil)];
        false -> [nil, xa_be_wasm_asm(nil, lget(0), i64(5), op(125), rcall(al_nth(0, Wi), Mc))]
    end.

%% Mark every peephole-synthesizable target stub in `stub-m` live in `live-seen` so `finish-prep` builds its body
%% (any stub remaining uncalled after rewriting is still dropped by `xa-obj-wasm-pp-shake` / `xa-be-wasm-shake-compact`).
% local
xa_be_wasm_sp_live_loop(Ks, StubM, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Seen;
        false ->
            K = al_car(Ks),
            V = maps:get(K, StubM, nil),
            Seen1 = case is_number(V) of
                true -> al_put(Seen, V, true);
                false -> case ((is_list(V) andalso V =/= []) andalso is_number(al_cdr(V))) of
                    true -> al_put(Seen, al_cdr(V), true);
                    false -> Seen
                end
            end,
            xa_be_wasm_sp_live_loop(al_cdr(Ks), StubM, Seen1)
    end.

%% Return `live-seen` augmented with peephole target stubs present in `stub-m`.
xa_be_wasm_stub_peep_live(StubM, LiveSeen) ->
    case ((StubM =:= nil orelse StubM =:= []) orelse (al_len(StubM) =:= 0)) of
        true -> LiveSeen;
        false -> xa_be_wasm_sp_live_loop(maps:keys(StubM), StubM, LiveSeen)
    end.

%% Build module-level stub index map for pre-pp narrow-load, void-pro, compact tag-check, and post-coloring rslot passes.
xa_be_wasm_stub_peep_map(Mc) ->
    M0 = begin
        _Th1 = #{},
        _Th2 = xa_be_wasm_sp_put("__wasm_ld8", ld8, "__wasm_ld8u", Mc, _Th1),
        _Th3 = xa_be_wasm_sp_put("__wasm_ld8_o", ld8, "__wasm_ld8u_o", Mc, _Th2),
        _Th4 = xa_be_wasm_sp_put("__wasm_ld8_x1_14", ld8, "__wasm_ld8u_x1_14", Mc, _Th3),
        _Th5 = xa_be_wasm_sp_put("__wasm_ld8_x1_11", ld8, "__wasm_ld8u_x1_11", Mc, _Th4),
        _Th6 = xa_be_wasm_sp_put("__wasm_ld32", ld32, nil, Mc, _Th5),
        _Th7 = xa_be_wasm_sp_put("__wasm_ld32_o", ld32, nil, Mc, _Th6),
        _Th8 = xa_be_wasm_sp_put("__wasm_ld32_x4", ld32, nil, Mc, _Th7),
        _Th9 = xa_be_wasm_sp_put("__wasm_ld32_x4_11", ld32, nil, Mc, _Th8),
        _Th10 = xa_be_wasm_sp_put("__wasm_pro", pro, "__wasm_pro_v", Mc, _Th9),
        _Th11 = xa_be_wasm_sp_put("__wasm_pro_ng", pro, "__wasm_pro_v_ng", Mc, _Th10),
        xa_be_wasm_sp_rslots(0, Mc, _Th11)
    end,
    case (not al_truthy(xa_be_wasm_o(Mc, "compact"))) of
        true -> M0;
        false ->
            Wi = xa_be_wasm_fn_info("rt_w1d_vec_writable", Mc),
            Vw = xa_be_wasm_fn_info("__wasm_vec_wr", Mc),
            M1 = case ((not (Wi =:= nil orelse Wi =:= [])) andalso (not (Vw =:= nil orelse Vw =:= []))) of
                true -> al_put(M0, 'vec-wr', al_cons(al_nth(0, Wi), al_nth(0, Vw)));
                false -> M0
            end,
            T1n = xa_be_wasm_fn_info("__wasm_tag1_ne", Mc),
            T1e = xa_be_wasm_fn_info("__wasm_tag1_eq", Mc),
            T5n = xa_be_wasm_fn_info("__wasm_tag5_ne", Mc),
            T5e = xa_be_wasm_fn_info("__wasm_tag5_eq", Mc),
            T2n = xa_be_wasm_fn_info("__wasm_tag2_ne", Mc),
            T2e = xa_be_wasm_fn_info("__wasm_tag2_eq", Mc),
            Sn = xa_be_wasm_fn_info("__wasm_shl3_ovf", Mc),
            Se = xa_be_wasm_fn_info("__wasm_shl3_ok", Mc),
            M2 = case ((Sn =:= nil orelse Sn =:= []) orelse (Se =:= nil orelse Se =:= [])) of
                true -> M1;
                false -> al_put(al_put(M1, sh3n, al_nth(0, Sn)), sh3e, al_nth(0, Se))
            end,
            xa_be_wasm_stub_peep_map_ext(
                Mc,
                case ((T1n =:= nil orelse T1n =:= []) orelse
                    (T1e =:= nil orelse T1e =:= []) orelse
                    (T5n =:= nil orelse T5n =:= []) orelse
                    (T5e =:= nil orelse T5e =:= []) orelse
                    (T2n =:= nil orelse T2n =:= []) orelse
                    (T2e =:= nil orelse T2e =:= [])) of
                    true -> M2;
                    false -> al_put(al_put(al_put(al_put(al_put(al_put(M2, t1n, al_nth(0, T1n)), t1e, al_nth(0, T1e)), t5n, al_nth(0, T5n)), t5e, al_nth(0, T5e)), t2n, al_nth(0, T2n)), t2e, al_nth(0, T2e))
                end
            )
    end.

%% Fold `call __wasm_ld8*` + `i64.const 255; i64.and` -> `call __wasm_ld8u*`, drop redundant `extend{8,32}_s`, and unscale.
% local
xa_be_wasm_peep_stub_call(Fi, Ent, Rest, Acc) ->
    Tag = al_car(Ent),
    Sk1 = xa_obj_wasm_pp_skip_dbg(Rest, nil),
    R1 = al_car(Sk1),
    D1 = al_cdr(Sk1),
    Hit = case ((Tag =:= ld8) andalso
        (not al_null(al_cdr(Ent))) andalso
        (is_list(R1) andalso R1 =/= []) andalso
        (not al_pairp(al_car(R1))) andalso
        (al_car(R1) =:= 66)) of
        true -> Sl = xa_be_wasm_peep_sleb(al_cdr(R1), 0, 1),
        Sk2 = case (al_car(Sl) =:= 255) of
            true -> xa_obj_wasm_pp_skip_dbg(al_cdr(Sl), D1);
            false -> nil
        end,
        R2 = case (Sk2 =:= nil orelse Sk2 =:= []) of
            true -> nil;
            false -> al_car(Sk2)
        end,
        case ((is_list(R2) andalso R2 =/= []) andalso
            (not al_pairp(al_car(R2))) andalso
            (al_car(R2) =:= 131)) of
            true -> [al_cdr(Ent), al_cdr(R2), al_cdr(Sk2)];
            false -> nil
        end;
        false -> case ((Tag =:= ld8) andalso
            (is_list(R1) andalso R1 =/= []) andalso
            (not al_pairp(al_car(R1))) andalso
            (al_car(R1) =:= 194)) of
            true -> [Fi, al_cdr(R1), D1];
            false -> case ((Tag =:= ld32) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 196)) of
                true -> [Fi, al_cdr(R1), D1];
                false -> nil
            end
        end
    end,
    Nfi = case (Hit =:= nil orelse Hit =:= []) of
        true -> Fi;
        false -> al_nth(0, Hit)
    end,
    After = case (Hit =:= nil orelse Hit =:= []) of
        true -> Rest;
        false -> al_nth(1, Hit)
    end,
    A1 = case (Hit =:= nil orelse Hit =:= []) of
        true -> xa_obj_wasm_call(Nfi, Acc);
        false -> xa_obj_wasm_pp_revcat(lists:reverse(al_nth(2, Hit)), xa_obj_wasm_call(Nfi, Acc))
    end,
    Un = xa_be_wasm_peep_narrow_unscale(After, A1),
    case (not (Un =:= nil orelse Un =:= [])) of
        true -> al_cons(al_nth(0, Un), al_nth(2, Un));
        false -> al_cons(After, A1)
    end.

%% Match compact `i64.const 7; i64.and; i64.const K; i64.{eq,ne}` (+ optional `i32.eqz`) -> `call __wasm_tagK_{eq,ne}`.
% local
xa_be_wasm_peep_tag_chk(Rest, StubM, Acc) ->
    case (al_null(maps:get(t1n, StubM, nil)) orelse
        (not ((is_list(Rest) andalso Rest =/= []) andalso
            (not al_pairp(al_car(Rest))) andalso
            (al_car(Rest) =:= 7)))) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Rest), nil),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 131))) of
                true -> nil;
                false ->
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case (not ((is_list(R2) andalso R2 =/= []) andalso
                        (not al_pairp(al_car(R2))) andalso
                        (al_car(R2) =:= 66) andalso
                        al_pairp(al_cdr(R2)) andalso
                        (not al_pairp(al_car(al_cdr(R2)))))) of
                        true -> nil;
                        false ->
                            K = al_car(al_cdr(R2)),
                            Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R2)), al_cdr(Sk2)),
                            R3 = al_car(Sk3),
                            case (not (((K =:= 1) orelse (K =:= 2) orelse (K =:= 5)) andalso
                                (is_list(R3) andalso R3 =/= []) andalso
                                (not al_pairp(al_car(R3))) andalso
                                ((al_car(R3) =:= 81) orelse (al_car(R3) =:= 82)))) of
                                true -> nil;
                                false ->
                                    Op3 = al_car(R3),
                                    Sk4 = xa_obj_wasm_pp_skip_dbg(al_cdr(R3), al_cdr(Sk3)),
                                    R4 = al_car(Sk4),
                                    Inv = ((is_list(R4) andalso R4 =/= []) andalso (not al_pairp(al_car(R4))) andalso (al_car(R4) =:= 69)),
                                    Eqp = case al_truthy(Inv) of
                                        true -> (Op3 =:= 82);
                                        false -> (Op3 =:= 81)
                                    end,
                                    Key = case (K =:= 1) of
                                        true -> case al_truthy(Eqp) of
                                            true -> t1e;
                                            false -> t1n
                                        end;
                                        false -> case (K =:= 5) of
                                            true -> case al_truthy(Eqp) of
                                                true -> t5e;
                                                false -> t5n
                                            end;
                                            false -> case al_truthy(Eqp) of
                                                true -> t2e;
                                                false -> t2n
                                            end
                                        end
                                    end,
                                    Fi = maps:get(Key, StubM, nil),
                                    After = case al_truthy(Inv) of
                                        true -> al_cdr(R4);
                                        false -> al_cdr(R3)
                                    end,
                                    Dbgs = case al_truthy(Inv) of
                                        true -> al_cdr(Sk4);
                                        false -> al_cdr(Sk3)
                                    end,
                                    al_cons(After, xa_obj_wasm_call(Fi, xa_obj_wasm_pp_revcat(lists:reverse(Dbgs), Acc)))
                            end
                    end
            end
    end.

%% Match compact `i64.const 5; i64.sub; call rt_w1d_vec_writable` -> `call __wasm_vec_wr`.
% local
xa_be_wasm_peep_vec_wr(Rest, StubM, Acc) ->
    Vw = maps:get('vec-wr', StubM, nil),
    case ((Vw =:= nil orelse Vw =:= []) orelse
        (not ((is_list(Rest) andalso Rest =/= []) andalso
            (not al_pairp(al_car(Rest))) andalso
            (al_car(Rest) =:= 5)))) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(al_cdr(Rest), nil),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 125))) of
                true -> nil;
                false ->
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 16)) of
                        true ->
                            Ul = xa_obj_wasm_pp_uleb(al_cdr(R2), 0, 1),
                            case (al_car(Ul) =:= al_car(Vw)) of
                                true -> al_cons(al_cdr(Ul), xa_obj_wasm_call(al_cdr(Vw), xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Sk2)), Acc)));
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Match either `local.tee v` (`34 v`) or `local.set v; local.get v` (`33 v; 32 v`) at head of `xs`: `(list v rest dbgs)` or nil.
% local
xa_be_wasm_match_tee(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_pairp(al_car(Xs))) of
        true -> nil;
        false -> case (al_car(Xs) =:= 34) of
            true -> U = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
            [al_car(U), al_cdr(U), nil];
            false -> case (al_car(Xs) =:= 33) of
                true -> U1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                Sk = xa_obj_wasm_pp_skip_dbg(al_cdr(U1), nil),
                R1 = al_car(Sk),
                case ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 32)) of
                    true ->
                        U2 = xa_obj_wasm_pp_uleb(al_cdr(R1), 0, 1),
                        case (al_car(U2) =:= al_car(U1)) of
                            true -> [al_car(U1), al_cdr(U2), al_cdr(Sk)];
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Match compact `tee A; i64.const 3; i64.shl; tee B; i64.const 3; i64.shr_s; lget A; i64.{eq,ne}` (+ optional `i32.eqz`)
%% -> `ltee A; call __wasm_shl3_{ok,ovf}; lset B` (`A` becomes dead and dropped by `pp-body-rw` when 1-use).
% local
xa_be_wasm_peep_shl3_chk(A, Rest, D0, StubM, Acc) ->
    case al_null(maps:get(sh3n, StubM, nil)) of
        true -> nil;
        false ->
            Sk1 = xa_obj_wasm_pp_skip_dbg(Rest, D0),
            R1 = al_car(Sk1),
            case (not ((is_list(R1) andalso R1 =/= []) andalso
                (not al_pairp(al_car(R1))) andalso
                (al_car(R1) =:= 66) andalso
                al_pairp(al_cdr(R1)) andalso
                (not al_pairp(al_car(al_cdr(R1)))) andalso
                (al_car(al_cdr(R1)) =:= 3))) of
                true -> nil;
                false ->
                    Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R1)), al_cdr(Sk1)),
                    R2 = al_car(Sk2),
                    case (not ((is_list(R2) andalso R2 =/= []) andalso
                        (not al_pairp(al_car(R2))) andalso
                        (al_car(R2) =:= 134))) of
                        true -> nil;
                        false ->
                            Sk3 = xa_obj_wasm_pp_skip_dbg(al_cdr(R2), al_cdr(Sk2)),
                            Tb = xa_be_wasm_match_tee(al_car(Sk3)),
                            case ((Tb =:= nil orelse Tb =:= []) orelse (al_nth(0, Tb) =:= A)) of
                                true -> nil;
                                false ->
                                    B = al_nth(0, Tb),
                                    Sk4 = xa_obj_wasm_pp_skip_dbg(al_nth(1, Tb), xa_append_fast(al_nth(2, Tb), al_cdr(Sk3))),
                                    R4 = al_car(Sk4),
                                    case (not ((is_list(R4) andalso R4 =/= []) andalso
                                        (not al_pairp(al_car(R4))) andalso
                                        (al_car(R4) =:= 66) andalso
                                        al_pairp(al_cdr(R4)) andalso
                                        (not al_pairp(al_car(al_cdr(R4)))) andalso
                                        (al_car(al_cdr(R4)) =:= 3))) of
                                        true -> nil;
                                        false ->
                                            Sk5 = xa_obj_wasm_pp_skip_dbg(al_cdr(al_cdr(R4)), al_cdr(Sk4)),
                                            R5 = al_car(Sk5),
                                            case (not ((is_list(R5) andalso R5 =/= []) andalso
                                                (not al_pairp(al_car(R5))) andalso
                                                (al_car(R5) =:= 135))) of
                                                true -> nil;
                                                false ->
                                                    Sk6 = xa_obj_wasm_pp_skip_dbg(al_cdr(R5), al_cdr(Sk5)),
                                                    R6 = al_car(Sk6),
                                                    case (not ((is_list(R6) andalso R6 =/= []) andalso (not al_pairp(al_car(R6))) andalso (al_car(R6) =:= 32))) of
                                                        true -> nil;
                                                        false ->
                                                            Ua = xa_obj_wasm_pp_uleb(al_cdr(R6), 0, 1),
                                                            Sk7 = case (al_car(Ua) =:= A) of
                                                                true -> xa_obj_wasm_pp_skip_dbg(al_cdr(Ua), al_cdr(Sk6));
                                                                false -> nil
                                                            end,
                                                            R7 = case (Sk7 =:= nil orelse Sk7 =:= []) of
                                                                true -> nil;
                                                                false -> al_car(Sk7)
                                                            end,
                                                            case ((is_list(R7) andalso R7 =/= []) andalso
                                                                (not al_pairp(al_car(R7))) andalso
                                                                ((al_car(R7) =:= 81) orelse (al_car(R7) =:= 82))) of
                                                                true ->
                                                                    Op7 = al_car(R7),
                                                                    Sk8 = xa_obj_wasm_pp_skip_dbg(al_cdr(R7), al_cdr(Sk7)),
                                                                    R8 = al_car(Sk8),
                                                                    Inv = ((is_list(R8) andalso R8 =/= []) andalso (not al_pairp(al_car(R8))) andalso (al_car(R8) =:= 69)),
                                                                    Eqp = case al_truthy(Inv) of
                                                                        true -> (Op7 =:= 82);
                                                                        false -> (Op7 =:= 81)
                                                                    end,
                                                                    Fi = maps:get(case al_truthy(Eqp) of
    true -> sh3e;
    false -> sh3n
end, StubM, nil),
                                                                    Dbgs = case al_truthy(Inv) of
                                                                        true -> al_cdr(Sk8);
                                                                        false -> al_cdr(Sk7)
                                                                    end,
                                                                    _Th1 = Acc,
                                                                    _Th2 = xa_obj_wasm_local_tee(A, _Th1),
                                                                    _Th3 = xa_obj_wasm_pp_revcat(lists:reverse(Dbgs), _Th2),
                                                                    _Th4 = xa_obj_wasm_call(Fi, _Th3),
                                                                    _Th5 = xa_obj_wasm_local_set(B, _Th4),
                                                                    al_cons(case al_truthy(Inv) of
    true -> al_cdr(R8);
    false -> al_cdr(R7)
end, _Th5);
                                                                false -> nil
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Pre-pp pass rewriting compact signed-load, void-prologue, tag-check (outside loops/rt), shl3-ovf, and vec-writable stubs.
% local
xa_be_wasm_peep_stub_loop(Xs, StubM, OutlP, Cstk, Ldepth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_peep_stub_loop(al_cdr(Xs), StubM, OutlP, Cstk, Ldepth, al_cons(al_car(Xs), Acc));
            false -> case (al_car(Xs) =:= 16) of
                true -> Ul = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                Ent = maps:get(al_car(Ul), StubM, nil),
                case ((not (Ent =:= nil orelse Ent =:= [])) andalso
                    ((al_car(Ent) =:= ld8) orelse (al_car(Ent) =:= ld32))) of
                    true -> M = xa_be_wasm_peep_stub_call(al_car(Ul), Ent, al_cdr(Ul), Acc),
                    xa_be_wasm_peep_stub_loop(al_car(M), StubM, OutlP, Cstk, Ldepth, al_cdr(M));
                    false -> case ((not (Ent =:= nil orelse Ent =:= [])) andalso (al_car(Ent) =:= rpair)) of
                        true -> M_1 = xa_be_wasm_peep_rslot_pair(Ent, al_cdr(Ul), Acc),
                        case (not (M_1 =:= nil orelse M_1 =:= [])) of
                            true -> xa_be_wasm_peep_stub_loop(al_car(M_1), StubM, OutlP, Cstk, Ldepth, al_cdr(M_1));
                            false -> xa_be_wasm_peep_stub_loop(al_cdr(Ul), StubM, OutlP, Cstk, Ldepth, xa_obj_wasm_call(al_car(Ul), Acc))
                        end;
                        false -> case ((not (Ent =:= nil orelse Ent =:= [])) andalso (al_car(Ent) =:= wpair)) of
                            true -> M_2 = xa_be_wasm_peep_wslot_pair(Ent, al_cdr(Ul), Acc),
                            case (not (M_2 =:= nil orelse M_2 =:= [])) of
                                true -> xa_be_wasm_peep_stub_loop(al_car(M_2), StubM, OutlP, Cstk, Ldepth, al_cdr(M_2));
                                false -> xa_be_wasm_peep_stub_loop(al_cdr(Ul), StubM, OutlP, Cstk, Ldepth, xa_obj_wasm_call(al_car(Ul), Acc))
                            end;
                            false -> case ((not (Ent =:= nil orelse Ent =:= [])) andalso
                                (al_car(Ent) =:= pro) andalso
                                (not al_null(al_cdr(Ent)))) of
                                true -> Sk = xa_obj_wasm_pp_skip_dbg(al_cdr(Ul), nil),
                                R1 = al_car(Sk),
                                case ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 26)) of
                                    true ->
                                        xa_be_wasm_peep_stub_loop(
                                            al_cdr(R1),
                                            StubM,
                                            OutlP,
                                            Cstk,
                                            Ldepth,
                                            xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Sk)), xa_obj_wasm_call(al_cdr(Ent), Acc))
                                        );
                                    false -> xa_be_wasm_peep_stub_loop(al_cdr(Ul), StubM, OutlP, Cstk, Ldepth, xa_obj_wasm_call(al_car(Ul), Acc))
                                end;
                                false -> Cp = xa_obj_wasm_pp_copy_imm(16, al_cdr(Xs), al_cons(16, Acc)),
                                xa_be_wasm_peep_stub_loop(al_car(Cp), StubM, OutlP, Cstk, Ldepth, al_cdr(Cp))
                            end
                        end
                    end
                end;
                false -> case ((al_car(Xs) =:= 33) orelse (al_car(Xs) =:= 34)) of
                    true -> Ta = case (al_truthy(OutlP) andalso (Ldepth =:= 0)) of
                        true -> xa_be_wasm_match_tee(Xs);
                        false -> nil
                    end,
                    M_3 = case (Ta =:= nil orelse Ta =:= []) of
                        true -> nil;
                        false -> xa_be_wasm_peep_shl3_chk(al_nth(0, Ta), al_nth(1, Ta), al_nth(2, Ta), StubM, Acc)
                    end,
                    case (not (M_3 =:= nil orelse M_3 =:= [])) of
                        true -> xa_be_wasm_peep_stub_loop(al_car(M_3), StubM, OutlP, Cstk, Ldepth, al_cdr(M_3));
                        false ->
                            Cp_1 = xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), al_cons(al_car(Xs), Acc)),
                            xa_be_wasm_peep_stub_loop(al_car(Cp_1), StubM, OutlP, Cstk, Ldepth, al_cdr(Cp_1))
                    end;
                    false -> case (al_car(Xs) =:= 66) of
                        true -> M_4 = case case (al_truthy(OutlP) andalso (Ldepth =:= 0)) of
                            true -> xa_be_wasm_peep_tag_chk(al_cdr(Xs), StubM, Acc);
                            false -> nil
                        end of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_be_wasm_peep_vec_wr(al_cdr(Xs), StubM, Acc)
                        end,
                        case (not (M_4 =:= nil orelse M_4 =:= [])) of
                            true -> xa_be_wasm_peep_stub_loop(al_car(M_4), StubM, OutlP, Cstk, Ldepth, al_cdr(M_4));
                            false ->
                                Cp_2 = xa_obj_wasm_pp_copy_imm(66, al_cdr(Xs), al_cons(66, Acc)),
                                xa_be_wasm_peep_stub_loop(al_car(Cp_2), StubM, OutlP, Cstk, Ldepth, al_cdr(Cp_2))
                        end;
                        false -> Op = al_car(Xs),
                        Cp_3 = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), al_cons(Op, Acc)),
                        Cstk2 = case (Op =:= 3) of
                            true -> al_cons(true, Cstk);
                            false -> case ((Op =:= 2) orelse (Op =:= 4) orelse (Op =:= 6)) of
                                true -> al_cons(nil, Cstk);
                                false -> case ((Op =:= 11) orelse (Op =:= 24)) of
                                    true -> case (is_list(Cstk) andalso Cstk =/= []) of
                                        true -> al_cdr(Cstk);
                                        false -> nil
                                    end;
                                    false -> Cstk
                                end
                            end
                        end,
                        Ld2 = case (Op =:= 3) of
                            true -> al_wrap((Ldepth + 1));
                            false -> case (((Op =:= 11) orelse (Op =:= 24)) andalso
                                (is_list(Cstk) andalso Cstk =/= []) andalso
                                al_truthy(al_car(Cstk))) of
                                true -> al_wrap((Ldepth - 1));
                                false -> Ldepth
                            end
                        end,
                        xa_be_wasm_peep_stub_loop(al_car(Cp_3), StubM, OutlP, Cstk2, Ld2, al_cdr(Cp_3))
                    end
                end
            end
        end
    end.

%% Run compact narrow-load / void-pro / tag-check / shl3 stub peephole on resolved forward body `xs`.
xa_be_wasm_peep_stub_loads(Xs, StubM, OutlP) ->
    case ((StubM =:= nil orelse StubM =:= []) orelse (al_len(StubM) =:= 0)) of
        true -> Xs;
        false -> xa_be_wasm_peep_stub_loop(Xs, StubM, OutlP, nil, 0, nil)
    end.

%% Drop pure-push + non-trapping unary op + `drop` (preserving `(dbg src)` markers), or return nil.
xa_be_wasm_peep_push_drop(After, Acc) ->
    Sk1 = xa_obj_wasm_pp_skip_dbg(After, Acc),
    R1 = al_car(Sk1),
    case (not ((is_list(R1) andalso R1 =/= []) andalso
        (not al_pairp(al_car(R1))) andalso
        al_truthy(begin
            U = al_car(R1),
            ((U =:= 69) orelse
                (U =:= 80) orelse
                (U =:= 167) orelse
                (U =:= 172) orelse
                (U =:= 173) orelse
                (U =:= 194) orelse
                (U =:= 195) orelse
                (U =:= 196))
        end))) of
        true -> nil;
        false ->
            Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), al_cdr(Sk1)),
            R2 = al_car(Sk2),
            case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 26)) of
                true -> al_cons(al_cdr(R2), al_cdr(Sk2));
                false -> nil
            end
    end.

%% Scan entry prefix (walking through leading unconditional `block <bt>` openers) for immutable-param copies.
% local
xa_be_wasm_cf_entry_imm(Xs, Np, Sc, Tc, Seen, Imm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Imm;
        false -> case al_pairp(al_car(Xs)) of
            true -> case (al_car(al_car(Xs)) =:= dbg) of
                true -> xa_be_wasm_cf_entry_imm(al_cdr(Xs), Np, Sc, Tc, Seen, Imm);
                false -> Imm
            end;
            false -> case (al_car(Xs) =:= 2) of
                true -> Cp = xa_obj_wasm_pp_copy_imm(2, al_cdr(Xs), nil),
                xa_be_wasm_cf_entry_imm(al_car(Cp), Np, Sc, Tc, Seen, Imm);
                false -> case al_truthy(xa_obj_wasm_pp_copy_barrier_p(al_car(Xs))) of
                    true -> Imm;
                    false -> case (al_car(Xs) =:= 32) of
                        true -> R1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                        V = al_car(R1),
                        Sk = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), nil),
                        R2 = al_car(Sk),
                        case ((is_list(R2) andalso R2 =/= []) andalso (not al_pairp(al_car(R2))) andalso (al_car(R2) =:= 33)) of
                            true ->
                                D1 = xa_obj_wasm_pp_uleb(al_cdr(R2), 0, 1),
                                D = al_car(D1),
                                U0 = maps:get(V, Imm, nil),
                                U = case (U0 =:= nil orelse U0 =:= []) of
                                    true -> V;
                                    false -> U0
                                end,
                                case ((D >= Np) andalso
                                    (not (D =:= U)) andalso
                                    (maps:get(D, Sc, nil) =:= 1) andalso
                                    al_null(maps:get(D, Tc, nil)) andalso
                                    al_null(maps:get(D, Seen, nil)) andalso
                                    al_null(maps:get(U, Sc, nil)) andalso
                                    al_null(maps:get(U, Tc, nil))) of
                                    true -> xa_be_wasm_cf_entry_imm(al_cdr(D1), Np, Sc, Tc, al_put(Seen, V, true), al_put(Imm, D, U));
                                    false -> xa_be_wasm_cf_entry_imm(al_cdr(D1), Np, Sc, Tc, al_put(Seen, V, true), Imm)
                                end;
                            false -> xa_be_wasm_cf_entry_imm(al_cdr(R1), Np, Sc, Tc, al_put(Seen, V, true), Imm)
                        end;
                        false -> Cp_1 = xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil),
                        xa_be_wasm_cf_entry_imm(al_car(Cp_1), Np, Sc, Tc, Seen, Imm)
                    end
                end
            end
        end
    end.

%% Invalidate all straight-line copy entries whose key or source equals written local `w`.
% local
xa_be_wasm_cf_kill(Ks, W, Av) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Av;
        false -> case ((al_car(Ks) =:= W) orelse (maps:get(al_car(Ks), Av, nil) =:= W)) of
            true -> xa_be_wasm_cf_kill(al_cdr(Ks), W, maps:remove(al_car(Ks), Av));
            false -> xa_be_wasm_cf_kill(al_cdr(Ks), W, Av)
        end
    end.

%% Forward straight-line local copies (including across `call`) and entry-prefix immutable-parameter aliases.
% local
xa_be_wasm_cf_rw(Xs, Imm, Av, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_be_wasm_cf_rw(al_cdr(Xs), Imm, Av, al_cons(al_car(Xs), Acc));
            false -> case (al_car(Xs) =:= 32) of
                true -> R1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                V = al_car(R1),
                U0 = begin
                    H = maps:get(V, Imm, nil),
                    case (H =:= nil orelse H =:= []) of
                        true -> V;
                        false -> H
                    end
                end,
                U = begin
                    H_1 = maps:get(U0, Av, nil),
                    case (H_1 =:= nil orelse H_1 =:= []) of
                        true -> U0;
                        false -> H_1
                    end
                end,
                Sk = xa_obj_wasm_pp_skip_dbg(al_cdr(R1), nil),
                R2 = al_car(Sk),
                case ((is_list(R2) andalso R2 =/= []) andalso
                    (not al_pairp(al_car(R2))) andalso
                    ((al_car(R2) =:= 33) orelse (al_car(R2) =:= 34))) of
                    true ->
                        Op2 = al_car(R2),
                        D1 = xa_obj_wasm_pp_uleb(al_cdr(R2), 0, 1),
                        D = al_car(D1),
                        Da = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk)), Acc),
                        case (D =:= U) of
                            true ->
                                xa_be_wasm_cf_rw(
                                    al_cdr(D1),
                                    Imm,
                                    Av,
                                    case (Op2 =:= 33) of
                                        true -> Da;
                                        false -> xa_obj_wasm_local_get(U, Da)
                                    end
                                );
                            false ->
                                Av1 = al_put(xa_be_wasm_cf_kill(maps:keys(Av), D, Av), D, U),
                                A1 = xa_obj_wasm_op_u(
                                    Op2,
                                    D,
                                    xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Sk)), xa_obj_wasm_local_get(U, Acc))
                                ),
                                xa_be_wasm_cf_rw(al_cdr(D1), Imm, Av1, A1)
                        end;
                    false -> xa_be_wasm_cf_rw(al_cdr(R1), Imm, Av, xa_obj_wasm_local_get(U, Acc))
                end;
                false -> case ((al_car(Xs) =:= 33) orelse (al_car(Xs) =:= 34)) of
                    true -> R1_1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                    Av1_1 = xa_be_wasm_cf_kill(maps:keys(Av), al_car(R1_1), Av),
                    xa_be_wasm_cf_rw(al_cdr(R1_1), Imm, Av1_1, xa_obj_wasm_op_u(al_car(Xs), al_car(R1_1), Acc));
                    false -> Op = al_car(Xs),
                    Cp = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), al_cons(Op, Acc)),
                    Av1_2 = case al_truthy(xa_obj_wasm_pp_copy_barrier_p(Op)) of
                        true -> #{};
                        false -> Av
                    end,
                    xa_be_wasm_cf_rw(al_car(Cp), Imm, Av1_2, al_cdr(Cp))
                end
            end
        end
    end.

%% Entry-prefix immutable-param copy propagation and straight-line basic-block copy forwarding (pre-pp).
xa_be_wasm_peep_copy_fwd(Xs, Np) ->
    Cnt = xa_be_wasm_peep_count(Xs, #{}, #{}, #{}),
    Imm = xa_be_wasm_cf_entry_imm(Xs, Np, al_nth(1, Cnt), al_nth(2, Cnt), #{}, #{}),
    xa_be_wasm_cf_rw(Xs, Imm, #{}, nil).

%% Swapped-operand equivalent for integer commutative/flippable binops and NaN-exact float comparisons, or -1.
% local
xa_be_wasm_pcp_swap_op(Op) ->
    I = xa_obj_wasm_pp_swap_binop(Op),
    case (I >= 0) of
        true -> I;
        false -> case ((Op =:= 91) orelse (Op =:= 92) orelse (Op =:= 97) orelse (Op =:= 98)) of
            true -> Op;
            false -> case ((Op =:= 93) orelse (Op =:= 95) orelse (Op =:= 99) orelse (Op =:= 101)) of
                true -> al_wrap((Op + 1));
                false -> case ((Op =:= 94) orelse (Op =:= 96) orelse (Op =:= 100) orelse (Op =:= 102)) of
                    true -> al_wrap((Op - 1));
                    false -> -1
                end
            end
        end
    end.

%% Count `(loc 32 v)` reads across post-coloring forward stream `xs`.
% local
xa_be_wasm_pcp_gcnt(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> case al_pairp(al_car(Xs)) of
            true -> X = al_car(Xs),
            xa_be_wasm_pcp_gcnt(
                al_cdr(Xs),
                case ((al_car(X) =:= loc) andalso (al_nth(1, X) =:= 32)) of
                    true -> xa_obj_wasm_pp_inc(M, al_nth(2, X));
                    false -> M
                end
            );
            false -> xa_be_wasm_pcp_gcnt(al_car(xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil)), M)
        end
    end.

%% Match one non-writing, non-branching +1 stack push in post-coloring stream `xs` (not reading `x`): `(rest . rev)`.
% local
xa_be_wasm_pcp_push(Xs, X, StubM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            It = al_car(Xs),
            case (is_list(It) andalso It =/= []) of
                true -> case ((al_car(It) =:= loc) andalso (al_nth(1, It) =:= 32) andalso (not (al_nth(2, It) =:= X))) of
                    true -> [al_cdr(Xs) | [It]];
                    false -> case ((al_car(It) =:= call) andalso
                        (al_nth(1, It) =:= 16) andalso
                        (not (StubM =:= nil orelse StubM =:= [])) andalso
                        al_truthy(begin
                            E = maps:get(al_nth(2, It), StubM, nil),
                            ((is_list(E) andalso E =/= []) andalso ((al_car(E) =:= rslot) orelse (al_car(E) =:= rpair)))
                        end)) of
                        true -> [al_cdr(Xs) | [It]];
                        false -> nil
                    end
                end;
                false -> case (It =:= 65) of
                    true -> Cp = xa_obj_wasm_pp_copy_imm(65, al_cdr(Xs), [65]),
                    Nx = xa_be_wasm_pcp_next(al_car(Cp), nil),
                    case ((not (Nx =:= nil orelse Nx =:= [])) andalso
                        (not al_pairp(al_car(al_car(Nx)))) andalso
                        (al_car(al_car(Nx)) >= 40) andalso
                        (al_car(al_car(Nx)) =< 53)) of
                        true ->
                            Lop = al_car(al_car(Nx)),
                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx)), al_cdr(Cp)),
                            Cp2 = xa_obj_wasm_pp_copy_imm(Lop, al_cdr(al_car(Nx)), al_cons(Lop, A1)),
                            al_cons(al_car(Cp2), al_cdr(Cp2));
                        false -> al_cons(al_car(Cp), al_cdr(Cp))
                    end;
                    false -> case ((It =:= 66) orelse (It =:= 67) orelse (It =:= 68) orelse (It =:= 35)) of
                        true -> Cp_1 = xa_obj_wasm_pp_copy_imm(It, al_cdr(Xs), [It]),
                        al_cons(al_car(Cp_1), al_cdr(Cp_1));
                        false -> nil
                    end
                end
            end
    end.

%% Match `(loc 33 x); <push>; (loc 32 x); <swap-op>` in post-coloring stream: drop `set` when 1-use, else `tee`.
% local
xa_be_wasm_pcp_spg(Rest, X, Np, Gcnt, StubM, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(Rest, nil),
    case (Nx1 =:= nil orelse Nx1 =:= []) of
        true -> nil;
        false ->
            P = xa_be_wasm_pcp_push(al_car(Nx1), X, StubM),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false ->
                    Nx2 = xa_be_wasm_pcp_next(al_car(P), nil),
                    case (not ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                        al_pairp(al_car(al_car(Nx2))) andalso
                        (al_car(al_car(al_car(Nx2))) =:= loc) andalso
                        (al_nth(1, al_car(al_car(Nx2))) =:= 32) andalso
                        (al_nth(2, al_car(al_car(Nx2))) =:= X))) of
                        true -> nil;
                        false ->
                            Nx3 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx2)), nil),
                            case (not ((not (Nx3 =:= nil orelse Nx3 =:= [])) andalso (not al_pairp(al_car(al_car(Nx3)))))) of
                                true -> nil;
                                false ->
                                    Sw = xa_be_wasm_pcp_swap_op(al_car(al_car(Nx3))),
                                    case (Sw < 0) of
                                        true -> nil;
                                        false ->
                                            A0 = case ((X >= Np) andalso (maps:get(X, Gcnt, nil) =:= 1)) of
                                                true -> Acc;
                                                false -> al_cons([loc, 34, X], Acc)
                                            end,
                                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), A0),
                                            A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(P)), A1),
                                            A3 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), A2),
                                            A4 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx3)), A3),
                                            [al_cdr(al_car(Nx3)) | al_cons(Sw, A4)]
                                    end
                            end
                    end
            end
    end.

%% Match `(const K); (loc 33 A); (const K); (loc 33 B)` -> `(const K); (loc 34 A); (loc 33 B)`.
% local
xa_be_wasm_pcp_dup_const(Op, Rest, Acc) ->
    Cp1 = xa_obj_wasm_pp_copy_imm(Op, Rest, [Op]),
    Nx1 = xa_be_wasm_pcp_next(al_car(Cp1), nil),
    case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
        al_pairp(al_car(al_car(Nx1))) andalso
        (al_car(al_car(al_car(Nx1))) =:= loc) andalso
        (al_nth(1, al_car(al_car(Nx1))) =:= 33))) of
        true -> nil;
        false ->
            A = al_nth(2, al_car(al_car(Nx1))),
            Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
            case (not ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                (not al_pairp(al_car(al_car(Nx2)))) andalso
                (al_car(al_car(Nx2)) =:= Op))) of
                true -> nil;
                false ->
                    Cp2 = xa_obj_wasm_pp_copy_imm(Op, al_cdr(al_car(Nx2)), [Op]),
                    Nx3 = case (al_cdr(Cp1) =:= al_cdr(Cp2)) of
                        true -> xa_be_wasm_pcp_next(al_car(Cp2), nil);
                        false -> nil
                    end,
                    case ((not (Nx3 =:= nil orelse Nx3 =:= [])) andalso
                        al_pairp(al_car(al_car(Nx3))) andalso
                        (al_car(al_car(al_car(Nx3))) =:= loc) andalso
                        (al_nth(1, al_car(al_car(Nx3))) =:= 33)) of
                        true ->
                            B = al_nth(2, al_car(al_car(Nx3))),
                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Cp1)), Acc),
                            A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), A1),
                            A3 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), al_cons([loc, 34, A], A2)),
                            A4 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx3)), A3),
                            [al_cdr(al_car(Nx3)) | al_cons([loc, 33, B], A4)];
                        false -> nil
                    end
            end
    end.

%% Match `(loc 34 A); (loc 33 B); (loc 32 A|B)` -> `(loc 34 B); (loc 34 A)` or `(loc 34 A); (loc 34 B)`.
% local
xa_be_wasm_pcp_tee_set_get(A, Rest, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(Rest, nil),
    case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
        al_pairp(al_car(al_car(Nx1))) andalso
        (al_car(al_car(al_car(Nx1))) =:= loc) andalso
        (al_nth(1, al_car(al_car(Nx1))) =:= 33))) of
        true -> nil;
        false ->
            B = al_nth(2, al_car(al_car(Nx1))),
            Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
            case (not ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                al_pairp(al_car(al_car(Nx2))) andalso
                (al_car(al_car(al_car(Nx2))) =:= loc) andalso
                (al_nth(1, al_car(al_car(Nx2))) =:= 32))) of
                true -> nil;
                false ->
                    C = al_nth(2, al_car(al_car(Nx2))),
                    case ((C =:= A) andalso (not (A =:= B))) of
                        true -> A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), al_cons([loc, 34, B], Acc)),
                        A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), al_cons([loc, 34, A], A1)),
                        al_cons(al_cdr(al_car(Nx2)), A2);
                        false -> case (C =:= B) of
                            true -> A1_1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), al_cons([loc, 34, A], Acc)),
                            A2_1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), al_cons([loc, 34, B], A1_1)),
                            al_cons(al_cdr(al_car(Nx2)), A2_1);
                            false -> nil
                        end
                    end
            end
    end.

%% Match `(loc 32 S); (loc 33 A); (loc 32 S); (loc 33 B)` (`A != S`) -> `(loc 32 S); (loc 34 A); (loc 33 B)`.
% local
xa_be_wasm_pcp_dup_get(S, Rest, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(Rest, nil),
    case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
        al_pairp(al_car(al_car(Nx1))) andalso
        (al_car(al_car(al_car(Nx1))) =:= loc) andalso
        (al_nth(1, al_car(al_car(Nx1))) =:= 33) andalso
        (not (al_nth(2, al_car(al_car(Nx1))) =:= S)))) of
        true -> nil;
        false ->
            A = al_nth(2, al_car(al_car(Nx1))),
            Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
            case (not ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                al_pairp(al_car(al_car(Nx2))) andalso
                (al_car(al_car(al_car(Nx2))) =:= loc) andalso
                (al_nth(1, al_car(al_car(Nx2))) =:= 32) andalso
                (al_nth(2, al_car(al_car(Nx2))) =:= S))) of
                true -> nil;
                false ->
                    Nx3 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx2)), nil),
                    case ((not (Nx3 =:= nil orelse Nx3 =:= [])) andalso
                        al_pairp(al_car(al_car(Nx3))) andalso
                        (al_car(al_car(al_car(Nx3))) =:= loc) andalso
                        (al_nth(1, al_car(al_car(Nx3))) =:= 33)) of
                        true ->
                            B = al_nth(2, al_car(al_car(Nx3))),
                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), al_cons([loc, 32, S], Acc)),
                            A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), al_cons([loc, 34, A], A1)),
                            A3 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx3)), A2),
                            [al_cdr(al_car(Nx3)) | al_cons([loc, 33, B], A3)];
                        false -> nil
                    end
            end
    end.

%% Match surviving `i64.const 0; i64.ne` (`66 0 82`) -> `i64.eqz; i32.eqz` (or `i64.eqz` when followed by `i32.eqz`).
% local
xa_be_wasm_pcp_i64ne0(Rest, Acc) ->
    case (not ((is_list(Rest) andalso Rest =/= []) andalso
        (not al_pairp(al_car(Rest))) andalso
        (al_car(Rest) =:= 0))) of
        true -> nil;
        false ->
            Nx1 = xa_be_wasm_pcp_next(al_cdr(Rest), nil),
            case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
                (not al_pairp(al_car(al_car(Nx1)))) andalso
                (al_car(al_car(Nx1)) =:= 82))) of
                true -> nil;
                false ->
                    A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), al_cons(80, Acc)),
                    Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
                    case ((not (Nx2 =:= nil orelse Nx2 =:= [])) andalso
                        (not al_pairp(al_car(al_car(Nx2)))) andalso
                        (al_car(al_car(Nx2)) =:= 69)) of
                        true -> al_cons(al_cdr(al_car(Nx2)), xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), A1));
                        false -> [al_cdr(al_car(Nx1)) | al_cons(69, A1)]
                    end
            end
    end.

%% Match 0-arity pure producer `p-rev` followed by `(loc 33 X); <push Y>; (loc 32 X)` (`X >= np`, 1-use) -> `<push Y>; p-rev`.
% local
xa_be_wasm_pcp_sink_set(PRev, After, Np, Gcnt, StubM, Acc) ->
    Nx1 = xa_be_wasm_pcp_next(After, nil),
    case (not ((not (Nx1 =:= nil orelse Nx1 =:= [])) andalso
        al_pairp(al_car(al_car(Nx1))) andalso
        (al_car(al_car(al_car(Nx1))) =:= loc) andalso
        (al_nth(1, al_car(al_car(Nx1))) =:= 33))) of
        true -> nil;
        false ->
            X = al_nth(2, al_car(al_car(Nx1))),
            case (not ((X >= Np) andalso (maps:get(X, Gcnt, nil) =:= 1))) of
                true -> nil;
                false ->
                    Nx2 = xa_be_wasm_pcp_next(al_cdr(al_car(Nx1)), nil),
                    case (Nx2 =:= nil orelse Nx2 =:= []) of
                        true -> nil;
                        false ->
                            Py = xa_be_wasm_pcp_push(al_car(Nx2), X, StubM),
                            case (Py =:= nil orelse Py =:= []) of
                                true -> nil;
                                false ->
                                    Nx3 = xa_be_wasm_pcp_next(al_car(Py), nil),
                                    case ((not (Nx3 =:= nil orelse Nx3 =:= [])) andalso
                                        al_pairp(al_car(al_car(Nx3))) andalso
                                        (al_car(al_car(al_car(Nx3))) =:= loc) andalso
                                        (al_nth(1, al_car(al_car(Nx3))) =:= 32) andalso
                                        (al_nth(2, al_car(al_car(Nx3))) =:= X)) of
                                        true ->
                                            A1 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx1)), Acc),
                                            A2 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx2)), A1),
                                            A3 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Py)), A2),
                                            A4 = xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Nx3)), A3),
                                            al_cons(al_cdr(al_car(Nx3)), xa_be_wasm_pcp_emit_dbg(lists:reverse(PRev), A4));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Single pass of extended post-coloring peepholes over forward `(loc/call/dbg/byte)` stream `xs`.
% local
xa_be_wasm_pcp_ext_pass(Xs, Np, Gcnt, StubM, Cstk, Acc, Chg) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, Chg);
        false ->
            X = al_car(Xs),
            case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= loc) of
                    true ->
                        Op = al_nth(1, X),
                        V = al_nth(2, X),
                        M = case (Op =:= 34) of
                            true -> xa_be_wasm_pcp_tee_set_get(V, al_cdr(Xs), Acc);
                            false -> case (Op =:= 33) of
                                true -> xa_be_wasm_pcp_spg(al_cdr(Xs), V, Np, Gcnt, StubM, Acc);
                                false -> case (Op =:= 32) of
                                    true -> case xa_be_wasm_pcp_dup_get(V, al_cdr(Xs), Acc) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            case xa_be_wasm_pcp_sink_set([X], al_cdr(Xs), Np, Gcnt, StubM, Acc) of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    xa_be_wasm_pcp_sink2([X], al_cdr(Xs), Np, Gcnt, StubM, Acc)
                                            end
                                    end;
                                    false -> nil
                                end
                            end
                        end,
                        case (not (M =:= nil orelse M =:= [])) of
                            true -> xa_be_wasm_pcp_ext_pass(al_car(M), Np, Gcnt, StubM, Cstk, al_cdr(M), true);
                            false -> xa_be_wasm_pcp_ext_pass(al_cdr(Xs), Np, Gcnt, StubM, Cstk, al_cons(X, Acc), Chg)
                        end;
                    false -> xa_be_wasm_pcp_ext_pass(al_cdr(Xs), Np, Gcnt, StubM, Cstk, al_cons(X, Acc), Chg)
                end;
                false -> case ((X =:= 65) orelse (X =:= 66)) of
                    true -> Cp0 = xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), [X]),
                    M_1 = case case (X =:= 66) of
                        true -> xa_be_wasm_pcp_i64ne0(al_cdr(Xs), Acc);
                        false -> nil
                    end of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_be_wasm_pcp_dup_const(X, al_cdr(Xs), Acc) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xa_be_wasm_pcp_sink_set(al_cdr(Cp0), al_car(Cp0), Np, Gcnt, StubM, Acc) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            xa_be_wasm_pcp_sink2(al_cdr(Cp0), al_car(Cp0), Np, Gcnt, StubM, Acc)
                                    end
                            end
                    end,
                    case (not (M_1 =:= nil orelse M_1 =:= [])) of
                        true -> xa_be_wasm_pcp_ext_pass(al_car(M_1), Np, Gcnt, StubM, Cstk, al_cdr(M_1), true);
                        false ->
                            xa_be_wasm_pcp_ext_pass(
                                al_car(Cp0),
                                Np,
                                Gcnt,
                                StubM,
                                Cstk,
                                xa_be_wasm_pcp_emit_dbg(lists:reverse(al_cdr(Cp0)), Acc),
                                Chg
                            )
                    end;
                    false -> case (X =:= 69) of
                        true -> M_2 = xa_be_wasm_pcp_eqz(al_cdr(Xs), Cstk, Acc),
                        case (not (M_2 =:= nil orelse M_2 =:= [])) of
                            true -> xa_be_wasm_pcp_ext_pass(al_car(M_2), Np, Gcnt, StubM, Cstk, al_cdr(M_2), true);
                            false -> xa_be_wasm_pcp_ext_pass(al_cdr(Xs), Np, Gcnt, StubM, Cstk, al_cons(69, Acc), Chg)
                        end;
                        false -> case (X =:= 167) of
                            true -> M_3 = xa_be_wasm_peep_wrap_ext(al_cdr(Xs), Acc),
                            case (not (M_3 =:= nil orelse M_3 =:= [])) of
                                true -> xa_be_wasm_pcp_ext_pass(al_nth(0, M_3), Np, Gcnt, StubM, Cstk, al_nth(2, M_3), true);
                                false -> xa_be_wasm_pcp_ext_pass(al_cdr(Xs), Np, Gcnt, StubM, Cstk, al_cons(167, Acc), Chg)
                            end;
                            false -> Cp = xa_obj_wasm_pp_copy_imm(X, al_cdr(Xs), al_cons(X, Acc)),
                            Cstk2 = case (X =:= 2) of
                                true -> al_cons(case (al_pairp(al_cdr(Xs)) andalso
    (not al_pairp(al_car(al_cdr(Xs)))) andalso
    (al_car(al_cdr(Xs)) =:= 64)) of
    true -> 0;
    false -> 2
end, Cstk);
                                false -> case (X =:= 3) of
                                    true -> al_cons(case (al_pairp(al_cdr(Xs)) andalso
    (not al_pairp(al_car(al_cdr(Xs)))) andalso
    (al_car(al_cdr(Xs)) =:= 64)) of
    true -> 1;
    false -> 2
end, Cstk);
                                    false -> case ((X =:= 4) orelse (X =:= 6)) of
                                        true -> al_cons(2, Cstk);
                                        false -> case ((X =:= 11) orelse (X =:= 24)) of
                                            true -> case (is_list(Cstk) andalso Cstk =/= []) of
                                                true -> al_cdr(Cstk);
                                                false -> nil
                                            end;
                                            false -> Cstk
                                        end
                                    end
                                end
                            end,
                            xa_be_wasm_pcp_ext_pass(al_car(Cp), Np, Gcnt, StubM, Cstk2, al_cdr(Cp), Chg)
                        end
                    end
                end
            end
    end.

%% Fixpoint driver for extended post-coloring peepholes on reversed `crev`.
% local
xa_be_wasm_pcp_ext_fix(Crev, Np, StubM, Fuel) ->
    case (Fuel =< 0) of
        true -> Crev;
        false ->
            Fwd = lists:reverse(Crev),
            Gcnt = xa_be_wasm_pcp_gcnt(Fwd, #{}),
            R = xa_be_wasm_pcp_ext_pass(Fwd, Np, Gcnt, StubM, nil, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> al_car(R);
                false -> xa_be_wasm_pcp_ext_fix(xa_be_wasm_post_color_peep(al_car(R)), Np, StubM, al_wrap((Fuel - 1)))
            end
    end.

%% Run extended post-coloring peepholes (tee-set-get, duplicate const/get stores, generalized spg, i64ne0) on `crev`.
xa_be_wasm_pcp_ext(Crev, Np, StubM) ->
    xa_be_wasm_pcp_ext_fix(Crev, Np, StubM, 4).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

