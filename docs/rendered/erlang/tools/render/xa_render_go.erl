% [Alien pure view (erlang) | 86 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xar_go_tabs_loop/2, xar_go_indent/1, xar_go_hex_byte/1, xar_go_escape_str_loop/5, xar_go_escape_str/1, xar_go_fix_utf8_loop/5, xar_go_fix_utf8/1, xar_go_kw_map/0, xar_go_helper_names/0, xar_go_internal_names/0, xar_go_san_special/1, xar_go_san_loop/5, xar_go_fix_head/2, xar_go_sanitize_ident_base/2, xar_go_ucfirst/1, xar_go_field_name/2, xar_go_user_defs_loop/2, xar_go_build_mangle/2, xar_go_detect_sole_mod/1, xar_go_last_dot_seg/1, xar_go_pkg_clean_loop/4, xar_go_pkg_name/2, xar_go_sole_mod_p/2, xar_go_mod_flat_segs/3, xar_go_mod_flat_pfx/2, xar_go_mod_pascal_segs/3, xar_go_mod_pascal_pfx/2, xar_go_lookup_pascal/4, xar_go_env_lookup/3, xar_go_collect_mod_flat_defs/5, xar_go_collect_top_defs/5, xar_go_seed_def_names/5, xar_go_env_seed_top_defs/3, xar_go_render_type_tp/5, xar_go_render_ret_type_tp/5, xar_go_any_tuple/2, xar_go_expr_values_arity/1, xar_go_int_lit/1, xar_go_num_lit/1, xar_go_render_quote_list/2, xar_go_render_qq_list/5, xar_go_wrap_recv/1, xar_go_render_cond/3, xar_go_render_andor/4, xar_go_infix_op/1, xar_go_cmp_op_p/1, xar_go_render_infix_raw/4, xar_go_render_infix/4, xar_go_render_map_pairs/2, xar_go_render_map_expr/3, xar_go_struct_lit_fields/4, xar_go_render_adt_lit_ty/5, xar_go_render_call_args/5, xar_go_render_iife/3, xar_go_render_lambda_expr/4, xar_go_render_ret_expr/3, xar_go_render_user_call/4, xar_go_render_builtin_expr/3, xar_go_render_expr/3, xar_go_pat_list/4, xar_go_pat_vec/7, xar_go_pat_struct_fields/9, xar_go_pat_struct/6, xar_go_pat_quote_eq/2, xar_go_pat_cond/4, xar_go_pat_collect_vec_binds/6, xar_go_pat_collect_struct_binds/9, xar_go_pat_collect_binds/5, xar_go_pat_struct_fields_direct/6, xar_go_pat_collect_struct_binds_direct/6, xar_go_match_struct_pat_info/4, xar_go_emit_pat_binds/4, xar_go_guard_bind_stmts/3, xar_go_render_guard_with_binds/4, xar_go_emit_nil_fallback/3, xar_go_render_ret_match_or_guarded/14, xar_go_render_ret_match_clauses/9, xar_go_render_match_or_guarded/14, xar_go_render_match_clauses/10, xar_go_call_stmt_p/1, al_toplevel/0]).

%% Builtin dispatch `cond` shared by the Go, Erlang and C++20 shards: a row `(helper arity name...)` becomes
%% `((and <hn names> <n arity>) (call-fn pre suf call-args...))`, any other clause passes through unchanged.
% @macro
xar_cge_m_cond(Hn, N, Call, Clauses) ->
    RowP = fun(C) -> (is_list(al_car(C)) orelse (al_pairp(al_car(C)) andalso is_list(al_car(al_car(C))))) end,
    Eqs = fun(Self, Ns, Acc) -> case (Ns =:= nil orelse Ns =:= []) of
            true -> lists:reverse(Acc);
            false -> Self(Self, al_cdr(Ns), al_cons([equal, Hn, al_car(Ns)], Acc))
        end end,
    Expand = fun(C_1) -> case (not al_truthy(RowP(C_1))) of
            true -> C_1;
            false ->
                H = al_car(C_1),
                K = al_car(al_cdr(C_1)),
                Ts = Eqs(Eqs, al_cdr(al_cdr(C_1)), nil),
                Nt = case al_null(al_cdr(Ts)) of
                    true -> al_car(Ts);
                    false -> al_cons('or', Ts)
                end,
                Ar = case is_number(K) of
                    true -> ['fx=', N, K];
                    false -> ['fx>=', N, al_car(al_cdr(K))]
                end,
                Pre = case is_list(H) of
                    true -> (H ++ "(");
                    false -> al_car(H)
                end,
                Suf = case is_list(H) of
                    true -> ")";
                    false -> al_car(al_cdr(H))
                end,
                [['and', Nt, Ar], [al_car(Call) | [Pre | al_cons(Suf, al_cdr(Call))]]]
        end end,
    Walk = fun(Self_1, Cs, Acc_1) -> case (Cs =:= nil orelse Cs =:= []) of
            true -> lists:reverse(Acc_1);
            false -> Self_1(Self_1, al_cdr(Cs), al_cons(Expand(al_car(Cs)), Acc_1))
        end end,
    al_cons('cond', Walk(Walk, Clauses, nil)).

%% Define each wrapped form twice, once per Go and C++20 backend: `xar-L-` symbols become `xar-go-` / `xar-cpp-`
%% and `(xar-L-pick go-form cpp-form)` keeps only the backend's own form, so identical helpers live once.
% @macro
xar_cge_m_twin(Forms) ->
    Walk = fun(Self, X, Lang, Idx) -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
            true -> S = al_str(X),
            case ((al_len(S) > 6) andalso al_truthy(string_eq_at(string:lowercase(S), 0, "xar-l-"))) of
                true -> al_sym(("xar-" ++ Lang ++ "-" ++ al_sub(S, 6, al_len(S))));
                false -> X
            end;
            false -> case (is_list(X) andalso X =/= []) of
                true -> case (al_car(X) =:= 'xar-l-pick') of
                    true ->
                        Self(Self, case (Idx =:= 0) of
    true -> al_car(al_cdr(X));
    false -> al_car(al_cdr(al_cdr(X)))
end, Lang, Idx);
                    false -> al_cons(Self(Self, al_car(X), Lang, Idx), Self(Self, al_cdr(X), Lang, Idx))
                end;
                false -> X
            end
        end end,
    Each = fun(Self_1, Fs, Acc) -> case (Fs =:= nil orelse Fs =:= []) of
            true -> lists:reverse(Acc);
            false -> Self_1(Self_1, al_cdr(Fs), [Walk(Walk, al_car(Fs), "cpp", 1) | al_cons(Walk(Walk, al_car(Fs), "go", 0), Acc)])
        end end,
    al_cons(progn, Each(Each, Forms, nil)).

%% Selective prelude builder shared by the Go, Erlang and C++20 shards: each `(keys snippet...)` entry emits its
%% concatenated snippet only when the `used` set has one of `keys` (a string or a list of strings).
% @macro
xar_cge_m_prelude(Used, Entries) ->
    HasAny = fun(Self, Ks, Acc) -> case (Ks =:= nil orelse Ks =:= []) of
            true -> lists:reverse(Acc);
            false -> Self(Self, al_cdr(Ks), al_cons([has, Used, al_car(Ks)], Acc))
        end end,
    Entry = fun(E) -> Ks_1 = case is_list(al_car(E)) of
            true -> [al_car(E)];
            false -> al_car(E)
        end,
        Ts = HasAny(HasAny, Ks_1, nil),
        Test = case al_null(al_cdr(Ts)) of
            true -> al_car(Ts);
            false -> al_cons('or', Ts)
        end,
        Body = case al_null(al_cdr(al_cdr(E))) of
            true -> al_car(al_cdr(E));
            false -> al_cons(cat, al_cdr(E))
        end,
        ['if', Test, Body, ""] end,
    Walk = fun(Self_1, Es, Acc_1) -> case (Es =:= nil orelse Es =:= []) of
            true -> lists:reverse(Acc_1);
            false -> Self_1(Self_1, al_cdr(Es), al_cons(Entry(al_car(Es)), Acc_1))
        end end,
    al_cons(cat, Walk(Walk, Entries, nil)).

%% Flush the pending unescaped run `s[seg..i)` onto the reversed escape-loop accumulator (shared by Go, Erlang and C++20).
% local
xar_cge_flush(S, Seg, I, Acc) ->
    case (I > Seg) of
        true -> al_cons(al_sub(S, Seg, I), Acc);
        false -> Acc
    end.

%% Build tab indentation strings in 4-tab chunks for Go nesting depths beyond the fast-path cache.
xar_go_tabs_loop(N, Acc) ->
    case (N =< 0) of
        true -> bytes_concat(Acc);
        false -> case (N >= 4) of
            true -> xar_go_tabs_loop(al_wrap((N - 4)), al_cons("\t\t\t\t", Acc));
            false -> xar_go_tabs_loop(al_wrap((N - 1)), al_cons("\t", Acc))
        end
    end.

%% Return gofmt-style tab indentation for a Go nesting level, fast-pathing depths 0..6 and capping at 256 tabs.
xar_go_indent(Lvl) ->
    Clvl = case (Lvl > 256) of
        true -> 256;
        false -> Lvl
    end,
    case Clvl of
        0 -> "";
        1 -> "\t";
        2 -> "\t\t";
        3 -> "\t\t\t";
        4 -> "\t\t\t\t";
        5 -> "\t\t\t\t\t";
        6 -> "\t\t\t\t\t\t";
        _ -> xar_go_tabs_loop(Clvl, nil)
    end.

%% Format a byte as a two-digit Go `\xNN` escape for ASCII control bytes or invalid UTF-8 sequences.
xar_go_hex_byte(Cc) ->
    ("\\x" ++ xar_hex_nibble(((Cc bsr 4) band 15)) ++ xar_hex_nibble((Cc band 15))).

%% Go double-quoted string literal: valid UTF-8 passes verbatim, ASCII ctrl/quote/backslash
%% and any non-UTF-8 raw byte are escaped as \n/\r/\t/\"/\\/\xNN (100% lossless in Go).
xar_go_escape_str_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true -> bytes_concat(al_cons("\"", lists:reverse(al_cons("\"", xar_cge_flush(S, Seg, I, Acc)))));
        false ->
            Cc = al_at(S, I),
            case (Cc < 128) of
                true ->
                    case ((Cc =:= 34) orelse (Cc =:= 92) orelse (Cc < 32) orelse (Cc =:= 127)) of
                        true ->
                            xar_go_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_go_esc_ascii(Cc), xar_cge_flush(S, Seg, I, Acc))
                            );
                        false -> xar_go_escape_str_loop(S, al_wrap((I + 1)), N, Seg, Acc)
                    end;
                false ->
                    K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_go_escape_str_loop(S, al_wrap((I + K)), N, Seg, Acc);
                        false ->
                            xar_go_escape_str_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons(xar_go_hex_byte(Cc), xar_cge_flush(S, Seg, I, Acc))
                            )
                    end
            end
    end.

%% Wrap a byte string in a lossless Go double-quoted literal, preserving valid UTF-8 and escaping raw bytes.
xar_go_escape_str(S) ->
    xar_go_escape_str_loop(S, 0, al_len(S), 0, nil).

%% Ensure final Go source has zero raw NUL bytes and zero invalid UTF-8 bytes anywhere
%% (including comments/docblocks/annotations).
xar_go_fix_utf8_loop(S, I, N, Seg, Acc) ->
    case (I >= N) of
        true ->
            bytes_concat(
                lists:reverse(case (N > Seg) of
                    true -> al_cons(al_sub(S, Seg, N), Acc);
                    false -> Acc
                end)
            );
        false ->
            Cc = al_at(S, I),
            case (Cc =:= 0) of
                true -> xar_go_fix_utf8_loop(
                    S,
                    al_wrap((I + 1)),
                    N,
                    al_wrap((I + 1)),
                    al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                );
                false -> case (Cc < 128) of
                    true -> xar_go_fix_utf8_loop(S, al_wrap((I + 1)), N, Seg, Acc);
                    false -> K = xar_utf8_seq_len(S, I, N),
                    case (K > 0) of
                        true -> xar_go_fix_utf8_loop(S, al_wrap((I + K)), N, Seg, Acc);
                        false ->
                            xar_go_fix_utf8_loop(
                                S,
                                al_wrap((I + 1)),
                                N,
                                al_wrap((I + 1)),
                                al_cons("?", xar_cge_flush(S, Seg, I, Acc))
                            )
                    end
                end
            end
    end.

%% Replace NUL and invalid UTF-8 bytes in rendered Go output with `?` so `gofmt` accepts comments and annotations.
xar_go_fix_utf8(S) ->
    xar_go_fix_utf8_loop(S, 0, al_len(S), 0, nil).

%% Return the set of Go reserved keywords that mangled identifiers must avoid colliding with.
% -spec xar_go_kw_map() -> map().
xar_go_kw_map() ->
    xar_list_to_set(
        [
            "break",
            "case",
            "chan",
            "const",
            "continue",
            "default",
            "defer",
            "else",
            "fallthrough",
            "for",
            "func",
            "go",
            "goto",
            "if",
            "import",
            "interface",
            "map",
            "package",
            "range",
            "return",
            "select",
            "struct",
            "switch",
            "type",
            "var"
        ]
    ).

%% List all `al*` runtime helper functions that the selective Go prelude can emit on demand.
% -spec xar_go_helper_names() -> xar_strlist().
xar_go_helper_names() ->
    [
        "alSym",
        "alTruthy",
        "alAnd",
        "alOr",
        "alEq",
        "alEqual",
        "alDiv",
        "alMod",
        "alWrap",
        "alShl",
        "alShr",
        "alAt",
        "alVecRef",
        "alVecGetOr",
        "alVecFromList",
        "alVecSum",
        "alLen",
        "alSub",
        "alInt",
        "alStr",
        "alCat",
        "alCons",
        "alHead",
        "alListHeadOr",
        "alTail",
        "alIsPair",
        "alIsVec",
        "alList",
        "alGet",
        "alMapGetOr",
        "alMapFold",
        "alPut",
        "alHas",
        "alDel",
        "alNarrow",
        "alSliceHeadOpt",
        "alApply",
        "alAssert",
        "alBigInt",
        "alNaN",
        "alInf",
        "alNegZero",
        "alCatchReturn",
        "alReturnVal",
        "alF64Fma",
        "alF32Fma",
        "alF64Floor",
        "alF64Ceil",
        "alF64Trunc",
        "alF16Widen",
        "alF16Narrow",
        "alFuture",
        "alForce",
        "alRecv",
        "alRecvTimeout",
        "alQuasiquote",
        "alUnquote",
        "alUnquoteSplice",
        "alValues"
    ].

%% Return Go predeclared types, constants, builtins, and renderer helpers that user definitions must not shadow.
% -spec xar_go_internal_names() -> xar_strset().
xar_go_internal_names() ->
    xar_list_to_set(
        xar_append_fast(
            [
                "AlSym",
                "AlPid",
                "AlPair",
                "alMath",
                "any",
                "bool",
                "byte",
                "comparable",
                "complex64",
                "complex128",
                "error",
                "float32",
                "float64",
                "int",
                "int8",
                "int16",
                "int32",
                "int64",
                "rune",
                "string",
                "uint",
                "uint8",
                "uint16",
                "uint32",
                "uint64",
                "uintptr",
                "true",
                "false",
                "iota",
                "nil",
                "append",
                "cap",
                "clear",
                "close",
                "complex",
                "copy",
                "delete",
                "imag",
                "len",
                "make",
                "max",
                "min",
                "new",
                "panic",
                "print",
                "println",
                "real",
                "recover"
            ],
            xar_go_helper_names()
        )
    ).

%% Map Lisp punctuation (`?`, `!`, `+`, `/`, etc.) to readable camelCase tokens for Go identifiers.
xar_go_san_special(Cc) ->
    case Cc of
        63 -> "P";
        33 -> "Bang";
        35 -> "Hash";
        43 -> "Plus";
        42 -> "Star";
        47 -> "Div";
        60 -> "Lt";
        62 -> "Gt";
        61 -> "Eq";
        46 -> "Dot";
        58 -> "_";
        _ -> "_"
    end.

%% Convert raw Alien symbol bytes into lowerCamelCase Go identifier chunks, translating `->` to `to`/`To`.
xar_go_san_loop(S, I, N, CapNext, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc =:= 45) andalso (al_wrap((I + 1)) < N) andalso (al_at(S, al_wrap((I + 1))) =:= 62)) of
                true -> Tok = case (Acc =:= nil orelse Acc =:= []) of
                    true -> "to";
                    false -> "To"
                end,
                xar_go_san_loop(S, al_wrap((I + 2)), N, true, al_cons(Tok, Acc));
                false -> case (Cc =:= 45) of
                    true -> xar_go_san_loop(
                        S,
                        al_wrap((I + 1)),
                        N,
                        (not (Acc =:= nil orelse Acc =:= [])),
                        case (Acc =:= nil orelse Acc =:= []) of
                            true -> al_cons("_", Acc);
                            false -> Acc
                        end
                    );
                    false -> case al_truthy(xar_is_alnum_or_under(Cc)) of
                        true -> Ch = case (al_truthy(CapNext) andalso (Cc >= 97) andalso (Cc =< 122)) of
                            true -> xar_cap_cc(Cc);
                            false -> bytes_byte(Cc)
                        end,
                        xar_go_san_loop(S, al_wrap((I + 1)), N, nil, al_cons(Ch, Acc));
                        false -> xar_go_san_loop(S, al_wrap((I + 1)), N, nil, al_cons(xar_go_san_special(Cc), Acc))
                    end
                end
            end
    end.

%% Ensure a Go identifier is non-empty, not underscore-only, does not start with a digit, and appends `_` on keyword collisions.
xar_go_fix_head(S, Kw) ->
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
        true -> (S2 ++ "_");
        false -> S2
    end.

