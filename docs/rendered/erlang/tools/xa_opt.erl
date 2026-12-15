% [Alien pure view (erlang) | 20 fns, 0 structs | 12 effectful]
% effects: sys-exec=1
-module(alien_mod).
-export([xao_guard_keep_all/1, xao_optimize_program_guarded_res/6, xao_optimize_program_guarded_res_lg/7, xao_optimize_program_guarded_ex/7, xao_optimize_program_guarded/6, xao_law_notes_loop/2, xao_format_stats/8, xao_parse_program_file/2, xao_run_optimize_file/1, xa_cli_main/0]).

%% Fail-closed result: every form kept verbatim, defuns counted, rewritten=0 verified=0, no Lean certificate records.
% -spec xao_guard_keep_all(list(any())) -> any().
xao_guard_keep_all(Forms) ->
    N = xao_prog_ast_size(Forms),
    {values, Forms, al_vec([xao_count_defuns(Forms, 0), 0, 0, N, N, 0]), nil}.

%% Guarded optimizer over a precomputed resolution with the literal-get law on outside the certifying modes.
% -spec xao_optimize_program_guarded_res(list(any()), any(), integer(), integer(), boolean(), list()) -> any().
xao_optimize_program_guarded_res(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, Res) ->
    xao_optimize_program_guarded_res_lg(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        Res,
        (not al_truthy(RequireLeanCert))
    ).

