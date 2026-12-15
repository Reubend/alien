% [Alien pure view (erlang) | 146 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_erl_kw/0, xar_erl_bifs/0, xar_erl_helper_names/0, xar_erl_is_lower/1, xar_erl_is_upper/1, xar_erl_is_digit/1, xar_erl_low_cc/1, xar_erl_hex_esc/1, xar_erl_escape_quoted_loop/6, xar_erl_escape_str/1, xar_erl_escape_atom_q/1, xar_erl_bare_atom_chars_p/3, xar_erl_bare_atom_p/2, xar_fnv1a_loop/4, xar_hash_hex8/1, xar_erl_atom_utf8_len/4, xar_erl_atom_utf8_cut/5, xar_erl_cap_atom/2, xar_erl_atom_lit/2, xar_erl_san_atom_loop/4, xar_erl_fix_atom_head/2, xar_erl_san_atom_base/2, xar_erl_mod_segs_loop/3, xar_erl_mod_atom/2, xar_erl_mangle_bases_and_map/4, xar_erl_mangle_assign2/8, xar_erl_mark_bifs/2, xar_erl_collect_all_udefs/2, xar_erl_build_mangle/2, xar_erl_atom_ident/2, xar_erl_var_loop/5, xar_erl_var_base/1, xar_erl_env_make/8, xar_erl_env_rmap/1, xar_erl_env_used/1, xar_erl_env_kw/1, xar_erl_env_curmod/1, xar_erl_env_aliases/1, xar_erl_env_unqual/1, xar_erl_env_funs/1, xar_erl_env_vars/1, xar_erl_env_with_used/2, xar_erl_env_with_mod/4, xar_erl_alloc_var/2, xar_erl_fresh_tmp/2, xar_erl_find_char_loop/4, xar_erl_fix_float_str/1, xar_erl_f64_lit/1, xar_erl_annotate_line/1, xar_erl_detect_single_mod_loop/2, xar_erl_single_mod/1, xar_erl_is_single_mod_p/2, xar_erl_flat_fn_name/4, xar_erl_count_params_loop/3, xar_fn_fixed_arity/3, xar_erl_bind_params_ex/8, xar_erl_render_type_list/5, xar_erl_resolve_type_atom/3, xar_erl_tvar_name/1, xar_erl_render_type/4, xar_erl_collect_funs_loop/9, xar_erl_add_seen_list/2, xar_erl_resolve_call_target/3, xar_erl_lookup_fun_entry/3, xar_erl_lookup_var_macro/3, xar_erl_pack_var_args/3, xar_erl_pack_rest_args/2, xar_erl_lookup_var_def/2, xar_erl_adt_tag/2, xar_erl_struct_rec_name/3, xar_erl_quote_list/3, xar_erl_render_quote/2, xar_erl_qq_list_has_splice_p/1, xar_erl_qq_plain_list/5, xar_erl_qq_splice_parts/5, xar_erl_render_qq_depth/4, xar_erl_render_qq/3, xar_erl_static_bool_p/2, xar_erl_all_static_bool_p/2, xar_erl_guard_args_safe_in_p/3, xar_erl_guard_safe_in_p/3, xar_erl_guard_safe_p/2, xar_erl_cond_list/4, xar_erl_cond/3, xar_erl_guard_expr_list/4, xar_erl_guard_expr/3, xar_erl_pat_expand_list/2, xar_erl_pat_expand_list_alts/4, xar_erl_expand_or_list/2, xar_erl_expand_or_pat/1, xar_erl_prepend_head/3, xar_erl_pat_list/6, xar_erl_pat_struct_fields/8, xar_erl_render_pat/5, xar_erl_expr_list/4, xar_erl_fold_bin/3, xar_erl_fold_cmp/3, xar_erl_infix_op/1, xar_erl_cmp_op/1, xar_erl_render_seq_items/5, xar_erl_render_body/5, xar_erl_let_prep/6, xar_erl_render_let/7, xar_erl_letstar_loop/5, xar_erl_render_letstar/6, xar_erl_bind_vars_loop/3, xar_erl_render_mvlet/7, xar_erl_fmt_branch/4, xar_erl_render_if/6, xar_erl_render_cond_loop/4, xar_erl_fmt_delim/5, xar_erl_render_andor/5, xar_erl_case_guard_list/4, xar_erl_render_case_clauses/6, xar_erl_render_case/5, xar_erl_pat_is_wild_p/4, xar_erl_render_match_alts/10, xar_erl_render_match_clauses/7, xar_erl_render_match_on_var/6, xar_erl_render_match/5, xar_erl_find_wild_clause/4, xar_erl_render_recv_alts/10, xar_erl_render_recv_clauses/7, xar_erl_render_recv_match/4, xar_erl_map_pairs/2, xar_erl_render_spawn/3, xar_erl_expr/5, xar_erl_call_expr/5, xar_erl_render_asserts/5]).

%% Erlang reserved keywords (OTP 27+, including maybe/else)
% -spec xar_erl_kw() -> map().
xar_erl_kw() ->
    xar_list_to_set(
        [
            "after",
            "and",
            "andalso",
            "band",
            "begin",
            "bnot",
            "bor",
            "bsl",
            "bsr",
            "bxor",
            "case",
            "catch",
            "cond",
            "div",
            "end",
            "fun",
            "if",
            "let",
            "not",
            "of",
            "or",
            "orelse",
            "receive",
            "rem",
            "try",
            "when",
            "xor",
            "maybe",
            "else"
        ]
    ).

%% Auto-imported Erlang BIFs that user-defined top-level functions must not shadow
xar_erl_bifs() ->
    xar_list_to_set(
        [
            "abs",
            "apply",
            "atom_to_binary",
            "atom_to_list",
            "binary_part",
            "binary_to_atom",
            "binary_to_existing_atom",
            "binary_to_float",
            "binary_to_integer",
            "binary_to_list",
            "binary_to_term",
            "bit_size",
            "bitstring_to_list",
            "byte_size",
            "ceil",
            "date",
            "demonitor",
            "element",
            "erase",
            "error",
            "exit",
            "float",
            "float_to_binary",
            "float_to_list",
            "floor",
            "garbage_collect",
            "get",
            "get_keys",
            "group_leader",
            "halt",
            "hd",
            "integer_to_binary",
            "integer_to_list",
            "iolist_size",
            "iolist_to_binary",
            "is_alive",
            "is_atom",
            "is_binary",
            "is_bitstring",
            "is_boolean",
            "is_float",
            "is_function",
            "is_integer",
            "is_list",
            "is_map",
            "is_map_key",
            "is_number",
            "is_pid",
            "is_port",
            "is_process_alive",
            "is_record",
            "is_reference",
            "is_tuple",
            "length",
            "link",
            "list_to_atom",
            "list_to_binary",
            "list_to_bitstring",
            "list_to_existing_atom",
            "list_to_float",
            "list_to_integer",
            "list_to_pid",
            "list_to_port",
            "list_to_ref",
            "list_to_tuple",
            "make_ref",
            "map_get",
            "map_size",
            "max",
            "min",
            "monitor",
            "monitor_node",
            "node",
            "nodes",
            "now",
            "open_port",
            "pid_to_list",
            "port_close",
            "port_command",
            "port_connect",
            "port_control",
            "pre_loaded",
            "process_flag",
            "process_info",
            "processes",
            "purge_module",
            "put",
            "register",
            "registered",
            "round",
            "self",
            "setelement",
            "size",
            "spawn",
            "spawn_link",
            "spawn_monitor",
            "spawn_opt",
            "split_binary",
            "statistics",
            "term_to_binary",
            "throw",
            "time",
            "tl",
            "trunc",
            "tuple_size",
            "tuple_to_list",
            "unlink",
            "unregister",
            "whereis"
        ]
    ).

%% Reserved helper names emitted by this renderer
xar_erl_helper_names() ->
    [
        "al_truthy",
        "al_assert",
        "al_div",
        "al_mod",
        "al_wrap",
        "al_equal",
        "al_eq",
        "al_vec",
        "al_at",
        "al_map_get_or",
        "al_map_fold",
        "al_vec_get_or",
        "al_list_head_or",
        "al_try_parse_lisp",
        "al_put",
        "al_len",
        "al_sub",
        "al_nth",
        "al_cons",
        "al_car",
        "al_cdr",
        "al_str",
        "al_int",
        "al_f64",
        "al_f64_trunc",
        "al_sym",
        "al_vec_sum",
        "al_apply",
        "al_future",
        "al_force",
        "al_try",
        "al_while",
        "al_pairp",
        "al_null",
        "al_vecp",
        "al_futurep",
        "al_toplevel"
    ].

%% Check whether an ASCII byte is a lowercase letter `a`..`z` for Erlang atom/variable classification.
xar_erl_is_lower(Cc) ->
    ((Cc >= 97) andalso (Cc =< 122)).

%% Check whether an ASCII byte is an uppercase letter `A`..`Z` for Erlang variable classification.
xar_erl_is_upper(Cc) ->
    ((Cc >= 65) andalso (Cc =< 90)).

%% Check whether an ASCII byte is an ASCII digit `0`..`9`.
xar_erl_is_digit(Cc) ->
    ((Cc >= 48) andalso (Cc =< 57)).

%% Lowercase an ASCII uppercase byte and return it as a 1-byte string for Erlang atom sanitization.
xar_erl_low_cc(Cc) ->
    case al_truthy(xar_erl_is_upper(Cc)) of
        true -> bytes_byte(al_wrap((Cc + 32)));
        false -> bytes_byte(Cc)
    end.

%% Format a byte as an Erlang `\x{NN}` escape for control characters or non-UTF-8 raw bytes.
xar_erl_hex_esc(Cc) ->
    ("\\x{" ++ xar_hex_nibble(((Cc bsr 4) band 15)) ++ xar_hex_nibble((Cc band 15)) ++ "}").

%% Valid Erlang string / single-quoted atom escaper (handles UTF-8 and raw bytes)
xar_erl_escape_quoted_loop(S, I, N, Qcc, Seg, Acc) ->
    case (I >= N) of
        true ->
            Acc2 = xar_cge_flush(S, Seg, I, Acc),
            Qstr = bytes_byte(Qcc),
            bytes_concat(al_cons(Qstr, lists:reverse(al_cons(Qstr, Acc2))));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= Qcc) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                true -> Acc2_1 = xar_cge_flush(S, Seg, I, Acc),
                Rep = case (Cc =:= 10) of
                    true -> "\\n";
                    false -> case (Cc =:= 13) of
                        true -> "\\r";
                        false -> case (Cc =:= 9) of
                            true -> "\\t";
                            false -> case (Cc =:= 92) of
                                true -> "\\\\";
                                false -> case (Cc =:= 34) of
                                    true -> "\\\"";
                                    false -> case (Cc =:= 39) of
                                        true -> "\\'";
                                        false -> xar_erl_hex_esc(Cc)
                                    end
                                end
                            end
                        end
                    end
                end,
                xar_erl_escape_quoted_loop(S, al_wrap((I + 1)), N, Qcc, al_wrap((I + 1)), al_cons(Rep, Acc2_1));
                false -> case (Cc >= 128) of
                    true -> K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_erl_escape_quoted_loop(S, al_wrap((I + K)), N, Qcc, Seg, Acc);
                        false ->
                            xar_erl_escape_quoted_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                Qcc,
                                al_wrap((I + 1)),
                                al_cons(xar_erl_hex_esc(Cc), xar_cge_flush(S, Seg, I, Acc))
                            )
                    end;
                    false -> xar_erl_escape_quoted_loop(S, al_wrap((I + 1)), N, Qcc, Seg, Acc)
                end
            end
    end.

%% Wrap a byte string as a double-quoted Erlang string literal with lossless UTF-8 and raw-byte escaping.
xar_erl_escape_str(S) ->
    xar_erl_escape_quoted_loop(S, 0, al_len(S), 34, 0, nil).

%% Wrap a raw symbol string as a single-quoted Erlang atom literal with lossless escaping.
xar_erl_escape_atom_q(S) ->
    xar_erl_escape_quoted_loop(S, 0, al_len(S), 39, 0, nil).

%% Check if raw string is a valid bare unquoted Erlang atom
xar_erl_bare_atom_chars_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Cc = al_at(S, I),
            case (al_truthy(xar_erl_is_lower(Cc)) orelse al_truthy(xar_erl_is_digit(Cc)) orelse (Cc =:= 95)) of
                true -> xar_erl_bare_atom_chars_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Check whether a raw string is a valid unquoted Erlang atom that does not collide with Erlang keywords.
xar_erl_bare_atom_p(S, Kw) ->
    N = al_len(S),
    case (N > 0) of
        true ->
            case al_truthy(xar_erl_is_lower(al_at(S, 0))) of
                true ->
                    case al_truthy(xar_erl_bare_atom_chars_p(S, 1, N)) of
                        true ->
                            (not maps:is_key(S, Kw));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Compute a deterministic 32-bit FNV-1a hash of byte string `s` using 61-bit fixnum arithmetic.
xar_fnv1a_loop(S, I, N, H) ->
    case (I >= N) of
        true -> H;
        false -> xar_fnv1a_loop(S, al_wrap((I + 1)), N, (al_wrap(((H bxor al_at(S, I)) * 16777619)) band 4294967295))
    end.

%% Format a 32-bit FNV-1a hash as 8 lowercase hexadecimal digits for deterministic long-atom suffixes.
xar_hash_hex8(S) ->
    H = xar_fnv1a_loop(S, 0, al_len(S), 2166136261),
    (xar_hex_nibble(((H bsr 28) band 15)) ++ xar_hex_nibble(((H bsr 24) band 15)) ++ xar_hex_nibble(((H bsr 20) band 15)) ++ xar_hex_nibble(((H bsr 16) band 15)) ++ xar_hex_nibble(((H bsr 12) band 15)) ++ xar_hex_nibble(((H bsr 8) band 15)) ++ xar_hex_nibble(((H bsr 4) band 15)) ++ xar_hex_nibble((H band 15))).

%% Measure the BEAM UTF-8 byte length of an escaped Erlang atom (valid UTF-8 sequences keep their
%% byte length; ill-formed bytes `>= 128` escape to `\x{XX}` which occupies 2 UTF-8 bytes in BEAM).
xar_erl_atom_utf8_len(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true -> xar_erl_atom_utf8_len(S, al_wrap((I + 1)), N, al_wrap((Acc + 1)));
                false ->
                    K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_erl_atom_utf8_len(S, al_wrap((I + K)), N, al_wrap((Acc + K)));
                        false -> xar_erl_atom_utf8_len(S, al_wrap((I + 1)), N, al_wrap((Acc + 2)))
                    end
            end
    end.

%% Find the largest raw byte prefix offset of `s` whose BEAM UTF-8 atom length does not exceed `lim`,
%% never splitting a valid multi-byte UTF-8 sequence.
xar_erl_atom_utf8_cut(S, I, N, Lim, Acc) ->
    case (I >= N) of
        true -> I;
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case (al_wrap((Acc + 1)) > Lim) of
                        true -> I;
                        false -> xar_erl_atom_utf8_cut(S, al_wrap((I + 1)), N, Lim, al_wrap((Acc + 1)))
                    end;
                false ->
                    K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> case (al_wrap((Acc + K)) > Lim) of
                            true -> I;
                            false -> xar_erl_atom_utf8_cut(S, al_wrap((I + K)), N, Lim, al_wrap((Acc + K)))
                        end;
                        false -> case (al_wrap((Acc + 2)) > Lim) of
                            true -> I;
                            false -> xar_erl_atom_utf8_cut(S, al_wrap((I + 1)), N, Lim, al_wrap((Acc + 2)))
                        end
                    end
            end
    end.

%% Cap an Erlang atom or identifier string to `max-len` BEAM UTF-8 bytes (below BEAM's 255-byte hard
%% limit) by keeping a sequence-safe prefix plus a deterministic `_h<8hex>` suffix.
xar_erl_cap_atom(S, MaxLen) ->
    N = al_len(S),
    case (xar_erl_atom_utf8_len(S, 0, N, 0) =< MaxLen) of
        true -> S;
        false ->
            Cut = xar_erl_atom_utf8_cut(S, 0, N, al_wrap((MaxLen - 10)), 0),
            (al_sub(S, 0, Cut) ++ "_h" ++ xar_hash_hex8(S))
    end.

%% Render an Alien symbol as a bare Erlang atom when valid, or a single-quoted Erlang atom otherwise,
%% capping BEAM UTF-8 atom length safely below BEAM's 255-byte limit.
xar_erl_atom_lit(Raw, Kw) ->
    R = xar_erl_cap_atom(xar_t18_erl_symbol_spelling(Raw), 240),
    case al_truthy(xar_erl_bare_atom_p(R, Kw)) of
        true -> R;
        false -> xar_erl_escape_atom_q(R)
    end.

%% Sanitize raw Alien identifier to lowercase unquoted Erlang atom base
xar_erl_san_atom_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                true -> xar_erl_san_atom_loop(S, al_wrap((I + 2)), N, al_cons("_to_", Acc));
                false -> case (Cc =:= 45) of
                    true -> xar_erl_san_atom_loop(S, al_wrap((I + 1)), N, al_cons("_", Acc));
                    false -> case (al_truthy(xar_erl_is_lower(Cc)) orelse al_truthy(xar_erl_is_digit(Cc)) orelse (Cc =:= 95)) of
                        true -> xar_erl_san_atom_loop(S, al_wrap((I + 1)), N, al_cons(bytes_byte(Cc), Acc));
                        false -> case al_truthy(xar_erl_is_upper(Cc)) of
                            true -> xar_erl_san_atom_loop(S, al_wrap((I + 1)), N, al_cons(xar_erl_low_cc(Cc), Acc));
                            false -> Tok = xar_san_special(Cc, nil, (not (Acc =:= nil orelse Acc =:= []))),
                            xar_erl_san_atom_loop(S, al_wrap((I + 1)), N, al_cons(Tok, Acc))
                        end
                    end
                end
            end
    end.

%% Ensure a sanitized Erlang atom starts with a lowercase letter (prefixing `a_`), stays safely below
%% BEAM's 255-char atom cap, and avoids Erlang keywords by appending `_`.
xar_erl_fix_atom_head(S, Kw) ->
    S1 = case (al_len(S) =:= 0) of
        true -> "a_sym";
        false -> S
    end,
    C0 = al_at(S1, 0),
    S2 = case al_truthy(xar_erl_is_lower(C0)) of
        true -> S1;
        false -> ("a_" ++ S1)
    end,
    S3 = xar_erl_cap_atom(S2, 220),
    case maps:is_key(S3, Kw) of
        true -> (S3 ++ "_");
        false -> S3
    end.

%% Compute the base lowercase unquoted Erlang atom name for an Alien identifier, mapping `_` to `a_wild`.
xar_erl_san_atom_base(Raw, Kw) ->
    case (Raw =:= "_") of
        true -> "a_wild";
        false -> xar_erl_fix_atom_head(xar_erl_san_atom_loop(Raw, 0, al_len(Raw), nil), Kw)
    end.

%% Sanitize and `_`-join dot-separated module path segments into a single lowercase Erlang atom.
xar_erl_mod_segs_loop(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> xar_erl_fix_atom_head(string_join(lists:reverse(Acc), "_"), Kw);
        false -> xar_erl_mod_segs_loop(al_cdr(Segs), Kw, al_cons(xar_erl_san_atom_base(al_car(Segs), Kw), Acc))
    end.

%% Convert a dotted Alien module name into a valid unquoted Erlang module atom.
xar_erl_mod_atom(Mraw, Kw) ->
    Segs = xar_split_dot_loop(Mraw, 0, al_len(Mraw), 0, nil),
    xar_erl_mod_segs_loop(Segs, Kw, nil).

%% Precompute base Erlang atom identifiers and a raw-to-base map in one pass so collision assignment avoids re-sanitizing symbols.
xar_erl_mangle_bases_and_map(Names, Kw, Bases, Bmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Bases, Bmap};
        false ->
            Raw = al_car(Names),
            B = xar_erl_san_atom_base(Raw, Kw),
            xar_erl_mangle_bases_and_map(al_cdr(Names), Kw, al_put(Bases, B, true), al_put(Bmap, Raw, B))
    end.

%% Assign unique Erlang atom identifiers across all symbols while populating the `scache` memo table.
xar_erl_mangle_assign2(Names, Kw, Bases, Bmap, Taken, Ov, Scache, Udefs) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Taken, Ov, Scache};
        false ->
            Raw = al_car(Names),
            B = maps:get(Raw, Bmap, nil),
            Hit = maps:get(B, Taken, nil),
            BifOk = ((Hit =:= bif) andalso al_null(maps:get(Raw, Udefs, nil))),
            case ((Raw =:= "_") orelse (Hit =:= nil orelse Hit =:= []) orelse al_truthy(BifOk)) of
                true ->
                    xar_erl_mangle_assign2(
                        al_cdr(Names),
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, B, Raw),
                        Ov,
                        al_put(Scache, Raw, B),
                        Udefs
                    );
                false ->
                    Cand = xar_mangle_fresh(B, 2, Taken, Bases),
                    xar_erl_mangle_assign2(
                        al_cdr(Names),
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, Cand, Raw),
                        al_put(Ov, ("mg: " ++ Raw), Cand),
                        al_put(Scache, Raw, Cand),
                        Udefs
                    )
            end
    end.

%% Seed the Erlang mangling table with auto-imported BIF names marked `'bif` so only user-defined functions of the same name get suffixed.
xar_erl_mark_bifs(Ks, Taken) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Taken;
        false -> xar_erl_mark_bifs(al_cdr(Ks), al_put(Taken, al_car(Ks), bif))
    end.

