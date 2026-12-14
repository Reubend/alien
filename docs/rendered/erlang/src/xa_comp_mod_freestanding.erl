% [Alien pure view (erlang) | 195 fns, 0 structs | 8 effectful]
-module(alien_mod).
-export([xa_fs_argv_freestanding_p/1, xa_fs_audit_lmod/5, xa_fs_audit_mir/7, xa_fs_compile_cli/1]).

%% Return true when `av` names a freestanding target (`--target x86-64-none` / `aarch64-none` or alias).
xa_fs_argv_freestanding_p(Av) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> nil;
        false -> case ((al_car(Av) =:= "--target") andalso al_pairp(al_cdr(Av))) of
            true -> Td = xa_tgt_lookup(al_car(al_cdr(Av))),
            case ((is_list(Td) andalso Td =/= []) andalso al_truthy(xa_tgt_freestanding_p(Td))) of
                true -> true;
                false -> xa_fs_argv_freestanding_p(al_cdr(al_cdr(Av)))
            end;
            false -> xa_fs_argv_freestanding_p(al_cdr(Av))
        end
    end.

%% True when string `s` starts with prefix `pfx`.
% local
xa_fs_pfx_p(S, Pfx) ->
    N = al_len(Pfx),
    ((al_len(S) >= N) andalso (al_sub(S, 0, N) =:= Pfx)).

%% True when string `s` ends with suffix `sfx`.
% local
xa_fs_sfx_p(S, Sfx) ->
    N = al_len(S),
    M = al_len(Sfx),
    ((N >= M) andalso (al_sub(S, al_wrap((N - M)), N) =:= Sfx)).

%% Split non-empty string `s` by ASCII byte `sep`, rejecting empty segments unless `allow-empty` is true.
% local
xa_fs_split_byte_loop(S, I, Start, N, Sep, AllowEmpty, Acc) ->
    case (I >= N) of
        true -> Part = al_sub(S, Start, N),
        case ((not al_truthy(AllowEmpty)) andalso (al_len(Part) =:= 0)) of
            true -> nil;
            false -> lists:reverse(al_cons(Part, Acc))
        end;
        false -> case (al_at(S, I) =:= Sep) of
            true -> Part_1 = al_sub(S, Start, I),
            case ((not al_truthy(AllowEmpty)) andalso (al_len(Part_1) =:= 0)) of
                true -> nil;
                false ->
                    xa_fs_split_byte_loop(
                        S,
                        al_wrap((I + 1)),
                        al_wrap((I + 1)),
                        N,
                        Sep,
                        AllowEmpty,
                        al_cons(Part_1, Acc)
                    )
            end;
            false -> xa_fs_split_byte_loop(S, al_wrap((I + 1)), Start, N, Sep, AllowEmpty, Acc)
        end
    end.

%% Split string `s` on byte `sep`, returning a list of segments or `nil` on invalid empty segment.
% local
xa_fs_split_byte(S, Sep, AllowEmpty) ->
    case (al_len(S) =:= 0) of
        true ->
            case al_truthy(AllowEmpty) of
                true -> nil;
                false -> nil
            end;
        false -> xa_fs_split_byte_loop(S, 0, 0, al_len(S), Sep, AllowEmpty, nil)
    end.

%% Join list of strings `xs` with separator `sep` using tail-recursive accumulation.
% local
xa_fs_join(Xs, Sep, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            xa_fs_join(
                al_cdr(Xs),
                Sep,
                case (Acc =:= nil orelse Acc =:= []) of
                    true -> al_cons(al_car(Xs), Acc);
                    false -> [al_car(Xs) | al_cons(Sep, Acc)]
                end
            )
    end.

%% Parse unsigned arbitrary-precision decimal integer from `s[i..n)`, returning nil on bad byte.
% local
xa_fs_parse_dec(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xa_fs_parse_dec(S, al_wrap((I + 1)), N, ((Acc * 10) + al_wrap((C - 48))));
                false -> nil
            end
    end.

%% Parse unsigned arbitrary-precision hex integer from `s[i..n)`, returning nil on bad byte.
% local
xa_fs_parse_hex(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            D = case ((C >= 48) andalso (C =< 57)) of
                true -> al_wrap((C - 48));
                false -> case ((C >= 65) andalso (C =< 70)) of
                    true -> al_wrap((C - 55));
                    false -> case ((C >= 97) andalso (C =< 102)) of
                        true -> al_wrap((C - 87));
                        false -> -1
                    end
                end
            end,
            case (D < 0) of
                true -> nil;
                false -> xa_fs_parse_hex(S, al_wrap((I + 1)), N, ((Acc * 16) + D))
            end
    end.

%% Parse decimal or `0x`/`0X` hex unsigned 64-bit integer from `raw`, failing closed with `flag` context.
% local
xa_fs_parse_u64(Raw, Flag) ->
    N = case is_list(Raw) of
        true -> al_len(Raw);
        false -> 0
    end,
    V = case (N =:= 0) of
        true -> nil;
        false -> case ((N > 2) andalso
            (al_at(Raw, 0) =:= 48) andalso
            ((al_at(Raw, 1) =:= 120) orelse (al_at(Raw, 1) =:= 88))) of
            true -> xa_fs_parse_hex(Raw, 2, N, 0);
            false -> xa_fs_parse_dec(Raw, 0, N, 0)
        end
    end,
    case ((V =:= nil orelse V =:= []) orelse (V < 0) orelse (V > 18446744073709551615)) of
        true -> error(("freestanding: invalid u64 value for " ++ (Flag ++ (": " ++ al_str(Raw)))));
        false -> V
    end.

%% True when every byte of `s` satisfies ASCII class `kind`: `'sym` `[A-Za-z0-9_.-]`, `'cident` `[A-Za-z0-9_]`, `'sec` `[.A-Za-z0-9_-]`.
% local
xa_fs_chars_ok_loop(S, I, N, Kind) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            Alnum = (((C >= 48) andalso (C =< 57)) orelse
                ((C >= 65) andalso (C =< 90)) orelse
                ((C >= 97) andalso (C =< 122))),
            Ok = case (Kind =:= cident) of
                true -> case Alnum of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (C =:= 95) end;
                false -> case (Kind =:= sym) of
                    true -> case Alnum of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            ((C =:= 95) orelse (C =:= 46) orelse (C =:= 45))
                    end;
                    false -> case Alnum of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            ((C =:= 95) orelse (C =:= 46) orelse (C =:= 45))
                    end
                end
            end,
            case al_truthy(Ok) of
                true -> xa_fs_chars_ok_loop(S, al_wrap((I + 1)), N, Kind);
                false -> nil
            end
    end.

%% True when byte `c` is an ASCII letter `[A-Za-z]`.
% local
xa_fs_alpha_p(C) ->
    (((C >= 65) andalso (C =< 90)) orelse ((C >= 97) andalso (C =< 122))).

%% Store a single-valued CLI option in `opts`, rejecting missing values or duplicate specifications.
% local
xa_fs_put_once(Opts, Key, Rest, Flag) ->
    case (Rest =:= nil orelse Rest =:= []) of
        true -> error(("freestanding: missing value for " ++ Flag));
        false -> case maps:is_key(Key, Opts) of
            true -> error(("freestanding: duplicate option " ++ Flag));
            false -> al_put(Opts, Key, al_car(Rest))
        end
    end.

%% Parse freestanding CLI argv against the strict Section 2.2 positive option allowlist.
% local
xa_fs_parse_cli(Av, Opts) ->
    case (Av =:= nil orelse Av =:= []) of
        true -> Opts;
        false ->
            A = al_car(Av),
            Rest = al_cdr(Av),
            case (A =:= "--target") of
                true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "target", Rest, A));
                false -> case (A =:= "--alien-s") of
                    true -> xa_fs_parse_cli(Rest, al_put(Opts, "alien-s", true));
                    false -> case (A =:= "--file") of
                        true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "file", Rest, A));
                        false -> case (A =:= "--quoted-def") of
                            true -> case (Rest =:= nil orelse Rest =:= []) of
                                true -> error("freestanding: missing value for --quoted-def");
                                false ->
                                    Parts = xa_fs_split_byte(al_car(Rest), 44, nil),
                                    case (Parts =:= nil orelse Parts =:= []) of
                                        true -> error(("freestanding: invalid --quoted-def value: " ++ al_car(Rest)));
                                        false ->
                                            xa_fs_parse_cli(
                                                al_cdr(Rest),
                                                al_put(Opts, "quoted-defs", xa_append_fast(
                                                    case maps:is_key("quoted-defs", Opts) of
                                                        true -> maps:get("quoted-defs", Opts, nil);
                                                        false -> nil
                                                    end,
                                                    Parts
                                                ))
                                            )
                                    end
                            end;
                            false -> case (A =:= "-O1") of
                                true -> xa_fs_parse_cli(Rest, al_put(Opts, "o2", nil));
                                false -> case (A =:= "-O2") of
                                    true -> xa_fs_parse_cli(Rest, al_put(Opts, "o2", true));
                                    false -> case (A =:= "--caps") of
                                        true -> case ((Rest =:= nil orelse Rest =:= []) orelse (not (al_car(Rest) =:= "none"))) of
                                            true ->
                                                error(("freestanding: only --caps none is permitted, got: " ++ case (Rest =:= nil orelse Rest =:= []) of
    true -> "<missing>";
    false -> al_car(Rest)
end));
                                            false -> xa_fs_parse_cli(al_cdr(Rest), al_put(Opts, "caps", "none"))
                                        end;
                                        false -> case (A =:= "--out-obj") of
                                            true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "out-obj", Rest, A));
                                            false -> case (A =:= "--out-elf") of
                                                true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "out-elf", Rest, A));
                                                false -> case (A =:= "--out-bin") of
                                                    true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "out-bin", Rest, A));
                                                    false -> case (A =:= "--emit-header") of
                                                        true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "emit-header", Rest, A));
                                                        false -> case (A =:= "--emit-symmap") of
                                                            true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "emit-symmap", Rest, A));
                                                            false -> case (A =:= "--emit-mir") of
                                                                true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "emit-mir", Rest, A));
                                                                false -> case (A =:= "--base-addr") of
                                                                    true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "base-addr", Rest, A));
                                                                    false -> case (A =:= "--phys-addr") of
                                                                        true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "phys-addr", Rest, A));
                                                                        false -> case (A =:= "--entry") of
                                                                            true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "entry", Rest, A));
                                                                            false -> case (A =:= "--section") of
                                                                                true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "section", Rest, A));
                                                                                false -> case (A =:= "--sym-prefix") of
                                                                                    true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "sym-prefix", Rest, A));
                                                                                    false -> case (A =:= "--leaf-align") of
                                                                                        true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "leaf-align", Rest, A));
                                                                                        false -> case (A =:= "--trap-mode") of
                                                                                            true -> xa_fs_parse_cli(al_cdr(Rest), xa_fs_put_once(Opts, "trap-mode", Rest, A));
                                                                                            false -> case (A =:= "--allow-priv-isa") of
                                                                                                true -> xa_fs_parse_cli(Rest, al_put(Opts, "allow-priv-isa", true));
                                                                                                false -> case (A =:= "--allow-fp-simd") of
                                                                                                    true -> xa_fs_parse_cli(Rest, al_put(Opts, "allow-fp-simd", true));
                                                                                                    false -> case (A =:= "--verify-ir") of
                                                                                                        true -> xa_fs_parse_cli(Rest, al_put(Opts, "verify-ir", true));
                                                                                                        false -> error(("freestanding: unsupported option or argument: " ++ A))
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

%% Validate `--section <name>` against ELF section naming and reserved-section rules.
% local
xa_fs_validate_section(Sec) ->
    case ((not is_list(Sec)) orelse
        (al_len(Sec) < 2) orelse
        (al_len(Sec) > 64) orelse
        (not (al_at(Sec, 0) =:= 46)) orelse
        (not al_truthy(xa_fs_chars_ok_loop(Sec, 0, al_len(Sec), sec)))) of
        true -> error(("freestanding: invalid --section name: " ++ al_str(Sec)));
        false -> case ((Sec =:= ".data") orelse
            (Sec =:= ".bss") orelse
            (Sec =:= ".symtab") orelse
            (Sec =:= ".strtab") orelse
            (Sec =:= ".shstrtab") orelse
            (Sec =:= ".note.GNU-stack") orelse
            al_truthy(xa_fs_pfx_p(Sec, ".rela"))) of
            true -> error(("freestanding: --section collides with reserved ELF section: " ++ Sec));
            false -> Sec
        end
    end.

%% Validate optional `--sym-prefix <pfx>` against identifier syntax and reserved runtime/internal prefixes.
% local
xa_fs_validate_sym_pfx(Pfx) ->
    case ((Pfx =:= nil orelse Pfx =:= []) orelse (al_len(Pfx) =:= 0)) of
        true -> "";
        false -> case ((not al_truthy(xa_fs_alpha_p(al_at(Pfx, 0)))) orelse
            (not al_truthy(xa_fs_chars_ok_loop(Pfx, 0, al_len(Pfx), cident)))) of
            true -> error(("freestanding: invalid --sym-prefix: " ++ Pfx));
            false -> case (al_truthy(xa_fs_pfx_p(Pfx, "_")) orelse
                al_truthy(xa_fs_pfx_p(Pfx, "rt_")) orelse
                al_truthy(xa_fs_pfx_p(Pfx, "xa_")) orelse
                al_truthy(xa_fs_pfx_p(Pfx, "m4b_")) orelse
                al_truthy(xa_fs_pfx_p(Pfx, "acr_")) orelse
                al_truthy(xa_fs_pfx_p(Pfx, "alien_"))) of
                true -> error(("freestanding: --sym-prefix uses reserved prefix: " ++ Pfx));
                false -> Pfx
            end
        end
    end.

%% Validate `--trap-mode <inline|extern|sym:NAME>` and return `(cons mode-kind target-sym)`.
% local
xa_fs_validate_trap_mode(Raw, HasObj, HasElf, HasBin) ->
    Tm = case (Raw =:= nil orelse Raw =:= []) of
        true -> "inline";
        false -> Raw
    end,
    case (Tm =:= "inline") of
        true -> al_cons(inline, "rt_prim_oob");
        false -> case (Tm =:= "extern") of
            true -> case ((not al_truthy(HasObj)) orelse al_truthy(HasElf) orelse al_truthy(HasBin)) of
                true -> error("freestanding: --trap-mode extern is valid only with --out-obj (not --out-elf or --out-bin)");
                false -> al_cons(extern, "rt_prim_oob")
            end;
            false -> case al_truthy(xa_fs_pfx_p(Tm, "sym:")) of
                true -> Nm = al_sub(Tm, 4, al_len(Tm)),
                case ((not al_truthy(HasObj)) orelse al_truthy(HasElf) orelse al_truthy(HasBin)) of
                    true -> error("freestanding: --trap-mode sym:NAME is valid only with --out-obj (not --out-elf or --out-bin)");
                    false -> case ((al_len(Nm) =:= 0) orelse
                        (not (al_truthy(xa_fs_alpha_p(al_at(Nm, 0))) orelse (al_at(Nm, 0) =:= 95))) orelse
                        (not al_truthy(xa_fs_chars_ok_loop(Nm, 0, al_len(Nm), cident)))) of
                        true -> error(("freestanding: invalid --trap-mode symbol name: " ++ Nm));
                        false -> case (al_truthy(xa_fs_pfx_p(Nm, "_")) orelse
                            (al_truthy(xa_fs_pfx_p(Nm, "rt_")) andalso (not (Nm =:= "rt_prim_oob"))) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "xa_")) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "xfn_")) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "xfn:")) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "m4b_")) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "acr_")) orelse
                            al_truthy(xa_fs_pfx_p(Nm, "alien_"))) of
                            true -> error(("freestanding: --trap-mode symbol uses reserved prefix: " ++ Nm));
                            false -> al_cons(sym, Nm)
                        end
                    end
                end;
                false -> error(("freestanding: invalid --trap-mode (expected inline, extern, or sym:NAME): " ++ Tm))
            end
        end
    end.

%% Validate `--leaf-align` (1|4|16|32|64; min 4 on AArch64) and return integer alignment.
% local
xa_fs_validate_leaf_align(Raw, IsA64) ->
    N = case (Raw =:= nil orelse Raw =:= []) of
        true -> 32;
        false -> xa_fs_parse_u64(Raw, "--leaf-align")
    end,
    case (not ((N == 1) orelse (N == 4) orelse (N == 16) orelse (N == 32) orelse (N == 64))) of
        true -> error(("freestanding: --leaf-align must be 1, 4, 16, 32, or 64, got: " ++ al_str(Raw)));
        false -> case (al_truthy(IsA64) andalso (N == 1)) of
            true -> error("freestanding: --leaf-align 1 is invalid on aarch64-none (minimum 4)");
            false -> N
        end
    end.

%% Collapse `.`, `..`, and empty segments in a slash-split absolute path list.
% local
xa_fs_norm_segs(Segs, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "/";
                false -> ("/" ++ xa_fs_join(lists:reverse(Acc), "/", nil))
            end;
        false ->
            S = al_car(Segs),
            case ((al_len(S) =:= 0) orelse (S =:= ".")) of
                true -> xa_fs_norm_segs(al_cdr(Segs), Acc);
                false -> case (S =:= "..") of
                    true -> xa_fs_norm_segs(
                        al_cdr(Segs),
                        case (Acc =:= nil orelse Acc =:= []) of
                            true -> nil;
                            false -> al_cdr(Acc)
                        end
                    );
                    false -> xa_fs_norm_segs(al_cdr(Segs), al_cons(S, Acc))
                end
            end
    end.

%% Find the last `/` index in `s`, or `-1` if absent.
% local
xa_fs_last_slash(S, I, Last) ->
    case (I >= al_len(S)) of
        true -> Last;
        false ->
            xa_fs_last_slash(
                S,
                al_wrap((I + 1)),
                case (al_at(S, I) =:= 47) of
                    true -> I;
                    false -> Last
                end
            )
    end.

%% Try to resolve symlink target of `p` via `sys-readlink` up to `fuel` hops, returning normalized path.
% local
% !caps: (!fs-ro !try)
xa_fs_resolve_link(P, Fuel) ->
    case (Fuel =< 0) of
        true -> P;
        false ->
            R = al_try(fun() -> sys_readlink(P) end),
            case ((not (is_tuple(R) andalso element(1, R) =:= al_vec)) orelse
                (not (al_at(R, 0) =:= ok)) orelse
                (not is_list(al_at(R, 1))) orelse
                (al_len(al_at(R, 1)) =:= 0)) of
                true -> P;
                false ->
                    Tgt = al_at(R, 1),
                    Abs = case (al_at(Tgt, 0) =:= 47) of
                        true -> Tgt;
                        false ->
                            Sl = xa_fs_last_slash(P, 0, -1),
                            (case (Sl =< 0) of
    true -> "/";
    false -> al_sub(P, 0, Sl)
end ++ ("/" ++ Tgt))
                    end,
                    Norm = xa_fs_norm_segs(xa_fs_split_byte(Abs, 47, true), nil),
                    xa_fs_resolve_link(Norm, al_wrap((Fuel - 1)))
            end
    end.

%% Normalize a filesystem path against `cwd`, resolving existing file or parent-directory symlinks.
% local
% !caps: (!fs-ro !try)
xa_fs_canon_path(P, Cwd) ->
    Abs = case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
        true -> P;
        false -> (Cwd ++ ("/" ++ P))
    end,
    Norm = xa_fs_norm_segs(xa_fs_split_byte(Abs, 47, true), nil),
    Sl = xa_fs_last_slash(Norm, 0, -1),
    Dir = case (Sl =< 0) of
        true -> "/";
        false -> al_sub(Norm, 0, Sl)
    end,
    Base = case (Sl < 0) of
        true -> Norm;
        false -> al_sub(Norm, al_wrap((Sl + 1)), al_len(Norm))
    end,
    Rdir = xa_fs_resolve_link(Dir, 8),
    Joined = case (Rdir =:= "/") of
        true -> ("/" ++ Base);
        false -> (Rdir ++ ("/" ++ Base))
    end,
    xa_fs_resolve_link(Joined, 8).

%% Reject any pairwise raw or canonical path collision across input and all output paths.
% local
% !caps: (!fs-ro !try)
xa_fs_check_path_aliases(Pairs, RawM, CanM, Cwd) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> true;
        false ->
            Ent = al_car(Pairs),
            Flag = al_car(Ent),
            P = al_cdr(Ent),
            case ((P =:= nil orelse P =:= []) orelse (al_len(P) =:= 0)) of
                true -> xa_fs_check_path_aliases(al_cdr(Pairs), RawM, CanM, Cwd);
                false ->
                    Cp = xa_fs_canon_path(P, Cwd),
                    case maps:is_key(P, RawM) of
                        true -> error(("freestanding: path alias collision between " ++ (maps:get(P, RawM, nil) ++ (" and " ++ Flag))));
                        false -> case maps:is_key(Cp, CanM) of
                            true -> error(("freestanding: canonical path collision between " ++ (maps:get(Cp, CanM, nil) ++ (" and " ++ Flag))));
                            false -> xa_fs_check_path_aliases(al_cdr(Pairs), al_put(RawM, P, Flag), al_put(CanM, Cp, Flag), Cwd)
                        end
                    end
            end
    end.

%% Index top-level `(def|def-|defun|defun-local <name> ...)` forms in `forms` into `(cons def-map dup-map)`.
% local
xa_fs_index_defs(Forms, Dm, Dups) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Dm, Dups);
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso
                ((al_car(F) =:= def) orelse
                    (al_car(F) =:= 'def-') orelse
                    (al_car(F) =:= defun) orelse
                    (al_car(F) =:= 'defun-local')) andalso
                al_pairp(al_cdr(F)) andalso
                is_atom(al_nth(1, F))) of
                true ->
                    Nm = al_str(al_nth(1, F)),
                    case maps:is_key(Nm, Dm) of
                        true -> xa_fs_index_defs(al_cdr(Forms), Dm, al_put(Dups, Nm, true));
                        false -> xa_fs_index_defs(al_cdr(Forms), al_put(Dm, Nm, F), Dups)
                    end;
                false -> xa_fs_index_defs(al_cdr(Forms), Dm, Dups)
            end
    end.

%% Extract callee names from `(append (<d1>) (<d2>) ...)`, failing closed on any non-0-arg call shape.
% local
xa_fs_qdef_append_args(Args, Acc) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Args),
            case ((is_list(A) andalso A =/= []) andalso is_atom(al_car(A)) andalso al_null(al_cdr(A))) of
                true -> xa_fs_qdef_append_args(al_cdr(Args), al_cons(al_str(al_car(A)), Acc));
                false -> error(("freestanding: --quoted-def append arg must be (<def-name>), got: " ++ al_str(A)))
            end
    end.

%% Push `(name . (depth . vis))` worklist entries in reverse so they pop in exact argument order.
% local
xa_fs_qdef_push_work(Names, Depth, Vis, Stk) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Stk;
        false -> xa_fs_qdef_push_work(al_cdr(Names), Depth, Vis, al_cons([al_car(Names), Depth, Vis], Stk))
    end.

%% Resolve `--quoted-def` names via closed 2-shape syntactic extraction (depth <= 16, expanded forms <= 4096).
% local
xa_fs_extract_qdefs_loop(Stk, Dm, Dups, Cnt, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Stk),
            Nm = al_nth(0, It),
            Depth = al_nth(1, It),
            Vis = al_nth(2, It),
            Rest = al_cdr(Stk),
            case (Depth > 16) of
                true -> error(("freestanding: --quoted-def nesting exceeds depth 16 at " ++ Nm));
                false -> case (Cnt > 4096) of
                    true -> error("freestanding: --quoted-def expanded form count exceeds limit (4096)");
                    false -> case maps:is_key(Nm, Vis) of
                        true -> error(("freestanding: --quoted-def cycle detected at " ++ Nm));
                        false -> case maps:is_key(Nm, Dups) of
                            true -> error(("freestanding: duplicate top-level def for --quoted-def " ++ Nm));
                            false -> case (not maps:is_key(Nm, Dm)) of
                                true -> error(("freestanding: --quoted-def not found: " ++ Nm));
                                false -> F = maps:get(Nm, Dm, nil),
                                OkHdr = case al_truthy(xa_air_proper_list_p(F)) of
                                    true ->
                                        ((xa_list_len(F) =:= 4) andalso al_null(al_nth(2, F)));
                                    false -> nil
                                end,
                                Body = case al_truthy(OkHdr) of
                                    true -> al_nth(3, F);
                                    false -> nil
                                end,
                                case (not al_truthy(OkHdr)) of
                                    true -> error(("freestanding: --quoted-def " ++ (Nm ++ " must have shape (def name () body)")));
                                    false -> case ((is_list(Body) andalso Body =/= []) andalso
                                        (al_car(Body) =:= quote) andalso
                                        al_pairp(al_cdr(Body)) andalso
                                        al_null(al_cdr(al_cdr(Body))) andalso
                                        al_truthy(xa_air_proper_list_p(al_nth(1, Body)))) of
                                        true -> Qs = al_nth(1, Body),
                                        Ncnt = al_wrap((Cnt + xa_list_len(Qs))),
                                        case (Ncnt > 4096) of
                                            true -> error("freestanding: --quoted-def expanded form count exceeds limit (4096)");
                                            false -> xa_fs_extract_qdefs_loop(Rest, Dm, Dups, Ncnt, xa_rev_prepend(Qs, Acc))
                                        end;
                                        false -> case ((is_list(Body) andalso Body =/= []) andalso
                                            (al_car(Body) =:= append) andalso
                                            al_truthy(xa_air_proper_list_p(Body)) andalso
                                            al_pairp(al_cdr(Body))) of
                                            true -> Subs = xa_fs_qdef_append_args(al_cdr(Body), nil),
                                            Ncnt_1 = al_wrap((Cnt + xa_list_len(Subs))),
                                            case (Ncnt_1 > 4096) of
                                                true -> error("freestanding: --quoted-def expansion budget exceeded (4096)");
                                                false ->
                                                    xa_fs_extract_qdefs_loop(
                                                        xa_fs_qdef_push_work(lists:reverse(Subs), al_wrap((Depth + 1)), al_put(Vis, Nm, true), Rest),
                                                        Dm,
                                                        Dups,
                                                        Ncnt_1,
                                                        Acc
                                                    )
                                            end;
                                            false -> error(("freestanding: --quoted-def " ++ (Nm ++ " uses disallowed non-syntactic body")))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Extract Typed Alien-S module forms from parsed `all-forms` in exact `--quoted-def` CLI order.
% local
xa_fs_extract_qdefs(AllForms, Qnames) ->
    Ix = xa_fs_index_defs(AllForms, #{}, #{}),
    Stk = xa_fs_qdef_push_work(lists:reverse(Qnames), 0, #{}, nil),
    xa_fs_extract_qdefs_loop(Stk, al_car(Ix), al_cdr(Ix), 0, nil).

%% Iterative worklist scan rejecting `(popcnt ...)` unless `allow-fp-simd` is true and leaf is non-ISR.
% local
xa_fs_check_popcnt_stk(Stk, LeafNm, IsrP, AllowFpSimd) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not (is_list(X) andalso X =/= [])) of
                true -> xa_fs_check_popcnt_stk(Rest, LeafNm, IsrP, AllowFpSimd);
                false -> case (al_car(X) =:= popcnt) of
                    true -> case al_truthy(IsrP) of
                        true -> error(("freestanding: (popcnt ...) is forbidden in (attrs isr) leaf " ++ LeafNm));
                        false -> case (not al_truthy(AllowFpSimd)) of
                            true -> error(("freestanding: (popcnt ...) requires --allow-fp-simd in leaf " ++ LeafNm));
                            false -> xa_fs_check_popcnt_stk(al_cons(al_cdr(X), Rest), LeafNm, IsrP, AllowFpSimd)
                        end
                    end;
                    false -> xa_fs_check_popcnt_stk([al_car(X) | al_cons(al_cdr(X), Rest)], LeafNm, IsrP, AllowFpSimd)
                end
            end
    end.

%% Parse one `(struct-layout [:packed] Name (field ty) ...)` into `(list name sizeof fields)` where each field is `(fname off w)`.
% local
xa_fs_parse_struct_meta_fields(Fs, PackedP, Off, Maxa, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            Tot = case al_truthy(PackedP) of
                true -> Off;
                false -> xa_air_rt_s_align_up(Off, Maxa)
            end,
            al_cons(Tot, lists:reverse(Acc));
        false ->
            F = al_car(Fs),
            Fnm = xa_air_rt_s_name(al_car(F)),
            W = xa_air_rt_s_field_width(al_nth(1, F)),
            Fa = case al_truthy(PackedP) of
                true -> 1;
                false -> W
            end,
            Aoff = xa_air_rt_s_align_up(Off, Fa),
            Nmaxa = case (Fa > Maxa) of
                true -> Fa;
                false -> Maxa
            end,
            xa_fs_parse_struct_meta_fields(al_cdr(Fs), PackedP, (Aoff + W), Nmaxa, al_cons([Fnm, Aoff, W], Acc))
    end.

%% Parse `(def name (params...) -> i64 ...)` parameter list into `(cons param-specs abi-words)`.
% local
xa_fs_parse_params_meta(Ps, Acc, Words) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_cons(lists:reverse(Acc), Words);
        false ->
            P = al_car(Ps),
            Pnm = xa_air_rt_s_name(al_car(P)),
            Ty = al_nth(1, P),
            case (Ty =:= i64) of
                true -> xa_fs_parse_params_meta(al_cdr(Ps), al_cons([Pnm, i64], Acc), al_wrap((Words + 1)));
                false -> case ((is_list(Ty) andalso Ty =/= []) andalso
                    (al_car(Ty) =:= slice) andalso
                    al_pairp(al_cdr(Ty)) andalso
                    (al_nth(1, Ty) =:= u8)) of
                    true -> MutP = (al_pairp(al_cdr(al_cdr(Ty))) andalso (al_nth(2, Ty) =:= mut)),
                    xa_fs_parse_params_meta(
                        al_cdr(Ps),
                        al_cons([
                            Pnm,
                            case al_truthy(MutP) of
                                true -> 'slice-mut';
                                false -> 'slice-ro'
                            end
                        ], Acc),
                        al_wrap((Words + 2))
                    );
                    false -> error(("freestanding: unsupported parameter type in " ++ Pnm))
                end
            end
    end.

%% Scan Typed Alien-S module forms for popcnt policy, struct metadata, and leaf metadata (`(structs . leaves)`).
% local
xa_fs_scan_src_meta(Forms, SymPfx, AllowFpSimd, StructsAcc, LeavesAcc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(lists:reverse(StructsAcc), lists:reverse(LeavesAcc));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= 'struct-layout')) of
                true -> Rest = al_cdr(F),
                PackedP = ((is_list(Rest) andalso Rest =/= []) andalso
                    is_atom(al_car(Rest)) andalso
                    (al_str(al_car(Rest)) =:= ":packed")),
                After = case al_truthy(PackedP) of
                    true -> al_cdr(Rest);
                    false -> Rest
                end,
                Snm = xa_air_rt_s_name(al_car(After)),
                Fm = xa_fs_parse_struct_meta_fields(al_cdr(After), PackedP, 0, 1, nil),
                xa_fs_scan_src_meta(
                    al_cdr(Forms),
                    SymPfx,
                    AllowFpSimd,
                    al_cons([Snm, al_car(Fm), al_cdr(Fm)], StructsAcc),
                    LeavesAcc
                );
                false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= def) andalso (xa_list_len(F) >= 6)) of
                    true -> RawNm = xa_air_rt_s_name(al_nth(1, F)),
                    EmitNm = (SymPfx ++ RawNm),
                    Pm = xa_fs_parse_params_meta(al_nth(2, F), nil, 0),
                    Ap = xa_air_rt_s_parse_def_attrs(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))),
                    IsrP = al_car(Ap),
                    _Pc = xa_fs_check_popcnt_stk(al_cdr(Ap), RawNm, IsrP, AllowFpSimd),
                    xa_fs_scan_src_meta(
                        al_cdr(Forms),
                        SymPfx,
                        AllowFpSimd,
                        StructsAcc,
                        al_cons([RawNm, EmitNm, al_car(Pm), al_cdr(Pm), IsrP], LeavesAcc)
                    );
                    false -> xa_fs_scan_src_meta(al_cdr(Forms), SymPfx, AllowFpSimd, StructsAcc, LeavesAcc)
                end
            end
    end.

