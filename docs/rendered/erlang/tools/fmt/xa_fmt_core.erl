% [Alien pure view (erlang) | 146 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xaf_ws_p/1, xaf_delim_p/1, xaf_list_len_loop/2, xaf_list_len/1, xaf_rev_append/2, xaf_append/2, xaf_any_p/2, xaf_all_p/2, xaf_spaces_loop/2, xaf_spaces/1, xaf_line_col_loop/3, xaf_line_col/2, xaf_has_nl/1, xaf_trim_right_loop/2, xaf_trim_right/1, xaf_first_nl_pos/1, xaf_lit_p/1, xaf_step_mode/1, xaf_splice_at_p/3, xaf_scan_mode/5, xaf_line_has_cmt_loop/5, xaf_has_trailing_line_cmt/1, xaf_find_last_nl/2, xaf_node_start/1, xaf_node_end/1, xaf_node_col/1, xaf_digits_end/3, xaf_exp_end/3, xaf_atom_is_num_p/1, xaf_bar_name_loop/4, xaf_bar_low/1, xaf_list_head_low/1, xaf_skip_lit_loop/5, xaf_scan_eol_cmt/3, xaf_scan_trivia_loop/6, xaf_bare_dot_item_p/1, xaf_dot_penult_p/1, xaf_merge_dot_tail/2, xaf_shebang_end/1, xaf_parse_cst/1, xaf_thread_bad_head_p/1, xaf_is_kw_sym_p/1, xaf_has_kw_arg_p/1, xaf_is_user_mac_p/2, xaf_is_core_fn_p/1, xaf_add_mac_names/3, xaf_collect_mod_macs/2, xaf_collect_export_syms/2, xaf_collect_mod_exports/2, xaf_collect_top_pass1/4, xaf_collect_imports_pass2/3, xaf_collect_scope_types/3, xaf_collect_mod_raw_types/2, xaf_merge_map_keys/3, xaf_bind_imp_types_loop/7, xaf_apply_type_imports/4, xaf_build_mod_type_maps/5, xaf_collect_hdr_evars/2, xaf_collect_evars_items/2, xaf_attach_type_maps/3, xaf_collect_macros_with_mods/2, xaf_collect_macros_with_mmods/2, xaf_collect_macros_loop/2, xaf_push_item_nodes/2, xaf_push_item_nodes_qq/3, xaf_mentions_push_children/3, xaf_mentions_sym_loop/2, xaf_mentions_sym/2, xaf_mentions_any_loop/2, xaf_mentions_any/2, xaf_has_user_mac_call_loop/2, xaf_has_user_mac_call_p/2, xaf_items_have_user_mac_call_p/2, xaf_has_internal_sym_loop/1, xaf_items_have_internal_sym_p/1, xaf_items_mention_sym/2, xaf_pure_atom_p/1, xaf_all_pure_atoms_p/1, xaf_pure_literal_p/1, xaf_node_struct_eq_list/2, xaf_node_struct_eq/2, xaf_bnd_lhs_sym/1, xaf_bnd_plain_sym/1, xaf_bnd_rhs_item/1, xaf_bnd_valid_p/1, xaf_all_bnds_valid_p/1, xaf_par_let_seq_safe_loop/3, xaf_par_let_seq_safe_p/2, xaf_cap_sym_p/1, xaf_is_builtin_type_name_p/1, xaf_bang_type_sym_p/1, xaf_push_type_items/5, xaf_nominal_entry_p/1, xaf_is_singleton_type_p/1, xaf_items_have_singleton_type_p/1, xaf_is_atomic_base_type_p/1, xaf_is_type_ctor_head_p/1, xaf_is_refinement_base_sym_p/2, xaf_is_refinement_type_p/2, xaf_node_over_col_p/3, xaf_type_alias_arg_top_p/3, xaf_evar_sym_p/2, xaf_node_has_bang_type_loop/5, xaf_lhs_is_uniq_p/2, xaf_bind_params_map/2, xaf_bind_let_bnds_map/2, xaf_bind_bnds_map/2, xaf_strip_blank_triv/2, xaf_prepend_triv_to_item/2, xaf_item_extra_cmts/1, xaf_mk_sym_item/1, xaf_mk_list_node/2, xaf_mk_type_or_node/2, xaf_split_last_loop/2, xaf_item_has_cmts_p/1, xaf_items_have_cmts_p/1, xaf_match_thread_step/4, xaf_pairs_to_step_items/5, xaf_thread_suffix_loop/6, xaf_peel_leaf_safe_sym/2, xaf_maybe_peel_init/4, xaf_match_thread_body/4, xaf_try_thread_letstar/5, xaf_node_depth_gt_p/2, xaf_flatten_let_loop/5, xaf_cond_test_safe_p/1, xaf_collect_elseif_loop/3, xaf_try_elseif_to_cond/2, xaf_and_splice_ok_p/1, xaf_and_parts/1, xaf_try_then_guard/2, xaf_t18c_bor_name_p/1, xaf_t18c_bor_param_p/1, al_toplevel/0]).
-export_type([xaf_strlist/0, xaf_strset/0, xaf_strmap/0, xaf_parseres/0, xaf_pred/1, xaf_cmp/1]).

%% Shared type aliases for common formatter containers and pure higher-order callbacks.
-type xaf_strlist() :: list(string()).

-type xaf_strset() :: #{string() => boolean()}.

-type xaf_strmap() :: #{string() => string()}.

-type xaf_parseres() :: {boolean(), any()}.

-type xaf_pred(A) :: fun((A) -> boolean()).

-type xaf_cmp(A) :: fun((A, A) -> boolean()).

%% Rebuild CST item replacing its node while preserving lead-triv & eol-cmt (single-eval).
% @macro
xaf_item_with_node(It, Nd) ->
    ['let', [['it#', It]], ['xaf-mk-item', ['xaf-item-triv', 'it#'], Nd, ['xaf-item-eol', 'it#']]].

%% Return (values t (xaf-mk-list-node items trail)) if chg, else (values nil orig).
% @macro
xaf_ret_list_if(Chg, Items, Trail, Orig) ->
    ['if', Chg, [values, ['not', nil], ['xaf-mk-list-node', Items, Trail]], [values, nil, Orig]].

%% Eager self-test runner (runs every form without short-circuiting) + unchanged helper.
% @macro
xaf_all_pass(Forms) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> ['not', nil];
        false ->
            case al_null(al_cdr(Forms)) of
                true -> al_car(Forms);
                false -> ['let', [['ok#', al_car(Forms)], ['rest#', (['xaf-all-pass'] ++ al_cdr(Forms))]], ['and', 'ok#', 'rest#']]
            end
    end.

%% Self-test helper asserting that formatting leaves a source snippet byte-identical.
% @macro
xaf_st_unchanged(Name, Src, Flags) ->
    ['let', [['s#', Src]], ['xaf-st-case', Name, 's#', 's#', Flags]].

%% Classify ASCII whitespace bytes (space, tab, LF, CR) for tokenization.
% -spec xaf_ws_p(integer()) -> boolean().
xaf_ws_p(Cc) ->
    ((Cc =:= 32) orelse (Cc =:= 9) orelse (Cc =:= 10) orelse (Cc =:= 13)).

%% Identify delimiter bytes that terminate plain atoms in the Alien reader grammar.
% -spec xaf_delim_p(integer()) -> boolean().
xaf_delim_p(Cc) ->
    case xaf_ws_p(Cc) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((Cc =:= 40) orelse
                (Cc =:= 41) orelse
                (Cc =:= 59) orelse
                (Cc =:= 34) orelse
                (Cc =:= 39) orelse
                (Cc =:= 44) orelse
                (Cc =:= 96))
    end.

%% Tail-recursive accumulator measuring list length without stack growth.
% -spec xaf_list_len_loop(list(A), integer()) -> integer().
xaf_list_len_loop(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> N;
        false -> xaf_list_len_loop(al_cdr(Xs), al_wrap((N + 1)))
    end.

%% Compute proper list length for AST/CST arity and bounds checks.
% -spec xaf_list_len(list(A)) -> integer().
xaf_list_len(Xs) ->
    xaf_list_len_loop(Xs, 0).

%% Prepend reversed elements onto a tail list in linear time.
% -spec xaf_rev_append(list(A), list(A)) -> list(A).
xaf_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xaf_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Non-destructively concatenate two lists for trivia and AST item splicing.
% -spec xaf_append(list(A), list(A)) -> list(A).
xaf_append(Xs, Ys) ->
    xaf_rev_append(lists:reverse(Xs), Ys).

%% Check whether a pure predicate holds for at least one element of a list.
% -spec xaf_any_p(list(A), xaf_pred(A)) -> boolean().
xaf_any_p(Xs, Pred) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> true;
            false -> xaf_any_p(al_cdr(Xs), Pred)
        end
    end.

%% Check whether a pure predicate holds for every element of a list.
% -spec xaf_all_p(list(A), xaf_pred(A)) -> boolean().
xaf_all_p(Xs, Pred) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xaf_all_p(al_cdr(Xs), Pred);
            false -> nil
        end
    end.

%% Build an indentation string using 16-, 4-, and 1-space chunks to cut allocations.
% -spec xaf_spaces_loop(integer(), xaf_strlist()) -> string().
xaf_spaces_loop(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> case (N >= 16) of
            true -> xaf_spaces_loop(al_wrap((N - 16)), al_cons("                ", Acc));
            false -> case (N >= 4) of
                true -> xaf_spaces_loop(al_wrap((N - 4)), al_cons("    ", Acc));
                false -> xaf_spaces_loop(al_wrap((N - 1)), al_cons(" ", Acc))
            end
        end
    end.

%% Produce an indentation prefix of ASCII spaces for emitted lines.
% -spec xaf_spaces(integer()) -> string().
xaf_spaces(N) ->
    case (N =< 0) of
        true -> "";
        false -> xaf_spaces_loop(N, nil)
    end.

%% Scan backward from a byte offset to the preceding newline to find its column.
% -spec xaf_line_col_loop(string(), integer(), integer()) -> integer().
xaf_line_col_loop(Src, Pos, I) ->
    case (I < 0) of
        true -> Pos;
        false -> case (al_at(Src, I) =:= 10) of
            true -> al_wrap((Pos - al_wrap((I + 1))));
            false -> xaf_line_col_loop(Src, Pos, al_wrap((I - 1)))
        end
    end.

%% Compute the 0-based source column of a token for span-preserving reindentation.
% -spec xaf_line_col(string(), integer()) -> integer().
xaf_line_col(Src, Pos) ->
    xaf_line_col_loop(Src, Pos, al_wrap((Pos - 1))).

%% Check whether a rendered fragment spans multiple lines to decide inline vs. block layout.
% -spec xaf_has_nl(string()) -> boolean().
xaf_has_nl(S) ->
    (bytes_find_byte(S, 0, 10) >= 0).

%% Strip trailing horizontal whitespace and CR bytes from the end of a comment slice.
% -spec xaf_trim_right_loop(string(), integer()) -> string().
xaf_trim_right_loop(S, I) ->
    case (I =< 0) of
        true -> "";
        false ->
            C = al_at(S, al_wrap((I - 1))),
            case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xaf_trim_right_loop(S, al_wrap((I - 1)));
                false -> al_sub(S, 0, I)
            end
    end.

%% Normalize captured comment text by removing trailing spaces, tabs, and CR.
% -spec xaf_trim_right(string()) -> string().
xaf_trim_right(S) ->
    xaf_trim_right_loop(S, al_len(S)).

%% Locate the first newline byte in a string, or -1 if single-line.
% -spec xaf_first_nl_pos(string()) -> integer().
xaf_first_nl_pos(S) ->
    bytes_find_byte(S, 0, 10).

%% Scanner state shared by every raw-text scanner below; it mirrors the builtin reader's tokenizer (parse-lisp) exactly.
%% Mode: nil = at a token start (after whitespace, a delimiter or a closed literal), 1 = inside a plain atom (a `|` there is an
%% ordinary byte), 34 = inside "string", 124 = inside |symbol|. Inside a literal a backslash escapes the next byte and only the
%% matching unescaped terminator closes it (`;` `(` `"` ... are ordinary bytes there). `esc` = previous byte was an escaping
%% backslash.
%% Check whether the raw-text scanner is currently inside a string or |symbol| literal.
xaf_lit_p(M) ->
    case al_truthy(M) of true -> ((M =:= 34) orelse (M =:= 124)); false -> nil end.

%% Advance the raw-text scanner mode on one non-literal, non-comment byte.
xaf_step_mode(C) ->
    case (C =:= 34) of
        true -> 34;
        false -> case (C =:= 124) of
            true -> 124;
            false -> case al_truthy(xaf_delim_p(C)) of
                true -> nil;
                false -> 1
            end
        end
    end.

%% True when s[i] starts the two-byte `,@` reader token before `end`. Like parse-lisp, the scanners consume it whole and
%% stay at a token start, so `,@|a b|` opens a |symbol| literal (a lone `@` would instead begin a plain atom).
% -spec xaf_splice_at_p(string(), integer(), integer()) -> boolean().
xaf_splice_at_p(S, I, End) ->
    ((al_at(S, I) =:= 44) andalso
        (al_wrap((I + 1)) < End) andalso
        (al_at(S, al_wrap((I + 1))) =:= 64)).

%% True when a `|` at offset `lit` in `s[i..end)` starts a `|symbol|` literal rather than sitting mid-atom.
% local
% -spec xaf_bar_opens_lit_p(string(), integer(), integer(), any()) -> boolean().
xaf_bar_opens_lit_p(S, I, Lit, M) ->
    case (Lit =:= I) of
        true -> (not (M =:= 1));
        false ->
            case xaf_delim_p(al_at(S, al_wrap((Lit - 1)))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((al_wrap((Lit - 2)) >= I) andalso
                        (al_at(S, al_wrap((Lit - 2))) =:= 44) andalso
                        (al_at(S, al_wrap((Lit - 1))) =:= 64))
            end
    end.

%% SIMD-accelerated mode after consuming s[i,end). A `;` outside a literal skips to `\n`; mode 1 never survives `end`.
xaf_scan_mode(S, I, End, M, Esc) ->
    case (I >= End) of
        true -> case (M =:= 1) of
            true -> nil;
            false -> M
        end;
        false -> case al_truthy(xaf_lit_p(M)) of
            true -> Start = case al_truthy(Esc) of
                true -> al_wrap((I + 1));
                false -> I
            end,
            case (Start >= End) of
                true -> M;
                false ->
                    {values, Ok, Nxt, _Ls} = xaf_skip_lit_loop_q(S, Start, End, M, -1, -1),
                    case al_truthy(Ok) of
                        true -> xaf_scan_mode(S, Nxt, End, nil, nil);
                        false -> M
                    end
            end;
            false -> Q = bytes_find_byte_in(S, I, End, 34),
            B = bytes_find_byte_in(S, I, End, 124),
            case ((Q < 0) andalso (B < 0)) of
                true -> nil;
                false ->
                    Lit = case (Q < 0) of
                        true -> B;
                        false -> case (B < 0) of
                            true -> Q;
                            false -> case (Q < B) of
                                true -> Q;
                                false -> B
                            end
                        end
                    end,
                    Sc = bytes_find_byte_in(S, I, Lit, 59),
                    case (Sc >= 0) of
                        true -> Nl = bytes_find_byte_in(S, Sc, End, 10),
                        case (Nl < 0) of
                            true -> nil;
                            false -> xaf_scan_mode(S, al_wrap((Nl + 1)), End, nil, nil)
                        end;
                        false -> case (Lit =:= Q) of
                            true -> {values, Ok_1, Nxt_1, _Ls_1} = xaf_skip_lit_loop_q(S, al_wrap((Lit + 1)), End, 34, -1, -1),
                            case al_truthy(Ok_1) of
                                true -> xaf_scan_mode(S, Nxt_1, End, nil, nil);
                                false -> 34
                            end;
                            false -> case al_truthy(xaf_bar_opens_lit_p(S, I, Lit, M)) of
                                true -> {values, Ok_2, Nxt_2, _Ls_2} = xaf_skip_lit_loop_q(S, al_wrap((Lit + 1)), End, 124, -1, -1),
                                case al_truthy(Ok_2) of
                                    true -> xaf_scan_mode(S, Nxt_2, End, nil, nil);
                                    false -> 124
                                end;
                                false -> xaf_scan_mode(S, al_wrap((Lit + 1)), End, 1, nil)
                            end
                        end
                    end
            end
        end
    end.

%% Does s[i,n) (one line, starting in mode m) contain a `;` comment outside any literal?
xaf_line_has_cmt_loop(S, I, N, M, Esc) ->
    case (I >= N) of
        true -> nil;
        false ->
            C = al_at(S, I),
            case al_truthy(xaf_lit_p(M)) of
                true -> case al_truthy(Esc) of
                    true -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, M, nil);
                    false -> case (C =:= 92) of
                        true -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, M, true);
                        false -> case (C =:= M) of
                            true -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, nil, nil);
                            false -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, M, nil)
                        end
                    end
                end;
                false -> case (C =:= 59) of
                    true -> true;
                    false -> case al_truthy(xaf_splice_at_p(S, I, N)) of
                        true -> xaf_line_has_cmt_loop(S, al_wrap((I + 2)), N, nil, nil);
                        false -> case ((M =:= 1) andalso (C =:= 124)) of
                            true -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, 1, nil);
                            false -> xaf_line_has_cmt_loop(S, al_wrap((I + 1)), N, xaf_step_mode(C), nil)
                        end
                    end
                end
            end
    end.