%% Collect user-defined function, macro, and `defvar` names across top-level and module forms to protect Erlang BIFs and helpers.
xar_erl_collect_all_udefs(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_erl_collect_all_udefs(Rest, Acc);
                false -> case (((al_car(F) =:= def) orelse
                        (al_car(F) =:= defun) orelse
                        (al_car(F) =:= 'def-') orelse
                        (al_car(F) =:= 'defun-local')) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_erl_collect_all_udefs(Rest, al_put(Acc, Fraw, true));
                    false -> case (((al_car(F) =:= defmacro) orelse (al_car(F) =:= defvar)) andalso
                        al_pairp(al_cdr(F)) andalso
                        is_atom(al_car(al_cdr(F)))) of
                        true -> xar_erl_collect_all_udefs(Rest, al_put(Acc, al_str(al_car(al_cdr(F))), true));
                        false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                            true -> xar_erl_collect_all_udefs(xar_append_fast(al_cdr(al_cdr(F)), Rest), Acc);
                            false -> xar_erl_collect_all_udefs(Rest, Acc)
                        end
                    end
                end
            end
    end.

%% Build the per-program Erlang keyword, `scache`, and injective atom mangling map preventing symbol, BIF, and `al_*` helper collisions.
xar_erl_build_mangle(Forms, Stbl) ->
    Kw00 = al_put(xar_erl_kw(), "qm-on", true),
    Kw0 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Names = xar_collect_syms(Forms, nil, #{}, nil),
    Udefs = xar_erl_collect_all_udefs(Forms, #{}),
    Bifs = xar_erl_bifs(),
    Taken0 = xar_erl_mark_bifs(maps:keys(Bifs), xar_list_to_set(xar_erl_helper_names())),
    {values, Bases, Bmap} = xar_erl_mangle_bases_and_map(Names, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_erl_mangle_assign2(Names, Kw0, Bases, Bmap, Taken0, #{}, #{}, Udefs),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw0, Ov)), scache, Scache).

%% Look up the injective mangled Erlang atom via `scache` fast path, `mg:` override, or base atom sanitization.
xar_erl_atom_ident(Raw, Kw) ->
    Sc = maps:get(scache, Kw, nil),
    Shit = case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false -> maps:get(Raw, Sc, nil)
    end,
    case (not (Shit =:= nil orelse Shit =:= [])) of
        true -> Shit;
        false ->
            Hit = maps:get(("mg: " ++ Raw), Kw, nil),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true -> Hit;
                false -> xar_erl_san_atom_base(Raw, Kw)
            end
    end.

%% Sanitize Alien variable name to valid Erlang variable ([A-Z_][A-Za-z0-9_]*)
xar_erl_var_loop(S, I, N, CapNext, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                true -> xar_erl_var_loop(S, al_wrap((I + 2)), N, true, al_cons("To", Acc));
                false -> case ((Cc =:= 45) orelse (Cc =:= 95)) of
                    true -> xar_erl_var_loop(S, al_wrap((I + 1)), N, true, Acc);
                    false -> case (al_truthy(xar_erl_is_lower(Cc)) orelse
                        al_truthy(xar_erl_is_upper(Cc)) orelse
                        al_truthy(xar_erl_is_digit(Cc))) of
                        true -> Ch = case (al_truthy(CapNext) andalso al_truthy(xar_erl_is_lower(Cc))) of
                            true -> xar_cap_cc(Cc);
                            false -> bytes_byte(Cc)
                        end,
                        xar_erl_var_loop(S, al_wrap((I + 1)), N, nil, al_cons(Ch, Acc));
                        false -> Tok = xar_san_special(Cc, true, (not (Acc =:= nil orelse Acc =:= []))),
                        xar_erl_var_loop(S, al_wrap((I + 1)), N, true, al_cons(Tok, Acc))
                    end
                end
            end
    end.

%% Convert an Alien variable name into a valid Erlang variable base matching `[A-Z_][A-Za-z0-9_]*`,
%% capping length safely below BEAM's 255-char limit.
xar_erl_var_base(Raw) ->
    Res = case (Raw =:= "_") of
        true -> "_";
        false -> case (al_len(Raw) =:= 0) of
            true -> "V";
            false -> case (al_at(Raw, 0) =:= 95) of
                true -> Rest = xar_erl_var_loop(Raw, 1, al_len(Raw), true, nil),
                case (al_len(Rest) =:= 0) of
                    true -> "_V";
                    false -> ("_" ++ Rest)
                end;
                false -> B = xar_erl_var_loop(Raw, 0, al_len(Raw), true, nil),
                case (al_len(B) =:= 0) of
                    true -> "V";
                    false -> case al_truthy(xar_erl_is_upper(al_at(B, 0))) of
                        true -> B;
                        false -> case al_truthy(xar_erl_is_lower(al_at(B, 0))) of
                            true -> (xar_cap_cc(al_at(B, 0)) ++ al_sub(B, 1, al_len(B)));
                            false -> ("V" ++ B)
                        end
                    end
                end
            end
        end
    end,
    case (al_len(Res) > 220) of
        true -> xar_erl_cap_atom(Res, 220);
        false -> Res
    end.

%% Erlang env: (vec rmap used kw curmod aliases unqual funs vars)
xar_erl_env_make(Rmap, Used, Kw, Curmod, Aliases, Unqual, Funs, Vars) ->
    al_vec([Rmap, Used, Kw, Curmod, Aliases, Unqual, Funs, Vars]).

%% Read the local variable rename map slot from an Erlang renderer environment vector.
xar_erl_env_rmap(E) ->
    al_at(E, 0).

%% Read the set of already-allocated Erlang variable names from an Erlang environment vector.
xar_erl_env_used(E) ->
    al_at(E, 1).

%% Read the keyword and injective mangling map slot from an Erlang environment vector.
xar_erl_env_kw(E) ->
    al_at(E, 2).

%% Read the enclosing lowercase module name (or nil at top level) from an Erlang environment vector.
xar_erl_env_curmod(E) ->
    al_at(E, 3).

%% Read the imported module alias map slot from an Erlang environment vector.
xar_erl_env_aliases(E) ->
    al_at(E, 4).

%% Read the unqualified-import lookup map slot from an Erlang environment vector.
xar_erl_env_unqual(E) ->
    al_at(E, 5).

%% Read the prescanned function name/arity table slot from an Erlang environment vector.
xar_erl_env_funs(E) ->
    al_at(E, 6).

%% Read the prescanned zero-arity `defvar` thunk table slot from an Erlang environment vector.
xar_erl_env_vars(E) ->
    al_at(E, 7).

%% Return a copy of an Erlang environment with an updated set of allocated variable names, reusing `e` when unchanged.
xar_erl_env_with_used(E, Used) ->
    case (xar_erl_env_used(E) =:= Used) of
        true -> E;
        false ->
            xar_erl_env_make(
                xar_erl_env_rmap(E),
                Used,
                xar_erl_env_kw(E),
                xar_erl_env_curmod(E),
                xar_erl_env_aliases(E),
                xar_erl_env_unqual(E),
                xar_erl_env_funs(E),
                xar_erl_env_vars(E)
            )
    end.

%% Return a copy of an Erlang environment with updated current module, import aliases, and unqualified imports.
xar_erl_env_with_mod(E, Curmod, Aliases, Unqual) ->
    xar_erl_env_make(
        xar_erl_env_rmap(E),
        xar_erl_env_used(E),
        xar_erl_env_kw(E),
        Curmod,
        Aliases,
        Unqual,
        xar_erl_env_funs(E),
        xar_erl_env_vars(E)
    ).

%% Allocate a fresh single-assignment Erlang variable for a binding (keeping `_` blank) and record it in the scope.
xar_erl_alloc_var(RawSym, Env) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_v"
    end,
    case (Raw =:= "_") of
        true -> {values, "_", Env};
        false ->
            Base = xar_erl_var_base(Raw),
            Used = xar_erl_env_used(Env),
            Chosen = case maps:is_key(Base, Used) of
                true -> xar_ts_fresh_imp_id(Base, 1, Used);
                false -> Base
            end,
            Nrmap = al_put(xar_erl_env_rmap(Env), Raw, Chosen),
            Nused = al_put(Used, Chosen, true),
            {values, Chosen, xar_erl_env_make(
    Nrmap,
    Nused,
    xar_erl_env_kw(Env),
    xar_erl_env_curmod(Env),
    xar_erl_env_aliases(Env),
    xar_erl_env_unqual(Env),
    xar_erl_env_funs(Env),
    xar_erl_env_vars(Env)
)}
    end.

%% Allocate a fresh synthetic Erlang temporary variable (e.g. `AlCond_1`, `Result_1`) and mark it used.
xar_erl_fresh_tmp(Pfx, Env) ->
    Used = xar_erl_env_used(Env),
    Chosen = xar_ts_fresh_imp_id(Pfx, 1, Used),
    {values, Chosen, xar_erl_env_with_used(Env, al_put(Used, Chosen, true))}.

%% Float literal normalizer (Erlang requires digits on both sides of '.', no NaN/Inf literals)
xar_erl_find_char_loop(S, I, N, Cc) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(S, I) =:= Cc) of
            true -> I;
            false -> xar_erl_find_char_loop(S, al_wrap((I + 1)), N, Cc)
        end
    end.

%% Normalize numeric string syntax to satisfy Erlang's strict float grammar requiring digits on both sides of `.`.
xar_erl_fix_float_str(S) ->
    N = al_len(S),
    Dot = xar_erl_find_char_loop(S, 0, N, 46),
    El = xar_erl_find_char_loop(S, 0, N, 101),
    Eu = xar_erl_find_char_loop(S, 0, N, 69),
    Epos = case (El >= 0) of
        true -> El;
        false -> Eu
    end,
    case ((Dot < 0) andalso (Epos >= 0)) of
        true -> (al_sub(S, 0, Epos) ++ ".0" ++ al_sub(S, Epos, N));
        false -> case (Dot < 0) of
            true -> (S ++ ".0");
            false -> case (Dot =:= 0) of
                true -> ("0" ++ S);
                false -> case ((Dot =:= 1) andalso (al_at(S, 0) =:= 45)) of
                    true -> ("-0" ++ al_sub(S, 1, N));
                    false -> case (al_wrap((Dot + 1)) =:= N) of
                        true -> (S ++ "0");
                        false -> case ((Epos >= 0) andalso (al_wrap((Dot + 1)) =:= Epos)) of
                            true -> (al_sub(S, 0, al_wrap((Dot + 1))) ++ "0" ++ al_sub(S, Epos, N));
                            false -> S
                        end
                    end
                end
            end
        end
    end.

%% Render an f64 literal for Erlang, mapping NaN and +/-Inf to atoms (`al_nan`, `al_inf`, `al_neg_inf`) since BEAM rejects non-finite floats.
xar_erl_f64_lit(X) ->
    T0 = al_str(X),
    case (not (X == X)) of
        true -> "al_nan";
        false -> case (T0 =:= "inf") of
            true -> "al_inf";
            false -> case (T0 =:= "-inf") of
                true -> "al_neg_inf";
                false -> xar_erl_fix_float_str(T0)
            end
        end
    end.

%% Render a compacted single-line `% Alien: (...)` source annotation comment for `--annotate` mode.
xar_erl_annotate_line(Form) ->
    case al_truthy(xar_t11_synth_def_p(Form)) of
        true -> "";
        false ->
            Raw = format_sexp(xar_t11_src_view(Form)),
            Cmp = xar_compact_str_loop(Raw, 0, al_len(Raw), 0, nil, nil),
            ("% Alien: " ++ Cmp ++ "\n")
    end.

%% Verify whether a file contains exactly one top-level `(module ...)` form and no sibling top-level forms.
xar_erl_detect_single_mod_loop(Forms, Found) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Found;
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                is_atom(al_car(F)) andalso
                (al_car(F) =:= module) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_car(al_cdr(F))) andalso
                (Found =:= nil orelse Found =:= [])) of
                true -> xar_erl_detect_single_mod_loop(al_cdr(Forms), string:lowercase(al_str(al_car(al_cdr(F)))));
                false -> nil
            end
    end.

%% Return the lowercased name of the sole top-level `(module ...)` form, or nil if the file has multiple/other top-level forms.
xar_erl_single_mod(Forms) ->
    xar_erl_detect_single_mod_loop(Forms, nil).

%% Check whether a module name is the file's sole top-level module so its definitions omit redundant `mod__` prefixes.
xar_erl_is_single_mod_p(Mlow, Stbl) ->
    ((not (Mlow =:= nil orelse Mlow =:= [])) andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (maps:get("__erl_single_mod", Stbl, nil) =:= Mlow)).

%% Compute a function or record's Erlang atom name, prefixing `mod__` when multiple modules share one Erlang module.
xar_erl_flat_fn_name(Raw, Curmod, Kw, Stbl) ->
    Base = xar_erl_atom_ident(Raw, Kw),
    case ((Curmod =:= nil orelse Curmod =:= []) orelse al_truthy(xar_erl_is_single_mod_p(Curmod, Stbl))) of
        true -> Base;
        false -> xar_erl_fix_atom_head((xar_erl_mod_atom(Curmod, Kw) ++ "__" ++ Base), Kw)
    end.

%% Compute a function's Erlang arity from its parameter list, skipping the `&rest` marker itself so a
%% variadic tail counts as the single list argument callers pack it into.
xar_erl_count_params_loop(Ps, IsMacro, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
                true -> xar_erl_count_params_loop(al_cdr(Ps), IsMacro, Acc);
                false -> xar_erl_count_params_loop(al_cdr(Ps), IsMacro, al_wrap((Acc + 1)))
            end;
            false -> case is_atom(Ps) of
                true -> al_wrap((Acc + 1));
                false -> Acc
            end
        end
    end.

%% Return the number of fixed leading parameters of a variadic function or `defmacro`, or -1 when the
%% parameter list is fixed-arity. A dotted tail `(a . xs)` counts as variadic only for `defmacro`, so
%% ordinary dotted-tail functions keep the same shape Python, JS, TS, Rust, and Go give them.
xar_fn_fixed_arity(Ps, AllowDot, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> -1;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
                true ->
                    case al_pairp(al_cdr(Ps)) of
                        true -> Acc;
                        false -> -1
                    end;
                false -> xar_fn_fixed_arity(al_cdr(Ps), AllowDot, al_wrap((Acc + 1)))
            end;
            false -> case is_atom(Ps) of
                true -> case al_truthy(AllowDot) of
                    true -> Acc;
                    false -> -1
                end;
                false -> -1
            end
        end
    end.

%% Bind function or lambda parameters to fresh Erlang variables while collecting `-spec` types,
%% refinement predicates, and `!unique` notes (skipping the `&rest` marker itself).
xar_erl_bind_params_ex(Ps, IsMacro, Env, Stbl, AccN, AccT, AccP, AccU) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> {values, lists:reverse(AccN), lists:reverse(AccT), lists:reverse(AccP), lists:reverse(AccU), Env};
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> case (is_atom(al_car(Ps)) andalso (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
                true -> xar_erl_bind_params_ex(al_cdr(Ps), IsMacro, Env, Stbl, AccN, AccT, AccP, AccU);
                false ->
                    {values, Sym, HasTy, Ty, HasPred, Pred} = xar_split_typed_param(al_car(Ps)),
                    {values, Nm, Env2} = xar_erl_alloc_var(Sym, Env),
                    Tys = case al_truthy(HasTy) of
                        true -> xar_erl_render_type(xar_t21_bor_erase(Ty), Env, Stbl, nil);
                        false -> nil
                    end,
                    NaccP = case al_truthy(HasPred) of
                        true -> al_cons(Pred, AccP);
                        false -> AccP
                    end,
                    NaccU = case (al_truthy(HasTy) andalso al_truthy(xar_ty_is_unique_p(Ty))) of
                        true -> al_cons((Nm ++ ": " ++ al_str(Ty)), AccU);
                        false -> AccU
                    end,
                    xar_erl_bind_params_ex(
                        al_cdr(Ps),
                        IsMacro,
                        Env2,
                        Stbl,
                        al_cons(Nm, AccN),
                        al_cons(Tys, AccT),
                        NaccP,
                        NaccU
                    )
            end;
            false -> case is_atom(Ps) of
                true -> {values, Nm_1, Env2_1} = xar_erl_alloc_var(Ps, Env),
                {values, lists:reverse(al_cons(Nm_1, AccN)), lists:reverse(al_cons(nil, AccT)), lists:reverse(AccP), lists:reverse(AccU), Env2_1};
                false -> {values, lists:reverse(AccN), lists:reverse(AccT), lists:reverse(AccP), lists:reverse(AccU), Env}
            end
        end
    end.

%% Render a list of Alien type expressions into Erlang `-type`/`-spec` syntax strings.
xar_erl_render_type_list(Tys, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_erl_render_type_list(
                al_cdr(Tys),
                Env,
                Stbl,
                Tpset,
                al_cons(xar_erl_render_type(al_car(Tys), Env, Stbl, Tpset), Acc)
            )
    end.

%% Resolve a user type reference in Erlang across module-qualified, module-local, and imported scopes,
%% returning `(values rendered-name is-remote)`.
xar_erl_resolve_type_atom(Raw, Env, Stbl) ->
    Kw = case (Env =:= nil orelse Env =:= []) of
        true -> #{};
        false -> xar_erl_env_kw(Env)
    end,
    Low = string:lowercase(Raw),
    Cm = case (Env =:= nil orelse Env =:= []) of
        true -> nil;
        false -> xar_erl_env_curmod(Env)
    end,
    case ((not (Cm =:= nil orelse Cm =:= [])) andalso al_truthy(xar_mod_has_type_p(Cm, Low, Stbl))) of
        true -> {values, xar_erl_flat_fn_name(Raw, Cm, Kw, Stbl), nil};
        false ->
            N = al_len(Raw),
            Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
                true -> -1;
                false -> xar_last_slash_loop(Raw, 0, N, -1)
            end,
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < N) andalso
                al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw)) andalso
                (not al_truthy(xar_top_type_p(Raw, Stbl)))) of
                true -> Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
                Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
                Al = xar_erl_env_aliases(Env),
                Tm = case (Al =:= nil orelse Al =:= []) of
                    true -> Pfx;
                    false -> al_map_get_or(Al, Pfx, Pfx)
                end,
                case al_truthy(xar_inline_mod_p(Tm, Stbl)) of
                    true -> {values, xar_erl_flat_fn_name(Mem, Tm, Kw, Stbl), nil};
                    false -> {values, (xar_erl_mod_atom(Tm, Kw) ++ ":" ++ xar_erl_atom_ident(Mem, Kw)), true}
                end;
                false -> case al_truthy(begin
                    Uq = xar_erl_env_unqual(Env),
                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                        true -> nil;
                        false -> maps:get(Low, Uq, nil)
                    end,
                    case (not (Tm_1 =:= nil orelse Tm_1 =:= [])) of
                        true ->
                            case al_truthy(xar_inline_mod_p(Tm_1, Stbl)) of
                                true ->
                                    xar_mod_has_type_p(Tm_1, Low, Stbl);
                                false -> nil
                            end;
                        false -> nil
                    end
                end) of
                    true -> {values, xar_erl_flat_fn_name(Raw, maps:get(Low, xar_erl_env_unqual(Env), nil), Kw, Stbl), nil};
                    false -> {values, xar_erl_atom_ident(Low, Kw), nil}
                end
            end
    end.

%% Convert a type parameter name to a valid Erlang type variable, mapping bare `_` to `_V` so `erlc` never rejects `-type t(_)`.
xar_erl_tvar_name(Tp) ->
    V = xar_erl_var_base(Tp),
    case (V =:= "_") of
        true -> "_V";
        false -> V
    end.

%% Translate an Alien gradual type expression into idiomatic Erlang Dialyzer type syntax (`integer()`, `list(...)`, `fun(...)`, etc.).
xar_erl_render_type(Ty0, Env, Stbl, Tpset) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    EffTp = xar_eff_tpset(Tpset, Stbl),
    Kw = case (Env =:= nil orelse Env =:= []) of
        true -> #{};
        false -> xar_erl_env_kw(Env)
    end,
    case al_truthy(xar_t12_sym_lit_p(Ty)) of
        true -> xar_t12_sym_union_erl([xar_t12_sym_lit_name(Ty)], Kw, nil);
        false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
            true -> xar_erl_render_type(xar_t12_refine_base(Ty), Env, Stbl, Tpset);
            false -> case al_truthy(xar_t15_record_p(Ty)) of
                true -> xar_t15_render_record(Ty, "erl", Kw, Env, Stbl, EffTp);
                false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
                    true -> xar_t18b_render_dyn_type(Ty, "erl", Kw, Env, Stbl, EffTp);
                    false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                        true -> "term()";
                        false -> case is_atom(Ty) of
                            true -> {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
                            RawSym = case al_truthy(Isb) of
                                true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
                                false -> al_str(Ty)
                            end,
                            case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Nm, EffTp)) of
                                true -> xar_erl_tvar_name(Nm);
                                false -> case ((Nm =:= "i64") orelse (Nm =:= "int") orelse (Nm =:= "fixnum")) of
                                    true -> "integer()";
                                    false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                        true -> "number()";
                                        false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                                            true -> "float()";
                                            false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                                true -> "boolean()";
                                                false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                                    true -> "string()";
                                                    false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                                        true -> "atom()";
                                                        false -> case (Nm =:= "pid") of
                                                            true -> "pid()";
                                                            false -> case ((Nm =:= "any") orelse (Nm =:= "val") orelse (Nm =:= "t")) of
                                                                true -> "any()";
                                                                false -> case ((Nm =:= "f64-vec") orelse (Nm =:= "f32-vec")) of
                                                                    true -> "list(float())";
                                                                    false -> case ((Nm =:= "i64-vec") orelse (Nm =:= "i32-vec") orelse (Nm =:= "u8-vec")) of
                                                                        true -> "list(integer())";
                                                                        false -> case ((Nm =:= "list") orelse (Nm =:= "vec") orelse (Nm =:= "vector") orelse (Nm =:= "pvec")) of
                                                                            true -> "list()";
                                                                            false -> case (Nm =:= "map") of
                                                                                true -> "map()";
                                                                                false -> case (Nm =:= "pair") of
                                                                                    true -> "{any(), any()}";
                                                                                    false -> case (Nm =:= "tuple") of
                                                                                        true -> "tuple()";
                                                                                        false -> case (Nm =:= "future") of
                                                                                            true -> "any()";
                                                                                            false -> {values, Tatom, _Rem} = xar_erl_resolve_type_atom(RawSym, Env, Stbl),
                                                                                            (Tatom ++ "()")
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
                                true -> {values, Isb_1, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
                                Args = xar_strip_eff_type_args(al_cdr(Ty), Hn, Stbl, xar_env_to_mod_ctx(Env)),
                                RawHd = case al_truthy(Isb_1) of
                                    true -> al_sub(al_str(al_car(Ty)), 1, al_len(al_str(al_car(Ty))));
                                    false -> al_str(al_car(Ty))
                                end,
                                case (Hn =:= "?") of
                                    true -> El = case (is_list(Args) andalso Args =/= []) of
                                        true -> xar_erl_render_type(al_car(Args), Env, Stbl, EffTp);
                                        false -> "any()"
                                    end,
                                    (El ++ " | nil");
                                    false -> case (Hn =:= "tuple") of
                                        true -> Ts = xar_erl_render_type_list(Args, Env, Stbl, EffTp, nil),
                                        ("{" ++ string_join(Ts, ", ") ++ "}");
                                        false -> case (Hn =:= "future") of
                                            true -> "any()";
                                            false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
                                                true -> El_1 = case (is_list(Args) andalso Args =/= []) of
                                                    true -> xar_erl_render_type(al_car(Args), Env, Stbl, EffTp);
                                                    false -> "any()"
                                                end,
                                                ("list(" ++ El_1 ++ ")");
                                                false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                                                    true -> case (xar_prim_vec_len(Args) < 0) of
                                                        true -> xar_erl_render_type(al_car(Ty), Env, Stbl, EffTp);
                                                        false -> ("list(" ++ xar_erl_prim_vec_elem(Hn) ++ ")")
                                                    end;
                                                    false -> case (Hn =:= "map") of
                                                        true -> Kt = case (is_list(Args) andalso Args =/= []) of
                                                            true -> xar_erl_render_type(al_car(Args), Env, Stbl, EffTp);
                                                            false -> "any()"
                                                        end,
                                                        Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true -> xar_erl_render_type(al_car(al_cdr(Args)), Env, Stbl, EffTp);
                                                            false -> "any()"
                                                        end,
                                                        ("#{" ++ Kt ++ " => " ++ Vt ++ "}");
                                                        false -> case (Hn =:= "pair") of
                                                            true -> At = case (is_list(Args) andalso Args =/= []) of
                                                                true -> xar_erl_render_type(al_car(Args), Env, Stbl, EffTp);
                                                                false -> "any()"
                                                            end,
                                                            Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                true -> xar_erl_render_type(al_car(al_cdr(Args)), Env, Stbl, EffTp);
                                                                false -> "any()"
                                                            end,
                                                            ("{" ++ At ++ ", " ++ Bt ++ "}");
                                                            false -> case (Hn =:= "values") of
                                                                true -> Ts_1 = xar_erl_render_type_list(Args, Env, Stbl, EffTp, nil),
                                                                case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                                    true -> "{}";
                                                                    false -> case al_null(al_cdr(Ts_1)) of
                                                                        true -> al_car(Ts_1);
                                                                        false -> ("{" ++ string_join(Ts_1, ", ") ++ "}")
                                                                    end
                                                                end;
                                                                false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                                                    true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                                                        true -> xar_erl_render_type_list(al_car(Args), Env, Stbl, EffTp, nil);
                                                                        false -> nil
                                                                    end,
                                                                    Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                        true -> xar_erl_render_type(al_car(al_cdr(Args)), Env, Stbl, EffTp);
                                                                        false -> "any()"
                                                                    end,
                                                                    ("fun((" ++ string_join(Ps, ", ") ++ ") -> " ++ Rt ++ ")");
                                                                    false -> case (Hn =:= "struct") of
                                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                                            true -> xar_erl_render_type(al_car(Args), Env, Stbl, EffTp);
                                                                            false -> "any()"
                                                                        end;
                                                                        false -> case (Hn =:= "or") of
                                                                            true -> Sn = xar_t12_sym_union_names(xar_flatten_or_args(Args)),
                                                                            case (not (Sn =:= nil orelse Sn =:= [])) of
                                                                                true -> xar_t12_sym_union_erl(Sn, Kw, nil);
                                                                                false ->
                                                                                    Ts_2 = xar_dedup_strs(xar_erl_render_type_list(xar_flatten_or_args(Args), Env, Stbl, EffTp, nil)),
                                                                                    case (Ts_2 =:= nil orelse Ts_2 =:= []) of
                                                                                        true -> "any()";
                                                                                        false -> string_join(Ts_2, " | ")
                                                                                    end
                                                                            end;
                                                                            false -> case (Hn =:= "pid") of
                                                                                true -> "pid()";
                                                                                false -> {values, Tatom_1, _Rem_1} = xar_erl_resolve_type_atom(RawHd, Env, Stbl),
                                                                                Ts_3 = xar_erl_render_type_list(Args, Env, Stbl, EffTp, nil),
                                                                                (Tatom_1 ++ "(" ++ string_join(Ts_3, ", ") ++ ")")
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
                                false -> "any()"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Prescan all top-level and module declarations to build function arity tables, `defvar` thunk tables, and the deduplicated `-export([...])` list.
xar_erl_collect_funs_loop(Forms, Curmod, ModCtx, Kw, Stbl, Funs, Vars, Exps, ExpSeen) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> {values, Funs, Vars, lists:reverse(Exps)};
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_erl_collect_funs_loop(Rem, Curmod, ModCtx, Kw, Stbl, Funs, Vars, Exps, ExpSeen);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case (Hn =:= "import") of
                        true -> xar_erl_collect_funs_loop(
                            Rem,
                            Curmod,
                            xar_mod_ctx_apply_import(ModCtx, F, Stbl),
                            Kw,
                            Stbl,
                            Funs,
                            Vars,
                            Exps,
                            ExpSeen
                        );
                        false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                            true -> Mlow = string:lowercase(al_str(al_car(al_cdr(F)))),
                            {values, F1, V1, E1} = xar_erl_collect_funs_loop(
                                al_cdr(al_cdr(F)),
                                Mlow,
                                xar_mod_ctx_empty(Mlow),
                                Kw,
                                Stbl,
                                Funs,
                                Vars,
                                nil,
                                ExpSeen
                            ),
                            Exps2 = xar_rev_append(E1, Exps),
                            Seen2 = xar_erl_add_seen_list(E1, ExpSeen),
                            xar_erl_collect_funs_loop(Rem, Curmod, ModCtx, Kw, Stbl, F1, V1, Exps2, Seen2);
                            false -> case al_truthy(xar_impl_form_p(F)) of
                                true -> {values, Traw, _Ty} = xar_impl_hdr(F),
                                Tkey = xar_resolve_trait_key_ctx(Traw, ModCtx, Stbl),
                                Tmod = xar_trait_key_mod(Tkey, Stbl),
                                {values, Mems, Fwds} = case al_truthy(xar_t15_impl_p(F, nil, Stbl)) of
                                    true -> xar_t15_erl_collect_impl_funs(F, Tkey, Curmod, Kw, Stbl);
                                    false -> xar_impl_expansion_parts_in(F, Tkey, Curmod, Stbl)
                                end,
                                {values, F1_1, V1_1, E1_1} = xar_erl_collect_funs_loop(Mems, Curmod, ModCtx, Kw, Stbl, Funs, Vars, nil, ExpSeen),
                                Exps1 = xar_rev_append(E1_1, Exps),
                                Seen1 = xar_erl_add_seen_list(E1_1, ExpSeen),
                                case (Fwds =:= nil orelse Fwds =:= []) of
                                    true -> xar_erl_collect_funs_loop(Rem, Curmod, ModCtx, Kw, Stbl, F1_1, V1_1, Exps1, Seen1);
                                    false ->
                                        {values, F2, V2, E2} = xar_erl_collect_funs_loop(Fwds, Tmod, xar_mod_ctx_empty(Tmod), Kw, Stbl, F1_1, V1_1, nil, Seen1),
                                        xar_erl_collect_funs_loop(
                                            Rem,
                                            Curmod,
                                            ModCtx,
                                            Kw,
                                            Stbl,
                                            F2,
                                            V2,
                                            xar_rev_append(E2, Exps1),
                                            xar_erl_add_seen_list(E2, Seen1)
                                        )
                                end;
                                false -> case ((Flen >= 3) andalso
                                    ((((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) andalso
                                            al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                                        ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                                    true -> {values, _Fsym, Raw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                                    Low = string:lowercase(Raw),
                                    IsMac = (Hn =:= "defmacro"),
                                    Plist = al_car(al_cdr(al_cdr(F))),
                                    Dar = case al_truthy(IsMac) of
                                        true -> 0;
                                        false -> xar_t15_erl_where_arity(al_car(al_cdr(F)))
                                    end,
                                    Arity = al_wrap((Dar + xar_erl_count_params_loop(Plist, IsMac, 0))),
                                    FixK0 = xar_fn_fixed_arity(Plist, IsMac, 0),
                                    FixK = case (FixK0 >= 0) of
                                        true -> al_wrap((Dar + FixK0));
                                        false -> FixK0
                                    end,
                                    Ename = xar_erl_flat_fn_name(Raw, Curmod, Kw, Stbl),
                                    Key = case (Curmod =:= nil orelse Curmod =:= []) of
                                        true -> Low;
                                        false -> (Curmod ++ "/" ++ Low)
                                    end,
                                    EaKey = (Ename ++ "/" ++ al_str(Arity)),
                                    Funs0 = al_put(al_put(Funs, Key, al_cons(Ename, Arity)), ("__def_" ++ EaKey), true),
                                    Funs1 = case (FixK >= 0) of
                                        true -> al_put(Funs0, ("__var_macro_" ++ Key), FixK);
                                        false -> Funs0
                                    end,
                                    IsPub = xar_str_eq2(Hn, "def", "defun"),
                                    AddExp = case al_truthy(IsPub) of true -> (not maps:is_key(EaKey, ExpSeen)); false -> nil end,
                                    xar_erl_collect_funs_loop(
                                        Rem,
                                        Curmod,
                                        ModCtx,
                                        Kw,
                                        Stbl,
                                        Funs1,
                                        Vars,
                                        case al_truthy(AddExp) of
                                            true -> al_cons(EaKey, Exps);
                                            false -> Exps
                                        end,
                                        case al_truthy(AddExp) of
                                            true -> al_put(ExpSeen, EaKey, true);
                                            false -> ExpSeen
                                        end
                                    );
                                    false -> case ((Hn =:= "defvar") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                                        true -> Raw_1 = al_str(al_car(al_cdr(F))),
                                        Low_1 = string:lowercase(Raw_1),
                                        Ename_1 = xar_erl_flat_fn_name(Raw_1, Curmod, Kw, Stbl),
                                        Key_1 = case (Curmod =:= nil orelse Curmod =:= []) of
                                            true -> Low_1;
                                            false -> (Curmod ++ "/" ++ Low_1)
                                        end,
                                        EaKey_1 = (Ename_1 ++ "/0"),
                                        Funs1_1 = al_put(Funs, ("__def_" ++ EaKey_1), true),
                                        Vars1 = al_put(Vars, Key_1, Ename_1),
                                        xar_erl_collect_funs_loop(Rem, Curmod, ModCtx, Kw, Stbl, Funs1_1, Vars1, Exps, ExpSeen);
                                        false -> xar_erl_collect_funs_loop(Rem, Curmod, ModCtx, Kw, Stbl, Funs, Vars, Exps, ExpSeen)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Insert a list of exported `name/arity` keys into the export deduplication map.
xar_erl_add_seen_list(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false -> xar_erl_add_seen_list(al_cdr(Xs), al_put(M, al_car(Xs), true))
    end.

%% Resolve a symbol call target to an Erlang local function, flattened inline-module function, or remote `mod:fn` call.
xar_erl_resolve_call_target(Raw, Env, Stbl) ->
    Kw = xar_erl_env_kw(Env),
    N = al_len(Raw),
    Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
        true -> -1;
        false -> xar_last_slash_loop(Raw, 0, N, -1)
    end,
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < N) andalso
        al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
        true ->
            Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
            Mem = al_sub(Raw, al_wrap((Sl + 1)), N),
            Al = xar_erl_env_aliases(Env),
            Tm = case (Al =:= nil orelse Al =:= []) of
                true -> Pfx;
                false -> al_map_get_or(Al, Pfx, Pfx)
            end,
            case al_truthy(xar_inline_mod_p(Tm, Stbl)) of
                true -> xar_erl_flat_fn_name(Mem, Tm, Kw, Stbl);
                false -> (xar_erl_mod_atom(Tm, Kw) ++ ":" ++ xar_erl_atom_ident(Mem, Kw))
            end;
        false ->
            Low = string:lowercase(Raw),
            Cm = xar_erl_env_curmod(Env),
            case ((not (Cm =:= nil orelse Cm =:= [])) andalso
                (al_truthy(xar_mod_has_def_p(Cm, Low, Stbl)) orelse
                    maps:is_key((Cm ++ "/" ++ Low), xar_erl_env_funs(Env)))) of
                true -> xar_erl_flat_fn_name(Raw, Cm, Kw, Stbl);
                false -> case al_truthy(begin
                    Uq = xar_erl_env_unqual(Env),
                    case (not (Uq =:= nil orelse Uq =:= [])) of
                        true ->
                            case (not al_null(maps:get(Low, Uq, nil))) of
                                true ->
                                    xar_inline_mod_p(maps:get(Low, Uq, nil), Stbl);
                                false -> nil
                            end;
                        false -> nil
                    end
                end) of
                    true -> xar_erl_flat_fn_name(Raw, maps:get(Low, xar_erl_env_unqual(Env), nil), Kw, Stbl);
                    false -> xar_erl_atom_ident(Raw, Kw)
                end
            end
    end.

%% Look up a function's prescanned `(erlang-name . arity)` pair so bare function-value references emit `fun name/arity`.
xar_erl_lookup_fun_entry(Raw, Env, Stbl) ->
    Funs = xar_erl_env_funs(Env),
    Kw = xar_erl_env_kw(Env),
    N = al_len(Raw),
    Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
        true -> -1;
        false -> xar_last_slash_loop(Raw, 0, N, -1)
    end,
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < N) andalso
        al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
        true ->
            Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
            Meml = string:lowercase(al_sub(Raw, al_wrap((Sl + 1)), N)),
            Al = xar_erl_env_aliases(Env),
            Tm = case (Al =:= nil orelse Al =:= []) of
                true -> Pfx;
                false -> al_map_get_or(Al, Pfx, Pfx)
            end,
            maps:get((Tm ++ "/" ++ Meml), Funs, nil);
        false ->
            Low = string:lowercase(Raw),
            Cm = xar_erl_env_curmod(Env),
            HitCm = case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get((Cm ++ "/" ++ Low), Funs, nil)
            end,
            case (not (HitCm =:= nil orelse HitCm =:= [])) of
                true -> HitCm;
                false ->
                    Uq = xar_erl_env_unqual(Env),
                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                        true -> nil;
                        false -> maps:get(Low, Uq, nil)
                    end,
                    HitUq = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                        true -> nil;
                        false -> maps:get((Tm_1 ++ "/" ++ Low), Funs, nil)
                    end,
                    case (not (HitUq =:= nil orelse HitUq =:= [])) of
                        true -> HitUq;
                        false -> maps:get(Low, Funs, nil)
                    end
            end
    end.

%% Look up the fixed leading parameter count of a variadic function or `defmacro` (`&rest` or dotted
%% tail) in scope, returning nil for fixed-arity callees.
xar_erl_lookup_var_macro(Raw, Env, Stbl) ->
    Funs = xar_erl_env_funs(Env),
    Kw = xar_erl_env_kw(Env),
    N = al_len(Raw),
    Sl = case ((Raw =:= "/") orelse (Raw =:= "fx/") orelse (Raw =:= "f64/")) of
        true -> -1;
        false -> xar_last_slash_loop(Raw, 0, N, -1)
    end,
    case ((Sl > 0) andalso
        (al_wrap((Sl + 1)) < N) andalso
        al_truthy(xar_qual_prefix_ok(Raw, al_sub(Raw, 0, Sl), Kw))) of
        true ->
            Pfx = string:lowercase(al_sub(Raw, 0, Sl)),
            Meml = string:lowercase(al_sub(Raw, al_wrap((Sl + 1)), N)),
            Al = xar_erl_env_aliases(Env),
            Tm = case (Al =:= nil orelse Al =:= []) of
                true -> Pfx;
                false -> al_map_get_or(Al, Pfx, Pfx)
            end,
            maps:get(("__var_macro_" ++ Tm ++ "/" ++ Meml), Funs, nil);
        false ->
            Low = string:lowercase(Raw),
            Cm = xar_erl_env_curmod(Env),
            HitCm = case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get(("__var_macro_" ++ Cm ++ "/" ++ Low), Funs, nil)
            end,
            case (not (HitCm =:= nil orelse HitCm =:= [])) of
                true -> HitCm;
                false ->
                    Uq = xar_erl_env_unqual(Env),
                    Tm_1 = case (Uq =:= nil orelse Uq =:= []) of
                        true -> nil;
                        false -> maps:get(Low, Uq, nil)
                    end,
                    HitUq = case (Tm_1 =:= nil orelse Tm_1 =:= []) of
                        true -> nil;
                        false -> maps:get(("__var_macro_" ++ Tm_1 ++ "/" ++ Low), Funs, nil)
                    end,
                    case (not (HitUq =:= nil orelse HitUq =:= [])) of
                        true -> HitUq;
                        false -> maps:get(("__var_macro_" ++ Low), Funs, nil)
                    end
            end
    end.

%% Split rendered call arguments into `k` fixed leading arguments (padding with `nil` if short) plus
%% one Erlang list packing all remaining variadic arguments for a `&rest` macro call.
xar_erl_pack_var_args(Avals, K, Acc) ->
    case (K =< 0) of
        true -> lists:reverse(al_cons(("[" ++ string_join(Avals, ", ") ++ "]"), Acc));
        false -> case (Avals =:= nil orelse Avals =:= []) of
            true -> xar_erl_pack_var_args(nil, al_wrap((K - 1)), al_cons("nil", Acc));
            false -> xar_erl_pack_var_args(al_cdr(Avals), al_wrap((K - 1)), al_cons(al_car(Avals), Acc))
        end
    end.

%% Pack an Erlang call's trailing arguments into one list after `k` fixed leading arguments, leaving
%% a fixed-arity callee and an under-applied call untouched.
xar_erl_pack_rest_args(Avals, K) ->
    case ((K < 0) orelse (xar_proper_list_len(Avals) < K)) of
        true -> Avals;
        false -> xar_erl_pack_var_args(Avals, K, nil)
    end.

%% Look up a `defvar` binding in scope so value references emit a zero-arity thunk call `var()`.
xar_erl_lookup_var_def(Raw, Env) ->
    Vars = xar_erl_env_vars(Env),
    Low = string:lowercase(Raw),
    Cm = xar_erl_env_curmod(Env),
    HitCm = case (Cm =:= nil orelse Cm =:= []) of
        true -> nil;
        false -> maps:get((Cm ++ "/" ++ Low), Vars, nil)
    end,
    case (not (HitCm =:= nil orelse HitCm =:= [])) of
        true -> HitCm;
        false -> maps:get(Low, Vars, nil)
    end.

%% Resolve ADT variant tag atom (clean idiomatic lowercase atom: None -> none, WorkResult -> work_result)
xar_erl_adt_tag(Vmem, Kw) ->
    xar_erl_atom_ident(Vmem, Kw).

%% Resolve struct record name atom, keeping a top-level name whose own text contains a slash
%% (`|S/a|` -> `s_div_a`) intact instead of reading it as a `module/member` record.
xar_erl_struct_rec_name(Raw, Env, Stbl) ->
    Kw = xar_erl_env_kw(Env),
    Key = xar_stbl_resolve_key(Raw, Env, Stbl),
    case (Key =:= nil orelse Key =:= []) of
        true -> xar_erl_atom_ident(Raw, Kw);
        false ->
            Sl = xar_last_slash_loop(Key, 0, al_len(Key), -1),
            case ((Sl > 0) andalso
                (al_wrap((Sl + 1)) < al_len(Key)) andalso
                al_truthy(xar_mod_has_type_p(al_sub(Key, 0, Sl), al_sub(Key, al_wrap((Sl + 1)), al_len(Key)), Stbl))) of
                true ->
                    Tm = al_sub(Key, 0, Sl),
                    Mem = al_sub(Key, al_wrap((Sl + 1)), al_len(Key)),
                    xar_erl_flat_fn_name(Mem, Tm, Kw, Stbl);
                false ->
                    xar_erl_atom_ident(
                        case (string:lowercase(Raw) =:= Key) of
                            true -> Raw;
                            false -> Key
                        end,
                        Kw
                    )
            end
    end.

%% Render a quoted list as an Erlang `[...]` list literal, using `[... | Tail]` syntax on improper/dotted tails.
xar_erl_quote_list(Xs, Kw, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("[", "]", lists:reverse(Acc), "    ", nil, 100);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_erl_quote_list(al_cdr(Xs), Kw, al_cons(xar_erl_render_quote(al_car(Xs), Kw), Acc));
            false -> TailS = xar_erl_render_quote(Xs, Kw),
            ("[" ++ string_join(lists:reverse(Acc), ", ") ++ " | " ++ TailS ++ "]")
        end
    end.

%% Render a scalar quoted Alien datum into Erlang syntax.
% local
% -spec xar_erl_render_quote_atom(any(), any()) -> string().
xar_erl_render_quote_atom(Q, Kw) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> "nil";
        false -> case (Q =:= true) of
            true -> "true";
            false -> case is_number(Q) of
                true -> al_str(Q);
                false -> case is_float(Q) of
                    true -> xar_erl_f64_lit(Q);
                    false -> case is_list(Q) of
                        true -> xar_erl_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> xar_erl_atom_lit(al_str(Q), Kw);
                            false -> xar_erl_escape_str(format_sexp(Q))
                        end
                    end
                end
            end
        end
    end.

%% Render quoted Alien data into Erlang literals iteratively without stack overflow or O(D^3) indentation blowup.
xar_erl_render_quote(Q, Kw) ->
    Cfg = al_vec(["[", "]", "{al_vec, [", "]}", "[]", 'erl-bar', "[", " | ", "]"]),
    xar_render_quote_iter(
        Q,
        fun(A) -> xar_erl_render_quote_atom(A, Kw) end,
        fun(Items, IsVec) -> S = xar_fmt_delim("[", "]", Items, "    ", nil, 100),
            case al_truthy(IsVec) of
                true -> ("{al_vec, " ++ S ++ "}");
                false -> S
            end end,
        Cfg
    ).

%% Quasiquote renderer: tracks nesting depth so (unquote x) and (unquote-splicing xs) evaluate only at depth 1.
xar_erl_qq_list_has_splice_p(Xs) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Xs)) andalso
            is_atom(al_car(al_car(Xs))) andalso
            (al_car(al_car(Xs)) =:= 'unquote-splicing')) of
            true -> true;
            false -> xar_erl_qq_list_has_splice_p(al_cdr(Xs))
        end
    end.

%% Render a splice-free quasiquoted list as an Erlang `[...]` (or `[... | Tail]`) list expression while
%% threading quasiquote nesting depth.
xar_erl_qq_plain_list(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, ("[" ++ string_join(lists:reverse(Acc), ", ") ++ "]"), xar_erl_env_used(Env)};
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> {values, S, U1} = xar_erl_render_qq_depth(al_car(Xs), Env, Stbl, Depth),
            xar_erl_qq_plain_list(al_cdr(Xs), xar_erl_env_with_used(Env, U1), Stbl, Depth, al_cons(S, Acc));
            false -> {values, Ts, U1_1} = xar_erl_render_qq_depth(Xs, Env, Stbl, Depth),
            {values, ("[" ++ string_join(lists:reverse(Acc), ", ") ++ " | " ++ Ts ++ "]"), U1_1}
        end
    end.

%% Render a depth-1 quasiquoted list containing `unquote-splicing` by concatenating singleton lists and
%% spliced subexpressions with `++`.
xar_erl_qq_splice_parts(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, ("(" ++ string_join(lists:reverse(Acc), " ++ ") ++ ")"), xar_erl_env_used(Env)};
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> It = al_car(Xs),
            case ((Depth =:= 1) andalso
                (is_list(It) andalso It =/= []) andalso
                is_atom(al_car(It)) andalso
                (al_car(It) =:= 'unquote-splicing') andalso
                al_pairp(al_cdr(It))) of
                true ->
                    {values, S, U1} = xar_erl_expr(al_car(al_cdr(It)), Env, Stbl, nil, 0),
                    xar_erl_qq_splice_parts(al_cdr(Xs), xar_erl_env_with_used(Env, U1), Stbl, Depth, al_cons(S, Acc));
                false ->
                    {values, S_1, U1_1} = xar_erl_render_qq_depth(It, Env, Stbl, Depth),
                    xar_erl_qq_splice_parts(
                        al_cdr(Xs),
                        xar_erl_env_with_used(Env, U1_1),
                        Stbl,
                        Depth,
                        al_cons(("[" ++ S_1 ++ "]"), Acc)
                    )
            end;
            false -> {values, Ts, U1_2} = xar_erl_render_qq_depth(Xs, Env, Stbl, Depth),
            {values, ("(" ++ string_join(lists:reverse(al_cons(Ts, Acc)), " ++ ") ++ ")"), U1_2}
        end
    end.

%% Render a quasiquoted template into Erlang expressions while tracking nesting depth so nested
%% quasiquotes emit `[quasiquote, ...]` / `[unquote, ...]` data rather than undefined calls.
xar_erl_render_qq_depth(Q, Env, Stbl, Depth) ->
    Kw = xar_erl_env_kw(Env),
    U = xar_erl_env_used(Env),
    case (Q =:= nil orelse Q =:= []) of
        true -> {values, "nil", U};
        false -> case (Q =:= true) of
            true -> {values, "true", U};
            false -> case is_number(Q) of
                true -> {values, al_str(Q), U};
                false -> case is_float(Q) of
                    true -> {values, xar_erl_f64_lit(Q), U};
                    false -> case is_list(Q) of
                        true -> {values, xar_erl_escape_str(Q), U};
                        false -> case is_atom(Q) of
                            true -> {values, xar_erl_atom_lit(al_str(Q), Kw), U};
                            false -> case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
                                true -> {values, Ls, U1} = xar_erl_qq_plain_list(xar_vec_to_list(Q), Env, Stbl, Depth, nil),
                                {values, ("al_vec(" ++ Ls ++ ")"), U1};
                                false -> case (is_list(Q) andalso Q =/= []) of
                                    true -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= unquote) andalso al_pairp(al_cdr(Q))) of
                                        true -> case (Depth =:= 1) of
                                            true -> xar_erl_expr(al_car(al_cdr(Q)), Env, Stbl, nil, 0);
                                            false ->
                                                {values, Inner, U1_1} = xar_erl_render_qq_depth(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))),
                                                {values, ("[unquote, " ++ Inner ++ "]"), U1_1}
                                        end;
                                        false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= 'unquote-splicing') andalso al_pairp(al_cdr(Q))) of
                                            true -> case (Depth =:= 1) of
                                                true -> xar_erl_expr(al_car(al_cdr(Q)), Env, Stbl, nil, 0);
                                                false ->
                                                    {values, Inner_1, U1_2} = xar_erl_render_qq_depth(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))),
                                                    {values, ("['unquote-splicing', " ++ Inner_1 ++ "]"), U1_2}
                                            end;
                                            false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= quasiquote) andalso al_pairp(al_cdr(Q))) of
                                                true -> {values, Inner_2, U1_3} = xar_erl_render_qq_depth(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth + 1))),
                                                {values, ("[quasiquote, " ++ Inner_2 ++ "]"), U1_3};
                                                false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= '__xa_vec_lit')) of
                                                    true -> {values, Ls_1, U1_4} = xar_erl_qq_plain_list(al_cdr(Q), Env, Stbl, Depth, nil),
                                                    {values, ("al_vec(" ++ Ls_1 ++ ")"), U1_4};
                                                    false -> case ((Depth =:= 1) andalso al_truthy(xar_erl_qq_list_has_splice_p(Q))) of
                                                        true -> xar_erl_qq_splice_parts(Q, Env, Stbl, Depth, nil);
                                                        false -> xar_erl_qq_plain_list(Q, Env, Stbl, Depth, nil)
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> {values, xar_erl_escape_str(format_sexp(Q)), U}
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Render a top-level quasiquoted template (starting at nesting depth 1) into Erlang expressions.
xar_erl_render_qq(Q, Env, Stbl) ->
    xar_erl_render_qq_depth(Q, Env, Stbl, 1).

