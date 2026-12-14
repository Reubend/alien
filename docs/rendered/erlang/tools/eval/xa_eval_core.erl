% [Alien pure view (erlang) | 216 fns, 0 structs | 6 effectful]
-module(alien_mod).
-export([xae_ok_sentinel/0, xae_ret_sentinel/0, xae_err_sentinel/0, xae_mv_sentinel/0, xae_lam_ret_tag/0, xae_future_sentinel/0, xae_raw_struct_tag/0, xae_nan_map_tag/0, xae_make_raw_struct/2, xae_raw_struct_p/1, xae_raw_struct_rkind/1, xae_raw_struct_inner/1, xae_make_nan_map/2, xae_nan_map_p/1, xae_nan_map_base/1, xae_nan_map_entries/1, xae_mapp/1, xae_vecp/1, xae_plain_vec_p/1, xae_map_len_val/1, xae_vec_unwrap/1, xae_raise/1, xae_raise_nonl/1, xae_err_text/1, xae_mvp/1, xae_single/1, xae_fix61p/1, xae_to_fix61/1, xae_clo_flags/6, xae_make_clo_trc/12, xae_make_clo_tr/11, xae_make_clo_t/10, xae_make_lam_clo/7, xae_make_clo_cd/8, xae_make_clo_c/7, xae_make_clo/5, xae_make_builtin/1, xae_make_raw_ctor/7, xae_make_future_id/2, xae_make_future/1, xae_futurep/1, xae_genv_node/1, xae_genv_peers/1, xae_genv_crashed/1, xae_genv_is_child/1, xae_genv_structs/1, xae_genv_stash/1, xae_genv_id/1, xae_genv_pure_p/1, xae_genv_ctr/1, xae_genv_chk/1, xae_genv_fcache/1, xae_genv_barrier/1, xae_genv_try_depth/1, xae_genv_nest_try/1, xae_genv_arena_depth/1, xae_genv_with_bindings/2, xae_genv_with_node/2, xae_genv_with_peers/2, xae_genv_with_crashed/2, xae_genv_with_structs/2, xae_genv_with_stash/2, xae_genv_with_depth/2, xae_genv_with_ctr/2, xae_genv_with_chk/2, xae_genv_with_fcache/2, xae_genv_with_barrier/2, xae_genv_with_try_depth/2, xae_genv_with_nest_try/2, xae_genv_with_arena_depth/2, xae_genv_caps/1, xae_genv_with_caps/2, xae_lenv_find/2, xae_unbound_sentinel/0, xae_hot_bi_p/1, xae_env_define_global/3, xae_list_all_p/2, xae_list_any_p/2, xae_list_map_acc/3, xae_proper_list_len_loop/2, xae_check_proper_list/2, xae_type_name/1, xae_arity_display_name/1, xae_raise_arity/3, xae_raise_arity_min/3, xae_len_gt_p/2, xae_arity0/2, xae_arity1/2, xae_arity2/2, xae_arity3/2, xae_arity4/2, xae_expect_int/2, xae_expect_idx/2, xae_expect_cidx/2, xae_expect_i64/2, xae_expect_str/2, xae_expect_vec/2, xae_expect_map/2, xae_expect_pid/2, xae_expect_slice/2, xae_expect_f64num/2, xae_check_str_list/2, xae_check_str_list_long/1, xae_check_sym_list/2, xae_esc_char/2, xae_esc_loop/4, xae_escape_str/1, xae_is_quote_form/1, xae_collect_list/2, xae_push_rev_elems/2, xae_push_vec_elems/3, xae_fmt_loop/2, xae_format_sexp/1, xae_spaces_loop/2, xae_spaces/1, xae_fmt_list_sep/3, xae_fmt_pretty_items/4, xae_format_pretty/2, xae_format_program_loop/2, xae_format_program/1, xae_unesc_char/2, xae_scan_str/6, xae_all_digits/3, xae_is_int_str/1, xae_fl_digits/3, xae_fl_exp_end/3, xae_fl_lit_p/1, xae_wrap_quotes/2, xae_dot_marker/0, xae_dot_p/1, xae_undot/1, xae_fix_dots/2, xae_build_dotted_rev/2, xae_has_dot_penult/1, xae_close_frame/2, xae_skip_shebang/2, xae_parse_lisp/1, xae_assq/2, xae_eqt_new/0, xae_eqt_has/2, xae_eqt_add/2, xae_eqt_get/2, xae_eqt_put/3, xae_push_vec_work/3, xae_push_map_work/3, xae_push_entries_work/2, xae_pure_loop/2, xae_is_pure_p/1, xae_check_pure/2, xae_wire_needs_pack_loop/2, xae_wire_needs_pack_p/1, xae_wp_take/3, xae_wp_split/3, xae_wp_pair_slots/2, xae_wp_push_vec/3, xae_wp_push_map/3, xae_wp_push_entries/2, xae_wp_build/2, xae_wire_pack_loop/5, xae_wire_pack_go/4, xae_wire_pack/1, xae_dag_resolve/2, xae_dag_resolve_list/3, xae_dag_resolve_map/3, xae_dag_resolve_entries/3, xae_wire_unpack_dag_loop/4, xae_wire_unpack/1, xae_pid_node_id/1, xae_pid_local_id/1, xae_snap_clo/2, xae_snap_lenv/3, xae_snap_fn/1, xae_snap_genv_loop/3, xae_snap_genv/1, xae_restore_lenv/3, xae_restore_val/2, xae_restore_genv_loop/3, xae_actor_entry/4, xae_recv_raw_blocking/1, xae_recv_raw_timeout/2, xae_recv_mbox_until/2, xae_recv_loop/1, xae_recv_timeout_loop/2]).
-export_type([xae_str_list/0, xae_sym_list/0, xae_str_set/0, xae_str_map/0, xae_str_int_map/0, xae_sym_map/0, xae_str_pair/0, xae_lenv/0, xae_tagged_list/0, xae_callable/0, xae_try_res/0, xae_pred/1]).

%% List of strings (escaped chunks, formatted lines, exports, CLI argv, suite names).
-type xae_str_list() :: list(string()).

%% List of symbols (builtin names, parameter lists, symbol key lists).
-type xae_sym_list() :: list(atom()).

%% Set of string keys (type params, alias DFS sets, module export/def sets, lexical shadow sets).
-type xae_str_set() :: #{string() => boolean()}.

%% String-to-string lookup table (module privacy maps).
-type xae_str_map() :: #{string() => string()}.

%% String-to-integer lookup table (module type-arity maps, macro gensym ownership maps).
-type xae_str_int_map() :: #{string() => integer()}.

%% Symbol-keyed table holding arbitrary evaluator values (global bindings, struct/type registry).
-type xae_sym_map() :: #{atom() => any()}.

%% Pair of strings (module prefix and local name).
-type xae_str_pair() :: {string(), string()}.

%% Lexical environment association list mapping bound symbols to runtime values.
-type xae_lenv() :: list({atom(), any()}).

%% Token stream or iterative formatter work stack of tagged items (tag-code . payload).
-type xae_tagged_list() :: list({integer(), any()}).

%% Interpreted callable (closure, builtin, or future) represented as a 0-arg descriptor thunk.
-type xae_callable() :: fun(() -> list()).

%% Result pair from high-level try helpers: (ok-bool . value-or-error-msg).
-type xae_try_res() :: {boolean(), any()}.

%% Polymorphic predicate function type used by higher-order list helpers.
-type xae_pred(A) :: fun((A) -> boolean()).

%% Unforgeable marker tagging normal return values inside catch-return envelopes.
xae_ok_sentinel() ->
    nil.

%% Unforgeable marker tagging (return-val ...) unwind envelopes inside catch-return.
xae_ret_sentinel() ->
    nil.

%% Unforgeable marker tagging raised runtime errors across catch-return boundaries.
xae_err_sentinel() ->
    nil.

%% Unforgeable cons-head marker distinguishing packed multi-values from ordinary lists.
xae_mv_sentinel() ->
    nil.

%% Unforgeable cons-head marker tagging a lambda's single `-> T` return guard, distinct from (mv ...) slot guards.
xae_lam_ret_tag() ->
    nil.

%% Unforgeable vector-slot-0 marker identifying interpreted future thunks.
xae_future_sentinel() ->
    nil.

%% Unforgeable vector-slot-0 marker distinguishing genuine unboxed raw-struct instances from plain boxed vectors.
xae_raw_struct_tag() ->
    nil.

%% Unforgeable vector-slot-0 marker distinguishing maps carrying NaN-containing keys from plain boxed vectors.
xae_nan_map_tag() ->
    nil.

%% Wraps an inner struct vector (#(__struct_name f1 ... fn)) as a genuine unboxed raw-i64 or raw-f64 struct instance.
% -spec xae_make_raw_struct(atom(), list()) -> list().
xae_make_raw_struct(Rkind, Inner) ->
    al_vec([fun xae_raw_struct_tag/0, Rkind, Inner]).

%% Recognizes genuine unboxed raw-struct instances without matching user-forged boxed vectors.
% -spec xae_raw_struct_p(any()) -> boolean().
xae_raw_struct_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (al_len(V) =:= 3) andalso
        (al_at(V, 0) =:= fun xae_raw_struct_tag/0)).

%% Returns the raw-struct kind ('raw-i64 or 'raw-f64) stored on a genuine raw-struct wrapper.
% -spec xae_raw_struct_rkind(list()) -> atom().
xae_raw_struct_rkind(V) ->
    al_at(V, 1).

%% Returns the inner #(__struct_name f1 ... fn) payload vector of a genuine raw-struct wrapper.
% -spec xae_raw_struct_inner(list()) -> list().
xae_raw_struct_inner(V) ->
    al_at(V, 2).

%% Wraps a base host map and a non-empty list of (key . val) entries whose keys contain IEEE NaN.
% -spec xae_make_nan_map(map(), list(any())) -> list().
xae_make_nan_map(Base, Nans) ->
    al_vec([fun xae_nan_map_tag/0, Base, Nans]).

%% Recognizes wrapped maps carrying NaN-containing keys without matching user-forged boxed vectors.
% -spec xae_nan_map_p(any()) -> boolean().
xae_nan_map_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (al_len(V) =:= 3) andalso
        (al_at(V, 0) =:= fun xae_nan_map_tag/0)).

%% Returns the non-NaN host map inside a wrapped nan-map.
% -spec xae_nan_map_base(list()) -> map().
xae_nan_map_base(V) ->
    al_at(V, 1).

%% Returns the (key . val) list of NaN-key entries inside a wrapped nan-map.
% -spec xae_nan_map_entries(list()) -> list(any()).
xae_nan_map_entries(V) ->
    al_at(V, 2).

%% Recognizes any user map value (native host map or wrapped nan-map).
% -spec xae_mapp(any()) -> boolean().
xae_mapp(V) ->
    case is_map(V) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_nan_map_p(V)
    end.

%% Recognizes any user vector value (boxed vec or raw-struct wrapper, excluding wrapped nan-maps).
% -spec xae_vecp(any()) -> boolean().
xae_vecp(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso (not al_truthy(xae_nan_map_p(V)))).

%% Recognizes a plain boxed vector (excluding raw-struct wrappers and wrapped nan-maps).
% -spec xae_plain_vec_p(any()) -> boolean().
xae_plain_vec_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (not al_truthy(xae_raw_struct_p(V))) andalso
        (not al_truthy(xae_nan_map_p(V)))).

%% Returns the total entry count of a native host map or wrapped nan-map.
% -spec xae_map_len_val(any()) -> integer().
xae_map_len_val(M) ->
    case al_truthy(xae_nan_map_p(M)) of
        true -> al_wrap((al_len(xae_nan_map_base(M)) + al_len(xae_nan_map_entries(M))));
        false -> al_len(M)
    end.

%% Returns the underlying payload vector for either a genuine raw-struct wrapper or a plain boxed vec.
% -spec xae_vec_unwrap(list()) -> list().
xae_vec_unwrap(V) ->
    case al_truthy(xae_raw_struct_p(V)) of
        true -> al_at(V, 2);
        false -> V
    end.

%% Unwinds evaluation to the enclosing evaluator boundary with an error envelope.
% -spec xae_raise(string()) -> any().
xae_raise(Msg) ->
    throw({al_return, al_cons(fun xae_err_sentinel/0, Msg)}).

%% Errors the compiled runtime reports WITHOUT a trailing newline (user (error ...) and parse-lisp errors): xa-try must return
%% exactly the same string as compiled code, so these are carried as #(nonl msg) and unwrapped at the boundaries.
% -spec xae_raise_nonl(string()) -> any().
xae_raise_nonl(Msg) ->
    throw({al_return, al_cons(fun xae_err_sentinel/0, al_vec([nonl, Msg]))}).

%% Unwraps the raw error string from either a plain message or a #(nonl msg) wrapper.
xae_err_text(M) ->
    case (is_tuple(M) andalso element(1, M) =:= al_vec) of
        true -> al_at(M, 1);
        false -> M
    end.

%% Recognizes packed multi-value envelopes produced by (values ...) with 2+ results.
% -spec xae_mvp(any()) -> boolean().
xae_mvp(V) ->
    ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= fun xae_mv_sentinel/0)).

%% Truncates a multi-value envelope to its primary (first) value for single-value contexts.
xae_single(V) ->
    case ((is_list(V) andalso V =/= []) andalso (al_car(V) =:= fun xae_mv_sentinel/0)) of
        true -> al_list_head_or(al_cdr(V), nil);
        false -> V
    end.

%% Checks whether an integer fits in Alien's signed 61-bit tagged fixnum range (O(1) tag check).
xae_fix61p(N) ->
    fixnump(N).

%% Inline single-value extraction macro avoiding function-call overhead on non-pair values.
% @macro
xae_single_m(V) ->
    ['let', [['_v#', V]], ['if', ['and', [pairp, '_v#'], [eq, [car, '_v#'], 'xae-mv-sentinel']], ['list-head-or', [cdr, '_v#'], nil], '_v#']].

%% Inline recursion-depth cap check macro avoiding non-inlined helper calls on every expression.
% @macro
xae_depth_limit_m(D, Genv) ->
    ['and', ['fx>=', D, 2500], ['or', ['fx>=', D, 12000], [at, Genv, 4]]].

%% Wraps an arbitrary-precision integer modulo 2^61 into signed 61-bit fixnum range.
xae_to_fix61(N) ->
    case al_truthy(xae_fix61p(N)) of
        true -> N;
        false ->
            M = al_mod(N, 2305843009213693952),
            case (M >= 1152921504606846976) of
                true -> (M - 2305843009213693952);
                false -> M
            end
    end.

%% Interpreted closures and builtins are represented as native 0-arg pure closures
%% returning a descriptor vector, so native functionp/vecp/pairp/mapp/pidp/eq/equal
%% all behave with 100% exact parity without tag collisions or escaping effects.
%% True when tail expression `e` cannot perform a tail call to a user closure (assuming hot builtins are unshadowed).
% local
% -spec xae_expr_no_tc_p(any()) -> boolean().
xae_expr_no_tc_p(E) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> true;
        false -> case (not is_atom(al_car(E))) of
            true -> nil;
            false -> case al_car(E) of
                AlCase_1 when AlCase_1 =:= '+'; AlCase_1 =:= '-'; AlCase_1 =:= '*'; AlCase_1 =:= '='; AlCase_1 =:= '<'; AlCase_1 =:= '>'; AlCase_1 =:= '<='; AlCase_1 =:= '>='; AlCase_1 =:= 'fx+'; AlCase_1 =:= 'fx-'; AlCase_1 =:= 'fx*'; AlCase_1 =:= 'fx='; AlCase_1 =:= 'fx<'; AlCase_1 =:= 'fx>'; AlCase_1 =:= 'fx<='; AlCase_1 =:= 'fx>='; AlCase_1 =:= 'f64+'; AlCase_1 =:= 'f64-'; AlCase_1 =:= cons; AlCase_1 =:= car; AlCase_1 =:= cdr; AlCase_1 =:= cadr; AlCase_1 =:= cddr; AlCase_1 =:= list; AlCase_1 =:= null; AlCase_1 =:= 'not'; AlCase_1 =:= eq; AlCase_1 =:= equal; AlCase_1 =:= numberp; AlCase_1 =:= symbolp; AlCase_1 =:= pairp; AlCase_1 =:= stringp; AlCase_1 =:= quote -> true;
                'if' -> case al_pairp(al_cdr(E)) of
                    true ->
                        case al_pairp(al_cdr(al_cdr(E))) of
                            true ->
                                case al_truthy(xae_expr_no_tc_p(al_car(al_cdr(al_cdr(E))))) of
                                    true ->
                                        case al_null(al_cdr(al_cdr(al_cdr(E)))) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case al_pairp(al_cdr(al_cdr(al_cdr(E)))) of
                                                    true ->
                                                        case al_null(al_cdr(al_cdr(al_cdr(al_cdr(E))))) of
                                                            true ->
                                                                xae_expr_no_tc_p(al_car(al_cdr(al_cdr(al_cdr(E)))));
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
                _ -> nil
            end
        end
    end.

