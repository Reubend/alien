% [Alien pure view (erlang) | 202 fns, 0 structs | 7 effectful]
-module(alien_mod).
-export([xar_write_stdout/1, xar_write_stderr/1, xar_err/1, xar_rev_append/2, xar_append_fast/2, xar_map_list_loop/3, xar_map_list/2, xar_all_p/2, xar_filter_loop/3, xar_filter/2, xar_proper_list_len_loop/2, xar_proper_list_len/1, xar_proper_list_p/1, xar_proper_prefix/1, xar_ms_since/1, xar_format_ms/1, xar_regular_file_p/1, xar_try_regular_file_p/1, xar_safe_unlink/1, xar_path_join/2, xar_count_lines_loop/4, xar_count_lines/1, xar_str_contains_p/2, xar_spaces_loop/2, xar_indent/1, xar_indent2/1, xar_lang_indent/2, xar_lang_unit/1, xar_indent_cont_loop/6, xar_indent_cont/2, xar_chain_rev_append/2, xar_chain_pad/3, xar_andor_chain/3, xar_py_iife_chain/2, xar_list_needs_wrap_p/3, xar_fmt_delim_items_loop/4, xar_fmt_delim/6, xar_simple_scalar_atom_p/1, xar_fmt_delim_packed/6, xar_fmt_bin_chain_loop/5, xar_fmt_bin_chain/4, xar_has_depth0_nl_loop/6, xar_wrap_py_cond/1, xar_hex_nibble/1, xar_escape_ctrl/1, xar_escape_str_loop/5, xar_escape_str/1, xar_cont_p/5, xar_utf8_seq_len/3, xar_bad_byte_esc/2, xar_ascii_scan4/3, xar_find_non_ascii/3, xar_find_non_ascii_tail/3, xar_fix_bytes/2, xar_list_to_set_loop/2, xar_list_to_set/1, xar_vec_to_list_loop/3, xar_vec_to_list/1, xar_compact_str_loop/6, xar_sanitize_comment_loop/6, xar_sanitize_comment/2, xar_annotate_line/2, xar_t11_synth_def_p/1, xar_t11_src_view/1, xar_skip_shebang/2, xar_skip_ws/3, xar_find_bs_before/3, xar_bar_end/3, xar_atom_end/4, xar_vl_list/2, xar_vl_vec/3, xar_vl/1, xar_lc_first/1, xar_has_vec_loop/1, xar_parse_lisp/1, xar_kw_py/0, xar_kw_js/0, xar_kw_rust/0, xar_kw_map/1, xar_is_alnum_or_under/1, xar_cap_cc/1, xar_is_camel/1, xar_san_special/3, xar_san_loop/7, xar_fix_ident_head/2, xar_last_slash_loop/4, xar_bare_head/1, xar_split_dot_loop/5, xar_fmt_mod_segs/4, xar_fmt_mod_path/3, xar_kw_lang_from_map/1, xar_sanitize_ident/3, xar_qual_prefix_ok/3, xar_top_slash_sym_p/2, xar_sanitize_ident_base/3, xar_pascal_loop/5, xar_pascal_ident/2, xar_mod_flat_segs_loop/4, xar_mod_pascal_segs_loop/3, xar_mod_flat_pfx/3, xar_mod_pascal_pfx/2, xar_inline_mod_p/2, xar_inline_mod_root_p/2, xar_ts_resolve_alias_pfx/3, xar_mod_has_def_p/3, xar_mod_has_type_p/3, xar_top_type_p/2, xar_resolve_mod_sym/4, xar_lookup_pascal_in/5, xar_lookup_pascal/3, xar_env_empty/1, xar_env_empty_s/2, xar_env_rmap/1, xar_env_used/1, xar_env_kw/1, xar_env_curmod/1, xar_env_aliases/1, xar_env_unqual/1, xar_env_with_mod/4, xar_env_with_used/2, xar_merge_used_loop/2, xar_env_fresh_loop/4, xar_env_alloc/4, xar_env_loc_marks_loop/2, xar_env_loc_marks/1, xar_env_alloc_wild/4, xar_env_lookup_in_opt/5, xar_env_lookup_in/4, xar_env_lookup/3, xar_env_lookup_str/3, xar_mangle_fresh/4, xar_mangle_reserved/1, xar_internal_names/0, xar_mangle_marks/2, xar_user_defs_loop/2, xar_qual_mods_loop/2, xar_mangle_marks_pfx/3, xar_mangle_bases_and_map/5, xar_mangle_assign2/10, xar_mark_internal/2, xar_top_slash_mark_one/3, xar_top_slash_field_marks/4, xar_top_slash_marks_loop/3, xar_top_slash_marks/2, xar_synth_ctor_names/3, xar_name_set/2, xar_build_mangle/3, xar_merge_map/2, xar_merge_keys/3, xar_stbl_kw/2, xar_pascal_key_p/1, xar_pascal_ulow/2, xar_pascal_collect/4, xar_pascal_fresh/4, xar_pascal_assign/4, xar_pascal_apply/3, xar_fix_pascal_collisions/1, xar_strip_bang/1, xar_t18c_bor_head_p/1, xar_balanced_wrap_loop/8, xar_balanced_wrap_p/3, xar_render_quote_iter/4, xar_peel_singleton_vec/2, xar_repeat_wrap/4, xar_peel_cons_chain/4, xar_wrap_cons_chain/5, xar_flatten_andor_args/3]).
-export_type([xar_strlist/0, xar_strset/0, xar_strmap/0, xar_parseres/0, xar_mapfn/2, xar_pred/1]).

%% Shared type aliases for common renderer containers and pure higher-order callbacks.
-type xar_strlist() :: list(string()).

-type xar_strset() :: #{string() => boolean()}.

-type xar_strmap() :: #{string() => string()}.

-type xar_parseres() :: {boolean(), any()}.

-type xar_mapfn(A, B) :: fun((A) -> B).

-type xar_pred(A) :: fun((A) -> boolean()).

%% Hygienic 3-way language dispatch (evaluates lang once): py | js/ts | rust.
% @macro
xar_lang_case(Lang, PyExpr, JsExpr, RsExpr) ->
    ['let', [['lang#', Lang]], ['if', [equal, 'lang#', "py"], PyExpr, ['if', ['or', [equal, 'lang#', "js"], [equal, 'lang#', "ts"]], JsExpr, RsExpr]]].

%% Discovered pure macro (via alien-fmt --discover-macros)
%% Two-way string-equality shorthand used across dispatch checks to avoid repeating `equal`.
% @macro
xar_str_eq2(X, A, B) ->
    ['or', [equal, X, A], [equal, X, B]].

%% Flush the pending source span [seg, i) of a byte-slicing scanner onto its reversed output list.
% @macro
xar_core_m_flush(S, Seg, I, Acc) ->
    ['if', ['fx>', I, Seg], [cons, [sub, S, Seg, I], Acc], Acc].

%% Hygienic multi-substring assertion helper (evaluates hay once).
% @macro
xar_has_all_in(H, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> ['not', nil];
        false ->
            case al_null(al_cdr(Needles)) of
                true -> ['xar-str-contains-p', H, al_car(Needles)];
                false -> ['and', ['xar-str-contains-p', H, al_car(Needles)], (['xar-has-all-in'] ++ [H] ++ al_cdr(Needles))]
            end
    end.

%% Evaluate the haystack once and assert that every listed substring appears in it.
% @macro
xar_has_all(Hay, Needles) ->
    case (Needles =:= nil orelse Needles =:= []) of
        true -> [progn, Hay, ['not', nil]];
        false -> ['let', [['h#', Hay]], (['xar-has-all-in'] ++ ['h#'] ++ Needles)]
    end.

%% Self-test parse-and-report wrapper (single-eval, 0-body safe).
% @macro
xar_with_parsed(Label, FormsVar, SrcExpr, Body) ->
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    ['let', [['lbl#', Label], ['pres#', ['xar-parse-lisp', SrcExpr]]], ['if', [null, [car, 'pres#']], ['xar-st-report', 'lbl#', nil, [cdr, 'pres#']], (['let'] ++ [[[FormsVar, [cdr, 'pres#']]]] ++ Bforms)]].

%% Write rendered py/js to temp dir, validate with python3/node, unlink, run body.
% @macro
xar_with_py_js_check(Td, Stem, PyOut, JsOut, PyOk, PyErr, JsOk, JsErr, Body) ->
    Bforms = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    ['let*', [['td#', Td], ['stem#', Stem], ['pyo#', PyOut], ['jso#', JsOut], ['pyp#', ['xar-path-join', 'td#', [cat, 'stem#', ".py"]]], ['jsp#', ['xar-path-join', 'td#', [cat, 'stem#', ".js"]]]], [progn, ['write-file', 'pyp#', 'pyo#'], ['write-file', 'jsp#', 'jso#'], [bind, [PyOk, PyErr], ['xar-validate-py', 'pyp#'], [bind, [JsOk, JsErr], ['xar-validate-js', 'jsp#'], ([progn] ++ [['xar-safe-unlink', 'pyp#']] ++ [['xar-safe-unlink', 'jsp#']] ++ Bforms)]]]].

%% Write rendered output bytes directly to stdout (fd 1) without appending an extraneous trailing newline.
% !caps: !io
% -spec xar_write_stdout(string()) -> any().
xar_write_stdout(S) ->
    case (al_len(S) =:= 0) of
        true -> nil;
        false -> write_stdout(S)
    end.

%% Write a diagnostic directly to stderr (fd 2), never falling back to stdout.
% !caps: !io
% -spec xar_write_stderr(string()) -> any().
xar_write_stderr(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(S, -1) =:= 10) of
            true -> print_err(al_sub(S, 0, al_wrap((N - 1))));
            false -> print_err(S)
        end
    end.

%% Emit a prefixed `alien-render: error:` message to stderr and return CLI exit code 1.
% !caps: (!io !fs)
% -spec xar_err(string()) -> integer().
xar_err(Msg) ->
    xar_write_stderr(("alien-render: error: " ++ Msg ++ "\n")),
    1.

%% Tail-recursive `rev-append` prepending reversed list elements onto an existing tail without stack
%% growth.
% -spec xar_rev_append(list(A), any()) -> any().
xar_rev_append(Rxs, Tail) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Tail;
        false -> xar_rev_append(al_cdr(Rxs), al_cons(al_car(Rxs), Tail))
    end.

%% Tail-recursive list concatenation built on `xar-rev-append` for pure-by-default stack safety.
% -spec xar_append_fast(list(A), list(A)) -> list(A).
xar_append_fast(Xs, Ys) ->
    xar_rev_append(lists:reverse(Xs), Ys).

%% Tail-recursively apply a pure transform function to every element of a list.
% -spec xar_map_list_loop(list(A), xar_mapfn(A, B), list(B)) -> list(B).
xar_map_list_loop(Xs, F, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_map_list_loop(al_cdr(Xs), F, al_cons(F(al_car(Xs)), Acc))
    end.

%% Map a pure checked function over a list preserving element order.
% -spec xar_map_list(list(A), xar_mapfn(A, B)) -> list(B).
xar_map_list(Xs, F) ->
    xar_map_list_loop(Xs, F, nil).

%% Check whether a pure predicate holds for every element of a list.
% -spec xar_all_p(list(A), xar_pred(A)) -> boolean().
xar_all_p(Xs, Pred) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(Pred(al_car(Xs))) of
            true -> xar_all_p(al_cdr(Xs), Pred);
            false -> nil
        end
    end.

%% Tail-recursive accumulator keeping only the list elements a pure predicate accepts.
% -spec xar_filter_loop(list(A), xar_pred(A), list(A)) -> list(A).
xar_filter_loop(Xs, Pred, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_filter_loop(
                al_cdr(Xs),
                Pred,
                case al_truthy(Pred(al_car(Xs))) of
                    true -> al_cons(al_car(Xs), Acc);
                    false -> Acc
                end
            );
            false -> lists:reverse(Acc)
        end
    end.

%% Keep the elements of a list a pure predicate accepts, preserving order and tolerating a dotted tail.
% -spec xar_filter(list(A), xar_pred(A)) -> list(A).
xar_filter(Xs, Pred) ->
    xar_filter_loop(Xs, Pred, nil).

%% Tail-recursive accumulator measuring a proper list's length, returning -1 if a dotted tail is
%% encountered.
xar_proper_list_len_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_proper_list_len_loop(al_cdr(Xs), al_wrap((Acc + 1)));
            false -> -1
        end
    end.

%% Return the length of a proper list, or -1 for improper/dotted lists.
xar_proper_list_len(Xs) ->
    xar_proper_list_len_loop(Xs, 0).

%% Predicate checking that a value is nil or a nil-terminated proper list.
xar_proper_list_p(Xs) ->
    (xar_proper_list_len(Xs) >= 0).

%% Tail-recursively collect the proper-list prefix of a possibly dotted list.
% local
xar_proper_prefix_loop(Xs, Acc) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xar_proper_prefix_loop(al_cdr(Xs), al_cons(al_car(Xs), Acc));
        false -> lists:reverse(Acc)
    end.

%% Return the proper-list prefix of a possibly dotted list (preserving proper lists without allocation).
xar_proper_prefix(Xs) ->
    case al_truthy(xar_proper_list_p(Xs)) of
        true -> Xs;
        false -> xar_proper_prefix_loop(Xs, nil)
    end.

%% Compute non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
% !caps: !io
xar_ms_since(T0) ->
    Dt = (sys_time_ns() - T0),
    case (Dt < 0) of
        true -> 0;
        false -> al_div(Dt, 1000000)
    end.

%% Format a nanosecond duration as rounded milliseconds with one decimal digit (e.g. `12.3`).
xar_format_ms(DtNs) ->
    SafeDt = case (DtNs < 0) of
        true -> 0;
        false -> DtNs
    end,
    Tenths = al_div((SafeDt + 50000), 100000),
    Whole = al_div(Tenths, 10),
    Frac = al_mod(Tenths, 10),
    (al_str(Whole) ++ "." ++ al_str(Frac)).

%% Return true if a path exists on disk and is not a directory.
% !caps: !fs-ro
xar_regular_file_p(Path) ->
    St = sys_stat(Path),
    ((not (St =:= nil orelse St =:= [])) andalso (not al_truthy(al_nth(3, St)))).

%% Return true if a path exists on disk and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
% !caps: (!fs-ro !try)
% -spec xar_try_regular_file_p(string()) -> boolean().
xar_try_regular_file_p(Path) ->
    R = al_try(fun() -> sys_stat(Path) end),
    case (not ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok))) of
        true -> nil;
        false ->
            St = al_at(R, 1),
            ((not (St =:= nil orelse St =:= [])) andalso
                (not al_truthy(al_nth(3, St))) andalso
                ((al_nth(2, St) band 61440) =:= 32768))
    end.

%% Unlink a temporary file only if the path is non-nil and refers to an existing regular file.
% !caps: !fs
xar_safe_unlink(Path) ->
    case ((not (Path =:= nil orelse Path =:= [])) andalso al_truthy(xar_regular_file_p(Path))) of
        true -> sys_unlink(Path);
        false -> nil
    end.

%% Join a directory prefix and child path with `/`, avoiding duplicate slashes.
% -spec xar_path_join(string(), string()) -> string().
xar_path_join(Dir, Name) ->
    case (al_len(Dir) =:= 0) of
        true -> Name;
        false -> case (al_at(Dir, al_wrap((al_len(Dir) - 1))) =:= 47) of
            true -> (Dir ++ Name);
            false -> (Dir ++ "/" ++ Name)
        end
    end.

%% Tail-recursively count newline bytes in a buffer using SSE2 `bytes-find-byte`.
% -spec xar_count_lines_loop(string(), integer(), integer(), integer()) -> integer().
xar_count_lines_loop(S, I, N, Acc) ->
    Hit = bytes_find_byte(S, I, 10),
    case (Hit < 0) of
        true -> Acc;
        false -> xar_count_lines_loop(S, al_wrap((Hit + 1)), N, al_wrap((Acc + 1)))
    end.

%% Count logical lines in a rendered source string, counting a final unterminated line as one.
% -spec xar_count_lines(string()) -> integer().
xar_count_lines(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> 0;
        false ->
            Nls = xar_count_lines_loop(S, 0, N, 0),
            case (al_at(S, al_wrap((N - 1))) =:= 10) of
                true -> Nls;
                false -> al_wrap((Nls + 1))
            end
    end.

%% Return true if a haystack byte string contains the given substring.
% -spec xar_str_contains_p(string(), string()) -> boolean().
xar_str_contains_p(Hay, Needle) ->
    case (al_len(Needle) =:= 0) of
        true -> true;
        false -> (string_find(Hay, Needle, 0) >= 0)
    end.

%% Build a run of spaces in 8-space chunks for deep indentation levels beyond the precomputed cache.
% -spec xar_spaces_loop(integer(), xar_strlist()) -> string().
xar_spaces_loop(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> case (N >= 8) of
            true -> xar_spaces_loop(al_wrap((N - 8)), al_cons("        ", Acc));
            false -> xar_spaces_loop(al_wrap((N - 1)), al_cons(" ", Acc))
        end
    end.

%% Return 4-space indentation for Python and Rust output, fast-pathing depths 0..6 and capping at 256 levels.
% -spec xar_indent(integer()) -> string().
xar_indent(Lvl) ->
    Clvl = case (Lvl > 256) of
        true -> 256;
        false -> Lvl
    end,
    case Clvl of
        0 -> "";
        1 -> "    ";
        2 -> "        ";
        3 -> "            ";
        4 -> "                ";
        5 -> "                    ";
        6 -> "                        ";
        _ -> xar_spaces_loop(al_wrap((Clvl * 4)), nil)
    end.

%% Return 2-space indentation for JS/TS output, fast-pathing depths 0..6 and capping at 256 levels.
% -spec xar_indent2(integer()) -> string().
xar_indent2(Lvl) ->
    Clvl = case (Lvl > 256) of
        true -> 256;
        false -> Lvl
    end,
    case Clvl of
        0 -> "";
        1 -> "  ";
        2 -> "    ";
        3 -> "      ";
        4 -> "        ";
        5 -> "          ";
        6 -> "            ";
        _ -> xar_spaces_loop(al_wrap((Clvl * 2)), nil)
    end.

%% Select 2-space indentation for JS/TS and 4-space indentation for Python/Rust.
% -spec xar_lang_indent(string(), integer()) -> string().
xar_lang_indent(Lang, Lvl) ->
    case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
        true -> xar_indent2(Lvl);
        false -> xar_indent(Lvl)
    end.

%% Return one indentation step string for any supported human target language.
% -spec xar_lang_unit(string()) -> string().
xar_lang_unit(Lang) ->
    case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
        true -> "  ";
        false -> case (Lang =:= "go") of
            true -> "\t";
            false -> "    "
        end
    end.

%% Tail-recursively prepend PAD after every non-trailing newline that is not followed by another newline.
% -spec xar_indent_cont_loop(string(), integer(), integer(), string(), integer(), xar_strlist()) -> string().
xar_indent_cont_loop(S, I, N, Pad, Seg, Acc) ->
    Pos = string_find(S, "\n", I),
    case (Pos < 0) of
        true -> bytes_concat(lists:reverse(xar_core_m_flush(S, Seg, N, Acc)));
        false ->
            Nxt = al_wrap((Pos + 1)),
            case ((Nxt >= N) orelse (al_at(S, Nxt) =:= 10)) of
                true -> xar_indent_cont_loop(S, Nxt, N, Pad, Nxt, al_cons(al_sub(S, Seg, Nxt), Acc));
                false -> xar_indent_cont_loop(S, Nxt, N, Pad, Nxt, [Pad | al_cons(al_sub(S, Seg, Nxt), Acc)])
            end
    end.

%% Align continuation lines (lines 2..N) of a multi-line expression string S to indent prefix PAD.
% -spec xar_indent_cont(string(), string()) -> string().
xar_indent_cont(S, Pad) ->
    case ((al_len(Pad) =:= 0) orelse (string_find(S, "\n", 0) < 0)) of
        true -> S;
        false -> xar_indent_cont_loop(S, 0, al_len(S), Pad, 0, nil)
    end.

%% Tail-recursively prepend elements of REVS in reverse order onto TAIL.
% -spec xar_chain_rev_append(xar_strlist(), xar_strlist()) -> xar_strlist().
xar_chain_rev_append(Revs, Tail) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> Tail;
        false -> xar_chain_rev_append(al_cdr(Revs), al_cons(al_car(Revs), Tail))
    end.

%% Return DEPTH copies of LANG's indent unit, capped at CAP units to prevent O(N^2) space DoS.
% -spec xar_chain_pad(string(), integer(), integer()) -> string().
xar_chain_pad(Lang, Depth, Cap) ->
    D = case (Depth > Cap) of
        true -> Cap;
        false -> Depth
    end,
    case (D =< 0) of
        true -> "";
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> xar_spaces_loop(al_wrap((D * 2)), nil);
            false -> case (Lang =:= "cpp") of
                true -> xar_spaces_loop(al_wrap((D * 2)), nil);
                false -> xar_spaces_loop(al_wrap((D * 4)), nil)
            end
        end
    end.

%% Format one inline candidate for a chained `and`/`or`/conditional frame around ACC.
% local
% -spec xar_andor_frame_inline(any(), string(), string(), string(), string()) -> string().
xar_andor_frame_inline(Kind, A, B, Acc, Lang) ->
    case (Kind =:= bool) of
        true -> ("(" ++ A ++ " " ++ B ++ " " ++ Acc ++ ")");
        false -> case (Kind =:= 'or-fn') of
            true -> ("al_or(" ++ A ++ ", " ++ B ++ Acc ++ ")");
            false -> case (Kind =:= 'and') of
                true -> xar_lang_case(
                    Lang,
                    ("(" ++ Acc ++ " if " ++ A ++ " else " ++ B ++ ")"),
                    ("(" ++ A ++ " ? " ++ Acc ++ " : " ++ B ++ ")"),
                    ("(if " ++ A ++ " { " ++ Acc ++ " } else { " ++ B ++ " })")
                );
                false -> xar_lang_case(
                    Lang,
                    ("(" ++ B ++ " if " ++ A ++ " else " ++ Acc ++ ")"),
                    ("(" ++ A ++ " ? " ++ B ++ " : " ++ Acc ++ ")"),
                    ("(if " ++ A ++ " { " ++ B ++ " } else { " ++ Acc ++ " })")
                )
            end
        end
    end.

%% Build multiline prefix, suffix, and next indent depth for one outer `and`/`or`/conditional frame.
% local
% -spec xar_andor_frame_ml(any(), string(), string(), string(), integer()) -> any().
xar_andor_frame_ml(Kind, A, B, Lang, Depth) ->
    IsJs = xar_str_eq2(Lang, "js", "ts"),
    P0 = xar_chain_pad(Lang, Depth, 200),
    P1 = xar_chain_pad(Lang, al_wrap((Depth + 1)), 200),
    P2 = xar_chain_pad(Lang, al_wrap((Depth + 2)), 200),
    case (Kind =:= bool) of
        true -> {values, ("(\n" ++ P1 ++ xar_indent_cont(A, P1) ++ " " ++ B ++ "\n" ++ P1), ("\n" ++ P0 ++ ")"), al_wrap((Depth + 1))};
        false -> case (Kind =:= 'or-fn') of
            true -> {values, ("al_or(\n" ++ P1 ++ xar_indent_cont(A, P1) ++ ",\n" ++ P1 ++ B), ("\n" ++ P0 ++ ")"), al_wrap((Depth + 1))};
            false -> case (Kind =:= 'and') of
                true -> xar_lang_case(
                    Lang,
                    {values, ("(\n" ++ P1), ("\n" ++ P1 ++ "if " ++ xar_indent_cont(A, P1) ++ "\n" ++ P1 ++ "else " ++ xar_indent_cont(B, P1) ++ "\n" ++ P0 ++ ")"), al_wrap((Depth + 1))},
                    {values, ("(\n" ++ P1 ++ xar_indent_cont(A, P1) ++ "\n" ++ P2 ++ "? "), ("\n" ++ P2 ++ ": " ++ xar_indent_cont(B, P2) ++ "\n" ++ P0 ++ ")"), al_wrap((Depth + 2))},
                    {values, ("if " ++ xar_indent_cont(A, P1) ++ " {\n" ++ P1), ("\n" ++ P0 ++ "} else {\n" ++ P1 ++ xar_indent_cont(B, P1) ++ "\n" ++ P0 ++ "}"), al_wrap((Depth + 1))}
                );
                false -> xar_lang_case(
                    Lang,
                    {values, ("(\n" ++ P1 ++ xar_indent_cont(B, P1) ++ "\n" ++ P1 ++ "if " ++ xar_indent_cont(A, P1) ++ "\n" ++ P1 ++ "else "), ("\n" ++ P0 ++ ")"), al_wrap((Depth + 1))},
                    {values, ("(\n" ++ P1 ++ xar_indent_cont(A, P1) ++ "\n" ++ P2 ++ "? " ++ xar_indent_cont(B, P2) ++ "\n" ++ P2 ++ ": "), ("\n" ++ P0 ++ ")"), al_wrap((Depth + 2))},
                    {values, ("if " ++ xar_indent_cont(A, P1) ++ " {\n" ++ P1 ++ xar_indent_cont(B, P1) ++ "\n" ++ P0 ++ "} else {\n" ++ P1), ("\n" ++ P0 ++ "}"), case al_truthy(IsJs) of
                        true -> al_wrap((Depth + 2));
                        false -> al_wrap((Depth + 1))
                    end}
                )
            end
        end
    end.

%% Assemble outer multiline `and`/`or`/conditional frames in O(N) with a single `bytes-concat`.
% local
% -spec xar_andor_chain_ml(any(), string(), string(), integer(), xar_strlist(), xar_strlist()) -> string().
xar_andor_chain_ml(Frames, Acc, Lang, Depth, RevPfxs, Sfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true ->
            Mid = xar_indent_cont(Acc, xar_chain_pad(Lang, Depth, 200)),
            bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Mid, Sfxs)));
        false ->
            Fr = al_car(Frames),
            {values, Pfx, Sfx, NxtD} = xar_andor_frame_ml(al_at(Fr, 0), al_at(Fr, 1), al_at(Fr, 2), Lang, Depth),
            xar_andor_chain_ml(al_cdr(Frames), Acc, Lang, NxtD, al_cons(Pfx, RevPfxs), al_cons(Sfx, Sfxs))
    end.

%% Fold inner `and`/`or`/conditional frames inline while <= 96 chars with no newline, then assemble outer frames in O(N).
% -spec xar_andor_chain(any(), string(), string()) -> string().
xar_andor_chain(Frames, Acc, Lang) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Frames),
            CanIn = ((al_len(Acc) =< 96) andalso (string_find(Acc, "\n", 0) < 0)),
            Inline = case al_truthy(CanIn) of
                true -> xar_andor_frame_inline(al_at(Fr, 0), al_at(Fr, 1), al_at(Fr, 2), Acc, Lang);
                false -> ""
            end,
            case (al_truthy(CanIn) andalso (al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
                true -> xar_andor_chain(al_cdr(Frames), Inline, Lang);
                false -> xar_andor_chain_ml(lists:reverse(Frames), Acc, Lang, 0, nil, nil)
            end
    end.

%% Assemble outer multiline Python IIFE lambda frames in O(N) with a single `bytes-concat`, capping at 512 4-space units.
% local
% -spec xar_py_iife_chain_ml(any(), string(), integer(), xar_strlist(), xar_strlist()) -> string().
xar_py_iife_chain_ml(Frames, Acc, Depth, RevPfxs, Sfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true ->
            Mid = xar_indent_cont(Acc, xar_chain_pad("py", Depth, 512)),
            bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Mid, Sfxs)));
        false ->
            Fr = al_car(Frames),
            PsS = al_at(Fr, 0),
            ArgS = al_at(Fr, 1),
            P0 = xar_chain_pad("py", Depth, 512),
            P1 = xar_chain_pad("py", al_wrap((Depth + 1)), 512),
            P2 = xar_chain_pad("py", al_wrap((Depth + 2)), 512),
            Pfx = ("(\n" ++ P1 ++ "lambda " ++ PsS ++ ":\n" ++ P2),
            Sfx = ("\n" ++ P0 ++ ")(" ++ xar_indent_cont(ArgS, P1) ++ ")"),
            xar_py_iife_chain_ml(
                al_cdr(Frames),
                Acc,
                al_wrap((Depth + 2)),
                al_cons(Pfx, RevPfxs),
                al_cons(Sfx, Sfxs)
            )
    end.

