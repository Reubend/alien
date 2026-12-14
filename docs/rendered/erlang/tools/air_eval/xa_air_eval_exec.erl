% [Alien pure view (erlang) | 88 fns, 0 structs | 5 effectful]
-module(alien_mod).
-export([xaire_call_rt/3, xaire_all_strs_p/1, xaire_deref_list/3, xaire_resolve_idx/3, xaire_eval_h_num_op/4, xaire_eval_h_fx_op/3, xaire_eval_h_cmp/5, xaire_eval_l_int2/4, xaire_host_tag5_subtag/1, xaire_host_load_shortcut/5, xaire_host_loadx_shortcut/6, xaire_eval_l_ovf/3, xaire_eval_l_cmp/3, xaire_eval_l_float/3, xaire_simd_lane_to_f64/2, xaire_simd_f64_to_lane/2, xaire_simd_lane_add/3, xaire_simd_lane_sub/3, xaire_simd_lane_mul/3, xaire_simd_lane_fma/4, xaire_simd_lane_cmpeq/3, xaire_simd_lane_cmpgt/3, xaire_simd_lane_minmax/4, xaire_simd_map2/5, xaire_simd_fdiv_sqrt_loop/4, xaire_simd_bit_loop/5, xaire_simd_widen_loop/5, xaire_simd_drop/2, xaire_simd_take/3, xaire_simd_map3/5, xaire_simd_bcast_loop/3, xaire_simd_load_loop/7, xaire_simd_store_loop/6, xaire_simd_movemask_loop/4, xaire_simd_vec_matches_mty_p/2, xaire_simd_reduce_op_ok_p/2, xaire_simd_reduce_loop/4, xaire_cpu_has_p/1, xaire_extract_mty_and_rest/2, xaire_cas_eq_p/3, xaire_eval_l_mem/2, xaire_alloc_fill_loop/5, xaire_eval_simd/2, xaire_new_regs_mut/2, xaire_new_regs/2, xaire_clear_regs/2, xaire_thaw_regs/1, xaire_compile_fn/7, xaire_ensure_fn/2]).

%% Binds the arena stack, dead/arena generation sets and memory captured from `st` for the
%% `xaire-call-rt*` runtime-routine groups (expects `st` in scope).
% @macro
xaire_with_rt_ctx(Body) ->
    (['let'] ++ [[[astk, ['xaire-st-astk', st]], [dgen, ['xaire-st-dgen', st]], [agen, ['xaire-st-agen', st]], [mem, ['xaire-st-mem', st]]]] ++ Body).

%% Box the result of a pure float builtin using AIR's independent integer reference implementations.
% local
% !caps: !try
% -spec xaire_call_rt_fpx(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_rt_fpx(Rname, Vals, St) ->
    xaire_with_rt_ctx(
        [case Rname of
            "rt_b_f16_bits_to_f32" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (h(xaire_deref_mem(al_car(Vals), dgen, mem)))(),
                    case (not al_truthy(integerp(h))) of
                        true -> xaire_trap("type", "f16-bits->f32 expects an integer");
                        false -> case ((h < -9223372036854775808) orelse (h > 9223372036854775807)) of
                            true -> xaire_trap("overflow", "f16-bits->f32 expects an integer in i64 range");
                            false -> {values, true, [xaire_wrap_arena(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16))), astk)]}
                        end
                    end
                )
            );
            "rt_b_f32_to_f16_bits" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (a(xaire_rt_unbox_f64(al_car(Vals), dgen, mem)))(),
                    {values, true, [xaire_f16_narrow_bits(xaire_f64_to_bits32(a))]}
                )
            );
            _ -> xaire_req_arity(
                3,
                Rname,
                Vals,
                xaire_ok_star_(
                    (a(xaire_rt_unbox_f64(al_car(Vals), dgen, mem)))(b(xaire_rt_unbox_f64(al_nth(1, Vals), dgen, mem)), c(xaire_rt_unbox_f64(al_nth(2, Vals), dgen, mem))),
                    begin
                        F = case (Rname =:= "rt_b_f32_fma") of
                            true -> xaire_f32_fma(xaire_round_f32(a), xaire_round_f32(b), xaire_round_f32(c));
                            false -> xaire_f64_fma(a, b, c)
                        end,
                        {values, true, [xaire_wrap_arena(F, astk)]}
                    end
                )
            )
        end]
    ).

%% Runtime routine fallback for call.rt / tailcall.rt: list accessors, text, futures, f64 boxing and
%% f64 arithmetic here, then the `xaire-call-rt-num-str` -> `-conv` -> `-map` groups for other names.
% !caps: !try
% -spec xaire_call_rt(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_rt(Rname, Vals, St) ->
    xaire_with_rt_ctx(
        [case Rname of
            AlCase_1 when AlCase_1 =:= "rt_b_car"; AlCase_1 =:= "rt_b_cdr"; AlCase_1 =:= "rt_b_caar"; AlCase_1 =:= "rt_b_cadr"; AlCase_1 =:= "rt_b_cdar"; AlCase_1 =:= "rt_b_cddr" -> xaire_rt_accessor(Rname, Vals, dgen, mem);
            AlCase_2 when AlCase_2 =:= "rt_b_len"; AlCase_2 =:= "rt_b_at"; AlCase_2 =:= "rt_b_elt" -> xaire_rt_sequence(Rname, Vals, dgen, mem, St);
            AlCase_3 when AlCase_3 =:= "rt_b_member"; AlCase_3 =:= "rt_b_assoc" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                xaire_rt_list_search(al_car(Vals), al_nth(1, Vals), (Rname =:= "rt_b_assoc"), dgen, mem)
            );
            "rt_b_append" -> xaire_rt_append_loop(al_car(Vals), al_cdr(Vals), nil, dgen, mem, astk);
            AlCase_4 when AlCase_4 =:= "rt_b_map_keys"; AlCase_4 =:= "rt_b_map_del"; AlCase_4 =:= "rt_b_map_from_pairs"; AlCase_4 =:= "rt_b_map_merge" -> xaire_rt_map_op(Rname, Vals, dgen, agen, mem, astk);
            AlCase_5 when AlCase_5 =:= "rt_b_str"; AlCase_5 =:= "rt_b_number_to_string"; AlCase_5 =:= "rt_b_symbol_to_string"; AlCase_5 =:= "rt_b_format_sexp"; AlCase_5 =:= "rt_b_format_program"; AlCase_5 =:= "rt_b_parse_lisp"; AlCase_5 =:= "rt_b_sha256"; AlCase_5 =:= "rt_b_hmac_sha256" -> xaire_rt_text_op(Rname, Vals, dgen, agen, mem, astk);
            "rt_b_future" -> xaire_req_arity(
                1,
                "rt_b_future",
                Vals,
                xaire_ok_star_(
                    (dc(xaire_deref(al_nth(0, Vals), dgen)))(),
                    case al_truthy(xaire_tag_head_p(dc, 'xaire-clo')) of
                        true -> {values, true, [xaire_wrap_arena(xaire_mk_fut(al_nth(0, Vals)), astk)]};
                        false -> xaire_trap("type", "rt_b_future expects closure")
                    end
                )
            );
            AlCase_6 when AlCase_6 =:= "rt_b_futurep"; AlCase_6 =:= "rt_b_strbufp" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                begin
                    Kind = case (Rname =:= "rt_b_strbufp") of
                        true -> "strbuf";
                        false -> "future"
                    end,
                    xaire_ok_star_(
                        (res(xaire_val_is_kind_p(al_car(Vals), Kind, dgen, mem)))(),
                        {values, true, [
                            case al_truthy(res) of
                                true -> true;
                                false -> nil
                            end
                        ]}
                    )
                end
            );
            AlCase_7 when AlCase_7 =:= "rt_cons_slow"; AlCase_7 =:= "rt_b_cons" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                {values, true, [xaire_wrap_arena(al_cons(al_nth(0, Vals), al_nth(1, Vals)), astk)]}
            );
            "rt_f64_box" -> xaire_req_arity(
                1,
                "rt_f64_box",
                Vals,
                begin
                    Fv = xaire_unwrap_f64(al_nth(0, Vals)),
                    case is_float(Fv) of
                        true -> {values, true, [xaire_wrap_arena(Fv, astk)]};
                        false -> xaire_trap("type", "rt_f64_box expects f64")
                    end
                end
            );
            "rt_f64_unbox" -> xaire_req_arity(
                1,
                "rt_f64_unbox",
                Vals,
                xaire_ok_star_(
                    (fv(xaire_rt_unbox_f64(al_nth(0, Vals), dgen, mem)))(),
                    {values, true, [xaire_mk_f64(fv)]}
                )
            );
            AlCase_8 when AlCase_8 =:= "rt_b_f64_vec_sum_u"; AlCase_8 =:= "rt_b_f64_vec_dot_u" -> Bname = case (Rname =:= "rt_b_f64_vec_sum_u") of
                true -> "rt_b_f64_vec_sum";
                false -> "rt_b_f64_vec_dot"
            end,
            xaire_ok_star_(
                (rs(xaire_call_packed_rt(Bname, xaire_packed_rt_spec(Bname), Vals, St)))(),
                xaire_ok_star_(
                    (fv(xaire_rt_unbox_f64(al_car(rs), dgen, mem)))(),
                    {values, true, [xaire_mk_f64(fv)]}
                )
            );
            AlCase_9 when AlCase_9 =:= "rt_b_f64_vec_axpy_u"; AlCase_9 =:= "rt_fbip_f64_vec_axpy_u"; AlCase_9 =:= "rt_b_f64_vec_scale_u" -> ScaleP = (Rname =:= "rt_b_f64_vec_scale_u"),
            Bname_1 = case al_truthy(ScaleP) of
                true -> "rt_b_f64_vec_scale";
                false -> "rt_b_f64_vec_axpy"
            end,
            Fv_1 = case (xaire_list_len(Vals) == case al_truthy(ScaleP) of
                true -> 2;
                false -> 3
            end) of
                true ->
                    xaire_unwrap_f64(
                        al_nth(case al_truthy(ScaleP) of
                            true -> 1;
                            false -> 0
                        end, Vals)
                    );
                false -> nil
            end,
            case (not is_float(Fv_1)) of
                true -> xaire_trap("type", (Rname ++ " expects its operands and an f64 scalar"));
                false ->
                    Bv = xaire_wrap_arena(Fv_1, astk),
                    xaire_call_packed_rt(
                        Bname_1,
                        xaire_packed_rt_spec(Bname_1),
                        case al_truthy(ScaleP) of
                            true -> [al_car(Vals), Bv];
                            false -> al_cons(Bv, al_cdr(Vals))
                        end,
                        St
                    )
            end;
            AlCase_10 when AlCase_10 =:= "rt_val_to_i64"; AlCase_10 =:= "rt_val_to_raw_i64" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_number(dv)) of
                        true -> xaire_trap("type", (Rname ++ " expects integer"));
                        false -> case ((dv < -9223372036854775808) orelse (dv > 9223372036854775807)) of
                            true -> xaire_trap(
                                "overflow",
                                case (Rname =:= "rt_val_to_raw_i64") of
                                    true -> "i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)";
                                    false -> "rt_val_to_i64 integer out of i64 range"
                                end
                            );
                            false -> {values, true, [xaire_mk_i64(dv)]}
                        end
                    end
                )
            );
            AlCase_11 when AlCase_11 =:= "rt_i64_to_val"; AlCase_11 =:= "rt_w1d_i64_to_val" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                begin
                    Iv = xaire_unwrap_int(al_nth(0, Vals)),
                    case is_number(Iv) of
                        true ->
                            {values, true, [
                    case al_truthy(xaire_fixnum_p(Iv)) of
                        true -> Iv;
                        false -> xaire_wrap_arena(Iv, astk)
                    end
                ]};
                        false -> xaire_trap("type", (Rname ++ " expects i64"))
                    end
                end
            );
            AlCase_12 when AlCase_12 =:= "rt_u64_to_val"; AlCase_12 =:= "rt_w1d_u64_to_val" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                begin
                    Iv_1 = xaire_unwrap_int(al_nth(0, Vals)),
                    case is_number(Iv_1) of
                        true ->
                            U = xaire_uwrap(Iv_1, 64),
                            {values, true, [
                    case al_truthy(xaire_fixnum_p(U)) of
                        true -> U;
                        false -> xaire_wrap_arena(U, astk)
                    end
                ]};
                        false -> xaire_trap("type", (Rname ++ " expects i64"))
                    end
                end
            );
            "rt_w1d_val_to_low_u64" -> xaire_req_arity(
                1,
                "rt_w1d_val_to_low_u64",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (is_number(dv) andalso (not is_float(dv))) of
                        true -> {values, true, [xaire_mk_i64(xaire_i64_wrap(dv))]};
                        false -> xaire_trap("type", "Expected integer")
                    end
                )
            );
            AlCase_13 when AlCase_13 =:= "rt_w1d_in_nursery"; AlCase_13 =:= "rt_w1d_strbuf_writable"; AlCase_13 =:= "rt_w1d_vec_writable" -> xaire_req_arity(1, Rname, Vals, {values, true, [xaire_mk_i64(0)]});
            AlCase_14 when AlCase_14 =:= "rt_b_f64_add"; AlCase_14 =:= "rt_b_f64_sub"; AlCase_14 =:= "rt_b_f64_mul"; AlCase_14 =:= "rt_b_f64_div" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                xaire_ok_star_(
                    (fa(xaire_rt_unbox_f64(al_nth(0, Vals), dgen, mem)))(fb(xaire_rt_unbox_f64(al_nth(1, Vals), dgen, mem))),
                    begin
                        R = case Rname of
                            "rt_b_f64_add" -> (fa + fb);
                            "rt_b_f64_sub" -> (fa - fb);
                            "rt_b_f64_mul" -> (fa * fb);
                            _ -> (fa / fb)
                        end,
                        {values, true, [xaire_wrap_arena(R, astk)]}
                    end
                )
            );
            AlCase_15 when AlCase_15 =:= "rt_b_f64_fma"; AlCase_15 =:= "rt_b_f32_fma"; AlCase_15 =:= "rt_b_f16_bits_to_f32"; AlCase_15 =:= "rt_b_f32_to_f16_bits" -> xaire_call_rt_fpx(Rname, Vals, St);
            AlCase_16 when AlCase_16 =:= "rt_b_f64_sqrt"; AlCase_16 =:= "rt_b_f64_floor"; AlCase_16 =:= "rt_b_f64_ceil"; AlCase_16 =:= "rt_b_f64_trunc" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (fa(xaire_rt_unbox_f64(al_nth(0, Vals), dgen, mem)))(),
                    begin
                        R_1 = case Rname of
                            "rt_b_f64_sqrt" -> f64sqrt(fa);
                            "rt_b_f64_floor" -> math:floor(fa);
                            "rt_b_f64_ceil" -> math:ceil(fa);
                            _ -> al_f64_trunc(fa)
                        end,
                        {values, true, [xaire_wrap_arena(R_1, astk)]}
                    end
                )
            );
            AlCase_17 when AlCase_17 =:= "rt_b_f64_lt"; AlCase_17 =:= "rt_b_f64_gt"; AlCase_17 =:= "rt_b_f64_eq" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                xaire_ok_star_(
                    (fa(xaire_rt_unbox_f64(al_nth(0, Vals), dgen, mem)))(fb(xaire_rt_unbox_f64(al_nth(1, Vals), dgen, mem))),
                    begin
                        Res = case Rname of
                            "rt_b_f64_lt" -> (fa < fb);
                            "rt_b_f64_gt" -> (fa > fb);
                            _ -> (fa == fb)
                        end,
                        {values, true, [
                        case al_truthy(Res) of
                            true -> true;
                            false -> nil
                        end
                    ]}
                    end
                )
            );
            _ -> xaire_call_rt_num_str(Rname, Vals, St)
        end]
    ).

%% Runtime routines for generic arithmetic/comparison, equality, vectors and string access,
%% falling through to `xaire-call-rt-conv` for unmatched names.
% local
% !caps: !try
% -spec xaire_call_rt_num_str(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_rt_num_str(Rname, Vals, St) ->
    xaire_with_rt_ctx(
        [case Rname of
            AlCase_1 when AlCase_1 =:= "rt_add2"; AlCase_1 =:= "rt_sub2"; AlCase_1 =:= "rt_mul2"; AlCase_1 =:= "rt_div2"; AlCase_1 =:= "rt_mod2"; AlCase_1 =:= "rt_b_add"; AlCase_1 =:= "rt_b_sub"; AlCase_1 =:= "rt_b_mul" -> xaire_rt_num_binop(Rname, Vals, dgen, astk, mem);
            AlCase_2 when AlCase_2 =:= "rt_add2_fold"; AlCase_2 =:= "rt_sub2_fold"; AlCase_2 =:= "rt_mul2_fold" -> xaire_rt_num_binop(xaire_rt_fold_base(Rname), Vals, dgen, astk, mem);
            AlCase_3 when AlCase_3 =:= "rt_b_lt"; AlCase_3 =:= "rt_b_le"; AlCase_3 =:= "rt_b_gt"; AlCase_3 =:= "rt_b_ge"; AlCase_3 =:= "rt_b_num_eq" -> xaire_rt_num_cmp(Rname, Vals, dgen, mem);
            "rt_b_equal" -> xaire_req_arity(
                2,
                "rt_b_equal",
                Vals,
                xaire_ok_star_(
                    (eqr(xaire_deep_equal_wl([al_cons(al_nth(0, Vals), al_nth(1, Vals))], dgen, mem)))(),
                    {values, true, [
                        case al_truthy(eqr) of
                            true -> true;
                            false -> nil
                        end
                    ]}
                )
            );
            "rt_b_numberp" -> xaire_req_arity(
                1,
                "rt_b_numberp",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    {values, true, [
                        case ((not al_truthy(xaire_raw_p(dv))) andalso is_number(dv)) of
                            true -> true;
                            false -> nil
                        end
                    ]}
                )
            );
            "rt_b_vec" -> {values, true, [xaire_wrap_arena(xaire_list_to_vec(Vals), astk)]};
            "rt_b_vec_make" -> xaire_req_arity(
                2,
                "rt_b_vec_make",
                Vals,
                xaire_ok_star_(
                    (dn(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    xaire_packed_apply("rt_b_vec_make", 'vec-make', [dn, al_nth(1, Vals)], astk, mem)
                )
            );
            "rt_b_list_to_vec" -> xaire_req_arity(
                1,
                "rt_b_list_to_vec",
                Vals,
                xaire_ok_star_(
                    (elems(xaire_flatten_apply_tail(al_nth(0, Vals), dgen, mem, nil)))(),
                    case (xaire_list_len(elems) > 33554432) of
                        true -> xaire_trap("bounds", "rt_b_list_to_vec: vector size out of range");
                        false -> {values, true, [xaire_wrap_arena(xaire_list_to_vec(elems), astk)]}
                    end
                )
            );
            AlCase_4 when AlCase_4 =:= "rt_b_vec_len"; AlCase_4 =:= "rt_b_length" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    begin
                        Vlen = xaire_vec_len_val(dv, mem),
                        case (not (Vlen =:= nil orelse Vlen =:= [])) of
                            true -> {values, true, [Vlen]};
                            false -> case ((Rname =:= "rt_b_length") andalso is_list(dv)) of
                                true -> {values, true, [al_len(dv)]};
                                false -> case (Rname =:= "rt_b_length") of
                                    true -> xaire_rt_list_length(dv, dgen, mem, 0);
                                    false -> xaire_trap("type", "rt_b_vec_len expects vec or struct")
                                end
                            end
                        end
                    end
                )
            );
            "rt_b_vec_ref" -> xaire_req_arity(
                2,
                "rt_b_vec_ref",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(rv(xaire_vec_ref_val(dv, al_nth(1, Vals), "rt_b_vec_ref", mem, astk))),
                    {values, true, [rv]}
                )
            );
            AlCase_5 when AlCase_5 =:= "rt_b_vec_set"; AlCase_5 =:= "rt_fbip_vec_set" -> xaire_req_arity(
                3,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (is_tuple(dv) andalso element(1, dv) =:= al_vec) of
                        true -> xaire_ok_star_(
                            (idx(xaire_resolve_idx(al_nth(1, Vals), al_len(dv), Rname)))(),
                            {values, true, [xaire_wrap_arena(vec_set(dv, idx, al_nth(2, Vals)), astk)]}
                        );
                        false -> case al_truthy(xaire_tag_head_p(dv, 'xaire-struct')) of
                            true -> Fs = al_nth(2, dv),
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(al_nth(1, Vals), xaire_list_len(Fs), Rname)))(),
                                {values, true, [xaire_wrap_arena(xaire_mk_struct(al_nth(1, dv), xaire_list_set(Fs, idx, al_nth(2, Vals))), astk)]}
                            );
                            false -> case (al_truthy(xaire_tag_head_p(dv, 'xaire-href')) andalso
                                (al_nth(2, dv) == 5) andalso
                                (xaire_href_hdr_kind(al_nth(1, dv), mem) =:= 104)) of
                                true -> Addr = al_nth(1, dv),
                                Vlen_1 = xaire_unwrap_int(xaire_mem_load(mem, (Addr + 8), "i64")),
                                xaire_ok_star_(
                                    (idx(xaire_resolve_idx(al_nth(1, Vals), Vlen_1, Rname)))(),
                                    begin
                                        Nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, Addr, 0, Vlen_1, nil)),
                                        {values, true, [xaire_wrap_arena(vec_set(Nv, idx, al_nth(2, Vals)), astk)]}
                                    end
                                );
                                false -> xaire_trap("type", (Rname ++ " expects vec or struct"))
                            end
                        end
                    end
                )
            );
            AlCase_6 when AlCase_6 =:= "rt_b_vecx_append"; AlCase_6 =:= "rt_b_vecx_push"; AlCase_6 =:= "rt_b_vecx_sub"; AlCase_6 =:= "rt_b_vecx_take"; AlCase_6 =:= "rt_b_vecx_drop"; AlCase_6 =:= "rt_b_vecx_tail" -> xaire_rt_vecx(Rname, Vals, St);
            "rt_b_string_eq_at" -> xaire_rt_string_eq_at(Vals, dgen, mem);
            "rt_b_string_join" -> xaire_rt_string_join(Vals, dgen, mem, astk);
            "rt_b_string_length" -> xaire_req_arity(
                1,
                "rt_b_string_length",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case is_list(dv) of
                        true -> {values, true, [al_len(dv)]};
                        false -> xaire_trap("type", "rt_b_string_length expects string")
                    end
                )
            );
            "rt_b_string_find" -> xaire_rt_string_find(Vals, dgen);
            "rt_b_char_code_at" -> xaire_req_arity(
                2,
                "rt_b_char_code_at",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(dv)) of
                        true -> xaire_trap("type", "rt_b_char_code_at expects string");
                        false ->
                            xaire_ok_star_(
                                (idx(xaire_resolve_idx(al_nth(1, Vals), al_len(dv), "rt_b_char_code_at")))(),
                                {values, true, [al_at(dv, idx)]}
                            )
                    end
                )
            );
            "rt_b_string_ref" -> xaire_req_arity(
                2,
                "rt_b_string_ref",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(dv)) of
                        true -> xaire_trap("type", "rt_b_string_ref expects string");
                        false ->
                            xaire_ok_star_(
                                (iv(xaire_req_fixnum(al_nth(1, Vals), dgen, "rt_b_string_ref")))(idx(xaire_resolve_idx(iv, al_len(dv), "rt_b_string_ref"))),
                                {values, true, [xaire_wrap_arena(string_ref(dv, idx), astk)]}
                            )
                    end
                )
            );
            "rt_b_char_code" -> xaire_req_arity(
                1,
                "rt_b_char_code",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(dv)) of
                        true -> xaire_trap("type", "rt_b_char_code expects string");
                        false ->
                            {values, true, [
                        case (al_len(dv) == 0) of
                            true -> 0;
                            false -> char_code(dv)
                        end
                    ]}
                    end
                )
            );
            "rt_b_substring" -> xaire_req_arity(
                3,
                "rt_b_substring",
                Vals,
                xaire_ok_star_(
                    (ds(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(ds)) of
                        true -> xaire_trap("type", "rt_b_substring expects string");
                        false ->
                            xaire_ok_star_(
                                (s0(xaire_req_fixnum(al_nth(1, Vals), dgen, "rt_b_substring")))(e0(xaire_req_fixnum(al_nth(2, Vals), dgen, "rt_b_substring"))),
                                begin
                                    Slen = al_len(ds),
                                    Si = xaire_clamp_str_idx(s0, Slen),
                                    Ei = xaire_clamp_str_idx(e0, Slen),
                                    {values, true, [
                                    xaire_wrap_arena(
                                        case (Ei =< Si) of
                                            true -> "";
                                            false -> al_sub(ds, Si, Ei)
                                        end,
                                        astk
                                    )
                                ]}
                                end
                            )
                    end
                )
            );
            "rt_b_string_downcase" -> xaire_req_arity(
                1,
                "rt_b_string_downcase",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case is_list(dv) of
                        true -> {values, true, [xaire_wrap_arena(string:lowercase(dv), astk)]};
                        false -> xaire_trap("type", "rt_b_string_downcase expects string")
                    end
                )
            );
            AlCase_7 when AlCase_7 =:= "rt_b_bytes_ascii_upcase"; AlCase_7 =:= "rt_b_bytes_ascii_downcase" -> xaire_req_arity(
                1,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(dv)) of
                        true -> xaire_trap("type", "Expected string");
                        false -> case (Rname =:= "rt_b_bytes_ascii_upcase") of
                            true -> {values, true, [xaire_wrap_arena(bytes_ascii_upcase(dv), astk)]};
                            false -> {values, true, [xaire_wrap_arena(bytes_ascii_downcase(dv), astk)]}
                        end
                    end
                )
            );
            "rt_b_string_to_number" -> xaire_req_arity(
                1,
                "rt_b_string_to_number",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_list(dv)) of
                        true -> xaire_trap("type", "rt_b_string_to_number expects string");
                        false ->
                            Iv = al_int(dv),
                            {values, true, [
                        case al_truthy(xaire_fixnum_p(Iv)) of
                            true -> Iv;
                            false -> xaire_wrap_arena(Iv, astk)
                        end
                    ]}
                    end
                )
            );
            "rt_b_string_to_symbol" -> xaire_req_arity(
                1,
                "rt_b_string_to_symbol",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case is_list(dv) of
                        true -> {values, true, [al_sym(dv)]};
                        false -> xaire_trap("type", "rt_b_string_to_symbol expects string")
                    end
                )
            );
            _ -> xaire_call_rt_conv(Rname, Vals, St)
        end]
    ).