%% True when the last expression of implicit progn `body` cannot tail-call a user closure.
% local
% -spec xae_body_no_tc_p(any()) -> boolean().
xae_body_no_tc_p(Body) ->
    case (not (is_list(Body) andalso Body =/= [])) of
        true -> true;
        false -> case al_null(al_cdr(Body)) of
            true -> xae_expr_no_tc_p(al_car(Body));
            false -> xae_body_no_tc_p(al_cdr(Body))
        end
    end.

%% Precomputes closure dispatch bitmask: bit0=has-contracts, bit1=has-ptypes, bit2=has-ret-type,
%% bit4=is-variadic, bit6=has-length-guards, bit7=body-no-tail-call (bit3=typed-lambda, bit5=shadows-hot-bi).
% -spec xae_clo_flags(any(), any(), any(), any(), any(), integer()) -> integer().
xae_clo_flags(Reqs, Ens, Decs, Ptypes, Rt, RestIdx) ->
    F0 = case ((not (Reqs =:= nil orelse Reqs =:= [])) orelse
        (not (Ens =:= nil orelse Ens =:= [])) orelse
        (not (Decs =:= nil orelse Decs =:= []))) of
        true -> 1;
        false -> 0
    end,
    F1 = case (not (Ptypes =:= nil orelse Ptypes =:= [])) of
        true -> (F0 bor 2);
        false -> F0
    end,
    HasRt = ((not (Rt =:= nil orelse Rt =:= [])) andalso
        ((Rt =:= "any") orelse (Rt =:= "bool") orelse (not al_truthy(xae_pt_trivial_p(Rt))))),
    F2 = case al_truthy(HasRt) of
        true -> (F1 bor 4);
        false -> F1
    end,
    F3 = case (RestIdx >= 0) of
        true -> (F2 bor 16);
        false -> F2
    end,
    case (((not (Ptypes =:= nil orelse Ptypes =:= [])) orelse al_truthy(HasRt)) andalso
        (al_truthy(xae_t21_sig_has_lin_p(Ptypes, Rt)) orelse
            al_truthy(xae_t12_any_lenvar_p(Ptypes)) orelse
            al_truthy(xae_t12_lenvar_pt_p(Rt)))) of
        true -> (F3 bor 64);
        false -> F3
    end.

%% Checks whether any symbol in a parameter or variable list shadows a hot builtin eligible for direct dispatch.
% local
% -spec xae_any_hot_bi_p(any()) -> boolean().
xae_any_hot_bi_p(Xs) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> case (is_atom(al_car(Xs)) andalso al_truthy(xae_hot_bi_p(al_car(Xs)))) of
            true -> true;
            false -> xae_any_hot_bi_p(al_cdr(Xs))
        end;
        false -> case is_atom(Xs) of
            true -> xae_hot_bi_p(Xs);
            false -> nil
        end
    end.

%% Checks whether any lexical binding prefix between `nlenv` and `stop` shadows a hot builtin.
% local
% -spec xae_lenv_has_hot_bi_p(any(), any()) -> boolean().
xae_lenv_has_hot_bi_p(Nlenv, Stop) ->
    case ((Nlenv =:= nil orelse Nlenv =:= []) orelse (Nlenv =:= Stop)) of
        true -> nil;
        false -> case (is_atom(al_car(al_car(Nlenv))) andalso al_truthy(xae_hot_bi_p(al_car(al_car(Nlenv))))) of
            true -> true;
            false -> xae_lenv_has_hot_bi_p(al_cdr(Nlenv), Stop)
        end
    end.

%% Marks `genv` slot 16 (`hot-redef`) when `sym` shadows a hot builtin so fast dispatch falls back cleanly.
% local
% -spec xae_genv_mark_hot_if(atom(), list()) -> list().
xae_genv_mark_hot_if(Sym, Genv) ->
    case ((xae_genv_hot_redef(Genv) =:= 0) andalso al_truthy(xae_hot_bi_p(Sym))) of
        true -> al_put(Genv, 16, 1);
        false -> Genv
    end.

%% Builds an interpreted closure carrying contracts, type guards, and optional &rest index in a uniform 14-slot vector
%% whose last slot is the declared capability mask the call narrows the capability context to (-1: no narrowing).
% -spec xae_make_clo_trc(any(), any(), xae_lenv(), list(), any(), any(), any(), any(), any(), any(), integer(), any()) -> xae_callable().
xae_make_clo_trc(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt, RestIdx, Caps) ->
    F0 = xae_clo_flags(Reqs, Ens, Decs, Ptypes, Rt, RestIdx),
    F1 = case (al_truthy(xae_any_hot_bi_p(Params)) orelse al_truthy(xae_lenv_has_hot_bi_p(Lenv, nil))) of
        true -> (F0 bor 32);
        false -> F0
    end,
    F2 = case ((not ((F1 band 4) =:= 0)) andalso al_truthy(xae_body_no_tc_p(Body))) of
        true -> (F1 bor 128);
        false -> F1
    end,
    Desc = al_vec(['xae-clo', Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt, F2, RestIdx, Caps]),
    fun() -> Desc end.

%% Builds an interpreted closure that keeps its caller's capability context (impl methods, accessors, wrappers).
% -spec xae_make_clo_tr(any(), any(), xae_lenv(), list(), any(), any(), any(), any(), any(), any(), integer()) -> xae_callable().
xae_make_clo_tr(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt, RestIdx) ->
    xae_make_clo_trc(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt, RestIdx, -1).

%% Builds a non-variadic interpreted closure carrying contracts plus parameter/return runtime type guards.
% -spec xae_make_clo_t(any(), any(), xae_lenv(), list(), any(), any(), any(), any(), any(), any()) -> xae_callable().
xae_make_clo_t(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt) ->
    xae_make_clo_tr(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, Ptypes, Rt, -1).

%% Builds an anonymous `lambda` closure: flags bit 3 (8) marks a typed lambda, whose parameter guards fail with compiled
%% code's lambda-specific message (a def may itself be named |<lambda>|, so the name cannot tell them apart). A lambda
%% keeps the capability context of whoever calls it, as its latent effects are charged to that caller.
% -spec xae_make_lam_clo(any(), any(), xae_lenv(), list(), any(), any(), integer()) -> xae_callable().
xae_make_lam_clo(Params, Body, Lenv, Genv, Ptypes, Rt, RestIdx) ->
    F0 = xae_clo_flags(nil, nil, nil, Ptypes, Rt, RestIdx),
    F1 = case (Ptypes =:= nil orelse Ptypes =:= []) of
        true -> F0;
        false -> (F0 bor 8)
    end,
    F2 = case (al_truthy(xae_any_hot_bi_p(Params)) orelse al_truthy(xae_lenv_has_hot_bi_p(Lenv, nil))) of
        true -> (F1 bor 32);
        false -> F1
    end,
    Desc = al_vec([
        'xae-clo',
        Params,
        Body,
        Lenv,
        Genv,
        "<lambda>",
        nil,
        nil,
        nil,
        Ptypes,
        Rt,
        F2,
        RestIdx,
        -1
    ]),
    fun() -> Desc end.

%% Builds an interpreted closure with requires, ensures, and decreases contracts (no runtime type guards).
% -spec xae_make_clo_cd(any(), any(), xae_lenv(), list(), any(), any(), any(), any()) -> xae_callable().
xae_make_clo_cd(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs) ->
    xae_make_clo_t(Params, Body, Lenv, Genv, Name, Reqs, Ens, Decs, nil, nil).

%% Builds an interpreted closure with requires/ensures contracts and no decreases or type guards.
% -spec xae_make_clo_c(any(), any(), xae_lenv(), list(), any(), any(), any()) -> xae_callable().
xae_make_clo_c(Params, Body, Lenv, Genv, Name, Reqs, Ens) ->
    xae_make_clo_cd(Params, Body, Lenv, Genv, Name, Reqs, Ens, nil).

%% Builds a plain interpreted closure with no contracts or runtime type annotations.
% -spec xae_make_clo(any(), any(), xae_lenv(), list(), any()) -> xae_callable().
xae_make_clo(Params, Body, Lenv, Genv, Name) ->
    xae_make_clo_c(Params, Body, Lenv, Genv, Name, nil, nil).

%% Wraps a builtin name in a zero-arg descriptor closure for uniform functionp/eq parity.
% -spec xae_make_builtin(atom()) -> xae_callable().
xae_make_builtin(Bname) ->
    Desc = al_vec(['xae-builtin', Bname]),
    fun() -> Desc end.

%% Wraps an unboxed raw-struct constructor descriptor so user code cannot forge raw struct instances via vec;
%% `reqs` carries the declared field invariants, checked under --check-contracts like any other requires clause.
% -spec xae_make_raw_ctor(any(), atom(), atom(), any(), list(), any(), any()) -> xae_callable().
xae_make_raw_ctor(Params, Tag, Rkind, Ptypes, Genv, Name, Reqs) ->
    Desc = al_vec(['xae-raw-ctor', Params, Tag, Rkind, Ptypes, Genv, Name, Reqs]),
    fun() -> Desc end.

%% Wraps a thunk closure and memoization id in a future descriptor closure.
% -spec xae_make_future_id(integer(), any()) -> xae_callable().
xae_make_future_id(Fid, Val) ->
    Desc = al_vec([fun xae_future_sentinel/0, Val, Fid]),
    fun() -> Desc end.

%% Wraps a restored or uncached thunk in a future descriptor closure with id -1.
% -spec xae_make_future(any()) -> xae_callable().
xae_make_future(Val) ->
    xae_make_future_id(-1, Val).

%% Recognizes interpreted future objects without misclassifying ordinary closures.
% -spec xae_futurep(any()) -> boolean().
xae_futurep(V) ->
    case al_truthy(functionp(V)) of
        true ->
            begin
                Desc = V(),
                ((is_tuple(Desc) andalso element(1, Desc) =:= al_vec) andalso
                    (al_len(Desc) >= 2) andalso
                    (al_at(Desc, 0) =:= fun xae_future_sentinel/0))
            end;
        false -> nil
    end.

%% genv slots: bindings, node, peers, crashed, child, structs, stash, env-id, depth, contracts,
%% pending return guards, future cache, barrier, try-depth, nest-try, arena-depth, hot-redef, map mode, capability context.
%% Reads the global symbol-to-value binding map from evaluator state.
% local
% -spec xae_genv_bindings(list()) -> xae_sym_map().
xae_genv_bindings(Genv) ->
    al_at(Genv, 0).

%% Reads the local distributed-actor node descriptor from evaluator state.
% -spec xae_genv_node(list()) -> any().
xae_genv_node(Genv) ->
    al_at(Genv, 1).

%% Reads the map of connected remote actor peer nodes from evaluator state.
% -spec xae_genv_peers(list()) -> map().
xae_genv_peers(Genv) ->
    al_at(Genv, 2).

%% Reads the set of child actor pids that reported internal crash tags.
% -spec xae_genv_crashed(list()) -> map().
xae_genv_crashed(Genv) ->
    al_at(Genv, 3).

%% Returns whether this evaluator instance runs inside a spawned child actor thread.
% -spec xae_genv_is_child(list()) -> boolean().
xae_genv_is_child(Genv) ->
    al_at(Genv, 4).

%% Reads the struct/ADT descriptor and type-declaration registry from evaluator state.
% -spec xae_genv_structs(list()) -> xae_sym_map().
xae_genv_structs(Genv) ->
    al_at(Genv, 5).

%% Reads the selective-receive mailbox stash of unmatched actor messages.
% -spec xae_genv_stash(list()) -> list(any()).
xae_genv_stash(Genv) ->
    al_at(Genv, 6).

%% Reads the unique environment identity used to detect cross-environment closure calls.
% -spec xae_genv_id(list()) -> any().
xae_genv_id(Genv) ->
    al_at(Genv, 7).

%% Returns t iff genv is a sandboxed pure macro-expansion environment where effectful builtins are forbidden.
% -spec xae_genv_pure_p(list()) -> boolean().
xae_genv_pure_p(Genv) ->
    Gid = xae_genv_id(Genv),
    ((is_list(Gid) andalso Gid =/= []) andalso (al_car(Gid) =:= 'pure-env')).

%% Reads the current non-tail evaluation nesting depth for recursion-limit enforcement.
% local
% -spec xae_genv_depth(list()) -> integer().
xae_genv_depth(Genv) ->
    al_at(Genv, 8).

%% Reads whether --check-contracts runtime contract checking is enabled.
% -spec xae_genv_ctr(list()) -> boolean().
xae_genv_ctr(Genv) ->
    al_at(Genv, 9).

%% Reads the (depth . pending-return-types) frame used for O(1)-stack typed tail calls.
% -spec xae_genv_chk(list()) -> any().
xae_genv_chk(Genv) ->
    al_at(Genv, 10).

%% Reads the (next-id . results-map) future memoization cache from evaluator state.
% -spec xae_genv_fcache(list()) -> any().
xae_genv_fcache(Genv) ->
    al_at(Genv, 11).

%% 12: task barrier flag (t while evaluating a pmap/pmap-vec/pfold/force/par-let task body outside any catch-return of that body)
% -spec xae_genv_barrier(list()) -> boolean().
xae_genv_barrier(Genv) ->
    al_at(Genv, 12).

%% Reads the current xa-try nesting depth from evaluator state (0 outside xa-try).
% -spec xae_genv_try_depth(list()) -> integer().
xae_genv_try_depth(Genv) ->
    al_at(Genv, 13).

%% Reads the cached native xa-try nestability probe result (0 unchecked, 1 nestable, -1 not nestable).
% -spec xae_genv_nest_try(list()) -> integer().
xae_genv_nest_try(Genv) ->
    al_at(Genv, 14).

%% Reads the active with-arena nesting depth (capped at 64 for compiled-runtime parity).
% -spec xae_genv_arena_depth(list()) -> integer().
xae_genv_arena_depth(Genv) ->
    al_at(Genv, 15).

%% Returns non-zero once any hot pure builtin has been globally redefined, disabling direct fast paths.
% local
% -spec xae_genv_hot_redef(list()) -> integer().
xae_genv_hot_redef(Genv) ->
    al_at(Genv, 16).

%% Only certified closed CLI programs may omit raw-wrapper reconciliation in native HAMT operations.
% local
% -spec xae_genv_plain_maps_p(list()) -> boolean().
xae_genv_plain_maps_p(Genv) ->
    (al_at(Genv, 17) =:= 'plain-maps').

%% Returns updated evaluator state with a replaced global binding map.
% -spec xae_genv_with_bindings(list(), xae_sym_map()) -> list().
xae_genv_with_bindings(Genv, Nb) ->
    al_put(Genv, 0, Nb).

%% Returns updated evaluator state with a replaced local distributed node descriptor.
% -spec xae_genv_with_node(list(), any()) -> list().
xae_genv_with_node(Genv, Nn) ->
    al_put(Genv, 1, Nn).

%% Returns updated evaluator state with a replaced remote actor peer table.
% -spec xae_genv_with_peers(list(), map()) -> list().
xae_genv_with_peers(Genv, Np) ->
    al_put(Genv, 2, Np).

%% Returns updated evaluator state with a replaced crashed-child pid set.
% -spec xae_genv_with_crashed(list(), map()) -> list().
xae_genv_with_crashed(Genv, Nc) ->
    al_put(Genv, 3, Nc).

%% Returns updated evaluator state with a replaced struct/ADT metadata registry.
% -spec xae_genv_with_structs(list(), xae_sym_map()) -> list().
xae_genv_with_structs(Genv, Ns) ->
    al_put(Genv, 5, Ns).

%% Returns updated evaluator state with a replaced selective-receive message stash.
% -spec xae_genv_with_stash(list(), list(any())) -> list().
xae_genv_with_stash(Genv, Nst) ->
    al_put(Genv, 6, Nst).

