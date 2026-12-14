% [Alien pure view (erlang) | 152 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_cpp_spaces_loop/2, xar_cpp_indent/1, xar_cpp_oct_byte/1, xar_cpp_bidi_len/3, xar_cpp_oct_span/4, xar_cpp_escape_str_loop/6, xar_cpp_escape_str/1, xar_cpp_ends_with_bs_p/2, xar_cpp_sanitize_comment_loop/6, xar_cpp_sanitize_comment/2, xar_cpp_render_doc_prefix_loop/2, xar_cpp_render_docblock_for/4, xar_cpp_annotate_line/1, xar_cpp_fix_utf8/1, xar_cpp_kw_map/0, xar_cpp_helper_names/0, xar_cpp_internal_names/0, xar_cpp_no_dunder_loop/5, xar_cpp_fix_head/2, xar_cpp_sanitize_ident_base/2, xar_cpp_decl_pascal/4, xar_cpp_user_defs_loop/2, xar_cpp_top_slash_defs_loop/3, xar_cpp_build_mangle/2, xar_cpp_fn_name_for/3, xar_cpp_lookup_pascal/4, xar_cpp_env_lookup/3, xar_cpp_collect_top_defs/4, xar_cpp_seed_def_names/4, xar_cpp_env_seed_top_defs/2, xar_cpp_tparam_fresh/2, xar_cpp_add_str_set/2, xar_cpp_disambig_tparams_loop/5, xar_cpp_disambig_tparams/5, xar_cpp_erased_t15_impl_key/3, xar_cpp_check_t15_labels/4, xar_cpp_render_type_tp/5, xar_cpp_render_ret_type_tp/5, xar_cpp_tuple_alval_loop/2, xar_cpp_trait_name_in/4, xar_cpp_trait_name/3, xar_cpp_concept_pname/3, xar_cpp_concept_params_one/7, xar_cpp_concept_params/7, xar_cpp_method_raw/3, xar_cpp_member_ptys_loop/5, xar_cpp_member_sig_key/4, xar_cpp_impl_has_sig_p/5, xar_cpp_eff_impl_mod/3, xar_cpp_earlier_has_sig_p/7, xar_cpp_has_bool_pty_p/1, xar_cpp_bool_wrap_p/5, xar_cpp_bool_wrap_parts/7, xar_cpp_bool_wrap_decl/5, xar_cpp_impl_member_for/5, xar_cpp_impl_members_named/4, xar_cpp_concept_reqs/7, xar_cpp_concept_args/4, xar_cpp_impl_protos_for/6, xar_cpp_impl_bool_wraps/6, xar_cpp_trait_impl_protos/6, xar_cpp_impl_protos/4, xar_cpp_render_trait_env/3, xar_cpp_cons_note/3, xar_cpp_render_impl_env/3, xar_cpp_render_impl_defs/4, xar_cpp_fmt_tparams_decl_opts/3, xar_cpp_fmt_tparams_decl/2, xar_cpp_tparam_entry/7, xar_cpp_requires_terms/6, xar_cpp_bound_out_of_ns_p/3, xar_cpp_tparams_decl_b/7, xar_cpp_tparam_entries/8, xar_cpp_fmt_tparams_use/1, xar_cpp_resolve_alias_loop/4, xar_cpp_resolve_alias/3, xar_cpp_split_targs_loop/6, xar_cpp_trim_spaces_l/3, xar_cpp_trim_spaces_r/3, xar_cpp_trim_spaces/1, xar_cpp_split_targs/1, xar_cpp_tuple_elem_tys/1, xar_cpp_in_fn_p/1, xar_cpp_cap_ref/1, xar_cpp_cap_val/1, xar_cpp_stbl_in_fn/1, xar_cpp_keyword_sym_p/1, xar_cpp_int_lit/1, xar_cpp_render_quote_list/2, xar_cpp_render_qq_list/5, xar_cpp_wrap_recv/1, xar_cpp_static_bool_p/3, xar_cpp_all_static_bool_p/3, xar_cpp_alien_ty_is_list_p/3, xar_cpp_expr_is_list_p/3, xar_cpp_render_cond/3, xar_cpp_render_andor/4, xar_cpp_infix_op/1, xar_cpp_cmp_op_p/1, xar_cpp_all_atoms_p/1, xar_cpp_cmp_bind_loop/5, xar_cpp_render_cmp_chain_safe/5, xar_cpp_render_infix/4, xar_cpp_render_map_pairs/2, xar_cpp_render_map_expr/3, xar_cpp_short_type_name/1, xar_cpp_last_colons/4, xar_cpp_type_matches_p/2, xar_cpp_extract_targs_any/2, xar_cpp_default_targs_loop/2, xar_cpp_zip_tmap/3, xar_cpp_render_adt_fields/8, xar_cpp_render_adt_lit_ty/5, xar_cpp_env_for_callee_mod/3, xar_cpp_ty_mentions_tpset_p/2, xar_cpp_render_call_args/7, xar_cpp_expr_is_boxed_p/3, xar_cpp_try_struct_acc/4, xar_cpp_try_type_pred/4, xar_cpp_render_iife_ret/5, xar_cpp_render_iife/3, xar_cpp_mutates_outer_p/3, xar_cpp_param_raw_set/3, xar_cpp_render_lambda_expr/4, xar_cpp_static_int_expr_p/2, xar_cpp_static_ty/3, xar_cpp_ternary_same_kind_p/4, xar_cpp_render_tuple_args/5, xar_cpp_render_typed_expr/4, xar_cpp_render_ret_expr/3, xar_cpp_binding_ty/2, xar_cpp_dyn_alias_p/2, xar_cpp_ret_needs_narrow_p/5, xar_cpp_pack_args_loop/3, xar_cpp_pack_args/2, xar_cpp_render_user_call/4, xar_cpp_render_index_call/5, xar_cpp_render_builtin_expr/3, xar_cpp_render_expr/3, xar_cpp_pat_list/4]).

%% Build 2-space indentation strings in 8-space chunks for C++20 nesting depths beyond the fast-path cache.
xar_cpp_spaces_loop(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> case (N >= 4) of
            true -> xar_cpp_spaces_loop(al_wrap((N - 4)), al_cons("        ", Acc));
            false -> xar_cpp_spaces_loop(al_wrap((N - 1)), al_cons("  ", Acc))
        end
    end.

%% Return 2-space indentation for a C++20 nesting level, fast-pathing depths 0..8 and capping at 256 levels.
xar_cpp_indent(Lvl) ->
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
        7 -> "              ";
        8 -> "                ";
        _ -> xar_cpp_spaces_loop(Clvl, nil)
    end.

%% Format a byte as a 3-digit C++ octal escape `\NNN` (immune to greedy hex-escape continuation).
xar_cpp_oct_byte(Cc) ->
    ("\\" ++ bytes_byte(al_wrap((48 + ((Cc bsr 6) band 7)))) ++ bytes_byte(al_wrap((48 + ((Cc bsr 3) band 7)))) ++ bytes_byte(al_wrap((48 + (Cc band 7))))).

%% Check whether byte sequence at `i` in `s` is a UTF-8 bidirectional control character (`-Wbidi-chars`).
xar_cpp_bidi_len(S, I, N) ->
    C0 = al_at(S, I),
    case ((C0 =:= 216) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 156)) of
        true -> 2;
        false -> case ((C0 =:= 226) andalso (al_wrap((I + 2)) < N)) of
            true -> C1 = al_at(S, al_wrap((I + 1))),
            C2 = al_at(S, al_wrap((I + 2))),
            case ((C1 =:= 128) andalso
                ((C2 =:= 142) orelse (C2 =:= 143) orelse ((C2 >= 170) andalso (C2 =< 174)))) of
                true -> 3;
                false -> case ((C1 =:= 129) andalso (C2 >= 166) andalso (C2 =< 169)) of
                    true -> 3;
                    false -> 0
                end
            end;
            false -> 0
        end
    end.

%% Format `k` consecutive raw bytes starting at `i` as 3-digit C++ octal escapes (used for UTF-8 bidi chars).
xar_cpp_oct_span(S, I, K, Acc) ->
    case (K =< 0) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xar_cpp_oct_span(S, al_wrap((I + 1)), al_wrap((K - 1)), al_cons(xar_cpp_oct_byte(al_at(S, I)), Acc))
    end.

%% Tail-recursively escape a byte string into a lossless C++20 double-quoted literal, escaping `??` and bidi chars and tracking embedded NUL bytes.
xar_cpp_escape_str_loop(S, I, N, Seg, Acc, HasNul) ->
    case (I >= N) of
        true ->
            Acc2 = xar_cge_flush(S, Seg, I, Acc),
            Lit = bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", Acc2)))),
            case al_truthy(HasNul) of
                true -> ("std::string(" ++ Lit ++ ", " ++ al_str(N) ++ ")");
                false -> Lit
            end;
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                        true -> xar_cpp_escape_str_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((I + 1)),
                            al_cons(xar_cpp_esc_ascii(Cc), xar_cge_flush(S, Seg, I, Acc)),
                            case HasNul of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Cc =:= 0) end
                        );
                        false -> case ((Cc =:= 63) andalso (I > 0) andalso (al_at(S, al_wrap((I - 1))) =:= 63)) of
                            true -> xar_cpp_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons("\\?", xar_cge_flush(S, Seg, I, Acc)),
                                HasNul
                            );
                            false -> xar_cpp_escape_str_loop(S, al_wrap((I + 1)), N, Seg, Acc, HasNul)
                        end
                    end;
                false ->
                    Bk = xar_cpp_bidi_len(S, I, N),
                    case (Bk > 0) of
                        true ->
                            xar_cpp_escape_str_loop(
                                S,
                                al_wrap((I + Bk)),
                                N,
                                al_wrap((I + Bk)),
                                al_cons(xar_cpp_oct_span(S, I, Bk, nil), xar_cge_flush(S, Seg, I, Acc)),
                                HasNul
                            );
                        false ->
                            K = xar_utf8_seq_len(S, I, N),
                            case (K > 0) of
                                true -> xar_cpp_escape_str_loop(S, al_wrap((I + K)), N, Seg, Acc, HasNul);
                                false ->
                                    xar_cpp_escape_str_loop(
                                        S,
                                        al_wrap((I + 1)),
                                        N,
                                        al_wrap((I + 1)),
                                        al_cons(xar_cpp_oct_byte(Cc), xar_cge_flush(S, Seg, I, Acc)),
                                        HasNul
                                    )
                            end
                    end
            end
    end.

%% Wrap a byte string in a lossless C++20 string literal (`std::string("...", len)` when NUL is present).
xar_cpp_escape_str(S) ->
    xar_cpp_escape_str_loop(S, 0, al_len(S), 0, nil, nil).

%% Test whether `s` ends with `\` optionally followed by horizontal spaces/tabs (C++20 Phase-2 line splice trigger).
xar_cpp_ends_with_bs_p(S, I) ->
    case (I < 0) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(S, I),
            ((C =:= 32) orelse (C =:= 9) orelse (C =:= 11) orelse (C =:= 12))
        end) of
            true -> xar_cpp_ends_with_bs_p(S, al_wrap((I - 1)));
            false -> (al_at(S, I) =:= 92)
        end
    end.

%% Sanitize C++20 comment text: strip line breaks/NUL/bad UTF-8/bidi chars, break `??` trigraphs and block delimiters.
xar_cpp_sanitize_comment_loop(S, I, N, Seg, IsBlock, Acc) ->
    case (I >= N) of
        true ->
            Out = case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false -> bytes_concat(lists:reverse(xar_cge_flush(S, Seg, I, Acc)))
            end,
            case ((not al_truthy(IsBlock)) andalso
                al_truthy(xar_cpp_ends_with_bs_p(Out, al_wrap((al_len(Out) - 1))))) of
                true -> (Out ++ " //");
                false -> Out
            end;
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 0) of
                true -> xar_cpp_sanitize_comment_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((I + 1)),
                    IsBlock,
                    al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                );
                false -> case ((Cc =:= 10) orelse (Cc =:= 13)) of
                    true -> xar_cpp_sanitize_comment_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((I + 1)),
                        IsBlock,
                        al_cons(" ", xar_cge_flush(S, Seg, I, Acc))
                    );
                    false -> case ((Cc =:= 63) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 63)) of
                        true -> xar_cpp_sanitize_comment_loop(
                            S,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((I + 1)),
                            IsBlock,
                            al_cons("? ", xar_cge_flush(S, Seg, I, Acc))
                        );
                        false -> case (al_truthy(IsBlock) andalso
                            (al_wrap((I + 1)) < N) andalso
                            al_truthy(begin
                                D = al_at(S, al_wrap((I + 1))),
                                (((Cc =:= 42) andalso (D =:= 47)) orelse ((Cc =:= 47) andalso (D =:= 42)))
                            end)) of
                            true -> xar_cpp_sanitize_comment_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                IsBlock,
                                al_cons(" ", xar_cge_flush(S, Seg, al_wrap((I + 1)), Acc))
                            );
                            false -> case ((Cc =:= 226) andalso
                                (al_wrap((I + 2)) < N) andalso
                                (al_at(S, al_wrap((I + 1))) =:= 128) andalso
                                ((al_at(S, al_wrap((I + 2))) =:= 168) orelse (al_at(S, al_wrap((I + 2))) =:= 169))) of
                                true -> xar_cpp_sanitize_comment_loop(
                                    S,
                                    al_wrap((I + 3)),
                                    N,
                                    al_wrap((I + 3)),
                                    IsBlock,
                                    al_cons(" ", xar_cge_flush(S, Seg, I, Acc))
                                );
                                false -> case (Cc >= 128) of
                                    true -> Bk = xar_cpp_bidi_len(S, I, N),
                                    case (Bk > 0) of
                                        true ->
                                            xar_cpp_sanitize_comment_loop(
                                                S,
                                                al_wrap((I + Bk)),
                                                N,
                                                al_wrap((I + Bk)),
                                                IsBlock,
                                                al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                                            );
                                        false ->
                                            K = xar_utf8_seq_len(S, I, N),
                                            case (K > 0) of
                                                true -> xar_cpp_sanitize_comment_loop(S, al_wrap((I + K)), N, Seg, IsBlock, Acc);
                                                false ->
                                                    xar_cpp_sanitize_comment_loop(
                                                        S,
                                                        al_wrap((I + 1)),
                                                        N,
                                                        al_wrap((I + 1)),
                                                        IsBlock,
                                                        al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                                                    )
                                            end
                                    end;
                                    false -> xar_cpp_sanitize_comment_loop(S, al_wrap((I + 1)), N, Seg, IsBlock, Acc)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Make arbitrary text safe inside a C++20 single-line or block comment, preventing Phase-2 `\` line splicing and `-Werror` warnings.
xar_cpp_sanitize_comment(S, IsBlock) ->
    xar_cpp_sanitize_comment_loop(S, 0, al_len(S), 0, IsBlock, nil).

%% Format sanitized docblock lines with `/// ` prefixes for C++20 while neutralizing trailing `\` splices, trigraphs, and bidi chars.
xar_cpp_render_doc_prefix_loop(Lines, Acc) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Clean = xar_cpp_sanitize_comment(al_car(Lines), nil),
            Ln = case al_truthy(xar_doc_blank_line_p(Clean)) of
                true -> "///\n";
                false -> ("/// " ++ Clean ++ "\n")
            end,
            xar_cpp_render_doc_prefix_loop(al_cdr(Lines), al_cons(Ln, Acc))
    end.

%% Look up and render the scanned C++20 `///` docblock for an indexed declaration when present.
xar_cpp_render_docblock_for(F, Docmap, DocPfx, Idx) ->
    case ((Docmap =:= nil orelse Docmap =:= []) orelse
        (al_len(DocPfx) =:= 0) orelse
        (not al_truthy(xar_docblock_form_p(F)))) of
        true -> "";
        false ->
            Lines = maps:get((DocPfx ++ al_str(Idx)), Docmap, nil),
            case (Lines =:= nil orelse Lines =:= []) of
                true -> "";
                false -> xar_cpp_render_doc_prefix_loop(Lines, nil)
            end
    end.