%% Zero-allocation check whether an Alien head name is guaranteed to evaluate to an Erlang boolean.
% local
% -spec xar_erl_bool_head_p(string()) -> boolean().
xar_erl_bool_head_p(Hn) ->
    case (al_len(Hn) =:= 0) of
        true -> nil;
        false ->
            case al_at(Hn, 0) of
                60 -> ((Hn =:= "<") orelse (Hn =:= "<="));
                62 -> ((Hn =:= ">") orelse (Hn =:= ">="));
                61 -> (Hn =:= "=");
                102 -> ((Hn =:= "fx<") orelse
                    (Hn =:= "fx<=") orelse
                    (Hn =:= "fx>") orelse
                    (Hn =:= "fx>=") orelse
                    (Hn =:= "fx=") orelse
                    (Hn =:= "f64<") orelse
                    (Hn =:= "f64>") orelse
                    (Hn =:= "f64<=") orelse
                    (Hn =:= "f64>=") orelse
                    (Hn =:= "f64=") orelse
                    (Hn =:= "f64p") orelse
                    (Hn =:= "futurep") orelse
                    (Hn =:= "f64-vecp") orelse
                    (Hn =:= "f32-vecp"));
                101 -> ((Hn =:= "eq") orelse (Hn =:= "equal"));
                110 -> ((Hn =:= "null") orelse (Hn =:= "not") orelse (Hn =:= "numberp"));
                112 -> ((Hn =:= "pairp") orelse (Hn =:= "pidp"));
                115 -> ((Hn =:= "symbolp") orelse (Hn =:= "stringp"));
                118 -> (Hn =:= "vecp");
                109 -> ((Hn =:= "mapp") orelse (Hn =:= "map-has"));
                104 -> (Hn =:= "has");
                105 -> ((Hn =:= "i64-vecp") orelse (Hn =:= "i32-vecp"));
                117 -> (Hn =:= "u8-vecp");
                _ -> nil
            end
    end.

