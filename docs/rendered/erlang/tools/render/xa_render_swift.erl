% [Alien pure view (erlang) | 77 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_sw_indent/1, xar_sw_escape_str/1, xar_sk_sanitize_blk_cmt/1, xar_sk_make_optional/1, xar_sk_sym_cmt/1, xar_sk_collect_muts/2, xar_sk_sym_mut_p/4, xar_sw_kw_map/0, xar_sw_mod_ns/2, xar_sw_sanitize_ident/2, xar_sw_pascal_ident/2, xar_sw_member_ident/2, xar_sw_build_mangle/2, xar_sw_stbl_kw/1, xar_sw_env_empty/1, xar_sw_env_alloc/2, xar_sw_env_alloc_wild/2, xar_sw_env_apply_import/3, xar_sw_env_seed_top_defs/3, xar_sw_lookup_pascal/4, xar_sw_env_lookup/3, xar_sw_render_type_list/6, xar_sw_render_type_tp/5, xar_sw_render_type/4, xar_sw_int_lit/1, xar_sw_f64_lit/1, xar_sw_render_quote/1, xar_sw_wrap_recv/1, xar_sw_render_expr_list/4, xar_sw_bool_expr_p/3, xar_sw_render_cond/3, xar_sw_prescan_lookup/4, xar_sw_qual_type/4, xar_sw_render_qq/4, xar_sw_render_iife/3, xar_sw_render_expr/3]).

%% Return 4-space indentation for a Swift nesting level, fast-pathing depths 0..6.
% -spec xar_sw_indent(integer()) -> string().
xar_sw_indent(Lvl) ->
    xar_indent(Lvl).

%% Format a byte as a Swift `\u{NN}` scalar escape for ASCII control bytes or invalid UTF-8 bytes.
% local
% -spec xar_sw_u_byte(integer()) -> string().
xar_sw_u_byte(Cc) ->
    ("\\u{" ++ xar_hex_nibble(((Cc bsr 4) band 15)) ++ xar_hex_nibble((Cc band 15)) ++ "}").

%% Map ASCII control characters, quotes, and backslashes to canonical Swift string escapes.
% local
% -spec xar_sw_esc_ascii(integer()) -> string().
xar_sw_esc_ascii(Cc) ->
    case Cc of
        0 -> "\\0";
        9 -> "\\t";
        10 -> "\\n";
        13 -> "\\r";
        34 -> "\\\"";
        92 -> "\\\\";
        _ -> xar_sw_u_byte(Cc)
    end.

%% Tail-recursively build a Swift double-quoted string literal preserving valid UTF-8 and escaping control/raw bytes.
% local
% -spec xar_sw_escape_str_loop(string(), integer(), integer(), integer(), any()) -> string().
xar_sw_escape_str_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", xar_cge_flush(S, Seg, I, Acc)))));
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                        true ->
                            xar_sw_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_sw_esc_ascii(Cc), xar_cge_flush(S, Seg, I, Acc))
                            );
                        false -> xar_sw_escape_str_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                    end;
                false ->
                    K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_sw_escape_str_loop(S, al_wrap((I + K)), N, Seg, Acc);
                        false ->
                            xar_sw_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_sw_u_byte(Cc), xar_cge_flush(S, Seg, I, Acc))
                            )
                    end
            end
    end.

%% Wrap a byte string in a Swift double-quoted string literal safe against interpolation and raw bytes.
% -spec xar_sw_escape_str(string()) -> string().
xar_sw_escape_str(S) ->
    xar_sw_escape_str_loop(S, 0, al_len(S), 0, nil).

%% Neutralize both `*/` and `/*` (plus NUL/newlines/bad UTF-8) inside nested Swift/Kotlin block comments.
% local
% -spec xar_sk_sanitize_blk_loop(string(), integer(), integer(), integer(), any()) -> string().
xar_sk_sanitize_blk_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            case ((Acc =:= nil orelse Acc =:= []) andalso (Seg =:= 0)) of
                true -> S;
                false -> bytes_concat(lists:reverse(xar_cge_flush(S, Seg, I, Acc)))
            end;
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 0) orelse (Cc =:= 10) orelse (Cc =:= 13)) of
                true -> xar_sk_sanitize_blk_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((I + 1)),
                    al_cons(" ", xar_cge_flush(S, Seg, I, Acc))
                );
                false -> case ((al_wrap((I + 1)) < N) andalso
                    al_truthy(begin
                        D = al_at(S, al_wrap((I + 1))),
                        (((Cc =:= 42) andalso (D =:= 47)) orelse ((Cc =:= 47) andalso (D =:= 42)))
                    end)) of
                    true -> xar_sk_sanitize_blk_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        al_wrap((I + 1)),
                        al_cons(" ", xar_cge_flush(S, Seg, al_wrap((I + 1)), Acc))
                    );
                    false -> case al_truthy(xar_core_m_ls_ps_p(S, I, N, Cc)) of
                        true -> xar_sk_sanitize_blk_loop(
                            S,
                            al_wrap((I + 3)),
                            N,
                            al_wrap((I + 3)),
                            al_cons(" ", xar_cge_flush(S, Seg, I, Acc))
                        );
                        false -> case (Cc >= 128) of
                            true -> Bk = xar_cpp_bidi_len(S, I, N),
                            case (Bk > 0) of
                                true ->
                                    xar_sk_sanitize_blk_loop(
                                        S,
                                        al_wrap((I + Bk)),
                                        N,
                                        al_wrap((I + Bk)),
                                        al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                                    );
                                false ->
                                    K = xar_utf8_seq_len(S, I, N),
                                    case (K > 0) of
                                        true -> xar_sk_sanitize_blk_loop(S, al_wrap((I + K)), N, Seg, Acc);
                                        false ->
                                            xar_sk_sanitize_blk_loop(
                                                S,
                                                al_wrap((I + 1)),
                                                N,
                                                al_wrap((I + 1)),
                                                al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                                            )
                                    end
                            end;
                            false -> xar_sk_sanitize_blk_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                        end
                    end
                end
            end
    end.

%% Make text safe inside a Swift or Kotlin block comment (where `/*` nests).
% -spec xar_sk_sanitize_blk_cmt(string()) -> string().
xar_sk_sanitize_blk_cmt(S) ->
    xar_sk_sanitize_blk_loop(S, 0, al_len(S), 0, nil).

%% Skip a Swift/Kotlin nested `/* ... */` block comment starting right after its opening `/*`.
% local
% -spec xar_sk_skip_blk_cmt(string(), integer(), integer(), integer()) -> integer().
xar_sk_skip_blk_cmt(S, I, N, Cdepth) ->
    case ((Cdepth =< 0) orelse (I >= N)) of
        true -> I;
        false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "/*"))) of
            true -> xar_sk_skip_blk_cmt(S, al_wrap((I + 2)), N, al_wrap((Cdepth + 1)));
            false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "*/"))) of
                true -> xar_sk_skip_blk_cmt(S, al_wrap((I + 2)), N, al_wrap((Cdepth - 1)));
                false -> xar_sk_skip_blk_cmt(S, al_wrap((I + 1)), N, Cdepth)
            end
        end
    end.

%% Index of the first top-level ` /* ` trailing comment outside every `[...]`, `<...>`, and `(...)`
%% of rendered Swift/Kotlin type `s` (ignoring `->` and nested `/* ... */`), or -1.
% local
% -spec xar_sk_top_cmt(string(), integer(), integer(), integer()) -> integer().
xar_sk_top_cmt(S, I, N, Depth) ->
    case (I >= N) of
        true -> -1;
        false -> case ((Depth =:= 0) andalso (al_wrap((I + 4)) =< N) andalso al_truthy(string_eq_at(S, I, " /* "))) of
            true -> I;
            false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "/*"))) of
                true -> xar_sk_top_cmt(S, xar_sk_skip_blk_cmt(S, al_wrap((I + 2)), N, 1), N, Depth);
                false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "->"))) of
                    true -> xar_sk_top_cmt(S, al_wrap((I + 2)), N, Depth);
                    false -> case al_truthy(begin
                        C = al_at(S, I),
                        ((C =:= 91) orelse (C =:= 60) orelse (C =:= 40))
                    end) of
                        true -> xar_sk_top_cmt(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)));
                        false -> case al_truthy(begin
                            C_1 = al_at(S, I),
                            ((C_1 =:= 93) orelse (C_1 =:= 62) orelse (C_1 =:= 41))
                        end) of
                            true -> xar_sk_top_cmt(
                                S,
                                al_wrap((I + 1)),
                                N,
                                case (Depth > 0) of
                                    true -> al_wrap((Depth - 1));
                                    false -> 0
                                end
                            );
                            false -> xar_sk_top_cmt(S, al_wrap((I + 1)), N, Depth)
                        end
                    end
                end
            end
        end
    end.

%% True when `->` appears at top level (outside `[...]`, `<...>`, `(...)`, and `/* ... */`) in Swift/Kotlin type `s`.
% local
% -spec xar_sk_top_arrow_p(string(), integer(), integer(), integer()) -> boolean().
xar_sk_top_arrow_p(S, I, N, Depth) ->
    case (I >= N) of
        true -> nil;
        false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "/*"))) of
            true -> xar_sk_top_arrow_p(S, xar_sk_skip_blk_cmt(S, al_wrap((I + 2)), N, 1), N, Depth);
            false -> case ((al_wrap((I + 2)) =< N) andalso al_truthy(string_eq_at(S, I, "->"))) of
                true -> case (Depth =:= 0) of
                    true -> true;
                    false -> xar_sk_top_arrow_p(S, al_wrap((I + 2)), N, Depth)
                end;
                false -> case al_truthy(begin
                    C = al_at(S, I),
                    ((C =:= 91) orelse (C =:= 60) orelse (C =:= 40))
                end) of
                    true -> xar_sk_top_arrow_p(S, al_wrap((I + 1)), N, al_wrap((Depth + 1)));
                    false -> case al_truthy(begin
                        C_1 = al_at(S, I),
                        ((C_1 =:= 93) orelse (C_1 =:= 62) orelse (C_1 =:= 41))
                    end) of
                        true -> xar_sk_top_arrow_p(
                            S,
                            al_wrap((I + 1)),
                            N,
                            case (Depth > 0) of
                                true -> al_wrap((Depth - 1));
                                false -> 0
                            end
                        );
                        false -> xar_sk_top_arrow_p(S, al_wrap((I + 1)), N, Depth)
                    end
                end
            end
        end
    end.