%% Fold Python expression-mode IIFE lambda frames inline while <= 96 chars with no newline, then assemble in O(N).
% -spec xar_py_iife_chain(any(), string()) -> string().
xar_py_iife_chain(Frames, Acc) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Frames),
            PsS = al_at(Fr, 0),
            ArgS = al_at(Fr, 1),
            CanIn = ((al_len(Acc) =< 96) andalso (string_find(Acc, "\n", 0) < 0)),
            Inline = case al_truthy(CanIn) of
                true -> ("(lambda " ++ PsS ++ ": " ++ Acc ++ ")(" ++ ArgS ++ ")");
                false -> ""
            end,
            case (al_truthy(CanIn) andalso (al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
                true -> xar_py_iife_chain(al_cdr(Frames), Inline);
                false -> xar_py_iife_chain_ml(lists:reverse(Frames), Acc, 0, nil, nil)
            end
    end.

%% Check whether a sequence of rendered items contains any newline or exceeds LIMIT columns on one line.
% -spec xar_list_needs_wrap_p(xar_strlist(), integer(), integer()) -> boolean().
xar_list_needs_wrap_p(Items, Total, Limit) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> (Total > Limit);
        false ->
            It = al_car(Items),
            case (string_find(It, "\n", 0) >= 0) of
                true -> true;
                false ->
                    NextTot = al_wrap((Total + al_wrap((al_len(It) + case al_null(al_cdr(Items)) of
    true -> 0;
    false -> 2
end)))),
                    case (NextTot > Limit) of
                        true -> true;
                        false -> xar_list_needs_wrap_p(al_cdr(Items), NextTot, Limit)
                    end
            end
    end.

%% Render wrapped delimited items one per indented line, optionally omitting the trailing comma on the last item.
% -spec xar_fmt_delim_items_loop(xar_strlist(), string(), boolean(), xar_strlist()) -> string().
xar_fmt_delim_items_loop(Items, Unit, Trail, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            It = xar_indent_cont(al_car(Items), Unit),
            Rem = al_cdr(Items),
            EndS = case ((not (Rem =:= nil orelse Rem =:= [])) orelse al_truthy(Trail)) of
                true -> ",\n";
                false -> "\n"
            end,
            xar_fmt_delim_items_loop(Rem, Unit, Trail, al_cons((Unit ++ It ++ EndS), Acc))
    end.

%% Return true when any rendered item exceeds `cap` bytes (preventing O(D^3) repeated indentation on deep trees).
% local
% -spec xar_any_item_over_p(xar_strlist(), integer()) -> boolean().
xar_any_item_over_p(Items, Cap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> nil;
        false -> case (al_len(al_car(Items)) > Cap) of
            true -> true;
            false -> xar_any_item_over_p(al_cdr(Items), Cap)
        end
    end.

%% Format OPEN + ITEMS + CLOSE inline when short and single-line, or wrapped across indented lines when long.
% -spec xar_fmt_delim(string(), string(), xar_strlist(), string(), boolean(), integer()) -> string().
xar_fmt_delim(Open, Close, Items, Unit, Trail, Limit) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> (Open ++ Close);
        false -> case (al_null(al_cdr(Items)) andalso (string_find(al_car(Items), "\n", 0) < 0)) of
            true -> (Open ++ al_car(Items) ++ Close);
            false -> case al_truthy(xar_any_item_over_p(Items, 8192)) of
                true -> (Open ++ string_join(Items, ", ") ++ Close);
                false -> case al_truthy(xar_list_needs_wrap_p(Items, al_wrap((al_len(Open) + al_len(Close))), Limit)) of
                    true -> (Open ++ "\n" ++ xar_fmt_delim_items_loop(Items, Unit, Trail, nil) ++ Close);
                    false -> (Open ++ string_join(Items, ", ") ++ Close)
                end
            end
        end
    end.

%% Scan bytes of a rendered token to reject whitespace, commas, semicolons, and bracket delimiters.
% local
% -spec xar_simple_scalar_atom_loop(string(), integer(), integer()) -> boolean().
xar_simple_scalar_atom_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 10) orelse
                (Cc =:= 13) orelse
                (Cc =:= 9) orelse
                (Cc =:= 32) orelse
                (Cc =:= 40) orelse
                (Cc =:= 41) orelse
                (Cc =:= 44) orelse
                (Cc =:= 59) orelse
                (Cc =:= 91) orelse
                (Cc =:= 93) orelse
                (Cc =:= 123) orelse
                (Cc =:= 125)) of
                true -> nil;
                false -> xar_simple_scalar_atom_loop(S, al_wrap((I + 1)), N)
            end
    end.

%% True when S is a short (1..24 byte), single-line scalar token free of delimiters and whitespace.
% -spec xar_simple_scalar_atom_p(string()) -> boolean().
xar_simple_scalar_atom_p(S) ->
    N = al_len(S),
    case (N > 0) of
        true ->
            case (N =< 24) of true -> xar_simple_scalar_atom_loop(S, 0, N); false -> nil end;
        false -> nil
    end.

%% True when every rendered item in ITEMS satisfies `xar-simple-scalar-atom-p`.
% local
% -spec xar_all_simple_scalar_atoms_p(xar_strlist()) -> boolean().
xar_all_simple_scalar_atoms_p(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false -> case al_truthy(xar_simple_scalar_atom_p(al_car(Items))) of
            true -> xar_all_simple_scalar_atoms_p(al_cdr(Items));
            false -> nil
        end
    end.

%% Pack short scalar items onto indented lines up to PLIM columns per line, preserving commas and trailing-comma policy.
% local
% -spec xar_fmt_delim_packed_loop(xar_strlist(), string(), boolean(), integer(), integer(), xar_strlist(), integer(), xar_strlist()) -> string().
xar_fmt_delim_packed_loop(Items, Unit, Trail, Plim, Ulen, Cur, CurLen, Lines) ->
    case (Items =:= nil orelse Items =:= []) of
        true ->
            case (Cur =:= nil orelse Cur =:= []) of
                true -> bytes_concat(lists:reverse(Lines));
                false ->
                    LastLine = (Unit ++ string_join(lists:reverse(Cur), ", ") ++ case al_truthy(Trail) of
    true -> ",\n";
    false -> "\n"
end),
                    bytes_concat(lists:reverse(al_cons(LastLine, Lines)))
            end;
        false ->
            It = al_car(Items),
            Rem = al_cdr(Items),
            Ilen = al_len(It),
            CommaLen = case ((not (Rem =:= nil orelse Rem =:= [])) orelse al_truthy(Trail)) of
                true -> 1;
                false -> 0
            end,
            case (Cur =:= nil orelse Cur =:= []) of
                true -> xar_fmt_delim_packed_loop(Rem, Unit, Trail, Plim, Ulen, [It], al_wrap((Ulen + Ilen)), Lines);
                false ->
                    CandLen = al_wrap((CurLen + al_wrap((2 + Ilen)))),
                    case (al_wrap((CandLen + CommaLen)) =< Plim) of
                        true -> xar_fmt_delim_packed_loop(Rem, Unit, Trail, Plim, Ulen, al_cons(It, Cur), CandLen, Lines);
                        false ->
                            Line = (Unit ++ string_join(lists:reverse(Cur), ", ") ++ ",\n"),
                            xar_fmt_delim_packed_loop(
                                Rem,
                                Unit,
                                Trail,
                                Plim,
                                Ulen,
                                [It],
                                al_wrap((Ulen + Ilen)),
                                al_cons(Line, Lines)
                            )
                    end
            end
    end.

%% Format OPEN + ITEMS + CLOSE like `xar-fmt-delim`, packing 4+ short scalar items onto compact wrapped lines.
% -spec xar_fmt_delim_packed(string(), string(), xar_strlist(), string(), boolean(), integer()) -> string().
xar_fmt_delim_packed(Open, Close, Items, Unit, Trail, Limit) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> (Open ++ Close);
        false -> case (al_null(al_cdr(Items)) andalso (string_find(al_car(Items), "\n", 0) < 0)) of
            true -> (Open ++ al_car(Items) ++ Close);
            false -> case al_truthy(xar_any_item_over_p(Items, 8192)) of
                true -> (Open ++ string_join(Items, ", ") ++ Close);
                false -> case (not al_truthy(xar_list_needs_wrap_p(Items, al_wrap((al_len(Open) + al_len(Close))), Limit))) of
                    true -> (Open ++ string_join(Items, ", ") ++ Close);
                    false -> case ((xar_proper_list_len(Items) >= 4) andalso al_truthy(xar_all_simple_scalar_atoms_p(Items))) of
                        true -> Plim = case (Limit > 80) of
                            true -> 80;
                            false -> Limit
                        end,
                        (Open ++ "\n" ++ xar_fmt_delim_packed_loop(Items, Unit, Trail, Plim, al_len(Unit), nil, 0, nil) ++ Close);
                        false -> (Open ++ "\n" ++ xar_fmt_delim_items_loop(Items, Unit, Trail, nil) ++ Close)
                    end
                end
            end
        end
    end.

%% Render wrapped binary-operator operands with trailing OP and no newline before `)` so Go ASI, JS/TS, Rust, Python, and Erlang all parse cleanly.
% -spec xar_fmt_bin_chain_loop(xar_strlist(), string(), string(), boolean(), xar_strlist()) -> string().
xar_fmt_bin_chain_loop(Parts, Op, Unit, First, Acc) ->
    case (Parts =:= nil orelse Parts =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            It = xar_indent_cont(al_car(Parts), Unit),
            Rem = al_cdr(Parts),
            Pfx = case al_truthy(First) of
                true -> "(";
                false -> Unit
            end,
            EndS = case (Rem =:= nil orelse Rem =:= []) of
                true -> ")";
                false -> (" " ++ Op ++ "\n")
            end,
            xar_fmt_bin_chain_loop(Rem, Op, Unit, nil, al_cons((Pfx ++ It ++ EndS), Acc))
    end.

%% Format an n-ary logical operator chain inline when short, or wrapped inside parens with trailing operators when long.
% -spec xar_fmt_bin_chain(xar_strlist(), string(), string(), integer()) -> string().
xar_fmt_bin_chain(Parts, Op, Unit, Limit) ->
    Sep = (" " ++ Op ++ " "),
    Np = xar_proper_list_len(Parts),
    Gaps = case (Np > 1) of
        true -> al_wrap((Np - 1));
        false -> 0
    end,
    case (not al_truthy(xar_list_needs_wrap_p(Parts, al_wrap((2 + al_wrap((al_len(Op) * Gaps)))), Limit))) of
        true -> ("(" ++ string_join(Parts, Sep) ++ ")");
        false -> xar_fmt_bin_chain_loop(Parts, Op, Unit, true, nil)
    end.

%% Scan string S for any newline occurring at delimiter depth 0 outside quoted string literals.
% -spec xar_has_depth0_nl_loop(string(), integer(), integer(), integer(), integer(), boolean()) -> boolean().
xar_has_depth0_nl_loop(S, I, N, Depth, InStr, Esc) ->
    case (I >= N) of
        true -> nil;
        false ->
            Cc = al_at(S, I),
            case (not (InStr =:= 0)) of
                true -> case al_truthy(Esc) of
                    true -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, InStr, nil);
                    false -> case (Cc =:= 92) of
                        true -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, InStr, true);
                        false -> case (Cc =:= InStr) of
                            true -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, 0, nil);
                            false -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, InStr, nil)
                        end
                    end
                end;
                false -> case ((Cc =:= 34) orelse (Cc =:= 39)) of
                    true -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, Cc, nil);
                    false -> case ((Cc =:= 40) orelse (Cc =:= 91) orelse (Cc =:= 123)) of
                        true -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)), 0, nil);
                        false -> case ((Cc =:= 41) orelse (Cc =:= 93) orelse (Cc =:= 125)) of
                            true -> xar_has_depth0_nl_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                case (Depth > 0) of
                                    true -> al_wrap((Depth - 1));
                                    false -> 0
                                end,
                                0,
                                nil
                            );
                            false -> case ((Cc =:= 10) andalso (Depth =:= 0)) of
                                true -> true;
                                false -> xar_has_depth0_nl_loop(S, al_wrap((I + 1)), N, Depth, 0, nil)
                            end
                        end
                    end
                end
            end
    end.