%% Determine whether an expression statically produces an Erlang boolean so `al_truthy(...)` wrapping can be omitted.
xar_erl_static_bool_p(Expr, Env) ->
    case (Expr =:= true) of
        true -> al_null(maps:get("t", xar_erl_env_rmap(Env), nil));
        false -> case (not (is_list(Expr) andalso Expr =/= [])) of
            true -> nil;
            false -> case (not is_atom(al_car(Expr))) of
                true -> nil;
                false -> Hn = al_str(al_car(Expr)),
                case (not al_null(maps:get(Hn, xar_erl_env_rmap(Env), nil))) of
                    true -> nil;
                    false -> case al_truthy(xar_str_eq2(Hn, "and", "or")) of
                        true -> case al_truthy(xar_proper_list_p(al_cdr(Expr))) of
                            true ->
                                xar_erl_all_static_bool_p(al_cdr(Expr), Env);
                            false -> nil
                        end;
                        false -> xar_erl_bool_head_p(Hn)
                    end
                end
            end
        end
    end.

%% Check that every operand in an `and`/`or` argument list is statically boolean so Erlang `andalso`/`orelse` suffices.
xar_erl_all_static_bool_p(Xs, Env) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xar_erl_static_bool_p(al_car(Xs), Env)) of
            true -> xar_erl_all_static_bool_p(al_cdr(Xs), Env);
            false -> nil
        end
    end.

%% Zero-allocation check whether an Alien operator lowers to a legal Erlang `when` guard expression in value position.
% local
% -spec xar_erl_guard_op_p(string()) -> boolean().
xar_erl_guard_op_p(Hn) ->
    case (al_len(Hn) =:= 0) of
        true -> nil;
        false ->
            case al_at(Hn, 0) of
                60 -> ((Hn =:= "<") orelse (Hn =:= "<="));
                62 -> ((Hn =:= ">") orelse (Hn =:= ">="));
                61 -> (Hn =:= "=");
                43 -> (Hn =:= "+");
                45 -> (Hn =:= "-");
                42 -> (Hn =:= "*");
                101 -> ((Hn =:= "eq") orelse (Hn =:= "equal"));
                102 -> ((Hn =:= "fx<") orelse
                    (Hn =:= "fx<=") orelse
                    (Hn =:= "fx>") orelse
                    (Hn =:= "fx>=") orelse
                    (Hn =:= "fx=") orelse
                    (Hn =:= "f64<") orelse
                    (Hn =:= "f64>") orelse
                    (Hn =:= "f64<=") orelse
                    (Hn =:= "f64>=") orelse
                    (Hn =:= "f64=") orelse
                    (Hn =:= "f64+") orelse
                    (Hn =:= "f64-") orelse
                    (Hn =:= "f64*"));
                _ -> nil
            end
    end.

%% Zero-allocation check whether a unary predicate head maps directly to a 1-arg Erlang guard BIF.
% local
% -spec xar_erl_guard_unary_pred_p(string()) -> boolean().
xar_erl_guard_unary_pred_p(Hn) ->
    ((Hn =:= "numberp") orelse
        (Hn =:= "f64p") orelse
        (Hn =:= "symbolp") orelse
        (Hn =:= "mapp") orelse
        (Hn =:= "pidp") orelse
        (Hn =:= "stringp")).

%% Recursively verify that every argument to a candidate Erlang guard operation is itself guard-safe
%% under the requested boolean-vs-value guard context.
xar_erl_guard_args_safe_in_p(Xs, Env, BoolCtx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> case al_truthy(xar_erl_guard_safe_in_p(al_car(Xs), Env, BoolCtx)) of
                true ->
                    xar_erl_guard_args_safe_in_p(al_cdr(Xs), Env, BoolCtx);
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check whether an expression is safe in an Erlang `when` guard under `bool-ctx` (`t` for top-level
%% boolean guard position where `not`/`and`/`or` lower directly; `nil` for value position).
xar_erl_guard_safe_in_p(Expr, Env, BoolCtx) ->
    case ((Expr =:= nil orelse Expr =:= []) orelse
        (Expr =:= true) orelse
        is_number(Expr) orelse
        is_float(Expr) orelse
        is_list(Expr)) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> (not al_null(maps:get(al_str(Expr), xar_erl_env_rmap(Env), nil)));
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
                true -> Hn = al_str(al_car(Expr)),
                Args = al_cdr(Expr),
                case (Hn =:= "quote") of
                    true -> true;
                    false -> case (not al_null(maps:get(Hn, xar_erl_env_rmap(Env), nil))) of
                        true -> nil;
                        false -> case (Hn =:= "not") of
                            true -> case al_truthy(BoolCtx) of
                                true ->
                                    case (xar_proper_list_len(Args) =:= 1) of
                                        true ->
                                            xar_erl_guard_safe_in_p(al_car(Args), Env, true);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "and", "or")) of
                                true -> case al_truthy(BoolCtx) of
                                    true ->
                                        case al_truthy(xar_proper_list_p(Args)) of
                                            true ->
                                                xar_erl_guard_args_safe_in_p(Args, Env, true);
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Hn =:= "null") orelse (Hn =:= "pairp") orelse (Hn =:= "vecp")) of
                                    true -> case (xar_proper_list_len(Args) =:= 1) of
                                        true ->
                                            case al_truthy(xar_atom_expr_p(al_car(Args))) of
                                                true ->
                                                    xar_erl_guard_safe_in_p(al_car(Args), Env, nil);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case al_truthy(xar_erl_guard_unary_pred_p(Hn)) of
                                        true -> case (xar_proper_list_len(Args) =:= 1) of
                                            true ->
                                                xar_erl_guard_safe_in_p(al_car(Args), Env, nil);
                                            false -> nil
                                        end;
                                        false -> case (al_truthy(xar_erl_guard_op_p(Hn)) andalso al_truthy(xar_proper_list_p(Args))) of
                                            true -> xar_erl_guard_args_safe_in_p(Args, Env, nil);
                                            false -> nil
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
    end.

%% Check whether a `:when` guard expression can be emitted directly in an Erlang `when` clause without
%% violating BEAM guard restrictions.
xar_erl_guard_safe_p(Expr, Env) ->
    xar_erl_guard_safe_in_p(Expr, Env, true).

%% Render a boolean condition expression (always evaluates to true/false)
xar_erl_cond_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false ->
            {values, S, U1} = xar_erl_cond(al_car(Xs), Env, Stbl),
            xar_erl_cond_list(al_cdr(Xs), xar_erl_env_with_used(Env, U1), Stbl, al_cons(S, Acc))
    end.

%% Render an expression in Erlang boolean context using `not`/`andalso`/`orelse` and wrapping non-booleans in `al_truthy(...)`.
xar_erl_cond(Expr, Env, Stbl) ->
    Hn = case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true -> al_str(al_car(Expr));
        false -> ""
    end,
    Local = (not al_null(maps:get(Hn, xar_erl_env_rmap(Env), nil))),
    Args = case (is_list(Expr) andalso Expr =/= []) of
        true -> al_cdr(Expr);
        false -> nil
    end,
    N = xar_proper_list_len(Args),
    case al_truthy(xar_t18_predicate_p(Expr)) of
        true -> xar_erl_expr(Expr, Env, Stbl, nil, 0);
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
            true -> {values, S, U1} = xar_erl_cond(al_car(Args), Env, Stbl),
            {values, ("(not " ++ S ++ ")"), U1};
            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                true -> {values, Parts, U1_1} = xar_erl_cond_list(Args, Env, Stbl, nil),
                Op = case (Hn =:= "and") of
                    true -> "andalso";
                    false -> "orelse"
                end,
                {values, xar_fmt_bin_chain(Parts, Op, "    ", 96), U1_1};
                false -> {values, S_1, U1_2} = xar_erl_expr(Expr, Env, Stbl, nil, 0),
                case al_truthy(xar_erl_static_bool_p(Expr, Env)) of
                    true -> {values, S_1, U1_2};
                    false -> {values, ("al_truthy(" ++ S_1 ++ ")"), U1_2}
                end
            end
        end
    end.

%% Render each operand of an `and`/`or` guard list in BEAM-legal Erlang `when` guard context.
xar_erl_guard_expr_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false ->
            {values, S, U1} = xar_erl_guard_expr(al_car(Xs), Env, Stbl),
            xar_erl_guard_expr_list(al_cdr(Xs), xar_erl_env_with_used(Env, U1), Stbl, al_cons(S, Acc))
    end.

%% Render a guard-safe expression in Erlang `when` context without ever calling local `al_truthy(...)`,
%% using inline `((X =/= nil) andalso (X =/= false))` for non-statically-boolean subexpressions.
xar_erl_guard_expr(Expr, Env, Stbl) ->
    Hn = case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
        true -> al_str(al_car(Expr));
        false -> ""
    end,
    Local = (not al_null(maps:get(Hn, xar_erl_env_rmap(Env), nil))),
    Args = case (is_list(Expr) andalso Expr =/= []) of
        true -> al_cdr(Expr);
        false -> nil
    end,
    N = xar_proper_list_len(Args),
    case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
        true -> {values, S, U1} = xar_erl_guard_expr(al_car(Args), Env, Stbl),
        {values, ("(not " ++ S ++ ")"), U1};
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "and") andalso (N =:= 0)) of
            true -> {values, "true", xar_erl_env_used(Env)};
            false -> case ((not al_truthy(Local)) andalso (Hn =:= "or") andalso (N =:= 0)) of
                true -> {values, "false", xar_erl_env_used(Env)};
                false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N =:= 1)) of
                    true -> xar_erl_guard_expr(al_car(Args), Env, Stbl);
                    false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                        true -> {values, Parts, U1_1} = xar_erl_guard_expr_list(Args, Env, Stbl, nil),
                        Op = case (Hn =:= "and") of
                            true -> " andalso ";
                            false -> " orelse "
                        end,
                        {values, ("(" ++ string_join(Parts, Op) ++ ")"), U1_1};
                        false -> {values, S_1, U1_2} = xar_erl_expr(Expr, Env, Stbl, nil, 0),
                        case al_truthy(xar_erl_static_bool_p(Expr, Env)) of
                            true -> {values, S_1, U1_2};
                            false -> {values, ("((" ++ S_1 ++ " =/= nil) andalso (" ++ S_1 ++ " =/= false))"), U1_2}
                        end
                    end
                end
            end
        end
    end.