%% Format a C++20 `--annotate` line comment safely neutralized against Phase-2 `\` line splicing and `-Werror` warnings.
xar_cpp_annotate_line(Form) ->
    case al_truthy(xar_t11_synth_def_p(Form)) of
        true -> "";
        false ->
            Raw = format_sexp(xar_t11_src_view(Form)),
            Cmp = xar_compact_str_loop(Raw, 0, al_len(Raw), 0, nil, nil),
            ("// Alien: " ++ xar_cpp_sanitize_comment(Cmp, nil) ++ "\n")
    end.

%% Replace raw NUL and invalid UTF-8 bytes outside string literals with `?` so g++ accepts all comments cleanly.
xar_cpp_fix_utf8(S) ->
    xar_go_fix_utf8(S).

%% Return the set of C++20 reserved keywords, alternative operator tokens, prelude/std names, and standard C macros that identifiers must avoid.
% -spec xar_cpp_kw_map() -> map().
xar_cpp_kw_map() ->
    xar_list_to_set(
        [
            "alignas",
            "alignof",
            "and",
            "and_eq",
            "asm",
            "auto",
            "bitand",
            "bitor",
            "bool",
            "break",
            "case",
            "catch",
            "char",
            "char8_t",
            "char16_t",
            "char32_t",
            "class",
            "compl",
            "concept",
            "const",
            "consteval",
            "constexpr",
            "constinit",
            "const_cast",
            "continue",
            "co_await",
            "co_return",
            "co_yield",
            "decltype",
            "default",
            "delete",
            "do",
            "double",
            "dynamic_cast",
            "else",
            "enum",
            "explicit",
            "export",
            "extern",
            "false",
            "final",
            "float",
            "for",
            "friend",
            "goto",
            "if",
            "import",
            "inline",
            "int",
            "long",
            "module",
            "mutable",
            "namespace",
            "new",
            "noexcept",
            "not",
            "not_eq",
            "nullptr",
            "operator",
            "or",
            "or_eq",
            "override",
            "private",
            "protected",
            "public",
            "register",
            "reinterpret_cast",
            "requires",
            "return",
            "short",
            "signed",
            "sizeof",
            "static",
            "static_assert",
            "static_cast",
            "struct",
            "switch",
            "template",
            "this",
            "thread_local",
            "throw",
            "true",
            "try",
            "typedef",
            "typeid",
            "typename",
            "union",
            "unsigned",
            "using",
            "virtual",
            "void",
            "volatile",
            "wchar_t",
            "while",
            "xor",
            "xor_eq",
            "main",
            "std",
            "AlVal",
            "AlSym",
            "AlPid",
            "AlPair",
            "AlMap",
            "AlBox",
            "errno",
            "NULL",
            "EOF",
            "stdin",
            "stdout",
            "stderr",
            "INT8_MIN",
            "INT8_MAX",
            "UINT8_MAX",
            "INT16_MIN",
            "INT16_MAX",
            "UINT16_MAX",
            "INT32_MIN",
            "INT32_MAX",
            "UINT32_MAX",
            "INT64_MIN",
            "INT64_MAX",
            "UINT64_MAX",
            "INT64_C",
            "UINT64_C",
            "SIZE_MAX",
            "PTRDIFF_MIN",
            "PTRDIFF_MAX",
            "INTPTR_MIN",
            "INTPTR_MAX",
            "UINTPTR_MAX",
            "NAN",
            "INFINITY",
            "HUGE_VAL",
            "linux",
            "unix",
            "major",
            "minor",
            "assert",
            "offsetof",
            "exp"
        ]
    ).

%% List all `al_*` and `sexp` C++20 runtime helper functions emitted selectively on demand.
% -spec xar_cpp_helper_names() -> xar_strlist().
xar_cpp_helper_names() ->
    [
        "sexp",
        "al_sym",
        "al_list",
        "al_is_null",
        "al_list_empty",
        "al_truthy",
        "al_and",
        "al_or",
        "al_if",
        "al_first_val",
        "al_unbox",
        "al_div",
        "al_mod",
        "al_shl",
        "al_shr",
        "al_f64_fma",
        "al_f32_fma",
        "al_f64_floor",
        "al_f64_ceil",
        "al_f64_trunc",
        "al_f16_widen",
        "al_f16_narrow",
        "al_fx_add",
        "al_fx_sub",
        "al_fx_mul",
        "al_fx_div",
        "al_fx_neg",
        "al_neg",
        "al_eq",
        "al_equal",
        "al_cons",
        "al_head",
        "al_tail",
        "al_list_head_or",
        "al_is_pair",
        "al_is_vec",
        "al_is_sym",
        "al_is_str",
        "al_is_int",
        "al_is_f64",
        "al_is_map",
        "al_is_list",
        "al_is_future",
        "al_is_pid",
        "al_is_fn",
        "al_at",
        "al_at_c",
        "al_nth",
        "al_vec_ref",
        "al_vec_get_or",
        "al_vec_from_list",
        "al_vec_sum",
        "al_i64_vec_from_list",
        "al_f64_vec_from_list",
        "al_f32_vec_from_list",
        "al_i32_vec_from_list",
        "al_u8_vec_from_list",
        "al_vec_set",
        "al_vec_push",
        "al_vec_dot",
        "al_vec_make",
        "al_i32_vec_make",
        "al_i64_vec_make",
        "al_f64_vec_make",
        "al_f32_vec_make",
        "al_u8_vec_make",
        "al_u8_vec_find",
        "al_append",
        "al_member",
        "al_assoc",
        "al_len",
        "al_sub",
        "al_int",
        "al_f64",
        "al_str",
        "al_cat",
        "al_get",
        "al_map_get_or",
        "al_map_fold",
        "al_put",
        "al_has",
        "al_del",
        "al_map_keys",
        "al_map_vals",
        "al_apply",
        "al_assert",
        "al_error",
        "al_big_int",
        "al_nan",
        "al_inf",
        "al_catch_return",
        "al_return_val",
        "al_future",
        "al_force",
        "al_recv",
        "al_recv_timeout",
        "al_quasiquote",
        "al_unquote",
        "al_unquote_splice",
        "al_values",
        "al_reverse",
        "al_format_sexp",
        "al_string_join",
        "al_string_downcase",
        "al_string_find",
        "al_string_eq_at",
        "al_string_ref",
        "al_print",
        "al_get_if",
        "al_is",
        "al_narrow",
        "al_sha256",
        "al_hmac_sha256",
        "al_bytes_concat",
        "al_bytes_byte",
        "al_bytes_find_byte",
        "al_bytes_skip_ws",
        "al_bytes_scan_atom",
        "al_bytes_u32_at",
        "al_bytes_u32",
        "al_bytes_u64",
        "al_bytes_u16",
        "al_bytes_i64",
        "al_bytes_write_file",
        "al_bytes_read_file",
        "al_try",
        "al_parse_lisp",
        "al_try_parse_lisp",
        "al_read_file",
        "al_write_file",
        "al_write_stdout",
        "al_write_stderr",
        "al_print_err",
        "al_sys_exec",
        "al_sys_time_ns",
        "al_sys_wall_seconds",
        "al_sys_stat",
        "al_sys_argv",
        "al_sys_env",
        "al_sys_mkdir",
        "al_sys_unlink",
        "al_sys_rmdir",
        "al_sys_exit",
        "al_sys_getpid",
        "al_sys_sleep_ms",
        "al_self",
        "al_make_pid",
        "al_spawn",
        "al_send",
        "al_monitor",
        "al_node_listen",
        "al_node_connect",
        "al_node_send",
        "al_pmap",
        "al_pfold",
        "al_abs",
        "al_min",
        "al_max",
        "al_sqrt",
        "al_floor",
        "al_ceil",
        "al_round",
        "al_jit_call"
    ].

%% Return C++20 standard types, prelude types, and runtime helper names that user definitions must not shadow.
% -spec xar_cpp_internal_names() -> xar_strset().
xar_cpp_internal_names() ->
    xar_list_to_set(
        xar_append_fast(
            [
                "AlVal",
                "AlSym",
                "AlPid",
                "AlPair",
                "AlMap",
                "AlBox",
                "std",
                "main",
                "int8_t",
                "int16_t",
                "int32_t",
                "int64_t",
                "uint8_t",
                "uint16_t",
                "uint32_t",
                "uint64_t",
                "size_t",
                "ptrdiff_t",
                "nullptr_t"
            ],
            xar_cpp_helper_names()
        )
    ).

%% Eliminate reserved `__` double-underscore sequences inside a C++20 identifier candidate (`[lex.name]`).
xar_cpp_no_dunder_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
            true -> S;
            false -> bytes_concat(lists:reverse(xar_cge_flush(S, Seg, I, Acc)))
        end;
        false -> case ((al_at(S, I) =:= 95) andalso
            (al_wrap((I + 1)) < N) andalso
            (al_at(S, al_wrap((I + 1))) =:= 95)) of
            true -> xar_cpp_no_dunder_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_wrap((I + 1)),
                al_cons("_x", xar_cge_flush(S, Seg, I, Acc))
            );
            false -> xar_cpp_no_dunder_loop(S, al_wrap((I + 1)), N, Seg, Acc)
        end
    end.

%% Ensure a C++ identifier is non-empty, avoids reserved `__` / `_[A-Z]` / leading digits, and avoids C++ keywords and C macros.
xar_cpp_fix_head(S, Kw) ->
    S0 = case ((al_len(S) =:= 0) orelse al_truthy(xar_cpp_all_under_p(S, 0, al_len(S)))) of
        true -> "v_";
        false -> S
    end,
    S1 = case (string_find(S0, "__", 0) >= 0) of
        true -> xar_cpp_no_dunder_loop(S0, 0, al_len(S0), 0, nil);
        false -> S0
    end,
    C0 = al_at(S1, 0),
    S2 = case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("v_" ++ S1);
        false -> case ((C0 =:= 95) andalso
            (al_len(S1) > 1) andalso
            al_truthy(begin
                C1 = al_at(S1, 1),
                ((C1 >= 65) andalso (C1 =< 90))
            end)) of
            true -> ("v" ++ S1);
            false -> S1
        end
    end,
    case maps:is_key(S2, Kw) of
        true -> (S2 ++ "_");
        false -> S2
    end.

%% Compute the base snake_case C++ identifier for a raw symbol, preserving qualified `mod/member` as `mod::member`.
xar_cpp_sanitize_ident_base(Raw, Kw) ->
    case (Raw =:= "_") of
        true -> "_";
        false ->
            N = al_len(Raw),
            Sl = case ((Raw =:= "/") orelse
                (Raw =:= "fx/") orelse
                (Raw =:= "f64/") orelse
                (Raw =:= "/=") orelse
                (bytes_find_byte(Raw, 0, 47) < 0)) of
                true -> -1;
                false -> xar_last_slash_loop(Raw, 0, N, -1)
            end,
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < N) andalso
                al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
                true ->
                    Pfx = al_sub(Raw, 0, Sl),
                    Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                    (xar_cpp_fmt_mod_path(Pfx, Kw) ++ "::" ++ xar_cpp_sanitize_ident(Mem, Kw));
                false -> xar_cpp_fix_head(xar_san_loop(Raw, 0, N, 0, nil, nil, nil), Kw)
            end
    end.

%% Look up the scanned original PascalCase declaration name for `raw` in `curmod` (preserving `IntList`, `GirKernel`, etc.).
xar_cpp_decl_pascal(Raw, Curmod, Stbl, Kw) ->
    Low = string:lowercase(Raw),
    Qkey = case (Curmod =:= nil orelse Curmod =:= []) of
        true -> Low;
        false -> (Curmod ++ "/" ++ Low)
    end,
    Hit = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get(("__pascal_" ++ Qkey), Stbl, nil)
    end,
    Hit2 = case ((Hit =:= nil orelse Hit =:= []) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__pascal_" ++ Low), Stbl, nil);
        false -> Hit
    end,
    Base = case is_list(Hit2) of
        true -> Hit2;
        false -> xar_pascal_loop(Raw, 0, al_len(Raw), true, nil)
    end,
    xar_cpp_fix_head(Base, Kw).

%% Collect user-defined function, macro, and `defvar` names across top-level and module forms to guard C++ prelude names.
xar_cpp_user_defs_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_cpp_user_defs_loop(Rest, Acc);
                false -> case (((al_car(F) =:= def) orelse
                        (al_car(F) =:= defun) orelse
                        (al_car(F) =:= 'def-') orelse
                        (al_car(F) =:= 'defun-local')) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_cpp_user_defs_loop(Rest, al_put(Acc, Fraw, true));
                    false -> case (((al_car(F) =:= defmacro) orelse (al_car(F) =:= defvar)) andalso
                        al_pairp(al_cdr(F)) andalso
                        is_atom(al_car(al_cdr(F)))) of
                        true -> xar_cpp_user_defs_loop(Rest, al_put(Acc, al_str(al_car(al_cdr(F))), true));
                        false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                            true -> xar_cpp_user_defs_loop(xar_append_fast(al_cdr(al_cdr(F)), Rest), Acc);
                            false -> xar_cpp_user_defs_loop(Rest, Acc)
                        end
                    end
                end
            end
    end.

%% Mark slash-bearing top-level `def`/`defmacro`/`defvar` declarations with `tl:` so they never split as `mod::member`.
xar_cpp_top_slash_defs_loop(Forms, Stbl, Kw) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Kw;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F)))) of
                true -> xar_cpp_top_slash_defs_loop(Rem, Stbl, Kw);
                false -> case (((al_car(F) =:= def) orelse
                        (al_car(F) =:= defun) orelse
                        (al_car(F) =:= 'def-') orelse
                        (al_car(F) =:= 'defun-local')) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_cpp_top_slash_defs_loop(
                        Rem,
                        Stbl,
                        case (bytes_find_byte(Fraw, 0, 47) >= 0) of
                            true -> xar_top_slash_mark_one(Fraw, Stbl, Kw);
                            false -> Kw
                        end
                    );
                    false -> case (((al_car(F) =:= defmacro) orelse (al_car(F) =:= defvar)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Raw = al_str(al_car(al_cdr(F))),
                        xar_cpp_top_slash_defs_loop(
                            Rem,
                            Stbl,
                            case (bytes_find_byte(Raw, 0, 47) >= 0) of
                                true -> xar_top_slash_mark_one(Raw, Stbl, Kw);
                                false -> Kw
                            end
                        );
                        false -> xar_cpp_top_slash_defs_loop(Rem, Stbl, Kw)
                    end
                end
            end
    end.

%% Build the per-program C++20 keyword, `tl:` slash-def, `scache`, and injective mangling table.
xar_cpp_build_mangle(Forms, Stbl) ->
    Kw00 = al_put(xar_cpp_kw_map(), "qm-on", true),
    Kw01 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Kw0 = xar_cpp_top_slash_defs_loop(Forms, Stbl, Kw01),
    Names0 = xar_collect_syms(Forms, nil, #{}, nil),
    Names = xar_append_fast(Names0, xar_synth_ctor_names(Forms, xar_name_set(Names0, #{}), nil)),
    Udefs = xar_cpp_user_defs_loop(Forms, #{}),
    Inames = xar_cpp_internal_names(),
    Res0 = al_put(xar_list_to_set(xar_cpp_helper_names()), "_", true),
    Taken0 = xar_mark_internal(maps:keys(Inames), Res0),
    Kw1 = xar_mangle_marks_pfx(maps:keys(Inames), "int: ", Kw0),
    {values, Bases, Bmap} = xar_cpp_mangle_bases_and_map(Names, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_cpp_mangle_assign2(Names, Kw0, Bases, Bmap, Taken0, #{}, #{}, Udefs),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw1, Ov)), scache, Scache).

%% Format a top-level function name for C++20 (`main` is already reserved to `main_` via `xar-cpp-kw-map`).
xar_cpp_fn_name_for(Raw, _Curmod, Kw) ->
    xar_cpp_sanitize_ident(Raw, Kw).

%% Resolve a type or ADT variant name to its C++20 PascalCase identifier, qualifying cross-namespace inline modules with `::`.
xar_cpp_lookup_pascal(Raw, Env, Stbl, Kw) ->
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
    case (not (Tmod =:= nil orelse Tmod =:= [])) of
        true ->
            Qlow = (Tmod ++ "/" ++ string:lowercase(Mem)),
            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
            end,
            Mbase = xar_cpp_fix_head(
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xar_pascal_loop(Mem, 0, al_len(Mem), true, nil);
                    false -> Hit
                end,
                Kw
            ),
            case ((Cm =:= Tmod) andalso (not al_truthy(maps:get("__cpp_erasure", Stbl, nil)))) of
                true -> Mbase;
                false -> (xar_cpp_fmt_mod_path(Tmod, Kw) ++ "::" ++ Mbase)
            end;
        false ->
            N = al_len(Raw),
            Sl = case ((Raw =:= "/") orelse
                (Raw =:= "fx/") orelse
                (Raw =:= "f64/") orelse
                (Raw =:= "/=") orelse
                (bytes_find_byte(Raw, 0, 47) < 0)) of
                true -> -1;
                false -> xar_last_slash_loop(Raw, 0, N, -1)
            end,
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < N) andalso
                al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
                true ->
                    Pfx = al_sub(Raw, 0, Sl),
                    Mem_1 = al_sub(Raw, al_wrap((Sl + 1)), N),
                    Low = string:lowercase(Raw),
                    Hit_1 = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ Low), Stbl, nil)
                    end,
                    Mbase_1 = case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                        true -> xar_pascal_loop(Mem_1, 0, al_len(Mem_1), true, nil);
                        false -> Hit_1
                    end,
                    (xar_cpp_fmt_mod_path(Pfx, Kw) ++ "::" ++ xar_cpp_fix_head(Mbase_1, Kw));
                false ->
                    Low_1 = string:lowercase(Raw),
                    Hit_2 = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ Low_1), Stbl, nil)
                    end,
                    Base = case (Hit_2 =:= nil orelse Hit_2 =:= []) of
                        true -> xar_pascal_loop(Raw, 0, al_len(Raw), true, nil);
                        false -> Hit_2
                    end,
                    xar_cpp_fix_head(Base, Kw)
            end
    end.

%% Resolve a symbol reference in C++20 by checking local bindings, inline namespaces (`mod::fn`), and injective mangling.
xar_cpp_env_lookup(Raw, Env, Stbl) ->
    Hit = maps:get(Raw, xar_env_rmap(Env), nil),
    case al_truthy(Hit) of
        true -> Hit;
        false ->
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            case ((bytes_find_byte(Raw, 0, 47) < 0) andalso
                al_truthy(begin
                    Uq = xar_env_unqual(Env),
                    ((Uq =:= nil orelse Uq =:= []) orelse (not maps:is_key(string:lowercase(Raw), Uq)))
                end)) of
                true -> xar_cpp_sanitize_ident(Raw, Kw);
                false ->
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, nil, Env, Stbl),
                    case (not (Tmod =:= nil orelse Tmod =:= [])) of
                        true ->
                            Mfn = xar_cpp_sanitize_ident(Mem, Kw),
                            case ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Tmod)) of
                                true -> Mfn;
                                false -> (xar_cpp_fmt_mod_path(Tmod, Kw) ++ "::" ++ Mfn)
                            end;
                        false -> xar_cpp_sanitize_ident(Raw, Kw)
                    end
            end
    end.

%% Pre-register top-level or module function names in the C++20 used-identifier set before rendering bodies.
xar_cpp_collect_top_defs(Forms, Kw, Curmod, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Used;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xar_proper_list_len(F) >= 3) andalso
                ((((al_car(F) =:= defun) orelse
                            (al_car(F) =:= 'defun-local') orelse
                            (al_car(F) =:= def) orelse
                            (al_car(F) =:= 'def-')) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                    ((al_car(F) =:= defmacro) andalso is_atom(al_car(al_cdr(F)))))) of
                true ->
                    {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_cpp_collect_top_defs(Rem, Kw, Curmod, al_put(Used, xar_cpp_fn_name_for(Fraw, Curmod, Kw), true));
                false -> xar_cpp_collect_top_defs(Rem, Kw, Curmod, Used)
            end
    end.

%% Populate the C++20 lexical rename map with top-level/module function and macro bindings.
xar_cpp_seed_def_names(Forms, Rmap, Kw, Curmod) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Rmap;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (xar_proper_list_len(F) >= 3) andalso
                ((((al_car(F) =:= def) orelse
                            (al_car(F) =:= defun) orelse
                            (al_car(F) =:= 'def-') orelse
                            (al_car(F) =:= 'defun-local')) andalso
                        al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                    ((al_car(F) =:= defmacro) andalso is_atom(al_car(al_cdr(F)))))) of
                true ->
                    {values, _Fsym, Raw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_cpp_seed_def_names(
                        al_cdr(Forms),
                        al_put(Rmap, Raw, xar_cpp_fn_name_for(Raw, Curmod, Kw)),
                        Kw,
                        Curmod
                    );
                false -> xar_cpp_seed_def_names(al_cdr(Forms), Rmap, Kw, Curmod)
            end
    end.

%% Seed a C++20 scope environment with top-level or namespace definition names and used-identifier reservations.
xar_cpp_env_seed_top_defs(Forms, Env) ->
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    U1 = xar_cpp_collect_top_defs(Forms, Kw, Cm, xar_env_used(Env)),
    Rm = xar_cpp_seed_def_names(Forms, xar_env_rmap(Env), Kw, Cm),
    al_vec([Rm, U1, Kw, Cm, xar_env_aliases(Env), xar_env_unqual(Env)]).

%% Pick a collision-free C++20 template parameter name, preferring `<Base>T` (e.g. `OkT`, `ErrT`) before numeric suffixes.
xar_cpp_tparam_fresh(Base, Taken) ->
    CandT = (Base ++ "T"),
    case (not maps:is_key(CandT, Taken)) of
        true -> CandT;
        false -> xar_tparam_fresh(Base, 2, Taken)
    end.

%% Insert a list of string names into a `taken` set map.
xar_cpp_add_str_set(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xar_cpp_add_str_set(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Disambiguate C++20 template type parameters against prelude types, scope type declarations, and declaring struct/variant names.
xar_cpp_disambig_tparams_loop(Tps, Kw, Taken, AccVs, Tpmap) ->
    case (Tps =:= nil orelse Tps =:= []) of
        true -> {values, lists:reverse(AccVs), Tpmap};
        false ->
            Tp = al_car(Tps),
            Base = xar_cpp_pascal_ident(Tp, Kw),
            Chosen = case maps:is_key(Base, Taken) of
                true -> xar_cpp_tparam_fresh(Base, Taken);
                false -> Base
            end,
            Ntaken = al_put(Taken, Chosen, true),
            Ntpmap = case maps:is_key(Tp, Tpmap) of
                true -> Tpmap;
                false -> al_put(Tpmap, Tp, Chosen)
            end,
            xar_cpp_disambig_tparams_loop(al_cdr(Tps), Kw, Ntaken, al_cons(Chosen, AccVs), Ntpmap)
    end.

%% Convert C++20 generic header parameters into distinct `typename` names that never shadow declared structs, ADTs, or variants.
xar_cpp_disambig_tparams(Tps, Kw, Env, Stbl, ExtraNames) ->
    {values, Vtps, _Evs} = xar_partition_tparams(Tps),
    case (Vtps =:= nil orelse Vtps =:= []) of
        true -> {values, nil, nil};
        false ->
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            TopTs = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get("__cpp_decl_types_top", Stbl, nil)
            end,
            ModTs = case ((Stbl =:= nil orelse Stbl =:= []) orelse (Cm =:= nil orelse Cm =:= [])) of
                true -> nil;
                false -> maps:get(("__cpp_decl_types_" ++ Cm), Stbl, nil)
            end,
            T0 = case (TopTs =:= nil orelse TopTs =:= []) of
                true -> #{};
                false -> TopTs
            end,
            T1 = case (ModTs =:= nil orelse ModTs =:= []) of
                true -> T0;
                false -> xar_merge_map(T0, ModTs)
            end,
            T2 = xar_cpp_add_str_set(["AlVal", "AlSym", "AlPid", "AlPair", "AlMap", "AlBox", "Std"], T1),
            Taken = xar_cpp_add_str_set(ExtraNames, T2),
            xar_cpp_disambig_tparams_loop(Vtps, Kw, Taken, nil, #{})
    end.

%% Resolve explicitly qualified projection owners through module import aliases.
% local
xar_cpp_projection_owner(Ty, Env, Stbl) ->
    case (al_truthy(Stbl) andalso (is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
        true ->
            Raw = string:lowercase(al_str(al_car(Ty))),
            Home = xar_key_mod(Raw),
            case al_truthy(Home) of
                true ->
                    Aliases = case al_truthy(Env) of
                        true -> xar_env_aliases(Env);
                        false -> nil
                    end,
                    maps:get(("__t15_assoc_" ++ case al_truthy(Aliases) of
    true -> al_map_get_or(Aliases, Home, Home);
    false -> Home
end ++ "/" ++ xar_key_base(Raw)), Stbl, nil);
                false -> xar_t15_projection_trait(Ty, Stbl)
            end;
        false -> nil
    end.

%% Spell a projection as a member of its owning trait specialization.
% local
% -spec xar_cpp_render_projection(any(), any(), any(), any(), any(), any()) -> string().
xar_cpp_render_projection(Ty, Owner, Kw, Env, Stbl, Tpset) ->
    Tname = xar_cpp_trait_name_in(al_str(Owner), Env, Stbl, Kw),
    Aname = xar_cpp_pascal_ident(xar_key_base(al_str(al_car(Ty))), Kw),
    Targs = xar_strip_blk_cmts_list(xar_cpp_render_type_list(al_cdr(Ty), Kw, Env, Stbl, Tpset, nil), nil),
    ("typename " ++ Tname ++ "<" ++ string_join(Targs, ", ") ++ ">::" ++ Aname).

%% Compare specialization arguments after resolving source aliases in the impl's scope.
% -spec xar_cpp_erased_t15_impl_key(any(), string(), any()) -> string().
xar_cpp_erased_t15_impl_key(Rec, Owner, St) ->
    F = xar_impl_rec_form(Rec),
    Kw = xar_cpp_kw_map(),
    Env = xar_impl_rec_env(Rec, al_vec([#{}, #{}, Kw])),
    Inner = al_put(al_put(al_put(St, "scope", case xar_impl_rec_mod(Rec) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        ""
end), "imports", xar_env_to_mod_ctx(Env)), "match-impl", true),
    Stbl = al_put(al_put(maps:get("renderer-stbl", St, nil), "__cpp_erasure", true), "__t11_int_name", "int64_t"),
    Vars = xar_t15_binding_set(xar_impl_cons(F)),
    Types = xar_map_list(xar_t15_impl_types(F), fun(Ty) -> xar_t15_resolve_type(Ty, Inner, 0) end),
    (Owner ++ "/" ++ string_join(
    xar_strip_blk_cmts_list(xar_cpp_render_type_list(Types, Kw, Env, Stbl, Vars, nil), nil),
    ","
)).

%% Compare unjoined constructor names to distinguish a label clash from shared generic heads.
% local
xar_cpp_t15_label_heads(Types) ->
    xar_map_list(
        Types,
        fun(Ty) -> string:lowercase(al_str(case (is_list(Ty) andalso Ty =/= []) of
            true -> al_car(Ty);
            false -> Ty
        end)) end
    ).

%% Reject different impl labels that collapse to the same shared witness name.
% -spec xar_cpp_check_t15_labels(any(), string(), any(), any()) -> any().
xar_cpp_check_t15_labels(F, Owner, St, Seen) ->
    Types = xar_t15_impl_types(F),
    Key = ("witness/" ++ Owner ++ "/" ++ xar_t15_witness_raw(Owner, Types)),
    Old = maps:get(Key, Seen, nil),
    case (al_truthy(Old) andalso
        (not (xar_cpp_t15_label_heads(Types) =:= xar_cpp_t15_label_heads(xar_t15_impl_types(Old))))) of
        true -> xar_t15_erasure_error(F, Old, Owner, St);
        false -> al_put(Seen, Key, F)
    end.

%% Translate an Alien gradual type into idiomatic C++20 type syntax (`int64_t`, `double`, `std::vector`, `std::optional`, `AlBox`, etc.).
xar_cpp_render_type_tp(Ty0, Kw, Env, Stbl, Tpset) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    Owner = xar_cpp_projection_owner(Ty, Env, Stbl),
    EffTp = xar_eff_tpset(Tpset, Stbl),
    BoxSet = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cpp_box_types", Stbl, nil)
    end,
    case al_truthy(xar_t12_sym_lit_p(Ty)) of
        true -> xar_t12_sym_union_alsym([xar_t12_sym_lit_name(Ty)]);
        false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
            true -> xar_t12_refine_decorate(
                xar_cpp_render_type_tp(xar_t12_refine_base(Ty), Kw, Env, Stbl, Tpset),
                xar_t12_refine_note(Ty),
                "cpp"
            );
            false -> case al_truthy(xar_t15_record_p(Ty)) of
                true -> xar_t15_render_record(Ty, "cpp", Kw, Env, Stbl, EffTp);
                false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
                    true -> xar_t18b_render_dyn_type(Ty, "cpp", Kw, Env, Stbl, EffTp);
                    false -> case al_truthy(Owner) of
                        true -> xar_cpp_render_projection(Ty, Owner, Kw, Env, Stbl, EffTp);
                        false -> case is_atom(Ty) of
                            true -> {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                            RawSym = case al_truthy(Isb) of
                                true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
                                false -> al_str(Ty)
                            end,
                            case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Nm, EffTp)) of
                                true -> Hit = maps:get(Nm, EffTp, nil),
                                case is_list(Hit) of
                                    true -> Hit;
                                    false -> xar_cpp_pascal_ident(Nm, Kw)
                                end;
                                false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                                    true -> "int64_t";
                                    false -> case (Nm =:= "int") of
                                        true -> xar_t11_int_name(Stbl, "cpp");
                                        false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                            true -> "AlVal";
                                            false -> case (Nm =:= "i32") of
                                                true -> "int32_t";
                                                false -> case (Nm =:= "u32") of
                                                    true -> "uint32_t";
                                                    false -> case (Nm =:= "u64") of
                                                        true -> "uint64_t";
                                                        false -> case (Nm =:= "u8") of
                                                            true -> "uint8_t";
                                                            false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                                                                true -> "double";
                                                                false -> case (Nm =:= "f32") of
                                                                    true -> "float";
                                                                    false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                                                        true -> "bool";
                                                                        false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                                                            true -> "std::string";
                                                                            false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                                                                true -> "AlSym";
                                                                                false -> case (Nm =:= "f64-vec") of
                                                                                    true -> "std::vector<double>";
                                                                                    false -> case (Nm =:= "i64-vec") of
                                                                                        true -> "std::vector<int64_t>";
                                                                                        false -> case (Nm =:= "f32-vec") of
                                                                                            true -> "std::vector<float>";
                                                                                            false -> case (Nm =:= "i32-vec") of
                                                                                                true -> "std::vector<int32_t>";
                                                                                                false -> case (Nm =:= "u8-vec") of
                                                                                                    true -> "std::vector<uint8_t>";
                                                                                                    false -> case (Nm =:= "pid") of
                                                                                                        true -> "AlPid<>";
                                                                                                        false -> case ((Nm =:= "any") orelse (Nm =:= "val") orelse (Nm =:= "t")) of
                                                                                                            true -> "AlVal";
                                                                                                            false -> case ((Nm =:= "list") orelse (Nm =:= "vec") orelse (Nm =:= "vector") orelse (Nm =:= "pvec")) of
                                                                                                                true -> "std::vector<AlVal>";
                                                                                                                false -> case (Nm =:= "map") of
                                                                                                                    true -> "AlMap";
                                                                                                                    false -> case (Nm =:= "pair") of
                                                                                                                        true -> "AlPair";
                                                                                                                        false -> case (Nm =:= "tuple") of
                                                                                                                            true -> "std::vector<AlVal>";
                                                                                                                            false -> case (Nm =:= "future") of
                                                                                                                                true -> "AlVal";
                                                                                                                                false -> Res = xar_cpp_lookup_pascal(RawSym, Env, Stbl, Kw),
                                                                                                                                case ((not (BoxSet =:= nil orelse BoxSet =:= [])) andalso maps:is_key(Nm, BoxSet)) of
                                                                                                                                    true -> ("AlBox<" ++ Res ++ ">");
                                                                                                                                    false -> Res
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
                            end;
                            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                                true -> {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                                Args = xar_strip_eff_type_args(al_cdr(Ty), Hn, Stbl, xar_env_to_mod_ctx(Env)),
                                StblNobox = case (BoxSet =:= nil orelse BoxSet =:= []) of
                                    true -> Stbl;
                                    false -> al_put(Stbl, "__cpp_box_types", nil)
                                end,
                                case (Hn =:= "?") of
                                    true -> Inner = case (is_list(Args) andalso Args =/= []) of
                                        true -> xar_cpp_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                        false -> "AlVal"
                                    end,
                                    ("std::optional<" ++ Inner ++ ">");
                                    false -> case (Hn =:= "tuple") of
                                        true -> Ts = xar_cpp_render_type_list(Args, Kw, Env, Stbl, Tpset, nil),
                                        case (Ts =:= nil orelse Ts =:= []) of
                                            true -> "std::vector<AlVal>";
                                            false -> ("std::tuple<" ++ string_join(Ts, ", ") ++ ">")
                                        end;
                                        false -> case (Hn =:= "future") of
                                            true -> "AlVal";
                                            false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
                                                true -> Elem = case (is_list(Args) andalso Args =/= []) of
                                                    true -> xar_cpp_render_type_tp(al_car(Args), Kw, Env, StblNobox, Tpset);
                                                    false -> "AlVal"
                                                end,
                                                Vlen = case (Hn =:= "list") of
                                                    true -> -1;
                                                    false -> xar_vec_tail_len(Args)
                                                end,
                                                Slen = xar_t12_len_ident(
                                                    case (Hn =:= "list") of
                                                        true -> "";
                                                        false -> xar_t12_vec_tail_len_sym(Args, Stbl, EffTp)
                                                    end,
                                                    Kw
                                                ),
                                                case (al_len(Slen) > 0) of
                                                    true -> ("std::vector<" ++ Elem ++ ">" ++ xar_t12_len_cmt_s(Slen));
                                                    false -> case (Vlen < 0) of
                                                        true -> ("std::vector<" ++ Elem ++ ">");
                                                        false -> ("std::vector<" ++ Elem ++ ">" ++ xar_len_cmt(Vlen))
                                                    end
                                                end;
                                                false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                                                    true -> Vlen_1 = xar_prim_vec_len(Args),
                                                    Slen_1 = xar_t12_len_ident(xar_t12_prim_vec_len_sym(Args, Stbl, EffTp), Kw),
                                                    case (al_len(Slen_1) > 0) of
                                                        true -> ("std::vector<" ++ xar_cpp_prim_vec_elem(Hn) ++ ">" ++ xar_t12_len_cmt_s(Slen_1));
                                                        false -> case (Vlen_1 < 0) of
                                                            true -> xar_cpp_render_type_tp(al_car(Ty), Kw, Env, Stbl, Tpset);
                                                            false -> ("std::vector<" ++ xar_cpp_prim_vec_elem(Hn) ++ ">" ++ xar_len_cmt(Vlen_1))
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "map") of
                                                        true -> Kt = case (is_list(Args) andalso Args =/= []) of
                                                            true -> xar_cpp_render_type_tp(al_car(Args), Kw, Env, StblNobox, Tpset);
                                                            false -> "AlVal"
                                                        end,
                                                        Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true -> xar_cpp_render_type_tp(al_car(al_cdr(Args)), Kw, Env, StblNobox, Tpset);
                                                            false -> "AlVal"
                                                        end,
                                                        ("std::unordered_map<" ++ Kt ++ ", " ++ Vt ++ ">");
                                                        false -> case (Hn =:= "pair") of
                                                            true -> At = case (is_list(Args) andalso Args =/= []) of
                                                                true -> xar_cpp_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                                false -> "AlVal"
                                                            end,
                                                            Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                true -> xar_cpp_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                                                false -> "AlVal"
                                                            end,
                                                            ("std::pair<" ++ At ++ ", " ++ Bt ++ ">");
                                                            false -> case (Hn =:= "values") of
                                                                true -> Ts_1 = xar_cpp_render_type_list(Args, Kw, Env, Stbl, Tpset, nil),
                                                                case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                                    true -> "AlVal";
                                                                    false -> case al_null(al_cdr(Ts_1)) of
                                                                        true -> al_car(Ts_1);
                                                                        false -> ("std::tuple<" ++ string_join(Ts_1, ", ") ++ ">")
                                                                    end
                                                                end;
                                                                false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                                                    true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                                                        true -> xar_cpp_render_type_list(al_car(Args), Kw, Env, StblNobox, Tpset, nil);
                                                                        false -> nil
                                                                    end,
                                                                    Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                        true -> xar_cpp_render_ret_type_tp(al_car(al_cdr(Args)), Kw, Env, StblNobox, Tpset);
                                                                        false -> "AlVal"
                                                                    end,
                                                                    ("std::function<" ++ Rt ++ "(" ++ string_join(Ps, ", ") ++ ")>");
                                                                    false -> case (Hn =:= "struct") of
                                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                                            true -> xar_cpp_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                                            false -> "AlVal"
                                                                        end;
                                                                        false -> case (Hn =:= "or") of
                                                                            true -> Sn = xar_t12_sym_union_names(xar_flatten_or_args(Args)),
                                                                            case (not (Sn =:= nil orelse Sn =:= [])) of
                                                                                true -> xar_t12_sym_union_alsym(Sn);
                                                                                false ->
                                                                                    Ts_2 = xar_dedup_strs(
                                                                                        xar_strip_blk_cmts_list(
                                                                                            xar_cpp_render_type_list(xar_flatten_or_args(Args), Kw, Env, Stbl, Tpset, nil),
                                                                                            nil
                                                                                        )
                                                                                    ),
                                                                                    case (Ts_2 =:= nil orelse Ts_2 =:= []) of
                                                                                        true -> "AlVal";
                                                                                        false -> case al_null(al_cdr(Ts_2)) of
                                                                                            true -> al_car(Ts_2);
                                                                                            false -> ("AlVal /* " ++ string_join(Ts_2, " | ") ++ " */")
                                                                                        end
                                                                                    end
                                                                            end;
                                                                            false -> case (Hn =:= "pid") of
                                                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                                                    true -> ("AlPid<" ++ xar_cpp_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset) ++ ">");
                                                                                    false -> "AlPid<>"
                                                                                end;
                                                                                false -> Cname = xar_cpp_lookup_pascal(al_str(al_car(Ty)), Env, Stbl, Kw),
                                                                                Ts_3 = xar_cpp_render_type_list(Args, Kw, Env, StblNobox, EffTp, nil),
                                                                                Res_1 = case (Ts_3 =:= nil orelse Ts_3 =:= []) of
                                                                                    true -> Cname;
                                                                                    false -> (Cname ++ "<" ++ string_join(Ts_3, ", ") ++ ">")
                                                                                end,
                                                                                case ((not (BoxSet =:= nil orelse BoxSet =:= [])) andalso maps:is_key(Hn, BoxSet)) of
                                                                                    true -> ("AlBox<" ++ Res_1 ++ ">");
                                                                                    false -> Res_1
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
                                end;
                                false -> "AlVal"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Format a C++20 function return type, mapping `(values ...)` annotations to `std::tuple<...>`.
xar_cpp_render_ret_type_tp(Ty, Kw, Env, Stbl, Tpset) ->
    xar_cpp_render_type_tp(Ty, Kw, Env, Stbl, Tpset).

%% Build a concrete `std::tuple<AlVal, ...>` return type of arity `n` so inferred multi-return functions never emit deduced `auto` prototypes.
xar_cpp_tuple_alval_loop(N, Acc) ->
    case (N =< 0) of
        true -> ("std::tuple<" ++ string_join(Acc, ", ") ++ ">");
        false -> xar_cpp_tuple_alval_loop(al_wrap((N - 1)), al_cons("AlVal", Acc))
    end.

%% C++ name of a trait concept resolved in `env`, qualifying cross-namespace traits as `m::Ord`.
% -spec xar_cpp_trait_name_in(string(), any(), any(), any()) -> string().
xar_cpp_trait_name_in(Traw, Env, Stbl, Kw) ->
    Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    Tbase = xar_trait_key_base(Tkey, Stbl),
    Pbase = xar_pascal_ident(al_map_get_or(Stbl, ("__trait_pascal_" ++ Tkey), Tbase), Kw),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    case ((not (Tmod =:= nil orelse Tmod =:= [])) andalso (not (Cm =:= Tmod))) of
        true -> (xar_cpp_fmt_mod_path(Tmod, Kw) ++ "::" ++ Pbase);
        false -> Pbase
    end.

%% C++ name of a trait concept without module scope.
% -spec xar_cpp_trait_name(string(), any(), any()) -> string().
xar_cpp_trait_name(Traw, Stbl, Kw) ->
    xar_cpp_trait_name_in(Traw, nil, Stbl, Kw).

%% Per-method parameter name of a concept requirement (`m2_y`), so two methods declaring the same
%% parameter name with different types never collapse into one unsatisfiable requirement.
% -spec xar_cpp_concept_pname(string(), string(), any()) -> string().
xar_cpp_concept_pname(Mraw, Pname, Kw) ->
    xar_cpp_sanitize_ident((string:lowercase(Mraw) ++ "-" ++ Pname), Kw).

%% Collect the `Type name` parameters one trait method contributes to a concept's `requires` clause.
% -spec xar_cpp_concept_params_one(any(), string(), any(), any(), any(), any(), any()) -> any().
xar_cpp_concept_params_one(Params, Mraw, Env, Stbl, Kw, Tpset, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> Acc;
        false ->
            {values, Psym, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            xar_cpp_concept_params_one(
                al_cdr(Params),
                Mraw,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons((case al_truthy(HasTy) of
                    true -> xar_cpp_render_type_tp(Ty, Kw, Env, Stbl, Tpset);
                    false -> "AlVal"
                end ++ " " ++ xar_cpp_concept_pname(Mraw, al_str(Psym), Kw)), Acc)
            )
    end.

%% Walk every trait method, gathering the `requires` parameter list of the generated concept.
xar_cpp_concept_params(Ms, Env, Stbl, Kw, Tpset, Seen, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Mraw, Params, _Hr, _Rt} = xar_trait_method_parts(al_car(Ms)),
            xar_cpp_concept_params(
                al_cdr(Ms),
                Env,
                Stbl,
                Kw,
                Tpset,
                Seen,
                xar_cpp_concept_params_one(Params, Mraw, Env, Stbl, Kw, Tpset, Acc)
            )
    end.

%% Alien name a C++ impl method is rendered under: its own name, which the overload set keys on, or
%% a trait-qualified name when an ordinary function in that module already owns that name.
% -spec xar_cpp_method_raw(string(), string(), any()) -> string().
xar_cpp_method_raw(Tkey, Mraw, Stbl) ->
    Mlow = string:lowercase(Mraw),
    case al_truthy(xar_trait_owns_method_p(Tkey, Mlow, Stbl)) of
        true -> Mraw;
        false -> (xar_slash_to_dash(Tkey) ++ "-" ++ Mlow)
    end.

%% Render one C++20 impl member's comment-stripped parameter-type list so overloads whose C++ types
%% collapse (zero-arg methods, different-length `std::vector<T>` impls, or `int` beside `i64`, both
%% `int64_t`) can be detected.
% -spec xar_cpp_member_ptys_loop(any(), any(), any(), any(), xar_strlist()) -> string().
xar_cpp_member_ptys_loop(Params, Kw, Env, Stbl, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ",");
        false ->
            {values, _Ps, HasTy, Ty} = xar_split_typed_item(al_car(Params)),
            Ts0 = case al_truthy(HasTy) of
                true -> xar_strip_blk_cmts(xar_cpp_render_type(Ty, Kw, Env, Stbl));
                false -> "auto"
            end,
            Ts = case (Ts0 =:= xar_t11_int_name(Stbl, "cpp")) of
                true -> "int64_t";
                false -> Ts0
            end,
            xar_cpp_member_ptys_loop(al_cdr(Params), Kw, Env, Stbl, al_cons(Ts, Acc))
    end.

%% Canonical C++ overload signature key of an impl member (`name(T1,T2)` with `/* len=N */` stripped).
% -spec xar_cpp_member_sig_key(any(), string(), any(), any()) -> string().
xar_cpp_member_sig_key(D, Tkey, Env, Stbl) ->
    Base = xar_cpp_method_raw(Tkey, xar_impl_member_name(D), Stbl),
    Kw = xar_env_kw(Env),
    {values, Params, _Hr, _Rt} = xar_def_sig_parts(D),
    (string:lowercase(Base) ++ "(" ++ xar_cpp_member_ptys_loop(Params, Kw, Env, Stbl, nil) ++ ")").

%% Check whether any member of one impl shares the given C++ overload signature key.
% -spec xar_cpp_impl_has_sig_p(any(), string(), string(), any(), any()) -> boolean().
xar_cpp_impl_has_sig_p(Ds, Sig, Tkey, Env, Stbl) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (xar_cpp_member_sig_key(al_car(Ds), Tkey, Env, Stbl) =:= Sig) of
            true -> true;
            false -> xar_cpp_impl_has_sig_p(al_cdr(Ds), Sig, Tkey, Env, Stbl)
        end
    end.

%% Effective C++ namespace module for an impl written in `imod` for trait `tkey`: top-level caller
%% impls reopen the trait's module namespace so they share overload resolution with its own impls.
% -spec xar_cpp_eff_impl_mod(any(), string(), any()) -> any().
xar_cpp_eff_impl_mod(Imod, Tkey, Stbl) ->
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    case ((Imod =:= nil orelse Imod =:= []) andalso (not (Tmod =:= nil orelse Tmod =:= []))) of
        true -> Tmod;
        false -> Imod
    end.

%% True when an earlier impl record of trait `tkey` in the same effective C++ namespace (before
%% `(target, target-mod)`) already defines an overload with the same C++ parameter signature `sig`.
% -spec xar_cpp_earlier_has_sig_p(any(), any(), any(), string(), string(), any(), any()) -> boolean().
xar_cpp_earlier_has_sig_p(Recs, Target, TargetMod, Sig, Tkey, Env, Stbl) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false ->
            Rec = al_car(Recs),
            Rf = xar_impl_rec_form(Rec),
            Rm = xar_impl_rec_mod(Rec),
            Renv = xar_impl_rec_env(Rec, Env),
            SameNs = (xar_cpp_eff_impl_mod(Rm, Tkey, Stbl) =:= xar_cpp_eff_impl_mod(TargetMod, Tkey, Stbl)),
            case ((Rf =:= Target) andalso (Rm =:= TargetMod)) of
                true -> nil;
                false -> case (al_truthy(SameNs) andalso
                    al_truthy(xar_cpp_impl_has_sig_p(xar_impl_members(Rf), Sig, Tkey, Renv, Stbl))) of
                    true -> true;
                    false -> xar_cpp_earlier_has_sig_p(al_cdr(Recs), Target, TargetMod, Sig, Tkey, Env, Stbl)
                end
            end
    end.

%% Test whether a C++20 parameter-type list contains at least one plain `bool` parameter.
% -spec xar_cpp_has_bool_pty_p(any()) -> boolean().
xar_cpp_has_bool_pty_p(Ptypes) ->
    case (not (is_list(Ptypes) andalso Ptypes =/= [])) of
        true -> nil;
        false -> case (xar_strip_blk_cmts(al_car(Ptypes)) =:= "bool") of
            true -> true;
            false -> xar_cpp_has_bool_pty_p(al_cdr(Ptypes))
        end
    end.

%% True when a `bool` impl member should render its body under a per-impl helper and expose a
%% C++20 `std::same_as<bool> || std::same_as<std::nullptr_t>` forwarding template on the trait
%% method name, so string literals (`const char*`) bind to `std::string` instead of `bool` and
%% `nullptr` (`nil`) binds to `bool` instead of `std::string(nullptr)`.
% -spec xar_cpp_bool_wrap_p(any(), any(), string(), any(), any()) -> boolean().
xar_cpp_bool_wrap_p(F, D, Tkey, Env, Stbl) ->
    {values, _Traw, Ty} = xar_impl_hdr(F),
    case (not (xar_ty_head_label(Ty) =:= "bool")) of
        true -> nil;
        false ->
            Cm = xar_env_curmod(Env),
            Sig = xar_cpp_member_sig_key(D, Tkey, Env, Stbl),
            Collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(Tkey, Stbl), F, Cm, Sig, Tkey, Env, Stbl),
            case al_truthy(Collides) of
                true -> nil;
                false ->
                    Params = al_car(al_cdr(al_cdr(D))),
                    case (not ((Params =:= nil orelse Params =:= []) orelse (is_list(Params) andalso Params =/= []))) of
                        true -> nil;
                        false ->
                            {values, _Pns, Ptypes, HasRest, _Pr, _Up, _E1} = xar_cpp_bind_params(Params, nil, Env, Stbl),
                            case (not al_truthy(HasRest)) of true -> xar_cpp_has_bool_pty_p(Ptypes); false -> nil end
                    end
            end
    end.

%% Assemble template parameters, `requires` clauses, wrapper parameters, and forwarding arguments
%% for a C++20 constrained `bool` trait overload.
% -spec xar_cpp_bool_wrap_parts(any(), any(), integer(), any(), any(), any(), any()) -> any().
xar_cpp_bool_wrap_parts(Pnames, Ptypes, Idx, AccTp, AccReq, AccP, AccArg) ->
    case ((not (is_list(Pnames) andalso Pnames =/= [])) orelse
        (not (is_list(Ptypes) andalso Ptypes =/= []))) of
        true -> {values, lists:reverse(AccTp), lists:reverse(AccReq), lists:reverse(AccP), lists:reverse(AccArg)};
        false ->
            Pn = al_car(Pnames),
            Pt = al_car(Ptypes),
            IsBool = (xar_strip_blk_cmts(Pt) =:= "bool"),
            case al_truthy(IsBool) of
                true ->
                    Tv = ("XarB" ++ al_str(Idx)),
                    xar_cpp_bool_wrap_parts(
                        al_cdr(Pnames),
                        al_cdr(Ptypes),
                        al_wrap((Idx + 1)),
                        al_cons(("typename " ++ Tv), AccTp),
                        al_cons(("(std::same_as<std::decay_t<" ++ Tv ++ ">, bool> || std::same_as<std::decay_t<" ++ Tv ++ ">, std::nullptr_t>)"), AccReq),
                        al_cons((Tv ++ " " ++ Pn), AccP),
                        al_cons(("static_cast<bool>(" ++ Pn ++ ")"), AccArg)
                    );
                false ->
                    xar_cpp_bool_wrap_parts(
                        al_cdr(Pnames),
                        al_cdr(Ptypes),
                        al_wrap((Idx + 1)),
                        AccTp,
                        AccReq,
                        al_cons((Pt ++ " " ++ Pn), AccP),
                        al_cons(("std::move(" ++ Pn ++ ")"), AccArg)
                    )
            end
    end.

%% Emit the constrained inline forwarding template overload of one `bool` impl member so `const char*`
%% never beats `std::string` via pointer-to-bool conversion and `nullptr` dispatches to `bool`.
% -spec xar_cpp_bool_wrap_decl(any(), any(), string(), any(), any()) -> string().
xar_cpp_bool_wrap_decl(F, D, Tkey, Env, Stbl) ->
    {values, _Traw, Ty} = xar_impl_hdr(F),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    Mraw = xar_impl_member_name(D),
    OvName = xar_cpp_fn_name_for(xar_cpp_method_raw(Tkey, Mraw, Stbl), Cm, Kw),
    HelperName = xar_cpp_fn_name_for((xar_impl_base_raw_in(Tkey, Cm, Ty) ++ "-" ++ string:lowercase(Mraw)), Cm, Kw),
    Params = al_car(al_cdr(al_cdr(D))),
    Rest = al_cdr(al_cdr(al_cdr(D))),
    ModCtx = xar_env_to_mod_ctx(Env),
    {values, HasRet, RawRet, _Hc, _Cs, _Rq, _En, _Dc, Body} = xar_split_defun_parts_ev(Rest, nil),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, nil, ModCtx);
        false -> {values, nil, nil, nil}
    end,
    {values, Pnames, Ptypes, _HasRest, _Pr, _Up, Env1} = xar_cpp_bind_params(Params, nil, Env, Stbl),
    InferredMv = case al_truthy(HasRet) of
        true -> 0;
        false -> xar_cpp_body_values_arity(Body)
    end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env1, Stbl, nil);
        false -> case (InferredMv >= 2) of
            true -> xar_cpp_tuple_alval_loop(InferredMv, nil);
            false -> "AlVal"
        end
    end,
    {values, Tps, Reqs, Wps, Wargs} = xar_cpp_bool_wrap_parts(Pnames, Ptypes, 0, nil, nil, nil, nil),
    ("template <" ++ string_join(Tps, ", ") ++ ">\n" ++ "requires (" ++ string_join(Reqs, " && ") ++ ")\n" ++ "[[nodiscard]] inline " ++ RetAnn ++ " " ++ OvName ++ "(" ++ string_join(Wps, ", ") ++ ") {\n" ++ "  return " ++ HelperName ++ "(" ++ string_join(Wargs, ", ") ++ ");\n" ++ "}\n").

%% Rename one C++20 impl member when its trait does not own the bare method name, when an earlier
%% impl in the same namespace claims the same overload signature, when a cross-namespace impl lives
%% in another module's namespace, or when a `bool` impl member is fronted by a forwarding template;
%% a parameterized impl's own type variables ride along on every shape.
% -spec xar_cpp_impl_member_for(any(), any(), string(), any(), any()) -> any().
xar_cpp_impl_member_for(F, D, Tkey, Env, Stbl) ->
    Cm = xar_env_curmod(Env),
    Tmod = xar_trait_key_mod(Tkey, Stbl),
    CrossNs = ((not (Cm =:= nil orelse Cm =:= [])) andalso
        (not (Tmod =:= nil orelse Tmod =:= [])) andalso
        (not (Cm =:= Tmod))),
    Mraw = xar_impl_member_name(D),
    Cs = xar_map_list(xar_impl_cons(F), fun(C) -> al_car(C) end),
    Sig = xar_cpp_member_sig_key(D, Tkey, Env, Stbl),
    Collides = xar_cpp_earlier_has_sig_p(xar_trait_impl_recs(Tkey, Stbl), F, Cm, Sig, Tkey, Env, Stbl),
    case (al_truthy(CrossNs) orelse
        al_truthy(Collides) orelse
        al_truthy(xar_cpp_bool_wrap_p(F, D, Tkey, Env, Stbl))) of
        true -> {values, _Traw, Ty} = xar_impl_hdr(F),
        xar_impl_member_rename(xar_impl_base_raw_in(Tkey, Cm, Ty), D, Cs);
        false -> case al_truthy(xar_trait_owns_method_p(Tkey, string:lowercase(Mraw), Stbl)) of
            true -> xar_impl_member_generic(D, Cs);
            false -> xar_impl_member_generic(
                [al_car(D) | al_cons(al_sym(xar_cpp_method_raw(Tkey, Mraw, Stbl)), al_cdr(al_cdr(D)))],
                Cs
            )
        end
    end.

%% Rename every member of an impl that needs a trait-qualified or collision-disambiguated C++ name.
% -spec xar_cpp_impl_members_named(any(), string(), any(), any()) -> any().
xar_cpp_impl_members_named(F, Tkey, Env, Stbl) ->
    xar_map_list(xar_impl_members(F), fun(D) -> xar_cpp_impl_member_for(F, D, Tkey, Env, Stbl) end).

%% Emit one `{ m(x, y) } -> std::convertible_to<R>;` requirement per trait method.
% -spec xar_cpp_concept_reqs(any(), string(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_cpp_concept_reqs(Ms, Tkey, Env, Stbl, Kw, Tpset, Acc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            {values, Mraw, Params, HasRet, Ret} = xar_trait_method_parts(al_car(Ms)),
            Call = (xar_cpp_fn_name_for(xar_cpp_method_raw(Tkey, Mraw, Stbl), xar_env_curmod(Env), Kw) ++ "(" ++ xar_cpp_concept_args(Params, Mraw, Kw, nil) ++ ")"),
            xar_cpp_concept_reqs(
                al_cdr(Ms),
                Tkey,
                Env,
                Stbl,
                Kw,
                Tpset,
                al_cons(case al_truthy(HasRet) of
                    true -> ("  { " ++ Call ++ " } -> std::convertible_to<" ++ xar_cpp_render_ret_type_tp(Ret, Kw, Env, Stbl, Tpset) ++ ">;\n");
                    false -> ("  { " ++ Call ++ " };\n")
                end, Acc)
            )
    end.

%% Argument names of one trait method, as the concept's requirement spells them.
% -spec xar_cpp_concept_args(any(), string(), any(), xar_strlist()) -> string().
xar_cpp_concept_args(Params, Mraw, Kw, Acc) ->
    case (not (is_list(Params) andalso Params =/= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            {values, Psym, _Ht, _Ty} = xar_split_typed_item(al_car(Params)),
            xar_cpp_concept_args(
                al_cdr(Params),
                Mraw,
                Kw,
                al_cons(xar_cpp_concept_pname(Mraw, al_str(Psym), Kw), Acc)
            )
    end.

%% Emit prototypes (and constrained `bool` forwarding templates) for every member of one impl.
% -spec xar_cpp_impl_protos_for(any(), any(), string(), any(), any(), xar_strlist()) -> string().
xar_cpp_impl_protos_for(F, Ds, Tkey, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Named = xar_cpp_impl_member_for(F, D, Tkey, Env, Stbl),
            Proto = xar_cpp_render_defun_proto(Named, "pub", Env, Stbl),
            Wrap = case al_truthy(xar_cpp_bool_wrap_p(F, D, Tkey, Env, Stbl)) of
                true -> xar_cpp_bool_wrap_decl(F, D, Tkey, Env, Stbl);
                false -> ""
            end,
            xar_cpp_impl_protos_for(F, al_cdr(Ds), Tkey, Env, Stbl, al_cons((Proto ++ Wrap), Acc))
    end.

%% Emit constrained `bool` forwarding templates for an orphan impl whose trait was not declared here.
% -spec xar_cpp_impl_bool_wraps(any(), any(), string(), any(), any(), xar_strlist()) -> string().
xar_cpp_impl_bool_wraps(F, Ds, Tkey, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            D = al_car(Ds),
            Wrap = case al_truthy(xar_cpp_bool_wrap_p(F, D, Tkey, Env, Stbl)) of
                true -> (xar_cpp_bool_wrap_decl(F, D, Tkey, Env, Stbl) ++ "\n");
                false -> ""
            end,
            xar_cpp_impl_bool_wraps(
                F,
                al_cdr(Ds),
                Tkey,
                Env,
                Stbl,
                case (al_len(Wrap) =:= 0) of
                    true -> Acc;
                    false -> al_cons(Wrap, Acc)
                end
            )
    end.

%% Hoist prototypes of every impl record of a trait that lives in `want-mod` (including top-level
%% caller-side impls that reopen `namespace want-mod`) above its concept so constrained generics
%% inside the module see caller-side overloads during phase-1 lookup.
% -spec xar_cpp_trait_impl_protos(any(), string(), any(), any(), any(), xar_strlist()) -> string().
xar_cpp_trait_impl_protos(Recs, Tkey, WantMod, Env, Stbl, Acc) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Rec = al_car(Recs),
            Rf = xar_impl_rec_form(Rec),
            Rm = xar_impl_rec_mod(Rec),
            Renv = xar_impl_rec_env(Rec, Env),
            xar_cpp_trait_impl_protos(
                al_cdr(Recs),
                Tkey,
                WantMod,
                Env,
                Stbl,
                case ((Rm =:= WantMod) orelse
                    ((Rm =:= nil orelse Rm =:= []) andalso (not (WantMod =:= nil orelse WantMod =:= [])))) of
                    true -> al_cons(xar_cpp_impl_protos_for(Rf, xar_impl_members(Rf), Tkey, Renv, Stbl, nil), Acc);
                    false -> Acc
                end
            )
    end.

%% Prototypes of one impl's members.
% -spec xar_cpp_impl_protos(any(), any(), any(), xar_strlist()) -> string().
xar_cpp_impl_protos(Ds, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_cpp_impl_protos(
                al_cdr(Ds),
                Env,
                Stbl,
                al_cons(xar_cpp_render_defun_proto(al_car(Ds), "pub", Env, Stbl), Acc)
            )
    end.

%% Render a Wave-T9C trait as a C++20 concept conjoined with its `:super` concepts: the impls provide
%% plain overloads, so the concept states exactly the call expressions a conforming type must support.
xar_cpp_render_trait_env(F, Env, Stbl) ->
    case al_truthy(xar_t15_trait_p(F)) of
        true -> (xar_t18b_trait_eff_comment(F, "// ") ++ xar_t15_cpp_render_trait(F, Env, Stbl) ++ xar_t18b_cpp_dyn_companion(F, Env, Stbl));
        false ->
            {values, Traw, Tyvar} = xar_trait_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Cname = xar_cpp_trait_name_in(Traw, Env, Stbl, Kw),
            Tvlow = case (Tyvar =:= "") of
                true -> "a";
                false -> Tyvar
            end,
            Tv = xar_pascal_ident(Tvlow, Kw),
            Tpset = al_put(#{}, Tvlow, Tv),
            StblTp = xar_stbl_with_tpset(Stbl, Tpset),
            Ms = xar_trait_methods(F),
            Protos = xar_cpp_trait_impl_protos(xar_trait_impl_recs(Tkey, Stbl), Tkey, Cm, Env, Stbl, nil),
            Ps = xar_cpp_concept_params(Ms, Env, StblTp, Kw, Tpset, #{}, nil),
            Reqs = xar_cpp_concept_reqs(Ms, Tkey, Env, StblTp, Kw, Tpset, nil),
            Sups = xar_map_list(
                xar_trait_super_raws(F),
                fun(R) -> (xar_cpp_trait_name_in(R, Env, Stbl, Kw) ++ "<" ++ Tv ++ ">") end
            ),
            SupPfx = case (Sups =:= nil orelse Sups =:= []) of
                true -> "";
                false ->
                    (string_join(Sups, " && ") ++ case (al_len(Reqs) =:= 0) of
    true -> "";
    false -> " && "
end)
            end,
            (case (al_len(Protos) =:= 0) of
    true -> "";
    false -> (Protos ++ "\n")
end ++ "// " ++ xar_cpp_sanitize_comment(xar_trait_note(Cname), nil) ++ "\n" ++ xar_t18b_trait_eff_comment(F, "// ") ++ case (Sups =:= nil orelse Sups =:= []) of
    true -> "";
    false -> ("// Supertraits: every " ++ Cname ++ " type also satisfies " ++ string_join(Sups, ", ") ++ ".\n")
end ++ "template <typename " ++ Tv ++ ">\n" ++ case ((al_len(Reqs) =:= 0) andalso (Sups =:= nil orelse Sups =:= [])) of
    true -> ("concept " ++ Cname ++ " = true;\n\n");
    false -> case (al_len(Reqs) =:= 0) of
        true -> ("concept " ++ Cname ++ " = " ++ SupPfx ++ ";\n\n");
        false -> ("concept " ++ Cname ++ " = " ++ SupPfx ++ "requires" ++ case (al_len(Ps) =:= 0) of
    true -> "";
    false -> ("(" ++ Ps ++ ")")
end ++ " {\n" ++ Reqs ++ "};\n\n")
    end
end ++ case al_null(xar_trait_defaults(F)) of
    true -> "";
    false -> ("// Default methods " ++ string_join(xar_trait_default_lows(F), ", ") ++ ": an impl omitting one forwards to its shared constrained template.\n\n")
end ++ xar_t18b_cpp_dyn_companion(F, Env, Stbl))
    end.

%% Spell a parameterized impl's constraints as `Eq<A> && Show<B>` for its requires note.
% -spec xar_cpp_cons_note(any(), any(), any()) -> string().
xar_cpp_cons_note(Cs, Stbl, Kw) ->
    string_join(
        xar_filter(
            xar_map_list(
                Cs,
                fun(C) -> Tv = xar_pascal_ident(string:lowercase(al_str(al_car(C))), Kw),
                    string_join(
                        xar_map_list(al_cdr(C), fun(B) -> (xar_cpp_trait_name(al_str(B), Stbl, Kw) ++ "<" ++ Tv ++ ">") end),
                        " && "
                    ) end
            ),
            fun(X) -> (al_len(X) > 0) end
        ),
        " && "
    ).

%% Render a Wave-T9C impl in C++20: each member becomes a plain overload of the trait method; a
%% top-level impl for an inline module's trait reopens that namespace so `m::cmp` finds the overload.
xar_cpp_render_impl_env(F, Env, Stbl) ->
    case al_truthy(xar_t15_impl_p(F, Env, Stbl)) of
        true -> xar_t15_cpp_render_impl(F, Env, Stbl);
        false ->
            {values, Traw, Ty} = xar_impl_hdr(F),
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            Tkey = xar_resolve_trait_key_env(Traw, Env, Stbl),
            Tmod = xar_trait_key_mod(Tkey, Stbl),
            Cname = xar_cpp_trait_name_in(Traw, Env, Stbl, Kw),
            Wraps = case al_null(xar_trait_form_of(Tkey, Stbl)) of
                true -> xar_cpp_impl_bool_wraps(F, xar_impl_members(F), Tkey, Env, Stbl, nil);
                false -> ""
            end,
            Defs = xar_cpp_render_impl_defs(xar_cpp_impl_members_named(F, Tkey, Env, Stbl), Env, Stbl, nil),
            Body = ("// " ++ xar_cpp_sanitize_comment(("Alien impl (" ++ Cname ++ " " ++ xar_ty_expr_label(Ty) ++ ")"), nil) ++ "\n" ++ case al_truthy(xar_impl_param_p(F)) of
    true -> ("// requires: " ++ xar_cpp_sanitize_comment(xar_cpp_cons_note(xar_impl_cons(F), Stbl, Kw), nil) ++ " (checked by Alien; these overloads are declared unconstrained above the concept so it can see them)\n");
    false -> ""
end ++ Defs ++ Wraps),
            case ((Cm =:= nil orelse Cm =:= []) andalso (not (Tmod =:= nil orelse Tmod =:= []))) of
                true ->
                    Ns = xar_cpp_fmt_mod_path(Tmod, Kw),
                    ("namespace " ++ Ns ++ " {\n\n" ++ Body ++ "}  // namespace " ++ Ns ++ "\n\n");
                false -> Body
            end
    end.

%% Render the member definitions of a C++20 impl as overloads of the trait method name.
% -spec xar_cpp_render_impl_defs(any(), any(), any(), xar_strlist()) -> string().
xar_cpp_render_impl_defs(Ds, Env, Stbl, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xar_cpp_render_impl_defs(
                al_cdr(Ds),
                Env,
                Stbl,
                al_cons(xar_cpp_render_defun_env(al_car(Ds), "pub", Env, Stbl), Acc)
            )
    end.

%% Format C++20 template header `template <typename A, typename B>\n` (or with `= AlVal` defaults on class/alias templates).
xar_cpp_fmt_tparams_decl_opts(Tvars, WithDefaults, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> ("template <" ++ string_join(lists:reverse(Acc), ", ") ++ ">\n")
            end;
        false ->
            Entry = case al_truthy(WithDefaults) of
                true -> ("typename " ++ al_car(Tvars) ++ " = AlVal");
                false -> ("typename " ++ al_car(Tvars))
            end,
            xar_cpp_fmt_tparams_decl_opts(al_cdr(Tvars), WithDefaults, al_cons(Entry, Acc))
    end.

%% Format C++20 template header `template <typename A, typename B>\n` without default template arguments.
xar_cpp_fmt_tparams_decl(Tvars, Acc) ->
    xar_cpp_fmt_tparams_decl_opts(Tvars, nil, Acc).

%% Format one constrained C++20 template parameter: the terse `Ord A` form for a single constraint,
%% plain `typename A` when several constraints move to the trailing `requires` clause.
% -spec xar_cpp_tparam_entry(any(), any(), any(), any(), any(), any(), any()) -> string().
xar_cpp_tparam_entry(Tv, Cs, Env, Stbl, Kw, WithDefaults, Multi) ->
    Head = case (al_truthy(Multi) orelse (Cs =:= nil orelse Cs =:= [])) of
        true -> ("typename " ++ Tv);
        false -> (xar_cpp_trait_name_in(al_car(Cs), Env, Stbl, Kw) ++ " " ++ Tv)
    end,
    case al_truthy(WithDefaults) of
        true -> (Head ++ " = AlVal");
        false -> Head
    end.

%% Build the trailing `requires (Ord<A> && Eq<A>)` clause for parameters carrying several constraints.
% -spec xar_cpp_requires_terms(any(), any(), any(), any(), any(), xar_strlist()) -> xar_strlist().
xar_cpp_requires_terms(Tvars, Bounds, Env, Stbl, Kw, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Cs = case (Bounds =:= nil orelse Bounds =:= []) of
                true -> nil;
                false -> al_car(Bounds)
            end,
            xar_cpp_requires_terms(
                al_cdr(Tvars),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Env,
                Stbl,
                Kw,
                xar_rev_append(
                    xar_map_list(
                        Cs,
                        fun(C) -> (xar_cpp_trait_name_in(C, Env, Stbl, Kw) ++ "<" ++ al_car(Tvars) ++ ">") end
                    ),
                    Acc
                )
            )
    end.

%% True when some bound names a trait declared outside the namespace this declaration is emitted in.
%% A concept is checked by unqualified lookup at its own definition context, which cannot see a
%% namespace's impl overloads (and a fundamental type such as `int64_t` brings no ADL), so such a
%% bound is kept as a comment instead of a constraint that can never be satisfied.
% -spec xar_cpp_bound_out_of_ns_p(any(), any(), any()) -> boolean().
xar_cpp_bound_out_of_ns_p(Bounds, Env, Stbl) ->
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_env_curmod(Env)
    end,
    case (not (Cm =:= nil orelse Cm =:= [])) of
        true ->
            xar_cpp_bounds_outside_p(Bounds, Cm, Env, Stbl);
        false -> nil
    end.

%% True when any parameter's constraint list names a trait homed outside `cm`.
% local
% -spec xar_cpp_bounds_outside_p(any(), string(), any(), any()) -> boolean().
xar_cpp_bounds_outside_p(Bounds, Cm, Env, Stbl) ->
    case (Bounds =:= nil orelse Bounds =:= []) of
        true -> nil;
        false -> case al_truthy(xar_cpp_cs_outside_p(al_car(Bounds), Cm, Env, Stbl)) of
            true -> true;
            false -> xar_cpp_bounds_outside_p(al_cdr(Bounds), Cm, Env, Stbl)
        end
    end.

%% True when any trait of one constraint list is homed outside `cm`.
% local
% -spec xar_cpp_cs_outside_p(any(), string(), any(), any()) -> boolean().
xar_cpp_cs_outside_p(Cs, Cm, Env, Stbl) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> case (not (xar_trait_key_mod(xar_resolve_trait_key_env(al_car(Cs), Env, Stbl), Stbl) =:= Cm)) of
            true -> true;
            false -> xar_cpp_cs_outside_p(al_cdr(Cs), Cm, Env, Stbl)
        end
    end.

%% Format the C++20 template header of a Wave-T9C constrained declaration, keeping declaration and
%% definition textually identical so the two agree on their constraints.
% -spec xar_cpp_tparams_decl_b(any(), any(), any(), any(), any(), any(), xar_strlist()) -> string().
xar_cpp_tparams_decl_b(Tvars, Bounds, Env, Stbl, Kw, WithDefaults, Acc) ->
    Multi = xar_multi_bound_p(Bounds),
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> case al_truthy(xar_cpp_bound_out_of_ns_p(Bounds, Env, Stbl)) of
            true -> ("// requires: " ++ string_join(xar_cpp_requires_terms(Tvars, Bounds, Env, Stbl, Kw, nil), " && ") ++ " (checked by Alien; a concept declared outside this namespace cannot see its impl overloads)\n" ++ xar_cpp_fmt_tparams_decl_opts(Tvars, WithDefaults, nil));
            false -> ("template <" ++ string_join(xar_cpp_tparam_entries(Tvars, Bounds, Env, Stbl, Kw, WithDefaults, Multi, nil), ", ") ++ ">\n" ++ case al_truthy(Multi) of
    true -> ("requires (" ++ string_join(xar_cpp_requires_terms(Tvars, Bounds, Env, Stbl, Kw, nil), " && ") ++ ")\n");
    false -> ""
end)
        end
    end.

%% Format every constrained template parameter of a declaration in order.
% -spec xar_cpp_tparam_entries(any(), any(), any(), any(), any(), any(), any(), xar_strlist()) -> xar_strlist().
xar_cpp_tparam_entries(Tvars, Bounds, Env, Stbl, Kw, WithDefaults, Multi, Acc) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_cpp_tparam_entries(
                al_cdr(Tvars),
                case (Bounds =:= nil orelse Bounds =:= []) of
                    true -> nil;
                    false -> al_cdr(Bounds)
                end,
                Env,
                Stbl,
                Kw,
                WithDefaults,
                Multi,
                al_cons(xar_cpp_tparam_entry(
                    al_car(Tvars),
                    case (Bounds =:= nil orelse Bounds =:= []) of
                        true -> nil;
                        false -> al_car(Bounds)
                    end,
                    Env,
                    Stbl,
                    Kw,
                    WithDefaults,
                    Multi
                ), Acc)
            )
    end.

%% Format C++20 template argument list `<A, B>` when type params are non-empty.
xar_cpp_fmt_tparams_use(Tvars) ->
    case (Tvars =:= nil orelse Tvars =:= []) of
        true -> "";
        false -> ("<" ++ string_join(Tvars, ", ") ++ ">")
    end.

%% Follow prescanned C++20 `type` alias expansions up to 8 hops so `OptScore`/`StrList`/`ScoreCard` resolve to `std::optional`/`std::vector`/`std::tuple`.
xar_cpp_resolve_alias_loop(Ty, Cm, Aliases, Depth) ->
    case ((not is_list(Ty)) orelse (Aliases =:= nil orelse Aliases =:= []) orelse (Depth =< 0)) of
        true -> Ty;
        false ->
            Q = case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get((Cm ++ "::" ++ Ty), Aliases, nil)
            end,
            Hit = case is_list(Q) of
                true -> Q;
                false -> maps:get(Ty, Aliases, nil)
            end,
            case (is_list(Hit) andalso (not (Hit =:= Ty))) of
                true -> xar_cpp_resolve_alias_loop(Hit, Cm, Aliases, al_wrap((Depth - 1)));
                false -> Ty
            end
    end.

%% Resolve a rendered C++20 type string through any prescanned `type` aliases in scope.
xar_cpp_resolve_alias(Ty, Env, Stbl) ->
    case ((not is_list(Ty)) orelse (Stbl =:= nil orelse Stbl =:= [])) of
        true -> Ty;
        false ->
            Aliases = maps:get("__cpp_aliases", Stbl, nil),
            Cm = case (Env =:= nil orelse Env =:= []) of
                true -> nil;
                false -> xar_env_curmod(Env)
            end,
            case (Aliases =:= nil orelse Aliases =:= []) of
                true -> Ty;
                false -> xar_cpp_resolve_alias_loop(Ty, Cm, Aliases, 8)
            end
    end.

%% Split top-level comma-separated template arguments inside `<...>` respecting nested angle brackets.
xar_cpp_split_targs_loop(S, I, N, Start, Depth, Acc) ->
    case (I >= N) of
        true ->
            Part = xar_cpp_trim_spaces(al_sub(S, Start, N)),
            lists:reverse(case (al_len(Part) > 0) of
    true -> al_cons(Part, Acc);
    false -> Acc
end);
        false ->
            C = al_at(S, I),
            case (C =:= 60) of
                true -> xar_cpp_split_targs_loop(S, al_wrap((I + 1)), N, Start, al_wrap((Depth + 1)), Acc);
                false -> case (C =:= 62) of
                    true -> xar_cpp_split_targs_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        Start,
                        case (Depth > 0) of
                            true -> al_wrap((Depth - 1));
                            false -> 0
                        end,
                        Acc
                    );
                    false -> case ((C =:= 44) andalso (Depth =:= 0)) of
                        true -> Part_1 = xar_cpp_trim_spaces(al_sub(S, Start, I)),
                        xar_cpp_split_targs_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), 0, al_cons(Part_1, Acc));
                        false -> xar_cpp_split_targs_loop(S, al_wrap((I + 1)), N, Start, Depth, Acc)
                    end
                end
            end
    end.

%% Strip leading and trailing ASCII spaces from a template argument slice.
xar_cpp_trim_spaces_l(S, I, N) ->
    case ((I < N) andalso (al_at(S, I) =:= 32)) of
        true -> xar_cpp_trim_spaces_l(S, al_wrap((I + 1)), N);
        false -> I
    end.

%% Strip trailing ASCII spaces from a template argument slice.
xar_cpp_trim_spaces_r(S, I, Lo) ->
    case ((I > Lo) andalso (al_at(S, al_wrap((I - 1))) =:= 32)) of
        true -> xar_cpp_trim_spaces_r(S, al_wrap((I - 1)), Lo);
        false -> I
    end.

%% Trim ASCII spaces around a C++20 type argument string.
xar_cpp_trim_spaces(S) ->
    N = al_len(S),
    Lo = xar_cpp_trim_spaces_l(S, 0, N),
    Hi = xar_cpp_trim_spaces_r(S, N, Lo),
    case ((Lo =:= 0) andalso (Hi =:= N)) of
        true -> S;
        false -> al_sub(S, Lo, Hi)
    end.

%% Extract the list of top-level template argument strings from `"<T1, T2>"`.
xar_cpp_split_targs(TargsStr) ->
    N = al_len(TargsStr),
    case ((N >= 2) andalso
        (al_at(TargsStr, 0) =:= 60) andalso
        (al_at(TargsStr, al_wrap((N - 1))) =:= 62)) of
        true -> xar_cpp_split_targs_loop(TargsStr, 1, al_wrap((N - 1)), 1, 0, nil);
        false -> nil
    end.

%% Extract element type strings from a `std::tuple<T1, T2, ...>` string, or `nil` if not a tuple.
xar_cpp_tuple_elem_tys(TyRes) ->
    case (is_list(TyRes) andalso
        (al_len(TyRes) > 12) andalso
        al_truthy(string_eq_at(TyRes, 0, "std::tuple<"))) of
        true -> xar_cpp_split_targs(al_sub(TyRes, 10, al_len(TyRes)));
        false -> nil
    end.

%% Return true when `stbl` indicates we are currently emitting inside a function or lambda body (so local captures are legal).
xar_cpp_in_fn_p(Stbl) ->
    ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (not al_null(maps:get("__cpp_in_fn", Stbl, nil)))).

%% Return `"[&]"` inside a function/lambda body and `"[]"` at namespace scope (C++20 forbids capture-defaults on non-local lambdas).
xar_cpp_cap_ref(Stbl) ->
    case al_truthy(xar_cpp_in_fn_p(Stbl)) of
        true -> "[&]";
        false -> "[]"
    end.

%% Return `"[=]"` inside a function/lambda body and `"[]"` at namespace scope for escaping closures and futures.
xar_cpp_cap_val(Stbl) ->
    case al_truthy(xar_cpp_in_fn_p(Stbl)) of
        true -> "[=]";
        false -> "[]"
    end.

%% Return `stbl` marked with `__cpp_in_fn = t` for rendering inside a function or lambda body.
xar_cpp_stbl_in_fn(Stbl) ->
    al_put(case (Stbl =:= nil orelse Stbl =:= []) of
    true -> #{};
    false -> Stbl
end, "__cpp_in_fn", true).

%% Test whether raw symbol string `s` is a self-evaluating Alien keyword symbol (`:code`, `:ok`, etc.).
xar_cpp_keyword_sym_p(S) ->
    (is_list(S) andalso (al_len(S) >= 2) andalso (al_at(S, 0) =:= 58)).

%% Render an integer literal for C++20 as exact `int64_t{...}` (never 32-bit `int`), wrapping values outside 64-bit range in `al_big_int("...")`.
xar_cpp_int_lit(Q) ->
    case ((Q > 9223372036854775807) orelse (Q < -9223372036854775808)) of
        true -> ("al_big_int(\"" ++ al_str(Q) ++ "\")");
        false -> case (Q == -9223372036854775808) of
            true -> "int64_t{-9223372036854775807LL-1}";
            false -> case ((Q > 2147483647) orelse (Q < -2147483648)) of
                true -> ("int64_t{" ++ al_str(Q) ++ "LL}");
                false -> ("int64_t{" ++ al_str(Q) ++ "}")
            end
        end
    end.

%% Render a quoted list as a readable C++20 `sexp(...)` AST builder expression, or `al_cons` for dotted tails.
xar_cpp_render_quote_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("sexp(", ")", lists:reverse(Acc), "  ", nil, 88);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_cpp_render_quote_list(al_cdr(Xs), al_cons(xar_cpp_render_quote(al_car(Xs)), Acc));
            false -> xar_cpp_fold_cons(Acc, xar_cpp_render_quote(Xs))
        end
    end.

%% Render a quasiquoted list via `sexp(...)` or `al_cons` chains while threading quasiquote nesting depth.
xar_cpp_render_qq_list(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("sexp(", ")", lists:reverse(Acc), "  ", nil, 88);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_cpp_render_qq_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Depth,
                al_cons(xar_cpp_render_qq(al_car(Xs), Env, Stbl, Depth), Acc)
            );
            false -> xar_cpp_fold_cons(Acc, xar_cpp_render_qq(Xs, Env, Stbl, Depth))
        end
    end.

%% Parenthesize a C++20 subexpression when needed so unary operators, member access, or calls bind safely.
xar_cpp_wrap_recv(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> "nullptr";
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) orelse
                (C0 =:= 33) orelse
                (C0 =:= 126) orelse
                (al_truthy(xar_str_contains_p(S, " ")) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 40, 41))) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 91, 93))))) of
                true -> ("(" ++ S ++ ")");
                false -> S
            end
    end.

%% Check whether an expression statically yields C++20 `bool` (including `string-eq-at`, `mapp`, `futurep`, and prescanned `-> bool` calls).
xar_cpp_static_bool_p(Expr, Env, Stbl) ->
    case al_truthy(xar_static_bool_p(Expr, Env)) of
        true -> (not ((is_list(Expr) andalso Expr =/= []) andalso
    is_atom(al_car(Expr)) andalso
    (al_str(al_car(Expr)) =:= "or") andalso
    al_null(al_cdr(Expr))));
        false -> case (not ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr)))) of
            true -> nil;
            false -> Hn = al_str(al_car(Expr)),
            Local = (not al_null(maps:get(Hn, xar_env_rmap(Env), nil))),
            case ((not al_truthy(Local)) andalso
                ((Hn =:= "string-eq-at") orelse
                    (Hn =:= "mapp") orelse
                    (Hn =:= "listp") orelse
                    (Hn =:= "futurep") orelse
                    (Hn =:= "pidp") orelse
                    (Hn =:= "fnp") orelse
                    (Hn =:= "!=") orelse
                    (Hn =:= "fx!=") orelse
                    (Hn =:= "f64!=") orelse
                    (Hn =:= "/="))) of
                true -> true;
                false -> case ((not (Stbl =:= nil orelse Stbl =:= [])) andalso
                    (not al_null(maps:get("__cpp_fn_bool", Stbl, nil)))) of
                    true -> Bfns = maps:get("__cpp_fn_bool", Stbl, nil),
                    Cm = xar_env_curmod(Env),
                    Low = string:lowercase(Hn),
                    (((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ Low), Bfns)) orelse
                        maps:is_key(Low, Bfns));
                    false -> nil
                end
            end
        end
    end.

%% Check whether every expression in a list statically yields C++20 `bool`.
xar_cpp_all_static_bool_p(Xs, Env, Stbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(xar_cpp_static_bool_p(al_car(Xs), Env, Stbl)) of
                true -> xar_cpp_all_static_bool_p(al_cdr(Xs), Env, Stbl);
                false -> nil
            end
        end
    end.

%% Return true iff an Alien type expression resolves through aliases and optional `?` to a `list` type.
xar_cpp_alien_ty_is_list_p(Ty, Env, Stbl) ->
    T1 = xar_canon_or_nil_ty(xar_expand_ty_alias(Ty, Env, Stbl, 8)),
    case is_atom(T1) of
        true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(T1))),
        (Nm =:= "list");
        false -> case ((is_list(T1) andalso T1 =/= []) andalso is_atom(al_car(T1))) of
            true -> {values, _B_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(T1)))),
            case (Hn =:= "list") of
                true -> true;
                false -> case ((Hn =:= "?") andalso al_pairp(al_cdr(T1))) of
                    true -> xar_cpp_alien_ty_is_list_p(al_car(al_cdr(T1)), Env, Stbl);
                    false -> nil
                end
            end;
            false -> nil
        end
    end.

%% Return true iff an Alien expression statically yields a `list`-typed value (distinct from `vec`/`pvec`).
xar_cpp_expr_is_list_p(Expr, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> nil;
            false -> case is_atom(Expr) of
                true -> Nm = xar_cpp_env_lookup(al_str(Expr), Env, Stbl),
                (not al_null(maps:get(("__cpp_is_list_" ++ Nm), Stbl, nil)));
                false -> case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
                    true -> Hn = al_str(al_car(Expr)),
                    Args = al_cdr(Expr),
                    N = xar_proper_list_len(Args),
                    Local = (not al_null(maps:get(Hn, xar_env_rmap(Env), nil))),
                    case ((not al_truthy(Local)) andalso (Hn =:= "list")) of
                        true -> true;
                        false -> case ((not al_truthy(Local)) andalso
                            ((Hn =:= "map-keys") orelse (Hn =:= "map-vals")) andalso
                            (N =:= 1)) of
                            true -> true;
                            false -> case ((not al_truthy(Local)) andalso
                                ((Hn =:= "cdr") orelse (Hn =:= "cddr") orelse (Hn =:= "cdar") orelse (Hn =:= "reverse")) andalso
                                (N =:= 1)) of
                                true -> xar_cpp_expr_is_list_p(al_car(Args), Env, Stbl);
                                false -> case ((not al_truthy(Local)) andalso (Hn =:= "cons") andalso (N =:= 2)) of
                                    true -> xar_cpp_expr_is_list_p(al_car(al_cdr(Args)), Env, Stbl);
                                    false -> case ((not al_truthy(Local)) andalso (Hn =:= "append") andalso (N >= 2)) of
                                        true -> xar_cpp_expr_is_list_p(al_car(Args), Env, Stbl);
                                        false -> case ((not al_truthy(Local)) andalso (Hn =:= "if") andalso (N >= 2)) of
                                            true -> Th = al_car(al_cdr(Args)),
                                            El = case (N >= 3) of
                                                true -> al_car(al_cdr(al_cdr(Args)));
                                                false -> nil
                                            end,
                                            case case al_truthy(xar_cpp_expr_is_list_p(Th, Env, Stbl)) of
                                                true ->
                                                    case (El =:= nil orelse El =:= []) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xar_cpp_expr_is_list_p(El, Env, Stbl)
                                                    end;
                                                false -> nil
                                            end of
                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                _ ->
                                                    case (Th =:= nil orelse Th =:= []) of
                                                        true ->
                                                            xar_cpp_expr_is_list_p(El, Env, Stbl);
                                                        false -> nil
                                                    end
                                            end;
                                            false -> Lfns = maps:get("__cpp_fn_list", Stbl, nil),
                                            case (Lfns =:= nil orelse Lfns =:= []) of
                                                true -> nil;
                                                false ->
                                                    Cm = xar_env_curmod(Env),
                                                    Low = string:lowercase(Hn),
                                                    (((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ Low), Lfns)) orelse
                                                        maps:is_key(Low, Lfns))
                                            end
                                        end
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

%% Render an expression in C++20 boolean context using native `!`/`&&`/`||` and `al_truthy(...)` when non-boolean.
xar_cpp_render_cond(Expr, Env, Stbl) ->
    Hn = case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true -> al_str(al_car(Expr));
        false -> ""
    end,
    Local = (not al_null(maps:get(Hn, xar_env_rmap(Env), nil))),
    Args = case (is_list(Expr) andalso Expr =/= []) of
        true -> al_cdr(Expr);
        false -> nil
    end,
    N = xar_proper_list_len(Args),
    case al_truthy(xar_t18_predicate_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, "cpp");
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "false";
            false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
                true -> ("(!" ++ xar_cpp_wrap_recv(xar_cpp_render_cond(al_car(Args), Env, Stbl)) ++ ")");
                false -> case ((not al_truthy(Local)) andalso (Hn =:= "and") andalso (N =:= 0)) of
                    true -> "true";
                    false -> case ((not al_truthy(Local)) andalso (Hn =:= "or") andalso (N =:= 0)) of
                        true -> "false";
                        false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N =:= 1)) of
                            true -> xar_cpp_render_cond(al_car(Args), Env, Stbl);
                            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                                true -> xar_fmt_bin_chain(
                                    xar_cpp_render_cond_list(Args, Env, Stbl, nil),
                                    case (Hn =:= "and") of
                                        true -> "&&";
                                        false -> "||"
                                    end,
                                    "  ",
                                    92
                                );
                                false -> S = xar_cpp_render_expr(Expr, Env, Stbl),
                                case (al_truthy(xar_cpp_static_bool_p(Expr, Env, Stbl)) orelse
                                    (is_atom(Expr) andalso
                                        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
                                        (maps:get(("__cpp_ltype_" ++ S), Stbl, nil) =:= "bool"))) of
                                    true -> S;
                                    false -> case al_truthy(xar_cpp_expr_is_list_p(Expr, Env, Stbl)) of
                                        true -> ("(!al_list_empty(" ++ S ++ "))");
                                        false -> ("al_truthy(" ++ S ++ ")")
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Return capped C++20 2-space indentation (<= 200 levels) for chained `al_and`/`al_or` assembly.
% local
% -spec xar_cpp_andor_pad(integer()) -> string().
xar_cpp_andor_pad(Depth) ->
    xar_cpp_indent(
        case (Depth > 200) of
            true -> 200;
            false -> Depth
        end
    ).

%% Find the index right after the last non-static-bool operand for C++20 `and`/`or` (O(N), tail-recursive).
% local
% -spec xar_cpp_andor_bt_start(any(), any(), any(), integer(), integer()) -> integer().
xar_cpp_andor_bt_start(Xs, Env, Stbl, Idx, LastNb) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_wrap((LastNb + 1));
        false ->
            Nxt = case al_truthy(xar_cpp_static_bool_p(al_car(Xs), Env, Stbl)) of
                true -> LastNb;
                false -> Idx
            end,
            xar_cpp_andor_bt_start(al_cdr(Xs), Env, Stbl, al_wrap((Idx + 1)), Nxt)
    end.

%% Assemble outer multiline C++20 `al_and`/`al_or` frames in O(N) with a single `bytes-concat`.
% local
% -spec xar_cpp_andor_ml(string(), any(), string(), integer(), xar_strlist(), xar_strlist()) -> string().
xar_cpp_andor_ml(Fn, Frames, Acc, Depth, RevPfxs, Sfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true ->
            Mid = xar_indent_cont(Acc, xar_cpp_andor_pad(Depth)),
            bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Mid, Sfxs)));
        false ->
            Fr = al_car(Frames),
            FirstS = al_at(Fr, 0),
            Cap = al_at(Fr, 1),
            P0 = xar_cpp_andor_pad(Depth),
            P1 = xar_cpp_andor_pad(al_wrap((Depth + 1))),
            P2 = xar_cpp_andor_pad(al_wrap((Depth + 2))),
            Pfx = (Fn ++ "(\n" ++ P1 ++ xar_indent_cont(FirstS, P1) ++ ",\n" ++ P1 ++ Cap ++ "() -> AlVal {\n" ++ P2 ++ "return "),
            Sfx = (";\n" ++ P1 ++ "}\n" ++ P0 ++ ")"),
            xar_cpp_andor_ml(
                Fn,
                al_cdr(Frames),
                Acc,
                al_wrap((Depth + 2)),
                al_cons(Pfx, RevPfxs),
                al_cons(Sfx, Sfxs)
            )
    end.

%% Fold inner C++20 `al_and`/`al_or` frames inline while <= 92 chars with no newline, then assemble in O(N).
% local
% -spec xar_cpp_andor_fold(string(), any(), string()) -> string().
xar_cpp_andor_fold(Fn, Frames, Acc) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Frames),
            FirstS = al_at(Fr, 0),
            Cap = al_at(Fr, 1),
            CanIn = ((al_len(Acc) =< 92) andalso (string_find(Acc, "\n", 0) < 0)),
            Inline = case al_truthy(CanIn) of
                true -> (Fn ++ "(" ++ FirstS ++ ", " ++ Cap ++ "() -> AlVal { return " ++ Acc ++ "; })");
                false -> ""
            end,
            case (al_truthy(CanIn) andalso (al_len(Inline) =< 92) andalso (string_find(Inline, "\n", 0) < 0)) of
                true -> xar_cpp_andor_fold(Fn, al_cdr(Frames), Inline);
                false -> xar_cpp_andor_ml(Fn, lists:reverse(Frames), Acc, 0, nil, nil)
            end
    end.

%% Tail-recursively collect C++20 `al_and`/`al_or` operand frames left-to-right up to any static-bool suffix.
% local
% -spec xar_cpp_andor_collect(any(), string(), any(), any(), any(), integer(), integer(), any()) -> string().
xar_cpp_andor_collect(Hn, Fn, Args, Env, Stbl, Idx, BtStart, Frames) ->
    case (not al_pairp(al_cdr(Args))) of
        true -> xar_cpp_andor_fold(Fn, Frames, xar_cpp_render_expr(al_car(Args), Env, Stbl));
        false -> case (Idx >= BtStart) of
            true -> Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            TailS = xar_fmt_bin_chain(
                Vals,
                case (Hn =:= "and") of
                    true -> "&&";
                    false -> "||"
                end,
                "  ",
                92
            ),
            xar_cpp_andor_fold(Fn, Frames, TailS);
            false -> Cap = xar_cpp_cap_ref(Stbl),
            StblIn = xar_cpp_stbl_in_fn(Stbl),
            FirstS = xar_cpp_render_expr(al_car(Args), Env, Stbl),
            xar_cpp_andor_collect(
                Hn,
                Fn,
                al_cdr(Args),
                Env,
                StblIn,
                al_wrap((Idx + 1)),
                BtStart,
                al_cons(al_vec([FirstS, Cap]), Frames)
            )
        end
    end.

%% Render value-producing `and`/`or` in C++20, using native `&&`/`||` when statically boolean and lazy `al_and`/`al_or` otherwise.
xar_cpp_render_andor(Hn, Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> case (Hn =:= "and") of
            true -> "true";
            false -> "nullptr"
        end;
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> xar_cpp_render_expr(al_car(Args), Env, Stbl);
            false -> StblIn = xar_cpp_stbl_in_fn(Stbl),
            BtIn = xar_cpp_andor_bt_start(al_cdr(Args), Env, StblIn, 1, 0),
            BtStart = case ((BtIn =:= 1) andalso al_truthy(xar_cpp_static_bool_p(al_car(Args), Env, Stbl))) of
                true -> 0;
                false -> BtIn
            end,
            xar_cpp_andor_collect(
                Hn,
                case (Hn =:= "and") of
                    true -> "al_and";
                    false -> "al_or"
                end,
                Args,
                Env,
                Stbl,
                0,
                BtStart,
                nil
            )
        end
    end.

%% Map Alien arithmetic, bitwise, and comparison primitives to their corresponding C++20 infix operator tokens.
xar_cpp_infix_op(Hn) ->
    case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
        true -> "+";
        false -> case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
            true -> "-";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "*";
                false -> case ((Hn =:= "/") orelse (Hn =:= "fx/") orelse (Hn =:= "f64/")) of
                    true -> "/";
                    false -> case ((Hn =:= "mod") orelse (Hn =:= "fxmod") orelse (Hn =:= "rem") orelse (Hn =:= "%")) of
                        true -> "%";
                        false -> case ((Hn =:= "fxand") orelse (Hn =:= "bit-and")) of
                            true -> "&";
                            false -> case ((Hn =:= "fxor") orelse (Hn =:= "bit-or")) of
                                true -> "|";
                                false -> case ((Hn =:= "fxxor") orelse (Hn =:= "bit-xor")) of
                                    true -> "^";
                                    false -> case ((Hn =:= "fxshl") orelse (Hn =:= "shl") orelse (Hn =:= "bit-shl")) of
                                        true -> "<<";
                                        false -> case ((Hn =:= "fxshr") orelse (Hn =:= "shr") orelse (Hn =:= "bit-shr")) of
                                            true -> ">>";
                                            false -> case ((Hn =:= "<") orelse (Hn =:= "fx<") orelse (Hn =:= "f64<")) of
                                                true -> "<";
                                                false -> case ((Hn =:= "<=") orelse (Hn =:= "fx<=") orelse (Hn =:= "f64<=")) of
                                                    true -> "<=";
                                                    false -> case ((Hn =:= ">") orelse (Hn =:= "fx>") orelse (Hn =:= "f64>")) of
                                                        true -> ">";
                                                        false -> case ((Hn =:= ">=") orelse (Hn =:= "fx>=") orelse (Hn =:= "f64>=")) of
                                                            true -> ">=";
                                                            false -> case ((Hn =:= "=") orelse (Hn =:= "fx=") orelse (Hn =:= "f64=")) of
                                                                true -> "==";
                                                                false -> case ((Hn =:= "!=") orelse (Hn =:= "fx!=") orelse (Hn =:= "f64!=") orelse (Hn =:= "/=")) of
                                                                    true -> "!=";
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
    end.

%% Check whether a C++20 infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
xar_cpp_cmp_op_p(Op) ->
    ((Op =:= "<") orelse
        (Op =:= "<=") orelse
        (Op =:= ">") orelse
        (Op =:= ">=") orelse
        (Op =:= "==") orelse
        (Op =:= "!=")).

%% Check whether every AST argument in a list is a side-effect-free atom (literal or symbol).
xar_cpp_all_atoms_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> nil;
            false -> case al_truthy(begin
                A = al_car(Xs),
                ((A =:= nil orelse A =:= []) orelse
                    (A =:= true) orelse
                    is_number(A) orelse
                    is_float(A) orelse
                    is_list(A) orelse
                    is_atom(A))
            end) of
                true -> xar_cpp_all_atoms_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% Bind each operand of a 3+ arg comparison once into `xar_cN` temporaries so non-trivial operands are never evaluated twice.
xar_cpp_cmp_bind_loop(Vals, Idx, Env, AccDecls, AccNms) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> {values, bytes_concat(lists:reverse(AccDecls)), lists:reverse(AccNms)};
        false ->
            {values, Nm, Env2} = xar_cpp_env_alloc(al_sym(("xar_c" ++ al_str(Idx))), Env),
            xar_cpp_cmp_bind_loop(
                al_cdr(Vals),
                al_wrap((Idx + 1)),
                Env2,
                al_cons(("const auto " ++ Nm ++ " = " ++ al_car(Vals) ++ "; "), AccDecls),
                al_cons(Nm, AccNms)
            )
    end.

%% Render a 3+ operand comparison, evaluating non-trivial operands once inside a single-eval IIFE.
xar_cpp_render_cmp_chain_safe(Op, Args, Vals, Env, Stbl) ->
    case al_truthy(xar_cpp_all_atoms_p(Args)) of
        true -> xar_cpp_render_cmp_chain(Op, Vals, nil);
        false ->
            {values, Decls, Nms} = xar_cpp_cmp_bind_loop(Vals, 0, Env, nil, nil),
            (xar_cpp_cap_ref(Stbl) ++ "() -> bool { " ++ Decls ++ "return " ++ xar_cpp_render_cmp_chain(Op, Nms, nil) ++ "; }()")
    end.

%% Render an Alien infix call in C++20 with UB-free floored `al_div`/`al_mod`, masked `al_shl`/`al_shr`, unsigned-wrapping `fx*`, and single-eval comparisons.
xar_cpp_render_infix(Hn, Args, Env, Stbl) ->
    Op = xar_cpp_infix_op(Hn),
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> case ((Hn =:= "+") orelse (Hn =:= "fx+")) of
            true -> "int64_t{0}";
            false -> case (Hn =:= "f64+") of
                true -> "0.0";
                false -> case ((Hn =:= "*") orelse (Hn =:= "fx*")) of
                    true -> "int64_t{1}";
                    false -> case (Hn =:= "f64*") of
                        true -> "1.0";
                        false -> (xar_cpp_sanitize_ident(Hn, xar_env_kw(Env)) ++ "()")
                    end
                end
            end
        end;
        false -> case (N =:= 1) of
            true -> A0 = xar_cpp_render_expr(al_car(Args), Env, Stbl),
            case (Hn =:= "f64-") of
                true -> ("(-" ++ xar_cpp_wrap_recv(A0) ++ ")");
                false -> case (Hn =:= "fx-") of
                    true -> ("al_fx_neg(" ++ A0 ++ ")");
                    false -> case (Hn =:= "-") of
                        true -> ("al_neg(" ++ A0 ++ ")");
                        false -> case ((Hn =:= "+") orelse
                            (Hn =:= "fx+") orelse
                            (Hn =:= "f64+") orelse
                            (Hn =:= "*") orelse
                            (Hn =:= "fx*") orelse
                            (Hn =:= "f64*")) of
                            true -> A0;
                            false -> (xar_cpp_sanitize_ident(Hn, xar_env_kw(Env)) ++ "(" ++ A0 ++ ")")
                        end
                    end
                end
            end;
            false -> case (Hn =:= "/") of
                true -> Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                xar_render_helper_fold("al_div", al_cdr(Vals), al_car(Vals));
                false -> case (Hn =:= "fx/") of
                    true -> Vals_1 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                    xar_render_helper_fold("al_fx_div", al_cdr(Vals_1), al_car(Vals_1));
                    false -> case ((Hn =:= "mod") orelse (Hn =:= "fxmod") orelse (Hn =:= "%")) of
                        true -> Vals_2 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                        xar_render_helper_fold("al_mod", al_cdr(Vals_2), al_car(Vals_2));
                        false -> case ((Hn =:= "fxshl") orelse (Hn =:= "shl") orelse (Hn =:= "bit-shl")) of
                            true -> Vals_3 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                            xar_render_helper_fold("al_shl", al_cdr(Vals_3), al_car(Vals_3));
                            false -> case ((Hn =:= "fxshr") orelse (Hn =:= "shr") orelse (Hn =:= "bit-shr")) of
                                true -> Vals_4 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                xar_render_helper_fold("al_shr", al_cdr(Vals_4), al_car(Vals_4));
                                false -> case (Hn =:= "fx+") of
                                    true -> Vals_5 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                    xar_render_helper_fold("al_fx_add", al_cdr(Vals_5), al_car(Vals_5));
                                    false -> case (Hn =:= "fx-") of
                                        true -> Vals_6 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                        xar_render_helper_fold("al_fx_sub", al_cdr(Vals_6), al_car(Vals_6));
                                        false -> case (Hn =:= "fx*") of
                                            true -> Vals_7 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                            xar_render_helper_fold("al_fx_mul", al_cdr(Vals_7), al_car(Vals_7));
                                            false -> case (al_truthy(xar_cpp_cmp_op_p(Op)) andalso (N >= 3)) of
                                                true -> xar_cpp_render_cmp_chain_safe(Op, Args, xar_cpp_render_expr_list(Args, Env, Stbl, nil), Env, Stbl);
                                                false -> Vals_8 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                                                ("(" ++ string_join(Vals_8, (" " ++ Op ++ " ")) ++ ")")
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

%% Pair alternating key/value C++20 expressions into `{k, v}` entries for a map initializer list.
% -spec xar_cpp_render_map_pairs(xar_strlist(), xar_strlist()) -> xar_strlist().
xar_cpp_render_map_pairs(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V = al_list_head_or(al_cdr(Vals), "nullptr"),
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            xar_cpp_render_map_pairs(Rem, al_cons(("{" ++ K ++ ", " ++ V ++ "}"), Acc))
    end.

%% Render `(map k1 v1 ...)` as a C++20 `AlMap{{k1, v1}, ...}` initializer expression.
xar_cpp_render_map_expr(Args, Env, Stbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "AlMap{}";
        false ->
            Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            Pairs = xar_cpp_render_map_pairs(Vals, nil),
            xar_fmt_delim("AlMap{", "}", Pairs, "  ", true, 88)
    end.

%% Return the unqualified trailing identifier after the last `::` in a C++20 qualified name.
xar_cpp_short_type_name(S) ->
    case (not is_list(S)) of
        true -> "";
        false ->
            Pos = xar_cpp_last_colons(S, 0, al_len(S), -1),
            case (Pos < 0) of
                true -> S;
                false -> al_sub(S, al_wrap((Pos + 2)), al_len(S))
            end
    end.

%% Find the last `::` offset in string `s`, or -1 if absent.
xar_cpp_last_colons(S, I, N, Last) ->
    case (al_wrap((I + 1)) >= N) of
        true -> Last;
        false -> case ((al_at(S, I) =:= 58) andalso (al_at(S, al_wrap((I + 1))) =:= 58)) of
            true -> xar_cpp_last_colons(S, al_wrap((I + 2)), N, I);
            false -> xar_cpp_last_colons(S, al_wrap((I + 1)), N, Last)
        end
    end.

%% Test whether C++20 type string `lt` matches `tname` (qualified or unqualified, optionally instantiated with `<...>`).
xar_cpp_type_matches_p(Lt, Tname) ->
    case (not (is_list(Lt) andalso is_list(Tname))) of
        true -> nil;
        false ->
            Short = xar_cpp_short_type_name(Tname),
            case (Lt =:= Tname) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case case (al_len(Lt) > al_len(Tname)) of
                        true ->
                            string_eq_at(Lt, 0, (Tname ++ "<"));
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Lt =:= Short) of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (al_len(Lt) > al_len(Short)) of
                                        true ->
                                            string_eq_at(Lt, 0, (Short ++ "<"));
                                        false -> nil
                                    end
                            end
                    end
            end
    end.

%% Extract `<T1, ...>` from `lt` against either qualified `tname` or its unqualified short name.
xar_cpp_extract_targs_any(Lt, Tname) ->
    T1 = xar_cpp_extract_targs(Lt, Tname),
    case (al_len(T1) > 0) of
        true -> T1;
        false -> xar_cpp_extract_targs(Lt, xar_cpp_short_type_name(Tname))
    end.

%% Build a default `<AlVal, ...>` template argument list of arity `n` for uninstantiated zero-field generic variants.
xar_cpp_default_targs_loop(N, Acc) ->
    case (N =< 0) of
        true -> ("<" ++ string_join(Acc, ", ") ++ ">");
        false -> xar_cpp_default_targs_loop(al_wrap((N - 1)), al_cons("AlVal", Acc))
    end.

%% Map generic ADT type parameter names (`tps`) to concrete C++20 type argument strings (`targs`).
xar_cpp_zip_tmap(Tps, Targs, Acc) ->
    case ((Tps =:= nil orelse Tps =:= []) orelse (Targs =:= nil orelse Targs =:= [])) of
        true -> Acc;
        false -> xar_cpp_zip_tmap(al_cdr(Tps), al_cdr(Targs), al_put(Acc, al_car(Tps), al_car(Targs)))
    end.

%% Render ADT constructor field expressions while propagating substituted concrete field types into nested constructors and `if`s, preventing move-ctor hijacking on 1-field self-nested variants.
xar_cpp_render_adt_fields(CtorHn, IsUnary, Args, Ftys, Tmap, Env, Stbl, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Args) andalso Args =/= []) of
            true -> A = al_car(Args),
            Ft = case (is_list(Ftys) andalso Ftys =/= []) of
                true -> al_car(Ftys);
                false -> nil
            end,
            RemFt = case (is_list(Ftys) andalso Ftys =/= []) of
                true -> al_cdr(Ftys);
                false -> nil
            end,
            ExpF = case (Ft =:= nil orelse Ft =:= []) of
                true -> nil;
                false -> case (is_atom(Ft) andalso
                    (not (Tmap =:= nil orelse Tmap =:= [])) andalso
                    maps:is_key(string:lowercase(al_str(Ft)), Tmap)) of
                    true -> maps:get(string:lowercase(al_str(Ft)), Tmap, nil);
                    false -> case (not (Tmap =:= nil orelse Tmap =:= [])) of
                        true -> xar_cpp_render_type_tp(Ft, xar_env_kw(Env), Env, Stbl, Tmap);
                        false -> xar_cpp_render_type(Ft, xar_env_kw(Env), Env, Stbl)
                    end
                end
            end,
            S0 = case (is_list(ExpF) andalso (al_len(ExpF) > 0)) of
                true -> xar_cpp_render_typed_expr(A, ExpF, Env, Stbl);
                false -> xar_cpp_render_expr(A, Env, Stbl)
            end,
            S = case (al_truthy(IsUnary) andalso
                is_list(ExpF) andalso
                (al_len(ExpF) > 0) andalso
                (is_list(A) andalso A =/= []) andalso
                is_atom(al_car(A)) andalso
                (al_str(al_car(A)) =:= CtorHn)) of
                true -> (ExpF ++ "(" ++ S0 ++ ")");
                false -> S0
            end,
            xar_cpp_render_adt_fields(CtorHn, nil, al_cdr(Args), RemFt, Tmap, Env, Stbl, al_cons(S, Acc));
            false -> lists:reverse(al_cons(xar_cpp_render_expr(Args, Env, Stbl), Acc))
        end
    end.

%% Render an ADT variant constructor call as a C++20 aggregate brace initialization `Variant<T>{args...}`.
xar_cpp_render_adt_lit_ty(Hn, Args, Env, Stbl, ExpTy) ->
    {values, Ak, _Bk, _M, _Tm} = xar_resolve_adt_var(Hn, Env, Stbl),
    Kw = xar_env_kw(Env),
    Vname0 = xar_cpp_adt_vname(Hn, Env, Stbl, Kw),
    AdtTname = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__cpp_vgeneric_" ++ Ak), Stbl, nil);
        false -> nil
    end,
    Tarity = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__cpp_vtarity_" ++ Ak), Stbl, nil);
        false -> nil
    end,
    Targs0 = case (not (AdtTname =:= nil orelse AdtTname =:= [])) of
        true -> xar_cpp_extract_targs_any(ExpTy, AdtTname);
        false -> xar_cpp_extract_targs_any(ExpTy, Vname0)
    end,
    Vinfo = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__cpp_vinfo_" ++ Ak), Stbl, nil);
        false -> nil
    end,
    Tmap = case ((not (Vinfo =:= nil orelse Vinfo =:= [])) andalso (al_len(Targs0) > 0)) of
        true -> xar_cpp_zip_tmap(al_car(Vinfo), xar_cpp_split_targs(Targs0), #{});
        false -> nil
    end,
    Ftys = case (Vinfo =:= nil orelse Vinfo =:= []) of
        true -> nil;
        false -> al_cdr(Vinfo)
    end,
    IsU = ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))),
    Vals = case ((not (Ftys =:= nil orelse Ftys =:= [])) andalso (not (Args =:= nil orelse Args =:= []))) of
        true -> xar_cpp_render_adt_fields(Hn, IsU, Args, Ftys, Tmap, Env, Stbl, nil);
        false -> xar_cpp_render_expr_list(Args, Env, Stbl, nil)
    end,
    Targs = case ((al_len(Targs0) =:= 0) andalso
        (Vals =:= nil orelse Vals =:= []) andalso
        is_number(Tarity) andalso
        (Tarity > 0)) of
        true -> xar_cpp_default_targs_loop(Tarity, nil);
        false -> Targs0
    end,
    Vname = (Vname0 ++ Targs),
    case (Vals =:= nil orelse Vals =:= []) of
        true -> (Vname ++ "{}");
        false -> (Vname ++ "{" ++ string_join(Vals, ", ") ++ "}")
    end.

%% Overlay a callee module's declared names into `env`'s unqualified import map so cross-module parameter types qualify properly.
xar_cpp_env_for_callee_mod(Env, CalleeMod, Stbl) ->
    case ((CalleeMod =:= nil orelse CalleeMod =:= []) orelse
        (Stbl =:= nil orelse Stbl =:= []) orelse
        (CalleeMod =:= xar_env_curmod(Env))) of
        true -> Env;
        false ->
            Mdefs = maps:get(("__mod_defs_" ++ CalleeMod), Stbl, nil),
            case (Mdefs =:= nil orelse Mdefs =:= []) of
                true -> Env;
                false ->
                    Uq0 = begin
                        M = xar_env_unqual(Env),
                        case (M =:= nil orelse M =:= []) of
                            true -> #{};
                            false -> M
                        end
                    end,
                    Uq1 = xar_env_add_keys(Uq0, CalleeMod, maps:keys(Mdefs)),
                    xar_env_with_mod(Env, xar_env_curmod(Env), xar_env_aliases(Env), Uq1)
            end
    end.

%% Test whether a type AST expression mentions any generic type parameter in `tpset` (so call sites never emit unbound callee type params).
xar_cpp_ty_mentions_tpset_p(Ty, Tpset) ->
    case (Tpset =:= nil orelse Tpset =:= []) of
        true -> nil;
        false -> case is_atom(Ty) of
            true -> {values, _B, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
            maps:is_key(Nm, Tpset);
            false -> case (is_list(Ty) andalso Ty =/= []) of
                true -> case xar_cpp_ty_mentions_tpset_p(al_car(Ty), Tpset) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_cpp_ty_mentions_tpset_p(al_cdr(Ty), Tpset)
                end;
                false -> nil
            end
        end
    end.

%% Render function call arguments in C++20 while propagating expected parameter types into `nil`, tuples, lists, and generic ADT constructors.
xar_cpp_render_call_args(Xs, Ptys, CalleeTpset, Env, TyEnv, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> A = al_car(Xs),
            Et0 = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> nil
            end,
            RemPt = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_cdr(Ptys);
                false -> nil
            end,
            EtHead = case ((is_list(Et0) andalso Et0 =/= []) andalso is_atom(al_car(Et0))) of
                true -> string:lowercase(al_str(al_car(Et0)));
                false -> ""
            end,
            EtIsTup = (EtHead =:= "tuple"),
            NilGeneric = case (A =:= nil orelse A =:= []) of
                true ->
                    case (not (Et0 =:= nil orelse Et0 =:= [])) of
                        true ->
                            case al_truthy(xar_cpp_ty_mentions_tpset_p(Et0, CalleeTpset)) of
                                true ->
                                    case ((EtHead =:= "list") orelse
                                        (EtHead =:= "vec") orelse
                                        (EtHead =:= "pvec") orelse
                                        (EtHead =:= "map")) of
                                        true -> "{}";
                                        false -> case (EtHead =:= "?") of
                                            true -> "std::nullopt";
                                            false -> nil
                                        end
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            StrToTparam = case is_list(A) of
                true ->
                    case (not (Et0 =:= nil orelse Et0 =:= [])) of
                        true ->
                            xar_cpp_ty_mentions_tpset_p(Et0, CalleeTpset);
                        false -> nil
                    end;
                false -> nil
            end,
            Et = case ((not (Et0 =:= nil orelse Et0 =:= [])) andalso
                (not al_truthy(EtIsTup)) andalso
                al_truthy(xar_cpp_ty_mentions_tpset_p(Et0, CalleeTpset))) of
                true -> nil;
                false -> Et0
            end,
            EtStr = case (Et =:= nil orelse Et =:= []) of
                true -> nil;
                false -> xar_cpp_render_type(Et, xar_env_kw(Env), TyEnv, Stbl)
            end,
            S = case is_list(NilGeneric) of
                true -> NilGeneric;
                false -> case al_truthy(StrToTparam) of
                    true -> ("std::string(" ++ xar_cpp_escape_str(A) ++ ")");
                    false -> case (is_list(EtStr) andalso (al_len(EtStr) > 0)) of
                        true -> xar_cpp_render_typed_expr(A, EtStr, Env, Stbl);
                        false -> xar_cpp_render_expr(A, Env, Stbl)
                    end
                end
            end,
            xar_cpp_render_call_args(al_cdr(Xs), RemPt, CalleeTpset, Env, TyEnv, Stbl, al_cons(S, Acc));
            false -> lists:reverse(al_cons(xar_cpp_render_expr(Xs, Env, Stbl), Acc))
        end
    end.

%% Check whether an expression produces a boxed `AlBox<T>` value (either a boxed struct accessor call or a local var with `AlBox<` type).
xar_cpp_expr_is_boxed_p(Arg, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> case is_atom(Arg) of
            true -> S = xar_cpp_env_lookup(al_str(Arg), Env, Stbl),
            Lt = maps:get(("__cpp_ltype_" ++ S), Stbl, nil),
            case is_list(Lt) of
                true ->
                    case string_eq_at(Lt, 0, "AlBox<") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            string_eq_at(Lt, 0, "std::shared_ptr<")
                    end;
                false -> nil
            end;
            false -> case ((is_list(Arg) andalso Arg =/= []) andalso
                is_atom(al_car(Arg)) andalso
                (xar_proper_list_len(al_cdr(Arg)) =:= 1)) of
                true -> Bx = maps:get("__cpp_acc_boxed", Stbl, nil),
                Hn = al_str(al_car(Arg)),
                case ((Bx =:= nil orelse Bx =:= []) orelse (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
                    true -> nil;
                    false ->
                        {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, nil, Env, Stbl),
                        Low = case (not (Tmod =:= nil orelse Tmod =:= [])) of
                            true -> (Tmod ++ "/" ++ string:lowercase(Mem));
                            false ->
                                Cm = xar_env_curmod(Env),
                                L0 = string:lowercase(Hn),
                                case ((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ L0), Bx)) of
                                    true -> (Cm ++ "/" ++ L0);
                                    false -> L0
                                end
                        end,
                        maps:is_key(Low, Bx)
                end;
                false -> nil
            end
        end
    end.

%% Try to resolve a 1-arg `(struct-field x)` call into idiomatic C++20 member access `x.field` (or `x->field` for `AlBox<T>`).
xar_cpp_try_struct_acc(Hn, Arg, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
        true -> nil;
        false ->
            Accs = maps:get("__cpp_accs", Stbl, nil),
            case (Accs =:= nil orelse Accs =:= []) of
                true -> nil;
                false ->
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, nil, Env, Stbl),
                    Low = case (not (Tmod =:= nil orelse Tmod =:= [])) of
                        true -> (Tmod ++ "/" ++ string:lowercase(Mem));
                        false ->
                            Cm = xar_env_curmod(Env),
                            L0 = string:lowercase(Hn),
                            case ((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ L0), Accs)) of
                                true -> (Cm ++ "/" ++ L0);
                                false -> L0
                            end
                    end,
                    Fld = maps:get(Low, Accs, nil),
                    case is_list(Fld) of
                        true ->
                            Op = case al_truthy(xar_cpp_expr_is_boxed_p(Arg, Env, Stbl)) of
                                true -> "->";
                                false -> "."
                            end,
                            (xar_cpp_wrap_recv(xar_cpp_render_expr(Arg, Env, Stbl)) ++ Op ++ Fld);
                        false -> nil
                    end
            end
    end.

%% Try to resolve a 1-arg `(struct-p x)` or `(variant-p x)` predicate call into `al_is<Type>(x)` with proper namespace qualification.
xar_cpp_try_type_pred(Hn, Arg, Env, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
        true -> nil;
        false ->
            Preds = maps:get("__cpp_preds", Stbl, nil),
            case (Preds =:= nil orelse Preds =:= []) of
                true -> nil;
                false ->
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, nil, Env, Stbl),
                    Cm = xar_env_curmod(Env),
                    Low = case (not (Tmod =:= nil orelse Tmod =:= [])) of
                        true -> (Tmod ++ "/" ++ string:lowercase(Mem));
                        false ->
                            L0 = string:lowercase(Hn),
                            case ((not (Cm =:= nil orelse Cm =:= [])) andalso maps:is_key((Cm ++ "/" ++ L0), Preds)) of
                                true -> (Cm ++ "/" ++ L0);
                                false -> L0
                            end
                    end,
                    Entry = maps:get(Low, Preds, nil),
                    case (is_list(Entry) andalso Entry =/= []) of
                        true ->
                            Pm = al_car(Entry),
                            Pshort = al_cdr(Entry),
                            Tname = case ((Pm =:= nil orelse Pm =:= []) orelse ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Pm))) of
                                true -> Pshort;
                                false -> (xar_cpp_fmt_mod_path(Pm, xar_env_kw(Env)) ++ "::" ++ Pshort)
                            end,
                            ("al_is<" ++ Tname ++ ">(" ++ xar_cpp_render_expr(Arg, Env, Stbl) ++ ")");
                        false -> nil
                    end
            end
    end.

%% Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda returning `ret-ty` (`AlVal` or `std::tuple<AlVal, ...>`).
xar_cpp_render_iife_ret(Expr, RetTy, MultiRet, Env, Stbl) ->
    Cap = xar_cpp_cap_ref(Stbl),
    Rmode = case al_truthy(MultiRet) of
        true -> "ret-typed";
        false -> "ret"
    end,
    StblAny = al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_cur_ret_ty", case al_truthy(MultiRet) of
    true -> RetTy;
    false -> nil
end),
    Bstr = xar_cpp_render_stmts([Expr], Rmode, 1, Env, StblAny, MultiRet, nil),
    (Cap ++ "() -> " ++ RetTy ++ " {\n" ++ Bstr ++ "}()").

%% Wrap a statement-oriented Alien form in an immediately invoked C++20 lambda (`[&]` locally, `[]` at namespace scope).
xar_cpp_render_iife(Expr, Env, Stbl) ->
    xar_cpp_render_iife_ret(Expr, "AlVal", nil, Env, Stbl).

%% Check whether any `setq` inside `forms` mutates a symbol in `outer-rmap` that is not shadowed by `local-set`.
xar_cpp_mutates_outer_p(Forms, OuterRmap, LocalSet) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Forms)) andalso
            ((al_car(Forms) =:= quote) orelse (al_car(Forms) =:= quasiquote))) of
            true -> nil;
            false -> case (is_atom(al_car(Forms)) andalso
                (al_car(Forms) =:= setq) andalso
                al_pairp(al_cdr(Forms)) andalso
                is_atom(al_car(al_cdr(Forms)))) of
                true -> Nm = al_str(al_car(al_cdr(Forms))),
                case (maps:is_key(Nm, OuterRmap) andalso (not maps:is_key(Nm, LocalSet))) of
                    true -> true;
                    false -> xar_cpp_mutates_outer_p(al_cdr(al_cdr(Forms)), OuterRmap, LocalSet)
                end;
                false -> case xar_cpp_mutates_outer_p(al_car(Forms), OuterRmap, LocalSet) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xar_cpp_mutates_outer_p(al_cdr(Forms), OuterRmap, LocalSet)
                end
            end
        end
    end.

%% Extract raw parameter name strings into a set for checking whether a lambda mutates outer captured variables.
xar_cpp_param_raw_set(Ps, IsMacro, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            is_atom(al_car(Ps)) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> case al_pairp(al_cdr(Ps)) of
                true ->
                    {values, Sym, _Ht, _Ty, _Hp, _Pr} = xar_split_typed_param(al_car(al_cdr(Ps))),
                    case is_atom(Sym) of
                        true -> al_put(Acc, al_str(Sym), true);
                        false -> Acc
                    end;
                false -> Acc
            end;
            false -> case (is_list(Ps) andalso Ps =/= []) of
                true -> {values, Sym_1, _Ht_1, _Ty_1, _Hp_1, _Pr_1} = xar_split_typed_param(al_car(Ps)),
                xar_cpp_param_raw_set(
                    al_cdr(Ps),
                    IsMacro,
                    case is_atom(Sym_1) of
                        true -> al_put(Acc, al_str(Sym_1), true);
                        false -> Acc
                    end
                );
                false -> case is_atom(Ps) of
                    true -> al_put(Acc, al_str(Ps), true);
                    false -> Acc
                end
            end
        end
    end.

%% Render a `(lambda ((x T) y) [-> RetType] body...)` form as a C++20 `[=](...)` lambda (`[]` at namespace scope, `[&]` only when mutating outer vars via `setq`).
xar_cpp_render_lambda_expr(Params, Rest, Env, Stbl) ->
    {values, HasRet, RawRet, Body} = xar_split_defun_body(Rest),
    {values, Pnames, Ptypes, HasRest, _Preqs, _Uniqs, Env2} = xar_cpp_bind_params(Params, nil, Env, Stbl),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, xar_eff_tpset(nil, Stbl), xar_env_to_mod_ctx(Env));
        false -> {values, nil, nil, nil}
    end,
    Kw = xar_env_kw(Env),
    B1 = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    Muts0 = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cpp_muts", Stbl, nil)
    end,
    LamMuts = case (Muts0 =:= nil orelse Muts0 =:= []) of
        true -> xar_cpp_collect_muts(B1, #{});
        false -> Muts0
    end,
    PmSet = case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> xar_cpp_param_raw_set(Params, nil, #{})
    end,
    NeedRef = case al_truthy(xar_cpp_in_fn_p(Stbl)) of
        true ->
            case (not (LamMuts =:= nil orelse LamMuts =:= [])) of
                true ->
                    case (al_len(maps:keys(LamMuts)) > 0) of
                        true ->
                            xar_cpp_mutates_outer_p(
                                B1,
                                xar_env_rmap(Env),
                                case (PmSet =:= nil orelse PmSet =:= []) of
                                    true -> #{};
                                    false -> PmSet
                                end
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Cap = case (not al_truthy(xar_cpp_in_fn_p(Stbl))) of
        true -> "[]";
        false -> case al_truthy(NeedRef) of
            true -> "[&]";
            false -> "[=]"
        end
    end,
    UsedSyms = case (PmSet =:= nil orelse PmSet =:= []) of
        true -> #{};
        false -> xar_cpp_collect_form_refs_in(B1, PmSet, #{})
    end,
    Pstr = xar_cpp_fmt_params_def(Pnames, Ptypes, Params, HasRest, UsedSyms, nil),
    MultiRet = case al_truthy(HasRet) of true -> xar_cpp_multi_ret_ty_p(RetTyExpr); false -> nil end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_cpp_render_ret_type_tp(RetTyExpr, Kw, Env2, Stbl, nil);
        false -> "AlVal"
    end,
    RetMode = case ((RetAnn =:= "AlVal") orelse (al_len(RetAnn) =:= 0)) of
        true -> "ret";
        false -> "ret-typed"
    end,
    StblFn0 = xar_cpp_record_param_types(Pnames, Ptypes, xar_cpp_stbl_in_fn(Stbl)),
    StblFn = xar_cpp_record_param_lists(Pnames, Params, nil, Env2, StblFn0),
    StblM = al_put(StblFn, "__cpp_muts", case (al_len(maps:keys(LamMuts)) =:= 0) of
    true -> nil;
    false -> LamMuts
end),
    StblBody = case ((RetMode =:= "ret-typed") andalso (not al_truthy(MultiRet))) of
        true -> al_put(StblM, "__cpp_cur_ret_ty", RetAnn);
        false -> al_put(StblM, "__cpp_cur_ret_ty", nil)
    end,
    Bstr = xar_cpp_render_stmts(B1, RetMode, 1, Env2, StblBody, MultiRet, nil),
    (Cap ++ "(" ++ Pstr ++ ") -> " ++ RetAnn ++ " {\n" ++ Bstr ++ "}").

%% Check whether an expression unconditionally yields `int64_t` regardless of operand types so matching `if` branches can emit bare `?:`.
xar_cpp_static_int_expr_p(E, Env) ->
    case is_number(E) of
        true -> ((E =< 9223372036854775807) andalso (E >= -9223372036854775808));
        false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E))) of
            true -> Hn = al_str(al_car(E)),
            (al_null(maps:get(Hn, xar_env_rmap(Env), nil)) andalso
                ((Hn =:= "len") orelse
                    (Hn =:= "string-length") orelse
                    (Hn =:= "vec-len") orelse
                    (Hn =:= "i64-vec-len") orelse
                    (Hn =:= "i32-vec-len") orelse
                    (Hn =:= "u8-vec-len") orelse
                    (Hn =:= "string-find") orelse
                    (Hn =:= "bytes-find-byte") orelse
                    (Hn =:= "bytes-skip-ws") orelse
                    (Hn =:= "bytes-u32-at") orelse
                    (Hn =:= "int") orelse
                    (Hn =:= "f64->int")));
            false -> nil
        end
    end.

%% Infer a statically known non-`AlVal` C++20 type for `e` when guaranteed identical across branches (preventing `AlVal` ternary ambiguity).
xar_cpp_static_ty(E, Env, Stbl) ->
    case al_truthy(xar_cpp_static_int_expr_p(E, Env)) of
        true -> "int64_t";
        false -> case al_truthy(xar_cpp_static_bool_p(E, Env, Stbl)) of
            true -> "bool";
            false -> case is_float(E) of
                true -> "double";
                false -> case ((is_list(E) andalso E =/= []) andalso (al_car(E) =:= quote) andalso is_atom(al_car(al_cdr(E)))) of
                    true -> "AlSym";
                    false -> case (is_atom(E) andalso
                        (not (E =:= nil orelse E =:= [])) andalso
                        (not (E =:= true)) andalso
                        (not (Stbl =:= nil orelse Stbl =:= []))) of
                        true -> Lt = xar_cpp_resolve_alias(
                            maps:get(("__cpp_ltype_" ++ xar_cpp_env_lookup(al_str(E), Env, Stbl)), Stbl, nil),
                            Env,
                            Stbl
                        ),
                        case (is_list(Lt) andalso
                            (not (Lt =:= "AlVal")) andalso
                            (not (Lt =:= "auto")) andalso
                            (not al_truthy(string_eq_at(Lt, 0, "AlBox<")))) of
                            true -> Lt;
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Check whether two simple inline `if` branches have guaranteed-identical non-`AlVal` C++20 types safe for bare `?:`.
xar_cpp_ternary_same_kind_p(A, B, Env, Stbl) ->
    case (is_list(A) andalso is_list(B)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Ta = xar_cpp_static_ty(A, Env, Stbl),
                Tb = xar_cpp_static_ty(B, Env, Stbl),
                (is_list(Ta) andalso is_list(Tb) andalso (Ta =:= Tb))
            end
    end.

%% Render each element of a `(vec ...)` expression using matching tuple element types when known.
xar_cpp_render_tuple_args(Xs, Etys, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> Et = case (is_list(Etys) andalso Etys =/= []) of
                true -> al_car(Etys);
                false -> nil
            end,
            RemEt = case (is_list(Etys) andalso Etys =/= []) of
                true -> al_cdr(Etys);
                false -> nil
            end,
            S = case (is_list(Et) andalso (al_len(Et) > 0)) of
                true -> xar_cpp_render_typed_expr(al_car(Xs), Et, Env, Stbl);
                false -> xar_cpp_render_expr(al_car(Xs), Env, Stbl)
            end,
            xar_cpp_render_tuple_args(al_cdr(Xs), RemEt, Env, Stbl, al_cons(S, Acc));
            false -> lists:reverse(al_cons(xar_cpp_render_expr(Xs, Env, Stbl), Acc))
        end
    end.

%% Render a C++20 expression in typed value/return position, adapting `nil`, `bool`, strings, lists, tuples, pairs, optional narrowing, and generic ADT constructors.
xar_cpp_render_typed_expr(Expr, Rty, Env, Stbl) ->
    RtyRes = xar_cpp_resolve_alias(Rty, Env, Stbl),
    IsOpt = case is_list(RtyRes) of true -> string_eq_at(RtyRes, 0, "std::optional<"); false -> nil end,
    IsVec = case is_list(RtyRes) of true -> string_eq_at(RtyRes, 0, "std::vector<"); false -> nil end,
    IsMap = case is_list(RtyRes) of
        true ->
            case (RtyRes =:= "AlMap") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    string_eq_at(RtyRes, 0, "std::unordered_map<")
            end;
        false -> nil
    end,
    IsPair = case is_list(RtyRes) of true -> string_eq_at(RtyRes, 0, "std::pair<"); false -> nil end,
    TupEts = xar_cpp_tuple_elem_tys(RtyRes),
    case ((Expr =:= nil orelse Expr =:= []) andalso al_truthy(IsOpt)) of
        true -> "std::nullopt";
        false -> case ((Expr =:= nil orelse Expr =:= []) andalso (RtyRes =:= "bool")) of
            true -> "false";
            false -> case ((Expr =:= nil orelse Expr =:= []) andalso (al_truthy(IsVec) orelse al_truthy(IsMap))) of
                true -> "{}";
                false -> case (al_truthy(IsMap) andalso
                    (is_list(Expr) andalso Expr =/= []) andalso
                    is_atom(al_car(Expr)) andalso
                    (((al_str(al_car(Expr)) =:= "make-map") andalso al_null(al_cdr(Expr))) orelse
                        ((al_str(al_car(Expr)) =:= "map") andalso al_null(al_cdr(Expr))))) of
                    true -> "{}";
                    false -> case ((RtyRes =:= "bool") andalso
                        (not ((is_list(Expr) andalso Expr =/= []) andalso
                            is_atom(al_car(Expr)) andalso
                            al_truthy(xar_cpp_compound_form_p(Expr))))) of
                        true -> xar_cpp_render_cond(Expr, Env, Stbl);
                        false -> case ((not (TupEts =:= nil orelse TupEts =:= [])) andalso
                            (is_list(Expr) andalso Expr =/= []) andalso
                            is_atom(al_car(Expr)) andalso
                            al_truthy(xar_str_eq2(al_str(al_car(Expr)), "vec", "__xa_vec_lit"))) of
                            true -> Vals = xar_cpp_render_tuple_args(al_cdr(Expr), TupEts, Env, Stbl, nil),
                            xar_fmt_delim("std::make_tuple(", ")", Vals, "  ", nil, 88);
                            false -> case (al_truthy(IsPair) andalso
                                (is_list(Expr) andalso Expr =/= []) andalso
                                is_atom(al_car(Expr)) andalso
                                (al_str(al_car(Expr)) =:= "cons") andalso
                                (xar_proper_list_len(al_cdr(Expr)) =:= 2)) of
                                true -> (Rty ++ "{" ++ xar_cpp_render_expr(al_car(al_cdr(Expr)), Env, Stbl) ++ ", " ++ xar_cpp_render_expr(al_car(al_cdr(al_cdr(Expr))), Env, Stbl) ++ "}");
                                false -> case (al_truthy(IsVec) andalso
                                    (is_list(Expr) andalso Expr =/= []) andalso
                                    is_atom(al_car(Expr)) andalso
                                    ((al_str(al_car(Expr)) =:= "list") orelse
                                        (al_str(al_car(Expr)) =:= "vec") orelse
                                        (al_str(al_car(Expr)) =:= "__xa_vec_lit"))) of
                                    true -> Vals_1 = xar_cpp_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                    case (Vals_1 =:= nil orelse Vals_1 =:= []) of
                                        true -> (Rty ++ "{}");
                                        false -> xar_fmt_delim((Rty ++ "{"), "}", Vals_1, "  ", true, 88)
                                    end;
                                    false -> case ((RtyRes =:= "std::string") andalso
                                        (is_list(Expr) andalso Expr =/= []) andalso
                                        is_atom(al_car(Expr)) andalso
                                        (al_str(al_car(Expr)) =:= "if") andalso
                                        (xar_proper_list_len(al_cdr(Expr)) >= 2)) of
                                        true -> Args = al_cdr(Expr),
                                        ATh = al_car(al_cdr(Args)),
                                        AEl = case al_pairp(al_cdr(al_cdr(Args))) of
                                            true -> al_car(al_cdr(al_cdr(Args)));
                                            false -> nil
                                        end,
                                        C = xar_cpp_render_cond(al_car(Args), Env, Stbl),
                                        Th = xar_cpp_render_expr(ATh, Env, Stbl),
                                        El = case al_pairp(al_cdr(al_cdr(Args))) of
                                            true -> xar_cpp_render_expr(AEl, Env, Stbl);
                                            false -> "\"\""
                                        end,
                                        case (al_truthy(xar_str_contains_p(C, "\n")) orelse
                                            al_truthy(xar_str_contains_p(Th, "\n")) orelse
                                            al_truthy(xar_str_contains_p(El, "\n")) orelse
                                            al_truthy(xar_cpp_compound_form_p(ATh)) orelse
                                            al_truthy(xar_cpp_compound_form_p(AEl))) of
                                            true -> xar_cpp_render_expr(Expr, Env, Stbl);
                                            false -> ("(" ++ C ++ " ? al_str(" ++ Th ++ ") : al_str(" ++ El ++ "))")
                                        end;
                                        false -> case (is_list(RtyRes) andalso
                                            (al_len(RtyRes) > 0) andalso
                                            (is_list(Expr) andalso Expr =/= []) andalso
                                            is_atom(al_car(Expr)) andalso
                                            al_truthy(xar_adt_ctor_head_p(al_str(al_car(Expr)), Env, Stbl))) of
                                            true -> xar_cpp_render_adt_lit_ty(al_str(al_car(Expr)), al_cdr(Expr), Env, Stbl, RtyRes);
                                            false -> case (is_list(RtyRes) andalso
                                                (al_len(RtyRes) > 0) andalso
                                                is_atom(Expr) andalso
                                                al_null(maps:get(al_str(Expr), xar_env_rmap(Env), nil)) andalso
                                                al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl))) of
                                                true -> xar_cpp_render_adt_lit_ty(al_str(Expr), nil, Env, Stbl, RtyRes);
                                                false -> case (is_list(RtyRes) andalso
                                                    (al_len(RtyRes) > 0) andalso
                                                    (is_list(Expr) andalso Expr =/= []) andalso
                                                    is_atom(al_car(Expr)) andalso
                                                    (not al_null(xar_t15_cpp_generic_targs(al_str(al_car(Expr)), RtyRes, Env, Stbl)))) of
                                                    true -> Hn = al_str(al_car(Expr)),
                                                    Targs = xar_t15_cpp_generic_targs(Hn, RtyRes, Env, Stbl),
                                                    Fn = xar_cpp_env_lookup(Hn, Env, Stbl),
                                                    Vals_2 = xar_cpp_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                                    xar_fmt_delim((Fn ++ Targs ++ "("), ")", Vals_2, "  ", nil, 88);
                                                    false -> case (is_list(RtyRes) andalso
                                                        (al_len(RtyRes) > 0) andalso
                                                        (is_list(Expr) andalso Expr =/= []) andalso
                                                        is_atom(al_car(Expr)) andalso
                                                        al_truthy(begin
                                                            Hn_1 = al_str(al_car(Expr)),
                                                            Rc = xar_strip_blk_cmts(RtyRes),
                                                            case (al_truthy(xar_str_eq2(Hn_1, "get", "map-get")) orelse
                                                                al_truthy(xar_str_eq2(Hn_1, "get-or", "map-get-or"))) of
                                                                true ->
                                                                    ((not (Rc =:= "AlVal")) andalso (not (Rc =:= "auto")) andalso (not (Rc =:= "void")));
                                                                false -> nil
                                                            end
                                                        end)) of
                                                        true -> ("al_narrow<" ++ xar_strip_blk_cmts(RtyRes) ++ ">(" ++ xar_cpp_render_expr(Expr, Env, Stbl) ++ ")");
                                                        false -> case (is_atom(Expr) andalso
                                                            is_list(RtyRes) andalso
                                                            (al_len(RtyRes) > 0) andalso
                                                            (not (Stbl =:= nil orelse Stbl =:= []))) of
                                                            true -> V = xar_cpp_render_expr(Expr, Env, Stbl),
                                                            Lt0 = xar_cpp_binding_ty(V, Stbl),
                                                            Lt = xar_cpp_resolve_alias(Lt0, Env, Stbl),
                                                            RtyC = xar_strip_blk_cmts(RtyRes),
                                                            LtC = case is_list(Lt) of
                                                                true -> xar_strip_blk_cmts(Lt);
                                                                false -> nil
                                                            end,
                                                            case ((not al_truthy(IsOpt)) andalso
                                                                (not (RtyC =:= "AlVal")) andalso
                                                                is_list(LtC) andalso
                                                                al_truthy(string_eq_at(LtC, 0, "std::optional<"))) of
                                                                true -> case ((LtC =:= "std::optional<>") orelse (LtC =:= ("std::optional<" ++ RtyC ++ ">"))) of
                                                                    true -> ("(*" ++ V ++ ")");
                                                                    false -> ("al_narrow<" ++ Rty ++ ">(" ++ V ++ ")")
                                                                end;
                                                                false -> case (al_truthy(IsVec) andalso
                                                                    is_list(LtC) andalso
                                                                    al_truthy(string_eq_at(LtC, 0, "std::vector<")) andalso
                                                                    (not (LtC =:= RtyC))) of
                                                                    true -> ("al_narrow<" ++ Rty ++ ">(" ++ V ++ ")");
                                                                    false -> case (al_truthy(IsOpt) andalso
                                                                        is_list(LtC) andalso
                                                                        ((al_truthy(string_eq_at(LtC, 0, "std::optional<")) andalso
                                                                                (not (LtC =:= "std::optional<>")) andalso
                                                                                (not (LtC =:= RtyC))) orelse
                                                                            (LtC =:= "AlVal") orelse
                                                                            (LtC =:= "auto"))) of
                                                                        true -> ("al_narrow<" ++ Rty ++ ">(" ++ V ++ ")");
                                                                        false -> case ((LtC =:= "auto") andalso
                                                                            (not (RtyC =:= "auto")) andalso
                                                                            (not (RtyC =:= "void")) andalso
                                                                            (not (RtyC =:= "AlVal"))) of
                                                                            true -> ("al_narrow<" ++ Rty ++ ">(" ++ V ++ ")");
                                                                            false -> V
                                                                        end
                                                                    end
                                                                end
                                                            end;
                                                            false -> xar_cpp_render_expr(Expr, Env, Stbl)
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

%% Render a C++20 expression in tail return position, propagating the enclosing function's concrete return type.
xar_cpp_render_ret_expr(Expr, Env, Stbl) ->
    Rty = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cpp_cur_ret_ty", Stbl, nil)
    end,
    S = xar_cpp_render_typed_expr(Expr, Rty, Env, Stbl),
    case al_truthy(xar_cpp_ret_needs_narrow_p(Expr, Rty, S, Env, Stbl)) of
        true -> ("al_narrow<" ++ Rty ++ ">(" ++ S ++ ")");
        false -> S
    end.

%% Declared C++20 type of a bound name, preferring the `match`-visible local type and falling back to
%% the parameter type recorded for the dynamic `AlVal` bindings `match` deliberately skips.
xar_cpp_binding_ty(Nm, Stbl) ->
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not is_list(Nm))) of
        true -> nil;
        false ->
            Lt = maps:get(("__cpp_ltype_" ++ Nm), Stbl, nil),
            case is_list(Lt) of
                true -> Lt;
                false -> maps:get(("__cpp_vty_" ++ Nm), Stbl, nil)
            end
    end.

%% True when a rendered C++20 type name is a declared alias of a closed union, so its spelling is an
%% `AlVal` whose scalar conversions are `explicit` even though the alias name hides that.
xar_cpp_dyn_alias_p(Lt, Stbl) ->
    case is_list(Lt) of
        true ->
            case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    begin
                        Tgt = maps:get(("__type_target_" ++ string:lowercase(Lt)), Stbl, nil),
                        case (not (Tgt =:= nil orelse Tgt =:= [])) of
                            true ->
                                begin
                                    C = xar_canon_or_nil_ty(Tgt),
                                    case xar_ty_opt_p(C) of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            ((is_list(C) andalso C =/= []) andalso
                                                is_atom(al_car(C)) andalso
                                                (not al_null(al_car(C))) andalso
                                                (string:lowercase(al_str(al_car(C))) =:= "or"))
                                    end
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when a tail `return <name>;` needs an explicit `al_narrow<R>` conversion: C++20 declares the
%% `AlVal` scalar conversions `explicit` and `std::optional<T>` never converts to `T` at all, so a
%% union or nullable binding that a preceding predicate test narrowed would not compile bare.
xar_cpp_ret_needs_narrow_p(Expr, Rty, S, Env, Stbl) ->
    case is_list(Rty) of
        true ->
            case (al_len(Rty) > 0) of
                true ->
                    case (not (Rty =:= "auto")) of
                        true ->
                            case (not (Rty =:= "void")) of
                                true ->
                                    case (not al_truthy(string_eq_at(Rty, 0, "AlVal"))) of
                                        true ->
                                            case (not (Expr =:= nil orelse Expr =:= [])) of
                                                true ->
                                                    case is_atom(Expr) of
                                                        true ->
                                                            case (S =:= xar_cpp_env_lookup(al_str(Expr), Env, Stbl)) of
                                                                true ->
                                                                    begin
                                                                        Lt = xar_cpp_binding_ty(S, Stbl),
                                                                        case is_list(Lt) of
                                                                            true ->
                                                                                case (not (Lt =:= Rty)) of
                                                                                    true ->
                                                                                        case (Lt =:= "auto") of
                                                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                            _ ->
                                                                                                case string_eq_at(Lt, 0, "AlVal") of
                                                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                    _ ->
                                                                                                        case string_eq_at(Lt, 0, "std::optional<") of
                                                                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                                                                            _ ->
                                                                                                                xar_cpp_dyn_alias_p(Lt, Stbl)
                                                                                                        end
                                                                                                end
                                                                                        end;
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

%% Split rendered C++20 call arguments into `k` fixed leading arguments plus one braced
%% `{...}` tail, so a call to a variadic `&rest` function matches the single
%% `const std::vector<T>&` parameter its rendered signature declares.
xar_cpp_pack_args_loop(Vals, K, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(al_cons(("{" ++ string_join(Vals, ", ") ++ "}"), Acc));
        false -> xar_cpp_pack_args_loop(al_cdr(Vals), al_wrap((K - 1)), al_cons(al_car(Vals), Acc))
    end.

%% Pack a C++20 call's variadic tail, leaving the arguments untouched for fixed-arity callees and for
%% calls that supply fewer arguments than the callee's fixed parameters.
xar_cpp_pack_args(Vals, K) ->
    case ((K < 0) orelse (xar_proper_list_len(Vals) < K)) of
        true -> Vals;
        false -> xar_cpp_pack_args_loop(Vals, K, nil)
    end.

%% Render a call to a user-defined function, resolving the callee's prescanned parameter types (in
%% callee module scope) so bare ADT variant arguments and variadic `&rest` tails render against the
%% signature they target.
xar_cpp_render_user_call(Hn, Args, Env, Stbl) ->
    Fn = xar_cpp_env_lookup(Hn, Env, Stbl),
    Ptmap = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__cpp_fn_ptys", Stbl, nil)
    end,
    Entry = case (Ptmap =:= nil orelse Ptmap =:= []) of
        true -> nil;
        false ->
            Cm = xar_env_curmod(Env),
            case ((bytes_find_byte(Hn, 0, 47) < 0) andalso
                al_truthy(begin
                    Uq = xar_env_unqual(Env),
                    ((Uq =:= nil orelse Uq =:= []) orelse (not maps:is_key(string:lowercase(Hn), Uq)))
                end)) of
                true ->
                    Low = string:lowercase(Hn),
                    H1 = case (Cm =:= nil orelse Cm =:= []) of
                        true -> nil;
                        false -> maps:get((Cm ++ "/" ++ Low), Ptmap, nil)
                    end,
                    case (not (H1 =:= nil orelse H1 =:= [])) of
                        true -> H1;
                        false -> maps:get(Low, Ptmap, nil)
                    end;
                false ->
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, nil, Env, Stbl),
                    case (not (Tmod =:= nil orelse Tmod =:= [])) of
                        true -> maps:get((Tmod ++ "/" ++ string:lowercase(Mem)), Ptmap, nil);
                        false ->
                            Low_1 = string:lowercase(Hn),
                            H1_1 = case (Cm =:= nil orelse Cm =:= []) of
                                true -> nil;
                                false -> maps:get((Cm ++ "/" ++ Low_1), Ptmap, nil)
                            end,
                            case (not (H1_1 =:= nil orelse H1_1 =:= [])) of
                                true -> H1_1;
                                false -> maps:get(Low_1, Ptmap, nil)
                            end
                    end
            end
    end,
    Vals0 = case (Entry =:= nil orelse Entry =:= []) of
        true -> xar_cpp_render_expr_list(Args, Env, Stbl, nil);
        false ->
            TyEnv = xar_cpp_env_for_callee_mod(Env, al_at(Entry, 0), Stbl),
            xar_cpp_render_call_args(Args, al_at(Entry, 2), al_at(Entry, 1), Env, TyEnv, Stbl, nil)
    end,
    Vals = xar_cpp_pack_args(Vals0, xar_varfn_call_k(Hn, Env, Stbl, "cpp")),
    xar_fmt_delim((Fn ++ "("), ")", Vals, "  ", nil, 88).

%% Render an indexed lookup (`at`/`vec-ref`/`nth`), emitting compile-time `al_at_c<K>(c)` for non-negative integer literals (supporting `std::tuple`).
xar_cpp_render_index_call(FnDyn, CAst, IAst, Env, Stbl) ->
    Cs = xar_cpp_render_expr(CAst, Env, Stbl),
    case (is_number(IAst) andalso (IAst >= 0) andalso (IAst =< 64)) of
        true -> ("al_at_c<" ++ al_str(IAst) ++ ">(" ++ Cs ++ ")");
        false -> (FnDyn ++ "(" ++ Cs ++ ", " ++ xar_cpp_render_expr(IAst, Env, Stbl) ++ ")")
    end.

%% Render indexed access and primitive runtime calls before compound expressions.
% local
% -spec xar_cpp_render_primitive_call(any(), string(), any(), integer(), any(), any()) -> string().
xar_cpp_render_primitive_call(Expr, Hn, Args, N, Env, Stbl) ->
    xar_cge_m_cond(
        Hn,
        N,
        xar_cpp_m_call(Args, Env, Stbl),
        ((((Hn =:= "at") orelse (Hn =:= "char-code-at") orelse (Hn =:= "byte") orelse (Hn =:= "elt")) andalso
            (N =:= 2)))(xar_cpp_render_index_call("al_at", al_car(Args), al_car(al_cdr(Args)), Env, Stbl)),
        ("al_at_c<0>")(1, "char-code"),
        ("al_string_ref")(2, "string-ref"),
        (((Hn =:= "nth") andalso (N =:= 2)))(xar_cpp_render_index_call("al_nth", al_car(Args), al_car(al_cdr(Args)), Env, Stbl)),
        ((((Hn =:= "vec-ref") orelse
                (Hn =:= "pvec-ref") orelse
                (Hn =:= "xa-pvec-ref") orelse
                (Hn =:= "i64-vec-ref") orelse
                (Hn =:= "f64-vec-ref") orelse
                (Hn =:= "f32-vec-ref") orelse
                (Hn =:= "i32-vec-ref") orelse
                (Hn =:= "u8-vec-ref")) andalso
            (N =:= 2)))(xar_cpp_render_index_call("al_vec_ref", al_car(Args), al_car(al_cdr(Args)), Env, Stbl)),
        ("al_i64_vec_from_list")(1, "i64-vec-from-list"),
        ("al_f64_vec_from_list")(1, "f64-vec-from-list"),
        ("al_f32_vec_from_list")(1, "f32-vec-from-list"),
        ("al_i32_vec_from_list")(1, "i32-vec-from-list"),
        ("al_u8_vec_from_list")(1, "u8-vec-from-list"),
        ("al_vec_sum")(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
        ("al_i32_vec_make")(2, "i32-vec-make"),
        ("al_i64_vec_make")(2, "i64-vec-make"),
        ("al_f64_vec_make")(2, "f64-vec-make"),
        ("al_f32_vec_make")(2, "f32-vec-make"),
        ("al_u8_vec_make")(2, "u8-vec-make"),
        ("al_vec_make")(2, "vec-make"),
        ("al_vec_set")(3, "vec-set", "pvec-set", "i32-vec-set", "i64-vec-set", "f64-vec-set", "f32-vec-set", "u8-vec-set"),
        ("al_vec_push")(2, "vec-push", "pvec-push"),
        ("al_vec_dot")(2, "i32-vec-dot", "i64-vec-dot", "f64-vec-dot", "f32-vec-dot"),
        ("al_u8_vec_find")(3, "u8-vec-find"),
        ("al_get")(2, "map-get", "get"),
        ("al_map_get_or")(3, "map-get-or", "get-or"),
        ("al_map_fold")(3, "map-fold"),
        ("al_vec_get_or")(3, "vec-get-or", "pvec-get-or"),
        ("al_list_head_or")(2, "list-head-or"),
        ("al_has")(2, "map-has", "has"),
        ("al_put")(3, "map-put", "put"),
        ("al_del")(2, "map-del", "del"),
        ("al_map_keys")(1, "map-keys"),
        ("al_map_vals")(1, "map-vals"),
        ("al_sub")(3, "slice", "substring", "sub", "vec-slice"),
        ("al_len")(1, "string-length", "vec-len", "pvec-len", "xa-pvec-len", "map-len", "length", "slice-len", "bytes-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"),
        (xar_str_eq2(Hn, "string-append", "cat"))(begin
            Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            case (Vals =:= nil orelse Vals =:= []) of
                true -> "std::string{}";
                false -> case al_null(al_cdr(Vals)) of
                    true -> al_car(Vals);
                    false -> ("al_cat(" ++ string_join(Vals, ", ") ++ ")")
                end
            end
        end),
        ("al_str")(1, "str", "number-to-string", "symbol-to-string", "f64->str", "f64-to-str"),
        ("al_sym")(1, "string-to-symbol", "sym"),
        ("al_int")(1, "int", "string-to-number", "f64->int", "f64-to-int"),
        ("al_f64")(1, "f64", "int->f64", "int-to-f64"),
        ("al_is_pair")(1, "pairp"),
        ("al_is_vec")(1, "vecp", "pvecp", "i64-vecp", "f64-vecp", "f32-vecp", "i32-vecp", "u8-vecp"),
        ("al_is_sym")(1, "symbolp"),
        ("al_is_str")(1, "stringp"),
        ("al_is_int")(1, "numberp"),
        ("al_is_f64")(1, "f64p"),
        ("al_is_map")(1, "mapp"),
        ("al_is_list")(1, "listp"),
        ("al_is_future")(1, "futurep"),
        ("al_is_pid")(1, "pidp"),
        ("al_is_fn")(1, "fnp"),
        ("al_reverse")(1, "reverse"),
        (((Hn =:= "append") andalso (N >= 2)))(begin
            Vals_1 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            xar_render_helper_fold("al_append", al_cdr(Vals_1), al_car(Vals_1))
        end),
        ("al_sha256")(1, "sha256"),
        ("al_hmac_sha256")(2, "hmac-sha256"),
        ("al_member")(2, "member"),
        ("al_assoc")(2, "assoc"),
        ("al_format_sexp")(1, "format-sexp"),
        ("al_string_join")(2, "string-join"),
        ("al_string_downcase")(1, "string-downcase"),
        ("al_string_find")(3, "string-find"),
        ("al_string_eq_at")(3, "string-eq-at"),
        ("al_bytes_concat")(1, "bytes-concat"),
        ("al_bytes_byte")(1, "bytes-byte"),
        ("al_bytes_find_byte")(3, "bytes-find-byte"),
        ("al_bytes_skip_ws")(2, "bytes-skip-ws"),
        ("al_bytes_scan_atom")(2, "bytes-scan-atom"),
        ("al_bytes_u32_at")(2, "bytes-u32-at"),
        ("al_bytes_u32")(1, "bytes-u32"),
        ("al_bytes_u64")(1, "bytes-u64"),
        ("al_bytes_u16")(1, "bytes-u16"),
        ("al_bytes_i64")(1, "bytes-i64"),
        ("al_bytes_write_file")(2, "bytes-write-file"),
        ("al_bytes_read_file")(1, "bytes-read-file"),
        ("al_try")(1, "xa-try"),
        ("al_parse_lisp")(1, "parse-lisp"),
        ("al_try_parse_lisp")(1, "try-parse-lisp", "xa-std-parse-lisp-try"),
        ("al_read_file")(1, "read-file", "mmap-file"),
        ("al_jit_call")(true, "xa-jit-call"),
        ("al_write_file")(2, "write-file"),
        ("al_write_stdout")(1, "write-stdout"),
        ("al_write_stderr")(1, "write-stderr"),
        ("al_print_err")(1, "print-err"),
        ("al_sys_exec")(2, "sys-exec"),
        ("al_sys_time_ns")(0, "sys-time-ns"),
        ("al_sys_wall_seconds")(0, "sys-wall-seconds"),
        ("al_sys_stat")(1, "sys-stat"),
        ("al_sys_argv")(0, "sys-argv"),
        ("al_sys_env")(1, "sys-env"),
        ("al_sys_mkdir")(1, "sys-mkdir"),
        ("al_sys_unlink")(1, "sys-unlink"),
        ("al_sys_rmdir")(1, "sys-rmdir"),
        ("al_sys_exit")(1, "sys-exit"),
        ("al_sys_getpid")(0, "sys-getpid"),
        ("al_sys_sleep_ms")(1, "sys-sleep-ms"),
        ("al_self")(0, "self"),
        ("al_make_pid")(2, "make-pid"),
        ("al_spawn")(true, "spawn"),
        ("al_send")(2, "send"),
        ("al_recv")(0, "recv"),
        ("al_monitor")(1, "monitor"),
        ("al_node_listen")(true, "node-listen"),
        ("al_node_connect")(true, "node-connect"),
        ("al_node_send")(true, "node-send"),
        ("al_pmap")(2, "pmap", "pmap-vec"),
        ("al_pfold")(3, "pfold"),
        ("al_abs")(1, "abs"),
        ("al_min")(2, "min"),
        ("al_max")(2, "max"),
        ("al_sqrt")(1, "sqrt"),
        ("al_floor")(1, "floor"),
        ("al_ceil")(1, "ceil"),
        ("al_round")(1, "round"),
        ("al_print")(1, "print"),
        t(xar_cpp_render_compound_call(Expr, Hn, Args, N, Env, Stbl))
    ).

%% Render constructors and compound expressions, falling back to scoped user calls.
% local
% -spec xar_cpp_render_compound_call(any(), string(), any(), integer(), any(), any()) -> string().
xar_cpp_render_compound_call(Expr, Hn, Args, N, Env, Stbl) ->
    xar_cge_m_cond(
        Hn,
        N,
        xar_cpp_m_call(Args, Env, Stbl),
        ("al_cons")(2, "cons"),
        ("al_head")(1, "car"),
        ("al_tail")(1, "cdr"),
        (("al_head(al_tail(")("))"))(1, "cadr"),
        (("al_tail(al_tail(")("))"))(1, "cddr"),
        (("al_head(al_head(")("))"))(1, "caar"),
        (("al_tail(al_head(")("))"))(1, "cdar"),
        (("al_head(al_tail(al_tail(")(")))"))(1, "caddr"),
        (((Hn =:= "list") andalso (N =:= 0)))("nullptr"),
        ((Hn =:= "list"))(begin
            De = xar_t18b_cpp_dyn_list_elem(Args, Env, Stbl),
            case (not (De =:= nil orelse De =:= [])) of
                true ->
                    xar_fmt_delim(
                        ("std::vector<" ++ De ++ ">{"),
                        "}",
                        xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                        "  ",
                        true,
                        88
                    );
                false -> xar_fmt_delim("al_list(", ")", xar_cpp_render_expr_list(Args, Env, Stbl, nil), "  ", nil, 88)
            end
        end),
        (((Hn =:= "vec") orelse (Hn =:= "pvec")))(begin
            De_1 = xar_t18b_cpp_dyn_list_elem(Args, Env, Stbl),
            xar_fmt_delim(
                ("std::vector<" ++ case (De_1 =:= nil orelse De_1 =:= []) of
                    true -> "AlVal";
                    false -> De_1
                end ++ ">{"),
                "}",
                xar_cpp_render_expr_list(Args, Env, Stbl, nil),
                "  ",
                true,
                88
            )
        end),
        (((Hn =:= "make-map") andalso (N =:= 0)))("AlMap{}"),
        ((Hn =:= "map"))(xar_cpp_render_map_expr(Args, Env, Stbl)),
        (((Hn =:= "funcall") andalso (N >= 1)))(begin
            F = xar_cpp_wrap_recv(xar_cpp_render_expr(al_car(Args), Env, Stbl)),
            Vals0 = xar_cpp_render_expr_list(al_cdr(Args), Env, Stbl, nil),
            RestVals = xar_cpp_pack_args(Vals0, xar_lamvar_call_k(al_car(Args), Stbl)),
            (F ++ "(" ++ string_join(RestVals, ", ") ++ ")")
        end),
        (((Hn =:= "apply") andalso (N =:= 2)))(case (is_atom(al_car(Args)) andalso
            (al_str(al_car(Args)) =:= "vec") andalso
            al_null(maps:get("vec", xar_env_rmap(Env), nil))) of
            true -> ("al_vec_from_list(" ++ xar_cpp_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")");
            false -> ("al_apply(" ++ xar_cpp_render_expr(al_car(Args), Env, Stbl) ++ ", " ++ xar_cpp_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")")
        end),
        (((Hn =:= "future") andalso (N >= 1)))(begin
            Cap = xar_cpp_cap_val(Stbl),
            StblIn = al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_cur_ret_ty", nil),
            Bstr = xar_cpp_render_stmts(Args, "ret", 1, Env, StblIn, nil, nil),
            ("al_future(" ++ Cap ++ "() -> AlVal {\n" ++ Bstr ++ "})")
        end),
        ("al_force")(1, "force"),
        ((Hn =:= "values"))(begin
            Vals = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            case (Vals =:= nil orelse Vals =:= []) of
                true -> "nullptr";
                false -> case al_null(al_cdr(Vals)) of
                    true -> al_car(Vals);
                    false -> ("al_values(" ++ string_join(Vals, ", ") ++ ")")
                end
            end
        end),
        ((Hn =:= "lambda"))(case (is_list(Args) andalso Args =/= []) of
            true -> xar_cpp_render_lambda_expr(al_car(Args), al_cdr(Args), Env, Stbl);
            false -> xar_cpp_render_lambda_expr(nil, nil, Env, Stbl)
        end),
        ((Hn =:= "catch-return"))(begin
            Cap_1 = xar_cpp_cap_ref(Stbl),
            StblIn_1 = al_put(xar_cpp_stbl_in_fn(Stbl), "__cpp_cur_ret_ty", nil),
            Bstr_1 = xar_cpp_render_stmts(
                case (Args =:= nil orelse Args =:= []) of
                    true -> [nil];
                    false -> Args
                end,
                "ret",
                1,
                Env,
                StblIn_1,
                nil,
                nil
            ),
            ("al_catch_return(" ++ Cap_1 ++ "() -> AlVal {\n" ++ Bstr_1 ++ "})")
        end),
        ((Hn =:= "return-val"))(("al_return_val(" ++ case (Args =:= nil orelse Args =:= []) of
            true -> "nullptr";
            false -> xar_cpp_render_expr(al_car(Args), Env, Stbl)
        end ++ ")")),
        ((Hn =:= "error"))(begin
            Vals_1 = xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            ("al_error(" ++ al_list_head_or(Vals_1, "\"error\"") ++ ")")
        end),
        (((Hn =:= "let") orelse
            (Hn =:= "par-let") orelse
            (Hn =:= "let*") orelse
            (Hn =:= "mv-let") orelse
            (Hn =:= "bind") orelse
            (Hn =:= "progn") orelse
            (Hn =:= "with-arena") orelse
            (Hn =:= "cond") orelse
            (Hn =:= "case") orelse
            (Hn =:= "match") orelse
            (Hn =:= "recv-match") orelse
            (Hn =:= "setq") orelse
            (Hn =:= "while")))(case ((Hn =:= "setq") andalso
            (not ((xar_proper_list_len(Args) =:= 2) andalso is_atom(al_car(Args))))) of
            true -> "nullptr";
            false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))))) of
                true -> "nullptr";
                false -> case (((Hn =:= "let") orelse
                        (Hn =:= "par-let") orelse
                        (Hn =:= "let*") orelse
                        (Hn =:= "case") orelse
                        (Hn =:= "match") orelse
                        (Hn =:= "recv-match") orelse
                        (Hn =:= "while")) andalso
                    (not (is_list(Args) andalso Args =/= []))) of
                    true -> "nullptr";
                    false -> xar_cpp_render_iife(Expr, Env, Stbl)
                end
            end
        end),
        (xar_t21a_call_p(Hn, Env, Stbl))(xar_t21a_cpp_call(Hn, Args, Env, Stbl)),
        (xar_adt_ctor_head_p(Hn, Env, Stbl))(xar_cpp_render_adt_lit(Hn, Args, Env, Stbl)),
        t(
            begin
                AccHit = case (N =:= 1) of
                    true -> xar_cpp_try_struct_acc(Hn, al_car(Args), Env, Stbl);
                    false -> nil
                end,
                case (not (AccHit =:= nil orelse AccHit =:= [])) of
                    true -> AccHit;
                    false ->
                        PredHit = case (N =:= 1) of
                            true -> xar_cpp_try_type_pred(Hn, al_car(Args), Env, Stbl);
                            false -> nil
                        end,
                        case (not (PredHit =:= nil orelse PredHit =:= [])) of
                            true -> PredHit;
                            false -> xar_cpp_render_user_call(Hn, Args, Env, Stbl)
                        end
                end
            end
        )
    ).

%% Resolve shadowed calls, quotation, and operators before dispatching other C++20 calls.
xar_cpp_render_builtin_expr(Expr, Env, Stbl) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    xar_cge_m_cond(
        Hn,
        N,
        xar_cpp_m_call(Args, Env, Stbl),
        ((Hn =:= "__xar_t15_call"))(xar_t15_cpp_render_call(Args, Env, Stbl)),
        ((Hn =:= "__xar_t18b_dyn_pack"))(xar_t18b_cpp_dyn_pack(Args, Env, Stbl)),
        ((Hn =:= "__xar_t18b_dyn_call"))(xar_t18b_cpp_dyn_call(Args, Env, Stbl)),
        ((Hn =:= "__xar_t21_vecop"))(xar_t21_render_cpp(Args, Env, Stbl)),
        (((not al_truthy(xar_cpp_special_head_p(Hn))) andalso
            (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))))(xar_cpp_render_user_call(Hn, Args, Env, Stbl)),
        (xar_fpx_builtin_p(Hn))(xar_cpp_m_call((xar_fpx_helper(Hn, N, "cpp") ++ "("), ")", Args, Env, Stbl)),
        ((Hn =:= "quote"))(case (is_list(Args) andalso Args =/= []) of
            true -> xar_cpp_render_quote(al_car(Args));
            false -> "nullptr"
        end),
        ((Hn =:= "quasiquote"))(case (is_list(Args) andalso Args =/= []) of
            true -> ("al_quasiquote(" ++ xar_cpp_render_qq(al_car(Args), Env, Stbl, 1) ++ ")");
            false -> "nullptr"
        end),
        ("al_unquote")(1, "unquote"),
        ("al_unquote_splice")(1, "unquote-splicing"),
        ((Hn =:= "->>"))(xar_cpp_render_expr(xar_desugar_thread(Args, Env), Env, Stbl)),
        ((Hn =:= "__xa_vec_lit"))(xar_fmt_delim(
            "std::vector<AlVal>{",
            "}",
            xar_cpp_render_expr_list(Args, Env, Stbl, nil),
            "  ",
            true,
            88
        )),
        (xar_str_eq2(Hn, "and", "or"))(xar_cpp_render_andor(Hn, Args, Env, Stbl)),
        ("al_eq")(2, "eq"),
        ("al_equal")(2, "equal"),
        (case al_truthy(xar_str_eq2(Hn, "fxnot", "bit-not")) of true -> (N =:= 1); false -> nil end)(("(~" ++ xar_cpp_wrap_recv(xar_cpp_render_expr(al_car(Args), Env, Stbl)) ++ ")")),
        (xar_cpp_infix_op(Hn))(xar_cpp_render_infix(Hn, Args, Env, Stbl)),
        (((Hn =:= "not") andalso (N =:= 1)))(xar_cpp_render_cond(Expr, Env, Stbl)),
        (((Hn =:= "null") andalso (N =:= 1)))(begin
            Arg = al_car(Args),
            (case al_truthy(xar_cpp_expr_is_list_p(Arg, Env, Stbl)) of
            true -> "al_list_empty(";
            false -> "al_is_null("
        end ++ xar_cpp_render_expr(Arg, Env, Stbl) ++ ")")
        end),
        (((Hn =:= "if") andalso (N >= 2)))(begin
            ATh = al_car(al_cdr(Args)),
            AEl = case (N >= 3) of
                true -> al_car(al_cdr(al_cdr(Args)));
                false -> nil
            end,
            C = xar_cpp_render_cond(al_car(Args), Env, Stbl),
            Th = xar_cpp_render_expr(ATh, Env, Stbl),
            El = case (N >= 3) of
                true -> xar_cpp_render_expr(AEl, Env, Stbl);
                false -> "nullptr"
            end,
            case (al_truthy(xar_str_contains_p(C, "\n")) orelse
                al_truthy(xar_str_contains_p(Th, "\n")) orelse
                al_truthy(xar_str_contains_p(El, "\n")) orelse
                al_truthy(xar_cpp_compound_form_p(ATh)) orelse
                al_truthy(xar_cpp_compound_form_p(AEl))) of
                true -> xar_cpp_render_iife(Expr, Env, Stbl);
                false -> case ((N >= 3) andalso al_truthy(xar_cpp_ternary_same_kind_p(ATh, AEl, Env, Stbl))) of
                    true -> ("(" ++ C ++ " ? " ++ Th ++ " : " ++ El ++ ")");
                    false -> Cap = xar_cpp_cap_ref(Stbl),
                    ("al_if(" ++ C ++ ", " ++ Cap ++ "() { return " ++ Th ++ "; }, " ++ Cap ++ "() { return " ++ El ++ "; })")
                end
            end
        end),
        t(xar_cpp_render_primitive_call(Expr, Hn, Args, N, Env, Stbl))
    ).

%% Render any Alien expression in value position to a C++20 expression string.
xar_cpp_render_expr(Expr, Env, Stbl) ->
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, "cpp");
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "nullptr";
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) of
                true -> "true";
                false -> case is_number(Expr) of
                    true -> xar_cpp_int_lit(Expr);
                    false -> case is_float(Expr) of
                        true -> xar_cpp_f64_lit(Expr);
                        false -> case is_list(Expr) of
                            true -> xar_cpp_escape_str(Expr);
                            false -> case is_atom(Expr) of
                                true -> Raw = al_str(Expr),
                                case (al_truthy(xar_cpp_keyword_sym_p(Raw)) andalso al_null(maps:get(Raw, xar_env_rmap(Env), nil))) of
                                    true -> ("al_sym(" ++ xar_cpp_escape_str(Raw) ++ ")");
                                    false -> case (al_null(maps:get(Raw, xar_env_rmap(Env), nil)) andalso
                                        al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl))) of
                                        true -> xar_cpp_render_adt_lit(Raw, nil, Env, Stbl);
                                        false -> xar_cpp_env_lookup(Raw, Env, Stbl)
                                    end
                                end;
                                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                                    true -> xar_fmt_delim(
                                        "std::vector<AlVal>{",
                                        "}",
                                        xar_cpp_render_expr_list(xar_vec_to_list(Expr), Env, Stbl, nil),
                                        "  ",
                                        true,
                                        88
                                    );
                                    false -> case (is_list(Expr) andalso Expr =/= []) of
                                        true -> Hd = al_car(Expr),
                                        case is_atom(Hd) of
                                            true -> xar_cpp_render_builtin_expr(Expr, Env, Stbl);
                                            false ->
                                                F = xar_cpp_wrap_recv(xar_cpp_render_expr(Hd, Env, Stbl)),
                                                Vals = xar_cpp_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                                (F ++ "(" ++ string_join(Vals, ", ") ++ ")")
                                        end;
                                        false -> xar_cpp_escape_str(format_sexp(Expr))
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Compile a fixed-length `(list ...)` match pattern into nested C++20 `al_is_pair`/`al_head`/`al_tail` checks.
xar_cpp_pat_list(Pats, Scrut, Env, Stbl) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> ("al_is_null(" ++ Scrut ++ ")");
        false ->
            C0 = xar_cpp_pat_cond(al_car(Pats), ("al_head(" ++ Scrut ++ ")"), Env, Stbl),
            C1 = xar_cpp_pat_list(al_cdr(Pats), ("al_tail(" ++ Scrut ++ ")"), Env, Stbl),
            Parts = case (C0 =:= "true") of
                true -> [("al_is_pair(" ++ Scrut ++ ")"), C1];
                false -> [("al_is_pair(" ++ Scrut ++ ")"), C0, C1]
            end,
            xar_fmt_bin_chain(Parts, "&&", "  ", 92)
    end.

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

al_future(Thunk) ->
    Ref = make_ref(),
    Parent = self(),
    spawn(fun() -> Parent ! {Ref, Thunk()} end),
    {al_future, Ref}.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