%% Guarded optimizer over a precomputed resolution. Fails closed (nothing rewritten) on an unresolved import, on a
%% trait or impl it cannot read or a reserved space-led declaration (Wave-T15), or when a top-level macro call or
%% macro-generating macro (here or in an imported file) may define, or shadow, any built-in; otherwise defs that call
%% known macros are kept verbatim and restored by position. `litget` switches the literal-get law.
% -spec xao_optimize_program_guarded_res_lg(list(any()), any(), integer(), integer(), boolean(), list(), boolean()) -> any().
xao_optimize_program_guarded_res_lg(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, Res, Litget) ->
    case (al_truthy(al_at(Res, 1)) orelse
        al_truthy(al_at(Res, 4)) orelse
        al_truthy(xao_mod_depth_exceeded_p(Forms)) orelse
        al_truthy(xao_t15_unsafe_forms_p(Forms))) of
        true -> xao_guard_keep_all(Forms);
        false ->
            Sc = xao_mg_scan_toplevel(Forms, nil, al_at(Res, 0)),
            Macros = al_cdr(Sc),
            case al_truthy(al_car(Sc)) of
                true -> xao_guard_keep_all(Forms);
                false ->
                    ModExps1 = xao_collect_mod_exports_with_imps(Forms, al_at(Res, 2)),
                    ModTdecls = case (al_len(Res) > 5) of
                        true -> al_at(Res, 5);
                        false -> #{}
                    end,
                    Shadow = xao_shadow_merge(al_at(Res, 3), xao_collect_top_shadow(Forms, #{})),
                    case (al_len(Macros) =:= 0) of
                        true ->
                            xao_optimize_program_cert_with_shadow_ex_tl(
                                Forms,
                                Laws,
                                MaxIters,
                                NodeCap,
                                RequireLeanCert,
                                Shadow,
                                ModExps1,
                                ModTdecls,
                                Litget
                            );
                        false ->
                            {values, Pforms, N} = xao_mg_protect_loop(Forms, Macros, nil, 0),
                            case (N =:= 0) of
                                true ->
                                    xao_optimize_program_cert_with_shadow_ex_tl(
                                        Forms,
                                        Laws,
                                        MaxIters,
                                        NodeCap,
                                        RequireLeanCert,
                                        Shadow,
                                        ModExps1,
                                        ModTdecls,
                                        Litget
                                    );
                                false ->
                                    {values, Oforms, Sv, Crecs} = xao_optimize_program_cert_with_shadow_ex_tl(
                                        Pforms,
                                        Laws,
                                        MaxIters,
                                        NodeCap,
                                        RequireLeanCert,
                                        Shadow,
                                        ModExps1,
                                        ModTdecls,
                                        Litget
                                    ),
                                    Rr = xao_mg_restore_loop(Forms, Oforms, Macros, nil),
                                    case al_null(al_car(Rr)) of
                                        true -> xao_guard_keep_all(Forms);
                                        false ->
                                            Rforms = al_cdr(Rr),
                                            Onodes = xao_prog_ast_size(Forms),
                                            Nnodes = case (al_at(Sv, 1) =:= 0) of
                                                true -> Onodes;
                                                false -> xao_prog_ast_size(Rforms)
                                            end,
                                            {values, Rforms, al_vec([al_at(Sv, 0), al_at(Sv, 1), al_at(Sv, 2), Onodes, Nnodes, al_at(Sv, 5)]), Crecs}
                                    end
                            end
                    end
            end
    end.

%% Guarded optimizer resolving imports across dir and repeatable lib-dirs, failing closed on any unresolved or malformed import.
% !caps: (!fs-ro !try)
% -spec xao_optimize_program_guarded_ex(list(any()), any(), integer(), integer(), boolean(), string(), xao_str_list()) -> any().
xao_optimize_program_guarded_ex(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, Dir, LibDirs) ->
    xao_optimize_program_guarded_res(
        Forms,
        Laws,
        MaxIters,
        NodeCap,
        RequireLeanCert,
        xao_mg_resolve(Forms, Dir, LibDirs)
    ).

%% Protect, optimize, and restore using entry directory dir with no additional --lib-dir search roots.
% !caps: (!fs-ro !try)
% -spec xao_optimize_program_guarded(list(any()), any(), integer(), integer(), boolean(), string()) -> any().
xao_optimize_program_guarded(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, Dir) ->
    xao_optimize_program_guarded_ex(Forms, Laws, MaxIters, NodeCap, RequireLeanCert, Dir, nil).

%% one stderr note per custom law (not a built-in) that the differential check cannot evaluate
% !caps: (!io !fs)
% -spec xao_law_notes_loop(list(list()), xao_sym_set()) -> any().
xao_law_notes_loop(Laws, Bmap) ->
    case (Laws =:= nil orelse Laws =:= []) of
        true -> nil;
        false ->
            case maps:is_key(xao_law_name(al_car(Laws)), Bmap) of
                true -> nil;
                false -> xao_law_unchecked_note(al_car(Laws))
            end,
            xao_law_notes_loop(al_cdr(Laws), Bmap)
    end.

%% Format the single-line OPT summary showing defun, rewrite, verified, custom, AST-node, and timing stats.
% -spec xao_format_stats(integer(), integer(), integer(), integer(), boolean(), integer(), integer(), integer()) -> string().
xao_format_stats(Dcnt, Rcnt, Vcnt, Ucnt, Custom, Onodes, Nnodes, Ms) ->
    ("OPT defuns=" ++ al_str(Dcnt) ++ " rewritten=" ++ al_str(Rcnt) ++ " verified=" ++ al_str(Vcnt) ++ case al_truthy(Custom) of
    true -> (" unverified_custom=" ++ al_str(Ucnt));
    false -> ""
end ++ " orig_nodes=" ++ al_str(Onodes) ++ " opt_nodes=" ++ al_str(Nnodes) ++ " ms=" ++ al_str(Ms)).

%% CLI reader: parse a file, resolve its imports once, then reject dotted code and malformed ->> outside known
%% macro-call arguments (precise unless the guard keeps the program verbatim); returns (t . #(forms res)) or (nil . msg).
% !caps: (!fs-ro !try)
% -spec xao_parse_program_file(string(), xao_str_list()) -> {boolean(), any()}.
xao_parse_program_file(InPath, LibDirs) ->
    Rd = al_try(fun() -> read_file(InPath) end),
    case (not (al_at(Rd, 0) =:= ok)) of
        true -> al_cons(nil, ("cannot read file: " ++ InPath));
        false ->
            Src = al_at(Rd, 1),
            R = xao_parse_program_raw(Src),
            case al_null(al_car(R)) of
                true -> al_cons(nil, ("parse error in " ++ InPath ++ ": " ++ al_cdr(R)));
                false ->
                    Forms = al_cdr(R),
                    Res = xao_mg_resolve(Forms, xao_dirname(InPath), LibDirs),
                    Err = xao_check_res(Forms, Src, Res),
                    case (Err =:= nil orelse Err =:= []) of
                        true -> al_cons(true, al_vec([Forms, Res]));
                        false -> al_cons(nil, ("parse error in " ++ InPath ++ ": " ++ Err))
                    end
            end
    end.

%% Return true when `p` contains ASCII control bytes unsafe in file paths.
% local
% -spec xao_path_bad_ctrl_p(string(), integer(), integer()) -> boolean().
xao_path_bad_ctrl_p(P, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            C = al_at(P, I),
            ((C < 32) orelse (C =:= 127))
        end) of
            true -> true;
            false -> xao_path_bad_ctrl_p(P, al_wrap((I + 1)), N)
        end
    end.

%% Strip trailing slashes from a path while preserving `"/"`.
% local
% -spec xao_strip_slashes(string(), integer()) -> string().
xao_strip_slashes(P, N) ->
    case ((N > 1) andalso (al_at(P, al_wrap((N - 1))) =:= 47)) of
        true -> xao_strip_slashes(P, al_wrap((N - 1)));
        false -> al_sub(P, 0, N)
    end.

%% Walk every prefix component of `p` via `sys-lstat` and return the first symlinked prefix, or nil.
% local
% !caps: (!fs-ro !try)
% -spec xao_out_symlink_hit_loop(string(), integer(), integer()) -> any().
xao_out_symlink_hit_loop(P, I, N) ->
    case (I > N) of
        true -> nil;
        false -> case ((I < N) andalso (not (al_at(P, I) =:= 47))) of
            true -> xao_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
            false -> Pfx = al_sub(P, 0, I),
            case ((al_len(Pfx) =:= 0) orelse (Pfx =:= ".") orelse (Pfx =:= "..")) of
                true -> xao_out_symlink_hit_loop(P, al_wrap((I + 1)), N);
                false ->
                    Lr = al_try(fun() -> sys_lstat(Pfx) end),
                    St = case ((is_tuple(Lr) andalso element(1, Lr) =:= al_vec) andalso (al_at(Lr, 0) =:= ok)) of
                        true -> al_at(Lr, 1);
                        false -> nil
                    end,
                    case ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 40960)) of
                        true -> Pfx;
                        false -> xao_out_symlink_hit_loop(P, al_wrap((I + 1)), N)
                    end
            end
        end
    end.

%% Validate an output path (`--out` or `--emit-lean-proof`) against control bytes, symlinks, directories, and non-regular files (e.g. FIFOs).
% local
% !caps: (!fs-ro !try)
% -spec xao_validate_out_path(string(), any()) -> any().
xao_validate_out_path(Flag, OutPath) ->
    case (OutPath =:= nil orelse OutPath =:= []) of
        true -> nil;
        false -> case ((al_len(OutPath) =:= 0) orelse al_truthy(xao_path_bad_ctrl_p(OutPath, 0, al_len(OutPath)))) of
            true -> ("invalid " ++ Flag ++ " path: " ++ OutPath);
            false -> P = xao_strip_slashes(OutPath, al_len(OutPath)),
            Shit = xao_out_symlink_hit_loop(
                P,
                case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
                    true -> 1;
                    false -> 0
                end,
                al_len(P)
            ),
            case (not (Shit =:= nil orelse Shit =:= [])) of
                true -> ("Security error: refusing symlinked " ++ Flag ++ " path: " ++ Shit);
                false -> Sr = al_try(fun() -> sys_stat(OutPath) end),
                St = case ((is_tuple(Sr) andalso element(1, Sr) =:= al_vec) andalso (al_at(Sr, 0) =:= ok)) of
                    true -> al_at(Sr, 1);
                    false -> nil
                end,
                case (St =:= nil orelse St =:= []) of
                    true -> nil;
                    false -> case al_truthy(al_nth(3, St)) of
                        true -> (Flag ++ " path is a directory: " ++ OutPath);
                        false -> case ((not ((al_nth(2, St) band 61440) =:= 32768)) andalso (not (OutPath =:= "/dev/null"))) of
                            true -> (Flag ++ " path is not a regular file: " ++ OutPath);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Lexically normalize path `p`, collapsing repeated `/`, `.`, and `..` segments for non-existent path alias detection.
% local
% -spec xao_norm_path_loop(string(), integer(), integer(), integer(), boolean(), list(string())) -> list(string()).
xao_norm_path_loop(P, I, N, SegStart, AbsP, Acc) ->
    case (I > N) of
        true -> lists:reverse(Acc);
        false -> case ((I < N) andalso (not (al_at(P, I) =:= 47))) of
            true -> xao_norm_path_loop(P, al_wrap((I + 1)), N, SegStart, AbsP, Acc);
            false -> Seg = al_sub(P, SegStart, I),
            xao_norm_path_loop(
                P,
                al_wrap((I + 1)),
                N,
                al_wrap((I + 1)),
                AbsP,
                case ((al_len(Seg) =:= 0) orelse (Seg =:= ".")) of
                    true -> Acc;
                    false -> case (Seg =:= "..") of
                        true -> case ((is_list(Acc) andalso Acc =/= []) andalso (not (al_car(Acc) =:= ".."))) of
                            true -> al_cdr(Acc);
                            false -> case al_truthy(AbsP) of
                                true -> Acc;
                                false -> al_cons("..", Acc)
                            end
                        end;
                        false -> al_cons(Seg, Acc)
                    end
                end
            )
        end
    end.

%% Return a canonically formatted lexical path (anchored at CWD when relative) for comparing output paths before either exists.
% local
% !caps: (!fs-ro !try)
% -spec xao_norm_path(string()) -> string().
xao_norm_path(P) ->
    RawAbs = ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)),
    Cr = case al_truthy(RawAbs) of
        true -> nil;
        false -> al_try(fun() -> sys_getcwd() end)
    end,
    Cwd = case ((is_tuple(Cr) andalso element(1, Cr) =:= al_vec) andalso
        (al_at(Cr, 0) =:= ok) andalso
        is_list(al_at(Cr, 1)) andalso
        (al_len(al_at(Cr, 1)) > 0) andalso
        (al_at(al_at(Cr, 1), 0) =:= 47)) of
        true -> al_at(Cr, 1);
        false -> nil
    end,
    Full = case ((not al_truthy(RawAbs)) andalso (not (Cwd =:= nil orelse Cwd =:= []))) of
        true -> (Cwd ++ "/" ++ P);
        false -> P
    end,
    AbsP = case RawAbs of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (not (Cwd =:= nil orelse Cwd =:= []))
    end,
    Segs = xao_norm_path_loop(Full, 0, al_len(Full), 0, AbsP, nil),
    Joined = string_join(Segs, "/"),
    case al_truthy(AbsP) of
        true -> ("/" ++ Joined);
        false -> case (al_len(Joined) =:= 0) of
            true -> ".";
            false -> Joined
        end
    end.