%% Insert `?` on a rendered Swift/Kotlin type before any top-level trailing ` /* ... */` comment, avoiding `??`.
% -spec xar_sk_make_optional(string()) -> string().
xar_sk_make_optional(Inner) ->
    N = al_len(Inner),
    Cp = xar_sk_top_cmt(Inner, 0, N, 0),
    Base = case (Cp >= 0) of
        true -> al_sub(Inner, 0, Cp);
        false -> Inner
    end,
    Tail = case (Cp >= 0) of
        true -> al_sub(Inner, Cp, N);
        false -> ""
    end,
    Blen = al_len(Base),
    Opt = case al_truthy(xar_sk_top_arrow_p(Base, 0, Blen, 0)) of
        true -> ("(" ++ Base ++ ")?");
        false -> case ((Blen > 0) andalso (al_at(Base, al_wrap((Blen - 1))) =:= 63)) of
            true -> Base;
            false -> (Base ++ "?")
        end
    end,
    (Opt ++ Tail).

%% Format a Swift/Kotlin `/* 'a | 'b */` singleton symbol comment with nested `/*` and `*/` neutralized.
% -spec xar_sk_sym_cmt(any()) -> string().
xar_sk_sym_cmt(Names) ->
    Joined = string_join(xar_map_list(Names, fun(N) -> ("'" ++ N) end), " | "),
    (" /* " ++ xar_sk_sanitize_blk_cmt(Joined) ++ " */").

%% Pre-scan an AST form list to collect every `(setq sym ...)` target symbol string into a map for mutability checks.
% -spec xar_sk_collect_muts(any(), any()) -> map().
xar_sk_collect_muts(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            A = al_car(Forms),
            case is_atom(A) of
                true -> case (A =:= quote) of
                    true -> Acc;
                    false -> case ((A =:= setq) andalso al_pairp(al_cdr(Forms)) andalso is_atom(al_car(al_cdr(Forms)))) of
                        true -> S = al_str(al_car(al_cdr(Forms))),
                        Acc1 = case maps:is_key(S, Acc) of
                            true -> Acc;
                            false -> al_put(Acc, S, true)
                        end,
                        xar_sk_collect_muts(al_cdr(al_cdr(Forms)), Acc1);
                        false -> xar_sk_collect_muts(al_cdr(Forms), Acc)
                    end
                end;
                false -> case (is_list(A) andalso A =/= []) of
                    true -> xar_sk_collect_muts(al_cdr(Forms), xar_sk_collect_muts(A, Acc));
                    false -> xar_sk_collect_muts(al_cdr(Forms), Acc)
                end
            end
    end.

%% Check whether a local symbol is mutated by `setq` in `scope-forms`, using `stbl[key]` as an O(1) fast-path filter.
% -spec xar_sk_sym_mut_p(any(), any(), string(), any()) -> boolean().
xar_sk_sym_mut_p(Sym, ScopeForms, Key, Stbl) ->
    case (not is_atom(Sym)) of
        true -> nil;
        false ->
            M = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(Key, Stbl, nil)
            end,
            case (M =:= nil orelse M =:= []) of
                true -> maps:is_key(al_str(Sym), xar_sk_collect_muts(ScopeForms, #{}));
                false ->
                    (maps:is_key(al_str(Sym), M) andalso
                        maps:is_key(al_str(Sym), xar_sk_collect_muts(ScopeForms, #{})))
            end
    end.

%% Return the set of Swift reserved keywords escaped with backticks when used as identifiers.
% -spec xar_sw_kw_map() -> map().
xar_sw_kw_map() ->
    xar_list_to_set(
        [
            "associatedtype",
            "await",
            "class",
            "deinit",
            "enum",
            "extension",
            "fileprivate",
            "func",
            "import",
            "init",
            "inout",
            "internal",
            "let",
            "open",
            "operator",
            "private",
            "precedencegroup",
            "protocol",
            "public",
            "rethrows",
            "static",
            "struct",
            "subscript",
            "typealias",
            "var",
            "break",
            "case",
            "catch",
            "continue",
            "default",
            "defer",
            "do",
            "else",
            "fallthrough",
            "for",
            "guard",
            "if",
            "in",
            "repeat",
            "return",
            "throw",
            "switch",
            "where",
            "while",
            "Any",
            "as",
            "false",
            "is",
            "nil",
            "self",
            "Self",
            "super",
            "throws",
            "true",
            "try"
        ]
    ).

%% Ensure a Swift identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes keywords.
% local
% -spec xar_sw_fix_head(string(), any()) -> string().
xar_sw_fix_head(S, Kw) ->
    S1 = case ((al_len(S) =:= 0) orelse al_truthy(xar_go_all_under_p(S, 0, al_len(S)))) of
        true -> "v_";
        false -> S
    end,
    C0 = al_at(S1, 0),
    S2 = case ((C0 >= 48) andalso (C0 =< 57)) of
        true -> ("_" ++ S1);
        false -> S1
    end,
    case maps:is_key(S2, Kw) of
        true -> ("`" ++ S2 ++ "`");
        false -> S2
    end.

%% Sanitize each dot-separated segment of a module path into Swift PascalCase namespace segments.
% local
% -spec xar_sw_mod_pascal_segs(any(), any(), any()) -> string().
xar_sw_mod_pascal_segs(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xar_sw_mod_pascal_segs(al_cdr(Segs), Kw, al_cons(xar_sw_pascal_ident(al_car(Segs), Kw), Acc))
    end.

%% Convert a dotted Alien module name into its Swift PascalCase enum namespace identifier.
% -spec xar_sw_mod_ns(string(), any()) -> string().
xar_sw_mod_ns(Mlow, Kw) ->
    xar_sw_mod_pascal_segs(xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil), Kw, nil).

%% Compute the base lowerCamelCase Swift identifier for a raw symbol, preserving qualified `mod/member` paths.
% local
% -spec xar_sw_sanitize_ident_base(string(), any()) -> string().
xar_sw_sanitize_ident_base(Raw, Kw) ->
    case (Raw =:= "_") of
        true -> "_";
        false ->
            N = al_len(Raw),
            Sl = case ((Raw =:= "/") orelse
                (Raw =:= "fx/") orelse
                (Raw =:= "f64/") orelse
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
                    (xar_sw_mod_ns(string:lowercase(Pfx), Kw) ++ "." ++ xar_sw_sanitize_ident(Mem, Kw));
                false -> xar_sw_fix_head(xar_go_san_loop(Raw, 0, N, nil, nil), Kw)
            end
    end.

%% Look up the injective mangled Swift identifier via `scache`, `mg:` override, or base camelCase sanitization.
% -spec xar_sw_sanitize_ident(string(), any()) -> string().
xar_sw_sanitize_ident(Raw, Kw) ->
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
                        false -> xar_sw_sanitize_ident_base(Raw, Kw)
                    end
            end
    end.

%% Convert a raw Alien name into a keyword-safe PascalCase Swift type or generic parameter name.
% -spec xar_sw_pascal_ident(string(), any()) -> string().
xar_sw_pascal_ident(Raw, Kw) ->
    xar_sw_fix_head(xar_pascal_loop(Raw, 0, al_len(Raw), true, nil), Kw).

%% Convert a raw Alien identifier into a clean lowerCamelCase Swift enum case or field name.
% -spec xar_sw_member_ident(string(), any()) -> string().
xar_sw_member_ident(Raw, Kw) ->
    S = xar_go_san_loop(string:lowercase(Raw), 0, al_len(Raw), nil, nil),
    xar_sw_fix_head(S, Kw).

%% Strip surrounding backticks from a Swift identifier before appending a numeric disambiguation suffix.
% local
% -spec xar_sw_unquote_ident(string()) -> string().
xar_sw_unquote_ident(S) ->
    N = al_len(S),
    case ((N >= 2) andalso (al_at(S, 0) =:= 96) andalso (al_at(S, al_wrap((N - 1))) =:= 96)) of
        true -> al_sub(S, 1, al_wrap((N - 1)));
        false -> S
    end.

%% Precompute base Swift identifiers and a raw-to-base map in one pass for collision assignment.
% local
xar_sw_mangle_bases(Names, Kw, Bases, Bmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Bases, Bmap};
        false ->
            Raw = al_car(Names),
            B = xar_sw_sanitize_ident_base(Raw, Kw),
            xar_sw_mangle_bases(al_cdr(Names), Kw, al_put(Bases, B, true), al_put(Bmap, Raw, B))
    end.

%% Assign unique Swift identifiers across all program symbols while populating the `scache` memo table.
% local
xar_sw_mangle_assign(Names, Kw, Bases, Bmap, Taken, Ov, Scache) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Taken, Ov, Scache};
        false ->
            Raw = al_car(Names),
            B = maps:get(Raw, Bmap, nil),
            Cacheable = (bytes_find_byte(Raw, 0, 47) < 0),
            case ((Raw =:= "_") orelse (not maps:is_key(B, Taken))) of
                true ->
                    xar_sw_mangle_assign(
                        al_cdr(Names),
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, B, Raw),
                        Ov,
                        case al_truthy(Cacheable) of
                            true -> al_put(Scache, Raw, B);
                            false -> Scache
                        end
                    );
                false ->
                    Stem = xar_sw_unquote_ident(B),
                    Cand = xar_mangle_fresh(Stem, 2, Taken, Bases),
                    xar_sw_mangle_assign(
                        al_cdr(Names),
                        Kw,
                        Bases,
                        Bmap,
                        al_put(Taken, Cand, Raw),
                        al_put(Ov, ("mg: " ++ Raw), Cand),
                        case al_truthy(Cacheable) of
                            true -> al_put(Scache, Raw, Cand);
                            false -> Scache
                        end
                    )
            end
    end.

%% Build the per-program Swift keyword, `scache`, and injective mangling table.
% -spec xar_sw_build_mangle(any(), any()) -> map().
xar_sw_build_mangle(Forms, Stbl) ->
    Kw00 = al_put(xar_sw_kw_map(), "qm-on", true),
    Kw0 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Names = xar_collect_syms(Forms, nil, #{}, nil),
    Taken0 = al_put(#{}, "_", true),
    {values, Bases, Bmap} = xar_sw_mangle_bases(Names, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_sw_mangle_assign(Names, Kw0, Bases, Bmap, Taken0, #{}, #{}),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw0, Ov)), scache, Scache).

%% Fetch the prebuilt Swift mangling/keyword table from `stbl`, falling back to the base keyword set.
% -spec xar_sw_stbl_kw(any()) -> map().
xar_sw_stbl_kw(Stbl) ->
    K = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__kw_swift", Stbl, nil)
    end,
    case (K =:= nil orelse K =:= []) of
        true -> xar_sw_kw_map();
        false -> K
    end.

%% Create a fresh Swift lexical scope environment backed by the symbol table's mangling map.
xar_sw_env_empty(Stbl) ->
    al_vec([#{}, #{}, xar_sw_stbl_kw(Stbl), nil, #{}, #{}]).

%% Allocate a collision-free Swift local variable name, appending numeric suffixes on shadowing collisions.
xar_sw_env_alloc(RawSym, Env) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_v"
    end,
    Kw = xar_env_kw(Env),
    Base = xar_sw_sanitize_ident(Raw, Kw),
    Rmap = xar_env_rmap(Env),
    Used = xar_env_used(Env),
    Chosen = case maps:is_key(Base, Used) of
        true -> xar_env_fresh_loop(xar_sw_unquote_ident(Base), 2, Used, Kw);
        false -> Base
    end,
    Nrmap = al_put(Rmap, Raw, Chosen),
    Nused = al_put(Used, Chosen, true),
    {values, Chosen, al_vec([Nrmap, Nused, Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)])}.

%% Allocate a fresh Swift local name while preserving `_` as the discard wildcard.
xar_sw_env_alloc_wild(RawSym, Env) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_"
    end,
    case (Raw =:= "_") of
        true -> {values, "_", Env};
        false -> xar_sw_env_alloc(RawSym, Env)
    end.

%% Mark sanitized imported symbol names as used in the Swift scope environment.
% local
xar_sw_add_used_idents(Ks, Kw, Used) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Used;
        false -> xar_sw_add_used_idents(al_cdr(Ks), Kw, al_put(Used, xar_sw_sanitize_ident(al_car(Ks), Kw), true))
    end.

%% Update Swift scope aliases and unqualified imports from an `(import ...)` form.
xar_sw_env_apply_import(Env, F, Stbl) ->
    case (not (al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F))))) of
        true -> Env;
        false ->
            Tm = string:lowercase(al_str(al_car(al_cdr(F)))),
            {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(F)), nil, nil, nil, nil),
            Apfx = case al_truthy(HasAl) of
                true -> string:lowercase(al_str(Alias));
                false -> Tm
            end,
            Al0 = xar_env_aliases(Env),
            Al1 = al_put(case (Al0 =:= nil orelse Al0 =:= []) of
    true -> #{};
    false -> Al0
end, Apfx, Tm),
            Uq0 = begin
                M = xar_env_unqual(Env),
                case (M =:= nil orelse M =:= []) of
                    true -> #{};
                    false -> M
                end
            end,
            Uq1 = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                true -> xar_env_add_only(Uq0, Tm, Onlys);
                false -> case al_truthy(HasAl) of
                    true -> Uq0;
                    false -> ExpAll = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exp_all_" ++ Tm), Stbl, nil)
                    end,
                    Exps = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__mod_exps_" ++ Tm), Stbl, nil)
                    end,
                    case ((not al_truthy(ExpAll)) andalso (not (Exps =:= nil orelse Exps =:= []))) of
                        true -> xar_env_add_keys(Uq0, Tm, maps:keys(Exps));
                        false ->
                            Defs = case (Stbl =:= nil orelse Stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__mod_defs_" ++ Tm), Stbl, nil)
                            end,
                            case (Defs =:= nil orelse Defs =:= []) of
                                true -> Uq0;
                                false -> xar_env_add_keys(Uq0, Tm, maps:keys(Defs))
                            end
                    end
                end
            end,
            Kw = xar_env_kw(Env),
            U1 = xar_sw_add_used_idents(maps:keys(Uq1), Kw, xar_env_used(Env)),
            xar_env_with_mod(xar_env_with_used(Env, U1), xar_env_curmod(Env), Al1, Uq1)
    end.

%% Seed top-level or module-local function names into the Swift rename map so calls resolve cleanly.
% local
xar_sw_seed_def_names(Forms, Rmap, Kw) ->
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
                    xar_sw_seed_def_names(al_cdr(Forms), al_put(Rmap, Raw, xar_sw_sanitize_ident(Raw, Kw)), Kw);
                false -> xar_sw_seed_def_names(al_cdr(Forms), Rmap, Kw)
            end
    end.

%% Seed a Swift scope environment with definition names in the current top-level or module scope.
xar_sw_env_seed_top_defs(Forms, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Rm = xar_sw_seed_def_names(Forms, xar_env_rmap(Env), Kw),
    al_vec([Rm, xar_env_used(Env), Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)]).

%% Resolve a type or ADT name to its Swift PascalCase identifier, qualifying cross-module references with `ModNs.`.
% -spec xar_sw_lookup_pascal(string(), any(), any(), any()) -> string().
xar_sw_lookup_pascal(Raw, Env, Stbl, Kw) ->
    {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
    case (not (Tmod =:= nil orelse Tmod =:= [])) of
        true ->
            Qlow = (Tmod ++ "/" ++ string:lowercase(Mem)),
            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
            end,
            Mbase = xar_sw_fix_head(
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xar_pascal_loop(Mem, 0, al_len(Mem), true, nil);
                    false -> Hit
                end,
                Kw
            ),
            Cm = xar_env_curmod(Env),
            case ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Tmod)) of
                true -> Mbase;
                false -> (xar_sw_mod_ns(Tmod, Kw) ++ "." ++ Mbase)
            end;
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
                true ->
                    Pfx = al_sub(Raw, 0, Sl),
                    Mem_1 = al_sub(Raw, al_wrap((Sl + 1)), N),
                    Hit_1 = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ string:lowercase(Raw)), Stbl, nil)
                    end,
                    Mbase_1 = xar_sw_fix_head(
                        case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                            true -> xar_pascal_loop(Mem_1, 0, al_len(Mem_1), true, nil);
                            false -> Hit_1
                        end,
                        Kw
                    ),
                    (xar_sw_mod_ns(string:lowercase(Pfx), Kw) ++ "." ++ Mbase_1);
                false ->
                    Low = string:lowercase(Raw),
                    Hit_2 = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ Low), Stbl, nil)
                    end,
                    Base = case (Hit_2 =:= nil orelse Hit_2 =:= []) of
                        true -> xar_pascal_loop(Raw, 0, al_len(Raw), true, nil);
                        false -> Hit_2
                    end,
                    xar_sw_fix_head(Base, Kw)
            end
    end.

%% Resolve a value/function symbol reference in Swift, honoring locals, module qualifiers, and mangling.
% -spec xar_sw_env_lookup(string(), any(), any()) -> string().
xar_sw_env_lookup(Raw, Env, Stbl) ->
    Hit = maps:get(Raw, xar_env_rmap(Env), nil),
    case al_truthy(Hit) of
        true -> Hit;
        false ->
            Kw = xar_env_kw(Env),
            Cm = xar_env_curmod(Env),
            {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, nil, Env, Stbl),
            case (not (Tmod =:= nil orelse Tmod =:= [])) of
                true ->
                    case ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Tmod)) of
                        true -> xar_sw_sanitize_ident(Mem, Kw);
                        false -> (xar_sw_mod_ns(Tmod, Kw) ++ "." ++ xar_sw_sanitize_ident(Mem, Kw))
                    end;
                false -> xar_sw_sanitize_ident(Raw, Kw)
            end
    end.

