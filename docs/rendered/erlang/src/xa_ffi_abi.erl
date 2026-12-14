% [Alien pure view (erlang) | 212 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_ffi_mk_extern/4, xa_ffi_mk_export/4, xa_ffi_mk_export_err/5, xa_ffi_ext_alien_name/1, xa_ffi_ext_c_sym/1, xa_ffi_ext_params/1, xa_ffi_ext_ret/1, xa_ffi_exp_c_sym/1, xa_ffi_exp_alien_fn/1, xa_ffi_exp_params/1, xa_ffi_exp_ret/1, xa_ffi_exp_on_error/1, xa_ffi_c_ident_start_p/1, xa_ffi_c_ident_cont_p/1, xa_ffi_c_ident_loop/3, xa_ffi_c_ident_p/1, xa_ffi_internal_sym_prefix/2, xa_ffi_check_c_symbol_namespace/1, xa_ffi_lib_prefix_valid_p/1, xa_ffi_list_len_loop/2, xa_ffi_list_len/1, xa_ffi_str_in_p/2, xa_ffi_type_tok/1, xa_ffi_atomic_param_type_valid_p/1, xa_ffi_param_type_valid_p/1, xa_ffi_ret_type_valid_p/1, xa_ffi_c_fn_params/1, xa_ffi_c_fn_ret/1, xa_ffi_raw_c_fn_form_p/1, xa_ffi_type_is_fpr_p/1, xa_ffi_type_to_alien_norm/1, xa_ffi_raw_type_atom/1, xa_ffi_alien_type_compat_p/4, xa_ffi_parse_c_fn_type/2, xa_ffi_parse_params_loop_opts/6, xa_ffi_parse_params_loop/4, xa_ffi_special_form_name_p/1, xa_ffi_parse_extern/1, xa_ffi_on_error_ret_valid_p/1, xa_ffi_on_error_in_range_p/2, xa_ffi_parse_export_on_error/3, xa_ffi_parse_export/1, xa_ffi_parse_callback/1, xa_ffi_count_regs_loop/3, xa_ffi_check_abi_regs/3, xa_ffi_lifecycle_names_core/1, xa_ffi_eb_rt_roots/0, xa_ffi_tgt_has_eb_host_p/1, xa_ffi_lifecycle_names/1, xa_ffi_lifecycle_names_for_tgt/2, xa_ffi_norm_sym/2, xa_ffi_type_eq_p/2, xa_ffi_param_types_eq_p/2, xa_ffi_sigs_equal_p/4, xa_ffi_internal_prefix/1, xa_ffi_libc_reserved_p/1, xa_ffi_export_reserved_why/2, xa_ffi_lifecycle_reserved_loop/1, xa_ffi_lib_prefix_reserved_why/1, xa_ffi_seed_sym_map/4, xa_ffi_validate_externs_loop/5, xa_ffi_cli_obj_val_flag_p/1, xa_ffi_cli_strict_c_abi_after_dd_p/2, xa_ffi_cli_strict_c_abi_p/0, xa_ffi_strict_i64_narrow_p/3, xa_ffi_strict_i64_err/4, xa_ffi_check_exp_params_loop_opts/7, xa_ffi_check_exp_params_loop/6, xa_ffi_optional_param_p/1, xa_ffi_fixed_target_p/3, xa_ffi_validate_exports_loop/10, xa_ffi_check_denied_caps_loop/3, xa_ffi_param_types_key_loop/2, xa_ffi_sig_type_key/2, xa_ffi_cb_sig_key/3, xa_ffi_cb_sanitize_fn/1, xa_ffi_head_is_p/2, xa_ffi_cb_names_loop/3, xa_ffi_cb_encode/1, xa_ffi_cb_canon_p/1, xa_ffi_split_loop/6, xa_ffi_split/2, xa_ffi_cb_zip_loop/3, xa_ffi_cb_decode/1, xa_ffi_push_list_ltr/2, xa_ffi_push_any/2, xa_ffi_cb_has_p/1, xa_ffi_cb_rw_expr/2, xa_ffi_cb_rw_bnds/3, xa_ffi_cb_rw_clauses/4, xa_ffi_cb_rw_list/3, xa_ffi_append_tail/2, xa_ffi_append_tail_loop/2, xa_ffi_cb_rewrite_body/1, xa_ffi_collect_cbs_loop/4, xa_ffi_push_any_ltr/2, xa_ffi_cmod_all_exprs_loop/3, xa_ffi_collect_callbacks_full/1, xa_ffi_cmod_cb_used_p/1, xa_ffi_collect_callbacks_forms/1, xa_ffi_collect_callback_map/1, xa_ffi_cb_label_of/2, xa_ffi_cb_params_2list/2, xa_ffi_cb_descs_frozen/2, xa_ffi_check_cb_params_loop_opts/6, xa_ffi_check_cb_params_loop/5, xa_ffi_validate_callbacks_loop/7, xa_ffi_has_c_fn_param_p/1, xa_ffi_extern_params_map_loop/2, xa_ffi_first_class_extern_err/2, xa_ffi_cb_mismatch_err/5, xa_ffi_cb_cond_results/3, xa_ffi_cb_prove_loop/3, xa_ffi_check_ext_call_args/5, xa_ffi_cb_env_bind_loop/5, xa_ffi_cb_env_unbind_params/2, xa_ffi_push_env_exprs/3, xa_ffi_check_cb_target_local/2, xa_ffi_check_cb_calls_loop/2, xa_ffi_push_case_bodies/3, xa_ffi_list_len_ok_p/1, xa_ffi_cmod_env_items_loop/3, xa_ffi_cb_body_env/1, xa_ffi_check_callback_call_sites/3, xa_ffi_last_elem/1, xa_ffi_check_callbacks_early/1, xa_ffi_validate_mod/1, xa_ffi_collect_decls_loop/3, xa_ffi_collect_decls/1, xa_ffi_upper_ascii_loop/4, xa_ffi_upper_ascii/1, xa_ffi_type_to_c99/1, xa_ffi_c_keyword_p/1, xa_ffi_c_stdint_name_p/1, xa_ffi_c_header_reserved_p/1, xa_ffi_sanitize_param_loop/4, xa_ffi_c_param_name/2, xa_ffi_c99_decl/2, xa_ffi_c99_dedup_param_k/3, xa_ffi_c99_dedup_param/3, xa_ffi_type_to_c99_with_cb/2, xa_ffi_c99_params_loop_cb/5, xa_ffi_c99_params_loop/4, xa_ffi_next_cb_typedef/3, xa_ffi_collect_cb_typedefs_params/6, xa_ffi_collect_cb_typedefs_decls/6, xa_ffi_emit_exports_loop_cb_pfx/4, xa_ffi_emit_exports_loop_cb/3, xa_ffi_emit_exports_loop/2, xa_ffi_join_strs/2, xa_ffi_header_export_names/2, xa_ffi_emit_header_for_tgt_opts/5, xa_ffi_emit_header_for_tgt/4, xa_ffi_emit_header_ext/3, xa_ffi_emit_header/2, xa_ffi_c_fn_ty_p/1, xa_ffi_param_ty_of/1, xa_ffi_type_size/1, xa_ffi_align_up/2, xa_ffi_classify_win64_at/4, xa_ffi_classify_win64_loop/3, xa_ffi_classify_indep8_loop/7, xa_ffi_classify_apple_a64_loop/7, xa_ffi_classify_args/3, xa_ffi_modulemap_path_safe_p/3, xa_ffi_modulemap_name_valid_p/1, xa_ffi_emit_modulemap/2, xa_ffi_collect_callbacks/1, xa_ffi_cstr_rt_map/1, xa_ffi_cstr_rt_fix_p/1, xa_ffi_cstr_rt_bail_p/1, xa_ffi_cstr_air_closure_ok/5]).

%% Construct a normalized extern-c declaration record: (extern-c alien-name c-sym params-typed ret-type).
xa_ffi_mk_extern(AlienName, CSym, ParamsTyped, RetType) ->
    ['extern-c', AlienName, CSym, ParamsTyped, RetType].

%% Construct a normalized export-c declaration record: (export-c c-sym alien-fn params-typed ret-type [on-error]).
xa_ffi_mk_export(CSym, AlienFn, ParamsTyped, RetType) ->
    ['export-c', CSym, AlienFn, ParamsTyped, RetType].

%% Construct a normalized export-c declaration record with an optional non-zero integer error sentinel at slot 5.
xa_ffi_mk_export_err(CSym, AlienFn, ParamsTyped, RetType, OnError) ->
    case ((OnError =:= nil orelse OnError =:= []) orelse (OnError =:= 0)) of
        true -> ['export-c', CSym, AlienFn, ParamsTyped, RetType];
        false -> ['export-c', CSym, AlienFn, ParamsTyped, RetType, OnError]
    end.

%% Return the Alien-side binding name of an extern-c declaration.
xa_ffi_ext_alien_name(D) ->
    al_nth(1, D).

%% Return the logical C linker symbol name of an extern-c declaration.
xa_ffi_ext_c_sym(D) ->
    al_nth(2, D).

%% Return the typed parameter list ((name . ffi-ty) ...) of an extern-c declaration.
xa_ffi_ext_params(D) ->
    al_nth(3, D).

%% Return the FFI return type string of an extern-c declaration.
xa_ffi_ext_ret(D) ->
    al_nth(4, D).

%% Return the logical C linker symbol name of an export-c declaration.
xa_ffi_exp_c_sym(D) ->
    al_nth(1, D).

%% Return the target Alien function name of an export-c declaration.
xa_ffi_exp_alien_fn(D) ->
    al_nth(2, D).

%% Return the typed parameter list ((name . ffi-ty) ...) of an export-c declaration.
xa_ffi_exp_params(D) ->
    al_nth(3, D).

%% Return the FFI return type string of an export-c declaration.
xa_ffi_exp_ret(D) ->
    al_nth(4, D).

%% Return the compile-time integer error sentinel of an export-c declaration (default 0).
xa_ffi_exp_on_error(D) ->
    T5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D))))),
    case (is_list(T5) andalso T5 =/= []) of
        true -> al_car(T5);
        false -> 0
    end.

%% Check whether an ASCII byte code is a valid C identifier leading character (`A-Z`, `a-z`, `_`).
xa_ffi_c_ident_start_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Check whether an ASCII byte code is a valid C identifier continuation character (`A-Z`, `a-z`, `0-9`, `_`).
xa_ffi_c_ident_cont_p(C) ->
    case xa_ffi_c_ident_start_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((C >= 48) andalso (C =< 57))
    end.

%% Tail-recursively verify every character in `s` from index `i` to `n` is a valid C identifier continuation.
xa_ffi_c_ident_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xa_ffi_c_ident_cont_p(al_at(S, I))) of
            true -> xa_ffi_c_ident_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Return true when `s` is a non-empty string matching `^[A-Za-z_][A-Za-z0-9_]*$`.
xa_ffi_c_ident_p(S) ->
    case (al_null(is_list(S)) orelse (al_len(S) =:= 0)) of
        true -> nil;
        false -> case al_truthy(xa_ffi_c_ident_start_p(al_at(S, 0))) of
            true -> xa_ffi_c_ident_loop(S, 1, al_len(S));
            false -> nil
        end
    end.

%% Return the first internal linker namespace matched by a C symbol spelling, or nil.
xa_ffi_internal_sym_prefix(S, Prefixes) ->
    case (Prefixes =:= nil orelse Prefixes =:= []) of
        true -> nil;
        false ->
            P = al_car(Prefixes),
            case ((al_len(S) >= al_len(P)) andalso (al_sub(S, 0, al_len(P)) =:= P)) of
                true -> P;
                false -> xa_ffi_internal_sym_prefix(S, al_cdr(Prefixes))
            end
    end.

%% Keep foreign declarations distinct from backend/runtime symbols, including after target mangling; a symbol in the
%% rt_/xa_/acr_ runtime namespaces also names that namespace in the diagnostic.
xa_ffi_check_c_symbol_namespace(S) ->
    P = xa_ffi_internal_sym_prefix(
        S,
        [
            "__alien_",
            "__xa_",
            "rt_",
            "xfn_",
            "xclo_",
            "xstr_",
            "xsym_",
            "xsymn_",
            "xbig_",
            "xbign_",
            "xen_",
            "xq_"
        ]
    ),
    Ip = xa_ffi_internal_prefix(S),
    case (P =:= nil orelse P =:= []) of
        true -> true;
        false -> case (Ip =:= nil orelse Ip =:= []) of
            true -> error(("FFI error: C symbol uses reserved internal prefix " ++ (P ++ (": " ++ S))));
            false -> error(("FFI error: C symbol uses reserved internal prefix " ++ (P ++ (": " ++ (S ++ (" (the internal runtime namespace " ++ (Ip ++ ")")))))))
        end
    end.

%% Return true when `--lib-prefix` is empty or a valid C identifier.
xa_ffi_lib_prefix_valid_p(Pfx) ->
    case is_list(Pfx) of
        true ->
            case (al_len(Pfx) =:= 0) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ffi_c_ident_p(Pfx)
            end;
        false -> nil
    end.

%% Tail-recursively compute the length of a proper list, returning -1 for improper lists.
xa_ffi_list_len_loop(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_ffi_list_len_loop(al_cdr(Xs), al_wrap((N + 1)));
            false -> -1
        end
    end.

%% Return the length of proper list `xs`, or -1 if `xs` is improper.
xa_ffi_list_len(Xs) ->
    xa_ffi_list_len_loop(Xs, 0).

%% Test whether string `s` appears in string list `xs`.
xa_ffi_str_in_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_ffi_str_in_p(S, al_cdr(Xs))
        end
    end.

%% Normalize an FFI type token to its ABI spelling, including `int` as an alias for `i64`.
xa_ffi_type_tok(X) ->
    Ty = case is_atom(X) of
        true -> string:lowercase(al_str(X));
        false -> case is_list(X) of
            true -> string:lowercase(X);
            false -> nil
        end
    end,
    case (Ty =:= "int") of
        true -> "i64";
        false -> Ty
    end.

%% Return true when `ty` is in the closed atomic FFI parameter type subset (excludes `void` and `c-fn`).
xa_ffi_atomic_param_type_valid_p(Ty) ->
    (is_list(Ty) andalso
        ((Ty =:= "i64") orelse
            (Ty =:= "u64") orelse
            (Ty =:= "i32") orelse
            (Ty =:= "u32") orelse
            (Ty =:= "f64") orelse
            (Ty =:= "f32") orelse
            (Ty =:= "bool") orelse
            (Ty =:= "c-ptr") orelse
            (Ty =:= "c-str") orelse
            (Ty =:= "c-bytes") orelse
            (Ty =:= "c-mut-bytes"))).

%% Return true when `ty` is a valid FFI parameter type (atomic or structured `c-fn` callback).
xa_ffi_param_type_valid_p(Ty) ->
    case xa_ffi_atomic_param_type_valid_p(Ty) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_ffi_c_fn_ty_p(Ty)
    end.

%% Return true when `ty` is in the closed FFI return type subset (excludes `c-str` and `c-fn`).
xa_ffi_ret_type_valid_p(Ty) ->
    (is_list(Ty) andalso
        ((Ty =:= "i64") orelse
            (Ty =:= "u64") orelse
            (Ty =:= "i32") orelse
            (Ty =:= "u32") orelse
            (Ty =:= "f64") orelse
            (Ty =:= "f32") orelse
            (Ty =:= "bool") orelse
            (Ty =:= "c-ptr") orelse
            (Ty =:= "void"))).

%% Return the parameter list `((name . ffi-ty) ...)` of a structured `(c-fn ...)` type AST.
xa_ffi_c_fn_params(Fty) ->
    al_nth(1, Fty).

%% Return the return type string of a structured `(c-fn ...)` type AST.
xa_ffi_c_fn_ret(Fty) ->
    al_nth(2, Fty).

%% Return true when raw S-expression `x` has head symbol `c-fn` (case-insensitive).
xa_ffi_raw_c_fn_form_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (string:lowercase(al_str(al_car(X))) =:= "c-fn")).

%% Return true when FFI type `ty` is passed/returned in a floating-point register (`f64` or `f32`).
xa_ffi_type_is_fpr_p(Ty) ->
    (is_list(Ty) andalso ((Ty =:= "f64") orelse (Ty =:= "f32"))).

%% Map an FFI boundary type (atomic string or `c-fn`) to its gradual-type normal form. Only `i32`/`u32` values always
%% fit the 61-bit fixnum `1` (int/i64); `i64`, `u64`, `c-ptr` and `c-fn` words marshal to a BigInt outside
%% [-2^60, 2^60-1], so they normalize to `0` (any) and never get a fixnum guard; else `"f64"`, `"bool"`, `"str"`.
xa_ffi_type_to_alien_norm(Ty) ->
    case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
        true -> 0;
        false -> case ((Ty =:= "i32") orelse (Ty =:= "u32")) of
            true -> 1;
            false -> case ((Ty =:= "f64") orelse (Ty =:= "f32")) of
                true -> "f64";
                false -> case (Ty =:= "bool") of
                    true -> "bool";
                    false -> case ((Ty =:= "c-str") orelse (Ty =:= "c-bytes")) of
                        true -> "str";
                        false -> case (Ty =:= "c-mut-bytes") of
                            true -> "mut-bytes";
                            false -> 0
                        end
                    end
                end
            end
        end
    end.

%% Extract the lowercased atomic raw type symbol string from `raw-ty`, or nil if absent/compound.
xa_ffi_raw_type_atom(RawTy) ->
    case (RawTy =:= nil orelse RawTy =:= []) of
        true -> nil;
        false -> case is_atom(RawTy) of
            true -> string:lowercase(al_str(RawTy));
            false -> case is_list(RawTy) of
                true -> string:lowercase(RawTy);
                false -> nil
            end
        end
    end.

