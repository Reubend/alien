% [Alien pure view (erlang) | 209 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xa_obj_wasm_i32/0, xa_obj_wasm_i64/0, xa_obj_wasm_f32/0, xa_obj_wasm_f64/0, xa_obj_wasm_bt_void/0, xa_obj_wasm_b/2, xa_obj_wasm_bs/2, xa_obj_wasm_uleb/2, xa_obj_wasm_uleb_loop/2, xa_obj_wasm_sleb/2, xa_obj_wasm_norm_i64/1, xa_obj_wasm_norm_i32/1, xa_obj_wasm_le/3, xa_obj_wasm_name/2, xa_obj_wasm_str_bytes/4, xa_obj_wasm_fwd/2, xa_obj_wasm_len/1, xa_obj_wasm_len_loop/2, xa_obj_wasm_rev/1, xa_obj_wasm_op/2, xa_obj_wasm_op_u/3, xa_obj_wasm_op_uu/4, xa_obj_wasm_i32_const/2, xa_obj_wasm_i64_const/2, xa_obj_wasm_f64_const_bits/2, xa_obj_wasm_f32_const_bits/2, xa_obj_wasm_local_get/2, xa_obj_wasm_local_set/2, xa_obj_wasm_local_tee/2, xa_obj_wasm_global_get/2, xa_obj_wasm_global_set/2, xa_obj_wasm_call/2, xa_obj_wasm_return_call/2, xa_obj_wasm_call_indirect/2, xa_obj_wasm_return_call_indirect/2, xa_obj_wasm_br/2, xa_obj_wasm_br_if/2, xa_obj_wasm_br_table/3, xa_obj_wasm_br_table_loop/2, xa_obj_wasm_block/2, xa_obj_wasm_loop/2, xa_obj_wasm_if/2, xa_obj_wasm_else/1, xa_obj_wasm_end/1, xa_obj_wasm_return/1, xa_obj_wasm_unreachable/1, xa_obj_wasm_drop/1, xa_obj_wasm_select/1, xa_obj_wasm_mem/4, xa_obj_wasm_memory_size/1, xa_obj_wasm_memory_grow/1, xa_obj_wasm_fc/2, xa_obj_wasm_simd/2, xa_obj_wasm_simd_lane/3, xa_obj_wasm_simd_bytes/3, xa_obj_wasm_memory_copy/1, xa_obj_wasm_memory_fill/1, xa_obj_wasm_try/2, xa_obj_wasm_catch/2, xa_obj_wasm_catch_all/1, xa_obj_wasm_throw/2, xa_obj_wasm_rethrow/2, xa_obj_wasm_spec_get/2, xa_obj_wasm_valtypes/2, xa_obj_wasm_enc_types/2, xa_obj_wasm_enc_imports/2, xa_obj_wasm_check_mem_limits/2, xa_obj_wasm_enc_mem_import/2, xa_obj_wasm_enc_funcsec/2, xa_obj_wasm_limits/3, xa_obj_wasm_enc_globals/2, xa_obj_wasm_check_exports/2, xa_obj_wasm_enc_exports/2, xa_obj_wasm_idx_vec/2, xa_obj_wasm_idx_loop/2, xa_obj_wasm_enc_elems/2, xa_obj_wasm_enc_datas/2, xa_obj_wasm_local_runs/4, xa_obj_wasm_enc_local_runs/2, xa_obj_wasm_enc_body/2, xa_obj_wasm_enc_code/2, xa_obj_wasm_code_spans_loop/3, xa_obj_wasm_code_spans/1, xa_obj_wasm_enc_fnames/3, xa_obj_wasm_named_count/2, xa_obj_wasm_section/4, xa_obj_wasm_emit/1, xa_obj_wasm_enc_customs/2, xa_obj_wasm_enc_tags/2, xa_obj_wasm_pp_shape/1, xa_obj_wasm_pp_uleb/3, xa_obj_wasm_pp_copy_leb/2, xa_obj_wasm_pp_copy_n/3, xa_obj_wasm_pp_copy_lebs/3, xa_obj_wasm_pp_copy_simd/3, xa_obj_wasm_pp_copy_prefixed/3, xa_obj_wasm_pp_copy_imm/3, xa_obj_wasm_pp_inc/2, xa_obj_wasm_pp_dbg_p/1, xa_obj_wasm_pp_skip_dbg/2, xa_obj_wasm_pp_inv_top/1, xa_obj_wasm_pp_inv_top_loop/2, xa_obj_wasm_pp_drop_top/1, xa_obj_wasm_pp_drop_top_loop/2, xa_obj_wasm_pp_scan/5, xa_obj_wasm_pp_copy_barrier_p/1, xa_obj_wasm_pp_copy_dst/1, xa_obj_wasm_pp_copies/7, xa_obj_wasm_pp_flush/2, xa_obj_wasm_pp_lop/3, xa_obj_wasm_pp_lbl/3, xa_obj_wasm_pp_brt/5, xa_obj_wasm_pp_inv_cmp/1, xa_obj_wasm_pp_inv_cmp_lo/1, xa_obj_wasm_pp_inv_cmp_hi/1, xa_obj_wasm_pp_swap_binop/1, xa_obj_wasm_pp_aliased_srcs/3, xa_obj_wasm_pp_simple_push/3, xa_obj_wasm_pp_match_spg/3, xa_obj_wasm_pp_rw/8, xa_obj_wasm_pp_rw_set/9, xa_obj_wasm_pp_rw_get/9, xa_obj_wasm_pp_rw_op/7, xa_obj_wasm_pp_noreturn_p/1, xa_obj_wasm_pp_body/5, xa_obj_wasm_pp_body_rw/5, xa_obj_wasm_pp_lcount/2, xa_obj_wasm_pp_lents/4, xa_obj_wasm_pp_bytype/2, xa_obj_wasm_pp_split/3, xa_obj_wasm_pp_lassign/4, xa_obj_wasm_pp_relocal/3, xa_obj_wasm_pp_fix/4, xa_obj_wasm_pp_dbg_offs/3, xa_obj_wasm_pp_fix_dbg/7, xa_obj_wasm_pp_revcat/2, xa_obj_wasm_pp_callmap/3, xa_obj_wasm_pp_reach/3, xa_obj_wasm_pp_imp_map/3, xa_obj_wasm_pp_renum/5, xa_obj_wasm_pp_keep/5, xa_obj_wasm_pp_add_calls/2, xa_obj_wasm_pp_call_counts/4, xa_obj_wasm_pp_hot_ents/5, xa_obj_wasm_pp_hot_renum/3, xa_obj_wasm_pp_hot_keep/3, xa_obj_wasm_pp_hot_lt/2, xa_obj_wasm_pp_hot_merge/3, xa_obj_wasm_pp_hot_runs/2, xa_obj_wasm_pp_hot_pass/2, xa_obj_wasm_pp_hot_fold/1, xa_obj_wasm_pp_sort_hot/1, xa_obj_wasm_pp_shake/3, xa_obj_wasm_pp_keep_dbg/7, xa_obj_wasm_pp_hot_keep_dbg/5, xa_obj_wasm_pp_shake_dbg/3, xa_obj_wasm_rec_dbg_vmap/6, xa_obj_wasm_dwarf_customs/11, xa_obj_wasm_pp_type_uses/3, xa_obj_wasm_pp_type_plan/6, xa_obj_wasm_pp_type_recs/4, xa_obj_wasm_pp_types/3, xa_obj_wasm_pp_run/2, xa_obj_wasm_pp_rec/1, xa_obj_wasm_pp_check/2, xa_obj_wasm_pp_selftest/0, xa_obj_wasm_pp_copy_test/1, xa_obj_wasm_pp_copy_selftest/0, xa_obj_wasm_mem_import_selftest/0, xa_obj_wasm_pp_selftest_cli/0, xa_obj_wasm_selftest_spec/0, xa_obj_wasm_selftest_bytes/0, xa_obj_wasm_selftest_cli/0]).

%% Valtype byte for i32 values.
xa_obj_wasm_i32() ->
    127.

%% Valtype byte for i64 values.
xa_obj_wasm_i64() ->
    126.

%% Valtype byte for f32 values.
xa_obj_wasm_f32() ->
    125.

%% Valtype byte for f64 values.
xa_obj_wasm_f64() ->
    124.

%% Block type byte for an empty (void) structured block.
xa_obj_wasm_bt_void() ->
    64.

%% Prepend one byte (masked to 0..255) onto a reversed accumulator.
xa_obj_wasm_b(X, Acc) ->
    al_cons((X band 255), Acc).

