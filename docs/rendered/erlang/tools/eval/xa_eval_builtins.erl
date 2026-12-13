% [Alien pure view (erlang) | 179 fns, 0 structs | 12 effectful]
% effects: spawn=1
-module(alien_mod).
-export([xae_bmac_wrap_arg/3, xae_bmac_build/7, xae_safe_car/2, xae_safe_cdr/2, xae_b_car/2, xae_b_cdr/2, xae_b_cadr/2, xae_b_cddr/2, xae_b_caar/2, xae_b_cdar/2, xae_b_list/2, xae_b_fixnump/2, xae_b_functionp/2, xae_push_eq_vec/5, xae_map_find_eq_key_loop/4, xae_map_find_eq_key/3, xae_f64_vec_has_nan_p/3, xae_f32_vec_has_nan_p/3, xae_host_map_vals_have_nan_p/2, xae_host_map_get_eq/4, xae_map_get_eq/4, xae_map_has_eq/3, xae_host_map_put_eq/4, xae_map_put_eq/4, xae_host_map_del_eq/3, xae_map_del_eq/3, xae_equal_map_get/3, xae_equal_map_key_order/3, xae_equal_map_entries/8, xae_equal_depth_hit/1, xae_memq/2, xae_equal_loop/5, xae_equal/2, xae_b_equal/2, xae_append_check_prefix/1, xae_append_chk_long_rev/1, xae_b_append/2, xae_length_val/1, xae_nth_walk/2, xae_b_nth/2, xae_b_elt/2, xae_assoc_loop/2, xae_member_loop/2, xae_expect_f64/2, xae_add_loop/2, xae_f64_add_loop/2, xae_b_add/2, xae_sub_loop/2, xae_f64_sub_loop/2, xae_b_sub/2, xae_mul_loop/2, xae_f64_mul_loop/2, xae_b_mul/2, xae_b_div/2, xae_b_mod/2, xae_b_string_append/2, xae_b_bytes_sha256_slice/2, xae_b_symbol_to_string/2, xae_b_string_eq_at/2, xae_b_string_find/2, xae_check_join_list/1, xae_b_string_join/2, xae_b_funcall/2, xae_b_apply/2, xae_b_read_file/2, xae_b_parse_lisp/2, xae_b_try_parse_lisp/2, xae_b_xa_std_parse_lisp_try/2, xae_fmt_print_items/3, xae_b_print/2, xae_b_print_err/2, xae_b_error/2, xae_b_vec/2, xae_vec_len_val/1, xae_vec_ref_val/2, xae_b_vec_set/2, xae_b_map_get/2, xae_val_has_raw_loop/2, xae_unwrap_raw_vec/5, xae_unwrap_raw_map/4, xae_unwrap_raw_entries/3, xae_unwrap_raw_go/2, xae_unwrap_raw_deep/1, xae_deco_keys_loop/2, xae_raw_ms_merge/3, xae_raw_ms_pass/2, xae_raw_ms_loop/1, xae_raw_undeco/2, xae_raw_singles/2, xae_prepend_entry_keys/2, xae_map_keys/2, xae_b_bytes_concat/2, xae_b_bytes_patch_u32/2, xae_b_fx_sub/2, xae_check_spawn_args/1, xae_b_spawn/2, xae_b_make_pid/2, xae_b_send/2, xae_b_recv/2, xae_b_recv_timeout/2, xae_b_node_listen/2, xae_b_node_connect/2, xae_mod_alpha_p/1, xae_mod_rest_p/1, xae_mod_valid_seg_loop/3, xae_mod_valid_seg_p/1, xae_mod_valid_name_loop/5, xae_mod_valid_name_p/1, xae_mod_last_slash/3, xae_base_name/1, xae_name_mod/1, xae_qual_name_ok_p/1, xae_mod_has_forms_p/1, xae_mod_check_no_slash_sym/2, xae_mod_add_struct_defs/3, xae_mod_add_data_var_defs/3, xae_mod_add_data_vars/4, xae_mod_add_exports_loop/3, xae_mod_field_texpr_p/3, xae_mod_raw_struct_fields/3, xae_mod_sym_list_len/2, xae_mod_try_type_hdr/1, xae_mod_prescan_types_safe/2, xae_mod_prescan_exp_syms/2, xae_mod_prescan_mod_exports/2, xae_mod_filter_exp_types/4, xae_mod_prescan_mod_exptyps/2, xae_mod_scan_imp_opts/4, xae_mod_put_imp_types/5, xae_mod_scan_imp_types/3, xae_mod_prescan_types/2, xae_mod_scan_body/8, xae_mod_trait_decl_name/2, xae_mod_trait_method_names/3, xae_mod_trait_method_names_l/3, xae_mod_add_trait_defs/2, xae_mod_trait_exp_map/3, xae_mod_add_trait_exports/3, xae_mod_verify_exports/4, xae_mod_macro_names/2, xae_mod_collect_loop/7, xae_mod_parse_only_list/4, xae_mod_parse_imp_opts/6, xae_mod_bind_unqual_keys/6, xae_mod_process_import/6, xae_mod_is_exported_type_p/3, xae_mod_is_adt_ctor_p/3, xae_mod_rw_sym/4, xae_mod_env_tpset/1, xae_mod_env_with_tpset/2, xae_mod_rw_type/3, xae_mod_rw_type_list/4, xae_mod_pat_eval/4, xae_mod_subpat_eval/5, xae_mod_pat_list/5, xae_mod_add_syms_lex/2, xae_mod_rw_bnd_pair/3, xae_mod_rw_bnd_names/2, xae_mod_rw_let_bnds/6, xae_mod_rw_cond_cls/4, xae_mod_rw_case_cls/4, xae_mod_rw_match_cls/5, xae_mod_rw_params/3, xae_mod_params_binders/2, xae_mod_rw_params_loop/4, xae_mod_rw_param_spec/3, al_toplevel/0]).

%% Wraps a generated builtin argument expression in the matching xae-expect-* runtime type guard.
xae_bmac_wrap_arg(Expr, Kind, Bname) ->
    case Kind of
        any -> Expr;
        str -> ['xae-expect-str', Expr, Bname];
        int -> ['xae-expect-int', Expr, Bname];
        idx -> ['xae-expect-idx', Expr, Bname];
        cidx -> ['xae-expect-cidx', Expr, Bname];
        vec -> ['xae-expect-vec', Expr, Bname];
        map -> ['xae-expect-map', Expr, Bname];
        pid -> ['xae-expect-pid', Expr, Bname];
        slice -> ['xae-expect-slice', Expr, Bname];
        f64 -> ['xae-expect-f64', Expr, Bname];
        f64num -> ['xae-expect-f64num', Expr, Bname];
        'f64num-f64' -> [f64, ['xae-expect-f64num', Expr, Bname]];
        f64vec -> ['xae-expect-f64vec', Expr, Bname];
        i64vec -> ['xae-expect-i64vec', Expr, Bname];
        f32vec -> ['xae-expect-f32vec', Expr, Bname];
        i32vec -> ['xae-expect-i32vec', Expr, Bname];
        u8vec -> ['xae-expect-u8vec', Expr, Bname];
        i32 -> ['xae-expect-i32', Expr, Bname];
        u8 -> ['xae-expect-u8', Expr, Bname];
        pvec -> ['xae-expect-pvec', Expr, Bname];
        _ -> error(("Unknown xae-def-b arg kind: " ++ al_str(Kind)))
    end.

%% Builds a 0-to-3-arg builtin handler def with arity checking, argument guards, and optional capability annotation.
xae_bmac_build(Fname, Bname, Caps, Op, Kinds, Asym, Gsym) ->
    Body = case (Kinds =:= nil orelse Kinds =:= []) of
        true -> [['xae-arity0', Asym, Bname], [Op]];
        false -> case al_null(al_cdr(Kinds)) of
            true -> [[Op, xae_bmac_wrap_arg(['xae-arity1', Asym, Bname], al_car(Kinds), Bname)]];
            false -> case al_null(al_cdr(al_cdr(Kinds))) of
                true -> [
                    ['xae-arity2', Asym, Bname],
                    [
                        Op,
                        xae_bmac_wrap_arg([car, Asym], al_car(Kinds), Bname),
                        xae_bmac_wrap_arg([cadr, Asym], al_car(al_cdr(Kinds)), Bname)
                    ]
                ];
                false -> case al_null(al_cdr(al_cdr(al_cdr(Kinds)))) of
                    true -> [
                        ['xae-arity3', Asym, Bname],
                        [
                            Op,
                            xae_bmac_wrap_arg([car, Asym], al_car(Kinds), Bname),
                            xae_bmac_wrap_arg([cadr, Asym], al_car(al_cdr(Kinds)), Bname),
                            xae_bmac_wrap_arg([nth, 2, Asym], al_nth(2, Kinds), Bname)
                        ]
                    ];
                    false -> error(("Unsupported xae-def-b arity for " ++ Bname))
                end
            end
        end
    end,
    case (Caps =:= nil orelse Caps =:= []) of
        true -> [def | [Fname | al_cons([Asym, Gsym], Body)]];
        false -> [def | [Fname | [[Asym, Gsym] | al_cons(Caps, Body)]]]
    end.

%% Defines a pure 0-to-3-arg builtin handler delegating to a native Alien primitive after arity/type checks.
% @macro
xae_def_b(Fname, Bname, Op, Kinds) ->
    xae_bmac_build(Fname, Bname, nil, Op, Kinds, 'a#', 'g#').

%% Normalize only FMA NaNs so the source and AIR evaluators model the portable Wasm result.
% local
% -spec xae_fma_result(float()) -> float().
xae_fma_result(X) ->
    case (X == X) of
        true -> X;
        false -> bits_to_f64(9221120237041090560)
    end.

%% Delegate to the native exact fallback or fused instruction, not a multiply and add.
% local
% -spec xae_fma64(float(), float(), float()) -> float().
xae_fma64(A, B, C) ->
    xae_fma_result(f64_fma(A, B, C)).

%% Round inputs and result at binary32 precision through the public builtin.
% local
% -spec xae_fma32(float(), float(), float()) -> float().
xae_fma32(A, B, C) ->
    xae_fma_result(f32_fma(A, B, C)).

%% Defines a capability-annotated 0-to-3-arg builtin handler delegating to a native Alien primitive.
% @macro
xae_def_b_cap(Fname, Bname, Caps, Op, Kinds) ->
    xae_bmac_build(Fname, Bname, Caps, Op, Kinds, 'a#', 'g#').

%% Resolves a signed index after the caller has checked the container and index types.
% local
% -spec xae_checked_relative_index(integer(), integer(), any()) -> integer().
xae_checked_relative_index(Idx, N, NonlMsg) ->
    Resolved = case (Idx < 0) of
        true -> (Idx + N);
        false -> Idx
    end,
    case ((Resolved >= 0) andalso (Resolved < N)) of
        true -> Resolved;
        false -> case al_truthy(NonlMsg) of
            true -> xae_raise_nonl(NonlMsg);
            false -> xae_raise("Index out of bounds")
        end
    end.

%% Defines a 2-arg indexed-read builtin supporting negative indexing and caller-specific out-of-bounds errors.
% @macro
xae_def_b_ref(Fname, Bname, Ckind, Ikind, LenFn, RefFn) ->
    Asym = 'a#',
    Gsym = 'g#',
    CExpr = xae_bmac_wrap_arg([car, Asym], Ckind, Bname),
    IExpr = xae_bmac_wrap_arg([cadr, Asym], Ikind, Bname),
    IsPvec = (Bname =:= "pvec-ref"),
    Oob = case al_truthy(IsPvec) of
        true -> "pvec-ref: index out of bounds";
        false -> nil
    end,
    [def, Fname, [Asym, Gsym], ['xae-arity2', Asym, Bname], ['let*', [['v#', CExpr], ['idx#', IExpr], ['ridx#', ['xae-checked-relative-index', 'idx#', [LenFn, 'v#'], Oob]]], [RefFn, 'v#', 'ridx#']]].

%% Defines a 3-arg indexed-write builtin supporting negative indexing and caller-specific out-of-bounds errors. As in
%% compiled code the index (a non-fixnum is "Expected integer" for pvec-set, else out of bounds) is checked before the value.
% @macro
xae_def_b_set(Fname, Bname, Ckind, Vkind, LenFn, SetFn) ->
    Asym = 'a#',
    Gsym = 'g#',
    IsPvec = (Bname =:= "pvec-set"),
    CExpr = xae_bmac_wrap_arg([car, Asym], Ckind, Bname),
    IExpr = xae_bmac_wrap_arg(
        [cadr, Asym],
        case al_truthy(IsPvec) of
            true -> idx;
            false -> cidx
        end,
        Bname
    ),
    VExpr = xae_bmac_wrap_arg([nth, 2, Asym], Vkind, Bname),
    Oob = case al_truthy(IsPvec) of
        true -> "pvec-set: index out of bounds";
        false -> nil
    end,
    [def, Fname, [Asym, Gsym], ['xae-arity3', Asym, Bname], ['let*', [['v#', CExpr], ['idx#', IExpr], ['ridx#', ['xae-checked-relative-index', 'idx#', [LenFn, 'v#'], Oob]]], [SetFn, 'v#', 'ridx#', VExpr]]].

%% Defines a binary typed-vector builtin that checks equal vector lengths before delegating to the native op.
% @macro
xae_def_b_veclen2(Fname, Bname, Vkind, LenFn, Op) ->
    Asym = 'a#',
    Gsym = 'g#',
    AExpr = xae_bmac_wrap_arg([car, Asym], Vkind, Bname),
    BExpr = xae_bmac_wrap_arg([cadr, Asym], Vkind, Bname),
    Mm = case ((Bname =:= "f32-vec-add") orelse (Bname =:= "i32-vec-add")) of
        true -> (Bname ++ " length mismatch");
        false -> "Index out of bounds"
    end,
    [def, Fname, [Asym, Gsym], ['xae-arity2', Asym, Bname], ['let', [['x#', AExpr], ['y#', BExpr]], ['if', ['not', ['fx=', [LenFn, 'x#'], [LenFn, 'y#']]], ['xae-raise', Mm], [Op, 'x#', 'y#']]]].

%% Defines a fixed-width binary byte-buffer reader checking offset + width bounds against string length.
% @macro
xae_def_b_bytes_at(Fname, Bname, Width, Op) ->
    [def, Fname, ['a#', 'g#'], ['xae-arity2', 'a#', Bname], ['let*', [['s#', ['xae-expect-str', [car, 'a#'], Bname]], ['off#', [cadr, 'a#']], ['n#', [len, 's#']]], ['if', ['or', ['not', ['and', [numberp, 'off#'], ['xae-fix61p', 'off#']]], ['<', 'off#', 0], ['>', ['+', 'off#', Width], 'n#']], ['xae-raise', "Index out of bounds"], [Op, 's#', 'off#']]]].

%% Implements nil-tolerant car matching compiled runtime semantics (nil -> nil, non-pair -> error).
xae_safe_car(X, Who) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case (is_list(X) andalso X =/= []) of
            true -> al_car(X);
            false -> xae_raise("Expected pair")
        end
    end.

%% Implements nil-tolerant cdr matching compiled runtime semantics (nil -> nil, non-pair -> error).
xae_safe_cdr(X, Who) ->
    case (X =:= nil orelse X =:= []) of
        true -> nil;
        false -> case (is_list(X) andalso X =/= []) of
            true -> al_cdr(X);
            false -> xae_raise("Expected pair")
        end
    end.

%% Builtin handler for car with nil-tolerance and non-pair error parity.
xae_b_car(Args, Genv) ->
    xae_safe_car(xae_arity1(Args, "car"), "car").

%% Builtin handler for cdr with nil-tolerance and non-pair error parity.
xae_b_cdr(Args, Genv) ->
    xae_safe_cdr(xae_arity1(Args, "cdr"), "cdr").

%% Builtin handler for cadr composing nil-tolerant cdr then car.
xae_b_cadr(Args, Genv) ->
    xae_safe_car(xae_safe_cdr(xae_arity1(Args, "cadr"), "cadr"), "cadr").

%% Builtin handler for cddr composing two nil-tolerant cdr steps.
xae_b_cddr(Args, Genv) ->
    xae_safe_cdr(xae_safe_cdr(xae_arity1(Args, "cddr"), "cddr"), "cddr").

%% Builtin handler for caar composing two nil-tolerant car steps.
xae_b_caar(Args, Genv) ->
    xae_safe_car(xae_safe_car(xae_arity1(Args, "caar"), "caar"), "caar").

%% Builtin handler for cdar composing nil-tolerant car then cdr.
xae_b_cdar(Args, Genv) ->
    xae_safe_cdr(xae_safe_car(xae_arity1(Args, "cdar"), "cdar"), "cdar").

%% Builtin handler for list returning its evaluated argument list directly.
xae_b_list(Args, Genv) ->
    Args.

%% Builtin handler for fixnump: `t` only for an exact integer inside Alien's 61-bit tagged-fixnum
%% range [-2^60, 2^60 - 1]; a wider BigInt, an f64 and every non-number answer `nil`.
xae_b_fixnump(Args, Genv) ->
    V = xae_arity1(Args, "fixnump"),
    case is_number(V) of
        true ->
            case (not is_float(V)) of
                true ->
                    case al_truthy(xae_fix61p(V)) of true -> true; false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% Builtin handler for functionp that excludes interpreted futures from matching as functions.
xae_b_functionp(Args, Genv) ->
    V = xae_arity1(Args, "functionp"),
    case al_truthy(functionp(V)) of true -> (not al_truthy(xae_futurep(V))); false -> nil end.