%% Check exact §3.2 Alien type compatibility between an FFI boundary type and an Alien param/return annotation. `any`,
%% unannotated, and exact `int` (`norm-ty = "int"`) targets carry the full 64-bit range of `i64`/`u64`/`c-ptr` (BigInt
%% outside the fixnum range); `i64` and `fixnum` (`norm-ty = 1`) are the 61-bit checked form, rejected for `u64`/`c-ptr`.
xa_ffi_alien_type_compat_p(FfiTy, NormTy, RawTy, IsRetP) ->
    Ratom = xa_ffi_raw_type_atom(RawTy),
    case (al_truthy(IsRetP) andalso (FfiTy =:= "void")) of
        true -> true;
        false -> case ((NormTy =:= 0) andalso ((Ratom =:= nil orelse Ratom =:= []) orelse (Ratom =:= "any"))) of
            true -> true;
            false -> case (FfiTy =:= "i64") of
                true -> (((NormTy =:= 1) orelse (NormTy =:= "int")) andalso
                    ((Ratom =:= nil orelse Ratom =:= []) orelse
                        (Ratom =:= "int") orelse
                        (Ratom =:= "i64") orelse
                        (Ratom =:= "fixnum")));
                false -> case ((FfiTy =:= "u64") orelse (FfiTy =:= "c-ptr")) of
                    true -> ((NormTy =:= "int") andalso ((Ratom =:= nil orelse Ratom =:= []) orelse (Ratom =:= "int")));
                    false -> case ((FfiTy =:= "i32") orelse (FfiTy =:= "u32")) of
                        true -> (((NormTy =:= 1) orelse (NormTy =:= "int")) andalso
                            ((Ratom =:= nil orelse Ratom =:= []) orelse
                                (Ratom =:= "i64") orelse
                                (Ratom =:= "int") orelse
                                (Ratom =:= "fixnum")));
                        false -> case ((FfiTy =:= "f64") orelse (FfiTy =:= "f32")) of
                            true -> (NormTy =:= "f64");
                            false -> case (FfiTy =:= "bool") of
                                true -> (NormTy =:= "bool");
                                false -> case ((FfiTy =:= "c-str") orelse (FfiTy =:= "c-bytes")) of
                                    true -> (NormTy =:= "str");
                                    false -> case (FfiTy =:= "c-mut-bytes") of
                                        true -> (NormTy =:= "mut-bytes");
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parse and validate a structured `(c-fn ((p0 ty0) ...) -> ret-ty)` callback type (non-nested atomic members only in v2.0).
xa_ffi_parse_c_fn_type(Raw, Ctx) ->
    case (al_null((is_list(Raw) andalso Raw =/= [])) orelse (not (xa_ffi_list_len(Raw) =:= 4))) of
        true -> error(("FFI error in " ++ (Ctx ++ ": c-fn type requires (c-fn ((p0 ty0) ...) -> ret-ty)")));
        false ->
            RawPs = al_nth(1, Raw),
            Arrow = al_nth(2, Raw),
            RawRet = al_nth(3, Raw),
            case (xa_ffi_list_len(RawPs) < 0) of
                true -> error(("FFI error in " ++ (Ctx ++ ": c-fn parameter list must be a proper list")));
                false -> case (xa_ffi_list_len(RawPs) > 16) of
                    true -> error(("FFI error in " ++ (Ctx ++ ": c-fn has too many parameters (max 16)")));
                    false -> case (al_null(is_atom(Arrow)) orelse (not (al_str(Arrow) =:= "->"))) of
                        true -> error(("FFI error in " ++ (Ctx ++ ": c-fn expected -> before return type")));
                        false -> case al_truthy(xa_ffi_raw_c_fn_form_p(RawRet)) of
                            true -> error(("FFI error in " ++ (Ctx ++ ": nested c-fn return types are not supported in v2.0")));
                            false -> Ps = xa_ffi_parse_params_loop_opts(RawPs, nil, nil, (Ctx ++ " c-fn"), nil, true),
                            Rty = xa_ffi_type_tok(RawRet),
                            case ((Rty =:= "c-str") orelse (Rty =:= "c-bytes") orelse (Rty =:= "c-mut-bytes")) of
                                true -> error(("FFI error in " ++ (Ctx ++ (": " ++ (Rty ++ " is param-only and disallowed as c-fn return type")))));
                                false -> case al_null(xa_ffi_ret_type_valid_p(Rty)) of
                                    true -> error(("FFI error in " ++ (Ctx ++ (": invalid c-fn return type " ++ al_str(RawRet)))));
                                    false -> ['c-fn', Ps, Rty]
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)`, optionally allowing `c-fn`.
xa_ffi_parse_params_loop_opts(Ps, Seen, Acc, Ctx, AllowCfn, InCfn) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            case (al_null((is_list(P) andalso P =/= [])) orelse
                (not (xa_ffi_list_len(P) =:= 2)) orelse
                al_null(is_atom(al_car(P)))) of
                true -> error(("FFI error in " ++ (Ctx ++ ": parameter must be (name type)")));
                false ->
                    Pnm = al_str(al_car(P)),
                    RawTy = al_nth(1, P),
                    case al_truthy(xa_ffi_str_in_p(Pnm, Seen)) of
                        true -> error(("FFI error in " ++ (Ctx ++ (": duplicate parameter name " ++ Pnm))));
                        false -> case al_truthy(xa_ffi_raw_c_fn_form_p(RawTy)) of
                            true -> case al_truthy(InCfn) of
                                true -> error(("FFI error in " ++ (Ctx ++ ": nested c-fn callback types are not supported in v2.0")));
                                false -> case (AllowCfn =:= nil orelse AllowCfn =:= []) of
                                    true -> error(("FFI error in " ++ (Ctx ++ ": c-fn callback types are only allowed in extern-c parameters in v2.0")));
                                    false -> Cfn = xa_ffi_parse_c_fn_type(RawTy, Ctx),
                                    xa_ffi_parse_params_loop_opts(
                                        al_cdr(Ps),
                                        al_cons(Pnm, Seen),
                                        al_cons(al_cons(Pnm, Cfn), Acc),
                                        Ctx,
                                        AllowCfn,
                                        InCfn
                                    )
                                end
                            end;
                            false -> Ty = xa_ffi_type_tok(RawTy),
                            case (Ty =:= "void") of
                                true -> error(("FFI error in " ++ (Ctx ++ ": void is only allowed as a return type")));
                                false -> case (((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) andalso
                                    (al_truthy(AllowCfn) orelse al_truthy(InCfn))) of
                                    true -> error(("FFI error in " ++ (Ctx ++ (": " ++ (Ty ++ " is only supported in export-c parameters in v1")))));
                                    false -> case al_null(xa_ffi_atomic_param_type_valid_p(Ty)) of
                                        true -> error(("FFI error in " ++ (Ctx ++ (": invalid FFI parameter type " ++ al_str(RawTy)))));
                                        false -> xa_ffi_parse_params_loop_opts(
                                            al_cdr(Ps),
                                            al_cons(Pnm, Seen),
                                            al_cons(al_cons(Pnm, Ty), Acc),
                                            Ctx,
                                            AllowCfn,
                                            InCfn
                                        )
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Parse and validate a typed FFI parameter list `((p0 ty0) ...)` into `((name . ffi-ty) ...)` (atomic types only).
xa_ffi_parse_params_loop(Ps, Seen, Acc, Ctx) ->
    xa_ffi_parse_params_loop_opts(Ps, Seen, Acc, Ctx, nil, nil).

%% Return true when downcased name `low` is a special form, a definition or reader form, or a reserved keyword (`if`,
%% `let`, `quote`, `lambda`, `setq`, `while`, `def`, `defmacro`, `match`, `fn`, ...): such a form is dispatched before
%% any call, so an extern-c binding of that name could never be called.
xa_ffi_special_form_name_p(Low) ->
    xa_ffi_str_in_p(
        Low,
        [
            "quote",
            "quasiquote",
            "unquote",
            "unquote-splicing",
            "if",
            "cond",
            "case",
            "match",
            "recv-match",
            "let",
            "let*",
            "par-let",
            "mv-let",
            "bind",
            "lambda",
            "fn",
            "progn",
            "and",
            "or",
            "def",
            "def-",
            "defun",
            "defun-local",
            "defmacro",
            "struct",
            "defstruct",
            "data",
            "module",
            "import",
            "export",
            "setq",
            "defvar",
            "while",
            "with-arena",
            "catch-return",
            "return-val",
            "values",
            "future",
            "->>",
            "extern-c",
            "export-c",
            "ffi-callback"
        ]
    ).

%% Parse and validate a top-level `(extern-c alien-name "c_sym" ((p0 ty0) ...) -> ret-ty)` form.
xa_ffi_parse_extern(Form) ->
    case (al_null((is_list(Form) andalso Form =/= [])) orelse (not (xa_ffi_list_len(Form) =:= 6))) of
        true -> error("FFI error: extern-c requires (extern-c alien-name \"c_sym\" ((p0 ty0) ...) -> ret-ty)");
        false ->
            AnameSym = al_nth(1, Form),
            CSym = al_nth(2, Form),
            RawPs = al_nth(3, Form),
            Arrow = al_nth(4, Form),
            RawRet = al_nth(5, Form),
            case (al_null(is_atom(AnameSym)) orelse
                (AnameSym =:= nil orelse AnameSym =:= []) orelse
                (AnameSym =:= true)) of
                true -> error("FFI error: extern-c alien-name must be a non-reserved symbol");
                false -> case (string:lowercase(al_str(AnameSym)) =:= "ffi-callback") of
                    true -> error("FFI error: extern-c alien-name ffi-callback is a reserved form");
                    false -> case al_truthy(xa_ffi_special_form_name_p(string:lowercase(al_str(AnameSym)))) of
                        true -> error(("FFI error: extern-c alien-name " ++ (al_str(AnameSym) ++ " is a special form or reserved keyword (the form would shadow every call)")));
                        false -> case al_truthy(begin
                            Low = string:lowercase(al_str(AnameSym)),
                            ((al_len(Low) >= 5) andalso (al_sub(Low, 0, 5) =:= "__xa_"))
                        end) of
                            true -> error(("FFI error: extern-c alien-name cannot start with __xa_: " ++ al_str(AnameSym)));
                            false -> case al_null(xa_ffi_c_ident_p(CSym)) of
                                true -> error(("FFI error: extern-c C symbol must be a valid C identifier: " ++ al_str(CSym)));
                                false -> case (xa_ffi_list_len(RawPs) < 0) of
                                    true -> error(("FFI error in extern-c " ++ (al_str(AnameSym) ++ ": parameter list must be a proper list")));
                                    false -> case (xa_ffi_list_len(RawPs) > 16) of
                                        true -> error(("FFI error in extern-c " ++ (al_str(AnameSym) ++ (": too many parameters (" ++ (al_str(xa_ffi_list_len(RawPs)) ++ ", max 16)")))));
                                        false -> case (al_null(is_atom(Arrow)) orelse (not (al_str(Arrow) =:= "->"))) of
                                            true -> error(("FFI error in extern-c " ++ (al_str(AnameSym) ++ ": expected -> before return type")));
                                            false -> case al_truthy(xa_ffi_raw_c_fn_form_p(RawRet)) of
                                                true -> error(("FFI error in extern-c " ++ (al_str(AnameSym) ++ ": c-fn is not allowed as a return type in v2.0")));
                                                false -> _Ns = xa_ffi_check_c_symbol_namespace(CSym),
                                                Ctx = ("extern-c " ++ al_str(AnameSym)),
                                                Params = xa_ffi_parse_params_loop_opts(RawPs, nil, nil, Ctx, true, nil),
                                                Rty = xa_ffi_type_tok(RawRet),
                                                case ((Rty =:= "c-str") orelse (Rty =:= "c-bytes") orelse (Rty =:= "c-mut-bytes")) of
                                                    true -> error(("FFI error in " ++ (Ctx ++ (": " ++ (Rty ++ " is param-only and disallowed as return type in v1")))));
                                                    false -> case al_null(xa_ffi_ret_type_valid_p(Rty)) of
                                                        true -> error(("FFI error in " ++ (Ctx ++ (": invalid FFI return type " ++ al_str(RawRet)))));
                                                        false -> xa_ffi_mk_extern(al_str(AnameSym), CSym, Params, Rty)
                                                    end
                                                end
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

%% Return true when FFI return type `rty` supports a custom integer/pointer `:on-error` sentinel.
xa_ffi_on_error_ret_valid_p(Rty) ->
    (is_list(Rty) andalso
        ((Rty =:= "i64") orelse
            (Rty =:= "u64") orelse
            (Rty =:= "i32") orelse
            (Rty =:= "u32") orelse
            (Rty =:= "c-ptr"))).

%% Return true when integer `v` fits in the exact signed or unsigned range of FFI return type `rty`.
xa_ffi_on_error_in_range_p(Rty, V) ->
    case (Rty =:= "i32") of
        true -> ((V >= -2147483648) andalso (V =< 2147483647));
        false -> case (Rty =:= "u32") of
            true -> ((V >= 0) andalso (V =< 4294967295));
            false -> case (Rty =:= "i64") of
                true -> ((V >= -9223372036854775808) andalso (V =< 9223372036854775807));
                false -> case ((Rty =:= "u64") orelse (Rty =:= "c-ptr")) of
                    true -> ((V >= 0) andalso (V =< 18446744073709551615));
                    false -> nil
                end
            end
        end
    end.

%% Validate the optional trailing `:on-error <const-int>` clause of an 8-element `export-c` form.
xa_ffi_parse_export_on_error(Form, Ctx, Rty) ->
    Kw = al_nth(6, Form),
    Val = al_nth(7, Form),
    case (al_null(is_atom(Kw)) orelse (not (string:lowercase(al_str(Kw)) =:= ":on-error"))) of
        true -> error(("FFI error in " ++ (Ctx ++ (": unknown export-c option " ++ (al_str(Kw) ++ " (expected :on-error <const-int>)")))));
        false -> case al_null(xa_ffi_on_error_ret_valid_p(Rty)) of
            true -> error(("FFI error in " ++ (Ctx ++ (": :on-error is only allowed on integer/pointer return types (i64, int, u64, i32, u32, c-ptr), not " ++ Rty))));
            false -> case (al_null(is_number(Val)) orelse is_float(Val)) of
                true -> error(("FFI error in " ++ (Ctx ++ (": :on-error value must be a compile-time integer literal, got " ++ al_str(Val)))));
                false -> case al_null(xa_ffi_on_error_in_range_p(Rty, Val)) of
                    true -> error(("FFI error in " ++ (Ctx ++ (": :on-error value " ++ (al_str(Val) ++ (" is out of range for return type " ++ Rty))))));
                    false -> Val
                end
            end
        end
    end.

%% Parse and validate a top-level `(export-c "c_sym" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])` form.
xa_ffi_parse_export(Form) ->
    Flen = case (is_list(Form) andalso Form =/= []) of
        true -> xa_ffi_list_len(Form);
        false -> -1
    end,
    case (not ((Flen =:= 6) orelse (Flen =:= 8))) of
        true -> error("FFI error: export-c requires (export-c \"c_sym\" alien-fn ((p0 ty0) ...) -> ret-ty [:on-error <const-int>])");
        false ->
            CSym = al_nth(1, Form),
            AfnSym = al_nth(2, Form),
            RawPs = al_nth(3, Form),
            Arrow = al_nth(4, Form),
            RawRet = al_nth(5, Form),
            case al_null(xa_ffi_c_ident_p(CSym)) of
                true -> error(("FFI error: export-c C symbol must be a valid C identifier: " ++ al_str(CSym)));
                false -> case (al_null(is_atom(AfnSym)) orelse (AfnSym =:= nil orelse AfnSym =:= []) orelse (AfnSym =:= true)) of
                    true -> error("FFI error: export-c target function must be a non-reserved symbol");
                    false -> case (xa_ffi_list_len(RawPs) < 0) of
                        true -> error(("FFI error in export-c " ++ (CSym ++ ": parameter list must be a proper list")));
                        false -> case (xa_ffi_list_len(RawPs) > 16) of
                            true -> error(("FFI error in export-c " ++ (CSym ++ (": too many parameters (" ++ (al_str(xa_ffi_list_len(RawPs)) ++ ", max 16)")))));
                            false -> case (al_null(is_atom(Arrow)) orelse (not (al_str(Arrow) =:= "->"))) of
                                true -> error(("FFI error in export-c " ++ (CSym ++ ": expected -> before return type")));
                                false -> case al_truthy(xa_ffi_raw_c_fn_form_p(RawRet)) of
                                    true -> error(("FFI error in export-c " ++ (CSym ++ ": c-fn is not allowed as a return type in v2.0")));
                                    false -> _Ns = xa_ffi_check_c_symbol_namespace(CSym),
                                    Ctx = ("export-c " ++ CSym),
                                    Params = xa_ffi_parse_params_loop_opts(RawPs, nil, nil, Ctx, nil, nil),
                                    Rty = xa_ffi_type_tok(RawRet),
                                    case ((Rty =:= "c-str") orelse (Rty =:= "c-bytes") orelse (Rty =:= "c-mut-bytes")) of
                                        true -> error(("FFI error in " ++ (Ctx ++ (": " ++ (Rty ++ " is param-only and disallowed as return type in v1")))));
                                        false -> case al_null(xa_ffi_ret_type_valid_p(Rty)) of
                                            true -> error(("FFI error in " ++ (Ctx ++ (": invalid FFI return type " ++ al_str(RawRet)))));
                                            false -> OnErr = case (Flen =:= 8) of
                                                true -> xa_ffi_parse_export_on_error(Form, Ctx, Rty);
                                                false -> 0
                                            end,
                                            xa_ffi_mk_export_err(CSym, al_str(AfnSym), Params, Rty, OnErr)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Parse and validate a compile-time `(ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)` expression form.
xa_ffi_parse_callback(Form) ->
    case (al_null((is_list(Form) andalso Form =/= [])) orelse (not (xa_ffi_list_len(Form) =:= 5))) of
        true -> error("FFI error: ffi-callback requires (ffi-callback alien-fn ((p0 ty0) ...) -> ret-ty)");
        false ->
            AfnSym = al_nth(1, Form),
            RawPs = al_nth(2, Form),
            Arrow = al_nth(3, Form),
            RawRet = al_nth(4, Form),
            case ((is_list(AfnSym) andalso AfnSym =/= []) andalso
                is_atom(al_car(AfnSym)) andalso
                (string:lowercase(al_str(al_car(AfnSym))) =:= "lambda")) of
                true -> error("FFI error: ffi-callback target must be a top-level def function (lambdas/closures are not allowed)");
                false -> case (al_null(is_atom(AfnSym)) orelse (AfnSym =:= nil orelse AfnSym =:= []) orelse (AfnSym =:= true)) of
                    true -> error("FFI error: ffi-callback target must be a top-level def function symbol");
                    false -> case (xa_ffi_list_len(RawPs) < 0) of
                        true -> error(("FFI error in ffi-callback " ++ (al_str(AfnSym) ++ ": parameter list must be a proper list")));
                        false -> case (xa_ffi_list_len(RawPs) > 16) of
                            true -> error(("FFI error in ffi-callback " ++ (al_str(AfnSym) ++ (": too many parameters (" ++ (al_str(xa_ffi_list_len(RawPs)) ++ ", max 16)")))));
                            false -> case (al_null(is_atom(Arrow)) orelse (not (al_str(Arrow) =:= "->"))) of
                                true -> error(("FFI error in ffi-callback " ++ (al_str(AfnSym) ++ ": expected -> before return type")));
                                false -> case al_truthy(xa_ffi_raw_c_fn_form_p(RawRet)) of
                                    true -> error(("FFI error in ffi-callback " ++ (al_str(AfnSym) ++ ": c-fn is not allowed as a return type in v2.0")));
                                    false -> Ctx = ("ffi-callback " ++ al_str(AfnSym)),
                                    Params = xa_ffi_parse_params_loop_opts(RawPs, nil, nil, Ctx, nil, true),
                                    Rty = xa_ffi_type_tok(RawRet),
                                    case ((Rty =:= "c-str") orelse (Rty =:= "c-bytes") orelse (Rty =:= "c-mut-bytes")) of
                                        true -> error(("FFI error in " ++ (Ctx ++ (": " ++ (Rty ++ " is param-only and disallowed as return type in v1")))));
                                        false -> case al_null(xa_ffi_ret_type_valid_p(Rty)) of
                                            true -> error(("FFI error in " ++ (Ctx ++ (": invalid FFI return type " ++ al_str(RawRet)))));
                                            false -> ['ffi-callback', al_str(AfnSym), Params, Rty]
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Tail-recursively count GPR and FPR arguments in a typed FFI parameter list.
xa_ffi_count_regs_loop(Params, Gpr, Fpr) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Gpr, Fpr);
        false ->
            Ty = al_cdr(al_car(Params)),
            case al_truthy(xa_ffi_type_is_fpr_p(Ty)) of
                true -> xa_ffi_count_regs_loop(al_cdr(Params), Gpr, al_wrap((Fpr + 1)));
                false -> xa_ffi_count_regs_loop(al_cdr(Params), al_wrap((Gpr + 1)), Fpr)
            end
    end.

%% Enforce FFI v2 C ABI parameter limits (0..16 parameters on all targets).
xa_ffi_check_abi_regs(Params, Isa, Ctx) ->
    N = xa_ffi_list_len(Params),
    case (N > 16) of
        true -> error(("FFI error in " ++ (Ctx ++ (": too many parameters (" ++ (al_str(N) ++ ", max 16)")))));
        false -> true
    end.

%% Return the 5 core C lifecycle export names with `--lib-prefix` applied (used on Win64 and Wasm32).
xa_ffi_lifecycle_names_core(LibPfx) ->
    [
        (LibPfx ++ "alien_abi_version"),
        (LibPfx ++ "alien_lib_init"),
        (LibPfx ++ "alien_lib_thread_detach"),
        (LibPfx ++ "alien_lib_shutdown"),
        (LibPfx ++ "alien_last_error")
    ].

%% Return the 13 R2 ext-bytes runtime routine names rooted by POSIX `--lib` lifecycle wrappers.
xa_ffi_eb_rt_roots() ->
    [
        "rt_lib_ext_bytes_registry_init",
        "rt_lib_ext_bytes_bind_registry",
        "rt_lib_ext_bytes_disable_host_reg",
        "rt_lib_ext_bytes_set_va_cap",
        "rt_lib_ext_bytes_va_reserve",
        "rt_lib_ext_bytes_va_release",
        "rt_lib_ext_bytes_va_quarantine_raw",
        "rt_lib_ext_bytes_register",
        "rt_lib_ext_bytes_pin",
        "rt_lib_ext_bytes_unpin",
        "rt_lib_ext_bytes_revoke",
        "rt_lib_ext_bytes_force_revoke_tag",
        "rt_lib_ext_bytes_force_revoke_thread"
    ].

%% Return true when `tgt-desc` supports the 13 POSIX native R2 ext-bytes host-mapping lifecycle exports.
xa_ffi_tgt_has_eb_host_p(TgtDesc) ->
    ((TgtDesc =:= nil orelse TgtDesc =:= []) orelse
        ((not al_truthy(xa_tgt_wasm_p(TgtDesc))) andalso (not al_truthy(xa_tgt_win64_abi_p(TgtDesc))))).

%% Return the 18 logical C lifecycle export names (5 core + 13 R2 ext-bytes) with `--lib-prefix` applied.
xa_ffi_lifecycle_names(LibPfx) ->
    xa_append_fast(
        xa_ffi_lifecycle_names_core(LibPfx),
        [
            (LibPfx ++ "alien_ext_bytes_registry_init"),
            (LibPfx ++ "alien_ext_bytes_bind_registry"),
            (LibPfx ++ "alien_ext_bytes_disable_host_reg"),
            (LibPfx ++ "alien_ext_bytes_set_va_cap"),
            (LibPfx ++ "alien_ext_bytes_va_reserve"),
            (LibPfx ++ "alien_ext_bytes_va_release"),
            (LibPfx ++ "alien_ext_bytes_va_quarantine_raw"),
            (LibPfx ++ "alien_ext_bytes_register"),
            (LibPfx ++ "alien_ext_bytes_pin"),
            (LibPfx ++ "alien_ext_bytes_unpin"),
            (LibPfx ++ "alien_ext_bytes_revoke"),
            (LibPfx ++ "alien_ext_bytes_force_revoke_tag"),
            (LibPfx ++ "alien_ext_bytes_force_revoke_thread")
        ]
    ).

%% Target-aware lifecycle export list: 18 names on POSIX native targets, 5 core names on Win64 and Wasm32.
xa_ffi_lifecycle_names_for_tgt(LibPfx, TgtDesc) ->
    case al_truthy(xa_ffi_tgt_has_eb_host_p(TgtDesc)) of
        true -> xa_ffi_lifecycle_names(LibPfx);
        false -> xa_ffi_lifecycle_names_core(LibPfx)
    end.

%% Normalize a logical C symbol name to its target linker symbol name by prepending `sym-pfx`.
xa_ffi_norm_sym(SymPfx, CName) ->
    (SymPfx ++ CName).

%% Compare two FFI types (atomic strings or structured `c-fn` ASTs) for structural equality (ignoring param names).
xa_ffi_type_eq_p(T1, T2) ->
    case (al_truthy(xa_ffi_c_fn_ty_p(T1)) andalso al_truthy(xa_ffi_c_fn_ty_p(T2))) of
        true -> xa_ffi_sigs_equal_p(
            xa_ffi_c_fn_params(T1),
            xa_ffi_c_fn_ret(T1),
            xa_ffi_c_fn_params(T2),
            xa_ffi_c_fn_ret(T2)
        );
        false -> (T1 =:= T2)
    end.

%% Compare two FFI parameter lists for structurally identical boundary type sequences.
xa_ffi_param_types_eq_p(P1, P2) ->
    case ((P1 =:= nil orelse P1 =:= []) andalso (P2 =:= nil orelse P2 =:= [])) of
        true -> true;
        false -> case ((P1 =:= nil orelse P1 =:= []) orelse (P2 =:= nil orelse P2 =:= [])) of
            true -> nil;
            false -> case al_truthy(xa_ffi_type_eq_p(al_cdr(al_car(P1)), al_cdr(al_car(P2)))) of
                true -> xa_ffi_param_types_eq_p(al_cdr(P1), al_cdr(P2));
                false -> nil
            end
        end
    end.

%% Return true when two FFI declarations have structurally identical C parameter types and return type.
xa_ffi_sigs_equal_p(P1, R1, P2, R2) ->
    case al_truthy(xa_ffi_type_eq_p(R1, R2)) of
        true ->
            xa_ffi_param_types_eq_p(P1, P2);
        false -> nil
    end.

%% Return the internal runtime namespace prefix ("rt_", "xa_" or "acr_") that C symbol s starts with, or nil:
%% the compiled object defines its runtime routines, trampolines and globals under these prefixes.
xa_ffi_internal_prefix(S) ->
    case ((al_len(S) >= 3) andalso (al_sub(S, 0, 3) =:= "rt_")) of
        true -> "rt_";
        false -> case ((al_len(S) >= 3) andalso (al_sub(S, 0, 3) =:= "xa_")) of
            true -> "xa_";
            false -> case ((al_len(S) >= 4) andalso (al_sub(S, 0, 4) =:= "acr_")) of
                true -> "acr_";
                false -> nil
            end
        end
    end.

%% Test whether s is a core libc/libm/loader symbol that a library export must never interpose process-wide.
xa_ffi_libc_reserved_p(S) ->
    xa_ffi_str_in_p(
        S,
        [
            "malloc",
            "free",
            "calloc",
            "realloc",
            "reallocarray",
            "posix_memalign",
            "aligned_alloc",
            "memalign",
            "valloc",
            "pvalloc",
            "malloc_usable_size",
            "memcpy",
            "memmove",
            "memset",
            "memcmp",
            "memchr",
            "strlen",
            "strnlen",
            "strcmp",
            "strncmp",
            "strcpy",
            "strncpy",
            "strcat",
            "strdup",
            "strndup",
            "strchr",
            "strrchr",
            "strstr",
            "abort",
            "exit",
            "_exit",
            "_Exit",
            "atexit",
            "at_quick_exit",
            "quick_exit",
            "errno",
            "environ",
            "getauxval",
            "dlopen",
            "dlsym",
            "dlclose",
            "dlerror",
            "dladdr",
            "signal",
            "sigaction",
            "sigprocmask",
            "raise",
            "fork",
            "vfork",
            "execve",
            "execvp",
            "system",
            "getpid",
            "gettid",
            "syscall",
            "setjmp",
            "longjmp",
            "sigsetjmp",
            "siglongjmp",
            "printf",
            "fprintf",
            "sprintf",
            "snprintf",
            "puts",
            "fputs",
            "fwrite",
            "fread",
            "fflush",
            "fopen",
            "fclose",
            "stdin",
            "stdout",
            "stderr",
            "_init",
            "_fini"
        ]
    ).

%% Explain why an export-c C symbol is reserved (internal runtime namespace, C-reserved identifier, the pthread or
%% runtime-import namespace, or a core libc name whose global definition would interpose the host process), or nil.
xa_ffi_export_reserved_why(S, PalImports) ->
    Ip = xa_ffi_internal_prefix(S),
    case (not (Ip =:= nil orelse Ip =:= [])) of
        true -> ("the internal runtime namespace " ++ Ip);
        false -> case ((al_len(S) >= 2) andalso (al_sub(S, 0, 2) =:= "__")) of
            true -> "a reserved C identifier (leading __)";
            false -> case ((al_len(S) >= 2) andalso
                (al_at(S, 0) =:= 95) andalso
                (al_at(S, 1) >= 65) andalso
                (al_at(S, 1) =< 90)) of
                true -> "a reserved C identifier (leading _ and an uppercase letter)";
                false -> case ((al_len(S) >= 8) andalso (al_sub(S, 0, 8) =:= "pthread_")) of
                    true -> "the pthread namespace the runtime imports";
                    false -> case al_truthy(xa_ffi_str_in_p(S, PalImports)) of
                        true -> "a libc/libSystem symbol the Alien runtime imports";
                        false -> case al_truthy(xa_ffi_libc_reserved_p(S)) of
                            true -> "a core libc/loader symbol (a global definition would interpose it)";
                            false -> case ((al_len(S) >= 1) andalso (al_at(S, 0) =:= 95) andalso (not (S =:= "_start"))) of
                                true -> "a reserved C file-scope identifier (leading _)";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return the first reserved-name explanation (`<symbol> is reserved: <why>`) among the generated lifecycle symbol
%% names, or nil.
xa_ffi_lifecycle_reserved_loop(Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> nil;
        false ->
            Why = xa_ffi_export_reserved_why(al_car(Names), nil),
            case (Why =:= nil orelse Why =:= []) of
                true -> xa_ffi_lifecycle_reserved_loop(al_cdr(Names));
                false -> (al_car(Names) ++ (" is reserved: " ++ Why))
            end
    end.

%% Explain why `--lib-prefix` pfx is reserved, or nil: a leading underscore is reserved for C file-scope identifiers
%% (and turns into a double underscore in Apple Mach-O names), and every generated lifecycle symbol (pfx +
%% alien_lib_init, ...) must pass the export-c reserved-name rules (runtime rt_/xa_/acr_ namespaces, __, _[A-Z],
%% pthread_).
xa_ffi_lib_prefix_reserved_why(Pfx) ->
    case ((not is_list(Pfx)) orelse (al_len(Pfx) =:= 0)) of
        true -> nil;
        false -> case (al_at(Pfx, 0) =:= 95) of
            true -> "a leading underscore is reserved for C file-scope identifiers";
            false -> xa_ffi_lifecycle_reserved_loop(xa_ffi_lifecycle_names(Pfx))
        end
    end.

%% Seed a symbol collision map with a list of normalized reserved/lifecycle symbol names.
xa_ffi_seed_sym_map(Names, SymPfx, Tag, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false ->
            Nsym = xa_ffi_norm_sym(SymPfx, al_car(Names)),
            Hit = xa_sb_get_val(Nsym, Tbl),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> error(("FFI error: linker symbol collision on " ++ Nsym));
                false -> xa_ffi_seed_sym_map(al_cdr(Names), SymPfx, Tag, xa_sb_put(Nsym, al_cons(Tag, al_car(Names)), Tbl))
            end
    end.

%% Validate all `(extern-c ...)` declarations for ABI limits, internal runtime namespaces (an rt_/xa_/acr_ import
%% would bind to the object's own routine with the C ABI), duplicate or function-shadowing Alien bindings, and linker
%% symbol collisions.
xa_ffi_validate_externs_loop(Exts, Isa, SymPfx, Funs, Tbl) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> Tbl;
        false ->
            D = al_car(Exts),
            Anm = xa_ffi_ext_alien_name(D),
            Csym = xa_ffi_ext_c_sym(D),
            Ps = xa_ffi_ext_params(D),
            Rty = xa_ffi_ext_ret(D),
            Nsym = xa_ffi_norm_sym(SymPfx, Csym),
            Akey = (" ?extern-c-binding:" ++ string:lowercase(Anm)),
            Ahit = xa_sb_get_val(Akey, Tbl),
            Ip = xa_ffi_internal_prefix(Csym),
            _Ns = case (Ip =:= nil orelse Ip =:= []) of
                true -> xa_ffi_check_c_symbol_namespace(Nsym);
                false -> true
            end,
            _Rok = xa_ffi_check_abi_regs(Ps, Isa, ("extern-c " ++ Anm)),
            Hit = xa_sb_get_val(Nsym, Tbl),
            case (not (Ip =:= nil orelse Ip =:= [])) of
                true -> error(("FFI error: extern-c symbol " ++ (Csym ++ (" uses the internal runtime namespace " ++ Ip))));
                false -> case ((not (Ahit =:= nil orelse Ahit =:= [])) andalso
                    (not ((al_car(Ahit) =:= Csym) andalso
                        al_truthy(xa_ffi_sigs_equal_p(Ps, Rty, al_nth(1, Ahit), al_nth(2, Ahit)))))) of
                    true -> error(("FFI error: duplicate extern-c binding " ++ (Anm ++ " with a different C symbol or signature")));
                    false -> case ((not (Funs =:= nil orelse Funs =:= [])) andalso
                        (not al_null(xa_sb_get_val(string:lowercase(Anm), Funs)))) of
                        true -> error(("FFI error: extern-c binding " ++ (Anm ++ " collides with a defined function")));
                        false -> case (Hit =:= nil orelse Hit =:= []) of
                            true -> xa_ffi_validate_externs_loop(
                                al_cdr(Exts),
                                Isa,
                                SymPfx,
                                Funs,
                                xa_sb_put(Akey, [Csym, Ps, Rty], xa_sb_put(Nsym, ['extern-c', Ps, Rty, Anm], Tbl))
                            );
                            false -> case (al_car(Hit) =:= 'extern-c') of
                                true -> case al_truthy(xa_ffi_sigs_equal_p(Ps, Rty, al_nth(1, Hit), al_nth(2, Hit))) of
                                    true -> xa_ffi_validate_externs_loop(al_cdr(Exts), Isa, SymPfx, Funs, xa_sb_put(Akey, [Csym, Ps, Rty], Tbl));
                                    false -> error(("FFI error: conflicting extern-c signatures for C symbol " ++ Csym))
                                end;
                                false -> error(("FFI error: extern-c symbol collides with " ++ (al_str(al_car(Hit)) ++ (" symbol " ++ Nsym))))
                            end
                        end
                    end
                end
            end
    end.

%% Return true when object-CLI flag `a` consumes a following value argument after `--`.
xa_ffi_cli_obj_val_flag_p(A) ->
    xa_ffi_str_in_p(
        A,
        [
            "--target",
            "--out-obj",
            "--gc-size",
            "--lib-prefix",
            "--emit-header",
            "--emit-modulemap",
            "--minos",
            "--sdk-version",
            "--caps",
            "--file",
            "--aln-manifest",
            "--wasm-min-pages",
            "--wasm-max-pages",
            "--wasm-stack-size",
            "--debug-comp-dir",
            "--debug-src",
            "--debug-rt",
            "--debug-rt-root"
        ]
    ).

%% Scan compiler argv after `--` for `--strict-c-abi`, skipping values of value-taking object flags.
xa_ffi_cli_strict_c_abi_after_dd_p(Argv, SeenDd) ->
    case (not (is_list(Argv) andalso Argv =/= [])) of
        true -> nil;
        false ->
            A = al_car(Argv),
            Rest = al_cdr(Argv),
            case (not al_truthy(SeenDd)) of
                true -> xa_ffi_cli_strict_c_abi_after_dd_p(Rest, (A =:= "--"));
                false -> case (A =:= "--strict-c-abi") of
                    true -> true;
                    false -> case al_truthy(xa_ffi_cli_obj_val_flag_p(A)) of
                        true -> case (is_list(Rest) andalso Rest =/= []) of
                            true -> xa_ffi_cli_strict_c_abi_after_dd_p(al_cdr(Rest), true);
                            false -> nil
                        end;
                        false -> xa_ffi_cli_strict_c_abi_after_dd_p(Rest, true)
                    end
                end
            end
    end.

%% Return true when `--strict-c-abi` was passed after `--` in the compiler process argv (nil under Stage-0 VM).
% !caps: (!io !try)
xa_ffi_cli_strict_c_abi_p() ->
    R = al_try(fun() -> sys_argv() end),
    case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
        true -> xa_ffi_cli_strict_c_abi_after_dd_p(al_cdr(al_at(R, 1)), nil);
        false -> nil
    end.

%% Return true when C FFI parameter type `fty` is `i64` (int64_t) targeting a narrow 61-bit Alien `i64`/`fixnum` param.
xa_ffi_strict_i64_narrow_p(Fty, Nty, RawTy) ->
    case (Fty =:= "i64") of
        true ->
            case (Nty =:= 1) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        Ratom = xa_ffi_raw_type_atom(RawTy),
                        ((Ratom =:= "i64") orelse (Ratom =:= "fixnum"))
                    end
            end;
        false -> nil
    end.

%% Raise an actionable `--strict-c-abi` diagnostic for a narrow 61-bit Alien parameter paired with C `i64`.
xa_ffi_strict_i64_err(Ctx, Idx, Afn, RawTy) ->
    Ratom = xa_ffi_raw_type_atom(RawTy),
    Disp = case ((Ratom =:= "i64") orelse (Ratom =:= "fixnum")) of
        true -> Ratom;
        false -> "i64"
    end,
    error(("FFI error in " ++ (Ctx ++ (": --strict-c-abi rejects narrow 61-bit Alien parameter " ++ (al_str(Idx) ++ (" (" ++ (Disp ++ (") of " ++ (Afn ++ " for C i64 (int64_t); declare the Alien parameter as full 64-bit int (or narrow the C ABI type to i32/u32)"))))))))).

%% Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types, enforcing
%% `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
xa_ffi_check_exp_params_loop_opts(FfiPs, NormPs, RawPs, Idx, Csym, Afn, StrictP) ->
    case (FfiPs =:= nil orelse FfiPs =:= []) of
        true -> true;
        false ->
            Fty = al_cdr(al_car(FfiPs)),
            Nty = case (is_list(NormPs) andalso NormPs =/= []) of
                true -> al_car(NormPs);
                false -> 0
            end,
            Rty = case (is_list(RawPs) andalso RawPs =/= []) of
                true -> al_car(RawPs);
                false -> nil
            end,
            case (al_truthy(StrictP) andalso al_truthy(xa_ffi_strict_i64_narrow_p(Fty, Nty, Rty))) of
                true -> xa_ffi_strict_i64_err(("export-c " ++ Csym), Idx, Afn, Rty);
                false -> case al_truthy(xa_ffi_alien_type_compat_p(Fty, Nty, Rty, nil)) of
                    true -> xa_ffi_check_exp_params_loop_opts(
                        al_cdr(FfiPs),
                        case (is_list(NormPs) andalso NormPs =/= []) of
                            true -> al_cdr(NormPs);
                            false -> nil
                        end,
                        case (is_list(RawPs) andalso RawPs =/= []) of
                            true -> al_cdr(RawPs);
                            false -> nil
                        end,
                        al_wrap((Idx + 1)),
                        Csym,
                        Afn,
                        StrictP
                    );
                    false -> error(("FFI error in export-c " ++ (Csym ++ (": parameter " ++ (al_str(Idx) ++ (" of " ++ (Afn ++ (" is incompatible with FFI type " ++ Fty))))))))
                end
            end
    end.