%% Compute the base lowerCamelCase Go identifier for a raw symbol, preserving qualified `mod/member` paths when valid.
xar_go_sanitize_ident_base(Raw, Kw) ->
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
                    (xar_go_fmt_mod_path(Pfx, Kw) ++ "." ++ xar_go_sanitize_ident(Mem, Kw));
                false -> xar_go_fix_head(xar_go_san_loop(Raw, 0, N, nil, nil), Kw)
            end
    end.

%% Uppercase an ASCII leading lowercase letter so Go struct fields are exported.
xar_go_ucfirst(S) ->
    case (al_len(S) =:= 0) of
        true -> "_";
        false ->
            C0 = al_at(S, 0),
            case ((C0 >= 97) andalso (C0 =< 122)) of
                true -> (bytes_byte(al_wrap((C0 - 32))) ++ al_sub(S, 1, al_len(S)));
                false -> S
            end
    end.

%% Format an Alien struct or ADT variant field name as an exported PascalCase Go field identifier.
xar_go_field_name(Raw, Kw) ->
    Base = xar_go_sanitize_ident(Raw, Kw),
    case (Base =:= "_") of
        true -> "_";
        false -> xar_go_fix_head(xar_go_ucfirst(Base), Kw)
    end.

%% Collect user-defined function and macro names across top-level and module forms to guard Go predeclared/helper names.
xar_go_user_defs_loop(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            F = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_go_user_defs_loop(Rest, Acc);
                false -> case (((al_car(F) =:= def) orelse
                        (al_car(F) =:= defun) orelse
                        (al_car(F) =:= 'def-') orelse
                        (al_car(F) =:= 'defun-local')) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) of
                    true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                    xar_go_user_defs_loop(Rest, al_put(Acc, Fraw, true));
                    false -> case ((al_car(F) =:= defmacro) andalso al_pairp(al_cdr(F)) andalso is_atom(al_car(al_cdr(F)))) of
                        true -> xar_go_user_defs_loop(Rest, al_put(Acc, al_str(al_car(al_cdr(F))), true));
                        false -> case ((al_car(F) =:= module) andalso al_pairp(al_cdr(F))) of
                            true -> xar_go_user_defs_loop(xar_append_fast(al_cdr(al_cdr(F)), Rest), Acc);
                            false -> xar_go_user_defs_loop(Rest, Acc)
                        end
                    end
                end
            end
    end.

%% Build the per-program Go keyword, `scache`, and injective mangling map preventing symbol, builtin, and helper collisions.
xar_go_build_mangle(Forms, Stbl) ->
    Kw00 = al_put(xar_go_kw_map(), "qm-on", true),
    Kw0 = xar_top_slash_marks(Stbl, xar_merge_map(Kw00, xar_qual_mods_loop(Forms, #{}))),
    Names = xar_collect_syms(Forms, nil, #{}, nil),
    Udefs = xar_go_user_defs_loop(Forms, #{}),
    Inames = xar_go_internal_names(),
    Res0 = al_put(xar_list_to_set(xar_go_helper_names()), "_", true),
    Taken0 = xar_mark_internal(maps:keys(Inames), Res0),
    Kw1 = xar_mangle_marks_pfx(maps:keys(Inames), "int: ", Kw0),
    {values, Bases, Bmap} = xar_go_mangle_bases_and_map(Names, Kw0, #{}, #{}),
    {values, Taken, Ov, Scache} = xar_go_mangle_assign2(Names, Kw0, Bases, Bmap, Taken0, #{}, #{}, Udefs),
    al_put(xar_mangle_marks(maps:keys(Taken), xar_merge_map(Kw1, Ov)), scache, Scache).

%% Detect when a file consists of a single top-level `(module ...)` form so its name can drive the Go `package` clause.
xar_go_detect_sole_mod(Forms) ->
    case ((is_list(Forms) andalso Forms =/= []) andalso
        al_null(al_cdr(Forms)) andalso
        al_pairp(al_car(Forms)) andalso
        is_atom(al_car(al_car(Forms))) andalso
        (al_str(al_car(al_car(Forms))) =:= "module") andalso
        al_pairp(al_cdr(al_car(Forms))) andalso
        is_atom(al_car(al_cdr(al_car(Forms))))) of
        true -> string:lowercase(al_str(al_car(al_cdr(al_car(Forms)))));
        false -> nil
    end.

%% Return the final segment of a dot-split module name list.
xar_go_last_dot_seg(Segs) ->
    case al_null(al_cdr(Segs)) of
        true -> al_car(Segs);
        false -> xar_go_last_dot_seg(al_cdr(Segs))
    end.

%% Filter a module segment down to lowercase ASCII letters, digits, and underscores for a valid Go package name.
xar_go_pkg_clean_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Cc = al_at(S, I),
            case ((Cc >= 97) andalso (Cc =< 122)) of
                true -> xar_go_pkg_clean_loop(S, al_wrap((I + 1)), N, al_cons(bytes_byte(Cc), Acc));
                false -> case ((Cc >= 65) andalso (Cc =< 90)) of
                    true -> xar_go_pkg_clean_loop(S, al_wrap((I + 1)), N, al_cons(bytes_byte(al_wrap((Cc + 32))), Acc));
                    false -> case ((Cc >= 48) andalso (Cc =< 57)) of
                        true -> xar_go_pkg_clean_loop(S, al_wrap((I + 1)), N, al_cons(bytes_byte(Cc), Acc));
                        false -> case ((Cc =:= 95) orelse (Cc =:= 45)) of
                            true -> xar_go_pkg_clean_loop(S, al_wrap((I + 1)), N, al_cons("_", Acc));
                            false -> xar_go_pkg_clean_loop(S, al_wrap((I + 1)), N, Acc)
                        end
                    end
                end
            end
    end.

%% Derive a valid Go `package` identifier from a sole top-level module, defaulting to `alien` when absent or invalid.
xar_go_pkg_name(SoleMod, Kw) ->
    case (SoleMod =:= nil orelse SoleMod =:= []) of
        true -> "alien";
        false ->
            Segs = xar_split_dot_loop(SoleMod, 0, al_len(SoleMod), 0, nil),
            Last = xar_go_last_dot_seg(Segs),
            Clean = xar_go_pkg_clean_loop(Last, 0, al_len(Last), nil),
            case ((al_len(Clean) =:= 0) orelse
                (Clean =:= "_") orelse
                ((al_at(Clean, 0) >= 48) andalso (al_at(Clean, 0) =< 57)) orelse
                maps:is_key(Clean, Kw)) of
                true -> "alien";
                false -> Clean
            end
    end.

%% Check whether a module name is the file's sole top-level module so its declarations omit redundant prefixes.
xar_go_sole_mod_p(Mlow, Stbl) ->
    ((not (Mlow =:= nil orelse Mlow =:= [])) andalso
        (not (Stbl =:= nil orelse Stbl =:= [])) andalso
        (Mlow =:= maps:get("__go_sole_mod", Stbl, nil))).

%% Join sanitized dot-separated module segments with `_` for flattened multi-module Go function prefixes.
xar_go_mod_flat_segs(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> string_join(lists:reverse(Acc), "_");
        false -> xar_go_mod_flat_segs(al_cdr(Segs), Kw, al_cons(xar_go_sanitize_ident(al_car(Segs), Kw), Acc))
    end.

%% Compute the flattened lowercase module prefix placed before `__` for Go functions outside a sole module.
xar_go_mod_flat_pfx(Mlow, Kw) ->
    xar_go_mod_flat_segs(xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil), Kw, nil).

%% Concatenate PascalCase segments of a module path for flattened Go type prefixes.
xar_go_mod_pascal_segs(Segs, Kw, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xar_go_mod_pascal_segs(al_cdr(Segs), Kw, al_cons(xar_go_pascal_ident(al_car(Segs), Kw), Acc))
    end.

%% Compute the flattened PascalCase module prefix placed before `__` for Go structs and ADTs outside a sole module.
xar_go_mod_pascal_pfx(Mlow, Kw) ->
    xar_go_mod_pascal_segs(xar_split_dot_loop(Mlow, 0, al_len(Mlow), 0, nil), Kw, nil).

%% Resolve a type or ADT variant name to its Go PascalCase identifier, applying module prefixes and scanned source casing.
xar_go_lookup_pascal(Raw, Env, Stbl, Kw) ->
    {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, true, Env, Stbl),
    case (not (Tmod =:= nil orelse Tmod =:= [])) of
        true ->
            Qlow = (Tmod ++ "/" ++ string:lowercase(Mem)),
            Hit = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> nil;
                false -> maps:get(("__pascal_" ++ Qlow), Stbl, nil)
            end,
            Mbase = case (Hit =:= nil orelse Hit =:= []) of
                true -> xar_pascal_loop(Mem, 0, al_len(Mem), true, nil);
                false -> Hit
            end,
            case al_truthy(xar_go_sole_mod_p(Tmod, Stbl)) of
                true -> xar_go_fix_head(Mbase, Kw);
                false -> xar_go_fix_head((xar_go_mod_pascal_pfx(Tmod, Kw) ++ "__" ++ Mbase), Kw)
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
                    Low = string:lowercase(Raw),
                    Hit_1 = case (Stbl =:= nil orelse Stbl =:= []) of
                        true -> nil;
                        false -> maps:get(("__pascal_" ++ Low), Stbl, nil)
                    end,
                    Mbase_1 = case (Hit_1 =:= nil orelse Hit_1 =:= []) of
                        true -> xar_pascal_loop(Mem_1, 0, al_len(Mem_1), true, nil);
                        false -> Hit_1
                    end,
                    (xar_go_fmt_mod_path(Pfx, Kw) ++ "." ++ xar_go_fix_head(Mbase_1, Kw));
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
                    xar_go_fix_head(Base, Kw)
            end
    end.

%% Resolve a symbol reference in Go by checking local bindings, module-qualified targets, and injective mangling in order.
xar_go_env_lookup(Raw, Env, Stbl) ->
    Hit = maps:get(Raw, xar_env_rmap(Env), nil),
    case al_truthy(Hit) of
        true -> Hit;
        false ->
            Kw = xar_env_kw(Env),
            {values, Tmod, Mem} = xar_resolve_mod_sym(Raw, nil, Env, Stbl),
            case (not (Tmod =:= nil orelse Tmod =:= [])) of
                true ->
                    case al_truthy(xar_go_sole_mod_p(Tmod, Stbl)) of
                        true -> xar_go_sanitize_ident(Mem, Kw);
                        false -> xar_go_fix_head((xar_go_mod_flat_pfx(Tmod, Kw) ++ "__" ++ xar_go_sanitize_ident(Mem, Kw)), Kw)
                    end;
                false -> xar_go_sanitize_ident(Raw, Kw)
            end
    end.

%% Record flattened Go function names inside a `(module ...)` body as used identifiers so locals never shadow them.
xar_go_collect_mod_flat_defs(Forms, Kw, Mlow, Stbl, Used) ->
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
                    BaseFn = xar_go_sanitize_ident(Fraw, Kw),
                    FlatFn = case al_truthy(xar_go_sole_mod_p(Mlow, Stbl)) of
                        true -> BaseFn;
                        false -> xar_go_fix_head((xar_go_mod_flat_pfx(Mlow, Kw) ++ "__" ++ BaseFn), Kw)
                    end,
                    xar_go_collect_mod_flat_defs(Rem, Kw, Mlow, Stbl, al_put(Used, FlatFn, true));
                false -> xar_go_collect_mod_flat_defs(Rem, Kw, Mlow, Stbl, Used)
            end
    end.

%% Pre-register top-level and nested module function names in the Go used-identifier set before rendering bodies.
xar_go_collect_top_defs(Forms, Kw, Curmod, Stbl, Used) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Used;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)))) of
                true -> xar_go_collect_top_defs(Rem, Kw, Curmod, Stbl, Used);
                false ->
                    Hn = al_str(al_car(F)),
                    Flen = xar_proper_list_len(F),
                    case ((Flen >= 3) andalso
                        ((((Hn =:= "defun") orelse (Hn =:= "defun-local") orelse (Hn =:= "def") orelse (Hn =:= "def-")) andalso
                                al_truthy(xar_fn_hdr_p(al_car(al_cdr(F))))) orelse
                            ((Hn =:= "defmacro") andalso is_atom(al_car(al_cdr(F)))))) of
                        true -> {values, _Fsym, Fraw, _Tps} = xar_split_fn_hdr(al_car(al_cdr(F))),
                        BaseFn = xar_go_sanitize_ident(Fraw, Kw),
                        U1 = al_put(Used, BaseFn, true),
                        U2 = case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
                            (not al_truthy(xar_go_sole_mod_p(Curmod, Stbl)))) of
                            true -> al_put(U1, xar_go_fix_head((xar_go_mod_flat_pfx(Curmod, Kw) ++ "__" ++ BaseFn), Kw), true);
                            false -> U1
                        end,
                        xar_go_collect_top_defs(Rem, Kw, Curmod, Stbl, U2);
                        false -> case ((Hn =:= "module") andalso (Flen >= 2) andalso is_atom(al_car(al_cdr(F)))) of
                            true -> Mlow = string:lowercase(al_str(al_car(al_cdr(F)))),
                            U1_1 = xar_go_collect_mod_flat_defs(al_cdr(al_cdr(F)), Kw, Mlow, Stbl, Used),
                            xar_go_collect_top_defs(Rem, Kw, Curmod, Stbl, U1_1);
                            false -> xar_go_collect_top_defs(Rem, Kw, Curmod, Stbl, Used)
                        end
                    end
            end
    end.

%% Populate the Go lexical rename map with top-level function and macro bindings for calls within the current scope.
xar_go_seed_def_names(Forms, Rmap, Kw, Curmod, Stbl) ->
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
                    Base = xar_go_sanitize_ident(Raw, Kw),
                    Nm = case ((not (Curmod =:= nil orelse Curmod =:= [])) andalso
                        (not al_truthy(xar_go_sole_mod_p(Curmod, Stbl)))) of
                        true -> xar_go_fix_head((xar_go_mod_flat_pfx(Curmod, Kw) ++ "__" ++ Base), Kw);
                        false -> Base
                    end,
                    xar_go_seed_def_names(al_cdr(Forms), al_put(Rmap, Raw, Nm), Kw, Curmod, Stbl);
                false -> xar_go_seed_def_names(al_cdr(Forms), Rmap, Kw, Curmod, Stbl)
            end
    end.

%% Seed a Go scope environment with top-level definition names and used-identifier reservations before rendering.
xar_go_env_seed_top_defs(Forms0, Env, Stbl) ->
    Forms = xar_expand_impl_forms_in(Forms0, Env, Stbl, nil),
    Kw = xar_env_kw(Env),
    Cm = xar_env_curmod(Env),
    U1 = xar_go_collect_top_defs(Forms, Kw, Cm, Stbl, xar_env_used(Env)),
    Rm = xar_go_seed_def_names(Forms, xar_env_rmap(Env), Kw, Cm, Stbl),
    al_vec([Rm, U1, Kw, Cm, xar_env_aliases(Env), xar_env_unqual(Env)]).

%% Translate an Alien gradual type (primitives, slices, maps, pairs, closed unions, typed actor
%% handles, funcs, generic ADTs) into Go type syntax.
xar_go_render_type_tp(Ty0, Kw, Env, Stbl, Tpset) ->
    Ty = xar_canon_or_nil_ty(Ty0),
    EffTp = xar_eff_tpset(Tpset, Stbl),
    case al_truthy(xar_t12_sym_lit_p(Ty)) of
        true -> xar_t12_sym_union_alsym([xar_t12_sym_lit_name(Ty)]);
        false -> case al_truthy(xar_t12_refine_p(Ty, Stbl, xar_env_to_mod_ctx(Env))) of
            true -> xar_t12_refine_decorate(
                xar_go_render_type_tp(xar_t12_refine_base(Ty), Kw, Env, Stbl, Tpset),
                xar_t12_refine_note(Ty),
                "go"
            );
            false -> case al_truthy(xar_t15_record_p(Ty)) of
                true -> xar_t15_render_record(Ty, "go", Kw, Env, Stbl, EffTp);
                false -> case al_truthy(xar_t18b_dyn_type_p(Ty)) of
                    true -> xar_t18b_render_dyn_type(Ty, "go", Kw, Env, Stbl, EffTp);
                    false -> case al_truthy(xar_t15_projection_trait(Ty, Stbl)) of
                        true -> xar_t15_go_proj_type(Ty, Kw, Env, Stbl, EffTp);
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
                                    false -> xar_go_pascal_ident(Nm, Kw)
                                end;
                                false -> case al_truthy(xar_str_eq2(Nm, "i64", "fixnum")) of
                                    true -> "int64";
                                    false -> case (Nm =:= "int") of
                                        true -> xar_t11_int_name(Stbl, "go");
                                        false -> case al_truthy(xar_str_eq2(Nm, "num", "number")) of
                                            true -> "any";
                                            false -> case al_truthy(xar_str_eq2(Nm, "f64", "float")) of
                                                true -> "float64";
                                                false -> case al_truthy(xar_str_eq2(Nm, "bool", "boolean")) of
                                                    true -> "bool";
                                                    false -> case ((Nm =:= "str") orelse (Nm =:= "string") orelse (Nm =:= "slice")) of
                                                        true -> "string";
                                                        false -> case al_truthy(xar_str_eq2(Nm, "sym", "symbol")) of
                                                            true -> "AlSym";
                                                            false -> case (Nm =:= "f64-vec") of
                                                                true -> "[]float64";
                                                                false -> case (Nm =:= "i64-vec") of
                                                                    true -> "[]int64";
                                                                    false -> case (Nm =:= "f32-vec") of
                                                                        true -> "[]float32";
                                                                        false -> case (Nm =:= "i32-vec") of
                                                                            true -> "[]int32";
                                                                            false -> case (Nm =:= "u8-vec") of
                                                                                true -> "[]uint8";
                                                                                false -> case (Nm =:= "pid") of
                                                                                    true -> "AlPid[any]";
                                                                                    false -> case ((Nm =:= "any") orelse (Nm =:= "val") orelse (Nm =:= "t")) of
                                                                                        true -> "any";
                                                                                        false -> case ((Nm =:= "list") orelse (Nm =:= "vec") orelse (Nm =:= "vector") orelse (Nm =:= "pvec")) of
                                                                                            true -> "[]any";
                                                                                            false -> case (Nm =:= "map") of
                                                                                                true -> "map[any]any";
                                                                                                false -> case (Nm =:= "pair") of
                                                                                                    true -> "AlPair";
                                                                                                    false -> case (Nm =:= "tuple") of
                                                                                                        true -> "[]any";
                                                                                                        false -> case (Nm =:= "future") of
                                                                                                            true -> "any";
                                                                                                            false -> xar_go_lookup_pascal(RawSym, Env, Stbl, Kw)
                                                                                                        end
                                                                                                    end
                                                                                                end
                                                                                            end
                                                                                        end
                                                                                    end
                                                                                end
                                                                            end
                                                                        end
                                                                    end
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
                                case (Hn =:= "?") of
                                    true -> Inner = case (is_list(Args) andalso Args =/= []) of
                                        true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                        false -> "any"
                                    end,
                                    case ((Inner =:= "any") orelse
                                        ((al_len(Inner) >= 4) andalso (al_sub(Inner, 0, 4) =:= "any ")) orelse
                                        ((al_len(Inner) > 0) andalso (al_at(Inner, 0) =:= 42))) of
                                        true -> Inner;
                                        false -> ("*" ++ Inner)
                                    end;
                                    false -> case (Hn =:= "tuple") of
                                        true -> "[]any";
                                        false -> case (Hn =:= "future") of
                                            true -> "any";
                                            false -> case ((Hn =:= "list") orelse (Hn =:= "vec") orelse (Hn =:= "pvec")) of
                                                true -> Elem = case (is_list(Args) andalso Args =/= []) of
                                                    true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                    false -> "any"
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
                                                    true -> ("[]" ++ Elem ++ xar_t12_len_cmt_s(Slen));
                                                    false -> case (Vlen < 0) of
                                                        true -> ("[]" ++ Elem);
                                                        false -> case al_truthy(xar_str_contains_p(Elem, "/* len=")) of
                                                            true -> ("[]" ++ xar_len_cmt(Vlen) ++ " " ++ Elem);
                                                            false -> ("[]" ++ Elem ++ xar_len_cmt(Vlen))
                                                        end
                                                    end
                                                end;
                                                false -> case al_truthy(xar_prim_vec_head_p(Hn)) of
                                                    true -> Vlen_1 = xar_prim_vec_len(Args),
                                                    Slen_1 = xar_t12_len_ident(xar_t12_prim_vec_len_sym(Args, Stbl, EffTp), Kw),
                                                    case (al_len(Slen_1) > 0) of
                                                        true -> ("[]" ++ xar_go_prim_vec_elem(Hn) ++ xar_t12_len_cmt_s(Slen_1));
                                                        false -> case (Vlen_1 < 0) of
                                                            true -> xar_go_render_type_tp(al_car(Ty), Kw, Env, Stbl, Tpset);
                                                            false -> ("[]" ++ xar_go_prim_vec_elem(Hn) ++ xar_len_cmt(Vlen_1))
                                                        end
                                                    end;
                                                    false -> case (Hn =:= "map") of
                                                        true -> Kt = case (is_list(Args) andalso Args =/= []) of
                                                            true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                            false -> "any"
                                                        end,
                                                        Vt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                            true -> xar_go_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                                            false -> "any"
                                                        end,
                                                        ("map[" ++ Kt ++ "]" ++ Vt);
                                                        false -> case (Hn =:= "pair") of
                                                            true -> At = case (is_list(Args) andalso Args =/= []) of
                                                                true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                                false -> "any"
                                                            end,
                                                            Bt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                true -> xar_go_render_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                                                false -> "any"
                                                            end,
                                                            ("struct{ Head " ++ At ++ "; Tail " ++ Bt ++ " }");
                                                            false -> case (Hn =:= "values") of
                                                                true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                                    true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                                    false -> "[]any"
                                                                end;
                                                                false -> case al_truthy(xar_str_eq2(Hn, "fn", "function")) of
                                                                    true -> Ps = case ((is_list(Args) andalso Args =/= []) andalso al_truthy(xar_proper_list_p(al_car(Args)))) of
                                                                        true -> xar_go_render_type_list(al_car(Args), Kw, Env, Stbl, Tpset, nil);
                                                                        false -> nil
                                                                    end,
                                                                    Rt = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                                                                        true -> xar_go_render_ret_type_tp(al_car(al_cdr(Args)), Kw, Env, Stbl, Tpset);
                                                                        false -> "any"
                                                                    end,
                                                                    case (al_len(Rt) =:= 0) of
                                                                        true -> ("func(" ++ string_join(Ps, ", ") ++ ")");
                                                                        false -> ("func(" ++ string_join(Ps, ", ") ++ ") " ++ Rt)
                                                                    end;
                                                                    false -> case (Hn =:= "struct") of
                                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                                                                            true -> xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset);
                                                                            false -> "any"
                                                                        end;
                                                                        false -> case (Hn =:= "or") of
                                                                            true -> Sn = xar_t12_sym_union_names(xar_flatten_or_args(Args)),
                                                                            case (not (Sn =:= nil orelse Sn =:= [])) of
                                                                                true -> xar_t12_sym_union_alsym(Sn);
                                                                                false ->
                                                                                    Ts = xar_dedup_strs(
                                                                                        xar_strip_blk_cmts_list(
                                                                                            xar_go_render_type_list(xar_flatten_or_args(Args), Kw, Env, Stbl, Tpset, nil),
                                                                                            nil
                                                                                        )
                                                                                    ),
                                                                                    case (Ts =:= nil orelse Ts =:= []) of
                                                                                        true -> "any";
                                                                                        false -> case al_null(al_cdr(Ts)) of
                                                                                            true -> al_car(Ts);
                                                                                            false -> ("any /* " ++ string_join(Ts, " | ") ++ " */")
                                                                                        end
                                                                                    end
                                                                            end;
                                                                            false -> case (Hn =:= "pid") of
                                                                                true -> case (is_list(Args) andalso Args =/= []) of
                                                                                    true -> ("AlPid[" ++ xar_go_render_type_tp(al_car(Args), Kw, Env, Stbl, Tpset) ++ "]");
                                                                                    false -> "AlPid[any]"
                                                                                end;
                                                                                false -> Cname = xar_go_lookup_pascal(al_str(al_car(Ty)), Env, Stbl, Kw),
                                                                                Ts_1 = xar_go_render_type_list(Args, Kw, Env, Stbl, EffTp, nil),
                                                                                case (Ts_1 =:= nil orelse Ts_1 =:= []) of
                                                                                    true -> Cname;
                                                                                    false -> (Cname ++ "[" ++ string_join(Ts_1, ", ") ++ "]")
                                                                                end
                                                                            end
                                                                        end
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
                                false -> "any"
                            end
                        end
                    end
                end
            end
        end
    end.

%% Format a Go function return type, mapping `(values ...)` annotations to native Go multi-return tuple syntax.
xar_go_render_ret_type_tp(Ty, Kw, Env, Stbl, Tpset) ->
    case ((is_list(Ty) andalso Ty =/= []) andalso
        is_atom(al_car(Ty)) andalso
        (string:lowercase(al_str(al_car(Ty))) =:= "values")) of
        true ->
            Ts = xar_go_render_type_list(al_cdr(Ty), Kw, Env, Stbl, Tpset, nil),
            N = xar_proper_list_len(Ts),
            case (N =:= 0) of
                true -> "any";
                false -> case (N =:= 1) of
                    true -> al_car(Ts);
                    false -> ("(" ++ string_join(Ts, ", ") ++ ")")
                end
            end;
        false -> xar_go_render_type_tp(Ty, Kw, Env, Stbl, Tpset)
    end.

%% Build a parenthesized Go multi-return tuple type of `any` slots for unannotated multi-value functions.
xar_go_any_tuple(N, Acc) ->
    case (N =< 0) of
        true -> ("(" ++ string_join(Acc, ", ") ++ ")");
        false -> xar_go_any_tuple(al_wrap((N - 1)), al_cons("any", Acc))
    end.

%% Detect tail (values e1 e2 ...) arity for unannotated functions so Go emits multi-return.
xar_go_expr_values_arity(E) ->
    case (not ((is_list(E) andalso E =/= []) andalso is_atom(al_car(E)))) of
        true -> 0;
        false ->
            Hn = al_str(al_car(E)),
            Args = al_cdr(E),
            case (Hn =:= "values") of
                true -> K = xar_proper_list_len(Args),
                case (K >= 2) of
                    true -> K;
                    false -> 0
                end;
                false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                        true -> xar_go_body_values_arity(al_cdr(Args));
                        false -> 0
                    end;
                    false -> case ((Hn =:= "mv-let") orelse (Hn =:= "bind")) of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                            al_pairp(al_cdr(Args)) andalso
                            al_pairp(al_cdr(al_cdr(Args)))) of
                            true -> xar_go_body_values_arity(al_cdr(al_cdr(Args)));
                            false -> 0
                        end;
                        false -> case ((Hn =:= "progn") orelse (Hn =:= "with-arena")) of
                            true -> xar_go_body_values_arity(Args);
                            false -> case ((Hn =:= "if") andalso (xar_proper_list_len(Args) >= 2)) of
                                true -> A1 = xar_go_expr_values_arity(al_car(al_cdr(Args))),
                                case (A1 >= 2) of
                                    true -> A1;
                                    false -> case al_pairp(al_cdr(al_cdr(Args))) of
                                        true -> xar_go_expr_values_arity(al_car(al_cdr(al_cdr(Args))));
                                        false -> 0
                                    end
                                end;
                                false -> 0
                            end
                        end
                    end
                end
            end
    end.

%% Render an integer literal for Go, wrapping values outside signed 64-bit range in `alBigInt("...")`.
xar_go_int_lit(Q) ->
    case ((Q > 9223372036854775807) orelse (Q < -9223372036854775808)) of
        true -> ("alBigInt(\"" ++ al_str(Q) ++ "\")");
        false -> al_str(Q)
    end.

%% Dispatch numeric literals to the Go integer or floating-point literal renderer.
xar_go_num_lit(X) ->
    case is_float(X) of
        true -> xar_go_f64_lit(X);
        false -> xar_go_int_lit(X)
    end.

%% Render a quoted list as a Go `[]any{...}` slice literal, falling back to `alCons` chains for dotted tails.
xar_go_render_quote_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xar_fmt_delim("[]any{", "}", lists:reverse(Acc), "\t", true, 96);
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            (not (is_atom(al_car(Xs)) andalso (al_car(Xs) =:= '__xa_vec_lit')))) of
            true -> xar_go_render_quote_list(al_cdr(Xs), al_cons(xar_go_render_quote(al_car(Xs)), Acc));
            false -> xar_go_fold_cons(Acc, xar_go_render_quote(Xs))
        end
    end.

%% Render a quasiquoted list via `alList(...)` or `alCons` chains while threading quasiquote nesting depth.
xar_go_render_qq_list(Xs, Env, Stbl, Depth, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("alList(" ++ string_join(lists:reverse(Acc), ", ") ++ ")");
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xar_go_render_qq_list(
                al_cdr(Xs),
                Env,
                Stbl,
                Depth,
                al_cons(xar_go_render_qq(al_car(Xs), Env, Stbl, Depth), Acc)
            );
            false -> xar_go_fold_cons(Acc, xar_go_render_qq(Xs, Env, Stbl, Depth))
        end
    end.

%% Parenthesize a Go subexpression when needed so unary operators or calls bind safely.
xar_go_wrap_recv(S) ->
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

%% Render an expression in Go boolean context using native `!`/`&&`/`||` and wrapping non-booleans in `alTruthy(...)`.
xar_go_render_cond(Expr, Env, Stbl) ->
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
        true -> xar_t18_expr(Expr, Env, Stbl, "go");
        false -> case ((not al_truthy(Local)) andalso (Hn =:= "not") andalso (N =:= 1)) of
            true -> ("(!" ++ xar_go_wrap_recv(xar_go_render_cond(al_car(Args), Env, Stbl)) ++ ")");
            false -> case ((not al_truthy(Local)) andalso al_truthy(xar_str_eq2(Hn, "and", "or")) andalso (N >= 2)) of
                true -> xar_fmt_bin_chain(
                    xar_go_render_cond_list(Args, Env, Stbl, nil),
                    case (Hn =:= "and") of
                        true -> "&&";
                        false -> "||"
                    end,
                    "\t",
                    96
                );
                false -> S = xar_go_render_expr(Expr, Env, Stbl),
                case al_truthy(xar_static_bool_p(Expr, Env)) of
                    true -> S;
                    false -> ("alTruthy(" ++ S ++ ")")
                end
            end
        end
    end.

%% Return capped Go tab indentation (<= 200 tabs) for chained `alAnd`/`alOr` assembly.
% local
% -spec xar_go_andor_pad(integer()) -> string().
xar_go_andor_pad(Depth) ->
    xar_go_indent(
        case (Depth > 200) of
            true -> 200;
            false -> Depth
        end
    ).

%% Assemble outer multiline Go `alAnd`/`alOr` frames in O(N) with a single `bytes-concat`.
% local
% -spec xar_go_andor_ml(string(), any(), string(), integer(), xar_strlist(), xar_strlist()) -> string().
xar_go_andor_ml(Fn, Frames, Acc, Depth, RevPfxs, Sfxs) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true ->
            Mid = xar_indent_cont(Acc, xar_go_andor_pad(Depth)),
            bytes_concat(xar_chain_rev_append(RevPfxs, al_cons(Mid, Sfxs)));
        false ->
            FirstS = al_car(Frames),
            P0 = xar_go_andor_pad(Depth),
            P1 = xar_go_andor_pad(al_wrap((Depth + 1))),
            P2 = xar_go_andor_pad(al_wrap((Depth + 2))),
            Pfx = (Fn ++ "(\n" ++ P1 ++ xar_indent_cont(FirstS, P1) ++ ",\n" ++ P1 ++ "func() any {\n" ++ P2 ++ "return "),
            Sfx = ("\n" ++ P1 ++ "},\n" ++ P0 ++ ")"),
            xar_go_andor_ml(
                Fn,
                al_cdr(Frames),
                Acc,
                al_wrap((Depth + 2)),
                al_cons(Pfx, RevPfxs),
                al_cons(Sfx, Sfxs)
            )
    end.

%% Fold inner Go `alAnd`/`alOr` frames inline while <= 96 chars with no newline, then assemble in O(N).
% local
% -spec xar_go_andor_fold(string(), any(), string()) -> string().
xar_go_andor_fold(Fn, Frames, Acc) ->
    case (Frames =:= nil orelse Frames =:= []) of
        true -> Acc;
        false ->
            FirstS = al_car(Frames),
            CanIn = ((al_len(Acc) =< 96) andalso (string_find(Acc, "\n", 0) < 0)),
            Inline = case al_truthy(CanIn) of
                true -> (Fn ++ "(" ++ FirstS ++ ", func() any { return " ++ Acc ++ " })");
                false -> ""
            end,
            case (al_truthy(CanIn) andalso (al_len(Inline) =< 96) andalso (string_find(Inline, "\n", 0) < 0)) of
                true -> xar_go_andor_fold(Fn, al_cdr(Frames), Inline);
                false -> xar_go_andor_ml(Fn, lists:reverse(Frames), Acc, 0, nil, nil)
            end
    end.

%% Tail-recursively collect Go `alAnd`/`alOr` operand frames left-to-right up to any static-bool suffix.
% local
% -spec xar_go_andor_collect(any(), string(), any(), any(), any(), integer(), integer(), any()) -> string().
xar_go_andor_collect(Hn, Fn, Args, Env, Stbl, Idx, BtStart, Frames) ->
    case (not al_pairp(al_cdr(Args))) of
        true -> xar_go_andor_fold(Fn, Frames, xar_go_render_expr(al_car(Args), Env, Stbl));
        false -> case (Idx >= BtStart) of
            true -> Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
            TailS = xar_fmt_bin_chain(
                Vals,
                case (Hn =:= "and") of
                    true -> "&&";
                    false -> "||"
                end,
                "\t",
                96
            ),
            xar_go_andor_fold(Fn, Frames, TailS);
            false -> FirstS = xar_go_render_expr(al_car(Args), Env, Stbl),
            xar_go_andor_collect(
                Hn,
                Fn,
                al_cdr(Args),
                Env,
                Stbl,
                al_wrap((Idx + 1)),
                BtStart,
                al_cons(FirstS, Frames)
            )
        end
    end.

%% Render value-producing `and`/`or` in Go, using native `&&`/`||` when statically boolean and lazy `alAnd`/`alOr` thunks otherwise.
xar_go_render_andor(Hn, Args, Env, Stbl) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> case (Hn =:= "and") of
            true -> "true";
            false -> "nil"
        end;
        false -> case (not al_pairp(al_cdr(Args))) of
            true -> xar_go_render_expr(al_car(Args), Env, Stbl);
            false -> xar_go_andor_collect(
                Hn,
                case (Hn =:= "and") of
                    true -> "alAnd";
                    false -> "alOr"
                end,
                Args,
                Env,
                Stbl,
                0,
                xar_andor_bool_tail_start(Args, Env, 0, -1),
                nil
            )
        end
    end.

%% Map Alien arithmetic, bitwise, and comparison primitives to their corresponding Go infix operator tokens.
xar_go_infix_op(Hn) ->
    case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
        true -> "+";
        false -> case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
            true -> "-";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "*";
                false -> case (Hn =:= "f64/") of
                    true -> "/";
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
                                                        false -> case ((Hn =:= "=") orelse (Hn =:= "fx=") orelse (Hn =:= "f64=")) of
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
    end.

%% Check whether a Go infix operator is a comparison requiring chained `&&` expansion for 3+ operands.
xar_go_cmp_op_p(Op) ->
    ((Op =:= "<") orelse
        (Op =:= "<=") orelse
        (Op =:= ">") orelse
        (Op =:= ">=") orelse
        (Op =:= "==")).

%% Render an Alien infix call in Go, handling 0-ary identities, unary negation, and variadic comparison chains.
xar_go_render_infix_raw(Hn, Args, Env, Stbl) ->
    Op = xar_go_infix_op(Hn),
    N = xar_proper_list_len(Args),
    case (N =:= 0) of
        true -> case ((Hn =:= "+") orelse (Hn =:= "fx+") orelse (Hn =:= "f64+")) of
            true -> "0";
            false -> case ((Hn =:= "*") orelse (Hn =:= "fx*") orelse (Hn =:= "f64*")) of
                true -> "1";
                false -> (xar_go_sanitize_ident(Hn, xar_env_kw(Env)) ++ "()")
            end
        end;
        false -> case (N =:= 1) of
            true -> A0 = xar_go_render_expr(al_car(Args), Env, Stbl),
            case ((Hn =:= "-") orelse (Hn =:= "fx-") orelse (Hn =:= "f64-")) of
                true -> ("(-" ++ xar_go_wrap_recv(A0) ++ ")");
                false -> case ((Hn =:= "+") orelse
                    (Hn =:= "fx+") orelse
                    (Hn =:= "f64+") orelse
                    (Hn =:= "*") orelse
                    (Hn =:= "fx*") orelse
                    (Hn =:= "f64*")) of
                    true -> A0;
                    false -> (xar_go_sanitize_ident(Hn, xar_env_kw(Env)) ++ "(" ++ A0 ++ ")")
                end
            end;
            false -> case (al_truthy(xar_go_cmp_op_p(Op)) andalso (N >= 3)) of
                true -> xar_go_render_cmp_chain(Op, xar_go_render_expr_list(Args, Env, Stbl, nil), nil);
                false -> case (al_truthy(xar_str_eq2(Hn, "fxshl", "fxshr")) andalso (N =:= 2)) of
                    true -> A0_1 = xar_go_render_expr(al_car(Args), Env, Stbl),
                    A1 = xar_go_render_expr(al_car(al_cdr(Args)), Env, Stbl),
                    Fn = case (Hn =:= "fxshl") of
                        true -> "alShl";
                        false -> "alShr"
                    end,
                    (Fn ++ "(" ++ A0_1 ++ ", " ++ A1 ++ ")");
                    false -> Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
                    ("(" ++ string_join(Vals, (" " ++ Op ++ " ")) ++ ")")
                end
            end
        end
    end.

%% Render a Go infix expression, wrapping fixnum arithmetic ops in `alWrap(...)` to preserve 61-bit wrap semantics.
xar_go_render_infix(Hn, Args, Env, Stbl) ->
    S = xar_go_render_infix_raw(Hn, Args, Env, Stbl),
    case (al_truthy(xar_fx_wrap_op_p(Hn)) andalso (xar_proper_list_len(Args) >= 1)) of
        true -> ("alWrap(" ++ S ++ ")");
        false -> S
    end.

%% Pair alternating key/value Go expressions into `k: v` entries for a Go map literal.
% -spec xar_go_render_map_pairs(xar_strlist(), xar_strlist()) -> xar_strlist().
xar_go_render_map_pairs(Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Vals),
            V = al_list_head_or(al_cdr(Vals), "nil"),
            Rem = case al_pairp(al_cdr(Vals)) of
                true -> al_cdr(al_cdr(Vals));
                false -> nil
            end,
            xar_go_render_map_pairs(Rem, al_cons((K ++ ": " ++ V), Acc))
    end.

%% Render `(map k1 v1 ...)` as a Go `map[any]any{...}` composite literal.
xar_go_render_map_expr(Args, Env, Stbl) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> "map[any]any{}";
        false ->
            Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
            Pairs = xar_go_render_map_pairs(Vals, nil),
            xar_fmt_delim("map[any]any{", "}", Pairs, "\t", true, 96)
    end.

%% Format struct or ADT variant constructor arguments as exported `Field: val` Go composite-literal entries.
xar_go_struct_lit_fields(Fnames, Vals, Kw, Acc) ->
    case ((Fnames =:= nil orelse Fnames =:= []) orelse (Vals =:= nil orelse Vals =:= [])) of
        true -> string_join(lists:reverse(Acc), ", ");
        false ->
            Fnm = xar_go_field_name(al_str(al_car(Fnames)), Kw),
            xar_go_struct_lit_fields(
                al_cdr(Fnames),
                al_cdr(Vals),
                Kw,
                al_cons((Fnm ++ ": " ++ al_car(Vals)), Acc)
            )
    end.

%% Render an ADT variant constructor call as a Go composite struct literal, applying any multi-variant
%% rename and expected generic type-argument instantiation (e.g. `GBoxVariant[int64]`).
xar_go_render_adt_lit_ty(Hn, Args, Env, Stbl, ExpTy) ->
    {values, Ak, Bk, _M, _Tm} = xar_resolve_adt_var(Hn, Env, Stbl),
    Kw = xar_env_kw(Env),
    Vname0 = xar_go_adt_vname(Hn, Env, Stbl, Kw),
    AdtTname = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (not (Stbl =:= nil orelse Stbl =:= []))) of
        true -> maps:get(("__go_vgeneric_" ++ Ak), Stbl, nil);
        false -> nil
    end,
    Targs = case (not (AdtTname =:= nil orelse AdtTname =:= [])) of
        true -> xar_go_extract_targs(ExpTy, AdtTname);
        false -> xar_go_extract_targs(ExpTy, Vname0)
    end,
    Vname = (Vname0 ++ Targs),
    Fnames = case (Bk =:= nil orelse Bk =:= []) of
        true -> nil;
        false -> maps:get(Bk, Stbl, nil)
    end,
    Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
    Vn = xar_proper_list_len(Vals),
    Fn = xar_proper_list_len(Fnames),
    case (Vn =:= 0) of
        true -> (Vname ++ "{}");
        false -> case (Vn =:= Fn) of
            true -> (Vname ++ "{" ++ xar_go_struct_lit_fields(Fnames, Vals, Kw, nil) ++ "}");
            false -> (Vname ++ "{" ++ string_join(Vals, ", ") ++ "}")
        end
    end.

%% Render function call arguments in Go while passing expected parameter types to direct generic ADT
%% constructor calls and bare zero-field ADT constructors so Go structs receive their type instantiation.
xar_go_render_call_args(Xs, Ptys, Env, Stbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> A = al_car(Xs),
            Et = case (is_list(Ptys) andalso Ptys =/= []) of
                true -> al_car(Ptys);
                false -> nil
            end,
            RemPt = case ((is_list(Ptys) andalso Ptys =/= []) andalso al_pairp(al_cdr(Ptys))) of
                true -> al_cdr(Ptys);
                false -> Ptys
            end,
            S = case ((not (Et =:= nil orelse Et =:= [])) andalso
                (is_list(A) andalso A =/= []) andalso
                is_atom(al_car(A)) andalso
                al_truthy(xar_adt_ctor_head_p(al_str(al_car(A)), Env, Stbl))) of
                true -> xar_go_render_adt_lit_ty(
                    al_str(al_car(A)),
                    al_cdr(A),
                    Env,
                    Stbl,
                    xar_go_render_type(Et, xar_env_kw(Env), Env, Stbl)
                );
                false -> case ((not (Et =:= nil orelse Et =:= [])) andalso
                    is_atom(A) andalso
                    al_null(maps:get(al_str(A), xar_env_rmap(Env), nil)) andalso
                    al_truthy(xar_adt_zero_field_in_p(A, Env, Stbl))) of
                    true -> xar_go_render_adt_lit_ty(
                        al_str(A),
                        nil,
                        Env,
                        Stbl,
                        xar_go_render_type(Et, xar_env_kw(Env), Env, Stbl)
                    );
                    false -> xar_go_render_expr(A, Env, Stbl)
                end
            end,
            xar_go_render_call_args(al_cdr(Xs), RemPt, Env, Stbl, al_cons(S, Acc));
            false -> lists:reverse(al_cons(xar_go_render_expr(Xs, Env, Stbl), Acc))
        end
    end.

%% Wrap a statement-oriented Alien form in an immediately invoked Go `func() any { ... }()` expression,
%% clearing any enclosing concrete return type so nested ADT literals are not mis-instantiated.
xar_go_render_iife(Expr, Env, Stbl) ->
    StblAny = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> al_put(Stbl, "__go_cur_ret_ty", nil)
    end,
    Bstr = xar_go_render_stmts([Expr], "ret", 1, Env, StblAny, nil, nil),
    ("func() any {\n" ++ Bstr ++ "}()").

%% Render a `(lambda ((x T) y) [-> RetType] body...)` form as a Go anonymous `func(...) RetType { ... }` literal.
xar_go_render_lambda_expr(Params, Rest, Env, Stbl) ->
    {values, HasRet, RawRet, Body} = xar_split_defun_body(Rest),
    {values, Pnames, Ptypes, HasRest, _Preqs, _Uniqs, Env2} = xar_go_bind_params(Params, nil, Env, Stbl),
    {values, RetTyExpr, _Hrp, _Rpred} = case al_truthy(HasRet) of
        true -> xar_split_ret_refinement_tp(RawRet, Stbl, xar_eff_tpset(nil, Stbl), xar_env_to_mod_ctx(Env));
        false -> {values, nil, nil, nil}
    end,
    Kw = xar_env_kw(Env),
    Pstr = xar_go_fmt_params(Pnames, Ptypes, HasRest, nil),
    MultiRet = case al_truthy(HasRet) of true -> xar_go_multi_ret_ty_p(RetTyExpr); false -> nil end,
    RetAnn = case al_truthy(HasRet) of
        true -> xar_go_render_ret_type_tp(RetTyExpr, Kw, Env2, Stbl, nil);
        false -> "any"
    end,
    RetMode = case ((RetAnn =:= "any") orelse (al_len(RetAnn) =:= 0)) of
        true -> "ret";
        false -> "ret-typed"
    end,
    StblBody = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> case ((RetMode =:= "ret-typed") andalso (not al_truthy(MultiRet))) of
            true -> al_put(Stbl, "__go_cur_ret_ty", RetAnn);
            false -> al_put(Stbl, "__go_cur_ret_ty", nil)
        end
    end,
    RetSp = case (al_len(RetAnn) =:= 0) of
        true -> "";
        false -> (" " ++ RetAnn)
    end,
    B1 = case (Body =:= nil orelse Body =:= []) of
        true -> [nil];
        false -> Body
    end,
    Bstr = xar_go_render_stmts(B1, RetMode, 1, Env2, StblBody, MultiRet, nil),
    ("func(" ++ Pstr ++ ")" ++ RetSp ++ " {\n" ++ Bstr ++ "}").

%% Render a Go expression in tail return position, propagating the enclosing function's concrete
%% return type into direct and zero-field generic ADT constructors when present, and rendering a
%% value-position `and`/`or` in boolean context when the function returns `bool` (the lazy
%% `alAnd`/`alOr` thunks yield `any`, which Go will not return as a `bool`).
xar_go_render_ret_expr(Expr, Env, Stbl) ->
    Rty = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> maps:get("__go_cur_ret_ty", Stbl, nil)
    end,
    case (is_list(Rty) andalso
        (al_len(Rty) > 0) andalso
        (is_list(Expr) andalso Expr =/= []) andalso
        is_atom(al_car(Expr)) andalso
        al_truthy(xar_adt_ctor_head_p(al_str(al_car(Expr)), Env, Stbl))) of
        true -> xar_go_render_adt_lit_ty(al_str(al_car(Expr)), al_cdr(Expr), Env, Stbl, Rty);
        false -> case (is_list(Rty) andalso
            (al_len(Rty) > 0) andalso
            is_atom(Expr) andalso
            al_null(maps:get(al_str(Expr), xar_env_rmap(Env), nil)) andalso
            al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl))) of
            true -> xar_go_render_adt_lit_ty(al_str(Expr), nil, Env, Stbl, Rty);
            false -> case ((Rty =:= "bool") andalso
                (is_list(Expr) andalso Expr =/= []) andalso
                is_atom(al_car(Expr)) andalso
                al_truthy(xar_str_eq2(al_str(al_car(Expr)), "and", "or")) andalso
                al_null(maps:get(al_str(al_car(Expr)), xar_env_rmap(Env), nil)) andalso
                al_truthy(xar_proper_list_p(al_cdr(Expr))) andalso
                (xar_proper_list_len(al_cdr(Expr)) >= 2) andalso
                (not al_truthy(xar_all_static_bool_p(al_cdr(Expr), Env)))) of
                true -> xar_go_render_cond(Expr, Env, Stbl);
                false -> case (is_list(Rty) andalso (al_len(Rty) > 0)) of
                    true -> T15Hit = xar_t15_go_render_ret_hook(Expr, Rty, Env, Stbl),
                    case (not (T15Hit =:= nil orelse T15Hit =:= [])) of
                        true -> T15Hit;
                        false -> xar_go_render_expr(Expr, Env, Stbl)
                    end;
                    false -> xar_go_render_expr(Expr, Env, Stbl)
                end
            end
        end
    end.

