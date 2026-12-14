% [Alien pure view (erlang) | 69 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_kt_indent/1, xar_kt_escape_str/1, xar_kt_kw_map/0, xar_kt_mod_ns/2, xar_kt_sanitize_ident/2, xar_kt_pascal_ident/2, xar_kt_field_ident/2, xar_kt_build_mangle/2, xar_kt_stbl_kw/1, xar_kt_env_empty/1, xar_kt_env_alloc/2, xar_kt_env_alloc_wild/2, xar_kt_env_apply_import/3, xar_kt_env_seed_top_defs/3, xar_kt_lookup_pascal/4, xar_kt_env_lookup/3, xar_kt_render_type_list/6, xar_kt_render_type_tp/5, xar_kt_render_type/4, xar_kt_int_lit/1, xar_kt_f64_lit/1, xar_kt_render_quote/1, xar_kt_wrap_recv/1, xar_kt_render_expr_list/4, xar_kt_bool_expr_p/3, xar_kt_is_string_ty_p/1, xar_kt_str_expr_p/3, xar_kt_render_cond/3, xar_kt_prescan_lookup/4, xar_kt_qual_type/4, xar_kt_render_iife/3, xar_kt_render_values_expr/1, xar_kt_render_qq/4, xar_kt_render_expr/3]).

%% Return 4-space indentation for a Kotlin nesting level, fast-pathing depths 0..6.
% -spec xar_kt_indent(integer()) -> string().
xar_kt_indent(Lvl) ->
    xar_indent(Lvl).

%% Format a byte as a Kotlin `\u00NN` escape for ASCII control bytes or invalid UTF-8 bytes.
% local
% -spec xar_kt_u_byte(integer()) -> string().
xar_kt_u_byte(Cc) ->
    ("\\u00" ++ xar_hex_nibble(((Cc bsr 4) band 15)) ++ xar_hex_nibble((Cc band 15))).

%% Map ASCII control characters, quotes, backslashes, and `$` to canonical Kotlin string escapes.
% local
% -spec xar_kt_esc_ascii(integer()) -> string().
xar_kt_esc_ascii(Cc) ->
    case Cc of
        8 -> "\\b";
        9 -> "\\t";
        10 -> "\\n";
        13 -> "\\r";
        34 -> "\\\"";
        36 -> "\\$";
        92 -> "\\\\";
        _ -> xar_kt_u_byte(Cc)
    end.

%% Tail-recursively build a Kotlin double-quoted string literal escaping `$` interpolation triggers and raw bytes.
% local
% -spec xar_kt_escape_str_loop(string(), integer(), integer(), integer(), any()) -> string().
xar_kt_escape_str_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", xar_cge_flush(S, Seg, I, Acc)))));
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 36) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                        true ->
                            xar_kt_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_kt_esc_ascii(Cc), xar_cge_flush(S, Seg, I, Acc))
                            );
                        false -> xar_kt_escape_str_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                    end;
                false ->
                    K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_kt_escape_str_loop(S, al_wrap((I + K)), N, Seg, Acc);
                        false ->
                            xar_kt_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_kt_u_byte(Cc), xar_cge_flush(S, Seg, I, Acc))
                            )
                    end
            end
    end.

%% Wrap a byte string in a Kotlin double-quoted string literal safe against `$` interpolation and raw bytes.
% -spec xar_kt_escape_str(string()) -> string().
xar_kt_escape_str(S) ->
    xar_kt_escape_str_loop(S, 0, al_len(S), 0, nil).

%% Return the set of Kotlin hard reserved keywords escaped with backticks when used as identifiers.
% -spec xar_kt_kw_map() -> map().
xar_kt_kw_map() ->
    xar_list_to_set(
        [
            "as",
            "break",
            "class",
            "continue",
            "do",
            "else",
            "false",
            "for",
            "fun",
            "if",
            "in",
            "interface",
            "is",
            "null",
            "object",
            "package",
            "return",
            "super",
            "this",
            "throw",
            "true",
            "try",
            "typealias",
            "typeof",
            "val",
            "var",
            "when",
            "while"
        ]
    ).

%% Ensure a Kotlin identifier is non-empty, not underscore-only, does not start with a digit, and backtick-escapes hard keywords.
% local
% -spec xar_kt_fix_head(string(), any()) -> string().
xar_kt_fix_head(S, Kw) ->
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

%% Sanitize dot-separated module segments into a Kotlin PascalCase `object` namespace identifier.
% local
% -spec xar_kt_mod_pascal_segs(any(), any(), any()) -> string().
xar_kt_mod_pascal_segs(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xar_kt_mod_pascal_segs(al_cdr(Segs), Kw, al_cons(xar_kt_pascal_ident(al_car(Segs), Kw), Acc))
    end.

%% Convert a dotted Alien module name into its Kotlin PascalCase `object` namespace name.
% -spec xar_kt_mod_ns(string(), any()) -> string().
xar_kt_mod_ns(Mlow, Kw) ->
    xar_kt_mod_pascal_segs(xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil), Kw, nil).

%% Compute the base lowerCamelCase Kotlin identifier for a raw symbol, preserving qualified `mod/member` paths.
% local
% -spec xar_kt_sanitize_ident_base(string(), any()) -> string().
xar_kt_sanitize_ident_base(Raw, Kw) ->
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
                    (xar_kt_mod_ns(string:lowercase(Pfx), Kw) ++ "." ++ xar_kt_sanitize_ident(Mem, Kw));
                false -> xar_kt_fix_head(xar_go_san_loop(Raw, 0, N, nil, nil), Kw)
            end
    end.

%% Look up the injective mangled Kotlin identifier via `scache`, `mg:` override, or base camelCase sanitization.
% -spec xar_kt_sanitize_ident(string(), any()) -> string().
xar_kt_sanitize_ident(Raw, Kw) ->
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
                        false -> xar_kt_sanitize_ident_base(Raw, Kw)
                    end
            end
    end.

%% Convert a raw Alien name into a keyword-safe PascalCase Kotlin class, interface, or type-parameter name.
% -spec xar_kt_pascal_ident(string(), any()) -> string().
xar_kt_pascal_ident(Raw, Kw) ->
    xar_kt_fix_head(xar_pascal_loop(Raw, 0, al_len(Raw), true, nil), Kw).

%% Convert a raw Alien field name into a keyword-safe lowerCamelCase Kotlin property name.
% -spec xar_kt_field_ident(string(), any()) -> string().
xar_kt_field_ident(Raw, Kw) ->
    xar_kt_fix_head(xar_go_san_loop(string:lowercase(Raw), 0, al_len(Raw), nil, nil), Kw).

%% Strip surrounding backticks from a Kotlin identifier before appending a numeric disambiguation suffix.
% local
% -spec xar_kt_unquote_ident(string()) -> string().
xar_kt_unquote_ident(S) ->
    N = al_len(S),
    case ((N >= 2) andalso (al_at(S, 0) =:= 96) andalso (al_at(S, al_wrap((N - 1))) =:= 96)) of
        true -> al_sub(S, 1, al_wrap((N - 1)));
        false -> S
    end.

%% Precompute base Kotlin identifiers and a raw-to-base map in one pass for collision assignment.
% local
xar_kt_mangle_bases(Names, Kw, Bases, Bmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Bases, Bmap};
        false ->
            Raw = al_car(Names),
            B = xar_kt_sanitize_ident_base(Raw, Kw),
            xar_kt_mangle_bases(al_cdr(Names), Kw, al_put(Bases, B, true), al_put(Bmap, Raw, B))
    end.