%% Runtime routines for symbol/int/f64 conversions, list `nth`/`reverse`, string append and map
%% construction/length, falling through to `xaire-call-rt-map`.
% local
% !caps: !try
% -spec xaire_call_rt_conv(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_rt_conv(Rname, Vals, St) ->
    xaire_with_rt_ctx(
        [case Rname of
            "rt_b_sym" -> xaire_req_arity(
                1,
                "rt_b_sym",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case ((not (dv =:= nil orelse dv =:= [])) andalso is_atom(dv)) of
                        true -> {values, true, [dv]};
                        false -> case is_list(dv) of
                            true -> {values, true, [al_sym(dv)]};
                            false -> case al_truthy(slicep(dv)) of
                                true -> {values, true, [al_sym(slice_to_string(dv))]};
                                false -> xaire_trap("type", "rt_b_sym expects symbol, string, or slice")
                            end
                        end
                    end
                )
            );
            "rt_b_int" -> xaire_req_arity(
                1,
                "rt_b_int",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case al_truthy(xaire_raw_p(dv)) of
                        true -> xaire_trap("type", "rt_b_int expects number, f64, or string");
                        false -> case (is_number(dv) andalso (not is_float(dv))) of
                            true -> {values, true, [
                        case al_truthy(xaire_fixnum_p(dv)) of
                            true -> dv;
                            false -> xaire_wrap_arena(dv, astk)
                        end
                    ]};
                            false -> case is_list(dv) of
                                true -> Iv = al_int(dv),
                                {values, true, [
                        case al_truthy(xaire_fixnum_p(Iv)) of
                            true -> Iv;
                            false -> xaire_wrap_arena(Iv, astk)
                        end
                    ]};
                                false -> case is_float(dv) of
                                    true -> xaire_rt_f64_to_int(dv, astk);
                                    false -> xaire_trap("type", "rt_b_int expects number, f64, or string")
                                end
                            end
                        end
                    end
                )
            );
            "rt_b_f64" -> xaire_req_arity(
                1,
                "rt_b_f64",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case al_truthy(xaire_raw_p(dv)) of
                        true -> xaire_trap("type", "rt_b_f64 expects number or string");
                        false -> case is_float(dv) of
                            true -> {values, true, [xaire_wrap_arena(dv, astk)]};
                            false -> case (is_number(dv) orelse is_list(dv)) of
                                true -> {values, true, [xaire_wrap_arena(al_f64(dv), astk)]};
                                false -> xaire_trap("type", "rt_b_f64 expects number or string")
                            end
                        end
                    end
                )
            );
            "rt_b_f64_to_int" -> xaire_req_arity(
                1,
                "rt_b_f64_to_int",
                Vals,
                xaire_ok_star_(
                    (fv(xaire_rt_unbox_f64(al_nth(0, Vals), dgen, mem)))(),
                    xaire_rt_f64_to_int(fv, astk)
                )
            );
            "rt_b_f64_to_str" -> xaire_req_arity(
                1,
                "rt_b_f64_to_str",
                Vals,
                xaire_ok_star_(
                    (dv(xaire_deref_live_href(al_nth(0, Vals), dgen, agen)))(),
                    begin
                        {values, Okf, Fv} = xaire_rt_unbox_f64(dv, dgen, mem),
                        case al_truthy(Okf) of
                            true -> {values, true, [xaire_wrap_arena(al_str(Fv), astk)]};
                            false -> case (al_truthy(xaire_tag_head_p(Fv, trap)) andalso (al_nth(1, Fv) =:= "type")) of
                                true -> xaire_trap("type", "Expected integer");
                                false -> {values, nil, Fv}
                            end
                        end
                    end
                )
            );
            "rt_f64_to_str_raw" -> xaire_req_arity(
                1,
                "rt_f64_to_str_raw",
                Vals,
                begin
                    Fv_1 = xaire_unwrap_f64(al_nth(0, Vals)),
                    case is_float(Fv_1) of
                        true -> {values, true, [xaire_wrap_arena(al_str(Fv_1), astk)]};
                        false -> xaire_trap("type", "rt_f64_to_str_raw expects f64")
                    end
                end
            );
            "rt_b_nth" -> xaire_req_arity(
                2,
                "rt_b_nth",
                Vals,
                xaire_ok_star_(
                    (idx(xaire_req_fixnum(al_nth(0, Vals), dgen, "rt_b_nth")))(),
                    case (idx < 0) of
                        true -> {values, true, [nil]};
                        false -> xaire_rt_nth_loop(idx, al_nth(1, Vals), dgen, mem)
                    end
                )
            );
            "rt_b_reverse" -> xaire_req_arity(
                1,
                "rt_b_reverse",
                Vals,
                xaire_ok_star_(
                    (revl(xaire_rt_reverse_loop(al_nth(0, Vals), nil, dgen, mem)))(),
                    {values, true, [xaire_wrap_arena(revl, astk)]}
                )
            );
            AlCase_1 when AlCase_1 =:= "rt_str_append2"; AlCase_1 =:= "rt_b_string_append" -> case ((Rname =:= "rt_str_append2") andalso (not (xaire_list_len(Vals) == 2))) of
                true -> xaire_trap("arity", "rt_str_append2 expects 2 args");
                false ->
                    xaire_ok_star_(
                        (dvals(xaire_deref_list(Vals, dgen, nil)))(),
                        case al_truthy(xaire_all_strs_p(dvals)) of
                            true -> {values, true, [xaire_wrap_arena(bytes_concat(dvals), astk)]};
                            false -> xaire_trap("type", (Rname ++ " expects strings"))
                        end
                    )
            end;
            "rt_b_make_map" -> xaire_req_arity(0, "rt_b_make_map", Vals, {values, true, [xaire_wrap_arena(#{}, astk)]});
            "rt_b_map_len" -> xaire_req_arity(
                1,
                "rt_b_map_len",
                Vals,
                xaire_ok_star_(
                    (dm(xaire_deref_live_href(al_nth(0, Vals), dgen, agen)))(),
                    case is_map(dm) of
                        true -> {values, true, [xaire_map_count(dm)]};
                        false -> case (al_truthy(xaire_tag_head_p(dm, 'xaire-href')) andalso
                            (al_nth(2, dm) == 5) andalso
                            (xaire_href_hdr_kind(al_nth(1, dm), mem) =:= 168)) of
                            true -> {values, true, [xaire_unwrap_int(xaire_mem_load(mem, (al_nth(1, dm) + 8), "i64"))]};
                            false -> xaire_trap("type", "Expected map")
                        end
                    end
                )
            );
            _ -> xaire_call_rt_map(Rname, Vals, St)
        end]
    ).

%% Runtime routines for map get/has/put, FBIP reverse, string ranges and `rt_b_put`, then the
%% fixnum, packed-vector and byte-op fallbacks or an unknown-routine trap.
% local
% !caps: !try
% -spec xaire_call_rt_map(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_rt_map(Rname, Vals, St) ->
    xaire_with_rt_ctx(
        [case Rname of
            "rt_w1d_hash_seed" -> xaire_req_arity(0, "rt_w1d_hash_seed", Vals, {values, true, [xaire_mk_i64(0)]});
            AlCase_1 when AlCase_1 =:= "rt_b_map_get"; AlCase_1 =:= "rt_b_map_get_sym_raw"; AlCase_1 =:= "rt_b_map_get_raw" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dm(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(a__err(xaire_check_no_dead_wl([al_nth(1, Vals)], dgen, agen)), dk(xaire_deref_mem(al_nth(1, Vals), dgen, mem))),
                    case is_map(dm) of
                        true -> {values, true, [xaire_map_get_key(dm, dk, mem)]};
                        false -> xaire_trap("type", (Rname ++ " expects map"))
                    end
                )
            );
            AlCase_2 when AlCase_2 =:= "rt_b_map_has"; AlCase_2 =:= "rt_b_map_has_sym_raw"; AlCase_2 =:= "rt_b_map_has_raw" -> xaire_req_arity(
                2,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dm(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_map(dm)) of
                        true -> xaire_trap("type", (Rname ++ " expects map"));
                        false ->
                            xaire_ok_star_(
                                (a__err(xaire_check_no_dead_wl([al_nth(1, Vals)], dgen, agen)))(dk(xaire_deref_mem(al_nth(1, Vals), dgen, mem))),
                                {values, true, [
                                    case maps:is_key(xaire_map_key(dk, mem), dm) of
                                        true -> true;
                                        false -> nil
                                    end
                                ]}
                            )
                    end
                )
            );
            AlCase_3 when AlCase_3 =:= "rt_b_map_put"; AlCase_3 =:= "rt_fbip_map_put" -> xaire_req_arity(
                3,
                Rname,
                Vals,
                xaire_ok_star_(
                    (dm(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(a__err(xaire_check_no_dead_wl([al_nth(1, Vals)], dgen, agen)), dk(xaire_deref_mem(al_nth(1, Vals), dgen, mem))),
                    case is_map(dm) of
                        true -> {values, true, [xaire_wrap_arena(xaire_map_put_key(dm, dk, al_nth(2, Vals), mem), astk)]};
                        false -> xaire_trap("type", (Rname ++ " expects map"))
                    end
                )
            );
            "rt_fbip_reverse" -> case ((xaire_list_len(Vals) < 1) orelse (xaire_list_len(Vals) > 2)) of
                true -> xaire_trap("arity", "rt_fbip_reverse expects 1 or 2 args");
                false ->
                    Tail = case (xaire_list_len(Vals) >= 2) of
                        true -> al_nth(1, Vals);
                        false -> nil
                    end,
                    xaire_ok_star_(
                        (revl(xaire_rev_append_deref(al_nth(0, Vals), Tail, dgen, mem)))(),
                        {values, true, [xaire_wrap_arena(revl, astk)]}
                    )
            end;
            AlCase_4 when AlCase_4 =:= "rt_slice_chk"; AlCase_4 =:= "rt_str_range_to_str"; AlCase_4 =:= "rt_str_range_to_sym" -> xaire_req_arity(
                3,
                Rname,
                Vals,
                xaire_ok_star_(
                    (rinfo(xaire_check_str_range(al_nth(0, Vals), al_nth(1, Vals), al_nth(2, Vals), dgen, Rname)))(),
                    case Rname of
                        "rt_slice_chk" -> {values, true, [nil]};
                        "rt_str_range_to_str" -> {values, true, [xaire_wrap_arena(al_sub(al_nth(0, rinfo), al_nth(1, rinfo), al_nth(2, rinfo)), astk)]};
                        _ -> {values, true, [al_sym(al_sub(al_nth(0, rinfo), al_nth(1, rinfo), al_nth(2, rinfo)))]}
                    end
                )
            );
            "rt_map_get_str_range" -> xaire_req_arity(
                4,
                "rt_map_get_str_range",
                Vals,
                xaire_ok_star_(
                    (dm(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case (not is_map(dm)) of
                        true -> xaire_trap("type", "rt_map_get_str_range expects map");
                        false ->
                            xaire_ok_star_(
                                (rinfo(xaire_check_str_range(al_nth(1, Vals), al_nth(2, Vals), al_nth(3, Vals), dgen, Rname)))(),
                                {values, true, [xaire_mkv_val(maps:get(al_sub(al_nth(0, rinfo), al_nth(1, rinfo), al_nth(2, rinfo)), dm, nil))]}
                            )
                    end
                )
            );
            "rt_str_range_eq" -> xaire_req_arity(
                4,
                "rt_str_range_eq",
                Vals,
                xaire_ok_star_(
                    (rinfo(xaire_check_str_range(al_nth(0, Vals), al_nth(1, Vals), al_nth(2, Vals), dgen, Rname)))(d4(xaire_deref(al_nth(3, Vals), dgen))),
                    case (is_list(d4) orelse al_truthy(slicep(d4))) of
                        true ->
                            S4 = case al_truthy(slicep(d4)) of
                                true -> slice_to_string(d4);
                                false -> d4
                            end,
                            {values, true, [
                        case (al_sub(al_nth(0, rinfo), al_nth(1, rinfo), al_nth(2, rinfo)) =:= S4) of
                            true -> true;
                            false -> nil
                        end
                    ]};
                        false -> {values, true, [nil]}
                    end
                )
            );
            "rt_b_put" -> xaire_req_arity(
                3,
                "rt_b_put",
                Vals,
                xaire_ok_star_(
                    (coll(xaire_deref_mem(al_nth(0, Vals), dgen, mem)))(),
                    case is_map(coll) of
                        true -> xaire_ok_star_(
                            (a__err(xaire_check_no_dead_wl([al_nth(1, Vals)], dgen, agen)))(dk(xaire_deref_mem(al_nth(1, Vals), dgen, mem))),
                            {values, true, [xaire_wrap_arena(xaire_map_put_key(coll, dk, al_nth(2, Vals), mem), astk)]}
                        );
                        false -> case (is_tuple(coll) andalso element(1, coll) =:= al_vec) of
                            true -> xaire_ok_star_(
                                (idx(xaire_resolve_idx(al_nth(1, Vals), al_len(coll), "rt_b_put")))(),
                                {values, true, [xaire_wrap_arena(vec_set(coll, idx, al_nth(2, Vals)), astk)]}
                            );
                            false -> case ((is_tuple(coll) andalso element(1, coll) =:= al_vec) orelse
                                (is_tuple(coll) andalso element(1, coll) =:= al_vec) orelse
                                (is_tuple(coll) andalso element(1, coll) =:= al_vec) orelse
                                (is_tuple(coll) andalso element(1, coll) =:= al_vec) orelse
                                (is_tuple(coll) andalso element(1, coll) =:= al_vec)) of
                                true -> xaire_call_packed_rt(Rname, al_cons(3, put), Vals, St);
                                false -> xaire_trap("type", "rt_b_put expects map or vec")
                            end
                        end
                    end
                )
            );
            _ -> case al_truthy(string_eq_at(Rname, 0, "rt_b_fx")) of
                true -> Op = xaire_rt_fx_name(Rname),
                case (Op =:= nil orelse Op =:= []) of
                    true -> xaire_trap("user", ("unknown runtime routine: " ++ Rname));
                    false -> xaire_rt_fx(Op, Vals, dgen)
                end;
                false -> Pspec = xaire_packed_rt_spec(Rname),
                case (not (Pspec =:= nil orelse Pspec =:= [])) of
                    true -> xaire_call_packed_rt(Rname, Pspec, Vals, St);
                    false ->
                        Bspec = xaire_byte_op(Rname),
                        case (Bspec =:= nil orelse Bspec =:= []) of
                            true -> xaire_trap("user", ("unknown runtime routine: " ++ Rname));
                            false -> xaire_call_byte_op(Bspec, Vals, St)
                        end
                end
            end
        end]
    ).

%% Checks that every element in a list is a host string for string concatenation routines.
% -spec xaire_all_strs_p(xaae_any_list()) -> boolean().
xaire_all_strs_p(Xs) ->
    xaire_list_every(fun(X) -> is_list(X) end, Xs).

%% Dereferences every element of a list against `dead-gens`, trapping immediately on any dead arena object.
% -spec xaire_deref_list(xaae_any_list(), xaae_gen_set(), xaae_any_list()) -> {boolean(), any()}.
xaire_deref_list(Xs, DeadGens, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            {values, Ok, Dv} = xaire_deref(al_car(Xs), DeadGens),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dv};
                false -> xaire_deref_list(al_cdr(Xs), DeadGens, al_cons(Dv, Acc))
            end
    end.

%% Check integer index (raw i64 or val int) and support negative indexing
% -spec xaire_resolve_idx(any(), integer(), string()) -> any().
xaire_resolve_idx(Iv, LenN, Opname) ->
    Idx = xaire_unwrap_strict_int(Iv),
    case (Idx =:= nil orelse Idx =:= []) of
        true -> {values, nil, [trap, "type", (Opname ++ ": index must be integer")]};
        false -> Idx1 = case (Idx < 0) of
            true -> (LenN + Idx);
            false -> Idx
        end,
        case ((Idx1 < 0) orelse (Idx1 >= LenN)) of
            true ->
                {values, nil, [
    trap,
    "bounds",
    (Opname ++ ": index " ++ (al_str(Idx) ++ (" out of bounds [0.." ++ (al_str(LenN) ++ ")"))))
]};
            false -> {values, true, Idx1}
        end
    end.

%% Evaluate generic AIR-H arithmetic with the same integer/f64 split as native code.
% -spec xaire_eval_h_num_op(string(), any(), any(), xaae_arena_stack()) -> any().
xaire_eval_h_num_op(Op, A, B, Astk) ->
    case (is_float(A) andalso is_float(B) andalso (not (Op =:= "h.mod"))) of
        true -> {values, true, xaire_boxed_f64_binop(Op, A, B, Astk)};
        false -> case ((not is_number(A)) orelse (not is_number(B))) of
            true -> {values, nil, [trap, "type", (Op ++ ": expected integer operands")]};
            false -> case (Op =:= "h.add") of
                true -> R = (A + B),
                {values, true, case al_truthy(xaire_fixnum_p(R)) of
    true -> R;
    false -> xaire_wrap_arena(R, Astk)
end};
                false -> case (Op =:= "h.sub") of
                    true -> R_1 = (A - B),
                    {values, true, case al_truthy(xaire_fixnum_p(R_1)) of
    true -> R_1;
    false -> xaire_wrap_arena(R_1, Astk)
end};
                    false -> case (Op =:= "h.mul") of
                        true -> R_2 = (A * B),
                        {values, true, case al_truthy(xaire_fixnum_p(R_2)) of
    true -> R_2;
    false -> xaire_wrap_arena(R_2, Astk)
end};
                        false -> case (Op =:= "h.div") of
                            true -> case (B == 0) of
                                true -> {values, nil, [trap, "div0", "h.div division by zero"]};
                                false ->
                                    R_3 = al_div(A, B),
                                    {values, true, case al_truthy(xaire_fixnum_p(R_3)) of
    true -> R_3;
    false -> xaire_wrap_arena(R_3, Astk)
end}
                            end;
                            false -> case (Op =:= "h.mod") of
                                true -> case (B == 0) of
                                    true -> {values, nil, [trap, "div0", "h.mod division by zero"]};
                                    false ->
                                        R_4 = al_mod(A, B),
                                        {values, true, case al_truthy(xaire_fixnum_p(R_4)) of
    true -> R_4;
    false -> xaire_wrap_arena(R_4, Astk)
end}
                                end;
                                false -> {values, nil, [trap, "user", ("unknown h num op " ++ Op)]}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Evaluates 61-bit wrapping fixnum arithmetic and bitwise/shift-mod-64 ops (`h.fx.*`), trapping on non-fixnums or div0.
% -spec xaire_eval_h_fx_op(string(), any(), any()) -> any().
xaire_eval_h_fx_op(Op, A, B) ->
    case ((not al_truthy(xaire_fixnum_p(A))) orelse (not al_truthy(xaire_fixnum_p(B)))) of
        true -> {values, nil, [trap, "type", (Op ++ ": expected fixnum operands")]};
        false -> case (Op =:= "h.fx.add") of
            true -> {values, true, xaire_fx_wrap((A + B))};
            false -> case (Op =:= "h.fx.sub") of
                true -> {values, true, xaire_fx_wrap((A - B))};
                false -> case (Op =:= "h.fx.mul") of
                    true -> {values, true, xaire_fx_wrap((A * B))};
                    false -> case (Op =:= "h.fx.div") of
                        true -> case (B == 0) of
                            true -> {values, nil, [trap, "div0", "h.fx.div division by zero"]};
                            false -> {values, true, xaire_fx_wrap(al_div(A, B))}
                        end;
                        false -> case (Op =:= "h.fx.mod") of
                            true -> case (B == 0) of
                                true -> {values, nil, [trap, "div0", "h.fx.mod division by zero"]};
                                false -> {values, true, xaire_fx_wrap(al_mod(A, B))}
                            end;
                            false -> case (Op =:= "h.fx.and") of
                                true -> {values, true, (A band B)};
                                false -> case (Op =:= "h.fx.or") of
                                    true -> {values, true, (A bor B)};
                                    false -> case (Op =:= "h.fx.xor") of
                                        true -> {values, true, (A bxor B)};
                                        false -> case (Op =:= "h.fx.shl") of
                                            true -> {values, true, al_wrap((A bsl ((B band 63) band 63)))};
                                            false -> case (Op =:= "h.fx.shr") of
                                                true -> {values, true, (A bsr ((B band 63) band 63))};
                                                false -> {values, nil, [trap, "user", ("unknown h.fx op " ++ Op)]}
                                            end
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

%% Evaluate AIR-H identity, deep equality, and fixnum or generic numeric comparisons.
% -spec xaire_eval_h_cmp(string(), any(), any(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_eval_h_cmp(Op, A, B, DeadGens, Mem) ->
    case Op of
        AlCase_1 when AlCase_1 =:= "h.eq"; AlCase_1 =:= "h.ne" -> Same = case (al_truthy(xaire_tag_head_p(A, 'xaire-href')) andalso
            al_truthy(xaire_tag_head_p(B, 'xaire-href'))) of
            true -> ((al_nth(1, A) == al_nth(1, B)) andalso (al_nth(2, A) == al_nth(2, B)));
            false -> (A =:= B)
        end,
        {values, true, xaire_mk_b1(
    case (Op =:= "h.eq") of
        true -> Same;
        false -> (not al_truthy(Same))
    end
)};
        "h.equal" -> xaire_ok_star_(
            (eqr(xaire_deep_equal_wl([al_cons(A, B)], DeadGens, Mem)))(),
            {values, true, xaire_mk_b1(eqr)}
        );
        AlCase_2 when AlCase_2 =:= "h.fx.eq"; AlCase_2 =:= "h.fx.lt"; AlCase_2 =:= "h.fx.le"; AlCase_2 =:= "h.fx.gt"; AlCase_2 =:= "h.fx.ge" -> case ((not al_truthy(xaire_fixnum_p(A))) orelse (not al_truthy(xaire_fixnum_p(B)))) of
            true -> xaire_trap("type", (Op ++ ": expected fixnum operands"));
            false ->
                {values, true, xaire_mk_b1(
    case Op of
        "h.fx.eq" -> (A == B);
        "h.fx.lt" -> (A < B);
        "h.fx.le" -> (A =< B);
        "h.fx.gt" -> (A > B);
        _ -> (A >= B)
    end
)}
        end;
        _ -> xaire_ok_star_(
            (aa(xaire_deref_mem(A, DeadGens, Mem)))(bb(xaire_deref_mem(B, DeadGens, Mem))),
            case (is_number(aa) andalso is_number(bb)) of
                true -> {values, true, xaire_mk_b1(
                case Op of
                    "h.num.eq" -> (aa == bb);
                    "h.lt" -> (aa < bb);
                    "h.le" -> (aa =< bb);
                    "h.gt" -> (aa > bb);
                    "h.ge" -> (aa >= bb);
                    _ -> nil
                end
            )};
                false -> case (((Op =:= "h.num.eq") orelse (Op =:= "h.lt") orelse (Op =:= "h.gt")) andalso
                    is_float(aa) andalso
                    is_float(bb)) of
                    true -> {values, true, xaire_mk_b1(xaire_boxed_f64_cmp(Op, aa, bb))};
                    false -> xaire_trap("type", (Op ++ ": expected integer operands"))
                end
            end
        )
    end.

%% Evaluates width-masked AIR-L binary integer ops, including `l.sdiv`/`l.srem` INT64_MIN/-1
%% edge cases, 128-bit high-half multiplies (`l.mulh`/`l.umulh`), and `l.rotr32`.
% -spec xaire_eval_l_int2(string(), any(), any(), integer()) -> any().
xaire_eval_l_int2(Op, A, B, W) ->
    Wty = case (W == 64) of
        true -> "i64";
        false -> ("i" ++ al_str(W))
    end,
    case Op of
        "l.add" -> {values, true, xaire_mk_int_typed((A + B), Wty)};
        "l.sub" -> {values, true, xaire_mk_int_typed((A - B), Wty)};
        "l.mul" -> {values, true, xaire_mk_int_typed((A * B), Wty)};
        "l.and" -> {values, true, xaire_mk_int_typed(xaire_u64_and(A, B), Wty)};
        "l.or" -> {values, true, xaire_mk_int_typed(xaire_u64_or(A, B), Wty)};
        "l.xor" -> {values, true, xaire_mk_int_typed(xaire_u64_xor(A, B), Wty)};
        "l.shl" -> {values, true, xaire_mk_i64(xaire_int_wrap((xaire_uwrap(A, W) * xaire_pow2(al_mod(B, 64))), W))};
        "l.shr" -> {values, true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_uwrap(A, W), xaire_pow2(al_mod(B, 64))), W))};
        "l.sar" -> {values, true, xaire_mk_i64(xaire_int_wrap(al_div(xaire_int_wrap(A, W), xaire_pow2(al_mod(B, 64))), W))};
        AlCase_1 when AlCase_1 =:= "l.sdiv"; AlCase_1 =:= "l.srem" -> Sa = xaire_int_wrap(A, W),
        Sb = xaire_int_wrap(B, W),
        Wmin = (0 - xaire_pow2((W - 1))),
        case (Sb == 0) of
            true -> xaire_trap("div0", (Op ++ " division by zero"));
            false -> case ((Sa == Wmin) andalso (Sb == -1)) of
                true -> {values, true, xaire_mk_i64(
    case (Op =:= "l.sdiv") of
        true -> Wmin;
        false -> 0
    end
)};
                false -> {values, true, xaire_mk_i64(
    xaire_int_wrap(
        case (Op =:= "l.sdiv") of
            true -> xaire_trunc_div(Sa, Sb);
            false -> xaire_trunc_rem(Sa, Sb)
        end,
        W
    )
)}
            end
        end;
        AlCase_2 when AlCase_2 =:= "l.udiv"; AlCase_2 =:= "l.urem" -> Ua = xaire_uwrap(A, W),
        Ub = xaire_uwrap(B, W),
        case (Ub == 0) of
            true -> xaire_trap("div0", (Op ++ " division by zero"));
            false ->
                {values, true, xaire_mk_i64(
    xaire_int_wrap(
        case (Op =:= "l.udiv") of
            true -> al_div(Ua, Ub);
            false -> al_mod(Ua, Ub)
        end,
        W
    )
)}
        end;
        "l.mulh" -> {values, true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_i64_wrap(A) * xaire_i64_wrap(B)), xaire_u64_mod())))};
        "l.umulh" -> {values, true, xaire_mk_i64(xaire_i64_wrap(al_div((xaire_uwrap(A, 64) * xaire_uwrap(B, 64)), xaire_u64_mod())))};
        "l.rotr32" -> {values, true, xaire_mk_i64(xaire_rotr32(A, B, W))};
        _ -> xaire_trap("user", ("unknown l int2 op " ++ Op))
    end.