%% Prepend a list of literal bytes (in forward order) onto a reversed accumulator.
xa_obj_wasm_bs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_bs(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Prepend an unsigned LEB128 integer (any non-negative magnitude, BigInt-safe) onto a reversed accumulator.
xa_obj_wasm_uleb(V, Acc) ->
    case (V < 0) of
        true -> error("xa-obj-wasm: negative unsigned LEB128 immediate");
        false -> xa_obj_wasm_uleb_loop(V, Acc)
    end.

%% Emit the remaining groups after checking the unsigned LEB128 input.
xa_obj_wasm_uleb_loop(V, Acc) ->
    Byte = al_mod(V, 128),
    Rest = al_div((V - Byte), 128),
    case (Rest == 0) of
        true -> al_cons(Byte, Acc);
        false -> xa_obj_wasm_uleb_loop(Rest, al_cons((Byte + 128), Acc))
    end.

%% Prepend a signed LEB128 integer (BigInt-safe, floored arithmetic) onto a reversed accumulator.
xa_obj_wasm_sleb(V, Acc) ->
    Byte = al_mod(V, 128),
    Rest = al_div((V - Byte), 128),
    Sign = (Byte band 64),
    case (((Rest == 0) andalso (Sign =:= 0)) orelse ((Rest == -1) andalso (Sign =:= 64))) of
        true -> al_cons(Byte, Acc);
        false -> xa_obj_wasm_sleb(Rest, al_cons((Byte + 128), Acc))
    end.

%% Normalize a raw 64-bit bit pattern for the signed LEB128 representation.
xa_obj_wasm_norm_i64(V) ->
    case ((V >= -9223372036854775808) andalso (V < 9223372036854775808)) of
        true -> V;
        false -> M = al_mod(V, 18446744073709551616),
        case (M >= 9223372036854775808) of
            true -> (M - 18446744073709551616);
            false -> M
        end
    end.

%% Normalize an integer into the signed 32-bit range.
xa_obj_wasm_norm_i32(V) ->
    M = al_mod(V, 4294967296),
    case (M >= 2147483648) of
        true -> (M - 4294967296);
        false -> M
    end.

%% Prepend a little-endian fixed-width unsigned integer of `n` bytes onto a reversed accumulator.
xa_obj_wasm_le(V, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Byte = al_mod(V, 256),
            xa_obj_wasm_le(al_div((V - Byte), 256), al_wrap((N - 1)), al_cons(Byte, Acc))
    end.

%% Prepend the raw bytes of a string (length-prefixed as a wasm `name`) onto a reversed accumulator.
xa_obj_wasm_name(S, Acc) ->
    xa_obj_wasm_str_bytes(S, 0, al_len(S), xa_obj_wasm_uleb(al_len(S), Acc)).

%% Prepend the bytes of `s[i..n)` onto a reversed accumulator.
xa_obj_wasm_str_bytes(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_obj_wasm_str_bytes(S, al_wrap((I + 1)), N, al_cons(al_at(S, I), Acc))
    end.

%% Prepend a forward byte list onto a reversed accumulator (alias of xa-obj-wasm-bs for clarity at call sites).
xa_obj_wasm_fwd(Xs, Acc) ->
    xa_obj_wasm_bs(Xs, Acc).

%% Return the length of a list without Stage-0 recursion.
xa_obj_wasm_len(Xs) ->
    xa_obj_wasm_len_loop(Xs, 0).

%% Tail-recursive list length counter.
xa_obj_wasm_len_loop(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> xa_obj_wasm_len_loop(al_cdr(Xs), al_wrap((N + 1)))
    end.

%% Reverse a list (forward bytes from a reversed accumulator).
xa_obj_wasm_rev(Xs) ->
    lists:reverse(Xs).

%% Emit a one-byte opcode.
xa_obj_wasm_op(Code, Acc) ->
    al_cons(Code, Acc).

%% Emit an opcode followed by one unsigned LEB immediate (local/global/func/label indices).
xa_obj_wasm_op_u(Code, X, Acc) ->
    xa_obj_wasm_uleb(X, al_cons(Code, Acc)).

%% Emit an opcode followed by two unsigned LEB immediates (call_indirect, memarg).
xa_obj_wasm_op_uu(Code, X, Y, Acc) ->
    xa_obj_wasm_uleb(Y, xa_obj_wasm_uleb(X, al_cons(Code, Acc))).

%% Emit `i32.const v`.
xa_obj_wasm_i32_const(V, Acc) ->
    xa_obj_wasm_sleb(xa_obj_wasm_norm_i32(V), al_cons(65, Acc)).

%% Emit `i64.const v`.
xa_obj_wasm_i64_const(V, Acc) ->
    xa_obj_wasm_sleb(xa_obj_wasm_norm_i64(V), al_cons(66, Acc)).

%% Emit `f64.const` from a raw 64-bit IEEE bit pattern (any integer; normalized to u64 little-endian).
xa_obj_wasm_f64_const_bits(Bits, Acc) ->
    xa_obj_wasm_le(al_mod(Bits, 18446744073709551616), 8, al_cons(68, Acc)).

%% Emit `f32.const` from a raw 32-bit IEEE bit pattern.
xa_obj_wasm_f32_const_bits(Bits, Acc) ->
    xa_obj_wasm_le(al_mod(Bits, 4294967296), 4, al_cons(67, Acc)).

%% Emit `local.get i`.
xa_obj_wasm_local_get(I, Acc) ->
    xa_obj_wasm_uleb(I, al_cons(32, Acc)).

%% Emit `local.set i`.
xa_obj_wasm_local_set(I, Acc) ->
    xa_obj_wasm_uleb(I, al_cons(33, Acc)).

%% Emit `local.tee i`.
xa_obj_wasm_local_tee(I, Acc) ->
    xa_obj_wasm_uleb(I, al_cons(34, Acc)).

%% Emit `global.get i`.
xa_obj_wasm_global_get(I, Acc) ->
    xa_obj_wasm_uleb(I, al_cons(35, Acc)).

%% Emit `global.set i`.
xa_obj_wasm_global_set(I, Acc) ->
    xa_obj_wasm_uleb(I, al_cons(36, Acc)).

%% Emit `call f`.
xa_obj_wasm_call(F, Acc) ->
    xa_obj_wasm_uleb(F, al_cons(16, Acc)).

%% Emit `return_call f` (tail-call proposal).
xa_obj_wasm_return_call(F, Acc) ->
    xa_obj_wasm_uleb(F, al_cons(18, Acc)).

%% Emit `call_indirect type table0`.
xa_obj_wasm_call_indirect(Ty, Acc) ->
    al_cons(0, xa_obj_wasm_uleb(Ty, al_cons(17, Acc))).

%% Emit `return_call_indirect type table0` (tail-call proposal).
xa_obj_wasm_return_call_indirect(Ty, Acc) ->
    al_cons(0, xa_obj_wasm_uleb(Ty, al_cons(19, Acc))).

%% Emit `br depth`.
xa_obj_wasm_br(D, Acc) ->
    xa_obj_wasm_uleb(D, al_cons(12, Acc)).

%% Emit `br_if depth`.
xa_obj_wasm_br_if(D, Acc) ->
    xa_obj_wasm_uleb(D, al_cons(13, Acc)).

%% Emit `br_table` with a forward list of label depths and a default depth.
xa_obj_wasm_br_table(Depths, Dflt, Acc) ->
    xa_obj_wasm_uleb(
        Dflt,
        xa_obj_wasm_br_table_loop(Depths, xa_obj_wasm_uleb(xa_obj_wasm_len(Depths), al_cons(14, Acc)))
    ).

%% Emit each br_table target depth.
xa_obj_wasm_br_table_loop(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_br_table_loop(al_cdr(Ds), xa_obj_wasm_uleb(al_car(Ds), Acc))
    end.

%% Emit `block` with a block type byte (64 = void, or a valtype byte).
xa_obj_wasm_block(Bt, Acc) ->
    [Bt | al_cons(2, Acc)].

%% Emit `loop` with a block type byte.
xa_obj_wasm_loop(Bt, Acc) ->
    [Bt | al_cons(3, Acc)].

%% Emit `if` with a block type byte.
xa_obj_wasm_if(Bt, Acc) ->
    [Bt | al_cons(4, Acc)].

%% Emit `else`.
xa_obj_wasm_else(Acc) ->
    al_cons(5, Acc).

%% Emit `end`.
xa_obj_wasm_end(Acc) ->
    al_cons(11, Acc).

%% Emit `return`.
xa_obj_wasm_return(Acc) ->
    al_cons(15, Acc).

%% Emit `unreachable`.
xa_obj_wasm_unreachable(Acc) ->
    al_cons(0, Acc).

%% Emit `drop`.
xa_obj_wasm_drop(Acc) ->
    al_cons(26, Acc).

%% Emit `select` (numeric operands).
xa_obj_wasm_select(Acc) ->
    al_cons(27, Acc).

%% Emit a load/store opcode with memarg (align log2, offset).
xa_obj_wasm_mem(Code, Align, Off, Acc) ->
    xa_obj_wasm_uleb(Off, xa_obj_wasm_uleb(Align, al_cons(Code, Acc))).

%% Emit `memory.size 0`.
xa_obj_wasm_memory_size(Acc) ->
    [0 | al_cons(63, Acc)].

%% Emit `memory.grow 0`.
xa_obj_wasm_memory_grow(Acc) ->
    [0 | al_cons(64, Acc)].

%% Emit a 0xFC-prefixed opcode (saturating truncation and bulk memory) with sub-opcode `sub`.
xa_obj_wasm_fc(Sub, Acc) ->
    xa_obj_wasm_uleb(Sub, al_cons(252, Acc)).

%% Emit a 0xFD-prefixed SIMD128 opcode with sub-opcode `sub` (ULEB-encoded, so sub-opcodes >= 128 take two bytes).
xa_obj_wasm_simd(Sub, Acc) ->
    xa_obj_wasm_uleb(Sub, al_cons(253, Acc)).

%% Emit a SIMD128 lane instruction (`extract_lane` / `replace_lane`) with its one-byte lane index.
xa_obj_wasm_simd_lane(Sub, Lane, Acc) ->
    al_cons((Lane band 255), xa_obj_wasm_simd(Sub, Acc)).

%% Emit `v128.const` (or `i8x16.shuffle` when sub is 13) followed by the 16 raw immediate bytes of list bs.
xa_obj_wasm_simd_bytes(Sub, Bs, Acc) ->
    xa_obj_wasm_bs(Bs, xa_obj_wasm_simd(Sub, Acc)).

%% Emit `memory.copy 0 0`.
xa_obj_wasm_memory_copy(Acc) ->
    [0 | al_cons(0, xa_obj_wasm_fc(10, Acc))].

%% Emit `memory.fill 0`.
xa_obj_wasm_memory_fill(Acc) ->
    al_cons(0, xa_obj_wasm_fc(11, Acc)).

%% Emit legacy-EH `try` with a block type.
xa_obj_wasm_try(Bt, Acc) ->
    [Bt | al_cons(6, Acc)].

%% Emit legacy-EH `catch tag`.
xa_obj_wasm_catch(Tag, Acc) ->
    xa_obj_wasm_uleb(Tag, al_cons(7, Acc)).

%% Emit legacy-EH `catch_all`.
xa_obj_wasm_catch_all(Acc) ->
    al_cons(25, Acc).

%% Emit legacy-EH `throw tag`.
xa_obj_wasm_throw(Tag, Acc) ->
    xa_obj_wasm_uleb(Tag, al_cons(8, Acc)).

%% Emit legacy-EH `rethrow depth`.
xa_obj_wasm_rethrow(D, Acc) ->
    xa_obj_wasm_uleb(D, al_cons(9, Acc)).

%% Fetch an alist entry value from a module spec, or nil.
xa_obj_wasm_spec_get(Spec, K) ->
    case (Spec =:= nil orelse Spec =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Spec)) =:= K) of
            true -> al_cdr(al_car(Spec));
            false -> xa_obj_wasm_spec_get(al_cdr(Spec), K)
        end
    end.

%% Prepend a vector of valtypes (length-prefixed) onto a reversed accumulator.
xa_obj_wasm_valtypes(Vs, Acc) ->
    xa_obj_wasm_bs(Vs, xa_obj_wasm_uleb(xa_obj_wasm_len(Vs), Acc)).

%% Encode the type section entries.
xa_obj_wasm_enc_types(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            T0 = al_car(Ts),
            xa_obj_wasm_enc_types(
                al_cdr(Ts),
                xa_obj_wasm_valtypes(al_nth(1, T0), xa_obj_wasm_valtypes(al_nth(0, T0), al_cons(96, Acc)))
            )
    end.

%% Encode function import entries.
xa_obj_wasm_enc_imports(Is, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> Acc;
        false ->
            I0 = al_car(Is),
            xa_obj_wasm_enc_imports(
                al_cdr(Is),
                xa_obj_wasm_uleb(
                    al_nth(2, I0),
                    al_cons(0, xa_obj_wasm_name(al_nth(1, I0), xa_obj_wasm_name(al_nth(0, I0), Acc)))
                )
            )
    end.

%% Validate non-shared linear memory limits (1 <= mn <= mx <= 65536).
xa_obj_wasm_check_mem_limits(Mn, Mx) ->
    case ((not is_number(Mn)) orelse (Mn < 1)) of
        true -> error(("xa-obj-wasm: invalid memory min pages " ++ al_str(Mn)));
        false -> case ((not is_number(Mx)) orelse (Mx < Mn) orelse (Mx > 65536)) of
            true -> error(("xa-obj-wasm: invalid memory max pages " ++ al_str(Mx) ++ " (min " ++ al_str(Mn) ++ ")"));
            false -> true
        end
    end.

%% Encode one non-shared linear memory import `(module field min max)` (kind 0x02, limits flag 0x01 = min+max).
xa_obj_wasm_enc_mem_import(Mi, Acc) ->
    Md = al_nth(0, Mi),
    Fl = al_nth(1, Mi),
    Mn = al_nth(2, Mi),
    Mx = al_nth(3, Mi),
    case ((not is_list(Md)) orelse (al_len(Md) =:= 0)) of
        true -> error("xa-obj-wasm: mem-import module must be a non-empty string");
        false -> case ((not is_list(Fl)) orelse (al_len(Fl) =:= 0)) of
            true -> error("xa-obj-wasm: mem-import field must be a non-empty string");
            false -> xa_obj_wasm_check_mem_limits(Mn, Mx),
            xa_obj_wasm_limits(Mn, Mx, al_cons(2, xa_obj_wasm_name(Fl, xa_obj_wasm_name(Md, Acc))))
        end
    end.

%% Encode the function section (type index per defined function).
xa_obj_wasm_enc_funcsec(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_enc_funcsec(al_cdr(Fs), xa_obj_wasm_uleb(al_nth(0, al_car(Fs)), Acc))
    end.

%% Encode resizable limits (min, optional max).
xa_obj_wasm_limits(Mn, Mx, Acc) ->
    case (Mx =:= nil orelse Mx =:= []) of
        true -> xa_obj_wasm_uleb(Mn, al_cons(0, Acc));
        false -> xa_obj_wasm_uleb(Mx, xa_obj_wasm_uleb(Mn, al_cons(1, Acc)))
    end.

%% Encode global entries.
xa_obj_wasm_enc_globals(Gs, Acc) ->
    case (Gs =:= nil orelse Gs =:= []) of
        true -> Acc;
        false ->
            G = al_car(Gs),
            xa_obj_wasm_enc_globals(
                al_cdr(Gs),
                al_cons(11, xa_obj_wasm_bs(
                    al_nth(2, G),
                    [case al_truthy(al_nth(1, G)) of
                        true -> 1;
                        false -> 0
                    end | al_cons(al_nth(0, G), Acc)]
                ))
            )
    end.

%% Reject duplicate names across all export kinds before producing an invalid module.
xa_obj_wasm_check_exports(Es, Seen) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false ->
            Name = al_nth(0, al_car(Es)),
            case maps:is_key(Name, Seen) of
                true -> error(("unsupported on wasm32: duplicate export name " ++ Name));
                false -> xa_obj_wasm_check_exports(al_cdr(Es), al_put(Seen, Name, true))
            end
    end.

%% Encode export entries.
xa_obj_wasm_enc_exports(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_obj_wasm_enc_exports(
                al_cdr(Es),
                xa_obj_wasm_uleb(al_nth(2, E), al_cons(al_nth(1, E), xa_obj_wasm_name(al_nth(0, E), Acc)))
            )
    end.

%% Encode a list of unsigned indices (length-prefixed).
xa_obj_wasm_idx_vec(Xs, Acc) ->
    xa_obj_wasm_idx_loop(Xs, xa_obj_wasm_uleb(xa_obj_wasm_len(Xs), Acc)).

%% Encode each index of an index vector.
xa_obj_wasm_idx_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_idx_loop(al_cdr(Xs), xa_obj_wasm_uleb(al_car(Xs), Acc))
    end.

%% Encode active element segments for table 0 (flags 0, i32.const offset).
xa_obj_wasm_enc_elems(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            E = al_car(Es),
            xa_obj_wasm_enc_elems(
                al_cdr(Es),
                xa_obj_wasm_idx_vec(al_nth(1, E), al_cons(11, xa_obj_wasm_i32_const(al_nth(0, E), al_cons(0, Acc))))
            )
    end.

%% Encode active data segments for memory 0 (flags 0, i32.const offset).
xa_obj_wasm_enc_datas(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> Acc;
        false ->
            D = al_car(Ds),
            Bs = al_nth(1, D),
            xa_obj_wasm_enc_datas(
                al_cdr(Ds),
                xa_obj_wasm_bs(
                    Bs,
                    xa_obj_wasm_uleb(
                        xa_obj_wasm_len(Bs),
                        al_cons(11, xa_obj_wasm_i32_const(al_nth(0, D), al_cons(0, Acc)))
                    )
                )
            )
    end.

%% Compress a list of local valtypes into (count type) runs (reversed run list).
xa_obj_wasm_local_runs(Ls, Cur, Cnt, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> case (Cnt > 0) of
            true -> al_cons([Cnt, Cur], Acc);
            false -> Acc
        end;
        false -> case ((Cnt > 0) andalso (al_car(Ls) =:= Cur)) of
            true -> xa_obj_wasm_local_runs(al_cdr(Ls), Cur, al_wrap((Cnt + 1)), Acc);
            false -> xa_obj_wasm_local_runs(
                al_cdr(Ls),
                al_car(Ls),
                1,
                case (Cnt > 0) of
                    true -> al_cons([Cnt, Cur], Acc);
                    false -> Acc
                end
            )
        end
    end.

%% Encode local declaration runs (already in forward order).
xa_obj_wasm_enc_local_runs(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            xa_obj_wasm_enc_local_runs(
                al_cdr(Rs),
                al_cons(al_nth(1, al_car(Rs)), xa_obj_wasm_uleb(al_nth(0, al_car(Rs)), Acc))
            )
    end.

%% Encode one function body (locals + instructions + end) as a size-prefixed entry.
xa_obj_wasm_enc_body(F, Acc) ->
    Runs = lists:reverse(xa_obj_wasm_local_runs(al_nth(1, F), 0, 0, nil)),
    Hdr = xa_obj_wasm_enc_local_runs(Runs, xa_obj_wasm_uleb(xa_obj_wasm_len(Runs), nil)),
    Body = al_nth(2, F),
    Sz = al_wrap((al_wrap((xa_obj_wasm_len(Hdr) + xa_obj_wasm_len(Body))) + 1)),
    al_cons(11, xa_obj_wasm_bs(Body, xa_obj_wasm_bs(lists:reverse(Hdr), xa_obj_wasm_uleb(Sz, Acc)))).

%% Encode all function bodies of the code section.
xa_obj_wasm_enc_code(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_enc_code(al_cdr(Fs), xa_obj_wasm_enc_body(al_car(Fs), Acc))
    end.

%% Compute exact Code-section-relative `(code-start . code-len)` byte spans for each function body in `fs`.
xa_obj_wasm_code_spans_loop(Fs, Off, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fs),
            Runs = lists:reverse(xa_obj_wasm_local_runs(al_nth(1, F), 0, 0, nil)),
            Hdr = xa_obj_wasm_enc_local_runs(Runs, xa_obj_wasm_uleb(xa_obj_wasm_len(Runs), nil)),
            Hlen = xa_obj_wasm_len(Hdr),
            Blen = xa_obj_wasm_len(al_nth(2, F)),
            Sz = al_wrap((al_wrap((Hlen + Blen)) + 1)),
            Suleb = xa_obj_wasm_len(xa_obj_wasm_uleb(Sz, nil)),
            Cstart = al_wrap((al_wrap((Off + Suleb)) + Hlen)),
            Clen = al_wrap((Blen + 1)),
            xa_obj_wasm_code_spans_loop(
                al_cdr(Fs),
                al_wrap((al_wrap((Off + Suleb)) + Sz)),
                al_cons(al_cons(Cstart, Clen), Acc)
            )
    end.

%% Return Code-section-relative `(code-start . code-len)` byte spans for all function bodies `fs` (WebAssembly DWARF PCs).
xa_obj_wasm_code_spans(Fs) ->
    xa_obj_wasm_code_spans_loop(Fs, xa_obj_wasm_len(xa_obj_wasm_uleb(xa_obj_wasm_len(Fs), nil)), nil).

%% Encode the function-name subsection entries (index, name); a nil name leaves that function unnamed.
xa_obj_wasm_enc_fnames(Ns, I, Acc) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> Acc;
        false -> case al_null(al_car(Ns)) of
            true -> xa_obj_wasm_enc_fnames(al_cdr(Ns), al_wrap((I + 1)), Acc);
            false -> xa_obj_wasm_enc_fnames(
                al_cdr(Ns),
                al_wrap((I + 1)),
                xa_obj_wasm_name(al_car(Ns), xa_obj_wasm_uleb(I, Acc))
            )
        end
    end.

%% Number of non-nil names in ns.
xa_obj_wasm_named_count(Ns, N) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> N;
        false -> case al_null(al_car(Ns)) of
            true -> xa_obj_wasm_named_count(al_cdr(Ns), N);
            false -> xa_obj_wasm_named_count(al_cdr(Ns), al_wrap((N + 1)))
        end
    end.

%% Append a section `(id size content)` given its REVERSED content accumulator; skipped when `emit-p` is nil.
xa_obj_wasm_section(Id, ContentRev, EmitP, Acc) ->
    case (not al_truthy(EmitP)) of
        true -> Acc;
        false ->
            xa_obj_wasm_bs(
                lists:reverse(ContentRev),
                xa_obj_wasm_uleb(xa_obj_wasm_len(ContentRev), al_cons(Id, Acc))
            )
    end.

%% Encode a module spec alist into the forward byte list of a binary .wasm module.
xa_obj_wasm_emit(Spec) ->
    Types = xa_obj_wasm_spec_get(Spec, types),
    Imports = xa_obj_wasm_spec_get(Spec, imports),
    Funcs = xa_obj_wasm_spec_get(Spec, funcs),
    Table = xa_obj_wasm_spec_get(Spec, table),
    Memory = xa_obj_wasm_spec_get(Spec, memory),
    MemImport = xa_obj_wasm_spec_get(Spec, 'mem-import'),
    _ = case ((not (Memory =:= nil orelse Memory =:= [])) andalso
        (not (MemImport =:= nil orelse MemImport =:= []))) of
        true -> error("xa-obj-wasm: cannot both import and define linear memory");
        false -> true
    end,
    _ = case (Memory =:= nil orelse Memory =:= []) of
        true -> true;
        false -> xa_obj_wasm_check_mem_limits(al_nth(0, Memory), al_nth(1, Memory))
    end,
    ImpCnt = al_wrap((xa_obj_wasm_len(Imports) + case (MemImport =:= nil orelse MemImport =:= []) of
    true -> 0;
    false -> 1
end)),
    ImpBody = case (ImpCnt =:= 0) of
        true -> nil;
        false ->
            B0 = xa_obj_wasm_enc_imports(Imports, xa_obj_wasm_uleb(ImpCnt, nil)),
            case (MemImport =:= nil orelse MemImport =:= []) of
                true -> B0;
                false -> xa_obj_wasm_enc_mem_import(MemImport, B0)
            end
    end,
    Tags = xa_obj_wasm_spec_get(Spec, tags),
    Globals = xa_obj_wasm_spec_get(Spec, globals),
    Exports = xa_obj_wasm_spec_get(Spec, exports),
    _ = xa_obj_wasm_check_exports(Exports, #{}),
    Start = xa_obj_wasm_spec_get(Spec, start),
    Elems = xa_obj_wasm_spec_get(Spec, elems),
    Datas = xa_obj_wasm_spec_get(Spec, datas),
    Names = xa_obj_wasm_spec_get(Spec, names),
    _ = case (xa_obj_wasm_len(Names) > al_wrap((xa_obj_wasm_len(Imports) + xa_obj_wasm_len(Funcs)))) of
        true -> error("wasm name section: function index out of range");
        false -> true
    end,
    Customs = xa_obj_wasm_spec_get(Spec, customs),
    A0 = xa_obj_wasm_bs([0, 97, 115, 109, 1, 0, 0, 0], nil),
    A1 = xa_obj_wasm_section(
        1,
        xa_obj_wasm_enc_types(Types, xa_obj_wasm_uleb(xa_obj_wasm_len(Types), nil)),
        (not (Types =:= nil orelse Types =:= [])),
        A0
    ),
    A2 = xa_obj_wasm_section(2, ImpBody, (ImpCnt > 0), A1),
    A3 = xa_obj_wasm_section(
        3,
        xa_obj_wasm_enc_funcsec(Funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(Funcs), nil)),
        (not (Funcs =:= nil orelse Funcs =:= [])),
        A2
    ),
    A4 = xa_obj_wasm_section(
        4,
        case (Table =:= nil orelse Table =:= []) of
            true -> nil;
            false -> xa_obj_wasm_limits(al_nth(0, Table), al_nth(1, Table), [112, 1])
        end,
        (not (Table =:= nil orelse Table =:= [])),
        A3
    ),
    A5 = xa_obj_wasm_section(
        5,
        case (Memory =:= nil orelse Memory =:= []) of
            true -> nil;
            false -> xa_obj_wasm_limits(al_nth(0, Memory), al_nth(1, Memory), [1])
        end,
        (not (Memory =:= nil orelse Memory =:= [])),
        A4
    ),
    A5t = xa_obj_wasm_section(
        13,
        xa_obj_wasm_enc_tags(Tags, xa_obj_wasm_uleb(xa_obj_wasm_len(Tags), nil)),
        (not (Tags =:= nil orelse Tags =:= [])),
        A5
    ),
    A6 = xa_obj_wasm_section(
        6,
        xa_obj_wasm_enc_globals(Globals, xa_obj_wasm_uleb(xa_obj_wasm_len(Globals), nil)),
        (not (Globals =:= nil orelse Globals =:= [])),
        A5t
    ),
    A7 = xa_obj_wasm_section(
        7,
        xa_obj_wasm_enc_exports(Exports, xa_obj_wasm_uleb(xa_obj_wasm_len(Exports), nil)),
        (not (Exports =:= nil orelse Exports =:= [])),
        A6
    ),
    A8 = xa_obj_wasm_section(
        8,
        case (Start =:= nil orelse Start =:= []) of
            true -> nil;
            false -> xa_obj_wasm_uleb(Start, nil)
        end,
        (not (Start =:= nil orelse Start =:= [])),
        A7
    ),
    A9 = xa_obj_wasm_section(
        9,
        xa_obj_wasm_enc_elems(Elems, xa_obj_wasm_uleb(xa_obj_wasm_len(Elems), nil)),
        (not (Elems =:= nil orelse Elems =:= [])),
        A8
    ),
    A10 = xa_obj_wasm_section(
        10,
        xa_obj_wasm_enc_code(Funcs, xa_obj_wasm_uleb(xa_obj_wasm_len(Funcs), nil)),
        (not (Funcs =:= nil orelse Funcs =:= [])),
        A9
    ),
    A11 = xa_obj_wasm_section(
        11,
        xa_obj_wasm_enc_datas(Datas, xa_obj_wasm_uleb(xa_obj_wasm_len(Datas), nil)),
        (not (Datas =:= nil orelse Datas =:= [])),
        A10
    ),
    _Th1 = case (Names =:= nil orelse Names =:= []) of
        true -> A11;
        false ->
            Sub = xa_obj_wasm_enc_fnames(Names, 0, xa_obj_wasm_uleb(xa_obj_wasm_named_count(Names, 0), nil)),
            Sub1 = xa_obj_wasm_bs(lists:reverse(Sub), xa_obj_wasm_uleb(xa_obj_wasm_len(Sub), [1])),
            Content = xa_obj_wasm_name("name", nil),
            xa_obj_wasm_section(0, xa_obj_wasm_bs(lists:reverse(Sub1), Content), true, A11)
    end,
    _Th2 = xa_obj_wasm_enc_customs(Customs, _Th1),
    lists:reverse(_Th2).

%% Append custom sections (name, raw string payload).
xa_obj_wasm_enc_customs(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false ->
            C = al_car(Cs),
            xa_obj_wasm_enc_customs(
                al_cdr(Cs),
                xa_obj_wasm_section(
                    0,
                    xa_obj_wasm_str_bytes(al_nth(1, C), 0, al_len(al_nth(1, C)), xa_obj_wasm_name(al_nth(0, C), nil)),
                    true,
                    Acc
                )
            )
    end.

%% Encode exception tag entries (attribute 0 = exception, function type index).
xa_obj_wasm_enc_tags(Ts, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_enc_tags(al_cdr(Ts), xa_obj_wasm_uleb(al_car(Ts), al_cons(0, Acc)))
    end.

%% Immediate shape of an opcode: 0 none, 1 one LEB, 2 two LEBs, 3 one raw byte, 4 and 8 raw bytes, 9 br_table,
%% 10 the 0xFC prefix, 11 the 0xFD prefix, -1 unknown.
xa_obj_wasm_pp_shape(Op) ->
    case ((Op =< 1) orelse
        (Op =:= 5) orelse
        (Op =:= 11) orelse
        (Op =:= 15) orelse
        (Op =:= 25) orelse
        (Op =:= 26) orelse
        (Op =:= 27)) of
        true -> 0;
        false -> case (((Op >= 2) andalso (Op =< 4)) orelse (Op =:= 6)) of
            true -> 1;
            false -> case (((Op >= 7) andalso (Op =< 9)) orelse
                (Op =:= 12) orelse
                (Op =:= 13) orelse
                (Op =:= 16) orelse
                (Op =:= 18)) of
                true -> 1;
                false -> case (Op =:= 14) of
                    true -> 9;
                    false -> case ((Op =:= 17) orelse (Op =:= 19)) of
                        true -> 2;
                        false -> case ((Op >= 32) andalso (Op =< 38)) of
                            true -> 1;
                            false -> case ((Op >= 40) andalso (Op =< 62)) of
                                true -> 2;
                                false -> case ((Op =:= 63) orelse (Op =:= 64)) of
                                    true -> 3;
                                    false -> case ((Op =:= 65) orelse (Op =:= 66)) of
                                        true -> 1;
                                        false -> case (Op =:= 67) of
                                            true -> 4;
                                            false -> case (Op =:= 68) of
                                                true -> 8;
                                                false -> case ((Op >= 69) andalso (Op =< 196)) of
                                                    true -> 0;
                                                    false -> case (Op =:= 208) of
                                                        true -> 3;
                                                        false -> case (Op =:= 209) of
                                                            true -> 0;
                                                            false -> case (Op =:= 210) of
                                                                true -> 1;
                                                                false -> case (Op =:= 252) of
                                                                    true -> 10;
                                                                    false -> case (Op =:= 253) of
                                                                        true -> 11;
                                                                        false -> -1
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

%% Read one unsigned LEB128 from a forward byte list, returning (value . rest).
xa_obj_wasm_pp_uleb(Xs, V, Sh) ->
    B = al_car(Xs),
    case ((B band 128) =:= 0) of
        true -> al_cons((V + (B * Sh)), al_cdr(Xs));
        false -> xa_obj_wasm_pp_uleb(al_cdr(Xs), (V + ((B band 127) * Sh)), (Sh * 128))
    end.

%% Copy one LEB128 (signed or unsigned) from xs onto the reversed accumulator, returning (rest . acc).
xa_obj_wasm_pp_copy_leb(Xs, Acc) ->
    case ((al_car(Xs) band 128) =:= 0) of
        true -> [al_cdr(Xs) | al_cons(al_car(Xs), Acc)];
        false -> xa_obj_wasm_pp_copy_leb(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Copy n raw bytes from xs onto the reversed accumulator, returning (rest . acc).
xa_obj_wasm_pp_copy_n(Xs, N, Acc) ->
    case (N =< 0) of
        true -> al_cons(Xs, Acc);
        false -> xa_obj_wasm_pp_copy_n(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Copy k LEB128 values from xs onto the reversed accumulator, returning (rest . acc).
xa_obj_wasm_pp_copy_lebs(Xs, K, Acc) ->
    case (K =< 0) of
        true -> al_cons(Xs, Acc);
        false ->
            R = xa_obj_wasm_pp_copy_leb(Xs, Acc),
            xa_obj_wasm_pp_copy_lebs(al_car(R), al_wrap((K - 1)), al_cdr(R))
    end.

%% Copy the immediates after the sub-opcode of a 0xFD SIMD128 instruction: a memarg (2 LEBs) for the loads and
%% stores 0..11 and 92..93, a memarg plus a lane byte for the lane loads/stores 84..91, 16 raw bytes for `v128.const`
%% (12) and `i8x16.shuffle` (13), a lane byte for `extract_lane`/`replace_lane` (21..34), and none for the rest.
xa_obj_wasm_pp_copy_simd(Sub, Xs, Acc) ->
    case ((Sub =< 11) orelse (Sub =:= 92) orelse (Sub =:= 93)) of
        true -> xa_obj_wasm_pp_copy_lebs(Xs, 2, Acc);
        false -> case ((Sub =:= 12) orelse (Sub =:= 13)) of
            true -> xa_obj_wasm_pp_copy_n(Xs, 16, Acc);
            false -> case ((Sub >= 21) andalso (Sub =< 34)) of
                true -> xa_obj_wasm_pp_copy_n(Xs, 1, Acc);
                false -> case ((Sub >= 84) andalso (Sub =< 91)) of
                    true -> R = xa_obj_wasm_pp_copy_lebs(Xs, 2, Acc),
                    xa_obj_wasm_pp_copy_n(al_car(R), 1, al_cdr(R));
                    false -> case (Sub =< 255) of
                        true -> al_cons(Xs, Acc);
                        false -> error(("xa-obj-wasm: undecodable SIMD128 opcode " ++ al_str(Sub)))
                    end
                end
            end
        end
    end.

%% Copy the immediates of a 0xFC (bulk memory, saturating truncation) or 0xFD (SIMD128) instruction.
xa_obj_wasm_pp_copy_prefixed(Op, Xs, Acc) ->
    Sv = xa_obj_wasm_pp_uleb(Xs, 0, 1),
    Sub = al_car(Sv),
    R = xa_obj_wasm_pp_copy_leb(Xs, Acc),
    case ((Op =:= 252) andalso (Sub =< 7)) of
        true -> R;
        false -> case ((Op =:= 252) andalso (Sub =:= 8)) of
            true -> R2 = xa_obj_wasm_pp_copy_leb(al_car(R), al_cdr(R)),
            xa_obj_wasm_pp_copy_n(al_car(R2), 1, al_cdr(R2));
            false -> case ((Op =:= 252) andalso (Sub =:= 9)) of
                true -> xa_obj_wasm_pp_copy_leb(al_car(R), al_cdr(R));
                false -> case ((Op =:= 252) andalso (Sub =:= 10)) of
                    true -> xa_obj_wasm_pp_copy_n(al_car(R), 2, al_cdr(R));
                    false -> case ((Op =:= 252) andalso (Sub =:= 11)) of
                        true -> xa_obj_wasm_pp_copy_n(al_car(R), 1, al_cdr(R));
                        false -> case (Op =:= 253) of
                            true -> xa_obj_wasm_pp_copy_simd(Sub, al_car(R), al_cdr(R));
                            false -> error(("xa-obj-wasm: undecodable prefixed opcode " ++ al_str(Op) ++ " " ++ al_str(Sub)))
                        end
                    end
                end
            end
        end
    end.

%% Copy the immediates of opcode op (already consumed) from xs onto acc by its shape, returning (rest . acc).
xa_obj_wasm_pp_copy_imm(Op, Xs, Acc) ->
    Sh = xa_obj_wasm_pp_shape(Op),
    case (Sh =:= 0) of
        true -> al_cons(Xs, Acc);
        false -> case (Sh =:= 1) of
            true -> xa_obj_wasm_pp_copy_leb(Xs, Acc);
            false -> case (Sh =:= 2) of
                true -> xa_obj_wasm_pp_copy_lebs(Xs, 2, Acc);
                false -> case (Sh =:= 3) of
                    true -> xa_obj_wasm_pp_copy_n(Xs, 1, Acc);
                    false -> case ((Sh =:= 4) orelse (Sh =:= 8)) of
                        true -> xa_obj_wasm_pp_copy_n(Xs, Sh, Acc);
                        false -> case (Sh =:= 9) of
                            true -> xa_obj_wasm_pp_copy_lebs(Xs, al_wrap((al_car(xa_obj_wasm_pp_uleb(Xs, 0, 1)) + 2)), Acc);
                            false -> case (Sh >= 10) of
                                true -> xa_obj_wasm_pp_copy_prefixed(Op, Xs, Acc);
                                false -> error(("xa-obj-wasm: undecodable opcode " ++ al_str(Op)))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Increment the integer count of key k in map m.
xa_obj_wasm_pp_inc(M, K) ->
    C = maps:get(K, M, nil),
    al_put(M, K, case (C =:= nil orelse C =:= []) of
    true -> 1;
    false -> al_wrap((C + 1))
end).

%% True when body stream item `x` is a zero-width `(dbg src)` marker.
xa_obj_wasm_pp_dbg_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= dbg)).

%% Strip leading `(dbg src)` markers from forward stream `xs` onto `acc`, returning `(rest . acc)`.
xa_obj_wasm_pp_skip_dbg(Xs, Acc) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xa_obj_wasm_pp_dbg_p(al_car(Xs)))) of
        true -> xa_obj_wasm_pp_skip_dbg(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> al_cons(Xs, Acc)
    end.

%% Invert the top non-debug comparison opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
xa_obj_wasm_pp_inv_top(Acc) ->
    xa_obj_wasm_pp_inv_top_loop(Acc, nil).

%% Inner loop of `xa-obj-wasm-pp-inv-top` collecting skipped `(dbg src)` markers in `ds`.
xa_obj_wasm_pp_inv_top_loop(Acc, Ds) ->
    case ((is_list(Acc) andalso Acc =/= []) andalso al_truthy(xa_obj_wasm_pp_dbg_p(al_car(Acc)))) of
        true -> xa_obj_wasm_pp_inv_top_loop(al_cdr(Acc), al_cons(al_car(Acc), Ds));
        false -> xa_obj_wasm_pp_revcat(Ds, al_cons(xa_obj_wasm_pp_inv_cmp(al_car(Acc)), al_cdr(Acc)))
    end.

%% Drop the top non-debug opcode on reversed accumulator `acc`, preserving leading `(dbg src)` markers.
xa_obj_wasm_pp_drop_top(Acc) ->
    xa_obj_wasm_pp_drop_top_loop(Acc, nil).

%% Inner loop of `xa-obj-wasm-pp-drop-top` collecting skipped `(dbg src)` markers in `ds`.
xa_obj_wasm_pp_drop_top_loop(Acc, Ds) ->
    case ((is_list(Acc) andalso Acc =/= []) andalso al_truthy(xa_obj_wasm_pp_dbg_p(al_car(Acc)))) of
        true -> xa_obj_wasm_pp_drop_top_loop(al_cdr(Acc), al_cons(al_car(Acc), Ds));
        false -> xa_obj_wasm_pp_revcat(Ds, al_cdr(Acc))
    end.

%% Scan local reads and writes, trap branches, and the last opcode before rewriting a forward body.
xa_obj_wasm_pp_scan(Xs, Gets, Writes, Ntbr, Last) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Gets, Writes, Ntbr, Last];
        false -> case al_pairp(al_car(Xs)) of
            true -> case (al_car(al_car(Xs)) =:= tbr) of
                true -> xa_obj_wasm_pp_scan(al_cdr(Xs), Gets, Writes, al_wrap((Ntbr + 1)), -1);
                false -> case (al_car(al_car(Xs)) =:= dbg) of
                    true -> xa_obj_wasm_pp_scan(al_cdr(Xs), Gets, Writes, Ntbr, Last);
                    false -> error(("xa-obj-wasm: unexpected body placeholder " ++ al_str(al_car(Xs))))
                end
            end;
            false -> case ((al_car(Xs) >= 32) andalso (al_car(Xs) =< 34)) of
                true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                case (al_car(Xs) =:= 32) of
                    true -> xa_obj_wasm_pp_scan(al_cdr(R), xa_obj_wasm_pp_inc(Gets, al_car(R)), Writes, Ntbr, 32);
                    false -> xa_obj_wasm_pp_scan(al_cdr(R), Gets, xa_obj_wasm_pp_inc(Writes, al_car(R)), Ntbr, al_car(Xs))
                end;
                false -> xa_obj_wasm_pp_scan(
                    al_car(xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil)),
                    Gets,
                    Writes,
                    Ntbr,
                    al_car(Xs)
                )
            end
        end
    end.

%% End of a straight-line region. Trap placeholders only side-exit; they cannot enter another region in this body.
xa_obj_wasm_pp_copy_barrier_p(Op) ->
    ((Op =:= 0) orelse
        ((Op >= 2) andalso (Op =< 15)) orelse
        (Op =:= 18) orelse
        (Op =:= 19) orelse
        (Op =:= 25)).

%% Recognize the second instruction of a local copy (skipping `(dbg src)` markers), keeping immediates out of the stream.
xa_obj_wasm_pp_copy_dst(Xs) ->
    S = al_car(xa_obj_wasm_pp_skip_dbg(Xs, nil)),
    case ((is_list(S) andalso S =/= []) andalso (not al_pairp(al_car(S))) andalso (al_car(S) =:= 33)) of
        true -> xa_obj_wasm_pp_uleb(al_cdr(S), 0, 1);
        false -> nil
    end.

%% Find single-read, single-write copies whose use is in the same region and sees the original source version.
%% A write token changes even for a GC reload. This deliberately does not coalesce overlapping copy chains.
xa_obj_wasm_pp_copies(Xs, Np, Gets, Writes, Versions, Pending, Copies) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Copies;
        false -> case al_pairp(al_car(Xs)) of
            true -> xa_obj_wasm_pp_copies(al_cdr(Xs), Np, Gets, Writes, Versions, Pending, Copies);
            false -> case (al_car(Xs) =:= 32) of
                true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                V = al_car(R),
                P = maps:get(V, Pending, nil),
                Dst = case (P =:= nil orelse P =:= []) of
                    true -> xa_obj_wasm_pp_copy_dst(al_cdr(R));
                    false -> nil
                end,
                case ((not (P =:= nil orelse P =:= [])) andalso (al_cdr(P) =:= maps:get(al_car(P), Versions, nil))) of
                    true -> xa_obj_wasm_pp_copies(al_cdr(R), Np, Gets, Writes, Versions, Pending, al_put(Copies, V, al_car(P)));
                    false -> case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                        (al_car(Dst) >= Np) andalso
                        (not (V =:= al_car(Dst))) andalso
                        (maps:get(al_car(Dst), Gets, nil) =:= 1) andalso
                        (maps:get(al_car(Dst), Writes, nil) =:= 1)) of
                        true -> xa_obj_wasm_pp_copies(
                            al_cdr(Dst),
                            Np,
                            Gets,
                            Writes,
                            xa_obj_wasm_pp_inc(Versions, al_car(Dst)),
                            al_put(Pending, al_car(Dst), al_cons(V, maps:get(V, Versions, nil))),
                            Copies
                        );
                        false -> xa_obj_wasm_pp_copies(al_cdr(R), Np, Gets, Writes, Versions, Pending, Copies)
                    end
                end;
                false -> case ((al_car(Xs) =:= 33) orelse (al_car(Xs) =:= 34)) of
                    true -> R_1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                    xa_obj_wasm_pp_copies(
                        al_cdr(R_1),
                        Np,
                        Gets,
                        Writes,
                        xa_obj_wasm_pp_inc(Versions, al_car(R_1)),
                        Pending,
                        Copies
                    );
                    false -> Rest = al_car(xa_obj_wasm_pp_copy_imm(al_car(Xs), al_cdr(Xs), nil)),
                    case al_truthy(xa_obj_wasm_pp_copy_barrier_p(al_car(Xs))) of
                        true -> xa_obj_wasm_pp_copies(Rest, Np, Gets, Writes, #{}, #{}, Copies);
                        false -> xa_obj_wasm_pp_copies(Rest, Np, Gets, Writes, Versions, Pending, Copies)
                    end
                end
            end
        end
    end.

%% Emit a pending `local.set` (pend >= 0) onto the reversed accumulator.
xa_obj_wasm_pp_flush(Pend, Acc) ->
    case (Pend < 0) of
        true -> Acc;
        false -> xa_obj_wasm_pp_lop(33, Pend, Acc)
    end.

%% Push a local.get/set/tee (op 32/33/34) of local v as a (loc op v) placeholder, renumbered by xa-obj-wasm-pp-fix.
xa_obj_wasm_pp_lop(Op, V, Acc) ->
    al_cons([loc, Op, V], Acc).

%% Shift a branch label that leaves the body (label >= depth d) past the w wrapper blocks.
xa_obj_wasm_pp_lbl(V, D, W) ->
    case (V >= D) of
        true -> al_wrap((V + W));
        false -> V
    end.

%% Copy br_table's k remaining labels, shifted by xa-obj-wasm-pp-lbl, returning (rest . acc).
xa_obj_wasm_pp_brt(Xs, K, D, W, Acc) ->
    case (K =< 0) of
        true -> al_cons(Xs, Acc);
        false ->
            R = xa_obj_wasm_pp_uleb(Xs, 0, 1),
            xa_obj_wasm_pp_brt(
                al_cdr(R),
                al_wrap((K - 1)),
                D,
                W,
                xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(al_car(R), D, W), Acc)
            )
    end.

%% Inverse of an integer comparison opcode (i32 and i64 eq/ne/lt/gt/le/ge, signed and unsigned), or -1.
xa_obj_wasm_pp_inv_cmp(Op) ->
    case ((Op =:= 70) orelse (Op =:= 81)) of
        true -> al_wrap((Op + 1));
        false -> case ((Op =:= 71) orelse (Op =:= 82)) of
            true -> al_wrap((Op - 1));
            false -> case (((Op >= 72) andalso (Op =< 75)) orelse ((Op >= 83) andalso (Op =< 86))) of
                true -> xa_obj_wasm_pp_inv_cmp_lo(Op);
                false -> case (((Op >= 76) andalso (Op =< 79)) orelse ((Op >= 87) andalso (Op =< 90))) of
                    true -> xa_obj_wasm_pp_inv_cmp_hi(Op);
                    false -> -1
                end
            end
        end
    end.

%% lt_s lt_u gt_s gt_u -> ge_s ge_u le_s le_u (i32 72..75 -> 78 79 76 77, i64 83..86 -> 89 90 87 88).
xa_obj_wasm_pp_inv_cmp_lo(Op) ->
    K = case (Op < 80) of
        true -> al_wrap((Op - 72));
        false -> al_wrap((Op - 83))
    end,
    Base = case (Op < 80) of
        true -> 76;
        false -> 87
    end,
    al_wrap((Base + case (K =:= 0) of
    true -> 2;
    false -> case (K =:= 1) of
        true -> 3;
        false -> case (K =:= 2) of
            true -> 0;
            false -> 1
        end
    end
end)).

%% le_s le_u ge_s ge_u -> gt_s gt_u lt_s lt_u (i32 76..79 -> 74 75 72 73, i64 87..90 -> 85 86 83 84).
xa_obj_wasm_pp_inv_cmp_hi(Op) ->
    K = case (Op < 80) of
        true -> al_wrap((Op - 76));
        false -> al_wrap((Op - 87))
    end,
    Base = case (Op < 80) of
        true -> 72;
        false -> 83
    end,
    al_wrap((Base + case (K =:= 0) of
    true -> 2;
    false -> case (K =:= 1) of
        true -> 3;
        false -> case (K =:= 2) of
            true -> 0;
            false -> 1
        end
    end
end)).

%% Swapped-operand equivalent of a commutative or flippable integer binary opcode (`op(b, a) == swap(op)(a, b)`), or -1.
xa_obj_wasm_pp_swap_binop(Op) ->
    case ((Op =:= 70) orelse
        (Op =:= 71) orelse
        (Op =:= 81) orelse
        (Op =:= 82) orelse
        (Op =:= 106) orelse
        (Op =:= 108) orelse
        (Op =:= 113) orelse
        (Op =:= 114) orelse
        (Op =:= 115) orelse
        (Op =:= 124) orelse
        (Op =:= 126) orelse
        (Op =:= 131) orelse
        (Op =:= 132) orelse
        (Op =:= 133)) of
        true -> Op;
        false -> case ((Op =:= 72) orelse
            (Op =:= 73) orelse
            (Op =:= 76) orelse
            (Op =:= 77) orelse
            (Op =:= 83) orelse
            (Op =:= 84) orelse
            (Op =:= 87) orelse
            (Op =:= 88)) of
            true -> al_wrap((Op + 2));
            false -> case ((Op =:= 74) orelse
                (Op =:= 75) orelse
                (Op =:= 78) orelse
                (Op =:= 79) orelse
                (Op =:= 85) orelse
                (Op =:= 86) orelse
                (Op =:= 89) orelse
                (Op =:= 90)) of
                true -> al_wrap((Op - 2));
                false -> -1
            end
        end
    end.

%% Collect the set of copy-source locals that have at least one copy alias in `copies`.
xa_obj_wasm_pp_aliased_srcs(Ks, Copies, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_obj_wasm_pp_aliased_srcs(al_cdr(Ks), Copies, al_put(M, maps:get(al_car(Ks), Copies, nil), true))
    end.

%% Parse one pure push instruction (`i32.const`, `i64.const`, `global.get`, or `local.get != pend`) for set-push-get fusion.
%% Returns `(rest-after-push . emitted-rev-bytes)` or nil.
xa_obj_wasm_pp_simple_push(Xs, Pend, Lp) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_pairp(al_car(Xs))) of
        true -> nil;
        false ->
            Op = al_car(Xs),
            case ((Op =:= 65) orelse (Op =:= 66) orelse (Op =:= 35)) of
                true -> R = xa_obj_wasm_pp_copy_imm(Op, al_cdr(Xs), [Op]),
                al_cons(al_car(R), al_cdr(R));
                false -> case (Op =:= 32) of
                    true -> R_1 = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                    Src = maps:get(al_car(R_1), al_nth(1, Lp), nil),
                    U = case (Src =:= nil orelse Src =:= []) of
                        true -> al_car(R_1);
                        false -> Src
                    end,
                    case ((al_car(R_1) =:= Pend) orelse
                        (U =:= Pend) orelse
                        (not al_null(xa_obj_wasm_pp_copy_dst(al_cdr(R_1))))) of
                        true -> nil;
                        false -> al_cons(al_cdr(R_1), xa_obj_wasm_pp_lop(32, U, nil))
                    end;
                    false -> nil
                end
            end
    end.

%% Match `pend` (unaliased 1-use `local.set pend`) followed by `simple-push; local.get pend; comm/flip-binop`.
%% Rejects any `pend` with copy aliases (`nth 2 lp`) so eliding `local.set pend` can never break alias reads.
xa_obj_wasm_pp_match_spg(Xs, Pend, Lp) ->
    case ((Pend < 0) orelse
        (not (maps:get(Pend, al_nth(0, Lp), nil) =:= 1)) orelse
        (not al_null(maps:get(Pend, al_nth(2, Lp), nil)))) of
        true -> nil;
        false ->
            P = xa_obj_wasm_pp_simple_push(Xs, Pend, Lp),
            case (P =:= nil orelse P =:= []) of
                true -> nil;
                false ->
                    Sk1 = xa_obj_wasm_pp_skip_dbg(al_car(P), nil),
                    R1 = al_car(Sk1),
                    case ((is_list(R1) andalso R1 =/= []) andalso (not al_pairp(al_car(R1))) andalso (al_car(R1) =:= 32)) of
                        true ->
                            G = xa_obj_wasm_pp_uleb(al_cdr(R1), 0, 1),
                            Sk2 = xa_obj_wasm_pp_skip_dbg(al_cdr(G), al_cdr(Sk1)),
                            R2 = al_car(Sk2),
                            case ((al_car(G) =:= Pend) andalso
                                (is_list(R2) andalso R2 =/= []) andalso
                                (not al_pairp(al_car(R2)))) of
                                true ->
                                    Sw = xa_obj_wasm_pp_swap_binop(al_car(R2)),
                                    case (Sw >= 0) of
                                        true -> [al_cdr(R2), Sw, xa_obj_wasm_pp_revcat(lists:reverse(al_cdr(Sk2)), al_cdr(P))];
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Rewrite a forward body into (body-rev . call-targets). `lp` holds `(gets copies aliased-srcs)`;
%% `lc` is 0 (none), 1 (last op was an invertible comparison), or 2 (last op was i64.extend_i32_{s,u}).
xa_obj_wasm_pp_rw(Xs, Lp, D, W, Pend, Lc, Cs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(xa_obj_wasm_pp_flush(Pend, Acc), Cs);
        false -> case al_pairp(al_car(Xs)) of
            true -> case (al_car(al_car(Xs)) =:= dbg) of
                true -> xa_obj_wasm_pp_rw(al_cdr(Xs), Lp, D, W, Pend, Lc, Cs, al_cons(al_car(Xs), Acc));
                false ->
                    xa_obj_wasm_pp_rw(
                        al_cdr(Xs),
                        Lp,
                        D,
                        W,
                        -1,
                        0,
                        Cs,
                        xa_obj_wasm_br_if(al_wrap((D + al_wrap((W - 1)))), xa_obj_wasm_pp_flush(Pend, Acc))
                    )
            end;
            false -> Spg = xa_obj_wasm_pp_match_spg(Xs, Pend, Lp),
            case (not (Spg =:= nil orelse Spg =:= [])) of
                true ->
                    Sw = al_nth(1, Spg),
                    xa_obj_wasm_pp_rw(
                        al_nth(0, Spg),
                        Lp,
                        D,
                        W,
                        -1,
                        case (xa_obj_wasm_pp_inv_cmp(Sw) >= 0) of
                            true -> 1;
                            false -> 0
                        end,
                        Cs,
                        al_cons(Sw, xa_obj_wasm_pp_revcat(lists:reverse(al_nth(2, Spg)), Acc))
                    );
                false ->
                    Op = al_car(Xs),
                    case (Op =:= 32) of
                        true -> R = xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1),
                        Dst = xa_obj_wasm_pp_copy_dst(al_cdr(R)),
                        Src = maps:get(al_car(R), al_nth(1, Lp), nil),
                        case ((not (Dst =:= nil orelse Dst =:= [])) andalso
                            (maps:get(al_car(Dst), al_nth(1, Lp), nil) =:= al_car(R))) of
                            true ->
                                xa_obj_wasm_pp_rw(
                                    al_cdr(Dst),
                                    Lp,
                                    D,
                                    W,
                                    Pend,
                                    Lc,
                                    Cs,
                                    al_cdr(xa_obj_wasm_pp_skip_dbg(al_cdr(R), Acc))
                                );
                            false ->
                                xa_obj_wasm_pp_rw_get(
                                    al_cdr(R),
                                    case (Src =:= nil orelse Src =:= []) of
                                        true -> al_car(R);
                                        false -> Src
                                    end,
                                    Lp,
                                    D,
                                    W,
                                    Pend,
                                    Lc,
                                    Cs,
                                    Acc
                                )
                        end;
                        false -> case ((Op =:= 33) orelse (Op =:= 34)) of
                            true -> xa_obj_wasm_pp_rw_set(Op, xa_obj_wasm_pp_uleb(al_cdr(Xs), 0, 1), Lp, D, W, Pend, Lc, Cs, Acc);
                            false -> case ((Op =:= 69) andalso (Lc =:= 1) andalso (Pend < 0)) of
                                true -> xa_obj_wasm_pp_rw(al_cdr(Xs), Lp, D, W, -1, 0, Cs, xa_obj_wasm_pp_inv_top(Acc));
                                false -> case ((Op =:= 167) andalso (Lc =:= 2) andalso (Pend < 0)) of
                                    true -> xa_obj_wasm_pp_rw(al_cdr(Xs), Lp, D, W, -1, 0, Cs, xa_obj_wasm_pp_drop_top(Acc));
                                    false -> xa_obj_wasm_pp_rw_op(Op, al_cdr(Xs), Lp, D, W, Cs, xa_obj_wasm_pp_flush(Pend, Acc))
                                end
                            end
                        end
                    end
            end
        end
    end.

%% Elide write-only locals while preserving the producer and its stack effect.
xa_obj_wasm_pp_rw_set(Op, R, Lp, D, W, Pend, Lc, Cs, Acc) ->
    V = al_car(R),
    A = xa_obj_wasm_pp_flush(Pend, Acc),
    case (al_null(maps:get(V, al_nth(0, Lp), nil)) andalso al_null(maps:get(V, al_nth(2, Lp), nil))) of
        true -> xa_obj_wasm_pp_rw(
            al_cdr(R),
            Lp,
            D,
            W,
            -1,
            0,
            Cs,
            case (Op =:= 33) of
                true -> xa_obj_wasm_drop(A);
                false -> A
            end
        );
        false -> case (Op =:= 33) of
            true -> xa_obj_wasm_pp_rw(
                al_cdr(R),
                Lp,
                D,
                W,
                V,
                case (Pend < 0) of
                    true -> Lc;
                    false -> 0
                end,
                Cs,
                A
            );
            false -> xa_obj_wasm_pp_rw(al_cdr(R), Lp, D, W, -1, 0, Cs, xa_obj_wasm_pp_lop(34, V, A))
        end
    end.

%% Fuse adjacent set/get of the same local, or elide both when no other read (direct or alias) can observe the store.
xa_obj_wasm_pp_rw_get(Xs, V, Lp, D, W, Pend, Lc, Cs, Acc) ->
    case (not (V =:= Pend)) of
        true -> xa_obj_wasm_pp_rw(
            Xs,
            Lp,
            D,
            W,
            -1,
            0,
            Cs,
            xa_obj_wasm_pp_lop(32, V, xa_obj_wasm_pp_flush(Pend, Acc))
        );
        false -> case ((maps:get(V, al_nth(0, Lp), nil) =:= 1) andalso al_null(maps:get(V, al_nth(2, Lp), nil))) of
            true -> xa_obj_wasm_pp_rw(Xs, Lp, D, W, -1, Lc, Cs, Acc);
            false -> xa_obj_wasm_pp_rw(Xs, Lp, D, W, -1, 0, Cs, xa_obj_wasm_pp_lop(34, V, Acc))
        end
    end.

%% Rewrite one non-local instruction op (immediates in xs) for xa-obj-wasm-pp-rw.
xa_obj_wasm_pp_rw_op(Op, Xs, Lp, D, W, Cs, Acc) ->
    case ((Op =:= 12) orelse (Op =:= 13)) of
        true -> R = xa_obj_wasm_pp_uleb(Xs, 0, 1),
        xa_obj_wasm_pp_rw(
            al_cdr(R),
            Lp,
            D,
            W,
            -1,
            0,
            Cs,
            xa_obj_wasm_uleb(xa_obj_wasm_pp_lbl(al_car(R), D, W), al_cons(Op, Acc))
        );
        false -> case (Op =:= 14) of
            true -> R_1 = xa_obj_wasm_pp_uleb(Xs, 0, 1),
            B = xa_obj_wasm_pp_brt(
                al_cdr(R_1),
                al_wrap((al_car(R_1) + 1)),
                D,
                W,
                xa_obj_wasm_uleb(al_car(R_1), al_cons(Op, Acc))
            ),
            xa_obj_wasm_pp_rw(al_car(B), Lp, D, W, -1, 0, Cs, al_cdr(B));
            false -> case ((Op =:= 16) orelse (Op =:= 18) orelse (Op =:= 210)) of
                true -> R_2 = xa_obj_wasm_pp_uleb(Xs, 0, 1),
                xa_obj_wasm_pp_rw(
                    al_cdr(R_2),
                    Lp,
                    D,
                    W,
                    -1,
                    0,
                    al_cons(al_car(R_2), Cs),
                    al_cons([call, Op, al_car(R_2)], Acc)
                );
                false -> R_3 = xa_obj_wasm_pp_copy_imm(Op, Xs, al_cons(Op, Acc)),
                D2 = case (((Op >= 2) andalso (Op =< 4)) orelse (Op =:= 6)) of
                    true -> al_wrap((D + 1));
                    false -> case (Op =:= 11) of
                        true -> al_wrap((D - 1));
                        false -> D
                    end
                end,
                Lc2 = case (xa_obj_wasm_pp_inv_cmp(Op) >= 0) of
                    true -> 1;
                    false -> case ((Op =:= 172) orelse (Op =:= 173)) of
                        true -> 2;
                        false -> 0
                    end
                end,
                xa_obj_wasm_pp_rw(al_car(R_3), Lp, D2, W, -1, Lc2, Cs, al_cdr(R_3))
            end
        end
    end.

%% Opcodes after which the operand stack is polymorphic (unreachable, br, br_table, return, the tail calls, throw).
xa_obj_wasm_pp_noreturn_p(Op) ->
    ((Op =:= 0) orelse
        (Op =:= 8) orelse
        (Op =:= 9) orelse
        (Op =:= 12) orelse
        (Op =:= 14) orelse
        (Op =:= 15) orelse
        (Op =:= 18) orelse
        (Op =:= 19)).

%% Post-process one forward body of a function with np parameters, declared locals (valtypes of indices np, np+1,
%% ...), result valtypes rv and trap function index trap-fn. Returns (list body-rev call-targets locals local-remap):
%% unused locals are dropped and the most used ones take the indices below 128 (one-byte LEB). A body that ends
%% reachable gets an inner result block plus `return` inside the trap block.
xa_obj_wasm_pp_body(Body, Np, Locals, Rv, TrapFn) ->
    R = xa_obj_wasm_pp_body_rw(Body, Np, Locals, Rv, TrapFn),
    Lr = xa_obj_wasm_pp_relocal(al_car(R), Np, Locals),
    [al_car(R), al_cdr(R), al_car(Lr), al_cdr(Lr)].

%% Rewrite pass plus trap block wrapper of xa-obj-wasm-pp-body, returning (body-rev . call-targets).
xa_obj_wasm_pp_body_rw(Body, Np, Locals, Rv, TrapFn) ->
    Sc = xa_obj_wasm_pp_scan(Body, #{}, #{}, 0, -1),
    Copies = case (Locals =:= nil orelse Locals =:= []) of
        true -> #{};
        false -> xa_obj_wasm_pp_copies(Body, Np, al_nth(0, Sc), al_nth(1, Sc), #{}, #{}, #{})
    end,
    Ntbr = al_nth(2, Sc),
    W = case (Ntbr =:= 0) of
        true -> 0;
        false -> case al_truthy(xa_obj_wasm_pp_noreturn_p(al_nth(3, Sc))) of
            true -> 1;
            false -> 2
        end
    end,
    MvChk = case ((W =:= 2) andalso (not (Rv =:= nil orelse Rv =:= [])) andalso (not al_null(al_cdr(Rv)))) of
        true -> error("wasm-pp: multi-value return unsupported in trap wrapper");
        false -> true
    end,
    Pre = case (W =:= 0) of
        true -> nil;
        false -> case (W =:= 1) of
            true -> xa_obj_wasm_block(64, nil);
            false -> xa_obj_wasm_block(
                case (Rv =:= nil orelse Rv =:= []) of
                    true -> 64;
                    false -> al_car(Rv)
                end,
                xa_obj_wasm_block(64, nil)
            )
        end
    end,
    Aliased = xa_obj_wasm_pp_aliased_srcs(maps:keys(Copies), Copies, #{}),
    R = xa_obj_wasm_pp_rw(Body, [al_nth(0, Sc), Copies, Aliased], 0, W, -1, 0, nil, Pre),
    case (W =:= 0) of
        true -> R;
        false -> Tail = case (W =:= 2) of
            true -> xa_obj_wasm_end(xa_obj_wasm_return(xa_obj_wasm_end(al_car(R))));
            false -> xa_obj_wasm_end(al_car(R))
        end,
        [xa_obj_wasm_unreachable(al_cons([call, 16, TrapFn], Tail)) | al_cons(TrapFn, al_cdr(R))]
    end.

%% Use counts of the (loc op v) placeholders of a reversed body.
xa_obj_wasm_pp_lcount(Rev, M) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> M;
        false -> case (al_pairp(al_car(Rev)) andalso (al_car(al_car(Rev)) =:= loc)) of
            true -> xa_obj_wasm_pp_lcount(al_cdr(Rev), xa_obj_wasm_pp_inc(M, al_nth(2, al_car(Rev))));
            false -> xa_obj_wasm_pp_lcount(al_cdr(Rev), M)
        end
    end.

%% Sort entries (negated-count index valtype) of the used declared locals from index i.
xa_obj_wasm_pp_lents(Ls, I, Cnt, Acc) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = maps:get(I, Cnt, nil),
            xa_obj_wasm_pp_lents(
                al_cdr(Ls),
                al_wrap((I + 1)),
                Cnt,
                case (C =:= nil orelse C =:= []) of
                    true -> Acc;
                    false -> al_cons([al_wrap((0 - C)), I, al_car(Ls)], Acc)
                end
            )
    end.

%% Re-key entries (k index valtype) by valtype for grouping same-typed locals into one declaration run.
xa_obj_wasm_pp_bytype(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_obj_wasm_pp_bytype(al_cdr(Es), al_cons(al_cons(al_nth(2, al_car(Es)), al_car(Es)), Acc))
    end.

%% Split a list after its first n elements: (prefix . rest).
xa_obj_wasm_pp_split(Xs, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N =< 0)) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xa_obj_wasm_pp_split(al_cdr(Xs), al_wrap((N - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Assign indices from next to (type . (k index valtype)) entries: (locals-rev . remap).
xa_obj_wasm_pp_lassign(Es, Next, Lacc, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> al_cons(Lacc, M);
        false ->
            E = al_cdr(al_car(Es)),
            xa_obj_wasm_pp_lassign(
                al_cdr(Es),
                al_wrap((Next + 1)),
                al_cons(al_nth(2, E), Lacc),
                al_put(M, al_nth(1, E), Next)
            )
    end.

%% New local declarations and old -> new local index map: used locals only, the (128 - np) most used first (each
%% group sorted by valtype so declarations stay a few runs), parameters unchanged.
xa_obj_wasm_pp_relocal(Rev, Np, Locals) ->
    Es = xa_air_ra_sort_car(xa_obj_wasm_pp_lents(Locals, Np, xa_obj_wasm_pp_lcount(Rev, #{}), nil)),
    Sp = xa_obj_wasm_pp_split(Es, al_wrap((128 - Np)), nil),
    Hot = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(al_car(Sp), nil)),
    Cold = xa_air_ra_sort_car(xa_obj_wasm_pp_bytype(al_cdr(Sp), nil)),
    A1 = xa_obj_wasm_pp_lassign(Hot, Np, nil, #{}),
    A2 = xa_obj_wasm_pp_lassign(Cold, al_wrap((Np + xa_obj_wasm_len(Hot))), al_car(A1), al_cdr(A1)),
    al_cons(lists:reverse(al_car(A2)), al_cdr(A2)).

%% Turn a post-processed reversed body into forward bytes, renumbering (call op idx) placeholders through remap and
%% (loc op idx) placeholders through the local map lmap (indices it does not hold, the parameters, stay).
xa_obj_wasm_pp_fix(Rev, Remap, Lmap, Out) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> Out;
        false -> case al_pairp(al_car(Rev)) of
            true -> X = al_car(Rev),
            case (al_car(X) =:= dbg) of
                true -> xa_obj_wasm_pp_fix(al_cdr(Rev), Remap, Lmap, Out);
                false ->
                    V = al_nth(2, X),
                    N = case (al_car(X) =:= loc) of
                        true ->
                            L = maps:get(V, Lmap, nil),
                            case (L =:= nil orelse L =:= []) of
                                true -> V;
                                false -> L
                            end;
                        false -> maps:get(V, Remap, nil)
                    end,
                    xa_obj_wasm_pp_fix(
                        al_cdr(Rev),
                        Remap,
                        Lmap,
                        al_cons(al_nth(1, X), xa_obj_wasm_pp_revcat(xa_obj_wasm_uleb(N, nil), Out))
                    )
            end;
            false -> xa_obj_wasm_pp_fix(al_cdr(Rev), Remap, Lmap, al_cons(al_car(Rev), Out))
        end
    end.

%% Convert `(tail-len . src)` markers recorded from end-of-body into exact forward `(rel-off . src)` offsets.
xa_obj_wasm_pp_dbg_offs(Ds, Total, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_obj_wasm_pp_dbg_offs(
                al_cdr(Ds),
                Total,
                al_cons(al_cons(al_wrap((Total - al_car(al_car(Ds)))), al_cdr(al_car(Ds))), Acc)
            )
    end.

%% Like `xa-obj-wasm-pp-fix`, returning `(list forward-bytes exact-dbg-rows (cons total-bytes local-uses-map))`
%% with zero `(dbg src)` markers left in bytes and exact `(op tlen-start tlen-end)` access spans per final local.
xa_obj_wasm_pp_fix_dbg(Rev, Remap, Lmap, Out, Tlen, Ds, Luse) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> [Out, xa_obj_wasm_pp_dbg_offs(Ds, Tlen, nil), al_cons(Tlen, Luse)];
        false -> case al_pairp(al_car(Rev)) of
            true -> X = al_car(Rev),
            case (al_car(X) =:= dbg) of
                true ->
                    xa_obj_wasm_pp_fix_dbg(
                        al_cdr(Rev),
                        Remap,
                        Lmap,
                        Out,
                        Tlen,
                        al_cons(al_cons(Tlen, al_nth(1, X)), Ds),
                        Luse
                    );
                false ->
                    IsLoc = (al_car(X) =:= loc),
                    V = al_nth(2, X),
                    N = case al_truthy(IsLoc) of
                        true ->
                            L = maps:get(V, Lmap, nil),
                            case (L =:= nil orelse L =:= []) of
                                true -> V;
                                false -> L
                            end;
                        false -> maps:get(V, Remap, nil)
                    end,
                    Ub = xa_obj_wasm_uleb(N, nil),
                    Tlen1 = al_wrap((Tlen + al_wrap((1 + xa_obj_wasm_len(Ub))))),
                    Luse1 = case al_truthy(IsLoc) of
                        true -> al_put(Luse, N, al_cons([al_nth(1, X), Tlen1, Tlen], maps:get(N, Luse, nil)));
                        false -> Luse
                    end,
                    xa_obj_wasm_pp_fix_dbg(
                        al_cdr(Rev),
                        Remap,
                        Lmap,
                        al_cons(al_nth(1, X), xa_obj_wasm_pp_revcat(Ub, Out)),
                        Tlen1,
                        Ds,
                        Luse1
                    )
            end;
            false -> xa_obj_wasm_pp_fix_dbg(
                al_cdr(Rev),
                Remap,
                Lmap,
                al_cons(al_car(Rev), Out),
                al_wrap((Tlen + 1)),
                Ds,
                Luse
            )
        end
    end.

%% Prepend the reverse of xs onto acc.
xa_obj_wasm_pp_revcat(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_pp_revcat(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Map function index -> call targets of post-processed funcs (typeidx locals body-rev targets) starting at nimp.
xa_obj_wasm_pp_callmap(Fs, I, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false -> xa_obj_wasm_pp_callmap(al_cdr(Fs), al_wrap((I + 1)), al_put(M, I, al_nth(3, al_car(Fs))))
    end.

%% Mark every function index reachable from the worklist through the call map.
xa_obj_wasm_pp_reach(Work, Cm, Seen) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> Seen;
        false -> case (not al_null(maps:get(al_car(Work), Seen, nil))) of
            true -> xa_obj_wasm_pp_reach(al_cdr(Work), Cm, Seen);
            false -> xa_obj_wasm_pp_reach(
                xa_append_fast(maps:get(al_car(Work), Cm, nil), al_cdr(Work)),
                Cm,
                al_put(Seen, al_car(Work), true)
            )
        end
    end.

%% Identity index map for the nimp imported functions.
xa_obj_wasm_pp_imp_map(I, N, M) ->
    case (I >= N) of
        true -> M;
        false -> xa_obj_wasm_pp_imp_map(al_wrap((I + 1)), N, al_put(M, I, I))
    end.

%% Assign consecutive new indices (from next) to the reachable functions, returning the old -> new map.
xa_obj_wasm_pp_renum(Fs, I, Next, Seen, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false -> case al_null(maps:get(I, Seen, nil)) of
            true -> xa_obj_wasm_pp_renum(al_cdr(Fs), al_wrap((I + 1)), Next, Seen, M);
            false -> xa_obj_wasm_pp_renum(al_cdr(Fs), al_wrap((I + 1)), al_wrap((Next + 1)), Seen, al_put(M, I, Next))
        end
    end.

%% Final encoder funcs (typeidx locals body) of the reachable functions (typeidx locals body-rev targets local-map),
%% in index order.
xa_obj_wasm_pp_keep(Fs, I, Seen, Remap, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(maps:get(I, Seen, nil)) of
            true -> xa_obj_wasm_pp_keep(al_cdr(Fs), al_wrap((I + 1)), Seen, Remap, Acc);
            false -> F = al_car(Fs),
            xa_obj_wasm_pp_keep(
                al_cdr(Fs),
                al_wrap((I + 1)),
                Seen,
                Remap,
                al_cons([al_nth(0, F), al_nth(1, F), xa_obj_wasm_pp_fix(al_nth(2, F), Remap, al_nth(4, F), nil)], Acc)
            )
        end
    end.

%% Accumulate call-site counts of targets `ts` into `m`.
xa_obj_wasm_pp_add_calls(Ts, M) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> M;
        false -> xa_obj_wasm_pp_add_calls(al_cdr(Ts), xa_obj_wasm_pp_inc(M, al_car(Ts)))
    end.

%% Count total call occurrences to every function across all reachable bodies in `fs`.
xa_obj_wasm_pp_call_counts(Fs, I, Seen, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false -> case al_null(maps:get(I, Seen, nil)) of
            true -> xa_obj_wasm_pp_call_counts(al_cdr(Fs), al_wrap((I + 1)), Seen, M);
            false -> xa_obj_wasm_pp_call_counts(
                al_cdr(Fs),
                al_wrap((I + 1)),
                Seen,
                xa_obj_wasm_pp_add_calls(al_nth(3, al_car(Fs)), M)
            )
        end
    end.

%% Collect `(neg-call-count . (old-idx . fn-rec))` pairs for reachable functions so hot callees get 1-byte indices.
xa_obj_wasm_pp_hot_ents(Fs, I, Seen, Cnts, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(maps:get(I, Seen, nil)) of
            true -> xa_obj_wasm_pp_hot_ents(al_cdr(Fs), al_wrap((I + 1)), Seen, Cnts, Acc);
            false -> C = begin
                V = maps:get(I, Cnts, nil),
                case (V =:= nil orelse V =:= []) of
                    true -> 0;
                    false -> V
                end
            end,
            xa_obj_wasm_pp_hot_ents(
                al_cdr(Fs),
                al_wrap((I + 1)),
                Seen,
                Cnts,
                al_cons([al_wrap((0 - C)) | al_cons(I, al_car(Fs))], Acc)
            )
        end
    end.

%% Assign consecutive new indices from `next` to sorted `(neg-cnt . (old-idx . fn-rec))` entries.
xa_obj_wasm_pp_hot_renum(Es, Next, M) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> M;
        false ->
            xa_obj_wasm_pp_hot_renum(
                al_cdr(Es),
                al_wrap((Next + 1)),
                al_put(M, al_car(al_cdr(al_car(Es))), Next)
            )
    end.

%% Materialize sorted surviving functions in their final index order, renumbering calls and locals.
xa_obj_wasm_pp_hot_keep(Es, Remap, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_cdr(al_cdr(al_car(Es))),
            xa_obj_wasm_pp_hot_keep(
                al_cdr(Es),
                Remap,
                al_cons([al_nth(0, F), al_nth(1, F), xa_obj_wasm_pp_fix(al_nth(2, F), Remap, al_nth(4, F), nil)], Acc)
            )
    end.

%% Compare two `(neg-cnt . (old-idx . fn-rec))` entries deterministically by `(neg-cnt, old-idx)` ascending.
xa_obj_wasm_pp_hot_lt(A, B) ->
    ((al_car(A) < al_car(B)) orelse
        ((al_car(A) =:= al_car(B)) andalso (al_car(al_cdr(A)) < al_car(al_cdr(B))))).

%% Merge two sorted hot-entry lists preserving `(neg-cnt, old-idx)` order.
xa_obj_wasm_pp_hot_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_obj_wasm_pp_revcat(B, Acc);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_obj_wasm_pp_revcat(A, Acc);
            false -> case al_truthy(xa_obj_wasm_pp_hot_lt(al_car(A), al_car(B))) of
                true -> xa_obj_wasm_pp_hot_merge(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_obj_wasm_pp_hot_merge(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Wrap each entry as a 1-element sorted run for tail-recursive bottom-up merge sort.
xa_obj_wasm_pp_hot_runs(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false -> xa_obj_wasm_pp_hot_runs(al_cdr(Es), al_cons([al_car(Es)], Acc))
    end.

%% Merge adjacent sorted run pairs in one tail-recursive pass.
xa_obj_wasm_pp_hot_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> Acc;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_cons(al_car(Runs), Acc);
            false -> xa_obj_wasm_pp_hot_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(lists:reverse(xa_obj_wasm_pp_hot_merge(al_car(Runs), al_car(al_cdr(Runs)), nil)), Acc)
            )
        end
    end.

%% Repeatedly merge sorted runs until one sorted list remains (100% tail-recursive, Stage-0 safe).
xa_obj_wasm_pp_hot_fold(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_pass(Runs, nil))
        end
    end.

%% Deterministic tail-recursive merge sort of `(neg-cnt . (old-idx . fn-rec))` by `(neg-cnt, old-idx)` ascending.
xa_obj_wasm_pp_sort_hot(Es) ->
    xa_obj_wasm_pp_hot_fold(xa_obj_wasm_pp_hot_runs(Es, nil)).

%% Drop every defined function that the roots (exported, table and start function indices) cannot reach. Returns
%% (funcs . remap): encoder funcs plus the old -> new function index map (imports keep their indices). When more
%% than 128 functions survive, sort by `(neg-call-count, old-index)` so hot callees take 1-byte LEB indices.
xa_obj_wasm_pp_shake(Fs, Nimp, Roots) ->
    Seen = xa_obj_wasm_pp_reach(Roots, xa_obj_wasm_pp_callmap(Fs, Nimp, #{}), #{}),
    ImpM = xa_obj_wasm_pp_imp_map(0, Nimp, #{}),
    case (al_wrap((Nimp + al_len(Seen))) =< 128) of
        true ->
            Remap = xa_obj_wasm_pp_renum(Fs, Nimp, Nimp, Seen, ImpM),
            al_cons(xa_obj_wasm_pp_keep(Fs, Nimp, Seen, Remap, nil), Remap);
        false ->
            Cnts = xa_obj_wasm_pp_call_counts(Fs, Nimp, Seen, #{}),
            Sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(Fs, Nimp, Seen, Cnts, nil)),
            Remap_1 = xa_obj_wasm_pp_hot_renum(Sorted, Nimp, ImpM),
            al_cons(xa_obj_wasm_pp_hot_keep(Sorted, Remap_1, nil), Remap_1)
    end.

%% Like `xa-obj-wasm-pp-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
xa_obj_wasm_pp_keep_dbg(Fs, I, Seen, Remap, Acc, Dacc, Lacc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [lists:reverse(Acc), lists:reverse(Dacc), lists:reverse(Lacc)];
        false -> case al_null(maps:get(I, Seen, nil)) of
            true -> xa_obj_wasm_pp_keep_dbg(al_cdr(Fs), al_wrap((I + 1)), Seen, Remap, Acc, Dacc, Lacc);
            false -> F = al_car(Fs),
            Fxr = xa_obj_wasm_pp_fix_dbg(al_nth(2, F), Remap, al_nth(4, F), nil, 0, nil, #{}),
            xa_obj_wasm_pp_keep_dbg(
                al_cdr(Fs),
                al_wrap((I + 1)),
                Seen,
                Remap,
                al_cons([al_nth(0, F), al_nth(1, F), al_nth(0, Fxr)], Acc),
                al_cons(al_nth(1, Fxr), Dacc),
                al_cons(al_cons(al_nth(4, F), al_nth(2, Fxr)), Lacc)
            )
        end
    end.

%% Like `xa-obj-wasm-pp-hot-keep`, returning `(list funcs-fwd exact-dbg-rows-fwd lmaps-fwd)`.
xa_obj_wasm_pp_hot_keep_dbg(Es, Remap, Acc, Dacc, Lacc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> [lists:reverse(Acc), lists:reverse(Dacc), lists:reverse(Lacc)];
        false ->
            F = al_cdr(al_cdr(al_car(Es))),
            Fxr = xa_obj_wasm_pp_fix_dbg(al_nth(2, F), Remap, al_nth(4, F), nil, 0, nil, #{}),
            xa_obj_wasm_pp_hot_keep_dbg(
                al_cdr(Es),
                Remap,
                al_cons([al_nth(0, F), al_nth(1, F), al_nth(0, Fxr)], Acc),
                al_cons(al_nth(1, Fxr), Dacc),
                al_cons(al_cons(al_nth(4, F), al_nth(2, Fxr)), Lacc)
            )
    end.

%% Like `xa-obj-wasm-pp-shake`, returning `(list funcs remap exact-dbg-rows lmaps)` with exact post-shake byte offsets.
xa_obj_wasm_pp_shake_dbg(Fs, Nimp, Roots) ->
    Seen = xa_obj_wasm_pp_reach(Roots, xa_obj_wasm_pp_callmap(Fs, Nimp, #{}), #{}),
    ImpM = xa_obj_wasm_pp_imp_map(0, Nimp, #{}),
    case (al_wrap((Nimp + al_len(Seen))) =< 128) of
        true ->
            Remap = xa_obj_wasm_pp_renum(Fs, Nimp, Nimp, Seen, ImpM),
            Kr = xa_obj_wasm_pp_keep_dbg(Fs, Nimp, Seen, Remap, nil, nil, nil),
            [al_nth(0, Kr), Remap, al_nth(1, Kr), al_nth(2, Kr)];
        false ->
            Cnts = xa_obj_wasm_pp_call_counts(Fs, Nimp, Seen, #{}),
            Sorted = xa_obj_wasm_pp_sort_hot(xa_obj_wasm_pp_hot_ents(Fs, Nimp, Seen, Cnts, nil)),
            Remap_1 = xa_obj_wasm_pp_hot_renum(Sorted, Nimp, ImpM),
            Kr_1 = xa_obj_wasm_pp_hot_keep_dbg(Sorted, Remap_1, nil, nil, nil),
            [al_nth(0, Kr_1), Remap_1, al_nth(1, Kr_1), al_nth(2, Kr_1)]
    end.

%% Record per-user-function Wasm local map, local types, param types, `dbg-locals`, and `ipa-owner` on `mc` under `-g`.
xa_obj_wasm_rec_dbg_vmap(Mc, RtP, Nm, Fn, Fx, Pv) ->
    case (al_truthy(RtP) orelse al_null(xa_be_wasm_o(Mc, "dbg"))) of
        true -> Mc;
        false ->
            Vm0 = maps:get("dbg-vmaps", Mc, nil),
            Attrs = xa_air_fn_attrs(Fn),
            Dl = xa_air_v_get_attr(Attrs, "dbg-locals"),
            Ioa = xa_air_v_get_attr(Attrs, "ipa-owner"),
            _Th1 = case ((is_list(Ioa) andalso Ioa =/= []) andalso is_list(al_cdr(Ioa))) of
                true -> al_cdr(Ioa);
                false -> nil
            end,
            _Th2 = al_vec([
                maps:get("loc", Fx, nil),
                maps:get("lvt", Fx, nil),
                Pv,
                case (is_list(Dl) andalso Dl =/= []) of
                    true -> al_cdr(Dl);
                    false -> nil
                end,
                _Th1
            ]),
            _Th3 = al_put(case is_map(Vm0) of
    true -> Vm0;
    false -> #{}
end, al_str(Nm), _Th2),
            al_put(Mc, "dbg-vmaps", _Th3)
    end.

%% Map final user function index -> t for original user range `[i, end)` through `remap`.
% local
xa_obj_wasm_dw_user_set(I, End, Remap, M) ->
    case (I >= End) of
        true -> M;
        false ->
            Ni = maps:get(I, Remap, nil),
            xa_obj_wasm_dw_user_set(
                al_wrap((I + 1)),
                End,
                Remap,
                case (Ni =:= nil orelse Ni =:= []) of
                    true -> M;
                    false -> al_put(M, Ni, true)
                end
            )
    end.

%% Look up `(file . line)` for Wasm debug function name `nm` in source scan `lmap`.
% local
xa_obj_wasm_dw_fl(Nm, Lmap) ->
    K = xa_dw_line_key(Nm),
    H = maps:get(Nm, Lmap, nil),
    case (H =:= nil orelse H =:= []) of
        true -> maps:get(K, Lmap, nil);
        false -> H
    end.

%% Build DWARF subprogram records `(list name file line low sz stmts lmap luse disp-name)` for resolved user functions.
% local
xa_obj_wasm_dw_subs(Spans, Names, Drows, Lmaps, UserSet, Lmap, DbgVmaps, Idx, Acc) ->
    case (Spans =:= nil orelse Spans =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Sp = al_car(Spans),
            Low = al_car(Sp),
            Sz = al_cdr(Sp),
            Nm = case (is_list(Names) andalso Names =/= []) of
                true -> al_car(Names);
                false -> nil
            end,
            Stmts = case (is_list(Drows) andalso Drows =/= []) of
                true -> al_car(Drows);
                false -> nil
            end,
            LmRec = case (is_list(Lmaps) andalso Lmaps =/= []) of
                true -> al_car(Lmaps);
                false -> nil
            end,
            Lm = case (is_list(LmRec) andalso LmRec =/= []) of
                true -> al_car(LmRec);
                false -> nil
            end,
            Luse = case (is_list(LmRec) andalso LmRec =/= []) of
                true -> al_cdr(LmRec);
                false -> nil
            end,
            Vmr = case (is_list(Nm) andalso is_map(DbgVmaps)) of
                true -> maps:get(Nm, DbgVmaps, nil);
                false -> nil
            end,
            Own = case ((is_tuple(Vmr) andalso element(1, Vmr) =:= al_vec) andalso
                (al_len(Vmr) > 4) andalso
                is_list(al_at(Vmr, 4))) of
                true -> al_at(Vmr, 4);
                false -> nil
            end,
            Dnm = case is_list(Own) of
                true -> Own;
                false -> case is_list(Nm) of
                    true -> xa_dw_strip_twin(Nm);
                    false -> Nm
                end
            end,
            Fl = case ((not al_null(maps:get(Idx, UserSet, nil))) andalso is_list(Dnm) andalso (Sz > 0)) of
                true -> xa_obj_wasm_dw_fl(Dnm, Lmap);
                false -> nil
            end,
            xa_obj_wasm_dw_subs(
                al_cdr(Spans),
                case (is_list(Names) andalso Names =/= []) of
                    true -> al_cdr(Names);
                    false -> nil
                end,
                case (is_list(Drows) andalso Drows =/= []) of
                    true -> al_cdr(Drows);
                    false -> nil
                end,
                case (is_list(Lmaps) andalso Lmaps =/= []) of
                    true -> al_cdr(Lmaps);
                    false -> nil
                end,
                UserSet,
                Lmap,
                DbgVmaps,
                al_wrap((Idx + 1)),
                case (Fl =:= nil orelse Fl =:= []) of
                    true -> Acc;
                    false -> al_cons([Nm, al_car(Fl), al_cdr(Fl), Low, Sz, Stmts, Lm, Luse, Dnm], Acc)
                end
            )
    end.

%% Compute `(cons min-low max-end)` across subprogram records `subs`.
% local
xa_obj_wasm_dw_bounds(Subs, Lo, Hi) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> al_cons(Lo, Hi);
        false ->
            S = al_car(Subs),
            A = al_nth(3, S),
            B = al_wrap((A + al_nth(4, S))),
            xa_obj_wasm_dw_bounds(
                al_cdr(Subs),
                case (A < Lo) of
                    true -> A;
                    false -> Lo
                end,
                case (B > Hi) of
                    true -> B;
                    false -> Hi
                end
            )
    end.

%% DWARF v4 `.debug_abbrev` for WebAssembly (`addr_size = 4`, params/locals via `DW_OP_WASM_location`, inlines, structs).
% local
xa_obj_wasm_dw_abbrev() ->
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
            16,
            23,
            17,
            1,
            18,
            6,
            0,
            0,
            2,
            46,
            0,
            3,
            14,
            58,
            6,
            59,
            6,
            17,
            1,
            18,
            6,
            0,
            0,
            3,
            46,
            1,
            3,
            14,
            58,
            6,
            59,
            6,
            17,
            1,
            18,
            6,
            0,
            0,
            4,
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
            5,
            5,
            0,
            3,
            14,
            73,
            19,
            2,
            24,
            0,
            0,
            6,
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
            7,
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
            8,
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
            9,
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
            10,
            19,
            1,
            3,
            14,
            11,
            15,
            0,
            0,
            11,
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
            12,
            15,
            0,
            11,
            11,
            73,
            19,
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
            0
        ])
    ).

%% Encode `DW_OP_WASM_location 0x00 <uleb128 idx>, DW_OP_stack_value` as a `DW_FORM_exprloc` byte string.
% local
xa_obj_wasm_dw_loc_expr(Idx) ->
    E = xa_dw_join([xa_dw_u8(237), xa_dw_u8(0), xa_dw_uleb(Idx), xa_dw_u8(159)]),
    (xa_dw_uleb(al_len(E)) ++ E).

%% Emit one Wasm DWARF base type (abbrev 4) into `st`, returning `(bytes . st1)`.
% local
xa_obj_wasm_dw_one_bt(Name, Enc, Sz, St) ->
    Sr = xa_dw_strtab_add(Name, St),
    al_cons(xa_dw_join([xa_dw_u8(4), xa_dw_u32(al_car(Sr)), xa_dw_u8(Enc), xa_dw_u8(Sz)]), al_cdr(Sr)).

%% Emit the four Wasm base types (`aln_value`, `i64`, `f64`, `b1`) from CU offset `off`: `#(bytes ty-map st1)`.
% local
xa_obj_wasm_dw_base_types(Off, St) ->
    R0 = xa_obj_wasm_dw_one_bt("aln_value", 5, 8, St),
    O1 = al_wrap((Off + 7)),
    R1 = xa_obj_wasm_dw_one_bt("i64", 5, 8, al_cdr(R0)),
    O2 = al_wrap((O1 + 7)),
    R2 = xa_obj_wasm_dw_one_bt("f64", 4, 8, al_cdr(R1)),
    O3 = al_wrap((O2 + 7)),
    R3 = xa_obj_wasm_dw_one_bt("b1", 2, 1, al_cdr(R2)),
    Tm = al_put(al_put(al_put(al_put(#{}, "val", Off), "i64", O1), "f64", O2), "b1", O3),
    al_vec([xa_dw_join([al_car(R0), al_car(R1), al_car(R2), al_car(R3)]), Tm, al_cdr(R3)]).

%% Emit Wasm `DW_TAG_member` DIEs (abbrev 11) for struct fields `fs`: `(bytes . st1)`.
% local
xa_obj_wasm_dw_members(Fs, TyMap, St, Parts) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Parts)), St);
        false ->
            F = al_car(Fs),
            Sr = xa_dw_strtab_add(al_at(F, 0), St),
            T0 = maps:get(al_at(F, 1), TyMap, nil),
            Ty = case is_number(T0) of
                true -> T0;
                false -> maps:get("val", TyMap, nil)
            end,
            Die = xa_dw_join([xa_dw_u8(11), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty), xa_dw_uleb(al_at(F, 2))]),
            xa_obj_wasm_dw_members(al_cdr(Fs), TyMap, al_cdr(Sr), al_cons(Die, Parts))
    end.

%% Emit Wasm `DW_TAG_structure_type` + `DW_TAG_member` + `DW_TAG_pointer_type` DIEs: `#(bytes ty-map1 st1)`.
% local
xa_obj_wasm_dw_structs(Specs, TyMap, Off, St, Parts) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Parts)), TyMap, St]);
        false ->
            Sp = al_car(Specs),
            Sr = xa_dw_strtab_add(al_at(Sp, 0), St),
            Head = xa_dw_join([xa_dw_u8(10), xa_dw_u32(al_car(Sr)), xa_dw_uleb(al_at(Sp, 2))]),
            Mr = xa_obj_wasm_dw_members(al_at(Sp, 3), TyMap, al_cdr(Sr), nil),
            Sdie = xa_dw_join([Head, al_car(Mr), xa_dw_u8(0)]),
            Slen = al_len(Sdie),
            Poff = al_wrap((Off + Slen)),
            Pdie = xa_dw_join([xa_dw_u8(12), xa_dw_u8(4), xa_dw_u32(Off)]),
            Tlen = al_wrap((Slen + al_len(Pdie))),
            xa_obj_wasm_dw_structs(
                al_cdr(Specs),
                al_put(TyMap, al_at(Sp, 1), Poff),
                al_wrap((Off + Tlen)),
                al_cdr(Mr),
                [Pdie | al_cons(Sdie, Parts)]
            )
    end.

%% Emit Wasm abstract `DW_TAG_subprogram` DIEs (abbrev 7) for inlined `callees`: `#(bytes abs-map st1)`.
% local
xa_obj_wasm_dw_abs_subs(Callees, Lmap, Off, St, Parts, M) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Parts)), M, St]);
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
            Die = xa_dw_join([xa_dw_u8(7), xa_dw_u32(al_car(Sr)), xa_dw_uleb(File), xa_dw_uleb(Line), xa_dw_u8(1)]),
            xa_obj_wasm_dw_abs_subs(
                al_cdr(Callees),
                Lmap,
                al_wrap((Off + al_len(Die))),
                al_cdr(Sr),
                al_cons(Die, Parts),
                al_put(M, Nm, Off)
            )
    end.

%% Build `#(abs-lo abs-hi chain)` segments for inline tree construction from one Wasm function's `(rel-off . src)` rows.
% local
xa_obj_wasm_dw_inl_segs(Stmts, Low, Sz, Acc) ->
    case (Stmts =:= nil orelse Stmts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Stmts),
            Rest = al_cdr(Stmts),
            Ro = al_car(R),
            Ch = xa_dws_src_chain(al_cdr(R)),
            Nxt = case ((is_list(Rest) andalso Rest =/= []) andalso (al_car(al_car(Rest)) < Sz)) of
                true -> al_car(al_car(Rest));
                false -> Sz
            end,
            xa_obj_wasm_dw_inl_segs(
                Rest,
                Low,
                Sz,
                case ((Ro >= 0) andalso (Ro < Nxt)) of
                    true -> al_cons(al_vec([al_wrap((Low + Ro)), al_wrap((Low + Nxt)), Ch]), Acc);
                    false -> Acc
                end
            )
    end.

%% Build map `sub-low -> inline-tree-nodes` across all Wasm user subprograms `subs`.
% local
xa_obj_wasm_dw_inlm(Subs, M) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> M;
        false ->
            S = al_car(Subs),
            Low = al_nth(3, S),
            Segs = xa_obj_wasm_dw_inl_segs(al_nth(5, S), Low, al_nth(4, S), nil),
            Nodes = case (Segs =:= nil orelse Segs =:= []) of
                true -> nil;
                false -> xa_dws_inl_build_level(Segs, 0, nil)
            end,
            xa_obj_wasm_dw_inlm(
                al_cdr(Subs),
                case (Nodes =:= nil orelse Nodes =:= []) of
                    true -> M;
                    false -> al_put(M, Low, Nodes)
                end
            )
    end.

%% Mutual helper for nested Wasm `DW_TAG_inlined_subroutine` DIEs (32-bit `low_pc` / `high_pc`).
% local
xa_obj_wasm_dw_inl_dies_kids(Kids, AbsMap) ->
    xa_obj_wasm_dw_inl_dies(Kids, AbsMap, nil).

%% Encode Wasm `DW_TAG_inlined_subroutine` DIEs (abbrevs 8/9, 32-bit PCs) for inline tree `nodes`.
% local
xa_obj_wasm_dw_inl_dies(Nodes, AbsMap, Acc) ->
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
                true -> xa_obj_wasm_dw_inl_dies(al_cdr(Nodes), AbsMap, Acc);
                false ->
                    xa_obj_wasm_dw_inl_dies(
                        al_cdr(Nodes),
                        AbsMap,
                        al_cons(case (Kids =:= nil orelse Kids =:= []) of
                            true ->
                                xa_dw_join(
                                    [
                                        xa_dw_u8(8),
                                        xa_dw_u32(Aoff),
                                        xa_dw_u32(Lo),
                                        xa_dw_u32(al_wrap((Hi - Lo))),
                                        xa_dw_uleb(Cf),
                                        xa_dw_uleb(Cl)
                                    ]
                                );
                            false ->
                                xa_dw_join(
                                    [
                                        xa_dw_u8(9),
                                        xa_dw_u32(Aoff),
                                        xa_dw_u32(Lo),
                                        xa_dw_u32(al_wrap((Hi - Lo))),
                                        xa_dw_uleb(Cf),
                                        xa_dw_uleb(Cl),
                                        xa_obj_wasm_dw_inl_dies_kids(Kids, AbsMap),
                                        xa_dw_u8(0)
                                    ]
                                )
                        end, Acc)
                    )
            end
    end.

%% Emit Wasm `DW_TAG_formal_parameter` DIEs (abbrev 5) for parameter names `pnames` at Wasm locals `k..`: `(bytes . st1)`.
%% Wasm32 Alien values are 64-bit tagged `i64` words (or unboxed `f64`), so parameters stay typed `aln_value`/`f64`
%% to match the Wasm local's exact width while compound `DW_TAG_structure_type` DIEs live in the CU.
% local
xa_obj_wasm_dw_param_dies(Pnames, Pv, K, TyMap, St, Acc) ->
    case ((Pnames =:= nil orelse Pnames =:= []) orelse (Pv =:= nil orelse Pv =:= [])) of
        true -> al_cons(xa_dw_join(lists:reverse(Acc)), St);
        false ->
            Sr = xa_dw_strtab_add(al_car(Pnames), St),
            Tk = case (al_car(Pv) =:= 124) of
                true -> "f64";
                false -> "val"
            end,
            T0 = maps:get(Tk, TyMap, nil),
            Ty = case is_number(T0) of
                true -> T0;
                false -> maps:get("val", TyMap, nil)
            end,
            Die = xa_dw_join([xa_dw_u8(5), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty), xa_obj_wasm_dw_loc_expr(K)]),
            xa_obj_wasm_dw_param_dies(
                al_cdr(Pnames),
                al_cdr(Pv),
                al_wrap((K + 1)),
                TyMap,
                al_cdr(Sr),
                al_cons(Die, Acc)
            )
    end.

%% Map AIR/Wasm local type `vty` and Wasm value type `lvt` to a DWARF type-map key.
% local
xa_obj_wasm_dw_vty(Vty, Lvt) ->
    case ((Vty =:= "f64") orelse (Lvt =:= "f64")) of
        true -> "f64";
        false -> case ((Vty =:= "i64") orelse (Lvt =:= "i64")) of
            true -> "i64";
            false -> case ((Vty =:= "b1") orelse (Lvt =:= "b1")) of
                true -> "b1";
                false -> "val"
            end
        end
    end.

%% Earliest statement relative offset `ro` in `stmts` matching `(f . l)` within `[0, sz)`, or nil.
% local
xa_obj_wasm_dw_decl_rel(Stmts, F, L, Sz) ->
    case (Stmts =:= nil orelse Stmts =:= []) of
        true -> nil;
        false ->
            R = al_car(Stmts),
            Ro = al_car(R),
            Src = al_cdr(R),
            case ((Ro >= 0) andalso
                (Ro < Sz) andalso
                (xa_dws_src_file(Src) =:= F) andalso
                (xa_dws_src_line(Src) =:= L)) of
                true -> Ro;
                false -> xa_obj_wasm_dw_decl_rel(al_cdr(Stmts), F, L, Sz)
            end
    end.

%% Count defining `local.set` (33) / `local.tee` (34) records in `recs`.
% local
xa_obj_wasm_dw_def_count(Recs, Cnt) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Cnt;
        false ->
            Op = al_nth(0, al_car(Recs)),
            xa_obj_wasm_dw_def_count(
                al_cdr(Recs),
                case ((Op =:= 33) orelse (Op =:= 34)) of
                    true -> al_wrap((Cnt + 1));
                    false -> Cnt
                end
            )
    end.

%% Extract `(list def-end last-end next-redef-start-or-nil)` for the first definition of a Wasm local at/after
%% `min-rel` in ascending `(op tlen1 tlen)` records `recs`, stopping before any subsequent redefinition (slot reuse).
% local
xa_obj_wasm_dw_lspan_from(Recs, Total, MinRel, DefEnd, LastEnd) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true ->
            case is_number(DefEnd) of
                true -> [DefEnd, LastEnd, nil];
                false -> nil
            end;
        false ->
            R = al_car(Recs),
            Op = al_nth(0, R),
            Ost = al_wrap((Total - al_nth(1, R))),
            Oend = al_wrap((Total - al_nth(2, R))),
            IsDef = ((Op =:= 33) orelse (Op =:= 34)),
            case (DefEnd =:= nil orelse DefEnd =:= []) of
                true -> case (al_truthy(IsDef) andalso (Ost >= MinRel)) of
                    true -> xa_obj_wasm_dw_lspan_from(al_cdr(Recs), Total, MinRel, Oend, Oend);
                    false -> xa_obj_wasm_dw_lspan_from(al_cdr(Recs), Total, MinRel, nil, nil)
                end;
                false -> case al_truthy(IsDef) of
                    true -> [DefEnd, LastEnd, Ost];
                    false -> xa_obj_wasm_dw_lspan_from(al_cdr(Recs), Total, MinRel, DefEnd, Oend)
                end
            end
    end.

%% Earliest statement offset `ro` in `stmts` at/after `bound` (strictly after when `strict`) within `sz`, else `sz`.
% local
xa_obj_wasm_dw_next_stmt(Stmts, Bound, Strict, Sz) ->
    case (Stmts =:= nil orelse Stmts =:= []) of
        true -> Sz;
        false ->
            Ro = al_car(al_car(Stmts)),
            case ((Ro =< Sz) andalso
                al_truthy(case al_truthy(Strict) of
                    true -> (Ro > Bound);
                    false -> (Ro >= Bound)
                end)) of
                true -> Ro;
                false -> xa_obj_wasm_dw_next_stmt(al_cdr(Stmts), Bound, Strict, Sz)
            end
    end.

%% Clamp upper relative bound `hi` before any instruction in `recs` starting at/after `bound`.
% local
xa_obj_wasm_dw_clamp_recs(Recs, Total, Bound, Strict, Hi) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Hi;
        false ->
            Ost = al_wrap((Total - al_nth(1, al_car(Recs)))),
            case ((Ost < Hi) andalso
                al_truthy(case al_truthy(Strict) of
                    true -> (Ost > Bound);
                    false -> (Ost >= Bound)
                end)) of
                true -> xa_obj_wasm_dw_clamp_recs(al_cdr(Recs), Total, Bound, Strict, Ost);
                false -> xa_obj_wasm_dw_clamp_recs(al_cdr(Recs), Total, Bound, Strict, Hi)
            end
    end.

%% Clamp `hi` before any post-inner access to another local (outer or sibling) sharing the same source name.
% local
xa_obj_wasm_dw_clamp_others(Fins, Fin, LuseM, Total, Bound, Strict, Hi) ->
    case (Fins =:= nil orelse Fins =:= []) of
        true -> Hi;
        false ->
            Ofin = al_car(Fins),
            Hi1 = case (Ofin =:= Fin) of
                true -> Hi;
                false -> xa_obj_wasm_dw_clamp_recs(maps:get(Ofin, LuseM, nil), Total, Bound, Strict, Hi)
            end,
            xa_obj_wasm_dw_clamp_others(al_cdr(Fins), Fin, LuseM, Total, Bound, Strict, Hi1)
    end.

%% Compute exact non-overlapping `[lo-rel, hi-rel)` lexical-block span for shadowed local `fin` declared at `(f . l)`,
%% handling Wasm local-slot reuse across siblings and failing closed (nil) when unanchorable.
% local
xa_obj_wasm_dw_shadow_span(Fin, F, L, SameFins, Luse, Stmts, Sz) ->
    case ((not (is_list(Luse) andalso Luse =/= [])) orelse (not is_map(al_cdr(Luse)))) of
        true -> nil;
        false ->
            Total = al_car(Luse),
            LuseM = al_cdr(Luse),
            Recs = maps:get(Fin, LuseM, nil),
            Drel = xa_obj_wasm_dw_decl_rel(Stmts, F, L, Sz),
            MinRel = case is_number(Drel) of
                true -> Drel;
                false -> case (xa_obj_wasm_dw_def_count(Recs, 0) =:= 1) of
                    true -> 0;
                    false -> -1
                end
            end,
            case (MinRel < 0) of
                true -> nil;
                false ->
                    Sp = xa_obj_wasm_dw_lspan_from(Recs, Total, MinRel, nil, nil),
                    case (Sp =:= nil orelse Sp =:= []) of
                        true -> nil;
                        false ->
                            DefEnd = al_nth(0, Sp),
                            LastEnd = al_nth(1, Sp),
                            Redef = al_nth(2, Sp),
                            Strict = (LastEnd =:= DefEnd),
                            Hi0 = xa_obj_wasm_dw_next_stmt(Stmts, LastEnd, Strict, Sz),
                            Hi1 = case (is_number(Redef) andalso (Redef < Hi0)) of
                                true -> Redef;
                                false -> Hi0
                            end,
                            Hi = xa_obj_wasm_dw_clamp_others(SameFins, Fin, LuseM, Total, LastEnd, Strict, Hi1),
                            case ((DefEnd >= 0) andalso (Hi > DefEnd) andalso (Hi =< Sz)) of
                                true -> al_cons(DefEnd, Hi);
                                false -> nil
                            end
                    end
            end
    end.

%% Look up final Wasm local index for `dbg-locals` entry `d`, falling back to its slot-4 unboxed/alias SSA var.
% local
xa_obj_wasm_dw_resolve_fin(D, Vmap, Lmap, Np) ->
    S0 = al_at(D, 2),
    P0 = case is_map(Vmap) of
        true -> maps:get(S0, Vmap, nil);
        false -> nil
    end,
    F0 = case (not is_number(P0)) of
        true -> nil;
        false -> case (P0 < Np) of
            true -> P0;
            false -> case is_map(Lmap) of
                true -> maps:get(P0, Lmap, nil);
                false -> nil
            end
        end
    end,
    case (not (F0 =:= nil orelse F0 =:= [])) of
        true -> al_cons(F0, S0);
        false -> case (al_len(D) > 4) of
            true -> S1 = al_at(D, 4),
            P1 = case (is_list(S1) andalso is_map(Vmap)) of
                true -> maps:get(S1, Vmap, nil);
                false -> nil
            end,
            F1 = case (not is_number(P1)) of
                true -> nil;
                false -> case (P1 < Np) of
                    true -> P1;
                    false -> case is_map(Lmap) of
                        true -> maps:get(P1, Lmap, nil);
                        false -> nil
                    end
                end
            end,
            case (F1 =:= nil orelse F1 =:= []) of
                true -> nil;
                false -> al_cons(F1, S1)
            end;
            false -> nil
        end
    end.

%% Collect `var-name -> list-of-final-local-indices` across all live entries of `dlocs`.
% local
xa_obj_wasm_dw_name_fins(Dlocs, Vmap, Lmap, Np, M) ->
    case (Dlocs =:= nil orelse Dlocs =:= []) of
        true -> M;
        false ->
            D = al_car(Dlocs),
            Vnm = al_at(D, 0),
            Rf = xa_obj_wasm_dw_resolve_fin(D, Vmap, Lmap, Np),
            xa_obj_wasm_dw_name_fins(
                al_cdr(Dlocs),
                Vmap,
                Lmap,
                Np,
                case (Rf =:= nil orelse Rf =:= []) of
                    true -> M;
                    false -> al_put(M, Vnm, al_cons(al_car(Rf), maps:get(Vnm, M, nil)))
                end
            )
    end.

%% Collect `(lo . hi)` PC ranges of all emitted top-level `DW_TAG_inlined_subroutine` sibling DIEs in `nodes`.
% local
xa_obj_wasm_dw_inl_ranges(Nodes, AbsMap, Acc) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> Acc;
        false ->
            Nd = al_car(Nodes),
            Aoff = maps:get(al_at(Nd, 0), AbsMap, nil),
            Lo = al_at(Nd, 3),
            Hi = al_at(Nd, 4),
            xa_obj_wasm_dw_inl_ranges(
                al_cdr(Nodes),
                AbsMap,
                case (is_number(Aoff) andalso (Lo < Hi)) of
                    true -> al_cons(al_cons(Lo, Hi), Acc);
                    false -> Acc
                end
            )
    end.

%% True when `[lo, hi)` overlaps any `(rlo . rhi)` interval in `ranges`.
% local
xa_obj_wasm_dw_overlaps_p(Lo, Hi, Ranges) ->
    case (Ranges =:= nil orelse Ranges =:= []) of
        true -> nil;
        false -> case ((Lo < al_cdr(al_car(Ranges))) andalso (al_car(al_car(Ranges)) < Hi)) of
            true -> true;
            false -> xa_obj_wasm_dw_overlaps_p(Lo, Hi, al_cdr(Ranges))
        end
    end.

%% Insert `(lo hi vdie)` into lexical-block groups `blks` (list of `(lo hi . rev-vdies)`): merge on exact `(lo, hi)`
%% match, fail closed (drop) if `[lo, hi)` overlaps `inl-ranges` or any distinct group in `blks`.
% local
xa_obj_wasm_dw_blk_add_eq(Lo, Hi, Vdie, Blks, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Blks)) =:= Lo) andalso (al_nth(1, al_car(Blks)) =:= Hi)) of
            true -> xa_rev_prepend(
                Acc,
                al_cons([Lo | [Hi | al_cons(Vdie, al_cdr(al_cdr(al_car(Blks))))]], al_cdr(Blks))
            );
            false -> xa_obj_wasm_dw_blk_add_eq(Lo, Hi, Vdie, al_cdr(Blks), al_cons(al_car(Blks), Acc))
        end
    end.

%% True when `[lo, hi)` overlaps any group `(glo ghi . _)` in `blks`.
% local
xa_obj_wasm_dw_blk_overlaps_p(Lo, Hi, Blks) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> nil;
        false -> case ((Lo < al_nth(1, al_car(Blks))) andalso (al_nth(0, al_car(Blks)) < Hi)) of
            true -> true;
            false -> xa_obj_wasm_dw_blk_overlaps_p(Lo, Hi, al_cdr(Blks))
        end
    end.

%% Encode grouped `DW_TAG_lexical_block` DIEs (abbrev 13) in `blks` into bytes.
% local
xa_obj_wasm_dw_emit_blks(Blks, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            B = al_car(Blks),
            Lo = al_nth(0, B),
            Hi = al_nth(1, B),
            Vs = xa_dw_join(lists:reverse(al_cdr(al_cdr(B)))),
            xa_obj_wasm_dw_emit_blks(
                al_cdr(Blks),
                al_cons(xa_dw_join([xa_dw_u8(13), xa_dw_u32(Lo), xa_dw_u32(al_wrap((Hi - Lo))), Vs, xa_dw_u8(0)]), Acc)
            )
    end.

%% Emit Wasm `DW_TAG_variable` DIEs (abbrev 6) for live `dbg-locals` entries `dlocs`, grouping shadowed inner
%% bindings into disjoint PC-scoped `DW_TAG_lexical_block` DIEs (abbrev 13) that never overlap sibling blocks
%% or `DW_TAG_inlined_subroutine` ranges `inl-ranges`: `(bytes . st1)`.
% local
xa_obj_wasm_dw_var_dies(Dlocs, Vmap, Lvt, Lmap, Luse, Np, TyMap, Stmts, Low, Sz, NameFins, InlRanges, Seen, St, Acc, Blks) ->
    case (Dlocs =:= nil orelse Dlocs =:= []) of
        true -> al_cons(xa_dw_join([xa_dw_join(lists:reverse(Acc)), xa_obj_wasm_dw_emit_blks(lists:reverse(Blks), nil)]), St);
        false ->
            D = al_car(Dlocs),
            Vnm = al_at(D, 0),
            Dsrc = al_at(D, 1),
            Rf = xa_obj_wasm_dw_resolve_fin(D, Vmap, Lmap, Np),
            Fin = case (Rf =:= nil orelse Rf =:= []) of
                true -> nil;
                false -> al_car(Rf)
            end,
            Ssa = case (Rf =:= nil orelse Rf =:= []) of
                true -> al_at(D, 2);
                false -> al_cdr(Rf)
            end,
            Vty = case ((not (Rf =:= nil orelse Rf =:= [])) andalso
                (not (Ssa =:= al_at(D, 2))) andalso
                (al_len(D) > 5)) of
                true -> al_at(D, 5);
                false -> al_at(D, 3)
            end,
            case (Fin =:= nil orelse Fin =:= []) of
                true ->
                    xa_obj_wasm_dw_var_dies(
                        al_cdr(Dlocs),
                        Vmap,
                        Lvt,
                        Lmap,
                        Luse,
                        Np,
                        TyMap,
                        Stmts,
                        Low,
                        Sz,
                        NameFins,
                        InlRanges,
                        Seen,
                        St,
                        Acc,
                        Blks
                    );
                false ->
                    F0 = case is_number(Dsrc) of
                        true -> xa_dws_src_file(Dsrc);
                        false -> 1
                    end,
                    L0 = case is_number(Dsrc) of
                        true -> xa_dws_src_line(Dsrc);
                        false -> 1
                    end,
                    F = case (F0 > 0) of
                        true -> F0;
                        false -> 1
                    end,
                    L = case (L0 > 0) of
                        true -> L0;
                        false -> 1
                    end,
                    ShadP = maps:is_key(Vnm, Seen),
                    Sp = case (al_truthy(ShadP) andalso (Sz > 0)) of
                        true -> xa_obj_wasm_dw_shadow_span(Fin, F, L, maps:get(Vnm, NameFins, nil), Luse, Stmts, Sz);
                        false -> nil
                    end,
                    AbsLo = case (Sp =:= nil orelse Sp =:= []) of
                        true -> 0;
                        false -> al_wrap((Low + al_car(Sp)))
                    end,
                    AbsHi = case (Sp =:= nil orelse Sp =:= []) of
                        true -> 0;
                        false -> al_wrap((Low + al_cdr(Sp)))
                    end,
                    case (al_truthy(ShadP) andalso
                        ((Sp =:= nil orelse Sp =:= []) orelse
                            al_truthy(xa_obj_wasm_dw_overlaps_p(AbsLo, AbsHi, InlRanges)))) of
                        true ->
                            xa_obj_wasm_dw_var_dies(
                                al_cdr(Dlocs),
                                Vmap,
                                Lvt,
                                Lmap,
                                Luse,
                                Np,
                                TyMap,
                                Stmts,
                                Low,
                                Sz,
                                NameFins,
                                InlRanges,
                                Seen,
                                St,
                                Acc,
                                Blks
                            );
                        false ->
                            Sr = xa_dw_strtab_add(Vnm, St),
                            Tk = xa_obj_wasm_dw_vty(
                                Vty,
                                case is_map(Lvt) of
                                    true -> maps:get(Ssa, Lvt, nil);
                                    false -> nil
                                end
                            ),
                            T0 = maps:get(Tk, TyMap, nil),
                            Ty = case is_number(T0) of
                                true -> T0;
                                false -> maps:get("val", TyMap, nil)
                            end,
                            Vdie = xa_dw_join(
                                [
                                    xa_dw_u8(6),
                                    xa_dw_u32(al_car(Sr)),
                                    xa_dw_uleb(F),
                                    xa_dw_uleb(L),
                                    xa_dw_u32(Ty),
                                    xa_obj_wasm_dw_loc_expr(Fin)
                                ]
                            ),
                            case (not al_truthy(ShadP)) of
                                true ->
                                    xa_obj_wasm_dw_var_dies(
                                        al_cdr(Dlocs),
                                        Vmap,
                                        Lvt,
                                        Lmap,
                                        Luse,
                                        Np,
                                        TyMap,
                                        Stmts,
                                        Low,
                                        Sz,
                                        NameFins,
                                        InlRanges,
                                        al_put(Seen, Vnm, true),
                                        al_cdr(Sr),
                                        al_cons(Vdie, Acc),
                                        Blks
                                    );
                                false ->
                                    Merged = xa_obj_wasm_dw_blk_add_eq(AbsLo, AbsHi, Vdie, Blks, nil),
                                    case (not (Merged =:= nil orelse Merged =:= [])) of
                                        true -> xa_obj_wasm_dw_var_dies(
                                            al_cdr(Dlocs),
                                            Vmap,
                                            Lvt,
                                            Lmap,
                                            Luse,
                                            Np,
                                            TyMap,
                                            Stmts,
                                            Low,
                                            Sz,
                                            NameFins,
                                            InlRanges,
                                            Seen,
                                            al_cdr(Sr),
                                            Acc,
                                            Merged
                                        );
                                        false -> case al_truthy(xa_obj_wasm_dw_blk_overlaps_p(AbsLo, AbsHi, Blks)) of
                                            true -> xa_obj_wasm_dw_var_dies(
                                                al_cdr(Dlocs),
                                                Vmap,
                                                Lvt,
                                                Lmap,
                                                Luse,
                                                Np,
                                                TyMap,
                                                Stmts,
                                                Low,
                                                Sz,
                                                NameFins,
                                                InlRanges,
                                                Seen,
                                                St,
                                                Acc,
                                                Blks
                                            );
                                            false -> xa_obj_wasm_dw_var_dies(
                                                al_cdr(Dlocs),
                                                Vmap,
                                                Lvt,
                                                Lmap,
                                                Luse,
                                                Np,
                                                TyMap,
                                                Stmts,
                                                Low,
                                                Sz,
                                                NameFins,
                                                InlRanges,
                                                Seen,
                                                al_cdr(Sr),
                                                Acc,
                                                al_cons([AbsLo, AbsHi, Vdie], Blks)
                                            )
                                        end
                                    end
                            end
                    end
            end
    end.

%% Encode all Wasm `DW_TAG_subprogram` DIEs (with params, locals and inlined children): `(bytes-list . st1)`.
% local
xa_obj_wasm_dw_sub_dies(Subs, Funs, Ftypes, DbgVmaps, Inlm, TyMap, AbsMap, St, Acc) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            S = al_car(Subs),
            Nm = al_nth(0, S),
            Low = al_nth(3, S),
            Sz = al_nth(4, S),
            Stmts = al_nth(5, S),
            Lmap = al_nth(6, S),
            Luse = al_nth(7, S),
            Dnm = case is_list(al_nth(8, S)) of
                true -> al_nth(8, S);
                false -> Nm
            end,
            Sr = xa_dw_strtab_add(Dnm, St),
            Vmr = case is_map(DbgVmaps) of
                true -> maps:get(Nm, DbgVmaps, nil);
                false -> nil
            end,
            Pv = case (is_tuple(Vmr) andalso element(1, Vmr) =:= al_vec) of
                true -> al_at(Vmr, 2);
                false -> nil
            end,
            Np = xa_list_len(Pv),
            Pnames = case ((not (Funs =:= nil orelse Funs =:= [])) andalso (Np > 0)) of
                true -> xa_dwl_params(xa_sb_get_val(Dnm, Funs));
                false -> nil
            end,
            Pr = case (Pnames =:= nil orelse Pnames =:= []) of
                true -> al_cons("", al_cdr(Sr));
                false -> xa_obj_wasm_dw_param_dies(Pnames, Pv, 0, TyMap, al_cdr(Sr), nil)
            end,
            Inls = case is_map(Inlm) of
                true -> maps:get(Low, Inlm, nil);
                false -> nil
            end,
            InlRanges = case (Inls =:= nil orelse Inls =:= []) of
                true -> nil;
                false -> xa_obj_wasm_dw_inl_ranges(Inls, AbsMap, nil)
            end,
            Dlocs = case ((is_tuple(Vmr) andalso element(1, Vmr) =:= al_vec) andalso (al_len(Vmr) > 3)) of
                true -> al_at(Vmr, 3);
                false -> nil
            end,
            Nfins = case (Dlocs =:= nil orelse Dlocs =:= []) of
                true -> nil;
                false -> xa_obj_wasm_dw_name_fins(Dlocs, al_at(Vmr, 0), Lmap, Np, #{})
            end,
            Vr = case (Dlocs =:= nil orelse Dlocs =:= []) of
                true -> al_cons("", al_cdr(Pr));
                false ->
                    xa_obj_wasm_dw_var_dies(
                        Dlocs,
                        al_at(Vmr, 0),
                        al_at(Vmr, 1),
                        Lmap,
                        Luse,
                        Np,
                        TyMap,
                        Stmts,
                        Low,
                        Sz,
                        Nfins,
                        InlRanges,
                        #{},
                        al_cdr(Pr),
                        nil,
                        nil
                    )
            end,
            Ib = case (Inls =:= nil orelse Inls =:= []) of
                true -> "";
                false -> xa_obj_wasm_dw_inl_dies(Inls, AbsMap, nil)
            end,
            Kids = xa_dw_join([al_car(Pr), al_car(Vr), Ib]),
            HasKids = (al_len(Kids) > 0),
            Die = case al_truthy(HasKids) of
                true ->
                    xa_dw_join(
                        [
                            xa_dw_u8(3),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_u32(al_nth(1, S)),
                            xa_dw_u32(al_nth(2, S)),
                            xa_dw_u32(Low),
                            xa_dw_u32(Sz),
                            Kids,
                            xa_dw_u8(0)
                        ]
                    );
                false ->
                    xa_dw_join(
                        [
                            xa_dw_u8(2),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_u32(al_nth(1, S)),
                            xa_dw_u32(al_nth(2, S)),
                            xa_dw_u32(Low),
                            xa_dw_u32(Sz)
                        ]
                    )
            end,
            xa_obj_wasm_dw_sub_dies(
                al_cdr(Subs),
                Funs,
                Ftypes,
                DbgVmaps,
                Inlm,
                TyMap,
                AbsMap,
                al_cdr(Vr),
                al_cons(Die, Acc)
            )
    end.

%% Emit statement-level `.debug_line` opcodes for one Wasm subprogram's exact `(rel-off . src)` list.
% local
xa_obj_wasm_dw_line_stmts(Stmts, Sz, CurRel, CurFile, CurLine, Acc) ->
    case (Stmts =:= nil orelse Stmts =:= []) of
        true -> al_cons(CurRel, Acc);
        false ->
            R = al_car(Stmts),
            Ro = al_car(R),
            Src = al_cdr(R),
            F = xa_dws_src_file(Src),
            L = xa_dws_src_line(Src),
            case ((Ro =< CurRel) orelse
                (Ro >= Sz) orelse
                (F =< 0) orelse
                (L =< 0) orelse
                ((F =:= CurFile) andalso (L =:= CurLine))) of
                true -> xa_obj_wasm_dw_line_stmts(al_cdr(Stmts), Sz, CurRel, CurFile, CurLine, Acc);
                false ->
                    A1 = case (F =:= CurFile) of
                        true -> Acc;
                        false -> [xa_dw_uleb(F) | al_cons(xa_dw_u8(4), Acc)]
                    end,
                    A2 = case (L =:= CurLine) of
                        true -> A1;
                        false -> [xa_dw_sleb(al_wrap((L - CurLine))) | al_cons(xa_dw_u8(3), A1)]
                    end,
                    A3 = [xa_dw_u8(1) | [xa_dw_uleb(al_wrap((Ro - CurRel))) | al_cons(xa_dw_u8(2), A2)]],
                    xa_obj_wasm_dw_line_stmts(al_cdr(Stmts), Sz, Ro, F, L, A3)
            end
    end.

%% Emit `.debug_line` sequences for all Wasm user subprograms `subs` (`addr_size = 4`, Code-section-relative PCs).
% local
xa_obj_wasm_dw_line_seqs(Subs, Acc) ->
    case (Subs =:= nil orelse Subs =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            S = al_car(Subs),
            F = al_nth(1, S),
            L = al_nth(2, S),
            Low = al_nth(3, S),
            Sz = al_nth(4, S),
            Stmts = al_nth(5, S),
            A0 = [xa_dw_u8(1) | [xa_dw_sleb(al_wrap((L - 1))) | [xa_dw_u8(3) | [xa_dw_uleb(F) | [xa_dw_u8(4) | [xa_dw_u32(Low) | [xa_dw_u8(2) | [xa_dw_u8(5) | al_cons(xa_dw_u8(0), Acc)]]]]]]]],
            Sr = xa_obj_wasm_dw_line_stmts(Stmts, Sz, 0, F, L, A0),
            A1 = [xa_dw_u8(1) | [xa_dw_u8(1) | [xa_dw_u8(0) | [xa_dw_uleb(al_wrap((Sz - al_car(Sr)))) | al_cons(xa_dw_u8(2), al_cdr(Sr))]]]],
            xa_obj_wasm_dw_line_seqs(al_cdr(Subs), A1)
    end.

%% Build DWARF v4 `.debug_line` payload for Wasm user subprograms `subs` and source file list `usrcs`.
% local
xa_obj_wasm_dw_line(Subs, Usrcs) ->
    Files = case (Usrcs =:= nil orelse Usrcs =:= []) of
        true -> ["<alien>"];
        false -> Usrcs
    end,
    Pro = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(251),
            xa_dw_u8(14),
            xa_dw_u8(13),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_u8(0),
            xa_dw_u8(1),
            xa_dw_u8(0),
            xa_dw_line_files(Files, nil)
        ]
    ),
    Prog = xa_obj_wasm_dw_line_seqs(Subs, nil),
    Ulen = al_wrap((al_wrap((6 + al_len(Pro))) + al_len(Prog))),
    xa_dw_join([xa_dw_u32(Ulen), xa_dw_u16(4), xa_dw_u32(al_len(Pro)), Pro, Prog]).

%% Build WebAssembly DWARF v4 custom sections (`.debug_abbrev`, `.debug_info`, `.debug_line`, `.debug_str`)
%% with formal parameters, locals (`DW_OP_WASM_location`), inlined subroutines, and struct/ADT DIEs.
% !caps: (!fs-ro !try)
xa_obj_wasm_dwarf_customs(Funcs, AllNames, DbgRows, DbgLmaps, Nimp, UStart, UEnd, Remap, Dbg, Cmod, DbgVmaps) ->
    case (Dbg =:= nil orelse Dbg =:= []) of
        true -> nil;
        false ->
            Disp = xa_dw_display(Dbg),
            Cdir = al_at(Disp, 0),
            Usrcs = al_at(Disp, 1),
            Scan = xa_dw_scan_sources(al_nth(1, Dbg)),
            Lmap = al_at(Scan, 0),
            Structs = xa_dw_scan_structs(al_nth(1, Dbg)),
            Spans = xa_obj_wasm_code_spans(Funcs),
            Kept = xa_be_wasm_keep_names(AllNames, 0, Remap, nil),
            Fnames = xa_be_wasm_drop_n(Kept, Nimp),
            Uset = xa_obj_wasm_dw_user_set(UStart, UEnd, Remap, #{}),
            Subs = xa_obj_wasm_dw_subs(Spans, Fnames, DbgRows, DbgLmaps, Uset, Lmap, DbgVmaps, Nimp, nil),
            Bnds = case (Subs =:= nil orelse Subs =:= []) of
                true -> al_cons(0, 0);
                false -> xa_obj_wasm_dw_bounds(Subs, al_nth(3, al_car(Subs)), 0)
            end,
            CuLo = al_car(Bnds),
            CuSz = al_wrap((al_cdr(Bnds) - CuLo)),
            P0 = xa_dw_strtab_add(xa_dw_producer(), xa_dw_strtab_new()),
            P1 = xa_dw_strtab_add(
                case (is_list(Usrcs) andalso Usrcs =/= []) of
                    true -> al_car(Usrcs);
                    false -> "<alien>"
                end,
                al_cdr(P0)
            ),
            P2 = xa_dw_strtab_add(Cdir, al_cdr(P1)),
            CuDie = xa_dw_join(
                [
                    xa_dw_u8(1),
                    xa_dw_u32(al_car(P0)),
                    xa_dw_u16(xa_dw_lang()),
                    xa_dw_u32(al_car(P1)),
                    xa_dw_u32(al_car(P2)),
                    xa_dw_u32(0),
                    xa_dw_u32(CuLo),
                    xa_dw_u32(CuSz)
                ]
            ),
            Off0 = al_wrap((11 + al_len(CuDie))),
            Bt = xa_obj_wasm_dw_base_types(Off0, al_cdr(P2)),
            Off1 = al_wrap((Off0 + al_len(al_at(Bt, 0)))),
            StTy = case (Structs =:= nil orelse Structs =:= []) of
                true -> al_vec(["", al_at(Bt, 1), al_at(Bt, 2)]);
                false -> xa_obj_wasm_dw_structs(Structs, al_at(Bt, 1), Off1, al_at(Bt, 2), nil)
            end,
            Off2 = al_wrap((Off1 + al_len(al_at(StTy, 0)))),
            Inlm = xa_obj_wasm_dw_inlm(Subs, #{}),
            Callees = case (al_len(Inlm) > 0) of
                true -> xa_dw_all_inl_callees(xa_dwc_isort(maps:keys(Inlm)), Inlm, #{}, nil);
                false -> nil
            end,
            Ab = case (Callees =:= nil orelse Callees =:= []) of
                true -> al_vec(["", #{}, al_at(StTy, 2)]);
                false -> xa_obj_wasm_dw_abs_subs(Callees, Lmap, Off2, al_at(StTy, 2), nil, #{})
            end,
            Funs = case (Cmod =:= nil orelse Cmod =:= []) of
                true -> nil;
                false -> xa_cmod_xcmfuns(Cmod)
            end,
            Tt = case (Cmod =:= nil orelse Cmod =:= []) of
                true -> nil;
                false -> xa_cmod_typtbl(Cmod)
            end,
            Ftypes = case (is_list(Tt) andalso Tt =/= []) of
                true -> al_car(Tt);
                false -> nil
            end,
            Sd = xa_obj_wasm_dw_sub_dies(
                Subs,
                Funs,
                Ftypes,
                DbgVmaps,
                Inlm,
                al_at(StTy, 1),
                al_at(Ab, 1),
                al_at(Ab, 2),
                nil
            ),
            Body = xa_dw_join([CuDie | [al_at(Bt, 0) | [al_at(StTy, 0) | al_cons(al_at(Ab, 0), xa_append_fast(al_car(Sd), [xa_dw_u8(0)]))]]]),
            Info = xa_dw_join([xa_dw_u32(al_wrap((7 + al_len(Body)))), xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(4), Body]),
            Abbrev = xa_obj_wasm_dw_abbrev(),
            Line = xa_obj_wasm_dw_line(Subs, Usrcs),
            Dstr = xa_dw_strtab_bytes(al_cdr(Sd)),
            [[".debug_abbrev", Abbrev], [".debug_info", Info], [".debug_line", Line], [".debug_str", Dstr]]
    end.

%% Mark signature indices referenced by surviving functions or imports.
xa_obj_wasm_pp_type_uses(Recs, Col, M) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> M;
        false -> xa_obj_wasm_pp_type_uses(al_cdr(Recs), Col, al_put(M, al_nth(Col, al_car(Recs)), true))
    end.

%% Retain live signatures, recording the old-to-new index map in declaration order.
xa_obj_wasm_pp_type_plan(Types, Uses, I, J, M, Acc) ->
    case (Types =:= nil orelse Types =:= []) of
        true -> al_cons(lists:reverse(Acc), M);
        false -> case (not maps:is_key(I, Uses)) of
            true -> xa_obj_wasm_pp_type_plan(al_cdr(Types), Uses, al_wrap((I + 1)), J, M, Acc);
            false -> xa_obj_wasm_pp_type_plan(
                al_cdr(Types),
                Uses,
                al_wrap((I + 1)),
                al_wrap((J + 1)),
                al_put(M, I, J),
                al_cons(al_car(Types), Acc)
            )
        end
    end.

%% Rewrite imports or defined functions, preserving all non-signature fields.
xa_obj_wasm_pp_type_recs(Recs, ImportsP, M, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            R = al_car(Recs),
            xa_obj_wasm_pp_type_recs(
                al_cdr(Recs),
                ImportsP,
                M,
                al_cons(case al_truthy(ImportsP) of
                    true -> [al_car(R), al_nth(1, R), maps:get(al_nth(2, R), M, nil)];
                    false -> al_cons(maps:get(al_car(R), M, nil), al_cdr(R))
                end, Acc)
            )
    end.

%% Compact backend signatures after shaking; call_indirect and tags reserve indices 0 and 1.
xa_obj_wasm_pp_types(Types, Imports, Funcs) ->
    Uses = xa_obj_wasm_pp_type_uses(
        Imports,
        2,
        xa_obj_wasm_pp_type_uses(Funcs, 0, al_put(al_put(#{}, 0, true), 1, true))
    ),
    Plan = xa_obj_wasm_pp_type_plan(Types, Uses, 0, 0, #{}, nil),
    [
        al_car(Plan),
        xa_obj_wasm_pp_type_recs(Imports, true, al_cdr(Plan), nil),
        xa_obj_wasm_pp_type_recs(Funcs, nil, al_cdr(Plan), nil)
    ].

%% Forward bytes of one post-processed body (all locals parameters) with identity call numbering (trap function 7).
xa_obj_wasm_pp_run(Body, Rv) ->
    R = xa_obj_wasm_pp_body(Body, 64, nil, Rv, 7),
    xa_obj_wasm_pp_fix(al_nth(0, R), xa_obj_wasm_pp_imp_map(0, 16, #{}), al_nth(3, R), nil).

%% Post-processed (typeidx locals body-rev targets local-map) record of a parameterless body for the shake cases.
xa_obj_wasm_pp_rec(Body) ->
    R = xa_obj_wasm_pp_body(Body, 0, nil, nil, 0),
    [0, nil, al_nth(0, R), al_nth(1, R), al_nth(3, R)].

%% Name of each failing post-pass case among (name got want) triples.
xa_obj_wasm_pp_check(Cases, Acc) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_nth(1, al_car(Cases)) =:= al_nth(2, al_car(Cases))) of
            true -> xa_obj_wasm_pp_check(al_cdr(Cases), Acc);
            false -> xa_obj_wasm_pp_check(al_cdr(Cases), al_cons(al_nth(0, al_car(Cases)), Acc))
        end
    end.

%% Post-pass regression cases: tee/elision, immediates that look like local ops, compare inversion, trap branch
%% depths with label shifting (one and two wrapper blocks) and dead-function shaking with call renumbering.
xa_obj_wasm_pp_selftest() ->
    Tbr = [tbr],
    Sh = xa_obj_wasm_pp_shake(
        [xa_obj_wasm_pp_rec([16, 3]), xa_obj_wasm_pp_rec([16, 1]), xa_obj_wasm_pp_rec([16, 0])],
        1,
        [1]
    ),
    Rl = xa_obj_wasm_pp_body([32, 3, 32, 3, 124, 32, 2, 26, 34, 0, 26], 1, [126, 127, 126, 126], nil, 0),
    Ts = xa_obj_wasm_pp_types([closure, tag, dead, live], [["env", "f", 3]], [[3, nil, nil]]),
    xa_obj_wasm_pp_check(
        [
            [
                "tee-and-elide",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 1, 32, 1, 124, 33, 2, 32, 2, 26], nil),
                [32, 0, 34, 1, 32, 1, 124, 26]
            ],
            [
                "immediates",
                xa_obj_wasm_pp_run([66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26], nil),
                [66, 33, 32, 33, 33, 33, 32, 5, 65, 161, 33, 26]
            ],
            [
                "cmp-invert",
                xa_obj_wasm_pp_run([32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 13, 0], nil),
                [32, 0, 32, 1, 82, 13, 0]
            ],
            [
                "cmp-keep",
                xa_obj_wasm_pp_run([32, 0, 32, 1, 81, 33, 2, 32, 2, 69, 32, 2, 26], nil),
                [32, 0, 32, 1, 81, 34, 2, 69, 32, 2, 26]
            ],
            [
                "trap-depth",
                xa_obj_wasm_pp_run([2, 64, 65, 1, Tbr, 12, 1, 65, 0, 14, 1, 0, 1, 11, 0], nil),
                [2, 64, 2, 64, 65, 1, 13, 1, 12, 2, 65, 0, 14, 1, 0, 2, 11, 0, 11, 16, 7, 0]
            ],
            [
                "trap-result",
                xa_obj_wasm_pp_run([65, 1, Tbr, 66, 5], [126]),
                [2, 64, 2, 126, 65, 1, 13, 1, 66, 5, 11, 15, 11, 16, 7, 0]
            ],
            ["shake-funcs", xa_list_len(al_car(Sh)), 2],
            ["shake-calls", al_nth(2, al_car(al_car(Sh))), [16, 2]],
            ["shake-import", al_nth(2, al_nth(1, al_car(Sh))), [16, 0]],
            ["shake-dead", maps:get(2, al_cdr(Sh), nil), nil],
            [
                "compact-types-keeps-implicit-indices",
                Ts,
                [[closure, tag, live], [["env", "f", 2]], [[2, nil, nil]]]
            ],
            ["relocal-decls", al_nth(2, Rl), [126, 127]],
            [
                "relocal-body",
                xa_obj_wasm_pp_fix(al_nth(0, Rl), #{}, al_nth(3, Rl), nil),
                [32, 1, 32, 1, 124, 32, 2, 26, 26]
            ],
            ["spg-add", xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 124, 26], nil), [32, 0, 66, 5, 124, 26]],
            [
                "spg-lt-flip",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 2, 32, 1, 83, 69, 26], nil),
                [32, 0, 32, 2, 87, 26]
            ],
            [
                "spg-i32-add",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 65, 5, 32, 1, 106, 26], nil),
                [32, 0, 65, 5, 106, 26]
            ],
            [
                "spg-i32-lt-flip",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 2, 32, 1, 72, 69, 26], nil),
                [32, 0, 32, 2, 76, 26]
            ],
            [
                "spg-neg-two-reads",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26], nil),
                [32, 0, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
            ],
            [
                "spg-neg-push-pend",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 32, 1, 32, 1, 124, 26], nil),
                [32, 0, 34, 1, 32, 1, 124, 26]
            ],
            [
                "spg-neg-sub",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 32, 1, 125, 26], nil),
                [32, 0, 33, 1, 66, 5, 32, 1, 125, 26]
            ],
            [
                "spg-neg-tee",
                xa_obj_wasm_pp_run([32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26], nil),
                [32, 0, 33, 1, 66, 5, 34, 2, 32, 1, 124, 32, 2, 124, 26]
            ],
            [
                "simd-const",
                xa_obj_wasm_pp_run([253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26], nil),
                [253, 12, 33, 0, 32, 0, 34, 1, 33, 1, 32, 1, 33, 2, 32, 2, 34, 3, 26]
            ],
            [
                "simd-lane",
                xa_obj_wasm_pp_run([32, 0, 253, 27, 32, 33, 1, 32, 1, 26], nil),
                [32, 0, 253, 27, 32, 26]
            ],
            [
                "simd-wide-sub",
                xa_obj_wasm_pp_run([32, 0, 32, 1, 253, 174, 1, 33, 2, 32, 2, 26], nil),
                [32, 0, 32, 1, 253, 174, 1, 26]
            ],
            [
                "simd-memarg",
                xa_obj_wasm_pp_run([32, 0, 253, 0, 4, 33, 33, 1, 32, 1, 26], nil),
                [32, 0, 253, 0, 4, 33, 26]
            ],
            [
                "simd-load-lane",
                xa_obj_wasm_pp_run([32, 0, 32, 1, 253, 84, 0, 0, 32, 33, 2, 32, 2, 26], nil),
                [32, 0, 32, 1, 253, 84, 0, 0, 32, 26]
            ],
            [
                "shake-ref-func",
                al_nth(2, al_car(al_car(xa_obj_wasm_pp_shake(
                    [xa_obj_wasm_pp_rec([210, 3, 26]), xa_obj_wasm_pp_rec([16, 1]), xa_obj_wasm_pp_rec([16, 0])],
                    1,
                    [1]
                )))),
                [210, 2, 26]
            ]
        ],
        nil
    ).

%% Inspect copy rewrites before local renumbering so test bodies can refer to stable local indices.
xa_obj_wasm_pp_copy_test(Body) ->
    R = xa_obj_wasm_pp_body_rw(Body, 1, [126, 126], nil, 7),
    xa_obj_wasm_pp_fix(al_car(R), xa_obj_wasm_pp_imp_map(0, 16, #{}), #{}, nil).

%% Pin the single-use optimization and its guards against changed sources, branch joins, GC reloads and chains.
xa_obj_wasm_pp_copy_selftest() ->
    Modified = [32, 0, 33, 1, 66, 5, 34, 0, 26, 32, 1, 26],
    Branch = [32, 0, 33, 1, 65, 1, 4, 64, 66, 5, 33, 0, 11, 32, 1, 26],
    Reload = [32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 33, 1, 32, 1, 26],
    Twice = [32, 0, 33, 1, 1, 32, 1, 32, 1, 124, 26],
    SpgAlias = [32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 26],
    SpgAlias2 = [32, 0, 66, 1, 124, 33, 1, 32, 1, 33, 2, 66, 5, 32, 2, 124, 32, 1, 124, 26],
    xa_obj_wasm_pp_check(
        [
            ["copy-single", xa_obj_wasm_pp_copy_test([32, 0, 33, 1, 1, 32, 1, 26]), [1, 32, 0, 26]],
            ["copy-tee-modified", xa_obj_wasm_pp_copy_test(Modified), Modified],
            ["copy-branch-boundary", xa_obj_wasm_pp_copy_test(Branch), Branch],
            ["copy-gc-reload", xa_obj_wasm_pp_copy_test(Reload), [32, 0, 33, 1, 16, 3, 65, 0, 41, 3, 0, 26]],
            ["copy-two-reads", xa_obj_wasm_pp_copy_test(Twice), Twice],
            [
                "copy-chain",
                xa_obj_wasm_pp_copy_test([32, 0, 33, 1, 1, 32, 1, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]),
                [1, 32, 0, 33, 2, 1, 66, 5, 33, 0, 32, 2, 26]
            ],
            [
                "spg-neg-aliased",
                xa_obj_wasm_pp_copy_test(SpgAlias),
                [32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 26]
            ],
            [
                "spg-neg-aliased-extra",
                xa_obj_wasm_pp_copy_test(SpgAlias2),
                [32, 0, 66, 1, 124, 33, 1, 66, 5, 32, 1, 124, 32, 1, 124, 26]
            ]
        ],
        nil
    ).

%% Verify memory-import binary encoding (alone, alongside function imports, and >256 MiB max pages).
xa_obj_wasm_mem_import_selftest() ->
    OnlyMem = xa_obj_wasm_emit([['mem-import' | ["env", "memory", 16, 4096]]]),
    WithFn = xa_obj_wasm_emit(
        [
            [types | [[nil, nil]]],
            [imports | [["env", "p", 0]]],
            ['mem-import' | ["env", "memory", 64, 32768]]
        ]
    ),
    BigDef = xa_obj_wasm_emit([[memory | [16, 65536]]]),
    xa_obj_wasm_pp_check(
        [
            [
                "mem-import-only",
                OnlyMem,
                [
                    0,
                    97,
                    115,
                    109,
                    1,
                    0,
                    0,
                    0,
                    2,
                    17,
                    1,
                    3,
                    101,
                    110,
                    118,
                    6,
                    109,
                    101,
                    109,
                    111,
                    114,
                    121,
                    2,
                    1,
                    16,
                    128,
                    32
                ]
            ],
            [
                "mem-import-with-fn",
                WithFn,
                [
                    0,
                    97,
                    115,
                    109,
                    1,
                    0,
                    0,
                    0,
                    1,
                    4,
                    1,
                    96,
                    0,
                    0,
                    2,
                    26,
                    2,
                    3,
                    101,
                    110,
                    118,
                    1,
                    112,
                    0,
                    0,
                    3,
                    101,
                    110,
                    118,
                    6,
                    109,
                    101,
                    109,
                    111,
                    114,
                    121,
                    2,
                    1,
                    64,
                    128,
                    128,
                    2
                ]
            ],
            ["mem-def-65536", BigDef, [0, 97, 115, 109, 1, 0, 0, 0, 5, 6, 1, 1, 16, 128, 128, 4]]
        ],
        nil
    ).

%% CLI entry (`alien-compiler --call xa-obj-wasm-pp-selftest-cli`) failing unless every post-pass case passes.
% !caps: !io
xa_obj_wasm_pp_selftest_cli() ->
    Bad = xa_append_fast(
        xa_obj_wasm_pp_selftest(),
        xa_append_fast(xa_obj_wasm_pp_copy_selftest(), xa_obj_wasm_mem_import_selftest())
    ),
    case (Bad =:= nil orelse Bad =:= []) of
        true ->
            print("[PASS] wasm body post-pass self-test (38 cases)"),
            0;
        false -> error(("wasm body post-pass self-test failed: " ++ format_sexp(Bad)))
    end.

%% Build a small module exercising every section and the tail-call, br_table, memory and EH encoders.
xa_obj_wasm_selftest_spec() ->
    I64 = xa_obj_wasm_i64(),
    I32 = xa_obj_wasm_i32(),
    B0 = begin
        _Th1 = nil,
        _Th2 = xa_obj_wasm_i64_const(0, _Th1),
        _Th3 = xa_obj_wasm_local_set(1, _Th2),
        _Th4 = xa_obj_wasm_block(64, _Th3),
        _Th5 = xa_obj_wasm_loop(64, _Th4),
        _Th6 = xa_obj_wasm_local_get(0, _Th5),
        _Th7 = xa_obj_wasm_op(80, _Th6),
        _Th8 = xa_obj_wasm_br_if(1, _Th7),
        _Th9 = xa_obj_wasm_block(64, _Th8),
        _Th10 = xa_obj_wasm_i32_const(0, _Th9),
        _Th11 = xa_obj_wasm_br_table([0, 0], 0, _Th10),
        _Th12 = xa_obj_wasm_end(_Th11),
        _Th13 = xa_obj_wasm_local_get(1, _Th12),
        _Th14 = xa_obj_wasm_local_get(0, _Th13),
        _Th15 = xa_obj_wasm_op(124, _Th14),
        _Th16 = xa_obj_wasm_local_set(1, _Th15),
        _Th17 = xa_obj_wasm_local_get(0, _Th16),
        _Th18 = xa_obj_wasm_i64_const(1, _Th17),
        _Th19 = xa_obj_wasm_op(125, _Th18),
        _Th20 = xa_obj_wasm_local_set(0, _Th19),
        _Th21 = xa_obj_wasm_br(0, _Th20),
        _Th22 = xa_obj_wasm_end(_Th21),
        _Th23 = xa_obj_wasm_end(_Th22),
        _Th24 = xa_obj_wasm_local_get(1, _Th23),
        xa_obj_wasm_return_call(2, _Th24)
    end,
    B1 = begin
        _Th1_1 = nil,
        _Th2_1 = xa_obj_wasm_i32_const(4096, _Th1_1),
        _Th3_1 = xa_obj_wasm_local_get(0, _Th2_1),
        _Th4_1 = xa_obj_wasm_mem(55, 3, 0, _Th3_1),
        _Th5_1 = xa_obj_wasm_i32_const(4096, _Th4_1),
        _Th6_1 = xa_obj_wasm_mem(41, 3, 0, _Th5_1),
        _Th7_1 = xa_obj_wasm_memory_size(_Th6_1),
        xa_obj_wasm_drop(_Th7_1)
    end,
    B2 = begin
        _Th1_2 = nil,
        _Th2_2 = xa_obj_wasm_try(64, _Th1_2),
        _Th3_2 = xa_obj_wasm_throw(0, _Th2_2),
        _Th4_2 = xa_obj_wasm_catch(0, _Th3_2),
        _Th5_2 = xa_obj_wasm_end(_Th4_2),
        _Th6_2 = xa_obj_wasm_i64_const(-7046029254386353131, _Th5_2),
        _Th7_2 = xa_obj_wasm_drop(_Th6_2),
        _Th8_1 = xa_obj_wasm_i64_const(5, _Th7_2),
        _Th9_1 = xa_obj_wasm_i32_const(0, _Th8_1),
        xa_obj_wasm_return_call_indirect(0, _Th9_1)
    end,
    B3 = begin
        _Th1_3 = nil,
        _Th2_3 = xa_obj_wasm_call(0, _Th1_3),
        _Th3_3 = xa_obj_wasm_i64_const(9223372036854775808, _Th2_3),
        _Th4_3 = xa_obj_wasm_op(133, _Th3_3),
        _Th5_3 = xa_obj_wasm_global_set(0, _Th4_3),
        _Th6_3 = xa_obj_wasm_i32_const(1, _Th5_3),
        _Th7_3 = xa_obj_wasm_memory_grow(_Th6_3),
        xa_obj_wasm_drop(_Th7_3)
    end,
    [
        [types | [[[I64], [I64]], [nil, [I64]], [nil, nil]]],
        [imports | [["fixture", "init", 1]]],
        [funcs | [
            [0, [I64], lists:reverse(B0)],
            [0, nil, lists:reverse(B1)],
            [1, nil, lists:reverse(B2)],
            [2, nil, lists:reverse(B3)]
        ]],
        [table | [1, 1]],
        [memory | [1, 16]],
        [tags | [2]],
        [globals | [[I64, true, lists:reverse(xa_obj_wasm_i64_const(0, nil))]]],
        [exports | [["sum", 0, 1], ["eh", 0, 3], ["memory", 2, 0], ["g0", 3, 0]]],
        al_cons(start, 4),
        [elems | [[0, [2]]]],
        [datas | [[8192, [104, 105]]]],
        [names | ["fixture_init", "sum", "mem_rt", "eh", "fixture_start"]],
        [customs | [["alien.fixture", "encoder"]]]
    ].

%% Encode the self-test module (validated live by tests/multi_target/wasm32_e2e_test.aln under node/bun).
xa_obj_wasm_selftest_bytes() ->
    xa_obj_wasm_emit(xa_obj_wasm_selftest_spec()).

%% CLI entry (`alien-compiler --call xa-obj-wasm-selftest-cli -- <out.wasm>`) writing the encoder self-test module.
% !caps: (!io !fs)
xa_obj_wasm_selftest_cli() ->
    Av = xa_obj_cli_after_dd(sys_argv()),
    Out = case (is_list(Av) andalso Av =/= []) of
        true -> al_car(Av);
        false -> "selftest.wasm"
    end,
    xa_obj_write_file(Out, xa_obj_wasm_selftest_bytes()),
    0.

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