%% Map a packed Alien primitive vector head name to its Swift element type.
% local
% -spec xar_sw_prim_vec_elem(string()) -> string().
xar_sw_prim_vec_elem(Hn) ->
    case (Hn =:= "f64-vec") of
        true -> "Double";
        false -> case (Hn =:= "i64-vec") of
            true -> "Int64";
            false -> case (Hn =:= "f32-vec") of
                true -> "Float";
                false -> case (Hn =:= "i32-vec") of
                    true -> "Int32";
                    false -> case (Hn =:= "u8-vec") of
                        true -> "UInt8";
                        false -> "Any"
                    end
                end
            end
        end
    end.

%% Translate a list of Alien type expressions into Swift type strings.
xar_sw_render_type_list(Tys, Kw, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_sw_render_type_list(
                al_cdr(Tys),
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons(xar_sw_render_type_tp(al_car(Tys), Kw, Env, Stbl, Tpset), Acc)
            )
    end.

%% Translate an atomic Alien type symbol into its idiomatic Swift type spelling.
% local
% -spec xar_sw_render_atom_type(any(), any(), any(), any(), any()) -> string().
xar_sw_render_atom_type(Ty, Kw, Env, Stbl, EffTp) ->
    {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
    RawSym = case al_truthy(Isb) of
        true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
        false -> al_str(Ty)
    end,
    case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Nm, EffTp)) of
        true -> Hit = maps:get(Nm, EffTp, nil),
        case is_list(Hit) of
            true -> Hit;
            false -> xar_sw_pascal_ident(Nm, Kw)
        end;
        false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
            true -> "Int64";
            false -> case (Nm =:= "int") of
                true -> "Int";
                false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                    true -> "Double";
                    false -> case (Nm =:= "f32") of
                        true -> "Float";
                        false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                            true -> "Bool";
                            false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                true -> "String";
                                false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                    true -> "String";
                                    false -> case (Nm =:= "f64-vec") of
                                        true -> "[Double]";
                                        false -> case (Nm =:= "i64-vec") of
                                            true -> "[Int64]";
                                            false -> case (Nm =:= "f32-vec") of
                                                true -> "[Float]";
                                                false -> case (Nm =:= "i32-vec") of
                                                    true -> "[Int32]";
                                                    false -> case (Nm =:= "u8-vec") of
                                                        true -> "[UInt8]";
                                                        false -> case ((Nm =:= "any") orelse
                                                            (Nm =:= "val") orelse
                                                            (Nm =:= "t") orelse
                                                            (Nm =:= "num") orelse
                                                            (Nm =:= "number")) of
                                                            true -> "Any";
                                                            false -> case ((Nm =:= "list") orelse
                                                                (Nm =:= "vec") orelse
                                                                (Nm =:= "vector") orelse
                                                                (Nm =:= "pvec") orelse
                                                                (Nm =:= "tuple")) of
                                                                true -> "[Any]";
                                                                false -> case (Nm =:= "map") of
                                                                    true -> "[AnyHashable: Any]";
                                                                    false -> case (Nm =:= "pair") of
                                                                        true -> "(Any, Any)";
                                                                        false -> case (Nm =:= "pid") of
                                                                            true -> "Any /* pid */";
                                                                            false -> case (Nm =:= "future") of
                                                                                true -> "Any /* future */";
                                                                                false -> xar_sw_lookup_pascal(RawSym, Env, Stbl, Kw)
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

%% Return true when any rendered Swift union arm is optional (ends with `?`).
% local
% -spec xar_sw_any_opt_p(xar_strlist()) -> boolean().
xar_sw_any_opt_p(Ts) ->
    case (Ts =:= nil orelse Ts =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            S = al_car(Ts),
            ((al_len(S) > 0) andalso (al_at(S, al_wrap((al_len(S) - 1))) =:= 63))
        end) of
            true -> true;
            false -> xar_sw_any_opt_p(al_cdr(Ts))
        end
    end.