%% Check every `(export-c ...)` parameter type against the target Alien function's normalized and raw types.
xa_ffi_check_exp_params_loop(FfiPs, NormPs, RawPs, Idx, Csym, Afn) ->
    xa_ffi_check_exp_params_loop_opts(FfiPs, NormPs, RawPs, Idx, Csym, Afn, nil).

%% Detect optional-arity markers even when parsed as ordinary parameter names.
xa_ffi_optional_param_p(Ps) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            case (string:lowercase(al_str(al_car(Ps))) =:= "&optional") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ffi_optional_param_p(al_cdr(Ps))
            end;
        false -> nil
    end.

%% Use scanner metadata to detect variadic functions even after &rest was normalized to a list parameter.
xa_ffi_fixed_target_p(Afn, Frec, Stypes) ->
    (al_null(xa_sb_get((" ?rest:" ++ Afn), Stypes)) andalso
        (not al_truthy(xa_ffi_optional_param_p(al_nth(2, Frec))))).

%% Validate all `(export-c ...)` declarations against target functions, ABI limits, reserved names (internal runtime
%% namespaces, C-reserved identifiers, pthread/runtime imports and core libc symbols), and linker symbol uniqueness.
xa_ffi_validate_exports_loop(Exps, Mod, Isa, SymPfx, Funs, Ftypes, Stypes, Utbl, PalImports, Tbl) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Tbl;
        false ->
            D = al_car(Exps),
            Csym = xa_ffi_exp_c_sym(D),
            Afn = xa_ffi_exp_alien_fn(D),
            Ps = xa_ffi_exp_params(D),
            Rty = xa_ffi_exp_ret(D),
            OnErr = xa_ffi_exp_on_error(D),
            StrictP = xa_cmod_strict_c_abi_p(Mod),
            Nsym = xa_ffi_norm_sym(SymPfx, Csym),
            _Ns = case al_null(xa_ffi_internal_prefix(Csym)) of
                true -> xa_ffi_check_c_symbol_namespace(Nsym);
                false -> true
            end,
            Why = xa_ffi_export_reserved_why(Csym, PalImports),
            _Why = case (Why =:= nil orelse Why =:= []) of
                true -> true;
                false -> error(("FFI error: export-c symbol " ++ (Csym ++ (" is reserved: " ++ Why))))
            end,
            _Rok = xa_ffi_check_abi_regs(Ps, Isa, ("export-c " ++ Csym)),
            _Werr = case ((Isa =:= "wasm32") andalso (Rty =:= "c-ptr") andalso (OnErr > 4294967295)) of
                true -> error(("FFI error in export-c " ++ (Csym ++ ": :on-error value for wasm32 c-ptr must fit in u32 [0, 4294967295]")));
                false -> true
            end,
            Hit = xa_sb_get_val(Nsym, Tbl),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> error(("FFI error: export-c symbol collides with " ++ (al_str(al_car(Hit)) ++ (" symbol " ++ Nsym))));
                false ->
                    Frec = xa_sb_get_val(Afn, Funs),
                    case (Frec =:= nil orelse Frec =:= []) of
                        true -> error(("FFI error in export-c " ++ (Csym ++ (": undefined target function " ++ Afn))));
                        false -> case (not al_truthy(xa_ffi_fixed_target_p(Afn, Frec, Stypes))) of
                            true -> error(("FFI error in export-c " ++ (Csym ++ (": target must have fixed arity (no &rest or &optional): " ++ Afn))));
                            false -> case ((not al_null(xa_sb_get_val((" ?gfntp:" ++ Afn), Stypes))) orelse
                                (not al_null(xa_sb_get_val((" ?gfneff:" ++ Afn), Stypes)))) of
                                true -> error(("FFI error in export-c " ++ (Csym ++ (": target function " ++ (Afn ++ " cannot be generic")))));
                                false -> case al_truthy(begin
                                    Rc = xa_cmod_declared_retcnt(Afn, Mod),
                                    (is_number(Rc) andalso (not (Rc =:= 1)))
                                end) of
                                    true -> error(("FFI error in export-c " ++ (Csym ++ (": target function " ++ (Afn ++ " cannot return multiple values")))));
                                    false -> case (not (al_nth(1, Frec) =:= xa_ffi_list_len(Ps))) of
                                        true -> error(("FFI error in export-c " ++ (Csym ++ (": arity mismatch for " ++ (Afn ++ (" (expected " ++ (al_str(al_nth(1, Frec)) ++ (", got " ++ (al_str(xa_ffi_list_len(Ps)) ++ ")")))))))));
                                        false -> case (not al_null(xa_sb_get_val(Afn, Utbl))) of
                                            true -> error(("FFI error in export-c " ++ (Csym ++ (": target function " ++ (Afn ++ " cannot use affine !T types")))));
                                            false -> Ft = case (Ftypes =:= nil orelse Ftypes =:= []) of
                                                true -> nil;
                                                false -> xa_sb_get_val(Afn, Ftypes)
                                            end,
                                            NormPs = case (is_list(Ft) andalso Ft =/= []) of
                                                true -> al_car(Ft);
                                                false -> nil
                                            end,
                                            NormRet = case (is_list(Ft) andalso Ft =/= []) of
                                                true -> al_cdr(Ft);
                                                false -> 0
                                            end,
                                            RawRec = case (Stypes =:= nil orelse Stypes =:= []) of
                                                true -> nil;
                                                false -> xa_sb_get_val((" ?ffi_raw:" ++ Afn), Stypes)
                                            end,
                                            RawPs = case (is_list(RawRec) andalso RawRec =/= []) of
                                                true -> al_car(RawRec);
                                                false -> nil
                                            end,
                                            RawRet = case (is_list(RawRec) andalso RawRec =/= []) of
                                                true -> al_cdr(RawRec);
                                                false -> nil
                                            end,
                                            _Pok = xa_ffi_check_exp_params_loop_opts(Ps, NormPs, RawPs, 0, Csym, Afn, StrictP),
                                            case al_null(xa_ffi_alien_type_compat_p(Rty, NormRet, RawRet, true)) of
                                                true -> error(("FFI error in export-c " ++ (Csym ++ (": return type of " ++ (Afn ++ (" is incompatible with FFI type " ++ Rty))))));
                                                false ->
                                                    xa_ffi_validate_exports_loop(
                                                        al_cdr(Exps),
                                                        Mod,
                                                        Isa,
                                                        SymPfx,
                                                        Funs,
                                                        Ftypes,
                                                        Stypes,
                                                        Utbl,
                                                        PalImports,
                                                        xa_sb_put(Nsym, ['export-c', Ps, Rty, Afn], Tbl)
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

%% Reject any function whose declared capabilities intersect deny-mask (the target's denied set, plus ffi on builds
%% that are not --out-obj); sound because functions are pure by default (declared caps cover every inferred use).
xa_ffi_check_denied_caps_loop(Names, Fncaps, DenyMask) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false ->
            Fn = al_car(Names),
            Cs = xa_sb_get_val(Fn, Fncaps),
            Caps = case (is_list(Cs) andalso Cs =/= []) of
                true -> al_car(Cs);
                false -> nil
            end,
            Cmask = xa_caps_to_mask(Caps),
            Bad = (Cmask band DenyMask),
            case (not (Bad =:= 0)) of
                true -> error(("Target error in " ++ (Fn ++ (": capability not supported on target: " ++ al_car(xa_mask_to_caps(Bad))))));
                false -> xa_ffi_check_denied_caps_loop(al_cdr(Names), Fncaps, DenyMask)
            end
    end.

%% Build a canonical structural type key string for an FFI parameter list (ignoring parameter names).
xa_ffi_param_types_key_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Ty = al_cdr(al_car(Ps)),
            Ts = case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
                true -> ("cfn(" ++ (xa_ffi_sig_type_key(xa_ffi_c_fn_params(Ty), xa_ffi_c_fn_ret(Ty)) ++ ")"));
                false -> al_str(Ty)
            end,
            Nacc = case (al_len(Acc) =:= 0) of
                true -> Ts;
                false -> (Acc ++ ("," ++ Ts))
            end,
            xa_ffi_param_types_key_loop(al_cdr(Ps), Nacc)
    end.

%% Build a canonical structural signature key string for `(params -> ret)` (ignoring parameter names).
xa_ffi_sig_type_key(Params, Rty) ->
    (xa_ffi_param_types_key_loop(Params, "") ++ ("->" ++ al_str(Rty))).

%% Build a deterministic deduplication key for a `(ffi-callback afn params -> ret)` descriptor.
xa_ffi_cb_sig_key(Afn, Params, Rty) ->
    (Afn ++ ("|" ++ xa_ffi_sig_type_key(Params, Rty))).

%% Sanitize an Alien function name into a lowercase C/assembler symbol suffix for callback labels.
xa_ffi_cb_sanitize_fn(S) ->
    case (is_list(S) andalso (al_len(S) > 0)) of
        true -> string:lowercase(xa_ffi_sanitize_param_loop(S, 0, al_len(S), ""));
        false -> "fn"
    end.

%% Return true when `e` is a pair whose head is the (reader-downcased) symbol `nm`.
xa_ffi_head_is_p(E, Nm) ->
    ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= Nm)).

%% Join sanitized C parameter names of `ps` with commas (the canonical `__xa_ffi_cb` name field).
xa_ffi_cb_names_loop(Ps, Idx, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false ->
            Nm = xa_ffi_c_param_name(al_car(al_car(Ps)), Idx),
            Nacc = case (Idx =:= 0) of
                true -> Nm;
                false -> (Acc ++ ("," ++ Nm))
            end,
            xa_ffi_cb_names_loop(al_cdr(Ps), al_wrap((Idx + 1)), Nacc)
    end.

%% Encode a parsed `(ffi-callback afn params rty)` into the opaque canonical `(__xa_ffi_cb "afn" "names" "sig")` form.
xa_ffi_cb_encode(Cb) ->
    [
        '__xa_ffi_cb',
        al_nth(1, Cb),
        xa_ffi_cb_names_loop(al_nth(2, Cb), 0, ""),
        xa_ffi_sig_type_key(al_nth(2, Cb), al_nth(3, Cb))
    ].

%% Return true when `e` is a canonical `(__xa_ffi_cb "afn" "names" "sig")` form with three string operands.
xa_ffi_cb_canon_p(E) ->
    case al_truthy(xa_ffi_head_is_p(E, '__xa_ffi_cb')) of
        true ->
            ((xa_ffi_list_len(E) =:= 4) andalso
                is_list(al_nth(1, E)) andalso
                is_list(al_nth(2, E)) andalso
                is_list(al_nth(3, E)));
        false -> nil
    end.

%% Split string `s` on byte `sep` from index `i`, collecting the reversed field list into `acc`.
xa_ffi_split_loop(S, Sep, I, Start, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(al_sub(S, Start, N), Acc));
        false -> case (al_at(S, I) =:= Sep) of
            true -> xa_ffi_split_loop(S, Sep, al_wrap((I + 1)), al_wrap((I + 1)), N, al_cons(al_sub(S, Start, I), Acc));
            false -> xa_ffi_split_loop(S, Sep, al_wrap((I + 1)), Start, N, Acc)
        end
    end.

%% Split string `s` on byte `sep`, returning nil for the empty string.
xa_ffi_split(S, Sep) ->
    case (al_len(S) =:= 0) of
        true -> nil;
        false -> xa_ffi_split_loop(S, Sep, 0, 0, al_len(S), nil)
    end.

%% Zip callback parameter names and atomic type strings into `((name . ty) ...)`, failing closed on mismatch.
xa_ffi_cb_zip_loop(Names, Tys, Acc) ->
    case ((Names =:= nil orelse Names =:= []) andalso (Tys =:= nil orelse Tys =:= [])) of
        true -> lists:reverse(Acc);
        false -> case ((Names =:= nil orelse Names =:= []) orelse (Tys =:= nil orelse Tys =:= [])) of
            true -> error("FFI error: malformed internal ffi-callback descriptor");
            false -> case al_null(xa_ffi_atomic_param_type_valid_p(al_car(Tys))) of
                true -> error(("FFI error: invalid ffi-callback parameter type " ++ al_car(Tys)));
                false -> xa_ffi_cb_zip_loop(al_cdr(Names), al_cdr(Tys), al_cons(al_cons(al_car(Names), al_car(Tys)), Acc))
            end
        end
    end.

%% Decode a canonical `(__xa_ffi_cb ...)` form back into the parsed `(ffi-callback afn params rty)` shape.
xa_ffi_cb_decode(E) ->
    Afn = al_nth(1, E),
    Sig = al_nth(3, E),
    Ai = string_find(Sig, "->", 0),
    case ((Ai =:= nil orelse Ai =:= []) orelse (Ai < 0)) of
        true -> error("FFI error: malformed internal ffi-callback signature");
        false ->
            Tys = xa_ffi_split(al_sub(Sig, 0, Ai), 44),
            Rty = al_sub(Sig, al_wrap((Ai + 2)), al_len(Sig)),
            Ps = xa_ffi_cb_zip_loop(xa_ffi_split(al_nth(2, E), 44), Tys, nil),
            case al_null(xa_ffi_ret_type_valid_p(Rty)) of
                true -> error(("FFI error: invalid ffi-callback return type " ++ Rty));
                false -> ['ffi-callback', Afn, Ps, Rty]
            end
    end.

%% Push elements of proper list `xs` onto worklist `stk` in left-to-right evaluation order.
xa_ffi_push_list_ltr(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> xa_ffi_push_list_ltr(al_cdr(Xs), al_cons(al_car(Xs), Stk))
    end.

%% Push every element (including an improper dotted tail) of `xs` onto worklist `stk`.
xa_ffi_push_any(Xs, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_ffi_push_any(al_cdr(Xs), al_cons(al_car(Xs), Stk));
            false -> al_cons(Xs, Stk)
        end
    end.

%% Iteratively test whether any raw `(ffi-callback ...)` form occurs outside quoted data in worklist `stk`.
xa_ffi_cb_has_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_ffi_cb_has_p(Rem);
                false -> case (al_truthy(xa_ffi_head_is_p(E, quote)) orelse al_truthy(xa_ffi_head_is_p(E, '__xa_vec_lit'))) of
                    true -> xa_ffi_cb_has_p(Rem);
                    false -> case al_truthy(xa_ffi_head_is_p(E, 'ffi-callback')) of
                        true -> true;
                        false -> xa_ffi_cb_has_p(xa_ffi_push_any(E, Rem))
                    end
                end
            end
    end.

%% Rewrite one expression, replacing raw `(ffi-callback ...)` forms in expression positions by canonical `__xa_ffi_cb`
%% forms (binders, `case` keys and quoted data are never rewritten); returns `(expr . afns)`.
xa_ffi_cb_rw_expr(E, Afns) ->
    case al_null((is_list(E) andalso E =/= [])) of
        true -> al_cons(E, Afns);
        false -> case (al_truthy(xa_ffi_head_is_p(E, quote)) orelse al_truthy(xa_ffi_head_is_p(E, '__xa_vec_lit'))) of
            true -> al_cons(E, Afns);
            false -> case al_truthy(xa_ffi_head_is_p(E, 'ffi-callback')) of
                true -> Cb = xa_ffi_parse_callback(E),
                [xa_ffi_cb_encode(Cb) | al_cons(al_nth(1, Cb), Afns)];
                false -> case ((al_truthy(xa_ffi_head_is_p(E, 'let')) orelse al_truthy(xa_ffi_head_is_p(E, 'let*'))) andalso
                    al_pairp(al_cdr(E))) of
                    true -> Rb = xa_ffi_cb_rw_bnds(al_nth(1, E), nil, Afns),
                    Rr = xa_ffi_cb_rw_list(al_cdr(al_cdr(E)), nil, al_cdr(Rb)),
                    al_cons([al_car(E) | al_cons(al_car(Rb), al_car(Rr))], al_cdr(Rr));
                    false -> case ((al_truthy(xa_ffi_head_is_p(E, lambda)) orelse
                            al_truthy(xa_ffi_head_is_p(E, 'mv-let')) orelse
                            al_truthy(xa_ffi_head_is_p(E, '__xa_setq'))) andalso
                        al_pairp(al_cdr(E))) of
                        true -> Rr_1 = xa_ffi_cb_rw_list(al_cdr(al_cdr(E)), nil, Afns),
                        al_cons([al_car(E) | al_cons(al_nth(1, E), al_car(Rr_1))], al_cdr(Rr_1));
                        false -> case (al_truthy(xa_ffi_head_is_p(E, 'case')) andalso al_pairp(al_cdr(E))) of
                            true -> Rk = xa_ffi_cb_rw_list([al_nth(1, E)], nil, Afns),
                            Rc = xa_ffi_cb_rw_clauses(al_cdr(al_cdr(E)), true, nil, al_cdr(Rk)),
                            al_cons([al_car(E) | al_cons(al_car(al_car(Rk)), al_car(Rc))], al_cdr(Rc));
                            false -> case al_truthy(xa_ffi_head_is_p(E, 'cond')) of
                                true -> Rc_1 = xa_ffi_cb_rw_clauses(al_cdr(E), nil, nil, Afns),
                                al_cons(al_cons(al_car(E), al_car(Rc_1)), al_cdr(Rc_1));
                                false -> xa_ffi_cb_rw_list(E, nil, Afns)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrite `let`/`let*` bindings: binder names and type annotations are kept, only each binding's RHS is rewritten.
xa_ffi_cb_rw_bnds(Bnds, Out, Afns) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> al_cons(lists:reverse(Out), Afns);
        false -> case al_null((is_list(Bnds) andalso Bnds =/= [])) of
            true -> al_cons(xa_ffi_append_tail(lists:reverse(Out), Bnds), Afns);
            false -> B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B)) andalso (xa_ffi_list_len(B) >= 2)) of
                true ->
                    Rb = lists:reverse(B),
                    Rr = xa_ffi_cb_rw_expr(al_car(Rb), Afns),
                    xa_ffi_cb_rw_bnds(
                        al_cdr(Bnds),
                        al_cons(lists:reverse(al_cons(al_car(Rr), al_cdr(Rb))), Out),
                        al_cdr(Rr)
                    );
                false -> xa_ffi_cb_rw_bnds(al_cdr(Bnds), al_cons(B, Out), Afns)
            end
        end
    end.

%% Rewrite `case` (`keep-head` t: clause keys kept) or `cond` (every clause element is an expression) clauses.
xa_ffi_cb_rw_clauses(Cls, KeepHead, Out, Afns) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> al_cons(lists:reverse(Out), Afns);
        false -> case al_null((is_list(Cls) andalso Cls =/= [])) of
            true -> al_cons(xa_ffi_append_tail(lists:reverse(Out), Cls), Afns);
            false -> Cl = al_car(Cls),
            case al_null((is_list(Cl) andalso Cl =/= [])) of
                true -> xa_ffi_cb_rw_clauses(al_cdr(Cls), KeepHead, al_cons(Cl, Out), Afns);
                false -> case al_truthy(KeepHead) of
                    true -> Rr = xa_ffi_cb_rw_list(al_cdr(Cl), nil, Afns),
                    xa_ffi_cb_rw_clauses(
                        al_cdr(Cls),
                        KeepHead,
                        al_cons(al_cons(al_car(Cl), al_car(Rr)), Out),
                        al_cdr(Rr)
                    );
                    false -> Rr_1 = xa_ffi_cb_rw_list(Cl, nil, Afns),
                    xa_ffi_cb_rw_clauses(al_cdr(Cls), KeepHead, al_cons(al_car(Rr_1), Out), al_cdr(Rr_1))
                end
            end
        end
    end.