%% Maps a host boxed tag-5 value (vec, struct, map, f64, typed vecs, etc.) to its Alien heap header subtag byte.
xaire_host_tag5_subtag(Dv) ->
    case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
        true -> 104;
        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
            true -> Ki = xaire_kind_info(al_nth(1, Dv)),
            case (Ki =:= nil orelse Ki =:= []) of
                true -> 104;
                false -> al_nth(0, Ki)
            end;
            false -> case is_map(Dv) of
                true -> 168;
                false -> case is_float(Dv) of
                    true -> 216;
                    false -> case al_truthy(slicep(Dv)) of
                        true -> 200;
                        false -> case al_truthy(strbufp(Dv)) of
                            true -> 208;
                            false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                true -> 56;
                                false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                    true -> 88;
                                    false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                        true -> 136;
                                        false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                            true -> 184;
                                            false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                                true -> 248;
                                                false -> case is_pid(Dv) of
                                                    true -> 72;
                                                    false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_future) orelse
                                                        al_truthy(xaire_tag_head_p(Dv, 'xaire-fut'))) of
                                                        true -> 176;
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

%% Fast-path `l.load*` over host-represented boxed values (pairs, closures, f64, vecs, strings, maps, headers at -5).
% -spec xaire_host_load_shortcut(string(), any(), any(), any(), xaae_gen_set()) -> any().
xaire_host_load_shortcut(Op, Mty, Base, Off, Dgen) ->
    case (not ((Op =:= "l.load") orelse (Op =:= "l.load.imm") orelse (Op =:= "l.load.vol"))) of
        true -> {values, nil, nil};
        false ->
            {values, Okd, Dv} = xaire_deref(Base, Dgen),
            case (Okd =:= nil orelse Okd =:= []) of
                true -> {values, err, Dv};
                false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                    (not al_truthy(xaire_raw_p(Dv))) andalso
                    (not al_truthy(xaire_special_val_p(Dv)))) of
                    true -> case (Off == 7) of
                        true -> {values, true, al_car(Dv)};
                        false -> case (Off == 15) of
                            true -> {values, true, al_cdr(Dv)};
                            false -> {values, nil, nil}
                        end
                    end;
                    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-clo')) of
                        true -> case ((Off >= 36) andalso (al_mod((Off - 36), 8) == 0)) of
                            true ->
                                Idx = al_div((Off - 36), 8),
                                Caps = al_nth(2, Dv),
                                case ((Idx >= 0) andalso (Idx < xaire_list_len(Caps))) of
                                    true -> {values, true, al_nth(Idx, Caps)};
                                    false -> {values, nil, nil}
                                end;
                            false -> {values, nil, nil}
                        end;
                        false -> case (is_float(Dv) andalso (Off == 3)) of
                            true -> {values, true, xaire_mk_f64(Dv)};
                            false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
                                    (Off >= 11) andalso
                                    (al_mod((Off - 11), 8) == 0)) of
                                    true -> Idx_1 = al_div((Off - 11), 8),
                                    case ((Idx_1 >= 0) andalso (Idx_1 < al_len(Dv))) of
                                        true -> {values, true, al_at(Dv, Idx_1)};
                                        false -> {values, nil, nil}
                                    end;
                                    false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                        true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                        false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
                                            (Mty =:= "i64") andalso
                                            (Off >= 11) andalso
                                            (al_mod((Off - 11), 8) == 0)) of
                                            true -> Idx_2 = al_div((Off - 11), 8),
                                            case ((Idx_2 >= 0) andalso (Idx_2 < al_len(Dv))) of
                                                true -> {values, true, xaire_mk_i64(al_at(Dv, Idx_2))};
                                                false -> {values, nil, nil}
                                            end;
                                            false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                                true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                                false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
                                                    (Mty =:= "f64") andalso
                                                    (Off >= 11) andalso
                                                    (al_mod((Off - 11), 8) == 0)) of
                                                    true -> Idx_3 = al_div((Off - 11), 8),
                                                    case ((Idx_3 >= 0) andalso (Idx_3 < al_len(Dv))) of
                                                        true -> {values, true, xaire_mk_f64(al_at(Dv, Idx_3))};
                                                        false -> {values, nil, nil}
                                                    end;
                                                    false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                                        true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                                        false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                                            true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                                            false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (Off == 3)) of
                                                                true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                                                false -> case (is_list(Dv) andalso (Off == 6)) of
                                                                    true -> {values, true, xaire_mk_i64(al_len(Dv))};
                                                                    false -> case (is_list(Dv) andalso (Mty =:= "i8") andalso (Off >= 14)) of
                                                                        true -> Idx_4 = (Off - 14),
                                                                        case ((Idx_4 >= 0) andalso (Idx_4 < al_len(Dv))) of
                                                                            true -> {values, true, xaire_mk_int_typed(al_at(Dv, Idx_4), "i8")};
                                                                            false -> case (Idx_4 == al_len(Dv)) of
                                                                                true -> {values, true, xaire_mk_int_typed(0, "i8")};
                                                                                false -> {values, nil, nil}
                                                                            end
                                                                        end;
                                                                        false -> case (is_list(Dv) andalso (Mty =:= "i64") andalso (Off >= 14) andalso ((Off - 14) < al_len(Dv))) of
                                                                            true -> {values, true, xaire_mk_i64(xaire_str_word(Dv, (Off - 14), 0, 1, 0))};
                                                                            false -> case (is_list(Dv) andalso ((Mty =:= "i16") orelse (Mty =:= "i32") orelse (Mty =:= "i64"))) of
                                                                                true -> Word = xaire_host_str_load(Dv, (Off + 2), xaire_type_bytes(Mty), 0, 0),
                                                                                case (Word =:= nil orelse Word =:= []) of
                                                                                    true -> {values, nil, nil};
                                                                                    false -> {values, true, xaire_mk_int_typed(Word, Mty)}
                                                                                end;
                                                                                false -> case (is_list(Dv) andalso
                                                                                    ((Mty =:= "f64") orelse (Mty =:= "f32")) andalso
                                                                                    (Off >= 14) andalso
                                                                                    (((Off - 14) + case (Mty =:= "f64") of
                                                                                        true -> 8;
                                                                                        false -> 4
                                                                                    end) =< al_len(Dv))) of
                                                                                    true -> {values, true, xaire_mk_f64(
    case (Mty =:= "f64") of
        true -> bytes_f64_at(Dv, (Off - 14));
        false -> bytes_f32_at(Dv, (Off - 14))
    end
)};
                                                                                    false -> case (is_map(Dv) andalso (Off == 3)) of
                                                                                        true -> {values, true, xaire_mk_i64(xaire_map_count(Dv))};
                                                                                        false -> case (is_map(Dv) andalso (Off == 11)) of
                                                                                            true -> case (xaire_map_count(Dv) == 0) of
                                                                                                true -> {values, true, nil};
                                                                                                false -> {values, true, ['xaire-hamt-fallback']}
                                                                                            end;
                                                                                            false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-hamt-fallback')) andalso (Off == 3)) of
                                                                                                true -> {values, true, xaire_mk_i64(4294967296)};
                                                                                                false -> case (((Dv =:= true) orelse ((not (Dv =:= nil orelse Dv =:= [])) andalso is_atom(Dv))) andalso
                                                                                                    (Mty =:= "val") andalso
                                                                                                    (Off == 5)) of
                                                                                                    true -> {values, true, case (Dv =:= true) of
    true -> "t";
    false -> string:lowercase(al_str(Dv))
end};
                                                                                                    false -> case ((not (Dv =:= nil orelse Dv =:= [])) andalso is_atom(Dv) andalso (Off == 13)) of
                                                                                                        true -> {values, true, xaire_mk_i64(0)};
                                                                                                        false -> case (Off == -5) of
                                                                                                            true -> St5 = xaire_host_tag5_subtag(Dv),
                                                                                                            case (St5 =:= nil orelse St5 =:= []) of
                                                                                                                true -> {values, nil, nil};
                                                                                                                false ->
                                                                                                                    Totb = case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                                                                                                        true -> (16 + (al_len(Dv) * 8));
                                                                                                                        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                                                                                            true -> case (al_nth(1, Dv) =:= "vec") of
                                                                                                                                true -> (16 + (xaire_list_len(al_nth(2, Dv)) * 8));
                                                                                                                                false -> ((1 + xaire_list_len(al_nth(2, Dv))) * 8)
                                                                                                                            end;
                                                                                                                            false -> 16
                                                                                                                        end
                                                                                                                    end,
                                                                                                                    {values, true, xaire_mk_i64(((Totb * 256) + St5))}
                                                                                                            end;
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
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Byte at object offset `o` of a host string's heap image (header word, length word, payload, NUL terminator), or nil
%% outside the object.
% local
% -spec xaire_host_str_byte(string(), integer()) -> any().
xaire_host_str_byte(S, O) ->
    N = al_len(S),
    case ((O < 0) orelse (O > (16 + N))) of
        true -> nil;
        false -> case (O < 8) of
            true -> al_mod(al_div(((((N + 24) - al_mod((N + 24), 8)) * 256) + 16), xaire_pow2((8 * O))), 256);
            false -> case (O < 16) of
                true -> al_mod(al_div(N, xaire_pow2((8 * (O - 8)))), 256);
                false -> case (O < (16 + N)) of
                    true -> al_at(S, (O - 16));
                    false -> 0
                end
            end
        end
    end.

%% Little-endian `w`-byte word at object offset `o` of a host string's heap image (the unaligned word loads read the
%% length word and payload), or nil when any byte lies outside the object.
% local
% -spec xaire_host_str_load(string(), integer(), integer(), integer(), any()) -> any().
xaire_host_str_load(S, O, W, K, Acc) ->
    case (K >= W) of
        true -> Acc;
        false ->
            B = xaire_host_str_byte(S, (O + K)),
            case (B =:= nil orelse B =:= []) of
                true -> nil;
                false -> xaire_host_str_load(S, O, W, (K + 1), (Acc + (B * xaire_pow2((8 * K)))))
            end
    end.