%% Return true when two paths alias each other (lexically after normalization, or same existing inode via `-ef`).
% local
% !caps: (!fs-ro !exec !try)
% -spec xao_same_file_p(string(), string()) -> boolean().
xao_same_file_p(A, B) ->
    case (xao_norm_path(A) =:= xao_norm_path(B)) of
        true -> true;
        false ->
            Ra = al_try(fun() -> sys_stat(A) end),
            Rb = al_try(fun() -> sys_stat(B) end),
            Sa = case ((is_tuple(Ra) andalso element(1, Ra) =:= al_vec) andalso (al_at(Ra, 0) =:= ok)) of
                true -> al_at(Ra, 1);
                false -> nil
            end,
            Sb = case ((is_tuple(Rb) andalso element(1, Rb) =:= al_vec) andalso (al_at(Rb, 0) =:= ok)) of
                true -> al_at(Rb, 1);
                false -> nil
            end,
            case ((Sa =:= nil orelse Sa =:= []) orelse (Sb =:= nil orelse Sb =:= [])) of
                true -> nil;
                false -> case ((not (al_nth(0, Sa) =:= al_nth(0, Sb))) orelse
                    (not (al_nth(1, Sa) =:= al_nth(1, Sb))) orelse
                    (not (al_nth(2, Sa) =:= al_nth(2, Sb)))) of
                    true -> nil;
                    false -> (al_car(sys_exec(["/bin/sh", "-c", "[ \"$1\" -ef \"$2\" ]", "_", A, B], "")) =:= 0)
                end
            end
    end.

