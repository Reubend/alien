% [Alien pure view (erlang) | 116 fns, 0 structs | 13 effectful]
% effects: sys-exec=4
-module(alien_mod).
-export([xav_fail3/1, xav_write_stdout/1, xav_write_stderr/1, xav_err/1, xav_rev_append/2, xav_append_fast/2, xav_list_all_p/2, xav_list_any_p/2, xav_list_fold/3, xav_list_len_loop/2, xav_list_len/1, xav_ms_since/1, xav_is_ws/1, xav_trim_left/3, xav_trim_right/3, xav_trim/1, xav_rstrip_nl_loop/2, xav_rstrip_nl/1, xav_trunc/2, xav_str_starts_with_p/2, xav_str_ends_with_p/2, xav_str_contains_p/2, xav_all_digits_p/3, xav_is_hex_char_p/1, xav_all_hex_loop/3, xav_all_hex_p/1, xav_hex_val/1, xav_parse_hex_loop/4, xav_parse_hex/1, xav_path_join/2, xav_file_exists_p/1, xav_executable_p/1, xav_resolve_tool/1, xav_mktemp_dir/0, xav_rm_rf/1, xav_run_cmd/2, xav_split_lines_loop/4, xav_split_lines/1, xav_map_union/2, xav_set_eq_p/2, xav_rs_get/2, xav_rs_put/3, xav_rs_del/2, xav_rslots_merge_val/2, xav_rslots_merge_left/3, xav_rslots_merge_right/4, xav_rslots_eq_p/2, xav_rslots_merge/2, xav_rs_word_bad_p/5, xav_rs_word_drop_fx/3, xav_nfx_p/2, xav_nfx_set/2, xav_nfx_clr/2, xav_nfx_put/3, xav_reg_name/1, xav_lbl_key/1, xav_valid_cc_p/1, xav_trap_label_p/1, xav_rt_variadic_name_p/1, xav_build_set_loop/2, xav_build_mask_map_loop/3, xav_rt_i64_unbox_p/1, xav_rt_strict_noalloc_set/0, xav_amir_nhr_hdr_meta/1, xav_rt_rax_only_set/0, xav_rt_cca_preserve_set/0, xav_rt_xmm_preserve_set/0, xav_rt_xmm_partial_map/0, xav_make_rt_tables/0, xav_rt_tbl/3, xav_rt_in_nhr_p/2, xav_rt_in_raw_mv_p/2, xav_rt_in_ipra_p/2, xav_bit/1, xav_norm_callee_fn/1, xav_mv_user_call_p/1, xav_call_clobber_masks/3, xav_reg_ok_p/1, xav_i32_ok_p/1, xav_i64_ok_p/1, xav_check_fpx_inst/5, xav_lbl_operand_ok_p/1, xav_check_inst_bounds/5, xav_is_tg_sublabel_p/1, xav_is_term_inst_p/1, xav_index_fn_loop/11, xav_index_fn/1, xav_jtbl_label_at/4, xav_collect_jtbl_succs_loop/5, xav_jtbl_succs/3, xav_block_succs/7, xav_x64_lower_edges/0, xav_x64_lower_edge_non_edges/0, xav_x64_lower_edge_data_syms/0, xav_x64_lower_edges_err/1, xav_x64_lower_edge_names/2]).
-export_type([xai_str_list/0, xai_int_list/0, xai_str_set/0, xai_int_set/0, xai_str_int_map/0, xai_blk_meta_map/0, xai_int_int_map/0, xai_int_list_map/0, xai_jtbl_map/0, xai_fp_map/0, xai_dom_map/0, xai_str_str_map/0, xai_str_pair/0, xai_str_pair_list/0, xai_int_pair/0, xai_int_pair_list/0, xai_rslots_map/0, xai_rslots_ov/0, xai_blk_vec/0, xai_inst_map/0, xai_inst_vec/0, xai_amir_st/0, xai_state_map/0, xai_cfg_map/0, xai_sym_cache/0, xai_p1_state/0, xai_p1_state_map/0, xai_rpo_frame/0, xai_edge/0, xai_edge_list/0, xai_pred/1, xai_neg_checker/0, xai_neg_case_list/0]).

%% Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification.
-type xai_str_list() :: list(string()).

-type xai_int_list() :: list(integer()).

-type xai_str_set() :: #{string() => boolean()}.

-type xai_int_set() :: #{integer() => boolean()}.

-type xai_str_int_map() :: #{string() => integer()}.

-type xai_blk_meta_map() :: #{string() => {boolean(), boolean()}}.

-type xai_int_int_map() :: #{integer() => integer()}.

-type xai_int_list_map() :: #{integer() => xai_int_list()}.

-type xai_jtbl_map() :: #{string() => xai_int_list()}.

-type xai_fp_map() :: #{integer() => any()}.

-type xai_dom_map() :: #{integer() => xai_int_set()}.

-type xai_str_str_map() :: #{string() => string()}.

-type xai_str_pair() :: {string(), string()}.

-type xai_str_pair_list() :: list(xai_str_pair()).

-type xai_int_pair() :: {integer(), integer()}.

-type xai_int_pair_list() :: list(xai_int_pair()).

-type xai_rslots_map() :: any().

-type xai_rslots_ov() :: #{integer() => any()}.

-type xai_blk_vec() :: list(xai_int_pair()).

-type xai_inst_map() :: #{integer() => list()}.

-type xai_inst_vec() :: list(any()).

-type xai_amir_st() :: list(any()).

-type xai_state_map() :: #{integer() => xai_amir_st()}.

-type xai_cfg_map() :: #{string() => any()}.

-type xai_sym_cache() :: #{string() => atom()}.

-type xai_p1_state() :: list(xai_str_set()).

-type xai_p1_state_map() :: #{integer() => xai_p1_state()}.

-type xai_rpo_frame() :: {integer(), xai_int_list()}.

-type xai_edge() :: {integer(), xai_amir_st()}.

-type xai_edge_list() :: list(xai_edge()).

-type xai_pred(A) :: fun((A) -> boolean()).

-type xai_neg_checker() :: fun((any()) -> {boolean(), string()}).

-type xai_neg_case_list() :: list({string(), any()}).

%% Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths).
% @macro
xav_i1(X) ->
    [car, [cdr, X]].

%% Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads.
% @macro
xav_i2(X) ->
    [car, [cdr, [cdr, X]]].

%% Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads.
% @macro
xav_i3(X) ->
    [car, [cdr, [cdr, [cdr, X]]]].

%% Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads.
% @macro
xav_i4(X) ->
    [car, [cdr, [cdr, [cdr, [cdr, X]]]]].

%% Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads.
% @macro
xav_i5(X) ->
    [car, [cdr, [cdr, [cdr, [cdr, [cdr, X]]]]]].

%% Inline single-bit register mask (1 << r) for hot MIR dataflow loops.
% @macro
xav_bitm(R) ->
    [fxshl, 1, R].

%% Inline bit-test predicate on an abstract-state flags word.
% @macro
xav_flag_pm(Flags, Bit) ->
    ['not', ['fx=', [fxand, Flags, Bit], 0]].

%% Hygienic multi-value error-chain binder.
%% Each step is:
%%   ((ok-var ... err-var) expr [custom-err-expr])
%%   (let ((var expr) ...))
%%   (guard pred-expr err-expr)
% @macro
xav_bind_ok(FailFn, Steps, Body) ->
    case (Steps =:= nil orelse Steps =:= []) of
        true ->
            case (Body =:= nil orelse Body =:= []) of
                true -> nil;
                false ->
                    case al_null(al_cdr(Body)) of
                        true -> al_car(Body);
                        false -> ([progn] ++ Body)
                    end
            end;
        false ->
            St = al_car(Steps),
            case (al_car(St) =:= 'let') of
                true -> ['let*', al_car(al_cdr(St)), (['xav-bind-ok'] ++ [FailFn] ++ [al_cdr(Steps)] ++ Body)];
                false ->
                    case (al_car(St) =:= guard) of
                        true -> ['if', ['not', al_car(al_cdr(St))], [FailFn, al_nth(2, St)], (['xav-bind-ok'] ++ [FailFn] ++ [al_cdr(Steps)] ++ Body)];
                        false ->
                            Vars = al_car(St),
                            Expr = al_car(al_cdr(St)),
                            Okv = al_car(Vars),
                            ErrExpr = case al_pairp(al_cdr(al_cdr(St))) of
                                true -> al_nth(2, St);
                                false -> al_car(lists:reverse(Vars))
                            end,
                            [bind, Vars, Expr, ['if', [null, Okv], [FailFn, ErrExpr], (['xav-bind-ok'] ++ [FailFn] ++ [al_cdr(Steps)] ++ Body)]]
                    end
            end
    end.

%% Prepend multiple (list ...) instruction specs onto acc in order.
% @macro
xav_push_insts(Acc, Specs) ->
    case (Specs =:= nil orelse Specs =:= []) of
        true -> Acc;
        false -> [cons, ([list] ++ al_car(Specs)), (['xav-push-insts'] ++ [Acc] ++ al_cdr(Specs))]
    end.

%% Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue).
% @macro
xav_neg_case(Name, Noalloc, Insts) ->
    [cons, Name, [list, [list, [quote, 'xa-ir-dump'], Noalloc, nil, ([list] ++ Insts)]]].

%% Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue.
% @macro
xav_neg_framed(Name, Noalloc, FnName, Nslots, Body) ->
    (['xav-neg-case'] ++ [Name] ++ [Noalloc] ++ [[list, 0, FnName]] ++ [[list, 18, 5]] ++ [[list, 1, 5, 4]] ++ [[list, 20, Nslots]] ++ [[list, 18, 3]] ++ [[list, 18, 14]] ++ [[list, 18, 15]] ++ Body ++ [[list, 2, 15, 5, -32]] ++ [[list, 2, 14, 5, -24]] ++ [[list, 2, 3, 5, -16]] ++ [[list, 1, 4, 5]] ++ [[list, 19, 5]] ++ [[list, 21]]).

%% Return a 3-value failure tuple for xav-bind-ok error-chaining.
% -spec xav_fail3(string()) -> {boolean(), any(), string()}.
xav_fail3(Msg) ->
    {values, nil, nil, Msg}.

%% Write text to stdout without duplicating a trailing newline.
% !caps: !io
% -spec xav_write_stdout(string()) -> any().
xav_write_stdout(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, al_wrap((N - 1))) =:= 10) of
            true -> print(al_sub(S, 0, al_wrap((N - 1))));
            false -> print(S)
        end
    end.

%% Write text to stderr (falling back to stdout when /dev/stderr is absent).
% !caps: (!io !fs-ro)
% -spec xav_write_stderr(string()) -> any().
xav_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (not al_null(sys_stat("/dev/stderr"))) of
            true -> case (al_at(S, -1) =:= 10) of
                true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
                false -> print_err(S)
            end;
            false -> xav_write_stdout(S)
        end
    end.

%% Print a formatted CLI error to stderr and return failure exit code 1.
% !caps: (!io !fs-ro)
% -spec xav_err(string()) -> integer().
xav_err(Msg) ->
    xav_write_stderr(("alien-ir-verify: error: " ++ Msg ++ "\n")),
    1.

%% Tail-recursively prepend reversed list elements onto a tail without stack growth.
% -spec xav_rev_append(list(A), list(A)) -> list(A).
xav_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xav_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams.
% -spec xav_append_fast(list(A), list(A)) -> list(A).
xav_append_fast(Xs, Ys) ->
    xav_rev_append(lists:reverse(Xs), Ys).

%% Return true if every element of a list satisfies an effect-polymorphic predicate.
% !caps: !e
% -spec xav_list_all_p(fun((A) -> boolean()), list(A)) -> boolean().
xav_list_all_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xav_list_all_p(Pred, al_cdr(Xs));
            false -> nil
        end
    end.

%% Return true if any element of a list satisfies an effect-polymorphic predicate.
% !caps: !e
% -spec xav_list_any_p(fun((A) -> boolean()), list(A)) -> boolean().
xav_list_any_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xav_list_any_p(Pred, al_cdr(Xs))
        end
    end.