%% Fast-path indexed `l.loadx` over host vectors (scale 8, disp 11) and strings (i8 payload bytes; i16, i32 and i64
%% words anywhere in the string object; f64 and f32 payload floats, f32 held widened like every interpreted f32).
% -spec xaire_host_loadx_shortcut(any(), any(), any(), any(), any(), xaae_gen_set()) -> any().
xaire_host_loadx_shortcut(Base, Idx, Scale, Disp, Mty, Dgen) ->
    {values, Okd, Dv} = xaire_deref(Base, Dgen),
    case (Okd =:= nil orelse Okd =:= []) of
        true -> {values, err, Dv};
        false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
            (Mty =:= "val") andalso
            (Scale == 8) andalso
            (Disp == 11) andalso
            (Idx >= 0) andalso
            (Idx < al_len(Dv))) of
            true -> {values, true, al_at(Dv, Idx)};
            false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
                (Mty =:= "i64") andalso
                (Scale == 8) andalso
                (Disp == 11) andalso
                (Idx >= 0) andalso
                (Idx < al_len(Dv))) of
                true -> {values, true, xaire_mk_i64(al_at(Dv, Idx))};
                false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso
                    (Mty =:= "f64") andalso
                    (Scale == 8) andalso
                    (Disp == 11) andalso
                    (Idx >= 0) andalso
                    (Idx < al_len(Dv))) of
                    true -> {values, true, xaire_mk_f64(al_at(Dv, Idx))};
                    false -> case (is_list(Dv) andalso
                        (Mty =:= "i8") andalso
                        (Scale == 1) andalso
                        ((Idx + (Disp - 14)) >= 0) andalso
                        ((Idx + (Disp - 14)) =< al_len(Dv))) of
                        true -> P = (Idx + (Disp - 14)),
                        {values, true, xaire_mk_int_typed(
    case (P < al_len(Dv)) of
        true -> al_at(Dv, P);
        false -> 0
    end,
    "i8"
)};
                        false -> case (is_list(Dv) andalso ((Mty =:= "i16") orelse (Mty =:= "i32") orelse (Mty =:= "i64"))) of
                            true -> Word = xaire_host_str_load(Dv, ((Idx * Scale) + (Disp + 2)), xaire_type_bytes(Mty), 0, 0),
                            case (Word =:= nil orelse Word =:= []) of
                                true -> {values, err, [trap, "bounds", ("l.loadx " ++ al_str(Mty) ++ " outside the string object")]};
                                false -> {values, true, xaire_mk_int_typed(Word, Mty)}
                            end;
                            false -> case (is_list(Dv) andalso ((Mty =:= "f64") orelse (Mty =:= "f32"))) of
                                true -> P_1 = (((Idx * Scale) + Disp) - 14),
                                case ((P_1 < 0) orelse
                                    ((P_1 + case (Mty =:= "f64") of
                                        true -> 8;
                                        false -> 4
                                    end) > al_len(Dv))) of
                                    true -> {values, err, [trap, "bounds", ("l.loadx " ++ al_str(Mty) ++ " outside the string payload")]};
                                    false ->
                                        {values, true, xaire_mk_f64(
    case (Mty =:= "f64") of
        true -> bytes_f64_at(Dv, P_1);
        false -> bytes_f32_at(Dv, P_1)
    end
)}
                                end;
                                false -> {values, nil, nil}
                            end
                        end
                    end
                end
            end
        end
    end.

%% Evaluates 64-bit overflow- and carry/borrow-flagging ops (`l.add.ovf`, `l.sub.ovf`, `l.mul.ovf`, `l.add.c`, `l.sub.c`).
% -spec xaire_eval_l_ovf(string(), any(), any()) -> any().
xaire_eval_l_ovf(Op, A, B) ->
    Sa = xaire_i64_wrap(A),
    Sb = xaire_i64_wrap(B),
    case (Op =:= "l.add.ovf") of
        true -> Sum = (Sa + Sb),
        Res = xaire_i64_wrap(Sum),
        {values, true, [xaire_mk_i64(Res), xaire_mk_b1((not (Sum == Res)))]};
        false -> case (Op =:= "l.sub.ovf") of
            true -> Diff = (Sa - Sb),
            Res_1 = xaire_i64_wrap(Diff),
            {values, true, [xaire_mk_i64(Res_1), xaire_mk_b1((not (Diff == Res_1)))]};
            false -> case (Op =:= "l.mul.ovf") of
                true -> Prod = (Sa * Sb),
                Res_2 = xaire_i64_wrap(Prod),
                {values, true, [xaire_mk_i64(Res_2), xaire_mk_b1((not (Prod == Res_2)))]};
                false -> case (Op =:= "l.add.c") of
                    true -> Ua = xaire_uwrap(A, 64),
                    Ub = xaire_uwrap(B, 64),
                    Usum = (Ua + Ub),
                    Carry = (Usum >= xaire_u64_mod()),
                    {values, true, [xaire_mk_i64(xaire_i64_wrap(Usum)), xaire_mk_b1(Carry)]};
                    false -> case (Op =:= "l.sub.c") of
                        true -> Ua_1 = xaire_uwrap(A, 64),
                        Ub_1 = xaire_uwrap(B, 64),
                        Borrow = (Ua_1 < Ub_1),
                        {values, true, [xaire_mk_i64(xaire_i64_wrap((Ua_1 - Ub_1))), xaire_mk_b1(Borrow)]};
                        false -> {values, nil, [trap, "user", ("unknown ovf op " ++ Op)]}
                    end
                end
            end
        end
    end.

%% Evaluates signed and unsigned 64-bit AIR-L integer comparisons (`l.eq`..`l.uge`) returning a `b1`.
% -spec xaire_eval_l_cmp(string(), any(), any()) -> any().
xaire_eval_l_cmp(Op, A, B) ->
    Sa = xaire_i64_wrap(A),
    Sb = xaire_i64_wrap(B),
    Ua = xaire_uwrap(A, 64),
    Ub = xaire_uwrap(B, 64),
    xaire_mk_b1(
        case (Op =:= "l.eq") of
            true -> (Ua == Ub);
            false -> case (Op =:= "l.ne") of
                true -> (not (Ua == Ub));
                false -> case (Op =:= "l.lt") of
                    true -> (Sa < Sb);
                    false -> case (Op =:= "l.le") of
                        true -> (Sa =< Sb);
                        false -> case (Op =:= "l.gt") of
                            true -> (Sa > Sb);
                            false -> case (Op =:= "l.ge") of
                                true -> (Sa >= Sb);
                                false -> case (Op =:= "l.ult") of
                                    true -> (Ua < Ub);
                                    false -> case (Op =:= "l.ule") of
                                        true -> (Ua =< Ub);
                                        false -> case (Op =:= "l.ugt") of
                                            true -> (Ua > Ub);
                                            false -> case (Op =:= "l.uge") of
                                                true -> (Ua >= Ub);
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
    ).

%% Evaluates AIR-L scalar IEEE-754 f64/f32 arithmetic, sqrt, exact FMA, and float/int conversions with INT64_MIN sentinel.
% -spec xaire_eval_l_float(string(), xaae_any_list(), any()) -> any().
xaire_eval_l_float(Op, Args, D0ty) ->
    IsF32 = (D0ty =:= "f32"),
    case Op of
        AlCase_1 when AlCase_1 =:= "l.fadd"; AlCase_1 =:= "l.fsub"; AlCase_1 =:= "l.fmul"; AlCase_1 =:= "l.fdiv" -> xaire_req_min_arity(
            2,
            Op,
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(b(xaire_req_f64(al_nth(1, Args), Op))),
                begin
                    R = case Op of
                        "l.fadd" -> (a + b);
                        "l.fsub" -> (a - b);
                        "l.fmul" -> (a * b);
                        _ -> (a / b)
                    end,
                    {values, true, xaire_mk_f64(
                    case al_truthy(IsF32) of
                        true -> xaire_round_f32(R);
                        false -> R
                    end
                )}
                end
            )
        );
        AlCase_2 when AlCase_2 =:= "l.fmin"; AlCase_2 =:= "l.fmax" -> xaire_req_min_arity(
            2,
            Op,
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(b(xaire_req_f64(al_nth(1, Args), Op))),
                {values, true, xaire_mk_f64(
                    case al_truthy(xaire_fcmp(
                        case (Op =:= "l.fmin") of
                            true -> "olt";
                            false -> "ogt"
                        end,
                        a,
                        b
                    )) of
                        true -> a;
                        false -> b
                    end
                )}
            )
        );
        "l.fsqrt" -> xaire_req_min_arity(
            1,
            "l.fsqrt",
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(),
                begin
                    R_1 = f64sqrt(a),
                    {values, true, xaire_mk_f64(
                    case al_truthy(IsF32) of
                        true -> xaire_round_f32(R_1);
                        false -> R_1
                    end
                )}
                end
            )
        );
        AlCase_3 when AlCase_3 =:= "l.ffloor"; AlCase_3 =:= "l.fceil"; AlCase_3 =:= "l.ftrunc" -> xaire_req_min_arity(
            1,
            Op,
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(),
                begin
                    R_2 = case Op of
                        "l.ffloor" -> math:floor(a);
                        "l.fceil" -> math:ceil(a);
                        _ -> al_f64_trunc(a)
                    end,
                    {values, true, xaire_mk_f64(R_2)}
                end
            )
        );
        "l.fma" -> xaire_req_min_arity(
            3,
            "l.fma",
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(b(xaire_req_f64(al_nth(1, Args), Op)), c(xaire_req_f64(al_nth(2, Args), Op))),
                {values, true, xaire_mk_f64(
                    case al_truthy(IsF32) of
                        true -> xaire_f32_fma(a, b, c);
                        false -> xaire_f64_fma(a, b, c)
                    end
                )}
            )
        );
        "l.fmsub" -> xaire_req_min_arity(
            3,
            "l.fmsub",
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(b(xaire_req_f64(al_nth(1, Args), Op)), c(xaire_req_f64(al_nth(2, Args), Op))),
                begin
                    Nb = xaire_f64_neg_bits(b),
                    {values, true, xaire_mk_f64(
                    case al_truthy(IsF32) of
                        true -> xaire_f32_fma(a, Nb, c);
                        false -> xaire_f64_fma(a, Nb, c)
                    end
                )}
                end
            )
        );
        "l.f16.widen" -> xaire_req_min_arity(
            1,
            Op,
            Args,
            xaire_ok_star_(
                (h(xaire_req_int(al_car(Args), Op)))(),
                {values, true, xaire_mk_f64(xaire_bits32_to_f64(xaire_f16_widen_bits(xaire_uwrap(h, 16))))}
            )
        );
        "l.f16.narrow" -> xaire_req_min_arity(
            1,
            Op,
            Args,
            xaire_ok_star_(
                (f(xaire_req_f64(al_car(Args), Op)))(),
                {values, true, xaire_mk_i64(xaire_f16_narrow_bits(xaire_f64_to_bits32(f)))}
            )
        );
        "l.cvt.i64.f64" -> xaire_req_min_arity(
            1,
            "l.cvt.i64.f64",
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(),
                {values, true, xaire_mk_i64(xaire_cvt_f64_to_i64(a))}
            )
        );
        "l.cvt.f64.i64" -> xaire_req_min_arity(
            1,
            "l.cvt.f64.i64",
            Args,
            xaire_ok_star_(
                (a(xaire_req_int(al_nth(0, Args), Op)))(),
                {values, true, xaire_mk_f64(al_f64(xaire_i64_wrap(a)))}
            )
        );
        "l.cvt.f32.f64" -> xaire_req_min_arity(
            1,
            "l.cvt.f32.f64",
            Args,
            xaire_ok_star_(
                (a(xaire_req_f64(al_nth(0, Args), Op)))(),
                {values, true, xaire_mk_f64(xaire_round_f32(a))}
            )
        );
        "l.cvt.f64.f32" -> xaire_req_min_arity(
            1,
            "l.cvt.f64.f32",
            Args,
            xaire_ok_star_((a(xaire_req_f64(al_nth(0, Args), Op)))(), {values, true, xaire_mk_f64(a)})
        );
        _ -> xaire_trap("user", ("unknown float op " ++ Op))
    end.

%% SIMD helpers (float lanes stored as raw bits u64/u32)
%% Decodes a raw binary32 or binary64 SIMD lane bit pattern into a host f64.
% -spec xaire_simd_lane_to_f64(string(), any()) -> float().
xaire_simd_lane_to_f64(Ety, Bits) ->
    case (Ety =:= "f32") of
        true -> xaire_bits32_to_f64(Bits);
        false -> xaire_bits_to_f64(Bits)
    end.

%% Encodes a host f64 into a raw binary32 or binary64 SIMD lane bit pattern.
% -spec xaire_simd_f64_to_lane(string(), float()) -> any().
xaire_simd_f64_to_lane(Ety, Fv) ->
    case (Ety =:= "f32") of
        true -> xaire_f64_to_bits32(Fv);
        false -> xaire_f64_to_bits(Fv)
    end.

%% Computes single-lane SIMD addition with binary32/binary64 float rounding or width-masked integer wrap.
% -spec xaire_simd_lane_add(string(), any(), any()) -> any().
xaire_simd_lane_add(Ety, A, B) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true ->
            Fa = xaire_simd_lane_to_f64(Ety, A),
            Fb = xaire_simd_lane_to_f64(Ety, B),
            xaire_simd_f64_to_lane(
                Ety,
                begin
                    R = (Fa + Fb),
                    case (Ety =:= "f32") of
                        true -> xaire_round_f32(R);
                        false -> R
                    end
                end
            );
        false -> xaire_int_wrap((A + B), xaire_type_bits(Ety))
    end.

%% Computes single-lane SIMD subtraction with binary32/binary64 float rounding or width-masked integer wrap.
% -spec xaire_simd_lane_sub(string(), any(), any()) -> any().
xaire_simd_lane_sub(Ety, A, B) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true ->
            Fa = xaire_simd_lane_to_f64(Ety, A),
            Fb = xaire_simd_lane_to_f64(Ety, B),
            xaire_simd_f64_to_lane(
                Ety,
                begin
                    R = (Fa - Fb),
                    case (Ety =:= "f32") of
                        true -> xaire_round_f32(R);
                        false -> R
                    end
                end
            );
        false -> xaire_int_wrap((A - B), xaire_type_bits(Ety))
    end.

%% Computes single-lane SIMD multiplication with binary32/binary64 float rounding or width-masked integer wrap.
% -spec xaire_simd_lane_mul(string(), any(), any()) -> any().
xaire_simd_lane_mul(Ety, A, B) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true ->
            Fa = xaire_simd_lane_to_f64(Ety, A),
            Fb = xaire_simd_lane_to_f64(Ety, B),
            xaire_simd_f64_to_lane(
                Ety,
                begin
                    R = (Fa * Fb),
                    case (Ety =:= "f32") of
                        true -> xaire_round_f32(R);
                        false -> R
                    end
                end
            );
        false -> xaire_int_wrap((A * B), xaire_type_bits(Ety))
    end.

%% Computes single-lane SIMD fused multiply-add using exact single-rounding FMA for floats or wrapped int math.
% -spec xaire_simd_lane_fma(string(), any(), any(), any()) -> any().
xaire_simd_lane_fma(Ety, A, B, C) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true ->
            Fa = xaire_simd_lane_to_f64(Ety, A),
            Fb = xaire_simd_lane_to_f64(Ety, B),
            Fc = xaire_simd_lane_to_f64(Ety, C),
            xaire_simd_f64_to_lane(
                Ety,
                case (Ety =:= "f32") of
                    true -> xaire_f32_fma(Fa, Fb, Fc);
                    false -> xaire_f64_fma(Fa, Fb, Fc)
                end
            );
        false -> xaire_int_wrap(((A * B) + C), xaire_type_bits(Ety))
    end.

%% Computes single-lane SIMD equality mask (all-ones bitmask on equal non-NaN lanes, 0 otherwise).
% -spec xaire_simd_lane_cmpeq(string(), any(), any()) -> any().
xaire_simd_lane_cmpeq(Ety, A, B) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true -> Fa = xaire_simd_lane_to_f64(Ety, A),
        Fb = xaire_simd_lane_to_f64(Ety, B),
        Eqp = ((Fa == Fa) andalso (Fb == Fb) andalso (Fa == Fb)),
        case al_truthy(Eqp) of
            true ->
                case (Ety =:= "f32") of
                    true -> 4294967295;
                    false -> 18446744073709551615
                end;
            false -> 0
        end;
        false -> case (A == B) of
            true -> -1;
            false -> 0
        end
    end.

%% Computes single-lane SIMD signed greater-than mask (all-ones bitmask on ordered a > b, 0 otherwise).
% -spec xaire_simd_lane_cmpgt(string(), any(), any()) -> any().
xaire_simd_lane_cmpgt(Ety, A, B) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true -> Fa = xaire_simd_lane_to_f64(Ety, A),
        Fb = xaire_simd_lane_to_f64(Ety, B),
        Gtp = ((Fa == Fa) andalso (Fb == Fb) andalso (Fa > Fb)),
        case al_truthy(Gtp) of
            true ->
                case (Ety =:= "f32") of
                    true -> 4294967295;
                    false -> 18446744073709551615
                end;
            false -> 0
        end;
        false -> case (A > B) of
            true -> -1;
            false -> 0
        end
    end.

%% Computes single-lane SIMD min (`min-p = t`: a < b ? a : b) or max (`min-p = nil`: a > b ? a : b), matching SSE min/max.
% -spec xaire_simd_lane_minmax(string(), any(), any(), boolean()) -> any().
xaire_simd_lane_minmax(Ety, A, B, MinP) ->
    case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
        true -> Fa = xaire_simd_lane_to_f64(Ety, A),
        Fb = xaire_simd_lane_to_f64(Ety, B),
        TakeA = case (Fa == Fa) of
            true ->
                case (Fb == Fb) of
                    true ->
                        case al_truthy(MinP) of
                            true -> (Fa < Fb);
                            false -> (Fa > Fb)
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        case al_truthy(TakeA) of
            true -> A;
            false -> B
        end;
        false -> case al_truthy(MinP) of
            true -> case (A < B) of
                true -> A;
                false -> B
            end;
            false -> case (A > B) of
                true -> A;
                false -> B
            end
        end
    end.

