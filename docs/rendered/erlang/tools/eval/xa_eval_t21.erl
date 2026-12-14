% [Alien pure view (erlang) | 91 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xae_t21_reg_builtins/1, xae_t21_dispatch/3, xae_t21_vlin_p/1, xae_t21_f64_lit_p/1, xae_t21_parse_data/2, xae_t21_len_shape_p/1, xae_t21_fmt_user/1, xae_t21_desc_suffix/1, xae_t21_desc_parse/1, xae_t21_norm_vec_len/2, xae_t21_chk_len_scope/3, xae_t21_vlin_pt_p/1, xae_t21_vlin_pt_kind/1, xae_t21_vlin_pt_lin/1, xae_t21_vlin_kind_ok_p/2, xae_t21_vlin_pt_name/1, xae_t21_chk_rec_field_no_lin/1, xae_t21_lenvar_to_sexp/1, xae_t21_roles_push_len/2, xae_t21_maybe_len_expr_p/1, xae_t21_nonneg_syn_p/1, xae_t21_sig_has_lin_p/2, xae_t21_chk_sig_anchors/2, xae_t21_check_entry_guards/4, xae_t21_ret_pt_p/1, xae_t21_ret_ok_p/2, xae_t21_rt_lenvar/3]).

%% Classifies a value into one of the six vector families (excluding raw structs and nan-maps), or nil.
% local
% -spec xae_t21_vecx_fam(any()) -> atom() | nil.
xae_t21_vecx_fam(V) ->
    case al_truthy(xae_plain_vec_p(V)) of
        true -> vec;
        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
            true -> i64;
            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                true -> f64;
                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                    true -> f32;
                    false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                        true -> i32;
                        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                            true -> u8;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Returns the element count of a classified vector value.
% local
% -spec xae_t21_vecx_len(atom(), any()) -> integer().
xae_t21_vecx_len(Fam, V) ->
    case Fam of
        vec -> al_len(V);
        i64 -> al_len(V);
        f64 -> al_len(V);
        f32 -> al_len(V);
        i32 -> al_len(V);
        _ -> al_len(V)
    end.

%% Returns the runtime maximum element count enforced for a vector family.
% local
% -spec xae_t21_vecx_max(atom()) -> integer().
xae_t21_vecx_max(Fam) ->
    case Fam of
        AlCase_1 when AlCase_1 =:= vec; AlCase_1 =:= i64; AlCase_1 =:= f64 -> 33554432;
        AlCase_2 when AlCase_2 =:= f32; AlCase_2 =:= i32 -> 134217724;
        _ -> 268435456
    end.