%% Assign unique Kotlin identifiers across all program symbols while populating the `scache` memo table.
% local
xar_kt_mangle_assign(Names, Kw, Bases, Bmap, Taken, Ov, Scache) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Taken, Ov, Scache};
        false ->
            Raw = al_car(Names),
            B = maps:get(Raw, Bmap, nil),
            Cacheable = (bytes_find_byte(Raw, 0, 47) < 0),
            case ((Raw =:= "_") orelse (not maps:is_key(B, Taken))) of
                true ->
                    xar_kt_mangle_assign(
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
                    Stem = xar_kt_unquote_ident(B),
                    Cand = xar_mangle_fresh(Stem, 2, Taken, Bases),
                    xar_kt_mangle_assign(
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

%% Build the per-program Kotlin keyword, `scache`, and injective mangling table.
% -spec xar_kt_build_mangle(any(), any()) -> map().
xar_kt_build_mangle(Forms, Stbl) ->
    Kw00 = al_put(xar_kt_kw_map(), "qm-on", true),
    Kw0 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Names = xar_collect_syms(Forms, nil, #{}, nil),
    Taken0 = al_put(#{}, "_", true),
    {values, Bases, Bmap} = xar_kt_mangle_bases(Names, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_kt_mangle_assign(Names, Kw0, Bases, Bmap, Taken0, #{}, #{}),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw0, Ov)), scache, Scache).

%% Fetch the prebuilt Kotlin mangling/keyword table from `stbl`, falling back to the base keyword set.
% -spec xar_kt_stbl_kw(any()) -> map().
xar_kt_stbl_kw(Stbl) ->
    K = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__kw_kotlin", Stbl, nil)
    end,
    case (K =:= nil orelse K =:= []) of
        true -> xar_kt_kw_map();
        false -> K
    end.

%% Create a fresh Kotlin lexical scope environment backed by the symbol table's mangling map.
xar_kt_env_empty(Stbl) ->
    al_vec([#{}, #{}, xar_kt_stbl_kw(Stbl), nil, #{}, #{}]).

%% Allocate a collision-free Kotlin local variable name, appending numeric suffixes on shadowing collisions.
xar_kt_env_alloc(RawSym, Env) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_v"
    end,
    Kw = xar_env_kw(Env),
    Base = xar_kt_sanitize_ident(Raw, Kw),
    Rmap = xar_env_rmap(Env),
    Used = xar_env_used(Env),
    Chosen = case maps:is_key(Base, Used) of
        true -> xar_env_fresh_loop(xar_kt_unquote_ident(Base), 2, Used, Kw);
        false -> Base
    end,
    Nrmap = al_put(Rmap, Raw, Chosen),
    Nused = al_put(Used, Chosen, true),
    {values, Chosen, al_vec([Nrmap, Nused, Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)])}.

%% Allocate a fresh Kotlin local name while keeping `_` intact for destructuring discards.
xar_kt_env_alloc_wild(RawSym, Env) ->
    Raw = case is_atom(RawSym) of
        true -> al_str(RawSym);
        false -> "_"
    end,
    case (Raw =:= "_") of
        true -> {values, "_", Env};
        false -> xar_kt_env_alloc(RawSym, Env)
    end.

%% Mark sanitized imported symbol names as used in the Kotlin scope environment.
% local
xar_kt_add_used_idents(Ks, Kw, Used) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Used;
        false -> xar_kt_add_used_idents(al_cdr(Ks), Kw, al_put(Used, xar_kt_sanitize_ident(al_car(Ks), Kw), true))
    end.

%% Update Kotlin scope aliases and unqualified imports from an `(import ...)` form.
xar_kt_env_apply_import(Env, F, Stbl) ->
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
            U1 = xar_kt_add_used_idents(maps:keys(Uq1), Kw, xar_env_used(Env)),
            xar_env_with_mod(xar_env_with_used(Env, U1), xar_env_curmod(Env), Al1, Uq1)
    end.

%% Seed top-level or module-local function names into the Kotlin rename map.
% local
xar_kt_seed_def_names(Forms, Rmap, Kw) ->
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
                    xar_kt_seed_def_names(al_cdr(Forms), al_put(Rmap, Raw, xar_kt_sanitize_ident(Raw, Kw)), Kw);
                false -> xar_kt_seed_def_names(al_cdr(Forms), Rmap, Kw)
            end
    end.

%% Seed a Kotlin scope environment with definition names in the current top-level or module scope.
xar_kt_env_seed_top_defs(Forms, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Rm = xar_kt_seed_def_names(Forms, xar_env_rmap(Env), Kw),
    al_vec([Rm, xar_env_used(Env), Kw, xar_env_curmod(Env), xar_env_aliases(Env), xar_env_unqual(Env)]).

%% Resolve a type or ADT name to its Kotlin PascalCase identifier, qualifying cross-module references with `ModNs.`.
% -spec xar_kt_lookup_pascal(string(), any(), any(), any()) -> string().
xar_kt_lookup_pascal(Raw, Env, Stbl, Kw) ->
    {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
    case (not (Tmod =:= nil orelse Tmod =:= [])) of
        true ->
            Qlow = (Tmod ++ "/" ++ string:lowercase(Mem)),
            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
            end,
            Mbase = xar_kt_fix_head(
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> xar_pascal_loop(Mem, 0, al_len(Mem), true, nil);
                    false -> Hit
                end,
                Kw
            ),
            Cm = xar_env_curmod(Env),
            case ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= Tmod)) of
                true -> Mbase;
                false -> (xar_kt_mod_ns(Tmod, Kw) ++ "." ++ Mbase)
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
                    Mbase_1 = xar_kt_fix_head(
                        case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                            true -> xar_pascal_loop(Mem_1, 0, al_len(Mem_1), true, nil);
                            false -> Hit_1
                        end,
                        Kw
                    ),
                    (xar_kt_mod_ns(string:lowercase(Pfx), Kw) ++ "." ++ Mbase_1);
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
                    xar_kt_fix_head(Base, Kw)
            end
    end.

%% Resolve a value/function symbol reference in Kotlin, honoring locals, module qualifiers, and mangling.
% -spec xar_kt_env_lookup(string(), any(), any()) -> string().
xar_kt_env_lookup(Raw, Env, Stbl) ->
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
                        true -> xar_kt_sanitize_ident(Mem, Kw);
                        false -> (xar_kt_mod_ns(Tmod, Kw) ++ "." ++ xar_kt_sanitize_ident(Mem, Kw))
                    end;
                false -> xar_kt_sanitize_ident(Raw, Kw)
            end
    end.

%% Map a packed Alien primitive vector head name to its native Kotlin primitive array type.
% local
% -spec xar_kt_prim_vec_type(string()) -> string().
xar_kt_prim_vec_type(Hn) ->
    case (Hn =:= "f64-vec") of
        true -> "DoubleArray";
        false -> case (Hn =:= "i64-vec") of
            true -> "LongArray";
            false -> case (Hn =:= "f32-vec") of
                true -> "FloatArray";
                false -> case (Hn =:= "i32-vec") of
                    true -> "IntArray";
                    false -> case (Hn =:= "u8-vec") of
                        true -> "ByteArray";
                        false -> "List<Any?>"
                    end
                end
            end
        end
    end.

%% Translate a list of Alien type expressions into Kotlin type strings.
xar_kt_render_type_list(Tys, Kw, Env, Stbl, Tpset, Acc) ->
    case (not (is_list(Tys) andalso Tys =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_kt_render_type_list(
                al_cdr(Tys),
                Kw,
                Env,
                Stbl,
                Tpset,
                al_cons(xar_kt_render_type_tp(al_car(Tys), Kw, Env, Stbl, Tpset), Acc)
            )
    end.

%% Translate an atomic Alien type symbol into its idiomatic Kotlin type spelling.
% local
% -spec xar_kt_render_atom_type(any(), any(), any(), any(), any()) -> string().
xar_kt_render_atom_type(Ty, Kw, Env, Stbl, EffTp) ->
    {values, Isb, Nm} = xar_strip_bang(string:lowercase(al_str(Ty))),
    RawSym = case al_truthy(Isb) of
        true -> al_sub(al_str(Ty), 1, al_len(al_str(Ty)));
        false -> al_str(Ty)
    end,
    case ((not (EffTp =:= nil orelse EffTp =:= [])) andalso maps:is_key(Nm, EffTp)) of
        true -> Hit = maps:get(Nm, EffTp, nil),
        case is_list(Hit) of
            true -> Hit;
            false -> xar_kt_pascal_ident(Nm, Kw)
        end;
        false -> case ((Nm =:= "i64") orelse (Nm =:= "fixnum") orelse (Nm =:= "int")) of
            true -> "Long";
            false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                true -> "Double";
                false -> case (Nm =:= "f32") of
                    true -> "Float";
                    false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                        true -> "Boolean";
                        false -> case ((Nm =:= "str") orelse
                            (Nm =:= "string") orelse
                            (Nm =:= "slice") orelse
                            (Nm =:= "sym") orelse
                            (Nm =:= "symbol")) of
                            true -> "String";
                            false -> case (Nm =:= "f64-vec") of
                                true -> "DoubleArray";
                                false -> case (Nm =:= "i64-vec") of
                                    true -> "LongArray";
                                    false -> case (Nm =:= "f32-vec") of
                                        true -> "FloatArray";
                                        false -> case (Nm =:= "i32-vec") of
                                            true -> "IntArray";
                                            false -> case (Nm =:= "u8-vec") of
                                                true -> "ByteArray";
                                                false -> case ((Nm =:= "any") orelse
                                                    (Nm =:= "val") orelse
                                                    (Nm =:= "t") orelse
                                                    (Nm =:= "num") orelse
                                                    (Nm =:= "number")) of
                                                    true -> "Any?";
                                                    false -> case ((Nm =:= "list") orelse
                                                        (Nm =:= "vec") orelse
                                                        (Nm =:= "vector") orelse
                                                        (Nm =:= "pvec") orelse
                                                        (Nm =:= "tuple")) of
                                                        true -> "List<Any?>";
                                                        false -> case (Nm =:= "map") of
                                                            true -> "Map<Any?, Any?>";
                                                            false -> case (Nm =:= "pair") of
                                                                true -> "Pair<Any?, Any?>";
                                                                false -> case (Nm =:= "pid") of
                                                                    true -> "Any? /* pid */";
                                                                    false -> case (Nm =:= "future") of
                                                                        true -> "Any? /* future */";
                                                                        false -> xar_kt_lookup_pascal(RawSym, Env, Stbl, Kw)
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

%% Render a Kotlin tuple/values type: `Pair<A, B>` for 2, `Triple<A, B, C>` for 3, and `List<Any?>` with comment for 4+.
% local
% -spec xar_kt_render_tuple_type(any()) -> string().
xar_kt_render_tuple_type(Ts) ->
    N = xar_proper_list_len(Ts),
    case (N =:= 0) of
        true -> "Unit";
        false -> case (N =:= 1) of
            true -> al_car(Ts);
            false -> case (N =:= 2) of
                true -> ("Pair<" ++ al_car(Ts) ++ ", " ++ al_car(al_cdr(Ts)) ++ ">");
                false -> case (N =:= 3) of
                    true -> ("Triple<" ++ al_car(Ts) ++ ", " ++ al_car(al_cdr(Ts)) ++ ", " ++ al_nth(2, Ts) ++ ">");
                    false -> ("List<Any?> /* (" ++ xar_sk_sanitize_blk_cmt(string_join(xar_strip_blk_cmts_list(Ts, nil), ", ")) ++ ") */")
                end
            end
        end
    end.

%% Translate a compound Alien type form (nullable, List, Map, Pair/Triple, function, union, generic) into Kotlin.
% local
% -spec xar_kt_render_compound_type(any(), any(), any(), any(), any(), any()) -> string().
xar_kt_render_compound_type(Ty, Kw, Env, Stbl, Tpset, EffTp) ->
    {values, _Isb, Hn} = xar_strip_bang(string:lowercase(al_str(al_car(Ty)))),
    Args = xar_strip_eff_type_args(al_cdr(Ty), Hn, Stbl, xar_env_to_mod_ctx(Env)),
    case (Hn =:= "?") of
        true -> Inner = case (is_list(Args) andalso Args =/= []) of
            true -> xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
            false -> "Any?"
        end,
        xar_sk_make_optional(Inner);
        false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
            true -> Elem = case (is_list(Args) andalso Args =/= []) of
                true -> xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                false -> "Any?"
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
                true -> ("List<" ++ Elem ++ ">" ++ xar_t12_len_cmt_s(Slen));
                false -> case (Vlen < 0) of
                    true -> ("List<" ++ Elem ++ ">");
                    false -> ("List<" ++ Elem ++ ">" ++ xar_len_cmt(Vlen))
                end
            end;
            false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                true -> Vlen_1 = xar_prim_vec_len(Args),
                Slen_1 = xar_t12_len_ident(xar_t12_prim_vec_len_sym(Args, Stbl, EffTp), Kw),
                case (al_len(Slen_1) > 0) of
                    true -> (xar_kt_prim_vec_type(Hn) ++ xar_t12_len_cmt_s(Slen_1));
                    false -> case (Vlen_1 < 0) of
                        true -> xar_kt_prim_vec_type(Hn);
                        false -> (xar_kt_prim_vec_type(Hn) ++ xar_len_cmt(Vlen_1))
                    end
                end;
                false -> case (Hn =:= "map") of
                    true -> Kt = case (is_list(Args) andalso Args =/= []) of
                        true -> xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                        false -> "Any?"
                    end,
                    Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xar_kt_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                        false -> "Any?"
                    end,
                    ("Map<" ++ Kt ++ ", " ++ Vt ++ ">");
                    false -> case (Hn =:= "pair") of
                        true -> At = case (is_list(Args) andalso Args =/= []) of
                            true -> xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                            false -> "Any?"
                        end,
                        Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xar_kt_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                            false -> "Any?"
                        end,
                        ("Pair<" ++ At ++ ", " ++ Bt ++ ">");
                        false -> case ((Hn =:= "tuple") orelse (Hn =:= "values")) of
                            true -> xar_kt_render_tuple_type(xar_kt_render_type_list(Args, Kw, Env, Stbl, Tpset, nil));
                            false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                    true -> xar_kt_render_type_list(al_car(Args), Kw, Env, Stbl, Tpset, nil);
                                    false -> nil
                                end,
                                Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                    true -> xar_kt_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                    false -> "Any?"
                                end,
                                ("(" ++ string_join(Ps, ", ") ++ ") -> " ++ Rt);
                                false -> case (Hn =:= "or") of
                                    true -> Sn = xar_t12_sym_union_names(xar_flatten_or_args(Args)),
                                    case (not (Sn =:= nil orelse Sn =:= [])) of
                                        true -> ("String" ++ xar_sk_sym_cmt(Sn));
                                        false ->
                                            Ts = xar_dedup_strs(
                                                xar_strip_blk_cmts_list(
                                                    xar_kt_render_type_list(xar_flatten_or_args(Args), Kw, Env, Stbl, Tpset, nil),
                                                    nil
                                                )
                                            ),
                                            case (Ts =:= nil orelse Ts =:= []) of
                                                true -> "Any?";
                                                false -> case al_null(al_cdr(Ts)) of
                                                    true -> al_car(Ts);
                                                    false -> ("Any? /* " ++ xar_sk_sanitize_blk_cmt(string_join(Ts, " | ")) ++ " */")
                                                end
                                            end
                                    end;
                                    false -> case (Hn =:= "struct") of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                            true -> xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                            false -> "Any?"
                                        end;
                                        false -> case al_truthy(xar_str_eq2(Hn, "pid", "future")) of
                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                true ->
                                                    Inner_1 = xar_sk_sanitize_blk_cmt(xar_strip_blk_cmts(xar_kt_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset))),
                                                    ("Any? /* " ++ Hn ++ "<" ++ Inner_1 ++ "> */");
                                                false -> ("Any? /* " ++ Hn ++ " */")
                                            end;
                                            false -> Cname = xar_kt_lookup_pascal(al_str(al_car(Ty)), Env, Stbl, Kw),
                                            Ts_1 = xar_kt_render_type_list(Args, Kw, Env, Stbl, EffTp, nil),
                                            case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                true -> Cname;
                                                false -> (Cname ++ "<" ++ string_join(Ts_1, ", ") ++ ">")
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

%% Translate any Alien gradual type expression into Kotlin type syntax, preserving Wave-T12/T15 refinements, singletons, records, and projections.
% -spec xar_kt_render_type_tp(any(), any(), any(), any(), any()) -> string().
xar_kt_render_type_tp(Ty0, Kw, Env, Stbl, Tpset) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    EffTp = xar_eff_tpset(Tpset, Stbl),
    case al_truthy(xar_t15_record_p(Ty)) of
        true -> xar_t15_render_record(Ty, "kotlin", Kw, Env, Stbl, EffTp);
        false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
            true -> xar_t18b_render_dyn_type(Ty, "kotlin", Kw, Env, Stbl, EffTp);
            false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                true -> xar_t15_kt_render_projection(Ty, Kw, Env, Stbl, EffTp);
                false -> case al_truthy(xar_t12_sym_lit_p(Ty)) of
                    true -> ("String" ++ xar_sk_sym_cmt([xar_t12_sym_lit_name(Ty)]));
                    false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
                        true -> (xar_kt_render_type_tp(xar_t12_refine_base(Ty), Kw, Env, Stbl, Tpset) ++ " /* " ++ xar_sk_sanitize_blk_cmt(xar_t12_refine_note(Ty)) ++ " */");
                        false -> case is_atom(Ty) of
                            true -> xar_kt_render_atom_type(Ty, Kw, Env, Stbl, EffTp);
                            false -> case ((is_list(Ty) andalso Ty =/= []) andalso is_atom(al_car(Ty))) of
                                true -> xar_kt_render_compound_type(Ty, Kw, Env, Stbl, Tpset, EffTp);
                                false -> "Any?"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Translate an Alien type expression into Kotlin without active generic type parameters.
% -spec xar_kt_render_type(any(), any(), any(), any()) -> string().
xar_kt_render_type(Ty, Kw, Env, Stbl) ->
    xar_kt_render_type_tp(Ty, Kw, Env, Stbl, nil).

%% Render a Kotlin 64-bit `Long` literal (`123L`), using `BigInteger("...")` when outside signed 64-bit range.
% -spec xar_kt_int_lit(any()) -> string().
xar_kt_int_lit(Q) ->
    case ((Q > 9223372036854775807) orelse (Q < -9223372036854775808)) of
        true -> ("java.math.BigInteger(\"" ++ al_str(Q) ++ "\")");
        false -> (al_str(Q) ++ "L")
    end.

%% Render a Kotlin floating-point literal, mapping NaN and +/-Inf to standard Kotlin `Double` constants.
% -spec xar_kt_f64_lit(any()) -> string().
xar_kt_f64_lit(X) ->
    T0 = al_str(X),
    case (not (X == X)) of
        true -> "Double.NaN";
        false -> case (T0 =:= "inf") of
            true -> "Double.POSITIVE_INFINITY";
            false -> case (T0 =:= "-inf") of
                true -> "Double.NEGATIVE_INFINITY";
                false -> T0
            end
        end
    end.

%% Fold reversed element expressions into nested Kotlin `Pair(...)` calls for dotted quoted lists.
% local
% -spec xar_kt_fold_cons(any(), any()) -> string().
xar_kt_fold_cons(Ritems, TailStr) ->
    case (Ritems =:= nil orelse Ritems =:= []) of
        true -> TailStr;
        false -> xar_kt_fold_cons(al_cdr(Ritems), ("Pair(" ++ al_car(Ritems) ++ ", " ++ TailStr ++ ")"))
    end.

%% Render a quoted list as a Kotlin `listOf(...)` / `emptyList()` call, falling back to nested `Pair` on dotted tails.
% local
% -spec xar_kt_render_quote_list(any(), any()) -> string().
xar_kt_render_quote_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Acc =:= nil orelse Acc =:= []) of
            true -> "emptyList()";
            false -> xar_fmt_delim_packed("listOf(", ")", lists:reverse(Acc), "    ", nil, 96)
        end;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_kt_render_quote_list(al_cdr(Xs), al_cons(xar_kt_render_quote(al_car(Xs)), Acc));
            false -> xar_kt_fold_cons(Acc, xar_kt_render_quote(Xs))
        end
    end.

%% Render quoted Alien data into idiomatic Kotlin literals (`null`, `true`, numbers, strings, `listOf`).
% -spec xar_kt_render_quote(any()) -> string().
xar_kt_render_quote(Q) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> "null";
        false -> case (Q =:= true) of
            true -> "true";
            false -> case is_number(Q) of
                true -> xar_kt_int_lit(Q);
                false -> case is_float(Q) of
                    true -> xar_kt_f64_lit(Q);
                    false -> case is_list(Q) of
                        true -> xar_kt_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> xar_kt_escape_str(al_str(Q));
                            false -> case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
                                true -> xar_kt_render_quote_list(xar_vec_to_list(Q), nil);
                                false -> case (is_list(Q) andalso Q =/= []) of
                                    true -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= '__xa_vec_lit')) of
                                        true -> xar_kt_render_quote_list(al_cdr(Q), nil);
                                        false -> xar_kt_render_quote_list(Q, nil)
                                    end;
                                    false -> xar_kt_escape_str(format_sexp(Q))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parenthesize a Kotlin receiver expression when spaces or a leading unary minus could change precedence.
% -spec xar_kt_wrap_recv(string()) -> string().
xar_kt_wrap_recv(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> "null";
        false ->
            C0 = al_at(S, 0),
            case ((C0 =:= 45) orelse
                (al_truthy(xar_str_contains_p(S, " ")) andalso (not al_truthy(xar_balanced_wrap_p(S, 40, 41))))) of
                true -> ("(" ++ S ++ ")");
                false -> S
            end
    end.

%% Render a list of expressions into Kotlin expression strings.
xar_kt_render_expr_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_kt_render_expr_list(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_kt_render_expr(al_car(Xs), Env, Stbl), Acc)
            );
            false -> lists:reverse(al_cons(xar_kt_render_expr(Xs, Env, Stbl), Acc))
        end
    end.

%% Render each operand of a Kotlin boolean condition chain.
% local
xar_kt_render_cond_list(Xs, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xar_kt_render_cond_list(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_kt_render_cond(al_car(Xs), Env, Stbl), Acc)
            )
    end.

%% Check whether an expression statically produces a Kotlin `Boolean` (so conditions avoid bogus `!= null`).
% -spec xar_kt_bool_expr_p(any(), any(), any()) -> boolean().
xar_kt_bool_expr_p(Expr, Env, Stbl) ->
    case al_truthy(xar_static_bool_p(Expr, Env)) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    begin
                        Bm = maps:get("__kt_lbools", Stbl, nil),
                        ((not (Bm =:= nil orelse Bm =:= [])) andalso
                            maps:is_key(xar_kt_env_lookup(al_str(Expr), Env, Stbl), Bm))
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
                                    xar_kt_bool_expr_p(xar_list_last(Args), Env, Stbl);
                                false -> nil
                            end;
                            false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                (is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args))) of
                                true -> xar_kt_bool_expr_p(xar_list_last(al_cdr(Args)), Env, Stbl);
                                false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_pairp(al_cdr(al_cdr(Args)))) of
                                    true -> xar_kt_bool_expr_p(xar_list_last(al_cdr(al_cdr(Args))), Env, Stbl);
                                    false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 3)) of
                                        true -> case al_truthy(xar_kt_bool_expr_p(al_car(al_cdr(Args)), Env, Stbl)) of
                                            true ->
                                                xar_kt_bool_expr_p(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                            false -> nil
                                        end;
                                        false -> case ((xar_proper_list_len(Args) =:= 1) andalso
                                            (not al_null(xar_kt_prescan_lookup("__kt_preds", Hn, Env, Stbl)))) of
                                            true -> true;
                                            false -> case (not al_null(xar_kt_prescan_lookup("__kt_bfns", Hn, Env, Stbl))) of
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

%% Check whether a rendered Kotlin type spelling represents a `String` (including refined or nullable strings).
% -spec xar_kt_is_string_ty_p(string()) -> boolean().
xar_kt_is_string_ty_p(Ty) ->
    case (Ty =:= "String") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_len(Ty) >= 7) of
                true ->
                    case string_eq_at(Ty, 0, "String ") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            string_eq_at(Ty, 0, "String?")
                    end;
                false -> nil
            end
    end.

