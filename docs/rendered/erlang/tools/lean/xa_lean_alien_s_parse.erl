% [Alien pure view (erlang) | 68 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xal_as_lean_keyword_p/1, xal_as_prelude_symbol_p/1, xal_as_valid_lean_seg_p/1, xal_as_valid_lean_mod_p/1, xal_as_lean_def_ident/1, xal_as_valid_name/1, xal_as_ascii_upper/1, xal_as_sysreg_info/1, xal_as_isa_info/1, xal_as_io_active_p/3, xal_as_extract_quoted_defs/3, xal_as_analyze_module/2]).

%% Returns true if `s` is a Lean 4 keyword or core Init type/constructor name that cannot be a module or def name.
% -spec xal_as_lean_keyword_p(string()) -> boolean().
xal_as_lean_keyword_p(S) ->
    case xal_lean_keyword_p(S) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((S =:= "end") orelse
                (S =:= "none") orelse
                (S =:= "some") orelse
                (S =:= "match") orelse
                (S =:= "where") orelse
                (S =:= "with") orelse
                (S =:= "let") orelse
                (S =:= "def") orelse
                (S =:= "if") orelse
                (S =:= "then") orelse
                (S =:= "else") orelse
                (S =:= "in") orelse
                (S =:= "by") orelse
                (S =:= "do") orelse
                (S =:= "fun") orelse
                (S =:= "forall") orelse
                (S =:= "return") orelse
                (S =:= "structure") orelse
                (S =:= "inductive") orelse
                (S =:= "theorem") orelse
                (S =:= "lemma") orelse
                (S =:= "axiom") orelse
                (S =:= "namespace") orelse
                (S =:= "section") orelse
                (S =:= "open") orelse
                (S =:= "import") orelse
                (S =:= "true") orelse
                (S =:= "false") orelse
                (S =:= "Nat") orelse
                (S =:= "BitVec") orelse
                (S =:= "UInt8") orelse
                (S =:= "Bool") orelse
                (S =:= "List") orelse
                (S =:= "Option") orelse
                (S =:= "Unit") orelse
                (S =:= "Int") orelse
                (S =:= "String") orelse
                (S =:= "Char") orelse
                (S =:= "Type") orelse
                (S =:= "Prop") orelse
                (S =:= "Sort") orelse
                (S =:= "PUnit") orelse
                (S =:= "Empty") orelse
                (S =:= "Decidable"))
    end.

%% Returns true if `s` collides with an AlienSModel prelude declaration or reserved runtime parameter.
% -spec xal_as_prelude_symbol_p(string()) -> boolean().
xal_as_prelude_symbol_p(S) ->
    ((S =:= "oracle") orelse
        (S =:= "io") orelse
        (S =:= "fuel") orelse
        (S =:= "Word") orelse
        (S =:= "Slice") orelse
        (S =:= "SRes") orelse
        (S =:= "Flow") orelse
        (S =:= "FenceKind") orelse
        (S =:= "IoOp") orelse
        (S =:= "IoReply") orelse
        (S =:= "IoEvent") orelse
        (S =:= "IoEnv") orelse
        (S =:= "defaultFuel") orelse
        (S =:= "widthMask") orelse
        (S =:= "normalizeReply") orelse
        (S =:= "mkEvent") orelse
        (S =:= "sWord") orelse
        (S =:= "sShl") orelse
        (S =:= "sShr") orelse
        (S =:= "sSar") orelse
        (S =:= "sUmulh") orelse
        (S =:= "sMulh") orelse
        (S =:= "byteAt") orelse
        (S =:= "sBswap64") orelse
        (S =:= "sCtz") orelse
        (S =:= "sClz") orelse
        (S =:= "sPopcnt") orelse
        (S =:= "sPopcntSwar") orelse
        (S =:= "sFence") orelse
        (S =:= "sIsaWord") orelse
        (S =:= "sIsaVoid") orelse
        (S =:= "sIsaPair") orelse
        (S =:= "sIsaQuad") orelse
        (S =:= "valFits") orelse
        (S =:= "checkBytes") orelse
        (S =:= "popcnt8Nat")).