%% Left-fold a list using an effect-polymorphic accumulator step function.
% !caps: !e
% -spec xav_list_fold(fun((B, A) -> B), B, list(A)) -> B.
xav_list_fold(F, Acc, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xav_list_fold(F, F(Acc, al_car(Xs)), al_cdr(Xs))
    end.

%% Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled).
% -spec xav_list_len_loop(any(), integer()) -> integer().
xav_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> -1;
            false -> T1 = al_cdr(Xs),
            case (T1 =:= nil orelse T1 =:= []) of
                true -> al_wrap((Acc + 1));
                false -> case (not (is_list(T1) andalso T1 =/= [])) of
                    true -> -1;
                    false -> T2 = al_cdr(T1),
                    case (T2 =:= nil orelse T2 =:= []) of
                        true -> al_wrap((Acc + 2));
                        false -> case (not (is_list(T2) andalso T2 =/= [])) of
                            true -> -1;
                            false -> T3 = al_cdr(T2),
                            case (T3 =:= nil orelse T3 =:= []) of
                                true -> al_wrap((Acc + 3));
                                false -> case (not (is_list(T3) andalso T3 =/= [])) of
                                    true -> -1;
                                    false -> xav_list_len_loop(al_cdr(T3), al_wrap((Acc + 4)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return proper list length or -1 for dotted lists during strict instruction arity checks.
%% Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
% -spec xav_list_len(any()) -> integer().
xav_list_len(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> 0;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> -1;
            false -> T1 = al_cdr(Xs),
            case (T1 =:= nil orelse T1 =:= []) of
                true -> 1;
                false -> case (not (is_list(T1) andalso T1 =/= [])) of
                    true -> -1;
                    false -> T2 = al_cdr(T1),
                    case (T2 =:= nil orelse T2 =:= []) of
                        true -> 2;
                        false -> case (not (is_list(T2) andalso T2 =/= [])) of
                            true -> -1;
                            false -> T3 = al_cdr(T2),
                            case (T3 =:= nil orelse T3 =:= []) of
                                true -> 3;
                                false -> case (not (is_list(T3) andalso T3 =/= [])) of
                                    true -> -1;
                                    false -> T4 = al_cdr(T3),
                                    case (T4 =:= nil orelse T4 =:= []) of
                                        true -> 4;
                                        false -> case (not (is_list(T4) andalso T4 =/= [])) of
                                            true -> -1;
                                            false -> T5 = al_cdr(T4),
                                            case (T5 =:= nil orelse T5 =:= []) of
                                                true -> 5;
                                                false -> case (not (is_list(T5) andalso T5 =/= [])) of
                                                    true -> -1;
                                                    false -> T6 = al_cdr(T5),
                                                    case (T6 =:= nil orelse T6 =:= []) of
                                                        true -> 6;
                                                        false -> case (not (is_list(T6) andalso T6 =/= [])) of
                                                            true -> -1;
                                                            false -> xav_list_len_loop(T6, 6)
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

%% Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
% !caps: !io
% -spec xav_ms_since(any()) -> integer().
xav_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Return true if a byte is ASCII space, tab, LF, or CR.
% -spec xav_is_ws(integer()) -> boolean().
xav_is_ws(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Scan forward past leading ASCII whitespace and return the first non-whitespace index.
% -spec xav_trim_left(string(), integer(), integer()) -> integer().
xav_trim_left(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(xav_is_ws(al_at(S, I))) of
            true -> xav_trim_left(S, al_wrap((I + 1)), N);
            false -> I
        end
    end.

%% Scan backward past trailing ASCII whitespace and return the trimmed end index.
% -spec xav_trim_right(string(), integer(), integer()) -> integer().
xav_trim_right(S, End, Lo) ->
    case (End =< Lo) of
        true -> Lo;
        false -> case al_truthy(xav_is_ws(al_at(S, al_wrap((End - 1))))) of
            true -> xav_trim_right(S, al_wrap((End - 1)), Lo);
            false -> End
        end
    end.

%% Strip leading and trailing ASCII whitespace from a string.
% -spec xav_trim(string()) -> string().
xav_trim(S) ->
    N = al_len(S),
    Lo = xav_trim_left(S, 0, N),
    Hi = xav_trim_right(S, N, Lo),
    case (Lo >= Hi) of
        true -> "";
        false -> al_sub(S, Lo, Hi)
    end.

%% Tail-recursively trim trailing CR/LF bytes from command output.
% -spec xav_rstrip_nl_loop(string(), integer()) -> string().
xav_rstrip_nl_loop(S, End) ->
    case (End =< 0) of
        true -> "";
        false ->
            Cc = al_at(S, al_wrap((End - 1))),
            case ((Cc =:= 10) orelse (Cc =:= 13)) of
                true -> xav_rstrip_nl_loop(S, al_wrap((End - 1)));
                false -> al_sub(S, 0, End)
            end
    end.

%% Strip trailing CR/LF characters from a string.
% -spec xav_rstrip_nl(string()) -> string().
xav_rstrip_nl(S) ->
    xav_rstrip_nl_loop(S, al_len(S)).

%% Cap diagnostic stdout/stderr snippets to a maximum byte length.
% -spec xav_trunc(string(), integer()) -> string().
xav_trunc(S, Maxn) ->
    case (al_len(S) =< Maxn) of
        true -> S;
        false -> al_sub(S, 0, Maxn)
    end.

%% Match a literal prefix without an interpreted per-byte loop.
% -spec xav_str_starts_with_p(string(), string()) -> boolean().
xav_str_starts_with_p(S, Pfx) ->
    string_eq_at(S, 0, Pfx).

%% Match a literal suffix, rejecting shorter strings before computing the offset.
% -spec xav_str_ends_with_p(string(), string()) -> boolean().
xav_str_ends_with_p(S, Sfx) ->
    Start = al_wrap((al_len(S) - al_len(Sfx))),
    case (Start >= 0) of true -> string_eq_at(S, Start, Sfx); false -> nil end.

%% Return true if haystack contains the literal substring.
% -spec xav_str_contains_p(string(), string()) -> boolean().
xav_str_contains_p(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% Verify that every byte in a string slice is an ASCII decimal digit (0-9).
% -spec xav_all_digits_p(string(), integer(), integer()) -> boolean().
xav_all_digits_p(S, I, End) ->
    case (I >= End) of
        true -> true;
        false ->
            Cc = al_at(S, I),
            case ((Cc >= 48) andalso (Cc =< 57)) of
                true -> xav_all_digits_p(S, al_wrap((I + 1)), End);
                false -> nil
            end
    end.

%% Return true if a byte is an ASCII hexadecimal digit.
% -spec xav_is_hex_char_p(integer()) -> boolean().
xav_is_hex_char_p(Cc) ->
    (((Cc >= 48) andalso (Cc =< 57)) orelse
        ((Cc >= 97) andalso (Cc =< 102)) orelse
        ((Cc >= 65) andalso (Cc =< 70))).

%% Tail-recursive hex-character check over a string range.
% -spec xav_all_hex_loop(string(), integer(), integer()) -> boolean().
xav_all_hex_loop(S, I, End) ->
    case (I >= End) of
        true -> true;
        false -> case al_truthy(xav_is_hex_char_p(al_at(S, I))) of
            true -> xav_all_hex_loop(S, al_wrap((I + 1)), End);
            false -> nil
        end
    end.

%% Return true if a non-empty string consists solely of hexadecimal digits.
% -spec xav_all_hex_p(string()) -> boolean().
xav_all_hex_p(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> xav_all_hex_loop(S, 0, N)
    end.

%% Decode a single ASCII hex digit byte to 0..15, or -1 if invalid.
% -spec xav_hex_val(integer()) -> integer().
xav_hex_val(Cc) ->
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

%% Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes.
% -spec xav_parse_hex_loop(string(), integer(), integer(), any()) -> any().
xav_parse_hex_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            D = xav_hex_val(al_at(S, I)),
            case (D < 0) of
                true -> nil;
                false -> xav_parse_hex_loop(S, al_wrap((I + 1)), N, ((Acc * 16) + D))
            end
    end.

%% Parse an optional-0x hexadecimal string (used for objdump addresses and immediates).
% -spec xav_parse_hex(string()) -> any().
xav_parse_hex(S) ->
    S1 = case al_truthy(xav_str_starts_with_p(S, "0x")) of
        true -> al_sub(S, 2, al_len(S));
        false -> S
    end,
    N = al_len(S1),
    case (N =:= 0) of
        true -> nil;
        false -> xav_parse_hex_loop(S1, 0, N, 0)
    end.

%% Join a directory path and filename with a single slash separator.
% -spec xav_path_join(string(), string()) -> string().
xav_path_join(Dir, Name) ->
    N = al_len(Dir),
    case (N =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, al_wrap((N - 1))) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO).
% !caps: (!fs-ro !try)
% -spec xav_file_exists_p(string()) -> boolean().
xav_file_exists_p(Path) ->
    Sr = al_try(fun() -> sys_stat(Path) end),
    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
        true -> al_at(Sr, 1);
        false -> nil
    end,
    ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 32768)).

%% Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors.
% !caps: (!fs-ro !try)
% -spec xav_executable_p(string()) -> boolean().
xav_executable_p(Path) ->
    Sr = al_try(fun() -> sys_stat(Path) end),
    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
        true -> al_at(Sr, 1);
        false -> nil
    end,
    ((not (St =:= nil orelse St =:= [])) andalso
        ((al_nth(2, St) band 61440) =:= 32768) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH.
% !caps: (!fs-ro !exec !try)
% -spec xav_resolve_tool(string()) -> string() | nil.
xav_resolve_tool(Name) ->
    case al_truthy(xav_executable_p(("/usr/bin/" ++ Name))) of
        true -> ("/usr/bin/" ++ Name);
        false -> case al_truthy(xav_executable_p(("/bin/" ++ Name))) of
            true -> ("/bin/" ++ Name);
            false -> case al_truthy(xav_executable_p(("/usr/local/bin/" ++ Name))) of
                true -> ("/usr/local/bin/" ++ Name);
                false -> ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac",
                Ex = sys_exec(["/bin/sh", "-c", ShCmd, "_", Name], ""),
                Found = case (al_nth(0, Ex) =:= 0) of
                    true -> xav_trim(al_nth(1, Ex));
                    false -> ""
                end,
                case ((al_len(Found) > 0) andalso al_truthy(xav_executable_p(Found))) of
                    true -> Found;
                    false -> nil
                end
            end
        end
    end.

%% Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts.
% !caps: !exec
% -spec xav_mktemp_dir() -> {boolean(), string()}.
xav_mktemp_dir() ->
    Ex = sys_exec(
        ["/bin/sh", "-c", "PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\""],
        ""
    ),
    Rc = al_nth(0, Ex),
    Td = xav_rstrip_nl(al_nth(1, Ex)),
    case ((Rc =:= 0) andalso (al_len(Td) > 0) andalso (al_at(Td, 0) =:= 47)) of
        true -> al_cons(true, Td);
        false -> al_cons(nil, "failed to create private temporary directory")
    end.

%% Recursively delete an absolute scratch directory after verification completes.
% !caps: !exec
% -spec xav_rm_rf(string() | nil) -> any().
xav_rm_rf(Td) ->
    case ((not (Td =:= nil orelse Td =:= [])) andalso (al_len(Td) > 0) andalso (al_at(Td, 0) =:= 47)) of
        true -> sys_exec(["/bin/rm", "-rf", "--", Td], "");
        false -> nil
    end.

%% Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics.
% !caps: !exec
% -spec xav_run_cmd(xai_str_list(), string()) -> {boolean(), string()}.
xav_run_cmd(Argv, Label) ->
    Res = sys_exec(Argv, ""),
    Rc = al_nth(0, Res),
    Out = al_nth(1, Res),
    Err = al_nth(2, Res),
    case ((Rc < 0) orelse (Rc >= 128)) of
        true -> {values, nil, (Label ++ " SIGNAL CRASH rc=" ++ al_str(Rc) ++ " out=" ++ xav_trunc(Out, 180) ++ " err=" ++ xav_trunc(Err, 180))};
        false -> case (not (Rc =:= 0)) of
            true -> {values, nil, (Label ++ " failed rc=" ++ al_str(Rc) ++ " out=" ++ xav_trunc(Out, 180) ++ " err=" ++ xav_trunc(Err, 180))};
            false -> {values, true, Out}
        end
    end.

%% Tail-recursively split a buffer on LF bytes using bytes-find-byte.
% -spec xav_split_lines_loop(string(), integer(), integer(), xai_str_list()) -> xai_str_list().
xav_split_lines_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Nl = bytes_find_byte(S, I, 10),
            case (Nl < 0) of
                true -> lists:reverse(al_cons(al_sub(S, I, N), Acc));
                false -> xav_split_lines_loop(S, al_wrap((Nl + 1)), N, al_cons(al_sub(S, I, Nl), Acc))
            end
    end.

%% Split subprocess output into a list of newline-delimited lines.
% -spec xav_split_lines(string()) -> xai_str_list().
xav_split_lines(S) ->
    xav_split_lines_loop(S, 0, al_len(S), nil).

%% Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
%% union does not depend on the visiting order, so no sorted key list is built).
% local
% -spec xav_map_union_into(xai_str_set(), xai_str_set()) -> xai_str_set().
xav_map_union_into(Src, Dst) ->
    al_map_fold(fun(Acc, K, V) -> case maps:is_key(K, Acc) of
        true -> Acc;
        false -> al_put(Acc, K, V)
    end end, Dst, Src).

%% Union the P1 sets, retaining either input unchanged when they already agree.
% -spec xav_map_union(xai_str_set(), xai_str_set()) -> xai_str_set().
xav_map_union(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (al_len(A) =:= 0) of
            true -> B;
            false -> case (al_len(B) =:= 0) of
                true -> A;
                false -> case (al_len(A) < al_len(B)) of
                    true -> xav_map_union_into(A, B);
                    false -> xav_map_union_into(B, A)
                end
            end
        end
    end.

%% Compare boolean sets without materializing and sorting their keys.
% -spec xav_set_eq_p(#{K => boolean()}, #{K => boolean()}) -> boolean().
xav_set_eq_p(A, B) ->
    (A =:= B).

%% Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
%% `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
%% `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
%% marks an R2-03 address spill right below `'clob`.
% local
% -spec xav_rs_enc(any()) -> integer().
xav_rs_enc(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> 0;
        false -> case (V =:= fx) of
            true -> 1;
            false -> case (V =:= nfx) of
                true -> 2;
                false -> case (V =:= 'nfx-nil') of
                    true -> 3;
                    false -> case (V =:= uninit) of
                        true -> 4;
                        false -> case (V =:= true) of
                            true -> 5;
                            false -> case (V =:= clob) of
                                true -> 6;
                                false -> case (V =:= adr) of
                                    true -> 7;
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag.
% local
% -spec xav_rs_dec(integer()) -> any().
xav_rs_dec(C) ->
    case C of
        0 -> nil;
        1 -> fx;
        2 -> nfx;
        3 -> 'nfx-nil';
        4 -> uninit;
        6 -> clob;
        7 -> adr;
        _ -> true
    end.

%% Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`).
% local
% -spec xav_rs_set_lane(integer(), integer(), integer()) -> integer().
xav_rs_set_lane(W, Slot, C) ->
    Sh = al_wrap((Slot * 3)),
    ((W band (al_wrap((7 bsl (Sh band 63))) bxor -1)) bor al_wrap((C bsl (Sh band 63)))).

%% Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`).
% -spec xav_rs_get(xai_rslots_map(), integer()) -> any().
xav_rs_get(Rs, Off) ->
    case (Rs =:= 0) of
        true -> nil;
        false -> case (((Off band 7) =:= 0) andalso (Off =< -16)) of
            true -> Slot = (al_wrap((-16 - Off)) bsr 3),
            case (Slot < 19) of
                true -> W0 = case is_number(Rs) of
                    true -> Rs;
                    false -> al_car(Rs)
                end,
                C = ((W0 bsr (al_wrap((Slot * 3)) band 63)) band 7),
                case (not (C =:= 0)) of
                    true -> xav_rs_dec(C);
                    false -> case is_number(Rs) of
                        true -> nil;
                        false -> Ov = al_cdr(al_cdr(Rs)),
                        case (al_len(Ov) =:= 0) of
                            true -> nil;
                            false -> maps:get(Off, Ov, nil)
                        end
                    end
                end;
                false -> case is_number(Rs) of
                    true -> nil;
                    false -> case (Slot < 38) of
                        true -> C_1 = ((al_car(al_cdr(Rs)) bsr (al_wrap((al_wrap((Slot - 19)) * 3)) band 63)) band 7),
                        case (not (C_1 =:= 0)) of
                            true -> xav_rs_dec(C_1);
                            false ->
                                Ov_1 = al_cdr(al_cdr(Rs)),
                                case (al_len(Ov_1) =:= 0) of
                                    true -> nil;
                                    false -> maps:get(Off, Ov_1, nil)
                                end
                        end;
                        false -> Ov_2 = al_cdr(al_cdr(Rs)),
                        case (al_len(Ov_2) =:= 0) of
                            true -> nil;
                            false -> maps:get(Off, Ov_2, nil)
                        end
                    end
                end
            end;
            false -> case is_number(Rs) of
                true -> nil;
                false -> Ov_3 = al_cdr(al_cdr(Rs)),
                case (al_len(Ov_3) =:= 0) of
                    true -> nil;
                    false -> maps:get(Off, Ov_3, nil)
                end
            end
        end
    end.

%% Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
%% keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
%% and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
% -spec xav_rs_put(xai_rslots_map(), integer(), any()) -> xai_rslots_map().
xav_rs_put(Rs, Off, Val) ->
    C = xav_rs_enc(Val),
    case ((C >= 0) andalso ((Off band 7) =:= 0) andalso (Off =< -16) andalso (Off >= -160)) of
        true -> Slot = (al_wrap((-16 - Off)) bsr 3),
        W0 = case is_number(Rs) of
            true -> Rs;
            false -> al_car(Rs)
        end,
        Nw0 = xav_rs_set_lane(W0, Slot, C),
        case is_number(Rs) of
            true -> case (Nw0 =:= W0) of
                true -> Rs;
                false -> Nw0
            end;
            false -> W1 = al_car(al_cdr(Rs)),
            Ov = al_cdr(al_cdr(Rs)),
            Nov = case ((al_len(Ov) > 0) andalso maps:is_key(Off, Ov)) of
                true -> maps:remove(Off, Ov);
                false -> Ov
            end,
            case ((Nw0 =:= W0) andalso (Nov =:= Ov)) of
                true -> Rs;
                false -> case ((W1 =:= 0) andalso (al_len(Nov) =:= 0)) of
                    true -> Nw0;
                    false -> [Nw0 | al_cons(W1, Nov)]
                end
            end
        end;
        false -> case ((C >= 0) andalso ((Off band 7) =:= 0) andalso (Off =< -168) andalso (Off >= -312)) of
            true -> Slot_1 = al_wrap(((al_wrap((-16 - Off)) bsr 3) - 19)),
            W0_1 = case is_number(Rs) of
                true -> Rs;
                false -> al_car(Rs)
            end,
            W1_1 = case is_number(Rs) of
                true -> 0;
                false -> al_car(al_cdr(Rs))
            end,
            Ov_1 = case is_number(Rs) of
                true -> #{};
                false -> al_cdr(al_cdr(Rs))
            end,
            Nw1 = xav_rs_set_lane(W1_1, Slot_1, C),
            Nov_1 = case ((al_len(Ov_1) > 0) andalso maps:is_key(Off, Ov_1)) of
                true -> maps:remove(Off, Ov_1);
                false -> Ov_1
            end,
            case ((Nw1 =:= W1_1) andalso (Nov_1 =:= Ov_1)) of
                true -> Rs;
                false -> case ((Nw1 =:= 0) andalso (al_len(Nov_1) =:= 0)) of
                    true -> W0_1;
                    false -> [W0_1 | al_cons(Nw1, Nov_1)]
                end
            end;
            false -> W0a = case is_number(Rs) of
                true -> Rs;
                false -> al_car(Rs)
            end,
            W1a = case is_number(Rs) of
                true -> 0;
                false -> al_car(al_cdr(Rs))
            end,
            Ov_2 = case is_number(Rs) of
                true -> #{};
                false -> al_cdr(al_cdr(Rs))
            end,
            W0_2 = case (((Off band 7) =:= 0) andalso (Off =< -16) andalso (Off >= -160)) of
                true -> xav_rs_set_lane(W0a, (al_wrap((-16 - Off)) bsr 3), 0);
                false -> W0a
            end,
            W1_2 = case (((Off band 7) =:= 0) andalso (Off =< -168) andalso (Off >= -312)) of
                true -> xav_rs_set_lane(W1a, al_wrap(((al_wrap((-16 - Off)) bsr 3) - 19)), 0);
                false -> W1a
            end,
            Oldv = case (al_len(Ov_2) =:= 0) of
                true -> nil;
                false -> maps:get(Off, Ov_2, nil)
            end,
            case ((W0_2 =:= W0a) andalso (W1_2 =:= W1a) andalso (Oldv =:= Val)) of
                true -> Rs;
                false ->
                    Nov_2 = case (Val =:= nil orelse Val =:= []) of
                        true -> maps:remove(Off, Ov_2);
                        false -> al_put(Ov_2, Off, Val)
                    end,
                    case ((W1_2 =:= 0) andalso (al_len(Nov_2) =:= 0)) of
                        true -> W0_2;
                        false -> [W0_2 | al_cons(W1_2, Nov_2)]
                    end
            end
        end
    end.

%% Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`.
% -spec xav_rs_del(xai_rslots_map(), integer()) -> xai_rslots_map().
xav_rs_del(Rs, Off) ->
    case (Rs =:= 0) of
        true -> Rs;
        false -> xav_rs_put(Rs, Off, nil)
    end.

%% Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice.
% local
% -spec xav_rs_merge_code(integer(), integer()) -> integer().
xav_rs_merge_code(Ca, Cb) ->
    case ((Ca =:= 6) orelse (Cb =:= 6)) of
        true -> 6;
        false -> case ((Ca =:= 7) orelse (Cb =:= 7)) of
            true -> 7;
            false -> case ((Ca =:= 5) orelse (Cb =:= 5)) of
                true -> 5;
                false -> case ((Ca =:= 4) orelse (Cb =:= 4)) of
                    true -> 4;
                    false -> case ((Ca =:= 2) orelse (Cb =:= 2)) of
                        true -> 2;
                        false -> case ((Ca =:= 3) orelse (Cb =:= 3)) of
                            true -> 3;
                            false -> case ((Ca =:= 1) andalso (Cb =:= 1)) of
                                true -> 1;
                                false -> 0
                            end
                        end
                    end
                end
            end
        end
    end.

%% Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`).
% local
% -spec xav_rs_merge_word(integer(), integer(), integer(), integer()) -> integer().
xav_rs_merge_word(Wa, Wb, Diff, Sh) ->
    case ((Diff =:= 0) orelse (Sh >= 57)) of
        true -> Wa;
        false -> case ((Diff band 7) =:= 0) of
            true -> xav_rs_merge_word(Wa, Wb, (Diff bsr 3), al_wrap((Sh + 3)));
            false -> Ca = ((Wa bsr (Sh band 63)) band 7),
            Cb = ((Wb bsr (Sh band 63)) band 7),
            Cm = xav_rs_merge_code(Ca, Cb),
            Wa1 = case (Cm =:= Ca) of
                true -> Wa;
                false -> ((Wa band (al_wrap((7 bsl (Sh band 63))) bxor -1)) bor al_wrap((Cm bsl (Sh band 63))))
            end,
            xav_rs_merge_word(Wa1, Wb, (Diff bsr 3), al_wrap((Sh + 3)))
        end
    end.

%% Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
%% an allocation pointer survives only when both paths agree.
xav_rslots_merge_val(Va, Vb) ->
    case ((Va =:= clob) orelse (Vb =:= clob)) of
        true -> clob;
        false -> case ((Va =:= adr) orelse (Vb =:= adr)) of
            true -> adr;
            false -> case ((Va =:= true) orelse (Vb =:= true)) of
                true -> true;
                false -> case ((Va =:= alloc) andalso (Vb =:= alloc)) of
                    true -> alloc;
                    false -> case ((Va =:= alloc) orelse (Vb =:= alloc)) of
                        true -> true;
                        false -> case ((Va =:= uninit) orelse (Vb =:= uninit)) of
                            true -> uninit;
                            false -> case ((Va =:= nfx) orelse (Vb =:= nfx)) of
                                true -> nfx;
                                false -> case ((Va =:= 'nfx-nil') orelse (Vb =:= 'nfx-nil')) of
                                    true -> 'nfx-nil';
                                    false -> case ((Va =:= fx) andalso (Vb =:= fx)) of
                                        true -> fx;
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

%% Update only left-hand overflow slots whose taint changes in the join.
% -spec xav_rslots_merge_left(xai_int_list(), xai_rslots_ov(), xai_rslots_ov()) -> xai_rslots_ov().
xav_rslots_merge_left(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> A;
        false ->
            K = al_car(Ks),
            Old = maps:get(K, A, nil),
            V = xav_rslots_merge_val(Old, maps:get(K, B, nil)),
            xav_rslots_merge_left(
                al_cdr(Ks),
                case (V =:= Old) of
                    true -> A;
                    false -> case (V =:= nil orelse V =:= []) of
                        true -> maps:remove(K, A);
                        false -> al_put(A, K, V)
                    end
                end,
                B
            )
    end.

%% Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof.
% -spec xav_rslots_merge_right(xai_int_list(), xai_rslots_ov(), xai_rslots_ov(), xai_rslots_ov()) -> xai_rslots_ov().
xav_rslots_merge_right(Ks, OrigA, Acc, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = case maps:is_key(K, OrigA) of
                true -> nil;
                false -> xav_rslots_merge_val(nil, maps:get(K, B, nil))
            end,
            xav_rslots_merge_right(
                al_cdr(Ks),
                OrigA,
                case (V =:= nil orelse V =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, K, V)
                end,
                B
            )
    end.

%% Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal.
% local
% -spec xav_rslots_ov_eq_loop(xai_int_list(), xai_rslots_ov(), xai_rslots_ov()) -> boolean().
xav_rslots_ov_eq_loop(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(begin
            K = al_car(Ks),
            (maps:is_key(K, B) andalso (maps:get(K, A, nil) =:= maps:get(K, B, nil)))
        end) of
            true -> xav_rslots_ov_eq_loop(al_cdr(Ks), A, B);
            false -> nil
        end
    end.

%% Fast pointer-first equality for overflow HAMT rslots maps.
% local
% -spec xav_rslots_ov_eq_p(xai_rslots_ov(), xai_rslots_ov()) -> boolean().
xav_rslots_ov_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (not (al_len(A) =:= al_len(B))) of
            true -> nil;
            false -> case (al_len(A) =:= 0) of
                true -> true;
                false -> xav_rslots_ov_eq_loop(maps:keys(A), A, B)
            end
        end
    end.

%% Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged.
% local
% -spec xav_rslots_ov_merge(xai_rslots_ov(), xai_rslots_ov()) -> xai_rslots_ov().
xav_rslots_ov_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (al_len(A) =:= 0) of
            true -> xav_rslots_merge_right(maps:keys(B), A, A, B);
            false -> case (al_len(B) =:= 0) of
                true -> xav_rslots_merge_left(maps:keys(A), A, B);
                false -> xav_rslots_merge_right(maps:keys(B), A, xav_rslots_merge_left(maps:keys(A), A, B), B)
            end
        end
    end.

%% Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames).
% -spec xav_rslots_eq_p(xai_rslots_map(), xai_rslots_map()) -> boolean().
xav_rslots_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (is_number(A) orelse is_number(B)) of
            true -> nil;
            false -> case (al_car(A) =:= al_car(B)) of
                true ->
                    case (al_car(al_cdr(A)) =:= al_car(al_cdr(B))) of
                        true ->
                            xav_rslots_ov_eq_p(al_cdr(al_cdr(A)), al_cdr(al_cdr(B)));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical.
% local
% -spec xav_rslots_merge_ov_keys(xai_int_list(), xai_rslots_map(), xai_rslots_map(), xai_rslots_map()) -> xai_rslots_map().
xav_rslots_merge_ov_keys(Ks, A, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            V = xav_rslots_merge_val(xav_rs_get(A, K), xav_rs_get(B, K)),
            xav_rslots_merge_ov_keys(al_cdr(Ks), A, B, xav_rs_put(Acc, K, V))
    end.

%% True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots).
% local
% -spec xav_rs_ov_has_packed_p(xai_int_list()) -> boolean().
xav_rs_ov_has_packed_p(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            K = al_car(Ks),
            ((K =< -16) andalso (K >= -312) andalso ((K band 7) =:= 0))
        end) of
            true -> true;
            false -> xav_rs_ov_has_packed_p(al_cdr(Ks))
        end
    end.

%% Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths.
% -spec xav_rslots_merge(xai_rslots_map(), xai_rslots_map()) -> xai_rslots_map().
xav_rslots_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (is_number(A) andalso is_number(B)) of
            true -> xav_rs_merge_word(A, B, (A bxor B), 0);
            false -> W0a = case is_number(A) of
                true -> A;
                false -> al_car(A)
            end,
            W1a = case is_number(A) of
                true -> 0;
                false -> al_car(al_cdr(A))
            end,
            Ova = case is_number(A) of
                true -> #{};
                false -> al_cdr(al_cdr(A))
            end,
            W0b = case is_number(B) of
                true -> B;
                false -> al_car(B)
            end,
            W1b = case is_number(B) of
                true -> 0;
                false -> al_car(al_cdr(B))
            end,
            Ovb = case is_number(B) of
                true -> #{};
                false -> al_cdr(al_cdr(B))
            end,
            Nw0 = case (W0a =:= W0b) of
                true -> W0a;
                false -> xav_rs_merge_word(W0a, W0b, (W0a bxor W0b), 0)
            end,
            Nw1 = case (W1a =:= W1b) of
                true -> W1a;
                false -> xav_rs_merge_word(W1a, W1b, (W1a bxor W1b), 0)
            end,
            case ((Ova =:= Ovb) orelse ((al_len(Ova) =:= 0) andalso (al_len(Ovb) =:= 0))) of
                true -> case ((Nw1 =:= 0) andalso (al_len(Ova) =:= 0)) of
                    true -> Nw0;
                    false -> case ((not is_number(A)) andalso (Nw0 =:= W0a) andalso (Nw1 =:= W1a)) of
                        true -> A;
                        false -> [Nw0 | al_cons(Nw1, Ova)]
                    end
                end;
                false -> Ka = case (al_len(Ova) =:= 0) of
                    true -> nil;
                    false -> maps:keys(Ova)
                end,
                Kb = case (al_len(Ovb) =:= 0) of
                    true -> nil;
                    false -> maps:keys(Ovb)
                end,
                case (al_truthy(xav_rs_ov_has_packed_p(Ka)) orelse al_truthy(xav_rs_ov_has_packed_p(Kb))) of
                    true ->
                        Base = case (Nw1 =:= 0) of
                            true -> Nw0;
                            false -> [Nw0 | al_cons(Nw1, #{})]
                        end,
                        R1 = case (Ka =:= nil orelse Ka =:= []) of
                            true -> Base;
                            false -> xav_rslots_merge_ov_keys(Ka, A, B, Base)
                        end,
                        R2 = case (Kb =:= nil orelse Kb =:= []) of
                            true -> R1;
                            false -> xav_rslots_merge_ov_keys(Kb, A, B, R1)
                        end,
                        case al_truthy(xav_rslots_eq_p(A, R2)) of
                            true -> A;
                            false -> R2
                        end;
                    false ->
                        Nov0 = case (Ka =:= nil orelse Ka =:= []) of
                            true -> Ova;
                            false -> xav_rslots_merge_left(Ka, Ova, Ovb)
                        end,
                        Nov = case (Kb =:= nil orelse Kb =:= []) of
                            true -> Nov0;
                            false -> xav_rslots_merge_right(Kb, Ova, Nov0, Ovb)
                        end,
                        case ((Nw1 =:= 0) andalso (al_len(Nov) =:= 0)) of
                            true -> Nw0;
                            false -> case ((not is_number(A)) andalso (Nw0 =:= W0a) andalso (Nw1 =:= W1a) andalso (Nov =:= Ova)) of
                                true -> A;
                                false -> [Nw0 | al_cons(Nw1, Nov)]
                            end
                        end
                end
            end
        end
    end.

%% True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`.
% -spec xav_rs_word_bad_p(integer(), integer(), integer(), integer(), integer()) -> boolean().
xav_rs_word_bad_p(W, Slot, Rem, Lo, Hi) ->
    case ((W =:= 0) orelse (Rem =< 0) orelse (Slot >= Hi)) of
        true -> nil;
        false -> C = (W band 7),
        case ((C >= 5) orelse ((C =:= 4) andalso (Slot < Lo))) of
            true -> true;
            false -> xav_rs_word_bad_p((W bsr 3), al_wrap((Slot + 1)), al_wrap((Rem - 1)), Lo, Hi)
        end
    end.

%% Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`.
% -spec xav_rs_word_drop_fx(integer(), integer(), integer()) -> integer().
xav_rs_word_drop_fx(W, Cur, Sh) ->
    case ((Cur =:= 0) orelse (Sh >= 57)) of
        true -> W;
        false -> case ((Cur band 7) =:= 1) of
            true -> xav_rs_word_drop_fx(
                (W band (al_wrap((7 bsl (Sh band 63))) bxor -1)),
                (Cur bsr 3),
                al_wrap((Sh + 3))
            );
            false -> xav_rs_word_drop_fx(W, (Cur bsr 3), al_wrap((Sh + 3)))
        end
    end.

%% Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask.
% -spec xav_nfx_p(integer(), integer()) -> boolean().
xav_nfx_p(Nfx, R) ->
    (not ((Nfx band xav_bit(R)) =:= 0)).

%% Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
% -spec xav_nfx_set(integer(), integer()) -> integer().
xav_nfx_set(Nfx, R) ->
    (Nfx bor xav_bit(R)).

%% Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
% -spec xav_nfx_clr(integer(), integer()) -> integer().
xav_nfx_clr(Nfx, R) ->
    (Nfx band ((xav_bit(R) bxor 65535) band 65535)).

%% Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`.
% -spec xav_nfx_put(integer(), integer(), any()) -> integer().
xav_nfx_put(Nfx, R, Flag) ->
    case al_truthy(Flag) of
        true -> xav_nfx_set(Nfx, R);
        false -> xav_nfx_clr(Nfx, R)
    end.

%% Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics.
% -spec xav_reg_name(integer()) -> string().
xav_reg_name(R) ->
    case R of
        0 -> "rax";
        1 -> "rcx";
        2 -> "rdx";
        3 -> "rbx";
        4 -> "rsp";
        5 -> "rbp";
        6 -> "rsi";
        7 -> "rdi";
        8 -> "r8";
        9 -> "r9";
        10 -> "r10";
        11 -> "r11";
        12 -> "r12";
        13 -> "r13";
        14 -> "r14";
        15 -> "r15";
        _ -> ("r?" ++ al_str(R))
    end.

%% Normalize numeric or string IR labels into a unified map key.
xav_lbl_key(Lbl) ->
    case is_number(Lbl) of
        true -> (".L#" ++ al_str(Lbl));
        false -> Lbl
    end.

%% Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes.
% -spec xav_valid_cc_p(any()) -> boolean().
xav_valid_cc_p(Cc) ->
    case (not is_list(Cc)) of
        true -> nil;
        false ->
            ((Cc =:= "e") orelse
                (Cc =:= "ne") orelse
                (Cc =:= "l") orelse
                (Cc =:= "le") orelse
                (Cc =:= "g") orelse
                (Cc =:= "ge") orelse
                (Cc =:= "b") orelse
                (Cc =:= "be") orelse
                (Cc =:= "a") orelse
                (Cc =:= "ae") orelse
                (Cc =:= "o") orelse
                (Cc =:= "no") orelse
                (Cc =:= "s") orelse
                (Cc =:= "ns"))
    end.

%% Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
%% NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
%% Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
% -spec xav_trap_label_p(any()) -> boolean().
xav_trap_label_p(Lbl) ->
    case (not (is_list(Lbl) andalso (al_len(Lbl) >= 6) andalso al_truthy(string_eq_at(Lbl, 0, "rt_")))) of
        true -> nil;
        false ->
            case al_at(Lbl, 3) of
                98 -> ((Lbl =:= "rt_b_error") orelse
                    (Lbl =:= "rt_b_error_sb") orelse
                    (Lbl =:= "rt_bytes_notstr") orelse
                    (Lbl =:= "rt_bad_ret"));
                99 -> ((Lbl =:= "rt_cap_err") orelse (Lbl =:= "rt_contract_err"));
                100 -> (Lbl =:= "rt_div_zero");
                101 -> string_eq_at(Lbl, 0, "rt_err_");
                102 -> ((Lbl =:= "rt_fatal") orelse (Lbl =:= "rt_fx_ovf"));
                103 -> (Lbl =:= "rt_gc_oom");
                105 -> (Lbl =:= "rt_io_err");
                111 -> ((Lbl =:= "rt_oom") orelse (Lbl =:= "rt_oob_err"));
                112 -> (Lbl =:= "rt_prim_oob");
                115 -> case string_eq_at(Lbl, 0, "rt_sb_unwind") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((Lbl =:= "rt_sandbox_fuel_err") orelse
                            (Lbl =:= "rt_sandbox_mem_err") orelse
                            (Lbl =:= "rt_sandbox_stack_err") orelse
                            (Lbl =:= "rt_sb_stack_err") orelse
                            (Lbl =:= "rt_sb_cap_err") orelse
                            (Lbl =:= "rt_sb_bad_lim") orelse
                            (Lbl =:= "rt_sb_bad_arity") orelse
                            (Lbl =:= "rt_sb_fn_notstr") orelse
                            (Lbl =:= "rt_sb_nested_err") orelse
                            (Lbl =:= "rt_sb_nested_sb_err") orelse
                            (Lbl =:= "rt_sb_nested_try_err") orelse
                            (Lbl =:= "rt_sb_do_longjmp"))
                end;
                116 -> (Lbl =:= "rt_type_err");
                117 -> (Lbl =:= "rt_unwind_return");
                _ -> nil
            end
    end.

%% O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`.
% -spec xav_rt_variadic_name_p(string()) -> boolean().
xav_rt_variadic_name_p(Lbl) ->
    case (not ((al_len(Lbl) >= 8) andalso al_truthy(string_eq_at(Lbl, 0, "rt_b_")))) of
        true -> nil;
        false ->
            case al_at(Lbl, 5) of
                97 -> ((Lbl =:= "rt_b_append") orelse (Lbl =:= "rt_b_apply") orelse (Lbl =:= "rt_b_add"));
                101 -> (Lbl =:= "rt_b_error");
                102 -> ((Lbl =:= "rt_b_funcall") orelse (Lbl =:= "rt_b_fx_sub_v"));
                108 -> (Lbl =:= "rt_b_list");
                109 -> ((Lbl =:= "rt_b_mul") orelse (Lbl =:= "rt_b_map_new"));
                112 -> ((Lbl =:= "rt_b_print") orelse (Lbl =:= "rt_b_print_err"));
                115 -> ((Lbl =:= "rt_b_string_append") orelse (Lbl =:= "rt_b_sub"));
                118 -> (Lbl =:= "rt_b_vec");
                120 -> ((Lbl =:= "rt_b_xa_jit_sandbox") orelse
                    (Lbl =:= "rt_b_xa_jit_sandbox_stats") orelse
                    (Lbl =:= "rt_b_xa_jit_sandbox_isolated"));
                _ -> nil
            end
    end.

%% Populate a HAMT membership set from a list of keys via checked higher-order fold.
% -spec xav_build_set_loop(list(K), #{K => boolean()}) -> #{K => boolean()}.
xav_build_set_loop(Xs, M) ->
    xav_list_fold(fun(Acc, X) -> al_put(Acc, X, true) end, M, Xs).

%% Map a list of keys to a shared value via checked higher-order fold.
% -spec xav_build_mask_map_loop(list(K), V, #{K => V}) -> #{K => V}.
xav_build_mask_map_loop(Xs, Mask, M) ->
    xav_list_fold(fun(Acc, X) -> al_put(Acc, X, Mask) end, M, Xs).

%% Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
%% Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
%% scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
xav_rt_i64_unbox_p(Tgt) ->
    case (Tgt =:= "rt_val_to_i64") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tgt =:= "rt_val_to_raw_i64") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Tgt =:= "rt_w1d_val_to_low_u64") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Tgt =:= "rt_w1d_in_nursery") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Tgt =:= "rt_w1d_strbuf_writable") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Tgt =:= "rt_w1d_vec_writable") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Tgt =:= "rt_w1d_hash_seed") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Tgt =:= "rt_b_i64_bit_raw") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Tgt =:= "rt_cmp") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Tgt =:= "rt_cmp_i") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Tgt =:= "rt_equal_bool") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Tgt =:= "rt_f32_to_f16") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Tgt =:= "rt_f64_unbox") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Tgt =:= "rt_f64_from_i64_u") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Tgt =:= "rt_f64_both") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Tgt =:= "rt_f16_to_f32") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Tgt =:= "rt_b_f64_vec_sum_u") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Tgt =:= "rt_b_f64_vec_dot_u") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Tgt =:= "rt_ext_bytes_f32_dot_at_u") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Tgt =:= "rt_ext_bytes_f32_l2_at_u") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Tgt =:= "rt_fma_soft_f64") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Tgt =:= "rt_fma_soft_f32") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Tgt =:= "rt_fmsub_soft_f64") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Tgt =:= "rt_fmsub_soft_f32") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Tgt =:= "rt_soft_f64_floor") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Tgt =:= "rt_soft_f64_ceil") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Tgt =:= "rt_soft_f64_trunc") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Tgt =:= "rt_soft_f64_round") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Tgt =:= "rt_rem_slot") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Tgt =:= "rt_arena_enter") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Tgt =:= "rt_arena_unwind_to") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Tgt =:= "rt_arena_unwind_to_depth") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_arena_exit_mv") of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_sandbox_tick") of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ffi_f64_dot_ptr_u") of
                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_ffi_cleanup_pop_one") of
                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ffi_cleanup_unwind") of
                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_ffi_set_last_err") of
                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ffi_clear_last_err") of
                                                                                                                                                                                                                                                                                                                        AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_ffi_set_last_err_val") of
                                                                                                                                                                                                                                                                                                                                AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    case case is_list(Tgt) of true -> string_eq_at(Tgt, 0, "rt_ffi_val_to_"); false -> nil end of
                                                                                                                                                                                                                                                                                                                                        AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                            (xav_amir_vec_scratch_size(Tgt) > 0)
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

%% Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln)
% -spec xav_rt_strict_noalloc_set() -> xai_str_set().
xav_rt_strict_noalloc_set() ->
    xav_build_set_loop(
        [
            "rt_b_car",
            "rt_b_cdr",
            "rt_b_cadr",
            "rt_b_cddr",
            "rt_b_caar",
            "rt_b_cdar",
            "rt_b_null",
            "rt_b_not",
            "rt_b_pairp",
            "rt_b_symbolp",
            "rt_b_stringp",
            "rt_b_numberp",
            "rt_b_vecp",
            "rt_b_mapp",
            "rt_b_slicep",
            "rt_b_pidp",
            "rt_b_f64p",
            "rt_b_i64_vecp",
            "rt_b_f64_vecp",
            "rt_b_f32_vecp",
            "rt_b_i32_vecp",
            "rt_b_u8_vecp",
            "rt_b_functionp",
            "rt_b_futurep",
            "rt_b_string_length",
            "rt_b_vec_len",
            "rt_b_map_len",
            "rt_b_slice_len",
            "rt_b_i64_vec_len",
            "rt_b_f64_vec_len",
            "rt_b_f32_vec_len",
            "rt_b_i32_vec_len",
            "rt_b_u8_vec_len",
            "rt_b_len",
            "rt_b_length",
            "rt_b_char_code",
            "rt_b_char_code_at",
            "rt_b_string_ref",
            "rt_b_eq",
            "rt_b_equal",
            "rt_equal_bool",
            "rt_cmp",
            "rt_cmp_i",
            "rt_b_fx_add",
            "rt_b_fx_sub",
            "rt_b_fx_sub_v",
            "rt_b_fx_mul",
            "rt_b_fx_div",
            "rt_b_fx_mod",
            "rt_b_fx_lt",
            "rt_b_fx_gt",
            "rt_b_fx_le",
            "rt_b_fx_ge",
            "rt_b_fx_eq",
            "rt_b_lt",
            "rt_b_le",
            "rt_b_gt",
            "rt_b_ge",
            "rt_b_num_eq",
            "rt_b_fxand",
            "rt_b_fxor",
            "rt_b_fxxor",
            "rt_b_fxshl",
            "rt_b_fxshr",
            "rt_b_bytes_skip_ws",
            "rt_b_bytes_scan_atom",
            "rt_b_bytes_find_byte",
            "rt_b_bytes_u32_at",
            "rt_b_bytes_u16_at",
            "rt_b_bytes_u56_at",
            "rt_b_bytes_u16be_at",
            "rt_b_bytes_u32be_at",
            "rt_b_fxmulhi",
            "rt_w1d_val_to_low_u64",
            "rt_b_u64_add_carry",
            "rt_b_u64_sub_borrow",
            "rt_b_u64_eq",
            "rt_b_u64_lt",
            "rt_b_u64_le",
            "rt_b_u64_gt",
            "rt_b_u64_ge",
            "rt_b_i64_bit_raw",
            "rt_b_i64_popcnt",
            "rt_b_i64_ctz",
            "rt_b_i64_clz",
            "rt_b_bytes_byte",
            "rt_b_bytes_find_non_ascii",
            "rt_b_bytes_find_byte_in",
            "rt_b_crc32_ieee_str",
            "rt_b_crc32_ieee_u8_vec",
            "rt_b_adler32_update",
            "rt_b_adler32_combine",
            "rt_ext_bytes_len",
            "rt_ext_bytes_u8_at",
            "rt_ext_bytes_u16_at",
            "rt_ext_bytes_u32_at",
            "rt_ext_bytes_eq",
            "rt_ext_bytes_eq_str_at",
            "rt_ext_bytes_cmp_str_range",
            "rt_ext_bytes_crc32c",
            "rt_ext_bytes_f32_dot_at_u",
            "rt_ext_bytes_f32_l2_at_u",
            "rt_mut_bytes_len",
            "rt_mut_bytes_u8_at",
            "rt_mut_bytes_u16_at",
            "rt_mut_bytes_u32_at",
            "rt_mut_bytes_set_u8",
            "rt_mut_bytes_set_u16",
            "rt_mut_bytes_set_u32",
            "rt_mut_bytes_set_i64",
            "rt_mut_bytes_fill",
            "rt_mut_bytes_copy_from",
            "rt_mut_bytes_swizzle4",
            "rt_mut_bytes_color_conv",
            "rt_mut_bytes_png_unfilter",
            "rt_mut_bytes_yuv420_to_rgba",
            "rt_b_bytes_find_json_special",
            "rt_b_bytes_skip_json_ws",
            "rt_b_bytes_find_html_special",
            "rt_fma_soft_f64",
            "rt_fma_soft_f32",
            "rt_fmsub_soft_f64",
            "rt_fmsub_soft_f32",
            "rt_w1d_strbuf_writable",
            "rt_w1d_in_nursery",
            "rt_w1d_vec_writable",
            "rt_w1d_hash_seed",
            "rt_x64_wr_slow",
            "rt_b_i32_vec_ref",
            "rt_b_u8_vec_ref",
            "rt_b_u8_vec_u16_at",
            "rt_b_u8_vec_u32_at",
            "rt_b_u8_vec_u56_at",
            "rt_b_u8_vec_find",
            "rt_b_u8_vec_sum",
            "rt_b_nth",
            "rt_b_assoc",
            "rt_b_member",
            "rt_b_f64_vec_sum_u",
            "rt_b_f64_vec_dot_u",
            "rt_b_map_get",
            "rt_b_map_has",
            "rt_b_map_get_raw",
            "rt_b_map_has_raw",
            "rt_b_map_get_sym_raw",
            "rt_b_map_has_sym_raw",
            "rt_b_map_get_id_sub",
            "rt_b_map_get_str_sub",
            "rt_map_get_str_range",
            "rt_b_string_eq_at",
            "rt_b_string_find",
            "rt_b_slice_ref",
            "rt_b_slice_eq",
            "rt_str_range_eq",
            "rt_b_f64_eq",
            "rt_b_f64_lt",
            "rt_b_f64_gt",
            "rt_f64_unbox",
            "rt_f64_from_i64_u",
            "rt_f64_both",
            "rt_big_cmp_abs",
            "rt_crc32c_hw",
            "rt_el_core",
            "rt_ryu_ent_mv",
            "rt_slice_chk",
            "rt_sha256_blocks_shani",
            "rt_sha1_blocks_shani",
            "rt_ffi_find_json_special",
            "rt_ffi_skip_json_ws",
            "rt_ffi_span_eq",
            "rt_ffi_memeq",
            "rt_ffi_copy_at",
            "rt_ffi_memcpy",
            "rt_ffi_read_u8",
            "rt_ffi_write_u8",
            "rt_ffi_read_i64_fx",
            "rt_ffi_read_i32",
            "rt_ffi_read_u32",
            "rt_ffi_write_i32",
            "rt_ffi_write_i64",
            "rt_ffi_write_f64",
            "rt_ffi_write_f32",
            "rt_ffi_read_u32_be",
            "rt_ffi_write_u32_be",
            "rt_ffi_write_u64_be",
            "rt_ffi_f64_dot_ptr_u",
            "rt_ffi_scan_copy_json_str",
            "rt_ffi_parse_i64_to",
            "rt_ffi_parse_f64_to",
            "rt_ffi_read_leb128_to",
            "rt_ffi_read_zigzag_to",
            "rt_ffi_read_zigzag_array",
            "rt_ffi_write_i64_dec",
            "rt_ffi_write_leb128",
            "rt_ffi_write_zigzag",
            "rt_ffi_write_zigzag_from",
            "rt_ffi_write_zigzag_array",
            "rt_val_to_i64",
            "rt_val_to_raw_i64",
            "rt_rem_slot",
            "rt_cell_set",
            "rt_sandbox_tick",
            "rt_sb_chk_cap",
            "rt_tail_guard_chk",
            "rt_arena_unwind_to",
            "rt_arena_unwind_to_depth",
            "rt_fma_soft_f64",
            "rt_fma_soft_f32",
            "rt_fmsub_soft_f64",
            "rt_fmsub_soft_f32",
            "rt_fma_soft_v2f64",
            "rt_fma_soft_v4f32",
            "rt_f16_to_f32",
            "rt_f32_to_f16",
            "rt_f16_widen_v",
            "rt_f16_narrow_v",
            "rt_soft_f64_floor",
            "rt_soft_f64_ceil",
            "rt_soft_f64_trunc",
            "rt_soft_f64_round"
        ],
        #{}
    ).

%% Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
%% payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
% -spec xav_amir_nhr_hdr_meta(integer()) -> integer().
xav_amir_nhr_hdr_meta(Imm) ->
    case (not ((Imm bsr 8) =:= 5921370)) of
        true -> 0;
        false ->
            Q12 = ((Imm bsr 4) band 15),
            Q13 = (Imm band 15),
            Ok12 = ((Q12 =:= 0) orelse ((Q12 >= 2) andalso (Q12 =< 6))),
            Ok13 = ((Q13 =:= 0) orelse ((Q13 >= 2) andalso (Q13 =< 6))),
            case (al_truthy(Ok12) andalso
                al_truthy(Ok13) andalso
                ((Q12 > 0) orelse (Q13 > 0)) andalso
                ((Q12 =:= 0) orelse (Q13 =:= 0) orelse (not (Q12 =:= Q13)))) of
                true -> (Imm band 255);
                false -> 0
            end
    end.

%% Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15)
% -spec xav_rt_rax_only_set() -> xai_str_set().
xav_rt_rax_only_set() ->
    xav_build_set_loop(
        [
            "rt_b_car",
            "rt_b_cdr",
            "rt_b_vec_len",
            "rt_b_map_len",
            "rt_b_slice_len",
            "rt_b_string_length",
            "rt_b_i64_vec_len",
            "rt_b_f64_vec_len",
            "rt_b_char_code",
            "rt_sandbox_tick",
            "rt_sb_chk_cap"
        ],
        #{}
    ).

%% rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
%% (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
%% BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
% -spec xav_rt_cca_preserve_set() -> xai_str_set().
xav_rt_cca_preserve_set() ->
    xav_build_set_loop(["rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"], #{}).

%% Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
%% paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
%% fails closed and clobbers ALL xmm0..15 (65535)!
% -spec xav_rt_xmm_preserve_set() -> xai_str_set().
xav_rt_xmm_preserve_set() ->
    xav_build_set_loop(
        [
            "rt_alloc",
            "rt_gc",
            "rt_alloc_cell",
            "rt_alloc_clo",
            "rt_cons_slow",
            "rt_f64_box_slow",
            "rt_f64_xmm0_to_int",
            "rt_rem_slot",
            "rt_cell_set",
            "rt_val_to_i64",
            "rt_val_to_raw_i64",
            "rt_i64_to_val",
            "rt_intern_buf",
            "rt_cstr_to_num",
            "rt_slice_chk",
            "rt_sandbox_tick",
            "rt_sb_chk_cap",
            "rt_add2",
            "rt_sub2",
            "rt_mul2",
            "rt_div2",
            "rt_mod2",
            "rt_neg",
            "rt_cmp",
            "rt_cmp_i",
            "rt_b_add",
            "rt_b_sub",
            "rt_b_mul",
            "rt_b_fx_add",
            "rt_b_fx_sub",
            "rt_b_fx_sub_v",
            "rt_b_fx_mul",
            "rt_b_fx_div",
            "rt_b_fx_mod",
            "rt_b_fx_lt",
            "rt_b_fx_gt",
            "rt_b_fx_le",
            "rt_b_fx_ge",
            "rt_b_fx_eq",
            "rt_b_fxand",
            "rt_b_fxor",
            "rt_b_fxxor",
            "rt_b_fxshl",
            "rt_b_fxshr",
            "rt_b_eq",
            "rt_b_lt",
            "rt_b_gt",
            "rt_b_le",
            "rt_b_ge",
            "rt_b_num_eq",
            "rt_b_cons",
            "rt_b_car",
            "rt_b_cdr",
            "rt_b_cadr",
            "rt_b_cddr",
            "rt_b_caar",
            "rt_b_cdar",
            "rt_b_list",
            "rt_b_append",
            "rt_b_reverse",
            "rt_fbip_reverse",
            "rt_b_nth",
            "rt_b_null",
            "rt_b_not",
            "rt_b_pairp",
            "rt_b_symbolp",
            "rt_b_stringp",
            "rt_b_numberp",
            "rt_b_vecp",
            "rt_b_mapp",
            "rt_b_slicep",
            "rt_b_pidp",
            "rt_b_f64p",
            "rt_b_i64_vecp",
            "rt_b_f64_vecp",
            "rt_b_f32_vecp",
            "rt_b_i32_vecp",
            "rt_b_u8_vecp",
            "rt_b_functionp",
            "rt_b_futurep",
            "rt_b_len",
            "rt_b_length",
            "rt_b_elt",
            "rt_b_string_length",
            "rt_b_vec_len",
            "rt_b_map_len",
            "rt_b_slice_len",
            "rt_b_i64_vec_len",
            "rt_b_f64_vec_len",
            "rt_b_f32_vec_len",
            "rt_b_i32_vec_len",
            "rt_b_u8_vec_len",
            "rt_b_vec",
            "rt_b_vec_ref",
            "rt_b_vec_set",
            "rt_fbip_vec_set",
            "rt_b_i64_vec_make",
            "rt_b_i64_vec_from_list",
            "rt_b_i64_vec_ref",
            "rt_b_i64_vec_set",
            "rt_fbip_i64_vec_set",
            "rt_b_i64_vec_sum",
            "rt_b_i32_vec_make",
            "rt_b_i32_vec_from_list",
            "rt_b_i32_vec_ref",
            "rt_b_i32_vec_set",
            "rt_fbip_i32_vec_set",
            "rt_b_i32_vec_sum",
            "rt_b_u8_vec_make",
            "rt_b_u8_vec_from_list",
            "rt_b_u8_vec_ref",
            "rt_b_u8_vec_u16_at",
            "rt_b_u8_vec_u32_at",
            "rt_b_u8_vec_u56_at",
            "rt_b_u8_vec_set",
            "rt_fbip_u8_vec_set",
            "rt_b_u8_vec_sum",
            "rt_b_f64_vec_ref",
            "rt_b_char_code",
            "rt_b_char_code_at",
            "rt_b_string_ref",
            "rt_b_string_append",
            "rt_str_append2",
            "rt_b_string_downcase",
            "rt_b_string_join",
            "rt_b_string_eq_at",
            "rt_b_string_find",
            "rt_str_range_eq",
            "rt_b_substring",
            "rt_b_sub",
            "rt_b_slice",
            "rt_b_slice_eq",
            "rt_b_slice_ref",
            "rt_b_slice_to_string",
            "rt_b_slice_to_symbol",
            "rt_str_range_to_str",
            "rt_str_range_to_sym",
            "rt_b_string_to_number",
            "rt_b_number_to_string",
            "rt_b_string_to_symbol",
            "rt_b_symbol_to_string",
            "rt_b_sym",
            "rt_b_bytes_byte",
            "rt_b_bytes_concat",
            "rt_b_bytes_scan_atom",
            "rt_b_bytes_u32",
            "rt_b_bytes_u32_at",
            "rt_b_bytes_u64",
            "rt_b_bytes_u64_at",
            "rt_b_bytes_u16_at",
            "rt_b_bytes_u56_at",
            "rt_b_bytes_u16be_at",
            "rt_b_bytes_u32be_at",
            "rt_b_fxmulhi",
            "rt_w1d_val_to_low_u64",
            "rt_w1d_u64_to_val",
            "rt_w1d_i64_to_val",
            "rt_b_u64",
            "rt_b_u64_to_i64",
            "rt_b_u64_not",
            "rt_b_u64_bswap",
            "rt_b_u64_add",
            "rt_b_u64_sub",
            "rt_b_u64_mul",
            "rt_b_u64_mulhi",
            "rt_b_u64_div",
            "rt_b_u64_rem",
            "rt_b_u64_add_carry",
            "rt_b_u64_sub_borrow",
            "rt_b_u64_and",
            "rt_b_u64_or",
            "rt_b_u64_xor",
            "rt_b_u64_shl",
            "rt_b_u64_shr",
            "rt_b_u64_sar",
            "rt_b_u64_rotl",
            "rt_b_u64_rotr",
            "rt_b_u64_eq",
            "rt_b_u64_lt",
            "rt_b_u64_le",
            "rt_b_u64_gt",
            "rt_b_u64_ge",
            "rt_b_i64_bit_raw",
            "rt_b_i64_popcnt",
            "rt_b_i64_ctz",
            "rt_b_i64_clz",
            "rt_w1d_strbuf_writable",
            "rt_b_bytes_i64_at",
            "rt_b_bytes_patch_u32",
            "rt_b_bytes_write_file",
            "rt_b_make_map",
            "rt_b_map_get_sym_raw",
            "rt_b_map_get_id_sub",
            "rt_b_map_has_sym_raw",
            "rt_map_get_str_range",
            "rt_b_read_file",
            "rt_b_read_line",
            "rt_b_write_file",
            "rt_b_write_stdout",
            "rt_b_print_str",
            "rt_b_print_err_str",
            "rt_b_append_file",
            "rt_b_write_elf_raw",
            "rt_b_mmap_file",
            "rt_b_sys_argv",
            "rt_b_cli_args",
            "rt_b_sys_mkdir",
            "rt_b_sys_readdir",
            "rt_b_sys_rename",
            "rt_b_sys_stat",
            "rt_b_sys_lstat",
            "rt_b_sys_readlink",
            "rt_b_sys_getcwd",
            "rt_b_sys_time_ns",
            "rt_b_sys_wall_seconds",
            "rt_b_sys_unlink",
            "rt_b_self",
            "rt_b_send",
            "rt_b_make_pid",
            "rt_b_monitor",
            "rt_b_node_listen",
            "rt_b_unix_accept",
            "rt_b_unix_close",
            "rt_b_unix_connect",
            "rt_b_unix_listen",
            "rt_b_unix_read_line",
            "rt_b_unix_read_line_bounded",
            "rt_b_unix_write",
            "rt_b_unix_write_bounded",
            "rt_b_proc_spawn",
            "rt_b_proc_write",
            "rt_b_proc_read_line",
            "rt_b_proc_wait"
        ],
        #{}
    ).

%% Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
%% (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
% -spec xav_rt_xmm_partial_map() -> xai_str_int_map().
xav_rt_xmm_partial_map() ->
    M0 = #{},
    M1 = xav_build_mask_map_loop(
        [
            "rt_equal_bool",
            "rt_b_equal",
            "rt_b_assoc",
            "rt_b_member",
            "rt_b_bytes_find_byte",
            "rt_b_u8_vec_find",
            "rt_b_map_get",
            "rt_b_map_get_raw",
            "rt_b_map_get_str_sub",
            "rt_b_map_has",
            "rt_b_map_has_raw",
            "rt_b_map_put",
            "rt_b_map_del",
            "rt_b_map_merge",
            "rt_b_map_from_pairs",
            "rt_fbip_map_put",
            "rt_b_recv",
            "rt_b_recv_timeout"
        ],
        3,
        M0
    ),
    M2 = xav_build_mask_map_loop(
        [
            "rt_b_f64",
            "rt_b_f64_i64",
            "rt_b_f64_add",
            "rt_b_f64_sub",
            "rt_b_f64_mul",
            "rt_b_f64_div",
            "rt_b_f64_sqrt",
            "rt_b_f64_floor",
            "rt_b_f64_ceil",
            "rt_b_f64_trunc",
            "rt_b_f64_eq",
            "rt_b_f64_lt",
            "rt_b_f64_gt",
            "rt_b_f64_to_int",
            "rt_b_f64_to_str",
            "rt_b_int",
            "rt_b_f64_vec_add",
            "rt_b_f64_vec_mul",
            "rt_b_f64_vec_set",
            "rt_fbip_f64_vec_set",
            "rt_b_f64_vec_scale",
            "rt_b_f64_vec_from_list",
            "rt_b_print",
            "rt_b_print_err",
            "rt_b_at",
            "rt_b_put",
            "rt_b_str",
            "rt_b_format_sexp"
        ],
        15,
        M1
    ),
    M3 = al_put(al_put(M2, "rt_b_f64_vec_sum", 31), "rt_b_f64_vec_sum_u", 31),
    M4 = al_put(al_put(M3, "rt_b_f64_vec_dot", 63), "rt_b_f64_vec_dot_u", 63),
    M5 = al_put(M4, "rt_b_bytes_skip_ws", 255),
    M6 = al_put(M5, "rt_b_f64_vec_axpy", 511),
    M7 = al_put(M6, "rt_fbip_f64_vec_axpy", 511),
    xav_build_mask_map_loop(["rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"], 2047, M7).

%% Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map)
% -spec xav_make_rt_tables() -> list().
xav_make_rt_tables() ->
    [
        xav_rt_strict_noalloc_set(),
        xav_rt_rax_only_set(),
        xav_rt_cca_preserve_set(),
        xav_rt_xmm_preserve_set(),
        xav_rt_xmm_partial_map()
    ].

%% Fallback k-step walk for legacy list-shaped runtime tables.
% local
% -spec xav_rt_tbl_list(any(), integer(), any()) -> any().
xav_rt_tbl_list(RtTbls, K, Dflt) ->
    case (not (is_list(RtTbls) andalso RtTbls =/= [])) of
        true -> Dflt;
        false -> case (K =< 0) of
            true -> al_car(RtTbls);
            false -> xav_rt_tbl_list(al_cdr(RtTbls), al_wrap((K - 1)), Dflt)
        end
    end.

%% Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`.
% -spec xav_rt_tbl(any(), integer(), any()) -> any().
xav_rt_tbl(RtTbls, K, Dflt) ->
    case (is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) of
        true ->
            case ((K >= 0) andalso (K < al_len(RtTbls))) of
                true -> al_at(RtTbls, K);
                false -> Dflt
            end;
        false -> xav_rt_tbl_list(RtTbls, K, Dflt)
    end.

%% Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup).
% -spec xav_rt_in_nhr_p(any(), string()) -> boolean().
xav_rt_in_nhr_p(RtTbls, FnName) ->
    case ((is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) andalso (al_len(RtTbls) >= 22)) of
        true -> al_at(RtTbls, 18);
        false ->
            Mnhr = xav_rt_tbl(RtTbls, 5, nil),
            ((not (Mnhr =:= nil orelse Mnhr =:= [])) andalso maps:is_key(FnName, Mnhr))
    end.

%% Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`).
% -spec xav_rt_in_raw_mv_p(any(), string()) -> boolean().
xav_rt_in_raw_mv_p(RtTbls, FnName) ->
    case ((is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) andalso (al_len(RtTbls) >= 22)) of
        true -> al_at(RtTbls, 19);
        false ->
            Rm = xav_rt_tbl(RtTbls, 16, nil),
            ((not (Rm =:= nil orelse Rm =:= [])) andalso maps:is_key(FnName, Rm))
    end.

%% Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`).
% -spec xav_rt_in_ipra_p(any(), string()) -> boolean().
xav_rt_in_ipra_p(RtTbls, FnName) ->
    case ((is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) andalso (al_len(RtTbls) >= 22)) of
        true -> al_at(RtTbls, 21);
        false ->
            Mp = xav_rt_tbl(RtTbls, 13, nil),
            ((not (Mp =:= nil orelse Mp =:= [])) andalso maps:is_key(FnName, Mp))
    end.

%% Convert a register index 0..15 into its single-bit 16-bit mask.
% -spec xav_bit(integer()) -> integer().
xav_bit(R) ->
    al_wrap((1 bsl (R band 63))).

%% Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12
xav_norm_callee_fn(Lbl) ->
    case (is_list(Lbl) andalso al_truthy(xav_str_ends_with_p(Lbl, "$u"))) of
        true -> al_sub(Lbl, 0, al_wrap((al_len(Lbl) - 2)));
        false -> Lbl
    end.

%% True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
%% forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
% -spec xav_mv_user_call_p(any()) -> boolean().
xav_mv_user_call_p(Lbl) ->
    ((Lbl =:= nil orelse Lbl =:= []) orelse
        (Lbl =:= "rt_call_clo") orelse
        (Lbl =:= "rt_b_apply") orelse
        (Lbl =:= "rt_b_funcall") orelse
        (not al_truthy(xav_str_starts_with_p(Lbl, "rt_")))).

%% Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target
% -spec xav_call_clobber_masks(any(), any(), xai_str_int_map()) -> {integer(), integer(), integer(), integer()}.
xav_call_clobber_masks(Lbl, RtTbls, FnMvMin) ->
    RaxOnly = case (is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) of
        true -> al_at(RtTbls, 1);
        false -> al_nth(1, RtTbls)
    end,
    CcaSet = case (is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) of
        true -> al_at(RtTbls, 2);
        false -> al_nth(2, RtTbls)
    end,
    XmmPres = case (is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) of
        true -> al_at(RtTbls, 3);
        false -> al_nth(3, RtTbls)
    end,
    XmmPart = case (is_tuple(RtTbls) andalso element(1, RtTbls) =:= al_vec) of
        true -> al_at(RtTbls, 4);
        false -> al_nth(4, RtTbls)
    end,
    case al_truthy(xav_mv_user_call_p(Lbl)) of
        true -> IsF64abi = case is_list(Lbl) of true -> xav_str_ends_with_p(Lbl, "$f64"); false -> nil end,
        Mvn0 = case ((not (Lbl =:= nil orelse Lbl =:= [])) andalso
            (not al_truthy(xav_str_starts_with_p(Lbl, "rt_")))) of
            true -> al_map_get_or(FnMvMin, xav_norm_callee_fn(Lbl), 1);
            false -> 1
        end,
        Mvn = case (Mvn0 > 4) of
            true -> 1;
            false -> Mvn0
        end,
        Gclr = case (Mvn >= 4) of
            true -> 263;
            false -> case (Mvn =:= 3) of
                true -> 7;
                false -> case (Mvn =:= 2) of
                    true -> 5;
                    false -> 1
                end
            end
        end,
        Gset = (4038 band (Gclr bxor 65535)),
        case al_truthy(IsF64abi) of
            true -> {values, 4039, 0, 65534, 1};
            false -> {values, Gset, Gclr, 65535, 0}
        end;
        false -> case (Lbl =:= "rt_apply_tp") of
            true -> {values, 3014, 1025, 65535, 0};
            false -> case (Lbl =:= "rt_x64_wr_slow") of
                true -> {values, 2048, 1024, 0, 0};
                false -> case maps:is_key(Lbl, RaxOnly) of
                    true -> {values, 0, 1, 0, 0};
                    false -> case maps:is_key(Lbl, CcaSet) of
                        true -> {values, 70, 1, 0, 0};
                        false -> case maps:is_key(Lbl, XmmPres) of
                            true -> {values, 4038, 1, 0, 0};
                            false -> case maps:is_key(Lbl, XmmPart) of
                                true -> {values, 4038, 1, maps:get(Lbl, XmmPart, nil), 0};
                                false -> case (xav_amir_vec_scratch_size(Lbl) > 0) of
                                    true -> {values, 4038, 65537, 65535, 0};
                                    false -> {values, 4038, 1, 65535, 0}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64).
% -spec xav_reg_ok_p(any()) -> boolean().
xav_reg_ok_p(X) ->
    case al_truthy(fixnump(X)) of true -> ((X >= 0) andalso (X =< 15)); false -> nil end.

%% Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer.
% -spec xav_i32_ok_p(any()) -> boolean().
xav_i32_ok_p(X) ->
    case al_truthy(fixnump(X)) of
        true ->
            ((X >= -2147483648) andalso (X =< 2147483647));
        false -> nil
    end.

%% Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds.
% -spec xav_i64_ok_p(any()) -> boolean().
xav_i64_ok_p(X) ->
    (is_number(X) andalso
        (not is_float(X)) andalso
        (X >= -9223372036854775808) andalso
        (X =< 18446744073709551615)).

%% Check exact arity and register/immediate classes for the W13-D numeric MIR forms.
% -spec xav_check_fpx_inst(any(), string(), integer(), integer(), integer()) -> string() | nil.
xav_check_fpx_inst(Ins, FnName, Idx, Op, Alen) ->
    S = xav_i2(Ins),
    U = xav_i3(Ins),
    Ok = case al_truthy(xav_reg_ok_p(xav_i1(Ins))) of
        true ->
            case Op of
                AlCase_1 when AlCase_1 =:= 215; AlCase_1 =:= 216 -> case (Alen =:= 4) of
                    true ->
                        case al_truthy(xav_reg_ok_p(S)) of true -> xav_reg_ok_p(U); false -> nil end;
                    false -> nil
                end;
                220 -> case (Alen =:= 3) of
                    true ->
                        case al_truthy(fixnump(S)) of true -> ((S >= 0) andalso (S =< 255)); false -> nil end;
                    false -> nil
                end;
                AlCase_2 when AlCase_2 =:= 221; AlCase_2 =:= 223 -> case (Alen =:= 4) of
                    true ->
                        case al_truthy(xav_reg_ok_p(S)) of
                            true ->
                                case al_truthy(fixnump(U)) of true -> ((U >= 0) andalso (U =< 255)); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
                226 -> case (Alen =:= 4) of
                    true ->
                        case al_truthy(xav_reg_ok_p(S)) of
                            true ->
                                case al_truthy(fixnump(U)) of true -> (U =:= 0); false -> nil end;
                            false -> nil
                        end;
                    false -> nil
                end;
                _ -> case (Alen =:= 3) of true -> xav_reg_ok_p(S); false -> nil end
            end;
        false -> nil
    end,
    case al_truthy(Ok) of
        true -> nil;
        false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid numeric SIMD operand in op " ++ al_str(Op))
    end.

%% Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID.
% -spec xav_lbl_operand_ok_p(any()) -> boolean().
xav_lbl_operand_ok_p(X) ->
    ((is_list(X) andalso (al_len(X) > 0)) orelse is_number(X)).

%% Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets.
% -spec xav_check_inst_bounds(any(), string(), integer(), #{string() => V}, xai_str_set()) -> any().
xav_check_inst_bounds(Ins, FnName, Idx, LocalLbls, FnEntries) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": instruction is not a list");
        false ->
            Op = al_car(Ins),
            Alen = xav_list_len(Ins),
            case ((not is_number(Op)) orelse (Op < 0) orelse ((Op > 139) andalso (not (Op =:= 142)))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": opcode out of range 0..139 (or 142): " ++ al_str(Op));
                false ->
                    case Op of
                        0 -> case (not ((Alen =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(al_nth(1, Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": malformed label inst");
                            false ->
                                Lbl = al_nth(1, Ins),
                                case (is_list(Lbl) andalso al_truthy(xav_str_starts_with_p(Lbl, "rt_"))) of
                                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rt_* label definition in user/std IR: " ++ Lbl);
                                    false -> case (is_list(Lbl) andalso
                                        (al_truthy(xav_str_ends_with_p(Lbl, "$u")) orelse
                                            al_truthy(xav_str_ends_with_p(Lbl, "_body")) orelse
                                            al_truthy(xav_str_ends_with_p(Lbl, "_ret")) orelse
                                            al_truthy(xav_is_tg_sublabel_p(Lbl))) andalso
                                        (not ((Lbl =:= FnName) orelse
                                            (Lbl =:= (FnName ++ "$u")) orelse
                                            (Lbl =:= (FnName ++ "_body")) orelse
                                            (Lbl =:= (FnName ++ "_ret")) orelse
                                            al_truthy(xav_str_starts_with_p(Lbl, (FnName ++ "_tg")))))) of
                                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": foreign sublabel inside " ++ FnName ++ ": " ++ Lbl);
                                        false -> nil
                                    end
                                end
                        end;
                        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 37; AlCase_1 =:= 56; AlCase_1 =:= 69; AlCase_1 =:= 78; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 84; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 93; AlCase_1 =:= 94; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 132; AlCase_1 =:= 133; AlCase_1 =:= 139 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid reg-reg operand in op " ++ al_str(Op))
                        end;
                        AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14; AlCase_2 =:= 38; AlCase_2 =:= 81; AlCase_2 =:= 95; AlCase_2 =:= 97; AlCase_2 =:= 106; AlCase_2 =:= 111; AlCase_2 =:= 114; AlCase_2 =:= 121; AlCase_2 =:= 126; AlCase_2 =:= 127; AlCase_2 =:= 134; AlCase_2 =:= 135; AlCase_2 =:= 261 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid reg-mem operand/disp in op " ++ al_str(Op))
                        end;
                        AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39; AlCase_3 =:= 72; AlCase_3 =:= 73; AlCase_3 =:= 74; AlCase_3 =:= 96; AlCase_3 =:= 98; AlCase_3 =:= 107; AlCase_3 =:= 115; AlCase_3 =:= 122; AlCase_3 =:= 128; AlCase_3 =:= 136 -> case ((Alen =:= 4) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i32_ok_p(xav_i2(Ins))) andalso
                            al_truthy(xav_reg_ok_p(xav_i3(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mem-reg operand/disp in op " ++ al_str(Op))
                        end;
                        4 -> case ((Alen =:= 3) andalso
                            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
                            al_truthy(xav_i64_ok_p(xav_i2(Ins)))) of
                            true -> nil;
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-ri operand/imm64")
                        end;
                        AlCase_4 when AlCase_4 =:= 5; AlCase_4 =:= 6 -> case (not ((Alen =:= 3) andalso
                            al_truthy(xav_valid_cc_p(xav_i1(Ins))) andalso
                            al_truthy(xav_lbl_operand_ok_p(xav_i2(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid jcc condition/label in op " ++ al_str(Op));
                            false ->
                                Tgt = xav_i2(Ins),
                                K = xav_lbl_key(Tgt),
                                case (maps:is_key(K, LocalLbls) orelse al_truthy(xav_trap_label_p(Tgt))) of
                                    true -> nil;
                                    false -> (FnName ++ "@" ++ al_str(Idx) ++ ": jcc target neither local nor known trap: " ++ al_str(Tgt))
                                end
                        end;
                        AlCase_5 when AlCase_5 =:= 7; AlCase_5 =:= 8 -> case (not ((Alen =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(xav_i1(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid jmp label in op " ++ al_str(Op));
                            false ->
                                Tgt_1 = xav_i1(Ins),
                                K_1 = xav_lbl_key(Tgt_1),
                                case (maps:is_key(K_1, LocalLbls) orelse
                                    maps:is_key(K_1, FnEntries) orelse
                                    (is_list(Tgt_1) andalso al_truthy(string_eq_at(Tgt_1, 0, "rt_")))) of
                                    true -> nil;
                                    false -> (FnName ++ "@" ++ al_str(Idx) ++ ": jmp target neither local nor valid fn entry/rt_*: " ++ al_str(Tgt_1))
                                end
                        end;
                        9 -> case (not ((Alen =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(xav_i1(Ins))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid call label");
                            false ->
                                Tgt_2 = xav_i1(Ins),
                                K_2 = xav_lbl_key(Tgt_2),
                                case (maps:is_key(K_2, FnEntries) orelse
                                    (is_list(Tgt_2) andalso al_truthy(string_eq_at(Tgt_2, 0, "rt_")))) of
                                    true -> nil;
                                    false -> (FnName ++ "@" ++ al_str(Idx) ++ ": call target not a valid fn entry or rt_* helper: " ++ al_str(Tgt_2))
                                end
                        end;
                        _ -> xav_check_inst_operands(Ins, FnName, Idx, Op, Alen)
                    end
            end
    end.

%% Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes.
% local
% -spec xav_check_inst_operands(any(), string(), integer(), any(), integer()) -> any().
xav_check_inst_operands(Ins, FnName, Idx, Op, Alen) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 70 -> case ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_i32_ok_p(xav_i2(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid alu/gs imm32 operand in op " ++ al_str(Op))
        end;
        AlCase_2 when AlCase_2 =:= 15; AlCase_2 =:= 16 -> case ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i2(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid rip-load operand in op " ++ al_str(Op))
        end;
        17 -> case ((Alen =:= 3) andalso
            al_truthy(xav_lbl_operand_ok_p(xav_i1(Ins))) andalso
            al_truthy(xav_reg_ok_p(xav_i2(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-ripr operand")
        end;
        AlCase_3 when AlCase_3 =:= 18; AlCase_3 =:= 19; AlCase_3 =:= 57; AlCase_3 =:= 58; AlCase_3 =:= 59; AlCase_3 =:= 60; AlCase_3 =:= 61; AlCase_3 =:= 62; AlCase_3 =:= 63; AlCase_3 =:= 64; AlCase_3 =:= 65; AlCase_3 =:= 66; AlCase_3 =:= 67; AlCase_3 =:= 138; AlCase_3 =:= 207; AlCase_3 =:= 235; AlCase_3 =:= 236; AlCase_3 =:= 238 -> case ((Alen =:= 2) andalso al_truthy(xav_reg_ok_p(xav_i1(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid unary reg operand in op " ++ al_str(Op))
        end;
        20 -> case ((Alen =:= 2) andalso al_truthy(xav_i32_ok_p(xav_i1(Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid push-i imm32")
        end;
        AlCase_4 when AlCase_4 =:= 21; AlCase_4 =:= 50; AlCase_4 =:= 51; AlCase_4 =:= 52; AlCase_4 =:= 53; AlCase_4 =:= 54; AlCase_4 =:= 55; AlCase_4 =:= 68; AlCase_4 =:= 75; AlCase_4 =:= 103; AlCase_4 =:= 104; AlCase_4 =:= 105; AlCase_4 =:= 227; AlCase_4 =:= 228; AlCase_4 =:= 229; AlCase_4 =:= 230; AlCase_4 =:= 231; AlCase_4 =:= 232; AlCase_4 =:= 233; AlCase_4 =:= 234; AlCase_4 =:= 237; AlCase_4 =:= 243; AlCase_4 =:= 244 -> case (Alen =:= 1) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": unexpected operands on 0-arg op " ++ al_str(Op))
        end;
        AlCase_5 when AlCase_5 =:= 34; AlCase_5 =:= 35; AlCase_5 =:= 36 -> case ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            is_number(xav_i2(Ins)) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 63)) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": shift immediate out of 0..63 in op " ++ al_str(Op))
        end;
        137 -> case ((Alen =:= 3) andalso
            al_truthy(xav_reg_ok_p(xav_i1(Ins))) andalso
            is_number(xav_i2(Ins)) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 31)) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": rotate immediate out of 0..31 in op 137")
        end;
        AlCase_6 when AlCase_6 =:= 40; AlCase_6 =:= 42; AlCase_6 =:= 44; AlCase_6 =:= 120 -> case (not ((Alen =:= 4) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(3, Ins))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB load regs in op " ++ al_str(Op));
            false -> case (al_nth(3, Ins) =:= 4) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                false -> nil
            end
        end;
        AlCase_7 when AlCase_7 =:= 41; AlCase_7 =:= 43; AlCase_7 =:= 45 -> case (not ((Alen =:= 4) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(3, Ins))))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid SIB store regs in op " ++ al_str(Op));
            false -> case (al_nth(2, Ins) =:= 4) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden rsp (reg 4) as SIB index in op " ++ al_str(Op));
                false -> nil
            end
        end;
        _ -> xav_check_inst_operands_b(Ins, FnName, Idx, Op, Alen)
    end.

%% Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled.
% local
% -spec xav_check_inst_operands_b(any(), string(), integer(), any(), integer()) -> any().
xav_check_inst_operands_b(Ins, FnName, Idx, Op, Alen) ->
    case Op of
        142 -> case ((Alen =:= 4) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_i32_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_i32_ok_p(al_nth(3, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-mi64 operand")
        end;
        46 -> case ((Alen =:= 2) andalso is_number(al_nth(1, Ins))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid quad-data")
        end;
        47 -> case ((Alen =:= 2) andalso al_truthy(xav_lbl_operand_ok_p(al_nth(1, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid quad-label")
        end;
        48 -> case ((Alen =:= 2) andalso
            (is_list(al_nth(1, Ins)) orelse (is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) >= 0)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid ascii pseudo")
        end;
        49 -> case ((Alen =:= 2) andalso is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) >= 0)) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid zero-bytes pseudo")
        end;
        71 -> case ((Alen =:= 3) andalso
            al_truthy(xav_i32_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid mov-gsr operand")
        end;
        76 -> case ((Alen =:= 4) andalso
            al_truthy(xav_valid_cc_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(3, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid cmovcc operand")
        end;
        77 -> case ((Alen =:= 4) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_i32_ok_p(al_nth(3, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid imul-rri operand")
        end;
        AlCase_1 when AlCase_1 =:= 108; AlCase_1 =:= 109; AlCase_1 =:= 110; AlCase_1 =:= 113; AlCase_1 =:= 123; AlCase_1 =:= 124; AlCase_1 =:= 125; AlCase_1 =:= 129; AlCase_1 =:= 130; AlCase_1 =:= 131 -> case (((Alen =:= 4) orelse
                ((Alen =:= 5) andalso ((Op =:= 110) orelse (Op =:= 125)) andalso (al_nth(4, Ins) =:= 0))) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(3, Ins)))) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid VEX yyy operand in op " ++ al_str(Op))
        end;
        112 -> case ((Alen =:= 4) andalso
            al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
            al_truthy(xav_reg_ok_p(al_nth(2, Ins))) andalso
            is_number(al_nth(3, Ins)) andalso
            (al_nth(3, Ins) >= 0) andalso
            (al_nth(3, Ins) =< 255)) of
            true -> nil;
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid vextractf128 operand/imm8")
        end;
        _ -> (FnName ++ "@" ++ al_str(Idx) ++ ": unhandled opcode " ++ al_str(Op))
    end.

%% Recognize param-type-guard sublabel "<fn>_tg<digits>"
% -spec xav_is_tg_sublabel_p(string()) -> boolean().
xav_is_tg_sublabel_p(Lbl) ->
    Pos = string_find(Lbl, "_tg", 0),
    case (Pos < 0) of
        true -> nil;
        false ->
            After = al_wrap((Pos + 3)),
            N = al_len(Lbl),
            case (After < N) of true -> xav_all_digits_p(Lbl, After, N); false -> nil end
    end.

%% Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
%% Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
% -spec xav_is_term_inst_p(list()) -> boolean().
xav_is_term_inst_p(Ins) ->
    Op = al_car(Ins),
    case (Op =:= 5) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 6) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 7) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= 8) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= 21) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= 60) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= 9) of
                                                        true ->
                                                            case al_pairp(al_cdr(Ins)) of true -> xav_trap_label_p(xav_i1(Ins)); false -> nil end;
                                                        false -> nil
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
%% address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
% local
% -spec xav_inst_needs_ubnd_p(list(), integer()) -> boolean().
xav_inst_needs_ubnd_p(Ins, Op) ->
    case (Op =:= 60) of
        true -> true;
        false -> case (Op =:= 15) of
            true -> L = xav_i2(Ins),
            case is_list(L) of true -> xav_str_contains_p(L, "xjtbl_"); false -> nil end;
            false -> case (Op =:= 71) of
                true -> (xav_i1(Ins) =:= 216);
                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso
                    al_pairp(al_cdr(Ins)) andalso
                    al_pairp(al_cdr(al_cdr(Ins)))) of
                    true -> Tgt = xav_i2(Ins),
                    case is_list(Tgt) of
                        true ->
                            case (Tgt =:= "rt_call_clo") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (Tgt =:= "rt_f16_widen_v") of
                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                        _ ->
                                            xav_rt_variadic_name_p(Tgt)
                                    end
                            end;
                        false -> nil
                    end;
                    false -> case (((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) andalso al_pairp(al_cdr(Ins))) of
                        true -> Tgt_1 = xav_i1(Ins),
                        case is_list(Tgt_1) of
                            true ->
                                case (Tgt_1 =:= "rt_call_clo") of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case (Tgt_1 =:= "rt_f16_widen_v") of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                xav_rt_variadic_name_p(Tgt_1)
                                        end
                                end;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
%% (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
%% GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
% local
% -spec xav_inst_needs_ptr60_p(list(), integer()) -> boolean().
xav_inst_needs_ptr60_p(Ins, Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 10; AlCase_1 =:= 17; AlCase_1 =:= 26; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 79; AlCase_1 =:= 81; AlCase_1 =:= 92; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 106; AlCase_1 =:= 111; AlCase_1 =:= 114; AlCase_1 =:= 121; AlCase_1 =:= 126; AlCase_1 =:= 127; AlCase_1 =:= 134; AlCase_1 =:= 171; AlCase_1 =:= 259 -> true;
        31 -> case al_pairp(al_cdr(Ins)) of
            true ->
                case (not (xav_i1(Ins) =:= 4)) of
                    true ->
                        case al_pairp(al_cdr(al_cdr(Ins))) of
                            true ->
                                begin
                                    Imm = xav_i2(Ins),
                                    (not (is_number(Imm) andalso (Imm >= 0) andalso (Imm =< 7)))
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end;
        70 -> (al_pairp(al_cdr(Ins)) andalso al_pairp(al_cdr(al_cdr(Ins))) andalso (xav_i2(Ins) =:= 0));
        71 -> case al_pairp(al_cdr(Ins)) of
            true ->
                begin
                    Off = xav_i1(Ins),
                    (is_number(Off) andalso
                        (((Off < 232) andalso (al_wrap((Off + 8)) > 216)) orelse
                            ((Off < 336) andalso (al_wrap((Off + 8)) > 328))))
                end;
            false -> nil
        end;
        _ -> nil
    end.

%% True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
%% an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
%% (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
%% verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
% local
% -spec xav_inst_needs_cfi_p(list(), integer()) -> boolean().
xav_inst_needs_cfi_p(Ins, Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 59; AlCase_1 =:= 60 -> true;
        71 -> (al_pairp(al_cdr(Ins)) andalso (xav_i1(Ins) =:= 328));
        AlCase_2 when AlCase_2 =:= 5; AlCase_2 =:= 6 -> (al_pairp(al_cdr(Ins)) andalso
            al_pairp(al_cdr(al_cdr(Ins))) andalso
            (xav_amir_cfi_rt_kind(xav_i2(Ins)) > 0));
        AlCase_3 when AlCase_3 =:= 7; AlCase_3 =:= 8; AlCase_3 =:= 9 -> (al_pairp(al_cdr(Ins)) andalso (xav_amir_cfi_rt_kind(xav_i1(Ins)) > 0));
        _ -> nil
    end.

%% Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
%% need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
%% xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
%% `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
%% `bstarts`/`l2i`/`i2b` sorting.
% -spec xav_index_fn_loop(list(), integer(), integer(), integer(), boolean(), list(), xai_str_int_map(), list(), integer(), list(), list()) -> list().
xav_index_fn_loop(Insts, Idx, CurStart, Nb, PrevTerm, Bacc, L2b, Llist, NfBits, Erefs, Crefs) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true ->
            HasTail = (CurStart < Idx),
            Bacc2 = case al_truthy(HasTail) of
                true -> al_cons(al_cons(CurStart, Idx), Bacc);
                false -> Bacc
            end,
            Nb2 = case al_truthy(HasTail) of
                true -> al_wrap((Nb + 1));
                false -> Nb
            end,
            [
                Idx,
                al_apply(vec, lists:reverse(Bacc2)),
                Nb2,
                L2b,
                lists:reverse(Llist),
                (not ((NfBits band 1) =:= 0)),
                (not ((NfBits band 2) =:= 0)),
                (not ((NfBits band 4) =:= 0)),
                Erefs,
                Crefs
            ];
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            IsLbl = ((Op =:= 0) andalso al_pairp(al_cdr(Ins))),
            NewBlk = case (Idx > CurStart) of
                true ->
                    case IsLbl of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> PrevTerm end;
                false -> nil
            end,
            Bacc1 = case al_truthy(NewBlk) of
                true -> al_cons(al_cons(CurStart, Idx), Bacc);
                false -> Bacc
            end,
            Nb1 = case al_truthy(NewBlk) of
                true -> al_wrap((Nb + 1));
                false -> Nb
            end,
            Cs1 = case al_truthy(NewBlk) of
                true -> Idx;
                false -> CurStart
            end,
            L2b1 = case al_truthy(IsLbl) of
                true -> al_put(L2b, xav_lbl_key(xav_i1(Ins)), Nb1);
                false -> L2b
            end,
            Llist1 = case al_truthy(IsLbl) of
                true -> al_cons(xav_i1(Ins), Llist);
                false -> Llist
            end,
            TermP = xav_is_term_inst_p(Ins),
            Nf1 = case (((NfBits band 1) =:= 0) andalso al_truthy(xav_inst_needs_ubnd_p(Ins, Op))) of
                true -> (NfBits bor 1);
                false -> NfBits
            end,
            Nf2 = case (((Nf1 band 2) =:= 0) andalso al_truthy(xav_inst_needs_ptr60_p(Ins, Op))) of
                true -> (Nf1 bor 2);
                false -> Nf1
            end,
            Nf3 = case (((Nf2 band 4) =:= 0) andalso al_truthy(xav_inst_needs_cfi_p(Ins, Op))) of
                true -> (Nf2 bor 4);
                false -> Nf2
            end,
            Lrip = ((Op =:= 15) andalso
                al_pairp(al_cdr(Ins)) andalso
                al_pairp(al_cdr(al_cdr(Ins))) andalso
                is_list(xav_i2(Ins))),
            Er1 = case (al_truthy(Lrip) andalso
                (string_find(xav_i2(Ins), "xfn", 0) >= 0) andalso
                (al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xfn_")) orelse
                    al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xfn:")))) of
                true -> al_cons(xav_i2(Ins), Erefs);
                false -> Erefs
            end,
            Cr1 = case (al_truthy(Lrip) andalso
                (string_find(xav_i2(Ins), "xclo", 0) >= 0) andalso
                al_truthy(xav_sclo_lbl_p(xav_i2(Ins)))) of
                true -> al_cons(al_cons(Idx, xav_i2(Ins)), Crefs);
                false -> Crefs
            end,
            xav_index_fn_loop(
                al_cdr(Insts),
                al_wrap((Idx + 1)),
                Cs1,
                Nb1,
                TermP,
                Bacc1,
                L2b1,
                Llist1,
                Nf3,
                Er1,
                Cr1
            )
    end.

%% Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
%% static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
%% in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
% -spec xav_index_fn(list()) -> list().
xav_index_fn(Insts) ->
    Res = xav_index_fn_loop(Insts, 0, 0, 0, nil, nil, #{}, nil, 0, nil, nil),
    [
        al_nth(0, Res),
        al_apply(vec, Insts),
        al_nth(1, Res),
        al_nth(2, Res),
        al_nth(3, Res),
        al_nth(4, Res),
        al_nth(5, Res),
        al_nth(6, Res),
        al_nth(7, Res),
        al_nth(8, Res),
        al_nth(9, Res)
    ].

%% Check if jmp-r at last-idx is a case jump-table dispatch:
%% Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
%% Returns jump-table label string or nil
% -spec xav_jtbl_label_at(xai_inst_vec(), integer(), integer(), integer()) -> any().
xav_jtbl_label_at(Imap, StartIdx, LastIdx, DstReg) ->
    case (al_wrap((LastIdx - StartIdx)) < 2) of
        true -> nil;
        false ->
            I1 = al_at(Imap, al_wrap((LastIdx - 1))),
            I2 = al_at(Imap, al_wrap((LastIdx - 2))),
            case ((al_car(I1) =:= 44) andalso
                (xav_i1(I1) =:= DstReg) andalso
                (al_car(I2) =:= 15) andalso
                (xav_i1(I2) =:= xav_i2(I1)) andalso
                is_list(xav_i2(I2)) andalso
                al_truthy(xav_str_contains_p(xav_i2(I2), ".Lctbl_"))) of
                true -> xav_i2(I2);
                false -> nil
            end
    end.

%% Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>"
% -spec xav_collect_jtbl_succs_loop(list(), string(), string(), xai_str_int_map(), xai_int_list()) -> xai_int_list().
xav_collect_jtbl_succs_loop(Llist, ArmPfx, DefLbl, L2b, Acc) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> Acc;
        false ->
            Lbl = al_car(Llist),
            case (is_list(Lbl) andalso (al_truthy(xav_str_starts_with_p(Lbl, ArmPfx)) orelse (Lbl =:= DefLbl))) of
                true ->
                    B = maps:get(xav_lbl_key(Lbl), L2b, nil),
                    xav_collect_jtbl_succs_loop(al_cdr(Llist), ArmPfx, DefLbl, L2b, al_cons(B, Acc));
                false -> xav_collect_jtbl_succs_loop(al_cdr(Llist), ArmPfx, DefLbl, L2b, Acc)
            end
    end.

%% Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks.
% -spec xav_jtbl_succs(string(), list(), xai_str_int_map()) -> xai_int_list().
xav_jtbl_succs(Tlbl, Llist, L2b) ->
    Pos = string_find(Tlbl, ".Lctbl_", 0),
    Pfx = al_sub(Tlbl, 0, Pos),
    Tid = al_sub(Tlbl, al_wrap((Pos + 7)), al_len(Tlbl)),
    ArmPfx = (Pfx ++ ".Lcta_" ++ Tid ++ "_"),
    DefLbl = (Pfx ++ ".Lctd_" ++ Tid),
    xav_collect_jtbl_succs_loop(Llist, ArmPfx, DefLbl, L2b, nil).

%% Compute successors of block b: (values succs is-jtbl-p fall-err)
%% Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
% -spec xav_block_succs(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string()) -> any().
xav_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName) ->
    Br = al_at(Bmap, B),
    S = al_car(Br),
    E = al_cdr(Br),
    LastIdx = al_wrap((E - 1)),
    Ins = al_at(Imap, LastIdx),
    Op = al_car(Ins),
    HasFall = (al_wrap((B + 1)) < Nb),
    Fall = case al_truthy(HasFall) of
        true -> [al_wrap((B + 1))];
        false -> nil
    end,
    case ((Op =:= 7) orelse (Op =:= 8)) of
        true -> K = xav_lbl_key(xav_i1(Ins)),
        case maps:is_key(K, L2b) of
            true -> {values, [maps:get(K, L2b, nil)], nil, nil};
            false -> {values, nil, nil, nil}
        end;
        false -> case ((Op =:= 5) orelse (Op =:= 6)) of
            true -> case (not al_truthy(HasFall)) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": conditional branch falls off end of function without ret/jmp/trap")};
                false ->
                    K_1 = xav_lbl_key(xav_i2(Ins)),
                    case maps:is_key(K_1, L2b) of
                        true -> {values, al_cons(maps:get(K_1, L2b, nil), Fall), nil, nil};
                        false -> {values, Fall, nil, nil}
                    end
            end;
            false -> case (Op =:= 21) of
                true -> {values, nil, nil, nil};
                false -> case (Op =:= 60) of
                    true -> Tlbl = xav_jtbl_label_at(Imap, S, LastIdx, xav_i1(Ins)),
                    case (Tlbl =:= nil orelse Tlbl =:= []) of
                        true -> {values, nil, nil, nil};
                        false ->
                            Js = xav_jtbl_succs(Tlbl, Llist, L2b),
                            case (Js =:= nil orelse Js =:= []) of
                                true -> {values, nil, nil, nil};
                                false -> {values, Js, true, nil}
                            end
                    end;
                    false -> case ((Op =:= 9) andalso al_truthy(xav_trap_label_p(xav_i1(Ins)))) of
                        true -> {values, nil, nil, nil};
                        false -> case (not al_truthy(HasFall)) of
                            true -> {values, nil, nil, (FnName ++ "@" ++ al_str(LastIdx) ++ ": control falls off end of function without ret/jmp/trap")};
                            false -> {values, Fall, nil, nil}
                        end
                    end
                end
            end
        end
    end.

%% Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
%% function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
% -spec xav_x64_lower_edges() -> list().
xav_x64_lower_edges() ->
    [
        ["l.sdiv", always, [add, [call, "rt_div_zero"]], [remove]],
        ["l.udiv", always, [add, [call, "rt_div_zero"]], [remove]],
        ["l.srem", always, [add, [call, "rt_div_zero"]], [remove]],
        ["l.urem", always, [add, [call, "rt_div_zero"]], [remove]],
        ["l.alloc", always, [add, [call, "rt_alloc"]], [remove]],
        ["l.alloc.fill", always, [add, [call, "rt_alloc"], [call, "rt_rem_slot"]], [remove]],
        ["l.store.wb", always, [add, [call, "rt_rem_slot"]], [remove]],
        ["h.clo.new", always, [add, [call, "rt_alloc_clo"], [call, "rt_rem_slot"]], [remove]],
        ["call.clo", always, [add, [call, "rt_call_clo"]], [remove]],
        ["h.mv.call", always, [add, [call, "rt_call_clo"]], [remove]],
        ["h.arena.enter", always, [add, [call, "rt_arena_enter"]], [remove]],
        ["h.arena.exit", 'one-value', [add, [call, "rt_arena_exit"]], [remove]],
        ["h.arena.exit", 'multi-value', [add, [call, "rt_arena_exit_mv"]], [remove]],
        ["h.catch.enter", always, [add, [call, "rt_err_catch_depth"]], [remove]],
        ["call.rt", 'rt-in-nursery-1x1', [add], [remove, [call, "rt_w1d_in_nursery"]]],
        [
            "call.rt",
            'rt-vec-writable-1x1',
            [add, [call, "rt_x64_wr_slow"]],
            [remove, [call, "rt_w1d_vec_writable"]]
        ],
        ["call.rt", 'rt-hash-seed-0x1', [add], [remove, [call, "rt_w1d_hash_seed"]]],
        [
            "br",
            'fused-writable-probe',
            [add, [call, "rt_x64_wr_slow"]],
            [remove, [call, "rt_w1d_in_nursery"], [call, "rt_w1d_vec_writable"]]
        ],
        ["tailcall.clo", unguarded, [add, [call, "rt_call_clo"]], [remove]],
        [
            "tailcall.clo",
            guarded,
            [add, [call, "rt_call_clo"], [tail, "rt_tail_guard"], [call, "rt_tail_guard_chk"]],
            [remove]
        ],
        ["tailcall", 'self-unguarded', [add], [remove, [tail, "F"]]],
        ["tailcall", guarded, [add, [addr, "F"], [tail, "rt_tail_guard"]], [remove, [tail, "F"]]],
        ["tailcall.u", 'self-unguarded', [add], [remove, [tail, "F"]]],
        ["tailcall.u", guarded, [add, [addr, "F"], [tail, "rt_tail_guard"]], [remove, [tail, "F"]]],
        ["tailcall.rt", 'self-unguarded', [add], [remove, [tail, "F"]]],
        ["tailcall.rt", guarded, [add, [addr, "F"], [tail, "rt_tail_guard"]], [remove, [tail, "F"]]],
        ["tailcall.rt", variadic, [add, [call, "F"], [call, "rt_tail_guard_chk"]], [remove, [tail, "F"]]],
        ["trap", type, [add, [call, "rt_err_type"]], [remove]],
        ["trap", pair, [add, [call, "rt_err_pair"]], [remove]],
        ["trap", int, [add, [call, "rt_err_not_num"]], [remove]],
        ["trap", i64, [add, [call, "rt_err_i64_val"]], [remove]],
        ["trap", bounds, [add, [call, "rt_prim_oob"]], [remove]],
        ["trap", arity, [add, [call, "rt_err_arity"]], [remove]],
        ["trap", overflow, [add, [call, "rt_err_i64raw_ovf"]], [remove]],
        ["trap", cap, [add, [call, "rt_sb_cap_err"]], [remove]],
        ["trap", stack, [add, [call, "rt_sb_stack_err"]], [remove]],
        ["trap", fuel, [add, [call, "rt_sandbox_fuel_err"]], [remove]],
        ["trap", oom, [add, [call, "rt_gc_oom"]], [remove]],
        ["trap", user, [add, [call, "rt_b_error"]], [remove]],
        ["unreachable", always, [add, [call, "rt_err_type"]], [remove]],
        ["h.catch-ret", 'values-0-1', [add, [tail, "rt_unwind_return"]], [remove]],
        [
            "h.catch-ret",
            'values-n',
            [add, [cjmp, "rt_unwind_return"], [call, "rt_arena_unwind_to"]],
            [remove]
        ],
        [[fn, prologue], 'stack-guard', [add, [cjmp, "rt_sb_stack_err"]], [remove]],
        [[fn, prologue], 'frame-above-i32', [add, [tail, "rt_sb_stack_err"]], [remove]],
        [[fn, prologue], 'sandbox-fuel', [add, [cjmp, "rt_sandbox_fuel_err"]], [remove]],
        [[fn, 'loop-header'], 'sandbox-fuel-frameless', [add, [cjmp, "rt_sandbox_fuel_err"]], [remove]],
        [[fn, 'loop-header'], 'sandbox-fuel-framed', [add, [call, "rt_sandbox_fuel_err"]], [remove]]
    ].

%% Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
%% `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
% -spec xav_x64_lower_edge_non_edges() -> list().
xav_x64_lower_edge_non_edges() ->
    [
        "rt_sigaction",
        "rt_",
        "rt_err_",
        "rt_arena_",
        "rt_fatal_str",
        "rt_prim_oob_val",
        "rt_map_get_str_range",
        "rt_ffi_memset",
        "rt_equal_bool",
        "rt_b_recv_stash_put",
        "rt_b_map_has_sym_raw",
        "rt_b_map_has_raw",
        "rt_b_map_has",
        "rt_b_map_get_sym_raw",
        "rt_b_map_get_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_b_map_get",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_mod",
        "rt_b_fx_div",
        "rt_b_fx_add",
        "rt_b_equal",
        "rt_w1d_strbuf_writable",
        "rt_w2s_jit_init_freeze",
        "rt_sha1_blocks_shani",
        "rt_alloc_slow",
        "rt_b_cons"
    ].

%% RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges.
% -spec xav_x64_lower_edge_data_syms() -> list().
xav_x64_lower_edge_data_syms() ->
    [
        "rt_has_fsgsbase",
        "rt_has_avx2_fma",
        "rt_has_f16c",
        "rt_has_sse41",
        "rt_has_avx512vl_dq",
        "rt_hash_seed"
    ].

%% True for a well-formed edge `(KIND CALLEE)` of the lowering edge table.
% local
% -spec xav_x64_edge_ok_p(any()) -> boolean().
xav_x64_edge_ok_p(E) ->
    ((is_list(E) andalso E =/= []) andalso
        (xav_list_len(E) =:= 2) andalso
        is_list(al_nth(1, E)) andalso
        ((al_car(E) =:= call) orelse
            (al_car(E) =:= tail) orelse
            (al_car(E) =:= cjmp) orelse
            (al_car(E) =:= addr))).

%% True when every element of `es` is a well-formed edge.
% local
% -spec xav_x64_edges_ok_p(any()) -> boolean().
xav_x64_edges_ok_p(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> true;
        false -> case al_truthy(xav_x64_edge_ok_p(al_car(Es))) of
            true -> xav_x64_edges_ok_p(al_cdr(Es));
            false -> nil
        end
    end.

%% First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed.
% -spec xav_x64_lower_edges_err(list()) -> string().
xav_x64_lower_edges_err(Rows) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> "";
        false ->
            R = al_car(Rows),
            case ((is_list(R) andalso R =/= []) andalso
                (xav_list_len(R) =:= 4) andalso
                (is_list(al_nth(0, R)) orelse al_pairp(al_nth(0, R))) andalso
                is_atom(al_nth(1, R)) andalso
                al_pairp(al_nth(2, R)) andalso
                (al_car(al_nth(2, R)) =:= add) andalso
                al_truthy(xav_x64_edges_ok_p(al_cdr(al_nth(2, R)))) andalso
                al_pairp(al_nth(3, R)) andalso
                (al_car(al_nth(3, R)) =:= remove) andalso
                al_truthy(xav_x64_edges_ok_p(al_cdr(al_nth(3, R)))) andalso
                (al_pairp(al_cdr(al_nth(2, R))) orelse al_pairp(al_cdr(al_nth(3, R))))) of
                true -> xav_x64_lower_edges_err(al_cdr(Rows));
                false -> ("malformed x86-64 lowering edge row: " ++ al_str(R))
            end
    end.

%% Callee names of every edge in `es` onto `acc`.
% local
xav_x64_edge_names(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false -> xav_x64_edge_names(al_cdr(Es), al_cons(al_nth(1, al_car(Es)), Acc))
    end.

%% Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan.
% -spec xav_x64_lower_edge_names(list(), any()) -> list().
xav_x64_lower_edge_names(Rows, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> append(Acc, xav_x64_lower_edge_non_edges(), xav_x64_lower_edge_data_syms());
        false ->
            xav_x64_lower_edge_names(
                al_cdr(Rows),
                xav_x64_edge_names(
                    al_cdr(al_nth(2, al_car(Rows))),
                    xav_x64_edge_names(al_cdr(al_nth(3, al_car(Rows))), Acc)
                )
            )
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