%% Refuse output paths that alias the input file, the custom laws file, or each other.
% local
% !caps: (!fs-ro !exec !try)
xao_validate_out_aliases(OutPath, LeanProofPath, InPath, LawsPath) ->
    case ((not (OutPath =:= nil orelse OutPath =:= [])) andalso
        (not (InPath =:= nil orelse InPath =:= [])) andalso
        al_truthy(xao_same_file_p(OutPath, InPath))) of
        true -> ("refusing to overwrite input file: " ++ OutPath);
        false -> case ((not (LeanProofPath =:= nil orelse LeanProofPath =:= [])) andalso
            (not (InPath =:= nil orelse InPath =:= [])) andalso
            al_truthy(xao_same_file_p(LeanProofPath, InPath))) of
            true -> ("refusing to overwrite input file: " ++ LeanProofPath);
            false -> case ((not (OutPath =:= nil orelse OutPath =:= [])) andalso
                (not (LawsPath =:= nil orelse LawsPath =:= [])) andalso
                al_truthy(xao_same_file_p(OutPath, LawsPath))) of
                true -> ("refusing to overwrite laws file: " ++ OutPath);
                false -> case ((not (LeanProofPath =:= nil orelse LeanProofPath =:= [])) andalso
                    (not (LawsPath =:= nil orelse LawsPath =:= [])) andalso
                    al_truthy(xao_same_file_p(LeanProofPath, LawsPath))) of
                    true -> ("refusing to overwrite laws file: " ++ LeanProofPath);
                    false -> case ((not (OutPath =:= nil orelse OutPath =:= [])) andalso
                        (not (LeanProofPath =:= nil orelse LeanProofPath =:= [])) andalso
                        al_truthy(xao_same_file_p(OutPath, LeanProofPath))) of
                        true -> ("--out and --emit-lean-proof must not refer to the same file: " ++ OutPath);
                        false -> nil
                    end
                end
            end
        end
    end.