%% Tail-recursively validates ASCII identifier characters in one Lean segment.
% local
% -spec xal_as_valid_seg_chars_p(string(), integer(), integer()) -> boolean().
xal_as_valid_seg_chars_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 65) andalso (C =< 90)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                ((C >= 48) andalso (C =< 57)) orelse
                (C =:= 95)) of
                true -> xal_as_valid_seg_chars_p(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Validates a single non-dotted Lean 4 identifier segment, rejecting empty strings and Lean keywords.
% -spec xal_as_valid_lean_seg_p(string()) -> boolean().
xal_as_valid_lean_seg_p(S) ->
    N = al_len(S),
    case (N =:= 0) of
        true -> nil;
        false ->
            C0 = al_at(S, 0),
            case (((C0 >= 65) andalso (C0 =< 90)) orelse ((C0 >= 97) andalso (C0 =< 122)) orelse (C0 =:= 95)) of
                true ->
                    case al_truthy(xal_as_valid_seg_chars_p(S, 1, N)) of
                        true ->
                            (not al_truthy(xal_as_lean_keyword_p(S)));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Tail-recursively validates every dot-separated segment of a Lean module or namespace name.
% local
% -spec xal_as_valid_mod_segs_p(string(), integer(), integer(), integer()) -> boolean().
xal_as_valid_mod_segs_p(S, Start, I, N) ->
    case (I >= N) of
        true -> xal_as_valid_lean_seg_p(al_sub(S, Start, N));
        false -> case (al_at(S, I) =:= 46) of
            true -> case al_truthy(xal_as_valid_lean_seg_p(al_sub(S, Start, I))) of
                true ->
                    xal_as_valid_mod_segs_p(S, al_wrap((I + 1)), al_wrap((I + 1)), N);
                false -> nil
            end;
            false -> xal_as_valid_mod_segs_p(S, Start, al_wrap((I + 1)), N)
        end
    end.

%% Validates a Lean 4 module or namespace identifier (dot-separated non-keyword segments).
% -spec xal_as_valid_lean_mod_p(string()) -> boolean().
xal_as_valid_lean_mod_p(S) ->
    case (al_len(S) =:= 0) of
        true -> nil;
        false -> xal_as_valid_mod_segs_p(S, 0, 0, al_len(S))
    end.

%% Maps an Alien-S leaf or struct name to its readable Lean def identifier (`-` -> `_`), failing on invalid chars or keywords.
% local
% -spec xal_as_def_ident_loop(string(), integer(), integer(), list(string())) -> xal_respair().
xal_as_def_ident_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> al_cons(true, bytes_concat(lists:reverse(Acc)));
        false ->
            C = al_at(S, I),
            case (((C >= 65) andalso (C =< 90)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                ((C >= 48) andalso (C =< 57)) orelse
                (C =:= 95)) of
                true -> xal_as_def_ident_loop(S, al_wrap((I + 1)), N, al_cons(al_sub(S, I, al_wrap((I + 1))), Acc));
                false -> case (C =:= 45) of
                    true -> xal_as_def_ident_loop(S, al_wrap((I + 1)), N, al_cons("_", Acc));
                    false -> al_cons(nil, ("Alien-S: unsupported character in Lean def name " ++ S))
                end
            end
    end.

%% Validates and converts a top-level leaf or struct name into a safe, readable Lean 4 definition identifier.
% -spec xal_as_lean_def_ident(string()) -> xal_respair().
xal_as_lean_def_ident(Raw) ->
    case (al_len(Raw) =:= 0) of
        true -> al_cons(nil, "Alien-S: empty definition name");
        false ->
            C0 = al_at(Raw, 0),
            case (not (((C0 >= 65) andalso (C0 =< 90)) orelse ((C0 >= 97) andalso (C0 =< 122)) orelse (C0 =:= 95))) of
                true -> al_cons(nil, ("Alien-S: Lean def name must start with ASCII letter or underscore: " ++ Raw));
                false ->
                    xal_let_ok(
                        (id(xal_as_def_ident_loop(Raw, 0, al_len(Raw), nil)))(),
                        case al_truthy(xal_as_lean_keyword_p(id)) of
                            true -> al_cons(nil, ("Alien-S: definition name collides with Lean keyword or core type: " ++ id));
                            false -> case al_truthy(xal_as_prelude_symbol_p(id)) of
                                true -> al_cons(nil, ("Alien-S: definition name collides with AlienSModel prelude symbol: " ++ id));
                                false -> al_cons(true, id)
                            end
                        end
                    )
            end
    end.

%% Returns true when a symbol string starts with prefix `pfx`.
% local
% -spec xal_as_pfx_p(string(), string()) -> boolean().
xal_as_pfx_p(S, Pfx) ->
    xal_str_starts_with_p(S, Pfx).

%% Validates a Typed Alien-S identifier symbol (non-empty, not nil/t, not xa-s-*, valid UTF-8).
% -spec xal_as_valid_name(any()) -> xal_respair().
xal_as_valid_name(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
        true ->
            S = al_str(X),
            case (al_len(S) =:= 0) of
                true -> al_cons(nil, "Alien-S: empty identifier");
                false -> case (not al_truthy(xal_utf8_valid_p(S, 0, al_len(S)))) of
                    true -> al_cons(nil, ("Alien-S: non-UTF-8 identifier " ++ S));
                    false -> case al_truthy(xal_as_pfx_p(S, "xa-s-")) of
                        true -> al_cons(nil, "Alien-S: names beginning with xa-s- are reserved");
                        false -> al_cons(true, S)
                    end
                end
            end;
        false -> al_cons(nil, "Alien-S: expected an identifier")
    end.

%% Validates a module-mode leaf name, rejecting reserved runtime and assembler prefixes.
% local
% -spec xal_as_check_leaf_name(any(), boolean()) -> xal_respair().
xal_as_check_leaf_name(X, StandaloneP) ->
    xal_let_ok(
        (nm(xal_as_valid_name(X)))(),
        case ((not al_truthy(StandaloneP)) andalso
            (al_truthy(xal_as_pfx_p(nm, "rt_")) orelse
                al_truthy(xal_as_pfx_p(nm, "_")) orelse
                al_truthy(xal_as_pfx_p(nm, "xa_")) orelse
                al_truthy(xal_as_pfx_p(nm, "m4b_")) orelse
                al_truthy(xal_as_pfx_p(nm, "acr_")) orelse
                al_truthy(xal_as_pfx_p(nm, "xfn_")) orelse
                al_truthy(xal_as_pfx_p(nm, "alien_")) orelse
                (nm =:= "main"))) of
            true -> al_cons(nil, ("Alien-S: reserved leaf name " ++ nm));
            false -> al_cons(true, nm)
        end
    ).

%% Returns the ASCII-uppercased version of string `s`.
% -spec xal_as_ascii_upper(string()) -> string().
xal_as_ascii_upper(S) ->
    bytes_ascii_upcase(S).

%% Looks up an allowlisted AArch64 system register (exact 27-sysreg table), returning `(canon . access)` or nil.
% -spec xal_as_sysreg_info(string()) -> {string(), string()} | nil.
xal_as_sysreg_info(Name) ->
    U = xal_as_ascii_upper(Name),
    case ((U =:= "CNTVCT_EL0") orelse
        (U =:= "CNTFRQ_EL0") orelse
        (U =:= "MPIDR_EL1") orelse
        (U =:= "ID_AA64ISAR0_EL1") orelse
        (U =:= "RNDR") orelse
        (U =:= "RNDRRS") orelse
        (U =:= "ICC_IAR0_EL1") orelse
        (U =:= "ICC_HPPIR0_EL1") orelse
        (U =:= "ICC_RPR_EL1") orelse
        (U =:= "ICC_IAR1_EL1") orelse
        (U =:= "ICC_HPPIR1_EL1")) of
        true -> al_cons(U, "ro");
        false -> case ((U =:= "ICC_EOIR0_EL1") orelse
            (U =:= "ICC_DIR_EL1") orelse
            (U =:= "ICC_SGI1R_EL1") orelse
            (U =:= "ICC_ASGI1R_EL1") orelse
            (U =:= "ICC_SGI0R_EL1") orelse
            (U =:= "ICC_EOIR1_EL1")) of
            true -> al_cons(U, "wo");
            false -> case ((U =:= "CNTV_CTL_EL0") orelse
                (U =:= "CNTV_CVAL_EL0") orelse
                (U =:= "CNTV_TVAL_EL0") orelse
                (U =:= "ICC_PMR_EL1") orelse
                (U =:= "ICC_BPR0_EL1") orelse
                (U =:= "ICC_BPR1_EL1") orelse
                (U =:= "ICC_CTLR_EL1") orelse
                (U =:= "ICC_SRE_EL1") orelse
                (U =:= "ICC_IGRPEN0_EL1") orelse
                (U =:= "ICC_IGRPEN1_EL1")) of
                true -> al_cons(U, "rw");
                false -> nil
            end
        end
    end.

%% Returns `(arch kind nargs ndsts v1-excl-p)` for a Typed Alien-S ISA intrinsic symbol, or nil if not an ISA op.
% -spec xal_as_isa_info(atom()) -> list(any()) | nil.
xal_as_isa_info(Op) ->
    case ((Op =:= 'x64-in8') orelse
        (Op =:= 'x64-in16') orelse
        (Op =:= 'x64-in32') orelse
        (Op =:= 'x64-rdmsr')) of
        true -> ["x86-64", expr, 1, 1, nil];
        false -> case (Op =:= 'x64-rdtsc') of
            true -> ["x86-64", expr, 0, 1, nil];
            false -> case ((Op =:= 'x64-out8!') orelse
                (Op =:= 'x64-out16!') orelse
                (Op =:= 'x64-out32!') orelse
                (Op =:= 'x64-wrmsr!')) of
                true -> ["x86-64", stmt, 2, 0, nil];
                false -> case (Op =:= 'x64-hlt') of
                    true -> ["x86-64", stmt, 0, 0, true];
                    false -> case (Op =:= 'x64-cpuid') of
                        true -> ["x86-64", mv, 2, 4, nil];
                        false -> case ((Op =:= 'x64-rdrand') orelse (Op =:= 'x64-rdseed')) of
                            true -> ["x86-64", mv, 0, 2, nil];
                            false -> case (Op =:= 'a64-mrs') of
                                true -> ["aarch64", expr, 1, 1, nil];
                                false -> case (Op =:= 'a64-msr!') of
                                    true -> ["aarch64", stmt, 2, 0, nil];
                                    false -> case ((Op =:= 'a64-rndr') orelse (Op =:= 'a64-rndrrs')) of
                                        true -> ["aarch64", mv, 0, 2, nil];
                                        false -> case ((Op =:= 'a64-hvc0') orelse (Op =:= 'a64-smc0')) of
                                            true -> ["aarch64", mv, 4, 4, true];
                                            false -> case (Op =:= 'a64-wfi') of
                                                true -> ["aarch64", stmt, 0, 0, true];
                                                false -> case (Op =:= 'a64-dc-ivac') of
                                                    true -> ["aarch64", stmt, 1, 0, true];
                                                    false -> case ((Op =:= 'a64-dc-cvac') orelse (Op =:= 'a64-dc-civac') orelse (Op =:= 'a64-ic-ivau')) of
                                                        true -> ["aarch64", stmt, 1, 0, nil];
                                                        false -> case ((Op =:= 'a64-dsb-sy') orelse
                                                            (Op =:= 'a64-dsb-ish') orelse
                                                            (Op =:= 'a64-dsb-ishst') orelse
                                                            (Op =:= 'a64-isb')) of
                                                            true -> ["aarch64", stmt, 0, 0, nil];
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

%% Single mode-dependent predicate deciding whether op steps IoEnv and threads oracle/IoEnv into callers.
% -spec xal_as_io_active_p(atom(), string(), string() | nil) -> boolean().
xal_as_io_active_p(Op, MmioModel, IsaOracle) ->
    case ((Op =:= 'mmio-load-u8') orelse
        (Op =:= 'mmio-load-u16') orelse
        (Op =:= 'mmio-load-u32') orelse
        (Op =:= 'mmio-load-u64') orelse
        (Op =:= 'mmio-put-u8!') orelse
        (Op =:= 'mmio-put-u16!') orelse
        (Op =:= 'mmio-put-u32!') orelse
        (Op =:= 'mmio-put-u64!')) of
        true -> (MmioModel =:= "trace");
        false -> case ((Op =:= 'fence-acq') orelse (Op =:= 'fence-rel') orelse (Op =:= 'fence-seq')) of
            true -> ((MmioModel =:= "trace") orelse (not (IsaOracle =:= nil orelse IsaOracle =:= [])));
            false -> case (not al_null(xal_as_isa_info(Op))) of
                true -> (not (IsaOracle =:= nil orelse IsaOracle =:= []));
                false -> nil
            end
        end
    end.

%% Indexes all top-level def/def- forms in a source file into `(def-map . dup-set)`.
% local
% -spec xal_as_index_top_defs(list(any()), #{string() => any()}, #{string() => boolean()}) -> {#{string() => any()}, #{string() => boolean()}}.
xal_as_index_top_defs(Forms, Dmap, Dups) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Dmap, Dups);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                (xal_proper_list_len(F) >= 3) andalso
                ((al_car(F) =:= def) orelse (al_car(F) =:= 'def-')) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    Nm = al_str(al_nth(1, F)),
                    case maps:is_key(Nm, Dmap) of
                        true -> xal_as_index_top_defs(al_cdr(Forms), Dmap, al_put(Dups, Nm, true));
                        false -> xal_as_index_top_defs(al_cdr(Forms), al_put(Dmap, Nm, F), Dups)
                    end;
                false -> xal_as_index_top_defs(al_cdr(Forms), Dmap, Dups)
            end
    end.

%% Expands the closed syntactic argument list of `(append (<d1>) (<d2>) ...)` with depth and total-form caps.
% local
% -spec xal_as_expand_qdef_append(list(any()), #{string() => any()}, #{string() => boolean()}, boolean(), integer(), #{string() => boolean()}, integer(), list(any())) -> xal_respair().
xal_as_expand_qdef_append(Args, Dmap, Dups, StandaloneP, Depth, Vis, Rem, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true | al_cons(lists:reverse(Acc), Rem)];
        false ->
            A = al_car(Args),
            case (not ((is_list(A) andalso A =/= []) andalso
                al_truthy(xal_proper_list_p(A)) andalso
                (xal_proper_list_len(A) =:= 1) andalso
                is_atom(al_car(A)))) of
                true -> al_cons(nil, "quoted-def: append arguments must be 0-arg same-file quoted-def calls (<name>)");
                false ->
                    xal_let_ok(
                        (sub(xal_as_expand_one_qdef(al_str(al_car(A)), Dmap, Dups, StandaloneP, al_wrap((Depth + 1)), Vis, Rem)))(),
                        xal_as_expand_qdef_append(
                            al_cdr(Args),
                            Dmap,
                            Dups,
                            StandaloneP,
                            Depth,
                            Vis,
                            al_cdr(sub),
                            xal_rev_append(lists:reverse(al_car(sub)), Acc)
                        )
                    )
            end
    end.

%% Expands one named 0-arg quoted-def enforcing strict depth < 16 and total expanded form budget <= 4096.
% local
% -spec xal_as_expand_one_qdef(string(), #{string() => any()}, #{string() => boolean()}, boolean(), integer(), #{string() => boolean()}, integer()) -> xal_respair().
xal_as_expand_one_qdef(Qname, Dmap, Dups, StandaloneP, Depth, Vis, Rem) ->
    case (Depth >= 16) of
        true -> al_cons(nil, ("quoted-def: expansion depth reaches limit 16 at " ++ Qname));
        false -> case maps:is_key(Qname, Vis) of
            true -> al_cons(nil, ("quoted-def: cycle detected involving " ++ Qname));
            false -> case maps:is_key(Qname, Dups) of
                true -> al_cons(nil, ("quoted-def: duplicate definition in source file: " ++ Qname));
                false -> case (not maps:is_key(Qname, Dmap)) of
                    true -> al_cons(nil, ("quoted-def: definition not found: " ++ Qname));
                    false -> F = maps:get(Qname, Dmap, nil),
                    case (not ((xal_proper_list_len(F) =:= 4) andalso al_null(al_nth(2, F)))) of
                        true -> al_cons(nil, ("quoted-def: expected 0-arg (def " ++ Qname ++ " () <body>)"));
                        false ->
                            Body = al_nth(3, F),
                            Vis1 = al_put(Vis, Qname, true),
                            case ((is_list(Body) andalso Body =/= []) andalso
                                al_truthy(xal_proper_list_p(Body)) andalso
                                (xal_proper_list_len(Body) =:= 2) andalso
                                (al_car(Body) =:= quote) andalso
                                al_truthy(xal_proper_list_p(al_nth(1, Body)))) of
                                true -> Xs = al_nth(1, Body),
                                Cnt = xal_proper_list_len(Xs),
                                case (Cnt > Rem) of
                                    true -> al_cons(nil, "quoted-def: total expanded forms exceed 4096 limit");
                                    false -> [true | al_cons(Xs, al_wrap((Rem - Cnt)))]
                                end;
                                false -> case ((is_list(Body) andalso Body =/= []) andalso
                                    al_truthy(xal_proper_list_p(Body)) andalso
                                    (xal_proper_list_len(Body) >= 2) andalso
                                    (al_car(Body) =:= append)) of
                                    true -> xal_as_expand_qdef_append(al_cdr(Body), Dmap, Dups, StandaloneP, Depth, Vis1, Rem, nil);
                                    false -> case (al_truthy(StandaloneP) andalso
                                        (is_list(Body) andalso Body =/= []) andalso
                                        al_truthy(xal_proper_list_p(Body)) andalso
                                        (xal_proper_list_len(Body) =:= 2) andalso
                                        (al_car(Body) =:= 'xa-air-rt-s-expand') andalso
                                        al_pairp(al_nth(1, Body)) andalso
                                        al_truthy(xal_proper_list_p(al_nth(1, Body))) andalso
                                        (xal_proper_list_len(al_nth(1, Body)) =:= 2) andalso
                                        (al_car(al_nth(1, Body)) =:= quote) andalso
                                        al_pairp(al_nth(1, al_nth(1, Body))) andalso
                                        al_truthy(xal_proper_list_p(al_nth(1, al_nth(1, Body)))) andalso
                                        (al_car(al_nth(1, al_nth(1, Body))) =:= def)) of
                                        true -> case (Rem < 1) of
                                            true -> al_cons(nil, "quoted-def: total expanded forms exceed 4096 limit");
                                            false -> [true | al_cons([al_nth(1, al_nth(1, Body))], al_wrap((Rem - 1)))]
                                        end;
                                        false -> al_cons(nil, ("quoted-def: unsupported dynamic or non-closed body in " ++ Qname))
                                    end
                                end
                            end
                    end
                end
            end
        end
    end.

%% Extracts Typed Alien-S forms in exact CLI order from named quoted-defs in one parsed file.
% -spec xal_as_extract_quoted_defs(list(any()), list(string()), boolean()) -> xal_respair().
xal_as_extract_quoted_defs(Forms, Qnames, StandaloneP) ->
    Idx = xal_as_index_top_defs(Forms, #{}, #{}),
    Dmap = al_car(Idx),
    Dups = al_cdr(Idx),
    xal_as_extract_qdefs_loop(Qnames, Dmap, Dups, StandaloneP, 4096, nil).

%% Tail-recursively extracts and concatenates each requested quoted-def name in order under a shared 4096-form cap.
% local
% -spec xal_as_extract_qdefs_loop(list(string()), #{string() => any()}, #{string() => boolean()}, boolean(), integer(), list(any())) -> xal_respair().
xal_as_extract_qdefs_loop(Qnames, Dmap, Dups, StandaloneP, Rem, Acc) ->
    case (Qnames =:= nil orelse Qnames =:= []) of
        true -> al_cons(true, lists:reverse(Acc));
        false ->
            xal_let_ok(
                (res(xal_as_expand_one_qdef(al_car(Qnames), Dmap, Dups, StandaloneP, 0, #{}, Rem)))(),
                xal_as_extract_qdefs_loop(
                    al_cdr(Qnames),
                    Dmap,
                    Dups,
                    StandaloneP,
                    al_cdr(res),
                    xal_rev_append(lists:reverse(al_car(res)), Acc)
                )
            )
    end.

%% Returns byte width of a struct-layout field type or an error diagnostic.
% local
% -spec xal_as_field_width(any()) -> xal_respair().
xal_as_field_width(Ty) ->
    case (Ty =:= u8) of
        true -> al_cons(true, 1);
        false -> case (Ty =:= u16) of
            true -> al_cons(true, 2);
            false -> case (Ty =:= u32) of
                true -> al_cons(true, 4);
                false -> case ((Ty =:= u64) orelse (Ty =:= i64)) of
                    true -> al_cons(true, 8);
                    false -> al_cons(nil, "Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")
                end
            end
        end
    end.

%% Rounds non-negative byte offset up to the next multiple of alignment `a`.
% local
% -spec xal_as_align_up(integer(), integer()) -> integer().
xal_as_align_up(Off, A) ->
    R = al_mod(Off, A),
    case (R =:= 0) of
        true -> Off;
        false -> al_wrap((Off + al_wrap((A - R))))
    end.

%% Parses struct-layout fields into `(vec total-size max-align fields-list fields-map)`.
% local
% -spec xal_as_parse_fields(list(any()), boolean(), integer(), integer(), list(list()), #{string() => list()}) -> xal_respair().
xal_as_parse_fields(Fs, PackedP, Off, Maxa, Flist, Fmap) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            Tot = case al_truthy(PackedP) of
                true -> Off;
                false -> xal_as_align_up(Off, Maxa)
            end,
            case (Tot > 65536) of
                true -> al_cons(nil, "Alien-S: struct-layout exceeds 65536-byte limit");
                false -> al_cons(true, al_vec([Tot, Maxa, lists:reverse(Flist), Fmap]))
            end;
        false ->
            F = al_car(Fs),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                (xal_proper_list_len(F) =:= 2))) of
                true -> al_cons(nil, "Alien-S: expected (field type) in struct-layout");
                false ->
                    xal_let_ok(
                        (fnm(xal_as_valid_name(al_car(F))))(w(xal_as_field_width(al_nth(1, F)))),
                        case maps:is_key(fnm, Fmap) of
                            true -> al_cons(nil, ("Alien-S: duplicate struct field " ++ fnm));
                            false ->
                                Fa = case al_truthy(PackedP) of
                                    true -> 1;
                                    false -> w
                                end,
                                Aoff = xal_as_align_up(Off, Fa),
                                Nmaxa = case (Fa > Maxa) of
                                    true -> Fa;
                                    false -> Maxa
                                end,
                                Frec = al_vec([fnm, Aoff, w, al_nth(1, F)]),
                                xal_as_parse_fields(
                                    al_cdr(Fs),
                                    PackedP,
                                    al_wrap((Aoff + w)),
                                    Nmaxa,
                                    al_cons(Frec, Flist),
                                    al_put(Fmap, fnm, Frec)
                                )
                        end
                    )
            end
    end.

%% Parses one `(struct-layout [:packed] Name (field ty) ...)` form.
% local
% -spec xal_as_parse_struct(list(any()), #{string() => list()}) -> xal_respair().
xal_as_parse_struct(Form, Smap) ->
    Rest = al_cdr(Form),
    PackedP = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= ":packed")),
    After = case al_truthy(PackedP) of
        true -> al_cdr(Rest);
        false -> Rest
    end,
    case (not ((is_list(After) andalso After =/= []) andalso al_pairp(al_cdr(After)))) of
        true -> al_cons(nil, "Alien-S: expected (struct-layout [:packed] Name (field ty) ...)");
        false ->
            xal_let_ok(
                (snm(xal_as_valid_name(al_car(After))))(),
                case maps:is_key(snm, Smap) of
                    true -> al_cons(nil, ("Alien-S: duplicate struct-layout " ++ snm));
                    false ->
                        xal_let_ok(
                            (desc(xal_as_parse_fields(al_cdr(After), PackedP, 0, 1, nil, #{})))(),
                            al_cons(true, al_vec([snm, al_at(desc, 0), al_at(desc, 1), PackedP, al_at(desc, 2), al_at(desc, 3)]))
                        )
                end
            )
    end.

%% Parses a leaf parameter list, validating types, duplicates, and the module-mode 6-word ABI cap.
% local
% -spec xal_as_parse_params(list(any()), boolean(), #{string() => boolean()}, integer(), list(list())) -> xal_respair().
xal_as_parse_params(Ps, StandaloneP, Seen, Nwords, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case ((not al_truthy(StandaloneP)) andalso (Nwords > 6)) of
                true -> al_cons(nil, "Alien-S: leaf exceeds 6 flattened ABI parameter words");
                false -> al_cons(true, lists:reverse(Acc))
            end;
        false ->
            P = al_car(Ps),
            case (not ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_proper_list_p(P)) andalso
                (xal_proper_list_len(P) =:= 2))) of
                true -> al_cons(nil, "Alien-S: expected (name type) parameter");
                false ->
                    xal_let_ok(
                        (nm(xal_as_valid_name(al_car(P))))(),
                        case maps:is_key(nm, Seen) of
                            true -> al_cons(nil, ("Alien-S: duplicate parameter " ++ nm));
                            false ->
                                Ty = al_nth(1, P),
                                case (Ty =:= i64) of
                                    true -> xal_as_parse_params(
                                        al_cdr(Ps),
                                        StandaloneP,
                                        al_put(Seen, nm, true),
                                        al_wrap((Nwords + 1)),
                                        al_cons(al_vec([nm, i64]), Acc)
                                    );
                                    false -> case (Ty =:= [slice, u8]) of
                                        true -> xal_as_parse_params(
                                            al_cdr(Ps),
                                            StandaloneP,
                                            al_put(Seen, nm, true),
                                            al_wrap((Nwords + 2)),
                                            al_cons(al_vec([nm, 'slice-ro']), Acc)
                                        );
                                        false -> case (Ty =:= [slice, u8, mut]) of
                                            true -> xal_as_parse_params(
                                                al_cdr(Ps),
                                                StandaloneP,
                                                al_put(Seen, nm, true),
                                                al_wrap((Nwords + 2)),
                                                al_cons(al_vec([nm, 'slice-mut']), Acc)
                                            );
                                            false -> al_cons(nil, "Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
                                        end
                                    end
                                end
                        end
                    )
            end
    end.

%% Validates optional `(attrs ...)` clause (only `isr` supported) immediately after `-> i64`.
% local
% -spec xal_as_check_attrs(list(any()), boolean()) -> xal_respair().
xal_as_check_attrs(As, IsrP) ->
    case (As =:= nil orelse As =:= []) of
        true -> al_cons(true, IsrP);
        false -> case (al_car(As) =:= isr) of
            true -> xal_as_check_attrs(al_cdr(As), true);
            false -> al_cons(nil, ("Alien-S: unsupported leaf attribute " ++ format_sexp(al_car(As))))
        end
    end.

%% Parses optional `(attrs isr)` and returns `(cons isr-p body-stmts)` requiring at least one statement.
% local
% -spec xal_as_parse_attrs(list(any())) -> xal_respair().
xal_as_parse_attrs(Tail) ->
    case ((is_list(Tail) andalso Tail =/= []) andalso
        al_pairp(al_car(Tail)) andalso
        al_truthy(xal_proper_list_p(al_car(Tail))) andalso
        (al_car(al_car(Tail)) =:= attrs)) of
        true -> Body = al_cdr(Tail),
        case (Body =:= nil orelse Body =:= []) of
            true -> al_cons(nil, "Alien-S: missing body statements after (attrs ...)");
            false ->
                xal_let_ok(
                    (isr_p(xal_as_check_attrs(al_cdr(al_car(Tail)), nil)))(),
                    [true | al_cons('isr-p', Body)]
                )
        end;
        false -> case (Tail =:= nil orelse Tail =:= []) of
            true -> al_cons(nil, "Alien-S: missing body statements in leaf");
            false -> [true | al_cons(nil, Tail)]
        end
    end.

%% Registers emitted struct constant names (`<S>_sizeof`, `<S>_off_<f>`) in `lean-seen`, failing closed on collision.
% local
% -spec xal_as_reserve_struct_defs(list(), #{string() => boolean()}) -> xal_respair().
xal_as_reserve_struct_defs(Srec, LeanSeen) ->
    xal_let_ok(
        (sid(xal_as_lean_def_ident(al_at(Srec, 0))))(),
        begin
            Sznm = (sid ++ "_sizeof"),
            case maps:is_key(Sznm, LeanSeen) of
                true -> al_cons(nil, ("Alien-S: emitted Lean definition collision on " ++ Sznm));
                false -> xal_as_reserve_field_defs(sid, al_at(Srec, 4), al_put(LeanSeen, Sznm, true))
            end
        end
    ).

%% Registers emitted `<S>_off_<field>` constant names in `lean-seen`, failing closed on collision.
% local
% -spec xal_as_reserve_field_defs(string(), list(list()), #{string() => boolean()}) -> xal_respair().
xal_as_reserve_field_defs(Sid, Flist, LeanSeen) ->
    case (Flist =:= nil orelse Flist =:= []) of
        true -> al_cons(true, LeanSeen);
        false ->
            xal_let_ok(
                (fid(xal_as_lean_def_ident(al_at(al_car(Flist), 0))))(),
                begin
                    Onm = (Sid ++ "_off_" ++ fid),
                    case maps:is_key(Onm, LeanSeen) of
                        true -> al_cons(nil, ("Alien-S: emitted Lean definition collision on " ++ Onm));
                        false -> xal_as_reserve_field_defs(Sid, al_cdr(Flist), al_put(LeanSeen, Onm, true))
                    end
                end
            )
    end.

%% Scans module forms into `(vec structs-list structs-map raw-leaves-list raw-leaves-map)`, checking Lean def collisions.
% local
% -spec xal_as_scan_forms(list(any()), boolean(), list(list()), #{string() => list()}, list(list()), #{string() => list()}, #{string() => boolean()}) -> xal_respair().
xal_as_scan_forms(Forms, StandaloneP, Slist, Smap, Llist, Lmap, LeanSeen) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Slist), Smap, lists:reverse(Llist), Lmap]));
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso
                al_truthy(xal_proper_list_p(F)) andalso
                al_pairp(al_cdr(F)))) of
                true -> al_cons(nil, "Alien-S: expected (struct-layout ...) or (def ...) form");
                false -> case (al_car(F) =:= 'struct-layout') of
                    true -> case al_truthy(StandaloneP) of
                        true -> al_cons(nil, "Alien-S: struct-layout is not allowed in --standalone-leaves mode");
                        false ->
                            xal_let_ok(
                                (srec(xal_as_parse_struct(F, Smap)))(lseen1(xal_as_reserve_struct_defs(srec, LeanSeen))),
                                xal_as_scan_forms(
                                    al_cdr(Forms),
                                    StandaloneP,
                                    al_cons(srec, Slist),
                                    al_put(Smap, al_at(srec, 0), srec),
                                    Llist,
                                    Lmap,
                                    lseen1
                                )
                            )
                    end;
                    false -> case ((al_car(F) =:= def) andalso
                        (xal_proper_list_len(F) >= 6) andalso
                        al_truthy(xal_proper_list_p(al_nth(2, F))) andalso
                        (al_nth(3, F) =:= '->') andalso
                        (al_nth(4, F) =:= i64)) of
                        true -> xal_let_ok(
                            (nm(xal_as_check_leaf_name(al_nth(1, F), StandaloneP)))(lid(xal_as_lean_def_ident(nm))),
                            case maps:is_key(nm, Lmap) of
                                true -> al_cons(nil, ("Alien-S: duplicate leaf def " ++ nm));
                                false -> case maps:is_key(lid, LeanSeen) of
                                    true -> al_cons(nil, ("Alien-S: emitted Lean definition collision on " ++ lid));
                                    false -> xal_let_ok(
                                        (params(xal_as_parse_params(al_nth(2, F), StandaloneP, #{}, 0, nil)))(ab(xal_as_parse_attrs(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))))),
                                        begin
                                            Lrec = al_vec([nm, params, al_car(ab), al_cdr(ab)]),
                                            xal_as_scan_forms(
                                                al_cdr(Forms),
                                                StandaloneP,
                                                Slist,
                                                Smap,
                                                al_cons(Lrec, Llist),
                                                al_put(Lmap, nm, Lrec),
                                                al_put(LeanSeen, lid, true)
                                            )
                                        end
                                    )
                                end
                            end
                        );
                        false -> al_cons(nil, "Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...)")
                    end
                end
            end
    end.

%% Pushes let/let* initializer expressions onto a dependency-collection worklist.
% local
% -spec xal_as_push_let_inits(any(), list(any())) -> list(any()).
xal_as_push_let_inits(Bs, Stk) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bs),
            xal_as_push_let_inits(
                al_cdr(Bs),
                case ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xal_proper_list_p(B)) andalso
                    (xal_proper_list_len(B) =:= 3)) of
                    true -> al_cons(al_nth(2, B), Stk);
                    false -> Stk
                end
            )
    end.

%% Collects `(callees . structs)` referenced by a leaf body worklist for DAG sorting and --roots shaking.
% local
% -spec xal_as_collect_refs(list(any()), #{string() => boolean()}, list(string()), #{string() => boolean()}) -> {list(string()), #{string() => boolean()}}.
xal_as_collect_refs(Stk, Cset, Clist, Sset) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(lists:reverse(Clist), Sset);
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(X) andalso X =/= []) andalso al_truthy(xal_proper_list_p(X)))) of
                true -> xal_as_collect_refs(Rest, Cset, Clist, Sset);
                false ->
                    Op = al_car(X),
                    Args = al_cdr(X),
                    case (((Op =:= 'let') orelse (Op =:= 'let*')) andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xal_as_collect_refs(
                            xal_as_push_let_inits(al_car(Args), xal_append_fast(al_cdr(Args), Rest)),
                            Cset,
                            Clist,
                            Sset
                        );
                        false -> case ((Op =:= 'let-mv') andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xal_as_collect_refs(xal_append_fast(al_cdr(Args), Rest), Cset, Clist, Sset);
                            false -> case ((Op =:= 'call-leaf') andalso (is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                true -> Cnm = al_str(al_car(Args)),
                                Ncset = al_put(Cset, Cnm, true),
                                Nclist = case maps:is_key(Cnm, Cset) of
                                    true -> Clist;
                                    false -> al_cons(Cnm, Clist)
                                end,
                                xal_as_collect_refs(xal_append_fast(al_cdr(Args), Rest), Ncset, Nclist, Sset);
                                false -> case (((Op =:= sizeof) orelse
                                        (Op =:= offsetof) orelse
                                        (Op =:= 'field-get') orelse
                                        (Op =:= 'field-put!')) andalso
                                    (is_list(Args) andalso Args =/= []) andalso
                                    is_atom(al_car(Args))) of
                                    true -> Snm = al_str(al_car(Args)),
                                    xal_as_collect_refs(xal_append_fast(al_cdr(Args), Rest), Cset, Clist, al_put(Sset, Snm, true));
                                    false -> xal_as_collect_refs(xal_append_fast(Args, Rest), Cset, Clist, Sset)
                                end
                            end
                        end
                    end
            end
    end.

%% Depth-first topological sort of the call-leaf DAG (callees before callers), rejecting cycles and unknown callees.
% local
% -spec xal_as_topo_dfs(list({atom(), string()}), #{string() => list(string())}, #{string() => list()}, #{string() => atom()}, list(string())) -> xal_respair().
xal_as_topo_dfs(Stk, Edges, Lmap, Marks, Order) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> [true | al_cons(Marks, Order)];
        false ->
            Top = al_car(Stk),
            Kind = al_car(Top),
            Nm = al_cdr(Top),
            Mk = al_map_get_or(Marks, Nm, nil),
            case (Kind =:= done) of
                true -> xal_as_topo_dfs(al_cdr(Stk), Edges, Lmap, al_put(Marks, Nm, black), al_cons(Nm, Order));
                false -> case (Mk =:= gray) of
                    true -> al_cons(nil, ("Alien-S: recursive call-leaf cycle involving " ++ Nm));
                    false -> case (Mk =:= black) of
                        true -> xal_as_topo_dfs(al_cdr(Stk), Edges, Lmap, Marks, Order);
                        false -> case (not maps:is_key(Nm, Lmap)) of
                            true -> al_cons(nil, ("Alien-S: unknown call-leaf callee " ++ Nm));
                            false -> Cs = al_map_get_or(Edges, Nm, nil),
                            xal_as_topo_dfs(
                                xal_as_push_visits(Cs, al_cons(al_cons(done, Nm), al_cdr(Stk))),
                                Edges,
                                Lmap,
                                al_put(Marks, Nm, gray),
                                Order
                            )
                        end
                    end
                end
            end
    end.

%% Pushes `(cons 'visit callee)` entries in reverse so left-to-right callee order is preserved.
% local
% -spec xal_as_push_visits(list(string()), list({atom(), string()})) -> list({atom(), string()}).
xal_as_push_visits(Cs, Stk) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Stk;
        false -> xal_as_push_visits(al_cdr(Cs), al_cons(al_cons(visit, al_car(Cs)), Stk))
    end.

%% Runs topological DFS over all requested root names (or all module leaves), returning callees-first order.
% local
% -spec xal_as_topo_order(list(string()), #{string() => list(string())}, #{string() => list()}, #{string() => atom()}, list(string())) -> xal_respair().
xal_as_topo_order(Roots, Edges, Lmap, Marks, Order) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> al_cons(true, lists:reverse(Order));
        false ->
            R = al_car(Roots),
            case (not maps:is_key(R, Lmap)) of
                true -> al_cons(nil, ("Alien-S: unknown --roots leaf " ++ R));
                false ->
                    xal_let_ok(
                        (res(xal_as_topo_dfs([al_cons(visit, R)], Edges, Lmap, Marks, Order)))(),
                        xal_as_topo_order(al_cdr(Roots), Edges, Lmap, al_car(res), al_cdr(res))
                    )
            end
    end.

%% Builds `(edges . struct-refs)` maps for all scanned raw leaves.
% local
% -spec xal_as_build_dep_maps(list(list()), #{string() => list(string())}, #{string() => #{string() => boolean()}}) -> {#{string() => list(string())}, #{string() => #{string() => boolean()}}}.
xal_as_build_dep_maps(Llist, Edges, Srefs) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> al_cons(Edges, Srefs);
        false ->
            L = al_car(Llist),
            Nm = al_at(L, 0),
            Refs = xal_as_collect_refs(al_at(L, 3), #{}, nil, #{}),
            xal_as_build_dep_maps(
                al_cdr(Llist),
                al_put(Edges, Nm, al_car(Refs)),
                al_put(Srefs, Nm, al_cdr(Refs))
            )
    end.

%% Collects the union of struct names referenced by the retained leaf list.
% local
% -spec xal_as_union_struct_refs(list(string()), #{string() => #{string() => boolean()}}, #{string() => boolean()}) -> #{string() => boolean()}.
xal_as_union_struct_refs(Names, Srefs, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            xal_as_union_struct_refs(
                al_cdr(Names),
                Srefs,
                xal_as_merge_bool_map(maps:keys(al_map_get_or(Srefs, al_car(Names), #{})), Acc)
            )
    end.

%% Inserts every key in `ks` into boolean set `acc`.
% local
% -spec xal_as_merge_bool_map(list(string()), #{string() => boolean()}) -> #{string() => boolean()}.
xal_as_merge_bool_map(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xal_as_merge_bool_map(al_cdr(Ks), al_put(Acc, al_car(Ks), true))
    end.

%% Filters struct list to only structs present in `keep-set` when `--roots` shaking is active.
% local
% -spec xal_as_filter_structs(list(list()), #{string() => boolean()}, list(list())) -> list(list()).
xal_as_filter_structs(Slist, Keep, Acc) ->
    case (Slist =:= nil orelse Slist =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Slist),
            xal_as_filter_structs(
                al_cdr(Slist),
                Keep,
                case maps:is_key(al_at(S, 0), Keep) of
                    true -> al_cons(S, Acc);
                    false -> Acc
                end
            )
    end.

%% Records a slice access kind bit (`1` RAM, `2` MMIO) in analysis state `st` (`vec skinds uses-io priv unchk`).
% local
% -spec xal_as_mark_slice(list(), string(), integer()) -> xal_respair().
xal_as_mark_slice(St, Snm, Bit) ->
    Sk = al_at(St, 0),
    Old = al_map_get_or(Sk, Snm, 0),
    Nw = (Old bor Bit),
    case (Nw =:= 3) of
        true -> al_cons(nil, ("Alien-S: slice parameter " ++ Snm ++ " cannot be used for both RAM and MMIO accesses"));
        false -> al_cons(true, al_vec([al_put(Sk, Snm, Nw), al_at(St, 1), al_at(St, 2), al_at(St, 3)]))
    end.

%% Marks `uses-io` and/or `priv` flags on the leaf analysis state vector.
% local
% -spec xal_as_mark_io(list(), boolean(), boolean()) -> list().
xal_as_mark_io(St, IoP, PrivP) ->
    al_vec([
        al_at(St, 0),
        case al_at(St, 1) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IoP end,
        case al_at(St, 2) of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> PrivP end,
        al_at(St, 3)
    ]).

%% Marks `uses-unchecked` on the leaf analysis state vector.
% local
% -spec xal_as_mark_unchk(list()) -> list().
xal_as_mark_unchk(St) ->
    al_vec([al_at(St, 0), al_at(St, 1), al_at(St, 2), true]).

%% Looks up a binding in leaf lexical env (`map str sym`: `'i64`, `'slice-ro`, `'slice-mut`).
% local
% -spec xal_as_env_get(any(), #{string() => atom()}) -> xal_respair().
xal_as_env_get(X, Env) ->
    xal_let_ok(
        (nm(xal_as_valid_name(X)))(),
        case maps:is_key(nm, Env) of
            true -> [true | al_cons(nm, maps:get(nm, Env, nil))];
            false -> al_cons(nil, ("Alien-S: unbound name " ++ nm))
        end
    ).

%% Resolves a slice parameter in `env`, requiring `(slice u8 mut)` when `need-mut` is true.
% local
% -spec xal_as_check_slice_arg(any(), #{string() => atom()}, boolean()) -> xal_respair().
xal_as_check_slice_arg(X, Env, NeedMut) ->
    xal_let_ok(
        (b(xal_as_env_get(X, Env)))(),
        begin
            Nm = al_car(b),
            K = al_cdr(b),
            case (K =:= 'slice-mut') of
                true -> al_cons(true, Nm);
                false -> case ((K =:= 'slice-ro') andalso (not al_truthy(NeedMut))) of
                    true -> al_cons(true, Nm);
                    false -> case al_truthy(NeedMut) of
                        true -> al_cons(nil, ("Alien-S: expected (slice u8 mut) parameter, got " ++ Nm));
                        false -> al_cons(nil, ("Alien-S: expected (slice u8) parameter, got " ++ Nm))
                    end
                end
            end
        end
    ).

%% Validates an ISA intrinsic against `--isa-oracle`, architecture match, v1 exclusions, and sysreg rules.
% local
% -spec xal_as_check_isa_op(atom(), atom(), string() | nil) -> xal_respair().
xal_as_check_isa_op(Op, WantKind, IsaOracle) ->
    Info = xal_as_isa_info(Op),
    case (Info =:= nil orelse Info =:= []) of
        true -> al_cons(nil, ("Alien-S: unknown ISA intrinsic " ++ al_str(Op)));
        false -> case (not (al_nth(1, Info) =:= WantKind)) of
            true -> al_cons(nil, ("Alien-S: wrong context for ISA intrinsic " ++ al_str(Op)));
            false -> case (IsaOracle =:= nil orelse IsaOracle =:= []) of
                true -> al_cons(nil, ("Alien-S: privileged ISA intrinsic " ++ al_str(Op) ++ " requires --isa-oracle <x86-64|aarch64>"));
                false -> case al_truthy(al_nth(4, Info)) of
                    true -> al_cons(nil, ("Alien-S: ISA intrinsic " ++ al_str(Op) ++ " is excluded in v1 --isa-oracle"));
                    false -> case (not (al_nth(0, Info) =:= IsaOracle)) of
                        true -> al_cons(nil, ("Alien-S: ISA intrinsic " ++ al_str(Op) ++ " does not match --isa-oracle " ++ IsaOracle));
                        false -> al_cons(true, Info)
                    end
                end
            end
        end
    end.

%% Validates a sysreg symbol operand for `a64-mrs` (`"r"`) or `a64-msr!` (`"w"`).
% local
% -spec xal_as_check_sysreg(any(), string()) -> xal_respair().
xal_as_check_sysreg(SymArg, Dir) ->
    case (not (is_atom(SymArg) andalso (not (SymArg =:= nil orelse SymArg =:= [])))) of
        true -> al_cons(nil, "Alien-S: a64-mrs/a64-msr! expects a system register symbol");
        false ->
            Nm = al_str(SymArg),
            Info = xal_as_sysreg_info(Nm),
            case (Info =:= nil orelse Info =:= []) of
                true -> al_cons(nil, ("Alien-S: disallowed or unknown AArch64 sysreg " ++ Nm));
                false -> case ((Dir =:= "r") andalso (al_cdr(Info) =:= "wo")) of
                    true -> al_cons(nil, ("Alien-S: cannot read write-only AArch64 sysreg " ++ Nm));
                    false -> case ((Dir =:= "w") andalso (al_cdr(Info) =:= "ro")) of
                        true -> al_cons(nil, ("Alien-S: cannot write read-only AArch64 sysreg " ++ Nm));
                        false -> al_cons(true, al_car(Info))
                    end
                end
            end
    end.

%% Validates a list of `i64` expressions left-to-right, threading analysis state `st`.
% local
% -spec xal_as_check_i64_list(list(any()), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_i64_list(Xs, Env, Ctx, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, St);
        false ->
            xal_let_ok(
                (st1(xal_as_check_expr(al_car(Xs), i64, Env, Ctx, St)))(),
                xal_as_check_i64_list(al_cdr(Xs), Env, Ctx, st1)
            )
    end.

%% Validates a list of `bool` expressions left-to-right, threading analysis state `st`.
% local
% -spec xal_as_check_bool_list(list(any()), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_bool_list(Xs, Env, Ctx, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, St);
        false ->
            xal_let_ok(
                (st1(xal_as_check_expr(al_car(Xs), bool, Env, Ctx, St)))(),
                xal_as_check_bool_list(al_cdr(Xs), Env, Ctx, st1)
            )
    end.

%% Validates `(call-leaf callee arg...)` arguments, aliasing rules, ISR rules, and propagates slice kinds & io.
% local
% -spec xal_as_check_call_args(list(any()), list(list()), #{string() => integer()}, #{string() => atom()}, list(), #{string() => boolean()}, list()) -> xal_respair().
xal_as_check_call_args(Args, Cparams, Cskinds, Env, Ctx, Seen, St) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Cparams =:= nil orelse Cparams =:= [])) of
        true -> al_cons(true, St);
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Cparams =:= nil orelse Cparams =:= [])) of
            true -> al_cons(nil, "Alien-S: call-leaf argument count mismatch");
            false -> A = al_car(Args),
            Cp = al_car(Cparams),
            Pnm = al_at(Cp, 0),
            Pk = al_at(Cp, 1),
            case (Pk =:= i64) of
                true ->
                    xal_let_ok(
                        (st1(xal_as_check_expr(A, i64, Env, Ctx, St)))(),
                        xal_as_check_call_args(al_cdr(Args), al_cdr(Cparams), Cskinds, Env, Ctx, Seen, st1)
                    );
                false ->
                    IsMut = (Pk =:= 'slice-mut'),
                    xal_let_ok(
                        (snm(xal_as_check_slice_arg(A, Env, IsMut)))(),
                        case (maps:is_key(snm, Seen) andalso (al_truthy(IsMut) orelse al_truthy(maps:get(snm, Seen, nil)))) of
                            true -> al_cons(nil, ("Alien-S: call-leaf passes same slice twice with mutable access: " ++ snm));
                            false ->
                                Ckind = al_map_get_or(Cskinds, Pnm, 0),
                                Seen1 = al_put(Seen, snm, case IsMut of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                al_map_get_or(Seen, snm, nil)
                        end),
                                xal_let_ok(
                                    (st1(xal_as_mark_slice(St, snm, Ckind)))(),
                                    xal_as_check_call_args(al_cdr(Args), al_cdr(Cparams), Cskinds, Env, Ctx, Seen1, st1)
                                )
                        end
                    )
            end
        end
    end.

%% Validates a `(call-leaf callee arg...)` expression against already-analyzed callees in `ctx`.
% local
% -spec xal_as_check_call_leaf(list(any()), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_call_leaf(X, Env, Ctx, St) ->
    StandaloneP = al_at(Ctx, 0),
    Analyzed = al_at(Ctx, 4),
    CallerIsr = al_at(Ctx, 5),
    case al_truthy(StandaloneP) of
        true -> al_cons(nil, "Alien-S: call-leaf is not allowed in --standalone-leaves mode");
        false ->
            xal_let_ok(
                (cnm(xal_as_valid_name(al_nth(1, X))))(),
                case (not maps:is_key(cnm, Analyzed)) of
                    true -> al_cons(nil, ("Alien-S: unknown call-leaf callee " ++ cnm));
                    false ->
                        Cal = maps:get(cnm, Analyzed, nil),
                        Cparams = al_at(Cal, 1),
                        Cisr = al_at(Cal, 2),
                        Cio = al_at(Cal, 4),
                        Csk = al_at(Cal, 5),
                        case (al_truthy(CallerIsr) andalso (not al_truthy(Cisr))) of
                            true -> al_cons(nil, ("Alien-S: ISR leaf cannot call non-ISR leaf " ++ cnm));
                            false ->
                                xal_let_ok(
                                    (st1(xal_as_check_call_args(al_cdr(al_cdr(X)), Cparams, Csk, Env, Ctx, #{}, St)))(),
                                    al_cons(true, xal_as_mark_io(st1, Cio, nil))
                                )
                        end
                end
            )
    end.

%% Validates a Typed Alien-S slice read, field-get, atomic read/rmw, or MMIO load expression.
% local
% -spec xal_as_check_mem_expr(list(any()), atom(), integer(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_mem_expr(X, Op, N, Env, Ctx, St) ->
    Smap = al_at(Ctx, 1),
    MmioModel = al_at(Ctx, 2),
    IsaOracle = al_at(Ctx, 3),
    ModelUnchk = al_at(Ctx, 6),
    case ((Op =:= len) andalso (N =:= 2)) of
        true -> xal_let_ok((a__snm(xal_as_check_slice_arg(al_nth(1, X), Env, nil)))(), al_cons(true, St));
        false -> case ((Op =:= 'at-unchecked') andalso (N =:= 3)) of
            true -> case (not al_truthy(ModelUnchk)) of
                true -> al_cons(nil, "Alien-S: at-unchecked fails closed without --model-unchecked-as-checked");
                false ->
                    xal_let_ok(
                        (snm(xal_as_check_slice_arg(al_nth(1, X), Env, nil)))(st1(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, St)), st2(xal_as_mark_slice(st1, snm, 1))),
                        al_cons(true, xal_as_mark_unchk(st2))
                    )
            end;
            false -> case (((Op =:= at) orelse
                    (Op =:= 'load-u16') orelse
                    (Op =:= 'load-u32') orelse
                    (Op =:= 'load-u64') orelse
                    (Op =:= 'atomic-load-acq-u64')) andalso
                (N =:= 3)) of
                true -> xal_let_ok(
                    (snm(xal_as_check_slice_arg(al_nth(1, X), Env, nil)))(st1(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, St))),
                    xal_as_mark_slice(st1, snm, 1)
                );
                false -> case ((Op =:= 'atomic-xadd-u64!') andalso (N =:= 4)) of
                    true -> xal_let_ok(
                        (snm(xal_as_check_slice_arg(al_nth(1, X), Env, true)))(st1(xal_as_check_i64_list([al_nth(2, X), al_nth(3, X)], Env, Ctx, St))),
                        xal_as_mark_slice(st1, snm, 1)
                    );
                    false -> case ((Op =:= 'atomic-cas-u64!') andalso (N =:= 5)) of
                        true -> xal_let_ok(
                            (snm(xal_as_check_slice_arg(al_nth(1, X), Env, true)))(st1(xal_as_check_i64_list([al_nth(2, X), al_nth(3, X), al_nth(4, X)], Env, Ctx, St))),
                            xal_as_mark_slice(st1, snm, 1)
                        );
                        false -> case (((Op =:= 'mmio-load-u8') orelse
                                (Op =:= 'mmio-load-u16') orelse
                                (Op =:= 'mmio-load-u32') orelse
                                (Op =:= 'mmio-load-u64')) andalso
                            (N =:= 3)) of
                            true -> xal_let_ok(
                                (snm(xal_as_check_slice_arg(al_nth(1, X), Env, nil)))(st1(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, St)), st2(xal_as_mark_slice(st1, snm, 2))),
                                al_cons(true, xal_as_mark_io(st2, xal_as_io_active_p(Op, MmioModel, IsaOracle), nil))
                            );
                            false -> case ((Op =:= 'field-get') andalso (N =:= 5)) of
                                true -> case al_truthy(al_at(Ctx, 0)) of
                                    true -> al_cons(nil, "Alien-S: field-get is not allowed in --standalone-leaves mode");
                                    false ->
                                        xal_let_ok(
                                            (snm(xal_as_valid_name(al_nth(1, X))))(fnm(xal_as_valid_name(al_nth(2, X))), slnm(xal_as_check_slice_arg(al_nth(3, X), Env, nil))),
                                            case (not maps:is_key(snm, Smap)) of
                                                true -> al_cons(nil, ("Alien-S: unknown struct-layout " ++ snm));
                                                false -> case (not maps:is_key(fnm, al_at(maps:get(snm, Smap, nil), 5))) of
                                                    true -> al_cons(nil, ("Alien-S: unknown field " ++ fnm ++ " in " ++ snm));
                                                    false -> xal_let_ok(
                                                        (st1(xal_as_check_expr(al_nth(4, X), i64, Env, Ctx, St)))(),
                                                        xal_as_mark_slice(st1, slnm, 1)
                                                    )
                                                end
                                            end
                                        )
                                end;
                                false -> al_cons(nil, ("Alien-S: unsupported memory expression " ++ al_str(Op)))
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validates an expression against expected type `want` (`'i64` or `'bool`) and threads slice/io analysis state.
% local
% -spec xal_as_check_expr(any(), atom(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_expr(X, Want, Env, Ctx, St) ->
    case is_float(X) of
        true -> al_cons(nil, "Alien-S: f64 literals are not supported");
        false -> case is_number(X) of
            true -> case (not (Want =:= i64)) of
                true -> al_cons(nil, "Alien-S: expected bool expression, got integer literal");
                false -> case ((X < -9223372036854775808) orelse (X > 9223372036854775807)) of
                    true -> al_cons(nil, "Alien-S: i64 literal out of range");
                    false -> al_cons(true, St)
                end
            end;
            false -> case is_atom(X) of
                true -> xal_let_ok(
                    (b(xal_as_env_get(X, Env)))(),
                    case (not (al_cdr(b) =:= i64)) of
                        true -> al_cons(nil, "Alien-S: a slice is not a scalar; use len or at");
                        false -> case (not (Want =:= i64)) of
                            true -> al_cons(nil, "Alien-S: expected bool expression, got i64");
                            false -> al_cons(true, St)
                        end
                    end
                );
                false -> case (not ((is_list(X) andalso X =/= []) andalso
                    al_truthy(xal_proper_list_p(X)) andalso
                    is_atom(al_car(X)))) of
                    true -> al_cons(nil, "Alien-S: invalid expression form");
                    false -> xal_as_check_expr_form(X, al_car(X), xal_proper_list_len(X), Want, Env, Ctx, St)
                end
            end
        end
    end.

%% Dispatches compound expression validation by operator head.
% local
% -spec xal_as_check_expr_form(list(any()), atom(), integer(), atom(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_expr_form(X, Op, N, Want, Env, Ctx, St) ->
    case ((Op =:= 'and') orelse (Op =:= 'or')) of
        true -> case ((not (Want =:= bool)) orelse (N < 2)) of
            true -> al_cons(nil, "Alien-S: and/or require bool context and >= 1 operand");
            false -> xal_as_check_bool_list(al_cdr(X), Env, Ctx, St)
        end;
        false -> case (Op =:= 'not') of
            true -> case ((not (Want =:= bool)) orelse (not (N =:= 2))) of
                true -> al_cons(nil, "Alien-S: not requires bool context and 1 operand");
                false -> xal_as_check_expr(al_nth(1, X), bool, Env, Ctx, St)
            end;
            false -> case ((Op =:= '=') orelse
                (Op =:= '!=') orelse
                (Op =:= '<') orelse
                (Op =:= '<=') orelse
                (Op =:= '>') orelse
                (Op =:= '>=') orelse
                (Op =:= 'u<') orelse
                (Op =:= 'u<=') orelse
                (Op =:= 'u>') orelse
                (Op =:= 'u>=')) of
                true -> case ((not (Want =:= bool)) orelse (not (N =:= 3))) of
                    true -> al_cons(nil, ("Alien-S: comparison " ++ al_str(Op) ++ " requires bool context and 2 operands"));
                    false -> xal_as_check_i64_list([al_nth(1, X), al_nth(2, X)], Env, Ctx, St)
                end;
                false -> case (not (Want =:= i64)) of
                    true -> al_cons(nil, ("Alien-S: expected bool expression, got i64 form " ++ al_str(Op)));
                    false -> case ((Op =:= '+') orelse
                        (Op =:= '-') orelse
                        (Op =:= '*') orelse
                        (Op =:= umulh) orelse
                        (Op =:= mulh) orelse
                        (Op =:= 'bit-and') orelse
                        (Op =:= 'bit-or') orelse
                        (Op =:= 'bit-xor') orelse
                        (Op =:= shl) orelse
                        (Op =:= shr) orelse
                        (Op =:= sar)) of
                        true -> case (not (N =:= 3)) of
                            true -> al_cons(nil, ("Alien-S: binary op " ++ al_str(Op) ++ " requires 2 operands"));
                            false -> xal_as_check_i64_list([al_nth(1, X), al_nth(2, X)], Env, Ctx, St)
                        end;
                        false -> case ((Op =:= ctz) orelse
                            (Op =:= clz) orelse
                            (Op =:= popcnt) orelse
                            (Op =:= 'popcnt-swar') orelse
                            (Op =:= bswap64) orelse
                            (Op =:= neg) orelse
                            (Op =:= 'bit-not')) of
                            true -> case (not (N =:= 2)) of
                                true -> al_cons(nil, ("Alien-S: unary op " ++ al_str(Op) ++ " requires 1 operand"));
                                false -> case ((Op =:= popcnt) andalso al_truthy(al_at(Ctx, 5))) of
                                    true -> al_cons(nil, "Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves");
                                    false -> xal_as_check_expr(al_nth(1, X), i64, Env, Ctx, St)
                                end
                            end;
                            false -> case (Op =:= 'if') of
                                true -> case (not (N =:= 4)) of
                                    true -> al_cons(nil, "Alien-S: expression if requires (if cond then else)");
                                    false ->
                                        xal_let_ok(
                                            (st1(xal_as_check_expr(al_nth(1, X), bool, Env, Ctx, St)))(st2(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, st1))),
                                            xal_as_check_expr(al_nth(3, X), i64, Env, Ctx, st2)
                                        )
                                end;
                                false -> case ((Op =:= sizeof) andalso (N =:= 2)) of
                                    true -> case al_truthy(al_at(Ctx, 0)) of
                                        true -> al_cons(nil, "Alien-S: sizeof is not allowed in --standalone-leaves mode");
                                        false ->
                                            xal_let_ok(
                                                (snm(xal_as_valid_name(al_nth(1, X))))(),
                                                case maps:is_key(snm, al_at(Ctx, 1)) of
                                                    true -> al_cons(true, St);
                                                    false -> al_cons(nil, ("Alien-S: unknown struct-layout " ++ snm))
                                                end
                                            )
                                    end;
                                    false -> case ((Op =:= offsetof) andalso (N =:= 3)) of
                                        true -> case al_truthy(al_at(Ctx, 0)) of
                                            true -> al_cons(nil, "Alien-S: offsetof is not allowed in --standalone-leaves mode");
                                            false ->
                                                xal_let_ok(
                                                    (snm(xal_as_valid_name(al_nth(1, X))))(fnm(xal_as_valid_name(al_nth(2, X)))),
                                                    case (not maps:is_key(snm, al_at(Ctx, 1))) of
                                                        true -> al_cons(nil, ("Alien-S: unknown struct-layout " ++ snm));
                                                        false -> case (not maps:is_key(fnm, al_at(maps:get(snm, al_at(Ctx, 1), nil), 5))) of
                                                            true -> al_cons(nil, ("Alien-S: unknown field " ++ fnm ++ " in " ++ snm));
                                                            false -> al_cons(true, St)
                                                        end
                                                    end
                                                )
                                        end;
                                        false -> case ((Op =:= 'call-leaf') andalso (N >= 2)) of
                                            true -> xal_as_check_call_leaf(X, Env, Ctx, St);
                                            false -> case (not al_null(xal_as_isa_info(Op))) of
                                                true -> xal_as_check_isa_expr(X, Op, N, Env, Ctx, St);
                                                false -> xal_as_check_mem_expr(X, Op, N, Env, Ctx, St)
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

%% Validates a single-value ISA intrinsic expression (`a64-mrs`, `x64-in*`, `x64-rdmsr`, `x64-rdtsc`).
% local
% -spec xal_as_check_isa_expr(list(any()), atom(), integer(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_isa_expr(X, Op, N, Env, Ctx, St) ->
    xal_let_ok(
        (info(xal_as_check_isa_op(Op, expr, al_at(Ctx, 3))))(),
        begin
            Nargs = al_nth(2, info),
            case (not (al_wrap((N - 1)) =:= Nargs)) of
                true -> al_cons(nil, ("Alien-S: wrong operand count for " ++ al_str(Op)));
                false -> case (Op =:= 'a64-mrs') of
                    true -> xal_let_ok(
                        (a__sr(xal_as_check_sysreg(al_nth(1, X), "r")))(),
                        al_cons(true, xal_as_mark_io(St, true, true))
                    );
                    false -> xal_let_ok(
                        (st1(xal_as_check_i64_list(al_cdr(X), Env, Ctx, St)))(),
                        al_cons(true, xal_as_mark_io(st1, true, true))
                    )
                end
            end
        end
    ).

%% Validates parallel `let` bindings in `outer-env` (rejecting duplicates) and returns `(cons body-env st)`.
% local
% -spec xal_as_check_let_binds(list(any()), #{string() => atom()}, #{string() => atom()}, #{string() => boolean()}, list(), list()) -> xal_respair().
xal_as_check_let_binds(Bs, Outer, Benv, Seen, Ctx, St) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [true | al_cons(Benv, St)];
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 3) andalso
                (al_nth(1, B) =:= i64))) of
                true -> al_cons(nil, "Alien-S: expected (name i64 initializer)");
                false ->
                    xal_let_ok(
                        (nm(xal_as_valid_name(al_car(B))))(),
                        case maps:is_key(nm, Seen) of
                            true -> al_cons(nil, ("Alien-S: duplicate let binding " ++ nm));
                            false ->
                                xal_let_ok(
                                    (st1(xal_as_check_expr(al_nth(2, B), i64, Outer, Ctx, St)))(),
                                    xal_as_check_let_binds(al_cdr(Bs), Outer, al_put(Benv, nm, i64), al_put(Seen, nm, true), Ctx, st1)
                                )
                        end
                    )
            end
    end.

%% Validates sequential `let*` bindings and returns `(cons body-env st)`.
% local
% -spec xal_as_check_letstar_binds(list(any()), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_letstar_binds(Bs, Env, Ctx, St) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [true | al_cons(Env, St)];
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 3) andalso
                (al_nth(1, B) =:= i64))) of
                true -> al_cons(nil, "Alien-S: expected (name i64 initializer)");
                false ->
                    xal_let_ok(
                        (nm(xal_as_valid_name(al_car(B))))(st1(xal_as_check_expr(al_nth(2, B), i64, Env, Ctx, St))),
                        xal_as_check_letstar_binds(al_cdr(Bs), al_put(Env, nm, i64), Ctx, st1)
                    )
            end
    end.

%% Validates `(let-mv ((nm i64) ...) <mv-isa> body...)` bindings and multi-value ISA form.
% local
% -spec xal_as_check_mv_binds(list(any()), #{string() => atom()}, #{string() => boolean()}) -> xal_respair().
xal_as_check_mv_binds(Bs, Env, Seen) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> al_cons(true, Env);
        false ->
            B = al_car(Bs),
            case (not ((is_list(B) andalso B =/= []) andalso
                al_truthy(xal_proper_list_p(B)) andalso
                (xal_proper_list_len(B) =:= 2) andalso
                (al_nth(1, B) =:= i64))) of
                true -> al_cons(nil, "Alien-S: let-mv binding must be (name i64)");
                false ->
                    xal_let_ok(
                        (nm(xal_as_valid_name(al_car(B))))(),
                        case maps:is_key(nm, Seen) of
                            true -> al_cons(nil, ("Alien-S: duplicate let-mv binding " ++ nm));
                            false -> xal_as_check_mv_binds(al_cdr(Bs), al_put(Env, nm, i64), al_put(Seen, nm, true))
                        end
                    )
            end
    end.

%% Validates a void ISA statement (`a64-msr!`, `x64-out*!`, `x64-wrmsr!`, barriers, cache ops).
% local
% -spec xal_as_check_isa_stmt(list(any()), atom(), integer(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_isa_stmt(X, Op, N, Env, Ctx, St) ->
    xal_let_ok(
        (info(xal_as_check_isa_op(Op, stmt, al_at(Ctx, 3))))(),
        begin
            Nargs = al_nth(2, info),
            case (not (al_wrap((N - 1)) =:= Nargs)) of
                true -> al_cons(nil, ("Alien-S: wrong operand count for " ++ al_str(Op)));
                false -> case (Op =:= 'a64-msr!') of
                    true -> xal_let_ok(
                        (a__sr(xal_as_check_sysreg(al_nth(1, X), "w")))(st1(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, St))),
                        [true | al_cons(nil, xal_as_mark_io(st1, true, true))]
                    );
                    false -> xal_let_ok(
                        (st1(xal_as_check_i64_list(al_cdr(X), Env, Ctx, St)))(),
                        [true | al_cons(nil, xal_as_mark_io(st1, true, true))]
                    )
                end
            end
        end
    ).

%% Validates a statement list, returning `(cons always-returns-p st)`.
% local
% -spec xal_as_check_stmts(list(any()), #{string() => atom()}, list(), boolean(), boolean(), list()) -> xal_respair().
xal_as_check_stmts(Xs, Env, Ctx, InLoop, RetP, St) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true | al_cons(RetP, St)];
        false ->
            xal_let_ok(
                (r(xal_as_check_stmt(al_car(Xs), Env, Ctx, InLoop, St)))(),
                xal_as_check_stmts(
                    al_cdr(Xs),
                    Env,
                    Ctx,
                    InLoop,
                    case RetP of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_car(r) end,
                    al_cdr(r)
                )
            )
    end.

%% Validates a memory-write, atomic, or fence statement, returning `(cons nil st)`.
% local
% -spec xal_as_check_mem_stmt(list(any()), atom(), integer(), #{string() => atom()}, list(), list()) -> xal_respair().
xal_as_check_mem_stmt(X, Op, N, Env, Ctx, St) ->
    Smap = al_at(Ctx, 1),
    MmioModel = al_at(Ctx, 2),
    IsaOracle = al_at(Ctx, 3),
    case (((Op =:= 'put!') orelse
            (Op =:= 'put-u16!') orelse
            (Op =:= 'put-u32!') orelse
            (Op =:= 'put-u64!') orelse
            (Op =:= 'atomic-store-rel-u64!') orelse
            (Op =:= 'atomic-xadd-u64!')) andalso
        (N =:= 4)) of
        true -> xal_let_ok(
            (snm(xal_as_check_slice_arg(al_nth(1, X), Env, true)))(st1(xal_as_check_i64_list([al_nth(2, X), al_nth(3, X)], Env, Ctx, St)), st2(xal_as_mark_slice(st1, snm, 1))),
            [true | al_cons(nil, st2)]
        );
        false -> case ((Op =:= 'atomic-cas-u64!') andalso (N =:= 5)) of
            true -> xal_let_ok(
                (snm(xal_as_check_slice_arg(al_nth(1, X), Env, true)))(st1(xal_as_check_i64_list([al_nth(2, X), al_nth(3, X), al_nth(4, X)], Env, Ctx, St)), st2(xal_as_mark_slice(st1, snm, 1))),
                [true | al_cons(nil, st2)]
            );
            false -> case (((Op =:= 'mmio-put-u8!') orelse
                    (Op =:= 'mmio-put-u16!') orelse
                    (Op =:= 'mmio-put-u32!') orelse
                    (Op =:= 'mmio-put-u64!')) andalso
                (N =:= 4)) of
                true -> xal_let_ok(
                    (snm(xal_as_check_slice_arg(al_nth(1, X), Env, true)))(st1(xal_as_check_i64_list([al_nth(2, X), al_nth(3, X)], Env, Ctx, St)), st2(xal_as_mark_slice(st1, snm, 2))),
                    [true | al_cons(nil, xal_as_mark_io(st2, xal_as_io_active_p(Op, MmioModel, IsaOracle), nil))]
                );
                false -> case (((Op =:= 'fence-acq') orelse (Op =:= 'fence-rel') orelse (Op =:= 'fence-seq')) andalso
                    (N =:= 1)) of
                    true -> [true | al_cons(nil, xal_as_mark_io(St, xal_as_io_active_p(Op, MmioModel, IsaOracle), nil))];
                    false -> case ((Op =:= 'field-put!') andalso (N =:= 6)) of
                        true -> case al_truthy(al_at(Ctx, 0)) of
                            true -> al_cons(nil, "Alien-S: field-put! is not allowed in --standalone-leaves mode");
                            false ->
                                xal_let_ok(
                                    (snm(xal_as_valid_name(al_nth(1, X))))(fnm(xal_as_valid_name(al_nth(2, X))), slnm(xal_as_check_slice_arg(al_nth(3, X), Env, true))),
                                    case (not maps:is_key(snm, Smap)) of
                                        true -> al_cons(nil, ("Alien-S: unknown struct-layout " ++ snm));
                                        false -> case (not maps:is_key(fnm, al_at(maps:get(snm, Smap, nil), 5))) of
                                            true -> al_cons(nil, ("Alien-S: unknown field " ++ fnm ++ " in " ++ snm));
                                            false -> xal_let_ok(
                                                (st1(xal_as_check_i64_list([al_nth(4, X), al_nth(5, X)], Env, Ctx, St)))(st2(xal_as_mark_slice(st1, slnm, 1))),
                                                [true | al_cons(nil, st2)]
                                            )
                                        end
                                    end
                                )
                        end;
                        false -> al_cons(nil, ("Alien-S: unsupported statement " ++ al_str(Op)))
                    end
                end
            end
        end
    end.

%% Validates one Typed Alien-S statement, returning `(cons always-returns-p st)`.
% local
% -spec xal_as_check_stmt(any(), #{string() => atom()}, list(), boolean(), list()) -> xal_respair().
xal_as_check_stmt(X, Env, Ctx, InLoop, St) ->
    case (not ((is_list(X) andalso X =/= []) andalso
        al_truthy(xal_proper_list_p(X)) andalso
        is_atom(al_car(X)))) of
        true -> al_cons(nil, "Alien-S: expected a statement");
        false ->
            Op = al_car(X),
            N = xal_proper_list_len(X),
            case ((Op =:= return) andalso (N =:= 2)) of
                true -> xal_let_ok((st1(xal_as_check_expr(al_nth(1, X), i64, Env, Ctx, St)))(), [true | al_cons(true, st1)]);
                false -> case ((Op =:= 'set!') andalso (N =:= 3)) of
                    true -> xal_let_ok(
                        (b(xal_as_env_get(al_nth(1, X), Env)))(),
                        case (not (al_cdr(b) =:= i64)) of
                            true -> al_cons(nil, "Alien-S: slice parameters cannot be assigned");
                            false -> xal_let_ok((st1(xal_as_check_expr(al_nth(2, X), i64, Env, Ctx, St)))(), [true | al_cons(nil, st1)])
                        end
                    );
                    false -> case ((Op =:= break) andalso (N =:= 1)) of
                        true -> case al_truthy(InLoop) of
                            true -> [true | al_cons(nil, St)];
                            false -> al_cons(nil, "Alien-S: break outside while")
                        end;
                        false -> case ((Op =:= 'let') andalso (N >= 3) andalso al_truthy(xal_proper_list_p(al_nth(1, X)))) of
                            true -> xal_let_ok(
                                (br(xal_as_check_let_binds(al_nth(1, X), Env, Env, #{}, Ctx, St)))(),
                                xal_as_check_stmts(al_cdr(al_cdr(X)), al_car(br), Ctx, InLoop, nil, al_cdr(br))
                            );
                            false -> case ((Op =:= 'let*') andalso (N >= 3) andalso al_truthy(xal_proper_list_p(al_nth(1, X)))) of
                                true -> xal_let_ok(
                                    (br(xal_as_check_letstar_binds(al_nth(1, X), Env, Ctx, St)))(),
                                    xal_as_check_stmts(al_cdr(al_cdr(X)), al_car(br), Ctx, InLoop, nil, al_cdr(br))
                                );
                                false -> case ((Op =:= 'let-mv') andalso (N >= 4) andalso al_truthy(xal_proper_list_p(al_nth(1, X)))) of
                                    true -> Mve = al_nth(2, X),
                                    case (not ((is_list(Mve) andalso Mve =/= []) andalso
                                        al_truthy(xal_proper_list_p(Mve)) andalso
                                        is_atom(al_car(Mve)))) of
                                        true -> al_cons(nil, "Alien-S: let-mv expects a multi-value ISA intrinsic");
                                        false ->
                                            xal_let_ok(
                                                (info(xal_as_check_isa_op(al_car(Mve), mv, al_at(Ctx, 3))))(),
                                                case (not (al_wrap((xal_proper_list_len(Mve) - 1)) =:= al_nth(2, info))) of
                                                    true -> al_cons(nil, ("Alien-S: wrong operand count for " ++ al_str(al_car(Mve))));
                                                    false -> case (not (xal_proper_list_len(al_nth(1, X)) =:= al_nth(3, info))) of
                                                        true -> al_cons(nil, ("Alien-S: wrong let-mv binding count for " ++ al_str(al_car(Mve))));
                                                        false -> xal_let_ok(
                                                            (st1(xal_as_check_i64_list(al_cdr(Mve), Env, Ctx, St)))(benv(xal_as_check_mv_binds(al_nth(1, X), Env, #{}))),
                                                            xal_as_check_stmts(
                                                                al_cdr(al_cdr(al_cdr(X))),
                                                                benv,
                                                                Ctx,
                                                                InLoop,
                                                                nil,
                                                                xal_as_mark_io(st1, true, true)
                                                            )
                                                        )
                                                    end
                                                end
                                            )
                                    end;
                                    false -> case ((Op =:= 'if') andalso ((N =:= 3) orelse (N =:= 4))) of
                                        true -> xal_let_ok(
                                            (st1(xal_as_check_expr(al_nth(1, X), bool, Env, Ctx, St)))(rt(xal_as_check_stmt(al_nth(2, X), Env, Ctx, InLoop, st1))),
                                            case (N =:= 4) of
                                                true ->
                                                    xal_let_ok(
                                                        (re(xal_as_check_stmt(al_nth(3, X), Env, Ctx, InLoop, al_cdr(rt))))(),
                                                        [true | al_cons(case al_truthy(al_car(rt)) of true -> al_car(re); false -> nil end, al_cdr(re))]
                                                    );
                                                false -> [true | al_cons(nil, al_cdr(rt))]
                                            end
                                        );
                                        false -> case ((Op =:= while) andalso (N >= 3)) of
                                            true -> xal_let_ok(
                                                (st1(xal_as_check_expr(al_nth(1, X), bool, Env, Ctx, St)))(rb(xal_as_check_stmts(al_cdr(al_cdr(X)), Env, Ctx, true, nil, st1))),
                                                [true | al_cons(nil, al_cdr(rb))]
                                            );
                                            false -> case (Op =:= progn) of
                                                true -> xal_as_check_stmts(al_cdr(X), Env, Ctx, InLoop, nil, St);
                                                false -> case (not al_null(xal_as_isa_info(Op))) of
                                                    true -> xal_as_check_isa_stmt(X, Op, N, Env, Ctx, St);
                                                    false -> xal_as_check_mem_stmt(X, Op, N, Env, Ctx, St)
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

%% Seeds the initial lexical env map from a leaf's parameter vector list.
% local
% -spec xal_as_seed_env(list(list()), #{string() => atom()}) -> #{string() => atom()}.
xal_as_seed_env(Params, Env) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Env;
        false -> xal_as_seed_env(al_cdr(Params), al_put(Env, al_at(al_car(Params), 0), al_at(al_car(Params), 1)))
    end.

%% Computes the ordered MutState slot list `M(f)` for a leaf given its slice partition and `uses-io` flag.
% local
% -spec xal_as_build_mut_slots(list(list()), #{string() => integer()}, string(), boolean(), list({string(), atom()})) -> list({string(), atom()}).
xal_as_build_mut_slots(Params, Skinds, MmioModel, UsesIo, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            lists:reverse(case al_truthy(UsesIo) of
    true -> al_cons(al_cons("io", io), Acc);
    false -> Acc
end);
        false ->
            P = al_car(Params),
            Pnm = al_at(P, 0),
            Pk = al_at(P, 1),
            Sk = al_map_get_or(Skinds, Pnm, 0),
            InMut = ((Pk =:= 'slice-mut') andalso ((Sk =:= 1) orelse ((Sk =:= 2) andalso (MmioModel =:= "ram")))),
            xal_as_build_mut_slots(
                al_cdr(Params),
                Skinds,
                MmioModel,
                UsesIo,
                case al_truthy(InMut) of
                    true -> al_cons(al_cons(Pnm, slice), Acc);
                    false -> Acc
                end
            )
    end.

%% Analyzes all leaves in topological order (callees first), enforcing fallthrough and RAM-vs-MMIO partition.
% local
% -spec xal_as_analyze_leaves(list(string()), #{string() => list()}, #{string() => list()}, #{string() => any()}, #{string() => list()}, list(list()), boolean()) -> xal_respair().
xal_as_analyze_leaves(Order, Lmap, Smap, Cfg, Analyzed, Acc, AnyUnchk) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> al_cons(true, al_vec([lists:reverse(Acc), Analyzed, AnyUnchk]));
        false ->
            Nm = al_car(Order),
            Raw = maps:get(Nm, Lmap, nil),
            Params = al_at(Raw, 1),
            IsrP = al_at(Raw, 2),
            Body = al_at(Raw, 3),
            Env0 = xal_as_seed_env(Params, #{}),
            StandaloneP = al_map_get_or(Cfg, "standalone-leaves", nil),
            MmioModel = al_map_get_or(Cfg, "mmio-model", "trace"),
            IsaOracle = al_map_get_or(Cfg, "isa-oracle", nil),
            ModelUnchk = al_map_get_or(Cfg, "model-unchecked", nil),
            Ctx = al_vec([StandaloneP, Smap, MmioModel, IsaOracle, Analyzed, IsrP, ModelUnchk]),
            St0 = al_vec([#{}, nil, nil, nil]),
            xal_let_ok(
                (res(xal_as_check_stmts(Body, Env0, Ctx, nil, nil, St0)))(),
                case (not al_truthy(al_car(res))) of
                    true -> al_cons(nil, ("Alien-S: missing return in non-void leaf " ++ Nm));
                    false ->
                        Stf = al_cdr(res),
                        Skinds = al_at(Stf, 0),
                        UsesIo = al_at(Stf, 1),
                        PrivP = al_at(Stf, 2),
                        UnchkP = al_at(Stf, 3),
                        Mslots = xal_as_build_mut_slots(Params, Skinds, MmioModel, UsesIo, nil),
                        Lrec = al_vec([Nm, Params, IsrP, Body, UsesIo, Skinds, Mslots, PrivP, UnchkP]),
                        xal_as_analyze_leaves(
                            al_cdr(Order),
                            Lmap,
                            Smap,
                            Cfg,
                            al_put(Analyzed, Nm, Lrec),
                            al_cons(Lrec, Acc),
                            case AnyUnchk of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> UnchkP end
                        )
                end
            )
    end.

%% Extracts ordered leaf names from the scanned raw leaf list.
% local
% -spec xal_as_raw_leaf_names(list(list()), list(string())) -> list(string()).
xal_as_raw_leaf_names(Llist, Acc) ->
    case (Llist =:= nil orelse Llist =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_as_raw_leaf_names(al_cdr(Llist), al_cons(al_at(al_car(Llist), 0), Acc))
    end.

%% Collects analyzed leaf records in exact `order` from `analyzed` map and reports whether any kept leaf uses `at-unchecked`.
% local
% -spec xal_as_select_leaves(list(string()), #{string() => list()}, list(list()), #{string() => list()}, boolean()) -> list().
xal_as_select_leaves(Order, Analyzed, Acc, Kmap, AnyU) ->
    case (Order =:= nil orelse Order =:= []) of
        true -> al_vec([lists:reverse(Acc), Kmap, AnyU]);
        false ->
            Nm = al_car(Order),
            Lrec = maps:get(Nm, Analyzed, nil),
            xal_as_select_leaves(
                al_cdr(Order),
                Analyzed,
                al_cons(Lrec, Acc),
                al_put(Kmap, Nm, Lrec),
                case AnyU of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_at(Lrec, 8) end
            )
    end.

%% Parses, validates ALL module leaves first, then shakes (`--roots`) and returns the analyzed Typed Alien-S module.
% -spec xal_as_analyze_module(list(any()), #{string() => any()}) -> xal_respair().
xal_as_analyze_module(Forms, Cfg) ->
    case al_truthy(xal_has_f64_p(Forms)) of
        true -> al_cons(nil, "Alien-S: f64 literals are not supported");
        false -> case al_truthy(xal_has_non_utf8_p(Forms)) of
            true -> al_cons(nil, "Alien-S: non-UTF-8 strings or symbols are not supported");
            false -> StandaloneP = al_map_get_or(Cfg, "standalone-leaves", nil),
            Roots = al_map_get_or(Cfg, "roots", nil),
            xal_let_ok(
                (sc(xal_as_scan_forms(Forms, StandaloneP, nil, #{}, nil, #{}, #{})))(),
                begin
                    Slist = al_at(sc, 0),
                    Smap = al_at(sc, 1),
                    Llist = al_at(sc, 2),
                    Lmap = al_at(sc, 3),
                    Deps = xal_as_build_dep_maps(Llist, #{}, #{}),
                    Edges = al_car(Deps),
                    Srefs = al_cdr(Deps),
                    AllNames = xal_as_raw_leaf_names(Llist, nil),
                    case (AllNames =:= nil orelse AllNames =:= []) of
                        true -> al_cons(nil, "Alien-S: module contains no leaf definitions");
                        false ->
                            xal_let_ok(
                                (full_order(xal_as_topo_order(AllNames, Edges, Lmap, #{}, nil)))(full_ares(xal_as_analyze_leaves('full-order', Lmap, Smap, Cfg, #{}, nil, nil))),
                                case (Roots =:= nil orelse Roots =:= []) of
                                    true -> al_cons(true, al_vec([Slist, Smap, al_at('full-ares', 0), al_at('full-ares', 1), al_at('full-ares', 2)]));
                                    false ->
                                        xal_let_ok(
                                            (kept_order(xal_as_topo_order(Roots, Edges, Lmap, #{}, nil)))(),
                                            begin
                                                KeptSlist = xal_as_filter_structs(Slist, xal_as_union_struct_refs('kept-order', Srefs, #{}), nil),
                                                KeptSmap = xal_as_structs_to_map(KeptSlist, #{}),
                                                Sel = xal_as_select_leaves('kept-order', al_at('full-ares', 1), nil, #{}, nil),
                                                al_cons(true, al_vec([KeptSlist, KeptSmap, al_at(Sel, 0), al_at(Sel, 1), al_at(Sel, 2)]))
                                            end
                                        )
                                end
                            )
                    end
                end
            )
        end
    end.

%% Indexes a list of struct records into a name-to-record map.
% local
% -spec xal_as_structs_to_map(list(list()), #{string() => list()}) -> #{string() => list()}.
xal_as_structs_to_map(Slist, Acc) ->
    case (Slist =:= nil orelse Slist =:= []) of
        true -> Acc;
        false -> xal_as_structs_to_map(al_cdr(Slist), al_put(Acc, al_at(al_car(Slist), 0), al_car(Slist)))
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