%% True when `s` is non-empty NUL-free printable ASCII matching `[A-Za-z0-9_.-]+`.
% local
xa_fs_elf_sym_ok_p(S) ->
    case is_list(S) of
        true ->
            case (al_len(S) > 0) of true -> xa_fs_chars_ok_loop(S, 0, al_len(S), sym); false -> nil end;
        false -> nil
    end.

%% Unconditionally validate ELF symbol representability and pairwise uniqueness before label assignment.
% local
xa_fs_validate_leaf_syms(Leaves, TrapMode, TrapSym, Seen) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> true;
        false ->
            Lf = al_car(Leaves),
            Raw = al_nth(0, Lf),
            Emit = al_nth(1, Lf),
            case (not al_truthy(xa_fs_elf_sym_ok_p(Raw))) of
                true -> error(("freestanding: leaf name is not a valid ELF symbol ([A-Za-z0-9_.-]+): " ++ Raw));
                false -> case (not al_truthy(xa_fs_elf_sym_ok_p(Emit))) of
                    true -> error(("freestanding: emitted leaf name is not a valid ELF symbol: " ++ Emit));
                    false -> case (Emit =:= "rt_prim_oob") of
                        true -> error("freestanding: emitted leaf name collides with reserved rt_prim_oob");
                        false -> case ((not (TrapMode =:= inline)) andalso (Emit =:= TrapSym)) of
                            true -> error(("freestanding: emitted leaf name collides with --trap-mode target: " ++ TrapSym));
                            false -> case maps:is_key(Emit, Seen) of
                                true -> error(("freestanding: duplicate emitted ELF symbol: " ++ Emit));
                                false -> xa_fs_validate_leaf_syms(al_cdr(Leaves), TrapMode, TrapSym, al_put(Seen, Emit, true))
                            end
                        end
                    end
                end
            end
    end.

%% True when AIR type `ty` is one of the 6 freestanding scalar/pointer/bool types (`i64/i32/i16/i8/ptr/b1`).
% local
xa_fs_air_ty_ok_p(Ty) ->
    S = case is_list(Ty) of
        true -> Ty;
        false -> al_str(Ty)
    end,
    ((S =:= "i64") orelse
        (S =:= "i32") orelse
        (S =:= "i16") orelse
        (S =:= "i8") orelse
        (S =:= "ptr") orelse
        (S =:= "b1")).

%% Verify every `(name type ...)` entry in `ps` has an allowed freestanding AIR-L type.
% local
xa_fs_check_air_tys(Ps, FnNm, Ctx) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false ->
            P = al_car(Ps),
            Ty = case (is_list(P) andalso P =/= []) of
                true -> al_nth(1, P);
                false -> P
            end,
            case al_truthy(xa_fs_air_ty_ok_p(Ty)) of
                true -> xa_fs_check_air_tys(al_cdr(Ps), FnNm, Ctx);
                false -> error(("freestanding AIR-L audit: disallowed type " ++ (al_str(Ty) ++ (" in " ++ (FnNm ++ (" (" ++ (Ctx ++ ")")))))))
            end
    end.

%% True when `op` is in the strict positive freestanding AIR-L ALU/bit/cmp/ptr/mem/atomic/fence allowlist.
% local
xa_fs_air_op_base_p(Op) ->
    ((Op =:= "l.add") orelse
        (Op =:= "l.sub") orelse
        (Op =:= "l.mul") orelse
        (Op =:= "l.umulh") orelse
        (Op =:= "l.mulh") orelse
        (Op =:= "l.neg") orelse
        (Op =:= "l.and") orelse
        (Op =:= "l.or") orelse
        (Op =:= "l.xor") orelse
        (Op =:= "l.not") orelse
        (Op =:= "l.shl") orelse
        (Op =:= "l.shr") orelse
        (Op =:= "l.sar") orelse
        (Op =:= "l.ctz") orelse
        (Op =:= "l.clz") orelse
        (Op =:= "l.bswap") orelse
        (Op =:= "l.zext") orelse
        (Op =:= "l.sext") orelse
        (Op =:= "l.trunc") orelse
        (Op =:= "l.eq") orelse
        (Op =:= "l.ne") orelse
        (Op =:= "l.lt") orelse
        (Op =:= "l.le") orelse
        (Op =:= "l.gt") orelse
        (Op =:= "l.ge") orelse
        (Op =:= "l.ult") orelse
        (Op =:= "l.ule") orelse
        (Op =:= "l.ugt") orelse
        (Op =:= "l.uge") orelse
        (Op =:= "l.select") orelse
        (Op =:= "l.i64.to.ptr") orelse
        (Op =:= "l.ptr.to.i64") orelse
        (Op =:= "l.ptr.add") orelse
        (Op =:= "l.load") orelse
        (Op =:= "l.load.imm") orelse
        (Op =:= "l.loadx") orelse
        (Op =:= "l.store") orelse
        (Op =:= "l.storex") orelse
        (Op =:= "l.load.vol") orelse
        (Op =:= "l.store.vol") orelse
        (Op =:= "l.load.acq") orelse
        (Op =:= "l.store.rel") orelse
        (Op =:= "l.cas") orelse
        (Op =:= "l.xadd") orelse
        (Op =:= "l.fence")).

%% Audit one `l.isa` instruction against `--allow-priv-isa`, target ISA, and AArch64 sysreg allowlist + direction.
% local
xa_fs_audit_lisa(Ins, FnNm, Isa, AllowPrivP) ->
    case (not al_truthy(AllowPrivP)) of
        true -> error(("freestanding AIR-L audit: privileged l.isa requires --allow-priv-isa in " ++ FnNm));
        false ->
            Attrs = xa_air_inst_attrs(Ins),
            Ka = xa_air_v_get_attr(Attrs, "isa"),
            Kind = case ((is_list(Ka) andalso Ka =/= []) andalso is_list(al_cdr(Ka))) of
                true -> al_cdr(Ka);
                false -> ""
            end,
            Info = xa_air_isa_info(Kind),
            WantArch = case (Isa =:= "x86-64") of
                true -> "x64";
                false -> "a64"
            end,
            case ((Info =:= nil orelse Info =:= []) orelse (not (al_nth(0, Info) =:= WantArch))) of
                true -> error(("freestanding AIR-L audit: wrong-target or unknown l.isa " ++ (Kind ++ (" in " ++ FnNm))));
                false -> case (not al_null(al_nth(3, Info))) of
                    true -> Sa = xa_air_v_get_attr(Attrs, "sysreg"),
                    Sn = case ((is_list(Sa) andalso Sa =/= []) andalso is_list(al_cdr(Sa))) of
                        true -> al_cdr(Sa);
                        false -> ""
                    end,
                    Si = xa_air_a64_sysreg_info(Sn),
                    Need = al_nth(3, Info),
                    case (Si =:= nil orelse Si =:= []) of
                        true -> error(("freestanding AIR-L audit: disallowed sysreg " ++ (Sn ++ (" in " ++ FnNm))));
                        false -> case ((Need =:= "r") andalso (al_nth(1, Si) =:= "wo")) of
                            true -> error(("freestanding AIR-L audit: read of write-only sysreg " ++ (Sn ++ (" in " ++ FnNm))));
                            false -> case ((Need =:= "w") andalso (al_nth(1, Si) =:= "ro")) of
                                true -> error(("freestanding AIR-L audit: write to read-only sysreg " ++ (Sn ++ (" in " ++ FnNm))));
                                false -> true
                            end
                        end
                    end;
                    false -> true
                end
            end
    end.

%% Audit all instructions `i..n-1` of one AIR-L block, returning `t` if any `l.isa` was seen (else `has-priv`).
% local
xa_fs_audit_blk_insts(Insts, I, N, FnNm, Isa, IsrP, LeafSet, AllowPrivP, AllowFpSimd, HasPriv) ->
    case (I >= N) of
        true -> HasPriv;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Attrs = xa_air_inst_attrs(Ins),
            _Ty = xa_fs_check_air_tys(xa_air_inst_dsts(Ins), FnNm, Op),
            _Sp = case al_truthy(xa_air_v_has_attr_p(Attrs, "safepoint")) of
                true -> error(("freestanding AIR-L audit: safepoint instruction forbidden in " ++ FnNm));
                false -> true
            end,
            case al_truthy(xa_fs_air_op_base_p(Op)) of
                true -> xa_fs_audit_blk_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    FnNm,
                    Isa,
                    IsrP,
                    LeafSet,
                    AllowPrivP,
                    AllowFpSimd,
                    HasPriv
                );
                false -> case (Op =:= "l.popcnt") of
                    true -> case (al_truthy(AllowFpSimd) andalso (not al_truthy(IsrP))) of
                        true ->
                            xa_fs_audit_blk_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                FnNm,
                                Isa,
                                IsrP,
                                LeafSet,
                                AllowPrivP,
                                AllowFpSimd,
                                HasPriv
                            );
                        false -> error(("freestanding AIR-L audit: l.popcnt forbidden without --allow-fp-simd (or in isr) in " ++ FnNm))
                    end;
                    false -> case (Op =:= "call.rt") of
                        true -> Callee = xa_air_v_callee_name(xa_air_inst_args(Ins)),
                        case (is_list(Callee) andalso maps:is_key(Callee, LeafSet)) of
                            true ->
                                xa_fs_audit_blk_insts(
                                    Insts,
                                    al_wrap((I + 1)),
                                    N,
                                    FnNm,
                                    Isa,
                                    IsrP,
                                    LeafSet,
                                    AllowPrivP,
                                    AllowFpSimd,
                                    HasPriv
                                );
                            false -> error(("freestanding AIR-L audit: external or runtime call.rt forbidden: " ++ (al_str(Callee) ++ (" in " ++ FnNm))))
                        end;
                        false -> case (Op =:= "l.isa") of
                            true -> _Ok = xa_fs_audit_lisa(Ins, FnNm, Isa, AllowPrivP),
                            xa_fs_audit_blk_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                FnNm,
                                Isa,
                                IsrP,
                                LeafSet,
                                AllowPrivP,
                                AllowFpSimd,
                                true
                            );
                            false -> error(("freestanding AIR-L audit: disallowed AIR-L op " ++ (Op ++ (" in " ++ FnNm))))
                        end
                    end
                end
            end
    end.

%% Audit all blocks `i..n-1` of one AIR-L function, enforcing strict terminator allowlist and returning `has-priv`.
% local
xa_fs_audit_fn_blks(Blks, I, N, FnNm, Isa, IsrP, LeafSet, AllowPrivP, AllowFpSimd, HasPriv) ->
    case (I >= N) of
        true -> HasPriv;
        false ->
            Blk = xa_air_v_blk_at(Blks, I),
            _Bp = xa_fs_check_air_tys(xa_air_blk_params(Blk), FnNm, "block-param"),
            Insts = xa_air_blk_insts(Blk),
            Hp1 = xa_fs_audit_blk_insts(
                Insts,
                0,
                xa_air_v_ninsts(Insts),
                FnNm,
                Isa,
                IsrP,
                LeafSet,
                AllowPrivP,
                AllowFpSimd,
                HasPriv
            ),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            Targs = case (Tm =:= nil orelse Tm =:= []) of
                true -> nil;
                false -> xa_air_term_args(Tm)
            end,
            _Tok = case ((Top =:= "ret") orelse (Top =:= "jump") orelse (Top =:= "br")) of
                true -> true;
                false -> case ((Top =:= "trap") andalso
                    (is_list(Targs) andalso Targs =/= []) andalso
                    (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= "bounds")) of
                    true -> true;
                    false -> error(("freestanding AIR-L audit: disallowed terminator " ++ (Top ++ (" in " ++ FnNm))))
                end
            end,
            xa_fs_audit_fn_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                FnNm,
                Isa,
                IsrP,
                LeafSet,
                AllowPrivP,
                AllowFpSimd,
                Hp1
            )
    end.

%% Audit every function in `funcs` and return map `fn-name -> priv-p`.
% local
xa_fs_audit_lmod_fns(Funcs, Isa, LeafSet, AllowPrivP, AllowFpSimd, PrivM) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> PrivM;
        false ->
            Fn = al_car(Funcs),
            FnNm = xa_air_fn_name(Fn),
            Fattrs = xa_air_fn_attrs(Fn),
            IsrP = xa_air_v_has_attr_p(Fattrs, "isr"),
            _A = case (al_truthy(xa_air_v_has_attr_p(Fattrs, "noguard")) andalso
                al_truthy(xa_air_v_has_attr_p(Fattrs, "no-tc")) andalso
                (xa_air_fn_caps(Fn) =:= 0)) of
                true -> true;
                false -> error(("freestanding AIR-L audit: function must be noguard, no-tc, caps=0: " ++ FnNm))
            end,
            _Pt = xa_fs_check_air_tys(xa_air_fn_params(Fn), FnNm, "param"),
            _Rt = xa_fs_check_air_tys(xa_air_fn_rets(Fn), FnNm, "ret"),
            Blks = xa_air_fn_blocks(Fn),
            Hp = xa_fs_audit_fn_blks(
                Blks,
                0,
                xa_air_v_nblks(Blks),
                FnNm,
                Isa,
                IsrP,
                LeafSet,
                AllowPrivP,
                AllowFpSimd,
                nil
            ),
            xa_fs_audit_lmod_fns(al_cdr(Funcs), Isa, LeafSet, AllowPrivP, AllowFpSimd, al_put(PrivM, FnNm, Hp))
    end.

%% Mandatory strict positive freestanding AIR-L audit (Section 2.3); returns map `fn-name -> priv-p`.
xa_fs_audit_lmod(Lmod, Isa, LeafSet, AllowPrivP, AllowFpSimd) ->
    case (not al_null(xa_air_mod_data(Lmod))) of
        true -> error("freestanding AIR-L audit: AIR module data entries are forbidden on freestanding targets");
        false -> xa_fs_audit_lmod_fns(xa_air_mod_funcs(Lmod), Isa, LeafSet, AllowPrivP, AllowFpSimd, #{})
    end.

%% True when x86-64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
% local
xa_fs_x64_op_base_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 3; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 9; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 14; AlCase_1 =:= 18; AlCase_1 =:= 19; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 39; AlCase_1 =:= 40; AlCase_1 =:= 41; AlCase_1 =:= 42; AlCase_1 =:= 43; AlCase_1 =:= 44; AlCase_1 =:= 45; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 67; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 75; AlCase_1 =:= 76; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 136; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 139; AlCase_1 =:= 140; AlCase_1 =:= 141; AlCase_1 =:= 142; AlCase_1 =:= 143; AlCase_1 =:= 144; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183; AlCase_1 =:= 186; AlCase_1 =:= 187; AlCase_1 =:= 188; AlCase_1 =:= 189; AlCase_1 =:= 190; AlCase_1 =:= 191; AlCase_1 =:= 207; AlCase_1 =:= 238; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 248; AlCase_1 =:= 261; AlCase_1 =:= 263 -> true;
        _ -> nil
    end.

%% True when x86-64 opcode `op` is in the opt-in `--allow-priv-isa` lowering matrix (`68`, `103`, `227..237`).
% local
xa_fs_x64_op_priv_p(Op) ->
    ((Op =:= 68) orelse (Op =:= 103) orelse ((Op >= 227) andalso (Op =< 237))).

%% Collect local label definitions `(0 lbl)` inside one x86-64 leaf IR list.
% local
xa_fs_x64_local_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_fs_x64_local_lbls(
                al_cdr(Xs),
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0)) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> M
                end
            )
    end.

%% Compute 16-bit GPR write mask of an allowed freestanding x86-64 MIR instruction.
% local
xa_fs_x64_def_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 14; AlCase_1 =:= 19; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 29; AlCase_1 =:= 30; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 67; AlCase_1 =:= 69; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 139; AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 183; AlCase_1 =:= 187; AlCase_1 =:= 189; AlCase_1 =:= 207; AlCase_1 =:= 235; AlCase_1 =:= 236; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 261 -> al_wrap((1 bsl (al_nth(1, Ins) band 63)));
        AlCase_2 when AlCase_2 =:= 76; AlCase_2 =:= 140; AlCase_2 =:= 145 -> al_wrap((1 bsl (al_nth(2, Ins) band 63)));
        AlCase_3 when AlCase_3 =:= 72; AlCase_3 =:= 73 -> al_wrap((1 bsl (al_nth(3, Ins) band 63)));
        74 -> 1;
        52 -> 4;
        AlCase_4 when AlCase_4 =:= 63; AlCase_4 =:= 64; AlCase_4 =:= 65; AlCase_4 =:= 66; AlCase_4 =:= 68; AlCase_4 =:= 233; AlCase_4 =:= 238 -> 5;
        103 -> 15;
        AlCase_5 when AlCase_5 =:= 227; AlCase_5 =:= 228; AlCase_5 =:= 229 -> 1;
        _ -> 0
    end.

%% Detect x86-64 memory access `(base . disp)` (including indexed ops; indexed `rsp` fails closed) or `nil`.
% local
xa_fs_x64_mem_bd(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 2; AlCase_1 =:= 14; AlCase_1 =:= 38; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 245; AlCase_1 =:= 261 -> al_cons(al_nth(2, Ins), al_nth(3, Ins));
        AlCase_2 when AlCase_2 =:= 3; AlCase_2 =:= 39; AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74; AlCase_2 =:= 136; AlCase_2 =:= 142; AlCase_2 =:= 144 -> al_cons(al_nth(1, Ins), al_nth(2, Ins));
        AlCase_3 when AlCase_3 =:= 40; AlCase_3 =:= 42; AlCase_3 =:= 44; AlCase_3 =:= 120; AlCase_3 =:= 187; AlCase_3 =:= 246; AlCase_3 =:= 247 -> B = al_nth(2, Ins),
        D = xa_idx_disp(Ins),
        case (B =:= 4) of
            true -> al_cons(4, -1);
            false -> al_cons(B, D)
        end;
        AlCase_4 when AlCase_4 =:= 41; AlCase_4 =:= 43; AlCase_4 =:= 45; AlCase_4 =:= 188; AlCase_4 =:= 248 -> B_1 = al_nth(1, Ins),
        D_1 = xa_idx_disp(Ins),
        case (B_1 =:= 4) of
            true -> al_cons(4, -1);
            false -> al_cons(B_1, D_1)
        end;
        190 -> B_2 = al_nth(1, Ins),
        D_2 = al_nth(4, Ins),
        case (B_2 =:= 4) of
            true -> al_cons(4, -1);
            false -> al_cons(B_2, D_2)
        end;
        _ -> nil
    end.

%% Scan x86-64 ISR prologue `(0 lbl) (18 5) (1 5 4) (20 0) [(12 4 N)] [(3 5 off reg)...]`; return `(list max-depth saved-m rest)`.
% local
xa_fs_x64_isr_pro(Xs, Depth, SavedM, Phase) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Depth, SavedM, nil];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Phase =:= 0) andalso (Op =:= 0)) of
                true -> xa_fs_x64_isr_pro(al_cdr(Xs), Depth, SavedM, 0);
                false -> case ((Phase =:= 0) andalso (Ins =:= [18, 5])) of
                    true -> xa_fs_x64_isr_pro(al_cdr(Xs), Depth, SavedM, 1);
                    false -> case ((Phase =:= 1) andalso (Ins =:= [1, 5, 4])) of
                        true -> xa_fs_x64_isr_pro(al_cdr(Xs), 0, SavedM, 2);
                        false -> case ((Phase =:= 2) andalso (Op =:= 20)) of
                            true -> xa_fs_x64_isr_pro(al_cdr(Xs), al_wrap((Depth + 8)), SavedM, 2);
                            false -> case ((Phase =:= 2) andalso (Op =:= 18)) of
                                true -> xa_fs_x64_isr_pro(al_cdr(Xs), al_wrap((Depth + 8)), SavedM, 2);
                                false -> case ((Phase =:= 2) andalso (Op =:= 12) andalso (al_nth(1, Ins) =:= 4)) of
                                    true -> xa_fs_x64_isr_pro(al_cdr(Xs), al_wrap((Depth + al_nth(2, Ins))), SavedM, 2);
                                    false -> case ((Phase =:= 2) andalso (Op =:= 3) andalso (al_nth(1, Ins) =:= 5) andalso (al_nth(2, Ins) < 0)) of
                                        true -> xa_fs_x64_isr_pro(al_cdr(Xs), Depth, al_put(SavedM, al_nth(3, Ins), al_nth(2, Ins)), 2);
                                        false -> [Depth, SavedM, Xs]
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Check that every register bit set in `mask` (excluding rax/rsp/rbp) appears in `restored-m` with exact matching `saved-m` slot.
% local
xa_fs_x64_isr_mask_ok(Mask, R, SavedM, RestoredM) ->
    case (R >= 16) of
        true -> true;
        false -> case ((not (R =:= 0)) andalso
            (not (R =:= 4)) andalso
            (not (R =:= 5)) andalso
            (not ((Mask band al_wrap((1 bsl (R band 63)))) =:= 0))) of
            true -> case (maps:is_key(R, SavedM) andalso
                maps:is_key(R, RestoredM) andalso
                (maps:get(R, SavedM, nil) =:= maps:get(R, RestoredM, nil))) of
                true -> xa_fs_x64_isr_mask_ok(Mask, al_wrap((R + 1)), SavedM, RestoredM);
                false -> nil
            end;
            false -> xa_fs_x64_isr_mask_ok(Mask, al_wrap((R + 1)), SavedM, RestoredM)
        end
    end.

%% Walk backward from a `(21)` `ret` collecting contiguous epilogue restores `(19 5)`, `(1 4 5)`, `(2 r 5 off)`.
% local
xa_fs_x64_isr_epi_restores(RevPrev, SeenPop, SeenMov, Rm) ->
    case (RevPrev =:= nil orelse RevPrev =:= []) of
        true ->
            case (al_truthy(SeenPop) andalso al_truthy(SeenMov)) of
                true -> Rm;
                false -> nil
            end;
        false ->
            Ins = al_car(RevPrev),
            case ((not al_truthy(SeenPop)) andalso (Ins =:= [19, 5])) of
                true -> xa_fs_x64_isr_epi_restores(al_cdr(RevPrev), true, nil, Rm);
                false -> case (al_truthy(SeenPop) andalso (not al_truthy(SeenMov)) andalso (Ins =:= [1, 4, 5])) of
                    true -> xa_fs_x64_isr_epi_restores(al_cdr(RevPrev), true, true, Rm);
                    false -> case (al_truthy(SeenPop) andalso
                        al_truthy(SeenMov) andalso
                        (al_car(Ins) =:= 2) andalso
                        (al_nth(2, Ins) =:= 5) andalso
                        (al_nth(3, Ins) < 0)) of
                        true -> xa_fs_x64_isr_epi_restores(al_cdr(RevPrev), true, true, al_put(Rm, al_nth(1, Ins), al_nth(3, Ins)));
                        false -> case (al_truthy(SeenPop) andalso al_truthy(SeenMov)) of
                            true -> Rm;
                            false -> nil
                        end
                    end
                end
            end
    end.

%% Build set of saved byte offsets from `saved-m` (`reg -> off`) for ISR body save-slot write protection.
% local
xa_fs_saved_off_set(Ks, SavedM, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_fs_saved_off_set(al_cdr(Ks), SavedM, al_put(Acc, maps:get(al_car(Ks), SavedM, nil), true))
    end.

%% True when x86-64 instruction `ins` writes memory through `rbp` (reg 5) at offset `off` in `soff-m` (or indexed `rbp`).
% local
xa_fs_x64_clobbers_slot_p(Ins, SoffM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 3; AlCase_1 =:= 39; AlCase_1 =:= 72; AlCase_1 =:= 73; AlCase_1 =:= 74; AlCase_1 =:= 136; AlCase_1 =:= 142; AlCase_1 =:= 144 -> ((al_nth(1, Ins) =:= 5) andalso maps:is_key(al_nth(2, Ins), SoffM));
        AlCase_2 when AlCase_2 =:= 41; AlCase_2 =:= 43; AlCase_2 =:= 45; AlCase_2 =:= 188; AlCase_2 =:= 190; AlCase_2 =:= 248 -> (al_nth(1, Ins) =:= 5);
        _ -> nil
    end.

%% Audit one x86-64 leaf's MIR against positive opcode allowlist, call/jump targets, red-zone, trap ABI, and ISR discipline.
% local
xa_fs_audit_x64_fn_loop(Xs, FnNm, LocM, CallM, IsrP, AllowPriv, AllowFp, ExtTrapP, Framed, Depth, MaxDepth, SpOff, FpOff, ProSp, PrevTerm, Clob, RevPrev, SoffM, BodyXs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Clob, RevPrev);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            InBody = ((not al_truthy(IsrP)) orelse (BodyXs =:= nil orelse BodyXs =:= []) orelse (Xs =:= BodyXs)),
            NextBody = case (al_truthy(IsrP) andalso (is_list(BodyXs) andalso BodyXs =/= []) andalso (Xs =:= BodyXs)) of
                true -> nil;
                false -> BodyXs
            end,
            CurSp = case ((Op =:= 0) andalso al_truthy(PrevTerm)) of
                true -> ProSp;
                false -> SpOff
            end,
            _OpOk = case al_truthy(xa_fs_x64_op_base_p(Op)) of
                true -> case ((Op =:= 186) andalso
                    (not (is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) >= 0) andalso (al_nth(1, Ins) =< 2)))) of
                    true -> error(("freestanding MIR audit: invalid x86-64 fence kind in " ++ FnNm));
                    false -> true
                end;
                false -> case (Op =:= 69) of
                    true -> case (al_truthy(AllowFp) andalso (not al_truthy(IsrP))) of
                        true -> true;
                        false -> error(("freestanding MIR audit: popcnt forbidden in " ++ FnNm))
                    end;
                    false -> case al_truthy(xa_fs_x64_op_priv_p(Op)) of
                        true -> case al_truthy(AllowPriv) of
                            true -> true;
                            false -> error(("freestanding MIR audit: privileged x86-64 op " ++ (al_str(Op) ++ (" requires --allow-priv-isa in " ++ FnNm))))
                        end;
                        false -> error(("freestanding MIR audit: disallowed x86-64 opcode " ++ (al_str(Op) ++ (" in " ++ FnNm))))
                    end
                end
            end,
            _TgtOk = case ((Op =:= 5) orelse (Op =:= 6)) of
                true -> T0 = al_nth(2, Ins),
                case (maps:is_key(T0, LocM) orelse ((not al_truthy(ExtTrapP)) andalso (T0 =:= "rt_prim_oob"))) of
                    true -> true;
                    false -> error(("freestanding MIR audit: disallowed x86-64 jcc target " ++ (al_str(T0) ++ (" in " ++ FnNm))))
                end;
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> T0_1 = al_nth(1, Ins),
                    case (maps:is_key(T0_1, LocM) orelse
                        ((not al_truthy(ExtTrapP)) andalso (T0_1 =:= "rt_prim_oob")) orelse
                        ((Op =:= 7) andalso
                            (not al_truthy(IsrP)) andalso
                            maps:is_key(T0_1, CallM) andalso
                            (not (T0_1 =:= "rt_prim_oob")) andalso
                            (not (T0_1 =:= FnNm)) andalso
                            (CurSp =:= 0))) of
                        true -> true;
                        false -> error(("freestanding MIR audit: disallowed x86-64 jmp target " ++ (al_str(T0_1) ++ (" in " ++ FnNm))))
                    end;
                    false -> case (Op =:= 9) of
                        true -> T0_2 = al_nth(1, Ins),
                        case (not maps:is_key(T0_2, CallM)) of
                            true -> error(("freestanding MIR audit: disallowed x86-64 call target " ++ (al_str(T0_2) ++ (" in " ++ FnNm))));
                            false -> case (al_truthy(ExtTrapP) andalso (T0_2 =:= "rt_prim_oob")) of
                                true -> case ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= [75])) of
                                    true -> true;
                                    false -> error(("freestanding MIR audit: external call rt_prim_oob missing trailing (75) trap tail in " ++ FnNm))
                                end;
                                false -> true
                            end
                        end;
                        false -> true
                    end
                end
            end,
            IsFpSet = ((Ins =:= [1, 5, 4]) andalso
                (is_list(RevPrev) andalso RevPrev =/= []) andalso
                (al_car(RevPrev) =:= [18, 5])),
            Framed1 = case Framed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> IsFpSet end,
            FpOff1 = case al_truthy(IsFpSet) of
                true -> CurSp;
                false -> FpOff
            end,
            SpOff1 = case ((Op =:= 18) orelse (Op =:= 20)) of
                true -> al_wrap((CurSp + 8));
                false -> case (Op =:= 19) of
                    true -> al_wrap((CurSp - 8));
                    false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4) andalso is_number(al_nth(2, Ins))) of
                        true -> al_wrap((CurSp + al_nth(2, Ins)));
                        false -> case ((Op =:= 11) andalso (al_nth(1, Ins) =:= 4) andalso is_number(al_nth(2, Ins))) of
                            true -> al_wrap((CurSp - al_nth(2, Ins)));
                            false -> case ((Ins =:= [1, 4, 5]) andalso (FpOff1 >= 0)) of
                                true -> FpOff1;
                                false -> CurSp
                            end
                        end
                    end
                end
            end,
            ProSp1 = case ((ProSp =:= -1) andalso
                (not ((Op =:= 0) orelse
                    (Op =:= 18) orelse
                    (Op =:= 20) orelse
                    (Ins =:= [1, 5, 4]) orelse
                    ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4))))) of
                true -> CurSp;
                false -> ProSp
            end,
            Term1 = ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)),
            Depth1 = case al_truthy(IsFpSet) of
                true -> 0;
                false -> case ((Op =:= 18) orelse (Op =:= 20)) of
                    true -> al_wrap((Depth + 8));
                    false -> case (Op =:= 19) of
                        true -> case (Depth >= 8) of
                            true -> al_wrap((Depth - 8));
                            false -> 0
                        end;
                        false -> case ((Op =:= 12) andalso (al_nth(1, Ins) =:= 4) andalso is_number(al_nth(2, Ins))) of
                            true -> al_wrap((Depth + al_nth(2, Ins)));
                            false -> case ((Op =:= 11) andalso (al_nth(1, Ins) =:= 4) andalso is_number(al_nth(2, Ins))) of
                                true -> case (Depth >= al_nth(2, Ins)) of
                                    true -> al_wrap((Depth - al_nth(2, Ins)));
                                    false -> 0
                                end;
                                false -> case (Ins =:= [1, 4, 5]) of
                                    true -> 0;
                                    false -> Depth
                                end
                            end
                        end
                    end
                end
            end,
            Md1 = case (Depth1 > MaxDepth) of
                true -> Depth1;
                false -> MaxDepth
            end,
            Mbd = xa_fs_x64_mem_bd(Ins),
            _Rz = case (Mbd =:= nil orelse Mbd =:= []) of
                true -> true;
                false ->
                    B = al_car(Mbd),
                    D = al_cdr(Mbd),
                    case ((B =:= 4) andalso (D < 0)) of
                        true -> error(("freestanding MIR audit: x86-64 red-zone [rsp" ++ (al_str(D) ++ ("] forbidden in " ++ FnNm))));
                        false -> case ((B =:= 5) andalso (D < 0) andalso ((not al_truthy(Framed1)) orelse (D < al_wrap((0 - Md1))))) of
                            true -> error(("freestanding MIR audit: x86-64 out-of-frame [rbp" ++ (al_str(D) ++ ("] in " ++ FnNm))));
                            false -> true
                        end
                    end
            end,
            _Isrw = case (al_truthy(IsrP) andalso
                al_truthy(InBody) andalso
                al_truthy(xa_fs_x64_clobbers_slot_p(Ins, SoffM))) of
                true -> error(("freestanding MIR audit: x86-64 ISR body overwrites saved GPR slot in " ++ FnNm));
                false -> true
            end,
            Clob1 = (Clob bor xa_fs_x64_def_mask(Ins)),
            xa_fs_audit_x64_fn_loop(
                R1,
                FnNm,
                LocM,
                CallM,
                IsrP,
                AllowPriv,
                AllowFp,
                ExtTrapP,
                Framed1,
                Depth1,
                Md1,
                SpOff1,
                FpOff1,
                ProSp1,
                Term1,
                Clob1,
                al_cons(Ins, RevPrev),
                SoffM,
                NextBody
            )
    end.