%% Safely write `text` to `out-path` under `xa-try`, returning nil on success or an error message string.
% local
% !caps: (!fs !try)
% -spec xao_safe_write_file(string(), string()) -> any().
xao_safe_write_file(OutPath, Text) ->
    Wr = al_try(fun() -> write_file(OutPath, Text) end),
    case ((is_tuple(Wr) andalso element(1, Wr) =:= al_vec) andalso (al_at(Wr, 0) =:= ok)) of
        true -> nil;
        false -> ("cannot write output file: " ++ OutPath)
    end.

%% Driver for --file mode: load laws, parse program, run guarded optimization, emit Lean cert, write output and stats.
% !caps: (!io !fs !exec !try)
% -spec xao_run_optimize_file(xao_opts_map()) -> integer().
xao_run_optimize_file(Opts) ->
    InPath = maps:get("file", Opts, nil),
    LawsPath = maps:get("laws", Opts, nil),
    LeanProofPath = maps:get("emit-lean-proof", Opts, nil),
    OutPath = maps:get("out", Opts, nil),
    LibDirs = lists:reverse(maps:get("lib-dirs", Opts, nil)),
    LibErr = xao_validate_lib_dirs(LibDirs),
    OutErr = case xao_validate_out_path("--out", OutPath) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xao_validate_out_path("--emit-lean-proof", LeanProofPath) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xao_validate_out_aliases(OutPath, LeanProofPath, InPath, LawsPath)
            end
    end,
    case (InPath =:= nil orelse InPath =:= []) of
        true -> xao_err("missing --file <in.aln> (or pass --self-test / --list-builtin-laws / --help)");
        false -> case (not (LibErr =:= nil orelse LibErr =:= [])) of
            true -> xao_err(LibErr);
            false -> case (not (OutErr =:= nil orelse OutErr =:= [])) of
                true -> xao_err(OutErr);
                false -> case ((not (LawsPath =:= nil orelse LawsPath =:= [])) andalso
                    (not (LeanProofPath =:= nil orelse LeanProofPath =:= []))) of
                    true -> xao_err("--laws cannot be combined with --emit-lean-proof: custom uncertified laws cannot be emitted into a Lean 4 certificate");
                    false -> case (not al_truthy(xao_mod_file_p(InPath))) of
                        true -> xao_err(("input file not found: " ++ InPath));
                        false -> T0 = sys_time_ns(),
                        BaseLaws = xao_builtin_laws(),
                        xao_let_ok_or(
                            'xao-err',
                            (laws(
                                case (LawsPath =:= nil orelse LawsPath =:= []) of
                                    true -> al_cons(true, BaseLaws);
                                    false -> xao_let_ok((claws(xao_load_laws_file(LawsPath)))(), al_cons(true, xao_append_fast(BaseLaws, claws)))
                                end
                            ))(pf(xao_parse_program_file(InPath, LibDirs))),
                            begin
                                Iters = maps:get("iters", Opts, nil),
                                Ncap = maps:get("node-cap", Opts, nil),
                                WantStats = maps:get("stats", Opts, nil),
                                {values, Oforms, Sv, Crecs} = xao_optimize_program_guarded_res_lg(
                                    al_at(pf, 0),
                                    laws,
                                    Iters,
                                    Ncap,
                                    (not (LeanProofPath =:= nil orelse LeanProofPath =:= [])),
                                    al_at(pf, 1),
                                    ((LeanProofPath =:= nil orelse LeanProofPath =:= []) andalso
                                        (not al_truthy(maps:get("equiv-orig", Opts, nil))))
                                ),
                                Dcnt = al_at(Sv, 0),
                                Rcnt = al_at(Sv, 1),
                                Vcnt = al_at(Sv, 2),
                                Onodes = al_at(Sv, 3),
                                Nnodes = al_at(Sv, 4),
                                OutTxt = xao_format_out(Oforms),
                                Ms = xao_ms_since(T0),
                                StLine = xao_format_stats(
                                    Dcnt,
                                    Rcnt,
                                    Vcnt,
                                    al_at(Sv, 5),
                                    (not (LawsPath =:= nil orelse LawsPath =:= [])),
                                    Onodes,
                                    Nnodes,
                                    Ms
                                ),
                                case (not (LawsPath =:= nil orelse LawsPath =:= [])) of
                                    true -> xao_law_notes_loop(laws, xao_builtin_law_names_map());
                                    false -> nil
                                end,
                                case (not (LawsPath =:= nil orelse LawsPath =:= [])) of
                                    true -> xao_write_stderr(("alien-opt: warning: custom laws from " ++ LawsPath ++ " are TRUSTED, not proven (only a randomised integer sanity check ran); rewrites that use them are reported as unverified_custom=" ++ al_str(al_at(Sv, 5)) ++ ", not verified\n"));
                                    false -> nil
                                end,
                                Lerr = case (not (LeanProofPath =:= nil orelse LeanProofPath =:= [])) of
                                    true -> xao_safe_write_file(LeanProofPath, xao_emit_lean_proof_text(Crecs, laws));
                                    false -> nil
                                end,
                                case (not (Lerr =:= nil orelse Lerr =:= [])) of
                                    true -> xao_err(Lerr);
                                    false -> case (not (OutPath =:= nil orelse OutPath =:= [])) of
                                        true -> Werr = xao_safe_write_file(OutPath, OutTxt),
                                        case (not (Werr =:= nil orelse Werr =:= [])) of
                                            true -> xao_err(Werr);
                                            false ->
                                                case al_truthy(WantStats) of
                                                    true -> print(StLine);
                                                    false -> nil
                                                end,
                                                0
                                        end;
                                        false -> xao_write_stdout(OutTxt),
                                        case al_truthy(WantStats) of
                                            true -> xao_write_stderr((StLine ++ "\n"));
                                            false -> nil
                                        end,
                                        0
                                    end
                                end
                            end
                        )
                    end
                end
            end
        end
    end.

