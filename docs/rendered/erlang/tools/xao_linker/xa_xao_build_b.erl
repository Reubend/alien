% [Alien pure view (erlang) | 139 fns, 0 structs | 34 effectful]
% effects: sys-exec=10, spawn=1
-module(alien_mod).
-export([xal_parse_u60_tok/6, xal_parse_cg_mem_bytes/1, xal_parse_cg2_cpu_max/1, xal_parse_cg1_cpu_quota/2, xal_cg_sanitize_path/1, xal_cg_find_v2_path/1, xal_cg_find_v1_path_loop/4, xal_cg_find_v1_path/2, xal_compute_default_workers/4, xal_default_workers/0, xal_preflight_build/2, xal_cache_dir_access_err/1, xal_compiler_build_mode_ex/6, xal_o2_mode_p/1, xal_acr_mode_of/1, xal_build_dd_flags_ext/1, xal_rt_acr_key/3, xal_build_manifest_target_tc/7, xal_build_manifest_target/6, xal_rt_compile_worker/2, xal_join_rt_actor/1, xal_incr_pipeline/20, xal_run_miss_build/21, xal_ensure_cached_compiler_snap/3, xal_run_miss_with_compiler/22, xal_build_manifest_private/5, xal_tgen_mod_of/1, xal_tgen_name_p/1, xal_tgen_int_in_p/3, xal_tgen_tp_p/1, xal_tgen_tps_p/2, xal_tgen_def_p/2, xal_tgen_links_p/2, xal_tgen_stub_tail_p/1, xal_tgen_cap_spec_p/1, xal_tgen_bang_p/1, xal_tgen_all_bang_p/1, xal_tgen_has_body_p/1, xal_tgen_stub_p/3, xal_tgen_has_rest_p/1, xal_tgen_valid_p/1, xal_tgen_frees_p/1, xal_tgen_forms/2, xal_tgen_add_names/3, xal_tgen_add_links/3, xal_tgen_tokens/3, xal_tgen_ext_val/1, xal_tgen_link_map/2, xal_tgen_link_map_one/2, xal_tgen_extend/7, xal_tgen_bin_names/4, xal_tgen_add_externs/2, xal_tgen_ext_names/2, xal_tgen_add_externs_loop/4, xal_comdat_sym_p/1, xal_dup_sym_fn/1, xal_comdat_agree_p/3, xal_comdat_ident_p/3, xal_dup_syms_bin/7, xal_dup_syms_loop/3, xal_check_dup_syms/1, xal_stub_cap_mask/1, xal_stub_cap_list_mask/2, xal_xif_seed_impl_caps/3, xal_sig_stdlib_overrides/5, xal_sig_overrides_of/3, xal_sig_override_sigs/7, xal_build_ext_target_manifest/7, xal_dbg_mode_p/1, xal_build_linux_dbg_manifest/7]).

%% Parse an ASCII unsigned octal mode string (e.g. "700", "2700", "1777") into an integer, or -1 on invalid input.
% local
% -spec xal_parse_octal_loop(string(), integer(), integer(), integer()) -> integer().
xal_parse_octal_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 55)) of
                true -> xal_parse_octal_loop(S, al_wrap((I + 1)), N, al_wrap((al_wrap((Acc bsl 3)) + al_wrap((C - 48)))));
                false -> -1
            end
    end.

%% Parse a non-empty octal permission string to an integer, returning -1 if malformed.
% local
% -spec xal_parse_octal(string()) -> integer().
xal_parse_octal(S) ->
    case ((al_len(S) =:= 0) orelse (al_len(S) > 6)) of
        true -> -1;
        false -> xal_parse_octal_loop(S, 0, al_len(S), 0)
    end.

%% Read the current process's effective UID decimal string from `/proc/self/status`, or nil on non-Linux hosts.
% local
% !caps: (!fs-ro !try)
% -spec xal_read_proc_euid() -> any().
xal_read_proc_euid() ->
    R = al_try(fun() -> read_file("/proc/self/status") end),
    case (not ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)))) of
        true -> nil;
        false ->
            Txt = al_at(R, 1),
            N = al_len(Txt),
            Pos = string_find(Txt, "\nUid:\t", 0),
            case (Pos < 0) of
                true -> nil;
                false ->
                    P0 = al_wrap((Pos + 6)),
                    T1 = bytes_find_byte(Txt, P0, 9),
                    case ((T1 < 0) orelse (al_wrap((T1 + 1)) >= N)) of
                        true -> nil;
                        false ->
                            P1 = al_wrap((T1 + 1)),
                            T2 = bytes_find_byte(Txt, P1, 9),
                            Euid = case (T2 > P1) of
                                true -> al_sub(Txt, P1, T2);
                                false -> ""
                            end,
                            case ((al_len(Euid) > 0) andalso al_truthy(xal_all_digits_slice(Euid, 0, al_len(Euid)))) of
                                true -> Euid;
                                false -> nil
                            end
                    end
            end
    end.

%% Collect all ancestor directories of canonical absolute path `p` up to and including `"/"`.
% local
% -spec xal_ancestors_list(string(), xal_strlist()) -> xal_strlist().
xal_ancestors_list(P, Acc) ->
    case (P =:= "/") of
        true -> lists:reverse(al_cons("/", Acc));
        false ->
            Sl = xal_rfind_byte(P, 47, al_wrap((al_len(P) - 1))),
            Par = case (Sl =< 0) of
                true -> "/";
                false -> al_sub(P, 0, Sl)
            end,
            xal_ancestors_list(Par, al_cons(P, Acc))
    end.