%% Parenthesize a multi-line Python condition whenever a newline occurs at delimiter depth 0 so `if`/`elif`/`case` headers stay syntax-valid.
% -spec xar_wrap_py_cond(string()) -> string().
xar_wrap_py_cond(C) ->
    case (string_find(C, "\n", 0) < 0) of
        true -> C;
        false -> case al_truthy(xar_has_depth0_nl_loop(C, 0, al_len(C), 0, 0, nil)) of
            true -> ("(\n    " ++ xar_indent_cont(C, "    ") ++ "\n)");
            false -> C
        end
    end.

%% Convert a 0..15 nibble into its lowercase ASCII hexadecimal byte.
% -spec xar_hex_nibble(integer()) -> string().
xar_hex_nibble(V) ->
    case (V < 10) of
        true -> bytes_byte(al_wrap((48 + V)));
        false -> bytes_byte(al_wrap((87 + V)))
    end.

%% Escape quotes, backslashes, and ASCII control bytes for double-quoted target string literals.
% -spec xar_escape_ctrl(integer()) -> string().
xar_escape_ctrl(Cc) ->
    case Cc of
        10 -> "\\n";
        13 -> "\\r";
        9 -> "\\t";
        34 -> "\\\"";
        92 -> "\\\\";
        _ -> ("\\x" ++ xar_hex_nibble(((Cc bsr 4) band 15)) ++ xar_hex_nibble((Cc band 15)))
    end.

%% Tail-recursively slice and escape a byte string into a double-quoted host string literal.
% -spec xar_escape_str_loop(string(), integer(), integer(), integer(), xar_strlist()) -> string().
xar_escape_str_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = xar_core_m_flush(S, Seg, I, Acc),
            bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", Acc2))));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                true ->
                    Acc2_1 = xar_core_m_flush(S, Seg, I, Acc),
                    xar_escape_str_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(xar_escape_ctrl(Cc), Acc2_1));
                false -> xar_escape_str_loop(S, al_wrap((I + 1)), N, Seg, Acc)
            end
    end.

%% Render an Alien string as a double-quoted literal with standard escapes for quotes, backslashes,
%% and control bytes.
% -spec xar_escape_str(string()) -> string().
xar_escape_str(S) ->
    xar_escape_str_loop(S, 0, al_len(S), 0, nil).

%% ---- non-UTF-8 string bytes -------------------------------------------------------------------------------------
%% Alien strings are byte strings. Python/JS/TS/Rust source must be valid UTF-8, so every byte of the rendered text that
%% is not part of a well-formed UTF-8 sequence is written as an escape: Python/JS/TS use the surrogateescape convention
%% the views' al_* helpers already assume (byte 0xB -> U+DC<B>, `\udcXX`); Rust (str literals cannot hold raw bytes)
%% uses U+FFFD (`\u{FFFD}`), a documented lossy view. Well-formed sequences pass through untouched.
%% Verify that a byte at the given index is in bounds and within an inclusive UTF-8 byte range.
xar_cont_p(S, I, N, Lo, Hi) ->
    ((I < N) andalso (al_at(S, I) >= Lo) andalso (al_at(S, I) =< Hi)).

%% Return the valid UTF-8 sequence length (1..4) starting at the current offset, or 0 for
%% ill-formed/surrogate/overlong bytes.
xar_utf8_seq_len(S, I, N) ->
    C = al_at(S, I),
    case (C < 128) of
        true -> 1;
        false -> case ((C >= 194) andalso (C =< 223)) of
            true -> case al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 128, 191)) of
                true -> 2;
                false -> 0
            end;
            false -> case (C =:= 224) of
                true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 160, 191)) andalso
                    al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191))) of
                    true -> 3;
                    false -> 0
                end;
                false -> case (C =:= 237) of
                    true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 128, 159)) andalso
                        al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191))) of
                        true -> 3;
                        false -> 0
                    end;
                    false -> case ((C >= 225) andalso (C =< 239)) of
                        true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                            al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191))) of
                            true -> 3;
                            false -> 0
                        end;
                        false -> case (C =:= 240) of
                            true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 144, 191)) andalso
                                al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                al_truthy(xar_cont_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                true -> 4;
                                false -> 0
                            end;
                            false -> case ((C >= 241) andalso (C =< 243)) of
                                true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 128, 191)) andalso
                                    al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                    al_truthy(xar_cont_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                    true -> 4;
                                    false -> 0
                                end;
                                false -> case (C =:= 244) of
                                    true -> case (al_truthy(xar_cont_p(S, al_wrap((I + 1)), N, 128, 143)) andalso
                                        al_truthy(xar_cont_p(S, al_wrap((I + 2)), N, 128, 191)) andalso
                                        al_truthy(xar_cont_p(S, al_wrap((I + 3)), N, 128, 191))) of
                                        true -> 4;
                                        false -> 0
                                    end;
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Format an isolated non-UTF-8 byte as `\udcXX` surrogateescape (Py/JS/TS) or `\u{FFFD}` (Rust).
xar_bad_byte_esc(C, Lang) ->
    case (Lang =:= "rust") of
        true -> "\\u{FFFD}";
        false -> ("\\udc" ++ xar_hex_nibble(((C bsr 4) band 15)) ++ xar_hex_nibble((C band 15)))
    end.

%% Format a 2- or 3-byte UTF-8 bidi control sequence as a Rust `\u{XXXX}` or Py/JS/TS `\uXXXX` escape.
% local
% -spec xar_bidi_esc(string(), integer(), integer(), string()) -> string().
xar_bidi_esc(S, I, Bk, Lang) ->
    C0 = al_at(S, I),
    C1 = al_at(S, al_wrap((I + 1))),
    Cp = case (Bk =:= 2) of
        true -> (al_wrap(((C0 band 31) bsl 6)) bor (C1 band 63));
        false -> ((al_wrap(((C0 band 15) bsl 12)) bor al_wrap(((C1 band 63) bsl 6))) bor (al_at(S, al_wrap((I + 2))) band 63))
    end,
    H = (xar_hex_nibble(((Cp bsr 12) band 15)) ++ xar_hex_nibble(((Cp bsr 8) band 15)) ++ xar_hex_nibble(((Cp bsr 4) band 15)) ++ xar_hex_nibble((Cp band 15))),
    case (Lang =:= "rust") of
        true -> ("\\u{" ++ H ++ "}");
        false -> ("\\u" ++ H)
    end.

%% SWAR fast-path scanning 4 bytes at a time with `0x80808080` to skip pure-ASCII spans in string literals.
xar_ascii_scan4(S, I, Lim) ->
    case (I > Lim) of
        true -> I;
        false -> case ((bytes_u32_at(S, I) band 2155905152) =:= 0) of
            true -> xar_ascii_scan4(S, al_wrap((I + 4)), Lim);
            false -> I
        end
    end.

%% Find the first non-ASCII byte (>= 128) at or after `i` by combining 4-byte SWAR scanning with a scalar tail scan.
xar_find_non_ascii(S, I, N) ->
    I0 = xar_ascii_scan4(S, I, al_wrap((N - 4))),
    xar_find_non_ascii_tail(S, I0, N).

%% Finish scanning for a byte >= 128 one byte at a time after `xar-ascii-scan4` stops at a high bit or the final <4 bytes.
xar_find_non_ascii_tail(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) >= 128) of
            true -> I;
            false -> xar_find_non_ascii_tail(S, al_wrap((I + 1)), N)
        end
    end.

%% Find the next NUL once per span; n is the sentinel when no more remain.
% local
% -spec xar_find_nul(string(), integer(), integer()) -> integer().
xar_find_nul(S, I, N) ->
    P = bytes_find_byte(S, I, 0),
    case (P < 0) of
        true -> N;
        false -> P
    end.

%% Preserve valid UTF-8, escaping malformed bytes and replacing raw NULs without rescanning the suffix.
% local
% -spec xar_fix_bytes_loop(string(), integer(), integer(), integer(), integer(), string(), xar_strlist()) -> string().
xar_fix_bytes_loop(S, I, N, Seg, Nul, Lang, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false -> bytes_concat(lists:reverse(xar_core_m_flush(S, Seg, N, Acc)))
            end;
        false ->
            C = al_at(S, I),
            case (C =:= 0) of
                true -> Next = al_wrap((I + 1)),
                xar_fix_bytes_loop(
                    S,
                    Next,
                    N,
                    Next,
                    xar_find_nul(S, Next, N),
                    Lang,
                    al_cons("?", xar_core_m_flush(S, Seg, I, Acc))
                );
                false -> case (C < 128) of
                    true -> xar_fix_bytes_loop(S, xar_find_non_ascii(S, al_wrap((I + 1)), Nul), N, Seg, Nul, Lang, Acc);
                    false -> Bk = xar_cpp_bidi_len(S, I, N),
                    case (Bk > 0) of
                        true ->
                            xar_fix_bytes_loop(
                                S,
                                al_wrap((I + Bk)),
                                N,
                                al_wrap((I + Bk)),
                                Nul,
                                Lang,
                                al_cons(xar_bidi_esc(S, I, Bk, Lang), xar_core_m_flush(S, Seg, I, Acc))
                            );
                        false ->
                            K = xar_utf8_seq_len(S, I, N),
                            case (K > 0) of
                                true -> xar_fix_bytes_loop(S, al_wrap((I + K)), N, Seg, Nul, Lang, Acc);
                                false ->
                                    xar_fix_bytes_loop(
                                        S,
                                        al_wrap((I + 1)),
                                        N,
                                        al_wrap((I + 1)),
                                        Nul,
                                        Lang,
                                        al_cons(xar_bad_byte_esc(C, Lang), xar_core_m_flush(S, Seg, I, Acc))
                                    )
                            end
                    end
                end
            end
    end.

%% Sanitize rendered target source so every non-UTF-8 byte becomes a valid host escape sequence and
%% zero raw NUL bytes remain.
% -spec xar_fix_bytes(string(), string()) -> string().
xar_fix_bytes(S, Lang) ->
    N = al_len(S),
    Nul = xar_find_nul(S, 0, N),
    P = xar_find_non_ascii(S, 0, Nul),
    case (P >= N) of
        true -> S;
        false -> xar_fix_bytes_loop(S, P, N, 0, Nul, Lang, nil)
    end.

%% Tail-recursively populate a unique map-backed membership set from a list of keys.
% !unique: M: (!map a bool), -> (!map a bool)
% -spec xar_list_to_set_loop(list(A), #{A => boolean()}) -> #{A => boolean()}.
xar_list_to_set_loop(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xar_list_to_set_loop(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Convert a list of keys into an O(1)-lookup map set.
% -spec xar_list_to_set(list(A)) -> #{A => boolean()}.
xar_list_to_set(Xs) ->
    xar_list_to_set_loop(Xs, #{}).

%% Tail-recursively copy vector elements from back to front into a cons list.
% -spec xar_vec_to_list_loop(list(A), integer(), list(A)) -> list(A).
xar_vec_to_list_loop(V, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xar_vec_to_list_loop(V, al_wrap((I - 1)), al_cons(al_at(V, I), Acc))
    end.

%% Convert a vector into a proper list preserving element order.
% -spec xar_vec_to_list(list(A)) -> list(A).
xar_vec_to_list(V) ->
    xar_vec_to_list_loop(V, al_wrap((al_len(V) - 1)), nil).

%% Detect the 3-byte UTF-8 U+2028/U+2029 line/paragraph separators (E2 80 A8/A9) that start at byte I.
% local
% -spec xar_core_m_ls_ps_p(any(), any(), any(), any()) -> boolean().
xar_core_m_ls_ps_p(S, I, N, Cc) ->
    ((Cc =:= 226) andalso
        (al_wrap((I + 2)) < N) andalso
        (al_at(S, al_wrap((I + 1))) =:= 128) andalso
        ((al_at(S, al_wrap((I + 2))) =:= 168) orelse (al_at(S, al_wrap((I + 2))) =:= 169))).

%% Collapse whitespace (including UTF-8 U+2028/U+2029), replace NUL and ill-formed UTF-8 bytes, and
%% truncate to 120 bytes for `--annotate` comments.
xar_compact_str_loop(S, I, N, Seg, Acc, LastWs) ->
    case ((I >= N) orelse (I >= 120)) of
        true ->
            Acc2 = xar_core_m_flush(S, Seg, I, Acc),
            Out = case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0) andalso (I >= N)) of
                true -> S;
                false -> bytes_concat(lists:reverse(Acc2))
            end,
            case (I < N) of
                true -> (Out ++ "...");
                false -> Out
            end;
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 0) of
                true -> Acc2_1 = xar_core_m_flush(S, Seg, I, Acc),
                xar_compact_str_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons("?", Acc2_1), nil);
                false -> case al_truthy(xar_core_m_ls_ps_p(S, I, N, Cc)) of
                    true -> Acc2_2 = xar_core_m_flush(S, Seg, I, Acc),
                    xar_compact_str_loop(
                        S,
                        al_wrap((I + 3)),
                        N,
                        al_wrap((I + 3)),
                        case al_truthy(LastWs) of
                            true -> Acc2_2;
                            false -> al_cons(" ", Acc2_2)
                        end,
                        true
                    );
                    false -> case ((Cc =:= 10) orelse (Cc =:= 13) orelse (Cc =:= 9) orelse (Cc =:= 32)) of
                        true -> Acc2_3 = xar_core_m_flush(S, Seg, I, Acc),
                        xar_compact_str_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((I + 1)),
                            case al_truthy(LastWs) of
                                true -> Acc2_3;
                                false -> al_cons(" ", Acc2_3)
                            end,
                            true
                        );
                        false -> case (Cc >= 128) of
                            true -> Bk = xar_cpp_bidi_len(S, I, N),
                            case (Bk > 0) of
                                true ->
                                    Acc2_4 = xar_core_m_flush(S, Seg, I, Acc),
                                    xar_compact_str_loop(S, al_wrap((I + Bk)), N, al_wrap((I + Bk)), al_cons("?", Acc2_4), nil);
                                false ->
                                    K = xar_utf8_seq_len(S, I, N),
                                    case (K > 0) of
                                        true -> xar_compact_str_loop(S, al_wrap((I + K)), N, Seg, Acc, nil);
                                        false ->
                                            Acc2_5 = xar_core_m_flush(S, Seg, I, Acc),
                                            xar_compact_str_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons("?", Acc2_5), nil)
                                    end
                            end;
                            false -> xar_compact_str_loop(S, al_wrap((I + 1)), N, Seg, Acc, nil)
                        end
                    end
                end
            end
    end.

%% Strip line breaks (including U+2028/U+2029), NUL bytes, bidi control characters, and ill-formed UTF-8 bytes, and break `*/`
%% and `/*` inside block comments so rendered comments stay syntactically safe across all targets (including Rust nested comments).
xar_sanitize_comment_loop(S, I, N, Seg, IsBlock, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false -> bytes_concat(lists:reverse(xar_core_m_flush(S, Seg, I, Acc)))
            end;
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 0) of
                true -> Acc2 = xar_core_m_flush(S, Seg, I, Acc),
                xar_sanitize_comment_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), IsBlock, al_cons("?", Acc2));
                false -> case ((Cc =:= 10) orelse (Cc =:= 13)) of
                    true -> Acc2_1 = xar_core_m_flush(S, Seg, I, Acc),
                    xar_sanitize_comment_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), IsBlock, al_cons(" ", Acc2_1));
                    false -> case al_truthy(xar_core_m_ls_ps_p(S, I, N, Cc)) of
                        true -> Acc2_2 = xar_core_m_flush(S, Seg, I, Acc),
                        xar_sanitize_comment_loop(S, al_wrap((I + 3)), N, al_wrap((I + 3)), IsBlock, al_cons(" ", Acc2_2));
                        false -> case (al_truthy(IsBlock) andalso
                            (al_wrap((I + 1)) < N) andalso
                            al_truthy(begin
                                D = al_at(S, al_wrap((I + 1))),
                                (((Cc =:= 42) andalso (D =:= 47)) orelse ((Cc =:= 47) andalso (D =:= 42)))
                            end)) of
                            true -> Acc2_3 = xar_core_m_flush(S, Seg, al_wrap((I + 1)), Acc),
                            xar_sanitize_comment_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), IsBlock, al_cons(" ", Acc2_3));
                            false -> case (Cc >= 128) of
                                true -> Bk = xar_cpp_bidi_len(S, I, N),
                                case (Bk > 0) of
                                    true ->
                                        Acc2_4 = xar_core_m_flush(S, Seg, I, Acc),
                                        xar_sanitize_comment_loop(S, al_wrap((I + Bk)), N, al_wrap((I + Bk)), IsBlock, al_cons("?", Acc2_4));
                                    false ->
                                        K = xar_utf8_seq_len(S, I, N),
                                        case (K > 0) of
                                            true -> xar_sanitize_comment_loop(S, al_wrap((I + K)), N, Seg, IsBlock, Acc);
                                            false ->
                                                Acc2_5 = xar_core_m_flush(S, Seg, I, Acc),
                                                xar_sanitize_comment_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), IsBlock, al_cons("?", Acc2_5))
                                        end
                                end;
                                false -> xar_sanitize_comment_loop(S, al_wrap((I + 1)), N, Seg, IsBlock, Acc)
                            end
                        end
                    end
                end
            end
    end.

%% Make arbitrary text safe to embed inside a single-line or block comment in any target language.
xar_sanitize_comment(S, IsBlock) ->
    xar_sanitize_comment_loop(S, 0, al_len(S), 0, IsBlock, nil).