%% Translate a compound Alien type form (optional, array, dictionary, tuple, function, union, generic) into Swift.
% local
% -spec xar_sw_render_compound_type(any(), any(), any(), any(), any(), any()) -> string().
xar_sw_render_compound_type(Ty, Kw, Env, Stbl, Tpset, EffTp) ->
    {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
    Args = xar_strip_eff_type_args(al_cdr(Ty), Hn, Stbl, xar_env_to_mod_ctx(Env)),
    case (Hn =:= "?") of
        true -> Inner = case (is_list(Args) andalso Args =/= []) of
            true -> xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
            false -> "Any?"
        end,
        xar_sk_make_optional(Inner);
        false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
            true -> Elem = case (is_list(Args) andalso Args =/= []) of
                true -> xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                false -> "Any"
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
                true -> ("[" ++ Elem ++ "]" ++ xar_t12_len_cmt_s(Slen));
                false -> case (Vlen < 0) of
                    true -> ("[" ++ Elem ++ "]");
                    false -> ("[" ++ Elem ++ "]" ++ xar_len_cmt(Vlen))
                end
            end;
            false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                true -> Vlen_1 = xar_prim_vec_len(Args),
                Slen_1 = xar_t12_len_ident(xar_t12_prim_vec_len_sym(Args, Stbl, EffTp), Kw),
                case (al_len(Slen_1) > 0) of
                    true -> ("[" ++ xar_sw_prim_vec_elem(Hn) ++ "]" ++ xar_t12_len_cmt_s(Slen_1));
                    false -> case (Vlen_1 < 0) of
                        true -> ("[" ++ xar_sw_prim_vec_elem(Hn) ++ "]");
                        false -> ("[" ++ xar_sw_prim_vec_elem(Hn) ++ "]" ++ xar_len_cmt(Vlen_1))
                    end
                end;
                false -> case (Hn =:= "map") of
                    true -> Kt = case (is_list(Args) andalso Args =/= []) of
                        true -> xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                        false -> "AnyHashable"
                    end,
                    Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xar_sw_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                        false -> "Any"
                    end,
                    ("[" ++ Kt ++ ": " ++ Vt ++ "]");
                    false -> case (Hn =:= "pair") of
                        true -> At = case (is_list(Args) andalso Args =/= []) of
                            true -> xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                            false -> "Any"
                        end,
                        Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xar_sw_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                            false -> "Any"
                        end,
                        ("(" ++ At ++ ", " ++ Bt ++ ")");
                        false -> case ((Hn =:= "tuple") orelse (Hn =:= "values")) of
                            true -> Ts = xar_sw_render_type_list(Args, Kw, Env, Stbl, Tpset, nil),
                            case (Ts =:= nil orelse Ts =:= []) of
                                true -> "Void";
                                false -> case al_null(al_cdr(Ts)) of
                                    true -> al_car(Ts);
                                    false -> ("(" ++ string_join(Ts, ", ") ++ ")")
                                end
                            end;
                            false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                    true -> xar_sw_render_type_list(al_car(Args), Kw, Env, Stbl, Tpset, nil);
                                    false -> nil
                                end,
                                Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xar_sw_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                    false -> "Any"
                                end,
                                ("(" ++ string_join(Ps, ", ") ++ ") -> " ++ Rt);
                                false -> case (Hn =:= "or") of
                                    true -> Sn = xar_t12_sym_union_names(xar_flatten_or_args(Args)),
                                    case (not (Sn =:= nil orelse Sn =:= [])) of
                                        true -> ("String" ++ xar_sk_sym_cmt(Sn));
                                        false ->
                                            Ts_1 = xar_dedup_strs(
                                                xar_strip_blk_cmts_list(
                                                    xar_sw_render_type_list(xar_flatten_or_args(Args), Kw, Env, Stbl, Tpset, nil),
                                                    nil
                                                )
                                            ),
                                            case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                true -> "Any?";
                                                false -> case al_null(al_cdr(Ts_1)) of
                                                    true -> al_car(Ts_1);
                                                    false -> (case al_truthy(xar_sw_any_opt_p(Ts_1)) of
    true -> "Any? /* ";
    false -> "Any /* "
end ++ xar_sk_sanitize_blk_cmt(string_join(Ts_1, " | ")) ++ " */")
                                                end
                                            end
                                    end;
                                    false -> case (Hn =:= "struct") of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                            true -> xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                            false -> "Any?"
                                        end;
                                        false -> case al_truthy(xar_str_eq2(Hn, "pid", "future")) of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    Inner_1 = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_sw_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset))),
                                                    ("Any /* " ++ Hn ++ "<" ++ Inner_1 ++ "> */");
                                                false -> ("Any /* " ++ Hn ++ " */")
                                            end;
                                            false -> Cname = xar_sw_lookup_pascal(al_str(al_car(Ty)), Env, Stbl, Kw),
                                            Ts_2 = xar_sw_render_type_list(Args, Kw, Env, Stbl, EffTp, nil),
                                            case (Ts_2 =:= nil orelse Ts_2 =:= []) of
                                                true -> Cname;
                                                false -> (Cname ++ "<" ++ string_join(Ts_2, ", ") ++ ">")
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

%% Translate any Alien gradual type expression into Swift type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
% -spec xar_sw_render_type_tp(any(), any(), any(), any(), any()) -> string().
xar_sw_render_type_tp(Ty0, Kw, Env, Stbl, Tpset) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    EffTp = xar_eff_tpset(Tpset, Stbl),
    case al_truthy(xar_t15_record_p(Ty)) of
        true -> xar_t15_render_record(Ty, "swift", Kw, Env, Stbl, EffTp);
        false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
            true -> xar_t18b_render_dyn_type(Ty, "swift", Kw, Env, Stbl, EffTp);
            false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                true -> xar_t15_sw_render_projection(Ty, Kw, Env, Stbl, EffTp);
                false -> case al_truthy(xar_t12_sym_lit_p(Ty)) of
                    true -> ("String" ++ xar_sk_sym_cmt([xar_t12_sym_lit_name(Ty)]));
                    false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
                        true -> (xar_sw_render_type_tp(xar_t12_refine_base(Ty), Kw, Env, Stbl, Tpset) ++ " /* " ++ xar_sk_sanitize_blk_cmt(xar_t12_refine_note(Ty)) ++ " */");
                        false -> case is_atom(Ty) of
                            true -> xar_sw_render_atom_type(Ty, Kw, Env, Stbl, EffTp);
                            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                                true -> xar_sw_render_compound_type(Ty, Kw, Env, Stbl, Tpset, EffTp);
                                false -> "Any?"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translate an Alien type expression into Swift without active generic type parameters.
% -spec xar_sw_render_type(any(), any(), any(), any()) -> string().
xar_sw_render_type(Ty, Kw, Env, Stbl) ->
    xar_sw_render_type_tp(Ty, Kw, Env, Stbl, nil).

%% Render a Swift integer literal, preserving large values with a comment when outside 64-bit signed range.
% -spec xar_sw_int_lit(any()) -> string().
xar_sw_int_lit(Q) ->
    case ((Q > 9223372036854775807) orelse (Q < -9223372036854775808)) of
        true -> ("\"" ++ al_str(Q) ++ "\" /* BigInt */");
        false -> al_str(Q)
    end.

%% Render a Swift floating-point literal, mapping NaN and +/-Inf to standard Swift `Double` properties.
% -spec xar_sw_f64_lit(any()) -> string().
xar_sw_f64_lit(X) ->
    T0 = al_str(X),
    case (not (X == X)) of
        true -> "Double.nan";
        false -> case (T0 =:= "inf") of
            true -> "Double.infinity";
            false -> case (T0 =:= "-inf") of
                true -> "-Double.infinity";
                false -> T0
            end
        end
    end.

%% Fold reversed element expressions into nested Swift 2-tuples for dotted quoted lists.
% local
% -spec xar_sw_fold_cons(any(), any()) -> string().
xar_sw_fold_cons(Ritems, TailStr) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> TailStr;
        false -> xar_sw_fold_cons(al_cdr(Ritems), ("(" ++ al_car(Ritems) ++ ", " ++ TailStr ++ ")"))
    end.

%% Render a quoted list as a Swift array literal `[...]`, falling back to nested tuples on dotted tails.
% local
% -spec xar_sw_render_quote_list(any(), any()) -> string().
xar_sw_render_quote_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("[", "]", lists:reverse(Acc), "    ", nil, 96);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_sw_render_quote_list(al_cdr(Xs), al_cons(xar_sw_render_quote(al_car(Xs)), Acc));
            false -> xar_sw_fold_cons(Acc, xar_sw_render_quote(Xs))
        end
    end.

%% Render a scalar quoted Alien datum into Swift syntax.
% local
% -spec xar_sw_render_quote_atom(any()) -> string().
xar_sw_render_quote_atom(Q) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> "nil";
        false -> case (Q =:= true) of
            true -> "true";
            false -> case is_number(Q) of
                true -> xar_sw_int_lit(Q);
                false -> case is_float(Q) of
                    true -> xar_sw_f64_lit(Q);
                    false -> case is_list(Q) of
                        true -> xar_sw_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> xar_sw_escape_str(al_str(Q));
                            false -> xar_sw_escape_str(format_sexp(Q))
                        end
                    end
                end
            end
        end
    end.

%% Render quoted Alien data into idiomatic Swift literals iteratively without stack overflow or O(D^3) blowup.
% -spec xar_sw_render_quote(any()) -> string().
xar_sw_render_quote(Q) ->
    Cfg = al_vec(["[", "]", "[", "]", "[]", cons, "(", ", ", ")"]),
    xar_render_quote_iter(
        Q,
        fun xar_sw_render_quote_atom/1,
        fun(Items, _IsVec) -> xar_fmt_delim("[", "]", Items, "    ", nil, 96) end,
        Cfg
    ).

%% Parenthesize a Swift subexpression when spaces or a leading unary minus could change operator precedence.
% -spec xar_sw_wrap_recv(string()) -> string().
xar_sw_wrap_recv(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> "nil";
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) orelse
                (al_truthy(xar_str_contains_p(S, " ")) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 40, 41))) andalso
                    (not al_truthy(xar_balanced_wrap_p(S, 91, 93))))) of
                true -> ("(" ++ S ++ ")");
                false -> S
            end
    end.

%% Render a list of expressions into Swift expression strings.
xar_sw_render_expr_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_sw_render_expr_list(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_sw_render_expr(al_car(Xs), Env, Stbl), Acc)
            );
            false -> lists:reverse(al_cons(xar_sw_render_expr(Xs, Env, Stbl), Acc))
        end
    end.

%% Render each operand of a Swift boolean condition chain.
% local
xar_sw_render_cond_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_sw_render_cond_list(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_sw_render_cond(al_car(Xs), Env, Stbl), Acc)
            )
    end.