%% Render a user function call in Go, passing any prescanned parameter types so direct generic ADT
%% constructor arguments receive their expected Go type instantiation.
xar_go_render_user_call(Hn, Args, Env, Stbl) ->
    Fn = xar_go_env_lookup(Hn, Env, Stbl),
    Cm = xar_env_curmod(Env),
    Low = string:lowercase(Hn),
    Ptys = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false ->
            H1 = case (Cm =:= nil orelse Cm =:= []) of
                true -> nil;
                false -> maps:get(("__go_fn_ptys_" ++ Cm ++ "/" ++ Low), Stbl, nil)
            end,
            case (not (H1 =:= nil orelse H1 =:= [])) of
                true -> H1;
                false -> maps:get(("__go_fn_ptys_" ++ Low), Stbl, nil)
            end
    end,
    Vals = case (Ptys =:= nil orelse Ptys =:= []) of
        true -> xar_go_render_expr_list(Args, Env, Stbl, nil);
        false -> xar_go_render_call_args(Args, Ptys, Env, Stbl, nil)
    end,
    xar_fmt_delim((Fn ++ "("), ")", Vals, "\t", true, 96).

%% Dispatch symbol-headed call expressions to Go special forms, runtime helpers, ADT constructors, or ordinary function calls.
xar_go_render_builtin_expr(Expr, Env, Stbl) ->
    Hd = al_car(Expr),
    Args = al_cdr(Expr),
    Hn = al_str(Hd),
    N = xar_proper_list_len(Args),
    xar_cge_m_cond(
        Hn,
        N,
        xar_go_m_call(Args, Env, Stbl),
        [((Hn =:= "__xar_t15_call"))(xar_t15_go_render_call(Args, Env, Stbl)), ((Hn =:= "__xar_t15_generic"))(xar_t15_go_render_generic(Args, Env, Stbl)), ((Hn =:= "__xar_t18b_dyn_pack"))(xar_t18b_go_dyn_pack(Args, Env, Stbl)), ((Hn =:= "__xar_t18b_dyn_call"))(xar_t18b_go_dyn_call(Args, Env, Stbl)), ((Hn =:= "__xar_t21_vecop"))(xar_t21_render_go(Args, Env, Stbl)), (((not al_truthy(xar_go_special_head_p(Hn))) andalso
            (not al_null(maps:get(Hn, xar_env_rmap(Env), nil)))))(xar_go_render_user_call(Hn, Args, Env, Stbl)), (xar_fpx_builtin_p(Hn))(xar_go_m_call((xar_fpx_helper(Hn, N, "go") ++ "("), ")", Args, Env, Stbl)), ((Hn =:= "quote"))(case (is_list(Args) andalso Args =/= []) of
            true -> xar_go_render_quote(al_car(Args));
            false -> "nil"
        end), ((Hn =:= "quasiquote"))(case (is_list(Args) andalso Args =/= []) of
            true -> ("alQuasiquote(" ++ xar_go_render_qq(al_car(Args), Env, Stbl, 1) ++ ")");
            false -> "nil"
        end), ("alUnquote")(1, "unquote"), ("alUnquoteSplice")(1, "unquote-splicing"), ((Hn =:= "->>"))(xar_go_render_expr(xar_desugar_thread(Args, Env), Env, Stbl)), ((Hn =:= "__xa_vec_lit"))(xar_fmt_delim("[]any{", "}", xar_go_render_expr_list(Args, Env, Stbl, nil), "\t", true, 96)), (xar_str_eq2(Hn, "and", "or"))(xar_go_render_andor(Hn, Args, Env, Stbl)), ("alEq")(2, "eq"), ("alEqual")(2, "equal"), (case al_truthy(xar_str_eq2(Hn, "/", "fx/")) of true -> (N >= 2); false -> nil end)(begin
            Vals = xar_go_render_expr_list(Args, Env, Stbl, nil),
            Folded = xar_render_helper_fold("alDiv", al_cdr(Vals), al_car(Vals)),
            case (Hn =:= "fx/") of
                true -> ("alWrap(" ++ Folded ++ ")");
                false -> Folded
            end
        end), (case al_truthy(xar_str_eq2(Hn, "mod", "fxmod")) of true -> (N >= 2); false -> nil end)(begin
            Vals_1 = xar_go_render_expr_list(Args, Env, Stbl, nil),
            xar_render_helper_fold("alMod", al_cdr(Vals_1), al_car(Vals_1))
        end), (xar_go_infix_op(Hn))(xar_go_render_infix(Hn, Args, Env, Stbl)), (((Hn =:= "not") andalso (N =:= 1)))(xar_go_render_cond(Expr, Env, Stbl)), (("(")(" == nil)"))(1, "null"), (((Hn =:= "if") andalso (N >= 2)))(begin
            C = xar_go_render_cond(al_car(Args), Env, Stbl),
            Th = xar_go_render_expr(al_car(al_cdr(Args)), Env, Stbl),
            El = case (N >= 3) of
                true -> xar_go_render_expr(al_car(al_cdr(al_cdr(Args))), Env, Stbl);
                false -> "nil"
            end,
            case (al_truthy(xar_str_contains_p(C, "\n")) orelse
                al_truthy(xar_str_contains_p(Th, "\n")) orelse
                al_truthy(xar_str_contains_p(El, "\n"))) of
                true -> xar_go_render_iife(Expr, Env, Stbl);
                false -> ("func() any { if " ++ C ++ " { return " ++ Th ++ " }; return " ++ El ++ " }()")
            end
        end), ("alAt")(2, "at", "char-code-at", "byte"), ("alVecRef")(2, "vec-ref", "i64-vec-ref", "f64-vec-ref", "f32-vec-ref", "i32-vec-ref", "u8-vec-ref"), ("alVecFromList")(1, "i64-vec-from-list", "f64-vec-from-list", "f32-vec-from-list", "i32-vec-from-list", "u8-vec-from-list"), ("alVecSum")(1, "i64-vec-sum", "f64-vec-sum", "f32-vec-sum", "i32-vec-sum", "u8-vec-sum"), (case al_truthy(xar_str_eq2(Hn, "map-get", "get")) of true -> (N =:= 2); false -> nil end)(xar_t15_go_render_map_read(Hn, Args, Env, Stbl)), (case al_truthy(xar_str_eq2(Hn, "map-get-or", "get-or")) of true -> (N =:= 3); false -> nil end)(xar_t15_go_render_map_read(Hn, Args, Env, Stbl)), ("alVecGetOr")(3, "vec-get-or", "pvec-get-or"), ("alListHeadOr")(2, "list-head-or"), ("alHas")(2, "map-has", "has"), ("alMapFold")(3, "map-fold"), ("alPut")(3, "map-put", "put"), ("alDel")(2, "map-del", "del"), ("alSub")(3, "slice", "substring", "sub"), ("alLen")(1, "string-length", "vec-len", "map-len", "length", "slice-len", "i64-vec-len", "f64-vec-len", "f32-vec-len", "i32-vec-len", "u8-vec-len", "len"), (xar_str_eq2(Hn, "string-append", "cat"))(begin
            Vals_2 = xar_go_render_expr_list(Args, Env, Stbl, nil),
            case (Vals_2 =:= nil orelse Vals_2 =:= []) of
                true -> "\"\"";
                false -> case al_null(al_cdr(Vals_2)) of
                    true -> al_car(Vals_2);
                    false -> ("alCat(" ++ string_join(Vals_2, ", ") ++ ")")
                end
            end
        end), ("alStr")(1, "str", "number-to-string", "symbol-to-string", "f64->str"), ("alSym")(1, "string-to-symbol", "sym"), ("alInt")(1, "int", "string-to-number", "f64->int"), ("alCons")(2, "cons"), (((Hn =:= "car") andalso (N =:= 1)))(begin
            Pacc = xar_t15_go_pair_field_access(Hn, al_car(Args), Env, Stbl),
            case (not (Pacc =:= nil orelse Pacc =:= [])) of
                true -> Pacc;
                false -> ("alHead(" ++ xar_go_render_expr(al_car(Args), Env, Stbl) ++ ")")
            end
        end), (((Hn =:= "cdr") andalso (N =:= 1)))(begin
            Pacc_1 = xar_t15_go_pair_field_access(Hn, al_car(Args), Env, Stbl),
            case (not (Pacc_1 =:= nil orelse Pacc_1 =:= [])) of
                true -> Pacc_1;
                false -> ("alTail(" ++ xar_go_render_expr(al_car(Args), Env, Stbl) ++ ")")
            end
        end), (("alHead(alTail(")("))"))(1, "cadr"), (("alTail(alTail(")("))"))(1, "cddr"), (((Hn =:= "list") andalso (N =:= 0)))("nil"), (xar_str_eq2(Hn, "list", "vec"))(begin
            De = xar_t18b_go_dyn_list_elem(Args, Env, Stbl),
            xar_fmt_delim(
                ("[]" ++ case (De =:= nil orelse De =:= []) of
                    true -> "any";
                    false -> De
                end ++ "{"),
                "}",
                xar_go_render_expr_list(Args, Env, Stbl, nil),
                "\t",
                true,
                96
            )
        end), (((Hn =:= "make-map") andalso (N =:= 0)))("map[any]any{}"), ((Hn =:= "map"))(xar_go_render_map_expr(Args, Env, Stbl)), (((Hn =:= "funcall") andalso (N >= 1)))(begin
            F = xar_go_wrap_recv(xar_go_render_expr(al_car(Args), Env, Stbl)),
            RestVals = xar_go_render_expr_list(al_cdr(Args), Env, Stbl, nil),
            (F ++ "(" ++ string_join(RestVals, ", ") ++ ")")
        end), ("alApply")(2, "apply"), (((Hn =:= "future") andalso (N >= 1)))(begin
            Bstr = xar_go_render_stmts(Args, "ret", 1, Env, Stbl, nil, nil),
            ("alFuture(func() any {\n" ++ Bstr ++ "})")
        end), ("alForce")(1, "force"), ((Hn =:= "values"))(begin
            Vals_3 = xar_go_render_expr_list(Args, Env, Stbl, nil),
            case (Vals_3 =:= nil orelse Vals_3 =:= []) of
                true -> "nil";
                false -> case al_null(al_cdr(Vals_3)) of
                    true -> al_car(Vals_3);
                    false -> ("alValues(" ++ string_join(Vals_3, ", ") ++ ")")
                end
            end
        end), ((Hn =:= "lambda"))(case (is_list(Args) andalso Args =/= []) of
            true -> xar_go_render_lambda_expr(al_car(Args), al_cdr(Args), Env, Stbl);
            false -> xar_go_render_lambda_expr(nil, nil, Env, Stbl)
        end), ((Hn =:= "catch-return"))(begin
            Bstr_1 = xar_go_render_stmts(
                case (Args =:= nil orelse Args =:= []) of
                    true -> [nil];
                    false -> Args
                end,
                "ret",
                1,
                Env,
                Stbl,
                nil,
                nil
            ),
            ("alCatchReturn(func() any {\n" ++ Bstr_1 ++ "})")
        end), ((Hn =:= "return-val"))(("alReturnVal(" ++ case (Args =:= nil orelse Args =:= []) of
            true -> "nil";
            false -> xar_go_render_expr(al_car(Args), Env, Stbl)
        end ++ ")")), ((Hn =:= "error"))(begin
            Vals_4 = xar_go_render_expr_list(Args, Env, Stbl, nil),
            ("func() any { panic(" ++ al_list_head_or(Vals_4, "\"error\"") ++ ") }()")
        end), (((Hn =:= "let") orelse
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
            true -> "nil";
            false -> case (al_truthy(xar_str_eq2(Hn, "mv-let", "bind")) andalso
                (not ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))))) of
                true -> "nil";
                false -> case (((Hn =:= "let") orelse
                        (Hn =:= "par-let") orelse
                        (Hn =:= "let*") orelse
                        (Hn =:= "case") orelse
                        (Hn =:= "match") orelse
                        (Hn =:= "recv-match") orelse
                        (Hn =:= "while")) andalso
                    (not (is_list(Args) andalso Args =/= []))) of
                    true -> "nil";
                    false -> xar_go_render_iife(Expr, Env, Stbl)
                end
            end
        end), (xar_adt_ctor_head_p(Hn, Env, Stbl))(xar_go_render_adt_lit(Hn, Args, Env, Stbl)), (xar_t21a_call_p(Hn, Env, Stbl))(xar_t21a_go_call(Hn, Args, Env, Stbl)), t(xar_go_render_user_call(Hn, Args, Env, Stbl))]
    ).