%% Detect a live `;` comment on a rendered block's final line so closing parens break safely.
%% Checks the final line for `;` first so deeply nested forms with earlier `;` bytes stay O(1).
xaf_has_trailing_line_cmt(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false ->
            Ls = xaf_find_last_nl(S, al_wrap((N - 1))),
            St = al_wrap((Ls + 1)),
            case ((St >= N) orelse (bytes_find_byte(S, St, 59) < 0)) of
                true -> nil;
                false ->
                    M0 = xaf_scan_mode(S, 0, St, nil, nil),
                    xaf_line_has_cmt_loop(S, St, N, M0, nil)
            end
    end.

%% Scan backward for the final newline byte to isolate a string's last line.
% -spec xaf_find_last_nl(string(), integer()) -> integer().
xaf_find_last_nl(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 10) of
            true -> I;
            false -> xaf_find_last_nl(S, al_wrap((I - 1)))
        end
    end.

%% Construct a CST item pairing a node with its leading trivia and end-of-line comment.
% @macro
xaf_mk_item(Triv, Node, Eol) ->
    [vec, [quote, item], Triv, Node, Eol].

%% Access the leading comments and blank-line markers attached to a CST item.
% @macro
xaf_item_triv(It) ->
    [at, It, 1].

%% Access the underlying CST node wrapped by an item.
% @macro
xaf_item_node(It) ->
    [at, It, 2].

%% Access the trailing same-line comment string attached to a CST item.
% @macro
xaf_item_eol(It) ->
    [at, It, 3].

%% Read the structural tag ('atom, 'quote, 'list, 'vec, or 'dot) of a CST node.
% @macro
xaf_node_kind(Nd) ->
    [at, Nd, 0].

%% Read a CST node's original source start offset (-1 for rewritten synthetic nodes).
% -spec xaf_node_start(list()) -> integer().
xaf_node_start(Nd) ->
    case (al_at(Nd, 0) =:= dot) of
        true -> al_at(Nd, 4);
        false -> al_at(Nd, 3)
    end.

%% Read a CST node's original source end offset for verbatim span emission.
% -spec xaf_node_end(list()) -> integer().
xaf_node_end(Nd) ->
    case (al_at(Nd, 0) =:= dot) of
        true -> al_at(Nd, 5);
        false -> al_at(Nd, 4)
    end.

%% Read a CST node's original starting column to compute reindentation deltas.
% -spec xaf_node_col(list()) -> integer().
xaf_node_col(Nd) ->
    case (al_at(Nd, 0) =:= dot) of
        true -> al_at(Nd, 6);
        false -> al_at(Nd, 5)
    end.

%% Distinguish symbol atoms (including |...| escapes) from strings and numeric literals.
% @macro
xaf_is_sym_node(Nd) ->
    ['let', [['nd#', Nd]], ['and', [eq, [at, 'nd#', 0], [quote, atom]], [at, 'nd#', 6]]].

%% Exactly parse-lisp's number grammar (xa-std-is-int-str / xa-std-fl-lit-p): an integer is -?DIGITS; an f64 literal is
%% [+-]?DIGITS(.DIGITS)?([eE][+-]?DIGITS)? with a fraction or an exponent and nothing left over. Everything else (`+5`, `1.`,
%% `.5`, `1e`, `1abc`, `0x1f`, `-`) is a symbol.
%% Scan past a contiguous ASCII digit run for reader-exact number classification.
% -spec xaf_digits_end(string(), integer(), integer()) -> integer().
xaf_digits_end(S, I, N) ->
    case (I >= N) of
        true -> I;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xaf_digits_end(S, al_wrap((I + 1)), N);
                false -> I
            end
    end.

%% Validate and advance past an optional float exponent (`e`/`E` with sign and digits).
% -spec xaf_exp_end(string(), integer(), integer()) -> integer().
xaf_exp_end(S, I, N) ->
    case ((I < N) andalso
        al_truthy(begin
            C = al_at(S, I),
            ((C =:= 101) orelse (C =:= 69))
        end)) of
        true ->
            J = case ((al_wrap((I + 1)) < N) andalso
                al_truthy(begin
                    C1 = al_at(S, al_wrap((I + 1))),
                    ((C1 =:= 45) orelse (C1 =:= 43))
                end)) of
                true -> al_wrap((I + 2));
                false -> al_wrap((I + 1))
            end,
            K = xaf_digits_end(S, J, N),
            case (K =:= J) of
                true -> -1;
                false -> K
            end;
        false -> I
    end.

%% Classify whether an unquoted atom token parses as an integer or f64 literal in parse-lisp.
% -spec xaf_atom_is_num_p(string()) -> boolean().
xaf_atom_is_num_p(Raw) ->
    N = al_len(Raw),
    case (N =:= 0) of
        true -> nil;
        false ->
            C0 = al_at(Raw, 0),
            case ((C0 > 57) orelse (not ((C0 >= 48) orelse (C0 =:= 45) orelse (C0 =:= 43)))) of
                true -> nil;
                false ->
                    I1 = case ((C0 =:= 45) orelse (C0 =:= 43)) of
                        true -> 1;
                        false -> 0
                    end,
                    E1 = xaf_digits_end(Raw, I1, N),
                    case (E1 =:= I1) of
                        true -> nil;
                        false ->
                            Dot = ((E1 < N) andalso (al_at(Raw, E1) =:= 46)),
                            E2 = case al_truthy(Dot) of
                                true -> xaf_digits_end(Raw, al_wrap((E1 + 1)), N);
                                false -> E1
                            end,
                            case (al_truthy(Dot) andalso (E2 =:= al_wrap((E1 + 1)))) of
                                true -> nil;
                                false -> case ((not al_truthy(Dot)) andalso (E1 =:= N)) of
                                    true -> (not (C0 =:= 43));
                                    false -> E3 = xaf_exp_end(Raw, E2, N),
                                    case (E3 =:= N) of
                                        true ->
                                            case Dot of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (E3 > E2) end;
                                        false -> nil
                                    end
                                end
                            end
                    end
            end
    end.

%% Name of a |...| symbol token: the bytes between the bars with `\n` `\t` `\r` unescaped and any other `\x` read as x.
xaf_bar_name_loop(Raw, I, N, Acc) ->
    case (I >= al_wrap((N - 1))) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> case (al_at(Raw, I) =:= 92) of
            true -> E = al_at(Raw, al_wrap((I + 1))),
            xaf_bar_name_loop(
                Raw,
                al_wrap((I + 2)),
                N,
                al_cons(case (E =:= 110) of
                    true -> "\n";
                    false -> case (E =:= 116) of
                        true -> "\t";
                        false -> case (E =:= 114) of
                            true -> "\r";
                            false -> al_sub(Raw, al_wrap((I + 1)), al_wrap((I + 2)))
                        end
                    end
                end, Acc)
            );
            false -> xaf_bar_name_loop(Raw, al_wrap((I + 1)), N, al_cons(al_sub(Raw, I, al_wrap((I + 1))), Acc))
        end
    end.

%% Matching key of a symbol token. A plain atom is its lower-cased text; |name| is the SAME symbol as the plain atom `name`
%% (so it keys like it, including |t| / |T| -> "t"), except that names the reader would not read back as a symbol (nil,
%% numbers, `.`, `"`-leading names, the empty name) or names already starting with "|" get a "|" prefix so the map is
%% bijective and no plain atom, string literal, or distinct bar symbol can ever alias another.
xaf_bar_low(Raw) ->
    Name = xaf_bar_name_loop(Raw, 1, al_len(Raw), nil),
    Low = string:lowercase(Name),
    case ((Low =:= "nil") orelse
        (Name =:= ".") orelse
        (al_len(Name) =:= 0) orelse
        (al_at(Low, 0) =:= 124) orelse
        (al_at(Low, 0) =:= 34) orelse
        al_truthy(xaf_atom_is_num_p(Name))) of
        true -> ("|" ++ Low);
        false -> Low
    end.

%% Return the canonical lowercased matching key of a symbol node, or nil for non-symbols.
% @macro
xaf_sym_low(Nd) ->
    ['let', [['nd#', Nd]], ['if', ['and', [eq, [at, 'nd#', 0], [quote, atom]], [at, 'nd#', 6]], [at, 'nd#', 2], nil]].

%% Extract the lowercased head symbol name of a non-empty list node for form dispatch.
% -spec xaf_list_head_low(list()) -> any().
xaf_list_head_low(Nd) ->
    case (al_at(Nd, 0) =:= list) of
        true ->
            Hd = al_list_head_or(al_at(Nd, 1), nil),
            case (Hd =:= nil orelse Hd =:= []) of
                true -> nil;
                false -> xaf_sym_low(xaf_item_node(Hd))
            end;
        false -> nil
    end.

%% Advance line-start offset `ls` to the byte immediately after the last `\n` in `[i, end)` using SIMD byte search.
% local
% -spec xaf_last_nl_in(string(), integer(), integer(), integer()) -> integer().
xaf_last_nl_in(Src, I, End, Ls) ->
    Nl = bytes_find_byte_in(Src, I, End, 10),
    case (Nl < 0) of
        true -> Ls;
        false -> xaf_last_nl_in(Src, al_wrap((Nl + 1)), End, al_wrap((Nl + 1)))
    end.

%% Scan an escaped string or |symbol| using SIMD delimiter/escape search, caching the closing delimiter `q0` across
%% non-delimiter escapes so escape-heavy literals stay O(n) instead of O(n^2).
% local
% -spec xaf_skip_lit_loop_q(string(), integer(), integer(), integer(), integer(), integer()) -> any().
xaf_skip_lit_loop_q(Src, I, N, Term, Ls, Q0) ->
    case (I >= N) of
        true ->
            {values, nil, case (Term =:= 34) of
    true -> "Unterminated string literal";
    false -> "Unterminated |symbol|"
end, Ls};
        false ->
            Q = case (Q0 < I) of
                true -> bytes_find_byte_in(Src, I, N, Term);
                false -> Q0
            end,
            case (Q < 0) of
                true ->
                    {values, nil, case (Term =:= 34) of
    true -> "Unterminated string literal";
    false -> "Unterminated |symbol|"
end, Ls};
                false ->
                    Bs = bytes_find_byte_in(Src, I, Q, 92),
                    case (Bs < 0) of
                        true ->
                            {values, true, al_wrap((Q + 1)), case (Ls < 0) of
    true -> Ls;
    false -> xaf_last_nl_in(Src, I, Q, Ls)
end};
                        false ->
                            After = al_wrap((Bs + 2)),
                            case (After >= N) of
                                true ->
                                    {values, nil, case (Term =:= 34) of
    true -> "Unterminated string literal";
    false -> "Unterminated |symbol|"
end, Ls};
                                false ->
                                    xaf_skip_lit_loop_q(
                                        Src,
                                        After,
                                        N,
                                        Term,
                                        case (Ls < 0) of
                                            true -> Ls;
                                            false -> xaf_last_nl_in(Src, I, After, Ls)
                                        end,
                                        Q
                                    )
                            end
                    end
            end
    end.

%% Scan an escaped string or |symbol| using SIMD delimiter/escape search, carrying the last line start (skip when `ls < 0`).
% -spec xaf_skip_lit_loop(string(), integer(), integer(), integer(), integer()) -> any().
xaf_skip_lit_loop(Src, I, N, Term, Ls) ->
    xaf_skip_lit_loop_q(Src, I, N, Term, Ls, -1).

%% Return `s` lowercased via the runtime SWAR zero-alloc fast path (returns `s` directly when already lowercase).
% @macro
xaf_fast_downcase(S) ->
    ['string-downcase', S].

%% Advance past contiguous horizontal ASCII whitespace (` `, `\t`, `\r`) in a tight loop.
% local
% -spec xaf_skip_horiz_ws(string(), integer(), integer()) -> integer().
xaf_skip_horiz_ws(Src, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(Src, I),
            case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xaf_skip_horiz_ws(Src, al_wrap((I + 1)), N);
                false -> I
            end
    end.

%% Consume horizontal whitespace and an optional trailing `;` comment on the same line.
% -spec xaf_scan_eol_cmt(string(), integer(), integer()) -> any().
xaf_scan_eol_cmt(Src, I, N) ->
    P = xaf_skip_horiz_ws(Src, I, N),
    case ((P < N) andalso (al_at(Src, P) =:= 59)) of
        true ->
            Nl = bytes_find_byte(Src, P, 10),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Txt = xaf_trim_right(al_sub(Src, P, End)),
            {values, Txt, End};
        false -> {values, "", P}
    end.

%% Advance past leading trivia, also tracking current line-start offset ls in O(1) via SIMD newline checks.
%% Collect leading comments and blank-line separators preceding the next token.
% -spec xaf_scan_trivia_loop(string(), integer(), integer(), integer(), integer(), any()) -> any().
xaf_scan_trivia_loop(Src, I, N, Nls, Ls, Acc) ->
    case (I >= N) of
        true ->
            {values, case (Acc =:= nil orelse Acc =:= []) of
    true -> nil;
    false -> lists:reverse(Acc)
end, I, Ls};
        false ->
            C = al_at(Src, I),
            case ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)) of
                true -> xaf_scan_trivia_loop(Src, xaf_skip_horiz_ws(Src, al_wrap((I + 1)), N), N, Nls, Ls, Acc);
                false -> case (C =:= 10) of
                    true -> I1 = al_wrap((I + 1)),
                    Next = bytes_skip_ws(Src, I1),
                    Nl2 = bytes_find_byte_in(Src, I1, Next, 10),
                    case (Nl2 < 0) of
                        true ->
                            case ((Nls =:= 0) andalso
                                (Acc =:= nil orelse Acc =:= []) andalso
                                (Next < N) andalso
                                (not (al_at(Src, Next) =:= 59))) of
                                true -> {values, nil, Next, I1};
                                false ->
                                    Blank = (Nls > 0),
                                    xaf_scan_trivia_loop(
                                        Src,
                                        Next,
                                        N,
                                        case al_truthy(Blank) of
                                            true -> 2;
                                            false -> 1
                                        end,
                                        I1,
                                        case (al_truthy(Blank) andalso (Nls < 2)) of
                                            true -> al_cons(al_cons(blank, 1), Acc);
                                            false -> Acc
                                        end
                                    )
                            end;
                        false ->
                            Ls2 = xaf_last_nl_in(Src, al_wrap((Nl2 + 1)), Next, al_wrap((Nl2 + 1))),
                            xaf_scan_trivia_loop(
                                Src,
                                Next,
                                N,
                                2,
                                Ls2,
                                case (Nls < 2) of
                                    true -> al_cons(al_cons(blank, 1), Acc);
                                    false -> Acc
                                end
                            )
                    end;
                    false -> case (C =:= 59) of
                        true -> Nl = bytes_find_byte(Src, I, 10),
                        End = case (Nl < 0) of
                            true -> N;
                            false -> Nl
                        end,
                        Txt = xaf_trim_right(al_sub(Src, I, End)),
                        Nxt = case (Nl < 0) of
                            true -> N;
                            false -> al_wrap((Nl + 1))
                        end,
                        Ls2_1 = case (Nl < 0) of
                            true -> Ls;
                            false -> al_wrap((Nl + 1))
                        end,
                        xaf_scan_trivia_loop(Src, Nxt, N, 1, Ls2_1, al_cons(al_cons(cmt, Txt), Acc));
                        false -> {values, case (Acc =:= nil orelse Acc =:= []) of
    true -> nil;
    false -> lists:reverse(Acc)
end, I, Ls}
                    end
                end
            end
    end.

%% Wrap pending quote prefixes inside-out, scanning for trailing comments only on the complete item.
% local
% -spec xaf_attach_node(string(), list(), integer(), list(list()), list({any(), any()})) -> any().
xaf_attach_node(Src, Node, EndPos, Quotes, Triv) ->
    case (Quotes =:= nil orelse Quotes =:= []) of
        true ->
            {values, Eol, Nxt} = xaf_scan_eol_cmt(Src, EndPos, al_len(Src)),
            {values, Nxt, xaf_mk_item(Triv, Node, Eol)};
        false ->
            Q = al_car(Quotes),
            Inner = xaf_mk_item(Triv, Node, ""),
            Wrapped = al_vec([quote, al_at(Q, 0), Inner, al_at(Q, 1), EndPos, al_at(Q, 2)]),
            xaf_attach_node(Src, Wrapped, EndPos, al_cdr(Quotes), al_at(Q, 3))
    end.

%% Dotted pairs follow parse-lisp exactly: a bare unquoted `.` token is a normal item until its list closes; it is the
%% dotted-pair marker only when it is the PENULTIMATE item and at least one item precedes it (so `(. a)`, `(a . b c)` and
%% `#(. 1)` keep `.` as an ordinary symbol, while `(a . b)` is dotted and `#(a . b)` is rejected). A quoted dot (`'.`) or
%% the symbol |.| is never a marker (those are quote / bar nodes, not the bare atom ".").
%% Recognize a bare unquoted `.` atom that may serve as a dotted-pair separator on list close.
xaf_bare_dot_item_p(It) ->
    Nd = xaf_item_node(It),
    ((al_at(Nd, 0) =:= atom) andalso (al_at(Nd, 1) =:= ".")).

%% Check whether a reversed list's penultimate item is a bare `.` with at least one head element.
xaf_dot_penult_p(Ritems) ->
    case (is_list(Ritems) andalso Ritems =/= []) of
        true ->
            case al_pairp(al_cdr(Ritems)) of
                true ->
                    case al_pairp(al_cdr(al_cdr(Ritems))) of
                        true ->
                            xaf_bare_dot_item_p(al_car(al_cdr(Ritems)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Fold any leading/EOL comments on the `.` separator into the dotted tail item so none are lost.
xaf_merge_dot_tail(DotIt, TailIt) ->
    Eol = xaf_item_eol(DotIt),
    Extra = case (al_len(Eol) > 0) of
        true -> [al_cons(cmt, Eol)];
        false -> nil
    end,
    xaf_mk_item(
        xaf_append(xaf_item_triv(DotIt), xaf_append(Extra, xaf_item_triv(TailIt))),
        xaf_item_node(TailIt),
        xaf_item_eol(TailIt)
    ).

%% Constant 94-entry printable ASCII 1-byte string table (bytes 33..126) stored in read-only data so 1-char atoms avoid `sub` and allocation.
% local
% -spec xaf_ascii33() -> list().
xaf_ascii33() ->
    {al_vec, [
        "!",
        "\"",
        "#",
        "$",
        "%",
        "&",
        "'",
        "(",
        ")",
        "*",
        "+",
        ",",
        "-",
        ".",
        "/",
        "0",
        "1",
        "2",
        "3",
        "4",
        "5",
        "6",
        "7",
        "8",
        "9",
        ":",
        ";",
        "<",
        "=",
        ">",
        "?",
        "@",
        "A",
        "B",
        "C",
        "D",
        "E",
        "F",
        "G",
        "H",
        "I",
        "J",
        "K",
        "L",
        "M",
        "N",
        "O",
        "P",
        "Q",
        "R",
        "S",
        "T",
        "U",
        "V",
        "W",
        "X",
        "Y",
        "Z",
        "[",
        "\\",
        "]",
        "^",
        "_",
        "`",
        "a",
        "b",
        "c",
        "d",
        "e",
        "f",
        "g",
        "h",
        "i",
        "j",
        "k",
        "l",
        "m",
        "n",
        "o",
        "p",
        "q",
        "r",
        "s",
        "t",
        "u",
        "v",
        "w",
        "x",
        "y",
        "z",
        "{",
        "|",
        "}",
        "~"
    ]}.

%% Finish one streaming item at top level; otherwise tail-call the specialized reader.
% @macro
xaf_parse_next(Single, Loop, Src, Pos, N, Ls, Frames, Item, Ritems) ->
    Resume = [Loop, Src, Pos, N, Ls, Frames, nil, [cons, Item, Ritems]],
    case al_truthy(Single) of
        true -> ['if', [null, Frames], [values, [quote, ok], Item, Pos, Ls], Resume];
        false -> Resume
    end.

%% Preserve the two reader result protocols without branching on mode at runtime.
% @macro
xaf_parse_error(Single, Msg, Pos, Ls) ->
    case al_truthy(Single) of
        true -> [values, [quote, err], Msg, Pos, Ls];
        false -> [values, nil, Msg, nil]
    end.

%% Generate the shared EOL fast path, with the appropriate top-level continuation.
% @macro
xaf_define_parse_add(Single, Name, Loop) ->
    ['def-', Name, [[src, str], ['end-pos', i64], [n, i64], [ls, i64], [frames, [list, vec]], [quotes, [list, vec]], [triv, [list, pair]], [ritems, [list, vec]], [node, vec]], ['cond', [['not', [null, quotes]], [bind, [next, item], ['xaf-attach-node', src, node, 'end-pos', quotes, triv], ['xaf-parse-next', Single, Loop, src, next, n, ls, frames, item, ritems]]], [['fx>=', 'end-pos', n], ['xaf-parse-next', Single, Loop, src, n, n, ls, frames, [vec, [quote, item], triv, node, ""], ritems]], [true, ['let', [[c1, [byte, src, 'end-pos']]], ['cond', [['or', ['fx=', c1, 41], ['fx=', c1, 10]], ['xaf-parse-next', Single, Loop, src, 'end-pos', n, ls, frames, [vec, [quote, item], triv, node, ""], ritems]], [['and', ['fx=', c1, 32], ['fx<', ['fx+', 'end-pos', 1], n], ['let', [[c2, [byte, src, ['fx+', 'end-pos', 1]]]], ['and', ['fx>', c2, 32], ['not', ['fx=', c2, 59]]]]], ['xaf-parse-next', Single, Loop, src, ['fx+', 'end-pos', 1], n, ls, frames, [vec, [quote, item], triv, node, ""], ritems]], [true, [bind, [eol, next], ['xaf-scan-eol-cmt', src, 'end-pos', n], ['xaf-parse-next', Single, Loop, src, next, n, ls, frames, [vec, [quote, item], triv, node, eol], ritems]]]]]]]].

%% Inline common-case attach when `quotes` is nil and next byte is `)` or ` ` + non-comment token, skipping the call to `attach`.
% @macro
xaf_parse_attach_fast(Single, Loop, Attach, Src, EndPos, N, Ls, Frames, Quotes, Triv, Ritems, Node) ->
    ['let', [['ep#', EndPos], ['nd#', Node]], ['if', ['and', [null, Quotes], ['fx<', 'ep#', N]], ['let', [['c1#', [byte, Src, 'ep#']]], ['cond', [['or', ['fx=', 'c1#', 41], ['fx=', 'c1#', 10]], ['xaf-parse-next', Single, Loop, Src, 'ep#', N, Ls, Frames, [vec, [quote, item], Triv, 'nd#', ""], Ritems]], [['and', ['fx=', 'c1#', 32], ['fx<', ['fx+', 'ep#', 1], N], ['let', [['c2#', [byte, Src, ['fx+', 'ep#', 1]]]], ['and', ['fx>', 'c2#', 32], ['not', ['fx=', 'c2#', 59]]]]], ['xaf-parse-next', Single, Loop, Src, ['fx+', 'ep#', 1], N, Ls, Frames, [vec, [quote, item], Triv, 'nd#', ""], Ritems]], [true, [Attach, Src, 'ep#', N, Ls, Frames, Quotes, Triv, Ritems, 'nd#']]]], [Attach, Src, 'ep#', N, Ls, Frames, Quotes, Triv, Ritems, 'nd#']]].

%% Generate both readers from one scanner so full and streaming mode recognize identical tokens.
% @macro
xaf_define_parse_loop(Single, Loop, Attach) ->
    ['def-', Loop, [[src, str], [i, i64], [n, i64], [ls, i64], [frames, [list, vec]], [quotes, [list, vec]], [ritems, [list, vec]]], [bind, [triv, p, ls1], ['if', ['and', ['fx<', i, n], ['let', [[c0, [byte, src, i]]], ['and', ['fx>', c0, 32], ['not', ['fx=', c0, 59]]]]], [values, nil, i, ls], ['xaf-scan-trivia-loop', src, i, n, 0, ls, nil]], ['if', ['fx>=', p, n], ['if', ['or', [pairp, frames], [pairp, quotes]], ['xaf-parse-error', Single, "Unclosed '(' or '#(' or dangling quote", n, ls1], case al_truthy(Single) of
    true -> [values, [quote, eof], nil, n, ls1];
    false ->
        [
            values,
            true,
            ['if', ['or', [null, ritems], [null, [cdr, ritems]]], ritems, [reverse, ritems]],
            triv
        ]
end], ['let', [[c, [byte, src, p]]], ['cond', [['or', ['fx=', c, 39], ['fx=', c, 96], ['fx=', c, 44]], ['let*', [[splice, ['and', ['fx=', c, 44], ['fx<', ['fx+', p, 1], n], ['fx=', [byte, src, ['fx+', p, 1]], 64]]], [qstr, ['cond', [['fx=', c, 39], "'"], [['fx=', c, 96], "`"], [splice, ",@"], [true, ","]]], [next, ['fx+', p, ['if', splice, 2, 1]]]], [Loop, src, next, n, ls1, frames, [cons, [vec, qstr, p, ['fx-', p, ls1], triv], quotes], ritems]]], [['or', ['fx=', c, 40], ['and', ['fx=', c, 35], ['fx<', ['fx+', p, 1], n], ['fx=', [byte, src, ['fx+', p, 1]], 40]]], ['let', [[fr, [vec, ['if', ['fx=', c, 40], [quote, list], [quote, vec]], p, ['fx-', p, ls1], ritems, quotes, triv]]], [Loop, src, ['fx+', p, ['if', ['fx=', c, 40], 1, 2]], n, ls1, [cons, fr, frames], nil, nil]]], [['fx=', c, 41], ['if', ['or', [null, frames], [pairp, quotes]], ['xaf-parse-error', Single, "Unexpected ')'", p, ls1], ['let*', [[fr, [car, frames]], [kind, [at, fr, 0]], [start, [at, fr, 1]], [col, [at, fr, 2]], ['end-pos', ['fx+', p, 1]], [dotted, ['and', [pairp, ritems], [pairp, [cdr, ritems]], [pairp, [cddr, ritems]], ['let', [[dnd, [at, [cadr, ritems], 2]]], ['and', [eq, [at, dnd, 0], [quote, atom]], ['let', [[draw, [at, dnd, 1]]], ['and', ['fx=', [len, draw], 1], ['fx=', [byte, draw, 0], 46]]]]]]]], ['if', ['and', dotted, [eq, kind, [quote, vec]]], ['xaf-parse-error', Single, "Dotted pair syntax not allowed inside vector literal", p, ls1], ['let', [[node, ['if', dotted, [vec, [quote, dot], [reverse, [cddr, ritems]], ['xaf-merge-dot-tail', [cadr, ritems], [car, ritems]], triv, start, 'end-pos', col], [vec, kind, ['if', ['or', [null, ritems], [null, [cdr, ritems]]], ritems, [reverse, ritems]], triv, start, 'end-pos', col]]]], ['xaf-parse-attach-fast', Single, Loop, Attach, src, 'end-pos', n, ls1, [cdr, frames], [at, fr, 4], [at, fr, 5], [at, fr, 3], node]]]]]], [['or', ['fx=', c, 34], ['fx=', c, 124]], [bind, [ok, 'end-pos', ls2], ['xaf-skip-lit-loop', src, ['fx+', p, 1], n, c, ls1], ['if', [null, ok], ['xaf-parse-error', Single, 'end-pos', p, ls1], ['let*', [[raw, [sub, src, p, 'end-pos']], [node, [vec, [quote, atom], raw, ['if', ['fx=', c, 34], raw, ['xaf-bar-low', raw]], p, 'end-pos', ['fx-', p, ls1], ['not', ['fx=', c, 34]]]]], [Attach, src, 'end-pos', n, ls2, frames, quotes, triv, ritems, node]]]]], [true, ['let', [['end-pos', ['bytes-scan-atom', src, p]]], ['if', ['and', ['fx=', ['fx-', 'end-pos', p], 1], ['fx>=', c, 33], ['fx<=', c, 126]], ['let*', [[tbl, ['xaf-ascii33']], [raw, [at, tbl, ['fx-', c, 33]]], [low, ['if', ['and', ['fx>=', c, 65], ['fx<=', c, 90]], [at, tbl, ['fx-', c, 1]], raw]], [symp, ['not', ['and', ['fx>=', c, 48], ['fx<=', c, 57]]]], [node, [vec, [quote, atom], raw, low, p, 'end-pos', ['fx-', p, ls1], symp]]], ['xaf-parse-attach-fast', Single, Loop, Attach, src, 'end-pos', n, ls1, frames, quotes, triv, ritems, node]], ['let*', [[raw, [sub, src, p, 'end-pos']], [numeric, ['and', ['fx<=', c, 57], ['or', ['fx>=', c, 48], ['fx=', c, 45], ['fx=', c, 43]], ['xaf-atom-is-num-p', raw]]], [node, [vec, [quote, atom], raw, ['string-downcase', raw], p, 'end-pos', ['fx-', p, ls1], ['not', numeric]]]], ['xaf-parse-attach-fast', Single, Loop, Attach, src, 'end-pos', n, ls1, frames, quotes, triv, ritems, node]]]]]]]]]].

%% Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
% -spec xaf_shebang_end(string()) -> integer().
xaf_shebang_end(Src) ->
    N = al_len(Src),
    case ((N >= 2) andalso (al_at(Src, 0) =:= 35) andalso (al_at(Src, 1) =:= 33)) of
        true ->
            Nl = bytes_find_byte(Src, 2, 10),
            case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end;
        false -> 0
    end.

%% Parse Alien source text into top-level CST items plus trailing end-of-file trivia.
xaf_parse_cst(Src) ->
    N = al_len(Src),
    SbEnd = xaf_shebang_end(Src),
    Start = case ((SbEnd > 0) andalso (al_at(Src, al_wrap((SbEnd - 1))) =:= 10)) of
        true -> al_wrap((SbEnd - 1));
        false -> SbEnd
    end,
    xaf_parse_loop(Src, Start, N, SbEnd, nil, nil, nil).

%% Reject special forms and control constructs that cannot be safely rewritten into `->>` steps.
xaf_thread_bad_head_p(Hn) ->
    ((Hn =:= "quote") orelse
        (Hn =:= "quasiquote") orelse
        (Hn =:= "unquote") orelse
        (Hn =:= "unquote-splicing") orelse
        (Hn =:= "defmacro") orelse
        (Hn =:= "__xa_vec_lit") orelse
        (Hn =:= "if") orelse
        (Hn =:= "cond") orelse
        (Hn =:= "pack-dyn") orelse
        (Hn =:= "case") orelse
        (Hn =:= "match") orelse
        (Hn =:= "recv-match") orelse
        (Hn =:= "if-some") orelse
        (Hn =:= "when-some") orelse
        (Hn =:= "if-match") orelse
        (Hn =:= "when-match") orelse
        (Hn =:= "let") orelse
        (Hn =:= "let*") orelse
        (Hn =:= "par-let") orelse
        (Hn =:= "mv-let") orelse
        (Hn =:= "bind") orelse
        (Hn =:= "lambda") orelse
        (Hn =:= "progn") orelse
        (Hn =:= "and") orelse
        (Hn =:= "or") orelse
        (Hn =:= "def") orelse
        (Hn =:= "defun") orelse
        (Hn =:= "def-") orelse
        (Hn =:= "defun-local") orelse
        (Hn =:= "struct") orelse
        (Hn =:= "defstruct") orelse
        (Hn =:= "data") orelse
        (Hn =:= "newtype") orelse
        (Hn =:= "module") orelse
        (Hn =:= "trait") orelse
        (Hn =:= "impl") orelse
        (Hn =:= "import") orelse
        (Hn =:= "export") orelse
        (Hn =:= "extern-c") orelse
        (Hn =:= "export-c") orelse
        (Hn =:= "ffi-callback") orelse
        (Hn =:= "c-fn") orelse
        (Hn =:= "setq") orelse
        (Hn =:= "defvar") orelse
        (Hn =:= "while") orelse
        (Hn =:= "with-arena") orelse
        (Hn =:= "catch-return") orelse
        (Hn =:= "return-val") orelse
        (Hn =:= "values") orelse
        (Hn =:= "future") orelse
        (Hn =:= "map") orelse
        (Hn =:= "->>")).

%% Check whether a node is a colon-prefixed keyword symbol (e.g., `:field`).
xaf_is_kw_sym_p(Nd) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true ->
            begin
                S = al_at(Nd, 2),
                ((al_len(S) > 1) andalso (al_at(S, 0) =:= 58))
            end;
        false -> nil
    end.

%% Detect keyword arguments in a call so keyword-macro invocations are never threaded.
% -spec xaf_has_kw_arg_p(list(list())) -> boolean().
xaf_has_kw_arg_p(Items) ->
    xaf_any_p(Items, fun(It) -> xaf_is_kw_sym_p(xaf_item_node(It)) end).

%% Test whether `name` is registered in `bound`'s macro set without allocating a prefixed lookup key.
% local
% -spec xaf_has_mac_p(string(), map()) -> boolean().
xaf_has_mac_p(Name, Bound) ->
    Ms = al_map_get_or(Bound, '__xaf_mac_set__', nil),
    ((not (Ms =:= nil orelse Ms =:= [])) andalso maps:is_key(Name, Ms)).

%% Record one macro name into `bound`'s `'__xaf_mac_set__` sub-map.
% local
% -spec xaf_put_mac(map(), string()) -> map().
xaf_put_mac(Bmap, Name) ->
    Ms = al_map_get_or(Bmap, '__xaf_mac_set__', nil),
    al_put(Bmap, '__xaf_mac_set__', al_put(case (Ms =:= nil orelse Ms =:= []) of
    true -> #{};
    false -> Ms
end, Name, true)).

%% Record one local top-level def name into `bound`'s `"__xaf_ldef_set__"` sub-map.
% local
% -spec xaf_put_ldef(map(), string()) -> map().
xaf_put_ldef(Bmap, Name) ->
    Ls = maps:get("__xaf_ldef_set__", Bmap, nil),
    al_put(Bmap, "__xaf_ldef_set__", al_put(case (Ls =:= nil orelse Ls =:= []) of
    true -> #{};
    false -> Ls
end, Name, true)).

%% Identify calls to user-defined, compiler-internal, or opaque imported macros to block unsafe rewrites.
xaf_is_user_mac_p(Hn, Bound) ->
    case (not (Hn =:= nil orelse Hn =:= [])) of
        true ->
            case ((al_len(Hn) > 2) andalso
                (al_at(Hn, 0) =:= 120) andalso
                ((Hn =:= "xa-asm") orelse
                    (Hn =:= "xa-emit") orelse
                    (Hn =:= "xa-cmod-upd") orelse
                    (Hn =:= "xa-fnctx-upd"))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xaf_has_mac_p(Hn, Bound) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (not al_null(al_map_get_or(Bound, '__xaf_ext_imp__', nil))) of
                                true ->
                                    case al_truthy(begin
                                        Ls = maps:get("__xaf_ldef_set__", Bound, nil),
                                        ((Ls =:= nil orelse Ls =:= []) orelse (not maps:is_key(Hn, Ls)))
                                    end) of
                                        true ->
                                            ((not al_truthy(xaf_thread_bad_head_p(Hn))) andalso (not al_truthy(xaf_is_core_fn_p(Hn))));
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end;
        false -> nil
    end.

%% Whitelist built-in core functions known not to be macros even when opaque imports are present.
xaf_is_core_fn_p(Hn) ->
    ((Hn =:= "+") orelse
        (Hn =:= "-") orelse
        (Hn =:= "*") orelse
        (Hn =:= "/") orelse
        (Hn =:= "mod") orelse
        (Hn =:= "=") orelse
        (Hn =:= "<") orelse
        (Hn =:= ">") orelse
        (Hn =:= "<=") orelse
        (Hn =:= ">=") orelse
        (Hn =:= "fx+") orelse
        (Hn =:= "fx-") orelse
        (Hn =:= "fx*") orelse
        (Hn =:= "fx/") orelse
        (Hn =:= "fxmod") orelse
        (Hn =:= "fx=") orelse
        (Hn =:= "fx<") orelse
        (Hn =:= "fx>") orelse
        (Hn =:= "fx<=") orelse
        (Hn =:= "fx>=") orelse
        (Hn =:= "cons") orelse
        (Hn =:= "car") orelse
        (Hn =:= "cdr") orelse
        (Hn =:= "cadr") orelse
        (Hn =:= "cddr") orelse
        (Hn =:= "list") orelse
        (Hn =:= "null") orelse
        (Hn =:= "not") orelse
        (Hn =:= "eq") orelse
        (Hn =:= "equal") orelse
        (Hn =:= "pairp") orelse
        (Hn =:= "symbolp") orelse
        (Hn =:= "stringp") orelse
        (Hn =:= "numberp") orelse
        (Hn =:= "append") orelse
        (Hn =:= "reverse") orelse
        (Hn =:= "nth") orelse
        (Hn =:= "len") orelse
        (Hn =:= "at") orelse
        (Hn =:= "put") orelse
        (Hn =:= "get") orelse
        (Hn =:= "has") orelse
        (Hn =:= "del") orelse
        (Hn =:= "cat") orelse
        (Hn =:= "sub") orelse
        (Hn =:= "str") orelse
        (Hn =:= "sym") orelse
        (Hn =:= "int") orelse
        (Hn =:= "vec") orelse
        (Hn =:= "map-get-or") orelse
        (Hn =:= "get-or") orelse
        (Hn =:= "vec-get-or") orelse
        (Hn =:= "pvec-get-or") orelse
        (Hn =:= "list-head-or") orelse
        (Hn =:= "try-parse-lisp") orelse
        (Hn =:= "print") orelse
        (Hn =:= "error")).

%% Register macro names (bare or module-prefixed) into the lexical bound/macro tracking map.
xaf_add_mac_names(Pfx, Mns, Acc) ->
    case (Mns =:= nil orelse Mns =:= []) of
        true -> Acc;
        false ->
            xaf_add_mac_names(
                Pfx,
                al_cdr(Mns),
                xaf_put_mac(
                    Acc,
                    case (Pfx =:= nil orelse Pfx =:= []) of
                        true -> al_car(Mns);
                        false -> (Pfx ++ "/" ++ al_car(Mns))
                    end
                )
            )
    end.

%% Gather `defmacro` names declared directly inside a `(module ...)` body.
xaf_collect_mod_macs(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(Xs))) of
                        true ->
                            Mn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                            xaf_collect_mod_macs(
                                al_cdr(Items),
                                case (Mn =:= nil orelse Mn =:= []) of
                                    true -> Acc;
                                    false -> al_cons(Mn, Acc)
                                end
                            );
                        false -> xaf_collect_mod_macs(al_cdr(Items), Acc)
                    end;
                false -> xaf_collect_mod_macs(al_cdr(Items), Acc)
            end
    end.

%% Collect exported symbol names listed inside an `(export ...)` clause.
xaf_collect_export_syms(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            S = xaf_sym_low(xaf_item_node(al_car(Items))),
            xaf_collect_export_syms(
                al_cdr(Items),
                case (S =:= nil orelse S =:= []) of
                    true -> Acc;
                    false -> al_cons(S, Acc)
                end
            )
    end.

%% Aggregate all symbols exported by a `(module ...)` body for import resolution.
xaf_collect_mod_exports(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case (Hn =:= "export") of
                        true -> xaf_collect_mod_exports(al_cdr(Items), xaf_collect_export_syms(al_cdr(Xs), Acc));
                        false -> xaf_collect_mod_exports(al_cdr(Items), Acc)
                    end;
                false -> xaf_collect_mod_exports(al_cdr(Items), Acc)
            end
    end.

%% First-pass scope scan indexing top-level macros, local defs, and in-file module definitions.
xaf_collect_top_pass1(Items, Bmap, Mmods, Mexports) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Bmap, Mmods, Mexports};
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "defmacro") andalso al_pairp(al_cdr(Xs))) of
                        true -> Mn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                        xaf_collect_top_pass1(
                            al_cdr(Items),
                            case (Mn =:= nil orelse Mn =:= []) of
                                true -> Bmap;
                                false -> xaf_put_mac(Bmap, Mn)
                            end,
                            Mmods,
                            Mexports
                        );
                        false -> case (al_truthy(xaf_defun_head_p(Hn)) andalso al_pairp(al_cdr(Xs))) of
                            true -> Fn = xaf_type_hdr_name(xaf_item_node(al_car(al_cdr(Xs)))),
                            xaf_collect_top_pass1(
                                al_cdr(Items),
                                case (Fn =:= nil orelse Fn =:= []) of
                                    true -> Bmap;
                                    false -> xaf_put_ldef(Bmap, Fn)
                                end,
                                Mmods,
                                Mexports
                            );
                            false -> case ((Hn =:= "module") andalso al_pairp(al_cdr(Xs))) of
                                true -> Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                                case (Modn =:= nil orelse Modn =:= []) of
                                    true -> xaf_collect_top_pass1(al_cdr(Items), Bmap, Mmods, Mexports);
                                    false ->
                                        Mmacs = xaf_collect_mod_macs(al_cdr(al_cdr(Xs)), nil),
                                        Mexps = xaf_collect_mod_exports(al_cdr(al_cdr(Xs)), nil),
                                        B2 = xaf_add_mac_names(Modn, Mmacs, Bmap),
                                        xaf_collect_top_pass1(al_cdr(Items), B2, al_put(Mmods, Modn, Mmacs), al_put(Mexports, Modn, Mexps))
                                end;
                                false -> xaf_collect_top_pass1(al_cdr(Items), Bmap, Mmods, Mexports)
                            end
                        end
                    end;
                false -> xaf_collect_top_pass1(al_cdr(Items), Bmap, Mmods, Mexports)
            end
    end.

%% Second-pass scan resolving `(import ...)` forms to propagate module macro visibility and external-import flags.
% local
% -spec xaf_collect_imports_pass2_in(any(), any(), any(), boolean()) -> any().
xaf_collect_imports_pass2_in(Items, Mmods, Bmap, InMod) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Bmap;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "import") andalso al_pairp(al_cdr(Xs))) of
                        true -> Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                        case (Modn =:= nil orelse Modn =:= []) of
                            true -> xaf_collect_imports_pass2_in(al_cdr(Items), Mmods, Bmap, InMod);
                            false -> case (not maps:is_key(Modn, Mmods)) of
                                true -> xaf_collect_imports_pass2_in(al_cdr(Items), Mmods, al_put(Bmap, '__xaf_ext_imp__', true), InMod);
                                false -> Mmacs = al_map_get_or(Mmods, Modn, nil),
                                Rest = al_cdr(al_cdr(Xs)),
                                R0 = al_list_head_or(Rest, nil),
                                Kw = case (R0 =:= nil orelse R0 =:= []) of
                                    true -> nil;
                                    false -> xaf_sym_low(xaf_item_node(R0))
                                end,
                                B2 = case ((Kw =:= ":as") andalso al_pairp(al_cdr(Rest))) of
                                    true -> Al = xaf_sym_low(xaf_item_node(al_car(al_cdr(Rest)))),
                                    case (Al =:= nil orelse Al =:= []) of
                                        true -> Bmap;
                                        false -> xaf_add_mac_names(Al, Mmacs, Bmap)
                                    end;
                                    false -> xaf_add_mac_names(nil, Mmacs, Bmap)
                                end,
                                xaf_collect_imports_pass2_in(al_cdr(Items), Mmods, B2, InMod)
                            end
                        end;
                        false -> case ((not al_truthy(InMod)) andalso
                            (Hn =:= "module") andalso
                            al_pairp(al_cdr(Xs)) andalso
                            al_pairp(al_cdr(al_cdr(Xs)))) of
                            true -> xaf_collect_imports_pass2_in(
                                al_cdr(Items),
                                Mmods,
                                xaf_collect_imports_pass2_in(al_cdr(al_cdr(Xs)), Mmods, Bmap, true),
                                nil
                            );
                            false -> xaf_collect_imports_pass2_in(al_cdr(Items), Mmods, Bmap, InMod)
                        end
                    end;
                false -> xaf_collect_imports_pass2_in(al_cdr(Items), Mmods, Bmap, InMod)
            end
    end.

%% Second-pass scan resolving top-level and direct module `(import ...)` forms without unbounded nested-module recursion.
xaf_collect_imports_pass2(Items, Mmods, Bmap) ->
    xaf_collect_imports_pass2_in(Items, Mmods, Bmap, nil).

%% Collect direct `(type ...)` alias definitions and nominal `struct`/`data` declarations in one scope.
xaf_collect_scope_types(Items, Owner, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "type") andalso (xaf_list_len(Xs) =:= 3)) of
                        true -> HdrNd = xaf_item_node(al_car(al_cdr(Xs))),
                        Tname = xaf_type_hdr_name(HdrNd),
                        xaf_collect_scope_types(
                            al_cdr(Items),
                            Owner,
                            case (Tname =:= nil orelse Tname =:= []) of
                                true -> Acc;
                                false -> al_put(Acc, Tname, al_vec([xaf_type_hdr_tparams(HdrNd), xaf_item_node(al_nth(2, Xs)), Owner, Tname]))
                            end
                        );
                        false -> case (((Hn =:= "struct") orelse (Hn =:= "defstruct") orelse (Hn =:= "data") orelse (Hn =:= "newtype")) andalso
                            al_pairp(al_cdr(Xs))) of
                            true -> HdrNd_1 = xaf_item_node(al_car(al_cdr(Xs))),
                            Sname = xaf_type_hdr_name(HdrNd_1),
                            Tag = case ((al_at(HdrNd_1, 0) =:= list) andalso
                                al_pairp(al_at(HdrNd_1, 1)) andalso
                                al_pairp(al_cdr(al_at(HdrNd_1, 1)))) of
                                true -> 'nominal-param';
                                false -> nominal
                            end,
                            xaf_collect_scope_types(
                                al_cdr(Items),
                                Owner,
                                case ((Sname =:= nil orelse Sname =:= []) orelse maps:is_key(Sname, Acc)) of
                                    true -> Acc;
                                    false -> al_put(Acc, Sname, Tag)
                                end
                            );
                            false -> xaf_collect_scope_types(al_cdr(Items), Owner, Acc)
                        end
                    end;
                false -> xaf_collect_scope_types(al_cdr(Items), Owner, Acc)
            end
    end.

%% Collect raw local type and struct/data tables for every top-level `(module ...)` body in the file.
xaf_collect_mod_raw_types(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(Xs))) of
                        true ->
                            Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                            case (Modn =:= nil orelse Modn =:= []) of
                                true -> xaf_collect_mod_raw_types(al_cdr(Items), Acc);
                                false ->
                                    Mt = xaf_collect_scope_types(al_cdr(al_cdr(Xs)), Modn, #{}),
                                    xaf_collect_mod_raw_types(
                                        al_cdr(Items),
                                        case (al_len(Mt) > 0) of
                                            true -> al_put(Acc, Modn, Mt);
                                            false -> Acc
                                        end
                                    )
                            end;
                        false -> xaf_collect_mod_raw_types(al_cdr(Items), Acc)
                    end;
                false -> xaf_collect_mod_raw_types(al_cdr(Items), Acc)
            end
    end.

%% Overlay all key-value entries from one scope map onto another.
xaf_merge_map_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            xaf_merge_map_keys(al_cdr(Ks), Src, al_put(Dst, K, maps:get(K, Src, nil)))
    end.

%% Bind exported module type aliases and nominal types into an importing scope map respecting `:as` and `:only`.
xaf_bind_imp_types_loop(Exps, Mt, Pfx, Alias, Onlymap, HasOnly, Tmap) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> Tmap;
        false ->
            Tn = al_car(Exps),
            case (not maps:is_key(Tn, Mt)) of
                true -> xaf_bind_imp_types_loop(al_cdr(Exps), Mt, Pfx, Alias, Onlymap, HasOnly, Tmap);
                false ->
                    Ent = maps:get(Tn, Mt, nil),
                    InOnly = ((not al_truthy(HasOnly)) orelse maps:is_key(Tn, Onlymap)),
                    T1 = case ((Alias =:= nil orelse Alias =:= []) orelse al_truthy(InOnly)) of
                        true -> al_put(Tmap, (Pfx ++ "/" ++ Tn), Ent);
                        false -> Tmap
                    end,
                    T2 = case ((Alias =:= nil orelse Alias =:= []) andalso al_truthy(InOnly)) of
                        true -> al_put(T1, Tn, Ent);
                        false -> T1
                    end,
                    xaf_bind_imp_types_loop(al_cdr(Exps), Mt, Pfx, Alias, Onlymap, HasOnly, T2)
            end
    end.

%% Apply in-file `(import ...)` clauses in one scope to bring exported module type aliases into view.
xaf_apply_type_imports(Items, RawMtypes, Mexports, Tmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Tmap;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "import") andalso al_pairp(al_cdr(Xs))) of
                        true ->
                            Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                            case ((Modn =:= nil orelse Modn =:= []) orelse (not maps:is_key(Modn, RawMtypes))) of
                                true -> xaf_apply_type_imports(al_cdr(Items), RawMtypes, Mexports, Tmap);
                                false ->
                                    {values, Ok, Alias, Onlymap, Onlykeys, HasOnly} = xaf_parse_macros_imp_opts(al_cdr(al_cdr(Xs)), nil, #{}, nil, nil),
                                    case (Ok =:= nil orelse Ok =:= []) of
                                        true -> xaf_apply_type_imports(al_cdr(Items), RawMtypes, Mexports, Tmap);
                                        false ->
                                            Pfx = case (Alias =:= nil orelse Alias =:= []) of
                                                true -> Modn;
                                                false -> Alias
                                            end,
                                            Exps = al_map_get_or(Mexports, Modn, nil),
                                            Mt = maps:get(Modn, RawMtypes, nil),
                                            xaf_apply_type_imports(
                                                al_cdr(Items),
                                                RawMtypes,
                                                Mexports,
                                                xaf_bind_imp_types_loop(Exps, Mt, Pfx, Alias, Onlymap, HasOnly, Tmap)
                                            )
                                    end
                            end;
                        false -> xaf_apply_type_imports(al_cdr(Items), RawMtypes, Mexports, Tmap)
                    end;
                false -> xaf_apply_type_imports(al_cdr(Items), RawMtypes, Mexports, Tmap)
            end
    end.

%% Build per-module effective type maps combining top-level types, module imports, and local overrides.
xaf_build_mod_type_maps(Items, TopRaw, RawMtypes, Mexports, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1))) of
                true ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(Xs))) of
                        true ->
                            Modn = xaf_sym_low(xaf_item_node(al_car(al_cdr(Xs)))),
                            case (Modn =:= nil orelse Modn =:= []) of
                                true -> xaf_build_mod_type_maps(al_cdr(Items), TopRaw, RawMtypes, Mexports, Acc);
                                false ->
                                    MRaw = al_map_get_or(RawMtypes, Modn, #{}),
                                    MImp = xaf_apply_type_imports(al_cdr(al_cdr(Xs)), RawMtypes, Mexports, TopRaw),
                                    MTmap = xaf_merge_map_keys(maps:keys(MRaw), MRaw, MImp),
                                    xaf_build_mod_type_maps(al_cdr(Items), TopRaw, RawMtypes, Mexports, al_put(Acc, Modn, MTmap))
                            end;
                        false -> xaf_build_mod_type_maps(al_cdr(Items), TopRaw, RawMtypes, Mexports, Acc)
                    end;
                false -> xaf_build_mod_type_maps(al_cdr(Items), TopRaw, RawMtypes, Mexports, Acc)
            end
    end.

%% Collect the `!`-prefixed effect-variable names of one parameterized header `(Name !e ...)`.
xaf_collect_hdr_evars(Pitems, Acc) ->
    case (Pitems =:= nil orelse Pitems =:= []) of
        true -> Acc;
        false ->
            Pn = xaf_item_node(al_car(Pitems)),
            case (al_truthy(xaf_is_sym_node(Pn)) andalso
                al_truthy(begin
                    S = al_at(Pn, 2),
                    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33))
                end)) of
                true -> xaf_collect_hdr_evars(al_cdr(Pitems), al_put(Acc, al_at(Pn, 2), true));
                false -> xaf_collect_hdr_evars(al_cdr(Pitems), Acc)
            end
    end.

%% Scan a scope's `type`/`struct`/`data`/`def` headers (descending into inline modules) for declared
%% effect variables, so `!e` in a type argument is never mistaken for a unique `!Type` marker.
xaf_collect_evars_items(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            case (not ((al_at(Nd, 0) =:= list) andalso al_pairp(al_at(Nd, 1)))) of
                true -> xaf_collect_evars_items(al_cdr(Items), Acc);
                false ->
                    Xs = al_at(Nd, 1),
                    Hn = xaf_sym_low(xaf_item_node(al_car(Xs))),
                    case ((Hn =:= "module") andalso al_pairp(al_cdr(Xs))) of
                        true -> xaf_collect_evars_items(al_cdr(Items), xaf_collect_evars_items(al_cdr(al_cdr(Xs)), Acc));
                        false -> case (al_truthy(xaf_trait_impl_head_p(Hn)) andalso al_pairp(al_cdr(Xs))) of
                            true -> {values, Hdr, Members} = xaf_split_trait_impl_hdr(Hn, al_cdr(Xs)),
                            H0 = xaf_item_node(al_car(Hdr)),
                            Acc1 = case ((Hn =:= "trait") andalso (al_at(H0, 0) =:= list) andalso al_pairp(al_at(H0, 1))) of
                                true -> xaf_collect_hdr_evars(al_cdr(al_at(H0, 1)), Acc);
                                false -> case ((Hn =:= "impl") andalso
                                    al_pairp(al_cdr(Hdr)) andalso
                                    (al_at(H0, 0) =:= list) andalso
                                    al_pairp(al_at(H0, 1))) of
                                    true -> xaf_collect_hdr_evars(al_at(H0, 1), Acc);
                                    false -> Acc
                                end
                            end,
                            xaf_collect_evars_items(al_cdr(Items), xaf_collect_evars_items(Members, Acc1));
                            false -> case (((Hn =:= "type") orelse
                                    (Hn =:= "struct") orelse
                                    (Hn =:= "defstruct") orelse
                                    (Hn =:= "data") orelse
                                    (Hn =:= "newtype") orelse
                                    (Hn =:= "def") orelse
                                    (Hn =:= "def-") orelse
                                    (Hn =:= "defun") orelse
                                    (Hn =:= "defun-local")) andalso
                                al_pairp(al_cdr(Xs))) of
                                true -> Hdr_1 = xaf_item_node(al_car(al_cdr(Xs))),
                                xaf_collect_evars_items(
                                    al_cdr(Items),
                                    case ((al_at(Hdr_1, 0) =:= list) andalso al_pairp(al_at(Hdr_1, 1))) of
                                        true -> xaf_collect_hdr_evars(al_cdr(al_at(Hdr_1, 1)), Acc);
                                        false -> Acc
                                    end
                                );
                                false -> xaf_collect_evars_items(al_cdr(Items), Acc)
                            end
                        end
                    end
            end
    end.

%% Attach top-level and per-module type-alias maps onto the scope map when any type declarations exist.
xaf_attach_type_maps(Items, Mexports, Bmap) ->
    TopRaw = xaf_collect_scope_types(Items, "", #{}),
    RawMtypes = xaf_collect_mod_raw_types(Items, #{}),
    case ((al_len(TopRaw) =:= 0) andalso (al_len(RawMtypes) =:= 0)) of
        true -> Bmap;
        false ->
            TopTmap = xaf_apply_type_imports(Items, RawMtypes, Mexports, TopRaw),
            AllTmaps = xaf_build_mod_type_maps(Items, TopRaw, RawMtypes, Mexports, al_put(#{}, "", TopTmap)),
            al_put(al_put(Bmap, "__xaf_types__", TopTmap), "__xaf_mtypes__", AllTmaps)
    end.

%% Run both collection passes to build the macro/def/type-alias map alongside per-module macro and export tables.
xaf_collect_macros_with_mods(Items, Acc) ->
    {values, B1, Mmods, Mexports} = xaf_collect_top_pass1(Items, Acc, #{}, #{}),
    B2 = xaf_collect_imports_pass2(Items, Mmods, B1),
    Evars = xaf_collect_evars_items(Items, #{}),
    B2e = case (al_len(Evars) =:= 0) of
        true -> B2;
        false -> al_put(B2, "__xaf_evars__", Evars)
    end,
    B3 = xaf_attach_type_maps(Items, Mexports, B2e),
    {values, B3, Mmods, Mexports}.

%% Convenience wrapper returning the collected macro map and per-module macro table.
xaf_collect_macros_with_mmods(Items, Acc) ->
    {values, B2, Mmods, Mexports} = xaf_collect_macros_with_mods(Items, Acc),
    {values, B2, Mmods}.

%% Convenience wrapper returning only the collected macro/def visibility map.
xaf_collect_macros_loop(Items, Acc) ->
    {values, B2, Mmods, Mexports} = xaf_collect_macros_with_mods(Items, Acc),
    B2.

%% Push the CST nodes of an item list onto an explicit traversal stack.
xaf_push_item_nodes(Items, Stk) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Stk;
        false -> xaf_push_item_nodes(al_cdr(Items), al_cons(xaf_item_node(al_car(Items)), Stk))
    end.

%% Push CST nodes paired with their current quasiquote nesting depth onto a traversal stack.
xaf_push_item_nodes_qq(Items, Qq, Stk) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Stk;
        false -> xaf_push_item_nodes_qq(al_cdr(Items), Qq, al_cons(al_cons(xaf_item_node(al_car(Items)), Qq), Stk))
    end.

%% Expand a compound CST node onto the mention-search stack while updating quasiquote depth accurately.
xaf_mentions_push_children(Nd, Qq, Rem) ->
    K = al_at(Nd, 0),
    case (K =:= quote) of
        true -> Qstr = al_at(Nd, 1),
        Inner = xaf_item_node(al_at(Nd, 2)),
        case (Qstr =:= "'") of
            true -> case (Qq =:= 0) of
                true -> Rem;
                false -> al_cons(al_cons(Inner, Qq), Rem)
            end;
            false -> case (Qstr =:= "`") of
                true -> al_cons(al_cons(Inner, al_wrap((Qq + 1))), Rem);
                false -> case ((Qstr =:= ",") orelse (Qstr =:= ",@")) of
                    true -> al_cons(al_cons(Inner, case (Qq > 0) of
    true -> al_wrap((Qq - 1));
    false -> 0
end), Rem);
                    false -> al_cons(al_cons(Inner, Qq), Rem)
                end
            end
        end;
        false -> case (K =:= vec) of
            true -> xaf_push_item_nodes_qq(al_at(Nd, 1), Qq, Rem);
            false -> case (K =:= dot) of
                true -> al_cons(al_cons(xaf_item_node(al_at(Nd, 2)), Qq), xaf_push_item_nodes_qq(al_at(Nd, 1), Qq, Rem));
                false -> case (K =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> Rem;
                        false ->
                            Hn = xaf_sym_low(xaf_item_node(al_car(Items))),
                            case (Hn =:= "quote") of
                                true -> case (Qq =:= 0) of
                                    true -> Rem;
                                    false -> xaf_push_item_nodes_qq(al_cdr(Items), Qq, Rem)
                                end;
                                false -> case (Hn =:= "quasiquote") of
                                    true -> xaf_push_item_nodes_qq(al_cdr(Items), al_wrap((Qq + 1)), Rem);
                                    false -> case ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing")) of
                                        true -> xaf_push_item_nodes_qq(
                                            al_cdr(Items),
                                            case (Qq > 0) of
                                                true -> al_wrap((Qq - 1));
                                                false -> 0
                                            end,
                                            Rem
                                        );
                                        false -> xaf_push_item_nodes_qq(Items, Qq, Rem)
                                    end
                                end
                            end
                    end;
                    false -> Rem
                end
            end
        end
    end.

%% Explicit-stack search checking whether a target symbol appears evaluated (qq=0) in a subtree.
xaf_mentions_sym_loop(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ent = al_car(Stk),
            Nd = al_car(Ent),
            Qq = al_cdr(Ent),
            Rem = al_cdr(Stk),
            case (al_at(Nd, 0) =:= atom) of
                true ->
                    case ((Qq =:= 0) andalso al_truthy(xaf_is_sym_node(Nd)) andalso (al_at(Nd, 2) =:= Target)) of
                        true -> true;
                        false -> xaf_mentions_sym_loop(Rem, Target)
                    end;
                false -> xaf_mentions_sym_loop(xaf_mentions_push_children(Nd, Qq, Rem), Target)
            end
    end.

%% Determine if a CST subtree references a symbol in evaluated position (guarding against capture).
xaf_mentions_sym(Nd, Target) ->
    xaf_mentions_sym_loop([al_cons(Nd, 0)], Target).

%% Explicit-stack search checking if any symbol from a map appears evaluated in a subtree.
xaf_mentions_any_loop(Stk, Tmap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ent = al_car(Stk),
            Nd = al_car(Ent),
            Qq = al_cdr(Ent),
            Rem = al_cdr(Stk),
            case (al_at(Nd, 0) =:= atom) of
                true ->
                    case ((Qq =:= 0) andalso al_truthy(xaf_is_sym_node(Nd)) andalso maps:is_key(al_at(Nd, 2), Tmap)) of
                        true -> true;
                        false -> xaf_mentions_any_loop(Rem, Tmap)
                    end;
                false -> xaf_mentions_any_loop(xaf_mentions_push_children(Nd, Qq, Rem), Tmap)
            end
    end.

%% Determine if a CST subtree references any symbol in a set (used for parallel-let safety).
xaf_mentions_any(Nd, Tmap) ->
    case (al_len(Tmap) =:= 0) of
        true -> nil;
        false -> xaf_mentions_any_loop([al_cons(Nd, 0)], Tmap)
    end.

%% t if nd contains (at quasiquote depth 0, outside quotes) a call whose head is a user/opaque macro.
%% Such calls may expand to arbitrary symbols, so textual capture checks are unsound.
xaf_has_user_mac_call_loop(Stk, Bound) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Ent = al_car(Stk),
            Nd = al_car(Ent),
            Qq = al_cdr(Ent),
            Rem = al_cdr(Stk),
            K = al_at(Nd, 0),
            case ((K =:= list) andalso (Qq =:= 0)) of
                true -> Items = al_at(Nd, 1),
                Hn = case (is_list(Items) andalso Items =/= []) of
                    true -> xaf_sym_low(xaf_item_node(al_car(Items)));
                    false -> nil
                end,
                case (Hn =:= "quote") of
                    true -> xaf_has_user_mac_call_loop(Rem, Bound);
                    false -> case al_truthy(xaf_is_user_mac_p(Hn, Bound)) of
                        true -> true;
                        false -> xaf_has_user_mac_call_loop(xaf_mentions_push_children(Nd, Qq, Rem), Bound)
                    end
                end;
                false -> case ((K =:= quote) orelse (K =:= vec) orelse (K =:= dot) orelse (K =:= list)) of
                    true -> xaf_has_user_mac_call_loop(xaf_mentions_push_children(Nd, Qq, Rem), Bound);
                    false -> xaf_has_user_mac_call_loop(Rem, Bound)
                end
            end
    end.

%% Check whether an expression contains an unquoted user/opaque macro call whose expansion could capture variables.
xaf_has_user_mac_call_p(Nd, Bound) ->
    xaf_has_user_mac_call_loop([al_cons(Nd, 0)], Bound).

%% Check whether any item in a list contains an unquoted user or opaque macro call.
xaf_items_have_user_mac_call_p(Items, Bound) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case al_truthy(xaf_has_user_mac_call_p(xaf_item_node(al_car(Items)), Bound)) of
            true -> true;
            false -> xaf_items_have_user_mac_call_p(al_cdr(Items), Bound)
        end
    end.

%% t if nd contains (anywhere, including inside quotes) a compiler-internal __xa*/__xam* symbol.
xaf_has_internal_sym_loop(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Nd = al_car(Stk),
            Rem = al_cdr(Stk),
            K = al_at(Nd, 0),
            case (K =:= atom) of
                true -> Low = al_at(Nd, 2),
                case (al_truthy(xaf_is_sym_node(Nd)) andalso
                    (al_len(Low) >= 4) andalso
                    al_truthy(string_eq_at(Low, 0, "__xa"))) of
                    true -> true;
                    false -> xaf_has_internal_sym_loop(Rem)
                end;
                false -> case (K =:= quote) of
                    true -> xaf_has_internal_sym_loop(al_cons(xaf_item_node(al_at(Nd, 2)), Rem));
                    false -> case ((K =:= list) orelse (K =:= vec)) of
                        true -> xaf_has_internal_sym_loop(xaf_push_item_nodes(al_at(Nd, 1), Rem));
                        false -> case (K =:= dot) of
                            true -> xaf_has_internal_sym_loop(al_cons(xaf_item_node(al_at(Nd, 2)), xaf_push_item_nodes(al_at(Nd, 1), Rem)));
                            false -> xaf_has_internal_sym_loop(Rem)
                        end
                    end
                end
            end
    end.

%% Check whether any item in a list references compiler-internal `__xa*` symbols.
xaf_items_have_internal_sym_p(Items) ->
    xaf_has_internal_sym_loop(xaf_push_item_nodes(Items, nil)).

%% Test whether any item in a list references a given symbol in evaluated position.
xaf_items_mention_sym(Items, Target) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case al_truthy(xaf_mentions_sym(xaf_item_node(al_car(Items)), Target)) of
            true -> true;
            false -> xaf_items_mention_sym(al_cdr(Items), Target)
        end
    end.

%% Check whether a node is an atom or simple quote that cannot have evaluation side effects.
xaf_pure_atom_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> true;
        false -> case (K =:= quote) of
            true -> (al_at(Nd, 1) =:= "'");
            false -> case ((K =:= list) andalso (xaf_list_head_low(Nd) =:= "quote")) of
                true -> true;
                false -> nil
            end
        end
    end.

%% Verify that all intermediate arguments in a nested call are pure atoms so unwrapping preserves evaluation order.
% -spec xaf_all_pure_atoms_p(list(list())) -> boolean().
xaf_all_pure_atoms_p(Items) ->
    xaf_all_p(Items, fun(It) -> xaf_pure_atom_p(xaf_item_node(It)) end).

%% Recognize pure constant literals (nil, t, numbers, strings, quoted atoms) safe to deduplicate in guards.
xaf_pure_literal_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= atom) of
        true -> Raw = al_at(Nd, 1),
        Low = al_at(Nd, 2),
        case (Low =:= "nil") of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case (Low =:= "t") of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case ((al_len(Raw) > 0) andalso (al_at(Raw, 0) =:= 34)) of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xaf_atom_is_num_p(Raw)
                        end
                end
        end;
        false -> case (K =:= quote) of
            true -> ((al_at(Nd, 1) =:= "'") andalso (al_at(xaf_item_node(al_at(Nd, 2)), 0) =:= atom));
            false -> case ((K =:= list) andalso
                (xaf_list_head_low(Nd) =:= "quote") andalso
                (xaf_list_len(al_at(Nd, 1)) =:= 2)) of
                true -> (al_at(xaf_item_node(al_car(al_cdr(al_at(Nd, 1)))), 0) =:= atom);
                false -> nil
            end
        end
    end.

%% Recursively compare two item lists for structural AST equality ignoring comments and spans.
xaf_node_struct_eq_list(Xs, Ys) ->
    case ((Xs =:= nil orelse Xs =:= []) andalso (Ys =:= nil orelse Ys =:= [])) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (Ys =:= nil orelse Ys =:= [])) of
            true -> nil;
            false -> case al_truthy(xaf_node_struct_eq(xaf_item_node(al_car(Xs)), xaf_item_node(al_car(Ys)))) of
                true -> xaf_node_struct_eq_list(al_cdr(Xs), al_cdr(Ys));
                false -> nil
            end
        end
    end.

%% Compare two CST nodes for canonical structural equality (using lowercased symbol keys and atom-kind parity).
xaf_node_struct_eq(A, B) ->
    Ka = al_at(A, 0),
    Kb = al_at(B, 0),
    case (not (Ka =:= Kb)) of
        true -> nil;
        false -> case (Ka =:= atom) of
            true -> ((xaf_is_sym_node(A) =:= xaf_is_sym_node(B)) andalso (al_at(A, 2) =:= al_at(B, 2)));
            false -> case (Ka =:= quote) of
                true -> case (al_at(A, 1) =:= al_at(B, 1)) of
                    true ->
                        xaf_node_struct_eq(xaf_item_node(al_at(A, 2)), xaf_item_node(al_at(B, 2)));
                    false -> nil
                end;
                false -> case ((Ka =:= list) orelse (Ka =:= vec)) of
                    true -> xaf_node_struct_eq_list(al_at(A, 1), al_at(B, 1));
                    false -> case (Ka =:= dot) of
                        true -> case al_truthy(xaf_node_struct_eq_list(al_at(A, 1), al_at(B, 1))) of
                            true ->
                                xaf_node_struct_eq(xaf_item_node(al_at(A, 2)), xaf_item_node(al_at(B, 2)));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Extract the bound variable name from either a plain `x` or typed `(x Type)` binding LHS.
xaf_bnd_lhs_sym(BndNd) ->
    case ((al_at(BndNd, 0) =:= list) andalso (xaf_list_len(al_at(BndNd, 1)) =:= 2)) of
        true ->
            Lhs = xaf_item_node(al_car(al_at(BndNd, 1))),
            case al_truthy(xaf_is_sym_node(Lhs)) of
                true -> al_at(Lhs, 2);
                false -> case ((al_at(Lhs, 0) =:= list) andalso
                    al_pairp(al_at(Lhs, 1)) andalso
                    al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Lhs, 1)))))) of
                    true -> al_at(xaf_item_node(al_car(al_at(Lhs, 1))), 2);
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Extract the bound variable name only when the binding LHS is an untyped plain symbol.
xaf_bnd_plain_sym(BndNd) ->
    case ((al_at(BndNd, 0) =:= list) andalso (xaf_list_len(al_at(BndNd, 1)) =:= 2)) of
        true ->
            Lhs = xaf_item_node(al_car(al_at(BndNd, 1))),
            case al_truthy(xaf_is_sym_node(Lhs)) of
                true -> al_at(Lhs, 2);
                false -> nil
            end;
        false -> nil
    end.