%% Check whether an expression statically produces a Swift `Bool` (so conditions avoid bogus `!= nil`).
% -spec xar_sw_bool_expr_p(any(), any(), any()) -> boolean().
xar_sw_bool_expr_p(Expr, Env, Stbl) ->
    case al_truthy(xar_static_bool_p(Expr, Env)) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    begin
                        Bm = maps:get("__sw_lbools", Stbl, nil),
                        ((not (Bm =:= nil orelse Bm =:= [])) andalso
                            maps:is_key(xar_sw_env_lookup(al_str(Expr), Env, Stbl), Bm))
                    end;
                false -> nil
            end;
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
                true -> Hn = al_str(al_car(Expr)),
                Args = al_cdr(Expr),
                case ((Hn =:= "__xar_t15_call") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> Rt = al_nth(5, al_car(Args)),
                    case is_atom(Rt) of
                        true ->
                            xar_str_eq2(string:lowercase(al_str(Rt)), "bool", "boolean");
                        false -> nil
                    end;
                    false -> case (al_truthy(xar_str_eq2(Hn, "has", "map-has")) andalso (xar_proper_list_len(Args) =:= 2)) of
                        true -> true;
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                            true -> case (is_list(Args) andalso Args =/= []) of
                                true ->
                                    xar_sw_bool_expr_p(xar_list_last(Args), Env, Stbl);
                                false -> nil
                            end;
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> xar_sw_bool_expr_p(xar_list_last(al_cdr(Args)), Env, Stbl);
                                false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_cdr(al_cdr(Args)))) of
                                    true -> xar_sw_bool_expr_p(xar_list_last(al_cdr(al_cdr(Args))), Env, Stbl);
                                    false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 3)) of
                                        true -> case al_truthy(xar_sw_bool_expr_p(al_car(al_cdr(Args)), Env, Stbl)) of
                                            true ->
                                                xar_sw_bool_expr_p(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                            false -> nil
                                        end;
                                        false -> case ((xar_proper_list_len(Args) =:= 1) andalso
                                            (not al_null(xar_sw_prescan_lookup("__sw_preds", Hn, Env, Stbl)))) of
                                            true -> true;
                                            false -> case (not al_null(xar_sw_prescan_lookup("__sw_bfns", Hn, Env, Stbl))) of
                                                true -> true;
                                                false -> nil
                                            end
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

%% Render an expression in Swift boolean context using native `!`, `&&`, `||`, and `!= nil` only for non-booleans.
% -spec xar_sw_render_cond(any(), any(), any()) -> string().
xar_sw_render_cond(Expr, Env, Stbl) ->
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
        true -> xar_t18_expr(Expr, Env, Stbl, "swift");
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
            true -> Inner = al_car(Args),
            case ((is_list(Inner) andalso Inner =/= []) andalso
                is_atom(al_car(Inner)) andalso
                (al_str(al_car(Inner)) =:= "null") andalso
                (xar_proper_list_len(al_cdr(Inner)) =:= 1) andalso
                al_null(maps:get("null", xar_env_rmap(Env), nil))) of
                true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(al_cdr(Inner)), Env, Stbl)) ++ " != nil");
                false -> ("!" ++ xar_sw_wrap_recv(xar_sw_render_cond(Inner, Env, Stbl)))
            end;
            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                true -> xar_fmt_bin_chain(
                    xar_sw_render_cond_list(xar_flatten_andor_args(Hn, Args, Env), Env, Stbl, nil),
                    case (Hn =:= "and") of
                        true -> "&&";
                        false -> "||"
                    end,
                    "    ",
                    96
                );
                false -> S = xar_sw_render_expr(Expr, Env, Stbl),
                case al_truthy(xar_sw_bool_expr_p(Expr, Env, Stbl)) of
                    true -> S;
                    false -> (xar_sw_wrap_recv(S) ++ " != nil")
                end
            end
        end
    end.

%% Map Alien arithmetic, bitwise, and comparison primitives to Swift infix operators.
% local
% -spec xar_sw_infix_op(string()) -> any().
xar_sw_infix_op(Hn) ->
    case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
        true -> "+";
        false -> case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
            true -> "-";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "*";
                false -> case ((Hn =:= "/") orelse (Hn =:= "fx/") orelse (Hn =:= "f64/")) of
                    true -> "/";
                    false -> case ((Hn =:= "mod") orelse (Hn =:= "fxmod")) of
                        true -> "%";
                        false -> case (Hn =:= "fxand") of
                            true -> "&";
                            false -> case (Hn =:= "fxor") of
                                true -> "|";
                                false -> case (Hn =:= "fxxor") of
                                    true -> "^";
                                    false -> case (Hn =:= "fxshl") of
                                        true -> "<<";
                                        false -> case (Hn =:= "fxshr") of
                                            true -> ">>";
                                            false -> case ((Hn =:= "<") orelse (Hn =:= "fx<") orelse (Hn =:= "f64<")) of
                                                true -> "<";
                                                false -> case ((Hn =:= "<=") orelse (Hn =:= "fx<=") orelse (Hn =:= "f64<=")) of
                                                    true -> "<=";
                                                    false -> case ((Hn =:= ">") orelse (Hn =:= "fx>") orelse (Hn =:= "f64>")) of
                                                        true -> ">";
                                                        false -> case ((Hn =:= ">=") orelse (Hn =:= "fx>=") orelse (Hn =:= "f64>=")) of
                                                            true -> ">=";
                                                            false -> case ((Hn =:= "=") orelse
                                                                (Hn =:= "fx=") orelse
                                                                (Hn =:= "f64=") orelse
                                                                (Hn =:= "eq") orelse
                                                                (Hn =:= "equal")) of
                                                                true -> "==";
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
    end.

%% Check whether a Swift infix operator is a comparison requiring chained `&&` for 3+ operands.
% local
% -spec xar_sw_cmp_op_p(string()) -> boolean().
xar_sw_cmp_op_p(Op) ->
    ((Op =:= "<") orelse
        (Op =:= "<=") orelse
        (Op =:= ">") orelse
        (Op =:= ">=") orelse
        (Op =:= "==")).

%% Expand variadic comparisons into pairwise Swift `&&` conjunctions.
% local
% -spec xar_sw_render_cmp_chain(string(), any(), any()) -> string().
xar_sw_render_cmp_chain(Op, Vals, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse al_null(al_cdr(Vals))) of
        true -> string_join(lists:reverse(Acc), " && ");
        false ->
            xar_sw_render_cmp_chain(
                Op,
                al_cdr(Vals),
                al_cons((al_car(Vals) ++ " " ++ Op ++ " " ++ al_car(al_cdr(Vals))), Acc)
            )
    end.