%% Check whether a built-in Alien operation always returns a `String` in Kotlin.
% local
% -spec xar_kt_str_builtin_p(string()) -> boolean().
xar_kt_str_builtin_p(Hn) ->
    ((Hn =:= "cat") orelse
        (Hn =:= "string-append") orelse
        (Hn =:= "str-cat") orelse
        (Hn =:= "str") orelse
        (Hn =:= "sub") orelse
        (Hn =:= "substring") orelse
        (Hn =:= "slice") orelse
        (Hn =:= "string-downcase") orelse
        (Hn =:= "string-upcase") orelse
        (Hn =:= "int->str") orelse
        (Hn =:= "f64->str") orelse
        (Hn =:= "sym->str") orelse
        (Hn =:= "number-to-string") orelse
        (Hn =:= "string-join") orelse
        (Hn =:= "bytes-concat") orelse
        (Hn =:= "string-trim") orelse
        (Hn =:= "string-replace") orelse
        (Hn =:= "format-sexp") orelse
        (Hn =:= "char->str") orelse
        (Hn =:= "read-file") orelse
        (Hn =:= "read-line")).

%% Check whether an expression statically produces a Kotlin `String` (so `len` emits `.length` instead of `.size`).
% -spec xar_kt_str_expr_p(any(), any(), any()) -> boolean().
xar_kt_str_expr_p(Expr, Env, Stbl) ->
    case is_list(Expr) of
        true -> true;
        false -> case is_atom(Expr) of
            true -> case (not (Stbl =:= nil orelse Stbl =:= [])) of
                true ->
                    begin
                        Sm = maps:get("__kt_lstrs", Stbl, nil),
                        ((not (Sm =:= nil orelse Sm =:= [])) andalso
                            maps:is_key(xar_kt_env_lookup(al_str(Expr), Env, Stbl), Sm))
                    end;
                false -> nil
            end;
            false -> case ((is_list(Expr) andalso Expr =/= []) andalso is_atom(al_car(Expr))) of
                true -> Hn = al_str(al_car(Expr)),
                Args = al_cdr(Expr),
                case ((Hn =:= "__xar_t15_call") andalso (is_list(Args) andalso Args =/= [])) of
                    true -> xar_kt_alien_str_ty_p(al_nth(5, al_car(Args)));
                    false -> case (((Hn =:= "get") orelse (Hn =:= "map-get") orelse (Hn =:= "get-or") orelse (Hn =:= "map-get-or")) andalso
                        (is_list(Args) andalso Args =/= []) andalso
                        al_pairp(al_cdr(Args))) of
                        true -> Fld = xar_t15_sk_record_field_for(al_car(Args), al_car(al_cdr(Args)), Env, Stbl),
                        case (not (Fld =:= nil orelse Fld =:= [])) of
                            true ->
                                xar_kt_alien_str_ty_p(xar_t15_record_field_type(Fld));
                            false -> nil
                        end;
                        false -> case (al_null(maps:get(Hn, xar_env_rmap(Env), nil)) andalso al_truthy(xar_kt_str_builtin_p(Hn))) of
                            true -> true;
                            false -> case ((Hn =:= "quote") andalso (is_list(Args) andalso Args =/= [])) of
                                true -> (is_list(al_car(Args)) orelse is_atom(al_car(Args)));
                                false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true ->
                                            xar_kt_str_expr_p(xar_list_last(Args), Env, Stbl);
                                        false -> nil
                                    end;
                                    false -> case (((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) andalso
                                        (is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args))) of
                                        true -> xar_kt_str_expr_p(xar_list_last(al_cdr(Args)), Env, Stbl);
                                        false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                                            (is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            al_pairp(al_cdr(al_cdr(Args)))) of
                                            true -> xar_kt_str_expr_p(xar_list_last(al_cdr(al_cdr(Args))), Env, Stbl);
                                            false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 3)) of
                                                true -> case al_truthy(xar_kt_str_expr_p(al_car(al_cdr(Args)), Env, Stbl)) of
                                                    true ->
                                                        xar_kt_str_expr_p(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                                    false -> nil
                                                end;
                                                false -> case ((xar_proper_list_len(Args) =:= 1) andalso
                                                    (not al_null(xar_kt_prescan_lookup("__kt_saccs", Hn, Env, Stbl)))) of
                                                    true -> true;
                                                    false -> case (not al_null(xar_kt_prescan_lookup("__kt_sfns", Hn, Env, Stbl))) of
                                                        true -> true;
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
                end;
                false -> nil
            end
        end
    end.

%% Render an expression in Kotlin boolean context using native `!`, `&&`, `||`, and `!= null` only for non-booleans.
% -spec xar_kt_render_cond(any(), any(), any()) -> string().
xar_kt_render_cond(Expr, Env, Stbl) ->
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
        true -> xar_t18_expr(Expr, Env, Stbl, "kotlin");
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
            true -> Inner = al_car(Args),
            case ((is_list(Inner) andalso Inner =/= []) andalso
                is_atom(al_car(Inner)) andalso
                (al_str(al_car(Inner)) =:= "null") andalso
                (xar_proper_list_len(al_cdr(Inner)) =:= 1) andalso
                al_null(maps:get("null", xar_env_rmap(Env), nil))) of
                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(al_cdr(Inner)), Env, Stbl)) ++ " != null");
                false -> ("!" ++ xar_kt_wrap_recv(xar_kt_render_cond(Inner, Env, Stbl)))
            end;
            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                true -> xar_fmt_bin_chain(
                    xar_kt_render_cond_list(Args, Env, Stbl, nil),
                    case (Hn =:= "and") of
                        true -> "&&";
                        false -> "||"
                    end,
                    "    ",
                    96
                );
                false -> S = xar_kt_render_expr(Expr, Env, Stbl),
                case al_truthy(xar_kt_bool_expr_p(Expr, Env, Stbl)) of
                    true -> S;
                    false -> (xar_kt_wrap_recv(S) ++ " != null")
                end
            end
        end
    end.