%% Render any Alien expression in value position to a Go expression string, handling atoms, zero-field ADTs, vectors, and calls.
xar_go_render_expr(Expr, Env, Stbl) ->
    case al_truthy(xar_t18_marker_p(Expr)) of
        true -> xar_t18_expr(Expr, Env, Stbl, "go");
        false -> case (Expr =:= nil orelse Expr =:= []) of
            true -> "nil";
            false -> case ((Expr =:= true) andalso al_null(maps:get("t", xar_env_rmap(Env), nil))) of
                true -> "true";
                false -> case is_number(Expr) of
                    true -> xar_go_int_lit(Expr);
                    false -> case is_float(Expr) of
                        true -> xar_go_f64_lit(Expr);
                        false -> case is_list(Expr) of
                            true -> xar_go_escape_str(Expr);
                            false -> case is_atom(Expr) of
                                true -> case (al_null(maps:get(al_str(Expr), xar_env_rmap(Env), nil)) andalso
                                    al_truthy(xar_adt_zero_field_in_p(Expr, Env, Stbl))) of
                                    true -> (xar_go_adt_vname(al_str(Expr), Env, Stbl, xar_env_kw(Env)) ++ "{}");
                                    false -> xar_go_env_lookup(al_str(Expr), Env, Stbl)
                                end;
                                false -> case (is_tuple(Expr) andalso element(1, Expr) =:= al_vec) of
                                    true -> xar_fmt_delim(
                                        "[]any{",
                                        "}",
                                        xar_go_render_expr_list(xar_vec_to_list(Expr), Env, Stbl, nil),
                                        "\t",
                                        true,
                                        96
                                    );
                                    false -> case (is_list(Expr) andalso Expr =/= []) of
                                        true -> Hd = al_car(Expr),
                                        case is_atom(Hd) of
                                            true -> xar_go_render_builtin_expr(Expr, Env, Stbl);
                                            false ->
                                                Fn = xar_go_wrap_recv(xar_go_render_expr(Hd, Env, Stbl)),
                                                Vals = xar_go_render_expr_list(al_cdr(Expr), Env, Stbl, nil),
                                                xar_fmt_delim((Fn ++ "("), ")", Vals, "\t", true, 96)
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