%% Render an infix operand in Swift, parenthesizing nested binary or ternary subexpressions for safe precedence.
% local
% -spec xar_sw_render_infix_arg(any(), any(), any()) -> string().
xar_sw_render_infix_arg(Arg, Env, Stbl) ->
    S = xar_sw_render_expr(Arg, Env, Stbl),
    case ((is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        al_truthy(begin
            H = al_str(al_car(Arg)),
            case (not al_null(xar_sw_infix_op(H))) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xar_str_eq2(H, "and", "or") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((H =:= "if") orelse (H =:= "null"))
                    end
            end
        end)) of
        true -> ("(" ++ S ++ ")");
        false -> S
    end.

%% Render a list of infix operands in Swift with precedence-safe parenthesization.
% local
xar_sw_render_infix_args(Xs, Env, Stbl, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_sw_render_infix_args(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_sw_render_infix_arg(al_car(Xs), Env, Stbl), Acc)
            )
    end.

%% Render an Alien infix call in Swift, handling 0-ary identities, unary negation, and comparison chains.
% local
% -spec xar_sw_render_infix(string(), any(), any(), any()) -> string().
xar_sw_render_infix(Hn, Args, Env, Stbl) ->
    Op = xar_sw_infix_op(Hn),
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
            true -> "0";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "1";
                false -> (xar_sw_sanitize_ident(Hn, xar_env_kw(Env)) ++ "()")
            end
        end;
        false -> case (N =:= 1) of
            true -> A0 = xar_sw_render_expr(al_car(Args), Env, Stbl),
            case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
                true -> ("-" ++ xar_sw_wrap_recv(A0));
                false -> case ((Hn =:= "+") orelse
                    (Hn =:= "fx+") orelse
                    (Hn =:= "f64+") orelse
                    (Hn =:= "*") orelse
                    (Hn =:= "fx*") orelse
                    (Hn =:= "f64*")) of
                    true -> A0;
                    false -> (xar_sw_sanitize_ident(Hn, xar_env_kw(Env)) ++ "(" ++ A0 ++ ")")
                end
            end;
            false -> case (al_truthy(xar_sw_cmp_op_p(Op)) andalso (N >= 3)) of
                true -> xar_sw_render_cmp_chain(Op, xar_sw_render_infix_args(Args, Env, Stbl, nil), nil);
                false -> Vals = xar_sw_render_infix_args(Args, Env, Stbl, nil),
                string_join(Vals, (" " ++ Op ++ " "))
            end
        end
    end.

%% Pair alternating key/value expressions into Swift `k: v` dictionary literal entries, boxing `nil` for `[AnyHashable: Any]`.
% local
xar_sw_map_pairs(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V0 = al_list_head_or(al_cdr(Vals), "nil"),
            V = case (V0 =:= "nil") of
                true -> "Optional<Any>.none as Any";
                false -> V0
            end,
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            xar_sw_map_pairs(Rem, al_cons((K ++ ": " ++ V), Acc))
    end.

%% Render `(map k1 v1 ...)` as a Swift dictionary literal `[:]` or `[k1: v1, ...]`.
% local
% -spec xar_sw_render_map_expr(any(), any(), any()) -> string().
xar_sw_render_map_expr(Args, Env, Stbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "[:]";
        false ->
            xar_fmt_delim(
                "[",
                "]",
                xar_sw_map_pairs(xar_sw_render_expr_list(Args, Env, Stbl, nil), nil),
                "    ",
                nil,
                96
            )
    end.

%% Format labeled Swift memberwise struct initializer arguments (`field: value`).
% local
% -spec xar_sw_labeled_args(any(), any(), any()) -> string().
xar_sw_labeled_args(Fnames, Vals, Acc) ->
    case ((Fnames =:= nil orelse Fnames =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            xar_sw_labeled_args(
                al_cdr(Fnames),
                al_cdr(Vals),
                al_cons((al_car(Fnames) ++ ": " ++ al_car(Vals)), Acc)
            )
    end.

%% Build a Swift struct constructor call replacing a single field for `S-with-field` pure updates.
% local
% -spec xar_sw_updater_args(any(), string(), string(), string(), any()) -> string().
xar_sw_updater_args(Fnames, Recv, Target, NewVal, Acc) ->
    case (Fnames =:= nil orelse Fnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Fn = al_car(Fnames),
            V = case (Fn =:= Target) of
                true -> NewVal;
                false -> (Recv ++ "." ++ Fn)
            end,
            xar_sw_updater_args(al_cdr(Fnames), Recv, Target, NewVal, al_cons((Fn ++ ": " ++ V), Acc))
    end.

%% Look up a prescanned Swift helper table entry using both module-resolved and bare lowercase keys.
% -spec xar_sw_prescan_lookup(string(), string(), any(), any()) -> any().
xar_sw_prescan_lookup(Tbl, Hn, Env, Stbl) ->
    case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            M = maps:get(Tbl, Stbl, nil),
            case (M =:= nil orelse M =:= []) of
                true -> nil;
                false ->
                    {values, Tmod, Mem} = xar_resolve_mod_sym(Hn, nil, Env, Stbl),
                    K1 = case (Tmod =:= nil orelse Tmod =:= []) of
                        true -> string:lowercase(Hn);
                        false -> (Tmod ++ "/" ++ string:lowercase(Mem))
                    end,
                    H1 = maps:get(K1, M, nil),
                    case (not (H1 =:= nil orelse H1 =:= [])) of
                        true -> H1;
                        false ->
                            Cm = xar_env_curmod(Env),
                            H2 = case (Cm =:= nil orelse Cm =:= []) of
                                true -> nil;
                                false -> maps:get((Cm ++ "/" ++ string:lowercase(Hn)), M, nil)
                            end,
                            case (not (H2 =:= nil orelse H2 =:= [])) of
                                true -> H2;
                                false -> maps:get(string:lowercase(Hn), M, nil)
                            end
                    end
            end
    end.

%% Qualify a prescanned Swift type name with its module enum prefix when referenced from outside that module.
% -spec xar_sw_qual_type(any(), string(), any(), any()) -> string().
xar_sw_qual_type(OwnerMod, Tname, Env, Kw) ->
    Cm = xar_env_curmod(Env),
    case ((OwnerMod =:= nil orelse OwnerMod =:= []) orelse
        ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= OwnerMod))) of
        true -> Tname;
        false -> (xar_sw_mod_ns(OwnerMod, Kw) ++ "." ++ Tname)
    end.

%% Try rendering a prescanned struct constructor, field accessor, updater, predicate, or ADT constructor in Swift.
% local
% -spec xar_sw_try_struct_or_adt_call(string(), any(), integer(), any(), any()) -> any().
xar_sw_try_struct_or_adt_call(Hn, Args, N, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Ctor = xar_sw_prescan_lookup("__sw_ctors", Hn, Env, Stbl),
    Acc = case ((Ctor =:= nil orelse Ctor =:= []) andalso (N =:= 1)) of
        true -> xar_sw_prescan_lookup("__sw_accs", Hn, Env, Stbl);
        false -> nil
    end,
    Upd = case ((Ctor =:= nil orelse Ctor =:= []) andalso (Acc =:= nil orelse Acc =:= []) andalso (N =:= 2)) of
        true -> xar_sw_prescan_lookup("__sw_upds", Hn, Env, Stbl);
        false -> nil
    end,
    Pred = case ((Ctor =:= nil orelse Ctor =:= []) andalso
        (Acc =:= nil orelse Acc =:= []) andalso
        (Upd =:= nil orelse Upd =:= []) andalso
        (N =:= 1)) of
        true -> xar_sw_prescan_lookup("__sw_preds", Hn, Env, Stbl);
        false -> nil
    end,
    Vinfo = case ((Ctor =:= nil orelse Ctor =:= []) andalso
        (Acc =:= nil orelse Acc =:= []) andalso
        (Upd =:= nil orelse Upd =:= []) andalso
        (Pred =:= nil orelse Pred =:= [])) of
        true -> xar_sw_prescan_lookup("__sw_adts", Hn, Env, Stbl);
        false -> nil
    end,
    case (not (Ctor =:= nil orelse Ctor =:= [])) of
        true -> Sname = xar_sw_qual_type(al_at(Ctor, 0), al_at(Ctor, 1), Env, Kw),
        Fnames = al_at(Ctor, 2),
        Vals = xar_sw_render_expr_list(Args, Env, Stbl, nil),
        case (xar_proper_list_len(Vals) =:= xar_proper_list_len(Fnames)) of
            true -> (Sname ++ "(" ++ xar_sw_labeled_args(Fnames, Vals, nil) ++ ")");
            false -> (Sname ++ "(" ++ string_join(Vals, ", ") ++ ")")
        end;
        false -> case (not (Acc =:= nil orelse Acc =:= [])) of
            true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ "." ++ Acc);
            false -> case (not (Upd =:= nil orelse Upd =:= [])) of
                true -> Sname_1 = xar_sw_qual_type(al_at(Upd, 0), al_at(Upd, 1), Env, Kw),
                Fnames_1 = al_at(Upd, 2),
                Target = al_at(Upd, 3),
                Recv = xar_sw_render_expr(al_car(Args), Env, Stbl),
                Nval = xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl),
                case (is_atom(al_car(Args)) andalso (xar_proper_list_len(Fnames_1) =< 4)) of
                    true -> (Sname_1 ++ "(" ++ xar_sw_updater_args(Fnames_1, xar_sw_wrap_recv(Recv), Target, Nval, nil) ++ ")");
                    false -> (xar_sw_env_lookup(Hn, Env, Stbl) ++ "(" ++ Recv ++ ", " ++ Nval ++ ")")
                end;
                false -> case (not (Pred =:= nil orelse Pred =:= [])) of
                    true -> ("(" ++ xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ " is " ++ xar_sw_qual_type(al_at(Pred, 0), al_at(Pred, 1), Env, Kw) ++ ")");
                    false -> case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                        true -> Owner = xar_sw_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, Kw),
                        Cname = al_at(Vinfo, 2),
                        Vals_1 = xar_sw_render_expr_list(Args, Env, Stbl, nil),
                        case (Vals_1 =:= nil orelse Vals_1 =:= []) of
                            true -> (Owner ++ "." ++ Cname);
                            false -> (Owner ++ "." ++ Cname ++ "(" ++ string_join(Vals_1, ", ") ++ ")")
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Render a quasiquoted list into a Swift array literal or tuple chain while threading quasiquote depth.
% local
% -spec xar_sw_render_qq_list(any(), any(), any(), integer(), any()) -> string().
xar_sw_render_qq_list(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("[", "]", lists:reverse(Acc), "    ", nil, 96);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_sw_render_qq_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Depth,
                al_cons(xar_sw_render_qq(al_car(Xs), Env, Stbl, Depth), Acc)
            );
            false -> xar_sw_fold_cons(Acc, xar_sw_render_qq(Xs, Env, Stbl, Depth))
        end
    end.

%% Render a quasiquoted template into Swift data expressions, evaluating `,x` / `,@x` only at depth 1.
% -spec xar_sw_render_qq(any(), any(), any(), integer()) -> string().
xar_sw_render_qq(Q, Env, Stbl, Depth) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> "nil";
        false -> case (Q =:= true) of
            true -> "true";
            false -> case is_number(Q) of
                true -> xar_sw_int_lit(Q);
                false -> case is_float(Q) of
                    true -> xar_sw_f64_lit(Q);
                    false -> case is_list(Q) of
                        true -> xar_sw_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> xar_sw_escape_str(al_str(Q));
                            false -> case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
                                true -> xar_sw_render_qq_list(xar_vec_to_list(Q), Env, Stbl, Depth, nil);
                                false -> case (is_list(Q) andalso Q =/= []) of
                                    true -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= unquote) andalso al_pairp(al_cdr(Q))) of
                                        true -> case (Depth =:= 1) of
                                            true -> xar_sw_render_expr(al_car(al_cdr(Q)), Env, Stbl);
                                            false -> ("[\"unquote\", " ++ xar_sw_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))) ++ "]")
                                        end;
                                        false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= 'unquote-splicing') andalso al_pairp(al_cdr(Q))) of
                                            true -> case (Depth =:= 1) of
                                                true -> ("alUnquoteSplice(" ++ xar_sw_render_expr(al_car(al_cdr(Q)), Env, Stbl) ++ ")");
                                                false -> ("[\"unquote-splicing\", " ++ xar_sw_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))) ++ "]")
                                            end;
                                            false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= quasiquote) andalso al_pairp(al_cdr(Q))) of
                                                true -> ("[\"quasiquote\", " ++ xar_sw_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth + 1))) ++ "]");
                                                false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= '__xa_vec_lit')) of
                                                    true -> xar_sw_render_qq_list(al_cdr(Q), Env, Stbl, Depth, nil);
                                                    false -> xar_sw_render_qq_list(Q, Env, Stbl, Depth, nil)
                                                end
                                            end
                                        end
                                    end;
                                    false -> xar_sw_escape_str(format_sexp(Q))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Wrap a statement-oriented Alien form in a parenthesized Swift immediately invoked closure `({ ... }())`.
% -spec xar_sw_render_iife(any(), any(), any()) -> string().
xar_sw_render_iife(Expr, Env, Stbl) ->
    Bstr = xar_sw_render_stmts([Expr], "ret", 1, Env, Stbl, nil),
    ("({\n" ++ Bstr ++ "}())").

%% Render a Swift closure expression `{ (params) -> Ret in ... }`, keeping simple 1-expression lambdas inline.
% local
% -spec xar_sw_render_lambda_expr(any(), any(), any(), any()) -> string().
xar_sw_render_lambda_expr(Params, Rest, Env, Stbl) ->
    {values, HasRet, RawRet, Body} = xar_split_defun_body(Rest),
    {values, Pnames, Ptypes, _Hr, _Preqs, _Uniqs, Env2} = xar_sw_bind_params(Params, nil, Env, Stbl),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, xar_eff_tpset(nil, Stbl), xar_env_to_mod_ctx(Env));
        false -> {values, nil, nil, nil}
    end,
    Kw = xar_env_kw(Env),
    Pstr = xar_sw_fmt_closure_params(Pnames, Ptypes, nil),
    RetS = case al_truthy(HasRet) of
        true -> (" -> " ++ xar_sw_render_type(RetTyExpr, Kw, Env2, Stbl));
        false -> ""
    end,
    Hdr = case ((Pnames =:= nil orelse Pnames =:= []) andalso (al_len(RetS) =:= 0)) of
        true -> "";
        false -> ("(" ++ Pstr ++ ")" ++ RetS ++ " in")
    end,
    B1 = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    case (al_null(al_cdr(B1)) andalso (not al_truthy(xar_go_compound_form_p(al_car(B1))))) of
        true ->
            Es = xar_sw_render_expr(al_car(B1), Env2, Stbl),
            case ((string_find(Es, "\n", 0) < 0) andalso (al_wrap((al_len(Hdr) + al_len(Es))) =< 84)) of
                true ->
                    case (al_len(Hdr) =:= 0) of
                        true -> ("{ " ++ Es ++ " }");
                        false -> ("{ " ++ Hdr ++ " " ++ Es ++ " }")
                    end;
                false ->
                    ("{" ++ case (al_len(Hdr) =:= 0) of
    true -> "";
    false -> (" " ++ Hdr)
end ++ "\n" ++ "    return " ++ xar_indent_cont(Es, "    ") ++ "\n}")
            end;
        false ->
            ("{" ++ case (al_len(Hdr) =:= 0) of
    true -> "";
    false -> (" " ++ Hdr)
end ++ "\n" ++ xar_sw_render_stmts(B1, "ret", 1, Env2, Stbl, nil) ++ "}")
    end.

