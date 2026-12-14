% [Alien pure view (erlang) | 37 fns, 0 structs | 13 effectful]
% effects: sys-exec=1
-module(acr_qos_affinity).
-export([qos_parse_uint/1, qos_environ_get/2, qos_parse_cpu_list/1, qos_format_cpu_list/1, qos_affinity_syscall_nr/2, qos_read_proc/1, qos_get_affinity/0, qos_thread_affinity/1, qos_cpu_count/0, qos_threads/0, qos_thread_cpu/1, qos_pin_tool/0, qos_set_thread_affinity/2, qos_pin_worker/2, qos_pin_workers/0]).

% module acr_qos_affinity

%% Parse a non-negative decimal integer at [i, n) of s, returning -1 on an empty, non-digit, or
%% oversized (> 12 digits) field; the bound is checked before multiplying, so it never wraps.
% local
% -spec qos_parse_uint_loop(string(), integer(), integer(), integer()) -> integer().
qos_parse_uint_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> case ((al_at(S, I) >= 48) andalso (al_at(S, I) =< 57) andalso (Acc < 100000000000)) of
            true -> qos_parse_uint_loop(
                S,
                al_wrap((I + 1)),
                N,
                al_wrap((al_wrap((case (Acc < 0) of
                    true -> 0;
                    false -> Acc
                end * 10)) + al_wrap((al_at(S, I) - 48))))
            );
            false -> -1
        end
    end.

%% Parse a whole string as a non-negative decimal integer, or -1 when it is malformed or empty.
% -spec qos_parse_uint(string() | nil) -> integer().
qos_parse_uint(S) ->
    case ((S =:= nil orelse S =:= []) orelse (al_len(S) =:= 0)) of
        true -> -1;
        false -> qos_parse_uint_loop(S, 0, al_len(S), -1)
    end.

%% Index of the first NUL byte at or after i in s, or n when none remains.
% local
% -spec qos_nul_at(string(), integer(), integer()) -> integer().
qos_nul_at(S, I, N) ->
    case (I >= N) of
        true -> N;
        false -> case (al_at(S, I) =:= 0) of
            true -> I;
            false -> qos_nul_at(S, al_wrap((I + 1)), N)
        end
    end.

%% Scan NUL-separated KEY=VALUE records from i for the exact prefix pfx.
% local
% -spec qos_environ_scan(string(), string(), integer(), integer()) -> string() | nil.
qos_environ_scan(Env, Pfx, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            E = qos_nul_at(Env, I, N),
            case al_truthy(string_eq_at(Env, I, Pfx)) of
                true -> al_sub(Env, al_wrap((I + al_len(Pfx))), E);
                false -> qos_environ_scan(Env, Pfx, al_wrap((E + 1)), N)
            end
    end.

%% Look up one variable in a raw /proc/self/environ image (exact name match), or nil.
% -spec qos_environ_get(string(), string()) -> string() | nil.
qos_environ_get(Env, Name) ->
    qos_environ_scan(Env, (Name ++ "="), 0, al_len(Env)).

%% Largest CPU id and largest CPU count a cpulist may name (Linux NR_CPUS tops out far below).
% local
% -spec qos_cpu_id_max() -> integer().
qos_cpu_id_max() ->
    65535.

%% Push lo..hi (inclusive, ascending) onto a reversed accumulator.
% local
% -spec qos_add_range(integer(), integer(), list(integer())) -> list(integer()).
qos_add_range(Lo, Hi, Acc) ->
    case (Lo > Hi) of
        true -> Acc;
        false -> qos_add_range(al_wrap((Lo + 1)), Hi, al_cons(Lo, Acc))
    end.

%% Parse one decimal CPU id at [i, n) as (pair value end); value -1 when there is no digit or the id
%% exceeds qos-cpu-id-max (checked before each multiply, so accumulation never wraps).
% local
% -spec qos_cpu_num(string(), integer(), integer(), integer(), boolean()) -> {integer(), integer()}.
qos_cpu_num(S, I, N, Acc, Any) ->
    case ((I < N) andalso (al_at(S, I) >= 48) andalso (al_at(S, I) =< 57)) of
        true ->
            V = al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))),
            case (V > qos_cpu_id_max()) of
                true -> al_cons(-1, I);
                false -> qos_cpu_num(S, al_wrap((I + 1)), N, V, true)
            end;
        false ->
            al_cons(case al_truthy(Any) of
    true -> Acc;
    false -> -1
end, I)
    end.