%% Compute the Cartesian expansion of a pattern argument list so nested `(or ...)` patterns flatten into separate Erlang clauses.
xar_erl_pat_expand_list(Pats, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> [lists:reverse(Acc)];
        false ->
            Alts = xar_erl_expand_or_pat(al_car(Pats)),
            xar_erl_pat_expand_list_alts(Alts, al_cdr(Pats), Acc, nil)
    end.

%% Helper folding each alternative of a head sub-pattern across the expanded tails of the remaining pattern arguments.
xar_erl_pat_expand_list_alts(Alts, Rem, Acc, Out) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Out;
        false ->
            Sub = xar_erl_pat_expand_list(Rem, al_cons(al_car(Alts), Acc)),
            xar_erl_pat_expand_list_alts(al_cdr(Alts), Rem, Acc, xar_append_fast(Out, Sub))
    end.

%% Flatten all branches of an `(or p1 p2 ...)` pattern into a single list of expanded alternative patterns.
xar_erl_expand_or_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xar_erl_expand_or_list(al_cdr(Xs), xar_append_fast(Acc, xar_erl_expand_or_pat(al_car(Xs))))
    end.

%% Expand any `(or ...)` sub-patterns inside an Alien pattern into a list of concrete patterns Erlang `case`/`receive` accepts.
xar_erl_expand_or_pat(Pat) ->
    case (not (is_list(Pat) andalso Pat =/= [])) of
        true -> [Pat];
        false -> case (is_atom(al_car(Pat)) andalso ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit'))) of
            true -> [Pat];
            false -> case (is_atom(al_car(Pat)) andalso
                (al_car(Pat) =:= 'or') andalso
                al_truthy(xar_proper_list_p(al_cdr(Pat)))) of
                true -> case al_null(al_cdr(Pat)) of
                    true -> ['_'];
                    false -> xar_erl_expand_or_list(al_cdr(Pat), nil)
                end;
                false -> case (is_atom(al_car(Pat)) andalso al_truthy(xar_proper_list_p(al_cdr(Pat)))) of
                    true -> ArgLists = xar_erl_pat_expand_list(al_cdr(Pat), nil),
                    xar_erl_prepend_head(al_car(Pat), ArgLists, nil);
                    false -> [Pat]
                end
            end
        end
    end.

%% Re-attach a constructor head symbol to each expanded argument tuple produced by `(or ...)` pattern expansion.
xar_erl_prepend_head(Hd, ArgLists, Acc) ->
    case (ArgLists =:= nil orelse ArgLists =:= []) of
        true -> lists:reverse(Acc);
        false -> xar_erl_prepend_head(Hd, al_cdr(ArgLists), al_cons(al_cons(Hd, al_car(ArgLists)), Acc))
    end.

%% Render a sequence of sub-patterns into Erlang patterns while threading pattern-local variable bindings for non-linear checks.
xar_erl_pat_list(Pats, Env, Stbl, IsAdt, Pvars, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> {values, lists:reverse(Acc), Env, Pvars};
        false ->
            {values, Ps, Env1, Pv1} = xar_erl_render_pat(al_car(Pats), Env, Stbl, IsAdt, Pvars),
            xar_erl_pat_list(al_cdr(Pats), Env1, Stbl, IsAdt, Pv1, al_cons(Ps, Acc))
    end.

%% Render struct pattern fields as Erlang `#rec{field = Pat}` matches, omitting wildcard `_` slots.
xar_erl_pat_struct_fields(Fields, Args, Env, Stbl, IsAdt, Pvars, Kw, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> {values, lists:reverse(Acc), Env, Pvars};
        false ->
            Fname = xar_erl_atom_ident(al_str(al_car(Fields)), Kw),
            Apat = al_car(Args),
            case (is_atom(Apat) andalso (al_str(Apat) =:= "_")) of
                true -> xar_erl_pat_struct_fields(al_cdr(Fields), al_cdr(Args), Env, Stbl, IsAdt, Pvars, Kw, Acc);
                false ->
                    {values, Ps, Env1, Pv1} = xar_erl_render_pat(Apat, Env, Stbl, IsAdt, Pvars),
                    xar_erl_pat_struct_fields(
                        al_cdr(Fields),
                        al_cdr(Args),
                        Env1,
                        Stbl,
                        IsAdt,
                        Pv1,
                        Kw,
                        al_cons((Fname ++ " = " ++ Ps), Acc)
                    )
            end
    end.

%% Render an Alien pattern (literals, variables, cons/list/vec, ADT tagged tuples, or `#record{}`) into native Erlang pattern syntax.
xar_erl_render_pat(Pat, Env, Stbl, IsAdt, Pvars) ->
    Kw = xar_erl_env_kw(Env),
    case (Pat =:= nil orelse Pat =:= []) of
        true -> {values, "nil", Env, Pvars};
        false -> case (Pat =:= true) of
            true -> {values, case al_truthy(IsAdt) of
    true -> "_";
    false -> "true"
end, Env, Pvars};
            false -> case is_number(Pat) of
                true -> {values, al_str(Pat), Env, Pvars};
                false -> case is_float(Pat) of
                    true -> {values, xar_erl_f64_lit(Pat), Env, Pvars};
                    false -> case is_list(Pat) of
                        true -> {values, xar_erl_escape_str(Pat), Env, Pvars};
                        false -> case is_atom(Pat) of
                            true -> Nm = al_str(Pat),
                            case (Nm =:= "_") of
                                true -> {values, "_", Env, Pvars};
                                false -> case (Nm =:= "nil") of
                                    true -> {values, "nil", Env, Pvars};
                                    false -> case (Nm =:= "t") of
                                        true -> {values, case al_truthy(IsAdt) of
    true -> "_";
    false -> "true"
end, Env, Pvars};
                                        false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                            true -> {values, _Ak, _Bk, Vmem, _Tm} = xar_resolve_adt_var(Nm, Env, Stbl),
                                            {values, ("{" ++ xar_erl_adt_tag(Vmem, Kw) ++ "}"), Env, Pvars};
                                            false -> case (not al_null(maps:get(Nm, Pvars, nil))) of
                                                true -> {values, maps:get(Nm, Pvars, nil), Env, Pvars};
                                                false -> {values, Vnm, Env1} = xar_erl_alloc_var(Pat, Env),
                                                {values, Vnm, Env1, al_put(Pvars, Nm, Vnm)}
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                                true -> {values, "_", Env, Pvars};
                                false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                                    true -> {values, xar_erl_render_quote(
    case al_pairp(al_cdr(Pat)) of
        true -> al_car(al_cdr(Pat));
        false -> nil
    end,
    Kw
), Env, Pvars};
                                    false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= '__xa_vec_lit')) of
                                        true -> {values, Els, Env1_1, Pv1} = xar_erl_pat_list(al_cdr(Pat), Env, Stbl, IsAdt, Pvars, nil),
                                        {values, ("{al_vec, [" ++ string_join(Els, ", ") ++ "]}"), Env1_1, Pv1};
                                        false -> case is_atom(al_car(Pat)) of
                                            true -> Hn = al_str(al_car(Pat)),
                                            Args = al_cdr(Pat),
                                            case ((Hn =:= "cons") andalso (xar_proper_list_len(Args) =:= 2)) of
                                                true -> {values, Hs, Env1_2, Pv1_1} = xar_erl_render_pat(al_car(Args), Env, Stbl, IsAdt, Pvars),
                                                {values, Ts, Env2, Pv2} = xar_erl_render_pat(al_car(al_cdr(Args)), Env1_2, Stbl, IsAdt, Pv1_1),
                                                {values, ("[" ++ Hs ++ " | " ++ Ts ++ "]"), Env2, Pv2};
                                                false -> case (Hn =:= "list") of
                                                    true -> {values, Els_1, Env1_3, Pv1_2} = xar_erl_pat_list(Args, Env, Stbl, IsAdt, Pvars, nil),
                                                    {values, ("[" ++ string_join(Els_1, ", ") ++ "]"), Env1_3, Pv1_2};
                                                    false -> case (Hn =:= "vec") of
                                                        true -> {values, Els_2, Env1_4, Pv1_3} = xar_erl_pat_list(Args, Env, Stbl, IsAdt, Pvars, nil),
                                                        {values, ("{al_vec, [" ++ string_join(Els_2, ", ") ++ "]}"), Env1_4, Pv1_3};
                                                        false -> case al_truthy(xar_adt_ctor_head_p(Hn, Env, Stbl)) of
                                                            true -> {values, _Ak_1, _Bk_1, Vmem_1, _Tm_1} = xar_resolve_adt_var(Hn, Env, Stbl),
                                                            {values, Els_3, Env1_5, Pv1_4} = xar_erl_pat_list(Args, Env, Stbl, IsAdt, Pvars, nil),
                                                            Tag = xar_erl_adt_tag(Vmem_1, Kw),
                                                            case (Els_3 =:= nil orelse Els_3 =:= []) of
                                                                true -> {values, ("{" ++ Tag ++ "}"), Env1_5, Pv1_4};
                                                                false -> {values, ("{" ++ Tag ++ ", " ++ string_join(Els_3, ", ") ++ "}"), Env1_5, Pv1_4}
                                                            end;
                                                            false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                                                true -> Rname = xar_erl_struct_rec_name(Hn, Env, Stbl),
                                                                Fields = xar_stbl_get_fields_in(Hn, Env, Stbl),
                                                                {values, Fls, Env1_6, Pv1_5} = xar_erl_pat_struct_fields(Fields, Args, Env, Stbl, IsAdt, Pvars, Kw, nil),
                                                                {values, ("#" ++ Rname ++ "{" ++ string_join(Fls, ", ") ++ "}"), Env1_6, Pv1_5};
                                                                false -> {values, "_", Env, Pvars}
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> {values, "_", Env, Pvars}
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

%% Render a list of argument expressions into Erlang expression strings while threading the used-variable set.
xar_erl_expr_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> {values, S, U1} = xar_erl_expr(al_car(Xs), Env, Stbl, nil, 0),
            xar_erl_expr_list(al_cdr(Xs), xar_erl_env_with_used(Env, U1), Stbl, al_cons(S, Acc));
            false -> {values, S_1, U1_1} = xar_erl_expr(Xs, Env, Stbl, nil, 0),
            {values, lists:reverse(al_cons(S_1, Acc)), U1_1}
        end
    end.

%% Left-fold rendered operands with an Erlang binary infix operator, parenthesizing each step to preserve Lisp precedence.
xar_erl_fold_bin(Op, Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> Acc;
        false -> xar_erl_fold_bin(Op, al_cdr(Vals), ("(" ++ Acc ++ " " ++ Op ++ " " ++ al_car(Vals) ++ ")"))
    end.

%% Expand 2+ comparison operands into pairwise Erlang `andalso`-chained comparisons.
xar_erl_fold_cmp(Op, Vals, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse al_null(al_cdr(Vals))) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "true";
                false -> case al_null(al_cdr(Acc)) of
                    true -> al_car(Acc);
                    false -> ("(" ++ string_join(lists:reverse(Acc), " andalso ") ++ ")")
                end
            end;
        false ->
            xar_erl_fold_cmp(
                Op,
                al_cdr(Vals),
                al_cons(("(" ++ al_car(Vals) ++ " " ++ Op ++ " " ++ al_car(al_cdr(Vals)) ++ ")"), Acc)
            )
    end.

%% Map Alien arithmetic and bitwise primitives to Erlang infix operators (`+`, `-`, `*`, `/`, `band`, `bor`, `bxor`, `bsl`, `bsr`).
xar_erl_infix_op(Hn) ->
    case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
        true -> "+";
        false -> case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
            true -> "-";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "*";
                false -> case (Hn =:= "f64/") of
                    true -> "/";
                    false -> case (Hn =:= "fxand") of
                        true -> "band";
                        false -> case (Hn =:= "fxor") of
                            true -> "bor";
                            false -> case (Hn =:= "fxxor") of
                                true -> "bxor";
                                false -> case (Hn =:= "fxshl") of
                                    true -> "bsl";
                                    false -> case (Hn =:= "fxshr") of
                                        true -> "bsr";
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

%% Map Alien ordering and equality primitives to Erlang comparison operators (`<`, `=<`, `>`, `>=`, `==`, `=:=`).
xar_erl_cmp_op(Hn) ->
    case ((Hn =:= "<") orelse (Hn =:= "fx<") orelse (Hn =:= "f64<")) of
        true -> "<";
        false -> case ((Hn =:= "<=") orelse (Hn =:= "fx<=") orelse (Hn =:= "f64<=")) of
            true -> "=<";
            false -> case ((Hn =:= ">") orelse (Hn =:= "fx>") orelse (Hn =:= "f64>")) of
                true -> ">";
                false -> case ((Hn =:= ">=") orelse (Hn =:= "fx>=") orelse (Hn =:= "f64>=")) of
                    true -> ">=";
                    false -> case ((Hn =:= "=") orelse (Hn =:= "f64=")) of
                        true -> "==";
                        false -> case ((Hn =:= "fx=") orelse (Hn =:= "eq") orelse (Hn =:= "equal")) of
                            true -> "=:=";
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Render sequence of expressions (progn / body). If in-seq is nil and >1 expr, wrap in begin..end.
xar_erl_render_seq_items(Exprs, Env, Stbl, Lvl, Acc) ->
    case (not (is_list(Exprs) andalso Exprs =/= [])) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false ->
            IsLast = (not al_pairp(al_cdr(Exprs))),
            {values, S, U1} = xar_erl_expr(al_car(Exprs), Env, Stbl, IsLast, Lvl),
            xar_erl_render_seq_items(al_cdr(Exprs), xar_erl_env_with_used(Env, U1), Stbl, Lvl, al_cons(S, Acc))
    end.

%% Render a sequence of expressions as comma-separated Erlang statements, wrapping multi-expression bodies in `begin ... end` when needed.
xar_erl_render_body(Exprs, Env, Stbl, InSeq, Lvl) ->
    Pad = xar_indent(Lvl),
    case (not (is_list(Exprs) andalso Exprs =/= [])) of
        true -> {values, "nil", xar_erl_env_used(Env)};
        false -> case (not al_pairp(al_cdr(Exprs))) of
            true -> xar_erl_expr(al_car(Exprs), Env, Stbl, InSeq, Lvl);
            false -> {values, Items, U1} = xar_erl_render_seq_items(
                Exprs,
                Env,
                Stbl,
                case al_truthy(InSeq) of
                    true -> Lvl;
                    false -> al_wrap((Lvl + 1))
                end,
                nil
            ),
            Sep = (",\n" ++ xar_indent(
    case al_truthy(InSeq) of
        true -> Lvl;
        false -> al_wrap((Lvl + 1))
    end
)),
            case al_truthy(InSeq) of
                true -> {values, string_join(Items, Sep), U1};
                false -> {values, ("begin\n" ++ xar_indent(al_wrap((Lvl + 1))) ++ string_join(Items, Sep) ++ "\n" ++ Pad ++ "end"), U1}
            end
        end
    end.

%% let / par-let (parallel RHS evaluation in outer-env, fresh LHS vars)
xar_erl_let_prep(Bnds, OuterEnv, BindEnv, Stbl, Lvl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), BindEnv};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Rstr, U1} = xar_erl_expr(Rhs, xar_erl_env_with_used(OuterEnv, xar_erl_env_used(BindEnv)), Stbl, nil, Lvl),
            Benv1 = xar_erl_env_with_used(BindEnv, U1),
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Benv2} = xar_erl_alloc_var(Sym, Benv1),
            xar_erl_let_prep(al_cdr(Bnds), OuterEnv, Benv2, Stbl, Lvl, al_cons((Nm ++ " = " ++ Rstr), Acc))
    end.

%% Render `(let ...)` / `(par-let ...)` in Erlang by evaluating RHS forms in the outer scope before binding fresh LHS variables.
xar_erl_render_let(Bnds, Body, IsPar, Env, Stbl, InSeq, Lvl) ->
    case ((Bnds =:= nil orelse Bnds =:= []) orelse (not al_truthy(xar_proper_list_p(Bnds)))) of
        true -> xar_erl_render_body(Body, Env, Stbl, InSeq, Lvl);
        false ->
            Ilvl = case al_truthy(InSeq) of
                true -> Lvl;
                false -> al_wrap((Lvl + 1))
            end,
            {values, Assigns, Env2} = xar_erl_let_prep(Bnds, Env, Env, Stbl, Ilvl, nil),
            {values, Bstr, U2} = xar_erl_render_body(Body, Env2, Stbl, true, Ilvl),
            Pad = xar_indent(Ilvl),
            Sep = (",\n" ++ Pad),
            Cmt = case al_truthy(IsPar) of
                true -> ("% par-let\n" ++ Pad);
                false -> ""
            end,
            Seq = (Cmt ++ string_join(Assigns, Sep) ++ Sep ++ Bstr),
            case al_truthy(InSeq) of
                true -> {values, Seq, U2};
                false -> {values, ("begin\n" ++ Pad ++ Seq ++ "\n" ++ xar_indent(Lvl) ++ "end"), U2}
            end
    end.