%% Map Alien arithmetic, bitwise, and comparison primitives to Kotlin infix operator tokens.
% local
% -spec xar_kt_infix_op(string()) -> any().
xar_kt_infix_op(Hn) ->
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
                            true -> "and";
                            false -> case (Hn =:= "fxor") of
                                true -> "or";
                                false -> case (Hn =:= "fxxor") of
                                    true -> "xor";
                                    false -> case (Hn =:= "fxshl") of
                                        true -> "shl";
                                        false -> case (Hn =:= "fxshr") of
                                            true -> "shr";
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

%% Check whether a Kotlin infix operator is a comparison requiring chained `&&` for 3+ operands.
% local
% -spec xar_kt_cmp_op_p(string()) -> boolean().
xar_kt_cmp_op_p(Op) ->
    ((Op =:= "<") orelse
        (Op =:= "<=") orelse
        (Op =:= ">") orelse
        (Op =:= ">=") orelse
        (Op =:= "==")).

%% Expand variadic comparisons into pairwise Kotlin `&&` conjunctions.
% local
% -spec xar_kt_render_cmp_chain(string(), any(), any()) -> string().
xar_kt_render_cmp_chain(Op, Vals, Acc) ->
    case ((Vals =:= nil orelse Vals =:= []) orelse al_null(al_cdr(Vals))) of
        true -> string_join(lists:reverse(Acc), " && ");
        false ->
            xar_kt_render_cmp_chain(
                Op,
                al_cdr(Vals),
                al_cons((al_car(Vals) ++ " " ++ Op ++ " " ++ al_car(al_cdr(Vals))), Acc)
            )
    end.