%% Compile a fixed-length `(list ...)` match pattern into nested Go `alIsPair`/`alHead`/`alTail` checks ending in `== nil`.
xar_go_pat_list(Pats, Scrut, Env, Stbl) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> ("(" ++ Scrut ++ " == nil)");
        false ->
            C0 = xar_go_pat_cond(al_car(Pats), ("alHead(" ++ Scrut ++ ")"), Env, Stbl),
            C1 = xar_go_pat_list(al_cdr(Pats), ("alTail(" ++ Scrut ++ ")"), Env, Stbl),
            Parts = case (C0 =:= "true") of
                true -> [("alIsPair(" ++ Scrut ++ ")"), C1];
                false -> [("alIsPair(" ++ Scrut ++ ")"), C0, C1]
            end,
            xar_fmt_bin_chain(Parts, "&&", "\t", 96)
    end.

%% Compile a `(vec ...)` match pattern into a Go `alIsVec` + length check conjoined with indexed element predicates.
xar_go_pat_vec(Pats, Idx, N, Scrut, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true ->
            Hdr = ("alIsVec(" ++ Scrut ++ ") && (alLen(" ++ Scrut ++ ") == " ++ al_str(N) ++ ")"),
            ("(" ++ string_join(al_cons(Hdr, lists:reverse(Acc)), " && ") ++ ")");
        false ->
            xar_go_pat_vec(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                N,
                Scrut,
                Env,
                Stbl,
                al_cons(xar_go_pat_cond(al_car(Pats), ("alAt(" ++ Scrut ++ ", " ++ al_str(Idx) ++ ")"), Env, Stbl), Acc)
            )
    end.

%% Compile struct or ADT pattern sub-patterns into Go field predicates, using direct field selection
%% when the scrutinee already has the concrete struct type and type assertions otherwise.
xar_go_pat_struct_fields(Sname, Direct, WrapAny, Fields, Args, Scrut, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            F = xar_go_field_name(al_str(al_car(Fields)), xar_go_stbl_kw(Stbl)),
            Facc = case al_truthy(Direct) of
                true -> (Scrut ++ "." ++ F);
                false -> case al_truthy(WrapAny) of
                    true -> ("any(" ++ Scrut ++ ").(" ++ Sname ++ ")." ++ F);
                    false -> (Scrut ++ ".(" ++ Sname ++ ")." ++ F)
                end
            end,
            Sub = xar_go_pat_cond(al_car(Args), Facc, Env, Stbl),
            xar_go_pat_struct_fields(
                Sname,
                Direct,
                WrapAny,
                al_cdr(Fields),
                al_cdr(Args),
                Scrut,
                Env,
                Stbl,
                case (Sub =:= "true") of
                    true -> Acc;
                    false -> al_cons(Sub, Acc)
                end
            )
    end.

%% Compile a struct or ADT variant pattern into a zero-import Go type-assertion check (or direct match
%% when the scrutinee already holds a 1-variant concrete struct) conjoined with field predicates.
xar_go_pat_struct(Hn, Fields, Args, Scrut, Env, Stbl) ->
    Kw = xar_go_stbl_kw(Stbl),
    Sname = xar_go_pat_struct_name(Hn, Scrut, Env, Stbl, Kw),
    IsSingle = xar_go_single_adt_p(Hn, Env, Stbl),
    Direct = case al_truthy(IsSingle) of
        true ->
            xar_go_scrut_is_struct_p(Scrut, Sname, Stbl);
        false -> nil
    end,
    Hdr = case al_truthy(Direct) of
        true -> "true";
        false -> case al_truthy(IsSingle) of
            true -> ("func() bool { _, ok := any(" ++ Scrut ++ ").(" ++ Sname ++ "); return ok }()");
            false -> ("func() bool { _, ok := " ++ Scrut ++ ".(" ++ Sname ++ "); return ok }()")
        end
    end,
    Subs = xar_go_pat_struct_fields(Sname, Direct, IsSingle, Fields, Args, Scrut, Env, Stbl, nil),
    case (Subs =:= nil orelse Subs =:= []) of
        true -> Hdr;
        false -> case al_truthy(Direct) of
            true -> case al_null(al_cdr(Subs)) of
                true -> al_car(Subs);
                false -> ("(" ++ string_join(Subs, " && ") ++ ")")
            end;
            false -> ("(" ++ string_join(al_cons(Hdr, Subs), " && ") ++ ")")
        end
    end.

%% Compile a quoted literal pattern into a Go `==` test for scalars/symbols or `alEqual` for compound values.
xar_go_pat_quote_eq(Q, Scrut) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> ("(" ++ Scrut ++ " == nil)");
        false -> case (Q =:= true) of
            true -> ("(" ++ Scrut ++ " == true)");
            false -> case (is_number(Q) orelse al_truthy(xar_finite_f64_p(Q)) orelse is_list(Q) orelse is_atom(Q)) of
                true -> ("(" ++ Scrut ++ " == " ++ xar_go_render_quote(Q) ++ ")");
                false -> ("alEqual(" ++ Scrut ++ ", " ++ xar_go_render_quote(Q) ++ ")")
            end
        end
    end.

%% Compile a single Alien `match` pattern into a Go boolean predicate expression over the scrutinee.
xar_go_pat_cond(Pat, Scrut, Env, Stbl) ->
    case (Pat =:= nil orelse Pat =:= []) of
        true -> ("(" ++ Scrut ++ " == nil)");
        false -> case (Pat =:= true) of
            true -> ("(" ++ Scrut ++ " == true)");
            false -> case is_number(Pat) of
                true -> ("(" ++ Scrut ++ " == " ++ xar_go_int_lit(Pat) ++ ")");
                false -> case is_float(Pat) of
                    true -> case al_truthy(xar_finite_f64_p(Pat)) of
                        true -> ("(" ++ Scrut ++ " == " ++ xar_go_f64_lit(Pat) ++ ")");
                        false -> ("alEqual(" ++ Scrut ++ ", " ++ xar_go_f64_lit(Pat) ++ ")")
                    end;
                    false -> case is_list(Pat) of
                        true -> ("(" ++ Scrut ++ " == " ++ xar_go_escape_str(Pat) ++ ")");
                        false -> case is_atom(Pat) of
                            true -> Nm = al_str(Pat),
                            case (Nm =:= "nil") of
                                true -> ("(" ++ Scrut ++ " == nil)");
                                false -> case (Nm =:= "t") of
                                    true -> ("(" ++ Scrut ++ " == true)");
                                    false -> case al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl)) of
                                        true -> xar_go_pat_struct(Nm, nil, nil, Scrut, Env, Stbl);
                                        false -> "true"
                                    end
                                end
                            end;
                            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                                true -> "true";
                                false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= quote)) of
                                    true -> xar_go_pat_quote_eq(al_car(al_cdr(Pat)), Scrut);
                                    false -> case (is_atom(al_car(Pat)) andalso (al_car(Pat) =:= '__xa_vec_lit')) of
                                        true -> ("alEqual(" ++ Scrut ++ ", " ++ xar_go_render_quote(Pat) ++ ")");
                                        false -> case is_atom(al_car(Pat)) of
                                            true -> Hn = al_str(al_car(Pat)),
                                            Args = al_cdr(Pat),
                                            case (Hn =:= "or") of
                                                true -> xar_go_pat_or(Args, Scrut, Env, Stbl, nil);
                                                false -> case (Hn =:= "cons") of
                                                    true -> case (xar_proper_list_len(Args) =:= 2) of
                                                        true -> ("(alIsPair(" ++ Scrut ++ ") && " ++ xar_go_pat_cond(al_car(Args), ("alHead(" ++ Scrut ++ ")"), Env, Stbl) ++ " && " ++ xar_go_pat_cond(al_car(al_cdr(Args)), ("alTail(" ++ Scrut ++ ")"), Env, Stbl) ++ ")");
                                                        false -> "false"
                                                    end;
                                                    false -> case (Hn =:= "list") of
                                                        true -> xar_go_pat_list(Args, Scrut, Env, Stbl);
                                                        false -> case (Hn =:= "vec") of
                                                            true -> xar_go_pat_vec(Args, 0, xar_proper_list_len(Args), Scrut, Env, Stbl, nil);
                                                            false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                                                true -> xar_go_pat_struct(Hn, xar_stbl_get_fields_in(Hn, Env, Stbl), Args, Scrut, Env, Stbl);
                                                                false -> "false"
                                                            end
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> "false"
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