%% Format closure parameter signatures for Swift (`x: Int64, y: String` or bare `x, y` when all untyped).
% local
% -spec xar_sw_fmt_closure_params(any(), any(), any()) -> string().
xar_sw_fmt_closure_params(Pnames, Ptypes, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Entry = case ((Ty =:= "Any") orelse (Ty =:= "Any?")) of
                true -> Nm;
                false -> (Nm ++ ": " ++ Ty)
            end,
            xar_sw_fmt_closure_params(al_cdr(Pnames), al_cdr(Ptypes), al_cons(Entry, Acc))
    end.

%% Render a Swift array index expression as `Int` (bare integer literal or `Int(expr)`).
% local
% -spec xar_sw_render_idx_expr(any(), any(), any()) -> string().
xar_sw_render_idx_expr(E, Env, Stbl) ->
    case is_number(E) of
        true -> al_str(E);
        false -> ("Int(" ++ xar_sw_render_expr(E, Env, Stbl) ++ ")")
    end.

%% Render a typed-vector or generic `vec-make` call as an idiomatic Swift repeating array initializer.
% local
% -spec xar_sw_render_vec_make(string(), any(), any(), any(), any()) -> string().
xar_sw_render_vec_make(Hn, Cnt, Fill, Env, Stbl) ->
    Nstr = xar_sw_render_idx_expr(Cnt, Env, Stbl),
    Fstr = xar_sw_render_expr(Fill, Env, Stbl),
    case (Hn =:= "i64-vec-make") of
        true -> ("[Int64](repeating: " ++ Fstr ++ ", count: " ++ Nstr ++ ")");
        false -> case (Hn =:= "f64-vec-make") of
            true -> ("[Double](repeating: " ++ Fstr ++ ", count: " ++ Nstr ++ ")");
            false -> case (Hn =:= "i32-vec-make") of
                true -> ("[Int32](repeating: " ++ case is_number(Fill) of
    true -> Fstr;
    false -> ("Int32(" ++ Fstr ++ ")")
end ++ ", count: " ++ Nstr ++ ")");
                false -> case (Hn =:= "f32-vec-make") of
                    true -> ("[Float](repeating: " ++ case is_float(Fill) of
    true -> Fstr;
    false -> ("Float(" ++ Fstr ++ ")")
end ++ ", count: " ++ Nstr ++ ")");
                    false -> case (Hn =:= "u8-vec-make") of
                        true -> ("[UInt8](repeating: " ++ case is_number(Fill) of
    true -> Fstr;
    false -> ("UInt8(" ++ Fstr ++ ")")
end ++ ", count: " ++ Nstr ++ ")");
                        false -> ("Array(repeating: " ++ Fstr ++ ", count: " ++ Nstr ++ ")")
                    end
                end
            end
        end
    end.

%% Render Swift collection, string, and conversion builtin expressions, returning nil if unhandled.
% local
% -spec xar_sw_render_std_builtin(string(), any(), integer(), any(), any()) -> any().
xar_sw_render_std_builtin(Hn, Args, N, Env, Stbl) ->
    case al_truthy(xar_str_eq2(Hn, "and", "or")) of
        true -> Fargs = xar_flatten_andor_args(Hn, Args, Env),
        case (not (is_list(Fargs) andalso Fargs =/= [])) of
            true -> case (Hn =:= "and") of
                true -> "true";
                false -> "false"
            end;
            false -> case (not al_pairp(al_cdr(Fargs))) of
                true -> xar_sw_render_expr(al_car(Fargs), Env, Stbl);
                false -> xar_fmt_bin_chain(
                    xar_sw_render_cond_list(Fargs, Env, Stbl, nil),
                    case (Hn =:= "and") of
                        true -> "&&";
                        false -> "||"
                    end,
                    "    ",
                    96
                )
            end
        end;
        false -> case ((Hn =:= "not") andalso (N =:= 1)) of
            true -> xar_sw_render_cond(al_cons('not', Args), Env, Stbl);
            false -> case ((Hn =:= "null") andalso (N =:= 1)) of
                true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ " == nil");
                false -> case ((Hn =:= "string-append") orelse (Hn =:= "cat") orelse (Hn =:= "str-cat")) of
                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                        true -> "\"\"";
                        false -> case (not al_pairp(al_cdr(Args))) of
                            true -> xar_sw_render_expr(al_car(Args), Env, Stbl);
                            false -> string_join(xar_sw_render_infix_args(Args, Env, Stbl, nil), " + ")
                        end
                    end;
                    false -> case (((Hn =:= "str") orelse (Hn =:= "int->str") orelse (Hn =:= "number-to-string")) andalso
                        (N =:= 1)) of
                        true -> ("String(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ")");
                        false -> case ((Hn =:= "string-to-number") andalso (N =:= 1)) of
                            true -> ("(Int64(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ") ?? 0)");
                            false -> case ((Hn =:= "int") andalso (N =:= 1)) of
                                true -> ("Int64(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                false -> case ((Hn =:= "f64") andalso (N =:= 1)) of
                                    true -> ("Double(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                    false -> case ((Hn =:= "f64-floor") andalso (N =:= 1)) of
                                        true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".rounded(.down)");
                                        false -> case ((Hn =:= "f64-ceil") andalso (N =:= 1)) of
                                            true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".rounded(.up)");
                                            false -> case ((Hn =:= "f64-trunc") andalso (N =:= 1)) of
                                                true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".rounded(.towardZero)");
                                                false -> case ((Hn =:= "cons") andalso (N =:= 2)) of
                                                    true -> {values, Cnt, Hs, Tail} = xar_peel_cons_chain(al_cons(cons, Args), Env, nil, 0),
                                                    case (Cnt >= 16) of
                                                        true ->
                                                            xar_wrap_cons_chain(
                                                                "(",
                                                                ", ",
                                                                ")",
                                                                xar_sw_render_expr_list(Hs, Env, Stbl, nil),
                                                                xar_sw_render_expr(Tail, Env, Stbl)
                                                            );
                                                        false -> ("(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ", " ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")")
                                                    end;
                                                    false -> case ((Hn =:= "car") andalso (N =:= 1)) of
                                                        true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".0");
                                                        false -> case ((Hn =:= "cdr") andalso (N =:= 1)) of
                                                            true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".1");
                                                            false -> case ((Hn =:= "list") andalso (N =:= 0)) of
                                                                true -> "[]";
                                                                false -> case (Hn =:= "__xa_vec_lit") of
                                                                    true -> {values, Cnt_1, Inner} = xar_peel_singleton_vec(al_cons('__xa_vec_lit', Args), 0),
                                                                    case (Cnt_1 >= 2) of
                                                                        true -> xar_repeat_wrap("[", "]", Cnt_1, xar_sw_render_expr(Inner, Env, Stbl));
                                                                        false -> xar_fmt_delim("[", "]", xar_sw_render_expr_list(Args, Env, Stbl, nil), "    ", nil, 96)
                                                                    end;
                                                                    false -> case ((Hn =:= "list") orelse (Hn =:= "vec")) of
                                                                        true -> xar_fmt_delim("[", "]", xar_sw_render_expr_list(Args, Env, Stbl, nil), "    ", nil, 96);
                                                                        false -> case ((Hn =:= "make-map") andalso (N =:= 0)) of
                                                                            true -> "[:]";
                                                                            false -> case (Hn =:= "map") of
                                                                                true -> xar_sw_render_map_expr(Args, Env, Stbl);
                                                                                false -> case (((Hn =:= "vec-make") orelse
                                                                                        (Hn =:= "i64-vec-make") orelse
                                                                                        (Hn =:= "f64-vec-make") orelse
                                                                                        (Hn =:= "i32-vec-make") orelse
                                                                                        (Hn =:= "f32-vec-make") orelse
                                                                                        (Hn =:= "u8-vec-make")) andalso
                                                                                    (N =:= 2)) of
                                                                                    true -> xar_sw_render_vec_make(Hn, al_car(Args), al_car(al_cdr(Args)), Env, Stbl);
                                                                                    false -> case (((Hn =:= "vec-ref") orelse
                                                                                            (Hn =:= "at") orelse
                                                                                            (Hn =:= "i64-vec-ref") orelse
                                                                                            (Hn =:= "f64-vec-ref") orelse
                                                                                            (Hn =:= "i32-vec-ref") orelse
                                                                                            (Hn =:= "f32-vec-ref") orelse
                                                                                            (Hn =:= "u8-vec-ref")) andalso
                                                                                        (N =:= 2)) of
                                                                                        true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ "[" ++ xar_sw_render_idx_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "]");
                                                                                        false -> case (((Hn =:= "map-get") orelse (Hn =:= "get")) andalso (N =:= 2)) of
                                                                                            true -> case xar_t15_sw_record_get(al_car(Args), al_car(al_cdr(Args)), Env, Stbl) of
                                                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                _ ->
                                                                                                    (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ "[" ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "]")
                                                                                            end;
                                                                                            false -> case (((Hn =:= "map-get-or") orelse (Hn =:= "get-or")) andalso (N =:= 3)) of
                                                                                                true -> case xar_t15_sw_record_get_or(
                                                                                                    al_car(Args),
                                                                                                    al_car(al_cdr(Args)),
                                                                                                    al_car(al_cdr(al_cdr(Args))),
                                                                                                    Env,
                                                                                                    Stbl
                                                                                                ) of
                                                                                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                    _ ->
                                                                                                        (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ "[" ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ", default: " ++ xar_sw_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl) ++ "]")
                                                                                                end;
                                                                                                false -> case (al_truthy(xar_str_eq2(Hn, "has", "map-has")) andalso (N =:= 2)) of
                                                                                                    true -> ("(" ++ xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".index(forKey: " ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ") != nil)");
                                                                                                    false -> case (al_truthy(xar_str_eq2(Hn, "put", "map-put")) andalso (N =:= 3)) of
                                                                                                        true -> V0 = xar_sw_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl),
                                                                                                        V = case (V0 =:= "nil") of
                                                                                                            true -> "Optional<Any>.none as Any";
                                                                                                            false -> V0
                                                                                                        end,
                                                                                                        (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".merging([" ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ": " ++ V ++ "]) { _, new in new }");
                                                                                                        false -> case (al_truthy(xar_str_eq2(Hn, "del", "map-del")) andalso (N =:= 2)) of
                                                                                                            true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".filter { $0.key != " ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ " }");
                                                                                                            false -> case ((Hn =:= "map-fold") andalso (N =:= 3)) of
                                                                                                                true -> {values, FnNm, E1} = xar_sw_env_alloc(mf_fn, Env),
                                                                                                                {values, InitNm, E2} = xar_sw_env_alloc(mf_init, E1),
                                                                                                                {values, MapNm, E3} = xar_sw_env_alloc(mf_map, E2),
                                                                                                                {values, AccNm, E4} = xar_sw_env_alloc(mf_acc, E3),
                                                                                                                {values, KvNm, _E5} = xar_sw_env_alloc(mf_kv, E4),
                                                                                                                ("({ let " ++ FnNm ++ " = " ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ "; let " ++ InitNm ++ " = " ++ xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "; let " ++ MapNm ++ " = " ++ xar_sw_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl) ++ "; return " ++ MapNm ++ ".reduce(" ++ InitNm ++ ") { " ++ AccNm ++ ", " ++ KvNm ++ " in " ++ FnNm ++ "(" ++ AccNm ++ ", " ++ KvNm ++ ".key, " ++ KvNm ++ ".value) } }())");
                                                                                                                false -> case (((Hn =:= "string-length") orelse
                                                                                                                        (Hn =:= "vec-len") orelse
                                                                                                                        (Hn =:= "map-len") orelse
                                                                                                                        (Hn =:= "length") orelse
                                                                                                                        (Hn =:= "i64-vec-len") orelse
                                                                                                                        (Hn =:= "f64-vec-len") orelse
                                                                                                                        (Hn =:= "i32-vec-len") orelse
                                                                                                                        (Hn =:= "f32-vec-len") orelse
                                                                                                                        (Hn =:= "u8-vec-len") orelse
                                                                                                                        (Hn =:= "len")) andalso
                                                                                                                    (N =:= 1)) of
                                                                                                                    true -> ("Int64(" ++ xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ ".count)");
                                                                                                                    false -> case ((Hn =:= "print") andalso (N >= 1)) of
                                                                                                                        true -> ("print(" ++ string_join(xar_sw_render_expr_list(Args, Env, Stbl, nil), ", ") ++ ")");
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
    end.