%% Return the RHS expression item of a two-element `(lhs rhs)` let-binding node.
xaf_bnd_rhs_item(BndNd) ->
    al_car(al_cdr(al_at(BndNd, 1))).

%% Verify that a let-binding node is a well-formed 2-element list with a recognizable LHS symbol.
xaf_bnd_valid_p(BndNd) ->
    ((al_at(BndNd, 0) =:= list) andalso
        (xaf_list_len(al_at(BndNd, 1)) =:= 2) andalso
        (not al_null(xaf_bnd_lhs_sym(BndNd)))).

%% Ensure every binding in a let/let* header is well-formed before attempting flattening.
% -spec xaf_all_bnds_valid_p(list(list())) -> boolean().
xaf_all_bnds_valid_p(Bitems) ->
    xaf_all_p(Bitems, fun(It) -> xaf_bnd_valid_p(xaf_item_node(It)) end).

%% Walk parallel `let` bindings checking that no RHS or typed-binder annotation mentions an earlier binder in the same header.
xaf_par_let_seq_safe_loop(Bitems, Seen, Bound) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> true;
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            Nm = xaf_bnd_lhs_sym(Bnd),
            Lhs = xaf_item_node(al_car(al_at(Bnd, 1))),
            LhsTys = case ((al_at(Lhs, 0) =:= list) andalso al_pairp(al_at(Lhs, 1))) of
                true -> al_cdr(al_at(Lhs, 1));
                false -> nil
            end,
            Rhs = xaf_item_node(xaf_bnd_rhs_item(Bnd)),
            case (al_truthy(xaf_mentions_any(Rhs, Seen)) orelse
                al_truthy(xaf_any_p(LhsTys, fun(It) -> xaf_mentions_any(xaf_item_node(It), Seen) end)) orelse
                ((al_len(Seen) > 0) andalso
                    (al_truthy(xaf_has_user_mac_call_p(Rhs, Bound)) orelse
                        al_truthy(xaf_items_have_user_mac_call_p(LhsTys, Bound))))) of
                true -> nil;
                false ->
                    xaf_par_let_seq_safe_loop(
                        al_cdr(Bitems),
                        case (Nm =:= nil orelse Nm =:= []) of
                            true -> Seen;
                            false -> al_put(Seen, Nm, true)
                        end,
                        Bound
                    )
            end
    end.