%% let* (sequential bindings)
xar_erl_letstar_loop(Bnds, Env, Stbl, Lvl, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            B = al_car(Bnds),
            Lhs = case (is_list(B) andalso B =/= []) of
                true -> al_car(B);
                false -> B
            end,
            Rhs = case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                true -> al_car(al_cdr(B));
                false -> nil
            end,
            {values, Rstr, U1} = xar_erl_expr(Rhs, Env, Stbl, nil, Lvl),
            Env1 = xar_erl_env_with_used(Env, U1),
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(Lhs),
            {values, Nm, Env2} = xar_erl_alloc_var(Sym, Env1),
            xar_erl_letstar_loop(al_cdr(Bnds), Env2, Stbl, Lvl, al_cons((Nm ++ " = " ++ Rstr), Acc))
    end.

%% Render sequential `(let* ...)` bindings in Erlang, wrapping in `begin ... end` when outside a statement sequence.
xar_erl_render_letstar(Bnds, Body, Env, Stbl, InSeq, Lvl) ->
    case ((Bnds =:= nil orelse Bnds =:= []) orelse (not al_truthy(xar_proper_list_p(Bnds)))) of
        true -> xar_erl_render_body(Body, Env, Stbl, InSeq, Lvl);
        false ->
            Ilvl = case al_truthy(InSeq) of
                true -> Lvl;
                false -> al_wrap((Lvl + 1))
            end,
            {values, Assigns, Env2} = xar_erl_letstar_loop(Bnds, Env, Stbl, Ilvl, nil),
            {values, Bstr, U2} = xar_erl_render_body(Body, Env2, Stbl, true, Ilvl),
            Pad = xar_indent(Ilvl),
            Sep = (",\n" ++ Pad),
            Seq = (string_join(Assigns, Sep) ++ Sep ++ Bstr),
            case al_truthy(InSeq) of
                true -> {values, Seq, U2};
                false -> {values, ("begin\n" ++ Pad ++ Seq ++ "\n" ++ xar_indent(Lvl) ++ "end"), U2}
            end
    end.

%% bind / mv-let (multiple values via {values, A, B, ...})
xar_erl_bind_vars_loop(Vars, Env, Acc) ->
    case (Vars =:= nil orelse Vars =:= []) of
        true -> {values, lists:reverse(Acc), Env};
        false ->
            {values, Sym, _Ht, _Ty} = xar_split_let_lhs(al_car(Vars)),
            {values, Nm, Env1} = xar_erl_alloc_var(Sym, Env),
            xar_erl_bind_vars_loop(al_cdr(Vars), Env1, al_cons(Nm, Acc))
    end.

%% Render `(mv-let ...)` / `(bind ...)` in Erlang by pattern-matching single results or `{values, ...}` tuples.
xar_erl_render_mvlet(Vars, Prod, Body, Env, Stbl, InSeq, Lvl) ->
    Ilvl = case al_truthy(InSeq) of
        true -> Lvl;
        false -> al_wrap((Lvl + 1))
    end,
    {values, Pstr, U1} = xar_erl_expr(Prod, Env, Stbl, nil, Ilvl),
    Env1 = xar_erl_env_with_used(Env, U1),
    case ((Vars =:= nil orelse Vars =:= []) orelse (not al_truthy(xar_proper_list_p(Vars)))) of
        true ->
            {values, Bstr, U2} = xar_erl_render_body(Body, Env1, Stbl, true, Ilvl),
            Pad = xar_indent(Ilvl),
            Seq = ("_ = " ++ Pstr ++ ",\n" ++ Pad ++ Bstr),
            case al_truthy(InSeq) of
                true -> {values, Seq, U2};
                false -> {values, ("begin\n" ++ Pad ++ Seq ++ "\n" ++ xar_indent(Lvl) ++ "end"), U2}
            end;
        false ->
            {values, Vnames, Env2} = xar_erl_bind_vars_loop(Vars, Env1, nil),
            {values, Bstr_1, U2_1} = xar_erl_render_body(Body, Env2, Stbl, true, Ilvl),
            Pad_1 = xar_indent(Ilvl),
            Lhs = case al_null(al_cdr(Vnames)) of
                true -> al_car(Vnames);
                false -> ("{values, " ++ string_join(Vnames, ", ") ++ "}")
            end,
            Seq_1 = (Lhs ++ " = " ++ Pstr ++ ",\n" ++ Pad_1 ++ Bstr_1),
            case al_truthy(InSeq) of
                true -> {values, Seq_1, U2_1};
                false -> {values, ("begin\n" ++ Pad_1 ++ Seq_1 ++ "\n" ++ xar_indent(Lvl) ++ "end"), U2_1}
            end
    end.

%% if / cond (using case ... of true -> ...; false -> ... end so ANY expression is valid!)
%% Cap Erlang nested-case indentation at 200 levels (800 spaces, above all real files) to prevent O(N^2) space DoS.
% local
% -spec xar_erl_indent(integer()) -> string().
xar_erl_indent(Lvl) ->
    xar_indent(
        case (Lvl > 200) of
            true -> 200;
            false -> Lvl
        end
    ).

%% Tail-recursively prepend elements of REVS in reverse order onto TAIL.
% local
% -spec xar_erl_rev_append(xar_strlist(), xar_strlist()) -> xar_strlist().
xar_erl_rev_append(Revs, Tail) ->
    case (Revs =:= nil orelse Revs =:= []) of
        true -> Tail;
        false -> xar_erl_rev_append(al_cdr(Revs), al_cons(al_car(Revs), Tail))
    end.

xar_erl_fmt_branch(Cpad, Head, Bstr, Blvl) ->
    case al_truthy(xar_str_contains_p(Bstr, "\n")) of
        true -> (Cpad ++ Head ++ " ->\n" ++ xar_erl_indent(Blvl) ++ Bstr);
        false -> (Cpad ++ Head ++ " -> " ++ Bstr)
    end.

%% True when `(cond . cls)` is guaranteed to emit a multi-line `case ... of\n...\nend` expression.
% local
% -spec xar_erl_cond_multiline_p(any(), any()) -> boolean().
xar_erl_cond_multiline_p(Cls, Env) ->
    case (not (is_list(Cls) andalso Cls =/= [])) of
        true -> nil;
        false -> case (not al_pairp(al_car(Cls))) of
            true -> xar_erl_cond_multiline_p(al_cdr(Cls), Env);
            false -> Tst = al_car(al_car(Cls)),
            (not (((Tst =:= true) andalso al_null(maps:get("t", xar_erl_env_rmap(Env), nil))) orelse
    ((Tst =:= 'else') andalso al_null(maps:get("else", xar_erl_env_rmap(Env), nil))) orelse
    ((is_list(Tst) andalso Tst =/= []) andalso
        (al_car(Tst) =:= quote) andalso
        (al_car(al_cdr(Tst)) =:= true))))
        end
    end.

%% Push an Erlang `if` branch (`true`/`false`), unpacking nested `if`/multiline `cond` in O(1) stack.
% local
% -spec xar_erl_push_if_branch(string(), string(), any(), integer(), any(), any()) -> any().
xar_erl_push_if_branch(Cpad, Head, Expr, Blvl, Env, Rest) ->
    Ip = xar_if_parts(Expr),
    case (not (Ip =:= nil orelse Ip =:= [])) of
        true -> [al_vec([raw, (Cpad ++ Head ++ " ->\n" ++ xar_erl_indent(Blvl))]) | al_cons(al_vec(['if-node', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Blvl]), Rest)];
        false -> case ((is_list(Expr) andalso Expr =/= []) andalso
            is_atom(al_car(Expr)) andalso
            (al_car(Expr) =:= 'cond') andalso
            al_truthy(xar_erl_cond_multiline_p(al_cdr(Expr), Env))) of
            true -> [al_vec([raw, (Cpad ++ Head ++ " ->\n" ++ xar_erl_indent(Blvl))]) | al_cons(al_vec(['cond-node', al_cdr(Expr), Blvl]), Rest)];
            false -> al_cons(al_vec([branch, Cpad, Head, Expr, Blvl]), Rest)
        end
    end.

%% Tail-recursively render arbitrarily deep nested Erlang `if`/`cond` expressions in O(1) stack and O(N) time.
% local
xar_erl_ifcond_loop(Work, Env, Stbl, Acc) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> {values, bytes_concat(lists:reverse(Acc)), xar_erl_env_used(Env)};
        false ->
            Fr = al_car(Work),
            Rem = al_cdr(Work),
            Tag = al_at(Fr, 0),
            case (Tag =:= raw) of
                true -> xar_erl_ifcond_loop(Rem, Env, Stbl, al_cons(al_at(Fr, 1), Acc));
                false -> case (Tag =:= branch) of
                    true -> {values, Bstr, U1} = xar_erl_expr(al_at(Fr, 3), Env, Stbl, true, al_at(Fr, 4)),
                    xar_erl_ifcond_loop(
                        Rem,
                        xar_erl_env_with_used(Env, U1),
                        Stbl,
                        al_cons(xar_erl_fmt_branch(al_at(Fr, 1), al_at(Fr, 2), Bstr, al_at(Fr, 4)), Acc)
                    );
                    false -> case (Tag =:= body) of
                        true -> Es = al_at(Fr, 1),
                        Lvl = al_at(Fr, 2),
                        case ((is_list(Es) andalso Es =/= []) andalso al_null(al_cdr(Es))) of
                            true ->
                                E = al_car(Es),
                                Ip = xar_if_parts(E),
                                case (not (Ip =:= nil orelse Ip =:= [])) of
                                    true -> xar_erl_ifcond_loop(
                                        al_cons(al_vec(['if-node', al_at(Ip, 0), al_at(Ip, 1), al_at(Ip, 2), Lvl]), Rem),
                                        Env,
                                        Stbl,
                                        Acc
                                    );
                                    false -> case ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)) andalso (al_car(E) =:= 'cond')) of
                                        true -> xar_erl_ifcond_loop(al_cons(al_vec(['cond-node', al_cdr(E), Lvl]), Rem), Env, Stbl, Acc);
                                        false -> {values, Bstr_1, U1_1} = xar_erl_render_body(Es, Env, Stbl, true, Lvl),
                                        xar_erl_ifcond_loop(Rem, xar_erl_env_with_used(Env, U1_1), Stbl, al_cons(Bstr_1, Acc))
                                    end
                                end;
                            false ->
                                {values, Bstr_2, U1_2} = xar_erl_render_body(Es, Env, Stbl, true, Lvl),
                                xar_erl_ifcond_loop(Rem, xar_erl_env_with_used(Env, U1_2), Stbl, al_cons(Bstr_2, Acc))
                        end;
                        false -> case (Tag =:= 'if-node') of
                            true -> Tst = al_at(Fr, 1),
                            Thn = al_at(Fr, 2),
                            Els = al_at(Fr, 3),
                            Lvl_1 = al_at(Fr, 4),
                            {values, Cstr, U1_3} = xar_erl_cond(Tst, Env, Stbl),
                            Env1 = xar_erl_env_with_used(Env, U1_3),
                            Blvl = al_wrap((Lvl_1 + 2)),
                            Pad = xar_erl_indent(Lvl_1),
                            Cpad = xar_erl_indent(al_wrap((Lvl_1 + 1))),
                            W1 = xar_erl_push_if_branch(
                                Cpad,
                                "false",
                                Els,
                                Blvl,
                                Env1,
                                al_cons(al_vec([raw, ("\n" ++ Pad ++ "end")]), Rem)
                            ),
                            W2 = xar_erl_push_if_branch(Cpad, "true", Thn, Blvl, Env1, al_cons(al_vec([raw, ";\n"]), W1)),
                            xar_erl_ifcond_loop(
                                W2,
                                Env1,
                                Stbl,
                                al_cons(("case " ++ xar_indent_cont(Cstr, Pad) ++ " of\n"), Acc)
                            );
                            false -> Clauses = al_at(Fr, 1),
                            Lvl_2 = al_at(Fr, 2),
                            case (not (is_list(Clauses) andalso Clauses =/= [])) of
                                true -> xar_erl_ifcond_loop(Rem, Env, Stbl, al_cons("nil", Acc));
                                false ->
                                    Cl = al_car(Clauses),
                                    Crem = al_cdr(Clauses),
                                    case (not (is_list(Cl) andalso Cl =/= [])) of
                                        true -> xar_erl_ifcond_loop(al_cons(al_vec(['cond-node', Crem, Lvl_2]), Rem), Env, Stbl, Acc);
                                        false ->
                                            Test = al_car(Cl),
                                            Body = al_cdr(Cl),
                                            case (((Test =:= true) andalso al_null(maps:get("t", xar_erl_env_rmap(Env), nil))) orelse
                                                ((Test =:= 'else') andalso al_null(maps:get("else", xar_erl_env_rmap(Env), nil))) orelse
                                                ((is_list(Test) andalso Test =/= []) andalso
                                                    (al_car(Test) =:= quote) andalso
                                                    (al_car(al_cdr(Test)) =:= true))) of
                                                true -> case (Body =:= nil orelse Body =:= []) of
                                                    true -> xar_erl_ifcond_loop(Rem, Env, Stbl, al_cons("true", Acc));
                                                    false -> xar_erl_ifcond_loop(al_cons(al_vec([body, Body, Lvl_2]), Rem), Env, Stbl, Acc)
                                                end;
                                                false -> case (Body =:= nil orelse Body =:= []) of
                                                    true -> {values, Ts, U1_4} = xar_erl_expr(Test, Env, Stbl, nil, 0),
                                                    {values, Vnm, Env1_1} = xar_erl_fresh_tmp("AlCond", xar_erl_env_with_used(Env, U1_4)),
                                                    Pad_1 = xar_erl_indent(Lvl_2),
                                                    Cpad_1 = xar_erl_indent(al_wrap((Lvl_2 + 1))),
                                                    xar_erl_ifcond_loop(
                                                        [al_vec(['cond-node', Crem, al_wrap((Lvl_2 + 1))]) | al_cons(al_vec([raw, ("\n" ++ Pad_1 ++ "end")]), Rem)],
                                                        Env1_1,
                                                        Stbl,
                                                        al_cons(("case " ++ Ts ++ " of\n" ++ Cpad_1 ++ Vnm ++ " when " ++ Vnm ++ " =/= nil, " ++ Vnm ++ " =/= false -> " ++ Vnm ++ ";\n" ++ Cpad_1 ++ "_ -> "), Acc)
                                                    );
                                                    false -> {values, Cstr_1, U1_5} = xar_erl_cond(Test, Env, Stbl),
                                                    Env1_2 = xar_erl_env_with_used(Env, U1_5),
                                                    Clvl = al_wrap((Lvl_2 + 1)),
                                                    Pad_2 = xar_erl_indent(Lvl_2),
                                                    Cpad_2 = xar_erl_indent(al_wrap((Lvl_2 + 1))),
                                                    xar_erl_ifcond_loop(
                                                        [al_vec([body, Body, Clvl]) | [al_vec([raw, (";\n" ++ Cpad_2 ++ "false -> ")]) | [al_vec(['cond-node', Crem, Clvl]) | al_cons(al_vec([raw, ("\n" ++ Pad_2 ++ "end")]), Rem)]]],
                                                        Env1_2,
                                                        Stbl,
                                                        al_cons(("case " ++ xar_indent_cont(Cstr_1, Pad_2) ++ " of\n" ++ Cpad_2 ++ "true -> "), Acc)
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

%% Render `(if ...)` as an Erlang `case <cond> of true -> ...; false -> ... end` in O(1) stack and O(N) time.
xar_erl_render_if(Tst, Thn, Els, Env, Stbl, Lvl) ->
    xar_erl_ifcond_loop([al_vec(['if-node', Tst, Thn, Els, Lvl])], Env, Stbl, nil).

%% Render `(cond ...)` clauses as nested Erlang `case` expressions in O(1) stack and O(N) time.
xar_erl_render_cond_loop(Clauses, Env, Stbl, Lvl) ->
    xar_erl_ifcond_loop([al_vec(['cond-node', Clauses, Lvl])], Env, Stbl, nil).

%% Format an Erlang delimited list or argument list (never emitting a trailing comma) aligned to indent LVL.
% -spec xar_erl_fmt_delim(string(), string(), xar_strlist(), integer(), integer()) -> string().
xar_erl_fmt_delim(Open, Close, Items, Lvl, Limit) ->
    xar_indent_cont(xar_fmt_delim(Open, Close, Items, "    ", nil, Limit), xar_erl_indent(Lvl)).

%% Find the index right after the last non-static-bool operand in an `and`/`or` list (O(N), tail-recursive).
% local
% -spec xar_erl_bool_tail_start(any(), any(), integer(), integer()) -> integer().
xar_erl_bool_tail_start(Xs, Env, Idx, LastNb) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_wrap((LastNb + 1));
        false ->
            Nxt = case al_truthy(xar_erl_static_bool_p(al_car(Xs), Env)) of
                true -> LastNb;
                false -> Idx
            end,
            xar_erl_bool_tail_start(al_cdr(Xs), Env, al_wrap((Idx + 1)), Nxt)
    end.

%% Assemble outer multiline `and`/`or` frames in O(N) using prefix/reversed-suffix lists and one bytes-concat.
% local
% -spec xar_erl_andor_ml_fold(any(), string(), xar_strlist(), xar_strlist()) -> string().
xar_erl_andor_ml_fold(Frames, Mid, Pfxs, RevSfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> bytes_concat((Pfxs ++ al_cons(Mid, lists:reverse(RevSfxs))));
        false ->
            Fr = al_car(Frames),
            Kind = al_at(Fr, 0),
            A = al_at(Fr, 1),
            B = al_at(Fr, 2),
            Pad = al_at(Fr, 3),
            Cpad = al_at(Fr, 4),
            Bpad = al_at(Fr, 5),
            case (Kind =:= 'and') of
                true ->
                    xar_erl_andor_ml_fold(
                        al_cdr(Frames),
                        Mid,
                        al_cons(("case " ++ xar_indent_cont(A, Pad) ++ " of\n" ++ Cpad ++ "true ->\n" ++ Bpad), Pfxs),
                        al_cons((";\n" ++ Cpad ++ "false -> nil\n" ++ Pad ++ "end"), RevSfxs)
                    );
                false ->
                    xar_erl_andor_ml_fold(
                        al_cdr(Frames),
                        Mid,
                        al_cons(("case " ++ A ++ " of\n" ++ Cpad ++ B ++ " when " ++ B ++ " =/= nil, " ++ B ++ " =/= false -> " ++ B ++ ";\n" ++ Cpad ++ "_ ->\n" ++ Bpad), Pfxs),
                        al_cons(("\n" ++ Pad ++ "end"), RevSfxs)
                    )
            end
    end.

%% Tail-recursively fold inner `and`/`or` frames inline while <= 96 chars with no newline, then switch to O(N) multiline assembly.
% local
% -spec xar_erl_andor_fold(any(), string()) -> string().
xar_erl_andor_fold(Frames, Acc) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            Fr = al_car(Frames),
            Kind = al_at(Fr, 0),
            A = al_at(Fr, 1),
            B = al_at(Fr, 2),
            Pad = al_at(Fr, 3),
            Cpad = al_at(Fr, 4),
            Bpad = al_at(Fr, 5),
            CanInline = ((al_len(Acc) =< 96) andalso (string_find(Acc, "\n", 0) < 0)),
            Inline = case al_truthy(CanInline) of
                true ->
                    case (Kind =:= 'and') of
                        true -> ("case " ++ A ++ " of true -> " ++ Acc ++ "; false -> nil end");
                        false -> ("case " ++ A ++ " of " ++ B ++ " when " ++ B ++ " =/= nil, " ++ B ++ " =/= false -> " ++ B ++ "; _ -> " ++ Acc ++ " end")
                    end;
                false -> ""
            end,
            case (al_truthy(CanInline) andalso (al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
                true -> xar_erl_andor_fold(al_cdr(Frames), Inline);
                false ->
                    Pfx = case (Kind =:= 'and') of
                        true -> ("case " ++ xar_indent_cont(A, Pad) ++ " of\n" ++ Cpad ++ "true ->\n" ++ Bpad);
                        false -> ("case " ++ A ++ " of\n" ++ Cpad ++ B ++ " when " ++ B ++ " =/= nil, " ++ B ++ " =/= false -> " ++ B ++ ";\n" ++ Cpad ++ "_ ->\n" ++ Bpad)
                    end,
                    Sfx = case (Kind =:= 'and') of
                        true -> (";\n" ++ Cpad ++ "false -> nil\n" ++ Pad ++ "end");
                        false -> ("\n" ++ Pad ++ "end")
                    end,
                    xar_erl_andor_ml_fold(al_cdr(Frames), Acc, [Pfx], [Sfx])
            end
    end.

%% Tail-recursively evaluate `and`/`or` operands left-to-right and collect wrapper frames.
% local
% -spec xar_erl_andor_fwd(string(), any(), any(), any(), integer(), integer(), integer(), any()) -> any().
xar_erl_andor_fwd(Hn, Args, Env, Stbl, Lvl, Idx, BtStart, Frames) ->
    Pad = xar_erl_indent(Lvl),
    Cpad = xar_erl_indent(al_wrap((Lvl + 1))),
    Bpad = xar_erl_indent(al_wrap((Lvl + 2))),
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> {values, xar_erl_andor_fold(
    Frames,
    case (Hn =:= "and") of
        true -> "true";
        false -> "nil"
    end
), xar_erl_env_used(Env)};
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> {values, S, U1} = xar_erl_expr(al_car(Args), Env, Stbl, nil, Lvl),
            {values, xar_erl_andor_fold(Frames, S), U1};
            false -> case (Idx >= BtStart) of
                true -> {values, Parts, U1_1} = xar_erl_expr_list(Args, Env, Stbl, nil),
                Op = case (Hn =:= "and") of
                    true -> "andalso";
                    false -> "orelse"
                end,
                S_1 = xar_indent_cont(xar_fmt_bin_chain(Parts, Op, "    ", 96), Pad),
                {values, xar_erl_andor_fold(Frames, S_1), U1_1};
                false -> case (Hn =:= "and") of
                    true -> {values, Cstr, U1_2} = xar_erl_cond(al_car(Args), Env, Stbl),
                    xar_erl_andor_fwd(
                        Hn,
                        al_cdr(Args),
                        xar_erl_env_with_used(Env, U1_2),
                        Stbl,
                        al_wrap((Lvl + 2)),
                        al_wrap((Idx + 1)),
                        BtStart,
                        al_cons(al_vec(['and', Cstr, "", Pad, Cpad, Bpad]), Frames)
                    );
                    false -> {values, Fstr, U1_3} = xar_erl_expr(al_car(Args), Env, Stbl, nil, Lvl),
                    {values, Vnm, Env1} = xar_erl_fresh_tmp("AlOr", xar_erl_env_with_used(Env, U1_3)),
                    xar_erl_andor_fwd(
                        Hn,
                        al_cdr(Args),
                        Env1,
                        Stbl,
                        al_wrap((Lvl + 2)),
                        al_wrap((Idx + 1)),
                        BtStart,
                        al_cons(al_vec(['or', Fstr, Vnm, Pad, Cpad, Bpad]), Frames)
                    )
                end
            end
        end
    end.

%% and / or in value position (preserves Alien deciding-operand semantics)
xar_erl_render_andor(Hn, Args, Env, Stbl, Lvl) ->
    Fargs = xar_flatten_andor_args(Hn, Args, Env),
    BtStart = xar_erl_bool_tail_start(Fargs, Env, 0, -1),
    xar_erl_andor_fwd(Hn, Fargs, Env, Stbl, Lvl, 0, BtStart, nil).

%% case (Alien multi-key equality dispatch)
xar_erl_case_guard_list(Vnm, Keys, Kw, Acc) ->
    case (not (is_list(Keys) andalso Keys =/= [])) of
        true -> string_join(lists:reverse(Acc), "; ");
        false ->
            xar_erl_case_guard_list(
                Vnm,
                al_cdr(Keys),
                Kw,
                al_cons((Vnm ++ " =:= " ++ xar_erl_render_quote(al_car(Keys), Kw)), Acc)
            )
    end.

%% Render `(case ...)` datum arms into Erlang `case` clauses, using `when V =:= ...` guards for multi-key clauses and stopping at defaults.
xar_erl_render_case_clauses(Clauses, Env, Stbl, Lvl, HasDef, Acc) ->
    case ((not (is_list(Clauses) andalso Clauses =/= [])) orelse al_truthy(HasDef)) of
        true ->
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            FinalAcc = case al_truthy(HasDef) of
                true -> Acc;
                false -> al_cons((Cpad ++ "_ -> nil"), Acc)
            end,
            {values, lists:reverse(FinalAcc), xar_erl_env_used(Env)};
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_erl_render_case_clauses(Rem, Env, Stbl, Lvl, HasDef, Acc);
                false ->
                    Kpat = al_car(Cl),
                    Body = case al_null(al_cdr(Cl)) of
                        true -> [nil];
                        false -> al_cdr(Cl)
                    end,
                    Cpad_1 = xar_indent(al_wrap((Lvl + 1))),
                    Kw = xar_erl_env_kw(Env),
                    case al_truthy(xar_case_default_p(Kpat)) of
                        true -> {values, Bstr, U1} = xar_erl_render_body(Body, Env, Stbl, true, al_wrap((Lvl + 1))),
                        xar_erl_render_case_clauses(
                            nil,
                            xar_erl_env_with_used(Env, U1),
                            Stbl,
                            Lvl,
                            true,
                            al_cons((Cpad_1 ++ "_ -> " ++ Bstr), Acc)
                        );
                        false -> case al_null(xar_case_keys(Kpat)) of
                            true -> xar_erl_render_case_clauses(Rem, Env, Stbl, Lvl, nil, Acc);
                            false -> Keys = xar_case_keys(Kpat),
                            case al_null(al_cdr(Keys)) of
                                true ->
                                    Klit = xar_erl_render_quote(al_car(Keys), Kw),
                                    {values, Bstr_1, U1_1} = xar_erl_render_body(Body, Env, Stbl, true, al_wrap((Lvl + 1))),
                                    xar_erl_render_case_clauses(
                                        Rem,
                                        xar_erl_env_with_used(Env, U1_1),
                                        Stbl,
                                        Lvl,
                                        nil,
                                        al_cons((Cpad_1 ++ Klit ++ " -> " ++ Bstr_1), Acc)
                                    );
                                false ->
                                    {values, Vnm, Env1} = xar_erl_fresh_tmp("AlCase", Env),
                                    Grd = xar_erl_case_guard_list(Vnm, Keys, Kw, nil),
                                    {values, Bstr_2, U1_2} = xar_erl_render_body(Body, Env1, Stbl, true, al_wrap((Lvl + 1))),
                                    xar_erl_render_case_clauses(
                                        Rem,
                                        xar_erl_env_with_used(Env1, U1_2),
                                        Stbl,
                                        Lvl,
                                        nil,
                                        al_cons((Cpad_1 ++ Vnm ++ " when " ++ Grd ++ " -> " ++ Bstr_2), Acc)
                                    )
                            end
                        end
                    end
            end
    end.

%% Render `(case ...)` as an Erlang `case <scrut> of ... end` expression, falling back to `nil` when clauses are empty.
xar_erl_render_case(Scrut, Clauses, Env, Stbl, Lvl) ->
    {values, Sstr, U1} = xar_erl_expr(Scrut, Env, Stbl, nil, 0),
    Env1 = xar_erl_env_with_used(Env, U1),
    Pad = xar_indent(Lvl),
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> {values, ("begin _ = " ++ Sstr ++ ", nil end"), U1};
        false ->
            {values, Cls, U2} = xar_erl_render_case_clauses(Clauses, Env1, Stbl, Lvl, nil, nil),
            {values, ("case " ++ Sstr ++ " of\n" ++ string_join(Cls, ";\n") ++ "\n" ++ Pad ++ "end"), U2}
    end.

%% match (Alien structural/ADT pattern matching with :when guards and or-patterns)
xar_erl_pat_is_wild_p(Pat, Env, Stbl, IsAdt) ->
    case (Pat =:= '_') of
        true -> true;
        false -> case (Pat =:= 'else') of
            true -> true;
            false -> case (al_truthy(IsAdt) andalso (Pat =:= true)) of
                true -> true;
                false -> case is_atom(Pat) of
                    true -> Nm = al_str(Pat),
                    ((not (Nm =:= "nil")) andalso
                        (not (Nm =:= "t")) andalso
                        (not al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))));
                    false -> nil
                end
            end
        end
    end.

%% Emit Erlang `case` clauses for each expanded pattern alternative, placing guard-safe `:when` tests in `when` and user-call guards in body fallbacks.
xar_erl_render_match_alts(Alts, HasG, Guard, Body, RemClauses, Env, Stbl, IsAdt, Lvl, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> {values, Acc, xar_erl_env_used(Env)};
        false ->
            Pat = al_car(Alts),
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            {values, Pstr, Env1, _Pv} = xar_erl_render_pat(Pat, Env, Stbl, IsAdt, #{}),
            case (not al_truthy(HasG)) of
                true -> {values, Bstr, U2} = xar_erl_render_body(Body, Env1, Stbl, true, al_wrap((Lvl + 1))),
                xar_erl_render_match_alts(
                    al_cdr(Alts),
                    HasG,
                    Guard,
                    Body,
                    RemClauses,
                    xar_erl_env_with_used(Env, U2),
                    Stbl,
                    IsAdt,
                    Lvl,
                    al_cons((Cpad ++ Pstr ++ " -> " ++ Bstr), Acc)
                );
                false -> case al_truthy(xar_erl_guard_safe_p(Guard, Env1)) of
                    true -> {values, Gstr, U2_1} = xar_erl_guard_expr(Guard, Env1, Stbl),
                    {values, Bstr_1, U3} = xar_erl_render_body(Body, xar_erl_env_with_used(Env1, U2_1), Stbl, true, al_wrap((Lvl + 1))),
                    xar_erl_render_match_alts(
                        al_cdr(Alts),
                        HasG,
                        Guard,
                        Body,
                        RemClauses,
                        xar_erl_env_with_used(Env, U3),
                        Stbl,
                        IsAdt,
                        Lvl,
                        al_cons((Cpad ++ Pstr ++ " when " ++ Gstr ++ " -> " ++ Bstr_1), Acc)
                    );
                    false -> {values, Gstr_1, U2_2} = xar_erl_cond(Guard, Env1, Stbl),
                    Env2 = xar_erl_env_with_used(Env1, U2_2),
                    {values, Bstr_2, U3_1} = xar_erl_render_body(Body, Env2, Stbl, true, al_wrap((Lvl + 2))),
                    {values, Vnm, Env3} = xar_erl_fresh_tmp("AlVal", xar_erl_env_with_used(Env, U3_1)),
                    {values, Fstr, U4} = case (RemClauses =:= nil orelse RemClauses =:= []) of
                        true -> {values, "nil", xar_erl_env_used(Env3)};
                        false -> xar_erl_render_match_on_var(Vnm, RemClauses, Env3, Stbl, IsAdt, al_wrap((Lvl + 2)))
                    end,
                    Pbind = case (Pstr =:= "_") of
                        true -> Vnm;
                        false -> (Pstr ++ " = " ++ Vnm)
                    end,
                    Bpad = xar_indent(al_wrap((Lvl + 2))),
                    ClS = (Cpad ++ Pbind ++ " ->\n" ++ Bpad ++ "case " ++ Gstr_1 ++ " of\n" ++ Bpad ++ "    true -> " ++ Bstr_2 ++ ";\n" ++ Bpad ++ "    false -> " ++ Fstr ++ "\n" ++ Bpad ++ "end"),
                    xar_erl_render_match_alts(
                        al_cdr(Alts),
                        HasG,
                        Guard,
                        Body,
                        RemClauses,
                        xar_erl_env_with_used(Env, U4),
                        Stbl,
                        IsAdt,
                        Lvl,
                        al_cons(ClS, Acc)
                    )
                end
            end
    end.

%% Walk `(match ...)` clauses expanding `(or ...)` patterns, stopping after an unguarded wildcard, and appending `_ -> nil` if non-exhaustive.
xar_erl_render_match_clauses(Clauses, Env, Stbl, IsAdt, Lvl, HasWild, Acc) ->
    case ((not (is_list(Clauses) andalso Clauses =/= [])) orelse al_truthy(HasWild)) of
        true ->
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            FinalAcc = case al_truthy(HasWild) of
                true -> Acc;
                false -> al_cons((Cpad ++ "_ -> nil"), Acc)
            end,
            {values, lists:reverse(FinalAcc), xar_erl_env_used(Env)};
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_erl_render_match_clauses(Rem, Env, Stbl, IsAdt, Lvl, HasWild, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Alts = xar_erl_expand_or_pat(Pat),
                    WildNow = case (not al_truthy(HasG)) of
                        true ->
                            xar_erl_pat_is_wild_p(Pat, Env, Stbl, IsAdt);
                        false -> nil
                    end,
                    {values, Acc1, U1} = xar_erl_render_match_alts(Alts, HasG, Guard, Body, Rem, Env, Stbl, IsAdt, Lvl, Acc),
                    xar_erl_render_match_clauses(
                        case al_truthy(WildNow) of
                            true -> nil;
                            false -> Rem
                        end,
                        xar_erl_env_with_used(Env, U1),
                        Stbl,
                        IsAdt,
                        Lvl,
                        WildNow,
                        Acc1
                    )
            end
    end.

%% Emit a fallback `case Var of ... end` over remaining match clauses when a non-guard-safe `:when` predicate evaluates false.
xar_erl_render_match_on_var(Vnm, Clauses, Env, Stbl, IsAdt, Lvl) ->
    Pad = xar_indent(Lvl),
    {values, Cls, U1} = xar_erl_render_match_clauses(Clauses, Env, Stbl, IsAdt, Lvl, nil, nil),
    {values, ("case " ++ Vnm ++ " of\n" ++ string_join(Cls, ";\n") ++ "\n" ++ Pad ++ "end"), U1}.

%% Render `(match ...)` as a native Erlang `case` expression with ADT-aware pattern matching and `:when` guards.
xar_erl_render_match(Scrut, Clauses, Env, Stbl, Lvl) ->
    {values, Sstr, U1} = xar_erl_expr(Scrut, Env, Stbl, nil, 0),
    Env1 = xar_erl_env_with_used(Env, U1),
    Pad = xar_indent(Lvl),
    case (Clauses =:= nil orelse Clauses =:= []) of
        true -> {values, ("begin _ = " ++ Sstr ++ ", nil end"), U1};
        false ->
            IsAdt = xar_match_adt_in_p(Clauses, Env1, Stbl),
            {values, Cls, U2} = xar_erl_render_match_clauses(Clauses, Env1, Stbl, IsAdt, Lvl, nil, nil),
            {values, ("case " ++ Sstr ++ " of\n" ++ string_join(Cls, ";\n") ++ "\n" ++ Pad ++ "end"), U2}
    end.

%% recv-match -> native Erlang `receive ... after ... end`!
xar_erl_find_wild_clause(Clauses, Env, Stbl, IsAdt) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> nil;
        false ->
            Cl = al_car(Clauses),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    {values, Pat, HasG, _G, RawBody} = xar_split_match_clause(Cl),
                    case ((not al_truthy(HasG)) andalso al_truthy(xar_erl_pat_is_wild_p(Pat, Env, Stbl, IsAdt))) of
                        true ->
                            case (RawBody =:= nil orelse RawBody =:= []) of
                                true -> [nil];
                                false -> RawBody
                            end;
                        false -> xar_erl_find_wild_clause(al_cdr(Clauses), Env, Stbl, IsAdt)
                    end;
                false -> xar_erl_find_wild_clause(al_cdr(Clauses), Env, Stbl, IsAdt)
            end
    end.

%% Emit Erlang `receive` clauses for expanded `recv-match` patterns, falling back to a body check when a `:when` guard calls user functions.
xar_erl_render_recv_alts(Alts, HasG, Guard, Body, WildBody, Env, Stbl, IsAdt, Lvl, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> {values, Acc, xar_erl_env_used(Env)};
        false ->
            Pat = al_car(Alts),
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            {values, Pstr, Env1, _Pv} = xar_erl_render_pat(Pat, Env, Stbl, IsAdt, #{}),
            case (not al_truthy(HasG)) of
                true -> {values, Bstr, U2} = xar_erl_render_body(Body, Env1, Stbl, true, al_wrap((Lvl + 1))),
                xar_erl_render_recv_alts(
                    al_cdr(Alts),
                    HasG,
                    Guard,
                    Body,
                    WildBody,
                    xar_erl_env_with_used(Env, U2),
                    Stbl,
                    IsAdt,
                    Lvl,
                    al_cons((Cpad ++ Pstr ++ " -> " ++ Bstr), Acc)
                );
                false -> case al_truthy(xar_erl_guard_safe_p(Guard, Env1)) of
                    true -> {values, Gstr, U2_1} = xar_erl_guard_expr(Guard, Env1, Stbl),
                    {values, Bstr_1, U3} = xar_erl_render_body(Body, xar_erl_env_with_used(Env1, U2_1), Stbl, true, al_wrap((Lvl + 1))),
                    xar_erl_render_recv_alts(
                        al_cdr(Alts),
                        HasG,
                        Guard,
                        Body,
                        WildBody,
                        xar_erl_env_with_used(Env, U3),
                        Stbl,
                        IsAdt,
                        Lvl,
                        al_cons((Cpad ++ Pstr ++ " when " ++ Gstr ++ " -> " ++ Bstr_1), Acc)
                    );
                    false -> {values, Gstr_1, U2_2} = xar_erl_cond(Guard, Env1, Stbl),
                    Env2 = xar_erl_env_with_used(Env1, U2_2),
                    {values, Bstr_2, U3_1} = xar_erl_render_body(Body, Env2, Stbl, true, al_wrap((Lvl + 2))),
                    {values, Fstr, U4} = case (not (WildBody =:= nil orelse WildBody =:= [])) of
                        true -> xar_erl_render_body(WildBody, xar_erl_env_with_used(Env, U3_1), Stbl, true, al_wrap((Lvl + 2)));
                        false -> {values, "error(invalid_message)", U3_1}
                    end,
                    Bpad = xar_indent(al_wrap((Lvl + 2))),
                    ClS = (Cpad ++ Pstr ++ " ->\n" ++ Bpad ++ "case " ++ Gstr_1 ++ " of\n" ++ Bpad ++ "    true -> " ++ Bstr_2 ++ ";\n" ++ Bpad ++ "    false -> " ++ Fstr ++ "\n" ++ Bpad ++ "end"),
                    xar_erl_render_recv_alts(
                        al_cdr(Alts),
                        HasG,
                        Guard,
                        Body,
                        WildBody,
                        xar_erl_env_with_used(Env, U4),
                        Stbl,
                        IsAdt,
                        Lvl,
                        al_cons(ClS, Acc)
                    )
                end
            end
    end.

%% Walk `recv-match` pattern clauses, expanding `(or ...)` patterns and rendering each into Erlang `receive` arms.
xar_erl_render_recv_clauses(Clauses, WildBody, Env, Stbl, IsAdt, Lvl, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_erl_render_recv_clauses(Rem, WildBody, Env, Stbl, IsAdt, Lvl, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    Alts = xar_erl_expand_or_pat(Pat),
                    {values, Acc1, U1} = xar_erl_render_recv_alts(Alts, HasG, Guard, Body, WildBody, Env, Stbl, IsAdt, Lvl, Acc),
                    xar_erl_render_recv_clauses(Rem, WildBody, xar_erl_env_with_used(Env, U1), Stbl, IsAdt, Lvl, Acc1)
            end
    end.

%% Render `(recv-match ...)` as a native Erlang `receive ... [after Timeout -> ...] end` block.
xar_erl_render_recv_match(Args, Env, Stbl, Lvl) ->
    {values, Pcls, HasAfter, ToE, Abody} = xar_split_recv_clauses(Args, nil),
    case ((Pcls =:= nil orelse Pcls =:= []) andalso (not al_truthy(HasAfter))) of
        true -> {values, "nil", xar_erl_env_used(Env)};
        false ->
            IsAdt = xar_match_adt_in_p(Pcls, Env, Stbl),
            WildBody = xar_erl_find_wild_clause(Pcls, Env, Stbl, IsAdt),
            Pad = xar_indent(Lvl),
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            {values, Cls, U1} = xar_erl_render_recv_clauses(Pcls, WildBody, Env, Stbl, IsAdt, Lvl, nil),
            Env1 = xar_erl_env_with_used(Env, U1),
            Pstr = case (Cls =:= nil orelse Cls =:= []) of
                true -> "";
                false -> ("\n" ++ string_join(Cls, ";\n"))
            end,
            case (not al_truthy(HasAfter)) of
                true -> {values, ("receive" ++ Pstr ++ "\n" ++ Pad ++ "end"), U1};
                false ->
                    {values, Tstr, U2} = xar_erl_expr(ToE, Env1, Stbl, nil, 0),
                    {values, Astr, U3} = xar_erl_render_body(Abody, xar_erl_env_with_used(Env1, U2), Stbl, true, al_wrap((Lvl + 1))),
                    {values, ("receive" ++ Pstr ++ "\n" ++ Pad ++ "after " ++ Tstr ++ " ->\n" ++ Cpad ++ Astr ++ "\n" ++ Pad ++ "end"), U3}
            end
    end.

%% Pair alternating key/value expressions into `K => V` entries for an Erlang `#{...}` map literal.
% -spec xar_erl_map_pairs(xar_strlist(), xar_strlist()) -> xar_strlist().
xar_erl_map_pairs(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V = al_list_head_or(al_cdr(Vals), "nil"),
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            xar_erl_map_pairs(Rem, al_cons((K ++ " => " ++ V), Acc))
    end.

%% Render `(spawn fn [args])` as an Erlang `spawn(fun() -> ... end)` expression, unboxing literal `(list ...)` arg lists directly.
xar_erl_render_spawn(Args, Env, Stbl) ->
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> {values, "spawn(fun() -> nil end)", xar_erl_env_used(Env)};
        false -> case (N =:= 1) of
            true -> FnE = al_car(Args),
            case (is_atom(FnE) andalso al_null(maps:get(al_str(FnE), xar_erl_env_rmap(Env), nil))) of
                true -> {values, ("spawn(fun() -> " ++ xar_erl_resolve_call_target(al_str(FnE), Env, Stbl) ++ "() end)"), xar_erl_env_used(Env)};
                false ->
                    {values, Fs, U1} = xar_erl_expr(FnE, Env, Stbl, nil, 0),
                    {values, ("spawn(fun() -> (" ++ Fs ++ ")() end)"), U1}
            end;
            false -> FnE_1 = al_car(Args),
            Alst = al_car(al_cdr(Args)),
            case ((is_list(Alst) andalso Alst =/= []) andalso
                is_atom(al_car(Alst)) andalso
                (al_car(Alst) =:= list) andalso
                al_truthy(xar_proper_list_p(al_cdr(Alst)))) of
                true ->
                    {values, Avals, U1_1} = xar_erl_expr_list(al_cdr(Alst), Env, Stbl, nil),
                    case (is_atom(FnE_1) andalso al_null(maps:get(al_str(FnE_1), xar_erl_env_rmap(Env), nil))) of
                        true -> {values, ("spawn(fun() -> " ++ xar_erl_resolve_call_target(al_str(FnE_1), Env, Stbl) ++ "(" ++ string_join(Avals, ", ") ++ ") end)"), U1_1};
                        false ->
                            {values, Fs_1, U2} = xar_erl_expr(FnE_1, xar_erl_env_with_used(Env, U1_1), Stbl, nil, 0),
                            {values, ("spawn(fun() -> (" ++ Fs_1 ++ ")(" ++ string_join(Avals, ", ") ++ ") end)"), U2}
                    end;
                false ->
                    {values, Fs_2, U1_2} = xar_erl_expr(FnE_1, Env, Stbl, nil, 0),
                    {values, As, U2_1} = xar_erl_expr(Alst, xar_erl_env_with_used(Env, U1_2), Stbl, nil, 0),
                    {values, ("spawn(fun() -> al_apply(" ++ Fs_2 ++ ", " ++ As ++ ") end)"), U2_1}
            end
        end
    end.

%% Render any Alien expression to Erlang syntax (atoms, vars, zero-field ADTs, `defvar` thunks, `fun f/n` refs, higher-order calls) threading used vars.
xar_erl_expr(Expr, Env, Stbl, InSeq, Lvl) ->
    Kw = xar_erl_env_kw(Env),
    U = xar_erl_env_used(Env),
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> {values, xar_t18_expr(Expr, Env, Stbl, "erl"), U};
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> {values, "nil", U};
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_erl_env_rmap(Env), nil))) of
                true -> {values, "true", U};
                false -> case is_number(Expr) of
                    true -> {values, al_str(Expr), U};
                    false -> case is_float(Expr) of
                        true -> {values, xar_erl_f64_lit(Expr), U};
                        false -> case is_list(Expr) of
                            true -> {values, xar_erl_escape_str(Expr), U};
                            false -> case is_atom(Expr) of
                                true -> Raw = al_str(Expr),
                                Lhit = maps:get(Raw, xar_erl_env_rmap(Env), nil),
                                case (not (Lhit =:= nil orelse Lhit =:= [])) of
                                    true -> {values, Lhit, U};
                                    false -> case (Raw =:= "nil") of
                                        true -> {values, "nil", U};
                                        false -> case (Raw =:= "t") of
                                            true -> {values, "true", U};
                                            false -> case al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl)) of
                                                true -> {values, _Ak, _Bk, Vmem, _Tm} = xar_resolve_adt_var(Raw, Env, Stbl),
                                                {values, ("{" ++ xar_erl_adt_tag(Vmem, Kw) ++ "}"), U};
                                                false -> case (not al_null(xar_erl_lookup_var_def(Raw, Env))) of
                                                    true -> {values, (xar_erl_lookup_var_def(Raw, Env) ++ "()"), U};
                                                    false -> case (not al_null(xar_erl_lookup_fun_entry(Raw, Env, Stbl))) of
                                                        true -> Fe = xar_erl_lookup_fun_entry(Raw, Env, Stbl),
                                                        {values, ("fun " ++ al_car(Fe) ++ "/" ++ al_str(al_cdr(Fe))), U};
                                                        false -> {values, xar_erl_atom_lit(Raw, Kw), U}
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> case (not (is_list(Expr) andalso Expr =/= [])) of
                                    true -> {values, xar_erl_escape_str(format_sexp(Expr)), U};
                                    false -> case (not is_atom(al_car(Expr))) of
                                        true -> {values, Fs, U1} = xar_erl_expr(al_car(Expr), Env, Stbl, nil, 0),
                                        {values, Avals, U2} = xar_erl_expr_list(al_cdr(Expr), xar_erl_env_with_used(Env, U1), Stbl, nil),
                                        {values, ("(" ++ Fs ++ ")(" ++ string_join(Avals, ", ") ++ ")"), U2};
                                        false -> xar_erl_call_expr(Expr, Env, Stbl, InSeq, Lvl)
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Render one `xar-cge-m-cond` dispatch row as `pre` + comma-joined Erlang arguments + `suf`, threading used vars.
% local
xar_erl_m_call(Pre, Suf, Args, Env, Stbl) ->
    {values, Avals, U1} = xar_erl_expr_list(Args, Env, Stbl, nil),
    {values, (Pre ++ string_join(Avals, ", ") ++ Suf), U1}.

%% Render actor, higher-order and control calls while threading used variables.
% local
% -spec xar_erl_render_control_call(string(), any(), integer(), any(), any(), integer(), any(), any()) -> any().
xar_erl_render_control_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U) ->
    xar_cge_m_cond(
        Hn,
        N,
        xar_erl_m_call(Args, Env, Stbl),
        ("self")(0, "self"),
        ((Hn =:= "spawn"))(xar_erl_render_spawn(Args, Env, Stbl)),
        (("erlang:monitor(process, ")(")"))(1, "monitor"),
        ("erlang:demonitor")(1, "demonitor"),
        (((Hn =:= "send") andalso (N =:= 2)))(begin
            {values, P, U1} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, M, U2} = xar_erl_expr(al_car(al_cdr(Args)), xar_erl_env_with_used(Env, U1), Stbl, nil, 0),
            {values, ("(" ++ P ++ " ! " ++ M ++ ")"), U2}
        end),
        (((Hn =:= "recv") andalso (N =:= 0)))(begin
            {values, Mv, Env1} = xar_erl_fresh_tmp("AlMsg", Env),
            {values, ("receive " ++ Mv ++ " -> " ++ Mv ++ " end"), xar_erl_env_used(Env1)}
        end),
        (((Hn =:= "recv-timeout") andalso (N =:= 1)))(begin
            {values, Ms, U1_1} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, Mv_1, Env1_1} = xar_erl_fresh_tmp("AlMsg", xar_erl_env_with_used(Env, U1_1)),
            {values, ("receive " ++ Mv_1 ++ " -> " ++ Mv_1 ++ " after " ++ Ms ++ " -> nil end"), xar_erl_env_used(Env1_1)}
        end),
        ((Hn =:= "recv-match"))(xar_erl_render_recv_match(Args, Env, Stbl, Lvl)),
        ((Hn =:= "lambda"))(begin
            Params = case (is_list(Args) andalso Args =/= []) of
                true -> al_car(Args);
                false -> nil
            end,
            Rest = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                true -> al_cdr(Args);
                false -> [nil]
            end,
            {values, _HasRet, _RetTy, Body} = xar_split_defun_body(Rest),
            {values, Pnames, _Pt, _Pr, _Pu, Env1_2} = xar_erl_bind_params_ex(Params, nil, Env, Stbl, nil, nil, nil, nil),
            {values, Bstr, U1_2} = xar_erl_render_body(Body, Env1_2, Stbl, true, al_wrap((Lvl + 1))),
            {values, ("fun(" ++ string_join(Pnames, ", ") ++ ") -> " ++ Bstr ++ " end"), U1_2}
        end),
        (((Hn =:= "funcall") andalso (N >= 1)))(begin
            {values, Fs, U1_3} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, Avals0, U2_1} = xar_erl_expr_list(al_cdr(Args), xar_erl_env_with_used(Env, U1_3), Stbl, nil),
            Fcall = case (is_atom(al_car(Args)) andalso
                (not al_null(maps:get(al_str(al_car(Args)), xar_erl_env_rmap(Env), nil)))) of
                true -> Fs;
                false -> ("(" ++ Fs ++ ")")
            end,
            Avals = xar_erl_pack_rest_args(Avals0, xar_lamvar_call_k(al_car(Args), Stbl)),
            {values, (Fcall ++ "(" ++ string_join(Avals, ", ") ++ ")"), U2_1}
        end),
        ("al_apply")(2, "apply"),
        ((Hn =:= "values"))(begin
            {values, Avals_1, U1_4} = xar_erl_expr_list(Args, Env, Stbl, nil),
            case (Avals_1 =:= nil orelse Avals_1 =:= []) of
                true -> {values, "{values}", U1_4};
                false -> case al_null(al_cdr(Avals_1)) of
                    true -> {values, al_car(Avals_1), U1_4};
                    false -> {values, ("{values, " ++ string_join(Avals_1, ", ") ++ "}"), U1_4}
                end
            end
        end),
        ((Hn =:= "error"))(begin
            {values, Avals_2, U1_5} = xar_erl_expr_list(Args, Env, Stbl, nil),
            case (Avals_2 =:= nil orelse Avals_2 =:= []) of
                true -> {values, "error(alien_error)", U1_5};
                false -> case al_null(al_cdr(Avals_2)) of
                    true -> {values, ("error(" ++ al_car(Avals_2) ++ ")"), U1_5};
                    false -> {values, ("error({" ++ string_join(Avals_2, ", ") ++ "})"), U1_5}
                end
            end
        end),
        ((Hn =:= "catch-return"))(begin
            Cbody = case (Args =:= nil orelse Args =:= []) of
                true -> [nil];
                false -> Args
            end,
            {values, Bstr_1, U1_6} = xar_erl_render_body(Cbody, Env, Stbl, true, al_wrap((Lvl + 1))),
            {values, Rv, Env1_3} = xar_erl_fresh_tmp("AlRv", xar_erl_env_with_used(Env, U1_6)),
            Pad = xar_indent(Lvl),
            Cpad = xar_indent(al_wrap((Lvl + 1))),
            {values, ("try\n" ++ Cpad ++ Bstr_1 ++ "\n" ++ Pad ++ "catch\n" ++ Cpad ++ "throw:{al_return, " ++ Rv ++ "} -> " ++ Rv ++ "\n" ++ Pad ++ "end"), xar_erl_env_used(Env1_3)}
        end),
        ((Hn =:= "return-val"))(begin
            {values, Vstr, U1_7} = case (Args =:= nil orelse Args =:= []) of
                true -> {values, "nil", U};
                false -> xar_erl_expr(al_car(Args), Env, Stbl, nil, 0)
            end,
            {values, ("throw({al_return, " ++ Vstr ++ "})"), U1_7}
        end),
        (((Hn =:= "future") andalso (N >= 1)))(begin
            {values, Bstr_2, U1_8} = xar_erl_render_body(Args, Env, Stbl, true, al_wrap((Lvl + 1))),
            {values, ("al_future(fun() -> " ++ Bstr_2 ++ " end)"), U1_8}
        end),
        ("al_force")(1, "force"),
        (((Hn =:= "futurep") andalso (N =:= 1)))(begin
            {values, Xs, U1_9} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            case al_truthy(xar_atom_expr_p(al_car(Args))) of
                true -> {values, ("(is_tuple(" ++ Xs ++ ") andalso element(1, " ++ Xs ++ ") =:= al_future)"), U1_9};
                false -> {values, ("al_futurep(" ++ Xs ++ ")"), U1_9}
            end
        end),
        ("al_try")(1, "xa-try"),
        (((Hn =:= "setq") andalso (N =:= 2) andalso is_atom(al_car(Args))))(begin
            Katom = xar_erl_atom_lit(al_str(al_car(Args)), Kw),
            {values, Vs, U1_10} = xar_erl_expr(al_car(al_cdr(Args)), Env, Stbl, nil, 0),
            {values, Tv, Env1_4} = xar_erl_fresh_tmp("AlSet", xar_erl_env_with_used(Env, U1_10)),
            {values, ("begin " ++ Tv ++ " = " ++ Vs ++ ", _ = put(" ++ Katom ++ ", " ++ Tv ++ "), " ++ Tv ++ " end"), xar_erl_env_used(Env1_4)}
        end),
        (((Hn =:= "while") andalso (N >= 1)))(begin
            {values, Cs, U1_11} = xar_erl_cond(al_car(Args), Env, Stbl),
            {values, Bs, U2_2} = xar_erl_render_body(
                case al_null(al_cdr(Args)) of
                    true -> [nil];
                    false -> al_cdr(Args)
                end,
                xar_erl_env_with_used(Env, U1_11),
                Stbl,
                true,
                al_wrap((Lvl + 1))
            ),
            {values, ("al_while(fun() -> " ++ Cs ++ " end, fun() -> " ++ Bs ++ " end)"), U2_2}
        end),
        t(xar_erl_render_numeric_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U))
    ).

