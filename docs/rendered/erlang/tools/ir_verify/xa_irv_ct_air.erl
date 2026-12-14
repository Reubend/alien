% [Alien pure view (erlang) | 261 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xct_fix_p/1, xct_mk/7, xct_s/1, xct_kz/1, xct_ko/1, xct_hz/1, xct_fx/1, xct_rs/1, xct_so/1, xct_nn/1, xct_po/1, xct_ln/1, xct_sm/1, xct_lb/1, xct_uub/1, xct_uub_of/1, xct_lb_of/1, xct_max_of/1, xct_with_ln/2, xct_ln_join/2, xct_with_nn/1, xct_with_po/2, xct_unk_rs/0, xct_pub/0, xct_top/0, xct_sec/0, xct_const/1, xct_with_s/2, xct_with_rs/3, xct_known_p/1, xct_low3/1, xct_fixnum_p/1, xct_tknown/2, xct_lomask/1, xct_rs_union/2, xct_rs_add_unk/1, xct_mem_rs/1, xct_span_rs/2, xct_rs_join/2, xct_join/2, xct_po_lb/1, xct_po_ub/1, xct_po_join/2, xct_po_sum/2, xct_po_add/2, xct_po_addsub/3, xct_rs_ser/1, xct_ser/1, xct_same_p/2, xct_and/2, xct_or/2, xct_xor/2, xct_scalar_p/1, xct_addsub/3, xct_lb_sub/4, xct_nfx_k_p/2, xct_mul/2, xct_tz/2, xct_shl_k/2, xct_shr_k/3, xct_not/1, xct_data/1, xct_zext/2, xct_ty_width/1, xct_cmp_decide/4, xct_bool_av/3, xct_b1_decide/1, xct_viol/2, xct_rg_get/2, xct_rg_put/6, xct_meta_kind_p/1, xct_meta_end/1, xct_cls/2, xct_objrel/4, xct_orel_w/2, xct_meta_load_p/4, xct_meta_av/2, xct_base_ids/1, xct_rg_read_loop/5, xct_rg_read_meta/2, xct_rg_read_hdr/2, xct_rg_meta_sec_p/3, xct_rg_read_word/4, xct_rg_write_loop/5, xct_hdr_touch_p/1, xct_mark_dhdr/2, xct_rg_join_loop/5, xct_hp_join_all/3, xct_rg_write_all/4, xct_fld_word_p/2, xct_fld_init/3, xct_fld_live_p/2, xct_fld_kill/2, xct_fld_put/4, xct_heap_store/7, xct_fld_load/4, xct_tc_fix_slot_p/2, xct_tc_val_slot_p/1, xct_tc_in_block_p/2, xct_tc_init_av/1, xct_tc_load/3, xct_tc_load_span_loop/5, xct_tc_load_span/4, xct_const_cell_p/1, xct_cell_load_av/2, xct_reach_secret_p/2, xct_kind_tag/1, xct_ptr_av/2, xct_hp_av/0, xct_hp_entry_av/0, xct_hp_init/1, xct_hp_reg_p/1, xct_hp_fresh_p/1, xct_hp_copy/2, xct_fixnum_av/1, xct_rt_abort_p/1, xct_rt_kind/1, xct_arg/2, xct_need_pub/4, xct_need_fixnum/4, xct_base_meta_p/2, xct_base_i64vec_p/2, xct_rt_read/5, xct_rt_unbox/4, xct_rt_box/4, xct_rt_write/6, xct_rt_sbpush_span/6, xct_rt_sbstr/5, xct_rt_strcopy/5, xct_ln_sums/2, xct_sub_lens/3, xct_rt_ntt/5, xct_rt_pqmul/5, xct_rt_ecc/5, xct_rt_keccak/5, xct_rt_hmac/5, xct_rt_sha256_mid/5, xct_rt_blake2b/5, xct_rt_aead/6, xct_exact_nil_p/1, xct_rt_argon2_fill/5, xct_rt_sslot_aead_into/6, xct_rt_sslot_quic/6, xct_rt_sslot_tls13/6, xct_rt_modexp/5, xct_hash_ln/2, xct_rt_apply/5, xct_parse_spec/1, xct_last_colon/2, xct_suffix_kind/1, xct_parse_idx_list/6, xct_struct_open_p/2, xct_parse_struct/2, xct_digits_end/2, xct_digits_val/4, xct_parse_fields/4, xct_name_match_p/2, xct_param_kind/1, xct_facts_has_p/2, xct_facts_kind_p/2, xct_entry_arg/4, xct_entry_av/4, xct_entry_struct/3, xct_entry_fields/7, xct_entry_field/4, xct_entry_args_loop/6, xct_new_ctx/1, xct_declass_p/2, xct_parse_body/2, xct_parse_block/1, xct_parse_func/1, xct_parse_blocks_loop/5, xct_ssa_err/1, xct_ssa_names_err/2, xct_index_funcs/3, xct_resolve_name/2, xct_opnd/2, xct_tag0_refine/3, xct_vn/2, xct_vn_local_p/2, xct_def/3, xct_def_dsts/3, xct_loc_alias/4, xct_where/1, xct_all_p/1, xct_opnds/2, xct_cars/2, xct_last/1, xct_imm/1, xct_type_of/1, xct_loaded/3, xct_mem_shape/2, xct_disp_of/1, xct_disp_av/2, xct_addr_check/5, xct_idx_scale/2, xct_scaled_idx_nn_p/3, xct_eval_load/4, xct_word_ty_p/1, xct_idx_nn_p/3, xct_eval_store/3, xct_reach_taint/2, xct_store_taint/2, xct_eval_shift/4, xct_add_nn/5, xct_off_alias/5, xct_off_nn_p/2, xct_eval_binop/4, xct_eval_cmp/4, xct_eval_unop/5, xct_eval_select/3, xct_eval_alloc/4, xct_eval_alloc_fill/4, xct_eval_float/4, xct_load_op_p/1, xct_store_op_p/1, xct_cmp_op_p/1, xct_float_op_p/1, xct_unop_p/1, xct_binop_p/1, xct_eval_hconst/3, xct_hconst_int/1, xct_eval_inst/2, xct_fix_mul_no_ovf_p/2, xct_eval_multi/4, xct_eval_tcstore/2, xct_eval_mem/3, xct_sym_name/1, xct_eval_call/4, xct_do_call/4, xct_edge/4, xct_param_nn/5, xct_edge_facts/4, xct_bind_params/3, xct_result_tail_p/3, xct_eval_br/2, xct_sh3_ub_facts/3, xct_br_facts/2, xct_eval_switch/2, xct_add_ret/2, xct_eval_term/2, xct_fact_redef_p/2, xct_run_block/2, xct_pass/1, xct_fix_loop/2, xct_frame_keys/0, xct_copy_keys/3, xct_run_fn/3, xct_get_parsed/2, xct_widen/1, xct_ser_list/1, xct_call_fn/3, xct_rounds/4, xct_noret_check/3, xct_check_air_opts/6, xct_check_air/5]).
-export_type([xct_amap/0]).

%% Maps keyed by registers, stack offsets, parameter indices or instruction indices.
-type xct_amap() :: #{any() => any()}.

%% True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums).
% -spec xct_fix_p(any()) -> boolean().
xct_fix_p(X) ->
    (is_number(X) andalso (X >= -1152921504606846976) andalso (X < 1152921504606846976)).

%% Build a normalized abstract value: a fully known value is always public.
% -spec xct_mk(any(), integer(), integer(), any(), any(), any(), any()) -> any().
xct_mk(S, Kz, Ko, Hz, Fx, Rs, So) ->
    Full = case al_truthy(Hz) of true -> ((Kz bor Ko) =:= 65535); false -> nil end,
    al_vec([
        case al_truthy(Full) of
            true -> nil;
            false -> S
        end,
        Kz,
        Ko,
        Hz,
        case al_truthy(Full) of
            true -> true;
            false -> Fx
        end,
        Rs,
        So,
        Hz,
        nil,
        nil,
        nil,
        nil,
        nil
    ]).

%% Secret flag of an abstract value.
xct_s(V) ->
    al_at(V, 0).

%% Known-zero mask of bits 0..15.
% -spec xct_kz(any()) -> integer().
xct_kz(V) ->
    al_at(V, 1).

%% Known-one mask of bits 0..15.
% -spec xct_ko(any()) -> integer().
xct_ko(V) ->
    al_at(V, 2).

%% True when bits 16..63 are known zero.
xct_hz(V) ->
    al_at(V, 3).

%% True when the value lies in the signed 61-bit fixnum range.
xct_fx(V) ->
    al_at(V, 4).

%% Region set the value may point into (nil = not a pointer).
xct_rs(V) ->
    al_at(V, 5).

%% Stack offset of a stack pointer (Level B), or nil.
xct_so(V) ->
    al_at(V, 6).

%% True when the value is known non-negative.
xct_nn(V) ->
    al_at(V, 7).

%% Object position of a pointer (exact, (lb) or nil).
xct_po(V) ->
    al_at(V, 8).

%% Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2).
xct_ln(V) ->
    case (xct_po(V) =:= 2) of
        true -> al_at(V, 9);
        false -> nil
    end.

%% True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
%% virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
xct_sm(V) ->
    al_at(V, 10).

%% Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil.
xct_lb(V) ->
    al_at(V, 11).

%% Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil.
xct_uub(V) ->
    al_at(V, 12).

%% Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil.
xct_uub_of(V) ->
    U0 = xct_uub(V),
    Kb = case al_truthy(xct_hz(V)) of
        true -> al_wrap(((xct_kz(V) bxor 65535) + 1));
        false -> nil
    end,
    case (is_number(U0) andalso is_number(Kb)) of
        true -> case (U0 < Kb) of
            true -> U0;
            false -> Kb
        end;
        false -> case is_number(U0) of
            true -> U0;
            false -> case is_number(Kb) of
                true -> Kb;
                false -> nil
            end
        end
    end.

%% Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil.
xct_lb_of(V) ->
    case is_number(xct_lb(V)) of
        true -> xct_lb(V);
        false -> case al_truthy(xct_known_p(V)) of
            true -> xct_ko(V);
            false -> nil
        end
    end.

%% Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride).
% local
% -spec xct_align_max(integer(), integer()) -> integer().
xct_align_max(M, Kz) ->
    case ((Kz band 63) =:= 63) of
        true -> (M band -64);
        false -> case ((Kz band 31) =:= 31) of
            true -> (M band -32);
            false -> case ((Kz band 15) =:= 15) of
                true -> (M band -16);
                false -> case ((Kz band 7) =:= 7) of
                    true -> (M band -8);
                    false -> case ((Kz band 3) =:= 3) of
                        true -> (M band -4);
                        false -> case ((Kz band 1) =:= 1) of
                            true -> (M band -2);
                            false -> M
                        end
                    end
                end
            end
        end
    end.

%% Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
%% alignment bits in `kz`), or nil when unbounded.
xct_max_of(V) ->
    U = xct_uub_of(V),
    case ((not is_number(U)) orelse (U =< 0)) of
        true -> nil;
        false -> xct_align_max(al_wrap((U - 1)), xct_kz(V))
    end.

%% Copy v with length set ln.
xct_with_ln(V, Ln) ->
    al_put(V, 9, Ln).

%% Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths.
xct_ln_join(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false ->
            U = xav_list_fold(fun(Acc, K) -> al_put(Acc, K, true) end, A, maps:keys(B)),
            case (al_len(U) > 8) of
                true -> nil;
                false -> U
            end
    end.

%% Copy v marked non-negative.
xct_with_nn(V) ->
    al_put(V, 7, true).

%% Copy v with object position po.
xct_with_po(V, Po) ->
    al_put(V, 8, Po).

%% The region set of an unattributed pointer.
xct_unk_rs() ->
    al_put(#{}, "unk", true).

%% A public value with no known bits that is not a pointer.
xct_pub() ->
    xct_mk(nil, 0, 0, nil, nil, nil, nil).

%% Fail-closed top: a secret value that may point anywhere.
xct_top() ->
    xct_mk(true, 0, 0, nil, nil, xct_unk_rs(), nil).

%% A secret scalar with no known bits.
xct_sec() ->
    xct_mk(true, 0, 0, nil, nil, nil, nil).

%% Abstract value of an integer constant (BigInt constants are public with no known bits).
xct_const(C) ->
    case al_truthy(xct_fix_p(C)) of
        true ->
            Lo = (C band 65535),
            V = xct_mk(nil, (Lo bxor 65535), Lo, ((C >= 0) andalso (C < 65536)), true, nil, nil),
            case (C >= 0) of
                true -> xct_with_nn(V);
                false -> V
            end;
        false -> xct_pub()
    end.

%% Copy v with a new secret flag.
xct_with_s(V, S) ->
    al_put(V, 0, case al_truthy(xct_known_p(V)) of
    true -> nil;
    false -> S
end).

%% Copy v with a new region set and stack offset.
xct_with_rs(V, Rs, So) ->
    al_put(al_put(V, 5, Rs), 6, So).

%% True when every bit of v is known (v is a public constant).
% -spec xct_known_p(any()) -> boolean().
xct_known_p(V) ->
    case al_truthy(xct_hz(V)) of true -> ((xct_kz(V) bor xct_ko(V)) =:= 65535); false -> nil end.

%% The low 3 bits (object tag) of v when all three are known, else -1.
% -spec xct_low3(any()) -> integer().
xct_low3(V) ->
    case (((xct_kz(V) bor xct_ko(V)) band 7) =:= 7) of
        true -> (xct_ko(V) band 7);
        false -> -1
    end.

%% True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public.
% -spec xct_fixnum_p(any()) -> boolean().
xct_fixnum_p(V) ->
    (xct_low3(V) =:= 0).

%% Number of consecutive known low bits of v (0..16).
% -spec xct_tknown(any(), integer()) -> integer().
xct_tknown(V, I) ->
    case (I >= 16) of
        true -> 16;
        false -> case ((((xct_kz(V) bor xct_ko(V)) bsr (I band 63)) band 1) =:= 0) of
            true -> I;
            false -> xct_tknown(V, al_wrap((I + 1)))
        end
    end.

%% Mask with the low n bits set (0 <= n <= 16).
% -spec xct_lomask(integer()) -> integer().
xct_lomask(N) ->
    al_wrap((al_wrap((1 bsl (N band 63))) - 1)).

%% Union of two region sets where nil means not a pointer.
xct_rs_union(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> xav_map_union(A, B)
        end
    end.

%% Add the unattributed region to a region set.
xct_rs_add_unk(Rs) ->
    al_put(case (Rs =:= nil orelse Rs =:= []) of
    true -> #{};
    false -> Rs
end, "unk", true).

%% Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
%% unattributed region for a stack address (the frame offset is lost).
xct_mem_rs(V) ->
    case al_null(xct_so(V)) of
        true -> xct_rs(V);
        false -> xct_rs_add_unk(xct_rs(V))
    end.

%% Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
%% unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
% -spec xct_span_rs(any(), integer()) -> any().
xct_span_rs(Rs, Off) ->
    case ((Rs =:= nil orelse Rs =:= []) orelse ((Off band 7) =:= 0)) of
        true -> Rs;
        false -> xct_rs_add_unk(Rs)
    end.

%% Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed.
xct_rs_join(A, B) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> al_put(xct_rs_union(A, B), "unk", true);
            false -> xav_map_union(A, B)
        end
    end.

%% Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
%% side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
% local
% -spec xct_uub_ladder(integer()) -> any().
xct_uub_ladder(U) ->
    case (U =< 16) of
        true -> 16;
        false -> case (U =< 32) of
            true -> 32;
            false -> case (U =< 64) of
                true -> 64;
                false -> case (U =< 128) of
                    true -> 128;
                    false -> case (U =< 256) of
                        true -> 256;
                        false -> case (U =< 512) of
                            true -> 512;
                            false -> case (U =< 1024) of
                                true -> 1024;
                                false -> case (U =< 4096) of
                                    true -> 4096;
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
%% Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
%% bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
% local
xct_uub_join(A, B, Ua, Ub) ->
    Sa = xct_uub(A),
    Sb = xct_uub(B),
    case ((not is_number(Ua)) orelse (not is_number(Ub))) of
        true -> nil;
        false -> case ((Sa =:= nil orelse Sa =:= []) andalso (Sb =:= nil orelse Sb =:= [])) of
            true -> nil;
            false -> case (is_number(Sa) andalso ((Sb =:= nil orelse Sb =:= []) orelse (Sb =< Sa)) andalso (Ub =< Sa)) of
                true -> Sa;
                false -> case ((Sa =:= nil orelse Sa =:= []) andalso is_number(Sb) andalso (Ua =< Sb)) of
                    true -> Sb;
                    false -> case (is_number(Sa) andalso is_number(Sb) andalso (Sa =:= Sb)) of
                        true -> Sa;
                        false -> case (Ua =:= Ub) of
                            true -> Ua;
                            false -> case (al_truthy(xct_known_p(A)) andalso (xct_ko(A) < Ub)) of
                                true -> Ub;
                                false -> case (al_truthy(xct_known_p(B)) andalso (xct_ko(B) < Ua)) of
                                    true -> Ua;
                                    false -> xct_uub_ladder(
                                        case (Ua > Ub) of
                                            true -> Ua;
                                            false -> Ub
                                        end
                                    )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Least upper bound of two abstract values (nil is bottom = not yet reached).
%% Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
%% its region set plus "const" rather than widening to "unk".
xct_join(A, B) ->
    case (A =:= nil orelse A =:= []) of
        true -> B;
        false -> case (B =:= nil orelse B =:= []) of
            true -> A;
            false -> case al_truthy(xct_same_p(A, B)) of
                true -> A;
                false -> SoA = xct_so(A),
                SoB = xct_so(B),
                SoEq = ((not (SoA =:= nil orelse SoA =:= [])) andalso
                    (not (SoB =:= nil orelse SoB =:= [])) andalso
                    (SoA =:= SoB)),
                Ra = case (al_truthy(xct_exact_nil_p(A)) andalso (not al_null(xct_rs(B)))) of
                    true -> al_put(#{}, "const", true);
                    false -> xct_rs(A)
                end,
                Rb = case (al_truthy(xct_exact_nil_p(B)) andalso (not al_null(xct_rs(A)))) of
                    true -> al_put(#{}, "const", true);
                    false -> xct_rs(B)
                end,
                Rs = xct_rs_join(Ra, Rb),
                Rs2 = case ((not al_truthy(SoEq)) andalso
                    ((not (SoA =:= nil orelse SoA =:= [])) orelse (not (SoB =:= nil orelse SoB =:= [])))) of
                    true -> xct_rs_add_unk(Rs);
                    false -> Rs
                end,
                R = xct_mk(
                    case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
                    (xct_kz(A) band xct_kz(B)),
                    (xct_ko(A) band xct_ko(B)),
                    case al_truthy(xct_hz(A)) of true -> xct_hz(B); false -> nil end,
                    case al_truthy(xct_fx(A)) of true -> xct_fx(B); false -> nil end,
                    Rs2,
                    case al_truthy(SoEq) of
                        true -> SoA;
                        false -> nil
                    end
                ),
                La = xct_lb_of(A),
                Lb = xct_lb_of(B),
                Ua = xct_uub_of(A),
                Ub = xct_uub_of(B),
                al_put(al_put(al_put(xct_with_ln(
    xct_with_po(
        case (al_truthy(xct_nn(A)) andalso al_truthy(xct_nn(B))) of
            true -> xct_with_nn(R);
            false -> R
        end,
        xct_po_join(xct_po(A), xct_po(B))
    ),
    xct_ln_join(xct_ln(A), xct_ln(B))
), 10, case al_truthy(xct_sm(A)) of true -> xct_sm(B); false -> nil end), 11, case (is_number(La) andalso
    is_number(Lb) andalso
    (is_number(xct_lb(A)) orelse is_number(xct_lb(B)) orelse (not (La =:= Lb)))) of
    true ->
        case (La < Lb) of
            true -> La;
            false -> Lb
        end;
    false -> nil
end), 12, xct_uub_join(A, B, Ua, Ub))
            end
        end
    end.

%% Lower bound of an object position (nil when unknown).
xct_po_lb(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case (is_list(P) andalso P =/= []) of
            true -> al_car(P);
            false -> P
        end
    end.

%% Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown).
xct_po_ub(P) ->
    case is_number(P) of
        true -> P;
        false -> case ((is_list(P) andalso P =/= []) andalso is_number(al_cdr(P))) of
            true -> al_cdr(P);
            false -> nil
        end
    end.

%% Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound.
xct_po_join(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A =:= B) of
            true -> A;
            false -> [
                case (xct_po_lb(A) < xct_po_lb(B)) of
                    true -> xct_po_lb(A);
                    false -> xct_po_lb(B)
                end
            ]
        end
    end.

%% Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63.
% -spec xct_po_sum(integer(), integer()) -> any().
xct_po_sum(A, B) ->
    Lim = 288230376151711744,
    case ((A < al_wrap((0 - Lim))) orelse (A > Lim) orelse (B < al_wrap((0 - Lim))) orelse (B > Lim)) of
        true -> nil;
        false -> S = al_wrap((A + B)),
        case ((S < al_wrap((0 - Lim))) orelse (S > Lim)) of
            true -> nil;
            false -> S
        end
    end.

%% Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals).
% -spec xct_po_add(any(), integer()) -> any().
xct_po_add(P, K) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false ->
            S = xct_po_sum(xct_po_lb(P), K),
            U = xct_po_ub(P),
            case (S =:= nil orelse S =:= []) of
                true -> nil;
                false -> case (not (is_list(P) andalso P =/= [])) of
                    true -> S;
                    false -> case is_number(U) of
                        true -> Su = xct_po_sum(U, K),
                        case (Su =:= nil orelse Su =:= []) of
                            true -> [S];
                            false -> al_cons(S, Su)
                        end;
                        false -> [S]
                    end
                end
            end
    end.

%% Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
%% bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
%% keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
% -spec xct_po_addsub(any(), any(), boolean()) -> any().
xct_po_addsub(A, B, SubP) ->
    Pa = xct_po(A),
    Pb = xct_po(B),
    case ((not (Pa =:= nil orelse Pa =:= [])) andalso
        (Pb =:= nil orelse Pb =:= []) andalso
        al_truthy(xct_known_p(B))) of
        true -> xct_po_add(
            Pa,
            case al_truthy(SubP) of
                true -> al_wrap((0 - xct_ko(B)));
                false -> xct_ko(B)
            end
        );
        false -> case ((not (Pa =:= nil orelse Pa =:= [])) andalso
            (Pb =:= nil orelse Pb =:= []) andalso
            (not al_truthy(SubP)) andalso
            al_truthy(xct_nn(B)) andalso
            al_null(xct_rs(B))) of
            true -> Ua = xct_po_ub(Pa),
            Mb = xct_max_of(B),
            Lbb = xct_lb_of(B),
            case (is_number(Ua) andalso is_number(Mb) andalso (Mb =< 67108864)) of
                true -> Lo0 = case (is_number(Lbb) andalso (Lbb >= 0)) of
                    true -> xct_po_sum(xct_po_lb(Pa), Lbb);
                    false -> xct_po_lb(Pa)
                end,
                Lo = case (Lo0 =:= nil orelse Lo0 =:= []) of
                    true -> xct_po_lb(Pa);
                    false -> Lo0
                end,
                Hi = xct_po_sum(Ua, Mb),
                case (Hi =:= nil orelse Hi =:= []) of
                    true -> [Lo];
                    false -> al_cons(Lo, Hi)
                end;
                false -> case is_number(Pa) of
                    true -> [Pa];
                    false -> nil
                end
            end;
            false -> case ((not al_truthy(SubP)) andalso
                (not (Pb =:= nil orelse Pb =:= [])) andalso
                (Pa =:= nil orelse Pa =:= []) andalso
                al_truthy(xct_known_p(A))) of
                true -> xct_po_add(Pb, xct_ko(A));
                false -> case ((not al_truthy(SubP)) andalso
                    (not (Pb =:= nil orelse Pb =:= [])) andalso
                    (Pa =:= nil orelse Pa =:= []) andalso
                    al_truthy(xct_nn(A)) andalso
                    al_null(xct_rs(A))) of
                    true -> Ub = xct_po_ub(Pb),
                    Ma = xct_max_of(A),
                    Lba = xct_lb_of(A),
                    case (is_number(Ub) andalso is_number(Ma) andalso (Ma =< 67108864)) of
                        true -> Lo0_1 = case (is_number(Lba) andalso (Lba >= 0)) of
                            true -> xct_po_sum(xct_po_lb(Pb), Lba);
                            false -> xct_po_lb(Pb)
                        end,
                        Lo_1 = case (Lo0_1 =:= nil orelse Lo0_1 =:= []) of
                            true -> xct_po_lb(Pb);
                            false -> Lo0_1
                        end,
                        Hi_1 = xct_po_sum(Ub, Ma),
                        case (Hi_1 =:= nil orelse Hi_1 =:= []) of
                            true -> [Lo_1];
                            false -> al_cons(Lo_1, Hi_1)
                        end;
                        false -> case is_number(Pb) of
                            true -> [Pb];
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Canonical string of a region set.
% -spec xct_rs_ser(any()) -> string().
xct_rs_ser(Rs) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> "-";
        false -> al_str(maps:keys(Rs))
    end.

%% Canonical string of an abstract value, used for change detection and call-context keys.
% -spec xct_ser(any()) -> string().
xct_ser(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> "_";
        false ->
            (case al_truthy(xct_s(V)) of
    true -> "S";
    false -> "P"
end ++ al_str(xct_kz(V)) ++ "/" ++ al_str(xct_ko(V)) ++ case al_truthy(xct_hz(V)) of
    true -> "h";
    false -> ""
end ++ case al_truthy(xct_fx(V)) of
    true -> "f";
    false -> ""
end ++ xct_rs_ser(xct_rs(V)) ++ case al_null(xct_so(V)) of
    true -> "";
    false -> ("@" ++ al_str(xct_so(V)))
end ++ case al_truthy(xct_nn(V)) of
    true -> "n";
    false -> ""
end ++ case al_null(xct_po(V)) of
    true -> "";
    false -> ("p" ++ al_str(xct_po(V)))
end ++ case al_null(xct_ln(V)) of
    true -> "";
    false -> ("l" ++ al_str(maps:keys(xct_ln(V))))
end ++ case al_truthy(xct_sm(V)) of
    true -> "q";
    false -> ""
end ++ case al_null(xct_lb(V)) of
    true -> "";
    false -> ("b" ++ al_str(xct_lb(V)))
end ++ case al_null(xct_uub(V)) of
    true -> "";
    false -> ("u" ++ al_str(xct_uub(V)))
end)
    end.

%% True when two abstract values are identical.
% -spec xct_same_p(any(), any()) -> boolean().
xct_same_p(A, B) ->
    (xct_ser(A) =:= xct_ser(B)).

%% Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
%% a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
%% `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
xct_and(A, B) ->
    Hz = case xct_hz(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_hz(B) end,
    Nfx = case case al_truthy(xct_nn(A)) of true -> xct_fx(A); false -> nil end of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case al_truthy(xct_nn(B)) of true -> xct_fx(B); false -> nil end
    end,
    R = xct_mk(
        case xct_s(A) of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> xct_s(B) end,
        (xct_kz(A) bor xct_kz(B)),
        (xct_ko(A) band xct_ko(B)),
        Hz,
        case Hz of
            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
            _ ->
                case Nfx of
                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                    _ ->
                        case al_truthy(xct_fx(A)) of true -> xct_fx(B); false -> nil end
                end
        end,
        xct_rs_union(xct_mem_rs(A), xct_mem_rs(B)),
        nil
    ),
    R1 = case (al_truthy(xct_nn(A)) orelse al_truthy(xct_nn(B))) of
        true -> xct_with_nn(R);
        false -> R
    end,
    Ua = case (al_truthy(xct_nn(A)) andalso al_truthy(xct_scalar_p(A)) andalso al_truthy(xct_scalar_p(B))) of
        true -> xct_uub(A);
        false -> nil
    end,
    Ub = case (al_truthy(xct_nn(B)) andalso al_truthy(xct_scalar_p(A)) andalso al_truthy(xct_scalar_p(B))) of
        true -> xct_uub(B);
        false -> nil
    end,
    U = case (is_number(Ua) andalso is_number(Ub)) of
        true -> case (Ua < Ub) of
            true -> Ua;
            false -> Ub
        end;
        false -> case is_number(Ua) of
            true -> Ua;
            false -> case is_number(Ub) of
                true -> Ub;
                false -> nil
            end
        end
    end,
    case (is_number(U) andalso (not al_truthy(xct_known_p(R1)))) of
        true -> al_put(R1, 12, U);
        false -> R1
    end.

%% Bitwise or.
xct_or(A, B) ->
    xct_mk(
        case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
        (xct_kz(A) band xct_kz(B)),
        (xct_ko(A) bor xct_ko(B)),
        case al_truthy(xct_hz(A)) of true -> xct_hz(B); false -> nil end,
        case al_truthy(xct_fx(A)) of true -> xct_fx(B); false -> nil end,
        xct_rs_union(xct_mem_rs(A), xct_mem_rs(B)),
        nil
    ).

%% Bitwise xor.
xct_xor(A, B) ->
    Kz = ((xct_kz(A) band xct_kz(B)) bor (xct_ko(A) band xct_ko(B))),
    Ko = ((xct_kz(A) band xct_ko(B)) bor (xct_ko(A) band xct_kz(B))),
    xct_mk(
        case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
        Kz,
        Ko,
        case al_truthy(xct_hz(A)) of true -> xct_hz(B); false -> nil end,
        case al_truthy(xct_fx(A)) of true -> xct_fx(B); false -> nil end,
        xct_rs_union(xct_mem_rs(A), xct_mem_rs(B)),
        nil
    ).

%% True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset).
% -spec xct_scalar_p(any()) -> boolean().
xct_scalar_p(V) ->
    (al_null(xct_rs(V)) andalso al_null(xct_so(V))).

%% Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
%% 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
%% fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
% -spec xct_addsub(any(), any(), boolean()) -> any().
xct_addsub(A, B, SubP) ->
    N = case (xct_tknown(A, 0) < xct_tknown(B, 0)) of
        true -> xct_tknown(A, 0);
        false -> xct_tknown(B, 0)
    end,
    M = xct_lomask(N),
    R = (case al_truthy(SubP) of
    true -> al_wrap((xct_ko(A) - xct_ko(B)));
    false -> al_wrap((xct_ko(A) + xct_ko(B)))
end band M),
    So = case ((not al_null(xct_so(A))) andalso al_truthy(xct_known_p(B))) of
        true -> case al_truthy(SubP) of
            true -> xcb_fx_sub(xct_so(A), xct_ko(B));
            false -> xcb_fx_add(xct_so(A), xct_ko(B))
        end;
        false -> case ((not al_truthy(SubP)) andalso (not al_null(xct_so(B))) andalso al_truthy(xct_known_p(A))) of
            true -> xcb_fx_add(xct_so(B), xct_ko(A));
            false -> nil
        end
    end,
    Rs = xct_rs_union(xct_rs(A), xct_rs(B)),
    Rs2 = case ((So =:= nil orelse So =:= []) andalso
        ((not al_null(xct_so(A))) orelse (not al_null(xct_so(B))))) of
        true -> xct_rs_add_unk(Rs);
        false -> Rs
    end,
    Pure = case (Rs2 =:= nil orelse Rs2 =:= []) of
        true ->
            case (So =:= nil orelse So =:= []) of
                true ->
                    case al_truthy(xct_scalar_p(A)) of true -> xct_scalar_p(B); false -> nil end;
                false -> nil
            end;
        false -> nil
    end,
    S = case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
    Kz = ((R bxor M) band M),
    xct_lb_sub(
        A,
        B,
        SubP,
        xct_with_po(
            case (al_truthy(xct_known_p(A)) andalso al_truthy(xct_known_p(B))) of
                true -> xct_with_rs(
                    xct_const(
                        case al_truthy(SubP) of
                            true -> (xct_ko(A) - xct_ko(B));
                            false -> (xct_ko(A) + xct_ko(B))
                        end
                    ),
                    Rs2,
                    So
                );
                false -> case (al_truthy(xct_known_p(B)) andalso
                    (xct_ko(B) =:= 0) andalso
                    (not al_truthy(xct_s(B))) andalso
                    al_truthy(xct_scalar_p(B))) of
                    true -> A;
                    false -> case ((not al_truthy(SubP)) andalso
                        al_truthy(xct_known_p(A)) andalso
                        (xct_ko(A) =:= 0) andalso
                        (not al_truthy(xct_s(A))) andalso
                        al_truthy(xct_scalar_p(A))) of
                        true -> B;
                        false -> case ((not al_truthy(SubP)) andalso
                            al_truthy(Pure) andalso
                            al_truthy(xct_hz(A)) andalso
                            al_truthy(xct_hz(B))) of
                            true -> xct_with_nn(xct_mk(S, Kz, R, nil, true, nil, nil));
                            false -> case ((not al_truthy(SubP)) andalso
                                al_truthy(Pure) andalso
                                al_truthy(xct_nn(A)) andalso
                                al_truthy(xct_fx(A)) andalso
                                al_truthy(xct_nn(B)) andalso
                                al_truthy(xct_fx(B))) of
                                true -> xct_with_nn(xct_mk(S, Kz, R, nil, nil, nil, nil));
                                false -> xct_mk(S, Kz, R, nil, nil, Rs2, So)
                            end
                        end
                    end
                end
            end,
            xct_po_addsub(A, B, SubP)
        )
    ).

%% Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
%% `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
% -spec xct_lb_sub(any(), any(), boolean(), any()) -> any().
xct_lb_sub(A, B, SubP, R) ->
    Pure = case al_truthy(xct_scalar_p(A)) of true -> xct_scalar_p(B); false -> nil end,
    La = xct_lb_of(A),
    R1 = case (al_truthy(SubP) andalso
        al_truthy(xct_nfx_k_p(A, B)) andalso
        is_number(La) andalso
        (La >= xct_ko(B))) of
        true -> K = xct_ko(B),
        R0 = al_put(xct_with_nn(al_put(R, 4, true)), 11, al_wrap((La - K))),
        Ma = xct_max_of(A),
        case (is_number(Ma) andalso (Ma =< 67108864) andalso (Ma >= K)) of
            true -> al_put(R0, 12, al_wrap((al_wrap((Ma - K)) + 1)));
            false -> R0
        end;
        false -> case ((not al_truthy(SubP)) andalso
            al_truthy(xct_nfx_k_p(A, B)) andalso
            is_number(La) andalso
            (La >= 0) andalso
            (xct_ko(B) >= 0) andalso
            (not al_truthy(xct_known_p(R)))) of
            true -> al_put(R, 11, La);
            false -> R
        end
    end,
    case ((not al_truthy(SubP)) andalso
        al_truthy(Pure) andalso
        al_truthy(xct_nn(A)) andalso
        al_truthy(xct_nn(B)) andalso
        (not al_truthy(xct_known_p(R1)))) of
        true ->
            Ma_1 = xct_max_of(A),
            Mb = xct_max_of(B),
            case (is_number(Ma_1) andalso is_number(Mb) andalso (Ma_1 =< 67108864) andalso (Mb =< 67108864)) of
                true ->
                    Sm = al_wrap((Ma_1 + Mb)),
                    R2 = al_put(xct_with_nn(R1), 4, true),
                    R3 = case (Sm < 65536) of
                        true -> al_put(R2, 3, true);
                        false -> R2
                    end,
                    case ((is_number(xct_uub(A)) orelse is_number(xct_uub(B))) andalso (Sm =< 4096)) of
                        true ->
                            Ea = case is_number(xct_uub(A)) of
                                true -> xct_align_max(al_wrap((xct_uub(A) - 1)), xct_kz(A));
                                false -> Ma_1
                            end,
                            Eb = case is_number(xct_uub(B)) of
                                true -> xct_align_max(al_wrap((xct_uub(B) - 1)), xct_kz(B));
                                false -> Mb
                            end,
                            Es = al_wrap((Ea + Eb)),
                            case (Es =< 4096) of
                                true -> al_put(R3, 12, al_wrap((Es + 1)));
                                false -> R3
                            end;
                        false -> R3
                    end;
                false -> R1
            end;
        false -> R1
    end.

%% True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative.
% -spec xct_nfx_k_p(any(), any()) -> boolean().
xct_nfx_k_p(A, B) ->
    case al_truthy(xct_nn(A)) of
        true ->
            case al_truthy(xct_fx(A)) of
                true ->
                    case al_null(xct_rs(A)) of
                        true ->
                            case al_null(xct_so(A)) of
                                true ->
                                    case al_truthy(xct_known_p(B)) of
                                        true ->
                                            (al_null(xct_rs(B)) andalso al_null(xct_so(B)));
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

%% Multiplication: trailing known-zero bits add up.
xct_mul(A, B) ->
    Za = xct_tz(A, 0),
    Zb = xct_tz(B, 0),
    Z = case (al_wrap((Za + Zb)) > 16) of
        true -> 16;
        false -> al_wrap((Za + Zb))
    end,
    Rs = xct_rs_union(xct_mem_rs(A), xct_mem_rs(B)),
    case (al_truthy(xct_known_p(A)) andalso al_truthy(xct_known_p(B))) of
        true -> xct_with_rs(xct_const((xct_ko(A) * xct_ko(B))), Rs, nil);
        false ->
            xct_mk(
                case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
                xct_lomask(Z),
                0,
                nil,
                nil,
                Rs,
                nil
            )
    end.

%% Number of consecutive known-zero low bits of v (0..16).
% -spec xct_tz(any(), integer()) -> integer().
xct_tz(V, I) ->
    case (I >= 16) of
        true -> 16;
        false -> case (((xct_kz(V) bsr (I band 63)) band 1) =:= 0) of
            true -> I;
            false -> xct_tz(V, al_wrap((I + 1)))
        end
    end.

%% Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
%% Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
% -spec xct_shl_k(any(), integer()) -> any().
xct_shl_k(A, K) ->
    case (K =< 0) of
        true -> A;
        false -> case (al_truthy(xct_known_p(A)) andalso
            (K < 32) andalso
            al_null(xct_rs(A)) andalso
            al_null(xct_so(A))) of
            true -> xct_const(al_wrap((xct_ko(A) bsl (K band 63))));
            false -> case (K >= 16) of
                true -> xct_mk(xct_s(A), 65535, 0, nil, nil, xct_mem_rs(A), nil);
                false -> HzNn = case al_truthy(xct_hz(A)) of
                    true ->
                        (al_null(xct_rs(A)) andalso al_null(xct_so(A)));
                    false -> nil
                end,
                Hz = case al_truthy(HzNn) of
                    true ->
                        ((xct_kz(A) bsr (al_wrap((16 - K)) band 63)) =:= xct_lomask(K));
                    false -> nil
                end,
                FxNn = case (K =< 3) of
                    true ->
                        case al_truthy(xct_nn(A)) of
                            true ->
                                case al_truthy(xct_fx(A)) of
                                    true ->
                                        (al_null(xct_rs(A)) andalso al_null(xct_so(A)));
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                R = xct_mk(
                    xct_s(A),
                    ((al_wrap((xct_kz(A) bsl (K band 63))) bor xct_lomask(K)) band 65535),
                    (al_wrap((xct_ko(A) bsl (K band 63))) band 65535),
                    Hz,
                    case HzNn of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case al_truthy(FxNn) of true -> xct_sm(A); false -> nil end
                    end,
                    xct_mem_rs(A),
                    nil
                ),
                Ua = case (al_truthy(xct_nn(A)) andalso al_null(xct_rs(A)) andalso al_null(xct_so(A))) of
                    true ->
                        case is_number(xct_uub(A)) of
                            true -> xct_uub(A);
                            false -> xct_uub_of(A)
                        end;
                    false -> nil
                end,
                Nu = case (is_number(Ua) andalso
                    (Ua > 0) andalso
                    (Ua =< 67108864) andalso
                    (al_wrap((Ua bsl (K band 63))) =< 67108864)) of
                    true -> al_wrap((Ua bsl (K band 63)));
                    false -> nil
                end,
                R1 = case (al_truthy(HzNn) orelse al_truthy(FxNn) orelse is_number(Nu)) of
                    true -> xct_with_nn(R);
                    false -> R
                end,
                case is_number(Nu) of
                    true -> al_put(R1, 12, Nu);
                    false -> R1
                end
            end
        end
    end.

%% Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
%% non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
% -spec xct_shr_k(any(), integer(), boolean()) -> any().
xct_shr_k(A, K, ArithP) ->
    Fx = case case al_truthy(ArithP) of true -> (K >= 3); false -> nil end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (K >= 4) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xct_hz(A) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case al_truthy(ArithP) of true -> xct_fx(A); false -> nil end
                    end
            end
    end,
    Rs = xct_mem_rs(A),
    Ua = case (al_truthy(xct_nn(A)) andalso al_null(xct_rs(A)) andalso al_null(xct_so(A))) of
        true -> xct_uub_of(A);
        false -> nil
    end,
    Nu = case (is_number(Ua) andalso (Ua > 0) andalso (K < 16)) of
        true -> al_wrap(((al_wrap((Ua - 1)) bsr (K band 63)) + 1));
        false -> nil
    end,
    R = case (K =< 0) of
        true -> A;
        false -> case ((K >= 16) andalso al_truthy(xct_hz(A))) of
            true -> xct_with_rs(xct_const(0), Rs, nil);
            false -> case (K >= 16) of
                true -> xct_mk(xct_s(A), 0, 0, nil, Fx, Rs, nil);
                false -> case al_truthy(xct_hz(A)) of
                    true -> xct_mk(
                        xct_s(A),
                        ((xct_kz(A) bsr (K band 63)) bor (65535 bxor (65535 bsr (K band 63)))),
                        (xct_ko(A) bsr (K band 63)),
                        true,
                        true,
                        Rs,
                        nil
                    );
                    false -> case (not al_truthy(xct_nn(A))) of
                        true -> xct_mk(xct_s(A), (xct_kz(A) bsr (K band 63)), (xct_ko(A) bsr (K band 63)), nil, Fx, Rs, nil);
                        false -> xct_with_nn(xct_mk(xct_s(A), (xct_kz(A) bsr (K band 63)), (xct_ko(A) bsr (K band 63)), nil, Fx, Rs, nil))
                    end
                end
            end
        end
    end,
    case ((K > 0) andalso is_number(Nu)) of
        true -> al_put(R, 12, Nu);
        false -> R
    end.

%% Bitwise not.
xct_not(A) ->
    xct_mk(xct_s(A), xct_ko(A), xct_kz(A), nil, xct_fx(A), xct_mem_rs(A), nil).

%% A data-dependent scalar result of the given operands with no known bits.
% -spec xct_data(list()) -> any().
xct_data(Avs) ->
    Rs = xav_list_fold(fun(Acc, V) -> xct_rs_union(Acc, xct_mem_rs(V)) end, nil, Avs),
    xct_mk(xav_list_any_p(fun(V_1) -> (not al_null(xct_s(V_1))) end, Avs), 0, 0, nil, nil, Rs, nil).

%% Zero-extension from a width in bits (8, 16 or 32; 1 for booleans).
% -spec xct_zext(any(), integer()) -> any().
xct_zext(A, W) ->
    Rs = xct_mem_rs(A),
    case (W =< 1) of
        true -> xct_mk(xct_s(A), (xct_kz(A) bor 65534), (xct_ko(A) band 1), true, true, Rs, nil);
        false -> case (W =< 8) of
            true -> xct_mk(xct_s(A), (xct_kz(A) bor 65280), (xct_ko(A) band 255), true, true, Rs, nil);
            false -> case (W =< 16) of
                true -> xct_mk(xct_s(A), xct_kz(A), xct_ko(A), true, true, Rs, nil);
                false -> case (W =< 32) of
                    true -> xct_with_nn(xct_mk(xct_s(A), xct_kz(A), xct_ko(A), nil, true, Rs, nil));
                    false -> A
                end
            end
        end
    end.

%% Width in bits of an AIR scalar type name (64 when unknown).
% -spec xct_ty_width(any()) -> integer().
xct_ty_width(Ty) ->
    case (Ty =:= "b1") of
        true -> 1;
        false -> case ((Ty =:= "i8") orelse (Ty =:= "u8")) of
            true -> 8;
            false -> case ((Ty =:= "i16") orelse (Ty =:= "u16")) of
                true -> 16;
                false -> case ((Ty =:= "i32") orelse (Ty =:= "u32") orelse (Ty =:= "f32")) of
                    true -> 32;
                    false -> 64
                end
            end
        end
    end.

%% Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
%% same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
% -spec xct_cmp_decide(string(), any(), any(), boolean()) -> integer().
xct_cmp_decide(Op, A, B, SameP) ->
    Eqk = case al_truthy(SameP) of
        true -> 1;
        false -> case (al_truthy(xct_known_p(A)) andalso al_truthy(xct_known_p(B))) of
            true -> case (xct_ko(A) =:= xct_ko(B)) of
                true -> 1;
                false -> 0
            end;
            false -> case (not (((xct_kz(A) band xct_ko(B)) bor (xct_ko(A) band xct_kz(B))) =:= 0)) of
                true -> 0;
                false -> -1
            end
        end
    end,
    Lt = case al_truthy(SameP) of
        true -> 0;
        false -> case (al_truthy(xct_known_p(A)) andalso al_truthy(xct_known_p(B))) of
            true -> case (xct_ko(A) < xct_ko(B)) of
                true -> 1;
                false -> 0
            end;
            false -> -1
        end
    end,
    case (Op =:= "eq") of
        true -> Eqk;
        false -> case (Op =:= "ne") of
            true -> case (Eqk < 0) of
                true -> -1;
                false -> al_wrap((1 - Eqk))
            end;
            false -> case (Lt < 0) of
                true -> -1;
                false -> case ((Op =:= "lt") orelse (Op =:= "ult")) of
                    true -> Lt;
                    false -> case ((Op =:= "ge") orelse (Op =:= "uge")) of
                        true -> al_wrap((1 - Lt));
                        false -> case ((Op =:= "le") orelse (Op =:= "ule")) of
                            true -> case ((Lt =:= 1) orelse (Eqk =:= 1)) of
                                true -> 1;
                                false -> 0
                            end;
                            false -> case ((Op =:= "gt") orelse (Op =:= "ugt")) of
                                true -> case ((Lt =:= 1) orelse (Eqk =:= 1)) of
                                    true -> 0;
                                    false -> 1
                                end;
                                false -> -1
                            end
                        end
                    end
                end
            end
        end
    end.

%% Boolean (b1) result of a comparison with decision d over operands a and b.
% -spec xct_bool_av(integer(), any(), any()) -> any().
xct_bool_av(D, A, B) ->
    case (D =:= 1) of
        true -> xct_const(1);
        false -> case (D =:= 0) of
            true -> xct_const(0);
            false -> xct_mk(
                case xct_s(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(B) end,
                65534,
                0,
                true,
                true,
                nil,
                nil
            )
        end
    end.

%% Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise.
% -spec xct_b1_decide(any()) -> integer().
xct_b1_decide(C) ->
    case ((xct_ko(C) band 1) =:= 1) of
        true -> 1;
        false -> case ((xct_kz(C) band 1) =:= 1) of
            true -> 0;
            false -> -1
        end
    end.

%% Record a violation when the context is in its checking pass (deduplicated, insertion ordered).
% -spec xct_viol(xai_cfg_map(), string()) -> xai_cfg_map().
xct_viol(C, Msg) ->
    case (not al_truthy(maps:get("check", C, nil))) of
        true -> C;
        false -> case maps:is_key(Msg, maps:get("vseen", C, nil)) of
            true -> C;
            false -> al_put(al_put(C, "vseen", al_put(maps:get("vseen", C, nil), Msg, true)), "viol", al_cons(Msg, maps:get("viol", C, nil)))
        end
    end.

%% Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
%% and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
%% The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
%% while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
%% helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
% -spec xct_rg_get(xai_cfg_map(), string()) -> any().
xct_rg_get(C, Id) ->
    R = maps:get(Id, maps:get("store", C, nil), nil),
    case (Id =:= "tcb") of
        true -> al_vec([true, true, nil, "obj"]);
        false -> case (not (R =:= nil orelse R =:= [])) of
            true -> R;
            false -> case (Id =:= "const") of
                true -> al_vec([nil, nil, true, "obj"]);
                false -> case (Id =:= "cstr") of
                    true -> al_vec([nil, nil, true, "str"]);
                    false -> case (al_truthy(xav_str_starts_with_p(Id, "g:")) andalso
                        (al_truthy(xct_const_cell_p(al_sub(Id, 2, al_len(Id)))) orelse
                            (not al_truthy(maps:get("unkst", C, nil))))) of
                        true -> al_vec([nil, nil, true, "obj"]);
                        false -> al_vec([true, true, nil, "obj"])
                    end
                end
            end
        end
    end.

%% Weakly join a region record into the store, flagging a store change.
% -spec xct_rg_put(xai_cfg_map(), string(), any(), any(), any(), string()) -> xai_cfg_map().
xct_rg_put(C, Id, Ms, Cs, Cfx, Kind) ->
    case (Id =:= "unk") of
        true -> C;
        false ->
            Old = maps:get(Id, maps:get("store", C, nil), nil),
            Nr = case (Old =:= nil orelse Old =:= []) of
                true -> al_vec([Ms, Cs, Cfx, Kind]);
                false ->
                    al_vec([
                        case Ms of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(Old, 0) end,
                        case Cs of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_at(Old, 1) end,
                        case al_truthy(Cfx) of true -> al_at(Old, 2); false -> nil end,
                        case (Kind =:= al_at(Old, 3)) of
                            true -> Kind;
                            false -> "obj"
                        end
                    ])
            end,
            case ((not (Old =:= nil orelse Old =:= [])) andalso (Old =:= Nr)) of
                true -> C;
                false -> al_put(al_put(C, "store", al_put(maps:get("store", C, nil), Id, Nr)), "sver", al_wrap((al_map_get_or(C, "sver", 0) + 1)))
            end
    end.

%% True for region kinds whose header and length words are laid out separately from the content.
% -spec xct_meta_kind_p(any()) -> boolean().
xct_meta_kind_p(Kind) ->
    ((Kind =:= "str") orelse (Kind =:= "i64vec") orelse (Kind =:= "sbuf")).

%% End of the header/length words of a region kind (strbufs also keep their capacity in the header).
% -spec xct_meta_end(string()) -> integer().
xct_meta_end(Kind) ->
    case (Kind =:= "sbuf") of
        true -> 24;
        false -> 16
    end.

%% Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
%% or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
% -spec xct_cls(string(), any()) -> integer().
xct_cls(Kind, Objrel) ->
    case (not al_truthy(xct_meta_kind_p(Kind))) of
        true -> 2;
        false -> case (Objrel =:= nil orelse Objrel =:= []) of
            true -> 2;
            false -> case (is_list(Objrel) andalso Objrel =/= []) of
                true -> case (al_car(Objrel) >= xct_meta_end(Kind)) of
                    true -> 1;
                    false -> 2
                end;
                false -> case (Objrel < 0) of
                    true -> 2;
                    false -> case (Objrel < xct_meta_end(Kind)) of
                        true -> 0;
                        false -> 1
                    end
                end
            end
        end
    end.

%% Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
%% one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
% -spec xct_objrel(any(), any(), boolean(), boolean()) -> any().
xct_objrel(Base, Disp, IdxP, IdxNn) ->
    P = xct_po(Base),
    case ((P =:= nil orelse P =:= []) orelse (not al_truthy(xct_fix_p(Disp)))) of
        true -> nil;
        false -> case (al_truthy(IdxP) andalso (not al_truthy(IdxNn))) of
            true -> nil;
            false -> case al_truthy(IdxP) of
                true -> case is_number(P) of
                    true ->
                        S = xct_po_sum(P, Disp),
                        case (S =:= nil orelse S =:= []) of
                            true -> nil;
                            false -> [S]
                        end;
                    false -> nil
                end;
                false -> xct_po_add(P, Disp)
            end
        end
    end.

%% Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
%% strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
% -spec xct_orel_w(any(), integer()) -> any().
xct_orel_w(Objrel, W) ->
    case (not is_number(Objrel)) of
        true -> Objrel;
        false -> case (Objrel < 0) of
            true -> nil;
            false -> case (((Objrel < 16) andalso (al_wrap((Objrel + W)) > 16)) orelse
                ((Objrel < 24) andalso (al_wrap((Objrel + W)) > 24))) of
                true -> [Objrel];
                false -> Objrel
            end
        end
    end.

%% True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base.
% -spec xct_meta_load_p(xai_cfg_map(), any(), any(), integer()) -> boolean().
xct_meta_load_p(C, Base, Objrel, W) ->
    case (W =:= 8) of
        true ->
            case is_number(Objrel) of
                true ->
                    case (Objrel >= 0) of
                        true ->
                            case ((Objrel band 7) =:= 0) of
                                true ->
                                    case (not al_null(xct_rs(Base))) of
                                        true ->
                                            xav_list_all_p(
                                                fun(Id) -> K = al_at(xct_rg_get(C, Id), 3),
                                                    case al_truthy(xct_meta_kind_p(K)) of true -> (Objrel < xct_meta_end(K)); false -> nil end end,
                                                maps:keys(xct_rs(Base))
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
    end.

%% Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8.
xct_meta_av(V, Objrel) ->
    case al_truthy(xct_s(V)) of
        true -> V;
        false ->
            xct_with_nn(
                case (is_number(Objrel) andalso (Objrel >= 8)) of
                    true -> al_put(al_put(V, 4, true), 10, true);
                    false -> V
                end
            )
    end.

%% Region ids of a base value; a non-pointer base is unattributed.
% -spec xct_base_ids(any()) -> xai_str_list().
xct_base_ids(Base) ->
    case al_null(xct_rs(Base)) of
        true -> ["unk"];
        false -> maps:keys(xct_rs(Base))
    end.

%% Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
%% bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
% -spec xct_rg_read_loop(xai_cfg_map(), xai_str_list(), any(), any(), any()) -> any().
xct_rg_read_loop(C, Ids, Objrel, S, Fx) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> {values, S, Fx};
        false ->
            R = xct_rg_get(C, al_car(Ids)),
            K = xct_cls(al_at(R, 3), Objrel),
            Ids_1 = case al_truthy(xav_str_starts_with_p(al_car(Ids), "hp@")) of
                true -> [al_car(Ids) | al_cons("hp", al_cdr(Ids))];
                false -> Ids
            end,
            case (K =:= 0) of
                true -> xct_rg_read_loop(
                    C,
                    al_cdr(Ids_1),
                    Objrel,
                    case S of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(R, 0) end,
                    Fx
                );
                false -> case (K =:= 1) of
                    true -> xct_rg_read_loop(
                        C,
                        al_cdr(Ids_1),
                        Objrel,
                        case S of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_at(R, 1) end,
                        case al_truthy(Fx) of true -> al_at(R, 2); false -> nil end
                    );
                    false -> xct_rg_read_loop(
                        C,
                        al_cdr(Ids_1),
                        Objrel,
                        case S of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                case al_at(R, 0) of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> al_at(R, 1) end
                        end,
                        case al_truthy(Fx) of true -> al_at(R, 2); false -> nil end
                    )
                end
            end
    end.

%% Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
%% region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
% -spec xct_rg_read_meta(xai_cfg_map(), xai_str_list()) -> any().
xct_rg_read_meta(C, Ids) ->
    xct_rg_read_word(C, Ids, 8, 8).

%% Read the header word (object offset 0) through regions ids: (values s fx).
% -spec xct_rg_read_hdr(xai_cfg_map(), xai_str_list()) -> any().
xct_rg_read_hdr(C, Ids) ->
    xct_rg_read_word(C, Ids, 0, 8).

%% True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret.
% -spec xct_rg_meta_sec_p(xai_cfg_map(), xai_str_list(), boolean()) -> boolean().
xct_rg_meta_sec_p(C, Ids, SbufP) ->
    {values, Hs, _Hf} = xct_rg_read_hdr(C, Ids),
    {values, Ms, _Mf} = xct_rg_read_meta(C, Ids),
    case (al_truthy(Hs) orelse al_truthy(Ms)) of
        true -> true;
        false -> case al_truthy(SbufP) of
            true -> {values, Cs, _Cf} = xct_rg_read_word(C, Ids, 16, 8),
            Cs;
            false -> nil
        end
    end.

%% Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
%% slot when it tracks one there, else from its region-wide bits.
% -spec xct_rg_read_word(xai_cfg_map(), xai_str_list(), any(), integer()) -> any().
xct_rg_read_word(C, Ids, Objrel, W) ->
    R = xav_list_fold(
        fun(Acc, Id) -> Fv = xct_fld_load(C, [Id], Objrel, W),
            {values, S, Fx} = case (Fv =:= nil orelse Fv =:= []) of
                true -> xct_rg_read_loop(C, [Id], Objrel, nil, true);
                false -> {values, xct_s(Fv), xct_fx(Fv)}
            end,
            al_cons(case al_car(Acc) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> S end, case al_truthy(al_cdr(Acc)) of true -> Fx; false -> nil end) end,
        al_cons(nil, true),
        Ids
    ),
    {values, al_car(R), al_cdr(R)}.

%% Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
%% field-sensitive slots of each written region (the store is not an exact aligned word write).
% -spec xct_rg_write_loop(xai_cfg_map(), xai_str_list(), any(), any(), any()) -> xai_cfg_map().
xct_rg_write_loop(C, Ids, Objrel, S, Fx) ->
    xct_rg_join_loop(
        xav_list_fold(fun(Acc, Id) -> xct_fld_kill(Acc, Id) end, C, Ids),
        Ids,
        Objrel,
        S,
        Fx
    ).

%% True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]).
% -spec xct_hdr_touch_p(any()) -> boolean().
xct_hdr_touch_p(Objrel) ->
    (not ((is_number(Objrel) andalso (Objrel >= 8)) orelse
    ((is_list(Objrel) andalso Objrel =/= []) andalso (al_car(Objrel) >= 8)))).

%% Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change.
% -spec xct_mark_dhdr(xai_cfg_map(), string()) -> xai_cfg_map().
xct_mark_dhdr(C, Id) ->
    Dm = maps:get("dhdr", C, nil),
    case ((not (Dm =:= nil orelse Dm =:= [])) andalso maps:is_key(Id, Dm)) of
        true -> C;
        false ->
            al_put(al_put(C, "dhdr", al_put(case (Dm =:= nil orelse Dm =:= []) of
    true -> #{};
    false -> Dm
end, Id, true)), "sver", al_wrap((al_map_get_or(C, "sver", 0) + 1)))
    end.

%% Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
%% object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
%% a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
% -spec xct_rg_join_loop(xai_cfg_map(), xai_str_list(), any(), any(), any()) -> xai_cfg_map().
xct_rg_join_loop(C, Ids, Objrel, S, Fx) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> C;
        false ->
            Id = al_car(Ids),
            R = xct_rg_get(C, Id),
            K = xct_cls(al_at(R, 3), Objrel),
            C1 = case al_truthy(xav_str_starts_with_p(Id, "hp@")) of
                true -> xct_rg_put(C, "hp", S, S, Fx, "obj");
                false -> case (Id =:= "hp") of
                    true -> xct_hp_join_all(C, S, Fx);
                    false -> C
                end
            end,
            C2 = case (Id =:= "unk") of
                true -> Cu0 = xct_rg_write_all(C1, maps:keys(maps:get("store", C1, nil)), S, Fx),
                Cu = case al_truthy(maps:get("unkdhdr", Cu0, nil)) of
                    true -> Cu0;
                    false -> al_put(al_put(Cu0, "unkdhdr", true), "sver", al_wrap((al_map_get_or(Cu0, "sver", 0) + 1)))
                end,
                case (al_truthy(S) andalso (not al_truthy(maps:get("unkst", Cu, nil)))) of
                    true -> al_put(al_put(Cu, "unkst", true), "sver", al_wrap((al_map_get_or(Cu, "sver", 0) + 1)));
                    false -> Cu
                end;
                false -> case (K =:= 0) of
                    true -> xct_rg_put(C1, Id, S, nil, true, al_at(R, 3));
                    false -> case (K =:= 1) of
                        true -> xct_rg_put(C1, Id, nil, S, Fx, al_at(R, 3));
                        false -> xct_rg_put(C1, Id, S, S, Fx, al_at(R, 3))
                    end
                end
            end,
            C3 = case ((not (Id =:= "unk")) andalso al_truthy(xct_hdr_touch_p(Objrel))) of
                true -> xct_mark_dhdr(C2, Id);
                false -> C2
            end,
            xct_rg_join_loop(C3, al_cdr(Ids), Objrel, S, Fx)
    end.

%% Join a store through the heap pointer into every inline bump object region, dropping their field slots.
% -spec xct_hp_join_all(xai_cfg_map(), any(), any()) -> xai_cfg_map().
xct_hp_join_all(C, S, Fx) ->
    xav_list_fold(
        fun(Acc, Id) -> case al_truthy(xav_str_starts_with_p(Id, "hp@")) of
                true -> xct_rg_put(xct_fld_kill(Acc, Id), Id, S, S, Fx, "obj");
                false -> Acc
            end end,
        C,
        maps:keys(maps:get("store", C, nil))
    ).

%% A store through an unattributed pointer may alias every region: join into all of them and drop all field slots.
% -spec xct_rg_write_all(xai_cfg_map(), xai_str_list(), any(), any()) -> xai_cfg_map().
xct_rg_write_all(C, Ids, S, Fx) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> C;
        false ->
            R = xct_rg_get(C, al_car(Ids)),
            xct_rg_write_all(
                xct_rg_put(xct_fld_kill(C, al_car(Ids)), al_car(Ids), S, S, Fx, al_at(R, 3)),
                al_cdr(Ids),
                S,
                Fx
            )
    end.

%% True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks).
% -spec xct_fld_word_p(any(), integer()) -> boolean().
xct_fld_word_p(Objrel, W) ->
    (is_number(Objrel) andalso (W =:= 8) andalso (Objrel >= 0) andalso ((Objrel band 7) =:= 0)).

%% Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed).
% -spec xct_fld_init(xai_cfg_map(), string(), xct_amap()) -> xai_cfg_map().
xct_fld_init(C, Id, M) ->
    case maps:is_key(Id, maps:get("fld", C, nil)) of
        true -> C;
        false -> al_put(C, "fld", al_put(maps:get("fld", C, nil), Id, M))
    end.

%% True when region id has live field slots.
% -spec xct_fld_live_p(xai_cfg_map(), string()) -> boolean().
xct_fld_live_p(C, Id) ->
    M = maps:get(Id, maps:get("fld", C, nil), nil),
    ((not (M =:= nil orelse M =:= [])) andalso (not is_list(M))).

%% Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change.
% -spec xct_fld_kill(xai_cfg_map(), string()) -> xai_cfg_map().
xct_fld_kill(C, Id) ->
    case al_truthy(xct_fld_live_p(C, Id)) of
        true -> al_put(al_put(C, "fld", al_put(maps:get("fld", C, nil), Id, "x")), "sver", al_wrap((al_map_get_or(C, "sver", 0) + 1)));
        false -> C
    end.

%% Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
%% meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
% -spec xct_fld_put(xai_cfg_map(), string(), integer(), any()) -> xai_cfg_map().
xct_fld_put(C, Id, Off, V) ->
    case (not al_truthy(xct_fld_live_p(C, Id))) of
        true -> C;
        false -> case (not al_null(xct_so(V))) of
            true -> xct_fld_kill(C, Id);
            false -> M = maps:get(Id, maps:get("fld", C, nil), nil),
            Old = maps:get(Off, M, nil),
            Nv = xct_join(Old, V),
            case ((not (Old =:= nil orelse Old =:= [])) andalso al_truthy(xct_same_p(Old, Nv))) of
                true -> C;
                false -> al_put(al_put(C, "fld", al_put(maps:get("fld", C, nil), Id, al_put(M, Off, Nv))), "sver", al_wrap((al_map_get_or(C, "sver", 0) + 1)))
            end
        end
    end.

%% Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
%% of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
%% drops the slots of every region it may reach.
% -spec xct_heap_store(xai_cfg_map(), xai_str_list(), any(), integer(), any(), any(), any()) -> xai_cfg_map().
xct_heap_store(C, Ids, Objrel, W, V, S, Fx) ->
    case (al_truthy(xct_fld_word_p(Objrel, W)) andalso
        (not al_truthy(xav_list_any_p(fun(Id) -> (Id =:= "unk") end, Ids)))) of
        true ->
            xav_list_fold(
                fun(Acc, Id_1) -> xct_fld_put(Acc, Id_1, Objrel, V) end,
                xct_rg_join_loop(C, Ids, Objrel, S, Fx),
                Ids
            );
        false -> xct_rg_write_loop(C, Ids, Objrel, S, Fx)
    end.

%% Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
%% tracked and holds that slot, else nil (the caller uses the region-wide bits).
% -spec xct_fld_load(xai_cfg_map(), xai_str_list(), any(), integer()) -> any().
xct_fld_load(C, Ids, Objrel, W) ->
    case (al_truthy(xct_fld_word_p(Objrel, W)) andalso
        al_truthy(xav_list_all_p(
            fun(Id) -> case al_truthy(xct_fld_live_p(C, Id)) of
                    true ->
                        maps:is_key(Objrel, maps:get(Id, maps:get("fld", C, nil), nil));
                    false -> nil
                end end,
            Ids
        ))) of
        true ->
            xav_list_fold(
                fun(Acc, Id_1) -> xct_join(Acc, maps:get(Objrel, maps:get(Id_1, maps:get("fld", C, nil), nil), nil)) end,
                nil,
                Ids
            );
        false -> nil
    end.

%% True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
%% no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
%% extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
%% a raw address it may carry travels with it through the "gs" map).
%% The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
%% xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
% -spec xct_tc_fix_slot_p(integer(), any()) -> boolean().
xct_tc_fix_slot_p(Off, V) ->
    case al_truthy(xct_tc_val_slot_p(Off)) of true -> xct_fixnum_p(V); false -> nil end.

%% True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments).
% -spec xct_tc_val_slot_p(integer()) -> boolean().
xct_tc_val_slot_p(Off) ->
    (((Off band 7) =:= 0) andalso
        (((Off >= 232) andalso (Off < 264)) orelse ((Off >= 512) andalso (Off < 8704)))).

%% True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
%% belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
% -spec xct_tc_in_block_p(integer(), integer()) -> boolean().
xct_tc_in_block_p(Off, W) ->
    ((Off >= 0) andalso (al_wrap((Off + W)) =< 131072)).

%% Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
%% secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
%% address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
%% and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
%% A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
%% the plain-data words it may also reach the TCB (xca-tc-p).
% -spec xct_tc_init_av(integer()) -> any().
xct_tc_init_av(Off) ->
    xct_mk(
        nil,
        0,
        0,
        nil,
        nil,
        case al_truthy(xav_tc_clean_p(Off, 8)) of
            true -> xct_unk_rs();
            false -> al_put(xct_unk_rs(), "tcb", true)
        end,
        nil
    ).

%% Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
%% wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
%% the result joins that content too. A value slot no analyzed code has written (and the entry function did not
%% receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
%% the rounds converge, and records a violation: in the final round the map holds every store of the converged
%% analysis, so such a read is a genuinely unwritten slot (fail closed).
% -spec xct_tc_load(xai_cfg_map(), integer(), string()) -> any().
xct_tc_load(C, Off, Where) ->
    V = maps:get(Off, maps:get("gs", C, nil), nil),
    case (not (V =:= nil orelse V =:= [])) of
        true -> {values, C, xct_join(V, xct_tc_init_av(Off))};
        false -> case al_truthy(xct_tc_val_slot_p(Off)) of
            true -> {values, xct_viol(
    C,
    (Where ++ ": read of thread-context value slot " ++ al_str(Off) ++ " that no analyzed code writes (fail closed)")
), xct_mk(nil, 7, 0, nil, true, nil, nil)};
            false -> {values, C, xct_tc_init_av(Off)}
        end
    end.

%% Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
%% unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
% -spec xct_tc_load_span_loop(xai_cfg_map(), list(), string(), any(), any()) -> any().
xct_tc_load_span_loop(C, Slots, Where, S, Rs) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> {values, C, S, Rs};
        false ->
            {values, C1, V} = xct_tc_load(C, al_car(Slots), Where),
            xct_tc_load_span_loop(
                C1,
                al_cdr(Slots),
                Where,
                case S of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        (not al_null(xct_s(V)))
                end,
                xct_rs_union(Rs, xct_mem_rs(V))
            )
    end.

%% Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
%% joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
%% slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
%% (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
% -spec xct_tc_load_span(xai_cfg_map(), integer(), integer(), string()) -> any().
xct_tc_load_span(C, Off, W, Where) ->
    {values, C1, S, Rs} = xct_tc_load_span_loop(C, xcb_span(Off, W), Where, nil, nil),
    {values, C1, xct_mk(S, 0, 0, nil, (W =< 4), xct_span_rs(Rs, Off), nil)}.

%% True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
%% interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
%% The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
% -spec xct_const_cell_p(any()) -> boolean().
xct_const_cell_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_str_starts_with_p(Lbl, "xq_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "xsym_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "xbig_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    (Lbl =:= "rt_val_empty_str")
                            end
                    end
            end;
        false -> nil
    end.

%% Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
%% pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
%% may hold a pointer anywhere: unattributed).
% -spec xct_cell_load_av(xai_cfg_map(), any()) -> any().
xct_cell_load_av(C, Lbl) ->
    {values, S, Fx} = xct_rg_read_loop(C, [("g:" ++ al_str(Lbl))], nil, nil, true),
    case ((S =:= nil orelse S =:= []) andalso al_truthy(xct_const_cell_p(Lbl))) of
        true ->
            case (Lbl =:= "rt_val_empty_str") of
                true -> xct_with_ln(xct_ptr_av("cstr", "str"), al_put(#{}, 0, true));
                false -> xct_ptr_av("const", "obj")
            end;
        false -> xct_mk(S, 0, 0, nil, Fx, xct_unk_rs(), nil)
    end.

%% True when the value or anything it may point to is secret (fail closed for unattributed pointers).
% -spec xct_reach_secret_p(xai_cfg_map(), any()) -> boolean().
xct_reach_secret_p(C, V) ->
    case (V =:= nil orelse V =:= []) of
        true -> nil;
        false -> case al_truthy(xct_s(V)) of
            true -> true;
            false -> case al_null(xct_rs(V)) of
                true -> nil;
                false -> xav_list_any_p(
                    fun(Id) -> R = xct_rg_get(C, Id),
                        ((not al_null(al_at(R, 0))) orelse (not al_null(al_at(R, 1)))) end,
                    maps:keys(xct_rs(V))
                )
            end
        end
    end.

%% Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise.
% -spec xct_kind_tag(string()) -> integer().
xct_kind_tag(Kind) ->
    case (Kind =:= "str") of
        true -> 2;
        false -> case ((Kind =:= "i64vec") orelse (Kind =:= "sbuf")) of
            true -> 5;
            false -> -1
        end
    end.

%% Public pointer to region id with the tag implied by kind.
% -spec xct_ptr_av(string(), string()) -> any().
xct_ptr_av(Id, Kind) ->
    Tg = xct_kind_tag(Kind),
    case (Tg < 0) of
        true ->
            xct_with_po(
                xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Id, true), nil),
                case (Kind =:= "obj") of
                    true -> nil;
                    false -> 0
                end
            );
        false -> xct_with_po(xct_mk(nil, (Tg bxor 7), Tg, nil, nil, al_put(#{}, Id, true), nil), Tg)
    end.

%% The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
%% allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
%% Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
xct_hp_av() ->
    xct_ptr_av("hp", "obj").

%% The pinned heap pointer at a function entry: fresh (no copy of its value is live yet).
xct_hp_entry_av() ->
    xct_with_po(xct_hp_av(), 0).

%% Register the "hp" region as initially public (an unknown region would read as fully secret).
% -spec xct_hp_init(xai_cfg_map()) -> xai_cfg_map().
xct_hp_init(C) ->
    xct_rg_put(C, "hp", nil, nil, true, "obj").

%% True when v is exactly the public pinned heap pointer (region set {"hp"}).
% -spec xct_hp_reg_p(any()) -> boolean().
xct_hp_reg_p(V) ->
    ((not al_truthy(xct_s(V))) andalso
        (not al_null(xct_rs(V))) andalso
        maps:is_key("hp", xct_rs(V)) andalso
        (al_len(maps:keys(xct_rs(V))) =:= 1)).

%% True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches.
% -spec xct_hp_fresh_p(any()) -> boolean().
xct_hp_fresh_p(V) ->
    case al_truthy(xct_hp_reg_p(V)) of true -> (xct_po(V) =:= 0); false -> nil end.

%% Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
%% pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
%% "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
%% take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
% -spec xct_hp_copy(xai_cfg_map(), integer()) -> any().
xct_hp_copy(C, Idx) ->
    Site = ("hp@" ++ maps:get("fn", C, nil) ++ "@" ++ al_str(Idx)),
    {values, xct_fld_init(xct_rg_put(C, Site, nil, nil, true, "obj"), Site, #{}), xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Site, true), nil), 0)}.

%% Public tagged fixnum result with taint s (low 3 bits known zero).
xct_fixnum_av(S) ->
    xct_mk(S, 7, 0, nil, nil, nil, nil).

%% Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
%% `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
% local
% -spec xct_rt_err_r_alias_p(string()) -> boolean().
xct_rt_err_r_alias_p(Name) ->
    case (al_len(Name) >= 13) of
        true ->
            case (al_len(Name) =< 14) of
                true ->
                    case al_truthy(string_eq_at(Name, 0, "rt_err_i64_r")) of
                        true ->
                            ((Name =:= "rt_err_i64_r0") orelse
                                (Name =:= "rt_err_i64_r1") orelse
                                (Name =:= "rt_err_i64_r2") orelse
                                (Name =:= "rt_err_i64_r3") orelse
                                (Name =:= "rt_err_i64_r4") orelse
                                (Name =:= "rt_err_i64_r5") orelse
                                (Name =:= "rt_err_i64_r6") orelse
                                (Name =:= "rt_err_i64_r7") orelse
                                (Name =:= "rt_err_i64_r8") orelse
                                (Name =:= "rt_err_i64_r9") orelse
                                (Name =:= "rt_err_i64_r10") orelse
                                (Name =:= "rt_err_i64_r11") orelse
                                (Name =:= "rt_err_i64_r12") orelse
                                (Name =:= "rt_err_i64_r13") orelse
                                (Name =:= "rt_err_i64_r14") orelse
                                (Name =:= "rt_err_i64_r15"));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
%% and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
% local
% -spec xct_rt_err_abort_p(string()) -> boolean().
xct_rt_err_abort_p(Name) ->
    case (al_len(Name) >= 9) of
        true ->
            case al_truthy(string_eq_at(Name, 0, "rt_err_")) of
                true ->
                    case (Name =:= "rt_err_pair") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Name =:= "rt_err_pair_val") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Name =:= "rt_err_not_num") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (Name =:= "rt_err_not_num_val") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (Name =:= "rt_err_not_str") of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case (Name =:= "rt_err_not_str_val") of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    case (Name =:= "rt_err_not_vec") of
                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                        _ ->
                                                                            case (Name =:= "rt_err_str_big") of
                                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                _ ->
                                                                                    case (Name =:= "rt_err_str_big_val") of
                                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                        _ ->
                                                                                            case (Name =:= "rt_err_arity") of
                                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                                _ ->
                                                                                                    case (Name =:= "rt_err_arity_clo") of
                                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                        _ ->
                                                                                                            case (Name =:= "rt_err_notfn") of
                                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                                _ ->
                                                                                                                    case (Name =:= "rt_err_user") of
                                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                                        _ ->
                                                                                                                            case (Name =:= "rt_err_type") of
                                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                                _ ->
                                                                                                                                    case (Name =:= "rt_err_type_val") of
                                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                                        _ ->
                                                                                                                                            case (Name =:= "rt_err_i64raw_ovf") of
                                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                                _ ->
                                                                                                                                                    case (Name =:= "rt_err_i64_val") of
                                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Name =:= "rt_err_catch_depth") of
                                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Name =:= "rt_err_expects") of
                                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Name =:= "rt_err_len_type") of
                                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Name =:= "rt_err_not_map") of
                                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Name =:= "rt_err_not_slice") of
                                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Name =:= "rt_err_depth") of
                                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Name =:= "rt_err_i32_rng") of
                                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Name =:= "rt_err_u8_rng") of
                                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Name =:= "rt_err_vsz") of
                                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Name =:= "rt_err_not_f64") of
                                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Name =:= "rt_err_not_i64v") of
                                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Name =:= "rt_err_not_f64v") of
                                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Name =:= "rt_err_not_f32v") of
                                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Name =:= "rt_err_not_i32v") of
                                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Name =:= "rt_err_not_u8v") of
                                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Name =:= "rt_err_f32add_len") of
                                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Name =:= "rt_err_i32add_len") of
                                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Name =:= "rt_err_nul") of
                                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Name =:= "rt_err_io") of
                                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Name =:= "rt_err_f64_int") of
                                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Name =:= "rt_err_arena_depth") of
                                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    xct_rt_err_r_alias_p(Name)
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
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
%% excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
% -spec xct_rt_abort_p(string()) -> boolean().
xct_rt_abort_p(Name) ->
    case (al_len(Name) >= 9) of
        true ->
            case al_truthy(string_eq_at(Name, 0, "rt_")) of
                true ->
                    case (Name =:= "rt_prim_oob") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Name =:= "rt_prim_oob_val") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (Name =:= "rt_div_zero") of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            case (Name =:= "rt_b_error") of
                                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                                _ ->
                                                    case (Name =:= "rt_sb_stack_err") of
                                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                        _ ->
                                                            case (Name =:= "rt_sb_cap_err") of
                                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                                _ ->
                                                                    case (Name =:= "rt_sandbox_fuel_err") of
                                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                        _ ->
                                                                            case (Name =:= "rt_sandbox_stack_err") of
                                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                                _ ->
                                                                                    case (Name =:= "rt_sandbox_mem_err") of
                                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                        _ ->
                                                                                            case (Name =:= "rt_gc_oom") of
                                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                                _ ->
                                                                                                    case (Name =:= "rt_fatal_str") of
                                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                        _ ->
                                                                                                            case (Name =:= "rt_fatal_str_plain") of
                                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                                _ ->
                                                                                                                    case (Name =:= "rt_bad_ret") of
                                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                                        _ ->
                                                                                                                            case (Name =:= "rt_bytes_notstr") of
                                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                                _ ->
                                                                                                                                    xct_rt_err_abort_p(Name)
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Summary class of a runtime helper, or nil when it has no audited constant-time summary.
% -spec xct_rt_kind(string()) -> any().
xct_rt_kind(Name) ->
    case ((Name =:= "rt_b_len") orelse
        (Name =:= "rt_b_length") orelse
        (Name =:= "rt_b_string_length") orelse
        (Name =:= "rt_b_vec_len") orelse
        (Name =:= "rt_b_i64_vec_len")) of
        true -> "len";
        false -> case ((Name =:= "rt_b_at") orelse (Name =:= "rt_b_i64_vec_ref")) of
            true -> "at";
            false -> case ((Name =:= "rt_b_bytes_u32_at") orelse
                (Name =:= "rt_b_bytes_u16_at") orelse
                (Name =:= "rt_b_bytes_u56_at") orelse
                (Name =:= "rt_b_bytes_u16be_at") orelse
                (Name =:= "rt_b_bytes_u32be_at") orelse
                (Name =:= "rt_b_char_code_at")) of
                true -> "bytes";
                false -> case ((Name =:= "rt_b_put") orelse
                    (Name =:= "rt_fbip_i64_vec_set") orelse
                    (Name =:= "rt_b_i64_vec_set")) of
                    true -> "vset";
                    false -> case (Name =:= "rt_b_i64_vec_make") of
                        true -> "vmake";
                        false -> case (Name =:= "rt_b_i64_vec_from_list") of
                            true -> "vlist";
                            false -> case ((Name =:= "rt_b_i64_vec_ntt") orelse (Name =:= "rt_fbip_i64_vec_ntt")) of
                                true -> "vntt";
                                false -> case ((Name =:= "rt_b_i64_vec_pqmul") orelse (Name =:= "rt_fbip_i64_vec_pqmul")) of
                                    true -> "vpqmul";
                                    false -> case ((Name =:= "rt_b_i64_vec_ecc") orelse (Name =:= "rt_fbip_i64_vec_ecc")) of
                                        true -> "vecc";
                                        false -> case ((Name =:= "rt_b_bytes_keccak_f1600") orelse
                                            (Name =:= "rt_b_bytes_keccak_absorb") orelse
                                            (Name =:= "rt_b_bytes_keccak_sponge") orelse
                                            (Name =:= "rt_b_bytes_sha512") orelse
                                            (Name =:= "rt_b_bytes_sha384") orelse
                                            (Name =:= "rt_b_bytes_sha1") orelse
                                            (Name =:= "rt_b_bytes_hmac_sha256_init") orelse
                                            (Name =:= "rt_b_sha256") orelse
                                            (Name =:= "rt_b_bytes_sha256_midstate") orelse
                                            (Name =:= "rt_b_bytes_keccak_f1600_4x") orelse
                                            (Name =:= "rt_b_bytes_keccak_xof4x")) of
                                            true -> "keccak";
                                            false -> case ((Name =:= "rt_b_hmac_sha256") orelse
                                                (Name =:= "rt_b_bytes_hmac_sha1") orelse
                                                (Name =:= "rt_b_bytes_hmac_sha256_mac")) of
                                                true -> "hmac";
                                                false -> case (Name =:= "rt_b_bytes_sha256_from_midstate") of
                                                    true -> "sha256-mid";
                                                    false -> case ((Name =:= "rt_b_bytes_blake2b") orelse (Name =:= "rt_b_bytes_blake2b_param")) of
                                                        true -> "blake2b";
                                                        false -> case ((Name =:= "rt_b_bytes_aes128_ecb_block") orelse
                                                            (Name =:= "rt_b_bytes_aes256_ecb_block") orelse
                                                            (Name =:= "rt_b_bytes_aes128_ecb_decrypt_block") orelse
                                                            (Name =:= "rt_b_bytes_aes256_ecb_decrypt_block")) of
                                                            true -> "aead-ecb";
                                                            false -> case (Name =:= "rt_b_bytes_aes128_cbc_mac") of
                                                                true -> "aead-cbcmac";
                                                                false -> case (Name =:= "rt_b_bytes_aes128_ctr32be") of
                                                                    true -> "aead-ctr";
                                                                    false -> case ((Name =:= "rt_b_bytes_aes128_gcm_seal") orelse
                                                                        (Name =:= "rt_b_bytes_aes256_gcm_seal") orelse
                                                                        (Name =:= "rt_b_bytes_aes128_gcm_seal_iv") orelse
                                                                        (Name =:= "rt_b_bytes_aes256_gcm_seal_iv") orelse
                                                                        (Name =:= "rt_b_bytes_chacha20_poly1305_seal") orelse
                                                                        (Name =:= "rt_b_bytes_aes256_gcm_siv_seal")) of
                                                                        true -> "aead-seal";
                                                                        false -> case ((Name =:= "rt_b_bytes_aes128_gcm_open") orelse
                                                                            (Name =:= "rt_b_bytes_aes256_gcm_open") orelse
                                                                            (Name =:= "rt_b_bytes_aes128_gcm_open_iv") orelse
                                                                            (Name =:= "rt_b_bytes_aes256_gcm_open_iv") orelse
                                                                            (Name =:= "rt_b_bytes_chacha20_poly1305_open") orelse
                                                                            (Name =:= "rt_b_bytes_aes256_gcm_siv_open")) of
                                                                            true -> "aead-open";
                                                                            false -> case ((Name =:= "rt_b_secret_slot_aead_seal_into") orelse
                                                                                (Name =:= "rt_fbip_secret_slot_aead_seal_into")) of
                                                                                true -> "sslot-seal-into";
                                                                                false -> case ((Name =:= "rt_b_secret_slot_aead_open_into") orelse
                                                                                    (Name =:= "rt_fbip_secret_slot_aead_open_into")) of
                                                                                    true -> "sslot-open-into";
                                                                                    false -> case ((Name =:= "rt_b_secret_slot_quic_1rtt_seal_into") orelse
                                                                                        (Name =:= "rt_fbip_secret_slot_quic_1rtt_seal_into")) of
                                                                                        true -> "sslot-quic-seal";
                                                                                        false -> case ((Name =:= "rt_b_secret_slot_quic_1rtt_open_into") orelse
                                                                                            (Name =:= "rt_fbip_secret_slot_quic_1rtt_open_into")) of
                                                                                            true -> "sslot-quic-open";
                                                                                            false -> case (Name =:= "rt_b_secret_slot_tls13_seal") of
                                                                                                true -> "sslot-tls13-seal";
                                                                                                false -> case (Name =:= "rt_b_secret_slot_tls13_open") of
                                                                                                    true -> "sslot-tls13-open";
                                                                                                    false -> case ((Name =:= "rt_b_i32_vec_argon2_fill_block") orelse
                                                                                                        (Name =:= "rt_fbip_i32_vec_argon2_fill_block")) of
                                                                                                        true -> "argon2-fill";
                                                                                                        false -> case (Name =:= "rt_b_bytes_modexp_ct") of
                                                                                                            true -> "modexp";
                                                                                                            false -> case (Name =:= "rt_b_strbuf_new") of
                                                                                                                true -> "sbnew";
                                                                                                                false -> case (Name =:= "rt_alloc") of
                                                                                                                    true -> "alloc";
                                                                                                                    false -> case ((Name =:= "rt_fbip_strbuf_push_u56") orelse
                                                                                                                        (Name =:= "rt_fbip_strbuf_push_u32") orelse
                                                                                                                        (Name =:= "rt_fbip_strbuf_push_u16") orelse
                                                                                                                        (Name =:= "rt_fbip_strbuf_push_byte")) of
                                                                                                                        true -> "sbpush";
                                                                                                                        false -> case ((Name =:= "rt_b_strbuf_push_str") orelse (Name =:= "rt_fbip_strbuf_push_str")) of
                                                                                                                            true -> "sbpush-str";
                                                                                                                            false -> case ((Name =:= "rt_b_strbuf_push_slice") orelse (Name =:= "rt_fbip_strbuf_push_slice")) of
                                                                                                                                true -> "sbpush-slice";
                                                                                                                                false -> case ((Name =:= "rt_b_strbuf_to_str") orelse (Name =:= "rt_fbip_strbuf_to_str")) of
                                                                                                                                    true -> "sbstr";
                                                                                                                                    false -> case ((Name =:= "rt_str_append2") orelse (Name =:= "rt_b_substring")) of
                                                                                                                                        true -> "strcopy";
                                                                                                                                        false -> case (Name =:= "rt_b_bytes_patch_u32") of
                                                                                                                                            true -> "patch32";
                                                                                                                                            false -> case ((Name =:= "rt_w1d_vec_writable") orelse
                                                                                                                                                (Name =:= "rt_w1d_strbuf_writable") orelse
                                                                                                                                                (Name =:= "rt_w1d_in_nursery") orelse
                                                                                                                                                (Name =:= "rt_w1d_hash_seed")) of
                                                                                                                                                true -> "meta0";
                                                                                                                                                false -> case (Name =:= "rt_b_fxmulhi") of
                                                                                                                                                    true -> "mulhi";
                                                                                                                                                    false -> case (Name =:= "rt_val_to_raw_i64") of
                                                                                                                                                        true -> "unbox";
                                                                                                                                                        false -> case (Name =:= "rt_i64_to_val") of
                                                                                                                                                            true -> "box";
                                                                                                                                                            false -> case (Name =:= "rt_aead_hw_probe") of
                                                                                                                                                                true -> "hw-probe";
                                                                                                                                                                false -> case ((Name =:= "rt_aead_aes128_gcm_hw") orelse (Name =:= "rt_aead_aes256_gcm_hw")) of
                                                                                                                                                                    true -> "zc-gcm-hw";
                                                                                                                                                                    false -> case ((Name =:= "rt_aead_chacha20_avx2") orelse (Name =:= "rt_aead_chacha20_avx512")) of
                                                                                                                                                                        true -> "zc-cc-hw";
                                                                                                                                                                        false -> case (Name =:= "rt_sha256_blocks_shani") of
                                                                                                                                                                            true -> "zc-shani";
                                                                                                                                                                            false -> case ((Name =:= "rt_ffi_zc_sha256") orelse (Name =:= "rt_ffi_zc_hmac_sha256")) of
                                                                                                                                                                                true -> "zc-ffi-hash";
                                                                                                                                                                                false -> case ((Name =:= "rt_ffi_zc_aes128_gcm_seal") orelse
                                                                                                                                                                                    (Name =:= "rt_ffi_zc_aes128_gcm_open") orelse
                                                                                                                                                                                    (Name =:= "rt_ffi_zc_aes256_gcm_seal") orelse
                                                                                                                                                                                    (Name =:= "rt_ffi_zc_aes256_gcm_open") orelse
                                                                                                                                                                                    (Name =:= "rt_ffi_zc_chacha20_poly1305_seal") orelse
                                                                                                                                                                                    (Name =:= "rt_ffi_zc_chacha20_poly1305_open")) of
                                                                                                                                                                                    true -> "zc-ffi-aead";
                                                                                                                                                                                    false -> case al_truthy(xct_rt_abort_p(Name)) of
                                                                                                                                                                                        true -> "abort";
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

%% Argument n of a helper call (public when absent).
% -spec xct_arg(list(), integer()) -> any().
xct_arg(Args, N) ->
    V = al_nth(N, Args),
    case (V =:= nil orelse V =:= []) of
        true -> xct_pub();
        false -> V
    end.

%% Require a public argument for a helper, recording a violation otherwise.
% -spec xct_need_pub(xai_cfg_map(), any(), string(), string()) -> xai_cfg_map().
xct_need_pub(C, V, What, Where) ->
    case al_truthy(xct_s(V)) of
        true -> xct_viol(C, (Where ++ ": secret " ++ What));
        false -> C
    end.

%% Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched).
% -spec xct_need_fixnum(xai_cfg_map(), any(), string(), string()) -> xai_cfg_map().
xct_need_fixnum(C, V, Name, Where) ->
    case (al_truthy(xct_s(V)) andalso (not al_truthy(xct_fixnum_p(V)))) of
        true ->
            xct_viol(
                C,
                (Where ++ ": secret value of unproven type passed to " ++ Name ++ " (secret-dependent dispatch or boxing)")
            );
        false -> C
    end.

%% True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf).
% -spec xct_base_meta_p(xai_cfg_map(), any()) -> boolean().
xct_base_meta_p(C, V) ->
    case (not al_null(xct_rs(V))) of
        true ->
            xav_list_all_p(fun(Id) -> xct_meta_kind_p(al_at(xct_rg_get(C, Id), 3)) end, maps:keys(xct_rs(V)));
        false -> nil
    end.

%% True when every region v may point into is proven to be an i64-vec.
% -spec xct_base_i64vec_p(xai_cfg_map(), any()) -> boolean().
xct_base_i64vec_p(C, V) ->
    case (not al_null(xct_rs(V))) of
        true ->
            xav_list_all_p(fun(Id) -> (al_at(xct_rg_get(C, Id), 3) =:= "i64vec") end, maps:keys(xct_rs(V)));
        false -> nil
    end.

%% Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
%% when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
%% on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
%% compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
%% helpers that dispatch on the header word require a public header word.
% -spec xct_rt_read(xai_cfg_map(), string(), string(), list(), string()) -> any().
xct_rt_read(C, Kind, Name, Args, Where) ->
    V = xct_arg(Args, 0),
    I = xct_arg(Args, 1),
    C1 = xct_need_pub(C, V, ("object pointer passed to " ++ Name), Where),
    C2 = case (Kind =:= "len") of
        true -> C1;
        false -> xct_need_pub(C1, I, ("index passed to " ++ Name), Where)
    end,
    Ids = xct_base_ids(V),
    case (((Kind =:= "len") orelse (Kind =:= "at")) andalso (not al_truthy(xct_base_meta_p(C2, V)))) of
        true ->
            case al_truthy(xct_reach_secret_p(C2, V)) of
                true ->
                    {values, xct_viol(
    C2,
    (Where ++ ": " ++ Name ++ " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)")
), xct_top()};
                false ->
                    {values, C2, case (Kind =:= "len") of
    true -> xct_with_nn(xct_mk(nil, 7, 0, nil, nil, nil, nil));
    false -> xct_mk(nil, 0, 0, nil, nil, xct_unk_rs(), nil)
end}
            end;
        false ->
            {values, S, Fx} = case (Kind =:= "len") of
                true -> xct_rg_read_meta(C2, Ids);
                false -> xct_rg_read_loop(C2, Ids, nil, nil, true)
            end,
            case (Kind =:= "len") of
                true -> HdrDisp = ((not (Name =:= "rt_b_string_length")) andalso
                    (not (((Name =:= "rt_b_len") orelse (Name =:= "rt_b_length")) andalso (xct_low3(V) =:= 2)))),
                {values, Hs, _Hf} = case al_truthy(HdrDisp) of
                    true -> xct_rg_read_hdr(C2, Ids);
                    false -> {values, nil, true}
                end,
                C3 = case al_truthy(Hs) of
                    true ->
                        xct_viol(
                            C2,
                            (Where ++ ": secret container header passed to " ++ Name ++ " (header-dependent dispatch)")
                        );
                    false -> C2
                end,
                {values, C3, xct_with_nn(xct_mk(S, 7, 0, nil, nil, nil, nil))};
                false -> case (Kind =:= "bytes") of
                    true -> C3_1 = case al_truthy(xct_rg_meta_sec_p(C2, Ids, nil)) of
                        true ->
                            xct_viol(
                                C2,
                                (Where ++ ": secret container length or metadata passed to " ++ Name ++ " (length-dependent bounds check or negative-index address)")
                            );
                        false -> C2
                    end,
                    {values, C3_1, xct_fixnum_av(S)};
                    false -> C3_2 = case al_truthy(xct_rg_meta_sec_p(C2, Ids, nil)) of
                        true ->
                            xct_viol(
                                C2,
                                (Where ++ ": secret container length or metadata passed to " ++ Name ++ " (header dispatch, length-dependent bounds check or negative-index address)")
                            );
                        false -> C2
                    end,
                    case (al_truthy(S) andalso (not al_truthy(Fx))) of
                        true ->
                            {values, xct_viol(
    C3_2,
    (Where ++ ": " ++ Name ++ " on secret content of unproven fixnum range (secret-dependent boxing)")
), xct_top()};
                        false ->
                            {values, C3_2, case al_truthy(Fx) of
    true -> xct_fixnum_av(S);
    false -> xct_mk(S, 0, 0, nil, nil, xct_unk_rs(), nil)
end}
                    end
                end
            end
    end.

%% Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
%% an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
% -spec xct_rt_unbox(xai_cfg_map(), any(), string(), string()) -> any().
xct_rt_unbox(C, V, Name, Where) ->
    {values, case al_truthy(xct_fixnum_p(V)) of
    true -> C;
    false ->
        xct_viol(
            C,
            (Where ++ ": value of unproven type passed to " ++ Name ++ " (BigInt path not modeled, fail closed)")
        )
end, xct_shr_k(V, 3, true), true}.

%% Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
%% outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
% -spec xct_rt_box(xai_cfg_map(), any(), string(), string()) -> any().
xct_rt_box(C, R, Name, Where) ->
    {values, case al_truthy(xct_fx(R)) of
    true -> C;
    false ->
        xct_viol(
            C,
            (Where ++ ": raw value of unproven fixnum range passed to " ++ Name ++ " (allocating path not modeled, fail closed)")
        )
end, xct_shl_k(R, 3), true}.

%% Apply the CT summary of a writing or allocating helper class to args; site names a fresh region.
% -spec xct_rt_write(xai_cfg_map(), string(), string(), list(), string(), string()) -> any().
xct_rt_write(C, Kind, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    case (Kind =:= "vset") of
        true -> C1 = xct_need_pub(
            xct_need_pub(C, A0, ("object pointer passed to " ++ Name), Where),
            A1,
            ("index passed to " ++ Name),
            Where
        ),
        Ids = xct_base_ids(A0),
        case ((Name =:= "rt_b_put") andalso (not al_truthy(xct_base_i64vec_p(C1, A0)))) of
            true ->
                C2 = case al_truthy(xct_store_taint(C1, A2)) of
                    true -> xct_viol(
                        C1,
                        (Where ++ ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)")
                    );
                    false -> case al_truthy(xct_reach_secret_p(C1, A0)) of
                        true -> xct_viol(
                            C1,
                            (Where ++ ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)")
                        );
                        false -> C1
                    end
                end,
                {values, xct_rg_write_loop(C2, Ids, nil, xct_store_taint(C2, A2), nil), A0};
            false ->
                C2_1 = xct_need_fixnum(C1, A2, Name, Where),
                C3 = case al_truthy(xct_rg_meta_sec_p(C2_1, Ids, nil)) of
                    true -> xct_viol(C2_1, (Where ++ ": secret vector length or metadata passed to " ++ Name));
                    false -> C2_1
                end,
                {values, xct_rg_write_loop(C3, Ids, 16, xct_store_taint(C3, A2), xct_fixnum_p(A2)), A0}
        end;
        false -> case (Kind =:= "vntt") of
            true -> xct_rt_ntt(C, Name, Args, Site, Where);
            false -> case (Kind =:= "vpqmul") of
                true -> xct_rt_pqmul(C, Name, Args, Site, Where);
                false -> case (Kind =:= "vecc") of
                    true -> xct_rt_ecc(C, Name, Args, Site, Where);
                    false -> case (Kind =:= "keccak") of
                        true -> xct_rt_keccak(C, Name, Args, Site, Where);
                        false -> case (Kind =:= "hmac") of
                            true -> xct_rt_hmac(C, Name, Args, Site, Where);
                            false -> case (Kind =:= "sha256-mid") of
                                true -> xct_rt_sha256_mid(C, Name, Args, Site, Where);
                                false -> case (Kind =:= "blake2b") of
                                    true -> xct_rt_blake2b(C, Name, Args, Site, Where);
                                    false -> case ((Kind =:= "aead-ecb") orelse
                                        (Kind =:= "aead-cbcmac") orelse
                                        (Kind =:= "aead-ctr") orelse
                                        (Kind =:= "aead-seal") orelse
                                        (Kind =:= "aead-open")) of
                                        true -> xct_rt_aead(C, Kind, Name, Args, Site, Where);
                                        false -> case ((Kind =:= "sslot-seal-into") orelse (Kind =:= "sslot-open-into")) of
                                            true -> xct_rt_sslot_aead_into(C, (Kind =:= "sslot-open-into"), Name, Args, Site, Where);
                                            false -> case ((Kind =:= "sslot-quic-seal") orelse (Kind =:= "sslot-quic-open")) of
                                                true -> xct_rt_sslot_quic(C, (Kind =:= "sslot-quic-open"), Name, Args, Site, Where);
                                                false -> case ((Kind =:= "sslot-tls13-seal") orelse (Kind =:= "sslot-tls13-open")) of
                                                    true -> xct_rt_sslot_tls13(C, (Kind =:= "sslot-tls13-open"), Name, Args, Site, Where);
                                                    false -> case (Kind =:= "argon2-fill") of
                                                        true -> xct_rt_argon2_fill(C, Name, Args, Site, Where);
                                                        false -> case (Kind =:= "modexp") of
                                                            true -> xct_rt_modexp(C, Name, Args, Site, Where);
                                                            false -> case (Kind =:= "strcopy") of
                                                                true -> xct_rt_strcopy(C, Name, Args, Site, Where);
                                                                false -> case (Kind =:= "patch32") of
                                                                    true -> C1_1 = xct_need_pub(
                                                                        xct_need_pub(C, A0, ("string pointer passed to " ++ Name), Where),
                                                                        A1,
                                                                        ("offset passed to " ++ Name),
                                                                        Where
                                                                    ),
                                                                    C2_2 = xct_need_fixnum(C1_1, A2, Name, Where),
                                                                    Ids_1 = xct_base_ids(A0),
                                                                    {values, Ms, Mfx} = xct_rg_read_meta(C2_2, Ids_1),
                                                                    {values, Cs, Cfx} = xct_rg_read_loop(C2_2, Ids_1, 16, nil, true),
                                                                    {values, xct_rg_put(
    case al_truthy(Ms) of
        true -> xct_viol(C2_2, (Where ++ ": secret string length passed to " ++ Name));
        false -> C2_2
    end,
    Site,
    nil,
    case Cs of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(A2) end,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), xct_ln(A0))};
                                                                    false -> case (Kind =:= "vmake") of
                                                                        true -> C1_2 = xct_need_fixnum(
                                                                            xct_need_pub(C, A0, ("allocation length passed to " ++ Name), Where),
                                                                            A1,
                                                                            Name,
                                                                            Where
                                                                        ),
                                                                        {values, xct_rg_put(C1_2, Site, nil, xct_s(A1), xct_fixnum_p(A1), "i64vec"), xct_ptr_av(Site, "i64vec")};
                                                                        false -> case (Kind =:= "sbnew") of
                                                                            true -> {values, xct_rg_put(xct_need_pub(C, A0, ("capacity passed to " ++ Name), Where), Site, nil, nil, nil, "sbuf"), xct_ptr_av(Site, "sbuf")};
                                                                            false -> case (Kind =:= "vlist") of
                                                                                true -> C0 = xct_need_pub(C, A0, ("list pointer passed to " ++ Name), Where),
                                                                                C1_3 = case al_truthy(xct_reach_secret_p(C0, A0)) of
                                                                                    true ->
                                                                                        xct_viol(
                                                                                            C0,
                                                                                            (Where ++ ": secret list content passed to " ++ Name ++ " (secret-dependent spine walk, allocation length and element tag dispatch)")
                                                                                        );
                                                                                    false -> C0
                                                                                end,
                                                                                {values, xct_rg_put(C1_3, Site, nil, nil, nil, "i64vec"), xct_ptr_av(Site, "i64vec")};
                                                                                false -> case (Kind =:= "alloc") of
                                                                                    true -> {values, xct_fld_init(
    xct_rg_put(
        xct_need_pub(C, A0, ("allocation length passed to " ++ Name), Where),
        Site,
        nil,
        nil,
        nil,
        "obj"
    ),
    Site,
    #{}
), xct_with_po(xct_ptr_av(Site, "obj"), 0)};
                                                                                    false -> case (Kind =:= "sbpush") of
                                                                                        true -> C1_4 = xct_need_fixnum(xct_need_pub(C, A0, ("buffer pointer passed to " ++ Name), Where), A1, Name, Where),
                                                                                        Ids_2 = xct_base_ids(A0),
                                                                                        C2_3 = case al_truthy(xct_rg_meta_sec_p(C1_4, Ids_2, true)) of
                                                                                            true -> xct_viol(C1_4, (Where ++ ": secret buffer metadata or length passed to " ++ Name));
                                                                                            false -> C1_4
                                                                                        end,
                                                                                        {values, xct_rg_write_loop(C2_3, Ids_2, 24, xct_s(A1), nil), A0};
                                                                                        false -> case ((Kind =:= "sbpush-str") orelse (Kind =:= "sbpush-slice")) of
                                                                                            true -> xct_rt_sbpush_span(C, (Kind =:= "sbpush-slice"), Name, Args, Site, Where);
                                                                                            false -> xct_rt_sbstr(C, Name, A0, Site, Where)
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

%% CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
%% source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
%% must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
%% data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
% -spec xct_rt_sbpush_span(xai_cfg_map(), boolean(), string(), list(), string(), string()) -> any().
xct_rt_sbpush_span(C, SliceP, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    C1 = xct_need_pub(
        xct_need_pub(C, A0, ("buffer pointer passed to " ++ Name), Where),
        A1,
        ("string pointer passed to " ++ Name),
        Where
    ),
    C2 = case al_truthy(SliceP) of
        true ->
            xct_need_pub(
                xct_need_pub(C1, xct_arg(Args, 2), ("start passed to " ++ Name), Where),
                xct_arg(Args, 3),
                ("end passed to " ++ Name),
                Where
            );
        false -> C1
    end,
    Ids = xct_base_ids(A0),
    Sids = xct_base_ids(A1),
    Fb = xav_str_starts_with_p(Name, "rt_fbip_"),
    {values, Bc, _Bfx} = xct_rg_read_loop(C2, Ids, 24, nil, true),
    {values, Sc, _Sfx} = xct_rg_read_loop(C2, Sids, 16, nil, true),
    C3 = case al_truthy(xct_rg_meta_sec_p(C2, Ids, true)) of
        true -> xct_viol(C2, (Where ++ ": secret buffer metadata or length passed to " ++ Name));
        false -> C2
    end,
    C4 = case al_truthy(xct_rg_meta_sec_p(C3, Sids, nil)) of
        true -> xct_viol(C3, (Where ++ ": secret string length or metadata passed to " ++ Name));
        false -> C3
    end,
    Taint = case Bc of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Sc end,
    C5 = case al_truthy(Fb) of
        true -> xct_rg_write_loop(C4, Ids, 24, Sc, nil);
        false -> C4
    end,
    C6 = xct_rg_put(C5, Site, nil, Taint, nil, "sbuf"),
    Sv = xct_ptr_av(Site, "sbuf"),
    {values, C6, case al_truthy(Fb) of
    true -> xct_with_rs(Sv, xct_rs_union(xct_rs(Sv), xct_mem_rs(A0)), nil);
    false -> Sv
end}.

%% CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
%% the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
%% consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
%% last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
%% (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
%% consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
% -spec xct_rt_sbstr(xai_cfg_map(), string(), any(), string(), string()) -> any().
xct_rt_sbstr(C, Name, A0, Site, Where) ->
    C1 = xct_need_pub(C, A0, ("buffer pointer passed to " ++ Name), Where),
    Ids = xct_base_ids(A0),
    Fb = (Name =:= "rt_fbip_strbuf_to_str"),
    {values, Cs, Cfx} = xct_rg_read_loop(C1, Ids, 24, nil, true),
    Ms = xct_rg_meta_sec_p(C1, Ids, true),
    C2 = case al_truthy(Ms) of
        true -> xct_viol(C1, (Where ++ ": secret buffer length passed to " ++ Name ++ " (length-dependent copy)"));
        false -> C1
    end,
    C3 = case al_truthy(Fb) of
        true -> xct_rg_write_loop(xct_rg_write_loop(C2, Ids, 8, Ms, true), Ids, 24, Cs, nil);
        false -> C2
    end,
    Sv = xct_ptr_av(Site, "str"),
    {values, xct_rg_put(C3, Site, Ms, Cs, nil, "str"), case al_truthy(Fb) of
    true -> xct_with_rs(Sv, xct_rs_union(xct_rs(Sv), xct_mem_rs(A0)), nil);
    false -> Sv
end}.

%% CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
%% the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
%% data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
%% or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
%% lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
% -spec xct_rt_strcopy(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_strcopy(C, Name, Args, Site, Where) ->
    CatP = (Name =:= "rt_str_append2"),
    Srcs = case al_truthy(CatP) of
        true -> [xct_arg(Args, 0), xct_arg(Args, 1)];
        false -> [xct_arg(Args, 0)]
    end,
    C1 = xav_list_fold(
        fun(Acc, V) -> xct_need_pub(Acc, V, ("string pointer passed to " ++ Name), Where) end,
        C,
        Srcs
    ),
    C2 = case al_truthy(CatP) of
        true -> C1;
        false ->
            xct_need_pub(
                xct_need_pub(C1, xct_arg(Args, 1), ("start passed to " ++ Name), Where),
                xct_arg(Args, 2),
                ("end passed to " ++ Name),
                Where
            )
    end,
    Ids = xav_list_fold(fun(Acc_1, V_1) -> (xct_base_ids(V_1) ++ Acc_1) end, nil, Srcs),
    Ln = case al_truthy(CatP) of
        true -> xct_ln_sums(xct_ln(xct_arg(Args, 0)), xct_ln(xct_arg(Args, 1)));
        false -> xct_sub_lens(xct_ln(xct_arg(Args, 0)), xct_arg(Args, 1), xct_arg(Args, 2))
    end,
    {values, Cs, Cfx} = xct_rg_read_loop(C2, Ids, 16, nil, true),
    Ms = xct_rg_meta_sec_p(C2, Ids, nil),
    Rs = xav_list_fold(
        fun(Acc_2, V_2) -> xct_rs_union(Acc_2, xct_mem_rs(V_2)) end,
        al_put(al_put(#{}, Site, true), "cstr", true),
        Srcs
    ),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret string length passed to " ++ Name));
        false -> C2
    end,
    C4 = case (al_truthy(Cs) andalso
        (not al_truthy(CatP)) andalso
        ((Ln =:= nil orelse Ln =:= []) orelse (al_len(Ln) =:= 0) orelse maps:is_key(1, Ln))) of
        true ->
            xct_viol(
                C3,
                (Where ++ ": secret string passed to " ++ Name ++ " with a possible 1-byte result" ++ " (interned by a secret-indexed rt_d_byte_strs lookup)")
            );
        false -> C3
    end,
    {values, xct_rg_put(C4, Site, nil, Cs, nil, "str"), xct_with_ln(xct_with_rs(xct_ptr_av(Site, "str"), Rs, nil), Ln)}.

%% Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown.
xct_ln_sums(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false ->
            xav_list_fold(
                fun(Acc, X) -> xct_ln_join(
                        Acc,
                        xav_list_fold(fun(M, Y) -> al_put(M, al_wrap((X + Y)), true) end, #{}, maps:keys(B))
                    ) end,
                #{},
                maps:keys(A)
            )
    end.

%% Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
%% both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
xct_sub_lens(Ln, A1, A2) ->
    case ((Ln =:= nil orelse Ln =:= []) orelse
        (not al_truthy(xct_known_p(A1))) orelse
        (not al_truthy(xct_known_p(A2))) orelse
        (not ((xct_ko(A1) band 7) =:= 0)) orelse
        (not ((xct_ko(A2) band 7) =:= 0))) of
        true -> nil;
        false ->
            S = (xct_ko(A1) bsr 3),
            E = (xct_ko(A2) bsr 3),
            xav_list_fold(
                fun(M, N) -> D = al_wrap((case (E < N) of
                    true -> E;
                    false -> N
                end - case (S < N) of
                    true -> S;
                    false -> N
                end)),
                    al_put(M, case (D > 0) of
                    true -> D;
                    false -> 0
                end, true) end,
                #{},
                maps:keys(Ln)
            )
    end.

%% CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
%% public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
%% input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
%% raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
% -spec xct_rt_ntt(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_ntt(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    C1 = xct_need_pub(
        xct_need_pub(C, A0, ("object pointer passed to " ++ Name), Where),
        xct_arg(Args, 1),
        ("mode passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(C1, xct_arg(Args, 2), ("offset passed to " ++ Name), Where),
        xct_arg(Args, 3),
        ("polynomial count passed to " ++ Name),
        Where
    ),
    {values, S, Fx} = xct_rg_read_loop(C2, xct_base_ids(A0), 16, nil, true),
    Ms = xct_rg_meta_sec_p(C2, xct_base_ids(A0), nil),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret vector length or metadata passed to " ++ Name));
        false -> C2
    end,
    case (Name =:= "rt_fbip_i64_vec_ntt") of
        true -> {values, xct_rg_write_loop(C3, xct_base_ids(A0), 16, S, Fx), A0};
        false -> {values, xct_rg_put(C3, Site, nil, S, Fx, "i64vec"), xct_ptr_av(Site, "i64vec")}
    end.

%% CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
%% term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
%% the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
%% both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
% -spec xct_rt_pqmul(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_pqmul(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    C1 = xct_need_pub(
        xct_need_pub(C, A0, ("object pointer passed to " ++ Name), Where),
        A1,
        ("operand pointer passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(C1, A2, ("operand pointer passed to " ++ Name), Where),
        xct_arg(Args, 3),
        ("spec passed to " ++ Name),
        Where
    ),
    {values, S, Fx} = xct_rg_read_loop(C2, xct_base_ids(A0), 16, nil, true),
    {values, So, Ofx} = xct_rg_read_loop(C2, (xct_base_ids(A1) ++ xct_base_ids(A2)), 16, nil, true),
    Ms = xct_rg_meta_sec_p(C2, (xct_base_ids(A0) ++ (xct_base_ids(A1) ++ xct_base_ids(A2))), nil),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret vector length or metadata passed to " ++ Name));
        false -> C2
    end,
    Taint = case S of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> So end,
    case (Name =:= "rt_fbip_i64_vec_pqmul") of
        true -> {values, xct_rg_write_loop(C3, xct_base_ids(A0), 16, Taint, Fx), A0};
        false -> {values, xct_rg_put(C3, Site, nil, Taint, Fx, "i64vec"), xct_ptr_av(Site, "i64vec")}
    end.

%% CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
%% string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
%% VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
%% fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
%% makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
% -spec xct_rt_ecc(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_ecc(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A3 = xct_arg(Args, 3),
    San = case al_truthy(xct_known_p(A3)) of
        true ->
            (not ((xct_ko(A3) band 32768) =:= 0));
        false -> nil
    end,
    C1 = xct_need_pub(
        xct_need_pub(C, A0, ("object pointer passed to " ++ Name), Where),
        A1,
        ("program pointer passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(C1, xct_arg(Args, 2), ("range passed to " ++ Name), Where),
        A3,
        ("range passed to " ++ Name),
        Where
    ),
    {values, Ms, Mfx} = xct_rg_read_loop(C2, (xct_base_ids(A0) ++ xct_base_ids(A1)), 8, nil, true),
    {values, Ps, Pfx} = xct_rg_read_loop(C2, xct_base_ids(A1), 16, nil, true),
    {values, S, Fx} = xct_rg_read_loop(C2, xct_base_ids(A0), 16, nil, true),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret vector or program length passed to " ++ Name));
        false -> C2
    end,
    C4 = case al_truthy(Ps) of
        true -> xct_viol(C3, (Where ++ ": secret program passed to " ++ Name));
        false -> C3
    end,
    case ((San =:= nil orelse San =:= []) andalso (Name =:= "rt_fbip_i64_vec_ecc")) of
        true -> {values, xct_rg_write_loop(C4, xct_base_ids(A0), 16, S, nil), A0};
        false -> {values, xct_rg_put(C4, Site, nil, S, San, "i64vec"), xct_ptr_av(Site, "i64vec")}
    end.

%% CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
%% and `bytes-keccak-xof4x`) and the SHA-2 builtins
%% (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
%% (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
%% independent control flow, so the message content taint joins into the content of the fresh result.
% -spec xct_rt_keccak(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_keccak(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    Na = case ((Name =:= "rt_b_bytes_keccak_f1600") orelse
        (Name =:= "rt_b_bytes_sha512") orelse
        (Name =:= "rt_b_sha256") orelse
        (Name =:= "rt_b_bytes_sha384") orelse
        (Name =:= "rt_b_bytes_sha1") orelse
        (Name =:= "rt_b_bytes_hmac_sha256_init") orelse
        (Name =:= "rt_b_bytes_sha256_midstate") orelse
        (Name =:= "rt_b_bytes_keccak_f1600_4x")) of
        true -> 1;
        false -> case (Name =:= "rt_b_bytes_keccak_absorb") of
            true -> 3;
            false -> 4
        end
    end,
    C1 = xct_need_pub(C, A0, ("string pointer passed to " ++ Name), Where),
    C2 = case (Na < 3) of
        true -> C1;
        false ->
            xct_need_pub(
                xct_need_pub(C1, xct_arg(Args, 1), ("rate passed to " ++ Name), Where),
                xct_arg(Args, 2),
                ("domain byte passed to " ++ Name),
                Where
            )
    end,
    C3 = case (Na < 4) of
        true -> C2;
        false -> xct_need_pub(C2, xct_arg(Args, 3), ("output length passed to " ++ Name), Where)
    end,
    {values, Ms, Mfx} = xct_rg_read_meta(C3, xct_base_ids(A0)),
    {values, Cs, Cfx} = xct_rg_read_loop(C3, xct_base_ids(A0), 16, nil, true),
    {values, xct_rg_put(
    case al_truthy(Ms) of
        true -> xct_viol(C3, (Where ++ ": secret message length passed to " ++ Name));
        false -> C3
    end,
    Site,
    nil,
    Cs,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), xct_hash_ln(Name, xct_arg(Args, 3)))}.

%% CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
%% be public (they select the key/state path and fix the block count and padding); the hash compression is
%% data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
% -spec xct_rt_hmac(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_hmac(C, Name, Args, Site, Where) ->
    K = xct_base_ids(xct_arg(Args, 0)),
    M = xct_base_ids(xct_arg(Args, 1)),
    C1 = xct_need_pub(
        xct_need_pub(C, xct_arg(Args, 0), ("key pointer passed to " ++ Name), Where),
        xct_arg(Args, 1),
        ("message pointer passed to " ++ Name),
        Where
    ),
    {values, Ks, Kfx} = xct_rg_read_meta(C1, K),
    {values, Ms, Mfx} = xct_rg_read_meta(C1, M),
    {values, Kc, Kcfx} = xct_rg_read_loop(C1, K, 16, nil, true),
    {values, Mc, Mcfx} = xct_rg_read_loop(C1, M, 16, nil, true),
    C2 = case al_truthy(Ks) of
        true -> xct_viol(C1, (Where ++ ": secret key length passed to " ++ Name));
        false -> C1
    end,
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret message length passed to " ++ Name));
        false -> C2
    end,
    Dlen = case (Name =:= "rt_b_bytes_hmac_sha1") of
        true -> 20;
        false -> 32
    end,
    {values, xct_rg_put(
    C3,
    Site,
    nil,
    case Kc of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Mc end,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), al_put(#{}, Dlen, true))}.

%% CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
%% public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
%% st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
%% so an unknown (nil) region on one operand never collapses into another operand's known public region.
% -spec xct_rt_sha256_mid(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_sha256_mid(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    A3 = xct_arg(Args, 3),
    A4 = xct_arg(Args, 4),
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("midstate pointer passed to " ++ Name), Where),
            A1,
            ("header pointer passed to " ++ Name),
            Where
        ),
        A2,
        ("message pointer passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(C1, A3, ("prefix length passed to " ++ Name), Where),
        A4,
        ("output length passed to " ++ Name),
        Where
    ),
    I0 = xct_base_ids(A0),
    I1 = xct_base_ids(A1),
    I2 = xct_base_ids(A2),
    Ln = case (al_truthy(xct_known_p(A4)) andalso
        ((xct_ko(A4) band 7) =:= 0) andalso
        ((xct_ko(A4) bsr 3) >= 1) andalso
        ((xct_ko(A4) bsr 3) =< 32)) of
        true -> al_put(#{}, (xct_ko(A4) bsr 3), true);
        false -> nil
    end,
    {values, Ms0, Mfx0} = xct_rg_read_meta(C2, I0),
    {values, Ms1, Mfx1} = xct_rg_read_meta(C2, I1),
    {values, Ms2, Mfx2} = xct_rg_read_meta(C2, I2),
    {values, Cs0, Cfx0} = xct_rg_read_loop(C2, I0, 16, nil, true),
    {values, Cs1, Cfx1} = xct_rg_read_loop(C2, I1, 16, nil, true),
    {values, Cs2, Cfx2} = xct_rg_read_loop(C2, I2, 16, nil, true),
    Ms = case Ms0 of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case Ms1 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> Ms2 end
    end,
    Cs = case Cs0 of
        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
        _ ->
            case Cs1 of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Cs2 end
    end,
    {values, xct_rg_put(
    case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret string length passed to " ++ Name));
        false -> C2
    end,
    Site,
    nil,
    Cs,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), Ln)}.

%% CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
%% (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
%% of data, key (and salt/personal for `-param`) join into the fresh digest string.
% -spec xct_rt_blake2b(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_blake2b(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    P5 = (Name =:= "rt_b_bytes_blake2b_param"),
    A3 = case al_truthy(P5) of
        true -> xct_arg(Args, 3);
        false -> nil
    end,
    A4 = case al_truthy(P5) of
        true -> xct_arg(Args, 4);
        false -> nil
    end,
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("data pointer passed to " ++ Name), Where),
            A1,
            ("output length passed to " ++ Name),
            Where
        ),
        A2,
        ("key pointer passed to " ++ Name),
        Where
    ),
    C2 = case (not al_truthy(P5)) of
        true -> C1;
        false ->
            xct_need_pub(
                xct_need_pub(C1, A3, ("salt pointer passed to " ++ Name), Where),
                A4,
                ("personal pointer passed to " ++ Name),
                Where
            )
    end,
    Ids0 = xct_base_ids(A0),
    Ids2 = xct_base_ids(A2),
    Ids = case al_truthy(P5) of
        true -> (Ids0 ++ (Ids2 ++ (xct_base_ids(A3) ++ xct_base_ids(A4))));
        false -> (Ids0 ++ Ids2)
    end,
    Ln = case (al_truthy(xct_known_p(A1)) andalso
        ((xct_ko(A1) band 7) =:= 0) andalso
        ((xct_ko(A1) bsr 3) >= 1) andalso
        ((xct_ko(A1) bsr 3) =< 64)) of
        true -> al_put(#{}, (xct_ko(A1) bsr 3), true);
        false -> nil
    end,
    {values, Ms, Mfx} = xct_rg_read_meta(C2, Ids),
    {values, Cs, Cfx} = xct_rg_read_loop(C2, Ids, 16, nil, true),
    {values, xct_rg_put(
    case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret string length passed to " ++ Name));
        false -> C2
    end,
    Site,
    nil,
    Cs,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), Ln)}.

%% CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
%% `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
%% length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
%% content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
%% bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
% -spec xct_rt_aead(xai_cfg_map(), string(), string(), list(), string(), string()) -> any().
xct_rt_aead(C, Kind, Name, Args, Site, Where) ->
    Ecb = (Kind =:= "aead-ecb"),
    Cbc = (Kind =:= "aead-cbcmac"),
    Ctr = (Kind =:= "aead-ctr"),
    Opn = (Kind =:= "aead-open"),
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = case al_truthy(Ecb) of
        true -> nil;
        false -> xct_arg(Args, 2)
    end,
    A3 = case (al_truthy(Ecb) orelse al_truthy(Cbc) orelse al_truthy(Ctr)) of
        true -> nil;
        false -> xct_arg(Args, 3)
    end,
    C1 = xct_need_pub(
        xct_need_pub(C, A0, ("key pointer passed to " ++ Name), Where),
        A1,
        (case al_truthy(Ecb) of
            true -> "block";
            false -> "nonce/iv"
        end ++ " pointer passed to " ++ Name),
        Where
    ),
    C2 = case al_truthy(Ecb) of
        true -> C1;
        false -> case (al_truthy(Cbc) orelse al_truthy(Ctr)) of
            true -> xct_need_pub(C1, A2, ("data pointer passed to " ++ Name), Where);
            false -> xct_need_pub(
                xct_need_pub(C1, A2, ("aad pointer passed to " ++ Name), Where),
                A3,
                (case al_truthy(Opn) of
                    true -> "ciphertext";
                    false -> "plaintext"
                end ++ " pointer passed to " ++ Name),
                Where
            )
        end
    end,
    Ids0 = (xct_base_ids(A0) ++ xct_base_ids(A1)),
    Ids = case al_truthy(Ecb) of
        true -> Ids0;
        false -> case (al_truthy(Cbc) orelse al_truthy(Ctr)) of
            true -> (Ids0 ++ xct_base_ids(A2));
            false -> (Ids0 ++ (xct_base_ids(A2) ++ xct_base_ids(A3)))
        end
    end,
    Ln = case (al_truthy(Ecb) orelse al_truthy(Cbc)) of
        true -> al_put(#{}, 16, true);
        false -> case al_truthy(Ctr) of
            true -> xct_ln(A2);
            false -> case ((not al_truthy(Opn)) andalso (not al_null(xct_ln(A3)))) of
                true -> xav_list_fold(fun(M, N) -> al_put(M, al_wrap((N + 16)), true) end, #{}, maps:keys(xct_ln(A3)));
                false -> nil
            end
        end
    end,
    {values, Ms, Mfx} = xct_rg_read_meta(C2, Ids),
    {values, Cs, Cfx} = xct_rg_read_loop(C2, Ids, 16, nil, true),
    C3 = xct_rg_put(
        case al_truthy(Ms) of
            true -> xct_viol(C2, (Where ++ ": secret string length passed to " ++ Name));
            false -> C2
        end,
        Site,
        nil,
        Cs,
        nil,
        "str"
    ),
    Ret = case al_truthy(Opn) of
        true -> xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Site, true), nil), 2);
        false -> xct_with_ln(xct_ptr_av(Site, "str"), Ln)
    end,
    {values, C3, Ret}.

%% True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer).
% -spec xct_exact_nil_p(any()) -> boolean().
xct_exact_nil_p(V) ->
    case al_truthy(xct_known_p(V)) of
        true ->
            ((xct_ko(V) =:= 7) andalso al_null(xct_rs(V)));
        false -> nil
    end.

%% CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
%% content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
% -spec xct_rt_argon2_fill(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_argon2_fill(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    A3 = xct_arg(Args, 3),
    A4 = xct_arg(Args, 4),
    A5 = xct_arg(Args, 5),
    A6 = case (al_len(Args) < 7) of
        true -> xct_top();
        false -> xct_arg(Args, 6)
    end,
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("dst pointer passed to " ++ Name), Where),
            A1,
            ("dst offset passed to " ++ Name),
            Where
        ),
        A2,
        ("prev pointer passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(
                xct_need_pub(C1, A3, ("prev offset passed to " ++ Name), Where),
                A4,
                ("ref pointer passed to " ++ Name),
                Where
            ),
            A5,
            ("ref offset passed to " ++ Name),
            Where
        ),
        A6,
        ("xor flag passed to " ++ Name),
        Where
    ),
    Dids = xct_base_ids(A0),
    Pids = case al_truthy(xct_exact_nil_p(A2)) of
        true -> nil;
        false -> xct_base_ids(A2)
    end,
    Rids = case al_truthy(xct_exact_nil_p(A4)) of
        true -> nil;
        false -> xct_base_ids(A4)
    end,
    Ids = (Dids ++ (Pids ++ Rids)),
    Fb = xav_str_starts_with_p(Name, "rt_fbip_"),
    {values, S, Fx} = xct_rg_read_loop(C2, Ids, 16, nil, true),
    Ms = xct_rg_meta_sec_p(C2, Ids, nil),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret length or metadata passed to " ++ Name));
        false -> C2
    end,
    C4 = case al_truthy(Fb) of
        true -> xct_rg_write_loop(C3, Dids, 16, S, nil);
        false -> C3
    end,
    C5 = xct_rg_put(C4, Site, nil, S, nil, "i64vec"),
    Rs = case al_truthy(Fb) of
        true -> xct_rs_union(al_put(#{}, Site, true), xct_mem_rs(A0));
        false -> al_put(#{}, Site, true)
    end,
    {values, C5, xct_with_rs(xct_ptr_av(Site, "i64vec"), Rs, nil)}.

%% CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
%% alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
%% (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
% -spec xct_rt_sslot_aead_into(xai_cfg_map(), boolean(), string(), list(), string(), string()) -> any().
xct_rt_sslot_aead_into(C, Opn, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    A3 = xct_arg(Args, 3),
    A4 = xct_arg(Args, 4),
    A5 = xct_arg(Args, 5),
    A6 = case (al_len(Args) < 7) of
        true -> xct_top();
        false -> xct_arg(Args, 6)
    end,
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("dst pointer passed to " ++ Name), Where),
            A1,
            ("alg passed to " ++ Name),
            Where
        ),
        A2,
        ("secret-slot handle passed to " ++ Name),
        Where
    ),
    C2 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(
                xct_need_pub(C1, A3, ("nonce pointer passed to " ++ Name), Where),
                A4,
                ("aad pointer passed to " ++ Name),
                Where
            ),
            A5,
            ("src pointer passed to " ++ Name),
            Where
        ),
        A6,
        ("src-len passed to " ++ Name),
        Where
    ),
    Dids = xct_base_ids(A0),
    Ids = (Dids ++ (xct_base_ids(A3) ++ (xct_base_ids(A4) ++ xct_base_ids(A5)))),
    Fb = xav_str_starts_with_p(Name, "rt_fbip_"),
    Ms = xct_rg_meta_sec_p(C2, Ids, nil),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret length or metadata passed to " ++ Name));
        false -> C2
    end,
    C4 = case al_truthy(Fb) of
        true -> xct_rg_write_loop(C3, Dids, 16, true, nil);
        false -> C3
    end,
    C5 = xct_rg_put(C4, Site, nil, true, nil, "obj"),
    Rs = case al_truthy(Fb) of
        true -> xct_rs_union(al_put(#{}, Site, true), xct_mem_rs(A0));
        false -> al_put(#{}, Site, true)
    end,
    Ret = case al_truthy(Opn) of
        true -> xct_with_po(xct_mk(nil, 0, 0, nil, nil, Rs, nil), 5);
        false -> xct_with_rs(xct_ptr_av(Site, "obj"), Rs, nil)
    end,
    {values, C5, Ret}.

%% CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
%% suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
%% taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
% -spec xct_rt_sslot_quic(xai_cfg_map(), boolean(), string(), list(), string(), string()) -> any().
xct_rt_sslot_quic(C, Opn, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    A3 = xct_arg(Args, 3),
    A4 = xct_arg(Args, 4),
    A5 = xct_arg(Args, 5),
    A6 = case (al_len(Args) < 7) of
        true -> xct_top();
        false -> xct_arg(Args, 6)
    end,
    A7 = case al_truthy(Opn) of
        true -> xct_pub();
        false -> case (al_len(Args) < 8) of
            true -> xct_top();
            false -> xct_arg(Args, 7)
        end
    end,
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("dst pointer passed to " ++ Name), Where),
            A1,
            ("suite passed to " ++ Name),
            Where
        ),
        A2,
        ("secret-slot handle passed to " ++ Name),
        Where
    ),
    C2 = case al_truthy(Opn) of
        true ->
            xct_need_pub(
                xct_need_pub(
                    xct_need_pub(
                        xct_need_pub(C1, A3, ("largest-pn passed to " ++ Name), Where),
                        A4,
                        ("pn-off passed to " ++ Name),
                        Where
                    ),
                    A5,
                    ("pkt pointer passed to " ++ Name),
                    Where
                ),
                A6,
                ("pkt-len passed to " ++ Name),
                Where
            );
        false ->
            xct_need_pub(
                xct_need_pub(
                    xct_need_pub(
                        xct_need_pub(
                            xct_need_pub(C1, A3, ("pn passed to " ++ Name), Where),
                            A4,
                            ("pn-off passed to " ++ Name),
                            Where
                        ),
                        A5,
                        ("pn-len passed to " ++ Name),
                        Where
                    ),
                    A6,
                    ("pt pointer passed to " ++ Name),
                    Where
                ),
                A7,
                ("pt-len passed to " ++ Name),
                Where
            )
    end,
    Dids = xct_base_ids(A0),
    Sids = xct_base_ids(
        case al_truthy(Opn) of
            true -> A5;
            false -> A6
        end
    ),
    Ids = (Dids ++ Sids),
    Fb = xav_str_starts_with_p(Name, "rt_fbip_"),
    Ms = xct_rg_meta_sec_p(C2, Ids, nil),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret length or metadata passed to " ++ Name));
        false -> C2
    end,
    C4 = case al_truthy(Fb) of
        true -> xct_rg_write_loop(C3, Dids, 16, true, nil);
        false -> C3
    end,
    C5 = xct_rg_put(C4, Site, nil, true, nil, "i64vec"),
    Rs = case al_truthy(Fb) of
        true -> xct_rs_union(al_put(#{}, Site, true), xct_mem_rs(A0));
        false -> al_put(#{}, Site, true)
    end,
    Ret = case al_truthy(Opn) of
        true -> xct_with_po(xct_mk(nil, 0, 0, nil, nil, Rs, nil), 5);
        false -> xct_with_rs(xct_ptr_av(Site, "i64vec"), Rs, nil)
    end,
    {values, C5, Ret}.

%% CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
%% must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
% -spec xct_rt_sslot_tls13(xai_cfg_map(), boolean(), string(), list(), string(), string()) -> any().
xct_rt_sslot_tls13(C, Opn, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    A3 = xct_arg(Args, 3),
    StrA = case al_truthy(Opn) of
        true -> A3;
        false -> xct_arg(Args, 4)
    end,
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("suite passed to " ++ Name), Where),
            A1,
            ("secret-slot handle passed to " ++ Name),
            Where
        ),
        A2,
        ("seq passed to " ++ Name),
        Where
    ),
    C2 = case al_truthy(Opn) of
        true -> xct_need_pub(C1, A3, ("record pointer passed to " ++ Name), Where);
        false ->
            xct_need_pub(
                xct_need_pub(C1, A3, ("content-type passed to " ++ Name), Where),
                StrA,
                ("body pointer passed to " ++ Name),
                Where
            )
    end,
    Sids = xct_base_ids(StrA),
    {values, Ms, _Mfx} = xct_rg_read_meta(C2, Sids),
    C3 = case al_truthy(Ms) of
        true -> xct_viol(C2, (Where ++ ": secret length passed to " ++ Name));
        false -> C2
    end,
    Bsite = (Site ++ "_b"),
    C4 = case al_truthy(Opn) of
        true ->
            Cb = xct_rg_put(C3, Bsite, true, true, nil, "str"),
            Cp = xct_rg_put(Cb, Site, nil, true, nil, "obj"),
            Fm = al_put(al_put(#{}, 8, xct_mk(true, 0, 0, nil, true, nil, nil)), 16, xct_with_rs(xct_ptr_av(Bsite, "str"), al_put(#{}, Bsite, true), nil)),
            xct_fld_init(Cp, Site, Fm);
        false -> xct_rg_put(C3, Site, nil, true, nil, "str")
    end,
    Rs = al_put(#{}, Site, true),
    Ret = case al_truthy(Opn) of
        true -> xct_with_po(xct_mk(nil, 0, 0, nil, nil, Rs, nil), 1);
        false -> xct_with_rs(xct_ptr_av(Site, "str"), Rs, nil)
    end,
    {values, C4, Ret}.

%% CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
%% (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
%% linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
% -spec xct_rt_modexp(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_modexp(C, Name, Args, Site, Where) ->
    A0 = xct_arg(Args, 0),
    A1 = xct_arg(Args, 1),
    A2 = xct_arg(Args, 2),
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, A0, ("base pointer passed to " ++ Name), Where),
            A1,
            ("exponent pointer passed to " ++ Name),
            Where
        ),
        A2,
        ("modulus pointer passed to " ++ Name),
        Where
    ),
    Ids = (xct_base_ids(A0) ++ (xct_base_ids(A1) ++ xct_base_ids(A2))),
    {values, Ms, Mfx} = xct_rg_read_meta(C1, Ids),
    {values, Cs, Cfx} = xct_rg_read_loop(C1, Ids, 16, nil, true),
    {values, xct_rg_put(
    case al_truthy(Ms) of
        true -> xct_viol(C1, (Where ++ ": secret string length passed to " ++ Name));
        false -> C1
    end,
    Site,
    nil,
    Cs,
    nil,
    "str"
), xct_with_ln(xct_ptr_av(Site, "str"), xct_ln(A2))}.

%% Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil).
% -spec xct_hash_ln(string(), any()) -> any().
xct_hash_ln(Name, A3) ->
    case (Name =:= "rt_b_bytes_sha1") of
        true -> al_put(#{}, 20, true);
        false -> case (Name =:= "rt_b_bytes_hmac_sha256_init") of
            true -> al_put(#{}, 64, true);
            false -> case ((Name =:= "rt_b_sha256") orelse (Name =:= "rt_b_bytes_sha256_midstate")) of
                true -> al_put(#{}, 32, true);
                false -> case (Name =:= "rt_b_bytes_sha512") of
                    true -> al_put(#{}, 64, true);
                    false -> case (Name =:= "rt_b_bytes_sha384") of
                        true -> al_put(#{}, 48, true);
                        false -> case ((Name =:= "rt_b_bytes_keccak_sponge") andalso
                            al_truthy(xct_known_p(A3)) andalso
                            ((xct_ko(A3) band 7) =:= 0) andalso
                            (xct_ko(A3) > 0)) of
                            true -> al_put(#{}, (xct_ko(A3) bsr 3), true);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
%% Helpers without a summary fail closed when any input (or anything it points to) is secret.
% -spec xct_rt_apply(xai_cfg_map(), string(), list(), string(), string()) -> any().
xct_rt_apply(C, Name, Args, Site, Where) ->
    Kind = xct_rt_kind(Name),
    case (Kind =:= nil orelse Kind =:= []) of
        true -> {values, C, xct_top(), nil};
        false -> case (Kind =:= "abort") of
            true -> {values, C, nil, true};
            false -> case ((Kind =:= "len") orelse (Kind =:= "at") orelse (Kind =:= "bytes")) of
                true -> {values, C2, R} = xct_rt_read(C, Kind, Name, Args, Where),
                {values, C2, R, true};
                false -> case (Kind =:= "meta0") of
                    true -> {values, xct_need_pub(C, xct_arg(Args, 0), ("pointer passed to " ++ Name), Where), xct_mk(nil, 65534, 0, true, true, nil, nil), true};
                    false -> case (Kind =:= "mulhi") of
                        true -> {values, xct_need_fixnum(xct_need_fixnum(C, xct_arg(Args, 0), Name, Where), xct_arg(Args, 1), Name, Where), xct_fixnum_av(
    case xct_s(xct_arg(Args, 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xct_s(xct_arg(Args, 1))
    end
), true};
                        false -> case (Kind =:= "unbox") of
                            true -> xct_rt_unbox(C, xct_arg(Args, 0), Name, Where);
                            false -> case (Kind =:= "box") of
                                true -> xct_rt_box(C, xct_arg(Args, 0), Name, Where);
                                false -> case (Kind =:= "hw-probe") of
                                    true -> case (not al_truthy(maps:get("rt-mode", C, nil))) of
                                        true ->
                                            {values, xct_viol(
    C,
    (Where ++ ": privileged HW probe " ++ Name ++ " forbidden outside --ct-rt (fail closed)")
), xct_top(), nil};
                                        false -> {values, xct_need_pub(C, xct_arg(Args, 0), ("argument passed to " ++ Name), Where), xct_pub(), true}
                                    end;
                                    false -> case ((Kind =:= "zc-gcm-hw") orelse (Kind =:= "zc-cc-hw")) of
                                        true -> case (not al_truthy(maps:get("rt-mode", C, nil))) of
                                            true ->
                                                {values, xct_viol(
    C,
    (Where ++ ": privileged HW crypto leaf " ++ Name ++ " forbidden outside --ct-rt (fail closed)")
), xct_sec(), nil};
                                            false ->
                                                {values, C2_1, R_1} = xct_rt_zc_aead_hw(C, (Kind =:= "zc-gcm-hw"), Name, Args, Where),
                                                {values, C2_1, R_1, true}
                                        end;
                                        false -> case (Kind =:= "zc-shani") of
                                            true -> case (not al_truthy(maps:get("rt-mode", C, nil))) of
                                                true ->
                                                    {values, xct_viol(
    C,
    (Where ++ ": privileged HW crypto leaf " ++ Name ++ " forbidden outside --ct-rt (fail closed)")
), xct_sec(), nil};
                                                false ->
                                                    {values, C2_2, R_2} = xct_rt_zc_shani(C, Name, Args, Where),
                                                    {values, C2_2, R_2, true}
                                            end;
                                            false -> case ((Kind =:= "zc-ffi-hash") orelse (Kind =:= "zc-ffi-aead")) of
                                                true -> {values, C2_3, R_3} = xct_rt_zc_ffi(C, Name, Args, Where),
                                                {values, C2_3, R_3, true};
                                                false -> {values, C2_4, R_4} = xct_rt_write(C, Kind, Name, Args, Site, Where),
                                                {values, C2_4, R_4, true}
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

%% Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
%% suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
%% elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
%% "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
%% secret value and content, fail closed).
% -spec xct_parse_spec(string()) -> any().
xct_parse_spec(Spec) ->
    K = xct_last_colon(Spec, al_wrap((al_len(Spec) - 1))),
    case (K < 1) of
        true -> {values, nil, nil, nil, nil, ("invalid --ct-check spec (expected <fn>:<i,j,...>): " ++ Spec)};
        false ->
            R = xct_parse_idx_list(al_sub(Spec, al_wrap((K + 1)), al_len(Spec)), 0, 0, nil, nil, #{}),
            case (R =:= bad) of
                true -> {values, nil, nil, nil, nil, ("invalid secret parameter index list in --ct-check spec: " ++ Spec)};
                false -> {values, true, al_sub(Spec, 0, K), al_car(R), al_cdr(R), nil}
            end
    end.

%% Index of the last ':' in s at or before i, or -1.
% -spec xct_last_colon(string(), integer()) -> integer().
xct_last_colon(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 58) of
            true -> I;
            false -> xct_last_colon(S, al_wrap((I - 1)))
        end
    end.

%% Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer).
% -spec xct_suffix_kind(integer()) -> any().
xct_suffix_kind(B) ->
    case (B =:= 115) of
        true -> "str";
        false -> case (B =:= 118) of
            true -> "i64vec";
            false -> case (B =:= 110) of
                true -> "i64fix";
                false -> case (B =:= 120) of
                    true -> "fix";
                    false -> case (B =:= 112) of
                        true -> "rawbuf-s";
                        false -> case (B =:= 80) of
                            true -> "rawbuf-p";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
%% (indices . overrides) or 'bad.
% -spec xct_parse_idx_list(string(), integer(), integer(), boolean(), list(), xct_amap()) -> any().
xct_parse_idx_list(S, I, Acc, Have, Out, Ovr) ->
    case (I >= al_len(S)) of
        true -> case al_truthy(Have) of
            true -> al_cons(lists:reverse(al_cons(Acc, Out)), Ovr);
            false -> case (Out =:= nil orelse Out =:= []) of
                true -> al_cons(nil, Ovr);
                false -> bad
            end
        end;
        false -> case (al_at(S, I) =:= 44) of
            true -> case al_truthy(Have) of
                true -> xct_parse_idx_list(S, al_wrap((I + 1)), 0, nil, al_cons(Acc, Out), Ovr);
                false -> bad
            end;
            false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57) andalso (Acc < 100000)) of
                true -> xct_parse_idx_list(
                    S,
                    al_wrap((I + 1)),
                    al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))),
                    true,
                    Out,
                    Ovr
                );
                false -> case (al_truthy(Have) andalso
                    (not al_null(xct_suffix_kind(al_at(S, I)))) andalso
                    ((al_wrap((I + 1)) =:= al_len(S)) orelse (al_at(S, al_wrap((I + 1))) =:= 44))) of
                    true -> xct_parse_idx_list(
                        S,
                        al_wrap((I + 1)),
                        Acc,
                        Have,
                        Out,
                        al_put(Ovr, Acc, xct_suffix_kind(al_at(S, I)))
                    );
                    false -> case (al_truthy(Have) andalso al_truthy(xct_struct_open_p(S, I))) of
                        true -> R = xct_parse_struct(S, I),
                        case ((is_list(R) andalso R =/= []) andalso
                            ((al_cdr(R) =:= al_len(S)) orelse (al_at(S, al_cdr(R)) =:= 44))) of
                            true -> xct_parse_idx_list(S, al_cdr(R), Acc, Have, Out, al_put(Ovr, Acc, al_car(R)));
                            false -> bad
                        end;
                        false -> bad
                    end
                end
            end
        end
    end.

%% True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct).
% -spec xct_struct_open_p(string(), integer()) -> boolean().
xct_struct_open_p(S, I) ->
    ((I < al_len(S)) andalso
        ((al_at(S, I) =:= 91) orelse
            (((al_at(S, I) =:= 114) orelse (al_at(S, I) =:= 99)) andalso
                (al_wrap((I + 1)) < al_len(S)) andalso
                (al_at(S, al_wrap((I + 1))) =:= 91)))).

%% Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
%% t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
% -spec xct_parse_struct(string(), integer()) -> any().
xct_parse_struct(S, I) ->
    Mode = case (al_at(S, I) =:= 99) of
        true -> c;
        false -> case (al_at(S, I) =:= 114) of
            true -> true;
            false -> nil
        end
    end,
    xct_parse_fields(
        S,
        case (Mode =:= nil orelse Mode =:= []) of
            true -> al_wrap((I + 1));
            false -> al_wrap((I + 2))
        end,
        Mode,
        nil
    ).

%% Index just past the decimal digit run of s starting at i.
% -spec xct_digits_end(string(), integer()) -> integer().
xct_digits_end(S, I) ->
    case ((I < al_len(S)) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true -> xct_digits_end(S, al_wrap((I + 1)));
        false -> I
    end.

%% Decimal value of the digits s[i..e).
% -spec xct_digits_val(string(), integer(), integer(), integer()) -> integer().
xct_digits_val(S, I, E, Acc) ->
    case (I >= E) of
        true -> Acc;
        false -> xct_digits_val(S, al_wrap((I + 1)), E, al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))))
    end.

%% Field-list loop of xct-parse-struct (fields accumulated in reverse).
% -spec xct_parse_fields(string(), integer(), any(), list()) -> any().
xct_parse_fields(S, I, Mode, Acc) ->
    CP = (Mode =:= c),
    RawP = (Mode =:= true),
    case (I >= al_len(S)) of
        true -> bad;
        false -> case (al_at(S, I) =:= 93) of
            true -> al_cons([Mode, lists:reverse(Acc)], al_wrap((I + 1)));
            false -> case (al_at(S, I) =:= 46) of
                true -> xct_parse_fields(S, al_wrap((I + 1)), Mode, Acc);
                false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
                    true -> E = xct_digits_end(S, I),
                    case (al_wrap((E - I)) > 6) of
                        true -> bad;
                        false -> xct_parse_fields(S, E, Mode, al_cons(xct_digits_val(S, I, E, 0), Acc))
                    end;
                    false -> case ((not al_truthy(RawP)) andalso
                        al_truthy(xct_struct_open_p(S, I)) andalso
                        ((not al_truthy(CP)) orelse (al_at(S, I) =:= 99))) of
                        true -> R = xct_parse_struct(S, I),
                        case (is_list(R) andalso R =/= []) of
                            true -> xct_parse_fields(S, al_cdr(R), Mode, al_cons(al_car(R), Acc));
                            false -> bad
                        end;
                        false -> case al_truthy(xav_list_any_p(
                            fun(B) -> (B =:= al_at(S, I)) end,
                            case al_truthy(CP) of
                                true -> [112, 120, 98, 66];
                                false -> case al_truthy(RawP) of
                                    true -> [112, 120];
                                    false -> [112, 120, 80, 115, 83, 118, 86, 110]
                                end
                            end
                        )) of
                            true -> xct_parse_fields(S, al_wrap((I + 1)), Mode, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc));
                            false -> bad
                        end
                    end
                end
            end
        end
    end.

%% True when the function name matches the requested name exactly or after a module "/" prefix.
% -spec xct_name_match_p(string(), string()) -> boolean().
xct_name_match_p(Fname, Want) ->
    case (Fname =:= Want) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_str_ends_with_p(Fname, ("/" ++ Want))
    end.

%% Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown.
% -spec xct_param_kind(any()) -> string().
xct_param_kind(P) ->
    Ty = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true -> xav_air_type_str(al_nth(1, P));
        false -> "val"
    end,
    Fs = case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
        true -> al_nth(2, P);
        false -> nil
    end,
    case (not (Ty =:= "val")) of
        true -> "raw";
        false -> case al_truthy(xct_facts_has_p(Fs, "fix")) of
            true -> "fix";
            false -> case al_truthy(xct_facts_kind_p(Fs, "string")) of
                true -> "str";
                false -> case (al_truthy(xct_facts_kind_p(Fs, "i64-vec")) orelse
                    al_truthy(xct_facts_kind_p(Fs, "i32-vec")) orelse
                    al_truthy(xct_facts_kind_p(Fs, "u8-vec"))) of
                    true -> "i64vec";
                    false -> "val"
                end
            end
        end
    end.

%% True when an AIR facts list contains the bare fact key.
% -spec xct_facts_has_p(any(), string()) -> boolean().
xct_facts_has_p(Fs, Key) ->
    case (is_list(Fs) andalso Fs =/= []) of
        true ->
            xav_list_any_p(fun(F) -> (xav_air_id(F) =:= Key) end, Fs);
        false -> nil
    end.

%% True when an AIR facts list contains (kind k).
% -spec xct_facts_kind_p(any(), string()) -> boolean().
xct_facts_kind_p(Fs, K) ->
    case (is_list(Fs) andalso Fs =/= []) of
        true ->
            xav_list_any_p(
                fun(F) -> ((is_list(F) andalso F =/= []) andalso
                        (xav_air_id(al_car(F)) =:= "kind") andalso
                        al_pairp(al_cdr(F)) andalso
                        (xav_air_id(al_nth(1, F)) =:= K)) end,
                Fs
            );
        false -> nil
    end.

%% Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
%% length but secret content; secret scalars and unknown-kind values are fully secret.
% -spec xct_entry_arg(xai_cfg_map(), any(), integer(), boolean()) -> any().
xct_entry_arg(C, Kind, I, Secret) ->
    xct_entry_av(C, Kind, ("arg" ++ al_str(I)), Secret).

%% Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
%% (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
% -spec xct_entry_av(xai_cfg_map(), any(), string(), boolean()) -> any().
xct_entry_av(C, Kind, Id, Secret) ->
    case (is_list(Kind) andalso Kind =/= []) of
        true -> xct_entry_struct(C, Kind, Id);
        false -> case (Kind =:= "raw") of
            true -> {values, C, case al_truthy(Secret) of
    true -> xct_sec();
    false -> xct_pub()
end};
            false -> case (Kind =:= "fix") of
                true -> {values, C, xct_mk(Secret, 7, 0, nil, nil, nil, nil)};
                false -> case (Kind =:= "str") of
                    true -> {values, xct_rg_put(C, Id, nil, Secret, nil, "str"), xct_ptr_av(Id, "str")};
                    false -> case (Kind =:= "i64vec") of
                        true -> {values, xct_rg_put(C, Id, nil, Secret, nil, "i64vec"), xct_ptr_av(Id, "i64vec")};
                        false -> case (Kind =:= "i64fix") of
                            true -> {values, xct_rg_put(C, Id, nil, Secret, true, "i64vec"), xct_ptr_av(Id, "i64vec")};
                            false -> case (Kind =:= "rawbuf-s") of
                                true -> {values, xct_rg_put(C, Id, true, true, nil, "obj"), xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Id, true), nil), 0)};
                                false -> case (Kind =:= "rawbuf-p") of
                                    true -> {values, xct_rg_put(C, Id, nil, nil, nil, "obj"), xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Id, true), nil), 0)};
                                    false -> {values, xct_rg_put(C, Id, Secret, Secret, nil, "obj"), xct_mk(Secret, 0, 0, nil, nil, al_put(#{}, Id, true), nil)}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
%% mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
% -spec xct_entry_struct(xai_cfg_map(), any(), string()) -> any().
xct_entry_struct(C, Spec, Id) ->
    case (al_nth(0, Spec) =:= c) of
        true -> xct_entry_c_struct(C, al_nth(1, Spec), Id);
        false ->
            RawP = al_nth(0, Spec),
            N = xav_list_len(al_nth(1, Spec)),
            Hdr = case al_truthy(RawP) of
                true -> (al_wrap((al_wrap((16 + al_wrap((8 * N)))) bsl 8)) bor 152);
                false -> (al_wrap((al_wrap((24 + al_wrap((8 * N)))) bsl 8)) bor 104)
            end,
            M0 = al_put(al_put(#{}, 0, xct_const(Hdr)), 8, case al_truthy(RawP) of
    true -> xct_ptr_av("const", "obj");
    false -> xct_const(al_wrap((N + 1)))
end),
            M1 = case al_truthy(RawP) of
                true -> M0;
                false -> al_put(M0, 16, xct_ptr_av("const", "obj"))
            end,
            {values, C2, M} = xct_entry_fields(
                C,
                al_nth(1, Spec),
                Id,
                RawP,
                case al_truthy(RawP) of
                    true -> 16;
                    false -> 24
                end,
                0,
                M1
            ),
            {values, xct_fld_init(al_put(xct_rg_put(C2, Id, nil, true, nil, "obj"), "sspec", true), Id, M), xct_with_po(xct_mk(nil, 2, 5, nil, nil, al_put(#{}, Id, true), nil), 5)}
    end.

%% Build the slots of the struct fields from byte offset off: (values c slots).
% -spec xct_entry_fields(xai_cfg_map(), list(), string(), boolean(), integer(), integer(), xct_amap()) -> any().
xct_entry_fields(C, Fs, Id, RawP, Off, K, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> {values, C, M};
        false ->
            {values, C2, V} = xct_entry_field(C, al_car(Fs), (Id ++ "." ++ al_str(K)), RawP),
            xct_entry_fields(C2, al_cdr(Fs), Id, RawP, al_wrap((Off + 8)), al_wrap((K + 1)), al_put(M, Off, V))
    end.

%% Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
%% fixnums): (values c av).
% -spec xct_entry_field(xai_cfg_map(), any(), string(), boolean()) -> any().
xct_entry_field(C, F, Id, RawP) ->
    case (is_list(F) andalso F =/= []) of
        true -> xct_entry_struct(C, F, Id);
        false -> case is_number(F) of
            true -> {values, C, case al_truthy(RawP) of
    true -> xct_const(F);
    false -> xct_hconst_int(F)
end};
            false -> case (F =:= "p") of
                true -> {values, C, case al_truthy(RawP) of
    true -> xct_mk(nil, 0, 0, nil, true, nil, nil);
    false -> xct_fixnum_av(nil)
end};
                false -> case (F =:= "x") of
                    true -> {values, C, case al_truthy(RawP) of
    true -> xct_mk(true, 0, 0, nil, true, nil, nil);
    false -> xct_fixnum_av(true)
end};
                    false -> case (F =:= "P") of
                        true -> xct_entry_av(C, "val", Id, nil);
                        false -> case (F =:= "n") of
                            true -> xct_entry_av(C, "i64fix", Id, true);
                            false -> xct_entry_av(
                                C,
                                case ((F =:= "s") orelse (F =:= "S")) of
                                    true -> "str";
                                    false -> "i64vec"
                                end,
                                Id,
                                ((F =:= "s") orelse (F =:= "v"))
                            )
                        end
                    end
                end
            end
        end
    end.

%% Build the entry argument list for parameter kinds against the secret index list: (values c avs).
% -spec xct_entry_args_loop(xai_cfg_map(), xai_str_list(), integer(), list(), xct_amap(), list()) -> any().
xct_entry_args_loop(C, Kinds, I, Idxs, Ovr, Acc) ->
    case (Kinds =:= nil orelse Kinds =:= []) of
        true -> {values, C, lists:reverse(Acc)};
        false ->
            {values, C2, Av} = xct_entry_arg(
                C,
                al_map_get_or(Ovr, I, al_car(Kinds)),
                I,
                xav_list_any_p(fun(J) -> (J =:= I) end, Idxs)
            ),
            xct_entry_args_loop(C2, al_cdr(Kinds), al_wrap((I + 1)), Idxs, Ovr, al_cons(Av, Acc))
    end.

%% Fresh analysis context map shared by both levels.
% -spec xct_new_ctx(list()) -> xai_cfg_map().
xct_new_ctx(Declass) ->
    C = #{},
    C_1 = al_put(C, "store", #{}),
    C_2 = al_put(C_1, "sver", 0),
    C_3 = al_put(C_2, "viol", nil),
    C_4 = al_put(C_3, "vseen", #{}),
    C_5 = al_put(C_4, "check", nil),
    C_6 = al_put(C_5, "memo", #{}),
    C_7 = al_put(C_6, "rdone", #{}),
    C_8 = al_put(C_7, "inprog", #{}),
    C_9 = al_put(C_8, "nctx", #{}),
    C_10 = al_put(C_9, "mchg", nil),
    C_11 = al_put(C_10, "dhdr", #{}),
    C_12 = al_put(C_11, "fld", #{}),
    al_put(C_12, "declass", xav_build_set_loop(Declass, #{})).

%% True when fname is named by a --ct-declassify entry (exact or module-suffix match).
% -spec xct_declass_p(xai_cfg_map(), string()) -> boolean().
xct_declass_p(C, Fname) ->
    xav_list_any_p(fun(D) -> xct_name_match_p(Fname, D) end, maps:keys(maps:get("declass", C, nil))).

%% Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator.
% -spec xct_parse_body(any(), list()) -> any().
xct_parse_body(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, nil, nil, nil, "block has no terminator"};
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> {values, nil, nil, nil, "malformed block body"};
            false -> case (al_pairp(al_car(Forms)) andalso (xav_air_id(al_car(al_car(Forms))) =:= "attrs")) of
                true -> xct_parse_body(al_cdr(Forms), Acc);
                false -> {values, Ok, P, Err} = xav_air_parse_inst(al_car(Forms)),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> {values, nil, nil, nil, Err};
                    false -> case al_null(al_cdr(Forms)) of
                        true -> case al_truthy(xav_air_term_op_p(al_nth(1, P))) of
                            true -> {values, true, lists:reverse(Acc), P, nil};
                            false -> {values, nil, nil, nil, "block does not end in a terminator"}
                        end;
                        false -> xct_parse_body(al_cdr(Forms), al_cons(P, Acc))
                    end
                end
            end
        end
    end.

%% Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string.
xct_parse_block(B) ->
    case (not ((is_list(B) andalso B =/= []) andalso
        (xav_air_id(al_car(B)) =:= "block") andalso
        (xav_list_len(B) >= 4))) of
        true -> "malformed AIR block";
        false ->
            {values, Okp, Ps, Errp} = xav_air_parse_params_loop(al_nth(2, B), nil),
            case (Okp =:= nil orelse Okp =:= []) of
                true -> Errp;
                false ->
                    {values, Ok, Insts, Term, Err} = xct_parse_body(al_cdr(al_cdr(al_cdr(B))), nil),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> ("block " ++ al_str(al_nth(1, B)) ++ ": " ++ Err);
                        false -> al_vec([xav_air_id(al_nth(1, B)), xct_cars(Ps, nil), Insts, Term])
                    end
            end
    end.

%% Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error.
xct_parse_func(F) ->
    Bforms = xav_list_fold(
        fun(Acc, X) -> case ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "block")) of
                true -> al_cons(X, Acc);
                false -> Acc
            end end,
        nil,
        al_cdr(al_cdr(al_cdr(F)))
    ),
    xct_parse_blocks_loop(lists:reverse(Bforms), nil, #{}, xav_air_id(al_nth(1, F)), al_nth(2, F)).

%% Parse block forms in order into a function record.
% -spec xct_parse_blocks_loop(list(), list(), xai_cfg_map(), string(), any()) -> any().
xct_parse_blocks_loop(Bs, Acc, Bm, Name, Params) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> (Name ++ ": function has no blocks");
                false -> case al_truthy(xct_ssa_err(lists:reverse(Acc))) of
                    true -> (Name ++ ": " ++ xct_ssa_err(lists:reverse(Acc)));
                    false -> al_vec([Name, Params, lists:reverse(Acc), Bm])
                end
            end;
        false ->
            B = xct_parse_block(al_car(Bs)),
            case is_list(B) of
                true -> (Name ++ ": " ++ B);
                false -> xct_parse_blocks_loop(al_cdr(Bs), al_cons(B, Acc), al_put(Bm, al_at(B, 0), B), Name, Params)
            end
    end.

%% SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
%% once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
%% Returns the first error string, or nil.
% -spec xct_ssa_err(list()) -> any().
xct_ssa_err(Blocks) ->
    xct_ssa_names_err(
        xav_list_fold(
            fun(Acc, B) -> xav_list_fold(
                    fun(L, Ins) -> (xct_cars(al_nth(0, Ins), nil) ++ L) end,
                    (al_at(B, 1) ++ Acc),
                    al_at(B, 2)
                ) end,
            nil,
            Blocks
        ),
        #{}
    ).

%% First duplicate or reserved-character name of names (seen holds the names already defined), or nil.
% -spec xct_ssa_names_err(list(), xct_amap()) -> any().
xct_ssa_names_err(Names, Seen) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Nm = al_str(al_car(Names)),
            case maps:is_key(Nm, Seen) of
                true -> ("duplicate SSA definition of '" ++ Nm ++ "' (CT check needs SSA)");
                false -> case ((string_find(Nm, "@", 0) >= 0) orelse (string_find(Nm, ":", 0) >= 0)) of
                    true -> ("value name '" ++ Nm ++ "' contains a reserved character (@ or :)");
                    false -> xct_ssa_names_err(al_cdr(Names), al_put(Seen, Nm, true))
                end
            end
    end.

%% Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err).
% -spec xct_index_funcs(any(), xai_cfg_map(), list()) -> any().
xct_index_funcs(Forms, M, Names) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, true, M, lists:reverse(Names), nil};
        false -> case (not (is_list(Forms) andalso Forms =/= [])) of
            true -> {values, nil, nil, nil, "malformed AIR module"};
            false -> case (al_pairp(al_car(Forms)) andalso
                (xav_air_id(al_car(al_car(Forms))) =:= "func") andalso
                (xav_list_len(al_car(Forms)) >= 3)) of
                true -> Nm = xav_air_id(al_nth(1, al_car(Forms))),
                xct_index_funcs(al_cdr(Forms), al_put(M, Nm, al_car(Forms)), al_cons(Nm, Names));
                false -> xct_index_funcs(al_cdr(Forms), M, Names)
            end
        end
    end.

%% Resolve a requested function name against the ordered names: (values name-or-nil err).
% -spec xct_resolve_name(list(), string()) -> any().
xct_resolve_name(Names, Want) ->
    Hits = xav_list_fold(
        fun(Acc, N) -> case al_truthy(xct_name_match_p(N, Want)) of
                true -> al_cons(N, Acc);
                false -> Acc
            end end,
        nil,
        Names
    ),
    case (Hits =:= nil orelse Hits =:= []) of
        true -> {values, nil, ("function not found: " ++ Want)};
        false -> case al_truthy(xav_list_any_p(fun(N_1) -> (N_1 =:= Want) end, Hits)) of
            true -> {values, Want, nil};
            false -> case al_null(al_cdr(Hits)) of
                true -> {values, al_car(Hits), nil};
                false -> {values, nil, ("ambiguous function name " ++ Want ++ ": " ++ al_str(Hits))}
            end
        end
    end.

%% Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed).
% -spec xct_opnd(xai_cfg_map(), any()) -> any().
xct_opnd(C, X) ->
    case is_atom(X) of
        true -> case ((X =:= nil orelse X =:= []) orelse (X =:= true)) of
            true -> xct_ptr_av("const", "obj");
            false -> xct_tag0_refine(C, al_str(X), maps:get(al_str(X), maps:get("vals", C, nil), nil))
        end;
        false -> case ((is_list(X) andalso X =/= []) andalso
            (xav_air_id(al_car(X)) =:= "i") andalso
            al_pairp(al_cdr(X))) of
            true -> xct_const(al_nth(1, X));
            false -> case ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "f")) of
                true -> xct_pub();
                false -> case is_number(X) of
                    true -> xct_const(X);
                    false -> xct_pub()
                end
            end
        end
    end.

%% Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
%% (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
% -spec xct_tag0_refine(xai_cfg_map(), string(), any()) -> any().
xct_tag0_refine(C, N, V) ->
    case (V =:= nil orelse V =:= []) of
        true -> V;
        false ->
            F = maps:get("facts", C, nil),
            Vn = al_map_get_or(maps:get("loc", C, nil), N, N),
            V1 = case maps:is_key(("t0:" ++ N), F) of
                true ->
                    R = xct_mk(
                        xct_s(V),
                        (xct_kz(V) bor 7),
                        (xct_ko(V) band 65528),
                        xct_hz(V),
                        xct_fx(V),
                        xct_rs(V),
                        xct_so(V)
                    ),
                    xct_with_po(
                        case al_truthy(xct_nn(V)) of
                            true -> xct_with_nn(R);
                            false -> R
                        end,
                        xct_po(V)
                    );
                false -> V
            end,
            V2 = case ((not al_truthy(xct_s(V1))) andalso
                al_truthy(xct_scalar_p(V1)) andalso
                (maps:is_key(("fx:" ++ N), F) orelse maps:is_key(("fx:" ++ Vn), F))) of
                true -> xct_with_nn(al_put(V1, 4, true));
                false -> V1
            end,
            case ((not al_truthy(xct_s(V2))) andalso
                al_truthy(xct_nn(V2)) andalso
                al_truthy(xct_scalar_p(V2)) andalso
                (maps:is_key(("ub:" ++ N), F) orelse maps:is_key(("ub:" ++ Vn), F))) of
                true -> xct_with_nn(xct_mk(nil, xct_kz(V2), xct_ko(V2), true, true, nil, nil));
                false -> V2
            end
    end.

%% Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
%% else its SSA-wide alias recorded by xct-loc-alias, else its own name.
% -spec xct_vn(xai_cfg_map(), any()) -> any().
xct_vn(C, X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
        true -> al_map_get_or(maps:get("cdefs", C, nil), ("al:" ++ al_str(X)), al_map_get_or(maps:get("loc", C, nil), al_str(X), al_str(X)));
        false -> nil
    end.

%% True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure).
% -spec xct_vn_local_p(xai_cfg_map(), any()) -> boolean().
xct_vn_local_p(C, X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        maps:is_key(("al:" ++ al_str(X)), maps:get("cdefs", C, nil))).

%% Join av into SSA value name, flagging a change.
% -spec xct_def(xai_cfg_map(), string(), any()) -> xai_cfg_map().
xct_def(C, Name, Av) ->
    Old = maps:get(Name, maps:get("vals", C, nil), nil),
    Nv = xct_join(Old, Av),
    case ((not (Old =:= nil orelse Old =:= [])) andalso al_truthy(xct_same_p(Old, Nv))) of
        true -> C;
        false -> al_put(al_put(C, "vals", al_put(maps:get("vals", C, nil), Name, Nv)), "chg", true)
    end.

%% Define every destination of an instruction with the same abstract value.
% -spec xct_def_dsts(xai_cfg_map(), list(), any()) -> xai_cfg_map().
xct_def_dsts(C, Dsts, Av) ->
    case ((Dsts =:= nil orelse Dsts =:= []) orelse (Av =:= nil orelse Av =:= [])) of
        true -> C;
        false -> xct_def_dsts(xct_def(C, al_car(al_car(Dsts)), Av), al_cdr(Dsts), Av)
    end.

%% Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
%% only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
% -spec xct_loc_alias(xai_cfg_map(), string(), any(), boolean()) -> xai_cfg_map().
xct_loc_alias(C, Name, Vn, LocalP) ->
    case (Vn =:= nil orelse Vn =:= []) of
        true -> C;
        false -> case al_truthy(LocalP) of
            true -> al_put(C, "cdefs", al_put(maps:get("cdefs", C, nil), ("al:" ++ Name), Vn));
            false -> al_put(C, "loc", al_put(maps:get("loc", C, nil), Name, Vn))
        end
    end.

%% Location string for violation messages.
% -spec xct_where(xai_cfg_map()) -> string().
xct_where(C) ->
    ("[A] " ++ maps:get("fn", C, nil) ++ ": block " ++ maps:get("blk", C, nil)).

%% True when all operand values are computed.
% -spec xct_all_p(list()) -> boolean().
xct_all_p(Avs) ->
    xav_list_all_p(fun(V) -> (not (V =:= nil orelse V =:= [])) end, Avs).

%% Operand values of a list of operand forms.
% -spec xct_opnds(xai_cfg_map(), list()) -> list().
xct_opnds(C, Xs) ->
    lists:reverse(xav_list_fold(fun(Acc, X) -> al_cons(xct_opnd(C, X), Acc) end, nil, Xs)).

%% The cars of a list of pairs, in order.
% -spec xct_cars(list(), list()) -> list().
xct_cars(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xct_cars(al_cdr(Xs), al_cons(al_car(al_car(Xs)), Acc))
    end.

%% Last element of a list (nil when empty).
xct_last(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> xct_last(al_cdr(Xs))
        end
    end.

%% The integer of an (i N) operand, or nil.
xct_imm(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (xav_air_id(al_car(X)) =:= "i") andalso
        al_pairp(al_cdr(X)) andalso
        al_truthy(xct_fix_p(al_nth(1, X)))) of
        true -> al_nth(1, X);
        false -> nil
    end.

%% The type name of a (type T) operand, or "i64".
% -spec xct_type_of(any()) -> string().
xct_type_of(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (xav_air_id(al_car(X)) =:= "type") andalso
        al_pairp(al_cdr(X))) of
        true -> xav_air_type_str(al_nth(1, X));
        false -> "i64"
    end.

%% Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
%% sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
% -spec xct_loaded(string(), any(), any()) -> any().
xct_loaded(Ty, S, Fx) ->
    W = xct_ty_width(Ty),
    case ((Ty =:= "val") orelse (Ty =:= "ptr")) of
        true -> xct_mk(S, 0, 0, nil, nil, xct_unk_rs(), nil);
        false -> case ((Ty =:= "f32") orelse (Ty =:= "f64")) of
            true -> xct_mk(S, 0, 0, nil, nil, nil, nil);
            false -> case ((Ty =:= "i8") orelse (Ty =:= "i16") orelse (Ty =:= "i32")) of
                true -> xct_mk(S, 0, 0, nil, true, nil, nil);
                false -> case (W < 64) of
                    true -> xct_zext(xct_mk(S, 0, 0, nil, nil, nil, nil), W);
                    false -> case ((Ty =:= "i64") orelse (Ty =:= "u64")) of
                        true -> xct_mk(S, 0, 0, nil, Fx, nil, nil);
                        false -> xct_mk(S, 0, 0, nil, nil, nil, nil)
                    end
                end
            end
        end
    end.

%% Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
%% ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
%% [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
% -spec xct_mem_shape(string(), list()) -> list().
xct_mem_shape(Op, Args) ->
    Typed = (al_pairp(al_car(Args)) andalso (xav_air_id(al_car(al_car(Args))) =:= "type")),
    Rem = case ((Op =:= "l.store.wb") andalso (not al_truthy(Typed))) of
        true -> Args;
        false -> al_cdr(Args)
    end,
    N = xav_list_len(Rem),
    case (Op =:= "l.loadx") of
        true -> [al_nth(0, Rem), al_nth(1, Rem), al_nth(2, Rem), al_nth(3, Rem), nil];
        false -> case (Op =:= "l.storex") of
            true -> [
                al_nth(0, Rem),
                al_nth(1, Rem),
                al_nth(2, Rem),
                case (N > 4) of
                    true -> al_nth(3, Rem);
                    false -> nil
                end,
                al_nth(al_wrap((N - 1)), Rem)
            ];
            false -> [al_nth(0, Rem), nil, nil, al_nth(1, Rem), al_nth(2, Rem)]
        end
    end.

%% Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position).
xct_disp_of(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> 0;
        false -> case al_truthy(xct_imm(X)) of
            true -> xct_imm(X);
            false -> nil
        end
    end.

%% Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate).
% -spec xct_disp_av(xai_cfg_map(), any()) -> any().
xct_disp_av(C, X) ->
    case ((X =:= nil orelse X =:= []) orelse al_truthy(xct_imm(X))) of
        true -> xct_const(0);
        false -> xct_opnd(C, X)
    end.

%% Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address.
% -spec xct_addr_check(xai_cfg_map(), string(), any(), any(), any()) -> xai_cfg_map().
xct_addr_check(C, Op, Base, Idx, Dav) ->
    C1 = case al_truthy(xct_s(Base)) of
        true -> xct_viol(C, (xct_where(C) ++ ": secret base address in " ++ Op));
        false -> C
    end,
    C2 = case al_truthy(xct_s(Idx)) of
        true -> xct_viol(C1, (xct_where(C) ++ ": secret index in " ++ Op ++ " (secret table lookup)"));
        false -> C1
    end,
    case al_truthy(xct_s(Dav)) of
        true -> xct_viol(C2, (xct_where(C) ++ ": secret address offset in " ++ Op ++ " (secret table lookup)"));
        false -> C2
    end.

%% Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic.
xct_idx_scale(ScOp, Scav) ->
    Ki = xct_imm(ScOp),
    case (not (Ki =:= nil orelse Ki =:= [])) of
        true -> Ki;
        false -> case ((not (Scav =:= nil orelse Scav =:= [])) andalso al_truthy(xct_known_p(Scav))) of
            true -> xct_ko(Scav);
            false -> nil
        end
    end.

%% True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
%% scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
% -spec xct_scaled_idx_nn_p(any(), boolean(), any()) -> boolean().
xct_scaled_idx_nn_p(Idx, Nn0, Sc) ->
    case ((not al_truthy(Nn0)) orelse (not al_truthy(fixnump(Sc))) orelse (Sc < 0)) of
        true -> nil;
        false -> case (Sc =< 1) of
            true -> true;
            false -> case (not al_truthy(xct_scalar_p(Idx))) of
                true -> nil;
                false -> case (al_truthy(xct_hz(Idx)) andalso (Sc =< 65536)) of
                    true -> true;
                    false -> case (al_truthy(xct_sm(Idx)) andalso (Sc =< 32)) of
                        true -> true;
                        false -> case (al_truthy(xct_fx(Idx)) andalso (Sc =< 8)) of
                            true -> true;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Transfer and sink checks for l.load / l.loadx and their ordered variants.
% -spec xct_eval_load(xai_cfg_map(), string(), list(), list()) -> any().
xct_eval_load(C, Op, Dsts, Args) ->
    Sh = xct_mem_shape(Op, Args),
    Indexed = (Op =:= "l.loadx"),
    Ty = xct_type_of(al_nth(0, Args)),
    Base = xct_opnd(C, al_nth(0, Sh)),
    Idx = case al_truthy(Indexed) of
        true -> xct_opnd(C, al_nth(1, Sh));
        false -> xct_const(0)
    end,
    Scav = case al_truthy(Indexed) of
        true -> xct_opnd(C, al_nth(2, Sh));
        false -> xct_const(1)
    end,
    Dav = xct_disp_av(C, al_nth(3, Sh)),
    case (not al_truthy(xct_all_p([Base, Idx, Scav, Dav]))) of
        true -> C;
        false ->
            C2a = xct_addr_check(C, Op, Base, Idx, Dav),
            C2 = case (al_truthy(Indexed) andalso al_truthy(xct_s(Scav))) of
                true -> xct_viol(C2a, (xct_where(C2a) ++ ": secret scale in " ++ Op ++ " (secret table lookup)"));
                false -> C2a
            end,
            IdxNn = case al_truthy(Indexed) of
                true ->
                    xct_scaled_idx_nn_p(Idx, xct_idx_nn_p(C, al_nth(1, Sh), Idx), xct_idx_scale(al_nth(2, Sh), Scav));
                false -> nil
            end,
            Orel = xct_orel_w(
                xct_objrel(Base, xct_disp_of(al_nth(3, Sh)), Indexed, IdxNn),
                (al_wrap((xct_ty_width(Ty) + 7)) bsr 3)
            ),
            {values, S, Fx} = xct_rg_read_word(
                C2,
                xct_base_ids(Base),
                Orel,
                case al_truthy(Indexed) of
                    true -> 0;
                    false -> (al_wrap((xct_ty_width(Ty) + 7)) bsr 3)
                end
            ),
            V = xct_loaded(Ty, S, Fx),
            Fv = case (al_truthy(Indexed) orelse (not al_truthy(xct_word_ty_p(Ty)))) of
                true -> nil;
                false -> xct_fld_load(C2, xct_base_ids(Base), Orel, 8)
            end,
            xct_def_dsts(
                C2,
                Dsts,
                case (not (Fv =:= nil orelse Fv =:= [])) of
                    true -> Fv;
                    false -> case ((not al_truthy(Indexed)) andalso
                        ((Ty =:= "i64") orelse (Ty =:= "u64")) andalso
                        al_truthy(xct_meta_load_p(C2, Base, Orel, 8))) of
                        true -> xct_meta_av(V, Orel);
                        false -> V
                    end
                end
            )
    end.

%% True for the integer and pointer word types whose loads may read an exact field slot back.
% -spec xct_word_ty_p(string()) -> boolean().
xct_word_ty_p(Ty) ->
    ((Ty =:= "i64") orelse (Ty =:= "u64") orelse (Ty =:= "val") orelse (Ty =:= "ptr")).

%% True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check.
% -spec xct_idx_nn_p(xai_cfg_map(), any(), any()) -> boolean().
xct_idx_nn_p(C, X, Idx) ->
    Vn = xct_vn(C, X),
    case xct_nn(Idx) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_atom(X) andalso
                (not (X =:= nil orelse X =:= [])) andalso
                maps:is_key(al_str(X), maps:get("facts", C, nil))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not (Vn =:= nil orelse Vn =:= [])) of
                        true ->
                            case maps:is_key(Vn, maps:get("facts", C, nil)) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xct_off_nn_p(C, Vn)
                            end;
                        false -> nil
                    end
            end
    end.

%% Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants.
% -spec xct_eval_store(xai_cfg_map(), string(), list()) -> any().
xct_eval_store(C, Op, Args) ->
    Sh = xct_mem_shape(Op, Args),
    Indexed = (Op =:= "l.storex"),
    Ty = case (Op =:= "l.store.wb") of
        true -> "val";
        false -> xct_type_of(al_nth(0, Args))
    end,
    Base = xct_opnd(C, al_nth(0, Sh)),
    Idx = case al_truthy(Indexed) of
        true -> xct_opnd(C, al_nth(1, Sh));
        false -> xct_const(0)
    end,
    Scav = case al_truthy(Indexed) of
        true -> xct_opnd(C, al_nth(2, Sh));
        false -> xct_const(1)
    end,
    Dav = xct_disp_av(C, al_nth(3, Sh)),
    Val = case al_null(al_nth(4, Sh)) of
        true -> nil;
        false -> xct_opnd(C, al_nth(4, Sh))
    end,
    case al_null(al_nth(4, Sh)) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed " ++ Op ++ " (no stored value)"));
        false -> case (not al_truthy(xct_all_p([Base, Idx, Scav, Dav, Val]))) of
            true -> C;
            false -> C2a = xct_addr_check(C, Op, Base, Idx, Dav),
            C2 = case (al_truthy(Indexed) andalso al_truthy(xct_s(Scav))) of
                true -> xct_viol(C2a, (xct_where(C2a) ++ ": secret scale in " ++ Op ++ " (secret table lookup)"));
                false -> C2a
            end,
            Fx = case (Ty =:= "i64") of true -> xct_fx(Val); false -> nil end,
            W = (al_wrap((xct_ty_width(Ty) + 7)) bsr 3),
            IdxNn = case al_truthy(Indexed) of
                true ->
                    xct_scaled_idx_nn_p(Idx, xct_idx_nn_p(C, al_nth(1, Sh), Idx), xct_idx_scale(al_nth(2, Sh), Scav));
                false -> nil
            end,
            Orel = xct_orel_w(xct_objrel(Base, xct_disp_of(al_nth(3, Sh)), Indexed, IdxNn), W),
            xct_heap_store(
                C2,
                xct_base_ids(Base),
                Orel,
                case (al_truthy(Indexed) orelse (not al_truthy(xct_word_ty_p(Ty)))) of
                    true -> 0;
                    false -> W
                end,
                Val,
                xct_store_taint(C2, Val),
                Fx
            )
        end
    end.

%% True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
%% control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
% -spec xct_reach_taint(xai_cfg_map(), any()) -> boolean().
xct_reach_taint(C, V) ->
    case (not al_null(xct_s(V))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(xct_rs(V))) of true -> xct_reach_secret_p(C, V); false -> nil end
    end.

%% Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
%% reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
%% drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
%% stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
% -spec xct_store_taint(xai_cfg_map(), any()) -> boolean().
xct_store_taint(C, V) ->
    case xct_reach_taint(C, V) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((not al_null(xct_so(V))) orelse
                ((not al_null(xct_rs(V))) andalso maps:is_key("tcb", xct_rs(V))))
    end.

%% Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
%% block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
%% Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
% -spec xct_eval_shift(xai_cfg_map(), string(), string(), list()) -> any().
xct_eval_shift(C, Op, Dst, Args) ->
    A = xct_opnd(C, al_nth(0, Args)),
    Ki = xct_imm(al_nth(1, Args)),
    K = case (Ki =:= nil orelse Ki =:= []) of
        true -> nil;
        false -> (Ki band 63)
    end,
    Cnt = xct_opnd(C, al_nth(1, Args)),
    Narrow = (xct_ty_width(al_map_get_or(maps:get("tys", C, nil), Dst, "i64")) < 64),
    case (not al_truthy(xct_all_p([A, Cnt]))) of
        true -> C;
        false -> case (K =:= nil orelse K =:= []) of
            true -> R0 = xct_data([A, Cnt]),
            R = case ((not al_truthy(Narrow)) andalso (Op =:= "l.sar") andalso al_truthy(xct_fx(A))) of
                true -> al_put(R0, 4, true);
                false -> R0
            end,
            xct_def(
                case al_truthy(xct_s(Cnt)) of
                    true -> xct_viol(C, (xct_where(C) ++ ": secret variable shift count in " ++ Op));
                    false -> C
                end,
                Dst,
                R
            );
            false -> case al_truthy(Narrow) of
                true -> xct_def(C, Dst, xct_data([A, Cnt]));
                false -> case (Op =:= "l.shl") of
                    true -> X0 = al_nth(0, Args),
                    C1 = case ((K =:= 3) andalso al_truthy(xct_fx(A))) of
                        true -> al_put(C, "cdefs", al_put(maps:get("cdefs", C, nil), ("sh3:" ++ Dst), xct_vn(C, X0)));
                        false -> C
                    end,
                    C2 = case ((K =:= 3) andalso
                        is_atom(X0) andalso
                        (not (X0 =:= nil orelse X0 =:= [])) andalso
                        (not (X0 =:= true)) andalso
                        (not al_truthy(xct_s(A))) andalso
                        al_truthy(xct_scalar_p(A)) andalso
                        al_truthy(xct_nn(A)) andalso
                        al_truthy(xct_fx(A))) of
                        true -> al_put(C1, "cdefs", al_put(maps:get("cdefs", C1, nil), ("sh3u:" ++ Dst), [al_str(X0), xct_vn(C, X0)]));
                        false -> C1
                    end,
                    xct_def(C2, Dst, xct_shl_k(A, K));
                    false -> Src = xct_vn(C, al_nth(0, Args)),
                    Orig = case ((Op =:= "l.sar") andalso (K =:= 3) andalso (not (Src =:= nil orelse Src =:= []))) of
                        true -> maps:get(("sh3:" ++ Src), maps:get("cdefs", C, nil), nil);
                        false -> nil
                    end,
                    C1_1 = case (Orig =:= nil orelse Orig =:= []) of
                        true -> C;
                        false -> xct_loc_alias(C, Dst, Orig, true)
                    end,
                    xct_def(C1_1, Dst, xct_shr_k(A, K, (Op =:= "l.sar")))
                end
            end
        end
    end.

%% Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
%% and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
% -spec xct_add_nn(xai_cfg_map(), any(), any(), any(), any()) -> any().
xct_add_nn(C, Xa, A, Xb, B) ->
    R = xct_addsub(A, B, nil),
    UbP = fun(X, V) -> Vn = xct_vn(C, X),
        case al_truthy(xct_nn(V)) of
            true ->
                ((not al_truthy(xct_s(V))) andalso
                    ((is_atom(X) andalso
                            (not (X =:= nil orelse X =:= [])) andalso
                            maps:is_key(("ub:" ++ al_str(X)), maps:get("facts", C, nil))) orelse
                        ((not (Vn =:= nil orelse Vn =:= [])) andalso
                            maps:is_key(("ub:" ++ Vn), maps:get("facts", C, nil)))));
            false -> nil
        end end,
    case (al_truthy(xct_scalar_p(A)) andalso
        al_truthy(xct_scalar_p(B)) andalso
        ((al_truthy(UbP(Xa, A)) andalso al_truthy(xct_known_p(B)) andalso al_truthy(xct_nn(B))) orelse
            (al_truthy(UbP(Xb, B)) andalso al_truthy(xct_known_p(A)) andalso al_truthy(xct_nn(A))))) of
        true -> xct_with_nn(R);
        false -> R
    end.

%% Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
%% "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
% -spec xct_off_alias(xai_cfg_map(), string(), any(), any(), boolean()) -> xai_cfg_map().
xct_off_alias(C, Dst, X, Y, SubP) ->
    K = xct_imm(Y),
    Vn = xct_vn(C, X),
    O = case (Vn =:= nil orelse Vn =:= []) of
        true -> nil;
        false -> maps:get(("o:" ++ Vn), maps:get("loc", C, nil), nil)
    end,
    K2 = case (K =:= nil orelse K =:= []) of
        true -> 0;
        false ->
            al_wrap((case (O =:= nil orelse O =:= []) of
    true -> 0;
    false -> al_cdr(O)
end + case al_truthy(SubP) of
    true -> al_wrap((0 - K));
    false -> K
end))
    end,
    case ((K =:= nil orelse K =:= []) orelse
        (Vn =:= nil orelse Vn =:= []) orelse
        (K2 > 4294967296) orelse
        (K2 < -4294967296)) of
        true -> C;
        false -> case (K2 =:= 0) of
            true -> xct_loc_alias(
                C,
                Dst,
                case (O =:= nil orelse O =:= []) of
                    true -> Vn;
                    false -> al_car(O)
                end,
                xct_vn_local_p(C, X)
            );
            false -> Root = case (O =:= nil orelse O =:= []) of
                true -> Vn;
                false -> al_car(O)
            end,
            Nv = (Root ++ "@+" ++ al_str(K2)),
            C1 = xct_loc_alias(C, Dst, Nv, xct_vn_local_p(C, X)),
            al_put(C1, "loc", al_put(maps:get("loc", C1, nil), ("o:" ++ Nv), al_cons(Root, K2)))
        end
    end.

%% True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
%% lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
% -spec xct_off_nn_p(xai_cfg_map(), string()) -> boolean().
xct_off_nn_p(C, Vn) ->
    Loc = maps:get("loc", C, nil),
    O = maps:get(("o:" ++ Vn), Loc, nil),
    Root = case (O =:= nil orelse O =:= []) of
        true -> Vn;
        false -> al_car(O)
    end,
    K = case (O =:= nil orelse O =:= []) of
        true -> 0;
        false -> al_cdr(O)
    end,
    Lh = xav_list_fold(
        fun(Acc, Fk) -> Fv = al_map_get_or(Loc, Fk, Fk),
            Fo = maps:get(("o:" ++ Fv), Loc, nil),
            Kk = case (not (Fo =:= nil orelse Fo =:= [])) of
                true -> case (al_car(Fo) =:= Root) of
                    true -> al_cdr(Fo);
                    false -> nil
                end;
                false -> case (Fv =:= Root) of
                    true -> 0;
                    false -> nil
                end
            end,
            case (Kk =:= nil orelse Kk =:= []) of
                true -> Acc;
                false ->
                    [
                        case al_car(Acc) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Kk =< K) end,
                        case al_nth(1, Acc) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                (Kk >= K)
                        end
                    ]
            end end,
        [nil, nil],
        maps:keys(maps:get("facts", C, nil))
    ),
    case al_truthy(al_car(Lh)) of true -> al_nth(1, Lh); false -> nil end.

%% Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
%% Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
% -spec xct_eval_binop(xai_cfg_map(), string(), string(), list()) -> any().
xct_eval_binop(C, Op, Dst, Args) ->
    A = xct_opnd(C, al_nth(0, Args)),
    B = xct_opnd(C, al_nth(1, Args)),
    Narrow = (xct_ty_width(al_map_get_or(maps:get("tys", C, nil), Dst, "i64")) < 64),
    case (not al_truthy(xct_all_p([A, B]))) of
        true -> C;
        false -> case ((Op =:= "l.add") orelse (Op =:= "l.ptr.add")) of
            true -> case al_truthy(Narrow) of
                true -> xct_def(C, Dst, xct_data([A, B]));
                false ->
                    xct_def(
                        xct_off_alias(C, Dst, al_nth(0, Args), al_nth(1, Args), nil),
                        Dst,
                        xct_add_nn(C, al_nth(0, Args), A, al_nth(1, Args), B)
                    )
            end;
            false -> case (Op =:= "l.sub") of
                true -> case al_truthy(Narrow) of
                    true -> xct_def(C, Dst, xct_data([A, B]));
                    false -> xct_def(xct_off_alias(C, Dst, al_nth(0, Args), al_nth(1, Args), true), Dst, xct_addsub(A, B, true))
                end;
                false -> case (Op =:= "l.mul") of
                    true -> xct_def(
                        C,
                        Dst,
                        case al_truthy(Narrow) of
                            true -> xct_data([A, B]);
                            false -> xct_mul(A, B)
                        end
                    );
                    false -> case (Op =:= "l.and") of
                        true -> case al_truthy(Narrow) of
                            true -> xct_def(C, Dst, xct_data([A, B]));
                            false ->
                                xct_def(
                                    case (is_atom(al_nth(0, Args)) andalso
                                        (not al_null(al_nth(0, Args))) andalso
                                        al_truthy(xct_known_p(B)) andalso
                                        (xct_ko(B) =:= 7)) of
                                        true -> al_put(C, "cdefs", al_put(maps:get("cdefs", C, nil), ("t7:" ++ Dst), al_str(al_nth(0, Args))));
                                        false -> C
                                    end,
                                    Dst,
                                    xct_and(A, B)
                                )
                        end;
                        false -> case (Op =:= "l.or") of
                            true -> xct_def(
                                C,
                                Dst,
                                case al_truthy(Narrow) of
                                    true -> xct_data([A, B]);
                                    false -> xct_or(A, B)
                                end
                            );
                            false -> case (Op =:= "l.xor") of
                                true -> xct_def(
                                    C,
                                    Dst,
                                    case al_truthy(Narrow) of
                                        true -> xct_data([A, B]);
                                        false -> xct_xor(A, B)
                                    end
                                );
                                false -> case ((Op =:= "l.rotr32") andalso al_null(xct_imm(al_nth(1, Args))) andalso al_truthy(xct_s(B))) of
                                    true -> xct_def(
                                        xct_viol(C, (xct_where(C) ++ ": secret variable shift count in " ++ Op)),
                                        Dst,
                                        xct_data([A, B])
                                    );
                                    false -> case ((Op =:= "l.sdiv") orelse (Op =:= "l.udiv") orelse (Op =:= "l.srem") orelse (Op =:= "l.urem")) of
                                        true -> xct_def(
                                            case (al_truthy(xct_s(A)) orelse al_truthy(xct_s(B))) of
                                                true -> xct_viol(C, (xct_where(C) ++ ": secret operand to variable-latency " ++ Op));
                                                false -> C
                                            end,
                                            Dst,
                                            xct_data([A, B])
                                        );
                                        false -> xct_def(C, Dst, xct_data([A, B]))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided).
% -spec xct_eval_cmp(xai_cfg_map(), string(), string(), list()) -> any().
xct_eval_cmp(C, Op, Dst, Args) ->
    A = xct_opnd(C, al_nth(0, Args)),
    B = xct_opnd(C, al_nth(1, Args)),
    Va = xct_vn(C, al_nth(0, Args)),
    Vb = xct_vn(C, al_nth(1, Args)),
    case (not al_truthy(xct_all_p([A, B]))) of
        true -> C;
        false ->
            Same = ((not (Va =:= nil orelse Va =:= [])) andalso (Va =:= Vb)),
            C1 = case (is_atom(al_nth(0, Args)) andalso (not al_null(al_nth(0, Args)))) of
                true -> al_put(C, "cdefs", al_put(maps:get("cdefs", C, nil), Dst, [al_sub(Op, 2, al_len(Op)), al_str(al_nth(0, Args)), B, Va, A]));
                false -> C
            end,
            xct_def(C1, Dst, xct_bool_av(xct_cmp_decide(al_sub(Op, 2, al_len(Op)), A, B, Same), A, B))
    end.

%% Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
%% Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
%% l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
% -spec xct_eval_unop(xai_cfg_map(), string(), string(), list(), any()) -> any().
xct_eval_unop(C, Op, Dst, Args, Cls) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed " ++ Op ++ " (no operand)"));
        false ->
            LastP = ((Op =:= "l.zext") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "l.trunc") orelse
                (Op =:= "l.bitcast")),
            SrcOp = case al_truthy(LastP) of
                true -> xct_last(Args);
                false -> al_car(Args)
            end,
            A = xct_opnd(C, SrcOp),
            Dty = al_map_get_or(maps:get("tys", C, nil), Dst, "i64"),
            Dw = xct_ty_width(Dty),
            Narrow = (Dw < 64),
            case (A =:= nil orelse A =:= []) of
                true -> C;
                false -> case ((Op =:= "l.val.bits") orelse
                    (Op =:= "h.refine") orelse
                    (Op =:= "l.i64.to.ptr") orelse
                    (Op =:= "l.ptr.to.i64")) of
                    true -> xct_def(xct_loc_alias(C, Dst, xct_vn(C, SrcOp), xct_vn_local_p(C, SrcOp)), Dst, A);
                    false -> case (Op =:= "l.fix.word") of
                        true -> case (al_truthy(xct_fixnum_p(A)) orelse al_truthy(xav_air_clauses_has_attr_p(Cls, "tag0"))) of
                            true -> xct_def(xct_loc_alias(C, Dst, xct_vn(C, SrcOp), xct_vn_local_p(C, SrcOp)), Dst, A);
                            false ->
                                Pa = xct_po(A),
                                Npo = case (is_number(Pa) andalso (Pa >= 0)) of
                                    true -> al_wrap((Pa - (Pa band 7)));
                                    false -> nil
                                end,
                                R = xct_mk(
                                    xct_s(A),
                                    (xct_kz(A) bor 7),
                                    (xct_ko(A) band 65528),
                                    xct_hz(A),
                                    xct_fx(A),
                                    xct_mem_rs(A),
                                    nil
                                ),
                                xct_def(
                                    C,
                                    Dst,
                                    xct_with_po(
                                        case al_truthy(xct_nn(A)) of
                                            true -> xct_with_nn(R);
                                            false -> R
                                        end,
                                        Npo
                                    )
                                )
                        end;
                        false -> case (Op =:= "l.addr") of
                            true -> Pa_1 = xct_po(A),
                            Npo_1 = case (is_number(Pa_1) andalso (Pa_1 >= 0)) of
                                true -> al_wrap((Pa_1 - (Pa_1 band 7)));
                                false -> nil
                            end,
                            R_1 = xct_mk(
                                xct_s(A),
                                (xct_kz(A) bor 7),
                                (xct_ko(A) band 65528),
                                xct_hz(A),
                                xct_fx(A),
                                xct_mem_rs(A),
                                nil
                            ),
                            xct_def(
                                C,
                                Dst,
                                xct_with_po(
                                    case al_truthy(xct_nn(A)) of
                                        true -> xct_with_nn(R_1);
                                        false -> R_1
                                    end,
                                    Npo_1
                                )
                            );
                            false -> case (Op =:= "l.bitcast") of
                                true -> Tw = case (al_pairp(al_cdr(Args)) andalso al_pairp(al_car(Args))) of
                                    true -> xct_ty_width(xct_type_of(al_car(Args)));
                                    false -> 64
                                end,
                                case (al_truthy(Narrow) orelse (Tw < 64) orelse (Dty =:= "f64") orelse (Dty =:= "f32")) of
                                    true -> xct_def(C, Dst, xct_data([A]));
                                    false -> xct_def(xct_loc_alias(C, Dst, xct_vn(C, SrcOp), xct_vn_local_p(C, SrcOp)), Dst, A)
                                end;
                                false -> case (Op =:= "l.tag") of
                                    true -> Tg = case (xav_list_len(Args) =:= 2) of
                                        true -> xct_imm(al_nth(1, Args));
                                        false -> nil
                                    end,
                                    case ((Tg =:= nil orelse Tg =:= []) orelse (Tg < 1) orelse (Tg > 6)) of
                                        true -> xct_def(
                                            xct_viol(C, (xct_where(C) ++ ": invalid l.tag immediate (expected tag in 1..6, fail closed)")),
                                            Dst,
                                            xct_top()
                                        );
                                        false -> case ((xct_kz(A) band 7) =:= 7) of
                                            true -> xct_def(
                                                C,
                                                Dst,
                                                xct_with_po(
                                                    xct_mk(
                                                        xct_s(A),
                                                        ((xct_kz(A) band 65528) bor (Tg bxor 7)),
                                                        ((xct_ko(A) band 65528) bor Tg),
                                                        xct_hz(A),
                                                        nil,
                                                        xct_mem_rs(A),
                                                        nil
                                                    ),
                                                    xct_po_add(xct_po(A), Tg)
                                                )
                                            );
                                            false -> R_2 = xct_addsub(A, xct_const(Tg), nil),
                                            xct_def(C, Dst, xct_with_rs(R_2, xct_mem_rs(R_2), nil))
                                        end
                                    end;
                                    false -> case (Op =:= "l.zext") of
                                        true -> Sw = xct_ty_width(al_map_get_or(maps:get("tys", C, nil), al_str(SrcOp), "i64")),
                                        xct_def(
                                            C,
                                            Dst,
                                            case (al_truthy(Narrow) andalso (Sw >= Dw)) of
                                                true -> xct_data([A]);
                                                false -> xct_zext(A, Sw)
                                            end
                                        );
                                        false -> case (Op =:= "l.trunc") of
                                            true -> xct_def(C, Dst, xct_data([A]));
                                            false -> case (Op =:= "l.not") of
                                                true -> xct_def(
                                                    C,
                                                    Dst,
                                                    case al_truthy(Narrow) of
                                                        true -> xct_data([A]);
                                                        false -> xct_not(A)
                                                    end
                                                );
                                                false -> xct_def(C, Dst, xct_data([A]))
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

%% l.select is the constant-time conditional move: the result joins both arms and the condition taint.
% -spec xct_eval_select(xai_cfg_map(), string(), list()) -> any().
xct_eval_select(C, Dst, Args) ->
    Cc = xct_opnd(C, al_nth(0, Args)),
    A = xct_opnd(C, al_nth(1, Args)),
    B = xct_opnd(C, al_nth(2, Args)),
    case (not al_truthy(xct_all_p([Cc, A, B]))) of
        true -> C;
        false -> case (xct_b1_decide(Cc) =:= 1) of
            true -> xct_def(C, Dst, A);
            false -> case (xct_b1_decide(Cc) =:= 0) of
                true -> xct_def(C, Dst, B);
                false -> J = xct_join(A, B),
                xct_def(
                    C,
                    Dst,
                    xct_with_s(
                        J,
                        case xct_s(J) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xct_s(Cc) end
                    )
                )
            end
        end
    end.

%% Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
%% a secret size is a sink.
% -spec xct_eval_alloc(xai_cfg_map(), string(), string(), list()) -> any().
xct_eval_alloc(C, Op, Dst, Args) ->
    Sz = xct_opnd(C, al_nth(0, Args)),
    Site = (maps:get("fn", C, nil) ++ "@" ++ Dst),
    case (Sz =:= nil orelse Sz =:= []) of
        true -> C;
        false ->
            C1 = case al_truthy(xct_s(Sz)) of
                true -> xct_viol(C, (xct_where(C) ++ ": secret allocation size in " ++ Op));
                false -> C
            end,
            case (Op =:= "l.alloc.fill") of
                true -> xct_eval_alloc_fill(C1, Dst, Site, Args);
                false ->
                    Hdr = xct_opnd(C1, al_nth(1, Args)),
                    case (Hdr =:= nil orelse Hdr =:= []) of
                        true -> C1;
                        false ->
                            xct_def(
                                xct_fld_put(
                                    xct_fld_init(xct_rg_put(C1, Site, xct_store_taint(C1, Hdr), nil, nil, "obj"), Site, #{}),
                                    Site,
                                    0,
                                    Hdr
                                ),
                                Dst,
                                xct_with_po(xct_mk(nil, 7, 0, nil, nil, al_put(#{}, Site, true), nil), 0)
                            )
                    end
            end
    end.

%% l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v.
% -spec xct_eval_alloc_fill(xai_cfg_map(), string(), string(), list()) -> xai_cfg_map().
xct_eval_alloc_fill(C, Dst, Site, Args) ->
    Hdr = xct_opnd(C, al_nth(1, Args)),
    V = xct_opnd(C, al_nth(2, Args)),
    case (not al_truthy(xct_all_p([Hdr, V]))) of
        true -> C;
        false ->
            xct_def(
                xct_rg_put(C, Site, xct_s(Hdr), xct_store_taint(C, V), nil, "obj"),
                Dst,
                xct_with_po(xct_mk(nil, 7, 0, nil, nil, al_put(#{}, Site, true), nil), 0)
            )
    end.

%% Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency).
% -spec xct_eval_float(xai_cfg_map(), string(), list(), list()) -> any().
xct_eval_float(C, Op, Dsts, Args) ->
    Avs = xct_opnds(
        C,
        xav_list_fold(
            fun(Acc, X) -> case ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "type")) of
                    true -> Acc;
                    false -> al_cons(X, Acc)
                end end,
            nil,
            Args
        )
    ),
    case (not al_truthy(xct_all_p(Avs))) of
        true -> C;
        false ->
            R = xct_data(Avs),
            xct_def_dsts(
                case al_truthy(xct_s(R)) of
                    true -> xct_viol(C, (xct_where(C) ++ ": secret operand to floating-point " ++ Op));
                    false -> C
                end,
                Dsts,
                R
            )
    end.

%% Op-name predicates used by the instruction dispatcher.
% -spec xct_load_op_p(string()) -> boolean().
xct_load_op_p(Op) ->
    ((Op =:= "l.load") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.load.sc")).

%% Store ops handled by xct-eval-store.
% -spec xct_store_op_p(string()) -> boolean().
xct_store_op_p(Op) ->
    ((Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.store.wb") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.store.sc")).

%% Comparison ops handled by xct-eval-cmp.
% -spec xct_cmp_op_p(string()) -> boolean().
xct_cmp_op_p(Op) ->
    ((Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge")).

%% Floating-point ops handled by xct-eval-float.
% -spec xct_float_op_p(string()) -> boolean().
xct_float_op_p(Op) ->
    ((Op =:= "l.fadd") orelse
        (Op =:= "l.fsub") orelse
        (Op =:= "l.fmul") orelse
        (Op =:= "l.fdiv") orelse
        (Op =:= "l.fsqrt") orelse
        (Op =:= "l.ffloor") orelse
        (Op =:= "l.fceil") orelse
        (Op =:= "l.ftrunc") orelse
        (Op =:= "l.fma") orelse
        (Op =:= "l.fmsub") orelse
        (Op =:= "l.fmin") orelse
        (Op =:= "l.fmax") orelse
        (Op =:= "l.fcmp") orelse
        (Op =:= "l.cvt.i64.f64") orelse
        (Op =:= "l.cvt.f64.i64") orelse
        (Op =:= "l.cvt.f32.f64") orelse
        (Op =:= "l.cvt.f64.f32")).

%% Data-flow-only unary ops handled by xct-eval-unop.
% -spec xct_unop_p(string()) -> boolean().
xct_unop_p(Op) ->
    ((Op =:= "l.val.bits") orelse
        (Op =:= "l.fix.word") orelse
        (Op =:= "h.refine") orelse
        (Op =:= "l.addr") orelse
        (Op =:= "l.bitcast") orelse
        (Op =:= "l.i64.to.ptr") orelse
        (Op =:= "l.ptr.to.i64") orelse
        (Op =:= "l.tag") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.not") orelse
        (Op =:= "l.neg") orelse
        (Op =:= "l.popcnt") orelse
        (Op =:= "l.clz") orelse
        (Op =:= "l.ctz") orelse
        (Op =:= "l.bswap")).

%% Binary ops handled by xct-eval-binop.
% -spec xct_binop_p(string()) -> boolean().
xct_binop_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.sdiv") orelse
        (Op =:= "l.udiv") orelse
        (Op =:= "l.srem") orelse
        (Op =:= "l.urem") orelse
        (Op =:= "l.mulh") orelse
        (Op =:= "l.umulh") orelse
        (Op =:= "l.rotr32") orelse
        (Op =:= "l.ptr.add") orelse
        (Op =:= "l.add.ovf") orelse
        (Op =:= "l.sub.ovf") orelse
        (Op =:= "l.mul.ovf") orelse
        (Op =:= "l.add.c") orelse
        (Op =:= "l.sub.c")).

%% h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
%% when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
%% public pointers into constant data.
% -spec xct_eval_hconst(xai_cfg_map(), string(), list()) -> any().
xct_eval_hconst(C, Dst, Args) ->
    X = al_car(Args),
    xct_def(
        C,
        Dst,
        case ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "i")) of
            true -> xct_hconst_int(al_nth(1, X));
            false -> case ((is_list(X) andalso X =/= []) andalso (xav_air_id(al_car(X)) =:= "str")) of
                true -> xct_ptr_av("cstr", "str");
                false -> xct_ptr_av("const", "obj")
            end
        end
    ).

%% Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer).
xct_hconst_int(N) ->
    case (not al_truthy(xct_fix_p(N))) of
        true -> xct_ptr_av("const", "obj");
        false -> case al_truthy(xct_fix_p((N * 8))) of
            true -> xct_const((N * 8));
            false -> xct_mk(nil, 7, 0, nil, nil, nil, nil)
        end
    end.

%% Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed.
% -spec xct_eval_inst(xai_cfg_map(), any()) -> xai_cfg_map().
xct_eval_inst(C, Ins) ->
    Dsts = al_nth(0, Ins),
    Op = al_nth(1, Ins),
    Args = al_nth(2, Ins),
    Dst = case (Dsts =:= nil orelse Dsts =:= []) of
        true -> "";
        false -> al_car(al_car(Dsts))
    end,
    C_1 = case (Dsts =:= nil orelse Dsts =:= []) of
        true -> C;
        false -> al_put(C, "tys", al_put(maps:get("tys", C, nil), Dst, al_cdr(al_car(Dsts))))
    end,
    case (Op =:= "h.const") of
        true -> xct_eval_hconst(C_1, Dst, Args);
        false -> case al_truthy(xct_load_op_p(Op)) of
            true -> xct_eval_load(C_1, Op, Dsts, Args);
            false -> case al_truthy(xct_store_op_p(Op)) of
                true -> xct_eval_store(C_1, Op, Args);
                false -> case ((Op =:= "l.shl") orelse (Op =:= "l.shr") orelse (Op =:= "l.sar")) of
                    true -> xct_eval_shift(C_1, Op, Dst, Args);
                    false -> case al_truthy(xct_binop_p(Op)) of
                        true -> case (xav_list_len(Dsts) > 1) of
                            true -> xct_eval_multi(C_1, Op, Dsts, Args);
                            false -> xct_eval_binop(C_1, Op, Dst, Args)
                        end;
                        false -> case al_truthy(xct_cmp_op_p(Op)) of
                            true -> xct_eval_cmp(C_1, Op, Dst, Args);
                            false -> case al_truthy(xct_unop_p(Op)) of
                                true -> xct_eval_unop(C_1, Op, Dst, Args, al_nth(3, Ins));
                                false -> case (Op =:= "l.select") of
                                    true -> xct_eval_select(C_1, Dst, Args);
                                    false -> case ((Op =:= "l.alloc") orelse (Op =:= "l.alloc.fill")) of
                                        true -> xct_eval_alloc(C_1, Op, Dst, Args);
                                        false -> case (Op =:= "l.alloca") of
                                            true -> xct_eval_alloca(C_1, Dst, Args);
                                            false -> case (Op =:= "v.load") of
                                                true -> xct_eval_vload(C_1, Dsts, Args);
                                                false -> case (Op =:= "v.store") of
                                                    true -> xct_eval_vstore(C_1, Args);
                                                    false -> case (Op =:= "call.ext.raw") of
                                                        true -> xct_eval_ext_raw(C_1, Dsts, Args);
                                                        false -> case al_truthy(xct_float_op_p(Op)) of
                                                            true -> xct_eval_float(C_1, Op, Dsts, Args);
                                                            false -> case (Op =:= "l.tc.load") of
                                                                true -> xct_def_dsts(
                                                                    C_1,
                                                                    Dsts,
                                                                    case al_truthy(maps:get("unkst", C_1, nil)) of
                                                                        true -> xct_top();
                                                                        false -> xct_pub()
                                                                    end
                                                                );
                                                                false -> case ((Op =:= "l.cycles") orelse (Op =:= "l.cpu.has")) of
                                                                    true -> xct_def_dsts(C_1, Dsts, xct_pub());
                                                                    false -> case ((Op =:= "l.fence") orelse (Op =:= "l.spin-hint")) of
                                                                        true -> C_1;
                                                                        false -> case (Op =:= "l.tc.store") of
                                                                            true -> xct_eval_tcstore(C_1, Args);
                                                                            false -> case ((Op =:= "l.memcpy") orelse (Op =:= "l.memset")) of
                                                                                true -> xct_eval_mem(C_1, Op, Args);
                                                                                false -> case (Op =:= "l.sym.addr") of
                                                                                    true -> xct_def(C_1, Dst, xct_ptr_av(("g:" ++ al_str(xct_sym_name(al_car(Args)))), "obj"));
                                                                                    false -> case ((Op =:= "call") orelse (Op =:= "call.rt")) of
                                                                                        true -> xct_eval_call(C_1, Op, Dsts, Args);
                                                                                        false -> xct_viol(C_1, (xct_where(C_1) ++ ": unmodeled AIR-L opcode " ++ Op ++ " (fail closed)"))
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

%% True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64.
% -spec xct_fix_mul_no_ovf_p(any(), any()) -> boolean().
xct_fix_mul_no_ovf_p(A, B) ->
    case al_truthy(xct_fx(A)) of
        true ->
            case al_truthy(xct_known_p(B)) of
                true ->
                    ((xct_ko(B) >= 0) andalso (xct_ko(B) =< 8));
                false -> nil
            end;
        false -> nil
    end.

%% Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
%% (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
% -spec xct_eval_multi(xai_cfg_map(), string(), list(), list()) -> any().
xct_eval_multi(C, Op, Dsts, Args) ->
    Avs = xct_opnds(C, Args),
    case (not al_truthy(xct_all_p(Avs))) of
        true -> C;
        false -> case ((Op =:= "l.mul.ovf") andalso
            (xav_list_len(Dsts) =:= 2) andalso
            (xav_list_len(Avs) =:= 2) andalso
            (al_truthy(xct_fix_mul_no_ovf_p(al_nth(0, Avs), al_nth(1, Avs))) orelse
                al_truthy(xct_fix_mul_no_ovf_p(al_nth(1, Avs), al_nth(0, Avs))))) of
            true -> A = al_nth(0, Avs),
            B = al_nth(1, Avs),
            Prod = case (al_truthy(xct_known_p(B)) andalso (xct_ko(B) =:= 8)) of
                true -> xct_shl_k(A, 3);
                false -> case (al_truthy(xct_known_p(A)) andalso (xct_ko(A) =:= 8)) of
                    true -> xct_shl_k(B, 3);
                    false -> xct_mul(A, B)
                end
            end,
            C1 = xct_def(C, al_car(al_nth(0, Dsts)), Prod),
            xct_def(C1, al_car(al_nth(1, Dsts)), xct_const(0));
            false -> xct_def_dsts(C, Dsts, xct_data(Avs))
        end
    end.

%% A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed.
% -spec xct_eval_tcstore(xai_cfg_map(), list()) -> any().
xct_eval_tcstore(C, Args) ->
    V = xct_opnd(C, xct_last(Args)),
    case ((not (V =:= nil orelse V =:= [])) andalso al_truthy(xct_store_taint(C, V))) of
        true -> xct_viol(C, (xct_where(C) ++ ": secret store into the thread control block"));
        false -> C
    end.

%% memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions.
% -spec xct_eval_mem(xai_cfg_map(), string(), list()) -> any().
xct_eval_mem(C, Op, Args) ->
    D = xct_opnd(C, al_nth(0, Args)),
    Sv = xct_opnd(C, al_nth(1, Args)),
    N = xct_opnd(C, al_nth(2, Args)),
    case (not al_truthy(xct_all_p([D, Sv, N]))) of
        true -> C;
        false ->
            C1 = case (al_truthy(xct_s(D)) orelse
                al_truthy(xct_s(N)) orelse
                ((Op =:= "l.memcpy") andalso al_truthy(xct_s(Sv)))) of
                true -> xct_viol(C, (xct_where(C) ++ ": secret pointer or length in " ++ Op));
                false -> C
            end,
            S = case (Op =:= "l.memcpy") of
                true ->
                    {values, Rs, Rfx} = xct_rg_read_loop(C1, xct_base_ids(Sv), nil, nil, true),
                    Rs;
                false -> xct_s(Sv)
            end,
            xct_rg_write_loop(C1, xct_base_ids(D), nil, S, nil)
    end.

%% Name string of a (sym NAME) operand, or nil.
xct_sym_name(X) ->
    case ((is_list(X) andalso X =/= []) andalso
        (xav_air_id(al_car(X)) =:= "sym") andalso
        al_pairp(al_cdr(X))) of
        true -> xav_air_id(al_nth(1, X));
        false -> nil
    end.

%% Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c.
% -spec xct_eval_call(xai_cfg_map(), string(), list(), list()) -> any().
xct_eval_call(C, Op, Dsts, Args) ->
    {values, C2, R} = xct_do_call(
        C,
        Op,
        Args,
        case (Dsts =:= nil orelse Dsts =:= []) of
            true -> "";
            false -> al_car(al_car(Dsts))
        end
    ),
    xct_def_dsts(C2, Dsts, R).

%% Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
%% A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
%% stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
% -spec xct_do_call(xai_cfg_map(), string(), list(), string()) -> any().
xct_do_call(C, Op, Args, Dst) ->
    Name = xct_sym_name(al_car(Args)),
    Avs = xct_opnds(C, al_cdr(Args)),
    Where = xct_where(C),
    case (not al_truthy(xct_all_p(Avs))) of
        true -> {values, C, nil};
        false -> case (Name =:= nil orelse Name =:= []) of
            true -> {values, xct_viol(C, (Where ++ ": indirect call (unaudited control transfer)")), xct_top()};
            false -> case (((Op =:= "call") orelse
                    (Op =:= "tailcall") orelse
                    (al_truthy(maps:get("rt-mode", C, nil)) andalso
                        ((Op =:= "call.rt") orelse (Op =:= "tailcall.rt")))) andalso
                maps:is_key(Name, maps:get("fns", C, nil))) of
                true -> xct_call_fn(C, Name, Avs);
                false -> case (Name =:= "rt_x64_wr_slow") of
                    true -> {values, xct_viol(C, (Where ++ ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)")), xct_top()};
                    false -> {values, C2, R, Handled} = xct_rt_apply(C, Name, Avs, (maps:get("fn", C, nil) ++ "@" ++ Dst), Where),
                    case al_truthy(Handled) of
                        true -> {values, C2, R};
                        false -> case al_truthy(xav_list_any_p(fun(V) -> xct_reach_secret_p(C2, V) end, Avs)) of
                            true -> {values, xct_viol(C2, (Where ++ ": call to non-CT-summarized function " ++ Name ++ " with secret input")), R};
                            false -> {values, xav_list_fold(fun(Acc, Id) -> xct_fld_kill(Acc, Id) end, C2, maps:keys(maps:get("fld", C2, nil))), R}
                        end
                    end
                end
            end
        end
    end.

%% Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
%% not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
%% value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
% -spec xct_edge(xai_cfg_map(), string(), list(), list()) -> xai_cfg_map().
xct_edge(C, Bname, Argforms, Extra) ->
    B = maps:get(Bname, al_at(maps:get("pf", C, nil), 3), nil),
    Avs = xct_opnds(C, Argforms),
    case (B =:= nil orelse B =:= []) of
        true -> xct_viol(C, (xct_where(C) ++ ": edge to unknown block " ++ Bname));
        false -> case (not al_truthy(xct_all_p(Avs))) of
            true -> C;
            false -> case (not (xav_list_len(Avs) =:= xav_list_len(al_at(B, 1)))) of
                true -> xct_viol(C, (xct_where(C) ++ ": block argument count mismatch for " ++ Bname));
                false -> Ps = xav_list_fold(fun(Acc, P) -> al_put(Acc, P, true) end, #{}, al_at(B, 1)),
                Cx = al_put(C, "facts", xav_list_fold(fun(Acc_1, N) -> al_put(Acc_1, N, true) end, maps:get("facts", C, nil), Extra)),
                Nn = xct_param_nn(Cx, al_at(B, 1), Argforms, Avs, nil),
                Ex = xav_list_fold(
                    fun(Acc_2, K) -> case al_truthy(xct_fact_redef_p(Ps, K)) of
                            true -> Acc_2;
                            false -> al_cons(K, Acc_2)
                        end end,
                    nil,
                    Extra
                ),
                C1 = xct_bind_params(xct_edge_facts(C, Bname, (Ex ++ Nn), Ps), al_at(B, 1), Avs),
                Reach = maps:get("reach", C1, nil),
                case maps:is_key(Bname, Reach) of
                    true -> C1;
                    false -> al_put(al_put(C1, "reach", al_put(Reach, Bname, true)), "chg", true)
                end
            end
        end
    end.

%% Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets).
% -spec xct_param_nn(xai_cfg_map(), list(), list(), list(), list()) -> list().
xct_param_nn(C, Ps, Args, Avs, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> Acc;
        false ->
            xct_param_nn(
                C,
                al_cdr(Ps),
                al_cdr(Args),
                al_cdr(Avs),
                case al_truthy(xct_idx_nn_p(C, al_car(Args), al_car(Avs))) of
                    true -> al_cons(al_car(Ps), Acc);
                    false -> Acc
                end
            )
    end.

%% Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
%% the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
%% (absent = not yet reached).
% -spec xct_edge_facts(xai_cfg_map(), string(), list(), xct_amap()) -> xai_cfg_map().
xct_edge_facts(C, Bname, Extra, Ps) ->
    Kept = xav_list_fold(
        fun(Acc, K) -> case al_truthy(xct_fact_redef_p(Ps, K)) of
                true -> Acc;
                false -> al_put(Acc, K, true)
            end end,
        #{},
        maps:keys(maps:get("facts", C, nil))
    ),
    Out = xav_list_fold(fun(Acc_1, N) -> al_put(Acc_1, N, true) end, Kept, Extra),
    Old = maps:get(Bname, maps:get("bfacts", C, nil), nil),
    Nf = case (Old =:= nil orelse Old =:= []) of
        true -> Out;
        false ->
            xav_list_fold(
                fun(Acc_2, K_1) -> case maps:is_key(K_1, Out) of
                        true -> al_put(Acc_2, K_1, true);
                        false -> Acc_2
                    end end,
                #{},
                maps:keys(Old)
            )
    end,
    case ((not (Old =:= nil orelse Old =:= [])) andalso
        (xav_list_len(maps:keys(Old)) =:= xav_list_len(maps:keys(Nf)))) of
        true -> C;
        false -> al_put(al_put(C, "bfacts", al_put(maps:get("bfacts", C, nil), Bname, Nf)), "chg", true)
    end.

%% Join each argument into its block parameter.
% -spec xct_bind_params(xai_cfg_map(), list(), list()) -> xai_cfg_map().
xct_bind_params(C, Ps, Avs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> C;
        false -> xct_bind_params(xct_def(C, al_car(Ps), al_car(Avs)), al_cdr(Ps), al_cdr(Avs))
    end.

%% True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
%% a secret branch into such tails only selects the declassified return value.
% -spec xct_result_tail_p(xai_cfg_map(), string(), integer()) -> boolean().
xct_result_tail_p(C, Bname, Depth) ->
    B = maps:get(Bname, al_at(maps:get("pf", C, nil), 3), nil),
    case (not (B =:= nil orelse B =:= [])) of
        true ->
            case (Depth < 4) of
                true ->
                    case al_truthy(xav_list_all_p(fun(Ins) -> (al_nth(1, Ins) =:= "h.const") end, al_at(B, 2))) of
                        true ->
                            begin
                                Tm = al_at(B, 3),
                                case (al_nth(1, Tm) =:= "ret") of
                                    true -> true;
                                    false -> case (al_nth(1, Tm) =:= "jump") of
                                        true -> xct_result_tail_p(C, xav_air_id(al_car(al_nth(2, Tm))), al_wrap((Depth + 1)));
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
%% result is declassified and both targets are pure result-selection tails.
% -spec xct_eval_br(xai_cfg_map(), list()) -> xai_cfg_map().
xct_eval_br(C, Args) ->
    Cv = xct_opnd(C, al_nth(0, Args)),
    {values, Ok1, R1, E1} = xav_air_parse_blk_ref(al_nth(1, Args)),
    {values, Ok2, R2, E2} = xav_air_parse_blk_ref(al_nth(2, Args)),
    case ((Ok1 =:= nil orelse Ok1 =:= []) orelse (Ok2 =:= nil orelse Ok2 =:= [])) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed br"));
        false -> case (Cv =:= nil orelse Cv =:= []) of
            true -> C;
            false -> D = xct_b1_decide(Cv),
            Sel = case al_truthy(xct_declass_p(C, maps:get("fn", C, nil))) of
                true ->
                    case al_truthy(xct_result_tail_p(C, al_car(R1), 0)) of
                        true ->
                            xct_result_tail_p(C, al_car(R2), 0);
                        false -> nil
                    end;
                false -> nil
            end,
            C1 = case ((D < 0) andalso al_truthy(xct_s(Cv)) andalso (not al_truthy(Sel))) of
                true -> xct_viol(C, (xct_where(C) ++ ": secret branch condition (br " ++ al_str(al_nth(0, Args)) ++ ")"));
                false -> C
            end,
            Fs = xct_br_facts(C, al_nth(0, Args)),
            C2 = case (D =:= 0) of
                true -> C1;
                false -> xct_edge(C1, al_car(R1), al_cdr(R1), al_car(Fs))
            end,
            case (D =:= 1) of
                true -> C2;
                false -> xct_edge(C2, al_car(R2), al_cdr(R2), al_cdr(Fs))
            end
        end
    end.

%% Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
%% 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
% -spec xct_sh3_ub_facts(xai_cfg_map(), string(), any()) -> list().
xct_sh3_ub_facts(C, Nm, Va) ->
    Cdefs = maps:get("cdefs", C, nil),
    Sh = case maps:get(("sh3u:" ++ Nm), Cdefs, nil) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Va =:= nil orelse Va =:= []) of
                true -> nil;
                false -> maps:get(("sh3u:" ++ Va), Cdefs, nil)
            end
    end,
    case (Sh =:= nil orelse Sh =:= []) of
        true -> nil;
        false ->
            Xnm = al_nth(0, Sh),
            Xvn = al_nth(1, Sh),
            Ov = xct_tag0_refine(C, Xnm, maps:get(Xnm, maps:get("vals", C, nil), nil)),
            case ((not (Ov =:= nil orelse Ov =:= [])) andalso
                (not al_truthy(xct_s(Ov))) andalso
                al_truthy(xct_scalar_p(Ov)) andalso
                al_truthy(xct_nn(Ov)) andalso
                al_truthy(xct_fx(Ov))) of
                true ->
                    case ((not (Xvn =:= nil orelse Xvn =:= [])) andalso (not (Xvn =:= Xnm))) of
                        true ->
                            Vv = xct_tag0_refine(C, Xvn, maps:get(Xvn, maps:get("vals", C, nil), nil)),
                            case ((Vv =:= nil orelse Vv =:= []) orelse
                                ((not al_truthy(xct_s(Vv))) andalso
                                    al_truthy(xct_scalar_p(Vv)) andalso
                                    al_truthy(xct_nn(Vv)) andalso
                                    al_truthy(xct_fx(Vv)))) of
                                true -> [("ub:" ++ Xnm), ("ub:" ++ Xvn)];
                                false -> [("ub:" ++ Xnm)]
                            end;
                        false -> [("ub:" ++ Xnm)]
                    end;
                false -> nil
            end
    end.

%% Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
%% non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
%% failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
%% block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
%% t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
% -spec xct_br_facts(xai_cfg_map(), any()) -> {list(), list()}.
xct_br_facts(C, CondX) ->
    D = case (is_atom(CondX) andalso
        (not (CondX =:= nil orelse CondX =:= [])) andalso
        maps:is_key(al_str(CondX), maps:get("bdefs", C, nil))) of
        true -> maps:get(al_str(CondX), maps:get("cdefs", C, nil), nil);
        false -> nil
    end,
    case (D =:= nil orelse D =:= []) of
        true -> [nil];
        false ->
            Nm = al_nth(1, D),
            B = al_nth(2, D),
            Va = al_nth(3, D),
            A = al_nth(4, D),
            Both = fun(Pfx) -> case ((not (Va =:= nil orelse Va =:= [])) andalso (not (Va =:= Nm))) of
                    true -> [(Pfx ++ Nm), (Pfx ++ Va)];
                    false -> [(Pfx ++ Nm)]
                end end,
            Ubs = fun() -> (Both("ub:") ++ xct_sh3_ub_facts(C, Nm, Va)) end,
            Ufx = fun() -> case ((not al_truthy(xct_s(B))) andalso
                    al_truthy(xct_scalar_p(B)) andalso
                    al_truthy(xct_fx(B)) andalso
                    (not al_truthy(xct_s(A))) andalso
                    al_truthy(xct_scalar_p(A))) of
                    true -> (Both("") ++ Both("fx:"));
                    false -> Both("")
                end end,
            case ((al_car(D) =:= "eq") andalso
                al_truthy(xct_known_p(B)) andalso
                (xct_ko(B) =:= 0) andalso
                maps:is_key(("t7:" ++ Nm), maps:get("cdefs", C, nil))) of
                true -> [[("t0:" ++ maps:get(("t7:" ++ Nm), maps:get("cdefs", C, nil), nil))]];
                false -> case (not al_truthy(xct_nn(B))) of
                    true -> [nil];
                    false -> case ((al_car(D) =:= "ult") orelse (al_car(D) =:= "ule")) of
                        true -> [Ufx()];
                        false -> case ((al_car(D) =:= "uge") orelse (al_car(D) =:= "ugt")) of
                            true -> al_cons(nil, Ufx());
                            false -> case (not ((al_truthy(xct_known_p(B)) orelse al_truthy(xct_hz(B))) andalso
                                (not al_truthy(xct_s(B))) andalso
                                al_truthy(xct_scalar_p(B)) andalso
                                (not al_truthy(xct_s(A))) andalso
                                al_truthy(xct_scalar_p(A)))) of
                                true -> [nil];
                                false -> case ((al_car(D) =:= "lt") orelse (al_car(D) =:= "le")) of
                                    true -> al_cons(Ubs(), Both(""));
                                    false -> case ((al_car(D) =:= "ge") orelse (al_car(D) =:= "gt")) of
                                        true -> al_cons(Both(""), Ubs());
                                        false -> [nil]
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable.
% -spec xct_eval_switch(xai_cfg_map(), any()) -> xai_cfg_map().
xct_eval_switch(C, Term) ->
    V = xct_opnd(C, al_nth(0, al_nth(2, Term))),
    {values, Ok, Tgts, Vs, Err} = xav_air_term_info(Term),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed switch: " ++ Err));
        false -> case (V =:= nil orelse V =:= []) of
            true -> C;
            false -> xav_list_fold(
                fun(Acc, Tg) -> xct_edge(Acc, al_car(Tg), al_cdr(Tg), nil) end,
                case al_truthy(xct_s(V)) of
                    true -> xct_viol(C, (xct_where(C) ++ ": secret switch scrutinee (jump table index)"));
                    false -> C
                end,
                Tgts
            )
        end
    end.

%% Join a returned value into the function result.
% -spec xct_add_ret(xai_cfg_map(), any()) -> xai_cfg_map().
xct_add_ret(C, R) ->
    case (R =:= nil orelse R =:= []) of
        true -> C;
        false ->
            Old = maps:get("ret", C, nil),
            Nv = xct_join(Old, R),
            case ((not (Old =:= nil orelse Old =:= [])) andalso al_truthy(xct_same_p(Old, Nv))) of
                true -> C;
                false -> al_put(al_put(C, "ret", Nv), "chg", true)
            end
    end.

%% Evaluate a block terminator.
% -spec xct_eval_term(xai_cfg_map(), any()) -> xai_cfg_map().
xct_eval_term(C, Term) ->
    Op = al_nth(1, Term),
    Args = al_nth(2, Term),
    case (Op =:= "jump") of
        true -> xct_edge(C, xav_air_id(al_car(Args)), al_cdr(Args), nil);
        false -> case (Op =:= "br") of
            true -> xct_eval_br(C, Args);
            false -> case (Op =:= "switch") of
                true -> xct_eval_switch(C, Term);
                false -> case (Op =:= "ret") of
                    true -> Avs = xct_opnds(C, Args),
                    case al_truthy(xct_all_p(Avs)) of
                        true ->
                            xct_add_ret(
                                C,
                                case (Avs =:= nil orelse Avs =:= []) of
                                    true -> xct_const(0);
                                    false -> xav_list_fold(fun(Acc, V) -> xct_join(Acc, V) end, nil, Avs)
                                end
                            );
                        false -> C
                    end;
                    false -> case ((Op =:= "tailcall") orelse (Op =:= "tailcall.rt")) of
                        true -> {values, C2, R} = xct_do_call(
                            C,
                            case (Op =:= "tailcall") of
                                true -> "call";
                                false -> "call.rt"
                            end,
                            Args,
                            "tail"
                        ),
                        xct_add_ret(C2, R);
                        false -> case (Op =:= "trap") of
                            true -> case al_truthy(xav_list_any_p(
                                fun(V_1) -> case (not (V_1 =:= nil orelse V_1 =:= [])) of true -> xct_s(V_1); false -> nil end end,
                                xct_opnds(C, al_cdr(Args))
                            )) of
                                true -> xct_viol(C, (xct_where(C) ++ ": secret payload passed to trap"));
                                false -> C
                            end;
                            false -> case (Op =:= "unreachable") of
                                true -> C;
                                false -> xct_viol(C, (xct_where(C) ++ ": unmodeled terminator " ++ Op ++ " (fail closed)"))
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines.
% -spec xct_fact_redef_p(xct_amap(), string()) -> boolean().
xct_fact_redef_p(Defs, K) ->
    K1 = case (al_truthy(xav_str_starts_with_p(K, "ub:")) orelse
        al_truthy(xav_str_starts_with_p(K, "t0:")) orelse
        al_truthy(xav_str_starts_with_p(K, "fx:"))) of
        true -> al_sub(K, 3, al_len(K));
        false -> K
    end,
    AtI = string_find(K1, "@+", 0),
    (maps:is_key(K, Defs) orelse
        maps:is_key(K1, Defs) orelse
        ((AtI >= 0) andalso maps:is_key(al_sub(K1, 0, AtI), Defs))).

%% Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
%% (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
% -spec xct_run_block(xai_cfg_map(), any()) -> xai_cfg_map().
xct_run_block(C, B) ->
    Defs = xav_list_fold(
        fun(Acc, Ins) -> xav_list_fold(fun(A2, D) -> al_put(A2, al_car(D), true) end, Acc, al_nth(0, Ins)) end,
        #{},
        al_at(B, 2)
    ),
    Inf = al_map_get_or(maps:get("bfacts", C, nil), al_at(B, 0), #{}),
    Facts = xav_list_fold(
        fun(Acc_1, K) -> case al_truthy(xct_fact_redef_p(Defs, K)) of
                true -> Acc_1;
                false -> al_put(Acc_1, K, true)
            end end,
        #{},
        maps:keys(Inf)
    ),
    C1 = al_put(al_put(al_put(al_put(C, "blk", al_at(B, 0)), "bdefs", Defs), "facts", Facts), "cdefs", #{}),
    xct_eval_term(
        xav_list_fold(fun(Acc_2, Ins_1) -> xct_eval_inst(Acc_2, Ins_1) end, C1, al_at(B, 2)),
        al_at(B, 3)
    ).

%% One round-robin pass over the reached blocks; a store change also counts as a change.
% -spec xct_pass(xai_cfg_map()) -> xai_cfg_map().
xct_pass(C) ->
    Sv = al_map_get_or(C, "sver", 0),
    C1 = xav_list_fold(
        fun(Acc, B) -> case maps:is_key(al_at(B, 0), maps:get("reach", Acc, nil)) of
                true -> xct_run_block(Acc, B);
                false -> Acc
            end end,
        al_put(C, "chg", nil),
        al_at(maps:get("pf", C, nil), 2)
    ),
    case (Sv =:= al_map_get_or(C1, "sver", 0)) of
        true -> C1;
        false -> al_put(C1, "chg", true)
    end.

%% Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation).
% -spec xct_fix_loop(xai_cfg_map(), integer()) -> xai_cfg_map().
xct_fix_loop(C, N) ->
    C1 = xct_pass(C),
    case (not al_truthy(maps:get("chg", C1, nil))) of
        true -> C1;
        false -> case (N > 400) of
            true -> xct_viol(
                al_put(C1, "check", true),
                ("[A] " ++ maps:get("fn", C, nil) ++ ": taint fixpoint did not converge (fail closed)")
            );
            false -> xct_fix_loop(C1, al_wrap((N + 1)))
        end
    end.

%% Keys of the per-function analysis frame saved around nested calls.
% -spec xct_frame_keys() -> xai_str_list().
xct_frame_keys() ->
    [
        "fn",
        "blk",
        "vals",
        "reach",
        "ret",
        "chg",
        "loc",
        "tys",
        "pf",
        "check",
        "bfacts",
        "facts",
        "bdefs",
        "cdefs"
    ].

%% Copy the frame keys from src into dst.
% -spec xct_copy_keys(xai_cfg_map(), xai_cfg_map(), xai_str_list()) -> xai_cfg_map().
xct_copy_keys(Dst, Src, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xct_copy_keys(al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)), Src, al_cdr(Ks))
    end.

%% Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret).
% -spec xct_run_fn(xai_cfg_map(), any(), list()) -> any().
xct_run_fn(C, Pf, Avs) ->
    Entry = al_car(al_at(Pf, 2)),
    C0 = xct_copy_keys(#{}, C, xct_frame_keys()),
    C1 = al_put(al_put(al_put(al_put(al_put(C, "fn", al_at(Pf, 0)), "pf", Pf), "ret", nil), "loc", #{}), "tys", #{}),
    C2 = al_put(al_put(al_put(al_put(C1, "vals", #{}), "reach", al_put(#{}, al_at(Entry, 0), true)), "check", nil), "bfacts", al_put(#{}, al_at(Entry, 0), #{})),
    case (not (xav_list_len(Avs) =:= xav_list_len(al_at(Entry, 1)))) of
        true ->
            {values, xct_copy_keys(
    xct_viol(al_put(C2, "check", true), ("[A] " ++ al_at(Pf, 0) ++ ": argument count mismatch")),
    C0,
    xct_frame_keys()
), xct_top()};
        false ->
            C3 = xct_fix_loop(xct_bind_params(C2, al_at(Entry, 1), Avs), 0),
            C4 = xct_pass(al_put(C3, "check", true)),
            R = maps:get("ret", C4, nil),
            {values, xct_copy_keys(C4, C0, xct_frame_keys()), R}
    end.

%% Parsed record of module function name (cached); an unparsable body yields its error string.
% -spec xct_get_parsed(xai_cfg_map(), string()) -> any().
xct_get_parsed(C, Name) ->
    Hit = maps:get(Name, maps:get("pfs", C, nil), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> {values, C, Hit};
        false ->
            Pf = xct_parse_func(maps:get(Name, maps:get("fns", C, nil), nil)),
            {values, al_put(C, "pfs", al_put(maps:get("pfs", C, nil), Name, Pf)), Pf}
    end.

%% Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
%% once a function has many contexts, bounding recursion: the widened values range over a finite set.
xct_widen(V) ->
    P = xct_po(V),
    R = xct_mk(xct_s(V), (xct_kz(V) band 7), (xct_ko(V) band 7), xct_hz(V), xct_fx(V), xct_rs(V), xct_so(V)),
    xct_with_po(
        case al_truthy(xct_nn(V)) of
            true -> xct_with_nn(R);
            false -> R
        end,
        case (is_number(P) andalso (P >= 0) andalso (P < 8)) of
            true -> P;
            false -> nil
        end
    ).

%% Serialize an argument list into a context key suffix.
% -spec xct_ser_list(list()) -> string().
xct_ser_list(Avs) ->
    xav_list_fold(fun(Acc, V) -> (Acc ++ "," ++ xct_ser(V)) end, "", Avs).

%% Interprocedural call of module function name: per-round memoized by context; a context already on the call
%% stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
% -spec xct_call_fn(xai_cfg_map(), string(), list()) -> any().
xct_call_fn(C, Name, Avs0) ->
    N = al_map_get_or(maps:get("nctx", C, nil), Name, 0),
    Avs = case (N >= 16) of
        true -> lists:reverse(xav_list_fold(fun(Acc, V) -> al_cons(xct_widen(V), Acc) end, nil, Avs0));
        false -> Avs0
    end,
    Key = (Name ++ "|" ++ xct_ser_list(Avs)),
    case (maps:is_key(Key, maps:get("rdone", C, nil)) orelse
        maps:is_key(Key, maps:get("inprog", C, nil))) of
        true -> {values, C, maps:get(Key, maps:get("memo", C, nil), nil)};
        false -> {values, C1, Pf} = xct_get_parsed(
            al_put(al_put(C, "nctx", al_put(maps:get("nctx", C, nil), Name, al_wrap((N + 1)))), "inprog", al_put(maps:get("inprog", C, nil), Key, true)),
            Name
        ),
        case is_list(Pf) of
            true -> {values, al_put(xct_viol(al_put(C1, "check", true), ("[A] unparsable AIR-L function " ++ Pf)), "check", maps:get("check", C1, nil)), xct_top()};
            false ->
                {values, C2, R} = xct_run_fn(C1, Pf, Avs),
                Old = maps:get(Key, maps:get("memo", C2, nil), nil),
                C3 = case (maps:is_key(Key, maps:get("memo", C2, nil)) andalso (xct_ser(Old) =:= xct_ser(R))) of
                    true -> C2;
                    false -> al_put(C2, "mchg", true)
                end,
                {values, al_put(al_put(al_put(C3, "memo", al_put(maps:get("memo", C3, nil), Key, R)), "rdone", al_put(maps:get("rdone", C3, nil), Key, true)), "inprog", maps:remove(Key, maps:get("inprog", C3, nil))), R}
        end
    end.

%% Run analysis rounds from the entry until the region store and all call summaries are stable (bounded).
% -spec xct_rounds(xai_cfg_map(), string(), list(), integer()) -> xai_cfg_map().
xct_rounds(C, Name, Avs, N) ->
    Sv = al_map_get_or(C, "sver", 0),
    C1 = al_put(al_put(al_put(al_put(al_put(al_put(C, "viol", nil), "vseen", #{}), "rdone", #{}), "mchg", nil), "inprog", #{}), "nctx", #{}),
    {values, C2, R} = xct_call_fn(C1, Name, Avs),
    case ((not al_truthy(maps:get("mchg", C2, nil))) andalso (Sv =:= al_map_get_or(C2, "sver", 0))) of
        true -> xct_noret_check(C2, ("[A] " ++ Name), R);
        false -> case (N > 40) of
            true -> al_put(C2, "viol", al_cons(("[A] " ++ Name ++ ": interprocedural taint rounds did not converge (fail closed)"), maps:get("viol", C2, nil)));
            false -> xct_rounds(C2, Name, Avs, al_wrap((N + 1)))
        end
    end.

%% A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
%% trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
% -spec xct_noret_check(xai_cfg_map(), string(), any()) -> xai_cfg_map().
xct_noret_check(C, Who, R) ->
    case (al_truthy(maps:get("sspec", C, nil)) andalso (R =:= nil orelse R =:= [])) of
        true -> al_put(C, "viol", al_cons((Who ++ ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"), maps:get("viol", C, nil)));
        false -> C
    end.

%% Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
%% returns `(values ok-p message violations resolved-name)`.
% -spec xct_check_air_opts(any(), string(), list(), xct_amap(), list(), boolean()) -> any().
xct_check_air_opts(Lmod, Want, Idxs, Ovr, Declass, RtMode) ->
    {values, Ok, Fns, Names, Err} = xct_index_funcs(
        case (is_list(Lmod) andalso Lmod =/= []) of
            true -> al_cdr(Lmod);
            false -> nil
        end,
        #{},
        nil
    ),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Err, nil, nil};
        false ->
            {values, Name, Rerr} = xct_resolve_name(Names, Want),
            case (Name =:= nil orelse Name =:= []) of
                true -> {values, nil, Rerr, nil, nil};
                false ->
                    F = maps:get(Name, Fns, nil),
                    Kinds = lists:reverse(xav_list_fold(fun(Acc, P) -> al_cons(xct_param_kind(P), Acc) end, nil, al_nth(2, F))),
                    Bad = xav_list_any_p(fun(I) -> (I >= xav_list_len(Kinds)) end, Idxs),
                    case al_truthy(Bad) of
                        true -> {values, nil, (Name ++ ": secret parameter index out of range (arity " ++ al_str(xav_list_len(Kinds)) ++ ")"), nil, Name};
                        false ->
                            {values, C0, Avs} = xct_entry_args_loop(
                                al_put(al_put(al_put(xct_new_ctx(Declass), "rt-mode", RtMode), "fns", Fns), "pfs", #{}),
                                Kinds,
                                0,
                                Idxs,
                                Ovr,
                                nil
                            ),
                            Viols = lists:reverse(maps:get("viol", xct_rounds(C0, Name, Avs, 0), nil)),
                            {values, (Viols =:= nil orelse Viols =:= []), case (Viols =:= nil orelse Viols =:= []) of
    true -> "OK";
    false -> al_car(Viols)
end, Viols, Name}
                    end
            end
    end.

%% Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
%% Returns (values ok-p message violations resolved-name).
% -spec xct_check_air(any(), string(), list(), xct_amap(), list()) -> any().
xct_check_air(Lmod, Want, Idxs, Ovr, Declass) ->
    xct_check_air_opts(Lmod, Want, Idxs, Ovr, Declass, nil).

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