%% Collect pattern variable bindings from a `(vec ...)` pattern using indexed `alAt(scrut, i)` accessors.
xar_go_pat_collect_vec_binds(Pats, Idx, Access, Env, Stbl, Acc) ->
    case (not (is_list(Pats) andalso Pats =/= [])) of
        true -> Acc;
        false ->
            xar_go_pat_collect_vec_binds(
                al_cdr(Pats),
                al_wrap((Idx + 1)),
                Access,
                Env,
                Stbl,
                xar_go_pat_collect_binds(
                    al_car(Pats),
                    ("alAt(" ++ Access ++ ", " ++ al_str(Idx) ++ ")"),
                    Env,
                    Stbl,
                    Acc
                )
            )
    end.

%% Collect pattern variable bindings from struct or ADT pattern fields via Go field selectors.
xar_go_pat_collect_struct_binds(Sname, Direct, WrapAny, Fields, Args, Access, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            F = xar_go_field_name(al_str(al_car(Fields)), xar_go_stbl_kw(Stbl)),
            Facc = case al_truthy(Direct) of
                true -> (Access ++ "." ++ F);
                false -> case al_truthy(WrapAny) of
                    true -> ("any(" ++ Access ++ ").(" ++ Sname ++ ")." ++ F);
                    false -> (Access ++ ".(" ++ Sname ++ ")." ++ F)
                end
            end,
            xar_go_pat_collect_struct_binds(
                Sname,
                Direct,
                WrapAny,
                al_cdr(Fields),
                al_cdr(Args),
                Access,
                Env,
                Stbl,
                xar_go_pat_collect_binds(al_car(Args), Facc, Env, Stbl, Acc)
            )
    end.

%% Walk a `match` pattern and accumulate `(var . access-expr)` pairs for every non-wildcard pattern variable.
xar_go_pat_collect_binds(Pat, Access, Env, Stbl, Acc) ->
    case ((Pat =:= nil orelse Pat =:= []) orelse
        (Pat =:= true) orelse
        is_number(Pat) orelse
        is_float(Pat) orelse
        is_list(Pat)) of
        true -> Acc;
        false -> case is_atom(Pat) of
            true -> Nm = al_str(Pat),
            case ((Nm =:= "_") orelse
                (Nm =:= "nil") orelse
                (Nm =:= "t") orelse
                al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
                true -> Acc;
                false -> al_cons(al_cons(Pat, Access), Acc)
            end;
            false -> case (not (is_list(Pat) andalso Pat =/= [])) of
                true -> Acc;
                false -> case (is_atom(al_car(Pat)) andalso
                    ((al_car(Pat) =:= quote) orelse (al_car(Pat) =:= '__xa_vec_lit') orelse (al_car(Pat) =:= 'or'))) of
                    true -> Acc;
                    false -> case is_atom(al_car(Pat)) of
                        true -> Hn = al_str(al_car(Pat)),
                        Args = al_cdr(Pat),
                        case ((Hn =:= "cons") andalso (xar_proper_list_len(Args) =:= 2)) of
                            true -> xar_go_pat_collect_binds(
                                al_car(al_cdr(Args)),
                                ("alTail(" ++ Access ++ ")"),
                                Env,
                                Stbl,
                                xar_go_pat_collect_binds(al_car(Args), ("alHead(" ++ Access ++ ")"), Env, Stbl, Acc)
                            );
                            false -> case (Hn =:= "list") of
                                true -> xar_go_pat_collect_list_binds(Args, Access, Env, Stbl, Acc);
                                false -> case (Hn =:= "vec") of
                                    true -> xar_go_pat_collect_vec_binds(Args, 0, Access, Env, Stbl, Acc);
                                    false -> case al_truthy(xar_stbl_has_in_p(Hn, Env, Stbl)) of
                                        true -> Sname = xar_go_pat_struct_name(Hn, Access, Env, Stbl, xar_go_stbl_kw(Stbl)),
                                        IsSingle = xar_go_single_adt_p(Hn, Env, Stbl),
                                        Direct = case al_truthy(IsSingle) of
                                            true ->
                                                xar_go_scrut_is_struct_p(Access, Sname, Stbl);
                                            false -> nil
                                        end,
                                        xar_go_pat_collect_struct_binds(
                                            Sname,
                                            Direct,
                                            IsSingle,
                                            xar_stbl_get_fields_in(Hn, Env, Stbl),
                                            Args,
                                            Access,
                                            Env,
                                            Stbl,
                                            Acc
                                        );
                                        false -> Acc
                                    end
                                end
                            end
                        end;
                        false -> Acc
                    end
                end
            end
        end
    end.

%% Collect struct sub-field predicates directly from a bound typed variable SV instead of repeating type assertions.
xar_go_pat_struct_fields_direct(Fields, Args, Sv, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            F = xar_go_field_name(al_str(al_car(Fields)), xar_go_stbl_kw(Stbl)),
            Sub = xar_go_pat_cond(al_car(Args), (Sv ++ "." ++ F), Env, Stbl),
            xar_go_pat_struct_fields_direct(
                al_cdr(Fields),
                al_cdr(Args),
                Sv,
                Env,
                Stbl,
                case (Sub =:= "true") of
                    true -> Acc;
                    false -> al_cons(Sub, Acc)
                end
            )
    end.

%% Collect pattern variable bindings directly from a bound typed variable SV instead of repeating type assertions.
xar_go_pat_collect_struct_binds_direct(Fields, Args, Sv, Env, Stbl, Acc) ->
    case ((not (is_list(Fields) andalso Fields =/= [])) orelse (not (is_list(Args) andalso Args =/= []))) of
        true -> Acc;
        false ->
            F = xar_go_field_name(al_str(al_car(Fields)), xar_go_stbl_kw(Stbl)),
            Facc = (Sv ++ "." ++ F),
            xar_go_pat_collect_struct_binds_direct(
                al_cdr(Fields),
                al_cdr(Args),
                Sv,
                Env,
                Stbl,
                xar_go_pat_collect_binds(al_car(Args), Facc, Env, Stbl, Acc)
            )
    end.

%% Detect whether PAT is a direct struct or ADT variant pattern, returning
%% `(values t sname fields pargs is-single direct)` with generic/multi-variant resolution.
xar_go_match_struct_pat_info(Pat, Scrut, Env, Stbl) ->
    Kw = xar_go_stbl_kw(Stbl),
    case (is_atom(Pat) andalso al_truthy(xar_adt_zero_field_in_p(Pat, Env, Stbl))) of
        true -> Hn = al_str(Pat),
        Sname = xar_go_pat_struct_name(Hn, Scrut, Env, Stbl, Kw),
        IsSingle = xar_go_single_adt_p(Hn, Env, Stbl),
        Direct = case al_truthy(IsSingle) of
            true ->
                xar_go_scrut_is_struct_p(Scrut, Sname, Stbl);
            false -> nil
        end,
        {values, true, Sname, nil, nil, IsSingle, Direct};
        false -> case ((is_list(Pat) andalso Pat =/= []) andalso
            is_atom(al_car(Pat)) andalso
            al_truthy(xar_stbl_has_in_p(al_str(al_car(Pat)), Env, Stbl))) of
            true -> Hn_1 = al_str(al_car(Pat)),
            Sname_1 = xar_go_pat_struct_name(Hn_1, Scrut, Env, Stbl, Kw),
            IsSingle_1 = xar_go_single_adt_p(Hn_1, Env, Stbl),
            Direct_1 = case al_truthy(IsSingle_1) of
                true ->
                    xar_go_scrut_is_struct_p(Scrut, Sname_1, Stbl);
                false -> nil
            end,
            {values, true, Sname_1, xar_stbl_get_fields_in(Hn_1, Env, Stbl), al_cdr(Pat), IsSingle_1, Direct_1};
            false -> {values, nil, nil, nil, nil, nil, nil}
        end
    end.

%% Emit Go `:=` (or `_ =`) binding statements for collected pattern variables (with `_ = nm` so unused
%% pattern binders never fail `go vet`) and return the extended lexical scope.
xar_go_emit_pat_binds(Bnds, Lvl, Env, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> {values, Env, bytes_concat(lists:reverse(Acc))};
        false ->
            Sym = al_car(al_car(Bnds)),
            Aexpr = al_cdr(al_car(Bnds)),
            Pad = xar_go_indent(Lvl),
            A2 = xar_indent_cont(Aexpr, Pad),
            {values, Nm, Env2} = xar_go_env_alloc_wild(Sym, Env),
            Line = case (Nm =:= "_") of
                true -> (Pad ++ "_ = " ++ A2 ++ "\n");
                false -> (Pad ++ Nm ++ " := " ++ A2 ++ "\n" ++ Pad ++ "_ = " ++ Nm ++ "\n")
            end,
            xar_go_emit_pat_binds(al_cdr(Bnds), Lvl, Env2, al_cons(Line, Acc))
    end.

%% Build typed local `:=` binding statements (with `_ = nm` guards against unused-var errors) for
%% a zero-arg Go `:when` guard IIFE so bound pattern fields keep their static Go types.
xar_go_guard_bind_stmts(Bnds, Env2, Acc) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> string_join(lists:reverse(Acc), "; ");
        false ->
            B = al_car(Bnds),
            Nm = xar_go_env_lookup(al_str(al_car(B)), Env2, nil),
            Ax = al_cdr(B),
            Stmt = case (Nm =:= "_") of
                true -> ("_ = " ++ Ax);
                false -> (Nm ++ " := " ++ Ax ++ "; _ = " ++ Nm)
            end,
            xar_go_guard_bind_stmts(al_cdr(Bnds), Env2, al_cons(Stmt, Acc))
    end.

%% Render a `:when` match guard in Go, wrapping it in a zero-arg `func() bool { ... }()` IIFE when
%% pattern variables are in scope so Go preserves concrete inferred field types.
xar_go_render_guard_with_binds(Guard, Bnds, Env2, Stbl) ->
    Gstr = xar_go_render_cond(Guard, Env2, Stbl),
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> Gstr;
        false -> ("func() bool { " ++ xar_go_guard_bind_stmts(Bnds, Env2, nil) ++ "; return " ++ Gstr ++ " }()")
    end.

%% Emit a fallback return statement for empty/non-exhaustive Go value paths (`return nil` for `any`,
%% `panic("non-exhaustive")` for concrete typed functions where `nil` is not assignable).
xar_go_emit_nil_fallback(Mode, Lvl, MultiRet) ->
    case (Mode =:= "void") of
        true -> "";
        false -> case (Mode =:= "ret-typed") of
            true -> (xar_go_indent(Lvl) ++ "panic(\"non-exhaustive\")\n");
            false -> xar_go_emit_ret_str("nil", Mode, Lvl, MultiRet)
        end
    end.

%% Render a Go match-arm body at depth `blvl` after the `pre` bindings, nesting it under `if <guard>`
%% when the clause carries a `:when` guard.
% local
xar_go_guarded_body(Pre, HasG, Guard, Body, Mode, Blvl, Env, Stbl, MultiRet) ->
    case al_truthy(HasG) of
        true ->
            Padk = xar_go_indent(Blvl),
            Gstr = xar_indent_cont(xar_go_render_cond(Guard, Env, Stbl), Padk),
            Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Blvl + 1)), Env, Stbl, MultiRet, nil),
            (Pre ++ Padk ++ "if " ++ Gstr ++ " {\n" ++ Bstr ++ Padk ++ "}\n");
        false -> (Pre ++ xar_go_render_stmts(Body, Mode, Blvl, Env, Stbl, MultiRet, nil))
    end.

%% Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern in return
%% mode, negating prior alternative predicates before falling through to remaining clauses.
xar_go_render_ret_match_or_guarded(Scrut, Alts, Guard, Body, Rem, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, PrevConds, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true ->
            Acc2 = case al_truthy(First) of
                true -> Acc;
                false -> al_cons((xar_go_indent(Lvl) ++ "}\n"), Acc)
            end,
            xar_go_render_ret_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, Acc2);
        false ->
            Pat = al_car(Alts),
            IsWild = case (Pat =:= '_') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
            end,
            CondBase = case al_truthy(IsWild) of
                true -> "true";
                false -> xar_go_pat_cond(Pat, Scrut, Env, Stbl)
            end,
            BaseTrue = (CondBase =:= "true"),
            Pad = xar_go_indent(Lvl),
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_go_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
            end,
            {values, Env2, BndS} = xar_go_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
            Gstr = xar_go_render_guard_with_binds(Guard, Bnds, Env2, Stbl),
            C1 = case al_truthy(BaseTrue) of
                true -> Gstr;
                false -> (CondBase ++ " && " ++ Gstr)
            end,
            CondS = xar_indent_cont(xar_prepend_prev_negs(PrevConds, C1, "go"), Pad),
            Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, MultiRet, nil),
            Hdr = (Pad ++ case al_truthy(First) of
    true -> "if ";
    false -> "} else if "
end ++ CondS ++ " {\n"),
            xar_go_render_ret_match_or_guarded(
                Scrut,
                al_cdr(Alts),
                Guard,
                Body,
                Rem,
                Mode,
                Lvl,
                Env,
                Stbl,
                nil,
                IsAdt,
                MultiRet,
                al_cons(CondBase, PrevConds),
                [Bstr | [BndS | al_cons(Hdr, Acc)]]
            )
    end.

%% Emit sequential return-mode Go `if` blocks for Alien `match` clauses using native `if v, ok := scrut.(T); ok`
%% checks, concrete 1-variant direct struct access, and `(or ...)` binding expansion.
xar_go_render_ret_match_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, Acc) ->
    case (not (is_list(Clauses) andalso Clauses =/= [])) of
        true -> bytes_concat(lists:reverse(al_cons(xar_go_emit_nil_fallback(Mode, Lvl, MultiRet), Acc)));
        false ->
            Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_go_render_ret_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_go_render_ret_match_or_guarded(
                                        Scrut,
                                        Alts,
                                        Guard,
                                        Body,
                                        Rem,
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        true,
                                        IsAdt,
                                        MultiRet,
                                        nil,
                                        Acc
                                    );
                                false ->
                                    xar_go_render_ret_match_clauses(
                                        Scrut,
                                        xar_or_plain_clauses(Alts, Body, Rem),
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        IsAdt,
                                        MultiRet,
                                        Acc
                                    )
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            Pad = xar_go_indent(Lvl),
                            Pad1 = xar_go_indent(al_wrap((Lvl + 1))),
                            {values, IsSp, Sname, Fields, Pargs, IsSingle, Direct} = case al_truthy(IsWild) of
                                true -> {values, nil, nil, nil, nil, nil, nil};
                                false -> xar_go_match_struct_pat_info(Pat, Scrut, Env, Stbl)
                            end,
                            case al_truthy(IsSp) of
                                true ->
                                    case al_truthy(Direct) of
                                        true ->
                                            SubConds = xar_go_pat_struct_fields_direct(Fields, Pargs, Scrut, Env, Stbl, nil),
                                            Bnds = lists:reverse(xar_go_pat_collect_struct_binds_direct(Fields, Pargs, Scrut, Env, Stbl, nil)),
                                            case ((SubConds =:= nil orelse SubConds =:= []) andalso (not al_truthy(HasG))) of
                                                true -> {values, Env2, Bs0} = xar_go_emit_pat_binds(Bnds, Lvl, Env, nil),
                                                B0 = xar_go_render_stmts(Body, Mode, Lvl, Env2, Stbl, MultiRet, nil),
                                                bytes_concat(lists:reverse([B0 | al_cons(Bs0, Acc)]));
                                                false -> case (SubConds =:= nil orelse SubConds =:= []) of
                                                    true -> {values, Env2_1, BndS} = xar_go_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                                                    Gstr = xar_indent_cont(xar_go_render_cond(Guard, Env2_1, Stbl), Pad1),
                                                    Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_1, Stbl, MultiRet, nil),
                                                    Blk = (Pad ++ "{\n" ++ BndS ++ Pad1 ++ "if " ++ Gstr ++ " {\n" ++ Bstr ++ Pad1 ++ "}\n" ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk, Acc)
                                                    );
                                                    false -> SubC = case al_null(al_cdr(SubConds)) of
                                                        true -> al_car(SubConds);
                                                        false -> xar_fmt_bin_chain(SubConds, "&&", "\t", 92)
                                                    end,
                                                    {values, Env2_2, BndS_1} = xar_go_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                                                    Inner = xar_go_guarded_body(BndS_1, HasG, Guard, Body, Mode, al_wrap((Lvl + 1)), Env2_2, Stbl, MultiRet),
                                                    Blk_1 = (Pad ++ "if " ++ xar_indent_cont(SubC, Pad) ++ " {\n" ++ Inner ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk_1, Acc)
                                                    )
                                                end
                                            end;
                                        false ->
                                            AssertExpr = case al_truthy(IsSingle) of
                                                true -> ("any(" ++ Scrut ++ ").(" ++ Sname ++ ")");
                                                false -> (Scrut ++ ".(" ++ Sname ++ ")")
                                            end,
                                            {values, Sv, EnvS} = xar_go_env_alloc('__xar_v', Env),
                                            SubConds_1 = xar_go_pat_struct_fields_direct(Fields, Pargs, Sv, Env, Stbl, nil),
                                            Bnds_1 = lists:reverse(xar_go_pat_collect_struct_binds_direct(Fields, Pargs, Sv, Env, Stbl, nil)),
                                            case ((SubConds_1 =:= nil orelse SubConds_1 =:= []) andalso (Bnds_1 =:= nil orelse Bnds_1 =:= [])) of
                                                true -> Inner_1 = xar_go_guarded_body("", HasG, Guard, Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet),
                                                Blk_2 = (Pad ++ "if _, ok := " ++ AssertExpr ++ "; ok {\n" ++ Inner_1 ++ Pad ++ "}\n"),
                                                xar_go_render_ret_match_clauses(
                                                    Scrut,
                                                    Rem,
                                                    Mode,
                                                    Lvl,
                                                    Env,
                                                    Stbl,
                                                    IsAdt,
                                                    MultiRet,
                                                    al_cons(Blk_2, Acc)
                                                );
                                                false -> case (SubConds_1 =:= nil orelse SubConds_1 =:= []) of
                                                    true -> {values, Env2_3, BndS_2} = xar_go_emit_pat_binds(Bnds_1, al_wrap((Lvl + 1)), EnvS, nil),
                                                    Inner_2 = xar_go_guarded_body(BndS_2, HasG, Guard, Body, Mode, al_wrap((Lvl + 1)), Env2_3, Stbl, MultiRet),
                                                    Blk_3 = (Pad ++ "if " ++ Sv ++ ", ok := " ++ AssertExpr ++ "; ok {\n" ++ Inner_2 ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk_3, Acc)
                                                    );
                                                    false -> SubC_1 = case al_null(al_cdr(SubConds_1)) of
                                                        true -> al_car(SubConds_1);
                                                        false -> xar_fmt_bin_chain(SubConds_1, "&&", "\t", 92)
                                                    end,
                                                    SvUsed = case (not (Bnds_1 =:= nil orelse Bnds_1 =:= [])) of
                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                        _ ->
                                                            xar_str_contains_p(SubC_1, Sv)
                                                    end,
                                                    SvLhs = case al_truthy(SvUsed) of
                                                        true -> Sv;
                                                        false -> "_"
                                                    end,
                                                    Pad2 = xar_go_indent(al_wrap((Lvl + 2))),
                                                    {values, Env2_4, BndS_3} = xar_go_emit_pat_binds(Bnds_1, al_wrap((Lvl + 2)), EnvS, nil),
                                                    Inner2 = xar_go_guarded_body(BndS_3, HasG, Guard, Body, Mode, al_wrap((Lvl + 2)), Env2_4, Stbl, MultiRet),
                                                    Blk_4 = (Pad ++ "if " ++ SvLhs ++ ", ok := " ++ AssertExpr ++ "; ok {\n" ++ Pad1 ++ "if " ++ xar_indent_cont(SubC_1, Pad1) ++ " {\n" ++ Inner2 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk_4, Acc)
                                                    )
                                                end
                                            end
                                    end;
                                false ->
                                    CondBase = case al_truthy(IsWild) of
                                        true -> "true";
                                        false -> xar_go_pat_cond(Pat, Scrut, Env, Stbl)
                                    end,
                                    BaseTrue = (CondBase =:= "true"),
                                    IsElse = case (not al_truthy(HasG)) of true -> BaseTrue; false -> nil end,
                                    Bnds_2 = case al_truthy(IsWild) of
                                        true -> nil;
                                        false -> lists:reverse(xar_go_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
                                    end,
                                    case al_truthy(IsElse) of
                                        true -> {values, Env2_5, Bs0_1} = xar_go_emit_pat_binds(Bnds_2, Lvl, Env, nil),
                                        B0_1 = xar_go_render_stmts(Body, Mode, Lvl, Env2_5, Stbl, MultiRet, nil),
                                        bytes_concat(lists:reverse([B0_1 | al_cons(Bs0_1, Acc)]));
                                        false -> case (al_truthy(BaseTrue) andalso al_truthy(HasG)) of
                                            true -> case (Bnds_2 =:= nil orelse Bnds_2 =:= []) of
                                                true ->
                                                    Gstr_1 = xar_indent_cont(xar_go_render_cond(Guard, Env, Stbl), Pad),
                                                    Bstr_1 = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env, Stbl, MultiRet, nil),
                                                    Blk_5 = (Pad ++ "if " ++ Gstr_1 ++ " {\n" ++ Bstr_1 ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk_5, Acc)
                                                    );
                                                false ->
                                                    {values, Env2_6, BndS_4} = xar_go_emit_pat_binds(Bnds_2, al_wrap((Lvl + 1)), Env, nil),
                                                    Gstr_2 = xar_indent_cont(xar_go_render_cond(Guard, Env2_6, Stbl), Pad1),
                                                    Bstr_2 = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 2)), Env2_6, Stbl, MultiRet, nil),
                                                    Blk_6 = (Pad ++ "{\n" ++ BndS_4 ++ Pad1 ++ "if " ++ Gstr_2 ++ " {\n" ++ Bstr_2 ++ Pad1 ++ "}\n" ++ Pad ++ "}\n"),
                                                    xar_go_render_ret_match_clauses(
                                                        Scrut,
                                                        Rem,
                                                        Mode,
                                                        Lvl,
                                                        Env,
                                                        Stbl,
                                                        IsAdt,
                                                        MultiRet,
                                                        al_cons(Blk_6, Acc)
                                                    )
                                            end;
                                            false -> {values, Env2_7, BndS_5} = xar_go_emit_pat_binds(Bnds_2, al_wrap((Lvl + 1)), Env, nil),
                                            Inner_3 = xar_go_guarded_body(BndS_5, HasG, Guard, Body, Mode, al_wrap((Lvl + 1)), Env2_7, Stbl, MultiRet),
                                            Blk_7 = (Pad ++ "if " ++ xar_indent_cont(CondBase, Pad) ++ " {\n" ++ Inner_3 ++ Pad ++ "}\n"),
                                            xar_go_render_ret_match_clauses(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                IsAdt,
                                                MultiRet,
                                                al_cons(Blk_7, Acc)
                                            )
                                        end
                                    end
                            end
                    end
            end
    end.