%% Render arithmetic and predicates before considering collections and user calls.
% local
% -spec xar_erl_render_numeric_call(string(), any(), integer(), any(), any(), integer(), any(), any()) -> any().
xar_erl_render_numeric_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U) ->
    xar_cge_m_cond(
        Hn,
        N,
        xar_erl_m_call(Args, Env, Stbl),
        (case al_truthy(xar_str_eq2(Hn, "/", "fx/")) of true -> (N >= 2); false -> nil end)(begin
            {values, Avals, U1} = xar_erl_expr_list(Args, Env, Stbl, nil),
            Res = xar_render_helper_fold("al_div", al_cdr(Avals), al_car(Avals)),
            {values, case (Hn =:= "fx/") of
            true -> ("al_wrap(" ++ Res ++ ")");
            false -> Res
        end, U1}
        end),
        (case al_truthy(xar_str_eq2(Hn, "mod", "fxmod")) of true -> (N >= 2); false -> nil end)(begin
            {values, Avals_1, U1_1} = xar_erl_expr_list(Args, Env, Stbl, nil),
            {values, xar_render_helper_fold("al_mod", al_cdr(Avals_1), al_car(Avals_1)), U1_1}
        end),
        ((not al_null(xar_erl_infix_op(Hn))))(begin
            Op = xar_erl_infix_op(Hn),
            Wrap = xar_fx_wrap_op_p(Hn),
            case (N =:= 0) of
                true -> case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
                    true -> {values, "0", U};
                    false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                        true -> {values, "1", U};
                        false -> {values, "0", U}
                    end
                end;
                false -> case (N =:= 1) of
                    true -> {values, A0, U1_2} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
                    case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
                        true -> R = ("(-" ++ xar_wrap_recv(A0) ++ ")"),
                        {values, case al_truthy(Wrap) of
            true -> ("al_wrap(" ++ R ++ ")");
            false -> R
        end, U1_2};
                        false -> {values, A0, U1_2}
                    end;
                    false -> case (al_truthy(xar_str_eq2(Hn, "fxshl", "fxshr")) andalso (N =:= 2)) of
                        true -> {values, A0_1, U1_3} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
                        A1Ast = al_car(al_cdr(Args)),
                        {values, A1, U2} = xar_erl_expr(A1Ast, xar_erl_env_with_used(Env, U1_3), Stbl, nil, 0),
                        Rhs = case (is_number(A1Ast) andalso (A1Ast >= 0) andalso (A1Ast =< 63)) of
                            true -> A1;
                            false -> ("(" ++ A1 ++ " band 63)")
                        end,
                        R_1 = ("(" ++ A0_1 ++ " " ++ Op ++ " " ++ Rhs ++ ")"),
                        {values, case al_truthy(Wrap) of
            true -> ("al_wrap(" ++ R_1 ++ ")");
            false -> R_1
        end, U2};
                        false -> {values, Avals_2, U1_4} = xar_erl_expr_list(Args, Env, Stbl, nil),
                        R_2 = xar_erl_fold_bin(Op, al_cdr(Avals_2), al_car(Avals_2)),
                        {values, case al_truthy(Wrap) of
            true -> ("al_wrap(" ++ R_2 ++ ")");
            false -> R_2
        end, U1_4}
                    end
                end
            end
        end),
        ((not al_null(xar_erl_cmp_op(Hn))))(begin
            Op_1 = xar_erl_cmp_op(Hn),
            case (N < 2) of
                true -> {values, "true", U};
                false ->
                    {values, Avals_3, U1_5} = xar_erl_expr_list(Args, Env, Stbl, nil),
                    {values, xar_erl_fold_cmp(Op_1, Avals_3, nil), U1_5}
            end
        end),
        (((Hn =:= "null") andalso (N =:= 1)))(begin
            {values, A0_2, U1_6} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            case al_truthy(xar_atom_expr_p(al_car(Args))) of
                true -> {values, ("(" ++ A0_2 ++ " =:= nil orelse " ++ A0_2 ++ " =:= [])"), U1_6};
                false -> {values, ("al_null(" ++ A0_2 ++ ")"), U1_6}
            end
        end),
        (((Hn =:= "pairp") andalso (N =:= 1)))(begin
            {values, A0_3, U1_7} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            case al_truthy(xar_atom_expr_p(al_car(Args))) of
                true -> {values, ("(is_list(" ++ A0_3 ++ ") andalso " ++ A0_3 ++ " =/= [])"), U1_7};
                false -> {values, ("al_pairp(" ++ A0_3 ++ ")"), U1_7}
            end
        end),
        ("is_number")(1, "numberp"),
        ("is_float")(1, "f64p"),
        ("is_atom")(1, "symbolp"),
        ("is_list")(1, "stringp"),
        ("is_map")(1, "mapp"),
        ("is_pid")(1, "pidp"),
        ("al_vecp")(1, "pvecp"),
        ((((Hn =:= "vecp") orelse
                (Hn =:= "i64-vecp") orelse
                (Hn =:= "f64-vecp") orelse
                (Hn =:= "f32-vecp") orelse
                (Hn =:= "i32-vecp") orelse
                (Hn =:= "u8-vecp")) andalso
            (N =:= 1)))(begin
            {values, A0_4, U1_8} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            case al_truthy(xar_atom_expr_p(al_car(Args))) of
                true -> {values, ("(is_tuple(" ++ A0_4 ++ ") andalso element(1, " ++ A0_4 ++ ") =:= al_vec)"), U1_8};
                false -> {values, ("al_vecp(" ++ A0_4 ++ ")"), U1_8}
            end
        end),
        t(xar_erl_render_collection_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U))
    ).

