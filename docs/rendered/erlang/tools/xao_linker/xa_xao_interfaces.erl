% [Alien pure view (erlang) | 128 fns, 0 structs | 41 effectful]
% effects: sys-exec=5, spawn=3
-module(alien_mod).
-export([xal_dispatch_init/3, xal_read_input/1, xal_read_input_notry/1, xal_hash_batch_loop/2, xal_hash_worker_fn/2, xal_bucket_add/3, xal_split_batches_loop/4, xal_make_nil_vec_loop/2, xal_spawn_hash_batches/4, xal_insert_hash_batch/2, xal_recv_hash_batches/4, xal_collect_ordered_fstats/4, xal_hash_seq_fstats_srcs/5, xal_hash_all_sources_with_srcs/2, xal_read_matching_source/2, xal_read_matching_source_notry/2, xal_scan_matching_source_with/2, xal_scan_matching_source/1, xal_scan_worker_loop/1, xal_scan_pool_loop/3, xal_run_scan_seq_with/3, xal_spawn_scan_workers/3, xal_run_scan_misses_with/3, xal_tail_str/2, xal_xao6_entry_name/1, xal_xao6_cmd/1, xal_xao6_missing_err_p/2, xal_compile_one_xao_exec/3, xal_compile_one_xao_nt/7, xal_exec_iface_job_nt/2, xal_exec_mexp_job_nt/2, xal_compiler_build_mode/3, xal_compiler_build_mode_lse/2, xal_compiler_build_mode_dp/2, xal_verify_ir_mode_p/1, xal_exec_compile_job_xao_nt/2, xal_cleanup_atomic_tmps/3, xal_cleanup_job_tmps/2, xal_exec_compile_job_nt/2, xal_exec_compile_job/1, xal_tag_comp_jobs/3, xal_comp_take_earliest/4, xal_comp_worker_loop/1, xal_comp_pool_loop/4, xal_run_compile_seq/1, xal_spawn_comp_workers/3, xal_run_compile_jobs/2, xal_load_xao2_seq_map/5, xal_plan_file_name/0, xal_sig_file_name/0, xal_plan_file_name_for/1, xal_sig_file_name_for/1, xal_cache_format_ver/0, xal_compiler_cache_key/2, xal_compiler_cache_key_tc/3, xal_manifest_key_loop/2, xal_manifest_key/2, xal_save_plan/5, xal_has_nul_p/3, xal_try_load_plan_par/5, xal_try_load_plan/4, xal_prep_sources/7, xal_prep_all_sources/3, xal_merge_summaries/7, xal_merge_all_summaries/4, xal_first_missing_scan/2, xal_skip_exp_field/2, xal_seed_stdlib_sigs/4, xal_merge_top_ord_bin/6, xal_merge_all_sigs_loop/4, xal_merge_all_sigs/4, xal_ext_sig_val/4, xal_collect_externs_bin/7, xal_any_imports_p/1, xal_build_mod_sig_map_loop/5, xal_build_mod_sig_map/4, xal_collect_tbin_set/4, xal_collect_externs_map/7, xal_add_mod_sigs/3, xal_collect_import_externs/6, xal_map_to_alist/3, xal_xif_line_end/3, xal_xif_split_sp/5, xal_xif_unesc_line_loop/5, xal_xif_unesc_line/3, xal_xif_str_list_p/1, xal_xif_typ_list_p/1, xal_xif_trait_params_p/1, xal_xif_trait_ctrs_p/1, xal_xif_trait_methods_p/1, xal_xif_trait_method_shape_p/1, xal_xif_trait_supers_p/1, xal_xif_impl_constraints_p/1, xal_xif_impl_methods_p/1, xal_xif_valid_meta_p/1, xal_xif_sym_list_p/1, xal_xif_hdr_tparam_p/1, xal_xif_hdr_tparam_list_p/1, xal_xif_proper_list_p/1, xal_xif_param_count/2, xal_xif_valid_stub_ar_p/3, xal_xif_records_ok_p/2, xal_xif_push_elems/2, xal_xif_stub_param_types/2, xal_xif_rec_head_p/1, xal_xif_rec_kw_p/1]).

%% Send one initial job to each spawned actor worker and return remaining queued jobs plus active count.
% !caps: !actors
% -spec xal_dispatch_init(list(pid()), list(A), integer()) -> any().
xal_dispatch_init(Pids, Jobs, Pending) ->
    case ((Pids =:= nil orelse Pids =:= []) orelse (Jobs =:= nil orelse Jobs =:= [])) of
        true -> {values, Jobs, Pending};
        false ->
            (al_car(Pids) ! al_car(Jobs)),
            xal_dispatch_init(al_cdr(Pids), al_cdr(Jobs), al_wrap((Pending + 1)))
    end.

%% 8a. Parallel Source Content Hashing (keeps 3.5MB+ source strings OFF main thread GC heap!)
%% Read a regular source file under xa-try, returning nil on missing, non-regular (dir/FIFO/device), or I/O error.
% !caps: (!fs-ro !try)
% -spec xal_read_input(string()) -> any().
xal_read_input(Path) ->
    case (not al_truthy(xal_reg_stat_p(xal_stat_quiet(Path)))) of
        true -> nil;
        false ->
            Result = al_try(fun() -> read_file(Path) end),
            case (al_at(Result, 0) =:= ok) of
                true -> al_at(Result, 1);
                false -> nil
            end
    end.

%% Stat and read a regular file without !try for worker actor contexts (rejecting directories, FIFOs, and devices).
% !caps: !fs-ro
% -spec xal_read_input_notry(string()) -> any().
xal_read_input_notry(Path) ->
    St = sys_stat(Path),
    case (not al_truthy(xal_reg_stat_p(St))) of
        true -> nil;
        false -> read_file(Path)
    end.