%% Parse comma-separated `a` / `a-b` tokens strictly from i; nil on any malformed token (signs,
%% stray bytes, empty fields, reversed ranges) or once more than qos-cpu-id-max + 1 ids accumulate.
% local
% -spec qos_cpu_tokens(string(), integer(), integer(), list(integer()), integer()) -> list(integer()) | nil.
qos_cpu_tokens(S, I, N, Acc, Cnt) ->
    A = qos_cpu_num(S, I, N, 0, nil),
    Lo = al_car(A),
    J = al_cdr(A),
    case (Lo < 0) of
        true -> nil;
        false ->
            Rng = ((J < N) andalso (al_at(S, J) =:= 45)),
            B = case al_truthy(Rng) of
                true -> qos_cpu_num(S, al_wrap((J + 1)), N, 0, nil);
                false -> al_cons(Lo, J)
            end,
            Hi = al_car(B),
            K = al_cdr(B),
            Cnt1 = al_wrap((Cnt + al_wrap((al_wrap((Hi - Lo)) + 1)))),
            case ((Hi < 0) orelse (Lo > Hi) orelse (Cnt1 > al_wrap((qos_cpu_id_max() + 1)))) of
                true -> nil;
                false -> case (K =:= N) of
                    true -> qos_add_range(Lo, Hi, Acc);
                    false -> case ((al_at(S, K) =:= 44) andalso (al_wrap((K + 1)) < N)) of
                        true -> qos_cpu_tokens(S, al_wrap((K + 1)), N, qos_add_range(Lo, Hi, Acc), Cnt1);
                        false -> nil
                    end
                end
            end
    end.

%% End of s with trailing newline, carriage return, space, and tab bytes trimmed.
% local
% -spec qos_trim_end(string(), integer()) -> integer().
qos_trim_end(S, N) ->
    case ((N > 0) andalso
        ((al_at(S, al_wrap((N - 1))) =:= 10) orelse
            (al_at(S, al_wrap((N - 1))) =:= 13) orelse
            (al_at(S, al_wrap((N - 1))) =:= 32) orelse
            (al_at(S, al_wrap((N - 1))) =:= 9))) of
        true -> qos_trim_end(S, al_wrap((N - 1)));
        false -> N
    end.

%% Deal a list alternately into two halves.
% local
% -spec qos_split(list(integer()), list(integer()), list(integer())) -> {list(integer()), list(integer())}.
qos_split(Xs, A, B) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(A, B);
        false -> qos_split(al_cdr(Xs), al_cons(al_car(Xs), B), A)
    end.