%% Decide whether a parallel `let` can be safely converted to sequential `let*` without changing scoping.
xaf_par_let_seq_safe_p(Bitems, Bound) ->
    case ((Bitems =:= nil orelse Bitems =:= []) orelse al_null(al_cdr(Bitems))) of
        true -> true;
        false -> xaf_par_let_seq_safe_loop(Bitems, #{}, Bound)
    end.

%% Distinguish effect capability markers (`!io`, `!fs`, `!ffi`, etc.) from linear/unique `!Type` annotations.
xaf_cap_sym_p(S) ->
    ((S =:= "!io") orelse
        (S =:= "!fs") orelse
        (S =:= "!fs-ro") orelse
        (S =:= "!fs-rw") orelse
        (S =:= "!net") orelse
        (S =:= "!exec") orelse
        (S =:= "!actors") orelse
        (S =:= "!jit") orelse
        (S =:= "!try") orelse
        (S =:= "!dyn") orelse
        (S =:= "!ffi") orelse
        (S =:= "!pure")).

%% Recognize built-in Alien type names and keywords so unresolved external types can be distinguished.
xaf_is_builtin_type_name_p(S) ->
    ((S =:= "any") orelse
        (S =:= "t") orelse
        (S =:= "nil") orelse
        (S =:= "_") orelse
        (S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "fixnum") orelse
        (S =:= "num") orelse
        (S =:= "number") orelse
        (S =:= "f64") orelse
        (S =:= "float") orelse
        (S =:= "bool") orelse
        (S =:= "boolean") orelse
        (S =:= "str") orelse
        (S =:= "string") orelse
        (S =:= "sym") orelse
        (S =:= "symbol") orelse
        (S =:= "slice") orelse
        (S =:= "bytes") orelse
        (S =:= "chan") orelse
        (S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec") orelse
        (S =:= "vec") orelse
        (S =:= "vector") orelse
        (S =:= "pvec") orelse
        (S =:= "map") orelse
        (S =:= "record") orelse
        (S =:= "pid") orelse
        (S =:= "pair") orelse
        (S =:= "list") orelse
        (S =:= "?") orelse
        (S =:= "or") orelse
        (S =:= "tuple") orelse
        (S =:= "future") orelse
        (S =:= "fn") orelse
        (S =:= "function") orelse
        (S =:= "values") orelse
        (S =:= "struct") orelse
        (S =:= "data") orelse
        (S =:= "type") orelse
        (S =:= "module") orelse
        (S =:= "import")).

%% Test whether a symbol string is a non-capability linear/unique `!Type` marker.
xaf_bang_type_sym_p(S) ->
    ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33) andalso (not al_truthy(xaf_cap_sym_p(S)))).