%% Pushes paired elements of two equal-length vectors with incremented depth onto the equality work stack.
% -spec xae_push_eq_vec(list(), list(), integer(), integer(), list(any())) -> list(any()).
xae_push_eq_vec(A, B, I, Nd, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_push_eq_vec(A, B, al_wrap((I - 1)), Nd, al_cons([Nd | al_cons(al_at(A, I), al_at(B, I))], Stk))
    end.

%% Scans map keys for one structurally equal to k via xae-equal, only comparing pairs where at least one side
%% contains a raw-struct wrapper (all other keys were already resolved with AOT depth-probing parity by native HAMT).
% -spec xae_map_find_eq_key_loop(map(), any(), boolean(), list(any())) -> any().
xae_map_find_eq_key_loop(M, K, KHasRaw, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case ((al_truthy(KHasRaw) orelse al_truthy(xae_val_has_raw_loop([al_car(Ks)], xae_eqt_new()))) andalso
            al_truthy(xae_equal(al_car(Ks), K))) of
            true -> al_cons(true, al_car(Ks));
            false -> xae_map_find_eq_key_loop(M, K, KHasRaw, al_cdr(Ks))
        end
    end.

%% Scans map keys for one structurally equal to k via xae-equal when either k or a key in m wraps a raw struct.
% -spec xae_map_find_eq_key(map(), any(), list(any())) -> any().
xae_map_find_eq_key(M, K, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false ->
            KRaw = xae_val_has_raw_loop([K], xae_eqt_new()),
            case (al_truthy(KRaw) orelse al_truthy(xae_val_has_raw_loop(Ks, xae_eqt_new()))) of
                true -> xae_map_find_eq_key_loop(M, K, KRaw, Ks);
                false -> nil
            end
    end.

%% Tests whether any element of an f64-vec is IEEE NaN.
% -spec xae_f64_vec_has_nan_p(list(float()), integer(), integer()) -> boolean().
xae_f64_vec_has_nan_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            X = al_at(V, I),
            (not (X == X))
        end) of
            true -> true;
            false -> xae_f64_vec_has_nan_p(V, al_wrap((I + 1)), N)
        end
    end.

%% Tests whether any element of an f32-vec is IEEE NaN.
% -spec xae_f32_vec_has_nan_p(list(float()), integer(), integer()) -> boolean().
xae_f32_vec_has_nan_p(V, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            X = al_at(V, I),
            (not (X == X))
        end) of
            true -> true;
            false -> xae_f32_vec_has_nan_p(V, al_wrap((I + 1)), N)
        end
    end.

%% Iteratively tests whether a value graph contains any IEEE NaN (DAG-safe via an eq-identity table).
% local
% -spec xae_has_nan_loop(list(any()), map()) -> boolean().
xae_has_nan_loop(Stk, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_float(Item) of
                true -> case (not (Item == Item)) of
                    true -> true;
                    false -> xae_has_nan_loop(Rem, Seen)
                end;
                false -> case al_truthy(xae_nan_map_p(Item)) of
                    true -> true;
                    false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                        true -> case al_truthy(xae_f64_vec_has_nan_p(Item, 0, al_len(Item))) of
                            true -> true;
                            false -> xae_has_nan_loop(Rem, Seen)
                        end;
                        false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                            true -> case al_truthy(xae_f32_vec_has_nan_p(Item, 0, al_len(Item))) of
                                true -> true;
                                false -> xae_has_nan_loop(Rem, Seen)
                            end;
                            false -> case al_truthy(xae_raw_struct_p(Item)) of
                                true -> case al_truthy(xae_eqt_has(Seen, Item)) of
                                    true -> xae_has_nan_loop(Rem, Seen);
                                    false -> xae_has_nan_loop(al_cons(xae_raw_struct_inner(Item), Rem), xae_eqt_add(Seen, Item))
                                end;
                                false -> case ((is_list(Item) andalso Item =/= []) orelse
                                    (is_tuple(Item) andalso element(1, Item) =:= al_vec)) of
                                    true -> case al_truthy(xae_eqt_has(Seen, Item)) of
                                        true -> xae_has_nan_loop(Rem, Seen);
                                        false ->
                                            Ns = xae_eqt_add(Seen, Item),
                                            case (is_list(Item) andalso Item =/= []) of
                                                true -> xae_has_nan_loop([al_car(Item) | al_cons(al_cdr(Item), Rem)], Ns);
                                                false -> xae_has_nan_loop(xae_push_vec_work(Item, al_wrap((al_len(Item) - 1)), Rem), Ns)
                                            end
                                    end;
                                    false -> xae_has_nan_loop(Rem, Seen)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% The root of the walk has no pending siblings. Peel unary spines without building an identity table;
%% a real fork still uses the DAG-aware worklist so repeated branches are not expanded exponentially.
% local
% -spec xae_has_nan_p(any()) -> boolean().
xae_has_nan_p(V) ->
    case ((V =:= nil orelse V =:= []) orelse
        is_number(V) orelse
        is_atom(V) orelse
        is_list(V) orelse
        is_pid(V) orelse
        al_truthy(slicep(V)) orelse
        is_map(V) orelse
        (is_tuple(V) andalso element(1, V) =:= al_vec) orelse
        (is_tuple(V) andalso element(1, V) =:= al_vec) orelse
        (is_tuple(V) andalso element(1, V) =:= al_vec) orelse
        al_truthy(functionp(V))) of
        true -> nil;
        false -> case is_float(V) of
            true -> (not (V == V));
            false -> case ((is_list(V) andalso V =/= []) andalso al_null(al_cdr(V))) of
                true -> xae_has_nan_p(al_car(V));
                false -> case ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso (al_len(V) =:= 1)) of
                    true -> xae_has_nan_p(al_at(V, 0));
                    false -> case ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
                        (al_len(V) =:= 2) andalso
                        is_number(al_at(V, 1))) of
                        true -> xae_has_nan_p(al_at(V, 0));
                        false -> case al_truthy(xae_nan_map_p(V)) of
                            true -> true;
                            false -> xae_has_nan_loop([V], xae_eqt_new())
                        end
                    end
                end
            end
        end
    end.

%% Checks whether any value in host map m contains an IEEE NaN (base keys are guaranteed NaN-free).
% -spec xae_host_map_vals_have_nan_p(map(), list(any())) -> boolean().
xae_host_map_vals_have_nan_p(M, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xae_has_nan_p(maps:get(al_car(Ks), M, nil))) of
            true -> true;
            false -> xae_host_map_vals_have_nan_p(M, al_cdr(Ks))
        end
    end.

%% Looks up non-NaN key k in a host map m with raw-struct-vs-vec structural key parity, returning default on miss.
% -spec xae_host_map_get_eq(map(), any(), any(), boolean()) -> any().
xae_host_map_get_eq(M, K, Default, Plain) ->
    Hit = al_map_get_or(M, K, 'xae-unbound-sentinel'),
    case (not (Hit =:= 'xae-unbound-sentinel')) of
        true -> Hit;
        false -> case al_truthy(Plain) of
            true -> Default;
            false -> case al_truthy(xae_raw_struct_p(K)) of
                true -> H2 = al_map_get_or(M, xae_raw_struct_inner(K), 'xae-unbound-sentinel'),
                case (not (H2 =:= 'xae-unbound-sentinel')) of
                    true -> H2;
                    false -> Default
                end;
                false -> case ((is_tuple(K) andalso element(1, K) =:= al_vec) orelse
                    (is_list(K) andalso K =/= []) orelse
                    is_map(K)) of
                    true -> Found = xae_map_find_eq_key(M, K, maps:keys(M)),
                    case al_truthy(Found) of
                        true -> maps:get(al_cdr(Found), M, nil);
                        false -> Default
                    end;
                    false -> Default
                end
            end
        end
    end.

%% Looks up key k in map m (host map or nan-map) with raw-struct-vs-vec and IEEE NaN key parity.
% -spec xae_map_get_eq(any(), any(), any(), boolean()) -> any().
xae_map_get_eq(M, K, Default, Plain) ->
    case al_truthy(xae_has_nan_p(K)) of
        true -> Default;
        false ->
            xae_host_map_get_eq(
                case al_truthy(xae_nan_map_p(M)) of
                    true -> xae_nan_map_base(M);
                    false -> M
                end,
                K,
                Default,
                Plain
            )
    end.

%% Tests whether map m contains any key structurally equal to k (including raw-struct/vec pairs).
% -spec xae_map_has_eq(any(), any(), boolean()) -> boolean().
xae_map_has_eq(M, K, Plain) ->
    (not (xae_map_get_eq(M, K, 'xae-unbound-sentinel', Plain) =:= 'xae-unbound-sentinel')).

%% Inserts non-NaN key k -> v into host map m while replacing any existing key structurally equal to k.
% -spec xae_host_map_put_eq(map(), any(), any(), boolean()) -> map().
xae_host_map_put_eq(M, K, V, Plain) ->
    case (al_truthy(Plain) orelse
        (not ((is_list(K) andalso K =/= []) orelse
            (is_tuple(K) andalso element(1, K) =:= al_vec) orelse
            is_map(K)))) of
        true -> al_put(M, K, V);
        false -> case maps:is_key(K, M) of
            true -> al_put(M, K, V);
            false -> case al_truthy(xae_raw_struct_p(K)) of
                true -> Iv = xae_raw_struct_inner(K),
                case maps:is_key(Iv, M) of
                    true -> al_put(maps:remove(Iv, M), K, V);
                    false -> al_put(M, K, V)
                end;
                false -> case ((is_tuple(K) andalso element(1, K) =:= al_vec) orelse
                    (is_list(K) andalso K =/= []) orelse
                    is_map(K)) of
                    true -> Found = xae_map_find_eq_key(M, K, maps:keys(M)),
                    case al_truthy(Found) of
                        true -> al_put(maps:remove(al_cdr(Found), M), K, V);
                        false -> al_put(M, K, V)
                    end;
                    false -> al_put(M, K, V)
                end
            end
        end
    end.

%% Inserts k -> v into map m, maintaining the invariant that a map is a nan-map iff it contains any NaN key or value.
% -spec xae_map_put_eq(any(), any(), any(), boolean()) -> any().
xae_map_put_eq(M, K, V, Plain) ->
    case al_truthy(xae_has_nan_p(K)) of
        true -> case al_truthy(xae_nan_map_p(M)) of
            true -> xae_make_nan_map(xae_nan_map_base(M), al_cons(al_cons(K, V), xae_nan_map_entries(M)));
            false -> xae_make_nan_map(M, [al_cons(K, V)])
        end;
        false -> case al_truthy(xae_nan_map_p(M)) of
            true -> Nbase = xae_host_map_put_eq(xae_nan_map_base(M), K, V, Plain),
            Entries = xae_nan_map_entries(M),
            case ((not (Entries =:= nil orelse Entries =:= [])) orelse
                al_truthy(xae_has_nan_p(V)) orelse
                al_truthy(xae_host_map_vals_have_nan_p(Nbase, maps:keys(Nbase)))) of
                true -> xae_make_nan_map(Nbase, Entries);
                false -> Nbase
            end;
            false -> case al_truthy(xae_has_nan_p(V)) of
                true -> xae_make_nan_map(xae_host_map_put_eq(M, K, V, Plain), nil);
                false -> xae_host_map_put_eq(M, K, V, Plain)
            end
        end
    end.

%% Removes any key structurally equal to non-NaN key k from host map m.
% -spec xae_host_map_del_eq(map(), any(), boolean()) -> map().
xae_host_map_del_eq(M, K, Plain) ->
    case (al_truthy(Plain) orelse
        (not ((is_list(K) andalso K =/= []) orelse
            (is_tuple(K) andalso element(1, K) =:= al_vec) orelse
            is_map(K)))) of
        true -> maps:remove(K, M);
        false -> case maps:is_key(K, M) of
            true -> maps:remove(K, M);
            false -> case al_truthy(xae_raw_struct_p(K)) of
                true -> Iv = xae_raw_struct_inner(K),
                case maps:is_key(Iv, M) of
                    true -> maps:remove(Iv, M);
                    false -> M
                end;
                false -> case ((is_tuple(K) andalso element(1, K) =:= al_vec) orelse
                    (is_list(K) andalso K =/= []) orelse
                    is_map(K)) of
                    true -> Found = xae_map_find_eq_key(M, K, maps:keys(M)),
                    case al_truthy(Found) of
                        true -> maps:remove(al_cdr(Found), M);
                        false -> M
                    end;
                    false -> M
                end
            end
        end
    end.

%% Removes any key structurally equal to k from map m, unwrapping a value-only nan-map if no NaN values remain.
% -spec xae_map_del_eq(any(), any(), boolean()) -> any().
xae_map_del_eq(M, K, Plain) ->
    case al_truthy(xae_has_nan_p(K)) of
        true -> M;
        false -> case al_truthy(xae_nan_map_p(M)) of
            true -> Base = xae_nan_map_base(M),
            Entries = xae_nan_map_entries(M),
            Nbase = xae_host_map_del_eq(Base, K, Plain),
            case (Nbase =:= Base) of
                true -> M;
                false -> case ((not (Entries =:= nil orelse Entries =:= [])) orelse
                    al_truthy(xae_host_map_vals_have_nan_p(Nbase, maps:keys(Nbase)))) of
                    true -> xae_make_nan_map(Nbase, Entries);
                    false -> Nbase
                end
            end;
            false -> xae_host_map_del_eq(M, K, Plain)
        end
    end.

%% Matches key k of a map entry in host map mb for map equality: (v) when found, nil when absent. In plain mode
%% (no raw structs in the program), uses a direct native HAMT lookup without scanning for NaN or raw structs.
% -spec xae_equal_map_get(map(), any(), boolean()) -> any().
xae_equal_map_get(Mb, K, Plain) ->
    V = case al_truthy(Plain) of
        true -> al_map_get_or(Mb, K, 'xae-unbound-sentinel');
        false -> xae_map_get_eq(Mb, K, 'xae-unbound-sentinel', nil)
    end,
    case (V =:= 'xae-unbound-sentinel') of
        true -> nil;
        false -> [V]
    end.

%% Orders map keys scalar-first (their lookups never reach the depth cap), then compound, so xae-equal-map-entries
%% settles every scalar-keyed entry before a compound key lookup that might raise.
% -spec xae_equal_map_key_order(list(any()), list(any()), list(any())) -> list(any()).
xae_equal_map_key_order(Ks, Sc, Cp) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> (lists:reverse(Sc) ++ lists:reverse(Cp));
        false -> case (al_pairp(al_car(Ks)) orelse al_vecp(al_car(Ks)) orelse is_map(al_car(Ks))) of
            true -> xae_equal_map_key_order(al_cdr(Ks), Sc, al_cons(al_car(Ks), Cp));
            false -> xae_equal_map_key_order(al_cdr(Ks), al_cons(al_car(Ks), Sc), Cp)
        end
    end.

%% Decides the entries of two non-identical equal-size host maps like AOT rt_w1d_hnode_subset, whatever the entry order:
%% nil as soon as a key is absent or a value pair is unequal, else 'undec when a value comparison (probe mode at depth
%% nd) hit the depth cap, else t; threads ok-self/ok-cnt so shared NaN-free DAG values are not rescanned per entry.
% -spec xae_equal_map_entries(map(), map(), list(any()), integer(), boolean(), list(any()), integer(), boolean()) -> any().
xae_equal_map_entries(Ma, Mb, Ks, Nd, Undec, OkSelf, OkCnt, Plain) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true ->
            {values, case al_truthy(Undec) of
    true -> undec;
    false -> true
end, OkSelf, OkCnt};
        false ->
            K = al_car(Ks),
            Hit = xae_equal_map_get(Mb, K, Plain),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> {values, nil, OkSelf, OkCnt};
                false ->
                    {values, R, Ok2, Cnt2} = xae_equal_loop([[Nd | al_cons(maps:get(K, Ma, nil), al_car(Hit))]], OkSelf, OkCnt, true, Plain),
                    case (R =:= nil orelse R =:= []) of
                        true -> {values, nil, Ok2, Cnt2};
                        false -> case (R =:= true) of
                            true -> xae_equal_map_entries(Ma, Mb, al_cdr(Ks), Nd, Undec, Ok2, Cnt2, Plain);
                            false -> xae_equal_map_entries(Ma, Mb, al_cdr(Ks), Nd, true, Ok2, Cnt2, Plain)
                        end
                    end
            end
    end.

%% Resolves a depth-cap hit while expanding a container in xae-equal-loop: 'undec in probe mode, else the AOT error.
% -spec xae_equal_depth_hit(boolean()) -> any().
xae_equal_depth_hit(Probe) ->
    case al_truthy(Probe) of
        true -> undec;
        false -> xae_raise("Maximum recursion depth exceeded")
    end.

%% Checks pointer identity membership (eq) in a list without triggering structural hashing or equality.
% -spec xae_memq(any(), list(any())) -> boolean().
xae_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (X =:= al_car(Xs)) of
            true -> true;
            false -> xae_memq(X, al_cdr(Xs))
        end
    end.

%% Iteratively compares depth-tagged pairs on stk like AOT rt_w1d_eq_rec (IEEE NaN != NaN, raw-struct vs boxed-vec
%% equality): identical operands are equal iff NaN-free (depth-unlimited DAG-safe xae-has-nan-p, memoized for up to
%% 1024 objects in ok-self), and only expanding a non-identical container (pair, non-empty vec or map, raw struct) at
%% depth 512 or deeper hits the cap. Returns (values res ok-self ok-cnt) with res t, nil, or 'undec in probe mode.
% -spec xae_equal_loop(list(any()), list(any()), integer(), boolean(), boolean()) -> any().
xae_equal_loop(Stk, OkSelf, OkCnt, Probe, Plain) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, true, OkSelf, OkCnt};
        false ->
            Ent = al_car(Stk),
            Rem = al_cdr(Stk),
            D = al_car(Ent),
            P = al_cdr(Ent),
            A = al_car(P),
            B = al_cdr(P),
            case ((A =:= B) andalso
                ((A =:= nil orelse A =:= []) orelse
                    is_atom(A) orelse
                    is_list(A) orelse
                    (is_number(A) andalso (not is_float(A))))) of
                true -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain);
                false -> case (A =:= B) of
                    true -> case al_truthy(xae_memq(A, OkSelf)) of
                        true -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain);
                        false -> case al_truthy(xae_has_nan_p(A)) of
                            true -> {values, nil, OkSelf, OkCnt};
                            false -> case (OkCnt < 1024) of
                                true -> xae_equal_loop(Rem, al_cons(A, OkSelf), al_wrap((OkCnt + 1)), Probe, Plain);
                                false -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain)
                            end
                        end
                    end;
                    false -> case (al_truthy(xae_nan_map_p(A)) orelse al_truthy(xae_nan_map_p(B))) of
                        true -> case ((D >= 512) andalso
                            al_truthy(xae_mapp(A)) andalso
                            al_truthy(xae_mapp(B)) andalso
                            (xae_map_len_val(A) =:= xae_map_len_val(B))) of
                            true -> {values, xae_equal_depth_hit(Probe), OkSelf, OkCnt};
                            false -> {values, nil, OkSelf, OkCnt}
                        end;
                        false -> Aa = case al_truthy(xae_raw_struct_p(A)) of
                            true -> xae_raw_struct_inner(A);
                            false -> A
                        end,
                        Bb = case al_truthy(xae_raw_struct_p(B)) of
                            true -> xae_raw_struct_inner(B);
                            false -> B
                        end,
                        case (al_truthy(xae_raw_struct_p(A)) andalso
                            al_truthy(xae_raw_struct_p(B)) andalso
                            (not (xae_raw_struct_rkind(A) =:= xae_raw_struct_rkind(B)))) of
                            true -> {values, nil, OkSelf, OkCnt};
                            false -> case ((is_list(Aa) andalso Aa =/= []) andalso (is_list(Bb) andalso Bb =/= [])) of
                                true -> case (D >= 512) of
                                    true -> {values, xae_equal_depth_hit(Probe), OkSelf, OkCnt};
                                    false ->
                                        xae_equal_loop(
                                            [[al_wrap((D + 1)) | al_cons(al_car(Aa), al_car(Bb))] | al_cons([D | al_cons(al_cdr(Aa), al_cdr(Bb))], Rem)],
                                            OkSelf,
                                            OkCnt,
                                            Probe,
                                            Plain
                                        )
                                end;
                                false -> case ((is_tuple(Aa) andalso element(1, Aa) =:= al_vec) andalso
                                    (is_tuple(Bb) andalso element(1, Bb) =:= al_vec)) of
                                    true -> case (not (al_len(Aa) =:= al_len(Bb))) of
                                        true -> {values, nil, OkSelf, OkCnt};
                                        false -> case (al_len(Aa) =:= 0) of
                                            true -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain);
                                            false -> case (D >= 512) of
                                                true -> {values, xae_equal_depth_hit(Probe), OkSelf, OkCnt};
                                                false -> xae_equal_loop(
                                                    xae_push_eq_vec(Aa, Bb, al_wrap((al_len(Aa) - 1)), al_wrap((D + 1)), Rem),
                                                    OkSelf,
                                                    OkCnt,
                                                    Probe,
                                                    Plain
                                                )
                                            end
                                        end
                                    end;
                                    false -> case (is_map(Aa) andalso is_map(Bb)) of
                                        true -> case (not (al_len(Aa) =:= al_len(Bb))) of
                                            true -> {values, nil, OkSelf, OkCnt};
                                            false -> case (al_len(Aa) =:= 0) of
                                                true -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain);
                                                false -> case (D >= 512) of
                                                    true -> {values, xae_equal_depth_hit(Probe), OkSelf, OkCnt};
                                                    false -> {values, R, Ok2, Cnt2} = xae_equal_map_entries(
                                                        Aa,
                                                        Bb,
                                                        xae_equal_map_key_order(maps:keys(Aa), nil, nil),
                                                        al_wrap((D + 1)),
                                                        nil,
                                                        OkSelf,
                                                        OkCnt,
                                                        Plain
                                                    ),
                                                    case (R =:= nil orelse R =:= []) of
                                                        true -> {values, nil, Ok2, Cnt2};
                                                        false -> case (R =:= true) of
                                                            true -> xae_equal_loop(Rem, Ok2, Cnt2, Probe, Plain);
                                                            false -> {values, xae_equal_depth_hit(Probe), Ok2, Cnt2}
                                                        end
                                                    end
                                                end
                                            end
                                        end;
                                        false -> case (Aa =:= Bb) of
                                            true -> xae_equal_loop(Rem, OkSelf, OkCnt, Probe, Plain);
                                            false -> {values, nil, OkSelf, OkCnt}
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Avoids setting up an equality worklist for atoms, keeping the depth and NaN rules for compound values.
% local
% -spec xae_equal_mode(any(), any(), boolean()) -> boolean().
xae_equal_mode(A, B, Plain) ->
    case ((is_list(A) andalso A =/= []) orelse
        (is_tuple(A) andalso element(1, A) =:= al_vec) orelse
        is_map(A) orelse
        (is_list(B) andalso B =/= []) orelse
        (is_tuple(B) andalso element(1, B) =:= al_vec) orelse
        is_map(B)) of
        true ->
            {values, R, _Ok, _Cnt} = xae_equal_loop([[0 | al_cons(A, B)]], nil, 0, nil, Plain),
            (R =:= true);
        false -> (A =:= B)
    end.