%% Format a single-line source annotation comment showing the original Alien S-expression for
%% `--annotate`.
xar_annotate_line(Form, Lang) ->
    case al_truthy(xar_t11_synth_def_p(Form)) of
        true -> "";
        false ->
            Pfx = case (Lang =:= "py") of
                true -> "# Alien: ";
                false -> case (Lang =:= "erl") of
                    true -> "% Alien: ";
                    false -> case (Lang =:= "compact") of
                        true -> "; Alien: ";
                        false -> "// Alien: "
                    end
                end
            end,
            Raw = format_sexp(xar_t11_src_view(Form)),
            Cmp = xar_compact_str_loop(Raw, 0, al_len(Raw), 0, nil, nil),
            (Pfx ++ Cmp ++ "\n")
    end.

%% True for a shared default function the Wave-T11 desugaring synthesized (a `def-` whose name has the
%% `-default-` stem), which `--annotate` must never present as user source.
% -spec xar_t11_synth_def_p(any()) -> boolean().
xar_t11_synth_def_p(Form) ->
    case (is_list(Form) andalso Form =/= []) of
        true ->
            case is_atom(al_car(Form)) of
                true ->
                    case (al_str(al_car(Form)) =:= "def-") of
                        true ->
                            case al_pairp(al_cdr(Form)) of
                                true ->
                                    begin
                                        H = al_car(al_cdr(Form)),
                                        (string_find(
    string:lowercase(al_str(case (is_list(H) andalso H =/= []) of
        true -> al_car(H);
        false -> H
    end)),
    "-default-",
    0
) >= 0)
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Source view of a prepared form for `--annotate`: drop internal markers and synthesized default
%% stubs, and spell checked numeric helper calls back as the arithmetic they stand for.
xar_t11_src_view(Form) ->
    case (not (is_list(Form) andalso Form =/= [])) of
        true -> Form;
        false -> case (al_truthy(xar_proper_list_p(Form)) andalso
            al_truthy(xar_impl_form_p(Form)) andalso
            (not al_null(xar_impl_default_stub_lows(Form)))) of
            true -> xar_t11_src_view_list(
                xar_filter(
                    Form,
                    fun(D) -> (not (al_truthy(xar_t11_marker_p(D)) orelse
                        ((is_list(D) andalso D =/= []) andalso
                            al_truthy(xar_np_def_p(D)) andalso
                            al_truthy(xar_impl_member_stub_p(Form, D))))) end
                ),
                nil
            );
            false -> case (is_atom(al_car(Form)) andalso al_truthy(xar_t11_helper_op(al_str(al_car(Form))))) of
                true -> Op = xar_t11_helper_op(al_str(al_car(Form))),
                Args = xar_t11_src_view_list(al_cdr(Form), nil),
                case ((Op =:= "from") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> al_car(Args);
                    false -> case ((is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_car(Args)) andalso
                        is_atom(al_car(al_car(Args))) andalso
                        (al_str(al_car(al_car(Args))) =:= Op) andalso
                        al_truthy(xar_str_in_list_p(Op, ["+", "-", "*"]))) of
                        true -> al_cons(al_car(al_car(Args)), xar_append_fast(al_cdr(al_car(Args)), al_cdr(Args)));
                        false -> al_cons(al_sym(Op), Args)
                    end
                end;
                false -> xar_t11_src_view_list(Form, nil)
            end
        end
    end.

%% Map `xar-t11-src-view` over a proper or dotted list while dropping internal Wave-T11 markers.
% local
xar_t11_src_view_list(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> xar_rev_append(Acc, xar_t11_src_view(Xs));
        false -> case al_truthy(xar_t11_marker_p(al_car(Xs))) of
            true -> xar_t11_src_view_list(al_cdr(Xs), Acc);
            false -> xar_t11_src_view_list(al_cdr(Xs), al_cons(xar_t11_src_view(al_car(Xs)), Acc))
        end
    end.

%% Source operator of a checked numeric helper name (`al-int-add` -> `+`), or `nil`.
% local
% -spec xar_t11_helper_op(string()) -> any().
xar_t11_helper_op(Nm) ->
    case al_truthy(xar_str_eq2(Nm, "al-int-add", "al-num-add")) of
        true -> "+";
        false -> case al_truthy(xar_str_eq2(Nm, "al-int-sub", "al-num-sub")) of
            true -> "-";
            false -> case al_truthy(xar_str_eq2(Nm, "al-int-mul", "al-num-mul")) of
                true -> "*";
                false -> case (Nm =:= "al-num-from") of
                    true -> "from";
                    false -> case (Nm =:= "al-num-lt") of
                        true -> "<";
                        false -> case (Nm =:= "al-num-gt") of
                            true -> ">";
                            false -> case (Nm =:= "al-num-le") of
                                true -> "<=";
                                false -> case (Nm =:= "al-num-ge") of
                                    true -> ">=";
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return the byte offset immediately after an optional Unix `#!` shebang line at offset 0 (0 if absent).
xar_skip_shebang(S, N) ->
    case ((N >= 2) andalso (al_at(S, 0) =:= 35) andalso (al_at(S, 1) =:= 33)) of
        true ->
            Nl = bytes_find_byte(S, 2, 10),
            case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end;
        false -> 0
    end.

%% Advance past ASCII whitespace and `;`-to-newline comments during raw-source scanning.
xar_skip_ws(S, Idx, N) ->
    P = bytes_skip_ws(S, Idx),
    case (P >= N) of
        true -> N;
        false -> case (al_at(S, P) =:= 59) of
            true -> Nl = bytes_find_byte(S, al_wrap((P + 1)), 10),
            case (Nl < 0) of
                true -> N;
                false -> xar_skip_ws(S, al_wrap((Nl + 1)), N)
            end;
            false -> P
        end
    end.

%% Locate the first backslash before a closing quote, or return -1 when the string needs no
%% unescaping.
xar_find_bs_before(S, Idx, End) ->
    case (Idx >= End) of
        true -> -1;
        false -> case (al_at(S, Idx) =:= 92) of
            true -> Idx;
            false -> xar_find_bs_before(S, al_wrap((Idx + 1)), End)
        end
    end.

%% |...| raw-text token scanner for the span-preserving rewriters below: at a token start `|` the token runs to the matching
%% unescaped `|` (backslash escapes the next byte), exactly like the compiler's reader; elsewhere `|` is an ordinary atom byte.
xar_bar_end(S, I, N) ->
    case (I >= N) of
        true -> N;
        false ->
            C = al_at(S, I),
            case (C =:= 92) of
                true -> xar_bar_end(S, al_wrap((I + 2)), N);
                false -> case (C =:= 124) of
                    true -> al_wrap((I + 1));
                    false -> xar_bar_end(S, al_wrap((I + 1)), N)
                end
            end
    end.

%% Return the end offset of an atom token, matching `|...|` escaped symbols identically to the
%% compiler reader.
xar_atom_end(S, I, N, From) ->
    case (al_at(S, I) =:= 124) of
        true -> xar_bar_end(S, al_wrap((I + 1)), N);
        false -> bytes_scan_atom(S, From)
    end.

%% Skip a balanced S-expression body (starting with `depth >= 1` inside `(`) using native scanners.
% local
% -spec xar_fast_skip_sexpr(string(), integer(), integer(), integer()) -> integer().
xar_fast_skip_sexpr(Src, Idx, N, Depth) ->
    P = bytes_skip_ws(Src, Idx),
    case (P >= N) of
        true -> N;
        false ->
            Cc = al_at(Src, P),
            case (Cc =:= 41) of
                true -> case (Depth =< 1) of
                    true -> al_wrap((P + 1));
                    false -> xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, al_wrap((Depth - 1)))
                end;
                false -> case (Cc =:= 40) of
                    true -> xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, al_wrap((Depth + 1)));
                    false -> case (Cc =:= 59) of
                        true -> Nl = bytes_find_byte(Src, al_wrap((P + 1)), 10),
                        case (Nl < 0) of
                            true -> N;
                            false -> xar_fast_skip_sexpr(Src, al_wrap((Nl + 1)), N, Depth)
                        end;
                        false -> case (Cc =:= 34) of
                            true -> xar_fast_skip_sexpr(Src, xar_cs_skip_str(Src, al_wrap((P + 1)), N), N, Depth);
                            false -> case (Cc =:= 124) of
                                true -> xar_fast_skip_sexpr(Src, xar_bar_end(Src, al_wrap((P + 1)), N), N, Depth);
                                false -> case ((Cc =:= 35) andalso (al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 40)) of
                                    true -> xar_fast_skip_sexpr(Src, al_wrap((P + 2)), N, al_wrap((Depth + 1)));
                                    false -> case ((Cc =:= 39) orelse (Cc =:= 96)) of
                                        true -> xar_fast_skip_sexpr(Src, al_wrap((P + 1)), N, Depth);
                                        false -> case (Cc =:= 44) of
                                            true -> Step = case ((al_wrap((P + 1)) < N) andalso (al_at(Src, al_wrap((P + 1))) =:= 64)) of
                                                true -> 2;
                                                false -> 1
                                            end,
                                            xar_fast_skip_sexpr(Src, al_wrap((P + Step)), N, Depth);
                                            false -> End = bytes_scan_atom(Src, al_wrap((P + 1))),
                                            xar_fast_skip_sexpr(
                                                Src,
                                                case (End =< P) of
                                                    true -> al_wrap((P + 1));
                                                    false -> End
                                                end,
                                                N,
                                                Depth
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

%% Reader: the compiler's own builtin parse-lisp (authoritative). The only adaptation is the renderer's AST convention for
%% vector literals: #(a b) is carried as (__xa_vec_lit a b).
%% Tail-recursively rewrite vector literals inside a cons list (preserving dotted tails) into
%% `(__xa_vec_lit ...)` forms.
xar_vl_list(X, Acc) ->
    case (is_list(X) andalso X =/= []) of
        true -> xar_vl_list(al_cdr(X), al_cons(xar_vl(al_car(X)), Acc));
        false -> xar_rev_append(Acc, xar_vl(X))
    end.

%% Rewrite a parsed vector literal into the renderer's `(__xa_vec_lit elem ...)` AST representation.
xar_vl_vec(V, I, Acc) ->
    case (I < 0) of
        true -> al_cons('__xa_vec_lit', Acc);
        false -> xar_vl_vec(V, al_wrap((I - 1)), al_cons(xar_vl(al_at(V, I)), Acc))
    end.

%% Recursively adapt `parse-lisp` output by converting vector literals into `(__xa_vec_lit ...)` AST
%% nodes.
xar_vl(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> xar_vl_list(X, nil);
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> xar_vl_vec(X, al_wrap((al_len(X) - 1)), nil);
            false -> X
        end
    end.

%% the compiler's error messages start with a capital letter; this tool reports them lower-cased (its historical wording)
xar_lc_first(Msg) ->
    case (is_list(Msg) andalso (al_len(Msg) > 0)) of
        true -> (string:lowercase(al_sub(Msg, 0, 1)) ++ al_sub(Msg, 1, al_len(Msg)));
        false -> Msg
    end.

%% Zero-allocation check: does parsed AST contain any vector literal #( ... )?
xar_has_vec_loop(X) ->
    case (is_list(X) andalso X =/= []) of
        true -> A = al_car(X),
        case ((is_tuple(A) andalso element(1, A) =:= al_vec) orelse
            ((is_list(A) andalso A =/= []) andalso al_truthy(xar_has_vec_loop(A)))) of
            true -> true;
            false -> xar_has_vec_loop(al_cdr(X))
        end;
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> true;
            false -> nil
        end
    end.

%% Push vector elements onto an explicit `#(expr call-depth total-depth)` worklist in O(1) stack.
% local
% -spec xar_ast_depth_push_vec(any(), integer(), integer(), integer(), any()) -> any().
xar_ast_depth_push_vec(V, I, D, T1, Stk) ->
    case (I < 0) of
        true -> Stk;
        false ->
            El = al_at(V, I),
            xar_ast_depth_push_vec(
                V,
                al_wrap((I - 1)),
                D,
                T1,
                case ((is_list(El) andalso El =/= []) orelse (is_tuple(El) andalso element(1, El) =:= al_vec)) of
                    true -> al_cons(al_vec([El, D, T1]), Stk);
                    false -> Stk
                end
            )
    end.

%% Push compound child `x` onto worklist `stk` at `(d, tot)` if it is a list or vector.
% local
% -spec xar_ast_depth_push(any(), integer(), integer(), any()) -> any().
xar_ast_depth_push(X, D, Tot, Stk) ->
    case ((is_list(X) andalso X =/= []) orelse (is_tuple(X) andalso element(1, X) =:= al_vec)) of
        true -> al_cons(al_vec([X, D, Tot]), Stk);
        false -> Stk
    end.

%% Push every `(cond ...)` clause onto worklist `stk`: tests increment call depth, clause bodies stay tail-flattened.
% local
% -spec xar_ast_depth_push_cond(any(), integer(), integer(), any()) -> any().
xar_ast_depth_push_cond(Cs, D, T1, Stk) ->
    case (not (is_list(Cs) andalso Cs =/= [])) of
        true -> xar_ast_depth_push(Cs, al_wrap((D + 1)), T1, Stk);
        false ->
            Cl = al_car(Cs),
            xar_ast_depth_push_cond(
                al_cdr(Cs),
                D,
                T1,
                case (is_list(Cl) andalso Cl =/= []) of
                    true -> xar_ast_depth_push(al_car(Cl), al_wrap((D + 1)), T1, xar_ast_depth_push(al_cdr(Cl), D, T1, Stk));
                    false -> xar_ast_depth_push(Cl, al_wrap((D + 1)), T1, Stk)
                end
            )
    end.

%% Return true when non-flattened AST call depth exceeds `cap` (2048) or total nesting exceeds `tot-cap` (8192) (O(1) stack).
%% Tail-flattened `if`/`cond` bodies, `cons` tails, `quote` payloads, and `#(...)` vectors count against `tot-cap` only.
% local
% -spec xar_ast_depth_exceeds_p(any(), integer(), integer()) -> boolean().
xar_ast_depth_exceeds_p(Stk, Cap, TotCap) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            Item = al_car(Stk),
            X = al_at(Item, 0),
            D = al_at(Item, 1),
            Tot = al_at(Item, 2),
            Rest = al_cdr(Stk),
            case ((D > Cap) orelse (Tot > TotCap)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> A = al_car(X),
                    B = al_cdr(X),
                    case ((A =:= 'if') andalso
                        (is_list(B) andalso B =/= []) andalso
                        al_pairp(al_cdr(B)) andalso
                        (al_null(al_cdr(al_cdr(B))) orelse
                            (al_pairp(al_cdr(al_cdr(B))) andalso al_null(al_cdr(al_cdr(al_cdr(B))))))) of
                        true -> S1 = case al_pairp(al_cdr(al_cdr(B))) of
                            true -> xar_ast_depth_push(al_car(al_cdr(al_cdr(B))), D, al_wrap((Tot + 1)), Rest);
                            false -> Rest
                        end,
                        S2 = xar_ast_depth_push(al_car(al_cdr(B)), D, al_wrap((Tot + 1)), S1),
                        S3 = xar_ast_depth_push(al_car(B), al_wrap((D + 1)), al_wrap((Tot + 1)), S2),
                        xar_ast_depth_exceeds_p(S3, Cap, TotCap);
                        false -> case ((A =:= 'cond') andalso (is_list(B) andalso B =/= [])) of
                            true -> xar_ast_depth_exceeds_p(xar_ast_depth_push_cond(B, D, al_wrap((Tot + 1)), Rest), Cap, TotCap);
                            false -> case ((A =:= cons) andalso
                                (is_list(B) andalso B =/= []) andalso
                                al_pairp(al_cdr(B)) andalso
                                al_null(al_cdr(al_cdr(B)))) of
                                true -> S1_1 = xar_ast_depth_push(al_car(al_cdr(B)), D, al_wrap((Tot + 1)), Rest),
                                S2_1 = xar_ast_depth_push(al_car(B), al_wrap((D + 1)), al_wrap((Tot + 1)), S1_1),
                                xar_ast_depth_exceeds_p(S2_1, Cap, TotCap);
                                false -> case ((A =:= quote) andalso (is_list(B) andalso B =/= []) andalso al_null(al_cdr(B))) of
                                    true -> xar_ast_depth_exceeds_p(xar_ast_depth_push(al_car(B), D, al_wrap((Tot + 1)), Rest), Cap, TotCap);
                                    false -> S1_2 = xar_ast_depth_push(B, D, Tot, Rest),
                                    S2_2 = xar_ast_depth_push(A, al_wrap((D + 1)), al_wrap((Tot + 1)), S1_2),
                                    xar_ast_depth_exceeds_p(S2_2, Cap, TotCap)
                                end
                            end
                        end
                    end;
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xar_ast_depth_exceeds_p(
                            xar_ast_depth_push_vec(X, al_wrap((al_len(X) - 1)), D, al_wrap((Tot + 1)), Rest),
                            Cap,
                            TotCap
                        );
                        false -> xar_ast_depth_exceeds_p(Rest, Cap, TotCap)
                    end
                end
            end
    end.

%% Parse Alien source via pure `try-parse-lisp`, enforcing AST nesting caps (2048 call / 8192 total), normalizing vector literals, and
%% lower-casing error text.
% -spec xar_parse_lisp(string()) -> xar_parseres().
xar_parse_lisp(Src) ->
    R = al_try_parse_lisp(Src),
    case (al_at(R, 0) =:= ok) of
        true ->
            Ast = al_at(R, 1),
            case al_truthy(xar_ast_depth_exceeds_p([al_vec([Ast, 0, 0])], 2048, 8192)) of
                true -> al_cons(nil, "AST nesting depth exceeds maximum (2048)");
                false ->
                    al_cons(true, case ((string_find(Src, "#(", 0) < 0) orelse (not al_truthy(xar_has_vec_loop(Ast)))) of
    true -> Ast;
    false -> xar_vl(Ast)
end)
            end;
        false -> al_cons(nil, xar_lc_first(al_at(R, 1)))
    end.

%% Reserved Python 3 keywords (including soft keywords `match`/`case`/`type`) that cannot be emitted
%% as bare identifiers.
% -spec xar_kw_py() -> map().
xar_kw_py() ->
    xar_list_to_set(
        [
            "False",
            "None",
            "True",
            "and",
            "as",
            "assert",
            "async",
            "await",
            "break",
            "class",
            "continue",
            "def",
            "del",
            "elif",
            "else",
            "except",
            "finally",
            "for",
            "from",
            "global",
            "if",
            "import",
            "in",
            "is",
            "lambda",
            "nonlocal",
            "not",
            "or",
            "pass",
            "raise",
            "return",
            "try",
            "while",
            "with",
            "yield",
            "match",
            "case",
            "type"
        ]
    ).

%% Reserved JavaScript/TypeScript keywords and strict-mode forbidden identifiers.
% -spec xar_kw_js() -> map().
xar_kw_js() ->
    xar_list_to_set(
        [
            "var",
            "let",
            "const",
            "function",
            "return",
            "class",
            "new",
            "delete",
            "in",
            "of",
            "default",
            "switch",
            "case",
            "break",
            "continue",
            "try",
            "catch",
            "finally",
            "throw",
            "typeof",
            "void",
            "this",
            "super",
            "import",
            "export",
            "null",
            "true",
            "false",
            "do",
            "while",
            "for",
            "if",
            "else",
            "with",
            "yield",
            "await",
            "async",
            "enum",
            "interface",
            "package",
            "private",
            "protected",
            "public",
            "static",
            "implements",
            "debugger",
            "arguments",
            "eval",
            "extends",
            "instanceof"
        ]
    ).

%% Reserved Rust keywords (including strict and reserved-for-future keywords).
% -spec xar_kw_rust() -> map().
xar_kw_rust() ->
    xar_list_to_set(
        [
            "fn",
            "let",
            "mut",
            "match",
            "if",
            "else",
            "loop",
            "while",
            "for",
            "in",
            "return",
            "struct",
            "enum",
            "impl",
            "trait",
            "pub",
            "use",
            "mod",
            "type",
            "const",
            "static",
            "ref",
            "move",
            "self",
            "Self",
            "super",
            "crate",
            "where",
            "as",
            "break",
            "continue",
            "true",
            "false",
            "async",
            "await",
            "dyn",
            "box",
            "extern",
            "unsafe",
            "abstract",
            "become",
            "do",
            "final",
            "macro",
            "override",
            "priv",
            "try",
            "typeof",
            "unsized",
            "virtual",
            "yield"
        ]
    ).

%% Return the reserved-keyword map for the selected target language.
% -spec xar_kw_map(string()) -> map().
xar_kw_map(Lang) ->
    case (Lang =:= "py") of
        true -> xar_kw_py();
        false -> case al_truthy(xar_str_eq2(Lang, "js", "ts")) of
            true -> xar_kw_js();
            false -> xar_kw_rust()
        end
    end.

%% Test whether an ASCII byte is alphanumeric or an underscore.
xar_is_alnum_or_under(Cc) ->
    (((Cc >= 97) andalso (Cc =< 122)) orelse
        ((Cc >= 65) andalso (Cc =< 90)) orelse
        ((Cc >= 48) andalso (Cc =< 57)) orelse
        (Cc =:= 95)).

%% Uppercase an ASCII lowercase letter byte while leaving other bytes unchanged.
xar_cap_cc(Cc) ->
    case ((Cc >= 97) andalso (Cc =< 122)) of
        true -> bytes_byte(al_wrap((Cc - 32)));
        false -> bytes_byte(Cc)
    end.

%% Return true for targets that use camelCase identifier sanitization (JS and TS).
xar_is_camel(Lang) ->
    xar_str_eq2(Lang, "js", "ts").

%% Map Lisp punctuation (`?`, `!`, `+`, `*`, `/`, `<`, `>`, `=`, `.`, `:`) to valid snake_case or
%% camelCase identifier tokens.
xar_san_special(Cc, Camel, HasOut) ->
    case Cc of
        63 -> case al_truthy(Camel) of
            true -> "P";
            false -> "_p"
        end;
        33 -> case al_truthy(Camel) of
            true -> "Bang";
            false -> "_bang"
        end;
        43 -> case al_truthy(Camel) of
            true -> "Plus";
            false -> "_plus_"
        end;
        42 -> case al_truthy(Camel) of
            true -> "Star";
            false -> "_star_"
        end;
        47 -> case al_truthy(Camel) of
            true -> "Div";
            false -> "_div_"
        end;
        60 -> case al_truthy(Camel) of
            true -> "Lt";
            false -> "_lt_"
        end;
        62 -> case al_truthy(Camel) of
            true -> "Gt";
            false -> "_gt_"
        end;
        61 -> case al_truthy(Camel) of
            true -> "Eq";
            false -> "_eq_"
        end;
        46 -> case al_truthy(Camel) of
            true -> "Dot";
            false -> "_dot_"
        end;
        58 -> "_";
        _ -> case al_truthy(HasOut) of
            true -> "_";
            false -> "_"
        end
    end.

%% Tail-recursively sanitize an Alien symbol into a valid snake_case or camelCase identifier, turning
%% `->` into `to`/`_to_`.
xar_san_loop(S, I, N, Seg, Camel, CapNext, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false -> bytes_concat(lists:reverse(xar_core_m_flush(S, Seg, I, Acc)))
            end;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                true -> Acc2 = xar_core_m_flush(S, Seg, I, Acc),
                Tok = case al_truthy(Camel) of
                    true ->
                        case (Acc2 =:= nil orelse Acc2 =:= []) of
                            true -> "to";
                            false -> "To"
                        end;
                    false -> "_to_"
                end,
                xar_san_loop(S, al_wrap((I + 2)), N, al_wrap((I + 2)), Camel, Camel, al_cons(Tok, Acc2));
                false -> case (Cc =:= 45) of
                    true -> Acc2_1 = xar_core_m_flush(S, Seg, I, Acc),
                    case al_truthy(Camel) of
                        true ->
                            xar_san_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                Camel,
                                (not (Acc2_1 =:= nil orelse Acc2_1 =:= [])),
                                case (Acc2_1 =:= nil orelse Acc2_1 =:= []) of
                                    true -> al_cons("_", Acc2_1);
                                    false -> Acc2_1
                                end
                            );
                        false -> xar_san_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Camel, nil, al_cons("_", Acc2_1))
                    end;
                    false -> case al_truthy(xar_is_alnum_or_under(Cc)) of
                        true -> case (al_truthy(CapNext) andalso (Cc >= 97) andalso (Cc =< 122)) of
                            true ->
                                Acc2_2 = xar_core_m_flush(S, Seg, I, Acc),
                                xar_san_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Camel, nil, al_cons(xar_cap_cc(Cc), Acc2_2));
                            false -> xar_san_loop(S, al_wrap((I + 1)), N, Seg, Camel, nil, Acc)
                        end;
                        false -> Acc2_3 = xar_core_m_flush(S, Seg, I, Acc),
                        Tok_1 = xar_san_special(Cc, Camel, (not (Acc2_3 =:= nil orelse Acc2_3 =:= []))),
                        xar_san_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Camel, nil, al_cons(Tok_1, Acc2_3))
                    end
                end
            end
    end.