%% Push type-argument CST nodes onto the uniqueness-resolution worklist under the caller's scope.
xaf_push_type_items(Items, Tmap, Tps, TopP, Stk) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Stk;
        false ->
            xaf_push_type_items(
                al_cdr(Items),
                Tmap,
                Tps,
                TopP,
                al_cons(al_vec([xaf_item_node(al_car(Items)), Tmap, Tps, TopP]), Stk)
            )
    end.

%% Recognize nominal `struct`/`data` entries (0-arity or parameterized) in a scope type table.
xaf_nominal_entry_p(Ent) ->
    ((Ent =:= nominal) orelse (Ent =:= 'nominal-param')).

%% Recognize a singleton symbol literal type (`'ok` or `(quote ok)`).
xaf_is_singleton_type_p(Nd) ->
    K = al_at(Nd, 0),
    case (K =:= quote) of
        true -> case (al_at(Nd, 1) =:= "'") of
            true ->
                xaf_is_sym_node(xaf_item_node(al_at(Nd, 2)));
            false -> nil
        end;
        false -> case (K =:= list) of
            true -> Items = al_at(Nd, 1),
            case (is_list(Items) andalso Items =/= []) of
                true ->
                    case al_pairp(al_cdr(Items)) of
                        true ->
                            case al_null(al_cdr(al_cdr(Items))) of
                                true ->
                                    case (xaf_sym_low(xaf_item_node(al_car(Items))) =:= "quote") of
                                        true ->
                                            xaf_is_sym_node(xaf_item_node(al_car(al_cdr(Items))));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check whether any item in a union type arm list is a singleton symbol literal type.
% -spec xaf_items_have_singleton_type_p(list(list())) -> boolean().
xaf_items_have_singleton_type_p(Items) ->
    xaf_any_p(Items, fun(It) -> xaf_is_singleton_type_p(xaf_item_node(It)) end).

%% Recognize built-in non-parameterized atomic base types valid as refinement bases.
xaf_is_atomic_base_type_p(S) ->
    ((S =:= "i64") orelse
        (S =:= "int") orelse
        (S =:= "fixnum") orelse
        (S =:= "f64") orelse
        (S =:= "float") orelse
        (S =:= "num") orelse
        (S =:= "number") orelse
        (S =:= "str") orelse
        (S =:= "string") orelse
        (S =:= "bool") orelse
        (S =:= "boolean") orelse
        (S =:= "sym") orelse
        (S =:= "symbol") orelse
        (S =:= "bytes") orelse
        (S =:= "slice") orelse
        (S =:= "any")).

%% Recognize built-in parameterized type constructor heads (used to reject non-predicate type arguments).
xaf_is_type_ctor_head_p(S) ->
    ((S =:= "?") orelse
        (S =:= "list") orelse
        (S =:= "vec") orelse
        (S =:= "vector") orelse
        (S =:= "pvec") orelse
        (S =:= "map") orelse
        (S =:= "record") orelse
        (S =:= "!record") orelse
        (S =:= "pair") orelse
        (S =:= "tuple") orelse
        (S =:= "future") orelse
        (S =:= "fn") orelse
        (S =:= "function") orelse
        (S =:= "values") orelse
        (S =:= "pid") orelse
        (S =:= "chan") orelse
        (S =:= "f64-vec") orelse
        (S =:= "i64-vec") orelse
        (S =:= "f32-vec") orelse
        (S =:= "i32-vec") orelse
        (S =:= "u8-vec")).

%% Reject parameterized type constructors, keywords, and parameterized user types as refinement bases.
xaf_is_refinement_base_sym_p(S, Tmap) ->
    case (not (S =:= nil orelse S =:= [])) of
        true ->
            case (al_len(S) > 0) of
                true ->
                    case (not (al_at(S, 0) =:= 58)) of
                        true ->
                            case (not (al_at(S, 0) =:= 33)) of
                                true ->
                                    case (not (al_at(S, 0) =:= 38)) of
                                        true ->
                                            case (not ((S =:= "or") orelse
                                                (S =:= "+") orelse
                                                (S =:= "-") orelse
                                                (S =:= "*") orelse
                                                al_truthy(xaf_is_type_ctor_head_p(S)) orelse
                                                (S =:= "quote") orelse
                                                (S =:= "quasiquote") orelse
                                                (S =:= "unquote") orelse
                                                (S =:= "unquote-splicing") orelse
                                                (S =:= "struct") orelse
                                                (S =:= "defstruct") orelse
                                                (S =:= "data") orelse
                                                (S =:= "type") orelse
                                                (S =:= "module") orelse
                                                (S =:= "import") orelse
                                                (S =:= "trait") orelse
                                                (S =:= "impl") orelse
                                                (S =:= "->") orelse
                                                (S =:= "nil") orelse
                                                (S =:= "t") orelse
                                                (S =:= "_"))) of
                                                true ->
                                                    case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso maps:is_key(S, Tmap)) of
                                                        true ->
                                                            Ent = maps:get(S, Tmap, nil),
                                                            case (Ent =:= nominal) of
                                                                true -> true;
                                                                false -> case (Ent =:= 'nominal-param') of
                                                                    true -> nil;
                                                                    false -> (al_len(al_at(Ent, 0)) =:= 0)
                                                                end
                                                            end;
                                                        false -> true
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

