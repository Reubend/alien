% [Alien pure view (erlang) | 93 fns, 0 structs | 45 effectful]
-module(alien_mod).
-export([xaire_match_sw_key_p/2, xaire_match_case_arms/3, xaire_var_results_p/1, xaire_call_fills_results_p/2, xaire_rg_remove/3, xaire_rg_add/2, xaire_term_retguard/1, xaire_push_tail_rg/2, xaire_check_rgs_loop/4, xaire_apply_frame_rgs/4, xaire_exec_call_clo/6, xaire_exec_call/5, xaire_fold_rt_binop/4, xaire_map_new_loop/3, xaire_packed_builtin_label/3, xaire_call_builtin_vals/3, xaire_save_result_count/4, xaire_read_result_count/3, xaire_save_call_result_count/3, xaire_insts_has_clo_self_p/3, xaire_fn_uses_clo_self_p/1, xaire_trap_err_msg/1, xaire_find_try_frame/1, xaire_restore_try_st/5, xaire_unwind_trap_frame/4, xaire_unwind_trap/2, xaire_return_rvals/4, xaire_raw_struct_set/6, xaire_exec_vec_set_or_put/5, xaire_exec_write_stdout/4, xaire_exec_xa_try/4, xaire_exec_map_fold/4, xaire_exec_force/4, xaire_frame_live_p/2, xaire_live_task_recs/2, xaire_push_task_rec/3, xaire_count_arenas_from/3, xaire_task_arena_depth/3, xaire_exec_clo_call/5, xaire_flatten_apply_tail/4, xaire_flatten_apply_args/4, xaire_fit_mv_vals/3, xaire_drop_arenas_for_frame/3, xaire_result_count_attr/3, xaire_take_result_count/2, xaire_ret_result_count/2, xaire_unwind_cstk_to/2, xaire_fmt_vals_list/2, xaire_fmt_trap_vals/4, xaire_coerce_cli_arg/2, xaire_coerce_cli_args/3, xaire_write_raw_bytes_loop/4, xaire_materialize_raw_data_loop/4, xaire_tc_captured_stdout/1, xaire_eval_module_opts/6, xaire_eval_module/5, xaire_run_src/5, xaire_run_src_io/5]).

%% Tests whether a dereferenced scrutinee matches a parsed `switch` / `h.case` key descriptor.
% -spec xaire_match_sw_key_p(any(), xaae_any_list()) -> boolean().
xaire_match_sw_key_p(V, Kdesc) ->
    Ktag = al_car(Kdesc),
    case (Ktag =:= 'k-int') of
        true -> Nv = xaire_unwrap_strict_int(V),
        (is_number(Nv) andalso (Nv == al_nth(1, Kdesc)));
        false -> case (Ktag =:= 'k-sym') of
            true -> ((not (V =:= nil orelse V =:= [])) andalso
                (not (V =:= true)) andalso
                is_atom(V) andalso
                (al_str(V) =:= al_nth(1, Kdesc)));
            false -> case (Ktag =:= 'k-str') of
                true -> (is_list(V) andalso (V =:= al_nth(1, Kdesc)));
                false -> case (Ktag =:= 'k-nil') of
                    true -> (V =:= nil orelse V =:= []);
                    false -> case (Ktag =:= 'k-t') of
                        true -> (V =:= true);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Scans `switch` / `h.case` arms in order, returning the first matching target block or trailing default `blk-ref`.
% -spec xaire_match_case_arms(any(), xaae_any_list(), xaae_gen_set()) -> any().
xaire_match_case_arms(V, Arms, DeadGens) ->
    case (Arms =:= nil orelse Arms =:= []) of
        true -> nil;
        false ->
            Arm = al_car(Arms),
            case (al_car(Arm) =:= 'sw-arm') of
                true -> case al_truthy(xaire_match_sw_key_p(V, al_nth(1, Arm))) of
                    true -> al_nth(2, Arm);
                    false -> xaire_match_case_arms(V, al_cdr(Arms), DeadGens)
                end;
                false -> case (al_car(Arm) =:= 'blk-ref') of
                    true -> Arm;
                    false -> xaire_match_case_arms(V, al_cdr(Arms), DeadGens)
                end
            end
    end.

%% Checks a function's attribute list for `var-results`, indicating variable-arity multi-value return padding.
% -spec xaire_var_results_p(xaae_any_list()) -> boolean().
xaire_var_results_p(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (xaire_ident_str(al_car(Attrs)) =:= "var-results") of
            true -> true;
            false -> xaire_var_results_p(al_cdr(Attrs))
        end
    end.

%% Determines whether a call site should pad/truncate multi-value returns (indirect/MV/builtin calls or `var-results` callees).
% -spec xaire_call_fills_results_p(list(), xaae_state()) -> boolean().
xaire_call_fills_results_p(CalleeFn, St) ->
    Ins = al_at(al_at(xaire_st_blk(St), 3), xaire_st_pc(St)),
    Op = al_nth(2, Ins),
    Args = al_nth(3, Ins),
    Rname = case ((Op =:= "call.rt") andalso (is_list(Args) andalso Args =/= [])) of
        true -> al_nth(1, al_car(Args));
        false -> nil
    end,
    case (Op =:= "call.clo") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "h.mv.call") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Rname =:= "rt_b_funcall") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Rname =:= "rt_b_apply") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case xaire_var_results_p(al_at(CalleeFn, 7)) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            (xaire_list_len(al_at(CalleeFn, 3)) >= 1)
                                    end
                            end
                    end
            end
    end.

%% Removes any existing occurrence of guard kind `k` from a pending ret-guard list before move-to-front insertion.
xaire_rg_remove(K, Rgs, Acc) ->
    case (Rgs =:= nil orelse Rgs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (K =:= al_car(Rgs)) of
            true -> xaire_rg_remove(K, al_cdr(Rgs), Acc);
            false -> xaire_rg_remove(K, al_cdr(Rgs), al_cons(al_car(Rgs), Acc))
        end
    end.

%% Inserts guard kind `k` at the front of the active frame's pending ret-guard list (preserving inner-to-outer order).
xaire_rg_add(K, Rgs) ->
    case (K =:= nil orelse K =:= []) of
        true -> Rgs;
        false -> al_cons(K, xaire_rg_remove(K, Rgs, nil))
    end.

%% Extracts the string kind from a terminator's `(attr ret-guard <kind>)` attribute, or nil when absent.
xaire_term_retguard(Attrs) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Attrs)) andalso
            (xaire_ident_str(al_car(al_car(Attrs))) =:= "ret-guard") andalso
            al_pairp(al_cdr(al_car(Attrs)))) of
            true -> V = al_nth(1, al_car(Attrs)),
            case is_list(V) of
                true -> V;
                false -> case is_atom(V) of
                    true -> al_str(V);
                    false -> nil
                end
            end;
            false -> xaire_term_retguard(al_cdr(Attrs))
        end
    end.

%% Records a tailcall's ret-guard kind in O(1) space on the top call-stack frame (or a single `'root-rg` frame).
xaire_push_tail_rg(Rg, St) ->
    case (Rg =:= nil orelse Rg =:= []) of
        true -> St;
        false ->
            Cstk = xaire_st_cstk(St),
            Ncstk = case (Cstk =:= nil orelse Cstk =:= []) of
                true -> [['root-rg', nil, nil, nil, nil, -1, nil, nil, [Rg]]];
                false -> case (al_car(al_car(Cstk)) =:= 'root-rg') of
                    true -> Fr = al_car(Cstk),
                    al_cons(['root-rg', nil, nil, nil, nil, -1, nil, nil, xaire_rg_add(Rg, al_nth(8, Fr))], al_cdr(Cstk));
                    false -> case (al_car(al_car(Cstk)) =:= 'try-frame') of
                        true -> Fr_1 = al_car(Cstk),
                        al_cons([
    'try-frame',
    al_nth(1, Fr_1),
    al_nth(2, Fr_1),
    al_nth(3, Fr_1),
    al_nth(4, Fr_1),
    al_nth(5, Fr_1),
    al_nth(6, Fr_1),
    al_nth(7, Fr_1),
    xaire_rg_add(Rg, al_nth(8, Fr_1)),
    al_nth(9, Fr_1),
    al_nth(10, Fr_1),
    al_nth(11, Fr_1)
], al_cdr(Cstk));
                        false -> case (al_car(al_car(Cstk)) =:= 'fold-frame') of
                            true -> Fr_2 = al_car(Cstk),
                            al_cons([
    'fold-frame',
    al_nth(1, Fr_2),
    al_nth(2, Fr_2),
    al_nth(3, Fr_2),
    al_nth(4, Fr_2),
    al_nth(5, Fr_2),
    al_nth(6, Fr_2),
    al_nth(7, Fr_2),
    xaire_rg_add(Rg, al_nth(8, Fr_2)),
    al_nth(9, Fr_2),
    al_nth(10, Fr_2),
    al_nth(11, Fr_2),
    al_nth(12, Fr_2),
    al_nth(13, Fr_2)
], al_cdr(Cstk));
                            false -> Fr_3 = al_car(Cstk),
                            al_cons([
    al_nth(0, Fr_3),
    al_nth(1, Fr_3),
    al_nth(2, Fr_3),
    al_nth(3, Fr_3),
    al_nth(4, Fr_3),
    al_nth(5, Fr_3),
    al_nth(6, Fr_3),
    al_nth(7, Fr_3),
    xaire_rg_add(Rg, al_nth(8, Fr_3))
], al_cdr(Cstk))
                        end
                    end
                end
            end,
            al_vec([
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                Ncstk,
                al_at(St, 5),
                al_at(St, 6),
                al_at(St, 7),
                al_at(St, 8),
                al_at(St, 9),
                al_at(St, 10),
                al_at(St, 11),
                al_at(St, 12),
                al_at(St, 13),
                al_at(St, 14),
                al_at(St, 15),
                al_at(St, 16),
                al_at(St, 17),
                al_at(St, 18),
                al_at(St, 19),
                al_at(St, 20),
                al_at(St, 21)
            ])
    end.

%% Checks a single return value against a pending list of ret-guard kinds in inner-to-outer order, trapping on mismatch.
xaire_check_rgs_loop(Rgs, V, Dgen, Mem) ->
    case (Rgs =:= nil orelse Rgs =:= []) of
        true -> {values, true, true};
        false -> case (al_car(Rgs) =:= "any") of
            true -> xaire_check_rgs_loop(al_cdr(Rgs), V, Dgen, Mem);
            false -> {values, Okm, Hit} = xaire_val_is_kind_p(V, al_car(Rgs), Dgen, Mem),
            case (Okm =:= nil orelse Okm =:= []) of
                true -> {values, nil, Hit};
                false -> case (Hit =:= nil orelse Hit =:= []) of
                    true -> {values, nil, [trap, "type", ("ret-guard failed: expected " ++ al_car(Rgs))]};
                    false -> xaire_check_rgs_loop(al_cdr(Rgs), V, Dgen, Mem)
                end
            end
        end
    end.

%% Truncates multi-value results to one value and runs any pending frame ret-guards before resuming the caller.
xaire_apply_frame_rgs(Rgs, Rvals, Dgen, Mem) ->
    case (Rgs =:= nil orelse Rgs =:= []) of
        true -> {values, true, Rvals};
        false ->
            V0 = case (is_list(Rvals) andalso Rvals =/= []) of
                true -> al_car(Rvals);
                false -> nil
            end,
            {values, Ok, Err} = xaire_check_rgs_loop(Rgs, V0, Dgen, Mem),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Err};
                false -> {values, true, [V0]}
            end
    end.

%% Invokes an AIR function (with optional active closure), performing O(1) TCO frame replacement
%% on tail calls and trapping if a tail call occurs inside an active catch or arena region.
% -spec xaire_exec_call_clo(list(), xaae_any_list(), any(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_call_clo(CalleeFn, ArgVals, CloV, Dsts, IsTail, St) ->
    Cfid = xaire_st_cfid(St),
    Kstk = xaire_st_kstk(St),
    Astk = xaire_st_astk(St),
    case (al_truthy(IsTail) andalso
        (((is_list(Kstk) andalso Kstk =/= []) andalso (al_nth(0, al_car(Kstk)) == Cfid)) orelse
            ((is_list(Astk) andalso Astk =/= []) andalso (al_cdr(al_car(Astk)) == Cfid)))) of
        true -> {values, nil, [trap, "user", "tailcall illegal inside active catch or arena region"]};
        false ->
            {values, Cfn, Fmap1} = xaire_ensure_fn(CalleeFn, xaire_st_fmap(St)),
            Fparams = al_at(Cfn, 2),
            Eblk = al_at(Cfn, 8),
            {values, Ok, Env1} = xaire_bind_params_loop(
                Fparams,
                ArgVals,
                xaire_new_regs(al_at(Cfn, 9), al_at(Cfn, 10)),
                xaire_st_chkf(St),
                xaire_st_dgen(St),
                xaire_st_mem(St),
                al_at(Cfn, 1)
            ),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Env1};
                false ->
                    {values, Ok2, Env2} = xaire_bind_params_loop(
                        al_at(Eblk, 2),
                        ArgVals,
                        Env1,
                        xaire_st_chkf(St),
                        xaire_st_dgen(St),
                        xaire_st_mem(St),
                        (al_at(Cfn, 1) ++ ":entry")
                    ),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Env2};
                        false -> case al_truthy(IsTail) of
                            true -> {values, true, al_vec([
    Cfn,
    Eblk,
    0,
    Env2,
    al_at(St, 4),
    Kstk,
    Astk,
    al_at(St, 7),
    al_at(St, 8),
    al_at(St, 9),
    al_at(St, 10),
    al_at(St, 11),
    al_at(St, 12),
    (al_at(St, 13) - 1),
    (al_at(St, 14) + 1),
    al_at(St, 15),
    Fmap1,
    al_at(St, 17),
    al_at(St, 18),
    Cfid,
    al_at(St, 20),
    CloV
])};
                            false -> Nfid = al_at(St, 18),
                            RetFrame = [
                                xaire_st_fn(St),
                                xaire_st_blk(St),
                                al_wrap((xaire_st_pc(St) + 1)),
                                xaire_st_env(St),
                                Dsts,
                                Cfid,
                                xaire_st_cur_clo(St),
                                xaire_call_fills_results_p(Cfn, St),
                                nil
                            ],
                            {values, true, al_vec([
    Cfn,
    Eblk,
    0,
    Env2,
    al_cons(RetFrame, al_at(St, 4)),
    Kstk,
    Astk,
    al_at(St, 7),
    al_at(St, 8),
    al_at(St, 9),
    al_at(St, 10),
    al_at(St, 11),
    al_at(St, 12),
    (al_at(St, 13) - 1),
    (al_at(St, 14) + 1),
    al_at(St, 15),
    Fmap1,
    al_at(St, 17),
    (Nfid + 1),
    Nfid,
    al_at(St, 20),
    CloV
])}
                        end
                    end
            end
    end.

%% Direct non-closure wrapper around `xaire-exec-call-clo` for `call`, `call.u`, `tailcall`, and `tailcall.u`.
% -spec xaire_exec_call(list(), xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_call(CalleeFn, ArgVals, Dsts, IsTail, St) ->
    xaire_exec_call_clo(CalleeFn, ArgVals, nil, Dsts, IsTail, St).

%% Left-folds variadic builtin arithmetic (`+`, `-`, `*`) through two-argument runtime routines.
% !caps: !try
% -spec xaire_fold_rt_binop(string(), any(), xaae_any_list(), xaae_state()) -> any().
xaire_fold_rt_binop(Rname, Acc, Rest, St) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> {values, true, [Acc]};
        false ->
            {values, Ok, R} = xaire_call_rt(Rname, [Acc, al_car(Rest)], St),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, R};
                false -> xaire_fold_rt_binop(Rname, al_car(R), al_cdr(Rest), St)
            end
    end.

%% Puts flat alternating key/value closure arguments into acc for the first-class `map` builtin (rt_b_map_new).
% !caps: !try
% -spec xaire_map_new_loop(any(), xaae_any_list(), xaae_state()) -> any().
xaire_map_new_loop(Acc, Kvs, St) ->
    case (Kvs =:= nil orelse Kvs =:= []) of
        true -> {values, true, [Acc]};
        false ->
            {values, Ok, R} = xaire_call_rt("rt_b_map_put", [Acc, al_car(Kvs), al_car(al_cdr(Kvs))], St),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, R};
                false -> xaire_map_new_loop(al_car(R), al_cdr(al_cdr(Kvs)), St)
            end
    end.

%% Translate the spelling of a first-class builtin to a packed runtime label, if it is supported.
% -spec xaire_packed_builtin_label(string(), integer(), xaae_str_list()) -> string().
xaire_packed_builtin_label(Name, I, Acc) ->
    case (I >= al_len(Name)) of
        true -> ("rt_b_" ++ bytes_concat(lists:reverse(Acc)));
        false ->
            Ch = al_at(Name, I),
            xaire_packed_builtin_label(
                Name,
                al_wrap((I + 1)),
                al_cons(bytes_byte(
                    case (Ch =:= 45) of
                        true -> 95;
                        false -> Ch
                    end
                ), Acc)
            )
    end.

%% Maps a first-class Alien builtin name to its direct `rt_b_*` / `rt_*` runtime routine target, or `nil`.
% local
% -spec xaire_builtin_rt_alias(string()) -> string() | nil.
xaire_builtin_rt_alias(Bname) ->
    case Bname of
        "vec" -> "rt_b_vec";
        "/" -> "rt_div2";
        "mod" -> "rt_mod2";
        "<" -> "rt_b_lt";
        "<=" -> "rt_b_le";
        ">" -> "rt_b_gt";
        ">=" -> "rt_b_ge";
        "=" -> "rt_b_num_eq";
        "equal" -> "rt_b_equal";
        "cons" -> "rt_b_cons";
        AlCase_1 when AlCase_1 =:= "numberp"; AlCase_1 =:= "integerp" -> "rt_b_numberp";
        "strbufp" -> "rt_b_strbufp";
        "strbuf-push-byte!" -> "rt_b_strbuf_push_byte";
        "strbuf-push-str!" -> "rt_b_strbuf_push_str";
        "strbuf-push-slice!" -> "rt_b_strbuf_push_slice";
        "strbuf-push-i64!" -> "rt_b_strbuf_push_i64";
        "strbuf-push-backref!" -> "rt_b_strbuf_push_backref";
        "strbuf-push-u16!" -> "rt_b_strbuf_push_u16";
        "strbuf-push-u32!" -> "rt_b_strbuf_push_u32";
        "strbuf-push-u56!" -> "rt_b_strbuf_push_u56";
        "strbuf-push-u64!" -> "rt_b_strbuf_push_u64";
        "strbuf-push-f64!" -> "rt_b_strbuf_push_f64";
        "strbuf-push-f32!" -> "rt_b_strbuf_push_f32";
        "f64-vec-make" -> "rt_b_f64_vec_make";
        "vec-make" -> "rt_b_vec_make";
        "bytes-ascii-upcase" -> "rt_b_bytes_ascii_upcase";
        "bytes-ascii-downcase" -> "rt_b_bytes_ascii_downcase";
        "f64->bits" -> "rt_b_f64_to_bits";
        "bits->f64" -> "rt_b_bits_to_f64";
        "i64-popcnt" -> "rt_b_i64_popcnt";
        "i64-ctz" -> "rt_b_i64_ctz";
        "i64-clz" -> "rt_b_i64_clz";
        "strbuf-clear!" -> "rt_b_strbuf_clear";
        "vec-len" -> "rt_b_vec_len";
        "length" -> "rt_b_length";
        "vec-ref" -> "rt_b_vec_ref";
        "vec-set" -> "rt_b_vec_set";
        "vec-append" -> "rt_b_vecx_append";
        "vec-push" -> "rt_b_vecx_push";
        "vec-sub" -> "rt_b_vecx_sub";
        "vec-take" -> "rt_b_vecx_take";
        "vec-drop" -> "rt_b_vecx_drop";
        "vec-tail" -> "rt_b_vecx_tail";
        AlCase_2 when AlCase_2 =:= "string-eq-at"; AlCase_2 =:= "bytes-span-eq" -> "rt_b_string_eq_at";
        "string-join" -> "rt_b_string_join";
        "string-length" -> "rt_b_string_length";
        "string-find" -> "rt_b_string_find";
        "string-ref" -> "rt_b_string_ref";
        "char-code" -> "rt_b_char_code";
        AlCase_3 when AlCase_3 =:= "sub"; AlCase_3 =:= "substring" -> "rt_b_substring";
        "string-downcase" -> "rt_b_string_downcase";
        "string-to-number" -> "rt_b_string_to_number";
        "string-to-symbol" -> "rt_b_string_to_symbol";
        "sym" -> "rt_b_sym";
        "int" -> "rt_b_int";
        "f64" -> "rt_b_f64";
        "f64->int" -> "rt_b_f64_to_int";
        "f64->str" -> "rt_b_f64_to_str";
        "nth" -> "rt_b_nth";
        AlCase_4 when AlCase_4 =:= "char-code-at"; AlCase_4 =:= "byte" -> "rt_b_char_code_at";
        AlCase_5 when AlCase_5 =:= "cat"; AlCase_5 =:= "string-append" -> "rt_b_string_append";
        "make-map" -> "rt_b_make_map";
        "map-len" -> "rt_b_map_len";
        AlCase_6 when AlCase_6 =:= "get"; AlCase_6 =:= "map-get" -> "rt_b_map_get";
        AlCase_7 when AlCase_7 =:= "has"; AlCase_7 =:= "map-has" -> "rt_b_map_has";
        "map-put" -> "rt_b_map_put";
        "put" -> "rt_b_put";
        "len" -> "rt_b_len";
        "at" -> "rt_b_at";
        "elt" -> "rt_b_elt";
        "append" -> "rt_b_append";
        "assoc" -> "rt_b_assoc";
        "member" -> "rt_b_member";
        "map-keys" -> "rt_b_map_keys";
        AlCase_8 when AlCase_8 =:= "del"; AlCase_8 =:= "map-del" -> "rt_b_map_del";
        "map-from-pairs" -> "rt_b_map_from_pairs";
        "map-merge" -> "rt_b_map_merge";
        "map-fold" -> "rt_b_map_fold";
        "str" -> "rt_b_str";
        "format-sexp" -> "rt_b_format_sexp";
        "format-program" -> "rt_b_format_program";
        "parse-lisp" -> "rt_b_parse_lisp";
        "number-to-string" -> "rt_b_number_to_string";
        "symbol-to-string" -> "rt_b_symbol_to_string";
        "sha256" -> "rt_b_sha256";
        "hmac-sha256" -> "rt_b_hmac_sha256";
        "f64+" -> "rt_b_f64_add";
        "f64-" -> "rt_b_f64_sub";
        "f64*" -> "rt_b_f64_mul";
        "f64/" -> "rt_b_f64_div";
        "f64<" -> "rt_b_f64_lt";
        "f64>" -> "rt_b_f64_gt";
        "f64=" -> "rt_b_f64_eq";
        "f64sqrt" -> "rt_b_f64_sqrt";
        "f64-floor" -> "rt_b_f64_floor";
        "f64-ceil" -> "rt_b_f64_ceil";
        "f64-trunc" -> "rt_b_f64_trunc";
        "f64-fma" -> "rt_b_f64_fma";
        "f32-fma" -> "rt_b_f32_fma";
        "f16-bits->f32" -> "rt_b_f16_bits_to_f32";
        "f32->f16-bits" -> "rt_b_f32_to_f16_bits";
        "u64->i64" -> "rt_b_u64_to_i64";
        "u64+" -> "rt_b_u64_add";
        "u64-" -> "rt_b_u64_sub";
        "u64*" -> "rt_b_u64_mul";
        "u64=" -> "rt_b_u64_eq";
        "u64<" -> "rt_b_u64_lt";
        "u64<=" -> "rt_b_u64_le";
        "u64>" -> "rt_b_u64_gt";
        "u64>=" -> "rt_b_u64_ge";
        "reverse" -> "rt_b_reverse";
        _ -> nil
    end.

%% Dispatches `__xa_b_*` first-class builtin closures inside `call.clo`.
% !caps: !try
% -spec xaire_call_builtin_vals(string(), xaae_any_list(), xaae_state()) -> any().
xaire_call_builtin_vals(Bname, Vals, St) ->
    Dgen = xaire_st_dgen(St),
    Astk = xaire_st_astk(St),
    Mem = xaire_st_mem(St),
    RtAlias = xaire_builtin_rt_alias(Bname),
    case (not (RtAlias =:= nil orelse RtAlias =:= [])) of
        true -> xaire_call_rt(RtAlias, Vals, St);
        false ->
            case Bname of
                "map" -> case ((xaire_list_len(Vals) band 1) =:= 1) of
                    true -> xaire_trap("user", "map expects even number of key/value arguments\n");
                    false ->
                        xaire_ok_star_(
                            (r0(xaire_call_rt("rt_b_make_map", nil, St)))(),
                            xaire_map_new_loop(al_car(r0), Vals, St)
                        )
                end;
                "error" -> case (Vals =:= nil orelse Vals =:= []) of
                    true -> xaire_trap("user", "error");
                    false ->
                        xaire_ok_star_(
                            (parts(xaire_fmt_trap_vals(Vals, Dgen, Mem, nil)))(),
                            xaire_trap("user", xaire_join_sp(parts))
                        )
                end;
                "+" -> case (Vals =:= nil orelse Vals =:= []) of
                    true -> {values, true, [0]};
                    false -> case al_null(al_cdr(Vals)) of
                        true -> xaire_call_rt("rt_add2", [al_car(Vals), 0], St);
                        false -> xaire_fold_rt_binop("rt_add2", al_car(Vals), al_cdr(Vals), St)
                    end
                end;
                "-" -> case (Vals =:= nil orelse Vals =:= []) of
                    true -> xaire_trap("arity", "- expects at least 1 arg");
                    false -> case al_null(al_cdr(Vals)) of
                        true -> xaire_call_rt("rt_sub2", [0, al_car(Vals)], St);
                        false -> xaire_fold_rt_binop("rt_sub2", al_car(Vals), al_cdr(Vals), St)
                    end
                end;
                "*" -> case (Vals =:= nil orelse Vals =:= []) of
                    true -> {values, true, [1]};
                    false -> case al_null(al_cdr(Vals)) of
                        true -> xaire_call_rt("rt_mul2", [al_car(Vals), 1], St);
                        false -> xaire_fold_rt_binop("rt_mul2", al_car(Vals), al_cdr(Vals), St)
                    end
                end;
                "eq" -> xaire_req_arity(
                    2,
                    "eq",
                    Vals,
                    xaire_ok_star_(
                        (da(xaire_deref_mem(al_nth(0, Vals), Dgen, Mem)))(db(xaire_deref_mem(al_nth(1, Vals), Dgen, Mem))),
                        {values, true, [
                            case (al_truthy(xaire_tag_head_p(da, 'xaire-href')) andalso
                                al_truthy(xaire_tag_head_p(db, 'xaire-href'))) of
                                true -> case ((al_nth(1, da) == al_nth(1, db)) andalso (al_nth(2, da) == al_nth(2, db))) of
                                    true -> true;
                                    false -> nil
                                end;
                                false -> case (da =:= db) of
                                    true -> true;
                                    false -> nil
                                end
                            end
                        ]}
                    )
                );
                AlCase_1 when AlCase_1 =:= "car"; AlCase_1 =:= "cdr"; AlCase_1 =:= "caar"; AlCase_1 =:= "cadr"; AlCase_1 =:= "cdar"; AlCase_1 =:= "cddr" -> xaire_rt_accessor(("rt_b_" ++ Bname), Vals, Dgen, Mem);
                "list" -> {values, true, [xaire_wrap_arena(Vals, Astk)]};
                AlCase_2 when AlCase_2 =:= "not"; AlCase_2 =:= "null" -> xaire_req_arity(
                    1,
                    Bname,
                    Vals,
                    xaire_ok_star_(
                        (dv(xaire_deref_mem(al_nth(0, Vals), Dgen, Mem)))(),
                        {values, true, [
                            case (dv =:= nil orelse dv =:= []) of
                                true -> true;
                                false -> nil
                            end
                        ]}
                    )
                );
                AlCase_3 when AlCase_3 =:= "pairp"; AlCase_3 =:= "stringp"; AlCase_3 =:= "symbolp"; AlCase_3 =:= "vecp"; AlCase_3 =:= "mapp"; AlCase_3 =:= "f64p"; AlCase_3 =:= "slicep"; AlCase_3 =:= "functionp"; AlCase_3 =:= "pidp"; AlCase_3 =:= "futurep"; AlCase_3 =:= "fixnump" -> xaire_req_arity(
                    1,
                    Bname,
                    Vals,
                    begin
                        K = case Bname of
                            "functionp" -> "closure";
                            "stringp" -> "string";
                            "mapp" -> "map";
                            "fixnump" -> "fix";
                            _ -> al_sub(Bname, 0, al_wrap((al_len(Bname) - 1)))
                        end,
                        xaire_ok_star_(
                            (res(xaire_val_is_kind_p(al_nth(0, Vals), K, Dgen, Mem)))(),
                            {values, true, [
                                case al_truthy(res) of
                                    true -> true;
                                    false -> nil
                                end
                            ]}
                        )
                    end
                );
                AlCase_4 when AlCase_4 =:= "fx+"; AlCase_4 =:= "fx-"; AlCase_4 =:= "fx*"; AlCase_4 =:= "fx/"; AlCase_4 =:= "fxmod"; AlCase_4 =:= "fx<"; AlCase_4 =:= "fx>"; AlCase_4 =:= "fx<="; AlCase_4 =:= "fx>="; AlCase_4 =:= "fx="; AlCase_4 =:= "fxand"; AlCase_4 =:= "fxor"; AlCase_4 =:= "fxxor"; AlCase_4 =:= "fxshl"; AlCase_4 =:= "fxshr"; AlCase_4 =:= "fxmulhi" -> xaire_rt_fx(Bname, Vals, Dgen);
                _ -> Rname = xaire_packed_builtin_label(Bname, 0, nil),
                Pspec = xaire_packed_rt_spec(Rname),
                case (not (Pspec =:= nil orelse Pspec =:= [])) of
                    true -> xaire_call_packed_rt(Rname, Pspec, Vals, St);
                    false ->
                        Bspec = xaire_byte_op(Bname),
                        case (Bspec =:= nil orelse Bspec =:= []) of
                            true -> {values, unknown, nil};
                            false -> xaire_call_byte_op(Bspec, Vals, St)
                        end
                end
            end
    end.

%% AIR SSA identifiers are strings. Symbol keys keep the result-count
%% tables separate from every identifier the parser can introduce.
% -spec xaire_save_result_count(xaae_env_map(), atom(), string(), any()) -> xaae_env_map().
xaire_save_result_count(Env, Kind, Name, Count) ->
    case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
        true ->
            Rc0 = al_at(Env, 0),
            Rc = case (Rc0 =:= nil orelse Rc0 =:= []) of
                true -> #{};
                false -> Rc0
            end,
            Counts = al_map_get_or(Rc, Kind, #{}),
            vec_set(Env, 0, al_put(Rc, Kind, al_put(Counts, Name, Count)));
        false ->
            Counts_1 = al_map_get_or(Env, Kind, #{}),
            al_put(Env, Kind, al_put(Counts_1, Name, Count))
    end.

%% Looks up a recorded dynamic multi-value result count from slot 0 (`vec` env) or symbol key `kind` (`map` env).
% -spec xaire_read_result_count(xaae_env_map(), atom(), string()) -> any().
xaire_read_result_count(Env, Kind, Name) ->
    Counts = case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
        true ->
            Rc = al_at(Env, 0),
            case (Rc =:= nil orelse Rc =:= []) of
                true -> nil;
                false -> maps:get(Kind, Rc, nil)
            end;
        false -> maps:get(Kind, Env, nil)
    end,
    case (Counts =:= nil orelse Counts =:= []) of
        true -> nil;
        false -> maps:get(Name, Counts, nil)
    end.

%% Records the actual returned MV count for multi-destination calls so downstream `catch-result-count` attrs preserve arity.
% -spec xaire_save_call_result_count(xaae_any_list(), xaae_any_list(), xaae_env_map()) -> xaae_env_map().
xaire_save_call_result_count(Dsts, Rvals, Env) ->
    case ((Dsts =:= nil orelse Dsts =:= []) orelse al_null(al_cdr(Dsts))) of
        true -> Env;
        false -> xaire_save_result_count(Env, 'xaire-call-results', al_nth(0, al_car(Dsts)), xaire_list_len(Rvals))
    end.

%% Returns engine state with its Thread Context slot map replaced, preserving all other fields.
% local
% -spec xaire_st_with_tc(xaae_state(), xaae_mem_map()) -> xaae_state().
xaire_st_with_tc(St, Ntc) ->
    al_vec([
        al_at(St, 0),
        al_at(St, 1),
        al_at(St, 2),
        al_at(St, 3),
        al_at(St, 4),
        al_at(St, 5),
        al_at(St, 6),
        al_at(St, 7),
        al_at(St, 8),
        al_at(St, 9),
        al_at(St, 10),
        al_at(St, 11),
        Ntc,
        al_at(St, 13),
        al_at(St, 14),
        al_at(St, 15),
        al_at(St, 16),
        al_at(St, 17),
        al_at(St, 18),
        al_at(St, 19),
        al_at(St, 20),
        al_at(St, 21)
    ]).

%% Scans a block's instruction vector for `l.clo.self` so `call.clo` distinguishes capture-loading lambdas from legacy arg-prepended ones.
% -spec xaire_insts_has_clo_self_p(xaae_any_vec(), integer(), integer()) -> boolean().
xaire_insts_has_clo_self_p(Insts, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_nth(2, al_at(Insts, I)) =:= "l.clo.self") of
            true -> true;
            false -> xaire_insts_has_clo_self_p(Insts, al_wrap((I + 1)), N)
        end
    end.

%% Checks whether a parsed AIR function's entry block accesses its closure via `l.clo.self`.
% -spec xaire_fn_uses_clo_self_p(list()) -> boolean().
xaire_fn_uses_clo_self_p(Fn) ->
    Eblk = al_at(Fn, 8),
    case (Eblk =:= nil orelse Eblk =:= []) of
        true -> nil;
        false ->
            Insts = al_at(Eblk, 3),
            xaire_insts_has_clo_self_p(Insts, 0, al_len(Insts))
    end.

%% Extracts the string error payload from a `(trap kind msg)` tuple for `xa-try`'s `#(err msg)` result.
% -spec xaire_trap_err_msg(xaae_any_list()) -> string().
xaire_trap_err_msg(TrapRes) ->
    M = al_nth(2, TrapRes),
    case is_list(M) of
        true -> M;
        false -> xaire_format_val(M)
    end.