%% Returns updated evaluator state with a replaced non-tail recursion depth counter.
% -spec xae_genv_with_depth(list(), integer()) -> list().
xae_genv_with_depth(Genv, Nd) ->
    al_put(Genv, 8, Nd).

%% Returns updated evaluator state with contract-checking mode toggled.
% -spec xae_genv_with_ctr(list(), boolean()) -> list().
xae_genv_with_ctr(Genv, Nc) ->
    al_put(Genv, 9, Nc).

%% Returns updated evaluator state with a replaced pending typed-return check frame.
% -spec xae_genv_with_chk(list(), any()) -> list().
xae_genv_with_chk(Genv, Nck) ->
    al_put(Genv, 10, Nck).

%% Returns updated evaluator state with a replaced future memoization cache.
% -spec xae_genv_with_fcache(list(), any()) -> list().
xae_genv_with_fcache(Genv, Nfc) ->
    al_put(Genv, 11, Nfc).

%% Returns updated evaluator state with the parallel-task catch-return barrier flag updated.
% -spec xae_genv_with_barrier(list(), boolean()) -> list().
xae_genv_with_barrier(Genv, Nb) ->
    al_put(Genv, 12, Nb).

%% Returns updated evaluator state with a replaced xa-try nesting depth.
% -spec xae_genv_with_try_depth(list(), integer()) -> list().
xae_genv_with_try_depth(Genv, Td) ->
    al_put(Genv, 13, Td).

%% Returns updated evaluator state with a replaced native xa-try nestability cache flag.
% -spec xae_genv_with_nest_try(list(), integer()) -> list().
xae_genv_with_nest_try(Genv, Nt) ->
    al_put(Genv, 14, Nt).

%% Returns updated evaluator state with the active with-arena nesting depth updated.
% -spec xae_genv_with_arena_depth(list(), integer()) -> list().
xae_genv_with_arena_depth(Genv, Nad) ->
    al_put(Genv, 15, Nad).

%% Reads the running function's capability context (slot 18) without `vec-get-or` overhead.
% -spec xae_genv_caps(list()) -> integer().
xae_genv_caps(Genv) ->
    case (al_len(Genv) > 18) of
        true -> al_at(Genv, 18);
        false -> 767
    end.

%% Returns updated evaluator state with a replaced capability context.
% -spec xae_genv_with_caps(list(), integer()) -> list().
xae_genv_with_caps(Genv, C) ->
    al_put(Genv, 18, C).

%% Searches lexical bindings by symbol identity (4x unrolled to minimize loop calls on deeper frames).
% -spec xae_lenv_find(K, list({K, V})) -> any().
xae_lenv_find(Sym, Lenv) ->
    case (Lenv =:= nil orelse Lenv =:= []) of
        true -> nil;
        false ->
            E0 = al_car(Lenv),
            R1 = al_cdr(Lenv),
            case (al_car(E0) =:= Sym) of
                true -> E0;
                false -> case (R1 =:= nil orelse R1 =:= []) of
                    true -> nil;
                    false -> E1 = al_car(R1),
                    R2 = al_cdr(R1),
                    case (al_car(E1) =:= Sym) of
                        true -> E1;
                        false -> case (R2 =:= nil orelse R2 =:= []) of
                            true -> nil;
                            false -> E2 = al_car(R2),
                            R3 = al_cdr(R2),
                            case (al_car(E2) =:= Sym) of
                                true -> E2;
                                false -> case (R3 =:= nil orelse R3 =:= []) of
                                    true -> nil;
                                    false -> E3 = al_car(R3),
                                    case (al_car(E3) =:= Sym) of
                                        true -> E3;
                                        false -> xae_lenv_find(Sym, al_cdr(R3))
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Private missing-binding marker keeps bound nil distinct from an absent global.
xae_unbound_sentinel() ->
    nil.

%% Rejects a trait method named outside call-head position. Wave-T9C resolves every trait call statically to its
%% impl helper, so the compiler has no dispatcher object to pass around and rejects the bare name; the evaluator's
%% internal dispatcher binding must not make a first-class trait method work here but not when compiled.
% local
% -spec xae_chk_not_trait_value(atom(), any()) -> any().
xae_chk_not_trait_value(Sym, V) ->
    case (al_at(V(), 0) =:= 'xae-trait-disp') of
        true -> xae_raise(("Unbound variable: " ++ al_str(Sym)));
        false -> V
    end.

%% Resolves lexical and global bindings before falling back to the unbound t/nil constants and to the
%% `<fn>__xat_<type>` specialization names the monomorphizer's naming contract publishes.
% local
% -spec xae_env_lookup(atom(), xae_lenv(), list()) -> any().
xae_env_lookup(Sym, Lenv, Genv) ->
    Ent = xae_lenv_find(Sym, Lenv),
    case al_truthy(Ent) of
        true -> al_cdr(Ent);
        false ->
            V = al_map_get_or(xae_genv_bindings(Genv), Sym, fun xae_unbound_sentinel/0),
            case (not (V =:= fun xae_unbound_sentinel/0)) of
                true -> V;
                false -> case (Sym =:= true) of
                    true -> true;
                    false -> case (Sym =:= nil) of
                        true -> nil;
                        false -> Spec = xae_xat_spec_lookup(Sym, Genv),
                        case (Spec =:= nil orelse Spec =:= []) of
                            true -> xae_raise(("Unbound symbol: " ++ al_str(Sym)));
                            false -> Spec
                        end
                    end
                end
            end
    end.

%% Returns t iff sym is one of the hot pure builtins eligible for unshadowed direct dispatch in xae-eval-special-d.
% -spec xae_hot_bi_p(atom()) -> boolean().
xae_hot_bi_p(Sym) ->
    case Sym of
        AlCase_1 when AlCase_1 =:= '='; AlCase_1 =:= '-'; AlCase_1 =:= '+'; AlCase_1 =:= '*'; AlCase_1 =:= mod; AlCase_1 =:= '<'; AlCase_1 =:= '>'; AlCase_1 =:= '<='; AlCase_1 =:= '>='; AlCase_1 =:= cons; AlCase_1 =:= car; AlCase_1 =:= cdr; AlCase_1 =:= cadr; AlCase_1 =:= cddr; AlCase_1 =:= nth; AlCase_1 =:= list; AlCase_1 =:= apply; AlCase_1 =:= funcall; AlCase_1 =:= null; AlCase_1 =:= 'not'; AlCase_1 =:= eq; AlCase_1 =:= equal; AlCase_1 =:= numberp; AlCase_1 =:= symbolp; AlCase_1 =:= pairp; AlCase_1 =:= stringp; AlCase_1 =:= 'map-get'; AlCase_1 =:= get; AlCase_1 =:= 'map-put'; AlCase_1 =:= 'fx+'; AlCase_1 =:= 'fx-'; AlCase_1 =:= 'fx*'; AlCase_1 =:= 'fx='; AlCase_1 =:= 'fx<'; AlCase_1 =:= 'fx>'; AlCase_1 =:= 'fx<='; AlCase_1 =:= 'fx>='; AlCase_1 =:= 'f64+'; AlCase_1 =:= 'f64-'; AlCase_1 =:= byte -> true;
        _ -> nil
    end.

%% Inserts or overwrites a top-level symbol binding in the threaded global environment, invalidating hot-builtin fast paths if needed.
% -spec xae_env_define_global(atom(), any(), list()) -> list().
xae_env_define_global(Sym, Val, Genv) ->
    G1 = xae_genv_with_bindings(Genv, al_put(xae_genv_bindings(Genv), Sym, Val)),
    case ((xae_genv_hot_redef(G1) =:= 0) andalso al_truthy(xae_hot_bi_p(Sym))) of
        true -> al_put(G1, 16, 1);
        false -> G1
    end.

%% Tests whether every element of a proper list satisfies a predicate (tail-recursive).
% -spec xae_list_all_p(xae_pred(A), list(A)) -> boolean().
xae_list_all_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xae_list_all_p(Pred, al_cdr(Xs));
            false -> nil
        end
    end.

%% Tests whether any element of a proper list satisfies a predicate (tail-recursive).
% -spec xae_list_any_p(xae_pred(A), list(A)) -> boolean().
xae_list_any_p(Pred, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xae_list_any_p(Pred, al_cdr(Xs))
        end
    end.

%% Maps a function over a proper list using an accumulator (tail-recursive).
% -spec xae_list_map_acc(fun((A) -> B), list(A), list(B)) -> list(B).
xae_list_map_acc(F, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_list_map_acc(F, al_cdr(Xs), al_cons(F(al_car(Xs)), Acc))
    end.

%% Counts elements of a proper list tail-recursively, returning -1 on improper/dotted tails.
% -spec xae_proper_list_len_loop(any(), integer()) -> integer().
xae_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Verifies a value is a proper list and returns its length, raising a formatted error otherwise.
% -spec xae_check_proper_list(any(), string()) -> integer().
xae_check_proper_list(Xs, Who) ->
    N = xae_proper_list_len_loop(Xs, 0),
    case (N < 0) of
        true -> xae_raise((Who ++ ": expected proper list, got " ++ xae_format_sexp(Xs)));
        false -> N
    end.

%% Maps a runtime value to the compiler-parity type name used in error diagnostics.
% -spec xae_type_name(any()) -> string().
xae_type_name(V) ->
    case (V =:= nil orelse V =:= []) of
        true -> "nil";
        false -> case is_number(V) of
            true -> "integer";
            false -> case (is_list(V) andalso V =/= []) of
                true -> "pair";
                false -> case is_list(V) of
                    true -> "string";
                    false -> case is_atom(V) of
                        true -> "symbol";
                        false -> case al_truthy(xae_futurep(V)) of
                            true -> "object";
                            false -> case al_truthy(functionp(V)) of
                                true -> "function";
                                false -> case is_float(V) of
                                    true -> "f64";
                                    false -> case al_truthy(xae_nan_map_p(V)) of
                                        true -> "map";
                                        false -> case al_truthy(xae_raw_struct_p(V)) of
                                            true -> "struct";
                                            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                true -> "vec";
                                                false -> case is_map(V) of
                                                    true -> "map";
                                                    false -> case al_truthy(slicep(V)) of
                                                        true -> "slice";
                                                        false -> case is_pid(V) of
                                                            true -> "pid";
                                                            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                true -> "i64-vec";
                                                                false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                    true -> "f64-vec";
                                                                    false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                        true -> "f32-vec";
                                                                        false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                            true -> "i32-vec";
                                                                            false -> case (is_tuple(V) andalso element(1, V) =:= al_vec) of
                                                                                true -> "u8-vec";
                                                                                false -> case al_truthy(strbufp(V)) of
                                                                                    true -> "strbuf";
                                                                                    false -> "object"
                                                                                end
                                                                            end
                                                                        end
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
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

%% Normalizes anonymous lambda/future/empty names to "function" for arity mismatch messages.
% -spec xae_arity_display_name(any()) -> string().
xae_arity_display_name(FnName) ->
    case ((FnName =:= nil orelse FnName =:= []) orelse
        (FnName =:= "") orelse
        (FnName =:= "<lambda>") orelse
        (FnName =:= "<future>")) of
        true -> "function";
        false -> FnName
    end.

%% Raises an exact-arity mismatch error matching the compiled runtime's diagnostic format.
% -spec xae_raise_arity(any(), integer(), integer()) -> any().
xae_raise_arity(FnName, Expected, Got) ->
    xae_raise(
        ("Arity mismatch: " ++ xae_arity_display_name(FnName) ++ " expects " ++ al_str(Expected) ++ case (Expected =:= 1) of
            true -> " argument, got ";
            false -> " arguments, got "
        end ++ al_str(Got))
    ).

%% Raises a minimum-arity mismatch error for variadic callables like funcall and apply.
% -spec xae_raise_arity_min(any(), integer(), integer()) -> any().
xae_raise_arity_min(FnName, MinN, Got) ->
    xae_raise(
        ("Arity mismatch: " ++ xae_arity_display_name(FnName) ++ " expects at least " ++ al_str(MinN) ++ case (MinN =:= 1) of
            true -> " argument, got ";
            false -> " arguments, got "
        end ++ al_str(Got))
    ).

%% Tests whether a list has strictly more than a threshold number of pairs without scanning the full tail.
% -spec xae_len_gt_p(any(), integer()) -> boolean().
xae_len_gt_p(Xs, Lim) ->
    case (Lim =< 0) of
        true -> (is_list(Xs) andalso Xs =/= []);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_len_gt_p(al_cdr(Xs), al_wrap((Lim - 1)));
            false -> nil
        end
    end.

%% Enforces zero-argument arity for nullary builtins.
xae_arity0(Args, Name) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false -> xae_raise_arity("function", 0, xae_proper_list_len_loop(Args, 0))
    end.

%% Enforces unary arity and extracts the single argument for 1-arg builtins.
xae_arity1(Args, Name) ->
    case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
        true -> al_car(Args);
        false -> xae_raise_arity("function", 1, xae_proper_list_len_loop(Args, 0))
    end.

%% Enforces binary arity for 2-arg builtins.
xae_arity2(Args, Name) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_null(al_cdr(al_cdr(Args)))) of
        true -> Args;
        false -> xae_raise_arity("function", 2, xae_proper_list_len_loop(Args, 0))
    end.

%% Enforces ternary arity for 3-arg builtins.
xae_arity3(Args, Name) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_null(al_cdr(al_cdr(al_cdr(Args))))) of
        true -> Args;
        false -> xae_raise_arity("function", 3, xae_proper_list_len_loop(Args, 0))
    end.

%% Enforces 4-argument arity for 4-arg builtins.
xae_arity4(Args, Name) ->
    case ((is_list(Args) andalso Args =/= []) andalso
        al_pairp(al_cdr(Args)) andalso
        al_pairp(al_cdr(al_cdr(Args))) andalso
        al_pairp(al_cdr(al_cdr(al_cdr(Args)))) andalso
        al_null(al_cdr(al_cdr(al_cdr(al_cdr(Args)))))) of
        true -> Args;
        false -> xae_raise_arity("function", 4, xae_proper_list_len_loop(Args, 0))
    end.

%% Validates that a builtin argument is an integer (fixnum or BigInt).
xae_expect_int(V, Name) ->
    case is_number(V) of
        true -> V;
        false -> xae_raise("Expected integer")
    end.

%% Validates that an index argument is a 61-bit fixnum, rejecting BigInt indices for AOT parity.
xae_expect_idx(V, Name) ->
    case (is_number(V) andalso al_truthy(xae_fix61p(V))) of
        true -> V;
        false -> xae_raise("Expected integer")
    end.

%% Validates a vec, packed-vec or slice index: like compiled code, any non-fixnum (another type or a BigInt) is out of bounds.
xae_expect_cidx(V, Name) ->
    case (is_number(V) andalso al_truthy(xae_fix61p(V))) of
        true -> V;
        false -> xae_raise("Index out of bounds")
    end.

%% Validates that a value is an integer within signed 64-bit raw i64 range, raising overflow or type error.
xae_expect_i64(V, Name) ->
    case al_truthy(xae_fix64p(V)) of
        true -> V;
        false -> case is_number(V) of
            true -> xae_raise("i64 overflow: value is outside the 64-bit raw i64 range (-9223372036854775808 to 9223372036854775807)");
            false -> xae_raise(("Type error: expected i64, got " ++ xae_type_name(V)))
        end
    end.

%% Validates that a builtin argument is a string.
xae_expect_str(V, Name) ->
    case is_list(V) of
        true -> V;
        false -> xae_raise("Expected string")
    end.

%% Validates that an argument is a vector, matching compiled runtime error messages per caller builtin.
xae_expect_vec(V, Name) ->
    case al_truthy(xae_vecp(V)) of
        true -> V;
        false -> case ((Name =:= "vec-ref") orelse (Name =:= "vec-set")) of
            true -> xae_raise((Name ++ " expects vec, got " ++ xae_type_name(V)));
            false -> case (Name =:= "vec-len") of
                true -> xae_raise("Index out of bounds");
                false -> case (Name =:= "pmap-vec") of
                    true -> xae_raise("Runtime type error");
                    false -> xae_raise("Expected vector")
                end
            end
        end
    end.

%% Validates that a builtin argument is a map.
xae_expect_map(V, Name) ->
    case al_truthy(xae_mapp(V)) of
        true -> V;
        false -> xae_raise("Expected map")
    end.

%% Validates that a builtin argument is an actor pid.
xae_expect_pid(V, Name) ->
    case is_pid(V) of
        true -> V;
        false -> xae_raise("Expected pid")
    end.