%% Tail-recursively copies `cnt` boxed vector slots from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !vec, -> !vec
% -spec xae_t21_copy_vec(list(), list(), integer(), integer(), integer()) -> list().
xae_t21_copy_vec(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_vec(
                vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Tail-recursively copies `cnt` i64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !i64-vec, -> !i64-vec
% -spec xae_t21_copy_i64(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
xae_t21_copy_i64(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_i64(
                i64_vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Tail-recursively copies `cnt` f64-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !f64-vec, -> !f64-vec
% -spec xae_t21_copy_f64(list(float()), list(float()), integer(), integer(), integer()) -> list(float()).
xae_t21_copy_f64(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_f64(
                f64_vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Tail-recursively copies `cnt` f32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !f32-vec, -> !f32-vec
% -spec xae_t21_copy_f32(list(float()), list(float()), integer(), integer(), integer()) -> list(float()).
xae_t21_copy_f32(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_f32(
                f32_vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Tail-recursively copies `cnt` i32-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !i32-vec, -> !i32-vec
% -spec xae_t21_copy_i32(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
xae_t21_copy_i32(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_i32(
                i32_vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Tail-recursively copies `cnt` u8-vec lanes from `src[s-off..]` into unique `dst[d-off..]`.
% local
% !unique: Dst: !u8-vec, -> !u8-vec
% -spec xae_t21_copy_u8(list(integer()), list(integer()), integer(), integer(), integer()) -> list(integer()).
xae_t21_copy_u8(Dst, Src, SOff, DOff, Cnt) ->
    case (Cnt =< 0) of
        true -> Dst;
        false ->
            xae_t21_copy_u8(
                u8_vec_set(Dst, DOff, al_at(Src, SOff)),
                Src,
                al_wrap((SOff + 1)),
                al_wrap((DOff + 1)),
                al_wrap((Cnt - 1))
            )
    end.

%% Allocates a fresh vector of `fam` containing `a[0..na)` followed by `b[0..nb)`.
% local
% -spec xae_t21_append_fam(atom(), any(), any(), integer(), integer()) -> any().
xae_t21_append_fam(Fam, A, B, Na, Nb) ->
    Tot = al_wrap((Na + Nb)),
    case Fam of
        vec -> xae_t21_copy_vec(xae_t21_copy_vec(al_vec(lists:duplicate(Tot, nil)), A, 0, 0, Na), B, 0, Na, Nb);
        i64 -> xae_t21_copy_i64(xae_t21_copy_i64(al_vec(lists:duplicate(Tot, 0)), A, 0, 0, Na), B, 0, Na, Nb);
        f64 -> xae_t21_copy_f64(xae_t21_copy_f64(al_vec(lists:duplicate(Tot, 0.0)), A, 0, 0, Na), B, 0, Na, Nb);
        f32 -> xae_t21_copy_f32(xae_t21_copy_f32(al_vec(lists:duplicate(Tot, 0.0)), A, 0, 0, Na), B, 0, Na, Nb);
        i32 -> xae_t21_copy_i32(xae_t21_copy_i32(al_vec(lists:duplicate(Tot, 0)), A, 0, 0, Na), B, 0, Na, Nb);
        _ -> xae_t21_copy_u8(xae_t21_copy_u8(al_vec(lists:duplicate(Tot, 0)), A, 0, 0, Na), B, 0, Na, Nb)
    end.

%% Allocates a fresh vector of `fam` containing `v[0..n)` followed by validated element `x`.
% local
% -spec xae_t21_push_fam(atom(), any(), integer(), any()) -> any().
xae_t21_push_fam(Fam, V, N, X) ->
    Tot = al_wrap((N + 1)),
    case Fam of
        vec -> vec_set(xae_t21_copy_vec(al_vec(lists:duplicate(Tot, nil)), V, 0, 0, N), N, X);
        i64 -> i64_vec_set(xae_t21_copy_i64(al_vec(lists:duplicate(Tot, 0)), V, 0, 0, N), N, X);
        f64 -> f64_vec_set(xae_t21_copy_f64(al_vec(lists:duplicate(Tot, 0.0)), V, 0, 0, N), N, X);
        f32 -> f32_vec_set(xae_t21_copy_f32(al_vec(lists:duplicate(Tot, 0.0)), V, 0, 0, N), N, X);
        i32 -> i32_vec_set(xae_t21_copy_i32(al_vec(lists:duplicate(Tot, 0)), V, 0, 0, N), N, X);
        _ -> u8_vec_set(xae_t21_copy_u8(al_vec(lists:duplicate(Tot, 0)), V, 0, 0, N), N, X)
    end.

%% Allocates a fresh vector of `fam` containing `v[lo..lo+cnt)`.
% local
% -spec xae_t21_sub_fam(atom(), any(), integer(), integer()) -> any().
xae_t21_sub_fam(Fam, V, Lo, Cnt) ->
    case Fam of
        vec -> xae_t21_copy_vec(al_vec(lists:duplicate(Cnt, nil)), V, Lo, 0, Cnt);
        i64 -> xae_t21_copy_i64(al_vec(lists:duplicate(Cnt, 0)), V, Lo, 0, Cnt);
        f64 -> xae_t21_copy_f64(al_vec(lists:duplicate(Cnt, 0.0)), V, Lo, 0, Cnt);
        f32 -> xae_t21_copy_f32(al_vec(lists:duplicate(Cnt, 0.0)), V, Lo, 0, Cnt);
        i32 -> xae_t21_copy_i32(al_vec(lists:duplicate(Cnt, 0)), V, Lo, 0, Cnt);
        _ -> xae_t21_copy_u8(al_vec(lists:duplicate(Cnt, 0)), V, Lo, 0, Cnt)
    end.

%% Validates an element for `vec-push` with exact compiled `<k>-set` error wording and signed 64-bit i64 lanes.
% local
% -spec xae_t21_chk_elem(atom(), any()) -> any().
xae_t21_chk_elem(Fam, X) ->
    case Fam of
        vec -> X;
        i64 -> case al_truthy(xae_fix64p(X)) of
            true -> X;
            false -> xae_raise("Expected integer")
        end;
        f64 -> case (is_float(X) orelse is_number(X)) of
            true -> X;
            false -> xae_raise(("expected an f64 value, got " ++ xae_type_name(X)))
        end;
        f32 -> case (is_float(X) orelse is_number(X)) of
            true -> X;
            false -> xae_raise("Expected integer")
        end;
        i32 -> case ((not is_number(X)) orelse is_float(X)) of
            true -> xae_raise("Expected integer");
            false -> case ((X < -2147483648) orelse (X > 2147483647)) of
                true -> xae_raise("i32 element out of range (expected -2147483648..2147483647)");
                false -> X
            end
        end;
        _ -> case ((not is_number(X)) orelse is_float(X)) of
            true -> xae_raise("Expected integer");
            false -> case ((X < 0) orelse (X > 255)) of
                true -> xae_raise("u8 element out of range (expected 0..255)");
                false -> X
            end
        end
    end.

%% Requires a 61-bit fixnum index for slicing forms, raising Runtime type error (precedence level 2) otherwise.
% local
% -spec xae_t21_req_fx(any()) -> integer().
xae_t21_req_fx(V) ->
    case (is_number(V) andalso (not is_float(V)) andalso al_truthy(xae_fix61p(V))) of
        true -> V;
        false -> xae_raise("Runtime type error")
    end.

%% Builtin handler for `vec-append`: checks arg0 kind, arg1 matching family, and family size cap before copying.
% local
xae_b_vec_append(Args) ->
    xae_arity2(Args, "vec-append"),
    A = al_car(Args),
    B = al_car(al_cdr(Args)),
    Fa = xae_t21_vecx_fam(A),
    case (Fa =:= nil orelse Fa =:= []) of
        true -> xae_raise("Runtime type error");
        false ->
            Fb = xae_t21_vecx_fam(B),
            case (not (Fa =:= Fb)) of
                true -> xae_raise("Runtime type error");
                false ->
                    Na = xae_t21_vecx_len(Fa, A),
                    Nb = xae_t21_vecx_len(Fa, B),
                    case ((Na + Nb) > xae_t21_vecx_max(Fa)) of
                        true -> xae_raise("Index out of bounds");
                        false -> xae_t21_append_fam(Fa, A, B, Na, Nb)
                    end
            end
    end.

%% Builtin handler for `vec-push`: checks arg0 kind, element conversion, and family size cap before copying.
% local
xae_b_vec_push(Args) ->
    xae_arity2(Args, "vec-push"),
    V = al_car(Args),
    Fam = xae_t21_vecx_fam(V),
    case (Fam =:= nil orelse Fam =:= []) of
        true -> xae_raise("Runtime type error");
        false ->
            X = xae_t21_chk_elem(Fam, al_car(al_cdr(Args))),
            N = xae_t21_vecx_len(Fam, V),
            case ((N + 1) > xae_t21_vecx_max(Fam)) of
                true -> xae_raise("Index out of bounds");
                false -> xae_t21_push_fam(Fam, V, N, X)
            end
    end.

%% Builtin handler for `vec-sub`: checks arg0 kind, fixnum lo/hi, and 0 <= lo <= hi <= len before copying.
% local
xae_b_vec_sub(Args) ->
    xae_arity3(Args, "vec-sub"),
    V = al_car(Args),
    Fam = xae_t21_vecx_fam(V),
    case (Fam =:= nil orelse Fam =:= []) of
        true -> xae_raise("Runtime type error");
        false ->
            Lo = xae_t21_req_fx(al_car(al_cdr(Args))),
            Hi = xae_t21_req_fx(al_nth(2, Args)),
            N = xae_t21_vecx_len(Fam, V),
            case ((Lo < 0) orelse (Hi < Lo) orelse (Hi > N)) of
                true -> xae_raise("Index out of bounds");
                false -> xae_t21_sub_fam(Fam, V, Lo, al_wrap((Hi - Lo)))
            end
    end.

%% Builtin handler for `vec-take` and `vec-drop`: checks arg0 kind, fixnum k, and 0 <= k <= len before slicing.
% local
% -spec xae_b_vec_take_drop(boolean(), string(), any()) -> any().
xae_b_vec_take_drop(IsTake, Bname, Args) ->
    xae_arity2(Args, Bname),
    V = al_car(Args),
    Fam = xae_t21_vecx_fam(V),
    case (Fam =:= nil orelse Fam =:= []) of
        true -> xae_raise("Runtime type error");
        false ->
            K = xae_t21_req_fx(al_car(al_cdr(Args))),
            N = xae_t21_vecx_len(Fam, V),
            case ((K < 0) orelse (K > N)) of
                true -> xae_raise("Index out of bounds");
                false ->
                    xae_t21_sub_fam(
                        Fam,
                        V,
                        case al_truthy(IsTake) of
                            true -> 0;
                            false -> K
                        end,
                        case al_truthy(IsTake) of
                            true -> K;
                            false -> al_wrap((N - K))
                        end
                    )
            end
    end.

%% Builtin handler for `vec-tail`: checks arg0 kind and 1 <= len before returning slice [1, len).
% local
xae_b_vec_tail(Args) ->
    V = xae_arity1(Args, "vec-tail"),
    Fam = xae_t21_vecx_fam(V),
    case (Fam =:= nil orelse Fam =:= []) of
        true -> xae_raise("Runtime type error");
        false ->
            N = xae_t21_vecx_len(Fam, V),
            case (N < 1) of
                true -> xae_raise("Index out of bounds");
                false -> xae_t21_sub_fam(Fam, V, 1, al_wrap((N - 1)))
            end
    end.

%% Registers the six Wave-T21 Pillar C vector builtins in the global evaluator binding map.
% -spec xae_t21_reg_builtins(xae_sym_map()) -> xae_sym_map().
xae_t21_reg_builtins(M) ->
    xae_reg_builtins(M, ['vec-append', 'vec-push', 'vec-sub', 'vec-take', 'vec-drop', 'vec-tail']).

%% Dispatches the six Wave-T21 Pillar C vector builtins from `xae-dispatch-pure-tail`.
xae_t21_dispatch(Bname, ArgVals, Genv) ->
    case Bname of
        'vec-append' -> xae_b_vec_append(ArgVals);
        'vec-push' -> xae_b_vec_push(ArgVals);
        'vec-sub' -> xae_b_vec_sub(ArgVals);
        'vec-take' -> xae_b_vec_take_drop(true, "vec-take", ArgVals);
        'vec-drop' -> xae_b_vec_take_drop(nil, "vec-drop", ArgVals);
        _ -> xae_b_vec_tail(ArgVals)
    end.

%% Recognizes a canonical compound linear length slot `("lin" c0 ((v1 . c1) ...))`.
% -spec xae_t21_vlin_p(any()) -> boolean().
xae_t21_vlin_p(X) ->
    ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= "lin")).

%% Recognizes a reader/normalizer float literal (`4.0` or `(quote 4.0)` after `xae-norm-f64-lits`).
% -spec xae_t21_f64_lit_p(any()) -> boolean().
xae_t21_f64_lit_p(X) ->
    (is_float(X) orelse
        ((is_list(X) andalso X =/= []) andalso
            (al_car(X) =:= quote) andalso
            al_pairp(al_cdr(X)) andalso
            al_null(al_cdr(al_cdr(X))) andalso
            is_float(al_car(al_cdr(X))))).

%% Tests whether `x` is an integer literal (fixnum or BigInt, not float).
% local
% -spec xae_t21_int_lit_p(any()) -> boolean().
xae_t21_int_lit_p(X) ->
    (is_number(X) andalso (not is_float(X))).

%% Checks whether integer `x` lies within the signed bound `[-lim, lim]`.
% local
% -spec xae_t21_in_bound_p(any(), integer()) -> boolean().
xae_t21_in_bound_p(X, Lim) ->
    case al_truthy(xae_t21_int_lit_p(X)) of
        true ->
            ((X >= (0 - Lim)) andalso (X =< Lim));
        false -> nil
    end.

%% Compares two strings lexicographically by byte value, returning -1, 0, or 1.
% local
% -spec xae_t21_str_cmp_loop(string(), string(), integer(), integer(), integer()) -> integer().
xae_t21_str_cmp_loop(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> 0;
        false -> case (I >= Na) of
            true -> -1;
            false -> case (I >= Nb) of
                true -> 1;
                false -> Ca = al_at(A, I),
                Cb = al_at(B, I),
                case (Ca < Cb) of
                    true -> -1;
                    false -> case (Ca > Cb) of
                        true -> 1;
                        false -> xae_t21_str_cmp_loop(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% Lexicographic string comparator for sorting canonical linear length variables by lowercase name.
% local
% -spec xae_t21_str_cmp(string(), string()) -> integer().
xae_t21_str_cmp(A, B) ->
    xae_t21_str_cmp_loop(A, B, 0, al_len(A), al_len(B)).

%% Expands a canonical slot (integer, variable string, or `("lin" c ts)`) into `(c ts)`.
% local
xae_t21_parts(X) ->
    case al_truthy(xae_t21_vlin_p(X)) of
        true -> al_cdr(X);
        false -> case al_truthy(xae_t21_int_lit_p(X)) of
            true -> [X, nil];
            false -> case is_list(X) of
                true -> [0, [al_cons(X, 1)]];
                false -> nil
            end
        end
    end.

%% Inserts signed term `(v . c)` into sorted alist `ts`, merging equal keys and dropping zero terms.
% local
% -spec xae_t21_insert(string(), integer(), any(), any()) -> any().
xae_t21_insert(V, C, Ts, Acc) ->
    case (C == 0) of
        true -> al_cons(true, (lists:reverse(Acc) ++ Ts));
        false -> case (Ts =:= nil orelse Ts =:= []) of
            true -> al_cons(true, lists:reverse(al_cons(al_cons(V, C), Acc)));
            false -> E = al_car(Ts),
            Cmp = xae_t21_str_cmp(V, al_car(E)),
            case (Cmp < 0) of
                true -> al_cons(true, (lists:reverse(al_cons(al_cons(V, C), Acc)) ++ Ts));
                false -> case (Cmp > 0) of
                    true -> xae_t21_insert(V, C, al_cdr(Ts), al_cons(E, Acc));
                    false -> N = (C + al_cdr(E)),
                    case (not al_truthy(xae_t21_in_bound_p(N, 1073741824))) of
                        true -> nil;
                        false -> case (N == 0) of
                            true -> al_cons(true, (lists:reverse(Acc) ++ al_cdr(Ts)));
                            false -> al_cons(true, (lists:reverse(al_cons(al_cons(V, N), Acc)) ++ al_cdr(Ts)))
                        end
                    end
                end
            end
        end
    end.

%% Merges all `(v . c)` terms in `xs` into sorted alist `ts`, returning nil on intermediate overflow.
% local
xae_t21_insert_all(Xs, Ts) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Ts);
        false ->
            It = al_car(Xs),
            C = al_cdr(It),
            R = case al_truthy(xae_t21_in_bound_p(C, 1073741824)) of
                true -> xae_t21_insert(al_car(It), C, Ts, nil);
                false -> nil
            end,
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> xae_t21_insert_all(al_cdr(Xs), al_cdr(R))
            end
    end.

%% Checks that every term coefficient in `ts` stays within `[-lim, lim]`.
% local
% -spec xae_t21_coeffs_in_bound_p(any(), integer()) -> boolean().
xae_t21_coeffs_in_bound_p(Ts, Lim) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case al_truthy(xae_t21_in_bound_p(al_cdr(al_car(Ts)), Lim)) of
            true -> xae_t21_coeffs_in_bound_p(al_cdr(Ts), Lim);
            false -> nil
        end
    end.

%% Collapses a canonical `(c ts)` pair to an integer or atomic variable string when possible.
% local
xae_t21_collapse(C, Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> C;
        false -> case ((C == 0) andalso al_null(al_cdr(Ts)) andalso (al_cdr(al_car(Ts)) == 1)) of
            true -> al_car(al_car(Ts));
            false -> ["lin", C, Ts]
        end
    end.

%% Scales every coefficient in work term list `ts` by `k` under the 2^30 intermediate limit.
% local
xae_t21_scale_terms(Ts, K, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            N = (K * al_cdr(al_car(Ts))),
            case al_truthy(xae_t21_in_bound_p(N, 1073741824)) of
                true ->
                    xae_t21_scale_terms(
                        al_cdr(Ts),
                        K,
                        case (N == 0) of
                            true -> Acc;
                            false -> al_cons(al_cons(al_car(al_car(Ts)), N), Acc)
                        end
                    );
                false -> nil
            end
    end.

%% Adds two bounded work forms `(c ts)` under the 2^30 intermediate limit and 16-term cap.
% local
xae_t21_work_add(A, B) ->
    case (al_truthy(A) andalso al_truthy(B)) of
        true ->
            C = (al_car(A) + al_car(B)),
            R = xae_t21_insert_all(al_car(al_cdr(B)), al_car(al_cdr(A))),
            case (al_truthy(R) andalso
                al_truthy(xae_t21_in_bound_p(C, 1073741824)) andalso
                (xae_proper_list_len_loop(al_cdr(R), 0) =< 16)) of
                true -> [C, al_cdr(R)];
                false -> nil
            end;
        false -> nil
    end.

%% Scales a bounded work form `(c ts)` by `k` under the 2^30 intermediate limit.
% local
xae_t21_work_scale(A, K) ->
    case (al_truthy(A) andalso al_truthy(xae_t21_in_bound_p(K, 1073741824))) of
        true ->
            C = (al_car(A) * K),
            R = xae_t21_scale_terms(al_car(al_cdr(A)), K, nil),
            case (al_truthy(R) andalso al_truthy(xae_t21_in_bound_p(C, 1073741824))) of
                true -> [C, al_cdr(R)];
                false -> nil
            end;
        false -> nil
    end.

%% Finalizes a work form into a canonical slot only when constant and coefficients lie within [-1048576, 1048576].
% local
xae_t21_work_slot(W) ->
    case (al_truthy(W) andalso
        al_truthy(xae_t21_in_bound_p(al_car(W), 1048576)) andalso
        al_truthy(xae_t21_coeffs_in_bound_p(al_car(al_cdr(W)), 1048576))) of
        true -> xae_t21_collapse(al_car(W), al_car(al_cdr(W)));
        false -> nil
    end.

%% Raises C7 when a declared length expression exceeds parse, variable, or canonicalization budgets.
% local
xae_t21_budget_error(Expr) ->
    xae_raise(("Type error: length " ++ xae_format_sexp(Expr) ++ " exceeds the length budget")).

%% Raises C1 when a declared length literal or folded constant is negative.
% local
xae_t21_negative_error(N) ->
    xae_raise(("Type error: length " ++ al_str(N) ++ " is negative")).

%% Pushes operand nodes onto the bounded parser scan worklist with incremented depth.
% local
% -spec xae_t21_push_nodes(any(), integer(), any()) -> any().
xae_t21_push_nodes(Xs, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xae_t21_push_nodes(al_cdr(Xs), Depth, al_cons(al_cons(al_car(Xs), Depth), Acc))
    end.

%% Scans a length expression for the 32-node, depth-8, and 8-distinct-variable budgets, collecting all source names.
% local
% -spec xae_t21_scan(any(), integer(), any(), any(), boolean()) -> any().
xae_t21_scan(Pending, Count, Names, Expr, Signed) ->
    case (Pending =:= nil orelse Pending =:= []) of
        true -> Ks = maps:keys(Names),
        case (xae_proper_list_len_loop(Ks, 0) > 8) of
            true -> xae_t21_budget_error(Expr);
            false -> Ks
        end;
        false -> case ((Count >= 32) orelse (al_cdr(al_car(Pending)) > 8)) of
            true -> xae_t21_budget_error(Expr);
            false -> Node = al_car(al_car(Pending)),
            Depth = al_cdr(al_car(Pending)),
            Rem = al_cdr(Pending),
            Nm = case al_truthy(xae_t12_len_sym_p(Node)) of
                true -> string:lowercase(al_str(Node));
                false -> nil
            end,
            case al_truthy(xae_t21_f64_lit_p(Node)) of
                true -> xae_t21_budget_error(Expr);
                false -> case ((is_list(Node) andalso Node =/= []) andalso al_truthy(xae_case_proper_p(Node))) of
                    true -> xae_t21_scan(
                        xae_t21_push_nodes(al_cdr(Node), al_wrap((Depth + 1)), Rem),
                        al_wrap((Count + 1)),
                        Names,
                        Expr,
                        Signed
                    );
                    false -> case (al_truthy(xae_t21_int_lit_p(Node)) andalso (not al_truthy(Signed)) andalso (Node < 0)) of
                        true -> xae_t21_negative_error(Node);
                        false -> xae_t21_scan(
                            Rem,
                            al_wrap((Count + 1)),
                            case (Nm =:= nil orelse Nm =:= []) of
                                true -> Names;
                                false -> al_put(Names, Nm, true)
                            end,
                            Expr,
                            Signed
                        )
                    end
                end
            end
        end
    end.

%% Reduces a variadic `+` sum of length subexpressions into a bounded work form.
% local
% -spec xae_t21_parse_sum(any(), any(), any(), boolean()) -> any().
xae_t21_parse_sum(Xs, W, Expr, Signed) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (W =:= nil orelse W =:= [])) of
        true -> W;
        false ->
            xae_t21_parse_sum(
                al_cdr(Xs),
                xae_t21_work_add(W, xae_t21_parse_work(al_car(Xs), Expr, Signed)),
                Expr,
                Signed
            )
    end.

%% Normalizes one compound length operator (`+`, `-`, `*`), raising exact C2/C7/C8 diagnostics on invalid forms.
% local
% -spec xae_t21_parse_op(any(), any(), boolean()) -> any().
xae_t21_parse_op(X, Expr, Signed) ->
    Op = case (is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
        true -> string:lowercase(al_str(al_car(X)));
        false -> xae_format_sexp(al_car(X))
    end,
    Xs = al_cdr(X),
    N = xae_proper_list_len_loop(Xs, 0),
    case (Op =:= "+") of
        true -> case ((N >= 2) andalso (N =< 8)) of
            true -> xae_t21_parse_sum(Xs, [0, nil], Expr, Signed);
            false -> xae_t21_budget_error(Expr)
        end;
        false -> case (Op =:= "-") of
            true -> case (N =:= 2) of
                true ->
                    xae_t21_work_add(
                        xae_t21_parse_work(al_car(Xs), Expr, Signed),
                        xae_t21_work_scale(xae_t21_parse_work(al_car(al_cdr(Xs)), Expr, Signed), -1)
                    );
                false -> xae_t21_budget_error(Expr)
            end;
            false -> case (Op =:= "*") of
                true -> case (not (N =:= 2)) of
                    true -> xae_t21_budget_error(Expr);
                    false -> case al_truthy(xae_t21_in_bound_p(al_car(Xs), 1048576)) of
                        true -> xae_t21_work_scale(xae_t21_parse_work(al_car(al_cdr(Xs)), Expr, Signed), al_car(Xs));
                        false -> case al_truthy(xae_t21_in_bound_p(al_car(al_cdr(Xs)), 1048576)) of
                            true -> xae_t21_work_scale(xae_t21_parse_work(al_car(Xs), Expr, Signed), al_car(al_cdr(Xs)));
                            false -> case (al_truthy(xae_t21_int_lit_p(al_car(Xs))) orelse
                                al_truthy(xae_t21_int_lit_p(al_car(al_cdr(Xs))))) of
                                true -> xae_t21_budget_error(Expr);
                                false -> xae_raise(("Type error: nonlinear length " ++ xae_format_sexp(X) ++ ": a length may multiply a variable only by a non-negative integer literal"))
                            end
                        end
                    end
                end;
                false -> xae_raise(("Type error: " ++ Op ++ " is not a length operator; lengths use +, - and * by an integer literal"))
            end
        end
    end.

%% Parses a length subexpression into a bounded work form `(c ts)`.
% local
% -spec xae_t21_parse_work(any(), any(), boolean()) -> any().
xae_t21_parse_work(X, Expr, Signed) ->
    Nm = case al_truthy(xae_t12_len_sym_p(X)) of
        true -> string:lowercase(al_str(X));
        false -> nil
    end,
    case al_truthy(xae_t21_f64_lit_p(X)) of
        true -> xae_t21_budget_error(Expr);
        false -> case al_truthy(xae_t21_in_bound_p(X, 1048576)) of
            true -> [X, nil];
            false -> case al_truthy(xae_t21_int_lit_p(X)) of
                true -> xae_t21_budget_error(Expr);
                false -> case (not (Nm =:= nil orelse Nm =:= [])) of
                    true -> [0, [al_cons(Nm, 1)]];
                    false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xae_case_proper_p(X))) of
                        true -> xae_t21_parse_op(X, Expr, Signed);
                        false -> xae_raise(("Type error: " ++ xae_format_sexp(X) ++ " is not a length operator; lengths use +, - and * by an integer literal"))
                    end
                end
            end
        end
    end.

%% Parses and canonicalizes a length expression, returning `(slot source-names)` or raising exact C1/C2/C7/C8.
% -spec xae_t21_parse_data(any(), boolean()) -> any().
xae_t21_parse_data(Expr, Signed) ->
    Names = xae_t21_scan([al_cons(Expr, 1)], 0, #{}, Expr, Signed),
    Slot = xae_t21_work_slot(xae_t21_parse_work(Expr, Expr, Signed)),
    case (Slot =:= nil orelse Slot =:= []) of
        true -> xae_t21_budget_error(Expr);
        false -> case ((not al_truthy(Signed)) andalso al_truthy(xae_t21_int_lit_p(Slot)) andalso (Slot < 0)) of
            true -> xae_t21_negative_error(Slot);
            false -> [Slot, Names]
        end
    end.

%% Non-raising shape check recognizing compound linear length expressions (`+`, `-`, `*`) for type disambiguation.
% -spec xae_t21_len_shape_p(any()) -> boolean().
xae_t21_len_shape_p(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xae_case_proper_p(X)) of
                true ->
                    case is_atom(al_car(X)) of
                        true ->
                            case (not al_null(al_car(X))) of
                                true ->
                                    begin
                                        Op = string:lowercase(al_str(al_car(X))),
                                        ((Op =:= "+") orelse (Op =:= "-") orelse (Op =:= "*"))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Chunks sums with more than eight terms into deterministic right-associated seven-term groups.
% local
% -spec xae_t21_sum_tail(any(), integer()) -> any().
xae_t21_sum_tail(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case ((N =:= 0) andalso al_pairp(al_cdr(Xs))) of
            true -> [al_cons('+', xae_t21_sum_tail(Xs, 7))];
            false -> al_cons(al_car(Xs), xae_t21_sum_tail(al_cdr(Xs), al_wrap((N - 1))))
        end
    end.

%% Formats a list of summands into an atomic expression or a bounded `+` S-expression.
% local
xae_t21_sum_tree(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> 0;
        false -> case al_null(al_cdr(Xs)) of
            true -> al_car(Xs);
            false -> case (xae_proper_list_len_loop(Xs, 0) =< 8) of
                true -> al_cons('+', Xs);
                false -> al_cons('+', xae_t21_sum_tail(Xs, 7))
            end
        end
    end.

%% Collects printed terms matching `sign` (0: all signed, 1: positive, -1: negated negative).
% local
% -spec xae_t21_print_terms(any(), integer(), any()) -> any().
xae_t21_print_terms(Ts, Sign, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Ts),
            C = al_cdr(It),
            V = al_sym(al_car(It)),
            K = case (Sign =:= -1) of
                true -> (0 - C);
                false -> C
            end,
            xae_t21_print_terms(
                al_cdr(Ts),
                Sign,
                case ((Sign =:= 0) orelse (K > 0)) of
                    true ->
                        al_cons(case (K == 1) of
                    true -> V;
                    false -> ['*', K, V]
                end, Acc);
                    false -> Acc
                end
            )
    end.

%% Formats a canonical length slot into grammar-valid user-facing text without negative literals.
% -spec xae_t21_fmt_user(any()) -> string().
xae_t21_fmt_user(X) ->
    W = xae_t21_parts(X),
    C = al_car(W),
    Ts = al_car(al_cdr(W)),
    Ps = xae_t21_print_terms(
        Ts,
        1,
        case (C > 0) of
            true -> [C];
            false -> nil
        end
    ),
    Ns = xae_t21_print_terms(
        Ts,
        -1,
        case (C < 0) of
            true -> [(0 - C)];
            false -> nil
        end
    ),
    xae_format_sexp(
        case (Ns =:= nil orelse Ns =:= []) of
            true -> xae_t21_sum_tree(Ps);
            false -> ['-', xae_t21_sum_tree(Ps), xae_t21_sum_tree(Ns)]
        end
    ).

%% Encodes a compound canonical slot using the uppercase `#L:` prefix unreachable by lowercased variable names.
% -spec xae_t21_desc_suffix(any()) -> string().
xae_t21_desc_suffix(Lin) ->
    C = al_car(al_cdr(Lin)),
    Ts = al_nth(2, Lin),
    Xs = xae_t21_print_terms(
        Ts,
        0,
        case (C == 0) of
            true -> nil;
            false -> [C]
        end
    ),
    ("#L:" ++ xae_format_sexp(xae_t21_sum_tree(Xs))).

%% Parses a `#L:...` descriptor suffix back into its canonical compound length slot, or nil.
% -spec xae_t21_desc_parse(string()) -> any().
xae_t21_desc_parse(Suf) ->
    case ((al_len(Suf) >= 3) andalso al_truthy(string_eq_at(Suf, 0, "#L:"))) of
        true -> al_car(xae_t21_parse_data(al_car(parse_lisp(al_sub(Suf, 3, al_len(Suf)))), true));
        false -> nil
    end.

%% Normalizes a compound length argument of `(vec T L)` or `(<fam> L)` into its runtime descriptor.
% -spec xae_t21_norm_vec_len(string(), any()) -> string().
xae_t21_norm_vec_len(Kind, Expr) ->
    Slot = al_car(xae_t21_parse_data(Expr, nil)),
    case al_truthy(xae_t21_vlin_p(Slot)) of
        true -> (xae_t12_len_pfx(Kind) ++ xae_t21_desc_suffix(Slot));
        false -> case is_list(Slot) of
            true -> xae_t12_lenvar_pt(Kind, al_sym(Slot));
            false -> (xae_t12_len_pfx(Kind) ++ al_str(Slot))
        end
    end.

%% Validates that every source variable in a compound length (including cancelled ones) is declared in `tpset`.
% local
xae_t21_chk_names(Ns, Tpset, Texpr) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> true;
        false -> case al_truthy(xae_lr_tp_p(Tpset, al_car(Ns))) of
            true -> xae_t21_chk_names(al_cdr(Ns), Tpset, Texpr);
            false -> xae_raise(("Type error: undeclared length variable " ++ al_car(Ns) ++ " in " ++ xae_format_sexp(Texpr)))
        end
    end.

%% Validates variable scoping for an atomic or compound length slot against the enclosing header's `tpset`.
xae_t21_chk_len_scope(X, Tpset, Texpr) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_t21_chk_names(al_car(al_cdr(xae_t21_parse_data(X, nil))), Tpset, Texpr);
        false -> xae_t12_chk_lenvar_scope(X, Tpset, Texpr)
    end.

%% Extracts the base vector family head from a length-indexed descriptor prefix, or nil.
% local
% -spec xae_t21_pfx_kind(string()) -> string() | nil.
xae_t21_pfx_kind(Pt) ->
    case al_truthy(xae_str_pfx_p(Pt, "vecn:")) of
        true -> "vec";
        false -> case al_truthy(xae_str_pfx_p(Pt, "f64vn:")) of
            true -> "f64-vec";
            false -> case al_truthy(xae_str_pfx_p(Pt, "i64vn:")) of
                true -> "i64-vec";
                false -> case al_truthy(xae_str_pfx_p(Pt, "f32vn:")) of
                    true -> "f32-vec";
                    false -> case al_truthy(xae_str_pfx_p(Pt, "i32vn:")) of
                        true -> "i32-vec";
                        false -> case al_truthy(xae_str_pfx_p(Pt, "u8vn:")) of
                            true -> "u8-vec";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Extracts the suffix after the first colon in a length-indexed vector descriptor.
% local
% -spec xae_t21_pt_suffix(string()) -> string().
xae_t21_pt_suffix(Pt) ->
    Ci = string_find(Pt, ":", 0),
    case (Ci >= 0) of
        true -> al_sub(Pt, al_wrap((Ci + 1)), al_len(Pt));
        false -> ""
    end.

%% Recognizes a non-optional compound-length vector descriptor (`vecn:#L:...`, `f64vn:#L:...`, etc.).
% -spec xae_t21_vlin_pt_p(any()) -> boolean().
xae_t21_vlin_pt_p(Pt) ->
    case is_list(Pt) of
        true ->
            case (not al_null(xae_t21_pfx_kind(Pt))) of
                true ->
                    begin
                        Suf = xae_t21_pt_suffix(Pt),
                        case (al_len(Suf) >= 3) of true -> string_eq_at(Suf, 0, "#L:"); false -> nil end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Returns the vector family head of a plain or optional compound-length descriptor, or nil.
% -spec xae_t21_vlin_pt_kind(any()) -> string() | nil.
xae_t21_vlin_pt_kind(Pt) ->
    case (not is_list(Pt)) of
        true -> nil;
        false ->
            Inner = case al_truthy(xae_str_pfx_p(Pt, "opt:")) of
                true -> al_sub(Pt, 4, al_len(Pt));
                false -> Pt
            end,
            case al_truthy(xae_t21_vlin_pt_p(Inner)) of
                true -> xae_t21_pfx_kind(Inner);
                false -> nil
            end
    end.

%% Recovers the canonical compound length slot from a plain or optional descriptor, or nil.
xae_t21_vlin_pt_lin(Pt) ->
    case (not is_list(Pt)) of
        true -> nil;
        false ->
            Inner = case al_truthy(xae_str_pfx_p(Pt, "opt:")) of
                true -> al_sub(Pt, 4, al_len(Pt));
                false -> Pt
            end,
            case al_truthy(xae_t21_vlin_pt_p(Inner)) of
                true -> xae_t21_desc_parse(xae_t21_pt_suffix(Inner));
                false -> nil
            end
    end.

%% Checks the runtime vector family kind for a compound-length descriptor.
% -spec xae_t21_vlin_kind_ok_p(string(), any()) -> boolean().
xae_t21_vlin_kind_ok_p(Pt, V) ->
    K = xae_t21_pfx_kind(Pt),
    case (K =:= "vec") of
        true -> xae_plain_vec_p(V);
        false -> case (K =:= "f64-vec") of
            true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
            false -> case (K =:= "i64-vec") of
                true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                false -> case (K =:= "f32-vec") of
                    true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                    false -> case (K =:= "i32-vec") of
                        true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                        false -> case (K =:= "u8-vec") of
                            true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Formats a compound-length descriptor into readable user-facing type text for diagnostics.
% -spec xae_t21_vlin_pt_name(string()) -> string().
xae_t21_vlin_pt_name(Pt) ->
    K = xae_t21_pfx_kind(Pt),
    Lin = xae_t21_desc_parse(xae_t21_pt_suffix(Pt)),
    Ls = xae_t21_fmt_user(Lin),
    case (K =:= nil orelse K =:= []) of
        true -> Pt;
        false -> case (K =:= "vec") of
            true -> ("(vec _ " ++ Ls ++ ")");
            false -> ("(" ++ K ++ " " ++ Ls ++ ")")
        end
    end.

%% Rejects any compound length expression nested inside a record field type with exact C9 wording.
% -spec xae_t21_chk_rec_field_no_lin(any()) -> boolean().
xae_t21_chk_rec_field_no_lin(Ft) ->
    xae_t21_chk_rec_field_loop([Ft]).

%% Iterative worklist enforcing atomic-only vector lengths inside record fields.
% local
% -spec xae_t21_chk_rec_field_loop(any()) -> boolean().
xae_t21_chk_rec_field_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((not (is_list(X) andalso X =/= [])) orelse al_truthy(xae_t12_quote_type_p(X))) of
                true -> xae_t21_chk_rec_field_loop(Rem);
                false -> case (is_atom(al_car(X)) andalso (not al_null(al_car(X))) andalso al_truthy(xae_case_proper_p(X))) of
                    true -> Hs = xae_unbang_type_str(al_car(X)),
                    Args = al_cdr(X),
                    N = xae_proper_list_len_loop(Args, 0),
                    case ((Hs =:= "vec") andalso (N =:= 2) andalso al_pairp(al_car(al_cdr(Args)))) of
                        true -> xae_raise(("Type error: record field length " ++ xae_format_sexp(al_car(al_cdr(Args))) ++ " must be a length variable or a literal"));
                        false -> case (al_truthy(xae_typed_vec_head_p(Hs)) andalso (N =:= 1) andalso al_pairp(al_car(Args))) of
                            true -> xae_raise(("Type error: record field length " ++ xae_format_sexp(al_car(Args)) ++ " must be a length variable or a literal"));
                            false -> xae_t21_chk_rec_field_loop((Args ++ Rem))
                        end
                    end;
                    false -> xae_t21_chk_rec_field_loop([al_car(X) | al_cons(al_cdr(X), Rem)])
                end
            end
    end.

%% Converts an atomic `xlen:<hd>:<var>` descriptor back into a printable type sexp for `"rec:..."` encoding.
% -spec xae_t21_lenvar_to_sexp(string()) -> any().
xae_t21_lenvar_to_sexp(Pt) ->
    Hd = xae_t12_lenvar_head(Pt),
    Vs = al_sym(xae_t12_lenvar_var(Pt)),
    case (Hd =:= "vec") of
        true -> [vec, any, Vs];
        false -> [al_sym(Hd), Vs]
    end.

%% Non-raising walk pushing every plausible length variable in compound `l` onto the role-check worklist.
xae_t21_roles_push_len(L, Rem) ->
    xae_t21_roles_len_loop([L], Rem).

%% Iterative leaf collector for compound length role checks in `xa_eval_t12s.aln`.
% local
xae_t21_roles_len_loop(Stk, Rem) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Rem;
        false ->
            X = al_car(Stk),
            R = al_cdr(Stk),
            case ((is_list(X) andalso X =/= []) andalso al_truthy(xae_case_proper_p(X))) of
                true -> xae_t21_roles_len_loop((al_cdr(X) ++ R), Rem);
                false -> case al_truthy(xae_t12_len_sym_p(X)) of
                    true -> xae_t21_roles_len_loop(R, al_cons(al_cons(X, true), Rem));
                    false -> xae_t21_roles_len_loop(R, Rem)
                end
            end
    end.

%% Recognizes expressions that could denote a Wave-T21 length expression for `xae-t12s-packed-sty` `<k>-make`.
% -spec xae_t21_maybe_len_expr_p(any()) -> boolean().
xae_t21_maybe_len_expr_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        true -> true;
        false -> case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
            true -> H = string:lowercase(al_str(al_car(X))),
            ((H =:= "+") orelse
                (H =:= "-") orelse
                (H =:= "*") orelse
                (H =:= "len") orelse
                (H =:= "vec-len") orelse
                (H =:= "f64-vec-len") orelse
                (H =:= "i64-vec-len") orelse
                (H =:= "f32-vec-len") orelse
                (H =:= "i32-vec-len") orelse
                (H =:= "u8-vec-len"));
            false -> nil
        end
    end.

%% True when every coefficient and the constant of a canonical linear slot are non-negative.
% local
% -spec xae_t21_terms_nonneg_p(any()) -> boolean().
xae_t21_terms_nonneg_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false -> case (al_cdr(al_car(Ts)) > 0) of
            true -> xae_t21_terms_nonneg_p(al_cdr(Ts));
            false -> nil
        end
    end.

%% Tests syntactic non-negativity (`c0 >= 0` and every `ci > 0`) of a canonical compound length slot.
% -spec xae_t21_nonneg_syn_p(any()) -> boolean().
xae_t21_nonneg_syn_p(Lin) ->
    W = xae_t21_parts(Lin),
    case (not (W =:= nil orelse W =:= [])) of
        true ->
            case (al_car(W) >= 0) of true -> xae_t21_terms_nonneg_p(al_car(al_cdr(W))); false -> nil end;
        false -> nil
    end.

%% True when any parameter descriptor or the return descriptor carries a compound linear length.
% -spec xae_t21_sig_has_lin_p(any(), any()) -> boolean().
xae_t21_sig_has_lin_p(Pts, Rt) ->
    case (not al_null(xae_t21_vlin_pt_lin(Rt))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_t21_pts_has_lin_p(Pts)
    end.

%% Checks whether any descriptor in parameter list `pts` carries a compound linear length.
% local
% -spec xae_t21_pts_has_lin_p(any()) -> boolean().
xae_t21_pts_has_lin_p(Pts) ->
    case (is_list(Pts) andalso Pts =/= []) of
        true ->
            case (not al_null(xae_t21_vlin_pt_lin(al_car(Pts)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xae_t21_pts_has_lin_p(al_cdr(Pts))
            end;
        false -> nil
    end.

%% Extracts direct required atomic length-variable field occurrences from a non-nullable `"rec:..."` descriptor.
% local
% -spec xae_t21_rec_field_occs(integer(), any(), any()) -> any().
xae_t21_rec_field_occs(Idx, Fields, Acc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Fields),
            Ksym = al_sym(al_at(F, 0)),
            Optp = al_at(F, 1),
            Ft = al_at(F, 2),
            Vn = case al_truthy(Optp) of
                true -> nil;
                false -> case ((is_list(Ft) andalso Ft =/= []) andalso
                    is_atom(al_car(Ft)) andalso
                    (not al_null(al_car(Ft))) andalso
                    al_truthy(xae_case_proper_p(Ft))) of
                    true -> Hs = string:lowercase(al_str(al_car(Ft))),
                    As = al_cdr(Ft),
                    N = xae_proper_list_len_loop(As, 0),
                    case ((Hs =:= "vec") andalso (N =:= 2) andalso al_truthy(xae_t12_len_sym_p(al_car(al_cdr(As))))) of
                        true -> string:lowercase(al_str(al_car(al_cdr(As))));
                        false -> case (al_truthy(xae_typed_vec_head_p(Hs)) andalso
                            (N =:= 1) andalso
                            al_truthy(xae_t12_len_sym_p(al_car(As)))) of
                            true -> string:lowercase(al_str(al_car(As)));
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end,
            xae_t21_rec_field_occs(
                Idx,
                al_cdr(Fields),
                case (Vn =:= nil orelse Vn =:= []) of
                    true -> Acc;
                    false -> al_cons(al_vec([Idx, Ksym, Vn, nil]), Acc)
                end
            )
    end.

%% Extracts length occurrences `#(param-idx field-ksym slot optp)` for one normalized parameter descriptor.
% local
% -spec xae_t21_pt_occs(integer(), any()) -> any().
xae_t21_pt_occs(Idx, Pt) ->
    case (not is_list(Pt)) of
        true -> nil;
        false ->
            Optp = xae_str_pfx_p(Pt, "opt:"),
            Inn = case al_truthy(Optp) of
                true -> al_sub(Pt, 4, al_len(Pt));
                false -> Pt
            end,
            Lin = xae_t21_vlin_pt_lin(Pt),
            case (not (Lin =:= nil orelse Lin =:= [])) of
                true -> [al_vec([Idx, nil, Lin, Optp])];
                false -> case al_truthy(xae_t12_lenvar_pt_p(Inn)) of
                    true -> [al_vec([Idx, nil, xae_t12_lenvar_var(Inn), Optp])];
                    false -> case ((not al_truthy(Optp)) andalso al_truthy(xae_str_pfx_p(Pt, "rec:"))) of
                        true -> Parsed = parse_lisp(al_sub(Pt, 4, al_len(Pt))),
                        case ((is_list(Parsed) andalso Parsed =/= []) andalso
                            al_truthy(xae_t15_record_form_p(al_car(Parsed)))) of
                            true -> xae_t21_rec_field_occs(Idx, al_at(xae_t15_parse_record(al_car(Parsed)), 1), nil);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Collects all parameter length occurrences in source order across `pts`.
% local
% -spec xae_t21_collect_occs(any(), integer(), any()) -> any().
xae_t21_collect_occs(Pts, Idx, Acc) ->
    case (Pts =:= nil orelse Pts =:= []) of
        true -> Acc;
        false -> xae_t21_collect_occs(al_cdr(Pts), al_wrap((Idx + 1)), (Acc ++ xae_t21_pt_occs(Idx, al_car(Pts))))
    end.

%% True when variable name `v` appears in any occurrence in `occs` (atomic or compound).
% local
% -spec xae_t21_mentioned_p(string(), any()) -> boolean().
xae_t21_mentioned_p(V, Occs) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> nil;
        false ->
            Slot = al_at(al_car(Occs), 2),
            case (is_list(Slot) andalso (V =:= Slot)) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case al_truthy(xae_t21_vlin_p(Slot)) of
                        true ->
                            (not al_null(assoc(V, al_nth(2, Slot))));
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xae_t21_mentioned_p(V, al_cdr(Occs))
                    end
            end
    end.

%% Pass 1 of anchor discovery: records the leftmost non-nullable atomic anchor for each variable.
% local
xae_t21_anchor_atoms(Occs, Amap) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> Amap;
        false ->
            O = al_car(Occs),
            Slot = al_at(O, 2),
            Optp = al_at(O, 3),
            xae_t21_anchor_atoms(
                al_cdr(Occs),
                case (is_list(Slot) andalso (not al_truthy(Optp)) andalso (not maps:is_key(Slot, Amap))) of
                    true -> al_put(Amap, Slot, al_vec([atom, al_at(O, 0), al_at(O, 1)]));
                    false -> Amap
                end
            )
    end.

%% Pass 2 of anchor discovery: installs self-anchors `c0 + k*v` (k >= 1, sole occurrence, non-nullable).
% local
xae_t21_anchor_selves(Occs, Before, Amap) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> Amap;
        false ->
            O = al_car(Occs),
            Slot = al_at(O, 2),
            Optp = al_at(O, 3),
            Ts = case al_truthy(xae_t21_vlin_p(Slot)) of
                true -> al_nth(2, Slot);
                false -> nil
            end,
            Others = (Before ++ al_cdr(Occs)),
            Amap1 = case ((not al_truthy(Optp)) andalso
                (is_list(Ts) andalso Ts =/= []) andalso
                al_null(al_cdr(Ts)) andalso
                (al_cdr(al_car(Ts)) > 0) andalso
                (not maps:is_key(al_car(al_car(Ts)), Amap)) andalso
                (not al_truthy(xae_t21_mentioned_p(al_car(al_car(Ts)), Others)))) of
                true -> al_put(Amap, al_car(al_car(Ts)), al_vec([self, al_at(O, 0), al_car(al_cdr(Slot)), al_cdr(al_car(Ts))]));
                false -> Amap
            end,
            xae_t21_anchor_selves(al_cdr(Occs), al_cons(O, Before), Amap1)
    end.

%% Builds the anchor map `var -> #(atom idx ksym) | #(self idx c0 k)` for a signature's occurrences.
% local
xae_t21_anchor_map(Occs) ->
    xae_t21_anchor_selves(Occs, nil, xae_t21_anchor_atoms(Occs, #{})).

%% Verifies every variable in compound slot `lin` has an anchor in `amap`, raising exact C3 otherwise.
% local
% -spec xae_t21_chk_terms_anchored(any(), any(), any()) -> boolean().
xae_t21_chk_terms_anchored(Ts, Lin, Amap) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> true;
        false ->
            V = al_car(al_car(Ts)),
            case maps:is_key(V, Amap) of
                true -> xae_t21_chk_terms_anchored(al_cdr(Ts), Lin, Amap);
                false -> xae_raise(("Type error: length parameter " ++ V ++ " in " ++ xae_t21_fmt_user(Lin) ++ " has no guaranteed-present anchor; give some non-nullable parameter the length " ++ V))
            end
    end.

%% Verifies anchoring for every compound parameter occurrence in `occs`.
% local
% -spec xae_t21_chk_occs_anchored(any(), any()) -> boolean().
xae_t21_chk_occs_anchored(Occs, Amap) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> true;
        false ->
            Slot = al_at(al_car(Occs), 2),
            case al_truthy(xae_t21_vlin_p(Slot)) of
                true -> xae_t21_chk_terms_anchored(al_nth(2, Slot), Slot, Amap);
                false -> true
            end,
            xae_t21_chk_occs_anchored(al_cdr(Occs), Amap)
    end.

%% Validates at definition time that every compound length variable in `pts` or `rt` has a guaranteed anchor (C3).
% -spec xae_t21_chk_sig_anchors(any(), any()) -> boolean().
xae_t21_chk_sig_anchors(Pts, Rt) ->
    case (not al_truthy(xae_t21_sig_has_lin_p(Pts, Rt))) of
        true -> true;
        false ->
            Occs = xae_t21_collect_occs(Pts, 0, nil),
            Amap = xae_t21_anchor_map(Occs),
            Rlin = xae_t21_vlin_pt_lin(Rt),
            xae_t21_chk_occs_anchored(Occs, Amap),
            case (not (Rlin =:= nil orelse Rlin =:= [])) of
                true -> xae_t21_chk_terms_anchored(al_nth(2, Rlin), Rlin, Amap);
                false -> true
            end
    end.

%% Evaluates Phase 2 anchors (`atom` reads and `self` prerequisite checks) into exact integer bindings.
% local
xae_t21_eval_anchors_loop(Ks, Amap, Vals, Vmap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Vmap;
        false ->
            V = al_car(Ks),
            Ent = maps:get(V, Amap, nil),
            Tag = al_at(Ent, 0),
            Idx = al_at(Ent, 1),
            case (Tag =:= atom) of
                true ->
                    Ksym = al_at(Ent, 2),
                    Raw = al_nth(Idx, Vals),
                    Tgt = case (Ksym =:= nil orelse Ksym =:= []) of
                        true -> Raw;
                        false -> maps:get(Ksym, Raw, nil)
                    end,
                    L = xae_t12_val_len(Tgt),
                    case (L < 0) of
                        true -> xae_raise("Runtime type error");
                        false -> xae_t21_eval_anchors_loop(al_cdr(Ks), Amap, Vals, al_put(Vmap, V, L))
                    end;
                false ->
                    C0 = al_at(Ent, 2),
                    K = al_at(Ent, 3),
                    L_1 = xae_t12_val_len(al_nth(Idx, Vals)),
                    case ((L_1 < 0) orelse (L_1 < C0) orelse ((K > 1) andalso (not (al_mod((L_1 - C0), K) == 0)))) of
                        true -> xae_raise("Runtime type error");
                        false -> xae_t21_eval_anchors_loop(al_cdr(Ks), Amap, Vals, al_put(Vmap, V, al_div((L_1 - C0), K)))
                    end
            end
    end.

%% Evaluates a canonical compound length `lin` against exact integer anchor bindings `vmap` without wrapping.
% local
xae_t21_eval_lin_terms(Ts, Vmap, Acc) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> Acc;
        false ->
            It = al_car(Ts),
            Av = maps:get(al_car(It), Vmap, nil),
            xae_t21_eval_lin_terms(al_cdr(Ts), Vmap, (Acc + (al_cdr(It) * Av)))
    end.

%% Evaluates `c0 + sum(ci * vmap[vi])` using arbitrary-precision integer arithmetic.
% local
xae_t21_eval_lin(Lin, Vmap) ->
    xae_t21_eval_lin_terms(al_nth(2, Lin), Vmap, al_car(al_cdr(Lin))).

%% True when compound occurrence `(idx, lin)` is the self-anchor of its sole variable in `amap`.
% local
% -spec xae_t21_is_self_occ_p(integer(), any(), any()) -> boolean().
xae_t21_is_self_occ_p(Idx, Lin, Amap) ->
    Ts = al_nth(2, Lin),
    case ((is_list(Ts) andalso Ts =/= []) andalso al_null(al_cdr(Ts))) of
        true ->
            Ent = maps:get(al_car(al_car(Ts)), Amap, nil),
            ((not (Ent =:= nil orelse Ent =:= [])) andalso
                (al_at(Ent, 0) =:= self) andalso
                (al_at(Ent, 1) =:= Idx));
        false -> nil
    end.

%% Phase 3a: verifies every atomic length occurrence agrees with its anchor or earlier nullable peer.
% local
xae_t21_chk_atomic_occs(Occs, Vals, Vmap, Seen) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> true;
        false ->
            O = al_car(Occs),
            Slot = al_at(O, 2),
            case (not is_list(Slot)) of
                true -> xae_t21_chk_atomic_occs(al_cdr(Occs), Vals, Vmap, Seen);
                false ->
                    Idx = al_at(O, 0),
                    Ksym = al_at(O, 1),
                    Optp = al_at(O, 3),
                    Raw = al_nth(Idx, Vals),
                    case (al_truthy(Optp) andalso (Raw =:= nil orelse Raw =:= [])) of
                        true -> xae_t21_chk_atomic_occs(al_cdr(Occs), Vals, Vmap, Seen);
                        false ->
                            Tgt = case (Ksym =:= nil orelse Ksym =:= []) of
                                true -> Raw;
                                false -> maps:get(Ksym, Raw, nil)
                            end,
                            L = xae_t12_val_len(Tgt),
                            case maps:is_key(Slot, Vmap) of
                                true -> case (L == maps:get(Slot, Vmap, nil)) of
                                    true -> xae_t21_chk_atomic_occs(al_cdr(Occs), Vals, Vmap, Seen);
                                    false -> xae_raise("Runtime type error")
                                end;
                                false -> case maps:is_key(Slot, Seen) of
                                    true -> case (L == maps:get(Slot, Seen, nil)) of
                                        true -> xae_t21_chk_atomic_occs(al_cdr(Occs), Vals, Vmap, Seen);
                                        false -> xae_raise("Runtime type error")
                                    end;
                                    false -> xae_t21_chk_atomic_occs(al_cdr(Occs), Vals, Vmap, al_put(Seen, Slot, L))
                                end
                            end
                    end
            end
    end.

%% Phase 3b: verifies non-negativity for every compound parameter (even when nullable nil) and equality when present.
% local
xae_t21_chk_lin_occs(Occs, Vals, Amap, Vmap) ->
    case (Occs =:= nil orelse Occs =:= []) of
        true -> true;
        false ->
            O = al_car(Occs),
            Slot = al_at(O, 2),
            case ((not al_truthy(xae_t21_vlin_p(Slot))) orelse
                al_truthy(xae_t21_is_self_occ_p(al_at(O, 0), Slot, Amap))) of
                true -> xae_t21_chk_lin_occs(al_cdr(Occs), Vals, Amap, Vmap);
                false ->
                    Raw = al_nth(al_at(O, 0), Vals),
                    Optp = al_at(O, 3),
                    Exp = xae_t21_eval_lin(Slot, Vmap),
                    case ((not al_truthy(xae_t21_nonneg_syn_p(Slot))) andalso (Exp < 0)) of
                        true -> xae_raise("Runtime type error");
                        false -> case (al_truthy(Optp) andalso (Raw =:= nil orelse Raw =:= [])) of
                            true -> xae_t21_chk_lin_occs(al_cdr(Occs), Vals, Amap, Vmap);
                            false -> case (not (xae_t12_val_len(Raw) == Exp)) of
                                true -> xae_raise("Runtime type error");
                                false -> xae_t21_chk_lin_occs(al_cdr(Occs), Vals, Amap, Vmap)
                            end
                        end
                    end
            end
    end.

%% Runs Phase 2 and Phase 3 entry length guards (after Phase 1 kinds/presence), including return nonneg before body.
% -spec xae_t21_check_entry_guards(any(), any(), any(), string()) -> any().
xae_t21_check_entry_guards(Pts, Rt, Vals, Cname) ->
    case (not al_truthy(xae_t21_sig_has_lin_p(Pts, Rt))) of
        true -> xae_t12_check_lenvars(Pts, Vals, Cname);
        false ->
            Occs = xae_t21_collect_occs(Pts, 0, nil),
            Amap = xae_t21_anchor_map(Occs),
            Vmap = xae_t21_eval_anchors_loop(maps:keys(Amap), Amap, Vals, #{}),
            Rlin = xae_t21_vlin_pt_lin(Rt),
            xae_t21_chk_atomic_occs(Occs, Vals, Vmap, #{}),
            xae_t21_chk_lin_occs(Occs, Vals, Amap, Vmap),
            case ((not (Rlin =:= nil orelse Rlin =:= [])) andalso
                (not al_truthy(xae_t21_nonneg_syn_p(Rlin))) andalso
                (xae_t21_eval_lin(Rlin, Vmap) < 0)) of
                true -> xae_raise("Runtime type error");
                false -> true
            end
    end.

%% Recognizes a resolved Wave-T21 runtime return-length guard descriptor `#(xae-vlin-ret kind expected optp)`.
% -spec xae_t21_ret_pt_p(any()) -> boolean().
xae_t21_ret_pt_p(Pt) ->
    ((is_tuple(Pt) andalso element(1, Pt) =:= al_vec) andalso
        (al_len(Pt) =:= 4) andalso
        (al_at(Pt, 0) =:= 'xae-vlin-ret')).

%% Checks a returned value against a resolved `#(xae-vlin-ret kind expected optp)` exact-length descriptor.
% -spec xae_t21_ret_ok_p(list(), any()) -> boolean().
xae_t21_ret_ok_p(Pt, V) ->
    Kind = al_at(Pt, 1),
    Exp = al_at(Pt, 2),
    Optp = al_at(Pt, 3),
    case (al_truthy(Optp) andalso (V =:= nil orelse V =:= [])) of
        true -> true;
        false ->
            KOk = case (Kind =:= "vec") of
                true -> xae_plain_vec_p(V);
                false -> case (Kind =:= "f64-vec") of
                    true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                    false -> case (Kind =:= "i64-vec") of
                        true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                        false -> case (Kind =:= "f32-vec") of
                            true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                            false -> case (Kind =:= "i32-vec") of
                                true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                false -> case (Kind =:= "u8-vec") of
                                    true -> (is_tuple(V) andalso element(1, V) =:= al_vec);
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end,
            case al_truthy(KOk) of true -> (xae_t12_val_len(V) == Exp); false -> nil end
    end.

%% Resolves a compound or self/record-anchored atomic return length against entry arguments before body runs.
xae_t21_rt_lenvar(Rt, Pts, Vals) ->
    case (not al_truthy(xae_t21_sig_has_lin_p(Pts, Rt))) of
        true -> xae_t12_rt_lenvar(Rt, Pts, Vals);
        false ->
            Occs = xae_t21_collect_occs(Pts, 0, nil),
            Amap = xae_t21_anchor_map(Occs),
            Vmap = xae_t21_eval_anchors_loop(maps:keys(Amap), Amap, Vals, #{}),
            Rlin = xae_t21_vlin_pt_lin(Rt),
            case (not (Rlin =:= nil orelse Rlin =:= [])) of
                true -> al_vec([
                    'xae-vlin-ret',
                    xae_t21_vlin_pt_kind(Rt),
                    xae_t21_eval_lin(Rlin, Vmap),
                    xae_str_pfx_p(Rt, "opt:")
                ]);
                false -> case (is_list(Rt) andalso
                    al_truthy(begin
                        Inn = case al_truthy(xae_str_pfx_p(Rt, "opt:")) of
                            true -> al_sub(Rt, 4, al_len(Rt));
                            false -> Rt
                        end,
                        xae_t12_lenvar_pt_p(Inn)
                    end)) of
                    true -> Optp = xae_str_pfx_p(Rt, "opt:"),
                    Inn_1 = case al_truthy(Optp) of
                        true -> al_sub(Rt, 4, al_len(Rt));
                        false -> Rt
                    end,
                    Hd = xae_t12_lenvar_head(Inn_1),
                    V = xae_t12_lenvar_var(Inn_1),
                    case maps:is_key(V, Vmap) of
                        true -> al_vec(['xae-vlin-ret', Hd, maps:get(V, Vmap, nil), Optp]);
                        false -> xae_t12_rt_lenvar(Rt, Pts, Vals)
                    end;
                    false -> Rt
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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