%% Verify all `(21)` `ret` sites in an x86-64 ISR leaf restore every clobbered non-rax GPR.
% local
xa_fs_audit_x64_isr_rets(Xs, FnNm, Clob, SavedM, RevPrev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            case (al_car(Ins) =:= 21) of
                true ->
                    Rm = xa_fs_x64_isr_epi_restores(RevPrev, nil, nil, #{}),
                    case ((not (Rm =:= nil orelse Rm =:= [])) andalso
                        al_truthy(xa_fs_x64_isr_mask_ok(Clob, 0, SavedM, Rm))) of
                        true -> xa_fs_audit_x64_isr_rets(al_cdr(Xs), FnNm, Clob, SavedM, al_cons(Ins, RevPrev));
                        false -> error(("freestanding MIR audit: x86-64 ISR leaf fails to restore clobbered GPRs before ret in " ++ FnNm))
                    end;
                false -> xa_fs_audit_x64_isr_rets(al_cdr(Xs), FnNm, Clob, SavedM, al_cons(Ins, RevPrev))
            end
    end.

%% Audit all x86-64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
% local
xa_fs_audit_x64_mir(Irs, Leaves, CallM, AllowPriv, AllowFp, ExtTrapP) ->
    case ((Irs =:= nil orelse Irs =:= []) andalso (Leaves =:= nil orelse Leaves =:= [])) of
        true -> true;
        false -> case ((Irs =:= nil orelse Irs =:= []) orelse (Leaves =:= nil orelse Leaves =:= [])) of
            true -> error("freestanding MIR audit: x86-64 compiled leaf count does not match source leaf metadata");
            false -> Ir = al_car(Irs),
            Lf = al_car(Leaves),
            FnNm = al_nth(0, Lf),
            IsrP = al_nth(4, Lf),
            _Pair = case ((is_list(Ir) andalso Ir =/= []) andalso
                (al_car(al_car(Ir)) =:= 0) andalso
                (al_nth(1, al_car(Ir)) =:= FnNm)) of
                true -> true;
                false -> error(("freestanding MIR audit: x86-64 leaf entry label mismatch for " ++ FnNm))
            end,
            LocM = xa_fs_x64_local_lbls(Ir, #{}),
            Pro = case al_truthy(IsrP) of
                true -> xa_fs_x64_isr_pro(Ir, 0, #{}, 0);
                false -> nil
            end,
            SavedM = case al_truthy(IsrP) of
                true -> al_nth(1, Pro);
                false -> #{}
            end,
            SoffM = case al_truthy(IsrP) of
                true -> xa_fs_saved_off_set(maps:keys(SavedM), SavedM, #{});
                false -> #{}
            end,
            BodyXs = case al_truthy(IsrP) of
                true -> al_nth(2, Pro);
                false -> nil
            end,
            Ar = xa_fs_audit_x64_fn_loop(
                Ir,
                FnNm,
                LocM,
                CallM,
                IsrP,
                AllowPriv,
                AllowFp,
                ExtTrapP,
                nil,
                0,
                0,
                0,
                -1,
                -1,
                nil,
                0,
                nil,
                SoffM,
                BodyXs
            ),
            _Isr = case (not al_truthy(IsrP)) of
                true -> true;
                false -> xa_fs_audit_x64_isr_rets(Ir, FnNm, al_car(Ar), SavedM, nil)
            end,
            xa_fs_audit_x64_mir(al_cdr(Irs), al_cdr(Leaves), CallM, AllowPriv, AllowFp, ExtTrapP)
        end
    end.

%% True when AArch64 opcode `op` is unconditionally permitted in freestanding GPR-only MIR.
% local
xa_fs_a64_op_base_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= nop; AlCase_1 =:= movz; AlCase_1 =:= movk; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= 'add-r-lsl'; AlCase_1 =:= 'add-r-lsr'; AlCase_1 =:= 'add-r-asr'; AlCase_1 =:= 'sub-r-lsl'; AlCase_1 =:= 'sub-r-lsr'; AlCase_1 =:= 'sub-r-asr'; AlCase_1 =:= 'and-r-lsl'; AlCase_1 =:= 'and-r-lsr'; AlCase_1 =:= 'and-r-asr'; AlCase_1 =:= 'orr-r-lsl'; AlCase_1 =:= 'orr-r-lsr'; AlCase_1 =:= 'orr-r-asr'; AlCase_1 =:= 'eor-r-lsl'; AlCase_1 =:= 'eor-r-lsr'; AlCase_1 =:= 'eor-r-asr'; AlCase_1 =:= 'add-ext'; AlCase_1 =:= 'sub-ext'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'adds-i12'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'subs-i12'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'orn-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'and-bm0'; AlCase_1 =:= 'orr-bm0'; AlCase_1 =:= 'eor-bm0'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= mul; AlCase_1 =:= madd; AlCase_1 =:= msub; AlCase_1 =:= smulh; AlCase_1 =:= umulh; AlCase_1 =:= sdiv; AlCase_1 =:= udiv; AlCase_1 =:= udiv32; AlCase_1 =:= adcs; AlCase_1 =:= adc; AlCase_1 =:= lslv; AlCase_1 =:= lsrv; AlCase_1 =:= asrv; AlCase_1 =:= rorv; AlCase_1 =:= rorv32; AlCase_1 =:= 'ror-i32'; AlCase_1 =:= 'ror-i64'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= clz; AlCase_1 =:= rbit; AlCase_1 =:= rev; AlCase_1 =:= rev32; AlCase_1 =:= csel; AlCase_1 =:= csinc; AlCase_1 =:= csinv; AlCase_1 =:= csneg; AlCase_1 =:= cset; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'ldaxr-b'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= clrex; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= brk; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= ret -> true;
        _ -> nil
    end.

%% True when `enc15` is one of the 21 readable (`ro`/`rw`) `xa-air-a64-sysreg-info` encodings.
% local
xa_fs_a64_sysreg_read_ok_p(Enc) ->
    case is_number(Enc) of
        true ->
            case Enc of
                AlCase_1 when AlCase_1 =:= 24322; AlCase_1 =:= 24320; AlCase_1 =:= 24345; AlCase_1 =:= 24346; AlCase_1 =:= 24344; AlCase_1 =:= 16389; AlCase_1 =:= 16432; AlCase_1 =:= 22816; AlCase_1 =:= 22817; AlCase_1 =:= 16944; AlCase_1 =:= 17984; AlCase_1 =:= 17986; AlCase_1 =:= 17987; AlCase_1 =:= 18011; AlCase_1 =:= 18016; AlCase_1 =:= 18018; AlCase_1 =:= 18019; AlCase_1 =:= 18020; AlCase_1 =:= 18021; AlCase_1 =:= 18022; AlCase_1 =:= 18023 -> true;
                _ -> nil
            end;
        false -> nil
    end.

%% True when `enc15` is one of the 16 writable (`wo`/`rw`) `xa-air-a64-sysreg-info` encodings.
% local
xa_fs_a64_sysreg_write_ok_p(Enc) ->
    case is_number(Enc) of
        true ->
            case Enc of
                AlCase_1 when AlCase_1 =:= 24345; AlCase_1 =:= 24346; AlCase_1 =:= 24344; AlCase_1 =:= 16944; AlCase_1 =:= 17985; AlCase_1 =:= 17987; AlCase_1 =:= 18009; AlCase_1 =:= 18013; AlCase_1 =:= 18014; AlCase_1 =:= 18015; AlCase_1 =:= 18017; AlCase_1 =:= 18019; AlCase_1 =:= 18020; AlCase_1 =:= 18021; AlCase_1 =:= 18022; AlCase_1 =:= 18023 -> true;
                _ -> nil
            end;
        false -> nil
    end.

%% True when AArch64 opcode `op` is in the opt-in `--allow-fp-simd` popcnt sequence.
% local
xa_fs_a64_op_fp_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'fmov-xd' -> true;
        _ -> nil
    end.

%% True when AArch64 instruction `ins` is in the opt-in `--allow-priv-isa` lowering matrix (enforcing sysreg direction).
% local
xa_fs_a64_priv_ok_p(Ins) ->
    Op = al_car(Ins),
    case Op of
        'mrs-sysreg' -> case (xa_list_len(Ins) =:= 3) of
            true ->
                xa_fs_a64_sysreg_read_ok_p(al_nth(2, Ins));
            false -> nil
        end;
        'msr-sysreg' -> case (xa_list_len(Ins) =:= 3) of
            true ->
                xa_fs_a64_sysreg_write_ok_p(al_nth(2, Ins));
            false -> nil
        end;
        AlCase_1 when AlCase_1 =:= hvc; AlCase_1 =:= smc -> ((xa_list_len(Ins) =:= 2) andalso (al_nth(1, Ins) =:= 0));
        AlCase_2 when AlCase_2 =:= wfi; AlCase_2 =:= 'dc-cvac'; AlCase_2 =:= 'dc-civac'; AlCase_2 =:= 'dc-ivac'; AlCase_2 =:= 'ic-ivau'; AlCase_2 =:= 'dsb-ish'; AlCase_2 =:= 'dsb-ishst'; AlCase_2 =:= isb -> true;
        _ -> nil
    end.

%% Collect local label definitions `(lbl L)` inside one AArch64 leaf IR list.
% local
xa_fs_a64_local_lbls(Xs, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            xa_fs_a64_local_lbls(
                al_cdr(Xs),
                case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= lbl)) of
                    true -> al_put(M, al_nth(1, Ins), true);
                    false -> M
                end
            )
    end.

%% Return list of GPR register numbers touched by AArch64 instruction `ins` (excluding immediates/labels/FP regs).
% local
xa_fs_a64_gpr_ops(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= nop; AlCase_1 =:= ret; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= clrex; AlCase_1 =:= brk; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b' -> nil;
        AlCase_2 when AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far'; AlCase_2 =:= tbz; AlCase_2 =:= 'tbz-far'; AlCase_2 =:= tbnz; AlCase_2 =:= 'tbnz-far'; AlCase_2 =:= cset; AlCase_2 =:= movz; AlCase_2 =:= movk; AlCase_2 =:= movn; AlCase_2 =:= 'dc-cvac'; AlCase_2 =:= 'dc-civac'; AlCase_2 =:= 'dc-ivac'; AlCase_2 =:= 'ic-ivau'; AlCase_2 =:= 'mrs-sysreg'; AlCase_2 =:= 'msr-sysreg'; AlCase_2 =:= 'fmov-xd' -> [al_nth(1, Ins)];
        'fmov-dx' -> [al_nth(2, Ins)];
        AlCase_3 when AlCase_3 =:= 'mov-rr'; AlCase_3 =:= 'neg-r'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= clz; AlCase_3 =:= rbit; AlCase_3 =:= rev; AlCase_3 =:= rev32; AlCase_3 =:= 'cmp-i'; AlCase_3 =:= 'cmp-i12'; AlCase_3 =:= 'cmn-i'; AlCase_3 =:= 'cmn-i12'; AlCase_3 =:= 'ccmp-i'; AlCase_3 =:= 'tst-bm'; AlCase_3 =:= 'tst-bm0'; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'add-i12'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'adds-i'; AlCase_3 =:= 'adds-i12'; AlCase_3 =:= 'subs-i'; AlCase_3 =:= 'subs-i12'; AlCase_3 =:= 'and-bm'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'and-bm0'; AlCase_3 =:= 'orr-bm0'; AlCase_3 =:= 'eor-bm0'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= 'ror-i32'; AlCase_3 =:= 'ror-i64'; AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'stur-x'; AlCase_3 =:= 'ldur-w'; AlCase_3 =:= 'stur-w'; AlCase_3 =:= 'ldursw-x'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'stur-b'; AlCase_3 =:= 'ldursb-x'; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'str-x'; AlCase_3 =:= 'ldr-w'; AlCase_3 =:= 'str-w'; AlCase_3 =:= 'ldrsw-x'; AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'str-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'str-b'; AlCase_3 =:= 'ldrsb-x'; AlCase_3 =:= 'ldar-x'; AlCase_3 =:= 'stlr-x'; AlCase_3 =:= 'ldaxr-x'; AlCase_3 =:= 'ldar-w'; AlCase_3 =:= 'stlr-w'; AlCase_3 =:= 'ldaxr-w'; AlCase_3 =:= 'ldar-h'; AlCase_3 =:= 'stlr-h'; AlCase_3 =:= 'ldaxr-h'; AlCase_3 =:= 'ldar-b'; AlCase_3 =:= 'stlr-b'; AlCase_3 =:= 'ldaxr-b'; AlCase_3 =:= 'cmp-r'; AlCase_3 =:= 'cmp-sp'; AlCase_3 =:= 'cmp-r-asr63'; AlCase_3 =:= 'cmp-r-lsl'; AlCase_3 =:= 'cmp-r-lsr'; AlCase_3 =:= 'cmp-r-asr'; AlCase_3 =:= 'tst-r'; AlCase_3 =:= 'tst-r-lsl'; AlCase_3 =:= 'tst-r-lsr'; AlCase_3 =:= 'tst-r-asr' -> [al_nth(1, Ins), al_nth(2, Ins)];
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'add-r-lsl'; AlCase_4 =:= 'add-r-lsr'; AlCase_4 =:= 'add-r-asr'; AlCase_4 =:= 'sub-r-lsl'; AlCase_4 =:= 'sub-r-lsr'; AlCase_4 =:= 'sub-r-asr'; AlCase_4 =:= 'and-r-lsl'; AlCase_4 =:= 'and-r-lsr'; AlCase_4 =:= 'and-r-asr'; AlCase_4 =:= 'orr-r-lsl'; AlCase_4 =:= 'orr-r-lsr'; AlCase_4 =:= 'orr-r-asr'; AlCase_4 =:= 'eor-r-lsl'; AlCase_4 =:= 'eor-r-lsr'; AlCase_4 =:= 'eor-r-asr'; AlCase_4 =:= 'add-ext'; AlCase_4 =:= 'sub-ext'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= udiv32; AlCase_4 =:= adcs; AlCase_4 =:= adc; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= csel; AlCase_4 =:= csinc; AlCase_4 =:= csinv; AlCase_4 =:= csneg; AlCase_4 =:= 'ldr-rx'; AlCase_4 =:= 'str-rx'; AlCase_4 =:= 'ldr-rw'; AlCase_4 =:= 'str-rw'; AlCase_4 =:= 'ldrsw-rx'; AlCase_4 =:= 'ldr-rh'; AlCase_4 =:= 'str-rh'; AlCase_4 =:= 'ldrsh-rx'; AlCase_4 =:= 'ldr-rb'; AlCase_4 =:= 'str-rb'; AlCase_4 =:= 'ldrsb-rx'; AlCase_4 =:= 'stp-pre'; AlCase_4 =:= 'ldp-post'; AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'ldp-off'; AlCase_4 =:= 'stlxr-x'; AlCase_4 =:= 'stlxr-w'; AlCase_4 =:= 'stlxr-h'; AlCase_4 =:= 'stlxr-b'; AlCase_4 =:= 'casal-x'; AlCase_4 =:= 'casal-w'; AlCase_4 =:= 'casal-h'; AlCase_4 =:= 'casal-b'; AlCase_4 =:= 'ldaddal-x'; AlCase_4 =:= 'ldaddal-w'; AlCase_4 =:= 'ldaddal-h'; AlCase_4 =:= 'ldaddal-b'; AlCase_4 =:= 'swpal-x'; AlCase_4 =:= 'swpal-w'; AlCase_4 =:= 'swpal-h'; AlCase_4 =:= 'swpal-b'; AlCase_4 =:= 'ldsetal-x'; AlCase_4 =:= 'ldsetal-w'; AlCase_4 =:= 'ldclral-x'; AlCase_4 =:= 'ldclral-w' -> [al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins)];
        AlCase_5 when AlCase_5 =:= madd; AlCase_5 =:= msub -> [al_nth(1, Ins), al_nth(2, Ins), al_nth(3, Ins), al_nth(4, Ins)];
        _ -> nil
    end.

%% Return list of destination GPRs written by AArch64 instruction `ins` (excluding stores/compares/branches).
% local
xa_fs_a64_def_gprs(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= nop; AlCase_1 =:= ret; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'cmp-r-asr63'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'cmp-r-lsr'; AlCase_1 =:= 'cmp-r-asr'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'cmp-i12'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-i12'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'tst-r-lsl'; AlCase_1 =:= 'tst-r-lsr'; AlCase_1 =:= 'tst-r-asr'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-bm0'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b'; AlCase_1 =:= 'dmb-oshld'; AlCase_1 =:= 'dmb-osh'; AlCase_1 =:= 'dmb-ishld'; AlCase_1 =:= 'dmb-ish'; AlCase_1 =:= 'dsb-sy'; AlCase_1 =:= 'dsb-ish'; AlCase_1 =:= 'dsb-ishst'; AlCase_1 =:= isb; AlCase_1 =:= wfi; AlCase_1 =:= clrex; AlCase_1 =:= brk; AlCase_1 =:= 'msr-sysreg'; AlCase_1 =:= 'dc-cvac'; AlCase_1 =:= 'dc-civac'; AlCase_1 =:= 'dc-ivac'; AlCase_1 =:= 'ic-ivau'; AlCase_1 =:= 'fmov-dx'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b' -> nil;
        AlCase_2 when AlCase_2 =:= hvc; AlCase_2 =:= smc -> [0, 1, 2, 3];
        AlCase_3 when AlCase_3 =:= 'ldp-post'; AlCase_3 =:= 'ldp-off' -> [al_nth(1, Ins), al_nth(2, Ins)];
        AlCase_4 when AlCase_4 =:= 'casal-x'; AlCase_4 =:= 'casal-w'; AlCase_4 =:= 'casal-h'; AlCase_4 =:= 'casal-b' -> [al_nth(1, Ins)];
        AlCase_5 when AlCase_5 =:= 'ldaddal-x'; AlCase_5 =:= 'ldaddal-w'; AlCase_5 =:= 'ldaddal-h'; AlCase_5 =:= 'ldaddal-b'; AlCase_5 =:= 'swpal-x'; AlCase_5 =:= 'swpal-w'; AlCase_5 =:= 'swpal-h'; AlCase_5 =:= 'swpal-b'; AlCase_5 =:= 'ldsetal-x'; AlCase_5 =:= 'ldsetal-w'; AlCase_5 =:= 'ldclral-x'; AlCase_5 =:= 'ldclral-w' -> [al_nth(2, Ins)];
        _ -> [al_nth(1, Ins)]
    end.

%% True when any integer in `rs` equals `target-r`.
% local
xa_fs_int_in_p(Rs, TargetR) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> nil;
        false -> case (al_car(Rs) =:= TargetR) of
            true -> true;
            false -> xa_fs_int_in_p(al_cdr(Rs), TargetR)
        end
    end.

%% Add register numbers `rs` (0..30) into 31-bit bitmask `acc`.
% local
xa_fs_add_reg_bits(Rs, Acc) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rs),
            xa_fs_add_reg_bits(
                al_cdr(Rs),
                case (is_number(R) andalso (R >= 0) andalso (R < 31)) of
                    true -> (Acc bor al_wrap((1 bsl (R band 63))));
                    false -> Acc
                end
            )
    end.

%% Scan AArch64 ISR prologue saves (`stp-off r1 r2 29 k`, `stur-x r 29 off`) into `(cons saved-m body-xs)`.
% local
xa_fs_a64_isr_pro(Xs, SavedM, Phase) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [SavedM];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((Phase =:= 0) andalso (Op =:= lbl)) of
                true -> xa_fs_a64_isr_pro(al_cdr(Xs), SavedM, 0);
                false -> case ((Phase =:= 0) andalso
                    (Op =:= 'stp-pre') andalso
                    (al_nth(1, Ins) =:= 29) andalso
                    (al_nth(2, Ins) =:= 30) andalso
                    (al_nth(3, Ins) =:= 31)) of
                    true -> xa_fs_a64_isr_pro(al_cdr(Xs), SavedM, 1);
                    false -> case ((Phase =:= 1) andalso (Ins =:= ['mov-rr', 29, 31])) of
                        true -> xa_fs_a64_isr_pro(al_cdr(Xs), SavedM, 2);
                        false -> case ((Phase =:= 2) andalso
                            (Op =:= 'sub-i') andalso
                            (al_nth(1, Ins) =:= 31) andalso
                            (al_nth(2, Ins) =:= 31)) of
                            true -> xa_fs_a64_isr_pro(al_cdr(Xs), SavedM, 2);
                            false -> case ((Phase =:= 2) andalso (Op =:= 'stp-off') andalso (al_nth(3, Ins) =:= 29)) of
                                true -> R1 = al_nth(1, Ins),
                                R2 = al_nth(2, Ins),
                                Boff = al_wrap((al_nth(4, Ins) * 8)),
                                M1 = case (R1 < 31) of
                                    true -> al_put(SavedM, R1, Boff);
                                    false -> SavedM
                                end,
                                M2 = case (R2 < 31) of
                                    true -> al_put(M1, R2, al_wrap((Boff + 8)));
                                    false -> M1
                                end,
                                xa_fs_a64_isr_pro(al_cdr(Xs), M2, 2);
                                false -> case ((Phase =:= 2) andalso (Op =:= 'stur-x') andalso (al_nth(2, Ins) =:= 29)) of
                                    true -> xa_fs_a64_isr_pro(al_cdr(Xs), al_put(SavedM, al_nth(1, Ins), al_nth(3, Ins)), 2);
                                    false -> al_cons(SavedM, Xs)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Walk backward from an AArch64 `(ret)` collecting epilogue restores (`ldp-post`, `mov-rr 31 29`, `ldp-off`, `ldur-x`).
% local
xa_fs_a64_isr_epi_restores(RevPrev, SeenLdp, SeenMov, Rm) ->
    case (RevPrev =:= nil orelse RevPrev =:= []) of
        true ->
            case (al_truthy(SeenLdp) andalso al_truthy(SeenMov)) of
                true -> Rm;
                false -> nil
            end;
        false ->
            Ins = al_car(RevPrev),
            Op = al_car(Ins),
            case ((not al_truthy(SeenLdp)) andalso
                (Op =:= 'ldp-post') andalso
                (al_nth(1, Ins) =:= 29) andalso
                (al_nth(2, Ins) =:= 30) andalso
                (al_nth(3, Ins) =:= 31)) of
                true -> xa_fs_a64_isr_epi_restores(al_cdr(RevPrev), true, nil, Rm);
                false -> case (al_truthy(SeenLdp) andalso (not al_truthy(SeenMov)) andalso (Ins =:= ['mov-rr', 31, 29])) of
                    true -> xa_fs_a64_isr_epi_restores(al_cdr(RevPrev), true, true, Rm);
                    false -> case (al_truthy(SeenLdp) andalso
                        al_truthy(SeenMov) andalso
                        (Op =:= 'ldp-off') andalso
                        (al_nth(3, Ins) =:= 29)) of
                        true -> R1 = al_nth(1, Ins),
                        R2 = al_nth(2, Ins),
                        Boff = al_wrap((al_nth(4, Ins) * 8)),
                        M1 = case (R1 < 31) of
                            true -> al_put(Rm, R1, Boff);
                            false -> Rm
                        end,
                        M2 = case (R2 < 31) of
                            true -> al_put(M1, R2, al_wrap((Boff + 8)));
                            false -> M1
                        end,
                        xa_fs_a64_isr_epi_restores(al_cdr(RevPrev), true, true, M2);
                        false -> case (al_truthy(SeenLdp) andalso
                            al_truthy(SeenMov) andalso
                            (Op =:= 'ldur-x') andalso
                            (al_nth(2, Ins) =:= 29)) of
                            true -> xa_fs_a64_isr_epi_restores(al_cdr(RevPrev), true, true, al_put(Rm, al_nth(1, Ins), al_nth(3, Ins)));
                            false -> case (al_truthy(SeenLdp) andalso al_truthy(SeenMov)) of
                                true -> Rm;
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Verify every bit in `mask` (excluding x0, x29, x30) is saved and restored at identical byte offset.
% local
xa_fs_a64_isr_mask_ok(Mask, R, SavedM, RestoredM) ->
    case (R >= 29) of
        true -> true;
        false -> case ((not (R =:= 0)) andalso (not ((Mask band al_wrap((1 bsl (R band 63)))) =:= 0))) of
            true -> case (maps:is_key(R, SavedM) andalso
                maps:is_key(R, RestoredM) andalso
                (maps:get(R, SavedM, nil) =:= maps:get(R, RestoredM, nil))) of
                true -> xa_fs_a64_isr_mask_ok(Mask, al_wrap((R + 1)), SavedM, RestoredM);
                false -> nil
            end;
            false -> xa_fs_a64_isr_mask_ok(Mask, al_wrap((R + 1)), SavedM, RestoredM)
        end
    end.

%% Audit all `(ret)` sites of one AArch64 ISR leaf against its prologue `saved-m` and body `clob` mask.
% local
xa_fs_audit_a64_isr_rets(Xs, FnNm, Clob, SavedM, RevPrev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            case (al_car(Ins) =:= ret) of
                true ->
                    Rm = xa_fs_a64_isr_epi_restores(RevPrev, nil, nil, #{}),
                    case ((not (Rm =:= nil orelse Rm =:= [])) andalso
                        al_truthy(xa_fs_a64_isr_mask_ok(Clob, 0, SavedM, Rm))) of
                        true -> xa_fs_audit_a64_isr_rets(al_cdr(Xs), FnNm, Clob, SavedM, al_cons(Ins, RevPrev));
                        false -> error(("freestanding MIR audit: AArch64 ISR leaf fails to restore clobbered GPRs before ret in " ++ FnNm))
                    end;
                false -> xa_fs_audit_a64_isr_rets(al_cdr(Xs), FnNm, Clob, SavedM, al_cons(Ins, RevPrev))
            end
    end.

%% True when AArch64 instruction `ins` writes memory through `x29` at a byte offset in ISR `soff-m` (or indexed `x29`).
% local
xa_fs_a64_clobbers_slot_p(Ins, SoffM) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'stur-b' -> ((al_nth(2, Ins) =:= 29) andalso maps:is_key(al_nth(3, Ins), SoffM));
        AlCase_2 when AlCase_2 =:= 'str-x'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'str-b' -> ((al_nth(2, Ins) =:= 29) andalso maps:is_key(al_wrap((al_nth(3, Ins) * 8)), SoffM));
        'stp-off' -> case (al_nth(3, Ins) =:= 29) of
            true ->
                begin
                    Boff = al_wrap((al_nth(4, Ins) * 8)),
                    (maps:is_key(Boff, SoffM) orelse maps:is_key(al_wrap((Boff + 8)), SoffM))
                end;
            false -> nil
        end;
        AlCase_3 when AlCase_3 =:= 'str-rx'; AlCase_3 =:= 'str-rw'; AlCase_3 =:= 'str-rh'; AlCase_3 =:= 'str-rb' -> (al_nth(2, Ins) =:= 29);
        _ -> nil
    end.

%% Check AArch64 `sp` (31) and `x29` (29) frame/red-zone bounds for one memory instruction `ins`.
% local
xa_fs_a64_check_rz(Ins, Framed, Depth, FnNm) ->
    Op = al_car(Ins),
    case al_truthy(case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'ldursb-x' -> true;
        _ -> nil
    end) of
        true -> B = al_nth(2, Ins),
        Off = al_nth(3, Ins),
        case ((B =:= 31) andalso (Off < 0)) of
            true -> error(("freestanding MIR audit: AArch64 red-zone access below sp in " ++ FnNm));
            false -> case ((B =:= 29) andalso ((not al_truthy(Framed)) orelse (Off < al_wrap((0 - Depth))))) of
                true -> error(("freestanding MIR audit: AArch64 out-of-frame x29 access in " ++ FnNm));
                false -> true
            end
        end;
        false -> case al_truthy(case Op of
            AlCase_2 when AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'ldp-off' -> true;
            _ -> nil
        end) of
            true -> B_1 = al_nth(3, Ins),
            Boff = al_wrap((al_nth(4, Ins) * 8)),
            case ((B_1 =:= 31) andalso (Boff < 0)) of
                true -> error(("freestanding MIR audit: AArch64 negative stp-off/ldp-off on sp in " ++ FnNm));
                false -> case ((B_1 =:= 29) andalso ((not al_truthy(Framed)) orelse (Boff < al_wrap((0 - Depth))))) of
                    true -> error(("freestanding MIR audit: AArch64 out-of-frame x29 stp-off/ldp-off in " ++ FnNm));
                    false -> true
                end
            end;
            false -> case (al_truthy(case Op of
                    AlCase_3 when AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'str-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'str-rw'; AlCase_3 =:= 'ldrsw-rx'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'str-rh'; AlCase_3 =:= 'ldrsh-rx'; AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'str-rb'; AlCase_3 =:= 'ldrsb-rx' -> true;
                    _ -> nil
                end) andalso
                ((al_nth(2, Ins) =:= 31) orelse (al_nth(2, Ins) =:= 29))) of
                true -> error(("freestanding MIR audit: AArch64 indexed access on sp/x29 forbidden in " ++ FnNm));
                false -> true
            end
        end
    end.

%% Audit one AArch64 leaf's MIR against positive opcode allowlist, x28/x18 bans, sp/x29 red-zone, ISR slots, trap ABI, and targets.
% local
xa_fs_audit_a64_fn_loop(Xs, FnNm, LocM, CallM, IsrP, AllowPriv, AllowFp, ExtTrapP, Framed, Depth, MaxDepth, Clob, SoffM, BodyXs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Clob;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            InBody = ((not al_truthy(IsrP)) orelse (BodyXs =:= nil orelse BodyXs =:= []) orelse (Xs =:= BodyXs)),
            NextBody = case (al_truthy(IsrP) andalso (is_list(BodyXs) andalso BodyXs =/= []) andalso (Xs =:= BodyXs)) of
                true -> nil;
                false -> BodyXs
            end,
            _OpOk = case al_truthy(xa_fs_a64_op_base_p(Op)) of
                true -> true;
                false -> case al_truthy(xa_fs_a64_op_fp_p(Op)) of
                    true -> case (al_truthy(AllowFp) andalso (not al_truthy(IsrP))) of
                        true -> true;
                        false -> error(("freestanding MIR audit: AArch64 FP/SIMD op forbidden in " ++ FnNm))
                    end;
                    false -> case al_truthy(xa_fs_a64_priv_ok_p(Ins)) of
                        true -> case al_truthy(AllowPriv) of
                            true -> true;
                            false -> error(("freestanding MIR audit: privileged AArch64 op " ++ (al_str(Op) ++ (" requires --allow-priv-isa in " ++ FnNm))))
                        end;
                        false -> error(("freestanding MIR audit: disallowed AArch64 opcode " ++ (al_str(Op) ++ (" in " ++ FnNm))))
                    end
                end
            end,
            Gops = xa_fs_a64_gpr_ops(Ins),
            _X28 = case al_truthy(xa_fs_int_in_p(Gops, 28)) of
                true -> error(("freestanding MIR audit: TC register x28 forbidden in " ++ FnNm));
                false -> true
            end,
            _X18 = case (al_truthy(IsrP) andalso al_truthy(xa_fs_int_in_p(Gops, 18))) of
                true -> error(("freestanding MIR audit: x18 forbidden in (attrs isr) leaf " ++ FnNm));
                false -> true
            end,
            Framed1 = case Framed of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Ins =:= ['mov-rr', 29, 31])
            end,
            Depth1 = case (Ins =:= ['mov-rr', 29, 31]) of
                true -> 0;
                false -> case (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) andalso
                    (al_nth(1, Ins) =:= 31) andalso
                    (al_nth(2, Ins) =:= 31)) of
                    true -> al_wrap((Depth + case (Op =:= 'sub-i12') of
    true -> al_wrap((al_nth(3, Ins) bsl 12));
    false -> al_nth(3, Ins)
end));
                    false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                        (al_nth(1, Ins) =:= 31) andalso
                        (al_nth(2, Ins) =:= 31)) of
                        true -> D = case (Op =:= 'add-i12') of
                            true -> al_wrap((al_nth(3, Ins) bsl 12));
                            false -> al_nth(3, Ins)
                        end,
                        case (Depth >= D) of
                            true -> al_wrap((Depth - D));
                            false -> 0
                        end;
                        false -> case (Ins =:= ['mov-rr', 31, 29]) of
                            true -> 0;
                            false -> Depth
                        end
                    end
                end
            end,
            Md1 = case (Depth1 > MaxDepth) of
                true -> Depth1;
                false -> MaxDepth
            end,
            _Rz = xa_fs_a64_check_rz(Ins, Framed1, Md1, FnNm),
            _Isrw = case (al_truthy(IsrP) andalso
                al_truthy(InBody) andalso
                al_truthy(xa_fs_a64_clobbers_slot_p(Ins, SoffM))) of
                true -> error(("freestanding MIR audit: AArch64 ISR body overwrites saved GPR slot in " ++ FnNm));
                false -> true
            end,
            _Tgt = case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> case (maps:is_key(al_nth(1, Ins), LocM) orelse
                    ((not al_truthy(ExtTrapP)) andalso (al_nth(1, Ins) =:= "rt_prim_oob"))) of
                    true -> true;
                    false -> error(("freestanding MIR audit: disallowed AArch64 branch target " ++ (al_str(al_nth(1, Ins)) ++ (" in " ++ FnNm))))
                end;
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far' -> case (maps:is_key(al_nth(2, Ins), LocM) orelse
                    ((not al_truthy(ExtTrapP)) andalso (al_nth(2, Ins) =:= "rt_prim_oob"))) of
                    true -> true;
                    false -> error(("freestanding MIR audit: disallowed AArch64 cond-branch target " ++ (al_str(al_nth(2, Ins)) ++ (" in " ++ FnNm))))
                end;
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far' -> case (maps:is_key(al_nth(3, Ins), LocM) orelse
                    ((not al_truthy(ExtTrapP)) andalso (al_nth(3, Ins) =:= "rt_prim_oob"))) of
                    true -> true;
                    false -> error(("freestanding MIR audit: disallowed AArch64 tbz/tbnz target " ++ (al_str(al_nth(3, Ins)) ++ (" in " ++ FnNm))))
                end;
                bl -> T0 = al_nth(1, Ins),
                case (not maps:is_key(T0, CallM)) of
                    true -> error(("freestanding MIR audit: disallowed AArch64 bl target " ++ (al_str(T0) ++ (" in " ++ FnNm))));
                    false -> case (al_truthy(ExtTrapP) andalso (T0 =:= "rt_prim_oob")) of
                        true -> case ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= [brk, 0])) of
                            true -> true;
                            false -> error(("freestanding MIR audit: external bl rt_prim_oob missing trailing (brk 0) in " ++ FnNm))
                        end;
                        false -> true
                    end
                end;
                _ -> true
            end,
            Clob1 = xa_fs_add_reg_bits(xa_fs_a64_def_gprs(Ins), Clob),
            xa_fs_audit_a64_fn_loop(
                R1,
                FnNm,
                LocM,
                CallM,
                IsrP,
                AllowPriv,
                AllowFp,
                ExtTrapP,
                Framed1,
                Depth1,
                Md1,
                Clob1,
                SoffM,
                NextBody
            )
    end.