%% Dispatch symbol-headed call expressions to Swift special forms, builtins, struct/ADT ops, or user calls.
% local
% -spec xar_sw_render_builtin_expr(any(), any(), any()) -> string().
xar_sw_render_builtin_expr(Expr, Env, Stbl) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    case (Hn =:= "__xar_t15_call") of
        true -> xar_t15_sw_render_call(Args, Env, Stbl);
        false -> case (Hn =:= "__xar_t15_generic") of
            true -> xar_t15_sw_render_generic_call(Args, Env, Stbl);
            false -> case (Hn =:= "__xar_t18b_dyn_pack") of
                true -> xar_t18b_sw_dyn_pack(Args, Env, Stbl);
                false -> case (Hn =:= "__xar_t18b_dyn_call") of
                    true -> xar_t18b_sw_dyn_call(Args, Env, Stbl);
                    false -> case (Hn =:= "__xar_t21_vecop") of
                        true -> xar_t21_render_swift(Args, Env, Stbl);
                        false -> case ((not al_truthy(xar_go_special_head_p(Hn))) andalso
                            (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
                            true -> xar_fmt_delim(
                                (xar_sw_env_lookup(Hn, Env, Stbl) ++ "("),
                                ")",
                                xar_sw_render_expr_list(Args, Env, Stbl, nil),
                                "    ",
                                nil,
                                96
                            );
                            false -> case (Hn =:= "quote") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xar_sw_render_quote(al_car(Args));
                                    false -> "nil"
                                end;
                                false -> case (Hn =:= "quasiquote") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true -> xar_sw_render_qq(al_car(Args), Env, Stbl, 1);
                                        false -> "nil"
                                    end;
                                    false -> case ((Hn =:= "unquote") andalso (N =:= 1)) of
                                        true -> xar_sw_render_expr(al_car(Args), Env, Stbl);
                                        false -> case ((Hn =:= "unquote-splicing") andalso (N =:= 1)) of
                                            true -> ("alUnquoteSplice(" ++ xar_sw_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                            false -> case (Hn =:= "catch-return") of
                                                true -> ("alCatchReturn({\n" ++ xar_sw_render_stmts(
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false -> Args
    end,
    "ret",
    1,
    Env,
    Stbl,
    nil
) ++ "})");
                                                false -> case (Hn =:= "return-val") of
                                                    true -> ("alReturnVal(" ++ case (Args =:= nil orelse Args =:= []) of
    true -> "nil";
    false -> xar_sw_render_expr(al_car(Args), Env, Stbl)
end ++ ")");
                                                    false -> case (Hn =:= "->>") of
                                                        true -> xar_sw_render_expr(xar_desugar_thread(Args, Env), Env, Stbl);
                                                        false -> case al_truthy(xar_sw_infix_op(Hn)) of
                                                            true -> xar_sw_render_infix(Hn, Args, Env, Stbl);
                                                            false -> case ((Hn =:= "if") andalso (N >= 2)) of
                                                                true -> C = xar_sw_render_cond(al_car(Args), Env, Stbl),
                                                                Th = xar_sw_render_expr(al_car(al_cdr(Args)), Env, Stbl),
                                                                El = case (N >= 3) of
                                                                    true -> xar_sw_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                                                    false -> "nil"
                                                                end,
                                                                case (al_truthy(xar_str_contains_p(C, "\n")) orelse
                                                                    al_truthy(xar_str_contains_p(Th, "\n")) orelse
                                                                    al_truthy(xar_str_contains_p(El, "\n"))) of
                                                                    true -> xar_sw_render_iife(Expr, Env, Stbl);
                                                                    false -> ("(" ++ C ++ " ? " ++ Th ++ " : " ++ El ++ ")")
                                                                end;
                                                                false -> case ((Hn =:= "funcall") andalso (N >= 1)) of
                                                                    true -> (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Args), Env, Stbl)) ++ "(" ++ string_join(xar_sw_render_expr_list(al_cdr(Args), Env, Stbl, nil), ", ") ++ ")");
                                                                    false -> case (Hn =:= "values") of
                                                                        true -> Vals = xar_sw_render_expr_list(Args, Env, Stbl, nil),
                                                                        case (Vals =:= nil orelse Vals =:= []) of
                                                                            true -> "()";
                                                                            false -> case al_null(al_cdr(Vals)) of
                                                                                true -> al_car(Vals);
                                                                                false -> ("(" ++ string_join(Vals, ", ") ++ ")")
                                                                            end
                                                                        end;
                                                                        false -> case (Hn =:= "lambda") of
                                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                                true -> xar_sw_render_lambda_expr(al_car(Args), al_cdr(Args), Env, Stbl);
                                                                                false -> xar_sw_render_lambda_expr(nil, nil, Env, Stbl)
                                                                            end;
                                                                            false -> case (Hn =:= "error") of
                                                                                true -> Vals_1 = xar_sw_render_expr_list(Args, Env, Stbl, nil),
                                                                                ("fatalError(" ++ al_list_head_or(Vals_1, "\"error\"") ++ ")");
                                                                                false -> case ((Hn =:= "let") orelse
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
                                                                                    (Hn =:= "while")) of
                                                                                    true -> xar_sw_render_iife(Expr, Env, Stbl);
                                                                                    false -> Std = xar_sw_render_std_builtin(Hn, Args, N, Env, Stbl),
                                                                                    case (not (Std =:= nil orelse Std =:= [])) of
                                                                                        true -> Std;
                                                                                        false -> case al_truthy(xar_t21a_call_p(Hn, Env, Stbl)) of
                                                                                            true -> xar_t21a_sw_call(Hn, Args, Env, Stbl);
                                                                                            false -> Sa = xar_sw_try_struct_or_adt_call(Hn, Args, N, Env, Stbl),
                                                                                            case (not (Sa =:= nil orelse Sa =:= [])) of
                                                                                                true -> Sa;
                                                                                                false ->
                                                                                                    xar_fmt_delim(
                                                                                                        (xar_sw_env_lookup(Hn, Env, Stbl) ++ "("),
                                                                                                        ")",
                                                                                                        xar_sw_render_expr_list(Args, Env, Stbl, nil),
                                                                                                        "    ",
                                                                                                        nil,
                                                                                                        96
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
                            end
                        end
                    end
                end
            end
        end
    end.

%% Render any Alien expression in value position to an idiomatic Swift expression string.
% -spec xar_sw_render_expr(any(), any(), any()) -> string().
xar_sw_render_expr(Expr, Env, Stbl) ->
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, "swift");
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "nil";
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) of
                true -> "true";
                false -> case is_number(Expr) of
                    true -> xar_sw_int_lit(Expr);
                    false -> case is_float(Expr) of
                        true -> xar_sw_f64_lit(Expr);
                        false -> case is_list(Expr) of
                            true -> xar_sw_escape_str(Expr);
                            false -> case is_atom(Expr) of
                                true -> Raw = al_str(Expr),
                                case al_null(maps:get(Raw, xar_env_rmap(Env), nil)) of
                                    true ->
                                        Vinfo = xar_sw_prescan_lookup("__sw_adts", Raw, Env, Stbl),
                                        case ((not (Vinfo =:= nil orelse Vinfo =:= [])) andalso al_truthy(al_at(Vinfo, 3))) of
                                            true -> (xar_sw_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, xar_env_kw(Env)) ++ "." ++ al_at(Vinfo, 2));
                                            false -> xar_sw_env_lookup(Raw, Env, Stbl)
                                        end;
                                    false -> xar_sw_env_lookup(Raw, Env, Stbl)
                                end;
                                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                                    true -> {values, Cnt, Inner} = xar_peel_singleton_vec(Expr, 0),
                                    case (Cnt >= 2) of
                                        true -> xar_repeat_wrap("[", "]", Cnt, xar_sw_render_expr(Inner, Env, Stbl));
                                        false ->
                                            xar_fmt_delim(
                                                "[",
                                                "]",
                                                xar_sw_render_expr_list(xar_vec_to_list(Expr), Env, Stbl, nil),
                                                "    ",
                                                nil,
                                                96
                                            )
                                    end;
                                    false -> case (is_list(Expr) andalso Expr =/= []) of
                                        true -> case is_atom(al_car(Expr)) of
                                            true -> xar_sw_render_builtin_expr(Expr, Env, Stbl);
                                            false ->
                                                xar_fmt_delim(
                                                    (xar_sw_wrap_recv(xar_sw_render_expr(al_car(Expr), Env, Stbl)) ++ "("),
                                                    ")",
                                                    xar_sw_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                                    "    ",
                                                    nil,
                                                    96
                                                )
                                        end;
                                        false -> "nil"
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