%% Applies a binary lane op (`v.add`, `v.mul`, `v.min`, `v.max`, `v.cmpeq`, `v.cmpgt`) pairwise across two SIMD lane lists.
% -spec xaire_simd_map2(string(), string(), xaae_any_list(), xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_simd_map2(Op, Ety, Xs, Ys, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Xs),
            B = al_car(Ys),
            R = case (Op =:= "v.add") of
                true -> xaire_simd_lane_add(Ety, A, B);
                false -> case (Op =:= "v.sub") of
                    true -> xaire_simd_lane_sub(Ety, A, B);
                    false -> case (Op =:= "v.mul") of
                        true -> xaire_simd_lane_mul(Ety, A, B);
                        false -> case (Op =:= "v.min") of
                            true -> xaire_simd_lane_minmax(Ety, A, B, true);
                            false -> case (Op =:= "v.max") of
                                true -> xaire_simd_lane_minmax(Ety, A, B, nil);
                                false -> case (Op =:= "v.cmpgt") of
                                    true -> xaire_simd_lane_cmpgt(Ety, A, B);
                                    false -> xaire_simd_lane_cmpeq(Ety, A, B)
                                end
                            end
                        end
                    end
                end
            end,
            xaire_simd_map2(Op, Ety, al_cdr(Xs), al_cdr(Ys), al_cons(R, Acc))
    end.

%% Lane-wise `v.div` (xs[i] / ys[i]) or `v.sqrt` (sqrt of xs[i]) over f64 bit-pattern lanes, with the host IEEE-754
%% `f64/` and `f64sqrt` that scalar `l.fdiv` / `l.fsqrt` use (so every lane is bit-identical to the scalar op).
% -spec xaire_simd_fdiv_sqrt_loop(string(), xaae_any_list(), xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_simd_fdiv_sqrt_loop(Op, Xs, Ys, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            A = xaire_simd_lane_to_f64("f64", al_car(Xs)),
            R = case (Op =:= "v.div") of
                true -> (A / xaire_simd_lane_to_f64("f64", al_car(Ys)));
                false -> f64sqrt(A)
            end,
            xaire_simd_fdiv_sqrt_loop(
                Op,
                al_cdr(Xs),
                al_cdr(Ys),
                al_cons(xaire_simd_f64_to_lane("f64", R), Acc)
            )
    end.

%% Applies bitwise `v.or`/`v.and`/`v.xor` lane-wise on integer or raw float bit patterns.
xaire_simd_bit_loop(Op, Ety, Xs, Ys, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            K = case (Op =:= "v.and") of
                true -> 0;
                false -> case (Op =:= "v.or") of
                    true -> 1;
                    false -> 2
                end
            end,
            R = case ((Ety =:= "f64") orelse (Ety =:= "f32")) of
                true -> xaire_u64_binop(al_car(Xs), al_car(Ys), K);
                false ->
                    W = xaire_type_bits(Ety),
                    xaire_int_wrap(xaire_u64_binop(xaire_uwrap(al_car(Xs), W), xaire_uwrap(al_car(Ys), W), K), W)
            end,
            xaire_simd_bit_loop(Op, Ety, al_cdr(Xs), al_cdr(Ys), al_cons(R, Acc))
    end.

%% Widens the n low lanes for `v.widen`: f32 bit patterns to f64 bit patterns, i32 lanes (already sign-wrapped) to i64.
xaire_simd_widen_loop(Sety, Dety, Xs, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xaire_simd_widen_loop(
                Sety,
                Dety,
                al_cdr(Xs),
                (N - 1),
                al_cons(case (Dety =:= "f64") of
                    true -> xaire_simd_f64_to_lane("f64", xaire_simd_lane_to_f64(Sety, al_car(Xs)));
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% Drops the first k lanes of a lane list.
xaire_simd_drop(Xs, K) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xaire_simd_drop(al_cdr(Xs), (K - 1))
    end.

%% Takes the first n lanes of a lane list.
xaire_simd_take(Xs, N, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> lists:reverse(Acc);
        false -> xaire_simd_take(al_cdr(Xs), (N - 1), al_cons(al_car(Xs), Acc))
    end.

%% Applies `xaire-simd-lane-fma` element-wise across three SIMD lane lists for `v.fma`.
% -spec xaire_simd_map3(string(), xaae_any_list(), xaae_any_list(), xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_simd_map3(Ety, Xs, Ys, Zs, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse
        (Ys =:= nil orelse Ys =:= []) orelse
        (Zs =:= nil orelse Zs =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xaire_simd_map3(
                Ety,
                al_cdr(Xs),
                al_cdr(Ys),
                al_cdr(Zs),
                al_cons(xaire_simd_lane_fma(Ety, al_car(Xs), al_car(Ys), al_car(Zs)), Acc)
            )
    end.

%% Builds a lane list of length n filled with a single broadcast scalar value.
% -spec xaire_simd_bcast_loop(integer(), A, list(A)) -> list(A).
xaire_simd_bcast_loop(N, V, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xaire_simd_bcast_loop((N - 1), V, al_cons(V, Acc))
    end.

%% Loads n contiguous little-endian SIMD lanes from virtual memory (keeping float lanes as raw bits).
% -spec xaire_simd_load_loop(xaae_mem_map(), any(), string(), integer(), integer(), integer(), xaae_any_list()) -> xaae_any_list().
xaire_simd_load_loop(Mem, Addr, Ety, Eb, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Raw = case (Ety =:= "f64") of
                true -> xaire_read_bytes_le_loop(Mem, (Addr + (I * Eb)), 0, 8, 0);
                false -> case (Ety =:= "f32") of
                    true -> xaire_read_bytes_le_loop(Mem, (Addr + (I * Eb)), 0, 4, 0);
                    false -> xaire_unwrap_int(xaire_mem_load(Mem, (Addr + (I * Eb)), Ety))
                end
            end,
            xaire_simd_load_loop(Mem, Addr, Ety, Eb, al_wrap((I + 1)), N, al_cons(Raw, Acc))
    end.

%% Stores SIMD lane values contiguously into virtual memory in little-endian element order.
% -spec xaire_simd_store_loop(xaae_mem_map(), any(), string(), integer(), xaae_any_list(), integer()) -> xaae_mem_map().
xaire_simd_store_loop(Mem, Addr, Ety, Eb, Elems, I) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> Mem;
        false ->
            Nm = case (Ety =:= "f64") of
                true -> xaire_write_bytes_le_loop(Mem, (Addr + (I * Eb)), al_car(Elems), 0, 8);
                false -> case (Ety =:= "f32") of
                    true -> xaire_write_bytes_le_loop(Mem, (Addr + (I * Eb)), al_car(Elems), 0, 4);
                    false -> xaire_mem_store(Mem, (Addr + (I * Eb)), Ety, xaire_mk_i64(al_car(Elems)))
                end
            end,
            xaire_simd_store_loop(Nm, Addr, Ety, Eb, al_cdr(Elems), al_wrap((I + 1)))
    end.

%% Packs the sign/MSB bit of each SIMD lane into an integer bitmask for `v.movemask`.
% -spec xaire_simd_movemask_loop(string(), xaae_any_list(), any(), any()) -> any().
xaire_simd_movemask_loop(Ety, Elems, Bit, Acc) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> Acc;
        false ->
            El = al_car(Elems),
            Msb = case (Ety =:= "f64") of
                true -> (xaire_uwrap(El, 64) >= xaire_i64_half());
                false -> case (Ety =:= "f32") of
                    true -> (xaire_uwrap(El, 32) >= 2147483648);
                    false -> (xaire_int_wrap(El, xaire_type_bits(Ety)) < 0)
                end
            end,
            xaire_simd_movemask_loop(
                Ety,
                al_cdr(Elems),
                (Bit * 2),
                case al_truthy(Msb) of
                    true -> (Acc + Bit);
                    false -> Acc
                end
            )
    end.

%% Verifies that a SIMD vector value matches an optional explicit `(vec ETY LANES)` type operand.
% -spec xaire_simd_vec_matches_mty_p(xaae_any_list(), any()) -> boolean().
xaire_simd_vec_matches_mty_p(V0, Mty) ->
    ((Mty =:= nil orelse Mty =:= []) orelse
        ((is_list(Mty) andalso Mty =/= []) andalso
            (al_car(Mty) =:= vec) andalso
            (al_nth(1, Mty) =:= al_nth(1, V0)) andalso
            (al_nth(2, Mty) == xaire_list_len(al_nth(2, V0))))).

%% Checks whether a horizontal `v.reduce` reduction operator is valid for integer or float lanes.
% -spec xaire_simd_reduce_op_ok_p(string(), boolean()) -> boolean().
xaire_simd_reduce_op_ok_p(Rop, IsFl) ->
    case ((Rop =:= "add") orelse (Rop =:= "mul") orelse (Rop =:= "min") orelse (Rop =:= "max")) of
        true -> true;
        false -> case ((Rop =:= "and") orelse (Rop =:= "or") orelse (Rop =:= "xor")) of
            true -> (not al_truthy(IsFl));
            false -> nil
        end
    end.

%% Horizontally reduces SIMD lanes via add, mul, min, max, and, or, or xor for `v.reduce`.
%% Float add/mul accumulate in f64 (one final f32 rounding in the caller), and float min/max propagate NaN from any lane.
% -spec xaire_simd_reduce_loop(string(), string(), xaae_any_list(), any()) -> any().
xaire_simd_reduce_loop(Rop, Ety, Elems, Acc) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> Acc;
        false ->
            Raw = al_car(Elems),
            IsFl = ((Ety =:= "f64") orelse (Ety =:= "f32")),
            X = case al_truthy(IsFl) of
                true -> xaire_simd_lane_to_f64(Ety, Raw);
                false -> Raw
            end,
            Nxt = case (Rop =:= "mul") of
                true -> case al_truthy(IsFl) of
                    true -> (Acc * X);
                    false -> xaire_int_wrap((Acc * X), xaire_type_bits(Ety))
                end;
                false -> case (Rop =:= "min") of
                    true -> case al_truthy(IsFl) of
                        true -> case (not (Acc == Acc)) of
                            true -> Acc;
                            false -> case (not (X == X)) of
                                true -> X;
                                false -> case (X < Acc) of
                                    true -> X;
                                    false -> Acc
                                end
                            end
                        end;
                        false -> case (X < Acc) of
                            true -> X;
                            false -> Acc
                        end
                    end;
                    false -> case (Rop =:= "max") of
                        true -> case al_truthy(IsFl) of
                            true -> case (not (Acc == Acc)) of
                                true -> Acc;
                                false -> case (not (X == X)) of
                                    true -> X;
                                    false -> case (X > Acc) of
                                        true -> X;
                                        false -> Acc
                                    end
                                end
                            end;
                            false -> case (X > Acc) of
                                true -> X;
                                false -> Acc
                            end
                        end;
                        false -> case (Rop =:= "and") of
                            true -> xaire_int_wrap(xaire_u64_and(Acc, X), xaire_type_bits(Ety));
                            false -> case (Rop =:= "or") of
                                true -> xaire_int_wrap(xaire_u64_or(Acc, X), xaire_type_bits(Ety));
                                false -> case (Rop =:= "xor") of
                                    true -> xaire_int_wrap(xaire_u64_xor(Acc, X), xaire_type_bits(Ety));
                                    false -> case al_truthy(IsFl) of
                                        true -> (Acc + X);
                                        false -> xaire_int_wrap((Acc + X), xaire_type_bits(Ety))
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xaire_simd_reduce_loop(Rop, Ety, al_cdr(Elems), Nxt)
    end.

%% Models baseline x86-64 ISA capabilities reported by `l.cpu.has` (avx2, fma, the vectorizer's `avx2-fma` select, sse2,
%% sse4.2, lzcnt, tzcnt, popcnt, bmi1/2).
% -spec xaire_cpu_has_p(string()) -> boolean().
xaire_cpu_has_p(Feat) ->
    F = string:lowercase(Feat),
    ((F =:= "avx2") orelse
        (F =:= "fma") orelse
        (F =:= "avx2-fma") orelse
        (F =:= "sse2") orelse
        (F =:= "sse4.2") orelse
        (F =:= "lzcnt") orelse
        (F =:= "tzcnt") orelse
        (F =:= "popcnt") orelse
        (F =:= "bmi1") orelse
        (F =:= "bmi2")).

%% Separates an optional leading `imm-type` operand from the remaining instruction operands.
% -spec xaire_extract_mty_and_rest(xaae_any_list(), any()) -> {any(), xaae_any_list()}.
xaire_extract_mty_and_rest(Args, DefaultTy) ->
    case ((is_list(Args) andalso Args =/= []) andalso (al_car(al_car(Args)) =:= 'imm-type')) of
        true -> al_cons(al_nth(1, al_car(Args)), al_cdr(Args));
        false -> al_cons(DefaultTy, Args)
    end.

%% Performs width- and representation-exact equality comparison for atomic `l.cas` (bitwise for floats, width-masked for ints).
% -spec xaire_cas_eq_p(any(), any(), any()) -> boolean().
xaire_cas_eq_p(Mty, Cur, Expv) ->
    case (Mty =:= "val") of
        true -> case (al_truthy(xaire_tag_head_p(Cur, 'xaire-href')) andalso
            al_truthy(xaire_tag_head_p(Expv, 'xaire-href'))) of
            true -> ((al_nth(1, Cur) == al_nth(1, Expv)) andalso (al_nth(2, Cur) == al_nth(2, Expv)));
            false -> (Cur =:= Expv)
        end;
        false -> case (Mty =:= "f64") of
            true -> Fc = xaire_unwrap_f64(Cur),
            Fe = xaire_unwrap_f64(Expv),
            (is_float(Fc) andalso is_float(Fe) andalso (xaire_f64_to_bits(Fc) == xaire_f64_to_bits(Fe)));
            false -> case (Mty =:= "f32") of
                true -> Fc_1 = xaire_unwrap_f64(Cur),
                Fe_1 = xaire_unwrap_f64(Expv),
                (is_float(Fc_1) andalso
                    is_float(Fe_1) andalso
                    (xaire_f64_to_bits32(Fc_1) == xaire_f64_to_bits32(Fe_1)));
                false -> case (Mty =:= "b1") of
                    true -> (xaire_b1_true_p(Cur) =:= xaire_b1_true_p(Expv));
                    false -> W = xaire_type_bits(Mty),
                    Ic = xaire_unwrap_int(Cur),
                    Ie = xaire_unwrap_int(Expv),
                    (is_number(Ic) andalso is_number(Ie) andalso (xaire_uwrap(Ic, W) == xaire_uwrap(Ie, W)))
                end
            end
        end
    end.

%% Binds instruction result values `rvals` to `dsts`, checks facts, and advances the interpreter PC by 1.
% local
% -spec xaire_finish_vals(xaae_state(), xaae_any_list(), xaae_any_list(), xaae_any_list()) -> any().
xaire_finish_vals(St, Dsts, Rvals, Facts) ->
    Fn = xaire_st_fn(St),
    xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                Dsts,
                Rvals,
                xaire_st_env(St),
                Facts,
                xaire_st_chkf(St),
                xaire_st_dgen(St),
                xaire_st_mem(St),
                al_at(Fn, 1)
            )
        ))(),
        {values, true, xaire_st_with_pc(St, Fn, xaire_st_blk(St), al_wrap((xaire_st_pc(St) + 1)), nenv)}
    ).

%% Binds a single instruction result value `res` to `dsts`, checks facts, and advances the interpreter PC by 1.
% local
% -spec xaire_finish1(xaae_state(), xaae_any_list(), any(), xaae_any_list()) -> any().
xaire_finish1(St, Dsts, Res, Facts) ->
    xaire_finish_vals(St, Dsts, [Res], Facts).

%% Binds instruction results against updated memory `nm` and commits the new memory/heap/TC/fuel state.
% local
% -spec xaire_finish_mem(xaae_state(), xaae_any_list(), xaae_any_list(), xaae_any_list(), xaae_int_map(), xaae_mem_map(), integer(), xaae_mem_map(), integer(), xaae_int_map()) -> any().
xaire_finish_mem(St, Dsts, Rvals, Facts, Agen, Nm, Hp, Tc, Fcost, Asize) ->
    Fn = xaire_st_fn(St),
    xaire_ok_star_(
        (nenv(
            xaire_bind_dsts_loop(
                Dsts,
                Rvals,
                xaire_st_env(St),
                Facts,
                xaire_st_chkf(St),
                xaire_st_dgen(St),
                Nm,
                al_at(Fn, 1)
            )
        ))(),
        {values, true, xaire_st_with_mem(St, al_wrap((xaire_st_pc(St) + 1)), nenv, Agen, Nm, Hp, Tc, Fcost, Asize)}
    ).

%% Resolves a base pointer and byte offset into a live effective address, optionally enforcing atomic alignment `align-w`.
% local
% -spec xaire_resolve_mem_addr(any(), any(), string(), xaae_gen_set(), xaae_int_map(), any()) -> any().
xaire_resolve_mem_addr(BaseV, OffV, Op, Dgen, Agen, AlignW) ->
    xaire_ok_star_(
        (baddr(xaire_base_addr(BaseV, Dgen, Agen)))(off(xaire_req_int(OffV, Op)), eff(xaire_check_addr_live((baddr + off), Dgen, Agen))),
        case (al_truthy(AlignW) andalso (not (al_mod(eff, AlignW) == 0))) of
            true -> xaire_trap("bounds", (Op ++ ": unaligned atomic access"));
            false -> {values, true, eff}
        end
    ).

%% Binds the operands, destination type and interpreter state fields shared by the AIR-L memory
%% handlers `xaire-eval-l-mem` and `xaire-eval-l-mem-atomic` (expects `inst` and `st` in scope).
% @macro
xaire_with_lmem_ctx(Body) ->
    (['let*'] ++ [[[op, [nth, 2, inst]], [args, [nth, 3, inst]], [dsts, [nth, 1, inst]], [facts, [nth, 4, inst]], [d0ty, ['if', [pairp, dsts], [nth, 1, [car, dsts]], "i64"]], [fn, ['xaire-st-fn', st]], [pc, ['xaire-st-pc', st]], [env, ['xaire-st-env', st]], [vt, [at, fn, 6]], [dgen, ['xaire-st-dgen', st]], [agen, ['xaire-st-agen', st]], [asize, ['xaire-st-asize', st]], [mem, ['xaire-st-mem', st]], [hp, ['xaire-st-hp', st]], [tc, ['xaire-st-tc', st]], [mdata, ['xaire-st-data', st]]]] ++ Body).

%% Executes AIR-L heap allocation, tagging, `l.addr` and plain/atomic loads and stores (incl. indexed),
%% delegating atomics, memcpy/memset and TC slot ops to `xaire-eval-l-mem-atomic`.
% -spec xaire_eval_l_mem(xaae_any_list(), xaae_state()) -> any().
xaire_eval_l_mem(Inst, St) ->
    xaire_with_lmem_ctx(
        [case op of
            AlCase_1 when AlCase_1 =:= "l.alloc"; AlCase_1 =:= "l.alloc.fill" -> Need = case (op =:= "l.alloc.fill") of
                true -> 3;
                false -> 2
            end,
            case (xaire_list_len(args) < Need) of
                true -> xaire_trap("arity", (op ++ " missing args"));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(sz(xaire_req_int(al_nth(0, vals), op)), hdr(xaire_req_int(al_nth(1, vals), op))),
                        case (sz < 0) of
                            true -> xaire_trap("bounds", "l.alloc negative size");
                            false ->
                                Asz = begin
                                    A = (al_div((sz + 7), 8) * 8),
                                    case (A < 8) of
                                        true -> 8;
                                        false -> A
                                    end
                                end,
                                Fcost = case (op =:= "l.alloc.fill") of
                                    true -> (1 + al_div(Asz, 8));
                                    false -> 1
                                end,
                                case ((xaire_st_fuel(St) - Fcost) < 0) of
                                    true -> xaire_trap("fuel", (op ++ " fuel limit exhausted"));
                                    false ->
                                        Base = hp,
                                        M1 = xaire_mem_store(mem, Base, "i64", xaire_mk_i64(hdr)),
                                        M2 = case (op =:= "l.alloc.fill") of
                                            true -> xaire_alloc_fill_loop(M1, Base, 8, Asz, al_nth(2, vals));
                                            false -> M1
                                        end,
                                        Agen1 = case al_null(xaire_st_astk(St)) of
                                            true -> agen;
                                            false -> xaire_record_alloc_gen(agen, Base, 0, Asz, al_car(al_car(xaire_st_astk(St))))
                                        end,
                                        xaire_finish_mem(
                                            St,
                                            dsts,
                                            [xaire_mk_ptr(Base)],
                                            facts,
                                            Agen1,
                                            M2,
                                            (hp + Asz),
                                            tc,
                                            Fcost,
                                            al_put(asize, Base, Asz)
                                        )
                                end
                        end
                    )
            end;
            "l.tag" -> xaire_req_min_arity(
                2,
                "l.tag",
                args,
                xaire_ok_star_(
                    (vals(xaire_eval_ops(args, env, mdata, vt)))(addr(xaire_base_addr(al_nth(0, vals), dgen, agen))),
                    begin
                        Tg = xaire_unwrap_int(al_nth(1, vals)),
                        case ((Tg =:= nil orelse Tg =:= []) orelse (Tg < 0) orelse (Tg > 7)) of
                            true -> xaire_trap("bounds", "l.tag invalid tag");
                            false -> xaire_finish1(St, dsts, xaire_mk_href(addr, Tg), facts)
                        end
                    end
                )
            );
            "l.addr" -> xaire_req_min_arity(
                1,
                "l.addr",
                args,
                xaire_ok_star_(
                    (vals(xaire_eval_ops(args, env, mdata, vt)))(dv(xaire_deref(al_nth(0, vals), dgen))),
                    begin
                        Addr = case al_truthy(xaire_tag_head_p(dv, 'xaire-href')) of
                            true -> al_nth(1, dv);
                            false -> case al_truthy(xaire_tag_head_p(dv, 'xaire-ptr')) of
                                true -> P = al_nth(1, dv),
                                (P - al_mod(P, 8));
                                false -> case (dv =:= nil orelse dv =:= []) of
                                    true -> 0;
                                    false -> case al_truthy(xaire_fixnum_p(dv)) of
                                        true -> xaire_uwrap((dv * 8), 64);
                                        false -> 0
                                    end
                                end
                            end
                        end,
                        xaire_finish1(St, dsts, xaire_mk_ptr(Addr), facts)
                    end
                )
            );
            AlCase_2 when AlCase_2 =:= "l.load"; AlCase_2 =:= "l.load.imm"; AlCase_2 =:= "l.load.vol"; AlCase_2 =:= "l.load.acq"; AlCase_2 =:= "l.load.sc" -> Mr = xaire_extract_mty_and_rest(args, d0ty),
            Mty = al_car(Mr),
            Rem = al_cdr(Mr),
            case (xaire_list_len(Rem) < 2) of
                true -> xaire_trap("arity", (op ++ " expects base and off"));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem, env, mdata, vt)))(off(xaire_req_int(al_nth(1, vals), op))),
                        begin
                            {values, Okh, Hres} = xaire_host_load_shortcut(op, Mty, al_nth(0, vals), off, dgen),
                            case (Okh =:= err) of
                                true -> {values, nil, Hres};
                                false -> case (not (Okh =:= nil orelse Okh =:= [])) of
                                    true -> xaire_finish1(St, dsts, Hres, facts);
                                    false -> IsAtom = ((op =:= "l.load.acq") orelse (op =:= "l.load.sc")),
                                    xaire_ok_star_(
                                        (baddr(xaire_base_addr(al_nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + off), dgen, agen))),
                                        case (al_truthy(IsAtom) andalso (not (al_mod(eff, xaire_type_bytes(Mty)) == 0))) of
                                            true -> xaire_trap("bounds", (op ++ ": unaligned atomic access"));
                                            false -> xaire_finish1(St, dsts, xaire_mem_load(mem, eff, Mty), facts)
                                        end
                                    )
                                end
                            end
                        end
                    )
            end;
            AlCase_3 when AlCase_3 =:= "l.store"; AlCase_3 =:= "l.store.vol"; AlCase_3 =:= "l.store.rel"; AlCase_3 =:= "l.store.sc"; AlCase_3 =:= "l.store.wb" -> Mr_1 = xaire_extract_mty_and_rest(
                args,
                case (op =:= "l.store.wb") of
                    true -> "val";
                    false -> nil
                end
            ),
            Mty0 = al_car(Mr_1),
            Rem_1 = al_cdr(Mr_1),
            case (xaire_list_len(Rem_1) < 3) of
                true -> xaire_trap("arity", (op ++ " expects base, off, val"));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_1, env, mdata, vt)))(),
                        begin
                            Mty_1 = case (Mty0 =:= nil orelse Mty0 =:= []) of
                                true -> xaire_op_val_type(al_nth(2, Rem_1), vt);
                                false -> Mty0
                            end,
                            AlignW = case ((op =:= "l.store.rel") orelse (op =:= "l.store.sc")) of
                                true -> xaire_type_bytes(Mty_1);
                                false -> nil
                            end,
                            xaire_ok_star_(
                                (eff(xaire_resolve_mem_addr(al_nth(0, vals), al_nth(1, vals), op, dgen, agen, AlignW)))(nm(xaire_mem_store_safe(mem, eff, Mty_1, al_nth(2, vals), op))),
                                {values, true, xaire_st_with_mem(St, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize)}
                            )
                        end
                    )
            end;
            "l.loadx" -> Mr_2 = xaire_extract_mty_and_rest(args, d0ty),
            Mty_2 = al_car(Mr_2),
            Rem_2 = al_cdr(Mr_2),
            case (xaire_list_len(Rem_2) < 2) of
                true -> xaire_trap("arity", "l.loadx expects base and idx");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_2, env, mdata, vt)))(idx(xaire_req_int(al_nth(1, vals), op))),
                        begin
                            Scale = case (xaire_list_len(vals) >= 3) of
                                true -> xaire_unwrap_int(al_nth(2, vals));
                                false -> 8
                            end,
                            Disp = case (xaire_list_len(vals) >= 4) of
                                true -> xaire_unwrap_int(al_nth(3, vals));
                                false -> 0
                            end,
                            case ((Scale =:= nil orelse Scale =:= []) orelse (Disp =:= nil orelse Disp =:= [])) of
                                true -> xaire_trap("type", "l.loadx scale/disp must be integer");
                                false ->
                                    {values, Okh_1, Hres_1} = xaire_host_loadx_shortcut(al_nth(0, vals), idx, Scale, Disp, Mty_2, dgen),
                                    case (Okh_1 =:= err) of
                                        true -> {values, nil, Hres_1};
                                        false -> case (not (Okh_1 =:= nil orelse Okh_1 =:= [])) of
                                            true -> xaire_finish1(St, dsts, Hres_1, facts);
                                            false -> xaire_ok_star_(
                                                (baddr(xaire_base_addr(al_nth(0, vals), dgen, agen)))(eff(xaire_check_addr_live((baddr + ((idx * Scale) + Disp)), dgen, agen))),
                                                xaire_finish1(St, dsts, xaire_mem_load(mem, eff, Mty_2), facts)
                                            )
                                        end
                                    end
                            end
                        end
                    )
            end;
            "l.storex" -> Mr_3 = xaire_extract_mty_and_rest(args, nil),
            Mty0_1 = al_car(Mr_3),
            Rem_3 = al_cdr(Mr_3),
            case (xaire_list_len(Rem_3) < 3) of
                true -> xaire_trap("arity", "l.storex expects base, idx, val");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_3, env, mdata, vt)))(baddr(xaire_base_addr(al_nth(0, vals), dgen, agen)), idx(xaire_req_int(al_nth(1, vals), op))),
                        begin
                            Nvals = xaire_list_len(vals),
                            Scale_1 = case (Nvals >= 4) of
                                true -> xaire_unwrap_int(al_nth(2, vals));
                                false -> 8
                            end,
                            Disp_1 = case (Nvals >= 5) of
                                true -> xaire_unwrap_int(al_nth(3, vals));
                                false -> 0
                            end,
                            Sval = al_car(lists:reverse(vals)),
                            Mty_3 = case (Mty0_1 =:= nil orelse Mty0_1 =:= []) of
                                true -> xaire_op_val_type(al_car(lists:reverse(Rem_3)), vt);
                                false -> Mty0_1
                            end,
                            case ((Scale_1 =:= nil orelse Scale_1 =:= []) orelse (Disp_1 =:= nil orelse Disp_1 =:= [])) of
                                true -> xaire_trap("type", "l.storex scale/disp must be integer");
                                false ->
                                    xaire_ok_star_(
                                        (eff(xaire_check_addr_live((baddr + ((idx * Scale_1) + Disp_1)), dgen, agen)))(nm(xaire_mem_store_safe(mem, eff, Mty_3, Sval, op))),
                                        {values, true, xaire_st_with_mem(St, al_wrap((pc + 1)), env, agen, nm, hp, tc, 1, asize)}
                                    )
                            end
                        end
                    )
            end;
            _ -> xaire_eval_l_mem_atomic(Inst, St)
        end]
    ).