%% Audit all AArch64 leaves in `irs` matching `leaves` metadata (enforcing exact length and entry-label pairing).
% local
xa_fs_audit_a64_mir(Irs, Leaves, CallM, AllowPriv, AllowFp, ExtTrapP) ->
    case ((Irs =:= nil orelse Irs =:= []) andalso (Leaves =:= nil orelse Leaves =:= [])) of
        true -> true;
        false -> case ((Irs =:= nil orelse Irs =:= []) orelse (Leaves =:= nil orelse Leaves =:= [])) of
            true -> error("freestanding MIR audit: AArch64 compiled leaf count does not match source leaf metadata");
            false -> Ir = al_car(Irs),
            Lf = al_car(Leaves),
            FnNm = al_nth(0, Lf),
            IsrP = al_nth(4, Lf),
            _Pair = case ((is_list(Ir) andalso Ir =/= []) andalso
                (al_car(al_car(Ir)) =:= lbl) andalso
                (al_nth(1, al_car(Ir)) =:= FnNm)) of
                true -> true;
                false -> error(("freestanding MIR audit: AArch64 leaf entry label mismatch for " ++ FnNm))
            end,
            LocM = xa_fs_a64_local_lbls(Ir, #{}),
            Pro = case al_truthy(IsrP) of
                true -> xa_fs_a64_isr_pro(Ir, #{}, 0);
                false -> nil
            end,
            SavedM = case al_truthy(IsrP) of
                true -> al_car(Pro);
                false -> #{}
            end,
            SoffM = case al_truthy(IsrP) of
                true -> xa_fs_saved_off_set(maps:keys(SavedM), SavedM, #{});
                false -> #{}
            end,
            BodyXs = case al_truthy(IsrP) of
                true -> al_cdr(Pro);
                false -> nil
            end,
            Clob = xa_fs_audit_a64_fn_loop(
                Ir,
                FnNm,
                LocM,
                CallM,
                IsrP,
                AllowPriv,
                AllowFp,
                ExtTrapP,
                nil,
                0,
                0,
                0,
                SoffM,
                BodyXs
            ),
            _Isr = case (not al_truthy(IsrP)) of
                true -> true;
                false -> xa_fs_audit_a64_isr_rets(Ir, FnNm, Clob, SavedM, nil)
            end,
            xa_fs_audit_a64_mir(al_cdr(Irs), al_cdr(Leaves), CallM, AllowPriv, AllowFp, ExtTrapP)
        end
    end.

%% Mandatory strict positive final-MIR audit for both x86-64 and AArch64 freestanding targets.
xa_fs_audit_mir(Irs, Leaves, Isa, CallM, AllowPriv, AllowFp, ExtTrapP) ->
    case (Isa =:= "x86-64") of
        true -> xa_fs_audit_x64_mir(Irs, Leaves, CallM, AllowPriv, AllowFp, ExtTrapP);
        false -> xa_fs_audit_a64_mir(Irs, Leaves, CallM, AllowPriv, AllowFp, ExtTrapP)
    end.

%% Strip backend alignment directives from an x86-64 leaf IR list, keeping only the FIRST internal `(51)` (`align16`,
%% downgrading `(191)` to `(51)`) after the leaf entry label when `keep-a16` is true (`-O2` with `--leaf-align >= 16`).
% local
xa_fs_x64_strip_align(Xs, KeepA16, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= 50) of
                true -> xa_fs_x64_strip_align(al_cdr(Xs), KeepA16, Acc);
                false -> case ((Op =:= 51) orelse (Op =:= 191)) of
                    true -> case (al_truthy(KeepA16) andalso (is_list(Acc) andalso Acc =/= [])) of
                        true -> xa_fs_x64_strip_align(al_cdr(Xs), nil, al_cons([51], Acc));
                        false -> xa_fs_x64_strip_align(al_cdr(Xs), KeepA16, Acc)
                    end;
                    false -> xa_fs_x64_strip_align(al_cdr(Xs), KeepA16, al_cons(Ins, Acc))
                end
            end
    end.

%% Return the first x86-64 MIR instruction in `xs` that is not a flag-non-reading label/move/load/lea/pop/shift, or `nil`.
% local
xa_fs_x64_next_real(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Op = al_car(al_car(Xs)),
            case ((Op =:= 0) orelse
                (Op =:= 1) orelse
                (Op =:= 2) orelse
                (Op =:= 4) orelse
                (Op =:= 14) orelse
                (Op =:= 19) orelse
                (Op =:= 34) orelse
                (Op =:= 35) orelse
                (Op =:= 36) orelse
                (Op =:= 57) orelse
                (Op =:= 58) orelse
                (Op =:= 67) orelse
                (Op =:= 141) orelse
                (Op =:= 148)) of
                true -> xa_fs_x64_next_real(al_cdr(Xs));
                false -> al_car(Xs)
            end
    end.

%% True when x86-64 MIR instruction `ins` unconditionally overwrites arithmetic flags or returns (`21`).
%% Shifts are excluded because a 0-count shift leaves EFLAGS unchanged.
% local
xa_fs_x64_flags_dead_p(Ins) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            ((Op =:= 10) orelse
                (Op =:= 11) orelse
                (Op =:= 12) orelse
                (Op =:= 13) orelse
                (Op =:= 21) orelse
                (Op =:= 22) orelse
                (Op =:= 23) orelse
                (Op =:= 24) orelse
                (Op =:= 26) orelse
                (Op =:= 27) orelse
                (Op =:= 28) orelse
                (Op =:= 31) orelse
                (Op =:= 77))
    end.

%% Strength-reduce `(77 d s 10) (23 d r)` -> two 1-cycle `lea-sib`s, fold `(14 t r disp) (187 d1 b1 t) (187 t b2 t)` ->
%% direct displaced SIB loads (when folded disp fits signed imm32), fold `(35 r 3) (34 r 3)` -> `(31 r -8)`,
%% `(34 r 1) (12 r 1)` -> `(148 r r r 0 -1)`, shrink `(31 r 255)` -> `(141 r)`, and `(33 r -1)` -> `(62 r)` when flags dead.
% local
xa_fs_x64_peep_mul10(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            al_truthy(begin
                I0 = al_car(Xs),
                I1 = al_nth(1, Xs),
                I2 = al_nth(2, Xs),
                case (al_car(I0) =:= 14) of
                    true ->
                        case (al_car(I1) =:= 187) of
                            true ->
                                case (al_car(I2) =:= 187) of
                                    true ->
                                        case (al_nth(3, I1) =:= al_nth(1, I0)) of
                                            true ->
                                                case (al_nth(3, I2) =:= al_nth(1, I0)) of
                                                    true ->
                                                        case (al_nth(1, I2) =:= al_nth(1, I0)) of
                                                            true ->
                                                                case (not (al_nth(2, I1) =:= al_nth(1, I0))) of
                                                                    true ->
                                                                        case (not (al_nth(2, I2) =:= al_nth(1, I0))) of
                                                                            true ->
                                                                                case (not (al_nth(1, I1) =:= al_nth(1, I0))) of
                                                                                    true ->
                                                                                        case (not (al_nth(1, I1) =:= al_nth(2, I0))) of
                                                                                            true ->
                                                                                                case (not (al_nth(2, I0) =:= al_nth(1, I0))) of
                                                                                                    true ->
                                                                                                        case (not (al_nth(2, I0) =:= 4)) of
                                                                                                            true ->
                                                                                                                begin
                                                                                                                    Dp = al_nth(3, I0),
                                                                                                                    case al_truthy(xa_air_opt_kb_imm32_p((xa_idx_disp(I1) + Dp))) of
                                                                                                                        true ->
                                                                                                                            xa_air_opt_kb_imm32_p((xa_idx_disp(I2) + Dp));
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
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end)) of
            true -> I0_1 = al_car(Xs),
            I1_1 = al_nth(1, Xs),
            I2_1 = al_nth(2, Xs),
            Treg = al_nth(1, I0_1),
            R = al_nth(2, I0_1),
            Dp_1 = al_nth(3, I0_1),
            D1 = (xa_idx_disp(I1_1) + Dp_1),
            D2 = (xa_idx_disp(I2_1) + Dp_1),
            xa_fs_x64_peep_mul10(
                al_cdr(al_cdr(al_cdr(Xs))),
                [[187, Treg, al_nth(2, I2_1), R, D2] | al_cons([187, al_nth(1, I1_1), al_nth(2, I1_1), R, D1], Acc)]
            );
            false -> case (al_pairp(al_cdr(Xs)) andalso
                al_truthy(begin
                    I0_2 = al_car(Xs),
                    I1_2 = al_nth(1, Xs),
                    case (al_car(I0_2) =:= 77) of
                        true ->
                            case (al_nth(3, I0_2) =:= 10) of
                                true ->
                                    case (al_car(I1_2) =:= 23) of
                                        true ->
                                            case (al_nth(1, I1_2) =:= al_nth(1, I0_2)) of
                                                true ->
                                                    case (not (al_nth(1, I0_2) =:= 4)) of
                                                        true ->
                                                            case (not (al_nth(2, I0_2) =:= 4)) of
                                                                true ->
                                                                    case (not (al_nth(2, I1_2) =:= al_nth(1, I0_2))) of
                                                                        true ->
                                                                            xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(al_cdr(Xs))));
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
                    end
                end)) of
                true -> I0_3 = al_car(Xs),
                I1_3 = al_nth(1, Xs),
                D = al_nth(1, I0_3),
                S = al_nth(2, I0_3),
                R_1 = al_nth(2, I1_3),
                xa_fs_x64_peep_mul10(
                    al_cdr(al_cdr(Xs)),
                    [[148, D, R_1, D, 1, 0] | al_cons([148, D, S, S, 2, 0], Acc)]
                );
                false -> case (al_pairp(al_cdr(Xs)) andalso
                    al_truthy(begin
                        I0_4 = al_car(Xs),
                        I1_4 = al_nth(1, Xs),
                        case (al_car(I0_4) =:= 35) of
                            true ->
                                case (al_car(I1_4) =:= 34) of
                                    true ->
                                        case (al_nth(1, I0_4) =:= al_nth(1, I1_4)) of
                                            true ->
                                                case (al_nth(2, I0_4) =:= 3) of
                                                    true ->
                                                        case (al_nth(2, I1_4) =:= 3) of
                                                            true ->
                                                                xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(al_cdr(Xs))));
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
                    end)) of
                    true -> xa_fs_x64_peep_mul10(al_cdr(al_cdr(Xs)), al_cons([31, al_nth(1, al_car(Xs)), -8], Acc));
                    false -> case (al_pairp(al_cdr(Xs)) andalso
                        al_truthy(begin
                            I0_5 = al_car(Xs),
                            I1_5 = al_nth(1, Xs),
                            case (al_car(I0_5) =:= 34) of
                                true ->
                                    case (al_car(I1_5) =:= 12) of
                                        true ->
                                            case (al_nth(1, I0_5) =:= al_nth(1, I1_5)) of
                                                true ->
                                                    case (al_nth(2, I0_5) =:= 1) of
                                                        true ->
                                                            case (al_nth(2, I1_5) =:= 1) of
                                                                true ->
                                                                    case (not (al_nth(1, I0_5) =:= 4)) of
                                                                        true ->
                                                                            xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(al_cdr(Xs))));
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
                            end
                        end)) of
                        true -> R_2 = al_nth(1, al_car(Xs)),
                        xa_fs_x64_peep_mul10(al_cdr(al_cdr(Xs)), al_cons([148, R_2, R_2, R_2, 0, -1], Acc));
                        false -> case ((((al_car(al_car(Xs)) =:= 28) andalso (al_nth(1, al_car(Xs)) =:= al_nth(2, al_car(Xs)))) orelse
                                ((al_car(al_car(Xs)) =:= 10) andalso (al_nth(2, al_car(Xs)) =:= 0))) andalso
                            (xa_list_len(Xs) >= 8) andalso
                            al_truthy(begin
                                R_3 = al_nth(1, al_car(Xs)),
                                I1_6 = al_nth(1, Xs),
                                I2_2 = al_nth(2, Xs),
                                I3 = al_nth(3, Xs),
                                I4 = al_nth(4, Xs),
                                I5 = al_nth(5, Xs),
                                I6 = al_nth(6, Xs),
                                Tail7 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Xs))))))),
                                I7 = al_car(Tail7),
                                case (al_car(I1_6) =:= 140) of
                                    true ->
                                        case ((al_nth(1, I1_6) =:= "ne") orelse (al_nth(1, I1_6) =:= "nz")) of
                                            true ->
                                                case (al_nth(2, I1_6) =:= R_3) of
                                                    true ->
                                                        case (al_car(I2_2) =:= 141) of
                                                            true ->
                                                                case (al_nth(1, I2_2) =:= R_3) of
                                                                    true ->
                                                                        case (al_car(I3) =:= 1) of
                                                                            true ->
                                                                                case (not (al_nth(1, I3) =:= R_3)) of
                                                                                    true ->
                                                                                        case (not (al_nth(2, I3) =:= R_3)) of
                                                                                            true ->
                                                                                                case (al_car(I4) =:= 61) of
                                                                                                    true ->
                                                                                                        case (al_nth(1, I4) =:= al_nth(1, I3)) of
                                                                                                            true ->
                                                                                                                case (((al_car(I5) =:= 28) andalso (al_nth(1, I5) =:= R_3) andalso (al_nth(2, I5) =:= R_3)) orelse
                                                                                                                    ((al_car(I5) =:= 10) andalso (al_nth(1, I5) =:= R_3) andalso (al_nth(2, I5) =:= 0))) of
                                                                                                                    true ->
                                                                                                                        case (al_car(I6) =:= 1) of
                                                                                                                            true ->
                                                                                                                                case (al_nth(1, I6) =:= R_3) of
                                                                                                                                    true ->
                                                                                                                                        case (not (al_nth(2, I6) =:= R_3)) of
                                                                                                                                            true ->
                                                                                                                                                case (is_list(I7) andalso I7 =/= []) of
                                                                                                                                                    true ->
                                                                                                                                                        case (al_car(I7) =:= 76) of
                                                                                                                                                            true ->
                                                                                                                                                                case ((al_nth(1, I7) =:= "e") orelse
                                                                                                                                                                    (al_nth(1, I7) =:= "ne") orelse
                                                                                                                                                                    (al_nth(1, I7) =:= "z") orelse
                                                                                                                                                                    (al_nth(1, I7) =:= "nz")) of
                                                                                                                                                                    true ->
                                                                                                                                                                        xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(Tail7)));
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
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> xa_fs_x64_peep_mul10(al_cdr(al_cdr(al_cdr(Xs))), Acc);
                            false -> case ((al_car(al_car(Xs)) =:= 31) andalso
                                (al_nth(2, al_car(Xs)) =:= 255) andalso
                                al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(Xs))))) of
                                true -> xa_fs_x64_peep_mul10(al_cdr(Xs), al_cons([141, al_nth(1, al_car(Xs))], Acc));
                                false -> case ((al_car(al_car(Xs)) =:= 33) andalso
                                    (al_nth(2, al_car(Xs)) =:= -1) andalso
                                    al_truthy(xa_fs_x64_flags_dead_p(xa_fs_x64_next_real(al_cdr(Xs))))) of
                                    true -> xa_fs_x64_peep_mul10(al_cdr(Xs), al_cons([62, al_nth(1, al_car(Xs))], Acc));
                                    false -> xa_fs_x64_peep_mul10(al_cdr(Xs), al_cons(al_car(Xs), Acc))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when instruction list `xs` begins with a cold inline OOB trap stub `[(18 5)(1 5 4)|(12 4 8)] (9 "rt_prim_oob") (75)`.
%% Returns the tail after `(75)`, or `'no` when `xs` is not a pure trap stub.
% local
xa_fs_x64_oob_stub_tail(Xs) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_cdr(Xs)) andalso
        (al_car(Xs) =:= [9, "rt_prim_oob"]) andalso
        (al_nth(1, Xs) =:= [75])) of
        true -> al_cdr(al_cdr(Xs));
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            (al_car(Xs) =:= [12, 4, 8]) andalso
            (al_nth(1, Xs) =:= [9, "rt_prim_oob"]) andalso
            (al_nth(2, Xs) =:= [75])) of
            true -> al_cdr(al_cdr(al_cdr(Xs)));
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso
                al_pairp(al_cdr(Xs)) andalso
                al_pairp(al_cdr(al_cdr(Xs))) andalso
                al_pairp(al_cdr(al_cdr(al_cdr(Xs)))) andalso
                (al_car(Xs) =:= [18, 5]) andalso
                (al_nth(1, Xs) =:= [1, 5, 4]) andalso
                (al_nth(2, Xs) =:= [9, "rt_prim_oob"]) andalso
                (al_nth(3, Xs) =:= [75])) of
                true -> al_cdr(al_cdr(al_cdr(al_cdr(Xs))));
                false -> no
            end
        end
    end.

%% Collect local label -> `'oob` for every cold OOB trap stub block (only valid when inline trap mode is active).
% local
xa_fs_x64_find_oob_lbls(Xs, PrevTerm, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> M;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (al_truthy(PrevTerm) andalso
                (Op =:= 0) andalso
                is_number(al_nth(1, Ins)) andalso
                (not (xa_fs_x64_oob_stub_tail(R1) =:= no))) of
                true -> xa_fs_x64_find_oob_lbls(xa_fs_x64_oob_stub_tail(R1), true, al_put(M, al_nth(1, Ins), true));
                false -> xa_fs_x64_find_oob_lbls(R1, ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)), M)
            end
    end.

%% Retarget branches to OOB stub labels in `oob-m` directly to `"rt_prim_oob"` (using rel32 opcodes 5/7) and drop stubs.
% local
xa_fs_x64_fold_inline_oob(Xs, OobM, PrevTerm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (al_truthy(PrevTerm) andalso
                (Op =:= 0) andalso
                is_number(al_nth(1, Ins)) andalso
                maps:is_key(al_nth(1, Ins), OobM)) of
                true -> xa_fs_x64_fold_inline_oob(xa_fs_x64_oob_stub_tail(R1), OobM, true, Acc);
                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), OobM)) of
                    true -> xa_fs_x64_fold_inline_oob(R1, OobM, nil, al_cons([5, al_nth(1, Ins), "rt_prim_oob"], Acc));
                    false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), OobM)) of
                        true -> xa_fs_x64_fold_inline_oob(R1, OobM, true, al_cons([7, "rt_prim_oob"], Acc));
                        false -> xa_fs_x64_fold_inline_oob(
                            R1,
                            OobM,
                            ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)),
                            al_cons(Ins, Acc)
                        )
                    end
                end
            end
    end.

%% Extract a 1..10-instruction return stub ending in `(21)` (`ret`) as `(stub-list . tail)`, or `nil` if not a short stub.
% local
xa_fs_x64_ret_stub(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K > 10)) of
        true -> nil;
        false -> case (al_car(Xs) =:= [21]) of
            true -> al_cons(lists:reverse(al_cons([21], Acc)), al_cdr(Xs));
            false -> case al_truthy(begin
                Op = al_car(al_car(Xs)),
                ((Op =:= 0) orelse
                    (Op =:= 5) orelse
                    (Op =:= 6) orelse
                    (Op =:= 7) orelse
                    (Op =:= 8) orelse
                    (Op =:= 9) orelse
                    (Op =:= 75))
            end) of
                true -> nil;
                false -> xa_fs_x64_ret_stub(al_cdr(Xs), al_wrap((K + 1)), al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Collect duplicate short return-stub labels into `dup-m` (`dup-lbl -> first-lbl`) for tail-merging.
%% Fallthrough stubs may serve as canonical targets (`seen-m`); only unreachable-predecessor duplicates are dropped.
% local
xa_fs_x64_find_dup_rets(Xs, PrevTerm, SeenM, DupM) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> DupM;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case ((Op =:= 0) andalso is_number(al_nth(1, Ins))) of
                true ->
                    St = xa_fs_x64_ret_stub(R1, 0, nil),
                    case (St =:= nil orelse St =:= []) of
                        true -> xa_fs_x64_find_dup_rets(R1, nil, SeenM, DupM);
                        false ->
                            Key = format_sexp(al_car(St)),
                            Lbl = al_nth(1, Ins),
                            case (al_truthy(PrevTerm) andalso maps:is_key(Key, SeenM)) of
                                true -> xa_fs_x64_find_dup_rets(al_cdr(St), true, SeenM, al_put(DupM, Lbl, maps:get(Key, SeenM, nil)));
                                false -> case (not maps:is_key(Key, SeenM)) of
                                    true -> xa_fs_x64_find_dup_rets(al_cdr(St), true, al_put(SeenM, Key, Lbl), DupM);
                                    false -> xa_fs_x64_find_dup_rets(al_cdr(St), true, SeenM, DupM)
                                end
                            end
                    end;
                false ->
                    xa_fs_x64_find_dup_rets(
                        R1,
                        ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)),
                        SeenM,
                        DupM
                    )
            end
    end.

%% Rewrite jumps/jccs targeting duplicate return stubs in `dup-m` to their canonical label and drop the duplicate stubs.
% local
xa_fs_x64_merge_dup_rets(Xs, DupM, PrevTerm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (al_truthy(PrevTerm) andalso
                (Op =:= 0) andalso
                is_number(al_nth(1, Ins)) andalso
                maps:is_key(al_nth(1, Ins), DupM)) of
                true -> St = xa_fs_x64_ret_stub(R1, 0, nil),
                xa_fs_x64_merge_dup_rets(
                    case (St =:= nil orelse St =:= []) of
                        true -> R1;
                        false -> al_cdr(St)
                    end,
                    DupM,
                    true,
                    Acc
                );
                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso maps:is_key(al_nth(2, Ins), DupM)) of
                    true -> xa_fs_x64_merge_dup_rets(
                        R1,
                        DupM,
                        nil,
                        al_cons([5, al_nth(1, Ins), maps:get(al_nth(2, Ins), DupM, nil)], Acc)
                    );
                    false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), DupM)) of
                        true -> Tgt = maps:get(al_nth(1, Ins), DupM, nil),
                        case ((is_list(R1) andalso R1 =/= []) andalso
                            (al_car(al_car(R1)) =:= 0) andalso
                            (al_nth(1, al_car(R1)) =:= Tgt)) of
                            true -> xa_fs_x64_merge_dup_rets(R1, DupM, nil, Acc);
                            false -> xa_fs_x64_merge_dup_rets(R1, DupM, true, al_cons([7, Tgt], Acc))
                        end;
                        false -> xa_fs_x64_merge_dup_rets(
                            R1,
                            DupM,
                            ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 75)),
                            al_cons(Ins, Acc)
                        )
                    end
                end
            end
    end.

%% Find the maximum integer local label in `xs` (so synthetic labels for fallthrough return-stub merging never collide).
% local
xa_fs_x64_max_lbl(Xs, Mx) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Mx;
        false ->
            Ins = al_car(Xs),
            xa_fs_x64_max_lbl(
                al_cdr(Xs),
                case ((al_car(Ins) =:= 0) andalso is_number(al_nth(1, Ins)) andalso (al_nth(1, Ins) > Mx)) of
                    true -> al_nth(1, Ins);
                    false -> Mx
                end
            )
    end.

%% Find the maximum integer local label across all x86-64 leaf IR lists in `irs`.
% local
xa_fs_x64_max_lbl_all(Irs, Mx) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Mx;
        false -> xa_fs_x64_max_lbl_all(al_cdr(Irs), xa_fs_x64_max_lbl(al_car(Irs), Mx))
    end.

%% Insert synthetic labels before unlabeled 1..3-instruction fallthrough return stubs after conditional branches
%% so duplicate labeled return stubs can tail-merge into them; returns `(cons rewritten-ir next-lbl)`.
% local
xa_fs_x64_label_fallthrough_rets(Xs, NextLbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), NextLbl);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 5) orelse (Op =:= 6)) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                (not (al_car(al_car(R1)) =:= 0)) andalso
                (not al_null(xa_fs_x64_ret_stub(R1, 0, nil)))) of
                true -> xa_fs_x64_label_fallthrough_rets(R1, al_wrap((NextLbl + 1)), [[0, NextLbl] | al_cons(Ins, Acc)]);
                false -> xa_fs_x64_label_fallthrough_rets(R1, NextLbl, al_cons(Ins, Acc))
            end
    end.