%% Render an infix operand in Kotlin, parenthesizing nested binary or inline conditional subexpressions.
% local
% -spec xar_kt_render_infix_arg(any(), any(), any()) -> string().
xar_kt_render_infix_arg(Arg, Env, Stbl) ->
    S = xar_kt_render_expr(Arg, Env, Stbl),
    case ((is_list(Arg) andalso Arg =/= []) andalso
        is_atom(al_car(Arg)) andalso
        (not ((al_len(S) >= 5) andalso al_truthy(string_eq_at(S, 0, "run {")))) andalso
        al_truthy(begin
            H = al_str(al_car(Arg)),
            case (not al_null(xar_kt_infix_op(H))) of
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

%% Render a list of infix operands in Kotlin with precedence-safe parenthesization.
% local
xar_kt_render_infix_args(Xs, Env, Stbl, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> lists:reverse(Acc);
        false ->
            xar_kt_render_infix_args(
                al_cdr(Xs),
                Env,
                Stbl,
                al_cons(xar_kt_render_infix_arg(al_car(Xs), Env, Stbl), Acc)
            )
    end.

%% Render an Alien infix call in Kotlin, handling 0-ary identities, unary negation, and comparison chains.
% local
% -spec xar_kt_render_infix(string(), any(), any(), any()) -> string().
xar_kt_render_infix(Hn, Args, Env, Stbl) ->
    Op = xar_kt_infix_op(Hn),
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
            true -> "0L";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "1L";
                false -> (xar_kt_sanitize_ident(Hn, xar_env_kw(Env)) ++ "()")
            end
        end;
        false -> case (N =:= 1) of
            true -> A0 = xar_kt_render_expr(al_car(Args), Env, Stbl),
            case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
                true -> ("-" ++ xar_kt_wrap_recv(A0));
                false -> case ((Hn =:= "+") orelse
                    (Hn =:= "fx+") orelse
                    (Hn =:= "f64+") orelse
                    (Hn =:= "*") orelse
                    (Hn =:= "fx*") orelse
                    (Hn =:= "f64*")) of
                    true -> A0;
                    false -> (xar_kt_sanitize_ident(Hn, xar_env_kw(Env)) ++ "(" ++ A0 ++ ")")
                end
            end;
            false -> case (al_truthy(xar_kt_cmp_op_p(Op)) andalso (N >= 3)) of
                true -> xar_kt_render_cmp_chain(Op, xar_kt_render_infix_args(Args, Env, Stbl, nil), nil);
                false -> Vals = xar_kt_render_infix_args(Args, Env, Stbl, nil),
                string_join(Vals, (" " ++ Op ++ " "))
            end
        end
    end.

%% Pair alternating key/value expressions into Kotlin `k to v` map entries.
% local
xar_kt_map_pairs(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V = al_list_head_or(al_cdr(Vals), "null"),
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            xar_kt_map_pairs(Rem, al_cons((K ++ " to " ++ V), Acc))
    end.

%% Render `(map k1 v1 ...)` as Kotlin `emptyMap()` or `mapOf(k1 to v1, ...)`.
% local
% -spec xar_kt_render_map_expr(any(), any(), any()) -> string().
xar_kt_render_map_expr(Args, Env, Stbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "emptyMap()";
        false ->
            xar_fmt_delim(
                "mapOf(",
                ")",
                xar_kt_map_pairs(xar_kt_render_expr_list(Args, Env, Stbl, nil), nil),
                "    ",
                nil,
                96
            )
    end.

%% Look up a prescanned Kotlin helper table entry using both module-resolved and bare lowercase keys.
% -spec xar_kt_prescan_lookup(string(), string(), any(), any()) -> any().
xar_kt_prescan_lookup(Tbl, Hn, Env, Stbl) ->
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

%% Qualify a prescanned Kotlin type name with its `object` namespace when referenced from outside that module.
% -spec xar_kt_qual_type(any(), string(), any(), any()) -> string().
xar_kt_qual_type(OwnerMod, Tname, Env, Kw) ->
    Cm = xar_env_curmod(Env),
    case ((OwnerMod =:= nil orelse OwnerMod =:= []) orelse
        ((not (Cm =:= nil orelse Cm =:= [])) andalso (Cm =:= OwnerMod))) of
        true -> Tname;
        false -> (xar_kt_mod_ns(OwnerMod, Kw) ++ "." ++ Tname)
    end.

%% Try rendering a prescanned struct constructor, property accessor, `.copy(...)` updater, predicate, or ADT constructor in Kotlin.
% local
% -spec xar_kt_try_struct_or_adt_call(string(), any(), integer(), any(), any()) -> any().
xar_kt_try_struct_or_adt_call(Hn, Args, N, Env, Stbl) ->
    Kw = xar_env_kw(Env),
    Ctor = xar_kt_prescan_lookup("__kt_ctors", Hn, Env, Stbl),
    Acc = case ((Ctor =:= nil orelse Ctor =:= []) andalso (N =:= 1)) of
        true -> xar_kt_prescan_lookup("__kt_accs", Hn, Env, Stbl);
        false -> nil
    end,
    Upd = case ((Ctor =:= nil orelse Ctor =:= []) andalso (Acc =:= nil orelse Acc =:= []) andalso (N =:= 2)) of
        true -> xar_kt_prescan_lookup("__kt_upds", Hn, Env, Stbl);
        false -> nil
    end,
    Pred = case ((Ctor =:= nil orelse Ctor =:= []) andalso
        (Acc =:= nil orelse Acc =:= []) andalso
        (Upd =:= nil orelse Upd =:= []) andalso
        (N =:= 1)) of
        true -> xar_kt_prescan_lookup("__kt_preds", Hn, Env, Stbl);
        false -> nil
    end,
    Vinfo = case ((Ctor =:= nil orelse Ctor =:= []) andalso
        (Acc =:= nil orelse Acc =:= []) andalso
        (Upd =:= nil orelse Upd =:= []) andalso
        (Pred =:= nil orelse Pred =:= [])) of
        true -> xar_kt_prescan_lookup("__kt_adts", Hn, Env, Stbl);
        false -> nil
    end,
    case (not (Ctor =:= nil orelse Ctor =:= [])) of
        true -> Sname = xar_kt_qual_type(al_at(Ctor, 0), al_at(Ctor, 1), Env, Kw),
        Vals = xar_kt_render_expr_list(Args, Env, Stbl, nil),
        (Sname ++ "(" ++ string_join(Vals, ", ") ++ ")");
        false -> case (not (Acc =:= nil orelse Acc =:= [])) of
            true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ "." ++ Acc);
            false -> case (not (Upd =:= nil orelse Upd =:= [])) of
                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".copy(" ++ Upd ++ " = " ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")");
                false -> case (not (Pred =:= nil orelse Pred =:= [])) of
                    true -> ("(" ++ xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ " is " ++ xar_kt_qual_type(al_at(Pred, 0), al_at(Pred, 1), Env, Kw) ++ ")");
                    false -> case (not (Vinfo =:= nil orelse Vinfo =:= [])) of
                        true -> Owner = xar_kt_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, Kw),
                        Vcls = al_at(Vinfo, 2),
                        IsObj = al_at(Vinfo, 4),
                        Vals_1 = xar_kt_render_expr_list(Args, Env, Stbl, nil),
                        case ((Vals_1 =:= nil orelse Vals_1 =:= []) andalso al_truthy(IsObj)) of
                            true -> (Owner ++ "." ++ Vcls);
                            false -> (Owner ++ "." ++ Vcls ++ "(" ++ string_join(Vals_1, ", ") ++ ")")
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% Wrap a statement-oriented Alien form in a Kotlin `run { ... }` expression block.
% -spec xar_kt_render_iife(any(), any(), any()) -> string().
xar_kt_render_iife(Expr, Env, Stbl) ->
    Bstr = xar_kt_render_stmts([Expr], "expr", 1, Env, Stbl, nil),
    ("run {\n" ++ Bstr ++ "}").

%% Format Kotlin lambda parameters (`x: Long, y: String` or bare `x, y` when untyped).
% local
% -spec xar_kt_fmt_lambda_params(any(), any(), any()) -> string().
xar_kt_fmt_lambda_params(Pnames, Ptypes, Acc) ->
    case (Pnames =:= nil orelse Pnames =:= []) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Nm = al_car(Pnames),
            Ty = al_car(Ptypes),
            Entry = case (Ty =:= "Any?") of
                true -> Nm;
                false -> (Nm ++ ": " ++ Ty)
            end,
            xar_kt_fmt_lambda_params(al_cdr(Pnames), al_cdr(Ptypes), al_cons(Entry, Acc))
    end.

%% Render a Kotlin lambda expression `{ x -> ... }`, keeping simple 1-expression lambdas inline.
% local
% -spec xar_kt_render_lambda_expr(any(), any(), any(), any()) -> string().
xar_kt_render_lambda_expr(Params, Rest, Env, Stbl) ->
    {values, _HasRet, _RawRet, Body} = xar_split_defun_body(Rest),
    {values, Pnames, Ptypes, _Hr, _Preqs, _Uniqs, Env2} = xar_kt_bind_params(Params, nil, Env, Stbl),
    Stbl2 = xar_kt_record_param_types(Pnames, Ptypes, Stbl),
    Pstr = xar_kt_fmt_lambda_params(Pnames, Ptypes, nil),
    Hdr = case (Pnames =:= nil orelse Pnames =:= []) of
        true -> "";
        false -> (Pstr ++ " ->")
    end,
    B1 = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    case (al_null(al_cdr(B1)) andalso (not al_truthy(xar_go_compound_form_p(al_car(B1))))) of
        true ->
            Es = xar_kt_render_expr(al_car(B1), Env2, Stbl2),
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
end ++ "\n" ++ xar_kt_render_stmts(B1, "expr", 1, Env2, Stbl2, nil) ++ "}")
            end;
        false ->
            ("{" ++ case (al_len(Hdr) =:= 0) of
    true -> "";
    false -> (" " ++ Hdr)
end ++ "\n" ++ xar_kt_render_stmts(B1, "expr", 1, Env2, Stbl2, nil) ++ "}")
    end.

%% Render a Kotlin multi-value constructor (`Pair`, `Triple`, or `listOf`).
% -spec xar_kt_render_values_expr(any()) -> string().
xar_kt_render_values_expr(Vals) ->
    N = xar_proper_list_len(Vals),
    case (N =:= 0) of
        true -> "Unit";
        false -> case (N =:= 1) of
            true -> al_car(Vals);
            false -> case (N =:= 2) of
                true -> ("Pair(" ++ al_car(Vals) ++ ", " ++ al_car(al_cdr(Vals)) ++ ")");
                false -> case (N =:= 3) of
                    true -> ("Triple(" ++ al_car(Vals) ++ ", " ++ al_car(al_cdr(Vals)) ++ ", " ++ al_nth(2, Vals) ++ ")");
                    false -> xar_fmt_delim_packed("listOf(", ")", Vals, "    ", nil, 96)
                end
            end
        end
    end.

%% Render a Kotlin array/list index expression as `Int` (`0` for literals, `idx.toInt()` for expressions).
% local
% -spec xar_kt_render_idx_expr(any(), any(), any()) -> string().
xar_kt_render_idx_expr(E, Env, Stbl) ->
    case (is_number(E) andalso (E >= -2147483648) andalso (E =< 2147483647)) of
        true -> al_str(E);
        false -> (xar_kt_wrap_recv(xar_kt_render_expr(E, Env, Stbl)) ++ ".toInt()")
    end.

%% Render a typed-vector or generic `vec-make` call as an idiomatic Kotlin array/list constructor.
% local
% -spec xar_kt_render_vec_make(string(), any(), any(), any(), any()) -> string().
xar_kt_render_vec_make(Hn, Cnt, Fill, Env, Stbl) ->
    Nstr = xar_kt_render_idx_expr(Cnt, Env, Stbl),
    case (Hn =:= "i64-vec-make") of
        true -> ("LongArray(" ++ Nstr ++ ") { " ++ xar_kt_render_expr(Fill, Env, Stbl) ++ " }");
        false -> case (Hn =:= "f64-vec-make") of
            true -> ("DoubleArray(" ++ Nstr ++ ") { " ++ xar_kt_render_expr(Fill, Env, Stbl) ++ " }");
            false -> case (Hn =:= "i32-vec-make") of
                true -> ("IntArray(" ++ Nstr ++ ") { " ++ xar_kt_render_idx_expr(Fill, Env, Stbl) ++ " }");
                false -> case (Hn =:= "f32-vec-make") of
                    true -> ("FloatArray(" ++ Nstr ++ ") { " ++ xar_kt_wrap_recv(xar_kt_render_expr(Fill, Env, Stbl)) ++ ".toFloat() }");
                    false -> case (Hn =:= "u8-vec-make") of
                        true -> ("ByteArray(" ++ Nstr ++ ") { " ++ xar_kt_wrap_recv(xar_kt_render_expr(Fill, Env, Stbl)) ++ ".toByte() }");
                        false -> ("List(" ++ Nstr ++ ") { " ++ xar_kt_render_expr(Fill, Env, Stbl) ++ " }")
                    end
                end
            end
        end
    end.

%% Render a quasiquoted list into a Kotlin `listOf(...)` or `Pair` chain while threading quasiquote depth.
% local
% -spec xar_kt_render_qq_list(any(), any(), any(), integer(), any()) -> string().
xar_kt_render_qq_list(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> case (Acc =:= nil orelse Acc =:= []) of
            true -> "emptyList()";
            false -> xar_fmt_delim_packed("listOf(", ")", lists:reverse(Acc), "    ", nil, 96)
        end;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_kt_render_qq_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Depth,
                al_cons(xar_kt_render_qq(al_car(Xs), Env, Stbl, Depth), Acc)
            );
            false -> xar_kt_fold_cons(Acc, xar_kt_render_qq(Xs, Env, Stbl, Depth))
        end
    end.

%% Render a quasiquoted template into Kotlin data expressions, evaluating `,x` / `,@x` only at depth 1.
% -spec xar_kt_render_qq(any(), any(), any(), integer()) -> string().
xar_kt_render_qq(Q, Env, Stbl, Depth) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> "null";
        false -> case (Q =:= true) of
            true -> "true";
            false -> case is_number(Q) of
                true -> xar_kt_int_lit(Q);
                false -> case is_float(Q) of
                    true -> xar_kt_f64_lit(Q);
                    false -> case is_list(Q) of
                        true -> xar_kt_escape_str(Q);
                        false -> case is_atom(Q) of
                            true -> xar_kt_escape_str(al_str(Q));
                            false -> case (is_tuple(Q) andalso element(1, Q) =:= al_vec) of
                                true -> xar_kt_render_qq_list(xar_vec_to_list(Q), Env, Stbl, Depth, nil);
                                false -> case (is_list(Q) andalso Q =/= []) of
                                    true -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= unquote) andalso al_pairp(al_cdr(Q))) of
                                        true -> case (Depth =:= 1) of
                                            true -> xar_kt_render_expr(al_car(al_cdr(Q)), Env, Stbl);
                                            false -> ("listOf(\"unquote\", " ++ xar_kt_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))) ++ ")")
                                        end;
                                        false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= 'unquote-splicing') andalso al_pairp(al_cdr(Q))) of
                                            true -> case (Depth =:= 1) of
                                                true -> ("alUnquoteSplice(" ++ xar_kt_render_expr(al_car(al_cdr(Q)), Env, Stbl) ++ ")");
                                                false -> ("listOf(\"unquote-splicing\", " ++ xar_kt_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth - 1))) ++ ")")
                                            end;
                                            false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= quasiquote) andalso al_pairp(al_cdr(Q))) of
                                                true -> ("listOf(\"quasiquote\", " ++ xar_kt_render_qq(al_car(al_cdr(Q)), Env, Stbl, al_wrap((Depth + 1))) ++ ")");
                                                false -> case (is_atom(al_car(Q)) andalso (al_car(Q) =:= '__xa_vec_lit')) of
                                                    true -> xar_kt_render_qq_list(al_cdr(Q), Env, Stbl, Depth, nil);
                                                    false -> xar_kt_render_qq_list(Q, Env, Stbl, Depth, nil)
                                                end
                                            end
                                        end
                                    end;
                                    false -> xar_kt_escape_str(format_sexp(Q))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Render Kotlin collection, string, and conversion builtin expressions, returning nil if unhandled.