%% Render collections, conversions, ADT constructors and the final scoped call fallback.
% local
% -spec xar_erl_render_collection_call(string(), any(), integer(), any(), any(), integer(), any(), any()) -> any().
xar_erl_render_collection_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U) ->
    xar_cge_m_cond(
        Hn,
        N,
        xar_erl_m_call(Args, Env, Stbl),
        (((Hn =:= "cons") andalso (N =:= 2)))(begin
            {values, Cnt, Hs, Tail} = xar_peel_cons_chain(al_cons(cons, Args), Env, nil, 0),
            case (Cnt >= 16) of
                true ->
                    {values, Hstrs, U1} = xar_erl_expr_list(Hs, Env, Stbl, nil),
                    case ((Tail =:= nil orelse Tail =:= []) orelse
                        ((is_list(Tail) andalso Tail =/= []) andalso
                            is_atom(al_car(Tail)) andalso
                            (al_car(Tail) =:= quote) andalso
                            al_null(al_car(al_cdr(Tail))))) of
                        true -> {values, ("[" ++ string_join(Hstrs, ", ") ++ "]"), U1};
                        false ->
                            {values, Tl, U2} = xar_erl_expr(Tail, xar_erl_env_with_used(Env, U1), Stbl, nil, 0),
                            {values, xar_wrap_cons_chain("al_cons(", ", ", ")", Hstrs, Tl), U2}
                    end;
                false ->
                    {values, H, U1_1} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
                    TlAst = al_car(al_cdr(Args)),
                    case ((TlAst =:= nil orelse TlAst =:= []) orelse
                        ((is_list(TlAst) andalso TlAst =/= []) andalso
                            is_atom(al_car(TlAst)) andalso
                            (al_car(TlAst) =:= quote) andalso
                            al_null(al_car(al_cdr(TlAst))))) of
                        true -> {values, ("[" ++ H ++ "]"), U1_1};
                        false -> case ((is_list(TlAst) andalso TlAst =/= []) andalso
                            is_atom(al_car(TlAst)) andalso
                            al_truthy(xar_str_eq2(al_str(al_car(TlAst)), "list", "cons"))) of
                            true -> {values, Tl_1, U2_1} = xar_erl_expr(TlAst, xar_erl_env_with_used(Env, U1_1), Stbl, nil, 0),
                            {values, ("[" ++ H ++ " | " ++ Tl_1 ++ "]"), U2_1};
                            false -> {values, Tl_2, U2_2} = xar_erl_expr(TlAst, xar_erl_env_with_used(Env, U1_1), Stbl, nil, 0),
                            {values, ("al_cons(" ++ H ++ ", " ++ Tl_2 ++ ")"), U2_2}
                        end
                    end
            end
        end),
        ("al_car")(1, "car"),
        ("al_cdr")(1, "cdr"),
        (("al_car(al_cdr(")("))"))(1, "cadr"),
        (("al_cdr(al_cdr(")("))"))(1, "cddr"),
        ((Hn =:= "list"))(begin
            {values, Avals, U1_2} = xar_erl_expr_list(Args, Env, Stbl, nil),
            {values, xar_erl_fmt_delim("[", "]", Avals, Lvl, 100), U1_2}
        end),
        ((Hn =:= "vec"))(begin
            {values, Avals_1, U1_3} = xar_erl_expr_list(Args, Env, Stbl, nil),
            {values, xar_erl_fmt_delim("al_vec([", "])", Avals_1, Lvl, 100), U1_3}
        end),
        ("al_nth")(2, "nth"),
        ("lists:reverse")(1, "reverse"),
        (((Hn =:= "append") andalso (N =:= 2)))(begin
            {values, A, U1_4} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, B, U2_3} = xar_erl_expr(al_car(al_cdr(Args)), xar_erl_env_with_used(Env, U1_4), Stbl, nil, 0),
            {values, ("(" ++ A ++ " ++ " ++ B ++ ")"), U2_3}
        end),
        (((Hn =:= "make-map") andalso (N =:= 0)))({values, "#{}", U}),
        ((Hn =:= "map"))(case (Args =:= nil orelse Args =:= []) of
            true -> {values, "#{}", U};
            false ->
                {values, Avals_2, U1_5} = xar_erl_expr_list(Args, Env, Stbl, nil),
                {values, ("#{" ++ string_join(xar_erl_map_pairs(Avals_2, nil), ", ") ++ "}"), U1_5}
        end),
        (case al_truthy(xar_str_eq2(Hn, "map-get", "get")) of true -> (N =:= 2); false -> nil end)(begin
            {values, M, U1_6} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, K, U2_4} = xar_erl_expr(al_car(al_cdr(Args)), xar_erl_env_with_used(Env, U1_6), Stbl, nil, 0),
            {values, ("maps:get(" ++ K ++ ", " ++ M ++ ", nil)"), U2_4}
        end),
        ("al_map_get_or")(3, "map-get-or", "get-or"),
        ("al_map_fold")(3, "map-fold"),
        ("al_vec_get_or")(3, "vec-get-or", "pvec-get-or"),
        ("al_list_head_or")(2, "list-head-or"),
        ("al_try_parse_lisp")(1, "try-parse-lisp"),
        (case al_truthy(xar_str_eq2(Hn, "map-has", "has")) of true -> (N =:= 2); false -> nil end)(begin
            {values, M_1, U1_7} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, K_1, U2_5} = xar_erl_expr(al_car(al_cdr(Args)), xar_erl_env_with_used(Env, U1_7), Stbl, nil, 0),
            {values, ("maps:is_key(" ++ K_1 ++ ", " ++ M_1 ++ ")"), U2_5}
        end),
        (((Hn =:= "map-put") andalso (N =:= 3)))(begin
            {values, Avals_3, U1_8} = xar_erl_expr_list(Args, Env, Stbl, nil),
            {values, ("maps:put(" ++ al_car(al_cdr(Avals_3)) ++ ", " ++ al_car(al_cdr(al_cdr(Avals_3))) ++ ", " ++ al_car(Avals_3) ++ ")"), U1_8}
        end),
        ("al_put")(3, "put"),
        (case al_truthy(xar_str_eq2(Hn, "map-del", "del")) of true -> (N =:= 2); false -> nil end)(begin
            {values, M_2, U1_9} = xar_erl_expr(al_car(Args), Env, Stbl, nil, 0),
            {values, K_2, U2_6} = xar_erl_expr(al_car(al_cdr(Args)), xar_erl_env_with_used(Env, U1_9), Stbl, nil, 0),
            {values, ("maps:remove(" ++ K_2 ++ ", " ++ M_2 ++ ")"), U2_6}
        end),
        ("maps:keys")(1, "map-keys"),
        (xar_str_eq2(Hn, "string-append", "cat"))(begin
            {values, Avals_4, U1_10} = xar_erl_expr_list(Args, Env, Stbl, nil),
            case (Avals_4 =:= nil orelse Avals_4 =:= []) of
                true -> {values, "\"\"", U1_10};
                false -> case al_null(al_cdr(Avals_4)) of
                    true -> {values, al_car(Avals_4), U1_10};
                    false -> {values, ("(" ++ string_join(Avals_4, " ++ ") ++ ")"), U1_10}
                end
            end
        end),
        ("al_str")(1, "str", "number-to-string", "symbol-to-string"),
        ("al_int")(1, "int", "string-to-number"),
        (((Hn =:= "f64") andalso (N =:= 1)))(begin
            A0Ast = al_car(Args),
            case (is_number(A0Ast) andalso
                (A0Ast >= -9223372036854775808) andalso
                (A0Ast =< 9223372036854775807)) of
                true -> {values, (al_str(A0Ast) ++ ".0"), U};
                false ->
                    {values, A0, U1_11} = xar_erl_expr(A0Ast, Env, Stbl, nil, 0),
                    {values, ("al_f64(" ++ A0 ++ ")"), U1_11}
            end
        end),
        ("trunc")(1, "f64->int"),
        ("math:floor")(1, "f64-floor"),
        ("math:ceil")(1, "f64-ceil"),
        ("al_f64_trunc")(1, "f64-trunc"),
        ("al_str")(1, "f64->str"),
        ("al_sym")(1, "string-to-symbol", "sym"),
        ("string:lowercase")(1, "string-downcase"),
        ("al_len")(1, "string-length", "vec-len", "pvec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"),
        ("al_at")(2, "at", "vec-ref", "pvec-ref", "char-code-at", "byte", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"),
        ("al_sub")(3, "sub", "slice", "substring"),
        ("al_vec")(1, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"),
        (("al_vec(lists:duplicate(")("))"))(2, "vec-make", "i64-vec-make", "f64-vec-make", "f32-vec-make", "i32-vec-make", "u8-vec-make"),
        ("al_vec_sum")(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"),
        (xar_t21a_erl_call_p(Hn, Env, Stbl))(xar_t21a_erl_call(Hn, Args, Env, Stbl)),
        (xar_adt_ctor_head_p(Hn, Env, Stbl))(begin
            {values, _Ak, _Bk, Vmem, _Tm} = xar_resolve_adt_var(Hn, Env, Stbl),
            {values, Avals_5, U1_12} = xar_erl_expr_list(Args, Env, Stbl, nil),
            Tag = xar_erl_adt_tag(Vmem, Kw),
            case (Avals_5 =:= nil orelse Avals_5 =:= []) of
                true -> {values, ("{" ++ Tag ++ "}"), U1_12};
                false -> {values, ("{" ++ Tag ++ ", " ++ string_join(Avals_5, ", ") ++ "}"), U1_12}
            end
        end),
        t(
            begin
                Target = xar_erl_resolve_call_target(Hn, Env, Stbl),
                Vk = xar_erl_lookup_var_macro(Hn, Env, Stbl),
                {values, Avals_6, U1_13} = xar_erl_expr_list(Args, Env, Stbl, nil),
                Fvals = case (Vk =:= nil orelse Vk =:= []) of
                    true -> Avals_6;
                    false -> xar_erl_pack_var_args(Avals_6, Vk, nil)
                end,
                {values, xar_erl_fmt_delim((Target ++ "("), ")", Fvals, Lvl, 100), U1_13}
            end
        )
    ).

%% Resolve Erlang local call shadowing and syntactic forms before runtime calls.
xar_erl_call_expr(Expr, Env, Stbl, InSeq, Lvl) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    Kw = xar_erl_env_kw(Env),
    U = xar_erl_env_used(Env),
    Lhit = maps:get(Hn, xar_erl_env_rmap(Env), nil),
    xar_cge_m_cond(
        Hn,
        N,
        xar_erl_m_call(Args, Env, Stbl),
        ((Hn =:= "__xar_t15_call"))(xar_t15_erl_render_call(Args, Env, Stbl, Lvl)),
        ((Hn =:= "__xar_t15_generic"))(xar_t15_erl_render_generic(Args, Env, Stbl, Lvl)),
        ((Hn =:= "__xar_t18b_dyn_pack"))(xar_t18b_erl_dyn_pack(Args, Env, Stbl)),
        ((Hn =:= "__xar_t18b_dyn_call"))(xar_t18b_erl_dyn_call(Args, Env, Stbl)),
        ((Hn =:= "__xar_t21_vecop"))(xar_t21_render_erl(Args, Env, Stbl)),
        (((not al_truthy(xar_special_head_p(Hn))) andalso (not (Lhit =:= nil orelse Lhit =:= []))))(begin
            {values, Avals0, U1} = xar_erl_expr_list(Args, Env, Stbl, nil),
            Avals = xar_erl_pack_rest_args(Avals0, xar_lamvar_call_k(Hd, Stbl)),
            {values, (Lhit ++ "(" ++ string_join(Avals, ", ") ++ ")"), U1}
        end),
        ((Hn =:= "quote"))({values, case (is_list(Args) andalso Args =/= []) of
            true -> xar_indent_cont(xar_erl_render_quote(al_car(Args), Kw), xar_indent(Lvl));
            false -> "nil"
        end, U}),
        ((Hn =:= "quasiquote"))(case (is_list(Args) andalso Args =/= []) of
            true -> xar_erl_render_qq(al_car(Args), Env, Stbl);
            false -> {values, "nil", U}
        end),
        ((Hn =:= "__xa_vec_lit"))(begin
            {values, Cnt, Inner} = xar_peel_singleton_vec(Expr, 0),
            case (Cnt >= 2) of
                true ->
                    {values, Is, U1_1} = xar_erl_expr(Inner, Env, Stbl, nil, 0),
                    {values, xar_repeat_wrap("al_vec([", "])", Cnt, Is), U1_1};
                false ->
                    {values, Avals_1, U1_2} = xar_erl_expr_list(Args, Env, Stbl, nil),
                    {values, xar_erl_fmt_delim("al_vec([", "])", Avals_1, Lvl, 100), U1_2}
            end
        end),
        ((Hn =:= "->>"))(xar_erl_expr(xar_desugar_thread(Args, Env), Env, Stbl, InSeq, Lvl)),
        ((Hn =:= "if"))(case (N < 2) of
            true -> {values, "nil", U};
            false ->
                xar_erl_render_if(
                    al_car(Args),
                    al_car(al_cdr(Args)),
                    case (N >= 3) of
                        true -> al_car(al_cdr(al_cdr(Args)));
                        false -> nil
                    end,
                    Env,
                    Stbl,
                    Lvl
                )
        end),
        ((Hn =:= "cond"))(xar_erl_render_cond_loop(Args, Env, Stbl, Lvl)),
        (xar_str_eq2(Hn, "and", "or"))(xar_erl_render_andor(Hn, Args, Env, Stbl, Lvl)),
        (((Hn =:= "not") andalso (N =:= 1)))(begin
            {values, S, U1_3} = xar_erl_cond(al_car(Args), Env, Stbl),
            {values, ("(not " ++ S ++ ")"), U1_3}
        end),
        (xar_str_eq2(Hn, "let", "par-let"))(case (not (is_list(Args) andalso Args =/= [])) of
            true -> {values, "nil", U};
            false ->
                xar_erl_render_let(
                    al_car(Args),
                    case al_null(al_cdr(Args)) of
                        true -> [nil];
                        false -> al_cdr(Args)
                    end,
                    (Hn =:= "par-let"),
                    Env,
                    Stbl,
                    InSeq,
                    Lvl
                )
        end),
        ((Hn =:= "let*"))(case (not (is_list(Args) andalso Args =/= [])) of
            true -> {values, "nil", U};
            false ->
                xar_erl_render_letstar(
                    al_car(Args),
                    case al_null(al_cdr(Args)) of
                        true -> [nil];
                        false -> al_cdr(Args)
                    end,
                    Env,
                    Stbl,
                    InSeq,
                    Lvl
                )
        end),
        (xar_str_eq2(Hn, "bind", "mv-let"))(case (N < 2) of
            true -> {values, "nil", U};
            false ->
                xar_erl_render_mvlet(
                    al_car(Args),
                    al_car(al_cdr(Args)),
                    case al_null(al_cdr(al_cdr(Args))) of
                        true -> [nil];
                        false -> al_cdr(al_cdr(Args))
                    end,
                    Env,
                    Stbl,
                    InSeq,
                    Lvl
                )
        end),
        ((Hn =:= "progn"))(xar_erl_render_body(Args, Env, Stbl, InSeq, Lvl)),
        ((Hn =:= "with-arena"))(begin
            Ilvl = case al_truthy(InSeq) of
                true -> Lvl;
                false -> al_wrap((Lvl + 1))
            end,
            {values, Bstr, U1_4} = xar_erl_render_body(Args, Env, Stbl, true, Ilvl),
            case al_truthy(InSeq) of
                true -> {values, ("% with-arena\n" ++ xar_indent(Ilvl) ++ Bstr), U1_4};
                false -> {values, ("begin\n" ++ xar_indent(Ilvl) ++ "% with-arena\n" ++ xar_indent(Ilvl) ++ Bstr ++ "\n" ++ xar_indent(Lvl) ++ "end"), U1_4}
            end
        end),
        ((Hn =:= "case"))(case (not (is_list(Args) andalso Args =/= [])) of
            true -> {values, "nil", U};
            false -> xar_erl_render_case(al_car(Args), al_cdr(Args), Env, Stbl, Lvl)
        end),
        ((Hn =:= "match"))(case (not (is_list(Args) andalso Args =/= [])) of
            true -> {values, "nil", U};
            false -> xar_erl_render_match(al_car(Args), al_cdr(Args), Env, Stbl, Lvl)
        end),
        t(xar_erl_render_control_call(Hn, Args, N, Env, Stbl, Lvl, Kw, U))
    ).

%% Render `requires` or `ensures` contract predicates as indented `al_assert(..., kind)` Erlang expressions.
xar_erl_render_asserts(Exprs, Kind, Env, Stbl, Acc) ->
    case (Exprs =:= nil orelse Exprs =:= []) of
        true -> {values, lists:reverse(Acc), xar_erl_env_used(Env)};
        false ->
            {values, Cs, U1} = xar_erl_cond(al_car(Exprs), Env, Stbl),
            xar_erl_render_asserts(
                al_cdr(Exprs),
                Kind,
                xar_erl_env_with_used(Env, U1),
                Stbl,
                al_cons(("    al_assert(" ++ Cs ++ ", \"" ++ Kind ++ "\")"), Acc)
            )
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_future(Thunk) ->
    Ref = make_ref(),
    Parent = self(),
    spawn(fun() -> Parent ! {Ref, Thunk()} end),
    {al_future, Ref}.

al_while(Cond, Body) ->
    case Cond() of
        true -> Body(), al_while(Cond, Body);
        false -> nil
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

al_futurep({al_future, _}) -> true;
al_futurep(_) -> false.