%% Executes AIR-L atomics (`l.cas`, `l.xchg`, `l.xadd`), fuel-charged `l.memcpy`/`l.memset`,
%% and TC slot `l.tc.load`/`l.tc.store`, trapping on any other memory op.
% local
% -spec xaire_eval_l_mem_atomic(xaae_any_list(), xaae_state()) -> any().
xaire_eval_l_mem_atomic(Inst, St) ->
    xaire_with_lmem_ctx(
        [case op of
            "l.cas" -> Mr = xaire_extract_mty_and_rest(args, d0ty),
            Mty = al_car(Mr),
            Rem = al_cdr(Mr),
            case (xaire_list_len(Rem) < 4) of
                true -> xaire_trap("arity", "l.cas expects base, off, old, new");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(al_nth(0, vals), al_nth(1, vals), op, dgen, agen, xaire_type_bytes(Mty)))),
                        begin
                            Cur = xaire_mem_load(mem, eff, Mty),
                            Eqp = xaire_cas_eq_p(Mty, Cur, al_nth(2, vals)),
                            xaire_ok_star_(
                                (nm(
                                    case al_truthy(Eqp) of
                                        true -> xaire_mem_store_safe(mem, eff, Mty, al_nth(3, vals), op);
                                        false -> {values, true, mem}
                                    end
                                ))(),
                                begin
                                    Res = case (xaire_list_len(dsts) == 2) of
                                        true -> [Cur, xaire_mk_b1(Eqp)];
                                        false -> [Cur]
                                    end,
                                    xaire_finish_mem(St, dsts, Res, facts, agen, nm, hp, tc, 1, asize)
                                end
                            )
                        end
                    )
            end;
            AlCase_1 when AlCase_1 =:= "l.xchg"; AlCase_1 =:= "l.xadd" -> Mr_1 = xaire_extract_mty_and_rest(args, d0ty),
            Mty_1 = al_car(Mr_1),
            Rem_1 = al_cdr(Mr_1),
            case (xaire_list_len(Rem_1) < 3) of
                true -> xaire_trap("arity", (op ++ " expects base, off, val"));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_1, env, mdata, vt)))(eff(xaire_resolve_mem_addr(al_nth(0, vals), al_nth(1, vals), op, dgen, agen, xaire_type_bytes(Mty_1)))),
                        begin
                            Cur_1 = xaire_mem_load(mem, eff, Mty_1),
                            Arg = al_nth(2, vals),
                            xaire_ok_star_(
                                (newv(
                                    case (op =:= "l.xchg") of
                                        true -> {values, true, Arg};
                                        false ->
                                            xaire_ok_star_(
                                                (ia(xaire_req_int(Arg, op)))(),
                                                begin
                                                    Ic = xaire_unwrap_int(Cur_1),
                                                    {values, true, xaire_mk_int_typed(
                                                    (case is_number(Ic) of
                                                        true -> Ic;
                                                        false -> 0
                                                    end + ia),
                                                    Mty_1
                                                )}
                                                end
                                            )
                                    end
                                ))(nm(xaire_mem_store_safe(mem, eff, Mty_1, newv, op))),
                                xaire_finish_mem(St, dsts, [Cur_1], facts, agen, nm, hp, tc, 1, asize)
                            )
                        end
                    )
            end;
            AlCase_2 when AlCase_2 =:= "l.memcpy"; AlCase_2 =:= "l.memset" -> xaire_req_min_arity(
                3,
                op,
                args,
                xaire_ok_star_(
                    (vals(xaire_eval_ops(args, env, mdata, vt)))(daddr(xaire_base_addr(al_nth(0, vals), dgen, agen)), arg1(
                        case (op =:= "l.memcpy") of
                            true -> xaire_base_addr(al_nth(1, vals), dgen, agen);
                            false -> xaire_req_int(al_nth(1, vals), op)
                        end
                    ), n(xaire_req_int(al_nth(2, vals), op))),
                    case (n < 0) of
                        true -> xaire_trap("bounds", (op ++ " negative length"));
                        false -> case ((xaire_st_fuel(St) - (1 + n)) < 0) of
                            true -> xaire_trap("fuel", (op ++ " fuel limit exhausted"));
                            false -> Nm = case (op =:= "l.memcpy") of
                                true -> xaire_memcpy(mem, daddr, arg1, n);
                                false -> xaire_memset_loop(mem, daddr, arg1, 0, n)
                            end,
                            {values, true, xaire_st_with_mem(St, al_wrap((pc + 1)), env, agen, Nm, hp, tc, (1 + n), asize)}
                        end
                    end
                )
            );
            "l.tc.load" -> Mr_2 = xaire_extract_mty_and_rest(args, d0ty),
            Mty_2 = al_car(Mr_2),
            Rem_2 = al_cdr(Mr_2),
            Nrem = xaire_list_len(Rem_2),
            Sname = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_pairp(al_car(Rem_2))) of
                true -> al_nth(1, al_car(Rem_2));
                false -> ""
            end,
            Sinfo = xaire_tc_slot_info(Sname),
            Qw = xaire_tc_slot_qwords(Sname),
            case (Sinfo =:= nil orelse Sinfo =:= []) of
                true -> xaire_trap("user", ("unknown TC slot: " ++ Sname));
                false -> case ((not (Nrem == 1)) andalso (not (Nrem == 2))) of
                    true -> xaire_trap("arity", "l.tc.load expects slot [idx]");
                    false -> xaire_ok_star_(
                        (ivals(xaire_eval_ops(al_cdr(Rem_2), env, mdata, vt)))(idx(
                            case (is_list(ivals) andalso ivals =/= []) of
                                true -> xaire_req_int(al_car(ivals), op);
                                false -> {values, true, 0}
                            end
                        )),
                        case ((is_list(ivals) andalso ivals =/= []) andalso ((idx < 0) orelse (idx >= Qw))) of
                            true -> xaire_trap("bounds", ("l.tc.load index out of bounds for " ++ Sname));
                            false ->
                                RawV = maps:get((al_nth(0, Sinfo) + (idx * 8)), tc, nil),
                                Res_1 = case (not (RawV =:= nil orelse RawV =:= [])) of
                                    true -> RawV;
                                    false -> case al_truthy(al_nth(1, Sinfo)) of
                                        true -> nil;
                                        false -> case (Mty_2 =:= "val") of
                                            true -> nil;
                                            false -> case (Mty_2 =:= "ptr") of
                                                true -> xaire_mk_ptr(0);
                                                false -> case (Mty_2 =:= "f64") of
                                                    true -> xaire_mk_f64(0.0);
                                                    false -> xaire_mk_i64(0)
                                                end
                                            end
                                        end
                                    end
                                end,
                                xaire_finish1(St, dsts, Res_1, facts)
                        end
                    )
                end
            end;
            "l.tc.store" -> Mr_3 = xaire_extract_mty_and_rest(args, nil),
            Rem_3 = al_cdr(Mr_3),
            Sname_1 = case ((is_list(Rem_3) andalso Rem_3 =/= []) andalso al_pairp(al_car(Rem_3))) of
                true -> al_nth(1, al_car(Rem_3));
                false -> ""
            end,
            Sinfo_1 = xaire_tc_slot_info(Sname_1),
            Qw_1 = xaire_tc_slot_qwords(Sname_1),
            case (Sinfo_1 =:= nil orelse Sinfo_1 =:= []) of
                true -> xaire_trap("user", ("unknown TC slot: " ++ Sname_1));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(al_cdr(Rem_3), env, mdata, vt)))(),
                        begin
                            Nvals = xaire_list_len(vals),
                            case ((Nvals < 1) orelse (Nvals > 2)) of
                                true -> xaire_trap("arity", "l.tc.store expects slot [idx] val");
                                false ->
                                    xaire_ok_star_(
                                        (idx(
                                            case (Nvals == 2) of
                                                true -> xaire_req_int(al_nth(0, vals), op);
                                                false -> {values, true, 0}
                                            end
                                        ))(),
                                        case ((Nvals == 2) andalso ((idx < 0) orelse (idx >= Qw_1))) of
                                            true -> xaire_trap("bounds", ("l.tc.store index out of bounds for " ++ Sname_1));
                                            false ->
                                                Sv = case (Nvals == 2) of
                                                    true -> al_nth(1, vals);
                                                    false -> al_nth(0, vals)
                                                end,
                                                Ntc = al_put(tc, (al_nth(0, Sinfo_1) + (idx * 8)), Sv),
                                                {values, true, xaire_st_with_mem(St, al_wrap((pc + 1)), env, agen, mem, hp, Ntc, 1, asize)}
                                        end
                                    )
                            end
                        end
                    )
            end;
            _ -> xaire_trap("user", ("unhandled mem op " ++ op))
        end]
    ).

%% Initializes payload slots (from offset 8 to limit) of an `l.alloc.fill` allocation with a repeated fill value.
% -spec xaire_alloc_fill_loop(xaae_mem_map(), any(), any(), any(), any()) -> xaae_mem_map().
xaire_alloc_fill_loop(Mem, Base, Off, Limit, V) ->
    case (Off >= Limit) of
        true -> Mem;
        false -> xaire_alloc_fill_loop(xaire_mem_store(Mem, (Base + Off), "val", V), Base, (Off + 8), Limit, V)
    end.

%% Binds the operands, destination type and interpreter state fields shared by the AIR-L SIMD
%% handlers `xaire-eval-simd` and `xaire-eval-simd-lanes` (expects `inst` and `st` in scope).
% @macro
xaire_with_simd_ctx(Body) ->
    (['let*'] ++ [[[op, [nth, 2, inst]], [args, [nth, 3, inst]], [dsts, [nth, 1, inst]], [facts, [nth, 4, inst]], [d0ty, ['if', [pairp, dsts], [nth, 1, [car, dsts]], nil]], [fn, ['xaire-st-fn', st]], [blk, ['xaire-st-blk', st]], [pc, ['xaire-st-pc', st]], [env, ['xaire-st-env', st]], [vt, [at, fn, 6]], [dgen, ['xaire-st-dgen', st]], [agen, ['xaire-st-agen', st]], [mem, ['xaire-st-mem', st]], [mdata, ['xaire-st-data', st]]]] ++ Body).

%% Sum a group of signed products exactly so the caller can wrap once at the specified output width.
% local
xaire_sdot_sum(Xs, Ys, Count, Acc) ->
    case (Count =:= 0) of
        true -> Acc;
        false -> xaire_sdot_sum(al_cdr(Xs), al_cdr(Ys), al_wrap((Count - 1)), (Acc + (al_car(Xs) * al_car(Ys))))
    end.

%% Walk the disjoint groups and accumulate modulo 2^32 in each output lane.
% local
xaire_sdot_lanes(Cs, Xs, Ys, Count, Out) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> lists:reverse(Out);
        false ->
            xaire_sdot_lanes(
                al_cdr(Cs),
                xaire_simd_drop(Xs, Count),
                xaire_simd_drop(Ys, Count),
                Count,
                al_cons(xaire_int_wrap(xaire_sdot_sum(Xs, Ys, Count, al_car(Cs)), 32), Out)
            )
    end.

%% Check operand lane kinds and widths before interpreting the signed-dot groups.
% local
xaire_sdot(Cs, Xs, Ys) ->
    Ety = al_nth(1, Xs),
    Count = case (Ety =:= "i8") of
        true -> 4;
        false -> case (Ety =:= "i16") of
            true -> 2;
            false -> 0
        end
    end,
    case ((Count > 0) andalso
        al_truthy(xaire_tag_head_p(Cs, 'xaire-vec')) andalso
        al_truthy(xaire_tag_head_p(Xs, 'xaire-vec')) andalso
        al_truthy(xaire_tag_head_p(Ys, 'xaire-vec')) andalso
        (al_nth(1, Cs) =:= "i32") andalso
        (al_nth(1, Ys) =:= Ety) andalso
        (xaire_list_len(al_nth(2, Cs)) =:= 4) andalso
        (xaire_list_len(al_nth(2, Xs)) =:= al_wrap((Count * 4))) andalso
        (xaire_list_len(al_nth(2, Ys)) =:= al_wrap((Count * 4)))) of
        true -> {values, true, xaire_mk_vec("i32", xaire_sdot_lanes(al_nth(2, Cs), al_nth(2, Xs), al_nth(2, Ys), Count, nil))};
        false -> xaire_trap("type", "v.sdot expects i32x4 and matching i8x16 or i16x8 operands")
    end.

%% Convert raw lane bits directly so host float conversion cannot alter a NaN payload.
% local
% -spec xaire_f16_lanes(boolean(), list(), integer(), list()) -> list().
xaire_f16_lanes(Widen, Xs, N, Out) ->
    case (N =:= 0) of
        true -> lists:reverse(Out);
        false ->
            Bits = case al_truthy(Widen) of
                true -> xaire_f16_widen_bits(al_car(Xs));
                false -> xaire_int_wrap(xaire_f16_narrow_bits(al_car(Xs)), 16)
            end,
            xaire_f16_lanes(Widen, al_cdr(Xs), al_wrap((N - 1)), al_cons(Bits, Out))
    end.

%% Interpret both vector conversion shapes and reject invalid half selectors or lane types.
% local
% -spec xaire_eval_v_f16(string(), xaae_any_list(), any(), any(), any()) -> any().
xaire_eval_v_f16(Op, Args, Env, Mdata, Vt) ->
    xaire_req_min_arity(
        2,
        Op,
        Args,
        xaire_ok_star_(
            (xs(xaire_eval_ops(Args, Env, Mdata, Vt)))(),
            begin
                Lo = al_nth(0, xs),
                Hi = al_nth(1, xs),
                case (Op =:= "v.f16.widen") of
                    true -> xaire_ok_star_(
                        (half(xaire_req_int(Hi, Op)))(),
                        case (al_truthy(xaire_tag_head_p(Lo, 'xaire-vec')) andalso
                            al_truthy(xaire_simd_vec_matches_mty_p(Lo, [vec, "i16", 8])) andalso
                            ((half == 0) orelse (half == 1))) of
                            true -> {values, true, xaire_mk_vec("f32", xaire_f16_lanes(true, xaire_simd_drop(al_nth(2, Lo), (half * 4)), 4, nil))};
                            false -> xaire_trap("type", "v.f16.widen expects i16x8 and a half selector (0 or 1)")
                        end
                    );
                    false -> case (al_truthy(xaire_tag_head_p(Lo, 'xaire-vec')) andalso
                        al_truthy(xaire_tag_head_p(Hi, 'xaire-vec')) andalso
                        al_truthy(xaire_simd_vec_matches_mty_p(Lo, [vec, "f32", 4])) andalso
                        al_truthy(xaire_simd_vec_matches_mty_p(Hi, [vec, "f32", 4]))) of
                        true -> {values, true, xaire_mk_vec("i16", xaire_f16_lanes(nil, (al_nth(2, Lo) ++ al_nth(2, Hi)), 8, nil))};
                        false -> xaire_trap("type", "v.f16.narrow expects two f32x4 vectors")
                    end
                end
            end
        )
    ).

