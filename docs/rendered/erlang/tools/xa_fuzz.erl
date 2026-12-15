% [Alien pure view (erlang) | 162 fns, 0 structs | 46 effectful]
% effects: sys-exec=13, spawn=1
-module(alien_mod).
-export([xaf_is_ws/1, xaf_is_nl/1, xaf_scan_left_while/4, xaf_scan_right_while/4, xaf_trim_left/3, xaf_trim_right/3, xaf_trim/1, xaf_contains/2, xaf_trunc/2, xaf_path_join/2, xaf_executable_p/1, xaf_ms_since/1, xaf_parse_uint_loop/4, xaf_parse_uint/1, xaf_nth_list_or/3, xaf_nth_list/2, xaf_list_len_loop/2, xaf_list_len/1, xaf_filter_fix_vars/3, xaf_rng_next/1, xaf_rng_range/2, xaf_rng_pick_or/3, xaf_rng_pick/2, xaf_int_boundary_pool/0, xaf_small_int_pool/0, xaf_int_cmp_op/1, xaf_fx_cmp_op/1, xaf_int_bin_op/1, xaf_fx_bin_op/1, xaf_fx_bit_op/1, xaf_shift_amt_pool/0, xaf_gen_int_leaf/3, xaf_gen_int_expr/5, xaf_gen_int_prog/1, xaf_gen_ftree/2, xaf_gen_adt_prog/1, xaf_gen_o2_stress_prog_ex/2, xaf_gen_o2_stress_prog/1, xaf_adv_oob_pool/0, xaf_adv_bad_pool/0, xaf_adv_pick_one/2, xaf_adv_gen_list/3, xaf_gen_adv_prog/1, xaf_big_f64_mul_pool/0, xaf_small_coef_pool/0, xaf_str_key_pool_a/0, xaf_str_key_pool_b/0, xaf_str_key_pool_c/0, xaf_int_key_pool_a/0, xaf_int_key_pool_b/0, xaf_gen_jit_stress_prog/1, xaf_gen_wave2_prog/1, xaf_curated_cases/0, xaf_resolve_lean/1, xaf_run_cmd/2, xaf_format_lean_int/1, xaf_find_nl/3, xaf_allowed_axiom_p/1, xaf_check_axioms_csv/3, xaf_verify_oracle_axioms_loop/4, xaf_verify_lean_oracle/5, xaf_verify_air_eval_case/5, xaf_make_t_tokens/2, xaf_make_t_list_str/1, xaf_last_elem/1, xaf_find_fuzz_main/1, xaf_adv_expected_output/1, xaf_verify_pure_case/5, xaf_run_curated_loop/7, xaf_gen_by_mode/2, xaf_run_fuzz_loop/9, xaf_jit_t2_sample_p/1, xaf_gen_jit_batch_by_mode/2, xaf_gen_jit_batch_loop/6, xaf_jit_batch_driver_src/0, xaf_parse_batch_out_loop/8, xaf_diff_res_maps/5, xaf_wire_u32/1, xaf_wire_i64/1, xaf_wire_str/1, xaf_wire_fix/1, xaf_wire_dec_u32/2, xaf_wire_sbw_req/1, xaf_wire_dec_sbw_reply/1, xaf_verify_jit_t2_gc64k_loop/4, xaf_take_chunk/3, xaf_build_eval_chunk_src/4, xaf_parse_eval_chunk_out/8, xaf_run_jit_batch/4, xaf_min2/2, xaf_worker_cfg/14, xaf_exec_pool_job/3, xaf_job_meta/1, xaf_pool_worker_loop/3, xaf_pool_worker/16, xaf_spawn_pool_workers/5, xaf_dispatch_init/4, xaf_fail_queued/3, xaf_pool_loop/5, xaf_build_curated_jobs/8, xaf_build_fuzz_jobs/10, xaf_check_pool_cases/3, xaf_run_serial/5, xaf_run_parallel/6, xaf_print_help/0, xaf_last_slash/2, xaf_self_dir/0, xaf_default_path/2, xaf_fill_default/4, xaf_fill_defaults/1, xaf_default_cfg/0, xaf_parse_args_loop/2, xaf_rstrip_nl_loop/2, xaf_rstrip_nl/1, xaf_mktemp_dir/0, xaf_cleanup_and_exit/4, xa_cli_main/0]).
-export_type([xafz_str_list/0, xafz_var_entry/0, xafz_var_list/0, xafz_str_map/0, xafz_cfg/0, xafz_eval_case/0, xafz_eval_case_list/0, xafz_ok_str/0, xafz_ok_any/0, xafz_job_list/0, xafz_curated_case/0, xafz_curated_list/0, xafz_job_meta_t/0, xafz_worker_res/0, xafz_pool_res/0, xafz_pid_list/0, xafz_active_map/0, xafz_pool_res_map/0, xafz_byte_pred/0]).

%% List of string tokens (argument vectors, generator pools, variable names, lines).
-type xafz_str_list() :: list(string()).

%% In-scope generated variable binding paired with its fix61-safety flag.
-type xafz_var_entry() :: {string(), boolean()}.

%% Lexical environment of generated integer variables.
-type xafz_var_list() :: list(xafz_var_entry()).

%% Map from string case ID to formatted JIT output string.
-type xafz_str_map() :: #{string() => string()}.

%% Heterogeneous runtime configuration map for fuzz flags and helper binary paths.
-type xafz_cfg() :: #{string() => any()}.

%% Sampled JIT-batch case pairing case index with Alien source text.
-type xafz_eval_case() :: {integer(), string()}.

%% List of sampled JIT-batch cases to cross-check against alien-eval.
-type xafz_eval_case_list() :: list(xafz_eval_case()).

%% Success/failure status paired with a string payload (path or diagnostic message).
-type xafz_ok_str() :: {boolean(), string()}.

%% Success/failure status paired with an optional payload or diagnostic value.
-type xafz_ok_any() :: {boolean(), any()}.

%% List of actor pool job descriptors.
-type xafz_job_list() :: list(list()).

%% Curated self-test case descriptor #(mode name src).
-type xafz_curated_case() :: {integer(), string(), string()}.

%% List of curated self-test case descriptors.
-type xafz_curated_list() :: list(xafz_curated_case()).

%% Active-worker job metadata #(idx case-id).
-type xafz_job_meta_t() :: {integer(), string()}.

%% Settled worker result #(idx case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
-type xafz_worker_res() :: {integer(), string(), string() | nil, integer(), integer(), string()}.

%% Stored pool result #(case-id err-or-nil tier2-cnt jit-eval-cnt lean-out).
-type xafz_pool_res() :: {string(), string() | nil, integer(), integer(), string()}.

%% List of worker actor process IDs in the bounded parallel pool.
-type xafz_pid_list() :: list(pid()).

%% Map from worker actor PID to active job metadata.
-type xafz_active_map() :: #{pid() => xafz_job_meta_t()}.

%% Map from deterministic job index to settled worker result tuple.
-type xafz_pool_res_map() :: #{integer() => xafz_pool_res()}.

%% Pure predicate over an ASCII byte code for string scanning helpers.
-type xafz_byte_pred() :: fun((integer()) -> boolean()).

%% Thread the (seed vid) pair SV through one `xaf-gen-int-expr` call per name in NAMES (each at DEPTH over
%% VARS with FIX), binding every generated subexpression in order, then bind OUT to the final pair for BODY.
% @macro
xafz_m_gen_chain(Sv, Depth, Vars, Fix, Names, Out, Body) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> (['let'] ++ [[[al_car(Out), al_car(Sv)], [al_car(al_cdr(Out)), al_car(al_cdr(Sv))]]] ++ Body);
        false -> [bind, ['s#', 'v#', al_car(Names)], ['xaf-gen-int-expr', al_car(Sv), Depth, Vars, al_car(al_cdr(Sv)), Fix], (['xafz-m-gen-chain'] ++ [['s#', 'v#']] ++ [Depth] ++ [Vars] ++ [Fix] ++ [al_cdr(Names)] ++ [Out] ++ Body)]
    end.

%% Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
% -spec xaf_is_ws(integer()) -> boolean().
xaf_is_ws(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Check whether a byte code is an ASCII newline byte (LF or CR).
% -spec xaf_is_nl(integer()) -> boolean().
xaf_is_nl(Cc) ->
    ((Cc =:= 10) orelse (Cc =:= 13)).

%% Advance from idx up to n while ASCII bytes satisfy the given effect-polymorphic byte predicate.
% !caps: !e
% -spec xaf_scan_left_while(string(), integer(), integer(), fun((integer()) -> boolean())) -> integer().
xaf_scan_left_while(S, Idx, N, Pred) ->
    case (Idx >= N) of
        true -> N;
        false -> case al_truthy(Pred(al_at(S, Idx))) of
            true -> xaf_scan_left_while(S, al_wrap((Idx + 1)), N, Pred);
            false -> Idx
        end
    end.

%% Retreat from end down to lo while preceding ASCII bytes satisfy the given effect-polymorphic byte predicate.
% !caps: !e
% -spec xaf_scan_right_while(string(), integer(), integer(), fun((integer()) -> boolean())) -> integer().
xaf_scan_right_while(S, End, Lo, Pred) ->
    case (End =< Lo) of
        true -> Lo;
        false -> case al_truthy(Pred(al_at(S, al_wrap((End - 1))))) of
            true -> xaf_scan_right_while(S, al_wrap((End - 1)), Lo, Pred);
            false -> End
        end
    end.

%% Advance past leading ASCII whitespace to find the first non-blank index.
% -spec xaf_trim_left(string(), integer(), integer()) -> integer().
xaf_trim_left(S, Idx, N) ->
    xaf_scan_left_while(S, Idx, N, fun xaf_is_ws/1).

%% Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
% -spec xaf_trim_right(string(), integer(), integer()) -> integer().
xaf_trim_right(S, End, Lo) ->
    xaf_scan_right_while(S, End, Lo, fun xaf_is_ws/1).

%% Strip leading and trailing ASCII whitespace from captured tool output.
% -spec xaf_trim(string()) -> string().
xaf_trim(S) ->
    N = al_len(S),
    Lo = xaf_trim_left(S, 0, N),
    Hi = xaf_trim_right(S, N, Lo),
    case (Lo >= Hi) of
        true -> "";
        false -> al_sub(S, Lo, Hi)
    end.

%% Test whether a substring appears anywhere in a string (used for output/axiom checks).
% -spec xaf_contains(string(), string()) -> boolean().
xaf_contains(Hay, Needle) ->
    (string_find(Hay, Needle, 0) >= 0).

%% Truncate diagnostic output to a bounded prefix for compact failure reports.
% -spec xaf_trunc(string(), integer()) -> string().
xaf_trunc(S, Maxn) ->
    case (al_len(S) =< Maxn) of
        true -> S;
        false -> al_sub(S, 0, Maxn)
    end.

%% Join a directory and relative filename with a single slash separator.
% -spec xaf_path_join(string(), string()) -> string().
xaf_path_join(Dir, Name) ->
    N = al_len(Dir),
    case (N =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, al_wrap((N - 1))) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Check that a path is a regular file (S_IFREG) with at least one execute mode bit set, failing closed on stat errors.
% !caps: (!fs-ro !try)
% -spec xaf_executable_p(string()) -> boolean().
xaf_executable_p(Path) ->
    Sr = al_try(fun() -> sys_stat(Path) end),
    St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
        true -> al_at(Sr, 1);
        false -> nil
    end,
    ((not (St =:= nil orelse St =:= [])) andalso
        ((al_nth(2, St) band 61440) =:= 32768) andalso
        (not ((al_nth(2, St) band 73) =:= 0))).

%% Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
% !caps: !io
% -spec xaf_ms_since(any()) -> any().
xaf_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Tail-recursively parse unsigned base-10 ASCII digits in 61-bit fixnum range, returning nil on non-digits or overflow.
% -spec xaf_parse_uint_loop(string(), integer(), integer(), integer()) -> integer() | nil.
xaf_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> nil;
                        false -> xaf_parse_uint_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> nil
            end
    end.

%% Parse a non-empty unsigned 61-bit decimal integer string for CLI flags and batch counts.
% -spec xaf_parse_uint(string()) -> integer() | nil.
xaf_parse_uint(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> xaf_parse_uint_loop(S, 0, N, 0)
    end.

%% Return the element at a zero-based index in a list, or default if out of range.
% -spec xaf_nth_list_or(list(A), integer(), A) -> A.
xaf_nth_list_or(Xs, Idx, Default) ->
    case (Idx =< 0) of
        true -> al_list_head_or(Xs, Default);
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> Default;
            false -> xaf_nth_list_or(al_cdr(Xs), al_wrap((Idx - 1)), Default)
        end
    end.

%% Return the element at a zero-based index in a list, or nil if out of range.
% -spec xaf_nth_list(list(A), integer()) -> A | nil.
xaf_nth_list(Xs, Idx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (Idx =< 0) of
            true -> al_car(Xs);
            false -> xaf_nth_list(al_cdr(Xs), al_wrap((Idx - 1)))
        end
    end.

%% Tail-recursive accumulator helper counting elements in a list.
% -spec xaf_list_len_loop(list(A), integer()) -> integer().
xaf_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xaf_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)))
    end.

%% Compute the length of a list without deep call-stack growth.
% -spec xaf_list_len(list(A)) -> integer().
xaf_list_len(Xs) ->
    xaf_list_len_loop(Xs, 0).