%% Disambiguate a Wave-T12 refinement type `(Base b p1 p2 ...)`: length >= 3, allowed base symbol,
%% non-nil symbol binder, and all predicate elements are non-empty pair expressions; unknown imported
%% heads additionally require the binder to occur in the predicates and reject type-constructor arms.
xaf_is_refinement_type_p(Nd, Tmap) ->
    case (al_at(Nd, 0) =:= list) of
        true ->
            begin
                Items = al_at(Nd, 1),
                case (is_list(Items) andalso Items =/= []) of
                    true ->
                        case al_pairp(al_cdr(Items)) of
                            true ->
                                case al_pairp(al_cdr(al_cdr(Items))) of
                                    true ->
                                        begin
                                            Base = xaf_item_node(al_car(Items)),
                                            Binder = xaf_item_node(al_car(al_cdr(Items))),
                                            Preds = al_cdr(al_cdr(Items)),
                                            case al_truthy(xaf_is_sym_node(Base)) of
                                                true ->
                                                    begin
                                                        Bs = al_at(Base, 2),
                                                        case al_truthy(xaf_is_refinement_base_sym_p(Bs, Tmap)) of
                                                            true ->
                                                                case al_truthy(xaf_is_sym_node(Binder)) of
                                                                    true ->
                                                                        begin
                                                                            Bnm = al_at(Binder, 2),
                                                                            case (not (Bnm =:= "nil")) of
                                                                                true ->
                                                                                    case (not al_truthy(xaf_is_kw_sym_p(Binder))) of
                                                                                        true ->
                                                                                            case al_truthy(xaf_all_p(
                                                                                                Preds,
                                                                                                fun(It) -> Pnd = xaf_item_node(It),
                                                                                                    ((al_at(Pnd, 0) =:= list) andalso al_pairp(al_at(Pnd, 1))) end
                                                                                            )) of
                                                                                                true ->
                                                                                                    case xaf_is_atomic_base_type_p(Bs) of
                                                                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                        _ ->
                                                                                                            case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso maps:is_key(Bs, Tmap)) of
                                                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                                _ ->
                                                                                                                    case al_truthy(xaf_items_mention_sym(Preds, Bnm)) of
                                                                                                                        true ->
                                                                                                                            xaf_all_p(
                                                                                                                                Preds,
                                                                                                                                fun(It_1) -> Ph = xaf_list_head_low(xaf_item_node(It_1)),
                                                                                                                                    ((Ph =:= nil orelse Ph =:= []) orelse (not al_truthy(xaf_is_type_ctor_head_p(Ph)))) end
                                                                                                                            );
                                                                                                                        false -> nil
                                                                                                                    end
                                                                                                            end
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                        false -> nil
                                                                                    end;
                                                                                false -> nil
                                                                            end
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end
                                                    end;
                                                false -> nil
                                            end
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Check whether an untouched single-line CST node extends past the given column budget.
xaf_node_over_col_p(Nd, Src, Limit) ->
    St = xaf_node_start(Nd),
    case (St >= 0) of
        true ->
            case (not (Src =:= nil orelse Src =:= [])) of
                true ->
                    begin
                        En = xaf_node_end(Nd),
                        Col = xaf_node_col(Nd),
                        Nl = bytes_find_byte(Src, St, 10),
                        (((Nl < 0) orelse (Nl >= En)) andalso (al_wrap((Col + al_wrap((En - St)))) > Limit))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return true when a parameterized type alias body can expose a type argument at top-level position.
xaf_type_alias_arg_top_p(Ebody, Etps, Ntmap) ->
    case al_truthy(xaf_is_sym_node(Ebody)) of
        true -> maps:is_key(al_at(Ebody, 2), Etps);
        false -> case ((al_at(Ebody, 0) =:= list) andalso al_pairp(al_at(Ebody, 1))) of
            true -> Hd = xaf_item_node(al_car(al_at(Ebody, 1))),
            case (not al_truthy(xaf_is_sym_node(Hd))) of
                true -> nil;
                false ->
                    Hs = al_at(Hd, 2),
                    ((Hs =:= "or") orelse
                        ((not al_truthy(xaf_is_builtin_type_name_p(Hs))) andalso
                            (not ((not (Ntmap =:= nil orelse Ntmap =:= [])) andalso
                                al_truthy(xaf_nominal_entry_p(maps:get(Hs, Ntmap, nil)))))))
            end;
            false -> nil
        end
    end.

%% True when a `!`-prefixed type argument names an effect variable declared by a header in this file
%% (`(struct (Router !e) ...)`) rather than a linear/unique `!Type` ownership marker.
% -spec xaf_evar_sym_p(any(), any()) -> boolean().
xaf_evar_sym_p(S, Evars) ->
    ((not (Evars =:= nil orelse Evars =:= [])) andalso maps:is_key(S, Evars)).

%% Search a type annotation AST (resolving local and module-scoped `(type ...)` aliases safely
%% with cycle/DAG memoization) for any linear/unique `!Type` ownership marker.
xaf_node_has_bang_type_loop(Stk, AllTmaps, HasExtImp, Evars, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Stk),
            Rem = al_cdr(Stk),
            Nd = al_at(Fr, 0),
            Tmap = al_at(Fr, 1),
            Tps = al_at(Fr, 2),
            TopP = al_at(Fr, 3),
            K = al_at(Nd, 0),
            case al_truthy(xaf_is_sym_node(Nd)) of
                true -> S = al_at(Nd, 2),
                case al_truthy(xaf_bang_type_sym_p(S)) of
                    true -> case al_truthy(xaf_evar_sym_p(S, Evars)) of
                        true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                        false -> true
                    end;
                    false -> case ((not (Tps =:= nil orelse Tps =:= [])) andalso maps:is_key(S, Tps)) of
                        true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                        false -> case ((not (Tmap =:= nil orelse Tmap =:= [])) andalso maps:is_key(S, Tmap)) of
                            true -> Ent = maps:get(S, Tmap, nil),
                            case (al_truthy(xaf_nominal_entry_p(Ent)) orelse (al_len(al_at(Ent, 0)) > 0)) of
                                true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                                false ->
                                    Eowner = al_at(Ent, 2),
                                    Ckey = (al_str(al_len(Eowner)) ++ ":" ++ Eowner ++ ":" ++ al_at(Ent, 3)),
                                    case maps:is_key(Ckey, Seen) of
                                        true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                                        false ->
                                            Ntmap = case (AllTmaps =:= nil orelse AllTmaps =:= []) of
                                                true -> Tmap;
                                                false -> al_map_get_or(AllTmaps, Eowner, Tmap)
                                            end,
                                            xaf_node_has_bang_type_loop(
                                                al_cons(al_vec([al_at(Ent, 1), Ntmap, al_at(Ent, 0), TopP]), Rem),
                                                AllTmaps,
                                                HasExtImp,
                                                Evars,
                                                al_put(Seen, Ckey, true)
                                            )
                                    end
                            end;
                            false -> case (al_truthy(TopP) andalso
                                al_truthy(HasExtImp) andalso
                                (not al_truthy(xaf_is_builtin_type_name_p(S)))) of
                                true -> true;
                                false -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen)
                            end
                        end
                    end
                end;
                false -> case (K =:= list) of
                    true -> Items = al_at(Nd, 1),
                    case (Items =:= nil orelse Items =:= []) of
                        true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                        false ->
                            HdNd = xaf_item_node(al_car(Items)),
                            Args = al_cdr(Items),
                            case (not al_truthy(xaf_is_sym_node(HdNd))) of
                                true ->
                                    xaf_node_has_bang_type_loop(
                                        xaf_push_type_items(Items, Tmap, Tps, nil, Rem),
                                        AllTmaps,
                                        HasExtImp,
                                        Evars,
                                        Seen
                                    );
                                false ->
                                    Hs = al_at(HdNd, 2),
                                    case al_truthy(xaf_bang_type_sym_p(Hs)) of
                                        true -> true;
                                        false -> case ((Hs =:= "struct") orelse (Hs =:= "fn") orelse (Hs =:= "function") orelse (Hs =:= "quote")) of
                                            true -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen);
                                            false -> case al_truthy(xaf_is_refinement_type_p(Nd, Tmap)) of
                                                true -> xaf_node_has_bang_type_loop(
                                                    al_cons(al_vec([HdNd, Tmap, Tps, TopP]), Rem),
                                                    AllTmaps,
                                                    HasExtImp,
                                                    Evars,
                                                    Seen
                                                );
                                                false -> case ((not ((not (Tps =:= nil orelse Tps =:= [])) andalso maps:is_key(Hs, Tps))) andalso
                                                    (not (Tmap =:= nil orelse Tmap =:= [])) andalso
                                                    maps:is_key(Hs, Tmap)) of
                                                    true -> Ent_1 = maps:get(Hs, Tmap, nil),
                                                    case al_truthy(xaf_nominal_entry_p(Ent_1)) of
                                                        true ->
                                                            xaf_node_has_bang_type_loop(
                                                                xaf_push_type_items(Args, Tmap, Tps, nil, Rem),
                                                                AllTmaps,
                                                                HasExtImp,
                                                                Evars,
                                                                Seen
                                                            );
                                                        false ->
                                                            Etps = al_at(Ent_1, 0),
                                                            Ebody = al_at(Ent_1, 1),
                                                            Eowner_1 = al_at(Ent_1, 2),
                                                            Ntmap_1 = case (AllTmaps =:= nil orelse AllTmaps =:= []) of
                                                                true -> Tmap;
                                                                false -> al_map_get_or(AllTmaps, Eowner_1, Tmap)
                                                            end,
                                                            ArgTop = case al_truthy(TopP) of true -> xaf_type_alias_arg_top_p(Ebody, Etps, Ntmap_1); false -> nil end,
                                                            Rem1 = xaf_push_type_items(Args, Tmap, Tps, ArgTop, Rem),
                                                            Ckey_1 = (al_str(al_len(Eowner_1)) ++ ":" ++ Eowner_1 ++ ":" ++ al_at(Ent_1, 3)),
                                                            case maps:is_key(Ckey_1, Seen) of
                                                                true -> xaf_node_has_bang_type_loop(Rem1, AllTmaps, HasExtImp, Evars, Seen);
                                                                false ->
                                                                    xaf_node_has_bang_type_loop(
                                                                        al_cons(al_vec([Ebody, Ntmap_1, Etps, TopP]), Rem1),
                                                                        AllTmaps,
                                                                        HasExtImp,
                                                                        Evars,
                                                                        al_put(Seen, Ckey_1, true)
                                                                    )
                                                            end
                                                    end;
                                                    false -> case (al_truthy(TopP) andalso
                                                        al_truthy(HasExtImp) andalso
                                                        (not ((not (Tps =:= nil orelse Tps =:= [])) andalso maps:is_key(Hs, Tps))) andalso
                                                        (not al_truthy(xaf_is_builtin_type_name_p(Hs)))) of
                                                        true -> true;
                                                        false -> xaf_node_has_bang_type_loop(
                                                            xaf_push_type_items(
                                                                Args,
                                                                Tmap,
                                                                Tps,
                                                                case (Hs =:= "or") of
                                                                    true -> TopP;
                                                                    false -> nil
                                                                end,
                                                                Rem
                                                            ),
                                                            AllTmaps,
                                                            HasExtImp,
                                                            Evars,
                                                            Seen
                                                        )
                                                    end
                                                end
                                            end
                                        end
                                    end
                            end
                    end;
                    false -> xaf_node_has_bang_type_loop(Rem, AllTmaps, HasExtImp, Evars, Seen)
                end
            end
    end.

%% Walk the CST list spines to find uniqueness annotations or imports without a work cell per token.
% local
% -spec xaf_items_have_uq_or_imp_loop(list(list()), list(list(list()))) -> boolean().
xaf_items_have_uq_or_imp_loop(Items, Stack) ->
    case (Items =:= nil orelse Items =:= []) of
        true ->
            case (is_list(Stack) andalso Stack =/= []) of
                true ->
                    xaf_items_have_uq_or_imp_loop(al_car(Stack), al_cdr(Stack));
                false -> nil
            end;
        false ->
            Nd = xaf_item_node(al_car(Items)),
            Rest = al_cdr(Items),
            Kind = al_at(Nd, 0),
            case (Kind =:= list) of
                true -> Children = al_at(Nd, 1),
                case (Children =:= nil orelse Children =:= []) of
                    true -> xaf_items_have_uq_or_imp_loop(Rest, Stack);
                    false -> case (xaf_sym_low(xaf_item_node(al_car(Children))) =:= "import") of
                        true -> true;
                        false -> xaf_items_have_uq_or_imp_loop(
                            Children,
                            case (Rest =:= nil orelse Rest =:= []) of
                                true -> Stack;
                                false -> al_cons(Rest, Stack)
                            end
                        )
                    end
                end;
                false -> case ((Kind =:= atom) andalso
                    al_truthy(al_at(Nd, 6)) andalso
                    al_truthy(begin
                        Name = al_at(Nd, 2),
                        ((al_len(Name) > 1) andalso
                            (al_at(Name, 0) =:= 33) andalso
                            (not al_truthy(xaf_cap_sym_p(Name))))
                    end)) of
                    true -> true;
                    false -> xaf_items_have_uq_or_imp_loop(Rest, Stack)
                end
            end
    end.

%% Check whether a typed binding or parameter carries (directly or via `(type ...)` aliases) a unique `!Type` annotation.
xaf_lhs_is_uniq_p(LhsNd, Bmap) ->
    case (al_at(LhsNd, 0) =:= list) of
        true ->
            case al_pairp(al_at(LhsNd, 1)) of
                true ->
                    case al_pairp(al_cdr(al_at(LhsNd, 1))) of
                        true ->
                            begin
                                Tmap = case (Bmap =:= nil orelse Bmap =:= []) of
                                    true -> nil;
                                    false -> maps:get("__xaf_types__", Bmap, nil)
                                end,
                                AllTmaps = case (Bmap =:= nil orelse Bmap =:= []) of
                                    true -> nil;
                                    false -> maps:get("__xaf_mtypes__", Bmap, nil)
                                end,
                                FnTps = case (Bmap =:= nil orelse Bmap =:= []) of
                                    true -> nil;
                                    false -> maps:get("__xaf_fn_tparams__", Bmap, nil)
                                end,
                                Evars = case (Bmap =:= nil orelse Bmap =:= []) of
                                    true -> nil;
                                    false -> maps:get("__xaf_evars__", Bmap, nil)
                                end,
                                HasExt = ((not (Bmap =:= nil orelse Bmap =:= [])) andalso
                                    (not al_null(al_map_get_or(Bmap, '__xaf_ext_imp__', nil)))),
                                xaf_node_has_bang_type_loop(
                                    [al_vec([xaf_item_node(al_car(al_cdr(al_at(LhsNd, 1)))), Tmap, FnTps, true])],
                                    AllTmaps,
                                    HasExt,
                                    Evars,
                                    #{}
                                )
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Record function/lambda/bind parameter names (tagging unique `!Type` and Wave-T18 `&` borrow params like unique ones,
%% so no `->>` fold threads through them, and skipping `&rest`) in the lexical scope map.
xaf_bind_params_map(Pitems, Bmap) ->
    case (Pitems =:= nil orelse Pitems =:= []) of
        true -> Bmap;
        false ->
            Pn = xaf_item_node(al_car(Pitems)),
            case al_truthy(xaf_is_sym_node(Pn)) of
                true -> S = al_at(Pn, 2),
                xaf_bind_params_map(
                    al_cdr(Pitems),
                    case (S =:= "&rest") of
                        true -> Bmap;
                        false -> al_put(Bmap, S, true)
                    end
                );
                false -> case ((al_at(Pn, 0) =:= list) andalso
                    al_pairp(al_at(Pn, 1)) andalso
                    al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Pn, 1)))))) of
                    true -> Nm = al_at(xaf_item_node(al_car(al_at(Pn, 1))), 2),
                    case (Nm =:= "&rest") of
                        true -> xaf_bind_params_map(al_cdr(Pitems), Bmap);
                        false ->
                            Tag = case (al_truthy(xaf_lhs_is_uniq_p(Pn, Bmap)) orelse al_truthy(xaf_t18c_bor_param_p(Pn))) of
                                true -> uniq;
                                false -> true
                            end,
                            xaf_bind_params_map(al_cdr(Pitems), al_put(Bmap, Nm, Tag))
                    end;
                    false -> xaf_bind_params_map(al_cdr(Pitems), Bmap)
                end
            end
    end.

%% Record let-binding LHS names (tagging unique `!Type` bindings) in the lexical scope map.
xaf_bind_let_bnds_map(Bitems, Bmap) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> Bmap;
        false ->
            Bnd = xaf_item_node(al_car(Bitems)),
            Nm = xaf_bnd_lhs_sym(Bnd),
            case (Nm =:= nil orelse Nm =:= []) of
                true -> xaf_bind_let_bnds_map(al_cdr(Bitems), Bmap);
                false ->
                    LhsNd = xaf_item_node(al_car(al_at(Bnd, 1))),
                    Tag = case al_truthy(xaf_lhs_is_uniq_p(LhsNd, Bmap)) of
                        true -> uniq;
                        false -> true
                    end,
                    xaf_bind_let_bnds_map(al_cdr(Bitems), al_put(Bmap, Nm, Tag))
            end
    end.

%% Record let-binding LHS names as shadowed in the lexical scope map.
xaf_bind_bnds_map(Bitems, Bmap) ->
    case (Bitems =:= nil orelse Bitems =:= []) of
        true -> Bmap;
        false ->
            Nm = xaf_bnd_lhs_sym(xaf_item_node(al_car(Bitems))),
            xaf_bind_bnds_map(
                al_cdr(Bitems),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> Bmap;
                    false -> al_put(Bmap, Nm, true)
                end
            )
    end.

%% Filter blank-line entries out of trivia lists, retaining only actual comment entries.
xaf_strip_blank_triv(Triv, Acc) ->
    case (Triv =:= nil orelse Triv =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Triv)) =:= cmt) of
            true -> xaf_strip_blank_triv(al_cdr(Triv), al_cons(al_car(Triv), Acc));
            false -> xaf_strip_blank_triv(al_cdr(Triv), Acc)
        end
    end.

%% Attach relocated comments to the front of a CST item's leading trivia so comments survive rewrites.
xaf_prepend_triv_to_item(Extra, It) ->
    case (Extra =:= nil orelse Extra =:= []) of
        true -> It;
        false -> xaf_mk_item(xaf_append(Extra, xaf_item_triv(It)), xaf_item_node(It), xaf_item_eol(It))
    end.

%% Collect both leading and EOL comments from an absorbed wrapper item for lossless relocation.
xaf_item_extra_cmts(It) ->
    Lead = xaf_strip_blank_triv(xaf_item_triv(It), nil),
    Eol = xaf_item_eol(It),
    case (al_len(Eol) > 0) of
        true -> xaf_append(Lead, [al_cons(cmt, Eol)]);
        false -> Lead
    end.

%% Create a synthetic symbol CST item with no trivia for newly synthesized form heads.
xaf_mk_sym_item(Name) ->
    xaf_mk_item(nil, al_vec([atom, Name, string:lowercase(Name), -1, -1, -1, true]), "").

%% Create a synthetic list CST node (start=-1) that will be formatted by the emitter.
xaf_mk_list_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1]).

%% Create a synthetic type-position singleton `(or ...)` list node tagged for 88-column layout.
xaf_mk_type_or_node(Items, Trail) ->
    al_vec([list, Items, Trail, -1, -1, -1, 'type-or']).

%% Split a non-empty list into its leading prefix elements and its final element.
% -spec xaf_split_last_loop(list(A), list(A)) -> any().
xaf_split_last_loop(Xs, Acc) ->
    case al_null(al_cdr(Xs)) of
        true -> {values, lists:reverse(Acc), al_car(Xs)};
        false -> xaf_split_last_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Check whether a CST item carries any leading or end-of-line comments.
% -spec xaf_item_has_cmts_p(list()) -> boolean().
xaf_item_has_cmts_p(It) ->
    ((not al_null(xaf_strip_blank_triv(xaf_item_triv(It), nil))) orelse
        (al_len(xaf_item_eol(It)) > 0)).

%% Check whether any item in a list carries comments that would be lost or reordered by a rewrite.
% -spec xaf_items_have_cmts_p(list(list())) -> boolean().
xaf_items_have_cmts_p(Items) ->
    xaf_any_p(Items, fun xaf_item_has_cmts_p/1).