%% Executes AIR-L SIMD memory, elementwise, fused and dot operations, delegating lane operations to
%% `xaire-eval-simd-lanes`.
% -spec xaire_eval_simd(xaae_any_list(), xaae_state()) -> any().
xaire_eval_simd(Inst, St) ->
    xaire_with_simd_ctx(
        [case op of
            "v.load" -> Mr = xaire_extract_mty_and_rest(args, d0ty),
            Vty = al_car(Mr),
            Rem = al_cdr(Mr),
            case ((not ((is_list(Vty) andalso Vty =/= []) andalso (al_car(Vty) =:= vec))) orelse
                (xaire_list_len(Rem) < 2)) of
                true -> xaire_trap("type", "v.load invalid vector type or args");
                false ->
                    Ety = al_nth(1, Vty),
                    Lanes = al_nth(2, Vty),
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem, env, mdata, vt)))(eff(xaire_resolve_mem_addr(al_nth(0, vals), al_nth(1, vals), op, dgen, agen, nil))),
                        xaire_finish1(
                            St,
                            dsts,
                            xaire_mk_vec(Ety, xaire_simd_load_loop(mem, eff, Ety, xaire_type_bytes(Ety), 0, Lanes, nil)),
                            facts
                        )
                    )
            end;
            "v.store" -> Mr_1 = xaire_extract_mty_and_rest(args, nil),
            Rem_1 = al_cdr(Mr_1),
            case (xaire_list_len(Rem_1) < 3) of
                true -> xaire_trap("arity", "v.store expects base, off, vec");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_1, env, mdata, vt)))(),
                        begin
                            Vv = al_nth(2, vals),
                            case (not al_truthy(xaire_tag_head_p(Vv, 'xaire-vec'))) of
                                true -> xaire_trap("type", "v.store expects vector value");
                                false ->
                                    xaire_ok_star_(
                                        (eff(xaire_resolve_mem_addr(al_nth(0, vals), al_nth(1, vals), op, dgen, agen, nil)))(),
                                        begin
                                            Ety_1 = al_nth(1, Vv),
                                            Nm = xaire_simd_store_loop(mem, eff, Ety_1, xaire_type_bytes(Ety_1), al_nth(2, Vv), 0),
                                            {values, true, xaire_st_with_mem(
                                            St,
                                            al_wrap((pc + 1)),
                                            env,
                                            agen,
                                            Nm,
                                            al_at(St, 11),
                                            al_at(St, 12),
                                            1,
                                            al_at(St, 20)
                                        )}
                                        end
                                    )
                            end
                        end
                    )
            end;
            "v.broadcast" -> Mr_2 = xaire_extract_mty_and_rest(args, d0ty),
            Vty_1 = al_car(Mr_2),
            Rem_2 = al_cdr(Mr_2),
            case ((not ((is_list(Vty_1) andalso Vty_1 =/= []) andalso (al_car(Vty_1) =:= vec))) orelse
                (xaire_list_len(Rem_2) < 1)) of
                true -> xaire_trap("type", "v.broadcast invalid vector type or args");
                false ->
                    Ety_2 = al_nth(1, Vty_1),
                    Lanes_1 = al_nth(2, Vty_1),
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_2, env, mdata, vt)))(sv(
                            case ((Ety_2 =:= "f64") orelse (Ety_2 =:= "f32")) of
                                true ->
                                    xaire_ok_star_(
                                        (fv(xaire_req_f64(al_nth(0, vals), op)))(),
                                        {values, true, xaire_simd_f64_to_lane(
                                            Ety_2,
                                            case (Ety_2 =:= "f32") of
                                                true -> xaire_round_f32(fv);
                                                false -> fv
                                            end
                                        )}
                                    );
                                false ->
                                    xaire_ok_star_(
                                        (iv(xaire_req_int(al_nth(0, vals), op)))(),
                                        {values, true, xaire_int_wrap(iv, xaire_type_bits(Ety_2))}
                                    )
                            end
                        )),
                        xaire_finish1(St, dsts, xaire_mk_vec(Ety_2, xaire_simd_bcast_loop(Lanes_1, sv, nil)), facts)
                    )
            end;
            AlCase_1 when AlCase_1 =:= "v.add"; AlCase_1 =:= "v.sub"; AlCase_1 =:= "v.mul"; AlCase_1 =:= "v.min"; AlCase_1 =:= "v.max"; AlCase_1 =:= "v.cmpeq"; AlCase_1 =:= "v.cmpgt"; AlCase_1 =:= "v.or"; AlCase_1 =:= "v.and"; AlCase_1 =:= "v.xor" -> case (xaire_list_len(args) < 2) of
                true -> xaire_trap("arity", (op ++ " expects 2 vectors"));
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        begin
                            V0 = al_nth(0, vals),
                            V1 = al_nth(1, vals),
                            case ((not al_truthy(xaire_tag_head_p(V0, 'xaire-vec'))) orelse
                                (not al_truthy(xaire_tag_head_p(V1, 'xaire-vec'))) orelse
                                (not (al_nth(1, V0) =:= al_nth(1, V1))) orelse
                                (not (xaire_list_len(al_nth(2, V0)) == xaire_list_len(al_nth(2, V1))))) of
                                true -> xaire_trap("type", (op ++ " expects matching xaire-vec operands"));
                                false ->
                                    Ety_3 = al_nth(1, V0),
                                    Lanes_2 = case ((op =:= "v.or") orelse (op =:= "v.and") orelse (op =:= "v.xor")) of
                                        true -> xaire_simd_bit_loop(op, Ety_3, al_nth(2, V0), al_nth(2, V1), nil);
                                        false -> xaire_simd_map2(op, Ety_3, al_nth(2, V0), al_nth(2, V1), nil)
                                    end,
                                    xaire_finish1(St, dsts, xaire_mk_vec(Ety_3, Lanes_2), facts)
                            end
                        end
                    )
            end;
            "v.sdot" -> xaire_ok_star_(
                (vs(xaire_eval_ops(args, env, mdata, vt)))(v(xaire_sdot(al_nth(0, vs), al_nth(1, vs), al_nth(2, vs)))),
                xaire_finish1(St, dsts, v, facts)
            );
            "v.fma" -> case (xaire_list_len(args) < 3) of
                true -> xaire_trap("arity", "v.fma expects 3 vectors");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        begin
                            V0_1 = al_nth(0, vals),
                            V1_1 = al_nth(1, vals),
                            V2 = al_nth(2, vals),
                            case ((not al_truthy(xaire_tag_head_p(V0_1, 'xaire-vec'))) orelse
                                (not al_truthy(xaire_tag_head_p(V1_1, 'xaire-vec'))) orelse
                                (not al_truthy(xaire_tag_head_p(V2, 'xaire-vec'))) orelse
                                (not (al_nth(1, V0_1) =:= al_nth(1, V1_1))) orelse
                                (not (al_nth(1, V0_1) =:= al_nth(1, V2))) orelse
                                (not (xaire_list_len(al_nth(2, V0_1)) == xaire_list_len(al_nth(2, V1_1)))) orelse
                                (not (xaire_list_len(al_nth(2, V0_1)) == xaire_list_len(al_nth(2, V2))))) of
                                true -> xaire_trap("type", "v.fma expects matching xaire-vec operands");
                                false ->
                                    Ety_4 = al_nth(1, V0_1),
                                    xaire_finish1(
                                        St,
                                        dsts,
                                        xaire_mk_vec(Ety_4, xaire_simd_map3(Ety_4, al_nth(2, V0_1), al_nth(2, V1_1), al_nth(2, V2), nil)),
                                        facts
                                    )
                            end
                        end
                    )
            end;
            "v.movemask" -> HasTy = ((is_list(args) andalso args =/= []) andalso (al_car(al_car(args)) =:= 'imm-type')),
            Mty = case al_truthy(HasTy) of
                true -> al_nth(1, al_car(args));
                false -> nil
            end,
            Rem_3 = case al_truthy(HasTy) of
                true -> al_cdr(args);
                false -> args
            end,
            case (not (xaire_list_len(Rem_3) == 1)) of
                true -> xaire_trap("arity", "v.movemask expects exactly 1 vector");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_3, env, mdata, vt)))(),
                        begin
                            V0_2 = al_nth(0, vals),
                            case (not al_truthy(xaire_tag_head_p(V0_2, 'xaire-vec'))) of
                                true -> xaire_trap("type", "v.movemask expects xaire-vec");
                                false -> case (not al_truthy(xaire_simd_vec_matches_mty_p(V0_2, Mty))) of
                                    true -> xaire_trap("type", "v.movemask operand mismatches imm-type");
                                    false -> xaire_finish1(
                                        St,
                                        dsts,
                                        xaire_mk_i64(xaire_simd_movemask_loop(al_nth(1, V0_2), al_nth(2, V0_2), 1, 0)),
                                        facts
                                    )
                                end
                            end
                        end
                    )
            end;
            _ -> xaire_eval_simd_lanes(Inst, St)
        end]
    ).

%% Executes the lane-wise SIMD ops `v.div`, `v.sqrt` (f64 lanes only), `v.reduce`, `v.widen`, `v.extract` and the
%% no-op `v.zeroupper`, trapping on any other SIMD op.
% local
% -spec xaire_eval_simd_lanes(xaae_any_list(), xaae_state()) -> any().
xaire_eval_simd_lanes(Inst, St) ->
    xaire_with_simd_ctx(
        [case op of
            AlCase_1 when AlCase_1 =:= "v.f16.widen"; AlCase_1 =:= "v.f16.narrow" -> xaire_ok_star_((v(xaire_eval_v_f16(op, args, env, mdata, vt)))(), xaire_finish1(St, dsts, v, facts));
            AlCase_2 when AlCase_2 =:= "v.div"; AlCase_2 =:= "v.sqrt" -> N = case (op =:= "v.div") of
                true -> 2;
                false -> 1
            end,
            case (not (xaire_list_len(args) == N)) of
                true ->
                    xaire_trap(
                        "arity",
                        (op ++ case (N == 2) of
                            true -> " expects 2 vectors";
                            false -> " expects 1 vector"
                        end)
                    );
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(args, env, mdata, vt)))(),
                        begin
                            V0 = al_nth(0, vals),
                            V1 = al_nth(al_wrap((N - 1)), vals),
                            case ((not al_truthy(xaire_tag_head_p(V0, 'xaire-vec'))) orelse
                                (not al_truthy(xaire_tag_head_p(V1, 'xaire-vec'))) orelse
                                (not (al_nth(1, V0) =:= "f64")) orelse
                                (not (al_nth(1, V1) =:= "f64")) orelse
                                (not (xaire_list_len(al_nth(2, V0)) == xaire_list_len(al_nth(2, V1))))) of
                                true -> xaire_trap("type", (op ++ " expects matching f64 xaire-vec operands"));
                                false ->
                                    xaire_finish1(
                                        St,
                                        dsts,
                                        xaire_mk_vec("f64", xaire_simd_fdiv_sqrt_loop(op, al_nth(2, V0), al_nth(2, V1), nil)),
                                        facts
                                    )
                            end
                        end
                    )
            end;
            "v.reduce" -> HasRop = ((is_list(args) andalso args =/= []) andalso (al_car(al_car(args)) =:= 'imm-sym')),
            Rop = case al_truthy(HasRop) of
                true -> string:lowercase(al_nth(1, al_car(args)));
                false -> "add"
            end,
            Rem0 = case al_truthy(HasRop) of
                true -> al_cdr(args);
                false -> args
            end,
            HasTy = ((is_list(Rem0) andalso Rem0 =/= []) andalso (al_car(al_car(Rem0)) =:= 'imm-type')),
            Mty = case al_truthy(HasTy) of
                true -> al_nth(1, al_car(Rem0));
                false -> nil
            end,
            Rem = case al_truthy(HasTy) of
                true -> al_cdr(Rem0);
                false -> Rem0
            end,
            case (not (xaire_list_len(Rem) == 1)) of
                true -> xaire_trap("arity", "v.reduce expects exactly 1 vector");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem, env, mdata, vt)))(),
                        begin
                            V0_1 = al_nth(0, vals),
                            case ((not al_truthy(xaire_tag_head_p(V0_1, 'xaire-vec'))) orelse al_null(al_nth(2, V0_1))) of
                                true -> xaire_trap("type", "v.reduce expects non-empty xaire-vec");
                                false -> case (not al_truthy(xaire_simd_vec_matches_mty_p(V0_1, Mty))) of
                                    true -> xaire_trap("type", "v.reduce operand mismatches imm-type");
                                    false -> Ety = al_nth(1, V0_1),
                                    Es = al_nth(2, V0_1),
                                    IsFl = ((Ety =:= "f64") orelse (Ety =:= "f32")),
                                    case (not al_truthy(xaire_simd_reduce_op_ok_p(Rop, IsFl))) of
                                        true -> xaire_trap("type", ("v.reduce invalid reduction op " ++ Rop));
                                        false ->
                                            Init = case al_truthy(IsFl) of
                                                true -> xaire_simd_lane_to_f64(Ety, al_car(Es));
                                                false -> al_car(Es)
                                            end,
                                            Red0 = xaire_simd_reduce_loop(Rop, Ety, al_cdr(Es), Init),
                                            Red = case (Ety =:= "f32") of
                                                true -> xaire_round_f32(Red0);
                                                false -> Red0
                                            end,
                                            Res = case al_truthy(IsFl) of
                                                true -> xaire_mk_f64(Red);
                                                false -> xaire_mk_int_typed(Red, Ety)
                                            end,
                                            xaire_finish1(St, dsts, Res, facts)
                                    end
                                end
                            end
                        end
                    )
            end;
            "v.widen" -> Mr = xaire_extract_mty_and_rest(args, d0ty),
            Vty = al_car(Mr),
            Rem_1 = al_cdr(Mr),
            case ((not ((is_list(Vty) andalso Vty =/= []) andalso (al_car(Vty) =:= vec))) orelse
                (not (xaire_list_len(Rem_1) == 1))) of
                true -> xaire_trap("type", "v.widen invalid vector type or args");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops(Rem_1, env, mdata, vt)))(),
                        begin
                            V0_2 = al_nth(0, vals),
                            case ((not al_truthy(xaire_tag_head_p(V0_2, 'xaire-vec'))) orelse
                                (xaire_list_len(al_nth(2, V0_2)) < al_nth(2, Vty))) of
                                true -> xaire_trap("type", "v.widen expects a xaire-vec with enough lanes");
                                false ->
                                    Res_1 = xaire_mk_vec(
                                        al_nth(1, Vty),
                                        xaire_simd_widen_loop(al_nth(1, V0_2), al_nth(1, Vty), al_nth(2, V0_2), al_nth(2, Vty), nil)
                                    ),
                                    xaire_finish1(St, dsts, Res_1, facts)
                            end
                        end
                    )
            end;
            "v.extract" -> Mr_1 = xaire_extract_mty_and_rest(args, d0ty),
            Rty = al_car(Mr_1),
            Rem_2 = al_cdr(Mr_1),
            KOp = case ((is_list(Rem_2) andalso Rem_2 =/= []) andalso al_pairp(al_cdr(Rem_2))) of
                true -> al_nth(1, Rem_2);
                false -> nil
            end,
            K = case ((is_list(KOp) andalso KOp =/= []) andalso (al_car(KOp) =:= 'imm-i')) of
                true -> al_nth(1, KOp);
                false -> -1
            end,
            case ((Rty =:= nil orelse Rty =:= []) orelse (K < 0) orelse (not (xaire_list_len(Rem_2) == 2))) of
                true -> xaire_trap("type", "v.extract expects a type, a vector and an immediate index");
                false ->
                    xaire_ok_star_(
                        (vals(xaire_eval_ops_loop([al_car(Rem_2)], env, mdata, vt, nil)))(),
                        begin
                            V0_3 = al_nth(0, vals),
                            Ety_1 = case al_truthy(xaire_tag_head_p(V0_3, 'xaire-vec')) of
                                true -> al_nth(1, V0_3);
                                false -> nil
                            end,
                            Es_1 = case (Ety_1 =:= nil orelse Ety_1 =:= []) of
                                true -> nil;
                                false -> al_nth(2, V0_3)
                            end,
                            VecP = ((is_list(Rty) andalso Rty =/= []) andalso (al_car(Rty) =:= vec)),
                            M = case al_truthy(VecP) of
                                true -> al_nth(2, Rty);
                                false -> 1
                            end,
                            First = (K * M),
                            case ((Ety_1 =:= nil orelse Ety_1 =:= []) orelse ((First + M) > xaire_list_len(Es_1))) of
                                true -> xaire_trap("type", "v.extract lane or part out of range");
                                false ->
                                    Part = xaire_simd_take(xaire_simd_drop(Es_1, First), M, nil),
                                    Lane = al_car(Part),
                                    Res_2 = case al_truthy(VecP) of
                                        true -> xaire_mk_vec(Ety_1, Part);
                                        false -> case ((Ety_1 =:= "f64") orelse (Ety_1 =:= "f32")) of
                                            true -> xaire_mk_f64(xaire_simd_lane_to_f64(Ety_1, Lane));
                                            false -> xaire_mk_int_typed(Lane, Ety_1)
                                        end
                                    end,
                                    xaire_finish1(St, dsts, Res_2, facts)
                            end
                        end
                    )
            end;
            "v.zeroupper" -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), env)};
            _ -> xaire_trap("user", ("unknown simd op " ++ op))
        end]
    ).

%% Allocates a fresh mutable register-file `!vec` (for `nregs <= 48`) with slot 0 = nil, slot 1 = slot-map, slots 2..n-1 = unbound.
% !unique: -> (!vec any)
% -spec xaire_new_regs_mut(integer(), xaae_str_map()) -> list(any()).
xaire_new_regs_mut(Nregs, Smap) ->
    V = al_vec(lists:duplicate(Nregs, 'xaire-missing-operand')),
    al_put(al_put(V, 0, nil), 1, Smap).

%% Allocates an initial SSA environment: dense `vec` when `nregs` is in `2..48`, or empty `(map)` for large functions (`nregs == 0`).
% -spec xaire_new_regs(integer(), any()) -> xaae_env_map().
xaire_new_regs(Nregs, Smap) ->
    case ((Nregs >= 2) andalso (Nregs =< 48)) of
        true ->
            V = al_vec(lists:duplicate(Nregs, 'xaire-missing-operand')),
            al_put(al_put(V, 0, nil), 1, Smap);
        false -> #{}
    end.

%% Resets SSA slots `i..n-1` of a reused register-file `!vec` back to unbound in place (zero allocation).
% local
% !unique: V: (!vec any), -> (!vec any)
% -spec xaire_clear_regs_loop(list(any()), integer(), integer()) -> list(any()).
xaire_clear_regs_loop(V, I, N) ->
    case (I >= N) of
        true -> V;
        false -> xaire_clear_regs_loop(al_put(V, I, 'xaire-missing-operand'), al_wrap((I + 1)), N)
    end.

%% Clears MV-count slot 0 and SSA slots `2..n-1` in place for zero-allocation self-tailcall reuse.
% !unique: V: (!vec any), -> (!vec any)
% -spec xaire_clear_regs(list(any()), integer()) -> list(any()).
xaire_clear_regs(V, N) ->
    xaire_clear_regs_loop(al_put(V, 0, nil), 2, N).

%% Copies elements `i..n-1` from an immutable register-file `vec` into a fresh mutable `!vec`.
% local
% !unique: Dst: (!vec any), -> (!vec any)
% -spec xaire_thaw_regs_loop(list(), list(any()), integer(), integer()) -> list(any()).
xaire_thaw_regs_loop(Src, Dst, I, N) ->
    case (I >= N) of
        true -> Dst;
        false -> xaire_thaw_regs_loop(Src, al_put(Dst, I, al_at(Src, I)), al_wrap((I + 1)), N)
    end.

%% Thaws a snapshot register-file `vec` into a fresh `!vec` for in-place execution in `xaire-step-loop-fast`.
% !unique: -> (!vec any)
% -spec xaire_thaw_regs(xaae_env_map()) -> list(any()).
xaire_thaw_regs(Env) ->
    N = al_len(Env),
    xaire_thaw_regs_loop(Env, al_vec(lists:duplicate(N, 'xaire-missing-operand')), 0, N).

%% Interns an SSA name into `smap` at dense slot `nxt` (`>= 2`) if absent.
% local
% -spec xaire_slot_add(string(), xaae_str_map(), integer()) -> any().
xaire_slot_add(Nm, Smap, Nxt) ->
    case maps:is_key(Nm, Smap) of
        true -> {values, Smap, Nxt};
        false -> {values, al_put(Smap, Nm, Nxt), al_wrap((Nxt + 1))}
    end.

%% Assigns dense register slots to every parameter in `params`.
% local
% -spec xaire_collect_params_slots(xaae_any_list(), xaae_str_map(), integer()) -> any().
xaire_collect_params_slots(Params, Smap, Nxt) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> {values, Smap, Nxt};
        false ->
            {values, M1, N1} = xaire_slot_add(al_car(al_car(Params)), Smap, Nxt),
            xaire_collect_params_slots(al_cdr(Params), M1, N1)
    end.

%% Assigns dense register slots to every instruction destination in `dsts`.
% local
% -spec xaire_collect_dsts_slots(xaae_any_list(), xaae_str_map(), integer()) -> any().
xaire_collect_dsts_slots(Dsts, Smap, Nxt) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> {values, Smap, Nxt};
        false ->
            {values, M1, N1} = xaire_slot_add(al_car(al_car(Dsts)), Smap, Nxt),
            xaire_collect_dsts_slots(al_cdr(Dsts), M1, N1)
    end.

%% Assigns dense register slots to all instruction destinations in a block, bailing out early once `nxt > 48`.
% local
% -spec xaire_collect_insts_slots(xaae_any_vec(), integer(), integer(), xaae_str_map(), integer()) -> any().
xaire_collect_insts_slots(Insts, I, N, Smap, Nxt) ->
    case ((I >= N) orelse (Nxt > 48)) of
        true -> {values, Smap, Nxt};
        false ->
            {values, M1, N1} = xaire_collect_dsts_slots(al_nth(1, al_at(Insts, I)), Smap, Nxt),
            xaire_collect_insts_slots(Insts, al_wrap((I + 1)), N, M1, N1)
    end.

%% Walks blocks of a function assigning dense slots, bailing out immediately once `nxt > 48` (large function fallback).
% local
% -spec xaire_collect_blks_slots(xaae_any_list(), xaae_str_map(), integer()) -> any().
xaire_collect_blks_slots(Blks, Smap, Nxt) ->
    case ((Blks =:= nil orelse Blks =:= []) orelse (Nxt > 48)) of
        true -> {values, Smap, Nxt};
        false ->
            Blk = al_car(Blks),
            Insts = al_nth(3, Blk),
            {values, M1, N1} = xaire_collect_params_slots(al_nth(2, Blk), Smap, Nxt),
            case (N1 > 48) of
                true -> {values, M1, N1};
                false ->
                    {values, M2, N2} = xaire_collect_insts_slots(Insts, 0, al_len(Insts), M1, N1),
                    xaire_collect_blks_slots(al_cdr(Blks), M2, N2)
            end
    end.