%% Walks the call stack to locate the nearest enclosing `'try-frame` and its outer remainder.
% -spec xaire_find_try_frame(xaae_any_list()) -> any().
xaire_find_try_frame(Cstk) ->
    case (Cstk =:= nil orelse Cstk =:= []) of
        true -> {values, nil, nil};
        false -> case (al_car(al_car(Cstk)) =:= 'try-frame') of
            true -> {values, al_car(Cstk), al_cdr(Cstk)};
            false -> xaire_find_try_frame(al_cdr(Cstk))
        end
    end.

%% Restores saved caller state from a `'try-frame` while preserving live heap, TC, fuel, and cycle updates.
% -spec xaire_restore_try_st(xaae_any_list(), xaae_any_list(), xaae_arena_stack(), xaae_gen_set(), xaae_state()) -> xaae_state().
xaire_restore_try_st(Tf, OuterCstk, Nastk, Ndgen, St) ->
    al_vec([
        al_nth(1, Tf),
        al_nth(2, Tf),
        al_nth(3, Tf),
        al_nth(4, Tf),
        OuterCstk,
        al_nth(10, Tf),
        Nastk,
        xaire_st_ngen(St),
        Ndgen,
        xaire_st_agen(St),
        xaire_st_mem(St),
        xaire_st_hp(St),
        xaire_st_tc(St),
        xaire_st_fuel(St),
        xaire_st_cyc(St),
        xaire_st_data(St),
        xaire_st_fmap(St),
        xaire_st_chkf(St),
        xaire_st_nfid(St),
        al_nth(5, Tf),
        xaire_st_asize(St),
        al_nth(6, Tf)
    ]).

%% Unwinds arenas to a specific `'try-frame`'s saved depth and delivers `#(err msg)` to its continuation.
% !caps: (!io !try)
% -spec xaire_unwind_trap_frame(xaae_any_list(), xaae_any_list(), xaae_any_list(), xaae_state()) -> any().
xaire_unwind_trap_frame(TrapRes, Tf, OuterCstk, St) ->
    Ua = xaire_unwind_arenas_to(xaire_st_astk(St), al_nth(11, Tf), xaire_st_dgen(St)),
    Nastk = al_car(Ua),
    Ndgen = al_cdr(Ua),
    StOut = xaire_restore_try_st(Tf, OuterCstk, Nastk, Ndgen, St),
    ErrVec = xaire_wrap_arena(al_vec([err, xaire_trap_err_msg(TrapRes)]), Nastk),
    xaire_return_rvals([ErrVec], al_nth(7, Tf), al_nth(9, Tf), StOut).

%% Catches non-fuel `'trap` outcomes into the nearest enclosing `'try-frame`; passes through `'done`, `'fact-fail`, `"fuel"`, and uncaught traps.
% !caps: (!io !try)
% -spec xaire_unwind_trap(xaae_any_list(), xaae_state()) -> any().
xaire_unwind_trap(Res, St) ->
    case ((is_list(Res) andalso Res =/= []) andalso
        (al_car(Res) =:= trap) andalso
        (not (al_nth(1, Res) =:= "fuel"))) of
        true ->
            {values, Tf, OuterCstk} = xaire_find_try_frame(xaire_st_cstk(St)),
            case (Tf =:= nil orelse Tf =:= []) of
                true -> {values, nil, Res};
                false -> xaire_unwind_trap_frame(Res, Tf, OuterCstk, St)
            end;
        false -> {values, nil, Res}
    end.

%% Delivers runtime/builtin return values to the current call's destinations, or directly
%% to the caller frame (popping stale catches and unwinding `'try-frame` boundaries) on tail calls.
% !caps: (!io !try)
% -spec xaire_return_rvals(xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_return_rvals(Rvals, Dsts, IsTail, St) ->
    Fn = xaire_st_fn(St),
    Blk = xaire_st_blk(St),
    Pc = xaire_st_pc(St),
    Env = xaire_st_env(St),
    Dgen = xaire_st_dgen(St),
    Mem = xaire_st_mem(St),
    Chkf = xaire_st_chkf(St),
    case (not al_truthy(IsTail)) of
        true ->
            Ins = al_at(al_at(Blk, 3), Pc),
            Facts = al_nth(4, Ins),
            {values, Ok2, Nenv} = xaire_bind_dsts_loop(
                Dsts,
                xaire_fit_mv_vals(Rvals, xaire_list_len(Dsts), nil),
                xaire_save_call_result_count(Dsts, Rvals, Env),
                Facts,
                Chkf,
                Dgen,
                Mem,
                al_at(Fn, 1)
            ),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true -> xaire_unwind_trap(Nenv, St);
                false -> {values, true, xaire_st_with_pc(St, Fn, Blk, al_wrap((Pc + 1)), Nenv)}
            end;
        false ->
            Cstk = xaire_st_cstk(St),
            case (Cstk =:= nil orelse Cstk =:= []) of
                true -> {values, nil, al_cons(done, xaire_reify_mem_list(Rvals, Mem, Dgen, nil))};
                false ->
                    Fr = al_car(Cstk),
                    Rgs = al_nth(8, Fr),
                    {values, Okrg, Rvals1} = xaire_apply_frame_rgs(Rgs, Rvals, Dgen, Mem),
                    case (al_car(Fr) =:= 'try-frame') of
                        true -> case (Okrg =:= nil orelse Okrg =:= []) of
                            true -> xaire_unwind_trap_frame(Rvals1, Fr, al_cdr(Cstk), St);
                            false ->
                                Ua = xaire_unwind_arenas_to(xaire_st_astk(St), al_nth(11, Fr), Dgen),
                                Nastk = al_car(Ua),
                                Ndgen = al_cdr(Ua),
                                StOut = xaire_restore_try_st(Fr, al_cdr(Cstk), Nastk, Ndgen, St),
                                V0 = case (is_list(Rvals1) andalso Rvals1 =/= []) of
                                    true -> al_car(Rvals1);
                                    false -> nil
                                end,
                                OkVec = xaire_wrap_arena(al_vec([ok, V0]), Nastk),
                                xaire_return_rvals([OkVec], al_nth(7, Fr), al_nth(9, Fr), StOut)
                        end;
                        false -> case (al_car(Fr) =:= 'fold-frame') of
                            true -> case (Okrg =:= nil orelse Okrg =:= []) of
                                true -> xaire_unwind_trap(Rvals1, St);
                                false ->
                                    Ua_1 = xaire_unwind_arenas_to(xaire_st_astk(St), al_nth(11, Fr), Dgen),
                                    StOut_1 = xaire_restore_try_st(Fr, al_cdr(Cstk), al_car(Ua_1), al_cdr(Ua_1), St),
                                    AccV = case (is_list(Rvals1) andalso Rvals1 =/= []) of
                                        true -> al_car(Rvals1);
                                        false -> nil
                                    end,
                                    RemEs = al_nth(13, Fr),
                                    case (RemEs =:= nil orelse RemEs =:= []) of
                                        true -> xaire_return_rvals([AccV], al_nth(7, Fr), al_nth(9, Fr), StOut_1);
                                        false -> xaire_step_map_fold(al_nth(12, Fr), AccV, RemEs, al_nth(7, Fr), al_nth(9, Fr), StOut_1)
                                    end
                            end;
                            false -> case (Okrg =:= nil orelse Okrg =:= []) of
                                true -> xaire_unwind_trap(Rvals1, St);
                                false -> case (al_car(Fr) =:= 'root-rg') of
                                    true -> {values, nil, al_cons(done, xaire_reify_mem_list(Rvals1, Mem, Dgen, nil))};
                                    false -> Rfn = al_nth(0, Fr),
                                    Rblk = al_nth(1, Fr),
                                    Rpc = al_nth(2, Fr),
                                    Renv = al_nth(3, Fr),
                                    Rdsts = al_nth(4, Fr),
                                    Rfid = al_nth(5, Fr),
                                    Rclo = al_nth(6, Fr),
                                    Nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(St), Rfid),
                                    Rins = al_at(al_at(Rblk, 3), al_wrap((Rpc - 1))),
                                    Rfacts = al_nth(4, Rins),
                                    {values, Ok2_1, Nenv_1} = case (Rdsts =:= nil orelse Rdsts =:= []) of
                                        true -> {values, true, Renv};
                                        false ->
                                            xaire_bind_dsts_loop(
                                                Rdsts,
                                                case al_truthy(al_nth(7, Fr)) of
                                                    true -> xaire_fit_mv_vals(Rvals1, xaire_list_len(Rdsts), nil);
                                                    false -> Rvals1
                                                end,
                                                xaire_save_call_result_count(Rdsts, Rvals1, Renv),
                                                Rfacts,
                                                Chkf,
                                                Dgen,
                                                Mem,
                                                al_at(Rfn, 1)
                                            )
                                    end,
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> xaire_unwind_trap(Nenv_1, St);
                                        false ->
                                            {values, true, al_vec([
    Rfn,
    Rblk,
    Rpc,
    Nenv_1,
    al_cdr(Cstk),
    Nkstk,
    xaire_st_astk(St),
    xaire_st_ngen(St),
    Dgen,
    xaire_st_agen(St),
    Mem,
    xaire_st_hp(St),
    xaire_st_tc(St),
    (xaire_st_fuel(St) - 1),
    (xaire_st_cyc(St) + 1),
    xaire_st_data(St),
    xaire_st_fmap(St),
    Chkf,
    al_at(St, 18),
    Rfid,
    xaire_st_asize(St),
    Rclo
])}
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Updates a raw-f64-struct (hk=120) or raw-i64-struct (hk=152) heap href per rt_vec_set_raw: preserves raw storage
%% in a fresh virtual-heap copy for representable field writes (idx > 0), or materializes a boxed vector otherwise.
% -spec xaire_raw_struct_set(any(), integer(), any(), any(), string(), xaae_state()) -> any().
xaire_raw_struct_set(Addr, Hk, IdxV, RepV, Opname, St) ->
    Mem = xaire_st_mem(St),
    Dgen = xaire_st_dgen(St),
    Astk = xaire_st_astk(St),
    Totb = xaire_href_totb(Addr, Mem),
    Nfields = al_div((Totb - 8), 8),
    case (Totb < 16) of
        true -> {values, nil, [trap, "type", (Opname ++ " expects vec or struct")], St};
        false ->
            {values, Oki, Idx} = xaire_resolve_idx(IdxV, Nfields, Opname),
            case (Oki =:= nil orelse Oki =:= []) of
                true -> {values, nil, Idx, St};
                false ->
                    {values, Okv, Drep} = xaire_deref_mem(RepV, Dgen, Mem),
                    case (Okv =:= nil orelse Okv =:= []) of
                        true -> {values, nil, Drep, St};
                        false ->
                            IsF64 = (Hk == 120),
                            RawOk = case (Idx > 0) of
                                true ->
                                    case al_truthy(IsF64) of
                                        true -> is_float(Drep);
                                        false ->
                                            (is_number(Drep) andalso
                                                (not is_float(Drep)) andalso
                                                (Drep >= xaire_i64_min()) andalso
                                                (Drep =< xaire_i64_max()))
                                    end;
                                false -> nil
                            end,
                            case al_truthy(RawOk) of
                                true ->
                                    Base = xaire_st_hp(St),
                                    Nhp = (Base + Totb),
                                    M1 = xaire_memcpy_words_loop(Mem, Base, Addr, 0, Totb),
                                    M2 = xaire_mem_store(
                                        M1,
                                        ((Base + 8) + (Idx * 8)),
                                        case al_truthy(IsF64) of
                                            true -> "f64";
                                            false -> "i64"
                                        end,
                                        case al_truthy(IsF64) of
                                            true -> xaire_mk_f64(Drep);
                                            false -> xaire_mk_i64(Drep)
                                        end
                                    ),
                                    Agen0 = xaire_st_agen(St),
                                    Agen1 = case (Astk =:= nil orelse Astk =:= []) of
                                        true -> Agen0;
                                        false -> xaire_record_alloc_gen(Agen0, Base, 0, Totb, al_car(al_car(Astk)))
                                    end,
                                    Asize1 = al_put(xaire_st_asize(St), Base, Totb),
                                    St1 = xaire_st_with_mem(St, xaire_st_pc(St), xaire_st_env(St), Agen1, M2, Nhp, xaire_st_tc(St), 0, Asize1),
                                    {values, true, xaire_mk_href(Base, 5), St1};
                                false ->
                                    TagV = xaire_mem_load(Mem, (Addr + 8), "val"),
                                    Fs = al_cons(TagV, xaire_href_raw_struct_fields(Mem, Addr, 16, Totb, IsF64, nil)),
                                    Nv = xaire_list_to_vec(xaire_list_set(Fs, Idx, RepV)),
                                    {values, true, xaire_wrap_arena(Nv, Astk), St}
                            end
                    end
            end
    end.

%% Executes rt_b_vec_set / rt_fbip_vec_set / rt_b_put with virtual-heap state updates for raw-struct hrefs,
%% delegating all other receivers to xaire-call-rt.
% !caps: (!io !try)
% -spec xaire_exec_vec_set_or_put(string(), xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_vec_set_or_put(Rname, Vals, Dsts, IsTail, St) ->
    case (xaire_list_len(Vals) == 3) of
        true ->
            {values, Okd, Dv} = xaire_deref_live_href(al_nth(0, Vals), xaire_st_dgen(St), xaire_st_agen(St)),
            case (Okd =:= nil orelse Okd =:= []) of
                true -> {values, nil, Dv};
                false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso
                    (al_nth(2, Dv) == 5) andalso
                    (not al_null(xaire_st_mem(St)))) of
                    true -> Addr = al_nth(1, Dv),
                    Hk = xaire_href_hdr_kind(Addr, xaire_st_mem(St)),
                    case ((Hk =:= 120) orelse (Hk =:= 152)) of
                        true ->
                            {values, Oks, Res, St1} = xaire_raw_struct_set(Addr, Hk, al_nth(1, Vals), al_nth(2, Vals), Rname, St),
                            case (Oks =:= nil orelse Oks =:= []) of
                                true -> {values, nil, Res};
                                false -> xaire_return_rvals([Res], Dsts, IsTail, St1)
                            end;
                        false ->
                            {values, Okr, Rvals} = xaire_call_rt(Rname, Vals, St),
                            case (Okr =:= nil orelse Okr =:= []) of
                                true -> {values, nil, Rvals};
                                false -> xaire_return_rvals(Rvals, Dsts, IsTail, St)
                            end
                    end;
                    false -> {values, Okr_1, Rvals_1} = xaire_call_rt(Rname, Vals, St),
                    case (Okr_1 =:= nil orelse Okr_1 =:= []) of
                        true -> {values, nil, Rvals_1};
                        false -> xaire_return_rvals(Rvals_1, Dsts, IsTail, St)
                    end
                end
            end;
        false ->
            {values, Okr_2, Rvals_2} = xaire_call_rt(Rname, Vals, St),
            case (Okr_2 =:= nil orelse Okr_2 =:= []) of
                true -> {values, nil, Rvals_2};
                false -> xaire_return_rvals(Rvals_2, Dsts, IsTail, St)
            end
    end.