%% Return an error message when `--self-test` is combined with optimization or law-listing options.
% local
% -spec xao_self_test_conflict_p(xao_opts_map()) -> boolean().
xao_self_test_conflict_p(Opts) ->
    case (not al_null(maps:get("file", Opts, nil))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not al_null(maps:get("out", Opts, nil))) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (not al_null(maps:get("laws", Opts, nil))) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (not al_null(maps:get("emit-lean-proof", Opts, nil))) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (not al_null(maps:get("lib-dirs", Opts, nil))) of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case maps:get("stats", Opts, nil) of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case maps:get("equiv-orig", Opts, nil) of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (not al_null(maps:get("self-test-in", Opts, nil))) of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case maps:get("list-builtin-laws", Opts, nil) of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            maps:get("list-builtin-law-definitions", Opts, nil)
                                                                    end
                                                            end
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Exported CLI entrypoint dispatching help, built-in law listing, self-test, and file optimization modes.
% !caps: (!io !fs !exec !actors !try)
xa_cli_main() ->
    Argv = sys_argv(),
    Args = case (Argv =:= nil orelse Argv =:= []) of
        true -> nil;
        false -> al_cdr(Argv)
    end,
    case (Args =:= nil orelse Args =:= []) of
        true -> xao_err("no arguments given (use --help for usage)");
        false ->
            xao_let_ok_or(
                'xao-err',
                (opts(xao_parse_args_loop(Args, xao_default_opts())))(),
                case al_truthy(maps:get("help", opts, nil)) of
                    true -> xao_print_help();
                    false -> case al_truthy(maps:get("self-test", opts, nil)) of
                        true -> case al_truthy(xao_self_test_conflict_p(opts)) of
                            true -> xao_err("--self-test cannot be combined with optimization or law-listing options");
                            false -> xao_run_self_test()
                        end;
                        false -> case al_truthy(maps:get("list-builtin-law-definitions", opts, nil)) of
                            true -> xao_list_builtin_laws(true);
                            false -> case al_truthy(maps:get("list-builtin-laws", opts, nil)) of
                                true -> xao_list_builtin_laws(nil);
                                false -> case al_truthy(maps:get("self-test-in", opts, nil)) of
                                    true -> xao_run_self_test_in_guarded(maps:get("self-test-in", opts, nil));
                                    false -> xao_run_optimize_file(opts)
                                end
                            end
                        end
                    end
                end
            )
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