%% True when x86-64 MIR opcode `op` is a pure register/ALU op safe to inline across a 1..2-insn jmp trampoline.
% local
xa_fs_x64_tramp_op_p(Op) ->
    ((Op =:= 1) orelse
        (Op =:= 4) orelse
        (Op =:= 11) orelse
        (Op =:= 12) orelse
        (Op =:= 14) orelse
        (Op =:= 23) orelse
        (Op =:= 24) orelse
        (Op =:= 25) orelse
        (Op =:= 26) orelse
        (Op =:= 27) orelse
        (Op =:= 31) orelse
        (Op =:= 32) orelse
        (Op =:= 33) orelse
        (Op =:= 163)).

%% True when `l` is a local intra-leaf MIR label (integer or non-entry/non-trap string).
% local
xa_fs_x64_loc_lbl_p(L, Entry) ->
    (is_number(L) orelse
        (is_list(L) andalso (not (L =:= Entry)) andalso (not (L =:= "rt_prim_oob")))).

%% Match 1..2 pure ops followed by `(7|8 L2)` after label `lbl`, returning `(ops-list . L2)` or `nil`.
% local
xa_fs_x64_tramp_body(Xs, Lbl, Entry, N, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (N > 2)) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case ((N > 0) andalso
                ((Op =:= 7) orelse (Op =:= 8)) andalso
                al_truthy(xa_fs_x64_loc_lbl_p(al_nth(1, Ins), Entry)) andalso
                (not (al_nth(1, Ins) =:= Lbl))) of
                true -> al_cons(lists:reverse(Acc), al_nth(1, Ins));
                false -> case al_truthy(xa_fs_x64_tramp_op_p(Op)) of
                    true -> xa_fs_x64_tramp_body(al_cdr(Xs), Lbl, Entry, al_wrap((N + 1)), al_cons(Ins, Acc));
                    false -> nil
                end
            end
    end.

%% Collect local labels `L -> (ops . L2)` that are 1..2-instruction unconditional-jump trampolines.
% local
xa_fs_x64_find_tramps(Xs, Entry, Tm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tm;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((al_car(Ins) =:= 0) andalso al_truthy(xa_fs_x64_loc_lbl_p(al_nth(1, Ins), Entry))) of
                true ->
                    Tb = xa_fs_x64_tramp_body(R1, al_nth(1, Ins), Entry, 0, nil),
                    xa_fs_x64_find_tramps(
                        R1,
                        Entry,
                        case (Tb =:= nil orelse Tb =:= []) of
                            true -> Tm;
                            false -> al_put(Tm, al_nth(1, Ins), Tb)
                        end
                    );
                false -> xa_fs_x64_find_tramps(R1, Entry, Tm)
            end
    end.

%% Inline 1..2-instruction jmp trampolines at `(7|8 L)` sites so double-jump chains collapse to one jump.
% local
xa_fs_x64_thread_jmps(Xs, Tm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), Tm)) of
                true ->
                    Tb = maps:get(al_nth(1, Ins), Tm, nil),
                    Ops = al_car(Tb),
                    Tgt = al_cdr(Tb),
                    xa_fs_x64_thread_jmps(R1, Tm, al_cons([7, Tgt], xa_rev_prepend(Ops, Acc)));
                false -> xa_fs_x64_thread_jmps(R1, Tm, al_cons(Ins, Acc))
            end
    end.