%% Match call (fn a1 ... ak target) or nested pure-arg (fn1 a... (fn2 b... target))
%% where target does not occur in intermediate args and comments will not be dropped/reordered.
%% Returns (values t step-pairs-list) in execution order, or (values nil nil).
xaf_match_thread_step(Nd, Target, AllowUnwrap, Bound) ->
    case ((not (al_at(Nd, 0) =:= list)) orelse (not al_null(xaf_strip_blank_triv(al_at(Nd, 2), nil)))) of
        true -> {values, nil, nil};
        false ->
            Items = al_at(Nd, 1),
            case ((Items =:= nil orelse Items =:= []) orelse al_null(al_cdr(Items))) of
                true -> {values, nil, nil};
                false ->
                    HdIt = al_car(Items),
                    HdNd = xaf_item_node(HdIt),
                    Hn = xaf_sym_low(HdNd),
                    case ((Hn =:= nil orelse Hn =:= []) orelse
                        (Hn =:= Target) orelse
                        al_truthy(xaf_thread_bad_head_p(Hn)) orelse
                        al_truthy(xaf_is_user_mac_p(Hn, Bound)) orelse
                        al_truthy(xaf_has_kw_arg_p(al_cdr(Items))) orelse
                        al_truthy(xaf_item_has_cmts_p(HdIt))) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Mid, LastIt} = xaf_split_last_loop(al_cdr(Items), nil),
                            LastNd = xaf_item_node(LastIt),
                            case (al_truthy(xaf_items_mention_sym(Mid, Target)) orelse
                                al_truthy(xaf_items_have_user_mac_call_p(Mid, Bound)) orelse
                                al_truthy(xaf_item_has_cmts_p(LastIt))) of
                                true -> {values, nil, nil};
                                false -> case (al_truthy(xaf_is_sym_node(LastNd)) andalso (al_at(LastNd, 2) =:= Target)) of
                                    true -> StepNd = case (Mid =:= nil orelse Mid =:= []) of
                                        true -> HdNd;
                                        false -> xaf_mk_list_node(al_cons(xaf_mk_item(nil, HdNd, ""), Mid), nil)
                                    end,
                                    {values, true, [al_cons(nil, StepNd)]};
                                    false -> case (al_truthy(AllowUnwrap) andalso
                                        (not (Hn =:= "f64-vec-axpy")) andalso
                                        (al_at(LastNd, 0) =:= list) andalso
                                        al_truthy(xaf_all_pure_atoms_p(Mid)) andalso
                                        (not al_truthy(xaf_items_have_cmts_p(Mid)))) of
                                        true -> {values, Ok, InnerPairs} = xaf_match_thread_step(LastNd, Target, AllowUnwrap, Bound),
                                        case (Ok =:= nil orelse Ok =:= []) of
                                            true -> {values, nil, nil};
                                            false ->
                                                StepNd_1 = case (Mid =:= nil orelse Mid =:= []) of
                                                    true -> HdNd;
                                                    false -> xaf_mk_list_node(al_cons(xaf_mk_item(nil, HdNd, ""), Mid), nil)
                                                end,
                                                {values, true, xaf_append(InnerPairs, [al_cons(nil, StepNd_1)])}
                                        end;
                                        false -> {values, nil, nil}
                                    end
                                end
                            end
                    end
            end
    end.

%% Convert matched thread-step nodes into CST items, attaching absorbed leading and EOL comments.
xaf_pairs_to_step_items(Pairs, LeadCmts, TailEol, Firstp, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Pairs),
            Extra = al_car(P),
            Nd = al_cdr(P),
            Triv = case al_truthy(Firstp) of
                true -> xaf_append(LeadCmts, Extra);
                false -> Extra
            end,
            Eol = case al_null(al_cdr(Pairs)) of
                true -> TailEol;
                false -> ""
            end,
            It = xaf_mk_item(Triv, Nd, Eol),
            xaf_pairs_to_step_items(al_cdr(Pairs), LeadCmts, TailEol, nil, al_cons(It, Acc))
    end.

%% Walk bindings backwards from body to find longest sound thread-last suffix.
%% rbitems: reversed list of binding items (b_N, b_{N-1}, ...)
%% cur-step-items: accumulated step items (in forward order)
%% absorbed: number of bindings absorbed so far
%% Returns (values prefix-bitems-rev init-item steps-items absorbed-cnt)
xaf_thread_suffix_loop(Rbitems, CurVar, CurStepItems, Absorbed, AllowUnwrap, Bound) ->
    case (Rbitems =:= nil orelse Rbitems =:= []) of
        true -> {values, nil, nil, CurStepItems, Absorbed};
        false ->
            Bi = al_car(Rbitems),
            Bnd = xaf_item_node(Bi),
            Vnm = xaf_bnd_plain_sym(Bnd),
            case ((Vnm =:= nil orelse Vnm =:= []) orelse (not (Vnm =:= CurVar))) of
                true -> {values, Rbitems, nil, CurStepItems, Absorbed};
                false ->
                    LhsIt = al_car(al_at(Bnd, 1)),
                    RhsIt = xaf_bnd_rhs_item(Bnd),
                    RhsNd = xaf_item_node(RhsIt),
                    RemRb = al_cdr(Rbitems),
                    BPre = xaf_append(xaf_strip_blank_triv(xaf_item_triv(Bi), nil), xaf_item_extra_cmts(LhsIt)),
                    BPost = xaf_append(
                        xaf_strip_blank_triv(al_at(Bnd, 2), nil),
                        case (al_len(xaf_item_eol(Bi)) > 0) of
                            true -> [al_cons(cmt, xaf_item_eol(Bi))];
                            false -> nil
                        end
                    ),
                    StepsPost = case ((is_list(CurStepItems) andalso CurStepItems =/= []) andalso
                        (not (BPost =:= nil orelse BPost =:= []))) of
                        true -> al_cons(xaf_prepend_triv_to_item(BPost, al_car(CurStepItems)), al_cdr(CurStepItems));
                        false -> CurStepItems
                    end,
                    case (RemRb =:= nil orelse RemRb =:= []) of
                        true -> {values, nil, xaf_prepend_triv_to_item(BPre, RhsIt), StepsPost, al_wrap((Absorbed + 1))};
                        false ->
                            PrevBnd = xaf_item_node(al_car(RemRb)),
                            PrevVar = xaf_bnd_plain_sym(PrevBnd),
                            case (PrevVar =:= nil orelse PrevVar =:= []) of
                                true -> {values, RemRb, xaf_prepend_triv_to_item(BPre, RhsIt), StepsPost, al_wrap((Absorbed + 1))};
                                false ->
                                    {values, Ok, StPairs} = xaf_match_thread_step(RhsNd, PrevVar, AllowUnwrap, Bound),
                                    case ((Ok =:= nil orelse Ok =:= []) orelse
                                        ((not (PrevVar =:= CurVar)) andalso
                                            (al_truthy(xaf_items_mention_sym(StepsPost, PrevVar)) orelse
                                                al_truthy(xaf_items_have_user_mac_call_p(StepsPost, Bound))))) of
                                        true -> {values, RemRb, xaf_prepend_triv_to_item(BPre, RhsIt), StepsPost, al_wrap((Absorbed + 1))};
                                        false ->
                                            Lead = xaf_append(BPre, xaf_strip_blank_triv(xaf_item_triv(RhsIt), nil)),
                                            NewIts = xaf_pairs_to_step_items(StPairs, Lead, xaf_item_eol(RhsIt), true, nil),
                                            xaf_thread_suffix_loop(
                                                RemRb,
                                                PrevVar,
                                                xaf_append(NewIts, StepsPost),
                                                al_wrap((Absorbed + 1)),
                                                AllowUnwrap,
                                                Bound
                                            )
                                    end
                            end
                    end
            end
    end.

%% Return the peelable leaf symbol key if an initial call peels safely to a non-unique symbol
%% without reordering side effects, borrows, or comments; otherwise nil.
xaf_peel_leaf_safe_sym(Nd, Bound) ->
    case al_truthy(xaf_is_sym_node(Nd)) of
        true -> S = al_at(Nd, 2),
        case (maps:get(S, Bound, nil) =:= uniq) of
            true -> nil;
            false -> S
        end;
        false -> case ((al_at(Nd, 0) =:= list) andalso
            al_null(xaf_strip_blank_triv(al_at(Nd, 2), nil)) andalso
            al_pairp(al_at(Nd, 1)) andalso
            al_pairp(al_cdr(al_at(Nd, 1)))) of
            true -> Items = al_at(Nd, 1),
            HdIt = al_car(Items),
            Hn = xaf_sym_low(xaf_item_node(HdIt)),
            case ((Hn =:= nil orelse Hn =:= []) orelse
                (Hn =:= "f64-vec-axpy") orelse
                al_truthy(xaf_thread_bad_head_p(Hn)) orelse
                al_truthy(xaf_is_user_mac_p(Hn, Bound)) orelse
                al_truthy(xaf_has_kw_arg_p(al_cdr(Items))) orelse
                al_truthy(xaf_item_has_cmts_p(HdIt))) of
                true -> nil;
                false ->
                    {values, Mid, LastIt} = xaf_split_last_loop(al_cdr(Items), nil),
                    case (al_truthy(xaf_all_pure_atoms_p(Mid)) andalso
                        (not al_truthy(xaf_items_have_cmts_p(Mid))) andalso
                        (not al_truthy(xaf_item_has_cmts_p(LastIt)))) of
                        true ->
                            Leaf = xaf_peel_leaf_safe_sym(xaf_item_node(LastIt), Bound),
                            case ((not (Leaf =:= nil orelse Leaf =:= [])) andalso
                                (not al_truthy(xaf_items_mention_sym(Mid, Leaf)))) of
                                true -> Leaf;
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% Optionally peel init-item = (fn a1 ... ak init0) -> init0 + (fn a1 ... ak)
%% recursively while evaluation order, borrow/consume order, comment order, and !T uniqueness are preserved.
xaf_maybe_peel_init(InitIt, Steps, Bound, AllowNested) ->
    Nd = xaf_item_node(InitIt),
    case ((not (al_at(Nd, 0) =:= list)) orelse (not al_null(xaf_strip_blank_triv(al_at(Nd, 2), nil)))) of
        true -> {values, InitIt, Steps};
        false ->
            Items = al_at(Nd, 1),
            case ((Items =:= nil orelse Items =:= []) orelse al_null(al_cdr(Items))) of
                true -> {values, InitIt, Steps};
                false ->
                    HdIt = al_car(Items),
                    HdNd = xaf_item_node(HdIt),
                    Hn = xaf_sym_low(HdNd),
                    case ((Hn =:= nil orelse Hn =:= []) orelse
                        (Hn =:= "f64-vec-axpy") orelse
                        al_truthy(xaf_thread_bad_head_p(Hn)) orelse
                        al_truthy(xaf_is_user_mac_p(Hn, Bound)) orelse
                        al_truthy(xaf_has_kw_arg_p(al_cdr(Items))) orelse
                        al_truthy(xaf_item_has_cmts_p(HdIt))) of
                        true -> {values, InitIt, Steps};
                        false ->
                            {values, Mid, LastIt} = xaf_split_last_loop(al_cdr(Items), nil),
                            LastNd = xaf_item_node(LastIt),
                            OkSym = case al_truthy(xaf_is_sym_node(LastNd)) of
                                true ->
                                    ((not (maps:get(al_at(LastNd, 2), Bound, nil) =:= uniq)) andalso
                                        (not al_truthy(xaf_items_mention_sym(Mid, al_at(LastNd, 2)))) andalso
                                        (not al_truthy(xaf_items_have_user_mac_call_p(Mid, Bound))));
                                false -> nil
                            end,
                            NestLeaf = case (al_truthy(AllowNested) andalso
                                (al_at(LastNd, 0) =:= list) andalso
                                al_truthy(xaf_all_pure_atoms_p(Mid))) of
                                true -> xaf_peel_leaf_safe_sym(LastNd, Bound);
                                false -> nil
                            end,
                            OkNest = ((not (NestLeaf =:= nil orelse NestLeaf =:= [])) andalso
                                (not al_truthy(xaf_items_mention_sym(Mid, NestLeaf)))),
                            case ((al_truthy(OkSym) orelse al_truthy(OkNest)) andalso
                                (not al_truthy(xaf_item_has_cmts_p(LastIt))) andalso
                                (not al_truthy(xaf_items_have_cmts_p(Mid)))) of
                                true ->
                                    InitCmts = xaf_strip_blank_triv(xaf_item_triv(InitIt), nil),
                                    StNd = case (Mid =:= nil orelse Mid =:= []) of
                                        true -> HdNd;
                                        false -> xaf_mk_list_node(al_cons(xaf_mk_item(nil, HdNd, ""), Mid), nil)
                                    end,
                                    StIt = xaf_mk_item(nil, StNd, xaf_item_eol(InitIt)),
                                    NewInit = xaf_mk_item(InitCmts, LastNd, ""),
                                    xaf_maybe_peel_init(NewInit, al_cons(StIt, Steps), Bound, AllowNested);
                                false -> {values, InitIt, Steps}
                            end
                    end
            end
    end.

%% Match body against last-var: either a normal call (fn ... last-var) OR an existing (->> init s1 ...)
%% where init is last-var (or matches last-var) and last-var does not occur in s1...
xaf_match_thread_body(BodyIt, LastVar, AllowUnwrap, Bound) ->
    Bnd = xaf_item_node(BodyIt),
    case ((xaf_list_head_low(Bnd) =:= "->>") andalso
        al_pairp(al_cdr(al_at(Bnd, 1))) andalso
        (not al_truthy(xaf_item_has_cmts_p(al_car(al_at(Bnd, 1)))))) of
        true ->
            Args = al_cdr(al_at(Bnd, 1)),
            InitIt = al_car(Args),
            InitNd = xaf_item_node(InitIt),
            Steps = al_cdr(Args),
            Blead = xaf_strip_blank_triv(xaf_item_triv(BodyIt), nil),
            Beol = case (al_len(xaf_item_eol(BodyIt)) > 0) of
                true -> [al_cons(cmt, xaf_item_eol(BodyIt))];
                false -> nil
            end,
            Btr = xaf_append(xaf_strip_blank_triv(al_at(Bnd, 2), nil), Beol),
            case (al_truthy(xaf_items_mention_sym(Steps, LastVar)) orelse
                al_truthy(xaf_items_have_user_mac_call_p(Steps, Bound))) of
                true -> {values, nil, nil, nil};
                false -> case (al_truthy(xaf_is_sym_node(InitNd)) andalso
                    (al_at(InitNd, 2) =:= LastVar) andalso
                    (is_list(Steps) andalso Steps =/= [])) of
                    true -> Icmts = xaf_append(Blead, xaf_item_extra_cmts(InitIt)),
                    Steps2 = al_cons(xaf_prepend_triv_to_item(Icmts, al_car(Steps)), al_cdr(Steps)),
                    {values, true, Steps2, Btr};
                    false -> {values, Ok, Bpairs} = xaf_match_thread_step(InitNd, LastVar, AllowUnwrap, Bound),
                    case (Ok =:= nil orelse Ok =:= []) of
                        true -> {values, nil, nil, nil};
                        false ->
                            Ilead = xaf_append(Blead, xaf_strip_blank_triv(xaf_item_triv(InitIt), nil)),
                            Psteps = xaf_pairs_to_step_items(Bpairs, Ilead, xaf_item_eol(InitIt), true, nil),
                            {values, true, xaf_append(Psteps, Steps), Btr}
                    end
                end
            end;
        false ->
            {values, Ok_1, Bpairs_1} = xaf_match_thread_step(Bnd, LastVar, AllowUnwrap, Bound),
            case (Ok_1 =:= nil orelse Ok_1 =:= []) of
                true -> {values, nil, nil, nil};
                false ->
                    Blead_1 = xaf_strip_blank_triv(xaf_item_triv(BodyIt), nil),
                    FirstSteps = xaf_pairs_to_step_items(Bpairs_1, Blead_1, xaf_item_eol(BodyIt), true, nil),
                    {values, true, FirstSteps, nil}
            end
    end.

%% Try turning suffix of (let* bnds-it body-it) into (->> ...)
%% Requires >= 2 chained bindings (i.e. >= 3 expressions) so trivial 1-let stays readable.
xaf_try_thread_letstar(HdIt, BndsIt, BodyIt, Trail, Bound) ->
    case maps:is_key("->>", Bound) of
        true -> {values, nil, nil};
        false ->
            BndsNd = xaf_item_node(BndsIt),
            Bitems = al_at(BndsNd, 1),
            AllowUnwrap = al_null(maps:get("__xaf_uq_file__", Bound, nil)),
            case ((Bitems =:= nil orelse Bitems =:= []) orelse al_null(al_cdr(Bitems))) of
                true -> {values, nil, nil};
                false ->
                    Rbitems = lists:reverse(Bitems),
                    LastBnd = xaf_item_node(al_car(Rbitems)),
                    LastVar = xaf_bnd_plain_sym(LastBnd),
                    case (LastVar =:= nil orelse LastVar =:= []) of
                        true -> {values, nil, nil};
                        false ->
                            {values, Ok, FirstSteps0, Btrail} = xaf_match_thread_body(BodyIt, LastVar, AllowUnwrap, Bound),
                            case (Ok =:= nil orelse Ok =:= []) of
                                true -> {values, nil, nil};
                                false ->
                                    BAfter = xaf_append(
                                        xaf_strip_blank_triv(al_at(BndsNd, 2), nil),
                                        case (al_len(xaf_item_eol(BndsIt)) > 0) of
                                            true -> [al_cons(cmt, xaf_item_eol(BndsIt))];
                                            false -> nil
                                        end
                                    ),
                                    FirstSteps = case ((is_list(FirstSteps0) andalso FirstSteps0 =/= []) andalso
                                        (not (BAfter =:= nil orelse BAfter =:= []))) of
                                        true -> al_cons(xaf_prepend_triv_to_item(BAfter, al_car(FirstSteps0)), al_cdr(FirstSteps0));
                                        false -> FirstSteps0
                                    end,
                                    {values, RemRb, InitIt, Steps, Absorbed} = xaf_thread_suffix_loop(Rbitems, LastVar, FirstSteps, 0, AllowUnwrap, Bound),
                                    case (Absorbed < 2) of
                                        true -> {values, nil, nil};
                                        false ->
                                            HdCmts = xaf_append(xaf_item_extra_cmts(HdIt), xaf_strip_blank_triv(xaf_item_triv(BndsIt), nil)),
                                            Pfx = lists:reverse(RemRb),
                                            InitBound = xaf_bind_let_bnds_map(Pfx, Bound),
                                            case (maps:is_key("->>", InitBound) orelse
                                                ((not (Pfx =:= nil orelse Pfx =:= [])) andalso
                                                    (not al_null(al_cdr(Pfx))) andalso
                                                    maps:is_key("let*", Bound))) of
                                                true -> {values, nil, nil};
                                                false ->
                                                    {values, Init2, Steps2} = xaf_maybe_peel_init(InitIt, Steps, InitBound, AllowUnwrap),
                                                    Init3 = case ((Pfx =:= nil orelse Pfx =:= []) andalso (not (HdCmts =:= nil orelse HdCmts =:= []))) of
                                                        true -> xaf_prepend_triv_to_item(HdCmts, Init2);
                                                        false -> Init2
                                                    end,
                                                    ThNd = xaf_mk_list_node([xaf_mk_sym_item("->>") | al_cons(Init3, Steps2)], xaf_append(Btrail, Trail)),
                                                    case (Pfx =:= nil orelse Pfx =:= []) of
                                                        true -> {values, true, ThNd};
                                                        false ->
                                                            HdSym = case al_null(al_cdr(Pfx)) of
                                                                true -> "let";
                                                                false -> "let*"
                                                            end,
                                                            Pfx2 = case (HdCmts =:= nil orelse HdCmts =:= []) of
                                                                true -> Pfx;
                                                                false -> al_cons(xaf_prepend_triv_to_item(HdCmts, al_car(Pfx)), al_cdr(Pfx))
                                                            end,
                                                            {values, true, xaf_mk_list_node(
    [
        xaf_mk_sym_item(HdSym),
        xaf_mk_item(nil, xaf_mk_list_node(Pfx2, nil), ""),
        xaf_mk_item(nil, ThNd, "")
    ],
    nil
)}
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Push CST item child nodes at `depth` onto the explicit depth-check worklist.
% local
% -spec xaf_depth_push_items(list(list()), integer(), list({any(), any()})) -> list({any(), any()}).
xaf_depth_push_items(Items, Depth, Stk) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Stk;
        false ->
            xaf_depth_push_items(
                al_cdr(Items),
                Depth,
                al_cons(al_cons(xaf_item_node(al_car(Items)), Depth), Stk)
            )
    end.