%% Join directory `dir` with each child entry name in `names`, returning reversed full paths.
% local
% -spec xal_join_dir_entries(string(), xal_strlist(), xal_strlist()) -> xal_strlist().
xal_join_dir_entries(Dir, Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_join_dir_entries(Dir, al_cdr(Names), al_cons(xal_path_join(Dir, al_car(Names)), Acc))
    end.

%% Split non-empty `\n`-terminated lines from `/usr/bin/stat` stdout into a list of strings.
% local
% -spec xal_split_stat_lines(string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_split_stat_lines(S, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            Nl = bytes_find_byte(S, I, 10),
            End = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            xal_split_stat_lines(
                S,
                case (Nl < 0) of
                    true -> N;
                    false -> al_wrap((Nl + 1))
                end,
                N,
                al_cons(al_sub(S, I, End), Acc)
            )
    end.

%% Take up to `k` elements from `xs`, returning `(cons taken-rev rest)`.
% local
% -spec xal_take_batch(xal_strlist(), integer(), xal_strlist()) -> {xal_strlist(), xal_strlist()}.
xal_take_batch(Xs, K, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (K =< 0)) of
        true -> al_cons(lists:reverse(Acc), Xs);
        false -> xal_take_batch(al_cdr(Xs), al_wrap((K - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Run `/usr/bin/stat -c '%u|%a|%h|%d:%i:%s:%y:%z:%f|%F' -- ...` directly (no shell) in 1000-path chunks.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_stat_linux_batched(xal_strlist(), xal_strlist()) -> any().
xal_stat_linux_batched(Paths, AccRev) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(AccRev);
        false ->
            Sp = xal_take_batch(Paths, 1000, nil),
            Batch = al_car(Sp),
            Ex = sys_exec(["/usr/bin/stat" | ["-c" | ["%u|%a|%h|%d:%i:%s:%y:%z:%f|%F" | al_cons("--", Batch)]]], ""),
            case (not (al_car(Ex) =:= 0)) of
                true -> nil;
                false ->
                    Out = al_car(al_cdr(Ex)),
                    Lines = xal_split_stat_lines(Out, 0, al_len(Out), nil),
                    case (not (xal_list_len(Lines) =:= xal_list_len(Batch))) of
                        true -> nil;
                        false -> xal_stat_linux_batched(al_cdr(Sp), xal_rev_append(Lines, AccRev))
                    end
            end
    end.

%% Parse one `%u|%a|%h|%d:%i:%s:%y:%z:%f|%F` stat line into `#(uid mode-str mode-oct nlink sfp ftype)` or nil.
% local
% -spec xal_parse_pf_stat(string()) -> any().
xal_parse_pf_stat(Ln) ->
    N = al_len(Ln),
    P1 = bytes_find_byte(Ln, 0, 124),
    P2 = case (P1 > 0) of
        true -> bytes_find_byte(Ln, al_wrap((P1 + 1)), 124);
        false -> -1
    end,
    P3 = case (P2 > P1) of
        true -> bytes_find_byte(Ln, al_wrap((P2 + 1)), 124);
        false -> -1
    end,
    P4 = case (P3 > P2) of
        true -> bytes_find_byte(Ln, al_wrap((P3 + 1)), 124);
        false -> -1
    end,
    case ((P4 < 0) orelse (al_wrap((P4 + 1)) >= N)) of
        true -> nil;
        false ->
            Ms = al_sub(Ln, al_wrap((P1 + 1)), P2),
            Mo = xal_parse_octal(Ms),
            case (Mo < 0) of
                true -> nil;
                false ->
                    al_vec([
                        al_sub(Ln, 0, P1),
                        Ms,
                        Mo,
                        al_sub(Ln, al_wrap((P2 + 1)), P3),
                        al_sub(Ln, al_wrap((P3 + 1)), P4),
                        al_sub(Ln, al_wrap((P4 + 1)), N)
                    ])
            end
    end.

%% True when stat `%F` describes a regular file (empty or non-empty).
% local
% -spec xal_pf_reg_ftype_p(string()) -> boolean().
xal_pf_reg_ftype_p(Ft) ->
    ((Ft =:= "regular file") orelse (Ft =:= "regular empty file")).

%% Validate `cnt` ancestor stat lines for ownership (`me` or root) and safe permissions; returns `'ok`, `bad-sym`, or `'fallback` (for UPG pgsafe).
% local
% -spec xal_pf_check_ancs(xal_strlist(), integer(), string(), atom()) -> {atom(), xal_strlist()}.
xal_pf_check_ancs(Lines, Cnt, Me, BadSym) ->
    case (Cnt =< 0) of
        true -> al_cons(ok, Lines);
        false -> case (Lines =:= nil orelse Lines =:= []) of
            true -> [fallback];
            false -> Rec = xal_parse_pf_stat(al_car(Lines)),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> [fallback];
                false -> case ((not (al_at(Rec, 5) =:= "directory")) orelse
                    ((not (al_at(Rec, 0) =:= Me)) andalso (not (al_at(Rec, 0) =:= "0")))) of
                    true -> [BadSym];
                    false -> case (((al_at(Rec, 2) band 18) =:= 0) orelse (not ((al_at(Rec, 2) band 512) =:= 0))) of
                        true -> xal_pf_check_ancs(al_cdr(Lines), al_wrap((Cnt - 1)), Me, BadSym);
                        false -> [fallback]
                    end
                end
            end
        end
    end.

%% Validate all remaining cache-entry stat lines (regular file, owned by `me`, non-group/world-writable, nlink == 1).
% local
% -spec xal_pf_check_entries(xal_strlist(), string()) -> atom().
xal_pf_check_entries(Lines, Me) ->
    case (Lines =:= nil orelse Lines =:= []) of
        true -> ok;
        false ->
            Rec = xal_parse_pf_stat(al_car(Lines)),
            case (Rec =:= nil orelse Rec =:= []) of
                true -> fallback;
                false -> case ((al_at(Rec, 0) =:= Me) andalso
                    ((al_at(Rec, 2) band 18) =:= 0) andalso
                    (al_at(Rec, 3) =:= "1") andalso
                    al_truthy(xal_pf_reg_ftype_p(al_at(Rec, 5)))) of
                    true -> xal_pf_check_entries(al_cdr(Lines), Me);
                    false -> 'bad-cache'
                end
            end
    end.

%% Validate parsed stat lines for the zero-shell Linux preflight and return `(values status cdir kf sec sinfo comp-sfp)`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_preflight_linux_verify(string(), string(), string(), string(), boolean(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_preflight_linux_verify(CdirR, KfR, OdR, Me, HasC, Nc, Nk, No, Lines) ->
    RCd = xal_parse_pf_stat(al_nth(0, Lines)),
    RKd = xal_parse_pf_stat(al_nth(1, Lines)),
    RKf = xal_parse_pf_stat(al_nth(2, Lines)),
    ROd = xal_parse_pf_stat(al_nth(3, Lines)),
    Rem0 = al_cdr(al_cdr(al_cdr(al_cdr(Lines)))),
    RCp = case al_truthy(HasC) of
        true -> xal_parse_pf_stat(al_car(Rem0));
        false -> nil
    end,
    Rem1 = case al_truthy(HasC) of
        true -> al_cdr(Rem0);
        false -> Rem0
    end,
    case ((RCd =:= nil orelse RCd =:= []) orelse
        (RKd =:= nil orelse RKd =:= []) orelse
        (RKf =:= nil orelse RKf =:= []) orelse
        (ROd =:= nil orelse ROd =:= [])) of
        true -> {values, fallback, nil, nil, nil, nil, nil};
        false -> case (not ((al_at(RCd, 5) =:= "directory") andalso
            (al_at(RCd, 0) =:= Me) andalso
            ((al_at(RCd, 1) =:= "700") orelse (al_at(RCd, 1) =:= "2700")))) of
            true -> {values, 'bad-cache', nil, nil, nil, nil, nil};
            false -> case (not ((al_at(RKd, 5) =:= "directory") andalso
                (al_at(RKd, 0) =:= Me) andalso
                ((al_at(RKd, 2) band 18) =:= 0))) of
                true -> {values, 'bad-key', nil, nil, nil, nil, nil};
                false -> case (not ((al_at(RKf, 0) =:= Me) andalso
                    ((al_at(RKf, 2) band 63) =:= 0) andalso
                    (al_at(RKf, 3) =:= "1") andalso
                    al_truthy(xal_pf_reg_ftype_p(al_at(RKf, 5))))) of
                    true -> {values, 'bad-key', nil, nil, nil, nil, nil};
                    false -> case (not (al_at(ROd, 5) =:= "directory")) of
                        true -> {values, 'bad-out', nil, nil, nil, nil, nil};
                        false -> Ac = xal_pf_check_ancs(Rem1, Nc, Me, 'bad-cache'),
                        Ak = case (al_car(Ac) =:= ok) of
                            true -> xal_pf_check_ancs(al_cdr(Ac), Nk, Me, 'bad-key');
                            false -> Ac
                        end,
                        Ao = case (al_car(Ak) =:= ok) of
                            true -> xal_pf_check_ancs(al_cdr(Ak), No, Me, 'bad-out');
                            false -> Ak
                        end,
                        Ae = case (al_car(Ao) =:= ok) of
                            true -> xal_pf_check_entries(al_cdr(Ao), Me);
                            false -> al_car(Ao)
                        end,
                        case (not (Ae =:= ok)) of
                            true -> {values, Ae, nil, nil, nil, nil, nil};
                            false ->
                                RawSec = xal_read_input(KfR),
                                Sec = case al_truthy(RawSec) of
                                    true -> xal_trim_trail_lf(RawSec, al_len(RawSec));
                                    false -> nil
                                end,
                                CompSfp = case (al_truthy(RCp) andalso al_truthy(xal_pf_reg_ftype_p(al_at(RCp, 5)))) of
                                    true -> al_at(RCp, 4);
                                    false -> nil
                                end,
                                case ((Sec =:= nil orelse Sec =:= []) orelse (al_len(Sec) < 32)) of
                                    true -> {values, 'bad-key', nil, nil, nil, nil, nil};
                                    false -> case ((al_at(ROd, 0) =:= Me) andalso ((al_at(ROd, 2) band 18) =:= 0)) of
                                        true -> {values, ok, CdirR, KfR, Sec, al_vec([priv, OdR, ""]), CompSfp};
                                        false -> Mk = sys_exec(["/usr/bin/mktemp", "-d", "--", (OdR ++ "/.alien-xao.XXXXXXXX")], ""),
                                        case ((al_car(Mk) =:= 0) andalso (al_len(al_car(al_cdr(Mk))) > 1)) of
                                            true -> {values, ok, CdirR, KfR, Sec, al_vec([stage, xal_trim_trail_lf(al_car(al_cdr(Mk)), al_len(al_car(al_cdr(Mk))))]), CompSfp};
                                            false -> {values, 'bad-out', nil, nil, nil, nil, nil}
                                        end
                                    end
                                end
                        end
                    end
                end
            end
        end
    end.

%% Popcount one lowercase/uppercase ASCII hex nibble for `/proc/self/status` `Cpus_allowed:` masks, or -1 if invalid.
% local
% -spec xal_hex_popcnt(integer()) -> integer().
xal_hex_popcnt(C) ->
    V = case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> al_wrap((C - 87));
            false -> case ((C >= 65) andalso (C =< 70)) of
                true -> al_wrap((C - 55));
                false -> -1
            end
        end
    end,
    case (V < 0) of
        true -> -1;
        false -> al_wrap((al_wrap(((V band 1) + ((V bsr 1) band 1))) + al_wrap((((V bsr 2) band 1) + ((V bsr 3) band 1)))))
    end.

%% Count set bits in the `Cpus_allowed:` hex bitmask slice `txt[i..n)`, returning 0 on unexpected characters.
% local
% -spec xal_count_cpus_mask(string(), integer(), integer(), integer()) -> integer().
xal_count_cpus_mask(Txt, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            C = al_at(Txt, I),
            case ((C =:= 10) orelse (C =:= 13)) of
                true -> Acc;
                false -> case ((C =:= 44) orelse (C =:= 9) orelse (C =:= 32)) of
                    true -> xal_count_cpus_mask(Txt, al_wrap((I + 1)), N, Acc);
                    false -> Pc = xal_hex_popcnt(C),
                    case (Pc < 0) of
                        true -> 0;
                        false -> xal_count_cpus_mask(Txt, al_wrap((I + 1)), N, al_wrap((Acc + Pc)))
                    end
                end
            end
    end.

%% True when ASCII byte `c` is space, tab, LF, or CR.
% local
% -spec xal_cg_ws_p(integer()) -> boolean().
xal_cg_ws_p(C) ->
    ((C =:= 32) orelse (C =:= 9) orelse (C =:= 10) orelse (C =:= 13)).

%% Advance `i` past ASCII spaces and tabs in `txt[i..n)`.
% local
% -spec xal_cg_skip_hws(string(), integer(), integer()) -> integer().
xal_cg_skip_hws(Txt, I, N) ->
    case ((I < N) andalso ((al_at(Txt, I) =:= 32) orelse (al_at(Txt, I) =:= 9))) of
        true -> xal_cg_skip_hws(Txt, al_wrap((I + 1)), N);
        false -> I
    end.

%% Advance `i` past ASCII whitespace (space, tab, LF, CR) in `txt[i..n)`.
% local
% -spec xal_cg_skip_ws(string(), integer(), integer()) -> integer().
xal_cg_skip_ws(Txt, I, N) ->
    case ((I < N) andalso al_truthy(xal_cg_ws_p(al_at(Txt, I)))) of
        true -> xal_cg_skip_ws(Txt, al_wrap((I + 1)), N);
        false -> I
    end.

%% True when `txt[i..n)` holds only ASCII whitespace (rejecting malformed trailing tokens).
% local
% -spec xal_cg_trailing_ws_p(string(), integer(), integer()) -> boolean().
xal_cg_trailing_ws_p(Txt, I, N) ->
    (xal_cg_skip_ws(Txt, I, N) >= N).

%% Overflow-safe non-negative ASCII integer token parser returning `(cons val end-idx)`.
%% Returns `val >= 0` for exact values <= 10^16, `-2` for valid integers > 10^16 (no 61-bit wrap or BigInt), and `-1` if malformed.
% -spec xal_parse_u60_tok(string(), integer(), integer(), integer(), boolean(), boolean()) -> {integer(), integer()}.
xal_parse_u60_tok(Txt, I, N, Acc, Seen, Ov) ->
    case (I >= N) of
        true ->
            al_cons(case al_truthy(Seen) of
    true ->
        case al_truthy(Ov) of
            true -> -2;
            false -> Acc
        end;
    false -> -1
end, I);
        false ->
            C = al_at(Txt, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> case (al_truthy(Ov) orelse (Acc > 10000000000000000)) of
                    true -> xal_parse_u60_tok(Txt, al_wrap((I + 1)), N, Acc, true, true);
                    false ->
                        xal_parse_u60_tok(
                            Txt,
                            al_wrap((I + 1)),
                            N,
                            al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))),
                            true,
                            nil
                        )
                end;
                false -> case al_truthy(xal_cg_ws_p(C)) of
                    true -> al_cons(case al_truthy(Seen) of
    true ->
        case al_truthy(Ov) of
            true -> -2;
            false -> Acc
        end;
    false -> -1
end, I);
                    false -> al_cons(-1, I)
                end
            end
    end.

%% Parse one cgroup memory limit file (`memory.max` or `memory.limit_in_bytes`) as exact bytes (`>= 0`),
%% `-2` for valid overflow/unlimited values (> 10^16 bytes), or `-1` for `max`, empty, or malformed text.
% -spec xal_parse_cg_mem_bytes(string()) -> integer().
xal_parse_cg_mem_bytes(Txt) ->
    N = al_len(Txt),
    I0 = xal_cg_skip_ws(Txt, 0, N),
    case (I0 >= N) of
        true -> -1;
        false ->
            Pr = xal_parse_u60_tok(Txt, I0, N, 0, nil, nil),
            V = al_car(Pr),
            case ((not (V =:= -1)) andalso al_truthy(xal_cg_trailing_ws_p(Txt, al_cdr(Pr), N))) of
                true -> V;
                false -> -1
            end
    end.

%% Parse cgroup v2 `cpu.max` (`"<quota|max> <period>"`) into effective integer CPU count `>= 1`, or `-1` if unlimited/invalid.
%% Clamps zero or fractional (< 1 CPU) quotas to `1` and rejects period `<= 0` without dividing by zero.
% -spec xal_parse_cg2_cpu_max(string()) -> integer().
xal_parse_cg2_cpu_max(Txt) ->
    N = al_len(Txt),
    I0 = xal_cg_skip_ws(Txt, 0, N),
    case (I0 >= N) of
        true -> -1;
        false -> case ((al_wrap((I0 + 3)) =< N) andalso
            al_truthy(string_eq_at(Txt, I0, "max")) andalso
            ((al_wrap((I0 + 3)) =:= N) orelse al_truthy(xal_cg_ws_p(al_at(Txt, al_wrap((I0 + 3))))))) of
            true -> -1;
            false -> Qr = xal_parse_u60_tok(Txt, I0, N, 0, nil, nil),
            Qv = al_car(Qr),
            I1 = al_cdr(Qr),
            I2 = xal_cg_skip_hws(Txt, I1, N),
            case ((Qv =:= -1) orelse (I2 =:= I1) orelse (I2 >= N)) of
                true -> -1;
                false ->
                    Pr = xal_parse_u60_tok(Txt, I2, N, 0, nil, nil),
                    Pv = al_car(Pr),
                    case ((Pv =< 0) orelse (not al_truthy(xal_cg_trailing_ws_p(Txt, al_cdr(Pr), N)))) of
                        true -> -1;
                        false -> case (Qv =:= -2) of
                            true -> -1;
                            false -> Cpus = al_wrap(al_div(Qv, Pv)),
                            case (Cpus < 1) of
                                true -> 1;
                                false -> Cpus
                            end
                        end
                    end
            end
        end
    end.

%% Parse cgroup v1 `cpu.cfs_quota_us` and `cpu.cfs_period_us` texts into effective CPU count `>= 1`, or `-1` if unlimited/invalid.
%% Treats negative quotas (e.g. `-1`) and huge overflows as unlimited, clamps `0`/fractional quotas to `1`, and guards `period <= 0`.
% -spec xal_parse_cg1_cpu_quota(string(), string()) -> integer().
xal_parse_cg1_cpu_quota(Qtxt, Ptxt) ->
    Qn = al_len(Qtxt),
    Qi = xal_cg_skip_ws(Qtxt, 0, Qn),
    Pn = al_len(Ptxt),
    Pi = xal_cg_skip_ws(Ptxt, 0, Pn),
    case ((Qi >= Qn) orelse (Pi >= Pn)) of
        true -> -1;
        false -> case (al_at(Qtxt, Qi) =:= 45) of
            true -> -1;
            false -> Qr = xal_parse_u60_tok(Qtxt, Qi, Qn, 0, nil, nil),
            Qv = al_car(Qr),
            Pr = xal_parse_u60_tok(Ptxt, Pi, Pn, 0, nil, nil),
            Pv = al_car(Pr),
            case ((Qv =:= -1) orelse
                (Qv =:= -2) orelse
                (not al_truthy(xal_cg_trailing_ws_p(Qtxt, al_cdr(Qr), Qn)))) of
                true -> -1;
                false -> case ((Pv =< 0) orelse (not al_truthy(xal_cg_trailing_ws_p(Ptxt, al_cdr(Pr), Pn)))) of
                    true -> -1;
                    false -> Cpus = al_wrap(al_div(Qv, Pv)),
                    case (Cpus < 1) of
                        true -> 1;
                        false -> Cpus
                    end
                end
            end
        end
    end.

%% Trim trailing CR and `/` bytes from a cgroup relative path slice.
% local
% -spec xal_cg_trim_end(string(), integer()) -> integer().
xal_cg_trim_end(S, E) ->
    case ((E > 0) andalso
        ((al_at(S, al_wrap((E - 1))) =:= 13) orelse (al_at(S, al_wrap((E - 1))) =:= 47))) of
        true -> xal_cg_trim_end(S, al_wrap((E - 1)));
        false -> E
    end.

%% Sanitize a relative cgroup path from `/proc/self/cgroup` into `""` (root) or `"/..."`, returning nil on traversal/NUL.
% -spec xal_cg_sanitize_path(string()) -> string() | nil.
xal_cg_sanitize_path(Raw) ->
    E = xal_cg_trim_end(Raw, al_len(Raw)),
    P = al_sub(Raw, 0, E),
    case (E =:= 0) of
        true -> "";
        false -> case (not (al_at(P, 0) =:= 47)) of
            true -> nil;
            false -> case (bytes_find_byte(P, 0, 0) >= 0) of
                true -> nil;
                false -> case ((P =:= "/..") orelse
                    (string_find(P, "/../", 0) >= 0) orelse
                    ((E >= 3) andalso al_truthy(string_eq_at(P, al_wrap((E - 3)), "/..")))) of
                    true -> nil;
                    false -> P
                end
            end
        end
    end.

%% True when comma-separated cgroup v1 controller list `ctrls[i..n)` contains an exact match for `want`.
% local
% -spec xal_cg_ctrl_has_p(string(), integer(), integer(), string()) -> boolean().
xal_cg_ctrl_has_p(Ctrls, I, N, Want) ->
    case (I >= N) of
        true -> nil;
        false ->
            Cm = bytes_find_byte(Ctrls, I, 44),
            End = case (Cm < 0) of
                true -> N;
                false -> Cm
            end,
            case ((al_wrap((End - I)) =:= al_len(Want)) andalso al_truthy(string_eq_at(Ctrls, I, Want))) of
                true -> true;
                false -> case (Cm < 0) of
                    true -> nil;
                    false -> xal_cg_ctrl_has_p(Ctrls, al_wrap((Cm + 1)), N, Want)
                end
            end
    end.

%% Extract the sanitized cgroup v2 (`0::`) relative path from `/proc/self/cgroup` text, or nil if absent/invalid.
% -spec xal_cg_find_v2_path(string()) -> string() | nil.
xal_cg_find_v2_path(Txt) ->
    Pos = case al_truthy(string_eq_at(Txt, 0, "0::")) of
        true -> 0;
        false ->
            P = string_find(Txt, "\n0::", 0),
            case (P < 0) of
                true -> -1;
                false -> al_wrap((P + 1))
            end
    end,
    case (Pos < 0) of
        true -> nil;
        false ->
            St = al_wrap((Pos + 3)),
            Nl = bytes_find_byte(Txt, St, 10),
            xal_cg_sanitize_path(
                al_sub(Txt, St, case (Nl < 0) of
                    true -> al_len(Txt);
                    false -> Nl
                end)
            )
    end.

%% Scan `/proc/self/cgroup` lines `i..n` for a cgroup v1 hierarchy line naming controller `ctrl`, returning its sanitized path or nil.
% -spec xal_cg_find_v1_path_loop(string(), integer(), integer(), string()) -> string() | nil.
xal_cg_find_v1_path_loop(Txt, I, N, Ctrl) ->
    case (I >= N) of
        true -> nil;
        false ->
            Nl = bytes_find_byte(Txt, I, 10),
            Le = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            C1 = bytes_find_byte(Txt, I, 58),
            C2 = case ((C1 > I) andalso (C1 < Le)) of
                true -> bytes_find_byte(Txt, al_wrap((C1 + 1)), 58);
                false -> -1
            end,
            case ((C2 > C1) andalso
                (C2 < Le) andalso
                (not ((al_wrap((C1 - I)) =:= 1) andalso (al_at(Txt, I) =:= 48))) andalso
                al_truthy(xal_cg_ctrl_has_p(Txt, al_wrap((C1 + 1)), C2, Ctrl))) of
                true -> xal_cg_sanitize_path(al_sub(Txt, al_wrap((C2 + 1)), Le));
                false -> xal_cg_find_v1_path_loop(Txt, Nxt, N, Ctrl)
            end
    end.

%% Extract the sanitized cgroup v1 relative path for controller `ctrl` from `/proc/self/cgroup` text, or nil if absent.
% -spec xal_cg_find_v1_path(string(), string()) -> string() | nil.
xal_cg_find_v1_path(Txt, Ctrl) ->
    xal_cg_find_v1_path_loop(Txt, 0, al_len(Txt), Ctrl).

%% Read one cgroup memory limit file as exact bytes (`>= 0`), or `-1` for `max`, overflow (> 10^16 B), missing, or bad text.
% local
% !caps: (!fs-ro !try)
% -spec xal_cg_read_mem_limit(string()) -> integer().
xal_cg_read_mem_limit(Path) ->
    R = al_try(fun() -> read_file(Path) end),
    case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
        true ->
            V = xal_parse_cg_mem_bytes(al_at(R, 1)),
            case (V >= 0) of
                true -> V;
                false -> -1
            end;
        false -> -1
    end.

%% Drop the last `/` component of cgroup path `cg`, reaching "" at the root.
% local
% -spec xal_cg_parent(string()) -> string().
xal_cg_parent(Cg) ->
    Sl = xal_xif_last_slash(Cg, 0, al_len(Cg), -1),
    case (Sl =< 0) of
        true -> "";
        false -> al_sub(Cg, 0, Sl)
    end.

%% Smallest finite cgroup memory limit (`base + cg + "/" + fname`) from `cg` up to root, or `-1`.
% local
% !caps: (!fs-ro !try)
% -spec xal_cg_mem_walk(string(), string(), string(), integer()) -> integer().
xal_cg_mem_walk(Base, Cg, Fname, Best) ->
    V = xal_cg_read_mem_limit((Base ++ Cg ++ "/" ++ Fname)),
    Nb = case ((V >= 0) andalso ((Best < 0) orelse (V < Best))) of
        true -> V;
        false -> Best
    end,
    case (Cg =:= "") of
        true -> Nb;
        false -> xal_cg_mem_walk(Base, xal_cg_parent(Cg), Fname, Nb)
    end.

%% Smallest finite cgroup v2 `cpu.max` CPU count (`>= 1`) from `cg` up to root, or `-1`.
% local
% !caps: (!fs-ro !try)
% -spec xal_cg2_cpu_walk(string(), integer()) -> integer().
xal_cg2_cpu_walk(Cg, Best) ->
    R = al_try(fun() -> read_file(("/sys/fs/cgroup" ++ Cg ++ "/cpu.max")) end),
    V = case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
        true -> xal_parse_cg2_cpu_max(al_at(R, 1));
        false -> -1
    end,
    Nb = case ((V >= 1) andalso ((Best < 1) orelse (V < Best))) of
        true -> V;
        false -> Best
    end,
    case (Cg =:= "") of
        true -> Nb;
        false -> xal_cg2_cpu_walk(xal_cg_parent(Cg), Nb)
    end.

%% Smallest finite cgroup v1 `cpu.cfs_quota_us` / `cpu.cfs_period_us` CPU count (`>= 1`) from `cg` up to root, or `-1`.
% local
% !caps: (!fs-ro !try)
% -spec xal_cg1_cpu_walk(string(), string(), integer()) -> integer().
xal_cg1_cpu_walk(Base, Cg, Best) ->
    Rq = al_try(fun() -> read_file((Base ++ Cg ++ "/cpu.cfs_quota_us")) end),
    Rp = case ((al_at(Rq, 0) =:= ok) andalso is_list(al_at(Rq, 1))) of
        true -> al_try(fun() -> read_file((Base ++ Cg ++ "/cpu.cfs_period_us")) end);
        false -> al_vec([err, ""])
    end,
    V = case ((al_at(Rq, 0) =:= ok) andalso
        is_list(al_at(Rq, 1)) andalso
        (al_at(Rp, 0) =:= ok) andalso
        is_list(al_at(Rp, 1))) of
        true -> xal_parse_cg1_cpu_quota(al_at(Rq, 1), al_at(Rp, 1));
        false -> -1
    end,
    Nb = case ((V >= 1) andalso ((Best < 1) orelse (V < Best))) of
        true -> V;
        false -> Best
    end,
    case (Cg =:= "") of
        true -> Nb;
        false -> xal_cg1_cpu_walk(Base, xal_cg_parent(Cg), Nb)
    end.

%% Effective `(cons mem-kb cpu-quota)` from cgroup v2 (`memory.max`, `cpu.max`) with cgroup v1 fallback, or `(-1 . -1)`.
% local
% !caps: (!fs-ro !try)
% -spec xal_cg_limits() -> {integer(), integer()}.
xal_cg_limits() ->
    R = al_try(fun() -> read_file("/proc/self/cgroup") end),
    case (not ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1)))) of
        true -> al_cons(-1, -1);
        false ->
            Txt = al_at(R, 1),
            V2 = xal_cg_find_v2_path(Txt),
            M2 = case (V2 =:= nil orelse V2 =:= []) of
                true -> -1;
                false -> xal_cg_mem_walk("/sys/fs/cgroup", V2, "memory.max", -1)
            end,
            C2 = case (V2 =:= nil orelse V2 =:= []) of
                true -> -1;
                false -> xal_cg2_cpu_walk(V2, -1)
            end,
            M1 = case (M2 >= 0) of
                true -> M2;
                false ->
                    Mp = xal_cg_find_v1_path(Txt, "memory"),
                    case (Mp =:= nil orelse Mp =:= []) of
                        true -> -1;
                        false -> xal_cg_mem_walk("/sys/fs/cgroup/memory", Mp, "memory.limit_in_bytes", -1)
                    end
            end,
            C1 = case (C2 >= 1) of
                true -> C2;
                false ->
                    Cp = xal_cg_find_v1_path(Txt, "cpu"),
                    case (Cp =:= nil orelse Cp =:= []) of
                        true -> -1;
                        false ->
                            Q0 = xal_cg1_cpu_walk("/sys/fs/cgroup/cpu", Cp, -1),
                            case (Q0 >= 1) of
                                true -> Q0;
                                false -> xal_cg1_cpu_walk("/sys/fs/cgroup/cpu,cpuacct", Cp, -1)
                            end
                    end
            end,
            al_cons(case (M1 < 0) of
    true -> -1;
    false -> al_wrap(al_div(M1, 1024))
end, C1)
    end.

%% Return the byte offset right after line-anchored `key` in `txt` (at offset 0 or after `\n`), or `-1`.
% local
% -spec xal_find_line_val_pos(string(), string()) -> integer().
xal_find_line_val_pos(Txt, Key) ->
    case al_truthy(string_eq_at(Txt, 0, Key)) of
        true -> al_len(Key);
        false ->
            P = string_find(Txt, ("\n" ++ Key), 0),
            case (P < 0) of
                true -> -1;
                false -> al_wrap((al_wrap((P + 1)) + al_len(Key)))
            end
    end.

%% Pure worker-count computation combining CPU affinity (`ncpu`), host `MemAvailable:` KiB (`avail-kb`, `-2` = >10^16, `-1` = unknown),
%% cgroup memory KiB (`cg-mem-kb`, `-1` = none), and cgroup CPU quota (`cg-cpu`, `-1` = none); always returns `1..12`.
% -spec xal_compute_default_workers(integer(), integer(), integer(), integer()) -> integer().
xal_compute_default_workers(Ncpu, AvailKb, CgMemKb, CgCpu) ->
    EffMem = case (CgMemKb >= 0) of
        true -> case ((AvailKb =:= -1) orelse (AvailKb =:= -2) orelse (CgMemKb < AvailKb)) of
            true -> CgMemKb;
            false -> AvailKb
        end;
        false -> AvailKb
    end,
    Cap = case ((EffMem =:= -2) orelse (EffMem >= 16777216)) of
        true -> 12;
        false -> 4
    end,
    BaseCpu = case (Ncpu =< 0) of
        true -> 4;
        false -> Ncpu
    end,
    EffCpu = case ((CgCpu >= 1) andalso (CgCpu < BaseCpu)) of
        true -> CgCpu;
        false -> BaseCpu
    end,
    Res = case (EffCpu > Cap) of
        true -> Cap;
        false -> EffCpu
    end,
    case (Res < 1) of
        true -> 1;
        false -> Res
    end.

%% Auto-scale default `--workers 0` from `/proc/self/status` `Cpus_allowed:`, `/proc/meminfo` `MemAvailable:`,
%% and cgroup v2/v1 CPU & memory limits; always clamped to `1..12` (or `1..4` under < 16 GiB).
% !caps: (!fs-ro !try)
% -spec xal_default_workers() -> integer().
xal_default_workers() ->
    Rs = al_try(fun() -> read_file("/proc/self/status") end),
    Ncpu = case ((al_at(Rs, 0) =:= ok) andalso is_list(al_at(Rs, 1))) of
        true ->
            Txt = al_at(Rs, 1),
            Pos = xal_find_line_val_pos(Txt, "Cpus_allowed:"),
            case (Pos < 0) of
                true -> 0;
                false -> xal_count_cpus_mask(Txt, Pos, al_len(Txt), 0)
            end;
        false -> 0
    end,
    Rm = al_try(fun() -> read_file("/proc/meminfo") end),
    Avail = case ((al_at(Rm, 0) =:= ok) andalso is_list(al_at(Rm, 1))) of
        true ->
            Txt_1 = al_at(Rm, 1),
            Pos_1 = xal_find_line_val_pos(Txt_1, "MemAvailable:"),
            case (Pos_1 < 0) of
                true -> -1;
                false ->
                    St = xal_cg_skip_hws(Txt_1, Pos_1, al_len(Txt_1)),
                    al_car(xal_parse_u60_tok(Txt_1, St, al_len(Txt_1), 0, nil, nil))
            end;
        false -> -1
    end,
    Cg = xal_cg_limits(),
    xal_compute_default_workers(Ncpu, Avail, al_car(Cg), al_cdr(Cg)).

%% Deduplicate path list `xs` preserving first-seen order so `/usr/bin/stat` never stats shared ancestors repeatedly.
% local
% -spec xal_dedup_paths(xal_strlist(), xal_strset(), xal_strlist()) -> xal_strlist().
xal_dedup_paths(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Xs),
            case maps:is_key(P, Seen) of
                true -> xal_dedup_paths(al_cdr(Xs), Seen, Acc);
                false -> xal_dedup_paths(al_cdr(Xs), al_put(Seen, P, true), al_cons(P, Acc))
            end
    end.

%% Zip unique paths `ps` with their `/usr/bin/stat` output lines `ls` into a path -> line map.
% local
% -spec xal_zip_stat_map(xal_strlist(), xal_strlist(), #{string() => string()}) -> #{string() => string()}.
xal_zip_stat_map(Ps, Ls, Acc) ->
    case ((Ps =:= nil orelse Ps =:= []) orelse (Ls =:= nil orelse Ls =:= [])) of
        true -> Acc;
        false -> xal_zip_stat_map(al_cdr(Ps), al_cdr(Ls), al_put(Acc, al_car(Ps), al_car(Ls)))
    end.

%% Reconstruct stat lines in exact `all-p` order from deduplicated map `smap` (nil if any lookup fails).
% local
% -spec xal_expand_stat_lines(xal_strlist(), #{string() => string()}, xal_strlist()) -> any().
xal_expand_stat_lines(Ps, Smap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ln = maps:get(al_car(Ps), Smap, nil),
            case (Ln =:= nil orelse Ln =:= []) of
                true -> nil;
                false -> xal_expand_stat_lines(al_cdr(Ps), Smap, al_cons(Ln, Acc))
            end
    end.

%% Zero-shell Linux fast-path preflight using one direct deduplicated `/usr/bin/stat` call (plus optional direct `mktemp -d` if `odir` is shared).
%% Returns `(values status private-dir key-path secret stage-info comp-sfp)`.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_preflight_linux_fast(string(), string(), string(), string(), string(), string(), any(), string()) -> any().
xal_preflight_linux_fast(CdirClean, CdirR, RawKd, KdirR, KfR, OdR, CompR, Me) ->
    Rd = al_try(fun() -> sys_readdir(CdirR) end),
    BadPfx = (((not (CdirR =:= CdirClean)) andalso (not al_null(xal_path_symlink_hit(CdirR)))) orelse
        (not al_null(xal_path_symlink_hit(RawKd))) orelse
        ((not (KdirR =:= RawKd)) andalso (not al_null(xal_path_symlink_hit(KdirR))))),
    case (al_truthy(BadPfx) orelse (not (al_at(Rd, 0) =:= ok))) of
        true -> {values, fallback, nil, nil, nil, nil, nil};
        false ->
            Ents = al_at(Rd, 1),
            {values, NeedTmp, NeedOld} = xal_scan_reap_needs_loop(Ents, nil, nil),
            case (al_truthy(NeedTmp) orelse al_truthy(NeedOld)) of
                true -> {values, fallback, nil, nil, nil, nil, nil};
                false ->
                    AncC = xal_ancestors_list(CdirR, nil),
                    AncK = xal_ancestors_list(KdirR, nil),
                    AncO = xal_ancestors_list(OdR, nil),
                    Epaths = xal_join_dir_entries(CdirR, Ents, nil),
                    HasC = (is_list(CompR) andalso (al_len(CompR) > 0)),
                    Core = case al_truthy(HasC) of
                        true -> [CdirR, KdirR, KfR, OdR, CompR];
                        false -> [CdirR, KdirR, KfR, OdR]
                    end,
                    AllP = (Core ++ (AncC ++ (AncK ++ (AncO ++ Epaths)))),
                    UniqP = xal_dedup_paths(AllP, #{}, nil),
                    Ulines = xal_stat_linux_batched(UniqP, nil),
                    Lines = case (Ulines =:= nil orelse Ulines =:= []) of
                        true -> nil;
                        false -> xal_expand_stat_lines(AllP, xal_zip_stat_map(UniqP, Ulines, #{}), nil)
                    end,
                    case (Lines =:= nil orelse Lines =:= []) of
                        true -> {values, fallback, nil, nil, nil, nil, nil};
                        false ->
                            xal_preflight_linux_verify(
                                CdirR,
                                KfR,
                                OdR,
                                Me,
                                HasC,
                                xal_list_len(AncC),
                                xal_list_len(AncK),
                                xal_list_len(AncO),
                                Lines
                            )
                    end
            end
    end.

%% Combined fast-path preflight verifying cache-dir, key-file, cache entries, out-dir ancestors, and optional compiler stat fp.
%% Uses direct zero-shell `/usr/bin/stat` on Linux and falls back to the portable POSIX shell script on macOS/reap/UPG cases.
% local
% !caps: (!fs-ro !exec !try)
xal_preflight_build_ex(CacheDir, OutElf, CompR) ->
    case ((CacheDir =:= nil orelse CacheDir =:= []) orelse
        (al_len(CacheDir) =:= 0) orelse
        al_truthy(xal_has_bad_ctrl_p(CacheDir)) orelse
        (not al_null(xal_path_symlink_hit(CacheDir)))) of
        true -> {values, 'bad-cache', nil, nil, nil, nil, nil};
        false ->
            EnvBuf = xal_read_proc_env(),
            CdirClean = xal_strip_trail_slashes(CacheDir),
            CdirLst = xal_lstat_or_err(CdirClean),
            case (EnvBuf =:= nil orelse EnvBuf =:= []) of
                true -> {values, fallback, nil, nil, nil, nil, nil};
                false -> case ((CdirLst =:= err) orelse
                    (al_truthy(CdirLst) andalso ((al_nth(2, CdirLst) band 61440) =:= 40960))) of
                    true -> {values, 'bad-cache', nil, nil, nil, nil, nil};
                    false -> {values, RawKf, _ExpKf} = xal_default_key_from_env(EnvBuf),
                    RawKd = case (al_truthy(RawKf) andalso (al_len(RawKf) > 1) andalso (al_at(RawKf, 0) =:= 47)) of
                        true -> xal_strip_trail_slashes(xal_path_dirname(RawKf));
                        false -> nil
                    end,
                    RawOd = xal_path_dirname(OutElf),
                    CdirR = case (al_truthy(CdirLst) andalso al_truthy(al_nth(3, CdirLst))) of
                        true -> xal_realpath_missing(CdirClean);
                        false -> nil
                    end,
                    KdLst = case al_truthy(RawKd) of
                        true -> xal_lstat_quiet(RawKd);
                        false -> nil
                    end,
                    KdSym = case al_truthy(KdLst) of true -> ((al_nth(2, KdLst) band 61440) =:= 40960); false -> nil end,
                    KdirR = case (al_truthy(KdLst) andalso al_truthy(al_nth(3, KdLst)) andalso (not al_truthy(KdSym))) of
                        true -> xal_realpath_missing(RawKd);
                        false -> nil
                    end,
                    KfR = case al_truthy(KdirR) of
                        true -> xal_path_join(KdirR, xal_path_basename(RawKf));
                        false -> nil
                    end,
                    KfLst = case al_truthy(KfR) of
                        true -> xal_lstat_quiet(KfR);
                        false -> nil
                    end,
                    OdR = xal_realpath_missing(RawOd),
                    OdSt = case al_truthy(OdR) of
                        true -> xal_stat_quiet(OdR);
                        false -> nil
                    end,
                    case al_truthy(KdSym) of
                        true -> {values, 'bad-key', nil, nil, nil, nil, nil};
                        false -> case ((CdirR =:= nil orelse CdirR =:= []) orelse
                            (KdirR =:= nil orelse KdirR =:= []) orelse
                            (KfR =:= nil orelse KfR =:= []) orelse
                            (KfLst =:= nil orelse KfLst =:= []) orelse
                            (not ((al_nth(2, KfLst) band 61440) =:= 32768)) orelse
                            (OdR =:= nil orelse OdR =:= []) orelse
                            (OdSt =:= nil orelse OdSt =:= []) orelse
                            (not al_truthy(al_nth(3, OdSt)))) of
                            true -> {values, fallback, nil, nil, nil, nil, nil};
                            false -> Me = xal_read_proc_euid(),
                            case is_list(Me) of
                                true ->
                                    {values, Lst, Ldir, Lkp, Lsec, Lsinfo, Lcfp} = xal_preflight_linux_fast(CdirClean, CdirR, RawKd, KdirR, KfR, OdR, CompR, Me),
                                    case (not (Lst =:= fallback)) of
                                        true -> {values, Lst, Ldir, Lkp, Lsec, Lsinfo, Lcfp};
                                        false -> xal_preflight_build_sh(CdirClean, CdirR, RawKd, KdirR, KfR, OdR)
                                    end;
                                false -> xal_preflight_build_sh(CdirClean, CdirR, RawKd, KdirR, KfR, OdR)
                            end
                        end
                    end
                end
            end
    end.

%% Single-shell portable preflight fallback (used on macOS/BSD, UPG ancestors, reaping, or concurrent stat races).
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_preflight_build_sh(string(), string(), string(), string(), string(), string()) -> any().
xal_preflight_build_sh(CdirClean, CdirR, RawKd, KdirR, KfR, OdR) ->
    {values, NeedTmp, NeedOld} = xal_cache_reap_needs(CdirR),
    Script = ("set -eu; umask 077; LC_ALL=C; export LC_ALL; " ++ "rc=$1; cdir=$2; rkd=$3; kdir=$4; kf=$5; odir=$6; " ++ xal_bsd_host_script() ++ xal_chk_pfx_script() ++ xal_sh_me_script() ++ xal_pgsafe_defs_script() ++ "chk_pfx \"$rc\" && { [ \"$rc\" = \"$cdir\" ] || chk_pfx \"$cdir\"; } || exit 11; " ++ "[ ! -L \"$rc\" ] && [ -d \"$cdir\" ] && [ ! -L \"$cdir\" ] || exit 11; " ++ "[ ! -L \"$rkd\" ] && [ -d \"$kdir\" ] && [ ! -L \"$kdir\" ] && [ -f \"$kf\" ] && [ ! -L \"$kf\" ] || exit 12; " ++ "[ -d \"$odir\" ] && [ ! -L \"$odir\" ] || exit 10; " ++ "set -- \"$cdir\" \"$kdir\" \"$kf\" \"$odir\"; " ++ "_n_c=0; _p=$cdir; while :; do set -- \"$@\" \"$_p\"; _n_c=$((_n_c+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " ++ "_n_k=0; _p=$kdir; while :; do set -- \"$@\" \"$_p\"; _n_k=$((_n_k+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " ++ "_n_o=0; _p=$odir; while :; do set -- \"$@\" \"$_p\"; _n_o=$((_n_o+1)); [ \"$_p\" != / ] || break; _p=${_p%/*}; _p=${_p:-/}; done; " ++ "_n_e=0; _over=0; " ++ "for _e in \"$cdir\"/* \"$cdir\"/.[!.]* \"$cdir\"/..?*; do " ++ "case \"${_e##*/}\" in '*'|'.[!.]*'|'..?*') [ -e \"$_e\" ] || [ -L \"$_e\" ] || continue;; esac; " ++ "_n_e=$((_n_e+1)); if [ \"$_n_e\" -gt 200 ]; then _over=1; break; fi; " ++ "set -- \"$@\" \"$_e\"; done; " ++ "if [ \"$_over\" -eq 1 ]; then exit 10; fi; " ++ "_st=$(/usr/bin/stat -c '%u %a %h %F' -- \"$@\" 2>/dev/null) || exit 10; " ++ "_nl=$(printf '\\n_'); _nl=${_nl%_}; " ++ "_k=0; _e1=$((4+_n_c)); _e2=$((_e1+_n_k)); _e3=$((_e2+_n_o)); _ou=; _oa=; " ++ "chk_anc() { [ \"$_f\" = directory ] || exit $2; " ++ "[ \"$_u\" = \"$me\" ] || [ \"$_u\" = 0 ] || exit $2; " ++ "[ $((0$_a & 022)) -eq 0 ] || [ $((0$_a & 01000)) -ne 0 ] || pgsafe \"$1\" \"$_a\" || exit $2; }; " ++ "set -f; IFS=$_nl; for _ln in $_st; do _k=$((_k+1)); [ $# -gt 0 ] || exit 10; " ++ "_u=${_ln%% *}; _r=${_ln#* }; _a=${_r%% *}; _r=${_r#* }; _h=${_r%% *}; _f=${_r#* }; " ++ "if [ \"$_k\" -eq 1 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && { [ \"$_a\" = 700 ] || [ \"$_a\" = 2700 ]; } || exit 11; " ++ "elif [ \"$_k\" -eq 2 ]; then [ \"$_f\" = directory ] && [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] || exit 12; " ++ "elif [ \"$_k\" -eq 3 ]; then [ \"$_u\" = \"$me\" ] && [ $((0$_a & 077)) -eq 0 ] && [ \"$_h\" = 1 ] && " ++ "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 12; " ++ "elif [ \"$_k\" -eq 4 ]; then [ \"$_f\" = directory ] || exit 13; _ou=$_u; _oa=$_a; " ++ "elif [ \"$_k\" -le \"$_e1\" ]; then chk_anc \"$1\" 11; " ++ "elif [ \"$_k\" -le \"$_e2\" ]; then chk_anc \"$1\" 12; " ++ "elif [ \"$_k\" -le \"$_e3\" ]; then chk_anc \"$1\" 13; " ++ "else [ \"$_u\" = \"$me\" ] && [ $((0$_a & 022)) -eq 0 ] && [ \"$_h\" = 1 ] && " ++ "{ [ \"$_f\" = 'regular file' ] || [ \"$_f\" = 'regular empty file' ]; } || exit 11; fi; " ++ "shift; done; unset IFS; set +f; " ++ "[ \"$_k\" -eq $((_e3+_n_e)) ] && [ $# -eq 0 ] || exit 10; " ++ "directory=$cdir; " ++ case al_truthy(NeedTmp) of
    true -> xal_reap_stale_tmps_script();
    false -> ""
end ++ case al_truthy(NeedOld) of
    true -> xal_reap_old_format_script();
    false -> ""
end ++ "if [ \"$_ou\" = \"$me\" ] && [ $((0$_oa & 022)) -eq 0 ]; then " ++ "printf 'P%s' \"$odir\"; " ++ "else _sd=$(/usr/bin/mktemp -d -- \"$odir/.alien-xao.XXXXXXXX\") || exit 13; printf 'S%s' \"$_sd\"; fi"),
    Res = sys_exec(["/bin/sh", "-c", Script, "_", CdirClean, CdirR, RawKd, KdirR, KfR, OdR], ""),
    Rc = al_car(Res),
    Out = al_car(al_cdr(Res)),
    case (Rc =:= 11) of
        true -> {values, 'bad-cache', nil, nil, nil, nil, nil};
        false -> case (Rc =:= 12) of
            true -> {values, 'bad-key', nil, nil, nil, nil, nil};
            false -> case (Rc =:= 13) of
                true -> {values, 'bad-out', nil, nil, nil, nil, nil};
                false -> case ((not (Rc =:= 0)) orelse (al_len(Out) < 2)) of
                    true -> {values, fallback, nil, nil, nil, nil, nil};
                    false -> RawSec = xal_read_input(KfR),
                    Sec = case al_truthy(RawSec) of
                        true -> xal_trim_trail_lf(RawSec, al_len(RawSec));
                        false -> nil
                    end,
                    Tag = al_at(Out, 0),
                    Spath = al_sub(Out, 1, al_len(Out)),
                    Sinfo = case (Tag =:= 80) of
                        true -> al_vec([priv, Spath, ""]);
                        false -> al_vec([stage, Spath])
                    end,
                    case ((Sec =:= nil orelse Sec =:= []) orelse (al_len(Sec) < 32)) of
                        true ->
                            xal_cleanup_stage_info(Sinfo),
                            {values, 'bad-key', nil, nil, nil, nil, nil};
                        false -> {values, ok, CdirR, KfR, Sec, Sinfo, nil}
                    end
                end
            end
        end
    end.

%% Single-shell/native combined fast-path preflight verifying cache-dir, key-file, cache entries, and out-dir ancestors.
%% Returns (values status private-dir key-path secret stage-info) where status is 'ok, 'fallback, 'bad-cache, 'bad-key, or 'bad-out.
% !caps: (!fs-ro !exec !try)
xal_preflight_build(CacheDir, OutElf) ->
    {values, St, Dir, Kp, Sec, Sinfo, _Cfp} = xal_preflight_build_ex(CacheDir, OutElf, nil),
    {values, St, Dir, Kp, Sec, Sinfo}.

%% Diagnose a --cache-dir that exists but cannot be searched, or that sits below a directory that cannot be searched,
%% returning a clear error string (nil when the directory is accessible or does not exist yet).
% !caps: (!fs-ro !try)
% -spec xal_cache_dir_access_err(string()) -> any().
xal_cache_dir_access_err(CacheDir) ->
    C = xal_strip_trail_slashes(CacheDir),
    St = xal_lstat_or_err(C),
    case (St =:= err) of
        true -> ("Cannot access XAO cache directory (permission denied or not a directory): " ++ CacheDir);
        false -> case (al_truthy(St) andalso
            al_truthy(al_nth(3, St)) andalso
            (xal_lstat_or_err(xal_path_join(C, ".")) =:= err)) of
            true -> ("Cannot access XAO cache directory (permission denied): " ++ CacheDir);
            false -> nil
        end
    end.

%% Encode typechecking, verification, float contraction, `-O2`, `--acr`/`--acr-coop`, and AArch64 LSE into the cache key.
% -spec xal_compiler_build_mode_ex(string(), boolean(), string(), boolean(), string(), string()) -> string().
xal_compiler_build_mode_ex(TcMode, VerifyIr, Fpc, O2, AcrMode, A64Lse) ->
    M0 = xal_compiler_build_mode(TcMode, VerifyIr, Fpc),
    M1 = case al_truthy(O2) of
        true -> (M0 ++ "+O2");
        false -> M0
    end,
    M2 = case (AcrMode =:= "acr") of
        true -> (M1 ++ "+acr");
        false -> case (AcrMode =:= "acr-coop") of
            true -> (M1 ++ "+acr-coop");
            false -> M1
        end
    end,
    xal_compiler_build_mode_lse(M2, A64Lse).

%% Detect the `+O2` optimization suffix in a compiler build mode.
% -spec xal_o2_mode_p(string()) -> boolean().
xal_o2_mode_p(Mode) ->
    (string_find(Mode, "+O2", 0) >= 0).

%% Recover the ACR runtime mode (`"acr-coop"`, `"acr"`, or `""`) from a compiler build mode.
% -spec xal_acr_mode_of(string()) -> string().
xal_acr_mode_of(Mode) ->
    case (string_find(Mode, "+acr-coop", 0) >= 0) of
        true -> "acr-coop";
        false -> case (string_find(Mode, "+acr", 0) >= 0) of
            true -> "acr";
            false -> ""
        end
    end.

%% Recover the AArch64 LSE override flag (`"--no-a64-lse"`, `"--a64-lse"`, or `nil`) from a compiler build mode.
% local
% -spec xal_a64_lse_dd_flag(string()) -> any().
xal_a64_lse_dd_flag(Mode) ->
    case (string_find(Mode, "+no-a64-lse", 0) >= 0) of
        true -> "--no-a64-lse";
        false -> case (string_find(Mode, "+a64-lse", 0) >= 0) of
            true -> "--a64-lse";
            false -> nil
        end
    end.

%% Recover the AArch64 dotprod override flag (`"--no-a64-dotprod"`, `"--a64-dotprod"`, or `nil`) from a build mode.
% local
% -spec xal_a64_dp_dd_flag(string()) -> any().
xal_a64_dp_dd_flag(Mode) ->
    case (string_find(Mode, "+no-a64-dotprod", 0) >= 0) of
        true -> "--no-a64-dotprod";
        false -> case (string_find(Mode, "+a64-dotprod", 0) >= 0) of
            true -> "--a64-dotprod";
            false -> nil
        end
    end.

%% Compiler flags after `--` forwarded to user and stdlib compilation jobs (`--verify-ir` first for `xa-cli-verify-ir-p`).
% -spec xal_build_dd_flags_ext(string()) -> xal_strlist().
xal_build_dd_flags_ext(Mode) ->
    Acr = xal_acr_mode_of(Mode),
    Lse = xal_a64_lse_dd_flag(Mode),
    Dp = xal_a64_dp_dd_flag(Mode),
    (case al_truthy(xal_verify_ir_mode_p(Mode)) of
    true -> ["--verify-ir"];
    false -> nil
end ++ (case (string_find(Mode, "+fp-contract=fast", 0) >= 0) of
    true -> ["--fp-contract=fast"];
    false -> nil
end ++ (case al_truthy(xal_o2_mode_p(Mode)) of
    true -> ["-O2"];
    false -> nil
end ++ (case (Acr =:= "acr") of
    true -> ["--acr"];
    false -> case (Acr =:= "acr-coop") of
        true -> ["--acr-coop"];
        false -> nil
    end
end ++ (case al_truthy(Lse) of
    true -> [Lse];
    false -> nil
end ++ case al_truthy(Dp) of
    true -> [Dp];
    false -> nil
end))))).

%% Derive the exact compiler cache key directly from a 32-byte raw SHA-256 digest (identical to `xal-compiler-cache-key-tc`).
% local
% -spec xal_compiler_cache_key_sha(string(), string(), string()) -> string().
xal_compiler_cache_key_sha(Target, TcMode, RawSha) ->
    case ((TcMode =:= nil orelse TcMode =:= []) orelse (TcMode =:= "")) of
        true -> xal_hash16_multi([xal_cache_format_ver(), Target, RawSha]);
        false -> xal_hash16_multi([xal_cache_format_ver(), Target, ("tc:" ++ TcMode), RawSha])
    end.

%% Query one Linux path's `dev:ino:size:mtime_ns:ctime_ns:mode_hex` stat fingerprint via direct `/usr/bin/stat`, or nil.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_stat_fp_one(string()) -> any().
xal_stat_fp_one(Path) ->
    Ex = sys_exec(["/usr/bin/stat", "-c", "%d:%i:%s:%y:%z:%f", "--", Path], ""),
    case (al_car(Ex) =:= 0) of
        true ->
            Out = al_car(al_cdr(Ex)),
            S = xal_trim_trail_lf(Out, al_len(Out)),
            case (al_len(S) > 0) of
                true -> S;
                false -> nil
            end;
        false -> nil
    end.

%% Resolve the compiler's 32-byte raw SHA-256 digest via an HMAC-authenticated sidecar keyed by `(canon-path, stat-fp)`
%% to avoid re-reading and hashing the 32 MiB compiler binary on warm links; returns `(values raw-sha bytes-or-nil err)`.
% local
% !caps: (!io !fs !try)
% -spec xal_resolve_comp_sha(string(), string(), string(), any(), any()) -> any().
xal_resolve_comp_sha(CacheDir, Secret, CompilerBin, CompR, CompSfp) ->
    CompSt0 = case is_list(CompR) of
        true -> xal_stat_quiet(CompR);
        false -> nil
    end,
    CanFp = (is_list(CompR) andalso is_list(CompSfp) andalso (not (CompSt0 =:= nil orelse CompSt0 =:= []))),
    FpPath = case al_truthy(CanFp) of
        true -> xal_path_join(CacheDir, ("_compfp_" ++ xal_hash16_multi(["comp-fp-v1", CompR, CompSfp]) ++ ".fp"));
        false -> nil
    end,
    Hit = case al_truthy(FpPath) of
        true -> xal_read_authentic(Secret, FpPath);
        false -> nil
    end,
    case (is_list(Hit) andalso (al_len(Hit) =:= 32) andalso (CompSt0 =:= xal_stat_quiet(CompR))) of
        true -> {values, Hit, nil, nil};
        false ->
            Bytes = xal_read_input(CompilerBin),
            case (Bytes =:= nil orelse Bytes =:= []) of
                true -> {values, nil, nil, ("Cannot read native compiler: " ++ CompilerBin)};
                false ->
                    RawSha = sha256(Bytes),
                    case (al_truthy(FpPath) andalso (CompSt0 =:= xal_stat_quiet(CompR))) of
                        true ->
                            _W = al_try(fun() -> xal_atomic_write_auth(Secret, RawSha, FpPath, 384, "cfp") end),
                            nil;
                        false -> nil
                    end,
                    {values, RawSha, Bytes, nil}
            end
    end.

%% Cache key for `_runtime_acr_<sha>.xao2`: keyed per compiler binary and target so one ACR runtime serves all modes.
% -spec xal_rt_acr_key(string(), string(), any()) -> string().
xal_rt_acr_key(Target, CompKey, CompBytesOrSha) ->
    case (is_list(CompBytesOrSha) andalso (al_len(CompBytesOrSha) =:= 32)) of
        true -> xal_hash16_multi([xal_cache_format_ver(), Target, "acr-rt1", CompBytesOrSha]);
        false -> case is_list(CompBytesOrSha) of
            true -> xal_hash16_multi([xal_cache_format_ver(), Target, "acr-rt1", sha256(CompBytesOrSha)]);
            false -> CompKey
        end
    end.

%% Probe before using the post-delimiter flag that older compilers would silently ignore.
% local
% !caps: !exec
% -spec xal_compiler_verify_ir_p(string()) -> boolean().
xal_compiler_verify_ir_p(Compiler) ->
    R = sys_exec([Compiler, "--call", "xa-cli-verify-ir-p", "--", "--verify-ir"], ""),
    ((al_car(R) =:= 0) andalso (al_nth(1, R) =:= "t\n")).

%% Build with a compiler mode that encodes typechecking and optional IR verification for the cache.
% !caps: (!io !fs !exec !actors !try)
xal_build_manifest_target_tc(ManifestPath, OutElf, CompilerBin, CacheDir, WbPair, Target, TcMode) ->
    Ntgt = xal_norm_target(
        case ((Target =:= nil orelse Target =:= []) orelse (Target =:= "")) of
            true -> "x86_64-linux";
            false -> Target
        end
    ),
    Tcm = case ((TcMode =:= nil orelse TcMode =:= []) orelse (TcMode =:= "")) of
        true -> "";
        false -> TcMode
    end,
    Cacc = case ((CacheDir =:= nil orelse CacheDir =:= []) orelse (CacheDir =:= "")) of
        true -> nil;
        false -> xal_cache_dir_access_err(CacheDir)
    end,
    case (Ntgt =:= nil orelse Ntgt =:= []) of
        true -> {values, nil, ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " ++ Target)};
        false -> case al_truthy(Cacc) of
            true -> {values, nil, Cacc};
            false -> CompSt = xal_stat_quiet(CompilerBin),
            CompReg = case al_truthy(CompSt) of
                true ->
                    ((not al_truthy(al_nth(3, CompSt))) andalso ((al_nth(2, CompSt) band 61440) =:= 32768));
                false -> nil
            end,
            CompR = case al_truthy(CompReg) of
                true -> xal_realpath_missing(CompilerBin);
                false -> nil
            end,
            case (not al_truthy(CompReg)) of
                true -> {values, nil, ("Cannot read native compiler: " ++ CompilerBin)};
                false ->
                    PrePlan = xal_path_join(CacheDir, xal_plan_file_name_for(Ntgt)),
                    {values, Calias, Cerr} = xal_output_cache_alias(OutElf, CacheDir, nil, PrePlan, nil),
                    case al_truthy(Cerr) of
                        true -> {values, nil, Cerr};
                        false -> case al_truthy(Calias) of
                            true -> {values, nil, Calias};
                            false -> {values, Upaths, Merr} = xal_read_manifest(ManifestPath),
                            {values, Ialias, Ierr} = case (not al_truthy(Merr)) of
                                true -> xal_output_input_alias(OutElf, [CompilerBin | al_cons(ManifestPath, Upaths)]);
                                false -> {values, nil, nil}
                            end,
                            case al_truthy(Merr) of
                                true -> {values, nil, Merr};
                                false -> case al_truthy(Ierr) of
                                    true -> {values, nil, Ierr};
                                    false -> case al_truthy(Ialias) of
                                        true -> {values, nil, ("XAO output aliases a build input: " ++ Ialias)};
                                        false -> {values, Pstat, Pdir, Kp, Sec, Sinfo, CompSfp} = xal_preflight_build_ex(CacheDir, OutElf, CompR),
                                        case (Pstat =:= 'bad-cache') of
                                            true -> {values, nil, "XAO cache must be a private, user-owned directory containing regular cache files"};
                                            false -> case (Pstat =:= 'bad-key') of
                                                true -> {values, nil, "Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory)"};
                                                false -> case (Pstat =:= 'bad-out') of
                                                    true -> {values, nil, "Cannot stage XAO output under an untrusted or inaccessible directory"};
                                                    false -> case (Pstat =:= ok) of
                                                        true -> {values, RawSha, Bytes, Rerr} = xal_resolve_comp_sha(Pdir, Sec, CompilerBin, CompR, CompSfp),
                                                        case al_truthy(Rerr) of
                                                            true -> xal_fail_staged(Sinfo, Rerr);
                                                            false ->
                                                                Key = xal_compiler_cache_key_sha(Ntgt, Tcm, RawSha),
                                                                Sdir = case (al_truthy(Sinfo) andalso (al_at(Sinfo, 0) =:= stage)) of
                                                                    true -> al_at(Sinfo, 1);
                                                                    false -> nil
                                                                end,
                                                                NeedBytes = case (not ((Ntgt =:= "x86_64-linux") orelse (Ntgt =:= "aarch64-linux"))) of
                                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                    _ ->
                                                                        xal_dbg_mode_p(Tcm)
                                                                end,
                                                                EffBytes = case (al_truthy(NeedBytes) andalso (Bytes =:= nil orelse Bytes =:= [])) of
                                                                    true -> xal_read_input(CompilerBin);
                                                                    false -> Bytes
                                                                end,
                                                                case (al_truthy(NeedBytes) andalso (EffBytes =:= nil orelse EffBytes =:= [])) of
                                                                    true -> xal_fail_staged(Sinfo, ("Cannot read native compiler: " ++ CompilerBin));
                                                                    false ->
                                                                        xal_build_manifest_private(
                                                                            ManifestPath,
                                                                            OutElf,
                                                                            al_vec([nil, Key, CompilerBin, Sec, Ntgt, Kp, Sdir, EffBytes, Sinfo, Upaths, Tcm, RawSha]),
                                                                            Pdir,
                                                                            WbPair
                                                                        )
                                                                end
                                                        end;
                                                        false -> Bytes_1 = xal_read_input(CompilerBin),
                                                        case (Bytes_1 =:= nil orelse Bytes_1 =:= []) of
                                                            true -> {values, nil, ("Cannot read native compiler: " ++ CompilerBin)};
                                                            false ->
                                                                PrivateDir = xal_prepare_cache_dir(CacheDir),
                                                                case (PrivateDir =:= nil orelse PrivateDir =:= []) of
                                                                    true -> {values, nil, "XAO cache must be a private, user-owned directory containing regular cache files"};
                                                                    false ->
                                                                        {values, Secret, KeyPath, Serr} = xal_resolve_cache_secret_with_path(),
                                                                        case al_truthy(Serr) of
                                                                            true -> {values, nil, Serr};
                                                                            false ->
                                                                                RawSha_1 = sha256(Bytes_1),
                                                                                Key_1 = xal_compiler_cache_key_sha(Ntgt, Tcm, RawSha_1),
                                                                                xal_build_manifest_private(
                                                                                    ManifestPath,
                                                                                    OutElf,
                                                                                    al_vec([nil, Key_1, CompilerBin, Secret, Ntgt, KeyPath, nil, Bytes_1, nil, Upaths, Tcm, RawSha_1]),
                                                                                    PrivateDir,
                                                                                    WbPair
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
    end.

%% Top-level incremental manifest builder defaulting to normal typechecking.
% !caps: (!io !fs !exec !actors !try)
xal_build_manifest_target(ManifestPath, OutElf, CompilerBin, CacheDir, WbPair, Target) ->
    xal_build_manifest_target_tc(ManifestPath, OutElf, CompilerBin, CacheDir, WbPair, Target, "").

%% Dedicated background actor compiling _runtime.xao2 concurrently with macro expansion, signature scanning, and _stdlib.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_rt_compile_worker(pid(), list()) -> any().
xal_rt_compile_worker(Parent, Job) ->
    Err = xal_exec_compile_job(Job),
    (Parent ! al_vec(['rt-done', self(), Err])).

%% Wait for the background _runtime compilation actor (if spawned) and return its error status.
% !caps: !actors
xal_join_rt_actor(RtPid) ->
    case (RtPid =:= nil orelse RtPid =:= []) of
        true -> nil;
        false ->
            receive
                {al_vec, ['rt-done', Pid, Err]} when (Pid =:= RtPid) -> Err
            end
    end.

%% Execute the full incremental cache-miss pipeline: macro expansion, XSG8 sig scan, overlapped _stdlib + XIF1 interfaces, and parallel user .xao2 builds.
% !caps: (!io !fs !exec !actors !try)
xal_incr_pipeline(UserPaths, Fstats, SrcMap, RtX2, RtHit, RtRaw, RtSeqJob, ManifestPath, OutElf, CompilerBin, CompKey, CompilerLabel, Secret, Target, IsA64, CacheDir, Nw, BssSize, TScan0, TcMode) ->
    xal_let_chain(
        xal_pipe_fail(),
        (n_user(xal_list_len(UserPaths)))(bind_ok(
            eff_paths('eff-fstats', 'eff-src-map', 'pre-txt', 'xme-mowners', 'xme-iowners', 'mac-err'),
            xal_prepare_macro_fstats_with(UserPaths, Fstats, SrcMap, CompKey, CacheDir, CompilerBin, Secret, Nw)
        ), sig_cache_path(xal_path_join(CacheDir, xal_sig_file_name_for(Target))), sig_cache0(xal_load_sig_cache(Secret, 'sig-cache-path')), begin
            {values, Hashes, Sizes, HitMap, Misses} = xal_prep_all_sources(UserPaths, 'eff-fstats', 'sig-cache0'),
            nil
        end, miss_map(xal_run_scan_misses_with(misses, Nw, 'eff-src-map')), changed(xal_first_missing_scan(misses, 'miss-map')), fail_when(changed, ("Source changed during XAO build: " ++ changed)), begin
            {values, Sums, SigCache1, HasStdParse} = xal_merge_all_summaries(UserPaths, 'hit-map', 'miss-map', 'sig-cache0'),
            nil
        end, a__sv(
            case (not (misses =:= nil orelse misses =:= [])) of
                true -> xal_save_sig_cache(Secret, 'sig-cache-path', 'sig-cache1');
                false -> nil
            end
        ), include_stdlib((not al_truthy('has-std-parse'))), scan_ns(al_wrap((sys_time_ns() - TScan0))), t_comp0(sys_time_ns()), std_x2(xal_path_join(CacheDir, ("_stdlib_" ++ CompKey ++ ".xao2"))), std_raw0(
            case al_truthy('include-stdlib') of
                true -> xal_read_authentic(Secret, 'std-x2');
                false -> nil
            end
        ), std_hit(
            case al_truthy('include-stdlib') of
                true -> (not ('std-raw0' =:= nil orelse 'std-raw0' =:= []));
                false -> true
            end
        ), std_entry(
            case (Target =:= "aarch64-linux") of
                true -> "xa-compile-stdlib-xao-a64";
                false -> "xa-compile-stdlib-xao-air-x64"
            end
        ), bj0(
            case (al_truthy('include-stdlib') andalso (not al_truthy('std-hit'))) of
                true -> [al_vec([base, CompilerBin, 'std-entry', "_stdlib", CacheDir, 'std-x2', 500000, Secret, TcMode])];
                false -> nil
            end
        ), base_jobs(
            case al_truthy(RtSeqJob) of
                true -> al_cons(RtSeqJob, bj0);
                false -> bj0
            end
        ), begin
            {values, XifJobs, XifXps} = xal_xif_collect_loop_with(
                UserPaths,
                'eff-paths',
                hashes,
                sizes,
                0,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                'eff-src-map',
                nil,
                nil
            ),
            nil
        end, fail_if(xal_run_compile_jobs(('base-jobs' ++ 'xif-jobs'), Nw)), std_raw(
            case (al_truthy('include-stdlib') andalso ('std-raw0' =:= nil orelse 'std-raw0' =:= [])) of
                true -> xal_read_authentic(Secret, 'std-x2');
                false -> 'std-raw0'
            end
        ), bind_ok(
            std_obj(serr),
            case al_truthy('include-stdlib') of
                true ->
                    case ('std-raw' =:= nil orelse 'std-raw' =:= []) of
                        true -> {values, nil, ("Missing or unauthenticated XAO2 cache file: " ++ 'std-x2')};
                        false -> xal_decode_xao2_safe('std-raw')
                    end;
                false -> {values, nil, nil}
            end
        ), gmap0(
            case al_truthy('include-stdlib') of
                true ->
                    Eb = al_at('std-obj', 14),
                    xal_seed_stdlib_sigs(Eb, 0, al_len(Eb), #{});
                false -> #{}
            end
        ), umap0(
            case al_truthy('include-stdlib') of
                true -> xal_unpack_u64_map(al_at('std-obj', 16));
                false -> #{}
            end
        ), cmap0(
            case al_truthy('include-stdlib') of
                true -> xal_unpack_u64_map(al_at('std-obj', 18));
                false -> #{}
            end
        ), begin
            {values, Gmap1, Umap, Cmap} = xal_merge_all_sigs(sums, gmap0, umap0, cmap0),
            nil
        end, bind_ok(imap0(lerr), xal_xif_load_all('xif-xps', Secret, 0, #{})), fail_if(
            case xal_xif_dup_check(0, al_len('xif-xps'), imap0, UserPaths, #{}) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_truthy(xal_xif_any_trait_p(0, al_len('xif-xps'), imap0)) of
                        true ->
                            NU = al_len('xif-xps'),
                            ModExps = xal_prelude_mod_exports('pre-txt', xal_imap_mod_exports(0, NU, imap0, #{})),
                            Mowners = xal_merge_owner_map(
                                'xme-mowners',
                                xal_prelude_macro_owners('pre-txt', 'n-user', xal_macro_owner_map(UserPaths, 0, #{}))
                            ),
                            Iowners = xal_merge_owner_map('xme-iowners', xal_import_owner_map(UserPaths, ModExps, 0, #{})),
                            Sowners = xal_scope_owner_map(UserPaths, ModExps, 0, #{}),
                            xal_xif_trait_collide_check_with(imap0, sums, NU, UserPaths, Mowners, Iowners, Sowners);
                        false -> nil
                    end
            end
        ), bind_ok(
            imap(rerr),
            xal_xif_refine(
                imap0,
                xal_xif_context(imap0, 'n-user', #{}),
                sums,
                UserPaths,
                'eff-paths',
                hashes,
                sizes,
                CompKey,
                CacheDir,
                CompilerBin,
                Secret,
                'eff-src-map',
                Nw
            )
        ), sovr(xal_stdlib_overrides(sums, gmap0, #{})), ictx(
            xal_xif_with_pins(
                xal_xif_context(imap, 'n-user', xal_sig_stdlib_overrides(0, 'n-user', imap, gmap0, sovr)),
                xal_dbase_pins(imap0, 'n-user')
            )
        ), begin
            {values, Gmap, Umap2, Cmap1} = xal_sig_override_sigs(
                maps:keys(al_at(ictx, 2)),
                al_at(ictx, 2),
                al_at(ictx, 4),
                sovr,
                xal_xif_seed_gmap(maps:keys(al_at(ictx, 2)), al_at(ictx, 2), gmap1),
                umap,
                cmap
            ),
            nil
        end, cmap2(xal_xif_seed_impl_caps(maps:keys(al_at(ictx, 2)), al_at(ictx, 2), cmap1)), raws0(
            begin
                M0 = case al_truthy(RtRaw) of
                    true -> al_put(#{}, RtX2, RtRaw);
                    false -> #{}
                end,
                case al_truthy('std-raw') of
                    true -> al_put(M0, 'std-x2', 'std-raw');
                    false -> M0
                end
            end
        ), begin
            {values, UserX2s, CompJobs, Uhits, Umisses, RawsMap} = xal_plan_all_objs(
                UserPaths,
                'eff-paths',
                hashes,
                sizes,
                sums,
                al_vec([CompilerBin, CompKey, CacheDir, gmap, umap2, cmap2, Secret, ictx, al_cons(Target, TcMode)]),
                raws0
            ),
            nil
        end, fail_if(xal_run_compile_jobs('comp-jobs', Nw)), all_x2s(
            al_cons(RtX2, case al_truthy('include-stdlib') of
                true -> al_cons('std-x2', 'user-x2s');
                false -> 'user-x2s'
            end)
        ), btot(
            al_wrap((1 + case al_truthy('include-stdlib') of
                true -> 1;
                false -> 0
            end))
        ), bhits(
            al_wrap((case al_truthy(RtHit) of
                true -> 1;
                false -> 0
            end + case (al_truthy('include-stdlib') andalso al_truthy('std-hit')) of
                true -> 1;
                false -> 0
            end))
        ), hits(al_wrap((bhits + uhits))), misses_tot(al_wrap((al_wrap((btot - bhits)) + umisses))), meta(
            al_vec([
                OutElf,
                ManifestPath,
                CompilerLabel,
                CacheDir,
                'n-user',
                'include-stdlib',
                hits,
                'misses-tot',
                uhits,
                umisses,
                RtHit,
                'std-hit',
                Nw,
                BssSize,
                Secret
            ])
        )),
        al_vec(['all-x2s', meta, 'scan-ns', 't-comp0', nil, 'raws-map'])
    ).

%% Wrap an incremental-pipeline error in its 6-slot result vector `#(nil nil 0 0 err nil)`.
% local
% -spec xal_pipe_fail(any()) -> list().
xal_pipe_fail(Err) ->
    al_vec([nil, nil, 0, 0, Err, nil]).

%% Validate target/mode flags (`-O2` works on x86_64-linux and aarch64-linux; `--acr` is x86_64-linux only)
%% and probe the exact compiler snapshot before enabling verified jobs.
% !caps: (!io !fs !exec !actors !try)
xal_run_miss_build(UserPaths, Fstats, SrcMap, Mkey, PlanPath, ManifestPath, OutElf, CompilerBin, CompBytes, CompKey, CompilerLabel, Secret, Target, IsA64, CacheDir, Nw, BssSize, TTot0, TScan0, StageInfo, TcMode) ->
    case (al_truthy(IsA64) andalso (not (xal_acr_mode_of(TcMode) =:= ""))) of
        true -> xal_fail_staged(
            StageInfo,
            "--acr / --acr-coop in alien-link is currently supported for x86_64-linux only"
        );
        false -> case (al_truthy(xal_verify_ir_mode_p(TcMode)) andalso
            (not al_truthy(xal_compiler_verify_ir_p(CompilerBin)))) of
            true -> xal_fail_staged(StageInfo, "Compiler does not support --verify-ir");
            false -> xal_run_miss_build_checked(
                UserPaths,
                Fstats,
                SrcMap,
                Mkey,
                PlanPath,
                ManifestPath,
                OutElf,
                CompilerBin,
                CompBytes,
                CompKey,
                CompilerLabel,
                Secret,
                Target,
                IsA64,
                CacheDir,
                Nw,
                BssSize,
                TTot0,
                TScan0,
                StageInfo,
                TcMode
            )
        end
    end.

%% Execute the object pipeline with the accepted compiler and save the authenticated plan.
% local
% !caps: (!io !fs !exec !actors !try)
xal_run_miss_build_checked(UserPaths, Fstats, SrcMap, Mkey, PlanPath, ManifestPath, OutElf, CompilerBin, CompBytes, CompKey, CompilerLabel, Secret, Target, IsA64, CacheDir, Nw, BssSize, TTot0, TScan0, StageInfo, TcMode) ->
    AcrP = (not (xal_acr_mode_of(TcMode) =:= "")),
    RtX2 = case al_truthy(AcrP) of
        true -> xal_path_join(CacheDir, ("_runtime_acr_" ++ xal_rt_acr_key(Target, CompKey, CompBytes) ++ ".xao2"));
        false -> xal_path_join(CacheDir, ("_runtime_" ++ CompKey ++ ".xao2"))
    end,
    RtRaw = xal_read_authentic(Secret, RtX2),
    RtHit = (not (RtRaw =:= nil orelse RtRaw =:= [])),
    RtEntry = case (Target =:= "aarch64-linux") of
        true -> "xa-compile-rt-xao-a64";
        false -> case al_truthy(AcrP) of
            true -> "xa-compile-rt-acr-xao-air-x64";
            false -> "xa-compile-rt-xao-air-x64"
        end
    end,
    RtBmode = case al_truthy(IsA64) of
        true ->
            M0 = case (string_find(TcMode, "+no-a64-lse", 0) >= 0) of
                true -> "+no-a64-lse";
                false -> case (string_find(TcMode, "+a64-lse", 0) >= 0) of
                    true -> "+a64-lse";
                    false -> ""
                end
            end,
            M1 = case (string_find(TcMode, "+no-a64-dotprod", 0) >= 0) of
                true -> (M0 ++ "+no-a64-dotprod");
                false -> case (string_find(TcMode, "+a64-dotprod", 0) >= 0) of
                    true -> (M0 ++ "+a64-dotprod");
                    false -> M0
                end
            end,
            case (M1 =:= "") of
                true -> nil;
                false -> M1
            end;
        false -> nil
    end,
    RtJob = case (not al_truthy(RtHit)) of
        true ->
            case al_truthy(RtBmode) of
                true ->
                    al_vec([
                        base,
                        CompilerBin,
                        RtEntry,
                        case al_truthy(AcrP) of
                            true -> "_runtime_acr";
                            false -> "_runtime"
                        end,
                        CacheDir,
                        RtX2,
                        200000,
                        Secret,
                        RtBmode
                    ]);
                false ->
                    al_vec([
                        base,
                        CompilerBin,
                        RtEntry,
                        case al_truthy(AcrP) of
                            true -> "_runtime_acr";
                            false -> "_runtime"
                        end,
                        CacheDir,
                        RtX2,
                        200000,
                        Secret
                    ])
            end;
        false -> nil
    end,
    RtPid = case (al_truthy(RtJob) andalso (Nw > 1)) of
        true -> spawn(fun() -> xal_rt_compile_worker(self(), RtJob) end);
        false -> nil
    end,
    RtSeqJob = case (al_truthy(RtJob) andalso (Nw =< 1)) of
        true -> RtJob;
        false -> nil
    end,
    Pres = xal_t21a_run_pipe(
        fun() -> xal_incr_pipeline(
                UserPaths,
                Fstats,
                SrcMap,
                RtX2,
                RtHit,
                RtRaw,
                RtSeqJob,
                ManifestPath,
                OutElf,
                CompilerBin,
                CompKey,
                CompilerLabel,
                Secret,
                Target,
                IsA64,
                CacheDir,
                Nw,
                BssSize,
                TScan0,
                TcMode
            ) end
    ),
    RtErr = xal_join_rt_actor(RtPid),
    PipeErr = al_at(Pres, 4),
    case al_truthy(PipeErr) of
        true -> xal_fail_staged(StageInfo, PipeErr);
        false -> case al_truthy(RtErr) of
            true -> xal_fail_staged(StageInfo, RtErr);
            false -> AllX2s = al_at(Pres, 0),
            Meta = al_at(Pres, 1),
            ScanNs = al_at(Pres, 2),
            CompNs = al_wrap((sys_time_ns() - al_at(Pres, 3))),
            RawsMap = al_at(Pres, 5),
            _Sp = xal_save_plan(Secret, PlanPath, Mkey, al_at(Meta, 5), AllX2s),
            xal_finish_build_staged(AllX2s, nil, RawsMap, Meta, TTot0, ScanNs, CompNs, StageInfo)
        end
    end.

%% Ensure a bit-for-bit verified content-addressed compiler snapshot exists in the private 0700 cache-dir (mode 0700).
% !caps: (!io !fs !try)
xal_ensure_cached_compiler_snap(CacheDir, CompKey, CompBytes) ->
    Snap = xal_path_join(CacheDir, ("_compiler_" ++ CompKey ++ ".bin")),
    St = xal_lstat_quiet(Snap),
    case (al_truthy(St) andalso
        ((al_nth(2, St) band 61440) =:= 32768) andalso
        (al_car(St) =:= al_len(CompBytes)) andalso
        (not ((al_nth(2, St) band 64) =:= 0)) andalso
        al_truthy(begin
            Existing = xal_read_input(Snap),
            case al_truthy(Existing) of true -> (Existing =:= CompBytes); false -> nil end
        end)) of
        true -> Snap;
        false ->
            Wr = al_try(fun() -> xal_atomic_write(CompBytes, Snap, 448, "comp") end),
            case ((al_at(Wr, 0) =:= ok) andalso al_truthy(al_at(Wr, 1))) of
                true -> Snap;
                false -> nil
            end
    end.

%% Verify or materialize `_compiler_<comp-key>.bin` using an HMAC-authenticated stat sidecar so incremental builds
%% skip re-reading and byte-comparing 65 MiB of compiler+snapshot bytes on every miss.
% local
% !caps: (!io !fs !exec !try)
xal_ensure_cached_compiler_snap_fast(CacheDir, Secret, CompKey, CompilerLabel, CompBytes, CompRawSha) ->
    Snap = xal_path_join(CacheDir, ("_compiler_" ++ CompKey ++ ".bin")),
    SfpPath = xal_path_join(CacheDir, ("_compfp_snap_" ++ CompKey ++ ".fp")),
    St = xal_lstat_quiet(Snap),
    SnapOk = case al_truthy(St) of
        true ->
            (((al_nth(2, St) band 61440) =:= 32768) andalso (not ((al_nth(2, St) band 64) =:= 0)));
        false -> nil
    end,
    Auth = case (al_truthy(SnapOk) andalso is_list(CompRawSha) andalso (al_len(CompRawSha) =:= 32)) of
        true -> xal_read_authentic(Secret, SfpPath);
        false -> nil
    end,
    LiveSfp = case is_list(Auth) of
        true -> xal_stat_fp_one(Snap);
        false -> nil
    end,
    case (is_list(LiveSfp) andalso
        (Auth =:= (LiveSfp ++ "\n" ++ CompRawSha)) andalso
        (St =:= xal_lstat_quiet(Snap))) of
        true -> {values, Snap, CompBytes};
        false ->
            Bytes = case CompBytes of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_input(CompilerLabel)
            end,
            case ((Bytes =:= nil orelse Bytes =:= []) orelse
                (is_list(CompRawSha) andalso
                    (al_len(CompRawSha) =:= 32) andalso
                    (not (sha256(Bytes) =:= CompRawSha)))) of
                true -> {values, nil, nil};
                false ->
                    S = xal_ensure_cached_compiler_snap(CacheDir, CompKey, Bytes),
                    case (is_list(S) andalso is_list(CompRawSha) andalso (al_len(CompRawSha) =:= 32)) of
                        true ->
                            St2 = xal_lstat_quiet(S),
                            Sfp2 = xal_stat_fp_one(S),
                            case (is_list(Sfp2) andalso al_truthy(St2) andalso (St2 =:= xal_lstat_quiet(S))) of
                                true ->
                                    _W = al_try(fun() -> xal_atomic_write_auth(Secret, (Sfp2 ++ "\n" ++ CompRawSha), SfpPath, 384, "sfp") end),
                                    nil;
                                false -> nil
                            end;
                        false -> nil
                    end,
                    {values, S, Bytes}
            end
    end.

%% Materialize the in-memory compiler bytes into a persistent content-addressed cache snapshot (or staging fallback) on plan miss, then run the build.
% !caps: (!io !fs !exec !actors !try)
xal_run_miss_with_compiler(UserPaths, Fstats, SrcMap, Mkey, PlanPath, ManifestPath, OutElf, CompilerBin, CompBytes, CompKey, CompilerLabel, Secret, Target, IsA64, CacheDir, Nw, BssSize, TTot0, TScan0, StageInfo, TcMode, CompRawSha) ->
    case (not (CompilerBin =:= nil orelse CompilerBin =:= [])) of
        true -> xal_run_miss_build(
            UserPaths,
            Fstats,
            SrcMap,
            Mkey,
            PlanPath,
            ManifestPath,
            OutElf,
            CompilerBin,
            case CompRawSha of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> CompBytes end,
            CompKey,
            CompilerLabel,
            Secret,
            Target,
            IsA64,
            CacheDir,
            Nw,
            BssSize,
            TTot0,
            TScan0,
            StageInfo,
            TcMode
        );
        false -> case ((CompBytes =:= nil orelse CompBytes =:= []) andalso
            (CompRawSha =:= nil orelse CompRawSha =:= [])) of
            true -> xal_fail_staged(StageInfo, "Cannot write the native compiler snapshot");
            false -> {values, CachedSnap, EffBytes} = xal_ensure_cached_compiler_snap_fast(
                CacheDir,
                Secret,
                CompKey,
                CompilerLabel,
                CompBytes,
                CompRawSha
            ),
            case al_truthy(CachedSnap) of
                true ->
                    xal_run_miss_build(
                        UserPaths,
                        Fstats,
                        SrcMap,
                        Mkey,
                        PlanPath,
                        ManifestPath,
                        OutElf,
                        CachedSnap,
                        case CompRawSha of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> EffBytes end,
                        CompKey,
                        CompilerLabel,
                        Secret,
                        Target,
                        IsA64,
                        CacheDir,
                        Nw,
                        BssSize,
                        TTot0,
                        TScan0,
                        StageInfo,
                        TcMode
                    );
                false ->
                    Bytes0 = case EffBytes of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xal_read_input(CompilerLabel)
                    end,
                    Bytes = case (is_list(Bytes0) andalso
                        is_list(CompRawSha) andalso
                        (al_len(CompRawSha) =:= 32) andalso
                        (not (sha256(Bytes0) =:= CompRawSha))) of
                        true -> nil;
                        false -> Bytes0
                    end,
                    case (Bytes =:= nil orelse Bytes =:= []) of
                        true -> xal_fail_staged(StageInfo, "Native compiler changed during the XAO build; rerun alien-link");
                        false ->
                            {values, Dir, Err} = xal_output_staging(OutElf),
                            case al_truthy(Err) of
                                true -> xal_fail_staged(StageInfo, Err);
                                false ->
                                    Snapshot = xal_path_join(Dir, "compiler"),
                                    Written = al_try(fun() -> bytes_write_file(Bytes, Snapshot, 448) end),
                                    case (al_at(Written, 0) =:= ok) of
                                        true ->
                                            {values, Stats, BuildErr} = xal_run_miss_build(
                                                UserPaths,
                                                Fstats,
                                                SrcMap,
                                                Mkey,
                                                PlanPath,
                                                ManifestPath,
                                                OutElf,
                                                Snapshot,
                                                case CompRawSha of AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4; _ -> Bytes end,
                                                CompKey,
                                                CompilerLabel,
                                                Secret,
                                                Target,
                                                IsA64,
                                                CacheDir,
                                                Nw,
                                                BssSize,
                                                TTot0,
                                                TScan0,
                                                StageInfo,
                                                TcMode
                                            ),
                                            xal_rm_temp_dir(Dir),
                                            {values, Stats, BuildErr};
                                        false ->
                                            xal_rm_temp_dir(Dir),
                                            xal_cleanup_stage_info(StageInfo),
                                            {values, nil, "Cannot write the native compiler snapshot"}
                                    end
                            end
                    end
            end
        end
    end.

%% Run an incremental manifest build using a private compiler snapshot (lazy on plan hit), checking aliases, trying the XPL2 plan fast path, and linking.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_build_manifest_private(string(), string(), list(), string(), xal_intpair()) -> any().
xal_build_manifest_private(ManifestPath, OutElf, Compiler, CacheDir, WbPair) ->
    Workers = al_car(WbPair),
    BssSize = al_cdr(WbPair),
    TTot0 = sys_time_ns(),
    CompilerBin = al_at(Compiler, 0),
    CompKey = al_at(Compiler, 1),
    CompilerLabel = al_at(Compiler, 2),
    Secret = al_at(Compiler, 3),
    RawTarget = al_vec_get_or(Compiler, 4, "x86_64-linux"),
    KeyPath = al_vec_get_or(Compiler, 5, nil),
    StagingDir = al_vec_get_or(Compiler, 6, nil),
    CompBytes = al_vec_get_or(Compiler, 7, nil),
    StageInfo = al_vec_get_or(Compiler, 8, nil),
    PreUpaths = al_vec_get_or(Compiler, 9, nil),
    TcMode = al_vec_get_or(Compiler, 10, ""),
    CompRawSha = al_vec_get_or(Compiler, 11, nil),
    Target = xal_norm_target(
        case ((RawTarget =:= nil orelse RawTarget =:= []) orelse (RawTarget =:= "")) of
            true -> "x86_64-linux";
            false -> RawTarget
        end
    ),
    IsA64 = (Target =:= "aarch64-linux"),
    case (Target =:= nil orelse Target =:= []) of
        true -> xal_fail_staged(
            StageInfo,
            ("Invalid target (expected x86_64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, or x86_64-pc-windows-msvc): " ++ RawTarget)
        );
        false -> case ((Workers < 0) orelse (Workers > 64)) of
            true -> xal_fail_staged(StageInfo, "Invalid workers (must be 0..64)");
            false -> case ((BssSize < 0) orelse (BssSize > 268435456)) of
                true -> xal_fail_staged(StageInfo, "Invalid bss-size (must be 0..268435456)");
                false -> case (Target =:= "aarch64-apple-darwin") of
                    true -> xal_build_macho_manifest(ManifestPath, OutElf, Compiler, CacheDir, WbPair, TTot0);
                    false -> case ((Target =:= "aarch64-apple-ios") orelse
                        (Target =:= "aarch64-apple-ios-sim") orelse
                        (Target =:= "x86_64-pc-windows-msvc")) of
                        true -> xal_build_ext_target_manifest(Target, ManifestPath, OutElf, Compiler, CacheDir, WbPair, TTot0);
                        false -> case al_truthy(xal_dbg_mode_p(TcMode)) of
                            true -> xal_build_linux_dbg_manifest(Target, ManifestPath, OutElf, Compiler, CacheDir, WbPair, TTot0);
                            false -> xal_let_chain(
                                xal_fail_staged(StageInfo),
                                (nw(
                                    case (Workers =< 0) of
                                        true -> xal_default_workers();
                                        false -> Workers
                                    end
                                ))(t_scan0(sys_time_ns()), plan_path(xal_path_join(CacheDir, xal_plan_file_name_for(Target))), bind_ok(calias(cerr), xal_output_cache_alias(OutElf, CacheDir, KeyPath, 'plan-path', StagingDir)), fail_if(calias), begin
                                    {values, UserPaths, Merr} = case al_truthy(PreUpaths) of
                                        true -> {values, PreUpaths, nil};
                                        false -> xal_read_manifest(ManifestPath)
                                    end,
                                    nil
                                end, begin
                                    {values, Alias, AliasErr} = case ((not al_truthy(merr)) andalso (PreUpaths =:= nil orelse PreUpaths =:= [])) of
                                        true -> xal_output_input_alias(OutElf, [CompilerLabel | al_cons(ManifestPath, 'user-paths')]);
                                        false -> {values, nil, nil}
                                    end,
                                    nil
                                end, fail_if(merr), fail_if('alias-err'), fail_when(alias, ("XAO output aliases a build input: " ++ alias)), bind_ok(fstats('src-map', ferr), xal_hash_all_sources_with_srcs('user-paths', nw)), n_user(xal_list_len('user-paths')), mkey(xal_manifest_key(CompKey, fstats)), begin
                                    {values, PlanOk, PIncStd, PX2s, PRaws} = xal_try_load_plan_par(Secret, 'plan-path', mkey, CacheDir, nw),
                                    nil
                                end),
                                case al_truthy('plan-ok') of
                                    true ->
                                        ScanNs = al_wrap((sys_time_ns() - 't-scan0')),
                                        NAll = xal_list_len('p-x2s'),
                                        Meta = al_vec([
                                            OutElf,
                                            ManifestPath,
                                            CompilerLabel,
                                            CacheDir,
                                            'n-user',
                                            'p-inc-std',
                                            NAll,
                                            0,
                                            'n-user',
                                            0,
                                            true,
                                            true,
                                            nw,
                                            BssSize,
                                            Secret
                                        ]),
                                        xal_finish_build_staged('p-x2s', 'p-raws', nil, Meta, TTot0, ScanNs, 0, StageInfo);
                                    false ->
                                        DupErr = xal_manifest_dup_err_with_srcs('user-paths', nw, 'src-map'),
                                        case is_list(DupErr) of
                                            true -> xal_fail_staged(StageInfo, DupErr);
                                            false ->
                                                xal_run_miss_with_compiler(
                                                    'user-paths',
                                                    fstats,
                                                    'src-map',
                                                    mkey,
                                                    'plan-path',
                                                    ManifestPath,
                                                    OutElf,
                                                    CompilerBin,
                                                    CompBytes,
                                                    CompKey,
                                                    CompilerLabel,
                                                    Secret,
                                                    Target,
                                                    IsA64,
                                                    CacheDir,
                                                    nw,
                                                    BssSize,
                                                    TTot0,
                                                    't-scan0',
                                                    StageInfo,
                                                    TcMode,
                                                    CompRawSha
                                                )
                                        end
                                end
                            )
                        end
                    end
                end
            end
        end
    end.

%% Module prefix of a qualified name (`m` of `m/f`), or "" for an unqualified name, as `xa-tr-name-mod` reads it.
% -spec xal_tgen_mod_of(string()) -> string().
xal_tgen_mod_of(Nm) ->
    Sl = xal_xif_last_slash(Nm, 0, al_len(Nm), -1),
    case (Sl =< 0) of
        true -> "";
        false -> al_sub(Nm, 0, Sl)
    end.

%% A published name: non-empty, lowercase, outside the reserved `__xat_` namespace.
% -spec xal_tgen_name_p(any()) -> boolean().
xal_tgen_name_p(Nm) ->
    (is_list(Nm) andalso
        (al_len(Nm) > 0) andalso
        (Nm =:= string:lowercase(Nm)) andalso
        (string_find(Nm, "__xat_", 0) < 0)).

%% An integer in `[lo, hi)`.
% -spec xal_tgen_int_in_p(any(), integer(), integer()) -> boolean().
xal_tgen_int_in_p(X, Lo, Hi) ->
    (is_number(X) andalso (not is_float(X)) andalso (X >= Lo) andalso (X < Hi)).

%% One generic header entry: a bare type or effect parameter, or a constrained `(a Trait ...)` list of symbols.
% -spec xal_tgen_tp_p(any()) -> boolean().
xal_tgen_tp_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(X)) of
                        true ->
                            case al_pairp(al_cdr(X)) of true -> xal_xif_sym_list_p(X); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Every entry of a header tail is a valid generic parameter, and at least one (`seen`) carries a trait constraint.
% -spec xal_tgen_tps_p(any(), boolean()) -> boolean().
xal_tgen_tps_p(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Seen;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":where")) of
            true -> xal_t15_where_p(al_cdr(Xs));
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xal_tgen_tp_p(al_car(Xs)))) of
                true -> xal_tgen_tps_p(
                    al_cdr(Xs),
                    case Seen of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_pairp(al_car(Xs))
                    end
                );
                false -> nil
            end
        end
    end.

%% The template definition: a proper `def`/`def-`/`defun`/`defun-local` form defining exactly `nm` under a
%% constrained generic header, with a proper parameter list and a body.
% -spec xal_tgen_def_p(any(), string()) -> boolean().
xal_tgen_def_p(F, Nm) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xal_xif_proper_list_p(F)) of
                true ->
                    case (xal_list_len(F) >= 4) of
                        true ->
                            case is_atom(al_car(F)) of
                                true ->
                                    case (not al_null(al_car(F))) of
                                        true ->
                                            case al_truthy(begin
                                                H = string:lowercase(al_str(al_car(F))),
                                                ((H =:= "def") orelse (H =:= "def-") orelse (H =:= "defun") orelse (H =:= "defun-local"))
                                            end) of
                                                true ->
                                                    case al_truthy(begin
                                                        Hdr = al_nth(1, F),
                                                        case (is_list(Hdr) andalso Hdr =/= []) of
                                                            true ->
                                                                case al_truthy(xal_xif_proper_list_p(Hdr)) of
                                                                    true ->
                                                                        case is_atom(al_car(Hdr)) of
                                                                            true ->
                                                                                case (not al_null(al_car(Hdr))) of
                                                                                    true ->
                                                                                        case (string:lowercase(al_str(al_car(Hdr))) =:= Nm) of
                                                                                            true ->
                                                                                                xal_tgen_tps_p(al_cdr(Hdr), nil);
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
                                                    end) of
                                                        true ->
                                                            case al_truthy(xal_xif_proper_list_p(al_nth(2, F))) of
                                                                true ->
                                                                    xal_tgen_has_body_p(al_cdr(al_cdr(al_cdr(F))));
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

%% The link list: `("<fn>" <ar> <umask> <cmask> <pub> <stub>)` entries naming functions of the template's own module
%% (a top-level template links only public top-level functions), an arity below 4096, a non-negative fixnum unique
%% mask, a capability mask of defined bits (0..9) and a body-less `defun` stub of exactly that name and arity.
% -spec xal_tgen_links_p(any(), string()) -> boolean().
xal_tgen_links_p(Ls, Mod) ->
    case (Ls =:= nil orelse Ls =:= []) of
        true -> true;
        false -> case (not (is_list(Ls) andalso Ls =/= [])) of
            true -> nil;
            false -> E = al_car(Ls),
            case (is_list(E) andalso E =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(E)) of
                        true ->
                            case (xal_list_len(E) =:= 6) of
                                true ->
                                    case al_truthy(xal_tgen_name_p(al_nth(0, E))) of
                                        true ->
                                            case (xal_tgen_mod_of(al_nth(0, E)) =:= Mod) of
                                                true ->
                                                    case al_truthy(xal_tgen_int_in_p(al_nth(1, E), 0, 4096)) of
                                                        true ->
                                                            case is_number(al_nth(2, E)) of
                                                                true ->
                                                                    case (not is_float(al_nth(2, E))) of
                                                                        true ->
                                                                            case (al_nth(2, E) >= 0) of
                                                                                true ->
                                                                                    case (al_nth(2, E) =< 1152921504606846975) of
                                                                                        true ->
                                                                                            case al_truthy(xal_tgen_int_in_p(al_nth(3, E), 0, 1024)) of
                                                                                                true ->
                                                                                                    case (al_null(al_nth(4, E)) orelse (al_nth(4, E) =:= true)) of
                                                                                                        true ->
                                                                                                            case ((not (Mod =:= "")) orelse (al_nth(4, E) =:= true)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xal_tgen_stub_p(al_nth(5, E), al_nth(0, E), al_nth(1, E))) of
                                                                                                                        true ->
                                                                                                                            xal_tgen_links_p(al_cdr(Ls), Mod);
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
        end
    end.

%% The tail of a stub after its parameters: an optional `-> <ret>`, an optional capability spec, then the `nil` body.
% -spec xal_tgen_stub_tail_p(any()) -> boolean().
xal_tgen_stub_tail_p(Xs) ->
    R1 = case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= '->') andalso al_pairp(al_cdr(Xs))) of
        true -> al_cdr(al_cdr(Xs));
        false -> Xs
    end,
    R2 = case ((is_list(R1) andalso R1 =/= []) andalso
        al_pairp(al_cdr(R1)) andalso
        al_truthy(xal_tgen_cap_spec_p(al_car(R1)))) of
        true -> al_cdr(R1);
        false -> R1
    end,
    ((is_list(R2) andalso R2 =/= []) andalso al_null(al_car(R2)) andalso al_null(al_cdr(R2))).

%% A capability spec: a `!cap` symbol or a non-empty proper list of them.
% -spec xal_tgen_cap_spec_p(any()) -> boolean().
xal_tgen_cap_spec_p(X) ->
    case xal_tgen_bang_p(X) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(X)) of true -> xal_tgen_all_bang_p(X); false -> nil end;
                false -> nil
            end
    end.

%% A non-nil symbol spelled with a leading `!`.
% -spec xal_tgen_bang_p(any()) -> boolean().
xal_tgen_bang_p(X) ->
    (is_atom(X) andalso
        (not (X =:= nil orelse X =:= [])) andalso
        (al_len(al_str(X)) > 1) andalso
        (al_at(al_str(X), 0) =:= 33)).

%% Every element of a proper list is a `!` symbol.
% -spec xal_tgen_all_bang_p(any()) -> boolean().
xal_tgen_all_bang_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_truthy(xal_tgen_bang_p(al_car(Xs))) of
            true -> xal_tgen_all_bang_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% A template body follows the parameters, an optional `-> <ret>` and an optional capability spec.
% -spec xal_tgen_has_body_p(any()) -> boolean().
xal_tgen_has_body_p(Xs) ->
    R1 = case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= '->') andalso al_pairp(al_cdr(Xs))) of
        true -> al_cdr(al_cdr(Xs));
        false -> Xs
    end,
    R2 = case ((is_list(R1) andalso R1 =/= []) andalso
        al_pairp(al_cdr(R1)) andalso
        al_truthy(xal_tgen_cap_spec_p(al_car(R1)))) of
        true -> al_cdr(R1);
        false -> R1
    end,
    (is_list(R2) andalso R2 =/= []).

%% A link-list signature stub: `(defun <hdr> (<params>) [-> <ret>] [<caps>] nil)` defining exactly `nm` under a plain
%% or unconstrained generic header, with `ar` parameters and no `&rest` tail.
% -spec xal_tgen_stub_p(any(), string(), integer()) -> boolean().
xal_tgen_stub_p(St, Nm, Ar) ->
    case (is_list(St) andalso St =/= []) of
        true ->
            case al_truthy(xal_xif_proper_list_p(St)) of
                true ->
                    case (al_car(St) =:= defun) of
                        true ->
                            case (xal_list_len(St) >= 4) of
                                true ->
                                    case al_truthy(xal_tgen_stub_tail_p(al_cdr(al_cdr(al_cdr(St))))) of
                                        true ->
                                            case al_truthy(begin
                                                Hdr = al_nth(1, St),
                                                case (is_atom(Hdr) andalso
                                                    (not (Hdr =:= nil orelse Hdr =:= [])) andalso
                                                    (string:lowercase(al_str(Hdr)) =:= Nm)) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        case (is_list(Hdr) andalso Hdr =/= []) of
                                                            true ->
                                                                case al_truthy(xal_xif_proper_list_p(Hdr)) of
                                                                    true ->
                                                                        case is_atom(al_car(Hdr)) of
                                                                            true ->
                                                                                case (not al_null(al_car(Hdr))) of
                                                                                    true ->
                                                                                        case (string:lowercase(al_str(al_car(Hdr))) =:= Nm) of
                                                                                            true ->
                                                                                                xal_xif_sym_list_p(al_cdr(Hdr));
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
                                                end
                                            end) of
                                                true ->
                                                    case al_truthy(xal_xif_proper_list_p(al_nth(2, St))) of
                                                        true ->
                                                            ((not al_truthy(xal_tgen_has_rest_p(al_nth(2, St)))) andalso
                                                                (xal_xif_param_count(al_nth(2, St), 0) =:= Ar));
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

%% Whether a parameter list carries an `&rest` marker.
% -spec xal_tgen_has_rest_p(any()) -> boolean().
xal_tgen_has_rest_p(Ps) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> nil;
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> true;
            false -> xal_tgen_has_rest_p(al_cdr(Ps))
        end
    end.

%% Validate one parsed `__xa_tgen_meta` record, mirroring `xa-tgx-valid-meta-p` in src/xa_comp_traits.aln.
% -spec xal_tgen_valid_p(any()) -> boolean().
xal_tgen_valid_p(F) ->
    case (is_list(F) andalso F =/= []) of
        true ->
            case al_truthy(xal_xif_proper_list_p(F)) of
                true ->
                    case (xal_list_len(F) =:= 6) of
                        true ->
                            case al_truthy(xal_tgen_name_p(al_nth(1, F))) of
                                true ->
                                    case (al_null(al_nth(2, F)) orelse (al_nth(2, F) =:= true)) of
                                        true ->
                                            case al_truthy(xal_tgen_def_p(al_nth(3, F), al_nth(1, F))) of
                                                true ->
                                                    case al_truthy(xal_tgen_links_p(al_nth(4, F), xal_tgen_mod_of(al_nth(1, F)))) of
                                                        true ->
                                                            xal_tgen_frees_p(al_nth(5, F));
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

%% The free-reference list: a proper list of published names.
% -spec xal_tgen_frees_p(any()) -> boolean().
xal_tgen_frees_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xal_tgen_name_p(al_car(Xs)))) of
            true -> xal_tgen_frees_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Parsed `__xa_tgen_meta` records among a list of pulled metadata texts, plus the import shape of the Wave-T18E
%% parameterized-impl and default-method records (`xal-xu-tgen-forms`), whose link and free lists work the same way.
% -spec xal_tgen_forms(xal_strlist(), list(any())) -> list(any()).
xal_tgen_forms(Metas, Acc) ->
    case (Metas =:= nil orelse Metas =:= []) of
        true -> Acc;
        false ->
            xal_tgen_forms(
                al_cdr(Metas),
                case al_truthy(string_eq_at(al_car(Metas), 0, "(__xa_tgen_meta")) of
                    true ->
                        R = al_try_parse_lisp(al_car(Metas)),
                        case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
                            true -> al_cons(al_car(al_at(R, 1)), Acc);
                            false -> Acc
                        end;
                    false -> xal_xu_tgen_forms(al_car(Metas), Acc)
                end
            )
    end.

%% Adds every string of a list to a set unless `self` (the caller's own definitions) holds it.
% -spec xal_tgen_add_names(any(), xal_strset(), xal_strset()) -> xal_strset().
xal_tgen_add_names(Xs, Self, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case maps:is_key(al_car(Xs), Self) of
            true -> xal_tgen_add_names(al_cdr(Xs), Self, Acc);
            false -> xal_tgen_add_names(al_cdr(Xs), Self, al_put(Acc, al_car(Xs), true))
        end
    end.

%% Adds the link-list names of one record to a set unless `self` holds them.
% -spec xal_tgen_add_links(any(), xal_strset(), xal_strset()) -> xal_strset().
xal_tgen_add_links(Ls, Self, Acc) ->
    case (not (is_list(Ls) andalso Ls =/= [])) of
        true -> Acc;
        false -> case maps:is_key(al_nth(0, al_car(Ls)), Self) of
            true -> xal_tgen_add_links(al_cdr(Ls), Self, Acc);
            false -> xal_tgen_add_links(al_cdr(Ls), Self, al_put(Acc, al_nth(0, al_car(Ls)), true))
        end
    end.

%% The candidate references the imported templates of a record list add to a caller: each record's free
%% references and linked functions, never a name the caller defines itself (a caller definition must not be
%% overridden by an extern, and one that collides with a template reference is refused by the caller's compile).
% -spec xal_tgen_tokens(list(any()), xal_strset(), xal_strset()) -> xal_strset().
xal_tgen_tokens(Fs, Self, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            xal_tgen_tokens(
                al_cdr(Fs),
                Self,
                xal_tgen_add_links(
                    al_nth(4, al_car(Fs)),
                    Self,
                    xal_tgen_add_names(al_nth(5, al_car(Fs)), Self, Acc)
                )
            )
    end.

%% Extern entry value of one link-list entry, in the `xal-ext-sig-val` shape.
% -spec xal_tgen_ext_val(any()) -> any().
xal_tgen_ext_val(E) ->
    Ar = al_nth(1, E),
    Um = al_nth(2, E),
    Cm = al_nth(3, E),
    case (Cm > 0) of
        true -> [Ar | al_cons(Um, Cm)];
        false -> case (Um > 0) of
            true -> al_cons(Ar, Um);
            false -> Ar
        end
    end.

%% Map of the externs the link lists of a record list declare, `name -> extern value`.
% -spec xal_tgen_link_map(list(any()), #{string() => any()}) -> #{string() => any()}.
xal_tgen_link_map(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false -> xal_tgen_link_map(al_cdr(Fs), xal_tgen_link_map_one(al_nth(4, al_car(Fs)), Acc))
    end.

%% Adds one record's link-list entries to an extern map.
% -spec xal_tgen_link_map_one(any(), #{string() => any()}) -> #{string() => any()}.
xal_tgen_link_map_one(Ls, Acc) ->
    case (not (is_list(Ls) andalso Ls =/= [])) of
        true -> Acc;
        false -> xal_tgen_link_map_one(al_cdr(Ls), al_put(Acc, al_nth(0, al_car(Ls)), xal_tgen_ext_val(al_car(Ls))))
    end.

%% Pull closure of a unit's imported templates: their symbols are scanned like the unit's own candidate references,
%% pulling the sibling units and signatures they name, until no new symbol appears (bounded, since each round only
%% grows `toks`). Returns (vec mods sigs toks forms).
% -spec xal_tgen_extend(integer(), list(), any(), any(), xal_strset(), integer(), xal_strset()) -> list().
xal_tgen_extend(Self, Ictx, Mods, Sigs, Toks, Rounds, Own) ->
    Fs = xal_tgen_forms(xal_xif_mods_metas(xal_xif_sort_fx(maps:keys(Mods)), al_at(Ictx, 0), nil), nil),
    Ntoks = xal_tgen_tokens(Fs, Own, Toks),
    case ((Fs =:= nil orelse Fs =:= []) orelse (al_len(Ntoks) =:= al_len(Toks)) orelse (Rounds > 64)) of
        true -> al_vec([Mods, Sigs, Ntoks, Fs]);
        false ->
            Bin = xal_xif_names_bin(xal_sort_str_list(maps:keys(Ntoks)), nil),
            R = xal_xif_scan_cands(Bin, 0, al_len(Bin), Self, Ictx, Mods, Sigs),
            Seed = xal_xif_closure_seed(
                maps:keys(al_at(R, 1)),
                al_at(Ictx, 2),
                maps:keys(al_at(R, 0)),
                al_at(Ictx, 0),
                nil
            ),
            M2 = xal_xif_meta_closure(Seed, Self, Ictx, al_at(R, 0)),
            xal_tgen_extend(Self, Ictx, M2, al_at(R, 1), Ntoks, al_wrap((Rounds + 1)), Own)
    end.

%% Adds the names of a packed `[u32 len, name]*` table to a set: applied to a unit's XSG8 pruned references, the
%% names it both references and defines itself (public, `def-` and module members alike).
% -spec xal_tgen_bin_names(string(), integer(), integer(), any()) -> xal_strset().
xal_tgen_bin_names(Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Nm, Np} = xal_read_str_at(Bin, Pos),
            xal_tgen_bin_names(Bin, Np, N, al_put(Acc, Nm, true))
    end.

%% Adds the extern entries of a template link map that a unit's externs alist does not already carry.
% -spec xal_tgen_add_externs(list(xal_stranypair()), #{string() => any()}) -> list(xal_stranypair()).
xal_tgen_add_externs(Exts, Lm) ->
    case (al_len(Lm) =:= 0) of
        true -> Exts;
        false ->
            Have = xal_tgen_ext_names(Exts, #{}),
            xal_tgen_add_externs_loop(maps:keys(Lm), Lm, Have, Exts)
    end.

%% The names of an externs alist.
% -spec xal_tgen_ext_names(list(xal_stranypair()), xal_strset()) -> xal_strset().
xal_tgen_ext_names(Exts, Acc) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> Acc;
        false -> xal_tgen_ext_names(al_cdr(Exts), al_put(Acc, al_car(al_car(Exts)), true))
    end.

%% Appends every link-map entry whose name `have` lacks.
% -spec xal_tgen_add_externs_loop(xal_strlist(), #{string() => any()}, xal_strset(), list(xal_stranypair())) -> list(xal_stranypair()).
xal_tgen_add_externs_loop(Ks, Lm, Have, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            xal_tgen_add_externs_loop(
                al_cdr(Ks),
                Lm,
                Have,
                case maps:is_key(al_car(Ks), Have) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_car(Ks), maps:get(al_car(Ks), Lm, nil)), Acc)
                end
            )
    end.

%% A COMDAT symbol: the function or closure symbol of a compiler-generated `__xat_` definition (a template instance
%% or impl helper). No source definition can spell such a name (compiler and linker reject it), and every unit derives
%% it identically from one published template and the manifest's single impl per `(trait, type)`.
% -spec xal_comdat_sym_p(string()) -> boolean().
xal_comdat_sym_p(Sym) ->
    case (al_truthy(string_eq_at(Sym, 0, "xfn:")) orelse al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
        true ->
            (string_find(Sym, "__xat_", 0) >= 0);
        false -> nil
    end.

%% Lowercase function name a `xfn:` / `xclo:` symbol carries (the CAP_EXPORT / UNIQ_EXPORT key).
% -spec xal_dup_sym_fn(string()) -> string().
xal_dup_sym_fn(Sym) ->
    string:lowercase(al_sub(Sym, case al_truthy(string_eq_at(Sym, 0, "xfn:")) of
    true -> 4;
    false -> 5
end, al_len(Sym))).

%% Two definers of one COMDAT symbol must export the same capability, uniqueness and (Wave-T18) borrow masks for it.
% -spec xal_comdat_agree_p(string(), list(), list()) -> boolean().
xal_comdat_agree_p(Sym, A, B) ->
    Fn = xal_dup_sym_fn(Sym),
    case al_truthy(xal_t18c_comdat_bor_agree_p(Fn, A, B)) of
        true ->
            ((maps:get(Fn, xal_unpack_u64_map(al_at(A, 18)), nil) =:= maps:get(Fn, xal_unpack_u64_map(al_at(B, 18)), nil)) andalso
                (maps:get(Fn, xal_unpack_u64_map(al_at(A, 16)), nil) =:= maps:get(Fn, xal_unpack_u64_map(al_at(B, 16)), nil)));
        false -> nil
    end.

%% Wave-T15 (Section 3.6): two definers of one COMDAT symbol fold only when both record a generated-body identity
%% for it and the identities are equal; a missing or differing identity is a link error, never a fold. The compiler
%% records the identity as the `__xat_gid:<fn>` entry of the object's CAP_EXPORT table (`xa-trmp-fmt-gen-idents`),
%% a name no function can take, so every object format and cache path carries it unchanged.
% -spec xal_comdat_ident_p(string(), list(), list()) -> boolean().
xal_comdat_ident_p(Sym, A, B) ->
    K = ("__xat_gid:" ++ xal_dup_sym_fn(Sym)),
    Ia = maps:get(K, xal_unpack_u64_map(al_at(A, 18)), nil),
    Ib = maps:get(K, xal_unpack_u64_map(al_at(B, 18)), nil),
    ((not (Ia =:= nil orelse Ia =:= [])) andalso
        (not (Ib =:= nil orelse Ib =:= [])) andalso
        (Ia =:= Ib)).

%% Checks one packed `[u32 off, u32 slen, sym]*` definition table of user object `idx` against the owners seen so far.
% -spec xal_dup_syms_bin(string(), integer(), integer(), integer(), list(), xal_intmap(), xal_idxvecmap()) -> list().
xal_dup_syms_bin(Bin, Pos, N, Idx, Obj, Owners, Objs) ->
    case (Pos >= N) of
        true -> al_vec([Owners, nil]);
        false ->
            Slen = xal_read_u32_at(Bin, al_wrap((Pos + 4))),
            S0 = al_wrap((Pos + 8)),
            Sym = xal_read_slice_at(Bin, S0, Slen, "def sym"),
            Prev = case (al_truthy(string_eq_at(Sym, 0, "xfn:")) orelse al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
                true -> maps:get(Sym, Owners, nil);
                false -> nil
            end,
            case ((Prev =:= nil orelse Prev =:= []) orelse (Prev =:= Idx)) of
                true -> xal_dup_syms_bin(
                    Bin,
                    al_wrap((S0 + Slen)),
                    N,
                    Idx,
                    Obj,
                    case (al_truthy(string_eq_at(Sym, 0, "xfn:")) orelse al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
                        true -> al_put(Owners, Sym, Idx);
                        false -> Owners
                    end,
                    Objs
                );
                false -> case (not al_truthy(xal_comdat_sym_p(Sym))) of
                    true -> al_vec([
                        Owners,
                        ("Link error: symbol " ++ Sym ++ " is defined by both units " ++ al_at(maps:get(Prev, Objs, nil), 0) ++ " and " ++ al_at(Obj, 0))
                    ]);
                    false -> case (not al_truthy(xal_comdat_agree_p(Sym, maps:get(Prev, Objs, nil), Obj))) of
                        true -> al_vec([
                            Owners,
                            ("Link error: template instance " ++ Sym ++ " has different capability or uniqueness exports in units " ++ al_at(maps:get(Prev, Objs, nil), 0) ++ " and " ++ al_at(Obj, 0))
                        ]);
                        false -> case (not al_truthy(xal_comdat_ident_p(Sym, maps:get(Prev, Objs, nil), Obj))) of
                            true -> al_vec([
                                Owners,
                                ("Link error: generated symbol " ++ Sym ++ " differs between " ++ al_at(maps:get(Prev, Objs, nil), 0) ++ " and " ++ al_at(Obj, 0))
                            ]);
                            false -> xal_dup_syms_bin(Bin, al_wrap((S0 + Slen)), N, Idx, Obj, Owners, Objs)
                        end
                    end
                end
            end
    end.

%% Walks every user object's global text and deferred closure definitions in manifest order (`xal-check-dup-syms`).
% -spec xal_dup_syms_loop(list(xal_idxobjpair()), xal_intmap(), xal_idxvecmap()) -> any().
xal_dup_syms_loop(Iobjs, Owners, Objs) ->
    case (Iobjs =:= nil orelse Iobjs =:= []) of
        true -> nil;
        false ->
            Idx = al_car(al_car(Iobjs)),
            Obj = al_cdr(al_car(Iobjs)),
            case (al_truthy(al_at(Obj, 2)) orelse (not al_truthy(xal_obj_has_local_pfx(al_at(Obj, 0))))) of
                true -> xal_dup_syms_loop(al_cdr(Iobjs), Owners, Objs);
                false ->
                    Objs1 = al_put(Objs, Idx, Obj),
                    R1 = xal_dup_syms_bin(al_at(Obj, 7), 0, al_len(al_at(Obj, 7)), Idx, Obj, Owners, Objs1),
                    R2 = case al_truthy(al_at(R1, 1)) of
                        true -> R1;
                        false -> xal_dup_syms_bin(al_at(Obj, 15), 0, al_len(al_at(Obj, 15)), Idx, Obj, al_at(R1, 0), Objs1)
                    end,
                    case al_truthy(al_at(R2, 1)) of
                        true -> al_at(R2, 1);
                        false -> xal_dup_syms_loop(al_cdr(Iobjs), al_at(R2, 0), Objs1)
                    end
            end
    end.

%% Rejects a function or closure symbol two user units both define, except a COMDAT `__xat_` duplicate whose
%% exports agree; the layout passes then keep its first definition (`xal-reg-defs-loop`, `xal-scan-xclo-defs-loop`).
%% Returns an error string or nil.
% -spec xal_check_dup_syms(list(xal_idxobjpair())) -> any().
xal_check_dup_syms(Iobjs) ->
    xal_dup_syms_loop(Iobjs, #{}, #{}).

%% Capability mask of an `S` stub's trailing capability spec (the form before its `nil` body), or 0.
% -spec xal_stub_cap_mask(any()) -> integer().
xal_stub_cap_mask(Stub) ->
    N = case al_truthy(xal_xif_proper_list_p(Stub)) of
        true -> xal_list_len(Stub);
        false -> 0
    end,
    C = case (N >= 5) of
        true -> al_nth(al_wrap((N - 2)), Stub);
        false -> nil
    end,
    case al_truthy(xal_tgen_bang_p(C)) of
        true -> xal_cap_tok_mask(string:lowercase(al_str(C)));
        false -> case ((is_list(C) andalso C =/= []) andalso al_truthy(xal_tgen_cap_spec_p(C))) of
            true -> xal_stub_cap_list_mask(C, 0);
            false -> 0
        end
    end.

%% Sum of the masks of a list of `!cap` symbols.
% -spec xal_stub_cap_list_mask(any(), integer()) -> integer().
xal_stub_cap_list_mask(Cs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Acc;
        false -> xal_stub_cap_list_mask(al_cdr(Cs), (Acc bor xal_cap_tok_mask(string:lowercase(al_str(al_car(Cs))))))
    end.

%% Seeds the capability masks of the Wave-T9C impl helpers (`__xat_impl_*`) from their `S` stubs. No source scan sees a
%% lowered impl name, so without this a caller's extern for an effectful impl method carries mask 0 and either fails
%% the link-time CAP_EXPORT equality or misses the caller's compile-time capability check.
% -spec xal_xif_seed_impl_caps(xal_strlist(), xal_vecmap(), xal_intmap()) -> xal_intmap().
xal_xif_seed_impl_caps(Names, Smap, Cmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Cmap;
        false ->
            Nm = al_car(Names),
            xal_xif_seed_impl_caps(
                al_cdr(Names),
                Smap,
                case (al_truthy(string_eq_at(Nm, 0, "__xat_impl_")) andalso (not maps:is_key(Nm, Cmap))) of
                    true ->
                        R = al_try_parse_lisp(al_at(maps:get(Nm, Smap, nil), 2)),
                        St = case ((al_at(R, 0) =:= ok) andalso al_pairp(al_at(R, 1))) of
                            true -> al_car(al_at(R, 1));
                            false -> nil
                        end,
                        Cm = case (St =:= nil orelse St =:= []) of
                            true -> 0;
                            false -> xal_stub_cap_mask(St)
                        end,
                        case (Cm > 0) of
                            true -> al_put(Cmap, Nm, Cm);
                            false -> Cmap
                        end;
                    false -> Cmap
                end
            )
    end.

%% Stdlib-override set `acc` plus every XIF1 signature name that user units `i..n-1` publish over a stdlib export. A
%% generated struct, ADT or newtype helper (`get-or` of `(newtype Get i64 or)`) overrides the stdlib function at link
%% time like a top-level `def`, but only the `def` reaches the source scan's override set.
% -spec xal_sig_stdlib_overrides(integer(), integer(), xal_idxvecmap(), xal_intmap(), xal_strset()) -> xal_strset().
xal_sig_stdlib_overrides(I, N, Imap, Std, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xal_sig_stdlib_overrides(
                al_wrap((I + 1)),
                N,
                Imap,
                Std,
                xal_sig_overrides_of(al_at(maps:get(I, Imap, nil), 2), Std, Acc)
            )
    end.

%% One unit's signature loop of `xal-sig-stdlib-overrides`.
% -spec xal_sig_overrides_of(xal_veclist(), xal_intmap(), xal_strset()) -> xal_strset().
xal_sig_overrides_of(Sigs, Std, Acc) ->
    case (Sigs =:= nil orelse Sigs =:= []) of
        true -> Acc;
        false ->
            Low = string:lowercase(al_at(al_car(Sigs), 0)),
            xal_sig_overrides_of(
                al_cdr(Sigs),
                Std,
                case maps:is_key(Low, Std) of
                    true -> al_put(Acc, Low, true);
                    false -> Acc
                end
            )
    end.

%% Gives each signature of `smap` that overrides a stdlib function without a scanned `def` (in `ovr`, not in `sovr`) its
%% own arity and drops the stdlib's unique, capability and borrow masks, as `xal-merge-top-ord-bin` does for a `def`,
%% so a caller's extern for such a helper is checked against the helper it links to, not the stdlib function.
% -spec xal_sig_override_sigs(xal_strlist(), xal_vecmap(), xal_strset(), xal_strset(), xal_intmap(), xal_intmap(), xal_intmap()) -> any().
xal_sig_override_sigs(Names, Smap, Ovr, Sovr, Gmap, Umap, Cmap) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> {values, Gmap, Umap, Cmap};
        false ->
            Nm = al_car(Names),
            Low = string:lowercase(Nm),
            case (maps:is_key(Low, Ovr) andalso (not maps:is_key(Low, Sovr))) of
                true ->
                    xal_sig_override_sigs(
                        al_cdr(Names),
                        Smap,
                        Ovr,
                        Sovr,
                        al_put(Gmap, Nm, al_at(maps:get(Nm, Smap, nil), 1)),
                        case maps:is_key(Nm, Umap) of
                            true -> maps:remove(Nm, Umap);
                            false -> Umap
                        end,
                        xal_t18c_del_bor(
                            case maps:is_key(Nm, Cmap) of
                                true -> maps:remove(Nm, Cmap);
                                false -> Cmap
                            end,
                            Nm
                        )
                    );
                false -> xal_sig_override_sigs(al_cdr(Names), Smap, Ovr, Sovr, Gmap, Umap, Cmap)
            end
    end.

%% Encode an unsigned 32-bit big-endian integer as a 4-byte binary string for COFF `.lib` linker member `/`.
% local
% -spec xal_coff_u32be(integer()) -> string().
xal_coff_u32be(V) ->
    xal_bytes_of([((V bsr 24) band 255), ((V bsr 16) band 255), ((V bsr 8) band 255), (V band 255)]).

%% Validate a Win64 x86-64 COFF `.obj` header (`IMAGE_FILE_MACHINE_AMD64 == 0x8664` and in-bounds symbol table).
% local
% -spec xal_coff_x64_valid_p(string()) -> boolean().
xal_coff_x64_valid_p(Bs) ->
    N = al_len(Bs),
    case (N < 20) of
        true -> nil;
        false ->
            Mach = xal_elf_u16le(Bs, 0),
            SymOff = xal_u32_le(Bs, 8),
            Nsyms = xal_u32_le(Bs, 12),
            ((Mach =:= 34404) andalso
                ((SymOff =:= 0) orelse
                    ((SymOff >= 20) andalso (al_wrap((SymOff + al_wrap((Nsyms * 18)))) =< N))))
    end.

%% Decode a COFF symbol name at `pos` (8-byte inline short name or `strtab-off + offset` long name within `strtab-end`).
% local
% -spec xal_coff_sym_name(string(), integer(), integer(), integer()) -> string().
xal_coff_sym_name(Bs, Pos, StrtabOff, StrtabEnd) ->
    case (xal_u32_le(Bs, Pos) =:= 0) of
        true ->
            Rel = xal_u32_le(Bs, al_wrap((Pos + 4))),
            Soff = al_wrap((StrtabOff + Rel)),
            case ((Rel < 4) orelse (Soff >= StrtabEnd)) of
                true -> "";
                false ->
                    Nul = bytes_find_byte_in(Bs, Soff, StrtabEnd, 0),
                    al_sub(Bs, Soff, case (Nul >= Soff) of
    true -> Nul;
    false -> StrtabEnd
end)
            end;
        false ->
            Lim = al_wrap((Pos + 8)),
            Nul_1 = bytes_find_byte_in(Bs, Pos, Lim, 0),
            al_sub(Bs, Pos, case (Nul_1 >= Pos) of
    true -> Nul_1;
    false -> Lim
end)
    end.

%% Collect defined external COFF symbol names (`SectionNumber > 0`, `StorageClass == 2`), deduplicating strtab offsets
%% and symbol names and bounding total extracted bytes to O(N) against overlapping strtab OOM bombs.
% local
% -spec xal_coff_ext_syms_go(string(), integer(), integer(), integer(), integer(), integer(), #{integer() => boolean()}, xal_strset(), integer(), xal_strlist()) -> xal_strlist().
xal_coff_ext_syms_go(Bs, SymOff, Nsyms, StrtabOff, StrtabEnd, Idx, SeenRel, SeenNm, Rem, Acc) ->
    case ((Idx >= Nsyms) orelse (Rem =< 0)) of
        true -> lists:reverse(Acc);
        false ->
            Pos = al_wrap((SymOff + al_wrap((Idx * 18)))),
            Sec = xal_elf_u16le(Bs, al_wrap((Pos + 12))),
            Sclass = al_at(Bs, al_wrap((Pos + 16))),
            Naux = al_at(Bs, al_wrap((Pos + 17))),
            NextIdx = al_wrap((Idx + al_wrap((1 + Naux)))),
            case ((Sec > 0) andalso (Sec < 32768) andalso (Sclass =:= 2)) of
                true ->
                    case (xal_u32_le(Bs, Pos) =:= 0) of
                        true ->
                            Rel = xal_u32_le(Bs, al_wrap((Pos + 4))),
                            Soff = al_wrap((StrtabOff + Rel)),
                            case ((Rel < 4) orelse (Soff >= StrtabEnd) orelse maps:is_key(Rel, SeenRel)) of
                                true -> xal_coff_ext_syms_go(Bs, SymOff, Nsyms, StrtabOff, StrtabEnd, NextIdx, SeenRel, SeenNm, Rem, Acc);
                                false ->
                                    Nul = bytes_find_byte_in(Bs, Soff, StrtabEnd, 0),
                                    S1 = case (Nul >= Soff) of
                                        true -> Nul;
                                        false -> StrtabEnd
                                    end,
                                    Slen = al_wrap((S1 - Soff)),
                                    SeenRel1 = al_put(SeenRel, Rel, true),
                                    case ((Slen =< 0) orelse (Slen > Rem)) of
                                        true ->
                                            xal_coff_ext_syms_go(
                                                Bs,
                                                SymOff,
                                                Nsyms,
                                                StrtabOff,
                                                StrtabEnd,
                                                NextIdx,
                                                SeenRel1,
                                                SeenNm,
                                                case (Slen > Rem) of
                                                    true -> 0;
                                                    false -> Rem
                                                end,
                                                Acc
                                            );
                                        false ->
                                            Nm = al_sub(Bs, Soff, S1),
                                            case maps:is_key(Nm, SeenNm) of
                                                true -> xal_coff_ext_syms_go(Bs, SymOff, Nsyms, StrtabOff, StrtabEnd, NextIdx, SeenRel1, SeenNm, Rem, Acc);
                                                false ->
                                                    xal_coff_ext_syms_go(
                                                        Bs,
                                                        SymOff,
                                                        Nsyms,
                                                        StrtabOff,
                                                        StrtabEnd,
                                                        NextIdx,
                                                        SeenRel1,
                                                        al_put(SeenNm, Nm, true),
                                                        al_wrap((Rem - Slen)),
                                                        al_cons(Nm, Acc)
                                                    )
                                            end
                                    end
                            end;
                        false ->
                            Nm_1 = xal_coff_sym_name(Bs, Pos, StrtabOff, StrtabEnd),
                            case ((al_len(Nm_1) =< 0) orelse maps:is_key(Nm_1, SeenNm) orelse (al_len(Nm_1) > Rem)) of
                                true ->
                                    xal_coff_ext_syms_go(
                                        Bs,
                                        SymOff,
                                        Nsyms,
                                        StrtabOff,
                                        StrtabEnd,
                                        NextIdx,
                                        SeenRel,
                                        SeenNm,
                                        case (al_len(Nm_1) > Rem) of
                                            true -> 0;
                                            false -> Rem
                                        end,
                                        Acc
                                    );
                                false ->
                                    xal_coff_ext_syms_go(
                                        Bs,
                                        SymOff,
                                        Nsyms,
                                        StrtabOff,
                                        StrtabEnd,
                                        NextIdx,
                                        SeenRel,
                                        al_put(SeenNm, Nm_1, true),
                                        al_wrap((Rem - al_len(Nm_1))),
                                        al_cons(Nm_1, Acc)
                                    )
                            end
                    end;
                false -> xal_coff_ext_syms_go(Bs, SymOff, Nsyms, StrtabOff, StrtabEnd, NextIdx, SeenRel, SeenNm, Rem, Acc)
            end
    end.

%% Collect all defined external symbol names (`SectionNumber > 0`, `StorageClass == 2`) from a COFF `.obj`.
% local
% -spec xal_coff_ext_syms_loop(string(), integer(), integer(), integer(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_coff_ext_syms_loop(Bs, SymOff, Nsyms, StrtabOff, StrtabEnd, Idx, Acc) ->
    xal_coff_ext_syms_go(
        Bs,
        SymOff,
        Nsyms,
        StrtabOff,
        StrtabEnd,
        Idx,
        #{},
        #{},
        al_wrap((al_wrap((al_len(Bs) * 2)) + 65536)),
        Acc
    ).

%% Right-pad `s` with ASCII spaces to exact width `w` (truncating if longer) for `ar` headers.
% local
% -spec xal_coff_sp_pad(string(), integer(), xal_strlist()) -> string().
xal_coff_sp_pad(S, W, Acc) ->
    N = al_len(S),
    case (N >= W) of
        true -> al_sub(S, 0, W);
        false -> case (al_wrap((N + xal_list_len(Acc))) =:= W) of
            true -> (S ++ bytes_concat(Acc));
            false -> xal_coff_sp_pad(S, W, al_cons(" ", Acc))
        end
    end.

%% Format a 60-byte standard `ar` member header for COFF `.lib` archives.
% local
% -spec xal_coff_ar_hdr(string(), integer(), string()) -> string().
xal_coff_ar_hdr(Name, Sz, Mode) ->
    (xal_coff_sp_pad(Name, 16, nil) ++ "0           " ++ "0     " ++ "0     " ++ xal_coff_sp_pad(Mode, 8, nil) ++ xal_coff_sp_pad(al_str(Sz), 10, nil) ++ "`\n").

%% Repeat `u32be(off)` `cnt` times for the COFF `.lib` first-linker member offset table.
% local
% -spec xal_coff_rep_off(string(), integer(), xal_strlist()) -> string().
xal_coff_rep_off(OffB, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> bytes_concat(Acc);
        false -> xal_coff_rep_off(OffB, al_wrap((Cnt - 1)), al_cons(OffB, Acc))
    end.

%% Concatenate `syms` as NUL-terminated strings for the COFF `.lib` first-linker member string table.
% local
% -spec xal_coff_nul_join(xal_strlist(), xal_strlist()) -> string().
xal_coff_nul_join(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_coff_nul_join(al_cdr(Syms), [bytes_byte(0) | al_cons(al_car(Syms), Acc)])
    end.

%% Pack a single Win64 COFF `.obj` into a standard COFF `.lib` archive (`!<arch>\n` + `/` linker member + `<name>/`).
% local
% -spec xal_coff_lib_pack(string(), string()) -> string().
xal_coff_lib_pack(MemberName, ObjBytes) ->
    N = al_len(ObjBytes),
    SymOff = xal_u32_le(ObjBytes, 8),
    Nsyms = xal_u32_le(ObjBytes, 12),
    StrtabOff = al_wrap((SymOff + al_wrap((Nsyms * 18)))),
    StrtabSz = case (al_wrap((StrtabOff + 4)) =< N) of
        true -> xal_u32_le(ObjBytes, StrtabOff);
        false -> 0
    end,
    StrtabEnd = case (StrtabSz < 4) of
        true -> StrtabOff;
        false ->
            E = al_wrap((StrtabOff + StrtabSz)),
            case (E < N) of
                true -> E;
                false -> N
            end
    end,
    Syms = case ((SymOff > 0) andalso (Nsyms > 0)) of
        true -> xal_coff_ext_syms_loop(ObjBytes, SymOff, Nsyms, StrtabOff, StrtabEnd, 0, nil);
        false -> nil
    end,
    Cnt = xal_list_len(Syms),
    StrTbl = xal_coff_nul_join(Syms, nil),
    TocLen = al_wrap((4 + al_wrap((al_wrap((Cnt * 4)) + al_len(StrTbl))))),
    TocPad = case ((TocLen band 1) =:= 1) of
        true -> "\n";
        false -> ""
    end,
    MemOff = al_wrap((68 + al_wrap((TocLen + al_len(TocPad))))),
    TocBody = (xal_coff_u32be(Cnt) ++ xal_coff_rep_off(xal_coff_u32be(MemOff), Cnt, nil) ++ StrTbl),
    ObjPad = case ((N band 1) =:= 1) of
        true -> "\n";
        false -> ""
    end,
    bytes_concat(
        [
            "!<arch>\n",
            xal_coff_ar_hdr("/", TocLen, "0"),
            TocBody,
            TocPad,
            xal_coff_ar_hdr((MemberName ++ "/"), N, "100644"),
            ObjBytes,
            ObjPad
        ]
    ).

%% Build `xa-compile-air-obj-cli` argv for iOS (`--lib` enforced), iOS-Sim (`--lib`), or Win64 COFF targets.
% local
% -spec xal_ext_obj_argv(string(), string(), string(), string(), string(), string(), string(), xal_strlist()) -> xal_strlist().
xal_ext_obj_argv(CompBin, Target, TcMode, InFlag, InVal, OutObj, Cwd, DbgSrcs) ->
    IsIos = ((Target =:= "aarch64-apple-ios") orelse (Target =:= "aarch64-apple-ios-sim")),
    B0 = ([CompBin, "--call", "xa-compile-air-obj-cli", "--", "--target", Target] ++ case al_truthy(IsIos) of
    true -> ["--lib", "--out-obj", OutObj];
    false -> ["--out-obj", OutObj]
end),
    B1 = case al_truthy(xal_o2_mode_p(TcMode)) of
        true -> (B0 ++ ["-O2"]);
        false -> (B0 ++ ["-O1"])
    end,
    B2 = case (string_find(TcMode, "strict", 0) >= 0) of
        true -> (B1 ++ ["--strict-types"]);
        false -> case (string_find(TcMode, "notc", 0) >= 0) of
            true -> (B1 ++ ["--no-typecheck"]);
            false -> B1
        end
    end,
    B3 = case (string_find(TcMode, "verify-ir", 0) >= 0) of
        true -> (B2 ++ ["--verify-ir"]);
        false -> B2
    end,
    B4 = case (string_find(TcMode, "+fp-contract=fast", 0) >= 0) of
        true -> (B3 ++ ["--fp-contract=fast"]);
        false -> B3
    end,
    Lse = case al_truthy(IsIos) of
        true -> xal_a64_lse_dd_flag(TcMode);
        false -> nil
    end,
    Dp = case al_truthy(IsIos) of
        true -> xal_a64_dp_dd_flag(TcMode);
        false -> nil
    end,
    B5 = case al_truthy(Lse) of
        true -> (B4 ++ [Lse]);
        false -> B4
    end,
    B6 = case al_truthy(Dp) of
        true -> (B5 ++ [Dp]);
        false -> B5
    end,
    Dflags = xal_dbg_obj_cli_flags(TcMode, Cwd, DbgSrcs),
    B7 = case al_truthy(Dflags) of
        true -> (B6 ++ Dflags);
        false -> B6
    end,
    (B7 ++ [InFlag, InVal]).

%% Compile or reuse the cached iOS Mach-O `.o` or Win64 COFF `.obj` using the verified compiler snapshot and
%% TOCTOU-free staged source copies, with key-bound SHA-256 verification and mode-0600 atomic cache publication.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_ext_ensure_obj(string(), list(integer()), list(), xal_strlist(), any(), list(), string(), string()) -> any().
xal_ext_ensure_obj(Target, TopoIdxs, Fvec, OrdHashes, SrcMap, Compiler, TcMode, CacheDir) ->
    IsWin = (Target =:= "x86_64-pc-windows-msvc"),
    CompKey = al_at(Compiler, 1),
    DbgP = xal_dbg_mode_p(TcMode),
    Cwd = case al_truthy(DbgP) of
        true -> xal_dbg_cwd();
        false -> ""
    end,
    AbsPaths = case al_truthy(DbgP) of
        true -> xal_dbg_abs_paths(Cwd, xal_macho_idx_field(TopoIdxs, Fvec, 1, nil), nil);
        false -> nil
    end,
    DbgSrcs = case al_truthy(DbgP) of
        true -> lists:reverse(AbsPaths);
        false -> nil
    end,
    Okey = case al_truthy(DbgP) of
        true -> xal_hash16_multi(["ext-obj-dbg-v1" | [CompKey | [Target | [TcMode | al_cons(Cwd, (AbsPaths ++ OrdHashes))]]]]);
        false -> xal_hash16_multi(["ext-obj-v1" | [CompKey | [Target | al_cons(TcMode, OrdHashes)]]])
    end,
    Pfx = case al_truthy(IsWin) of
        true -> "coff_";
        false -> "ios_"
    end,
    Ext = case al_truthy(IsWin) of
        true -> ".obj";
        false -> ".o"
    end,
    Dom = case al_truthy(IsWin) of
        true -> "COFF-OBJ-V1\n";
        false -> "IOS-OBJ-V1\n"
    end,
    ObjPath = xal_path_join(CacheDir, (Pfx ++ Okey ++ Ext)),
    ShaPath = xal_path_join(CacheDir, (Pfx ++ Okey ++ ".sha256")),
    CObj = xal_read_input(ObjPath),
    CSha = xal_read_input(ShaPath),
    ValidC = case is_list(CObj) of
        true ->
            case al_truthy(IsWin) of
                true -> xal_coff_x64_valid_p(CObj);
                false -> xal_macho_arm64_valid_p(CObj)
            end;
        false -> nil
    end,
    HitP = case al_truthy(ValidC) of
        true ->
            (is_list(CSha) andalso (xal_sha256_hex((Dom ++ Okey ++ "\n" ++ CObj)) =:= CSha));
        false -> nil
    end,
    case al_truthy(HitP) of
        true -> {values, ObjPath, CObj, true, nil};
        false ->
            Snap0 = al_at(Compiler, 0),
            CompBytes = al_vec_get_or(Compiler, 7, nil),
            CompBin = case (is_list(Snap0) andalso (al_len(Snap0) > 0)) of
                true -> Snap0;
                false -> case is_list(CompBytes) of
                    true -> xal_ensure_cached_compiler_snap(CacheDir, CompKey, CompBytes);
                    false -> nil
                end
            end,
            case (CompBin =:= nil orelse CompBin =:= []) of
                true -> {values, nil, nil, nil, ("Cannot materialize private compiler snapshot for " ++ Target ++ " build")};
                false ->
                    TmpTag = al_str(sys_time_ns()),
                    StageDir = (ObjPath ++ ".src." ++ TmpTag),
                    case (not al_truthy(sys_mkdir(StageDir))) of
                        true -> {values, nil, nil, nil, ("Cannot create private source staging directory: " ++ StageDir)};
                        false ->
                            {values, StagedPaths, Serr} = xal_macho_stage_srcs(TopoIdxs, Fvec, SrcMap, StageDir, 0, nil),
                            case al_truthy(Serr) of
                                true ->
                                    xal_macho_unlink_list(StagedPaths),
                                    xal_rm_empty_stage(StageDir),
                                    {values, nil, nil, nil, Serr};
                                false ->
                                    TmpObj = (ObjPath ++ ".tmp." ++ TmpTag),
                                    SingleP = ((is_list(StagedPaths) andalso StagedPaths =/= []) andalso al_null(al_cdr(StagedPaths))),
                                    TmpMan = case al_truthy(SingleP) of
                                        true -> nil;
                                        false -> (ObjPath ++ ".man." ++ TmpTag)
                                    end,
                                    _Wm = case al_truthy(TmpMan) of
                                        true -> bytes_write_file(bytes_concat(xal_macho_man_lines(StagedPaths, nil)), TmpMan, 384);
                                        false -> nil
                                    end,
                                    Argv = xal_ext_obj_argv(
                                        CompBin,
                                        Target,
                                        TcMode,
                                        case al_truthy(TmpMan) of
                                            true -> "--aln-manifest";
                                            false -> "--file"
                                        end,
                                        case TmpMan of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                al_car(StagedPaths)
                                        end,
                                        TmpObj,
                                        Cwd,
                                        DbgSrcs
                                    ),
                                    Ex = sys_exec(Argv, ""),
                                    case al_truthy(TmpMan) of
                                        true -> sys_unlink(TmpMan);
                                        false -> nil
                                    end,
                                    xal_macho_unlink_list(StagedPaths),
                                    xal_rm_empty_stage(StageDir),
                                    case (not (al_car(Ex) =:= 0)) of
                                        true ->
                                            sys_unlink(TmpObj),
                                            {values, nil, nil, nil, (Target ++ " object compile failed: " ++ al_nth(2, Ex) ++ al_car(al_cdr(Ex)))};
                                        false ->
                                            Bs = xal_read_input(TmpObj),
                                            case (not (is_list(Bs) andalso
                                                al_truthy(case al_truthy(IsWin) of
                                                    true -> xal_coff_x64_valid_p(Bs);
                                                    false -> xal_macho_arm64_valid_p(Bs)
                                                end))) of
                                                true ->
                                                    sys_unlink(TmpObj),
                                                    {values, nil, nil, nil, ("Invalid object emitted for " ++ Target)};
                                                false ->
                                                    Dig = xal_sha256_hex((Dom ++ Okey ++ "\n" ++ Bs)),
                                                    TmpSha = (ShaPath ++ ".tmp." ++ TmpTag),
                                                    ChOk = (al_car(sys_exec(["/bin/chmod", "0600", TmpObj], "")) =:= 0),
                                                    PubOk = case al_truthy(ChOk) of
                                                        true ->
                                                            case al_truthy(bytes_write_file(Dig, TmpSha, 384)) of
                                                                true ->
                                                                    case al_truthy(sys_rename(TmpObj, ObjPath)) of
                                                                        true ->
                                                                            sys_rename(TmpSha, ShaPath);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end,
                                                    case al_truthy(PubOk) of
                                                        true -> {values, ObjPath, Bs, nil, nil};
                                                        false ->
                                                            al_try(fun() -> sys_unlink(TmpObj) end),
                                                            al_try(fun() -> sys_unlink(TmpSha) end),
                                                            {values, nil, nil, nil, ("Cannot publish cached object: " ++ ObjPath)}
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Build deterministic JSON link plan sidecar for iOS, iOS-Sim, or Win64 cached static libraries.
% local
% -spec xal_ext_link_plan_json(string(), string(), string(), integer(), integer(), boolean(), boolean()) -> string().
xal_ext_link_plan_json(Target, OutPath, ObjPath, ParseHits, ParseMisses, ObjHit, DbgP) ->
    Cmd = case (Target =:= "aarch64-apple-ios") of
        true -> ["clang", "-arch", "arm64", "-mios-version-min=17.0", "-Wl,-dead_strip", OutPath];
        false -> case (Target =:= "aarch64-apple-ios-sim") of
            true -> ["clang", "-arch", "arm64", "-mios-simulator-version-min=17.0", "-Wl,-dead_strip", OutPath];
            false -> case al_truthy(DbgP) of
                true -> [
                    "lld-link",
                    "/nologo",
                    "/debug:dwarf",
                    "/subsystem:console",
                    OutPath,
                    "kernel32.lib",
                    "ws2_32.lib",
                    "bcrypt.lib",
                    "libcmt.lib"
                ];
                false -> [
                    "lld-link",
                    "/nologo",
                    "/subsystem:console",
                    OutPath,
                    "kernel32.lib",
                    "ws2_32.lib",
                    "bcrypt.lib",
                    "libcmt.lib"
                ]
            end
        end
    end,
    bytes_concat(
        [
            "{\n",
            "  \"target\": ",
            xal_json_str(Target),
            ",\n",
            "  \"archive\": ",
            xal_json_str(OutPath),
            ",\n",
            "  \"object\": ",
            xal_json_str(ObjPath),
            ",\n",
            "  \"link_cmd\": ",
            xal_macho_json_arr(Cmd, nil),
            ",\n",
            "  \"mod_parse_hits\": ",
            al_str(ParseHits),
            ",\n",
            "  \"mod_parse_misses\": ",
            al_str(ParseMisses),
            ",\n",
            "  \"obj_hit\": ",
            case al_truthy(ObjHit) of
                true -> "true";
                false -> "false"
            end,
            ",\n",
            "  \"debug\": ",
            case al_truthy(DbgP) of
                true -> "true";
                false -> "false"
            end,
            "\n",
            "}\n"
        ]
    ).

%% Incremental cached static-library builder for `aarch64-apple-ios`, `aarch64-apple-ios-sim`, and `x86_64-pc-windows-msvc`.
%% Emits an 8-byte aligned Apple/BSD `__.SYMDEF SORTED` `.a` (iOS/iOS-sim, `--lib`) or standard COFF `.lib` (Win64).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_build_ext_target_manifest(string(), string(), string(), list(), string(), xal_intpair(), integer()) -> any().
xal_build_ext_target_manifest(Target, ManifestPath, OutPath, Compiler, CacheDir, WbPair, TTot0) ->
    Nw = case (al_car(WbPair) =< 0) of
        true -> xal_default_workers();
        false -> al_car(WbPair)
    end,
    CompKey = al_at(Compiler, 1),
    CompilerLabel = al_at(Compiler, 2),
    KeyPath = al_vec_get_or(Compiler, 5, nil),
    StagingDir = al_vec_get_or(Compiler, 6, nil),
    StageInfo = al_vec_get_or(Compiler, 8, nil),
    PreUpaths = al_vec_get_or(Compiler, 9, nil),
    TcMode = al_vec_get_or(Compiler, 10, ""),
    AcrM = xal_acr_mode_of(TcMode),
    IsWin = (Target =:= "x86_64-pc-windows-msvc"),
    TScan0 = sys_time_ns(),
    case (not (AcrM =:= "")) of
        true ->
            xal_fail_staged(
                StageInfo,
                ("--acr / --acr-coop is not supported on --target " ++ Target ++ " in alien-link")
            );
        false ->
            {values, UserPaths, Merr} = case al_truthy(PreUpaths) of
                true -> {values, PreUpaths, nil};
                false -> xal_read_manifest(ManifestPath)
            end,
            case al_truthy(Merr) of
                true -> xal_fail_staged(StageInfo, Merr);
                false ->
                    PlanP = (OutPath ++ case al_truthy(IsWin) of
    true -> ".win64-link.json";
    false -> ".ios-link.json"
end),
                    PlanErr = xal_macho_plan_safe_err(
                        PlanP,
                        CacheDir,
                        KeyPath,
                        StagingDir,
                        CompilerLabel,
                        ManifestPath,
                        UserPaths
                    ),
                    case al_truthy(PlanErr) of
                        true -> xal_fail_staged(StageInfo, PlanErr);
                        false ->
                            {values, Fstats, SrcMap, Ferr} = xal_hash_all_sources_with_srcs(UserPaths, Nw),
                            case al_truthy(Ferr) of
                                true -> xal_fail_staged(StageInfo, Ferr);
                                false ->
                                    Fvec = al_apply(vec, Fstats),
                                    NUser = al_len(Fvec),
                                    {values, Metas, ModOwner, ParseHits, ParseMisses} = xal_macho_load_metas_loop(0, NUser, Fvec, SrcMap, CompKey, CacheDir, nil, #{}, 0, 0),
                                    ScanNs = al_wrap((sys_time_ns() - TScan0)),
                                    TComp0 = sys_time_ns(),
                                    TopoIdxs = xal_macho_topo_all(0, NUser, Metas, ModOwner, #{}, nil),
                                    OrdHashes = xal_macho_idx_field(TopoIdxs, Fvec, 4, nil),
                                    {values, ObjPath, ObjBytes, ObjHit, Oerr} = xal_ext_ensure_obj(Target, TopoIdxs, Fvec, OrdHashes, SrcMap, Compiler, TcMode, CacheDir),
                                    case al_truthy(Oerr) of
                                        true -> xal_fail_staged(StageInfo, Oerr);
                                        false ->
                                            CompNs = al_wrap((sys_time_ns() - TComp0)),
                                            TLnk0 = sys_time_ns(),
                                            ArBytes = case al_truthy(IsWin) of
                                                true -> xal_coff_lib_pack("app.obj", ObjBytes);
                                                false -> xal_bsd_ar_pack("app.o", ObjBytes)
                                            end,
                                            PlanJson = xal_ext_link_plan_json(
                                                Target,
                                                OutPath,
                                                ObjPath,
                                                ParseHits,
                                                ParseMisses,
                                                ObjHit,
                                                xal_dbg_mode_p(TcMode)
                                            ),
                                            LinkErr = xal_macho_publish_pair(OutPath, ArBytes, PlanP, PlanJson, StageInfo),
                                            case al_truthy(LinkErr) of
                                                true -> xal_fail_staged(StageInfo, LinkErr);
                                                false ->
                                                    LnkNs = al_wrap((sys_time_ns() - TLnk0)),
                                                    TotNs = al_wrap((sys_time_ns() - TTot0)),
                                                    OutBs = case xal_read_input(OutPath) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            ""
                                                    end,
                                                    OutSz = al_len(OutBs),
                                                    xal_cleanup_stage_info(StageInfo),
                                                    {values, al_vec([
    OutPath,
    ManifestPath,
    CompilerLabel,
    CacheDir,
    NUser,
    NUser,
    nil,
    ParseHits,
    ParseMisses,
    ParseHits,
    ParseMisses,
    ObjHit,
    nil,
    al_wrap(al_div(al_wrap((ScanNs + 50000)), 100000)),
    al_wrap(al_div(al_wrap((CompNs + 50000)), 100000)),
    0,
    al_wrap(al_div(al_wrap((LnkNs + 50000)), 100000)),
    al_wrap(al_div(al_wrap((TotNs + 50000)), 100000)),
    OutSz,
    al_len(ObjBytes),
    0,
    0,
    0,
    0,
    0,
    Target,
    PlanP
]), nil}
                                            end
                                    end
                            end
                    end
            end
    end.

%% True when `tc-mode` carries the `-g` / `--debug-info` (`+dbg`) flag.
% -spec xal_dbg_mode_p(string()) -> boolean().
xal_dbg_mode_p(TcMode) ->
    (string_find(TcMode, "+dbg", 0) >= 0).

%% Decode a hex-encoded byte string `s` from `i` to `n`.
% local
% -spec xal_dbg_hex_decode(string(), integer(), integer(), xal_strlist()) -> string().
xal_dbg_hex_decode(S, I, N, Acc) ->
    case (al_wrap((I + 1)) >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            Hi = xal_hex_nib(al_at(S, I)),
            Lo = xal_hex_nib(al_at(S, al_wrap((I + 1)))),
            case ((Hi < 0) orelse (Lo < 0)) of
                true -> bytes_concat(lists:reverse(Acc));
                false -> xal_dbg_hex_decode(S, al_wrap((I + 2)), N, al_cons(bytes_byte((al_wrap((Hi bsl 4)) bor Lo)), Acc))
            end
    end.

%% Extract all `+dmap:<hex>` `--debug-prefix-map` `(old . new)` pairs from `tc-mode` in CLI order.
% local
% -spec xal_dbg_extract_maps(string(), integer(), list(xal_strpair())) -> list(xal_strpair()).
xal_dbg_extract_maps(TcMode, Pos, Acc) ->
    Hit = string_find(TcMode, "+dmap:", Pos),
    case (Hit < 0) of
        true -> lists:reverse(Acc);
        false ->
            Hs = al_wrap((Hit + 6)),
            Nxt = string_find(TcMode, "+", Hs),
            He = case (Nxt < 0) of
                true -> al_len(TcMode);
                false -> Nxt
            end,
            Raw = xal_dbg_hex_decode(al_sub(TcMode, Hs, He), 0, al_wrap((He - Hs)), nil),
            Eqp = string_find(Raw, "=", 0),
            Acc2 = case (Eqp > 0) of
                true -> al_cons(al_cons(al_sub(Raw, 0, Eqp), al_sub(Raw, al_wrap((Eqp + 1)), al_len(Raw))), Acc);
                false -> Acc
            end,
            xal_dbg_extract_maps(TcMode, He, Acc2)
    end.

%% Format `s` as an Alien double-quoted string literal escaping `\`, `"`, `\n`, `\r`, `\t` and dropping raw controls.
% local
% -spec xal_dbg_lisp_str_loop(string(), integer(), integer(), xal_strlist()) -> string().
xal_dbg_lisp_str_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> ("\"" ++ bytes_concat(lists:reverse(Acc)) ++ "\"");
        false ->
            C = al_at(S, I),
            xal_dbg_lisp_str_loop(
                S,
                al_wrap((I + 1)),
                N,
                case (C =:= 92) of
                    true -> al_cons("\\\\", Acc);
                    false -> case (C =:= 34) of
                        true -> al_cons("\\\"", Acc);
                        false -> case (C =:= 10) of
                            true -> al_cons("\\n", Acc);
                            false -> case (C =:= 13) of
                                true -> al_cons("\\r", Acc);
                                false -> case (C =:= 9) of
                                    true -> al_cons("\\t", Acc);
                                    false -> case ((C < 32) orelse (C =:= 127)) of
                                        true -> Acc;
                                        false -> al_cons(bytes_byte(C), Acc)
                                    end
                                end
                            end
                        end
                    end
                end
            )
    end.

%% Format a list of strings as an Alien string list literal `("a" "b" ...)`.
% local
% -spec xal_dbg_lisp_slist(xal_strlist(), xal_strlist()) -> string().
xal_dbg_lisp_slist(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("(" ++ bytes_concat(lists:reverse(Acc)) ++ ")");
        false ->
            xal_dbg_lisp_slist(
                al_cdr(Xs),
                al_cons((case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> " "
                end ++ xal_dbg_lisp_str_loop(al_car(Xs), 0, al_len(al_car(Xs)), nil)), Acc)
            )
    end.

%% Format a list of `(old . new)` pairs as an Alien alist literal `(("old" . "new") ...)`.
% local
% -spec xal_dbg_lisp_plist(list(xal_strpair()), xal_strlist()) -> string().
xal_dbg_lisp_plist(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> ("(" ++ bytes_concat(lists:reverse(Acc)) ++ ")");
        false ->
            P = al_car(Ps),
            xal_dbg_lisp_plist(
                al_cdr(Ps),
                al_cons((case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> " "
                end ++ "(" ++ xal_dbg_lisp_str_loop(al_car(P), 0, al_len(al_car(P)), nil) ++ " . " ++ xal_dbg_lisp_str_loop(al_cdr(P), 0, al_len(al_cdr(P)), nil) ++ ")"), Acc)
            )
    end.

%% Resolve the current working directory via `pwd`, falling back to `"/"`.
% local
% !caps: (!exec !try)
% -spec xal_dbg_cwd() -> string().
xal_dbg_cwd() ->
    R = sys_exec(["pwd"], ""),
    O = al_car(al_cdr(R)),
    case ((al_car(R) =:= 0) andalso (al_len(O) > 1)) of
        true -> al_sub(O, 0, al_wrap((al_len(O) - 1)));
        false -> "/"
    end.

%% Make relative paths absolute against `cwd` while preserving manifest order.
% local
% -spec xal_dbg_abs_paths(string(), xal_strlist(), xal_strlist()) -> xal_strlist().
xal_dbg_abs_paths(Cwd, Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Ap = case ((al_len(P) > 0) andalso (al_at(P, 0) =:= 47)) of
                true -> P;
                false -> xal_path_join(Cwd, P)
            end,
            xal_dbg_abs_paths(Cwd, al_cdr(Ps), al_cons(Ap, Acc))
    end.

%% Collect source hashes from `fvec` in manifest order `0..n-1`.
% local
% -spec xal_dbg_ordered_hashes(list(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_dbg_ordered_hashes(Fvec, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xal_dbg_ordered_hashes(Fvec, al_wrap((I + 1)), N, al_cons(al_at(al_at(Fvec, I), 4), Acc))
    end.

%% True when `bs` begins with a valid 64-byte ELF header (`\x7fELF`).
% local
% -spec xal_dbg_elf_valid_p(any()) -> boolean().
xal_dbg_elf_valid_p(Bs) ->
    (is_list(Bs) andalso
        (al_len(Bs) >= 64) andalso
        (al_at(Bs, 0) =:= 127) andalso
        (al_at(Bs, 1) =:= 69) andalso
        (al_at(Bs, 2) =:= 76) andalso
        (al_at(Bs, 3) =:= 70)).

%% Build compiler argv for Linux ELF64 `-g` build using the verified compiler snapshot, placing compiler-side flags after `--`.
% local
% -spec xal_dbg_compile_argv(string(), string(), string(), string(), string(), string()) -> xal_strlist().
xal_dbg_compile_argv(CompBin, Target, TcMode, ManPath, OutElf, DbgSpec) ->
    IsA64 = (Target =:= "aarch64-linux"),
    O2 = xal_o2_mode_p(TcMode),
    Acr = xal_acr_mode_of(TcMode),
    Vir = xal_verify_ir_mode_p(TcMode),
    Plus = string_find(TcMode, "+", 0),
    Tcm = case (Plus < 0) of
        true -> TcMode;
        false -> al_sub(TcMode, 0, Plus)
    end,
    Entry = case (not (Acr =:= "")) of
        true -> case al_truthy(IsA64) of
            true -> "xa-acr-compile-a64-elf-opts";
            false -> "xa-acr-compile-elf-opts"
        end;
        false -> case al_truthy(Vir) of
            true -> "xa-compile-air-elf-verified";
            false -> case al_truthy(IsA64) of
                true -> "xa-compile-air-a64-elf-dbg";
                false -> "xa-compile-air-m4b-elf-dbg"
            end
        end
    end,
    ArgsS = case (not (Acr =:= "")) of
        true -> ("(" ++ case al_truthy(O2) of
    true -> "t ";
    false -> "nil "
end ++ case (Acr =:= "acr-coop") of
    true -> "nil ";
    false -> "t "
end ++ "nil \"all\" nil " ++ DbgSpec ++ ")");
        false -> case al_truthy(Vir) of
            true -> ("(\"all\" t nil t " ++ case al_truthy(O2) of
    true -> "t ";
    false -> "nil "
end ++ "nil nil " ++ case al_truthy(IsA64) of
    true -> "t ";
    false -> "nil "
end ++ DbgSpec ++ ")");
            false -> ("(\"all\" t nil t " ++ case al_truthy(O2) of
    true -> "t ";
    false -> "nil "
end ++ "nil nil " ++ DbgSpec ++ ")")
        end
    end,
    B0 = [CompBin, "--call", Entry, "--aln-manifest", ManPath, "--args", ArgsS, "--out-elf", OutElf],
    B1 = case (Tcm =:= "strict") of
        true -> (B0 ++ ["--strict-types"]);
        false -> case (Tcm =:= "notc") of
            true -> (B0 ++ ["--no-typecheck"]);
            false -> B0
        end
    end,
    Lse = case al_truthy(IsA64) of
        true -> xal_a64_lse_dd_flag(TcMode);
        false -> nil
    end,
    Dp = case al_truthy(IsA64) of
        true -> xal_a64_dp_dd_flag(TcMode);
        false -> nil
    end,
    Fpc = (string_find(TcMode, "+fp-contract=fast", 0) >= 0),
    Extra = (case al_truthy(Vir) of
    true -> ["--verify-ir"];
    false -> nil
end ++ (case al_truthy(Fpc) of
    true -> ["--fp-contract=fast"];
    false -> nil
end ++ (case al_truthy(Lse) of
    true -> [Lse];
    false -> nil
end ++ case al_truthy(Dp) of
    true -> [Dp];
    false -> nil
end))),
    case al_truthy(Extra) of
        true -> (B1 ++ al_cons("--", Extra));
        false -> B1
    end.

%% Re-verify every manifest source file still matches its pre-compile digest before publishing to the cache.
% local
% !caps: (!fs-ro !try)
% -spec xal_dbg_hashes_match_p(xal_strlist(), xal_strlist()) -> boolean().
xal_dbg_hashes_match_p(Ps, Hs) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> (Hs =:= nil orelse Hs =:= []);
        false -> case (Hs =:= nil orelse Hs =:= []) of
            true -> nil;
            false -> case al_null(xal_read_matching_source(al_car(Ps), al_car(Hs))) of
                true -> nil;
                false -> xal_dbg_hashes_match_p(al_cdr(Ps), al_cdr(Hs))
            end
        end
    end.

%% Expand both RW `PT_LOAD` `p_memsz` and the `.bss` `Elf64_Shdr` `sh_size` when `--bss-size > 180224`.
% local
% -spec xal_dbg_patch_bss_size(string(), integer()) -> string() | nil.
xal_dbg_patch_bss_size(Bs, BssSize) ->
    xal_dbg_patch_elf_bss_size(Bs, BssSize).

%% Compile or reuse a content-addressed whole-program Linux ELF64 `-g` executable in `cache-dir` with key-bound SHA-256 verification.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_dbg_ensure_elf(string(), xal_strlist(), xal_strlist(), list(), string(), integer(), string(), string()) -> any().
xal_dbg_ensure_elf(Target, AbsPaths, OrdHashes, Compiler, TcMode, BssSize, CacheDir, Cwd) ->
    CompKey = al_at(Compiler, 1),
    Dkey = xal_hash16_multi(["elf-dbg-v2" | [CompKey | [Target | [TcMode | [al_str(BssSize) | al_cons(Cwd, (AbsPaths ++ OrdHashes))]]]]]),
    ElfPath = xal_path_join(CacheDir, ("elfdbg_" ++ Dkey ++ ".elf")),
    ShaPath = xal_path_join(CacheDir, ("elfdbg_" ++ Dkey ++ ".sha256")),
    CElf = xal_read_input(ElfPath),
    CSha = xal_read_input(ShaPath),
    HitP = case al_truthy(xal_dbg_elf_valid_p(CElf)) of
        true ->
            (is_list(CSha) andalso (xal_sha256_hex(("ELF-DBG-V2\n" ++ Dkey ++ "\n" ++ CElf)) =:= CSha));
        false -> nil
    end,
    case al_truthy(HitP) of
        true -> {values, CElf, true, nil};
        false ->
            Snap0 = al_at(Compiler, 0),
            CompBytes = al_vec_get_or(Compiler, 7, nil),
            CompBin = case (is_list(Snap0) andalso (al_len(Snap0) > 0)) of
                true -> Snap0;
                false -> case is_list(CompBytes) of
                    true -> xal_ensure_cached_compiler_snap(CacheDir, CompKey, CompBytes);
                    false -> nil
                end
            end,
            case (CompBin =:= nil orelse CompBin =:= []) of
                true -> {values, nil, nil, "Cannot materialize private compiler snapshot for -g ELF64 build"};
                false ->
                    Tag = al_str(sys_time_ns()),
                    TmpMan = (ElfPath ++ ".man." ++ Tag),
                    TmpElf = (ElfPath ++ ".tmp." ++ Tag),
                    TmpSha = (ShaPath ++ ".tmp." ++ Tag),
                    Pmaps = xal_dbg_extract_maps(TcMode, 0, nil),
                    Dspec = ("(" ++ xal_dbg_lisp_str_loop(Cwd, 0, al_len(Cwd), nil) ++ " " ++ xal_dbg_lisp_slist(lists:reverse(AbsPaths), nil) ++ " () " ++ xal_dbg_lisp_plist(Pmaps, nil) ++ " nil)"),
                    WmOk = bytes_write_file(bytes_concat(xal_macho_man_lines(AbsPaths, nil)), TmpMan, 384),
                    case (not al_truthy(WmOk)) of
                        true ->
                            al_try(fun() -> sys_unlink(TmpMan) end),
                            {values, nil, nil, "Cannot write temporary manifest for -g ELF64 build"};
                        false ->
                            Ex = sys_exec(xal_dbg_compile_argv(CompBin, Target, TcMode, TmpMan, TmpElf, Dspec), ""),
                            al_try(fun() -> sys_unlink(TmpMan) end),
                            case (not (al_car(Ex) =:= 0)) of
                                true -> al_try(fun() -> sys_unlink(TmpElf) end),
                                {values, nil, nil, ("-g ELF64 compile failed: " ++ al_nth(2, Ex) ++ al_car(al_cdr(Ex)))};
                                false -> case (not al_truthy(xal_dbg_hashes_match_p(AbsPaths, OrdHashes))) of
                                    true -> al_try(fun() -> sys_unlink(TmpElf) end),
                                    {values, nil, nil, "Source changed during -g ELF64 build"};
                                    false -> Bs0 = xal_read_input(TmpElf),
                                    case (not al_truthy(xal_dbg_elf_valid_p(Bs0))) of
                                        true ->
                                            al_try(fun() -> sys_unlink(TmpElf) end),
                                            {values, nil, nil, "Invalid ELF64 binary emitted for -g build"};
                                        false ->
                                            Bs = xal_dbg_patch_bss_size(Bs0, BssSize),
                                            case (Bs =:= nil orelse Bs =:= []) of
                                                true ->
                                                    al_try(fun() -> sys_unlink(TmpElf) end),
                                                    {values, nil, nil, "Cannot patch RW PT_LOAD p_memsz and .bss sh_size for --bss-size in -g ELF64"};
                                                false ->
                                                    WroteP = case (BssSize =:= 180224) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            bytes_write_file(Bs, TmpElf, 384)
                                                    end,
                                                    Dig = xal_sha256_hex(("ELF-DBG-V2\n" ++ Dkey ++ "\n" ++ Bs)),
                                                    ChOk = case al_truthy(WroteP) of
                                                        true ->
                                                            (al_car(sys_exec(["/bin/chmod", "0600", TmpElf], "")) =:= 0);
                                                        false -> nil
                                                    end,
                                                    PubOk = case al_truthy(ChOk) of
                                                        true ->
                                                            case al_truthy(bytes_write_file(Dig, TmpSha, 384)) of
                                                                true ->
                                                                    case al_truthy(sys_rename(TmpElf, ElfPath)) of
                                                                        true ->
                                                                            sys_rename(TmpSha, ShaPath);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end,
                                                    case al_truthy(PubOk) of
                                                        true -> {values, Bs, nil, nil};
                                                        false ->
                                                            al_try(fun() -> sys_unlink(TmpElf) end),
                                                            al_try(fun() -> sys_unlink(TmpSha) end),
                                                            {values, nil, nil, ("Cannot publish cached -g ELF64 binary: " ++ ElfPath)}
                                                    end
                                            end
                                    end
                                end
                            end
                    end
            end
    end.

%% Whole-program cached Linux ELF64 `-g` builder preserving full DWARF sections across all manifest modules.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_build_linux_dbg_manifest(string(), string(), string(), list(), string(), xal_intpair(), integer()) -> any().
xal_build_linux_dbg_manifest(Target, ManifestPath, OutElf, Compiler, CacheDir, WbPair, TTot0) ->
    Nw = case (al_car(WbPair) =< 0) of
        true -> xal_default_workers();
        false -> al_car(WbPair)
    end,
    BssSize = al_cdr(WbPair),
    CompilerLabel = al_at(Compiler, 2),
    KeyPath = al_vec_get_or(Compiler, 5, nil),
    StagingDir = al_vec_get_or(Compiler, 6, nil),
    StageInfo = al_vec_get_or(Compiler, 8, nil),
    PreUpaths = al_vec_get_or(Compiler, 9, nil),
    TcMode = al_vec_get_or(Compiler, 10, ""),
    TScan0 = sys_time_ns(),
    PlanPath = xal_path_join(CacheDir, xal_plan_file_name_for(Target)),
    case (BssSize < 180224) of
        true ->
            xal_fail_staged(
                StageInfo,
                "--bss-size < 180224 is not supported with -g (minimum runtime BSS is 180224)"
            );
        false ->
            xal_let_chain(
                xal_fail_staged(StageInfo),
                (bind_ok(calias(cerr), xal_output_cache_alias(OutElf, CacheDir, KeyPath, PlanPath, StagingDir)))(fail_if(calias), begin
                    {values, UserPaths, Merr} = case al_truthy(PreUpaths) of
                        true -> {values, PreUpaths, nil};
                        false -> xal_read_manifest(ManifestPath)
                    end,
                    nil
                end, begin
                    {values, Alias, AliasErr} = case ((not al_truthy(merr)) andalso (PreUpaths =:= nil orelse PreUpaths =:= [])) of
                        true -> xal_output_input_alias(OutElf, [CompilerLabel | al_cons(ManifestPath, 'user-paths')]);
                        false -> {values, nil, nil}
                    end,
                    nil
                end, fail_if(merr), fail_if('alias-err'), fail_when(alias, ("XAO output aliases a build input: " ++ alias)), bind_ok(fstats('src-map', ferr), xal_hash_all_sources_with_srcs('user-paths', Nw))),
                begin
                    DupErr = xal_manifest_dup_err_with_srcs('user-paths', Nw, 'src-map'),
                    case is_list(DupErr) of
                        true -> xal_fail_staged(StageInfo, DupErr);
                        false ->
                            Fvec = al_apply(vec, fstats),
                            NUser = al_len(Fvec),
                            Cwd = xal_dbg_cwd(),
                            AbsPaths = xal_dbg_abs_paths(Cwd, 'user-paths', nil),
                            OrdHashes = xal_dbg_ordered_hashes(Fvec, 0, NUser, nil),
                            ScanNs = al_wrap((sys_time_ns() - TScan0)),
                            TComp0 = sys_time_ns(),
                            {values, ElfBytes, HitP, Cerr2} = xal_dbg_ensure_elf(Target, AbsPaths, OrdHashes, Compiler, TcMode, BssSize, CacheDir, Cwd),
                            case al_truthy(Cerr2) of
                                true -> xal_fail_staged(StageInfo, Cerr2);
                                false ->
                                    CompNs = al_wrap((sys_time_ns() - TComp0)),
                                    TLnk0 = sys_time_ns(),
                                    case (not al_truthy(xal_publish_elf_with_stage(ElfBytes, OutElf, StageInfo))) of
                                        true -> xal_fail_staged(StageInfo, ("Failed to publish -g ELF64 atomically to " ++ OutElf));
                                        false ->
                                            LnkNs = al_wrap((sys_time_ns() - TLnk0)),
                                            TotNs = al_wrap((sys_time_ns() - TTot0)),
                                            Hits = case al_truthy(HitP) of
                                                true -> 1;
                                                false -> 0
                                            end,
                                            Misses = case al_truthy(HitP) of
                                                true -> 0;
                                                false -> 1
                                            end,
                                            xal_cleanup_stage_info(StageInfo),
                                            {values, al_vec([
                    OutElf,
                    ManifestPath,
                    CompilerLabel,
                    CacheDir,
                    NUser,
                    NUser,
                    true,
                    Hits,
                    Misses,
                    Hits,
                    Misses,
                    HitP,
                    true,
                    al_wrap(al_div(al_wrap((ScanNs + 50000)), 100000)),
                    al_wrap(al_div(al_wrap((CompNs + 50000)), 100000)),
                    0,
                    al_wrap(al_div(al_wrap((LnkNs + 50000)), 100000)),
                    al_wrap(al_div(al_wrap((TotNs + 50000)), 100000)),
                    al_len(ElfBytes),
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    "linux-dbg-elf",
                    Target
                ]), nil}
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

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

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