%% Emit Go `if`/`else if` arms for expanded alternatives of a guarded `(or ...)` pattern that binds
%% variables in void/if-chain mode, negating prior alternative predicates so the first match owns the guard.
xar_go_render_match_or_guarded(Scrut, Alts, Guard, Body, Rem, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, PrevConds, Acc) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> xar_go_render_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, Acc);
        false ->
            Pat = al_car(Alts),
            IsWild = case (Pat =:= '_') of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
            end,
            CondBase = case al_truthy(IsWild) of
                true -> "true";
                false -> xar_go_pat_cond(Pat, Scrut, Env, Stbl)
            end,
            BaseTrue = (CondBase =:= "true"),
            Pad = xar_go_indent(Lvl),
            Bnds = case al_truthy(IsWild) of
                true -> nil;
                false -> lists:reverse(xar_go_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
            end,
            {values, Env2, BndS} = xar_go_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
            Gstr = xar_go_render_guard_with_binds(Guard, Bnds, Env2, Stbl),
            C1 = case al_truthy(BaseTrue) of
                true -> Gstr;
                false -> (CondBase ++ " && " ++ Gstr)
            end,
            CondS = xar_indent_cont(xar_prepend_prev_negs(PrevConds, C1, "go"), Pad),
            Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, MultiRet, nil),
            Hdr = (Pad ++ case al_truthy(First) of
    true -> "if ";
    false -> "} else if "
end ++ CondS ++ " {\n"),
            xar_go_render_match_or_guarded(
                Scrut,
                al_cdr(Alts),
                Guard,
                Body,
                Rem,
                Mode,
                Lvl,
                Env,
                Stbl,
                nil,
                IsAdt,
                MultiRet,
                al_cons(CondBase, PrevConds),
                [Bstr | [BndS | al_cons(Hdr, Acc)]]
            )
    end.

%% Emit an `if` / `else if` / `else` chain (or sequential `if` blocks in return mode) for Alien `match`
%% clauses with pattern predicates, bindings, `(or ...)` binding expansion, and `:when` guards.
xar_go_render_match_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, Acc) ->
    case (al_truthy(First) andalso (Acc =:= nil orelse Acc =:= []) andalso (not (Mode =:= "void"))) of
        true -> xar_go_render_ret_match_clauses(Scrut, Clauses, Mode, Lvl, Env, Stbl, IsAdt, MultiRet, nil);
        false -> case (not (is_list(Clauses) andalso Clauses =/= [])) of
            true -> case (not (Mode =:= "void")) of
                true ->
                    Pad = xar_go_indent(Lvl),
                    RetNil = case al_truthy(First) of
                        true -> xar_go_emit_nil_fallback(Mode, Lvl, MultiRet);
                        false -> (Pad ++ "} else {\n" ++ xar_go_emit_nil_fallback(Mode, al_wrap((Lvl + 1)), MultiRet) ++ Pad ++ "}\n")
                    end,
                    bytes_concat(lists:reverse(al_cons(RetNil, Acc)));
                false ->
                    Cls = case (not al_truthy(First)) of
                        true -> al_cons((xar_go_indent(Lvl) ++ "}\n"), Acc);
                        false -> Acc
                    end,
                    bytes_concat(lists:reverse(Cls))
            end;
            false -> Cl = al_car(Clauses),
            Rem = al_cdr(Clauses),
            case (not (is_list(Cl) andalso Cl =/= [])) of
                true -> xar_go_render_match_clauses(Scrut, Rem, Mode, Lvl, Env, Stbl, First, IsAdt, MultiRet, Acc);
                false ->
                    {values, Pat, HasG, Guard, RawBody} = xar_split_match_clause(Cl),
                    Body = case (RawBody =:= nil orelse RawBody =:= []) of
                        true -> [nil];
                        false -> RawBody
                    end,
                    case al_truthy(xar_pat_has_or_binds_in_p(Pat, Env, Stbl)) of
                        true ->
                            Alts = xar_pat_expand_ors_in(Pat, Env, Stbl),
                            case al_truthy(HasG) of
                                true ->
                                    xar_go_render_match_or_guarded(
                                        Scrut,
                                        Alts,
                                        Guard,
                                        Body,
                                        Rem,
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        First,
                                        IsAdt,
                                        MultiRet,
                                        nil,
                                        Acc
                                    );
                                false ->
                                    xar_go_render_match_clauses(
                                        Scrut,
                                        xar_or_plain_clauses(Alts, Body, Rem),
                                        Mode,
                                        Lvl,
                                        Env,
                                        Stbl,
                                        First,
                                        IsAdt,
                                        MultiRet,
                                        Acc
                                    )
                            end;
                        false ->
                            IsWild = case (Pat =:= '_') of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(IsAdt) of true -> (Pat =:= true); false -> nil end
                            end,
                            CondBase = case al_truthy(IsWild) of
                                true -> "true";
                                false -> xar_go_pat_cond(Pat, Scrut, Env, Stbl)
                            end,
                            BaseTrue = (CondBase =:= "true"),
                            IsElse = case (not al_truthy(HasG)) of true -> BaseTrue; false -> nil end,
                            Pad_1 = xar_go_indent(Lvl),
                            Bnds = case al_truthy(IsWild) of
                                true -> nil;
                                false -> lists:reverse(xar_go_pat_collect_binds(Pat, Scrut, Env, Stbl, nil))
                            end,
                            {values, Env2, BndS} = xar_go_emit_pat_binds(Bnds, al_wrap((Lvl + 1)), Env, nil),
                            Gstr = case al_truthy(HasG) of
                                true -> xar_go_render_guard_with_binds(Guard, Bnds, Env2, Stbl);
                                false -> nil
                            end,
                            CondS = case (not al_truthy(HasG)) of
                                true -> CondBase;
                                false -> case al_truthy(BaseTrue) of
                                    true -> Gstr;
                                    false -> xar_fmt_bin_chain([CondBase, Gstr], "&&", "\t", 92)
                                end
                            end,
                            CondI = xar_indent_cont(CondS, Pad_1),
                            Bstr = xar_go_render_stmts(Body, Mode, al_wrap((Lvl + 1)), Env2, Stbl, MultiRet, nil),
                            case (al_truthy(First) andalso al_truthy(IsElse)) of
                                true ->
                                    {values, _E, Bs0} = xar_go_emit_pat_binds(Bnds, Lvl, Env, nil),
                                    B0 = xar_go_render_stmts(Body, Mode, Lvl, Env2, Stbl, MultiRet, nil),
                                    bytes_concat(lists:reverse([B0 | al_cons(Bs0, Acc)]));
                                false ->
                                    Hdr = case al_truthy(First) of
                                        true -> (Pad_1 ++ "if " ++ CondI ++ " {\n");
                                        false -> case al_truthy(IsElse) of
                                            true -> (Pad_1 ++ "} else {\n");
                                            false -> (Pad_1 ++ "} else if " ++ CondI ++ " {\n")
                                        end
                                    end,
                                    case al_truthy(IsElse) of
                                        true -> bytes_concat(lists:reverse([(Pad_1 ++ "}\n") | [Bstr | [BndS | al_cons(Hdr, Acc)]]]));
                                        false ->
                                            xar_go_render_match_clauses(
                                                Scrut,
                                                Rem,
                                                Mode,
                                                Lvl,
                                                Env,
                                                Stbl,
                                                nil,
                                                IsAdt,
                                                MultiRet,
                                                [Bstr | [BndS | al_cons(Hdr, Acc)]]
                                            )
                                    end
                            end
                    end
            end
        end
    end.

%% True when S is a simple call expression safe as a bare void Go statement (no leading parens/ops).
xar_go_call_stmt_p(S) ->
    N = al_len(S),
    case (N >= 3) of
        true ->
            case (al_at(S, al_wrap((N - 1))) =:= 41) of
                true ->
                    case al_truthy(begin
                        C0 = al_at(S, 0),
                        (((C0 >= 97) andalso (C0 =< 122)) orelse ((C0 >= 65) andalso (C0 =< 90)) orelse (C0 =:= 95))
                    end) of
                        true ->
                            begin
                                P = string_find(S, "(", 0),
                                ((P > 0) andalso (not al_truthy(xar_str_contains_p(al_sub(S, 0, P), " "))))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