%% Ensure a sanitized identifier is non-empty, does not start with a digit, and does not collide with
%% a target keyword.
xar_fix_ident_head(S, Kw) ->
    S1 = case (al_len(S) =:= 0) of
        true -> "_";
        false -> S
    end,
    C0 = al_at(S1, 0),
    S2 = case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("_" ++ S1);
        false -> S1
    end,
    case maps:is_key(S2, Kw) of
        true -> (S2 ++ "_");
        false -> S2
    end.

%% Find the byte index of the last `/` in a symbol name, or -1 if none exists.
xar_last_slash_loop(S, I, N, Last) ->
    case (I >= N) of
        true -> Last;
        false ->
            xar_last_slash_loop(
                S,
                al_wrap((I + 1)),
                N,
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Return the `mod/member` split index of a symbol name (its last `/`), or -1 for slash-free names and
%% the division operators `/`, `fx/` and `f64/`.
% local
xar_core_m_sym_slash(Raw, N) ->
    case ((Raw =:= "/") orelse
        (Raw =:= "fx/") orelse
        (Raw =:= "f64/") orelse
        (bytes_find_byte(Raw, 0, 47) < 0)) of
        true -> -1;
        false -> xar_last_slash_loop(Raw, 0, N, -1)
    end.

%% Split an optional `alias/` qualifier from head symbol HN, returning `(values prefix bare)` with `""` when unqualified.
% -spec xar_bare_head(string()) -> any().
xar_bare_head(Hn) ->
    N = al_len(Hn),
    Sl = xar_core_m_sym_slash(Hn, N),
    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
        true -> {values, al_sub(Hn, 0, Sl), al_sub(Hn, al_wrap((Sl + 1)), N)};
        false -> {values, "", Hn}
    end.

%% Split a dotted module path (e.g. `a.b.c`) into its component segment strings.
% -spec xar_split_dot_loop(string(), integer(), integer(), integer(), xar_strlist()) -> xar_strlist().
xar_split_dot_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> lists:reverse(al_cons(al_sub(S, Start, N), Acc));
        false -> case (al_at(S, I) =:= 46) of
            true -> xar_split_dot_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(al_sub(S, Start, I), Acc));
            false -> xar_split_dot_loop(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Sanitize each segment of a dotted module path into a target-valid identifier.
% -spec xar_fmt_mod_segs(xar_strlist(), string(), map(), xar_strlist()) -> xar_strlist().
xar_fmt_mod_segs(Segs, Lang, Kw, Acc) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> xar_map_list(Segs, fun(Seg) -> xar_sanitize_ident(Seg, Lang, Kw) end);
        false ->
            xar_append_fast(
                lists:reverse(Acc),
                xar_map_list(Segs, fun(Seg_1) -> xar_sanitize_ident(Seg_1, Lang, Kw) end)
            )
    end.

%% Render a dotted Alien module path using `::` in Rust and `.` in Python/JS/TS.
% -spec xar_fmt_mod_path(string(), string(), map()) -> string().
xar_fmt_mod_path(Modraw, Lang, Kw) ->
    Sep = case (Lang =:= "rust") of
        true -> "::";
        false -> "."
    end,
    Segs = xar_split_dot_loop(Modraw, 0, al_len(Modraw), 0, nil),
    Fsegs = xar_fmt_mod_segs(Segs, Lang, Kw, nil),
    string_join(Fsegs, Sep).

%% Infer the target language (`rust`, `py`, or `ts`) from sentinel keys present in a keyword map.
xar_kw_lang_from_map(Kw) ->
    case maps:is_key("mut", Kw) of
        true -> "rust";
        false -> case maps:is_key("elif", Kw) of
            true -> "py";
            false -> "ts"
        end
    end.

%% Sanitize a raw symbol using the precomputed injective mangling override (`mg:`) when available,
%% preserving `_`.
xar_sanitize_ident(Raw, Lang, Kw) ->
    case (Raw =:= "_") of
        true -> "_";
        false ->
            Sc = maps:get(scache, Kw, nil),
            Hit = case (Sc =:= nil orelse Sc =:= []) of
                true -> nil;
                false -> maps:get(Raw, Sc, nil)
            end,
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false ->
                    Mg = maps:get(("mg: " ++ Raw), Kw, nil),
                    case (not (Mg =:= nil orelse Mg =:= [])) of
                        true -> Mg;
                        false -> xar_sanitize_ident_base(Raw, Lang, Kw)
                    end
            end
    end.

%% `p/m` is a module-qualified reference only when p names a module or import alias declared by the program
%% (the keyword map built by xar-build-mangle carries "qm: <lowercase name>") and the whole symbol is not itself
%% a top-level declaration or one of its helpers ("tl: <lowercase name>", e.g. accessor `|m/s-x|` of struct `|m/s|`).
%% Any other name containing `/` (a def, let or lambda binder such as `a/b`) is an ordinary symbol: `/` is sanitized
%% like every other special char, never turned into `a.b` / `a::b`. Without a mangling table the legacy rule applies.
xar_qual_prefix_ok(Raw, Pfx, Kw) ->
    ((not al_truthy(xar_top_slash_sym_p(Raw, Kw))) andalso
        ((not maps:is_key("qm-on", Kw)) orelse maps:is_key(("qm: " ++ string:lowercase(Pfx)), Kw))).

%% Test whether a whole symbol was marked as a top-level slash-bearing declaration (or a derived
%% helper of one), so splitting it at the slash would resolve it to the wrong entity.
xar_top_slash_sym_p(Raw, Kw) ->
    ((not (Kw =:= nil orelse Kw =:= [])) andalso maps:is_key(("tl: " ++ string:lowercase(Raw)), Kw)).

%% Base non-injective identifier sanitizer that splits declared `mod/member` paths and sanitizes bare
%% Lisp names.
xar_sanitize_ident_base(Raw, Lang, Kw) ->
    case (Raw =:= "_") of
        true -> "_";
        false ->
            N = al_len(Raw),
            Sl = xar_core_m_sym_slash(Raw, N),
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < N) andalso
                al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
                true ->
                    Pfx = al_sub(Raw, 0, Sl),
                    Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                    Sep = case (Lang =:= "rust") of
                        true -> "::";
                        false -> "."
                    end,
                    (xar_fmt_mod_path(Pfx, Lang, Kw) ++ Sep ++ xar_sanitize_ident(Mem, Lang, Kw));
                false ->
                    Camel = xar_is_camel(Lang),
                    Base = xar_san_loop(Raw, 0, N, 0, Camel, nil, nil),
                    Fixed = xar_fix_ident_head(Base, Kw),
                    case ((Lang =:= "rust") andalso (Fixed =:= "_")) of
                        true -> "_wild";
                        false -> Fixed
                    end
            end
    end.

%% Tail-recursively convert an Alien type or variant name into PascalCase, expanding `->` to `To`.
xar_pascal_loop(S, I, N, CapNext, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                true -> xar_pascal_loop(S, al_wrap((I + 2)), N, true, al_cons("To", Acc));
                false -> case ((Cc =:= 45) orelse (Cc =:= 95)) of
                    true -> xar_pascal_loop(S, al_wrap((I + 1)), N, true, Acc);
                    false -> case al_truthy(xar_is_alnum_or_under(Cc)) of
                        true -> Ch = case al_truthy(CapNext) of
                            true -> xar_cap_cc(Cc);
                            false -> bytes_byte(Cc)
                        end,
                        xar_pascal_loop(S, al_wrap((I + 1)), N, nil, al_cons(Ch, Acc));
                        false -> Tok = xar_san_special(Cc, true, (not (Acc =:= nil orelse Acc =:= []))),
                        xar_pascal_loop(S, al_wrap((I + 1)), N, true, al_cons(Tok, Acc))
                    end
                end
            end
    end.

%% Sanitize a raw type or variant name into a keyword-safe PascalCase identifier.
xar_pascal_ident(Raw, Kw) ->
    Base = xar_pascal_loop(Raw, 0, al_len(Raw), true, nil),
    xar_fix_ident_head(Base, Kw).

%% Sanitize dotted module segments and join them with `_` for flattened single-file Py/JS prefixes.
% -spec xar_mod_flat_segs_loop(xar_strlist(), string(), map(), xar_strlist()) -> string().
xar_mod_flat_segs_loop(Segs, Lang, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> string_join(lists:reverse(Acc), "_");
        false ->
            xar_mod_flat_segs_loop(
                al_cdr(Segs),
                Lang,
                Kw,
                al_cons(xar_sanitize_ident(al_car(Segs), Lang, Kw), Acc)
            )
    end.

%% Convert dotted module segments into concatenated PascalCase tokens for flattened Py/JS type
%% prefixes.
% -spec xar_mod_pascal_segs_loop(xar_strlist(), map(), xar_strlist()) -> string().
xar_mod_pascal_segs_loop(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            P = xar_pascal_loop(al_car(Segs), 0, al_len(al_car(Segs)), true, nil),
            xar_mod_pascal_segs_loop(al_cdr(Segs), Kw, al_cons(xar_fix_ident_head(P, Kw), Acc))
    end.

%% Build the flattened `mod_sub` value prefix used when lowering inline modules into top-level Py/JS
%% code.
% -spec xar_mod_flat_pfx(string(), string(), map()) -> string().
xar_mod_flat_pfx(Mlow, Lang, Kw) ->
    Segs = xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil),
    xar_mod_flat_segs_loop(Segs, Lang, Kw, nil).

%% Build the flattened PascalCase type prefix used when lowering inline module types into Py/JS.
% -spec xar_mod_pascal_pfx(string(), map()) -> string().
xar_mod_pascal_pfx(Mlow, Kw) ->
    Segs = xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil),
    xar_mod_pascal_segs_loop(Segs, Kw, nil).

%% Check whether a lowercased module name was declared inline in the current file's symbol table.
xar_inline_mod_p(Mlow, Stbl) ->
    ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (not (Mlow =:= nil orelse Mlow =:= [])) andalso
        maps:is_key(("__inline_mod_" ++ Mlow), Stbl)).

%% Check whether a lowercased alias name collides with the root namespace segment of any inline module.
xar_inline_mod_root_p(Alow, Stbl) ->
    ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (not (Alow =:= nil orelse Alow =:= [])) andalso
        maps:is_key(("__inline_mod_root_" ++ Alow), Stbl)).

%% Resolve a TypeScript qualified `alias/member` reference to its effective prefix (`alias` rename for
%% disambiguated external ES imports, or full `a.b` namespace path when an inline alias collides with
%% an inline module root).
xar_ts_resolve_alias_pfx(Raw, Env, Stbl) ->
    case ((Env =:= nil orelse Env =:= []) orelse (Stbl =:= nil orelse Stbl =:= [])) of
        true -> {values, nil, nil};
        false ->
            N = al_len(Raw),
            Sl = xar_core_m_sym_slash(Raw, N),
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < N) andalso
                (not al_truthy(xar_top_slash_sym_p(Raw, xar_env_kw(Env))))) of
                true ->
                    Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                    Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                    Al = xar_env_aliases(Env),
                    TsAl = case (Al =:= nil orelse Al =:= []) of
                        true -> nil;
                        false -> maps:get(("__ts_alias_" ++ Pfx), Al, nil)
                    end,
                    case (not (TsAl =:= nil orelse TsAl =:= [])) of
                        true -> {values, TsAl, Mem};
                        false ->
                            Tm = case (Al =:= nil orelse Al =:= []) of
                                true -> nil;
                                false -> maps:get(Pfx, Al, nil)
                            end,
                            case ((not (Tm =:= nil orelse Tm =:= [])) andalso
                                al_truthy(xar_inline_mod_p(Tm, Stbl)) andalso
                                al_truthy(xar_inline_mod_root_p(Pfx, Stbl))) of
                                true -> {values, xar_fmt_mod_path(Tm, "ts", xar_env_kw(Env)), Mem};
                                false -> {values, nil, nil}
                            end
                    end;
                false -> {values, nil, nil}
            end
    end.

%% Check whether an inline module defines a given value/function/accessor symbol.
xar_mod_has_def_p(Mlow, Syml, Stbl) ->
    case (not (Stbl =:= nil orelse Stbl =:= [])) of
        true ->
            case (not (Mlow =:= nil orelse Mlow =:= [])) of
                true ->
                    begin
                        Md = maps:get(("__mod_defs_" ++ Mlow), Stbl, nil),
                        ((not (Md =:= nil orelse Md =:= [])) andalso maps:is_key(Syml, Md))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check whether an inline module declares a given struct, type alias, or algebraic data type/variant.
xar_mod_has_type_p(Mlow, Syml, Stbl) ->
    ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (not (Mlow =:= nil orelse Mlow =:= [])) andalso
        maps:is_key(("__mod_type_" ++ Mlow ++ "/" ++ Syml), Stbl)).

%% Return true when a raw type/variant name was declared directly at top level (never a module member).
xar_top_type_p(Raw, Stbl) ->
    ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        maps:is_key(("__top_type_" ++ string:lowercase(Raw)), Stbl)).