%% Rewrite each element of (possibly improper) list `xs` via `xa-ffi-cb-rw-expr`, accumulating reversed output.
xa_ffi_cb_rw_list(Xs, Out, Afns) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Out), Afns);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> R = xa_ffi_cb_rw_expr(al_car(Xs), Afns),
            xa_ffi_cb_rw_list(al_cdr(Xs), al_cons(al_car(R), Out), al_cdr(R));
            false -> R_1 = xa_ffi_cb_rw_expr(Xs, Afns),
            al_cons(xa_ffi_append_tail(lists:reverse(Out), al_car(R_1)), al_cdr(R_1))
        end
    end.

%% Rebuild proper list `xs` with improper dotted tail `tl` (used for dotted forms during callback rewriting).
xa_ffi_append_tail(Xs, Tl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tl;
        false -> xa_ffi_append_tail_loop(lists:reverse(Xs), Tl)
    end.

%% Tail-recursively cons reversed elements `rxs` onto tail `acc`.
xa_ffi_append_tail_loop(Rxs, Acc) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Acc;
        false -> xa_ffi_append_tail_loop(al_cdr(Rxs), al_cons(al_car(Rxs), Acc))
    end.

%% Rewrite all raw `(ffi-callback ...)` forms in expression list `body`; returns `(new-body . target-fn-names)`.
xa_ffi_cb_rewrite_body(Body) ->
    case al_null(xa_ffi_cb_has_p(xa_ffi_push_any(Body, nil))) of
        true -> [Body];
        false -> xa_ffi_cb_rw_list(Body, nil, nil)
    end.

%% Iteratively walk expression worklist `stk` to collect and deduplicate callback descriptors `(lbl afn ps rty)`.
xa_ffi_collect_cbs_loop(Stk, Seen, Idx, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(lists:reverse(Acc), Seen);
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true -> xa_ffi_collect_cbs_loop(Rem, Seen, Idx, Acc);
                false -> case (al_truthy(xa_ffi_head_is_p(E, quote)) orelse al_truthy(xa_ffi_head_is_p(E, '__xa_vec_lit'))) of
                    true -> xa_ffi_collect_cbs_loop(Rem, Seen, Idx, Acc);
                    false -> case al_truthy(xa_ffi_cb_canon_p(E)) of
                        true -> Cb = xa_ffi_cb_decode(E),
                        Afn = al_nth(1, Cb),
                        Ps = al_nth(2, Cb),
                        Rty = al_nth(3, Cb),
                        Key = xa_ffi_cb_sig_key(Afn, Ps, Rty),
                        case maps:is_key(Key, Seen) of
                            true -> xa_ffi_collect_cbs_loop(Rem, Seen, Idx, Acc);
                            false ->
                                Lbl = ("__alien_cb_" ++ (al_str(Idx) ++ ("_" ++ xa_ffi_cb_sanitize_fn(Afn)))),
                                Desc = [Lbl, Afn, Ps, Rty],
                                xa_ffi_collect_cbs_loop(Rem, al_put(Seen, Key, Lbl), al_wrap((Idx + 1)), al_cons(Desc, Acc))
                        end;
                        false -> xa_ffi_collect_cbs_loop(xa_ffi_push_any_ltr(E, Rem), Seen, Idx, Acc)
                    end
                end
            end
    end.

%% Push all elements (and any dotted tail) of `xs` onto `stk` so they pop in left-to-right order.
xa_ffi_push_any_ltr(Xs, Stk) ->
    xa_ffi_push_list_ltr(xa_ffi_push_any(Xs, nil), Stk).

%% Collect expression roots from all compiled functions in `funord` followed by top-level forms `tops`.
xa_ffi_cmod_all_exprs_loop(Names, Funs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Hit = xa_sb_get(al_car(Names), Funs),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ffi_cmod_all_exprs_loop(al_cdr(Names), Funs, Acc);
                false -> xa_ffi_cmod_all_exprs_loop(al_cdr(Names), Funs, xa_ffi_push_list_ltr(al_nth(3, al_cdr(Hit)), Acc))
            end
    end.

%% Collect `(descs . key-to-label-map)` deterministically across all functions and top-level forms in `cmod`.
xa_ffi_collect_callbacks_full(Cmod) ->
    case ((Cmod =:= nil orelse Cmod =:= []) orelse al_null(xa_ffi_cmod_cb_used_p(Cmod))) of
        true -> al_cons(nil, #{});
        false ->
            Fexprs = xa_ffi_cmod_all_exprs_loop(xa_cmod_xcmfunord(Cmod), xa_cmod_xcmfuns(Cmod), nil),
            AllRev = xa_ffi_push_list_ltr(xa_cmod_xcmtops(Cmod), Fexprs),
            Stk0 = lists:reverse(AllRev),
            xa_ffi_collect_cbs_loop(Stk0, #{}, 0, nil)
    end.

%% Return true when the scanner recorded at least one `ffi-callback` in `cmod` (the `" ?ffi_cb_used"` stypes marker).
xa_ffi_cmod_cb_used_p(Cmod) ->
    Tt = xa_cmod_typtbl(Cmod),
    ((is_list(Tt) andalso Tt =/= []) andalso
        al_pairp(al_cdr(Tt)) andalso
        (not al_null(xa_sb_get_val(" ?ffi_cb_used", al_car(al_cdr(Tt)))))).

%% Collect `(descs . key-to-label-map)` deterministically from a raw top-level form list (AIR forms-lowering path).
xa_ffi_collect_callbacks_forms(Forms) ->
    xa_ffi_collect_cbs_loop(Forms, #{}, 0, nil).

%% Build a map from `(xa-ffi-cb-sig-key afn params rty)` to `"__alien_cb_<N>_<fn>"` for `cmod`.
xa_ffi_collect_callback_map(Cmod) ->
    al_cdr(xa_ffi_collect_callbacks_full(Cmod)).

%% Return the callback label for parsed callback `cb` from key map `cb-map`, or nil when unregistered.
xa_ffi_cb_label_of(Cb, CbMap) ->
    case (CbMap =:= nil orelse CbMap =:= []) of
        true -> nil;
        false -> maps:get(xa_ffi_cb_sig_key(al_nth(1, Cb), al_nth(2, Cb), al_nth(3, Cb)), CbMap, nil)
    end.

%% Convert internal `((name . ty) ...)` callback params into the frozen `((name ty) ...)` descriptor format.
xa_ffi_cb_params_2list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_ffi_cb_params_2list(al_cdr(Ps), al_cons([al_car(al_car(Ps)), al_cdr(al_car(Ps))], Acc))
    end.

%% Convert internal callback descriptors into the frozen `(cb-label alien-fn-name ((name ty) ...) ret-ty)` format.
xa_ffi_cb_descs_frozen(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Ds),
            xa_ffi_cb_descs_frozen(
                al_cdr(Ds),
                al_cons([al_nth(0, D), al_nth(1, D), xa_ffi_cb_params_2list(al_nth(2, D), nil), al_nth(3, D)], Acc)
            )
    end.

%% Check every callback parameter type against the target Alien function's normalized and raw parameter types,
%% enforcing `--strict-c-abi` 64-bit integer soundness when `strict-p` is non-nil.
xa_ffi_check_cb_params_loop_opts(FfiPs, NormPs, RawPs, Idx, Afn, StrictP) ->
    case (FfiPs =:= nil orelse FfiPs =:= []) of
        true -> true;
        false ->
            Fty = al_cdr(al_car(FfiPs)),
            Nty = case (is_list(NormPs) andalso NormPs =/= []) of
                true -> al_car(NormPs);
                false -> 0
            end,
            Rty = case (is_list(RawPs) andalso RawPs =/= []) of
                true -> al_car(RawPs);
                false -> nil
            end,
            case (al_truthy(StrictP) andalso al_truthy(xa_ffi_strict_i64_narrow_p(Fty, Nty, Rty))) of
                true -> xa_ffi_strict_i64_err(("ffi-callback " ++ Afn), Idx, Afn, Rty);
                false -> case al_truthy(xa_ffi_alien_type_compat_p(Fty, Nty, Rty, nil)) of
                    true -> xa_ffi_check_cb_params_loop_opts(
                        al_cdr(FfiPs),
                        case (is_list(NormPs) andalso NormPs =/= []) of
                            true -> al_cdr(NormPs);
                            false -> nil
                        end,
                        case (is_list(RawPs) andalso RawPs =/= []) of
                            true -> al_cdr(RawPs);
                            false -> nil
                        end,
                        al_wrap((Idx + 1)),
                        Afn,
                        StrictP
                    );
                    false -> error(("FFI error in ffi-callback " ++ (Afn ++ (": parameter " ++ (al_str(Idx) ++ (" of " ++ (Afn ++ (" is incompatible with FFI type " ++ Fty))))))))
                end
            end
    end.

%% Check every callback parameter type against the target Alien function's normalized and raw parameter types.
xa_ffi_check_cb_params_loop(FfiPs, NormPs, RawPs, Idx, Afn) ->
    xa_ffi_check_cb_params_loop_opts(FfiPs, NormPs, RawPs, Idx, Afn, nil).

%% Validate all collected callback descriptors against their target top-level Alien `def` functions.
xa_ffi_validate_callbacks_loop(Cbs, Mod, Isa, Funs, Ftypes, Stypes, Utbl) ->
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> true;
        false ->
            D = al_car(Cbs),
            Afn = al_nth(1, D),
            Ps = al_nth(2, D),
            Rty = al_nth(3, D),
            _Rok = xa_ffi_check_abi_regs(Ps, Isa, ("ffi-callback " ++ Afn)),
            Frec = xa_sb_get_val(Afn, Funs),
            case (Frec =:= nil orelse Frec =:= []) of
                true -> error(("FFI error in ffi-callback: target must be a defined top-level def function: " ++ Afn));
                false -> case (not al_truthy(xa_ffi_fixed_target_p(Afn, Frec, Stypes))) of
                    true -> error(("FFI error in ffi-callback: target must have fixed arity (no &rest or &optional): " ++ Afn));
                    false -> case ((not al_null(xa_sb_get_val((" ?gfntp:" ++ Afn), Stypes))) orelse
                        (not al_null(xa_sb_get_val((" ?gfneff:" ++ Afn), Stypes)))) of
                        true -> error(("FFI error in ffi-callback: target function " ++ (Afn ++ " cannot be generic")));
                        false -> case al_truthy(begin
                            Rc = xa_cmod_declared_retcnt(Afn, Mod),
                            (is_number(Rc) andalso (not (Rc =:= 1)))
                        end) of
                            true -> error(("FFI error in ffi-callback: target function " ++ (Afn ++ " cannot return multiple values")));
                            false -> case (not (al_nth(1, Frec) =:= xa_ffi_list_len(Ps))) of
                                true -> error(("FFI error in ffi-callback: arity mismatch for " ++ (Afn ++ (" (expected " ++ (al_str(al_nth(1, Frec)) ++ (", got " ++ (al_str(xa_ffi_list_len(Ps)) ++ ")")))))));
                                false -> case (not al_null(xa_sb_get_val(Afn, Utbl))) of
                                    true -> error(("FFI error in ffi-callback: target function " ++ (Afn ++ " cannot use affine !T types")));
                                    false -> Ft = case (Ftypes =:= nil orelse Ftypes =:= []) of
                                        true -> nil;
                                        false -> xa_sb_get_val(Afn, Ftypes)
                                    end,
                                    NormPs = case (is_list(Ft) andalso Ft =/= []) of
                                        true -> al_car(Ft);
                                        false -> nil
                                    end,
                                    NormRet = case (is_list(Ft) andalso Ft =/= []) of
                                        true -> al_cdr(Ft);
                                        false -> 0
                                    end,
                                    RawRec = case (Stypes =:= nil orelse Stypes =:= []) of
                                        true -> nil;
                                        false -> xa_sb_get_val((" ?ffi_raw:" ++ Afn), Stypes)
                                    end,
                                    RawPs = case (is_list(RawRec) andalso RawRec =/= []) of
                                        true -> al_car(RawRec);
                                        false -> nil
                                    end,
                                    RawRet = case (is_list(RawRec) andalso RawRec =/= []) of
                                        true -> al_cdr(RawRec);
                                        false -> nil
                                    end,
                                    _Pok = xa_ffi_check_cb_params_loop_opts(Ps, NormPs, RawPs, 0, Afn, xa_cmod_strict_c_abi_p(Mod)),
                                    case al_null(xa_ffi_alien_type_compat_p(Rty, NormRet, RawRet, true)) of
                                        true -> error(("FFI error in ffi-callback " ++ (Afn ++ (": return type of " ++ (Afn ++ (" is incompatible with FFI type " ++ Rty))))));
                                        false -> xa_ffi_validate_callbacks_loop(al_cdr(Cbs), Mod, Isa, Funs, Ftypes, Stypes, Utbl)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Find callback-typed parameters that require static call-site verification.
xa_ffi_has_c_fn_param_p(Ps) ->
    case (is_list(Ps) andalso Ps =/= []) of
        true ->
            case xa_ffi_c_fn_ty_p(al_cdr(al_car(Ps))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ffi_has_c_fn_param_p(al_cdr(Ps))
            end;
        false -> nil
    end.

%% Map every extern-c Alien name to its complete parameter list: the call-site checker verifies c-fn arguments of direct
%% calls and rejects any extern-c binding used as a first-class value.
xa_ffi_extern_params_map_loop(Exts, Tbl) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> Tbl;
        false ->
            D = al_car(Exts),
            xa_ffi_extern_params_map_loop(
                al_cdr(Exts),
                al_put(Tbl, xa_ffi_ext_alien_name(D), xa_ffi_ext_params(D))
            )
    end.

%% Reject extern-c binding nm used as a value: it names a C symbol with no closure object, so it can only be called
%% directly (a direct call is also what lets the checker verify c-fn callback arguments).
xa_ffi_first_class_extern_err(Nm, Ps) ->
    case al_truthy(xa_ffi_has_c_fn_param_p(Ps)) of
        true -> error(("FFI error: extern-c with c-fn parameters requires a direct call: " ++ Nm));
        false -> error(("FFI error: extern-c " ++ (Nm ++ " is not a first-class function value; call it directly (wrap the call in a lambda or def to pass it as a function)")))
    end.

%% Raise the standard callback signature mismatch error for parameter `idx` of extern-c `ext-name`.
xa_ffi_cb_mismatch_err(ExtName, Idx, Cb, ExpPs, ExpRty) ->
    error(("FFI error in call to extern-c " ++ (ExtName ++ (" parameter " ++ (al_str(Idx) ++ (": ffi-callback signature mismatch (got " ++ (xa_ffi_sig_type_key(al_nth(2, Cb), al_nth(3, Cb)) ++ (", expected " ++ (xa_ffi_sig_type_key(ExpPs, ExpRty) ++ ")"))))))))).

%% Collect the possible result expressions of a cond with an unshadowed final `t` clause.
xa_ffi_cb_cond_results(Cls, Env, Acc) ->
    case ((Cls =:= nil orelse Cls =:= []) orelse (not al_pairp(al_car(Cls)))) of
        true -> nil;
        false ->
            Cl = al_car(Cls),
            Res = xa_ffi_last_elem(Cl),
            Out = al_cons(Res, Acc),
            case al_null(al_cdr(Cls)) of
                true ->
                    case ((al_car(Cl) =:= true) andalso (not maps:is_key("t", Env))) of
                        true -> Out;
                        false -> nil
                    end;
                false -> xa_ffi_cb_cond_results(al_cdr(Cls), Env, Out)
            end
    end.

%% Prove every possible result has one known callback ABI; nil means this flow cannot be checked.
xa_ffi_cb_prove_loop(Stk, Env, Proven) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Proven;
        false ->
            E = al_car(Stk),
            Rem = al_cdr(Stk),
            Cb = case al_truthy(xa_ffi_cb_canon_p(E)) of
                true -> xa_ffi_cb_decode(E);
                false -> case (is_atom(E) andalso (not (E =:= nil orelse E =:= [])) andalso maps:is_key(al_str(E), Env)) of
                    true -> maps:get(al_str(E), Env, nil);
                    false -> nil
                end
            end,
            case (is_list(Cb) andalso Cb =/= []) of
                true -> case ((Proven =:= nil orelse Proven =:= []) orelse
                    al_truthy(xa_ffi_sigs_equal_p(al_nth(2, Cb), al_nth(3, Cb), al_nth(2, Proven), al_nth(3, Proven)))) of
                    true -> xa_ffi_cb_prove_loop(Rem, Env, Cb);
                    false -> nil
                end;
                false -> case ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= 'if') andalso (xa_ffi_list_len(E) =:= 4)) of
                    true -> xa_ffi_cb_prove_loop([al_nth(2, E) | al_cons(al_nth(3, E), Rem)], Env, Proven);
                    false -> case ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= 'cond')) of
                        true -> Rs = xa_ffi_cb_cond_results(al_cdr(E), Env, nil),
                        case al_truthy(Rs) of
                            true -> xa_ffi_cb_prove_loop(xa_rev_prepend(Rs, Rem), Env, Proven);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Require a proven callback ABI at each c-fn parameter, not merely an integer address.
xa_ffi_check_ext_call_args(ExtName, Args, Params, Idx, CbEnv) ->
    case ((Args =:= nil orelse Args =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> true;
        false ->
            Arg = al_car(Args),
            Fty = al_cdr(al_car(Params)),
            case al_truthy(xa_ffi_c_fn_ty_p(Fty)) of
                true ->
                    ExpPs = xa_ffi_c_fn_params(Fty),
                    ExpRty = xa_ffi_c_fn_ret(Fty),
                    Cb = xa_ffi_cb_prove_loop([Arg], CbEnv, nil),
                    case (al_truthy(xa_ffi_head_is_p(Arg, lambda)) orelse al_truthy(xa_ffi_head_is_p(Arg, fn))) of
                        true -> error(("FFI error in call to extern-c " ++ (ExtName ++ (" parameter " ++ (al_str(Idx) ++ ": lambda/closure cannot be passed as c-fn callback; use (ffi-callback top-level-fn ...)")))));
                        false -> case (Cb =:= nil orelse Cb =:= []) of
                            true -> error(("FFI error in call to extern-c " ++ (ExtName ++ (" parameter " ++ (al_str(Idx) ++ ": ffi-callback passed to c-fn parameter must be statically known on every path")))));
                            false -> case (not al_truthy(xa_ffi_sigs_equal_p(al_nth(2, Cb), al_nth(3, Cb), ExpPs, ExpRty))) of
                                true -> xa_ffi_cb_mismatch_err(ExtName, Idx, Cb, ExpPs, ExpRty);
                                false -> xa_ffi_check_ext_call_args(ExtName, al_cdr(Args), al_cdr(Params), al_wrap((Idx + 1)), CbEnv)
                            end
                        end
                    end;
                false -> xa_ffi_check_ext_call_args(ExtName, al_cdr(Args), al_cdr(Params), al_wrap((Idx + 1)), CbEnv)
            end
    end.

%% Pair each initializer with its actual lexical scope and record proven, immutable callback aliases.
xa_ffi_cb_env_bind_loop(Bnds, CurEnv, OrigEnv, SeqP, Stk) ->
    case al_null((is_list(Bnds) andalso Bnds =/= [])) of
        true -> al_cons(CurEnv, Stk);
        false ->
            B = al_car(Bnds),
            case ((is_list(B) andalso B =/= []) andalso
                is_atom(al_car(B)) andalso
                (not al_null(al_car(B))) andalso
                al_pairp(al_cdr(B))) of
                true -> Vn = al_str(al_car(B)),
                Rhs = xa_ffi_last_elem(B),
                LookupEnv = case al_truthy(SeqP) of
                    true -> CurEnv;
                    false -> OrigEnv
                end,
                Mutated = maps:get('ffi-mutated', CurEnv, nil),
                Cb = case al_truthy(xa_avl_get(Vn, Mutated)) of
                    true -> nil;
                    false -> xa_ffi_cb_prove_loop([Rhs], LookupEnv, nil)
                end,
                Nenv = al_put(CurEnv, Vn, case al_truthy(Cb) of
    true -> Cb;
    false -> true
end),
                xa_ffi_cb_env_bind_loop(al_cdr(Bnds), Nenv, OrigEnv, SeqP, al_cons(al_cons(Rhs, LookupEnv), Stk));
                false -> case (is_atom(B) andalso (not (B =:= nil orelse B =:= []))) of
                    true -> xa_ffi_cb_env_bind_loop(al_cdr(Bnds), al_put(CurEnv, al_str(B), true), OrigEnv, SeqP, Stk);
                    false -> xa_ffi_cb_env_bind_loop(al_cdr(Bnds), CurEnv, OrigEnv, SeqP, Stk)
                end
            end
    end.

%% Mark every symbol bound by a lambda/def/mv-let parameter list as a plain (non-callback) local in `env`.
xa_ffi_cb_env_unbind_params(Ps, Env) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Env;
        false -> case is_atom(Ps) of
            true -> al_put(Env, al_str(Ps), true);
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> P = al_car(Ps),
                Nm = case is_atom(P) of
                    true -> P;
                    false -> case ((is_list(P) andalso P =/= []) andalso is_atom(al_car(P))) of
                        true -> al_car(P);
                        false -> nil
                    end
                end,
                xa_ffi_cb_env_unbind_params(
                    al_cdr(Ps),
                    case (Nm =:= nil orelse Nm =:= []) of
                        true -> Env;
                        false -> al_put(Env, al_str(Nm), true)
                    end
                );
                false -> Env
            end
        end
    end.

%% Push `(expr . cb-env)` items for a list of expressions onto the call-site checker worklist.
xa_ffi_push_env_exprs(Xs, CbEnv, Stk) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Stk;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xa_ffi_push_env_exprs(al_cdr(Xs), CbEnv, al_cons(al_cons(al_car(Xs), CbEnv), Stk));
            false -> al_cons(al_cons(Xs, CbEnv), Stk)
        end
    end.

%% Reject a callback form whose target name is shadowed by a local binding (closures can never be C callbacks).
xa_ffi_check_cb_target_local(E, CbEnv) ->
    Cb = xa_ffi_cb_decode(E),
    case maps:is_key(al_nth(1, Cb), CbEnv) of
        true -> error(("FFI error in ffi-callback: target " ++ (al_nth(1, Cb) ++ " is a local binding (lambdas/closures are not allowed); it must name a top-level def function")));
        false -> true
    end.

%% Iteratively verify all call sites in `stk` (the scanner has already expanded `->>` into direct calls): `c-fn`
%% callback signatures at `extern-c` calls, callback targets, and that every extern-c binding is only called directly.
xa_ffi_check_cb_calls_loop(Stk, ExtMap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            E = al_car(Item),
            CbEnv = al_cdr(Item),
            Rem = al_cdr(Stk),
            case al_null((is_list(E) andalso E =/= [])) of
                true ->
                    case (is_atom(E) andalso
                        (not (E =:= nil orelse E =:= [])) andalso
                        maps:is_key(al_str(E), ExtMap) andalso
                        (not maps:is_key(al_str(E), CbEnv))) of
                        true -> xa_ffi_first_class_extern_err(al_str(E), maps:get(al_str(E), ExtMap, nil));
                        false -> xa_ffi_check_cb_calls_loop(Rem, ExtMap)
                    end;
                false ->
                    Hd = al_car(E),
                    Args = al_cdr(E),
                    case (al_null(is_atom(Hd)) orelse (Hd =:= nil orelse Hd =:= [])) of
                        true -> xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(E, CbEnv, Rem), ExtMap);
                        false ->
                            Hn = string:lowercase(al_str(Hd)),
                            case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                                true -> xa_ffi_check_cb_calls_loop(Rem, ExtMap);
                                false -> case al_truthy(xa_ffi_cb_canon_p(E)) of
                                    true -> _Ok = xa_ffi_check_cb_target_local(E, CbEnv),
                                    xa_ffi_check_cb_calls_loop(Rem, ExtMap);
                                    false -> case ((Hn =:= "case") andalso (is_list(Args) andalso Args =/= [])) of
                                        true -> xa_ffi_check_cb_calls_loop(
                                            al_cons(al_cons(al_car(Args), CbEnv), xa_ffi_push_case_bodies(al_cdr(Args), CbEnv, Rem)),
                                            ExtMap
                                        );
                                        false -> case (Hn =:= "cond") of
                                            true -> xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(xa_leaf_cond_push(Args, nil), CbEnv, Rem), ExtMap);
                                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                                (is_list(Args) andalso Args =/= []) andalso
                                                al_truthy(xa_ffi_list_len_ok_p(al_car(Args)))) of
                                                true -> Bound = xa_ffi_cb_env_bind_loop(al_car(Args), CbEnv, CbEnv, (Hn =:= "let*"), Rem),
                                                xa_ffi_check_cb_calls_loop(
                                                    xa_ffi_push_env_exprs(al_cdr(Args), al_car(Bound), al_cdr(Bound)),
                                                    ExtMap
                                                );
                                                false -> case ((Hn =:= "lambda") andalso (is_list(Args) andalso Args =/= [])) of
                                                    true -> xa_ffi_check_cb_calls_loop(
                                                        xa_ffi_push_env_exprs(al_cdr(Args), xa_ffi_cb_env_unbind_params(al_car(Args), CbEnv), Rem),
                                                        ExtMap
                                                    );
                                                    false -> case ((Hn =:= "mv-let") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                        true -> xa_ffi_check_cb_calls_loop(
                                                            al_cons(al_cons(al_nth(1, Args), CbEnv), xa_ffi_push_env_exprs(al_cdr(al_cdr(Args)), xa_ffi_cb_env_unbind_params(al_car(Args), CbEnv), Rem)),
                                                            ExtMap
                                                        );
                                                        false -> case (maps:is_key(al_str(Hd), ExtMap) andalso (not maps:is_key(al_str(Hd), CbEnv))) of
                                                            true -> _Ok_1 = xa_ffi_check_ext_call_args(al_str(Hd), Args, maps:get(al_str(Hd), ExtMap, nil), 0, CbEnv),
                                                            xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(Args, CbEnv, Rem), ExtMap);
                                                            false -> xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(Args, CbEnv, Rem), ExtMap)
                                                        end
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

%% Push the body expressions (never the keys) of every `case` clause onto the checker worklist.
xa_ffi_push_case_bodies(Cls, CbEnv, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> Stk;
        false ->
            Cl = al_car(Cls),
            xa_ffi_push_case_bodies(
                al_cdr(Cls),
                CbEnv,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xa_ffi_push_env_exprs(al_cdr(Cl), CbEnv, Stk);
                    false -> Stk
                end
            )
    end.

%% Return true when `xs` is a proper (possibly empty) list.
xa_ffi_list_len_ok_p(Xs) ->
    (xa_ffi_list_len(Xs) >= 0).

%% Collect the top-level function bodies of `mod` into checker worklist items paired with an empty callback env.
xa_ffi_cmod_env_items_loop(Names, Funs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            Hit = xa_sb_get(al_car(Names), Funs),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_ffi_cmod_env_items_loop(al_cdr(Names), Funs, Acc);
                false ->
                    Frec = al_cdr(Hit),
                    Body = al_nth(3, Frec),
                    Env0 = xa_ffi_cb_env_unbind_params(al_nth(2, Frec), xa_ffi_cb_body_env(Body)),
                    xa_ffi_cmod_env_items_loop(al_cdr(Names), Funs, xa_ffi_push_env_exprs(Body, Env0, Acc))
            end
    end.

%% Conservatively forget aliases of any names assigned within the same function or top-level body.
xa_ffi_cb_body_env(Body) ->
    al_put(#{}, 'ffi-mutated', xa_typ_scan_mset_loop(Body, nil)).

%% Check all functions and top-level expressions of a module with callbacks or extern-c declarations.
xa_ffi_check_callback_call_sites(Mod, Exts, Cbs) ->
    ExtMap = xa_ffi_extern_params_map_loop(Exts, #{}),
    case ((Cbs =:= nil orelse Cbs =:= []) andalso (al_len(ExtMap) =:= 0)) of
        true -> true;
        false ->
            Tops = xa_cmod_xcmtops(Mod),
            Fitems = xa_ffi_cmod_env_items_loop(xa_cmod_xcmfunord(Mod), xa_cmod_xcmfuns(Mod), nil),
            xa_ffi_check_cb_calls_loop(xa_ffi_push_env_exprs(Tops, xa_ffi_cb_body_env(Tops), Fitems), ExtMap)
    end.

%% Return the last element of non-empty proper list `xs` (the RHS of a plain or typed `let` binding).
xa_ffi_last_elem(Xs) ->
    case al_null(al_pairp(al_cdr(Xs))) of
        true -> al_car(Xs);
        false -> xa_ffi_last_elem(al_cdr(Xs))
    end.

%% Reject callbacks outside object mode and check targets and call sites before dead code can be removed.
xa_ffi_check_callbacks_early(Mod) ->
    Cbs = al_car(xa_ffi_collect_callbacks_full(Mod)),
    Ffi = xa_cmod_ffi(Mod),
    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_car(Ffi);
        false -> nil
    end,
    case (Cbs =:= nil orelse Cbs =:= []) of
        true -> case (Exts =:= nil orelse Exts =:= []) of
            true -> true;
            false -> xa_ffi_check_callback_call_sites(Mod, Exts, nil)
        end;
        false -> case (not al_truthy(xa_cmod_out_obj_p(Mod))) of
            true -> error("FFI error: ffi-callback requires --out-obj <path.o>");
            false -> Td = xa_cmod_target_desc(Mod),
            Isa = case (Td =:= nil orelse Td =:= []) of
                true -> nil;
                false -> xa_tgt_isa(Td)
            end,
            Tt = xa_cmod_typtbl(Mod),
            Ftypes = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(Tt)
            end,
            Stypes = case (Tt =:= nil orelse Tt =:= []) of
                true -> nil;
                false -> al_car(al_cdr(Tt))
            end,
            _V = xa_ffi_validate_callbacks_loop(Cbs, Mod, Isa, xa_cmod_xcmfuns(Mod), Ftypes, Stypes, nil),
            xa_ffi_check_callback_call_sites(Mod, Exts, Cbs)
        end
    end.

%% Run full §2.1, §3.3, and §6 static validation for FFI declarations, callbacks, `--lib-prefix`, target-denied caps, and `--out-elf` gates.
xa_ffi_validate_mod(Mod) ->
    Td = xa_cmod_target_desc(Mod),
    Isa = xa_tgt_isa(Td),
    SymPfx = xa_tgt_sym_pfx(Td),
    OutObjP = xa_cmod_out_obj_p(Mod),
    LibP = xa_cmod_lib_mode_p(Mod),
    LibPfx = xa_cmod_lib_prefix(Mod),
    Ffi = xa_cmod_ffi(Mod),
    Exts = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_car(Ffi);
        false -> nil
    end,
    Exps = case (is_list(Ffi) andalso Ffi =/= []) of
        true -> al_cdr(Ffi);
        false -> nil
    end,
    Cbs = al_car(xa_ffi_collect_callbacks_full(Mod)),
    case al_null(xa_ffi_lib_prefix_valid_p(LibPfx)) of
        true -> error(("FFI error: invalid --lib-prefix identifier: " ++ al_str(LibPfx)));
        false -> case (al_truthy(LibP) andalso (not al_null(xa_ffi_lib_prefix_reserved_why(LibPfx)))) of
            true -> error(("FFI error: --lib-prefix " ++ (LibPfx ++ (" is reserved: " ++ xa_ffi_lib_prefix_reserved_why(LibPfx)))));
            false -> case (al_truthy(LibP) andalso (not al_truthy(OutObjP))) of
                true -> error("Target error: --lib requires --out-obj <path.o>");
                false -> case (al_truthy(LibP) andalso (not al_null(xa_cmod_xcmglobord(Mod)))) of
                    true -> error("FFI error: --lib mode forbids mutable defvar globals");
                    false -> case ((not al_truthy(OutObjP)) andalso (not (Exts =:= nil orelse Exts =:= []))) of
                        true -> error("FFI error: extern-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
                        false -> case ((not al_truthy(OutObjP)) andalso (not (Exps =:= nil orelse Exps =:= []))) of
                            true -> error("FFI error: export-c requires --out-obj <path.o> (not supported in static --out-elf mode)");
                            false -> case ((not al_truthy(OutObjP)) andalso (not (Cbs =:= nil orelse Cbs =:= []))) of
                                true -> error("FFI error: ffi-callback requires --out-obj <path.o> (not supported in static --out-elf mode)");
                                false -> EffDeny = xa_caps_eff_deny_mask(Mod),
                                _Dok = case (EffDeny =:= 0) of
                                    true -> true;
                                    false -> xa_ffi_check_denied_caps_loop(xa_cmod_xcmfunord(Mod), xa_cmod_fncaps(Mod), EffDeny)
                                end,
                                HasFfi = case (not (Exts =:= nil orelse Exts =:= [])) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (not (Exps =:= nil orelse Exps =:= [])) of
                                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                            _ ->
                                                case (not (Cbs =:= nil orelse Cbs =:= [])) of
                                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                    _ ->
                                                        LibP
                                                end
                                        end
                                end,
                                case (HasFfi =:= nil orelse HasFfi =:= []) of
                                    true -> Mod;
                                    false ->
                                        T0 = xa_ffi_seed_sym_map(["main", "_start"], SymPfx, reserved, #{}),
                                        T1 = xa_ffi_seed_sym_map(xa_ffi_lifecycle_names(LibPfx), SymPfx, lifecycle, T0),
                                        T2 = xa_ffi_validate_externs_loop(Exts, Isa, SymPfx, xa_cmod_xcmfuns(Mod), T1),
                                        Tt = xa_cmod_typtbl(Mod),
                                        Ftypes = case (Tt =:= nil orelse Tt =:= []) of
                                            true -> nil;
                                            false -> al_car(Tt)
                                        end,
                                        Stypes = case (Tt =:= nil orelse Tt =:= []) of
                                            true -> nil;
                                            false -> al_car(al_cdr(Tt))
                                        end,
                                        PalImports = case (Exps =:= nil orelse Exps =:= []) of
                                            true -> nil;
                                            false -> xa_air_rt_pal_import_names()
                                        end,
                                        _T3 = xa_ffi_validate_exports_loop(
                                            Exps,
                                            Mod,
                                            Isa,
                                            SymPfx,
                                            xa_cmod_xcmfuns(Mod),
                                            Ftypes,
                                            Stypes,
                                            xa_cmod_utbl(Mod),
                                            PalImports,
                                            T2
                                        ),
                                        _T4 = xa_ffi_validate_callbacks_loop(
                                            Cbs,
                                            Mod,
                                            Isa,
                                            xa_cmod_xcmfuns(Mod),
                                            Ftypes,
                                            Stypes,
                                            xa_cmod_utbl(Mod)
                                        ),
                                        _T5 = case ((Exts =:= nil orelse Exts =:= []) andalso (Cbs =:= nil orelse Cbs =:= [])) of
                                            true -> true;
                                            false -> xa_ffi_check_callback_call_sites(Mod, Exts, Cbs)
                                        end,
                                        Mod
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Tail-recursively collect and parse `(extern-c ...)` and `(export-c ...)` forms from a top-level form list.
xa_ffi_collect_decls_loop(Forms, Exts, Exps) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(Exts), lists:reverse(Exps));
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "extern-c") of
                        true -> xa_ffi_collect_decls_loop(Rem, al_cons(xa_ffi_parse_extern(F), Exts), Exps);
                        false -> case (Hn =:= "export-c") of
                            true -> xa_ffi_collect_decls_loop(Rem, Exts, al_cons(xa_ffi_parse_export(F), Exps));
                            false -> xa_ffi_collect_decls_loop(Rem, Exts, Exps)
                        end
                    end;
                false -> xa_ffi_collect_decls_loop(Rem, Exts, Exps)
            end
    end.

%% Collect and parse all `(extern-c ...)` and `(export-c ...)` declarations from `forms`, returning `(externs . exports)`.
xa_ffi_collect_decls(Forms) ->
    xa_ffi_collect_decls_loop(Forms, nil, nil).

%% Convert an ASCII string to uppercase for deterministic C header include guards.
xa_ffi_upper_ascii_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            Ch = case ((C >= 97) andalso (C =< 122)) of
                true -> al_sub("ABCDEFGHIJKLMNOPQRSTUVWXYZ", al_wrap((C - 97)), al_wrap((C - 96)));
                false -> al_sub(S, I, al_wrap((I + 1)))
            end,
            xa_ffi_upper_ascii_loop(S, al_wrap((I + 1)), N, (Acc ++ Ch))
    end.

%% Return the uppercase ASCII version of string `s`.
xa_ffi_upper_ascii(S) ->
    xa_ffi_upper_ascii_loop(S, 0, al_len(S), "").

%% Map an FFI boundary type string to its C99 type spelling for `--emit-header`.
xa_ffi_type_to_c99(Ty) ->
    case (Ty =:= "i64") of
        true -> "int64_t";
        false -> case (Ty =:= "u64") of
            true -> "uint64_t";
            false -> case (Ty =:= "i32") of
                true -> "int32_t";
                false -> case (Ty =:= "u32") of
                    true -> "uint32_t";
                    false -> case (Ty =:= "f64") of
                        true -> "double";
                        false -> case (Ty =:= "f32") of
                            true -> "float";
                            false -> case (Ty =:= "bool") of
                                true -> "bool";
                                false -> case (Ty =:= "c-ptr") of
                                    true -> "void *";
                                    false -> case (Ty =:= "c-str") of
                                        true -> "const char *";
                                        false -> case (Ty =:= "c-bytes") of
                                            true -> "const uint8_t *";
                                            false -> case (Ty =:= "c-mut-bytes") of
                                                true -> "uint8_t *";
                                                false -> case (Ty =:= "void") of
                                                    true -> "void";
                                                    false -> error(("FFI error: unknown FFI type for C99 header: " ++ al_str(Ty)))
                                                end
                                            end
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

%% Recognize C/C++ keywords, predefined tokens and names supplied by the header's standard includes.
xa_ffi_c_keyword_p(S) ->
    xa_ffi_str_in_p(
        S,
        [
            "auto",
            "break",
            "case",
            "char",
            "const",
            "continue",
            "default",
            "do",
            "double",
            "else",
            "enum",
            "extern",
            "float",
            "for",
            "goto",
            "if",
            "inline",
            "int",
            "long",
            "register",
            "restrict",
            "return",
            "short",
            "signed",
            "sizeof",
            "static",
            "struct",
            "switch",
            "typedef",
            "union",
            "unsigned",
            "void",
            "volatile",
            "while",
            "bool",
            "true",
            "false",
            "class",
            "namespace",
            "template",
            "typename",
            "new",
            "delete",
            "operator",
            "private",
            "protected",
            "public",
            "virtual",
            "this",
            "try",
            "catch",
            "throw",
            "using",
            "nullptr",
            "alignas",
            "alignof",
            "and",
            "and_eq",
            "asm",
            "bitand",
            "bitor",
            "char8_t",
            "char16_t",
            "char32_t",
            "compl",
            "concept",
            "consteval",
            "constexpr",
            "constinit",
            "const_cast",
            "co_await",
            "co_return",
            "co_yield",
            "decltype",
            "dynamic_cast",
            "explicit",
            "export",
            "friend",
            "mutable",
            "noexcept",
            "not",
            "not_eq",
            "or",
            "or_eq",
            "reinterpret_cast",
            "requires",
            "static_assert",
            "static_cast",
            "thread_local",
            "typeid",
            "wchar_t",
            "xor",
            "xor_eq",
            "typeof",
            "typeof_unqual",
            "NULL",
            "offsetof",
            "max_align_t",
            "ptrdiff_t",
            "size_t",
            "nullptr_t",
            "intptr_t",
            "uintptr_t",
            "intmax_t",
            "uintmax_t",
            "rsize_t"
        ]
    ).

%% Recognize stdint typedef families without blocking unrelated private identifiers ending in `_t`.
xa_ffi_c_stdint_name_p(S) ->
    P = xa_ffi_internal_sym_prefix(S, ["uint_fast", "int_fast", "uint_least", "int_least", "uint", "int"]),
    case al_truthy(P) of
        true ->
            xa_ffi_str_in_p(al_sub(S, al_len(P), al_len(S)), ["8_t", "16_t", "32_t", "64_t"]);
        false -> nil
    end.

%% Reject implementation-reserved names, header typedefs/macros (`ExtBytesRegistry`, `EXT_BYTES_*`), and standard macros.
xa_ffi_c_header_reserved_p(S) ->
    case (al_at(S, 0) =:= 95) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (S =:= "ExtBytesRegistry") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case xa_ffi_c_keyword_p(S) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case xa_ffi_c_stdint_name_p(S) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_ffi_internal_sym_prefix(
                                        S,
                                        [
                                            "ALIEN_FFI_",
                                            "ALIEN_EXT_BYTES_",
                                            "EXT_BYTES_",
                                            "INT8_",
                                            "INT16_",
                                            "INT32_",
                                            "INT64_",
                                            "UINT8_",
                                            "UINT16_",
                                            "UINT32_",
                                            "UINT64_",
                                            "INT_LEAST",
                                            "UINT_LEAST",
                                            "INT_FAST",
                                            "UINT_FAST",
                                            "INTPTR_",
                                            "UINTPTR_",
                                            "INTMAX_",
                                            "UINTMAX_",
                                            "PTRDIFF_",
                                            "SIG_ATOMIC_",
                                            "SIZE_",
                                            "RSIZE_",
                                            "WCHAR_",
                                            "WINT_"
                                        ]
                                    )
                            end
                    end
            end
    end.

%% Replace non-C-identifier characters in parameter name `s` with `_` for clean C99/C++ prototypes.
xa_ffi_sanitize_param_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            Ch = case al_truthy(xa_ffi_c_ident_cont_p(C)) of
                true -> al_sub(S, I, al_wrap((I + 1)));
                false -> "_"
            end,
            xa_ffi_sanitize_param_loop(S, al_wrap((I + 1)), N, (Acc ++ Ch))
    end.

%% Produce a valid, non-keyword C99/C++ parameter identifier from an Alien parameter name and index.
xa_ffi_c_param_name(Raw, Idx) ->
    S0 = case (is_list(Raw) andalso (al_len(Raw) > 0)) of
        true -> xa_ffi_sanitize_param_loop(Raw, 0, al_len(Raw), "");
        false -> ("arg" ++ al_str(Idx))
    end,
    S1 = case al_truthy(xa_ffi_c_ident_start_p(al_at(S0, 0))) of
        true -> S0;
        false -> ("p_" ++ S0)
    end,
    case al_truthy(xa_ffi_c_header_reserved_p(S1)) of
        true -> ("p_" ++ S1);
        false -> S1
    end.

%% Format a C99 declaration pair (`type` + `name`) without a redundant space after `*`.
xa_ffi_c99_decl(Cty, Name) ->
    N = al_len(Cty),
    case ((N > 0) andalso (al_at(Cty, al_wrap((N - 1))) =:= 42)) of
        true -> (Cty ++ Name);
        false -> (Cty ++ (" " ++ Name))
    end.

%% Suffix a colliding C99 parameter candidate with _<k> until unique in seen.
xa_ffi_c99_dedup_param_k(Cand, K, Seen) ->
    Nm = (Cand ++ ("_" ++ al_str(K))),
    case (not maps:is_key(Nm, Seen)) of
        true -> Nm;
        false -> xa_ffi_c99_dedup_param_k(Cand, al_wrap((K + 1)), Seen)
    end.

%% Resolve a sanitized C99 parameter name against seen names, appending _<idx> on collision.
xa_ffi_c99_dedup_param(Base, Idx, Seen) ->
    case (not maps:is_key(Base, Seen)) of
        true -> Base;
        false ->
            Cand = (Base ++ ("_" ++ al_str(Idx))),
            case (not maps:is_key(Cand, Seen)) of
                true -> Cand;
                false -> xa_ffi_c99_dedup_param_k(Cand, 1, Seen)
            end
    end.

%% Map an FFI boundary type (atomic or `c-fn` looked up in `cb-map`) to its C99 type spelling.
xa_ffi_type_to_c99_with_cb(Ty, CbMap) ->
    case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
        true ->
            Key = xa_ffi_sig_type_key(xa_ffi_c_fn_params(Ty), xa_ffi_c_fn_ret(Ty)),
            case ((not (CbMap =:= nil orelse CbMap =:= [])) andalso maps:is_key(Key, CbMap)) of
                true -> maps:get(Key, CbMap, nil);
                false -> "void *"
            end;
        false -> xa_ffi_type_to_c99(Ty)
    end.

%% Collect all callback typedef names recorded in `cb-map` into a set so parameter names never shadow typedefs.
% local
xa_ffi_cb_typedef_set_loop(Ks, CbMap, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_ffi_cb_typedef_set_loop(al_cdr(Ks), CbMap, al_put(Acc, maps:get(al_car(Ks), CbMap, nil), true))
    end.

%% Build a lookup set of emitted callback typedef names from `cb-map` (empty map when `cb-map` is nil).
% local
xa_ffi_cb_typedef_set(CbMap) ->
    case (CbMap =:= nil orelse CbMap =:= []) of
        true -> #{};
        false -> xa_ffi_cb_typedef_set_loop(maps:keys(CbMap), CbMap, #{})
    end.

%% Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty), resolving `c-fn` via `cb-map`.
xa_ffi_c99_params_loop_cb(Ps, Idx, Seen, CbMap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (Idx =:= 0) of
                true -> "void";
                false -> Acc
            end;
        false ->
            P = al_car(Ps),
            CbSet = xa_ffi_cb_typedef_set(CbMap),
            PnmRaw = xa_ffi_c_param_name(al_car(P), Idx),
            Pnm0 = case maps:is_key(PnmRaw, CbSet) of
                true -> ("p_" ++ PnmRaw);
                false -> PnmRaw
            end,
            Pnm = xa_ffi_c99_dedup_param(Pnm0, Idx, Seen),
            Nseen0 = al_put(Seen, Pnm, true),
            IsCb = ((al_cdr(P) =:= "c-bytes") orelse (al_cdr(P) =:= "c-mut-bytes")),
            Lnm0 = case al_truthy(IsCb) of
                true -> (Pnm ++ "_len");
                false -> ""
            end,
            Lnm = case al_truthy(IsCb) of
                true ->
                    xa_ffi_c99_dedup_param(
                        case maps:is_key(Lnm0, CbSet) of
                            true -> ("p_" ++ Lnm0);
                            false -> Lnm0
                        end,
                        Idx,
                        Nseen0
                    );
                false -> ""
            end,
            Nseen = case al_truthy(IsCb) of
                true -> al_put(Nseen0, Lnm, true);
                false -> Nseen0
            end,
            Cty = xa_ffi_type_to_c99_with_cb(al_cdr(P), CbMap),
            Decl = case al_truthy(IsCb) of
                true -> (xa_ffi_c99_decl(Cty, Pnm) ++ (", " ++ xa_ffi_c99_decl("size_t", Lnm)));
                false -> xa_ffi_c99_decl(Cty, Pnm)
            end,
            Nacc = case (Idx =:= 0) of
                true -> Decl;
                false -> (Acc ++ (", " ++ Decl))
            end,
            xa_ffi_c99_params_loop_cb(al_cdr(Ps), al_wrap((Idx + 1)), Nseen, CbMap, Nacc)
    end.

%% Format a typed FFI parameter list into a C99 parameter list string (emitting `"void"` when empty).
xa_ffi_c99_params_loop(Ps, Idx, Seen, Acc) ->
    xa_ffi_c99_params_loop_cb(Ps, Idx, Seen, nil, Acc).

%% Generate a numbered callback typedef identifier, leaving user-exported names available unchanged.
xa_ffi_next_cb_typedef(Pfx, Idx, Exports) ->
    Nm = (Pfx ++ ("cb_" ++ (al_str(Idx) ++ "_t"))),
    case maps:is_key(Nm, Exports) of
        true -> xa_ffi_next_cb_typedef(Pfx, al_wrap((Idx + 1)), Exports);
        false -> al_cons(Nm, al_wrap((Idx + 1)))
    end.

%% Collect structurally deduplicated C99 callback `typedef`s from one parameter list into `(cb-map idx lines-rev)`.
xa_ffi_collect_cb_typedefs_params(Ps, Pfx, CbMap, Idx, LinesRev, Exports) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [CbMap, Idx, LinesRev];
        false ->
            Ty = al_cdr(al_car(Ps)),
            case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
                true ->
                    Cps = xa_ffi_c_fn_params(Ty),
                    Crty = xa_ffi_c_fn_ret(Ty),
                    Key = xa_ffi_sig_type_key(Cps, Crty),
                    case maps:is_key(Key, CbMap) of
                        true -> xa_ffi_collect_cb_typedefs_params(al_cdr(Ps), Pfx, CbMap, Idx, LinesRev, Exports);
                        false ->
                            Td = xa_ffi_next_cb_typedef(Pfx, Idx, Exports),
                            TdName = al_car(Td),
                            CbMap1 = al_put(CbMap, Key, TdName),
                            RetC = xa_ffi_type_to_c99(Crty),
                            PsC = xa_ffi_c99_params_loop_cb(Cps, 0, #{}, CbMap1, ""),
                            Sep = case ((al_len(RetC) > 0) andalso (al_at(RetC, al_wrap((al_len(RetC) - 1))) =:= 42)) of
                                true -> "";
                                false -> " "
                            end,
                            Line = ("typedef " ++ (RetC ++ (Sep ++ ("(*" ++ (TdName ++ (")(" ++ (PsC ++ ");\n"))))))),
                            xa_ffi_collect_cb_typedefs_params(
                                al_cdr(Ps),
                                Pfx,
                                CbMap1,
                                al_cdr(Td),
                                al_cons(Line, LinesRev),
                                Exports
                            )
                    end;
                false -> xa_ffi_collect_cb_typedefs_params(al_cdr(Ps), Pfx, CbMap, Idx, LinesRev, Exports)
            end
    end.

%% Collect structurally deduplicated C99 callback `typedef`s across a list of `extern-c` or `export-c` declarations.
xa_ffi_collect_cb_typedefs_decls(Decls, Pfx, CbMap, Idx, LinesRev, Exports) ->
    case (Decls =:= nil orelse Decls =:= []) of
        true -> [CbMap, Idx, LinesRev];
        false ->
            D = al_car(Decls),
            Ps = al_nth(3, D),
            Res = xa_ffi_collect_cb_typedefs_params(Ps, Pfx, CbMap, Idx, LinesRev, Exports),
            xa_ffi_collect_cb_typedefs_decls(
                al_cdr(Decls),
                Pfx,
                al_nth(0, Res),
                al_nth(1, Res),
                al_nth(2, Res),
                Exports
            )
    end.

%% Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for callback typedefs and
%% annotating non-zero `:on-error` sentinels with `<pfx>alien_last_error()`.
xa_ffi_emit_exports_loop_cb_pfx(Exps, CbMap, Pfx, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false ->
            D = al_car(Exps),
            Csym = xa_ffi_exp_c_sym(D),
            Ps = xa_ffi_exp_params(D),
            Rty = xa_ffi_exp_ret(D),
            OnErr = xa_ffi_exp_on_error(D),
            RetC = xa_ffi_type_to_c99(Rty),
            PsC = xa_ffi_c99_params_loop_cb(Ps, 0, #{}, CbMap, ""),
            Note = case (OnErr =:= 0) of
                true -> "";
                false -> (" /* returns " ++ (al_str(OnErr) ++ (" on runtime/lifecycle error; inspect " ++ (Pfx ++ "alien_last_error() */"))))
            end,
            Line = (xa_ffi_c99_decl(RetC, Csym) ++ ("(" ++ (PsC ++ (");" ++ (Note ++ "\n"))))),
            xa_ffi_emit_exports_loop_cb_pfx(al_cdr(Exps), CbMap, Pfx, (Acc ++ Line))
    end.

%% Format all `(export-c ...)` entries into C99 function prototype lines, using `cb-map` for any callback typedefs.
xa_ffi_emit_exports_loop_cb(Exps, CbMap, Acc) ->
    xa_ffi_emit_exports_loop_cb_pfx(Exps, CbMap, "", Acc).

%% Format all `(export-c ...)` entries into C99 function prototype lines.
xa_ffi_emit_exports_loop(Exps, Acc) ->
    xa_ffi_emit_exports_loop_cb(Exps, nil, Acc).

%% Concatenate a list of strings in order into a single string.
xa_ffi_join_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_ffi_join_strs(al_cdr(Xs), (Acc ++ al_car(Xs)))
    end.

%% Record public C export names and reject names that cannot be spelled unchanged in a portable header.
xa_ffi_header_export_names(Exports, Seen) ->
    case (Exports =:= nil orelse Exports =:= []) of
        true -> Seen;
        false ->
            Nm = xa_ffi_exp_c_sym(al_car(Exports)),
            case al_truthy(xa_ffi_c_header_reserved_p(Nm)) of
                true -> error(("FFI error: cannot emit header for reserved C/C++ export name: " ++ Nm));
                false -> xa_ffi_header_export_names(al_cdr(Exports), al_put(Seen, Nm, true))
            end
    end.

%% Hex-encode ASCII prefix bytes so case-distinct prefixes (e.g. `db_` vs `DB_`) get collision-free header guards.
% local
xa_ffi_hex_nibble(N) ->
    al_sub("0123456789ABCDEF", N, al_wrap((N + 1))).

%% Tail-recursively hex-encode `s` from index `i` to `n`.
% local
xa_ffi_hex_encode_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> xa_ffi_join_strs(lists:reverse(Acc), "");
        false ->
            B = al_at(S, I),
            Hi = xa_ffi_hex_nibble(((B bsr 4) band 15)),
            Lo = xa_ffi_hex_nibble((B band 15)),
            xa_ffi_hex_encode_loop(S, al_wrap((I + 1)), N, al_cons((Hi ++ Lo), Acc))
    end.

%% Emit the shared versioned ExtBytesRegistry v1 typedef and constants wrapped in ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED.
% local
xa_ffi_emit_eb_registry_block() ->
    xa_ffi_join_strs(
        [
            "#ifndef ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED\n",
            "#define ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED 1\n",
            "#define EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
            "#define ALIEN_EXT_BYTES_REGISTRY_MAGIC 0x5232455854425954ULL\n",
            "#define EXT_BYTES_REGISTRY_ABI_V1 1U\n",
            "#define EXT_BYTES_UNMAP_NONE 0U\n",
            "#define EXT_BYTES_UNMAP_MUNMAP 1U\n",
            "#define EXT_BYTES_REVOKE_RETRYABLE 0U\n",
            "#define EXT_BYTES_REVOKE_QUARANTINE 1U\n",
            "#define EXT_BYTES_OK 0\n",
            "#define EXT_BYTES_ERR_INVAL (-1)\n",
            "#define EXT_BYTES_ERR_BUSY (-2)\n",
            "#define EXT_BYTES_ERR_NOMEM (-3)\n",
            "#define EXT_BYTES_ERR_VA_CAP (-4)\n",
            "#define EXT_BYTES_ERR_RANGE (-5)\n",
            "#define EXT_BYTES_ERR_ALIGN (-6)\n",
            "#define EXT_BYTES_ERR_OVERLAP (-7)\n",
            "#define EXT_BYTES_ERR_OWNER_EXHAUSTED (-8)\n",
            "#define EXT_BYTES_ERR_GEN_EXHAUSTED (-9)\n",
            "#define EXT_BYTES_ERR_ACTIVE_FRAME (-10)\n",
            "#define EXT_BYTES_ERR_PINNED (-11)\n",
            "#define EXT_BYTES_ERR_INVALID_SLOT (-12)\n",
            "#define EXT_BYTES_ERR_UNMAP_FAILED (-13)\n",
            "#define EXT_BYTES_ERR_TABLE_FULL (-14)\n",
            "typedef struct ExtBytesRegistry {\n",
            "    uint64_t magic;\n",
            "    uint32_t abi_version;\n",
            "    uint32_t reg_size;\n",
            "    uint64_t va_lock;\n",
            "    uint64_t next_owner_id;\n",
            "    uint64_t next_gen;\n",
            "    uint64_t va_cap;\n",
            "    uint64_t va_reserved;\n",
            "    uint64_t r_ptr;\n",
            "    uint64_t r_len;\n",
            "    uint64_t r_cap;\n",
            "    uint64_t next_res_id;\n",
            "    uint64_t f_ptr;\n",
            "    uint64_t f_len;\n",
            "    uint64_t f_cap;\n",
            "    uint64_t reserved0;\n",
            "    uint64_t reserved1;\n",
            "} ExtBytesRegistry;\n",
            "#endif /* ALIEN_EXT_BYTES_REGISTRY_V1_DEFINED */\n\n"
        ],
        ""
    ).

%% Target-aware C99/C++-compatible header emitter with explicit ext-bytes lifecycle toggle `has-eb`.
xa_ffi_emit_header_for_tgt_opts(Exports, Externs, LibPfx, TgtDesc, HasEb) ->
    Pfx = case (LibPfx =:= nil orelse LibPfx =:= []) of
        true -> "";
        false -> LibPfx
    end,
    case al_null(xa_ffi_lib_prefix_valid_p(Pfx)) of
        true -> error(("FFI error: invalid --lib-prefix identifier: " ++ al_str(Pfx)));
        false ->
            Guard = case (al_len(Pfx) > 0) of
                true -> ("ALIEN_FFI_HDR_" ++ (xa_ffi_hex_encode_loop(Pfx, 0, al_len(Pfx), nil) ++ "_H"));
                false -> "ALIEN_FFI_EXPORTS_H"
            end,
            ExportNames = xa_ffi_header_export_names(Exports, #{}),
            CbR1 = xa_ffi_collect_cb_typedefs_decls(Externs, Pfx, #{}, 0, nil, ExportNames),
            CbR2 = xa_ffi_collect_cb_typedefs_decls(
                Exports,
                Pfx,
                al_nth(0, CbR1),
                al_nth(1, CbR1),
                al_nth(2, CbR1),
                ExportNames
            ),
            CbMap = al_nth(0, CbR2),
            CbLines = lists:reverse(al_nth(2, CbR2)),
            CbSec = case (CbLines =:= nil orelse CbLines =:= []) of
                true -> "";
                false -> ("/* Callback function-pointer typedefs */\n" ++ (xa_ffi_join_strs(CbLines, "") ++ "\n"))
            end,
            Hdr = xa_ffi_join_strs(
                [
                    "/* Auto-generated by Alien (--emit-header). Do not edit by hand.\n",
                    " *\n",
                    " * Safety and ABI Contract (v1):\n",
                    " * - c-str is param-only in v1 (disallowed as return values).\n",
                    " * - ",
                    Pfx,
                    "alien_last_error() returns a thread-local NUL-terminated UTF-8\n",
                    " *   error string (or NULL) valid until the next Alien call or thread\n",
                    " *   detach on the same thread.\n",
                    " * - Throwing C++ exceptions, calling longjmp(), or POSIX thread\n",
                    " *   cancellation across active Alien frames is Undefined Behavior.\n",
                    " * - The host must quiesce all concurrent calls into this library and\n",
                    " *   detach or join all worker threads before calling\n",
                    " *   ",
                    Pfx,
                    "alien_lib_shutdown() or dlclose().\n",
                    " */\n#ifndef ",
                    Guard,
                    "\n#define ",
                    Guard,
                    "\n\n"
                ],
                ""
            ),
            Incs = ("#include <stdint.h>\n#include <stddef.h>\n#include <stdbool.h>\n\n" ++ "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"),
            EbReg = case al_truthy(HasEb) of
                true -> xa_ffi_emit_eb_registry_block();
                false -> ""
            end,
            EbLife = case al_truthy(HasEb) of
                true ->
                    xa_ffi_join_strs(
                        [
                            "/* Runtime Request R2 ext-bytes host mapping lifecycle exports */\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_registry_init(ExtBytesRegistry *reg, size_t reg_size, uint32_t abi_version);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_bind_registry(ExtBytesRegistry *reg);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_disable_host_reg(void);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_set_va_cap(uint64_t cap_bytes);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_va_reserve(uint64_t byte_len, uint64_t *out_res_id);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_va_release(uint64_t res_id);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_va_quarantine_raw(uint64_t res_id, uint64_t foot_lo, uint64_t foot_hi);\n",
                            "int64_t ",
                            Pfx,
                            "alien_ext_bytes_register(const void *base, size_t len, uint64_t owner_tag, uint32_t unmap_mode, uint64_t res_id);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_pin(int64_t slot_tok);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_unpin(int64_t slot_tok);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_revoke(int64_t slot_tok);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_force_revoke_tag(uint64_t owner_tag, uint32_t flags);\n",
                            "int32_t ",
                            Pfx,
                            "alien_ext_bytes_force_revoke_thread(uint32_t flags);\n\n"
                        ],
                        ""
                    );
                false -> "\n"
            end,
            Life = xa_ffi_join_strs(
                [
                    "/* Alien library lifecycle and error-reporting exports */\n",
                    "uint32_t ",
                    Pfx,
                    "alien_abi_version(void);\n",
                    "int32_t ",
                    Pfx,
                    "alien_lib_init(void);\n",
                    "int32_t ",
                    Pfx,
                    "alien_lib_thread_detach(void);\n",
                    "int32_t ",
                    Pfx,
                    "alien_lib_shutdown(void);\n",
                    "const char *",
                    Pfx,
                    "alien_last_error(void);\n",
                    EbLife
                ],
                ""
            ),
            Body = case (Exports =:= nil orelse Exports =:= []) of
                true -> "";
                false -> ("/* User-exported Alien functions (export-c) */\n" ++ (xa_ffi_emit_exports_loop_cb_pfx(Exports, CbMap, Pfx, "") ++ "\n"))
            end,
            Ftr = ("#ifdef __cplusplus\n}\n#endif\n\n#endif /* " ++ (Guard ++ " */\n")),
            xa_ffi_join_strs([Hdr, Incs, EbReg, CbSec, Life, Body, Ftr], "")
    end.

%% Target-aware C99/C++-compatible header emitter: omits the 13 POSIX R2 host-mapping exports on Win64 and Wasm32.
xa_ffi_emit_header_for_tgt(Exports, Externs, LibPfx, TgtDesc) ->
    xa_ffi_emit_header_for_tgt_opts(
        Exports,
        Externs,
        LibPfx,
        TgtDesc,
        xa_ffi_tgt_has_eb_host_p(TgtDesc)
    ).

%% Emit a deterministic, C99/C++-compatible header with deduplicated callback typedefs, lifecycle exports, and user exports.
xa_ffi_emit_header_ext(Exports, Externs, LibPfx) ->
    xa_ffi_emit_header_for_tgt(Exports, Externs, LibPfx, nil).

%% Emit a deterministic, C99/C++-compatible header declaring the 5 lifecycle exports and every `(export-c ...)` entry.
xa_ffi_emit_header(Exports, LibPfx) ->
    xa_ffi_emit_header_ext(Exports, nil, LibPfx).

%% Report whether an FFI type AST represents a structured `(c-fn ...)` callback type.
xa_ffi_c_fn_ty_p(Fty) ->
    ((is_list(Fty) andalso Fty =/= []) andalso (al_car(Fty) =:= 'c-fn')).

%% Extract the FFI type from a parameter entry of the form `(name . ty)`, `(name ty)`, or bare `ty`.
xa_ffi_param_ty_of(P) ->
    case al_truthy(xa_ffi_c_fn_ty_p(P)) of
        true -> P;
        false -> case is_list(P) of
            true -> P;
            false -> case (is_list(P) andalso P =/= []) of
                true -> D = al_cdr(P),
                Ty = case ((is_list(D) andalso D =/= []) andalso al_null(al_cdr(D)) andalso al_null(xa_ffi_c_fn_ty_p(D))) of
                    true -> al_car(D);
                    false -> D
                end,
                case is_atom(Ty) of
                    true -> al_str(Ty);
                    false -> Ty
                end;
                false -> al_str(P)
            end
        end
    end.

%% Return the natural C ABI scalar byte size for an FFI boundary type (`bool`=1, `i32`/`u32`/`f32`=4, 64-bit/ptr/`c-fn`=8).
xa_ffi_type_size(Ty) ->
    case al_truthy(xa_ffi_c_fn_ty_p(Ty)) of
        true -> 8;
        false -> case (Ty =:= "bool") of
            true -> 1;
            false -> case ((Ty =:= "i32") orelse (Ty =:= "u32") orelse (Ty =:= "f32")) of
                true -> 4;
                false -> 8
            end
        end
    end.

%% Round non-negative byte offset `off` up to the next multiple of power-of-two `align`.
xa_ffi_align_up(Off, Align) ->
    case (Align =< 1) of
        true -> Off;
        false ->
            Rem = (Off band al_wrap((Align - 1))),
            case (Rem =:= 0) of
                true -> Off;
                false -> al_wrap((Off + al_wrap((Align - Rem))))
            end
    end.

%% Classify Win64 x86-64 arguments: single positional slot 0..3 in regs, 4..15 at `[rsp + 32 + (slot - 4)*8]` (`c-bytes` takes 2 slots).
xa_ffi_classify_win64_at(Ps, Idx, Pos, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ty = xa_ffi_param_ty_of(al_car(Ps)),
            Sz = xa_ffi_type_size(Ty),
            case ((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) of
                true ->
                    PCls = case (Pos < 4) of
                        true -> "gpr";
                        false -> "stack"
                    end,
                    PSlot = case (Pos < 4) of
                        true -> Pos;
                        false -> al_wrap((32 + al_wrap((al_wrap((Pos - 4)) * 8))))
                    end,
                    P1 = al_wrap((Pos + 1)),
                    LCls = case (P1 < 4) of
                        true -> "gpr";
                        false -> "stack"
                    end,
                    LSlot = case (P1 < 4) of
                        true -> P1;
                        false -> al_wrap((32 + al_wrap((al_wrap((P1 - 4)) * 8))))
                    end,
                    xa_ffi_classify_win64_at(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        al_wrap((Pos + 2)),
                        al_cons([Idx, "cbytes", al_cons(PCls, PSlot), al_cons(LCls, LSlot)], Acc)
                    );
                false ->
                    Cls = case (Pos < 4) of
                        true ->
                            case al_truthy(xa_ffi_type_is_fpr_p(Ty)) of
                                true -> "fpr";
                                false -> "gpr"
                            end;
                        false -> "stack"
                    end,
                    Slot = case (Pos < 4) of
                        true -> Pos;
                        false -> al_wrap((32 + al_wrap((al_wrap((Pos - 4)) * 8))))
                    end,
                    xa_ffi_classify_win64_at(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        al_wrap((Pos + 1)),
                        al_cons([Idx, Cls, Slot, Sz], Acc)
                    )
            end
    end.

%% Wrapper for Win64 argument classification starting at positional slot `idx`.
xa_ffi_classify_win64_loop(Ps, Idx, Acc) ->
    xa_ffi_classify_win64_at(Ps, Idx, Idx, Acc).

%% Classify independent-counter 8-byte-stack ABI arguments (SysV x86-64 with max-gpr=6; Linux AAPCS64 with max-gpr=8).
xa_ffi_classify_indep8_loop(Ps, Idx, Gpr, Fpr, StkOff, MaxGpr, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ty = xa_ffi_param_ty_of(al_car(Ps)),
            Sz = xa_ffi_type_size(Ty),
            IsFpr = xa_ffi_type_is_fpr_p(Ty),
            case ((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) of
                true -> PCls = case (Gpr < MaxGpr) of
                    true -> "gpr";
                    false -> "stack"
                end,
                PSlot = case (Gpr < MaxGpr) of
                    true -> Gpr;
                    false -> StkOff
                end,
                G1 = case (Gpr < MaxGpr) of
                    true -> al_wrap((Gpr + 1));
                    false -> Gpr
                end,
                S1 = case (Gpr < MaxGpr) of
                    true -> StkOff;
                    false -> al_wrap((StkOff + 8))
                end,
                LCls = case (G1 < MaxGpr) of
                    true -> "gpr";
                    false -> "stack"
                end,
                LSlot = case (G1 < MaxGpr) of
                    true -> G1;
                    false -> S1
                end,
                G2 = case (G1 < MaxGpr) of
                    true -> al_wrap((G1 + 1));
                    false -> G1
                end,
                S2 = case (G1 < MaxGpr) of
                    true -> S1;
                    false -> al_wrap((S1 + 8))
                end,
                xa_ffi_classify_indep8_loop(
                    al_cdr(Ps),
                    al_wrap((Idx + 1)),
                    G2,
                    Fpr,
                    S2,
                    MaxGpr,
                    al_cons([Idx, "cbytes", al_cons(PCls, PSlot), al_cons(LCls, LSlot)], Acc)
                );
                false -> case (al_truthy(IsFpr) andalso (Fpr < 8)) of
                    true -> xa_ffi_classify_indep8_loop(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        Gpr,
                        al_wrap((Fpr + 1)),
                        StkOff,
                        MaxGpr,
                        al_cons([Idx, "fpr", Fpr, Sz], Acc)
                    );
                    false -> case ((IsFpr =:= nil orelse IsFpr =:= []) andalso (Gpr < MaxGpr)) of
                        true -> xa_ffi_classify_indep8_loop(
                            al_cdr(Ps),
                            al_wrap((Idx + 1)),
                            al_wrap((Gpr + 1)),
                            Fpr,
                            StkOff,
                            MaxGpr,
                            al_cons([Idx, "gpr", Gpr, Sz], Acc)
                        );
                        false -> xa_ffi_classify_indep8_loop(
                            al_cdr(Ps),
                            al_wrap((Idx + 1)),
                            Gpr,
                            Fpr,
                            al_wrap((StkOff + 8)),
                            MaxGpr,
                            al_cons([Idx, "stack", StkOff, Sz], Acc)
                        )
                    end
                end
            end
    end.

%% Classify Apple arm64 (AAPCS64-Darwin) arguments: packed naturally-aligned fixed stack args, 8-byte variadic stack slots.
xa_ffi_classify_apple_a64_loop(Ps, Idx, Gpr, Fpr, StkOff, Nfixed, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ty = xa_ffi_param_ty_of(al_car(Ps)),
            Sz = xa_ffi_type_size(Ty),
            IsFpr = xa_ffi_type_is_fpr_p(Ty),
            IsVar = ((Nfixed > 0) andalso (Idx >= Nfixed)),
            case ((Ty =:= "c-bytes") orelse (Ty =:= "c-mut-bytes")) of
                true -> PCls = case (Gpr < 8) of
                    true -> "gpr";
                    false -> "stack"
                end,
                POff = case (Gpr < 8) of
                    true -> Gpr;
                    false -> xa_ffi_align_up(StkOff, 8)
                end,
                G1 = case (Gpr < 8) of
                    true -> al_wrap((Gpr + 1));
                    false -> Gpr
                end,
                S1 = case (Gpr < 8) of
                    true -> StkOff;
                    false -> al_wrap((POff + 8))
                end,
                LCls = case (G1 < 8) of
                    true -> "gpr";
                    false -> "stack"
                end,
                LOff = case (G1 < 8) of
                    true -> G1;
                    false -> xa_ffi_align_up(S1, 8)
                end,
                G2 = case (G1 < 8) of
                    true -> al_wrap((G1 + 1));
                    false -> G1
                end,
                S2 = case (G1 < 8) of
                    true -> S1;
                    false -> al_wrap((LOff + 8))
                end,
                xa_ffi_classify_apple_a64_loop(
                    al_cdr(Ps),
                    al_wrap((Idx + 1)),
                    G2,
                    Fpr,
                    S2,
                    Nfixed,
                    al_cons([Idx, "cbytes", al_cons(PCls, POff), al_cons(LCls, LOff)], Acc)
                );
                false -> case al_truthy(IsVar) of
                    true -> Off = xa_ffi_align_up(StkOff, 8),
                    xa_ffi_classify_apple_a64_loop(
                        al_cdr(Ps),
                        al_wrap((Idx + 1)),
                        Gpr,
                        Fpr,
                        al_wrap((Off + 8)),
                        Nfixed,
                        al_cons([Idx, "stack", Off, 8], Acc)
                    );
                    false -> case (al_truthy(IsFpr) andalso (Fpr < 8)) of
                        true -> xa_ffi_classify_apple_a64_loop(
                            al_cdr(Ps),
                            al_wrap((Idx + 1)),
                            Gpr,
                            al_wrap((Fpr + 1)),
                            StkOff,
                            Nfixed,
                            al_cons([Idx, "fpr", Fpr, Sz], Acc)
                        );
                        false -> case ((IsFpr =:= nil orelse IsFpr =:= []) andalso (Gpr < 8)) of
                            true -> xa_ffi_classify_apple_a64_loop(
                                al_cdr(Ps),
                                al_wrap((Idx + 1)),
                                al_wrap((Gpr + 1)),
                                Fpr,
                                StkOff,
                                Nfixed,
                                al_cons([Idx, "gpr", Gpr, Sz], Acc)
                            );
                            false -> Off_1 = xa_ffi_align_up(StkOff, Sz),
                            xa_ffi_classify_apple_a64_loop(
                                al_cdr(Ps),
                                al_wrap((Idx + 1)),
                                Gpr,
                                Fpr,
                                al_wrap((Off_1 + Sz)),
                                Nfixed,
                                al_cons([Idx, "stack", Off_1, Sz], Acc)
                            )
                        end
                    end
                end
            end
    end.

%% Classify FFI parameter list into `(list param-index class slot size)` entries for target descriptor `td` and `nfixed`.
xa_ffi_classify_args(Params, Td, Nfixed) ->
    Nf = case (is_number(Nfixed) andalso (Nfixed > 0)) of
        true -> Nfixed;
        false -> 0
    end,
    case al_truthy(xa_tgt_win64_abi_p(Td)) of
        true -> xa_ffi_classify_win64_loop(Params, 0, nil);
        false -> case al_truthy(xa_tgt_x64_p(Td)) of
            true -> xa_ffi_classify_indep8_loop(Params, 0, 0, 0, 0, 6, nil);
            false -> case (al_truthy(xa_tgt_a64_p(Td)) andalso al_truthy(xa_tgt_apple_p(Td))) of
                true -> xa_ffi_classify_apple_a64_loop(Params, 0, 0, 0, 0, Nf, nil);
                false -> xa_ffi_classify_indep8_loop(Params, 0, 0, 0, 0, 8, nil)
            end
        end
    end.

%% Clang's modulemap lexer retains escapes in header names; reject ambiguous path bytes rather than changing the lookup path.
xa_ffi_modulemap_path_safe_p(Path, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(Path, I),
            case (C >= 32) of
                true ->
                    case (not (C =:= 127)) of
                        true ->
                            case (not (C =:= 34)) of
                                true ->
                                    case (not (C =:= 92)) of
                                        true ->
                                            xa_ffi_modulemap_path_safe_p(Path, al_wrap((I + 1)), N);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Return true when `mod-name` is a valid C identifier and not a reserved Clang/Swift modulemap directive keyword.
xa_ffi_modulemap_name_valid_p(ModName) ->
    case al_truthy(xa_ffi_c_ident_p(ModName)) of
        true ->
            (not al_truthy(xa_ffi_str_in_p(
    ModName,
    [
        "module",
        "explicit",
        "framework",
        "extern",
        "export",
        "export_as",
        "use",
        "requires",
        "header",
        "umbrella",
        "textual",
        "private",
        "exclude",
        "link",
        "config_macros",
        "conflict"
    ]
)));
        false -> nil
    end.

%% Emit a validated Clang/Swift `module.modulemap` referencing `hdr-file` for module `mod-name`.
xa_ffi_emit_modulemap(ModName, HdrFile) ->
    case (not al_truthy(xa_ffi_modulemap_name_valid_p(ModName))) of
        true -> error(("FFI error: invalid modulemap module name: " ++ al_str(ModName)));
        false -> case (al_null(is_list(HdrFile)) orelse (al_len(HdrFile) =:= 0)) of
            true -> error("FFI error: modulemap header path must be a non-empty string");
            false -> case (not al_truthy(xa_ffi_modulemap_path_safe_p(HdrFile, 0, al_len(HdrFile)))) of
                true -> error("FFI error: modulemap header path cannot contain quotes, backslashes, or control bytes");
                false -> ("module " ++ (ModName ++ (" {\n  header \"" ++ (HdrFile ++ "\"\n  export *\n}\n"))))
            end
        end
    end.

%% Collect static `ffi-callback` descriptors `(list cb-label alien-fn-name ((name ty) ...) ret-ty)` recorded in `cmod`.
xa_ffi_collect_callbacks(Cmod) ->
    xa_ffi_cb_descs_frozen(al_car(xa_ffi_collect_callbacks_full(Cmod)), nil).

%% Map a whitelisted read-only string runtime builtin to its `no-tc` borrowed-descriptor-aware helper, or nil.
xa_ffi_cstr_rt_map(Nm) ->
    case (Nm =:= "rt_b_string_find") of
        true -> "rt_lib_cstr_find";
        false -> case (Nm =:= "rt_b_bytes_find_byte") of
            true -> "rt_lib_cstr_find_byte";
            false -> case (Nm =:= "rt_b_bytes_find_byte_in") of
                true -> "rt_lib_cstr_find_byte_in";
                false -> case (Nm =:= "rt_b_string_eq_at") of
                    true -> "rt_lib_cstr_eq_at";
                    false -> case (Nm =:= "rt_b_bytes_skip_ws") of
                        true -> "rt_lib_cstr_skip_ws";
                        false -> case (Nm =:= "rt_b_bytes_find_json_special") of
                            true -> "rt_lib_cstr_find_json_special";
                            false -> case (Nm =:= "rt_b_bytes_find_html_special") of
                                true -> "rt_lib_cstr_find_html_special";
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Report whether a whitelisted `rt_b_*` string builtin always returns a tagged fixnum (not a boolean).
xa_ffi_cstr_rt_fix_p(Nm) ->
    xa_be_x64_leaf_in_p(
        Nm,
        [
            "rt_b_string_find",
            "rt_b_bytes_find_byte",
            "rt_b_bytes_find_byte_in",
            "rt_b_bytes_skip_ws",
            "rt_b_bytes_find_json_special",
            "rt_b_bytes_find_html_special"
        ]
    ).

%% Report whether runtime routine `nm` is a cold trap or arithmetic overflow fallback safe to convert into leaf bailout.
xa_ffi_cstr_rt_bail_p(Nm) ->
    case is_list(Nm) of
        true ->
            case case (al_len(Nm) >= 7) of true -> string_eq_at(Nm, 0, "rt_err_"); false -> nil end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (al_len(Nm) >= 11) of true -> string_eq_at(Nm, 0, "rt_w1d_err_"); false -> nil end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xa_be_x64_leaf_in_p(
                                Nm,
                                [
                                    "rt_prim_oob",
                                    "rt_prim_oob_val",
                                    "rt_div_zero",
                                    "rt_b_error",
                                    "rt_sb_stack_err",
                                    "rt_b_char_code_at",
                                    "rt_b_string_length",
                                    "rt_add2",
                                    "rt_sub2",
                                    "rt_mul2",
                                    "rt_div2",
                                    "rt_mod2",
                                    "rt_b_lt",
                                    "rt_b_le",
                                    "rt_b_gt",
                                    "rt_b_ge",
                                    "rt_b_num_eq"
                                ]
                            )
                    end
            end;
        false -> nil
    end.

%% Report whether an AIR-L fact list carries `(kind string)`.
% local
xa_ffi_cstr_facts_str_p(Facts) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_str(al_car(al_car(Facts))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Facts))) andalso
            (al_str(al_nth(1, al_car(Facts))) =:= "string")) of
            true -> true;
            false -> xa_ffi_cstr_facts_str_p(al_cdr(Facts))
        end
    end.

%% Extract SSA variable name from operand `o`, or nil.
% local
xa_ffi_cstr_op_var(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= var)) of
        true -> al_nth(1, O);
        false -> nil
    end.

%% Extract integer immediate value from operand `o`, or nil.
% local
xa_ffi_cstr_op_immi(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso is_number(al_nth(1, O))) of
        true -> al_nth(1, O);
        false -> nil
    end.

%% Extract symbol string from an `imm-sym` operand, or nil.
% local
xa_ffi_cstr_op_sym(O) ->
    case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-sym')) of
        true -> al_str(al_nth(1, O));
        false -> nil
    end.

%% Report whether an AIR-L opcode is an allowed pure scalar instruction for `c-str` leaf closures.
% local
xa_ffi_cstr_air_op_ok_p(Op) ->
    case xa_be_x64_leaf_air_op_ok_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_leaf_in_p(Op, ["l.add.ovf", "l.sub.ovf", "l.mul.ovf"])
    end.

%% Classify a string `l.load` / `l.loadx` instruction: returns `(cons kind base-op)` or nil if disallowed.
% local
xa_ffi_cstr_load_check(Op, Args) ->
    HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')),
    Mty = case al_truthy(HasTy) of
        true -> al_str(xa_air_v_op_arg1(al_car(Args)));
        false -> ""
    end,
    Rem = case al_truthy(HasTy) of
        true -> al_cdr(Args);
        false -> Args
    end,
    Nrem = xa_list_len(Rem),
    case (((Op =:= "l.load") orelse (Op =:= "l.load.zext")) andalso (Nrem =:= 2)) of
        true -> B = al_nth(0, Rem),
        D = xa_ffi_cstr_op_immi(al_nth(1, Rem)),
        case ((Op =:= "l.load") andalso
            (Mty =:= "i64") andalso
            (D =:= 6) andalso
            (not al_null(xa_ffi_cstr_op_var(B)))) of
            true -> al_cons(len, B);
            false -> case ((Mty =:= "i8") andalso
                is_number(D) andalso
                (D >= 14) andalso
                (not al_null(xa_ffi_cstr_op_var(B)))) of
                true -> al_cons(byte, B);
                false -> nil
            end
        end;
        false -> case (((Op =:= "l.loadx") orelse (Op =:= "l.loadx.zext")) andalso (Nrem =:= 4)) of
            true -> B_1 = al_nth(0, Rem),
            Sc = xa_ffi_cstr_op_immi(al_nth(2, Rem)),
            D_1 = xa_ffi_cstr_op_immi(al_nth(3, Rem)),
            case ((Mty =:= "i8") andalso
                (Sc =:= 1) andalso
                is_number(D_1) andalso
                (D_1 >= 14) andalso
                (not al_null(xa_ffi_cstr_op_var(B_1)))) of
                true -> al_cons(bytex, B_1);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Record fixnum, string, and borrowed-propagation rules for one pure instruction onto `st`.
%% `st` is `(defs fix-rules str-rules bs-rules lit-p load-bases ucalls has-bail)`.
% local
xa_ffi_cstr_add_inst_rules(Op, Args, Facts, D0, FnLblMap, Idx, St) ->
    Defs = al_nth(0, St),
    Fr = al_nth(1, St),
    Sr = al_nth(2, St),
    Br = al_nth(3, St),
    Lit = al_nth(4, St),
    Lbs = al_nth(5, St),
    Ucs = al_nth(6, St),
    Hb = al_nth(7, St),
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    case (Op =:= "h.const") of
        true -> case ((is_list(A0) andalso A0 =/= []) andalso
            ((al_car(A0) =:= 'imm-i') orelse (al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t'))) of
            true -> [Defs, xa_be_x64_leaf_inst_rule(Op, Args, D0, Fr), Sr, Br, Lit, Lbs, Ucs, Hb];
            false -> case ((is_list(A0) andalso A0 =/= []) andalso
                (al_car(A0) =:= 'imm-data') andalso
                al_truthy(xa_ffi_cstr_facts_str_p(Facts)) andalso
                (not (D0 =:= nil orelse D0 =:= []))) of
                true -> [Defs, Fr, al_cons([D0], Sr), Br, true, Lbs, Ucs, Hb];
                false -> fail
            end
        end;
        false -> case al_truthy(xa_ffi_cstr_air_op_ok_p(Op)) of
            true -> Fr1 = xa_be_x64_leaf_inst_rule(Op, Args, D0, Fr),
            Sr1 = case (D0 =:= nil orelse D0 =:= []) of
                true -> Sr;
                false -> case ((Op =:= "h.refine") andalso (is_list(A0) andalso A0 =/= [])) of
                    true -> al_cons([D0 | [A0]], Sr);
                    false -> case ((Op =:= "l.select") andalso (xa_list_len(Args) =:= 3)) of
                        true -> al_cons(al_cons(D0, al_cdr(Args)), Sr);
                        false -> Sr
                    end
                end
            end,
            Br1 = case (D0 =:= nil orelse D0 =:= []) of
                true -> Br;
                false -> case ((Op =:= "h.refine") andalso (is_list(A0) andalso A0 =/= [])) of
                    true -> al_cons([D0 | [A0]], Br);
                    false -> case ((Op =:= "l.select") andalso (xa_list_len(Args) =:= 3)) of
                        true -> al_cons(al_cons(D0, al_cdr(Args)), Br);
                        false -> Br
                    end
                end
            end,
            [Defs, Fr1, Sr1, Br1, Lit, Lbs, Ucs, Hb];
            false -> case ((Op =:= "l.load") orelse
                (Op =:= "l.load.zext") orelse
                (Op =:= "l.loadx") orelse
                (Op =:= "l.loadx.zext")) of
                true -> Lc = xa_ffi_cstr_load_check(Op, Args),
                case (Lc =:= nil orelse Lc =:= []) of
                    true -> fail;
                    false -> [Defs, Fr, Sr, Br, Lit, al_cons(al_cdr(Lc), Lbs), Ucs, Hb]
                end;
                false -> case (Op =:= "call.rt") of
                    true -> Rt = xa_ffi_cstr_op_sym(A0),
                    case (Rt =:= nil orelse Rt =:= []) of
                        true -> fail;
                        false -> case (not al_null(xa_ffi_cstr_rt_map(Rt))) of
                            true -> Fr1_1 = case ((not (D0 =:= nil orelse D0 =:= [])) andalso al_truthy(xa_ffi_cstr_rt_fix_p(Rt))) of
                                true -> al_cons([D0], Fr);
                                false -> Fr
                            end,
                            [Defs, Fr1_1, Sr, Br, Lit, Lbs, Ucs, Hb];
                            false -> case al_truthy(xa_ffi_cstr_rt_bail_p(Rt)) of
                                true -> [Defs, Fr, Sr, Br, Lit, Lbs, Ucs, true];
                                false -> fail
                            end
                        end
                    end;
                    false -> case (Op =:= "call") of
                        true -> Cnm = xa_ffi_cstr_op_sym(A0),
                        Clbl = case (Cnm =:= nil orelse Cnm =:= []) of
                            true -> nil;
                            false -> xa_obj_resolve_fn_lbl(Cnm, FnLblMap)
                        end,
                        Hit = case (Clbl =:= nil orelse Clbl =:= []) of
                            true -> nil;
                            false -> maps:get(Clbl, Idx, nil)
                        end,
                        Cargs = case (is_list(Args) andalso Args =/= []) of
                            true -> al_cdr(Args);
                            false -> nil
                        end,
                        case ((Hit =:= nil orelse Hit =:= []) orelse
                            (not (xa_list_len(Cargs) =:= xa_list_len(xa_air_fn_params(al_car(Hit)))))) of
                            true -> fail;
                            false ->
                                Fr1_2 = case (D0 =:= nil orelse D0 =:= []) of
                                    true -> Fr;
                                    false -> al_cons([D0 | [['fn-ret', Clbl]]], Fr)
                                end,
                                [Defs, Fr1_2, Sr, Br, Lit, Lbs, al_cons([Clbl, Cargs, D0, nil], Ucs), Hb]
                        end;
                        false -> fail
                    end
                end
            end
        end
    end.

%% Scan instructions `i..n-1` of one AIR-L block, returning updated block state or `'fail`.
% local
xa_ffi_cstr_scan_insts(Insts, I, N, FnLblMap, Idx, St) ->
    case (I >= N) of
        true -> St;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            Facts = xa_air_inst_facts(Ins),
            Ndefs = xa_be_x64_leaf_add_defs(Dsts, al_nth(0, St)),
            case (Ndefs =:= fail) of
                true -> fail;
                false ->
                    D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                        true -> xa_air_v_dst_name(al_car(Dsts));
                        false -> nil
                    end,
                    St1 = [
                        Ndefs,
                        al_nth(1, St),
                        al_nth(2, St),
                        al_nth(3, St),
                        al_nth(4, St),
                        al_nth(5, St),
                        al_nth(6, St),
                        al_nth(7, St)
                    ],
                    St2 = xa_ffi_cstr_add_inst_rules(Op, Args, Facts, D0, FnLblMap, Idx, St1),
                    case (St2 =:= fail) of
                        true -> fail;
                        false -> xa_ffi_cstr_scan_insts(Insts, al_wrap((I + 1)), N, FnLblMap, Idx, St2)
                    end
            end
    end.

%% Scan all blocks of an AIR-L function into a summary record, omitting outgoing edges from unconditional bailout blocks.
%% `acc` is `(defs fr sr br lit lbs ucalls edges rets bpm pns bail-blks)`.
% local
xa_ffi_cstr_scan_blks(Blks, B, Nb, Entry, FnLblMap, Idx, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bname = xa_air_blk_name(Blk),
            Bpm0 = al_nth(9, Acc),
            Dup = ((B > 0) andalso (maps:is_key(Bname, Bpm0) orelse (Bname =:= Entry))),
            Bps = case (B =:= 0) of
                true -> nil;
                false -> xa_air_blk_params(Blk)
            end,
            Bnames = xa_be_x64_leaf_names(Bps, nil),
            Defs1 = xa_be_x64_leaf_add_defs(Bps, al_nth(0, Acc)),
            Insts = xa_air_blk_insts(Blk),
            Bst = case (al_truthy(Dup) orelse (Defs1 =:= fail)) of
                true -> fail;
                false ->
                    xa_ffi_cstr_scan_insts(
                        Insts,
                        0,
                        xa_air_v_ninsts(Insts),
                        FnLblMap,
                        Idx,
                        [Defs1, al_nth(1, Acc), al_nth(2, Acc), al_nth(3, Acc), al_nth(4, Acc), nil, nil, nil]
                    )
            end,
            Tm = xa_air_blk_term(Blk),
            Top = xa_air_term_op(Tm),
            Targs = xa_air_term_args(Tm),
            case (Bst =:= fail) of
                true -> fail;
                false ->
                    Hb = al_nth(7, Bst),
                    IsTrap = ((Top =:= "trap") orelse (Top =:= "unreachable")),
                    IsBail = case Hb of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsTrap end,
                    Bpm = case (B =:= 0) of
                        true -> Bpm0;
                        false -> al_put(Bpm0, Bname, Bnames)
                    end,
                    Pns = xa_rev_prepend(Bnames, al_nth(10, Acc)),
                    Lbs = case al_truthy(IsBail) of
                        true -> al_nth(5, Acc);
                        false -> xa_rev_prepend(al_nth(5, Bst), al_nth(5, Acc))
                    end,
                    Ucs = xa_rev_prepend(al_nth(6, Bst), al_nth(6, Acc)),
                    Bblks = case al_truthy(IsBail) of
                        true -> al_put(al_nth(11, Acc), Bname, true);
                        false -> al_nth(11, Acc)
                    end,
                    Edges = al_nth(7, Acc),
                    Rets = al_nth(8, Acc),
                    case ((B =:= 0) andalso al_truthy(IsBail)) of
                        true -> fail;
                        false -> case al_truthy(IsBail) of
                            true -> xa_ffi_cstr_scan_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Entry,
                                FnLblMap,
                                Idx,
                                [
                                    al_nth(0, Bst),
                                    al_nth(1, Bst),
                                    al_nth(2, Bst),
                                    al_nth(3, Bst),
                                    al_nth(4, Bst),
                                    Lbs,
                                    Ucs,
                                    Edges,
                                    Rets,
                                    Bpm,
                                    Pns,
                                    Bblks
                                ]
                            );
                            false -> case ((Top =:= "ret") andalso (xa_list_len(Targs) =:= 1)) of
                                true -> xa_ffi_cstr_scan_blks(
                                    Blks,
                                    al_wrap((B + 1)),
                                    Nb,
                                    Entry,
                                    FnLblMap,
                                    Idx,
                                    [
                                        al_nth(0, Bst),
                                        al_nth(1, Bst),
                                        al_nth(2, Bst),
                                        al_nth(3, Bst),
                                        al_nth(4, Bst),
                                        Lbs,
                                        Ucs,
                                        Edges,
                                        al_cons(al_car(Targs), Rets),
                                        Bpm,
                                        Pns,
                                        Bblks
                                    ]
                                );
                                false -> case ((Top =:= "jump") andalso
                                    (xa_list_len(Targs) =:= 1) andalso
                                    al_truthy(xa_be_x64_leaf_bref_p(al_car(Targs))) andalso
                                    (not (al_nth(1, al_car(Targs)) =:= Entry))) of
                                    true -> xa_ffi_cstr_scan_blks(
                                        Blks,
                                        al_wrap((B + 1)),
                                        Nb,
                                        Entry,
                                        FnLblMap,
                                        Idx,
                                        [
                                            al_nth(0, Bst),
                                            al_nth(1, Bst),
                                            al_nth(2, Bst),
                                            al_nth(3, Bst),
                                            al_nth(4, Bst),
                                            Lbs,
                                            Ucs,
                                            al_cons(al_cons(al_nth(1, al_car(Targs)), al_nth(2, al_car(Targs))), Edges),
                                            Rets,
                                            Bpm,
                                            Pns,
                                            Bblks
                                        ]
                                    );
                                    false -> case ((Top =:= "br") andalso
                                        (xa_list_len(Targs) =:= 3) andalso
                                        al_truthy(xa_be_x64_leaf_bref_p(al_nth(1, Targs))) andalso
                                        al_truthy(xa_be_x64_leaf_bref_p(al_nth(2, Targs))) andalso
                                        (not (al_nth(1, al_nth(1, Targs)) =:= Entry)) andalso
                                        (not (al_nth(1, al_nth(2, Targs)) =:= Entry))) of
                                        true -> xa_ffi_cstr_scan_blks(
                                            Blks,
                                            al_wrap((B + 1)),
                                            Nb,
                                            Entry,
                                            FnLblMap,
                                            Idx,
                                            [
                                                al_nth(0, Bst),
                                                al_nth(1, Bst),
                                                al_nth(2, Bst),
                                                al_nth(3, Bst),
                                                al_nth(4, Bst),
                                                Lbs,
                                                Ucs,
                                                [al_cons(al_nth(1, al_nth(1, Targs)), al_nth(2, al_nth(1, Targs))) | al_cons(al_cons(al_nth(1, al_nth(2, Targs)), al_nth(2, al_nth(2, Targs))), Edges)],
                                                Rets,
                                                Bpm,
                                                Pns,
                                                Bblks
                                            ]
                                        );
                                        false -> case ((Top =:= "tailcall.rt") andalso (is_list(Targs) andalso Targs =/= [])) of
                                            true -> Rt = xa_ffi_cstr_op_sym(al_car(Targs)),
                                            case (Rt =:= nil orelse Rt =:= []) of
                                                true -> fail;
                                                false -> case (not al_null(xa_ffi_cstr_rt_map(Rt))) of
                                                    true -> Rets1 = case al_truthy(xa_ffi_cstr_rt_fix_p(Rt)) of
                                                        true -> Rets;
                                                        false -> al_cons(['non-fix'], Rets)
                                                    end,
                                                    xa_ffi_cstr_scan_blks(
                                                        Blks,
                                                        al_wrap((B + 1)),
                                                        Nb,
                                                        Entry,
                                                        FnLblMap,
                                                        Idx,
                                                        [
                                                            al_nth(0, Bst),
                                                            al_nth(1, Bst),
                                                            al_nth(2, Bst),
                                                            al_nth(3, Bst),
                                                            al_nth(4, Bst),
                                                            Lbs,
                                                            Ucs,
                                                            Edges,
                                                            Rets1,
                                                            Bpm,
                                                            Pns,
                                                            Bblks
                                                        ]
                                                    );
                                                    false -> case al_truthy(xa_ffi_cstr_rt_bail_p(Rt)) of
                                                        true -> case (B =:= 0) of
                                                            true -> fail;
                                                            false ->
                                                                xa_ffi_cstr_scan_blks(
                                                                    Blks,
                                                                    al_wrap((B + 1)),
                                                                    Nb,
                                                                    Entry,
                                                                    FnLblMap,
                                                                    Idx,
                                                                    [
                                                                        al_nth(0, Bst),
                                                                        al_nth(1, Bst),
                                                                        al_nth(2, Bst),
                                                                        al_nth(3, Bst),
                                                                        al_nth(4, Bst),
                                                                        al_nth(5, Acc),
                                                                        Ucs,
                                                                        Edges,
                                                                        Rets,
                                                                        Bpm,
                                                                        Pns,
                                                                        al_put(al_nth(11, Acc), Bname, true)
                                                                    ]
                                                                )
                                                        end;
                                                        false -> fail
                                                    end
                                                end
                                            end;
                                            false -> case ((Top =:= "tailcall") andalso (is_list(Targs) andalso Targs =/= [])) of
                                                true -> Cnm = xa_ffi_cstr_op_sym(al_car(Targs)),
                                                Clbl = case (Cnm =:= nil orelse Cnm =:= []) of
                                                    true -> nil;
                                                    false -> xa_obj_resolve_fn_lbl(Cnm, FnLblMap)
                                                end,
                                                Hit = case (Clbl =:= nil orelse Clbl =:= []) of
                                                    true -> nil;
                                                    false -> maps:get(Clbl, Idx, nil)
                                                end,
                                                Cargs = al_cdr(Targs),
                                                case ((Hit =:= nil orelse Hit =:= []) orelse
                                                    (not (xa_list_len(Cargs) =:= xa_list_len(xa_air_fn_params(al_car(Hit)))))) of
                                                    true -> fail;
                                                    false ->
                                                        xa_ffi_cstr_scan_blks(
                                                            Blks,
                                                            al_wrap((B + 1)),
                                                            Nb,
                                                            Entry,
                                                            FnLblMap,
                                                            Idx,
                                                            [
                                                                al_nth(0, Bst),
                                                                al_nth(1, Bst),
                                                                al_nth(2, Bst),
                                                                al_nth(3, Bst),
                                                                al_nth(4, Bst),
                                                                Lbs,
                                                                al_cons([Clbl, Cargs, nil, true], Ucs),
                                                                Edges,
                                                                al_cons(['fn-ret', Clbl], Rets),
                                                                Bpm,
                                                                Pns,
                                                                Bblks
                                                            ]
                                                        )
                                                end;
                                                false -> fail
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Seed parameter rules for boolean mask `mask` (`t` adds `(param-name)` to `rules`).
% local
xa_ffi_cstr_mask_rules(Fps, Mask, Rules) ->
    case ((Fps =:= nil orelse Fps =:= []) orelse (Mask =:= nil orelse Mask =:= [])) of
        true -> Rules;
        false ->
            xa_ffi_cstr_mask_rules(
                al_cdr(Fps),
                al_cdr(Mask),
                case al_truthy(al_car(Mask)) of
                    true -> al_cons([xa_air_v_param_name(al_car(Fps))], Rules);
                    false -> Rules
                end
            )
    end.

%% Report whether any operand in `os` is a variable marked in map `m`.
% local
xa_ffi_cstr_any_in_p(Os, M) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            V = xa_ffi_cstr_op_var(al_car(Os)),
            case (not (V =:= nil orelse V =:= [])) of true -> maps:get(V, M, nil); false -> nil end
        end) of
            true -> true;
            false -> xa_ffi_cstr_any_in_p(al_cdr(Os), M)
        end
    end.

%% One least-fixpoint sweep for borrowed-string membership `bsm` (union across all incoming sources).
% local
xa_ffi_cstr_bs_sweep(Rules, Bsm, Changed) ->
    case (Rules =:= nil orelse Rules =:= []) of
        true -> al_cons(Bsm, Changed);
        false ->
            R = al_car(Rules),
            case ((not al_truthy(maps:get(al_car(R), Bsm, nil))) andalso
                (al_null(al_cdr(R)) orelse al_truthy(xa_ffi_cstr_any_in_p(al_cdr(R), Bsm)))) of
                true -> xa_ffi_cstr_bs_sweep(al_cdr(Rules), al_put(Bsm, al_car(R), true), true);
                false -> xa_ffi_cstr_bs_sweep(al_cdr(Rules), Bsm, Changed)
            end
    end.

%% Compute least fixpoint of `bsm` (every SSA name that may hold a borrowed `c-str` descriptor), or `'fail`.
% local
xa_ffi_cstr_bs_fix(Rules, Bsm, Fuel) ->
    R = xa_ffi_cstr_bs_sweep(Rules, Bsm, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> xa_ffi_cstr_bs_fix(Rules, al_car(R), al_wrap((Fuel - 1)))
        end
    end.

%% Check whether `(op a b)` is `(op v imm)` or `(op imm v)` with `v` in `m` and immediate equal to `k`.
% local
xa_ffi_cstr_bin_imm_p(Args, M, K) ->
    case (not (xa_list_len(Args) =:= 2)) of
        true -> nil;
        false ->
            V0 = xa_ffi_cstr_op_var(al_nth(0, Args)),
            V1 = xa_ffi_cstr_op_var(al_nth(1, Args)),
            I0 = xa_ffi_cstr_op_immi(al_nth(0, Args)),
            I1 = xa_ffi_cstr_op_immi(al_nth(1, Args)),
            case case (not (V0 =:= nil orelse V0 =:= [])) of
                true ->
                    case al_truthy(maps:get(V0, M, nil)) of true -> (I1 =:= K); false -> nil end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (not (V1 =:= nil orelse V1 =:= [])) of
                        true ->
                            case al_truthy(maps:get(V1, M, nil)) of true -> (I0 =:= K); false -> nil end;
                        false -> nil
                    end
            end
    end.

%% Collect `bs-bits` (`l.val.bits` of borrowed `c-str`) and `bs-sub` (`(l.sub bits 2)`) sets across non-bailout blocks.
% local
xa_ffi_cstr_collect_bs_bits(Insts, I, N, Bsm, Bb, Bs) ->
    case (I >= N) of
        true -> al_cons(Bb, Bs);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case ((Op =:= "l.val.bits") andalso
                (not (D0 =:= nil orelse D0 =:= [])) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_truthy(begin
                    V = xa_ffi_cstr_op_var(al_car(Args)),
                    case (not (V =:= nil orelse V =:= [])) of true -> maps:get(V, Bsm, nil); false -> nil end
                end)) of
                true -> xa_ffi_cstr_collect_bs_bits(Insts, al_wrap((I + 1)), N, Bsm, al_put(Bb, D0, true), Bs);
                false -> case ((Op =:= "l.sub") andalso
                    (not (D0 =:= nil orelse D0 =:= [])) andalso
                    (xa_list_len(Args) =:= 2) andalso
                    al_truthy(begin
                        V_1 = xa_ffi_cstr_op_var(al_nth(0, Args)),
                        case (not (V_1 =:= nil orelse V_1 =:= [])) of true -> maps:get(V_1, Bb, nil); false -> nil end
                    end) andalso
                    (xa_ffi_cstr_op_immi(al_nth(1, Args)) =:= 2)) of
                    true -> xa_ffi_cstr_collect_bs_bits(Insts, al_wrap((I + 1)), N, Bsm, Bb, al_put(Bs, D0, true));
                    false -> xa_ffi_cstr_collect_bs_bits(Insts, al_wrap((I + 1)), N, Bsm, Bb, Bs)
                end
            end
    end.

%% Verify every instruction in a non-bailout block uses `bsm`, `bb`, and `bs` only in non-escaping, pointer-oblivious ops.
% local
xa_ffi_cstr_check_inst_uses(Insts, I, N, Bsm, Bb, Bs) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            Args = xa_air_inst_args(Ins),
            UsesBsm = xa_ffi_cstr_any_in_p(Args, Bsm),
            UsesBb = xa_ffi_cstr_any_in_p(Args, Bb),
            UsesBs = xa_ffi_cstr_any_in_p(Args, Bs),
            case (al_truthy(UsesBsm) andalso
                (not ((Op =:= "h.refine") orelse
                    (Op =:= "l.val.bits") orelse
                    (Op =:= "l.select") orelse
                    (Op =:= "l.load") orelse
                    (Op =:= "l.load.zext") orelse
                    (Op =:= "l.loadx") orelse
                    (Op =:= "l.loadx.zext") orelse
                    (Op =:= "call.rt") orelse
                    (Op =:= "call")))) of
                true -> nil;
                false -> case (al_truthy(UsesBsm) andalso
                    (Op =:= "l.select") andalso
                    al_truthy(begin
                        Cv = xa_ffi_cstr_op_var(al_car(Args)),
                        case (not (Cv =:= nil orelse Cv =:= [])) of true -> maps:get(Cv, Bsm, nil); false -> nil end
                    end)) of
                    true -> nil;
                    false -> case (al_truthy(UsesBsm) andalso
                        ((Op =:= "l.loadx") orelse (Op =:= "l.loadx.zext")) andalso
                        al_truthy(begin
                            Rem = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(al_car(Args)) =:= 'imm-type')) of
                                true -> al_cdr(Args);
                                false -> Args
                            end,
                            Iv = xa_ffi_cstr_op_var(al_nth(1, Rem)),
                            case (not (Iv =:= nil orelse Iv =:= [])) of true -> maps:get(Iv, Bsm, nil); false -> nil end
                        end)) of
                        true -> nil;
                        false -> case (al_truthy(UsesBb) andalso
                            (not (((Op =:= "l.and") andalso al_truthy(xa_ffi_cstr_bin_imm_p(Args, Bb, 7))) orelse
                                (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso al_truthy(xa_ffi_cstr_bin_imm_p(Args, Bb, 7))) orelse
                                ((Op =:= "l.sub") andalso
                                    (xa_list_len(Args) =:= 2) andalso
                                    al_truthy(begin
                                        V0 = xa_ffi_cstr_op_var(al_nth(0, Args)),
                                        case (not (V0 =:= nil orelse V0 =:= [])) of true -> maps:get(V0, Bb, nil); false -> nil end
                                    end) andalso
                                    (xa_ffi_cstr_op_immi(al_nth(1, Args)) =:= 2))))) of
                            true -> nil;
                            false -> case (al_truthy(UsesBs) andalso
                                (not ((Op =:= "l.and") andalso al_truthy(xa_ffi_cstr_bin_imm_p(Args, Bs, 7))))) of
                                true -> nil;
                                false -> xa_ffi_cstr_check_inst_uses(Insts, al_wrap((I + 1)), N, Bsm, Bb, Bs)
                            end
                        end
                    end
                end
            end
    end.

%% Verify non-escape and pointer-identity obliviousness across all non-bailout blocks of `blks`.
% local
xa_ffi_cstr_check_blks_uses(Blks, B, Nb, Bblks, Bsm, Bb, Bs) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bname = xa_air_blk_name(Blk),
            Insts = xa_air_blk_insts(Blk),
            Ni = xa_air_v_ninsts(Insts),
            Tm = xa_air_blk_term(Blk),
            Top = xa_air_term_op(Tm),
            Targs = xa_air_term_args(Tm),
            case al_truthy(maps:get(Bname, Bblks, nil)) of
                true -> xa_ffi_cstr_check_blks_uses(Blks, al_wrap((B + 1)), Nb, Bblks, Bsm, Bb, Bs);
                false -> case (not al_truthy(xa_ffi_cstr_check_inst_uses(Insts, 0, Ni, Bsm, Bb, Bs))) of
                    true -> nil;
                    false -> case ((Top =:= "ret") andalso
                        (al_truthy(xa_ffi_cstr_any_in_p(Targs, Bsm)) orelse
                            al_truthy(xa_ffi_cstr_any_in_p(Targs, Bb)) orelse
                            al_truthy(xa_ffi_cstr_any_in_p(Targs, Bs)))) of
                        true -> nil;
                        false -> case ((Top =:= "br") andalso
                            al_truthy(begin
                                Cv = xa_ffi_cstr_op_var(al_car(Targs)),
                                case (not (Cv =:= nil orelse Cv =:= [])) of
                                    true ->
                                        case maps:get(Cv, Bsm, nil) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case maps:get(Cv, Bb, nil) of
                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                    _ ->
                                                        maps:get(Cv, Bs, nil)
                                                end
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> nil;
                            false -> case (((Top =:= "jump") orelse (Top =:= "br")) andalso
                                al_truthy(begin
                                    Ea = case (Top =:= "jump") of
                                        true -> al_nth(2, al_car(Targs));
                                        false -> xa_append_fast(al_nth(2, al_nth(1, Targs)), al_nth(2, al_nth(2, Targs)))
                                    end,
                                    case xa_ffi_cstr_any_in_p(Ea, Bb) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            xa_ffi_cstr_any_in_p(Ea, Bs)
                                    end
                                end)) of
                                true -> nil;
                                false -> case (((Top =:= "tailcall") orelse (Top =:= "tailcall.rt")) andalso
                                    (al_truthy(xa_ffi_cstr_any_in_p(al_cdr(Targs), Bb)) orelse
                                        al_truthy(xa_ffi_cstr_any_in_p(al_cdr(Targs), Bs)))) of
                                    true -> nil;
                                    false -> xa_ffi_cstr_check_blks_uses(Blks, al_wrap((B + 1)), Nb, Bblks, Bsm, Bb, Bs)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Collect `bs-bits` and `bs-sub` maps over all non-bailout blocks in two passes (ensuring `bb` is complete before `bs`).
% local
xa_ffi_cstr_blks_bs_bits(Blks, B, Nb, Bblks, Bsm, Bb, Bs) ->
    case (B >= Nb) of
        true -> al_cons(Bb, Bs);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R = case al_truthy(maps:get(xa_air_blk_name(Blk), Bblks, nil)) of
                true -> al_cons(Bb, Bs);
                false -> xa_ffi_cstr_collect_bs_bits(Insts, 0, xa_air_v_ninsts(Insts), Bsm, Bb, Bs)
            end,
            xa_ffi_cstr_blks_bs_bits(Blks, al_wrap((B + 1)), Nb, Bblks, Bsm, al_car(R), al_cdr(R))
    end.

%% Build a boolean parameter mask indicating which call arguments are marked in map `m`.
% local
xa_ffi_cstr_args_mask(Args, M, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            V = xa_ffi_cstr_op_var(al_car(Args)),
            xa_ffi_cstr_args_mask(
                al_cdr(Args),
                M,
                al_cons(((not (V =:= nil orelse V =:= [])) andalso (not al_null(maps:get(V, M, nil)))), Acc)
            )
    end.

%% Build initial `(list bs-mask str-mask fix-mask)` for root export `params`.
% local
xa_ffi_cstr_root_masks(Params, Bacc, Facc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            Bm = lists:reverse(Bacc),
            [Bm, Bm, lists:reverse(Facc)];
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            xa_ffi_cstr_root_masks(
                al_cdr(Params),
                al_cons((Fty =:= "c-str"), Bacc),
                al_cons(xa_be_x64_leaf_int_fty_p(Fty), Facc)
            )
    end.

%% Merge two boolean masks componentwise: logical OR when `or-p` is true, logical AND otherwise.
% local
xa_ffi_cstr_merge_mask(A, B, OrP, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_ffi_cstr_merge_mask(
                al_cdr(A),
                al_cdr(B),
                OrP,
                al_cons(case al_truthy(OrP) of
                    true -> case al_car(A) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_car(B) end;
                    false -> case al_truthy(al_car(A)) of true -> al_car(B); false -> nil end
                end, Acc)
            )
    end.

%% Verify one AIR-L function under `(bs-mask str-mask fix-mask)`, returning `(fr rets has-lit ucalls bsm sm fm-loc)` or `'fail`.
% local
xa_ffi_cstr_verify_one(Fn, BsMask, StrMask, FixMask, FnLblMap, Idx) ->
    Fps = xa_air_fn_params(Fn),
    Rets = xa_air_fn_rets(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    B0 = case (Nb > 0) of
        true -> xa_air_v_blk_at(Blks, 0);
        false -> nil
    end,
    Defs0 = xa_be_x64_leaf_add_defs(Fps, #{}),
    St = case ((B0 =:= nil orelse B0 =:= []) orelse
        (Defs0 =:= fail) orelse
        (not al_truthy(xa_be_x64_leaf_all_val_p(Fps))) orelse
        (not ((is_list(Rets) andalso Rets =/= []) andalso
            al_null(al_cdr(Rets)) andalso
            al_truthy(xa_air_v_type_is_p(al_car(Rets), "val")))) orelse
        (not (xa_list_len(Fps) =:= xa_list_len(BsMask))) orelse
        (not (xa_be_x64_leaf_names(xa_air_blk_params(B0), nil) =:= xa_be_x64_leaf_names(Fps, nil)))) of
        true -> fail;
        false ->
            xa_ffi_cstr_scan_blks(
                Blks,
                0,
                Nb,
                xa_air_blk_name(B0),
                FnLblMap,
                Idx,
                [
                    Defs0,
                    xa_ffi_cstr_mask_rules(Fps, FixMask, nil),
                    xa_ffi_cstr_mask_rules(Fps, StrMask, nil),
                    xa_ffi_cstr_mask_rules(Fps, BsMask, nil),
                    nil,
                    nil,
                    nil,
                    nil,
                    nil,
                    #{},
                    nil,
                    #{}
                ]
            )
    end,
    Srcs = case (St =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_edge_srcs(al_nth(7, St), al_nth(9, St), #{})
    end,
    Fr = case (Srcs =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_bparam_rules(al_nth(10, St), Srcs, al_nth(1, St))
    end,
    Sr = case (Srcs =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_bparam_rules(al_nth(10, St), Srcs, al_nth(2, St))
    end,
    Br = case (Srcs =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_bparam_rules(al_nth(10, St), Srcs, al_nth(3, St))
    end,
    Sm = case (Srcs =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_fm_fix(Sr, xa_be_x64_leaf_fm_init(Sr, #{}), al_wrap((xa_list_len(Sr) + 1)))
    end,
    Bsm = case (Sm =:= fail) of
        true -> fail;
        false -> xa_ffi_cstr_bs_fix(Br, #{}, al_wrap((xa_list_len(Br) + 2)))
    end,
    FmLocal = case (Bsm =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_fm_fix(Fr, xa_be_x64_leaf_fm_init(Fr, #{}), al_wrap((xa_list_len(Fr) + 1)))
    end,
    case ((Sm =:= fail) orelse
        (Bsm =:= fail) orelse
        (FmLocal =:= fail) orelse
        (not al_truthy(xa_be_x64_leaf_all_fix_p(al_nth(5, St), Sm)))) of
        true -> fail;
        false ->
            Bblks = al_nth(11, St),
            P1 = xa_ffi_cstr_blks_bs_bits(Blks, 0, Nb, Bblks, Bsm, #{}, #{}),
            P2 = xa_ffi_cstr_blks_bs_bits(Blks, 0, Nb, Bblks, Bsm, al_car(P1), al_cdr(P1)),
            case (not al_truthy(xa_ffi_cstr_check_blks_uses(Blks, 0, Nb, Bblks, Bsm, al_car(P2), al_cdr(P2)))) of
                true -> fail;
                false -> [Fr, al_nth(8, St), al_nth(4, St), al_nth(6, St), Bsm, Sm, FmLocal]
            end
    end.

%% Enqueue call-site targets from `ucalls` onto `wl`, merging `(bs-mask str-mask fix-mask)` when a callee is revisited.
% local
xa_ffi_cstr_enq_calls(Ucalls, Bsm, Sm, FmLoc, Masks, Wl, Order) ->
    case (Ucalls =:= nil orelse Ucalls =:= []) of
        true -> [Masks, Wl, Order];
        false ->
            Uc = al_car(Ucalls),
            Clbl = al_nth(0, Uc),
            Cargs = al_nth(1, Uc),
            Nbm = xa_ffi_cstr_args_mask(Cargs, Bsm, nil),
            Nsm = xa_ffi_cstr_args_mask(Cargs, Sm, nil),
            Nfm = xa_ffi_cstr_args_mask(Cargs, FmLoc, nil),
            Prev = maps:get(Clbl, Masks, nil),
            case (Prev =:= nil orelse Prev =:= []) of
                true -> xa_ffi_cstr_enq_calls(
                    al_cdr(Ucalls),
                    Bsm,
                    Sm,
                    FmLoc,
                    al_put(Masks, Clbl, [Nbm, Nsm, Nfm]),
                    al_cons(Clbl, Wl),
                    al_cons(Clbl, Order)
                );
                false -> Mbm = xa_ffi_cstr_merge_mask(al_nth(0, Prev), Nbm, true, nil),
                Msm = xa_ffi_cstr_merge_mask(al_nth(1, Prev), Nsm, nil, nil),
                Mfm = xa_ffi_cstr_merge_mask(al_nth(2, Prev), Nfm, nil, nil),
                case ((Mbm =:= al_nth(0, Prev)) andalso (Msm =:= al_nth(1, Prev)) andalso (Mfm =:= al_nth(2, Prev))) of
                    true -> xa_ffi_cstr_enq_calls(al_cdr(Ucalls), Bsm, Sm, FmLoc, Masks, Wl, Order);
                    false ->
                        xa_ffi_cstr_enq_calls(
                            al_cdr(Ucalls),
                            Bsm,
                            Sm,
                            FmLoc,
                            al_put(Masks, Clbl, [Mbm, Msm, Mfm]),
                            al_cons(Clbl, Wl),
                            Order
                        )
                end
            end
    end.

%% Check operand `o` under fixnum map `fm` and closure return-fixnum map `fn-fm`.
% local
xa_ffi_cstr_op_fix_p(O, Fm, FnFm) ->
    case al_truthy(xa_be_x64_leaf_fix_opnd_p(O, Fm)) of
        true -> true;
        false -> case ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'fn-ret')) of
            true -> (not al_null(maps:get(al_nth(1, O), FnFm, nil)));
            false -> nil
        end
    end.

%% Report whether every operand in `os` holds a tagged fixnum under `fm` and `fn-fm`.
% local
xa_ffi_cstr_all_op_fix_p(Os, Fm, FnFm) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case al_truthy(xa_ffi_cstr_op_fix_p(al_car(Os), Fm, FnFm)) of
            true -> xa_ffi_cstr_all_op_fix_p(al_cdr(Os), Fm, FnFm);
            false -> nil
        end
    end.

%% One sweep of `xa-ffi-cstr-fm-fix` with `fn-ret` dependencies.
% local
xa_ffi_cstr_fm_sweep(Rules, Fm, FnFm, Changed) ->
    case (Rules =:= nil orelse Rules =:= []) of
        true -> al_cons(Fm, Changed);
        false ->
            R = al_car(Rules),
            case (al_truthy(maps:get(al_car(R), Fm, nil)) andalso
                (not al_truthy(xa_ffi_cstr_all_op_fix_p(al_cdr(R), Fm, FnFm)))) of
                true -> xa_ffi_cstr_fm_sweep(al_cdr(Rules), al_put(Fm, al_car(R), nil), FnFm, true);
                false -> xa_ffi_cstr_fm_sweep(al_cdr(Rules), Fm, FnFm, Changed)
            end
    end.

%% Greatest fixpoint for one function's fixnum map given closure `fn-fm`.
% local
xa_ffi_cstr_fm_fix(Rules, Fm, FnFm, Fuel) ->
    R = xa_ffi_cstr_fm_sweep(Rules, Fm, FnFm, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Fuel =< 0) of
            true -> fail;
            false -> xa_ffi_cstr_fm_fix(Rules, al_car(R), FnFm, al_wrap((Fuel - 1)))
        end
    end.

%% One greatest-fixpoint sweep across all verified functions in `order` for closure return-fixnum proof.
% local
xa_ffi_cstr_fn_fix_sweep(Order, Summaries, FnFm, Changed) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> al_cons(FnFm, Changed);
        false ->
            Lbl = al_car(Order),
            case (not al_truthy(maps:get(Lbl, FnFm, nil))) of
                true -> xa_ffi_cstr_fn_fix_sweep(al_cdr(Order), Summaries, FnFm, Changed);
                false ->
                    Sum = maps:get(Lbl, Summaries, nil),
                    Fr = al_nth(0, Sum),
                    Rets = al_nth(1, Sum),
                    Fm = xa_ffi_cstr_fm_fix(Fr, xa_be_x64_leaf_fm_init(Fr, #{}), FnFm, al_wrap((xa_list_len(Fr) + 1))),
                    case ((not (Fm =:= fail)) andalso al_truthy(xa_ffi_cstr_all_op_fix_p(Rets, Fm, FnFm))) of
                        true -> xa_ffi_cstr_fn_fix_sweep(al_cdr(Order), Summaries, FnFm, Changed);
                        false -> xa_ffi_cstr_fn_fix_sweep(al_cdr(Order), Summaries, al_put(FnFm, Lbl, nil), true)
                    end
            end
    end.

%% Run closure return-fixnum greatest fixpoint over `order`.
% local
xa_ffi_cstr_fn_fix_all(Order, Summaries, FnFm, Fuel) ->
    R = xa_ffi_cstr_fn_fix_sweep(Order, Summaries, FnFm, nil),
    case (not al_truthy(al_cdr(R))) of
        true -> al_car(R);
        false -> case (Fuel =< 0) of
            true -> #{};
            false -> xa_ffi_cstr_fn_fix_all(Order, Summaries, al_car(R), al_wrap((Fuel - 1)))
        end
    end.

%% Seed `fn-fm` with `t` for every function label in `order`.
% local
xa_ffi_cstr_init_fn_fm(Order, M) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> M;
        false -> xa_ffi_cstr_init_fn_fm(al_cdr(Order), al_put(M, al_car(Order), true))
    end.

%% Collect direct callee labels from call-site list `ucalls`.
% local
xa_ffi_cstr_uc_lbls(Ucalls, Acc) ->
    case (Ucalls =:= nil orelse Ucalls =:= []) of
        true -> Acc;
        false -> xa_ffi_cstr_uc_lbls(al_cdr(Ucalls), al_cons(al_nth(0, al_car(Ucalls)), Acc))
    end.

%% Report whether `target` is reachable from `wl` along call graph `cg` (all tail and non-tail edges).
% local
xa_ffi_cstr_cg_reaches_p(Wl, Target, Cg, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false -> case (al_car(Wl) =:= Target) of
            true -> true;
            false -> case al_truthy(maps:get(al_car(Wl), Seen, nil)) of
                true -> xa_ffi_cstr_cg_reaches_p(al_cdr(Wl), Target, Cg, Seen);
                false -> xa_ffi_cstr_cg_reaches_p(
                    xa_ffi_cstr_uc_lbls(maps:get(al_car(Wl), Cg, nil), al_cdr(Wl)),
                    Target,
                    Cg,
                    al_put(Seen, al_car(Wl), true)
                )
            end
        end
    end.

%% Verify no non-tail call edge of `u` lies on a cycle in `cg` (bounds total stack depth to O(|order|)).
% local
xa_ffi_cstr_u_acyclic_p(U, Ucalls, Cg) ->
    case (Ucalls =:= nil orelse Ucalls =:= []) of
        true -> true;
        false -> case al_truthy(al_nth(3, al_car(Ucalls))) of
            true -> xa_ffi_cstr_u_acyclic_p(U, al_cdr(Ucalls), Cg);
            false -> case al_truthy(xa_ffi_cstr_cg_reaches_p([al_nth(0, al_car(Ucalls))], U, Cg, #{})) of
                true -> nil;
                false -> xa_ffi_cstr_u_acyclic_p(U, al_cdr(Ucalls), Cg)
            end
        end
    end.

%% Verify the closure call graph has no cycle containing any stack-growing non-tail call.
% local
xa_ffi_cstr_cg_acyclic_p(Order, Cg) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> true;
        false -> case al_truthy(xa_ffi_cstr_u_acyclic_p(al_car(Order), maps:get(al_car(Order), Cg, nil), Cg)) of
            true -> xa_ffi_cstr_cg_acyclic_p(al_cdr(Order), Cg);
            false -> nil
        end
    end.

%% Verify transitive closure of pure user functions from `flbl`; returns `(order summaries has-lit cg)` or nil.
% local
xa_ffi_cstr_verify_closure_wl(Wl, FnLblMap, Idx, Masks, Summaries, Order, HasLit, Cg, Fuel) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [lists:reverse(Order), Summaries, HasLit, Cg];
        false -> case ((Fuel =< 0) orelse (xa_list_len(Order) > 16)) of
            true -> nil;
            false -> Lbl = al_car(Wl),
            Hit = maps:get(Lbl, Idx, nil),
            Ms = maps:get(Lbl, Masks, nil),
            Res = case (Hit =:= nil orelse Hit =:= []) of
                true -> fail;
                false -> xa_ffi_cstr_verify_one(al_car(Hit), al_nth(0, Ms), al_nth(1, Ms), al_nth(2, Ms), FnLblMap, Idx)
            end,
            case (Res =:= fail) of
                true -> nil;
                false ->
                    Enq = xa_ffi_cstr_enq_calls(
                        al_nth(3, Res),
                        al_nth(4, Res),
                        al_nth(5, Res),
                        al_nth(6, Res),
                        Masks,
                        al_cdr(Wl),
                        Order
                    ),
                    Lit1 = case HasLit of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, Res) end,
                    xa_ffi_cstr_verify_closure_wl(
                        al_nth(1, Enq),
                        FnLblMap,
                        Idx,
                        al_nth(0, Enq),
                        al_put(Summaries, Lbl, [al_nth(0, Res), al_nth(1, Res)]),
                        al_nth(2, Enq),
                        Lit1,
                        al_put(Cg, Lbl, al_nth(3, Res)),
                        al_wrap((Fuel - 1))
                    )
            end
        end
    end.

%% Run full AIR-L closure verification for export root `(flbl, params, ret-ty)`; returns `(order has-lit root-called)` or nil.
xa_ffi_cstr_air_closure_ok(Flbl, Params, RetTy, FnLblMap, Idx) ->
    Rm = xa_ffi_cstr_root_masks(Params, nil, nil),
    R = xa_ffi_cstr_verify_closure_wl(
        [Flbl],
        FnLblMap,
        Idx,
        al_put(#{}, Flbl, Rm),
        #{},
        [Flbl],
        nil,
        #{},
        64
    ),
    case (R =:= nil orelse R =:= []) of
        true -> nil;
        false ->
            Order = al_nth(0, R),
            Sums = al_nth(1, R),
            HasLit = al_nth(2, R),
            Cg = al_nth(3, R),
            Rcalled = xa_ffi_cstr_cg_reaches_p(xa_ffi_cstr_uc_lbls(maps:get(Flbl, Cg, nil), nil), Flbl, Cg, #{}),
            case (not al_truthy(xa_ffi_cstr_cg_acyclic_p(Order, Cg))) of
                true -> nil;
                false -> case (not al_truthy(xa_ffi_cstr_ret_fix_p(RetTy))) of
                    true -> [Order, HasLit, Rcalled];
                    false -> FnFm = xa_ffi_cstr_fn_fix_all(
                        Order,
                        Sums,
                        xa_ffi_cstr_init_fn_fm(Order, #{}),
                        al_wrap((xa_list_len(Order) + 2))
                    ),
                    case al_truthy(maps:get(Flbl, FnFm, nil)) of
                        true -> [Order, HasLit, Rcalled];
                        false -> nil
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