%% Executes `rt_b_write_stdout` / `__xa_b_write-stdout`, emitting raw bytes to stdout (or capturing into TC slot -3 in self-tests) and returning `t`.
% !caps: (!io !try)
% -spec xaire_exec_write_stdout(xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_write_stdout(Vals, Dsts, IsTail, St) ->
    case (not (xaire_list_len(Vals) == 1)) of
        true -> {values, nil, [trap, "arity", "rt_b_write_stdout expects 1 arg"]};
        false ->
            {values, Okd, Dv} = xaire_deref(al_nth(0, Vals), xaire_st_dgen(St)),
            case (Okd =:= nil orelse Okd =:= []) of
                true -> {values, nil, Dv};
                false -> case (not is_list(Dv)) of
                    true -> {values, nil, [trap, "type", "rt_b_write_stdout expects string"]};
                    false -> Tc = xaire_st_tc(St),
                    Cap = maps:get(-3, Tc, nil),
                    St1 = case ((is_list(Cap) andalso Cap =/= []) andalso (al_car(Cap) =:= capture)) of
                        true -> xaire_st_with_tc(St, al_put(Tc, -3, [capture | al_cons(Dv, al_cdr(Cap))]));
                        false ->
                            write_stdout(Dv),
                            St
                    end,
                    {values, Okr, Res} = xaire_return_rvals([true], Dsts, IsTail, St1),
                    case (not (Okr =:= nil orelse Okr =:= [])) of
                        true -> {values, true, Res};
                        false -> {values, nil, ['xaire-halt', Res, xaire_st_tc(St1)]}
                    end
                end
            end
    end.

%% Executes `rt_b_xa_try` / `__xa_b_xa-try`: validates closure before installing a `'try-frame` catch barrier and invokes the 0-arg thunk.
% !caps: (!io !try)
% -spec xaire_exec_xa_try(xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_xa_try(Vals, Dsts, IsTail, St) ->
    case (not (xaire_list_len(Vals) == 1)) of
        true -> {values, nil, [trap, "arity", "rt_b_xa_try expects 1 arg"]};
        false ->
            CloV = al_nth(0, Vals),
            {values, Ok, Dc} = xaire_deref(CloV, xaire_st_dgen(St)),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dc};
                false -> case (not al_truthy(xaire_tag_head_p(Dc, 'xaire-clo'))) of
                    true -> {values, nil, [trap, "type", "xa-try expects a 0-arg function"]};
                    false -> Nfid = xaire_st_nfid(St),
                    TryFid = Nfid,
                    Astk = xaire_st_astk(St),
                    Tf = [
                        'try-frame',
                        xaire_st_fn(St),
                        xaire_st_blk(St),
                        xaire_st_pc(St),
                        xaire_st_env(St),
                        xaire_st_cfid(St),
                        xaire_st_cur_clo(St),
                        Dsts,
                        nil,
                        IsTail,
                        xaire_st_kstk(St),
                        xaire_list_len(Astk)
                    ],
                    StTry = al_vec([
                        xaire_st_fn(St),
                        xaire_st_blk(St),
                        xaire_st_pc(St),
                        xaire_st_env(St),
                        al_cons(Tf, xaire_st_cstk(St)),
                        nil,
                        Astk,
                        xaire_st_ngen(St),
                        xaire_st_dgen(St),
                        xaire_st_agen(St),
                        xaire_st_mem(St),
                        xaire_st_hp(St),
                        xaire_st_tc(St),
                        xaire_st_fuel(St),
                        xaire_st_cyc(St),
                        xaire_st_data(St),
                        xaire_st_fmap(St),
                        xaire_st_chkf(St),
                        (Nfid + 1),
                        TryFid,
                        xaire_st_asize(St),
                        xaire_st_cur_clo(St)
                    ]),
                    {values, Okc, Res} = xaire_exec_clo_call(CloV, nil, nil, true, StTry),
                    case (not (Okc =:= nil orelse Okc =:= [])) of
                        true -> {values, true, Res};
                        false -> xaire_unwind_trap(Res, StTry)
                    end
                end
            end
    end.

%% Unboxes `(orig-key . val)` entry pairs from a host map for `rt_b_map_fold`.
% local
% -spec xaire_map_fold_orig_pairs(xaae_pair_list(any(), any()), xaae_pair_list(any(), any())) -> xaae_pair_list(any(), any()).
xaire_map_fold_orig_pairs(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Es),
            xaire_map_fold_orig_pairs(
                al_cdr(Es),
                al_cons(al_cons(xaire_mkv_key(al_car(E), al_cdr(E)), xaire_mkv_val(al_cdr(E))), Acc)
            )
    end.

%% Pushes a `'fold-frame` continuation for remaining entries and invokes `(fn acc k v)` on the head entry.
% local
% !caps: (!io !try)
% -spec xaire_step_map_fold(any(), any(), xaae_pair_list(any(), any()), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_step_map_fold(CloV, AccV, Entries, Dsts, IsTail, St) ->
    E = al_car(Entries),
    Nfid = xaire_st_nfid(St),
    Astk = xaire_st_astk(St),
    Ff = [
        'fold-frame',
        xaire_st_fn(St),
        xaire_st_blk(St),
        xaire_st_pc(St),
        xaire_st_env(St),
        xaire_st_cfid(St),
        xaire_st_cur_clo(St),
        Dsts,
        nil,
        IsTail,
        xaire_st_kstk(St),
        xaire_list_len(Astk),
        CloV,
        al_cdr(Entries)
    ],
    StFold = al_vec([
        xaire_st_fn(St),
        xaire_st_blk(St),
        xaire_st_pc(St),
        xaire_st_env(St),
        al_cons(Ff, xaire_st_cstk(St)),
        xaire_st_kstk(St),
        Astk,
        xaire_st_ngen(St),
        xaire_st_dgen(St),
        xaire_st_agen(St),
        xaire_st_mem(St),
        xaire_st_hp(St),
        xaire_st_tc(St),
        xaire_st_fuel(St),
        xaire_st_cyc(St),
        xaire_st_data(St),
        xaire_st_fmap(St),
        xaire_st_chkf(St),
        (Nfid + 1),
        Nfid,
        xaire_st_asize(St),
        xaire_st_cur_clo(St)
    ]),
    xaire_exec_clo_call(CloV, [AccV, al_car(E), al_cdr(E)], nil, true, StFold).

%% Executes `rt_b_map_fold` / `__xa_b_map-fold`: validates closure and map before folding entries via `'fold-frame`.
% !caps: (!io !try)
% -spec xaire_exec_map_fold(xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_map_fold(Vals, Dsts, IsTail, St) ->
    case (not (xaire_list_len(Vals) == 3)) of
        true -> {values, nil, [trap, "arity", "rt_b_map_fold expects 3 args"]};
        false ->
            CloV = al_nth(0, Vals),
            InitV = al_nth(1, Vals),
            MapV = al_nth(2, Vals),
            {values, Okc, Dc} = xaire_deref(CloV, xaire_st_dgen(St)),
            case (Okc =:= nil orelse Okc =:= []) of
                true -> {values, nil, Dc};
                false -> case (not al_truthy(xaire_tag_head_p(Dc, 'xaire-clo'))) of
                    true -> {values, nil, [trap, "type", "Expected function"]};
                    false -> {values, Okm, Dm} = xaire_deref_mem(MapV, xaire_st_dgen(St), xaire_st_mem(St)),
                    case (Okm =:= nil orelse Okm =:= []) of
                        true -> {values, nil, Dm};
                        false -> case (not is_map(Dm)) of
                            true -> {values, nil, [trap, "type", "Expected map\n"]};
                            false -> Entries = xaire_map_fold_orig_pairs(xaire_map_entries(Dm), nil),
                            case (Entries =:= nil orelse Entries =:= []) of
                                true -> xaire_return_rvals([InitV], Dsts, IsTail, St);
                                false -> xaire_step_map_fold(CloV, InitV, Entries, Dsts, IsTail, St)
                            end
                        end
                    end
                end
            end
    end.

%% Evaluates `rt_b_force` by invoking the future's wrapped closure thunk in either tail or non-tail position.
% !caps: (!io !try)
% -spec xaire_exec_force(xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_force(Vals, Dsts, IsTail, St) ->
    case (not (xaire_list_len(Vals) == 1)) of
        true -> {values, nil, [trap, "arity", "rt_b_force expects 1 arg"]};
        false ->
            {values, Okd, Dv} = xaire_deref(al_nth(0, Vals), xaire_st_dgen(St)),
            case (Okd =:= nil orelse Okd =:= []) of
                true -> {values, nil, Dv};
                false -> case (not al_truthy(xaire_tag_head_p(Dv, 'xaire-fut'))) of
                    true -> {values, nil, [trap, "type", ("rt_b_force: expected future, got " ++ xaire_format_val(al_nth(0, Vals)))]};
                    false -> Cstk0 = xaire_st_cstk(St),
                    Fid0 = case al_truthy(IsTail) of
                        true -> xaire_st_cfid(St);
                        false -> xaire_st_nfid(St)
                    end,
                    {values, Okc, Nst} = xaire_exec_clo_call(al_nth(1, Dv), nil, Dsts, IsTail, St),
                    case (Okc =:= nil orelse Okc =:= []) of
                        true -> {values, Okc, Nst};
                        false -> case al_truthy(IsTail) of
                            true -> {values, true, xaire_push_task_rec(
    Nst,
    case (is_list(Cstk0) andalso Cstk0 =/= []) of
        true -> al_car(Cstk0);
        false -> nil
    end,
    Fid0
)};
                            false -> case (al_pairp(xaire_st_cstk(Nst)) andalso
                                (not (xaire_st_cstk(Nst) =:= Cstk0)) andalso
                                (al_cdr(xaire_st_cstk(Nst)) =:= Cstk0)) of
                                true -> {values, true, xaire_push_task_rec(Nst, al_car(xaire_st_cstk(Nst)), Fid0)};
                                false -> {values, true, Nst}
                            end
                        end
                    end
                end
            end
    end.

%% True when frame record fr is still on the call stack (compared by identity), i.e. the task returning through it
%% has not returned or unwound yet; a nil record (a tail-forced task of the entry frame) stays live.
% -spec xaire_frame_live_p(any(), xaae_any_list()) -> boolean().
xaire_frame_live_p(Fr, Cstk) ->
    case (Fr =:= nil orelse Fr =:= []) of
        true -> true;
        false -> case (Cstk =:= nil orelse Cstk =:= []) of
            true -> nil;
            false -> case (al_car(Cstk) =:= Fr) of
                true -> true;
                false -> xaire_frame_live_p(Fr, al_cdr(Cstk))
            end
        end
    end.

%% Drops task records (innermost first) whose task already returned or unwound.
% -spec xaire_live_task_recs(xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_live_task_recs(Recs, Cstk) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> case al_truthy(xaire_frame_live_p(al_car(al_car(Recs)), Cstk)) of
            true -> Recs;
            false -> xaire_live_task_recs(al_cdr(Recs), Cstk)
        end
    end.

%% Records a forced future body as a task in TC slot -4: (return-frame . first-frame-id), so arenas it opens get the
%% compiled runtime's fresh per-task with-arena budget (xaire-task-arena-depth).
% -spec xaire_push_task_rec(xaae_state(), any(), integer()) -> xaae_state().
xaire_push_task_rec(St, Fr, Fid) ->
    Tc = xaire_st_tc(St),
    Live = xaire_live_task_recs(al_map_get_or(Tc, -4, nil), xaire_st_cstk(St)),
    xaire_st_with_tc(St, al_put(Tc, -4, al_cons(al_cons(Fr, Fid), Live))).

%% Counts arena entries opened by frames with id >= fid (the frames of the innermost live task).
% -spec xaire_count_arenas_from(xaae_arena_stack(), integer(), integer()) -> integer().
xaire_count_arenas_from(Astk, Fid, Acc) ->
    case (Astk =:= nil orelse Astk =:= []) of
        true -> Acc;
        false -> case (al_cdr(al_car(Astk)) >= Fid) of
            true -> xaire_count_arenas_from(al_cdr(Astk), Fid, al_wrap((Acc + 1)));
            false -> xaire_count_arenas_from(al_cdr(Astk), Fid, Acc)
        end
    end.

%% Depth that counts toward the 64-level with-arena limit: all open arenas, or inside a forced future body only the
%% ones opened since that task began (the compiled runtime gives every task a fresh budget).
% -spec xaire_task_arena_depth(xaae_arena_stack(), xaae_any_list(), xaae_mem_map()) -> integer().
xaire_task_arena_depth(Astk, Cstk, Tc) ->
    N = xaire_list_len(Astk),
    case (N < 64) of
        true -> N;
        false ->
            Recs = xaire_live_task_recs(al_map_get_or(Tc, -4, nil), Cstk),
            case (Recs =:= nil orelse Recs =:= []) of
                true -> N;
                false -> xaire_count_arenas_from(Astk, al_cdr(al_car(Recs)), 0)
            end
    end.

%% Dispatches closure calls to AIR module functions (matching explicit, captured, or self-passing
%% arity) or to `__xa_b_*` builtin routines.
% !caps: (!io !try)
% -spec xaire_exec_clo_call(any(), xaae_any_list(), xaae_any_list(), boolean(), xaae_state()) -> any().
xaire_exec_clo_call(CloV, CallArgs, Dsts, IsTail, St) ->
    {values, Ok, Dc} = xaire_deref(CloV, xaire_st_dgen(St)),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dc};
        false -> case (not al_truthy(xaire_tag_head_p(Dc, 'xaire-clo'))) of
            true -> {values, nil, [trap, "type", ("call.clo: expected closure, got " ++ xaire_format_val(CloV))]};
            false -> Cname = al_nth(1, Dc),
            Caps = al_nth(2, Dc),
            IsBclo = (al_pairp(al_cdr(al_cdr(al_cdr(Dc)))) andalso (al_nth(3, Dc) =:= builtin)),
            Callee = case al_truthy(IsBclo) of
                true -> nil;
                false -> maps:get(Cname, xaire_st_fmap(St), nil)
            end,
            case (not (Callee =:= nil orelse Callee =:= [])) of
                true ->
                    {values, Callee1, Fmap1} = xaire_ensure_fn(Callee, xaire_st_fmap(St)),
                    St1 = case (Fmap1 =:= xaire_st_fmap(St)) of
                        true -> St;
                        false -> al_put(St, 16, Fmap1)
                    end,
                    Nparams = xaire_list_len(al_at(Callee1, 2)),
                    Ncaps = xaire_list_len(Caps),
                    Nargs = xaire_list_len(CallArgs),
                    case (Nparams == Nargs) of
                        true -> xaire_exec_call_clo(Callee1, CallArgs, CloV, Dsts, IsTail, St1);
                        false -> case ((Ncaps > 0) andalso
                            (not al_truthy(xaire_fn_uses_clo_self_p(Callee1))) andalso
                            (Nparams == (Ncaps + Nargs))) of
                            true -> xaire_exec_call_clo(Callee1, xaire_append(Caps, CallArgs), CloV, Dsts, IsTail, St1);
                            false -> case ((Ncaps > 0) andalso
                                (not al_truthy(xaire_fn_uses_clo_self_p(Callee1))) andalso
                                (Nparams == (1 + Nargs))) of
                                true -> xaire_exec_call_clo(Callee1, al_cons(Dc, CallArgs), CloV, Dsts, IsTail, St1);
                                false -> {values, nil, [trap, "arity", ("call.clo arity mismatch to " ++ Cname)]}
                            end
                        end
                    end;
                false ->
                    Bargs = xaire_append(Caps, CallArgs),
                    case (Cname =:= "write-stdout") of
                        true -> xaire_exec_write_stdout(Bargs, Dsts, IsTail, St);
                        false -> case (Cname =:= "xa-try") of
                            true -> xaire_exec_xa_try(Bargs, Dsts, IsTail, St);
                            false -> case (Cname =:= "map-fold") of
                                true -> xaire_exec_map_fold(Bargs, Dsts, IsTail, St);
                                false -> case (Cname =:= "force") of
                                    true -> xaire_exec_force(Bargs, Dsts, IsTail, St);
                                    false -> case (Cname =:= "vec-set") of
                                        true -> xaire_exec_vec_set_or_put("rt_b_vec_set", Bargs, Dsts, IsTail, St);
                                        false -> case (Cname =:= "put") of
                                            true -> xaire_exec_vec_set_or_put("rt_b_put", Bargs, Dsts, IsTail, St);
                                            false -> case (Cname =:= "funcall") of
                                                true -> case (Bargs =:= nil orelse Bargs =:= []) of
                                                    true -> {values, nil, [trap, "arity", "rt_b_funcall expects closure"]};
                                                    false -> xaire_exec_clo_call(al_car(Bargs), al_cdr(Bargs), Dsts, IsTail, St)
                                                end;
                                                false -> case (Cname =:= "apply") of
                                                    true -> case ((Bargs =:= nil orelse Bargs =:= []) orelse al_null(al_cdr(Bargs))) of
                                                        true -> {values, nil, [trap, "arity", "rt_b_apply expects closure and args"]};
                                                        false ->
                                                            {values, Oka, Args} = xaire_flatten_apply_args(al_cdr(Bargs), xaire_st_dgen(St), xaire_st_mem(St), nil),
                                                            case al_truthy(Oka) of
                                                                true -> xaire_exec_clo_call(al_car(Bargs), Args, Dsts, IsTail, St);
                                                                false -> {values, nil, Args}
                                                            end
                                                    end;
                                                    false -> {values, Okb, Rvals} = xaire_call_builtin_vals(Cname, Bargs, St),
                                                    case (Okb =:= unknown) of
                                                        true -> {values, nil, [trap, "user", ("call.clo: unknown closure target " ++ Cname)]};
                                                        false -> case (Okb =:= nil orelse Okb =:= []) of
                                                            true -> {values, nil, Rvals};
                                                            false -> xaire_return_rvals(Rvals, Dsts, IsTail, St)
                                                        end
                                                    end
                                                end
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

%% Dereferences and flattens the trailing proper-list argument of `rt_b_apply` into individual call arguments.
% -spec xaire_flatten_apply_tail(any(), xaae_gen_set(), xaae_mem_map(), xaae_any_list()) -> any().
xaire_flatten_apply_tail(Xs, Dgen, Mem, Acc) ->
    {values, Ok, Dv} = xaire_deref_mem(Xs, Dgen, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (Dv =:= nil orelse Dv =:= []) of
            true -> {values, true, lists:reverse(Acc)};
            false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv))) andalso
                (not al_truthy(xaire_special_val_p(Dv)))) of
                true -> {values, Ok1, El} = xaire_deref(al_car(Dv), Dgen),
                case (Ok1 =:= nil orelse Ok1 =:= []) of
                    true -> {values, nil, El};
                    false -> xaire_flatten_apply_tail(al_cdr(Dv), Dgen, Mem, al_cons(El, Acc))
                end;
                false -> {values, nil, [trap, "type", "rt_b_apply expects proper list"]}
            end
        end
    end.

%% Collects leading positional arguments and appends the flattened final list argument for `rt_b_apply`.
% -spec xaire_flatten_apply_args(xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_any_list()) -> any().
xaire_flatten_apply_args(Args, Dgen, Mem, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> {values, nil, [trap, "arity", "rt_b_apply expects closure and list"]};
        false -> case al_null(al_cdr(Args)) of
            true -> xaire_flatten_apply_tail(al_car(Args), Dgen, Mem, Acc);
            false -> xaire_flatten_apply_args(al_cdr(Args), Dgen, Mem, al_cons(al_car(Args), Acc))
        end
    end.

%% Binds the instruction operands and interpreter state fields shared by the `xaire-exec-*`
%% opcode-group handlers (expects `inst` and `st` in scope).
% @macro
xaire_with_inst_ctx(Body) ->
    (['let*'] ++ [[[dsts, [nth, 1, inst]], [op, [nth, 2, inst]], [args, [nth, 3, inst]], [facts, [nth, 4, inst]], [fn, ['xaire-st-fn', st]], [blk, ['xaire-st-blk', st]], [pc, ['xaire-st-pc', st]], [env, ['xaire-st-env', st]], [vt, [at, fn, 6]], [astk, ['xaire-st-astk', st]], [ngen, ['xaire-st-ngen', st]], [dgen, ['xaire-st-dgen', st]], [mem, ['xaire-st-mem', st]], [chkf, ['xaire-st-chkf', st]], [mdata, ['xaire-st-data', st]], [fmap, ['xaire-st-fmap', st]]]] ++ Body).

%% AIR-H constants, `h.null?`/`h.is` kind predicates, `h.check` and `h.refine` fact checks.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_pred(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_pred(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'h.const' -> case (args =:= nil orelse args =:= []) of
                true -> {values, nil, [trap, "arity", "h.const expects 1 arg"]};
                false ->
                    Op0 = al_nth(0, args),
                    T0 = al_car(Op0),
                    case (T0 =:= 'imm-i') of
                        true -> {values, Ok2, Nenv} = xaire_bind_dsts_loop(dsts, [al_nth(1, Op0)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                            true -> {values, nil, Nenv};
                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                        end;
                        false -> case (T0 =:= 'imm-f') of
                            true -> {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [al_nth(1, Op0)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                true -> {values, nil, Nenv_1};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                            end;
                            false -> {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, Vals};
                                false ->
                                    {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, Vals, env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                        true -> {values, nil, Nenv_2};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                    end
                            end
                        end
                    end
            end;
            'h.null?' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.null? expects 1 arg"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd, Dv} = xaire_deref_mem(al_nth(0, Vals_1), dgen, mem),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dv};
                                false ->
                                    {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(
                                        dsts,
                                        [xaire_mk_b1((Dv =:= nil orelse Dv =:= []))],
                                        env,
                                        facts,
                                        chkf,
                                        dgen,
                                        mem,
                                        al_at(fn, 1)
                                    ),
                                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                        true -> {values, nil, Nenv_3};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                                    end
                            end
                    end
            end;
            'h.is' -> case ((xaire_list_len(args) < 2) orelse (not (al_car(al_nth(0, args)) =:= 'imm-kind'))) of
                true -> {values, nil, [trap, "arity", "h.is expects kind and val"]};
                false ->
                    Kname = al_nth(1, al_nth(0, args)),
                    {values, Ok_2, Vals_2} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Okk, Res} = xaire_val_is_kind_p(al_nth(0, Vals_2), Kname, dgen, mem),
                            case (Okk =:= nil orelse Okk =:= []) of
                                true -> {values, nil, Res};
                                false ->
                                    {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [xaire_mk_b1(Res)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                        true -> {values, nil, Nenv_4};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                    end
                            end
                    end
            end;
            'h.check' -> case ((xaire_list_len(args) < 2) orelse (not (al_car(al_nth(0, args)) =:= 'imm-kind'))) of
                true -> {values, nil, [trap, "arity", "h.check expects kind and val"]};
                false ->
                    Kname_1 = al_nth(1, al_nth(0, args)),
                    {values, Ok_3, Vals_3} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_3};
                        false ->
                            {values, Okk_1, Res_1} = xaire_val_is_kind_p(al_nth(0, Vals_3), Kname_1, dgen, mem),
                            case (Okk_1 =:= nil orelse Okk_1 =:= []) of
                                true -> {values, nil, Res_1};
                                false -> case (Res_1 =:= nil orelse Res_1 =:= []) of
                                    true -> {values, nil, [trap, "type", ("h.check failed: expected " ++ Kname_1)]};
                                    false -> {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, Vals_3, env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                        true -> {values, nil, Nenv_5};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                    end
                                end
                            end
                    end
            end;
            'h.refine' -> case ((xaire_list_len(args) < 2) orelse (not (al_car(al_nth(1, args)) =:= 'imm-fact'))) of
                true -> {values, nil, [trap, "arity", "h.refine expects val and fact"]};
                false ->
                    Rfact = al_nth(1, al_nth(1, args)),
                    {values, Ok_4, Val0} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                        true -> {values, nil, Val0};
                        false ->
                            {values, Okc, Err} = case al_truthy(chkf) of
                                true -> xaire_check_fact(Val0, Rfact, env, dgen, mem, (al_at(fn, 1) ++ " h.refine"));
                                false -> {values, true, nil}
                            end,
                            case (Okc =:= nil orelse Okc =:= []) of
                                true -> {values, nil, Err};
                                false ->
                                    {values, Ok2_6, Nenv_6} = xaire_bind_dsts_loop(dsts, [Val0], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_6 =:= nil orelse Ok2_6 =:= []) of
                                        true -> {values, nil, Nenv_6};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                                    end
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H generic/fixnum arithmetic, comparisons, f64 boxing and `h.cons`/`h.car`/`h.cdr`.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_arith(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_arith(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            AlCase_1 when AlCase_1 =:= 'h.add'; AlCase_1 =:= 'h.sub'; AlCase_1 =:= 'h.mul'; AlCase_1 =:= 'h.div'; AlCase_1 =:= 'h.mod' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Ok1, Dv0} = xaire_deref_mem(al_nth(0, Vals), dgen, mem),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> {values, nil, Dv0};
                                false ->
                                    {values, Ok2, Dv1} = xaire_deref_mem(al_nth(1, Vals), dgen, mem),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, Dv1};
                                        false ->
                                            {values, Ok3, Res} = xaire_eval_h_num_op(op, Dv0, Dv1, astk),
                                            case (Ok3 =:= nil orelse Ok3 =:= []) of
                                                true -> {values, nil, Res};
                                                false ->
                                                    {values, Ok4, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                    case (Ok4 =:= nil orelse Ok4 =:= []) of
                                                        true -> {values, nil, Nenv};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                                    end
                                            end
                                    end
                            end
                    end
            end;
            AlCase_2 when AlCase_2 =:= 'h.fx.add'; AlCase_2 =:= 'h.fx.sub'; AlCase_2 =:= 'h.fx.mul'; AlCase_2 =:= 'h.fx.div'; AlCase_2 =:= 'h.fx.mod'; AlCase_2 =:= 'h.fx.and'; AlCase_2 =:= 'h.fx.or'; AlCase_2 =:= 'h.fx.xor'; AlCase_2 =:= 'h.fx.shl'; AlCase_2 =:= 'h.fx.shr' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd, Dvals} = xaire_deref_list(Vals_1, dgen, nil),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dvals};
                                false ->
                                    {values, Ok3_1, Res_1} = xaire_eval_h_fx_op(op, al_nth(0, Dvals), al_nth(1, Dvals)),
                                    case (Ok3_1 =:= nil orelse Ok3_1 =:= []) of
                                        true -> {values, nil, Res_1};
                                        false ->
                                            {values, Ok4_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [Res_1], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok4_1 =:= nil orelse Ok4_1 =:= []) of
                                                true -> {values, nil, Nenv_1};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                            end
                                    end
                            end
                    end
            end;
            AlCase_3 when AlCase_3 =:= 'h.lt'; AlCase_3 =:= 'h.le'; AlCase_3 =:= 'h.gt'; AlCase_3 =:= 'h.ge'; AlCase_3 =:= 'h.num.eq'; AlCase_3 =:= 'h.fx.eq'; AlCase_3 =:= 'h.fx.lt'; AlCase_3 =:= 'h.fx.le'; AlCase_3 =:= 'h.fx.gt'; AlCase_3 =:= 'h.fx.ge'; AlCase_3 =:= 'h.eq'; AlCase_3 =:= 'h.ne'; AlCase_3 =:= 'h.equal' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Okd_1, Dvals_1} = xaire_deref_list(Vals_2, dgen, nil),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dvals_1};
                                false ->
                                    {values, Ok3_2, Res_2} = xaire_eval_h_cmp(op, al_nth(0, Dvals_1), al_nth(1, Dvals_1), dgen, mem),
                                    case (Ok3_2 =:= nil orelse Ok3_2 =:= []) of
                                        true -> {values, nil, Res_2};
                                        false ->
                                            {values, Ok4_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [Res_2], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok4_2 =:= nil orelse Ok4_2 =:= []) of
                                                true -> {values, nil, Nenv_2};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                            end
                                    end
                            end
                    end
            end;
            'h.f64.box' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.f64.box expects 1 arg"]};
                false ->
                    {values, Ok_3, Vals_3} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_3};
                        false ->
                            Fv = xaire_unwrap_f64(al_nth(0, Vals_3)),
                            case (not is_float(Fv)) of
                                true -> {values, nil, [trap, "type", "h.f64.box expects f64"]};
                                false ->
                                    Res_3 = xaire_wrap_arena(Fv, astk),
                                    {values, Ok2_1, Nenv_3} = xaire_bind_dsts_loop(dsts, [Res_3], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> {values, nil, Nenv_3};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                                    end
                            end
                    end
            end;
            'h.f64.unbox' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.f64.unbox expects 1 arg"]};
                false ->
                    {values, Ok_4, Vals_4} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                        true -> {values, nil, Vals_4};
                        false ->
                            {values, Okd_2, Dv} = xaire_deref_mem(al_nth(0, Vals_4), dgen, mem),
                            case (Okd_2 =:= nil orelse Okd_2 =:= []) of
                                true -> {values, nil, Dv};
                                false ->
                                    Fv_1 = case is_float(Dv) of
                                        true -> Dv;
                                        false -> case is_number(Dv) of
                                            true -> al_f64(Dv);
                                            false -> nil
                                        end
                                    end,
                                    case (not is_float(Fv_1)) of
                                        true -> {values, nil, [trap, "type", "h.f64.unbox expects boxed f64 or int"]};
                                        false ->
                                            {values, Ok2_2, Nenv_4} = xaire_bind_dsts_loop(dsts, [xaire_mk_f64(Fv_1)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                                true -> {values, nil, Nenv_4};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                            end
                                    end
                            end
                    end
            end;
            'h.cons' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "h.cons expects 2 args"]};
                false ->
                    {values, Ok_5, Vals_5} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                        true -> {values, nil, Vals_5};
                        false ->
                            Res_4 = xaire_wrap_arena(al_cons(al_nth(0, Vals_5), al_nth(1, Vals_5)), astk),
                            {values, Ok2_3, Nenv_5} = xaire_bind_dsts_loop(dsts, [Res_4], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                true -> {values, nil, Nenv_5};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                            end
                    end
            end;
            AlCase_4 when AlCase_4 =:= 'h.car'; AlCase_4 =:= 'h.cdr' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 1 arg")]};
                false ->
                    {values, Ok_6, Vals_6} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_6 =:= nil orelse Ok_6 =:= []) of
                        true -> {values, nil, Vals_6};
                        false ->
                            {values, Okd_3, Dv_1} = xaire_deref_mem(al_nth(0, Vals_6), dgen, mem),
                            case (Okd_3 =:= nil orelse Okd_3 =:= []) of
                                true -> {values, nil, Dv_1};
                                false -> case (Dv_1 =:= nil orelse Dv_1 =:= []) of
                                    true -> {values, Ok2_4, Nenv_6} = xaire_bind_dsts_loop(dsts, [nil], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                        true -> {values, nil, Nenv_6};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                                    end;
                                    false -> case ((not (is_list(Dv_1) andalso Dv_1 =/= [])) orelse
                                        al_truthy(xaire_raw_p(Dv_1)) orelse
                                        al_truthy(xaire_special_val_p(Dv_1))) of
                                        true -> {values, nil, [trap, "type", (op ++ ": expected pair")]};
                                        false -> Res_5 = case (op =:= "h.car") of
                                            true -> al_car(Dv_1);
                                            false -> al_cdr(Dv_1)
                                        end,
                                        {values, Ok2_5, Nenv_7} = xaire_bind_dsts_loop(dsts, [Res_5], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                        case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                            true -> {values, nil, Nenv_7};
                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_7)}
                                        end
                                    end
                                end
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H vector construction, `h.vec.len` and bounds-checked `h.vec.ref` (host and AIR-L heap vectors).
% local
% !caps: (!io !try)
% -spec xaire_exec_h_vec(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_vec(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'h.vec.new' -> {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Vals};
                false ->
                    Res = xaire_wrap_arena(xaire_list_to_vec(Vals), astk),
                    {values, Ok2, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Nenv};
                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                    end
            end;
            'h.vec.len' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.vec.len expects 1 arg"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd, Dv} = xaire_deref(al_nth(0, Vals_1), dgen),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dv};
                                false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                    true -> {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [al_len(Dv)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> {values, nil, Nenv_1};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                    end;
                                    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                        true -> {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(
                                            dsts,
                                            [xaire_list_len(al_nth(2, Dv))],
                                            env,
                                            facts,
                                            chkf,
                                            dgen,
                                            mem,
                                            al_at(fn, 1)
                                        ),
                                        case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                            true -> {values, nil, Nenv_2};
                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                        end;
                                        false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 5)) of
                                            true -> Addr = al_nth(1, Dv),
                                            Hk = xaire_href_hdr_kind(Addr, mem),
                                            Vlen = case (is_number(Hk) andalso (Hk == 104)) of
                                                true -> xaire_unwrap_int(xaire_mem_load(mem, (Addr + 8), "i64"));
                                                false -> case (is_number(Hk) andalso ((Hk == 120) orelse (Hk == 152))) of
                                                    true -> al_div((xaire_href_totb(Addr, mem) - 8), 8);
                                                    false -> nil
                                                end
                                            end,
                                            case (Vlen =:= nil orelse Vlen =:= []) of
                                                true -> {values, nil, [trap, "type", "h.vec.len expects vec or struct"]};
                                                false ->
                                                    {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(dsts, [Vlen], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                                        true -> {values, nil, Nenv_3};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                                                    end
                                            end;
                                            false -> {values, nil, [trap, "type", "h.vec.len expects vec or struct"]}
                                        end
                                    end
                                end
                            end
                    end
            end;
            'h.vec.ref' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "h.vec.ref expects 2 args"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Okd_1, Dv_1} = xaire_deref(al_nth(0, Vals_2), dgen),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dv_1};
                                false -> case (is_tuple(Dv_1) andalso element(1, Dv_1) =:= al_vec) of
                                    true -> {values, Oki, Idx} = xaire_resolve_idx(al_nth(1, Vals_2), al_len(Dv_1), "h.vec.ref"),
                                    case (Oki =:= nil orelse Oki =:= []) of
                                        true -> {values, nil, Idx};
                                        false ->
                                            {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [al_at(Dv_1, Idx)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                                true -> {values, nil, Nenv_4};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                            end
                                    end;
                                    false -> case al_truthy(xaire_tag_head_p(Dv_1, 'xaire-struct')) of
                                        true -> Fs = al_nth(2, Dv_1),
                                        {values, Oki_1, Idx_1} = xaire_resolve_idx(al_nth(1, Vals_2), xaire_list_len(Fs), "h.vec.ref"),
                                        case (Oki_1 =:= nil orelse Oki_1 =:= []) of
                                            true -> {values, nil, Idx_1};
                                            false ->
                                                {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, [al_nth(Idx_1, Fs)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                                    true -> {values, nil, Nenv_5};
                                                    false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                                end
                                        end;
                                        false -> case (al_truthy(xaire_tag_head_p(Dv_1, 'xaire-href')) andalso (al_nth(2, Dv_1) == 5)) of
                                            true -> Addr_1 = al_nth(1, Dv_1),
                                            Hk_1 = xaire_href_hdr_kind(Addr_1, mem),
                                            case (is_number(Hk_1) andalso (Hk_1 == 104)) of
                                                true -> Vlen_1 = xaire_unwrap_int(xaire_mem_load(mem, (Addr_1 + 8), "i64")),
                                                {values, Oki_2, Idx_2} = xaire_resolve_idx(al_nth(1, Vals_2), Vlen_1, "h.vec.ref"),
                                                case (Oki_2 =:= nil orelse Oki_2 =:= []) of
                                                    true -> {values, nil, Idx_2};
                                                    false ->
                                                        {values, Ok2_6, Nenv_6} = xaire_bind_dsts_loop(
                                                            dsts,
                                                            [xaire_mem_load(mem, ((Addr_1 + 16) + (Idx_2 * 8)), "val")],
                                                            env,
                                                            facts,
                                                            chkf,
                                                            dgen,
                                                            mem,
                                                            al_at(fn, 1)
                                                        ),
                                                        case (Ok2_6 =:= nil orelse Ok2_6 =:= []) of
                                                            true -> {values, nil, Nenv_6};
                                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                                                        end
                                                end;
                                                false -> case (is_number(Hk_1) andalso ((Hk_1 == 120) orelse (Hk_1 == 152))) of
                                                    true -> Nfields = al_div((xaire_href_totb(Addr_1, mem) - 8), 8),
                                                    {values, Oki_3, Idx_3} = xaire_resolve_idx(al_nth(1, Vals_2), Nfields, "h.vec.ref"),
                                                    case (Oki_3 =:= nil orelse Oki_3 =:= []) of
                                                        true -> {values, nil, Idx_3};
                                                        false ->
                                                            Rv = case (Idx_3 == 0) of
                                                                true -> xaire_mem_load(mem, (Addr_1 + 8), "val");
                                                                false -> case (Hk_1 == 120) of
                                                                    true -> xaire_wrap_arena(
                                                                        xaire_unwrap_f64(xaire_mem_load(mem, ((Addr_1 + 16) + ((Idx_3 - 1) * 8)), "f64")),
                                                                        astk
                                                                    );
                                                                    false -> Iv = xaire_unwrap_int(xaire_mem_load(mem, ((Addr_1 + 16) + ((Idx_3 - 1) * 8)), "i64")),
                                                                    case al_truthy(xaire_fixnum_p(Iv)) of
                                                                        true -> Iv;
                                                                        false -> xaire_wrap_arena(Iv, astk)
                                                                    end
                                                                end
                                                            end,
                                                            {values, Ok2_7, Nenv_7} = xaire_bind_dsts_loop(dsts, [Rv], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                            case (Ok2_7 =:= nil orelse Ok2_7 =:= []) of
                                                                true -> {values, nil, Nenv_7};
                                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_7)}
                                                            end
                                                    end;
                                                    false -> {values, nil, [trap, "type", "h.vec.ref expects vec or struct"]}
                                                end
                                            end;
                                            false -> {values, nil, [trap, "type", "h.vec.ref expects vec or struct"]}
                                        end
                                    end
                                end
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H `h.vec.set[.reuse]` across host, struct and heap vectors, plus `h.str.len`/`h.str.byte`/`h.str.cat`.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_vec_set_str(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_vec_set_str(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            AlCase_1 when AlCase_1 =:= 'h.vec.set'; AlCase_1 =:= 'h.vec.set.reuse' -> case (xaire_list_len(args) < 3) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 3 args")]};
                false ->
                    {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Okd, Dv} = xaire_deref_live_href(al_nth(0, Vals), dgen, xaire_st_agen(St)),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dv};
                                false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                    true -> {values, Oki, Idx} = xaire_resolve_idx(al_nth(1, Vals), al_len(Dv), op),
                                    case (Oki =:= nil orelse Oki =:= []) of
                                        true -> {values, nil, Idx};
                                        false ->
                                            Res = xaire_wrap_arena(vec_set(Dv, Idx, al_nth(2, Vals)), astk),
                                            {values, Ok2, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                true -> {values, nil, Nenv};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                            end
                                    end;
                                    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                        true -> Fs = al_nth(2, Dv),
                                        Sk = al_nth(1, Dv),
                                        {values, Oki_1, Idx_1} = xaire_resolve_idx(al_nth(1, Vals), xaire_list_len(Fs), op),
                                        case (Oki_1 =:= nil orelse Oki_1 =:= []) of
                                            true -> {values, nil, Idx_1};
                                            false ->
                                                {values, Okv, Drep} = xaire_deref_mem(al_nth(2, Vals), dgen, mem),
                                                case (Okv =:= nil orelse Okv =:= []) of
                                                    true -> {values, nil, Drep};
                                                    false ->
                                                        KeepRaw = case (Sk =:= "raw-f64-struct") of
                                                            true -> ((Idx_1 > 0) andalso is_float(Drep));
                                                            false -> case (Sk =:= "raw-i64-struct") of
                                                                true -> ((Idx_1 > 0) andalso
                                                                    is_number(Drep) andalso
                                                                    (not is_float(Drep)) andalso
                                                                    (Drep >= xaire_i64_min()) andalso
                                                                    (Drep =< xaire_i64_max()));
                                                                false -> true
                                                            end
                                                        end,
                                                        Nfs = xaire_list_set(Fs, Idx_1, al_nth(2, Vals)),
                                                        Res_1 = xaire_wrap_arena(
                                                            case al_truthy(KeepRaw) of
                                                                true -> xaire_mk_struct(Sk, Nfs);
                                                                false -> xaire_list_to_vec(Nfs)
                                                            end,
                                                            astk
                                                        ),
                                                        {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [Res_1], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                        case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                                            true -> {values, nil, Nenv_1};
                                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                                        end
                                                end
                                        end;
                                        false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso
                                            (al_nth(2, Dv) == 5) andalso
                                            (not (mem =:= nil orelse mem =:= []))) of
                                            true -> Addr = al_nth(1, Dv),
                                            Hk = xaire_href_hdr_kind(Addr, mem),
                                            case (is_number(Hk) andalso (Hk == 104)) of
                                                true -> Vlen = xaire_unwrap_int(xaire_mem_load(mem, (Addr + 8), "i64")),
                                                {values, Oki_2, Idx_2} = xaire_resolve_idx(al_nth(1, Vals), Vlen, op),
                                                case (Oki_2 =:= nil orelse Oki_2 =:= []) of
                                                    true -> {values, nil, Idx_2};
                                                    false ->
                                                        Nv = xaire_list_to_vec(xaire_href_vec_to_list(mem, Addr, 0, Vlen, nil)),
                                                        Res_2 = xaire_wrap_arena(vec_set(Nv, Idx_2, al_nth(2, Vals)), astk),
                                                        {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [Res_2], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                        case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                                            true -> {values, nil, Nenv_2};
                                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                                        end
                                                end;
                                                false -> case (is_number(Hk) andalso ((Hk == 120) orelse (Hk == 152))) of
                                                    true -> {values, Oks, Res_3, St1} = xaire_raw_struct_set(Addr, Hk, al_nth(1, Vals), al_nth(2, Vals), op, St),
                                                    case (Oks =:= nil orelse Oks =:= []) of
                                                        true -> {values, nil, Res_3};
                                                        false ->
                                                            {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(dsts, [Res_3], env, facts, chkf, dgen, xaire_st_mem(St1), al_at(fn, 1)),
                                                            case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                                                true -> {values, nil, Nenv_3};
                                                                false -> {values, true, xaire_st_with_pc(St1, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                                                            end
                                                    end;
                                                    false -> {values, nil, [trap, "type", (op ++ " expects vec or struct")]}
                                                end
                                            end;
                                            false -> {values, nil, [trap, "type", (op ++ " expects vec or struct")]}
                                        end
                                    end
                                end
                            end
                    end
            end;
            'h.str.len' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.str.len expects 1 arg"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd_1, Dv_1} = xaire_deref(al_nth(0, Vals_1), dgen),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dv_1};
                                false -> case (not is_list(Dv_1)) of
                                    true -> {values, nil, [trap, "type", "h.str.len expects string"]};
                                    false -> {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [al_len(Dv_1)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                        true -> {values, nil, Nenv_4};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                    end
                                end
                            end
                    end
            end;
            'h.str.byte' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "h.str.byte expects 2 args"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Okd_2, Dv_2} = xaire_deref(al_nth(0, Vals_2), dgen),
                            case (Okd_2 =:= nil orelse Okd_2 =:= []) of
                                true -> {values, nil, Dv_2};
                                false -> case (not is_list(Dv_2)) of
                                    true -> {values, nil, [trap, "type", "h.str.byte expects string"]};
                                    false -> {values, Oki_3, Idx_3} = xaire_resolve_idx(al_nth(1, Vals_2), al_len(Dv_2), "h.str.byte"),
                                    case (Oki_3 =:= nil orelse Oki_3 =:= []) of
                                        true -> {values, nil, Idx_3};
                                        false ->
                                            {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, [al_at(Dv_2, Idx_3)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                                true -> {values, nil, Nenv_5};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                            end
                                    end
                                end
                            end
                    end
            end;
            'h.str.cat' -> {values, Ok_3, Vals_3} = xaire_eval_ops(args, env, mdata, vt),
            case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                true -> {values, nil, Vals_3};
                false ->
                    {values, Okd_3, Dvals} = xaire_deref_list(Vals_3, dgen, nil),
                    case (Okd_3 =:= nil orelse Okd_3 =:= []) of
                        true -> {values, nil, Dvals};
                        false -> case (not al_truthy(xaire_all_strs_p(Dvals))) of
                            true -> {values, nil, [trap, "type", "h.str.cat expects strings"]};
                            false -> Res_4 = xaire_wrap_arena(bytes_concat(Dvals), astk),
                            {values, Ok2_6, Nenv_6} = xaire_bind_dsts_loop(dsts, [Res_4], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok2_6 =:= nil orelse Ok2_6 =:= []) of
                                true -> {values, nil, Nenv_6};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                            end
                        end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H map get/put, `h.rev.reuse`, struct construction/access and closure creation.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_map_struct(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_map_struct(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'h.map.get' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "h.map.get expects 2 args"]};
                false ->
                    {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Okd, Dm} = xaire_deref(al_nth(0, Vals), dgen),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dm};
                                false ->
                                    {values, Okc, Err} = xaire_check_no_dead_wl([al_nth(1, Vals)], dgen, xaire_st_agen(St)),
                                    case (Okc =:= nil orelse Okc =:= []) of
                                        true -> {values, nil, Err};
                                        false ->
                                            {values, Okd2, Dk} = xaire_deref(al_nth(1, Vals), dgen),
                                            case (Okd2 =:= nil orelse Okd2 =:= []) of
                                                true -> {values, nil, Dk};
                                                false -> case (not is_map(Dm)) of
                                                    true -> {values, nil, [trap, "type", "h.map.get expects map"]};
                                                    false -> {values, Ok2, Nenv} = xaire_bind_dsts_loop(
                                                        dsts,
                                                        [xaire_map_get_key(Dm, Dk, mem)],
                                                        env,
                                                        facts,
                                                        chkf,
                                                        dgen,
                                                        mem,
                                                        al_at(fn, 1)
                                                    ),
                                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                        true -> {values, nil, Nenv};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                                    end
                                                end
                                            end
                                    end
                            end
                    end
            end;
            AlCase_1 when AlCase_1 =:= 'h.map.put'; AlCase_1 =:= 'h.map.put.reuse' -> case (xaire_list_len(args) < 3) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 3 args")]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd_1, Dm_1} = xaire_deref(al_nth(0, Vals_1), dgen),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dm_1};
                                false ->
                                    {values, Okc_1, Err_1} = xaire_check_no_dead_wl([al_nth(1, Vals_1)], dgen, xaire_st_agen(St)),
                                    case (Okc_1 =:= nil orelse Okc_1 =:= []) of
                                        true -> {values, nil, Err_1};
                                        false ->
                                            {values, Okd2_1, Dk_1} = xaire_deref(al_nth(1, Vals_1), dgen),
                                            case (Okd2_1 =:= nil orelse Okd2_1 =:= []) of
                                                true -> {values, nil, Dk_1};
                                                false -> case (not is_map(Dm_1)) of
                                                    true -> {values, nil, [trap, "type", (op ++ " expects map")]};
                                                    false -> Res = xaire_wrap_arena(xaire_map_put_key(Dm_1, Dk_1, al_nth(2, Vals_1), mem), astk),
                                                    {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                                        true -> {values, nil, Nenv_1};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                                    end
                                                end
                                            end
                                    end
                            end
                    end
            end;
            'h.rev.reuse' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.rev.reuse expects 1 or 2 args"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            Tail = case (xaire_list_len(Vals_2) >= 2) of
                                true -> al_nth(1, Vals_2);
                                false -> nil
                            end,
                            {values, Okr, Revl} = xaire_rev_append_deref(al_nth(0, Vals_2), Tail, dgen, mem),
                            case (Okr =:= nil orelse Okr =:= []) of
                                true -> {values, nil, Revl};
                                false ->
                                    Res_1 = xaire_wrap_arena(Revl, astk),
                                    {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [Res_1], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                        true -> {values, nil, Nenv_2};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                    end
                            end
                    end
            end;
            'h.struct.new' -> HasK = ((is_list(args) andalso args =/= []) andalso (al_car(al_nth(0, args)) =:= 'imm-kind')),
            Kname = case al_truthy(HasK) of
                true -> al_nth(1, al_nth(0, args));
                false -> "vec"
            end,
            Fargs = case al_truthy(HasK) of
                true -> al_cdr(args);
                false -> args
            end,
            {values, Ok_3, Vals_3} = xaire_eval_ops(Fargs, env, mdata, vt),
            case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                true -> {values, nil, Vals_3};
                false ->
                    Res_2 = xaire_wrap_arena(xaire_mk_struct(Kname, Vals_3), astk),
                    {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(dsts, [Res_2], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                        true -> {values, nil, Nenv_3};
                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                    end
            end;
            'h.struct.get' -> HasK_1 = ((is_list(args) andalso args =/= []) andalso (al_car(al_nth(0, args)) =:= 'imm-kind')),
            Kname_1 = case al_truthy(HasK_1) of
                true -> al_nth(1, al_nth(0, args));
                false -> nil
            end,
            Rem = case al_truthy(HasK_1) of
                true -> al_cdr(args);
                false -> args
            end,
            case (xaire_list_len(Rem) < 2) of
                true -> {values, nil, [trap, "arity", "h.struct.get expects struct and index"]};
                false ->
                    {values, Ok_4, Vals_4} = xaire_eval_ops(Rem, env, mdata, vt),
                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                        true -> {values, nil, Vals_4};
                        false ->
                            {values, Okd_2, Ds} = xaire_deref(al_nth(0, Vals_4), dgen),
                            case (Okd_2 =:= nil orelse Okd_2 =:= []) of
                                true -> {values, nil, Ds};
                                false ->
                                    Idx = xaire_unwrap_strict_int(al_nth(1, Vals_4)),
                                    case (Idx =:= nil orelse Idx =:= []) of
                                        true -> {values, nil, [trap, "type", "h.struct.get expects int index"]};
                                        false -> case al_truthy(xaire_tag_head_p(Ds, 'xaire-struct')) of
                                            true -> case ((not (Kname_1 =:= nil orelse Kname_1 =:= [])) andalso (not (Kname_1 =:= al_nth(1, Ds)))) of
                                                true -> {values, nil, [trap, "type", ("h.struct.get kind mismatch: expected " ++ Kname_1)]};
                                                false ->
                                                    Fs = al_nth(2, Ds),
                                                    case ((Idx < 0) orelse (Idx >= xaire_list_len(Fs))) of
                                                        true -> {values, nil, [trap, "bounds", "h.struct.get index out of bounds"]};
                                                        false ->
                                                            {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [al_nth(Idx, Fs)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                            case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                                                true -> {values, nil, Nenv_4};
                                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                                            end
                                                    end
                                            end;
                                            false -> case (is_tuple(Ds) andalso element(1, Ds) =:= al_vec) of
                                                true -> case ((Idx < 0) orelse (Idx >= al_len(Ds))) of
                                                    true -> {values, nil, [trap, "bounds", "h.struct.get index out of bounds"]};
                                                    false ->
                                                        {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, [al_at(Ds, Idx)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                        case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                                            true -> {values, nil, Nenv_5};
                                                            false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                                        end
                                                end;
                                                false -> {values, nil, [trap, "type", "h.struct.get expects struct or vec"]}
                                            end
                                        end
                                    end
                            end
                    end
            end;
            'h.clo.new' -> case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
                true -> {values, nil, [trap, "arity", "h.clo.new expects closure fn name"]};
                false ->
                    Cname = al_nth(1, al_nth(0, args)),
                    {values, Ok_5, Caps} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                    case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                        true -> {values, nil, Caps};
                        false ->
                            Clo = case (is_list(Cname) andalso (al_len(Cname) > 7) andalso (al_sub(Cname, 0, 7) =:= "__xa_b_")) of
                                true -> ['xaire-clo', al_sub(Cname, 7, al_len(Cname)), Caps, builtin];
                                false -> xaire_mk_clo(Cname, Caps)
                            end,
                            Res_3 = xaire_wrap_arena(Clo, astk),
                            {values, Ok2_6, Nenv_6} = xaire_bind_dsts_loop(dsts, [Res_3], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok2_6 =:= nil orelse Ok2_6 =:= []) of
                                true -> {values, nil, Nenv_6};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H catch frames, generational arena enter/exit with evacuation, and `h.fuel` accounting.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_region(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_region(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'h.catch.enter' -> case ((xaire_list_len(args) < 1) orelse (not (al_car(al_nth(0, args)) =:= 'blk-ref'))) of
                true -> {values, nil, [trap, "arity", "h.catch.enter expects handler block"]};
                false ->
                    Bref = al_nth(0, args),
                    Hname = al_nth(1, Bref),
                    HargOps = al_nth(2, Bref),
                    {values, Ok, Hargs} = xaire_eval_ops(HargOps, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Hargs};
                        false ->
                            Nenv = xaire_save_result_count(env, 'xaire-catch-results', Hname, nil),
                            Cf = [xaire_st_cfid(St), fn, Hname, Nenv, xaire_list_len(astk), Hargs, xaire_st_cur_clo(St)],
                            Nkstk = al_cons(Cf, xaire_st_kstk(St)),
                            {values, true, al_vec([
            fn,
            blk,
            al_wrap((pc + 1)),
            Nenv,
            al_at(St, 4),
            Nkstk,
            astk,
            ngen,
            dgen,
            al_at(St, 9),
            mem,
            al_at(St, 11),
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            al_at(St, 19),
            al_at(St, 20),
            al_at(St, 21)
        ])}
                    end
            end;
            'h.catch.exit' -> Kstk = xaire_st_kstk(St),
            case ((Kstk =:= nil orelse Kstk =:= []) orelse (not (al_nth(0, al_car(Kstk)) == xaire_st_cfid(St)))) of
                true -> {values, nil, [trap, "user", "h.catch.exit without active catch frame in current call"]};
                false ->
                    {values, Ok_1, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Ok2, Nenv_1} = case (dsts =:= nil orelse dsts =:= []) of
                                true -> {values, true, env};
                                false -> xaire_bind_dsts_loop(dsts, Vals, env, facts, chkf, dgen, mem, al_at(fn, 1))
                            end,
                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                true -> {values, nil, Nenv_1};
                                false ->
                                    {values, true, al_vec([
            fn,
            blk,
            al_wrap((pc + 1)),
            xaire_save_result_count(
                Nenv_1,
                'xaire-catch-results',
                al_nth(2, al_car(Kstk)),
                xaire_result_count_attr(al_nth(6, Inst), args, env)
            ),
            al_at(St, 4),
            al_cdr(Kstk),
            astk,
            ngen,
            dgen,
            al_at(St, 9),
            mem,
            al_at(St, 11),
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            al_at(St, 19),
            al_at(St, 20),
            al_at(St, 21)
        ])}
                            end
                    end
            end;
            'h.arena.enter' -> case (xaire_task_arena_depth(astk, al_at(St, 4), al_at(St, 12)) >= 64) of
                true -> {values, nil, [trap, "user", "with-arena nesting depth exceeded"]};
                false ->
                    Nastk = al_cons(al_cons(ngen, xaire_st_cfid(St)), astk),
                    {values, true, al_vec([
            fn,
            blk,
            al_wrap((pc + 1)),
            env,
            al_at(St, 4),
            al_at(St, 5),
            Nastk,
            (ngen + 1),
            dgen,
            al_at(St, 9),
            mem,
            al_at(St, 11),
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            al_at(St, 19),
            al_at(St, 20),
            al_at(St, 21)
        ])}
            end;
            'h.arena.exit' -> case ((astk =:= nil orelse astk =:= []) orelse (not (al_cdr(al_car(astk)) == xaire_st_cfid(St)))) of
                true -> {values, nil, [trap, "user", "h.arena.exit without active arena in current frame"]};
                false ->
                    {values, Ok_2, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            CurGen = al_car(al_car(astk)),
                            RestAstk = al_cdr(astk),
                            OuterGen = case (RestAstk =:= nil orelse RestAstk =:= []) of
                                true -> 0;
                                false -> al_car(al_car(RestAstk))
                            end,
                            Evst = [mem, xaire_st_hp(St), xaire_st_agen(St), xaire_st_asize(St)],
                            {values, Oke, Eres} = xaire_evacuate_list(Vals_1, dgen, OuterGen, Evst, nil),
                            case (Oke =:= nil orelse Oke =:= []) of
                                true -> {values, nil, Eres};
                                false ->
                                    EvacVals = al_car(Eres),
                                    Nev = al_cdr(Eres),
                                    Nmem = al_nth(0, Nev),
                                    Nhp = al_nth(1, Nev),
                                    Nagen = al_nth(2, Nev),
                                    Nasize = al_nth(3, Nev),
                                    Ndgen = al_put(dgen, CurGen, true),
                                    Count = xaire_result_count_attr(al_nth(6, Inst), args, env),
                                    Renv = case ((is_list(dsts) andalso dsts =/= []) andalso al_pairp(al_cdr(dsts))) of
                                        true -> xaire_save_result_count(env, 'xaire-call-results', al_nth(0, al_car(dsts)), Count);
                                        false -> env
                                    end,
                                    {values, Ok2_1, Nenv_2} = xaire_bind_dsts_loop(dsts, EvacVals, Renv, facts, chkf, Ndgen, Nmem, al_at(fn, 1)),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> {values, nil, Nenv_2};
                                        false ->
                                            {values, true, al_vec([
            fn,
            blk,
            al_wrap((pc + 1)),
            Nenv_2,
            al_at(St, 4),
            al_at(St, 5),
            RestAstk,
            ngen,
            Ndgen,
            Nagen,
            Nmem,
            Nhp,
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            al_at(St, 19),
            Nasize,
            al_at(St, 21)
        ])}
                                    end
                            end
                    end
            end;
            'h.fuel' -> {values, Ok1, Amt} = case (args =:= nil orelse args =:= []) of
                true -> {values, true, 1};
                false ->
                    {values, Okv, Fv} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Okv =:= nil orelse Okv =:= []) of
                        true -> {values, nil, Fv};
                        false ->
                            Iv = xaire_unwrap_strict_int(Fv),
                            case is_number(Iv) of
                                true -> {values, true, Iv};
                                false -> {values, nil, [trap, "type", "h.fuel expects integer amount"]}
                            end
                    end
            end,
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, Amt};
                false -> case (Amt < 0) of
                    true -> {values, nil, [trap, "bounds", "h.fuel negative amount"]};
                    false -> Cost = case (Amt > 0) of
                        true -> Amt;
                        false -> 1
                    end,
                    Nf = (xaire_st_fuel(St) - Cost),
                    case (Nf < 0) of
                        true -> {values, nil, [trap, "fuel", "h.fuel exhausted"]};
                        false ->
                            {values, true, al_vec([
            fn,
            blk,
            al_wrap((pc + 1)),
            env,
            al_at(St, 4),
            al_at(St, 5),
            astk,
            ngen,
            dgen,
            al_at(St, 9),
            mem,
            al_at(St, 11),
            al_at(St, 12),
            Nf,
            (al_at(St, 14) + Cost),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            al_at(St, 19),
            al_at(St, 20),
            al_at(St, 21)
        ])}
                    end
                end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-H `h.case` dispatch and the `call`/`call.clo`/`call.ext`/`call.rt`/`h.mv.call` call family.
% local
% !caps: (!io !try)
% -spec xaire_exec_h_calls(xaae_any_list(), xaae_state()) -> any().
xaire_exec_h_calls(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'h.case' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.case expects scrutinee"]};
                false ->
                    {values, Ok, V0} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, V0};
                        false ->
                            {values, Okd, Dv} = xaire_deref(V0, dgen),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dv};
                                false ->
                                    Bref = xaire_match_case_arms(Dv, al_cdr(args), dgen),
                                    case (Bref =:= nil orelse Bref =:= []) of
                                        true -> {values, nil, [trap, "bounds", "h.case: no matching arm and no default"]};
                                        false -> xaire_jump_to_blk(St, fn, al_nth(1, Bref), al_nth(2, Bref))
                                    end
                            end
                    end
            end;
            AlCase_1 when AlCase_1 =:= call; AlCase_1 =:= 'call.u' -> case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
                true -> {values, nil, [trap, "arity", (op ++ " expects callee")]};
                false ->
                    Cname = al_nth(1, al_nth(0, args)),
                    Callee = maps:get(Cname, fmap, nil),
                    case (Callee =:= nil orelse Callee =:= []) of
                        true -> {values, nil, [trap, "user", ("unknown function: " ++ Cname)]};
                        false ->
                            {values, Ok_1, Vals} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                true -> {values, nil, Vals};
                                false -> xaire_exec_call(Callee, Vals, dsts, nil, St)
                            end
                    end
            end;
            'call.clo' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "call.clo expects closure"]};
                false ->
                    {values, Ok_2, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_1};
                        false -> xaire_exec_clo_call(al_car(Vals_1), al_cdr(Vals_1), dsts, nil, St)
                    end
            end;
            AlCase_2 when AlCase_2 =:= 'call.ext'; AlCase_2 =:= 'call.ext.raw' -> case ((xaire_list_len(args) < 2) orelse
                (not (al_car(al_nth(0, args)) =:= 'imm-sym')) orelse
                (not (al_car(al_nth(1, args)) =:= 'imm-i')) orelse
                (al_nth(1, al_nth(1, args)) < 0)) of
                true -> {values, nil, [trap, "arity", (op ++ " expects (sym C_NAME) (i nfixed) metadata operands")]};
                false ->
                    Cname_1 = al_nth(1, al_nth(0, args)),
                    {values, nil, [trap, "cap", (op ++ " not supported in alien-air-eval interpreter: " ++ Cname_1)]}
            end;
            'call.rt' -> case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
                true -> {values, nil, [trap, "arity", "call.rt expects runtime fn"]};
                false ->
                    Rname = al_nth(1, al_nth(0, args)),
                    Cfn = maps:get(al_nth(1, al_nth(0, args)), fmap, nil),
                    {values, Ok_3, Vals_2} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_2};
                        false -> case (not (Cfn =:= nil orelse Cfn =:= [])) of
                            true -> xaire_exec_call(Cfn, Vals_2, dsts, nil, St);
                            false -> case (Rname =:= "rt_b_funcall") of
                                true -> case (xaire_list_len(Vals_2) < 1) of
                                    true -> {values, nil, [trap, "arity", "rt_b_funcall expects closure"]};
                                    false -> xaire_exec_clo_call(al_car(Vals_2), al_cdr(Vals_2), dsts, nil, St)
                                end;
                                false -> case (Rname =:= "rt_b_apply") of
                                    true -> case (xaire_list_len(Vals_2) < 2) of
                                        true -> {values, nil, [trap, "arity", "rt_b_apply expects closure and args"]};
                                        false ->
                                            {values, Oka, Fargs} = xaire_flatten_apply_args(al_cdr(Vals_2), dgen, mem, nil),
                                            case (Oka =:= nil orelse Oka =:= []) of
                                                true -> {values, nil, Fargs};
                                                false -> xaire_exec_clo_call(al_car(Vals_2), Fargs, dsts, nil, St)
                                            end
                                    end;
                                    false -> case (Rname =:= "rt_b_write_stdout") of
                                        true -> xaire_exec_write_stdout(Vals_2, dsts, nil, St);
                                        false -> case (Rname =:= "rt_b_xa_try") of
                                            true -> xaire_exec_xa_try(Vals_2, dsts, nil, St);
                                            false -> case (Rname =:= "rt_b_map_fold") of
                                                true -> xaire_exec_map_fold(Vals_2, dsts, nil, St);
                                                false -> case (Rname =:= "rt_b_force") of
                                                    true -> xaire_exec_force(Vals_2, dsts, nil, St);
                                                    false -> case ((Rname =:= "rt_b_vec_set") orelse (Rname =:= "rt_fbip_vec_set") orelse (Rname =:= "rt_b_put")) of
                                                        true -> xaire_exec_vec_set_or_put(Rname, Vals_2, dsts, nil, St);
                                                        false -> {values, Okr, Rvals} = xaire_call_rt(Rname, Vals_2, St),
                                                        case (Okr =:= nil orelse Okr =:= []) of
                                                            true -> {values, nil, Rvals};
                                                            false ->
                                                                {values, Ok2, Nenv} = xaire_bind_dsts_loop(dsts, Rvals, env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                                case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                                    true -> {values, nil, Nenv};
                                                                    false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                                                end
                                                        end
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
            'h.mv.call' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.mv.call expects target"]};
                false ->
                    A0 = al_nth(0, args),
                    case ((al_car(A0) =:= 'imm-sym') orelse (al_car(A0) =:= 'imm-str')) of
                        true ->
                            Cname_2 = al_nth(1, A0),
                            Callee_1 = maps:get(Cname_2, fmap, nil),
                            case (Callee_1 =:= nil orelse Callee_1 =:= []) of
                                true -> {values, nil, [trap, "user", ("h.mv.call unknown fn: " ++ Cname_2)]};
                                false ->
                                    {values, Ok_4, Vals_3} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                                        true -> {values, nil, Vals_3};
                                        false -> xaire_exec_call(Callee_1, Vals_3, dsts, nil, St)
                                    end
                            end;
                        false ->
                            {values, Ok_5, Vals_4} = xaire_eval_ops(args, env, mdata, vt),
                            case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                                true -> {values, nil, Vals_4};
                                false -> xaire_exec_clo_call(al_car(Vals_4), al_cdr(Vals_4), dsts, nil, St)
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-L integer binary/overflow/unary ops, integer comparisons, `l.select` and width conversions.
% local
% !caps: (!io !try)
% -spec xaire_exec_l_int(xaae_any_list(), xaae_state()) -> any().
xaire_exec_l_int(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            AlCase_1 when AlCase_1 =:= 'l.add'; AlCase_1 =:= 'l.sub'; AlCase_1 =:= 'l.mul'; AlCase_1 =:= 'l.and'; AlCase_1 =:= 'l.or'; AlCase_1 =:= 'l.xor'; AlCase_1 =:= 'l.shl'; AlCase_1 =:= 'l.shr'; AlCase_1 =:= 'l.sar'; AlCase_1 =:= 'l.sdiv'; AlCase_1 =:= 'l.udiv'; AlCase_1 =:= 'l.srem'; AlCase_1 =:= 'l.urem'; AlCase_1 =:= 'l.mulh'; AlCase_1 =:= 'l.umulh'; AlCase_1 =:= 'l.rotr32' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    W = case (is_list(dsts) andalso dsts =/= []) of
                        true -> xaire_type_bits(al_nth(1, al_car(dsts)));
                        false -> 64
                    end,
                    {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Ok1, Ia} = xaire_req_int(al_nth(0, Vals), op),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> {values, nil, Ia};
                                false ->
                                    {values, Ok2, Ib} = xaire_req_int(al_nth(1, Vals), op),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, Ib};
                                        false ->
                                            {values, Ok3, Res} = xaire_eval_l_int2(op, Ia, Ib, W),
                                            case (Ok3 =:= nil orelse Ok3 =:= []) of
                                                true -> {values, nil, Res};
                                                false ->
                                                    {values, Ok4, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                    case (Ok4 =:= nil orelse Ok4 =:= []) of
                                                        true -> {values, nil, Nenv};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                                    end
                                            end
                                    end
                            end
                    end
            end;
            AlCase_2 when AlCase_2 =:= 'l.add.ovf'; AlCase_2 =:= 'l.sub.ovf'; AlCase_2 =:= 'l.mul.ovf'; AlCase_2 =:= 'l.add.c'; AlCase_2 =:= 'l.sub.c' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Ok1_1, Ia_1} = xaire_req_int(al_nth(0, Vals_1), op),
                            case (Ok1_1 =:= nil orelse Ok1_1 =:= []) of
                                true -> {values, nil, Ia_1};
                                false ->
                                    {values, Ok2_1, Ib_1} = xaire_req_int(al_nth(1, Vals_1), op),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> {values, nil, Ib_1};
                                        false ->
                                            {values, Ok3_1, Res_1} = xaire_eval_l_ovf(op, Ia_1, Ib_1),
                                            case (Ok3_1 =:= nil orelse Ok3_1 =:= []) of
                                                true -> {values, nil, Res_1};
                                                false ->
                                                    {values, Ok4_1, Nenv_1} = xaire_bind_dsts_loop(dsts, Res_1, env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                                    case (Ok4_1 =:= nil orelse Ok4_1 =:= []) of
                                                        true -> {values, nil, Nenv_1};
                                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                                    end
                                            end
                                    end
                            end
                    end
            end;
            AlCase_3 when AlCase_3 =:= 'l.not'; AlCase_3 =:= 'l.neg'; AlCase_3 =:= 'l.popcnt'; AlCase_3 =:= 'l.clz'; AlCase_3 =:= 'l.ctz'; AlCase_3 =:= 'l.bswap' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 1 arg")]};
                false ->
                    W_1 = case (is_list(dsts) andalso dsts =/= []) of
                        true -> xaire_type_bits(al_nth(1, al_car(dsts)));
                        false -> 64
                    end,
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Ok1_2, A} = xaire_req_int(al_nth(0, Vals_2), op),
                            case (Ok1_2 =:= nil orelse Ok1_2 =:= []) of
                                true -> {values, nil, A};
                                false ->
                                    Rv = case (op =:= "l.not") of
                                        true -> xaire_int_wrap(xaire_u64_not(A, W_1), W_1);
                                        false -> case (op =:= "l.neg") of
                                            true -> xaire_int_wrap((0 - A), W_1);
                                            false -> case (op =:= "l.popcnt") of
                                                true -> xaire_popcnt(A, W_1);
                                                false -> case (op =:= "l.clz") of
                                                    true -> xaire_clz64(A);
                                                    false -> case (op =:= "l.ctz") of
                                                        true -> xaire_ctz64(A);
                                                        false -> xaire_bswap(A, W_1)
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    Res_2 = xaire_mk_int_typed(
                                        Rv,
                                        case (is_list(dsts) andalso dsts =/= []) of
                                            true -> al_nth(1, al_car(dsts));
                                            false -> "i64"
                                        end
                                    ),
                                    {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [Res_2], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                        true -> {values, nil, Nenv_2};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                    end
                            end
                    end
            end;
            AlCase_4 when AlCase_4 =:= 'l.eq'; AlCase_4 =:= 'l.ne'; AlCase_4 =:= 'l.lt'; AlCase_4 =:= 'l.le'; AlCase_4 =:= 'l.gt'; AlCase_4 =:= 'l.ge'; AlCase_4 =:= 'l.ult'; AlCase_4 =:= 'l.ule'; AlCase_4 =:= 'l.ugt'; AlCase_4 =:= 'l.uge' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 2 args")]};
                false ->
                    {values, Ok_3, Vals_3} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_3};
                        false ->
                            {values, Ok1_3, Ia_2} = xaire_req_int(al_nth(0, Vals_3), op),
                            case (Ok1_3 =:= nil orelse Ok1_3 =:= []) of
                                true -> {values, nil, Ia_2};
                                false ->
                                    {values, Ok2_3, Ib_2} = xaire_req_int(al_nth(1, Vals_3), op),
                                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                                        true -> {values, nil, Ib_2};
                                        false ->
                                            Res_3 = xaire_eval_l_cmp(op, Ia_2, Ib_2),
                                            {values, Ok3_2, Nenv_3} = xaire_bind_dsts_loop(dsts, [Res_3], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok3_2 =:= nil orelse Ok3_2 =:= []) of
                                                true -> {values, nil, Nenv_3};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                                            end
                                    end
                            end
                    end
            end;
            'l.select' -> case (xaire_list_len(args) < 3) of
                true -> {values, nil, [trap, "arity", "l.select expects 3 args"]};
                false ->
                    {values, Ok_4, Vals_4} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                        true -> {values, nil, Vals_4};
                        false ->
                            Res_4 = case al_truthy(xaire_b1_true_p(al_nth(0, Vals_4))) of
                                true -> al_nth(1, Vals_4);
                                false -> al_nth(2, Vals_4)
                            end,
                            {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [Res_4], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                true -> {values, nil, Nenv_4};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                            end
                    end
            end;
            AlCase_5 when AlCase_5 =:= 'l.zext'; AlCase_5 =:= 'l.sext'; AlCase_5 =:= 'l.trunc' -> Dty = case (is_list(dsts) andalso dsts =/= []) of
                true -> al_nth(1, al_car(dsts));
                false -> "i64"
            end,
            Mr = xaire_extract_mty_and_rest(args, Dty),
            Mty = al_car(Mr),
            Rem = al_cdr(Mr),
            case (xaire_list_len(Rem) < 1) of
                true -> {values, nil, [trap, "arity", (op ++ " expects 1 operand")]};
                false ->
                    Sty = xaire_op_val_type(al_car(Rem), vt),
                    {values, Ok_5, Vals_5} = xaire_eval_ops(Rem, env, mdata, vt),
                    case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                        true -> {values, nil, Vals_5};
                        false ->
                            {values, Ok1_4, Raw} = xaire_req_int(al_nth(0, Vals_5), op),
                            case (Ok1_4 =:= nil orelse Ok1_4 =:= []) of
                                true -> {values, nil, Raw};
                                false ->
                                    Sw = xaire_type_bits(Sty),
                                    Dw = xaire_type_bits(Mty),
                                    Rv_1 = case (op =:= "l.zext") of
                                        true -> xaire_int_wrap(xaire_uwrap(Raw, Sw), Dw);
                                        false -> case (op =:= "l.sext") of
                                            true -> xaire_int_wrap(xaire_int_wrap(Raw, Sw), Dw);
                                            false -> xaire_int_wrap(xaire_uwrap(Raw, Dw), Dw)
                                        end
                                    end,
                                    Res_5 = xaire_mk_int_typed(Rv_1, Mty),
                                    {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, [Res_5], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                        true -> {values, nil, Nenv_5};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                    end
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-L `l.bitcast`, `l.val.bits` tagged-word hashing, `l.fix.word` and the float arithmetic/conversion ops.
% local
% !caps: (!io !try)
% -spec xaire_exec_l_conv(xaae_any_list(), xaae_state()) -> any().
xaire_exec_l_conv(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'l.bitcast' -> Dty = case (is_list(dsts) andalso dsts =/= []) of
                true -> al_nth(1, al_car(dsts));
                false -> "i64"
            end,
            Mr = xaire_extract_mty_and_rest(args, Dty),
            Mty = al_car(Mr),
            Rem = al_cdr(Mr),
            case (xaire_list_len(Rem) < 1) of
                true -> {values, nil, [trap, "arity", "l.bitcast expects 1 operand"]};
                false ->
                    Sty = xaire_op_val_type(al_car(Rem), vt),
                    {values, Ok, Vals} = xaire_eval_ops(Rem, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            V0 = al_nth(0, Vals),
                            {values, Okr, Res} = case ((Mty =:= "f64") andalso ((Sty =:= "i64") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-i64')))) of
                                true -> {values, Oki, Iv} = xaire_req_int(V0, op),
                                case (Oki =:= nil orelse Oki =:= []) of
                                    true -> {values, nil, Iv};
                                    false -> {values, true, xaire_mk_f64(xaire_bits_to_f64(Iv))}
                                end;
                                false -> case ((Mty =:= "i64") andalso ((Sty =:= "f64") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-f64')))) of
                                    true -> {values, Okf, Fv} = xaire_req_f64(V0, op),
                                    case (Okf =:= nil orelse Okf =:= []) of
                                        true -> {values, nil, Fv};
                                        false -> {values, true, xaire_mk_i64(xaire_f64_to_bits(Fv))}
                                    end;
                                    false -> case ((Mty =:= "f32") andalso ((Sty =:= "i32") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-i64')))) of
                                        true -> {values, Oki_1, Iv_1} = xaire_req_int(V0, op),
                                        case (Oki_1 =:= nil orelse Oki_1 =:= []) of
                                            true -> {values, nil, Iv_1};
                                            false -> {values, true, xaire_mk_f64(xaire_bits32_to_f64(Iv_1))}
                                        end;
                                        false -> case ((Mty =:= "i32") andalso ((Sty =:= "f32") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-f64')))) of
                                            true -> {values, Okf_1, Fv_1} = xaire_req_f64(V0, op),
                                            case (Okf_1 =:= nil orelse Okf_1 =:= []) of
                                                true -> {values, nil, Fv_1};
                                                false -> {values, true, xaire_mk_int_typed(xaire_f64_to_bits32(Fv_1), "i32")}
                                            end;
                                            false -> case ((Mty =:= "ptr") andalso ((Sty =:= "i64") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-i64')))) of
                                                true -> {values, Oki_2, Iv_2} = xaire_req_int(V0, op),
                                                case (Oki_2 =:= nil orelse Oki_2 =:= []) of
                                                    true -> {values, nil, Iv_2};
                                                    false -> {values, true, xaire_mk_ptr(Iv_2)}
                                                end;
                                                false -> case ((Mty =:= "i64") andalso ((Sty =:= "ptr") orelse al_truthy(xaire_tag_head_p(V0, 'xaire-ptr')))) of
                                                    true -> {values, Oki_3, Iv_3} = xaire_req_int(V0, op),
                                                    case (Oki_3 =:= nil orelse Oki_3 =:= []) of
                                                        true -> {values, nil, Iv_3};
                                                        false -> {values, true, xaire_mk_i64(Iv_3)}
                                                    end;
                                                    false -> case ((Mty =:= "i64") andalso ((Sty =:= "val") orelse (not al_truthy(xaire_raw_p(V0))))) of
                                                        true -> {values, Okd, Dv} = xaire_deref(V0, dgen),
                                                        case (Okd =:= nil orelse Okd =:= []) of
                                                            true -> {values, nil, Dv};
                                                            false -> {values, true, xaire_mk_i64(xaire_val_to_word64(Dv))}
                                                        end;
                                                        false -> case ((Mty =:= "val") andalso
                                                            ((Sty =:= "i64") orelse
                                                                al_truthy(xaire_tag_head_p(V0, 'xaire-i64')) orelse
                                                                al_truthy(xaire_tag_head_p(V0, 'xaire-ptr')))) of
                                                            true -> {values, Oki_4, Iv_4} = xaire_req_int(V0, op),
                                                            case (Oki_4 =:= nil orelse Oki_4 =:= []) of
                                                                true -> {values, nil, Iv_4};
                                                                false -> {values, true, xaire_word64_to_val(xaire_uwrap(Iv_4, 64))}
                                                            end;
                                                            false -> {values, true, V0}
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end,
                            case (Okr =:= nil orelse Okr =:= []) of
                                true -> {values, nil, Res};
                                false ->
                                    {values, Ok2, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, Nenv};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                    end
                            end
                    end
            end;
            'l.val.bits' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.val.bits expects 1 operand"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Okd_1, Dv_1} = xaire_deref(al_nth(0, Vals_1), dgen),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dv_1};
                                false ->
                                    W64 = case (al_truthy(xaire_tag_head_p(Dv_1, 'xaire-href')) orelse
                                        al_truthy(xaire_tag_head_p(Dv_1, 'xaire-ptr')) orelse
                                        al_truthy(xaire_tag_head_p(Dv_1, 'xaire-i64')) orelse
                                        al_truthy(xaire_tag_head_p(Dv_1, 'xaire-f64')) orelse
                                        al_truthy(xaire_tag_head_p(Dv_1, 'xaire-b1')) orelse
                                        (Dv_1 =:= nil orelse Dv_1 =:= []) orelse
                                        (Dv_1 =:= true) orelse
                                        al_truthy(xaire_fixnum_p(Dv_1))) of
                                        true -> xaire_val_to_word64(Dv_1);
                                        false -> case is_number(Dv_1) of
                                            true -> ((xaire_str_hash56(("B:" ++ al_str(Dv_1))) * 8) + 6);
                                            false -> case is_atom(Dv_1) of
                                                true -> ((xaire_str_hash56(("S:" ++ al_str(Dv_1))) * 8) + 3);
                                                false -> case is_list(Dv_1) of
                                                    true -> ((xaire_str_hash56(("T:" ++ Dv_1)) * 8) + 2);
                                                    false -> case al_truthy(xaire_tag_head_p(Dv_1, 'xaire-clo')) of
                                                        true -> ((xaire_str_hash56(("C:" ++ format_sexp(Dv_1))) * 8) + 4);
                                                        false -> case al_truthy(xaire_tag_head_p(Dv_1, 'xaire-hamt-fallback')) of
                                                            true -> 341;
                                                            false -> case is_float(Dv_1) of
                                                                true -> ((xaire_str_hash56(("F:" ++ al_str(xaire_f64_to_bits(Dv_1)))) * 8) + 5);
                                                                false -> case ((is_list(Dv_1) andalso Dv_1 =/= []) andalso
                                                                    (not al_truthy(xaire_raw_p(Dv_1))) andalso
                                                                    (not al_truthy(xaire_special_val_p(Dv_1)))) of
                                                                    true -> ((xaire_str_hash56(("P:" ++ xaire_format_val(Dv_1))) * 8) + 1);
                                                                    false -> {values, Okt, Tg} = xaire_val_tag(Dv_1, dgen, mem),
                                                                    case (al_truthy(Okt) andalso is_number(Tg) andalso (Tg >= 1) andalso (Tg =< 6)) of
                                                                        true -> ((xaire_str_hash56(("V:" ++ xaire_format_val(Dv_1))) * 8) + Tg);
                                                                        false -> 0
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end,
                                    {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [xaire_mk_i64(W64)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                                        true -> {values, nil, Nenv_1};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
                                    end
                            end
                    end
            end;
            'l.fix.word' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.fix.word expects 1 operand"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Oki_5, W} = xaire_req_int(al_nth(0, Vals_2), op),
                            case (Oki_5 =:= nil orelse Oki_5 =:= []) of
                                true -> {values, nil, W};
                                false ->
                                    {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [xaire_fix_word_to_val(W)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                                        true -> {values, nil, Nenv_2};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                                    end
                            end
                    end
            end;
            AlCase_1 when AlCase_1 =:= 'l.fadd'; AlCase_1 =:= 'l.fsub'; AlCase_1 =:= 'l.fmul'; AlCase_1 =:= 'l.fdiv'; AlCase_1 =:= 'l.fsqrt'; AlCase_1 =:= 'l.ffloor'; AlCase_1 =:= 'l.fceil'; AlCase_1 =:= 'l.ftrunc'; AlCase_1 =:= 'l.fma'; AlCase_1 =:= 'l.fmsub'; AlCase_1 =:= 'l.fmin'; AlCase_1 =:= 'l.fmax'; AlCase_1 =:= 'l.cvt.i64.f64'; AlCase_1 =:= 'l.cvt.f64.i64'; AlCase_1 =:= 'l.cvt.f32.f64'; AlCase_1 =:= 'l.cvt.f64.f32'; AlCase_1 =:= 'l.f16.widen'; AlCase_1 =:= 'l.f16.narrow' -> D0ty = case (is_list(dsts) andalso dsts =/= []) of
                true -> al_nth(1, al_car(dsts));
                false -> "f64"
            end,
            {values, Ok_3, Vals_3} = xaire_eval_ops(args, env, mdata, vt),
            case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                true -> {values, nil, Vals_3};
                false ->
                    {values, Ok3, Res_1} = xaire_eval_l_float(op, Vals_3, D0ty),
                    case (Ok3 =:= nil orelse Ok3 =:= []) of
                        true -> {values, nil, Res_1};
                        false ->
                            {values, Ok4, Nenv_3} = xaire_bind_dsts_loop(dsts, [Res_1], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                            case (Ok4 =:= nil orelse Ok4 =:= []) of
                                true -> {values, nil, Nenv_3};
                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-L float compare, cycle counter, closure self, CPU feature probe and raw pointer/word conversions.
% local
% !caps: (!io !try)
% -spec xaire_exec_l_word(xaae_any_list(), xaae_state()) -> any().
xaire_exec_l_word(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'l.fcmp' -> HasP = ((is_list(args) andalso args =/= []) andalso (al_car(al_car(args)) =:= 'imm-sym')),
            Pred = case al_truthy(HasP) of
                true -> al_nth(1, al_car(args));
                false -> "eq"
            end,
            Rem = case al_truthy(HasP) of
                true -> al_cdr(args);
                false -> args
            end,
            case (xaire_list_len(Rem) < 2) of
                true -> {values, nil, [trap, "arity", "l.fcmp expects 2 float args"]};
                false ->
                    {values, Ok, Vals} = xaire_eval_ops(Rem, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Ok1, Fa} = xaire_req_f64(al_nth(0, Vals), op),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> {values, nil, Fa};
                                false ->
                                    {values, Ok2, Fb} = xaire_req_f64(al_nth(1, Vals), op),
                                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                                        true -> {values, nil, Fb};
                                        false ->
                                            Res = xaire_mk_b1(xaire_fcmp(Pred, Fa, Fb)),
                                            {values, Ok3, Nenv} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok3 =:= nil orelse Ok3 =:= []) of
                                                true -> {values, nil, Nenv};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
                                            end
                                    end
                            end
                    end
            end;
            'l.cycles' -> {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(
                dsts,
                [xaire_mk_i64(xaire_st_cyc(St))],
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at(fn, 1)
            ),
            case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                true -> {values, nil, Nenv_1};
                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
            end;
            'l.clo.self' -> Cclo = xaire_st_cur_clo(St),
            case (Cclo =:= nil orelse Cclo =:= []) of
                true -> {values, nil, [trap, "type", "l.clo.self called outside closure invocation"]};
                false ->
                    {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [Cclo], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                    case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                        true -> {values, nil, Nenv_2};
                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
                    end
            end;
            'l.cpu.has' -> case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
                true -> {values, nil, [trap, "arity", "l.cpu.has expects feature name"]};
                false ->
                    Feat = al_nth(1, al_nth(0, args)),
                    {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(
                        dsts,
                        [xaire_mk_b1(xaire_cpu_has_p(Feat))],
                        env,
                        facts,
                        chkf,
                        dgen,
                        mem,
                        al_at(fn, 1)
                    ),
                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                        true -> {values, nil, Nenv_3};
                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                    end
            end;
            'l.ptr.to.i64' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.ptr.to.i64 expects 1 operand"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Oki, Iv} = xaire_req_int(al_nth(0, Vals_1), op),
                            case (Oki =:= nil orelse Oki =:= []) of
                                true -> {values, nil, Iv};
                                false ->
                                    {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [xaire_mk_i64(Iv)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                        true -> {values, nil, Nenv_4};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_4)}
                                    end
                            end
                    end
            end;
            'l.i64.to.ptr' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.i64.to.ptr expects 1 operand"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Oki_1, Iv_1} = xaire_req_int(al_nth(0, Vals_2), op),
                            case (Oki_1 =:= nil orelse Oki_1 =:= []) of
                                true -> {values, nil, Iv_1};
                                false ->
                                    {values, Ok2_5, Nenv_5} = xaire_bind_dsts_loop(dsts, [xaire_mk_ptr(Iv_1)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                    case (Ok2_5 =:= nil orelse Ok2_5 =:= []) of
                                        true -> {values, nil, Nenv_5};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_5)}
                                    end
                            end
                    end
            end;
            'l.ptr.add' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "l.ptr.add expects 2 operands"]};
                false ->
                    {values, Ok_3, Vals_3} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_3};
                        false ->
                            {values, Okb, B} = xaire_req_int(al_nth(0, Vals_3), op),
                            case (Okb =:= nil orelse Okb =:= []) of
                                true -> {values, nil, B};
                                false ->
                                    {values, Oko, Off} = xaire_req_int(al_nth(1, Vals_3), op),
                                    case (Oko =:= nil orelse Oko =:= []) of
                                        true -> {values, nil, Off};
                                        false ->
                                            {values, Ok2_6, Nenv_6} = xaire_bind_dsts_loop(dsts, [xaire_mk_ptr((B + Off))], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                                            case (Ok2_6 =:= nil orelse Ok2_6 =:= []) of
                                                true -> {values, nil, Nenv_6};
                                                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_6)}
                                            end
                                    end
                            end
                    end
            end;
            'l.val.from.i64' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.val.from.i64 expects 1 operand"]};
                false ->
                    {values, Ok_4, Vals_4} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                        true -> {values, nil, Vals_4};
                        false ->
                            {values, Oki_2, W} = xaire_req_int(al_nth(0, Vals_4), op),
                            case (Oki_2 =:= nil orelse Oki_2 =:= []) of
                                true -> {values, nil, W};
                                false ->
                                    {values, Ok2_7, Nenv_7} = xaire_bind_dsts_loop(
                                        dsts,
                                        [xaire_word64_to_val(xaire_uwrap(W, 64))],
                                        env,
                                        facts,
                                        chkf,
                                        dgen,
                                        mem,
                                        al_at(fn, 1)
                                    ),
                                    case (Ok2_7 =:= nil orelse Ok2_7 =:= []) of
                                        true -> {values, nil, Nenv_7};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_7)}
                                    end
                            end
                    end
            end;
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% AIR-L heap pointer/limit and frame pointer access, symbol addresses, `l.alloca`, icache flush,
%% fences and the trapping `l.sys`.
% local
% !caps: (!io !try)
% -spec xaire_exec_l_rt(xaae_any_list(), xaae_state()) -> any().
xaire_exec_l_rt(Inst, St) ->
    xaire_with_inst_ctx(
        [case al_car(Inst) of
            'l.hp.get' -> {values, Ok2, Nenv} = xaire_bind_dsts_loop(
                dsts,
                [xaire_mk_i64(xaire_st_hp(St))],
                env,
                facts,
                chkf,
                dgen,
                mem,
                al_at(fn, 1)
            ),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true -> {values, nil, Nenv};
                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv)}
            end;
            'l.hp.set' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.hp.set expects 1 operand"]};
                false ->
                    {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Vals};
                        false ->
                            {values, Oki, Nhp} = xaire_req_int(al_nth(0, Vals), op),
                            case (Oki =:= nil orelse Oki =:= []) of
                                true -> {values, nil, Nhp};
                                false ->
                                    {values, true, xaire_st_with_mem(
            St,
            al_wrap((pc + 1)),
            env,
            xaire_st_agen(St),
            mem,
            xaire_uwrap(Nhp, 64),
            xaire_st_tc(St),
            1,
            xaire_st_asize(St)
        )}
                            end
                    end
            end;
            'l.hl.get' -> Tc = xaire_st_tc(St),
            Hl0 = maps:get(-1, Tc, nil),
            Hl = case is_number(Hl0) of
                true -> Hl0;
                false ->
                    Ne = maps:get(24, Tc, nil),
                    case is_number(Ne) of
                        true -> Ne;
                        false -> 268500992
                    end
            end,
            {values, Ok2_1, Nenv_1} = xaire_bind_dsts_loop(dsts, [xaire_mk_i64(Hl)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
            case (Ok2_1 =:= nil orelse Ok2_1 =:= []) of
                true -> {values, nil, Nenv_1};
                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_1)}
            end;
            'l.hl.set' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.hl.set expects 1 operand"]};
                false ->
                    {values, Ok_1, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, Vals_1};
                        false ->
                            {values, Oki_1, Nhl} = xaire_req_int(al_nth(0, Vals_1), op),
                            case (Oki_1 =:= nil orelse Oki_1 =:= []) of
                                true -> {values, nil, Nhl};
                                false ->
                                    Ntc = al_put(xaire_st_tc(St), -1, xaire_uwrap(Nhl, 64)),
                                    {values, true, xaire_st_with_mem(
            St,
            al_wrap((pc + 1)),
            env,
            xaire_st_agen(St),
            mem,
            xaire_st_hp(St),
            Ntc,
            1,
            xaire_st_asize(St)
        )}
                            end
                    end
            end;
            'l.fp.get' -> Fp = (140737488355328 - ((1 + xaire_st_cfid(St)) * 64)),
            {values, Ok2_2, Nenv_2} = xaire_bind_dsts_loop(dsts, [xaire_mk_i64(Fp)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
            case (Ok2_2 =:= nil orelse Ok2_2 =:= []) of
                true -> {values, nil, Nenv_2};
                false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_2)}
            end;
            'l.sym.addr' -> case ((xaire_list_len(args) < 1) orelse
                (not (al_car(al_nth(0, args)) =:= 'imm-sym')) orelse
                (not is_list(al_nth(1, al_nth(0, args))))) of
                true -> {values, nil, [trap, "arity", "l.sym.addr expects (sym LABEL)"]};
                false ->
                    Sname = al_nth(1, al_nth(0, args)),
                    Addr = (4194304 + (xaire_str_hash56(("SYM:" ++ Sname)) * 8)),
                    {values, Ok2_3, Nenv_3} = xaire_bind_dsts_loop(dsts, [xaire_mk_i64(Addr)], env, facts, chkf, dgen, mem, al_at(fn, 1)),
                    case (Ok2_3 =:= nil orelse Ok2_3 =:= []) of
                        true -> {values, nil, Nenv_3};
                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), Nenv_3)}
                    end
            end;
            'l.alloca' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "l.alloca expects 1 operand"]};
                false ->
                    A0 = al_nth(0, args),
                    case (not (al_car(A0) =:= 'imm-i')) of
                        true -> {values, nil, [trap, "type", "l.alloca expects immediate integer size"]};
                        false ->
                            Sz = al_nth(1, A0),
                            case ((not is_number(Sz)) orelse is_float(Sz) orelse (Sz < 1) orelse (Sz > 65536)) of
                                true -> {values, nil, [trap, "bounds", "l.alloca size must be in 1..65536"]};
                                false -> case ((xaire_st_fuel(St) - 1) < 0) of
                                    true -> {values, nil, [trap, "fuel", "l.alloca fuel limit exhausted"]};
                                    false -> Asz = (al_div((Sz + 15), 16) * 16),
                                    Tc_1 = xaire_st_tc(St),
                                    Base = al_map_get_or(Tc_1, -2, 536870912),
                                    Nsp = (Base + Asz),
                                    M1 = xaire_zero_mem_loop(mem, Base, 0, Asz),
                                    Ntc_1 = al_put(Tc_1, -2, Nsp),
                                    Res = xaire_mk_ptr(Base),
                                    {values, Ok2_4, Nenv_4} = xaire_bind_dsts_loop(dsts, [Res], env, facts, chkf, dgen, M1, al_at(fn, 1)),
                                    case (Ok2_4 =:= nil orelse Ok2_4 =:= []) of
                                        true -> {values, nil, Nenv_4};
                                        false ->
                                            {values, true, xaire_st_with_mem(
            St,
            al_wrap((pc + 1)),
            Nenv_4,
            xaire_st_agen(St),
            M1,
            xaire_st_hp(St),
            Ntc_1,
            1,
            xaire_st_asize(St)
        )}
                                    end
                                end
                            end
                    end
            end;
            'l.icache.flush' -> case (xaire_list_len(args) < 2) of
                true -> {values, nil, [trap, "arity", "l.icache.flush expects 2 operands"]};
                false ->
                    {values, Ok_2, Vals_2} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                        true -> {values, nil, Vals_2};
                        false ->
                            {values, Ok0, _B} = xaire_req_int(al_nth(0, Vals_2), op),
                            case (Ok0 =:= nil orelse Ok0 =:= []) of
                                true -> {values, nil, _B};
                                false ->
                                    {values, Ok1, _L} = xaire_req_int(al_nth(1, Vals_2), op),
                                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                                        true -> {values, nil, _L};
                                        false -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), env)}
                                    end
                            end
                    end
            end;
            AlCase_1 when AlCase_1 =:= 'l.fence'; AlCase_1 =:= 'l.spin-hint' -> {values, true, xaire_st_with_pc(St, fn, blk, al_wrap((pc + 1)), env)};
            'l.sys' -> Sname_1 = case ((is_list(args) andalso args =/= []) andalso is_list(al_nth(1, al_nth(0, args)))) of
                true -> al_nth(1, al_nth(0, args));
                false -> ""
            end,
            {values, nil, [trap, "cap", ("l.sys syscall not permitted in interpreter: " ++ Sname_1)]};
            _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ op)]}
        end]
    ).

%% Main instruction dispatcher: routes one AIR-H or AIR-L non-terminator instruction to its opcode-group
%% handler, returning updated state or a trap (unknown opcodes trap as `user`).
% local
% !caps: (!io !try)
% -spec xaire_exec_inst(xaae_any_list(), xaae_state()) -> any().
xaire_exec_inst(Inst, St) ->
    case al_car(Inst) of
        AlCase_1 when AlCase_1 =:= 'h.const'; AlCase_1 =:= 'h.null?'; AlCase_1 =:= 'h.is'; AlCase_1 =:= 'h.check'; AlCase_1 =:= 'h.refine' -> xaire_exec_h_pred(Inst, St);
        AlCase_2 when AlCase_2 =:= 'h.add'; AlCase_2 =:= 'h.sub'; AlCase_2 =:= 'h.mul'; AlCase_2 =:= 'h.div'; AlCase_2 =:= 'h.mod'; AlCase_2 =:= 'h.fx.add'; AlCase_2 =:= 'h.fx.sub'; AlCase_2 =:= 'h.fx.mul'; AlCase_2 =:= 'h.fx.div'; AlCase_2 =:= 'h.fx.mod'; AlCase_2 =:= 'h.fx.and'; AlCase_2 =:= 'h.fx.or'; AlCase_2 =:= 'h.fx.xor'; AlCase_2 =:= 'h.fx.shl'; AlCase_2 =:= 'h.fx.shr'; AlCase_2 =:= 'h.lt'; AlCase_2 =:= 'h.le'; AlCase_2 =:= 'h.gt'; AlCase_2 =:= 'h.ge'; AlCase_2 =:= 'h.num.eq'; AlCase_2 =:= 'h.fx.eq'; AlCase_2 =:= 'h.fx.lt'; AlCase_2 =:= 'h.fx.le'; AlCase_2 =:= 'h.fx.gt'; AlCase_2 =:= 'h.fx.ge'; AlCase_2 =:= 'h.eq'; AlCase_2 =:= 'h.ne'; AlCase_2 =:= 'h.equal'; AlCase_2 =:= 'h.f64.box'; AlCase_2 =:= 'h.f64.unbox'; AlCase_2 =:= 'h.cons'; AlCase_2 =:= 'h.car'; AlCase_2 =:= 'h.cdr' -> xaire_exec_h_arith(Inst, St);
        AlCase_3 when AlCase_3 =:= 'h.vec.new'; AlCase_3 =:= 'h.vec.len'; AlCase_3 =:= 'h.vec.ref' -> xaire_exec_h_vec(Inst, St);
        AlCase_4 when AlCase_4 =:= 'h.vec.set'; AlCase_4 =:= 'h.vec.set.reuse'; AlCase_4 =:= 'h.str.len'; AlCase_4 =:= 'h.str.byte'; AlCase_4 =:= 'h.str.cat' -> xaire_exec_h_vec_set_str(Inst, St);
        AlCase_5 when AlCase_5 =:= 'h.map.get'; AlCase_5 =:= 'h.map.put'; AlCase_5 =:= 'h.map.put.reuse'; AlCase_5 =:= 'h.rev.reuse'; AlCase_5 =:= 'h.struct.new'; AlCase_5 =:= 'h.struct.get'; AlCase_5 =:= 'h.clo.new' -> xaire_exec_h_map_struct(Inst, St);
        AlCase_6 when AlCase_6 =:= 'h.catch.enter'; AlCase_6 =:= 'h.catch.exit'; AlCase_6 =:= 'h.arena.enter'; AlCase_6 =:= 'h.arena.exit'; AlCase_6 =:= 'h.fuel' -> xaire_exec_h_region(Inst, St);
        AlCase_7 when AlCase_7 =:= 'h.case'; AlCase_7 =:= call; AlCase_7 =:= 'call.u'; AlCase_7 =:= 'call.clo'; AlCase_7 =:= 'call.ext'; AlCase_7 =:= 'call.ext.raw'; AlCase_7 =:= 'call.rt'; AlCase_7 =:= 'h.mv.call' -> xaire_exec_h_calls(Inst, St);
        AlCase_8 when AlCase_8 =:= 'l.add'; AlCase_8 =:= 'l.sub'; AlCase_8 =:= 'l.mul'; AlCase_8 =:= 'l.and'; AlCase_8 =:= 'l.or'; AlCase_8 =:= 'l.xor'; AlCase_8 =:= 'l.shl'; AlCase_8 =:= 'l.shr'; AlCase_8 =:= 'l.sar'; AlCase_8 =:= 'l.sdiv'; AlCase_8 =:= 'l.udiv'; AlCase_8 =:= 'l.srem'; AlCase_8 =:= 'l.urem'; AlCase_8 =:= 'l.mulh'; AlCase_8 =:= 'l.umulh'; AlCase_8 =:= 'l.rotr32'; AlCase_8 =:= 'l.add.ovf'; AlCase_8 =:= 'l.sub.ovf'; AlCase_8 =:= 'l.mul.ovf'; AlCase_8 =:= 'l.add.c'; AlCase_8 =:= 'l.sub.c'; AlCase_8 =:= 'l.not'; AlCase_8 =:= 'l.neg'; AlCase_8 =:= 'l.popcnt'; AlCase_8 =:= 'l.clz'; AlCase_8 =:= 'l.ctz'; AlCase_8 =:= 'l.bswap'; AlCase_8 =:= 'l.eq'; AlCase_8 =:= 'l.ne'; AlCase_8 =:= 'l.lt'; AlCase_8 =:= 'l.le'; AlCase_8 =:= 'l.gt'; AlCase_8 =:= 'l.ge'; AlCase_8 =:= 'l.ult'; AlCase_8 =:= 'l.ule'; AlCase_8 =:= 'l.ugt'; AlCase_8 =:= 'l.uge'; AlCase_8 =:= 'l.select'; AlCase_8 =:= 'l.zext'; AlCase_8 =:= 'l.sext'; AlCase_8 =:= 'l.trunc' -> xaire_exec_l_int(Inst, St);
        AlCase_9 when AlCase_9 =:= 'l.bitcast'; AlCase_9 =:= 'l.val.bits'; AlCase_9 =:= 'l.fix.word'; AlCase_9 =:= 'l.fadd'; AlCase_9 =:= 'l.fsub'; AlCase_9 =:= 'l.fmul'; AlCase_9 =:= 'l.fdiv'; AlCase_9 =:= 'l.fsqrt'; AlCase_9 =:= 'l.ffloor'; AlCase_9 =:= 'l.fceil'; AlCase_9 =:= 'l.ftrunc'; AlCase_9 =:= 'l.fma'; AlCase_9 =:= 'l.fmsub'; AlCase_9 =:= 'l.fmin'; AlCase_9 =:= 'l.fmax'; AlCase_9 =:= 'l.cvt.i64.f64'; AlCase_9 =:= 'l.cvt.f64.i64'; AlCase_9 =:= 'l.cvt.f32.f64'; AlCase_9 =:= 'l.cvt.f64.f32'; AlCase_9 =:= 'l.f16.widen'; AlCase_9 =:= 'l.f16.narrow' -> xaire_exec_l_conv(Inst, St);
        AlCase_10 when AlCase_10 =:= 'l.fcmp'; AlCase_10 =:= 'l.cycles'; AlCase_10 =:= 'l.clo.self'; AlCase_10 =:= 'l.cpu.has'; AlCase_10 =:= 'l.ptr.to.i64'; AlCase_10 =:= 'l.i64.to.ptr'; AlCase_10 =:= 'l.ptr.add'; AlCase_10 =:= 'l.val.from.i64' -> xaire_exec_l_word(Inst, St);
        AlCase_11 when AlCase_11 =:= 'l.hp.get'; AlCase_11 =:= 'l.hp.set'; AlCase_11 =:= 'l.hl.get'; AlCase_11 =:= 'l.hl.set'; AlCase_11 =:= 'l.fp.get'; AlCase_11 =:= 'l.sym.addr'; AlCase_11 =:= 'l.alloca'; AlCase_11 =:= 'l.icache.flush'; AlCase_11 =:= 'l.fence'; AlCase_11 =:= 'l.spin-hint'; AlCase_11 =:= 'l.sys' -> xaire_exec_l_rt(Inst, St);
        AlCase_12 when AlCase_12 =:= 'l.alloc'; AlCase_12 =:= 'l.alloc.fill'; AlCase_12 =:= 'l.tag'; AlCase_12 =:= 'l.addr'; AlCase_12 =:= 'l.load'; AlCase_12 =:= 'l.load.imm'; AlCase_12 =:= 'l.load.vol'; AlCase_12 =:= 'l.store'; AlCase_12 =:= 'l.store.vol'; AlCase_12 =:= 'l.loadx'; AlCase_12 =:= 'l.storex'; AlCase_12 =:= 'l.store.wb'; AlCase_12 =:= 'l.memcpy'; AlCase_12 =:= 'l.memset'; AlCase_12 =:= 'l.tc.load'; AlCase_12 =:= 'l.tc.store'; AlCase_12 =:= 'l.load.acq'; AlCase_12 =:= 'l.load.sc'; AlCase_12 =:= 'l.store.rel'; AlCase_12 =:= 'l.store.sc'; AlCase_12 =:= 'l.cas'; AlCase_12 =:= 'l.xchg'; AlCase_12 =:= 'l.xadd' -> xaire_eval_l_mem(Inst, St);
        AlCase_13 when AlCase_13 =:= 'v.load'; AlCase_13 =:= 'v.store'; AlCase_13 =:= 'v.add'; AlCase_13 =:= 'v.sub'; AlCase_13 =:= 'v.mul'; AlCase_13 =:= 'v.div'; AlCase_13 =:= 'v.sqrt'; AlCase_13 =:= 'v.min'; AlCase_13 =:= 'v.max'; AlCase_13 =:= 'v.fma'; AlCase_13 =:= 'v.sdot'; AlCase_13 =:= 'v.f16.widen'; AlCase_13 =:= 'v.f16.narrow'; AlCase_13 =:= 'v.broadcast'; AlCase_13 =:= 'v.cmpeq'; AlCase_13 =:= 'v.cmpgt'; AlCase_13 =:= 'v.movemask'; AlCase_13 =:= 'v.reduce'; AlCase_13 =:= 'v.or'; AlCase_13 =:= 'v.and'; AlCase_13 =:= 'v.xor'; AlCase_13 =:= 'v.widen'; AlCase_13 =:= 'v.extract'; AlCase_13 =:= 'v.zeroupper' -> xaire_eval_simd(Inst, St);
        _ -> {values, nil, [trap, "user", ("unsupported instruction: " ++ al_nth(2, Inst))]}
    end.

%% Truncates excess multi-value results or pads missing slots with `nil` to match an exact target arity.
% -spec xaire_fit_mv_vals(xaae_any_list(), integer(), xaae_any_list()) -> xaae_any_list().
xaire_fit_mv_vals(Xs, N, Acc) ->
    case (N =< 0) of
        true -> lists:reverse(Acc);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> xaire_fit_mv_vals(nil, (N - 1), al_cons(nil, Acc));
            false -> xaire_fit_mv_vals(al_cdr(Xs), (N - 1), al_cons(al_car(Xs), Acc))
        end
    end.

%% Pops any arenas owned by a returning call frame and marks their generations dead in `dead-gens`.
% -spec xaire_drop_arenas_for_frame(xaae_arena_stack(), xaae_gen_set(), integer()) -> {xaae_arena_stack(), xaae_gen_set()}.
xaire_drop_arenas_for_frame(Astk, Dgen, Cfid) ->
    case ((is_list(Astk) andalso Astk =/= []) andalso (al_cdr(al_car(Astk)) == Cfid)) of
        true -> xaire_drop_arenas_for_frame(al_cdr(Astk), al_put(Dgen, al_car(al_car(Astk)), true), Cfid);
        false -> al_cons(Astk, Dgen)
    end.

%% Resolves a `catch-result-count` attribute (literal count, prior `call`, `handler`, or `join`) for exact MV propagation.
% -spec xaire_result_count_attr(xaae_any_list(), xaae_any_list(), xaae_env_map()) -> any().
xaire_result_count_attr(Attrs, Args, Env) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false ->
            A = al_car(Attrs),
            case (al_car(A) =:= "catch-result-count") of
                true ->
                    V = al_nth(1, A),
                    case (is_number(V) andalso (not is_float(V)) andalso (V >= 0) andalso (V =< 8)) of
                        true -> V;
                        false -> case ((V =:= "call") andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (al_car(al_car(Args)) =:= var)) of
                            true -> xaire_read_result_count(Env, 'xaire-call-results', al_nth(1, al_car(Args)));
                            false -> case ((is_list(V) andalso V =/= []) andalso al_pairp(al_cdr(V)) andalso is_list(al_nth(1, V))) of
                                true -> case (al_car(V) =:= "handler") of
                                    true -> xaire_read_result_count(Env, 'xaire-catch-results', al_nth(1, V));
                                    false -> case (al_car(V) =:= "join") of
                                        true -> xaire_read_result_count(Env, 'xaire-join-results', al_nth(1, V));
                                        false -> nil
                                    end
                                end;
                                false -> nil
                            end
                        end
                    end;
                false -> xaire_result_count_attr(al_cdr(Attrs), Args, Env)
            end
    end.

%% Slices a returned value list down to the dynamic result count when fewer values were produced than static slots.
% -spec xaire_take_result_count(xaae_any_list(), any()) -> xaae_any_list().
xaire_take_result_count(Vals, Count) ->
    N = xaire_list_len(Vals),
    case ((Count =:= nil orelse Count =:= []) orelse (Count >= N)) of
        true -> Vals;
        false -> xaire_fit_mv_vals(Vals, Count, nil)
    end.

%% Reads a `catch-result-handler` attribute on `ret` to forward the dynamic MV count delivered to that catch handler.
% -spec xaire_ret_result_count(xaae_any_list(), xaae_env_map()) -> any().
xaire_ret_result_count(Attrs, Env) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false ->
            A = al_car(Attrs),
            case (al_car(A) =:= "catch-result-handler") of
                true ->
                    Handler = al_nth(1, A),
                    case is_list(Handler) of
                        true -> xaire_read_result_count(Env, 'xaire-catch-results', Handler);
                        false -> nil
                    end;
                false -> xaire_ret_result_count(al_cdr(Attrs), Env)
            end
    end.

%% Binds the terminator operands and interpreter state fields shared by `xaire-exec-term` and
%% its extracted terminator handlers (expects `term` and `st` in scope).
% @macro
xaire_with_term_ctx(Body) ->
    (['let*'] ++ [[[op, [nth, 1, term]], [args, [nth, 2, term]], [fn, ['xaire-st-fn', st]], [env, ['xaire-st-env', st]], [vt, [at, fn, 6]], [dgen, ['xaire-st-dgen', st]], [mem, ['xaire-st-mem', st]], [chkf, ['xaire-st-chkf', st]], [mdata, ['xaire-st-data', st]], [fmap, ['xaire-st-fmap', st]]]] ++ Body).

%% `ret` terminator: forwards dynamic MV counts, applies frame return guards and resumes the
%% caller frame (dropping its catches and arenas) or finishes the program.
% local
% !caps: (!io !try)
% -spec xaire_term_ret(xaae_any_list(), xaae_state()) -> any().
xaire_term_ret(Term, St) ->
    xaire_with_term_ctx(
        [begin
            {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Vals};
                false ->
                    Attrs = al_nth(3, Term),
                    Count = case xaire_result_count_attr(Attrs, args, env) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xaire_ret_result_count(Attrs, env)
                    end,
                    Rvals = xaire_take_result_count(Vals, Count),
                    Cstk = xaire_st_cstk(St),
                    case (Cstk =:= nil orelse Cstk =:= []) of
                        true -> {values, nil, al_cons(done, xaire_reify_mem_list(Rvals, mem, dgen, nil))};
                        false ->
                            Fr = al_car(Cstk),
                            Rgs = al_nth(8, Fr),
                            case ((al_car(Fr) =:= 'try-frame') orelse (al_car(Fr) =:= 'fold-frame')) of
                                true -> xaire_return_rvals(Rvals, nil, true, St);
                                false ->
                                    {values, Okrg, Rvals1} = xaire_apply_frame_rgs(Rgs, Rvals, dgen, mem),
                                    case (Okrg =:= nil orelse Okrg =:= []) of
                                        true -> {values, nil, Rvals1};
                                        false -> case (al_car(Fr) =:= 'root-rg') of
                                            true -> {values, nil, al_cons(done, xaire_reify_mem_list(Rvals1, mem, dgen, nil))};
                                            false -> Rfn = al_nth(0, Fr),
                                            Rblk = al_nth(1, Fr),
                                            Rpc = al_nth(2, Fr),
                                            Renv = al_nth(3, Fr),
                                            Rdsts = al_nth(4, Fr),
                                            Rfid = al_nth(5, Fr),
                                            Rclo = al_nth(6, Fr),
                                            Nkstk = xaire_drop_catches_for_frame(xaire_st_kstk(St), Rfid),
                                            Ad = xaire_drop_arenas_for_frame(xaire_st_astk(St), dgen, xaire_st_cfid(St)),
                                            Nastk = al_car(Ad),
                                            Ndgen = al_cdr(Ad),
                                            Rins = al_at(al_at(Rblk, 3), al_wrap((Rpc - 1))),
                                            Rfacts = al_nth(4, Rins),
                                            {values, Ok2, Nenv} = case (Rdsts =:= nil orelse Rdsts =:= []) of
                                                true -> {values, true, Renv};
                                                false ->
                                                    xaire_bind_dsts_loop(
                                                        Rdsts,
                                                        case al_truthy(al_nth(7, Fr)) of
                                                            true -> xaire_fit_mv_vals(Rvals1, xaire_list_len(Rdsts), nil);
                                                            false -> Rvals1
                                                        end,
                                                        xaire_save_call_result_count(Rdsts, Rvals1, Renv),
                                                        Rfacts,
                                                        chkf,
                                                        Ndgen,
                                                        mem,
                                                        al_at(Rfn, 1)
                                                    )
                                            end,
                                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                                true -> {values, nil, Nenv};
                                                false ->
                                                    {values, true, al_vec([
            Rfn,
            Rblk,
            Rpc,
            Nenv,
            al_cdr(Cstk),
            Nkstk,
            Nastk,
            al_at(St, 7),
            Ndgen,
            al_at(St, 9),
            mem,
            al_at(St, 11),
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            Rfid,
            al_at(St, 20),
            Rclo
        ])}
                                            end
                                        end
                                    end
                            end
                    end
            end
        end]
    ).

%% `tailcall.rt` terminator: rejects tail calls inside active catch/arena regions, then
%% dispatches to a defined fn, closure helper or runtime routine in tail position.
% local
% !caps: (!io !try)
% -spec xaire_term_tailcall_rt(xaae_any_list(), xaae_state()) -> any().
xaire_term_tailcall_rt(Term, St) ->
    xaire_with_term_ctx(
        [case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
            true -> {values, nil, [trap, "arity", "tailcall.rt expects runtime fn"]};
            false ->
                Cfid = xaire_st_cfid(St),
                Kstk = xaire_st_kstk(St),
                Astk = xaire_st_astk(St),
                Rg = xaire_term_retguard(al_nth(3, Term)),
                case (((is_list(Kstk) andalso Kstk =/= []) andalso (al_nth(0, al_car(Kstk)) == Cfid)) orelse
                    ((is_list(Astk) andalso Astk =/= []) andalso (al_cdr(al_car(Astk)) == Cfid))) of
                    true -> {values, nil, [trap, "user", "tailcall.rt illegal inside active catch or arena region"]};
                    false ->
                        Rname = al_nth(1, al_nth(0, args)),
                        Cfn = maps:get(al_nth(1, al_nth(0, args)), fmap, nil),
                        St1 = xaire_push_tail_rg(Rg, St),
                        {values, Ok, Vals} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                        case (Ok =:= nil orelse Ok =:= []) of
                            true -> {values, nil, Vals};
                            false -> case (not (Cfn =:= nil orelse Cfn =:= [])) of
                                true -> xaire_exec_call(Cfn, Vals, nil, true, St1);
                                false -> case (Rname =:= "rt_b_funcall") of
                                    true -> case (xaire_list_len(Vals) < 1) of
                                        true -> {values, nil, [trap, "arity", "rt_b_funcall expects closure"]};
                                        false -> xaire_exec_clo_call(al_car(Vals), al_cdr(Vals), nil, true, St1)
                                    end;
                                    false -> case (Rname =:= "rt_b_apply") of
                                        true -> case (xaire_list_len(Vals) < 2) of
                                            true -> {values, nil, [trap, "arity", "rt_b_apply expects closure and args"]};
                                            false ->
                                                {values, Oka, Fargs} = xaire_flatten_apply_args(al_cdr(Vals), dgen, mem, nil),
                                                case (Oka =:= nil orelse Oka =:= []) of
                                                    true -> {values, nil, Fargs};
                                                    false -> xaire_exec_clo_call(al_car(Vals), Fargs, nil, true, St1)
                                                end
                                        end;
                                        false -> case (Rname =:= "rt_b_write_stdout") of
                                            true -> xaire_exec_write_stdout(Vals, nil, true, St1);
                                            false -> case (Rname =:= "rt_b_xa_try") of
                                                true -> xaire_exec_xa_try(Vals, nil, true, St1);
                                                false -> case (Rname =:= "rt_b_map_fold") of
                                                    true -> xaire_exec_map_fold(Vals, nil, true, St1);
                                                    false -> case (Rname =:= "rt_b_force") of
                                                        true -> xaire_exec_force(Vals, nil, true, St1);
                                                        false -> case ((Rname =:= "rt_b_vec_set") orelse (Rname =:= "rt_fbip_vec_set") orelse (Rname =:= "rt_b_put")) of
                                                            true -> xaire_exec_vec_set_or_put(Rname, Vals, nil, true, St1);
                                                            false -> {values, Okr, Rvals} = xaire_call_rt(Rname, Vals, St1),
                                                            case (Okr =:= nil orelse Okr =:= []) of
                                                                true -> {values, nil, Rvals};
                                                                false -> xaire_return_rvals(Rvals, nil, true, St1)
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end
                            end
                        end
                end
        end]
    ).

%% `h.catch-ret` terminator: unwinds calls and arenas to the innermost catch frame, evacuates
%% the values and enters its handler block with exact MV binding.
% local
% !caps: (!io !try)
% -spec xaire_term_catch_ret(xaae_any_list(), xaae_state()) -> any().
xaire_term_catch_ret(Term, St) ->
    xaire_with_term_ctx(
        [case al_null(xaire_st_kstk(St)) of
            true -> {values, nil, [trap, "user", "h.catch-ret with no active catch frame"]};
            false ->
                {values, Ok, Vals} = xaire_eval_ops(args, env, mdata, vt),
                case (Ok =:= nil orelse Ok =:= []) of
                    true -> {values, nil, Vals};
                    false ->
                        Rvals = xaire_take_result_count(Vals, xaire_result_count_attr(al_nth(3, Term), args, env)),
                        Cf = al_car(xaire_st_kstk(St)),
                        Nkstk = al_cdr(xaire_st_kstk(St)),
                        TargetFid = al_nth(0, Cf),
                        TargetFn = al_nth(1, Cf),
                        Hname = al_nth(2, Cf),
                        Senv = al_nth(3, Cf),
                        Sadepth = al_nth(4, Cf),
                        Extra = al_nth(5, Cf),
                        Sclo = al_nth(6, Cf),
                        Ncstk = xaire_unwind_cstk_to(xaire_st_cstk(St), TargetFid),
                        OuterAstk = xaire_unwind_arenas_to(xaire_st_astk(St), Sadepth, dgen),
                        Nastk = al_car(OuterAstk),
                        Ndgen = al_cdr(OuterAstk),
                        OuterGen = case (Nastk =:= nil orelse Nastk =:= []) of
                            true -> 0;
                            false -> al_car(al_car(Nastk))
                        end,
                        Evst = [mem, xaire_st_hp(St), xaire_st_agen(St), xaire_st_asize(St)],
                        {values, Oke, Eres} = xaire_evacuate_list(Rvals, dgen, OuterGen, Evst, nil),
                        case (Oke =:= nil orelse Oke =:= []) of
                            true -> {values, nil, Eres};
                            false ->
                                EvacVals = al_car(Eres),
                                Nev = al_cdr(Eres),
                                Nmem = al_nth(0, Nev),
                                Nhp = al_nth(1, Nev),
                                Nagen = al_nth(2, Nev),
                                Nasize = al_nth(3, Nev),
                                Hblk = maps:get(Hname, al_at(TargetFn, 4), nil),
                                case (Hblk =:= nil orelse Hblk =:= []) of
                                    true -> {values, nil, [trap, "user", ("catch handler block not found: " ++ Hname)]};
                                    false ->
                                        Hparams = al_at(Hblk, 2),
                                        Np = xaire_list_len(Hparams),
                                        Nv = xaire_list_len(EvacVals),
                                        Ne = xaire_list_len(Extra),
                                        Cand = case (Np == 0) of
                                            true -> nil;
                                            false -> case ((Ne > 0) andalso (Np == Nv)) of
                                                true -> EvacVals;
                                                false -> case (Ne > 0) of
                                                    true -> xaire_append(Extra, EvacVals);
                                                    false -> EvacVals
                                                end
                                            end
                                        end,
                                        BindVals = case (Np == 0) of
                                            true -> nil;
                                            false -> xaire_fit_mv_vals(Cand, Np, nil)
                                        end,
                                        Henv = xaire_save_result_count(Senv, 'xaire-catch-results', Hname, Nv),
                                        {values, Ok2, Nenv} = xaire_bind_params_loop(
                                            Hparams,
                                            BindVals,
                                            Henv,
                                            chkf,
                                            Ndgen,
                                            Nmem,
                                            (al_at(TargetFn, 1) ++ ":" ++ Hname)
                                        ),
                                        case (Ok2 =:= nil orelse Ok2 =:= []) of
                                            true -> {values, nil, Nenv};
                                            false ->
                                                {values, true, al_vec([
            TargetFn,
            Hblk,
            0,
            Nenv,
            Ncstk,
            Nkstk,
            Nastk,
            al_at(St, 7),
            Ndgen,
            Nagen,
            Nmem,
            Nhp,
            al_at(St, 12),
            (al_at(St, 13) - 1),
            (al_at(St, 14) + 1),
            mdata,
            fmap,
            chkf,
            al_at(St, 18),
            TargetFid,
            Nasize,
            Sclo
        ])}
                                        end
                                end
                        end
                end
        end]
    ).

%% Main terminator dispatcher for `jump`, `br`, `switch`, `tailcall`/`tailcall.clo`, `trap`, `h.case` and
%% `unreachable`, routing `ret`, `tailcall.rt` and `h.catch-ret` to their `xaire-term-*` handlers.
% local
% !caps: (!io !try)
% -spec xaire_exec_term(xaae_any_list(), xaae_state()) -> any().
xaire_exec_term(Term, St) ->
    xaire_with_term_ctx(
        [case al_car(Term) of
            jump -> case ((xaire_list_len(args) < 1) orelse (not (al_car(al_nth(0, args)) =:= 'blk-ref'))) of
                true -> {values, nil, [trap, "arity", "jump expects block ref"]};
                false ->
                    Bref = al_nth(0, args),
                    Bname = al_nth(1, Bref),
                    Bargs = al_nth(2, Bref),
                    Attrs = al_nth(3, Term),
                    Count = case (Attrs =:= nil orelse Attrs =:= []) of
                        true -> nil;
                        false -> xaire_result_count_attr(Attrs, Bargs, env)
                    end,
                    Nst = case ((Count =:= nil orelse Count =:= []) andalso
                        al_null(xaire_read_result_count(env, 'xaire-join-results', Bname))) of
                        true -> St;
                        false ->
                            xaire_st_with_pc(
                                St,
                                fn,
                                xaire_st_blk(St),
                                xaire_st_pc(St),
                                xaire_save_result_count(env, 'xaire-join-results', Bname, Count)
                            )
                    end,
                    xaire_jump_to_blk(Nst, fn, Bname, Bargs)
            end;
            br -> case (xaire_list_len(args) < 3) of
                true -> {values, nil, [trap, "arity", "br expects cond and 2 targets"]};
                false ->
                    {values, Ok, Cnd} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Cnd};
                        false ->
                            Bref_1 = case al_truthy(xaire_b1_true_p(Cnd)) of
                                true -> al_nth(1, args);
                                false -> al_nth(2, args)
                            end,
                            xaire_jump_to_blk(St, fn, al_nth(1, Bref_1), al_nth(2, Bref_1))
                    end
            end;
            switch -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "switch expects scrutinee"]};
                false ->
                    {values, Ok_1, V0} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                        true -> {values, nil, V0};
                        false ->
                            {values, Okd, Dv} = xaire_deref(V0, dgen),
                            case (Okd =:= nil orelse Okd =:= []) of
                                true -> {values, nil, Dv};
                                false ->
                                    Bref_2 = xaire_match_case_arms(Dv, al_cdr(args), dgen),
                                    case (Bref_2 =:= nil orelse Bref_2 =:= []) of
                                        true -> {values, nil, [trap, "bounds", "switch: no default block"]};
                                        false -> xaire_jump_to_blk(St, fn, al_nth(1, Bref_2), al_nth(2, Bref_2))
                                    end
                            end
                    end
            end;
            ret -> xaire_term_ret(Term, St);
            AlCase_1 when AlCase_1 =:= tailcall; AlCase_1 =:= 'tailcall.u' -> case ((xaire_list_len(args) < 1) orelse al_null(al_nth(1, al_nth(0, args)))) of
                true -> {values, nil, [trap, "arity", (op ++ " expects callee")]};
                false ->
                    Cname = al_nth(1, al_nth(0, args)),
                    Callee = maps:get(Cname, fmap, nil),
                    Rg = xaire_term_retguard(al_nth(3, Term)),
                    case (Callee =:= nil orelse Callee =:= []) of
                        true -> {values, nil, [trap, "user", ("tailcall unknown fn: " ++ Cname)]};
                        false ->
                            {values, Ok_2, Vals} = xaire_eval_ops(al_cdr(args), env, mdata, vt),
                            case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                true -> {values, nil, Vals};
                                false -> xaire_exec_call(Callee, Vals, nil, true, xaire_push_tail_rg(Rg, St))
                            end
                    end
            end;
            'tailcall.clo' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "tailcall.clo expects closure"]};
                false ->
                    Rg_1 = xaire_term_retguard(al_nth(3, Term)),
                    {values, Ok_3, Vals_1} = xaire_eval_ops(args, env, mdata, vt),
                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                        true -> {values, nil, Vals_1};
                        false -> xaire_exec_clo_call(al_car(Vals_1), al_cdr(Vals_1), nil, true, xaire_push_tail_rg(Rg_1, St))
                    end
            end;
            'tailcall.rt' -> xaire_term_tailcall_rt(Term, St);
            'h.catch-ret' -> xaire_term_catch_ret(Term, St);
            trap -> Kind = case ((is_list(args) andalso args =/= []) andalso is_list(al_nth(1, al_nth(0, args)))) of
                true -> al_nth(1, al_nth(0, args));
                false -> "user"
            end,
            {values, Ok_4, Rvals} = case (is_list(args) andalso args =/= []) of
                true -> xaire_eval_ops(al_cdr(args), env, mdata, vt);
                false -> {values, true, nil}
            end,
            case (Ok_4 =:= nil orelse Ok_4 =:= []) of
                true -> {values, nil, Rvals};
                false -> case (Rvals =:= nil orelse Rvals =:= []) of
                    true -> {values, nil, [trap, Kind, Kind]};
                    false -> {values, Okf, Parts} = xaire_fmt_trap_vals(Rvals, dgen, mem, nil),
                    case (Okf =:= nil orelse Okf =:= []) of
                        true -> {values, nil, Parts};
                        false -> {values, nil, [trap, Kind, xaire_join_sp(Parts)]}
                    end
                end
            end;
            'h.case' -> case (xaire_list_len(args) < 1) of
                true -> {values, nil, [trap, "arity", "h.case expects scrutinee"]};
                false ->
                    {values, Ok_5, V0_1} = xaire_eval_op(al_nth(0, args), env, mdata, vt),
                    case (Ok_5 =:= nil orelse Ok_5 =:= []) of
                        true -> {values, nil, V0_1};
                        false ->
                            {values, Okd_1, Dv_1} = xaire_deref(V0_1, dgen),
                            case (Okd_1 =:= nil orelse Okd_1 =:= []) of
                                true -> {values, nil, Dv_1};
                                false ->
                                    Bref_3 = xaire_match_case_arms(Dv_1, al_cdr(args), dgen),
                                    case (Bref_3 =:= nil orelse Bref_3 =:= []) of
                                        true -> {values, nil, [trap, "bounds", "h.case: no matching arm and no default"]};
                                        false -> xaire_jump_to_blk(St, fn, al_nth(1, Bref_3), al_nth(2, Bref_3))
                                    end
                            end
                    end
            end;
            unreachable -> {values, nil, [trap, "user", "reached unreachable"]};
            _ -> {values, nil, [trap, "user", ("unsupported terminator: " ++ op)]}
        end]
    ).

%% Unwinds the call stack down to the frame owning a `h.catch-ret` target handler, never crossing a `'try-frame`.
% -spec xaire_unwind_cstk_to(xaae_any_list(), integer()) -> xaae_any_list().
xaire_unwind_cstk_to(Cstk, TargetFid) ->
    case (Cstk =:= nil orelse Cstk =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Cstk),
            case ((al_car(Fr) =:= 'root-rg') orelse
                (al_car(Fr) =:= 'try-frame') orelse
                (al_nth(5, Fr) < TargetFid)) of
                true -> Cstk;
                false -> xaire_unwind_cstk_to(al_cdr(Cstk), TargetFid)
            end
    end.

%% Formats a list of runtime values via `xaire-format-val` for multi-value output and trap messages.
% -spec xaire_fmt_vals_list(xaae_any_list(), xaae_str_list()) -> xaae_str_list().
xaire_fmt_vals_list(Vals, Acc) ->
    xaire_list_map_loop('xaire-format-val', Vals, Acc).

%% Formats `(trap kind arg...)` operands with strings unquoted (matching `error` / `xa-try`) and arena/href deref.
% -spec xaire_fmt_trap_vals(xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_str_list()) -> any().
xaire_fmt_trap_vals(Vals, Dgen, Mem, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> {values, true, lists:reverse(Acc)};
        false ->
            {values, Ok, Dv} = xaire_deref(al_car(Vals), Dgen),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dv};
                false ->
                    S = case is_list(Dv) of
                        true -> Dv;
                        false -> xaire_format_val(xaire_reify_mem_val(Dv, Mem))
                    end,
                    xaire_fmt_trap_vals(al_cdr(Vals), Dgen, Mem, al_cons(S, Acc))
            end
    end.

%% Syncs unpacked hot-loop registers `(fn, blk, pc, env, fuel, cyc)` back into the 22-slot engine state vector.
% local
% -spec xaire_sync_st(xaae_state(), list(), list(), integer(), xaae_env_map(), integer(), integer()) -> xaae_state().
xaire_sync_st(St, Fn, Blk, Pc, Env, Fuel, Cyc) ->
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
        Fuel,
        Cyc,
        al_at(St, 15),
        al_at(St, 16),
        al_at(St, 17),
        al_at(St, 18),
        al_at(St, 19),
        al_at(St, 20),
        al_at(St, 21)
    ]).

%% Fast-path lookup macro for an SSA variable operand in string-keyed map `env`.
% @macro
xaire_map_var(Op, Env) ->
    ['let', [['_xmv_op', Op]], ['if', [eq, [car, '_xmv_op'], [quote, var]], ['get-or', Env, [cadr, '_xmv_op'], 'xaire-missing-operand'], 'xaire-missing-operand']].

%% Fast-path 0..3 edge parameter binder for string-keyed map `env` (`nregs > 48`), reading all operands before writes.
% local
% -spec xaire_bind_edge_map(xaae_any_list(), xaae_any_list(), map(), xaae_str_map(), xaae_str_map()) -> any().
xaire_bind_edge_map(Bps, Eops, Env, Mdata, Vt) ->
    case ((Bps =:= nil orelse Bps =:= []) andalso (Eops =:= nil orelse Eops =:= [])) of
        true -> {values, true, Env};
        false -> case ((Bps =:= nil orelse Bps =:= []) orelse (Eops =:= nil orelse Eops =:= [])) of
            true -> {values, nil, nil};
            false -> case (al_null(al_cdr(Bps)) andalso al_null(al_cdr(Eops))) of
                true -> {values, Ok0, Rv0} = xaire_eval_op(al_car(Eops), Env, Mdata, Vt),
                case (Ok0 =:= nil orelse Ok0 =:= []) of
                    true -> {values, nil, nil};
                    false -> {values, true, al_put(Env, al_car(al_car(Bps)), Rv0)}
                end;
                false -> case (al_pairp(al_cdr(Bps)) andalso
                    al_null(al_cdr(al_cdr(Bps))) andalso
                    al_pairp(al_cdr(Eops)) andalso
                    al_null(al_cdr(al_cdr(Eops)))) of
                    true -> {values, Ok0_1, Rv0_1} = xaire_eval_op(al_car(Eops), Env, Mdata, Vt),
                    case (Ok0_1 =:= nil orelse Ok0_1 =:= []) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Ok1, Rv1} = xaire_eval_op(al_car(al_cdr(Eops)), Env, Mdata, Vt),
                            case (Ok1 =:= nil orelse Ok1 =:= []) of
                                true -> {values, nil, nil};
                                false -> {values, true, al_put(al_put(Env, al_car(al_car(Bps)), Rv0_1), al_car(al_car(al_cdr(Bps))), Rv1)}
                            end
                    end;
                    false -> {values, nil, nil}
                end
            end
        end
    end.

%% Fast-path pure AIR-H binary arithmetic and comparison step on string-keyed map `env` (`nregs > 48`).
% local
% !caps: (!io !try)
% -spec xaire_step_map_binop(atom(), string(), xaae_any_list(), xaae_any_list(), list(), list(), list(), integer(), integer(), map(), integer(), integer(), xaae_state()) -> any().
xaire_step_map_binop(Tag, Dnm, Args, Inst, Fn, Blk, Insts, Ninsts, Pc, Env, Fuel, Cyc, St) ->
    case (not ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args))))) of
        true -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St);
        false ->
            V0 = xaire_map_var(al_car(Args), Env),
            V1 = xaire_map_var(al_car(al_cdr(Args)), Env),
            case Tag of
                AlCase_1 when AlCase_1 =:= 'h.add'; AlCase_1 =:= 'h.sub'; AlCase_1 =:= 'h.mul'; AlCase_1 =:= 'h.div'; AlCase_1 =:= 'h.mod' -> case (is_number(V0) andalso
                    is_number(V1) andalso
                    (((not (Tag =:= 'h.div')) andalso (not (Tag =:= 'h.mod'))) orelse (not (V1 == 0)))) of
                    true ->
                        R = case Tag of
                            'h.add' -> (V0 + V1);
                            'h.sub' -> (V0 - V1);
                            'h.mul' -> (V0 * V1);
                            'h.div' -> al_div(V0, V1);
                            _ -> al_mod(V0, V1)
                        end,
                        case (al_null(xaire_st_astk(St)) orelse al_truthy(xaire_fixnum_p(R))) of
                            true ->
                                xaire_step_map_inst(
                                    Fn,
                                    Blk,
                                    Insts,
                                    Ninsts,
                                    al_wrap((Pc + 1)),
                                    al_put(Env, Dnm, R),
                                    al_wrap((Fuel - 1)),
                                    al_wrap((Cyc + 1)),
                                    St
                                );
                            false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                        end;
                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                AlCase_2 when AlCase_2 =:= 'h.lt'; AlCase_2 =:= 'h.le'; AlCase_2 =:= 'h.gt'; AlCase_2 =:= 'h.ge'; AlCase_2 =:= 'h.num.eq' -> case (is_number(V0) andalso is_number(V1)) of
                    true ->
                        B = case Tag of
                            'h.lt' -> (V0 < V1);
                            'h.le' -> (V0 =< V1);
                            'h.gt' -> (V0 > V1);
                            'h.ge' -> (V0 >= V1);
                            _ -> (V0 == V1)
                        end,
                        xaire_step_map_inst(
                            Fn,
                            Blk,
                            Insts,
                            Ninsts,
                            al_wrap((Pc + 1)),
                            al_put(Env, Dnm, case al_truthy(B) of
                                true -> ['xaire-b1', true];
                                false -> ['xaire-b1', nil]
                            end),
                            al_wrap((Fuel - 1)),
                            al_wrap((Cyc + 1)),
                            St
                        );
                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                AlCase_3 when AlCase_3 =:= 'h.fx.add'; AlCase_3 =:= 'h.fx.sub'; AlCase_3 =:= 'h.fx.mul'; AlCase_3 =:= 'h.fx.and'; AlCase_3 =:= 'h.fx.or'; AlCase_3 =:= 'h.fx.xor'; AlCase_3 =:= 'h.fx.shl'; AlCase_3 =:= 'h.fx.shr' -> case (al_truthy(xaire_fixnum_p(V0)) andalso al_truthy(xaire_fixnum_p(V1))) of
                    true ->
                        R_1 = case Tag of
                            'h.fx.add' -> al_wrap((V0 + V1));
                            'h.fx.sub' -> al_wrap((V0 - V1));
                            'h.fx.mul' -> al_wrap((V0 * V1));
                            'h.fx.and' -> (V0 band V1);
                            'h.fx.or' -> (V0 bor V1);
                            'h.fx.xor' -> (V0 bxor V1);
                            'h.fx.shl' -> al_wrap((V0 bsl ((V1 band 63) band 63)));
                            _ -> (V0 bsr ((V1 band 63) band 63))
                        end,
                        xaire_step_map_inst(
                            Fn,
                            Blk,
                            Insts,
                            Ninsts,
                            al_wrap((Pc + 1)),
                            al_put(Env, Dnm, R_1),
                            al_wrap((Fuel - 1)),
                            al_wrap((Cyc + 1)),
                            St
                        );
                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                AlCase_4 when AlCase_4 =:= 'h.fx.eq'; AlCase_4 =:= 'h.fx.lt'; AlCase_4 =:= 'h.fx.le'; AlCase_4 =:= 'h.fx.gt'; AlCase_4 =:= 'h.fx.ge' -> case (al_truthy(xaire_fixnum_p(V0)) andalso al_truthy(xaire_fixnum_p(V1))) of
                    true ->
                        B_1 = case Tag of
                            'h.fx.eq' -> (V0 =:= V1);
                            'h.fx.lt' -> (V0 < V1);
                            'h.fx.le' -> (V0 =< V1);
                            'h.fx.gt' -> (V0 > V1);
                            _ -> (V0 >= V1)
                        end,
                        xaire_step_map_inst(
                            Fn,
                            Blk,
                            Insts,
                            Ninsts,
                            al_wrap((Pc + 1)),
                            al_put(Env, Dnm, case al_truthy(B_1) of
                                true -> ['xaire-b1', true];
                                false -> ['xaire-b1', nil]
                            end),
                            al_wrap((Fuel - 1)),
                            al_wrap((Cyc + 1)),
                            St
                        );
                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                AlCase_5 when AlCase_5 =:= 'h.eq'; AlCase_5 =:= 'h.ne' -> case ((not (V0 =:= 'xaire-missing-operand')) andalso
                    (not (V1 =:= 'xaire-missing-operand')) andalso
                    (not (is_list(V0) andalso V0 =/= [])) andalso
                    (not (is_list(V1) andalso V1 =/= []))) of
                    true ->
                        B_2 = case (Tag =:= 'h.eq') of
                            true -> (V0 =:= V1);
                            false -> (not (V0 =:= V1))
                        end,
                        xaire_step_map_inst(
                            Fn,
                            Blk,
                            Insts,
                            Ninsts,
                            al_wrap((Pc + 1)),
                            al_put(Env, Dnm, case al_truthy(B_2) of
                                true -> ['xaire-b1', true];
                                false -> ['xaire-b1', nil]
                            end),
                            al_wrap((Fuel - 1)),
                            al_wrap((Cyc + 1)),
                            St
                        );
                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                _ -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
            end
    end.

%% Fast-path terminator step on string-keyed map `env` (`nregs > 48`) for `br` and `jump` with zero `st` copies.
% local
% !caps: (!io !try)
% -spec xaire_step_map_term(list(), list(), integer(), map(), integer(), integer(), xaae_state()) -> any().
xaire_step_map_term(Fn, Blk, Pc, Env, Fuel, Cyc, St) ->
    Term = al_at(Blk, 4),
    Ttag = al_car(Term),
    Targs = al_car(al_cdr(al_cdr(Term))),
    case (not al_null(xaire_st_chkf(St))) of
        true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
        false ->
            case Ttag of
                br -> case ((is_list(Targs) andalso Targs =/= []) andalso
                    al_pairp(al_cdr(Targs)) andalso
                    al_pairp(al_cdr(al_cdr(Targs)))) of
                    true ->
                        Cnd = xaire_map_var(al_car(Targs), Env),
                        case (Cnd =:= 'xaire-missing-operand') of
                            true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
                            false ->
                                Bref = case al_truthy(xaire_b1_true_p(Cnd)) of
                                    true -> al_car(al_cdr(Targs));
                                    false -> al_car(al_cdr(al_cdr(Targs)))
                                end,
                                Tblk = maps:get(al_car(al_cdr(Bref)), al_at(Fn, 4), nil),
                                case (Tblk =:= nil orelse Tblk =:= []) of
                                    true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
                                    false ->
                                        {values, Ok, Nenv} = xaire_bind_edge_map(
                                            al_at(Tblk, 2),
                                            al_car(al_cdr(al_cdr(Bref))),
                                            Env,
                                            xaire_st_data(St),
                                            al_at(Fn, 6)
                                        ),
                                        case (Ok =:= nil orelse Ok =:= []) of
                                            true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
                                            false ->
                                                Ni = al_at(Tblk, 3),
                                                xaire_step_map_inst(Fn, Tblk, Ni, al_len(Ni), 0, Nenv, al_wrap((Fuel - 1)), al_wrap((Cyc + 1)), St)
                                        end
                                end
                        end;
                    false -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                jump -> case (al_null(al_car(al_cdr(al_cdr(al_cdr(Term))))) andalso
                    (is_list(Targs) andalso Targs =/= []) andalso
                    (al_car(al_car(Targs)) =:= 'blk-ref') andalso
                    al_null(al_map_get_or(Env, 'xaire-join-results', nil))) of
                    true ->
                        Bref_1 = al_car(Targs),
                        Tblk_1 = maps:get(al_car(al_cdr(Bref_1)), al_at(Fn, 4), nil),
                        case (Tblk_1 =:= nil orelse Tblk_1 =:= []) of
                            true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
                            false ->
                                {values, Ok_1, Nenv_1} = xaire_bind_edge_map(
                                    al_at(Tblk_1, 2),
                                    al_car(al_cdr(al_cdr(Bref_1))),
                                    Env,
                                    xaire_st_data(St),
                                    al_at(Fn, 6)
                                ),
                                case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                                    true -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St);
                                    false ->
                                        Ni_1 = al_at(Tblk_1, 3),
                                        xaire_step_map_inst(
                                            Fn,
                                            Tblk_1,
                                            Ni_1,
                                            al_len(Ni_1),
                                            0,
                                            Nenv_1,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        )
                                end
                        end;
                    false -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                end;
                _ -> xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St)
            end
    end.

%% Unpacked tail-recursive hot step loop for large functions (`nregs > 48`) on string-keyed map `env`
%% with zero `st` copies on fast ops and zero vector copies on slow ops.
% local
% !caps: (!io !try)
% -spec xaire_step_map_inst(list(), list(), list(), integer(), integer(), map(), integer(), integer(), xaae_state()) -> any().
xaire_step_map_inst(Fn, Blk, Insts, Ninsts, Pc, Env, Fuel, Cyc, St) ->
    case (Fuel =< 0) of
        true -> {values, [trap, "fuel", "fuel limit exhausted"], xaire_st_tc(St)};
        false -> case (Pc >= Ninsts) of
            true -> xaire_step_map_term(Fn, Blk, Pc, Env, Fuel, Cyc, St);
            false -> Inst = al_at(Insts, Pc),
            Tag = al_car(Inst),
            Dsts = al_car(al_cdr(Inst)),
            Args = al_car(al_cdr(al_cdr(al_cdr(Inst)))),
            Facts = al_car(al_cdr(al_cdr(al_cdr(al_cdr(Inst))))),
            case ((is_list(Dsts) andalso Dsts =/= []) andalso
                al_null(al_cdr(Dsts)) andalso
                (al_null(xaire_st_chkf(St)) orelse (Facts =:= nil orelse Facts =:= []))) of
                true ->
                    Dnm = al_car(al_car(Dsts)),
                    case (Tag =:= 'h.const') of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                            true ->
                                Op0 = al_car(Args),
                                T0 = al_car(Op0),
                                case ((T0 =:= 'imm-i') orelse (T0 =:= 'imm-f')) of
                                    true ->
                                        xaire_step_map_inst(
                                            Fn,
                                            Blk,
                                            Insts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Env, Dnm, al_car(al_cdr(Op0))),
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                                end;
                            false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                        end;
                        false -> case (Tag =:= 'h.null?') of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                true ->
                                    V0 = xaire_map_var(al_car(Args), Env),
                                    case ((not (V0 =:= 'xaire-missing-operand')) andalso (not (is_list(V0) andalso V0 =/= []))) of
                                        true ->
                                            xaire_step_map_inst(
                                                Fn,
                                                Blk,
                                                Insts,
                                                Ninsts,
                                                al_wrap((Pc + 1)),
                                                al_put(Env, Dnm, case (V0 =:= nil orelse V0 =:= []) of
                                                    true -> ['xaire-b1', true];
                                                    false -> ['xaire-b1', nil]
                                                end),
                                                al_wrap((Fuel - 1)),
                                                al_wrap((Cyc + 1)),
                                                St
                                            );
                                        false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                                    end;
                                false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
                            end;
                            false -> xaire_step_map_binop(Tag, Dnm, Args, Inst, Fn, Blk, Insts, Ninsts, Pc, Env, Fuel, Cyc, St)
                        end
                    end;
                false -> xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St)
            end
        end
    end.

%% Re-enters the `!vec` (`nregs <= 48`) or map (`nregs > 48`) fast step loop from an updated state vector `res`.
% local
% !caps: (!io !try)
% -spec xaire_resume_fast(xaae_state()) -> any().
xaire_resume_fast(Res) ->
    Nfn = al_at(Res, 0),
    Nblk = al_at(Res, 1),
    Env = al_at(Res, 3),
    case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
        true ->
            Nfinsts = al_at(Nblk, 5),
            xaire_step_fast_inst(
                Nfn,
                Nblk,
                Nfinsts,
                al_len(Nfinsts),
                al_at(Res, 2),
                xaire_thaw_regs(Env),
                al_at(Nfn, 12),
                al_at(Res, 13),
                al_at(Res, 14),
                Res
            );
        false ->
            Ni = al_at(Nblk, 3),
            xaire_step_map_inst(
                Nfn,
                Nblk,
                Ni,
                al_len(Ni),
                al_at(Res, 2),
                Env,
                al_at(Res, 13),
                al_at(Res, 14),
                Res
            )
    end.

%% Cold fallback for instructions that mutate memory, stack, check facts, or take slow/trapping paths.
% local
% !caps: (!io !try)
% -spec xaire_step_slow_inst(xaae_any_list(), list(), list(), integer(), xaae_env_map(), integer(), integer(), xaae_state()) -> any().
xaire_step_slow_inst(Inst, Fn, Blk, Pc, Env, Fuel, Cyc, St) ->
    St1 = xaire_sync_st(St, Fn, Blk, Pc, Env, Fuel, Cyc),
    {values, Ok, Res} = xaire_exec_inst(Inst, St1),
    case (not (Ok =:= nil orelse Ok =:= [])) of
        true -> xaire_resume_fast(Res);
        false ->
            {values, Ok2, Res2} = xaire_unwind_trap(Res, St1),
            case (not (Ok2 =:= nil orelse Ok2 =:= [])) of
                true -> xaire_resume_fast(Res2);
                false -> case ((is_list(Res2) andalso Res2 =/= []) andalso (al_car(Res2) =:= 'xaire-halt')) of
                    true -> {values, al_nth(1, Res2), al_nth(2, Res2)};
                    false -> {values, Res2, xaire_st_tc(St1)}
                end
            end
    end.

%% Cold fallback for terminators not handled inline by `xaire-step-fast-term`.
% local
% !caps: (!io !try)
% -spec xaire_step_slow_term(xaae_any_list(), list(), list(), integer(), xaae_env_map(), integer(), integer(), xaae_state()) -> any().
xaire_step_slow_term(Term, Fn, Blk, Pc, Env, Fuel, Cyc, St) ->
    St1 = xaire_sync_st(St, Fn, Blk, Pc, Env, Fuel, Cyc),
    {values, Ok, Res} = xaire_exec_term(Term, St1),
    case (not (Ok =:= nil orelse Ok =:= [])) of
        true -> xaire_resume_fast(Res);
        false ->
            {values, Ok2, Res2} = xaire_unwind_trap(Res, St1),
            case (not (Ok2 =:= nil orelse Ok2 =:= [])) of
                true -> xaire_resume_fast(Res2);
                false -> case ((is_list(Res2) andalso Res2 =/= []) andalso (al_car(Res2) =:= 'xaire-halt')) of
                    true -> {values, al_nth(1, Res2), al_nth(2, Res2)};
                    false -> {values, Res2, xaire_st_tc(St1)}
                end
            end
    end.

%% Fast-path 64-bit AIR-L integer ALU and comparison step writing in place into `!vec` `regs`.
% local
% !caps: (!io !try)
% !unique: Regs: (!vec any)
% -spec xaire_step_fast_l_inst(list(), list(), list(), list(), integer(), integer(), list(any()), list(), integer(), integer(), xaae_state()) -> any().
xaire_step_fast_l_inst(Fi, Fn, Blk, Finsts, Ninsts, Pc, Regs, Blks, Fuel, Cyc, St) ->
    Fop = al_at(Fi, 0),
    Dsl = al_at(Fi, 1),
    O0 = al_at(Fi, 2),
    O1 = al_at(Fi, 3),
    V0 = case al_truthy(fixnump(O0)) of
        true -> al_at(Regs, O0);
        false -> O0
    end,
    V1 = case al_truthy(fixnump(O1)) of
        true -> al_at(Regs, O1);
        false -> O1
    end,
    case ((is_list(V0) andalso V0 =/= []) andalso
        (al_car(V0) =:= 'xaire-i64') andalso
        (is_list(V1) andalso V1 =/= []) andalso
        (al_car(V1) =:= 'xaire-i64')) of
        true ->
            Ia = al_car(al_cdr(V0)),
            Ib = al_car(al_cdr(V1)),
            case (Fop =< 30) of
                true ->
                    R = case Fop of
                        28 -> xaire_mk_i64((Ia + Ib));
                        29 -> xaire_mk_i64((Ia - Ib));
                        _ -> xaire_mk_i64((Ia * Ib))
                    end,
                    xaire_step_fast_inst(
                        Fn,
                        Blk,
                        Finsts,
                        Ninsts,
                        al_wrap((Pc + 1)),
                        al_put(Regs, Dsl, R),
                        Blks,
                        al_wrap((Fuel - 1)),
                        al_wrap((Cyc + 1)),
                        St
                    );
                false ->
                    B = case Fop of
                        31 -> (Ia == Ib);
                        32 -> (not (Ia == Ib));
                        33 -> (Ia < Ib);
                        34 -> (Ia =< Ib);
                        35 -> (Ia > Ib);
                        _ -> (Ia >= Ib)
                    end,
                    xaire_step_fast_inst(
                        Fn,
                        Blk,
                        Finsts,
                        Ninsts,
                        al_wrap((Pc + 1)),
                        al_put(Regs, Dsl, case al_truthy(B) of
                            true -> ['xaire-b1', true];
                            false -> ['xaire-b1', nil]
                        end),
                        Blks,
                        al_wrap((Fuel - 1)),
                        al_wrap((Cyc + 1)),
                        St
                    )
            end;
        false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
    end.

%% Self-tail-recursive hot instruction loop: charges fuel and executes pre-compiled dense opcodes in place on `!vec` `regs`.
% local
% !caps: (!io !try)
% !unique: Regs: (!vec any)
% -spec xaire_step_fast_inst(list(), list(), list(), integer(), integer(), list(any()), list(), integer(), integer(), xaae_state()) -> any().
xaire_step_fast_inst(Fn, Blk, Finsts, Ninsts, Pc, Regs, Blks, Fuel, Cyc, St) ->
    case (Fuel =< 0) of
        true -> {values, [trap, "fuel", "fuel limit exhausted"], xaire_st_tc(St)};
        false -> case (Pc >= Ninsts) of
            true -> xaire_step_fast_term(Fn, Blk, Pc, Regs, Blks, Fuel, Cyc, St);
            false -> Fi = al_at(Finsts, Pc),
            case (Fi =:= nil orelse Fi =:= []) of
                true -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
                false ->
                    Fop = al_at(Fi, 0),
                    case (Fop >= 28) of
                        true -> xaire_step_fast_l_inst(Fi, Fn, Blk, Finsts, Ninsts, Pc, Regs, Blks, Fuel, Cyc, St);
                        false ->
                            Dsl = al_at(Fi, 1),
                            A0 = al_at(Fi, 2),
                            A1 = al_at(Fi, 3),
                            case Fop of
                                1 -> xaire_step_fast_inst(
                                    Fn,
                                    Blk,
                                    Finsts,
                                    Ninsts,
                                    al_wrap((Pc + 1)),
                                    al_put(Regs, Dsl, A0),
                                    Blks,
                                    al_wrap((Fuel - 1)),
                                    al_wrap((Cyc + 1)),
                                    St
                                );
                                AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6 -> V0 = al_at(Regs, A0),
                                V1 = al_at(Regs, A1),
                                case (is_number(V0) andalso is_number(V1) andalso ((Fop < 5) orelse (not (V1 == 0)))) of
                                    true ->
                                        R = case Fop of
                                            2 -> (V0 + V1);
                                            3 -> (V0 - V1);
                                            4 -> (V0 * V1);
                                            5 -> al_div(V0, V1);
                                            _ -> al_mod(V0, V1)
                                        end,
                                        case (al_null(xaire_st_astk(St)) orelse al_truthy(xaire_fixnum_p(R))) of
                                            true ->
                                                xaire_step_fast_inst(
                                                    Fn,
                                                    Blk,
                                                    Finsts,
                                                    Ninsts,
                                                    al_wrap((Pc + 1)),
                                                    al_put(Regs, Dsl, R),
                                                    Blks,
                                                    al_wrap((Fuel - 1)),
                                                    al_wrap((Cyc + 1)),
                                                    St
                                                );
                                            false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                        end;
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end;
                                AlCase_2 when AlCase_2 =:= 7; AlCase_2 =:= 8; AlCase_2 =:= 9; AlCase_2 =:= 10; AlCase_2 =:= 11 -> V0_1 = al_at(Regs, A0),
                                V1_1 = al_at(Regs, A1),
                                case (is_number(V0_1) andalso is_number(V1_1)) of
                                    true ->
                                        B = case Fop of
                                            7 -> (V0_1 < V1_1);
                                            8 -> (V0_1 =< V1_1);
                                            9 -> (V0_1 > V1_1);
                                            10 -> (V0_1 >= V1_1);
                                            _ -> (V0_1 == V1_1)
                                        end,
                                        xaire_step_fast_inst(
                                            Fn,
                                            Blk,
                                            Finsts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Regs, Dsl, case al_truthy(B) of
                                                true -> ['xaire-b1', true];
                                                false -> ['xaire-b1', nil]
                                            end),
                                            Blks,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end;
                                AlCase_3 when AlCase_3 =:= 12; AlCase_3 =:= 13; AlCase_3 =:= 14; AlCase_3 =:= 15; AlCase_3 =:= 16; AlCase_3 =:= 17; AlCase_3 =:= 18; AlCase_3 =:= 19 -> V0_2 = al_at(Regs, A0),
                                V1_2 = al_at(Regs, A1),
                                case (al_truthy(xaire_fixnum_p(V0_2)) andalso al_truthy(xaire_fixnum_p(V1_2))) of
                                    true ->
                                        R_1 = case Fop of
                                            12 -> al_wrap((V0_2 + V1_2));
                                            13 -> al_wrap((V0_2 - V1_2));
                                            14 -> al_wrap((V0_2 * V1_2));
                                            15 -> (V0_2 band V1_2);
                                            16 -> (V0_2 bor V1_2);
                                            17 -> (V0_2 bxor V1_2);
                                            18 -> al_wrap((V0_2 bsl ((V1_2 band 63) band 63)));
                                            _ -> (V0_2 bsr ((V1_2 band 63) band 63))
                                        end,
                                        xaire_step_fast_inst(
                                            Fn,
                                            Blk,
                                            Finsts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Regs, Dsl, R_1),
                                            Blks,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end;
                                AlCase_4 when AlCase_4 =:= 20; AlCase_4 =:= 21; AlCase_4 =:= 22; AlCase_4 =:= 23; AlCase_4 =:= 24 -> V0_3 = al_at(Regs, A0),
                                V1_3 = al_at(Regs, A1),
                                case (al_truthy(xaire_fixnum_p(V0_3)) andalso al_truthy(xaire_fixnum_p(V1_3))) of
                                    true ->
                                        B_1 = case Fop of
                                            20 -> (V0_3 =:= V1_3);
                                            21 -> (V0_3 < V1_3);
                                            22 -> (V0_3 =< V1_3);
                                            23 -> (V0_3 > V1_3);
                                            _ -> (V0_3 >= V1_3)
                                        end,
                                        xaire_step_fast_inst(
                                            Fn,
                                            Blk,
                                            Finsts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Regs, Dsl, case al_truthy(B_1) of
                                                true -> ['xaire-b1', true];
                                                false -> ['xaire-b1', nil]
                                            end),
                                            Blks,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end;
                                AlCase_5 when AlCase_5 =:= 25; AlCase_5 =:= 26 -> V0_4 = al_at(Regs, A0),
                                V1_4 = al_at(Regs, A1),
                                case ((not (V0_4 =:= 'xaire-missing-operand')) andalso
                                    (not (V1_4 =:= 'xaire-missing-operand')) andalso
                                    (not (is_list(V0_4) andalso V0_4 =/= [])) andalso
                                    (not (is_list(V1_4) andalso V1_4 =/= []))) of
                                    true ->
                                        B_2 = case (Fop =:= 25) of
                                            true -> (V0_4 =:= V1_4);
                                            false -> (not (V0_4 =:= V1_4))
                                        end,
                                        xaire_step_fast_inst(
                                            Fn,
                                            Blk,
                                            Finsts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Regs, Dsl, case al_truthy(B_2) of
                                                true -> ['xaire-b1', true];
                                                false -> ['xaire-b1', nil]
                                            end),
                                            Blks,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end;
                                _ -> V0_5 = al_at(Regs, A0),
                                case ((not (V0_5 =:= 'xaire-missing-operand')) andalso (not (is_list(V0_5) andalso V0_5 =/= []))) of
                                    true ->
                                        xaire_step_fast_inst(
                                            Fn,
                                            Blk,
                                            Finsts,
                                            Ninsts,
                                            al_wrap((Pc + 1)),
                                            al_put(Regs, Dsl, case (V0_5 =:= nil orelse V0_5 =:= []) of
                                                true -> ['xaire-b1', true];
                                                false -> ['xaire-b1', nil]
                                            end),
                                            Blks,
                                            al_wrap((Fuel - 1)),
                                            al_wrap((Cyc + 1)),
                                            St
                                        );
                                    false -> xaire_step_slow_inst(al_at(al_at(Blk, 3), Pc), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                                end
                            end
                    end
            end
        end
    end.

%% Transfers control along a pre-resolved `br`/`jump` edge, binding 0..3 edge parameters in parallel on `!vec` `regs`.
% local
% !caps: (!io !try)
% !unique: Regs: (!vec any)
% -spec xaire_step_fast_edge(list(), list(), integer(), list(any()), list(), integer(), integer(), xaae_state(), integer(), list(), list()) -> any().
xaire_step_fast_edge(Fn, Blk, Pc, Regs, Blks, Fuel, Cyc, St, Bid, Ps, As) ->
    Np = al_len(Ps),
    Tblk = al_at(Blks, Bid),
    case Np of
        0 -> Nf = al_at(Tblk, 5),
        xaire_step_fast_inst(
            Fn,
            Tblk,
            Nf,
            al_len(Nf),
            0,
            Regs,
            Blks,
            al_wrap((Fuel - 1)),
            al_wrap((Cyc + 1)),
            St
        );
        1 -> V0 = al_at(Regs, al_at(As, 0)),
        case (V0 =:= 'xaire-missing-operand') of
            true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
            false ->
                Nf_1 = al_at(Tblk, 5),
                xaire_step_fast_inst(
                    Fn,
                    Tblk,
                    Nf_1,
                    al_len(Nf_1),
                    0,
                    al_put(Regs, al_at(Ps, 0), V0),
                    Blks,
                    al_wrap((Fuel - 1)),
                    al_wrap((Cyc + 1)),
                    St
                )
        end;
        2 -> V0_1 = al_at(Regs, al_at(As, 0)),
        V1 = al_at(Regs, al_at(As, 1)),
        case ((V0_1 =:= 'xaire-missing-operand') orelse (V1 =:= 'xaire-missing-operand')) of
            true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
            false ->
                Nf_2 = al_at(Tblk, 5),
                xaire_step_fast_inst(
                    Fn,
                    Tblk,
                    Nf_2,
                    al_len(Nf_2),
                    0,
                    al_put(al_put(Regs, al_at(Ps, 0), V0_1), al_at(Ps, 1), V1),
                    Blks,
                    al_wrap((Fuel - 1)),
                    al_wrap((Cyc + 1)),
                    St
                )
        end;
        _ -> V0_2 = al_at(Regs, al_at(As, 0)),
        V1_1 = al_at(Regs, al_at(As, 1)),
        V2 = al_at(Regs, al_at(As, 2)),
        case ((V0_2 =:= 'xaire-missing-operand') orelse
            (V1_1 =:= 'xaire-missing-operand') orelse
            (V2 =:= 'xaire-missing-operand')) of
            true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
            false ->
                Nf_3 = al_at(Tblk, 5),
                xaire_step_fast_inst(
                    Fn,
                    Tblk,
                    Nf_3,
                    al_len(Nf_3),
                    0,
                    al_put(al_put(al_put(Regs, al_at(Ps, 0), V0_2), al_at(Ps, 1), V1_1), al_at(Ps, 2), V2),
                    Blks,
                    al_wrap((Fuel - 1)),
                    al_wrap((Cyc + 1)),
                    St
                )
        end
    end.

%% Binds 0..3 tail-call arguments into callee's fresh or reused register file `!vec` for both func and entry params.
% local
% !unique: R0: (!vec any), -> (!vec any)
% -spec xaire_write_tcall_regs(list(any()), list(), list(), integer(), any(), any(), any()) -> list(any()).
xaire_write_tcall_regs(R0, Fps, Eps, Na, V0, V1, V2) ->
    case Na of
        0 -> R0;
        1 -> F0 = al_at(Fps, 0),
        E0 = al_at(Eps, 0),
        case (F0 =:= E0) of
            true -> al_put(R0, F0, V0);
            false -> al_put(al_put(R0, F0, V0), E0, V0)
        end;
        2 -> F0_1 = al_at(Fps, 0),
        F1 = al_at(Fps, 1),
        E0_1 = al_at(Eps, 0),
        E1 = al_at(Eps, 1),
        R1 = al_put(al_put(R0, F0_1, V0), F1, V1),
        R2 = case (F0_1 =:= E0_1) of
            true -> R1;
            false -> al_put(R1, E0_1, V0)
        end,
        case (F1 =:= E1) of
            true -> R2;
            false -> al_put(R2, E1, V1)
        end;
        _ -> F0_2 = al_at(Fps, 0),
        F1_1 = al_at(Fps, 1),
        F2 = al_at(Fps, 2),
        E0_2 = al_at(Eps, 0),
        E1_1 = al_at(Eps, 1),
        E2 = al_at(Eps, 2),
        R1_1 = al_put(al_put(al_put(R0, F0_2, V0), F1_1, V1), F2, V2),
        R2_1 = case (F0_2 =:= E0_2) of
            true -> R1_1;
            false -> al_put(R1_1, E0_2, V0)
        end,
        R3 = case (F1_1 =:= E1_1) of
            true -> R2_1;
            false -> al_put(R2_1, E1_1, V1)
        end,
        case (F2 =:= E2) of
            true -> R3;
            false -> al_put(R3, E2, V2)
        end
    end.

%% Executes a pre-compiled `tailcall`/`tailcall.u` with zero-allocation `!vec` reuse on self-tailcalls.
% local
% !caps: (!io !try)
% !unique: Regs: (!vec any)
% -spec xaire_step_fast_tcall(list(), list(), integer(), list(any()), integer(), integer(), xaae_state(), boolean(), string(), list()) -> any().
xaire_step_fast_tcall(Fn, Blk, Pc, Regs, Fuel, Cyc, St, SelfP, Cname, As) ->
    case ((not al_null(xaire_st_kstk(St))) orelse (not al_null(xaire_st_astk(St)))) of
        true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
        false ->
            Callee0 = case al_truthy(SelfP) of
                true -> Fn;
                false -> maps:get(Cname, xaire_st_fmap(St), nil)
            end,
            case (Callee0 =:= nil orelse Callee0 =:= []) of
                true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
                false ->
                    {values, Callee, Fmap1} = case al_truthy(SelfP) of
                        true -> {values, Fn, xaire_st_fmap(St)};
                        false -> xaire_ensure_fn(Callee0, xaire_st_fmap(St))
                    end,
                    StM = case (Fmap1 =:= xaire_st_fmap(St)) of
                        true -> St;
                        false -> al_put(St, 16, Fmap1)
                    end,
                    case ((not al_truthy(SelfP)) andalso (al_at(Callee, 9) =:= 0)) of
                        true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, StM);
                        false ->
                            Eblk = al_at(Callee, 8),
                            Fps = al_at(Callee, 11),
                            Eps = al_at(Eblk, 7),
                            Na = al_len(As),
                            case ((not (Na =:= al_len(Fps))) orelse (not (Na =:= al_len(Eps)))) of
                                true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, StM);
                                false ->
                                    V0 = case (Na >= 1) of
                                        true -> al_at(Regs, al_at(As, 0));
                                        false -> nil
                                    end,
                                    V1 = case (Na >= 2) of
                                        true -> al_at(Regs, al_at(As, 1));
                                        false -> nil
                                    end,
                                    V2 = case (Na >= 3) of
                                        true -> al_at(Regs, al_at(As, 2));
                                        false -> nil
                                    end,
                                    Miss = (((Na >= 1) andalso (V0 =:= 'xaire-missing-operand')) orelse
                                        ((Na >= 2) andalso (V1 =:= 'xaire-missing-operand')) orelse
                                        ((Na >= 3) andalso (V2 =:= 'xaire-missing-operand'))),
                                    case al_truthy(Miss) of
                                        true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, StM);
                                        false ->
                                            Nf = al_at(Eblk, 5),
                                            St2 = case al_null(xaire_st_cur_clo(StM)) of
                                                true -> StM;
                                                false -> al_put(StM, 21, nil)
                                            end,
                                            R2 = xaire_write_tcall_regs(
                                                case al_truthy(SelfP) of
                                                    true -> xaire_clear_regs(Regs, al_at(Callee, 9));
                                                    false -> xaire_new_regs_mut(al_at(Callee, 9), al_at(Callee, 10))
                                                end,
                                                Fps,
                                                Eps,
                                                Na,
                                                V0,
                                                V1,
                                                V2
                                            ),
                                            xaire_step_fast_inst(
                                                Callee,
                                                Eblk,
                                                Nf,
                                                al_len(Nf),
                                                0,
                                                R2,
                                                al_at(Callee, 12),
                                                al_wrap((Fuel - 1)),
                                                al_wrap((Cyc + 1)),
                                                St2
                                            )
                                    end
                            end
                    end
            end
    end.

%% Fast-path terminator step: follows pre-compiled `br`, `jump` and `tailcall*` edges directly via block IDs.
% local
% !caps: (!io !try)
% !unique: Regs: (!vec any)
% -spec xaire_step_fast_term(list(), list(), integer(), list(any()), list(), integer(), integer(), xaae_state()) -> any().
xaire_step_fast_term(Fn, Blk, Pc, Regs, Blks, Fuel, Cyc, St) ->
    Ft = al_at(Blk, 6),
    case ((Ft =:= nil orelse Ft =:= []) orelse (not al_null(xaire_st_chkf(St)))) of
        true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
        false ->
            case al_at(Ft, 0) of
                1 -> Cnd = al_at(Regs, al_at(Ft, 1)),
                case (Cnd =:= 'xaire-missing-operand') of
                    true -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St);
                    false -> case al_truthy(xaire_b1_true_p(Cnd)) of
                        true -> xaire_step_fast_edge(
                            Fn,
                            Blk,
                            Pc,
                            Regs,
                            Blks,
                            Fuel,
                            Cyc,
                            St,
                            al_at(Ft, 2),
                            al_at(Ft, 3),
                            al_at(Ft, 4)
                        );
                        false -> xaire_step_fast_edge(
                            Fn,
                            Blk,
                            Pc,
                            Regs,
                            Blks,
                            Fuel,
                            Cyc,
                            St,
                            al_at(Ft, 5),
                            al_at(Ft, 6),
                            al_at(Ft, 7)
                        )
                    end
                end;
                2 -> case al_null(al_at(Regs, 0)) of
                    true ->
                        xaire_step_fast_edge(
                            Fn,
                            Blk,
                            Pc,
                            Regs,
                            Blks,
                            Fuel,
                            Cyc,
                            St,
                            al_at(Ft, 1),
                            al_at(Ft, 2),
                            al_at(Ft, 3)
                        );
                    false -> xaire_step_slow_term(al_at(Blk, 4), Fn, Blk, Pc, Regs, Fuel, Cyc, St)
                end;
                4 -> xaire_step_fast_tcall(Fn, Blk, Pc, Regs, Fuel, Cyc, St, true, al_at(Ft, 1), al_at(Ft, 2));
                _ -> xaire_step_fast_tcall(Fn, Blk, Pc, Regs, Fuel, Cyc, St, nil, al_at(Ft, 1), al_at(Ft, 2))
            end
    end.

%% Main trampoline step loop (100% tail-recursive), returning (values outcome final-tc) with `xa-try` trap unwinding.
% local
% !caps: (!io !try)
% -spec xaire_step_loop(xaae_state()) -> any().
xaire_step_loop(St) ->
    xaire_resume_fast(St).

%% Coerces a parsed CLI literal argument into the raw AIR-L wrapper expected by an entry parameter's declared type.
% -spec xaire_coerce_cli_arg(any(), any()) -> any().
xaire_coerce_cli_arg(Arg, Pty) ->
    case (Pty =:= "i64") of
        true -> xaire_mk_i64(
            case is_number(Arg) of
                true -> Arg;
                false -> 0
            end
        );
        false -> case (Pty =:= "i32") of
            true -> xaire_mk_int_typed(
                case is_number(Arg) of
                    true -> Arg;
                    false -> 0
                end,
                "i32"
            );
            false -> case (Pty =:= "i16") of
                true -> xaire_mk_int_typed(
                    case is_number(Arg) of
                        true -> Arg;
                        false -> 0
                    end,
                    "i16"
                );
                false -> case (Pty =:= "i8") of
                    true -> xaire_mk_int_typed(
                        case is_number(Arg) of
                            true -> Arg;
                            false -> 0
                        end,
                        "i8"
                    );
                    false -> case (Pty =:= "f64") of
                        true -> xaire_mk_f64(
                            case is_float(Arg) of
                                true -> Arg;
                                false -> case is_number(Arg) of
                                    true -> al_f64(Arg);
                                    false -> 0.0
                                end
                            end
                        );
                        false -> case (Pty =:= "f32") of
                            true -> xaire_mk_f64(
                                xaire_round_f32(
                                    case is_float(Arg) of
                                        true -> Arg;
                                        false -> case is_number(Arg) of
                                            true -> al_f64(Arg);
                                            false -> 0.0
                                        end
                                    end
                                )
                            );
                            false -> case (Pty =:= "b1") of
                                true -> xaire_mk_b1((not (Arg =:= nil orelse Arg =:= [])));
                                false -> case (Pty =:= "ptr") of
                                    true -> xaire_mk_ptr(
                                        case is_number(Arg) of
                                            true -> Arg;
                                            false -> 0
                                        end
                                    );
                                    false -> Arg
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Coerces CLI arguments pairwise against the entry function's parameter list.
% -spec xaire_coerce_cli_args(xaae_any_list(), xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_coerce_cli_args(Args, Params, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case (Params =:= nil orelse Params =:= []) of
            true -> xaire_append(lists:reverse(Acc), Args);
            false -> xaire_coerce_cli_args(
                al_cdr(Args),
                al_cdr(Params),
                al_cons(xaire_coerce_cli_arg(al_car(Args), al_nth(1, al_car(Params))), Acc)
            )
        end
    end.

%% Writes a `raw` data section's byte sequence into virtual memory and yields the updated memory and byte length.
% -spec xaire_write_raw_bytes_loop(xaae_mem_map(), any(), xaae_int_list(), integer()) -> any().
xaire_write_raw_bytes_loop(Mem, Addr, Bs, I) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> {values, Mem, I};
        false ->
            xaire_write_raw_bytes_loop(
                xaire_write_byte(Mem, (Addr + I), al_car(Bs)),
                Addr,
                al_cdr(Bs),
                al_wrap((I + 1))
            )
    end.

%% Allocates all `xaire-raw-bytes` module data buffers into virtual memory (8-byte aligned from
%% 0x08000000) and rebinds their data labels to raw pointers.
% -spec xaire_materialize_raw_data_loop(xaae_str_list(), xaae_str_map(), xaae_mem_map(), any()) -> any().
xaire_materialize_raw_data_loop(Keys, Mdata, Mem, Dptr) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> {values, Mdata, Mem};
        false ->
            K = al_car(Keys),
            V = maps:get(K, Mdata, nil),
            case al_truthy(xaire_tag_head_p(V, 'xaire-raw-bytes')) of
                true ->
                    {values, Nmem, Nbytes} = xaire_write_raw_bytes_loop(Mem, Dptr, al_nth(1, V), 0),
                    Step = case (Nbytes =< 0) of
                        true -> 8;
                        false -> (al_div((Nbytes + 7), 8) * 8)
                    end,
                    Nmdata = al_put(Mdata, K, xaire_mk_ptr(Dptr)),
                    xaire_materialize_raw_data_loop(al_cdr(Keys), Nmdata, Nmem, (Dptr + Step));
                false -> xaire_materialize_raw_data_loop(al_cdr(Keys), Mdata, Mem, Dptr)
            end
    end.

%% Extracts the concatenated stdout string recorded in TC slot -3 when running with I/O capture enabled.
% -spec xaire_tc_captured_stdout(xaae_mem_map()) -> string().
xaire_tc_captured_stdout(Tc) ->
    Cap = maps:get(-3, Tc, nil),
    case ((is_list(Cap) andalso Cap =/= []) andalso (al_car(Cap) =:= capture)) of
        true -> bytes_concat(lists:reverse(al_cdr(Cap)));
        false -> ""
    end.

%% Materializes raw data, selects the entry function, binds coerced CLI args, and runs the step loop
%% with optional stdout capture into TC slot -3 (returning `(values outcome captured-stdout)`).
% !caps: (!io !try)
% -spec xaire_eval_module_opts(xaae_any_list(), string() | nil, xaae_any_list(), any(), boolean(), boolean()) -> {xaae_any_list(), string()}.
xaire_eval_module_opts(Mod, FnNameOpt, CliArgs, Fuel, CheckFacts, CaptureIo) ->
    Mdata0 = al_nth(2, Mod),
    Fmap = al_nth(3, Mod),
    Forder = al_nth(4, Mod),
    Fname = case (not (FnNameOpt =:= nil orelse FnNameOpt =:= [])) of
        true -> FnNameOpt;
        false -> case maps:is_key("xa_main", Fmap) of
            true -> "xa_main";
            false -> case maps:is_key("main", Fmap) of
                true -> "main";
                false -> al_list_head_or(Forder, "xa_main")
            end
        end
    end,
    EntryFn0 = maps:get(Fname, Fmap, nil),
    case (EntryFn0 =:= nil orelse EntryFn0 =:= []) of
        true -> {values, [trap, "user", ("function not found: " ++ Fname)], ""};
        false ->
            {values, EntryFn, Fmap1} = xaire_ensure_fn(EntryFn0, Fmap),
            {values, Mdata, Mem} = xaire_materialize_raw_data_loop(maps:keys(Mdata0), Mdata0, #{}, 134217728),
            Fparams = al_at(EntryFn, 2),
            Cargs = xaire_coerce_cli_args(CliArgs, Fparams, nil),
            Eblk = al_at(EntryFn, 8),
            Tc0 = xaire_tc_init(),
            Tc = case al_truthy(CaptureIo) of
                true -> al_put(Tc0, -3, [capture]);
                false -> Tc0
            end,
            {values, Ok, Env1} = xaire_bind_params_loop(
                Fparams,
                Cargs,
                xaire_new_regs(al_at(EntryFn, 9), al_at(EntryFn, 10)),
                CheckFacts,
                #{},
                Mem,
                Fname
            ),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, Env1, ""};
                false ->
                    {values, Ok2, Env2} = xaire_bind_params_loop(al_at(Eblk, 2), Cargs, Env1, CheckFacts, #{}, Mem, (Fname ++ ":entry")),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, Env2, ""};
                        false ->
                            {values, Res, FinalTc} = xaire_step_loop(
                                al_vec([
                                    EntryFn,
                                    Eblk,
                                    0,
                                    Env2,
                                    nil,
                                    nil,
                                    nil,
                                    1,
                                    #{},
                                    #{},
                                    Mem,
                                    xaire_hp_init(),
                                    Tc,
                                    Fuel,
                                    0,
                                    Mdata,
                                    Fmap1,
                                    CheckFacts,
                                    1,
                                    0,
                                    #{},
                                    nil
                                ])
                            ),
                            Erets = al_at(EntryFn, 3),
                            En = xaire_list_len(Erets),
                            Fres = case ((is_list(Res) andalso Res =/= []) andalso
                                (al_car(Res) =:= done) andalso
                                (not al_truthy(xaire_var_results_p(al_at(EntryFn, 7)))) andalso
                                (En >= 1) andalso
                                (xaire_list_len(al_cdr(Res)) < En)) of
                                true -> al_cons(done, xaire_fit_mv_vals(al_cdr(Res), En, nil));
                                false -> Res
                            end,
                            {values, Fres, xaire_tc_captured_stdout(FinalTc)}
                    end
            end
    end.

%% Materializes raw data, selects the entry function (`--call`, `xa_main`, `main`, or first func),
%% binds coerced CLI args, and starts the trampoline step loop.
% !caps: (!io !try)
% -spec xaire_eval_module(xaae_any_list(), string() | nil, xaae_any_list(), any(), boolean()) -> xaae_any_list().
xaire_eval_module(Mod, FnNameOpt, CliArgs, Fuel, CheckFacts) ->
    {values, Res, _Out} = xaire_eval_module_opts(Mod, FnNameOpt, CliArgs, Fuel, CheckFacts, nil),
    Res.

%% Parses an AIR module source string and executes it, turning parse failures into `(trap "parse" ...)` results.
% !caps: (!io !try)
% -spec xaire_run_src(any(), string() | nil, xaae_any_list(), any(), boolean()) -> xaae_any_list().
xaire_run_src(Src, FnName, Args, Fuel, CheckFacts) ->
    Mr = xaire_parse_module(Src),
    case al_truthy(xaire_err_p(Mr)) of
        true -> [trap, "parse", al_cdr(Mr)];
        false -> xaire_eval_module(al_cdr(Mr), FnName, Args, Fuel, CheckFacts)
    end.

%% Parses and runs an AIR module with stdout capture enabled, returning `(values outcome captured-stdout)`.
% !caps: (!io !try)
% -spec xaire_run_src_io(any(), string() | nil, xaae_any_list(), any(), boolean()) -> {xaae_any_list(), string()}.
xaire_run_src_io(Src, FnName, Args, Fuel, CheckFacts) ->
    Mr = xaire_parse_module(Src),
    case al_truthy(xaire_err_p(Mr)) of
        true -> {values, [trap, "parse", al_cdr(Mr)], ""};
        false -> xaire_eval_module_opts(al_cdr(Mr), FnName, Args, Fuel, CheckFacts, true)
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

al_list_head_or(nil, D) -> D;
al_list_head_or([], D) -> D;
al_list_head_or([H | _], _) -> H;
al_list_head_or(_, _) -> erlang:error(badarg).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