%% Stat, read, and SHA-256 hash a worker's assigned batch of source files off the main heap.
% !caps: (!fs-ro !try)
% -spec xal_hash_batch_loop(list(xal_intstrpair()), xal_veclist()) -> list().
xal_hash_batch_loop(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> al_vec([ok, lists:reverse(Acc)]);
        false ->
            It = al_car(Items),
            Idx = al_car(It),
            P = al_cdr(It),
            St = xal_stat_quiet(P),
            case (not al_truthy(xal_reg_stat_p(St))) of
                true -> al_vec([err, Idx, ("Source file not found or not a regular file: " ++ P)]);
                false ->
                    Sz = al_car(St),
                    Mt = al_car(al_cdr(St)),
                    Src = xal_read_input(P),
                    case (Src =:= nil orelse Src =:= []) of
                        true -> al_vec([err, Idx, ("Cannot read source file: " ++ P)]);
                        false -> xal_hash_batch_loop(al_cdr(Items), al_cons(al_vec([Idx, P, Sz, Mt, xal_hash16(Src)]), Acc))
                    end
            end
    end.

%% Actor worker entrypoint that hashes a batch of source files and replies to the coordinator.
% !caps: (!fs-ro !actors !try)
% -spec xal_hash_worker_fn(pid(), list(xal_intstrpair())) -> any().
xal_hash_worker_fn(Parent, Batch) ->
    (Parent ! xal_hash_batch_loop(Batch, nil)).

%% Prepend an item into bucket bi of a round-robin worker batch vector.
% -spec xal_bucket_add(list(list(A)), integer(), A) -> list(list(A)).
xal_bucket_add(Bvec, Bi, Item) ->
    al_put(Bvec, Bi, al_cons(Item, al_at(Bvec, Bi))).

%% Partition manifest paths round-robin across nw worker buckets for parallel content hashing.
% -spec xal_split_batches_loop(xal_strlist(), integer(), integer(), list(list(xal_intstrpair()))) -> list().
xal_split_batches_loop(Paths, Idx, Nw, Bvec) ->
    Result_1 = case (Paths =:= nil orelse Paths =:= []) of
        true -> Bvec;
        false ->
            Bi = al_mod(Idx, Nw),
            xal_split_batches_loop(
                al_cdr(Paths),
                al_wrap((Idx + 1)),
                Nw,
                xal_bucket_add(Bvec, Bi, al_cons(Idx, al_car(Paths)))
            )
    end,
    al_assert(al_truthy(['xal-intstrpair']), "ensures"),
    Result_1.

%% Allocate a vector of n nil slots to hold worker job buckets.
% -spec xal_make_nil_vec_loop(integer(), list(list(xal_intstrpair()))) -> list().
xal_make_nil_vec_loop(N, Acc) ->
    Result_1 = case (N =< 0) of
        true -> al_apply(vec, Acc);
        false -> xal_make_nil_vec_loop(al_wrap((N - 1)), al_cons(nil, Acc))
    end,
    al_assert(al_truthy(['xal-intstrpair']), "ensures"),
    Result_1.

%% Spawn one content-hashing actor per populated bucket.
% !caps: (!fs-ro !actors !try)
% -spec xal_spawn_hash_batches(list(list(xal_intstrpair())), integer(), integer(), pid()) -> any().
xal_spawn_hash_batches(Bvec, I, Nw, Parent) ->
    case (I >= Nw) of
        true -> nil;
        false ->
            spawn(fun() -> xal_hash_worker_fn(Parent, lists:reverse(al_at(Bvec, I))) end),
            xal_spawn_hash_batches(Bvec, al_wrap((I + 1)), Nw, Parent)
    end.

%% Merge a worker's returned (idx, path, size, mtime, hash16) records into the index map.
% -spec xal_insert_hash_batch(xal_veclist(), xal_idxvecmap()) -> xal_idxvecmap().
xal_insert_hash_batch(Ents, Hmap) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Hmap;
        false ->
            E = al_car(Ents),
            xal_insert_hash_batch(al_cdr(Ents), al_put(Hmap, al_at(E, 0), E))
    end.

%% Collect results from all spawned hashing workers, preserving the lowest-index I/O error if any.
% !caps: !actors
% -spec xal_recv_hash_batches(integer(), xal_idxvecmap(), integer(), any()) -> any().
xal_recv_hash_batches(Rem, Hmap, BestIdx, FirstErr) ->
    case (Rem =< 0) of
        true -> {values, Hmap, FirstErr};
        false ->
            Res = receive
                {al_vec, [err, Idx, Msg]} -> al_vec([nil, Idx, Msg]);
                {al_vec, [ok, Items]} -> al_vec([true, -1, Items])
            end,
            case al_truthy(al_at(Res, 0)) of
                true ->
                    xal_recv_hash_batches(
                        al_wrap((Rem - 1)),
                        xal_insert_hash_batch(al_at(Res, 2), Hmap),
                        BestIdx,
                        FirstErr
                    );
                false ->
                    Eidx = al_at(Res, 1),
                    case ((BestIdx < 0) orelse (Eidx < BestIdx)) of
                        true -> xal_recv_hash_batches(al_wrap((Rem - 1)), Hmap, Eidx, al_at(Res, 2));
                        false -> xal_recv_hash_batches(al_wrap((Rem - 1)), Hmap, BestIdx, FirstErr)
                    end
            end
    end.

%% Reconstruct the manifest-ordered fstats list from the index-keyed hash result map.
% -spec xal_collect_ordered_fstats(xal_idxvecmap(), integer(), integer(), xal_veclist()) -> xal_veclist().
xal_collect_ordered_fstats(Hmap, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xal_collect_ordered_fstats(Hmap, al_wrap((I + 1)), N, al_cons(maps:get(I, Hmap, nil), Acc))
    end.

%% Stat, read, and SHA-256 hash manifest source files sequentially, retaining in-memory sources up to 4 MiB total.
% !caps: (!fs-ro !try)
% -spec xal_hash_seq_fstats_srcs(xal_strlist(), integer(), xal_veclist(), any(), integer()) -> any().
xal_hash_seq_fstats_srcs(Paths, Idx, Acc, SrcMap, TotSz) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> {values, lists:reverse(Acc), SrcMap, nil};
        false ->
            P = al_car(Paths),
            St = xal_stat_quiet(P),
            case (not al_truthy(xal_reg_stat_p(St))) of
                true -> {values, nil, nil, ("Source file not found or not a regular file: " ++ P)};
                false ->
                    Sz = al_car(St),
                    Mt = al_car(al_cdr(St)),
                    Src = xal_read_input(P),
                    case (Src =:= nil orelse Src =:= []) of
                        true -> {values, nil, nil, ("Cannot read source file: " ++ P)};
                        false ->
                            Ntot = al_wrap((TotSz + al_len(Src))),
                            Nsmap = case ((not (SrcMap =:= nil orelse SrcMap =:= [])) andalso (Ntot =< 4194304)) of
                                true -> al_put(SrcMap, Idx, Src);
                                false -> nil
                            end,
                            xal_hash_seq_fstats_srcs(
                                al_cdr(Paths),
                                al_wrap((Idx + 1)),
                                al_cons(al_vec([Idx, P, Sz, Mt, xal_hash16(Src)]), Acc),
                                Nsmap,
                                Ntot
                            )
                    end
            end
    end.

%% Hash manifest sources sequentially reusing already-probed `(path . stat)` tuples (re-statting on any size change).
% local
% !caps: (!fs-ro !try)
% -spec xal_hash_seq_fstats_pre(list(any()), integer(), xal_veclist(), any(), integer()) -> any().
xal_hash_seq_fstats_pre(Psts, Idx, Acc, SrcMap, TotSz) ->
    case (Psts =:= nil orelse Psts =:= []) of
        true -> {values, lists:reverse(Acc), SrcMap, nil};
        false ->
            Ps = al_car(Psts),
            P = al_car(Ps),
            St0 = al_cdr(Ps),
            Src = xal_read_input(P),
            case (Src =:= nil orelse Src =:= []) of
                true -> {values, nil, nil, ("Cannot read source file: " ++ P)};
                false ->
                    St = case (al_len(Src) =:= al_car(St0)) of
                        true -> St0;
                        false -> xal_stat_quiet(P)
                    end,
                    case (not al_truthy(xal_reg_stat_p(St))) of
                        true -> {values, nil, nil, ("Cannot stat source file: " ++ P)};
                        false ->
                            Sz = al_car(St),
                            Mt = al_car(al_cdr(St)),
                            Ntot = al_wrap((TotSz + al_len(Src))),
                            Nsmap = case ((not (SrcMap =:= nil orelse SrcMap =:= [])) andalso (Ntot =< 4194304)) of
                                true -> al_put(SrcMap, Idx, Src);
                                false -> nil
                            end,
                            xal_hash_seq_fstats_pre(
                                al_cdr(Psts),
                                al_wrap((Idx + 1)),
                                al_cons(al_vec([Idx, P, Sz, Mt, xal_hash16(Src)]), Acc),
                                Nsmap,
                                Ntot
                            )
                    end
            end
    end.

%% Collect `(path . stat)` tuples while total size stays below `remaining`; returns reversed list or nil when exceeded/missing.
% local
% !caps: (!fs-ro !try)
% -spec xal_source_work_collect(xal_strlist(), integer(), any()) -> any().
xal_source_work_collect(Paths, Remaining, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Paths),
            St = xal_stat_quiet(P),
            case ((not al_truthy(xal_reg_stat_p(St))) orelse (al_car(St) >= Remaining)) of
                true -> nil;
                false ->
                    xal_source_work_collect(
                        al_cdr(Paths),
                        al_wrap((Remaining - al_car(St))),
                        al_cons(al_cons(P, St), Acc)
                    )
            end
    end.

%% Keep low-volume sources in RAM to avoid reading and hashing them again after a plan miss.
% !caps: (!fs-ro !actors !try)
% -spec xal_hash_all_sources_with_srcs(xal_strlist(), integer()) -> any().
xal_hash_all_sources_with_srcs(Paths, Workers) ->
    N = xal_list_len(Paths),
    case ((Workers =< 1) orelse (N < 16)) of
        true -> xal_hash_seq_fstats_srcs(Paths, 0, nil, #{}, 0);
        false -> case (N =< 64) of
            true -> Psts = xal_source_work_collect(Paths, 1048576, nil),
            case (not (Psts =:= nil orelse Psts =:= [])) of
                true -> xal_hash_seq_fstats_pre(Psts, 0, nil, #{}, 0);
                false ->
                    Nw = xal_min2(Workers, N),
                    Bvec = xal_split_batches_loop(Paths, 0, Nw, xal_make_nil_vec_loop(Nw, nil)),
                    xal_spawn_hash_batches(Bvec, 0, Nw, self()),
                    {values, Hmap, Err} = xal_recv_hash_batches(Nw, #{}, -1, nil),
                    case al_truthy(Err) of
                        true -> {values, nil, nil, Err};
                        false -> {values, xal_collect_ordered_fstats(Hmap, 0, N, nil), nil, nil}
                    end
            end;
            false -> Nw_1 = xal_min2(Workers, N),
            Bvec_1 = xal_split_batches_loop(Paths, 0, Nw_1, xal_make_nil_vec_loop(Nw_1, nil)),
            xal_spawn_hash_batches(Bvec_1, 0, Nw_1, self()),
            {values, Hmap_1, Err_1} = xal_recv_hash_batches(Nw_1, #{}, -1, nil),
            case al_truthy(Err_1) of
                true -> {values, nil, nil, Err_1};
                false -> {values, xal_collect_ordered_fstats(Hmap_1, 0, N, nil), nil, nil}
            end
        end
    end.

%% 8a2. Parallel Signature Scanning (workers read their own file path, zero main-heap src garbage!)
%% Re-read a source file under xa-try and verify its SHA-256 still matches the pre-hashed expected digest (TOCTOU guard).
% !caps: (!fs-ro !try)
% -spec xal_read_matching_source(string(), string()) -> any().
xal_read_matching_source(Path, Expected) ->
    Source = xal_read_input(Path),
    case (al_truthy(Source) andalso (xal_hash16(Source) =:= Expected)) of
        true -> Source;
        false -> nil
    end.

%% Re-read a source file without !try and verify its SHA-256 matches the expected digest (TOCTOU guard).
% !caps: !fs-ro
% -spec xal_read_matching_source_notry(string(), string()) -> any().
xal_read_matching_source_notry(Path, Expected) ->
    Source = xal_read_input_notry(Path),
    case (al_truthy(Source) andalso (xal_hash16(Source) =:= Expected)) of
        true -> Source;
        false -> nil
    end.

%% Verify a job's source file has not changed (or reuse pre-verified src-map entry) and run the signature scanner.
% !caps: (!fs-ro !try)
xal_scan_matching_source_with(Job, SrcMap) ->
    Cached = case al_truthy(SrcMap) of
        true -> maps:get(al_at(Job, 0), SrcMap, nil);
        false -> nil
    end,
    Source = case Cached of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xal_read_matching_source(al_at(Job, 1), al_at(Job, 4))
    end,
    case (Source =:= nil orelse Source =:= []) of
        true -> nil;
        false -> xal_scan_summary(Source, al_at(Job, 2), al_at(Job, 3), al_at(Job, 4))
    end.

%% Verify a job's source file has not changed and run the signature scanner to build its XSG8 summary.
% !caps: (!fs-ro !try)
% -spec xal_scan_matching_source(list()) -> any().
xal_scan_matching_source(Job) ->
    xal_scan_matching_source_with(Job, nil).

%% Actor worker loop receiving signature-scan jobs and replying with scanned summaries until nil shutdown.
% !caps: (!fs-ro !actors !try)
% -spec xal_scan_worker_loop(pid()) -> any().
xal_scan_worker_loop(Parent) ->
    Cont = receive
        nil -> nil;
        Job -> (Parent ! al_vec([ok, self(), al_at(Job, 0), xal_scan_matching_source(Job)])),
        true
    end,
    case al_truthy(Cont) of
        true -> xal_scan_worker_loop(Parent);
        false -> nil
    end.

%% Coordinator loop feeding signature-scan misses to workers and collecting indexed scan results.
% !caps: !actors
% -spec xal_scan_pool_loop(xal_veclist(), integer(), #{integer() => any()}) -> #{integer() => any()}.
xal_scan_pool_loop(RemJobs, Pending, ResMap) ->
    case (Pending =< 0) of
        true -> ResMap;
        false ->
            Msg = receive
                {al_vec, [ok, Wpid, Idx, Sum]} -> al_vec([Wpid, Idx, Sum])
            end,
            Wpid_1 = al_at(Msg, 0),
            Idx_1 = al_at(Msg, 1),
            Sum_1 = al_at(Msg, 2),
            Nmap = al_put(ResMap, Idx_1, Sum_1),
            case (RemJobs =:= nil orelse RemJobs =:= []) of
                true ->
                    (Wpid_1 ! nil),
                    xal_scan_pool_loop(nil, al_wrap((Pending - 1)), Nmap);
                false ->
                    (Wpid_1 ! al_car(RemJobs)),
                    xal_scan_pool_loop(al_cdr(RemJobs), Pending, Nmap)
            end
    end.

%% Scan signature-cache misses sequentially, reusing in-memory src-map entries when available.
% !caps: (!fs-ro !try)
% -spec xal_run_scan_seq_with(xal_veclist(), any(), #{integer() => any()}) -> #{integer() => any()}.
xal_run_scan_seq_with(Misses, SrcMap, Acc) ->
    case (Misses =:= nil orelse Misses =:= []) of
        true -> Acc;
        false ->
            Job = al_car(Misses),
            Sum = xal_scan_matching_source_with(Job, SrcMap),
            xal_run_scan_seq_with(al_cdr(Misses), SrcMap, al_put(Acc, al_at(Job, 0), Sum))
    end.

%% Spawn n actor workers for parallel Lisp signature scanning.
% !caps: (!fs-ro !actors !try)
% -spec xal_spawn_scan_workers(pid(), integer(), list(pid())) -> list(pid()).
xal_spawn_scan_workers(Parent, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xal_spawn_scan_workers(
                Parent,
                al_wrap((N - 1)),
                al_cons(spawn(fun() -> xal_scan_worker_loop(Parent) end), Acc)
            )
    end.

%% Scan all signature-cache misses sequentially (when src-map is available or small) or via an LPT-sorted actor pool.
% !caps: (!fs-ro !actors !try)
% -spec xal_run_scan_misses_with(xal_veclist(), integer(), any()) -> #{integer() => any()}.
xal_run_scan_misses_with(Misses, Workers, SrcMap) ->
    case (Misses =:= nil orelse Misses =:= []) of
        true -> #{};
        false -> case ((not (SrcMap =:= nil orelse SrcMap =:= [])) orelse
            (Workers =< 1) orelse
            al_null(al_cdr(Misses))) of
            true -> xal_run_scan_seq_with(Misses, SrcMap, #{});
            false -> Sorted = xal_sort_vdesc(Misses, 2),
            Nw = xal_min2(Workers, xal_list_len(Sorted)),
            Pids = xal_spawn_scan_workers(self(), Nw, nil),
            {values, Rem, Pend} = xal_dispatch_init(Pids, Sorted, 0),
            xal_scan_pool_loop(Rem, Pend, #{})
        end
    end.

%% 8b. Parallel XAO Compilation (sys-exec -> parse XAO1 -> encode XAO7 -> atomic write)
%% Return the last maxn bytes of compiler stdout/stderr for concise error diagnostics.
% -spec xal_tail_str(string(), integer()) -> string().
xal_tail_str(S, Maxn) ->
    N = al_len(S),
    case (N =< Maxn) of
        true -> S;
        false -> al_sub(S, al_wrap((N - Maxn)), N)
    end.

%% Map an XAO1 text compiler entrypoint name to its direct binary XAO7 counterpart.
% -spec xal_xao6_entry_name(string()) -> any().
xal_xao6_entry_name(Fn) ->
    case (Fn =:= "xa-compile-xao-a64") of
        true -> "xa-compile-xao7-a64";
        false -> case (Fn =:= "xa-compile-xao-air-x64") of
            true -> "xa-compile-xao7-air-x64";
            false -> case (Fn =:= "xa-compile-xao-a64-xme") of
                true -> "xa-compile-xao7-a64-xme";
                false -> case (Fn =:= "xa-compile-xao-air-x64-xme") of
                    true -> "xa-compile-xao7-air-x64-xme";
                    false -> case (Fn =:= "xa-compile-stdlib-xao-a64") of
                        true -> "xa-compile-stdlib-xao7-a64";
                        false -> case (Fn =:= "xa-compile-stdlib-xao-air-x64") of
                            true -> "xa-compile-stdlib-xao7-air-x64";
                            false -> case (Fn =:= "xa-compile-rt-xao-a64") of
                                true -> "xa-compile-rt-xao7-a64";
                                false -> case (Fn =:= "xa-compile-rt-xao-air-x64") of
                                    true -> "xa-compile-rt-xao7-air-x64";
                                    false -> case (Fn =:= "xa-compile-rt-acr-xao-air-x64") of
                                        true -> "xa-compile-rt-acr-xao7-air-x64";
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

%% Return whether a compiler argv token consumes the following argument as its value.
% local
% -spec xal_xao6_val_flag_p(string()) -> boolean().
xal_xao6_val_flag_p(A) ->
    ((A =:= "--arg") orelse
        (A =:= "--args") orelse
        (A =:= "--int-arg") orelse
        (A =:= "--file-arg") orelse
        (A =:= "--file-arg2") orelse
        (A =:= "--aln-file-arg") orelse
        (A =:= "--aln-manifest") orelse
        (A =:= "--out") orelse
        (A =:= "--out-elf") orelse
        (A =:= "--out-elf-hex") orelse
        (A =:= "--out-elf-raw") orelse
        (A =:= "--jit-aln") orelse
        (A =:= "--gc-size") orelse
        (A =:= "--gc-thresh") orelse
        (A =:= "-s") orelse
        (A =:= "--bench")).

%% Scan compiler argv tokens after argv[0] for `--call <fn>` and rewrite `<fn>` to its direct XAO7 entrypoint.
% local
% -spec xal_xao6_cmd_loop(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_xao6_cmd_loop(Args, RevPfx) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> nil;
        false ->
            A = al_car(Args),
            Rest = al_cdr(Args),
            case (A =:= "--") of
                true -> nil;
                false -> case ((A =:= "--call") andalso (is_list(Rest) andalso Rest =/= [])) of
                    true -> X6 = xal_xao6_entry_name(al_car(Rest)),
                    case al_truthy(X6) of
                        true -> (lists:reverse(RevPfx) ++ ["--call" | al_cons(X6, al_cdr(Rest))]);
                        false -> nil
                    end;
                    false -> case (al_truthy(xal_xao6_val_flag_p(A)) andalso (is_list(Rest) andalso Rest =/= [])) of
                        true -> xal_xao6_cmd_loop(al_cdr(Rest), [al_car(Rest) | al_cons(A, RevPfx)]);
                        false -> xal_xao6_cmd_loop(Rest, al_cons(A, RevPfx))
                    end
                end
            end
    end.

%% Rewrite a compiler argv list to try the direct binary XAO7 entrypoint when available.
% -spec xal_xao6_cmd(xal_strlist()) -> xal_strlist().
xal_xao6_cmd(Cmd) ->
    case al_null((is_list(Cmd) andalso Cmd =/= [])) of
        true -> nil;
        false ->
            Tail = xal_xao6_cmd_loop(al_cdr(Cmd), nil),
            case al_truthy(Tail) of
                true -> al_cons(al_car(Cmd), Tail);
                false -> nil
            end
    end.

%% Detect an 'Unknown exported/--call function' error indicating an older compiler lacking direct XAO7 entrypoints.
% -spec xal_xao6_missing_err_p(string(), string()) -> boolean().
xal_xao6_missing_err_p(OutS, ErrS) ->
    ((string_find(ErrS, "Unknown exported function", 0) >= 0) orelse
        (string_find(OutS, "Unknown exported function", 0) >= 0) orelse
        (string_find(ErrS, "Unknown --call function", 0) >= 0) orelse
        (string_find(OutS, "Unknown --call function", 0) >= 0)).

%% Execute the compiler to emit an object file, preferring direct XAO7 with automatic fallback to XAO1.
%% `dd` lists the compiler flags passed after `--` (`--verify-ir`, `--fp-contract=fast`).
% !caps: (!io !fs !exec)
% -spec xal_compile_one_xao_exec(xal_strlist(), string(), xal_strlist()) -> any().
xal_compile_one_xao_exec(Cmd, TmpXao1, Dd) ->
    Tail = (["--raw", "--out", TmpXao1] ++ case (Dd =:= nil orelse Dd =:= []) of
    true -> nil;
    false -> al_cons("--", Dd)
end),
    X6Cmd = xal_xao6_cmd(Cmd),
    case (X6Cmd =:= nil orelse X6Cmd =:= []) of
        true -> sys_exec((Cmd ++ Tail), "");
        false ->
            R6 = sys_exec((X6Cmd ++ Tail), ""),
            Rc6 = al_car(R6),
            case (Rc6 =:= 0) of
                true -> R6;
                false -> case al_truthy(xal_xao6_missing_err_p(al_car(al_cdr(R6)), al_nth(2, R6))) of
                    true -> sys_unlink(TmpXao1),
                    sys_exec((Cmd ++ Tail), "");
                    false -> R6
                end
            end
    end.

%% Invoke the compiler into a temp file, convert XAO1 to XAO7 if needed, and atomically write an HMAC-signed .xao2.
% !caps: (!io !fs !exec)
% -spec xal_compile_one_xao_nt(xal_strlist(), string(), string(), string(), string(), string(), string()) -> any().
xal_compile_one_xao_nt(Cmd, OutXao2, Label, CacheDir, Tag, Key, Ts) ->
    xal_compile_one_xao_mode(Cmd, OutXao2, Label, CacheDir, Tag, Key, Ts, nil).

%% Compile and authenticate a cache object under the job's explicit compiler flags `dd` (passed after `--`).
% local
% !caps: (!io !fs !exec)
% -spec xal_compile_one_xao_mode(xal_strlist(), string(), string(), string(), string(), string(), string(), xal_strlist()) -> any().
xal_compile_one_xao_mode(Cmd, OutXao2, Label, CacheDir, Tag, Key, Ts, Dd) ->
    TmpXao1 = xal_path_join(CacheDir, (".tmp_x1_" ++ Tag ++ "_" ++ Ts ++ ".xao")),
    Res = xal_compile_one_xao_exec(Cmd, TmpXao1, Dd),
    Rc = al_car(Res),
    OutS = al_car(al_cdr(Res)),
    ErrS = al_nth(2, Res),
    case (not (Rc =:= 0)) of
        true ->
            sys_unlink(TmpXao1),
            bytes_concat(
                [
                    "Compiler failed for ",
                    Label,
                    " (rc=",
                    al_str(Rc),
                    "):\nstdout: ",
                    xal_tail_str(OutS, 800),
                    "\nstderr: ",
                    xal_tail_str(ErrS, 800)
                ]
            );
        false ->
            St = sys_stat(TmpXao1),
            case ((St =:= nil orelse St =:= []) orelse (al_car(St) =< 0)) of
                true ->
                    sys_unlink(TmpXao1),
                    ("Compiler produced empty .xao for " ++ Label);
                false ->
                    Raw = read_file(TmpXao1),
                    case (((al_len(Raw) >= 92) andalso al_truthy(string_eq_at(Raw, 0, "XAO7"))) orelse
                        al_truthy(xal_t18c_xao8_p(Raw))) of
                        true ->
                            xal_decode_xao2(Raw),
                            case (al_truthy(sys_rename(TmpXao1, OutXao2)) andalso
                                al_truthy(xal_atomic_write_ts(
                                    hmac_sha256(Key, xal_mac_msg(OutXao2, Raw)),
                                    xal_mac_path(OutXao2),
                                    384,
                                    (Tag ++ "m"),
                                    Ts
                                ))) of
                                true -> nil;
                                false ->
                                    sys_unlink(TmpXao1),
                                    ("Failed writing XAO2 for " ++ Label)
                            end;
                        false ->
                            sys_unlink(TmpXao1),
                            {values, Obj, Perr} = xal_parse_xao1(Raw),
                            case al_truthy(Perr) of
                                true -> ("Failed parsing XAO1 for " ++ Label ++ ": " ++ Perr);
                                false ->
                                    X2 = xal_encode_xao2(Obj),
                                    case al_truthy(xal_atomic_write_auth_ts(Key, X2, OutXao2, 420, Tag, Ts)) of
                                        true -> nil;
                                        false -> ("Failed writing XAO2 for " ++ Label)
                                    end
                            end
                    end
            end
    end.

%% Compile job vec (7 slots): #(kind arg1 arg2 arg3 arg4 out-xao2 sort-size)
%% Execute an 'iface' job: TOCTOU-verify source, run xa-xao-iface (or, when slot 3 carries phase-2 sibling
%% `(xif-meta ...)` items, xa-xao-iface-with), and atomically write an HMAC-signed .xif file.
% !caps: (!io !fs !exec)
% -spec xal_exec_iface_job_nt(list(), string()) -> any().
xal_exec_iface_job_nt(Job, Ts) ->
    Comp = al_at(Job, 1),
    SrcPath = al_at(Job, 2),
    Items = al_at(Job, 3),
    Meta = al_at(Job, 4),
    Out = al_at(Job, 5),
    Cdir = al_at(Meta, 0),
    Idx = al_at(Meta, 1),
    OrigPath = al_vec_get_or(Meta, 3, SrcPath),
    Source = xal_read_matching_source_notry(SrcPath, al_at(Meta, 2)),
    Suffix = ("i" ++ al_str(Idx) ++ "_" ++ Ts ++ ".aln"),
    SrcTmp = xal_path_join(Cdir, (".tmp_isrc_" ++ Suffix)),
    ItmTmp = xal_path_join(Cdir, (".tmp_iitm_" ++ Suffix)),
    OutTmp = xal_path_join(Cdir, (".tmp_xif_" ++ Suffix)),
    case (Source =:= nil orelse Source =:= []) of
        true -> ("Source changed during XAO build: " ++ OrigPath);
        false ->
            bytes_write_file(Source, SrcTmp, 420),
            case al_truthy(Items) of
                true -> bytes_write_file(Items, ItmTmp, 420);
                false -> nil
            end,
            Argv = case al_truthy(Items) of
                true ->
                    [
                        Comp,
                        "--call",
                        xal_xme_call_fn("xa-xao-iface-with", SrcPath),
                        "--aln-file-arg",
                        SrcTmp,
                        "--aln-file-arg",
                        ItmTmp,
                        "--raw",
                        "--out",
                        OutTmp
                    ];
                false ->
                    [
                        Comp,
                        "--call",
                        xal_xme_call_fn("xa-xao-iface", SrcPath),
                        "--aln-file-arg",
                        SrcTmp,
                        "--raw",
                        "--out",
                        OutTmp
                    ]
            end,
            Res = sys_exec(Argv, ""),
            Rc = al_car(Res),
            sys_unlink(SrcTmp),
            case al_truthy(Items) of
                true -> sys_unlink(ItmTmp);
                false -> nil
            end,
            case (not (Rc =:= 0)) of
                true ->
                    sys_unlink(OutTmp),
                    bytes_concat(
                        [
                            "Compiler failed for ",
                            OrigPath,
                            " (interface, rc=",
                            al_str(Rc),
                            "):\nstdout: ",
                            xal_tail_str(al_car(al_cdr(Res)), 800),
                            "\nstderr: ",
                            xal_tail_str(al_nth(2, Res), 800)
                        ]
                    );
                false ->
                    St = sys_stat(OutTmp),
                    case ((St =:= nil orelse St =:= []) orelse (al_car(St) =< 0)) of
                        true ->
                            sys_unlink(OutTmp),
                            ("Compiler produced empty interface for " ++ OrigPath);
                        false ->
                            Txt = read_file(OutTmp),
                            sys_unlink(OutTmp),
                            {values, _Rec, Perr} = xal_xif_parse(Txt),
                            case al_truthy(Perr) of
                                true -> ("Compiler produced malformed interface for " ++ OrigPath ++ ": " ++ Perr);
                                false -> case al_truthy(xal_atomic_write_auth_ts(al_at(Job, 7), Txt, Out, 420, ("xif" ++ al_str(Idx)), Ts)) of
                                    true -> nil;
                                    false -> ("Failed writing interface for " ++ OrigPath)
                                end
                            end
                    end
            end
    end.

%% Execute an 'mexp' job: verify source and HMAC-authenticated macro prelude, run xa-xao-expand-unit, and cache .xme.
% !caps: (!io !fs !exec)
% -spec xal_exec_mexp_job_nt(list(), string()) -> any().
xal_exec_mexp_job_nt(Job, Ts) ->
    Comp = al_at(Job, 1),
    SrcPath = al_at(Job, 2),
    PrePath = al_at(Job, 3),
    Meta = al_at(Job, 4),
    Out = al_at(Job, 5),
    Secret = al_at(Job, 7),
    Cdir = al_at(Meta, 0),
    Idx = al_at(Meta, 1),
    SrcH16 = al_at(Meta, 2),
    SrcSha = al_at(Meta, 3),
    PreSha = al_at(Meta, 4),
    CompKey = al_at(Meta, 5),
    Source = xal_read_matching_source_notry(SrcPath, SrcH16),
    PreSrc = xal_read_authentic_notry(Secret, PrePath),
    Suffix = ("m" ++ al_str(Idx) ++ "_" ++ Ts ++ ".aln"),
    SrcTmp = xal_path_join(Cdir, (".tmp_msrc_" ++ Suffix)),
    PreTmp = xal_path_join(Cdir, (".tmp_mpre_" ++ Suffix)),
    OutTmp = xal_path_join(Cdir, (".tmp_xme_" ++ Suffix)),
    case ((Source =:= nil orelse Source =:= []) orelse (not (xal_sha256_hex(Source) =:= SrcSha))) of
        true -> ("Source changed during XAO build: " ++ SrcPath);
        false -> case ((PreSrc =:= nil orelse PreSrc =:= []) orelse
            (not (xal_sha256_multi_hex([CompKey, "xmac2", PreSrc]) =:= PreSha))) of
            true -> ("Macro prelude authentication failed: " ++ PrePath);
            false -> bytes_write_file(Source, SrcTmp, 420),
            bytes_write_file(PreSrc, PreTmp, 420),
            Res = sys_exec(
                [
                    Comp,
                    "--call",
                    "xa-xao-expand-unit-xme",
                    "--aln-file-arg",
                    SrcTmp,
                    "--aln-file-arg",
                    PreTmp,
                    "--arg",
                    al_str(Idx),
                    "--raw",
                    "--out",
                    OutTmp
                ],
                ""
            ),
            Rc = al_car(Res),
            sys_unlink(SrcTmp),
            sys_unlink(PreTmp),
            case (not (Rc =:= 0)) of
                true ->
                    sys_unlink(OutTmp),
                    bytes_concat(
                        [
                            "Compiler failed for ",
                            SrcPath,
                            " (macro expansion, rc=",
                            al_str(Rc),
                            "):\nstdout: ",
                            xal_tail_str(al_car(al_cdr(Res)), 800),
                            "\nstderr: ",
                            xal_tail_str(al_nth(2, Res), 800)
                        ]
                    );
                false ->
                    St = sys_stat(OutTmp),
                    case ((St =:= nil orelse St =:= []) orelse (al_car(St) < 0)) of
                        true ->
                            sys_unlink(OutTmp),
                            ("Compiler produced no macro expansion output for " ++ SrcPath);
                        false ->
                            Txt = case (al_car(St) =:= 0) of
                                true -> "";
                                false -> read_file(OutTmp)
                            end,
                            sys_unlink(OutTmp),
                            case (al_null(xal_parse_xme_meta(Txt)) orelse (not (al_at(al_try_parse_lisp(Txt), 0) =:= ok))) of
                                true -> ("Compiler produced malformed macro expansion for " ++ SrcPath);
                                false -> case al_truthy(xal_atomic_write_auth_ts(Secret, Txt, Out, 420, ("xme" ++ al_str(Idx)), Ts)) of
                                    true -> nil;
                                    false -> ("Failed writing macro expansion for " ++ SrcPath)
                                end
                            end
                    end
            end
        end
    end.

%% Encode verification and float contraction in the compiler build mode used by both cache keys and worker jobs; the
%% `+fp-contract=fast` suffix mirrors the compiler's xa-xao-fp-contract-key and is absent for the default (off).
% -spec xal_compiler_build_mode(string(), boolean(), string()) -> string().
xal_compiler_build_mode(TcMode, VerifyIr, Fpc) ->
    M = case al_truthy(VerifyIr) of
        true -> (TcMode ++ "+verify-ir");
        false -> TcMode
    end,
    case (Fpc =:= "fast") of
        true -> (M ++ "+fp-contract=fast");
        false -> M
    end.

%% Append `+a64-lse` or `+no-a64-lse` onto a compiler build mode when an AArch64 LSE override is active.
% -spec xal_compiler_build_mode_lse(string(), string()) -> string().
xal_compiler_build_mode_lse(Mode, Lse) ->
    case (Lse =:= "on") of
        true -> (Mode ++ "+a64-lse");
        false -> case (Lse =:= "off") of
            true -> (Mode ++ "+no-a64-lse");
            false -> Mode
        end
    end.

%% Append `+a64-dotprod` or `+no-a64-dotprod` onto a compiler build mode when an AArch64 dotprod override is active.
% -spec xal_compiler_build_mode_dp(string(), string()) -> string().
xal_compiler_build_mode_dp(Mode, Dp) ->
    case (Dp =:= "on") of
        true -> (Mode ++ "+a64-dotprod");
        false -> case (Dp =:= "off") of
            true -> (Mode ++ "+no-a64-dotprod");
            false -> Mode
        end
    end.

%% Detect the verification suffix in an internally constructed compiler build mode.
% -spec xal_verify_ir_mode_p(string()) -> boolean().
xal_verify_ir_mode_p(Mode) ->
    (string_find(Mode, "+verify-ir", 0) >= 0).

%% Recover the typecheck mode (the text before the first `+` suffix) from an internally constructed build mode.
% local
% -spec xal_build_tc_mode(string()) -> string().
xal_build_tc_mode(Mode) ->
    I = string_find(Mode, "+", 0),
    case (I < 0) of
        true -> Mode;
        false -> al_sub(Mode, 0, I)
    end.

%% Compiler flags after `--` that a user-unit or stdlib job of build mode `mode` forwards (`--verify-ir`, `--fp-contract=fast`, `-O2`, `--acr`/`--acr-coop`).
% local
% -spec xal_build_dd_flags(string()) -> xal_strlist().
xal_build_dd_flags(Mode) ->
    xal_build_dd_flags_ext(Mode).

%% Execute a base (_runtime/_stdlib) or user-unit XAO compilation job with TOCTOU-checked temp inputs.
% !caps: (!io !fs !exec)
% -spec xal_exec_compile_job_xao_nt(list(), string()) -> any().
xal_exec_compile_job_xao_nt(Job, Ts) ->
    Kind = al_at(Job, 0),
    Comp = al_at(Job, 1),
    OutXao2 = al_at(Job, 5),
    case (Kind =:= base) of
        true ->
            CallFn = al_at(Job, 2),
            Label = al_at(Job, 3),
            Cdir = al_at(Job, 4),
            Bmode = al_vec_get_or(Job, 8, nil),
            Dd = case is_list(Bmode) of
                true -> xal_build_dd_flags_ext(Bmode);
                false -> case al_truthy(Bmode) of
                    true -> ["--verify-ir"];
                    false -> nil
                end
            end,
            xal_compile_one_xao_mode(
                [Comp, "--call", CallFn],
                OutXao2,
                Label,
                Cdir,
                Label,
                al_at(Job, 7),
                Ts,
                Dd
            );
        false ->
            SrcPath = al_at(Job, 2),
            ObjId = al_at(Job, 3),
            Meta = al_at(Job, 4),
            Stem = al_at(Meta, 0),
            ExtB = al_at(Meta, 1),
            Cdir_1 = al_at(Meta, 2),
            Idx = al_at(Meta, 3),
            OrigPath = al_vec_get_or(Meta, 5, SrcPath),
            ModeTag = al_vec_get_or(Meta, 6, nil),
            Mode = al_vec_get_or(Meta, 7, ""),
            TcMode = xal_build_tc_mode(Mode),
            CallFn_1 = xal_xme_call_fn(
                case ((ModeTag =:= true) orelse (ModeTag =:= "aarch64-linux")) of
                    true -> "xa-compile-xao-a64";
                    false -> "xa-compile-xao-air-x64"
                end,
                SrcPath
            ),
            Source = xal_read_matching_source_notry(SrcPath, al_at(Meta, 4)),
            Tag = ("u" ++ al_str(Idx)),
            Suffix = (Tag ++ "_" ++ Ts ++ "_" ++ ObjId ++ Stem ++ ".aln"),
            ExtTmp = xal_path_join(Cdir_1, (".tmp_ext_" ++ Suffix)),
            SrcTmp = xal_path_join(Cdir_1, (".tmp_source_" ++ Suffix)),
            TcArgv = case (TcMode =:= "strict") of
                true -> [
                    Comp,
                    "--call",
                    CallFn_1,
                    "--strict-types",
                    "--aln-file-arg",
                    SrcTmp,
                    "--arg",
                    ObjId,
                    "--aln-file-arg",
                    ExtTmp
                ];
                false -> case (TcMode =:= "notc") of
                    true -> [
                        Comp,
                        "--call",
                        CallFn_1,
                        "--no-typecheck",
                        "--aln-file-arg",
                        SrcTmp,
                        "--arg",
                        ObjId,
                        "--aln-file-arg",
                        ExtTmp
                    ];
                    false -> [Comp, "--call", CallFn_1, "--aln-file-arg", SrcTmp, "--arg", ObjId, "--aln-file-arg", ExtTmp]
                end
            end,
            case (Source =:= nil orelse Source =:= []) of
                true -> ("Source changed during XAO build: " ++ OrigPath);
                false ->
                    bytes_write_file(ExtB, ExtTmp, 420),
                    bytes_write_file(Source, SrcTmp, 420),
                    Err = xal_compile_one_xao_mode(
                        TcArgv,
                        OutXao2,
                        (Stem ++ " (" ++ OrigPath ++ ")"),
                        Cdir_1,
                        Tag,
                        al_at(Job, 7),
                        Ts,
                        xal_build_dd_flags(Mode)
                    ),
                    sys_unlink(ExtTmp),
                    sys_unlink(SrcTmp),
                    Err
            end
    end.

%% Unlink any leftover temporary data or .mac sidecar files from an aborted atomic cache write.
% !caps: !fs
% -spec xal_cleanup_atomic_tmps(string(), string(), string()) -> any().
xal_cleanup_atomic_tmps(OutPath, Tag, Ts) ->
    Dir = xal_path_dirname(OutPath),
    Base = xal_path_basename(OutPath),
    Mpath = xal_mac_path(OutPath),
    Mdir = xal_path_dirname(Mpath),
    Mbase = xal_path_basename(Mpath),
    sys_unlink(xal_path_join(Dir, (".tmp_" ++ Tag ++ "_" ++ Ts ++ "_" ++ Base))),
    sys_unlink(xal_path_join(Mdir, (".tmp_" ++ Tag ++ "m_" ++ Ts ++ "_" ++ Mbase))),
    nil.

%% Clean up all temporary input/output/atomic files created by a failed or aborted compile/iface/mexp job.
% !caps: !fs
% -spec xal_cleanup_job_tmps(list(), string()) -> any().
xal_cleanup_job_tmps(Job, Ts) ->
    Kind = al_at(Job, 0),
    Out = al_at(Job, 5),
    case (Kind =:= iface) of
        true -> Meta = al_at(Job, 4),
        Cdir = al_at(Meta, 0),
        Idx = al_at(Meta, 1),
        Suffix = ("i" ++ al_str(Idx) ++ "_" ++ Ts ++ ".aln"),
        sys_unlink(xal_path_join(Cdir, (".tmp_isrc_" ++ Suffix))),
        sys_unlink(xal_path_join(Cdir, (".tmp_iitm_" ++ Suffix))),
        sys_unlink(xal_path_join(Cdir, (".tmp_xif_" ++ Suffix))),
        xal_cleanup_atomic_tmps(Out, ("xif" ++ al_str(Idx)), Ts);
        false -> case (Kind =:= mexp) of
            true -> Meta_1 = al_at(Job, 4),
            Cdir_1 = al_at(Meta_1, 0),
            Idx_1 = al_at(Meta_1, 1),
            Suffix_1 = ("m" ++ al_str(Idx_1) ++ "_" ++ Ts ++ ".aln"),
            sys_unlink(xal_path_join(Cdir_1, (".tmp_msrc_" ++ Suffix_1))),
            sys_unlink(xal_path_join(Cdir_1, (".tmp_mpre_" ++ Suffix_1))),
            sys_unlink(xal_path_join(Cdir_1, (".tmp_xme_" ++ Suffix_1))),
            xal_cleanup_atomic_tmps(Out, ("xme" ++ al_str(Idx_1)), Ts);
            false -> case (Kind =:= upre) of
                true -> xal_cleanup_upre_tmps(Job, Ts);
                false -> case (Kind =:= base) of
                    true -> Label = al_at(Job, 3),
                    Cdir_2 = al_at(Job, 4),
                    sys_unlink(xal_path_join(Cdir_2, (".tmp_x1_" ++ Label ++ "_" ++ Ts ++ ".xao"))),
                    xal_cleanup_atomic_tmps(Out, Label, Ts);
                    false -> ObjId = al_at(Job, 3),
                    Meta_2 = al_at(Job, 4),
                    Stem = al_at(Meta_2, 0),
                    Cdir_3 = al_at(Meta_2, 2),
                    Idx_2 = al_at(Meta_2, 3),
                    Tag = ("u" ++ al_str(Idx_2)),
                    Suffix_2 = (Tag ++ "_" ++ Ts ++ "_" ++ ObjId ++ Stem ++ ".aln"),
                    sys_unlink(xal_path_join(Cdir_3, (".tmp_ext_" ++ Suffix_2))),
                    sys_unlink(xal_path_join(Cdir_3, (".tmp_source_" ++ Suffix_2))),
                    sys_unlink(xal_path_join(Cdir_3, (".tmp_x1_" ++ Tag ++ "_" ++ Ts ++ ".xao"))),
                    xal_cleanup_atomic_tmps(Out, Tag, Ts)
                end
            end
        end
    end.

%% Dispatch a tagged compile job ('iface, 'mexp, 'upre, 'base, or 'user) without !try.
% !caps: (!io !fs !exec)
% -spec xal_exec_compile_job_nt(list(), string()) -> any().
xal_exec_compile_job_nt(Job, Ts) ->
    case (al_at(Job, 0) =:= iface) of
        true -> xal_exec_iface_job_nt(Job, Ts);
        false -> case (al_at(Job, 0) =:= mexp) of
            true -> xal_exec_mexp_job_nt(Job, Ts);
            false -> case (al_at(Job, 0) =:= upre) of
                true -> xal_exec_upre_job_nt(Job, Ts);
                false -> xal_exec_compile_job_xao_nt(Job, Ts)
            end
        end
    end.

%% Run a compile job under xa-try, cleaning up all temporary files if an exception occurs.
% !caps: (!io !fs !exec !try)
% -spec xal_exec_compile_job(list()) -> any().
xal_exec_compile_job(Job) ->
    Ts = al_str(sys_time_ns()),
    Tr = al_try(fun() -> xal_exec_compile_job_nt(Job, Ts) end),
    case (al_at(Tr, 0) =:= ok) of
        true -> al_at(Tr, 1);
        false ->
            xal_cleanup_job_tmps(Job, Ts),
            al_at(Tr, 1)
    end.

%% Tag each compile job with its manifest-order index and size for LPT scheduling with deterministic error reporting.
% -spec xal_tag_comp_jobs(xal_veclist(), integer(), xal_veclist()) -> xal_veclist().
xal_tag_comp_jobs(Jobs, Idx, Acc) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            J = al_car(Jobs),
            xal_tag_comp_jobs(al_cdr(Jobs), al_wrap((Idx + 1)), al_cons(al_vec([Idx, J, al_at(J, 6)]), Acc))
    end.

%% Extract the lowest-index queued job strictly before `limit`, dropping all queued jobs at or after `limit`.
% -spec xal_comp_take_earliest(xal_veclist(), integer(), any(), xal_veclist()) -> {list() | nil, xal_veclist()}.
xal_comp_take_earliest(Xs, Limit, Best, RestRev) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Best, lists:reverse(RestRev));
        false ->
            It = al_car(Xs),
            Idx = al_at(It, 0),
            case (Idx >= Limit) of
                true -> xal_comp_take_earliest(al_cdr(Xs), Limit, Best, RestRev);
                false -> case ((Best =:= nil orelse Best =:= []) orelse (Idx < al_at(Best, 0))) of
                    true -> xal_comp_take_earliest(
                        al_cdr(Xs),
                        Limit,
                        It,
                        case (Best =:= nil orelse Best =:= []) of
                            true -> RestRev;
                            false -> al_cons(Best, RestRev)
                        end
                    );
                    false -> xal_comp_take_earliest(al_cdr(Xs), Limit, Best, al_cons(It, RestRev))
                end
            end
    end.

%% Actor worker loop executing indexed compile/iface/mexp jobs under xa-try and reporting ok/err with job index until nil shutdown.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_comp_worker_loop(pid()) -> any().
xal_comp_worker_loop(Parent) ->
    Cont = receive
        nil -> nil;
        Item -> Idx = al_at(Item, 0),
        Job = al_at(Item, 1),
        Ts = al_str(sys_time_ns()),
        Tr = al_try(fun() -> xal_exec_compile_job_nt(Job, Ts) end),
        Err = case (al_at(Tr, 0) =:= ok) of
            true -> al_at(Tr, 1);
            false ->
                xal_cleanup_job_tmps(Job, Ts),
                al_at(Tr, 1)
        end,
        case al_truthy(Err) of
            true -> (Parent ! al_vec([err, self(), Idx, Err]));
            false -> (Parent ! al_vec([ok, self(), Idx]))
        end,
        true
    end,
    case al_truthy(Cont) of
        true -> xal_comp_worker_loop(Parent);
        false -> nil
    end.

%% Coordinator loop feeding indexed compile jobs to workers and reporting the lowest-index failing job deterministically.
% !caps: !actors
% -spec xal_comp_pool_loop(xal_veclist(), integer(), integer(), any()) -> any().
xal_comp_pool_loop(RemJobs, Pending, BestIdx, BestErr) ->
    case (Pending =< 0) of
        true -> BestErr;
        false ->
            Msg = receive
                {al_vec, [err, Wpid, Idx, Err]} -> al_vec([Wpid, Idx, Err]);
                {al_vec, [ok, Wpid_1, Idx_1]} -> al_vec([Wpid_1, Idx_1, nil])
            end,
            Wpid_2 = al_at(Msg, 0),
            Idx_2 = al_at(Msg, 1),
            Err_1 = al_at(Msg, 2),
            Better = ((not (Err_1 =:= nil orelse Err_1 =:= [])) andalso ((BestIdx < 0) orelse (Idx_2 < BestIdx))),
            NbestIdx = case al_truthy(Better) of
                true -> Idx_2;
                false -> BestIdx
            end,
            NbestErr = case al_truthy(Better) of
                true -> Err_1;
                false -> BestErr
            end,
            case ((RemJobs =:= nil orelse RemJobs =:= []) orelse (NbestIdx =:= 0)) of
                true -> (Wpid_2 ! nil),
                xal_comp_pool_loop(nil, al_wrap((Pending - 1)), NbestIdx, NbestErr);
                false -> case (NbestIdx < 0) of
                    true -> (Wpid_2 ! al_car(RemJobs)),
                    xal_comp_pool_loop(al_cdr(RemJobs), Pending, NbestIdx, NbestErr);
                    false -> Pick = xal_comp_take_earliest(RemJobs, NbestIdx, nil, nil),
                    Nxt = al_car(Pick),
                    Nrem = al_cdr(Pick),
                    case (Nxt =:= nil orelse Nxt =:= []) of
                        true ->
                            (Wpid_2 ! nil),
                            xal_comp_pool_loop(nil, al_wrap((Pending - 1)), NbestIdx, NbestErr);
                        false ->
                            (Wpid_2 ! Nxt),
                            xal_comp_pool_loop(Nrem, Pending, NbestIdx, NbestErr)
                    end
                end
            end
    end.

%% Execute compile jobs sequentially, stopping on the first error.
% !caps: (!io !fs !exec !try)
% -spec xal_run_compile_seq(xal_veclist()) -> any().
xal_run_compile_seq(Jobs) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> nil;
        false ->
            Err = xal_exec_compile_job(al_car(Jobs)),
            case al_truthy(Err) of
                true -> Err;
                false -> xal_run_compile_seq(al_cdr(Jobs))
            end
    end.

%% Spawn n actor workers for parallel XAO/interface/macro-expansion compilation.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_spawn_comp_workers(pid(), integer(), list(pid())) -> list(pid()).
xal_spawn_comp_workers(Parent, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xal_spawn_comp_workers(
                Parent,
                al_wrap((N - 1)),
                al_cons(spawn(fun() -> xal_comp_worker_loop(Parent) end), Acc)
            )
    end.

%% Run compile jobs sequentially or across an LPT-sorted multicore actor pool, reporting the lowest-index error deterministically.
% !caps: (!io !fs !exec !actors !try)
% -spec xal_run_compile_jobs(xal_veclist(), integer()) -> any().
xal_run_compile_jobs(Jobs, Workers) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> nil;
        false -> case ((Workers =< 1) orelse al_null(al_cdr(Jobs))) of
            true -> xal_run_compile_seq(Jobs);
            false -> Sorted = xal_sort_vdesc(xal_tag_comp_jobs(Jobs, 0, nil), 2),
            Nw = xal_min2(Workers, xal_list_len(Sorted)),
            Pids = xal_spawn_comp_workers(self(), Nw, nil),
            {values, Rem, Pend} = xal_dispatch_init(Pids, Sorted, 0),
            xal_comp_pool_loop(Rem, Pend, -1, nil)
        end
    end.

%% 8c. Fast Zero-Copy Direct XAO2 Loading (O(1) per file, zero actor msg copy overhead!)
%% Decode cached objects in manifest order, reusing authenticated bytes from a plan-hit list or an incremental path->bytes map.
% !caps: (!fs-ro !try)
% -spec xal_load_xao2_seq_map(string(), xal_strlist(), xal_strlist(), any(), xal_veclist()) -> any().
xal_load_xao2_seq_map(Key, Paths, VerifiedRaws, RawsMap, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> {values, lists:reverse(Acc), nil};
        false ->
            P = al_car(Paths),
            Raw = case al_truthy(VerifiedRaws) of
                true -> al_car(VerifiedRaws);
                false -> case al_truthy(RawsMap) of
                    true -> maps:get(P, RawsMap, nil);
                    false -> nil
                end
            end,
            {values, Obj, Err} = case al_truthy(Raw) of
                true -> xal_decode_xao2_safe(Raw);
                false -> xal_load_xao2_file(Key, P)
            end,
            case al_truthy(Err) of
                true -> {values, nil, Err};
                false ->
                    xal_load_xao2_seq_map(
                        Key,
                        al_cdr(Paths),
                        case al_truthy(VerifiedRaws) of
                            true -> al_cdr(VerifiedRaws);
                            false -> nil
                        end,
                        RawsMap,
                        al_cons(Obj, Acc)
                    )
            end
    end.

%% Manifest-level content-verified plan key: hashes comp-key + every (path, src-hash16)
%% Return the default x86-64 binary plan cache filename (_plan_v2.bin).
% -spec xal_plan_file_name() -> string().
xal_plan_file_name() ->
    "_plan_v2.bin".

%% Return the default x86-64 binary signature cache filename (_sigs_v8.bin).
% -spec xal_sig_file_name() -> string().
xal_sig_file_name() ->
    "_sigs_v8.bin".

%% Return the target-qualified binary plan cache filename so x86-64 and AArch64 caches stay isolated.
% -spec xal_plan_file_name_for(any()) -> string().
xal_plan_file_name_for(Target) ->
    case ((Target =:= nil orelse Target =:= []) orelse (Target =:= "x86_64-linux")) of
        true -> "_plan_v2.bin";
        false -> ("_plan_v2_" ++ Target ++ ".bin")
    end.

%% Return the target-qualified binary signature cache filename for the active target architecture.
% -spec xal_sig_file_name_for(any()) -> string().
xal_sig_file_name_for(Target) ->
    case ((Target =:= nil orelse Target =:= []) orelse (Target =:= "x86_64-linux")) of
        true -> "_sigs_v8.bin";
        false -> ("_sigs_v8_" ++ Target ++ ".bin")
    end.

%% Single source of truth for the .xao2 cache format version; bump whenever cached object metadata changes
%% meaning (CAP_CHECKED bit 9 !ffi and bit 16 did), so every pre-existing cached object and plan misses instead of being reused.
% -spec xal_cache_format_ver() -> string().
xal_cache_format_ver() ->
    "private-xao-v9".

%% Derive the compiler coherence key by SHA-256 hashing the format tag, target, and SHA-256 of compiler binary bytes (zero 16 MiB copy).
% -spec xal_compiler_cache_key(string(), string()) -> string().
xal_compiler_cache_key(Target, CompBytes) ->
    xal_hash16_multi([xal_cache_format_ver(), Target, sha256(CompBytes)]).

%% Derive the compiler coherence key with optional typecheck mode isolation (`""`, `"strict"`, `"notc"`).
% -spec xal_compiler_cache_key_tc(string(), string(), string()) -> string().
xal_compiler_cache_key_tc(Target, TcMode, CompBytes) ->
    case ((TcMode =:= nil orelse TcMode =:= []) orelse (TcMode =:= "")) of
        true -> xal_compiler_cache_key(Target, CompBytes);
        false -> xal_hash16_multi([xal_cache_format_ver(), Target, ("tc:" ++ TcMode), sha256(CompBytes)])
    end.

%% Accumulate (path, src-hash16) pairs from fstats into a multi-part manifest content hash.
% -spec xal_manifest_key_loop(xal_veclist(), xal_strlist()) -> string().
xal_manifest_key_loop(Fstats, Acc) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> xal_hash16_multi(lists:reverse(Acc));
        false ->
            Fs = al_car(Fstats),
            xal_manifest_key_loop(al_cdr(Fstats), [al_at(Fs, 4) | al_cons(al_at(Fs, 1), Acc)])
    end.

%% Compute the XPL2 manifest-level cache key over the scanner version, compiler key, and every source path and content hash.
% -spec xal_manifest_key(string(), xal_veclist()) -> string().
xal_manifest_key(CompKey, Fstats) ->
    xal_manifest_key_loop(Fstats, ["xpl2", xal_sig_scanner_ver(), CompKey]).

%% Binary Plan Cache (_plan_v2.bin, magic "XPL2")
%% Atomically write and HMAC-sign the XPL2 manifest plan cache (_plan_v2*.bin).
% !caps: (!io !fs)
% -spec xal_save_plan(string(), string(), string(), boolean(), xal_strlist()) -> boolean().
xal_save_plan(Key, PlanPath, Mkey, IncludeStdlib, AllX2Paths) ->
    Hdr = [
        bytes_u32(xal_list_len(AllX2Paths)),
        bytes_u32(
            case al_truthy(IncludeStdlib) of
                true -> 1;
                false -> 0
            end
        ),
        Mkey,
        "XPL2"
    ],
    Blob = xal_pack_syms_loop(AllX2Paths, Hdr),
    xal_atomic_write_auth(Key, Blob, PlanPath, 420, "plan").

%% Check whether a decoded cache path string contains an embedded NUL byte.
% -spec xal_has_nul_p(string(), integer(), integer()) -> boolean().
xal_has_nul_p(S, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case (al_at(S, I) =:= 0) of
            true -> true;
            false -> xal_has_nul_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Compare a segment by length and bytes so validation never copies the path.
% local
% -spec xal_bad_plan_segment_p(string(), integer(), integer()) -> boolean().
xal_bad_plan_segment_p(S, Start, End) ->
    Width = al_wrap((End - Start)),
    ((Width =:= 0) orelse
        ((Width =< 2) andalso
            (al_at(S, Start) =:= 46) andalso
            ((Width =:= 1) orelse (al_at(S, al_wrap((Start + 1))) =:= 46)))).

%% Reject empty, '.', or '..' path segments by jumping from separator to separator.
% local
% -spec xal_bad_rel_segs_p(string(), integer(), integer()) -> boolean().
xal_bad_rel_segs_p(S, N, Start) ->
    Slash = bytes_find_byte(S, Start, 47),
    case (Slash < 0) of
        true -> xal_bad_plan_segment_p(S, Start, N);
        false ->
            case xal_bad_plan_segment_p(S, Start, Slash) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_bad_rel_segs_p(S, N, al_wrap((Slash + 1)))
            end
    end.

%% Validate plan paths without building a prefix or copying the basename out of the packed path.
% local
% -spec xal_valid_plan_path_p(string(), string()) -> boolean().
xal_valid_plan_path_p(P, CacheDir) ->
    Pn = al_len(P),
    Cn = al_len(CacheDir),
    case ((Pn =:= 0) orelse (bytes_find_byte(P, 0, 0) >= 0)) of
        true -> nil;
        false -> case ((Cn =:= 0) orelse (CacheDir =:= ".")) of
            true -> (not al_truthy(xal_bad_rel_segs_p(P, Pn, 0)));
            false -> Start = case (al_at(CacheDir, al_wrap((Cn - 1))) =:= 47) of
                true -> Cn;
                false -> al_wrap((Cn + 1))
            end,
            case (Start < Pn) of
                true ->
                    case al_truthy(string_eq_at(P, 0, CacheDir)) of
                        true ->
                            ((al_at(P, al_wrap((Start - 1))) =:= 47) andalso
                                (bytes_find_byte(P, Start, 47) < 0) andalso
                                (not al_truthy(xal_bad_plan_segment_p(P, Start, Pn))));
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Decode and validate each object path, rejecting plans copied outside their original cache directory.
%% Stat only while estimating parallel work; the authenticated reader handles absence on either path.
% local
% !caps: (!fs-ro !try)
% -spec xal_dec_plan_paths(string(), integer(), integer(), integer(), string(), xal_strlist(), integer()) -> any().
xal_dec_plan_paths(Buf, Pos, N, Rem, CacheDir, Acc, BytesLeft) ->
    case (Rem =< 0) of
        true -> case (Pos =:= N) of
            true -> {values, lists:reverse(Acc), true, (BytesLeft =:= 0)};
            false -> {values, nil, nil, nil}
        end;
        false -> case (Pos >= N) of
            true -> {values, nil, nil, nil};
            false -> {values, P, Np} = xal_read_str_at(Buf, Pos),
            case (not al_truthy(xal_valid_plan_path_p(P, CacheDir))) of
                true -> {values, nil, nil, nil};
                false -> case (BytesLeft =:= 0) of
                    true -> xal_dec_plan_paths(Buf, Np, N, al_wrap((Rem - 1)), CacheDir, al_cons(P, Acc), 0);
                    false -> St = xal_stat_quiet(P),
                    case (St =:= nil orelse St =:= []) of
                        true -> {values, nil, nil, nil};
                        false ->
                            Size = al_car(St),
                            Left = case (Size >= BytesLeft) of
                                true -> 0;
                                false -> al_wrap((BytesLeft - Size))
                            end,
                            xal_dec_plan_paths(Buf, Np, N, al_wrap((Rem - 1)), CacheDir, al_cons(P, Acc), Left)
                    end
                end
            end
        end
    end.

%% Validate an authenticated _plan_v2.bin header and decode its object paths: (values ok inc-std paths parallel-work).
%% A manifest-key mismatch or rejected path is a quiet miss (ok nil); a malformed header or count raises an error.
% local
% !caps: (!fs-ro !try)
% -spec xal_plan_paths(string(), string(), string(), integer()) -> any().
xal_plan_paths(Buf, Mkey, CacheDir, Workers) ->
    case (al_len(Buf) < 76) of
        true -> error("Truncated _plan_v2.bin header");
        false -> case (not al_truthy(string_eq_at(Buf, 0, "XPL2"))) of
            true -> error("Invalid _plan_v2.bin header");
            false -> case (not al_truthy(string_eq_at(Buf, 4, Mkey))) of
                true -> {values, nil, nil, nil, nil};
                false -> IncStd = (not (xal_read_u32_at(Buf, 68) =:= 0)),
                Cnt = xal_read_u32_at(Buf, 72),
                case ((Cnt < 0) orelse (Cnt > 1000000)) of
                    true -> error("Invalid _plan_v2.bin entry count");
                    false ->
                        {values, Paths, Ok, ParallelWork} = xal_dec_plan_paths(
                            Buf,
                            76,
                            al_len(Buf),
                            Cnt,
                            CacheDir,
                            nil,
                            case ((Workers > 1) andalso (Cnt >= 16)) of
                                true -> 4194304;
                                false -> 0
                            end
                        ),
                        {values, Ok, IncStd, Paths, ParallelWork}
                end
            end
        end
    end.

%% Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification in parallel.
% !caps: (!fs-ro !actors !try)
xal_try_load_plan_par(Key, PlanPath, Mkey, CacheDir, Workers) ->
    Buf = xal_read_authentic(Key, PlanPath),
    case (Buf =:= nil orelse Buf =:= []) of
        true -> {values, nil, nil, nil, nil};
        false ->
            {values, Ok, IncStd, Paths, ParallelWork} = xal_plan_paths(Buf, Mkey, CacheDir, Workers),
            case (not al_truthy(Ok)) of
                true -> {values, nil, nil, nil, nil};
                false ->
                    {values, Raws, Authentic} = xal_read_plan_objects_par(Key, Paths, Workers, ParallelWork),
                    case al_truthy(Authentic) of
                        true -> {values, true, IncStd, Paths, Raws};
                        false -> {values, nil, nil, nil, nil}
                    end
            end
    end.

%% Authenticate _plan_v2.bin, match its manifest key, and verify every referenced .xao2 artifact passes HMAC verification.
% !caps: (!fs-ro !try)
% -spec xal_try_load_plan(string(), string(), string(), string()) -> any().
xal_try_load_plan(Key, PlanPath, Mkey, CacheDir) ->
    Buf = xal_read_authentic(Key, PlanPath),
    case (Buf =:= nil orelse Buf =:= []) of
        true -> {values, nil, nil, nil, nil};
        false ->
            {values, Ok, IncStd, Paths, _ParallelWork} = xal_plan_paths(Buf, Mkey, CacheDir, 1),
            case (not al_truthy(Ok)) of
                true -> {values, nil, nil, nil, nil};
                false ->
                    {values, Raws, Authentic} = xal_read_plan_objects(Key, Paths, nil),
                    case al_truthy(Authentic) of
                        true -> {values, true, IncStd, Paths, Raws};
                        false -> {values, nil, nil, nil, nil}
                    end
            end
    end.

%% Stage 1 helper: check precomputed (idx, read-path, sz, mt, h16) against sig cache keyed by orig-path
% -spec xal_prep_sources(xal_strlist(), xal_veclist(), xal_vecmap(), xal_strlist(), xal_intlist(), xal_idxvecmap(), xal_veclist()) -> list().
xal_prep_sources(OrigPaths, Fstats, SigCache, HashesRev, SizesRev, HitsMap, MissesRev) ->
    case (Fstats =:= nil orelse Fstats =:= []) of
        true -> al_vec([lists:reverse(HashesRev), lists:reverse(SizesRev), HitsMap, lists:reverse(MissesRev)]);
        false ->
            OrigP = al_car(OrigPaths),
            Fs = al_car(Fstats),
            Idx = al_at(Fs, 0),
            ReadP = al_at(Fs, 1),
            Sz = al_at(Fs, 2),
            Mt = al_at(Fs, 3),
            H16 = al_at(Fs, 4),
            SigH16 = xal_sig_entry_hash(H16),
            Ent = maps:get(OrigP, SigCache, nil),
            case (al_truthy(Ent) andalso
                (al_at(Ent, 0) =:= Sz) andalso
                (al_at(Ent, 1) =:= Mt) andalso
                (al_at(Ent, 2) =:= SigH16)) of
                true ->
                    xal_prep_sources(
                        al_cdr(OrigPaths),
                        al_cdr(Fstats),
                        SigCache,
                        al_cons(H16, HashesRev),
                        al_cons(Sz, SizesRev),
                        al_put(HitsMap, Idx, Ent),
                        MissesRev
                    );
                false ->
                    xal_prep_sources(
                        al_cdr(OrigPaths),
                        al_cdr(Fstats),
                        SigCache,
                        al_cons(H16, HashesRev),
                        al_cons(Sz, SizesRev),
                        HitsMap,
                        al_cons(al_vec([Idx, ReadP, Sz, Mt, H16, OrigP]), MissesRev)
                    )
            end
    end.

%% Split manifest sources into signature-cache hits and scan misses using size, mtime, and SHA-256 hash16.
% -spec xal_prep_all_sources(xal_strlist(), xal_veclist(), xal_vecmap()) -> any().
xal_prep_all_sources(OrigPaths, Fstats, SigCache) ->
    R = xal_prep_sources(OrigPaths, Fstats, SigCache, nil, nil, #{}, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Combine signature-cache hits and newly scanned summaries in manifest order, updating the sig cache and stdlib flag.
% -spec xal_merge_summaries(xal_strlist(), integer(), xal_idxvecmap(), #{integer() => any()}, xal_vecmap(), xal_veclist(), boolean()) -> list().
xal_merge_summaries(Paths, Idx, HitMap, MissMap, SigCache, SumsRev, HasStd) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> al_vec([lists:reverse(SumsRev), SigCache, HasStd]);
        false ->
            P = al_car(Paths),
            H = maps:get(Idx, HitMap, nil),
            Sum = case H of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    maps:get(Idx, MissMap, nil)
            end,
            Ncache = case al_truthy(H) of
                true -> SigCache;
                false -> al_put(SigCache, P, Sum)
            end,
            Nhstd = case HasStd of AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2; _ -> al_at(Sum, 3) end,
            xal_merge_summaries(
                al_cdr(Paths),
                al_wrap((Idx + 1)),
                HitMap,
                MissMap,
                Ncache,
                al_cons(Sum, SumsRev),
                Nhstd
            )
    end.

%% Merge all unit signature summaries and detect whether any user file defines xa-std-parse-lisp.
% -spec xal_merge_all_summaries(xal_strlist(), xal_idxvecmap(), #{integer() => any()}, xal_vecmap()) -> any().
xal_merge_all_summaries(Paths, HitMap, MissMap, SigCache) ->
    R = xal_merge_summaries(Paths, 0, HitMap, MissMap, SigCache, nil, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2)}.

%% Return the first source path whose parallel signature scan failed (e.g., source modified mid-build), or nil.
% -spec xal_first_missing_scan(xal_veclist(), #{integer() => any()}) -> any().
xal_first_missing_scan(Jobs, Scans) ->
    case (Jobs =:= nil orelse Jobs =:= []) of
        true -> nil;
        false ->
            Job = al_car(Jobs),
            case al_truthy(maps:get(al_at(Job, 0), Scans, nil)) of
                true -> xal_first_missing_scan(al_cdr(Jobs), Scans);
                false -> al_vec_get_or(Job, 5, al_at(Job, 1))
            end
    end.

%% Advance past one packed EXPORT closure or cstring field (either local u32 offset or length-prefixed symbol).
% -spec xal_skip_exp_field(string(), integer()) -> integer().
xal_skip_exp_field(Ebin, Pos) ->
    Off = xal_read_u32_at(Ebin, Pos),
    case (Off =:= 4294967295) of
        true ->
            Slen = xal_read_u32_at(Ebin, al_wrap((Pos + 4))),
            xal_check_range(Ebin, al_wrap((Pos + 8)), Slen, "export field"),
            al_wrap((Pos + al_wrap((8 + Slen))));
        false -> al_wrap((Pos + 4))
    end.

%% Seed the global function-arity map from the compiled _stdlib .xao2 object's packed EXPORT table.
% -spec xal_seed_stdlib_sigs(string(), integer(), integer(), xal_uniqintmap()) -> xal_uniqintmap().
xal_seed_stdlib_sigs(Ebin, Pos, N, Gmap) ->
    case (Pos >= N) of
        true -> Gmap;
        false ->
            {values, Fn, P1} = xal_read_str_at(Ebin, Pos),
            P2 = xal_skip_exp_field(Ebin, P1),
            P3 = xal_skip_exp_field(Ebin, P2),
            Ar = xal_u32_to_i32(xal_read_u32_at(Ebin, P3)),
            xal_seed_stdlib_sigs(Ebin, al_wrap((P3 + 4)), N, al_put(Gmap, string:lowercase(Fn), Ar))
    end.

%% Merge one unit's ordered public definitions into global arity, uniqueness, and capability maps (last-def-wins).
% -spec xal_merge_top_ord_bin(string(), integer(), integer(), xal_intmap(), xal_intmap(), xal_intmap()) -> any().
xal_merge_top_ord_bin(Tbin, Pos, N, Gmap, Umap, Cmap) ->
    case (Pos >= N) of
        true -> {values, Gmap, Umap, Cmap};
        false ->
            {values, Nm, P1} = xal_read_str_at(Tbin, Pos),
            Ar = xal_u32_to_i32(xal_read_u32_at(Tbin, P1)),
            xal_merge_top_ord_bin(
                Tbin,
                al_wrap((P1 + 4)),
                N,
                al_put(Gmap, Nm, Ar),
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
            )
    end.

%% Fold every unit's packed public definitions, !unique masks, and capability masks into the global signature maps. A
%% unit's Wave-T18 borrow masks ride in the capability map under the reserved `" ?b <name>"` keys (no symbol starts
%% with a space), so the extern channel needs no fourth map.
% -spec xal_merge_all_sigs_loop(xal_veclist(), xal_intmap(), xal_intmap(), xal_intmap()) -> any().
xal_merge_all_sigs_loop(Sums, Gmap, Umap, Cmap) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> {values, Gmap, Umap, Cmap};
        false ->
            Sum = al_car(Sums),
            Tbin = al_at(Sum, 4),
            Ubin = al_at(Sum, 8),
            Cpbin = al_at(Sum, 9),
            {values, Gm1, Um1, Cm1} = xal_merge_top_ord_bin(Tbin, 0, al_len(Tbin), Gmap, Umap, Cmap),
            Um2 = case (al_len(Ubin) =:= 0) of
                true -> Um1;
                false -> xal_unpack_u64_map_loop(Ubin, 0, al_len(Ubin), Um1)
            end,
            _Th1 = case (al_len(Cpbin) =:= 0) of
                true -> Cm1;
                false -> xal_unpack_u64_map_loop(Cpbin, 0, al_len(Cpbin), Cm1)
            end,
            _Th2 = xal_t18c_merge_bor(xal_t18c_sum_bor(Sum), _Th1),
            xal_merge_all_sigs_loop(al_cdr(Sums), Gm1, Um2, _Th2)
    end.

%% Build the merged cross-unit global arity, uniqueness, and capability maps from all unit summaries.
% -spec xal_merge_all_sigs(xal_veclist(), xal_intmap(), xal_intmap(), xal_intmap()) -> any().
xal_merge_all_sigs(Sums, Gmap, Umap, Cmap) ->
    xal_merge_all_sigs_loop(Sums, Gmap, Umap, Cmap).

%% Encode an extern signature entry as arity, (arity . umask), (arity umask . cmask) or, with a Wave-T18 borrow mask,
%% (arity umask cmask . bmask) depending on nonzero masks.
% -spec xal_ext_sig_val(string(), integer(), xal_intmap(), xal_intmap()) -> any().
xal_ext_sig_val(Sym, Ar, Umap, Cmap) ->
    Um = begin
        U = al_map_get_or(Umap, Sym, 0),
        case (U > 0) of
            true -> U;
            false -> 0
        end
    end,
    Cm = begin
        C = al_map_get_or(Cmap, Sym, 0),
        case (C > 0) of
            true -> C;
            false -> 0
        end
    end,
    Bm = xal_t18c_bor_of(Cmap, Sym),
    case (Bm > 0) of
        true -> [Ar | [Um | al_cons(Cm, Bm)]];
        false -> case (Cm > 0) of
            true -> [Ar | al_cons(Um, Cm)];
            false -> case (Um > 0) of
                true -> al_cons(Ar, Um);
                false -> Ar
            end
        end
    end.

%% Resolve a unit's external candidate symbols against global signature maps into an externs alist.
% -spec xal_collect_externs_bin(string(), integer(), integer(), xal_intmap(), xal_intmap(), xal_intmap(), list(xal_stranypair())) -> list(xal_stranypair()).
xal_collect_externs_bin(Cbin, Pos, N, Gmap, Umap, Cmap, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Sym, Npos} = xal_read_str_at(Cbin, Pos),
            V = maps:get(Sym, Gmap, nil),
            case al_truthy(V) of
                true ->
                    xal_collect_externs_bin(
                        Cbin,
                        Npos,
                        N,
                        Gmap,
                        Umap,
                        Cmap,
                        al_cons(al_cons(Sym, xal_ext_sig_val(Sym, V, Umap, Cmap)), Acc)
                    );
                false -> xal_collect_externs_bin(Cbin, Npos, N, Gmap, Umap, Cmap, Acc)
            end
    end.

%% Check whether any manifest unit declares external (import ...) dependencies.
% -spec xal_any_imports_p(xal_veclist()) -> boolean().
xal_any_imports_p(Sums) ->
    case (Sums =:= nil orelse Sums =:= []) of
        true -> nil;
        false -> case (al_len(al_at(al_car(Sums), 6)) > 0) of
            true -> true;
            false -> xal_any_imports_p(al_cdr(Sums))
        end
    end.

%% Index '<module>/<fn>' global definitions by module prefix (supporting hierarchical modules a/b/fn) for fast import extern expansion.
% -spec xal_build_mod_sig_map_loop(xal_strlist(), xal_intmap(), xal_intmap(), xal_intmap(), #{string() => list(xal_stranypair())}) -> #{string() => list(xal_stranypair())}.
xal_build_mod_sig_map_loop(Keys, Gmap, Umap, Cmap, Msm) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Msm;
        false ->
            K = al_car(Keys),
            Sl = xal_xif_last_slash(K, 0, al_len(K), -1),
            case (Sl =< 0) of
                true -> xal_build_mod_sig_map_loop(al_cdr(Keys), Gmap, Umap, Cmap, Msm);
                false ->
                    Mname = al_sub(K, 0, Sl),
                    Ent = al_cons(K, xal_ext_sig_val(K, al_map_get_or(Gmap, K, 0), Umap, Cmap)),
                    Cur = al_map_get_or(Msm, Mname, nil),
                    xal_build_mod_sig_map_loop(al_cdr(Keys), Gmap, Umap, Cmap, al_put(Msm, Mname, al_cons(Ent, Cur)))
            end
    end.

%% Build the module->signatures index when at least one unit uses (import ...).
% -spec xal_build_mod_sig_map(xal_veclist(), xal_intmap(), xal_intmap(), xal_intmap()) -> #{string() => list(xal_stranypair())}.
xal_build_mod_sig_map(Sums, Gmap, Umap, Cmap) ->
    case al_truthy(xal_any_imports_p(Sums)) of
        true -> xal_build_mod_sig_map_loop(maps:keys(Gmap), Gmap, Umap, Cmap, #{});
        false -> #{}
    end.

%% Build a set of a unit's own public definition names so imported module signatures never shadow self definitions.
% -spec xal_collect_tbin_set(string(), integer(), integer(), xal_uniqstrset()) -> xal_uniqstrset().
xal_collect_tbin_set(Tbin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Nm, P1} = xal_read_str_at(Tbin, Pos),
            xal_collect_tbin_set(Tbin, al_wrap((P1 + 4)), N, al_put(Acc, Nm, true))
    end.

%% Resolve a unit's candidate symbol references into a deduplicated externs HAMT map.
% -spec xal_collect_externs_map(string(), integer(), integer(), xal_intmap(), xal_intmap(), xal_intmap(), xal_uniqanymap()) -> xal_uniqanymap().
xal_collect_externs_map(Cbin, Pos, N, Gmap, Umap, Cmap, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Sym, Npos} = xal_read_str_at(Cbin, Pos),
            V = maps:get(Sym, Gmap, nil),
            case al_truthy(V) of
                true ->
                    xal_collect_externs_map(
                        Cbin,
                        Npos,
                        N,
                        Gmap,
                        Umap,
                        Cmap,
                        al_put(Acc, Sym, xal_ext_sig_val(Sym, V, Umap, Cmap))
                    );
                false -> xal_collect_externs_map(Cbin, Npos, N, Gmap, Umap, Cmap, Acc)
            end
    end.

%% Add an imported module's exported signatures to a unit's externs map, skipping names defined by the unit itself.
% -spec xal_add_mod_sigs(list(xal_stranypair()), xal_strset(), xal_uniqanymap()) -> xal_uniqanymap().
xal_add_mod_sigs(Ents, SelfSigs, Acc) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> Acc;
        false ->
            E = al_car(Ents),
            K = al_car(E),
            case maps:is_key(K, SelfSigs) of
                true -> xal_add_mod_sigs(al_cdr(Ents), SelfSigs, Acc);
                false -> xal_add_mod_sigs(al_cdr(Ents), SelfSigs, al_put(Acc, K, al_cdr(E)))
            end
    end.

%% Expand all (import <mod>) declarations in a unit into its externs map.
% -spec xal_collect_import_externs(string(), integer(), integer(), #{string() => list(xal_stranypair())}, xal_strset(), xal_uniqanymap()) -> xal_uniqanymap().
xal_collect_import_externs(Ibin, Pos, N, ModSigMap, SelfSigs, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, ImpMod, Npos} = xal_read_str_at(Ibin, Pos),
            Ents = al_map_get_or(ModSigMap, ImpMod, nil),
            xal_collect_import_externs(
                Ibin,
                Npos,
                N,
                ModSigMap,
                SelfSigs,
                xal_add_mod_sigs(Ents, SelfSigs, Acc)
            )
    end.

%% Convert a HAMT map into an association list over the given key list.
% -spec xal_map_to_alist(list(K), #{K => V}, list({K, V})) -> list({K, V}).
xal_map_to_alist(Keys, Mp, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false ->
            Key = al_car(Keys),
            xal_map_to_alist(al_cdr(Keys), Mp, al_cons(al_cons(Key, maps:get(Key, Mp, nil)), Acc))
    end.

%% The compiler itself derives each module's interface (`xa-xao-iface`, run once
%% per distinct source+compiler and cached as an authenticated xif_<key>.xif
%% file). Line protocol: "XIF1" / "T trig..." / "M <meta>" / "S <name> <ar> <stub>".
%% A dependent module receives (xif-meta ..)/(xif-sig ..) items for exactly the
%% sibling names it references; they are part of its object cache key, so a
%% changed interface recompiles precisely the dependents that use it.
%% Find the offset of the next LF byte or end-of-text in an XIF1 interface buffer.
% -spec xal_xif_line_end(string(), integer(), integer()) -> integer().
xal_xif_line_end(Text, Pos, N) ->
    Nl = string_find(Text, "\n", Pos),
    case (Nl < 0) of
        true -> N;
        false -> Nl
    end.

%% Split an XIF1 'T' trigger line on ASCII spaces and unescape each token, failing closed on malformed escapes.
% -spec xal_xif_split_sp(string(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_xif_split_sp(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> case (Start < N) of
            true ->
                U = xal_unesc_slice(S, Start, N),
                case (U =:= nil orelse U =:= []) of
                    true -> {values, nil, "Malformed interface trigger line"};
                    false -> {values, lists:reverse(al_cons(U, Acc)), nil}
                end;
            false -> {values, lists:reverse(Acc), nil}
        end;
        false -> case (al_at(S, I) =:= 32) of
            true -> case (Start < I) of
                true ->
                    U_1 = xal_unesc_slice(S, Start, I),
                    case (U_1 =:= nil orelse U_1 =:= []) of
                        true -> {values, nil, "Malformed interface trigger line"};
                        false -> xal_xif_split_sp(S, al_wrap((I + 1)), N, al_wrap((I + 1)), al_cons(U_1, Acc))
                    end;
                false -> xal_xif_split_sp(S, al_wrap((I + 1)), N, al_wrap((I + 1)), Acc)
            end;
            false -> xal_xif_split_sp(S, al_wrap((I + 1)), N, Start, Acc)
        end
    end.

%% Reverse single-line XIF1 payload escapes (\\, \n, \r) on s[a,b), returning nil on malformed escapes or raw CR/LF.
% -spec xal_xif_unesc_line_loop(string(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_xif_unesc_line_loop(S, I, B, Start, Acc) ->
    case (I >= B) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(S, Start, B), Acc)));
        false -> case ((al_at(S, I) =:= 10) orelse (al_at(S, I) =:= 13)) of
            true -> nil;
            false -> case (not (al_at(S, I) =:= 92)) of
                true -> xal_xif_unesc_line_loop(S, al_wrap((I + 1)), B, Start, Acc);
                false -> case (al_wrap((I + 1)) >= B) of
                    true -> nil;
                    false -> C = al_at(S, al_wrap((I + 1))),
                    Rep = case (C =:= 92) of
                        true -> "\\";
                        false -> case (C =:= 110) of
                            true -> "\n";
                            false -> case (C =:= 114) of
                                true -> "\r";
                                false -> nil
                            end
                        end
                    end,
                    case (Rep =:= nil orelse Rep =:= []) of
                        true -> nil;
                        false ->
                            xal_xif_unesc_line_loop(
                                S,
                                al_wrap((I + 2)),
                                B,
                                al_wrap((I + 2)),
                                [Rep | al_cons(al_sub(S, Start, I), Acc)]
                            )
                    end
                end
            end
        end
    end.

%% Decode an escaped XIF1 'M' or 'S' payload slice, returning nil if framing escapes are malformed.
% -spec xal_xif_unesc_line(string(), integer(), integer()) -> any().
xal_xif_unesc_line(S, A, B) ->
    case (A >= B) of
        true -> nil;
        false -> xal_xif_unesc_line_loop(S, A, B, A, nil)
    end.

%% Check that xs is a proper list of non-empty strings (for validating __xa_mod_meta export/nullary/macro lists).
% -spec xal_xif_str_list_p(any()) -> boolean().
xal_xif_str_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs)) andalso (al_len(al_car(Xs)) > 0)) of
            true -> xal_xif_str_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Check that xs is a proper list of (non-empty-string . non-neg-int) pairs (for validating __xa_mod_meta type lists).
% -spec xal_xif_typ_list_p(any()) -> boolean().
xal_xif_typ_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> E = al_car(Xs),
            case ((is_list(E) andalso E =/= []) andalso
                is_list(al_car(E)) andalso
                (al_len(al_car(E)) > 0) andalso
                is_number(al_cdr(E)) andalso
                (al_cdr(E) >= 0)) of
                true -> xal_xif_typ_list_p(al_cdr(Xs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the parameter list of one Wave-T9C trait method: `(("<param>" <type>) ...)`, never dotted pairs, so a
%% record stays readable by the one reader every tool shares.
% -spec xal_xif_trait_params_p(any()) -> boolean().
xal_xif_trait_params_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> P = al_car(Ps),
            case ((is_list(P) andalso P =/= []) andalso
                al_truthy(xal_xif_proper_list_p(P)) andalso
                (xal_list_len(P) =:= 2) andalso
                is_list(al_car(P)) andalso
                (al_len(al_car(P)) > 0)) of
                true -> xal_xif_trait_params_p(al_cdr(Ps));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the optional contract slot of a trait method: a non-empty proper list of `(requires e ...)` /
%% `(ensures e ...)` / `(decreases e ...)` clauses, mirroring the compiler's `xa-tr-valid-ctrs-p`.
% -spec xal_xif_trait_ctrs_p(any()) -> boolean().
xal_xif_trait_ctrs_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (is_list(Cs) andalso Cs =/= []) of
            true -> C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                al_truthy(xal_xif_proper_list_p(C)) andalso
                is_atom(al_car(C)) andalso
                (not al_null(al_car(C))) andalso
                al_pairp(al_cdr(C)) andalso
                al_truthy(begin
                    H = string:lowercase(al_str(al_car(C))),
                    ((H =:= "requires") orelse (H =:= "ensures") orelse (H =:= "decreases"))
                end)) of
                true -> xal_xif_trait_ctrs_p(al_cdr(Cs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the method list of a __xa_trait_meta record: each entry is
%% `("<Method>" (("<param>" <type>) ...) <ret> ("<eff>" ...) [((requires ...) (ensures ...) ...)] [<default-p>])`
%% with a declared return type; the fifth slot carries the method's contracts to impls in sibling units and the
%% optional Wave-T11 sixth slot marks a method the trait declares a default body for.
% -spec xal_xif_trait_methods_p(any()) -> boolean().
xal_xif_trait_methods_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (is_list(Ms) andalso Ms =/= []) of
            true -> M = al_car(Ms),
            case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xal_xif_proper_list_p(M)) andalso
                al_truthy(xal_xif_trait_method_shape_p(M)) andalso
                is_list(al_nth(0, M)) andalso
                (al_len(al_nth(0, M)) > 0) andalso
                al_truthy(xal_xif_trait_params_p(al_nth(1, M))) andalso
                (not al_null(al_nth(2, M))) andalso
                al_truthy(xal_xif_str_list_p(al_nth(3, M)))) of
                true -> xal_xif_trait_methods_p(al_cdr(Ms));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the slot count and optional tail slots of one trait method entry: 4 bare slots, a 5th carrying the
%% method's contract clauses, or a Wave-T11 6th marking a method the trait declares a default body for (whose
%% contract slot may be empty).
% -spec xal_xif_trait_method_shape_p(any()) -> boolean().
xal_xif_trait_method_shape_p(M) ->
    N = xal_list_len(M),
    case (N =:= 4) of
        true -> true;
        false -> case (N =:= 5) of
            true -> case al_pairp(al_nth(4, M)) of true -> xal_xif_trait_ctrs_p(al_nth(4, M)); false -> nil end;
            false -> case (N =:= 6) of
                true -> case (al_null(al_nth(4, M)) orelse
                    (al_pairp(al_nth(4, M)) andalso al_truthy(xal_xif_trait_ctrs_p(al_nth(4, M))))) of
                    true ->
                        (al_null(al_nth(5, M)) orelse (al_nth(5, M) =:= true));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Check the optional Wave-T11 supertrait slot of a __xa_trait_meta record: a proper list of non-empty lowercased
%% trait names, so `(trait (Ord a) :super (Eq a) ...)` publishes the supertraits an impl of `Ord` also owes.
% -spec xal_xif_trait_supers_p(any()) -> boolean().
xal_xif_trait_supers_p(Ss) ->
    case (Ss =:= nil orelse Ss =:= []) of
        true -> true;
        false -> case (is_list(Ss) andalso Ss =/= []) of
            true -> case (is_list(al_car(Ss)) andalso (al_len(al_car(Ss)) > 0)) of
                true -> xal_xif_trait_supers_p(al_cdr(Ss));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the optional Wave-T11 constraint slot of a __xa_impl_meta record: a proper list of
%% `("<tparam>" "<trait>" ...)` entries, the obligations a parameterized `(impl ((a Ord)) (Ord (list a)) ...)`
%% places on its type arguments.
% -spec xal_xif_impl_constraints_p(any()) -> boolean().
xal_xif_impl_constraints_p(Cs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> true;
        false -> case (is_list(Cs) andalso Cs =/= []) of
            true -> C = al_car(Cs),
            case ((is_list(C) andalso C =/= []) andalso
                al_truthy(xal_xif_proper_list_p(C)) andalso
                (xal_list_len(C) >= 2) andalso
                al_truthy(xal_xif_str_list_p(C))) of
                true -> xal_xif_impl_constraints_p(al_cdr(Cs));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Check the method list of a __xa_impl_meta record: each entry is `("<method>" "<mangled>")`, pairing a trait
%% method with the impl helper name the shared mangling contract gives it.
% -spec xal_xif_impl_methods_p(any()) -> boolean().
xal_xif_impl_methods_p(Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> true;
        false -> case (is_list(Ms) andalso Ms =/= []) of
            true -> M = al_car(Ms),
            case ((is_list(M) andalso M =/= []) andalso
                al_truthy(xal_xif_proper_list_p(M)) andalso
                (xal_list_len(M) =:= 2) andalso
                is_list(al_nth(0, M)) andalso
                (al_len(al_nth(0, M)) > 0) andalso
                is_list(al_nth(1, M)) andalso
                (al_len(al_nth(1, M)) > 0)) of
                true -> xal_xif_impl_methods_p(al_cdr(Ms));
                false -> nil
            end;
            false -> nil
        end
    end.

%% Validate that an unescaped XIF1 'M' payload parses as one well-formed __xa_struct_meta, __xa_data_meta, __xa_data_base, __xa_type_meta, __xa_mod_meta,
%% Wave-T9C trait/impl, or Wave-T14 __xa_tgen_meta (`xal-tgen-valid-p`) / __xa_tgen_none / __xa_tgen_retry form.
%% A __xa_type_meta record must carry its type-parameter list (effect parameters included, as "!e") in slot
%% 3 with exactly `arity` entries, so a record with tparams and target swapped is rejected here rather than
%% reaching the compiler's own interface validation.
% -spec xal_xif_valid_meta_p(string()) -> boolean().
xal_xif_valid_meta_p(M) ->
    R = al_try_parse_lisp(M),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            Fs = al_at(R, 1),
            case (is_list(Fs) andalso Fs =/= []) of
                true ->
                    case al_null(al_cdr(Fs)) of
                        true ->
                            begin
                                F = al_car(Fs),
                                case (is_list(F) andalso F =/= []) of
                                    true ->
                                        case al_truthy(xal_xif_proper_list_p(F)) of
                                            true ->
                                                case is_atom(al_car(F)) of
                                                    true ->
                                                        begin
                                                            H = string:lowercase(al_str(al_car(F))),
                                                            case (H =:= "__xa_struct_meta") of
                                                                true -> case (xal_list_len(F) >= 4) of
                                                                    true ->
                                                                        case is_list(al_nth(1, F)) of
                                                                            true ->
                                                                                case (al_len(al_nth(1, F)) > 0) of
                                                                                    true ->
                                                                                        case is_number(al_nth(2, F)) of
                                                                                            true ->
                                                                                                case (not is_float(al_nth(2, F))) of
                                                                                                    true ->
                                                                                                        case (al_nth(2, F) >= 0) of true -> xal_xif_proper_list_p(al_nth(3, F)); false -> nil end;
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
                                                                false -> case (H =:= "__xa_data_meta") of
                                                                    true -> case (xal_list_len(F) >= 4) of
                                                                        true ->
                                                                            case is_list(al_nth(1, F)) of
                                                                                true ->
                                                                                    case (al_len(al_nth(1, F)) > 0) of
                                                                                        true ->
                                                                                            case is_number(al_nth(2, F)) of
                                                                                                true ->
                                                                                                    case (not is_float(al_nth(2, F))) of
                                                                                                        true ->
                                                                                                            xal_xif_proper_list_p(al_nth(3, F));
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
                                                                    false -> case (H =:= "__xa_data_base") of
                                                                        true -> ((xal_list_len(F) =:= 3) andalso
                                                                            is_list(al_nth(1, F)) andalso
                                                                            (al_len(al_nth(1, F)) > 0) andalso
                                                                            is_number(al_nth(2, F)) andalso
                                                                            (not is_float(al_nth(2, F))) andalso
                                                                            (al_nth(2, F) >= 1000) andalso
                                                                            (al_nth(2, F) < 6401000) andalso
                                                                            (al_mod(al_wrap((al_nth(2, F) - 1000)), 64) =:= 0));
                                                                        false -> case (H =:= "__xa_type_meta") of
                                                                            true -> case ((xal_list_len(F) =:= 5) orelse
                                                                                ((xal_list_len(F) =:= 6) andalso
                                                                                    ((al_nth(5, F) =:= true) orelse al_truthy(xal_xif_ref_mark_p(al_nth(5, F)))))) of
                                                                                true ->
                                                                                    case is_list(al_nth(1, F)) of
                                                                                        true ->
                                                                                            case (al_len(al_nth(1, F)) > 0) of
                                                                                                true ->
                                                                                                    case is_number(al_nth(2, F)) of
                                                                                                        true ->
                                                                                                            case (not is_float(al_nth(2, F))) of
                                                                                                                true ->
                                                                                                                    case (al_nth(2, F) >= 0) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xal_xif_str_list_p(al_nth(3, F))) of
                                                                                                                                true ->
                                                                                                                                    (xal_list_len(al_nth(3, F)) =:= al_nth(2, F));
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
                                                                            false -> case (H =:= "__xa_trait_meta") of
                                                                                true -> case (xal_list_len(F) >= 5) of
                                                                                    true ->
                                                                                        case (xal_list_len(F) =< 6) of
                                                                                            true ->
                                                                                                case is_list(al_nth(1, F)) of
                                                                                                    true ->
                                                                                                        case (al_len(al_nth(1, F)) > 0) of
                                                                                                            true ->
                                                                                                                case is_list(al_nth(2, F)) of
                                                                                                                    true ->
                                                                                                                        case (al_len(al_nth(2, F)) > 0) of
                                                                                                                            true ->
                                                                                                                                case is_list(al_nth(3, F)) of
                                                                                                                                    true ->
                                                                                                                                        case (al_len(al_nth(3, F)) > 0) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xal_xif_proper_list_p(al_nth(4, F))) of
                                                                                                                                                    true ->
                                                                                                                                                        case al_pairp(al_nth(4, F)) of
                                                                                                                                                            true ->
                                                                                                                                                                case al_truthy(xal_xif_trait_methods_p(al_nth(4, F))) of
                                                                                                                                                                    true ->
                                                                                                                                                                        case (xal_list_len(F) =:= 5) of
                                                                                                                                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                                                                                                            _ ->
                                                                                                                                                                                case al_truthy(xal_xif_proper_list_p(al_nth(5, F))) of
                                                                                                                                                                                    true ->
                                                                                                                                                                                        xal_xif_trait_supers_p(al_nth(5, F));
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
                                                                                false -> case (H =:= "__xa_impl_meta") of
                                                                                    true -> case (xal_list_len(F) >= 4) of
                                                                                        true ->
                                                                                            case (xal_list_len(F) =< 5) of
                                                                                                true ->
                                                                                                    case is_list(al_nth(1, F)) of
                                                                                                        true ->
                                                                                                            case (al_len(al_nth(1, F)) > 0) of
                                                                                                                true ->
                                                                                                                    case is_list(al_nth(2, F)) of
                                                                                                                        true ->
                                                                                                                            case (al_len(al_nth(2, F)) > 0) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xal_xif_proper_list_p(al_nth(3, F))) of
                                                                                                                                        true ->
                                                                                                                                            case al_pairp(al_nth(3, F)) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xal_xif_impl_methods_p(al_nth(3, F))) of
                                                                                                                                                        true ->
                                                                                                                                                            case (xal_list_len(F) =:= 4) of
                                                                                                                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                                                                                _ ->
                                                                                                                                                                    case al_truthy(xal_xif_proper_list_p(al_nth(4, F))) of
                                                                                                                                                                        true ->
                                                                                                                                                                            xal_xif_impl_constraints_p(al_nth(4, F));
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
                                                                                    false -> case (H =:= "__xa_tgen_meta") of
                                                                                        true -> case al_truthy(string_eq_at(M, 0, "(__xa_tgen_meta ")) of
                                                                                            true ->
                                                                                                xal_tgen_valid_p(F);
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case (H =:= "__xa_tgen_retry") of
                                                                                            true -> ((M =:= "(__xa_tgen_retry)") andalso (xal_list_len(F) =:= 1));
                                                                                            false -> case (H =:= "__xa_tgen_none") of
                                                                                                true -> case al_truthy(string_eq_at(M, 0, "(__xa_tgen_none ")) of
                                                                                                    true ->
                                                                                                        case (xal_list_len(F) =:= 3) of
                                                                                                            true ->
                                                                                                                case al_truthy(xal_tgen_name_p(al_nth(1, F))) of
                                                                                                                    true ->
                                                                                                                        (is_list(al_nth(2, F)) andalso (al_len(al_nth(2, F)) > 0));
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                                false -> case (H =:= "__xa_xif_feat") of
                                                                                                    true -> case al_truthy(xal_t18_feat_marker_p(M)) of true -> (xal_list_len(F) =:= 2); false -> nil end;
                                                                                                    false -> case (H =:= "__xa_mod_meta") of
                                                                                                        true -> case (xal_list_len(F) =:= 6) of
                                                                                                            true ->
                                                                                                                case is_list(al_nth(1, F)) of
                                                                                                                    true ->
                                                                                                                        case (al_len(al_nth(1, F)) > 0) of
                                                                                                                            true ->
                                                                                                                                case al_truthy(xal_xif_str_list_p(al_nth(2, F))) of
                                                                                                                                    true ->
                                                                                                                                        case al_truthy(xal_xif_typ_list_p(al_nth(3, F))) of
                                                                                                                                            true ->
                                                                                                                                                case al_truthy(xal_xif_str_list_p(al_nth(4, F))) of
                                                                                                                                                    true ->
                                                                                                                                                        xal_xif_str_list_p(al_nth(5, F));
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
                                                                                                        false -> case al_truthy(xal_t15_member_p(H, ["__xa_trait_meta2", "__xa_impl_meta2", "__xa_xif_feat", "__xa_newtype_meta"])) of
                                                                                                            true -> xal_xif_valid_meta2_p(H, M, F);
                                                                                                            false -> case al_truthy(xal_xu_head_p(H)) of
                                                                                                                true -> xal_xu_valid_p(H, M, F);
                                                                                                                false -> case (H =:= "abi-entry") of
                                                                                                                    true -> xa_xao_abi_entry_form_ok_p(F);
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
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Check that xs is a proper list of non-nil symbols (generic/effect-polymorphic def header params).
% -spec xal_xif_sym_list_p(any()) -> boolean().
xal_xif_sym_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_atom(al_car(Xs)) andalso (not al_null(al_car(Xs)))) of
            true -> xal_xif_sym_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Check one def header type-parameter entry: a bare `a`/`!e` symbol, a `(a Trait ...)` constraint, or a constraint with list effect args like `(Store a (!io !fs))`.
% -spec xal_xif_hdr_tparam_p(any()) -> boolean().
xal_xif_hdr_tparam_p(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (is_list(X) andalso X =/= []) of
                true ->
                    case al_truthy(xal_xif_proper_list_p(X)) of
                        true ->
                            case al_pairp(al_cdr(X)) of
                                true ->
                                    case is_atom(al_car(X)) of
                                        true ->
                                            case (not al_null(al_car(X))) of true -> xal_t18_hdr_entry_args_p(al_cdr(X)); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Check a def header's type-parameter list, accepting trait-constrained entries and Wave-T15/T18 `:where` tails beside plain tparams.
% -spec xal_xif_hdr_tparam_list_p(any()) -> boolean().
xal_xif_hdr_tparam_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            is_atom(al_car(Xs)) andalso
            (not al_null(al_car(Xs))) andalso
            (string:lowercase(al_str(al_car(Xs))) =:= ":where")) of
            true -> xal_t15_where_p(al_cdr(Xs));
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso al_truthy(xal_xif_hdr_tparam_p(al_car(Xs)))) of
                true -> xal_xif_hdr_tparam_list_p(al_cdr(Xs));
                false -> nil
            end
        end
    end.

%% True for a refinement binder symbol, exactly as the compiler's `xa-ref-binder-sym-p`: not nil, `t`, `_`, a keyword,
%% a `!` effect token or a module-qualified `a/b` name (the reserved `__xa_` space is rejected by the clean check).
% local
% -spec xal_xif_binder_p(any()) -> boolean().
xal_xif_binder_p(B) ->
    case is_atom(B) of
        true ->
            case (not (B =:= nil orelse B =:= [])) of
                true ->
                    case (not (B =:= true)) of
                        true ->
                            begin
                                S = string:lowercase(al_str(B)),
                                ((al_len(S) > 0) andalso
                                    (not (al_at(S, 0) =:= 58)) andalso
                                    (not (al_at(S, 0) =:= 33)) andalso
                                    (not (S =:= "t")) andalso
                                    (not (S =:= "nil")) andalso
                                    (not (S =:= "_")) andalso
                                    (string_find(S, "/", 0) < 0))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when every element of `ps` is a call-shaped predicate `(head ...)` with a symbol head.
% local
% -spec xal_xif_preds_p(any()) -> boolean().
xal_xif_preds_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case ((is_list(Ps) andalso Ps =/= []) andalso
            al_pairp(al_car(Ps)) andalso
            is_atom(al_car(al_car(Ps))) andalso
            (not al_null(al_car(al_car(Ps))))) of
            true -> xal_xif_preds_p(al_cdr(Ps));
            false -> nil
        end
    end.

%% True when every chain level is `(binder pred ...)` with at least one predicate.
% local
% -spec xal_xif_levels_p(any()) -> boolean().
xal_xif_levels_p(Lvs) ->
    case (Lvs =:= nil orelse Lvs =:= []) of
        true -> true;
        false -> case ((is_list(Lvs) andalso Lvs =/= []) andalso
            al_pairp(al_car(Lvs)) andalso
            al_truthy(xal_xif_binder_p(al_car(al_car(Lvs)))) andalso
            al_pairp(al_cdr(al_car(Lvs))) andalso
            al_truthy(xal_xif_preds_p(al_cdr(al_car(Lvs))))) of
            true -> xal_xif_levels_p(al_cdr(Lvs));
            false -> nil
        end
    end.

%% Head of a container type node of a `(ctr T)` mark (`list`, `vec`, `vector`, `pvec`, `map`), or "".
% local
% -spec xal_xif_ctr_head(any()) -> string().
xal_xif_ctr_head(X) ->
    case ((is_list(X) andalso X =/= []) andalso is_atom(al_car(X)) andalso (not al_null(al_car(X)))) of
        true ->
            H = string:lowercase(al_str(al_car(X))),
            N = xal_list_len(X),
            case ((N =:= 2) andalso
                ((H =:= "list") orelse (H =:= "vec") orelse (H =:= "vector") orelse (H =:= "pvec"))) of
                true -> H;
                false -> case ((N =:= 3) andalso
                    ((H =:= "vec") orelse (H =:= "vector")) andalso
                    (is_atom(al_nth(2, X)) orelse (is_number(al_nth(2, X)) andalso (not is_float(al_nth(2, X)))))) of
                    true -> H;
                    false -> case ((N =:= 3) andalso (H =:= "map")) of
                        true -> H;
                        false -> ""
                    end
                end
            end;
        false -> ""
    end.

%% True for a record type node `(record item ...)`.
% local
% -spec xal_xif_rec_p(any()) -> boolean().
xal_xif_rec_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (string:lowercase(al_str(al_car(X))) =:= "record")).

%% True for a nullable type node `(? T)`.
% local
% -spec xal_xif_opt_p(any()) -> boolean().
xal_xif_opt_p(X) ->
    ((is_list(X) andalso X =/= []) andalso
        is_atom(al_car(X)) andalso
        (al_str(al_car(X)) =:= "?") andalso
        (xal_list_len(X) =:= 2)).

%% True for the top of a `(ctr T)` mark: a container, a nullable container or alias name `(? Name)`, or a record.
% local
% -spec xal_xif_ctr_top_p(any()) -> boolean().
xal_xif_ctr_top_p(X) ->
    T0 = case al_truthy(xal_xif_opt_p(X)) of
        true -> al_nth(1, X);
        false -> X
    end,
    case xal_xif_rec_p(T0) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (not (xal_xif_ctr_head(T0) =:= "")) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case al_truthy(xal_xif_opt_p(X)) of
                        true ->
                            (is_atom(T0) andalso (not (T0 =:= nil orelse T0 =:= [])) andalso (not (T0 =:= true)));
                        false -> nil
                    end
            end
    end.

%% Field types of a record's items `(:k T)` / `(:k :opt T)` pushed onto `stk`; `&open` and its row stay out.
% local
% -spec xal_xif_rec_items(any(), list()) -> list().
xal_xif_rec_items(Items, Stk) ->
    case (not (is_list(Items) andalso Items =/= [])) of
        true -> Stk;
        false -> case (al_pairp(al_car(Items)) andalso (xal_list_len(al_car(Items)) >= 2)) of
            true -> xal_xif_rec_items(al_cdr(Items), al_cons(al_car(lists:reverse(al_car(Items))), Stk));
            false -> xal_xif_rec_items(al_cdr(Items), Stk)
        end
    end.

%% Validates every type node of a `(ctr T)` mark: names, length indices, containers, `(? T)`, record forms, and
%% inline refinement specs `(Base binder pred ...)` with a valid binder and call-shaped predicates.
% local
% -spec xal_xif_ctr_types_p(list(), integer()) -> boolean().
xal_xif_ctr_types_p(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > 4096) of
            true -> nil;
            false -> case (is_atom(al_car(Stk)) orelse (is_number(al_car(Stk)) andalso (not is_float(al_car(Stk))))) of
                true -> xal_xif_ctr_types_p(al_cdr(Stk), al_wrap((N + 1)));
                false -> case (not (al_pairp(al_car(Stk)) andalso al_truthy(xal_xif_proper_list_p(al_car(Stk))))) of
                    true -> nil;
                    false -> case (not (xal_xif_ctr_head(al_car(Stk)) =:= "")) of
                        true -> xal_xif_ctr_types_p((al_cdr(al_car(Stk)) ++ al_cdr(Stk)), al_wrap((N + 1)));
                        false -> case al_truthy(xal_xif_opt_p(al_car(Stk))) of
                            true -> xal_xif_ctr_types_p(al_cons(al_nth(1, al_car(Stk)), al_cdr(Stk)), al_wrap((N + 1)));
                            false -> case al_truthy(xal_xif_rec_p(al_car(Stk))) of
                                true -> xal_xif_ctr_types_p(xal_xif_rec_items(al_cdr(al_car(Stk)), al_cdr(Stk)), al_wrap((N + 1)));
                                false -> case ((xal_list_len(al_car(Stk)) >= 3) andalso
                                    is_atom(al_car(al_car(Stk))) andalso
                                    al_truthy(xal_xif_binder_p(al_nth(1, al_car(Stk)))) andalso
                                    al_truthy(xal_xif_preds_p(al_cdr(al_cdr(al_car(Stk)))))) of
                                    true -> xal_xif_ctr_types_p(al_cdr(Stk), al_wrap((N + 1)));
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Strict check of slot 5 of a `__xa_type_meta` record: `(refine (binder pred ...) ...)`, the base-first chain
%% levels of a refined alias, or `(ctr T)`, the raw container, nullable container or record target of an alias that
%% carries a refinement inside.
% local
% -spec xal_xif_ref_mark_p(any()) -> boolean().
xal_xif_ref_mark_p(M) ->
    case (is_list(M) andalso M =/= []) of
        true ->
            case al_truthy(xal_xif_proper_list_p(M)) of
                true ->
                    case is_atom(al_car(M)) of
                        true ->
                            case al_pairp(al_cdr(M)) of
                                true ->
                                    case al_truthy(xal_t21a_clean_p([M], 0)) of
                                        true ->
                                            begin
                                                H = string:lowercase(al_str(al_car(M))),
                                                case (H =:= "refine") of
                                                    true -> xal_xif_levels_p(al_cdr(M));
                                                    false -> case (H =:= "ctr") of
                                                        true -> case al_null(al_cdr(al_cdr(M))) of
                                                            true ->
                                                                case al_truthy(xal_xif_ctr_top_p(al_nth(1, M))) of
                                                                    true ->
                                                                        xal_xif_ctr_types_p([al_nth(1, M)], 0);
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> nil
                                                    end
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
    end.

%% Check that xs is a proper nil-terminated list (rejecting dotted tails on XIF1 stubs).
% -spec xal_xif_proper_list_p(any()) -> boolean().
xal_xif_proper_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (is_list(Xs) andalso Xs =/= []) of
            true -> xal_xif_proper_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Count bound parameters in an XIF1 stub parameter list, excluding the `&rest` variadic marker.
% -spec xal_xif_param_count(any(), integer()) -> integer().
xal_xif_param_count(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Acc;
        false -> case (is_atom(al_car(Ps)) andalso
            (not al_null(al_car(Ps))) andalso
            (string:lowercase(al_str(al_car(Ps))) =:= "&rest")) of
            true -> xal_xif_param_count(al_cdr(Ps), Acc);
            false -> xal_xif_param_count(al_cdr(Ps), al_wrap((Acc + 1)))
        end
    end.

%% Validate that an unescaped XIF1 'S' stub parses as one plain or generic/effect-poly def/defun matching the declared name, with optional expected arity (`< 0` skips arity match).
% -spec xal_xif_valid_stub_ar_p(string(), integer(), string()) -> boolean().
xal_xif_valid_stub_ar_p(Name, Ar, Stub) ->
    R = al_try_parse_lisp(Stub),
    case (not (al_at(R, 0) =:= ok)) of
        true -> nil;
        false ->
            Fs = al_at(R, 1),
            case (is_list(Fs) andalso Fs =/= []) of
                true ->
                    case al_null(al_cdr(Fs)) of
                        true ->
                            begin
                                F = al_car(Fs),
                                case (is_list(F) andalso F =/= []) of
                                    true ->
                                        case al_truthy(xal_xif_proper_list_p(F)) of
                                            true ->
                                                case is_atom(al_car(F)) of
                                                    true ->
                                                        case al_truthy(begin
                                                            H = string:lowercase(al_str(al_car(F))),
                                                            ((H =:= "def") orelse (H =:= "defun"))
                                                        end) of
                                                            true ->
                                                                case al_pairp(al_cdr(F)) of
                                                                    true ->
                                                                        case al_pairp(al_cdr(al_cdr(F))) of
                                                                            true ->
                                                                                case al_pairp(al_cdr(al_cdr(al_cdr(F)))) of
                                                                                    true ->
                                                                                        case al_truthy(xal_xif_proper_list_p(al_nth(2, F))) of
                                                                                            true ->
                                                                                                case al_truthy(xal_xif_records_ok_p(xal_xif_stub_param_types(al_nth(2, F), [al_cdr(al_cdr(al_cdr(F)))]), 0)) of
                                                                                                    true ->
                                                                                                        case ((Ar < 0) orelse (xal_xif_param_count(al_nth(2, F), 0) =:= Ar)) of
                                                                                                            true ->
                                                                                                                begin
                                                                                                                    Hdr = al_nth(1, F),
                                                                                                                    case (is_atom(Hdr) andalso (not (Hdr =:= nil orelse Hdr =:= []))) of
                                                                                                                        true -> (string:lowercase(al_str(Hdr)) =:= string:lowercase(Name));
                                                                                                                        false -> case ((is_list(Hdr) andalso Hdr =/= []) andalso
                                                                                                                            is_atom(al_car(Hdr)) andalso
                                                                                                                            (not al_null(al_car(Hdr))) andalso
                                                                                                                            al_pairp(al_cdr(Hdr)) andalso
                                                                                                                            al_truthy(xal_xif_hdr_tparam_list_p(al_cdr(Hdr)))) of
                                                                                                                            true -> (string:lowercase(al_str(al_car(Hdr))) =:= string:lowercase(Name));
                                                                                                                            false -> nil
                                                                                                                        end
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
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Wave-T15: every `(record ...)` / `(!record ...)` form inside a stub's parameter list and return spec must follow
%% the record grammar (keyword keys, `(:k T)` or `(:k :opt T)`, no duplicate key, `&open [r]` last), so a hand-edited
%% `(record (:k))` is rejected rather than accepted as a well-formed list. Explicit stack; bounded node count.
% -spec xal_xif_records_ok_p(any(), integer()) -> boolean().
xal_xif_records_ok_p(Stk, N) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (N > 100000) of
            true -> nil;
            false -> case (not al_pairp(al_car(Stk))) of
                true -> xal_xif_records_ok_p(al_cdr(Stk), al_wrap((N + 1)));
                false -> case al_truthy(xal_xif_rec_head_p(al_car(al_car(Stk)))) of
                    true -> case al_truthy(xal_xif_rec_items_ok_p(al_cdr(al_car(Stk)), nil)) of
                        true ->
                            case al_truthy(xal_t21_rec_fields_ok_p(al_cdr(al_car(Stk)))) of
                                true ->
                                    xal_xif_records_ok_p(xal_xif_rec_push_types(al_cdr(al_car(Stk)), al_cdr(Stk)), al_wrap((N + 1)));
                                false -> nil
                            end;
                        false -> nil
                    end;
                    false -> case al_truthy(xal_t18_dyn_head_p(al_car(al_car(Stk)))) of
                        true -> case al_truthy(xal_t18_dyn_type_p(al_car(Stk))) of
                            true ->
                                xal_xif_records_ok_p(xal_t18_dyn_push_types(al_car(Stk), al_cdr(Stk)), al_wrap((N + 1)));
                            false -> nil
                        end;
                        false -> case al_truthy(xal_t21_vec_form_p(al_car(Stk))) of
                            true -> case al_truthy(xal_t21_vec_type_ok_p(al_car(Stk))) of
                                true ->
                                    xal_xif_records_ok_p(xal_t21_vec_push_types(al_car(Stk), al_cdr(Stk)), al_wrap((N + 1)));
                                false -> nil
                            end;
                            false -> xal_xif_records_ok_p(xal_xif_push_elems(al_car(Stk), al_cdr(Stk)), al_wrap((N + 1)))
                        end
                    end
                end
            end
        end
    end.

%% Pushes every element of list `xs` (and an improper tail atom) onto the walk stack `rem`.
xal_xif_push_elems(Xs, Rem) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Rem;
        false -> case (not (is_list(Xs) andalso Xs =/= [])) of
            true -> al_cons(Xs, Rem);
            false -> xal_xif_push_elems(al_cdr(Xs), al_cons(al_car(Xs), Rem))
        end
    end.

%% Type positions of a stub: each typed parameter's annotation (never a binder name, so a parameter called `record`
%% is not read as a type), pushed in front of `acc` (the return spec and capability tail).
xal_xif_stub_param_types(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ps)) andalso al_pairp(al_cdr(al_car(Ps)))) of
            true -> xal_xif_stub_param_types(al_cdr(Ps), al_cons(al_cdr(al_car(Ps)), Acc));
            false -> xal_xif_stub_param_types(al_cdr(Ps), Acc)
        end
    end.

%% True for the `record` / `!record` type heads.
% -spec xal_xif_rec_head_p(any()) -> boolean().
xal_xif_rec_head_p(H) ->
    (is_atom(H) andalso
        (not (H =:= nil orelse H =:= [])) andalso
        ((string:lowercase(al_str(H)) =:= "record") orelse (string:lowercase(al_str(H)) =:= "!record"))).

%% True for a keyword record key symbol (`:k`, at least one byte after the colon).
% -spec xal_xif_rec_kw_p(any()) -> boolean().
xal_xif_rec_kw_p(K) ->
    (is_atom(K) andalso
        (not (K =:= nil orelse K =:= [])) andalso
        (al_len(al_str(K)) >= 2) andalso
        (al_at(al_str(K), 0) =:= 58)).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