al_toplevel() ->
    xar_cge_m_twin(
        [def(
            'xar-l-esc-ascii',
            cc(),
            case cc of
                10 -> "\\n";
                13 -> "\\r";
                9 -> "\\t";
                34 -> "\\\"";
                92 -> "\\\\";
                _ -> (xar_l_pick('xar-l-hex-byte', 'xar-l-oct-byte'))(cc)
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-all-under-p',
            s(i, n),
            case (i >= n) of
                true -> true;
                false -> case (al_at(s, i) =:= 95) of
                    true -> xar_l_all_under_p(s, al_wrap((i + 1)), n);
                    false -> nil
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-fmt-mod-segs',
            segs(kw, acc),
            case (segs =:= nil orelse segs =:= []) of
                true -> lists:reverse(acc);
                false -> xar_l_fmt_mod_segs(al_cdr(segs), kw, al_cons(xar_l_sanitize_ident(al_car(segs), kw), acc))
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-fmt-mod-path',
            modraw(kw),
            begin
                Segs = xar_split_dot_loop(modraw, 0, al_len(modraw), 0, nil),
                Fsegs = xar_l_fmt_mod_segs(Segs, kw, nil),
                string_join(Fsegs, xar_l_pick(".", "::"))
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-sanitize-ident',
            raw(kw),
            case (raw =:= "_") of
                true -> "_";
                false ->
                    Sc = maps:get(scache, kw, nil),
                    Hit = case (Sc =:= nil orelse Sc =:= []) of
                        true -> nil;
                        false -> maps:get(raw, Sc, nil)
                    end,
                    case (not (Hit =:= nil orelse Hit =:= [])) of
                        true -> Hit;
                        false ->
                            Mg = maps:get(("mg: " ++ raw), kw, nil),
                            case (not (Mg =:= nil orelse Mg =:= [])) of
                                true -> Mg;
                                false -> xar_l_sanitize_ident_base(raw, kw)
                            end
                    end
            end
        ), def(
            'xar-l-pascal-ident',
            raw(kw),
            begin
                Base = xar_pascal_loop(raw, 0, al_len(raw), true, nil),
                xar_l_fix_head(Base, kw)
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-mangle-bases-and-map',
            names(kw, bases, bmap),
            case (names =:= nil orelse names =:= []) of
                true -> {values, bases, bmap};
                false ->
                    Raw = al_car(names),
                    B = xar_l_sanitize_ident_base(Raw, kw),
                    xar_l_mangle_bases_and_map(al_cdr(names), kw, al_put(bases, B, true), al_put(bmap, Raw, B))
            end
        ), def(
            'xar-l-mangle-assign2',
            names(kw, bases, bmap, taken, ov, scache, udefs),
            case (names =:= nil orelse names =:= []) of
                true -> {values, taken, ov, scache};
                false ->
                    Raw_1 = al_car(names),
                    B_1 = maps:get(Raw_1, bmap, nil),
                    OwnerOk = ((maps:get(B_1, taken, nil) =:= internal) andalso al_null(maps:get(Raw_1, udefs, nil))),
                    Cacheable = (bytes_find_byte(Raw_1, 0, 47) < 0),
                    case ((Raw_1 =:= "_") orelse (not maps:is_key(B_1, taken)) orelse al_truthy(OwnerOk)) of
                        true ->
                            xar_l_mangle_assign2(
                                al_cdr(names),
                                kw,
                                bases,
                                bmap,
                                al_put(taken, B_1, Raw_1),
                                ov,
                                case al_truthy(Cacheable) of
                                    true -> al_put(scache, Raw_1, B_1);
                                    false -> scache
                                end,
                                udefs
                            );
                        false ->
                            Cand = xar_mangle_fresh(B_1, 2, taken, bases),
                            xar_l_mangle_assign2(
                                al_cdr(names),
                                kw,
                                bases,
                                bmap,
                                al_put(taken, Cand, Raw_1),
                                al_put(ov, ("mg: " ++ Raw_1), Cand),
                                case al_truthy(Cacheable) of
                                    true -> al_put(scache, Raw_1, Cand);
                                    false -> scache
                                end,
                                udefs
                            )
                    end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-stbl-kw',
            stbl(),
            begin
                K = case (stbl =:= nil orelse stbl =:= []) of
                    true -> nil;
                    false -> maps:get(xar_l_pick("__kw_go", "__kw_cpp"), stbl, nil)
                end,
                case (K =:= nil orelse K =:= []) of
                    true -> xar_l_kw_map();
                    false -> K
                end
            end
        )]
    ),
    xar_cge_m_twin([def('xar-l-env-empty', stbl(), al_vec([#{}, #{}, xar_l_stbl_kw(stbl), nil, #{}, #{}]))]),
    xar_cge_m_twin(
        [def(
            'xar-l-env-alloc',
            raw_sym(env),
            begin
                Raw_2 = case is_atom('raw-sym') of
                    true -> al_str('raw-sym');
                    false -> xar_l_pick("_v", "v_")
                end,
                Kw = xar_env_kw(env),
                Base_1 = xar_l_sanitize_ident(Raw_2, Kw),
                Rmap = xar_env_rmap(env),
                Used = xar_env_used(env),
                NeedFresh = (maps:is_key(Base_1, Used) orelse maps:is_key(("int: " ++ Base_1), Kw)),
                Chosen = case al_truthy(NeedFresh) of
                    true -> xar_env_fresh_loop(Base_1, 2, Used, Kw);
                    false -> Base_1
                end,
                Nrmap = al_put(Rmap, Raw_2, Chosen),
                Nused = al_put(Used, Chosen, true),
                {values, Chosen, al_vec([Nrmap, Nused, Kw, xar_env_curmod(env), xar_env_aliases(env), xar_env_unqual(env)])}
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-env-alloc-wild',
            raw_sym(env),
            begin
                Raw_3 = case is_atom('raw-sym') of
                    true -> al_str('raw-sym');
                    false -> "_"
                end,
                case (Raw_3 =:= "_") of
                    true -> {values, "_", env};
                    false -> xar_l_env_alloc('raw-sym', env)
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-add-used-idents',
            ks(kw, used),
            case (ks =:= nil orelse ks =:= []) of
                true -> used;
                false -> xar_l_add_used_idents(al_cdr(ks), kw, al_put(used, xar_l_sanitize_ident(al_car(ks), kw), true))
            end
        ), def(
            'xar-l-env-apply-import',
            env(f, stbl),
            case (not (al_pairp(al_cdr(f)) andalso is_atom(al_car(al_cdr(f))))) of
                true -> env;
                false ->
                    Tm = string:lowercase(al_str(al_car(al_cdr(f)))),
                    {values, HasAl, Alias, HasOn, Onlys} = xar_parse_import_opts(al_cdr(al_cdr(f)), nil, nil, nil, nil),
                    Apfx = case al_truthy(HasAl) of
                        true -> string:lowercase(al_str(Alias));
                        false -> Tm
                    end,
                    Al0 = xar_env_aliases(env),
                    Al1 = al_put(case (Al0 =:= nil orelse Al0 =:= []) of
                true -> #{};
                false -> Al0
            end, Apfx, Tm),
                    Uq0 = begin
                        M = xar_env_unqual(env),
                        case (M =:= nil orelse M =:= []) of
                            true -> #{};
                            false -> M
                        end
                    end,
                    Uq1 = case (al_truthy(HasOn) andalso al_truthy(xar_proper_list_p(Onlys))) of
                        true -> xar_env_add_only(Uq0, Tm, Onlys);
                        false -> case al_truthy(HasAl) of
                            true -> Uq0;
                            false -> ExpAll = case (stbl =:= nil orelse stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__mod_exp_all_" ++ Tm), stbl, nil)
                            end,
                            Exps = case (stbl =:= nil orelse stbl =:= []) of
                                true -> nil;
                                false -> maps:get(("__mod_exps_" ++ Tm), stbl, nil)
                            end,
                            case ((not al_truthy(ExpAll)) andalso (not (Exps =:= nil orelse Exps =:= []))) of
                                true -> xar_env_add_keys(Uq0, Tm, maps:keys(Exps));
                                false ->
                                    Defs = case (stbl =:= nil orelse stbl =:= []) of
                                        true -> nil;
                                        false -> maps:get(("__mod_defs_" ++ Tm), stbl, nil)
                                    end,
                                    case (Defs =:= nil orelse Defs =:= []) of
                                        true -> Uq0;
                                        false -> xar_env_add_keys(Uq0, Tm, maps:keys(Defs))
                                    end
                            end
                        end
                    end,
                    Kw_1 = xar_env_kw(env),
                    U1 = xar_l_add_used_idents(maps:keys(Uq1), Kw_1, xar_env_used(env)),
                    U2 = al_put(U1, xar_l_sanitize_ident(Apfx, Kw_1), true),
                    xar_env_with_mod(xar_env_with_used(env, U2), xar_env_curmod(env), Al1, Uq1)
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-type-list',
            tys(kw, env, stbl, tpset, acc),
            case (not (is_list(tys) andalso tys =/= [])) of
                true -> lists:reverse(acc);
                false ->
                    xar_l_render_type_list(
                        al_cdr(tys),
                        kw,
                        env,
                        stbl,
                        tpset,
                        al_cons(xar_l_render_type_tp(al_car(tys), kw, env, stbl, tpset), acc)
                    )
            end
        )]
    ),
    xar_cge_m_twin([def('xar-l-render-type', ty(kw, env, stbl), xar_l_render_type_tp(ty, kw, env, stbl, nil))]),
    xar_cge_m_twin(
        [def('xar-l-render-ret-type', ty(kw, env, stbl), xar_l_render_ret_type_tp(ty, kw, env, stbl, nil)), def(
            'xar-l-multi-ret-ty-p',
            ty(),
            ((is_list(ty) andalso ty =/= []) andalso
                is_atom(al_car(ty)) andalso
                (string:lowercase(al_str(al_car(ty))) =:= "values") andalso
                (xar_proper_list_len(al_cdr(ty)) >= 2))
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-body-values-arity',
            body(),
            case (not (is_list(body) andalso body =/= [])) of
                true -> 0;
                false -> case (not al_pairp(al_cdr(body))) of
                    true -> xar_l_expr_values_arity(al_car(body));
                    false -> xar_l_body_values_arity(al_cdr(body))
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-f64-lit',
            x(),
            begin
                T0 = al_str(x),
                case (not (x == x)) of
                    true -> xar_l_pick("alNaN()", "al_nan()");
                    false -> case (T0 =:= "inf") of
                        true -> xar_l_pick("alInf(1)", "al_inf(1.0)");
                        false -> case (T0 =:= "-inf") of
                            true -> xar_l_pick("alInf(-1)", "al_inf(-1.0)");
                            false -> case (T0 =:= "-0.0") of
                                true -> xar_l_pick("alNegZero()", T0);
                                false -> T0
                            end
                        end
                    end
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-fold-cons',
            ritems('tail-str'),
            case (ritems =:= nil orelse ritems =:= []) of
                true -> 'tail-str';
                false ->
                    xar_l_fold_cons(
                        al_cdr(ritems),
                        (xar_l_pick("alCons(", "al_cons(") ++ al_car(ritems) ++ ", " ++ 'tail-str' ++ ")")
                    )
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-quote',
            q(),
            case (q =:= nil orelse q =:= []) of
                true -> xar_l_pick("nil", "nullptr");
                false -> case (q =:= true) of
                    true -> "true";
                    false -> case is_number(q) of
                        true -> xar_l_int_lit(q);
                        false -> case is_float(q) of
                            true -> xar_l_f64_lit(q);
                            false -> case is_list(q) of
                                true -> xar_l_escape_str(q);
                                false -> case is_atom(q) of
                                    true -> (xar_l_pick("alSym(", "al_sym(") ++ xar_l_escape_str(al_str(q)) ++ ")");
                                    false -> case (is_tuple(q) andalso element(1, q) =:= al_vec) of
                                        true -> xar_l_render_quote_list(xar_vec_to_list(q), nil);
                                        false -> case (is_list(q) andalso q =/= []) of
                                            true -> case (is_atom(al_car(q)) andalso (al_car(q) =:= '__xa_vec_lit')) of
                                                true -> xar_l_render_quote_list(al_cdr(q), nil);
                                                false -> xar_l_render_quote_list(q, nil)
                                            end;
                                            false -> xar_l_escape_str(format_sexp(q))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-qq',
            q(env, stbl, depth),
            case (q =:= nil orelse q =:= []) of
                true -> xar_l_pick("nil", "nullptr");
                false -> case (q =:= true) of
                    true -> "true";
                    false -> case is_number(q) of
                        true -> xar_l_int_lit(q);
                        false -> case is_float(q) of
                            true -> xar_l_f64_lit(q);
                            false -> case is_list(q) of
                                true -> xar_l_escape_str(q);
                                false -> case is_atom(q) of
                                    true -> (xar_l_pick("alSym(", "al_sym(") ++ xar_l_escape_str(al_str(q)) ++ ")");
                                    false -> case (is_tuple(q) andalso element(1, q) =:= al_vec) of
                                        true -> xar_l_render_qq_list(xar_vec_to_list(q), env, stbl, depth, nil);
                                        false -> case (is_list(q) andalso q =/= []) of
                                            true -> case (is_atom(al_car(q)) andalso (al_car(q) =:= unquote) andalso al_pairp(al_cdr(q))) of
                                                true -> case (depth =:= 1) of
                                                    true -> (xar_l_pick("alUnquote(", "al_unquote(") ++ xar_l_render_expr(al_car(al_cdr(q)), env, stbl) ++ ")");
                                                    false -> (xar_l_pick("alList(alSym(\"unquote\"), ", "sexp(al_sym(\"unquote\"), ") ++ xar_l_render_qq(al_car(al_cdr(q)), env, stbl, al_wrap((depth - 1))) ++ ")")
                                                end;
                                                false -> case (is_atom(al_car(q)) andalso (al_car(q) =:= 'unquote-splicing') andalso al_pairp(al_cdr(q))) of
                                                    true -> case (depth =:= 1) of
                                                        true -> (xar_l_pick("alUnquoteSplice(", "al_unquote_splice(") ++ xar_l_render_expr(al_car(al_cdr(q)), env, stbl) ++ ")");
                                                        false -> (xar_l_pick("alList(alSym(\"unquote-splicing\"), ", "sexp(al_sym(\"unquote-splicing\"), ") ++ xar_l_render_qq(al_car(al_cdr(q)), env, stbl, al_wrap((depth - 1))) ++ ")")
                                                    end;
                                                    false -> case (is_atom(al_car(q)) andalso (al_car(q) =:= quasiquote) andalso al_pairp(al_cdr(q))) of
                                                        true -> (xar_l_pick("alList(alSym(\"quasiquote\"), ", "sexp(al_sym(\"quasiquote\"), ") ++ xar_l_render_qq(al_car(al_cdr(q)), env, stbl, al_wrap((depth + 1))) ++ ")");
                                                        false -> case (is_atom(al_car(q)) andalso (al_car(q) =:= '__xa_vec_lit')) of
                                                            true -> xar_l_render_qq_list(al_cdr(q), env, stbl, depth, nil);
                                                            false -> xar_l_render_qq_list(q, env, stbl, depth, nil)
                                                        end
                                                    end
                                                end
                                            end;
                                            false -> xar_l_escape_str(format_sexp(q))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-cond-list',
            xs(env, stbl, acc),
            case (xs =:= nil orelse xs =:= []) of
                true -> lists:reverse(acc);
                false ->
                    xar_l_render_cond_list(
                        al_cdr(xs),
                        env,
                        stbl,
                        al_cons(xar_l_render_cond(al_car(xs), env, stbl), acc)
                    )
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-cmp-chain',
            op(vals, acc),
            case ((vals =:= nil orelse vals =:= []) orelse al_null(al_cdr(vals))) of
                true -> ("(" ++ string_join(lists:reverse(acc), " && ") ++ ")");
                false ->
                    xar_l_render_cmp_chain(
                        op,
                        al_cdr(vals),
                        al_cons(("(" ++ al_car(vals) ++ " " ++ op ++ " " ++ al_car(al_cdr(vals)) ++ ")"), acc)
                    )
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-render-expr-list',
            xs(env, stbl, acc),
            case (xs =:= nil orelse xs =:= []) of
                true -> lists:reverse(acc);
                false -> case (is_list(xs) andalso xs =/= []) of
                    true -> xar_l_render_expr_list(
                        al_cdr(xs),
                        env,
                        stbl,
                        al_cons(xar_l_render_expr(al_car(xs), env, stbl), acc)
                    );
                    false -> lists:reverse(al_cons(xar_l_render_expr(xs, env, stbl), acc))
                end
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-adt-vname',
            hn(env, stbl, kw),
            begin
                {values, Ak, _Bk, _M, _Tm} = xar_resolve_adt_var(hn, env, stbl),
                Ren = case ((not (Ak =:= nil orelse Ak =:= [])) andalso (not (stbl =:= nil orelse stbl =:= []))) of
                    true -> maps:get((xar_l_pick("__go_vrename_", "__cpp_vrename_") ++ Ak), stbl, nil);
                    false -> nil
                end,
                case is_list(Ren) of
                    true -> Ren;
                    false -> xar_l_lookup_pascal(hn, env, stbl, kw)
                end
            end
        ), def(
            'xar-l-extract-targs',
            ty_str('adt-name'),
            case (is_list('ty-str') andalso
                is_list('adt-name') andalso
                (al_len('ty-str') > al_len('adt-name')) andalso
                al_truthy(string_eq_at('ty-str', 0, ('adt-name' ++ xar_l_pick("[", "<"))))) of
                true -> al_sub('ty-str', al_len('adt-name'), al_len('ty-str'));
                false -> ""
            end
        )]
    ),
    xar_cge_m_twin([def('xar-l-render-adt-lit', hn(args, env, stbl), xar_l_render_adt_lit_ty(hn, args, env, stbl, nil))]),
    xar_cge_m_twin(
        [def(
            'xar-l-special-head-p',
            hn(),
            case xar_special_head_p(hn) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    ((hn =:= "quasiquote") orelse
                        (hn =:= "unquote") orelse
                        (hn =:= "unquote-splicing") orelse
                        (hn =:= "catch-return") orelse
                        (hn =:= "return-val") orelse
                        (hn =:= "values"))
            end
        ), def(
            'xar-l-compound-form-p',
            e(),
            case (is_list(e) andalso e =/= []) of
                true ->
                    case is_atom(al_car(e)) of
                        true ->
                            begin
                                Hn = al_str(al_car(e)),
                                ((Hn =:= "let") orelse
                                    (Hn =:= "par-let") orelse
                                    (Hn =:= "let*") orelse
                                    (Hn =:= "mv-let") orelse
                                    (Hn =:= "bind") orelse
                                    (Hn =:= "progn") orelse
                                    (Hn =:= "with-arena") orelse
                                    (Hn =:= "if") orelse
                                    (Hn =:= "cond") orelse
                                    (Hn =:= "case") orelse
                                    (Hn =:= "match") orelse
                                    (Hn =:= "recv-match") orelse
                                    (Hn =:= "error") orelse
                                    (Hn =:= "catch-return") orelse
                                    (Hn =:= "return-val") orelse
                                    (Hn =:= "setq") orelse
                                    (Hn =:= "while") orelse
                                    (Hn =:= "->>"))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
        )]
    ),
    xar_cge_m_twin(
        [def_(
            'xar-l-m-call',
            pre(suf, args, env, stbl),
            (pre ++ string_join(xar_l_render_expr_list(args, env, stbl, nil), ", ") ++ suf)
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-pat-or',
            pats(scrut, env, stbl, acc),
            case (not (is_list(pats) andalso pats =/= [])) of
                true ->
                    case (acc =:= nil orelse acc =:= []) of
                        true -> "false";
                        false -> ("(" ++ string_join(lists:reverse(acc), " || ") ++ ")")
                    end;
                false ->
                    xar_l_pat_or(
                        al_cdr(pats),
                        scrut,
                        env,
                        stbl,
                        al_cons(xar_l_pat_cond(al_car(pats), scrut, env, stbl), acc)
                    )
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-scrut-is-struct-p',
            scrut(sname, stbl),
            case (stbl =:= nil orelse stbl =:= []) of
                true -> nil;
                false ->
                    Lt = maps:get((xar_l_pick("__go_ltype_", "__cpp_ltype_") ++ scrut), stbl, nil),
                    case is_list(Lt) of
                        true ->
                            case (Lt =:= sname) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case (al_len(Lt) > al_len(sname)) of
                                        true ->
                                            string_eq_at(Lt, 0, (sname ++ xar_l_pick("[", "<")));
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end
            end
        ), def(
            'xar-l-single-adt-p',
            hn(env, stbl),
            begin
                {values, Ak_1, _Bk_1, _M_1, _Tm_1} = xar_resolve_adt_var(hn, env, stbl),
                ((not (Ak_1 =:= nil orelse Ak_1 =:= [])) andalso
                    (not (stbl =:= nil orelse stbl =:= [])) andalso
                    maps:is_key((xar_l_pick("__go_single_", "__cpp_single_") ++ Ak_1), stbl))
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-pat-struct-name',
            hn(scrut, env, stbl, kw),
            begin
                Vname0 = xar_l_adt_vname(hn, env, stbl, kw),
                {values, Ak_2, _Bk_2, _M_2, _Tm_2} = xar_resolve_adt_var(hn, env, stbl),
                AdtTname = case ((not (Ak_2 =:= nil orelse Ak_2 =:= [])) andalso (not (stbl =:= nil orelse stbl =:= []))) of
                    true -> maps:get((xar_l_pick("__go_vgeneric_", "__cpp_vgeneric_") ++ Ak_2), stbl, nil);
                    false -> nil
                end,
                Lt_1 = case (stbl =:= nil orelse stbl =:= []) of
                    true -> nil;
                    false -> maps:get((xar_l_pick("__go_ltype_", "__cpp_ltype_") ++ scrut), stbl, nil)
                end,
                Targs = case ((not (AdtTname =:= nil orelse AdtTname =:= [])) andalso is_list(Lt_1)) of
                    true -> (xar_l_pick('xar-l-extract-targs', 'xar-l-extract-targs-any'))(Lt_1, AdtTname);
                    false -> ""
                end,
                (Vname0 ++ Targs)
            end
        )]
    ),
    xar_cge_m_twin(
        [def(
            'xar-l-pat-collect-list-binds',
            pats(access, env, stbl, acc),
            case (not (is_list(pats) andalso pats =/= [])) of
                true -> acc;
                false ->
                    xar_l_pat_collect_list_binds(
                        al_cdr(pats),
                        (xar_l_pick("alTail(", "al_tail(") ++ access ++ ")"),
                        env,
                        stbl,
                        xar_l_pat_collect_binds(
                            al_car(pats),
                            (xar_l_pick("alHead(", "al_head(") ++ access ++ ")"),
                            env,
                            stbl,
                            acc
                        )
                    )
            end
        )]
    ).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