%% Deduplicate shadowed variables and retain only fix61-safe bindings for Lean-compatible generation.
% -spec xaf_filter_fix_vars(xafz_var_list(), xafz_str_list(), xafz_var_list()) -> xafz_var_list().
xaf_filter_fix_vars(Vars, Seen, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Vars),
            Nm = al_car(Ent),
            case al_truthy(member(Nm, Seen)) of
                true -> xaf_filter_fix_vars(al_cdr(Vars), Seen, Acc);
                false ->
                    xaf_filter_fix_vars(
                        al_cdr(Vars),
                        al_cons(Nm, Seen),
                        case al_truthy(al_cdr(Ent)) of
                            true -> al_cons(Ent, Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Step the deterministic 32-bit Xorshift PRNG (seeding 0 to a nonzero default) and return state + 31-bit value.
% -spec xaf_rng_next(integer()) -> {integer(), integer()}.
xaf_rng_next(Seed) ->
    S0 = (Seed band 4294967295),
    S1 = case (S0 =:= 0) of
        true -> 2463534242;
        false -> S0
    end,
    X1 = ((S1 bxor al_wrap((S1 bsl 13))) band 4294967295),
    X2 = (X1 bxor (X1 bsr 17)),
    X3 = ((X2 bxor al_wrap((X2 bsl 5))) band 4294967295),
    {values, X3, (X3 band 2147483647)}.

%% Sample a uniform integer in [0, n) from the pure Xorshift32 PRNG stream.
% -spec xaf_rng_range(integer(), integer()) -> {integer(), integer()}.
xaf_rng_range(Seed, N) ->
    {values, S2, R} = xaf_rng_next(Seed),
    {values, S2, case (N =< 0) of
    true -> 0;
    false -> al_mod(R, N)
end}.

%% Select a random element from a list using the pure PRNG stream, returning default if empty.
% -spec xaf_rng_pick_or(integer(), list(A), A) -> {integer(), A}.
xaf_rng_pick_or(Seed, Xs, Default) ->
    N = xaf_list_len(Xs),
    {values, S2, Idx} = xaf_rng_range(Seed, N),
    {values, S2, xaf_nth_list_or(Xs, Idx, Default)}.

%% Select a random element from a list using the pure PRNG stream.
% -spec xaf_rng_pick(integer(), list(A)) -> {integer(), A | nil}.
xaf_rng_pick(Seed, Xs) ->
    N = xaf_list_len(Xs),
    {values, S2, Idx} = xaf_rng_range(Seed, N),
    {values, S2, xaf_nth_list(Xs, Idx)}.

%% Pool of integer literals emphasizing zero, small values, and signed 61-bit fixnum extremes.
% -spec xaf_int_boundary_pool() -> xafz_str_list().
xaf_int_boundary_pool() ->
    ["0", "1", "-1", "2", "-3", "7", "42", "1000", "1152921504606846975", "-1152921504606846976"].

%% Pool of small integer constants used for ADT leaves, struct fields, and stress parameters.
% -spec xaf_small_int_pool() -> xafz_str_list().
xaf_small_int_pool() ->
    ["0", "1", "-1", "2", "3", "5", "7", "11", "42", "100"].

%% Map an index to a generic arbitrary-precision integer comparison operator.
% -spec xaf_int_cmp_op(integer()) -> string().
xaf_int_cmp_op(Idx) ->
    xaf_nth_list_or(["<", "<=", ">", ">=", "="], Idx, "<").

%% Map an index to a fixnum-specialized comparison operator.
% -spec xaf_fx_cmp_op(integer()) -> string().
xaf_fx_cmp_op(Idx) ->
    xaf_nth_list_or(["fx<", "fx<=", "fx>", "fx>=", "fx="], Idx, "fx<").

%% Map an index to a generic arbitrary-precision integer binary arithmetic operator.
% -spec xaf_int_bin_op(integer()) -> string().
xaf_int_bin_op(Idx) ->
    xaf_nth_list_or(["+", "-", "*"], Idx, "+").

%% Map an index to a fixnum-specialized binary arithmetic operator.
% -spec xaf_fx_bin_op(integer()) -> string().
xaf_fx_bin_op(Idx) ->
    xaf_nth_list_or(["fx+", "fx-", "fx*"], Idx, "fx+").

%% Map an index to a fixnum-specialized bitwise operator.
% -spec xaf_fx_bit_op(integer()) -> string().
xaf_fx_bit_op(Idx) ->
    xaf_nth_list_or(["fxand", "fxor", "fxxor"], Idx, "fxand").

%% Pool of valid shift counts within [0, 63] for fixnum left/right shift testing.
% -spec xaf_shift_amt_pool() -> xafz_str_list().
xaf_shift_amt_pool() ->
    ["0", "1", "2", "3", "5", "7", "13", "31", "59"].

%% Generate an integer expression leaf, picking an in-scope variable 50% of the time or a boundary constant.
% -spec xaf_gen_int_leaf(integer(), xafz_var_list(), boolean()) -> {integer(), string()}.
xaf_gen_int_leaf(Seed, Vars, FixOnly) ->
    Pool = case al_truthy(FixOnly) of
        true -> xaf_filter_fix_vars(Vars, nil, nil);
        false -> Vars
    end,
    {values, S2, K} = xaf_rng_range(Seed, 4),
    case ((not (Pool =:= nil orelse Pool =:= [])) andalso (K < 2)) of
        true ->
            {values, S3, Ent} = xaf_rng_pick(S2, Pool),
            {values, S3, case (not (Ent =:= nil orelse Ent =:= [])) of
    true -> al_car(Ent);
    false -> "0"
end};
        false -> xaf_rng_pick_or(S2, xaf_int_boundary_pool(), "0")
    end.

%% Emit a binary `(op e1 e2)` node whose two operands are generated in order at depth-1, threading the PRNG
%% seed and fresh-variable counter exactly like a hand-written pair of `xaf-gen-int-expr` binds.
% local
% -spec xaf_m_gen_bin_node(integer(), integer(), xafz_var_list(), integer(), boolean(), string()) -> {integer(), integer(), string()}.
xaf_m_gen_bin_node(Seed, Depth, Vars, Vid, Fix, Op) ->
    {values, S1, V1, E1} = xaf_gen_int_expr(Seed, al_wrap((Depth - 1)), Vars, Vid, Fix),
    {values, S2, V2, E2} = xaf_gen_int_expr(S1, al_wrap((Depth - 1)), Vars, V1, Fix),
    {values, S2, V2, ("(" ++ Op ++ " " ++ E1 ++ " " ++ E2 ++ ")")}.

%% Note: xa_lean.aln xal-fix61-expr-p accepts constants, fix-marked vars,
%% fx* binary/unary ops, and (if ...) of fix61 exprs (never let/let*/cond/case inside fx args).
%% Recursively synthesize a random integer/fixnum S-expression with arithmetic, div/mod, bitwise, shifts, unary -, cond, case, let, and shadowing let*.
% -spec xaf_gen_int_expr(integer(), integer(), xafz_var_list(), integer(), boolean()) -> {integer(), integer(), string()}.
xaf_gen_int_expr(Seed, Depth, Vars, Vid, FixOnly) ->
    case (Depth =< 0) of
        true ->
            {values, S2, Leaf} = xaf_gen_int_leaf(Seed, Vars, FixOnly),
            {values, S2, Vid, Leaf};
        false ->
            {values, S2_1, Mode} = xaf_rng_range(
                Seed,
                case al_truthy(FixOnly) of
                    true -> 9;
                    false -> 13
                end
            ),
            case (Mode =:= 0) of
                true -> {values, S3, Leaf_1} = xaf_gen_int_leaf(S2_1, Vars, FixOnly),
                {values, S3, Vid, Leaf_1};
                false -> case ((Mode =:= 1) orelse (Mode =:= 2)) of
                    true -> {values, S3_1, OpIdx} = xaf_rng_range(S2_1, 3),
                    xaf_m_gen_bin_node(
                        S3_1,
                        Depth,
                        Vars,
                        Vid,
                        FixOnly,
                        case al_truthy(FixOnly) of
                            true -> xaf_fx_bin_op(OpIdx);
                            false -> xaf_int_bin_op(OpIdx)
                        end
                    );
                    false -> case (Mode =:= 3) of
                        true -> {values, S3_2, OpIdx_1} = xaf_rng_range(S2_1, 5),
                        Cop = case al_truthy(FixOnly) of
                            true -> xaf_fx_cmp_op(OpIdx_1);
                            false -> xaf_int_cmp_op(OpIdx_1)
                        end,
                        xafz_m_gen_chain(
                            S3_2(Vid),
                            al_wrap((Depth - 1)),
                            Vars,
                            FixOnly,
                            c1(c2, t1, t2),
                            s7(v5),
                            [{values, s7, v5, ("(if (" ++ Cop ++ " " ++ c1 ++ " " ++ c2 ++ ") " ++ t1 ++ " " ++ t2 ++ ")")}]
                        );
                        false -> case (Mode =:= 4) of
                            true -> {values, S3_3, OpIdx_2} = xaf_rng_range(S2_1, 3),
                            xaf_m_gen_bin_node(S3_3, Depth, Vars, Vid, true, xaf_fx_bin_op(OpIdx_2));
                            false -> case (Mode =:= 5) of
                                true -> {values, S3_4, OpIdx_3} = xaf_rng_range(S2_1, 3),
                                xaf_m_gen_bin_node(S3_4, Depth, Vars, Vid, true, xaf_fx_bit_op(OpIdx_3));
                                false -> case (Mode =:= 6) of
                                    true -> {values, S3_5, ShDir} = xaf_rng_range(S2_1, 2),
                                    {values, S4, DynR} = xaf_rng_range(S3_5, 2),
                                    Op = case (ShDir =:= 0) of
                                        true -> "fxshl";
                                        false -> "fxshr"
                                    end,
                                    {values, S5, V2, E1} = xaf_gen_int_expr(S4, al_wrap((Depth - 1)), Vars, Vid, true),
                                    case (DynR =:= 0) of
                                        true ->
                                            {values, S6, Amt} = xaf_rng_pick_or(S5, xaf_shift_amt_pool(), "0"),
                                            {values, S6, V2, ("(" ++ Op ++ " " ++ E1 ++ " " ++ Amt ++ ")")};
                                        false ->
                                            {values, S6_1, Leaf_2} = xaf_gen_int_leaf(S5, Vars, true),
                                            {values, S6_1, V2, ("(" ++ Op ++ " " ++ E1 ++ " (fxand " ++ Leaf_2 ++ " 63))")}
                                    end;
                                    false -> case (Mode =:= 7) of
                                        true -> {values, S3_6, DmR} = xaf_rng_range(S2_1, 2),
                                        Op_1 = case (DmR =:= 0) of
                                            true -> "fx/";
                                            false -> "fxmod"
                                        end,
                                        {values, S4_1, V2_1, E1_1} = xaf_gen_int_expr(S3_6, al_wrap((Depth - 1)), Vars, Vid, true),
                                        {values, S5_1, Dleaf} = xaf_gen_int_leaf(S4_1, Vars, true),
                                        {values, S5_1, V2_1, ("(" ++ Op_1 ++ " " ++ E1_1 ++ " (if (fx= " ++ Dleaf ++ " 0) 1 " ++ Dleaf ++ "))")};
                                        false -> case (Mode =:= 8) of
                                            true -> Op_2 = case al_truthy(FixOnly) of
                                                true -> "fx-";
                                                false -> "-"
                                            end,
                                            {values, S3_7, V2_2, E1_2} = xaf_gen_int_expr(S2_1, al_wrap((Depth - 1)), Vars, Vid, FixOnly),
                                            {values, S3_7, V2_2, ("(" ++ Op_2 ++ " " ++ E1_2 ++ ")")};
                                            false -> case (Mode =:= 9) of
                                                true -> Dn = ("v" ++ al_str(Vid)),
                                                Vid1 = al_wrap((Vid + 1)),
                                                {values, S3_8, DmR_1} = xaf_rng_range(S2_1, 2),
                                                Op_3 = case (DmR_1 =:= 0) of
                                                    true -> "/";
                                                    false -> "mod"
                                                end,
                                                {values, S4_2, V2_3, E1_3} = xaf_gen_int_expr(S3_8, al_wrap((Depth - 1)), Vars, Vid1, nil),
                                                {values, S5_2, V3, D1} = xaf_gen_int_expr(S4_2, al_wrap((Depth - 1)), Vars, V2_3, nil),
                                                {values, S5_2, V3, ("(let ((" ++ Dn ++ " " ++ D1 ++ ")) (if (= " ++ Dn ++ " 0) " ++ E1_3 ++ " (" ++ Op_3 ++ " " ++ E1_3 ++ " " ++ Dn ++ ")))")};
                                                false -> case (Mode =:= 10) of
                                                    true -> Cd = case (Depth > 1) of
                                                        true -> al_wrap((Depth - 2));
                                                        false -> 0
                                                    end,
                                                    {values, S3_9, Op1} = xaf_rng_range(S2_1, 5),
                                                    {values, S4_3, Op2} = xaf_rng_range(S3_9, 5),
                                                    xafz_m_gen_chain(
                                                        S4_3(Vid),
                                                        Cd,
                                                        Vars,
                                                        nil,
                                                        c1(c2, t1, c3, c4, t2, t3),
                                                        s11(v8),
                                                        [{values, s11, v8, ("(cond ((" ++ xaf_int_cmp_op(Op1) ++ " " ++ c1 ++ " " ++ c2 ++ ") " ++ t1 ++ ") " ++ "((" ++ xaf_int_cmp_op(Op2) ++ " " ++ c3 ++ " " ++ c4 ++ ") " ++ t2 ++ ") " ++ "(t " ++ t3 ++ "))")}]
                                                    );
                                                    false -> case (Mode =:= 11) of
                                                        true -> Cd_1 = case (Depth > 1) of
                                                            true -> al_wrap((Depth - 2));
                                                            false -> 0
                                                        end,
                                                        {values, S3_10, V2_4, Sc} = xaf_gen_int_expr(S2_1, Cd_1, Vars, Vid, true),
                                                        xafz_m_gen_chain(
                                                            S3_10(V2_4),
                                                            Cd_1,
                                                            Vars,
                                                            nil,
                                                            b0(b1, b2, b3),
                                                            s7(v6),
                                                            [{values, s7, v6, ("(case (fxand " ++ Sc ++ " 3) (0 " ++ b0 ++ ") (1 " ++ b1 ++ ") (2 " ++ b2 ++ ") (else " ++ b3 ++ "))")}]
                                                        );
                                                        false -> {values, S3_11, Kind} = xaf_rng_range(S2_1, 2),
                                                        case (Kind =:= 0) of
                                                            true ->
                                                                N1 = ("v" ++ al_str(Vid)),
                                                                N2 = ("v" ++ al_str(al_wrap((Vid + 1)))),
                                                                Vid2 = al_wrap((Vid + 2)),
                                                                {values, S4_4, F1r} = xaf_rng_range(S3_11, 2),
                                                                {values, S5_3, F2r} = xaf_rng_range(S4_4, 2),
                                                                F1 = (F1r =:= 0),
                                                                F2 = (F2r =:= 0),
                                                                {values, S6_2, V3_1, E1_4} = xaf_gen_int_expr(S5_3, al_wrap((Depth - 1)), Vars, Vid2, F1),
                                                                {values, S7, V4, E2} = xaf_gen_int_expr(S6_2, al_wrap((Depth - 1)), Vars, V3_1, F2),
                                                                Vars2 = [al_cons(N1, F1) | al_cons(al_cons(N2, F2), Vars)],
                                                                {values, S8, V5, Bd} = xaf_gen_int_expr(S7, al_wrap((Depth - 1)), Vars2, V4, nil),
                                                                {values, S8, V5, ("(let ((" ++ N1 ++ " " ++ E1_4 ++ ") (" ++ N2 ++ " " ++ E2 ++ ")) " ++ Bd ++ ")")};
                                                            false ->
                                                                N1_1 = ("v" ++ al_str(Vid)),
                                                                Vid1_1 = al_wrap((Vid + 1)),
                                                                {values, S4_5, ShR} = xaf_rng_range(S3_11, 3),
                                                                {values, S5_4, F1r_1} = xaf_rng_range(S4_5, 2),
                                                                {values, S6_3, F2r_1} = xaf_rng_range(S5_4, 2),
                                                                F1_1 = (F1r_1 =:= 0),
                                                                F2_1 = (F2r_1 =:= 0),
                                                                Shad = ((ShR =:= 0) andalso (not (Vars =:= nil orelse Vars =:= []))),
                                                                N2_1 = case al_truthy(Shad) of
                                                                    true -> al_car(al_car(Vars));
                                                                    false -> ("v" ++ al_str(Vid1_1))
                                                                end,
                                                                Vid2_1 = case al_truthy(Shad) of
                                                                    true -> Vid1_1;
                                                                    false -> al_wrap((Vid1_1 + 1))
                                                                end,
                                                                {values, S7_1, V3_2, E1_5} = xaf_gen_int_expr(S6_3, al_wrap((Depth - 1)), Vars, Vid2_1, F1_1),
                                                                Vars1 = al_cons(al_cons(N1_1, F1_1), Vars),
                                                                {values, S8_1, V4_1, E2_1} = xaf_gen_int_expr(S7_1, al_wrap((Depth - 1)), Vars1, V3_2, F2_1),
                                                                Vars2_1 = al_cons(al_cons(N2_1, F2_1), Vars1),
                                                                {values, S9, V5_1, Bd_1} = xaf_gen_int_expr(S8_1, al_wrap((Depth - 1)), Vars2_1, V4_1, nil),
                                                                {values, S9, V5_1, ("(let* ((" ++ N1_1 ++ " " ++ E1_5 ++ ") (" ++ N2_1 ++ " " ++ E2_1 ++ ")) " ++ Bd_1 ++ ")")}
                                                        end
                                                    end
                                                end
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

%% Synthesize a full typed integer/fixnum fuzz program (f-rec + f-help + fuzz-main) compatible with Lean 4 and AIR-eval oracles.
% -spec xaf_gen_int_prog(integer()) -> {integer(), string()}.
xaf_gen_int_prog(Seed) ->
    Hvars = [al_cons("a", true), al_cons("b", true)],
    {values, S1, Rk} = xaf_rng_pick_or(Seed, ["1", "2", "3", "5", "7"], "1"),
    {values, S2, RnRaw} = xaf_rng_range(S1, 8),
    {values, S3, RinitRaw} = xaf_rng_range(S2, 11),
    {values, S4, V1, Hbody} = xaf_gen_int_expr(S3, 2, Hvars, 0, nil),
    {values, S5, V2, Arg1} = xaf_gen_int_expr(S4, 2, nil, V1, true),
    {values, S6, V3, Arg2} = xaf_gen_int_expr(S5, 2, nil, V2, true),
    {values, S7, V4, Mbody} = xaf_gen_int_expr(S6, 3, nil, V3, nil),
    Rn = al_wrap((RnRaw + 1)),
    Src = string_join(
        [
            "(def f-rec ((n i64) (acc i64)) -> i64",
            ("  (if (fx<= n 0) acc (f-rec (fx- n 1) (fx+ acc (fx* n " ++ Rk ++ ")))))"),
            ("(def f-help ((a i64) (b i64)) " ++ Hbody ++ ")"),
            ("(def fuzz-main () (+ (f-help " ++ Arg1 ++ " " ++ Arg2 ++ ") (+ (f-rec " ++ al_str(Rn) ++ " " ++ al_str(RinitRaw) ++ ") " ++ Mbody ++ ")))")
        ],
        "\n"
    ),
    {values, S7, Src}.

%% Recursively synthesize a random FTree ADT literal up to the requested nesting depth.
% -spec xaf_gen_ftree(integer(), integer()) -> {integer(), string()}.
xaf_gen_ftree(Seed, Depth) ->
    case (Depth =< 0) of
        true ->
            {values, S2, Kind} = xaf_rng_range(Seed, 3),
            case (Kind =:= 0) of
                true -> {values, S2, "(FZero)"};
                false ->
                    {values, S3, C} = xaf_rng_pick_or(S2, xaf_small_int_pool(), "0"),
                    {values, S3, ("(FLeaf " ++ C ++ ")")}
            end;
        false ->
            {values, S2_1, Kind_1} = xaf_rng_range(Seed, 4),
            case (Kind_1 =:= 0) of
                true -> {values, S2_1, "(FZero)"};
                false -> case (Kind_1 =:= 1) of
                    true -> {values, S3_1, C_1} = xaf_rng_pick_or(S2_1, xaf_small_int_pool(), "0"),
                    {values, S3_1, ("(FLeaf " ++ C_1 ++ ")")};
                    false -> {values, S3_2, L} = xaf_gen_ftree(S2_1, al_wrap((Depth - 1))),
                    {values, S4, R} = xaf_gen_ftree(S3_2, al_wrap((Depth - 1))),
                    {values, S4, ("(FNode " ++ L ++ " " ++ R ++ ")")}
                end
            end
    end.

%% Synthesize an ADT/struct/nested-match fuzz program exercising FTree constructors, FPair updates, and wildcards.
% -spec xaf_gen_adt_prog(integer()) -> {integer(), string()}.
xaf_gen_adt_prog(Seed) ->
    {values, S2, W1} = xaf_rng_pick_or(Seed, xaf_small_int_pool(), "0"),
    {values, S3, W2} = xaf_rng_pick_or(S2, xaf_small_int_pool(), "0"),
    {values, S4, W3} = xaf_rng_pick_or(S3, xaf_small_int_pool(), "0"),
    {values, S5, W4} = xaf_rng_pick_or(S4, xaf_small_int_pool(), "0"),
    {values, S6, T1} = xaf_gen_ftree(S5, 3),
    {values, S7, T2} = xaf_gen_ftree(S6, 2),
    {values, S8, WildKind} = xaf_rng_range(S7, 2),
    {values, S9, UseUpdate} = xaf_rng_range(S8, 2),
    WildTok = case (WildKind =:= 0) of
        true -> "_";
        false -> "t"
    end,
    PExpr = case (UseUpdate =:= 0) of
        true -> ("(make-fpair " ++ W1 ++ " " ++ W2 ++ ")");
        false -> ("(fpair-with-a (make-fpair " ++ W1 ++ " " ++ W2 ++ ") " ++ W3 ++ ")")
    end,
    Src = string_join(
        [
            "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
            "(struct FPair (a i64) (b i64))",
            "(def eval-ft ((tr FTree)) -> i64",
            "  (match tr",
            ("    ((FZero) " ++ W1 ++ ")"),
            "    ((FLeaf v) v)",
            ("    ((FNode (FLeaf x) (FLeaf y)) (+ " ++ W2 ++ " (+ x y)))"),
            ("    ((FNode (FLeaf x) _) (+ " ++ W3 ++ " x))"),
            "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
            "(def mix-fp ((p FPair) (k i64)) -> i64",
            "  (+ (fpair-a p) (+ (fpair-b p) k)))",
            "(def nested-chk ((tr FTree)) -> i64",
            "  (match tr",
            ("    ((FNode (FNode (FLeaf a) _) _) (+ a " ++ W4 ++ "))"),
            "    ((FNode _ (FLeaf b)) b)",
            "    ((FLeaf v) v)",
            ("    (" ++ WildTok ++ " " ++ W1 ++ ")))"),
            "(def fuzz-main () -> i64",
            ("  (let* ((tr1 " ++ T1 ++ ")"),
            ("         (tr2 " ++ T2 ++ ")"),
            ("         (fp " ++ PExpr ++ "))"),
            "    (+ (eval-ft tr1) (+ (nested-chk tr2) (mix-fp fp (eval-ft tr2))))))"
        ],
        "\n"
    ),
    {values, S9, Src}.

%% Synthesize a -O2 stress program covering lexical shadowing, closure capture, FBIP vector loops, aliasing, real XMM/GPR LICM hoisting, and LICM hygiene bailout.
%% Avoids reserved __xa_licm_0 naming when generating programs destined for the JIT batch harness.
% -spec xaf_gen_o2_stress_prog_ex(integer(), boolean()) -> {integer(), string()}.
xaf_gen_o2_stress_prog_ex(Seed, ForJit) ->
    {values, S2, NRaw} = xaf_rng_range(Seed, 20),
    {values, S3, ItRaw} = xaf_rng_range(S2, 35),
    {values, S4, K1} = xaf_rng_pick_or(S3, xaf_small_int_pool(), "0"),
    {values, S5, K2} = xaf_rng_pick_or(S4, xaf_small_int_pool(), "0"),
    {values, S6, K3} = xaf_rng_pick_or(S5, xaf_small_int_pool(), "0"),
    {values, S7, LicmN} = xaf_rng_range(S6, 15),
    Vlen = al_wrap((8 + NRaw)),
    Iters = al_wrap((12 + ItRaw)),
    Ln = al_wrap((3 + LicmN)),
    GuardVar = case al_truthy(ForJit) of
        true -> "licm-tmp";
        false -> "__xa_licm_0"
    end,
    Src = string_join(
        [
            "(def- o2-let-shad ((x i64) (y i64) (z i64) g)",
            "  (let ((a (cons x y)) (fx+ g))",
            "    (fx+ (fx+ x y) (fx+ (car a) z))))",
            "(def- o2-let-clo ((x i64) (k i64))",
            "  (let* ((a (cons x k))",
            "         (f (let ((c (car a))) (lambda (u) (+ u c))))",
            "         (k (fx+ k 7)))",
            "    (list (funcall f k) (cdr a))))",
            "(def- o2-iv-loop ((i i64) (n i64) (v i64-vec) (m i64)) -> i64-vec",
            "  (if (fx>= i n) v",
            "    (o2-iv-loop (fx+ i 1) n (i64-vec-set v (fxmod i m) (fx+ i 1)) m)))",
            "(def- o2-fv-loop ((i i64) (n i64) (v f64-vec) (m i64)) -> f64-vec",
            "  (if (fx>= i n) v",
            "    (o2-fv-loop (fx+ i 1) n (f64-vec-set v (fxmod i m) (f64 (fx+ i 2))) m)))",
            "(def- o2-vv-loop ((i i64) (n i64) (v vec) (m i64)) -> vec",
            "  (if (fx>= i n) v",
            "    (o2-vv-loop (fx+ i 1) n (vec-set v (fxmod i m) (fx+ i 3)) m)))",
            "(def- o2-mk-f64-list ((n i64) (acc list)) -> list",
            "  (if (fx<= n 0) acc (o2-mk-f64-list (fx- n 1) (cons (f64 1) acc))))",
            "(def- o2-vec-sum ((v vec) (i i64) (n i64) (acc i64)) -> i64",
            "  (if (fx>= i n) acc (o2-vec-sum v (fx+ i 1) n (fx+ acc (vec-ref v i)))))",
            "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
            "  (if (fx<= n 0) (f64->int a)",
            "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
            "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
            "  (if (fx>= i n) acc",
            "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
            "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
            "  (if (fx<= n 0) (f64->int a)",
            ("    (let ((" ++ GuardVar ++ " (f64+ a (f64 1))))"),
            ("      (o2-licm-guard (f64+ (f64- (f64+ " ++ GuardVar ++ " " ++ GuardVar ++ ") a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))"),
            "(def fuzz-main ()",
            ("  (let* ((sh (o2-let-shad " ++ K1 ++ " " ++ K2 ++ " " ++ K3 ++ " (lambda (u v) (+ u (* v 2)))))"),
            ("         (cl (o2-let-clo " ++ K1 ++ " " ++ K2 ++ "))"),
            ("         (iv0 (i64-vec-make " ++ al_str(Vlen) ++ " 5))"),
            ("         (iv1 (o2-iv-loop 0 " ++ al_str(Iters) ++ " iv0 " ++ al_str(Vlen) ++ "))"),
            ("         (fv0 (f64-vec-from-list (o2-mk-f64-list " ++ al_str(Vlen) ++ " nil)))"),
            ("         (fv1 (o2-fv-loop 0 " ++ al_str(Iters) ++ " fv0 " ++ al_str(Vlen) ++ "))"),
            "         (vv0 (vec 0 0 0 0 0 0 0 0))",
            ("         (vv1 (o2-vv-loop 0 " ++ al_str(Iters) ++ " vv0 8))"),
            "         (al0 (i64-vec-make 4 7))",
            "         (al1 (o2-iv-loop 0 4 al0 4))",
            ("         (lh (o2-licm-hoist (f64 0) (f64 " ++ K1 ++ ") (f64 " ++ K2 ++ ") " ++ al_str(Ln) ++ "))"),
            ("         (lg (o2-licm-gpr 0 " ++ al_str(Ln) ++ " " ++ K3 ++ " iv1 0))"),
            ("         (lgr (o2-licm-guard (f64 0) (f64 " ++ K1 ++ ") (f64 " ++ K2 ++ ") " ++ al_str(Ln) ++ ")))"),
            "    (list sh cl (i64-vec-sum iv1) (f64->int (f64-vec-sum fv1))",
            "          (o2-vec-sum vv1 0 8 0) (i64-vec-ref al0 0) (i64-vec-ref al1 0) lh lg lgr)))"
        ],
        "\n"
    ),
    {values, S7, Src}.

%% Synthesize the default AOT -O2 stress program (including __xa_licm_0 collision testing).
% -spec xaf_gen_o2_stress_prog(integer()) -> {integer(), string()}.
xaf_gen_o2_stress_prog(Seed) ->
    xaf_gen_o2_stress_prog_ex(Seed, nil).

%% Pool of out-of-bounds and fixnum-extreme indices for adversarial bounds-check fuzzing.
% -spec xaf_adv_oob_pool() -> xafz_str_list().
xaf_adv_oob_pool() ->
    ["1000", "-1000", "99", "-99", "1152921504606846975", "-1152921504606846976"].

%% Pool of ill-typed runtime values used to provoke dynamic type-tag errors under xa-try.
% -spec xaf_adv_bad_pool() -> xafz_str_list().
xaf_adv_bad_pool() ->
    ["0", "nil", "t", "(vec 1 2)", "'(1 2)", "(f64 1)"].

%% Synthesize one adversarial xa-try check probing OOB indexing or wrong-type string/vector operations.
% -spec xaf_adv_pick_one(integer(), integer()) -> {integer(), string()}.
xaf_adv_pick_one(Seed, Idx) ->
    {values, S2, Oob} = xaf_rng_pick_or(Seed, xaf_adv_oob_pool(), "1000"),
    {values, S3, Bad} = xaf_rng_pick_or(S2, xaf_adv_bad_pool(), "0"),
    {values, S4, Kind} = xaf_rng_range(S3, 14),
    Expr = case Kind of
        0 -> ("(adv-err-p (xa-try (lambda () (string-ref \"a\" " ++ Oob ++ "))))");
        1 -> ("(adv-err-p (xa-try (lambda () (char-code-at \"abc\" " ++ Oob ++ "))))");
        2 -> ("(adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) " ++ Oob ++ "))))");
        3 -> ("(adv-err-p (xa-try (lambda () (i64-vec-ref (i64-vec-make 2 7) " ++ Oob ++ "))))");
        4 -> ("(adv-err-p (xa-try (lambda () (f64-vec-ref (f64-vec-from-list (list (f64 1) (f64 1))) " ++ Oob ++ "))))");
        5 -> ("(stringp (substring \"abc\" " ++ Oob ++ " 2))");
        6 -> ("(adv-err-p (xa-try (lambda () (string-ref (adv-dyn " ++ Bad ++ ") 0))))");
        7 -> ("(adv-err-p (xa-try (lambda () (substring (adv-dyn " ++ Bad ++ ") 0 1))))");
        8 -> ("(adv-err-p (xa-try (lambda () (string-length (adv-dyn " ++ Bad ++ ")))))");
        9 -> ("(adv-err-p (xa-try (lambda () (char-code (adv-dyn " ++ Bad ++ ")))))");
        10 -> ("(adv-err-p (xa-try (lambda () (string-downcase (adv-dyn " ++ Bad ++ ")))))");
        11 -> ("(adv-err-p (xa-try (lambda () (string-append (adv-dyn " ++ Bad ++ ") \"x\"))))");
        12 -> ("(adv-err-p (xa-try (lambda () (string-eq-at (adv-dyn " ++ Bad ++ ") 0 \"a\"))))");
        _ -> ("(adv-err-p (xa-try (lambda () (string-find (adv-dyn " ++ Bad ++ ") \"a\" 0))))")
    end,
    {values, S4, Expr}.

%% Generate a list of k adversarial safety check expressions for a single fuzz program.
% -spec xaf_adv_gen_list(integer(), integer(), xafz_str_list()) -> {integer(), xafz_str_list()}.
xaf_adv_gen_list(Seed, K, Acc) ->
    case (K =< 0) of
        true -> {values, Seed, lists:reverse(Acc)};
        false ->
            {values, S2, E} = xaf_adv_pick_one(Seed, K),
            xaf_adv_gen_list(S2, al_wrap((K - 1)), al_cons(E, Acc))
    end.

%% Synthesize a !try adversarial safety program pairing mandatory core probes with randomized OOB/type checks.
% -spec xaf_gen_adv_prog(integer()) -> {integer(), string()}.
xaf_gen_adv_prog(Seed) ->
    {values, S2, Checks} = xaf_adv_gen_list(Seed, 7, nil),
    AllChks = ["(adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))" | ["(adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))" | ["(adv-err-p (xa-try (lambda () (symbol-to-string (adv-dyn 0)))))" | al_cons("(adv-err-p (xa-try (lambda () (string-to-number (adv-dyn 0)))))", Checks)]]],
    Src = string_join(
        [
            "(def adv-dyn (x) x)",
            "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
            "(def fuzz-main () !try",
            ("  (list " ++ string_join(AllChks, " ") ++ "))")
        ],
        "\n"
    ),
    {values, S2, Src}.

%% Pool of large f64 factors whose product overflows fixnum into BigInt during f64->int conversion.
% -spec xaf_big_f64_mul_pool() -> xafz_str_list().
xaf_big_f64_mul_pool() ->
    ["1500000000", "2000000000", "2500000000", "3000000000", "4000000000", "-2000000000", "-3000000000"].

%% Pool of small prime multipliers for closure and multi-value stress expressions.
% -spec xaf_small_coef_pool() -> xafz_str_list().
xaf_small_coef_pool() ->
    ["2", "3", "5", "7", "11"].

%% First disjoint pool of string keys for HAMT map put/get/del stress.
% -spec xaf_str_key_pool_a() -> xafz_str_list().
xaf_str_key_pool_a() ->
    ["\"ka\"", "\"alpha\"", "\"k0\"", "\"red\""].

%% Second disjoint pool of string keys for HAMT map put/get/del stress.
% -spec xaf_str_key_pool_b() -> xafz_str_list().
xaf_str_key_pool_b() ->
    ["\"kb\"", "\"beta\"", "\"k1\"", "\"blue\""].

%% Third disjoint pool of string keys for HAMT map put/get/del stress.
% -spec xaf_str_key_pool_c() -> xafz_str_list().
xaf_str_key_pool_c() ->
    ["\"kc\"", "\"gamma\"", "\"k2\"", "\"green\""].

%% First disjoint pool of integer keys for HAMT map put/get/del stress.
% -spec xaf_int_key_pool_a() -> xafz_str_list().
xaf_int_key_pool_a() ->
    ["-7", "-3", "101", "505"].

%% Second disjoint pool of integer keys for HAMT map put/get/del stress.
% -spec xaf_int_key_pool_b() -> xafz_str_list().
xaf_int_key_pool_b() ->
    ["77", "202", "999", "-42"].

%% Synthesize a comprehensive stress program targeting builtin shadowing, closures, multi-values, HAMT maps, f64->int BigInt, and GC64K TCO.
% -spec xaf_gen_jit_stress_prog(integer()) -> {integer(), string()}.
xaf_gen_jit_stress_prog(Seed) ->
    {values, S1, K1} = xaf_rng_pick_or(Seed, xaf_small_int_pool(), "0"),
    {values, S2, K2} = xaf_rng_pick_or(S1, xaf_small_int_pool(), "0"),
    {values, S3, K3} = xaf_rng_pick_or(S2, xaf_small_int_pool(), "0"),
    {values, S4, C1} = xaf_rng_pick_or(S3, xaf_small_coef_pool(), "2"),
    {values, S5, C2} = xaf_rng_pick_or(S4, xaf_small_coef_pool(), "2"),
    {values, S6, C3} = xaf_rng_pick_or(S5, xaf_small_coef_pool(), "2"),
    {values, S7, Sk1} = xaf_rng_pick_or(S6, xaf_str_key_pool_a(), "\"ka\""),
    {values, S8, Sk2} = xaf_rng_pick_or(S7, xaf_str_key_pool_b(), "\"kb\""),
    {values, S9, Sk3} = xaf_rng_pick_or(S8, xaf_str_key_pool_c(), "\"kc\""),
    {values, S10, Ik1} = xaf_rng_pick_or(S9, xaf_int_key_pool_a(), "-7"),
    {values, S11, Ik2} = xaf_rng_pick_or(S10, xaf_int_key_pool_b(), "77"),
    {values, S12, BigMul} = xaf_rng_pick_or(S11, xaf_big_f64_mul_pool(), "1500000000"),
    {values, S13, MvRaw} = xaf_rng_range(S12, 12),
    {values, S14, ItRaw} = xaf_rng_range(S13, 141),
    {values, S15, TopShKind} = xaf_rng_range(S14, 2),
    {values, S16, BiShKind} = xaf_rng_range(S15, 2),
    MvN = al_wrap((4 + MvRaw)),
    TcoIters = al_wrap((120 + ItRaw)),
    TopShDef = case (TopShKind =:= 0) of
        true -> "(def i64-vec-len (x) (cat \"sh:\" (str x)))";
        false -> "(def i64-vec-len (x) (list \"sh\" x (+ x 1)))"
    end,
    BiClo = case (BiShKind =:= 0) of
        true -> ("(lambda (v) (cat \"v:\" (str (+ (* v " ++ C1 ++ ") " ++ C2 ++ "))))");
        false -> ("(lambda (v) (+ (* v " ++ C1 ++ ") " ++ C2 ++ "))")
    end,
    Src = string_join(
        [
            TopShDef,
            ("(def error (x) (if (numberp x) (+ x " ++ K1 ++ ") 0))"),
            "(def- f-id (v) v)",
            "(def f-typed-id ((n int)) -> int n)",
            "(def f-shad-bi (vec-len x) (vec-len x))",
            "(def f-shad-fx (fx+ x y) (fx+ x y))",
            "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
            "(def- f-mv2 ((a i64) (b i64))",
            "  (values (+ a b) (- a b)))",
            "(def- f-mv3 ((n i64) (s i64) (p i64))",
            "  (if (fx<= n 0)",
            "    (values s p (+ s p))",
            ("    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n " ++ C2 ++ ")))))"),
            "(def- f-mk-clo ((base i64) (mult i64))",
            "  (let ((tag (cons base mult)))",
            "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
            "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
            "  (if (fx>= i n)",
            "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
            "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
            "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
            "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
            "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
            "(def fuzz-main ()",
            ("  (bind (mv-a mv-b) (f-mv2 " ++ K1 ++ " " ++ K2 ++ ")"),
            ("    (bind (mv-s mv-p mv-t) (f-mv3 " ++ al_str(MvN) ++ " mv-a mv-b)"),
            ("      (let* ((sh-top (f-id (i64-vec-len " ++ K2 ++ ")))"),
            ("             (sh-err (if nil \"dead\" (error " ++ K3 ++ ")))"),
            ("             (sh-bi (f-shad-bi " ++ BiClo ++ " " ++ K1 ++ "))"),
            ("             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v " ++ C3 ++ "))) " ++ K2 ++ " " ++ K3 ++ "))"),
            ("             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id " ++ K2 ++ ")))"),
            ("             (clo (f-mk-clo " ++ K1 ++ " " ++ C2 ++ "))"),
            ("             (fc1 (funcall clo " ++ K2 ++ " " ++ K3 ++ "))"),
            ("             (fc2 (apply clo (list " ++ K3 ++ " " ++ K1 ++ ")))"),
            ("             (m0 (map " ++ Sk1 ++ " " ++ K1 ++ " " ++ Ik1 ++ " " ++ K2 ++ "))"),
            ("             (m1 (put (put m0 " ++ Sk2 ++ " " ++ K3 ++ ") " ++ Ik2 ++ " (+ " ++ K1 ++ " " ++ K2 ++ ")))"),
            ("             (m2 (del m1 " ++ Sk1 ++ "))"),
            ("             (m3 (put (del m2 " ++ Ik1 ++ ") " ++ Sk3 ++ " (+ " ++ K2 ++ " " ++ K3 ++ ")))"),
            ("             (m-res (list (get m0 " ++ Sk1 ++ ") (has m2 " ++ Sk1 ++ ") (has m1 " ++ Sk1 ++ ")"),
            ("                          (get m3 " ++ Sk2 ++ ") (get m3 " ++ Sk3 ++ ") (has m3 " ++ Ik1 ++ ")"),
            ("                          (get m3 " ++ Ik2 ++ ") (len m3)))"),
            ("             (fi-sm (f64->int (f64+ (f64 " ++ K1 ++ ") (f64* (f64 " ++ K2 ++ ") (f64 " ++ C3 ++ ")))))"),
            ("             (ii-sm (int (f64- (f64 " ++ K3 ++ ") (f64 " ++ K1 ++ "))))"),
            ("             (fb-big (f64* (f64 1000000000) (f64 " ++ BigMul ++ ")))"),
            "             (bi1 (f64->int fb-big))",
            "             (bi2 (int fb-big))",
            ("             (bi-res (list bi1 (+ bi1 " ++ K1 ++ ") bi2 (- bi2 " ++ K2 ++ ") (+ bi1 bi2)))"),
            ("             (tco-res (f-gc-tco 0 " ++ al_str(TcoIters) ++ " nil (vec 0 0 0 0) (map) 0)))"),
            "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
            "              (list mv-a mv-b mv-s mv-p mv-t)",
            "              (list fc1 fc2) m-res",
            "              (list fi-sm ii-sm) bi-res tco-res)))))"
        ],
        "\n"
    ),
    {values, S16, Src}.

%% Synthesize a randomized Wave-2 fuzz program covering module/import, generic data/struct, !unique, contracts, match :when/or, defmacro, packed vectors, f64 NaN/Inf, catch-return, and !actors.
% -spec xaf_gen_wave2_prog(integer()) -> {integer(), string()}.
xaf_gen_wave2_prog(Seed) ->
    {values, S1, K1Raw} = xaf_rng_range(Seed, 25),
    {values, S2, K2Raw} = xaf_rng_range(S1, 20),
    {values, S3, BvRaw} = xaf_rng_range(S2, 30),
    {values, S4, ThRaw} = xaf_rng_range(S3, 20),
    {values, S5, Bkind} = xaf_rng_range(S4, 3),
    {values, S6, Cr1Raw} = xaf_rng_range(S5, 12),
    {values, S7, Cr2Raw} = xaf_rng_range(S6, 12),
    {values, S8, ActRaw} = xaf_rng_range(S7, 50),
    {values, S9, U8Raw} = xaf_rng_range(S8, 100),
    {values, S10, I32Raw} = xaf_rng_range(S9, 25),
    {values, S11, F32Raw} = xaf_rng_range(S10, 5),
    K1 = al_wrap((K1Raw + 1)),
    K2 = al_wrap((K2Raw + 1)),
    Bv = al_wrap((BvRaw + 1)),
    Th = al_wrap((ThRaw + 1)),
    BoxExpr = case Bkind of
        0 -> "(WEmpty)";
        1 -> ("(WFull " ++ al_str(Bv) ++ ")");
        _ -> ("(WAlt " ++ al_str(Bv) ++ ")")
    end,
    ActV = al_wrap((ActRaw + 1)),
    I32V = al_wrap((I32Raw - 10)),
    F32V = al_wrap((F32Raw + 1)),
    Src = string_join(
        [
            "(module w2m",
            "  (export add-k mk-pair)",
            "  (def add-k ((x i64) (k i64)) -> i64",
            "    (requires (>= k 0))",
            "    (ensures (>= result x))",
            "    (+ x k))",
            "  (def mk-pair ((v i64)) -> (list i64)",
            "    (list v (+ v 1))))",
            "(import w2m :as wm)",
            "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
            "(struct (WPair a b) (fst a) (snd b))",
            "(defmacro w2-twice (x)",
            "  `(let ((g# ,x)) (+ g# g#)))",
            "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
            "  (if (fx>= i n) v",
            "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
            "      (w2-uniq-sum v2 (fx+ i 1) n))))",
            "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
            "  (vec-set v 0 (+ (vec-ref v 0) d)))",
            "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
            "  (match b",
            "    ((WEmpty) -1)",
            "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
            "    ((or (WFull x) (WAlt x)) x)))",
            "(def w2-catch ((n i64)) -> i64",
            "  (catch-return",
            "    (if (> n 5) (return-val (* n 3)) nil)",
            "    (+ n 1)))",
            "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
            "  (send parent (+ x 100)))",
            "(def fuzz-main () !actors",
            ("  (let* ((m1 (wm/add-k " ++ al_str(K1) ++ " " ++ al_str(K2) ++ "))"),
            ("         (m2 (car (wm/mk-pair " ++ al_str(K1) ++ ")))"),
            ("         (p (make-wpair " ++ al_str(K1) ++ " " ++ al_str(K2) ++ "))"),
            ("         (mg1 (w2-match-guard " ++ BoxExpr ++ " " ++ al_str(Th) ++ "))"),
            ("         (mg2 (w2-match-guard (WAlt " ++ al_str(al_wrap((Th + 5))) ++ ") " ++ al_str(Th) ++ "))"),
            ("         (mc (w2-twice " ++ al_str(K2) ++ "))"),
            "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
            "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
            ("         ((pv0 (!vec i64)) (vec " ++ al_str(K1) ++ " " ++ al_str(K2) ++ "))"),
            ("         ((pv1 (!vec i64)) (w2-uniq-bump pv0 " ++ al_str(K2) ++ "))"),
            ("         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 " ++ al_str(F32V) ++ ")))"),
            ("         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 " ++ al_str(I32V) ++ "))"),
            ("         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 " ++ al_str(U8Raw) ++ "))"),
            "         (inf (f64/ (f64 1) (f64 0)))",
            "         (ninf (f64/ (f64 -1) (f64 0)))",
            "         (nan (f64/ (f64 0) (f64 0)))",
            "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
            "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
            ("         (cr (list (w2-catch " ++ al_str(Cr1Raw) ++ ") (w2-catch " ++ al_str(Cr2Raw) ++ ")))"),
            ("         (w (spawn w2-act-worker (list (self) " ++ al_str(ActV) ++ ")))"),
            "         (ar (recv)))",
            "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mc",
            "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
            "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
        ],
        "\n"
    ),
    {values, S11, Src}.

%% Return curated regression cases 0-3 covering fixnum/BigInt boundaries, ADTs/structs, -O2 stress, and safety traps.
% local
% -spec xaf_curated_cases_core() -> xafz_curated_list().
xaf_curated_cases_core() ->
    [
        al_vec([
            0,
            "curated-int-boundary",
            string_join(
                [
                    "(def f-help ((a i64) (b i64)) -> i64",
                    "  (if (fx< a b) (fx+ a 1) (fx- b 1)))",
                    "(def fuzz-main ()",
                    "  (let* ((x 1152921504606846975)",
                    "         (y (- 0 1152921504606846976))",
                    "         (z (fx+ x 1)))",
                    "    (+ (+ x y) (+ z (f-help x 0)))))"
                ],
                "\n"
            )
        ]),
        al_vec([
            1,
            "curated-adt-struct",
            string_join(
                [
                    "(data FTree (FZero) (FLeaf (v i64)) (FNode (l FTree) (r FTree)))",
                    "(struct FPair (a i64) (b i64))",
                    "(def eval-ft ((tr FTree)) -> i64",
                    "  (match tr",
                    "    ((FZero) 0)",
                    "    ((FLeaf v) v)",
                    "    ((FNode (FLeaf x) (FLeaf y)) (+ x y))",
                    "    ((FNode l r) (+ (eval-ft l) (eval-ft r)))))",
                    "(def fuzz-main () -> i64",
                    "  (let ((p (fpair-with-a (make-fpair 10 20) 30))",
                    "        (tr (FNode (FLeaf 7) (FNode (FLeaf 8) (FZero)))))",
                    "    (match tr",
                    "      ((FNode (FLeaf a) (FNode (FLeaf b) _)) (+ (+ a b) (+ (fpair-a p) (fpair-b p))))",
                    "      (t (eval-ft tr)))))"
                ],
                "\n"
            )
        ]),
        al_vec([
            2,
            "curated-o2-stress",
            string_join(
                [
                    "(def- o2-shad ((x i64) (y i64) (z i64) g)",
                    "  (let ((a (cons x y)) (fx+ g))",
                    "    (fx+ (fx+ x y) (fx+ (car a) z))))",
                    "(def- o2-iv ((i i64) (n i64) (v i64-vec)) -> i64-vec",
                    "  (if (fx>= i n) v (o2-iv (fx+ i 1) n (i64-vec-set v i (fx* i 2)))))",
                    "(def- o2-licm-hoist ((a f64) (b f64) (c f64) (n i64)) -> i64",
                    "  (if (fx<= n 0) (f64->int a)",
                    "    (o2-licm-hoist (f64+ a (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1))))",
                    "(def- o2-licm-gpr ((i i64) (n i64) (k i64) (v i64-vec) (acc i64)) -> i64",
                    "  (if (fx>= i n) acc",
                    "    (o2-licm-gpr (fx+ i 1) n k v (fx+ acc (fx+ (fx* k 7) (i64-vec-len v))))))",
                    "(def- o2-licm-guard ((a f64) (b f64) (c f64) (n i64)) -> i64",
                    "  (if (fx<= n 0) (f64->int a)",
                    "    (let ((__xa_licm_0 (f64+ a (f64 1))))",
                    "      (o2-licm-guard (f64+ (f64- (f64+ __xa_licm_0 __xa_licm_0) a) (f64+ (f64+ b b) (f64* c (f64 2)))) b c (fx- n 1)))))",
                    "(def fuzz-main ()",
                    "  (let ((v (o2-iv 0 10 (i64-vec-make 10 0))))",
                    "    (list (o2-shad 3 4 5 (lambda (u v) (+ u (* v 2)))) (i64-vec-sum v)",
                    "          (o2-licm-hoist (f64 0) (f64 3) (f64 5) 4)",
                    "          (o2-licm-gpr 0 6 3 v 0)",
                    "          (o2-licm-guard (f64 0) (f64 3) (f64 5) 4))))"
                ],
                "\n"
            )
        ]),
        al_vec([
            3,
            "curated-adv-safety",
            string_join(
                [
                    "(def adv-dyn (x) x)",
                    "(def adv-err-p (r) (and (vecp r) (eq (at r 0) 'err)))",
                    "(def fuzz-main () !try",
                    "  (list",
                    "    (adv-err-p (xa-try (lambda () (string-ref \"a\" 1000))))",
                    "    (adv-err-p (xa-try (lambda () (string-ref \"a\" -1000))))",
                    "    (adv-err-p (xa-try (lambda () (string-ref (adv-dyn 0) 0))))",
                    "    (adv-err-p (xa-try (lambda () (string-length (adv-dyn 0)))))",
                    "    (adv-err-p (xa-try (lambda () (char-code (adv-dyn 0)))))",
                    "    (adv-err-p (xa-try (lambda () (substring (adv-dyn 0) 0 1))))",
                    "    (adv-err-p (xa-try (lambda () (char-code-at \"abc\" 99))))",
                    "    (adv-err-p (xa-try (lambda () (vec-ref (vec 1 2) 9))))))"
                ],
                "\n"
            )
        ])
    ].

%% Return curated regression case 4 covering closures, builtin shadowing, HAMT maps, multi-value returns, and GC64K TCO.
% local
% -spec xaf_curated_cases_jit() -> xafz_curated_list().
xaf_curated_cases_jit() ->
    [
        al_vec([
            4,
            "curated-jit-shadow-hamt-mv",
            string_join(
                [
                    "(def i64-vec-len (x) (cat \"sh:\" (str x)))",
                    "(def error (x) (if (numberp x) (+ x 11) 0))",
                    "(def- f-id (v) v)",
                    "(def f-typed-id ((n int)) -> int n)",
                    "(def f-shad-bi (vec-len x) (vec-len x))",
                    "(def f-shad-fx (fx+ x y) (fx+ x y))",
                    "(def f-shad-fx2 (fx+ x) (progn (fx+ x \"ok\") x))",
                    "(def- f-mv2 ((a i64) (b i64)) (values (+ a b) (- a b)))",
                    "(def- f-mv3 ((n i64) (s i64) (p i64))",
                    "  (if (fx<= n 0) (values s p (+ s p))",
                    "    (f-mv3 (fx- n 1) (+ s n) (+ p (fx* n 3)))))",
                    "(def- f-mk-clo ((base i64) (mult i64))",
                    "  (let ((tag (cons base mult)))",
                    "    (lambda (u v) (+ (* (+ u (car tag)) (cdr tag)) v))))",
                    "(def- f-gc-tco ((i i64) (n i64) (lacc list) (vacc vec) (macc map) (sacc i64))",
                    "  (if (fx>= i n)",
                    "    (list sacc (len lacc) (vec-ref vacc 0) (vec-ref vacc 3) (len macc))",
                    "    (let* ((nv (vec i (fx+ i 1) (fx+ i 2) (fx+ i 3) (fx+ i 4) (fx+ i 5)))",
                    "           (nl (cons (fx+ i (vec-ref nv 2)) lacc))",
                    "           (nm (put macc (fxmod i 16) (vec-ref nv 1))))",
                    "      (f-gc-tco (fx+ i 1) n nl nv nm (fx+ sacc (vec-ref nv 4))))))",
                    "(def fuzz-main ()",
                    "  (bind (mv-a mv-b) (f-mv2 17 5)",
                    "    (bind (mv-s mv-p mv-t) (f-mv3 10 mv-a mv-b)",
                    "      (let* ((sh-top (f-id (i64-vec-len 42)))",
                    "             (sh-err (if nil \"dead\" (error 9)))",
                    "             (sh-bi (f-shad-bi (lambda (v) (cat \"v:\" (str (+ v 5)))) 7))",
                    "             (sh-fx (f-shad-fx (lambda (u v) (+ u (* v 3))) 4 6))",
                    "             (sh-fx2 (f-shad-fx2 (lambda (u s) s) (f-typed-id 7)))",
                    "             (clo (f-mk-clo 10 3))",
                    "             (fc1 (funcall clo 4 5))",
                    "             (fc2 (apply clo (list 6 7)))",
                    "             (m0 (map \"alpha\" 10 -7 20))",
                    "             (m1 (put (put m0 \"beta\" 30) 202 40))",
                    "             (m2 (del m1 \"alpha\"))",
                    "             (m3 (put (del m2 -7) \"gamma\" 50))",
                    "             (m-res (list (get m0 \"alpha\") (has m2 \"alpha\") (has m1 \"alpha\")",
                    "                          (get m3 \"beta\") (get m3 \"gamma\") (has m3 -7)",
                    "                          (get m3 202) (len m3)))",
                    "             (fi-sm (f64->int (f64+ (f64 7) (f64* (f64 11) (f64 3)))))",
                    "             (ii-sm (int (f64- (f64 42) (f64 17))))",
                    "             (fb-big (f64* (f64 1000000000) (f64 2000000000)))",
                    "             (bi1 (f64->int fb-big))",
                    "             (bi2 (int fb-big))",
                    "             (bi-res (list bi1 (+ bi1 1) bi2 (+ bi2 2) (+ bi1 bi2)))",
                    "             (tco-res (f-gc-tco 0 180 nil (vec 0 0 0 0) (map) 0)))",
                    "        (list sh-top sh-err sh-bi sh-fx sh-fx2",
                    "              (list mv-a mv-b mv-s mv-p mv-t)",
                    "              (list fc1 fc2) m-res",
                    "              (list fi-sm ii-sm) bi-res tco-res)))))"
                ],
                "\n"
            )
        ])
    ].

%% Return curated regression case 5 covering Wave-2 modules, generics, !unique, contracts, macros, packed vecs, and actors.
% local
% -spec xaf_curated_cases_wave2() -> xafz_curated_list().
xaf_curated_cases_wave2() ->
    [
        al_vec([
            5,
            "curated-wave2",
            string_join(
                [
                    "(module w2m",
                    "  (export add-k mk-pair)",
                    "  (def add-k ((x i64) (k i64)) -> i64",
                    "    (requires (>= k 0))",
                    "    (ensures (>= result x))",
                    "    (+ x k))",
                    "  (def mk-pair ((v i64)) -> (list i64)",
                    "    (list v (+ v 1))))",
                    "(import w2m :as wm)",
                    "(data (WBox a) (WEmpty) (WFull (v a)) (WAlt (v a)))",
                    "(struct (WPair a b) (fst a) (snd b))",
                    "(defmacro w2-twice (x)",
                    "  `(let ((g# ,x)) (+ g# g#)))",
                    "(def w2-uniq-sum ((v !i64-vec) (i i64) (n i64)) -> !i64-vec",
                    "  (if (fx>= i n) v",
                    "    (let (((v2 !i64-vec) (i64-vec-set v i (fx+ i 10))))",
                    "      (w2-uniq-sum v2 (fx+ i 1) n))))",
                    "(def w2-uniq-bump ((v (!vec i64)) (d i64)) -> (!vec i64)",
                    "  (vec-set v 0 (+ (vec-ref v 0) d)))",
                    "(def w2-match-guard ((b (WBox i64)) (k i64)) -> i64",
                    "  (match b",
                    "    ((WEmpty) -1)",
                    "    ((or (WFull x) (WAlt x)) :when (> x k) (+ x 100))",
                    "    ((or (WFull x) (WAlt x)) x)))",
                    "(def w2-catch ((n i64)) -> i64",
                    "  (catch-return",
                    "    (if (> n 5) (return-val (* n 3)) nil)",
                    "    (+ n 1)))",
                    "(def w2-act-worker ((parent pid) (x i64)) -> any !actors",
                    "  (send parent (+ x 100)))",
                    "(def fuzz-main () !actors",
                    "  (let* ((m1 (wm/add-k 10 5))",
                    "         (m2 (car (wm/mk-pair 7)))",
                    "         (p (make-wpair 3 4))",
                    "         (mg1 (w2-match-guard (WFull 20) 10))",
                    "         (mg2 (w2-match-guard (WAlt 5) 10))",
                    "         (mg3 (w2-match-guard (WEmpty) 10))",
                    "         (mc (w2-twice 6))",
                    "         ((uv0 !i64-vec) (i64-vec-make 4 0))",
                    "         ((uv !i64-vec) (w2-uniq-sum uv0 0 4))",
                    "         ((pv0 (!vec i64)) (vec 10 20))",
                    "         ((pv1 (!vec i64)) (w2-uniq-bump pv0 5))",
                    "         (fv (f32-vec-set (f32-vec-make 3 (f64 1)) 1 (f64 2)))",
                    "         (iv32 (i32-vec-set (i32-vec-make 3 2) 2 5))",
                    "         (uv8 (u8-vec-set (u8-vec-make 3 10) 0 25))",
                    "         (inf (f64/ (f64 1) (f64 0)))",
                    "         (ninf (f64/ (f64 -1) (f64 0)))",
                    "         (nan (f64/ (f64 0) (f64 0)))",
                    "         (fp-chk (list (f64> inf (f64 1000)) (f64< ninf (f64 -1000))",
                    "                       (not (f64= nan nan)) (str inf) (str ninf) (str nan)))",
                    "         (cr (list (w2-catch 10) (w2-catch 3)))",
                    "         (w (spawn w2-act-worker (list (self) 23)))",
                    "         (ar (recv)))",
                    "    (list m1 m2 (wpair-fst p) (wpair-snd p) mg1 mg2 mg3 mc",
                    "          (i64-vec-sum uv) (vec-ref pv1 0) (f64->int (f32-vec-dot fv fv))",
                    "          (i32-vec-dot iv32 iv32) (u8-vec-sum uv8) fp-chk cr ar)))"
                ],
                "\n"
            )
        ])
    ].

%% Return the 6 deterministic curated regression programs run under --self-test across all generator families.
% -spec xaf_curated_cases() -> xafz_curated_list().
xaf_curated_cases() ->
    (xaf_curated_cases_core() ++ (xaf_curated_cases_jit() ++ xaf_curated_cases_wave2())).

%% Locate an executable Lean 4 binary from an explicit path (failing closed without fallback) or owner-verified host installs/PATH.
% !caps: (!fs-ro !exec !try)
% -spec xaf_resolve_lean(string() | nil) -> string() | nil.
xaf_resolve_lean(Explicit) ->
    case (not (Explicit =:= nil orelse Explicit =:= [])) of
        true ->
            case al_truthy(xaf_executable_p(Explicit)) of
                true -> Explicit;
                false -> nil
            end;
        false ->
            ShCmd = "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac",
            Ex = sys_exec(["/bin/sh", "-c", ShCmd], ""),
            Found = case (al_nth(0, Ex) =:= 0) of
                true -> xaf_trim(al_nth(1, Ex));
                false -> ""
            end,
            case ((al_len(Found) > 0) andalso al_truthy(xaf_executable_p(Found))) of
                true -> Found;
                false -> case al_truthy(xaf_executable_p("/usr/local/bin/lean")) of
                    true -> "/usr/local/bin/lean";
                    false -> case al_truthy(xaf_executable_p("/usr/bin/lean")) of
                        true -> "/usr/bin/lean";
                        false -> nil
                    end
                end
            end
    end.

%% Execute a subprocess under a bounded wall timeout and classify exit codes into ok output, timeout, failure, or signal crash.
% !caps: !exec
% -spec xaf_run_cmd(xafz_str_list(), string()) -> {boolean(), string()}.
xaf_run_cmd(Argv, Label) ->
    Res = sys_exec(["timeout" | ["-k" | ["5" | al_cons("120", Argv)]]], ""),
    Rc = al_nth(0, Res),
    Out = al_nth(1, Res),
    Err = al_nth(2, Res),
    case (Rc =:= 124) of
        true -> {values, nil, (Label ++ " TIMEOUT (120s) out=" ++ xaf_trunc(Out, 160) ++ " err=" ++ xaf_trunc(Err, 160))};
        false -> case ((Rc < 0) orelse (Rc >= 128)) of
            true -> {values, nil, (Label ++ " SIGNAL CRASH rc=" ++ al_str(Rc) ++ " out=" ++ xaf_trunc(Out, 160) ++ " err=" ++ xaf_trunc(Err, 160))};
            false -> case (not (Rc =:= 0)) of
                true -> {values, nil, (Label ++ " failed rc=" ++ al_str(Rc) ++ " out=" ++ xaf_trunc(Out, 160) ++ " err=" ++ xaf_trunc(Err, 160))};
                false -> {values, true, Out}
            end
        end
    end.

%% Parenthesize negative integer literals so they parse unambiguously in Lean 4 theorem statements.
% -spec xaf_format_lean_int(string()) -> string().
xaf_format_lean_int(S) ->
    case ((al_len(S) > 0) andalso (al_at(S, 0) =:= 45)) of
        true -> ("(" ++ S ++ ")");
        false -> S
    end.

%% Scan to the next LF byte without calling a predicate for each byte; preserve the end-of-input sentinel.
% -spec xaf_find_nl(string(), integer(), integer()) -> integer().
xaf_find_nl(S, I, N) ->
    Hit = bytes_find_byte(S, I, 10),
    case ((Hit < 0) orelse (Hit >= N)) of
        true -> N;
        false -> Hit
    end.

%% Whitelist standard Lean 4 kernel axioms (propext, Classical.choice, Quot.sound) for oracle proofs.
% -spec xaf_allowed_axiom_p(string()) -> boolean().
xaf_allowed_axiom_p(Ax) ->
    ((Ax =:= "propext") orelse (Ax =:= "Classical.choice") orelse (Ax =:= "Quot.sound")).

%% Validate every comma-separated axiom name reported by Lean's #print axioms against the whitelist.
% -spec xaf_check_axioms_csv(string(), integer(), integer()) -> xafz_ok_any().
xaf_check_axioms_csv(S, I, N) ->
    case (I > N) of
        true -> [true];
        false ->
            Comma = string_find(S, ",", I),
            End = case (Comma < 0) of
                true -> N;
                false -> Comma
            end,
            Item = xaf_trim(al_sub(S, I, End)),
            Nxt = case (Comma < 0) of
                true -> al_wrap((N + 1));
                false -> al_wrap((Comma + 1))
            end,
            case (al_len(Item) =:= 0) of
                true -> xaf_check_axioms_csv(S, Nxt, N);
                false -> case al_truthy(xaf_allowed_axiom_p(Item)) of
                    true -> xaf_check_axioms_csv(S, Nxt, N);
                    false -> al_cons(nil, Item)
                end
            end
    end.

%% Scan Lean 4 output line by line to reject warnings/forbidden axioms and require an oracle_match axiom report.
% -spec xaf_verify_oracle_axioms_loop(string(), integer(), integer(), boolean()) -> xafz_ok_any().
xaf_verify_oracle_axioms_loop(Text, I, N, FoundOk) ->
    case (I >= N) of
        true ->
            case al_truthy(FoundOk) of
                true -> [true];
                false -> al_cons(nil, "missing #print axioms oracle_match report")
            end;
        false ->
            Nl = xaf_find_nl(Text, I, N),
            Line = al_sub(Text, I, Nl),
            Nxt = case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end,
            Low = string:lowercase(Line),
            case al_truthy(xaf_contains(Low, "warning:")) of
                true -> al_cons(nil, ("lean emitted warning: " ++ xaf_trunc(Line, 160)));
                false ->
                    NoaxP = xaf_contains(Line, "'oracle_match' does not depend on any axioms"),
                    DepPos = string_find(Line, "' depends on axioms: [", 0),
                    case al_truthy(NoaxP) of
                        true -> xaf_verify_oracle_axioms_loop(Text, Nxt, N, true);
                        false -> case (DepPos >= 0) of
                            true -> Lb = al_wrap((DepPos + 22)),
                            Rb = string_find(Line, "]", Lb),
                            case (Rb < 0) of
                                true -> al_cons(nil, ("malformed axiom line: " ++ xaf_trunc(Line, 160)));
                                false ->
                                    Chk = xaf_check_axioms_csv(al_sub(Line, Lb, Rb), 0, al_wrap((Rb - Lb))),
                                    case al_null(al_car(Chk)) of
                                        true -> al_cons(nil, ("forbidden axiom in Lean oracle: " ++ al_cdr(Chk)));
                                        false ->
                                            xaf_verify_oracle_axioms_loop(
                                                Text,
                                                Nxt,
                                                N,
                                                case FoundOk of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        xaf_contains(Line, "'oracle_match' depends on axioms:")
                                                end
                                            )
                                    end
                            end;
                            false -> xaf_verify_oracle_axioms_loop(Text, Nxt, N, FoundOk)
                        end
                    end
            end
    end.

%% Scan NUL-delimited KEY=VAL records in /proc/self/environ for an exact variable name match.
% local
% -spec xaf_proc_env_find(string(), integer(), integer(), string(), integer()) -> string() | nil.
xaf_proc_env_find(Buf, Pos, N, Name, Nlen) ->
    case (Pos >= N) of
        true -> nil;
        false ->
            Nul = bytes_find_byte(Buf, Pos, 0),
            End = case (Nul < 0) of
                true -> N;
                false -> Nul
            end,
            Elen = al_wrap((End - Pos)),
            case ((Elen > Nlen) andalso
                (al_at(Buf, al_wrap((Pos + Nlen))) =:= 61) andalso
                al_truthy(string_eq_at(Buf, Pos, Name))) of
                true -> al_sub(Buf, al_wrap((Pos + al_wrap((Nlen + 1)))), End);
                false -> xaf_proc_env_find(Buf, al_wrap((End + 1)), N, Name, Nlen)
            end
    end.

%% Read /proc/self/environ without forking, returning (cons t buf) on success or (cons nil "") when procfs is unavailable.
% local
% !caps: (!fs-ro !try)
% -spec xaf_proc_env_read() -> xafz_ok_str().
xaf_proc_env_read() ->
    R = al_try(fun() -> read_file("/proc/self/environ") end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
        true -> al_cons(true, al_at(R, 1));
        false -> al_cons(nil, "")
    end.

%% Look up an environment variable directly from /proc/self/environ without forking, returning nil if absent or procfs unreadable.
% local
% !caps: (!fs-ro !try)
% -spec xaf_getenv(string()) -> string() | nil.
xaf_getenv(Name) ->
    Pr = xaf_proc_env_read(),
    case al_truthy(al_car(Pr)) of
        true ->
            Buf = al_cdr(Pr),
            xaf_proc_env_find(Buf, 0, al_len(Buf), Name, al_len(Name));
        false -> nil
    end.

%% Return true iff td is safe as a single colon-delimited LEAN_PATH directory entry (no ':', NUL, LF, CR).
% local
% -spec xaf_lean_path_dir_safe_p(string()) -> boolean().
xaf_lean_path_dir_safe_p(Td) ->
    ((al_len(Td) > 0) andalso
        (bytes_find_byte(Td, 0, 58) < 0) andalso
        (bytes_find_byte(Td, 0, 0) < 0) andalso
        (bytes_find_byte(Td, 0, 10) < 0) andalso
        (bytes_find_byte(Td, 0, 13) < 0)).

%% Construct LEAN_PATH=<td_dir>[:<existing>] env entry for importing the fresh per-run FuzzPrelude.olean.
% local
% !caps: (!fs-ro !try)
% -spec xaf_lean_path_env(string()) -> string().
xaf_lean_path_env(Td) ->
    Old = xaf_getenv("LEAN_PATH"),
    case ((not (Old =:= nil orelse Old =:= [])) andalso (al_len(Old) > 0)) of
        true -> ("LEAN_PATH=" ++ Td ++ ":" ++ Old);
        false -> ("LEAN_PATH=" ++ Td)
    end.

%% Extract the exact live alien-lean FuzzCheck prelude into td/FuzzPrelude.lean and return its exact prefix string, or nil.
%% Disables prelude caching cleanly when td contains ':' (unsafe for LEAN_PATH), procfs is unavailable, or extraction produces no file.
% local
% !caps: (!fs !exec !try)
% -spec xaf_prepare_lean_prelude(string(), string()) -> string() | nil.
xaf_prepare_lean_prelude(LeanTool, Td) ->
    case ((not al_truthy(xaf_lean_path_dir_safe_p(Td))) orelse
        (not al_truthy(al_car(xaf_proc_env_read())))) of
        true -> nil;
        false ->
            ProbeAln = xaf_path_join(Td, "_prelude_probe.aln"),
            ProbeLean = xaf_path_join(Td, "_prelude_probe.lean"),
            PreLean = xaf_path_join(Td, "FuzzPrelude.lean"),
            W1 = al_try(fun() -> write_file(ProbeAln, "(def fuzz-main () 0)\n") end),
            case (not ((is_tuple(W1) andalso element(1, W1) =:= al_vec) andalso (al_at(W1, 0) =:= ok))) of
                true -> nil;
                false ->
                    {values, OkEx, _MsgEx} = xaf_run_cmd(
                        [LeanTool, "--file", ProbeAln, "--module", "FuzzCheck", "--out", ProbeLean],
                        "lean prelude probe"
                    ),
                    case (OkEx =:= nil orelse OkEx =:= []) of
                        true -> nil;
                        false ->
                            St = sys_stat(ProbeLean),
                            case ((St =:= nil orelse St =:= []) orelse al_truthy(al_nth(3, St)) orelse (al_nth(0, St) =< 0)) of
                                true -> nil;
                                false ->
                                    Rr = al_try(fun() -> read_file(ProbeLean) end),
                                    case (not ((is_tuple(Rr) andalso element(1, Rr) =:= al_vec) andalso (al_at(Rr, 0) =:= ok))) of
                                        true -> nil;
                                        false ->
                                            Psrc = al_at(Rr, 1),
                                            Pos = string_find(Psrc, "\ndef fuzz_main : AVal :=", 0),
                                            case (Pos =< 0) of
                                                true -> nil;
                                                false ->
                                                    Prefix = al_sub(Psrc, 0, al_wrap((Pos + 1))),
                                                    case al_truthy(xaf_contains(Prefix, "sorry")) of
                                                        true -> nil;
                                                        false ->
                                                            W2 = al_try(fun() -> write_file(PreLean, (Prefix ++ "\nend FuzzCheck\n")) end),
                                                            case ((is_tuple(W2) andalso element(1, W2) =:= al_vec) andalso (al_at(W2, 0) =:= ok)) of
                                                                true -> Prefix;
                                                                false -> nil
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Compile td/FuzzPrelude.lean fresh via live Lean 4 into td/FuzzPrelude.olean, requiring rc=0, zero warnings, and non-empty output.
% local
% !caps: (!fs-ro !exec)
% -spec xaf_compile_lean_prelude(string(), string()) -> boolean().
xaf_compile_lean_prelude(LeanBin, Td) ->
    PreLean = xaf_path_join(Td, "FuzzPrelude.lean"),
    Olean = xaf_path_join(Td, "FuzzPrelude.olean"),
    Res = sys_exec([LeanBin, "-R", Td, "-j", "4", "-o", Olean, PreLean], ""),
    Rc = al_nth(0, Res),
    Out = xaf_trim(al_nth(1, Res)),
    Err = xaf_trim(al_nth(2, Res)),
    case ((Rc =:= 0) andalso (al_len(Out) =:= 0) andalso (al_len(Err) =:= 0)) of
        true ->
            St = sys_stat(Olean),
            ((not (St =:= nil orelse St =:= [])) andalso
                (not al_truthy(al_nth(3, St))) andalso
                (al_nth(0, St) > 0));
        false -> nil
    end.

%% Extract one fuzz case to Lean 4 via alien-lean into td/<case-id>.lean, verifying a non-empty file was written.
% local
% !caps: (!fs !exec !try)
% -spec xaf_lean_extract_case(string(), string(), string(), string()) -> string() | nil.
xaf_lean_extract_case(LeanTool, Td, CaseId, Lp) ->
    case (not al_truthy(xaf_executable_p(LeanTool))) of
        true -> (CaseId ++ " Lean oracle requested but alien-lean unavailable");
        false ->
            LeanFile = xaf_path_join(Td, (CaseId ++ ".lean")),
            {values, OkEx, MsgEx} = xaf_run_cmd(
                [LeanTool, "--file", Lp, "--module", "FuzzCheck", "--out", LeanFile],
                (CaseId ++ " alien-lean")
            ),
            case (OkEx =:= nil orelse OkEx =:= []) of
                true -> MsgEx;
                false ->
                    St = sys_stat(LeanFile),
                    case ((not (St =:= nil orelse St =:= [])) andalso
                        (not al_truthy(al_nth(3, St))) andalso
                        (al_nth(0, St) > 0)) of
                        true -> nil;
                        false -> (CaseId ++ " alien-lean produced no output file: " ++ LeanFile)
                    end
            end
    end.

%% Build the oracle_match suffix appended after an extracted `end FuzzCheck`. Extracted model-dependent ops take an
%% arbitrary AValModel, so the interpretation is always declared; non-recursive helpers are unfolded by `simp` before
%% falling back to fully-unfolding `rfl` (avoiding exponential call-by-name `whnf` on nested `let __xg1` guards).
% local
% -spec xaf_lean_oracle_thm(string(), string()) -> string().
xaf_lean_oracle_thm(Lsrc, NativeOut) ->
    Lint = xaf_format_lean_int(NativeOut),
    HasTyped = xaf_contains(Lsrc, "def fuzz_main_typed"),
    HasFuel = xaf_contains(Lsrc, "def fuzz_main (fuel : Nat)"),
    HasCase = xaf_contains(Lsrc, "aCaseHit"),
    HasFhelp = xaf_contains(Lsrc, "def f_help"),
    HasNested = xaf_contains(Lsrc, "def nested_chk"),
    HasMixfp = xaf_contains(Lsrc, "def mix_fp"),
    CaseLem = case al_truthy(HasCase) of
        true -> ("-- A NaN or data-tag/int comparison against the key depends on the interpretation.\n" ++ "private theorem aCaseHit_int (sc : FuzzCheck.AVal) (y : Int) :\n" ++ "    FuzzCheck.aCaseHit sc [FuzzCheck.AVal.int y] =\n" ++ "      (if FuzzCheck.aHasNaN sc || FuzzCheck.aHasDataTagIntCmp sc (FuzzCheck.AVal.int y) then\n" ++ "         FuzzCheck.aUnmodelled \"case-opaque\" (FuzzCheck.AVal.pair sc (FuzzCheck.AVal.int y))\n" ++ "       else FuzzCheck.aBool (FuzzCheck.aValEq sc (FuzzCheck.AVal.int y))) := by\n" ++ "  simp [FuzzCheck.aCaseHit, FuzzCheck.aBool]\n");
        false -> ""
    end,
    SimpArgs = ("FuzzCheck.fuzz_main" ++ case al_truthy(HasFhelp) of
    true -> ", FuzzCheck.f_help";
    false -> ""
end ++ case al_truthy(HasNested) of
    true -> ", FuzzCheck.nested_chk";
    false -> ""
end ++ case al_truthy(HasMixfp) of
    true -> ", FuzzCheck.mix_fp";
    false -> ""
end ++ case al_truthy(HasCase) of
    true -> ", aCaseHit_int";
    false -> ""
end),
    UnfoldDec = "(apply of_decide_eq_true; with_unfolding_all rfl)",
    Tactic = ("by\n  first\n  | decide\n  | decide +kernel\n" ++ "  | (simp [" ++ SimpArgs ++ "]; first | rfl | decide | " ++ UnfoldDec ++ ")\n" ++ "  | (simp only [" ++ SimpArgs ++ "]; first | decide | " ++ UnfoldDec ++ ")\n" ++ "  | " ++ UnfoldDec),
    Lhs = case al_truthy(HasTyped) of
        true -> "FuzzCheck.fuzz_main_typed";
        false -> case al_truthy(HasFuel) of
            true -> "FuzzCheck.fuzz_main 100";
            false -> "FuzzCheck.fuzz_main"
        end
    end,
    Rhs = case al_truthy(HasTyped) of
        true -> Lint;
        false -> (".int " ++ Lint)
    end,
    ("\n-- Extracted model-dependent ops take the interpretation; the oracle must hold for every one.\n" ++ "set_option linter.unusedSectionVars false\n" ++ "variable [FuzzCheck.AValModel]\n" ++ CaseLem ++ "\n-- Differential fuzz oracle\n" ++ "set_option maxHeartbeats 1000000 in\n" ++ "set_option linter.unusedSimpArgs false in\n" ++ "theorem oracle_match : " ++ Lhs ++ " = " ++ Rhs ++ " := " ++ Tactic ++ "\n" ++ "#print axioms oracle_match\n").

%% Header reopening FuzzCheck over the imported FuzzPrelude.olean. Section variables do not cross module boundaries,
%% so the extracted definitions re-declare the interpretation that the prelude's model-dependent ops require.
% local
% -spec xaf_lean_fast_header() -> string().
xaf_lean_fast_header() ->
    ("import FuzzPrelude\nnamespace FuzzCheck\nset_option linter.unusedVariables false\n" ++ "set_option linter.unusedSectionVars false\nvariable [AValModel]\n").

%% True when both markers occur in `s` and `a` comes first (ordering checks on generated Lean text).
% local
% -spec xaf_before_p(string(), string(), string()) -> boolean().
xaf_before_p(S, A, B) ->
    I = string_find(S, A, 0),
    J = string_find(S, B, 0),
    ((I >= 0) andalso (J > I)).

%% Pin the oracle template: every extraction shape (no `case`, `case` + helper + fuel, ADT helpers, typed) declares the
%% model before any statement that needs it, unfolds non-recursive helpers via `simp` before bare full-unfolding `rfl`
%% (excluding fuel-recursive helpers), and the fast path re-declares the model.
% local
% -spec xaf_lean_oracle_template_self_test() -> boolean().
xaf_lean_oracle_template_self_test() ->
    Var = "\nvariable [FuzzCheck.AValModel]\n",
    UnfoldDec = "(apply of_decide_eq_true; with_unfolding_all rfl)",
    BareUnfold = ("\n  | " ++ UnfoldDec ++ "\n"),
    Plain = xaf_lean_oracle_thm(
        "def fuzz_main : AVal :=\n  (aVecRef (AVal.vec [AVal.int 1]) (AVal.int 0))\nend FuzzCheck\n",
        "1"
    ),
    Cased = xaf_lean_oracle_thm(
        ("def f_rec (fuel : Nat) (n : AVal) : AVal := n\n" ++ "def f_help (a : AVal) : AVal := a\n" ++ "def fuzz_main (fuel : Nat) : AVal :=\n" ++ "  (if aTruth (aCaseHit (AVal.int 1) [(AVal.int 1)]) then (AVal.int 2) else (AVal.int 3))\n"),
        "-5"
    ),
    Adt = xaf_lean_oracle_thm(
        ("def eval_ft (fuel : Nat) (tr : AVal) : AVal := tr\n" ++ "def mix_fp (p : AVal) (k : AVal) : AVal := k\n" ++ "def nested_chk (tr : AVal) : AVal := tr\n" ++ "def fuzz_main : AVal := (nested_chk (mix_fp (AVal.int 1) (AVal.int 2)))\n"),
        "189"
    ),
    Typed = xaf_lean_oracle_thm("def fuzz_main_typed : Int := 3\n", "-3"),
    Fast = xaf_lean_fast_header(),
    case al_truthy(xaf_before_p(Plain, Var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 1 := ")) of
        true ->
            case al_truthy(xaf_contains(Plain, UnfoldDec)) of
                true ->
                    case al_truthy(xaf_before_p(Plain, "  | (simp [FuzzCheck.fuzz_main]; first | rfl | decide | ", BareUnfold)) of
                        true ->
                            case al_truthy(xaf_contains(Plain, "simp only [FuzzCheck.fuzz_main]; ")) of
                                true ->
                                    case (not al_truthy(xaf_contains(Plain, "aCaseHit_int"))) of
                                        true ->
                                            case (not al_truthy(xaf_contains(Plain, "of_decide_eq_true; rfl"))) of
                                                true ->
                                                    case al_truthy(xaf_before_p(Cased, Var, "private theorem aCaseHit_int")) of
                                                        true ->
                                                            case al_truthy(xaf_before_p(
                                                                Cased,
                                                                "private theorem aCaseHit_int",
                                                                "theorem oracle_match : FuzzCheck.fuzz_main 100 = .int (-5) := "
                                                            )) of
                                                                true ->
                                                                    case al_truthy(xaf_before_p(
                                                                        Cased,
                                                                        "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; first | rfl | decide | ",
                                                                        BareUnfold
                                                                    )) of
                                                                        true ->
                                                                            case al_truthy(xaf_contains(Cased, "simp only [FuzzCheck.fuzz_main, FuzzCheck.f_help, aCaseHit_int]; ")) of
                                                                                true ->
                                                                                    case (not al_truthy(xaf_contains(Cased, "f_rec"))) of
                                                                                        true ->
                                                                                            case (not al_truthy(xaf_contains(Cased, "of_decide_eq_true; rfl"))) of
                                                                                                true ->
                                                                                                    case al_truthy(xaf_before_p(Adt, Var, "theorem oracle_match : FuzzCheck.fuzz_main = .int 189 := ")) of
                                                                                                        true ->
                                                                                                            case al_truthy(xaf_before_p(
                                                                                                                Adt,
                                                                                                                "  | (simp [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; first | rfl | decide | ",
                                                                                                                BareUnfold
                                                                                                            )) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xaf_contains(Adt, "simp only [FuzzCheck.fuzz_main, FuzzCheck.nested_chk, FuzzCheck.mix_fp]; ")) of
                                                                                                                        true ->
                                                                                                                            case (not al_truthy(xaf_contains(Adt, "eval_ft"))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xaf_before_p(Typed, Var, "theorem oracle_match : FuzzCheck.fuzz_main_typed = (-3) := ")) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xaf_before_p(Fast, "\nnamespace FuzzCheck\n", "\nvariable [AValModel]\n")) of
                                                                                                                                                true ->
                                                                                                                                                    xaf_before_p(Fast, "import FuzzPrelude\n", "\nnamespace FuzzCheck\n");
                                                                                                                                                false -> nil
                                                                                                                                            end;
                                                                                                                                        false -> nil
                                                                                                                                    end;
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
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

%% Append oracle_match proof to extracted td/<case-id>.lean and kernel-check via live Lean 4 (importing fresh td/FuzzPrelude.olean when available).
% local
% !caps: (!fs !exec !try)
% -spec xaf_lean_check_extracted(string(), string(), string(), string(), string() | nil, boolean(), string()) -> string() | nil.
xaf_lean_check_extracted(LeanBin, Td, CaseId, NativeOut, PreludePrefix, PreludeOk, LeanPathEnv) ->
    LeanFile = xaf_path_join(Td, (CaseId ++ ".lean")),
    Rr = al_try(fun() -> read_file(LeanFile) end),
    case (not ((is_tuple(Rr) andalso element(1, Rr) =:= al_vec) andalso (al_at(Rr, 0) =:= ok))) of
        true -> (CaseId ++ " failed to read extracted Lean file: " ++ LeanFile);
        false ->
            Lsrc = al_at(Rr, 1),
            Thm = xaf_lean_oracle_thm(Lsrc, NativeOut),
            case (al_truthy(xaf_contains(Lsrc, "sorry")) orelse al_truthy(xaf_contains(Thm, "sorry"))) of
                true -> (CaseId ++ " generated Lean file contains sorry");
                false ->
                    UseFast = case al_truthy(PreludeOk) of
                        true ->
                            case (not (PreludePrefix =:= nil orelse PreludePrefix =:= [])) of
                                true ->
                                    case al_truthy(xaf_lean_path_dir_safe_p(Td)) of
                                        true ->
                                            string_eq_at(Lsrc, 0, PreludePrefix);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    Res = case al_truthy(UseFast) of
                        true ->
                            FastFile = xaf_path_join(Td, (CaseId ++ "_fast.lean")),
                            Rest = al_sub(Lsrc, al_len(PreludePrefix), al_len(Lsrc)),
                            FastSrc = (xaf_lean_fast_header() ++ Rest ++ Thm),
                            write_file(FastFile, FastSrc),
                            sys_exec(["/usr/bin/env", LeanPathEnv, LeanBin, "-j", "2", FastFile], "");
                        false ->
                            write_file(LeanFile, (Lsrc ++ Thm)),
                            sys_exec([LeanBin, LeanFile], "")
                    end,
                    Rc = al_nth(0, Res),
                    Out = al_nth(1, Res),
                    Err = al_nth(2, Res),
                    FullOut = (Out ++ "\n" ++ Err),
                    BtSorry = ("uses " ++ bytes_byte(96) ++ "sorry" ++ bytes_byte(96)),
                    case ((Rc < 0) orelse (Rc >= 128)) of
                        true -> (CaseId ++ " lean SIGNAL CRASH rc=" ++ al_str(Rc));
                        false -> case (not (Rc =:= 0)) of
                            true -> (CaseId ++ " lean oracle mismatch rc=" ++ al_str(Rc) ++ " expected=" ++ NativeOut ++ " err=" ++ xaf_trunc(Err, 240) ++ " out=" ++ xaf_trunc(Out, 240));
                            false -> case (al_truthy(xaf_contains(FullOut, "sorryAx")) orelse
                                al_truthy(xaf_contains(FullOut, "uses 'sorry'")) orelse
                                al_truthy(xaf_contains(FullOut, BtSorry))) of
                                true -> (CaseId ++ " lean oracle used sorryAx/sorry");
                                false -> AxChk = xaf_verify_oracle_axioms_loop(FullOut, 0, al_len(FullOut), nil),
                                case al_null(al_car(AxChk)) of
                                    true -> (CaseId ++ " lean oracle axiom/warning check failed: " ++ al_cdr(AxChk));
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% Extract a fuzz case to Lean 4 via alien-lean, append an oracle_match proof, and kernel-check it with zero sorry/warnings.
% !caps: (!fs !exec !try)
% -spec xaf_verify_lean_oracle(xafz_cfg(), string(), string(), string(), string()) -> string() | nil.
xaf_verify_lean_oracle(Cfg, Td, CaseId, Lp, NativeOut) ->
    LeanTool = maps:get("lean", Cfg, nil),
    LeanBin = maps:get("lean-bin", Cfg, nil),
    case ((LeanBin =:= nil orelse LeanBin =:= []) orelse (not al_truthy(xaf_executable_p(LeanTool)))) of
        true -> (CaseId ++ " Lean oracle requested but lean tool/binary unavailable");
        false ->
            EEx = xaf_lean_extract_case(LeanTool, Td, CaseId, Lp),
            case (not (EEx =:= nil orelse EEx =:= [])) of
                true -> EEx;
                false ->
                    xaf_lean_check_extracted(
                        LeanBin,
                        Td,
                        CaseId,
                        NativeOut,
                        al_map_get_or(Cfg, "prelude-prefix", nil),
                        al_map_get_or(Cfg, "prelude-ok", nil),
                        al_map_get_or(Cfg, "lean-path-env", "")
                    )
            end
    end.

%% Scan a numeric field in a live IR verification summary without copying a substring.
% local
% -spec xaf_ir_summary_digits(string(), integer(), integer()) -> integer().
xaf_ir_summary_digits(Out, Pos, End) ->
    case (Pos < End) of
        true ->
            C = al_at(Out, Pos),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xaf_ir_summary_digits(Out, al_wrap((Pos + 1)), End);
                false -> Pos
            end;
        false -> Pos
    end.

%% Require one structured PASS line, not a mention inside other output or a mixed PASS/FAIL log.
% local
% -spec xaf_ir_pass_summary_p(string(), integer(), integer(), boolean()) -> boolean().
xaf_ir_pass_summary_p(Out, Pos, N, Seen) ->
    case (Pos >= N) of
        true -> Seen;
        false ->
            End = xaf_find_nl(Out, Pos, N),
            case al_truthy(string_eq_at(Out, Pos, "IR-VERIFY FAIL")) of
                true -> nil;
                false -> case al_truthy(string_eq_at(Out, Pos, "IR-VERIFY PASS (")) of
                    true -> Start = al_wrap((Pos + 16)),
                    After = xaf_ir_summary_digits(Out, Start, End),
                    case (not al_truthy(Seen)) of
                        true ->
                            case (After > Start) of
                                true ->
                                    case (al_wrap((After + 6)) < End) of
                                        true ->
                                            case al_truthy(string_eq_at(Out, After, " ms): ")) of
                                                true ->
                                                    xaf_ir_pass_summary_p(Out, al_wrap((End + 1)), N, true);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> xaf_ir_pass_summary_p(Out, al_wrap((End + 1)), N, Seen)
                end
            end
    end.

%% Return true when alien-ir-verify output contains a skipped-subcheck marker (e.g. elf_vs_gas=SKIPPED or [SKIP]).
% local
% -spec xaf_ir_output_has_skip_p(string(), string()) -> boolean().
xaf_ir_output_has_skip_p(Out, Err) ->
    case xaf_contains(Out, "SKIPPED") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xaf_contains(Out, "[SKIP]") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xaf_contains(Err, "[SKIP]")
            end
    end.

%% Check statement boundaries, duplicate summaries, malformed durations, and skip detection in the IR result parser.
% local
% -spec xaf_ir_summary_self_test() -> boolean().
xaf_ir_summary_self_test() ->
    Pass = "IR-VERIFY PASS (10 ms): verified",
    PassSkip = "IR-VERIFY PASS (10 ms): sizes=10 elf_vs_gas=SKIPPED(as not found)",
    Mixed = (Pass ++ "\nIR-VERIFY FAIL (12 ms): failed\n"),
    Duplicate = (Pass ++ "\n" ++ Pass ++ "\n"),
    Mention = ("warning: expected " ++ Pass),
    Malformed = "IR-VERIFY PASS ( ms): verified",
    case al_truthy(xaf_ir_pass_summary_p(Pass, 0, al_len(Pass), nil)) of
        true ->
            case (not al_truthy(xaf_ir_pass_summary_p(Mixed, 0, al_len(Mixed), nil))) of
                true ->
                    case (not al_truthy(xaf_ir_pass_summary_p(Duplicate, 0, al_len(Duplicate), nil))) of
                        true ->
                            case (not al_truthy(xaf_ir_pass_summary_p(Mention, 0, al_len(Mention), nil))) of
                                true ->
                                    case (not al_truthy(xaf_ir_pass_summary_p(Malformed, 0, al_len(Malformed), nil))) of
                                        true ->
                                            case (not al_truthy(xaf_ir_output_has_skip_p(Pass, ""))) of
                                                true ->
                                                    case al_truthy(xaf_ir_output_has_skip_p(PassSkip, "")) of
                                                        true ->
                                                            case al_truthy(xaf_ir_output_has_skip_p("[SKIP] encoder: as not found\n", "")) of
                                                                true ->
                                                                    case (xaf_parse_uint("1152921504606846975") =:= 1152921504606846975) of
                                                                        true ->
                                                                            case al_null(xaf_parse_uint("1152921504606846976")) of
                                                                                true ->
                                                                                    case al_null(xaf_parse_uint("9999999999999999999999999999")) of
                                                                                        true ->
                                                                                            begin
                                                                                                {values, Bok, _Bm, _Bt, _Berr} = xaf_parse_batch_out_loop("BATCH_OK 9999999999999999999999999999 0\n", 0, 40, 1, 0, #{}, nil, 0),
                                                                                                (Bok =:= nil orelse Bok =:= [])
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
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

%% Run the live alien-ir-verify CFG verifier under a timeout, requiring an IR-VERIFY PASS marker and returning (values err ir-skip-count).
% local
% !caps: !exec
% -spec xaf_verify_ir_case_ex(xafz_cfg(), string(), string()) -> {string() | nil, integer()}.
xaf_verify_ir_case_ex(Cfg, CaseId, Lp) ->
    case (not al_truthy(maps:get("ir-verify", Cfg, nil))) of
        true -> {values, nil, 0};
        false ->
            IrVer = maps:get("ir-verifier", Cfg, nil),
            Comp = maps:get("compiler", Cfg, nil),
            Res = sys_exec(["timeout", "-k", "5", "120", IrVer, "--compiler", Comp, "--file", Lp], ""),
            Rc = al_nth(0, Res),
            Out = al_nth(1, Res),
            Err = al_nth(2, Res),
            case (Rc =:= 124) of
                true -> {values, (CaseId ++ " alien-ir-verify TIMEOUT (120s) out=" ++ xaf_trunc(Out, 320) ++ " err=" ++ xaf_trunc(Err, 320)), 0};
                false -> case ((Rc < 0) orelse (Rc >= 128)) of
                    true -> {values, (CaseId ++ " alien-ir-verify SIGNAL CRASH rc=" ++ al_str(Rc) ++ " out=" ++ xaf_trunc(Out, 320) ++ " err=" ++ xaf_trunc(Err, 320)), 0};
                    false -> case (not (Rc =:= 0)) of
                        true -> {values, (CaseId ++ " alien-ir-verify FAILED rc=" ++ al_str(Rc) ++ " out=" ++ xaf_trunc(Out, 320) ++ " err=" ++ xaf_trunc(Err, 320)), 0};
                        false -> case (not al_truthy(xaf_ir_pass_summary_p(Out, 0, al_len(Out), nil))) of
                            true -> {values, (CaseId ++ " alien-ir-verify missing or invalid IR-VERIFY PASS summary" ++ " out=" ++ xaf_trunc(Out, 320) ++ " err=" ++ xaf_trunc(Err, 320)), 0};
                            false -> {values, nil, case al_truthy(xaf_ir_output_has_skip_p(Out, Err)) of
    true -> 1;
    false -> 0
end}
                        end
                    end
                end
            end
    end.

%% Emit AIR-H via the compiler and cross-check fuzz-main execution under alien-air-eval --check-facts.
% !caps: (!fs !exec !try)
% -spec xaf_verify_air_eval_case(xafz_cfg(), string(), string(), string(), string()) -> string() | nil.
xaf_verify_air_eval_case(Cfg, Td, CaseId, Lp, Expected) ->
    Comp = maps:get("compiler", Cfg, nil),
    AirBin = maps:get("air-eval", Cfg, nil),
    AirLp = xaf_path_join(Td, (CaseId ++ ".air")),
    case (not al_truthy(xaf_executable_p(AirBin))) of
        true -> (CaseId ++ " alien-air-eval binary not executable: " ++ AirBin);
        false ->
            {values, OkEm, OutEm} = xaf_run_cmd(
                [Comp, "--call", "xa-emit-air-text", "--aln-file-arg", Lp, "--args", "(\"all\" nil nil)", "--raw"],
                (CaseId ++ " emit-air")
            ),
            case (OkEm =:= nil orelse OkEm =:= []) of
                true -> OutEm;
                false ->
                    write_file(AirLp, OutEm),
                    {values, OkEv, OutEv} = xaf_run_cmd(
                        [AirBin, "--check-facts", "--file", AirLp, "--call", "fuzz-main"],
                        (CaseId ++ " alien-air-eval")
                    ),
                    case (OkEv =:= nil orelse OkEv =:= []) of
                        true -> OutEv;
                        false -> case (xaf_trim(OutEv) =:= Expected) of
                            true -> nil;
                            false -> (CaseId ++ " air-eval mismatch: O1=" ++ Expected ++ " AIR=" ++ xaf_trim(OutEv))
                        end
                    end
            end
    end.

%% Tail-recursively build a list of k copies of "t" for exact adversarial expected-output construction.
% -spec xaf_make_t_tokens(integer(), xafz_str_list()) -> xafz_str_list().
xaf_make_t_tokens(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xaf_make_t_tokens(al_wrap((K - 1)), al_cons("t", Acc))
    end.

%% Construct the exact expected formatted output string "(t t ... t)" for n adversarial checks.
% -spec xaf_make_t_list_str(integer()) -> string().
xaf_make_t_list_str(N) ->
    ("(" ++ string_join(xaf_make_t_tokens(N, nil), " ") ++ ")").

%% Return the last element of a non-empty list tail-recursively.
% -spec xaf_last_elem(list()) -> any().
xaf_last_elem(Xs) ->
    case al_null(al_cdr(Xs)) of
        true -> al_car(Xs);
        false -> xaf_last_elem(al_cdr(Xs))
    end.

%% Locate the top-level (def fuzz-main ...) form inside parsed Alien source forms.
% -spec xaf_find_fuzz_main(list()) -> any().
xaf_find_fuzz_main(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Forms)) andalso
            (al_car(al_car(Forms)) =:= def) andalso
            al_pairp(al_cdr(al_car(Forms))) andalso
            (al_car(al_cdr(al_car(Forms))) =:= 'fuzz-main')) of
            true -> al_car(Forms);
            false -> xaf_find_fuzz_main(al_cdr(Forms))
        end
    end.

%% Parse an adversarial case source to derive its exact expected "(t ... t)" output matching the fuzz-main check count.
% -spec xaf_adv_expected_output(string()) -> xafz_ok_str().
xaf_adv_expected_output(Src) ->
    Forms = parse_lisp(Src),
    Fdef = xaf_find_fuzz_main(Forms),
    case ((Fdef =:= nil orelse Fdef =:= []) orelse (not al_pairp(al_cdr(Fdef)))) of
        true -> al_cons(nil, "adv case missing (def fuzz-main ...)");
        false ->
            Body = xaf_last_elem(Fdef),
            case ((is_list(Body) andalso Body =/= []) andalso (al_car(Body) =:= list)) of
                true ->
                    N = xaf_list_len(al_cdr(Body)),
                    case (N > 0) of
                        true -> al_cons(true, xaf_make_t_list_str(N));
                        false -> al_cons(nil, "adv case fuzz-main check list is empty")
                    end;
                false -> al_cons(nil, "adv case fuzz-main body is not a (list ...) of checks")
            end
    end.

%% Compile a case at -O1 (C-O1) and -O2 (C-O2), then run -O1, -O2 and -O2 under GC64K, returning
%% (values err-or-nil o1-out o2-out gc64k-out) with trimmed outputs; the first failing step's diagnostic wins.
% local
% !caps: !exec
% -spec xaf_m_build_run3(xafz_cfg(), string(), string(), string(), string(), string()) -> {string() | nil, string(), string(), string()}.
xaf_m_build_run3(Cfg, Td, CaseId, Lp, CO1, CO2) ->
    Comp = maps:get("compiler", Cfg, nil),
    Bp1 = xaf_path_join(Td, (CaseId ++ "_o1")),
    Bp2 = xaf_path_join(Td, (CaseId ++ "_o2")),
    {values, OkC1, MC1} = xaf_run_cmd(
        [Comp, "--call", CO1, "--aln-file-arg", Lp, "--out-elf", Bp1],
        (CaseId ++ " compile -O1")
    ),
    case (OkC1 =:= nil orelse OkC1 =:= []) of
        true -> {values, MC1, "", "", ""};
        false ->
            {values, OkC2, MC2} = xaf_run_cmd(
                [Comp, "--call", CO2, "--aln-file-arg", Lp, "--out-elf", Bp2],
                (CaseId ++ " compile -O2")
            ),
            case (OkC2 =:= nil orelse OkC2 =:= []) of
                true -> {values, MC2, "", "", ""};
                false ->
                    {values, Ok1, Out1} = xaf_run_cmd([Bp1, "--call", "fuzz-main"], (CaseId ++ " run -O1")),
                    case (Ok1 =:= nil orelse Ok1 =:= []) of
                        true -> {values, Out1, "", "", ""};
                        false ->
                            {values, Ok2, Out2} = xaf_run_cmd([Bp2, "--call", "fuzz-main"], (CaseId ++ " run -O2")),
                            case (Ok2 =:= nil orelse Ok2 =:= []) of
                                true -> {values, Out2, "", "", ""};
                                false ->
                                    {values, Okg, Outg} = xaf_run_cmd([Bp2, "--gc-size", "65536", "--call", "fuzz-main"], (CaseId ++ " run GC64K")),
                                    case (Okg =:= nil orelse Okg =:= []) of
                                        true -> {values, Outg, "", "", ""};
                                        false -> {values, nil, xaf_trim(Out1), xaf_trim(Out2), xaf_trim(Outg)}
                                    end
                            end
                    end
            end
    end.

%% Cross-check a case against WANT through alien-opt + -O2 (C-O2) and then alien-eval, returning nil or the
%% first diagnostic; OPT-PFX and EVAL-PFX label a mismatch (e.g. " OPT-O2 mismatch: O1=").
% local
% !caps: (!fs-ro !exec !try)
% -spec xaf_m_opt_eval_check(xafz_cfg(), string(), string(), string(), string(), string(), string(), string()) -> string() | nil.
xaf_m_opt_eval_check(Cfg, Td, CaseId, Lp, CO2, Want, OptPfx, EvalPfx) ->
    Comp = maps:get("compiler", Cfg, nil),
    EvalBin = maps:get("eval", Cfg, nil),
    OptBin = maps:get("opt", Cfg, nil),
    LpOpt = xaf_path_join(Td, (CaseId ++ "_opt.aln")),
    BpOpt = xaf_path_join(Td, (CaseId ++ "_opt_o2")),
    EOpt = case (not al_truthy(xaf_executable_p(OptBin))) of
        true -> (CaseId ++ " alien-opt binary not executable: " ++ OptBin);
        false ->
            {values, Oko, Mo} = xaf_run_cmd([OptBin, "--file", Lp, "--out", LpOpt], (CaseId ++ " alien-opt")),
            case (Oko =:= nil orelse Oko =:= []) of
                true -> Mo;
                false ->
                    {values, Okco, Mco} = xaf_run_cmd(
                        [Comp, "--call", CO2, "--aln-file-arg", LpOpt, "--out-elf", BpOpt],
                        (CaseId ++ " compile opt-O2")
                    ),
                    case (Okco =:= nil orelse Okco =:= []) of
                        true -> Mco;
                        false ->
                            {values, Okro, Outo} = xaf_run_cmd([BpOpt, "--call", "fuzz-main"], (CaseId ++ " run opt-O2")),
                            case (Okro =:= nil orelse Okro =:= []) of
                                true -> Outo;
                                false -> case (xaf_trim(Outo) =:= Want) of
                                    true -> nil;
                                    false -> (CaseId ++ OptPfx ++ Want ++ " OPT=" ++ xaf_trim(Outo))
                                end
                            end
                    end
            end
    end,
    case (not (EOpt =:= nil orelse EOpt =:= [])) of
        true -> EOpt;
        false -> case (not al_truthy(xaf_executable_p(EvalBin))) of
            true -> (CaseId ++ " alien-eval binary not executable: " ++ EvalBin);
            false -> {values, Okev, Outev} = xaf_run_cmd([EvalBin, "--eval-file", Lp, "--call", "fuzz-main"], (CaseId ++ " alien-eval")),
            case (Okev =:= nil orelse Okev =:= []) of
                true -> Outev;
                false -> case (xaf_trim(Outev) =:= Want) of
                    true -> nil;
                    false -> (CaseId ++ EvalPfx ++ Want ++ " EVAL=" ++ xaf_trim(Outev))
                end
            end
        end
    end.

%% Compile and execute an adversarial !try case across -O1, -O2, GC64K, alien-opt + -O2, alien-eval, and IR verify, returning (values err ir-skips).
% local
% !caps: (!fs !exec !try)
% -spec xaf_verify_adv_case_ex(xafz_cfg(), string(), string(), string(), string()) -> {string() | nil, integer()}.
xaf_verify_adv_case_ex(Cfg, Td, CaseId, Lp, Src) ->
    ExpRes = xaf_adv_expected_output(Src),
    case al_null(al_car(ExpRes)) of
        true -> {values, (CaseId ++ " " ++ al_cdr(ExpRes)), 0};
        false ->
            Exp = al_cdr(ExpRes),
            CO2 = "xa-compile-air-m4b-elf-o2",
            {values, Err, S1, S2, Sg} = xaf_m_build_run3(Cfg, Td, CaseId, Lp, "xa-compile-air-m4b-elf-packed", CO2),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> {values, Err, 0};
                false -> case (not (S1 =:= Exp)) of
                    true -> {values, (CaseId ++ " adv -O1 oracle mismatch: expected=" ++ Exp ++ " got=" ++ S1), 0};
                    false -> case (not (S2 =:= Exp)) of
                        true -> {values, (CaseId ++ " adv -O2 oracle mismatch: expected=" ++ Exp ++ " got=" ++ S2), 0};
                        false -> case (not (Sg =:= Exp)) of
                            true -> {values, (CaseId ++ " adv GC64K oracle mismatch: expected=" ++ Exp ++ " got=" ++ Sg), 0};
                            false -> EOe = xaf_m_opt_eval_check(
                                Cfg,
                                Td,
                                CaseId,
                                Lp,
                                CO2,
                                Exp,
                                " adv OPT-O2 mismatch: expected=",
                                " adv eval mismatch: expected="
                            ),
                            case (not (EOe =:= nil orelse EOe =:= [])) of
                                true -> {values, EOe, 0};
                                false -> xaf_verify_ir_case_ex(Cfg, CaseId, Lp)
                            end
                        end
                    end
                end
            end
    end.

%% Run the full differential pipeline on a pure case, returning (values err-or-nil deferred-lean-out ir-skips).
%% When defer-lean is set in cfg, runs alien-lean extraction now and returns s1 so live Lean 4 runs in Wave 2 against FuzzPrelude.olean.
% local
% !caps: (!fs !exec !try)
% -spec xaf_verify_pure_case_ex(xafz_cfg(), string(), string(), integer(), string()) -> {string() | nil, string(), integer()}.
xaf_verify_pure_case_ex(Cfg, Td, CaseId, Mode, Lp) ->
    CO1 = case (Mode =:= 5) of
        true -> "xa-compile-air-m4b-elf-contracts";
        false -> "xa-compile-air-m4b-elf-packed"
    end,
    CO2 = case (Mode =:= 5) of
        true -> "xa-compile-air-m4b-elf-contracts-o2";
        false -> "xa-compile-air-m4b-elf-o2"
    end,
    {values, Err, S1, S2, Sg} = xaf_m_build_run3(Cfg, Td, CaseId, Lp, CO1, CO2),
    case (not (Err =:= nil orelse Err =:= [])) of
        true -> {values, Err, "", 0};
        false -> case (not (S1 =:= S2)) of
            true -> {values, (CaseId ++ " -O1 vs -O2 mismatch: O1=" ++ S1 ++ " O2=" ++ S2), "", 0};
            false -> case (not (S1 =:= Sg)) of
                true -> {values, (CaseId ++ " -O2 vs GC64K mismatch: O2=" ++ S2 ++ " GC=" ++ Sg), "", 0};
                false -> EOe = xaf_m_opt_eval_check(Cfg, Td, CaseId, Lp, CO2, S1, " OPT-O2 mismatch: O1=", " eval mismatch: O1="),
                case (not (EOe =:= nil orelse EOe =:= [])) of
                    true -> {values, EOe, "", 0};
                    false ->
                        EAir = case ((Mode =:= 0) orelse (Mode =:= 1)) of
                            true -> xaf_verify_air_eval_case(Cfg, Td, CaseId, Lp, S1);
                            false -> nil
                        end,
                        case (not (EAir =:= nil orelse EAir =:= [])) of
                            true -> {values, EAir, "", 0};
                            false ->
                                {values, EIr, IrSk} = xaf_verify_ir_case_ex(Cfg, CaseId, Lp),
                                case (not (EIr =:= nil orelse EIr =:= [])) of
                                    true -> {values, EIr, "", IrSk};
                                    false -> case (al_truthy(maps:get("lean-oracle", Cfg, nil)) andalso ((Mode =:= 0) orelse (Mode =:= 1))) of
                                        true -> case al_truthy(al_map_get_or(Cfg, "defer-lean", nil)) of
                                            true ->
                                                EEx = xaf_lean_extract_case(maps:get("lean", Cfg, nil), Td, CaseId, Lp),
                                                case (not (EEx =:= nil orelse EEx =:= [])) of
                                                    true -> {values, EEx, "", IrSk};
                                                    false -> {values, nil, S1, IrSk}
                                                end;
                                            false -> {values, xaf_verify_lean_oracle(Cfg, Td, CaseId, Lp, S1), "", IrSk}
                                        end;
                                        false -> {values, nil, "", IrSk}
                                    end
                                end
                        end
                end
            end
        end
    end.

%% Run the full differential pipeline on a pure case: -O1, -O2, GC64K, alien-opt + -O2, alien-eval, AIR-eval (modes 0/1), IR verify, and Lean 4 oracle.
% !caps: (!fs !exec !try)
% -spec xaf_verify_pure_case(xafz_cfg(), string(), string(), integer(), string()) -> string() | nil.
xaf_verify_pure_case(Cfg, Td, CaseId, Mode, Lp) ->
    {values, Err, _Lo, _Sk} = xaf_verify_pure_case_ex(Cfg, Td, CaseId, Mode, Lp),
    Err.

%% Materialize a fuzz case source file and dispatch to adversarial or pure verification, returning (values err-or-nil deferred-lean-out ir-skips).
% local
% !caps: (!fs !exec !try)
% -spec xaf_run_case_ex(xafz_cfg(), string(), string(), integer(), string()) -> {string() | nil, string(), integer()}.
xaf_run_case_ex(Cfg, Td, CaseId, Mode, Src) ->
    Lp = xaf_path_join(Td, (CaseId ++ ".aln")),
    write_file(Lp, Src),
    case (Mode =:= 3) of
        true ->
            {values, Err, IrSk} = xaf_verify_adv_case_ex(Cfg, Td, CaseId, Lp, Src),
            {values, Err, "", IrSk};
        false -> xaf_verify_pure_case_ex(Cfg, Td, CaseId, Mode, Lp)
    end.

%% Advance the (lean ir air) oracle tallies for one case: AIR-eval (and Lean when wanted) cover only the
%% integer/ADT generator modes 0 and 1, IR verification covers every case when enabled.
% local
% -spec xaf_m_bump_counts(any(), any(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xaf_m_bump_counts(WantLean, WantIr, Mode, LeanCnt, IrCnt, AirCnt) ->
    Heavy = ((Mode =:= 0) orelse (Mode =:= 1)),
    {values, case (al_truthy(WantLean) andalso al_truthy(Heavy)) of
    true -> al_wrap((LeanCnt + 1));
    false -> LeanCnt
end, case al_truthy(WantIr) of
    true -> al_wrap((IrCnt + 1));
    false -> IrCnt
end, case al_truthy(Heavy) of
    true -> al_wrap((AirCnt + 1));
    false -> AirCnt
end}.

%% Sequentially execute curated --self-test cases, stopping on the first mismatch while tallying Lean, IR, AIR-eval, and IR-skip counts.
% !caps: (!fs !exec !try)
% -spec xaf_run_curated_loop(xafz_cfg(), string(), xafz_curated_list(), integer(), integer(), integer(), integer()) -> {string() | nil, integer(), integer(), integer(), integer()}.
xaf_run_curated_loop(Cfg, Td, Cases, LeanCnt, IrCnt, AirCnt, IrSkCnt) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> {values, nil, LeanCnt, IrCnt, AirCnt, IrSkCnt};
        false ->
            C = al_car(Cases),
            Mode = al_at(C, 0),
            Cname = al_at(C, 1),
            Src = al_at(C, 2),
            {values, Err, _Lo, IrSk} = xaf_run_case_ex(Cfg, Td, Cname, Mode, Src),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> {values, Err, LeanCnt, IrCnt, AirCnt, al_wrap((IrSkCnt + IrSk))};
                false ->
                    {values, Nlean, Nir, Nair} = xaf_m_bump_counts(
                        al_map_get_or(Cfg, "lean-oracle", nil),
                        al_map_get_or(Cfg, "ir-verify", nil),
                        Mode,
                        LeanCnt,
                        IrCnt,
                        AirCnt
                    ),
                    xaf_run_curated_loop(Cfg, Td, al_cdr(Cases), Nlean, Nir, Nair, al_wrap((IrSkCnt + IrSk)))
            end
    end.

%% Dispatch a PRNG seed and generator mode (0..5 default, 6 opt-in t18a) to the corresponding fuzz program synthesizer.
% -spec xaf_gen_by_mode(integer(), integer()) -> {integer(), string()}.
xaf_gen_by_mode(Seed, Mode) ->
    case Mode of
        0 -> xaf_gen_int_prog(Seed);
        1 -> xaf_gen_adt_prog(Seed);
        2 -> xaf_gen_o2_stress_prog(Seed);
        3 -> xaf_gen_adv_prog(Seed);
        4 -> xaf_gen_jit_stress_prog(Seed);
        6 -> xaf_gen_t18a_prog(Seed);
        _ -> xaf_gen_wave2_prog(Seed)
    end.

%% Sequentially synthesize and differentially verify random fuzz cases cycling across all 6 generator modes.
% !caps: (!fs !exec !try)
% -spec xaf_run_fuzz_loop(xafz_cfg(), string(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> {string() | nil, integer(), integer(), integer(), integer(), integer()}.
xaf_run_fuzz_loop(Cfg, Td, I, Total, Seed, LeanCnt, IrCnt, AirCnt, IrSkCnt) ->
    case (I >= Total) of
        true -> {values, nil, LeanCnt, IrCnt, AirCnt, Seed, IrSkCnt};
        false ->
            Mode = al_mod(I, 6),
            Cid = ("fuzz_" ++ al_str(I)),
            {values, S2, Src} = xaf_gen_by_mode(Seed, Mode),
            {values, Err, _Lo, IrSk} = xaf_run_case_ex(Cfg, Td, Cid, Mode, Src),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> {values, Err, LeanCnt, IrCnt, AirCnt, S2, al_wrap((IrSkCnt + IrSk))};
                false ->
                    {values, Nlean, Nir, Nair} = xaf_m_bump_counts(
                        al_map_get_or(Cfg, "lean-oracle", nil),
                        al_map_get_or(Cfg, "ir-verify", nil),
                        Mode,
                        LeanCnt,
                        IrCnt,
                        AirCnt
                    ),
                    xaf_run_fuzz_loop(Cfg, Td, al_wrap((I + 1)), Total, S2, Nlean, Nir, Nair, al_wrap((IrSkCnt + IrSk)))
            end
    end.

%% Deterministic sampling predicate selecting 25% of JIT-batch cases evenly across all 4 generator modes for Tier-2 seccomp-bpf.
% -spec xaf_jit_t2_sample_p(integer()) -> boolean().
xaf_jit_t2_sample_p(Idx) ->
    (al_mod(Idx, 4) =:= al_mod((Idx bsr 2), 4)).

%% Dispatch a JIT-batch generator mode (0,1,2,4) to a pure synthesizer safe for in-process JIT sandboxing.
% -spec xaf_gen_jit_batch_by_mode(integer(), integer()) -> {integer(), string()}.
xaf_gen_jit_batch_by_mode(Seed, Mode) ->
    case Mode of
        0 -> xaf_gen_int_prog(Seed);
        1 -> xaf_gen_adt_prog(Seed);
        2 -> xaf_gen_o2_stress_prog_ex(Seed, true);
        _ -> xaf_gen_jit_stress_prog(Seed)
    end.

%% Synthesize all JIT-batch cases into one S-expression table while retaining every case for batched alien-eval and sampled cases for GC64K Tier-2 seccomp-bpf.
% -spec xaf_gen_jit_batch_loop(integer(), integer(), integer(), xafz_str_list(), xafz_eval_case_list(), xafz_eval_case_list()) -> {integer(), string(), xafz_eval_case_list(), xafz_eval_case_list()}.
xaf_gen_jit_batch_loop(I, N, Seed, AccLines, EvalCases, T2Cases) ->
    case (I >= N) of
        true -> {values, Seed, string_join(lists:reverse(AccLines), "\n"), lists:reverse(EvalCases), lists:reverse(T2Cases)};
        false ->
            Mode = xaf_nth_list_or([0, 1, 2, 4], al_mod(I, 4), 0),
            {values, S2, Src} = xaf_gen_jit_batch_by_mode(Seed, Mode),
            Datum = ("(" ++ al_str(I) ++ " " ++ format_sexp(Src) ++ " (" ++ Src ++ "))"),
            Ent = al_cons(I, Src),
            Nevs = al_cons(Ent, EvalCases),
            Nt2s = case al_truthy(xaf_jit_t2_sample_p(I)) of
                true -> al_cons(Ent, T2Cases);
                false -> T2Cases
            end,
            xaf_gen_jit_batch_loop(al_wrap((I + 1)), N, S2, al_cons(Datum, AccLines), Nevs, Nt2s)
    end.

%% Return the Alien driver source executed inside --jit-aln for Tier-1 + Tier-2 normal runs and GC64K Tier-1 runs.
% -spec xaf_jit_batch_driver_src() -> string().
xaf_jit_batch_driver_src() ->
    string_join(
        [
            "(def xaf-jb-ok-p (r)",
            "  (and (vecp r) (and (fx>= (len r) 2) (eq (at r 0) 'ok))))",
            "(def xaf-jb-loop (cases idx total t2-cnt run-t2) (!io !jit)",
            "  (if (null cases)",
            "    (progn",
            "      (print (cat \"BATCH_OK \" (str total) \" \" (str t2-cnt)))",
            "      0)",
            "    (let* ((ent (car cases))",
            "           (cid (nth 0 ent))",
            "           (src-str (nth 1 ent))",
            "           (forms (nth 2 ent))",
            "           (r1 (xa-jit-sandbox forms \"fuzz-main\" nil \"none\" 16777216 500000)))",
            "      (if (not (xaf-jb-ok-p r1))",
            "        (progn",
            "          (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 JIT failed: \" (format-sexp r1)))",
            "          1)",
            "        (let ((s1 (format-sexp (at r1 1)))",
            "              (do-t2 (and run-t2 (fx= (fxmod cid 4) (fxmod (fxshr cid 2) 4)))))",
            "          (if (not do-t2)",
            "            (progn",
            "              (print (cat \"CASE \" (str cid) \" \" s1))",
            "              (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) t2-cnt run-t2))",
            "            (let ((r2 (xa-jit-sandbox-isolated src-str \"fuzz-main\" nil \"none\" 16777216 500000 5000)))",
            "              (if (not (xaf-jb-ok-p r2))",
            "                (progn",
            "                  (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier2 seccomp JIT failed: \" (format-sexp r2)))",
            "                  1)",
            "                (let ((s2 (format-sexp (at r2 1))))",
            "                  (if (not (equal s1 s2))",
            "                    (progn",
            "                      (print (cat \"BATCH_ERR jit_batch_\" (str cid) \" Tier1 vs Tier2 seccomp mismatch: T1=\" s1 \" T2=\" s2))",
            "                      1)",
            "                    (progn",
            "                      (print (cat \"CASE \" (str cid) \" \" s1))",
            "                      (xaf-jb-loop (cdr cases) (fx+ idx 1) (fx+ total 1) (fx+ t2-cnt 1) run-t2))))))))))))",
            "(def xaf-jit-batch-run (cases) (!io !jit)",
            "  (xaf-jb-loop cases 0 0 0 t))",
            "(def xaf-jit-batch-run-t1 (cases) (!io !jit)",
            "  (xaf-jb-loop cases 0 0 0 nil))"
        ],
        "\n"
    ).

%% Parse CASE, BATCH_OK, and BATCH_ERR lines from the JIT batch driver and verify exact case and Tier-2 counts.
% -spec xaf_parse_batch_out_loop(string(), integer(), integer(), integer(), integer(), xafz_str_map(), boolean(), integer()) -> {boolean(), xafz_str_map(), integer(), string() | nil}.
xaf_parse_batch_out_loop(Text, I, N, ExpN, ExpT2, ResMap, OkP, T2Cnt) ->
    case (I >= N) of
        true ->
            case (al_truthy(OkP) andalso (al_len(ResMap) =:= ExpN)) of
                true -> {values, true, ResMap, T2Cnt, nil};
                false -> {values, nil, ResMap, T2Cnt, ("jit-batch incomplete output: parsed=" ++ al_str(al_len(ResMap)) ++ " expected=" ++ al_str(ExpN))}
            end;
        false ->
            Nl = xaf_find_nl(Text, I, N),
            Line = xaf_trim(al_sub(Text, I, Nl)),
            Ln = al_len(Line),
            Nxt = case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end,
            case ((Ln >= 10) andalso (al_sub(Line, 0, 10) =:= "BATCH_ERR ")) of
                true -> {values, nil, ResMap, T2Cnt, al_sub(Line, 10, Ln)};
                false -> case ((Ln >= 5) andalso (al_sub(Line, 0, 5) =:= "CASE ")) of
                    true -> Sp = string_find(Line, " ", 5),
                    case (Sp =< 5) of
                        true -> {values, nil, ResMap, T2Cnt, ("malformed CASE line: " ++ xaf_trunc(Line, 160))};
                        false ->
                            CidS = al_sub(Line, 5, Sp),
                            ValS = xaf_trim(al_sub(Line, al_wrap((Sp + 1)), Ln)),
                            xaf_parse_batch_out_loop(Text, Nxt, N, ExpN, ExpT2, al_put(ResMap, CidS, ValS), OkP, T2Cnt)
                    end;
                    false -> case ((Ln >= 9) andalso (al_sub(Line, 0, 9) =:= "BATCH_OK ")) of
                        true -> Sp_1 = string_find(Line, " ", 9),
                        case (Sp_1 =< 9) of
                            true -> {values, nil, ResMap, T2Cnt, ("malformed BATCH_OK line: " ++ xaf_trunc(Line, 160))};
                            false ->
                                CntN = xaf_parse_uint(al_sub(Line, 9, Sp_1)),
                                T2N = xaf_parse_uint(xaf_trim(al_sub(Line, al_wrap((Sp_1 + 1)), Ln))),
                                case ((CntN =:= nil orelse CntN =:= []) orelse
                                    (T2N =:= nil orelse T2N =:= []) orelse
                                    (not ((CntN =:= ExpN) andalso (T2N =:= ExpT2)))) of
                                    true -> {values, nil, ResMap, T2Cnt, ("unexpected BATCH_OK counts: " ++ xaf_trunc(Line, 160))};
                                    false -> xaf_parse_batch_out_loop(Text, Nxt, N, ExpN, ExpT2, ResMap, true, T2N)
                                end
                        end;
                        false -> xaf_parse_batch_out_loop(Text, Nxt, N, ExpN, ExpT2, ResMap, OkP, T2Cnt)
                    end
                end
            end
    end.

%% Compare two JIT result maps for every case index 0..n-1, returning nil on exact parity or the first mismatch diagnostic.
% -spec xaf_diff_res_maps(xafz_str_map(), xafz_str_map(), integer(), integer(), string()) -> string() | nil.
xaf_diff_res_maps(M1, M2, I, N, Label) ->
    case (I >= N) of
        true -> nil;
        false ->
            K = al_str(I),
            V1 = al_map_get_or(M1, K, ""),
            V2 = al_map_get_or(M2, K, ""),
            case (not maps:is_key(K, M1)) of
                true -> ("jit_batch_" ++ K ++ " missing from Run 1 map");
                false -> case (not maps:is_key(K, M2)) of
                    true -> ("jit_batch_" ++ K ++ " missing from " ++ Label ++ " map");
                    false -> case (not (V1 =:= V2)) of
                        true -> ("jit_batch_" ++ K ++ " Run 1 vs " ++ Label ++ " mismatch: NORM=" ++ V1 ++ " " ++ Label ++ "=" ++ V2);
                        false -> xaf_diff_res_maps(M1, M2, al_wrap((I + 1)), N, Label)
                    end
                end
            end
    end.

%% Emit bytes 0..I of N in little-endian order, consing from the most significant byte down.
% local
% -spec xaf_m_wire_le(integer(), integer(), xafz_str_list()) -> string().
xaf_m_wire_le(N, I, Acc) ->
    case (I < 0) of
        true -> bytes_concat(Acc);
        false ->
            xaf_m_wire_le(
                N,
                al_wrap((I - 1)),
                al_cons(bytes_byte(((N bsr (al_wrap((I * 8)) band 63)) band 255)), Acc)
            )
    end.

%% Encode a 32-bit unsigned little-endian integer into 4 wire bytes for --sandbox-worker IPC.
% -spec xaf_wire_u32(integer()) -> string().
xaf_wire_u32(N) ->
    xaf_m_wire_le(N, 3, nil).

%% Encode a signed 64-bit little-endian fixnum value into 8 wire bytes for --sandbox-worker IPC.
% -spec xaf_wire_i64(integer()) -> string().
xaf_wire_i64(N) ->
    xaf_m_wire_le(N, 7, nil).

%% Encode a string in rt_msg_encode wire format (tag 3 + u32 length + raw bytes).
% -spec xaf_wire_str(string()) -> string().
xaf_wire_str(S) ->
    bytes_concat([bytes_byte(3), xaf_wire_u32(al_len(S)), S]).

%% Encode a fixnum in rt_msg_encode wire format (tag 1 + i64 LE).
% -spec xaf_wire_fix(integer()) -> string().
xaf_wire_fix(N) ->
    bytes_concat([bytes_byte(1), xaf_wire_i64(N)]).

%% Decode a 32-bit unsigned little-endian integer from raw wire bytes at off.
% -spec xaf_wire_dec_u32(string(), integer()) -> integer().
xaf_wire_dec_u32(S, Off) ->
    (al_at(S, Off) bor (al_wrap((al_at(S, al_wrap((Off + 1))) bsl 8)) bor (al_wrap((al_at(S, al_wrap((Off + 2))) bsl 16)) bor al_wrap((al_at(S, al_wrap((Off + 3))) bsl 24))))).

%% Build a length-prefixed --sandbox-worker request frame running (format-sexp (fuzz-main)) under seccomp-bpf.
% -spec xaf_wire_sbw_req(string()) -> string().
xaf_wire_sbw_req(Src) ->
    Src2 = (Src ++ "\n(def __xaf-t2-str () (format-sexp (fuzz-main)))"),
    Payload = bytes_concat(
        [
            bytes_byte(6),
            xaf_wire_u32(5),
            xaf_wire_str(Src2),
            xaf_wire_str("__xaf-t2-str"),
            bytes_byte(0),
            xaf_wire_fix(16777216),
            xaf_wire_fix(500000)
        ]
    ),
    bytes_concat([xaf_wire_u32(al_len(Payload)), Payload]).

%% Strictly decode a length-prefixed --sandbox-worker #(sym str) reply frame into (t . (sym-str . val-str)) or (nil . err).
% -spec xaf_wire_dec_sbw_reply(string()) -> xafz_ok_any().
xaf_wire_dec_sbw_reply(Raw) ->
    Rlen = al_len(Raw),
    case (Rlen < 15) of
        true -> al_cons(nil, ("truncated sandbox-worker reply bytes=" ++ al_str(Rlen)));
        false ->
            Plen = xaf_wire_dec_u32(Raw, 0),
            case (not (Rlen =:= al_wrap((4 + Plen)))) of
                true -> al_cons(nil, ("sandbox-worker reply length mismatch header=" ++ al_str(Plen) ++ " actual=" ++ al_str(al_wrap((Rlen - 4)))));
                false -> case (not (al_at(Raw, 4) =:= 6)) of
                    true -> al_cons(nil, ("sandbox-worker reply expected vec tag 6, got " ++ al_str(al_at(Raw, 4))));
                    false -> case (not (xaf_wire_dec_u32(Raw, 5) =:= 2)) of
                        true -> al_cons(nil, ("sandbox-worker reply expected vec len 2, got " ++ al_str(xaf_wire_dec_u32(Raw, 5))));
                        false -> case (not (al_at(Raw, 9) =:= 4)) of
                            true -> al_cons(nil, ("sandbox-worker reply expected sym tag 4, got " ++ al_str(al_at(Raw, 9))));
                            false -> S0len = xaf_wire_dec_u32(Raw, 10),
                            P1 = al_wrap((14 + S0len)),
                            case ((S0len < 0) orelse (al_wrap((P1 + 5)) > Rlen)) of
                                true -> al_cons(nil, "sandbox-worker reply symbol length out of bounds");
                                false ->
                                    SymS = al_sub(Raw, 14, P1),
                                    case (not (al_at(Raw, P1) =:= 3)) of
                                        true -> al_cons(nil, ("sandbox-worker reply expected str tag 3, got " ++ al_str(al_at(Raw, P1))));
                                        false ->
                                            S1len = xaf_wire_dec_u32(Raw, al_wrap((P1 + 1))),
                                            P2 = al_wrap((P1 + 5)),
                                            case ((S1len < 0) orelse (not (al_wrap((P2 + S1len)) =:= Rlen))) of
                                                true -> al_cons(nil, "sandbox-worker reply string length mismatch");
                                                false -> [true | al_cons(SymS, al_sub(Raw, P2, Rlen))]
                                            end
                                    end
                            end
                        end
                    end
                end
            end
    end.

%% Run every sampled Tier-2 case directly under comp --sandbox-worker --gc-size 65536 and assert exact parity with Run 1.
% !caps: !exec
% -spec xaf_verify_jit_t2_gc64k_loop(string(), xafz_eval_case_list(), xafz_str_map(), integer()) -> {string() | nil, integer()}.
xaf_verify_jit_t2_gc64k_loop(Comp, T2Cases, ResMap, Checked) ->
    case (T2Cases =:= nil orelse T2Cases =:= []) of
        true -> {values, nil, Checked};
        false ->
            Ent = al_car(T2Cases),
            CidS = al_str(al_car(Ent)),
            Src = al_cdr(Ent),
            Frame = xaf_wire_sbw_req(Src),
            Res = sys_exec([Comp, "--sandbox-worker", "--gc-size", "65536"], Frame),
            Rc = al_nth(0, Res),
            Out = al_nth(1, Res),
            Err = al_nth(2, Res),
            case ((Rc < 0) orelse (Rc >= 128)) of
                true -> {values, ("jit_batch_" ++ CidS ++ " Tier2 GC64K seccomp SIGNAL CRASH rc=" ++ al_str(Rc) ++ " err=" ++ xaf_trunc(Err, 160)), Checked};
                false -> case (not (Rc =:= 0)) of
                    true -> {values, ("jit_batch_" ++ CidS ++ " Tier2 GC64K seccomp failed rc=" ++ al_str(Rc) ++ " err=" ++ xaf_trunc(Err, 160)), Checked};
                    false -> Dec = xaf_wire_dec_sbw_reply(Out),
                    case al_null(al_car(Dec)) of
                        true -> {values, ("jit_batch_" ++ CidS ++ " Tier2 GC64K seccomp bad reply: " ++ al_cdr(Dec)), Checked};
                        false ->
                            SymS = al_car(al_cdr(Dec)),
                            ValS = al_cdr(al_cdr(Dec)),
                            Exp = al_map_get_or(ResMap, CidS, ""),
                            case (SymS =:= "err") of
                                true -> {values, ("jit_batch_" ++ CidS ++ " Tier2 GC64K seccomp error: " ++ ValS), Checked};
                                false -> case (not (SymS =:= "ok")) of
                                    true -> {values, ("jit_batch_" ++ CidS ++ " Tier2 GC64K seccomp unexpected tag: " ++ SymS), Checked};
                                    false -> case (not (ValS =:= Exp)) of
                                        true -> {values, ("jit_batch_" ++ CidS ++ " Tier1 vs Tier2 GC64K seccomp mismatch: T1=" ++ Exp ++ " T2_GC64K=" ++ ValS), Checked};
                                        false -> xaf_verify_jit_t2_gc64k_loop(Comp, al_cdr(T2Cases), ResMap, al_wrap((Checked + 1)))
                                    end
                                end
                            end
                    end
                end
            end
    end.

%% Split up to k elements off the front of a JIT-batch case list for chunked alien-eval verification.
% -spec xaf_take_chunk(xafz_eval_case_list(), integer(), xafz_eval_case_list()) -> {xafz_eval_case_list(), xafz_eval_case_list()}.
xaf_take_chunk(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> {values, lists:reverse(Acc), Xs};
        false -> xaf_take_chunk(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Build one module-isolated Alien source file evaluating a chunk of JIT-batch cases inside alien-eval without name/builtin collisions.
% -spec xaf_build_eval_chunk_src(xafz_eval_case_list(), xafz_str_list(), xafz_str_list(), integer()) -> string().
xaf_build_eval_chunk_src(Chunk, ModLines, CallLines, Cnt) ->
    case (Chunk =:= nil orelse Chunk =:= []) of
        true ->
            string_join(
                [
                    string_join(lists:reverse(ModLines), "\n"),
                    "(def xaf-ev-batch-run () !io",
                    "  (progn",
                    string_join(lists:reverse(CallLines), "\n"),
                    ("    (print \"EVAL_OK " ++ al_str(Cnt) ++ "\")"),
                    "    0))"
                ],
                "\n"
            );
        false ->
            Ent = al_car(Chunk),
            CidS = al_str(al_car(Ent)),
            Src = al_cdr(Ent),
            Mname = ("c" ++ CidS),
            Mdef = ("(module " ++ Mname ++ " (export fuzz-main)\n" ++ Src ++ "\n)\n(import " ++ Mname ++ " :as " ++ Mname ++ ")"),
            Cline = ("    (print (cat \"CASE " ++ CidS ++ " \" (format-sexp (" ++ Mname ++ "/fuzz-main))))"),
            xaf_build_eval_chunk_src(
                al_cdr(Chunk),
                al_cons(Mdef, ModLines),
                al_cons(Cline, CallLines),
                al_wrap((Cnt + 1))
            )
    end.

%% Parse batched alien-eval CASE/EVAL_OK lines, asserting every case in the chunk is unique across chunks and matches JIT Tier-1 exactly.
% -spec xaf_parse_eval_chunk_out(string(), integer(), integer(), integer(), xafz_str_map(), xafz_str_map(), integer(), boolean()) -> {string() | nil, xafz_str_map()}.
xaf_parse_eval_chunk_out(Text, I, N, ExpN, ResMap, Seen, GotN, OkP) ->
    case (I >= N) of
        true ->
            case (al_truthy(OkP) andalso (GotN =:= ExpN)) of
                true -> {values, nil, Seen};
                false -> {values, ("jit-batch alien-eval incomplete output: parsed=" ++ al_str(GotN) ++ " expected=" ++ al_str(ExpN)), Seen}
            end;
        false ->
            Nl = xaf_find_nl(Text, I, N),
            Line = xaf_trim(al_sub(Text, I, Nl)),
            Ln = al_len(Line),
            Nxt = case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end,
            case ((Ln >= 5) andalso (al_sub(Line, 0, 5) =:= "CASE ")) of
                true -> Sp = string_find(Line, " ", 5),
                case (Sp =< 5) of
                    true -> {values, ("jit-batch alien-eval malformed CASE line: " ++ xaf_trunc(Line, 160)), Seen};
                    false ->
                        CidS = al_sub(Line, 5, Sp),
                        EvS = xaf_trim(al_sub(Line, al_wrap((Sp + 1)), Ln)),
                        case (not maps:is_key(CidS, ResMap)) of
                            true -> {values, ("jit_batch_" ++ CidS ++ " missing JIT result for eval cross-check"), Seen};
                            false -> case maps:is_key(CidS, Seen) of
                                true -> {values, ("jit_batch_" ++ CidS ++ " duplicate eval output"), Seen};
                                false -> case (not (EvS =:= al_map_get_or(ResMap, CidS, ""))) of
                                    true -> {values, ("jit_batch_" ++ CidS ++ " JIT vs alien-eval mismatch: JIT=" ++ al_map_get_or(ResMap, CidS, "") ++ " EVAL=" ++ EvS), Seen};
                                    false -> xaf_parse_eval_chunk_out(
                                        Text,
                                        Nxt,
                                        N,
                                        ExpN,
                                        ResMap,
                                        al_put(Seen, CidS, "1"),
                                        al_wrap((GotN + 1)),
                                        OkP
                                    )
                                end
                            end
                        end
                end;
                false -> case ((Ln >= 8) andalso (al_sub(Line, 0, 8) =:= "EVAL_OK ")) of
                    true -> CntN = xaf_parse_uint(xaf_trim(al_sub(Line, 8, Ln))),
                    case ((CntN =:= nil orelse CntN =:= []) orelse (not (CntN =:= ExpN))) of
                        true -> {values, ("jit-batch alien-eval unexpected EVAL_OK count: " ++ xaf_trunc(Line, 160)), Seen};
                        false -> xaf_parse_eval_chunk_out(Text, Nxt, N, ExpN, ResMap, Seen, GotN, true)
                    end;
                    false -> xaf_parse_eval_chunk_out(Text, Nxt, N, ExpN, ResMap, Seen, GotN, OkP)
                end
            end
    end.

%% Cross-check 100% of JIT-batch cases against standalone alien-eval in module-isolated chunks of 50 with a custom file prefix.
% local
% !caps: (!fs !exec)
% -spec xaf_verify_jit_eval_batched_pfx(string(), string(), string(), xafz_eval_case_list(), xafz_str_map(), xafz_str_map(), integer(), integer()) -> {string() | nil, integer()}.
xaf_verify_jit_eval_batched_pfx(EvalBin, Td, Pfx, EvalCases, ResMap, Seen, ChunkIdx, Checked) ->
    case (EvalCases =:= nil orelse EvalCases =:= []) of
        true -> {values, nil, Checked};
        false ->
            {values, Chunk, Rem} = xaf_take_chunk(EvalCases, 50, nil),
            Cn = xaf_list_len(Chunk),
            Lp = xaf_path_join(Td, (Pfx ++ al_str(ChunkIdx) ++ ".aln")),
            Csrc = xaf_build_eval_chunk_src(Chunk, nil, nil, 0),
            write_file(Lp, Csrc),
            {values, Okev, Outev} = xaf_run_cmd(
                [EvalBin, "--eval-file", Lp, "--call", "xaf-ev-batch-run"],
                ("jit-batch alien-eval chunk " ++ al_str(ChunkIdx))
            ),
            case (Okev =:= nil orelse Okev =:= []) of
                true -> {values, Outev, Checked};
                false ->
                    {values, Perr, Seen2} = xaf_parse_eval_chunk_out(Outev, 0, al_len(Outev), Cn, ResMap, Seen, 0, nil),
                    case (not (Perr =:= nil orelse Perr =:= [])) of
                        true -> {values, Perr, Checked};
                        false ->
                            xaf_verify_jit_eval_batched_pfx(
                                EvalBin,
                                Td,
                                Pfx,
                                Rem,
                                ResMap,
                                Seen2,
                                al_wrap((ChunkIdx + 1)),
                                al_wrap((Checked + Cn))
                            )
                    end
            end
    end.

%% Execute one sharded slice [start-i .. end-i) of the JIT batch across Tier-1/Tier-2, GC64K Tier-1, GC64K Tier-2 seccomp-bpf, and alien-eval.
% local
% !caps: (!fs !exec)
% -spec xaf_run_jit_shard(xafz_cfg(), string(), string(), integer(), integer(), integer(), string(), xafz_eval_case_list(), xafz_eval_case_list()) -> {string() | nil, integer(), integer()}.
xaf_run_jit_shard(Cfg, Td, DrvLp, ShardId, StartI, EndI, DataSrc, EvalCases, T2Cases) ->
    Comp = maps:get("compiler", Cfg, nil),
    EvalBin = maps:get("eval", Cfg, nil),
    ShardN = al_wrap((EndI - StartI)),
    ExpT2 = xaf_list_len(T2Cases),
    DataLp = xaf_path_join(Td, ("jit_batch_s" ++ al_str(ShardId) ++ ".aln")),
    write_file(DataLp, DataSrc),
    {values, Ok1, Out1} = xaf_run_cmd(
        [Comp, "--jit-aln", DrvLp, "--call", "xaf-jit-batch-run", "--aln-file-arg", DataLp],
        "jit-batch Run 1 (Tier1 + Tier2 seccomp)"
    ),
    case (Ok1 =:= nil orelse Ok1 =:= []) of
        true -> {values, Out1, 0, 0};
        false ->
            {values, Pok1, ResMap, T2Cnt, Perr1} = xaf_parse_batch_out_loop(Out1, 0, al_len(Out1), ShardN, ExpT2, #{}, nil, 0),
            case (Pok1 =:= nil orelse Pok1 =:= []) of
                true -> {values, ("jit-batch Run 1 failed: " ++ case Perr1 of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "unknown" end), 0, 0};
                false ->
                    {values, Ok2, Out2} = xaf_run_cmd(
                        [
                            Comp,
                            "--gc-size",
                            "65536",
                            "--jit-aln",
                            DrvLp,
                            "--call",
                            "xaf-jit-batch-run-t1",
                            "--aln-file-arg",
                            DataLp
                        ],
                        "jit-batch Run 2 (GC64K Tier1)"
                    ),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> {values, Out2, 0, 0};
                        false ->
                            {values, Pok2, ResMap2, _T22, Perr2} = xaf_parse_batch_out_loop(Out2, 0, al_len(Out2), ShardN, 0, #{}, nil, 0),
                            case (Pok2 =:= nil orelse Pok2 =:= []) of
                                true -> {values, ("jit-batch Run 2 failed: " ++ case Perr2 of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> "unknown" end), 0, 0};
                                false ->
                                    Derr = xaf_diff_res_maps(ResMap, ResMap2, StartI, EndI, "GC64K_T1"),
                                    case (not (Derr =:= nil orelse Derr =:= [])) of
                                        true -> {values, Derr, 0, 0};
                                        false ->
                                            {values, Et2, T2GcCnt} = xaf_verify_jit_t2_gc64k_loop(Comp, T2Cases, ResMap, 0),
                                            case (not (Et2 =:= nil orelse Et2 =:= [])) of
                                                true -> {values, Et2, 0, 0};
                                                false -> case (not (T2GcCnt =:= T2Cnt)) of
                                                    true -> {values, ("jit-batch Tier2 GC64K count mismatch: expected=" ++ al_str(T2Cnt) ++ " got=" ++ al_str(T2GcCnt)), 0, 0};
                                                    false -> {values, Eev, JeCnt} = xaf_verify_jit_eval_batched_pfx(
                                                        EvalBin,
                                                        Td,
                                                        ("jit_ev_s" ++ al_str(ShardId) ++ "_chunk_"),
                                                        EvalCases,
                                                        ResMap,
                                                        #{},
                                                        0,
                                                        0
                                                    ),
                                                    case (not (Eev =:= nil orelse Eev =:= [])) of
                                                        true -> {values, Eev, 0, 0};
                                                        false -> {values, nil, T2Cnt, JeCnt}
                                                    end
                                                end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Execute the fast JIT batch harness across normal Tier-1/Tier-2, GC64K Tier-1, real GC64K Tier-2 seccomp-bpf, and 100% batched alien-eval oracle.
% !caps: (!fs !exec)
% -spec xaf_run_jit_batch(xafz_cfg(), string(), integer(), integer()) -> {string() | nil, integer(), integer()}.
xaf_run_jit_batch(Cfg, Td, JitN, Seed) ->
    case (JitN =< 0) of
        true -> {values, nil, 0, 0};
        false ->
            DrvLp = xaf_path_join(Td, "jit_batch_drv.aln"),
            {values, _S2, DataSrc, EvalCases, T2Cases} = xaf_gen_jit_batch_loop(0, JitN, (Seed bxor 1659781337), nil, nil, nil),
            write_file(DrvLp, xaf_jit_batch_driver_src()),
            xaf_run_jit_shard(Cfg, Td, DrvLp, 0, 0, JitN, DataSrc, EvalCases, T2Cases)
    end.

%% Return the smaller of two fixnum integers.
% -spec xaf_min2(integer(), integer()) -> integer().
xaf_min2(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Pack the read-only worker tool paths, flags, and prelude/driver settings into a map for actor pool workers.
% -spec xaf_worker_cfg(string(), string(), string(), string(), string(), boolean(), string(), any(), boolean(), boolean(), any(), boolean(), string(), string()) -> xafz_cfg().
xaf_worker_cfg(Comp, OptBin, EvalBin, AirEvalBin, IrVer, IrVerify, LeanTool, LeanBin, LeanOracle, DeferLean, PreludePrefix, PreludeOk, LeanPathEnv, JitDrv) ->
    M = #{},
    M_1 = al_put(M, "compiler", Comp),
    M_2 = al_put(M_1, "opt", OptBin),
    M_3 = al_put(M_2, "eval", EvalBin),
    M_4 = al_put(M_3, "air-eval", AirEvalBin),
    M_5 = al_put(M_4, "ir-verifier", IrVer),
    M_6 = al_put(M_5, "ir-verify", IrVerify),
    M_7 = al_put(M_6, "lean", LeanTool),
    M_8 = al_put(M_7, "lean-bin", LeanBin),
    M_9 = al_put(M_8, "lean-oracle", LeanOracle),
    M_10 = al_put(M_9, "defer-lean", DeferLean),
    M_11 = al_put(M_10, "prelude-prefix", PreludePrefix),
    M_12 = al_put(M_11, "prelude-ok", PreludeOk),
    M_13 = al_put(M_12, "lean-path-env", LeanPathEnv),
    M_14 = al_put(M_13, "jit-drv", JitDrv),
    M_14.

%% Execute one queued pool job (case, JIT shard, Lean prelude compile, or deferred Lean oracle check) inside a worker actor.
% !caps: (!fs !exec !try)
% -spec xaf_exec_pool_job(xafz_cfg(), string(), list()) -> xafz_worker_res().
xaf_exec_pool_job(Cfg, Td, Job) ->
    Kind = al_nth(0, Job),
    Idx = al_nth(1, Job),
    case (Kind =:= 'case') of
        true -> Cid = al_nth(2, Job),
        Mode = al_nth(3, Job),
        Src = al_nth(4, Job),
        {values, Err, LeanOut, IrSk} = xaf_run_case_ex(Cfg, Td, Cid, Mode, Src),
        al_vec([Idx, Cid, Err, IrSk, 0, LeanOut]);
        false -> case (Kind =:= 'jit-shard') of
            true -> Sid = al_nth(2, Job),
            SStart = al_nth(3, Job),
            SEnd = al_nth(4, Job),
            Dsrc = al_nth(5, Job),
            Evs = al_nth(6, Job),
            T2s = al_nth(7, Job),
            {values, Err_1, T2N, JeN} = xaf_run_jit_shard(Cfg, Td, maps:get("jit-drv", Cfg, nil), Sid, SStart, SEnd, Dsrc, Evs, T2s),
            al_vec([Idx, ("jit-shard-" ++ al_str(Sid)), Err_1, T2N, JeN, ""]);
            false -> case (Kind =:= 'lean-prelude') of
                true -> Ok = xaf_compile_lean_prelude(maps:get("lean-bin", Cfg, nil), Td),
                al_vec([
                    Idx,
                    "lean-prelude",
                    case al_truthy(Ok) of
                        true -> nil;
                        false -> "prelude-fallback"
                    end,
                    0,
                    0,
                    ""
                ]);
                false -> case (Kind =:= 'lean-check') of
                    true -> Cid_1 = al_nth(2, Job),
                    NativeOut = al_nth(3, Job),
                    Err_2 = xaf_lean_check_extracted(
                        maps:get("lean-bin", Cfg, nil),
                        Td,
                        Cid_1,
                        NativeOut,
                        al_map_get_or(Cfg, "prelude-prefix", nil),
                        al_map_get_or(Cfg, "prelude-ok", nil),
                        al_map_get_or(Cfg, "lean-path-env", "")
                    ),
                    al_vec([Idx, Cid_1, Err_2, 0, 0, ""]);
                    false -> JitN = al_nth(2, Job),
                    SeedAfter = al_nth(3, Job),
                    {values, Err_3, T2N_1, JeN_1} = xaf_run_jit_batch(Cfg, Td, JitN, SeedAfter),
                    al_vec([Idx, "jit-batch", Err_3, T2N_1, JeN_1, ""])
                end
            end
        end
    end.

%% Extract the job index and human-readable case id for active-worker tracking and crash attribution.
% -spec xaf_job_meta(list()) -> xafz_job_meta_t().
xaf_job_meta(Job) ->
    Kind = al_nth(0, Job),
    Idx = al_nth(1, Job),
    case ((Kind =:= 'case') orelse (Kind =:= 'lean-check')) of
        true -> al_vec([Idx, al_nth(2, Job)]);
        false -> case (Kind =:= 'lean-prelude') of
            true -> al_vec([Idx, "lean-prelude"]);
            false -> case (Kind =:= 'jit-shard') of
                true -> al_vec([Idx, ("jit-shard-" ++ al_str(al_nth(2, Job)))]);
                false -> al_vec([Idx, "jit-batch"])
            end
        end
    end.

%% Receive fuzz jobs from the coordinator, run each under xa-try, and send tagged results back until nil shutdown.
% !caps: (!actors !fs !exec !try)
% -spec xaf_pool_worker_loop(pid(), xafz_cfg(), string()) -> any().
xaf_pool_worker_loop(Parent, Cfg, Td) ->
    Cont = receive
        nil -> nil;
        Job -> Tr = al_try(fun() -> xaf_exec_pool_job(Cfg, Td, Job) end),
        Res = case ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_vec_get_or(Tr, 0, nil) =:= ok)) of
            true -> al_vec_get_or(Tr, 1, nil);
            false ->
                Meta = xaf_job_meta(Job),
                Idx = al_at(Meta, 0),
                Cid = al_at(Meta, 1),
                al_vec([Idx, Cid, ("fuzz worker exception: " ++ al_str(al_vec_get_or(Tr, 1, nil))), 0, 0, ""])
        end,
        (Parent ! al_cons(self(), Res)),
        true
    end,
    case al_truthy(Cont) of
        true -> xaf_pool_worker_loop(Parent, Cfg, Td);
        false -> nil
    end.

%% Actor entrypoint that reconstructs worker config from spawn arguments and enters the job loop.
% !caps: (!actors !fs !exec !try)
% -spec xaf_pool_worker(pid(), string(), string(), string(), string(), string(), string(), boolean(), string(), any(), boolean(), boolean(), any(), boolean(), string(), string()) -> any().
xaf_pool_worker(Parent, Td, Comp, OptBin, EvalBin, AirEvalBin, IrVer, IrVerify, LeanTool, LeanBin, LeanOracle, DeferLean, PreludePrefix, PreludeOk, LeanPathEnv, JitDrv) ->
    Cfg = xaf_worker_cfg(
        Comp,
        OptBin,
        EvalBin,
        AirEvalBin,
        IrVer,
        IrVerify,
        LeanTool,
        LeanBin,
        LeanOracle,
        DeferLean,
        PreludePrefix,
        PreludeOk,
        LeanPathEnv,
        JitDrv
    ),
    xaf_pool_worker_loop(Parent, Cfg, Td).

%% Spawn and monitor n worker actors for bounded parallel fuzz execution.
% !caps: (!actors !fs !exec !try)
% -spec xaf_spawn_pool_workers(pid(), integer(), string(), xafz_cfg(), xafz_pid_list()) -> xafz_pid_list().
xaf_spawn_pool_workers(Parent, N, Td, Cfg, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            Pid = spawn(fun() -> xaf_pool_worker(Parent, Td, maps:get("compiler", Cfg, nil), maps:get("opt", Cfg, nil), maps:get("eval", Cfg, nil), maps:get("air-eval", Cfg, nil), maps:get("ir-verifier", Cfg, nil), maps:get("ir-verify", Cfg, nil), maps:get("lean", Cfg, nil), maps:get("lean-bin", Cfg, nil), maps:get("lean-oracle", Cfg, nil), al_map_get_or(Cfg, "defer-lean", nil), al_map_get_or(Cfg, "prelude-prefix", nil), al_map_get_or(Cfg, "prelude-ok", nil), al_map_get_or(Cfg, "lean-path-env", ""), al_map_get_or(Cfg, "jit-drv", "")) end),
            erlang:monitor(process, Pid),
            xaf_spawn_pool_workers(Parent, al_wrap((N - 1)), Td, Cfg, al_cons(Pid, Acc))
    end.

%% Build a PID-to-bool membership map tracking monitored pool workers for clean DOWN draining between waves.
% local
% -spec xaf_init_live_pids(xafz_pid_list(), #{pid() => boolean()}) -> #{pid() => boolean()}.
xaf_init_live_pids(Pids, Acc) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> Acc;
        false -> xaf_init_live_pids(al_cdr(Pids), al_put(Acc, al_car(Pids), true))
    end.

%% Drain remaining worker monitor DOWN notices so none leak across Wave 1 and Wave 2.
% local
% !caps: !actors
% -spec xaf_drain_worker_downs(#{pid() => boolean()}) -> any().
xaf_drain_worker_downs(Live) ->
    case (al_len(Live) =< 0) of
        true -> nil;
        false ->
            Wpid = receive
                [down, P, _] ->
                    case maps:is_key(P, Live) of
                        true -> P;
                        false -> error(invalid_message)
                    end
            end,
            xaf_drain_worker_downs(maps:remove(Wpid, Live))
    end.

%% Prime each spawned worker actor with its first queued job (or nil if fewer jobs than workers).
% !caps: !actors
% -spec xaf_dispatch_init(xafz_pid_list(), xafz_job_list(), integer(), xafz_active_map()) -> {xafz_job_list(), integer(), xafz_active_map()}.
xaf_dispatch_init(Pids, Jobs, Pending, Active) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> {values, Jobs, Pending, Active};
        false -> case (Jobs =:= nil orelse Jobs =:= []) of
            true -> (al_car(Pids) ! nil),
            xaf_dispatch_init(al_cdr(Pids), nil, Pending, Active);
            false -> Wpid = al_car(Pids),
            Job = al_car(Jobs),
            (Wpid ! Job),
            xaf_dispatch_init(
                al_cdr(Pids),
                al_cdr(Jobs),
                al_wrap((Pending + 1)),
                al_put(Active, Wpid, xaf_job_meta(Job))
            )
        end
    end.

%% Mark all remaining undispatched jobs as failed when no live workers remain after worker crashes.
% -spec xaf_fail_queued(xafz_job_list(), any(), xafz_pool_res_map()) -> xafz_pool_res_map().
xaf_fail_queued(RemJobs, Reason, ResMap) ->
    case (RemJobs =:= nil orelse RemJobs =:= []) of
        true -> ResMap;
        false ->
            Meta = xaf_job_meta(al_car(RemJobs)),
            Idx = al_at(Meta, 0),
            Cid = al_at(Meta, 1),
            Msg = ("fuzz worker crashed on " ++ Cid ++ ": " ++ al_str(Reason)),
            xaf_fail_queued(al_cdr(RemJobs), Reason, al_put(ResMap, Idx, al_vec([Cid, Msg, 0, 0, ""])))
    end.

%% Coordinate worker completions, monitor 'down crash notices, and feed queued jobs until all results settle.
% !caps: !actors
% -spec xaf_pool_loop(xafz_job_list(), integer(), xafz_pool_res_map(), xafz_active_map(), #{pid() => boolean()}) -> {xafz_pool_res_map(), #{pid() => boolean()}}.
xaf_pool_loop(RemJobs, Pending, ResMap, Active, Live) ->
    case (Pending =< 0) of
        true -> {values, ResMap, Live};
        false ->
            Wrap = receive AlMsg_1 -> AlMsg_1 end,
            case ((is_list(Wrap) andalso Wrap =/= []) andalso (al_car(Wrap) =:= down)) of
                true ->
                    Wpid = al_nth(1, Wrap),
                    Reason = al_nth(2, Wrap),
                    Live1 = case maps:is_key(Wpid, Live) of
                        true -> maps:remove(Wpid, Live);
                        false -> Live
                    end,
                    case (not maps:is_key(Wpid, Active)) of
                        true -> xaf_pool_loop(RemJobs, Pending, ResMap, Active, Live1);
                        false ->
                            Meta = maps:get(Wpid, Active, nil),
                            Idx = al_at(Meta, 0),
                            Cid = al_at(Meta, 1),
                            Msg = ("fuzz worker crashed on " ++ Cid ++ ": " ++ al_str(Reason)),
                            Nactive = maps:remove(Wpid, Active),
                            Nrm = al_put(ResMap, Idx, al_vec([Cid, Msg, 0, 0, ""])),
                            Npend = al_wrap((Pending - 1)),
                            case ((Npend =< 0) andalso (is_list(RemJobs) andalso RemJobs =/= [])) of
                                true -> {values, xaf_fail_queued(RemJobs, Reason, Nrm), Live1};
                                false -> xaf_pool_loop(RemJobs, Npend, Nrm, Nactive, Live1)
                            end
                    end;
                false ->
                    Wpid_1 = al_car(Wrap),
                    Res = al_cdr(Wrap),
                    Idx_1 = al_at(Res, 0),
                    Nactive_1 = case maps:is_key(Wpid_1, Active) of
                        true -> maps:remove(Wpid_1, Active);
                        false -> Active
                    end,
                    Nrm_1 = al_put(ResMap, Idx_1, al_vec([al_at(Res, 1), al_at(Res, 2), al_at(Res, 3), al_at(Res, 4), al_at(Res, 5)])),
                    case (RemJobs =:= nil orelse RemJobs =:= []) of
                        true ->
                            (Wpid_1 ! nil),
                            xaf_pool_loop(nil, al_wrap((Pending - 1)), Nrm_1, Nactive_1, Live);
                        false ->
                            Njob = al_car(RemJobs),
                            (Wpid_1 ! Njob),
                            xaf_pool_loop(al_cdr(RemJobs), Pending, Nrm_1, al_put(Nactive_1, Wpid_1, xaf_job_meta(Njob)), Live)
                    end
            end
    end.

%% Run one wave of pool jobs across up to max-workers actors and drain worker DOWN notices before returning results.
% local
% !caps: (!actors !fs !exec !try)
% -spec xaf_run_pool_wave(xafz_cfg(), string(), xafz_job_list(), integer()) -> xafz_pool_res_map().
xaf_run_pool_wave(Cfg, Td, JobsList, MaxWorkers) ->
    Tot = xaf_list_len(JobsList),
    case (Tot =< 0) of
        true -> #{};
        false ->
            Nw = xaf_min2(MaxWorkers, Tot),
            Pids = xaf_spawn_pool_workers(self(), Nw, Td, Cfg, nil),
            Live0 = xaf_init_live_pids(Pids, #{}),
            {values, Rem, Pend, Active} = xaf_dispatch_init(Pids, JobsList, 0, #{}),
            {values, ResMap, LiveRem} = xaf_pool_loop(Rem, Pend, #{}, Active, Live0),
            xaf_drain_worker_downs(LiveRem),
            ResMap
    end.

%% Wrap curated --self-test cases into indexed actor pool jobs and pre-count expected Lean, IR, and AIR-eval checks.
% -spec xaf_build_curated_jobs(xafz_curated_list(), integer(), boolean(), boolean(), integer(), integer(), integer(), xafz_job_list()) -> {xafz_job_list(), integer(), integer(), integer(), integer()}.
xaf_build_curated_jobs(Cases, Idx, WantLean, WantIr, LeanCnt, IrCnt, AirCnt, Acc) ->
    case (Cases =:= nil orelse Cases =:= []) of
        true -> {values, lists:reverse(Acc), Idx, LeanCnt, IrCnt, AirCnt};
        false ->
            C = al_car(Cases),
            Mode = al_at(C, 0),
            Cname = al_at(C, 1),
            Src = al_at(C, 2),
            Job = ['case', Idx, Cname, Mode, Src],
            {values, Nlean, Nir, Nair} = xaf_m_bump_counts(WantLean, WantIr, Mode, LeanCnt, IrCnt, AirCnt),
            xaf_build_curated_jobs(
                al_cdr(Cases),
                al_wrap((Idx + 1)),
                WantLean,
                WantIr,
                Nlean,
                Nir,
                Nair,
                al_cons(Job, Acc)
            )
    end.

%% Pre-generate deterministic random fuzz programs (6 modes) into indexed actor pool jobs so parallelism preserves seed order.
% -spec xaf_build_fuzz_jobs(integer(), integer(), integer(), integer(), boolean(), boolean(), integer(), integer(), integer(), xafz_job_list()) -> {xafz_job_list(), integer(), integer(), integer(), integer(), integer()}.
xaf_build_fuzz_jobs(I, Total, Idx, Seed, WantLean, WantIr, LeanCnt, IrCnt, AirCnt, Acc) ->
    case (I >= Total) of
        true -> {values, lists:reverse(Acc), Idx, Seed, LeanCnt, IrCnt, AirCnt};
        false ->
            Mode = al_mod(I, 6),
            Cid = ("fuzz_" ++ al_str(I)),
            {values, S2, Src} = xaf_gen_by_mode(Seed, Mode),
            {values, Nlean, Nir, Nair} = xaf_m_bump_counts(WantLean, WantIr, Mode, LeanCnt, IrCnt, AirCnt),
            xaf_build_fuzz_jobs(
                al_wrap((I + 1)),
                Total,
                al_wrap((Idx + 1)),
                S2,
                WantLean,
                WantIr,
                Nlean,
                Nir,
                Nair,
                al_cons(['case', Idx, Cid, Mode, Src], Acc)
            )
    end.

%% Partition jit-n deterministic JIT-batch cases into balanced shard jobs while preserving global case IDs and PRNG sequence.
% local
% -spec xaf_build_jit_shard_jobs(integer(), integer(), integer(), integer(), integer(), integer(), xafz_job_list()) -> {xafz_job_list(), integer()}.
xaf_build_jit_shard_jobs(I, JitN, ShardSz, ShardId, JobIdx, Seed, Acc) ->
    case (I >= JitN) of
        true -> {values, lists:reverse(Acc), JobIdx};
        false ->
            EndI = xaf_min2(al_wrap((I + ShardSz)), JitN),
            {values, S2, DataSrc, EvalCases, T2Cases} = xaf_gen_jit_batch_loop(I, EndI, Seed, nil, nil, nil),
            Job = ['jit-shard', JobIdx, ShardId, I, EndI, DataSrc, EvalCases, T2Cases],
            xaf_build_jit_shard_jobs(
                EndI,
                JitN,
                ShardSz,
                al_wrap((ShardId + 1)),
                al_wrap((JobIdx + 1)),
                S2,
                al_cons(Job, Acc)
            )
    end.

%% Scan settled pool results in deterministic index order [i .. total-1] and return the first missing or failing case error.
% -spec xaf_check_pool_cases(xafz_pool_res_map(), integer(), integer()) -> string() | nil.
xaf_check_pool_cases(ResMap, I, Total) ->
    case (I >= Total) of
        true -> nil;
        false -> case (not maps:is_key(I, ResMap)) of
            true -> ("missing pool result for case idx=" ++ al_str(I));
            false -> Ent = maps:get(I, ResMap, nil),
            Err = al_at(Ent, 1),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> Err;
                false -> xaf_check_pool_cases(ResMap, al_wrap((I + 1)), Total)
            end
        end
    end.

%% Verify all JIT-shard results [i .. end-idx-1] in deterministic order and sum Tier-2 and eval counts.
% local
% -spec xaf_check_jit_shards(xafz_pool_res_map(), integer(), integer(), integer(), integer()) -> {string() | nil, integer(), integer()}.
xaf_check_jit_shards(ResMap, I, EndIdx, T2Acc, JeAcc) ->
    case (I >= EndIdx) of
        true -> {values, nil, T2Acc, JeAcc};
        false -> case (not maps:is_key(I, ResMap)) of
            true -> {values, ("missing pool result for jit-shard idx=" ++ al_str(I)), 0, 0};
            false -> Ent = maps:get(I, ResMap, nil),
            Err = al_at(Ent, 1),
            case (not (Err =:= nil orelse Err =:= [])) of
                true -> {values, Err, 0, 0};
                false ->
                    xaf_check_jit_shards(
                        ResMap,
                        al_wrap((I + 1)),
                        EndIdx,
                        al_wrap((T2Acc + al_at(Ent, 2))),
                        al_wrap((JeAcc + al_at(Ent, 3)))
                    )
            end
        end
    end.

%% Collect deferred Lean oracle check jobs from Wave 1 results in deterministic case index order [i .. idx2-1].
% local
% -spec xaf_collect_deferred_lean_jobs(xafz_pool_res_map(), integer(), integer(), integer(), xafz_job_list()) -> {xafz_job_list(), integer()}.
xaf_collect_deferred_lean_jobs(ResMap, I, Idx2, Lidx, Acc) ->
    case (I >= Idx2) of
        true -> {values, lists:reverse(Acc), Lidx};
        false ->
            Ent = maps:get(I, ResMap, nil),
            Cid = al_at(Ent, 0),
            Lout = al_at(Ent, 4),
            case (al_len(Lout) > 0) of
                true ->
                    xaf_collect_deferred_lean_jobs(
                        ResMap,
                        al_wrap((I + 1)),
                        Idx2,
                        al_wrap((Lidx + 1)),
                        al_cons(['lean-check', Lidx, Cid, Lout], Acc)
                    );
                false -> xaf_collect_deferred_lean_jobs(ResMap, al_wrap((I + 1)), Idx2, Lidx, Acc)
            end
    end.

%% Sum IR-verifier skip counts recorded in slot 2 across settled pool case results [i .. total-1].
% local
% -spec xaf_sum_pool_ir_skips(xafz_pool_res_map(), integer(), integer(), integer()) -> integer().
xaf_sum_pool_ir_skips(ResMap, I, Total, Acc) ->
    case (I >= Total) of
        true -> Acc;
        false ->
            Sk = case maps:is_key(I, ResMap) of
                true -> al_at(maps:get(I, ResMap, nil), 2);
                false -> 0
            end,
            xaf_sum_pool_ir_skips(ResMap, al_wrap((I + 1)), Total, al_wrap((Acc + Sk)))
    end.

%% Run curated, random, and JIT-batch fuzz suites sequentially (--jobs 1), sharing a fresh per-run FuzzPrelude.olean when >= 2 Lean cases run.
% !caps: (!fs !exec !try)
% -spec xaf_run_serial(xafz_cfg(), string(), boolean(), integer(), integer()) -> {string() | nil, integer(), integer(), integer(), integer(), integer(), integer()}.
xaf_run_serial(Cfg, Td, SelfTest, Count, JitN) ->
    WantLean = al_map_get_or(Cfg, "lean-oracle", nil),
    EstLean = case al_truthy(WantLean) of
        true ->
            al_wrap((case al_truthy(SelfTest) of
    true -> 2;
    false -> 0
end + al_wrap((al_div(Count, 3) + case (al_mod(Count, 6) > 0) of
    true -> 1;
    false -> 0
end))));
        false -> 0
    end,
    CfgUse = case (al_truthy(WantLean) andalso (EstLean >= 2)) of
        true ->
            Ppfx = xaf_prepare_lean_prelude(maps:get("lean", Cfg, nil), Td),
            case (Ppfx =:= nil orelse Ppfx =:= []) of
                true -> Cfg;
                false ->
                    Pok = xaf_compile_lean_prelude(maps:get("lean-bin", Cfg, nil), Td),
                    al_put(al_put(al_put(Cfg, "prelude-prefix", Ppfx), "prelude-ok", Pok), "lean-path-env", xaf_lean_path_env(Td))
            end;
        false -> Cfg
    end,
    {values, ECur, LeanC0, IrC0, AirC0, IrSk0} = case al_truthy(SelfTest) of
        true -> xaf_run_curated_loop(CfgUse, Td, xaf_curated_cases(), 0, 0, 0, 0);
        false -> {values, nil, 0, 0, 0, 0}
    end,
    case (not (ECur =:= nil orelse ECur =:= [])) of
        true -> {values, ECur, LeanC0, IrC0, AirC0, 0, 0, IrSk0};
        false ->
            {values, ERnd, LeanC1, IrC1, AirC1, SeedAfter, IrSk1} = xaf_run_fuzz_loop(
                CfgUse,
                Td,
                0,
                Count,
                al_map_get_or(CfgUse, "seed", 1337),
                LeanC0,
                IrC0,
                AirC0,
                IrSk0
            ),
            case (not (ERnd =:= nil orelse ERnd =:= [])) of
                true -> {values, ERnd, LeanC1, IrC1, AirC1, 0, 0, IrSk1};
                false ->
                    {values, EJb, T2N, JeN} = xaf_run_jit_batch(CfgUse, Td, JitN, SeedAfter),
                    case (not (EJb =:= nil orelse EJb =:= [])) of
                        true -> {values, EJb, LeanC1, IrC1, AirC1, 0, 0, IrSk1};
                        false -> {values, nil, LeanC1, IrC1, AirC1, T2N, JeN, IrSk1}
                    end
            end
    end.

%% Dispatch cases that also run AIR evaluation (and possibly Lean) ahead of cheaper cases.
%% Case indices stay in seed order for result accounting; each group keeps its original order.
% local
% -spec xaf_prioritize_cases(xafz_job_list(), xafz_job_list(), xafz_job_list()) -> xafz_job_list().
xaf_prioritize_cases(Jobs, Heavy, Light) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> (lists:reverse(Heavy) ++ lists:reverse(Light));
        false ->
            Job = al_car(Jobs),
            Mode = al_nth(3, Job),
            case ((Mode =:= 0) orelse (Mode =:= 1)) of
                true -> xaf_prioritize_cases(al_cdr(Jobs), al_cons(Job, Heavy), Light);
                false -> xaf_prioritize_cases(al_cdr(Jobs), Heavy, al_cons(Job, Light))
            end
    end.

%% Return the smallest index in [i .. total-1] with a missing result or non-nil error, or total if all succeeded.
% local
% -spec xaf_first_pool_err_idx(xafz_pool_res_map(), integer(), integer()) -> integer().
xaf_first_pool_err_idx(ResMap, I, Total) ->
    case (I >= Total) of
        true -> Total;
        false -> case (not maps:is_key(I, ResMap)) of
            true -> I;
            false -> case (not al_null(al_at(maps:get(I, ResMap, nil), 1))) of
                true -> I;
                false -> xaf_first_pool_err_idx(ResMap, al_wrap((I + 1)), Total)
            end
        end
    end.

%% Run curated, random, and sharded JIT-batch fuzz suites across a bounded !actors pool with overlapped fresh FuzzPrelude.olean compilation.
%% Preserves exact deterministic first-failure ordering: deferred Lean checks for cases < err-idx run BEFORE reporting err-idx or JIT-batch errors.
% !caps: (!actors !fs !exec !try)
% -spec xaf_run_parallel(xafz_cfg(), string(), boolean(), integer(), integer(), integer()) -> {string() | nil, integer(), integer(), integer(), integer(), integer(), integer()}.
xaf_run_parallel(Cfg, Td, SelfTest, Count, JitN, Jobs) ->
    WantLean = al_map_get_or(Cfg, "lean-oracle", nil),
    WantIr = al_map_get_or(Cfg, "ir-verify", nil),
    Seed0 = al_map_get_or(Cfg, "seed", 1337),
    {values, CurJobs, Idx1, LeanC0, IrC0, AirC0} = case al_truthy(SelfTest) of
        true -> xaf_build_curated_jobs(xaf_curated_cases(), 0, WantLean, WantIr, 0, 0, 0, nil);
        false -> {values, nil, 0, 0, 0, 0}
    end,
    {values, RndJobs, Idx2, SeedAfter, LeanC1, IrC1, AirC1} = xaf_build_fuzz_jobs(0, Count, Idx1, Seed0, WantLean, WantIr, LeanC0, IrC0, AirC0, nil),
    DrvLp = case (JitN > 0) of
        true -> xaf_path_join(Td, "jit_batch_drv.aln");
        false -> ""
    end,
    _Wdrv = case (JitN > 0) of
        true -> write_file(DrvLp, xaf_jit_batch_driver_src());
        false -> nil
    end,
    RawSsz = case (JitN > 0) of
        true -> al_div(al_wrap((JitN + al_wrap((Jobs - 1)))), Jobs);
        false -> 0
    end,
    ShardSz = case (RawSsz < 2) of
        true -> 2;
        false -> RawSsz
    end,
    {values, JitJobs, Idx3} = case (JitN > 0) of
        true -> xaf_build_jit_shard_jobs(0, JitN, ShardSz, 0, Idx2, (SeedAfter bxor 1659781337), nil);
        false -> {values, nil, Idx2}
    end,
    PreludePrefix = case (al_truthy(WantLean) andalso (LeanC1 >= 2)) of
        true -> xaf_prepare_lean_prelude(maps:get("lean", Cfg, nil), Td);
        false -> nil
    end,
    UseDefer = (not (PreludePrefix =:= nil orelse PreludePrefix =:= [])),
    CaseJobs = xaf_prioritize_cases((CurJobs ++ RndJobs), nil, nil),
    WorkJobs = (JitJobs ++ CaseJobs),
    AllJobs = case al_truthy(UseDefer) of
        true -> al_cons(['lean-prelude', Idx3], WorkJobs);
        false -> WorkJobs
    end,
    CfgW1 = al_put(al_put(Cfg, "defer-lean", UseDefer), "jit-drv", DrvLp),
    case (AllJobs =:= nil orelse AllJobs =:= []) of
        true -> {values, nil, LeanC1, IrC1, AirC1, 0, 0, 0};
        false ->
            ResMap = xaf_run_pool_wave(CfgW1, Td, AllJobs, Jobs),
            ErrIdx = xaf_first_pool_err_idx(ResMap, 0, Idx2),
            IrSk = xaf_sum_pool_ir_skips(ResMap, 0, Idx2, 0),
            LeanErr = case (not al_truthy(UseDefer)) of
                true -> nil;
                false ->
                    {values, LeanJobs, Ln} = xaf_collect_deferred_lean_jobs(ResMap, 0, ErrIdx, 0, nil),
                    case ((ErrIdx =:= Idx2) andalso (not (Ln =:= LeanC1))) of
                        true -> ("deferred Lean oracle count mismatch: expected=" ++ al_str(LeanC1) ++ " got=" ++ al_str(Ln));
                        false -> case (Ln =< 0) of
                            true -> nil;
                            false -> PreludeOk = (maps:is_key(Idx3, ResMap) andalso al_null(al_at(maps:get(Idx3, ResMap, nil), 1))),
                            CfgW2 = al_put(al_put(al_put(Cfg, "prelude-prefix", PreludePrefix), "prelude-ok", PreludeOk), "lean-path-env", xaf_lean_path_env(Td)),
                            Lmap = xaf_run_pool_wave(CfgW2, Td, LeanJobs, Jobs),
                            xaf_check_pool_cases(Lmap, 0, Ln)
                        end
                    end
            end,
            case (not (LeanErr =:= nil orelse LeanErr =:= [])) of
                true -> {values, LeanErr, LeanC1, IrC1, AirC1, 0, 0, IrSk};
                false -> case (ErrIdx < Idx2) of
                    true -> {values, xaf_check_pool_cases(ResMap, ErrIdx, Idx2), LeanC1, IrC1, AirC1, 0, 0, IrSk};
                    false -> {values, JitErr, T2N, JeN} = xaf_check_jit_shards(ResMap, Idx2, Idx3, 0, 0),
                    case (not (JitErr =:= nil orelse JitErr =:= [])) of
                        true -> {values, JitErr, LeanC1, IrC1, AirC1, 0, 0, IrSk};
                        false -> case ((JitN > 0) andalso (not (JeN =:= JitN))) of
                            true -> {values, ("jit-batch eval count mismatch: expected=" ++ al_str(JitN) ++ " got=" ++ al_str(JeN)), LeanC1, IrC1, AirC1, 0, 0, IrSk};
                            false -> {values, nil, LeanC1, IrC1, AirC1, T2N, JeN, IrSk}
                        end
                    end
                end
            end
    end.

%% Print CLI usage, flags, and default sibling-binary paths for alien-fuzz.
% !caps: !io
% -spec xaf_print_help() -> integer().
xaf_print_help() ->
    print("Alien Pure Differential Fuzzer + IR Verifier + AIR-Eval + Batch JIT + Lean 4 Oracle"),
    print(""),
    print("Usage: alien-fuzz [options]"),
    print("  --seed <N>            PRNG seed (default: 1337)"),
    print("  --family <name>       Opt-in generator family (t18a or t21c; t18a supports --parse-only)"),
    print("  --count <K>           Full ELF/opt/eval/AIR/IR fuzz count (default: 15 self-test, 25 default)"),
    print("  --jit-batch <N>       Fast batch JIT/GC64K/seccomp count (default: 40 self-test, 60 default; 0 disables)"),
    print("  --jobs <N>            Parallel worker actors 1..16 (default: 6)"),
    print("  --compiler <path>     Compiler binary (default: next to this executable: alien-compiler)"),
    print("  --eval <path>         Evaluator binary (default: next to this executable: alien-eval)"),
    print("  --air-eval <path>     AIR evaluator binary (default: next to this executable: alien-air-eval)"),
    print("  --opt <path>          Optimizer binary (default: next to this executable: alien-opt)"),
    print("  --ir-verifier <path>  Live IR CFG verifier binary (default: next to this executable: alien-ir-verify)"),
    print("  --ir-verify           Require live IR CFG verification on every full fuzz case"),
    print("  --no-ir-verify        Disable live IR CFG verification"),
    print("  --lean <path>         Lean extractor binary (default: next to this executable: alien-lean)"),
    print("  --lean-bin <path>     Lean 4 binary (fails closed if non-executable; auto-detects when omitted)"),
    print("  --lean-oracle         Require Lean 4 differential oracle (fails closed if lean/alien-lean unavailable)"),
    print("  --keep-workspace      Preserve temporary workspace directory on failure (also ALIEN_FUZZ_KEEP_WORK=1)"),
    print("  --self-test           Run deterministic curated + random + batch JIT fuzz suite"),
    print("  --help, -h            Show this help message"),
    0.

%% Default helper binaries are siblings of this executable (kernel view via /proc, symlinks
%% resolved), never CWD-relative: running a tool inside an untrusted checkout must not
%% execute that checkout's build/ binaries.  Explicit --flag <path> overrides still win.
%% Scan backward to find the last '/' separator in an absolute executable path.
% -spec xaf_last_slash(string(), integer()) -> integer().
xaf_last_slash(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 47) of
            true -> I;
            false -> xaf_last_slash(S, al_wrap((I - 1)))
        end
    end.

%% Resolve the directory containing the running alien-fuzz binary via /proc/self/exe without forking (falling back to readlink).
% !caps: (!fs-ro !exec)
% -spec xaf_self_dir() -> string() | nil.
xaf_self_dir() ->
    Direct = sys_readlink("/proc/self/exe"),
    case ((not (Direct =:= nil orelse Direct =:= [])) andalso
        (al_len(Direct) > 1) andalso
        (al_at(Direct, 0) =:= 47)) of
        true ->
            I = xaf_last_slash(Direct, al_wrap((al_len(Direct) - 1))),
            case (I > 0) of
                true -> al_sub(Direct, 0, I);
                false -> "/"
            end;
        false ->
            Ex = sys_exec(["/bin/sh", "-c", "/bin/readlink -f \"/proc/$PPID/exe\" 2>/dev/null"], ""),
            Raw = al_nth(1, Ex),
            N0 = al_len(Raw),
            Out = case ((N0 > 0) andalso (al_at(Raw, al_wrap((N0 - 1))) =:= 10)) of
                true -> al_sub(Raw, 0, al_wrap((N0 - 1)));
                false -> Raw
            end,
            N = al_len(Out),
            case ((al_nth(0, Ex) =:= 0) andalso (N > 1) andalso (al_at(Out, 0) =:= 47)) of
                true ->
                    I_1 = xaf_last_slash(Out, al_wrap((N - 1))),
                    case (I_1 > 0) of
                        true -> al_sub(Out, 0, I_1);
                        false -> "/"
                    end;
                false -> nil
            end
    end.

%% Construct a sibling binary path under the resolved executable directory.
% -spec xaf_default_path(string() | nil, string()) -> string().
xaf_default_path(Dir, Name) ->
    case (Dir =:= nil orelse Dir =:= []) of
        true -> "";
        false -> case (Dir =:= "/") of
            true -> ("/" ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Populate an unset tool-path config key with its default sibling executable path.
% -spec xaf_fill_default(xafz_cfg(), string(), string(), string() | nil) -> xafz_cfg().
xaf_fill_default(Cfg, Key, Name, Dir) ->
    case al_null(al_map_get_or(Cfg, Key, nil)) of
        true -> al_put(Cfg, Key, xaf_default_path(Dir, Name));
        false -> Cfg
    end.

%% Resolve sibling default paths for compiler, eval, air-eval, opt, ir-verifier, and lean helper binaries.
% !caps: (!fs-ro !exec)
% -spec xaf_fill_defaults(xafz_cfg()) -> xafz_cfg().
xaf_fill_defaults(Cfg) ->
    Dir = xaf_self_dir(),
    C1 = xaf_fill_default(Cfg, "compiler", "alien-compiler", Dir),
    C2 = xaf_fill_default(C1, "eval", "alien-eval", Dir),
    C3 = xaf_fill_default(C2, "air-eval", "alien-air-eval", Dir),
    C4 = xaf_fill_default(C3, "opt", "alien-opt", Dir),
    C5 = xaf_fill_default(C4, "ir-verifier", "alien-ir-verify", Dir),
    xaf_fill_default(C5, "lean", "alien-lean", Dir).

%% Build the initial configuration map with default seed, concurrency, and unset tool overrides.
% -spec xaf_default_cfg() -> xafz_cfg().
xaf_default_cfg() ->
    M = #{},
    M_1 = al_put(M, "seed", 1337),
    M_2 = al_put(M_1, "count", nil),
    M_3 = al_put(M_2, "jit-batch", nil),
    M_4 = al_put(M_3, "jobs", 6),
    M_5 = al_put(M_4, "compiler", nil),
    M_6 = al_put(M_5, "eval", nil),
    M_7 = al_put(M_6, "air-eval", nil),
    M_8 = al_put(M_7, "opt", nil),
    M_9 = al_put(M_8, "ir-verifier", nil),
    M_10 = al_put(M_9, "ir-verify-mode", auto),
    M_11 = al_put(M_10, "ir-verify", nil),
    M_12 = al_put(M_11, "lean", nil),
    M_13 = al_put(M_12, "lean-bin", nil),
    M_14 = al_put(M_13, "lean-oracle", nil),
    M_15 = al_put(M_14, "keep-workspace", nil),
    M_16 = al_put(M_15, "self-test", nil),
    M_17 = al_put(M_16, "help", nil),
    M_17.

%% Map a numeric flag to its (max-value . error-prefix) validation spec, or nil for any other argument;
%% --jobs alone also rejects 0.
% local
% -spec xaf_m_uint_flag_spec(string()) -> any().
xaf_m_uint_flag_spec(A) ->
    case (A =:= "--seed") of
        true -> al_cons(4294967295, "invalid integer for --seed (expected 0..4294967295): ");
        false -> case (A =:= "--count") of
            true -> al_cons(1000000, "invalid integer for --count (expected 0..1000000): ");
            false -> case (A =:= "--jit-batch") of
                true -> al_cons(1000000, "invalid integer for --jit-batch (expected 0..1000000): ");
                false -> case (A =:= "--jobs") of
                    true -> al_cons(16, "invalid value for --jobs (expected 1..16): ");
                    false -> nil
                end
            end
        end
    end.

%% True for the flags that take one tool-path value stored under the flag name without its `--`.
% local
% -spec xaf_m_path_flag_p(string()) -> boolean().
xaf_m_path_flag_p(A) ->
    (not al_null(member(A, ["--compiler", "--eval", "--air-eval", "--opt", "--ir-verifier", "--lean", "--lean-bin"]))).

%% Consume the value of a validated numeric flag described by SPEC and continue parsing.
% local
% -spec xaf_m_take_uint(string(), xafz_str_list(), xafz_cfg(), any()) -> xafz_ok_any().
xaf_m_take_uint(A, Rem, Cfg, Spec) ->
    case (Rem =:= nil orelse Rem =:= []) of
        true -> al_cons(nil, ("missing value for " ++ A));
        false ->
            V = xaf_parse_uint(al_car(Rem)),
            case ((V =:= nil orelse V =:= []) orelse
                ((A =:= "--jobs") andalso (V < 1)) orelse
                (V > al_car(Spec))) of
                true -> al_cons(nil, (al_cdr(Spec) ++ al_car(Rem)));
                false -> xaf_parse_args_loop(al_cdr(Rem), al_put(Cfg, al_sub(A, 2, al_len(A)), V))
            end
    end.

%% Parse and validate alien-fuzz CLI flags into the configuration map.
% -spec xaf_parse_args_loop(xafz_str_list(), xafz_cfg()) -> xafz_ok_any().
xaf_parse_args_loop(Args, Cfg) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> al_cons(true, Cfg);
        false ->
            A = al_car(Args),
            Rem = al_cdr(Args),
            Uspec = xaf_m_uint_flag_spec(A),
            case ((A =:= "--help") orelse (A =:= "-h")) of
                true -> xaf_parse_args_loop(Rem, al_put(Cfg, "help", true));
                false -> case (not (Uspec =:= nil orelse Uspec =:= [])) of
                    true -> xaf_m_take_uint(A, Rem, Cfg, Uspec);
                    false -> case al_truthy(xaf_m_path_flag_p(A)) of
                        true -> case (Rem =:= nil orelse Rem =:= []) of
                            true -> al_cons(nil, ("missing value for " ++ A));
                            false -> xaf_parse_args_loop(al_cdr(Rem), al_put(Cfg, al_sub(A, 2, al_len(A)), al_car(Rem)))
                        end;
                        false -> case (A =:= "--ir-verify") of
                            true -> xaf_parse_args_loop(Rem, al_put(Cfg, "ir-verify-mode", on));
                            false -> case (A =:= "--no-ir-verify") of
                                true -> xaf_parse_args_loop(Rem, al_put(Cfg, "ir-verify-mode", off));
                                false -> case (A =:= "--lean-oracle") of
                                    true -> xaf_parse_args_loop(Rem, al_put(Cfg, "lean-oracle", true));
                                    false -> case (A =:= "--keep-workspace") of
                                        true -> xaf_parse_args_loop(Rem, al_put(Cfg, "keep-workspace", true));
                                        false -> case (A =:= "--self-test") of
                                            true -> xaf_parse_args_loop(Rem, al_put(Cfg, "self-test", true));
                                            false -> al_cons(nil, ("unknown argument: " ++ A))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Strip trailing LF/CR bytes up to end using the shared right-scan helper.
% -spec xaf_rstrip_nl_loop(string(), integer()) -> string().
xaf_rstrip_nl_loop(S, End) ->
    Hi = xaf_scan_right_while(S, End, 0, fun xaf_is_nl/1),
    case (Hi =< 0) of
        true -> "";
        false -> al_sub(S, 0, Hi)
    end.

%% Strip trailing newline bytes from a string.
% -spec xaf_rstrip_nl(string()) -> string().
xaf_rstrip_nl(S) ->
    xaf_rstrip_nl_loop(S, al_len(S)).

%% Create a private mode-0700 temporary workspace directory for per-run fuzz artifacts.
%% Uses a single mktemp exec when /proc/self/environ is readable, falling back to /bin/sh to honor $TMPDIR without procfs.
% !caps: (!fs-ro !exec !try)
% -spec xaf_mktemp_dir() -> xafz_ok_str().
xaf_mktemp_dir() ->
    Pr = xaf_proc_env_read(),
    case (not al_truthy(al_car(Pr))) of
        true ->
            Ex = sys_exec(
                [
                    "/bin/sh",
                    "-c",
                    "PATH=/usr/bin:/bin; umask 077; base=\"${TMPDIR:-/tmp}\"; case \"$base\" in /*) ;; *) base=/tmp ;; esac; d=$(mktemp -d -- \"$base/xa_fuzz.XXXXXXXX\") && chmod 00700 -- \"$d\" && printf '%s' \"$d\""
                ],
                ""
            ),
            Rc = al_nth(0, Ex),
            Td = xaf_rstrip_nl(al_nth(1, Ex)),
            case ((Rc =:= 0) andalso (al_len(Td) > 0) andalso (al_at(Td, 0) =:= 47)) of
                true -> al_cons(true, Td);
                false -> al_cons(nil, "failed to create private temporary directory")
            end;
        false ->
            Buf = al_cdr(Pr),
            EnvTd = xaf_proc_env_find(Buf, 0, al_len(Buf), "TMPDIR", 6),
            Base = case ((not (EnvTd =:= nil orelse EnvTd =:= [])) andalso
                (al_len(EnvTd) > 0) andalso
                (al_at(EnvTd, 0) =:= 47)) of
                true -> EnvTd;
                false -> "/tmp"
            end,
            Template = xaf_path_join(Base, "xa_fuzz.XXXXXXXX"),
            Ex_1 = sys_exec(["mktemp", "-d", "--", Template], ""),
            Rc_1 = al_nth(0, Ex_1),
            Td_1 = xaf_rstrip_nl(al_nth(1, Ex_1)),
            case ((Rc_1 =:= 0) andalso (al_len(Td_1) > 0) andalso (al_at(Td_1, 0) =:= 47)) of
                true ->
                    St = sys_lstat(Td_1),
                    case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 4095) =:= 448)) of
                        true -> al_cons(true, Td_1);
                        false ->
                            Ch = sys_exec(["chmod", "00700", "--", Td_1], ""),
                            case (al_nth(0, Ch) =:= 0) of
                                true -> al_cons(true, Td_1);
                                false ->
                                    sys_exec(["/bin/rm", "-rf", "--", Td_1], ""),
                                    al_cons(nil, "failed to create private temporary directory")
                            end
                    end;
                false -> al_cons(nil, "failed to create private temporary directory")
            end
    end.

%% Remove the temporary fuzz workspace unless keep-work is set on failure, then print the final pass/fail banner.
% local
% !caps: (!io !exec)
% -spec xaf_cleanup_and_exit_opt(string() | nil, any(), any(), string(), boolean()) -> integer().
xaf_cleanup_and_exit_opt(Td, T0, OkP, Msg, KeepWork) ->
    Ms = xaf_ms_since(T0),
    Preserve = case (not al_truthy(OkP)) of true -> KeepWork; false -> nil end,
    case ((not al_truthy(Preserve)) andalso
        (not (Td =:= nil orelse Td =:= [])) andalso
        (al_len(Td) > 0) andalso
        (al_at(Td, 0) =:= 47)) of
        true -> sys_exec(["/bin/rm", "-rf", "--", Td], "");
        false -> nil
    end,
    case al_truthy(OkP) of
        true ->
            case is_list(OkP) of
                true -> print(("FUZZ PASSED WITH SKIPPED CHECKS (" ++ OkP ++ ") (" ++ al_str(Ms) ++ " ms): " ++ Msg));
                false -> print(("FUZZ PASS (" ++ al_str(Ms) ++ " ms): " ++ Msg))
            end,
            0;
        false ->
            print(("FUZZ FAIL (" ++ al_str(Ms) ++ " ms): " ++ Msg)),
            case (al_truthy(Preserve) andalso (not (Td =:= nil orelse Td =:= [])) andalso (al_len(Td) > 0)) of
                true -> print(("  reproducer workspace preserved at: " ++ Td));
                false -> nil
            end,
            1
    end.

%% Default workspace cleanup/exit honoring ALIEN_FUZZ_KEEP_WORK=1 on failure (zero leak by default).
% !caps: (!io !fs-ro !exec !try)
% -spec xaf_cleanup_and_exit(string() | nil, any(), any(), string()) -> integer().
xaf_cleanup_and_exit(Td, T0, OkP, Msg) ->
    xaf_cleanup_and_exit_opt(Td, T0, OkP, Msg, (xaf_getenv("ALIEN_FUZZ_KEEP_WORK") =:= "1")).

%% Finalize a completed fuzz run: fail closed when explicit --lean-oracle executed 0 checks, surface IR skips, and print summary.
% local
% !caps: (!io !exec)
% -spec xaf_finish_run(string(), any(), xafz_cfg(), boolean(), integer(), integer(), boolean(), boolean(), string(), boolean(), any(), boolean(), list(any())) -> integer().
xaf_finish_run(Td, T0, Cfg, SelfTest, Count, JitN, ExpLeanOracle, LeanSkip, LeanSkipWhy, IrSkip, SkipBanner, KeepWork, Rv) ->
    RunErr = al_at(Rv, 0),
    LeanC1 = al_at(Rv, 1),
    IrC1 = al_at(Rv, 2),
    AirC1 = al_at(Rv, 3),
    T2N = al_at(Rv, 4),
    JeN = al_at(Rv, 5),
    IrSk = al_at(Rv, 6),
    SeedS = al_str(maps:get("seed", Cfg, nil)),
    case (not (RunErr =:= nil orelse RunErr =:= [])) of
        true -> xaf_cleanup_and_exit_opt(Td, T0, nil, (RunErr ++ " (seed=" ++ SeedS ++ ")"), KeepWork);
        false -> case (al_truthy(ExpLeanOracle) andalso (LeanC1 =< 0)) of
            true -> xaf_cleanup_and_exit_opt(
                Td,
                T0,
                nil,
                ("[FAIL] --lean-oracle requested but 0 Lean oracle comparisons executed (seed=" ++ SeedS ++ " count=" ++ al_str(Count) ++ ")"),
                KeepWork
            );
            false -> CurN = case al_truthy(SelfTest) of
                true -> xaf_list_len(xaf_curated_cases());
                false -> 0
            end,
            Tot = al_wrap((al_wrap((CurN + Count)) + JitN)),
            IrSkNote = ("alien-ir-verify skipped " ++ al_str(IrSk) ++ " sub-check(s)"),
            Banner = case (IrSk > 0) of
                true ->
                    case is_list(SkipBanner) of
                        true -> (SkipBanner ++ "; " ++ IrSkNote);
                        false -> IrSkNote
                    end;
                false -> SkipBanner
            end,
            xaf_cleanup_and_exit_opt(
                Td,
                T0,
                Banner,
                ("cases=" ++ al_str(Tot) ++ " curated=" ++ al_str(CurN) ++ " random=" ++ al_str(Count) ++ " seed=" ++ SeedS ++ " lean_oracles=" ++ al_str(LeanC1) ++ case al_truthy(LeanSkip) of
                    true -> ("(SKIPPED: " ++ LeanSkipWhy ++ ")");
                    false -> ""
                end ++ " air_eval=" ++ al_str(AirC1) ++ " ir_verified=" ++ al_str(IrC1) ++ case al_truthy(IrSkip) of
                    true -> "(SKIPPED: alien-ir-verify not found)";
                    false -> ""
                end ++ " ir_skips=" ++ al_str(IrSk) ++ " jit_batch=" ++ al_str(JitN) ++ " tier2_seccomp=" ++ al_str(T2N) ++ " jit_eval=" ++ al_str(JeN) ++ " mismatches=0 crashes=0"),
                KeepWork
            )
        end
    end.

%% Standalone alien-fuzz entrypoint: parse flags, preflight tools (failing closed on explicit --lean-bin/--lean/--lean-oracle), run serial/parallel suites, and report results.
% !caps: (!io !fs !exec !actors !try)
% -spec xa_cli_main() -> integer().
xa_cli_main() ->
    T0 = sys_time_ns(),
    Argv = al_cdr(sys_argv()),
    case al_truthy(xaf_t18_cli_intercept_p(Argv)) of
        true -> xaf_t18_cli_main(Argv, T0);
        false ->
            Pres = xaf_parse_args_loop(Argv, xaf_default_cfg()),
            case al_null(al_car(Pres)) of
                true ->
                    print(("alien-fuzz: error: " ++ al_cdr(Pres))),
                    2;
                false ->
                    RawCfg = al_cdr(Pres),
                    ExpLeanTool = maps:get("lean", RawCfg, nil),
                    ExpIrVer = maps:get("ir-verifier", RawCfg, nil),
                    Cfg0 = xaf_fill_defaults(RawCfg),
                    case al_truthy(maps:get("help", Cfg0, nil)) of
                        true -> xaf_print_help();
                        false ->
                            SelfTest = maps:get("self-test", Cfg0, nil),
                            RawCnt = maps:get("count", Cfg0, nil),
                            Count = case (RawCnt =:= nil orelse RawCnt =:= []) of
                                true ->
                                    case al_truthy(SelfTest) of
                                        true -> 15;
                                        false -> 25
                                    end;
                                false -> RawCnt
                            end,
                            RawJb = maps:get("jit-batch", Cfg0, nil),
                            JitN = case (RawJb =:= nil orelse RawJb =:= []) of
                                true ->
                                    case al_truthy(SelfTest) of
                                        true -> 40;
                                        false -> 60
                                    end;
                                false -> RawJb
                            end,
                            ExpLeanBin = maps:get("lean-bin", Cfg0, nil),
                            ExpLeanOracle = maps:get("lean-oracle", Cfg0, nil),
                            LeanTool = maps:get("lean", Cfg0, nil),
                            LeanToolOk = xaf_executable_p(LeanTool),
                            ExpLeanBinBad = ((not (ExpLeanBin =:= nil orelse ExpLeanBin =:= [])) andalso
                                (not al_truthy(xaf_executable_p(ExpLeanBin)))),
                            ExpLeanToolBad = ((not (ExpLeanTool =:= nil orelse ExpLeanTool =:= [])) andalso
                                (not al_truthy(xaf_executable_p(ExpLeanTool)))),
                            ExpIrVerBad = ((not (ExpIrVer =:= nil orelse ExpIrVer =:= [])) andalso
                                (not al_truthy(xaf_executable_p(ExpIrVer)))),
                            LeanBin = case (al_truthy(ExpLeanBinBad) orelse
                                ((not al_truthy(SelfTest)) andalso
                                    (not al_truthy(ExpLeanOracle)) andalso
                                    (ExpLeanBin =:= nil orelse ExpLeanBin =:= []))) of
                                true -> nil;
                                false -> xaf_resolve_lean(ExpLeanBin)
                            end,
                            IrVer = maps:get("ir-verifier", Cfg0, nil),
                            IrMode0 = maps:get("ir-verify-mode", Cfg0, nil),
                            IrMode = case (al_truthy(SelfTest) andalso (IrMode0 =:= auto)) of
                                true -> on;
                                false -> IrMode0
                            end,
                            IrAvail = xaf_executable_p(IrVer),
                            WantIr = case (IrMode =:= on) of
                                true -> true;
                                false -> case (IrMode =:= off) of
                                    true -> nil;
                                    false -> IrAvail
                                end
                            end,
                            Comp = maps:get("compiler", Cfg0, nil),
                            OptBin = maps:get("opt", Cfg0, nil),
                            EvalBin = maps:get("eval", Cfg0, nil),
                            AirEvalBin = maps:get("air-eval", Cfg0, nil),
                            Jobs = maps:get("jobs", Cfg0, nil),
                            case al_truthy(ExpLeanBinBad) of
                                true -> print(("alien-fuzz: --lean-bin not executable: " ++ ExpLeanBin)),
                                1;
                                false -> case al_truthy(ExpLeanToolBad) of
                                    true -> print(("alien-fuzz: --lean not executable: " ++ ExpLeanTool)),
                                    1;
                                    false -> case al_truthy(ExpIrVerBad) of
                                        true -> print(("alien-fuzz: --ir-verifier not executable: " ++ ExpIrVer)),
                                        1;
                                        false -> case (al_truthy(ExpLeanOracle) andalso (LeanBin =:= nil orelse LeanBin =:= [])) of
                                            true -> print("alien-fuzz: --lean-oracle requested but lean binary not found"),
                                            1;
                                            false -> case (al_truthy(ExpLeanOracle) andalso (not al_truthy(LeanToolOk))) of
                                                true -> print(("alien-fuzz: --lean-oracle requested but alien-lean not executable: " ++ LeanTool)),
                                                1;
                                                false -> case (not al_truthy(xaf_executable_p(Comp))) of
                                                    true -> print(("alien-fuzz: compiler not executable: " ++ Comp)),
                                                    1;
                                                    false -> case (not al_truthy(xaf_executable_p(OptBin))) of
                                                        true -> print(("alien-fuzz: optimizer not executable: " ++ OptBin)),
                                                        1;
                                                        false -> case (not al_truthy(xaf_executable_p(EvalBin))) of
                                                            true -> print(("alien-fuzz: evaluator not executable: " ++ EvalBin)),
                                                            1;
                                                            false -> case (not al_truthy(xaf_executable_p(AirEvalBin))) of
                                                                true -> print(("alien-fuzz: AIR evaluator not executable: " ++ AirEvalBin)),
                                                                1;
                                                                false -> case ((IrMode =:= on) andalso (not al_truthy(IrAvail))) of
                                                                    true -> print(("alien-fuzz: --ir-verify enabled but verifier not executable: " ++ IrVer)),
                                                                    1;
                                                                    false -> case (al_truthy(SelfTest) andalso (not al_truthy(xaf_ir_summary_self_test()))) of
                                                                        true -> print("alien-fuzz: IR summary parser self-test failed"),
                                                                        1;
                                                                        false -> case (al_truthy(SelfTest) andalso (not al_truthy(xaf_lean_oracle_template_self_test()))) of
                                                                            true -> print("alien-fuzz: Lean oracle template self-test failed"),
                                                                            1;
                                                                            false -> LeanSkip = case al_truthy(SelfTest) of
                                                                                true ->
                                                                                    ((not al_truthy(ExpLeanOracle)) andalso
                                                                                        ((LeanBin =:= nil orelse LeanBin =:= []) orelse (not al_truthy(LeanToolOk))));
                                                                                false -> nil
                                                                            end,
                                                                            LeanSkipWhy = case (LeanBin =:= nil orelse LeanBin =:= []) of
                                                                                true -> "lean not found";
                                                                                false -> "alien-lean not found"
                                                                            end,
                                                                            IrSkip = ((IrMode =:= auto) andalso (not al_truthy(IrAvail))),
                                                                            _Lsk = case al_truthy(LeanSkip) of
                                                                                true -> print(("[SKIP] Lean 4 differential oracle: " ++ LeanSkipWhy));
                                                                                false -> nil
                                                                            end,
                                                                            _Isk = case al_truthy(IrSkip) of
                                                                                true -> print("[SKIP] Live IR CFG verifier: alien-ir-verify not found");
                                                                                false -> nil
                                                                            end,
                                                                            SkipBanner = case (al_truthy(LeanSkip) andalso al_truthy(IrSkip)) of
                                                                                true -> (LeanSkipWhy ++ "; alien-ir-verify not found");
                                                                                false -> case al_truthy(LeanSkip) of
                                                                                    true -> (LeanSkipWhy ++ "; Lean oracle NOT verified");
                                                                                    false -> case al_truthy(IrSkip) of
                                                                                        true -> "alien-ir-verify not found; IR verification NOT run";
                                                                                        false -> true
                                                                                    end
                                                                                end
                                                                            end,
                                                                            WantLean = case (not (LeanBin =:= nil orelse LeanBin =:= [])) of
                                                                                true ->
                                                                                    case al_truthy(LeanToolOk) of
                                                                                        true ->
                                                                                            case ExpLeanOracle of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> SelfTest end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end,
                                                                            Cfg1 = al_put(Cfg0, "lean-bin", LeanBin),
                                                                            Cfg2 = al_put(Cfg1, "lean-oracle", WantLean),
                                                                            Cfg = al_put(Cfg2, "ir-verify", WantIr),
                                                                            KeepWork = ((not al_null(maps:get("keep-workspace", Cfg0, nil))) orelse
                                                                                (xaf_getenv("ALIEN_FUZZ_KEEP_WORK") =:= "1")),
                                                                            TdRes = xaf_mktemp_dir(),
                                                                            case al_null(al_car(TdRes)) of
                                                                                true ->
                                                                                    print(("alien-fuzz: " ++ al_cdr(TdRes))),
                                                                                    1;
                                                                                false ->
                                                                                    Td = al_cdr(TdRes),
                                                                                    Tr = al_try(fun() -> {values, RunErr, LeanC1, IrC1, AirC1, T2N, JeN, IrSk} = case (Jobs =< 1) of
        true -> xaf_run_serial(Cfg, Td, SelfTest, Count, JitN);
        false -> xaf_run_parallel(Cfg, Td, SelfTest, Count, JitN, Jobs)
    end,
    al_vec([RunErr, LeanC1, IrC1, AirC1, T2N, JeN, IrSk]) end),
                                                                                    case (not ((is_tuple(Tr) andalso element(1, Tr) =:= al_vec) andalso (al_at(Tr, 0) =:= ok))) of
                                                                                        true ->
                                                                                            xaf_cleanup_and_exit_opt(
                                                                                                Td,
                                                                                                T0,
                                                                                                nil,
                                                                                                ("fuzz runtime error: " ++ al_str(al_vec_get_or(Tr, 1, nil)) ++ " (seed=" ++ al_str(maps:get("seed", Cfg, nil)) ++ ")"),
                                                                                                KeepWork
                                                                                            );
                                                                                        false ->
                                                                                            xaf_finish_run(
                                                                                                Td,
                                                                                                T0,
                                                                                                Cfg,
                                                                                                SelfTest,
                                                                                                Count,
                                                                                                JitN,
                                                                                                ExpLeanOracle,
                                                                                                LeanSkip,
                                                                                                LeanSkipWhy,
                                                                                                IrSkip,
                                                                                                SkipBanner,
                                                                                                KeepWork,
                                                                                                al_at(Tr, 1)
                                                                                            )
                                                                                    end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