%% Resolve a qualified, module-local, or unqualified-imported symbol to its owning inline module and
%% bare member name.
xar_resolve_mod_sym(Raw, IsType, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> {values, nil, nil};
        false ->
            Low = string:lowercase(Raw),
            Cm = xar_env_curmod(Env),
            case (al_truthy(IsType) andalso al_truthy(xar_mod_has_type_p(Cm, Low, Stbl))) of
                true -> {values, Cm, Raw};
                false ->
                    N = al_len(Raw),
                    Sl = xar_core_m_sym_slash(Raw, N),
                    case ((Sl > 0) andalso (al_wrap((Sl + 1)) < N)) of
                        true ->
                            Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                            Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                            Al = xar_env_aliases(Env),
                            Tm = case (Al =:= nil orelse Al =:= []) of
                                true -> Pfx;
                                false -> al_map_get_or(Al, Pfx, Pfx)
                            end,
                            case (al_truthy(xar_inline_mod_p(Tm, Stbl)) andalso
                                (not al_truthy(xar_top_slash_sym_p(Raw, xar_env_kw(Env)))) andalso
                                (not (al_truthy(IsType) andalso
                                    (not al_truthy(xar_mod_has_type_p(Tm, string:lowercase(Mem), Stbl))) andalso
                                    al_truthy(xar_top_type_p(Raw, Stbl))))) of
                                true -> {values, Tm, Mem};
                                false -> {values, nil, nil}
                            end;
                        false ->
                            HitCm = case al_truthy(IsType) of
                                true -> xar_mod_has_type_p(Cm, Low, Stbl);
                                false -> xar_mod_has_def_p(Cm, Low, Stbl)
                            end,
                            case al_truthy(HitCm) of
                                true -> {values, Cm, Raw};
                                false ->
                                    Uq = xar_env_unqual(Env),
                                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                                        true -> nil;
                                        false -> maps:get(Low, Uq, nil)
                                    end,
                                    case al_truthy(xar_inline_mod_p(Tm_1, Stbl)) of
                                        true -> {values, Tm_1, Raw};
                                        false -> {values, nil, nil}
                                    end
                            end
                    end
            end
    end.

%% Return the collision-resolved `__pascal_<key>` base recorded by the pre-scan, or NAME's plain
%% PascalCase spelling when the symbol table has no entry.
% local
xar_core_m_pascal_base(Stbl, Key, Name) ->
    Hit = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__pascal_" ++ Key), Stbl, nil)
    end,
    case (Hit =:= nil orelse Hit =:= []) of
        true -> xar_pascal_loop(Name, 0, al_len(Name), true, nil);
        false -> Hit
    end.

%% Look up the PascalCase base the enclosing inline module declared for a type name, or nil outside a
%% module or when the module declares no such type.
% local
xar_core_m_curmod_pascal(Raw, Env, Stbl) ->
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    case ((not (Cm =:= nil orelse Cm =:= [])) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__pascal_" ++ Cm ++ "/" ++ string:lowercase(Raw)), Stbl, nil);
        false -> nil
    end.

%% Resolve a type/variant name to its collision-free PascalCase identifier, prefixing inline-module
%% types in Py/JS and honoring module-local declaration casing and colliding TS namespace aliases.
xar_lookup_pascal_in(Raw, Env, Stbl, Kw, Lang) ->
    case al_truthy(xar_str_eq2(Lang, "py", "js")) of
        true -> {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
        case (not (Tmod =:= nil orelse Tmod =:= [])) of
            true ->
                Mbase = xar_core_m_pascal_base(Stbl, (Tmod ++ "/" ++ string:lowercase(Mem)), Mem),
                xar_fix_ident_head((xar_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Mbase), Kw);
            false -> xar_lookup_pascal(Raw, Stbl, Kw)
        end;
        false -> case (Lang =:= "ts") of
            true -> HitCm = xar_core_m_curmod_pascal(Raw, Env, Stbl),
            case (not (HitCm =:= nil orelse HitCm =:= [])) of
                true -> xar_fix_ident_head(HitCm, Kw);
                false -> case al_truthy(xar_top_type_p(Raw, Stbl)) of
                    true -> xar_lookup_pascal(Raw, Stbl, Kw);
                    false -> {values, Tpfx, Mem_1} = xar_ts_resolve_alias_pfx(Raw, Env, Stbl),
                    case (not (Tpfx =:= nil orelse Tpfx =:= [])) of
                        true ->
                            Al = xar_env_aliases(Env),
                            Sl = xar_last_slash_loop(Raw, 0, al_len(Raw), -1),
                            PfxLow = string:lowercase(al_sub(Raw, 0, Sl)),
                            Tm = case (Al =:= nil orelse Al =:= []) of
                                true -> nil;
                                false -> maps:get(PfxLow, Al, nil)
                            end,
                            Qlow = case (Tm =:= nil orelse Tm =:= []) of
                                true -> string:lowercase(Mem_1);
                                false -> (Tm ++ "/" ++ string:lowercase(Mem_1))
                            end,
                            Mbase_1 = xar_core_m_pascal_base(Stbl, Qlow, Mem_1),
                            (Tpfx ++ "." ++ xar_fix_ident_head(Mbase_1, Kw));
                        false -> xar_lookup_pascal(Raw, Stbl, Kw)
                    end
                end
            end;
            false -> HitCm_1 = xar_core_m_curmod_pascal(Raw, Env, Stbl),
            case (not (HitCm_1 =:= nil orelse HitCm_1 =:= [])) of
                true -> xar_fix_ident_head(HitCm_1, Kw);
                false -> xar_lookup_pascal(Raw, Stbl, Kw)
            end
        end
    end.

%% Look up a type or variant's collision-resolved PascalCase name in the symbol table, supporting
%% `mod/Type` paths only when the prefix is a declared module/alias and the name is not a top-level bare type.
xar_lookup_pascal(Raw, Stbl, Kw) ->
    N = al_len(Raw),
    Sl = xar_core_m_sym_slash(Raw, N),
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < N) andalso
        al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw)) andalso
        (not al_truthy(xar_top_type_p(Raw, Stbl)))) of
        true ->
            Pfx = al_sub(Raw, 0, Sl),
            Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
            Lang = xar_kw_lang_from_map(Kw),
            Sep = case (Lang =:= "rust") of
                true -> "::";
                false -> "."
            end,
            Mbase = xar_core_m_pascal_base(Stbl, string:lowercase(Raw), Mem),
            (xar_fmt_mod_path(Pfx, Lang, Kw) ++ Sep ++ xar_fix_ident_head(Mbase, Kw));
        false -> xar_fix_ident_head(xar_core_m_pascal_base(Stbl, string:lowercase(Raw), Raw), Kw)
    end.

%% Scope env: (vec rmap used kw curmod aliases unqual)
%% Create a fresh scope environment initialized with the target language's plain keyword map.
xar_env_empty(Lang) ->
    al_vec([#{}, #{}, xar_kw_map(Lang), nil, #{}, #{}]).

%% Create a fresh scope environment initialized with the program's injective-mangled keyword map from
%% the symbol table.
xar_env_empty_s(Lang, Stbl) ->
    al_vec([#{}, #{}, xar_stbl_kw(Stbl, Lang), nil, #{}, #{}]).

%% Read the raw-symbol-to-rendered-identifier rename map from a scope environment vector.
% -spec xar_env_rmap(list()) -> any().
xar_env_rmap(Env) ->
    al_at(Env, 0).

%% Read the set of rendered identifiers already bound in the current lexical scope.
% -spec xar_env_used(list()) -> any().
xar_env_used(Env) ->
    al_at(Env, 1).

%% Read the keyword and injective-mangling table from a scope environment vector.
% -spec xar_env_kw(list()) -> any().
xar_env_kw(Env) ->
    al_at(Env, 2).

%% Read the enclosing inline module name (or nil at top level) from a scope environment.
% -spec xar_env_curmod(list()) -> any().
xar_env_curmod(Env) ->
    al_vec_get_or(Env, 3, nil).

%% Read the import-alias map (`alias -> module`) from a scope environment.
% -spec xar_env_aliases(list()) -> any().
xar_env_aliases(Env) ->
    al_vec_get_or(Env, 4, nil).

%% Read the unqualified-import map (`member -> module`) from a scope environment.
% -spec xar_env_unqual(list()) -> any().
xar_env_unqual(Env) ->
    al_vec_get_or(Env, 5, nil).

%% Return a copy of the scope environment updated with a new module context, import aliases, and
%% unqualified imports.
% -spec xar_env_with_mod(list(), any(), any(), any()) -> list().
xar_env_with_mod(Env, Curmod, Aliases, Unqual) ->
    al_vec([xar_env_rmap(Env), xar_env_used(Env), xar_env_kw(Env), Curmod, Aliases, Unqual]).

%% Return a copy of the scope environment with an updated set of used rendered names.
% -spec xar_env_with_used(list(), any()) -> list().
xar_env_with_used(Env, Used) ->
    al_vec([
        xar_env_rmap(Env),
        Used,
        xar_env_kw(Env),
        xar_env_curmod(Env),
        xar_env_aliases(Env),
        xar_env_unqual(Env)
    ]).

%% Merge a list of rendered identifier names into a `used` set to prevent inner shadow collisions.
% -spec xar_merge_used_loop(xar_strlist(), xar_strset()) -> xar_strset().
xar_merge_used_loop(Ks, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xar_merge_used_loop(al_cdr(Ks), al_put(Dst, al_car(Ks), true))
    end.

%% Pick the lowest unused `base_N` suffix that collides with neither local bindings nor program-wide
%% mangled names.
xar_env_fresh_loop(Base, K, Used, Kw) ->
    Cand = (Base ++ "_" ++ al_str(K)),
    case (maps:is_key(Cand, Used) orelse maps:is_key(("out: " ++ Cand), Kw)) of
        true -> xar_env_fresh_loop(Base, al_wrap((K + 1)), Used, Kw);
        false -> Cand
    end.

%% Allocate a lexical binder in the scope environment, deduplicating shadows and renaming away from
%% renderer-internal names.
xar_env_alloc(RawSym, Env, Lang, DedupAlways) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_v"
    end,
    Kw = xar_env_kw(Env),
    Base = xar_sanitize_ident(Raw, Lang, Kw),
    Rmap = xar_env_rmap(Env),
    Used = xar_env_used(Env),
    NeedFresh = case case (al_truthy(xar_is_camel(Lang)) orelse al_truthy(DedupAlways)) of
        true ->
            maps:is_key(Base, Used);
        false -> nil
    end of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(DedupAlways) of true -> maps:is_key(Base, Used); false -> nil end of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    maps:is_key(("int: " ++ Base), Kw)
            end
    end,
    Chosen = case al_truthy(NeedFresh) of
        true -> xar_env_fresh_loop(Base, 2, Used, Kw);
        false -> Base
    end,
    Nrmap = al_put(Rmap, Raw, Chosen),
    Nused = al_put(al_put(Used, Chosen, true), ("__xar_loc_" ++ Raw), true),
    {values, Chosen, al_vec([Nrmap, Nused, Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)])}.

%% Collect the `__xar_loc_*` shadow markers from a `used` map so a rebuilt body scope keeps knowing
%% which raw names a binder masks.
xar_env_loc_marks_loop(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> case ((al_len(al_car(Ks)) >= 10) andalso (al_sub(al_car(Ks), 0, 10) =:= "__xar_loc_")) of
            true -> xar_env_loc_marks_loop(al_cdr(Ks), al_cons(al_car(Ks), Acc));
            false -> xar_env_loc_marks_loop(al_cdr(Ks), Acc)
        end
    end.

%% Return the `__xar_loc_*` marker keys of a `used` map.
xar_env_loc_marks(Used) ->
    case (Used =:= nil orelse Used =:= []) of
        true -> nil;
        false -> xar_env_loc_marks_loop(maps:keys(Used), nil)
    end.

%% Allocate a binder like `xar-env-alloc`, keeping wildcard `_` unrenamed unless deduplication is
%% forced.
xar_env_alloc_wild(RawSym, Env, Lang, DedupAlways) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_"
    end,
    case ((Raw =:= "_") andalso (not al_truthy(DedupAlways))) of
        true -> {values, "_", Env};
        false -> xar_env_alloc(RawSym, Env, Lang, DedupAlways)
    end.

%% Resolve a symbol reference through lexical renames and module scoping, optionally qualifying a
%% bare Rust trait method with an unambiguous bound in scope.
% -spec xar_env_lookup_in_opt(any(), any(), any(), any(), boolean()) -> any().
xar_env_lookup_in_opt(Raw, Env, Stbl, Lang, QualBound) ->
    Hit = maps:get(Raw, xar_env_rmap(Env), nil),
    case (al_truthy(Hit) andalso (not ((Lang =:= "rust") andalso (Hit =:= "_")))) of
        true -> Hit;
        false -> case al_truthy(xar_str_eq2(Lang, "py", "js")) of
            true -> {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, nil, Env, Stbl),
            case (not (Tmod =:= nil orelse Tmod =:= [])) of
                true ->
                    Kw = xar_env_kw(Env),
                    xar_fix_ident_head(
                        (xar_mod_flat_pfx(Tmod, Lang, Kw) ++ "__" ++ xar_sanitize_ident(Mem, Lang, Kw)),
                        Kw
                    );
                false -> xar_sanitize_ident(Raw, Lang, xar_env_kw(Env))
            end;
            false -> case (Lang =:= "ts") of
                true -> {values, Tpfx, Mem_1} = xar_ts_resolve_alias_pfx(Raw, Env, Stbl),
                case (not (Tpfx =:= nil orelse Tpfx =:= [])) of
                    true ->
                        Kw_1 = xar_env_kw(Env),
                        (Tpfx ++ "." ++ xar_sanitize_ident(Mem_1, "ts", Kw_1));
                    false ->
                        Kw_2 = xar_env_kw(Env),
                        Low = string:lowercase(Raw),
                        Cm = xar_env_curmod(Env),
                        Uq = xar_env_unqual(Env),
                        HasTr = ((not (Stbl =:= nil orelse Stbl =:= [])) andalso maps:is_key("__has_traits", Stbl)),
                        Tm = case ((Uq =:= nil orelse Uq =:= []) orelse (not al_truthy(HasTr))) of
                            true -> nil;
                            false -> maps:get(Low, Uq, nil)
                        end,
                        CmTkey = case (al_truthy(HasTr) andalso (not (Cm =:= nil orelse Cm =:= []))) of
                            true -> xar_method_trait((Cm ++ "/" ++ Low), Stbl);
                            false -> nil
                        end,
                        CmExtFwd = case (not (CmTkey =:= nil orelse CmTkey =:= [])) of
                            true ->
                                begin
                                    Recs = xar_trait_impl_recs(CmTkey, Stbl),
                                    ((not (Recs =:= nil orelse Recs =:= [])) andalso
                                        (not (xar_impl_rec_mod(xar_list_last(Recs)) =:= Cm)))
                                end;
                            false -> nil
                        end,
                        case ((not (Tm =:= nil orelse Tm =:= [])) andalso al_truthy(xar_inline_mod_p(Tm, Stbl))) of
                            true -> (xar_fmt_mod_path(Tm, "ts", Kw_2) ++ "." ++ xar_sanitize_ident(Raw, "ts", Kw_2));
                            false -> case al_truthy(CmExtFwd) of
                                true -> (xar_fmt_mod_path(Cm, "ts", Kw_2) ++ "." ++ xar_sanitize_ident(Raw, "ts", Kw_2));
                                false -> xar_sanitize_ident(Raw, Lang, Kw_2)
                            end
                        end
                end;
                false -> case (Lang =:= "rust") of
                    true -> Kw_3 = xar_env_kw(Env),
                    Id = xar_sanitize_ident(Raw, Lang, Kw_3),
                    Tv = case al_truthy(QualBound) of
                        true -> xar_cur_bound_tv_in(Raw, Env, Stbl);
                        false -> nil
                    end,
                    Cm_1 = xar_env_curmod(Env),
                    case (not (Tv =:= nil orelse Tv =:= [])) of
                        true -> (Tv ++ "::" ++ xar_sanitize_ident(xar_key_base(Raw), Lang, Kw_3));
                        false -> case (Id =:= "_") of
                            true -> "_wild";
                            false -> case ((not (Cm_1 =:= nil orelse Cm_1 =:= [])) andalso
                                (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                maps:is_key("__has_traits", Stbl) andalso
                                (bytes_find_byte(Raw, 0, 47) < 0) andalso
                                (not al_truthy(xar_mod_has_def_p(Cm_1, string:lowercase(Raw), Stbl))) andalso
                                al_truthy(begin
                                    {values, Tl, Mlow} = xar_method_trait_in(Raw, Env, Stbl),
                                    case (not (Tl =:= nil orelse Tl =:= [])) of
                                        true ->
                                            case al_null(xar_trait_key_mod(Tl, Stbl)) of
                                                true ->
                                                    xar_trait_owns_method_p(Tl, Mlow, Stbl);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end
                                end)) of
                                true -> ("crate::" ++ Id);
                                false -> Id
                            end
                        end
                    end;
                    false -> xar_sanitize_ident(Raw, Lang, xar_env_kw(Env))
                end
            end
        end
    end.

%% Resolve a symbol reference through lexical renames first, then inline-module flattening (Py/JS) or
%% colliding TS namespace alias expansion, then base sanitization.
xar_env_lookup_in(Raw, Env, Stbl, Lang) ->
    xar_env_lookup_in_opt(Raw, Env, Stbl, Lang, true).

%% Look up a symbol's rendered identifier in the current lexical environment without inline-module
%% resolution.
xar_env_lookup(Sym, Env, Lang) ->
    xar_env_lookup_in(al_str(Sym), Env, nil, Lang).

%% Look up a raw symbol string's rendered identifier in the current lexical environment.
xar_env_lookup_str(Raw, Env, Lang) ->
    xar_env_lookup_in(Raw, Env, nil, Lang).

%% Exclude the reader's two distinguished constants from identifier mangling.
% local
% -spec xar_mangle_symbol_p(any()) -> boolean().
xar_mangle_symbol_p(X) ->
    (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))).

%% Walk list spines directly, saving a continuation only for a compound child with remaining siblings.
% local
% !unique: Seen: (!map any bool)
% -spec xar_collect_syms(any(), list(any()), #{any() => boolean()}, xar_strlist()) -> xar_strlist().
xar_collect_syms(X, Stk, Seen, Acc) ->
    case (is_list(X) andalso X =/= []) of
        true -> Head = al_car(X),
        Tail = al_cdr(X),
        case ((is_list(Head) andalso Head =/= []) orelse
            (is_tuple(Head) andalso element(1, Head) =:= al_vec)) of
            true -> xar_collect_syms(
                Head,
                case (Tail =:= nil orelse Tail =:= []) of
                    true -> Stk;
                    false -> al_cons(Tail, Stk)
                end,
                Seen,
                Acc
            );
            false -> case (al_truthy(xar_mangle_symbol_p(Head)) andalso (not maps:is_key(Head, Seen))) of
                true -> xar_collect_syms(Tail, Stk, al_put(Seen, Head, true), al_cons(al_str(Head), Acc));
                false -> xar_collect_syms(Tail, Stk, Seen, Acc)
            end
        end;
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> xar_collect_syms(xar_vec_to_list(X), Stk, Seen, Acc);
            false -> Found = case al_truthy(xar_mangle_symbol_p(X)) of true -> (not maps:is_key(X, Seen)); false -> nil end,
            case (Stk =:= nil orelse Stk =:= []) of
                true -> lists:reverse(case al_truthy(Found) of
    true -> al_cons(al_str(X), Acc);
    false -> Acc
end);
                false -> case al_truthy(Found) of
                    true -> xar_collect_syms(al_car(Stk), al_cdr(Stk), al_put(Seen, X, true), al_cons(al_str(X), Acc));
                    false -> xar_collect_syms(al_car(Stk), al_cdr(Stk), Seen, Acc)
                end
            end
        end
    end.

%% Find the lowest `base_N` candidate unused by both already-assigned names and every symbol's base
%% form.
% -spec xar_mangle_fresh(string(), integer(), map(), xar_strset()) -> string().
xar_mangle_fresh(Base, K, Taken, Bases) ->
    Cand = (Base ++ "_" ++ al_str(K)),
    case (maps:is_key(Cand, Taken) orelse maps:is_key(Cand, Bases)) of
        true -> xar_mangle_fresh(Base, al_wrap((K + 1)), Taken, Bases);
        false -> Cand
    end.

%% Seed the taken-name table with all `al_*` runtime helper names so user identifiers never shadow
%% emitted helpers.
% -spec xar_mangle_reserved(string()) -> map().
xar_mangle_reserved(Lang) ->
    xar_list_to_set(xar_helper_names()).

%% Identifiers the renderer itself emits (quote/cons helpers, prelude names, host-language builtins it calls). A user
%% name that sanitizes onto one of them is renamed (`sym` -> `sym_2`), so user code can never capture or forge a helper;
%% the builtin that legitimately owns the name (not defined by the program) keeps it.
% -spec xar_internal_names() -> xar_strset().
xar_internal_names() ->
    xar_list_to_set(
        [
            "sym",
            "cons",
            "head",
            "tail",
            "concat",
            "apply",
            "isStruct",
            "raise_err",
            "catch_return",
            "return_val",
            "string_to_symbol",
            "map_put",
            "map_del",
            "force",
            "par_let",
            "parLet",
            "print",
            "str",
            "int",
            "list",
            "sum",
            "max",
            "min",
            "abs",
            "len",
            "isinstance",
            "float",
            "bool",
            "range",
            "dict",
            "set",
            "tuple",
            "String",
            "Number",
            "BigInt",
            "Math",
            "Array",
            "Map",
            "Error",
            "Object",
            "TextEncoder",
            "TextDecoder",
            "Float32Array",
            "Float64Array",
            "Int32Array",
            "Uint8Array",
            "Infinity",
            "NaN",
            "undefined",
            "vec",
            "Vec",
            "Some",
            "None",
            "Ok",
            "Err",
            "Box",
            "Val",
            "Option",
            "Result",
            "String",
            "f64",
            "i64",
            "AlienTruthy",
            "is_alien_truthy",
            "alien_truthy_always"
        ]
    ).

%% Record every final program-wide mangled identifier under `out: <name>` so local fresh-name
%% allocation avoids them.
% -spec xar_mangle_marks(xar_strlist(), map()) -> map().
xar_mangle_marks(Ks, Kw) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Kw;
        false -> xar_mangle_marks(al_cdr(Ks), al_put(Kw, ("out: " ++ al_car(Ks)), true))
    end.

%% Names of top-level defs (raw), anywhere in the program including module bodies.
xar_user_defs_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_user_defs_loop(Rest, Acc);
                false -> case (((al_car(F) =:= def) orelse
                        (al_car(F) =:= defun) orelse
                        (al_car(F) =:= 'def-') orelse
                        (al_car(F) =:= 'defun-local')) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_user_defs_loop(Rest, al_put(Acc, Fraw, true));
                    false -> case ((al_car(F) =:= defmacro) andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> xar_user_defs_loop(Rest, al_put(Acc, al_str(al_car(al_cdr(F))), true));
                        false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                            true -> xar_user_defs_loop(xar_append_fast(al_cdr(al_cdr(F)), Rest), Acc);
                            false -> xar_user_defs_loop(Rest, Acc)
                        end
                    end
                end
            end
    end.

%% Declared module names and import aliases (lowercase), for the `p/m` qualification rule.
xar_qual_mods_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))))) of
                true -> xar_qual_mods_loop(Rest, Acc);
                false -> case (al_car(F) =:= module) of
                    true -> xar_qual_mods_loop(
                        xar_append_fast(al_cdr(al_cdr(F)), Rest),
                        al_put(Acc, ("qm: " ++ string:lowercase(al_str(al_car(al_cdr(F))))), true)
                    );
                    false -> case (al_car(F) =:= import) of
                        true -> {values, HasAl, Alias, _Ho, _On} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
                        A1 = al_put(Acc, ("qm: " ++ string:lowercase(al_str(al_car(al_cdr(F))))), true),
                        xar_qual_mods_loop(
                            Rest,
                            case (al_truthy(HasAl) andalso is_atom(Alias)) of
                                true -> al_put(A1, ("qm: " ++ string:lowercase(al_str(Alias))), true);
                                false -> A1
                            end
                        );
                        false -> xar_qual_mods_loop(Rest, Acc)
                    end
                end
            end
    end.

%% Insert a list of keys into a map under a shared string prefix (e.g. `int: ` for internal names).
% -spec xar_mangle_marks_pfx(xar_strlist(), string(), map()) -> map().
xar_mangle_marks_pfx(Ks, Pfx, Kw) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Kw;
        false -> xar_mangle_marks_pfx(al_cdr(Ks), Pfx, al_put(Kw, (Pfx ++ al_car(Ks)), true))
    end.

%% Precompute sanitized target-language base identifiers in one pass, returning both the occupied base set and raw-to-base map for collision avoidance.
% -spec xar_mangle_bases_and_map(xar_strlist(), string(), map(), xar_strset(), xar_strmap()) -> any().
xar_mangle_bases_and_map(Names, Lang, Kw, Bases, Bmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Bases, Bmap};
        false ->
            Raw = al_car(Names),
            B = xar_sanitize_ident_base(Raw, Lang, Kw),
            xar_mangle_bases_and_map(al_cdr(Names), Lang, Kw, al_put(Bases, B, true), al_put(Bmap, Raw, B))
    end.

%% Assign injective `mg:` renames across all program symbols while allowing non-redefined builtins to
%% keep internal host names.
% -spec xar_mangle_assign2(xar_strlist(), string(), map(), xar_strset(), xar_strmap(), map(), xar_strmap(), xar_strmap(), xar_strset(), xar_strset()) -> any().
xar_mangle_assign2(Names, Lang, Kw, Bases, Bmap, Taken, Ov, Scache, Udefs, Inames) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Taken, Ov, Scache};
        false ->
            Raw = al_car(Names),
            B = maps:get(Raw, Bmap, nil),
            OwnerOk = ((maps:get(B, Taken, nil) =:= internal) andalso al_null(maps:get(Raw, Udefs, nil))),
            Cacheable = (bytes_find_byte(Raw, 0, 47) < 0),
            case ((Raw =:= "_") orelse (not maps:is_key(B, Taken)) orelse al_truthy(OwnerOk)) of
                true ->
                    xar_mangle_assign2(
                        al_cdr(Names),
                        Lang,
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, B, Raw),
                        Ov,
                        case al_truthy(Cacheable) of
                            true -> al_put(Scache, Raw, B);
                            false -> Scache
                        end,
                        Udefs,
                        Inames
                    );
                false ->
                    Cand = xar_mangle_fresh(B, 2, Taken, Bases),
                    xar_mangle_assign2(
                        al_cdr(Names),
                        Lang,
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, Cand, Raw),
                        al_put(Ov, ("mg: " ++ Raw), Cand),
                        case al_truthy(Cacheable) of
                            true -> al_put(Scache, Raw, Cand);
                            false -> Scache
                        end,
                        Udefs,
                        Inames
                    )
            end
    end.