%% Explicit-stack O(1)-call-stack check returning true when any CST list, vec, dot, or quote nests deeper than `limit`.
% local
% -spec xaf_depth_gt_loop(list({any(), any()}), integer()) -> boolean().
xaf_depth_gt_loop(Stk, Limit) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Fr = al_car(Stk),
            Nd = al_car(Fr),
            D = al_cdr(Fr),
            Rem = al_cdr(Stk),
            K = al_at(Nd, 0),
            case (D > Limit) of
                true -> true;
                false -> case ((K =:= list) orelse (K =:= vec)) of
                    true -> xaf_depth_gt_loop(xaf_depth_push_items(al_at(Nd, 1), al_wrap((D + 1)), Rem), Limit);
                    false -> case (K =:= dot) of
                        true -> xaf_depth_gt_loop(
                            al_cons(al_cons(xaf_item_node(al_at(Nd, 2)), al_wrap((D + 1))), xaf_depth_push_items(al_at(Nd, 1), al_wrap((D + 1)), Rem)),
                            Limit
                        );
                        false -> case (K =:= quote) of
                            true -> xaf_depth_gt_loop(al_cons(al_cons(xaf_item_node(al_at(Nd, 2)), al_wrap((D + 1))), Rem), Limit);
                            false -> xaf_depth_gt_loop(Rem, Limit)
                        end
                    end
                end
            end
    end.

%% Return true when CST node `nd` exceeds safe recursive transform depth `limit` without using call-stack frames.
% -spec xaf_node_depth_gt_p(list(), integer()) -> boolean().
xaf_node_depth_gt_p(Nd, Limit) ->
    xaf_depth_gt_loop([al_cons(Nd, 0)], Limit).

%% Transform A: Flatten nested (let ...) / (let* ...) into a single (let* ...) in O(N) time.
%% Accumulates merged bindings in reverse (`racc-bnds`) and preserves every comment in exact source order.
xaf_flatten_let_loop(CurNd, RaccBnds, AccTrail, AnyMerged, Bound) ->
    Items = al_at(CurNd, 1),
    Body = al_cdr(al_cdr(Items)),
    case ((AnyMerged =:= nil orelse AnyMerged =:= []) andalso
        ((Body =:= nil orelse Body =:= []) orelse
            (not al_null(al_cdr(Body))) orelse
            al_truthy(begin
                B0Hn = xaf_list_head_low(xaf_item_node(al_car(Body))),
                (not ((B0Hn =:= "let") orelse (B0Hn =:= "let*")))
            end))) of
        true -> {values, nil, CurNd};
        false ->
            HdIt = al_car(Items),
            Hn = xaf_sym_low(xaf_item_node(HdIt)),
            BndsIt = al_car(al_cdr(Items)),
            BndsNd = xaf_item_node(BndsIt),
            CurTrail = xaf_strip_blank_triv(al_at(CurNd, 2), nil),
            case ((not (al_at(BndsNd, 0) =:= list)) orelse
                (Body =:= nil orelse Body =:= []) orelse
                (not al_truthy(xaf_all_bnds_valid_p(al_at(BndsNd, 1))))) of
                true -> {values, nil, CurNd};
                false ->
                    Bitems = al_at(BndsNd, 1),
                    IsLet = (Hn =:= "let"),
                    SeqOk = case al_truthy(IsLet) of
                        true -> xaf_par_let_seq_safe_p(Bitems, Bound);
                        false -> true
                    end,
                    case ((AnyMerged =:= nil orelse AnyMerged =:= []) andalso (not al_truthy(SeqOk))) of
                        true -> {values, nil, CurNd};
                        false ->
                            PreBnds = xaf_append(xaf_item_extra_cmts(HdIt), xaf_strip_blank_triv(xaf_item_triv(BndsIt), nil)),
                            Bitems2 = case ((is_list(Bitems) andalso Bitems =/= []) andalso (not (PreBnds =:= nil orelse PreBnds =:= []))) of
                                true -> al_cons(xaf_prepend_triv_to_item(PreBnds, al_car(Bitems)), al_cdr(Bitems));
                                false -> Bitems
                            end,
                            Nacc = xaf_rev_append(Bitems2, RaccBnds),
                            AfterBnds0 = xaf_append(
                                case (Bitems =:= nil orelse Bitems =:= []) of
                                    true -> PreBnds;
                                    false -> nil
                                end,
                                xaf_strip_blank_triv(al_at(BndsNd, 2), nil)
                            ),
                            AfterBnds = case (al_len(xaf_item_eol(BndsIt)) > 0) of
                                true -> xaf_append(AfterBnds0, [al_cons(cmt, xaf_item_eol(BndsIt))]);
                                false -> AfterBnds0
                            end,
                            Ntrail = xaf_append(CurTrail, AccTrail),
                            case al_null(al_cdr(Body)) of
                                true -> B0It = al_car(Body),
                                B0Nd = xaf_item_node(B0It),
                                B0Hn_1 = xaf_list_head_low(B0Nd),
                                case (((B0Hn_1 =:= "let") orelse (B0Hn_1 =:= "let*")) andalso
                                    (xaf_list_len(al_at(B0Nd, 1)) >= 3) andalso
                                    al_truthy(begin
                                        Ib = xaf_item_node(al_car(al_cdr(al_at(B0Nd, 1)))),
                                        case (al_at(Ib, 0) =:= list) of
                                            true ->
                                                case al_truthy(xaf_all_bnds_valid_p(al_at(Ib, 1))) of
                                                    true ->
                                                        case (B0Hn_1 =:= "let*") of
                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                            _ ->
                                                                xaf_par_let_seq_safe_p(al_at(Ib, 1), Bound)
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end
                                    end)) of
                                    true -> B0Lead = xaf_append(AfterBnds, xaf_strip_blank_triv(xaf_item_triv(B0It), nil)),
                                    B0Eol = case (al_len(xaf_item_eol(B0It)) > 0) of
                                        true -> [al_cons(cmt, xaf_item_eol(B0It))];
                                        false -> nil
                                    end,
                                    Iitems = al_at(B0Nd, 1),
                                    IhdIt = xaf_prepend_triv_to_item(B0Lead, al_car(Iitems)),
                                    NextNd = xaf_mk_list_node(al_cons(IhdIt, al_cdr(Iitems)), al_at(B0Nd, 2)),
                                    xaf_flatten_let_loop(NextNd, Nacc, xaf_append(B0Eol, Ntrail), true, Bound);
                                    false -> case al_truthy(AnyMerged) of
                                        true -> Body2 = case (AfterBnds =:= nil orelse AfterBnds =:= []) of
                                            true -> Body;
                                            false -> al_cons(xaf_prepend_triv_to_item(AfterBnds, al_car(Body)), al_cdr(Body))
                                        end,
                                        {values, true, xaf_mk_list_node(
    [xaf_mk_sym_item("let*") | al_cons(xaf_mk_item(nil, xaf_mk_list_node(lists:reverse(Nacc), nil), ""), Body2)],
    Ntrail
)};
                                        false -> {values, nil, CurNd}
                                    end
                                end;
                                false -> case al_truthy(AnyMerged) of
                                    true -> Body2_1 = case (AfterBnds =:= nil orelse AfterBnds =:= []) of
                                        true -> Body;
                                        false -> al_cons(xaf_prepend_triv_to_item(AfterBnds, al_car(Body)), al_cdr(Body))
                                    end,
                                    {values, true, xaf_mk_list_node(
    [xaf_mk_sym_item("let*") | al_cons(xaf_mk_item(nil, xaf_mk_list_node(lists:reverse(Nacc), nil), ""), Body2_1)],
    Ntrail
)};
                                    false -> {values, nil, CurNd}
                                end
                            end
                    end
            end
    end.

%% Transform C: Nested else-if chains -> (cond ...)
%% Reject `t`/`else`/`otherwise` as `if` tests when building `cond` so default clauses aren't misread.
xaf_cond_test_safe_p(TstNd) ->
    Low = xaf_sym_low(TstNd),
    (not ((Low =:= "t") orelse (Low =:= "else") orelse (Low =:= "otherwise"))).

%% Flatten a right-nested chain of 3-arg `if` forms (and trailing `cond`) into `cond` clauses while preserving comments.
xaf_collect_elseif_loop(CurNd, AccCls, AccTrail) ->
    Hn = xaf_list_head_low(CurNd),
    case ((Hn =:= "if") andalso (xaf_list_len(al_at(CurNd, 1)) =:= 4)) of
        true -> Items = al_at(CurNd, 1),
        HdIt = al_car(Items),
        TstIt = al_car(al_cdr(Items)),
        ThnIt = al_nth(2, Items),
        ElsIt = al_nth(3, Items),
        case (not al_truthy(xaf_cond_test_safe_p(xaf_item_node(TstIt)))) of
            true -> {values, lists:reverse(AccCls), xaf_mk_item(nil, CurNd, ""), AccTrail};
            false ->
                ClLead = xaf_append(xaf_item_extra_cmts(HdIt), xaf_strip_blank_triv(xaf_item_triv(TstIt), nil)),
                ClNd = xaf_mk_list_node([xaf_mk_item(nil, xaf_item_node(TstIt), xaf_item_eol(TstIt)), ThnIt], nil),
                ClIt = xaf_mk_item(ClLead, ClNd, ""),
                ElsCmts = xaf_strip_blank_triv(xaf_item_triv(ElsIt), nil),
                ElsEol = case (al_len(xaf_item_eol(ElsIt)) > 0) of
                    true -> [al_cons(cmt, xaf_item_eol(ElsIt))];
                    false -> nil
                end,
                ElsNd = xaf_item_node(ElsIt),
                CurTr = xaf_strip_blank_triv(al_at(CurNd, 2), nil),
                Ntrail = xaf_append(CurTr, AccTrail),
                case ((xaf_list_head_low(ElsNd) =:= "if") andalso
                    (xaf_list_len(al_at(ElsNd, 1)) =:= 4) andalso
                    al_truthy(xaf_cond_test_safe_p(xaf_item_node(al_car(al_cdr(al_at(ElsNd, 1))))))) of
                    true -> Eitems = al_at(ElsNd, 1),
                    Ehd = xaf_prepend_triv_to_item(ElsCmts, al_car(Eitems)),
                    Nxt = xaf_mk_list_node(al_cons(Ehd, al_cdr(Eitems)), al_at(ElsNd, 2)),
                    xaf_collect_elseif_loop(Nxt, al_cons(ClIt, AccCls), xaf_append(ElsEol, Ntrail));
                    false -> case ((xaf_list_head_low(ElsNd) =:= "cond") andalso al_pairp(al_cdr(al_at(ElsNd, 1)))) of
                        true -> Icls = al_cdr(al_at(ElsNd, 1)),
                        IhdCmts = xaf_append(ElsCmts, xaf_item_extra_cmts(al_car(al_at(ElsNd, 1)))),
                        Icls2 = case (IhdCmts =:= nil orelse IhdCmts =:= []) of
                            true -> Icls;
                            false -> al_cons(xaf_prepend_triv_to_item(IhdCmts, al_car(Icls)), al_cdr(Icls))
                        end,
                        AllCls = xaf_append(lists:reverse(al_cons(ClIt, AccCls)), Icls2),
                        InnerTr = xaf_strip_blank_triv(al_at(ElsNd, 2), nil),
                        {values, AllCls, nil, xaf_append(InnerTr, xaf_append(ElsEol, Ntrail))};
                        false -> {values, lists:reverse(al_cons(ClIt, AccCls)), ElsIt, Ntrail}
                    end
                end
        end;
        false -> {values, lists:reverse(AccCls), xaf_mk_item(nil, CurNd, ""), AccTrail}
    end.

%% Transform C: rewrite nested else-if chains into `(cond ...)` when `t` and `cond` are unshadowed.
xaf_try_elseif_to_cond(Nd, Bound) ->
    case (maps:is_key("t", Bound) orelse maps:is_key("cond", Bound)) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            case (not (xaf_list_len(Items) =:= 4)) of
                true -> {values, nil, Nd};
                false ->
                    ElsNd = xaf_item_node(al_nth(3, Items)),
                    Ehn = xaf_list_head_low(ElsNd),
                    case (((Ehn =:= "if") andalso (xaf_list_len(al_at(ElsNd, 1)) =:= 4)) orelse
                        ((Ehn =:= "cond") andalso al_pairp(al_cdr(al_at(ElsNd, 1))))) of
                        true ->
                            {values, Cls, LastEls, Trail} = xaf_collect_elseif_loop(Nd, nil, nil),
                            case ((Cls =:= nil orelse Cls =:= []) orelse
                                ((not (LastEls =:= nil orelse LastEls =:= [])) andalso al_null(al_cdr(Cls)))) of
                                true -> {values, nil, Nd};
                                false ->
                                    AllCls = case (LastEls =:= nil orelse LastEls =:= []) of
                                        true -> Cls;
                                        false ->
                                            TCl = xaf_mk_item(
                                                xaf_strip_blank_triv(xaf_item_triv(LastEls), nil),
                                                xaf_mk_list_node(
                                                    [xaf_mk_sym_item("t"), xaf_mk_item(nil, xaf_item_node(LastEls), xaf_item_eol(LastEls))],
                                                    nil
                                                ),
                                                ""
                                            ),
                                            xaf_append(Cls, [TCl])
                                    end,
                                    {values, true, xaf_mk_list_node(al_cons(xaf_mk_sym_item("cond"), AllCls), Trail)}
                            end;
                        false -> {values, nil, Nd}
                    end
            end
    end.

%% Transform D: (if c1 (if c2 body alt) alt) -> (if (and c1 c2) body alt)
%% Check that an existing `(and ...)` test has no inner wrapper comments blocking argument splicing.
xaf_and_splice_ok_p(Nd) ->
    case ((xaf_list_head_low(Nd) =:= "and") andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
        true ->
            ((not al_truthy(xaf_item_has_cmts_p(al_car(al_at(Nd, 1))))) andalso
                al_null(xaf_strip_blank_triv(al_at(Nd, 2), nil)));
        false -> true
    end.

%% Extract the operand list of an `(and ...)` node, or wrap a non-`and` test as a singleton list.
xaf_and_parts(Nd) ->
    case ((xaf_list_head_low(Nd) =:= "and") andalso al_pairp(al_cdr(al_at(Nd, 1)))) of
        true -> al_cdr(al_at(Nd, 1));
        false -> [xaf_mk_item(nil, Nd, "")]
    end.

%% Transform D: collapse `(if c1 (if c2 body alt) alt)` with identical pure-literal `alt` into `(if (and c1 c2) body alt)`.
xaf_try_then_guard(Nd, Bound) ->
    case maps:is_key("and", Bound) of
        true -> {values, nil, Nd};
        false ->
            Items = al_at(Nd, 1),
            case (not (xaf_list_len(Items) =:= 4)) of
                true -> {values, nil, Nd};
                false ->
                    Hd1It = al_car(Items),
                    Tst1It = al_car(al_cdr(Items)),
                    Thn1It = al_nth(2, Items),
                    Els1It = al_nth(3, Items),
                    Thn1Nd = xaf_item_node(Thn1It),
                    Els1Nd = xaf_item_node(Els1It),
                    case ((xaf_list_head_low(Thn1Nd) =:= "if") andalso
                        (xaf_list_len(al_at(Thn1Nd, 1)) =:= 4) andalso
                        al_truthy(xaf_pure_literal_p(Els1Nd)) andalso
                        al_truthy(xaf_node_struct_eq(Els1Nd, xaf_item_node(al_nth(3, al_at(Thn1Nd, 1)))))) of
                        true ->
                            Titems = al_at(Thn1Nd, 1),
                            Hd2It = al_car(Titems),
                            Tst2It = al_car(al_cdr(Titems)),
                            BodyIt = al_nth(2, Titems),
                            Els2It = al_nth(3, Titems),
                            case (al_truthy(xaf_item_has_cmts_p(Hd1It)) orelse
                                al_truthy(xaf_item_has_cmts_p(Hd2It)) orelse
                                (al_len(xaf_item_eol(Tst1It)) > 0) orelse
                                (al_len(xaf_item_eol(Tst2It)) > 0) orelse
                                (al_len(xaf_item_eol(Thn1It)) > 0) orelse
                                al_truthy(xaf_item_has_cmts_p(Els2It)) orelse
                                (not al_null(xaf_strip_blank_triv(al_at(Thn1Nd, 2), nil))) orelse
                                (not al_truthy(xaf_and_splice_ok_p(xaf_item_node(Tst1It)))) orelse
                                (not al_truthy(xaf_and_splice_ok_p(xaf_item_node(Tst2It))))) of
                                true -> {values, nil, Nd};
                                false ->
                                    P1 = xaf_and_parts(xaf_item_node(Tst1It)),
                                    P2 = xaf_and_parts(xaf_item_node(Tst2It)),
                                    AndNd = xaf_mk_list_node(al_cons(xaf_mk_sym_item("and"), xaf_append(P1, P2)), nil),
                                    Cmts = xaf_append(
                                        xaf_strip_blank_triv(xaf_item_triv(Tst1It), nil),
                                        xaf_append(
                                            xaf_strip_blank_triv(xaf_item_triv(Thn1It), nil),
                                            xaf_strip_blank_triv(xaf_item_triv(Tst2It), nil)
                                        )
                                    ),
                                    {values, true, xaf_mk_list_node(
    [xaf_mk_sym_item("if"), xaf_mk_item(Cmts, AndNd, ""), BodyIt, Els1It],
    al_at(Nd, 2)
)}
                            end;
                        false -> {values, nil, Nd}
                    end
            end
    end.

%% True for an exact Wave-T18 borrow head name, never a prefix (`&rest` is not a borrow).
% -spec xaf_t18c_bor_name_p(any()) -> boolean().
xaf_t18c_bor_name_p(S) ->
    case is_list(S) of
        true ->
            begin
                L = string:lowercase(S),
                ((L =:= "&vec") orelse
                    (L =:= "&map") orelse
                    (L =:= "&record") orelse
                    (L =:= "&strbuf") orelse
                    (L =:= "&i64-vec") orelse
                    (L =:= "&f64-vec") orelse
                    (L =:= "&f32-vec") orelse
                    (L =:= "&i32-vec") orelse
                    (L =:= "&u8-vec"))
            end;
        false -> nil
    end.

%% True when a `(name Type ...)` parameter node's type is a borrow type (`&strbuf` or `(&vec T)`).
% -spec xaf_t18c_bor_param_p(any()) -> boolean().
xaf_t18c_bor_param_p(Pn) ->
    case (al_at(Pn, 0) =:= list) of
        true ->
            case al_pairp(al_at(Pn, 1)) of
                true ->
                    case al_pairp(al_cdr(al_at(Pn, 1))) of
                        true ->
                            begin
                                Tn = xaf_item_node(al_car(al_cdr(al_at(Pn, 1)))),
                                case al_truthy(xaf_is_sym_node(Tn)) of
                                    true -> xaf_t18c_bor_name_p(al_at(Tn, 2));
                                    false -> case ((al_at(Tn, 0) =:= list) andalso
                                        al_pairp(al_at(Tn, 1)) andalso
                                        al_truthy(xaf_is_sym_node(xaf_item_node(al_car(al_at(Tn, 1)))))) of
                                        true -> xaf_t18c_bor_name_p(al_at(xaf_item_node(al_car(al_at(Tn, 1))), 2));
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

al_toplevel() ->
    xaf_define_parse_add(nil, 'xaf-parse-add-fast', 'xaf-parse-loop'),
    xaf_define_parse_loop(nil, 'xaf-parse-loop', 'xaf-parse-add-fast'),
    xaf_define_parse_add(true, 'xaf-parse-one-add', 'xaf-parse-one-loop'),
    xaf_define_parse_loop(true, 'xaf-parse-one-loop', 'xaf-parse-one-add').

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