%% Validates that a builtin argument is a byte slice.
xae_expect_slice(V, Name) ->
    case al_truthy(slicep(V)) of
        true -> V;
        false -> xae_raise("Expected slice")
    end.

%% Validates that an argument is numeric (f64 or integer) with caller-specific type error parity.
xae_expect_f64num(V, Name) ->
    case (is_float(V) orelse is_number(V)) of
        true -> V;
        false -> case ((Name =:= "f64-vec-from-list") orelse (Name =:= "f64-vec-set")) of
            true -> xae_raise(("expected an f64 value, got " ++ xae_type_name(V)));
            false -> xae_raise("Expected integer")
        end
    end.

%% Validates that a proper list contains only strings.
xae_check_str_list(Xs, Who) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xae_expect_str(al_car(Xs), Who),
            xae_check_str_list(al_cdr(Xs), Who);
            false -> xae_raise((Who ++ " expects proper list of strings"))
        end
    end.

%% Validates string elements for >1030-arg string-append calls with compiler-parity diagnostics.
xae_check_str_list_long(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case is_list(al_car(Xs)) of
                true -> xae_check_str_list_long(al_cdr(Xs));
                false -> xae_raise(("string-append expects strings, got " ++ xae_type_name(al_car(Xs))))
            end;
            false -> xae_raise("Expected string")
        end
    end.

%% Validates that a proper list contains only symbols (used by export and macro forms).
xae_check_sym_list(Xs, Who) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case is_atom(al_car(Xs)) of
                true -> xae_check_sym_list(al_cdr(Xs), Who);
                false -> xae_raise((Who ++ " expects symbol, got " ++ xae_format_sexp(al_car(Xs))))
            end;
            false -> xae_raise((Who ++ " expects proper list of symbols"))
        end
    end.

%% Maps escapable ASCII control/quote/backslash byte codes to their Lisp string-literal escapes.
% -spec xae_esc_char(integer(), string()) -> string().
xae_esc_char(Cc, Ch) ->
    case Cc of
        92 -> "\\\\";
        34 -> "\\\"";
        10 -> "\\n";
        9 -> "\\t";
        13 -> "\\r";
        _ -> Ch
    end.

%% Tail-recursively scans string bytes and wraps the escaped text in double quotes.
% -spec xae_esc_loop(string(), integer(), integer(), xae_str_list()) -> string().
xae_esc_loop(S, Idx, Lim, Acc) ->
    case (Idx >= Lim) of
        true -> bytes_concat(lists:reverse(al_cons("\"", Acc)));
        false ->
            Cc = al_at(S, Idx),
            Rep = case ((Cc =:= 92) orelse (Cc =:= 34) orelse (Cc =:= 10) orelse (Cc =:= 9) orelse (Cc =:= 13)) of
                true -> xae_esc_char(Cc, "");
                false -> string_ref(S, Idx)
            end,
            xae_esc_loop(S, al_wrap((Idx + 1)), Lim, al_cons(Rep, Acc))
    end.

%% Formats a string as a double-quoted Lisp literal with standard backslash escapes.
% -spec xae_escape_str(string()) -> string().
xae_escape_str(S) ->
    xae_esc_loop(S, 0, al_len(S), ["\""]).

%% Recognizes 2-element (quote x) lists so the formatter prints them using shorthand 'x syntax.
% -spec xae_is_quote_form(any()) -> boolean().
xae_is_quote_form(V) ->
    ((is_list(V) andalso V =/= []) andalso
        (al_car(V) =:= quote) andalso
        al_pairp(al_cdr(V)) andalso
        al_null(al_cdr(al_cdr(V)))).

%% Splits a pair chain into reversed proper elements and its final tail (nil or dotted cdr).
% -spec xae_collect_list(any(), list(any())) -> {list(any()), any()}.
xae_collect_list(Cur, Acc) ->
    case (is_list(Cur) andalso Cur =/= []) of
        true -> xae_collect_list(al_cdr(Cur), al_cons(al_car(Cur), Acc));
        false -> al_cons(Acc, Cur)
    end.

%% Pushes reversed list elements separated by spaces onto the iterative formatter work stack.
% -spec xae_push_rev_elems(list(any()), xae_tagged_list()) -> xae_tagged_list().
xae_push_rev_elems(Relems, Stk) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> Stk;
        false ->
            S1 = al_cons(al_cons(1, al_car(Relems)), Stk),
            Nxt = al_cdr(Relems),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> S1;
                false -> xae_push_rev_elems(Nxt, al_cons(al_cons(0, " "), S1))
            end
    end.

%% Pushes vector elements in index order separated by spaces onto the iterative formatter stack.
% -spec xae_push_vec_elems(list(), integer(), xae_tagged_list()) -> xae_tagged_list().
xae_push_vec_elems(V, Idx, Stk) ->
    case (Idx < 0) of
        true -> Stk;
        false ->
            S1 = al_cons(al_cons(1, al_at(V, Idx)), Stk),
            case (Idx =:= 0) of
                true -> S1;
                false -> xae_push_vec_elems(V, al_wrap((Idx - 1)), al_cons(al_cons(0, " "), S1))
            end
    end.

%% Stack-driven iterative S-expression serializer matching native format-sexp plus #<fn>/#<future>.
% -spec xae_fmt_loop(xae_tagged_list(), xae_str_list()) -> string().
xae_fmt_loop(Stk, Out) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> bytes_concat(lists:reverse(Out));
        false ->
            Top = al_car(Stk),
            Rem = al_cdr(Stk),
            Tag = al_car(Top),
            Item = al_cdr(Top),
            case (Tag =:= 0) of
                true -> xae_fmt_loop(Rem, al_cons(Item, Out));
                false -> case (Item =:= nil orelse Item =:= []) of
                    true -> xae_fmt_loop(Rem, al_cons("nil", Out));
                    false -> case is_atom(Item) of
                        true -> xae_fmt_loop(Rem, al_cons(xa_std_sym_repr(al_str(Item)), Out));
                        false -> case is_number(Item) of
                            true -> xae_fmt_loop(Rem, al_cons(al_str(Item), Out));
                            false -> case is_list(Item) of
                                true -> xae_fmt_loop(Rem, al_cons(xae_escape_str(Item), Out));
                                false -> case al_truthy(xae_nan_map_p(Item)) of
                                    true -> xae_fmt_loop(Rem, al_cons(("#<map:" ++ al_str(xae_map_len_val(Item)) ++ ">"), Out));
                                    false -> case al_truthy(xae_raw_struct_p(Item)) of
                                        true -> Iv = xae_raw_struct_inner(Item),
                                        N = al_len(Iv),
                                        S1 = al_cons(al_cons(0, ")"), Rem),
                                        S2 = xae_push_vec_elems(Iv, al_wrap((N - 1)), S1),
                                        xae_fmt_loop(S2, al_cons("#(", Out));
                                        false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                            true -> N_1 = al_len(Item),
                                            S1_1 = al_cons(al_cons(0, ")"), Rem),
                                            S2_1 = xae_push_vec_elems(Item, al_wrap((N_1 - 1)), S1_1),
                                            xae_fmt_loop(S2_1, al_cons("#(", Out));
                                            false -> case is_map(Item) of
                                                true -> xae_fmt_loop(Rem, al_cons(("#<map:" ++ al_str(al_len(Item)) ++ ">"), Out));
                                                false -> case is_pid(Item) of
                                                    true -> xae_fmt_loop(Rem, al_cons(format_sexp(Item), Out));
                                                    false -> case is_float(Item) of
                                                        true -> xae_fmt_loop(Rem, al_cons(al_str(Item), Out));
                                                        false -> case ((is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                                                            (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                                                            (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                                                            (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                                                            (is_tuple(Item) andalso element(1, Item) =:= al_vec)) of
                                                            true -> xae_fmt_loop(Rem, al_cons(format_sexp(Item), Out));
                                                            false -> case al_truthy(slicep(Item)) of
                                                                true -> xae_fmt_loop(Rem, al_cons(xae_escape_str(al_str(Item)), Out));
                                                                false -> case al_truthy(functionp(Item)) of
                                                                    true -> xae_fmt_loop(
                                                                        Rem,
                                                                        al_cons(case al_truthy(xae_futurep(Item)) of
                                                                            true -> "#<future>";
                                                                            false -> "#<fn>"
                                                                        end, Out)
                                                                    );
                                                                    false -> case (is_list(Item) andalso Item =/= []) of
                                                                        true -> case al_truthy(xae_is_quote_form(Item)) of
                                                                            true -> xae_fmt_loop(al_cons(al_cons(1, al_car(al_cdr(Item))), Rem), al_cons("'", Out));
                                                                            false ->
                                                                                Col = xae_collect_list(Item, nil),
                                                                                Relems = al_car(Col),
                                                                                Tail = al_cdr(Col),
                                                                                S1_2 = al_cons(al_cons(0, ")"), Rem),
                                                                                S2_2 = case (Tail =:= nil orelse Tail =:= []) of
                                                                                    true -> S1_2;
                                                                                    false -> [al_cons(0, " . ") | al_cons(al_cons(1, Tail), S1_2)]
                                                                                end,
                                                                                S3 = xae_push_rev_elems(Relems, S2_2),
                                                                                xae_fmt_loop(S3, al_cons("(", Out))
                                                                        end;
                                                                        false -> xae_fmt_loop(Rem, al_cons("#<obj>", Out))
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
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

%% Formats any Alien runtime value into its canonical S-expression string representation.
% -spec xae_format_sexp(any()) -> string().
xae_format_sexp(Val) ->
    xae_fmt_loop([al_cons(1, Val)], nil).

%% Tail-recursively builds an indentation string using 8-space chunks to minimize consing.
% -spec xae_spaces_loop(integer(), xae_str_list()) -> string().
xae_spaces_loop(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> case (N >= 8) of
            true -> xae_spaces_loop(al_wrap((N - 8)), al_cons("        ", Acc));
            false -> xae_spaces_loop(al_wrap((N - 1)), al_cons(" ", Acc))
        end
    end.

%% Returns a string of n ASCII spaces for pretty-printer indentation.
% -spec xae_spaces(integer()) -> string().
xae_spaces(N) ->
    xae_spaces_loop(N, nil).

%% Formats a list of values with xae-format-sexp joined by a fixed separator string.
% -spec xae_fmt_list_sep(list(any()), string(), xae_str_list()) -> string().
xae_fmt_list_sep(Xs, Sep, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = xae_format_sexp(al_car(Xs)),
            Nxt = al_cdr(Xs),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> bytes_concat(lists:reverse(al_cons(S, Acc)));
                false -> xae_fmt_list_sep(Nxt, Sep, [Sep | al_cons(S, Acc)])
            end
    end.

%% Formats each sub-form with xae-format-pretty prefixed by a newline-plus-indent pad.
% -spec xae_fmt_pretty_items(list(any()), integer(), string(), xae_str_list()) -> string().
xae_fmt_pretty_items(Xs, Ind, Pad, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = (Pad ++ xae_format_pretty(al_car(Xs), Ind)),
            xae_fmt_pretty_items(al_cdr(Xs), Ind, Pad, al_cons(S, Acc))
    end.

%% 88-column pretty printer for def/let/par-let/if/progn forms matching native format-program.
% -spec xae_format_pretty(any(), integer()) -> string().
xae_format_pretty(Val, Ind) ->
    case ((is_list(Val) andalso Val =/= []) andalso
        ((al_car(Val) =:= defun) orelse
            (al_car(Val) =:= 'defun-local') orelse
            (al_car(Val) =:= def) orelse
            (al_car(Val) =:= 'def-'))) of
        true ->
            N = xae_proper_list_len_loop(Val, 0),
            case (N >= 4) of
                true ->
                    Kw = al_str(al_car(Val)),
                    Nm = xae_format_sexp(al_nth(1, Val)),
                    Ps = al_nth(2, Val),
                    Pstr = xae_format_sexp(Ps),
                    Body = al_cdr(al_cdr(al_cdr(Val))),
                    Hdr = ("(" ++ Kw ++ " " ++ Nm ++ " " ++ Pstr),
                    Flat = (Hdr ++ " " ++ xae_fmt_list_sep(Body, " ", nil) ++ ")"),
                    case (al_wrap((al_len(Flat) + Ind)) =< 88) of
                        true -> Flat;
                        false ->
                            Nind = al_wrap((Ind + 2)),
                            Pad = ("\n" ++ xae_spaces(Nind)),
                            (Hdr ++ xae_fmt_pretty_items(Body, Nind, Pad, nil) ++ ")")
                    end;
                false -> xae_format_sexp(Val)
            end;
        false ->
            Flat_1 = xae_format_sexp(Val),
            case ((al_wrap((al_len(Flat_1) + Ind)) =< 88) orelse (not (is_list(Val) andalso Val =/= []))) of
                true -> Flat_1;
                false ->
                    N_1 = xae_proper_list_len_loop(Val, 0),
                    case (N_1 < 0) of
                        true -> Flat_1;
                        false ->
                            Hd = al_car(Val),
                            Nind_1 = al_wrap((Ind + 2)),
                            Pad_1 = ("\n" ++ xae_spaces(Nind_1)),
                            case (((Hd =:= 'let') orelse (Hd =:= 'par-let')) andalso (N_1 >= 3) andalso al_pairp(al_nth(1, Val))) of
                                true -> Kw_1 = al_str(Hd),
                                Bnds = al_nth(1, Val),
                                Bindind = al_wrap((Ind + case (Hd =:= 'let') of
    true -> 6;
    false -> 10
end)),
                                Bpad = ("\n" ++ xae_spaces(Bindind)),
                                FirstB = xae_format_pretty(al_car(Bnds), Bindind),
                                RestB = xae_fmt_pretty_items(al_cdr(Bnds), Bindind, Bpad, nil),
                                Body_1 = al_cdr(al_cdr(Val)),
                                ("(" ++ Kw_1 ++ " (" ++ FirstB ++ RestB ++ ")" ++ xae_fmt_pretty_items(Body_1, Nind_1, Pad_1, nil) ++ ")");
                                false -> case ((Hd =:= 'if') andalso ((N_1 =:= 3) orelse (N_1 =:= 4))) of
                                    true -> Tst = xae_format_pretty(al_nth(1, Val), al_wrap((Ind + 4))),
                                    Thn = xae_format_pretty(al_nth(2, Val), Nind_1),
                                    case (N_1 =:= 4) of
                                        true -> ("(if " ++ Tst ++ Pad_1 ++ Thn ++ Pad_1 ++ xae_format_pretty(al_nth(3, Val), Nind_1) ++ ")");
                                        false -> ("(if " ++ Tst ++ Pad_1 ++ Thn ++ ")")
                                    end;
                                    false -> case ((Hd =:= progn) andalso (N_1 >= 2)) of
                                        true -> ("(progn" ++ xae_fmt_pretty_items(al_cdr(Val), Nind_1, Pad_1, nil) ++ ")");
                                        false -> Flat_1
                                    end
                                end
                            end
                    end
            end
    end.

%% Formats top-level forms separated by blank lines with a single trailing newline.
% -spec xae_format_program_loop(list(any()), xae_str_list()) -> string().
xae_format_program_loop(Forms, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> bytes_concat(lists:reverse(al_cons("\n", Acc)));
        false ->
            S = xae_format_pretty(al_car(Forms), 0),
            Nxt = al_cdr(Forms),
            case (Nxt =:= nil orelse Nxt =:= []) of
                true -> xae_format_program_loop(Nxt, al_cons(S, Acc));
                false -> xae_format_program_loop(Nxt, ["\n\n" | al_cons(S, Acc)])
            end
    end.

%% Pretty-prints a proper list of forms as a complete Alien source file; any other value raises "Expected pair" like
%% compiled code.
% -spec xae_format_program(any()) -> string().
xae_format_program(Forms) ->
    case (xae_proper_list_len_loop(Forms, 0) < 0) of
        true -> xae_raise("Expected pair");
        false -> case (Forms =:= nil orelse Forms =:= []) of
            true -> "";
            false -> xae_format_program_loop(Forms, nil)
        end
    end.

%% Finds the terminating newline of a comment without allocating a substring.
% local
% -spec xae_skip_comment(string(), integer(), integer()) -> integer().
xae_skip_comment(S, Idx, N) ->
    End = bytes_find_byte(S, Idx, 10),
    case (End < 0) of
        true -> N;
        false -> End
    end.

%% Translates backslash escape characters inside string and |symbol| literals.
% -spec xae_unesc_char(integer(), string()) -> string().
xae_unesc_char(Cc, Ch) ->
    case Cc of
        110 -> "\n";
        116 -> "\t";
        114 -> "\r";
        34 -> "\"";
        92 -> "\\";
        _ -> Ch
    end.

%% Scans a quoted string or |...| escaped symbol until its matching terminator, raising on EOF.
% -spec xae_scan_str(string(), integer(), integer(), integer(), xae_str_list(), integer()) -> {integer(), string()}.
xae_scan_str(S, Idx, N, SegStart, Acc, Term) ->
    case (Idx >= N) of
        true ->
            xae_raise(
                case (Term =:= 34) of
                    true -> "Unterminated string literal";
                    false -> "Unterminated |symbol|"
                end
            );
        false ->
            Cc = al_at(S, Idx),
            case (Cc =:= Term) of
                true -> Acc2 = case (Idx > SegStart) of
                    true -> al_cons(al_sub(S, SegStart, Idx), Acc);
                    false -> Acc
                end,
                al_cons(al_wrap((Idx + 1)), bytes_concat(lists:reverse(Acc2)));
                false -> case ((Cc =:= 92) andalso (al_wrap((Idx + 1)) < N)) of
                    true -> Acc2_1 = case (Idx > SegStart) of
                        true -> al_cons(al_sub(S, SegStart, Idx), Acc);
                        false -> Acc
                    end,
                    Ncc = al_at(S, al_wrap((Idx + 1))),
                    Rep = case ((Ncc =:= 110) orelse
                        (Ncc =:= 116) orelse
                        (Ncc =:= 114) orelse
                        (Ncc =:= 34) orelse
                        (Ncc =:= 92)) of
                        true -> xae_unesc_char(Ncc, "");
                        false -> string_ref(S, al_wrap((Idx + 1)))
                    end,
                    xae_scan_str(S, al_wrap((Idx + 2)), N, al_wrap((Idx + 2)), al_cons(Rep, Acc2_1), Term);
                    false -> xae_scan_str(S, al_wrap((Idx + 1)), N, SegStart, Acc, Term)
                end
            end
    end.

%% Token kinds: 1=LPAREN, 2=RPAREN, 3=QUOTE, 4=STR, 5=ATOM, 6=HASH_LPAREN, 7=QUASIQUOTE, 8=UNQUOTE, 9=UNQUOTE_SPLICING, 10=|SYMBOL|
%% Lexes complete input in reverse order so lexical errors still take precedence over structural errors.
% local
% -spec xae_tok_loop(string(), integer(), integer(), xae_tagged_list()) -> xae_tagged_list().
xae_tok_loop(S, Start, N, Acc) ->
    Idx = bytes_skip_ws(S, Start),
    case (Idx >= N) of
        true -> Acc;
        false ->
            Cc = al_at(S, Idx),
            Next = al_wrap((Idx + 1)),
            case Cc of
                59 -> xae_tok_loop(S, xae_skip_comment(S, Next, N), N, Acc);
                35 -> case ((Next < N) andalso (al_at(S, Next) =:= 40)) of
                    true -> xae_tok_loop(S, al_wrap((Next + 1)), N, al_cons([6], Acc));
                    false -> xae_tok_atom(S, Idx, Next, N, Acc)
                end;
                40 -> xae_tok_loop(S, Next, N, al_cons([1], Acc));
                41 -> xae_tok_loop(S, Next, N, al_cons([2], Acc));
                39 -> xae_tok_loop(S, Next, N, al_cons([3], Acc));
                96 -> xae_tok_loop(S, Next, N, al_cons([7], Acc));
                44 -> case ((Next < N) andalso (al_at(S, Next) =:= 64)) of
                    true -> xae_tok_loop(S, al_wrap((Next + 1)), N, al_cons([9], Acc));
                    false -> xae_tok_loop(S, Next, N, al_cons([8], Acc))
                end;
                34 -> Res = xae_scan_str(S, Next, N, Next, nil, 34),
                xae_tok_loop(S, al_car(Res), N, al_cons(al_cons(4, al_cdr(Res)), Acc));
                124 -> Res_1 = xae_scan_str(S, Next, N, Next, nil, 124),
                xae_tok_loop(S, al_car(Res_1), N, al_cons(al_cons(10, al_cdr(Res_1)), Acc));
                _ -> xae_tok_atom(S, Idx, Next, N, Acc)
            end
    end.

%% Scans the remaining bytes of a bare atom with the runtime reader's delimiter set.
% local
% -spec xae_tok_atom(string(), integer(), integer(), integer(), xae_tagged_list()) -> xae_tagged_list().
xae_tok_atom(S, Idx, Next, N, Acc) ->
    End = bytes_scan_atom(S, Next),
    xae_tok_loop(S, End, N, al_cons(al_cons(5, al_sub(S, Idx, End)), Acc)).

%% Checks whether every byte in a string slice is an ASCII decimal digit.
% -spec xae_all_digits(string(), integer(), integer()) -> boolean().
xae_all_digits(S, Idx, N) ->
    case (Idx >= N) of
        true -> true;
        false ->
            Cc = al_at(S, Idx),
            case ((Cc < 48) orelse (Cc > 57)) of
                true -> nil;
                false -> xae_all_digits(S, al_wrap((Idx + 1)), N)
            end
    end.

%% Recognizes optional-minus decimal integer literals for exact Fixnum/BigInt parsing.
% -spec xae_is_int_str(string()) -> boolean().
xae_is_int_str(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) andalso (N > 1)) of
                true -> xae_all_digits(S, 1, N);
                false -> xae_all_digits(S, 0, N)
            end
    end.

%% f64 literal token: [+-]? D+ ( "." D+ )? ( [eE] [+-]? D+ )? with a fraction or an exponent (1.5 -0.5 1e5 1.0e+22);
%% "1." ".5" "1e" "e5" "1.2.3" "0x1f" "a.b" stay symbols. Same grammar as the runtime reader / xa-std-fl-lit-p.
%% Advances past a run of ASCII decimal digits while matching the f64 literal grammar.
% -spec xae_fl_digits(string(), integer(), integer()) -> integer().
xae_fl_digits(S, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xae_fl_digits(S, (I + 1), N);
                false -> I
            end
    end.

%% Parses an optional [eE][+-]?D+ float exponent suffix, returning -1 if the exponent has no digits.
% -spec xae_fl_exp_end(string(), integer(), integer()) -> integer().
xae_fl_exp_end(S, I, N) ->
    case ((I < N) andalso ((al_at(S, I) =:= 101) orelse (al_at(S, I) =:= 69))) of
        true ->
            J = case (((I + 1) < N) andalso ((al_at(S, (I + 1)) =:= 45) orelse (al_at(S, (I + 1)) =:= 43))) of
                true -> (I + 2);
                false -> (I + 1)
            end,
            K = xae_fl_digits(S, J, N),
            case (K =:= J) of
                true -> -1;
                false -> K
            end;
        false -> I
    end.

%% Validates the runtime f64 literal grammar so invalid forms like 1. or .5 remain symbols.
% -spec xae_fl_lit_p(string()) -> boolean().
xae_fl_lit_p(S) ->
    N = al_len(S),
    C0 = case (N > 0) of
        true -> al_at(S, 0);
        false -> 0
    end,
    I1 = case ((C0 =:= 45) orelse (C0 =:= 43)) of
        true -> 1;
        false -> 0
    end,
    E1 = xae_fl_digits(S, I1, N),
    case (E1 =:= I1) of
        true -> nil;
        false ->
            Dot = ((E1 < N) andalso (al_at(S, E1) =:= 46)),
            E2 = case al_truthy(Dot) of
                true -> xae_fl_digits(S, (E1 + 1), N);
                false -> E1
            end,
            case (al_truthy(Dot) andalso (E2 =:= (E1 + 1))) of
                true -> nil;
                false ->
                    E3 = xae_fl_exp_end(S, E2, N),
                    case (E3 =:= N) of
                        true ->
                            case Dot of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (E3 > E2) end;
                        false -> nil
                    end
            end
    end.

%% Classifies numbers only when the first byte can start one, without lowercasing ordinary symbols.
% local
% -spec xae_parse_atom(string()) -> any().
xae_parse_atom(S) ->
    N = al_len(S),
    Cc = case (N > 0) of
        true -> al_at(S, 0);
        false -> 0
    end,
    case ((N =:= 1) andalso ((Cc =:= 116) orelse (Cc =:= 84))) of
        true -> true;
        false -> case ((N =:= 3) andalso ((Cc =:= 110) orelse (Cc =:= 78)) andalso (string:lowercase(S) =:= "nil")) of
            true -> nil;
            false -> case ((Cc =:= 45) orelse (Cc =:= 43) orelse ((Cc >= 48) andalso (Cc =< 57))) of
                true -> case al_truthy(xae_is_int_str(S)) of
                    true -> al_int(S);
                    false -> case al_truthy(xae_fl_lit_p(S)) of
                        true -> al_f64(S);
                        false -> al_sym(S)
                    end
                end;
                false -> case ((N =:= 1) andalso (Cc =:= 46)) of
                    true -> xae_dot_marker();
                    false -> al_sym(S)
                end
            end
        end
    end.

%% Applies stacked prefix reader macros (', `, ,, ,@) around a parsed datum from innermost outward.
% -spec xae_wrap_quotes(any(), list(integer())) -> any().
xae_wrap_quotes(Val, Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> Val;
        false ->
            Q = al_car(Qs),
            case (Q =:= 7) of
                true -> xae_wrap_quotes([quasiquote, Val], al_cdr(Qs));
                false -> case (Q =:= 8) of
                    true -> xae_wrap_quotes([unquote, Val], al_cdr(Qs));
                    false -> case (Q =:= 9) of
                        true -> xae_wrap_quotes(['unquote-splicing', Val], al_cdr(Qs));
                        false -> xae_wrap_quotes([quote, Val], al_cdr(Qs))
                    end
                end
            end
    end.

%% A bare unescaped "." token is the dotted-pair marker (an f64 NaN: no token can produce one); the quoted tokens |.| and
%% (quote .) are ordinary symbols. A marker that is not the penultimate item of a list turns back into the symbol '.
% -spec xae_dot_marker() -> float().
xae_dot_marker() ->
    (0.0 / 0.0).

%% Detects the NaN dotted-pair sentinel produced exclusively by an unescaped bare "." token.
% -spec xae_dot_p(any()) -> boolean().
xae_dot_p(X) ->
    (is_float(X) andalso (not (X == X))).

%% Converts a non-structural dotted-pair sentinel back into the ordinary symbol '.
xae_undot(X) ->
    case al_truthy(xae_dot_p(X)) of
        true -> '.';
        false -> X
    end.

%% Reverses accumulated frame elements while restoring any non-structural dot sentinels to symbols.
% -spec xae_fix_dots(list(any()), list(any())) -> list(any()).
xae_fix_dots(Ritems, Acc) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Acc;
        false -> xae_fix_dots(al_cdr(Ritems), al_cons(xae_undot(al_car(Ritems)), Acc))
    end.

%% Reverses elements before a penultimate dot onto the dotted tail cdr.
% -spec xae_build_dotted_rev(list(any()), any()) -> any().
xae_build_dotted_rev(Ritems, Acc) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> Acc;
        false -> xae_build_dotted_rev(al_cdr(Ritems), al_cons(xae_undot(al_car(Ritems)), Acc))
    end.

%% Checks whether a reversed frame ends with the valid dotted-pair pattern (a ... . b).
% -spec xae_has_dot_penult(list(any())) -> boolean().
xae_has_dot_penult(Ritems) ->
    case (is_list(Ritems) andalso Ritems =/= []) of
        true ->
            case al_pairp(al_cdr(Ritems)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Ritems))) of
                        true ->
                            xae_dot_p(al_car(al_cdr(Ritems)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Finalizes a closed list or #(...) vector frame, rejecting dotted pairs inside vector literals.
% -spec xae_close_frame(integer(), list(any())) -> any().
xae_close_frame(Fkind, Ritems) ->
    case (Fkind =:= 2) of
        true -> case al_truthy(xae_has_dot_penult(Ritems)) of
            true -> xae_raise("Dotted pair syntax not allowed inside vector literal");
            false -> al_apply(vec, xae_fix_dots(Ritems, nil))
        end;
        false -> case al_truthy(xae_has_dot_penult(Ritems)) of
            true -> xae_build_dotted_rev(al_cdr(al_cdr(Ritems)), xae_undot(al_car(Ritems)));
            false -> xae_fix_dots(Ritems, nil)
        end
    end.

%% Wraps a completed datum in any pending prefix quotes and appends it to the active parser frame.
% local
% -spec xae_parse_attach(any(), list(list(any())), list(integer()), list(list(integer())), xae_tagged_list()) -> list(any()).
xae_parse_attach(Val, Stk, Kstk, Qstk, Toks) ->
    Qs = al_car(Qstk),
    case (Qs =:= nil orelse Qs =:= []) of
        true -> xae_parse_loop(Toks, al_cons(al_cons(Val, al_car(Stk)), al_cdr(Stk)), Kstk, Qstk);
        false ->
            W = xae_wrap_quotes(xae_undot(Val), Qs),
            xae_parse_loop(
                Toks,
                al_cons(al_cons(W, al_car(Stk)), al_cdr(Stk)),
                Kstk,
                al_cons(nil, al_cdr(Qstk))
            )
    end.

%% kstk kinds: 0=TOP, 1=LIST, 2=VEC
%% Iterative shift-reduce S-expression parser enforcing balanced frames, quotes, and dotted-pair rules.
% local
% -spec xae_parse_loop(xae_tagged_list(), list(list(any())), list(integer()), list(list(integer()))) -> list(any()).
xae_parse_loop(Toks, Stk, Kstk, Qstk) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true ->
            case (al_pairp(al_cdr(Stk)) orelse (not al_null(al_car(Qstk)))) of
                true -> xae_raise("Unclosed '(' or '#(' or dangling quote");
                false -> xae_fix_dots(al_car(Stk), nil)
            end;
        false ->
            Tok = al_car(Toks),
            Rem = al_cdr(Toks),
            Kind = al_car(Tok),
            Val = al_cdr(Tok),
            case Kind of
                3 -> xae_parse_loop(Rem, Stk, Kstk, al_cons(al_cons(3, al_car(Qstk)), al_cdr(Qstk)));
                7 -> xae_parse_loop(Rem, Stk, Kstk, al_cons(al_cons(7, al_car(Qstk)), al_cdr(Qstk)));
                8 -> xae_parse_loop(Rem, Stk, Kstk, al_cons(al_cons(8, al_car(Qstk)), al_cdr(Qstk)));
                9 -> xae_parse_loop(Rem, Stk, Kstk, al_cons(al_cons(9, al_car(Qstk)), al_cdr(Qstk)));
                1 -> xae_parse_loop(Rem, al_cons(nil, Stk), al_cons(1, Kstk), al_cons(nil, Qstk));
                6 -> xae_parse_loop(Rem, al_cons(nil, Stk), al_cons(2, Kstk), al_cons(nil, Qstk));
                2 -> case al_null(al_cdr(Stk)) of
                    true -> xae_raise("Unexpected ')'");
                    false -> case (not al_null(al_car(Qstk))) of
                        true -> xae_raise("Dangling quote before ')'");
                        false -> Closed = xae_close_frame(al_car(Kstk), al_car(Stk)),
                        xae_parse_attach(Closed, al_cdr(Stk), al_cdr(Kstk), al_cdr(Qstk), Rem)
                    end
                end;
                4 -> xae_parse_attach(Val, Stk, Kstk, Qstk, Rem);
                10 -> xae_parse_attach(al_sym(Val), Stk, Kstk, Qstk, Rem);
                _ -> xae_parse_attach(xae_parse_atom(Val), Stk, Kstk, Qstk, Rem)
            end
    end.

%% Interns string and BigInt literals for eq parity while restoring the reversed tokens to source order.
% local
% -spec xae_intern_toks(xae_tagged_list(), map(), xae_tagged_list()) -> xae_tagged_list().
xae_intern_toks(Toks, M, Acc) ->
    case (Toks =:= nil orelse Toks =:= []) of
        true -> Acc;
        false ->
            Tok = al_car(Toks),
            Kind = al_car(Tok),
            Val = al_cdr(Tok),
            case (Kind =:= 4) of
                true -> Hit = maps:get(Val, M, nil),
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xae_intern_toks(al_cdr(Toks), al_put(M, Val, Val), al_cons(Tok, Acc));
                    false -> xae_intern_toks(al_cdr(Toks), M, al_cons(al_cons(4, Hit), Acc))
                end;
                false -> case ((Kind =:= 5) andalso (al_len(Val) >= 19) andalso al_truthy(xae_is_int_str(Val))) of
                    true -> Key = [big, Val],
                    Hit_1 = maps:get(Key, M, nil),
                    N = case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                        true -> al_int(Val);
                        false -> Hit_1
                    end,
                    xae_intern_toks(
                        al_cdr(Toks),
                        case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                            true -> al_put(M, Key, N);
                            false -> M
                        end,
                        al_cons(al_cons(4, N), Acc)
                    );
                    false -> xae_intern_toks(al_cdr(Toks), M, al_cons(Tok, Acc))
                end
            end
    end.

%% Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
% -spec xae_skip_shebang(string(), integer()) -> integer().
xae_skip_shebang(S, N) ->
    case ((N >= 2) andalso (al_at(S, 0) =:= 35) andalso (al_at(S, 1) =:= 33)) of
        true ->
            Nl = xae_skip_comment(S, 2, N),
            case (Nl < N) of
                true -> al_wrap((Nl + 1));
                false -> N
            end;
        false -> 0
    end.

%% Pushes vector elements onto a worklist stack for the O(1)-stack interning scan.
% local
% -spec xae_intern_push_vec_raw(list(), integer(), any()) -> any().
xae_intern_push_vec_raw(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_intern_push_vec_raw(V, al_wrap((I - 1)), al_cons(al_at(V, I), Stk))
    end.

%% O(1)-stack fast-path check: true iff `stk` contains any string or BigInt literal that may need eq-interning.
% local
% -spec xae_intern_need_p(any()) -> boolean().
xae_intern_need_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case is_list(X) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xae_intern_need_p([al_car(X) | al_cons(al_cdr(X), Rest)]);
                    false -> case (is_number(X) andalso (not al_truthy(xae_fix61p(X)))) of
                        true -> true;
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> xae_intern_need_p(xae_intern_push_vec_raw(X, al_wrap((al_len(X) - 1)), Rest));
                            false -> xae_intern_need_p(Rest)
                        end
                    end
                end
            end
    end.

%% Counts cons cells along the spine of a possibly improper list (O(1) stack).
% local
% -spec xae_intern_list_len(any(), integer()) -> integer().
xae_intern_list_len(X, N) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_intern_list_len(al_cdr(X), al_wrap((N + 1)));
        false -> N
    end.

%% Returns the terminating tail (nil or dotted atom) of a pair chain (O(1) stack).
% local
xae_intern_list_tail(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_intern_list_tail(al_cdr(X));
        false -> X
    end.

%% Collects the spine elements of a possibly improper list in reverse order (O(1) stack).
% local
xae_intern_rev_spine(X, Acc) ->
    case (is_list(X) andalso X =/= []) of
        true -> xae_intern_rev_spine(al_cdr(X), al_cons(al_car(X), Acc));
        false -> Acc
    end.

%% Pushes reversed list items as `(0 . item)` visit frames onto `stk` so they run in source order.
% local
xae_intern_push_rev(Rxs, Stk) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Stk;
        false -> xae_intern_push_rev(al_cdr(Rxs), al_cons(al_cons(0, al_car(Rxs)), Stk))
    end.

%% Pushes vector elements `0..i` as `(0 . item)` visit frames onto `stk` so they run in source order.
% local
% -spec xae_intern_push_vec(list(), integer(), any()) -> any().
xae_intern_push_vec(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_intern_push_vec(V, al_wrap((I - 1)), al_cons(al_cons(0, al_at(V, I)), Stk))
    end.

%% Pops `n` interned values from `vals` onto `acc` (nil or dotted tail), returning `(built . rest-vals)`.
% local
% -spec xae_intern_pop_n(integer(), any(), any()) -> any().
xae_intern_pop_n(N, Vals, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vals);
        false -> xae_intern_pop_n(al_wrap((N - 1)), al_cdr(Vals), al_cons(al_car(Vals), Acc))
    end.

%% True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (O(1) stack copy-on-write).
% local
% -spec xae_intern_same_p(any(), any()) -> boolean().
xae_intern_same_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case ((is_list(A) andalso A =/= []) andalso
            (is_list(B) andalso B =/= []) andalso
            (al_car(A) =:= al_car(B))) of
            true -> xae_intern_same_p(al_cdr(A), al_cdr(B));
            false -> nil
        end
    end.

%% True when rebuilt element list `xs` matches vector `v` from index `i` elementwise by `eq` (O(1) stack).
% local
% -spec xae_intern_vec_same_p(any(), list(), integer()) -> boolean().
xae_intern_vec_same_p(Xs, V, I) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            case (al_car(Xs) =:= al_at(V, I)) of
                true ->
                    xae_intern_vec_same_p(al_cdr(Xs), V, al_wrap((I + 1)));
                false -> nil
            end
    end.

%% O(1)-stack iterative worklist interning strings and BigInts in source order with copy-on-write sharing.
% local
% -spec xae_intern_loop(any(), any(), map()) -> any().
xae_intern_loop(Stk, Vals, M) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, al_car(Vals), M};
        false ->
            Fr = al_car(Stk),
            Kind = al_car(Fr),
            X = al_cdr(Fr),
            Rest = al_cdr(Stk),
            case (Kind =:= 0) of
                true -> case (is_list(X) orelse (is_number(X) andalso (not al_truthy(xae_fix61p(X))))) of
                    true -> Hit = al_map_get_or(M, X, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_intern_loop(Rest, al_cons(X, Vals), al_put(M, X, X));
                        false -> xae_intern_loop(Rest, al_cons(Hit, Vals), M)
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> N = xae_intern_list_len(X, 0),
                        Tl = xae_intern_list_tail(X),
                        Rxs = xae_intern_rev_spine(X, nil),
                        St1 = case (Tl =:= nil orelse Tl =:= []) of
                            true -> al_cons([1 | al_cons(N, X)], Rest);
                            false -> [al_cons(0, Tl) | al_cons([2 | al_cons(N, X)], Rest)]
                        end,
                        xae_intern_loop(xae_intern_push_rev(Rxs, St1), Vals, M);
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> N_1 = al_len(X),
                            xae_intern_loop(
                                xae_intern_push_vec(X, al_wrap((N_1 - 1)), al_cons([3 | al_cons(N_1, X)], Rest)),
                                Vals,
                                M
                            );
                            false -> xae_intern_loop(Rest, al_cons(X, Vals), M)
                        end
                    end
                end;
                false -> case (Kind =:= 1) of
                    true -> Pr = xae_intern_pop_n(al_car(X), Vals, nil),
                    xae_intern_loop(
                        Rest,
                        al_cons(case al_truthy(xae_intern_same_p(al_car(Pr), al_cdr(X))) of
                            true -> al_cdr(X);
                            false -> al_car(Pr)
                        end, al_cdr(Pr)),
                        M
                    );
                    false -> case (Kind =:= 2) of
                        true -> Pr_1 = xae_intern_pop_n(al_car(X), al_cdr(Vals), al_car(Vals)),
                        xae_intern_loop(
                            Rest,
                            al_cons(case al_truthy(xae_intern_same_p(al_car(Pr_1), al_cdr(X))) of
                                true -> al_cdr(X);
                                false -> al_car(Pr_1)
                            end, al_cdr(Pr_1)),
                            M
                        );
                        false -> Pr_2 = xae_intern_pop_n(al_car(X), Vals, nil),
                        xae_intern_loop(
                            Rest,
                            al_cons(case al_truthy(xae_intern_vec_same_p(al_car(Pr_2), al_cdr(X), 0)) of
                                true -> al_cdr(X);
                                false -> al_apply(vec, al_car(Pr_2))
                            end, al_cdr(Pr_2)),
                            M
                        )
                    end
                end
            end
    end.

%% Interns string and BigInt literals across a parsed AST in source order for eq parity in O(1) call stack.
% local
% -spec xae_intern_ast(any(), map()) -> any().
xae_intern_ast(X, M) ->
    case al_truthy(xae_intern_need_p([X])) of
        true -> xae_intern_loop([al_cons(0, X)], nil, M);
        false -> {values, X, M}
    end.

%% Parses Alien source via the native builtin `try-parse-lisp` and interns string/BigInt literals for eq parity.
% -spec xae_parse_lisp(string()) -> list(any()).
xae_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (not (al_at(R, 0) =:= ok)) of
        true -> xae_raise(al_at(R, 1));
        false ->
            Forms = al_at(R, 1),
            case ((al_len(Src) < 19) andalso (bytes_find_byte(Src, 0, 34) < 0)) of
                true -> Forms;
                false ->
                    {values, Res, _M} = xae_intern_ast(Forms, #{}),
                    Res
            end
    end.

%% Looks up key k by pointer identity (eq) in an association list, returning the matching pair or nil.
% -spec xae_assq(any(), list(any())) -> any().
xae_assq(K, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (K =:= al_car(al_car(Xs))) of
            true -> al_car(Xs);
            false -> xae_assq(K, al_cdr(Xs))
        end
    end.

%% Mixes one word into a running FNV-style hash, masked back into non-negative fixnum range.
% local
% -spec xae_hmix(integer(), integer()) -> integer().
xae_hmix(H, X) ->
    (al_wrap(((H bor X) * 1099511628211)) band 1152921504606846975).

%% Cheap O(1) shape code (type tag plus length or low payload bits) feeding the eq-identity table hash.
%% Alien exposes no pointer-address builtin, so bucketing uses this allocation-free shallow fingerprint.
% local
% -spec xae_shape_code(any()) -> integer().
xae_shape_code(X) ->
    case (X =:= nil orelse X =:= []) of
        true -> 1;
        false -> case is_float(X) of
            true -> 2;
            false -> case is_number(X) of
                true -> case al_truthy(xae_fix61p(X)) of
                    true -> (3 bor al_wrap(((X band 1048575) bsl 4)));
                    false -> 3
                end;
                false -> case is_list(X) of
                    true -> (4 bor al_wrap(((al_len(X) band 1048575) bsl 4)));
                    false -> case is_atom(X) of
                        true -> 5;
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> 6;
                            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                                true -> (7 bor al_wrap(((al_len(X) band 1048575) bsl 4)));
                                false -> case is_map(X) of
                                    true -> (8 bor al_wrap(((al_len(X) band 1048575) bsl 4)));
                                    false -> 9
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Hashes a node from its own shape plus one nested level of child shapes, in constant time, so that
%% structurally distinct DAG nodes land in distinct buckets however many nodes were visited before them.
% local
% -spec xae_node_hash(any()) -> integer().
xae_node_hash(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> A = al_car(X),
        D = al_cdr(X),
        xae_hmix(
            xae_hmix(xae_hmix(6, xae_shape_code(A)), xae_shape_code(D)),
            xae_hmix(
                case (is_list(A) andalso A =/= []) of
                    true -> xae_shape_code(al_car(A));
                    false -> 0
                end,
                case (is_list(D) andalso D =/= []) of
                    true -> xae_shape_code(al_car(D));
                    false -> 0
                end
            )
        );
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> N = al_len(X),
            xae_hmix(
                xae_hmix(7, N),
                xae_hmix(
                    case (N > 0) of
                        true -> xae_shape_code(al_at(X, 0));
                        false -> 0
                    end,
                    case (N > 1) of
                        true -> xae_shape_code(al_at(X, 1));
                        false -> 0
                    end
                )
            );
            false -> case is_map(X) of
                true -> xae_hmix(8, al_len(X));
                false -> xae_hmix(9, xae_shape_code(X))
            end
        end
    end.

%% Fresh eq-identity table: a host map from O(1) node hashes to (count . entries) buckets. Replaces the old
%% flat 1024-entry seen/memo lists whose hard cap made DAGs behind >1024 earlier nodes blow up exponentially.
% -spec xae_eqt_new() -> map().
xae_eqt_new() ->
    #{}.

%% Tests pointer-identity membership of node x in an eq-identity set table in O(1) bucket probes.
% -spec xae_eqt_has(map(), any()) -> boolean().
xae_eqt_has(Tab, X) ->
    B = al_map_get_or(Tab, xae_node_hash(X), nil),
    case (not (B =:= nil orelse B =:= [])) of true -> xae_memq(X, al_cdr(B)); false -> nil end.

%% Adds node x to an eq-identity set table, never dropping an existing entry and capping one bucket at 64
%% so a long run of shape-identical (and therefore unshared) list cells cannot make probes quadratic.
% -spec xae_eqt_add(map(), any()) -> map().
xae_eqt_add(Tab, X) ->
    H = xae_node_hash(X),
    B = al_map_get_or(Tab, H, nil),
    case (B =:= nil orelse B =:= []) of
        true -> al_put(Tab, H, [1 | [X]]);
        false -> case (al_car(B) >= 64) of
            true -> Tab;
            false -> al_put(Tab, H, [al_wrap((al_car(B) + 1)) | al_cons(X, al_cdr(B))])
        end
    end.

%% Looks up the memoized (node . value) entry for x by pointer identity in an eq-identity memo table, or nil.
% -spec xae_eqt_get(map(), any()) -> any().
xae_eqt_get(Tab, X) ->
    B = al_map_get_or(Tab, xae_node_hash(X), nil),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false -> xae_assq(X, al_cdr(B))
    end.

%% Records a (node . value) memo entry, never dropping an existing entry and capping one bucket at 64.
% -spec xae_eqt_put(map(), any(), any()) -> map().
xae_eqt_put(Tab, X, V) ->
    H = xae_node_hash(X),
    B = al_map_get_or(Tab, H, nil),
    case (B =:= nil orelse B =:= []) of
        true -> al_put(Tab, H, [1 | [al_cons(X, V)]]);
        false -> case (al_car(B) >= 64) of
            true -> Tab;
            false -> al_put(Tab, H, [al_wrap((al_car(B) + 1)) | al_cons(al_cons(X, V), al_cdr(B))])
        end
    end.

%% Pushes vector elements onto an iterative work stack.
% -spec xae_push_vec_work(list(A), integer(), list(A)) -> list(A).
xae_push_vec_work(V, Idx, Stk) ->
    case (Idx < 0) of
        true -> Stk;
        false -> xae_push_vec_work(V, al_wrap((Idx - 1)), al_cons(al_at(V, Idx), Stk))
    end.

%% Pushes map keys and values onto an iterative work stack.
% -spec xae_push_map_work(#{K => V}, list(K), list(any())) -> list(any()).
xae_push_map_work(M, Ks, Stk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stk;
        false ->
            K0 = al_car(Ks),
            xae_push_map_work(M, al_cdr(Ks), [K0 | al_cons(maps:get(K0, M, nil), Stk)])
    end.

%% Pushes keys and values from a (key . val) entry list onto an iterative work stack.
% -spec xae_push_entries_work(list(any()), list(any())) -> list(any()).
xae_push_entries_work(Entries, Stk) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> Stk;
        false ->
            E = al_car(Entries),
            xae_push_entries_work(al_cdr(Entries), [al_car(E) | al_cons(al_cdr(E), Stk)])
    end.

%% Iteratively verifies that a value graph contains only pure immutable data (DAG-safe via an eq-identity table).
% -spec xae_pure_loop(list(any()), map()) -> boolean().
xae_pure_loop(Stk, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((Item =:= nil orelse Item =:= []) orelse
                is_number(Item) orelse
                is_list(Item) orelse
                is_atom(Item) orelse
                is_pid(Item) orelse
                is_float(Item) orelse
                al_truthy(slicep(Item)) orelse
                (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                (is_tuple(Item) andalso element(1, Item) =:= al_vec)) of
                true -> xae_pure_loop(Rem, Seen);
                false -> case al_truthy(xae_futurep(Item)) of
                    true -> nil;
                    false -> case ((is_list(Item) andalso Item =/= []) orelse
                        (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                        is_map(Item)) of
                        true -> case al_truthy(xae_eqt_has(Seen, Item)) of
                            true -> xae_pure_loop(Rem, Seen);
                            false ->
                                Ns = xae_eqt_add(Seen, Item),
                                case (is_list(Item) andalso Item =/= []) of
                                    true -> xae_pure_loop([al_car(Item) | al_cons(al_cdr(Item), Rem)], Ns);
                                    false -> case al_truthy(xae_raw_struct_p(Item)) of
                                        true -> xae_pure_loop(al_cons(xae_raw_struct_inner(Item), Rem), Ns);
                                        false -> case al_truthy(xae_nan_map_p(Item)) of
                                            true -> Base = xae_nan_map_base(Item),
                                            S1 = xae_push_entries_work(xae_nan_map_entries(Item), Rem),
                                            S2 = xae_push_map_work(Base, maps:keys(Base), S1),
                                            xae_pure_loop(S2, Ns);
                                            false -> case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                                true -> xae_pure_loop(xae_push_vec_work(Item, al_wrap((al_len(Item) - 1)), Rem), Ns);
                                                false -> xae_pure_loop(xae_push_map_work(Item, maps:keys(Item), Rem), Ns)
                                            end
                                        end
                                    end
                                end
                        end;
                        false -> nil
                    end
                end
            end
    end.

%% Returns true iff a value and all nested containers are pure immutable values safe to send across actors.
% -spec xae_is_pure_p(any()) -> boolean().
xae_is_pure_p(Val) ->
    xae_pure_loop([Val], xae_eqt_new()).

%% Enforces pure immutability for actor message sends and spawn args, raising a descriptive error on failure.
% -spec xae_check_pure(any(), string()) -> any().
xae_check_pure(Val, Who) ->
    case al_truthy(xae_is_pure_p(Val)) of
        true -> Val;
        false -> xae_raise((Who ++ ": value is not pure immutable: " ++ xae_format_sexp(Val)))
    end.

%% Iteratively tests whether a value graph contains any raw-struct or nan-map wrapper (DAG-safe via an eq-identity table).
% -spec xae_wire_needs_pack_loop(list(any()), map()) -> boolean().
xae_wire_needs_pack_loop(Stk, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Item = al_car(Stk),
            Rem = al_cdr(Stk),
            case (al_truthy(xae_raw_struct_p(Item)) orelse al_truthy(xae_nan_map_p(Item))) of
                true -> true;
                false -> case ((is_list(Item) andalso Item =/= []) orelse
                    (is_tuple(Item) andalso element(1, Item) =:= al_vec) orelse
                    is_map(Item)) of
                    true -> case al_truthy(xae_eqt_has(Seen, Item)) of
                        true -> xae_wire_needs_pack_loop(Rem, Seen);
                        false ->
                            Ns = xae_eqt_add(Seen, Item),
                            case (is_tuple(Item) andalso element(1, Item) =:= al_vec) of
                                true -> xae_wire_needs_pack_loop(xae_push_vec_work(Item, al_wrap((al_len(Item) - 1)), Rem), Ns);
                                false -> case (is_list(Item) andalso Item =/= []) of
                                    true -> xae_wire_needs_pack_loop([al_car(Item) | al_cons(al_cdr(Item), Rem)], Ns);
                                    false -> xae_wire_needs_pack_loop(xae_push_map_work(Item, maps:keys(Item), Rem), Ns)
                                end
                            end
                    end;
                    false -> xae_wire_needs_pack_loop(Rem, Seen)
                end
            end
    end.

%% Checks whether an actor payload needs DAG wire packing (raw-structs, nan-maps, or top-level wire marker collision).
% -spec xae_wire_needs_pack_p(any()) -> boolean().
xae_wire_needs_pack_p(Val) ->
    case ((is_tuple(Val) andalso element(1, Val) =:= al_vec) andalso
        (al_len(Val) =:= 3) andalso
        (al_at(Val, 0) =:= '__xae_wire_dag')) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xae_wire_needs_pack_loop([Val], xae_eqt_new())
    end.

%% Pops n slots off the post-order output stack, returning them in original child order plus the rest of the stack.
% -spec xae_wp_take(integer(), list(any()), list(any())) -> any().
xae_wp_take(N, Out, Acc) ->
    case (N =< 0) of
        true -> {values, Acc, Out};
        false -> xae_wp_take(al_wrap((N - 1)), al_cdr(Out), al_cons(al_car(Out), Acc))
    end.

%% Splits the first n slots off a child-order slot list, returning both halves in order.
% -spec xae_wp_split(integer(), list(any()), list(any())) -> any().
xae_wp_split(N, Xs, Acc) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> {values, lists:reverse(Acc), Xs};
        false -> xae_wp_split(al_wrap((N - 1)), al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Re-pairs a flat (k0 v0 k1 v1 ...) slot list into (k-slot . v-slot) wire entry pairs.
% -spec xae_wp_pair_slots(list(any()), list(any())) -> list(any()).
xae_wp_pair_slots(Sls, Acc) ->
    case ((Sls =:= nil orelse Sls =:= []) orelse al_null(al_cdr(Sls))) of
        true -> lists:reverse(Acc);
        false -> xae_wp_pair_slots(al_cdr(al_cdr(Sls)), al_cons(al_cons(al_car(Sls), al_car(al_cdr(Sls))), Acc))
    end.

%% Pushes visit frames for vector elements so element 0 is processed first.
% -spec xae_wp_push_vec(list(), integer(), list(any())) -> list(any()).
xae_wp_push_vec(V, I, Stk) ->
    case (I < 0) of
        true -> Stk;
        false -> xae_wp_push_vec(V, al_wrap((I - 1)), al_cons(al_cons(v, al_at(V, I)), Stk))
    end.

%% Pushes key-then-value visit frames for a host map, taking keys reversed so they are processed in key order.
% -spec xae_wp_push_map(map(), list(any()), list(any())) -> list(any()).
xae_wp_push_map(M, Rks, Stk) ->
    case (Rks =:= nil orelse Rks =:= []) of
        true -> Stk;
        false ->
            K = al_car(Rks),
            xae_wp_push_map(M, al_cdr(Rks), [al_cons(v, K) | al_cons(al_cons(v, maps:get(K, M, nil)), Stk)])
    end.

%% Pushes key-then-value visit frames for reversed nan-map (key . val) entries, preserving entry order.
% -spec xae_wp_push_entries(list(any()), list(any())) -> list(any()).
xae_wp_push_entries(Rents, Stk) ->
    case (Rents =:= nil orelse Rents =:= []) of
        true -> Stk;
        false ->
            E = al_car(Rents),
            xae_wp_push_entries(al_cdr(Rents), [al_cons(v, al_car(E)) | al_cons(al_cons(v, al_cdr(E)), Stk)])
    end.

%% Assembles one completed post-order pack frame's wire node from its children's slots on the output stack.
% -spec xae_wp_build(list(), list(any())) -> any().
xae_wp_build(F, Out) ->
    K = al_at(F, 0),
    case (K =:= ep) of
        true -> {values, Sls, Rest} = xae_wp_take(2, Out, nil),
        {values, al_vec([1, al_car(Sls), al_car(al_cdr(Sls))]), Rest};
        false -> case (K =:= ev) of
            true -> {values, Sls_1, Rest_1} = xae_wp_take(al_at(F, 2), Out, nil),
            {values, al_vec([2, Sls_1]), Rest_1};
            false -> case (K =:= em) of
                true -> {values, Sls_2, Rest_2} = xae_wp_take(al_wrap((al_at(F, 2) * 2)), Out, nil),
                {values, al_vec([3, xae_wp_pair_slots(Sls_2, nil)]), Rest_2};
                false -> {values, Sls_3, Rest_3} = xae_wp_take(al_wrap((al_wrap((al_at(F, 2) + al_at(F, 3))) * 2)), Out, nil),
                {values, Bsl, Nsl} = xae_wp_split(al_wrap((al_at(F, 2) * 2)), Sls_3, nil),
                {values, al_vec([4, xae_wp_pair_slots(Bsl, nil), xae_wp_pair_slots(Nsl, nil)]), Rest_3}
            end
        end
    end.

%% Drives DAG wire packing from an explicit heap work stack of (v . value) visit frames and #(tag value ...)
%% post-order emit frames, so 50k-element lists pack with O(1) host call stack instead of recursing on cdr.
% -spec xae_wire_pack_loop(list(any()), list(any()), map(), list(any()), integer()) -> any().
xae_wire_pack_loop(Stk, Out, Memo, Nodes, Nid) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> {values, al_car(Out), Memo, Nodes, Nid};
        false ->
            F = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(F) andalso F =/= []) of
                true ->
                    Val = al_cdr(F),
                    Contp = ((is_list(Val) andalso Val =/= []) orelse
                        (is_tuple(Val) andalso element(1, Val) =:= al_vec) orelse
                        is_map(Val)),
                    Hit = case al_truthy(Contp) of
                        true -> xae_eqt_get(Memo, Val);
                        false -> nil
                    end,
                    case (not al_truthy(Contp)) of
                        true -> xae_wire_pack_loop(Rem, al_cons(al_cons(0, Val), Out), Memo, Nodes, Nid);
                        false -> case (not (Hit =:= nil orelse Hit =:= [])) of
                            true -> xae_wire_pack_loop(Rem, al_cons(al_cons(1, al_cdr(Hit)), Out), Memo, Nodes, Nid);
                            false -> case al_truthy(xae_raw_struct_p(Val)) of
                                true -> xae_wire_pack_loop(
                                    Rem,
                                    al_cons(al_cons(1, Nid), Out),
                                    xae_eqt_put(Memo, Val, Nid),
                                    al_cons(al_vec([0, xae_raw_struct_rkind(Val), xae_raw_struct_inner(Val)]), Nodes),
                                    al_wrap((Nid + 1))
                                );
                                false -> case al_truthy(xae_nan_map_p(Val)) of
                                    true -> Base = xae_nan_map_base(Val),
                                    Bks = maps:keys(Base),
                                    Ents = xae_nan_map_entries(Val),
                                    S1 = xae_wp_push_entries(lists:reverse(Ents), al_cons(al_vec([en, Val, al_len(Bks), al_len(Ents)]), Rem)),
                                    S2 = xae_wp_push_map(Base, lists:reverse(Bks), S1),
                                    xae_wire_pack_loop(S2, Out, Memo, Nodes, Nid);
                                    false -> case (is_tuple(Val) andalso element(1, Val) =:= al_vec) of
                                        true -> xae_wire_pack_loop(
                                            xae_wp_push_vec(Val, al_wrap((al_len(Val) - 1)), al_cons(al_vec([ev, Val, al_len(Val)]), Rem)),
                                            Out,
                                            Memo,
                                            Nodes,
                                            Nid
                                        );
                                        false -> case (is_list(Val) andalso Val =/= []) of
                                            true -> xae_wire_pack_loop(
                                                [al_cons(v, al_car(Val)) | [al_cons(v, al_cdr(Val)) | al_cons(al_vec([ep, Val]), Rem)]],
                                                Out,
                                                Memo,
                                                Nodes,
                                                Nid
                                            );
                                            false -> Ks = maps:keys(Val),
                                            xae_wire_pack_loop(
                                                xae_wp_push_map(Val, lists:reverse(Ks), al_cons(al_vec([em, Val, al_len(Ks)]), Rem)),
                                                Out,
                                                Memo,
                                                Nodes,
                                                Nid
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end;
                false ->
                    {values, Nd, Rest} = xae_wp_build(F, Out),
                    xae_wire_pack_loop(
                        Rem,
                        al_cons(al_cons(1, Nid), Rest),
                        xae_eqt_put(Memo, al_at(F, 1), Nid),
                        al_cons(Nd, Nodes),
                        al_wrap((Nid + 1))
                    )
            end
    end.

%% Encodes a value into a post-order DAG node table, sharing eq-identical containers so deep DAGs stay O(N) on the wire.
% -spec xae_wire_pack_go(any(), map(), list(any()), integer()) -> any().
xae_wire_pack_go(Val, Memo, Nodes, Nid) ->
    xae_wire_pack_loop([al_cons(v, Val)], nil, Memo, Nodes, Nid).

%% Encodes raw-struct and nan-map payloads as a shared DAG table for actor transport with a zero-alloc fast path when absent.
xae_wire_pack(Val) ->
    case al_truthy(xae_wire_needs_pack_p(Val)) of
        true ->
            {values, RootSl, _M, Nodes, _Nid} = xae_wire_pack_go(Val, xae_eqt_new(), nil, 0),
            al_vec(['__xae_wire_dag', RootSl, al_apply(vec, lists:reverse(Nodes))]);
        false -> Val
    end.

%% Resolves a DAG wire slot (0 . literal) or (1 . node-id) against the unpacked node table.
% -spec xae_dag_resolve(any(), map()) -> any().
xae_dag_resolve(Sl, Tbl) ->
    case (al_car(Sl) =:= 0) of
        true -> al_cdr(Sl);
        false -> maps:get(al_cdr(Sl), Tbl, nil)
    end.

%% Resolves a list of DAG wire slots into a proper list of unpacked element values.
% -spec xae_dag_resolve_list(list(any()), map(), list(any())) -> list(any()).
xae_dag_resolve_list(Sls, Tbl, Acc) ->
    case (Sls =:= nil orelse Sls =:= []) of
        true -> lists:reverse(Acc);
        false -> xae_dag_resolve_list(al_cdr(Sls), Tbl, al_cons(xae_dag_resolve(al_car(Sls), Tbl), Acc))
    end.

%% Resolves a list of (k-slot . v-slot) pairs into a native host map.
% -spec xae_dag_resolve_map(list(any()), map(), map()) -> map().
xae_dag_resolve_map(Kvs, Tbl, Acc) ->
    case (Kvs =:= nil orelse Kvs =:= []) of
        true -> Acc;
        false ->
            Kv = al_car(Kvs),
            xae_dag_resolve_map(
                al_cdr(Kvs),
                Tbl,
                al_put(Acc, xae_dag_resolve(al_car(Kv), Tbl), xae_dag_resolve(al_cdr(Kv), Tbl))
            )
    end.

%% Resolves a list of (k-slot . v-slot) pairs into a (key . val) entry list for a nan-map.
% -spec xae_dag_resolve_entries(list(any()), map(), list(any())) -> list(any()).
xae_dag_resolve_entries(Kvs, Tbl, Acc) ->
    case (Kvs =:= nil orelse Kvs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Kv = al_car(Kvs),
            xae_dag_resolve_entries(
                al_cdr(Kvs),
                Tbl,
                al_cons(al_cons(xae_dag_resolve(al_car(Kv), Tbl), xae_dag_resolve(al_cdr(Kv), Tbl)), Acc)
            )
    end.

%% Iteratively reconstructs a shared DAG from its bottom-up wire node table in O(N) steps without recursion.
% -spec xae_wire_unpack_dag_loop(list(), integer(), integer(), map()) -> map().
xae_wire_unpack_dag_loop(Nodes, I, N, Tbl) ->
    case (I >= N) of
        true -> Tbl;
        false ->
            Nd = al_at(Nodes, I),
            Tag = al_at(Nd, 0),
            V = case (Tag =:= 0) of
                true -> xae_make_raw_struct(al_at(Nd, 1), al_at(Nd, 2));
                false -> case (Tag =:= 1) of
                    true -> al_cons(xae_dag_resolve(al_at(Nd, 1), Tbl), xae_dag_resolve(al_at(Nd, 2), Tbl));
                    false -> case (Tag =:= 2) of
                        true -> al_apply(vec, xae_dag_resolve_list(al_at(Nd, 1), Tbl, nil));
                        false -> case (Tag =:= 3) of
                            true -> xae_dag_resolve_map(al_at(Nd, 1), Tbl, #{});
                            false -> xae_make_nan_map(
                                xae_dag_resolve_map(al_at(Nd, 1), Tbl, #{}),
                                xae_dag_resolve_entries(al_at(Nd, 2), Tbl, nil)
                            )
                        end
                    end
                end
            end,
            xae_wire_unpack_dag_loop(Nodes, al_wrap((I + 1)), N, al_put(Tbl, I, V))
    end.

%% Decodes a wire-packed DAG payload back into live evaluator values with an O(1) root check when unpacked.
xae_wire_unpack(Val) ->
    case ((is_tuple(Val) andalso element(1, Val) =:= al_vec) andalso
        (al_len(Val) =:= 3) andalso
        (al_at(Val, 0) =:= '__xae_wire_dag') andalso
        al_vecp(al_at(Val, 2))) of
        true ->
            Nodes = al_at(Val, 2),
            Tbl = xae_wire_unpack_dag_loop(Nodes, 0, al_len(Nodes), #{}),
            xae_dag_resolve(al_at(Val, 1), Tbl);
        false -> Val
    end.

%% Extracts the numeric node id from a formatted #<pid node.local> value.
% -spec xae_pid_node_id(pid()) -> integer().
xae_pid_node_id(Pid) ->
    S = format_sexp(Pid),
    Dot = string_find(S, ".", 6),
    al_int(al_sub(S, 6, Dot)).

%% Extracts the numeric local actor id from a formatted #<pid node.local> value.
% -spec xae_pid_local_id(pid()) -> integer().
xae_pid_local_id(Pid) ->
    S = format_sexp(Pid),
    Dot = string_find(S, ".", 6),
    N = al_len(S),
    al_int(al_sub(S, al_wrap((Dot + 1)), al_wrap((N - 1)))).

%% Serializes an interpreted closure descriptor and its captured lexical snapshot into a pure vector for spawn.
% -spec xae_snap_clo(list(), xae_lenv()) -> list().
xae_snap_clo(Desc, Sub) ->
    Rt0 = al_vec_get_or(Desc, 10, nil),
    RtWire = case al_truthy(xae_lam_pt_p(Rt0)) of
        true -> al_cons('__xae_wire_lamrt', al_cdr(Rt0));
        false -> Rt0
    end,
    IsLam = (not ((al_vec_get_or(Desc, 11, 0) band 8) =:= 0)),
    al_vec([
        sc,
        al_at(Desc, 1),
        al_at(Desc, 2),
        Sub,
        al_at(Desc, 5),
        al_at(Desc, 6),
        al_at(Desc, 7),
        al_vec_get_or(Desc, 9, nil),
        RtWire,
        IsLam,
        al_vec_get_or(Desc, 12, -1),
        al_vec_get_or(Desc, 13, -1)
    ]).

%% Snapshots pure values, builtins, futures, and closures (up to bounded depth) from a lexical env for child actors.
% -spec xae_snap_lenv(xae_lenv(), integer(), xae_lenv()) -> xae_lenv().
xae_snap_lenv(Lenv, Depth, Acc) ->
    case (Lenv =:= nil orelse Lenv =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Lenv),
            Sym = al_car(Ent),
            V = al_cdr(Ent),
            case al_truthy(xae_futurep(V)) of
                true -> case (Depth > 0) of
                    true ->
                        Tdesc = (al_at(V(), 1))(),
                        Sub = xae_snap_lenv(al_at(Tdesc, 3), al_wrap((Depth - 1)), nil),
                        xae_snap_lenv(
                            al_cdr(Lenv),
                            Depth,
                            al_cons(al_cons(Sym, al_vec([sfut, xae_snap_clo(Tdesc, Sub)])), Acc)
                        );
                    false -> xae_snap_lenv(al_cdr(Lenv), Depth, Acc)
                end;
                false -> case al_truthy(xae_is_pure_p(V)) of
                    true -> xae_snap_lenv(al_cdr(Lenv), Depth, al_cons(al_cons(Sym, al_vec([sv, xae_wire_pack(V)])), Acc));
                    false -> case al_truthy(functionp(V)) of
                        true -> Desc = V(),
                        case (al_at(Desc, 0) =:= 'xae-builtin') of
                            true -> xae_snap_lenv(al_cdr(Lenv), Depth, al_cons(al_cons(Sym, al_vec([sb, al_at(Desc, 1)])), Acc));
                            false -> case (al_at(Desc, 0) =:= 'xae-raw-ctor') of
                                true -> xae_snap_lenv(
                                    al_cdr(Lenv),
                                    Depth,
                                    al_cons(al_cons(Sym, al_vec([
                                        sraw,
                                        al_at(Desc, 1),
                                        al_at(Desc, 2),
                                        al_at(Desc, 3),
                                        al_at(Desc, 4),
                                        al_at(Desc, 6),
                                        al_at(Desc, 7)
                                    ])), Acc)
                                );
                                false -> case (al_at(Desc, 0) =:= 'xae-trait-disp') of
                                    true -> xae_snap_lenv(
                                        al_cdr(Lenv),
                                        Depth,
                                        al_cons(al_cons(Sym, al_vec([stdisp, al_at(Desc, 1), al_at(Desc, 2), al_at(Desc, 3), al_at(Desc, 4)])), Acc)
                                    );
                                    false -> case ((al_at(Desc, 0) =:= 'xae-clo') andalso (Depth > 0)) of
                                        true -> Sub_1 = xae_snap_lenv(al_at(Desc, 3), al_wrap((Depth - 1)), nil),
                                        xae_snap_lenv(al_cdr(Lenv), Depth, al_cons(al_cons(Sym, xae_snap_clo(Desc, Sub_1)), Acc));
                                        false -> xae_snap_lenv(al_cdr(Lenv), Depth, Acc)
                                    end
                                end
                            end
                        end;
                        false -> xae_snap_lenv(al_cdr(Lenv), Depth, Acc)
                    end
                end
            end
    end.

%% Serializes a top-level builtin or closure value into a sendable snapshot vector for actor spawn.
% -spec xae_snap_fn(xae_callable()) -> list().
xae_snap_fn(Fn) ->
    Desc = Fn(),
    case (al_at(Desc, 0) =:= 'xae-builtin') of
        true -> al_vec([sb, al_at(Desc, 1)]);
        false -> case (al_at(Desc, 0) =:= 'xae-raw-ctor') of
            true -> al_vec([
                sraw,
                al_at(Desc, 1),
                al_at(Desc, 2),
                al_at(Desc, 3),
                al_at(Desc, 4),
                al_at(Desc, 6),
                al_at(Desc, 7)
            ]);
            false -> case (al_at(Desc, 0) =:= 'xae-trait-disp') of
                true -> al_vec([stdisp, al_at(Desc, 1), al_at(Desc, 2), al_at(Desc, 3), al_at(Desc, 4)]);
                false -> xae_snap_clo(Desc, xae_snap_lenv(al_at(Desc, 3), 4, nil))
            end
        end
    end.

%% Serializes non-default global bindings into pure snapshot entries transferable across OS-thread actors.
% -spec xae_snap_genv_loop(xae_sym_map(), xae_sym_list(), xae_sym_map()) -> xae_sym_map().
xae_snap_genv_loop(M, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Sym = al_car(Ks),
            V = maps:get(Sym, M, nil),
            case al_truthy(functionp(V)) of
                true -> Desc = V(),
                case (al_at(Desc, 0) =:= fun xae_future_sentinel/0) of
                    true -> xae_snap_genv_loop(M, al_cdr(Ks), al_put(Acc, Sym, al_vec([sfut, xae_snap_fn(al_at(Desc, 1))])));
                    false -> case (al_at(Desc, 0) =:= 'xae-builtin') of
                        true -> case (al_at(Desc, 1) =:= Sym) of
                            true -> xae_snap_genv_loop(M, al_cdr(Ks), Acc);
                            false -> xae_snap_genv_loop(M, al_cdr(Ks), al_put(Acc, Sym, al_vec([sb, al_at(Desc, 1)])))
                        end;
                        false -> case (al_at(Desc, 0) =:= 'xae-raw-ctor') of
                            true -> xae_snap_genv_loop(
                                M,
                                al_cdr(Ks),
                                al_put(Acc, Sym, al_vec([
                                    sraw,
                                    al_at(Desc, 1),
                                    al_at(Desc, 2),
                                    al_at(Desc, 3),
                                    al_at(Desc, 4),
                                    al_at(Desc, 6),
                                    al_at(Desc, 7)
                                ]))
                            );
                            false -> case (al_at(Desc, 0) =:= 'xae-trait-disp') of
                                true -> xae_snap_genv_loop(
                                    M,
                                    al_cdr(Ks),
                                    al_put(Acc, Sym, al_vec([stdisp, al_at(Desc, 1), al_at(Desc, 2), al_at(Desc, 3), al_at(Desc, 4)]))
                                );
                                false -> Sub = xae_snap_lenv(al_at(Desc, 3), 4, nil),
                                xae_snap_genv_loop(M, al_cdr(Ks), al_put(Acc, Sym, xae_snap_clo(Desc, Sub)))
                            end
                        end
                    end
                end;
                false -> case al_truthy(xae_is_pure_p(V)) of
                    true -> xae_snap_genv_loop(M, al_cdr(Ks), al_put(Acc, Sym, al_vec([sv, xae_wire_pack(V)])));
                    false -> xae_snap_genv_loop(M, al_cdr(Ks), Acc)
                end
            end
    end.

%% Bundles global bindings, node/peer state, struct metadata, and contract mode for spawning a child actor.
% -spec xae_snap_genv(list()) -> list().
xae_snap_genv(Genv) ->
    M = xae_genv_bindings(Genv),
    al_vec([
        xae_snap_genv_loop(M, maps:keys(M), #{}),
        xae_genv_node(Genv),
        xae_genv_peers(Genv),
        xae_genv_structs(Genv),
        xae_genv_ctr(Genv),
        xae_genv_caps(Genv)
    ]).

%% Reconstructs a live lexical environment from a spawned actor's serialized closure snapshot.
% -spec xae_restore_lenv(xae_lenv(), list(), xae_lenv()) -> xae_lenv().
xae_restore_lenv(Entries, Genv, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ent = al_car(Entries),
            Sym = al_car(Ent),
            Val = xae_restore_val(al_cdr(Ent), Genv),
            xae_restore_lenv(al_cdr(Entries), Genv, al_cons(al_cons(Sym, Val), Acc))
    end.

%% Materializes a serialized pure value, builtin, future, or closure snapshot inside a child actor's genv.
% -spec xae_restore_val(list(), list()) -> any().
xae_restore_val(Sval, Genv) ->
    Tag = al_at(Sval, 0),
    case (Tag =:= sv) of
        true -> xae_wire_unpack(al_at(Sval, 1));
        false -> case (Tag =:= sfut) of
            true -> xae_make_future(xae_restore_val(al_at(Sval, 1), Genv));
            false -> case (Tag =:= sb) of
                true -> maps:get(al_at(Sval, 1), xae_genv_bindings(Genv), nil);
                false -> case (Tag =:= sraw) of
                    true -> xae_make_raw_ctor(
                        al_at(Sval, 1),
                        al_at(Sval, 2),
                        al_at(Sval, 3),
                        al_at(Sval, 4),
                        Genv,
                        al_at(Sval, 5),
                        al_vec_get_or(Sval, 6, nil)
                    );
                    false -> case (Tag =:= stdisp) of
                        true -> xae_make_trait_disp(al_at(Sval, 1), al_at(Sval, 2), al_at(Sval, 3), al_at(Sval, 4));
                        false -> Rlenv = xae_restore_lenv(al_at(Sval, 3), Genv, nil),
                        Reqs = al_vec_get_or(Sval, 5, nil),
                        Ens = al_vec_get_or(Sval, 6, nil),
                        Ptypes = al_vec_get_or(Sval, 7, nil),
                        RtWire = al_vec_get_or(Sval, 8, nil),
                        Rt = case ((is_list(RtWire) andalso RtWire =/= []) andalso (al_car(RtWire) =:= '__xae_wire_lamrt')) of
                            true -> al_cons(fun xae_lam_ret_tag/0, al_cdr(RtWire));
                            false -> RtWire
                        end,
                        IsLam = al_vec_get_or(Sval, 9, nil),
                        RestIdx = al_vec_get_or(Sval, 10, -1),
                        case al_truthy(IsLam) of
                            true -> xae_make_lam_clo(al_at(Sval, 1), al_at(Sval, 2), Rlenv, Genv, Ptypes, Rt, RestIdx);
                            false ->
                                xae_make_clo_trc(
                                    al_at(Sval, 1),
                                    al_at(Sval, 2),
                                    Rlenv,
                                    Genv,
                                    al_at(Sval, 4),
                                    Reqs,
                                    Ens,
                                    nil,
                                    Ptypes,
                                    Rt,
                                    RestIdx,
                                    al_vec_get_or(Sval, 11, -1)
                                )
                        end
                    end
                end
            end
        end
    end.

%% Populates a newly spawned child actor's global environment from the parent's binding snapshot.
% -spec xae_restore_genv_loop(xae_sym_map(), xae_sym_list(), list()) -> list().
xae_restore_genv_loop(SnapMap, Ks, Genv) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Genv;
        false ->
            Sym = al_car(Ks),
            Val = xae_restore_val(maps:get(Sym, SnapMap, nil), Genv),
            Ng = xae_env_define_global(Sym, Val, Genv),
            xae_restore_genv_loop(SnapMap, al_cdr(Ks), Ng)
    end.

%% Top-level zero-capture entry point invoked by native OS-thread (spawn ...)
% !caps: (!io !fs !net !exec !actors !jit !try)
xae_actor_entry(FnSnap, Args, GenvSnap, SpawnerPid) ->
    Cg0 = xae_make_env_ex(true),
    Cg1 = xae_genv_with_node(Cg0, al_at(GenvSnap, 1)),
    Cg2 = xae_genv_with_peers(Cg1, al_at(GenvSnap, 2)),
    Cg3 = xae_genv_with_structs(Cg2, al_at(GenvSnap, 3)),
    Cg4 = xae_genv_with_caps(
        xae_genv_with_ctr(Cg3, al_at(GenvSnap, 4)),
        al_vec_get_or(GenvSnap, 5, xae_caps_all())
    ),
    Smap = al_at(GenvSnap, 0),
    Cgenv = xae_restore_genv_loop(Smap, maps:keys(Smap), Cg4),
    Fn = xae_restore_val(FnSnap, Cgenv),
    Uargs = xae_wire_unpack(Args),
    Res = try
        {values, V, _Ng} = xae_apply_tail(Fn, Uargs, Cgenv),
        al_cons(fun xae_ok_sentinel/0, V)
    catch
        throw:{al_return, AlRv_1} -> AlRv_1
    end,
    case ((is_list(Res) andalso Res =/= []) andalso (al_car(Res) =:= fun xae_ok_sentinel/0)) of
        true -> nil;
        false -> error("actor-crash")
    end,
    nil.

%% Blocking mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
% !caps: !actors
xae_recv_raw_blocking(Genv) ->
    {values, xae_wire_unpack(receive AlMsg_1 -> AlMsg_1 end), Genv}.

%% Timed mailbox receive pulling directly from the host actor TLS[65480] stash and MPSC mailbox.
% !caps: !actors
xae_recv_raw_timeout(Ms, Genv) ->
    R = receive AlMsg_1 -> AlMsg_1 after Ms -> nil end,
    {values, case (R =:= nil orelse R =:= []) of
    true -> nil;
    false -> al_cons(al_car(R), xae_wire_unpack(al_cdr(R)))
end, Genv}.

%% Polls the actor mailbox until a monotonic nanosecond deadline (or indefinitely if negative) for recv-match.
% !caps: (!io !actors)
xae_recv_mbox_until(Deadline, Genv) ->
    case (Deadline < 0) of
        true -> {values, al_cons(ok, xae_wire_unpack(receive AlMsg_1 -> AlMsg_1 end)), Genv};
        false -> case (Deadline == 0) of
            true -> R = receive AlMsg_2 -> AlMsg_2 after 0 -> nil end,
            {values, case (R =:= nil orelse R =:= []) of
    true -> nil;
    false -> al_cons(al_car(R), xae_wire_unpack(al_cdr(R)))
end, Genv};
            false -> Rem = (Deadline - sys_time_ns()),
            case (Rem =< 0) of
                true -> {values, nil, Genv};
                false ->
                    Wms0 = al_div(Rem, 1000000),
                    Wms = case (Wms0 =< 0) of
                        true -> 1;
                        false -> Wms0
                    end,
                    Hit = receive AlMsg_3 -> AlMsg_3 after Wms -> nil end,
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xae_recv_mbox_until(Deadline, Genv);
                        false -> {values, al_cons(al_car(Hit), xae_wire_unpack(al_cdr(Hit))), Genv}
                    end
            end
        end
    end.

%% Serves (recv) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps since a raw struct may arrive.
% !caps: !actors
xae_recv_loop(Genv) ->
    xae_recv_raw_blocking(
        case (al_at(Genv, 17) =:= 'plain-maps') of
            true -> al_put(Genv, 17, nil);
            false -> Genv
        end
    ).

%% Serves (recv-timeout) directly via the host actor mailbox and TLS[65480] stash, clearing plain-maps for actor messages.
% !caps: !actors
xae_recv_timeout_loop(Ms, Genv) ->
    xae_recv_raw_timeout(
        Ms,
        case (al_at(Genv, 17) =:= 'plain-maps') of
            true -> al_put(Genv, 17, nil);
            false -> Genv
        end
    ).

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

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