%% Tag renderer-internal and host-builtin names in the taken map so user defs colliding with them get
%% renamed.
% -spec xar_mark_internal(xar_strlist(), map()) -> map().
xar_mark_internal(Ks, Taken) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Taken;
        false -> xar_mark_internal(al_cdr(Ks), al_put(Taken, al_car(Ks), internal))
    end.

%% Record one `tl:` mark for a slash-bearing top-level name, unless the module its prefix names
%% defines that exact member itself, so genuine `module/member` references keep splitting.
xar_top_slash_mark_one(Nm, Stbl, Kw) ->
    Low = string:lowercase(Nm),
    N = al_len(Low),
    Sl = xar_last_slash_loop(Low, 0, N, -1),
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < N) andalso
        (not al_truthy(xar_mod_has_def_p(al_sub(Low, 0, Sl), al_sub(Low, al_wrap((Sl + 1)), N), Stbl))) andalso
        (not al_truthy(xar_mod_has_type_p(al_sub(Low, 0, Sl), al_sub(Low, al_wrap((Sl + 1)), N), Stbl)))) of
        true -> al_put(Kw, ("tl: " ++ Low), true);
        false -> Kw
    end.

%% Mark a top-level struct's field accessors and updaters (`X-field`, `X-with-field`) so they stay
%% whole names when the struct's own name contains a slash.
xar_top_slash_field_marks(Base, Fields, Stbl, Kw) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> Kw;
        false ->
            F = string:lowercase(al_str(al_car(Fields))),
            xar_top_slash_field_marks(
                Base,
                al_cdr(Fields),
                Stbl,
                xar_top_slash_mark_one(
                    (Base ++ "-with-" ++ F),
                    Stbl,
                    xar_top_slash_mark_one((Base ++ "-" ++ F), Stbl, Kw)
                )
            )
    end.

%% Walk the symbol table and mark every slash-bearing top-level declaration plus its derived
%% `make-`/`-p`/field helpers, so `|m/s-x|` reads as an accessor of top-level `|m/s|`, not module `m`.
xar_top_slash_marks_loop(Ks, Stbl, Kw) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Kw;
        false ->
            K = al_car(Ks),
            case ((al_len(K) > 11) andalso
                (al_sub(K, 0, 11) =:= "__top_type_") andalso
                (xar_last_slash_loop(K, 11, al_len(K), -1) > 0)) of
                true ->
                    Base = al_sub(K, 11, al_len(K)),
                    Kw1 = xar_top_slash_mark_one(Base, Stbl, Kw),
                    Kw2 = xar_top_slash_mark_one(("make-" ++ Base), Stbl, Kw1),
                    Kw3 = xar_top_slash_mark_one((Base ++ "-p"), Stbl, Kw2),
                    xar_top_slash_marks_loop(
                        al_cdr(Ks),
                        Stbl,
                        xar_top_slash_field_marks(Base, maps:get(Base, Stbl, nil), Stbl, Kw3)
                    );
                false -> xar_top_slash_marks_loop(al_cdr(Ks), Stbl, Kw)
            end
    end.

%% Seed a keyword table with the program's top-level slash-name marks before any identifier is
%% sanitized, so mangling and rendering agree on which names are module-qualified.
xar_top_slash_marks(Stbl, Kw) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> Kw;
        false -> xar_top_slash_marks_loop(maps:keys(Stbl), Stbl, Kw)
    end.

