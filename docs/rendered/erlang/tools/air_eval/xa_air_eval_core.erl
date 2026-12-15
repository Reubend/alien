% [Alien pure view (erlang) | 188 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xaire_fx_half/0, xaire_fx_mod/0, xaire_i64_min/0, xaire_i64_max/0, xaire_i64_half/0, xaire_u64_mod/0, xaire_u32_mod/0, xaire_fixnum_p/1, xaire_fx_wrap/1, xaire_i64_wrap/1, xaire_pow2_loop/2, xaire_pow2/1, xaire_type_bits/1, xaire_type_bytes/1, xaire_int_wrap/2, xaire_uwrap/2, xaire_u64_binop/3, xaire_u64_and/2, xaire_u64_or/2, xaire_u64_xor/2, xaire_u64_not/2, xaire_popcnt_loop/2, xaire_popcnt/2, xaire_bitlen_loop/2, xaire_clz64/1, xaire_ctz_loop/2, xaire_ctz64/1, xaire_bswap_loop/3, xaire_bswap/2, xaire_rotr32/3, xaire_trunc_div/2, xaire_trunc_rem/2, xaire_list_len_loop/2, xaire_list_len/1, xaire_proper_list_p/1, xaire_rev_append/2, xaire_append/2, xaire_list_set_loop/5, xaire_list_set/3, xaire_list_every/2, xaire_list_map_loop/3, xaire_join_sp_loop/2, xaire_join_sp/1, xaire_hex_val/1, xaire_parse_hex_loop/4, xaire_parse_hex/1, xaire_all_digits_p/3, xaire_parse_int_str/1, xaire_hex_digit_ch/1, xaire_to_hex_loop/2, xaire_to_hex/1, xaire_ident_str/1, xaire_val_ident_str/1, xaire_list_to_vec/1, xaire_vec_to_list_loop/3, xaire_vec_to_list/1, xaire_f64_two64/0, xaire_f64_neg_zero/0, xaire_f64_nan/0, xaire_f64_inf/0, xaire_f64_ninf/0, xaire_f64_nan_p/1, xaire_f64_neg_zero_p/1, xaire_f64_ldexp/2, xaire_bits_to_f64/1, xaire_f64_to_bits/1, xaire_bits32_to_f64/1, xaire_f64_to_bits32/1, xaire_f16_widen_bits/1, xaire_f16_narrow_bits/1, xaire_round_f32/1, xaire_cvt_f64_to_i64/1, xaire_round_dyadic_f64/3, xaire_round_dyadic_f32/3, xaire_f64_unpack_fin/1, xaire_fma_core/4, xaire_f64_fma/3, xaire_f32_fma/3, xaire_f64_neg_bits/1, xaire_fcmp/3, xaire_mk_i64/1, xaire_mk_int_typed/2, xaire_mk_f64/1, xaire_mk_ptr/1, xaire_mk_b1/1, xaire_mk_vec/2, xaire_mk_href/2, xaire_mk_clo/2, xaire_mk_struct/2, xaire_mk_aobj/2, xaire_tag_head_p/2, xaire_raw_p/1, xaire_mk_fut/1, xaire_special_val_p/1, xaire_unwrap_int/1, xaire_unwrap_strict_int/1, xaire_unwrap_f64/1, xaire_b1_true_p/1, xaire_deref/2, xaire_wrap_arena/2, xaire_push_all_wl/2, xaire_push_map_wl/3, xaire_check_no_dead_wl/3, xaire_push_zip_wl/3, xaire_push_map_cmp_wl/4, xaire_href_bigint_mag/4, xaire_href_bigint_val/2, xaire_href_raw_struct_fields/6, xaire_deref_mem/3, xaire_reify_mem_collect_spine/6, xaire_reify_mem_loop/6, xaire_map_from_reified/2, xaire_reify_mem_val/2, xaire_key_canon_loop/2, xaire_map_key/2, xaire_mkv_tag/1, xaire_mkv_p/1, xaire_mkv_val/1, xaire_mkv_key/2, xaire_nanreg_key/0, xaire_nanreg_key_p/1, xaire_map_nanreg/1, xaire_map_put_key/4, xaire_map_get_key/3, xaire_map_count/1, xaire_map_merge/2, xaire_fvec_nan_eq_p/5, xaire_nan_equal_wl/1, xaire_nanreg_take/3, xaire_map_entries_loop/4, xaire_map_entries/1, xaire_map_orig_keys/1, xaire_entries_orig_keys/2, xaire_map_has_mkv_p/2, xaire_map_plain/1, xaire_plain_from_entries/2, xaire_map_plain_pairs/1, xaire_entries_plain_pairs/2, xaire_reify_mem_list/4, xaire_href_raw_payload_eq/6, xaire_href_vec_push_wl/6, xaire_href_raw_vs_vec_eq/7, xaire_deep_equal_wl/3, xaire_list_len_deref/3, xaire_rt_list_length/4, xaire_rev_append_deref/4, xaire_record_alloc_gen/5, xaire_evac_href_step/9, xaire_evac_finish/5, xaire_evac_map_pairs/3, xaire_evac_push/5, xaire_evacuate_list/5, xaire_fmt_f64/1, xaire_fmt_list_join/3, xaire_push_map_fmt_rev/2, xaire_fmt_vec_elems/3, xaire_fmt_loop/2, xaire_quote_form_rev_p/1, xaire_collect_pair/2, xaire_push_sep_items_rev/2, xaire_push_sep_items/2, xaire_format_val/1, xaire_kind_info/1, xaire_tc_slot_info/1, xaire_tc_slot_qwords/1, xaire_val_tag/3, xaire_href_hdr_kind/2, xaire_guard_kind_p/1, xaire_val_is_kind_p/4, xaire_val_len/3, xaire_missing_operand/0, xaire_env_get_by_name/2, xaire_check_fact/6, xaire_len_lin_rhs/6, xaire_check_len_lin/6, xaire_check_shape/3, xaire_check_facts_list/6]).
-export_type([xaae_str_list/0, xaae_int_list/0, xaae_gen_set/0, xaae_int_map/0, xaae_mem_map/0, xaae_str_map/0, xaae_any_map/0, xaae_env_map/0, xaae_arena_stack/0, xaae_fmt_stk/0, xaae_parse_res/0, xaae_pair_list/2, xaae_pred/1, xaae_any_list/0, xaae_any_vec/0, xaae_st_result/0, xaae_st_list/0]).

%% Homogeneous list of strings (formatted tokens, function order, CLI args).
-type xaae_str_list() :: list(string()).

%% Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts).
-type xaae_int_list() :: list(integer()).

%% Set of exited/dead arena generation ids (`gen -> bool`).
-type xaae_gen_set() :: #{integer() => boolean()}.

%% Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes).
-type xaae_int_map() :: #{integer() => integer()}.

%% Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`).
-type xaae_mem_map() :: #{integer() => any()}.

%% String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config).
-type xaae_str_map() :: #{string() => any()}.

%% Heterogeneous host map used for user-level AIR map values.
-type xaae_any_map() :: #{any() => any()}.

%% Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
%% or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
-type xaae_env_map() :: any().

%% Stack of active arena frames pairing `(gen-id . owner-frame-id)`.
-type xaae_arena_stack() :: list({integer(), integer()}).

%% Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries.
-type xaae_fmt_stk() :: list({integer(), any()}).

%% Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure.
-type xaae_parse_res() :: {boolean(), any()}.

%% Homogeneous list of key-value or element pairs.
-type xaae_pair_list(A, B) :: list({A, B}).

%% Unary predicate function type.
-type xaae_pred(A) :: fun((A) -> boolean()).

%% Homogeneous list of arbitrary runtime or AST values.
-type xaae_any_list() :: list(any()).

%% Homogeneous flat vector of arbitrary runtime or AST values.
-type xaae_any_vec() :: list(any()).

%% Self-test case outcome #(name passed-p got-str expected-str).
-type xaae_st_result() :: {string(), boolean(), string(), string()}.

%% List of recorded self-test case outcomes.
-type xaae_st_list() :: list(xaae_st_result()).

%% Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards.
% local
xaire_expand_ok_star_(Bnds, Body, Ogs, Idx) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true ->
            case al_null(al_cdr(Body)) of
                true -> al_car(Body);
                false -> al_cons(progn, Body)
            end;
        false ->
            B = al_car(Bnds),
            Lhs = al_car(B),
            Expr = al_car(al_cdr(B)),
            OkSym = al_sym((al_str(Ogs) ++ "_" ++ al_str(Idx))),
            Rest = xaire_expand_ok_star_(al_cdr(Bnds), Body, Ogs, (Idx + 1)),
            case (is_list(Lhs) andalso Lhs =/= []) of
                true -> [bind, al_cons(OkSym, Lhs), Expr, ['if', [null, OkSym], [values, nil, al_car(Lhs)], Rest]];
                false -> [bind, [OkSym, Lhs], Expr, ['if', [null, OkSym], [values, nil, Lhs], Rest]]
            end
    end.

%% Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`.
% @macro
xaire_ok_star_(Bindings, Body) ->
    xaire_expand_ok_star_(Bindings, Body, 'ok#', 0).

%% Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`.
% @macro
xaire_trap(Kind, Msg) ->
    [values, nil, [list, [quote, trap], Kind, Msg]].

%% Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch.
% @macro
xaire_req_arity(N, Rname, Vals, Body) ->
    Suffix = case (N == 1) of
        true -> " expects 1 arg";
        false -> (" expects " ++ (al_str(N) ++ " args"))
    end,
    Msg = case is_list(Rname) of
        true -> (Rname ++ Suffix);
        false -> [cat, Rname, Suffix]
    end,
    ThenExpr = case al_null(al_cdr(Body)) of
        true -> al_car(Body);
        false -> al_cons(progn, Body)
    end,
    ['if', ['=', ['xaire-list-len', Vals], N], ThenExpr, [values, nil, [list, [quote, trap], "arity", Msg]]].

%% Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage.
% @macro
xaire_req_min_arity(N, Op, Args, Body) ->
    Suffix = case (N == 1) of
        true -> " expects 1 arg";
        false -> (" expects " ++ (al_str(N) ++ " args"))
    end,
    Msg = case is_list(Op) of
        true -> (Op ++ Suffix);
        false -> [cat, Op, Suffix]
    end,
    ThenExpr = case al_null(al_cdr(Body)) of
        true -> al_car(Body);
        false -> al_cons(progn, Body)
    end,
    ['if', ['<', ['xaire-list-len', Args], N], [values, nil, [list, [quote, trap], "arity", Msg]], ThenExpr].

%% Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums.
xaire_fx_half() ->
    1152921504606846976.

%% Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic.
xaire_fx_mod() ->
    2305843009213693952.

%% Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel.
xaire_i64_min() ->
    -9223372036854775808.

%% Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks.
xaire_i64_max() ->
    9223372036854775807.

%% Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits.
xaire_i64_half() ->
    9223372036854775808.

%% Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling.
xaire_u64_mod() ->
    18446744073709551616.

%% Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves.
xaire_u32_mod() ->
    4294967296.

%% Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range.
% -spec xaire_fixnum_p(any()) -> boolean().
xaire_fixnum_p(V) ->
    (is_number(V) andalso (V >= -1152921504606846976) andalso (V =< 1152921504606846975)).

%% Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops.
xaire_fx_wrap(N) ->
    R = al_mod(N, xaire_fx_mod()),
    case (R >= xaire_fx_half()) of
        true -> (R - xaire_fx_mod());
        false -> R
    end.

%% Host fixnums fit in signed i64. Keep the original modulo path for boxed integers.
xaire_i64_wrap(N) ->
    case al_truthy(xaire_fixnum_p(N)) of
        true -> N;
        false ->
            R = al_mod(N, xaire_u64_mod()),
            case (R >= xaire_i64_half()) of
                true -> (R - xaire_u64_mod());
                false -> R
            end
    end.

%% Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps.
xaire_pow2_loop(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> case (K >= 16) of
            true -> xaire_pow2_loop((K - 16), (Acc * 65536));
            false -> case (K >= 4) of
                true -> xaire_pow2_loop((K - 4), (Acc * 16));
                false -> xaire_pow2_loop((K - 1), (Acc * 2))
            end
        end
    end.

%% Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts.
xaire_pow2(K) ->
    case (K =< 0) of
        true -> 1;
        false -> xaire_pow2_loop(K, 1)
    end.

%% Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension.
% -spec xaire_type_bits(any()) -> integer().
xaire_type_bits(Ty) ->
    case (Ty =:= "i8") of
        true -> 8;
        false -> case (Ty =:= "i16") of
            true -> 16;
            false -> case (Ty =:= "i32") of
                true -> 32;
                false -> case (Ty =:= "i64") of
                    true -> 64;
                    false -> case (Ty =:= "f32") of
                        true -> 32;
                        false -> case (Ty =:= "f64") of
                            true -> 64;
                            false -> case (Ty =:= "ptr") of
                                true -> 64;
                                false -> case (Ty =:= "val") of
                                    true -> 64;
                                    false -> case (Ty =:= "b1") of
                                        true -> 1;
                                        false -> 64
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations.
% -spec xaire_type_bytes(any()) -> integer().
xaire_type_bytes(Ty) ->
    case is_list(Ty) of
        true -> case (Ty =:= "i8") of
            true -> 1;
            false -> case (Ty =:= "i16") of
                true -> 2;
                false -> case (Ty =:= "i32") of
                    true -> 4;
                    false -> case (Ty =:= "f32") of
                        true -> 4;
                        false -> case (Ty =:= "b1") of
                            true -> 1;
                            false -> case ((Ty =:= "i64") orelse (Ty =:= "f64") orelse (Ty =:= "ptr") orelse (Ty =:= "val")) of
                                true -> 8;
                                false -> 8
                            end
                        end
                    end
                end
            end
        end;
        false -> case ((is_list(Ty) andalso Ty =/= []) andalso (al_car(Ty) =:= vec)) of
            true -> (xaire_type_bytes(al_nth(1, Ty)) * al_nth(2, Ty));
            false -> 8
        end
    end.

%% Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width.
xaire_int_wrap(N, W) ->
    case (W == 64) of
        true -> xaire_i64_wrap(N);
        false ->
            M = xaire_pow2(W),
            H = xaire_pow2((W - 1)),
            R = al_mod(N, M),
            case (R >= H) of
                true -> (R - M);
                false -> R
            end
    end.

%% Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations.
xaire_uwrap(N, W) ->
    case (W == 64) of
        true -> al_mod(N, xaire_u64_mod());
        false -> al_mod(N, xaire_pow2(W))
    end.

%% Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums.
xaire_u64_binop(A, B, Kind) ->
    Ua = xaire_uwrap(A, 64),
    Ub = xaire_uwrap(B, 64),
    M = xaire_u32_mod(),
    Alo = al_mod(Ua, M),
    Ahi = al_div(Ua, M),
    Blo = al_mod(Ub, M),
    Bhi = al_div(Ub, M),
    Rlo = case Kind of
        0 -> (Alo band Blo);
        1 -> (Alo bor Blo);
        _ -> (Alo bxor Blo)
    end,
    Rhi = case Kind of
        0 -> (Ahi band Bhi);
        1 -> (Ahi bor Bhi);
        _ -> (Ahi bxor Bhi)
    end,
    ((Rhi * M) + Rlo).

%% Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words.
xaire_u64_and(A, B) ->
    xaire_u64_binop(A, B, 0).

%% Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words.
xaire_u64_or(A, B) ->
    xaire_u64_binop(A, B, 1).

%% Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words.
xaire_u64_xor(A, B) ->
    xaire_u64_binop(A, B, 2).

%% Computes width-masked bitwise complement by subtracting from 2^w - 1.
xaire_u64_not(A, W) ->
    U = xaire_uwrap(A, W),
    M = case (W == 64) of
        true -> xaire_u64_mod();
        false -> xaire_pow2(W)
    end,
    ((M - 1) - U).

%% Tail-recursive bit-counting loop over an unsigned integer for l.popcnt.
xaire_popcnt_loop(U, Acc) ->
    case (U =< 0) of
        true -> Acc;
        false -> xaire_popcnt_loop(al_div(U, 2), (Acc + al_mod(U, 2)))
    end.

%% Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction.
xaire_popcnt(A, W) ->
    xaire_popcnt_loop(xaire_uwrap(A, W), 0).

%% Tail-recursive bit-length counter used by l.clz and dyadic float normalization.
xaire_bitlen_loop(U, Acc) ->
    case (U =< 0) of
        true -> Acc;
        false -> xaire_bitlen_loop(al_div(U, 2), (Acc + 1))
    end.

%% Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz.
xaire_clz64(A) ->
    U = xaire_uwrap(A, 64),
    case (U == 0) of
        true -> 64;
        false -> (64 - xaire_bitlen_loop(U, 0))
    end.

%% Tail-recursive trailing-zero counter that halts at the lowest set bit.
xaire_ctz_loop(U, Acc) ->
    case ((U =< 0) orelse (al_mod(U, 2) == 1)) of
        true -> Acc;
        false -> xaire_ctz_loop(al_div(U, 2), (Acc + 1))
    end.

%% Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz.
xaire_ctz64(A) ->
    U = xaire_uwrap(A, 64),
    case (U == 0) of
        true -> 64;
        false -> xaire_ctz_loop(U, 0)
    end.

%% Tail-recursive byte-reversal loop shifting one octet per step for l.bswap.
xaire_bswap_loop(U, Nbytes, Acc) ->
    case (Nbytes =< 0) of
        true -> Acc;
        false -> xaire_bswap_loop(al_div(U, 256), (Nbytes - 1), ((Acc * 256) + al_mod(U, 256)))
    end.

%% Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap.
xaire_bswap(A, W) ->
    Nb = al_div(W, 8),
    xaire_int_wrap(xaire_bswap_loop(xaire_uwrap(A, W), Nb, 0), W).

%% Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32.
xaire_rotr32(A, K, W) ->
    U = xaire_uwrap(A, 32),
    R = al_mod(K, 32),
    Res = case (R == 0) of
        true -> U;
        false ->
            P = xaire_pow2(R),
            P2 = xaire_pow2((32 - R)),
            Lo = al_mod(U, P),
            Hi = al_div(U, P),
            ((Lo * P2) + Hi)
    end,
    case (W == 32) of
        true -> xaire_int_wrap(Res, 32);
        false -> Res
    end.

%% Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics.
xaire_trunc_div(A, B) ->
    Neg = (not ((A < 0) =:= (B < 0))),
    Aa = case (A < 0) of
        true -> (0 - A);
        false -> A
    end,
    Bb = case (B < 0) of
        true -> (0 - B);
        false -> B
    end,
    Q = al_div(Aa, Bb),
    case al_truthy(Neg) of
        true -> (0 - Q);
        false -> Q
    end.

%% Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem.
xaire_trunc_rem(A, B) ->
    (A - (xaire_trunc_div(A, B) * B)).

%% Tail-recursive counter for computing proper-list length without host stack growth.
% -spec xaire_list_len_loop(list(A), integer()) -> integer().
xaire_list_len_loop(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> xaire_list_len_loop(al_cdr(Xs), al_wrap((N + 1)))
    end.

%% Computes the length of a proper list in O(n) tail-recursively.
% -spec xaire_list_len(list(A)) -> integer().
xaire_list_len(Xs) ->
    xaire_list_len_loop(Xs, 0).

%% Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs).
% -spec xaire_proper_list_p(any()) -> boolean().
xaire_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xaire_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Tail-recursively reverses a prefix list onto a tail list.
% -spec xaire_rev_append(list(A), list(A)) -> list(A).
xaire_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xaire_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Tail-recursive list concatenation built on reverse and xaire-rev-append.
% -spec xaire_append(list(A), list(A)) -> list(A).
xaire_append(Xs, Ys) ->
    xaire_rev_append(lists:reverse(Xs), Ys).

%% Tail-recursive loop rebuilding a list with one indexed element replaced.
% -spec xaire_list_set_loop(list(A), integer(), A, integer(), list(A)) -> list(A).
xaire_list_set_loop(Xs, Idx, V, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xaire_list_set_loop(
                al_cdr(Xs),
                Idx,
                V,
                (I + 1),
                al_cons(case (I == Idx) of
                    true -> V;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% Functional indexed update for struct field lists without mutating host state.
% -spec xaire_list_set(list(A), integer(), A) -> list(A).
xaire_list_set(Xs, Idx, V) ->
    xaire_list_set_loop(Xs, Idx, V, 0, nil).

%% Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate.
% !caps: !e
% -spec xaire_list_every(fun((A) -> boolean()), list(A)) -> boolean().
xaire_list_every(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xaire_list_every(Pred, al_cdr(Xs));
            false -> nil
        end
    end.

%% Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order.
% !caps: !e
% -spec xaire_list_map_loop(fun((A) -> B), list(A), list(B)) -> list(B).
xaire_list_map_loop(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xaire_list_map_loop(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Tail-recursive loop interspersing single spaces between string fragments.
% -spec xaire_join_sp_loop(xaae_str_list(), xaae_str_list()) -> string().
xaire_join_sp_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Nxt = al_cdr(Xs),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> bytes_concat(lists:reverse(al_cons(al_car(Xs), Acc)));
                false -> xaire_join_sp_loop(Nxt, [" " | al_cons(al_car(Xs), Acc)])
            end
    end.

%% Joins a list of formatted strings with spaces for multi-value and trap output.
% -spec xaire_join_sp(xaae_str_list()) -> string().
xaire_join_sp(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> "";
        false -> xaire_join_sp_loop(Xs, nil)
    end.

%% Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters.
% -spec xaire_hex_val(integer()) -> integer().
xaire_hex_val(Cc) ->
    case ((Cc >= 48) andalso (Cc =< 57)) of
        true -> al_wrap((Cc - 48));
        false -> case ((Cc >= 97) andalso (Cc =< 102)) of
            true -> al_wrap((Cc - 87));
            false -> case ((Cc >= 65) andalso (Cc =< 70)) of
                true -> al_wrap((Cc - 55));
                false -> -1
            end
        end
    end.

%% Tail-recursive hex accumulator returning nil if any character is non-hexadecimal.
% -spec xaire_parse_hex_loop(string(), integer(), integer(), any()) -> any().
xaire_parse_hex_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            D = xaire_hex_val(al_at(S, I)),
            case (D < 0) of
                true -> nil;
                false -> xaire_parse_hex_loop(S, al_wrap((I + 1)), N, ((Acc * 16) + D))
            end
    end.

%% Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals.
% -spec xaire_parse_hex(string()) -> any().
xaire_parse_hex(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> xaire_parse_hex_loop(S, 0, N, 0)
    end.

%% Checks that every character in a string slice is an ASCII decimal digit.
% -spec xaire_all_digits_p(string(), integer(), integer()) -> boolean().
xaire_all_digits_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Cc = al_at(S, I),
            case ((Cc >= 48) andalso (Cc =< 57)) of
                true -> xaire_all_digits_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text.
% -spec xaire_parse_int_str(string()) -> any().
xaire_parse_int_str(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case ((N > 1) andalso (al_at(S, 0) =:= 45) andalso al_truthy(xaire_all_digits_p(S, 1, N))) of
            true -> al_int(S);
            false -> case al_truthy(xaire_all_digits_p(S, 0, N)) of
                true -> al_int(S);
                false -> nil
            end
        end
    end.

%% Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string.
% -spec xaire_hex_digit_ch(integer()) -> string().
xaire_hex_digit_ch(D) ->
    case (D < 10) of
        true -> bytes_byte(al_wrap((48 + D)));
        false -> bytes_byte(al_wrap((87 + D)))
    end.

%% Tail-recursive unsigned integer to lowercase hex digit accumulator.
% -spec xaire_to_hex_loop(any(), xaae_str_list()) -> string().
xaire_to_hex_loop(U, Acc) ->
    case (U == 0) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "0";
                false -> bytes_concat(Acc)
            end;
        false -> xaire_to_hex_loop(al_div(U, 16), al_cons(xaire_hex_digit_ch(al_mod(U, 16)), Acc))
    end.

%% Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing.
% -spec xaire_to_hex(any()) -> string().
xaire_to_hex(U) ->
    xaire_to_hex_loop(xaire_uwrap(U, 64), nil).

%% Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings).
% -spec xaire_ident_str(any()) -> string() | nil.
xaire_ident_str(X) ->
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

%% Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t.
% -spec xaire_val_ident_str(any()) -> string() | nil.
xaire_val_ident_str(X) ->
    S = xaire_ident_str(X),
    case ((S =:= nil orelse S =:= []) orelse (S =:= "t")) of
        true -> nil;
        false -> S
    end.

%% Converts a host list to a host vector, handling the empty-list case cleanly.
% -spec xaire_list_to_vec(list(A)) -> list(A).
xaire_list_to_vec(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([]);
        false -> al_apply(vec, Xs)
    end.

%% Tail-recursive reverse-index traversal converting a host vector into a list.
% -spec xaire_vec_to_list_loop(list(A), integer(), list(A)) -> list(A).
xaire_vec_to_list_loop(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xaire_vec_to_list_loop(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Materializes a host vector's elements as a list for uniform traversal and formatting.
% -spec xaire_vec_to_list(list(A)) -> list(A).
xaire_vec_to_list(V) ->
    xaire_vec_to_list_loop(V, al_wrap((al_len(V) - 1)), nil).

%% Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling.
% -spec xaire_f64_two64() -> float().
xaire_f64_two64() ->
    (4294967296.0 * 4294967296.0).

%% Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules.
% -spec xaire_f64_neg_zero() -> float().
xaire_f64_neg_zero() ->
    (0.0 * -1.0).

%% Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0.
% -spec xaire_f64_nan() -> float().
xaire_f64_nan() ->
    (0.0 / 0.0).

%% Constructs IEEE-754 positive infinity (+inf).
% -spec xaire_f64_inf() -> float().
xaire_f64_inf() ->
    al_f64("inf").

%% Constructs IEEE-754 negative infinity (-inf).
% -spec xaire_f64_ninf() -> float().
xaire_f64_ninf() ->
    al_f64("-inf").

%% Tests IEEE-754 NaN via reflexivity failure (x != x).
% -spec xaire_f64_nan_p(float()) -> boolean().
xaire_f64_nan_p(X) ->
    (not (X == X)).

%% Distinguishes -0.0 from +0.0 using the sign of 1.0 / x.
% -spec xaire_f64_neg_zero_p(float()) -> boolean().
xaire_f64_neg_zero_p(X) ->
    ((X == 0.0) andalso ((1.0 / X) < 0.0)).

%% Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm.
% -spec xaire_f64_ldexp(float(), integer()) -> float().
xaire_f64_ldexp(X, K) ->
    case (K == 0) of
        true -> X;
        false -> case (K >= 64) of
            true -> xaire_f64_ldexp((X * xaire_f64_two64()), (K - 64));
            false -> case (K >= 1) of
                true -> xaire_f64_ldexp((X * 2.0), (K - 1));
                false -> case (K =< -64) of
                    true -> xaire_f64_ldexp((X / xaire_f64_two64()), (K + 64));
                    false -> xaire_f64_ldexp((X / 2.0), (K + 1))
                end
            end
        end
    end.

%% Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
%% payloads included, as AIR-L `l.bitcast` does on hardware.
% -spec xaire_bits_to_f64(any()) -> float().
xaire_bits_to_f64(U64) ->
    bits_to_f64(xaire_uwrap(U64, 64)).

%% Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
%% callers do on it (each extracts fixnum-sized fields from the 64-bit word).
% local
xaire_untyped(V) ->
    V.

%% Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included).
% -spec xaire_f64_to_bits(float()) -> any().
xaire_f64_to_bits(X) ->
    xaire_untyped(f64_to_bits(X)).

%% Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation.
% -spec xaire_bits32_to_f64(any()) -> float().
xaire_bits32_to_f64(U32) ->
    U = xaire_uwrap(U32, 32),
    P31 = 2147483648,
    P23 = 8388608,
    Sign = al_div(U, P31),
    Rem1 = al_mod(U, P31),
    Exp = al_div(Rem1, P23),
    Frac = al_mod(Rem1, P23),
    Mag = case (Exp == 255) of
        true -> xaire_f64_inf();
        false -> case (Exp == 0) of
            true -> case (Frac == 0) of
                true -> 0.0;
                false -> xaire_f64_ldexp(al_f64(Frac), -149)
            end;
            false -> xaire_f64_ldexp(al_f64((P23 + Frac)), (Exp - 150))
        end
    end,
    case (Exp == 255) of
        true -> xaire_bits_to_f64((((Sign * 9223372036854775808) + 9218868437227405312) + (Frac * 536870912)));
        false -> case (Sign == 1) of
            true -> (Mag * -1.0);
            false -> Mag
        end
    end.

%% Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges.
% -spec xaire_f64_to_bits32(float()) -> integer().
xaire_f64_to_bits32(X) ->
    case al_truthy(xaire_f64_nan_p(X)) of
        true -> U = xaire_f64_to_bits(X),
        Sign = al_div(U, 9223372036854775808),
        Payload = al_div(al_mod(U, 4503599627370496), 536870912),
        (((Sign * 2147483648) + 2139095040) + case (Payload == 0) of
    true -> 4194304;
    false -> Payload
end);
        false -> case (X == xaire_f64_inf()) of
            true -> 2139095040;
            false -> case (X == xaire_f64_ninf()) of
                true -> 4286578688;
                false -> case (X == 0.0) of
                    true -> case al_truthy(xaire_f64_neg_zero_p(X)) of
                        true -> 2147483648;
                        false -> 0
                    end;
                    false -> U64 = xaire_f64_to_bits(X),
                    P52 = 4503599627370496,
                    Sign_1 = al_div(U64, xaire_i64_half()),
                    Rem1 = al_mod(U64, xaire_i64_half()),
                    Exp64 = al_div(Rem1, P52),
                    Frac64 = al_mod(Rem1, P52),
                    Mant53 = (P52 + Frac64),
                    E64 = (Exp64 - 1075),
                    Sb32 = (Sign_1 * 2147483648),
                    case (E64 =< -203) of
                        true -> Sb32;
                        false ->
                            Shift = (-126 - (E64 + 52)),
                            TotalR = case (Shift > 0) of
                                true -> (29 + Shift);
                                false -> 29
                            end,
                            Den = xaire_pow2(TotalR),
                            Q = al_div(Mant53, Den),
                            Rem = al_mod(Mant53, Den),
                            Half = al_div(Den, 2),
                            Up = ((Rem > Half) orelse ((Rem == Half) andalso (al_mod(Q, 2) == 1))),
                            Q1 = case al_truthy(Up) of
                                true -> (Q + 1);
                                false -> Q
                            end,
                            case (Shift > 0) of
                                true ->
                                    case (Q1 >= 8388608) of
                                        true -> (Sb32 + 8388608);
                                        false -> (Sb32 + Q1)
                                    end;
                                false ->
                                    Exp32 = ((Exp64 - 896) + case (Q1 >= 16777216) of
    true -> 1;
    false -> 0
end),
                                    Q2 = case (Q1 >= 16777216) of
                                        true -> al_div(Q1, 2);
                                        false -> Q1
                                    end,
                                    case (Exp32 >= 255) of
                                        true -> (Sb32 + 2139095040);
                                        false -> (Sb32 + ((Exp32 * 8388608) + (Q2 - 8388608)))
                                    end
                            end
                    end
                end
            end
        end
    end.

%% Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32.
% local
% -spec xaire_f16_subnormal(integer(), integer()) -> integer().
xaire_f16_subnormal(Frac, Exp) ->
    case (Frac < 1024) of
        true -> xaire_f16_subnormal(al_wrap((Frac bsl 1)), al_wrap((Exp - 1)));
        false -> (al_wrap((Exp bsl 23)) bor al_wrap(((Frac band 1023) bsl 13)))
    end.

%% Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit.
% -spec xaire_f16_widen_bits(integer()) -> integer().
xaire_f16_widen_bits(Bits) ->
    Sign = al_wrap(((Bits band 32768) bsl 16)),
    Exp = ((Bits bsr 10) band 31),
    Frac = (Bits band 1023),
    Mant = al_wrap((Frac bsl 13)),
    (Sign bor case (Exp =:= 0) of
    true -> case (Frac =:= 0) of
        true -> 0;
        false -> xaire_f16_subnormal(Frac, 113)
    end;
    false -> case (Exp =:= 31) of
        true -> (2139095040 bor case (Frac =:= 0) of
    true -> 0;
    false -> (Mant bor 4194304)
end);
        false -> (al_wrap((al_wrap((Exp + 112)) bsl 23)) bor Mant)
    end
end).

%% Drop low significand bits without using the host floating-point rounding mode.
% local
% -spec xaire_f16_rne(integer(), integer()) -> integer().
xaire_f16_rne(Mant, Shift) ->
    Q = (Mant bsr (Shift band 63)),
    Den = al_wrap((1 bsl (Shift band 63))),
    R = (Mant band al_wrap((Den - 1))),
    Half = (Den bsr 1),
    case ((R > Half) orelse ((R =:= Half) andalso ((Q band 1) =:= 1))) of
        true -> al_wrap((Q + 1));
        false -> Q
    end.

%% Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN.
% -spec xaire_f16_narrow_bits(integer()) -> integer().
xaire_f16_narrow_bits(Bits) ->
    Sign = ((Bits bsr 16) band 32768),
    Exp = ((Bits bsr 23) band 255),
    Frac = (Bits band 8388607),
    case ((Exp =:= 255) andalso (not (Frac =:= 0))) of
        true -> 32256;
        false ->
            (Sign bor case (Exp >= 143) of
    true -> 31744;
    false -> case (Exp >= 113) of
        true -> al_wrap((al_wrap((al_wrap((Exp - 112)) bsl 10)) + xaire_f16_rne(Frac, 13)));
        false -> case (Exp >= 102) of
            true -> xaire_f16_rne((Frac bor 8388608), al_wrap((126 - Exp)));
            false -> 0
        end
    end
end)
    end.

%% Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip.
% -spec xaire_round_f32(float()) -> float().
xaire_round_f32(X) ->
    xaire_bits32_to_f64(xaire_f64_to_bits32(X)).

%% Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63.
% -spec xaire_cvt_f64_to_i64(float()) -> any().
xaire_cvt_f64_to_i64(X) ->
    U = xaire_f64_to_bits(X),
    P52 = 4503599627370496,
    Sign = al_div(U, xaire_i64_half()),
    Rem1 = al_mod(U, xaire_i64_half()),
    Exp = al_div(Rem1, P52),
    Frac = al_mod(Rem1, P52),
    case (Exp == 2047) of
        true -> xaire_i64_min();
        false -> case (Exp < 1023) of
            true -> 0;
            false -> Ub = (Exp - 1023),
            case (Ub >= 63) of
                true -> xaire_i64_min();
                false ->
                    M = (P52 + Frac),
                    Mag = case (Ub >= 52) of
                        true -> (M * xaire_pow2((Ub - 52)));
                        false -> al_div(M, xaire_pow2((52 - Ub)))
                    end,
                    case (Sign == 1) of
                        true -> (0 - Mag);
                        false -> Mag
                    end
            end
        end
    end.

%% Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even.
% -spec xaire_round_dyadic_f64(any(), integer(), integer()) -> float().
xaire_round_dyadic_f64(Mag, Exp, Sign) ->
    case (Mag == 0) of
        true ->
            case (Sign == 1) of
                true -> xaire_f64_neg_zero();
                false -> 0.0
            end;
        false ->
            Bl = xaire_bitlen_loop(Mag, 0),
            Sh = (Bl - 53),
            ETop = (Exp + (Bl - 1)),
            case (ETop > 1023) of
                true -> case (Sign == 1) of
                    true -> xaire_f64_ninf();
                    false -> xaire_f64_inf()
                end;
                false -> case (ETop < -1075) of
                    true -> case (Sign == 1) of
                        true -> xaire_f64_neg_zero();
                        false -> 0.0
                    end;
                    false -> Sh1 = case (ETop < -1022) of
                        true -> (-1074 - Exp);
                        false -> Sh
                    end,
                    Mant = case (Sh1 =< 0) of
                        true -> (Mag * xaire_pow2((0 - Sh1)));
                        false ->
                            D = xaire_pow2(Sh1),
                            Q = al_div(Mag, D),
                            Rem = al_mod(Mag, D),
                            Half = al_div(D, 2),
                            Up = ((Rem > Half) orelse ((Rem == Half) andalso (al_mod(Q, 2) == 1))),
                            case al_truthy(Up) of
                                true -> (Q + 1);
                                false -> Q
                            end
                    end,
                    Exp1 = (Exp + Sh1),
                    P52 = 4503599627370496,
                    P53 = 9007199254740992,
                    NormMant = case (Mant >= P53) of
                        true -> al_div(Mant, 2);
                        false -> Mant
                    end,
                    NormExp = case (Mant >= P53) of
                        true -> (Exp1 + 1);
                        false -> Exp1
                    end,
                    TopE = (NormExp + 52),
                    case (TopE > 1023) of
                        true -> case (Sign == 1) of
                            true -> xaire_f64_ninf();
                            false -> xaire_f64_inf()
                        end;
                        false -> case (NormMant < P52) of
                            true -> xaire_bits_to_f64(((Sign * xaire_i64_half()) + NormMant));
                            false -> Biased = (TopE + 1023),
                            xaire_bits_to_f64(((Sign * xaire_i64_half()) + ((Biased * P52) + (NormMant - P52))))
                        end
                    end
                end
            end
    end.

%% Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding.
% -spec xaire_round_dyadic_f32(any(), integer(), integer()) -> float().
xaire_round_dyadic_f32(Mag, Exp, Sign) ->
    case (Mag == 0) of
        true ->
            case (Sign == 1) of
                true -> xaire_f64_neg_zero();
                false -> 0.0
            end;
        false ->
            Bl = xaire_bitlen_loop(Mag, 0),
            Sh = (Bl - 24),
            ETop = (Exp + (Bl - 1)),
            case (ETop > 127) of
                true -> case (Sign == 1) of
                    true -> xaire_f64_ninf();
                    false -> xaire_f64_inf()
                end;
                false -> case (ETop < -150) of
                    true -> case (Sign == 1) of
                        true -> xaire_f64_neg_zero();
                        false -> 0.0
                    end;
                    false -> Sh1 = case (ETop < -126) of
                        true -> (-149 - Exp);
                        false -> Sh
                    end,
                    Mant = case (Sh1 =< 0) of
                        true -> (Mag * xaire_pow2((0 - Sh1)));
                        false ->
                            D = xaire_pow2(Sh1),
                            Q = al_div(Mag, D),
                            Rem = al_mod(Mag, D),
                            Half = al_div(D, 2),
                            Up = ((Rem > Half) orelse ((Rem == Half) andalso (al_mod(Q, 2) == 1))),
                            case al_truthy(Up) of
                                true -> (Q + 1);
                                false -> Q
                            end
                    end,
                    Exp1 = (Exp + Sh1),
                    P23 = 8388608,
                    P24 = 16777216,
                    NormMant = case (Mant >= P24) of
                        true -> al_div(Mant, 2);
                        false -> Mant
                    end,
                    NormExp = case (Mant >= P24) of
                        true -> (Exp1 + 1);
                        false -> Exp1
                    end,
                    TopE = (NormExp + 23),
                    case (TopE > 127) of
                        true -> case (Sign == 1) of
                            true -> xaire_f64_ninf();
                            false -> xaire_f64_inf()
                        end;
                        false -> case (NormMant < P23) of
                            true -> xaire_bits32_to_f64(((Sign * 2147483648) + NormMant));
                            false -> Biased = (TopE + 127),
                            xaire_bits32_to_f64(((Sign * 2147483648) + ((Biased * P23) + (NormMant - P23))))
                        end
                    end
                end
            end
    end.

%% Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA.
% -spec xaire_f64_unpack_fin(float()) -> xaae_int_list().
xaire_f64_unpack_fin(X) ->
    U = xaire_f64_to_bits(X),
    P52 = 4503599627370496,
    Sign = al_div(U, xaire_i64_half()),
    Rem1 = al_mod(U, xaire_i64_half()),
    Exp = al_div(Rem1, P52),
    Frac = al_mod(Rem1, P52),
    case ((Exp == 0) andalso (Frac == 0)) of
        true -> [Sign, 0, 0];
        false -> case (Exp == 0) of
            true -> [Sign, Frac, -1074];
            false -> [Sign, (P52 + Frac), (Exp - 1075)]
        end
    end.

%% Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload.
% local
% -spec xaire_fma_nan() -> float().
xaire_fma_nan() ->
    xaire_bits_to_f64(9221120237041090560).

%% Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits.
% -spec xaire_fma_core(float(), float(), float(), boolean()) -> float().
xaire_fma_core(A, B, C, IsF32) ->
    case (al_truthy(xaire_f64_nan_p(A)) orelse
        al_truthy(xaire_f64_nan_p(B)) orelse
        al_truthy(xaire_f64_nan_p(C))) of
        true -> xaire_fma_nan();
        false -> case ((A == xaire_f64_inf()) orelse
            (A == xaire_f64_ninf()) orelse
            (B == xaire_f64_inf()) orelse
            (B == xaire_f64_ninf())) of
            true -> case ((A == 0.0) orelse (B == 0.0)) of
                true -> xaire_fma_nan();
                false ->
                    P = (A * B),
                    Pneg = (P < 0.0),
                    case ((C == xaire_f64_inf()) andalso al_truthy(Pneg)) of
                        true -> xaire_fma_nan();
                        false -> case ((C == xaire_f64_ninf()) andalso (not al_truthy(Pneg))) of
                            true -> xaire_fma_nan();
                            false -> P
                        end
                    end
            end;
            false -> case ((C == xaire_f64_inf()) orelse (C == xaire_f64_ninf())) of
                true -> C;
                false -> Ua = xaire_f64_unpack_fin(A),
                Ub = xaire_f64_unpack_fin(B),
                Uc = xaire_f64_unpack_fin(C),
                Sa = al_nth(0, Ua),
                Ma = al_nth(1, Ua),
                Ea = al_nth(2, Ua),
                Sb = al_nth(0, Ub),
                Mb = al_nth(1, Ub),
                Eb = al_nth(2, Ub),
                Sc = al_nth(0, Uc),
                Mc = al_nth(1, Uc),
                Ec = al_nth(2, Uc),
                Psign = case (Sa == Sb) of
                    true -> 0;
                    false -> 1
                end,
                Pmag = (Ma * Mb),
                Pexp = (Ea + Eb),
                case ((Pmag == 0) andalso (Mc == 0)) of
                    true -> case ((Psign == 1) andalso (Sc == 1)) of
                        true -> xaire_f64_neg_zero();
                        false -> 0.0
                    end;
                    false -> case (Pmag == 0) of
                        true -> case al_truthy(IsF32) of
                            true -> xaire_round_f32(C);
                            false -> C
                        end;
                        false -> case (Mc == 0) of
                            true -> case al_truthy(IsF32) of
                                true -> xaire_round_dyadic_f32(Pmag, Pexp, Psign);
                                false -> xaire_round_dyadic_f64(Pmag, Pexp, Psign)
                            end;
                            false -> PSigned = case (Psign == 1) of
                                true -> (0 - Pmag);
                                false -> Pmag
                            end,
                            CSigned = case (Sc == 1) of
                                true -> (0 - Mc);
                                false -> Mc
                            end,
                            Diff = (Pexp - Ec),
                            case (Diff > 120) of
                                true -> Sh = (Diff - 120),
                                D = xaire_pow2(Sh),
                                CHi = xaire_trunc_div(CSigned, D),
                                CStk = case (al_mod(CSigned, D) == 0) of
                                    true -> 0;
                                    false -> case (CSigned < 0) of
                                        true -> -1;
                                        false -> 1
                                    end
                                end,
                                PSc = (PSigned * xaire_pow2(120)),
                                Tot = (PSc + (CHi + CStk)),
                                Tsign = case (Tot < 0) of
                                    true -> 1;
                                    false -> 0
                                end,
                                Tmag = case (Tot < 0) of
                                    true -> (0 - Tot);
                                    false -> Tot
                                end,
                                case (Tot == 0) of
                                    true -> 0.0;
                                    false -> case al_truthy(IsF32) of
                                        true -> xaire_round_dyadic_f32(Tmag, (Pexp - 120), Tsign);
                                        false -> xaire_round_dyadic_f64(Tmag, (Pexp - 120), Tsign)
                                    end
                                end;
                                false -> case (Diff < -120) of
                                    true -> Sh_1 = (-120 - Diff),
                                    D_1 = xaire_pow2(Sh_1),
                                    PHi = xaire_trunc_div(PSigned, D_1),
                                    PStk = case (al_mod(PSigned, D_1) == 0) of
                                        true -> 0;
                                        false -> case (PSigned < 0) of
                                            true -> -1;
                                            false -> 1
                                        end
                                    end,
                                    CSc = (CSigned * xaire_pow2(120)),
                                    Tot_1 = (CSc + (PHi + PStk)),
                                    Tsign_1 = case (Tot_1 < 0) of
                                        true -> 1;
                                        false -> 0
                                    end,
                                    Tmag_1 = case (Tot_1 < 0) of
                                        true -> (0 - Tot_1);
                                        false -> Tot_1
                                    end,
                                    case (Tot_1 == 0) of
                                        true -> 0.0;
                                        false -> case al_truthy(IsF32) of
                                            true -> xaire_round_dyadic_f32(Tmag_1, (Ec - 120), Tsign_1);
                                            false -> xaire_round_dyadic_f64(Tmag_1, (Ec - 120), Tsign_1)
                                        end
                                    end;
                                    false -> BaseE = case (Pexp < Ec) of
                                        true -> Pexp;
                                        false -> Ec
                                    end,
                                    PSc_1 = (PSigned * xaire_pow2((Pexp - BaseE))),
                                    CSc_1 = (CSigned * xaire_pow2((Ec - BaseE))),
                                    Tot_2 = (PSc_1 + CSc_1),
                                    case (Tot_2 == 0) of
                                        true -> 0.0;
                                        false ->
                                            Tsign_2 = case (Tot_2 < 0) of
                                                true -> 1;
                                                false -> 0
                                            end,
                                            Tmag_2 = case (Tot_2 < 0) of
                                                true -> (0 - Tot_2);
                                                false -> Tot_2
                                            end,
                                            case al_truthy(IsF32) of
                                                true -> xaire_round_dyadic_f32(Tmag_2, BaseE, Tsign_2);
                                                false -> xaire_round_dyadic_f64(Tmag_2, BaseE, Tsign_2)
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

%% Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma.
% -spec xaire_f64_fma(float(), float(), float()) -> float().
xaire_f64_fma(A, B, C) ->
    xaire_fma_core(A, B, C, nil).

%% Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding.
% -spec xaire_f32_fma(float(), float(), float()) -> float().
xaire_f32_fma(A, B, C) ->
    xaire_fma_core(A, B, C, true).

%% Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs).
% -spec xaire_f64_neg_bits(float()) -> float().
xaire_f64_neg_bits(X) ->
    U = xaire_f64_to_bits(X),
    H = xaire_i64_half(),
    xaire_bits_to_f64(
        case (U >= H) of
            true -> (U - H);
            false -> (U + H)
        end
    ).

%% Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp.
% -spec xaire_fcmp(string(), float(), float()) -> boolean().
xaire_fcmp(Pred, A, B) ->
    Ord = ((A == A) andalso (B == B)),
    case ((Pred =:= "eq") orelse (Pred =:= "oeq") orelse (Pred =:= "==")) of
        true -> case al_truthy(Ord) of true -> (A == B); false -> nil end;
        false -> case ((Pred =:= "ne") orelse (Pred =:= "une") orelse (Pred =:= "!=")) of
            true -> ((not al_truthy(Ord)) orelse (not (A == B)));
            false -> case (Pred =:= "one") of
                true -> case al_truthy(Ord) of true -> (not (A == B)); false -> nil end;
                false -> case (Pred =:= "ueq") of
                    true -> ((not al_truthy(Ord)) orelse (A == B));
                    false -> case ((Pred =:= "lt") orelse (Pred =:= "olt") orelse (Pred =:= "<")) of
                        true -> case al_truthy(Ord) of true -> (A < B); false -> nil end;
                        false -> case ((Pred =:= "le") orelse (Pred =:= "ole") orelse (Pred =:= "<=")) of
                            true -> case al_truthy(Ord) of true -> ((A < B) orelse (A == B)); false -> nil end;
                            false -> case ((Pred =:= "gt") orelse (Pred =:= "ogt") orelse (Pred =:= ">")) of
                                true -> case al_truthy(Ord) of true -> (A > B); false -> nil end;
                                false -> case ((Pred =:= "ge") orelse (Pred =:= "oge") orelse (Pred =:= ">=")) of
                                    true -> case al_truthy(Ord) of true -> ((A > B) orelse (A == B)); false -> nil end;
                                    false -> case (Pred =:= "ult") of
                                        true -> ((not al_truthy(Ord)) orelse (A < B));
                                        false -> case (Pred =:= "ule") of
                                            true -> ((not al_truthy(Ord)) orelse (A < B) orelse (A == B));
                                            false -> case (Pred =:= "ugt") of
                                                true -> ((not al_truthy(Ord)) orelse (A > B));
                                                false -> case (Pred =:= "uge") of
                                                    true -> ((not al_truthy(Ord)) orelse (A > B) orelse (A == B));
                                                    false -> case (Pred =:= "ord") of
                                                        true -> Ord;
                                                        false -> case (Pred =:= "uno") of
                                                            true -> (not al_truthy(Ord));
                                                            false -> case al_truthy(Ord) of true -> (A == B); false -> nil end
                                                        end
                                                    end
                                                end
                                            end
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

%% Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value.
xaire_mk_i64(N) ->
    ['xaire-i64', xaire_i64_wrap(N)].

%% Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value.
xaire_mk_int_typed(N, Ty) ->
    ['xaire-i64', xaire_int_wrap(N, xaire_type_bits(Ty))].

%% Wraps an unboxed host f64 as a tagged AIR-L raw float value.
xaire_mk_f64(X) ->
    ['xaire-f64', X].

%% Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value.
xaire_mk_ptr(Addr) ->
    ['xaire-ptr', xaire_uwrap(Addr, 64)].

%% Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs.
xaire_mk_b1(B) ->
    case (B =:= nil orelse B =:= []) of
        true -> ['xaire-b1', nil];
        false -> ['xaire-b1', true]
    end.

%% Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values.
xaire_mk_vec(Ety, Elems) ->
    ['xaire-vec', Ety, Elems].

%% Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag.
xaire_mk_href(Addr, Tag) ->
    ['xaire-href', xaire_uwrap(Addr, 64), Tag].

%% Constructs a tagged AIR-H closure value holding the target function name and captured environment list.
xaire_mk_clo(FnName, Caps) ->
    ['xaire-clo', FnName, Caps].

%% Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list.
xaire_mk_struct(Kind, Fields) ->
    ['xaire-struct', Kind, Fields].

%% Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit.
xaire_mk_aobj(Gen, Payload) ->
    ['xaire-aobj', Gen, Payload].

%% Checks whether a runtime value is an internal tagged record with a specific symbol head.
% -spec xaire_tag_head_p(any(), atom()) -> boolean().
xaire_tag_head_p(V, Tag) ->
    ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= Tag)).

%% Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects.
% -spec xaire_raw_p(any()) -> boolean().
xaire_raw_p(V) ->
    ((is_list(V) andalso V =/= []) andalso
        ((al_car(V) =:= 'xaire-i64') orelse
            (al_car(V) =:= 'xaire-f64') orelse
            (al_car(V) =:= 'xaire-ptr') orelse
            (al_car(V) =:= 'xaire-b1') orelse
            (al_car(V) =:= 'xaire-vec'))).

%% Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`.
xaire_mk_fut(Clo) ->
    ['xaire-fut', Clo].

%% Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs.
% -spec xaire_special_val_p(any()) -> boolean().
xaire_special_val_p(V) ->
    ((is_list(V) andalso V =/= []) andalso
        ((al_car(V) =:= 'xaire-href') orelse
            (al_car(V) =:= 'xaire-clo') orelse
            (al_car(V) =:= 'xaire-fut') orelse
            (al_car(V) =:= 'xaire-struct') orelse
            (al_car(V) =:= 'xaire-aobj') orelse
            (al_car(V) =:= 'xaire-hamt-fallback'))).

%% Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers.
xaire_unwrap_int(V) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-i64')) of
        true -> al_nth(1, V);
        false -> case al_truthy(xaire_tag_head_p(V, 'xaire-ptr')) of
            true -> al_nth(1, V);
            false -> case al_truthy(xaire_tag_head_p(V, 'xaire-b1')) of
                true -> case al_truthy(al_nth(1, V)) of
                    true -> 1;
                    false -> 0
                end;
                false -> case is_number(V) of
                    true -> V;
                    false -> nil
                end
            end
        end
    end.

%% Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans.
xaire_unwrap_strict_int(V) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-i64')) of
        true -> al_nth(1, V);
        false -> case is_number(V) of
            true -> V;
            false -> nil
        end
    end.

%% Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64.
xaire_unwrap_f64(V) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-f64')) of
        true -> al_nth(1, V);
        false -> case is_float(V) of
            true -> V;
            false -> nil
        end
    end.

%% Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value.
% -spec xaire_b1_true_p(any()) -> boolean().
xaire_b1_true_p(V) ->
    case (is_list(V) andalso V =/= []) of
        true ->
            H = al_car(V),
            case (H =:= 'xaire-b1') of
                true -> (not al_null(al_car(al_cdr(V))));
                false -> case (H =:= 'xaire-i64') of
                    true -> (not (al_car(al_cdr(V)) == 0));
                    false -> true
                end
            end;
        false -> (not (V =:= nil orelse V =:= []))
    end.

%% Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap).
% -spec xaire_deref(any(), xaae_gen_set()) -> {boolean(), any()}.
xaire_deref(V, DeadGens) ->
    case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= 'xaire-aobj')) of
        true ->
            Gen = al_car(al_cdr(V)),
            Payload = al_car(al_cdr(al_cdr(V))),
            case maps:is_key(Gen, DeadGens) of
                true -> {values, nil, [trap, "arena-use-after-free", ("deref of dead arena generation " ++ al_str(Gen))]};
                false -> xaire_deref(Payload, DeadGens)
            end;
        false -> {values, true, V}
    end.

%% Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas.
% -spec xaire_wrap_arena(any(), xaae_arena_stack()) -> any().
xaire_wrap_arena(V, ArenaStack) ->
    case (ArenaStack =:= nil orelse ArenaStack =:= []) of
        true -> V;
        false -> xaire_mk_aobj(al_car(al_car(ArenaStack)), V)
    end.

%% Tail-recursive deep check ensuring no nested dead arena objects exist
%% Prepends a list of values onto the dead-arena traversal worklist.
% -spec xaire_push_all_wl(list(A), list(A)) -> list(A).
xaire_push_all_wl(Xs, Wl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Wl;
        false -> xaire_push_all_wl(al_cdr(Xs), al_cons(al_car(Xs), Wl))
    end.

%% Pushes all keys and values of a map onto the dead-arena traversal worklist.
% -spec xaire_push_map_wl(list(Kt), #{Kt => Vt}, xaae_any_list()) -> xaae_any_list().
xaire_push_map_wl(Ks, M, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Wl;
        false ->
            K = al_car(Ks),
            xaire_push_map_wl(al_cdr(Ks), M, [K | al_cons(maps:get(K, M, nil), Wl)])
    end.

%% Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation.
% -spec xaire_check_no_dead_wl(xaae_any_list(), xaae_gen_set(), xaae_int_map()) -> {boolean(), any()}.
xaire_check_no_dead_wl(Wl, DeadGens, Agen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, nil};
        false ->
            Cur = al_car(Wl),
            Rem = al_cdr(Wl),
            {values, Ok, Dv} = xaire_deref(Cur, DeadGens),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dv};
                false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
                    true -> Addr = al_nth(1, Dv),
                    G = maps:get(Addr, Agen, nil),
                    case (is_number(G) andalso maps:is_key(G, DeadGens)) of
                        true -> {values, nil, [trap, "arena-use-after-free", ("dead arena href 0x" ++ xaire_to_hex(Addr))]};
                        false -> xaire_check_no_dead_wl(Rem, DeadGens, Agen)
                    end;
                    false -> case al_truthy(xaire_raw_p(Dv)) of
                        true -> xaire_check_no_dead_wl(Rem, DeadGens, Agen);
                        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-clo')) of
                            true -> xaire_check_no_dead_wl(xaire_push_all_wl(al_nth(2, Dv), Rem), DeadGens, Agen);
                            false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-fut')) of
                                true -> xaire_check_no_dead_wl(al_cons(al_nth(1, Dv), Rem), DeadGens, Agen);
                                false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                    true -> xaire_check_no_dead_wl(xaire_push_all_wl(al_nth(2, Dv), Rem), DeadGens, Agen);
                                    false -> case (is_list(Dv) andalso Dv =/= []) of
                                        true -> xaire_check_no_dead_wl([al_car(Dv) | al_cons(al_cdr(Dv), Rem)], DeadGens, Agen);
                                        false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                            true -> xaire_check_no_dead_wl(xaire_push_all_wl(xaire_vec_to_list(Dv), Rem), DeadGens, Agen);
                                            false -> case is_map(Dv) of
                                                true -> xaire_check_no_dead_wl(xaire_push_map_wl(maps:keys(Dv), Dv, Rem), DeadGens, Agen);
                                                false -> xaire_check_no_dead_wl(Rem, DeadGens, Agen)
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

%% Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
%% Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
% -spec xaire_push_zip_wl(list(A), list(B), xaae_pair_list(A, B)) -> xaae_pair_list(A, B).
xaire_push_zip_wl(Xs, Ys, Wl) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
        true -> Wl;
        false -> xaire_push_zip_wl(al_cdr(Xs), al_cdr(Ys), al_cons(al_cons(al_car(Xs), al_car(Ys)), Wl))
    end.

%% Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist.
% -spec xaire_push_map_cmp_wl(list(Kt), #{Kt => Vt}, #{Kt => Vt}, xaae_pair_list(Vt, Vt)) -> {boolean(), xaae_pair_list(Vt, Vt)}.
xaire_push_map_cmp_wl(Ks, M1, M2, Wl) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, true, Wl};
        false ->
            K = al_car(Ks),
            case (not maps:is_key(K, M2)) of
                true -> {values, nil, nil};
                false ->
                    xaire_push_map_cmp_wl(
                        al_cdr(Ks),
                        M1,
                        M2,
                        al_cons(al_cons(maps:get(K, M1, nil), maps:get(K, M2, nil)), Wl)
                    )
            end
    end.

%% Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb.
% -spec xaire_href_bigint_mag(xaae_mem_map(), any(), integer(), any()) -> any().
xaire_href_bigint_mag(Mem, Addr, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            Limb = xaire_read_bytes_le_loop(Mem, ((Addr + 24) + (I * 4)), 0, 4, 0),
            xaire_href_bigint_mag(Mem, Addr, (I - 1), ((Acc * 4294967296) + Limb))
    end.

%% Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24).
% -spec xaire_href_bigint_val(any(), xaae_mem_map()) -> any().
xaire_href_bigint_val(Addr, Mem) ->
    Hk = xaire_href_hdr_kind(Addr, Mem),
    Sign = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
    Nl = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 16), "i64")),
    case (is_number(Hk) andalso
        (Hk == 48) andalso
        is_number(Sign) andalso
        is_number(Nl) andalso
        (Nl >= 0) andalso
        (Nl =< 16384)) of
        true ->
            Mag = xaire_href_bigint_mag(Mem, Addr, (Nl - 1), 0),
            case (Sign < 0) of
                true -> (0 - Mag);
                false -> Mag
            end;
        false -> nil
    end.

%% Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values.
% -spec xaire_href_raw_struct_fields(xaae_mem_map(), any(), integer(), integer(), boolean(), xaae_any_list()) -> xaae_any_list().
xaire_href_raw_struct_fields(Mem, Addr, Off, Totb, IsF64, Acc) ->
    case (Off >= Totb) of
        true -> lists:reverse(Acc);
        false ->
            El = case al_truthy(IsF64) of
                true -> xaire_unwrap_f64(xaire_mem_load(Mem, (Addr + Off), "f64"));
                false -> xaire_unwrap_int(xaire_mem_load(Mem, (Addr + Off), "i64"))
            end,
            xaire_href_raw_struct_fields(Mem, Addr, (Off + 8), Totb, IsF64, al_cons(El, Acc))
    end.

%% Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present.
% local
% -spec xaire_href_vec_len_ok_p(any(), any(), xaae_mem_map()) -> boolean().
xaire_href_vec_len_ok_p(Addr, Vlen, Mem) ->
    case is_number(Vlen) of
        true ->
            case (not is_float(Vlen)) of
                true ->
                    case (Vlen >= 0) of
                        true ->
                            case (Vlen =< 65536) of
                                true ->
                                    begin
                                        Tb = xaire_href_totb(Addr, Mem),
                                        ((Tb == 0) orelse ((16 + (Vlen * 8)) =< Tb))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]).
% local
% -spec xaire_href_raw_totb_ok_p(any()) -> boolean().
xaire_href_raw_totb_ok_p(Totb) ->
    (is_number(Totb) andalso
        (not is_float(Totb)) andalso
        (Totb >= 16) andalso
        (Totb =< 524288) andalso
        (al_mod(Totb, 8) == 0)).

%% Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory.
% -spec xaire_deref_mem(any(), xaae_gen_set(), xaae_mem_map()) -> {boolean(), any()}.
xaire_deref_mem(V, DeadGens, Mem) ->
    case (not (is_list(V) andalso V =/= [])) of
        true -> {values, true, V};
        false ->
            {values, Ok, Dv} = xaire_deref(V, DeadGens),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Dv};
                false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                    (al_car(Dv) =:= 'xaire-href') andalso
                    (not (Mem =:= nil orelse Mem =:= []))) of
                    true -> Addr = al_car(al_cdr(Dv)),
                    Htag = al_car(al_cdr(al_cdr(Dv))),
                    case (Htag == 1) of
                        true -> {values, true, al_cons(xaire_mem_load(Mem, (Addr + 8), "val"), xaire_mem_load(Mem, (Addr + 16), "val"))};
                        false -> case (Htag == 5) of
                            true -> Hk = xaire_href_hdr_kind(Addr, Mem),
                            case (is_number(Hk) andalso (Hk == 104)) of
                                true -> Vlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
                                case al_truthy(xaire_href_vec_len_ok_p(Addr, Vlen, Mem)) of
                                    true -> {values, true, xaire_list_to_vec(xaire_href_vec_to_list(Mem, Addr, 0, Vlen, nil))};
                                    false -> {values, true, Dv}
                                end;
                                false -> case (is_number(Hk) andalso (Hk == 216)) of
                                    true -> {values, true, xaire_unwrap_f64(xaire_mem_load(Mem, (Addr + 8), "f64"))};
                                    false -> {values, true, Dv}
                                end
                            end;
                            false -> case (Htag == 6) of
                                true -> Iv = xaire_href_bigint_val(Addr, Mem),
                                case is_number(Iv) of
                                    true -> {values, true, Iv};
                                    false -> {values, true, Dv}
                                end;
                                false -> {values, true, Dv}
                            end
                        end
                    end;
                    false -> {values, true, Dv}
                end
            end
    end.

%% Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget.
% -spec xaire_reify_mem_collect_spine(any(), xaae_mem_map(), xaae_any_list(), xaae_gen_set(), xaae_gen_set(), integer()) -> any().
xaire_reify_mem_collect_spine(Cur, Mem, RevAcc, Vis, SpVis, Budget) ->
    case (Budget =< 0) of
        true -> {values, lists:reverse(RevAcc), Cur, 0};
        false -> case al_truthy(xaire_tag_head_p(Cur, 'xaire-aobj')) of
            true -> xaire_reify_mem_collect_spine(al_nth(2, Cur), Mem, RevAcc, Vis, SpVis, al_wrap((Budget - 1)));
            false -> case (Cur =:= nil orelse Cur =:= []) of
                true -> {values, lists:reverse(RevAcc), nil, Budget};
                false -> case (al_truthy(xaire_tag_head_p(Cur, 'xaire-href')) andalso
                    (al_nth(2, Cur) == 1) andalso
                    (not (Mem =:= nil orelse Mem =:= []))) of
                    true -> Addr = al_nth(1, Cur),
                    case (maps:is_key(Addr, Vis) orelse maps:is_key(Addr, SpVis)) of
                        true -> {values, lists:reverse(RevAcc), Cur, Budget};
                        false ->
                            xaire_reify_mem_collect_spine(
                                xaire_mem_load(Mem, (Addr + 16), "val"),
                                Mem,
                                al_cons(xaire_mem_load(Mem, (Addr + 8), "val"), RevAcc),
                                Vis,
                                al_put(SpVis, Addr, true),
                                al_wrap((Budget - 1))
                            )
                    end;
                    false -> case ((is_list(Cur) andalso Cur =/= []) andalso
                        (not al_truthy(xaire_raw_p(Cur))) andalso
                        (not al_truthy(xaire_special_val_p(Cur)))) of
                        true -> xaire_reify_mem_collect_spine(
                            al_cdr(Cur),
                            Mem,
                            al_cons(al_car(Cur), RevAcc),
                            Vis,
                            SpVis,
                            al_wrap((Budget - 1))
                        );
                        false -> {values, lists:reverse(RevAcc), Cur, Budget}
                    end
                end
            end
        end
    end.

%% Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes.
% local
% -spec xaire_reify_enter_href(any(), xaae_any_list(), xaae_mem_map(), xaae_gen_set(), integer()) -> any().
xaire_reify_enter_href(V, Stk, Mem, Vis, Budget) ->
    Addr = al_nth(1, V),
    Htag = al_nth(2, V),
    case ((Budget =< 0) orelse maps:is_key(Addr, Vis)) of
        true -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, Budget);
        false ->
            Vis1 = al_put(Vis, Addr, true),
            Stk1 = al_cons(['leave-href', Addr], Stk),
            B1 = al_wrap((Budget - 1)),
            case (Htag == 1) of
                true -> {values, Elems, Tail, B2} = xaire_reify_mem_collect_spine(V, Mem, nil, Vis, #{}, B1),
                case (Elems =:= nil orelse Elems =:= []) of
                    true -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B2);
                    false ->
                        xaire_reify_mem_loop(
                            enter,
                            al_car(Elems),
                            al_cons(['list-elems', al_cdr(Elems), nil, (not (Tail =:= nil orelse Tail =:= [])), Tail], Stk1),
                            Mem,
                            Vis1,
                            B2
                        )
                end;
                false -> case (Htag == 5) of
                    true -> Hk = xaire_href_hdr_kind(Addr, Mem),
                    case (is_number(Hk) andalso (Hk == 104)) of
                        true -> Vlen = xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64")),
                        case (al_truthy(xaire_href_vec_len_ok_p(Addr, Vlen, Mem)) andalso (Vlen =< B1)) of
                            true ->
                                Items = xaire_href_vec_to_list(Mem, Addr, 0, Vlen, nil),
                                case (Items =:= nil orelse Items =:= []) of
                                    true -> xaire_reify_mem_loop(ret, al_vec([]), Stk, Mem, Vis, B1);
                                    false ->
                                        xaire_reify_mem_loop(
                                            enter,
                                            al_car(Items),
                                            al_cons(['vec-items', al_cdr(Items), nil], Stk1),
                                            Mem,
                                            Vis1,
                                            al_wrap((B1 - Vlen))
                                        )
                                end;
                            false -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B1)
                        end;
                        false -> case (is_number(Hk) andalso ((Hk == 120) orelse (Hk == 152))) of
                            true -> Totb = xaire_href_totb(Addr, Mem),
                            case (al_truthy(xaire_href_raw_totb_ok_p(Totb)) andalso (al_div((Totb - 16), 8) =< B1)) of
                                true ->
                                    Fs = xaire_href_raw_struct_fields(Mem, Addr, 16, Totb, (Hk == 120), nil),
                                    xaire_reify_mem_loop(
                                        enter,
                                        xaire_mem_load(Mem, (Addr + 8), "val"),
                                        al_cons(['raw-struct', Fs], Stk1),
                                        Mem,
                                        Vis1,
                                        al_wrap((B1 - al_div((Totb - 16), 8)))
                                    );
                                false -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B1)
                            end;
                            false -> case (is_number(Hk) andalso (Hk == 216)) of
                                true -> xaire_reify_mem_loop(
                                    ret,
                                    xaire_unwrap_f64(xaire_mem_load(Mem, (Addr + 8), "f64")),
                                    Stk,
                                    Mem,
                                    Vis,
                                    B1
                                );
                                false -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B1)
                            end
                        end
                    end;
                    false -> case (Htag == 6) of
                        true -> Iv = xaire_href_bigint_val(Addr, Mem),
                        xaire_reify_mem_loop(
                            ret,
                            case is_number(Iv) of
                                true -> Iv;
                                false -> V
                            end,
                            Stk,
                            Mem,
                            Vis,
                            B1
                        );
                        false -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B1)
                    end
                end
            end
    end.

%% Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds.
% -spec xaire_reify_mem_loop(atom(), any(), xaae_any_list(), xaae_mem_map(), xaae_gen_set(), integer()) -> any().
xaire_reify_mem_loop(Mode, V, Stk, Mem, Vis, Budget) ->
    case (Mode =:= enter) of
        true -> case (Budget =< 0) of
            true -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, 0);
            false -> case al_truthy(xaire_tag_head_p(V, 'xaire-aobj')) of
                true -> xaire_reify_mem_loop(enter, al_nth(2, V), Stk, Mem, Vis, al_wrap((Budget - 1)));
                false -> case (al_truthy(xaire_tag_head_p(V, 'xaire-href')) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                    true -> xaire_reify_enter_href(V, Stk, Mem, Vis, Budget);
                    false -> case ((is_list(V) andalso V =/= []) andalso
                        (not al_truthy(xaire_raw_p(V))) andalso
                        (not al_truthy(xaire_special_val_p(V)))) of
                        true -> {values, Elems, Tail, B2} = xaire_reify_mem_collect_spine(V, Mem, nil, Vis, #{}, Budget),
                        case (Elems =:= nil orelse Elems =:= []) of
                            true -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, B2);
                            false ->
                                xaire_reify_mem_loop(
                                    enter,
                                    al_car(Elems),
                                    al_cons(['list-elems', al_cdr(Elems), nil, (not (Tail =:= nil orelse Tail =:= [])), Tail], Stk),
                                    Mem,
                                    Vis,
                                    B2
                                )
                        end;
                        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                            true -> Items = xaire_vec_to_list(V),
                            case (Items =:= nil orelse Items =:= []) of
                                true -> xaire_reify_mem_loop(ret, al_vec([]), Stk, Mem, Vis, al_wrap((Budget - 1)));
                                false ->
                                    xaire_reify_mem_loop(
                                        enter,
                                        al_car(Items),
                                        al_cons(['vec-items', al_cdr(Items), nil], Stk),
                                        Mem,
                                        Vis,
                                        al_wrap((Budget - 1))
                                    )
                            end;
                            false -> case is_map(V) of
                                true -> Kvs = xaire_map_plain_pairs(V),
                                case (Kvs =:= nil orelse Kvs =:= []) of
                                    true -> xaire_reify_mem_loop(ret, #{}, Stk, Mem, Vis, al_wrap((Budget - 1)));
                                    false ->
                                        xaire_reify_mem_loop(
                                            enter,
                                            al_car(al_car(Kvs)),
                                            al_cons(['map-kvs', al_cdr(Kvs), nil, key, al_cdr(al_car(Kvs)), nil], Stk),
                                            Mem,
                                            Vis,
                                            al_wrap((Budget - 1))
                                        )
                                end;
                                false -> xaire_reify_mem_loop(ret, V, Stk, Mem, Vis, al_wrap((Budget - 1)))
                            end
                        end
                    end
                end
            end
        end;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> V;
            false -> Fr = al_car(Stk),
            Rest = al_cdr(Stk),
            Ftag = al_car(Fr),
            case (Ftag =:= 'leave-href') of
                true -> xaire_reify_mem_loop(ret, V, Rest, Mem, maps:remove(al_nth(1, Fr), Vis), Budget);
                false -> case (Ftag =:= 'vec-items') of
                    true -> Rem = al_nth(1, Fr),
                    Ndone = al_cons(V, al_nth(2, Fr)),
                    case (Rem =:= nil orelse Rem =:= []) of
                        true -> xaire_reify_mem_loop(ret, xaire_list_to_vec(lists:reverse(Ndone)), Rest, Mem, Vis, Budget);
                        false ->
                            xaire_reify_mem_loop(
                                enter,
                                al_car(Rem),
                                al_cons(['vec-items', al_cdr(Rem), Ndone], Rest),
                                Mem,
                                Vis,
                                Budget
                            )
                    end;
                    false -> case (Ftag =:= 'raw-struct') of
                        true -> xaire_reify_mem_loop(ret, xaire_list_to_vec(al_cons(V, al_nth(1, Fr))), Rest, Mem, Vis, Budget);
                        false -> case (Ftag =:= 'list-elems') of
                            true -> Rem_1 = al_nth(1, Fr),
                            Ndone_1 = al_cons(V, al_nth(2, Fr)),
                            HasTail = al_nth(3, Fr),
                            RawTail = al_nth(4, Fr),
                            case (not (Rem_1 =:= nil orelse Rem_1 =:= [])) of
                                true -> xaire_reify_mem_loop(
                                    enter,
                                    al_car(Rem_1),
                                    al_cons(['list-elems', al_cdr(Rem_1), Ndone_1, HasTail, RawTail], Rest),
                                    Mem,
                                    Vis,
                                    Budget
                                );
                                false -> case al_truthy(HasTail) of
                                    true -> xaire_reify_mem_loop(enter, RawTail, al_cons(['list-tail', Ndone_1], Rest), Mem, Vis, Budget);
                                    false -> xaire_reify_mem_loop(ret, lists:reverse(Ndone_1), Rest, Mem, Vis, Budget)
                                end
                            end;
                            false -> case (Ftag =:= 'list-tail') of
                                true -> xaire_reify_mem_loop(ret, xaire_rt_append_prefix(al_nth(1, Fr), V), Rest, Mem, Vis, Budget);
                                false -> RemKvs = al_nth(1, Fr),
                                Phase = al_nth(3, Fr),
                                Slot = al_nth(4, Fr),
                                Rpairs = al_nth(5, Fr),
                                case (Phase =:= key) of
                                    true ->
                                        xaire_reify_mem_loop(
                                            enter,
                                            Slot,
                                            al_cons(['map-kvs', RemKvs, nil, val, V, Rpairs], Rest),
                                            Mem,
                                            Vis,
                                            Budget
                                        );
                                    false ->
                                        Np = al_cons(al_cons(Slot, V), Rpairs),
                                        case (RemKvs =:= nil orelse RemKvs =:= []) of
                                            true -> xaire_reify_mem_loop(ret, xaire_map_from_reified(Np, #{}), Rest, Mem, Vis, Budget);
                                            false ->
                                                xaire_reify_mem_loop(
                                                    enter,
                                                    al_car(al_car(RemKvs)),
                                                    al_cons(['map-kvs', al_cdr(RemKvs), nil, key, al_cdr(al_car(RemKvs)), Np], Rest),
                                                    Mem,
                                                    Vis,
                                                    Budget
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

%% Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
%% registry (as xaire-map-put-key does), so displaying the reified map still shows it.
% -spec xaire_map_from_reified(xaae_pair_list(any(), any()), xaae_any_map()) -> xaae_any_map().
xaire_map_from_reified(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false ->
            K = al_car(al_car(Ps)),
            V = al_cdr(al_car(Ps)),
            xaire_map_from_reified(
                al_cdr(Ps),
                case (K =:= K) of
                    true -> al_put(M, K, V);
                    false -> al_put(al_put(M, K, fun xaire_mkv_tag/1), xaire_nanreg_key(), al_cons(al_vec([fun xaire_mkv_tag/1, K, V, K]), xaire_map_nanreg(M)))
                end
            )
    end.

%% Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively.
% -spec xaire_reify_mem_val(any(), xaae_mem_map()) -> any().
xaire_reify_mem_val(V, Mem) ->
    xaire_reify_mem_loop(enter, V, nil, Mem, #{}, 65536).

%% Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
%% internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
%% because host `equal` would compare their addresses, generations, or internal wrapper boxes.
% -spec xaire_key_canon_loop(xaae_any_list(), boolean()) -> boolean().
xaire_key_canon_loop(Wl, Top) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> nil;
        false ->
            V = al_car(Wl),
            Rem = al_cdr(Wl),
            case al_truthy(xaire_tag_head_p(V, 'xaire-href')) of
                true -> true;
                false -> case al_truthy(xaire_tag_head_p(V, 'xaire-aobj')) of
                    true -> case al_truthy(Top) of
                        true -> xaire_key_canon_loop(al_cons(al_nth(2, V), Rem), nil);
                        false -> true
                    end;
                    false -> case al_truthy(xaire_tag_head_p(V, 'xaire-struct')) of
                        true -> xaire_key_canon_loop((al_nth(2, V) ++ Rem), nil);
                        false -> case (al_truthy(xaire_mkv_p(V)) orelse al_truthy(xaire_nanreg_key_p(V))) of
                            true -> true;
                            false -> case ((is_list(V) andalso V =/= []) andalso
                                (not al_truthy(xaire_raw_p(V))) andalso
                                (not al_truthy(xaire_special_val_p(V)))) of
                                true -> xaire_key_canon_loop([al_car(V) | al_cons(al_cdr(V), Rem)], nil);
                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                    true -> xaire_key_canon_loop((xaire_vec_to_list(V) ++ Rem), nil);
                                    false -> case is_map(V) of
                                        true -> xaire_key_canon_loop(xaire_push_map_wl(maps:keys(V), V, Rem), nil);
                                        false -> xaire_key_canon_loop(Rem, nil)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
%% host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
%% instead of the virtual address of one particular copy; other keys are used as-is.
% -spec xaire_map_key(any(), xaae_mem_map()) -> any().
xaire_map_key(Dk, Mem) ->
    case ((not (Mem =:= nil orelse Mem =:= [])) andalso al_truthy(xaire_key_canon_loop([Dk], true))) of
        true -> xaire_reify_mem_val(Dk, Mem);
        false -> Dk
    end.

%% Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
%% #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
xaire_mkv_tag(X) ->
    X.

%% True when a stored map value is a canonical-key entry box.
% -spec xaire_mkv_p(any()) -> boolean().
xaire_mkv_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (al_len(V) >= 3) andalso
        (al_len(V) =< 4) andalso
        (al_at(V, 0) =:= fun xaire_mkv_tag/1)).

%% Stored map value -> program value (unboxing a canonical-key entry).
xaire_mkv_val(V) ->
    case al_truthy(xaire_mkv_p(V)) of
        true -> al_at(V, 2);
        false -> V
    end.

%% Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors).
xaire_mkv_key(K, V) ->
    case al_truthy(xaire_mkv_p(V)) of
        true -> al_at(V, 1);
        false -> K
    end.

%% Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it.
xaire_nanreg_key() ->
    al_vec([fun xaire_mkv_tag/1, nanreg]).

%% True for the registry key in a host key list.
% -spec xaire_nanreg_key_p(any()) -> boolean().
xaire_nanreg_key_p(K) ->
    ((is_tuple(K) andalso element(1, K) =:= al_vec) andalso
        (al_len(K) == 2) andalso
        (al_at(K, 0) =:= fun xaire_mkv_tag/1)).

%% The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none).
% -spec xaire_map_nanreg(xaae_any_map()) -> xaae_any_list().
xaire_map_nanreg(M) ->
    al_map_get_or(M, xaire_nanreg_key(), nil).

%% Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
%% the value boxed together with the original key object, so map-keys returns what the program put. A key containing
%% NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
%% entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
% -spec xaire_map_put_key(xaae_any_map(), any(), any(), xaae_mem_map()) -> xaae_any_map().
xaire_map_put_key(M, K, V, Mem) ->
    Ck = xaire_map_key(K, Mem),
    case (not (Ck =:= Ck)) of
        true -> al_put(al_put(M, Ck, fun xaire_mkv_tag/1), xaire_nanreg_key(), al_cons(al_vec([fun xaire_mkv_tag/1, K, V, Ck]), xaire_map_nanreg(M)));
        false -> case (Ck =:= K) of
            true -> al_put(M, K, V);
            false -> al_put(M, Ck, al_vec([fun xaire_mkv_tag/1, K, V]))
        end
    end.

%% Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent).
% -spec xaire_map_get_key(xaae_any_map(), any(), xaae_mem_map()) -> any().
xaire_map_get_key(M, K, Mem) ->
    xaire_mkv_val(maps:get(xaire_map_key(K, Mem), M, nil)).

%% Number of program entries of a host map (the NaN-key registry is not one).
% -spec xaire_map_count(xaae_any_map()) -> integer().
xaire_map_count(M) ->
    case maps:is_key(xaire_nanreg_key(), M) of
        true -> (al_len(M) - 1);
        false -> al_len(M)
    end.

%% Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive.
% -spec xaire_map_merge(xaae_any_map(), xaae_any_map()) -> xaae_any_map().
xaire_map_merge(A, B) ->
    Ra = xaire_map_nanreg(A),
    Rb = xaire_map_nanreg(B),
    M = map_merge(A, B),
    case ((Ra =:= nil orelse Ra =:= []) orelse (Rb =:= nil orelse Rb =:= [])) of
        true -> M;
        false -> al_put(M, xaire_nanreg_key(), (Rb ++ Ra))
    end.

%% Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal.
% -spec xaire_fvec_nan_eq_p(any(), any(), integer(), integer(), boolean()) -> boolean().
xaire_fvec_nan_eq_p(A, B, I, N, IsF32) ->
    case (I >= N) of
        true -> true;
        false ->
            X = case al_truthy(IsF32) of
                true -> al_at(A, I);
                false -> al_at(A, I)
            end,
            Y = case al_truthy(IsF32) of
                true -> al_at(B, I);
                false -> al_at(B, I)
            end,
            case ((al_truthy(xaire_f64_nan_p(X)) andalso al_truthy(xaire_f64_nan_p(Y))) orelse (X =:= Y)) of
                true -> xaire_fvec_nan_eq_p(A, B, (I + 1), N, IsF32);
                false -> nil
            end
    end.

%% Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box.
% -spec xaire_nan_equal_wl(xaae_pair_list(any(), any())) -> boolean().
xaire_nan_equal_wl(Wl) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            A = al_car(al_car(Wl)),
            B = al_cdr(al_car(Wl)),
            Rem = al_cdr(Wl),
            case (is_float(A) andalso is_float(B)) of
                true -> case ((al_truthy(xaire_f64_nan_p(A)) andalso al_truthy(xaire_f64_nan_p(B))) orelse (A =:= B)) of
                    true -> xaire_nan_equal_wl(Rem);
                    false -> nil
                end;
                false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
                    true -> xaire_nan_equal_wl([al_cons(al_car(A), al_car(B)) | al_cons(al_cons(al_cdr(A), al_cdr(B)), Rem)]);
                    false -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                        (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                        true -> case (al_len(A) == al_len(B)) of
                            true -> xaire_nan_equal_wl(xaire_push_zip_wl(xaire_vec_to_list(A), xaire_vec_to_list(B), Rem));
                            false -> nil
                        end;
                        false -> case (is_map(A) andalso is_map(B)) of
                            true -> case (xaire_map_count(A) == xaire_map_count(B)) of
                                true -> xaire_nan_equal_wl(xaire_push_zip_wl(xaire_map_plain_pairs(A), xaire_map_plain_pairs(B), Rem));
                                false -> nil
                            end;
                            false -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                                (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                                true -> case ((al_len(A) == al_len(B)) andalso al_truthy(xaire_fvec_nan_eq_p(A, B, 0, al_len(A), nil))) of
                                    true -> xaire_nan_equal_wl(Rem);
                                    false -> nil
                                end;
                                false -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                                    (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                                    true -> case ((al_len(A) == al_len(B)) andalso al_truthy(xaire_fvec_nan_eq_p(A, B, 0, al_len(A), true))) of
                                        true -> xaire_nan_equal_wl(Rem);
                                        false -> nil
                                    end;
                                    false -> case (A =:= B) of
                                        true -> xaire_nan_equal_wl(Rem);
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry).
% -spec xaire_nanreg_take(xaae_any_list(), any(), xaae_any_list()) -> any().
xaire_nanreg_take(Reg, Ck, Acc) ->
    case (Reg =:= nil orelse Reg =:= []) of
        true -> {values, nil, lists:reverse(Acc)};
        false -> case al_truthy(xaire_nan_equal_wl([al_cons(al_at(al_car(Reg), 3), Ck)])) of
            true -> {values, al_car(Reg), (lists:reverse(Acc) ++ al_cdr(Reg))};
            false -> xaire_nanreg_take(al_cdr(Reg), Ck, al_cons(al_car(Reg), Acc))
        end
    end.

%% (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
%% each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
% -spec xaire_map_entries_loop(xaae_any_list(), xaae_any_map(), xaae_any_list(), xaae_pair_list(any(), any())) -> xaae_pair_list(any(), any()).
xaire_map_entries_loop(Ks, M, Reg, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_truthy(xaire_nanreg_key_p(al_car(Ks))) of
            true -> xaire_map_entries_loop(al_cdr(Ks), M, Reg, Acc);
            false -> case (al_car(Ks) =:= al_car(Ks)) of
                true -> xaire_map_entries_loop(
                    al_cdr(Ks),
                    M,
                    Reg,
                    al_cons(al_cons(al_car(Ks), maps:get(al_car(Ks), M, nil)), Acc)
                );
                false -> {values, Box, Reg1} = xaire_nanreg_take(Reg, al_car(Ks), nil),
                xaire_map_entries_loop(al_cdr(Ks), M, Reg1, al_cons(al_cons(al_car(Ks), Box), Acc))
            end
        end
    end.

%% All program entries of a host map as (host-key . stored-value), in key order.
% -spec xaire_map_entries(xaae_any_map()) -> xaae_pair_list(any(), any()).
xaire_map_entries(M) ->
    xaire_map_entries_loop(maps:keys(M), M, xaire_map_nanreg(M), nil).

%% Original key objects of a host map in its (canonical, native-matching) key order.
% -spec xaire_map_orig_keys(xaae_any_map()) -> xaae_any_list().
xaire_map_orig_keys(M) ->
    xaire_entries_orig_keys(xaire_map_entries(M), nil).

%% Original key objects of host-map entries.
% -spec xaire_entries_orig_keys(xaae_pair_list(any(), any()), xaae_any_list()) -> xaae_any_list().
xaire_entries_orig_keys(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xaire_entries_orig_keys(
                al_cdr(Es),
                al_cons(xaire_mkv_key(al_car(al_car(Es)), al_cdr(al_car(Es))), Acc)
            )
    end.

%% True when any stored value of the map is a canonical-key entry box.
% -spec xaire_map_has_mkv_p(xaae_any_list(), xaae_any_map()) -> boolean().
xaire_map_has_mkv_p(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(xaire_mkv_p(maps:get(al_car(Ks), M, nil))) of
            true -> true;
            false -> xaire_map_has_mkv_p(al_cdr(Ks), M)
        end
    end.

%% Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
%% and reification, where the canonical key prints and compares exactly like the original object).
% -spec xaire_map_plain(xaae_any_map()) -> xaae_any_map().
xaire_map_plain(M) ->
    case ((not maps:is_key(xaire_nanreg_key(), M)) andalso
        (not al_truthy(xaire_map_has_mkv_p(maps:keys(M), M)))) of
        true -> M;
        false -> xaire_plain_from_entries(xaire_map_entries(M), #{})
    end.

%% Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively).
% -spec xaire_plain_from_entries(xaae_pair_list(any(), any()), xaae_any_map()) -> xaae_any_map().
xaire_plain_from_entries(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            xaire_plain_from_entries(
                al_cdr(Es),
                al_put(Acc, al_car(al_car(Es)), xaire_mkv_val(al_cdr(al_car(Es))))
            )
    end.

%% (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries.
% -spec xaire_map_plain_pairs(xaae_any_map()) -> xaae_pair_list(any(), any()).
xaire_map_plain_pairs(M) ->
    xaire_entries_plain_pairs(xaire_map_entries(M), nil).

%% (host-key . program-value) pairs of host-map entries.
% -spec xaire_entries_plain_pairs(xaae_pair_list(any(), any()), xaae_pair_list(any(), any())) -> xaae_pair_list(any(), any()).
xaire_entries_plain_pairs(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xaire_entries_plain_pairs(
                al_cdr(Es),
                al_cons(al_cons(al_car(al_car(Es)), xaire_mkv_val(al_cdr(al_car(Es)))), Acc)
            )
    end.

%% Reifies a list of return values from virtual memory before finalizing interpreter output.
% -spec xaire_reify_mem_list(xaae_any_list(), xaae_mem_map(), xaae_gen_set(), xaae_any_list()) -> xaae_any_list().
xaire_reify_mem_list(Vals, Mem, Dgen, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false -> xaire_reify_mem_list(al_cdr(Vals), Mem, Dgen, al_cons(xaire_reify_mem_val(al_car(Vals), Mem), Acc))
    end.

%% Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word.
% -spec xaire_href_raw_payload_eq(any(), any(), integer(), integer(), boolean(), xaae_mem_map()) -> boolean().
xaire_href_raw_payload_eq(A1, A2, Off, Totb, IsF64, Mem) ->
    case (Off >= Totb) of
        true -> true;
        false -> case al_truthy(IsF64) of
            true -> F1 = xaire_unwrap_f64(xaire_mem_load(Mem, (A1 + Off), "f64")),
            F2 = xaire_unwrap_f64(xaire_mem_load(Mem, (A2 + Off), "f64")),
            case (is_float(F1) andalso is_float(F2) andalso (F1 == F2)) of
                true -> xaire_href_raw_payload_eq(A1, A2, (Off + 8), Totb, IsF64, Mem);
                false -> nil
            end;
            false -> I1 = xaire_unwrap_int(xaire_mem_load(Mem, (A1 + Off), "i64")),
            I2 = xaire_unwrap_int(xaire_mem_load(Mem, (A2 + Off), "i64")),
            case (is_number(I1) andalso is_number(I2) andalso (I1 == I2)) of
                true -> xaire_href_raw_payload_eq(A1, A2, (Off + 8), Totb, IsF64, Mem);
                false -> nil
            end
        end
    end.

%% Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist.
% -spec xaire_href_vec_push_wl(any(), any(), integer(), integer(), xaae_pair_list(any(), any()), xaae_mem_map()) -> xaae_pair_list(any(), any()).
xaire_href_vec_push_wl(A1, A2, I, N, Wl, Mem) ->
    case (I >= N) of
        true -> Wl;
        false ->
            E1 = xaire_mem_load(Mem, ((A1 + 16) + (I * 8)), "val"),
            E2 = xaire_mem_load(Mem, ((A2 + 16) + (I * 8)), "val"),
            xaire_href_vec_push_wl(A1, A2, (I + 1), N, al_cons(al_cons(E1, E2), Wl), Mem)
    end.

%% Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements.
% -spec xaire_href_raw_vs_vec_eq(any(), xaae_any_vec(), integer(), integer(), boolean(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_href_raw_vs_vec_eq(A1, V2, I, K, IsF64, DeadGens, Mem) ->
    case (I > K) of
        true -> {values, true, true};
        false ->
            {values, Ok2, El2} = xaire_deref_mem(al_at(V2, I), DeadGens, Mem),
            case (Ok2 =:= nil orelse Ok2 =:= []) of
                true -> {values, nil, El2};
                false -> case al_truthy(IsF64) of
                    true -> F1 = xaire_unwrap_f64(xaire_mem_load(Mem, ((A1 + 8) + (I * 8)), "f64")),
                    F2 = xaire_unwrap_f64(El2),
                    case (is_float(F1) andalso is_float(F2) andalso (F1 == F2)) of
                        true -> xaire_href_raw_vs_vec_eq(A1, V2, (I + 1), K, IsF64, DeadGens, Mem);
                        false -> {values, true, nil}
                    end;
                    false -> I1 = xaire_unwrap_int(xaire_mem_load(Mem, ((A1 + 8) + (I * 8)), "i64")),
                    I2 = xaire_unwrap_strict_int(El2),
                    case (is_number(I1) andalso is_number(I2) andalso (I1 == I2)) of
                        true -> xaire_href_raw_vs_vec_eq(A1, V2, (I + 1), K, IsF64, DeadGens, Mem);
                        false -> {values, true, nil}
                    end
                end
            end
    end.

%% Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps.
% local
% -spec xaire_deep_equal_wl_step(xaae_pair_list(any(), any()), xaae_gen_set(), xaae_mem_map(), integer()) -> any().
xaire_deep_equal_wl_step(Wl, DeadGens, Mem, Budget) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, true};
        false -> case (Budget =< 0) of
            true -> {values, nil, [trap, "fuel", "equal step or cycle limit exceeded"]};
            false -> Pr = al_car(Wl),
            Rem = al_cdr(Wl),
            B1 = al_wrap((Budget - 1)),
            {values, Ok1, Dx} = xaire_deref_mem(al_car(Pr), DeadGens, Mem),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> {values, nil, Dx};
                false ->
                    {values, Ok2, Dy} = xaire_deref_mem(al_cdr(Pr), DeadGens, Mem),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, nil, Dy};
                        false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-clo')) andalso
                            al_truthy(xaire_tag_head_p(Dy, 'xaire-clo'))) of
                            true -> case (Dx =:= Dy) of
                                true -> xaire_deep_equal_wl_step(Rem, DeadGens, Mem, B1);
                                false -> {values, true, nil}
                            end;
                            false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-clo')) orelse
                                al_truthy(xaire_tag_head_p(Dy, 'xaire-clo'))) of
                                true -> {values, true, nil};
                                false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-fut')) andalso
                                    al_truthy(xaire_tag_head_p(Dy, 'xaire-fut'))) of
                                    true -> case (Dx =:= Dy) of
                                        true -> xaire_deep_equal_wl_step(Rem, DeadGens, Mem, B1);
                                        false -> {values, true, nil}
                                    end;
                                    false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-fut')) orelse
                                        al_truthy(xaire_tag_head_p(Dy, 'xaire-fut'))) of
                                        true -> {values, true, nil};
                                        false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-href')) andalso
                                            al_truthy(xaire_tag_head_p(Dy, 'xaire-href'))) of
                                            true -> case ((al_nth(1, Dx) == al_nth(1, Dy)) andalso
                                                (al_nth(2, Dx) == al_nth(2, Dy)) andalso
                                                (not ((al_nth(2, Dx) == 5) andalso
                                                    (not (Mem =:= nil orelse Mem =:= [])) andalso
                                                    (xaire_href_hdr_kind(al_nth(1, Dx), Mem) =:= 120)))) of
                                                true -> xaire_deep_equal_wl_step(Rem, DeadGens, Mem, B1);
                                                false -> case ((al_nth(2, Dx) == 5) andalso
                                                    (al_nth(2, Dy) == 5) andalso
                                                    (not (Mem =:= nil orelse Mem =:= []))) of
                                                    true -> A1 = al_nth(1, Dx),
                                                    A2 = al_nth(1, Dy),
                                                    Hk1 = xaire_href_hdr_kind(A1, Mem),
                                                    Hk2 = xaire_href_hdr_kind(A2, Mem),
                                                    Tb1 = xaire_href_totb(A1, Mem),
                                                    Tb2 = xaire_href_totb(A2, Mem),
                                                    case (is_number(Hk1) andalso
                                                        is_number(Hk2) andalso
                                                        (Hk1 == Hk2) andalso
                                                        ((Hk1 == 120) orelse (Hk1 == 152)) andalso
                                                        (Tb1 == Tb2) andalso
                                                        al_truthy(xaire_href_raw_totb_ok_p(Tb1))) of
                                                        true -> case al_truthy(xaire_href_raw_payload_eq(A1, A2, 16, Tb1, (Hk1 == 120), Mem)) of
                                                            true ->
                                                                T1 = xaire_mem_load(Mem, (A1 + 8), "val"),
                                                                T2 = xaire_mem_load(Mem, (A2 + 8), "val"),
                                                                xaire_deep_equal_wl_step(al_cons(al_cons(T1, T2), Rem), DeadGens, Mem, B1);
                                                            false -> {values, true, nil}
                                                        end;
                                                        false -> case (is_number(Hk1) andalso is_number(Hk2) andalso (Hk1 == 104) andalso (Hk2 == 104)) of
                                                            true -> N1 = xaire_unwrap_int(xaire_mem_load(Mem, (A1 + 8), "i64")),
                                                            N2 = xaire_unwrap_int(xaire_mem_load(Mem, (A2 + 8), "i64")),
                                                            case (al_truthy(xaire_href_vec_len_ok_p(A1, N1, Mem)) andalso
                                                                al_truthy(xaire_href_vec_len_ok_p(A2, N2, Mem)) andalso
                                                                (N1 == N2)) of
                                                                true -> xaire_deep_equal_wl_step(xaire_href_vec_push_wl(A1, A2, 0, N1, Rem, Mem), DeadGens, Mem, B1);
                                                                false -> {values, true, nil}
                                                            end;
                                                            false -> {values, true, nil}
                                                        end
                                                    end;
                                                    false -> {values, true, nil}
                                                end
                                            end;
                                            false -> case (((al_truthy(xaire_tag_head_p(Dx, 'xaire-href')) andalso
                                                        (al_nth(2, Dx) == 5) andalso
                                                        (is_tuple(Dy) andalso element(1, Dy) =:= al_vec)) orelse
                                                    (al_truthy(xaire_tag_head_p(Dy, 'xaire-href')) andalso
                                                        (al_nth(2, Dy) == 5) andalso
                                                        (is_tuple(Dx) andalso element(1, Dx) =:= al_vec))) andalso
                                                (not (Mem =:= nil orelse Mem =:= []))) of
                                                true -> Hv = case al_truthy(xaire_tag_head_p(Dx, 'xaire-href')) of
                                                    true -> Dx;
                                                    false -> Dy
                                                end,
                                                Vv = case al_truthy(xaire_tag_head_p(Dx, 'xaire-href')) of
                                                    true -> Dy;
                                                    false -> Dx
                                                end,
                                                A1_1 = al_nth(1, Hv),
                                                Hk = xaire_href_hdr_kind(A1_1, Mem),
                                                Tb = xaire_href_totb(A1_1, Mem),
                                                case (is_number(Hk) andalso
                                                    ((Hk == 120) orelse (Hk == 152)) andalso
                                                    al_truthy(xaire_href_raw_totb_ok_p(Tb)) andalso
                                                    (al_len(Vv) == al_div((Tb - 8), 8))) of
                                                    true ->
                                                        K = al_div((Tb - 16), 8),
                                                        {values, Okc, Eqp} = xaire_href_raw_vs_vec_eq(A1_1, Vv, 1, K, (Hk == 120), DeadGens, Mem),
                                                        case (Okc =:= nil orelse Okc =:= []) of
                                                            true -> {values, nil, Eqp};
                                                            false -> case (Eqp =:= nil orelse Eqp =:= []) of
                                                                true -> {values, true, nil};
                                                                false -> T1_1 = xaire_mem_load(Mem, (A1_1 + 8), "val"),
                                                                xaire_deep_equal_wl_step(al_cons(al_cons(T1_1, al_at(Vv, 0)), Rem), DeadGens, Mem, B1)
                                                            end
                                                        end;
                                                    false -> {values, true, nil}
                                                end;
                                                false -> case (al_truthy(xaire_tag_head_p(Dx, 'xaire-struct')) andalso
                                                    al_truthy(xaire_tag_head_p(Dy, 'xaire-struct'))) of
                                                    true -> Fx = al_nth(2, Dx),
                                                    Fy = al_nth(2, Dy),
                                                    case ((al_nth(1, Dx) =:= al_nth(1, Dy)) andalso (xaire_list_len(Fx) == xaire_list_len(Fy))) of
                                                        true -> xaire_deep_equal_wl_step(xaire_push_zip_wl(Fx, Fy, Rem), DeadGens, Mem, B1);
                                                        false -> {values, true, nil}
                                                    end;
                                                    false -> case ((is_list(Dx) andalso Dx =/= []) andalso
                                                        (not al_truthy(xaire_raw_p(Dx))) andalso
                                                        (not al_truthy(xaire_special_val_p(Dx))) andalso
                                                        (is_list(Dy) andalso Dy =/= []) andalso
                                                        (not al_truthy(xaire_raw_p(Dy))) andalso
                                                        (not al_truthy(xaire_special_val_p(Dy)))) of
                                                        true -> xaire_deep_equal_wl_step(
                                                            [al_cons(al_car(Dx), al_car(Dy)) | al_cons(al_cons(al_cdr(Dx), al_cdr(Dy)), Rem)],
                                                            DeadGens,
                                                            Mem,
                                                            B1
                                                        );
                                                        false -> case ((is_tuple(Dx) andalso element(1, Dx) =:= al_vec) andalso
                                                            (is_tuple(Dy) andalso element(1, Dy) =:= al_vec)) of
                                                            true -> case (al_len(Dx) == al_len(Dy)) of
                                                                true ->
                                                                    xaire_deep_equal_wl_step(
                                                                        xaire_push_zip_wl(xaire_vec_to_list(Dx), xaire_vec_to_list(Dy), Rem),
                                                                        DeadGens,
                                                                        Mem,
                                                                        B1
                                                                    );
                                                                false -> {values, true, nil}
                                                            end;
                                                            false -> case (is_map(Dx) andalso is_map(Dy)) of
                                                                true -> case (not (xaire_map_count(Dx) == xaire_map_count(Dy))) of
                                                                    true -> {values, true, nil};
                                                                    false ->
                                                                        {values, Okm, Nwl} = xaire_push_map_cmp_wl(maps:keys(xaire_map_plain(Dx)), xaire_map_plain(Dx), xaire_map_plain(Dy), Rem),
                                                                        case (Okm =:= nil orelse Okm =:= []) of
                                                                            true -> {values, true, nil};
                                                                            false -> xaire_deep_equal_wl_step(Nwl, DeadGens, Mem, B1)
                                                                        end
                                                                end;
                                                                false -> case (Dx =:= Dy) of
                                                                    true -> xaire_deep_equal_wl_step(Rem, DeadGens, Mem, B1);
                                                                    false -> {values, true, nil}
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq.
% -spec xaire_deep_equal_wl(xaae_pair_list(any(), any()), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_deep_equal_wl(Wl, DeadGens, Mem) ->
    xaire_deep_equal_wl_step(Wl, DeadGens, Mem, 262144).

%% Computes proper-list length while dereferencing each cons link against dead-arena generations.
% -spec xaire_list_len_deref(any(), xaae_gen_set(), integer()) -> any().
xaire_list_len_deref(Xs, DeadGens, N) ->
    {values, Ok, Dv} = xaire_deref(Xs, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (Dv =:= nil orelse Dv =:= []) of
            true -> {values, true, N};
            false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv))) andalso
                (not al_truthy(xaire_special_val_p(Dv)))) of
                true -> xaire_list_len_deref(al_cdr(Dv), DeadGens, al_wrap((N + 1)));
                false -> {values, true, nil}
            end
        end
    end.

%% Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs.
% local
% -spec xaire_rt_list_length_vis(any(), xaae_gen_set(), xaae_mem_map(), integer(), xaae_gen_set()) -> any().
xaire_rt_list_length_vis(Xs, DeadGens, Mem, N, Vis) ->
    {values, Ok, Dv} = xaire_deref(Xs, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (al_nth(2, Dv) == 1)) of
            true -> Addr = al_nth(1, Dv),
            case maps:is_key(Addr, Vis) of
                true -> {values, nil, [trap, "fuel", "cyclic heap list in length"]};
                false ->
                    xaire_rt_list_length_vis(
                        xaire_mem_load(Mem, (Addr + 16), "val"),
                        DeadGens,
                        Mem,
                        al_wrap((N + 1)),
                        al_put(Vis, Addr, true)
                    )
            end;
            false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                (not al_truthy(xaire_raw_p(Dv))) andalso
                (not al_truthy(xaire_special_val_p(Dv)))) of
                true -> xaire_rt_list_length_vis(al_cdr(Dv), DeadGens, Mem, al_wrap((N + 1)), Vis);
                false -> {values, true, [N]}
            end
        end
    end.

%% Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length.
% -spec xaire_rt_list_length(any(), xaae_gen_set(), xaae_mem_map(), integer()) -> any().
xaire_rt_list_length(Xs, DeadGens, Mem, N) ->
    xaire_rt_list_length_vis(Xs, DeadGens, Mem, N, #{}).

%% Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness.
% local
% -spec xaire_rev_append_deref_vis(any(), xaae_any_list(), xaae_gen_set(), xaae_mem_map(), xaae_gen_set()) -> any().
xaire_rev_append_deref_vis(Xs, Tail, DeadGens, Mem, Vis) ->
    {values, Ok0, Dv0} = xaire_deref(Xs, DeadGens),
    case (Ok0 =:= nil orelse Ok0 =:= []) of
        true -> {values, nil, Dv0};
        false -> case (al_truthy(xaire_tag_head_p(Dv0, 'xaire-href')) andalso
            (al_nth(2, Dv0) == 1) andalso
            (not (Mem =:= nil orelse Mem =:= []))) of
            true -> Addr = al_nth(1, Dv0),
            case maps:is_key(Addr, Vis) of
                true -> {values, nil, [trap, "fuel", "cyclic heap list in h.rev.reuse"]};
                false ->
                    xaire_rev_append_deref_vis(
                        xaire_mem_load(Mem, (Addr + 16), "val"),
                        al_cons(xaire_mem_load(Mem, (Addr + 8), "val"), Tail),
                        DeadGens,
                        Mem,
                        al_put(Vis, Addr, true)
                    )
            end;
            false -> case (Dv0 =:= nil orelse Dv0 =:= []) of
                true -> {values, true, Tail};
                false -> case ((is_list(Dv0) andalso Dv0 =/= []) andalso
                    (not al_truthy(xaire_raw_p(Dv0))) andalso
                    (not al_truthy(xaire_special_val_p(Dv0)))) of
                    true -> xaire_rev_append_deref_vis(al_cdr(Dv0), al_cons(al_car(Dv0), Tail), DeadGens, Mem, Vis);
                    false -> {values, nil, [trap, "type", "h.rev.reuse expects proper list"]}
                end
            end
        end
    end.

%% Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists.
% -spec xaire_rev_append_deref(any(), xaae_any_list(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_rev_append_deref(Xs, Tail, DeadGens, Mem) ->
    xaire_rev_append_deref_vis(Xs, Tail, DeadGens, Mem, #{}).

%% Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks.
% -spec xaire_record_alloc_gen(xaae_int_map(), any(), integer(), integer(), integer()) -> xaae_int_map().
xaire_record_alloc_gen(Agen, Base, Off, Limit, Gen) ->
    case (Off >= Limit) of
        true -> Agen;
        false -> xaire_record_alloc_gen(al_put(Agen, (Base + Off), Gen), Base, (Off + 8), Limit, Gen)
    end.

%% Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
%% evst = (list mem hp agen asize)
% -spec xaire_evac_href_step(any(), any(), integer(), integer(), integer(), xaae_any_list(), xaae_gen_set(), integer(), xaae_any_list()) -> any().
xaire_evac_href_step(SrcAddr, DstBase, Off, Limit, Tag, Stk, DeadGens, OuterGen, Evst) ->
    case (Off >= Limit) of
        true -> xaire_evac_finish(xaire_mk_href(DstBase, Tag), Stk, DeadGens, OuterGen, Evst);
        false ->
            Mem = al_nth(0, Evst),
            Sw = maps:get((SrcAddr + Off), Mem, nil),
            case al_truthy(xaire_tag_head_p(Sw, wval)) of
                true -> xaire_evac_push(
                    al_nth(1, Sw),
                    al_cons(['ev-href-slot', SrcAddr, DstBase, Off, Limit, Tag], Stk),
                    DeadGens,
                    OuterGen,
                    Evst
                );
                false -> case (Sw =:= nil orelse Sw =:= []) of
                    true -> xaire_evac_href_step(SrcAddr, DstBase, (Off + 8), Limit, Tag, Stk, DeadGens, OuterGen, Evst);
                    false -> Nm = al_put(Mem, (DstBase + Off), Sw),
                    xaire_evac_href_step(
                        SrcAddr,
                        DstBase,
                        (Off + 8),
                        Limit,
                        Tag,
                        Stk,
                        DeadGens,
                        OuterGen,
                        [Nm, al_nth(1, Evst), al_nth(2, Evst), al_nth(3, Evst)]
                    )
                end
            end
    end.

%% Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation.
% -spec xaire_evac_finish(any(), xaae_any_list(), xaae_gen_set(), integer(), xaae_any_list()) -> any().
xaire_evac_finish(Val, Stk, DeadGens, OuterGen, Evst) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, true, al_cons(Val, Evst)};
        false ->
            Fr = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_nth(0, Fr),
            case (Tag =:= 'ev-aobj') of
                true -> Og = al_nth(1, Fr),
                xaire_evac_finish(
                    case (Og == 0) of
                        true -> Val;
                        false -> xaire_mk_aobj(Og, Val)
                    end,
                    Rem,
                    DeadGens,
                    OuterGen,
                    Evst
                );
                false -> case (Tag =:= 'ev-href-slot') of
                    true -> SrcAddr = al_nth(1, Fr),
                    DstBase = al_nth(2, Fr),
                    Off = al_nth(3, Fr),
                    Limit = al_nth(4, Fr),
                    Htag = al_nth(5, Fr),
                    Nm = al_put(al_nth(0, Evst), (DstBase + Off), [wval, Val]),
                    Nev = [Nm, al_nth(1, Evst), al_nth(2, Evst), al_nth(3, Evst)],
                    xaire_evac_href_step(SrcAddr, DstBase, (Off + 8), Limit, Htag, Rem, DeadGens, OuterGen, Nev);
                    false -> case (Tag =:= 'ev-cons-l') of
                        true -> xaire_evac_push(
                            al_nth(2, Fr),
                            al_cons(['ev-cons-r', al_nth(1, Fr), Val], Rem),
                            DeadGens,
                            OuterGen,
                            Evst
                        );
                        false -> case (Tag =:= 'ev-cons-r') of
                            true -> P = al_cons(al_nth(2, Fr), Val),
                            xaire_evac_finish(P, Rem, DeadGens, OuterGen, Evst);
                            false -> case (Tag =:= 'ev-vec') of
                                true -> Done = al_cons(Val, al_nth(2, Fr)),
                                Todo = al_nth(3, Fr),
                                case (Todo =:= nil orelse Todo =:= []) of
                                    true -> xaire_evac_finish(xaire_list_to_vec(lists:reverse(Done)), Rem, DeadGens, OuterGen, Evst);
                                    false ->
                                        xaire_evac_push(
                                            al_car(Todo),
                                            al_cons(['ev-vec', al_nth(1, Fr), Done, al_cdr(Todo)], Rem),
                                            DeadGens,
                                            OuterGen,
                                            Evst
                                        )
                                end;
                                false -> case (Tag =:= 'ev-struct') of
                                    true -> Done_1 = al_cons(Val, al_nth(3, Fr)),
                                    Todo_1 = al_nth(4, Fr),
                                    case (Todo_1 =:= nil orelse Todo_1 =:= []) of
                                        true ->
                                            xaire_evac_finish(
                                                xaire_mk_struct(al_nth(2, Fr), lists:reverse(Done_1)),
                                                Rem,
                                                DeadGens,
                                                OuterGen,
                                                Evst
                                            );
                                        false ->
                                            xaire_evac_push(
                                                al_car(Todo_1),
                                                al_cons(['ev-struct', al_nth(1, Fr), al_nth(2, Fr), Done_1, al_cdr(Todo_1)], Rem),
                                                DeadGens,
                                                OuterGen,
                                                Evst
                                            )
                                    end;
                                    false -> case (Tag =:= 'ev-clo') of
                                        true -> Done_2 = al_cons(Val, al_nth(3, Fr)),
                                        Todo_2 = al_nth(4, Fr),
                                        case (Todo_2 =:= nil orelse Todo_2 =:= []) of
                                            true ->
                                                Nclo = case al_truthy(al_nth(1, Fr)) of
                                                    true -> ['xaire-clo', al_nth(2, Fr), lists:reverse(Done_2), builtin];
                                                    false -> xaire_mk_clo(al_nth(2, Fr), lists:reverse(Done_2))
                                                end,
                                                xaire_evac_finish(Nclo, Rem, DeadGens, OuterGen, Evst);
                                            false ->
                                                xaire_evac_push(
                                                    al_car(Todo_2),
                                                    al_cons(['ev-clo', al_nth(1, Fr), al_nth(2, Fr), Done_2, al_cdr(Todo_2)], Rem),
                                                    DeadGens,
                                                    OuterGen,
                                                    Evst
                                                )
                                        end;
                                        false -> case (Tag =:= 'ev-fut') of
                                            true -> xaire_evac_finish(xaire_mk_fut(Val), Rem, DeadGens, OuterGen, Evst);
                                            false -> case (Tag =:= 'ev-map-k') of
                                                true -> CurPair = al_nth(1, Fr),
                                                xaire_evac_push(
                                                    al_cdr(CurPair),
                                                    al_cons(['ev-map-v', Val, al_nth(2, Fr), al_nth(3, Fr)], Rem),
                                                    DeadGens,
                                                    OuterGen,
                                                    Evst
                                                );
                                                false -> case (Tag =:= 'ev-map-v') of
                                                    true -> Done_3 = al_cons(al_cons(al_nth(1, Fr), Val), al_nth(3, Fr)),
                                                    Todo_3 = al_nth(2, Fr),
                                                    case (Todo_3 =:= nil orelse Todo_3 =:= []) of
                                                        true -> xaire_evac_finish(map_from_pairs(lists:reverse(Done_3)), Rem, DeadGens, OuterGen, Evst);
                                                        false ->
                                                            xaire_evac_push(
                                                                al_car(al_car(Todo_3)),
                                                                al_cons(['ev-map-k', al_car(Todo_3), al_cdr(Todo_3), Done_3], Rem),
                                                                DeadGens,
                                                                OuterGen,
                                                                Evst
                                                            )
                                                    end;
                                                    false -> xaire_evac_finish(Val, Rem, DeadGens, OuterGen, Evst)
                                                end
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

%% Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting.
% -spec xaire_evac_map_pairs(list(Kt), #{Kt => Vt}, xaae_pair_list(Kt, Vt)) -> xaae_pair_list(Kt, Vt).
xaire_evac_map_pairs(Ks, M, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Ks),
            xaire_evac_map_pairs(al_cdr(Ks), M, al_cons(al_cons(K, maps:get(K, M, nil)), Acc))
    end.

%% Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen.
% -spec xaire_evac_push(any(), xaae_any_list(), xaae_gen_set(), integer(), xaae_any_list()) -> any().
xaire_evac_push(V, Stk, DeadGens, OuterGen, Evst) ->
    case al_truthy(xaire_tag_head_p(V, 'xaire-aobj')) of
        true -> Gen = al_nth(1, V),
        Pl = al_nth(2, V),
        case maps:is_key(Gen, DeadGens) of
            true -> {values, nil, [trap, "arena-use-after-free", ("evacuate dead arena generation " ++ al_str(Gen))]};
            false -> case (Gen > OuterGen) of
                true -> xaire_evac_push(Pl, al_cons(['ev-aobj', OuterGen], Stk), DeadGens, OuterGen, Evst);
                false -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst)
            end
        end;
        false -> case al_truthy(xaire_raw_p(V)) of
            true -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst);
            false -> case al_truthy(xaire_tag_head_p(V, 'xaire-href')) of
                true -> Addr = al_nth(1, V),
                Htag = al_nth(2, V),
                Agen = al_nth(2, Evst),
                G = maps:get(Addr, Agen, nil),
                case (is_number(G) andalso maps:is_key(G, DeadGens)) of
                    true -> {values, nil, [trap, "arena-use-after-free", ("evacuate dead arena href 0x" ++ xaire_to_hex(Addr))]};
                    false -> case (is_number(G) andalso (G > OuterGen)) of
                        true -> Asize = al_nth(3, Evst),
                        Asz = al_map_get_or(Asize, Addr, 8),
                        Hp = al_nth(1, Evst),
                        Nhp = (Hp + Asz),
                        Agen1 = case (OuterGen > 0) of
                            true -> xaire_record_alloc_gen(Agen, Hp, 0, Asz, OuterGen);
                            false -> Agen
                        end,
                        _Th1 = Asz,
                        _Th2 = al_put(Asize, Hp, _Th1),
                        _Th3 = [al_nth(0, Evst), Nhp, Agen1, _Th2],
                        xaire_evac_href_step(Addr, Hp, 0, Asz, Htag, Stk, DeadGens, OuterGen, _Th3);
                        false -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst)
                    end
                end;
                false -> case al_truthy(xaire_tag_head_p(V, 'xaire-clo')) of
                    true -> Caps = al_nth(2, V),
                    IsBclo = (al_pairp(al_cdr(al_cdr(al_cdr(V)))) andalso (al_nth(3, V) =:= builtin)),
                    case (Caps =:= nil orelse Caps =:= []) of
                        true -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst);
                        false ->
                            xaire_evac_push(
                                al_car(Caps),
                                al_cons(['ev-clo', IsBclo, al_nth(1, V), nil, al_cdr(Caps)], Stk),
                                DeadGens,
                                OuterGen,
                                Evst
                            )
                    end;
                    false -> case al_truthy(xaire_tag_head_p(V, 'xaire-fut')) of
                        true -> xaire_evac_push(al_nth(1, V), al_cons(['ev-fut'], Stk), DeadGens, OuterGen, Evst);
                        false -> case al_truthy(xaire_tag_head_p(V, 'xaire-struct')) of
                            true -> Fs = al_nth(2, V),
                            case (Fs =:= nil orelse Fs =:= []) of
                                true -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst);
                                false ->
                                    xaire_evac_push(
                                        al_car(Fs),
                                        al_cons(['ev-struct', 0, al_nth(1, V), nil, al_cdr(Fs)], Stk),
                                        DeadGens,
                                        OuterGen,
                                        Evst
                                    )
                            end;
                            false -> case (is_list(V) andalso V =/= []) of
                                true -> xaire_evac_push(al_car(V), al_cons(['ev-cons-l', 0, al_cdr(V)], Stk), DeadGens, OuterGen, Evst);
                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                    true -> Xs = xaire_vec_to_list(V),
                                    case (Xs =:= nil orelse Xs =:= []) of
                                        true -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst);
                                        false -> xaire_evac_push(al_car(Xs), al_cons(['ev-vec', 0, nil, al_cdr(Xs)], Stk), DeadGens, OuterGen, Evst)
                                    end;
                                    false -> case is_map(V) of
                                        true -> Ks = maps:keys(V),
                                        case (Ks =:= nil orelse Ks =:= []) of
                                            true -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst);
                                            false ->
                                                Kvs = xaire_evac_map_pairs(Ks, V, nil),
                                                xaire_evac_push(
                                                    al_car(al_car(Kvs)),
                                                    al_cons(['ev-map-k', al_car(Kvs), al_cdr(Kvs), nil], Stk),
                                                    DeadGens,
                                                    OuterGen,
                                                    Evst
                                                )
                                        end;
                                        false -> xaire_evac_finish(V, Stk, DeadGens, OuterGen, Evst)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations.
% -spec xaire_evacuate_list(xaae_any_list(), xaae_gen_set(), integer(), xaae_any_list(), xaae_any_list()) -> any().
xaire_evacuate_list(Vals, DeadGens, OuterGen, Evst, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> {values, true, al_cons(lists:reverse(Acc), Evst)};
        false ->
            {values, Ok, Res} = xaire_evac_push(al_car(Vals), nil, DeadGens, OuterGen, Evst),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Res};
                false -> xaire_evacuate_list(al_cdr(Vals), DeadGens, OuterGen, al_cdr(Res), al_cons(al_car(Res), Acc))
            end
    end.

%% Canonical formatter (tail-recursive explicit stack)
%% Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
% -spec xaire_fmt_f64(float()) -> string().
xaire_fmt_f64(X) ->
    case al_truthy(xaire_f64_nan_p(X)) of
        true -> "nan";
        false -> case (X == xaire_f64_inf()) of
            true -> "inf";
            false -> case (X == xaire_f64_ninf()) of
                true -> "-inf";
                false -> al_str(X)
            end
        end
    end.

%% Joins a list of strings with a separator string using tail-recursive accumulation.
% -spec xaire_fmt_list_join(xaae_str_list(), string(), xaae_str_list()) -> string().
xaire_fmt_list_join(Xs, Sep, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Nxt = al_cdr(Xs),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> bytes_concat(lists:reverse(al_cons(al_car(Xs), Acc)));
                false -> xaire_fmt_list_join(Nxt, Sep, [Sep | al_cons(al_car(Xs), Acc)])
            end
    end.

%% Schedules reversed map key:value entries onto the explicit formatter stack.
% -spec xaire_push_map_fmt_rev(xaae_pair_list(any(), any()), xaae_fmt_stk()) -> xaae_fmt_stk().
xaire_push_map_fmt_rev(Rkvs, Stk) ->
    case (Rkvs =:= nil orelse Rkvs =:= []) of
        true -> Stk;
        false ->
            Kv = al_car(Rkvs),
            Nxt = al_cdr(Rkvs),
            S1 = [al_cons(1, al_car(Kv)) | [al_cons(0, ":") | al_cons(al_cons(1, al_cdr(Kv)), Stk)]],
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false -> xaire_push_map_fmt_rev(Nxt, al_cons(al_cons(0, " "), S1))
            end
    end.

%% Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting.
% -spec xaire_fmt_vec_elems(string(), xaae_any_list(), xaae_any_list()) -> xaae_any_list().
xaire_fmt_vec_elems(Ety, Elems, Acc) ->
    case (Elems =:= nil orelse Elems =:= []) of
        true -> lists:reverse(Acc);
        false ->
            El = al_car(Elems),
            xaire_fmt_vec_elems(
                Ety,
                al_cdr(Elems),
                al_cons(case (Ety =:= "f64") of
                    true -> xaire_bits_to_f64(El);
                    false -> case (Ety =:= "f32") of
                        true -> xaire_bits32_to_f64(El);
                        false -> El
                    end
                end, Acc)
            )
    end.

%% Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps.
% -spec xaire_fmt_loop(xaae_fmt_stk(), xaae_str_list()) -> string().
xaire_fmt_loop(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> bytes_concat(lists:reverse(Out));
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            Item = al_cdr(Top),
            case (Tag == 0) of
                true -> xaire_fmt_loop(Rem, al_cons(Item, Out));
                false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-aobj')) of
                    true -> xaire_fmt_loop(al_cons(al_cons(1, al_nth(2, Item)), Rem), Out);
                    false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-i64')) of
                        true -> xaire_fmt_loop(Rem, al_cons(al_str(al_nth(1, Item)), Out));
                        false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-f64')) of
                            true -> xaire_fmt_loop(Rem, al_cons(xaire_fmt_f64(al_nth(1, Item)), Out));
                            false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-b1')) of
                                true -> xaire_fmt_loop(
                                    Rem,
                                    al_cons(case al_truthy(al_nth(1, Item)) of
                                        true -> "t";
                                        false -> "nil"
                                    end, Out)
                                );
                                false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-ptr')) of
                                    true -> xaire_fmt_loop(Rem, al_cons(("#<ptr 0x" ++ (xaire_to_hex(al_nth(1, Item)) ++ ">")), Out));
                                    false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-href')) of
                                        true -> xaire_fmt_loop(
                                            Rem,
                                            al_cons(("#<href 0x" ++ (xaire_to_hex((al_nth(1, Item) + al_nth(2, Item))) ++ ">")), Out)
                                        );
                                        false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-clo')) of
                                            true -> xaire_fmt_loop(Rem, al_cons(("#<closure " ++ (al_nth(1, Item) ++ ">")), Out));
                                            false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-fut')) of
                                                true -> xaire_fmt_loop(Rem, al_cons("#<future>", Out));
                                                false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-hamt-fallback')) of
                                                    true -> xaire_fmt_loop(Rem, al_cons("#<hamt-fallback>", Out));
                                                    false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-struct')) of
                                                        true -> Fs = al_nth(2, Item),
                                                        xaire_fmt_loop(
                                                            xaire_push_sep_items(Fs, al_cons(al_cons(0, ">"), Rem)),
                                                            al_cons(("#<struct " ++ (al_nth(1, Item) ++ " ")), Out)
                                                        );
                                                        false -> case al_truthy(xaire_tag_head_p(Item, 'xaire-vec')) of
                                                            true -> Es = xaire_fmt_vec_elems(al_nth(1, Item), al_nth(2, Item), nil),
                                                            xaire_fmt_loop(xaire_push_sep_items(Es, al_cons(al_cons(0, ")"), Rem)), al_cons("#(", Out));
                                                            false -> case (is_list(Item) andalso Item =/= []) of
                                                                true -> Col = xaire_collect_pair(Item, nil),
                                                                case (al_null(al_cdr(Col)) andalso al_truthy(xaire_quote_form_rev_p(al_car(Col)))) of
                                                                    true -> xaire_fmt_loop(al_cons(al_cons(1, al_car(al_car(Col))), Rem), al_cons("'", Out));
                                                                    false ->
                                                                        xaire_fmt_loop(
                                                                            xaire_push_sep_items(
                                                                                lists:reverse(al_car(Col)),
                                                                                case al_null(al_cdr(Col)) of
                                                                                    true -> al_cons(al_cons(0, ")"), Rem);
                                                                                    false -> [al_cons(0, " . ") | [al_cons(1, al_cdr(Col)) | al_cons(al_cons(0, ")"), Rem)]]
                                                                                end
                                                                            ),
                                                                            al_cons("(", Out)
                                                                        )
                                                                end;
                                                                false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                                                    true -> Es_1 = xaire_vec_to_list(Item),
                                                                    xaire_fmt_loop(xaire_push_sep_items(Es_1, al_cons(al_cons(0, ")"), Rem)), al_cons("#(", Out));
                                                                    false -> case is_map(Item) of
                                                                        true -> Ks = maps:keys(Item),
                                                                        case (Ks =:= nil orelse Ks =:= []) of
                                                                            true -> xaire_fmt_loop(Rem, al_cons("#{}", Out));
                                                                            false ->
                                                                                Kvs = xaire_map_plain_pairs(Item),
                                                                                xaire_fmt_loop(
                                                                                    xaire_push_map_fmt_rev(lists:reverse(Kvs), al_cons(al_cons(0, "}"), Rem)),
                                                                                    al_cons("#{", Out)
                                                                                )
                                                                        end;
                                                                        false -> case is_float(Item) of
                                                                            true -> xaire_fmt_loop(Rem, al_cons(xaire_fmt_f64(Item), Out));
                                                                            false -> xaire_fmt_loop(Rem, al_cons(format_sexp(Item), Out))
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`.
% -spec xaire_quote_form_rev_p(xaae_any_list()) -> boolean().
xaire_quote_form_rev_p(Ritems) ->
    ((is_list(Ritems) andalso Ritems =/= []) andalso
        al_pairp(al_cdr(Ritems)) andalso
        al_null(al_cdr(al_cdr(Ritems))) andalso
        (al_car(al_cdr(Ritems)) =:= quote)).

%% Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail.
% -spec xaire_collect_pair(any(), xaae_any_list()) -> {xaae_any_list(), any()}.
xaire_collect_pair(P, Acc) ->
    case al_truthy(xaire_tag_head_p(P, 'xaire-aobj')) of
        true -> xaire_collect_pair(al_nth(2, P), Acc);
        false -> case ((is_list(P) andalso P =/= []) andalso
            (not al_truthy(xaire_raw_p(P))) andalso
            (not al_truthy(xaire_special_val_p(P)))) of
            true -> xaire_collect_pair(al_cdr(P), al_cons(al_car(P), Acc));
            false -> al_cons(Acc, P)
        end
    end.

%% Pushes reversed items separated by space tokens onto the explicit formatter stack.
% -spec xaire_push_sep_items_rev(xaae_any_list(), xaae_fmt_stk()) -> xaae_fmt_stk().
xaire_push_sep_items_rev(Ritems, Stk) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Stk;
        false ->
            It = al_car(Ritems),
            Nxt = al_cdr(Ritems),
            S1 = al_cons(al_cons(1, It), Stk),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false -> xaire_push_sep_items_rev(Nxt, al_cons(al_cons(0, " "), S1))
            end
    end.

%% Schedules a sequence of values onto the formatter stack in forward order with space separators.
% -spec xaire_push_sep_items(xaae_any_list(), xaae_fmt_stk()) -> xaae_fmt_stk().
xaire_push_sep_items(Items, Stk) ->
    xaire_push_sep_items_rev(lists:reverse(Items), Stk).

%% Formats any interpreter runtime value into its canonical printable string representation.
% -spec xaire_format_val(any()) -> string().
xaire_format_val(V) ->
    xaire_fmt_loop([al_cons(1, V)], nil).

%% Kind info: (list kind-num tag)
% -spec xaire_kind_info(string()) -> xaae_int_list().
xaire_kind_info(Name) ->
    case (Name =:= "pair") of
        true -> [8, 1];
        false -> case (Name =:= "string") of
            true -> [16, 2];
            false -> case (Name =:= "symbol") of
                true -> [24, 3];
                false -> case (Name =:= "closure") of
                    true -> [32, 4];
                    false -> case (Name =:= "cell") of
                        true -> [40, 5];
                        false -> case (Name =:= "bigint") of
                            true -> [48, 6];
                            false -> case (Name =:= "f64-vec") of
                                true -> [56, 5];
                                false -> case (Name =:= "ext-bytes") of
                                    true -> [64, 5];
                                    false -> case (Name =:= "pid") of
                                        true -> [72, 5];
                                        false -> case (Name =:= "f32-vec") of
                                            true -> [88, 5];
                                            false -> case (Name =:= "vec") of
                                                true -> [104, 5];
                                                false -> case (Name =:= "raw-f64-struct") of
                                                    true -> [120, 5];
                                                    false -> case (Name =:= "i64-vec") of
                                                        true -> [136, 5];
                                                        false -> case (Name =:= "raw-i64-struct") of
                                                            true -> [152, 5];
                                                            false -> case (Name =:= "map") of
                                                                true -> [168, 5];
                                                                false -> case (Name =:= "future") of
                                                                    true -> [176, 5];
                                                                    false -> case (Name =:= "i32-vec") of
                                                                        true -> [184, 5];
                                                                        false -> case (Name =:= "slice") of
                                                                            true -> [200, 5];
                                                                            false -> case (Name =:= "strbuf") of
                                                                                true -> [208, 5];
                                                                                false -> case (Name =:= "f64") of
                                                                                    true -> [216, 5];
                                                                                    false -> case (Name =:= "hnode") of
                                                                                        true -> [232, 5];
                                                                                        false -> case (Name =:= "u8-vec") of
                                                                                            true -> [248, 5];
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
    end.

%% Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI.
% -spec xaire_tc_slot_info(string()) -> xaae_any_list().
xaire_tc_slot_info(Name) ->
    case (Name =:= "base") of
        true -> [0, nil];
        false -> case (Name =:= "thread-kind") of
            true -> [8, nil];
            false -> case (Name =:= "nursery-start") of
                true -> [16, nil];
                false -> case (Name =:= "nursery-end") of
                    true -> [24, nil];
                    false -> case (Name =:= "nursery-size") of
                        true -> [32, nil];
                        false -> case (Name =:= "old-start") of
                            true -> [40, nil];
                            false -> case (Name =:= "old-end") of
                                true -> [48, nil];
                                false -> case (Name =:= "old-bump") of
                                    true -> [56, nil];
                                    false -> case (Name =:= "old-alt-start") of
                                        true -> [64, nil];
                                        false -> case (Name =:= "old-alt-end") of
                                            true -> [72, nil];
                                            false -> case (Name =:= "semi-size") of
                                                true -> [80, nil];
                                                false -> case (Name =:= "is-major") of
                                                    true -> [96, nil];
                                                    false -> case (Name =:= "weak-sym-head") of
                                                        true -> [104, nil];
                                                        false -> case (Name =:= "weak-sym-dirty") of
                                                            true -> [112, nil];
                                                            false -> case (Name =:= "remset-buf") of
                                                                true -> [120, nil];
                                                                false -> case (Name =:= "remset-count") of
                                                                    true -> [128, nil];
                                                                    false -> case (Name =:= "remset-cap") of
                                                                        true -> [136, nil];
                                                                        false -> case (Name =:= "gc-minor-cnt") of
                                                                            true -> [144, nil];
                                                                            false -> case (Name =:= "gc-major-cnt") of
                                                                                true -> [152, nil];
                                                                                false -> case (Name =:= "gc-bytes-alloc") of
                                                                                    true -> [160, nil];
                                                                                    false -> case (Name =:= "gc-bytes-live") of
                                                                                        true -> [168, nil];
                                                                                        false -> case (Name =:= "extra-argc") of
                                                                                            true -> [200, nil];
                                                                                            false -> case (Name =:= "catch-top") of
                                                                                                true -> [208, nil];
                                                                                                false -> case (Name =:= "mv-count") of
                                                                                                    true -> [216, nil];
                                                                                                    false -> case (Name =:= "mv-marker") of
                                                                                                        true -> [224, nil];
                                                                                                        false -> case (Name =:= "mv-roots") of
                                                                                                            true -> [232, true];
                                                                                                            false -> case (Name =:= "non-main") of
                                                                                                                true -> [272, nil];
                                                                                                                false -> case (Name =:= "jit-roots") of
                                                                                                                    true -> [280, true];
                                                                                                                    false -> case (Name =:= "sandbox") of
                                                                                                                        true -> [320, nil];
                                                                                                                        false -> case (Name =:= "jit-chain") of
                                                                                                                            true -> [400, true];
                                                                                                                            false -> case (Name =:= "equal-depth") of
                                                                                                                                true -> [440, nil];
                                                                                                                                false -> case (Name =:= "fmt-depth") of
                                                                                                                                    true -> [448, nil];
                                                                                                                                    false -> case (Name =:= "caps-mask") of
                                                                                                                                        true -> [496, nil];
                                                                                                                                        false -> case (Name =:= "stack-limit") of
                                                                                                                                            true -> [504, nil];
                                                                                                                                            false -> case (Name =:= "extra-args") of
                                                                                                                                                true -> [512, true];
                                                                                                                                                false -> case (Name =:= "catch-records") of
                                                                                                                                                    true -> [8704, nil];
                                                                                                                                                    false -> case (Name =:= "arena-stack") of
                                                                                                                                                        true -> [63424, nil];
                                                                                                                                                        false -> case (Name =:= "sb-stack-limit") of
                                                                                                                                                            true -> [65472, nil];
                                                                                                                                                            false -> case (Name =:= "root-stash") of
                                                                                                                                                                true -> [65480, true];
                                                                                                                                                                false -> case (Name =:= "arena-base") of
                                                                                                                                                                    true -> [65488, nil];
                                                                                                                                                                    false -> case (Name =:= "arena-depth") of
                                                                                                                                                                        true -> [65496, nil];
                                                                                                                                                                        false -> case (Name =:= "arena-epoch") of
                                                                                                                                                                            true -> [70112, nil];
                                                                                                                                                                            false -> case (Name =:= "arena-epoch-gen") of
                                                                                                                                                                                true -> [70120, nil];
                                                                                                                                                                                false -> case (Name =:= "arena-epochs") of
                                                                                                                                                                                    true -> [72192, nil];
                                                                                                                                                                                    false -> case (Name =:= "errbuf") of
                                                                                                                                                                                        true -> [65536, nil];
                                                                                                                                                                                        false -> case (Name =:= "efw") of
                                                                                                                                                                                            true -> [66560, nil];
                                                                                                                                                                                            false -> case (Name =:= "ffi-saved-hp") of
                                                                                                                                                                                                true -> [70016, nil];
                                                                                                                                                                                                false -> case (Name =:= "ffi-saved-hl") of
                                                                                                                                                                                                    true -> [70024, nil];
                                                                                                                                                                                                    false -> case (Name =:= "ffi-host-gs") of
                                                                                                                                                                                                        true -> [70032, nil];
                                                                                                                                                                                                        false -> case (Name =:= "ffi-depth") of
                                                                                                                                                                                                            true -> [70040, nil];
                                                                                                                                                                                                            false -> case (Name =:= "ffi-last-err") of
                                                                                                                                                                                                                true -> [70048, nil];
                                                                                                                                                                                                                false -> case (Name =:= "ffi-saved-fp") of
                                                                                                                                                                                                                    true -> [70056, nil];
                                                                                                                                                                                                                    false -> case (Name =:= "ffi-cleanup-top") of
                                                                                                                                                                                                                        true -> [70064, nil];
                                                                                                                                                                                                                        false -> case (Name =:= "ffi-tramp-prev") of
                                                                                                                                                                                                                            true -> [70072, nil];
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

%% Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store.
% -spec xaire_tc_slot_qwords(string()) -> integer().
xaire_tc_slot_qwords(Name) ->
    case (Name =:= "mv-roots") of
        true -> 4;
        false -> case (Name =:= "extra-args") of
            true -> 1024;
            false -> case (Name =:= "jit-roots") of
                true -> 2;
                false -> case (Name =:= "sandbox") of
                    true -> 10;
                    false -> case (Name =:= "catch-records") of
                        true -> 6836;
                        false -> case (Name =:= "arena-stack") of
                            true -> 256;
                            false -> case (Name =:= "arena-epochs") of
                                true -> 64;
                                false -> case (Name =:= "errbuf") of
                                    true -> 128;
                                    false -> case (Name =:= "efw") of
                                        true -> 8;
                                        false -> case (not al_null(xaire_tc_slot_info(Name))) of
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

%% Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks.
% -spec xaire_val_tag(any(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_val_tag(V, DeadGens, Mem) ->
    {values, Ok, Dv} = xaire_deref(V, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false ->
            {values, true, case al_truthy(xaire_raw_p(Dv)) of
    true -> -1;
    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
        true -> al_nth(2, Dv);
        false -> case al_truthy(xaire_fixnum_p(Dv)) of
            true -> 0;
            false -> case is_number(Dv) of
                true -> 6;
                false -> case (Dv =:= nil orelse Dv =:= []) of
                    true -> 7;
                    false -> case is_list(Dv) of
                        true -> 2;
                        false -> case is_atom(Dv) of
                            true -> 3;
                            false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-clo')) of
                                true -> 4;
                                false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-fut')) of
                                    true -> 5;
                                    false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                        true -> 5;
                                        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-hamt-fallback')) of
                                            true -> 5;
                                            false -> case (is_list(Dv) andalso Dv =/= []) of
                                                true -> 1;
                                                false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    is_map(Dv) orelse
                                                    is_float(Dv) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) orelse
                                                    al_truthy(slicep(Dv)) orelse
                                                    al_truthy(strbufp(Dv)) orelse
                                                    is_pid(Dv) orelse
                                                    (is_tuple(Dv) andalso element(1, Dv) =:= al_future)) of
                                                    true -> 5;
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
end}
    end.

%% Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address.
% -spec xaire_href_hdr_kind(any(), xaae_mem_map()) -> any().
xaire_href_hdr_kind(Addr, Mem) ->
    W = maps:get(Addr, Mem, nil),
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> case al_truthy(xaire_tag_head_p(W, wraw)) of
            true -> (al_mod(al_nth(1, W), 256) band 248);
            false -> case is_number(W) of
                true -> (al_mod(W, 256) band 248);
                false -> nil
            end
        end
    end.

%% Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds.
% -spec xaire_guard_kind_p(any()) -> boolean().
xaire_guard_kind_p(K) ->
    (is_list(K) andalso
        ((not al_null(xaire_kind_info(K))) orelse
            (K =:= "fix") orelse
            (K =:= "nil") orelse
            (K =:= "number") orelse
            (K =:= "list"))).

%% Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.).
% -spec xaire_val_is_kind_p(any(), string(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_val_is_kind_p(V, Kname, DeadGens, Mem) ->
    {values, Ok, Dv} = xaire_deref(V, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (Kname =:= "fix") of
            true -> {values, true, xaire_fixnum_p(Dv)};
            false -> case (Kname =:= "nil") of
                true -> {values, true, (Dv =:= nil orelse Dv =:= [])};
                false -> case (Kname =:= "number") of
                    true -> {values, true, case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
    true -> Tg = al_nth(2, Dv),
    Hk = xaire_href_hdr_kind(al_nth(1, Dv), Mem),
    ((Tg == 6) orelse ((Tg == 5) andalso is_number(Hk) andalso (Hk == 216)));
    false -> (is_number(Dv) orelse is_float(Dv))
end};
                    false -> case (Kname =:= "list") of
                        true -> {values, true, case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
    true -> (al_nth(2, Dv) == 1);
    false -> ((Dv =:= nil orelse Dv =:= []) orelse
        ((is_list(Dv) andalso Dv =/= []) andalso
            (not al_truthy(xaire_raw_p(Dv))) andalso
            (not al_truthy(xaire_special_val_p(Dv)))))
end};
                        false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) of
                            true -> Ki = xaire_kind_info(Kname),
                            Addr = al_nth(1, Dv),
                            Tg_1 = al_nth(2, Dv),
                            Hk_1 = xaire_href_hdr_kind(Addr, Mem),
                            {values, true, case (Kname =:= "vec") of
    true ->
        ((Tg_1 == 5) andalso
            is_number(Hk_1) andalso
            ((Hk_1 == 104) orelse (Hk_1 == 120) orelse (Hk_1 == 152)));
    false ->
        ((not (Ki =:= nil orelse Ki =:= [])) andalso
            (Tg_1 == al_nth(1, Ki)) andalso
            is_number(Hk_1) andalso
            (Hk_1 == al_nth(0, Ki)))
end};
                            false -> {values, true, case al_truthy(xaire_raw_p(Dv)) of
    true -> nil;
    false -> case (Kname =:= "pair") of
        true -> ((is_list(Dv) andalso Dv =/= []) andalso (not al_truthy(xaire_special_val_p(Dv))));
        false -> case (Kname =:= "string") of
            true -> is_list(Dv);
            false -> case (Kname =:= "symbol") of
                true -> ((not (Dv =:= nil orelse Dv =:= [])) andalso is_atom(Dv));
                false -> case (Kname =:= "closure") of
                    true -> xaire_tag_head_p(Dv, 'xaire-clo');
                    false -> case (Kname =:= "bigint") of
                        true -> (is_number(Dv) andalso (not al_truthy(xaire_fixnum_p(Dv))));
                        false -> case (Kname =:= "f64-vec") of
                            true -> (is_tuple(Dv) andalso element(1, Dv) =:= al_vec);
                            false -> case (Kname =:= "pid") of
                                true -> is_pid(Dv);
                                false -> case (Kname =:= "f32-vec") of
                                    true -> (is_tuple(Dv) andalso element(1, Dv) =:= al_vec);
                                    false -> case (Kname =:= "vec") of
                                        true -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                    true ->
                                                        ((al_nth(1, Dv) =:= "vec") orelse
                                                            (al_nth(1, Dv) =:= "raw-f64-struct") orelse
                                                            (al_nth(1, Dv) =:= "raw-i64-struct"));
                                                    false -> nil
                                                end
                                        end;
                                        false -> case (Kname =:= "raw-f64-struct") of
                                            true -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                true ->
                                                    (al_nth(1, Dv) =:= "raw-f64-struct");
                                                false -> nil
                                            end;
                                            false -> case (Kname =:= "i64-vec") of
                                                true -> (is_tuple(Dv) andalso element(1, Dv) =:= al_vec);
                                                false -> case (Kname =:= "raw-i64-struct") of
                                                    true -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                        true ->
                                                            (al_nth(1, Dv) =:= "raw-i64-struct");
                                                        false -> nil
                                                    end;
                                                    false -> case (Kname =:= "map") of
                                                        true -> is_map(Dv);
                                                        false -> case (Kname =:= "future") of
                                                            true -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_future) of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    xaire_tag_head_p(Dv, 'xaire-fut')
                                                            end;
                                                            false -> case (Kname =:= "i32-vec") of
                                                                true -> (is_tuple(Dv) andalso element(1, Dv) =:= al_vec);
                                                                false -> case (Kname =:= "slice") of
                                                                    true -> slicep(Dv);
                                                                    false -> case (Kname =:= "strbuf") of
                                                                        true -> strbufp(Dv);
                                                                        false -> case (Kname =:= "f64") of
                                                                            true -> is_float(Dv);
                                                                            false -> case (Kname =:= "u8-vec") of
                                                                                true -> (is_tuple(Dv) andalso element(1, Dv) =:= al_vec);
                                                                                false -> case (Kname =:= "cell") of
                                                                                    true -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                                                        true ->
                                                                                            (al_nth(1, Dv) =:= "cell");
                                                                                        false -> nil
                                                                                    end;
                                                                                    false -> case (Kname =:= "hnode") of
                                                                                        true -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                                                            true ->
                                                                                                (al_nth(1, Dv) =:= "hnode");
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case (Kname =:= "ext-bytes") of
                                                                                            true -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                                                                true ->
                                                                                                    (al_nth(1, Dv) =:= "ext-bytes");
                                                                                                false -> nil
                                                                                            end;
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
end}
                        end
                    end
                end
            end
        end
    end.

%% Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification.
% -spec xaire_val_len(any(), xaae_gen_set(), xaae_mem_map()) -> any().
xaire_val_len(V, DeadGens, Mem) ->
    {values, Ok, Dv} = xaire_deref(V, DeadGens),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, Dv};
        false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
            true -> {values, true, al_len(Dv)};
            false -> case is_list(Dv) of
                true -> {values, true, al_len(Dv)};
                false -> case is_map(Dv) of
                    true -> {values, true, xaire_map_count(Dv)};
                    false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                        true -> {values, true, al_len(Dv)};
                        false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                            true -> {values, true, al_len(Dv)};
                            false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                true -> {values, true, al_len(Dv)};
                                false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                    true -> {values, true, al_len(Dv)};
                                    false -> case (is_tuple(Dv) andalso element(1, Dv) =:= al_vec) of
                                        true -> {values, true, al_len(Dv)};
                                        false -> case al_truthy(slicep(Dv)) of
                                            true -> {values, true, al_len(Dv)};
                                            false -> case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
                                                true -> {values, true, xaire_list_len(al_nth(2, Dv))};
                                                false -> case (al_truthy(xaire_tag_head_p(Dv, 'xaire-href')) andalso (not (Mem =:= nil orelse Mem =:= []))) of
                                                    true -> Addr = al_nth(1, Dv),
                                                    Htag = al_nth(2, Dv),
                                                    case (Htag == 1) of
                                                        true -> {values, Okl, Rlen} = xaire_rt_list_length(Dv, DeadGens, Mem, 0),
                                                        case (Okl =:= nil orelse Okl =:= []) of
                                                            true -> {values, nil, Rlen};
                                                            false -> {values, true, al_car(Rlen)}
                                                        end;
                                                        false -> case (Htag == 5) of
                                                            true -> Hk = xaire_href_hdr_kind(Addr, Mem),
                                                            case ((Hk =:= 104) orelse
                                                                (Hk =:= 168) orelse
                                                                (Hk =:= 56) orelse
                                                                (Hk =:= 88) orelse
                                                                (Hk =:= 136) orelse
                                                                (Hk =:= 184) orelse
                                                                (Hk =:= 248)) of
                                                                true -> {values, true, xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 8), "i64"))};
                                                                false -> case ((Hk =:= 120) orelse (Hk =:= 152)) of
                                                                    true -> {values, true, al_div((xaire_href_totb(Addr, Mem) - 8), 8)};
                                                                    false -> case (Hk =:= 200) of
                                                                        true -> {values, true, xaire_unwrap_int(xaire_mem_load(Mem, (Addr + 24), "i64"))};
                                                                        false -> {values, true, nil}
                                                                    end
                                                                end
                                                            end;
                                                            false -> {values, true, nil}
                                                        end
                                                    end;
                                                    false -> case ((is_list(Dv) andalso Dv =/= []) andalso
                                                        (not al_truthy(xaire_raw_p(Dv))) andalso
                                                        (not al_truthy(xaire_special_val_p(Dv)))) of
                                                        true -> xaire_list_len_deref(Dv, DeadGens, 0);
                                                        false -> case (Dv =:= nil orelse Dv =:= []) of
                                                            true -> {values, true, 0};
                                                            false -> {values, true, nil}
                                                        end
                                                    end
                                                end
                                            end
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

%% Marks an unbound SSA slot without confusing it with a bound AIR nil value.
xaire_missing_operand() ->
    nil.

%% Looks up an SSA variable by name in the register-file vector via its slot-map at index 1.
% -spec xaire_env_get_by_name(xaae_env_map(), string()) -> any().
xaire_env_get_by_name(Env, Nm) ->
    case (is_tuple(Env) andalso element(1, Env) =:= al_vec) of
        true ->
            Sl = al_map_get_or(al_at(Env, 1), Nm, -1),
            case (Sl >= 2) of
                true -> al_at(Env, Sl);
                false -> fun xaire_missing_operand/0
            end;
        false -> al_map_get_or(Env, Nm, fun xaire_missing_operand/0)
    end.

%% Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts.
% -spec xaire_check_fact(any(), any(), xaae_env_map(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_check_fact(V, Fact, Env, DeadGens, Mem, Ctx) ->
    {values, Ok0, Dv} = xaire_deref(V, DeadGens),
    case (Ok0 =:= nil orelse Ok0 =:= []) of
        true -> {values, nil, Dv};
        false -> case is_list(Fact) of
            true -> case (Fact =:= "fix") of
                true -> case al_truthy(xaire_fixnum_p(Dv)) of
                    true -> {values, true, nil};
                    false -> {values, nil, ['fact-fail', (Ctx ++ ": expected fix, got " ++ xaire_format_val(V))]}
                end;
                false -> case (Fact =:= "nonzero") of
                    true -> Nv = xaire_unwrap_strict_int(Dv),
                    Fv = xaire_unwrap_f64(Dv),
                    case is_number(Nv) of
                        true -> case (not (Nv == 0)) of
                            true -> {values, true, nil};
                            false -> {values, nil, ['fact-fail', (Ctx ++ ": expected nonzero, got 0")]}
                        end;
                        false -> case is_float(Fv) of
                            true -> case (not (Fv == 0.0)) of
                                true -> {values, true, nil};
                                false -> {values, nil, ['fact-fail', (Ctx ++ ": expected nonzero f64, got 0.0")]}
                            end;
                            false -> {values, nil, ['fact-fail', (Ctx ++ ": nonzero on non-numeric " ++ xaire_format_val(V))]}
                        end
                    end;
                    false -> {values, true, nil}
                end
            end;
            false -> case (is_list(Fact) andalso Fact =/= []) of
                true -> Hd = al_car(Fact),
                case (Hd =:= "kind") of
                    true -> K = al_nth(1, Fact),
                    {values, Ok, Res} = xaire_val_is_kind_p(Dv, K, DeadGens, Mem),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, Res};
                        false -> case al_truthy(Res) of
                            true -> {values, true, nil};
                            false -> {values, nil, ['fact-fail', (Ctx ++ ": expected (kind " ++ (K ++ ("), got " ++ xaire_format_val(V))))]}
                        end
                    end;
                    false -> case (Hd =:= "tag") of
                        true -> Tg = al_nth(1, Fact),
                        {values, Ok_1, Actual} = xaire_val_tag(Dv, DeadGens, Mem),
                        case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                            true -> {values, nil, Actual};
                            false -> case (Actual == Tg) of
                                true -> {values, true, nil};
                                false -> {values, nil, ['fact-fail', (Ctx ++ ": expected (tag " ++ (al_str(Tg) ++ ("), got tag " ++ al_str(Actual))))]}
                            end
                        end;
                        false -> case (Hd =:= "range") of
                            true -> Lo = al_nth(1, Fact),
                            Hi = al_nth(2, Fact),
                            Nv_1 = xaire_unwrap_strict_int(Dv),
                            case (is_number(Nv_1) andalso (Nv_1 >= Lo) andalso (Nv_1 =< Hi)) of
                                true -> {values, true, nil};
                                false ->
                                    {values, nil, [
    'fact-fail',
    (Ctx ++ ": expected (range " ++ (al_str(Lo) ++ (" " ++ (al_str(Hi) ++ ("), got " ++ xaire_format_val(V))))))
]}
                            end;
                            false -> case (Hd =:= "len-of") of
                                true -> Tname = al_nth(1, Fact),
                                Nv_2 = xaire_unwrap_strict_int(Dv),
                                Tv = xaire_env_get_by_name(Env, Tname),
                                case (Tv =:= fun xaire_missing_operand/0) of
                                    true -> {values, nil, ['fact-fail', (Ctx ++ ": len-of target not in scope: " ++ Tname)]};
                                    false ->
                                        {values, Ok_2, Tlen} = xaire_val_len(Tv, DeadGens, Mem),
                                        case (Ok_2 =:= nil orelse Ok_2 =:= []) of
                                            true -> {values, nil, Tlen};
                                            false -> case (is_number(Nv_2) andalso is_number(Tlen) andalso (Nv_2 == Tlen)) of
                                                true -> {values, true, nil};
                                                false -> {values, nil, [
    'fact-fail',
    (Ctx ++ ": expected (len-of " ++ (Tname ++ (")=" ++ (al_str(Tlen) ++ (", got " ++ xaire_format_val(V))))))
]}
                                            end
                                        end
                                end;
                                false -> case (Hd =:= "len-is") of
                                    true -> K_1 = al_nth(1, Fact),
                                    {values, Ok_3, L} = xaire_val_len(V, DeadGens, Mem),
                                    case (Ok_3 =:= nil orelse Ok_3 =:= []) of
                                        true -> {values, nil, L};
                                        false -> case (is_number(L) andalso (L == K_1)) of
                                            true -> {values, true, nil};
                                            false -> {values, nil, ['fact-fail', (Ctx ++ ": expected (len-is " ++ (al_str(K_1) ++ ("), got " ++ al_str(L))))]}
                                        end
                                    end;
                                    false -> case (Hd =:= "len-class") of
                                        true -> {values, true, nil};
                                        false -> case (Hd =:= "len-lin") of
                                            true -> xaire_check_len_lin(V, Fact, Env, DeadGens, Mem, Ctx);
                                            false -> case (Hd =:= "shape") of
                                                true -> xaire_check_shape(Dv, al_str(al_nth(1, Fact)), Ctx);
                                                false -> {values, true, nil}
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end;
                false -> {values, true, nil}
            end
        end
    end.

%% Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`.
% -spec xaire_len_lin_rhs(any(), any(), xaae_env_map(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_len_lin_rhs(Ts, Acc, Env, DeadGens, Mem, Ctx) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> {values, true, Acc};
        false ->
            Pn = al_str(al_nth(1, al_car(Ts))),
            Pv = xaire_env_get_by_name(Env, Pn),
            case (Pv =:= fun xaire_missing_operand/0) of
                true -> {values, nil, ['fact-fail', (Ctx ++ ": len-lin peer not in scope: " ++ Pn)]};
                false ->
                    {values, Ok, L} = xaire_val_len(Pv, DeadGens, Mem),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, L};
                        false -> case (not is_number(L)) of
                            true -> {values, nil, ['fact-fail', (Ctx ++ ": len-lin peer " ++ (Pn ++ " has no length"))]};
                            false -> xaire_len_lin_rhs(al_cdr(Ts), (Acc + (al_nth(0, al_car(Ts)) * L)), Env, DeadGens, Mem, Ctx)
                        end
                    end
            end
    end.

%% Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic.
% -spec xaire_check_len_lin(any(), any(), xaae_env_map(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_check_len_lin(V, Fact, Env, DeadGens, Mem, Ctx) ->
    {values, Ok, L} = xaire_val_len(V, DeadGens, Mem),
    case (Ok =:= nil orelse Ok =:= []) of
        true -> {values, nil, L};
        false ->
            {values, Okr, Rhs} = xaire_len_lin_rhs(al_cdr(al_cdr(Fact)), al_nth(1, Fact), Env, DeadGens, Mem, Ctx),
            case (Okr =:= nil orelse Okr =:= []) of
                true -> {values, nil, Rhs};
                false -> case (is_number(L) andalso (L == Rhs)) of
                    true -> {values, true, nil};
                    false -> {values, nil, ['fact-fail', (Ctx ++ ": expected len-lin length " ++ (al_str(Rhs) ++ (", got " ++ al_str(L))))]}
                end
            end
    end.

%% Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`.
% -spec xaire_check_shape(any(), string(), string()) -> any().
xaire_check_shape(Dv, Nm, Ctx) ->
    Ok = case al_truthy(xaire_tag_head_p(Dv, 'xaire-struct')) of
        true -> (al_str(al_nth(1, Dv)) =:= Nm);
        false -> case ((is_tuple(Dv) andalso element(1, Dv) =:= al_vec) andalso (al_len(Dv) > 0)) of
            true -> S0 = al_str(al_at(Dv, 0)),
            ((S0 =:= Nm) orelse (S0 =:= ("__struct_" ++ Nm)));
            false -> nil
        end
    end,
    case al_truthy(Ok) of
        true -> {values, true, nil};
        false -> {values, nil, ['fact-fail', (Ctx ++ ": expected (shape " ++ (Nm ++ ("), got " ++ xaire_format_val(Dv))))]}
    end.

%% Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap.
% -spec xaire_check_facts_list(any(), xaae_any_list(), xaae_env_map(), xaae_gen_set(), xaae_mem_map(), string()) -> any().
xaire_check_facts_list(V, Facts, Env, DeadGens, Mem, Ctx) ->
    case (Facts =:= nil orelse Facts =:= []) of
        true -> {values, true, nil};
        false ->
            {values, Ok, Err} = xaire_check_fact(V, al_car(Facts), Env, DeadGens, Mem, Ctx),
            case (Ok =:= nil orelse Ok =:= []) of
                true -> {values, nil, Err};
                false -> xaire_check_facts_list(V, al_cdr(Facts), Env, DeadGens, Mem, Ctx)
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