%% Collect loop-latch labels `L_lat -> (cmp-ins cc L_body L_exit)` where `(0 L_lat)` is `(cmp/test); (jcc L_body); (0 L_exit)`.
% local
xa_fs_x64_find_latches(Xs, Entry, Lm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Lm;
        false ->
            Ins = al_car(Xs),
            R1 = al_cdr(Xs),
            case ((al_car(Ins) =:= 0) andalso
                al_truthy(xa_fs_x64_loc_lbl_p(al_nth(1, Ins), Entry)) andalso
                (is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_cdr(R1)) andalso
                al_pairp(al_cdr(al_cdr(R1)))) of
                true ->
                    Cins = al_car(R1),
                    Cop = al_car(Cins),
                    Jins = al_car(al_cdr(R1)),
                    Jop = al_car(Jins),
                    Eins = al_car(al_cdr(al_cdr(R1))),
                    case (((Cop =:= 10) orelse (Cop =:= 22) orelse (Cop =:= 28)) andalso
                        ((Jop =:= 5) orelse (Jop =:= 6)) andalso
                        al_truthy(xa_be_x64_invertible_cc_p(al_nth(1, Jins))) andalso
                        al_truthy(xa_fs_x64_loc_lbl_p(al_nth(2, Jins), Entry)) andalso
                        (al_car(Eins) =:= 0) andalso
                        al_truthy(xa_fs_x64_loc_lbl_p(al_nth(1, Eins), Entry))) of
                        true ->
                            xa_fs_x64_find_latches(
                                R1,
                                Entry,
                                al_put(Lm, al_nth(1, Ins), [Cins, al_nth(1, Jins), al_nth(2, Jins), al_nth(1, Eins)])
                            );
                        false -> xa_fs_x64_find_latches(R1, Entry, Lm)
                    end;
                false -> xa_fs_x64_find_latches(R1, Entry, Lm)
            end
    end.

%% Return the local label of the first non-alignment instruction in `xs` if it is `(0 L)`, else `nil`.
% local
xa_fs_x64_next_lbl(Xs, Entry) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Op = al_car(al_car(Xs)),
            case ((Op =:= 50) orelse (Op =:= 51) orelse (Op =:= 191)) of
                true -> xa_fs_x64_next_lbl(al_cdr(Xs), Entry);
                false -> case ((Op =:= 0) andalso al_truthy(xa_fs_x64_loc_lbl_p(al_nth(1, al_car(Xs)), Entry))) of
                    true -> al_nth(1, al_car(Xs));
                    false -> nil
                end
            end
    end.

%% Invert top-tested loop entry `(7|8 L_lat)` immediately before `[align] (0 L_body)` into `cmp; (5 inv-cc L_exit)` fallthrough.
% local
xa_fs_x64_invert_prehead(Xs, Entry, Lm, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (((Op =:= 7) orelse (Op =:= 8)) andalso maps:is_key(al_nth(1, Ins), Lm)) of
                true ->
                    Lat = maps:get(al_nth(1, Ins), Lm, nil),
                    Nl = xa_fs_x64_next_lbl(R1, Entry),
                    case ((not (Nl =:= nil orelse Nl =:= [])) andalso (Nl =:= al_nth(2, Lat))) of
                        true ->
                            xa_fs_x64_invert_prehead(
                                R1,
                                Entry,
                                Lm,
                                [[5, xa_be_x64_invert_cc(al_nth(1, Lat)), al_nth(3, Lat)] | al_cons(al_nth(0, Lat), Acc)]
                            );
                        false -> xa_fs_x64_invert_prehead(R1, Entry, Lm, al_cons(Ins, Acc))
                    end;
                false -> xa_fs_x64_invert_prehead(R1, Entry, Lm, al_cons(Ins, Acc))
            end
    end.

%% Apply freestanding `-O2` x86-64 MIR cleanup using module-unique `next-lbl`; returns `(cons cleaned-ir next-lbl')`.
% local
xa_fs_x64_o2_clean(Ir, ExtTrapP, NextLbl) ->
    A = xa_fs_x64_peep_mul10(Ir, nil),
    B = case al_truthy(ExtTrapP) of
        true -> A;
        false ->
            Om = xa_fs_x64_find_oob_lbls(A, nil, #{}),
            case (al_len(Om) =:= 0) of
                true -> A;
                false -> xa_fs_x64_fold_inline_oob(A, Om, nil, nil)
            end
    end,
    Lr = xa_fs_x64_label_fallthrough_rets(B, NextLbl, nil),
    B1 = al_car(Lr),
    Nl1 = al_cdr(Lr),
    Dm = xa_fs_x64_find_dup_rets(B1, nil, #{}, #{}),
    case (al_len(Dm) =:= 0) of
        true -> al_cons(B, NextLbl);
        false -> al_cons(xa_fs_x64_merge_dup_rets(B1, Dm, nil, nil), Nl1)
    end.

%% Run post-strip `-O2` jump-trampoline threading and top-tested loop-preheader inversion on normalized x86-64 MIR.
% local
xa_fs_x64_o2_post_norm(Ir) ->
    Entry = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(al_car(Ir)) =:= 0)) of
        true -> al_nth(1, al_car(Ir));
        false -> ""
    end,
    Tm = xa_fs_x64_find_tramps(Ir, Entry, #{}),
    A = case (al_len(Tm) =:= 0) of
        true -> Ir;
        false -> xa_fs_x64_thread_jmps(Ir, Tm, nil)
    end,
    Lm = xa_fs_x64_find_latches(A, Entry, #{}),
    case (al_len(Lm) =:= 0) of
        true -> A;
        false -> xa_fs_x64_invert_prehead(A, Entry, Lm, nil)
    end.

%% Peephole, preserve call-traps under `ext-trap-p`, strip disallowed internal alignments, and relax each x86-64 leaf
%% independently using module-unique synthetic labels (never colliding across leaves in `--emit-mir`).
% local
xa_fs_x64_prep_leaves(Irs, Cmod, O2P, ExtTrapP, LeafAlign, NextLbl, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ir0 = al_car(Irs),
            Cr = case al_truthy(O2P) of
                true -> xa_fs_x64_o2_clean(xa_peephole_o2(Ir0), ExtTrapP, NextLbl);
                false -> al_cons(xa_peephole_for_mod(Ir0, Cmod), NextLbl)
            end,
            Ir1 = al_car(Cr),
            Nl1 = al_cdr(Cr),
            KeepA16 = case al_truthy(O2P) of true -> (LeafAlign >= 16); false -> nil end,
            Ir2a = xa_be_x64_peep_keep_call_trap(xa_fs_x64_strip_align(xa_norm_insts(Ir1), KeepA16, nil), ExtTrapP),
            Ir2 = case al_truthy(O2P) of
                true -> xa_fs_x64_o2_post_norm(Ir2a);
                false -> Ir2a
            end,
            Rel = xa_relax_code_chunk(Ir2, 0, 0, nil),
            xa_fs_x64_prep_leaves(
                al_cdr(Irs),
                Cmod,
                O2P,
                ExtTrapP,
                LeafAlign,
                Nl1,
                al_cons(al_cons(al_nth(0, Rel), al_nth(2, Rel)), Acc)
            )
    end.

%% Strip all backend alignment directives (`align8`/`align16`/`align32`) from an AArch64 leaf IR list.
% local
xa_fs_a64_strip_align(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Op = al_car(al_car(Xs)),
            case ((Op =:= align8) orelse (Op =:= align16) orelse (Op =:= align32)) of
                true -> xa_fs_a64_strip_align(al_cdr(Xs), Acc);
                false -> xa_fs_a64_strip_align(al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
    end.

%% Return actual encoded byte length of one AArch64 MIR instruction (`0` for `lbl`, `8` for `*-far` branches, `4` otherwise).
% local
xa_fs_a64_inst_size(Ins) ->
    case al_car(Ins) of
        lbl -> 0;
        AlCase_1 when AlCase_1 =:= 'b-far'; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= 'tbnz-far' -> 8;
        _ -> 4
    end.

%% Sum exact byte lengths of all instructions in an AArch64 leaf IR list.
% local
xa_fs_a64_inst_bytes(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_fs_a64_inst_bytes(al_cdr(Xs), al_wrap((Acc + xa_fs_a64_inst_size(al_car(Xs)))))
    end.

%% Prepare AArch64 leaves by stripping internal alignment directives and recording exact non-padded byte sizes.
% local
xa_fs_a64_prep_leaves(Irs, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ir1 = xa_fs_a64_strip_align(al_car(Irs), nil),
            xa_fs_a64_prep_leaves(al_cdr(Irs), al_cons(al_cons(xa_fs_a64_inst_bytes(Ir1, 0), Ir1), Acc))
    end.

%% True when any instruction in `irs` (list of leaf IR lists) references `"rt_prim_oob"`.
% local
xa_fs_ir_uses_oob_p(Xs, IsX64) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Hit = case al_truthy(IsX64) of
                true ->
                    ((((Op =:= 5) orelse (Op =:= 6)) andalso (al_nth(2, Ins) =:= "rt_prim_oob")) orelse
                        (((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 9)) andalso (al_nth(1, Ins) =:= "rt_prim_oob")));
                false ->
                    case Op of
                        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl -> (al_nth(1, Ins) =:= "rt_prim_oob");
                        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far' -> (al_nth(2, Ins) =:= "rt_prim_oob");
                        AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far' -> (al_nth(3, Ins) =:= "rt_prim_oob");
                        _ -> nil
                    end
            end,
            case al_truthy(Hit) of
                true -> true;
                false -> xa_fs_ir_uses_oob_p(al_cdr(Xs), IsX64)
            end
    end.

%% Scan all leaf IR lists for any `"rt_prim_oob"` reference.
% local
xa_fs_any_oob_p(Prepped, IsX64) ->
    case (Prepped =:= nil orelse Prepped =:= []) of
        true -> nil;
        false -> case al_truthy(xa_fs_ir_uses_oob_p(al_cdr(al_car(Prepped)), IsX64)) of
            true -> true;
            false -> xa_fs_any_oob_p(al_cdr(Prepped), IsX64)
        end
    end.

%% Build `k` consecutive AArch64 `(nop)` instructions onto `acc`.
% local
xa_fs_a64_nops(K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_fs_a64_nops(al_wrap((K - 1)), al_cons([nop], Acc))
    end.

%% Shift integer local labels in an x86-64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
% local
xa_fs_x64_shift_lbls(Xs, Base, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Ins1 = case (((Op =:= 0) orelse (Op =:= 7) orelse (Op =:= 8)) andalso is_number(al_nth(1, Ins))) of
                true -> [Op, al_wrap((al_nth(1, Ins) + Base))];
                false -> case (((Op =:= 5) orelse (Op =:= 6)) andalso is_number(al_nth(2, Ins))) of
                    true -> [Op, al_nth(1, Ins), al_wrap((al_nth(2, Ins) + Base))];
                    false -> Ins
                end
            end,
            xa_fs_x64_shift_lbls(al_cdr(Xs), Base, al_cons(Ins1, Acc))
    end.

%% Shift integer local labels in an AArch64 leaf IR list by `base` so sibling leaves never collide in `flat-ir`.
% local
xa_fs_a64_shift_lbls(Xs, Base, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Ins1 = case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> case is_number(al_nth(1, Ins)) of
                    true -> [Op, al_wrap((al_nth(1, Ins) + Base))];
                    false -> Ins
                end;
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far' -> case is_number(al_nth(2, Ins)) of
                    true -> [Op, al_nth(1, Ins), al_wrap((al_nth(2, Ins) + Base))];
                    false -> Ins
                end;
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far' -> case is_number(al_nth(3, Ins)) of
                    true -> [Op, al_nth(1, Ins), al_nth(2, Ins), al_wrap((al_nth(3, Ins) + Base))];
                    false -> Ins
                end;
                _ -> Ins
            end,
            xa_fs_a64_shift_lbls(al_cdr(Xs), Base, al_cons(Ins1, Acc))
    end.

%% Concatenate prepped leaves with exact inter-leaf NOP padding for `leaf-align`; returns `(list flat-ir layout-list total-sz)`.
%% Each layout entry is `(list raw-nm mir-nm emit-nm start-off exact-sz abi-words isr-p priv-p)`.
% local
xa_fs_layout_leaves(Prepped, Leaves, Isa, LeafAlign, PrivM, Idx, CurOff, FlatRev, LayRev) ->
    case ((Prepped =:= nil orelse Prepped =:= []) andalso (Leaves =:= nil orelse Leaves =:= [])) of
        true -> [lists:reverse(FlatRev), lists:reverse(LayRev), CurOff];
        false -> case ((Prepped =:= nil orelse Prepped =:= []) orelse (Leaves =:= nil orelse Leaves =:= [])) of
            true -> error("freestanding: leaf count mismatch between compiled IR and source metadata");
            false -> IsX64 = (Isa =:= "x86-64"),
            P = al_car(Prepped),
            ExactSz = al_car(P),
            Lbase = al_wrap((Idx * 100000)),
            Ir = case (Lbase =:= 0) of
                true -> al_cdr(P);
                false -> case al_truthy(IsX64) of
                    true -> xa_fs_x64_shift_lbls(al_cdr(P), Lbase, nil);
                    false -> xa_fs_a64_shift_lbls(al_cdr(P), Lbase, nil)
                end
            end,
            Lf = al_car(Leaves),
            Raw = al_nth(0, Lf),
            Emit = al_nth(1, Lf),
            MirNm = case al_truthy(IsX64) of
                true -> ("xfn:" ++ Raw);
                false -> Raw
            end,
            Rem = case (CurOff =:= 0) of
                true -> 0;
                false -> al_mod(CurOff, LeafAlign)
            end,
            Pad = case (Rem =:= 0) of
                true -> 0;
                false -> al_wrap((LeafAlign - Rem))
            end,
            StartOff = al_wrap((CurOff + Pad)),
            Flat1 = case (Pad =:= 0) of
                true -> FlatRev;
                false -> case al_truthy(IsX64) of
                    true -> al_cons([48, xa_obj_chunks_str(xa_push_nops_raw(Pad, nil))], FlatRev);
                    false -> xa_fs_a64_nops((Pad bsr 2), FlatRev)
                end
            end,
            Flat2 = xa_rev_prepend(Ir, Flat1),
            Ent = [Raw, MirNm, Emit, StartOff, ExactSz, al_nth(3, Lf), al_nth(4, Lf), maps:get(Raw, PrivM, nil)],
            xa_fs_layout_leaves(
                al_cdr(Prepped),
                al_cdr(Leaves),
                Isa,
                LeafAlign,
                PrivM,
                al_wrap((Idx + 1)),
                al_wrap((StartOff + ExactSz)),
                Flat2,
                al_cons(Ent, LayRev)
            )
        end
    end.

%% Encode x86-64 flattened stream for external trap mode: emits `(e8 00 00 00 00)` + relocation + `0f 0b` (`ud2`)
%% for `(9 "rt_prim_oob") (75)` while keeping canonical `(75)` in MIR.
% local
xa_fs_x64_enc_ext_loop(Xs, Pos, Lbls, TrapSym, ChunksAcc, TrelsAcc, R4Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [xa_obj_chunks_str(ChunksAcc), lists:reverse(TrelsAcc), lists:reverse(R4Acc)];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            R1 = al_cdr(Xs),
            case (Op =:= 0) of
                true -> xa_fs_x64_enc_ext_loop(R1, Pos, Lbls, TrapSym, ChunksAcc, TrelsAcc, R4Acc);
                false -> case (Op =:= 48) of
                    true -> S = al_nth(1, Ins),
                    xa_fs_x64_enc_ext_loop(
                        R1,
                        al_wrap((Pos + al_len(S))),
                        Lbls,
                        TrapSym,
                        al_cons(S, ChunksAcc),
                        TrelsAcc,
                        R4Acc
                    );
                    false -> case ((Op =:= 9) andalso (al_nth(1, Ins) =:= "rt_prim_oob")) of
                        true -> case (not ((is_list(R1) andalso R1 =/= []) andalso (al_car(R1) =:= [75]))) of
                            true -> error("freestanding: external call rt_prim_oob missing trailing (75) trap tail at encode");
                            false ->
                                Off = al_wrap((Pos + 1)),
                                CallUd2 = bytes_concat([bytes_byte(232), bytes_u32(0), bytes_byte(15), bytes_byte(11)]),
                                Tr = xa_obj_mk_treloc(Off, 'x64-plt32', ext, TrapSym, 0, al_wrap((Pos + 5))),
                                R4 = [Off, 4, TrapSym, -4],
                                xa_fs_x64_enc_ext_loop(
                                    al_cdr(R1),
                                    al_wrap((Pos + 7)),
                                    Lbls,
                                    TrapSym,
                                    al_cons(CallUd2, ChunksAcc),
                                    al_cons(Tr, TrelsAcc),
                                    al_cons(R4, R4Acc)
                                )
                        end;
                        false -> Sz = xa_inst_size(Ins, Pos),
                        xa_fs_x64_enc_ext_loop(
                            R1,
                            al_wrap((Pos + Sz)),
                            Lbls,
                            TrapSym,
                            xa_pass2_raw_loop([Ins], Pos, 0, Lbls, ChunksAcc),
                            TrelsAcc,
                            R4Acc
                        )
                    end
                end
            end
    end.

%% Verify 1-to-1 site-opcode and 4-tuple relocation binding on x86-64 external trap bytes.
% local
xa_fs_x64_verify_ext_relocs(R4s, Code, TrapSym) ->
    case (R4s =:= nil orelse R4s =:= []) of
        true -> true;
        false ->
            R = al_car(R4s),
            Off = al_nth(0, R),
            Rt = al_nth(1, R),
            Sym = al_nth(2, R),
            Add = al_nth(3, R),
            case ((Rt =:= 4) andalso
                (Sym =:= TrapSym) andalso
                (Add =:= -4) andalso
                (Off >= 1) andalso
                (al_wrap((Off + 6)) =< al_len(Code)) andalso
                (al_at(Code, al_wrap((Off - 1))) =:= 232) andalso
                (al_at(Code, Off) =:= 0) andalso
                (al_at(Code, al_wrap((Off + 1))) =:= 0) andalso
                (al_at(Code, al_wrap((Off + 2))) =:= 0) andalso
                (al_at(Code, al_wrap((Off + 3))) =:= 0) andalso
                (al_at(Code, al_wrap((Off + 4))) =:= 15) andalso
                (al_at(Code, al_wrap((Off + 5))) =:= 11)) of
                true -> xa_fs_x64_verify_ext_relocs(al_cdr(R4s), Code, TrapSym);
                false -> error("freestanding: x86-64 external trap relocation site-opcode binding check failed")
            end
    end.

%% Encode AArch64 flattened stream for external trap mode, emitting `bl #0` + `R_AARCH64_CALL26` for `(bl "rt_prim_oob")`.
% local
xa_fs_a64_enc_ext_loop(Xs, Pos, Lbls, TrapSym, ChunksAcc, TrelsAcc, R4Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [xa_obj_chunks_str(ChunksAcc), lists:reverse(TrelsAcc), lists:reverse(R4Acc)];
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            case (Op =:= lbl) of
                true -> xa_fs_a64_enc_ext_loop(al_cdr(Xs), Pos, Lbls, TrapSym, ChunksAcc, TrelsAcc, R4Acc);
                false -> case ((Op =:= bl) andalso (al_nth(1, Ins) =:= "rt_prim_oob")) of
                    true -> Tr = xa_obj_mk_treloc(Pos, 'a64-call26', ext, TrapSym, 0, al_wrap((Pos + 4))),
                    R4 = [Pos, 283, TrapSym, 0],
                    xa_fs_a64_enc_ext_loop(
                        al_cdr(Xs),
                        al_wrap((Pos + 4)),
                        Lbls,
                        TrapSym,
                        al_cons(bytes_u32(2483027968), ChunksAcc),
                        al_cons(Tr, TrelsAcc),
                        al_cons(R4, R4Acc)
                    );
                    false -> Isz = xa_fs_a64_inst_size(Ins),
                    xa_fs_a64_enc_ext_loop(
                        al_cdr(Xs),
                        al_wrap((Pos + Isz)),
                        Lbls,
                        TrapSym,
                        xa_be_a64_encode_loop([Ins], Pos, 0, Lbls, ChunksAcc),
                        TrelsAcc,
                        R4Acc
                    )
                end
            end
    end.

%% Verify 1-to-1 site-opcode (`bl #0` + `brk #0`) and 4-tuple relocation binding on AArch64 external trap bytes.
% local
xa_fs_a64_verify_ext_relocs(R4s, Code, TrapSym) ->
    case (R4s =:= nil orelse R4s =:= []) of
        true -> true;
        false ->
            R = al_car(R4s),
            Off = al_nth(0, R),
            Rt = al_nth(1, R),
            Sym = al_nth(2, R),
            Add = al_nth(3, R),
            case ((Rt =:= 283) andalso
                (Sym =:= TrapSym) andalso
                (Add =:= 0) andalso
                (Off >= 0) andalso
                (al_wrap((Off + 8)) =< al_len(Code)) andalso
                (al_sub(Code, Off, al_wrap((Off + 4))) =:= bytes_u32(2483027968)) andalso
                (al_sub(Code, al_wrap((Off + 4)), al_wrap((Off + 8))) =:= bytes_u32(3558866944))) of
                true -> xa_fs_a64_verify_ext_relocs(al_cdr(R4s), Code, TrapSym);
                false -> error("freestanding: AArch64 external trap relocation site-opcode binding check failed")
            end
    end.

%% Encode the authoritative flattened stream, enforcing two-base parity (B1=0x02000000, B2=0x42000000+leaf_align)
%% on closed builds and 1-to-1 relocation/site-opcode binding on external trap builds.
%% Returns `(list code-bytes trelocs r4-relocs oob-off-or-nil)`.
% local
xa_fs_encode_authoritative(FlatIr, TotalSz, Isa, LeafAlign, HasOob, TrapMode, TrapSym) ->
    IsX64 = (Isa =:= "x86-64"),
    ExtP = case al_truthy(HasOob) of true -> (not (TrapMode =:= inline)); false -> nil end,
    OobOff = case (al_truthy(HasOob) andalso (TrapMode =:= inline)) of
        true -> TotalSz;
        false -> nil
    end,
    FullIr = case (al_truthy(HasOob) andalso (TrapMode =:= inline)) of
        true ->
            xa_append_fast(
                FlatIr,
                case al_truthy(IsX64) of
                    true -> [[0, "rt_prim_oob"], [48, (bytes_byte(15) ++ bytes_byte(11))]];
                    false -> [[lbl, "rt_prim_oob"], [brk, 1]]
                end
            );
        false -> FlatIr
    end,
    ExpSz = case (OobOff =:= nil orelse OobOff =:= []) of
        true -> TotalSz;
        false ->
            al_wrap((TotalSz + case al_truthy(IsX64) of
    true -> 2;
    false -> 4
end))
    end,
    B1 = 33554432,
    B2 = al_wrap((1107296256 + LeafAlign)),
    case (al_truthy(IsX64) andalso (not al_truthy(ExtP))) of
        true -> P1 = xa_pass1_loop(FullIr, 0, B1, #{}),
        P2 = xa_pass1_loop(FullIr, 0, B2, #{}),
        C1 = xa_obj_chunks_str(xa_pass2_raw_loop(FullIr, 0, B1, al_cdr(P1), nil)),
        C2 = xa_obj_chunks_str(xa_pass2_raw_loop(FullIr, 0, B2, al_cdr(P2), nil)),
        case (not (C1 =:= C2)) of
            true -> error("freestanding: x86-64 two-base position-independence parity mismatch");
            false -> case (not (al_len(C1) =:= ExpSz)) of
                true -> error("freestanding: x86-64 encoded code length diverged from layout");
                false -> [C1, nil, nil, OobOff]
            end
        end;
        false -> case (al_truthy(IsX64) andalso al_truthy(ExtP)) of
            true -> P0 = xa_pass1_loop(FullIr, 0, 0, #{}),
            Er = xa_fs_x64_enc_ext_loop(FullIr, 0, al_cdr(P0), TrapSym, nil, nil, nil),
            C1_1 = al_nth(0, Er),
            case (not (al_len(C1_1) =:= ExpSz)) of
                true -> error("freestanding: x86-64 external-trap code length diverged from layout");
                false ->
                    _V = xa_fs_x64_verify_ext_relocs(al_nth(2, Er), C1_1, TrapSym),
                    [C1_1, al_nth(1, Er), al_nth(2, Er), nil]
            end;
            false -> case ((not al_truthy(IsX64)) andalso (not al_truthy(ExtP))) of
                true -> L1 = xa_be_a64_layout_code_fixpoint(FullIr, 0, B1),
                L2 = xa_be_a64_layout_code_fixpoint(FullIr, 0, B2),
                _Nd = case ((FullIr =:= al_nth(2, L1)) andalso (FullIr =:= al_nth(2, L2))) of
                    true -> true;
                    false -> error("freestanding: AArch64 branch relaxation drifted from verified MIR")
                end,
                C1_2 = xa_obj_chunks_str(xa_be_a64_encode_loop(FullIr, 0, B1, al_nth(1, L1), nil)),
                C2_1 = xa_obj_chunks_str(xa_be_a64_encode_loop(FullIr, 0, B2, al_nth(1, L2), nil)),
                case (not (C1_2 =:= C2_1)) of
                    true -> error("freestanding: AArch64 two-base position-independence parity mismatch");
                    false -> case (not (al_len(C1_2) =:= ExpSz)) of
                        true -> error("freestanding: AArch64 encoded code length diverged from layout");
                        false -> [C1_2, nil, nil, OobOff]
                    end
                end;
                false -> L0 = xa_be_a64_layout_code_fixpoint(FullIr, 0, 0),
                _Nd_1 = case (FullIr =:= al_nth(2, L0)) of
                    true -> true;
                    false -> error("freestanding: AArch64 external-trap branch relaxation drifted from verified MIR")
                end,
                Er_1 = xa_fs_a64_enc_ext_loop(FullIr, 0, al_nth(1, L0), TrapSym, nil, nil, nil),
                C1_3 = al_nth(0, Er_1),
                case (not (al_len(C1_3) =:= ExpSz)) of
                    true -> error("freestanding: AArch64 external-trap code length diverged from layout");
                    false ->
                        _V_1 = xa_fs_a64_verify_ext_relocs(al_nth(2, Er_1), C1_3, TrapSym),
                        [C1_3, al_nth(1, Er_1), al_nth(2, Er_1), nil]
                end
            end
        end
    end.

%% Encode an arbitrary-precision unsigned 64-bit integer as 8 little-endian bytes.
% local
xa_fs_u64_le_loop(V, K, Acc) ->
    case (K =< 0) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xa_fs_u64_le_loop(al_div(V, 256), al_wrap((K - 1)), al_cons(bytes_byte(al_mod(V, 256)), Acc))
    end.

%% Return the 8-byte little-endian binary string encoding of unsigned 64-bit integer `v`.
% local
xa_fs_u64_le(V) ->
    xa_fs_u64_le_loop(V, 8, nil).

%% Return the 2-byte little-endian binary string encoding of unsigned 16-bit integer `v`.
% local
xa_fs_u16_le(V) ->
    (bytes_byte((V band 255)) ++ bytes_byte(((V bsr 8) band 255))).

%% Return a string of `n` zero bytes.
% local
xa_fs_zeros(N) ->
    xa_obj_elf_zeros_str(N).

%% Read little-endian unsigned 16-bit integer from binary string `s` at byte offset `off`.
% local
xa_fs_rd_u16_le(S, Off) ->
    (al_at(S, Off) bor al_wrap((al_at(S, al_wrap((Off + 1))) bsl 8))).

%% Read little-endian unsigned 32-bit integer from binary string `s` at byte offset `off`.
% local
xa_fs_rd_u32_le(S, Off) ->
    (xa_fs_rd_u16_le(S, Off) bor al_wrap((xa_fs_rd_u16_le(S, al_wrap((Off + 2))) bsl 16))).

%% Read little-endian unsigned 64-bit integer from `s[off..off+8)` as arbitrary-precision int.
% local
xa_fs_rd_u64_le(S, Off) ->
    (xa_fs_rd_u32_le(S, Off) + (xa_fs_rd_u32_le(S, al_wrap((Off + 4))) * 4294967296)).

%% Read little-endian signed 64-bit integer from `s[off..off+8)`.
% local
xa_fs_rd_i64_le(S, Off) ->
    U = xa_fs_rd_u64_le(S, Off),
    case (U >= 9223372036854775808) of
        true -> (U - 18446744073709551616);
        false -> U
    end.

%% Read NUL-terminated ASCII C string from `s` starting at byte offset `off`.
% local
xa_fs_rd_cstr_loop(S, I, N) ->
    case ((I >= N) orelse (al_at(S, I) =:= 0)) of
        true -> I;
        false -> xa_fs_rd_cstr_loop(S, al_wrap((I + 1)), N)
    end.

%% Return NUL-terminated string in `s` starting at `off`.
% local
xa_fs_rd_cstr(S, Off) ->
    al_sub(S, Off, xa_fs_rd_cstr_loop(S, Off, al_len(S))).

%% Index ELF64 section headers into map `sec-name -> (cons sh-off sh-size)`.
% local
xa_fs_elf_index_shdrs(Bs, Shoff, Shent, I, N, ShstrOff, M) ->
    case (I >= N) of
        true -> M;
        false ->
            P = al_wrap((Shoff + al_wrap((I * Shent)))),
            Nm = xa_fs_rd_cstr(Bs, al_wrap((ShstrOff + xa_fs_rd_u32_le(Bs, P)))),
            Off = xa_fs_rd_u64_le(Bs, al_wrap((P + 24))),
            Sz = xa_fs_rd_u64_le(Bs, al_wrap((P + 32))),
            xa_fs_elf_index_shdrs(
                Bs,
                Shoff,
                Shent,
                al_wrap((I + 1)),
                N,
                ShstrOff,
                al_put(M, Nm, al_cons(Off, Sz))
            )
    end.

%% Parse every 24-byte `Elf64_Rela` entry from emitted `.rela<sec>` bytes into 4-tuples `(r_offset r_type target_sym r_addend)`.
% local
xa_fs_parse_obj_relas(Bs, Off, End, SymOff, StrOff, Acc) ->
    case (Off >= End) of
        true -> lists:reverse(Acc);
        false ->
            Roff = xa_fs_rd_u64_le(Bs, Off),
            Rtype = xa_fs_rd_u32_le(Bs, al_wrap((Off + 8))),
            Rsym = xa_fs_rd_u32_le(Bs, al_wrap((Off + 12))),
            Radd = xa_fs_rd_i64_le(Bs, al_wrap((Off + 16))),
            StName = xa_fs_rd_u32_le(Bs, al_wrap((SymOff + al_wrap((Rsym * 24))))),
            Tnm = xa_fs_rd_cstr(Bs, al_wrap((StrOff + StName))),
            xa_fs_parse_obj_relas(
                Bs,
                al_wrap((Off + 24)),
                End,
                SymOff,
                StrOff,
                al_cons([Roff, Rtype, Tnm, Radd], Acc)
            )
    end.

%% Parse ACTUAL emitted ELF64 `.o` bytes and verify `.rela<sec-name>` 4-tuples and `.text` site opcodes 1-to-1.
% local
xa_fs_verify_emitted_obj_relas(ObjBytes, ExpectedR4s, SecName, IsX64, TrapSym) ->
    Shoff = xa_fs_rd_u64_le(ObjBytes, 40),
    Shent = xa_fs_rd_u16_le(ObjBytes, 58),
    Shnum = xa_fs_rd_u16_le(ObjBytes, 60),
    Shstrndx = xa_fs_rd_u16_le(ObjBytes, 62),
    ShstrOff = xa_fs_rd_u64_le(ObjBytes, al_wrap((al_wrap((Shoff + al_wrap((Shstrndx * Shent)))) + 24))),
    Smap = xa_fs_elf_index_shdrs(ObjBytes, Shoff, Shent, 0, Shnum, ShstrOff, #{}),
    Tsec = maps:get(SecName, Smap, nil),
    Rsec = maps:get((".rela" ++ SecName), Smap, nil),
    Symsec = maps:get(".symtab", Smap, nil),
    Strsec = maps:get(".strtab", Smap, nil),
    _Chk = case ((is_list(Tsec) andalso Tsec =/= []) andalso
        (is_list(Rsec) andalso Rsec =/= []) andalso
        (is_list(Symsec) andalso Symsec =/= []) andalso
        (is_list(Strsec) andalso Strsec =/= [])) of
        true -> true;
        false -> error("freestanding: emitted .o missing required section headers for relocation verification")
    end,
    EmittedText = al_sub(ObjBytes, al_car(Tsec), al_wrap((al_car(Tsec) + al_cdr(Tsec)))),
    ParsedR4s = xa_fs_parse_obj_relas(
        ObjBytes,
        al_car(Rsec),
        al_wrap((al_car(Rsec) + al_cdr(Rsec))),
        al_car(Symsec),
        al_car(Strsec),
        nil
    ),
    case (not (ParsedR4s =:= ExpectedR4s)) of
        true -> error("freestanding: emitted .rela section entries diverged from verified MIR trap relocations");
        false -> case (ParsedR4s =:= nil orelse ParsedR4s =:= []) of
            true -> ObjBytes;
            false -> case al_truthy(IsX64) of
                true -> xa_fs_x64_verify_ext_relocs(ParsedR4s, EmittedText, TrapSym);
                false -> xa_fs_a64_verify_ext_relocs(ParsedR4s, EmittedText, TrapSym)
            end,
            ObjBytes
        end
    end.

%% Build `ET_REL` `.o` bytes via `xa-obj-elf-emit` and verify emitted `.rela<sec-name>` bytes 1-to-1 against `r4s`.
% local
xa_fs_build_obj(Isa, CodeBytes, Trelocs, R4s, OobOff, HasOob, TrapMode, TrapSym, Layout, SecName, LeafAlign) ->
    IsX64 = (Isa =:= "x86-64"),
    Gdefs = xa_fs_layout_to_gdefs(Layout, nil),
    ExM = xa_fs_layout_to_szmap(Layout, #{}),
    OobSz = case al_truthy(IsX64) of
        true -> 2;
        false -> 4
    end,
    Ldefs = case (OobOff =:= nil orelse OobOff =:= []) of
        true -> nil;
        false -> [xa_obj_mk_sym("rt_prim_oob", text, OobOff, OobSz, func)]
    end,
    ExM1 = case (OobOff =:= nil orelse OobOff =:= []) of
        true -> ExM;
        false -> al_put(ExM, "rt_prim_oob", OobSz)
    end,
    Exts = case (al_truthy(HasOob) andalso (not (TrapMode =:= inline))) of
        true -> [TrapSym];
        false -> nil
    end,
    Bundle = xa_append_fast(
        xa_obj_mk_bundle(
            Isa,
            "none",
            "elf64",
            nil,
            "",
            0,
            0,
            CodeBytes,
            "",
            0,
            Trelocs,
            nil,
            Ldefs,
            Gdefs,
            Exts
        ),
        [[SecName, LeafAlign, ExM1]]
    ),
    ObjBytes = xa_obj_elf_emit(Bundle),
    xa_fs_verify_emitted_obj_relas(ObjBytes, R4s, SecName, IsX64, TrapSym).

%% Convert freestanding layout list into `xa-obj-mk-sym` global definitions.
% local
xa_fs_layout_to_gdefs(Lay, Acc) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = al_car(Lay),
            xa_fs_layout_to_gdefs(
                al_cdr(Lay),
                al_cons(xa_obj_mk_sym(al_nth(2, E), text, al_nth(3, E), al_nth(4, E), func), Acc)
            )
    end.

%% Convert freestanding layout list into `emitted-sym -> exact-size` map.
% local
xa_fs_layout_to_szmap(Lay, M) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> M;
        false ->
            E = al_car(Lay),
            xa_fs_layout_to_szmap(al_cdr(Lay), al_put(M, al_nth(2, E), al_nth(4, E)))
    end.

%% Lookup `--entry` leaf's byte offset in `layout`, defaulting to the first leaf; fails closed if missing.
% local
xa_fs_find_entry_off(EntryOpt, Lay) ->
    case (EntryOpt =:= nil orelse EntryOpt =:= []) of
        true -> al_nth(3, al_car(Lay));
        false -> xa_fs_find_entry_loop(EntryOpt, Lay)
    end.

%% Linear search for leaf raw name `nm` in `layout`, returning its byte offset or raising an error.
% local
xa_fs_find_entry_loop(Nm, Lay) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> error(("freestanding: --entry leaf not found: " ++ Nm));
        false -> case (al_nth(0, al_car(Lay)) =:= Nm) of
            true -> al_nth(3, al_car(Lay));
            false -> xa_fs_find_entry_loop(Nm, al_cdr(Lay))
        end
    end.

%% Validate full mapped-span 48-bit canonical VA (`--base-addr`) and PA (`--phys-addr`) for `--out-elf`; returns `(base . phys)`.
% local
xa_fs_validate_elf_addrs(BaseOpt, PhysOpt, CodeLen, IsX64) ->
    case (CodeLen =< 0) of
        true -> error("freestanding: --out-elf requires non-empty code");
        false ->
            Base = case (BaseOpt =:= nil orelse BaseOpt =:= []) of
                true ->
                    case al_truthy(IsX64) of
                        true -> 33554432;
                        false -> 1107296256
                    end;
                false -> xa_fs_parse_u64(BaseOpt, "--base-addr")
            end,
            MapLen = (al_div((CodeLen + 4095), 4096) * 4096),
            U64Max = 18446744073709551615,
            LowMax = case al_truthy(IsX64) of
                true -> 140737488355327;
                false -> 281474976710655
            end,
            HiMin = case al_truthy(IsX64) of
                true -> 18446603336221196288;
                false -> 18446462598732840960
            end,
            _B0 = case ((Base >= 4096) andalso (al_mod(Base, 4096) == 0)) of
                true -> true;
                false -> error("freestanding: --base-addr must be >= 4096 and page-aligned (4096)")
            end,
            EndIncl = (Base + (MapLen - 1)),
            _Ov = case (EndIncl =< U64Max) of
                true -> true;
                false -> error("freestanding: --base-addr + mapped span overflows u64")
            end,
            InLow = ((Base >= 4096) andalso (EndIncl =< LowMax)),
            InHi = ((Base >= HiMin) andalso (EndIncl =< U64Max)),
            _Can = case (al_truthy(InLow) orelse al_truthy(InHi)) of
                true -> true;
                false -> error("freestanding: --base-addr mapped span crosses noncanonical 48-bit VA hole")
            end,
            _Preq = case (al_truthy(InHi) andalso (PhysOpt =:= nil orelse PhysOpt =:= [])) of
                true -> error("freestanding: --phys-addr is required when --base-addr is in the high VA half");
                false -> true
            end,
            Phys = case (PhysOpt =:= nil orelse PhysOpt =:= []) of
                true -> Base;
                false -> xa_fs_parse_u64(PhysOpt, "--phys-addr")
            end,
            Pend = (Phys + (MapLen - 1)),
            _Pok = case ((Phys >= 4096) andalso (al_mod(Phys, 4096) == 0) andalso (Pend =< LowMax)) of
                true -> true;
                false -> error("freestanding: --phys-addr must be page-aligned within low canonical physical range")
            end,
            al_cons(Base, Phys)
    end.

%% Build one 24-byte Elf64_Sym entry as a binary string.
% local
xa_fs_elf_sym24(NameOff, Info, Shndx, Val, Sz) ->
    bytes_concat(
        [
            bytes_u32(NameOff),
            bytes_byte(Info),
            bytes_byte(0),
            xa_fs_u16_le(Shndx),
            xa_fs_u64_le(Val),
            xa_fs_u64_le(Sz)
        ]
    ).

%% Build one 64-byte Elf64_Shdr entry as a binary string.
% local
xa_fs_elf_shdr64(ShName, ShType, ShFlags, ShAddr, ShOff, ShSz, ShLink, ShInfo, ShAlign, ShEntsz) ->
    bytes_concat(
        [
            bytes_u32(ShName),
            bytes_u32(ShType),
            xa_fs_u64_le(ShFlags),
            xa_fs_u64_le(ShAddr),
            xa_fs_u64_le(ShOff),
            xa_fs_u64_le(ShSz),
            bytes_u32(ShLink),
            bytes_u32(ShInfo),
            xa_fs_u64_le(ShAlign),
            xa_fs_u64_le(ShEntsz)
        ]
    ).

%% Append global leaf symbols into `sym-acc` and `str-acc` for `--out-elf`.
% local
xa_fs_elf_exec_globs(Lay, Base, StrOff, SymAcc, StrAcc) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> al_cons(bytes_concat(lists:reverse(SymAcc)), bytes_concat(lists:reverse(StrAcc)));
        false ->
            E = al_car(Lay),
            Nm = al_nth(2, E),
            Va = (Base + al_nth(3, E)),
            Sz = al_nth(4, E),
            xa_fs_elf_exec_globs(
                al_cdr(Lay),
                Base,
                al_wrap((StrOff + al_wrap((al_len(Nm) + 1)))),
                al_cons(xa_fs_elf_sym24(StrOff, 18, 1, Va, Sz), SymAcc),
                al_cons((Nm ++ bytes_byte(0)), StrAcc)
            )
    end.

%% Emit standalone zero-libc strict-W^X 5-section `ET_EXEC` callable leaf container (`--out-elf`).
% local
xa_fs_build_elf(IsX64, CodeBytes, Layout, OobOff, LeafAlign, Base, Phys, EntryOff) ->
    CodeLen = al_len(CodeBytes),
    EMachine = case al_truthy(IsX64) of
        true -> 62;
        false -> 183
    end,
    EntryVa = (Base + EntryOff),
    OobSz = case al_truthy(IsX64) of
        true -> 2;
        false -> 4
    end,
    S0 = [xa_fs_elf_sym24(0, 0, 0, 0, 0), xa_fs_elf_sym24(0, 3, 1, Base, 0)],
    HasLo = (not (OobOff =:= nil orelse OobOff =:= [])),
    FirstGlob = case al_truthy(HasLo) of
        true -> 3;
        false -> 2
    end,
    Str0 = case al_truthy(HasLo) of
        true -> [("rt_prim_oob" ++ bytes_byte(0)), bytes_byte(0)];
        false -> [bytes_byte(0)]
    end,
    S1 = case al_truthy(HasLo) of
        true -> al_cons(xa_fs_elf_sym24(1, 2, 1, (Base + OobOff), OobSz), lists:reverse(S0));
        false -> lists:reverse(S0)
    end,
    StrOff0 = case al_truthy(HasLo) of
        true -> 13;
        false -> 1
    end,
    Gs = xa_fs_elf_exec_globs(Layout, Base, StrOff0, S1, Str0),
    SymStr = al_car(Gs),
    StrStr = al_cdr(Gs),
    Shstr = bytes_concat(
        [
            bytes_byte(0),
            ".text",
            bytes_byte(0),
            ".symtab",
            bytes_byte(0),
            ".strtab",
            bytes_byte(0),
            ".shstrtab",
            bytes_byte(0)
        ]
    ),
    TextOff = 4096,
    SymOff = xa_obj_elf_align(al_wrap((TextOff + CodeLen)), 8),
    PadSym = al_wrap((SymOff - al_wrap((TextOff + CodeLen)))),
    StrOff = al_wrap((SymOff + al_len(SymStr))),
    ShstrOff = al_wrap((StrOff + al_len(StrStr))),
    ShdrOff = xa_obj_elf_align(al_wrap((ShstrOff + al_len(Shstr))), 8),
    PadShdr = al_wrap((ShdrOff - al_wrap((ShstrOff + al_len(Shstr))))),
    Ehdr = bytes_concat(
        [
            bytes_byte(127),
            "ELF",
            bytes_byte(2),
            bytes_byte(1),
            bytes_byte(1),
            bytes_byte(0),
            xa_fs_u64_le(0),
            xa_fs_u16_le(2),
            xa_fs_u16_le(EMachine),
            bytes_u32(1),
            xa_fs_u64_le(EntryVa),
            xa_fs_u64_le(64),
            xa_fs_u64_le(ShdrOff),
            bytes_u32(0),
            xa_fs_u16_le(64),
            xa_fs_u16_le(56),
            xa_fs_u16_le(1),
            xa_fs_u16_le(64),
            xa_fs_u16_le(5),
            xa_fs_u16_le(4)
        ]
    ),
    Phdr = bytes_concat(
        [
            bytes_u32(1),
            bytes_u32(5),
            xa_fs_u64_le(TextOff),
            xa_fs_u64_le(Base),
            xa_fs_u64_le(Phys),
            xa_fs_u64_le(CodeLen),
            xa_fs_u64_le(CodeLen),
            xa_fs_u64_le(4096)
        ]
    ),
    Shdrs = bytes_concat(
        [
            xa_fs_elf_shdr64(0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
            xa_fs_elf_shdr64(1, 1, 6, Base, TextOff, CodeLen, 0, 0, LeafAlign, 0),
            xa_fs_elf_shdr64(7, 2, 0, 0, SymOff, al_len(SymStr), 3, FirstGlob, 8, 24),
            xa_fs_elf_shdr64(15, 3, 0, 0, StrOff, al_len(StrStr), 0, 0, 1, 0),
            xa_fs_elf_shdr64(23, 3, 0, 0, ShstrOff, al_len(Shstr), 0, 0, 1, 0)
        ]
    ),
    bytes_concat(
        [
            Ehdr,
            Phdr,
            xa_fs_zeros(al_wrap((TextOff - 120))),
            CodeBytes,
            xa_fs_zeros(PadSym),
            SymStr,
            StrStr,
            Shstr,
            xa_fs_zeros(PadShdr),
            Shdrs
        ]
    ).

%% True when string `s` appears in string list `xs`.
% local
xa_fs_str_in_p(S, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (S =:= al_car(Xs)) of
            true -> true;
            false -> xa_fs_str_in_p(S, al_cdr(Xs))
        end
    end.

%% True when `s` is a C99 or C++20 reserved keyword.
% local
xa_fs_c_keyword_p(S) ->
    xa_fs_str_in_p(
        S,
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
            "float",
            "for",
            "friend",
            "goto",
            "if",
            "inline",
            "int",
            "long",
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
            "private",
            "protected",
            "public",
            "register",
            "reinterpret_cast",
            "requires",
            "restrict",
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
            "typeof",
            "typeof_unqual",
            "_Bool",
            "_Complex",
            "_Imaginary"
        ]
    ).

%% True when `s` collides with a standard `<stdint.h>` typedef or macro name.
% local
xa_fs_stdint_ident_p(S) ->
    xa_fs_str_in_p(
        S,
        [
            "int8_t",
            "int16_t",
            "int32_t",
            "int64_t",
            "uint8_t",
            "uint16_t",
            "uint32_t",
            "uint64_t",
            "intptr_t",
            "uintptr_t",
            "intmax_t",
            "uintmax_t",
            "int_least8_t",
            "int_least16_t",
            "int_least32_t",
            "int_least64_t",
            "uint_least8_t",
            "uint_least16_t",
            "uint_least32_t",
            "uint_least64_t",
            "int_fast8_t",
            "int_fast16_t",
            "int_fast32_t",
            "int_fast64_t",
            "uint_fast8_t",
            "uint_fast16_t",
            "uint_fast32_t",
            "uint_fast64_t",
            "INT8_MIN",
            "INT16_MIN",
            "INT32_MIN",
            "INT64_MIN",
            "INT8_MAX",
            "INT16_MAX",
            "INT32_MAX",
            "INT64_MAX",
            "UINT8_MAX",
            "UINT16_MAX",
            "UINT32_MAX",
            "UINT64_MAX",
            "INT_LEAST8_MIN",
            "INT_LEAST16_MIN",
            "INT_LEAST32_MIN",
            "INT_LEAST64_MIN",
            "INT_LEAST8_MAX",
            "INT_LEAST16_MAX",
            "INT_LEAST32_MAX",
            "INT_LEAST64_MAX",
            "UINT_LEAST8_MAX",
            "UINT_LEAST16_MAX",
            "UINT_LEAST32_MAX",
            "UINT_LEAST64_MAX",
            "INT_FAST8_MIN",
            "INT_FAST16_MIN",
            "INT_FAST32_MIN",
            "INT_FAST64_MIN",
            "INT_FAST8_MAX",
            "INT_FAST16_MAX",
            "INT_FAST32_MAX",
            "INT_FAST64_MAX",
            "UINT_FAST8_MAX",
            "UINT_FAST16_MAX",
            "UINT_FAST32_MAX",
            "UINT_FAST64_MAX",
            "INTPTR_MIN",
            "INTPTR_MAX",
            "UINTPTR_MAX",
            "INTMAX_MIN",
            "INTMAX_MAX",
            "UINTMAX_MAX",
            "PTRDIFF_MIN",
            "PTRDIFF_MAX",
            "SIZE_MAX",
            "WCHAR_MIN",
            "WCHAR_MAX",
            "WINT_MIN",
            "WINT_MAX",
            "SIG_ATOMIC_MIN",
            "SIG_ATOMIC_MAX",
            "INT8_C",
            "INT16_C",
            "INT32_C",
            "INT64_C",
            "UINT8_C",
            "UINT16_C",
            "UINT32_C",
            "UINT64_C",
            "INTMAX_C",
            "UINTMAX_C"
        ]
    ).

%% Convert ASCII lowercase letters in `s` to uppercase for case-insensitive macro/header collision checks.
% local
xa_fs_upcase_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            xa_fs_upcase_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_cons(bytes_byte(
                    case ((C >= 97) andalso (C =< 122)) of
                        true -> al_wrap((C - 32));
                        false -> C
                    end
                ), Acc)
            )
    end.

%% Return ASCII-uppercased copy of string `s`.
% local
xa_fs_upcase(S) ->
    xa_fs_upcase_loop(S, 0, al_len(S), nil).

%% Validate a C99+C++20 freestanding header identifier: `[A-Za-z][A-Za-z0-9_]*`, no leading `_`, no `__`, no keyword/`stdint.h`.
% local
xa_fs_check_c_ident(S, Ctx) ->
    case ((not is_list(S)) orelse
        (al_len(S) =:= 0) orelse
        (not al_truthy(xa_fs_alpha_p(al_at(S, 0)))) orelse
        (not al_truthy(xa_fs_chars_ok_loop(S, 0, al_len(S), cident)))) of
        true -> error(("freestanding --emit-header: invalid C/C++ identifier for " ++ (Ctx ++ (": " ++ al_str(S)))));
        false -> case (string_find(S, "__", 0) >= 0) of
            true -> error(("freestanding --emit-header: reserved '__' identifier forbidden for " ++ (Ctx ++ (": " ++ S))));
            false -> case al_truthy(xa_fs_c_keyword_p(S)) of
                true -> error(("freestanding --emit-header: C99/C++20 keyword forbidden for " ++ (Ctx ++ (": " ++ S))));
                false -> case (al_truthy(xa_fs_stdint_ident_p(S)) orelse al_truthy(xa_fs_stdint_ident_p(xa_fs_upcase(S)))) of
                    true -> error(("freestanding --emit-header: <stdint.h> identifier collision for " ++ (Ctx ++ (": " ++ S))));
                    false -> S
                end
            end
        end
    end.

%% Sanitize header basename into an uppercase single-underscore guard token (never containing `__`).
% local
xa_fs_guard_tok_loop(S, I, N, PrevUs, Acc) ->
    case (I >= N) of
        true ->
            R = bytes_concat(lists:reverse(Acc)),
            case (al_len(R) =:= 0) of
                true -> "HEADER";
                false -> R
            end;
        false ->
            C = al_at(S, I),
            U = case ((C >= 97) andalso (C =< 122)) of
                true -> al_wrap((C - 32));
                false -> case (((C >= 65) andalso (C =< 90)) orelse ((C >= 48) andalso (C =< 57))) of
                    true -> C;
                    false -> 95
                end
            end,
            case (U =:= 95) of
                true ->
                    case (al_truthy(PrevUs) orelse (Acc =:= nil orelse Acc =:= [])) of
                        true -> xa_fs_guard_tok_loop(S, al_wrap((I + 1)), N, true, Acc);
                        false -> xa_fs_guard_tok_loop(S, al_wrap((I + 1)), N, true, al_cons("_", Acc))
                    end;
                false -> xa_fs_guard_tok_loop(S, al_wrap((I + 1)), N, nil, al_cons(bytes_byte(U), Acc))
            end
    end.

%% Derive header include guard `ALIEN_S_<GUARD>_H` from header output path `hdr-path`.
% local
xa_fs_header_guard(HdrPath) ->
    Sl = xa_fs_last_slash(HdrPath, 0, -1),
    Base = case (Sl < 0) of
        true -> HdrPath;
        false -> al_sub(HdrPath, al_wrap((Sl + 1)), al_len(HdrPath))
    end,
    Raw = xa_fs_guard_tok_loop(Base, 0, al_len(Base), nil, nil),
    Trim = case ((al_len(Raw) > 0) andalso (al_at(Raw, al_wrap((al_len(Raw) - 1))) =:= 95)) of
        true -> al_sub(Raw, 0, al_wrap((al_len(Raw) - 1)));
        false -> Raw
    end,
    ("ALIEN_S_" ++ (case (al_len(Trim) =:= 0) of
    true -> "MOD";
    false -> Trim
end ++ "_H")).

%% Emit `#define <STRUCT>_OFF_<FIELD> <O>` lines for one struct's fields, registering every macro in `macro-m`.
% local
xa_fs_hdr_fields(Snm, Fields, MacroM, LinesAcc) ->
    case (Fields =:= nil orelse Fields =:= []) of
        true -> al_cons(MacroM, LinesAcc);
        false ->
            Fd = al_car(Fields),
            Fnm = al_nth(0, Fd),
            Off = al_nth(1, Fd),
            Mnm = (Snm ++ ("_OFF_" ++ Fnm)),
            Uk = xa_fs_upcase(Mnm),
            _Ok = xa_fs_check_c_ident(Mnm, "struct field macro"),
            _Dup = case maps:is_key(Uk, MacroM) of
                true -> error(("freestanding --emit-header: duplicate macro identifier " ++ Mnm));
                false -> true
            end,
            xa_fs_hdr_fields(
                Snm,
                al_cdr(Fields),
                al_put(MacroM, Uk, true),
                al_cons(bytes_concat(["#define ", Mnm, " ", al_str(Off), "\n"]), LinesAcc)
            )
    end.

%% Emit all struct `#define` blocks, returning `(cons macro-m lines-rev)`.
% local
xa_fs_hdr_structs(Structs, MacroM, LinesAcc) ->
    case (Structs =:= nil orelse Structs =:= []) of
        true -> al_cons(MacroM, LinesAcc);
        false ->
            St = al_car(Structs),
            Snm = al_nth(0, St),
            Sz = al_nth(1, St),
            Fields = al_nth(2, St),
            Szm = (Snm ++ "_SIZEOF"),
            Uk = xa_fs_upcase(Szm),
            _Ok = xa_fs_check_c_ident(Szm, "struct sizeof macro"),
            _Dup = case maps:is_key(Uk, MacroM) of
                true -> error(("freestanding --emit-header: duplicate macro identifier " ++ Szm));
                false -> true
            end,
            Fr = xa_fs_hdr_fields(
                Snm,
                Fields,
                al_put(MacroM, Uk, true),
                al_cons(bytes_concat(["#define ", Szm, " ", al_str(Sz), "\n"]), LinesAcc)
            ),
            xa_fs_hdr_structs(al_cdr(Structs), al_car(Fr), al_cons("\n", al_cdr(Fr)))
    end.

%% Build flattened C parameter list for one leaf, rejecting invalid/reserved/duplicate/macro-colliding parameter names.
% local
xa_fs_hdr_params(Ps, FnNm, MacroM, SeenP, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "void";
                false -> xa_fs_join(lists:reverse(Acc), ", ", nil)
            end;
        false ->
            P = al_car(Ps),
            Pnm = al_nth(0, P),
            Pk = al_nth(1, P),
            case (Pk =:= i64) of
                true ->
                    _Ok = xa_fs_check_c_ident(Pnm, ("parameter of " ++ FnNm)),
                    Uk = xa_fs_upcase(Pnm),
                    _Dup = case (maps:is_key(Uk, SeenP) orelse maps:is_key(Uk, MacroM)) of
                        true -> error(("freestanding --emit-header: parameter name collision: " ++ Pnm));
                        false -> true
                    end,
                    xa_fs_hdr_params(
                        al_cdr(Ps),
                        FnNm,
                        MacroM,
                        al_put(SeenP, Uk, true),
                        al_cons(("int64_t " ++ Pnm), Acc)
                    );
                false ->
                    Bnm = (Pnm ++ "_base"),
                    Lnm = (Pnm ++ "_len"),
                    Ub = xa_fs_upcase(Bnm),
                    Ul = xa_fs_upcase(Lnm),
                    _Ok1 = xa_fs_check_c_ident(Bnm, ("slice base param of " ++ FnNm)),
                    _Ok2 = xa_fs_check_c_ident(Lnm, ("slice len param of " ++ FnNm)),
                    _D1 = case (maps:is_key(Ub, SeenP) orelse
                        maps:is_key(Ub, MacroM) orelse
                        maps:is_key(Ul, SeenP) orelse
                        maps:is_key(Ul, MacroM) orelse
                        (Ub =:= Ul)) of
                        true -> error(("freestanding --emit-header: slice parameter collision for " ++ Pnm));
                        false -> true
                    end,
                    Ptyp = case (Pk =:= 'slice-mut') of
                        true -> "uint8_t *";
                        false -> "const uint8_t *"
                    end,
                    xa_fs_hdr_params(
                        al_cdr(Ps),
                        FnNm,
                        MacroM,
                        al_put(al_put(SeenP, Ub, true), Ul, true),
                        [("int64_t " ++ Lnm) | al_cons((Ptyp ++ Bnm), Acc)]
                    )
            end
    end.

%% Collect uppercased exported leaf function names into `m` for pairwise parameter-vs-function header collision checks.
% local
xa_fs_hdr_fn_set(Leaves, M) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> M;
        false -> xa_fs_hdr_fn_set(al_cdr(Leaves), al_put(M, xa_fs_upcase(al_nth(1, al_car(Leaves))), true))
    end.

%% Emit C prototypes for all exported leaves, enforcing pairwise collision rejection across macros, functions, and params.
% local
xa_fs_hdr_protos(Leaves, MacroM, AllFnM, GlobM, LinesAcc) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> lists:reverse(LinesAcc);
        false ->
            Lf = al_car(Leaves),
            Emit = al_nth(1, Lf),
            Ps = al_nth(2, Lf),
            _Ok = xa_fs_check_c_ident(Emit, "exported leaf function"),
            Uk = xa_fs_upcase(Emit),
            _Dup = case (maps:is_key(Uk, MacroM) orelse maps:is_key(Uk, GlobM)) of
                true -> error(("freestanding --emit-header: identifier collision with " ++ Emit));
                false -> true
            end,
            Pstr = xa_fs_hdr_params(Ps, Emit, AllFnM, #{}, nil),
            xa_fs_hdr_protos(
                al_cdr(Leaves),
                MacroM,
                AllFnM,
                al_put(GlobM, Uk, true),
                al_cons(bytes_concat(["int64_t ", Emit, "(", Pstr, ");\n"]), LinesAcc)
            )
    end.

%% Build complete freestanding C99+C++20 `extern "C"` header text (`#include <stdint.h>` only).
% local
xa_fs_build_header(HdrPath, Structs, Leaves) ->
    Guard = xa_fs_check_c_ident(xa_fs_header_guard(HdrPath), "header guard"),
    Sr = xa_fs_hdr_structs(Structs, al_put(#{}, xa_fs_upcase(Guard), true), nil),
    MacroM = al_car(Sr),
    StructLines = lists:reverse(al_cdr(Sr)),
    AllFnM = xa_fs_hdr_fn_set(Leaves, MacroM),
    ProtoLines = xa_fs_hdr_protos(Leaves, MacroM, AllFnM, MacroM, nil),
    bytes_concat(
        xa_append_fast(
            [
                "#ifndef ",
                Guard,
                "\n#define ",
                Guard,
                "\n\n#include <stdint.h>\n\n",
                "#ifdef __cplusplus\nextern \"C\" {\n#endif\n\n"
            ],
            xa_append_fast(
                StructLines,
                xa_append_fast(ProtoLines, ["\n#ifdef __cplusplus\n}\n#endif\n\n#endif /* ", Guard, " */\n"])
            )
        )
    ).

%% Format leaf entries for S-expression `--emit-symmap`.
% local
xa_fs_symmap_leaves_sexp(Lay, CodeBytes, Acc) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            E = al_car(Lay),
            Raw = al_nth(0, E),
            Mir = al_nth(1, E),
            Emit = al_nth(2, E),
            Off = al_nth(3, E),
            Sz = al_nth(4, E),
            Aw = al_nth(5, E),
            Isr = al_nth(6, E),
            Priv = al_nth(7, E),
            H = xa_xif_sha256_hex(al_sub(CodeBytes, Off, al_wrap((Off + Sz)))),
            Line = ("    (leaf (name " ++ (xa_ir_sexp_esc(Raw) ++ (") (mir " ++ (xa_ir_sexp_esc(Mir) ++ (") (symbol " ++ (xa_ir_sexp_esc(Emit) ++ (") (offset " ++ (al_str(Off) ++ (") (size " ++ (al_str(Sz) ++ (") (abi-words " ++ (al_str(Aw) ++ (") (isr " ++ (case al_truthy(Isr) of
    true -> "t";
    false -> "nil"
end ++ (") (priv " ++ (case al_truthy(Priv) of
    true -> "t";
    false -> "nil"
end ++ (") (sha256 " ++ (xa_ir_sexp_esc(H) ++ "))\n")))))))))))))))))),
            xa_fs_symmap_leaves_sexp(al_cdr(Lay), CodeBytes, al_cons(Line, Acc))
    end.

%% Format 4-tuple relocation entries for S-expression `--emit-symmap`.
% local
xa_fs_symmap_relocs_sexp(R4s, Acc) ->
    case (R4s =:= nil orelse R4s =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            R = al_car(R4s),
            xa_fs_symmap_relocs_sexp(
                al_cdr(R4s),
                al_cons(("    (" ++ (al_str(al_nth(0, R)) ++ (" " ++ (al_str(al_nth(1, R)) ++ (" " ++ (xa_ir_sexp_esc(al_nth(2, R)) ++ (" " ++ (al_str(al_nth(3, R)) ++ ")\n")))))))), Acc)
            )
    end.

%% Format leaf entries for JSON `--emit-symmap`.
% local
xa_fs_symmap_leaves_json(Lay, CodeBytes, Acc) ->
    case (Lay =:= nil orelse Lay =:= []) of
        true -> xa_fs_join(lists:reverse(Acc), ",\n", nil);
        false ->
            E = al_car(Lay),
            Raw = al_nth(0, E),
            Mir = al_nth(1, E),
            Emit = al_nth(2, E),
            Off = al_nth(3, E),
            Sz = al_nth(4, E),
            Aw = al_nth(5, E),
            Isr = al_nth(6, E),
            Priv = al_nth(7, E),
            H = xa_xif_sha256_hex(al_sub(CodeBytes, Off, al_wrap((Off + Sz)))),
            Obj = bytes_concat(
                [
                    "    {\"name\": ",
                    xa_ir_sexp_esc(Raw),
                    ", \"mir\": ",
                    xa_ir_sexp_esc(Mir),
                    ", \"symbol\": ",
                    xa_ir_sexp_esc(Emit),
                    ", \"offset\": ",
                    al_str(Off),
                    ", \"size\": ",
                    al_str(Sz),
                    ", \"abi_words\": ",
                    al_str(Aw),
                    ", \"isr\": ",
                    case al_truthy(Isr) of
                        true -> "true";
                        false -> "false"
                    end,
                    ", \"priv\": ",
                    case al_truthy(Priv) of
                        true -> "true";
                        false -> "false"
                    end,
                    ", \"sha256\": ",
                    xa_ir_sexp_esc(H),
                    "}"
                ]
            ),
            xa_fs_symmap_leaves_json(al_cdr(Lay), CodeBytes, al_cons(Obj, Acc))
    end.

%% Format 4-tuple relocation entries for JSON `--emit-symmap`.
% local
xa_fs_symmap_relocs_json(R4s, Acc) ->
    case (R4s =:= nil orelse R4s =:= []) of
        true -> xa_fs_join(lists:reverse(Acc), ",\n", nil);
        false ->
            R = al_car(R4s),
            xa_fs_symmap_relocs_json(
                al_cdr(R4s),
                al_cons(("    {\"r_offset\": " ++ (al_str(al_nth(0, R)) ++ (", \"r_type\": " ++ (al_str(al_nth(1, R)) ++ (", \"target_sym\": " ++ (xa_ir_sexp_esc(al_nth(2, R)) ++ (", \"r_addend\": " ++ (al_str(al_nth(3, R)) ++ "}")))))))), Acc)
            )
    end.

%% Emit deterministic symbol/layout/relocation/SHA-256 manifest in S-expression or JSON (`.json`).
% local
xa_fs_build_symmap(Path, TgtName, Isa, SecName, LeafAlign, CodeBytes, HasOob, TrapMode, TrapSym, OobOff, Lay, R4s) ->
    CodeSha = xa_xif_sha256_hex(CodeBytes),
    TmStr = case (TrapMode =:= inline) of
        true -> "inline";
        false -> case (TrapMode =:= extern) of
            true -> "extern";
            false -> "sym"
        end
    end,
    Tsym = case al_truthy(HasOob) of
        true -> TrapSym;
        false -> nil
    end,
    case al_truthy(xa_fs_sfx_p(Path, ".json")) of
        true ->
            bytes_concat(
                [
                    "{\n  \"target\": ",
                    xa_ir_sexp_esc(TgtName),
                    ",\n",
                    "  \"isa\": ",
                    xa_ir_sexp_esc(Isa),
                    ",\n",
                    "  \"section\": ",
                    xa_ir_sexp_esc(SecName),
                    ",\n",
                    "  \"leaf_align\": ",
                    al_str(LeafAlign),
                    ",\n",
                    "  \"code_size\": ",
                    al_str(al_len(CodeBytes)),
                    ",\n",
                    "  \"code_sha256\": ",
                    xa_ir_sexp_esc(CodeSha),
                    ",\n",
                    "  \"trap_mode\": ",
                    xa_ir_sexp_esc(TmStr),
                    ",\n",
                    "  \"trap_symbol\": ",
                    case (Tsym =:= nil orelse Tsym =:= []) of
                        true -> "null";
                        false -> xa_ir_sexp_esc(Tsym)
                    end,
                    ",\n",
                    "  \"trap_offset\": ",
                    case (OobOff =:= nil orelse OobOff =:= []) of
                        true -> "null";
                        false -> al_str(OobOff)
                    end,
                    ",\n",
                    "  \"leaves\": [\n",
                    xa_fs_symmap_leaves_json(Lay, CodeBytes, nil),
                    "\n  ],\n",
                    "  \"relocations\": [\n",
                    xa_fs_symmap_relocs_json(R4s, nil),
                    "\n  ]\n}\n"
                ]
            );
        false ->
            bytes_concat(
                [
                    "(alien-s-symmap\n",
                    "  (target ",
                    xa_ir_sexp_esc(TgtName),
                    ")\n",
                    "  (isa ",
                    xa_ir_sexp_esc(Isa),
                    ")\n",
                    "  (section ",
                    xa_ir_sexp_esc(SecName),
                    ")\n",
                    "  (leaf-align ",
                    al_str(LeafAlign),
                    ")\n",
                    "  (code-size ",
                    al_str(al_len(CodeBytes)),
                    ")\n",
                    "  (code-sha256 ",
                    xa_ir_sexp_esc(CodeSha),
                    ")\n",
                    "  (trap-mode ",
                    xa_ir_sexp_esc(TmStr),
                    ")\n",
                    "  (trap-symbol ",
                    case (Tsym =:= nil orelse Tsym =:= []) of
                        true -> "nil";
                        false -> xa_ir_sexp_esc(Tsym)
                    end,
                    ")\n",
                    "  (trap-offset ",
                    case (OobOff =:= nil orelse OobOff =:= []) of
                        true -> "nil";
                        false -> al_str(OobOff)
                    end,
                    ")\n",
                    "  (leaves\n",
                    xa_fs_symmap_leaves_sexp(Lay, CodeBytes, nil),
                    "  )\n",
                    "  (relocations\n",
                    xa_fs_symmap_relocs_sexp(R4s, nil),
                    "  ))\n"
                ]
            )
    end.

%% Relabel x86-64 leaf entry `(0 nm)`, tail-call `(7 nm)`, and intra-module call `(9 nm)` to `xfn:<nm>` for canonical `--emit-mir`.
% local
xa_fs_mir_x64_relabel(Ir, LeafSet, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            Ins1 = case (((Op =:= 0) orelse (Op =:= 7) orelse (Op =:= 9)) andalso
                is_list(al_nth(1, Ins)) andalso
                maps:is_key(al_nth(1, Ins), LeafSet)) of
                true -> [Op | al_cons(("xfn:" ++ al_nth(1, Ins)), al_cdr(al_cdr(Ins)))];
                false -> Ins
            end,
            xa_fs_mir_x64_relabel(al_cdr(Ir), LeafSet, al_cons(Ins1, Acc))
    end.

%% Compute AArch64 stack frame size in bytes from prologue `stp-pre` and `sub-i sp, sp, imm`.
% local
xa_fs_a64_frame_bytes(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            case ((Op =:= lbl) orelse (Op =:= 'mov-rr')) of
                true -> xa_fs_a64_frame_bytes(al_cdr(Ir), Acc);
                false -> case ((Op =:= 'stp-pre') andalso (al_nth(3, Ins) =:= 31) andalso (al_nth(4, Ins) < 0)) of
                    true -> xa_fs_a64_frame_bytes(al_cdr(Ir), al_wrap((Acc + al_wrap((al_wrap((0 - al_nth(4, Ins))) * 8)))));
                    false -> case ((Op =:= 'sub-i') andalso (al_nth(1, Ins) =:= 31) andalso (al_nth(2, Ins) =:= 31)) of
                        true -> xa_fs_a64_frame_bytes(al_cdr(Ir), al_wrap((Acc + al_nth(3, Ins))));
                        false -> Acc
                    end
                end
            end
    end.

%% Serialize x86-64 per-leaf canonical MIR entries for `(xa-air-mir-dump "x64-alien-s" nil nil (...))`.
% local
xa_fs_mir_x64_entries(Prepped, Leaves, LeafSet, Acc) ->
    case (Prepped =:= nil orelse Prepped =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Ir = xa_fs_mir_x64_relabel(al_cdr(al_car(Prepped)), LeafSet, nil),
            MirNm = ("xfn:" ++ al_nth(0, al_car(Leaves))),
            Ent = bytes_concat(["(", xa_ir_sexp_esc(MirNm), " 0 0 t\n", xa_ir_sexp_list(Ir), " nil)\n"]),
            xa_fs_mir_x64_entries(al_cdr(Prepped), al_cdr(Leaves), LeafSet, al_cons(Ent, Acc))
    end.

%% Serialize AArch64 per-leaf canonical MIR entries for `(xa-air-a64-mir-dump-v2 "a64-alien-s" nil nil (...))`.
% local
xa_fs_mir_a64_entries(Prepped, Lfuncs, Acc) ->
    case (Prepped =:= nil orelse Prepped =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Ir = al_cdr(al_car(Prepped)),
            Afn = al_car(Lfuncs),
            Nm = xa_air_fn_name(Afn),
            Fb = xa_fs_a64_frame_bytes(Ir, 0),
            Ent = bytes_concat(
                [
                    "(",
                    xa_ir_sexp_esc(Nm),
                    " 0 ",
                    al_str(Fb),
                    " t\n",
                    xa_dump_air_a64_insts(Ir),
                    " nil",
                    xa_be_a64_mir_dump_ev_data(Afn, Ir, nil),
                    ")\n"
                ]
            ),
            xa_fs_mir_a64_entries(al_cdr(Prepped), al_cdr(Lfuncs), al_cons(Ent, Acc))
    end.

%% Emit canonical post-relaxation MIR dump keeping `"rt_prim_oob"` and unprefixed canonical labels.
% local
xa_fs_build_mir(Isa, Prepped, Leaves, Lfuncs) ->
    case (Isa =:= "x86-64") of
        true ->
            bytes_concat(
                [
                    "(xa-air-mir-dump \"x64-alien-s\" nil nil\n(\n",
                    xa_fs_mir_x64_entries(Prepped, Leaves, xa_fs_build_leaf_set(Leaves, #{}), nil),
                    "))\n"
                ]
            );
        false ->
            bytes_concat(
                [
                    xa_be_a64_mir_dump_head("a64-alien-s", nil, nil),
                    "(\n",
                    xa_fs_mir_a64_entries(Prepped, Lfuncs, nil),
                    "))\n"
                ]
            )
    end.

%% Best-effort unlink of all staged temp file paths in `tmps`.
% local
% !caps: (!fs-rw !try)
xa_fs_cleanup_tmps(Tmps) ->
    case (Tmps =:= nil orelse Tmps =:= []) of
        true -> nil;
        false ->
            _U = al_try(fun() -> sys_unlink(al_car(Tmps)) end),
            xa_fs_cleanup_tmps(al_cdr(Tmps))
    end.

%% Write each `(dst . content)` into a private sibling temp file, returning `((tmp . dst) ...)` in order.
% local
% !caps: (!fs-rw !try)
xa_fs_stage_files(Outputs, Ts, Idx, Staged) ->
    case (Outputs =:= nil orelse Outputs =:= []) of
        true -> lists:reverse(Staged);
        false ->
            It = al_car(Outputs),
            Dst = al_car(It),
            Content = al_cdr(It),
            Tmp = (Dst ++ (".xa-fs-tmp." ++ (Ts ++ ("." ++ al_str(Idx))))),
            R = al_try(fun() -> write_file(Tmp, Content) end),
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
                true -> xa_fs_stage_files(al_cdr(Outputs), Ts, al_wrap((Idx + 1)), al_cons(al_cons(Tmp, Dst), Staged));
                false ->
                    xa_fs_cleanup_tmps(al_cons(Tmp, xa_fs_fst_list(Staged, nil))),
                    error(("freestanding: failed staging output " ++ (Dst ++ (": " ++ al_str(case (is_tuple(R) andalso element(1, R) =:= al_vec) of
    true -> al_at(R, 1);
    false -> R
end)))))
            end
    end.

%% Extract list of `car`s from a list of pairs.
% local
xa_fs_fst_list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> xa_fs_fst_list(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc))
    end.

%% Atomically publish all staged `(tmp . dst)` files via `sys-rename`, cleaning up remaining temps on error.
% local
% !caps: (!fs-rw !try)
xa_fs_publish_staged(Staged) ->
    case (Staged =:= nil orelse Staged =:= []) of
        true -> true;
        false ->
            It = al_car(Staged),
            Tmp = al_car(It),
            Dst = al_cdr(It),
            R = al_try(fun() -> sys_rename(Tmp, Dst) end),
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
                true -> xa_fs_publish_staged(al_cdr(Staged));
                false ->
                    xa_fs_cleanup_tmps(xa_fs_fst_list(Staged, nil)),
                    error(("freestanding: failed publishing output " ++ (Dst ++ (": " ++ al_str(case (is_tuple(R) andalso element(1, R) =:= al_vec) of
    true -> al_at(R, 1);
    false -> R
end)))))
            end
    end.

%% Build direct `fn-lbl-map` mapping each leaf raw name to `(list raw nil abi-words)` for both x86-64 and AArch64.
% local
xa_fs_build_lmap(Leaves, IsX64, M) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> M;
        false ->
            Lf = al_car(Leaves),
            Raw = al_nth(0, Lf),
            Aw = al_nth(3, Lf),
            xa_fs_build_lmap(al_cdr(Leaves), IsX64, al_put(M, Raw, [Raw, nil, Aw]))
    end.

%% Build allowed direct-call target set `{raw-leaf-names...} U {"rt_prim_oob"}`.
% local
xa_fs_build_call_set(Leaves, IsX64, M) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> al_put(M, "rt_prim_oob", true);
        false -> xa_fs_build_call_set(al_cdr(Leaves), IsX64, al_put(M, al_nth(0, al_car(Leaves)), true))
    end.

%% Build set of raw leaf names in the module.
% local
xa_fs_build_leaf_set(Leaves, M) ->
    case (Leaves =:= nil orelse Leaves =:= []) of
        true -> M;
        false -> xa_fs_build_leaf_set(al_cdr(Leaves), al_put(M, al_nth(0, al_car(Leaves)), true))
    end.

%% Validate all parsed freestanding options and return normalized configuration vector.
% local
% !caps: (!fs-ro !try)
xa_fs_validate_opts(Opts) ->
    Td = xa_tgt_lookup(maps:get("target", Opts, nil)),
    _Tchk = case ((is_list(Td) andalso Td =/= []) andalso al_truthy(xa_tgt_freestanding_p(Td))) of
        true -> true;
        false -> error(("freestanding: expected freestanding target, got: " ++ al_str(maps:get("target", Opts, nil))))
    end,
    Isa = xa_tgt_isa(Td),
    IsX64 = (Isa =:= "x86-64"),
    Fpath = maps:get("file", Opts, nil),
    _Fchk = case (is_list(Fpath) andalso (al_len(Fpath) > 0)) of
        true -> true;
        false -> error("freestanding: missing required --file <path.aln>")
    end,
    OutObj = maps:get("out-obj", Opts, nil),
    OutElf = maps:get("out-elf", Opts, nil),
    OutBin = maps:get("out-bin", Opts, nil),
    HasObj = (is_list(OutObj) andalso (al_len(OutObj) > 0)),
    HasElf = (is_list(OutElf) andalso (al_len(OutElf) > 0)),
    HasBin = (is_list(OutBin) andalso (al_len(OutBin) > 0)),
    _Pchk = case (al_truthy(HasObj) orelse al_truthy(HasElf) orelse al_truthy(HasBin)) of
        true -> true;
        false -> error("freestanding: at least one primary output (--out-obj, --out-elf, or --out-bin) is required")
    end,
    _Echk = case ((not al_truthy(HasElf)) andalso
        (maps:is_key("base-addr", Opts) orelse
            maps:is_key("phys-addr", Opts) orelse
            maps:is_key("entry", Opts))) of
        true -> error("freestanding: --base-addr, --phys-addr, and --entry require --out-elf");
        false -> true
    end,
    _Schk = case ((not al_truthy(HasObj)) andalso maps:is_key("section", Opts)) of
        true -> error("freestanding: --section requires --out-obj");
        false -> true
    end,
    SecName = case maps:is_key("section", Opts) of
        true -> xa_fs_validate_section(maps:get("section", Opts, nil));
        false -> ".text"
    end,
    SymPfx = xa_fs_validate_sym_pfx(maps:get("sym-prefix", Opts, nil)),
    LeafAlign = xa_fs_validate_leaf_align(maps:get("leaf-align", Opts, nil), (not al_truthy(IsX64))),
    Tm = xa_fs_validate_trap_mode(maps:get("trap-mode", Opts, nil), HasObj, HasElf, HasBin),
    Cwd = sys_getcwd(),
    _Alias = xa_fs_check_path_aliases(
        [
            al_cons("--file", Fpath),
            al_cons("--out-obj", OutObj),
            al_cons("--out-elf", OutElf),
            al_cons("--out-bin", OutBin),
            al_cons("--emit-header", maps:get("emit-header", Opts, nil)),
            al_cons("--emit-symmap", maps:get("emit-symmap", Opts, nil)),
            al_cons("--emit-mir", maps:get("emit-mir", Opts, nil))
        ],
        #{},
        #{},
        Cwd
    ),
    al_vec([
        Td,
        Isa,
        IsX64,
        Fpath,
        OutObj,
        OutElf,
        OutBin,
        maps:get("emit-header", Opts, nil),
        maps:get("emit-symmap", Opts, nil),
        maps:get("emit-mir", Opts, nil),
        SecName,
        SymPfx,
        LeafAlign,
        al_car(Tm),
        al_cdr(Tm),
        (not al_null(maps:get("o2", Opts, nil))),
        (not al_null(maps:get("allow-priv-isa", Opts, nil))),
        (not al_null(maps:get("allow-fp-simd", Opts, nil))),
        maps:get("quoted-defs", Opts, nil),
        maps:get("base-addr", Opts, nil),
        maps:get("phys-addr", Opts, nil),
        maps:get("entry", Opts, nil)
    ]).

%% Compile AArch64 AIR-L functions sequentially without IPRA so every `call-leaf` preserves strict AAPCS64 call-clobbers.
% local
xa_fs_a64_compile_fns(Funcs, Lmap, Cmod, Target, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> xa_air_ok([lists:reverse(Acc), Cmod]);
        false ->
            R = xa_be_a64_compile_fn_with_tgt(al_car(Funcs), Lmap, #{}, Cmod, nil, true, Target),
            case al_truthy(xa_air_err_p(R)) of
                true -> R;
                false ->
                    Pl = al_cdr(R),
                    xa_fs_a64_compile_fns(al_cdr(Funcs), Lmap, al_nth(1, Pl), Target, al_cons(al_nth(0, Pl), Acc))
            end
    end.

%% Compile AIR-L module `lmod` through the x86-64 or AArch64 backend, audit final MIR, layout, and encode.
% local
xa_fs_compile_backend(Lmod, Leaves, PrivM, Cfg) ->
    Isa = al_at(Cfg, 1),
    IsX64 = al_at(Cfg, 2),
    LeafAlign = al_at(Cfg, 12),
    TrapMode = al_at(Cfg, 13),
    TrapSym = al_at(Cfg, 14),
    O2P = al_at(Cfg, 15),
    AllowPriv = al_at(Cfg, 16),
    AllowFp = al_at(Cfg, 17),
    ExtTrapP = (not (TrapMode =:= inline)),
    Lmap = xa_fs_build_lmap(Leaves, IsX64, #{}),
    CallM = xa_fs_build_call_set(Leaves, IsX64, #{}),
    Cmod0 = case (al_truthy(IsX64) andalso al_truthy(O2P)) of
        true -> xa_cmod_set_o2(xa_cmod_new(), true);
        false -> xa_cmod_new()
    end,
    Cres = case al_truthy(IsX64) of
        true -> xa_be_x64_compile_mod_full_opts_ex(Lmod, Lmap, Cmod0, nil, true, nil, true, ExtTrapP);
        false -> xa_fs_a64_compile_fns(xa_air_mod_funcs(Lmod), Lmap, Cmod0, xa_air_ra_target_a64(), nil)
    end,
    _Cerr = case al_truthy(xa_air_err_p(Cres)) of
        true -> error(("freestanding backend failed: " ++ al_str(al_cdr(Cres))));
        false -> true
    end,
    RawIrs = al_nth(0, al_cdr(Cres)),
    Cmod1 = al_nth(1, al_cdr(Cres)),
    _Nd = case al_null(xa_cmod_xcmdata(Cmod1)) of
        true -> true;
        false -> error("freestanding: generated constant/data pool is forbidden on freestanding targets")
    end,
    Prepped = case al_truthy(IsX64) of
        true ->
            xa_fs_x64_prep_leaves(
                RawIrs,
                Cmod1,
                O2P,
                ExtTrapP,
                LeafAlign,
                al_wrap((xa_fs_x64_max_lbl_all(RawIrs, 1000) + 1)),
                nil
            );
        false -> xa_fs_a64_prep_leaves(RawIrs, nil)
    end,
    AuditIrs = xa_fs_cdr_list(Prepped, nil),
    _Ma = xa_fs_audit_mir(AuditIrs, Leaves, Isa, CallM, AllowPriv, AllowFp, ExtTrapP),
    HasOob = xa_fs_any_oob_p(Prepped, IsX64),
    LayRes = xa_fs_layout_leaves(Prepped, Leaves, Isa, LeafAlign, PrivM, 0, 0, nil, nil),
    Enc = xa_fs_encode_authoritative(
        al_nth(0, LayRes),
        al_nth(2, LayRes),
        Isa,
        LeafAlign,
        HasOob,
        TrapMode,
        TrapSym
    ),
    [Prepped, HasOob, al_nth(1, LayRes), Enc].

%% Extract list of `cdr`s from a list of pairs in order.
% local
xa_fs_cdr_list(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_fs_cdr_list(al_cdr(Ps), al_cons(al_cdr(al_car(Ps)), Acc))
    end.

%% Assemble all requested output `(path . bytes)` pairs before any file is written.
% local
xa_fs_build_outputs(Cfg, Structs, Leaves, Lfuncs, Prepped, HasOob, Lay, Enc) ->
    Td = al_at(Cfg, 0),
    Isa = al_at(Cfg, 1),
    IsX64 = al_at(Cfg, 2),
    OutObj = al_at(Cfg, 4),
    OutElf = al_at(Cfg, 5),
    OutBin = al_at(Cfg, 6),
    EmitHdr = al_at(Cfg, 7),
    EmitSym = al_at(Cfg, 8),
    EmitMir = al_at(Cfg, 9),
    SecName = al_at(Cfg, 10),
    LeafAlign = al_at(Cfg, 12),
    TrapMode = al_at(Cfg, 13),
    TrapSym = al_at(Cfg, 14),
    CodeBytes = al_nth(0, Enc),
    Trelocs = al_nth(1, Enc),
    R4s = al_nth(2, Enc),
    OobOff = al_nth(3, Enc),
    Outs = nil,
    Outs_1 = case is_list(EmitHdr) of
        true -> al_cons(al_cons(EmitHdr, xa_fs_build_header(EmitHdr, Structs, Leaves)), Outs);
        false -> Outs
    end,
    Outs_2 = case is_list(EmitMir) of
        true -> al_cons(al_cons(EmitMir, xa_fs_build_mir(Isa, Prepped, Leaves, Lfuncs)), Outs_1);
        false -> Outs_1
    end,
    Outs_3 = case is_list(EmitSym) of
        true ->
            al_cons(al_cons(EmitSym, xa_fs_build_symmap(
    EmitSym,
    xa_tgt_name(Td),
    Isa,
    SecName,
    LeafAlign,
    CodeBytes,
    HasOob,
    TrapMode,
    TrapSym,
    OobOff,
    Lay,
    R4s
)), Outs_2);
        false -> Outs_2
    end,
    Outs_4 = case is_list(OutBin) of
        true -> al_cons(al_cons(OutBin, CodeBytes), Outs_3);
        false -> Outs_3
    end,
    Outs_5 = case is_list(OutObj) of
        true ->
            al_cons(al_cons(OutObj, xa_fs_build_obj(
    Isa,
    CodeBytes,
    Trelocs,
    R4s,
    OobOff,
    HasOob,
    TrapMode,
    TrapSym,
    Lay,
    SecName,
    LeafAlign
)), Outs_4);
        false -> Outs_4
    end,
    Outs_6 = case is_list(OutElf) of
        true ->
            Eoff = xa_fs_find_entry_off(al_at(Cfg, 21), Lay),
            Ap = xa_fs_validate_elf_addrs(al_at(Cfg, 19), al_at(Cfg, 20), al_len(CodeBytes), IsX64),
            al_cons(al_cons(OutElf, xa_fs_build_elf(IsX64, CodeBytes, Lay, OobOff, LeafAlign, al_car(Ap), al_cdr(Ap), Eoff)), Outs_5);
        false -> Outs_5
    end,
    lists:reverse(Outs_6).

%% Return `t` when AIR-L op `op` accepts a non-imm32 `i64` immediate suitable for freestanding loop hoisting on `is-x64`.
% local
xa_fs_hl_op_p(Op, IsX64) ->
    case (Op =:= "l.mul") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= "l.mulh") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= "l.umulh") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= "l.add") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= "l.sub") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= "l.eq") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= "l.ne") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= "l.lt") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= "l.le") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= "l.gt") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Op =:= "l.ge") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Op =:= "l.ult") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Op =:= "l.ule") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Op =:= "l.ugt") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Op =:= "l.uge") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case al_truthy(IsX64) of
                                                                                                                                true ->
                                                                                                                                    ((Op =:= "l.and") orelse (Op =:= "l.or") orelse (Op =:= "l.xor"));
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

%% Return `c` when operand `arg` is a non-imm32 `i64` immediate (excluding `l.add` with `0`), else `nil`.
% local
xa_fs_hl_big_imm(Op, Arg) ->
    case ((xa_air_v_op_tag(Arg) =:= 'imm-i') andalso
        (not ((Op =:= "l.add") andalso (Arg =:= ['imm-i', 0])))) of
        true ->
            C = xa_air_v_op_arg1(Arg),
            case (is_number(C) andalso (not is_float(C)) andalso (not al_truthy(xa_air_opt_kb_imm32_p(C)))) of
                true -> C;
                false -> nil
            end;
        false -> nil
    end.

%% Tally non-imm32 `i64` immediate operand occurrences in `insts[i..n)` into `(cnt-m . keys)`.
% local
xa_fs_hl_count_insts(Insts, I, N, IsX64, CntM, Ks) ->
    case (I >= N) of
        true -> al_cons(CntM, Ks);
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (al_truthy(xa_fs_hl_op_p(Op, IsX64)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true ->
                    C0 = xa_fs_hl_big_imm(Op, al_nth(0, Args)),
                    C1 = xa_fs_hl_big_imm(Op, al_nth(1, Args)),
                    R0 = case (C0 =:= nil orelse C0 =:= []) of
                        true -> al_cons(CntM, Ks);
                        false ->
                            P = case maps:is_key(C0, CntM) of
                                true -> maps:get(C0, CntM, nil);
                                false -> 0
                            end,
                            al_cons(al_put(CntM, C0, al_wrap((P + 1))), case (P =:= 0) of
    true -> al_cons(C0, Ks);
    false -> Ks
end)
                    end,
                    Cm1 = al_car(R0),
                    Ks1 = al_cdr(R0),
                    R1 = case (C1 =:= nil orelse C1 =:= []) of
                        true -> R0;
                        false ->
                            P_1 = case maps:is_key(C1, Cm1) of
                                true -> maps:get(C1, Cm1, nil);
                                false -> 0
                            end,
                            al_cons(al_put(Cm1, C1, al_wrap((P_1 + 1))), case (P_1 =:= 0) of
    true -> al_cons(C1, Ks1);
    false -> Ks1
end)
                    end,
                    xa_fs_hl_count_insts(Insts, al_wrap((I + 1)), N, IsX64, al_car(R1), al_cdr(R1));
                false -> xa_fs_hl_count_insts(Insts, al_wrap((I + 1)), N, IsX64, CntM, Ks)
            end
    end.

%% Tally non-imm32 `i64` immediate occurrences across all loop blocks `bids`.
% local
xa_fs_hl_count_blks(Bids, Bm, IsX64, CntM, Ks) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> al_cons(CntM, Ks);
        false ->
            Iv = maps:get(al_car(Bids), Bm, nil),
            R = xa_fs_hl_count_insts(Iv, 0, al_len(Iv), IsX64, CntM, Ks),
            xa_fs_hl_count_blks(al_cdr(Bids), Bm, IsX64, al_car(R), al_cdr(R))
    end.

%% Scan preheader instructions `iv[i..n)` for existing non-imm32 `(= (v i64) (l.add (imm-i k) (imm-i 0)))` defs into `k -> v`.
% local
xa_fs_hl_pre_defs(Iv, I, N, M) ->
    case (I >= N) of
        true -> M;
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            K = case ((Op =:= "l.add") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (al_nth(1, Args) =:= ['imm-i', 0]) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i')) of
                true -> xa_air_v_op_arg1(al_nth(0, Args));
                false -> nil
            end,
            M1 = case ((not (K =:= nil orelse K =:= [])) andalso
                is_number(K) andalso
                (not is_float(K)) andalso
                (not al_truthy(xa_air_opt_kb_imm32_p(K)))) of
                true -> al_put(M, K, al_nth(0, al_car(Dsts)));
                false -> M
            end,
            xa_fs_hl_pre_defs(Iv, al_wrap((I + 1)), N, M1)
    end.

%% Pick the highest-frequency unchosen constant from `ks` in `cnt-m`.
% local
xa_fs_hl_pick_best(Ks, CntM, Taken, BestK, BestW) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BestK;
        false ->
            K = al_car(Ks),
            W = maps:get(K, CntM, nil),
            case ((not maps:is_key(K, Taken)) andalso (W > BestW)) of
                true -> xa_fs_hl_pick_best(al_cdr(Ks), CntM, Taken, K, W);
                false -> xa_fs_hl_pick_best(al_cdr(Ks), CntM, Taken, BestK, BestW)
            end
    end.

%% Select up to `rem` constants to hoist into preheader, reusing preheader defs in `pre-m` when present.
%% Returns `(list km pins-km pins id)` where `pins-km` holds only newly prepended constants (dominating all of `pre`).
% local
xa_fs_hl_pick_n(Ks, CntM, PreM, Valtbl, Rem, Id, Km, Pkm, InsAcc) ->
    case (Rem =< 0) of
        true -> [Km, Pkm, lists:reverse(InsAcc), Id];
        false ->
            Bk = xa_fs_hl_pick_best(Ks, CntM, Km, nil, 0),
            case (Bk =:= nil orelse Bk =:= []) of
                true -> [Km, Pkm, lists:reverse(InsAcc), Id];
                false -> case maps:is_key(Bk, PreM) of
                    true -> xa_fs_hl_pick_n(
                        Ks,
                        CntM,
                        PreM,
                        Valtbl,
                        al_wrap((Rem - 1)),
                        Id,
                        al_put(Km, Bk, maps:get(Bk, PreM, nil)),
                        Pkm,
                        InsAcc
                    );
                    false -> Fr = xa_air_opt_fresh_var("_fshk_", Id, Valtbl),
                    Vn = al_car(Fr),
                    Mi = xa_air_mk_inst([[Vn, "i64"]], "l.add", [['imm-i', Bk], ['imm-i', 0]], nil, nil, nil),
                    xa_fs_hl_pick_n(
                        Ks,
                        CntM,
                        PreM,
                        Valtbl,
                        al_wrap((Rem - 1)),
                        al_cdr(Fr),
                        al_put(Km, Bk, Vn),
                        al_put(Pkm, Bk, Vn),
                        al_cons(Mi, InsAcc)
                    )
                end
            end
    end.

%% Rewrite hoisted immediate operands in `insts[i..n)` to `(var vn)` according to `km`; returns new vec or `nil`.
% local
xa_fs_hl_rw_insts(Insts, I, N, IsX64, Km, Acc, Chg) ->
    case (I >= N) of
        true ->
            case al_truthy(Chg) of
                true -> xa_air_list_to_vec(lists:reverse(Acc));
                false -> nil
            end;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            case (al_truthy(xa_fs_hl_op_p(Op, IsX64)) andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args))) of
                true ->
                    A0 = al_nth(0, Args),
                    A1 = al_nth(1, Args),
                    C0 = xa_fs_hl_big_imm(Op, A0),
                    C1 = xa_fs_hl_big_imm(Op, A1),
                    H0 = ((not (C0 =:= nil orelse C0 =:= [])) andalso maps:is_key(C0, Km)),
                    H1 = ((not (C1 =:= nil orelse C1 =:= [])) andalso maps:is_key(C1, Km)),
                    case (al_truthy(H0) orelse al_truthy(H1)) of
                        true ->
                            Na0 = case al_truthy(H0) of
                                true -> [var, maps:get(C0, Km, nil)];
                                false -> A0
                            end,
                            Na1 = case al_truthy(H1) of
                                true -> [var, maps:get(C1, Km, nil)];
                                false -> A1
                            end,
                            Nins = xa_air_mk_inst(
                                xa_air_inst_dsts(Ins),
                                xa_air_inst_op(Ins),
                                [Na0 | al_cons(Na1, al_cdr(al_cdr(Args)))],
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ),
                            xa_fs_hl_rw_insts(Insts, al_wrap((I + 1)), N, IsX64, Km, al_cons(Nins, Acc), true);
                        false -> xa_fs_hl_rw_insts(Insts, al_wrap((I + 1)), N, IsX64, Km, al_cons(Ins, Acc), Chg)
                    end;
                false -> xa_fs_hl_rw_insts(Insts, al_wrap((I + 1)), N, IsX64, Km, al_cons(Ins, Acc), Chg)
            end
    end.

%% Rewrite hoisted immediate operands across every block in `bids`.
% local
xa_fs_hl_rw_blks(Bids, Bm, IsX64, Km) ->
    case (Bids =:= nil orelse Bids =:= []) of
        true -> Bm;
        false ->
            B = al_car(Bids),
            Iv = maps:get(B, Bm, nil),
            Nv = xa_fs_hl_rw_insts(Iv, 0, al_len(Iv), IsX64, Km, nil, nil),
            xa_fs_hl_rw_blks(
                al_cdr(Bids),
                case (Nv =:= nil orelse Nv =:= []) of
                    true -> Bm;
                    false -> al_put(Bm, B, Nv)
                end,
                IsX64,
                Km
            )
    end.

%% Prepend `pins` at the start of `pv` (before existing instructions so `br` compare-branch fusion stays intact).
% local
xa_fs_hl_vec_prepend(Pins, Pv, I, N, Acc) ->
    case (is_list(Pins) andalso Pins =/= []) of
        true -> xa_fs_hl_vec_prepend(al_cdr(Pins), Pv, I, N, al_cons(al_car(Pins), Acc));
        false -> case (I >= N) of
            true -> xa_air_list_to_vec(lists:reverse(Acc));
            false -> xa_fs_hl_vec_prepend(nil, Pv, al_wrap((I + 1)), N, al_cons(al_at(Pv, I), Acc))
        end
    end.

%% Hoist non-imm32 loop-invariant constants across all natural loops `hdrs` into their preheaders.
% local
xa_fs_hl_loops(Hdrs, Hm, PredsM, Rn, Rpo, Blocks, Blkidx, Valtbl, Bm, EntryIns, Id, IsX64, Chg) ->
    case (Hdrs =:= nil orelse Hdrs =:= []) of
        true -> [Bm, EntryIns, Id, Chg];
        false ->
            H = al_car(Hdrs),
            Li = xa_air_opt_licm_loop_info(H, Hm, PredsM, Rn, Rpo, Bm, Blocks, Blkidx, Valtbl),
            Bids = al_nth(1, Li),
            Pre = al_nth(2, Li),
            case ((Pre =:= nil orelse Pre =:= []) orelse
                (is_number(Pre) andalso maps:is_key(Pre, Hm)) orelse
                (not al_truthy(xa_air_opt_lh_loop_safe_p(Bids, Bm)))) of
                true ->
                    xa_fs_hl_loops(
                        al_cdr(Hdrs),
                        Hm,
                        PredsM,
                        Rn,
                        Rpo,
                        Blocks,
                        Blkidx,
                        Valtbl,
                        Bm,
                        EntryIns,
                        Id,
                        IsX64,
                        Chg
                    );
                false ->
                    Cr = xa_fs_hl_count_blks(Bids, Bm, IsX64, #{}, nil),
                    PreM = case (Pre =:= entry) of
                        true -> #{};
                        false ->
                            E0 = maps:get(0, Bm, nil),
                            Pm0 = xa_fs_hl_pre_defs(E0, 0, al_len(E0), #{}),
                            case (is_number(Pre) andalso (not (Pre =:= 0))) of
                                true ->
                                    Pv0 = maps:get(Pre, Bm, nil),
                                    xa_fs_hl_pre_defs(Pv0, 0, al_len(Pv0), Pm0);
                                false -> Pm0
                            end
                    end,
                    Pr = xa_fs_hl_pick_n(al_cdr(Cr), al_car(Cr), PreM, Valtbl, 4, Id, #{}, #{}, nil),
                    Km = al_nth(0, Pr),
                    Pkm = al_nth(1, Pr),
                    Pins = al_nth(2, Pr),
                    Nid = al_nth(3, Pr),
                    case (al_len(Km) =:= 0) of
                        true ->
                            xa_fs_hl_loops(
                                al_cdr(Hdrs),
                                Hm,
                                PredsM,
                                Rn,
                                Rpo,
                                Blocks,
                                Blkidx,
                                Valtbl,
                                Bm,
                                EntryIns,
                                Nid,
                                IsX64,
                                Chg
                            );
                        false ->
                            Bm1 = xa_fs_hl_rw_blks(Bids, Bm, IsX64, Km),
                            case (Pins =:= nil orelse Pins =:= []) of
                                true -> xa_fs_hl_loops(
                                    al_cdr(Hdrs),
                                    Hm,
                                    PredsM,
                                    Rn,
                                    Rpo,
                                    Blocks,
                                    Blkidx,
                                    Valtbl,
                                    Bm1,
                                    EntryIns,
                                    Nid,
                                    IsX64,
                                    true
                                );
                                false -> case (Pre =:= entry) of
                                    true -> xa_fs_hl_loops(
                                        al_cdr(Hdrs),
                                        Hm,
                                        PredsM,
                                        Rn,
                                        Rpo,
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        Bm1,
                                        xa_append_fast(EntryIns, Pins),
                                        Nid,
                                        IsX64,
                                        true
                                    );
                                    false -> Pv = maps:get(Pre, Bm1, nil),
                                    PvRw = xa_fs_hl_rw_insts(Pv, 0, al_len(Pv), IsX64, Pkm, nil, nil),
                                    Pv2 = case (PvRw =:= nil orelse PvRw =:= []) of
                                        true -> Pv;
                                        false -> PvRw
                                    end,
                                    Npv = xa_fs_hl_vec_prepend(Pins, Pv2, 0, al_len(Pv2), nil),
                                    xa_fs_hl_loops(
                                        al_cdr(Hdrs),
                                        Hm,
                                        PredsM,
                                        Rn,
                                        Rpo,
                                        Blocks,
                                        Blkidx,
                                        Valtbl,
                                        al_put(Bm1, Pre, Npv),
                                        EntryIns,
                                        Nid,
                                        IsX64,
                                        true
                                    )
                                end
                            end
                    end
            end
    end.

%% Compute nearest common dominator of block ids `a` and `b` using immediate-dominator map `idom` and RPO numbering `rn`.
% local
xa_fs_hl_lca(A, B, Idom, Rn) ->
    case (A =:= B) of
        true -> A;
        false -> case (maps:get(A, Rn, nil) > maps:get(B, Rn, nil)) of
            true -> Pa = maps:get(A, Idom, nil),
            case ((Pa =:= nil orelse Pa =:= []) orelse (Pa =:= A)) of
                true -> 0;
                false -> xa_fs_hl_lca(Pa, B, Idom, Rn)
            end;
            false -> Pb = maps:get(B, Idom, nil),
            case ((Pb =:= nil orelse Pb =:= []) orelse (Pb =:= B)) of
                true -> 0;
                false -> xa_fs_hl_lca(A, Pb, Idom, Rn)
            end
        end
    end.

%% Collect per-constant `(lca-blk . use-count)` across reachable blocks `b..nb-1` for both `l.add (imm-i k) 0` and big `imm-i k`.
% local
xa_fs_hl_scan_const_blks(Bm, B, Nb, IsX64, Idom, Rn, LcaM, CntM, Ks) ->
    case (B >= Nb) of
        true -> [LcaM, CntM, Ks];
        false -> case (not maps:is_key(B, Rn)) of
            true -> xa_fs_hl_scan_const_blks(Bm, al_wrap((B + 1)), Nb, IsX64, Idom, Rn, LcaM, CntM, Ks);
            false -> Iv = maps:get(B, Bm, nil),
            Cm = al_car(xa_fs_hl_count_insts(Iv, 0, al_len(Iv), IsX64, #{}, nil)),
            Pm = xa_fs_hl_pre_defs(Iv, 0, al_len(Iv), #{}),
            R = xa_fs_hl_upd_blks(xa_append_fast(maps:keys(Cm), maps:keys(Pm)), B, Idom, Rn, LcaM, CntM, Ks),
            xa_fs_hl_scan_const_blks(
                Bm,
                al_wrap((B + 1)),
                Nb,
                IsX64,
                Idom,
                Rn,
                al_nth(0, R),
                al_nth(1, R),
                al_nth(2, R)
            )
        end
    end.

%% Update `(lca-m cnt-m ks)` with every constant in `ck` seen in block `b`.
% local
xa_fs_hl_upd_blks(Ck, B, Idom, Rn, LcaM, CntM, Ks) ->
    case (Ck =:= nil orelse Ck =:= []) of
        true -> [LcaM, CntM, Ks];
        false ->
            K = al_car(Ck),
            case maps:is_key(K, LcaM) of
                true ->
                    xa_fs_hl_upd_blks(
                        al_cdr(Ck),
                        B,
                        Idom,
                        Rn,
                        al_put(LcaM, K, xa_fs_hl_lca(maps:get(K, LcaM, nil), B, Idom, Rn)),
                        al_put(CntM, K, al_wrap((maps:get(K, CntM, nil) + 1))),
                        Ks
                    );
                false -> xa_fs_hl_upd_blks(al_cdr(Ck), B, Idom, Rn, al_put(LcaM, K, B), al_put(CntM, K, 1), al_cons(K, Ks))
            end
    end.

%% Filter constants appearing in `>= 2` blocks whose LCA is `lca` (never promoting across calls).
% local
xa_fs_hl_pick_multi(Ks, LcaM, CntM, Valtbl, Id, TargetM, Km, PinsM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> [Km, PinsM];
        false ->
            K = al_car(Ks),
            case (maps:get(K, CntM, nil) < 2) of
                true -> xa_fs_hl_pick_multi(al_cdr(Ks), LcaM, CntM, Valtbl, Id, TargetM, Km, PinsM);
                false ->
                    Lca = maps:get(K, LcaM, nil),
                    Fr = xa_air_opt_fresh_var("_fslca_", Id, Valtbl),
                    Vn = al_car(Fr),
                    Mi = xa_air_mk_inst([[Vn, "i64"]], "l.add", [['imm-i', K], ['imm-i', 0]], nil, nil, nil),
                    Prev = case maps:is_key(Lca, PinsM) of
                        true -> maps:get(Lca, PinsM, nil);
                        false -> nil
                    end,
                    xa_fs_hl_pick_multi(
                        al_cdr(Ks),
                        LcaM,
                        CntM,
                        Valtbl,
                        al_cdr(Fr),
                        al_put(TargetM, K, Lca),
                        al_put(Km, K, Vn),
                        al_put(PinsM, Lca, al_cons(Mi, Prev))
                    )
            end
    end.

%% Replace `(= (old i64) (l.add (imm-i k) (imm-i 0)))` for `k` in `km` by recording `old -> (var new)` in `subst`, dropping old def.
% local
xa_fs_hl_drop_dups(Iv, I, N, Km, Acc, Subst) ->
    case (I >= N) of
        true -> al_cons(xa_air_list_to_vec(lists:reverse(Acc)), Subst);
        false ->
            Ins = al_at(Iv, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            Args = xa_air_inst_args(Ins),
            K = case ((Op =:= "l.add") andalso
                (is_list(Dsts) andalso Dsts =/= []) andalso
                (al_str(xa_air_v_dst_type(al_car(Dsts))) =:= "i64") andalso
                (is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                (al_nth(1, Args) =:= ['imm-i', 0]) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-i')) of
                true -> xa_air_v_op_arg1(al_nth(0, Args));
                false -> nil
            end,
            case ((not (K =:= nil orelse K =:= [])) andalso maps:is_key(K, Km)) of
                true ->
                    xa_fs_hl_drop_dups(
                        Iv,
                        al_wrap((I + 1)),
                        N,
                        Km,
                        Acc,
                        al_put(Subst, al_nth(0, al_car(Dsts)), [var, maps:get(K, Km, nil)])
                    );
                false -> xa_fs_hl_drop_dups(Iv, al_wrap((I + 1)), N, Km, al_cons(Ins, Acc), Subst)
            end
    end.

%% Apply LCA constant deduplication across all blocks `b..nb-1` (only for call-free functions).
% local
xa_fs_hl_dedup_lca_pass1(Bm, B, Nb, IsX64, Km, PinsM, Subst) ->
    case (B >= Nb) of
        true -> al_cons(Bm, Subst);
        false ->
            Iv0 = maps:get(B, Bm, nil),
            Dr = xa_fs_hl_drop_dups(Iv0, 0, al_len(Iv0), Km, nil, Subst),
            Iv1 = al_car(Dr),
            Rw = xa_fs_hl_rw_insts(Iv1, 0, al_len(Iv1), IsX64, Km, nil, nil),
            Iv2 = case (Rw =:= nil orelse Rw =:= []) of
                true -> Iv1;
                false -> Rw
            end,
            Iv3 = case maps:is_key(B, PinsM) of
                true -> xa_fs_hl_vec_prepend(maps:get(B, PinsM, nil), Iv2, 0, al_len(Iv2), nil);
                false -> Iv2
            end,
            xa_fs_hl_dedup_lca_pass1(al_put(Bm, B, Iv3), al_wrap((B + 1)), Nb, IsX64, Km, PinsM, al_cdr(Dr))
    end.

%% Substitute dropped duplicate `l.add (imm-i k) 0` variable names across every instruction and terminator of `blocks`.
% local
xa_fs_hl_subst_blks(Blks, Subst, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Blk = al_car(Blks),
            Iv = xa_air_blk_insts(Blk),
            Niv = xa_air_opt_subst_insts_if_changed(Iv, 0, al_len(Iv), Subst),
            Ntm = case al_null(xa_air_blk_term(Blk)) of
                true -> nil;
                false -> xa_air_opt_subst_term(xa_air_blk_term(Blk), Subst)
            end,
            Nblk = xa_air_mk_blk(
                xa_air_blk_id(Blk),
                xa_air_blk_name(Blk),
                xa_air_blk_params(Blk),
                Niv,
                Ntm,
                xa_air_blk_attrs(Blk)
            ),
            xa_fs_hl_subst_blks(al_cdr(Blks), Subst, al_cons(Nblk, Acc))
    end.

%% True when every block `b..nb-1` is free of calls/barriers (`xa-air-opt-lh-loop-safe-p`).
% local
xa_fs_hl_all_safe_p(Bm, B, Nb) ->
    case (B >= Nb) of
        true -> true;
        false -> case (not al_truthy(xa_air_opt_lh_loop_safe_p([B], Bm))) of
            true -> nil;
            false -> xa_fs_hl_all_safe_p(Bm, al_wrap((B + 1)), Nb)
        end
    end.

%% Hoist non-imm32 `i64` constants out of call-free natural loops and share cross-block duplicates at their dominator LCA.
% local
xa_fs_hoist_imm64_fn(Fn, IsX64) ->
    Blocks = xa_air_fn_blocks(Fn),
    Nb = case (is_tuple(Blocks) andalso element(1, Blocks) =:= al_vec) of
        true -> al_len(Blocks);
        false -> 0
    end,
    Blkidx = xa_air_fn_blkidx(Fn),
    case ((Nb =< 1) orelse
        (Blkidx =:= nil orelse Blkidx =:= []) orelse
        (not al_truthy(xa_air_opt_licm_has_retreat_p(Blocks, 0, Nb, Blkidx))) orelse
        al_truthy(xa_air_opt_has_handler_p(Blocks, 0, Nb)) orelse
        al_truthy(xa_air_opt_rpo_has_hcase_p(xa_air_opt_licm_iota(0, Nb, nil), Blocks))) of
        true -> Fn;
        false ->
            Valtbl = xa_air_fn_valtbl(Fn),
            Pri = xa_air_opt_blks_pri(Blocks, Blkidx),
            PredsM = al_nth(0, Pri),
            Rpo = al_nth(1, Pri),
            Idom = al_nth(2, Pri),
            Hm = xa_air_opt_licm_backedges(Rpo, Blocks, Blkidx, Idom, #{}),
            case (al_len(Hm) =:= 0) of
                true -> Fn;
                false ->
                    Rn = xa_air_opt_build_rpo_num(Rpo, 0, #{}),
                    Bm0 = xa_air_opt_licm_bm_init(Blocks, 0, Nb, #{}),
                    Hdrs = xa_air_opt_licm_headers(Rpo, Hm, nil),
                    Res = xa_fs_hl_loops(Hdrs, Hm, PredsM, Rn, Rpo, Blocks, Blkidx, Valtbl, Bm0, nil, 0, IsX64, nil),
                    Bm1 = al_nth(0, Res),
                    DoLca = case al_null(al_nth(1, Res)) of true -> xa_fs_hl_all_safe_p(Bm1, 0, Nb); false -> nil end,
                    Sc = case al_truthy(DoLca) of
                        true -> xa_fs_hl_scan_const_blks(Bm1, 0, Nb, IsX64, Idom, Rn, #{}, #{}, nil);
                        false -> nil
                    end,
                    Pm = case (Sc =:= nil orelse Sc =:= []) of
                        true -> nil;
                        false -> xa_fs_hl_pick_multi(al_nth(2, Sc), al_nth(0, Sc), al_nth(1, Sc), Valtbl, 0, #{}, #{}, #{})
                    end,
                    HasLca = ((not (Pm =:= nil orelse Pm =:= [])) andalso (al_len(al_nth(0, Pm)) > 0)),
                    Lp = case al_truthy(HasLca) of
                        true -> xa_fs_hl_dedup_lca_pass1(Bm1, 0, Nb, IsX64, al_nth(0, Pm), al_nth(1, Pm), #{});
                        false -> nil
                    end,
                    Bm2 = case al_truthy(HasLca) of
                        true -> al_car(Lp);
                        false -> Bm1
                    end,
                    Subst = case al_truthy(HasLca) of
                        true -> al_cdr(Lp);
                        false -> nil
                    end,
                    Chg = case al_nth(3, Res) of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> HasLca end,
                    case (not al_truthy(Chg)) of
                        true -> Fn;
                        false ->
                            Blks0 = xa_air_opt_licm_blks_from_bm(Blocks, 0, Nb, Bm2, nil),
                            Blks1 = case (al_truthy(HasLca) andalso (al_len(Subst) > 0)) of
                                true -> xa_fs_hl_subst_blks(Blks0, Subst, nil);
                                false -> Blks0
                            end,
                            Blks2 = case al_null(al_nth(1, Res)) of
                                true -> Blks1;
                                false -> xa_air_opt_licm_entry_pre(Blks1, al_nth(1, Res), Blkidx, Valtbl)
                            end,
                            xa_air_opt_rebuild_fn(Fn, xa_air_list_to_vec(Blks2))
                    end
            end
    end.

%% Attach `"loop-opt"` and `"no-loop-vec"` to each freestanding `-O2` AIR-L function so full scalar AIR-L `-O2` runs.
% local
xa_fs_tag_o2_fns(Fns, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Fn = al_car(Fns),
            As0 = xa_air_fn_attrs(Fn),
            As1 = case al_truthy(xa_air_v_has_attr_p(As0, "loop-opt")) of
                true -> As0;
                false -> al_cons("loop-opt", As0)
            end,
            As2 = case al_truthy(xa_air_v_has_attr_p(As1, "no-loop-vec")) of
                true -> As1;
                false -> al_cons("no-loop-vec", As1)
            end,
            Nfn = xa_air_mk_fn(
                xa_air_fn_name(Fn),
                xa_air_fn_params(Fn),
                xa_air_fn_rets(Fn),
                xa_air_fn_effects(Fn),
                xa_air_fn_caps(Fn),
                xa_air_fn_blocks(Fn),
                xa_air_fn_valtbl(Fn),
                xa_air_fn_valord(Fn),
                xa_air_fn_blkidx(Fn),
                As2
            ),
            xa_fs_tag_o2_fns(al_cdr(Fns), al_cons(Nfn, Acc))
    end.

%% Apply `xa-fs-hoist-imm64-fn` to every function in a freestanding `-O2` AIR-L module.
% local
xa_fs_hoist_imm64_fns(Fns, IsX64, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_fs_hoist_imm64_fns(al_cdr(Fns), IsX64, al_cons(xa_fs_hoist_imm64_fn(al_car(Fns), IsX64), Acc))
    end.

%% Run freestanding AIR-L optimization (`-O2` attaches `loop-opt` + `no-loop-vec` and hoists non-imm32 loop constants).
% local
xa_fs_opt_lmod(M0, O2P, IsX64) ->
    M1 = case al_truthy(O2P) of
        true ->
            xa_air_mk_mod(
                xa_air_mod_name(M0),
                xa_air_mod_data(M0),
                xa_fs_tag_o2_fns(xa_air_mod_funcs(M0), nil),
                xa_air_mod_attrs(M0)
            );
        false -> M0
    end,
    Opt = xa_air_opt_l_mod(M1),
    Lmod0 = case al_truthy(xa_air_err_p(Opt)) of
        true -> error(("freestanding AIR-L opt failed: " ++ al_str(al_cdr(Opt))));
        false -> al_cdr(Opt)
    end,
    case al_truthy(O2P) of
        true ->
            xa_air_mk_mod(
                xa_air_mod_name(Lmod0),
                xa_air_mod_data(Lmod0),
                xa_fs_hoist_imm64_fns(xa_air_mod_funcs(Lmod0), IsX64, nil),
                xa_air_mod_attrs(Lmod0)
            );
        false -> Lmod0
    end.

%% Main freestanding compiler CLI entrypoint (`x86-64-none`, `aarch64-none`); returns `0` on success.
% !caps: (!io !fs !try)
xa_fs_compile_cli(Av) ->
    Opts = xa_fs_parse_cli(Av, #{}),
    Cfg = xa_fs_validate_opts(Opts),
    Isa = al_at(Cfg, 1),
    IsX64 = al_at(Cfg, 2),
    Fpath = al_at(Cfg, 3),
    SymPfx = al_at(Cfg, 11),
    TrapMode = al_at(Cfg, 13),
    TrapSym = al_at(Cfg, 14),
    O2P = al_at(Cfg, 15),
    AllowPriv = al_at(Cfg, 16),
    AllowFp = al_at(Cfg, 17),
    Qdefs = al_at(Cfg, 18),
    RawForms = xa_std_parse_lisp(read_file(Fpath)),
    Forms = case (Qdefs =:= nil orelse Qdefs =:= []) of
        true -> RawForms;
        false -> xa_fs_extract_qdefs(RawForms, Qdefs)
    end,
    Meta = xa_fs_scan_src_meta(Forms, SymPfx, AllowFp, nil, nil),
    Structs = al_car(Meta),
    Leaves = al_cdr(Meta),
    _Nonempty = case (is_list(Leaves) andalso Leaves =/= []) of
        true -> true;
        false -> error("freestanding: module contains zero leaf definitions")
    end,
    _Sval = xa_fs_validate_leaf_syms(Leaves, TrapMode, TrapSym, #{}),
    Routines = xa_air_rt_s_expand_mod(Forms),
    M0 = xa_air_rt_lower_mod("freestanding", Routines, Isa),
    Lmod = xa_fs_opt_lmod(M0, O2P, IsX64),
    Vr = xa_air_verify_mod_opts(Lmod, true),
    _Vchk = case al_truthy(al_car(Vr)) of
        true -> true;
        false -> error(("freestanding AIR verify failed: " ++ xa_air_drv_join_errs(al_nth(1, Vr), "")))
    end,
    PrivM = xa_fs_audit_lmod(Lmod, Isa, xa_fs_build_leaf_set(Leaves, #{}), AllowPriv, AllowFp),
    Be = xa_fs_compile_backend(Lmod, Leaves, PrivM, Cfg),
    Outs = xa_fs_build_outputs(
        Cfg,
        Structs,
        Leaves,
        xa_air_mod_funcs(Lmod),
        al_nth(0, Be),
        al_nth(1, Be),
        al_nth(2, Be),
        al_nth(3, Be)
    ),
    Staged = xa_fs_stage_files(Outs, al_sub(xa_xif_sha256_hex(sys_random_bytes(16)), 0, 16), 0, nil),
    _Pub = xa_fs_publish_staged(Staged),
    0.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