%% Collect the raw `make-<struct>` constructor names the Rust backend synthesizes. They never appear as symbols in
%% the source, so without them the mangling table is not injective over the names actually emitted: `(struct a-b ...)`
%% beside `(struct a_b ...)`, or `(struct point ...)` beside a user `make_point` def, would collide on one `pub fn`.
xar_synth_ctor_names(Stk, Seen, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_synth_ctor_names(Rest, Seen, Acc);
                false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                    true -> xar_synth_ctor_names(xar_append_fast(al_cdr(al_cdr(F)), Rest), Seen, Acc);
                    false -> case (((al_car(F) =:= struct) orelse (al_car(F) =:= defstruct)) andalso al_pairp(al_cdr(F))) of
                        true -> {values, _Ssym, Sraw, _Tps} = xar_split_type_hdr(al_car(al_cdr(F))),
                        Nm = ("make-" ++ Sraw),
                        case ((al_len(Sraw) =:= 0) orelse maps:is_key(Nm, Seen)) of
                            true -> xar_synth_ctor_names(Rest, Seen, Acc);
                            false -> xar_synth_ctor_names(Rest, al_put(Seen, Nm, true), al_cons(Nm, Acc))
                        end;
                        false -> xar_synth_ctor_names(Rest, Seen, Acc)
                    end
                end
            end
    end.

%% Build the seen-set of already-collected program symbols so a synthesized constructor name is never mangled twice.
% -spec xar_name_set(xar_strlist(), xar_strset()) -> xar_strset().
xar_name_set(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xar_name_set(al_cdr(Names), al_put(Acc, al_car(Names), true))
    end.

%% Build the per-target keyword + injective-mangling table (`qm:`, `tl:`, `int:`, `mg:`, `out:`) for
%% an entire parsed program.
% -spec xar_build_mangle(any(), string(), any()) -> map().
xar_build_mangle(Forms, Lang, Stbl) ->
    Kw00 = al_put(xar_kw_map(Lang), "qm-on", true),
    Kw0 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Names0 = xar_collect_syms(Forms, nil, #{}, nil),
    Names = case (Lang =:= "rust") of
        true -> xar_append_fast(Names0, xar_synth_ctor_names(Forms, xar_name_set(Names0, #{}), nil));
        false -> Names0
    end,
    Udefs = xar_user_defs_loop(Forms, #{}),
    Inames = xar_internal_names(),
    Taken0 = xar_mark_internal(maps:keys(Inames), xar_mangle_reserved(Lang)),
    Kw1 = xar_mangle_marks_pfx(maps:keys(Inames), "int: ", Kw0),
    {values, Bases, Bmap} = xar_mangle_bases_and_map(Names, Lang, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_mangle_assign2(Names, Lang, Kw0, Bases, Bmap, Taken0, #{}, #{}, Udefs, Inames),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw1, Ov)), scache, Scache).

%% Return a map containing all entries of the base map overlaid with entries from an extra map.
% -spec xar_merge_map(#{K => V}, #{K => V}) -> #{K => V}.
xar_merge_map(M, Extra) ->
    xar_merge_keys(M, Extra, maps:keys(Extra)).

%% Tail-recursively copy a key list from an overlay map into a target map.
% -spec xar_merge_keys(#{K => V}, #{K => V}, list(K)) -> #{K => V}.
xar_merge_keys(M, Extra, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xar_merge_keys(al_put(M, al_car(Ks), maps:get(al_car(Ks), Extra, nil)), Extra, al_cdr(Ks))
    end.

%% Keyword map for LANG that carries the program's mangling table (falls back to plain).
% -spec xar_stbl_kw(any(), string()) -> map().
xar_stbl_kw(Stbl, Lang) ->
    K = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__kw_" ++ Lang), Stbl, nil)
    end,
    case (K =:= nil orelse K =:= []) of
        true -> xar_kw_map(Lang);
        false -> K
    end.

%% Type / variant names go through PascalCase, which is not injective either
%% (`foo-bar` and `foo_bar` -> FooBar).  Disambiguate with a numeric suffix.
%% Check whether a symbol-table key is a recorded PascalCase type or variant entry (`__pascal_*`).
% -spec xar_pascal_key_p(string()) -> boolean().
xar_pascal_key_p(K) ->
    ((al_len(K) > 9) andalso (al_sub(K, 0, 9) =:= "__pascal_")).

%% Extract the unqualified lowercased type/variant name from a `__pascal_*` symbol-table key,
%% preserving slashes inside top-level bare symbols while stripping inline module prefixes.
% -spec xar_pascal_ulow(string(), map()) -> string().
xar_pascal_ulow(K, Stbl) ->
    Low = al_sub(K, 9, al_len(K)),
    case maps:is_key(("__top_type_" ++ Low), Stbl) of
        true -> Low;
        false ->
            Sl = bytes_find_byte(Low, 0, 47),
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < al_len(Low)) andalso
                al_truthy(xar_inline_mod_p(al_sub(Low, 0, Sl), Stbl))) of
                true -> al_sub(Low, al_wrap((Sl + 1)), al_len(Low));
                false -> Low
            end
    end.

%% Collect unique unqualified PascalCase keys and their base rendered names to detect case-folding
%% collisions.
% -spec xar_pascal_collect(xar_strlist(), map(), map(), xar_strlist()) -> any().
xar_pascal_collect(Ks, Stbl, Bases, Order) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Bases, lists:reverse(Order)};
        false ->
            K = al_car(Ks),
            case (al_truthy(xar_pascal_key_p(K)) andalso
                (not maps:is_key(("low: " ++ xar_pascal_ulow(K, Stbl)), Bases))) of
                true ->
                    Ul = xar_pascal_ulow(K, Stbl),
                    xar_pascal_collect(
                        al_cdr(Ks),
                        Stbl,
                        al_put(al_put(Bases, ("low: " ++ Ul), maps:get(K, Stbl, nil)), ("all: " ++ maps:get(K, Stbl, nil)), true),
                        al_cons(Ul, Order)
                    );
                false -> xar_pascal_collect(al_cdr(Ks), Stbl, Bases, Order)
            end
    end.

%% Pick the first unused numeric suffix (`Name2`, `Name3`, ...) that avoids both assigned and base
%% PascalCase names.
% -spec xar_pascal_fresh(string(), integer(), xar_strset(), map()) -> string().
xar_pascal_fresh(B, K, Taken, All) ->
    Cand = (B ++ al_str(K)),
    case (maps:is_key(Cand, Taken) orelse maps:is_key(("all: " ++ Cand), All)) of
        true -> xar_pascal_fresh(B, al_wrap((K + 1)), Taken, All);
        false -> Cand
    end.

%% Assign disambiguated PascalCase names for any distinct Alien types/variants that collapse to the
%% same PascalCase spelling.
% -spec xar_pascal_assign(xar_strlist(), map(), xar_strset(), xar_strmap()) -> xar_strmap().
xar_pascal_assign(Lows, Bases, Taken, Final) ->
    case (Lows =:= nil orelse Lows =:= []) of
        true -> Final;
        false ->
            Low = al_car(Lows),
            B = maps:get(("low: " ++ Low), Bases, nil),
            case maps:is_key(B, Taken) of
                true ->
                    Cand = xar_pascal_fresh(B, 2, Taken, Bases),
                    xar_pascal_assign(al_cdr(Lows), Bases, al_put(Taken, Cand, true), al_put(Final, Low, Cand));
                false -> xar_pascal_assign(al_cdr(Lows), Bases, al_put(Taken, B, true), Final)
            end
    end.

%% Rewrite colliding `__pascal_*` entries in the symbol table with their disambiguated names.
% -spec xar_pascal_apply(xar_strlist(), map(), xar_strmap()) -> map().
xar_pascal_apply(Ks, Stbl, Final) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Stbl;
        false ->
            K = al_car(Ks),
            Hit = case al_truthy(xar_pascal_key_p(K)) of
                true -> maps:get(xar_pascal_ulow(K, Stbl), Final, nil);
                false -> nil
            end,
            xar_pascal_apply(
                al_cdr(Ks),
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Stbl;
                    false -> al_put(Stbl, K, Hit)
                end,
                Final
            )
    end.

%% Make PascalCase type and variant rendering injective across the whole file so distinct types never
%% share a class/enum name.
xar_fix_pascal_collisions(Stbl) ->
    Ks = maps:keys(Stbl),
    {values, Bases, Lows} = xar_pascal_collect(Ks, Stbl, #{}, nil),
    Final = xar_pascal_assign(Lows, Bases, #{}, #{}),
    xar_pascal_apply(Ks, Stbl, Final).

%% Strip a leading `!` uniqueness sigil from a type-name string, returning `(values had-bang
%% base-name)`.
xar_strip_bang(S) ->
    case ((al_len(S) > 1) andalso (al_at(S, 0) =:= 33)) of
        true -> {values, true, al_sub(S, 1, al_len(S))};
        false -> case al_truthy(xar_t18c_bor_head_p(S)) of
            true -> {values, nil, al_sub(S, 1, al_len(S))};
            false -> {values, nil, S}
        end
    end.

%% True for any `&`-prefixed borrow head (`&vec`, `&strbuf`, `&Buf`, ...), excluding `&rest` and `&open`.
% -spec xar_t18c_bor_head_p(any()) -> boolean().
xar_t18c_bor_head_p(S) ->
    (is_list(S) andalso
        (al_len(S) > 1) andalso
        (al_at(S, 0) =:= 38) andalso
        (not (S =:= "&rest")) andalso
        (not (S =:= "&open"))).

%% Scan `s[i..last)` tracking double-quoted strings and `(open, close)` nesting depth to verify `s[0]` matches `s[last]`.
% -spec xar_balanced_wrap_loop(any(), integer(), integer(), integer(), integer(), integer(), any(), any()) -> boolean().
xar_balanced_wrap_loop(S, I, Last, Depth, Open, Close, InStr, Esc) ->
    case (I >= Last) of
        true -> (Depth =:= 1);
        false ->
            C = al_at(S, I),
            case al_truthy(InStr) of
                true -> case al_truthy(Esc) of
                    true -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, true, nil);
                    false -> case (C =:= 92) of
                        true -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, true, true);
                        false -> case (C =:= 34) of
                            true -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, nil, nil);
                            false -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, true, nil)
                        end
                    end
                end;
                false -> case (C =:= 34) of
                    true -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, true, nil);
                    false -> case (C =:= Open) of
                        true -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, al_wrap((Depth + 1)), Open, Close, nil, nil);
                        false -> case (C =:= Close) of
                            true -> Nd = al_wrap((Depth - 1)),
                            case (Nd =< 0) of
                                true -> nil;
                                false -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Nd, Open, Close, nil, nil)
                            end;
                            false -> xar_balanced_wrap_loop(S, al_wrap((I + 1)), Last, Depth, Open, Close, nil, nil)
                        end
                    end
                end
            end
    end.

%% True only when `s` is wrapped in one balanced `(open, close)` delimiter pair spanning `s[0]` to `s[n-1]`.
% -spec xar_balanced_wrap_p(any(), integer(), integer()) -> boolean().
xar_balanced_wrap_p(S, Open, Close) ->
    N = al_len(S),
    case (N >= 2) of
        true ->
            case (al_at(S, 0) =:= Open) of
                true ->
                    case (al_at(S, al_wrap((N - 1))) =:= Close) of
                        true ->
                            xar_balanced_wrap_loop(S, 1, al_wrap((N - 1)), 1, Open, Close, nil, nil);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Split a quoted list into leading elements, improper-tail flag, and tail datum (stopping before `__xa_vec_lit`).
% local
xar_quote_split_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), nil, nil};
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_quote_split_list(al_cdr(Xs), al_cons(al_car(Xs), Acc));
            false -> {values, lists:reverse(Acc), true, Xs}
        end
    end.

%% Push `n` copies of `item` onto `ops` in O(n) tail-recursively.
% local
% -spec xar_push_repeat(integer(), any(), any()) -> any().
xar_push_repeat(N, Item, Ops) ->
    case (N =< 0) of
        true -> Ops;
        false -> xar_push_repeat(al_wrap((N - 1)), Item, al_cons(Item, Ops))
    end.

%% Push comma-separated `('val . e)` stream ops onto `tail-ops` from reversed elements `relems`.
% local
% -spec xar_quote_push_seq(any(), string(), any(), boolean()) -> any().
xar_quote_push_seq(Relems, Sep, TailOps, First) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> TailOps;
        false ->
            Op1 = al_cons(val, al_car(Relems)),
            Ops1 = case al_truthy(First) of
                true -> al_cons(Op1, TailOps);
                false -> [Op1 | al_cons(al_cons(lit, Sep), TailOps)]
            end,
            xar_quote_push_seq(al_cdr(Relems), Sep, Ops1, nil)
    end.

%% Push nested `dot-open e dot-sep ... tail dot-close...` stream ops onto `tail-ops` from reversed elements `relems`.
% local
% -spec xar_quote_push_cons_ops(any(), string(), string(), any()) -> any().
xar_quote_push_cons_ops(Relems, Dopen, Dsep, TailOps) ->
    case (Relems =:= nil orelse Relems =:= []) of
        true -> TailOps;
        false ->
            xar_quote_push_cons_ops(
                al_cdr(Relems),
                Dopen,
                Dsep,
                [al_cons(lit, Dopen) | [al_cons(val, al_car(Relems)) | al_cons(al_cons(lit, Dsep), TailOps)]]
            )
    end.

%% Flat O(N) explicit-stack quote fragment streamer used beyond nesting depth 16 to avoid O(D^3) indentation blowup.
%% cfg = #(open close vopen vclose empty-list dot-mode dot-open dot-sep dot-close)
% local
% -spec xar_quote_stream_loop(any(), any(), any(), xar_strlist()) -> string().
xar_quote_stream_loop(Ops, AtomFn, Cfg, RevFrags) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> bytes_concat(lists:reverse(RevFrags));
        false ->
            Op = al_car(Ops),
            Rem = al_cdr(Ops),
            Tag = al_car(Op),
            Val = al_cdr(Op),
            case (Tag =:= lit) of
                true -> xar_quote_stream_loop(Rem, AtomFn, Cfg, al_cons(Val, RevFrags));
                false -> case (is_tuple(Val) andalso element(1, Val) =:= al_vec) of
                    true -> xar_quote_stream_loop(
                        al_cons([lst | al_cons(true, xar_vec_to_list(Val))], Rem),
                        AtomFn,
                        Cfg,
                        RevFrags
                    );
                    false -> case ((Tag =:= val) andalso (is_list(Val) andalso Val =/= [])) of
                        true -> IsVec = (is_atom(al_car(Val)) andalso (al_car(Val) =:= '__xa_vec_lit')),
                        xar_quote_stream_loop(
                            al_cons([lst | al_cons(IsVec, case al_truthy(IsVec) of
                                true -> al_cdr(Val);
                                false -> Val
                            end)], Rem),
                            AtomFn,
                            Cfg,
                            RevFrags
                        );
                        false -> case (Tag =:= val) of
                            true -> xar_quote_stream_loop(Rem, AtomFn, Cfg, al_cons(AtomFn(Val), RevFrags));
                            false -> IsVec_1 = al_car(Val),
                            Xs = al_cdr(Val),
                            {values, Elems, Imp, Tail} = xar_quote_split_list(Xs, nil),
                            case ((not al_truthy(Imp)) andalso (Elems =:= nil orelse Elems =:= [])) of
                                true -> S = case al_truthy(IsVec_1) of
                                    true -> (al_at(Cfg, 2) ++ al_at(Cfg, 3));
                                    false -> al_at(Cfg, 4)
                                end,
                                xar_quote_stream_loop(Rem, AtomFn, Cfg, al_cons(S, RevFrags));
                                false -> case (not al_truthy(Imp)) of
                                    true -> Opn = case al_truthy(IsVec_1) of
                                        true -> al_at(Cfg, 2);
                                        false -> al_at(Cfg, 0)
                                    end,
                                    Cls = case al_truthy(IsVec_1) of
                                        true -> al_at(Cfg, 3);
                                        false -> al_at(Cfg, 1)
                                    end,
                                    Ops1 = xar_quote_push_seq(lists:reverse(Elems), ", ", al_cons(al_cons(lit, Cls), Rem), true),
                                    xar_quote_stream_loop(al_cons(al_cons(lit, Opn), Ops1), AtomFn, Cfg, RevFrags);
                                    false -> case (al_at(Cfg, 5) =:= 'erl-bar') of
                                        true -> Ops0 = case al_truthy(IsVec_1) of
                                            true -> al_cons(al_cons(lit, "}"), Rem);
                                            false -> Rem
                                        end,
                                        Ops1_1 = al_cons(al_cons(lit, al_at(Cfg, 8)), Ops0),
                                        Ops2 = [al_cons(lit, al_at(Cfg, 7)) | al_cons(al_cons(val, Tail), Ops1_1)],
                                        Ops3 = xar_quote_push_seq(lists:reverse(Elems), ", ", Ops2, true),
                                        Ops4 = al_cons(al_cons(lit, al_at(Cfg, 6)), Ops3),
                                        Ops5 = case al_truthy(IsVec_1) of
                                            true -> al_cons(al_cons(lit, "{al_vec, "), Ops4);
                                            false -> Ops4
                                        end,
                                        xar_quote_stream_loop(Ops5, AtomFn, Cfg, RevFrags);
                                        false -> N = xar_proper_list_len(Elems),
                                        Ops1_2 = xar_push_repeat(N, al_cons(lit, al_at(Cfg, 8)), Rem),
                                        Ops2_1 = al_cons(al_cons(val, Tail), Ops1_2),
                                        Ops3_1 = xar_quote_push_cons_ops(lists:reverse(Elems), al_at(Cfg, 6), al_at(Cfg, 7), Ops2_1),
                                        xar_quote_stream_loop(Ops3_1, AtomFn, Cfg, RevFrags)
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Fold reversed leading elements of a dotted quoted list onto `tail-s` according to `cfg`.
% local
% -spec xar_quote_fold_dot(any(), boolean(), xar_strlist(), string()) -> string().
xar_quote_fold_dot(Cfg, IsVec, Racc, TailS) ->
    case (al_at(Cfg, 5) =:= 'erl-bar') of
        true ->
            Inner = (al_at(Cfg, 6) ++ string_join(lists:reverse(Racc), ", ") ++ al_at(Cfg, 7) ++ TailS ++ al_at(Cfg, 8)),
            case al_truthy(IsVec) of
                true -> ("{al_vec, " ++ Inner ++ "}");
                false -> Inner
            end;
        false -> xar_wrap_cons_chain(al_at(Cfg, 6), al_at(Cfg, 7), al_at(Cfg, 8), lists:reverse(Racc), TailS)
    end.

%% Explicit-stack iterative quote renderer: preserves exact `fmt-list-fn` formatting for depth < 16 and switches to O(N) streaming at depth >= 16.
% local
% -spec xar_render_quote_loop(atom(), any(), any(), integer(), any(), any(), any()) -> string().
xar_render_quote_loop(Mode, Cur, Stk, Depth, AtomFn, FmtListFn, Cfg) ->
    case (Mode =:= enter) of
        true -> case (Depth >= 16) of
            true -> xar_render_quote_loop(
                ret,
                xar_quote_stream_loop([al_cons(val, Cur)], AtomFn, Cfg, nil),
                Stk,
                Depth,
                AtomFn,
                FmtListFn,
                Cfg
            );
            false -> case (is_tuple(Cur) andalso element(1, Cur) =:= al_vec) of
                true -> Elems = xar_vec_to_list(Cur),
                case (Elems =:= nil orelse Elems =:= []) of
                    true -> xar_render_quote_loop(ret, FmtListFn(nil, true), Stk, Depth, AtomFn, FmtListFn, Cfg);
                    false ->
                        xar_render_quote_loop(
                            enter,
                            al_car(Elems),
                            al_cons(al_vec([qlist, true, nil, al_cdr(Elems), nil, nil]), Stk),
                            al_wrap((Depth + 1)),
                            AtomFn,
                            FmtListFn,
                            Cfg
                        )
                end;
                false -> case (is_list(Cur) andalso Cur =/= []) of
                    true -> IsVec = (is_atom(al_car(Cur)) andalso (al_car(Cur) =:= '__xa_vec_lit')),
                    Xs = case al_truthy(IsVec) of
                        true -> al_cdr(Cur);
                        false -> Cur
                    end,
                    {values, Elems_1, Imp, Tail} = xar_quote_split_list(Xs, nil),
                    case ((not al_truthy(Imp)) andalso (Elems_1 =:= nil orelse Elems_1 =:= [])) of
                        true -> xar_render_quote_loop(ret, FmtListFn(nil, IsVec), Stk, Depth, AtomFn, FmtListFn, Cfg);
                        false -> case (Elems_1 =:= nil orelse Elems_1 =:= []) of
                            true -> xar_render_quote_loop(enter, Tail, Stk, Depth, AtomFn, FmtListFn, Cfg);
                            false -> xar_render_quote_loop(
                                enter,
                                al_car(Elems_1),
                                al_cons(al_vec([qlist, IsVec, Imp, al_cdr(Elems_1), Tail, nil]), Stk),
                                al_wrap((Depth + 1)),
                                AtomFn,
                                FmtListFn,
                                Cfg
                            )
                        end
                    end;
                    false -> xar_render_quote_loop(ret, AtomFn(Cur), Stk, Depth, AtomFn, FmtListFn, Cfg)
                end
            end
        end;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Cur;
            false -> Fr = al_car(Stk),
            Rest = al_cdr(Stk),
            Tag = al_at(Fr, 0),
            case (Tag =:= qtail) of
                true ->
                    xar_render_quote_loop(
                        ret,
                        xar_quote_fold_dot(Cfg, al_at(Fr, 1), al_at(Fr, 2), Cur),
                        Rest,
                        al_wrap((Depth - 1)),
                        AtomFn,
                        FmtListFn,
                        Cfg
                    );
                false ->
                    IsVec_1 = al_at(Fr, 1),
                    Imp_1 = al_at(Fr, 2),
                    Rem = al_at(Fr, 3),
                    Tail_1 = al_at(Fr, 4),
                    Nacc = al_cons(Cur, al_at(Fr, 5)),
                    case (not (Rem =:= nil orelse Rem =:= [])) of
                        true -> xar_render_quote_loop(
                            enter,
                            al_car(Rem),
                            al_cons(al_vec([qlist, IsVec_1, Imp_1, al_cdr(Rem), Tail_1, Nacc]), Rest),
                            Depth,
                            AtomFn,
                            FmtListFn,
                            Cfg
                        );
                        false -> case al_truthy(Imp_1) of
                            true -> xar_render_quote_loop(
                                enter,
                                Tail_1,
                                al_cons(al_vec([qtail, IsVec_1, Nacc]), Rest),
                                Depth,
                                AtomFn,
                                FmtListFn,
                                Cfg
                            );
                            false -> xar_render_quote_loop(
                                ret,
                                FmtListFn(lists:reverse(Nacc), IsVec_1),
                                Rest,
                                al_wrap((Depth - 1)),
                                AtomFn,
                                FmtListFn,
                                Cfg
                            )
                        end
                    end
            end
        end
    end.

%% Entry point for O(N) stack-safe quoted-datum rendering across all target languages.
% -spec xar_render_quote_iter(any(), any(), any(), any()) -> string().
xar_render_quote_iter(Q, AtomFn, FmtListFn, Cfg) ->
    xar_render_quote_loop(enter, Q, nil, 0, AtomFn, FmtListFn, Cfg).

%% Peel nested 1-element `#(...)` / `(__xa_vec_lit x)` wrappers iteratively in O(1) stack.
% -spec xar_peel_singleton_vec(any(), integer()) -> any().
xar_peel_singleton_vec(Expr, Count) ->
    case ((is_tuple(Expr) andalso element(1, Expr) =:= al_vec) andalso (al_len(Expr) =:= 1)) of
        true -> xar_peel_singleton_vec(al_at(Expr, 0), al_wrap((Count + 1)));
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            is_atom(al_car(Expr)) andalso
            (al_car(Expr) =:= '__xa_vec_lit') andalso
            al_pairp(al_cdr(Expr)) andalso
            al_null(al_cdr(al_cdr(Expr)))) of
            true -> xar_peel_singleton_vec(al_car(al_cdr(Expr)), al_wrap((Count + 1)));
            false -> {values, Count, Expr}
        end
    end.

%% Wrap `inner` with `count` nested copies of `open` and `close` in one O(N) `bytes-concat`.
% -spec xar_repeat_wrap(string(), string(), integer(), string()) -> string().
xar_repeat_wrap(Open, Close, Count, Inner) ->
    Sfxs = xar_push_repeat(Count, Close, nil),
    Parts = xar_push_repeat(Count, Open, al_cons(Inner, Sfxs)),
    bytes_concat(Parts).

%% Peel a right-nested unshadowed `(cons h1 (cons h2 ... tail))` chain iteratively in O(1) stack.
% -spec xar_peel_cons_chain(any(), any(), any(), integer()) -> any().
xar_peel_cons_chain(Expr, Env, HeadsRev, Count) ->
    case ((is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        (al_str(al_car(Expr)) =:= "cons") andalso
        al_null(maps:get("cons", xar_env_rmap(Env), nil)) andalso
        (xar_proper_list_len(al_cdr(Expr)) =:= 2)) of
        true ->
            xar_peel_cons_chain(
                al_car(al_cdr(al_cdr(Expr))),
                Env,
                al_cons(al_car(al_cdr(Expr)), HeadsRev),
                al_wrap((Count + 1))
            );
        false -> {values, Count, lists:reverse(HeadsRev), Expr}
    end.

%% Assemble `open h1 sep open h2 sep ... tail-s close...` in O(N) with a single `bytes-concat`.
% local
% -spec xar_wrap_cons_loop(string(), string(), string(), xar_strlist(), xar_strlist(), xar_strlist(), string()) -> string().
xar_wrap_cons_loop(Open, Sep, Close, Hs, RevPfxs, Sfxs, TailS) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(TailS, Sfxs)));
        false ->
            xar_wrap_cons_loop(
                Open,
                Sep,
                Close,
                al_cdr(Hs),
                [Sep | [al_car(Hs) | al_cons(Open, RevPfxs)]],
                al_cons(Close, Sfxs),
                TailS
            )
    end.

%% Render a peeled right-nested `cons` chain as one O(N) `bytes-concat`.
% -spec xar_wrap_cons_chain(string(), string(), string(), xar_strlist(), string()) -> string().
xar_wrap_cons_chain(Open, Sep, Close, Heads, TailS) ->
    xar_wrap_cons_loop(Open, Sep, Close, Heads, nil, nil, TailS).

%% Check whether an unshadowed `and`/`or` expression nests the same head `limit` or more levels deep.
% local
% -spec xar_andor_deep_loop(string(), any(), integer()) -> boolean().
xar_andor_deep_loop(Hn, Xs, Limit) ->
    case (Limit =< 0) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> LastE = xar_list_last(Xs),
            FirstE = al_car(Xs),
            case ((is_list(LastE) andalso LastE =/= []) andalso
                is_atom(al_car(LastE)) andalso
                (al_str(al_car(LastE)) =:= Hn) andalso
                al_pairp(al_cdr(LastE))) of
                true -> xar_andor_deep_loop(Hn, al_cdr(LastE), al_wrap((Limit - 1)));
                false -> case ((is_list(FirstE) andalso FirstE =/= []) andalso
                    is_atom(al_car(FirstE)) andalso
                    (al_str(al_car(FirstE)) =:= Hn) andalso
                    al_pairp(al_cdr(FirstE))) of
                    true -> xar_andor_deep_loop(Hn, al_cdr(FirstE), al_wrap((Limit - 1)));
                    false -> nil
                end
            end
        end
    end.

%% Iteratively flatten associative nested `(hn ...)` operands via an explicit worklist in O(N) time and O(1) stack.
% local
% -spec xar_flatten_andor_wl(string(), any(), any()) -> any().
xar_flatten_andor_wl(Hn, Wl, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cur = al_car(Wl),
            Rem = al_cdr(Wl),
            case ((is_list(Cur) andalso Cur =/= []) andalso
                is_atom(al_car(Cur)) andalso
                (al_str(al_car(Cur)) =:= Hn) andalso
                al_pairp(al_cdr(Cur)) andalso
                al_truthy(xar_proper_list_p(al_cdr(Cur)))) of
                true -> xar_flatten_andor_wl(Hn, xar_append_fast(al_cdr(Cur), Rem), Acc);
                false -> xar_flatten_andor_wl(Hn, Rem, al_cons(Cur, Acc))
            end
    end.

%% Flatten deeply nested unshadowed `(and ...)` / `(or ...)` trees (depth >= 8) to prevent O(D^3) indentation DoS.
% -spec xar_flatten_andor_args(string(), any(), any()) -> any().
xar_flatten_andor_args(Hn, Args, Env) ->
    case (al_null(maps:get(Hn, xar_env_rmap(Env), nil)) andalso
        al_truthy(xar_andor_deep_loop(Hn, Args, 8))) of
        true -> xar_flatten_andor_wl(Hn, Args, nil);
        false -> Args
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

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