% local
% -spec xar_kt_render_std_builtin(string(), any(), integer(), any(), any()) -> any().
xar_kt_render_std_builtin(Hn, Args, N, Env, Stbl) ->
    case al_truthy(xar_str_eq2(Hn, "and", "or")) of
        true -> case (not (is_list(Args) andalso Args =/= [])) of
            true -> case (Hn =:= "and") of
                true -> "true";
                false -> "false"
            end;
            false -> case ((N =:= 1) orelse (not al_pairp(al_cdr(Args)))) of
                true -> xar_kt_render_expr(al_car(Args), Env, Stbl);
                false -> xar_fmt_bin_chain(
                    xar_kt_render_cond_list(Args, Env, Stbl, nil),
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
            true -> xar_kt_render_cond(al_cons('not', Args), Env, Stbl);
            false -> case ((Hn =:= "null") andalso (N =:= 1)) of
                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ " == null");
                false -> case ((Hn =:= "string-append") orelse (Hn =:= "cat") orelse (Hn =:= "str-cat")) of
                    true -> case (not (is_list(Args) andalso Args =/= [])) of
                        true -> "\"\"";
                        false -> case (not al_pairp(al_cdr(Args))) of
                            true -> xar_kt_render_expr(al_car(Args), Env, Stbl);
                            false -> string_join(xar_kt_render_infix_args(Args, Env, Stbl, nil), " + ")
                        end
                    end;
                    false -> case (((Hn =:= "str") orelse (Hn =:= "int->str") orelse (Hn =:= "number-to-string")) andalso
                        (N =:= 1)) of
                        true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".toString()");
                        false -> case ((Hn =:= "string-to-number") andalso (N =:= 1)) of
                            true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".toLong()");
                            false -> case ((Hn =:= "int") andalso (N =:= 1)) of
                                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".toLong()");
                                false -> case ((Hn =:= "f64") andalso (N =:= 1)) of
                                    true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".toDouble()");
                                    false -> case ((Hn =:= "f64-floor") andalso (N =:= 1)) of
                                        true -> ("kotlin.math.floor(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                        false -> case ((Hn =:= "f64-ceil") andalso (N =:= 1)) of
                                            true -> ("kotlin.math.ceil(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                            false -> case ((Hn =:= "f64-trunc") andalso (N =:= 1)) of
                                                true -> ("kotlin.math.truncate(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                                false -> case ((Hn =:= "cons") andalso (N =:= 2)) of
                                                    true -> ("Pair(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ", " ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")");
                                                    false -> case ((Hn =:= "car") andalso (N =:= 1)) of
                                                        true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".first");
                                                        false -> case ((Hn =:= "cdr") andalso (N =:= 1)) of
                                                            true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".second");
                                                            false -> case (((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "__xa_vec_lit")) andalso (N =:= 0)) of
                                                                true -> "emptyList()";
                                                                false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "__xa_vec_lit")) of
                                                                    true -> xar_fmt_delim_packed("listOf(", ")", xar_kt_render_expr_list(Args, Env, Stbl, nil), "    ", nil, 96);
                                                                    false -> case ((Hn =:= "make-map") andalso (N =:= 0)) of
                                                                        true -> "emptyMap()";
                                                                        false -> case (Hn =:= "map") of
                                                                            true -> xar_kt_render_map_expr(Args, Env, Stbl);
                                                                            false -> case (((Hn =:= "vec-make") orelse
                                                                                    (Hn =:= "i64-vec-make") orelse
                                                                                    (Hn =:= "f64-vec-make") orelse
                                                                                    (Hn =:= "i32-vec-make") orelse
                                                                                    (Hn =:= "f32-vec-make") orelse
                                                                                    (Hn =:= "u8-vec-make")) andalso
                                                                                (N =:= 2)) of
                                                                                true -> xar_kt_render_vec_make(Hn, al_car(Args), al_car(al_cdr(Args)), Env, Stbl);
                                                                                false -> case (((Hn =:= "vec-ref") orelse
                                                                                        (Hn =:= "at") orelse
                                                                                        (Hn =:= "i64-vec-ref") orelse
                                                                                        (Hn =:= "f64-vec-ref") orelse
                                                                                        (Hn =:= "i32-vec-ref") orelse
                                                                                        (Hn =:= "f32-vec-ref") orelse
                                                                                        (Hn =:= "u8-vec-ref")) andalso
                                                                                    (N =:= 2)) of
                                                                                    true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ "[" ++ xar_kt_render_idx_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "]");
                                                                                    false -> case (((Hn =:= "map-get") orelse (Hn =:= "get")) andalso (N =:= 2)) of
                                                                                        true -> case xar_t15_kt_record_get(al_car(Args), al_car(al_cdr(Args)), Env, Stbl) of
                                                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                            _ ->
                                                                                                (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ "[" ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "]")
                                                                                        end;
                                                                                        false -> case (((Hn =:= "map-get-or") orelse (Hn =:= "get-or")) andalso (N =:= 3)) of
                                                                                            true -> case xar_t15_kt_record_get_or(
                                                                                                al_car(Args),
                                                                                                al_car(al_cdr(Args)),
                                                                                                al_car(al_cdr(al_cdr(Args))),
                                                                                                Env,
                                                                                                Stbl
                                                                                            ) of
                                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                _ ->
                                                                                                    (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".getOrDefault(" ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ", " ++ xar_kt_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl) ++ ")")
                                                                                            end;
                                                                                            false -> case (al_truthy(xar_str_eq2(Hn, "has", "map-has")) andalso (N =:= 2)) of
                                                                                                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".containsKey(" ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")");
                                                                                                false -> case (al_truthy(xar_str_eq2(Hn, "put", "map-put")) andalso (N =:= 3)) of
                                                                                                    true -> ("(" ++ xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ " + (" ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ " to " ++ xar_kt_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl) ++ "))");
                                                                                                    false -> case (al_truthy(xar_str_eq2(Hn, "del", "map-del")) andalso (N =:= 2)) of
                                                                                                        true -> ("(" ++ xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ " - " ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ ")");
                                                                                                        false -> case ((Hn =:= "map-fold") andalso (N =:= 3)) of
                                                                                                            true -> {values, FnNm, E1} = xar_kt_env_alloc(mf_fn, Env),
                                                                                                            {values, InitNm, E2} = xar_kt_env_alloc(mf_init, E1),
                                                                                                            {values, MapNm, E3} = xar_kt_env_alloc(mf_map, E2),
                                                                                                            {values, AccNm, E4} = xar_kt_env_alloc(mf_acc, E3),
                                                                                                            {values, KvNm, _E5} = xar_kt_env_alloc(mf_kv, E4),
                                                                                                            ("run { val " ++ FnNm ++ " = " ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ "; val " ++ InitNm ++ " = " ++ xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl) ++ "; val " ++ MapNm ++ " = " ++ xar_kt_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl) ++ "; " ++ MapNm ++ ".entries.fold(" ++ InitNm ++ ") { " ++ AccNm ++ ", " ++ KvNm ++ " -> " ++ FnNm ++ "(" ++ AccNm ++ ", " ++ KvNm ++ ".key, " ++ KvNm ++ ".value) } }");
                                                                                                            false -> case ((Hn =:= "string-length") andalso (N =:= 1)) of
                                                                                                                true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".length");
                                                                                                                false -> case ((Hn =:= "len") andalso (N =:= 1)) of
                                                                                                                    true -> A0 = al_car(Args),
                                                                                                                    (xar_kt_wrap_recv(xar_kt_render_expr(A0, Env, Stbl)) ++ case al_truthy(xar_kt_str_expr_p(A0, Env, Stbl)) of
    true -> ".length";
    false -> ".size"
end);
                                                                                                                    false -> case (((Hn =:= "vec-len") orelse
                                                                                                                            (Hn =:= "map-len") orelse
                                                                                                                            (Hn =:= "length") orelse
                                                                                                                            (Hn =:= "i64-vec-len") orelse
                                                                                                                            (Hn =:= "f64-vec-len") orelse
                                                                                                                            (Hn =:= "i32-vec-len") orelse
                                                                                                                            (Hn =:= "f32-vec-len") orelse
                                                                                                                            (Hn =:= "u8-vec-len")) andalso
                                                                                                                        (N =:= 1)) of
                                                                                                                        true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ ".size");
                                                                                                                        false -> case ((Hn =:= "print") andalso (N =:= 1)) of
                                                                                                                            true -> ("println(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                                                                                                            false -> case ((Hn =:= "print") andalso (N > 1)) of
                                                                                                                                true -> ("println(listOf(" ++ string_join(xar_kt_render_expr_list(Args, Env, Stbl, nil), ", ") ++ ").joinToString(\" \"))");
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
    end.

%% Dispatch symbol-headed call expressions to Kotlin special forms, builtins, struct/ADT ops, or user calls.
% local
% -spec xar_kt_render_builtin_expr(any(), any(), any()) -> string().
xar_kt_render_builtin_expr(Expr, Env, Stbl) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    case (Hn =:= "__xar_t15_call") of
        true -> xar_t15_kt_render_call(Args, Env, Stbl);
        false -> case (Hn =:= "__xar_t15_generic") of
            true -> xar_t15_kt_render_generic_call(Args, Env, Stbl);
            false -> case (Hn =:= "__xar_t18b_dyn_pack") of
                true -> xar_t18b_kt_dyn_pack(Args, Env, Stbl);
                false -> case (Hn =:= "__xar_t18b_dyn_call") of
                    true -> xar_t18b_kt_dyn_call(Args, Env, Stbl);
                    false -> case (Hn =:= "__xar_t21_vecop") of
                        true -> xar_t21_render_kotlin(Args, Env, Stbl);
                        false -> case ((not al_truthy(xar_go_special_head_p(Hn))) andalso
                            (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))) of
                            true -> xar_fmt_delim_packed(
                                (xar_kt_env_lookup(Hn, Env, Stbl) ++ "("),
                                ")",
                                xar_kt_render_expr_list(Args, Env, Stbl, nil),
                                "    ",
                                nil,
                                96
                            );
                            false -> case (Hn =:= "quote") of
                                true -> case (is_list(Args) andalso Args =/= []) of
                                    true -> xar_kt_render_quote(al_car(Args));
                                    false -> "null"
                                end;
                                false -> case (Hn =:= "quasiquote") of
                                    true -> case (is_list(Args) andalso Args =/= []) of
                                        true -> xar_kt_render_qq(al_car(Args), Env, Stbl, 1);
                                        false -> "null"
                                    end;
                                    false -> case ((Hn =:= "unquote") andalso (N =:= 1)) of
                                        true -> xar_kt_render_expr(al_car(Args), Env, Stbl);
                                        false -> case ((Hn =:= "unquote-splicing") andalso (N =:= 1)) of
                                            true -> ("alUnquoteSplice(" ++ xar_kt_render_expr(al_car(Args), Env, Stbl) ++ ")");
                                            false -> case (Hn =:= "catch-return") of
                                                true -> ("alCatchReturn {\n" ++ xar_kt_render_stmts(
    case (Args =:= nil orelse Args =:= []) of
        true -> [nil];
        false -> Args
    end,
    "expr",
    1,
    Env,
    Stbl,
    nil
) ++ "}");
                                                false -> case (Hn =:= "return-val") of
                                                    true -> ("alReturnVal(" ++ case (Args =:= nil orelse Args =:= []) of
    true -> "null";
    false -> xar_kt_render_expr(al_car(Args), Env, Stbl)
end ++ ")");
                                                    false -> case (Hn =:= "->>") of
                                                        true -> xar_kt_render_expr(xar_desugar_thread(Args, Env), Env, Stbl);
                                                        false -> case al_truthy(xar_kt_infix_op(Hn)) of
                                                            true -> xar_kt_render_infix(Hn, Args, Env, Stbl);
                                                            false -> case ((Hn =:= "if") andalso (N >= 2)) of
                                                                true -> C = xar_kt_strip_outer_parens(xar_kt_render_cond(al_car(Args), Env, Stbl)),
                                                                Th = xar_kt_render_expr(al_car(al_cdr(Args)), Env, Stbl),
                                                                El = case (N >= 3) of
                                                                    true -> xar_kt_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                                                                    false -> "null"
                                                                end,
                                                                case (al_truthy(xar_str_contains_p(C, "\n")) orelse
                                                                    al_truthy(xar_str_contains_p(Th, "\n")) orelse
                                                                    al_truthy(xar_str_contains_p(El, "\n"))) of
                                                                    true -> xar_kt_render_iife(Expr, Env, Stbl);
                                                                    false -> ("if (" ++ C ++ ") " ++ Th ++ " else " ++ El)
                                                                end;
                                                                false -> case ((Hn =:= "funcall") andalso (N >= 1)) of
                                                                    true -> (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Args), Env, Stbl)) ++ "(" ++ string_join(xar_kt_render_expr_list(al_cdr(Args), Env, Stbl, nil), ", ") ++ ")");
                                                                    false -> case (Hn =:= "values") of
                                                                        true -> xar_kt_render_values_expr(xar_kt_render_expr_list(Args, Env, Stbl, nil));
                                                                        false -> case (Hn =:= "lambda") of
                                                                            true -> case (is_list(Args) andalso Args =/= []) of
                                                                                true -> xar_kt_render_lambda_expr(al_car(Args), al_cdr(Args), Env, Stbl);
                                                                                false -> xar_kt_render_lambda_expr(nil, nil, Env, Stbl)
                                                                            end;
                                                                            false -> case (Hn =:= "error") of
                                                                                true -> Vals = xar_kt_render_expr_list(Args, Env, Stbl, nil),
                                                                                ("error(" ++ al_list_head_or(Vals, "\"error\"") ++ ")");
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
                                                                                    true -> xar_kt_render_iife(Expr, Env, Stbl);
                                                                                    false -> Std = xar_kt_render_std_builtin(Hn, Args, N, Env, Stbl),
                                                                                    case (not (Std =:= nil orelse Std =:= [])) of
                                                                                        true -> Std;
                                                                                        false -> case al_truthy(xar_t21a_call_p(Hn, Env, Stbl)) of
                                                                                            true -> xar_t21a_kt_call(Hn, Args, Env, Stbl);
                                                                                            false -> Sa = xar_kt_try_struct_or_adt_call(Hn, Args, N, Env, Stbl),
                                                                                            case (not (Sa =:= nil orelse Sa =:= [])) of
                                                                                                true -> Sa;
                                                                                                false ->
                                                                                                    xar_fmt_delim_packed(
                                                                                                        (xar_kt_env_lookup(Hn, Env, Stbl) ++ "("),
                                                                                                        ")",
                                                                                                        xar_kt_render_expr_list(Args, Env, Stbl, nil),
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

%% Render any Alien expression in value position to an idiomatic Kotlin expression string.
% -spec xar_kt_render_expr(any(), any(), any()) -> string().
xar_kt_render_expr(Expr, Env, Stbl) ->
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, "kotlin");
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "null";
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) of
                true -> "true";
                false -> case is_number(Expr) of
                    true -> xar_kt_int_lit(Expr);
                    false -> case is_float(Expr) of
                        true -> xar_kt_f64_lit(Expr);
                        false -> case is_list(Expr) of
                            true -> xar_kt_escape_str(Expr);
                            false -> case is_atom(Expr) of
                                true -> Raw = al_str(Expr),
                                case al_null(maps:get(Raw, xar_env_rmap(Env), nil)) of
                                    true ->
                                        Vinfo = xar_kt_prescan_lookup("__kt_adts", Raw, Env, Stbl),
                                        case ((not (Vinfo =:= nil orelse Vinfo =:= [])) andalso al_truthy(al_at(Vinfo, 3))) of
                                            true ->
                                                Owner = xar_kt_qual_type(al_at(Vinfo, 0), al_at(Vinfo, 1), Env, xar_env_kw(Env)),
                                                Vcls = al_at(Vinfo, 2),
                                                case al_truthy(al_at(Vinfo, 4)) of
                                                    true -> (Owner ++ "." ++ Vcls);
                                                    false -> (Owner ++ "." ++ Vcls ++ "()")
                                                end;
                                            false -> xar_kt_env_lookup(Raw, Env, Stbl)
                                        end;
                                    false -> xar_kt_env_lookup(Raw, Env, Stbl)
                                end;
                                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                                    true -> Vals = xar_kt_render_expr_list(xar_vec_to_list(Expr), Env, Stbl, nil),
                                    case (Vals =:= nil orelse Vals =:= []) of
                                        true -> "emptyList()";
                                        false -> xar_fmt_delim_packed("listOf(", ")", Vals, "    ", nil, 96)
                                    end;
                                    false -> case (is_list(Expr) andalso Expr =/= []) of
                                        true -> case is_atom(al_car(Expr)) of
                                            true -> xar_kt_render_builtin_expr(Expr, Env, Stbl);
                                            false ->
                                                xar_fmt_delim_packed(
                                                    (xar_kt_wrap_recv(xar_kt_render_expr(al_car(Expr), Env, Stbl)) ++ "("),
                                                    ")",
                                                    xar_kt_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                                    "    ",
                                                    nil,
                                                    96
                                                )
                                        end;
                                        false -> "null"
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