%% Structural equality matching AOT semantics (512-level container cap, identical operands NaN-checked at any depth,
%% order-independent map entries, raw-struct vs boxed-vec parity); uses the conservative raw-struct path when no
%% program provenance is available.
% -spec xae_equal(any(), any()) -> boolean().
xae_equal(A, B) ->
    xae_equal_mode(A, B, nil).

%% Builtin handler for equal supporting raw structs, NaN maps, and DAG-safe 512-depth structural equality.
xae_b_equal(Args, Genv) ->
    xae_arity2(Args, "equal"),
    xae_equal_mode(al_car(Args), al_car(al_cdr(Args)), xae_genv_plain_maps_p(Genv)).

%% Validates that all non-final arguments to append are proper lists.
xae_append_check_prefix(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> true;
        false ->
            xae_check_proper_list(al_car(Xs), "append"),
            xae_append_check_prefix(al_cdr(Xs))
    end.

%% Checks prefix arguments for >1030-arg append calls with compiled-runtime type error parity.
xae_append_chk_long_rev(Rxs) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> true;
        false ->
            A = al_car(Rxs),
            case ((A =:= nil orelse A =:= []) orelse (is_list(A) andalso A =/= [])) of
                true -> xae_append_chk_long_rev(al_cdr(Rxs));
                false -> xae_raise(("append expects lists, got " ++ xae_type_name(A)))
            end
    end.

%% Builtin handler for append matching compiled non-list tolerance for <=1030 args and strict checks above.
xae_b_append(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> case al_truthy(xae_len_gt_p(Args, 1030)) of
            true -> xae_append_chk_long_rev(al_cdr(lists:reverse(Args))),
            al_apply(append, Args);
            false -> al_apply(append, Args)
        end
    end.

%% Computes sequence length with raw-struct unwrapping (raw structs report `nf + 1`, matching AOT) and
%% nan-map isolation for AOT length parity.
% -spec xae_length_val(any()) -> integer().
xae_length_val(V) ->
    case al_truthy(xae_nan_map_p(V)) of
        true -> 0;
        false -> case al_truthy(xae_raw_struct_p(V)) of
            true -> al_len(xae_raw_struct_inner(V));
            false -> al_len(V)
        end
    end.

%% Walks a list up to index idx, tolerating non-list tails by returning nil for out-of-range positions.
xae_nth_walk(Idx, Cur) ->
    case ((Idx =< 0) orelse (not (is_list(Cur) andalso Cur =/= []))) of
        true ->
            case ((Idx == 0) andalso (is_list(Cur) andalso Cur =/= [])) of
                true -> al_car(Cur);
                false -> nil
            end;
        false -> xae_nth_walk((Idx - 1), al_cdr(Cur))
    end.

%% Builtin handler for nth rejecting BigInt indices and returning nil for negative or out-of-bounds indices.
xae_b_nth(Args, Genv) ->
    xae_arity2(Args, "nth"),
    Idx = xae_expect_idx(al_car(Args), "nth"),
    Lst = al_car(al_cdr(Args)),
    case (Idx < 0) of
        true -> nil;
        false -> xae_nth_walk(Idx, Lst)
    end.

%% Builtin handler for polymorphic sequence indexing across plain vectors, strings (with negative index), and lists.
%% Raw structs (AOT subtags 120/152) and nan-maps fall through to nil, matching compiled `rt_elt`.
xae_b_elt(Args, Genv) ->
    xae_arity2(Args, "elt"),
    Seq = al_car(Args),
    Idx = xae_expect_idx(al_car(al_cdr(Args)), "elt"),
    case al_truthy(xae_plain_vec_p(Seq)) of
        true -> xae_b_vec_ref(Args, Genv);
        false -> case is_list(Seq) of
            true -> N = al_len(Seq),
            Ridx = case (Idx < 0) of
                true -> (Idx + N);
                false -> Idx
            end,
            case ((Ridx < 0) orelse (Ridx >= N)) of
                true -> xae_raise("Index out of bounds");
                false -> string_ref(Seq, Ridx)
            end;
            false -> case (Idx < 0) of
                true -> nil;
                false -> xae_nth_walk(Idx, Seq)
            end
        end
    end.

%% Tail-recursively searches an alist using xae-equal, skipping non-pair entries for AOT parity.
xae_assoc_loop(K, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso al_truthy(xae_equal(caar(Xs), K))) of
            true -> al_car(Xs);
            false -> xae_assoc_loop(K, al_cdr(Xs))
        end
    end.

%% Tail-recursively searches a list tail for an element matching k via xae-equal, tolerating non-list tails.
xae_member_loop(K, Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case al_truthy(xae_equal(al_car(Xs), K)) of
            true -> Xs;
            false -> xae_member_loop(K, al_cdr(Xs))
        end
    end.

%% Validates that a value is an f64 float, raising a descriptive type error otherwise.
xae_expect_f64(V, Name) ->
    case is_float(V) of
        true -> V;
        false -> xae_raise(("expected an f64 value, got " ++ xae_type_name(V)))
    end.

%% Accumulates variadic integer addition while type-checking each operand.
xae_add_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_add_loop(al_cdr(Xs), (Acc + xae_expect_int(al_car(Xs), "+")))
    end.

%% Accumulates variadic f64 addition after binary float dispatch.
xae_f64_add_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_f64_add_loop(al_cdr(Xs), (Acc + xae_expect_f64(al_car(Xs), "+")))
    end.

%% Builtin handler for + supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 addition.
xae_b_add(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> 0;
        false -> case al_null(al_cdr(Args)) of
            true -> xae_expect_int(al_car(Args), "+");
            false -> case (is_float(al_car(Args)) andalso is_float(al_car(al_cdr(Args)))) of
                true -> xae_f64_add_loop(al_cdr(al_cdr(Args)), (al_car(Args) + al_car(al_cdr(Args))));
                false -> xae_add_loop(Args, 0)
            end
        end
    end.

%% Accumulates variadic integer subtraction while type-checking each operand.
xae_sub_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_sub_loop(al_cdr(Xs), (Acc - xae_expect_int(al_car(Xs), "-")))
    end.

%% Accumulates variadic f64 subtraction after binary float dispatch.
xae_f64_sub_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_f64_sub_loop(al_cdr(Xs), (Acc - xae_expect_f64(al_car(Xs), "-")))
    end.

%% Builtin handler for - supporting unary integer negation and variadic integer or f64 subtraction.
xae_b_sub(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xae_raise("Arity mismatch");
        false ->
            A0 = al_car(Args),
            case al_null(al_cdr(Args)) of
                true -> (0 - xae_expect_int(A0, "-"));
                false -> case (is_float(A0) andalso is_float(al_car(al_cdr(Args)))) of
                    true -> xae_f64_sub_loop(al_cdr(al_cdr(Args)), (A0 - al_car(al_cdr(Args))));
                    false -> xae_sub_loop(al_cdr(Args), xae_expect_int(A0, "-"))
                end
            end
    end.

%% Accumulates variadic integer multiplication while type-checking each operand.
xae_mul_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_mul_loop(al_cdr(Xs), (Acc * xae_expect_int(al_car(Xs), "*")))
    end.

%% Accumulates variadic f64 multiplication after binary float dispatch.
xae_f64_mul_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_f64_mul_loop(al_cdr(Xs), (Acc * xae_expect_f64(al_car(Xs), "*")))
    end.

%% Builtin handler for * supporting 0-arg identity, arbitrary-precision ints, and 2+-arg f64 products.
xae_b_mul(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> 1;
        false -> case al_null(al_cdr(Args)) of
            true -> xae_expect_int(al_car(Args), "*");
            false -> case (is_float(al_car(Args)) andalso is_float(al_car(al_cdr(Args)))) of
                true -> xae_f64_mul_loop(al_cdr(al_cdr(Args)), (al_car(Args) * al_car(al_cdr(Args))));
                false -> xae_mul_loop(Args, 1)
            end
        end
    end.

%% Builtin handler for / dispatching f64 division vs exact integer division with zero-divisor error.
xae_b_div(Args, Genv) ->
    xae_arity2(Args, "/"),
    case (is_float(al_car(Args)) andalso is_float(al_car(al_cdr(Args)))) of
        true -> (al_car(Args) / al_car(al_cdr(Args)));
        false ->
            A = xae_expect_int(al_car(Args), "/"),
            B = xae_expect_int(al_car(al_cdr(Args)), "/"),
            case (B == 0) of
                true -> xae_raise("Division by zero");
                false -> al_div(A, B)
            end
    end.

%% Builtin handler for mod enforcing integer operands and raising Division by zero on 0 divisor.
xae_b_mod(Args, Genv) ->
    xae_arity2(Args, "mod"),
    A = xae_expect_int(al_car(Args), "mod"),
    B = xae_expect_int(al_car(al_cdr(Args)), "mod"),
    case (B == 0) of
        true -> xae_raise("Division by zero");
        false -> al_mod(A, B)
    end.

%% Defines a comparator that uses IEEE semantics for two f64s and integer guards otherwise.
% @macro
xae_def_b_num_cmp(Fname, Bname, IntOp, F64Op) ->
    [def, Fname, ['args#', 'genv#'], ['xae-arity2', 'args#', Bname], ['let', [['a#', [car, 'args#']], ['b#', [cadr, 'args#']]], ['if', ['and', [f64p, 'a#'], [f64p, 'b#']], [F64Op, 'a#', 'b#'], [IntOp, ['xae-expect-int', 'a#', Bname], ['xae-expect-int', 'b#', Bname]]]]].

%% Builtin handler for string-append using compiler-parity >1030-arg diagnostics and bytes-concat.
xae_b_string_append(Args, Genv) ->
    case al_truthy(xae_len_gt_p(Args, 1030)) of
        true -> xae_check_str_list_long(Args);
        false -> xae_check_str_list(Args, "string-append")
    end,
    bytes_concat(Args).

%% Builtin handler for zero-copy bytes-sha256-slice(hdr, data, off, len) matching compiled runtime checks.
xae_b_bytes_sha256_slice(Args, Genv) ->
    case (not (al_len(Args) =:= 4)) of
        true -> xae_raise("bytes-sha256-slice expects 4 arguments");
        false -> nil
    end,
    Hdr = al_nth(0, Args),
    Data = al_nth(1, Args),
    Off = al_nth(2, Args),
    Slen = al_nth(3, Args),
    case (not (is_list(Hdr) andalso is_list(Data))) of
        true -> xae_raise("Runtime type error: bytes-sha256-slice expects str");
        false -> nil
    end,
    case (not (al_truthy(fixnump(Off)) andalso al_truthy(fixnump(Slen)))) of
        true -> xae_raise("Runtime type error: bytes-sha256-slice expects i64");
        false -> nil
    end,
    bytes_sha256_slice(Hdr, Data, Off, Slen).

%% Builtin handler for symbol-to-string mapping nil to "nil" and rejecting non-symbols with Runtime type error.
xae_b_symbol_to_string(Args, Genv) ->
    X = xae_arity1(Args, "symbol-to-string"),
    case (X =:= nil orelse X =:= []) of
        true -> "nil";
        false -> case is_atom(X) of
            true -> al_str(X);
            false -> xae_raise("Runtime type error")
        end
    end.

%% Builtin handler for string-eq-at returning nil for negative or BigInt offsets instead of trapping.
xae_b_string_eq_at(Args, Genv) ->
    xae_arity3(Args, "string-eq-at"),
    S = xae_expect_str(al_car(Args), "string-eq-at"),
    Pat = xae_expect_str(al_nth(2, Args), "string-eq-at"),
    Off = xae_expect_int(al_car(al_cdr(Args)), "string-eq-at"),
    case ((Off < 0) orelse (not al_truthy(xae_fix61p(Off)))) of
        true -> nil;
        false -> string_eq_at(S, Off, Pat)
    end.

%% Builtin handler for string-find rejecting BigInt start indices and clamping negative starts to 0.
xae_b_string_find(Args, Genv) ->
    xae_arity3(Args, "string-find"),
    S = xae_expect_str(al_car(Args), "string-find"),
    Pat = xae_expect_str(al_car(al_cdr(Args)), "string-find"),
    St = xae_expect_idx(al_nth(2, Args), "string-find"),
    Rst = case (St < 0) of
        true -> 0;
        false -> St
    end,
    string_find(S, Pat, Rst).

%% Validates a proper list of strings for string-join and bytes-concat with compiler-parity errors.
xae_check_join_list(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case is_list(al_car(Xs)) of
                true -> xae_check_join_list(al_cdr(Xs));
                false -> xae_raise("Expected string")
            end;
            false -> xae_raise("Expected pair")
        end
    end.

%% Builtin handler for string-join checking separator and string-list types before delegating natively.
xae_b_string_join(Args, Genv) ->
    xae_arity2(Args, "string-join"),
    Xs = al_car(Args),
    Sep = al_car(al_cdr(Args)),
    case (not is_list(Sep)) of
        true -> xae_raise("Expected string");
        false ->
            xae_check_join_list(Xs),
            string_join(Xs, Sep)
    end.

%% Delegate span validation and copy-on-write to the native shared append.
% local
% -spec xae_b_strbuf_push_slice(list(any()), any()) -> strbuf().
xae_b_strbuf_push_slice(Args, Genv) ->
    xae_arity4(Args, "strbuf-push-slice!"),
    strbuf_push_slice_bang(al_car(Args), al_car(al_cdr(Args)), al_nth(2, Args), al_nth(3, Args)).

%% Builtin handler for funcall enforcing >=1 argument and tail-applying the target callable.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_funcall(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xae_raise_arity_min("funcall", 1, 0);
        false -> xae_apply_tail(al_car(Args), al_cdr(Args), Genv)
    end.

%% Builtin handler for apply flattening prefix args with the final list under the 1030-arg limit.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_apply(Args, Genv) ->
    case ((Args =:= nil orelse Args =:= []) orelse al_null(al_cdr(Args))) of
        true -> xae_raise_arity_min("apply", 2, xae_proper_list_len_loop(Args, 0));
        false -> xae_apply_tail(al_car(Args), xae_flatten_apply_args(al_car(Args), al_cdr(Args), nil, 0), Genv)
    end.

%% Builtin handler for read-file verifying file existence via sys-stat before reading bytes.
% !caps: !fs-ro
xae_b_read_file(Args, Genv) ->
    P = xae_expect_str(xae_arity1(Args, "read-file"), "read-file"),
    case al_null(sys_stat(P)) of
        true -> xae_raise(("read-file failed: " ++ P));
        false -> read_file(P)
    end.

%% Builtin handler for parse-lisp wrapping reader errors via xae-raise-nonl for compiled xa-try parity.
xae_b_parse_lisp(Args, Genv) ->
    Src = xae_expect_str(xae_arity1(Args, "parse-lisp"), "parse-lisp"),
    Res = try
        al_cons('xae-ok-sentinel', xae_parse_lisp(Src))
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_cdr(Res);
        false -> xae_raise_nonl(xae_err_text(al_cdr(Res)))
    end.

%% Builtin handler for pure try-parse-lisp returning #(ok forms) or #(err msg) without !try.
xae_b_try_parse_lisp(Args, Genv) ->
    Src = xae_expect_str(xae_arity1(Args, "try-parse-lisp"), "try-parse-lisp"),
    Res = try
        al_cons('xae-ok-sentinel', xae_parse_lisp(Src))
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= 'xae-ok-sentinel')) of
        true -> al_vec([ok, al_cdr(Res)]);
        false -> al_vec([err, xae_err_text(al_cdr(Res))])
    end.

%% Private stdlib twin of `try-parse-lisp` (reserved by the compiler; lib/result.aln's parse-lisp-result calls it).
xae_b_xa_std_parse_lisp_try(Args, Genv) ->
    xae_b_try_parse_lisp(Args, Genv).

%% Formats print/print-err/error arguments space-separated (strings unquoted) and tracks the last value.
xae_fmt_print_items(Args, Acc, Last) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(string_join(lists:reverse(Acc), " "), Last);
        false ->
            X = al_car(Args),
            S = case is_list(X) of
                true -> X;
                false -> xae_format_sexp(X)
            end,
            xae_fmt_print_items(al_cdr(Args), al_cons(S, Acc), X)
    end.

%% Builtin handler for print writing space-separated formatted args to stdout and returning the last value.
% !caps: !io
xae_b_print(Args, Genv) ->
    Res = xae_fmt_print_items(Args, nil, nil),
    print(al_car(Res)),
    al_cdr(Res).

%% Builtin handler for print-err writing space-separated formatted args to stderr and returning the last value.
% !caps: !io
xae_b_print_err(Args, Genv) ->
    Res = xae_fmt_print_items(Args, nil, nil),
    print_err(al_car(Res)),
    al_cdr(Res).

%% Builtin handler for user (error ...) raising a no-trailing-newline error matching compiled runtime output: every
%% argument joined by spaces (strings verbatim), or "error" when called with no arguments.
xae_b_error(Args, Genv) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> xae_raise_nonl("error");
        false ->
            Res = xae_fmt_print_items(Args, nil, nil),
            xae_raise_nonl(al_car(Res))
    end.

%% Builtin handler for vec constructing an immutable vector from arbitrary evaluated arguments.
xae_b_vec(Args, Genv) ->
    al_apply(vec, Args).

%% Returns the visible element count of a plain boxed vec or genuine raw-struct wrapper.
% -spec xae_vec_len_val(list()) -> integer().
xae_vec_len_val(V) ->
    al_len(xae_vec_unwrap(V)).

%% Reads slot idx from a plain boxed vec or genuine raw-struct wrapper.
% -spec xae_vec_ref_val(list(), integer()) -> any().
xae_vec_ref_val(V, Idx) ->
    al_at(xae_vec_unwrap(V), Idx).

%% Builtin handler for vec-set matching AOT raw-struct preservation on representable field writes and widening to boxed vec otherwise.
xae_b_vec_set(Args, Genv) ->
    xae_arity3(Args, "vec-set"),
    V = xae_expect_vec(al_car(Args), "vec-set"),
    Idx = xae_expect_cidx(al_car(al_cdr(Args)), "vec-set"),
    Val = al_nth(2, Args),
    IsRaw = xae_raw_struct_p(V),
    Iv = case al_truthy(IsRaw) of
        true -> xae_raw_struct_inner(V);
        false -> V
    end,
    Ridx = xae_checked_relative_index(Idx, al_len(Iv), nil),
    Nv = al_put(Iv, Ridx, Val),
    case al_truthy(IsRaw) of
        true ->
            Rk = xae_raw_struct_rkind(V),
            case ((Ridx > 0) andalso
                (((Rk =:= 'raw-i64') andalso al_truthy(xae_fix64p(Val))) orelse
                    ((Rk =:= 'raw-f64') andalso is_float(Val)))) of
                true -> xae_make_raw_struct(Rk, Nv);
                false -> Nv
            end;
        false -> Nv
    end.

%% Shares the certified HAMT lookup between direct and first-class calls.
%% Uncertified programs can receive opaque raw keys even without a local raw type declaration.
% local
% -spec xae_map_get_mode(any(), any(), list()) -> any().
xae_map_get_mode(M, K, Genv) ->
    Checked = xae_expect_map(M, "map-get"),
    Plain = xae_genv_plain_maps_p(Genv),
    case (al_truthy(Plain) andalso (not al_truthy(xae_nan_map_p(Checked)))) of
        true -> al_map_get_or(Checked, K, nil);
        false -> xae_map_get_eq(Checked, K, nil, Plain)
    end.

%% Validates map-get arity before routing to the shared mode-aware key lookup.
xae_b_map_get(Args, Genv) ->
    xae_arity2(Args, "map-get"),
    xae_map_get_mode(al_car(Args), al_car(al_cdr(Args)), Genv).

%% Preserves special key representation while allowing certified plain maps to use native HAMT updates.
% local
% -spec xae_b_map_put(any(), list()) -> any().
xae_b_map_put(Args, Genv) ->
    xae_arity3(Args, "map-put"),
    xae_map_put_eq(
        xae_expect_map(al_car(Args), "map-put"),
        al_car(al_cdr(Args)),
        al_nth(2, Args),
        xae_genv_plain_maps_p(Genv)
    ).

%% Deletes a key, retaining NaN-key behavior and raw-key equivalence when applicable.
% local
% -spec xae_b_map_del(any(), list()) -> any().
xae_b_map_del(Args, Genv) ->
    xae_arity2(Args, "map-del"),
    xae_map_del_eq(
        xae_expect_map(al_car(Args), "map-del"),
        al_car(al_cdr(Args)),
        xae_genv_plain_maps_p(Genv)
    ).

%% Distinguishes a stored nil from a missing key in either map representation.
% local
% -spec xae_b_map_has(any(), list()) -> boolean().
xae_b_map_has(Args, Genv) ->
    xae_arity2(Args, "map-has"),
    xae_map_has_eq(
        xae_expect_map(al_car(Args), "map-has"),
        al_car(al_cdr(Args)),
        xae_genv_plain_maps_p(Genv)
    ).

%% Tests whether a key value contains any nested raw-struct wrapper (DAG-safe via an eq-identity table).
% -spec xae_val_has_raw_loop(list(any()), map()) -> boolean().
xae_val_has_raw_loop(Stk, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xae_raw_struct_p(Item)) of
                true -> true;
                false -> case ((is_list(Item) andalso Item =/= []) orelse
                    (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                    is_map(Item)) of
                    true -> case al_truthy(xae_eqt_has(Seen, Item)) of
                        true -> xae_val_has_raw_loop(Rem, Seen);
                        false ->
                            Ns = xae_eqt_add(Seen, Item),
                            case al_truthy(xae_nan_map_p(Item)) of
                                true -> Base = xae_nan_map_base(Item),
                                S1 = xae_push_entries_work(xae_nan_map_entries(Item), Rem),
                                S2 = xae_push_map_work(Base, maps:keys(Base), S1),
                                xae_val_has_raw_loop(S2, Ns);
                                false -> case (is_list(Item) andalso Item =/= []) of
                                    true -> xae_val_has_raw_loop([al_car(Item) | al_cons(al_cdr(Item), Rem)], Ns);
                                    false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                        true -> xae_val_has_raw_loop(xae_push_vec_work(Item, al_wrap((al_len(Item) - 1)), Rem), Ns);
                                        false -> xae_val_has_raw_loop(xae_push_map_work(Item, maps:keys(Item), Rem), Ns)
                                    end
                                end
                            end
                    end;
                    false -> xae_val_has_raw_loop(Rem, Seen)
                end
            end
    end.

%% Recursively unwraps raw-struct wrappers inside a vector for canonical map-keys sorting (DAG-safe).
% -spec xae_unwrap_raw_vec(list(), integer(), integer(), list(any()), map()) -> any().
xae_unwrap_raw_vec(V, I, N, Acc, Memo) ->
    case (I >= N) of
        true -> {values, al_apply(vec, lists:reverse(Acc)), Memo};
        false ->
            {values, Ue, M1} = xae_unwrap_raw_go(al_at(V, I), Memo),
            xae_unwrap_raw_vec(V, al_wrap((I + 1)), N, al_cons(Ue, Acc), M1)
    end.

%% Recursively unwraps raw-struct wrappers inside a host map for canonical map-keys sorting (DAG-safe).
% -spec xae_unwrap_raw_map(map(), list(any()), map(), map()) -> any().
xae_unwrap_raw_map(M, Ks, Acc, Memo) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Acc, Memo};
        false ->
            K = al_car(Ks),
            {values, Uk, M1} = xae_unwrap_raw_go(K, Memo),
            {values, Uv, M2} = xae_unwrap_raw_go(maps:get(K, M, nil), M1),
            xae_unwrap_raw_map(M, al_cdr(Ks), al_put(Acc, Uk, Uv), M2)
    end.

%% Inserts unwrapped (key . val) entries from a nan-map into a host map for canonical map-keys sorting.
% -spec xae_unwrap_raw_entries(list(any()), map(), map()) -> any().
xae_unwrap_raw_entries(Entries, Acc, Memo) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> {values, Acc, Memo};
        false ->
            E = al_car(Entries),
            {values, Uk, M1} = xae_unwrap_raw_go(al_car(E), Memo),
            {values, Uv, M2} = xae_unwrap_raw_go(al_cdr(E), M1),
            xae_unwrap_raw_entries(al_cdr(Entries), al_put(Acc, Uk, Uv), M2)
    end.

%% Recursively unwraps raw-struct and nan-map wrappers into plain host containers for sort comparison,
%% memoizing by pointer identity in an eq-identity table so shared DAG nodes are rebuilt exactly once.
% -spec xae_unwrap_raw_go(any(), map()) -> any().
xae_unwrap_raw_go(V, Memo) ->
    case (not ((is_list(V) andalso V =/= []) orelse
        (is_tuple(V) andalso element(1, V) =:= al_vec) orelse
        is_map(V))) of
        true -> {values, V, Memo};
        false ->
            Hit = xae_eqt_get(Memo, V),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> {values, al_cdr(Hit), Memo};
                false ->
                    {values, Res, M1} = case al_truthy(xae_raw_struct_p(V)) of
                        true -> xae_unwrap_raw_go(xae_raw_struct_inner(V), Memo);
                        false -> case al_truthy(xae_nan_map_p(V)) of
                            true -> Base = xae_nan_map_base(V),
                            {values, Ub, M0} = xae_unwrap_raw_map(Base, maps:keys(Base), #{}, Memo),
                            xae_unwrap_raw_entries(xae_nan_map_entries(V), Ub, M0);
                            false -> case (is_list(V) andalso V =/= []) of
                                true -> {values, Ua, M0_1} = xae_unwrap_raw_go(al_car(V), Memo),
                                {values, Ud, Ma} = xae_unwrap_raw_go(al_cdr(V), M0_1),
                                {values, case ((Ua =:= al_car(V)) andalso (Ud =:= al_cdr(V))) of
    true -> V;
    false -> al_cons(Ua, Ud)
end, Ma};
                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                    true -> xae_unwrap_raw_vec(V, 0, al_len(V), nil, Memo);
                                    false -> xae_unwrap_raw_map(V, maps:keys(V), #{}, Memo)
                                end
                            end
                        end
                    end,
                    {values, Res, xae_eqt_put(M1, V, Res)}
            end
    end.

%% Recursively unwraps raw-struct wrappers to their inner boxed vectors for canonical sort comparison only.
xae_unwrap_raw_deep(V) ->
    {values, Res, _M} = xae_unwrap_raw_go(V, xae_eqt_new()),
    Res.

%% Decorates each key with (xa-std-deco (xae-unwrap-raw-deep k)) while retaining original key identity.
% -spec xae_deco_keys_loop(list(any()), list(any())) -> list(any()).
xae_deco_keys_loop(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xae_deco_keys_loop(al_cdr(Ks), al_cons(al_cons(xa_std_deco(xae_unwrap_raw_deep(K)), K), Acc))
    end.

%% Merges two ascending decorated-key runs using xa-std-dcmp on their unwrapped sort decorations.
% -spec xae_raw_ms_merge(list(any()), list(any()), list(any())) -> list(any()).
xae_raw_ms_merge(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> (lists:reverse(Acc) ++ B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> (lists:reverse(Acc) ++ A);
            false -> case (xa_std_dcmp(al_car(al_car(A)), al_car(al_car(B))) =< 0) of
                true -> xae_raw_ms_merge(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xae_raw_ms_merge(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Performs one bottom-up merge pass over decorated-key runs.
% -spec xae_raw_ms_pass(list(any()), list(any())) -> list(any()).
xae_raw_ms_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xae_raw_ms_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xae_raw_ms_merge(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Iterates bottom-up merge passes until one sorted run remains, returning the original keys.
% -spec xae_raw_ms_loop(list(any())) -> list(any()).
xae_raw_ms_loop(Runs) ->
    case al_null(al_cdr(Runs)) of
        true -> xae_raw_undeco(al_car(Runs), nil);
        false -> xae_raw_ms_loop(xae_raw_ms_pass(Runs, nil))
    end.

%% Strips sort decorations from a sorted (deco . orig-key) list while preserving original key order.
% -spec xae_raw_undeco(list(any()), list(any())) -> list(any()).
xae_raw_undeco(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_raw_undeco(al_cdr(Xs), al_cons(al_cdr(al_car(Xs)), Acc))
    end.

%% Wraps each decorated entry as a singleton run for bottom-up merge sort.
% -spec xae_raw_singles(list(any()), list(any())) -> list(any()).
xae_raw_singles(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_raw_singles(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Prepends entry keys from a nan-map entry list onto an existing key list.
% -spec xae_prepend_entry_keys(list(any()), list(any())) -> list(any()).
xae_prepend_entry_keys(Entries, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Acc;
        false -> xae_prepend_entry_keys(al_cdr(Entries), al_cons(al_car(al_car(Entries)), Acc))
    end.

%% Returns map keys in canonical AOT order, handling nan-maps and sorting raw-struct keys by unwrapped vector form.
% -spec xae_map_keys(any(), boolean()) -> list(any()).
xae_map_keys(M, Plain) ->
    case al_truthy(xae_nan_map_p(M)) of
        true ->
            Ks = xae_prepend_entry_keys(xae_nan_map_entries(M), maps:keys(xae_nan_map_base(M))),
            case ((Ks =:= nil orelse Ks =:= []) orelse al_null(al_cdr(Ks))) of
                true -> Ks;
                false -> xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(Ks, nil), nil))
            end;
        false ->
            Ks_1 = maps:keys(M),
            case (al_truthy(Plain) orelse
                (Ks_1 =:= nil orelse Ks_1 =:= []) orelse
                al_null(al_cdr(Ks_1)) orelse
                (not al_truthy(xae_val_has_raw_loop(Ks_1, xae_eqt_new())))) of
                true -> Ks_1;
                false -> xae_raw_ms_loop(xae_raw_singles(xae_deco_keys_loop(Ks_1, nil), nil))
            end
    end.

%% Returns native canonical keys directly if no raw wrapper can change their order.
% local
% -spec xae_b_map_keys(any(), list()) -> list(any()).
xae_b_map_keys(Args, Genv) ->
    xae_map_keys(xae_expect_map(xae_arity1(Args, "map-keys"), "map-keys"), xae_genv_plain_maps_p(Genv)).

%% Builtin handler for bytes-concat validating a proper list of byte strings before concatenating.
xae_b_bytes_concat(Args, Genv) ->
    Xs = xae_arity1(Args, "bytes-concat"),
    xae_check_join_list(Xs),
    bytes_concat(Xs).

%% Check byte offsets before inspecting the patch value, matching native type and bounds errors.
xae_b_bytes_patch_u32(Args, Genv) ->
    xae_arity3(Args, "bytes-patch-u32"),
    S = xae_expect_str(al_car(Args), "bytes-patch-u32"),
    Off = al_car(al_cdr(Args)),
    case ((not (is_number(Off) andalso al_truthy(xae_fix61p(Off)))) orelse
        (Off < 0) orelse
        ((Off + 4) > al_len(S))) of
        true -> xae_raise("Index out of bounds");
        false -> bytes_patch_u32(S, Off, al_mod(xae_expect_int(al_nth(2, Args), "bytes-patch-u32"), 4294967296))
    end.

%% Builtin handler for fx- supporting both unary negation and binary 61-bit fixnum subtraction.
xae_b_fx_sub(Args, Genv) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true -> al_wrap((-(xae_expect_idx(al_car(Args), "fx-"))));
        false -> case ((is_list(Args) andalso Args =/= []) andalso
            al_pairp(al_cdr(Args)) andalso
            al_null(al_cdr(al_cdr(Args)))) of
            true -> al_wrap((xae_expect_idx(al_car(Args), "fx-") - xae_expect_idx(al_car(al_cdr(Args)), "fx-")));
            false -> xae_raise("Arity mismatch")
        end
    end.

%% Defines a fixnum division operation that validates both types before testing for zero.
% @macro
xae_def_b_fx_divisor(Fname, Bname, Op) ->
    [def, Fname, ['args#', 'genv#'], ['xae-arity2', 'args#', Bname], ['let', [['a#', ['xae-expect-idx', [car, 'args#'], Bname]], ['b#', ['xae-expect-idx', [cadr, 'args#'], Bname]]], ['if', ['fx=', 'b#', 0], ['xae-raise', "Division by zero"], [Op, 'a#', 'b#']]]].

%% Raises spawn's argument-list error with the improper tail's type, as both compiled runtimes report it (like apply).
xae_check_spawn_args(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_check_spawn_args(al_cdr(Xs));
            false -> xae_raise(("spawn: expected proper list, got " ++ xae_type_name(Xs)))
        end
    end.

%% Builtin handler for spawn snapshotting callable and genv to launch a real OS-thread actor running xae-actor-entry.
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_b_spawn(Args, Genv) ->
    xae_arity2(Args, "spawn"),
    Fn = al_car(Args),
    AList = al_car(al_cdr(Args)),
    case ((not al_truthy(functionp(Fn))) orelse al_truthy(xae_futurep(Fn))) of
        true -> xae_raise("Not callable");
        false ->
            xae_check_spawn_args(AList),
            xae_check_pure(AList, "spawn"),
            FnSnap = xae_snap_fn(Fn),
            GenvSnap = xae_snap_genv(Genv),
            spawn(fun() -> xae_actor_entry(FnSnap, xae_wire_pack(AList), GenvSnap, self()) end)
    end.

%% Builtin handler for make-pid validating unsigned 32-bit node and local actor ids before constructing a pid.
% !caps: !net
xae_b_make_pid(Args, Genv) ->
    xae_arity2(Args, "make-pid"),
    Nid = al_car(Args),
    Lid = al_car(al_cdr(Args)),
    case ((not is_number(Nid)) orelse
        (not is_number(Lid)) orelse
        (Nid < 0) orelse
        (Lid < 0) orelse
        (Nid > 4294967295) orelse
        (Lid > 4294967295)) of
        true -> xae_raise("make-pid expects node and local ids in 0..4294967295");
        false -> make_pid(Nid, Lid)
    end.

%% Builtin handler for send enforcing pure payload immutability and connected-peer checks for remote nodes. Node 0 is
%% the runtime's local alias (pids minted before node-listen keep it), so it never needs a connected peer.
% !caps: !actors
xae_b_send(Args, Genv) ->
    xae_arity2(Args, "send"),
    Pid = xae_expect_pid(al_car(Args), "send"),
    Msg = al_car(al_cdr(Args)),
    xae_check_pure(Msg, "send"),
    case (not al_truthy(xae_genv_is_child(Genv))) of
        true ->
            Tnid = xae_pid_node_id(Pid),
            Lnid = xae_pid_node_id(self()),
            case ((not (Tnid == Lnid)) andalso
                (not (Tnid == 0)) andalso
                (not maps:is_key(Tnid, xae_genv_peers(Genv)))) of
                true -> xae_raise(("send: remote node " ++ al_str(Tnid) ++ " is not connected"));
                false -> nil
            end;
        false -> nil
    end,
    (Pid ! xae_wire_pack(Msg)).

%% Builtin handler for recv pulling from the selective-receive stash or blocking on the actor mailbox.
% !caps: !actors
xae_b_recv(Args, Genv) ->
    xae_arity0(Args, "recv"),
    xae_recv_loop(Genv).

%% Builtin handler for recv-timeout rejecting BigInt timeouts and draining the stash before waiting.
% !caps: !actors
xae_b_recv_timeout(Args, Genv) ->
    Ms = xae_expect_int(xae_arity1(Args, "recv-timeout"), "recv-timeout"),
    case al_truthy(xae_fix61p(Ms)) of
        true -> xae_recv_timeout_loop(Ms, Genv);
        false -> xae_raise("Expected integer")
    end.

%% Security: the interpreter delegates to the host runtime's node-listen / node-connect, so it speaks the identical
%% authenticated transport: 127.0.0.1-only bind (opt-in ALIEN_NODE_BIND), mandatory env ALIEN_NODE_COOKIE (>= 16 bytes)
%% and the mutual HMAC-SHA256 challenge-response handshake (the cookie never crosses the wire) before any frame
%% (see src/xa_air_rt_w2_par.aln); sha256 / hmac-sha256 are the same host builtins.
% !caps: !net
xae_b_node_listen(Args, Genv) ->
    xae_arity2(Args, "node-listen"),
    Nid = xae_expect_int(al_car(Args), "node-listen"),
    Port = xae_expect_int(al_car(al_cdr(Args)), "node-listen"),
    case ((Nid < 0) orelse (Port < 0) orelse (Port > 65535)) of
        true -> xae_raise("node-listen expects valid node-id and port 0..65535");
        false ->
            R = node_listen(Nid, Port),
            {values, R, xae_genv_with_node(Genv, Nid)}
    end.

%% Builtin handler for node-connect validating peer id/port, opening authenticated TCP link, and recording peer in genv.
% !caps: !net
xae_b_node_connect(Args, Genv) ->
    xae_arity3(Args, "node-connect"),
    Peer = xae_expect_int(al_car(Args), "node-connect"),
    Host = xae_expect_str(al_car(al_cdr(Args)), "node-connect"),
    Port = xae_expect_int(al_nth(2, Args), "node-connect"),
    case ((Peer < 0) orelse (Port =< 0) orelse (Port > 65535)) of
        true -> xae_raise("node-connect expects valid peer-node-id and port 1..65535");
        false ->
            R = node_connect(Peer, Host, Port),
            {values, R, xae_genv_with_peers(Genv, al_put(xae_genv_peers(Genv), Peer, true))}
    end.

%% Checks whether an ASCII byte code is a valid leading identifier character (A-Z, a-z, _).
xae_mod_alpha_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122)) orelse (C =:= 95)).

%% Checks whether an ASCII byte code is valid inside a module/alias segment (alphanumeric, _, -).
xae_mod_rest_p(C) ->
    case xae_mod_alpha_p(C) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (((C >= 48) andalso (C =< 57)) orelse (C =:= 45))
    end.

%% Scans remaining bytes of a module alias segment to ensure all match xae-mod-rest-p.
xae_mod_valid_seg_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(xae_mod_rest_p(al_at(S, I))) of
            true -> xae_mod_valid_seg_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Validates a single 1..64 char module alias identifier starting with an ASCII letter or underscore.
xae_mod_valid_seg_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            case al_truthy(xae_mod_alpha_p(al_at(S, 0))) of
                                true ->
                                    xae_mod_valid_seg_loop(S, 1, al_len(S));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates dot-separated module path segments (at most 8 segments, each starting with alpha/_).
xae_mod_valid_name_loop(S, I, N, Dotstart, SegCnt) ->
    case (I >= N) of
        true -> ((I > Dotstart) andalso (SegCnt =< 8));
        false ->
            C = al_at(S, I),
            case (C =:= 46) of
                true -> case ((I =:= Dotstart) orelse (SegCnt >= 8)) of
                    true -> nil;
                    false -> xae_mod_valid_name_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_wrap((SegCnt + 1)))
                end;
                false -> case (I =:= Dotstart) of
                    true -> case al_truthy(xae_mod_alpha_p(C)) of
                        true -> xae_mod_valid_name_loop(S, al_wrap((I + 1)), N, Dotstart, SegCnt);
                        false -> nil
                    end;
                    false -> case al_truthy(xae_mod_rest_p(C)) of
                        true -> xae_mod_valid_name_loop(S, al_wrap((I + 1)), N, Dotstart, SegCnt);
                        false -> nil
                    end
                end
            end
    end.

%% Validates a dotted module name (1..64 bytes, 1..8 valid segments) for AOT module parity.
xae_mod_valid_name_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) >= 1) of
                true ->
                    case (al_len(S) =< 64) of
                        true ->
                            xae_mod_valid_name_loop(S, 0, al_len(S), 0, 1);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Finds the byte index of the rightmost '/' in a string, or -1 if unqualified.
% -spec xae_mod_last_slash(string(), integer(), integer()) -> integer().
xae_mod_last_slash(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xae_mod_last_slash(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Base name of a possibly module-qualified lowercase name: everything after the last `/`. A trait declared
%% inside `(module m ...)` is named `m/Ord` and its methods `m/cmp`, while the one method they describe, and
%% every generated helper name derived from it, keeps the base name `cmp`.
% -spec xae_base_name(string()) -> string().
xae_base_name(Nm) ->
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case (Sl < 0) of
        true -> Nm;
        false -> al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm))
    end.

%% Module a qualified lowercase name belongs to, or nil for an unqualified one.
% -spec xae_name_mod(string()) -> any().
xae_name_mod(Nm) ->
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case (Sl =< 0) of
        true -> nil;
        false -> al_sub(Nm, 0, Sl)
    end.

%% Tests whether a declared trait or trait-method name is a plain name, or the `mod/name` form module flattening
%% gives a declaration written inside `(module ...)`: a valid module name, one `/`, and a non-empty base name.
% -spec xae_qual_name_ok_p(string()) -> boolean().
xae_qual_name_ok_p(Nm) ->
    Sl = xae_mod_last_slash(Nm, 0, -1),
    case (al_len(Nm) =:= 0) of
        true -> nil;
        false -> case (Sl < 0) of
            true -> true;
            false -> case ((Sl =:= 0) orelse (Sl =:= al_wrap((al_len(Nm) - 1)))) of
                true -> nil;
                false -> case (string_find(al_sub(Nm, 0, Sl), "/", 0) >= 0) of
                    true -> nil;
                    false -> xae_mod_valid_name_p(al_sub(Nm, 0, Sl))
                end
            end
        end
    end.

%% Fast-path check testing whether a top-level form list contains any module or import declarations.
% -spec xae_mod_has_forms_p(list(any())) -> boolean().
xae_mod_has_forms_p(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") orelse (Hn =:= "import")) of
                        true -> true;
                        false -> xae_mod_has_forms_p(al_cdr(Forms))
                    end;
                false -> xae_mod_has_forms_p(al_cdr(Forms))
            end
    end.

%% Validates a module-local identifier symbol, rejecting any '/' character and returning lowercase text.
% -spec xae_mod_check_no_slash_sym(any(), string()) -> string().
xae_mod_check_no_slash_sym(Sym, What) ->
    case (not is_atom(Sym)) of
        true -> xae_raise(("Module error: expected identifier for " ++ What));
        false ->
            S = al_str(Sym),
            case (string_find(S, "/", 0) >= 0) of
                true -> xae_raise(("Module error: identifier cannot contain '/': " ++ S));
                false -> string:lowercase(S)
            end
    end.

%% Registers generated struct field accessors (S-f) and updaters (S-with-f) in a module's local def table, stopping at
%% an improper tail so the expanded struct's field validator reports it (as the compiler does).
% -spec xae_mod_add_struct_defs(string(), any(), xae_str_set()) -> xae_str_set().
xae_mod_add_struct_defs(Nstr, Fields, Defmap) ->
    case (not (is_list(Fields) andalso Fields =/= [])) of
        true -> Defmap;
        false -> F0 = al_car(Fields),
        Fsym = case (is_list(F0) andalso F0 =/= []) of
            true -> al_car(F0);
            false -> F0
        end,
        Fnm = string:lowercase(al_str(Fsym)),
        D1 = al_put(Defmap, (Nstr ++ "-" ++ Fnm), true),
        D2 = al_put(D1, (Nstr ++ "-with-" ++ Fnm), true),
        xae_mod_add_struct_defs(Nstr, al_cdr(Fields), D2)
    end.

%% Registers generated ADT variant field accessors (V-f) in a module's local def table, stopping at an improper tail
%% so the expanded `data` validator reports it (as the compiler does).
% -spec xae_mod_add_data_var_defs(string(), any(), xae_str_set()) -> xae_str_set().
xae_mod_add_data_var_defs(Vname, Fspecs, Defmap) ->
    case (not (is_list(Fspecs) andalso Fspecs =/= [])) of
        true -> Defmap;
        false -> F0 = al_car(Fspecs),
        Fsym = case (is_list(F0) andalso F0 =/= []) of
            true -> al_car(F0);
            false -> F0
        end,
        Fnm = string:lowercase(al_str(Fsym)),
        xae_mod_add_data_var_defs(Vname, al_cdr(Fspecs), al_put(Defmap, (Vname ++ "-" ++ Fnm), true))
    end.

%% Registers ADT variant constructors, predicates, accessors, and nullary/ctor tags for a module's data decl, rejecting a
%% `/` in a variant or field name (an improper variant list or field list is left to the expanded `data` validator,
%% matching the compiler).
% -spec xae_mod_add_data_vars(string(), any(), xae_str_set(), #{string() => atom()}) -> {xae_str_set(), #{string() => atom()}}.
xae_mod_add_data_vars(Tname, Vars, Defmap, Adtset) ->
    case (not (is_list(Vars) andalso Vars =/= [])) of
        true -> al_cons(Defmap, Adtset);
        false -> V = al_car(Vars),
        Vsym = case is_atom(V) of
            true -> V;
            false -> case (is_list(V) andalso V =/= []) of
                true -> al_car(V);
                false -> nil
            end
        end,
        Vn = xae_mod_check_no_slash_sym(Vsym, ("variant of " ++ Tname)),
        Fspecs = case is_atom(V) of
            true -> nil;
            false -> al_cdr(V)
        end,
        _Fchk = xae_mod_chk_no_slash_names(Fspecs),
        D1 = al_put(al_put(Defmap, Vn, true), (Vn ++ "-p"), true),
        D2 = xae_mod_add_data_var_defs(Vn, Fspecs, D1),
        A1 = al_put(Adtset, Vn, case (Fspecs =:= nil orelse Fspecs =:= []) of
    true -> nullary;
    false -> ctor
end),
        xae_mod_add_data_vars(Tname, al_cdr(Vars), D2, A1)
    end.

%% Collects validated lowercase symbol names from an (export ...) form inside a module body.
% -spec xae_mod_add_exports_loop(list(any()), string(), xae_str_list()) -> xae_str_list().
xae_mod_add_exports_loop(Syms, Mname, Exps) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Exps;
        false ->
            Nm = xae_mod_check_no_slash_sym(al_car(Syms), ("export in module " ++ Mname)),
            xae_mod_add_exports_loop(al_cdr(Syms), Mname, al_cons(Nm, Exps))
    end.

%% Module-pass heuristic distinguishing a typed struct field (f T) from an untyped field name list.
% -spec xae_mod_field_texpr_p(any(), xae_str_set(), xae_str_int_map()) -> boolean().
xae_mod_field_texpr_p(Texpr, Tpset, Typmap) ->
    case al_truthy(xae_known_type_sym_p(Texpr)) of
        true -> true;
        false -> case al_truthy(xae_sym_bang_p(Texpr)) of
            true -> xae_check_bang_type(Texpr),
            true;
            false -> case is_atom(Texpr) of
                true -> Low = string:lowercase(al_str(Texpr)),
                ((string_find(Low, "/", 0) >= 0) orelse maps:is_key(Low, Tpset) orelse maps:is_key(Low, Typmap));
                false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso
                    (xae_proper_list_len_loop(Texpr, 0) >= 0) andalso
                    is_atom(al_car(Texpr))) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Normalizes parenthesized vs flat struct field lists during module definition scanning.
xae_mod_raw_struct_fields(R2, Tpset, Typmap) ->
    case (R2 =:= nil orelse R2 =:= []) of
        true -> nil;
        false -> case (al_null(al_cdr(R2)) andalso (al_null(al_car(R2)) orelse al_pairp(al_car(R2)))) of
            true -> F0 = al_car(R2),
            case (F0 =:= nil orelse F0 =:= []) of
                true -> nil;
                false -> case (is_atom(al_car(F0)) andalso
                    al_pairp(al_cdr(F0)) andalso
                    al_null(al_cdr(al_cdr(F0))) andalso
                    (al_truthy(xae_t21a_ntbase_p(al_car(al_cdr(F0)))) orelse
                        al_truthy(xae_mod_field_texpr_p(al_car(al_cdr(F0)), Tpset, Typmap)))) of
                    true -> [F0];
                    false -> F0
                end
            end;
            false -> R2
        end
    end.

%% Counts elements of a type-parameter list when every element is a symbol, returning -1 otherwise.
% -spec xae_mod_sym_list_len(any(), integer()) -> integer().
xae_mod_sym_list_len(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (not (al_car(Xs) =:= true))) of
            true -> xae_mod_sym_list_len(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Non-throwing parser for a type header (`Name` or `(Name T ...)`) returning `(name . arity)` or nil.
xae_mod_try_type_hdr(Hdr) ->
    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= [])) andalso (not (Hdr =:= true))) of
        true -> al_cons(string:lowercase(al_str(Hdr)), 0);
        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
            is_atom(al_car(Hdr)) andalso
            (not al_null(al_car(Hdr))) andalso
            (not (al_car(Hdr) =:= true))) of
            true -> N = xae_mod_sym_list_len(al_cdr(Hdr), 0),
            case (N >= 0) of
                true -> al_cons(string:lowercase(al_str(al_car(Hdr))), N);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Non-throwing prescan of declared struct/data/type arities in a module body for cross-module import hints.
xae_mod_prescan_types_safe(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "type")) of
                        true ->
                            Hi = xae_mod_try_type_hdr(al_car(al_cdr(F))),
                            case (Hi =:= nil orelse Hi =:= []) of
                                true -> xae_mod_prescan_types_safe(al_cdr(Body), Acc);
                                false -> xae_mod_prescan_types_safe(al_cdr(Body), al_put(Acc, al_car(Hi), al_cdr(Hi)))
                            end;
                        false -> xae_mod_prescan_types_safe(al_cdr(Body), Acc)
                    end;
                false -> xae_mod_prescan_types_safe(al_cdr(Body), Acc)
            end
    end.

%% Collects raw exported symbol names from one `(export ...)` clause without throwing on malformed items.
xae_mod_prescan_exp_syms(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> case ((is_list(Syms) andalso Syms =/= []) andalso is_atom(al_car(Syms))) of
            true -> xae_mod_prescan_exp_syms(al_cdr(Syms), al_put(Acc, string:lowercase(al_str(al_car(Syms))), true));
            false -> case (is_list(Syms) andalso Syms =/= []) of
                true -> xae_mod_prescan_exp_syms(al_cdr(Syms), Acc);
                false -> Acc
            end
        end
    end.

%% Walks a module body collecting all declared export names into a map set.
xae_mod_prescan_mod_exports(Body, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "export")) of
                true -> xae_mod_prescan_mod_exports(al_cdr(Body), xae_mod_prescan_exp_syms(al_cdr(F), Acc));
                false -> xae_mod_prescan_mod_exports(al_cdr(Body), Acc)
            end
    end.

%% Restricts a module's prescanned type arity map to the type names listed in its `(export ...)` clauses.
xae_mod_filter_exp_types(Ks, Typmap, Expset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case maps:is_key(K, Expset) of
                true -> xae_mod_filter_exp_types(al_cdr(Ks), Typmap, Expset, al_put(Acc, K, maps:get(K, Typmap, nil)));
                false -> xae_mod_filter_exp_types(al_cdr(Ks), Typmap, Expset, Acc)
            end
    end.

%% Pre-indexes every module's exported type names/arities so sibling `(import ...)` forms disambiguate 1-field structs.
xae_mod_prescan_mod_exptyps(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "module") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                al_truthy(xae_proper_list_p(F))) of
                true ->
                    Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                    case (al_truthy(xae_mod_valid_name_p(Mname)) andalso (not maps:is_key(Mname, Acc))) of
                        true ->
                            Body = al_cdr(al_cdr(F)),
                            Typs = xae_mod_prescan_types_safe(Body, #{}),
                            Exps = xae_mod_prescan_mod_exports(Body, #{}),
                            Exptyps = xae_mod_filter_exp_types(maps:keys(Typs), Typs, Exps, #{}),
                            xae_mod_prescan_mod_exptyps(al_cdr(Forms), al_put(Acc, Mname, Exptyps));
                        false -> xae_mod_prescan_mod_exptyps(al_cdr(Forms), Acc)
                    end;
                false -> xae_mod_prescan_mod_exptyps(al_cdr(Forms), Acc)
            end
    end.

%% Non-throwing option scan for `(import mod ...)` returning `#(has-as has-only onlyset)` for field-type hints.
xae_mod_scan_imp_opts(Opts, Hasas, Hasonly, Onlyset) ->
    case (not (is_list(Opts) andalso Opts =/= [])) of
        true -> al_vec([Hasas, Hasonly, Onlyset]);
        false ->
            Kw = al_car(Opts),
            case (not is_atom(Kw)) of
                true -> al_vec([true, nil, #{}]);
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case al_pairp(al_cdr(Opts)) of
                            true -> xae_mod_scan_imp_opts(al_cdr(al_cdr(Opts)), true, Hasonly, Onlyset);
                            false -> al_vec([true, nil, #{}])
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_pairp(al_cdr(Opts)) andalso al_truthy(xae_proper_list_p(al_car(al_cdr(Opts))))) of
                                true ->
                                    xae_mod_scan_imp_opts(
                                        al_cdr(al_cdr(Opts)),
                                        Hasas,
                                        true,
                                        xae_mod_prescan_exp_syms(al_car(al_cdr(Opts)), Onlyset)
                                    );
                                false -> al_vec([true, nil, #{}])
                            end;
                            false -> al_vec([true, nil, #{}])
                        end
                    end
            end
    end.

%% Merges exported types from an unqualified imported module (filtered by `:only` if present) into `acc`.
xae_mod_put_imp_types(Ks, Exptyps, Hasonly, Onlyset, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (al_truthy(Hasonly) andalso (not maps:is_key(K, Onlyset))) of
                true -> xae_mod_put_imp_types(al_cdr(Ks), Exptyps, Hasonly, Onlyset, Acc);
                false ->
                    xae_mod_put_imp_types(
                        al_cdr(Ks),
                        Exptyps,
                        Hasonly,
                        Onlyset,
                        al_put(Acc, K, maps:get(K, Exptyps, nil))
                    )
            end
    end.

%% Updates a module body's field-type map when an unqualified `(import mod ...)` brings exported types in scope.
xae_mod_scan_imp_types(Impform, ModExptyps, FieldTypes) ->
    case (al_truthy(xae_proper_list_p(Impform)) andalso
        al_pairp(al_cdr(Impform)) andalso
        is_atom(al_car(al_cdr(Impform)))) of
        true ->
            Tname = string:lowercase(al_str(al_car(al_cdr(Impform)))),
            case (not maps:is_key(Tname, ModExptyps)) of
                true -> FieldTypes;
                false ->
                    Opts = xae_mod_scan_imp_opts(al_cdr(al_cdr(Impform)), nil, nil, #{}),
                    Hasas = al_at(Opts, 0),
                    Hasonly = al_at(Opts, 1),
                    Onlyset = al_at(Opts, 2),
                    Exptyps = maps:get(Tname, ModExptyps, nil),
                    case al_truthy(Hasas) of
                        true -> FieldTypes;
                        false -> xae_mod_put_imp_types(maps:keys(Exptyps), Exptyps, Hasonly, Onlyset, FieldTypes)
                    end
            end;
        false -> FieldTypes
    end.

%% Prescans type headers so forward declarations and outer types disambiguate one-field structs.
xae_mod_prescan_types(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            F = al_car(Forms),
            Hn = case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true -> string:lowercase(al_str(al_car(F)));
                false -> ""
            end,
            case (Hn =:= "type") of
                true -> Hinfo = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                xae_mod_prescan_types(al_cdr(Forms), al_put(Acc, al_at(Hinfo, 0), al_at(Hinfo, 1)));
                false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data")) of
                    true -> Hinfo_1 = xae_parse_type_hdr(al_car(al_cdr(F)), "Type error"),
                    xae_mod_prescan_types(al_cdr(Forms), al_put(Acc, al_at(Hinfo_1, 0), al_at(Hinfo_1, 1)));
                    false -> xae_mod_prescan_types(al_cdr(Forms), Acc)
                end
            end
    end.

%% Scans a module body to collect exports, local definitions, type arities, and ADT constructors, rejecting nested
%% modules/defvar and a `/` in a definition, type, variant or field name.
xae_mod_scan_body(FieldTypes, ModExptyps, Body, Mname, Exps, Defmap, Typmap, Adtset) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_vec([lists:reverse(Exps), Defmap, Typmap, Adtset]);
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> xae_raise("Module error: nested modules are not allowed");
                        false -> case (Hn =:= "import") of
                            true -> xae_mod_scan_body(
                                xae_mod_scan_imp_types(F, ModExptyps, FieldTypes),
                                ModExptyps,
                                al_cdr(Body),
                                Mname,
                                Exps,
                                Defmap,
                                Typmap,
                                Adtset
                            );
                            false -> case (Hn =:= "export") of
                                true -> case (xae_proper_list_len_loop(F, 0) < 0) of
                                    true -> xae_raise(("Module error: invalid export form in module " ++ Mname));
                                    false ->
                                        xae_mod_scan_body(
                                            FieldTypes,
                                            ModExptyps,
                                            al_cdr(Body),
                                            Mname,
                                            xae_mod_add_exports_loop(al_cdr(F), Mname, Exps),
                                            Defmap,
                                            Typmap,
                                            Adtset
                                        )
                                end;
                                false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                                    true -> case (not al_pairp(al_cdr(F))) of
                                        true -> xae_raise(("Module error: malformed definition in module " ++ Mname));
                                        false ->
                                            Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
                                            Nm = xae_mod_check_no_slash_sym(al_at(Hinfo, 0), (Hn ++ " in module " ++ Mname)),
                                            xae_mod_scan_body(
                                                FieldTypes,
                                                ModExptyps,
                                                al_cdr(Body),
                                                Mname,
                                                Exps,
                                                al_put(Defmap, Nm, true),
                                                Typmap,
                                                Adtset
                                            )
                                    end;
                                    false -> case (Hn =:= "defmacro") of
                                        true -> case (not al_pairp(al_cdr(F))) of
                                            true -> xae_raise(("Module error: malformed definition in module " ++ Mname));
                                            false ->
                                                Nm_1 = xae_mod_check_no_slash_sym(al_car(al_cdr(F)), (Hn ++ " in module " ++ Mname)),
                                                xae_mod_scan_body(
                                                    FieldTypes,
                                                    ModExptyps,
                                                    al_cdr(Body),
                                                    Mname,
                                                    Exps,
                                                    al_put(Defmap, Nm_1, true),
                                                    Typmap,
                                                    Adtset
                                                )
                                        end;
                                        false -> case (Hn =:= "type") of
                                            true -> case (not (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                                true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
                                                false ->
                                                    Hinfo_1 = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                                                    Aname = al_at(Hinfo_1, 0),
                                                    Ntparams = al_at(Hinfo_1, 1),
                                                    _Chk = case (string_find(Aname, "/", 0) >= 0) of
                                                        true -> xae_raise(("Module error: type alias name cannot contain '/': " ++ Aname));
                                                        false -> true
                                                    end,
                                                    xae_mod_scan_body(
                                                        FieldTypes,
                                                        ModExptyps,
                                                        al_cdr(Body),
                                                        Mname,
                                                        Exps,
                                                        al_put(Defmap, Aname, true),
                                                        al_put(Typmap, Aname, Ntparams),
                                                        Adtset
                                                    )
                                            end;
                                            false -> case (Hn =:= "defvar") of
                                                true -> xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
                                                false -> case (Hn =:= "trait") of
                                                    true -> xae_mod_scan_body(
                                                        FieldTypes,
                                                        ModExptyps,
                                                        al_cdr(Body),
                                                        Mname,
                                                        Exps,
                                                        xae_mod_add_trait_defs(
                                                            al_cons(xae_mod_trait_decl_name(F, Mname), xae_mod_trait_method_names(al_cdr(al_cdr(F)), Mname, nil)),
                                                            Defmap
                                                        ),
                                                        xae_t15_mod_add_trait_assocs(F, Typmap),
                                                        Adtset
                                                    );
                                                    false -> case (Hn =:= "impl") of
                                                        true -> xae_mod_scan_body(FieldTypes, ModExptyps, al_cdr(Body), Mname, Exps, Defmap, Typmap, Adtset);
                                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                                            true -> case (not al_pairp(al_cdr(F))) of
                                                                true -> xae_raise(("Module error: invalid struct in module " ++ Mname));
                                                                false ->
                                                                    Hinfo_2 = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                                                                    Sname = al_at(Hinfo_2, 0),
                                                                    Ntparams_1 = al_at(Hinfo_2, 1),
                                                                    _Chk_1 = case (string_find(Sname, "/", 0) >= 0) of
                                                                        true -> xae_raise(("Module error: struct name cannot contain '/': " ++ Sname));
                                                                        false -> true
                                                                    end,
                                                                    _Pchk = case al_truthy(xae_proper_list_p(F)) of
                                                                        true -> true;
                                                                        false -> xae_raise("Struct error: malformed struct form")
                                                                    end,
                                                                    Tpset = xae_tparam_set(al_at(Hinfo_2, 2), #{}),
                                                                    Fields = xae_mod_raw_struct_fields(al_cdr(al_cdr(F)), Tpset, map_merge(FieldTypes, Typmap)),
                                                                    _Fchk = xae_mod_chk_no_slash_names(Fields),
                                                                    D0 = al_put(al_put(al_put(Defmap, Sname, true), ("make-" ++ Sname), true), (Sname ++ "-p"), true),
                                                                    D1 = xae_mod_add_struct_defs(Sname, Fields, D0),
                                                                    xae_mod_scan_body(
                                                                        FieldTypes,
                                                                        ModExptyps,
                                                                        al_cdr(Body),
                                                                        Mname,
                                                                        Exps,
                                                                        D1,
                                                                        al_put(Typmap, Sname, Ntparams_1),
                                                                        Adtset
                                                                    )
                                                            end;
                                                            false -> case (Hn =:= "data") of
                                                                true -> case (not al_pairp(al_cdr(F))) of
                                                                    true -> xae_raise(("Module error: invalid data type in module " ++ Mname));
                                                                    false ->
                                                                        Hinfo_3 = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
                                                                        Tname = al_at(Hinfo_3, 0),
                                                                        Ntparams_2 = al_at(Hinfo_3, 1),
                                                                        _Chk_2 = case (string_find(Tname, "/", 0) >= 0) of
                                                                            true -> xae_raise(("Module error: data name cannot contain '/': " ++ Tname));
                                                                            false -> true
                                                                        end,
                                                                        D0_1 = al_put(al_put(Defmap, Tname, true), (Tname ++ "-p"), true),
                                                                        Res = xae_mod_add_data_vars(Tname, al_cdr(al_cdr(F)), D0_1, Adtset),
                                                                        xae_mod_scan_body(
                                                                            FieldTypes,
                                                                            ModExptyps,
                                                                            al_cdr(Body),
                                                                            Mname,
                                                                            Exps,
                                                                            al_car(Res),
                                                                            al_put(Typmap, Tname, Ntparams_2),
                                                                            al_cdr(Res)
                                                                        )
                                                                end;
                                                                false -> xae_mod_scan_body(FieldTypes, ModExptyps, al_cdr(Body), Mname, Exps, Defmap, Typmap, Adtset)
                                                            end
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
                false -> xae_mod_scan_body(FieldTypes, ModExptyps, al_cdr(Body), Mname, Exps, Defmap, Typmap, Adtset)
            end
    end.

%% Lowercase name of a `(trait (Name a) ...)` declaration inside a module, rejecting a hand-written `/`.
% -spec xae_mod_trait_decl_name(any(), string()) -> string().
xae_mod_trait_decl_name(F, Mname) ->
    Hdr = case al_pairp(al_cdr(F)) of
        true -> al_car(al_cdr(F));
        false -> nil
    end,
    case ((is_list(Hdr) andalso Hdr =/= []) andalso
        is_atom(al_car(Hdr)) andalso
        (not al_null(al_car(Hdr)))) of
        true -> xae_mod_check_no_slash_sym(al_car(Hdr), ("trait in module " ++ Mname));
        false -> xae_raise(("Trait error: expected (trait (Name a) (method ((x a) ...) -> T) ...) in module " ++ Mname))
    end.

%% Lowercase method names a module trait declares (signatures and default methods, a `:super` clause skipped),
%% each a member of the module callable as `m/<method>`; a malformed method is left for the trait validator.
% -spec xae_mod_trait_method_names(any(), string(), xae_str_list()) -> xae_str_list().
xae_mod_trait_method_names(Ms0, Mname, Acc) ->
    xae_mod_trait_method_names_l(xae_trait_body_items(Ms0), Mname, Acc).

%% Spine walk of xae-mod-trait-method-names over the method items.
% -spec xae_mod_trait_method_names_l(any(), string(), xae_str_list()) -> xae_str_list().
xae_mod_trait_method_names_l(Ms, Mname, Acc) ->
    case (not (is_list(Ms) andalso Ms =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            M = al_car(Ms),
            Mh = xae_trait_item_head(M),
            xae_mod_trait_method_names_l(
                al_cdr(Ms),
                Mname,
                case (is_atom(Mh) andalso (not (Mh =:= nil orelse Mh =:= []))) of
                    true -> al_cons(xae_mod_check_no_slash_sym(Mh, ("trait method in module " ++ Mname)), Acc);
                    false -> Acc
                end
            )
    end.

%% Registers a module trait and its methods in the module definition table, so they are qualified, exported,
%% kept private and imported exactly as the module's functions and types are.
% -spec xae_mod_add_trait_defs(xae_str_list(), xae_str_set()) -> xae_str_set().
xae_mod_add_trait_defs(Names, Defmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Defmap;
        false -> xae_mod_add_trait_defs(al_cdr(Names), al_put(Defmap, al_car(Names), true))
    end.

%% Maps each trait a module declares to its method names, so `(export Ord)` exports the trait's methods with it.
% -spec xae_mod_trait_exp_map(list(any()), string(), any()) -> any().
xae_mod_trait_exp_map(Body, Mname, Acc) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "trait") andalso
                al_pairp(al_cdr(F))) of
                true ->
                    xae_mod_trait_exp_map(
                        al_cdr(Body),
                        Mname,
                        al_put(Acc, xae_mod_trait_decl_name(F, Mname), xae_mod_trait_method_names(al_cdr(al_cdr(F)), Mname, nil))
                    );
                false -> xae_mod_trait_exp_map(al_cdr(Body), Mname, Acc)
            end
    end.

%% Extends an export list with the methods of every exported trait: exporting a trait exports the interface it
%% declares, while an unexported trait and its methods stay private to the module.
% -spec xae_mod_add_trait_exports(xae_str_list(), any(), xae_str_list()) -> xae_str_list().
xae_mod_add_trait_exports(Exps, Tmap, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Exps),
            Ms = maps:get(E, Tmap, nil),
            xae_mod_add_trait_exports(
                al_cdr(Exps),
                Tmap,
                case (Ms =:= nil orelse Ms =:= []) of
                    true -> al_cons(E, Acc);
                    false -> xae_rev_onto(lists:reverse(Ms), al_cons(E, Acc))
                end
            )
    end.

%% Verifies every symbol named in (export ...) is actually defined in the module and builds the export map.
% -spec xae_mod_verify_exports(xae_str_list(), xae_str_set(), string(), xae_str_set()) -> xae_str_set().
xae_mod_verify_exports(Exps, Defmap, Mname, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Acc;
        false ->
            E = al_car(Exps),
            case (not maps:is_key(E, Defmap)) of
                true -> xae_raise(("Module error: exported symbol " ++ E ++ " is not defined in module " ++ Mname));
                false -> xae_mod_verify_exports(al_cdr(Exps), Defmap, Mname, al_put(Acc, E, true))
            end
    end.

%% Collects lowercase names of all defmacro definitions inside a module body for import conflict checks.
% -spec xae_mod_macro_names(any(), xae_str_set()) -> xae_str_set().
xae_mod_macro_names(Body, Acc) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> Acc;
        false ->
            F = al_car(Body),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (string:lowercase(al_str(al_car(F))) =:= "defmacro") andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F)))) of
                true -> xae_mod_macro_names(al_cdr(Body), al_put(Acc, string:lowercase(al_str(al_car(al_cdr(F)))), true));
                false -> xae_mod_macro_names(al_cdr(Body), Acc)
            end
    end.

%% First pass over a program indexing all modules and top-level definitions/types/ADTs before rewriting.
xae_mod_collect_loop(OuterTypes, ModExptyps, Forms, Modmap, Topdefs, Toptypes, Topadt) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_vec([Modmap, Topdefs, Toptypes, Topadt]);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case (Hn =:= "module") of
                        true -> case ((xae_proper_list_len_loop(F, 0) < 0) orelse
                            (not al_pairp(al_cdr(F))) orelse
                            (not is_atom(al_car(al_cdr(F))))) of
                            true -> xae_raise("Module error: expected (module name ...)");
                            false ->
                                Mname = string:lowercase(al_str(al_car(al_cdr(F)))),
                                case (not al_truthy(xae_mod_valid_name_p(Mname))) of
                                    true -> xae_raise(("Module error: invalid module name " ++ al_str(al_car(al_cdr(F)))));
                                    false -> case maps:is_key(Mname, Modmap) of
                                        true -> xae_raise(("Module error: duplicate module " ++ Mname));
                                        false -> LocalTypes = xae_mod_prescan_types(al_cdr(al_cdr(F)), #{}),
                                        Sc = xae_mod_scan_body(OuterTypes, ModExptyps, al_cdr(al_cdr(F)), Mname, nil, #{}, LocalTypes, #{}),
                                        Exps = xae_mod_add_trait_exports(al_at(Sc, 0), xae_mod_trait_exp_map(al_cdr(al_cdr(F)), Mname, #{}), nil),
                                        Expmap = xae_mod_verify_exports(Exps, al_at(Sc, 1), Mname, #{}),
                                        Mrec = al_vec([
                                            Expmap,
                                            al_at(Sc, 1),
                                            al_at(Sc, 2),
                                            al_at(Sc, 3),
                                            xae_mod_macro_names(al_cdr(al_cdr(F)), #{})
                                        ]),
                                        xae_mod_collect_loop(
                                            OuterTypes,
                                            ModExptyps,
                                            al_cdr(Forms),
                                            al_put(Modmap, Mname, Mrec),
                                            Topdefs,
                                            Toptypes,
                                            Topadt
                                        )
                                    end
                                end
                        end;
                        false -> case ((Hn =:= "def") orelse (Hn =:= "def-") orelse (Hn =:= "defun") orelse (Hn =:= "defun-local")) of
                            true -> case al_pairp(al_cdr(F)) of
                                true ->
                                    Hinfo = xae_parse_fn_hdr(al_car(al_cdr(F))),
                                    Nm = xae_mod_check_no_slash_sym(al_at(Hinfo, 0), Hn),
                                    xae_mod_collect_loop(
                                        OuterTypes,
                                        ModExptyps,
                                        al_cdr(Forms),
                                        Modmap,
                                        al_put(Topdefs, Nm, true),
                                        Toptypes,
                                        Topadt
                                    );
                                false -> xae_mod_collect_loop(OuterTypes, ModExptyps, al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt)
                            end;
                            false -> case (Hn =:= "defmacro") of
                                true -> case al_pairp(al_cdr(F)) of
                                    true ->
                                        Nm_1 = xae_mod_check_no_slash_sym(al_car(al_cdr(F)), Hn),
                                        xae_mod_collect_loop(
                                            OuterTypes,
                                            ModExptyps,
                                            al_cdr(Forms),
                                            Modmap,
                                            al_put(Topdefs, Nm_1, true),
                                            Toptypes,
                                            Topadt
                                        );
                                    false -> xae_mod_collect_loop(OuterTypes, ModExptyps, al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt)
                                end;
                                false -> case (Hn =:= "type") of
                                    true -> case (not (xae_proper_list_len_loop(F, 0) =:= 3)) of
                                        true -> xae_raise("Type error: malformed type alias (expected (type Name Target) or (type (Name T ...) Target))");
                                        false ->
                                            Hinfo_1 = xae_parse_type_alias_hdr(al_car(al_cdr(F))),
                                            Aname = al_at(Hinfo_1, 0),
                                            Ntparams = al_at(Hinfo_1, 1),
                                            _Chk = case (string_find(Aname, "/", 0) >= 0) of
                                                true -> xae_raise(("Module error: identifier cannot contain '/': " ++ Aname));
                                                false -> true
                                            end,
                                            xae_mod_collect_loop(
                                                OuterTypes,
                                                ModExptyps,
                                                al_cdr(Forms),
                                                Modmap,
                                                Topdefs,
                                                al_put(Toptypes, Aname, Ntparams),
                                                Topadt
                                            )
                                    end;
                                    false -> case (Hn =:= "defvar") of
                                        true -> xae_raise("Pure error: Alien is strictly pure; defvar is not supported");
                                        false -> case ((Hn =:= "struct") orelse (Hn =:= "defstruct")) of
                                            true -> case (not al_pairp(al_cdr(F))) of
                                                true -> xae_raise("Struct error: invalid struct form");
                                                false ->
                                                    Hinfo_2 = xae_parse_type_hdr(al_car(al_cdr(F)), "Struct error"),
                                                    Sname = al_at(Hinfo_2, 0),
                                                    Ntparams_1 = al_at(Hinfo_2, 1),
                                                    _Chk_1 = case (string_find(Sname, "/", 0) >= 0) of
                                                        true -> xae_raise(("Module error: identifier cannot contain '/': " ++ Sname));
                                                        false -> true
                                                    end,
                                                    _Pchk = case al_truthy(xae_proper_list_p(F)) of
                                                        true -> true;
                                                        false -> xae_raise("Struct error: malformed struct form")
                                                    end,
                                                    xae_mod_collect_loop(
                                                        OuterTypes,
                                                        ModExptyps,
                                                        al_cdr(Forms),
                                                        Modmap,
                                                        Topdefs,
                                                        al_put(Toptypes, Sname, Ntparams_1),
                                                        Topadt
                                                    )
                                            end;
                                            false -> case (Hn =:= "data") of
                                                true -> case (not al_pairp(al_cdr(F))) of
                                                    true -> xae_raise("Data error: invalid data form");
                                                    false ->
                                                        Hinfo_3 = xae_parse_type_hdr(al_car(al_cdr(F)), "Data error"),
                                                        Tname = al_at(Hinfo_3, 0),
                                                        Ntparams_2 = al_at(Hinfo_3, 1),
                                                        _Chk_2 = case (string_find(Tname, "/", 0) >= 0) of
                                                            true -> xae_raise(("Module error: identifier cannot contain '/': " ++ Tname));
                                                            false -> true
                                                        end,
                                                        Res = xae_mod_add_data_vars(Tname, al_cdr(al_cdr(F)), Topdefs, Topadt),
                                                        xae_mod_collect_loop(
                                                            OuterTypes,
                                                            ModExptyps,
                                                            al_cdr(Forms),
                                                            Modmap,
                                                            al_car(Res),
                                                            al_put(Toptypes, Tname, Ntparams_2),
                                                            al_cdr(Res)
                                                        )
                                                end;
                                                false -> xae_mod_collect_loop(OuterTypes, ModExptyps, al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt)
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false -> xae_mod_collect_loop(OuterTypes, ModExptyps, al_cdr(Forms), Modmap, Topdefs, Toptypes, Topadt)
            end
    end.

%% Validates every symbol in an import's :only (...) list against the target module's exports.
% -spec xae_mod_parse_only_list(list(any()), string(), xae_str_set(), xae_str_set()) -> xae_str_set().
xae_mod_parse_only_list(Syms, Tname, Expmap, Onlyset) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Onlyset;
        false ->
            S = xae_mod_check_no_slash_sym(al_car(Syms), (":only import of " ++ Tname)),
            case (not maps:is_key(S, Expmap)) of
                true -> xae_raise(("Module error: symbol " ++ S ++ " is not exported by module " ++ Tname));
                false -> xae_mod_parse_only_list(al_cdr(Syms), Tname, Expmap, al_put(Onlyset, S, true))
            end
    end.

%% Parses optional :as alias and :only (...) modifiers on an (import ...) form, rejecting duplicates or unknown keys.
xae_mod_parse_imp_opts(Opts, Tname, Expmap, Alias, Onlyset, Hasonly) ->
    case (Opts =:= nil orelse Opts =:= []) of
        true -> al_vec([Alias, Onlyset, Hasonly]);
        false ->
            Kw = al_car(Opts),
            case (not is_atom(Kw)) of
                true -> xae_raise(("Module error: invalid import option in import of " ++ Tname));
                false ->
                    Ks = string:lowercase(al_str(Kw)),
                    case (Ks =:= ":as") of
                        true -> case (not (Alias =:= nil orelse Alias =:= [])) of
                            true -> xae_raise(("Module error: duplicate :as option in import of " ++ Tname));
                            false -> case ((not al_pairp(al_cdr(Opts))) orelse (not is_atom(al_car(al_cdr(Opts))))) of
                                true -> xae_raise(("Module error: invalid :as option in import of " ++ Tname));
                                false -> Al = string:lowercase(al_str(al_car(al_cdr(Opts)))),
                                case (not al_truthy(xae_mod_valid_seg_p(Al))) of
                                    true -> xae_raise(("Module error: invalid import alias " ++ al_str(al_car(al_cdr(Opts)))));
                                    false -> xae_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Al, Onlyset, Hasonly)
                                end
                            end
                        end;
                        false -> case (Ks =:= ":only") of
                            true -> case (al_truthy(Hasonly) orelse
                                (not al_pairp(al_cdr(Opts))) orelse
                                (xae_proper_list_len_loop(al_car(al_cdr(Opts)), 0) < 0)) of
                                true -> xae_raise(("Module error: invalid :only option in import of " ++ Tname));
                                false ->
                                    Os = xae_mod_parse_only_list(al_car(al_cdr(Opts)), Tname, Expmap, #{}),
                                    xae_mod_parse_imp_opts(al_cdr(al_cdr(Opts)), Tname, Expmap, Alias, Os, true)
                            end;
                            false -> xae_raise(("Module error: unknown import option " ++ Ks))
                        end
                    end
            end
    end.

%% Binds unqualified imported names while rejecting conflicts with local defs, top-level defs, top-level macros, or other imports.
% -spec xae_mod_bind_unqual_keys(xae_str_list(), string(), any(), xae_str_set(), #{string() => xae_str_pair()}, xae_str_set()) -> #{string() => xae_str_pair()}.
xae_mod_bind_unqual_keys(Keys, Tname, Curmod, Localdefs, Unqual, Macset) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Unqual;
        false ->
            K = al_car(Keys),
            case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso maps:is_key(K, Localdefs)) of
                true -> xae_raise(("Module error: ambiguous import of " ++ K ++ " conflicts with local definition in " ++ Curmod));
                false ->
                    Prev = maps:get(K, Unqual, nil),
                    Nq = (Tname ++ "/" ++ K),
                    case ((Curmod =:= nil orelse Curmod =:= []) andalso maps:is_key(K, Localdefs)) of
                        true ->
                            case maps:is_key(K, Macset) of
                                true -> xae_raise(("Module error: local definition of " ++ K ++ " conflicts with imported macro " ++ Nq));
                                false -> xae_raise(("Module error: top-level definition of " ++ K ++ " conflicts with imported " ++ Nq))
                            end;
                        false -> nil
                    end,
                    case ((not (Prev =:= nil orelse Prev =:= [])) andalso (not (al_cdr(Prev) =:= Nq))) of
                        true -> xae_raise(("Module error: ambiguous unqualified import of " ++ K ++ " from " ++ al_car(Prev) ++ " and " ++ Tname));
                        false ->
                            xae_mod_bind_unqual_keys(
                                al_cdr(Keys),
                                Tname,
                                Curmod,
                                Localdefs,
                                al_put(Unqual, K, al_cons(Tname, Nq)),
                                Macset
                            )
                    end
            end
    end.

%% Validates an (import ...) declaration against modmap and updates unqualified bindings and alias tables.
xae_mod_process_import(Impform, Curmod, Localdefs, Unqual, Aliases, Modmap) ->
    case ((xae_proper_list_len_loop(Impform, 0) < 0) orelse
        (not al_pairp(al_cdr(Impform))) orelse
        (not is_atom(al_car(al_cdr(Impform))))) of
        true -> xae_raise("Module error: invalid import declaration");
        false ->
            Tname = string:lowercase(al_str(al_car(al_cdr(Impform)))),
            case (not al_truthy(xae_mod_valid_name_p(Tname))) of
                true -> xae_raise(("Module error: invalid module name " ++ al_str(al_car(al_cdr(Impform)))));
                false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (Tname =:= Curmod)) of
                    true -> xae_raise(("Module error: module cannot import itself: " ++ Curmod));
                    false -> Mrec = maps:get(Tname, Modmap, nil),
                    case (Mrec =:= nil orelse Mrec =:= []) of
                        true -> xae_raise(("Module error: unknown module " ++ Tname));
                        false ->
                            Expmap = al_at(Mrec, 0),
                            Opts = xae_mod_parse_imp_opts(al_cdr(al_cdr(Impform)), Tname, Expmap, nil, #{}, nil),
                            Alias = al_at(Opts, 0),
                            Onlyset = al_at(Opts, 1),
                            Hasonly = al_at(Opts, 2),
                            Allowed = case al_truthy(Hasonly) of
                                true -> Onlyset;
                                false -> Expmap
                            end,
                            Qallowed = case (Alias =:= nil orelse Alias =:= []) of
                                true -> Expmap;
                                false -> Allowed
                            end,
                            Apfx = case (Alias =:= nil orelse Alias =:= []) of
                                true -> Tname;
                                false -> Alias
                            end,
                            Aprev = maps:get(Apfx, Aliases, nil),
                            case ((not (Aprev =:= nil orelse Aprev =:= [])) andalso (not (al_at(Aprev, 0) =:= Tname))) of
                                true -> xae_raise(("Module error: duplicate import alias " ++ Apfx));
                                false ->
                                    Naliases = al_put(Aliases, Apfx, al_vec([Tname, Qallowed, Expmap])),
                                    case (Alias =:= nil orelse Alias =:= []) of
                                        true ->
                                            Nunqual = xae_mod_bind_unqual_keys(maps:keys(Allowed), Tname, Curmod, Localdefs, Unqual, al_at(Mrec, 4)),
                                            al_cons(Nunqual, Naliases);
                                        false -> al_cons(Unqual, Naliases)
                                    end
                            end
                    end
                end
            end
    end.

%% Checks whether a symbol is both exported and declared as a struct/data type by a given module.
% -spec xae_mod_is_exported_type_p(string(), string(), #{string() => list()}) -> boolean().
xae_mod_is_exported_type_p(Tmod, Nm, Modmap) ->
    Mrec = maps:get(Tmod, Modmap, nil),
    case (Mrec =:= nil orelse Mrec =:= []) of
        true -> nil;
        false -> (maps:is_key(Nm, al_at(Mrec, 0)) andalso maps:is_key(Nm, al_at(Mrec, 2)))
    end.

%% Checks whether an unqualified name resolves to a local or imported nullary ADT variant constructor.
xae_mod_is_adt_ctor_p(Nm, Unqual, Env) ->
    Curmod = al_at(Env, 0),
    Adtset = al_at(Env, 3),
    Modmap = al_at(Env, 6),
    case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso (maps:get(Nm, Adtset, nil) =:= nullary)) of
        true -> true;
        false ->
            Uhit = maps:get(Nm, Unqual, nil),
            case (Uhit =:= nil orelse Uhit =:= []) of
                true -> nil;
                false ->
                    Mrec = maps:get(al_car(Uhit), Modmap, nil),
                    case (Mrec =:= nil orelse Mrec =:= []) of
                        true -> nil;
                        false -> (maps:is_key(Nm, al_at(Mrec, 0)) andalso (maps:get(Nm, al_at(Mrec, 3), nil) =:= nullary))
                    end
            end
    end.

%% Qualifies a free symbol reference using lexical shadowing, alias/module lookup, and export visibility rules.
xae_mod_rw_sym(S, Lex, Istype, Env) ->
    case (not is_atom(S)) of
        true -> S;
        false ->
            Nm = string:lowercase(al_str(S)),
            case ((Nm =:= "/") orelse (Nm =:= "fx/") orelse (Nm =:= "f64/") orelse maps:is_key(Nm, Lex)) of
                true -> S;
                false ->
                    Curmod = al_at(Env, 0),
                    Defmap = al_at(Env, 1),
                    Typmap = al_at(Env, 2),
                    Unqual = al_at(Env, 4),
                    Aliases = al_at(Env, 5),
                    Modmap = al_at(Env, 6),
                    Sl = xae_mod_last_slash(Nm, 0, -1),
                    case (Sl >= 0) of
                        true -> Pfx = al_sub(Nm, 0, Sl),
                        Mem = al_sub(Nm, al_wrap((Sl + 1)), al_len(Nm)),
                        case ((al_len(Pfx) =:= 0) orelse (al_len(Mem) =:= 0)) of
                            true -> xae_raise(("Module error: invalid qualified symbol " ++ Nm));
                            false ->
                                Ahit = maps:get(Pfx, Aliases, nil),
                                case (Ahit =:= nil orelse Ahit =:= []) of
                                    true ->
                                        Mrec = maps:get(Pfx, Modmap, nil),
                                        case (Mrec =:= nil orelse Mrec =:= []) of
                                            true -> xae_raise(("Module error: undefined alias " ++ Pfx ++ " in " ++ Nm));
                                            false -> case (not maps:is_key(Mem, al_at(Mrec, 0))) of
                                                true -> xae_raise(("Module error: symbol " ++ Mem ++ " is not exported by module " ++ Pfx));
                                                false -> xae_raise(("Module error: module " ++ Pfx ++ " is not imported for " ++ Nm))
                                            end
                                        end;
                                    false ->
                                        Tm = al_at(Ahit, 0),
                                        case (not maps:is_key(Mem, al_at(Ahit, 2))) of
                                            true -> xae_raise(("Module error: symbol " ++ Mem ++ " is not exported by module " ++ Tm));
                                            false -> case (not maps:is_key(Mem, al_at(Ahit, 1))) of
                                                true -> xae_raise(("Module error: symbol " ++ Mem ++ " is not imported from module " ++ Tm));
                                                false -> al_sym((Tm ++ "/" ++ Mem))
                                            end
                                        end
                                end
                        end;
                        false -> case al_truthy(Istype) of
                            true -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso maps:is_key(Nm, Typmap)) of
                                true -> al_sym((Curmod ++ "/" ++ Nm));
                                false ->
                                    Uhit = maps:get(Nm, Unqual, nil),
                                    case ((not (Uhit =:= nil orelse Uhit =:= [])) andalso
                                        al_truthy(xae_mod_is_exported_type_p(al_car(Uhit), Nm, Modmap))) of
                                        true -> al_sym(al_cdr(Uhit));
                                        false -> S
                                    end
                            end;
                            false -> case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso maps:is_key(Nm, Defmap)) of
                                true -> al_sym((Curmod ++ "/" ++ Nm));
                                false -> Uhit_1 = maps:get(Nm, Unqual, nil),
                                case (not (Uhit_1 =:= nil orelse Uhit_1 =:= [])) of
                                    true -> al_sym(al_cdr(Uhit_1));
                                    false -> S
                                end
                            end
                        end
                    end
            end
    end.

%% Reads the active function type-parameter set stored on slot 11 of a module rewrite env, or an empty map.
% -spec xae_mod_env_tpset(list()) -> xae_str_set().
xae_mod_env_tpset(Env) ->
    al_vec_get_or(Env, 11, #{}).

%% Returns a copy of a module rewrite env with its active function type-parameter set replaced on slot 11.
% -spec xae_mod_env_with_tpset(list(), xae_str_set()) -> list().
xae_mod_env_with_tpset(Env, Tpset) ->
    al_vec([
        al_at(Env, 0),
        al_at(Env, 1),
        al_at(Env, 2),
        al_at(Env, 3),
        al_at(Env, 4),
        al_at(Env, 5),
        al_at(Env, 6),
        al_at(Env, 7),
        al_at(Env, 8),
        al_at(Env, 9),
        al_at(Env, 10),
        Tpset,
        al_vec_get_or(Env, 12, #{})
    ]).

%% Qualifies user-defined struct/data/alias type names inside a type expression while leaving ! types, effects, and generics intact.
%% A singleton type and a refinement's binder and predicates are not type references, so only a refinement's base is qualified.
xae_mod_rw_type(Texpr, Tpset, Env) ->
    case (Texpr =:= nil orelse Texpr =:= []) of
        true -> nil;
        false -> case is_atom(Texpr) of
            true -> S = al_str(Texpr),
            case ((al_len(S) > 0) andalso ((al_at(S, 0) =:= 33) orelse (al_at(S, 0) =:= 38))) of
                true -> xae_t21a_mod_rw_qual_sym(Texpr, Tpset, Env);
                false -> xae_mod_rw_sym(Texpr, Tpset, true, Env)
            end;
            false -> case al_truthy(xae_t21a_ntbase_p(Texpr)) of
                true -> ['xae-t21a-ntbase-tag', xae_mod_rw_type(al_car(al_cdr(Texpr)), Tpset, Env)];
                false -> case al_truthy(xae_t12_quote_type_p(Texpr)) of
                    true -> Texpr;
                    false -> case al_truthy(xae_t18b_dyn_form_p(Texpr)) of
                        true -> xae_t18b_mod_rw_dyn_type(Texpr, Tpset, Env);
                        false -> case al_truthy(xae_t15_record_form_p(Texpr)) of
                            true -> xae_t15_mod_rw_record(Texpr, Tpset, Env, #{});
                            false -> case (al_truthy(xae_t12_refine_shape_p(Texpr)) andalso
                                al_truthy(xae_t12_mod_refine_base_p(al_car(Texpr), Tpset, Env))) of
                                true -> xae_t12_mod_rw_rtype(Texpr, Tpset, Env, #{});
                                false -> case ((is_list(Texpr) andalso Texpr =/= []) andalso (xae_proper_list_len_loop(Texpr, 0) >= 0)) of
                                    true -> Hd = al_car(Texpr),
                                    Args = al_cdr(Texpr),
                                    case (is_atom(Hd) andalso
                                        (not (Hd =:= nil orelse Hd =:= [])) andalso
                                        al_truthy(begin
                                            Hs = string:lowercase(al_str(Hd)),
                                            ((Hs =:= "fn") orelse (Hs =:= "function"))
                                        end) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        (al_null(al_cdr(al_cdr(Args))) orelse al_null(al_cdr(al_cdr(al_cdr(Args)))))) of
                                        true ->
                                            Ps = al_car(Args),
                                            Rps = case ((is_list(Ps) andalso Ps =/= []) andalso (xae_proper_list_len_loop(Ps, 0) >= 0)) of
                                                true -> xae_mod_rw_type_list(Ps, Tpset, Env, nil);
                                                false -> xae_mod_rw_type(Ps, Tpset, Env)
                                            end,
                                            Rret = xae_mod_rw_type(al_car(al_cdr(Args)), Tpset, Env),
                                            case al_null(al_cdr(al_cdr(Args))) of
                                                true -> [Hd, Rps, Rret];
                                                false -> [Hd, Rps, Rret, al_nth(2, Args)]
                                            end;
                                        false -> xae_mod_rw_type_list(Texpr, Tpset, Env, nil)
                                    end;
                                    false -> Texpr
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Maps xae-mod-rw-type across argument type expressions inside a compound type form.
xae_mod_rw_type_list(Xs, Tpset, Env, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_mod_rw_type_list(al_cdr(Xs), Tpset, Env, al_cons(xae_mod_rw_type(al_car(Xs), Tpset, Env), Acc))
    end.

%% Rewrites pattern constructor heads/nullary ADT variants to qualified names while collecting pattern-bound variables
%% (a bare top-level else clause head binds nothing; an else nested in a pattern is a variable, like the compiler).
xae_mod_pat_eval(Pat, Headp, Env, Pvars) ->
    case (is_atom(Pat) andalso
        (not (Pat =:= nil orelse Pat =:= [])) andalso
        (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> al_cons(Pat, Pvars);
        false -> xae_mod_subpat_eval(Pat, Headp, Env, Pvars, Pvars)
    end.

%% Rewrites one (sub-)pattern for xae-mod-pat-eval, collecting every bound variable (else included) while keeping enclosing `base-lex` for record defaults.
xae_mod_subpat_eval(Pat, Headp, Env, Pvars, BaseLex) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_list(Pat)) of
        true -> al_cons(Pat, Pvars);
        false -> case is_atom(Pat) of
            true -> Sn = string:lowercase(al_str(Pat)),
            case ((Sn =:= "_") orelse (Sn =:= "nil") orelse (Sn =:= "t")) of
                true -> al_cons(Pat, Pvars);
                false -> case al_truthy(Headp) of
                    true -> al_cons(xae_mod_rw_sym(Pat, #{}, nil, Env), Pvars);
                    false -> case ((xae_mod_last_slash(Sn, 0, -1) >= 0) orelse
                        al_truthy(xae_mod_is_adt_ctor_p(Sn, al_at(Env, 4), Env))) of
                        true -> al_cons(xae_mod_rw_sym(Pat, #{}, nil, Env), Pvars);
                        false -> al_cons(Pat, al_put(Pvars, Sn, true))
                    end
                end
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> al_cons(Pat, Pvars);
                false -> Hd = al_car(Pat),
                case (not is_atom(Hd)) of
                    true -> al_cons(Pat, Pvars);
                    false ->
                        Hn = string:lowercase(al_str(Hd)),
                        case ((Hn =:= "quote") orelse (Hn =:= "__xa_vec_lit")) of
                            true -> al_cons(Pat, Pvars);
                            false -> case (not al_truthy(xae_proper_list_p(al_cdr(Pat)))) of
                                true -> xae_raise(
                                    case (Hn =:= "or") of
                                        true -> "match: invalid or pattern";
                                        false -> "match: invalid pattern list"
                                    end
                                );
                                false -> case ((Hn =:= ":") andalso al_pairp(al_cdr(Pat)) andalso al_pairp(al_cdr(al_cdr(Pat)))) of
                                    true -> R1 = xae_mod_subpat_eval(al_car(al_cdr(Pat)), nil, Env, Pvars, BaseLex),
                                    Nt = xae_mod_rw_type(al_nth(2, Pat), xae_mod_env_tpset(Env), Env),
                                    al_cons([Hd | [al_car(R1) | al_cons(Nt, al_cdr(al_cdr(al_cdr(Pat))))]], al_cdr(R1));
                                    false -> case (Hn =:= "record") of
                                        true -> Res = xae_t18_mod_rw_rec_pat(al_cdr(Pat), BaseLex, Env, Pvars, nil),
                                        al_cons(al_cons(Hd, al_car(Res)), al_cdr(Res));
                                        false -> Nhd = case ((Hn =:= "cons") orelse (Hn =:= "vec") orelse (Hn =:= "list") orelse (Hn =:= "or")) of
                                            true -> Hd;
                                            false -> xae_mod_rw_sym(Hd, #{}, nil, Env)
                                        end,
                                        Res_1 = xae_mod_pat_list(al_cdr(Pat), Env, Pvars, BaseLex, nil),
                                        al_cons(al_cons(Nhd, al_car(Res_1)), al_cdr(Res_1))
                                    end
                                end
                            end
                        end
                end
            end
        end
    end.

%% Rewrites a list of sub-patterns left-to-right, threading accumulated pattern variable bindings.
xae_mod_pat_list(Xs, Env, Pvars, BaseLex, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), Pvars);
        false ->
            R1 = xae_mod_subpat_eval(al_car(Xs), nil, Env, Pvars, BaseLex),
            xae_mod_pat_list(al_cdr(Xs), Env, al_cdr(R1), BaseLex, al_cons(al_car(R1), Acc))
    end.

%% Adds parameter or binding variable names (bare or typed pairs) into a lexical shadowing map.
% -spec xae_mod_add_syms_lex(list(any()), xae_str_set()) -> xae_str_set().
xae_mod_add_syms_lex(Xs, Lex) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lex;
        false ->
            X = al_car(Xs),
            S = case (is_list(X) andalso X =/= []) of
                true -> al_car(X);
                false -> X
            end,
            Nlex = case is_atom(S) of
                true -> al_put(Lex, string:lowercase(al_str(S)), true);
                false -> Lex
            end,
            xae_mod_add_syms_lex(al_cdr(Xs), Nlex)
    end.

%% Rewrites the optional type annotation on a let/let* binding LHS without renaming the bound variable; a malformed typed
%% binder (no type, extra elements, or a dotted tail) keeps its shape so the binder validation still rejects it. The
%% binder's own name is in scope for its spec, as in its check (`xae-eval-let-bnds-d`): left out, `(let (((lim (i64 p
%% (= p lim))) x)) ...)` beside a module helper `lim` read the helper `m/lim`. Mirrors the compiler's `xa-mod-rw-bnd-pair`.
xae_mod_rw_bnd_pair(B, Lex, Env) ->
    case (is_list(B) andalso B =/= []) of
        true ->
            Lhs = al_car(B),
            case ((is_list(Lhs) andalso Lhs =/= []) andalso al_pairp(al_cdr(Lhs))) of
                true ->
                    Slex = case (is_atom(al_car(Lhs)) andalso (not al_null(al_car(Lhs)))) of
                        true -> al_put(Lex, string:lowercase(al_str(al_car(Lhs))), true);
                        false -> Lex
                    end,
                    [al_car(Lhs) | al_cons(xae_mod_rw_type_lex(al_car(al_cdr(Lhs)), xae_mod_env_tpset(Env), Env, Slex), al_cdr(al_cdr(Lhs)))];
                false -> Lhs
            end;
        false -> B
    end.

%% Extracts the variable symbols from a reversed list of rewritten let binding pairs.
xae_mod_rw_bnd_names(Rbnds, Acc) ->
    case (Rbnds =:= nil orelse Rbnds =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Lhs = al_car(al_car(Rbnds)),
            S = case (is_list(Lhs) andalso Lhs =/= []) of
                true -> al_car(Lhs);
                false -> Lhs
            end,
            xae_mod_rw_bnd_names(al_cdr(Rbnds), al_cons(S, Acc))
    end.

%% Rewrites let/par-let/let* binding initializers and returns rewritten bindings plus the extended lexical map.
xae_mod_rw_let_bnds(Bnds, Lex, Baselex, Isstar, Env, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            Rbnds = lists:reverse(Acc),
            al_cons(Rbnds, case al_truthy(Isstar) of
    true -> Lex;
    false -> xae_mod_add_syms_lex(xae_mod_rw_bnd_names(Rbnds, nil), Baselex)
end);
        false ->
            B = al_car(Bnds),
            Nlhs = xae_mod_rw_bnd_pair(B, Lex, Env),
            Nrhs = xae_mod_rw_expr(al_car(al_cdr(B)), Lex, Env),
            Vname = string:lowercase(al_str(case (is_list(Nlhs) andalso Nlhs =/= []) of
    true -> al_car(Nlhs);
    false -> Nlhs
end)),
            Nlex = case al_truthy(Isstar) of
                true -> al_put(Lex, Vname, true);
                false -> Lex
            end,
            xae_mod_rw_let_bnds(al_cdr(Bnds), Nlex, Baselex, Isstar, Env, al_cons([Nlhs, Nrhs], Acc))
    end.

%% Rewrites test and body expressions across every clause of a cond form.
xae_mod_rw_cond_cls(Cls, Lex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_mod_rw_cond_cls(al_cdr(Cls), Lex, Env, al_cons(xae_mod_rw_exprs(al_car(Cls), Lex, Env), Acc))
    end.

%% Rewrites case clause bodies while leaving literal datum keys untouched.
xae_mod_rw_case_cls(Cls, Lex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            xae_mod_rw_case_cls(
                al_cdr(Cls),
                Lex,
                Env,
                al_cons(al_cons(al_car(Cl), xae_mod_rw_exprs(al_cdr(Cl), Lex, Env)), Acc)
            )
    end.

%% Rewrites match and recv-match clauses (including :after timeouts) with per-arm pattern-bound lexical scopes.
xae_mod_rw_match_cls(Cls, Isrecv, Lex, Env, Acc) ->
    case (Cls =:= nil orelse Cls =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cl = al_car(Cls),
            case (al_truthy(Isrecv) andalso
                al_pairp(al_car(Cl)) andalso
                is_atom(al_car(al_car(Cl))) andalso
                (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after")) of
                true ->
                    A0 = al_car(Cl),
                    Nt = xae_mod_rw_expr(al_car(al_cdr(A0)), Lex, Env),
                    Nb = xae_mod_rw_exprs(al_cdr(Cl), Lex, Env),
                    xae_mod_rw_match_cls(al_cdr(Cls), Isrecv, Lex, Env, al_cons(al_cons([':after', Nt], Nb), Acc));
                false ->
                    Pr = xae_mod_pat_eval(al_car(Cl), nil, Env, Lex),
                    Npat = al_car(Pr),
                    Clex = al_cdr(Pr),
                    Nb_1 = xae_mod_rw_exprs(al_cdr(Cl), Clex, Env),
                    xae_mod_rw_match_cls(al_cdr(Cls), Isrecv, Lex, Env, al_cons(al_cons(Npat, Nb_1), Acc))
            end
    end.

%% Extends lexical scope with function parameter names and rewrites parameter type/refinement expressions (a bare-symbol
%% or dotted parameter list adds no names and keeps its tail, so the post-expansion validation rejects it like the compiler).
xae_mod_rw_params(Ps, Lex, Env) ->
    Nlex = case al_truthy(xae_proper_list_p(Ps)) of
        true -> xae_mod_add_syms_lex(xae_mod_params_binders(Ps, nil), Lex);
        false -> Lex
    end,
    al_cons(xae_mod_rw_params_loop(Ps, Nlex, Env, nil), Nlex).

%% Drops the &rest marker from a parameter list so only real binders (the typed rest binder included) shadow module names.
% -spec xae_mod_params_binders(list(any()), list(any())) -> list(any()).
xae_mod_params_binders(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xae_rest_marker_p(al_car(Ps))) of
            true -> xae_mod_params_binders(al_cdr(Ps), Acc);
            false -> xae_mod_params_binders(al_cdr(Ps), al_cons(al_car(Ps), Acc))
        end
    end.

%% Rewrites parameter type annotations and optional refinement predicates for each parameter entry, keeping a
%% bare-symbol or dotted tail verbatim.
xae_mod_rw_params_loop(Ps, Lex, Env, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> xae_rev_onto(Acc, Ps);
            false -> xae_mod_rw_params_loop(
                al_cdr(Ps),
                Lex,
                Env,
                al_cons(xae_mod_rw_param_spec(al_car(Ps), Lex, Env), Acc)
            )
        end
    end.

%% Rewrites one `(x T [pred])` parameter's type and refinement predicate, keeping any other shape verbatim (`(x)`,
%% `(x . T)`, extra elements, a dotted tail), like the compiler's xa-mod-rw-param-spec, so validation still rejects it.
xae_mod_rw_param_spec(P, Lex, Env) ->
    case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P))) of
        true ->
            Nt = xae_mod_rw_type_lex(al_car(al_cdr(P)), xae_mod_env_tpset(Env), Env, Lex),
            Tl = al_cdr(al_cdr(P)),
            case (is_list(Tl) andalso Tl =/= []) of
                true -> [al_car(P) | [Nt | al_cons(xae_mod_rw_expr(al_car(Tl), Lex, Env), al_cdr(Tl))]];
                false -> [al_car(P) | al_cons(Nt, Tl)]
            end;
        false -> P
    end.

al_toplevel() ->
    xae_def_b('xae-b-f64-fma', "f64-fma", fun xae_fma64/3, ['f64num-f64', 'f64num-f64', 'f64num-f64']),
    xae_def_b('xae-b-f32-fma', "f32-fma", fun xae_fma32/3, ['f64num-f64', 'f64num-f64', 'f64num-f64']),
    xae_def_b('xae-b-f64-floor', "f64-floor", 'f64-floor', [f64num]),
    xae_def_b('xae-b-f64-ceil', "f64-ceil", 'f64-ceil', [f64num]),
    xae_def_b('xae-b-f64-trunc', "f64-trunc", 'f64-trunc', [f64num]),
    xae_def_b('xae-b-f16-widen', "f16-bits->f32", 'f16-bits->f32', [int]),
    xae_def_b('xae-b-f16-narrow', "f32->f16-bits", 'f32->f16-bits', ['f64num-f64']),
    xae_def_b('xae-b-cons', "cons", cons, [any, any]),
    xae_def_b('xae-b-null', "null", null, [any]),
    xae_def_b('xae-b-not', "not", 'not', [any]),
    xae_def_b('xae-b-pairp', "pairp", pairp, [any]),
    xae_def_b('xae-b-symbolp', "symbolp", symbolp, [any]),
    xae_def_b('xae-b-stringp', "stringp", stringp, [any]),
    xae_def_b('xae-b-numberp', "numberp", numberp, [any]),
    xae_def_b('xae-b-eq', "eq", eq, [any, any]),
    xae_def_b('xae-b-reverse', "reverse", reverse, [any]),
    xae_def_b('xae-b-length', "length", fun xae_length_val/1, [any]),
    xae_def_b('xae-b-assoc', "assoc", fun xae_assoc_loop/2, [any, any]),
    xae_def_b('xae-b-member', "member", fun xae_member_loop/2, [any, any]),
    xae_def_b_num_cmp('xae-b-lt', "<", '<', 'f64<'),
    xae_def_b_num_cmp('xae-b-gt', ">", '>', 'f64>'),
    xae_def_b('xae-b-le', "<=", '<=', [int, int]),
    xae_def_b('xae-b-ge', ">=", '>=', [int, int]),
    xae_def_b_num_cmp('xae-b-num-eq', "=", '=', 'f64='),
    xae_def_b('xae-b-string-length', "string-length", len, [str]),
    xae_def_b_ref('xae-b-string-ref', "string-ref", str, idx, len, 'string-ref'),
    xae_def_b('xae-b-substring', "substring", sub, [str, idx, idx]),
    xae_def_b('xae-b-sha256', "sha256", sha256, [str]),
    xae_def_b('xae-b-hmac-sha256', "hmac-sha256", 'hmac-sha256', [str, str]),
    xae_def_b('xae-b-string-downcase', "string-downcase", 'string-downcase', [str]),
    xae_def_b('xae-b-char-code', "char-code", 'char-code', [str]),
    xae_def_b('xae-b-string-to-symbol', "string-to-symbol", sym, [str]),
    xae_def_b('xae-b-string-to-number', "string-to-number", int, [str]),
    xae_def_b('xae-b-number-to-string', "number-to-string", str, [int]),
    xae_def_b_ref('xae-b-char-code-at', "char-code-at", str, idx, len, at),
    xae_def_b('xae-b-strbuf-new', "strbuf-new", 'strbuf-new', [any]),
    xae_def_b('xae-b-strbufp', "strbufp", strbufp, [any]),
    xae_def_b('xae-b-strbuf-len', "strbuf-len", 'strbuf-len', [any]),
    xae_def_b('xae-b-strbuf-push-byte', "strbuf-push-byte!", 'strbuf-push-byte!', [any, any]),
    xae_def_b('xae-b-strbuf-push-str', "strbuf-push-str!", 'strbuf-push-str!', [any, any]),
    xae_def_b('xae-b-strbuf-push-i64', "strbuf-push-i64!", 'strbuf-push-i64!', [any, any]),
    xae_def_b('xae-b-strbuf-to-str', "strbuf-to-str", 'strbuf-to-str', [any]),
    xae_def_b('xae-b-strbuf-clear', "strbuf-clear!", 'strbuf-clear!', [any]),
    xae_def_b(
        'xae-b-strbuf-push-backref',
        "strbuf-push-backref!",
        'strbuf-push-backref!',
        [any, any, any]
    ),
    xae_def_b_cap('xae-b-write-file', "write-file", '!fs', 'write-file', [str, str]),
    xae_def_b_cap('xae-b-write-stdout', "write-stdout", '!io', 'write-stdout', [str]),
    xae_def_b_cap('xae-b-append-file', "append-file", '!fs', 'append-file', [str, str]),
    xae_def_b_cap('xae-b-read-line', "read-line", '!io', 'read-line', []),
    xae_def_b_cap('xae-b-cli-args', "cli-args", '!io', 'cli-args', []),
    xae_def_b('xae-b-format-sexp', "format-sexp", 'xae-format-sexp', [any]),
    xae_def_b('xae-b-format-program', "format-program", 'xae-format-program', [any]),
    xae_def_b_ref('xae-b-vec-ref', "vec-ref", vec, cidx, fun xae_vec_len_val/1, fun xae_vec_ref_val/2),
    xae_def_b('xae-b-vec-len', "vec-len", fun xae_vec_len_val/1, [vec]),
    xae_def_b('xae-b-vecp', "vecp", 'xae-vecp', [any]),
    xae_def_b('xae-b-make-map', "make-map", map, []),
    xae_def_b('xae-b-map-len', "map-len", 'xae-map-len-val', [map]),
    xae_def_b('xae-b-mapp', "mapp", 'xae-mapp', [any]),
    xae_def_b('xae-b-bytes-byte', "bytes-byte", 'bytes-byte', [int]),
    xae_def_b('xae-b-bytes-u32', "bytes-u32", 'bytes-u32', [int]),
    xae_def_b('xae-b-bytes-u64', "bytes-u64", 'bytes-u64', [int]),
    xae_def_b_cap(
        'xae-b-bytes-write-file',
        "bytes-write-file",
        '!fs',
        'bytes-write-file',
        [str, str, idx]
    ),
    xae_def_b_bytes_at('xae-b-bytes-u32-at', "bytes-u32-at", 4, 'bytes-u32-at'),
    xae_def_b_bytes_at('xae-b-bytes-u64-at', "bytes-u64-at", 8, 'bytes-u64-at'),
    xae_def_b('xae-b-fx-add', "fx+", 'fx+', [idx, idx]),
    xae_def_b('xae-b-fx-mul', "fx*", 'fx*', [idx, idx]),
    xae_def_b_fx_divisor('xae-b-fx-div', "fx/", 'fx/'),
    xae_def_b_fx_divisor('xae-b-fx-mod', "fxmod", fxmod),
    xae_def_b('xae-b-fx-lt', "fx<", 'fx<', [idx, idx]),
    xae_def_b('xae-b-fx-gt', "fx>", 'fx>', [idx, idx]),
    xae_def_b('xae-b-fx-le', "fx<=", 'fx<=', [idx, idx]),
    xae_def_b('xae-b-fx-ge', "fx>=", 'fx>=', [idx, idx]),
    xae_def_b('xae-b-fx-eq', "fx=", 'fx=', [idx, idx]),
    xae_def_b('xae-b-fxand', "fxand", fxand, [idx, idx]),
    xae_def_b('xae-b-fxor', "fxor", fxor, [idx, idx]),
    xae_def_b('xae-b-fxxor', "fxxor", fxxor, [idx, idx]),
    xae_def_b('xae-b-fxshl', "fxshl", fxshl, [idx, idx]),
    xae_def_b('xae-b-fxshr', "fxshr", fxshr, [idx, idx]),
    xae_def_b_cap('xae-b-self', "self", '!actors', self, []),
    xae_def_b('xae-b-pidp', "pidp", pidp, [any]),
    xae_def_b_cap('xae-b-monitor', "monitor", '!actors', monitor, [pid]).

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