%% Attaches pre-resolved dense slots onto every `'var` operand (recursing into `blk-ref` and `sw-arm` args).
% local
% -spec xaire_resolve_op(any(), xaae_str_map()) -> any().
xaire_resolve_op(Op, Smap) ->
    case (not (is_list(Op) andalso Op =/= [])) of
        true -> Op;
        false ->
            Tag = al_car(Op),
            case (Tag =:= var) of
                true -> Nm = al_car(al_cdr(Op)),
                [var, Nm, al_map_get_or(Smap, Nm, -1)];
                false -> case (Tag =:= 'blk-ref') of
                    true -> ['blk-ref', al_car(al_cdr(Op)), xaire_resolve_ops(al_nth(2, Op), Smap, nil)];
                    false -> case (Tag =:= 'sw-arm') of
                        true -> ['sw-arm', al_car(al_cdr(Op)), xaire_resolve_op(al_nth(2, Op), Smap)];
                        false -> Op
                    end
                end
            end
    end.

%% Maps `xaire-resolve-op` over an operand list, preserving order.
% local
% -spec xaire_resolve_ops(xaae_any_list(), xaae_str_map(), xaae_any_list()) -> xaae_any_list().
xaire_resolve_ops(Ops, Smap, Acc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> lists:reverse(Acc);
        false -> xaire_resolve_ops(al_cdr(Ops), Smap, al_cons(xaire_resolve_op(al_car(Ops), Smap), Acc))
    end.

%% Attaches dense slots onto every parameter entry `(nm ty facts)` -> `(nm ty facts slot)`.
% local
% -spec xaire_resolve_params(xaae_any_list(), xaae_str_map(), xaae_any_list()) -> xaae_any_list().
xaire_resolve_params(Params, Smap, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Params),
            xaire_resolve_params(
                al_cdr(Params),
                Smap,
                al_cons([al_nth(0, P), al_nth(1, P), al_nth(2, P), al_map_get_or(Smap, al_nth(0, P), -1)], Acc)
            )
    end.

%% Attaches dense slots onto every destination entry `(nm ty)` -> `(nm ty slot)`.
% local
% -spec xaire_resolve_dsts(xaae_any_list(), xaae_str_map(), xaae_any_list()) -> xaae_any_list().
xaire_resolve_dsts(Dsts, Smap, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Dsts),
            xaire_resolve_dsts(
                al_cdr(Dsts),
                Smap,
                al_cons([al_nth(0, D), al_nth(1, D), al_map_get_or(Smap, al_nth(0, D), -1)], Acc)
            )
    end.

%% Collects the integer slot vector for a resolved parameter list.
% local
% -spec xaire_param_slots_vec(xaae_any_list(), xaae_any_list()) -> list().
xaire_param_slots_vec(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xaire_list_to_vec(lists:reverse(Acc));
        false -> xaire_param_slots_vec(al_cdr(Params), al_cons(al_nth(3, al_car(Params)), Acc))
    end.

%% Maps fast-path AIR-H and 64-bit AIR-L opcodes to dense integer jump-table tags (`0` = slow path).
% local
% -spec xaire_fop_code(any(), any()) -> integer().
xaire_fop_code(Tag, Dty) ->
    case Tag of
        'h.const' -> 1;
        'h.add' -> 2;
        'h.sub' -> 3;
        'h.mul' -> 4;
        'h.div' -> 5;
        'h.mod' -> 6;
        'h.lt' -> 7;
        'h.le' -> 8;
        'h.gt' -> 9;
        'h.ge' -> 10;
        'h.num.eq' -> 11;
        'h.fx.add' -> 12;
        'h.fx.sub' -> 13;
        'h.fx.mul' -> 14;
        'h.fx.and' -> 15;
        'h.fx.or' -> 16;
        'h.fx.xor' -> 17;
        'h.fx.shl' -> 18;
        'h.fx.shr' -> 19;
        'h.fx.eq' -> 20;
        'h.fx.lt' -> 21;
        'h.fx.le' -> 22;
        'h.fx.gt' -> 23;
        'h.fx.ge' -> 24;
        'h.eq' -> 25;
        'h.ne' -> 26;
        'h.null?' -> 27;
        'l.add' -> case (Dty =:= "i64") of
            true -> 28;
            false -> 0
        end;
        'l.sub' -> case (Dty =:= "i64") of
            true -> 29;
            false -> 0
        end;
        'l.mul' -> case (Dty =:= "i64") of
            true -> 30;
            false -> 0
        end;
        'l.eq' -> 31;
        'l.ne' -> 32;
        'l.lt' -> 33;
        'l.le' -> 34;
        'l.gt' -> 35;
        'l.ge' -> 36;
        _ -> 0
    end.

%% Extracts a resolved `'var` slot (`>= 2`), or `-1` for non-var/unresolved operands.
% local
% -spec xaire_op_var_slot(any()) -> integer().
xaire_op_var_slot(Op) ->
    case ((is_list(Op) andalso Op =/= []) andalso
        (al_car(Op) =:= var) andalso
        al_pairp(al_cdr(al_cdr(Op)))) of
        true -> al_nth(2, Op);
        false -> -1
    end.

%% Extracts either a resolved `'var` slot (`>= 2`) or a pre-wrapped `imm-i` `(xaire-i64 val)` for AIR-L fast ops.
% local
% -spec xaire_l_fast_opnd(any()) -> any().
xaire_l_fast_opnd(Op) ->
    case (is_list(Op) andalso Op =/= []) of
        true ->
            T0 = al_car(Op),
            case ((T0 =:= var) andalso al_pairp(al_cdr(al_cdr(Op))) andalso (al_nth(2, Op) >= 2)) of
                true -> al_nth(2, Op);
                false -> case (T0 =:= 'imm-i') of
                    true -> xaire_mk_i64(al_car(al_cdr(Op)));
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Pre-compiles one resolved instruction into `#(fop dslot a0 a1)` for `xaire-step-fast-inst`, or `nil` for slow fallback.
% local
% -spec xaire_compile_finst(xaae_any_list()) -> any().
xaire_compile_finst(Inst) ->
    Dsts = al_car(al_cdr(Inst)),
    Args = al_nth(3, Inst),
    Facts = al_nth(4, Inst),
    case (not ((is_list(Dsts) andalso Dsts =/= []) andalso
        al_null(al_cdr(Dsts)) andalso
        (Facts =:= nil orelse Facts =:= []))) of
        true -> nil;
        false ->
            D0 = al_car(Dsts),
            Dty = al_nth(1, D0),
            Dsl = al_nth(2, D0),
            Fop = xaire_fop_code(al_car(Inst), Dty),
            case ((Fop =< 0) orelse (Dsl < 2)) of
                true -> nil;
                false -> case (Fop =:= 1) of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                        true ->
                            Op0 = al_car(Args),
                            T0 = al_car(Op0),
                            case ((T0 =:= 'imm-i') orelse (T0 =:= 'imm-f') orelse (T0 =:= 'imm-str') orelse (T0 =:= 'imm-quote')) of
                                true -> al_vec([1, Dsl, al_car(al_cdr(Op0)), 0]);
                                false -> case (T0 =:= 'imm-nil') of
                                    true -> al_vec([1, Dsl, nil, 0]);
                                    false -> case (T0 =:= 'imm-t') of
                                        true -> al_vec([1, Dsl, true, 0]);
                                        false -> nil
                                    end
                                end
                            end;
                        false -> nil
                    end;
                    false -> case (Fop =:= 27) of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                            true ->
                                S0 = xaire_op_var_slot(al_car(Args)),
                                case (S0 >= 2) of
                                    true -> al_vec([27, Dsl, S0, 0]);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Fop >= 28) of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                al_null(al_cdr(al_cdr(Args)))) of
                                true ->
                                    O0 = xaire_l_fast_opnd(al_car(Args)),
                                    O1 = xaire_l_fast_opnd(al_car(al_cdr(Args))),
                                    case ((not (O0 =:= nil orelse O0 =:= [])) andalso (not (O1 =:= nil orelse O1 =:= []))) of
                                        true -> al_vec([Fop, Dsl, O0, O1]);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                al_null(al_cdr(al_cdr(Args)))) of
                                true -> S0_1 = xaire_op_var_slot(al_car(Args)),
                                S1 = xaire_op_var_slot(al_car(al_cdr(Args))),
                                case ((S0_1 >= 2) andalso (S1 >= 2)) of
                                    true -> al_vec([Fop, Dsl, S0_1, S1]);
                                    false -> nil
                                end;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Resolves all instructions of a block into `(values resolved-insts-vec finsts-vec)` using in-place `!vec` fills.
% local
% !unique: Rvec: (!vec any), Fvec: (!vec any)
% -spec xaire_compile_insts_loop(list(), integer(), integer(), xaae_str_map(), list(any()), list(any())) -> any().
xaire_compile_insts_loop(Src, I, N, Smap, Rvec, Fvec) ->
    case (I >= N) of
        true -> {values, Rvec, Fvec};
        false ->
            Ins = al_at(Src, I),
            Rins = [
                al_nth(0, Ins),
                xaire_resolve_dsts(al_nth(1, Ins), Smap, nil),
                al_nth(2, Ins),
                xaire_resolve_ops(al_nth(3, Ins), Smap, nil),
                al_nth(4, Ins),
                al_nth(5, Ins),
                al_nth(6, Ins)
            ],
            Fi = xaire_compile_finst(Rins),
            xaire_compile_insts_loop(Src, al_wrap((I + 1)), N, Smap, al_put(Rvec, I, Rins), al_put(Fvec, I, Fi))
    end.

%% Extracts a 0..3-element vector of resolved `'var` slot indices for fast edge/call binding, or `nil` on mismatch.
% local
% -spec xaire_edge_arg_slots(xaae_any_list(), integer()) -> any().
xaire_edge_arg_slots(Aops, Want) ->
    case (Want =:= 0) of
        true -> case (Aops =:= nil orelse Aops =:= []) of
            true -> al_vec([]);
            false -> nil
        end;
        false -> case (Want =:= 1) of
            true -> case ((is_list(Aops) andalso Aops =/= []) andalso al_null(al_cdr(Aops))) of
                true ->
                    S0 = xaire_op_var_slot(al_car(Aops)),
                    case (S0 >= 2) of
                        true -> al_vec([S0]);
                        false -> nil
                    end;
                false -> nil
            end;
            false -> case (Want =:= 2) of
                true -> case ((is_list(Aops) andalso Aops =/= []) andalso
                    al_pairp(al_cdr(Aops)) andalso
                    al_null(al_cdr(al_cdr(Aops)))) of
                    true ->
                        S0_1 = xaire_op_var_slot(al_car(Aops)),
                        S1 = xaire_op_var_slot(al_car(al_cdr(Aops))),
                        case ((S0_1 >= 2) andalso (S1 >= 2)) of
                            true -> al_vec([S0_1, S1]);
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Want =:= 3) of
                    true -> case ((is_list(Aops) andalso Aops =/= []) andalso
                        al_pairp(al_cdr(Aops)) andalso
                        al_pairp(al_cdr(al_cdr(Aops))) andalso
                        al_null(al_cdr(al_cdr(al_cdr(Aops))))) of
                        true ->
                            S0_2 = xaire_op_var_slot(al_car(Aops)),
                            S1_1 = xaire_op_var_slot(al_car(al_cdr(Aops))),
                            S2 = xaire_op_var_slot(al_nth(2, Aops)),
                            case ((S0_2 >= 2) andalso (S1_1 >= 2) andalso (S2 >= 2)) of
                                true -> al_vec([S0_2, S1_1, S2]);
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Pre-compiles a block terminator (`br`, `jump`, `tailcall*`) with direct target block IDs and slot vectors, or `nil`.
% local
% -spec xaire_compile_fterm(string(), xaae_any_list(), xaae_str_map(), xaae_str_map()) -> any().
xaire_compile_fterm(Fname, Term, BidMap, BpsMap) ->
    Ttag = al_car(Term),
    Targs = al_nth(2, Term),
    case Ttag of
        br -> case ((is_list(Targs) andalso Targs =/= []) andalso
            al_pairp(al_cdr(Targs)) andalso
            al_pairp(al_cdr(al_cdr(Targs)))) of
            true ->
                Csl = xaire_op_var_slot(al_car(Targs)),
                Bt = al_car(al_cdr(Targs)),
                Bf = al_nth(2, Targs),
                Idt = al_map_get_or(BidMap, al_car(al_cdr(Bt)), -1),
                Idf = al_map_get_or(BidMap, al_car(al_cdr(Bf)), -1),
                case ((Csl >= 2) andalso (Idt >= 0) andalso (Idf >= 0)) of
                    true ->
                        Pst = maps:get(al_car(al_cdr(Bt)), BpsMap, nil),
                        Psf = maps:get(al_car(al_cdr(Bf)), BpsMap, nil),
                        Ast = xaire_edge_arg_slots(al_nth(2, Bt), al_len(Pst)),
                        Asf = xaire_edge_arg_slots(al_nth(2, Bf), al_len(Psf)),
                        case ((not (Ast =:= nil orelse Ast =:= [])) andalso (not (Asf =:= nil orelse Asf =:= []))) of
                            true -> al_vec([1, Csl, Idt, Pst, Ast, Idf, Psf, Asf]);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        jump -> case (al_null(case al_pairp(al_cdr(al_cdr(al_cdr(Term)))) of
                true -> al_nth(3, Term);
                false -> nil
            end) andalso
            (is_list(Targs) andalso Targs =/= []) andalso
            (al_car(al_car(Targs)) =:= 'blk-ref')) of
            true ->
                Br = al_car(Targs),
                Id = al_map_get_or(BidMap, al_car(al_cdr(Br)), -1),
                case (Id >= 0) of
                    true ->
                        Ps = maps:get(al_car(al_cdr(Br)), BpsMap, nil),
                        As = xaire_edge_arg_slots(al_nth(2, Br), al_len(Ps)),
                        case (not (As =:= nil orelse As =:= [])) of
                            true -> al_vec([2, Id, Ps, As]);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        AlCase_1 when AlCase_1 =:= tailcall; AlCase_1 =:= 'tailcall.u' -> case (al_null(case al_pairp(al_cdr(al_cdr(al_cdr(Term)))) of
                true -> al_nth(3, Term);
                false -> nil
            end) andalso
            (is_list(Targs) andalso Targs =/= []) andalso
            is_list(al_car(al_cdr(al_car(Targs))))) of
            true ->
                Cname = al_car(al_cdr(al_car(Targs))),
                Ca = al_cdr(Targs),
                Na = xaire_list_len(Ca),
                As_1 = case (Na =< 3) of
                    true -> xaire_edge_arg_slots(Ca, Na);
                    false -> nil
                end,
                case (not (As_1 =:= nil orelse As_1 =:= [])) of
                    true ->
                        case (Cname =:= Fname) of
                            true -> al_vec([4, Cname, As_1]);
                            false -> al_vec([3, Cname, As_1])
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        _ -> nil
    end.

%% Indexes parsed blocks by integer ID `0..nb-1` and pre-resolves each block's parameter slot vector.
% local
% -spec xaire_index_blks_loop(xaae_any_list(), integer(), xaae_str_map(), xaae_str_map(), xaae_str_map()) -> any().
xaire_index_blks_loop(Blks, Bid, Smap, BidMap, BpsMap) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> {values, BidMap, BpsMap, Bid};
        false ->
            Blk = al_car(Blks),
            Bn = al_nth(1, Blk),
            Rps = xaire_resolve_params(al_nth(2, Blk), Smap, nil),
            xaire_index_blks_loop(
                al_cdr(Blks),
                al_wrap((Bid + 1)),
                Smap,
                al_put(BidMap, Bn, Bid),
                al_put(BpsMap, Bn, xaire_param_slots_vec(Rps, nil))
            )
    end.

%% Finalizes all blocks of a function into 8-slot `blk` vectors stored in both `blk-map` and `blks-vec`.
% local
% !unique: Bvec: (!vec any)
% -spec xaire_build_blks_loop(string(), xaae_any_list(), integer(), xaae_str_map(), xaae_str_map(), xaae_str_map(), xaae_str_map(), list(any())) -> any().
xaire_build_blks_loop(Fname, Blks, Bid, Smap, BidMap, BpsMap, Bmap, Bvec) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> {values, Bmap, Bvec};
        false ->
            Blk = al_car(Blks),
            Bn = al_nth(1, Blk),
            Rps = xaire_resolve_params(al_nth(2, Blk), Smap, nil),
            Insts = al_nth(3, Blk),
            Ni = al_len(Insts),
            Term0 = al_nth(4, Blk),
            Tattrs = case al_pairp(al_cdr(al_cdr(al_cdr(Term0)))) of
                true -> al_nth(3, Term0);
                false -> nil
            end,
            Rterm = [al_nth(0, Term0), al_nth(1, Term0), xaire_resolve_ops(al_nth(2, Term0), Smap, nil), Tattrs],
            Fterm = xaire_compile_fterm(Fname, Rterm, BidMap, BpsMap),
            {values, Rinsts, Finsts} = xaire_compile_insts_loop(
                Insts,
                0,
                Ni,
                Smap,
                al_vec(lists:duplicate(Ni, nil)),
                al_vec(lists:duplicate(Ni, nil))
            ),
            Bobj = al_vec([blk, Bn, Rps, Rinsts, Rterm, Finsts, Fterm, maps:get(Bn, BpsMap, nil)]),
            xaire_build_blks_loop(
                Fname,
                al_cdr(Blks),
                al_wrap((Bid + 1)),
                Smap,
                BidMap,
                BpsMap,
                al_put(Bmap, Bn, Bobj),
                al_put(Bvec, Bid, Bobj)
            )
    end.

%% Builds lightweight 8-slot `blk` vectors in `blk-map` for large functions (`> 48` SSA slots) with zero per-instruction pre-pass.
% local
% -spec xaire_build_raw_blks_loop(xaae_any_list(), xaae_str_map()) -> xaae_str_map().
xaire_build_raw_blks_loop(Blks, Bmap) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Bmap;
        false ->
            Blk = al_car(Blks),
            Bn = al_nth(1, Blk),
            Bobj = al_vec([blk, Bn, al_nth(2, Blk), al_nth(3, Blk), al_nth(4, Blk), nil, nil, nil]),
            xaire_build_raw_blks_loop(al_cdr(Blks), al_put(Bmap, Bn, Bobj))
    end.

%% Compiles parsed function metadata and block list into a 13-slot `fn` vector: dense `!vec` slots + fast opcodes when
%% `nregs <= 48`, or lightweight raw `blk` vectors (`nregs = 0`, string-map env) when `nregs > 48` with O(nb) cost.
% -spec xaire_compile_fn(string(), xaae_any_list(), xaae_any_list(), xaae_any_list(), string(), xaae_str_map(), xaae_any_list()) -> list().
xaire_compile_fn(Fname, Fparams, Rets, Blks, EntryBname, Valtypes, Attrs) ->
    {values, Sm0, N0} = xaire_collect_params_slots(Fparams, #{}, 2),
    {values, Smap, Nregs} = xaire_collect_blks_slots(Blks, Sm0, N0),
    case (Nregs > 48) of
        true ->
            Bmap = xaire_build_raw_blks_loop(Blks, #{}),
            al_vec([
                fn,
                Fname,
                Fparams,
                Rets,
                Bmap,
                EntryBname,
                Valtypes,
                Attrs,
                maps:get(EntryBname, Bmap, nil),
                0,
                nil,
                nil,
                nil
            ]);
        false ->
            Rfparams = xaire_resolve_params(Fparams, Smap, nil),
            Fpslots = xaire_param_slots_vec(Rfparams, nil),
            {values, BidMap, BpsMap, Nb} = xaire_index_blks_loop(Blks, 0, Smap, #{}, #{}),
            {values, Bmap_1, Bvec} = xaire_build_blks_loop(Fname, Blks, 0, Smap, BidMap, BpsMap, #{}, al_vec(lists:duplicate(Nb, nil))),
            al_vec([
                fn,
                Fname,
                Rfparams,
                Rets,
                Bmap_1,
                EntryBname,
                Valtypes,
                Attrs,
                maps:get(EntryBname, Bmap_1, nil),
                Nregs,
                Smap,
                Fpslots,
                Bvec
            ])
    end.

%% Lazily compiles a parsed `fn` descriptor on first invocation (`slot 9 == -1`) and caches it in `fmap`.
% -spec xaire_ensure_fn(list(), xaae_str_map()) -> any().
xaire_ensure_fn(Fn, Fmap) ->
    case (al_at(Fn, 9) >= 0) of
        true -> {values, Fn, Fmap};
        false ->
            Cfn = xaire_compile_fn(
                al_at(Fn, 1),
                al_at(Fn, 2),
                al_at(Fn, 3),
                al_at(Fn, 10),
                al_at(Fn, 5),
                al_at(Fn, 6),
                al_at(Fn, 7)
            ),
            {values, Cfn, al_put(Fmap, al_at(Fn, 1), Cfn)}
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

al_f64_trunc(X) when X == 0.0 -> X;
al_f64_trunc(X) when X < 0.0 -> math:ceil(X);
al_f64_trunc(X) -> math:floor(X).

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