%% O(n log n) merge sort of an id list (recursion depth is log2 n).
% local
% -spec qos_msort(list(integer())) -> list(integer()).
qos_msort(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false ->
            P = qos_split(Xs, nil, nil),
            common_util:qos_merge(qos_msort(al_car(P)), qos_msort(al_cdr(P)), nil)
    end.

%% Drop adjacent duplicates of an ascending list.
% local
% -spec qos_dedup(list(integer()), list(integer())) -> list(integer()).
qos_dedup(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not (Acc =:= nil orelse Acc =:= [])) andalso (al_car(Xs) =:= al_car(Acc))) of
            true -> qos_dedup(al_cdr(Xs), Acc);
            false -> qos_dedup(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Canonical CPU set: ascending with duplicates removed, so procfs readback compares exactly.
% local
% -spec qos_cpu_set(list(integer())) -> list(integer()).
qos_cpu_set(Xs) ->
    qos_dedup(qos_msort(Xs), nil).

%% Parse a Linux cpulist (`0-3,8,10-11`, trailing newline allowed) into an ascending, duplicate-free
%% CPU id list; a malformed list (`-1`, `2x3`, `1--4`, empty fields, reversed ranges) yields nil.
% -spec qos_parse_cpu_list(string()) -> list(integer()).
qos_parse_cpu_list(S) ->
    N = qos_trim_end(S, al_len(S)),
    case (N =:= 0) of
        true -> nil;
        false ->
            R = qos_cpu_tokens(S, 0, N, nil, 0),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false -> qos_cpu_set(R)
            end
    end.

%% Render a CPU id list as a comma-separated cpulist accepted by taskset -c.
% -spec qos_format_cpu_list(list(integer())) -> string().
qos_format_cpu_list(Cpus) ->
    string_join(common_util:join_ints_loop(Cpus, nil), ",").

%% Verified Linux syscall numbers for affinity work: x86-64 203/204/309, AArch64 122/123/168
%% (asm-generic); -1 for unknown names or targets. Mirrors xa-acr-rt-qos-syscall-nr in the driver.
% -spec qos_affinity_syscall_nr(atom(), atom()) -> integer().
qos_affinity_syscall_nr(Target, Name) ->
    case (Target =:= ':x86-64') of
        true -> case (Name =:= ':sched_setaffinity') of
            true -> 203;
            false -> case (Name =:= ':sched_getaffinity') of
                true -> 204;
                false -> case (Name =:= ':getcpu') of
                    true -> 309;
                    false -> -1
                end
            end
        end;
        false -> case (Target =:= ':aarch64') of
            true -> case (Name =:= ':sched_setaffinity') of
                true -> 122;
                false -> case (Name =:= ':sched_getaffinity') of
                    true -> 123;
                    false -> case (Name =:= ':getcpu') of
                        true -> 168;
                        false -> -1
                    end
                end
            end;
            false -> -1
        end
    end.

%% Value of a `Key:\tvalue` line in a /proc status image, or nil when the key is absent.
% local
% -spec qos_status_field(string(), string()) -> string() | nil.
qos_status_field(Text, Key) ->
    Pfx = (Key ++ ":"),
    P0 = case al_truthy(string_eq_at(Text, 0, Pfx)) of
        true -> 0;
        false -> string_find(Text, ("\n" ++ Pfx), 0)
    end,
    Start = case (P0 < 0) of
        true -> -1;
        false -> case (P0 =:= 0) of
            true -> al_len(Pfx);
            false -> al_wrap((P0 + al_wrap((1 + al_len(Pfx)))))
        end
    end,
    case (Start < 0) of
        true -> nil;
        false ->
            N = al_len(Text),
            V0 = common_util:md_left(Text, Start, N),
            Nl = string_find(Text, "\n", V0),
            al_sub(Text, V0, case (Nl < 0) of
    true -> N;
    false -> Nl
end)
    end.

%% Read a procfs file, or nil when it is missing or vanishes between lookup and read (a thread that
%% exited, a missing mount): the read is trapped, so no I/O error escapes the Result API.
% !caps: (!fs-ro !try)
% -spec qos_read_proc(string()) -> string() | nil.
qos_read_proc(Path) ->
    R = al_try(fun() -> read_file(Path) end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso
        (al_at(R, 0) =:= ok) andalso
        is_list(al_at(R, 1))) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Parse Cpus_allowed_list from a status image into an Ok CPU list, or Err :affinity_unavailable.
% local
% -spec qos_affinity_of(string() | nil) -> result:result(list(integer()), atom()).
qos_affinity_of(Text) ->
    V = case (Text =:= nil orelse Text =:= []) of
        true -> nil;
        false -> qos_status_field(Text, "Cpus_allowed_list")
    end,
    case (V =:= nil orelse V =:= []) of
        true -> result:err(':affinity_unavailable');
        false ->
            Cpus = qos_parse_cpu_list(V),
            case (Cpus =:= nil orelse Cpus =:= []) of
                true -> result:err(':affinity_unavailable');
                false -> result:ok(Cpus)
            end
    end.

%% CPUs this process may run on (sched_getaffinity view honoring cgroup cpusets).
% !caps: (!fs-ro !try)
% -spec qos_get_affinity() -> result:result(list(integer()), atom()).
qos_get_affinity() ->
    qos_affinity_of(qos_read_proc("/proc/self/status")).

%% CPUs one OS thread of this process may run on, or Err :no_such_thread.
% !caps: (!fs-ro !try)
% -spec qos_thread_affinity(integer()) -> result:result(list(integer()), atom()).
qos_thread_affinity(Tid) ->
    Text = qos_read_proc(("/proc/self/task/" ++ al_str(Tid) ++ "/status")),
    case (Text =:= nil orelse Text =:= []) of
        true -> result:err(':no_such_thread');
        false -> qos_affinity_of(Text)
    end.

%% Number of CPUs usable by this process (affinity mask, then sysfs online list, then 1).
% !caps: (!fs-ro !try)
% -spec qos_cpu_count() -> integer().
qos_cpu_count() ->
    case qos_get_affinity() of
        _ -> al_len(cpus);
        _ -> On = qos_read_proc("/sys/devices/system/cpu/online"),
        N = case (On =:= nil orelse On =:= []) of
            true -> 0;
            false -> al_len(qos_parse_cpu_list(On))
        end,
        case (N > 0) of
            true -> N;
            false -> 1
        end;
        _ -> nil
    end.

%% Parse decimal directory names into thread ids, ignoring anything else.
% local
% -spec qos_tids_of(list(string()), list(integer())) -> list(integer()).
qos_tids_of(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            V = qos_parse_uint(al_car(Names)),
            qos_tids_of(
                al_cdr(Names),
                case (V > 0) of
                    true -> al_cons(V, Acc);
                    false -> Acc
                end
            )
    end.

%% Ascending OS thread ids of this process (main thread, ACR workers, dirty I/O, reactor).
% !caps: (!fs-ro !try)
% -spec qos_threads() -> list(integer()).
qos_threads() ->
    R = al_try(fun() -> sys_readdir("/proc/self/task") end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
        true -> qos_cpu_set(qos_tids_of(al_at(R, 1), nil));
        false -> nil
    end.

%% Index of the last ')' in s (end of the comm field of a stat line), or -1.
% local
% -spec qos_last_paren(string(), integer()) -> integer().
qos_last_paren(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 41) of
            true -> I;
            false -> qos_last_paren(S, al_wrap((I - 1)))
        end
    end.

%% Return the k-th space-separated field of s starting at i, or nil.
% local
% -spec qos_nth_field(string(), integer(), integer(), integer()) -> string() | nil.
qos_nth_field(S, I, N, K) ->
    B = common_util:md_left(S, I, N),
    E = string_find(S, " ", B),
    E1 = case (E < 0) of
        true -> N;
        false -> E
    end,
    case (B >= N) of
        true -> nil;
        false -> case (K =:= 0) of
            true -> al_sub(S, B, E1);
            false -> qos_nth_field(S, E1, N, al_wrap((K - 1)))
        end
    end.

%% CPU a thread last ran on (`/proc/self/task/<tid>/stat` field 39, the getcpu view), or -1.
% !caps: (!fs-ro !try)
% -spec qos_thread_cpu(integer()) -> integer().
qos_thread_cpu(Tid) ->
    St = qos_read_proc(("/proc/self/task/" ++ al_str(Tid) ++ "/stat")),
    case (St =:= nil orelse St =:= []) of
        true -> -1;
        false ->
            Rp = qos_last_paren(St, al_wrap((al_len(St) - 1))),
            case (Rp < 0) of
                true -> -1;
                false ->
                    F = qos_nth_field(St, al_wrap((Rp + 1)), al_len(St), 36),
                    qos_parse_uint(F)
            end
    end.

%% True when path is a regular file with at least one execute bit (directories never qualify).
% local
% !caps: (!fs-ro !try)
% -spec qos_exec_file_p(string()) -> boolean().
qos_exec_file_p(Path) ->
    R = al_try(fun() -> sys_stat(Path) end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso
        (al_at(R, 0) =:= ok) andalso
        al_pairp(al_at(R, 1))) of
        true ->
            Mode = al_nth(2, al_at(R, 1)),
            (is_number(Mode) andalso ((Mode band 61440) =:= 32768) andalso (not ((Mode band 73) =:= 0)));
        false -> nil
    end.

%% First executable regular taskset among the trusted system bin directories, or nil.
% !caps: (!fs-ro !try)
% -spec qos_pin_tool() -> string() | nil.
qos_pin_tool() ->
    case al_truthy(qos_exec_file_p("/usr/bin/taskset")) of
        true -> "/usr/bin/taskset";
        false -> case al_truthy(qos_exec_file_p("/bin/taskset")) of
            true -> "/bin/taskset";
            false -> case al_truthy(qos_exec_file_p("/usr/local/bin/taskset")) of
                true -> "/usr/local/bin/taskset";
                false -> nil
            end
        end
    end.

%% True when every element of xs is a member of allowed.
% local
% -spec qos_all_member(list(integer()), list(integer())) -> boolean().
qos_all_member(Xs, Allowed) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case al_null(member(al_car(Xs), Allowed)) of
            true -> nil;
            false -> qos_all_member(al_cdr(Xs), Allowed)
        end
    end.

%% Restrict one OS thread to cpus (sched_setaffinity via taskset), verifying the canonical (sorted,
%% deduplicated) set through procfs. Errors: :empty_cpu_set, :affinity_unavailable,
%% :cpu_not_allowed (outside the container cpuset), :no_such_thread, :pin_tool_missing,
%% :pin_denied, :pin_unverified.
% !caps: (!fs-ro !exec !try)
% -spec qos_set_thread_affinity(integer(), list(integer())) -> result:result(list(integer()), atom()).
qos_set_thread_affinity(Tid, Cpus0) ->
    Cpus = qos_cpu_set(Cpus0),
    case (Cpus =:= nil orelse Cpus =:= []) of
        true -> result:err(':empty_cpu_set');
        false ->
            case qos_get_affinity() of
                _ -> result:err(e);
                _ -> case (not al_truthy(qos_all_member(Cpus, allowed))) of
                    true -> result:err(':cpu_not_allowed');
                    false -> case al_truthy(result:err_p(qos_thread_affinity(Tid))) of
                        true -> result:err(':no_such_thread');
                        false -> Tool = qos_pin_tool(),
                        case (Tool =:= nil orelse Tool =:= []) of
                            true -> result:err(':pin_tool_missing');
                            false ->
                                Ex = sys_exec([Tool, "-p", "-c", qos_format_cpu_list(Cpus), al_str(Tid)], ""),
                                case (not (al_nth(0, Ex) =:= 0)) of
                                    true ->
                                        case al_truthy(result:err_p(qos_thread_affinity(Tid))) of
                                            true -> result:err(':no_such_thread');
                                            false -> result:err(':pin_denied')
                                        end;
                                    false ->
                                        case qos_thread_affinity(Tid) of
                                            _ -> case (now =:= Cpus) of
                                                true -> result:ok(now);
                                                false -> result:err(':pin_unverified')
                                            end;
                                            _ -> result:err(e);
                                            _ -> nil
                                        end
                                end
                        end
                    end
                end;
                _ -> nil
            end
    end.

%% Pin one OS thread (an ACR worker) to a single CPU.
% !caps: (!fs-ro !exec !try)
% -spec qos_pin_worker(integer(), integer()) -> result:result(integer(), atom()).
qos_pin_worker(Tid, Cpu) ->
    case qos_set_thread_affinity(Tid, [Cpu]) of
        _ -> result:ok(Cpu);
        _ -> result:err(e);
        _ -> nil
    end.

%% Best-effort restore of saved (tid . original-cpus) affinities after a partial pin failure.
% local
% !caps: (!fs-ro !exec !try)
% -spec qos_pin_rollback(list({integer(), list(integer())})) -> boolean().
qos_pin_rollback(Saved) ->
    case (Saved =:= nil orelse Saved =:= []) of
        true -> true;
        false ->
            qos_set_thread_affinity(al_car(al_car(Saved)), al_cdr(al_car(Saved))),
            qos_pin_rollback(al_cdr(Saved))
    end.

%% Pin each thread in tids round-robin over allowed CPUs. A thread that exits meanwhile is skipped;
%% any other error restores every thread already pinned to its original mask and is returned.
% local
% !caps: (!fs-ro !exec !try)
% -spec qos_pin_loop(list(integer()), list(integer()), list(integer()), list({integer(), integer()}), list({integer(), list(integer())})) -> result:result(list({integer(), integer()}), atom()).
qos_pin_loop(Tids, Cpus, All, Acc, Saved) ->
    case (Tids =:= nil orelse Tids =:= []) of
        true -> result:ok(lists:reverse(Acc));
        false ->
            Tid = al_car(Tids),
            Cpu = case (Cpus =:= nil orelse Cpus =:= []) of
                true -> al_car(All);
                false -> al_car(Cpus)
            end,
            Rest = case (Cpus =:= nil orelse Cpus =:= []) of
                true -> al_cdr(All);
                false -> al_cdr(Cpus)
            end,
            case qos_thread_affinity(Tid) of
                _ -> qos_pin_loop(al_cdr(Tids), Cpus, All, Acc, Saved);
                _ -> case qos_pin_worker(Tid, Cpu) of
                    _ -> qos_pin_loop(
                        al_cdr(Tids),
                        Rest,
                        All,
                        al_cons(al_cons(Tid, Cpu), Acc),
                        al_cons(al_cons(Tid, orig), Saved)
                    );
                    _ -> case (e =:= ':no_such_thread') of
                        true -> qos_pin_loop(al_cdr(Tids), Cpus, All, Acc, Saved);
                        false ->
                            qos_pin_rollback(al_cons(al_cons(Tid, orig), Saved)),
                            result:err(e)
                    end;
                    _ -> nil
                end;
                _ -> nil
            end
    end.

%% Remove one id from an ascending id list.
% local
% -spec qos_drop_id(list(integer()), integer(), list(integer())) -> list(integer()).
qos_drop_id(Xs, Id, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= Id) of
            true -> qos_drop_id(al_cdr(Xs), Id, Acc);
            false -> qos_drop_id(al_cdr(Xs), Id, al_cons(al_car(Xs), Acc))
        end
    end.

%% Pin every non-main OS thread (ACR scheduler workers plus I/O helpers) to its own allowed CPU,
%% returning (tid . cpu) pairs; a failure leaves no thread partially pinned (see qos-pin-loop).
% !caps: (!fs-ro !exec !try)
% -spec qos_pin_workers() -> result:result(list({integer(), integer()}), atom()).
qos_pin_workers() ->
    case qos_get_affinity() of
        _ -> result:err(e);
        _ -> SelfLink = sys_readlink("/proc/self"),
        MainTid = case (SelfLink =:= nil orelse SelfLink =:= []) of
            true -> -1;
            false -> qos_parse_uint(SelfLink)
        end,
        All = qos_threads(),
        Tids = case (MainTid > 0) of
            true -> qos_drop_id(All, MainTid, nil);
            false -> case (All =:= nil orelse All =:= []) of
                true -> nil;
                false -> al_cdr(All)
            end
        end,
        case (All =:= nil orelse All =:= []) of
            true -> result:err(':no_such_thread');
            false -> qos_pin_loop(Tids, allowed, allowed, nil, nil)
        end;
        _ -> nil
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

