% [Alien pure view (erlang) | 180 fns, 0 structs | 10 effectful]
-module(alien_mod).
-export([xa_air_lean_code_loop/5, xa_air_lean_concat_rev/2, xa_air_lean_label_sets/3, xa_air_lean_str_ops/2, xa_air_lean_seed_ext/4, xa_dump_air_lean_core/2, xa_dump_air_lean_to/2, xa_dump_air_lean_o2_to/2, xa_air_compile_fns_tgt_loop/7, xa_air_compile_fns_loop/6, xa_air_par_compile_chunk_loop/10, xa_air_par_compile_chunk/1, xa_air_rr_deal_loop/4, xa_air_rr_build_chunks_loop/11, xa_air_split_chunks_rr/9, xa_air_strip_cmod_worker/2, xa_air_par_compile_fns/7, xa_air_par_rt_compile_one/8, xa_air_par_rt_lower_compile_loop/12, xa_air_par_rt_lower_compile_chunk/1, xa_air_rr_unchunk_loop/5, xa_air_rr_chunk_vecs_loop/3, xa_comp_tmpl_skip_to_sp/3, xa_comp_tmpl_words/4, xa_comp_tmpl_run_tail/5, xa_comp_tmpl_run_direct/6, xa_comp_tmpl_pieces/5, xa_comp_tmpl_shard/6, xa_comp_tmpl_index_loop/7, xa_comp_tmpl_index/1, xa_comp_tmpl_index_fast/2, xa_comp_tmpl_materialize_pieces/2, xa_comp_tmpl_defs/8, xa_comp_tmpl_code/9, xa_comp_tmpl_link_fast/7, xa_comp_rt_reg_entry_key_names/2, xa_comp_rt_reg_alias_keys/2, xa_comp_rt_full_fast_loop/4, xa_comp_rt_full_fast/0, xa_comp_rt_tmpl_starts/4, xa_comp_rt_tmpl_chunk_loop/9, xa_comp_rt_par_tmpl_chunk/1, xa_comp_rt_live_data_select/1, xa_comp_rt_build_tmpl_tasks/9, xa_air_par_lower_compile_rt/10, xa_air_par_vhl_list/4, xa_air_split_chunks_loop/13, xa_air_par_lower_chunk/1, xa_air_merge_lower_chunks/4, xa_air_top_fn_p/3, xa_air_split_top_fn/5, xa_air_split_top_defs/4, xa_air_compile_top_irs/6, xa_air_stream_irs/2, xa_air_merge_chunk_cmod/2, xa_air_append_chunk_code/3, xa_compile_air_a64_to_elf_full_prof/8, xa_compile_air_a64_to_elf_full/5, xa_compile_air_a64_to_elf_o0/1, xa_compile_air_a64_to_elf_packed/1, xa_compile_air_a64_to_elf_eval/1, xa_compile_air_a64_to_elf_o2/1, xa_compile_air_a64_to_elf/1, xa_air_m4b_data_tstr/3, xa_air_m4b_data_bclos/3, xa_air_m4b_data_z/3, xa_air_m4b_rt_shani_needed_p/1, xa_air_m4b_rt_data_scalars/1, xa_air_m4b_rt_data_cstrs/1, xa_rt_detect_avx512_onto/1, xa_rt_detect_calls_onto/2, xa_rt_detect_defs_onto/2, xa_rt_detect_sse41_onto/1, xa_rt_x64_detect_sse41_onto/1, xa_air_m4b_rt_jsym_strs/3, xa_air_m4b_rt_jsym_ents/3, xa_air_m4b_rt_symtab_onto/2, xa_asm_lbl/2, xa_air_m4b_collect_data_lbls/2, xa_air_m4b_collect_codeacc_lbls/2, xa_air_m4b_collect_udata_lbls/2, xa_air_m4b_rt_data_opts_tbl/3, xa_air_m4b_rt_data_opts/2, xa_air_m4b_rt_data_shaken_tbl/4, xa_air_m4b_rt_data_shaken/3, xa_air_m4b_rt_data_pal/0, xa_air_m4b_rt_data_pal_for/1, xa_m4b_data_objs_from_parts/4, xa_m4b_ir_top_labels/4, xa_m4b_sha256_hex/1, xa_m4b_jtbls_to_map/2, xa_m4b_fmt_user_mir_irs/6, xa_m4b_build_rt_air_v1/1, xa_m4b_apply_zero_stub_lbls/2, xa_m4b_verify_grounding/1]).

%% Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
%% the reversed list of per-function instruction chunks.
xa_air_lean_code_loop(Funcs, FnLblMap, DataMap, Cmod, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> Acc;
        false ->
            Afn = al_car(Funcs),
            Res = xa_be_x64_compile_fn_opts(Afn, FnLblMap, DataMap, Cmod, nil, true),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    NewCmod = al_nth(1, Payload),
                    Opt = xa_peephole_for_mod(al_nth(0, Payload), NewCmod),
                    xa_air_lean_code_loop(al_cdr(Funcs), FnLblMap, DataMap, NewCmod, al_cons(xa_norm_insts(Opt), Acc))
            end
    end.

%% Concatenate reversed per-function chunks into one forward instruction stream.
xa_air_lean_concat_rev(Chunks, Acc) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> Acc;
        false -> xa_air_lean_concat_rev(al_cdr(Chunks), xa_append_fast(al_car(Chunks), Acc))
    end.

%% Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
%% `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
xa_air_lean_label_sets(Insts, Refs, Defs) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> al_cons(Refs, Defs);
        false ->
            Ins = al_car(Insts),
            case ((al_car(Ins) =:= 0) andalso is_list(al_nth(1, Ins))) of
                true -> xa_air_lean_label_sets(al_cdr(Insts), Refs, xa_sb_put(al_nth(1, Ins), true, Defs));
                false -> xa_air_lean_label_sets(al_cdr(Insts), xa_air_lean_str_ops(al_cdr(Ins), Refs), Defs)
            end
    end.

%% Add the string operands of one instruction to the reference set.
xa_air_lean_str_ops(Ops, Refs) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Refs;
        false -> case is_list(al_car(Ops)) of
            true -> xa_air_lean_str_ops(al_cdr(Ops), xa_sb_put(al_car(Ops), true, Refs));
            false -> xa_air_lean_str_ops(al_cdr(Ops), Refs)
        end
    end.

%% Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
%% stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
xa_air_lean_seed_ext(Names, Defs, Va, Tbl) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Tbl;
        false -> case al_truthy(xa_sb_has_p(al_car(Names), Defs)) of
            true -> xa_air_lean_seed_ext(al_cdr(Names), Defs, Va, Tbl);
            false -> xa_air_lean_seed_ext(al_cdr(Names), Defs, al_wrap((Va + 16)), xa_lbl_put(al_car(Names), Va, Tbl))
        end
    end.

%% Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
%% ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
%% any opcode the model does not cover).
% !caps: (!jit !io !try)
xa_dump_air_lean_core(Forms, O2) ->
    Cmod0 = xa_air_prep_cmod_opts(Forms, "all", true, nil, true, O2, nil, nil, true),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["module", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    DataMap = xa_air_build_data_map_loop(xa_air_mod_data(Hmod), #{}),
    Lmod = xa_air_opt_compile_hmod(nil, Hmod),
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0),
    Code = xa_air_lean_concat_rev(xa_air_lean_code_loop(Lfuncs, FnLblMap, DataMap, Cmod0b, nil), nil),
    Sets = xa_air_lean_label_sets(Code, #{}, #{}),
    Seed = xa_air_lean_seed_ext(maps:keys(al_car(Sets)), al_cdr(Sets), 71303168, nil),
    Rel = xa_relax_code_chunk(Code, xa_elf_code_off(), 4194304, Seed),
    Tbl = al_nth(1, Rel),
    _Th1 = nil,
    _Th2 = xa_lean_collect_ir_raw(al_nth(2, Rel), xa_elf_code_off(), 4194304, Tbl, _Th1),
    _Th3 = lists:reverse(_Th2),
    xa_lean_format_live_ir(_Th3).

%% Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_lean_to(Forms, OutPath) ->
    Src = xa_dump_air_lean_core(Forms, nil),
    _ = write_file(OutPath, Src),
    "OK".

%% Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`.
% !caps: (!fs-rw !jit !io !try)
xa_dump_air_lean_o2_to(Forms, OutPath) ->
    Src = xa_dump_air_lean_core(Forms, true),
    _ = write_file(OutPath, Src),
    "OK".

%% Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`.
% local
xa_air_compile_fns_tgt_facts_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Sst, Target, NogcFns, NhrCtx) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Cmod, Sst);
        false ->
            Afn = al_car(Funcs),
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                Afn,
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                (not al_null(xa_cmod_sandbox_p(Cmod))),
                Target,
                nil,
                NogcFns,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewCmod = al_nth(1, Payload),
                    Opt = xa_peephole_for_mod(IrList, NewCmod),
                    Nsst = xa_stream_add_fn_ir(Opt, 4194304, Sst),
                    xa_air_compile_fns_tgt_facts_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        NewCmod,
                        FastRaP,
                        Nsst,
                        Target,
                        NogcFns,
                        NhrCtx
                    )
            end
    end.

%% Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`.
xa_air_compile_fns_tgt_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Sst, Target) ->
    xa_air_compile_fns_tgt_facts_loop(
        Funcs,
        FnLblMap,
        DataMap,
        Cmod,
        FastRaP,
        Sst,
        Target,
        xa_be_x64_compute_nogc_fns(Funcs),
        xa_be_x64_mk_nhr_ctx(Funcs, Target)
    ).

%% Sequentially compile AIR-L functions using the default x86-64 RA target.
xa_air_compile_fns_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Sst) ->
    xa_air_compile_fns_tgt_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Sst, xa_air_ra_target_x64()).

%% Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list.
xa_air_par_compile_chunk_loop(Funcs, FnLblMap, DataMap, Mod, FastRaP, Sst, Sdefs, Target, NogcFns, NhrCtx) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> [Mod, Sst, Sdefs];
        false ->
            Afn = al_car(Funcs),
            Res = xa_be_x64_compile_fn_with_facts_nhr(
                Afn,
                FnLblMap,
                DataMap,
                Mod,
                FastRaP,
                (not al_null(xa_cmod_sandbox_p(Mod))),
                Target,
                nil,
                NogcFns,
                NhrCtx
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewMod = al_nth(1, Payload),
                    Opt = case al_truthy(xa_cmod_sandbox_p(NewMod)) of
                        true -> xa_peephole_for_mod(IrList, NewMod);
                        false -> xa_peephole_o2(IrList)
                    end,
                    Streamed = xa_par_stream_fn(Opt, Sst, Sdefs),
                    Nsst = al_car(Streamed),
                    Nsdefs = al_cdr(Streamed),
                    xa_air_par_compile_chunk_loop(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        xa_par_reset_code(NewMod),
                        FastRaP,
                        Nsst,
                        Nsdefs,
                        Target,
                        NogcFns,
                        NhrCtx
                    )
            end
    end.

%% Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals.
xa_air_par_compile_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkFuncs = al_nth(1, Task),
    Mod1b = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    FastRaP = al_nth(5, Task),
    Facts = al_nth(6, Task),
    NogcFns = case (is_list(Facts) andalso Facts =/= []) of
        true -> al_car(Facts);
        false -> nil
    end,
    NhrCtx = case (is_list(Facts) andalso Facts =/= []) of
        true -> al_cdr(Facts);
        false -> local
    end,
    M0 = xa_cmod_upd(
        Mod1b,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil,
        ':dbg',
        xa_dws_dbg_worker(xa_cmod_xcmdbg(Mod1b), BaseId)
    ),
    Target = xa_air_ra_target_x64(),
    Res = xa_air_par_compile_chunk_loop(
        ChunkFuncs,
        FnLblMap,
        DataMap,
        M0,
        FastRaP,
        xa_stream_new(0, nil),
        nil,
        Target,
        NogcFns,
        NhrCtx
    ),
    Mf = al_car(Res),
    Csst = al_nth(1, Res),
    Sdefs = al_nth(2, Res),
    Cpos0 = al_car(Csst),
    Cpad = case al_truthy(xa_cmod_o2_p(Mf)) of
        true -> xa_align32_pad(Cpos0);
        false -> 0
    end,
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_push_nops(Cpad, al_nth(2, Csst)),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        Sdefs,
        xa_cmod_xcmcold(Mf),
        xa_cmod_xcmsymord(Mf),
        xa_cmod_xcmstrord(Mf),
        xa_cmod_xcmbigord(Mf),
        xa_cmod_xcmquos(Mf),
        xa_cmod_xcmdata(Mf),
        xa_cmod_xcmdbg(Mf)
    ].

%% Deterministic round-robin bucket distributor for balanced parallel compilation chunks
xa_air_rr_deal_loop(Items, K, Nworkers, Bmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Bmap;
        false ->
            Cur = xa_sb_get_val(K, Bmap),
            Nbmap = xa_sb_put(K, al_cons(al_car(Items), Cur), Bmap),
            Nk = al_wrap((K + 1)),
            Nk2 = case (Nk >= Nworkers) of
                true -> 0;
                false -> Nk
            end,
            xa_air_rr_deal_loop(al_cdr(Items), Nk2, Nworkers, Nbmap)
    end.

%% Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges.
xa_air_rr_build_chunks_loop(Bmap, K, Nworkers, Id0, IdStep, A1, A2, A3, A4, A5, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Task = [(Id0 + ((K + 1) * IdStep)), lists:reverse(xa_sb_get_val(K, Bmap)), A1, A2, A3, A4, A5],
            xa_air_rr_build_chunks_loop(
                Bmap,
                al_wrap((K + 1)),
                Nworkers,
                Id0,
                IdStep,
                A1,
                A2,
                A3,
                A4,
                A5,
                al_cons(Task, Acc)
            )
    end.

%% Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks.
xa_air_split_chunks_rr(Items, Nworkers, Id0, IdStep, A1, A2, A3, A4, A5) ->
    Bmap = xa_air_rr_deal_loop(Items, 0, Nworkers, #{}),
    xa_air_rr_build_chunks_loop(Bmap, 0, Nworkers, Id0, IdStep, A1, A2, A3, A4, A5, nil).

%% Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off).
xa_air_strip_cmod_worker(Cmodp, Prof) ->
    case (Prof =:= nil orelse Prof =:= []) of
        true ->
            M1 = xa_cmod_upd(Cmodp, ':funs', nil, ':tops', nil),
            case al_null(xa_cmod_typtbl(M1)) of
                true -> M1;
                false -> xa_cmod_set_typtbl(M1, nil)
            end;
        false -> Cmodp
    end.

%% Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially.
xa_air_par_compile_fns(Funcs, ModData, Labels, DataMap, Cmod, FastRaP, Sst0) ->
    NAirFns = xa_list_len(Funcs),
    FnLblMap = xa_be_x64_fpx_label_map(Labels),
    case ((NAirFns >= 48) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
        true ->
            Cmodp = xa_cmod_prereg_quote_dm(DataMap, xa_air_preintern_data_loop(ModData, Cmod)),
            Cmodw = xa_air_strip_cmod_worker(Cmodp, xa_cmod_xcmprof(Cmodp)),
            Nworkers = 8,
            Id0 = xa_cmod_xcmid(Cmodp),
            Tgt0 = xa_air_ra_target_x64(),
            Facts = al_cons(xa_be_x64_compute_nogc_fns(Funcs), xa_be_x64_mk_nhr_ctx(Funcs, Tgt0)),
            Tasks = xa_air_split_chunks_rr(Funcs, Nworkers, Id0, 10000000, Cmodw, FnLblMap, DataMap, FastRaP, Facts),
            ResVec = pmap_vec(fun xa_air_par_compile_chunk/1, Tasks),
            Pos0 = al_car(Sst0),
            Pad0 = xa_align32_pad(Pos0),
            Pos0a = al_wrap((Pos0 + Pad0)),
            Acc0a = xa_push_nops(Pad0, al_nth(2, Sst0)),
            xa_par_merge_chunks_opts(
                ResVec,
                0,
                Cmodp,
                4194304,
                Pos0a,
                al_nth(1, Sst0),
                Acc0a,
                xa_cmod_xcmcold(Cmodp),
                xa_cmod_xcmsyms(Cmodp),
                xa_cmod_xcmsymord(Cmodp),
                xa_cmod_xcmstrs(Cmodp),
                xa_cmod_xcmstrord(Cmodp),
                xa_cmod_xcmbigs(Cmodp),
                xa_cmod_xcmbigord(Cmodp),
                xa_cmod_xcmquos(Cmodp),
                xa_cmod_xcmdata(Cmodp),
                true
            );
        false -> xa_air_compile_fns_loop(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Sst0)
    end.

%% Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
%% data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
xa_air_par_rt_compile_one(Form, TargetS, Sigs, FnLblMap, DataMap, Mod, Target, Fpre) ->
    Afn = xa_be_x64_legalize_fpx(xa_air_rt_lower_routine_sigs(Form, TargetS, Sigs), Fpre, true),
    OldData = xa_cmod_xcmdata(Mod),
    Wide = xa_be_x64_wide_abi_site(Afn),
    Res = case al_truthy(Wide) of
        true -> xa_air_err(("x64 runtime 256-bit vector crosses a function boundary: " ++ Wide));
        false ->
            xa_be_x64_compile_fn_legalized(
                Afn,
                FnLblMap,
                DataMap,
                xa_cmod_upd(Mod, ':data', nil),
                nil,
                (not al_null(xa_cmod_sandbox_p(Mod))),
                Target,
                nil,
                nil,
                nil,
                local,
                nil
            )
    end,
    case al_truthy(xa_air_err_p(Res)) of
        true -> error(al_cdr(Res));
        false ->
            Payload = al_cdr(Res),
            FnMod = al_nth(1, Payload),
            NewMod = xa_cmod_upd(FnMod, ':data', xa_append_fast(xa_cmod_xcmdata(FnMod), OldData)),
            Ir = al_car(Payload),
            Opt = case al_truthy(xa_cmod_sandbox_p(NewMod)) of
                true -> xa_peephole_for_mod(Ir, NewMod);
                false -> xa_peephole_o2(Ir)
            end,
            [Opt, xa_par_reset_code(NewMod), Afn]
    end.

%% Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
%% has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
%% boundary, so a single template layout reproduces the live bytes at any chunk position.
xa_air_par_rt_lower_compile_loop(Rforms, TargetS, Sigs, BcloTbl, FnLblMap, DataMap, Mod, Sst, Sdefs, Target, Bacc, Tmpl) ->
    xa_air_par_rt_lower_compile_loop_fpre(
        Rforms,
        TargetS,
        Sigs,
        BcloTbl,
        FnLblMap,
        DataMap,
        Mod,
        Sst,
        Sdefs,
        Target,
        Bacc,
        Tmpl,
        xa_air_rt_fpre_table()
    ).

%% Share one precondition table across all routines in the worker rather than deriving it from a shard.
% local
xa_air_par_rt_lower_compile_loop_fpre(Rforms, TargetS, Sigs, BcloTbl, FnLblMap, DataMap, Mod, Sst, Sdefs, Target, Bacc, Tmpl, Fpre) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> [Mod, Sst, Sdefs, lists:reverse(Bacc)];
        false ->
            Form = al_car(Rforms),
            Start = case al_truthy(Tmpl) of
                true -> xa_air_m4b_tmpl_find(Tmpl, xa_air_rt_routine_name(Form), Mod);
                false -> nil
            end,
            case (Start =:= nil orelse Start =:= []) of
                true ->
                    Res = xa_air_par_rt_compile_one(Form, TargetS, Sigs, FnLblMap, DataMap, Mod, Target, Fpre),
                    Opt = al_car(Res),
                    Sst1 = xa_air_m4b_tmpl_align_ak(Sst, xa_air_m4b_tmpl_align_kind(Opt), Mod),
                    Nsst = xa_stream_add_fn_ir(Opt, 0, Sst1),
                    Nsdefs = xa_par_collect_str_defs(Opt, al_nth(1, Nsst), Sdefs),
                    Nbacc = case (BcloTbl =:= nil orelse BcloTbl =:= []) of
                        true -> Bacc;
                        false -> al_cons(xa_air_rt_fn_bclo_list(al_nth(2, Res), BcloTbl), Bacc)
                    end,
                    xa_air_par_rt_lower_compile_loop_fpre(
                        al_cdr(Rforms),
                        TargetS,
                        Sigs,
                        BcloTbl,
                        FnLblMap,
                        DataMap,
                        al_nth(1, Res),
                        Nsst,
                        Nsdefs,
                        Target,
                        Nbacc,
                        Tmpl,
                        Fpre
                    );
                false ->
                    Res_1 = xa_air_m4b_tmpl_link(Tmpl, Start, Mod, Sst, Sdefs),
                    xa_air_par_rt_lower_compile_loop_fpre(
                        al_cdr(Rforms),
                        TargetS,
                        Sigs,
                        BcloTbl,
                        FnLblMap,
                        DataMap,
                        al_car(Res_1),
                        al_nth(1, Res_1),
                        al_nth(2, Res_1),
                        Target,
                        case (BcloTbl =:= nil orelse BcloTbl =:= []) of
                            true -> Bacc;
                            false -> al_cons(al_nth(3, Res_1), Bacc)
                        end,
                        Tmpl,
                        Fpre
                    )
            end
    end.

%% Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
%% record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
xa_air_par_rt_lower_compile_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkRforms = al_nth(1, Task),
    Mod1b = al_nth(2, Task),
    FnLblMap = al_nth(3, Task),
    DataMap = al_nth(4, Task),
    Sigs = al_nth(5, Task),
    Opts = al_nth(6, Task),
    M0 = xa_cmod_upd(
        Mod1b,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil
    ),
    Target = xa_air_ra_target_x64(),
    Res = xa_air_par_rt_lower_compile_loop_fpre(
        ChunkRforms,
        al_nth(0, Opts),
        Sigs,
        al_nth(1, Opts),
        FnLblMap,
        DataMap,
        M0,
        xa_stream_new(0, nil),
        nil,
        Target,
        nil,
        al_nth(2, Opts),
        al_nth(3, Opts)
    ),
    Mf = al_nth(0, Res),
    Csst = al_nth(1, Res),
    Cpos0 = al_car(Csst),
    Cpad = xa_align32_pad(Cpos0),
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_push_nops(Cpad, al_nth(2, Csst)),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        al_nth(2, Res),
        xa_cmod_xcmcold(Mf),
        xa_cmod_xcmsymord(Mf),
        xa_cmod_xcmstrord(Mf),
        xa_cmod_xcmbigord(Mf),
        xa_cmod_xcmquos(Mf),
        xa_cmod_xcmdata(Mf),
        al_nth(3, Res)
    ].

%% Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order.
xa_air_rr_unchunk_loop(Cvecs, J, N, Nworkers, Acc) ->
    case (J >= N) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rr_unchunk_loop(
                Cvecs,
                al_wrap((J + 1)),
                N,
                Nworkers,
                al_cons(al_at(al_at(Cvecs, al_mod(J, Nworkers)), al_div(J, Nworkers)), Acc)
            )
    end.

%% Collects element 11 of every worker result as a vector per chunk (index = round-robin position).
xa_air_rr_chunk_vecs_loop(ResVec, Idx, Acc) ->
    case (Idx >= al_len(ResVec)) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            xa_air_rr_chunk_vecs_loop(
                ResVec,
                al_wrap((Idx + 1)),
                al_cons(xa_air_list_to_vec(al_nth(11, al_at(ResVec, Idx))), Acc)
            )
    end.

%% Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`.
xa_comp_tmpl_skip_to_sp(S, I, End) ->
    case ((I >= End) orelse (al_at(S, I) =:= 32)) of
        true -> I;
        false -> xa_comp_tmpl_skip_to_sp(S, al_wrap((I + 1)), End)
    end.

%% Split line 0 of the template table into a label dictionary vector using inline byte scanning.
xa_comp_tmpl_words(S, I, End, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            J = xa_comp_tmpl_skip_to_sp(S, I, End),
            xa_comp_tmpl_words(S, al_wrap((J + 1)), End, al_cons(al_sub(S, I, J), Acc))
    end.

%% Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks.
xa_comp_tmpl_run_tail(Lut, S, I, J, Acc) ->
    Nc = al_wrap((J - I)),
    case (Nc =:= 0) of
        true -> al_cons(0, Acc);
        false ->
            Nb = (al_wrap((Nc * 3)) bsr 2),
            W = xa_air_m4b_tmpl_wpart(Lut, S, I, J, 0, 0),
            case ((Nb =:= (al_wrap((al_wrap((Nc - 1)) * 3)) bsr 2)) orelse
                (W >= al_wrap((1 bsl (al_wrap((Nb * 8)) band 63))))) of
                true -> xa_air_m4b_tmpl_corrupt();
                false -> [Nb | al_cons((al_wrap((Nb bsl 56)) bor W), Acc)]
            end
    end.

%% Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space.
xa_comp_tmpl_run_direct(Lut, S, I, End, Pos, Acc) ->
    case (al_wrap((I + 8)) =< End) of
        true ->
            V0 = al_at(Lut, al_at(S, I)),
            V1 = al_at(Lut, al_at(S, al_wrap((I + 1)))),
            V2 = al_at(Lut, al_at(S, al_wrap((I + 2)))),
            V3 = al_at(Lut, al_at(S, al_wrap((I + 3)))),
            V4 = al_at(Lut, al_at(S, al_wrap((I + 4)))),
            V5 = al_at(Lut, al_at(S, al_wrap((I + 5)))),
            V6 = al_at(Lut, al_at(S, al_wrap((I + 6)))),
            V7 = al_at(Lut, al_at(S, al_wrap((I + 7)))),
            case ((V0 bor (V1 bor (V2 bor (V3 bor (V4 bor (V5 bor (V6 bor V7))))))) =< 63) of
                true ->
                    W = (432345564227567616 bor (V0 bor (al_wrap((V1 bsl 6)) bor (al_wrap((V2 bsl 12)) bor (al_wrap((V3 bsl 18)) bor (al_wrap((V4 bsl 24)) bor (al_wrap((V5 bsl 30)) bor (al_wrap((V6 bsl 36)) bor al_wrap((V7 bsl 42)))))))))),
                    xa_comp_tmpl_run_direct(Lut, S, al_wrap((I + 8)), End, al_wrap((Pos + 6)), al_cons(W, Acc));
                false ->
                    J = xa_comp_tmpl_skip_to_sp(S, I, al_wrap((I + 8))),
                    Rt = xa_comp_tmpl_run_tail(Lut, S, I, J, Acc),
                    [al_wrap((J + 1)), al_wrap((Pos + al_car(Rt))), al_cdr(Rt)]
            end;
        false ->
            J_1 = xa_comp_tmpl_skip_to_sp(S, I, End),
            Rt_1 = xa_comp_tmpl_run_tail(Lut, S, I, J_1, Acc),
            [al_wrap((J_1 + 1)), al_wrap((Pos + al_car(Rt_1))), al_cdr(Rt_1)]
    end.

%% Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries.
xa_comp_tmpl_pieces(Lut, S, I, End, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            R = xa_comp_tmpl_run_direct(Lut, S, I, End, 0, nil),
            xa_comp_tmpl_pieces(
                Lut,
                S,
                al_nth(0, R),
                End,
                al_cons(al_cons(al_nth(1, R), lists:reverse(al_nth(2, R))), Acc)
            )
    end.

%% Fast two-character base64 dictionary/pool index decoder with inline LUT checks.
% local
xa_comp_tmpl_idx2(Lut, S, I) ->
    A = al_at(Lut, al_at(S, I)),
    B = al_at(Lut, al_at(S, al_wrap((I + 1)))),
    case ((A bor B) > 63) of
        true -> xa_air_m4b_tmpl_corrupt();
        false -> (A bor al_wrap((B bsl 6)))
    end.

%% Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil.
% local
xa_comp_tmpl_records(Lut, S, I, N, Dict, Shard, O2P, Acc, Acc2) ->
    case (I >= N) of
        true -> al_cons(Acc, Acc2);
        false ->
            Eol = string_find(S, "\n", I),
            O2 = (al_at(S, I) =:= 42),
            case (al_truthy(O2) andalso (not al_truthy(O2P))) of
                true ->
                    case (Eol < al_wrap((I + 4))) of
                        true -> xa_air_m4b_tmpl_corrupt();
                        false -> xa_comp_tmpl_records(Lut, S, al_wrap((Eol + 1)), N, Dict, Shard, O2P, Acc, Acc2)
                    end;
                false ->
                    St = case al_truthy(O2) of
                        true -> al_wrap((I + 1));
                        false -> I
                    end,
                    case (Eol < al_wrap((St + 3))) of
                        true -> xa_air_m4b_tmpl_corrupt();
                        false ->
                            Name = al_at(Dict, xa_comp_tmpl_idx2(Lut, S, St)),
                            Start = al_wrap((al_wrap((St bsl 4)) + Shard)),
                            case al_truthy(O2) of
                                true ->
                                    xa_comp_tmpl_records(
                                        Lut,
                                        S,
                                        al_wrap((Eol + 1)),
                                        N,
                                        Dict,
                                        Shard,
                                        O2P,
                                        Acc,
                                        al_put(Acc2, Name, Start)
                                    );
                                false ->
                                    xa_comp_tmpl_records(
                                        Lut,
                                        S,
                                        al_wrap((Eol + 1)),
                                        N,
                                        Dict,
                                        Shard,
                                        O2P,
                                        al_put(Acc, Name, Start),
                                        Acc2
                                    )
                            end
                    end
            end
    end.

%% Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`).
% local
xa_comp_tmpl_shard_opts(Lut, Text, Shard, O1, O2, Fpre, O2P, LazyP) ->
    N = al_len(Text),
    case (N =:= 0) of
        true -> [al_vec([Text, al_vec([]), al_vec([]), -1]), O1, O2, Fpre];
        false ->
            E1 = string_find(Text, "\n", 0),
            E2 = case (E1 < 0) of
                true -> -1;
                false -> string_find(Text, "\n", al_wrap((E1 + 1)))
            end,
            case ((E2 < 0) orelse (not (al_at(Text, al_wrap((N - 1))) =:= 10))) of
                true -> xa_air_m4b_tmpl_corrupt();
                false ->
                    Lk = xa_air_m4b_tmpl_link_at(Text, al_wrap((E2 + 1)), N),
                    R0 = case (Lk < 0) of
                        true -> al_wrap((E2 + 1));
                        false -> al_wrap((string_find(Text, "\n", Lk) + 1))
                    end,
                    Dict = xa_comp_tmpl_words(Text, 0, E1, nil),
                    Features = xa_air_m4b_tmpl_read_fpre(Text, R0, N, Fpre),
                    Recs = xa_comp_tmpl_records(Lut, Text, al_car(Features), N, Dict, Shard, O2P, O1, O2),
                    Pcs = case al_truthy(LazyP) of
                        true -> al_cons(al_wrap((E1 + 1)), E2);
                        false -> xa_comp_tmpl_pieces(Lut, Text, al_wrap((E1 + 1)), E2, nil)
                    end,
                    [al_vec([Text, Dict, Pcs, Lk]), al_car(Recs), al_cdr(Recs), al_cdr(Features)]
            end
    end.

%% Fast template shard decoder with the same record and feature metadata as the reference decoder.
xa_comp_tmpl_shard(Lut, Text, Shard, O1, O2, Fpre) ->
    xa_comp_tmpl_shard_opts(Lut, Text, Shard, O1, O2, Fpre, true, nil).

%% Parse shard tables in order using `o2-p` and `lazy-p` flags.
% local
xa_comp_tmpl_index_opts(Lut, Texts, Shard, Subs, O1, O2, Fpre, O2P, LazyP) ->
    case (Texts =:= nil orelse Texts =:= []) of
        true -> al_vec([xa_air_list_to_vec(lists:reverse(Subs)), nil, nil, O1, Lut, O2, Fpre]);
        false -> case (Shard >= xa_air_m4b_tmpl_max_shards()) of
            true -> xa_air_m4b_tmpl_corrupt();
            false -> R = xa_comp_tmpl_shard_opts(Lut, al_car(Texts), Shard, O1, O2, Fpre, O2P, LazyP),
            xa_comp_tmpl_index_opts(
                Lut,
                al_cdr(Texts),
                al_wrap((Shard + 1)),
                al_cons(al_car(R), Subs),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(3, R),
                O2P,
                LazyP
            )
        end
    end.

%% Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them.
xa_comp_tmpl_index_loop(Lut, Texts, Shard, Subs, O1, O2, Fpre) ->
    xa_comp_tmpl_index_opts(Lut, Texts, Shard, Subs, O1, O2, Fpre, true, nil).

%% Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set.
xa_comp_tmpl_index(Texts) ->
    xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, nil), Texts, 0, nil, #{}, #{}, #{}, true, nil).

%% Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time.
xa_comp_tmpl_index_fast(Texts, O2P) ->
    xa_comp_tmpl_index_opts(xa_air_m4b_tmpl_lut(255, nil), Texts, 0, nil, #{}, #{}, #{}, O2P, true).

%% Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token).
% local
xa_comp_tmpl_scan_rec_pieces(Lut, S, I, End, Need) ->
    case ((Need =:= all) orelse (I >= End)) of
        true -> Need;
        false ->
            P = string_find(S, " #", I),
            case ((P < 0) orelse (P >= End)) of
                true -> Need;
                false ->
                    J = al_wrap((P + 4)),
                    case ((J =< End) andalso ((J =:= End) orelse (al_at(S, J) =:= 32))) of
                        true ->
                            A = al_at(Lut, al_at(S, al_wrap((P + 2)))),
                            B = al_at(Lut, al_at(S, al_wrap((P + 3)))),
                            case ((A bor B) > 63) of
                                true -> all;
                                false -> xa_comp_tmpl_scan_rec_pieces(Lut, S, J, End, al_put(Need, (A bor al_wrap((B bsl 6))), true))
                            end;
                        false -> all
                    end
            end
    end.

%% Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link.
% local
xa_comp_tmpl_scan_starts_pieces(Starts, Subs, Lut, NeedM) ->
    case (Starts =:= nil orelse Starts =:= []) of
        true -> NeedM;
        false ->
            St = al_car(Starts),
            Sh = (St band 15),
            Sub = al_at(Subs, Sh),
            Pcs = al_at(Sub, 2),
            case (is_tuple(Pcs) andalso element(1, Pcs) =:= al_vec) of
                true -> xa_comp_tmpl_scan_starts_pieces(al_cdr(Starts), Subs, Lut, NeedM);
                false ->
                    S = al_at(Sub, 0),
                    Off = (St bsr 4),
                    End = string_find(S, "\n", Off),
                    Cur0 = maps:get(Sh, NeedM, nil),
                    Cur = case (Cur0 =:= nil orelse Cur0 =:= []) of
                        true -> #{};
                        false -> Cur0
                    end,
                    Nxt = xa_comp_tmpl_scan_rec_pieces(Lut, S, Off, End, Cur),
                    xa_comp_tmpl_scan_starts_pieces(al_cdr(Starts), Subs, Lut, al_put(NeedM, Sh, Nxt))
            end
    end.

%% Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place.
% local
xa_comp_tmpl_pieces_sel(Lut, S, I, End, Need, Idx, Acc) ->
    case (I >= End) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case ((Need =:= all) orelse maps:is_key(Idx, Need)) of
            true -> R = xa_comp_tmpl_run_direct(Lut, S, I, End, 0, nil),
            xa_comp_tmpl_pieces_sel(
                Lut,
                S,
                al_nth(0, R),
                End,
                Need,
                al_wrap((Idx + 1)),
                al_cons(al_cons(al_nth(1, R), lists:reverse(al_nth(2, R))), Acc)
            );
            false -> J = xa_comp_tmpl_skip_to_sp(S, I, End),
            xa_comp_tmpl_pieces_sel(Lut, S, al_wrap((J + 1)), End, Need, al_wrap((Idx + 1)), al_cons(nil, Acc))
        end
    end.

%% Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`).
% local
xa_comp_tmpl_mat_subs(Subs, K, N, Lut, NeedM, Acc) ->
    case (K >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Sub = al_at(Subs, K),
            Pcs = al_at(Sub, 2),
            case (is_tuple(Pcs) andalso element(1, Pcs) =:= al_vec) of
                true -> xa_comp_tmpl_mat_subs(Subs, al_wrap((K + 1)), N, Lut, NeedM, al_cons(Sub, Acc));
                false ->
                    Need = case (NeedM =:= all) of
                        true -> all;
                        false -> maps:get(K, NeedM, nil)
                    end,
                    Pv = case ((Need =:= nil orelse Need =:= []) orelse ((not (Need =:= all)) andalso (al_len(Need) =:= 0))) of
                        true -> al_vec([]);
                        false -> xa_comp_tmpl_pieces_sel(Lut, al_at(Sub, 0), al_car(Pcs), al_cdr(Pcs), Need, 0, nil)
                    end,
                    xa_comp_tmpl_mat_subs(
                        Subs,
                        al_wrap((K + 1)),
                        N,
                        Lut,
                        NeedM,
                        al_cons(al_vec([al_at(Sub, 0), al_at(Sub, 1), Pv, al_at(Sub, 3)]), Acc)
                    )
            end
    end.

%% Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors.
% local
xa_comp_tmpl_materialize_all(Index) ->
    Subs = al_at(Index, 0),
    N = al_len(Subs),
    Lut = al_at(Index, 4),
    case ((N > 0) andalso al_vecp(al_at(al_at(Subs, 0), 2))) of
        true -> Index;
        false ->
            al_vec([
                xa_comp_tmpl_mat_subs(Subs, 0, N, Lut, all, nil),
                al_at(Index, 1),
                al_at(Index, 2),
                al_at(Index, 3),
                Lut,
                al_at(Index, 5),
                al_at(Index, 6)
            ])
    end.

%% Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager.
xa_comp_tmpl_materialize_pieces(Index, Starts) ->
    Subs = al_at(Index, 0),
    N = al_len(Subs),
    Lut = al_at(Index, 4),
    NeedM = xa_comp_tmpl_scan_starts_pieces(Starts, Subs, Lut, #{}),
    case (al_len(NeedM) =:= 0) of
        true ->
            case ((N > 0) andalso al_vecp(al_at(al_at(Subs, 0), 2))) of
                true -> Index;
                false ->
                    al_vec([
                        xa_comp_tmpl_mat_subs(Subs, 0, N, Lut, NeedM, nil),
                        al_at(Index, 1),
                        al_at(Index, 2),
                        al_at(Index, 3),
                        Lut,
                        al_at(Index, 5),
                        al_at(Index, 6)
                    ])
            end;
        false ->
            al_vec([
                xa_comp_tmpl_mat_subs(Subs, 0, N, Lut, NeedM, nil),
                al_at(Index, 1),
                al_at(Index, 2),
                al_at(Index, 3),
                Lut,
                al_at(Index, 5),
                al_at(Index, 6)
            ])
    end.

%% Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
%% (preserving first-definition precedence identically to `xa-par-shift-defs`).
% local
xa_comp_tmpl_defs_direct(Lut, S, I, End, Dict, Labels, Vbase, Pos, Gtbl) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 33))) of
        true -> al_cons(I, Gtbl);
        false -> case (al_wrap((I + 3)) > End) of
            true -> xa_air_m4b_tmpl_corrupt();
            false -> J = xa_comp_tmpl_skip_to_sp(S, al_wrap((I + 3)), End),
            G = al_at(Dict, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
            Label = case (Labels =:= nil orelse Labels =:= []) of
                true -> G;
                false ->
                    H = xa_sb_get_val(G, Labels),
                    case (H =:= nil orelse H =:= []) of
                        true -> G;
                        false -> H
                    end
            end,
            Addr = al_wrap((Vbase + al_wrap((Pos + xa_air_m4b_tmpl_num(S, al_wrap((I + 3)), J))))),
            Gtbl1 = case al_null(xa_lbl_get_val(Label, Gtbl)) of
                true -> xa_lbl_put(Label, Addr, Gtbl);
                false -> Gtbl
            end,
            xa_comp_tmpl_defs_direct(Lut, S, al_wrap((J + 1)), End, Dict, Labels, Vbase, Pos, Gtbl1)
        end
    end.

%% Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`.
% local
xa_comp_tmpl_code_direct(Lut, S, I, End, Sdict, Pieces, Vbase, Pos, Labels, Acc) ->
    case (I >= End) of
        true -> al_cons(Pos, Acc);
        false ->
            C = al_at(S, I),
            case (C =:= 64) of
                true -> J = al_wrap((I + 3)),
                case ((J =< End) andalso ((J =:= End) orelse (al_at(S, J) =:= 32))) of
                    true ->
                        G = al_at(Sdict, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
                        Label = case (Labels =:= nil orelse Labels =:= []) of
                            true -> G;
                            false ->
                                H = xa_sb_get_val(G, Labels),
                                case (H =:= nil orelse H =:= []) of
                                    true -> G;
                                    false -> H
                                end
                        end,
                        Next = al_wrap((Pos + 4)),
                        xa_comp_tmpl_code_direct(
                            Lut,
                            S,
                            al_wrap((J + 1)),
                            End,
                            Sdict,
                            Pieces,
                            Vbase,
                            Next,
                            Labels,
                            al_cons(al_cons(Label, al_wrap((Vbase + Next))), Acc)
                        );
                    false -> xa_air_m4b_tmpl_corrupt()
                end;
                false -> case (C =:= 35) of
                    true -> J_1 = al_wrap((I + 3)),
                    case ((J_1 =< End) andalso ((J_1 =:= End) orelse (al_at(S, J_1) =:= 32))) of
                        true ->
                            Piece = al_at(Pieces, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
                            xa_comp_tmpl_code_direct(
                                Lut,
                                S,
                                al_wrap((J_1 + 1)),
                                End,
                                Sdict,
                                Pieces,
                                Vbase,
                                al_wrap((Pos + al_car(Piece))),
                                Labels,
                                xa_rev_prepend(al_cdr(Piece), Acc)
                            );
                        false -> xa_air_m4b_tmpl_corrupt()
                    end;
                    false -> R = xa_comp_tmpl_run_direct(Lut, S, I, End, Pos, Acc),
                    xa_comp_tmpl_code_direct(
                        Lut,
                        S,
                        al_nth(0, R),
                        End,
                        Sdict,
                        Pieces,
                        Vbase,
                        al_nth(1, R),
                        Labels,
                        al_nth(2, R)
                    )
                end
            end
    end.

%% Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`).
% local
xa_comp_tmpl_link_direct(Index, Start, CurId, Mod, Vbase, Pos, Acc, Gtbl) ->
    Sub = al_at(al_at(Index, 0), (Start band 15)),
    S = al_at(Sub, 0),
    Dict = al_at(Sub, 1),
    Pieces = al_at(Sub, 2),
    Lut = al_at(Index, 4),
    Off = (Start bsr 4),
    End = string_find(S, "\n", Off),
    H = al_wrap((Off + 3)),
    Hend = xa_comp_tmpl_skip_to_sp(S, H, End),
    Kind = al_at(S, H),
    I0 = xa_air_m4b_tmpl_skip_deps(S, al_wrap((Hend + 1)), End),
    C0 = case (I0 < End) of
        true -> al_at(S, I0);
        false -> 0
    end,
    HasEv = ((C0 =:= 36) orelse (C0 =:= 39) orelse (C0 =:= 38)),
    Ev = case al_truthy(HasEv) of
        true -> xa_air_m4b_tmpl_events(Lut, S, I0, End, Dict, 1, xa_air_m4b_cmod_set_id(Mod, CurId), nil);
        false -> nil
    end,
    I1 = case al_truthy(HasEv) of
        true -> al_car(Ev);
        false -> I0
    end,
    M0 = case al_truthy(HasEv) of
        true -> al_nth(1, Ev);
        false -> Mod
    end,
    Id1 = case al_truthy(HasEv) of
        true -> xa_cmod_xcmid(M0);
        false -> CurId
    end,
    Labels = case al_truthy(HasEv) of
        true -> al_nth(2, Ev);
        false -> nil
    end,
    NextId = case al_truthy(HasEv) of
        true -> al_nth(3, Ev);
        false -> 1
    end,
    HasBc = ((I1 < End) andalso (al_at(S, I1) =:= 37)),
    Bc = case al_truthy(HasBc) of
        true -> xa_air_m4b_tmpl_bclos(Lut, S, I1, End, Dict, nil);
        false -> nil
    end,
    I2 = case al_truthy(HasBc) of
        true -> al_car(Bc);
        false -> I1
    end,
    Bclos = case al_truthy(HasBc) of
        true -> al_cdr(Bc);
        false -> nil
    end,
    Pad = xa_air_m4b_rt_align_pad(Kind, Mod, Pos),
    Pos1 = al_wrap((Pos + Pad)),
    Acc1 = case (Pad =:= 0) of
        true -> Acc;
        false -> xa_push_nops_raw(Pad, Acc)
    end,
    Df = xa_comp_tmpl_defs_direct(Lut, S, I2, End, Dict, Labels, Vbase, Pos1, Gtbl),
    I3 = al_car(Df),
    HasDt = ((I3 < End) andalso (al_at(S, I3) =:= 46)),
    Dt = case al_truthy(HasDt) of
        true -> xa_air_m4b_tmpl_data(Lut, S, I3, End, Dict, Labels, M0);
        false -> nil
    end,
    I4 = case al_truthy(HasDt) of
        true -> al_car(Dt);
        false -> I3
    end,
    M1 = case al_truthy(HasDt) of
        true -> al_cdr(Dt);
        false -> M0
    end,
    Code = xa_comp_tmpl_code_direct(Lut, S, I4, End, Dict, Pieces, Vbase, Pos1, Labels, Acc1),
    Gap = al_wrap((xa_air_m4b_tmpl_num(S, al_wrap((H + 1)), Hend) - NextId)),
    case (Gap < 0) of
        true -> xa_air_m4b_tmpl_corrupt();
        false -> [al_wrap((Id1 + Gap)), M1, al_car(Code), al_cdr(Code), al_cdr(Df), Bclos]
    end.

%% Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing.
% local
xa_comp_rt_stream_chunk_loop(Starts, CurId, Mod, Vbase, Pos, Acc, Gtbl, CollectBcP, Bacc, Tmpl) ->
    case (Starts =:= nil orelse Starts =:= []) of
        true ->
            [
                Mod,
                Pos,
                Acc,
                Gtbl,
                case al_truthy(CollectBcP) of
                    true -> xa_air_list_to_vec(lists:reverse(Bacc));
                    false -> nil
                end
            ];
        false ->
            Res = xa_comp_tmpl_link_direct(Tmpl, al_car(Starts), CurId, Mod, Vbase, Pos, Acc, Gtbl),
            xa_comp_rt_stream_chunk_loop(
                al_cdr(Starts),
                al_nth(0, Res),
                al_nth(1, Res),
                Vbase,
                al_nth(2, Res),
                al_nth(3, Res),
                al_nth(4, Res),
                CollectBcP,
                case al_truthy(CollectBcP) of
                    true -> al_cons(al_nth(5, Res), Bacc);
                    false -> Bacc
                end,
                Tmpl
            )
    end.

%% Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
%% preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
% local
xa_comp_rt_stream_buckets(Bmap, K, Nworkers, Id0, Cmodp, CmodEmpty, Tmpl, Vbase, Pos, Gtbl, Acc, Cold, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data, CollectBcP, Bvecs) ->
    case (K >= Nworkers) of
        true ->
            Mod2 = xa_cmod_upd(
                Cmodp,
                ':code',
                nil,
                ':cold',
                Cold,
                ':id',
                (Id0 + ((Nworkers + 1) * 10000000)),
                ':lams',
                nil,
                ':syms',
                Syms,
                ':symord',
                Symord,
                ':strs',
                Strs,
                ':strord',
                Strord,
                ':bigs',
                Bigs,
                ':bigord',
                Bigord,
                ':quos',
                Quos,
                ':data',
                Data
            ),
            [
                Mod2,
                [Pos, Gtbl, Acc],
                case al_truthy(CollectBcP) of
                    true -> xa_air_list_to_vec(lists:reverse(Bvecs));
                    false -> nil
                end
            ];
        false ->
            BaseId = (Id0 + ((K + 1) * 10000000)),
            St = lists:reverse(xa_sb_get_val(K, Bmap)),
            R = xa_comp_rt_stream_chunk_loop(
                St,
                BaseId,
                xa_air_m4b_cmod_set_id(CmodEmpty, BaseId),
                Vbase,
                Pos,
                Acc,
                Gtbl,
                CollectBcP,
                nil,
                Tmpl
            ),
            Mf = al_nth(0, R),
            Pos1 = al_nth(1, R),
            Cpad = xa_align32_pad(Pos1),
            Pos2 = al_wrap((Pos1 + Cpad)),
            Acc2 = xa_push_nops(Cpad, al_nth(2, R)),
            Csyms = xa_cmod_xcmsymord(Mf),
            Cstrs = xa_cmod_xcmstrord(Mf),
            Cbigs = xa_cmod_xcmbigord(Mf),
            xa_comp_rt_stream_buckets(
                Bmap,
                al_wrap((K + 1)),
                Nworkers,
                Id0,
                Cmodp,
                CmodEmpty,
                Tmpl,
                Vbase,
                Pos2,
                al_nth(3, R),
                Acc2,
                xa_append_fast(xa_cmod_xcmcold(Mf), Cold),
                case (Csyms =:= nil orelse Csyms =:= []) of
                    true -> Syms;
                    false -> xa_par_merge_intern_map(Csyms, Syms)
                end,
                xa_append_fast(Csyms, Symord),
                case (Cstrs =:= nil orelse Cstrs =:= []) of
                    true -> Strs;
                    false -> xa_par_merge_intern_map(Cstrs, Strs)
                end,
                xa_append_fast(Cstrs, Strord),
                case (Cbigs =:= nil orelse Cbigs =:= []) of
                    true -> Bigs;
                    false -> xa_par_merge_intern_map(Cbigs, Bigs)
                end,
                xa_append_fast(Cbigs, Bigord),
                xa_append_fast(xa_cmod_xcmquos(Mf), Quos),
                xa_append_fast(xa_cmod_xcmdata(Mf), Data),
                CollectBcP,
                case al_truthy(CollectBcP) of
                    true -> al_cons(al_nth(4, R), Bvecs);
                    false -> Bvecs
                end
            )
    end.

%% Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`).
xa_comp_tmpl_defs(Lut, S, I, End, Dict, Labels, Pos, Sdefs) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 33))) of
        true -> al_cons(I, Sdefs);
        false -> case (al_wrap((I + 3)) > End) of
            true -> xa_air_m4b_tmpl_corrupt();
            false -> J = xa_comp_tmpl_skip_to_sp(S, al_wrap((I + 3)), End),
            G = al_at(Dict, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
            Label = case (Labels =:= nil orelse Labels =:= []) of
                true -> G;
                false ->
                    H = xa_sb_get_val(G, Labels),
                    case (H =:= nil orelse H =:= []) of
                        true -> G;
                        false -> H
                    end
            end,
            Addr = al_wrap((Pos + xa_air_m4b_tmpl_num(S, al_wrap((I + 3)), J))),
            xa_comp_tmpl_defs(
                Lut,
                S,
                al_wrap((J + 1)),
                End,
                Dict,
                Labels,
                Pos,
                al_cons(al_cons(Label, Addr), Sdefs)
            )
        end
    end.

%% Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls.
xa_comp_tmpl_code(Lut, S, I, End, Sdict, Pieces, Pos, Labels, Acc) ->
    case (I >= End) of
        true -> al_cons(Pos, Acc);
        false ->
            C = al_at(S, I),
            case (C =:= 64) of
                true -> J = al_wrap((I + 3)),
                case ((J =< End) andalso ((J =:= End) orelse (al_at(S, J) =:= 32))) of
                    true ->
                        G = al_at(Sdict, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
                        Label = case (Labels =:= nil orelse Labels =:= []) of
                            true -> G;
                            false ->
                                H = xa_sb_get_val(G, Labels),
                                case (H =:= nil orelse H =:= []) of
                                    true -> G;
                                    false -> H
                                end
                        end,
                        Next = al_wrap((Pos + 4)),
                        xa_comp_tmpl_code(
                            Lut,
                            S,
                            al_wrap((J + 1)),
                            End,
                            Sdict,
                            Pieces,
                            Next,
                            Labels,
                            al_cons(al_cons(Label, Next), Acc)
                        );
                    false -> xa_air_m4b_tmpl_corrupt()
                end;
                false -> case (C =:= 35) of
                    true -> J_1 = al_wrap((I + 3)),
                    case ((J_1 =< End) andalso ((J_1 =:= End) orelse (al_at(S, J_1) =:= 32))) of
                        true ->
                            Piece = al_at(Pieces, xa_comp_tmpl_idx2(Lut, S, al_wrap((I + 1)))),
                            xa_comp_tmpl_code(
                                Lut,
                                S,
                                al_wrap((J_1 + 1)),
                                End,
                                Sdict,
                                Pieces,
                                al_wrap((Pos + al_car(Piece))),
                                Labels,
                                xa_rev_prepend(al_cdr(Piece), Acc)
                            );
                        false -> xa_air_m4b_tmpl_corrupt()
                    end;
                    false -> R = xa_comp_tmpl_run_direct(Lut, S, I, End, Pos, Acc),
                    xa_comp_tmpl_code(Lut, S, al_nth(0, R), End, Sdict, Pieces, al_nth(1, R), Labels, al_nth(2, R))
                end
            end
    end.

%% Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates.
xa_comp_tmpl_link_fast(Index, Start, CurId, Mod, Pos, Acc, Sdefs) ->
    Sub = al_at(al_at(Index, 0), (Start band 15)),
    S = al_at(Sub, 0),
    Dict = al_at(Sub, 1),
    Pieces = al_at(Sub, 2),
    Lut = al_at(Index, 4),
    Off = (Start bsr 4),
    End = string_find(S, "\n", Off),
    H = al_wrap((Off + 3)),
    Hend = xa_comp_tmpl_skip_to_sp(S, H, End),
    Kind = al_at(S, H),
    I0 = xa_air_m4b_tmpl_skip_deps(S, al_wrap((Hend + 1)), End),
    C0 = case (I0 < End) of
        true -> al_at(S, I0);
        false -> 0
    end,
    HasEv = ((C0 =:= 36) orelse (C0 =:= 39) orelse (C0 =:= 38)),
    Ev = case al_truthy(HasEv) of
        true -> xa_air_m4b_tmpl_events(Lut, S, I0, End, Dict, 1, xa_air_m4b_cmod_set_id(Mod, CurId), nil);
        false -> nil
    end,
    I1 = case al_truthy(HasEv) of
        true -> al_car(Ev);
        false -> I0
    end,
    M0 = case al_truthy(HasEv) of
        true -> al_nth(1, Ev);
        false -> Mod
    end,
    Id1 = case al_truthy(HasEv) of
        true -> xa_cmod_xcmid(M0);
        false -> CurId
    end,
    Labels = case al_truthy(HasEv) of
        true -> al_nth(2, Ev);
        false -> nil
    end,
    NextId = case al_truthy(HasEv) of
        true -> al_nth(3, Ev);
        false -> 1
    end,
    HasBc = ((I1 < End) andalso (al_at(S, I1) =:= 37)),
    Bc = case al_truthy(HasBc) of
        true -> xa_air_m4b_tmpl_bclos(Lut, S, I1, End, Dict, nil);
        false -> nil
    end,
    I2 = case al_truthy(HasBc) of
        true -> al_car(Bc);
        false -> I1
    end,
    Bclos = case al_truthy(HasBc) of
        true -> al_cdr(Bc);
        false -> nil
    end,
    Pad = xa_air_m4b_rt_align_pad(Kind, Mod, Pos),
    Pos1 = al_wrap((Pos + Pad)),
    Acc1 = case (Pad =:= 0) of
        true -> Acc;
        false -> xa_push_nops_raw(Pad, Acc)
    end,
    Df = xa_comp_tmpl_defs(Lut, S, I2, End, Dict, Labels, Pos1, Sdefs),
    I3 = al_car(Df),
    HasDt = ((I3 < End) andalso (al_at(S, I3) =:= 46)),
    Dt = case al_truthy(HasDt) of
        true -> xa_air_m4b_tmpl_data(Lut, S, I3, End, Dict, Labels, M0);
        false -> nil
    end,
    I4 = case al_truthy(HasDt) of
        true -> al_car(Dt);
        false -> I3
    end,
    M1 = case al_truthy(HasDt) of
        true -> al_cdr(Dt);
        false -> M0
    end,
    Code = xa_comp_tmpl_code(Lut, S, I4, End, Dict, Pieces, Pos1, Labels, Acc1),
    Gap = al_wrap((xa_air_m4b_tmpl_num(S, al_wrap((H + 1)), Hend) - NextId)),
    case (Gap < 0) of
        true -> xa_air_m4b_tmpl_corrupt();
        false -> [al_wrap((Id1 + Gap)), M1, al_car(Code), al_cdr(Code), al_cdr(Df), Bclos]
    end.

%% Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`.
xa_comp_rt_reg_entry_key_names(Names, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false -> xa_comp_rt_reg_entry_key_names(al_cdr(Names), xa_sb_put(al_str(al_car(Names)), true, Acc))
    end.

%% Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples.
xa_comp_rt_reg_alias_keys(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> Acc;
        false ->
            It = al_car(Attrs),
            case ((is_list(It) andalso It =/= []) andalso (al_str(al_car(It)) =:= "entry")) of
                true -> xa_comp_rt_reg_alias_keys(al_cdr(Attrs), xa_comp_rt_reg_entry_key_names(al_cdr(It), Acc));
                false -> xa_comp_rt_reg_alias_keys(al_cdr(Attrs), Acc)
            end
    end.

%% Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities.
xa_comp_rt_full_fast_loop(Forms, DataRev, RformsRev, KeyM) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [lists:reverse(DataRev), lists:reverse(RformsRev), xa_air_rt_add_tramp_lbls(KeyM)];
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "data")) of
                true -> Dr = xa_air_parse_data(F),
                case al_truthy(xa_air_err_p(Dr)) of
                    true -> error(al_cdr(Dr));
                    false -> xa_comp_rt_full_fast_loop(al_cdr(Forms), al_cons(al_cdr(Dr), DataRev), RformsRev, KeyM)
                end;
                false -> case ((is_list(F) andalso F =/= []) andalso (xa_air_rt_kw_str(al_car(F)) =:= "routine")) of
                    true -> Hdr = xa_air_rt_parse_routine_hdr(F),
                    Nm = al_nth(0, Hdr),
                    Km1 = xa_comp_rt_reg_alias_keys(al_nth(3, Hdr), xa_sb_put(Nm, true, KeyM)),
                    xa_comp_rt_full_fast_loop(al_cdr(Forms), DataRev, al_cons(F, RformsRev), Km1);
                    false -> error("xa-air-rt: unknown module form")
                end
            end
    end.

%% Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy).
xa_comp_rt_full_fast() ->
    R = xa_comp_rt_full_fast_loop(xa_air_rt_full_merged_forms(), nil, nil, #{}),
    [al_nth(0, R), al_nth(1, R), nil, al_nth(2, R)].

%% Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
%% returns nil if any routine lacks a template.
xa_comp_rt_tmpl_starts(Rforms, Tmpl, Mod, Acc) ->
    case (Rforms =:= nil orelse Rforms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            F = al_car(Rforms),
            St = xa_air_m4b_tmpl_find(
                Tmpl,
                case is_list(F) of
                    true -> F;
                    false -> xa_air_rt_routine_name(F)
                end,
                Mod
            ),
            case (St =:= nil orelse St =:= []) of
                true -> nil;
                false -> xa_comp_rt_tmpl_starts(al_cdr(Rforms), Tmpl, Mod, al_cons(St, Acc))
            end
    end.

%% Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work.
xa_comp_rt_tmpl_chunk_loop(Starts, CurId, Mod, Pos, Acc, Sdefs, CollectBcP, Bacc, Tmpl) ->
    case (Starts =:= nil orelse Starts =:= []) of
        true ->
            [
                xa_air_m4b_cmod_set_id(Mod, CurId),
                [Pos, nil, Acc],
                Sdefs,
                case al_truthy(CollectBcP) of
                    true -> lists:reverse(Bacc);
                    false -> nil
                end
            ];
        false ->
            Res = xa_comp_tmpl_link_fast(Tmpl, al_car(Starts), CurId, Mod, Pos, Acc, Sdefs),
            xa_comp_rt_tmpl_chunk_loop(
                al_cdr(Starts),
                al_nth(0, Res),
                al_nth(1, Res),
                al_nth(2, Res),
                al_nth(3, Res),
                al_nth(4, Res),
                CollectBcP,
                case al_truthy(CollectBcP) of
                    true -> al_cons(al_nth(5, Res), Bacc);
                    false -> Bacc
                end,
                Tmpl
            )
    end.

%% Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record.
xa_comp_rt_par_tmpl_chunk(Task) ->
    BaseId = al_nth(0, Task),
    ChunkStarts = al_nth(1, Task),
    Mod1b = al_nth(2, Task),
    Tmpl = al_nth(3, Task),
    CollectBcP = al_nth(4, Task),
    M0 = xa_cmod_upd(
        Mod1b,
        ':code',
        nil,
        ':cold',
        nil,
        ':id',
        BaseId,
        ':lams',
        nil,
        ':symord',
        nil,
        ':strord',
        nil,
        ':bigord',
        nil,
        ':quos',
        nil,
        ':data',
        nil
    ),
    Res = xa_comp_rt_tmpl_chunk_loop(ChunkStarts, BaseId, M0, 0, nil, nil, CollectBcP, nil, Tmpl),
    Mf = al_nth(0, Res),
    Csst = al_nth(1, Res),
    Cpos0 = al_car(Csst),
    Cpad = xa_align32_pad(Cpos0),
    Cpos = al_wrap((Cpos0 + Cpad)),
    Cacc = xa_push_nops(Cpad, al_nth(2, Csst)),
    Packed = xa_par_pack_cacc(Cacc, 0, nil, nil),
    [
        Cpos,
        al_nth(0, Packed),
        al_nth(1, Packed),
        al_nth(2, Packed),
        al_nth(2, Res),
        xa_cmod_xcmcold(Mf),
        xa_cmod_xcmsymord(Mf),
        xa_cmod_xcmstrord(Mf),
        xa_cmod_xcmbigord(Mf),
        xa_cmod_xcmquos(Mf),
        xa_cmod_xcmdata(Mf),
        al_nth(3, Res)
    ].

%% Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records.
% local
xa_comp_rt_live_from_forms(Forms, PalM, Visited, CheckFfiP, Acc, Em) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Acc, Em);
        false ->
            F = al_car(Forms),
            Lbl = case ((is_list(F) andalso F =/= []) andalso al_pairp(al_cdr(F))) of
                true -> al_car(al_cdr(F));
                false -> nil
            end,
            case (is_list(Lbl) andalso
                maps:is_key(Lbl, Visited) andalso
                ((PalM =:= nil orelse PalM =:= []) orelse (not maps:is_key(Lbl, PalM))) andalso
                ((not al_truthy(CheckFfiP)) orelse
                    (not al_truthy(xa_air_rt_pal_ffi_str_p(Lbl))) orelse
                    maps:is_key("rt_ffi_trap_msg", Visited))) of
                true ->
                    Dr = xa_air_parse_data(F),
                    case al_truthy(xa_air_err_p(Dr)) of
                        true -> error(al_cdr(Dr));
                        false ->
                            xa_comp_rt_live_from_forms(
                                al_cdr(Forms),
                                PalM,
                                Visited,
                                CheckFfiP,
                                al_cons(al_cdr(Dr), Acc),
                                al_put(Em, Lbl, true)
                            )
                    end;
                false -> xa_comp_rt_live_from_forms(al_cdr(Forms), PalM, Visited, CheckFfiP, Acc, Em)
            end
    end.

%% Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`.
% local
xa_comp_rt_add_raw(Lbl, Payload, Visited, Acc, Em) ->
    case maps:is_key(Lbl, Visited) of
        true ->
            Dr = xa_air_parse_data([data, Lbl, "raw", Payload]),
            case al_truthy(xa_air_err_p(Dr)) of
                true -> error(al_cdr(Dr));
                false -> al_cons(al_cons(al_cdr(Dr), Acc), al_put(Em, Lbl, true))
            end;
        false -> al_cons(Acc, Em)
    end.

%% Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups.
% local
xa_comp_rt_scan_visited(Ks, Gmask, Rtds) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Gmask, Rtds);
        false ->
            K = al_car(Ks),
            case (not is_list(K)) of
                true -> xa_comp_rt_scan_visited(al_cdr(Ks), Gmask, Rtds);
                false -> case (K =:= "rt_ffi_trap_msg") of
                    true -> xa_comp_rt_scan_visited(al_cdr(Ks), (Gmask bor 32), Rtds);
                    false -> case al_truthy(string_eq_at(K, 0, "rt_d_")) of
                        true -> M1 = case (al_truthy(string_eq_at(K, 5, "w1n_")) orelse
                            al_truthy(string_eq_at(K, 5, "ryu_")) orelse
                            (K =:= "rt_d_digits100") orelse
                            (K =:= "rt_d_f64_pow10") orelse
                            (K =:= "rt_d_zero_str") orelse
                            (K =:= "rt_d_nan") orelse
                            (K =:= "rt_d_inf") orelse
                            (K =:= "rt_d_neg_inf") orelse
                            (K =:= "rt_d_pos_zero") orelse
                            (K =:= "rt_d_neg_zero") orelse
                            (K =:= "rt_d_msg_f64_int") orelse
                            (K =:= "rt_d_msg_bits_f64")) of
                            true -> (Gmask bor 1);
                            false -> case al_truthy(string_eq_at(K, 5, "w1s_")) of
                                true -> (Gmask bor 2);
                                false -> case al_truthy(string_eq_at(K, 5, "w1f_")) of
                                    true -> (Gmask bor 4);
                                    false -> case al_truthy(string_eq_at(K, 5, "w1u_")) of
                                        true -> (Gmask bor 8);
                                        false -> case al_truthy(string_eq_at(K, 5, "w2p_")) of
                                            true -> (Gmask bor 16);
                                            false -> Gmask
                                        end
                                    end
                                end
                            end
                        end,
                        xa_comp_rt_scan_visited(al_cdr(Ks), M1, al_cons(K, Rtds));
                        false -> xa_comp_rt_scan_visited(al_cdr(Ks), Gmask, Rtds)
                    end
                end
            end
    end.

%% Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order.
% local
xa_comp_rt_live_w1n(Visited, Acc, Em) ->
    S0 = xa_comp_rt_live_from_forms(
        [
            [
                data,
                "rt_d_msg_f64_int",
                "string",
                "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
            ],
            [
                data,
                "rt_d_msg_bits_f64",
                "string",
                "bits->f64 expects an integer from 0 to 18446744073709551615\n"
            ],
            [data, "rt_d_nan", "string", "nan"],
            [data, "rt_d_inf", "string", "inf"],
            [data, "rt_d_neg_inf", "string", "-inf"],
            [data, "rt_d_pos_zero", "string", "0.0"],
            [data, "rt_d_neg_zero", "string", "-0.0"],
            [data, "rt_d_zero_str", "string", "0"],
            [data, "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
            [
                data,
                "rt_d_digits100",
                "string",
                "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
            ]
        ],
        nil,
        Visited,
        nil,
        Acc,
        Em
    ),
    S1 = case maps:is_key("rt_d_w1n_i100_strs", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_w1n_i100_strs",
                xa_air_rt_w1n_i100_strs_rev(99, nil),
                Visited,
                al_car(S0),
                al_cdr(S0)
            );
        false -> S0
    end,
    S2 = case maps:is_key("rt_d_f64_pow10", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_f64_pow10",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), nil),
                Visited,
                al_car(S1),
                al_cdr(S1)
            );
        false -> S1
    end,
    S3 = case maps:is_key("rt_d_w1n_ryu_hot_pos", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_w1n_ryu_hot_pos",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, nil, nil), nil),
                Visited,
                al_car(S2),
                al_cdr(S2)
            );
        false -> S2
    end,
    S4 = case maps:is_key("rt_d_w1n_ryu_hot_inv", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_w1n_ryu_hot_inv",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, true, nil), nil),
                Visited,
                al_car(S3),
                al_cdr(S3)
            );
        false -> S3
    end,
    S5 = case maps:is_key("rt_d_ryu_pow10_u64", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_pow10_u64",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), nil),
                Visited,
                al_car(S4),
                al_cdr(S4)
            );
        false -> S4
    end,
    S6 = case maps:is_key("rt_d_w1n_p5div", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_w1n_p5div",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, nil), nil),
                Visited,
                al_car(S5),
                al_cdr(S5)
            );
        false -> S5
    end,
    S7 = case maps:is_key("rt_d_ryu_p5", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_p5",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, nil), nil),
                Visited,
                al_car(S6),
                al_cdr(S6)
            );
        false -> S6
    end,
    S8 = case maps:is_key("rt_d_ryu_bsp", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_bsp",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), nil),
                Visited,
                al_car(S7),
                al_cdr(S7)
            );
        false -> S7
    end,
    S9 = case maps:is_key("rt_d_ryu_binv", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_binv",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), nil),
                Visited,
                al_car(S8),
                al_cdr(S8)
            );
        false -> S8
    end,
    S10 = case maps:is_key("rt_d_ryu_csp", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_csp",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), nil),
                Visited,
                al_car(S9),
                al_cdr(S9)
            );
        false -> S9
    end,
    case maps:is_key("rt_d_ryu_cinv", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_ryu_cinv",
                xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), nil),
                Visited,
                al_car(S10),
                al_cdr(S10)
            );
        false -> S10
    end.

%% Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order.
% local
xa_comp_rt_live_w1d_raws(Visited, Acc, Em) ->
    S0 = case maps:is_key("rt_d_empty_map_raw", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_empty_map_raw",
                [168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0],
                Visited,
                Acc,
                Em
            );
        false -> al_cons(Acc, Em)
    end,
    S1 = case maps:is_key("rt_d_byte_strs", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_byte_strs",
                xa_air_rt_w1d_byte_strs_rev(255, nil),
                Visited,
                al_car(S0),
                al_cdr(S0)
            );
        false -> S0
    end,
    S2 = case maps:is_key("rt_d_sha_h0", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_sha_h0",
                xa_air_rt_w1d_u32s_to_le([1779033703, 3144134277, 1013904242, 2773480762, 1359893119, 2600822924, 528734635, 1541459225]),
                Visited,
                al_car(S1),
                al_cdr(S1)
            );
        false -> S1
    end,
    S3 = case maps:is_key("rt_d_sha_k", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_sha_k",
                xa_air_rt_w1d_u32s_to_le(xa_rt_act_sha_k_list()),
                Visited,
                al_car(S2),
                al_cdr(S2)
            );
        false -> S2
    end,
    S4 = case maps:is_key("rt_d_sha_k64", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_sha_k64",
                xa_air_rt_w1d_u32s_to_u64_le(xa_rt_act_sha_k_list()),
                Visited,
                al_car(S3),
                al_cdr(S3)
            );
        false -> S3
    end,
    S5 = case maps:is_key("rt_d_lut_ws", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_lut_ws",
                xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32], nil),
                Visited,
                al_car(S4),
                al_cdr(S4)
            );
        false -> S4
    end,
    S6 = case maps:is_key("rt_d_lut_delim", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_lut_delim",
                xa_air_rt_w1d_lut256_rev(255, [9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96], nil),
                Visited,
                al_car(S5),
                al_cdr(S5)
            );
        false -> S5
    end,
    S7 = case maps:is_key("rt_d_simd_ws", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_simd_ws",
                xa_air_rt_w1d_splats32_rev([32, 13, 10, 9], nil),
                Visited,
                al_car(S6),
                al_cdr(S6)
            );
        false -> S6
    end,
    S8 = case maps:is_key("rt_d_simd_hmask", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_simd_hmask",
                xa_air_rt_w1d_hmask_rev(32, nil),
                Visited,
                al_car(S7),
                al_cdr(S7)
            );
        false -> S7
    end,
    S9 = case maps:is_key("rt_d_simd_delim", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_simd_delim",
                xa_air_rt_w1d_splats32_rev([96, 59, 44, 41, 40, 39, 34, 32, 13, 10, 9], nil),
                Visited,
                al_car(S8),
                al_cdr(S8)
            );
        false -> S8
    end,
    S10 = case maps:is_key("rt_d_simd_atom_k", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_simd_atom_k",
                xa_air_rt_w1d_splats32_rev([96, 59, 211], nil),
                Visited,
                al_car(S9),
                al_cdr(S9)
            );
        false -> S9
    end,
    S11 = case maps:is_key("rt_d_bit32", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_bit32",
                xa_air_rt_w1d_u32s_to_le(
                    [
                        1,
                        2,
                        4,
                        8,
                        16,
                        32,
                        64,
                        128,
                        256,
                        512,
                        1024,
                        2048,
                        4096,
                        8192,
                        16384,
                        32768,
                        65536,
                        131072,
                        262144,
                        524288,
                        1048576,
                        2097152,
                        4194304,
                        8388608,
                        16777216,
                        33554432,
                        67108864,
                        134217728,
                        268435456,
                        536870912,
                        1073741824,
                        2147483648
                    ]
                ),
                Visited,
                al_car(S10),
                al_cdr(S10)
            );
        false -> S10
    end,
    S12 = case maps:is_key("rt_d_hmac_consts", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_hmac_consts",
                [
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    54,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    92,
                    128,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    0,
                    3,
                    0
                ],
                Visited,
                al_car(S11),
                al_cdr(S11)
            );
        false -> S11
    end,
    S13 = case maps:is_key("rt_d_crc32c_s8", Visited) of
        true ->
            xa_comp_rt_add_raw(
                "rt_d_crc32c_s8",
                xa_air_rt_w1d_crc32c_s8_bytes(),
                Visited,
                al_car(S12),
                al_cdr(S12)
            );
        false -> S12
    end,
    case maps:is_key("rt_d_mask8_idx", Visited) of
        true -> xa_comp_rt_add_raw("rt_d_mask8_idx", xa_air_rt_w1d_mask8_bytes(), Visited, al_car(S13), al_cdr(S13));
        false -> S13
    end.

%% Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order.
% local
xa_comp_rt_live_w1d_subs(Visited, Acc, Em) ->
    S0 = case maps:is_key("rt_d_simd_html", Visited) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_html_data(), nil, Visited, nil, Acc, Em);
        false -> al_cons(Acc, Em)
    end,
    S1 = xa_comp_rt_live_from_forms(
        [
            [data, "rt_d_aead_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
            [data, "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
            [data, "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
            [data, "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
            [data, "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"],
            [data, "rt_d_aes256_ecb_bad_blk", "string", "AES-256-ECB: block must be 16 bytes\n"],
            [data, "rt_d_aes128_dec_bad_key", "string", "AES-128-ECB-decrypt: key must be 16 bytes\n"],
            [data, "rt_d_aes128_dec_bad_blk", "string", "AES-128-ECB-decrypt: block must be 16 bytes\n"],
            [data, "rt_d_aes256_dec_bad_key", "string", "AES-256-ECB-decrypt: key must be 32 bytes\n"],
            [data, "rt_d_aes256_dec_bad_blk", "string", "AES-256-ECB-decrypt: block must be 16 bytes\n"],
            [data, "rt_d_aes128_cbc_bad_key", "string", "AES-128-CBC-MAC: key must be 16 bytes\n"],
            [data, "rt_d_aes128_cbc_bad_iv", "string", "AES-128-CBC-MAC: iv must be 16 bytes\n"],
            [
                data,
                "rt_d_aes128_cbc_bad_blks",
                "string",
                "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
            ],
            [data, "rt_d_aes128_ctr_bad_key", "string", "AES-128-CTR32BE: key must be 16 bytes\n"],
            [data, "rt_d_aes128_ctr_bad_iv", "string", "AES-128-CTR32BE: iv must be 16 bytes\n"],
            [data, "rt_d_aead_too_long", "string", "AEAD: plaintext exceeds the per-nonce length limit\n"],
            [data, "rt_d_aes_rcon", "raw", [1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]]
        ],
        nil,
        Visited,
        nil,
        al_car(S0),
        al_cdr(S0)
    ),
    S2 = case (maps:is_key("rt_d_keccak_rc", Visited) orelse
        maps:is_key("rt_d_keccak_bad", Visited) orelse
        maps:is_key("rt_d_pqc_hw_flags", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_keccak_data(), nil, Visited, nil, al_car(S1), al_cdr(S1));
        false -> S1
    end,
    S3 = case (maps:is_key("rt_d_mldsa_zeta", Visited) orelse
        maps:is_key("rt_d_mlkem_zeta", Visited) orelse
        maps:is_key("rt_d_pq_ntt_aux", Visited) orelse
        maps:is_key("rt_d_pq_mul_zeta", Visited) orelse
        maps:is_key("rt_d_pq_ntt_bad", Visited) orelse
        maps:is_key("rt_d_pq_mul_bad", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_pq_data(), nil, Visited, nil, al_car(S2), al_cdr(S2));
        false -> S2
    end,
    S4 = case (maps:is_key("rt_d_sha512_k", Visited) orelse
        maps:is_key("rt_d_sha512_iv", Visited) orelse
        maps:is_key("rt_d_sha384_iv", Visited) orelse
        maps:is_key("rt_d_sha512_hw_flags", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha512_data(), nil, Visited, nil, al_car(S3), al_cdr(S3));
        false -> S3
    end,
    S5 = case (maps:is_key("rt_d_ecc_hw_flags", Visited) orelse maps:is_key("rt_d_ecc_bad", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_ecc_data(), nil, Visited, nil, al_car(S4), al_cdr(S4));
        false -> S4
    end,
    S6 = case (maps:is_key("rt_d_blake2b_iv", Visited) orelse maps:is_key("rt_d_blake2b_bad", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_blake2b_data(), nil, Visited, nil, al_car(S5), al_cdr(S5));
        false -> S5
    end,
    S7 = case maps:is_key("rt_d_sha1_iv", Visited) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_sha1_data(), nil, Visited, nil, al_car(S6), al_cdr(S6));
        false -> S6
    end,
    S8 = case maps:is_key("rt_d_hmac_sha256_bad_st", Visited) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_hmac_data(), nil, Visited, nil, al_car(S7), al_cdr(S7));
        false -> S7
    end,
    S9 = case (maps:is_key("rt_d_modexp_hw_flags", Visited) orelse maps:is_key("rt_d_modexp_bad", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_modexp_data(), nil, Visited, nil, al_car(S8), al_cdr(S8));
        false -> S8
    end,
    case (maps:is_key("rt_d_sslot_hdr", Visited) orelse maps:is_key("rt_d_sslot_bad", Visited)) of
        true -> xa_comp_rt_live_from_forms(xa_air_rt_w1d_siv_data(), nil, Visited, nil, al_car(S9), al_cdr(S9));
        false -> S9
    end.

%% Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order.
% local
xa_comp_rt_live_w1d(Visited, Acc, Em) ->
    S0 = xa_comp_rt_live_w1d_raws(Visited, Acc, Em),
    S1 = xa_comp_rt_live_from_forms(
        [
            [data, "rt_d_msg_not_map", "string", "Expected map\n"],
            [data, "rt_d_msg_not_slice", "string", "Expected slice\n"],
            [data, "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"],
            [
                data,
                "rt_d_msg_i32_rng",
                "string",
                "i32 element out of range (expected -2147483648..2147483647)\n"
            ],
            [data, "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"],
            [data, "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"],
            [data, "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"],
            [data, "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"],
            [data, "rt_d_msg_map_odd", "string", "map expects even number of key/value arguments\n"],
            [data, "rt_d_fmt_map_pfx", "string", "#<map:"],
            [data, "rt_d_fmt_pid_pfx", "string", "#<pid:"],
            [data, "rt_d_fmt_fut", "string", "#<future>"],
            [data, "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"],
            [data, "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"],
            [data, "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"],
            [data, "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"],
            [data, "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"],
            [data, "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "],
            [data, "rt_d_fmt_gt", "string", ">"],
            [data, "rt_d_fmt_squote", "string", "'"],
            [data, "rt_d_fmt_dotch", "string", "."],
            [data, "rt_d_fmt_bar", "string", "|"],
            [data, "rt_d_fmt_esc_nl", "string", "\\n"],
            [data, "rt_d_fmt_esc_tab", "string", "\\t"],
            [data, "rt_d_fmt_esc_cr", "string", "\\r"],
            [data, "rt_d_w1d_io", "string", "File I/O error\n"]
        ],
        nil,
        Visited,
        nil,
        al_car(S0),
        al_cdr(S0)
    ),
    xa_comp_rt_live_w1d_subs(Visited, al_car(S1), al_cdr(S1)).

%% Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector.
% local
xa_comp_rt_rtds_complete_p(Rtds, Em, HasFfiP) ->
    case (Rtds =:= nil orelse Rtds =:= []) of
        true -> true;
        false ->
            Lbl = al_car(Rtds),
            case (maps:is_key(Lbl, Em) orelse
                (Lbl =:= "rt_d_sym_t") orelse
                al_truthy(string_eq_at(Lbl, 0, "rt_d_lib_")) orelse
                ((not al_truthy(HasFfiP)) andalso al_truthy(xa_air_rt_pal_ffi_str_p(Lbl)))) of
                true -> xa_comp_rt_rtds_complete_p(al_cdr(Rtds), Em, HasFfiP);
                false -> nil
            end
    end.

%% Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
%% table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
xa_comp_rt_live_data_select(Visited) ->
    Sc = xa_comp_rt_scan_visited(maps:keys(Visited), 0, nil),
    Gm = al_car(Sc),
    Rtds = al_cdr(Sc),
    S0 = xa_comp_rt_live_from_forms(xa_air_rt_core_data(), nil, Visited, nil, nil, #{}),
    S1 = case ((Gm band 1) =:= 0) of
        true -> S0;
        false -> xa_comp_rt_live_w1n(Visited, al_car(S0), al_cdr(S0))
    end,
    S2 = xa_comp_rt_live_w1d(Visited, al_car(S1), al_cdr(S1)),
    S3 = case ((Gm band 2) =:= 0) of
        true -> S2;
        false -> xa_comp_rt_live_from_forms(xa_air_rt_w1s_data(), nil, Visited, nil, al_car(S2), al_cdr(S2))
    end,
    S4 = case ((Gm band 4) =:= 0) of
        true -> S3;
        false -> xa_comp_rt_live_from_forms(xa_air_rt_w1f_data(), nil, Visited, nil, al_car(S3), al_cdr(S3))
    end,
    S5 = case ((Gm band 8) =:= 0) of
        true -> S4;
        false -> xa_comp_rt_live_from_forms(xa_air_rt_w1u_data(), nil, Visited, nil, al_car(S4), al_cdr(S4))
    end,
    S6 = xa_comp_rt_live_from_forms(xa_air_rt_w2s_data(), nil, Visited, nil, al_car(S5), al_cdr(S5)),
    S7 = case ((Gm band 16) =:= 0) of
        true -> S6;
        false -> xa_comp_rt_live_from_forms(xa_air_rt_w2p_data(), nil, Visited, nil, al_car(S6), al_cdr(S6))
    end,
    HasFfiP = (not ((Gm band 32) =:= 0)),
    S8 = case al_truthy(HasFfiP) of
        true ->
            Pal = xa_air_rt_pal_data(),
            PalM = xa_air_m4b_static_pal_labels(Pal),
            xa_comp_rt_live_from_forms(Pal, PalM, Visited, true, al_car(S7), al_cdr(S7));
        false -> S7
    end,
    case al_truthy(xa_comp_rt_rtds_complete_p(Rtds, al_cdr(S8), HasFfiP)) of
        true -> lists:reverse(al_car(S8));
        false ->
            Pal_1 = xa_air_rt_pal_data(),
            xa_air_rt_live_data_forms(
                xa_air_rt_full_data_forms_pal(Pal_1),
                xa_air_m4b_static_pal_labels(Pal_1),
                Visited,
                nil
            )
    end.

%% Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets.
xa_comp_rt_build_tmpl_tasks(Bmap, K, Nworkers, Id0, IdStep, Cmodw, Tmpl, CollectBcP, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Task = [(Id0 + ((K + 1) * IdStep)), lists:reverse(xa_sb_get_val(K, Bmap)), Cmodw, Tmpl, CollectBcP],
            xa_comp_rt_build_tmpl_tasks(
                Bmap,
                al_wrap((K + 1)),
                Nworkers,
                Id0,
                IdStep,
                Cmodw,
                Tmpl,
                CollectBcP,
                al_cons(Task, Acc)
            )
    end.

%% Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
%% preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
%% `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
%% Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
xa_air_par_lower_compile_rt(Rforms, TargetS, Sigs, BcloTbl, ModData, FnLblMap, DataMap, Cmod, Sst0, Tmpl) ->
    N = xa_list_len(Rforms),
    case ((N >= 1) andalso al_null(xa_cmod_sandbox_p(Cmod))) of
        true ->
            Cmodp = xa_air_preintern_data_loop(ModData, Cmod),
            Nworkers = case (N >= 48) of
                true -> 8;
                false -> 1
            end,
            Id0 = xa_cmod_xcmid(Cmodp),
            Starts = xa_comp_rt_tmpl_starts(Rforms, Tmpl, Cmodp, nil),
            case (not (Starts =:= nil orelse Starts =:= [])) of
                true ->
                    Tmpl1 = xa_comp_tmpl_materialize_pieces(Tmpl, Starts),
                    Bmap = xa_air_rr_deal_loop(Starts, 0, Nworkers, #{}),
                    Pos0 = al_car(Sst0),
                    Pad0 = xa_align32_pad(Pos0),
                    Pos0a = al_wrap((Pos0 + Pad0)),
                    Acc0a = xa_push_nops(Pad0, al_nth(2, Sst0)),
                    CmodEmpty = xa_cmod_upd(
                        Cmodp,
                        ':code',
                        nil,
                        ':cold',
                        nil,
                        ':lams',
                        nil,
                        ':symord',
                        nil,
                        ':strord',
                        nil,
                        ':bigord',
                        nil,
                        ':quos',
                        nil,
                        ':data',
                        nil
                    ),
                    CollectBcP = (not (BcloTbl =:= nil orelse BcloTbl =:= [])),
                    Sr = xa_comp_rt_stream_buckets(
                        Bmap,
                        0,
                        Nworkers,
                        Id0,
                        Cmodp,
                        CmodEmpty,
                        Tmpl1,
                        4194304,
                        Pos0a,
                        al_nth(1, Sst0),
                        Acc0a,
                        xa_cmod_xcmcold(Cmodp),
                        xa_cmod_xcmsyms(Cmodp),
                        xa_cmod_xcmsymord(Cmodp),
                        xa_cmod_xcmstrs(Cmodp),
                        xa_cmod_xcmstrord(Cmodp),
                        xa_cmod_xcmbigs(Cmodp),
                        xa_cmod_xcmbigord(Cmodp),
                        xa_cmod_xcmquos(Cmodp),
                        xa_cmod_xcmdata(Cmodp),
                        CollectBcP,
                        nil
                    ),
                    [
                        al_nth(0, Sr),
                        al_nth(1, Sr),
                        case al_truthy(CollectBcP) of
                            true -> xa_air_rr_unchunk_loop(al_nth(2, Sr), 0, N, Nworkers, nil);
                            false -> nil
                        end
                    ];
                false ->
                    Cmodw = xa_air_strip_cmod_worker(Cmodp, xa_cmod_xcmprof(Cmodp)),
                    TmplFull = case (Tmpl =:= nil orelse Tmpl =:= []) of
                        true -> nil;
                        false -> xa_comp_tmpl_materialize_all(Tmpl)
                    end,
                    FullForms = xa_air_rt_full_merged_forms(),
                    Sigs1 = case (Sigs =:= nil orelse Sigs =:= []) of
                        true -> xa_air_rt_scan_mod_sigs(FullForms, xa_air_rt_default_sigs());
                        false -> Sigs
                    end,
                    Flm1 = case (Sigs =:= nil orelse Sigs =:= []) of
                        true -> xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(FullForms, #{}));
                        false -> FnLblMap
                    end,
                    Dm1 = case (DataMap =:= nil orelse DataMap =:= []) of
                        true -> xa_be_x64_build_data_map_loop(ModData, #{});
                        false -> DataMap
                    end,
                    Tasks = xa_air_split_chunks_rr(
                        xa_air_rt_named_forms(Rforms),
                        Nworkers,
                        Id0,
                        10000000,
                        Cmodw,
                        Flm1,
                        Dm1,
                        Sigs1,
                        [TargetS, BcloTbl, TmplFull, xa_air_rt_fpre_table()]
                    ),
                    ResVec = case (Nworkers =:= 1) of
                        true -> al_vec([xa_air_par_rt_lower_compile_chunk(al_at(Tasks, 0))]);
                        false -> pmap_vec(fun xa_air_par_rt_lower_compile_chunk/1, Tasks)
                    end,
                    Pos0_1 = al_car(Sst0),
                    Pad0_1 = xa_align32_pad(Pos0_1),
                    Pos0a_1 = al_wrap((Pos0_1 + Pad0_1)),
                    Acc0a_1 = xa_push_nops(Pad0_1, al_nth(2, Sst0)),
                    Mpr = xa_par_merge_chunks_opts(
                        ResVec,
                        0,
                        Cmodp,
                        4194304,
                        Pos0a_1,
                        al_nth(1, Sst0),
                        Acc0a_1,
                        xa_cmod_xcmcold(Cmodp),
                        xa_cmod_xcmsyms(Cmodp),
                        xa_cmod_xcmsymord(Cmodp),
                        xa_cmod_xcmstrs(Cmodp),
                        xa_cmod_xcmstrord(Cmodp),
                        xa_cmod_xcmbigs(Cmodp),
                        xa_cmod_xcmbigord(Cmodp),
                        xa_cmod_xcmquos(Cmodp),
                        xa_cmod_xcmdata(Cmodp),
                        true
                    ),
                    [
                        al_car(Mpr),
                        al_cdr(Mpr),
                        case (BcloTbl =:= nil orelse BcloTbl =:= []) of
                            true -> nil;
                            false -> xa_air_rr_unchunk_loop(xa_air_rr_chunk_vecs_loop(ResVec, 0, nil), 0, N, Nworkers, nil)
                        end
                    ]
            end;
        false ->
            FullForms_1 = case (Sigs =:= nil orelse Sigs =:= []) of
                true -> xa_air_rt_full_merged_forms();
                false -> nil
            end,
            Sigs1_1 = case (Sigs =:= nil orelse Sigs =:= []) of
                true -> xa_air_rt_scan_mod_sigs(FullForms_1, xa_air_rt_default_sigs());
                false -> Sigs
            end,
            Flm1_1 = case (Sigs =:= nil orelse Sigs =:= []) of
                true -> xa_air_rt_add_tramp_lbls(xa_air_rt_hdr_lbl_loop(FullForms_1, #{}));
                false -> FnLblMap
            end,
            Dm1_1 = case (DataMap =:= nil orelse DataMap =:= []) of
                true -> xa_be_x64_build_data_map_loop(ModData, #{});
                false -> DataMap
            end,
            Res = xa_air_par_rt_lower_compile_loop(
                xa_air_rt_named_forms(Rforms),
                TargetS,
                Sigs1_1,
                BcloTbl,
                Flm1_1,
                Dm1_1,
                Cmod,
                Sst0,
                nil,
                xa_air_ra_target_x64(),
                nil,
                nil
            ),
            [al_car(Res), al_nth(1, Res), al_nth(3, Res)]
    end.

%% Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions.
xa_air_par_vhl_list(Fns, DataKinds, Vctx, Acc) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Afn1 = xa_air_opt_h_fn_dk(al_car(Fns), DataKinds),
            _Vr1 = case (Vctx =:= nil orelse Vctx =:= []) of
                true -> nil;
                false ->
                    Vr = xa_air_v_verify_fn_opts(Afn1, al_nth(0, Vctx), al_nth(1, Vctx), al_nth(2, Vctx), nil),
                    case al_null(al_car(Vr)) of
                        true -> error(xa_air_drv_join_errs(al_nth(1, Vr), ""));
                        false -> nil
                    end
            end,
            Afn2 = xa_air_h2l_fn_with_data(Afn1, DataKinds),
            Afn3 = xa_air_opt_l_fn(Afn2),
            xa_air_par_vhl_list(al_cdr(Fns), DataKinds, Vctx, al_cons(Afn3, Acc))
    end.

%% Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution.
xa_air_split_chunks_loop(Items, K, Nworkers, Q, R, Id0, IdStep, A1, A2, A3, A4, A5, Acc) ->
    case (K >= Nworkers) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ck = (Q + case (K < R) of
    true -> 1;
    false -> 0
end),
            Pr = xa_take_drop(Items, Ck, nil),
            Task = [(Id0 + ((K + 1) * IdStep)), al_car(Pr), A1, A2, A3, A4, A5],
            xa_air_split_chunks_loop(
                al_cdr(Pr),
                (K + 1),
                Nworkers,
                Q,
                R,
                Id0,
                IdStep,
                A1,
                A2,
                A3,
                A4,
                A5,
                al_cons(Task, Acc)
            )
    end.

%% Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data.
xa_air_par_lower_chunk(Task) ->
    BaseDid = al_nth(0, Task),
    ChunkDefs = al_nth(1, Task),
    FnSigs = al_nth(2, Task),
    TopFn = al_nth(3, Task),
    PureCloP = al_nth(4, Task),
    St0 = xa_air_l_mk_st(FnSigs, #{}, nil, BaseDid),
    St0a = xa_air_l_st_set_opts(St0, PureCloP, nil, nil, TopFn),
    xa_air_l_lower_defs_loop(ChunkDefs, St0a, nil).

%% Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error.
xa_air_merge_lower_chunks(ResVec, Idx, FaccRev, DaccRev) ->
    case (Idx >= al_len(ResVec)) of
        true -> al_cons(lists:reverse(FaccRev), lists:reverse(DaccRev));
        false ->
            Cr = al_at(ResVec, Idx),
            case al_truthy(xa_air_err_p(Cr)) of
                true -> error(al_cdr(Cr));
                false ->
                    Payload = al_cdr(Cr),
                    xa_air_merge_lower_chunks(
                        ResVec,
                        al_wrap((Idx + 1)),
                        xa_rev_prepend(al_car(Payload), FaccRev),
                        xa_rev_prepend(al_cdr(Payload), DaccRev)
                    )
            end
    end.

%% Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`.
xa_air_top_fn_p(Fname, TopFn, Funs) ->
    case (Fname =:= TopFn) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_null(xa_sb_get(Fname, Funs)) of
                true ->
                    begin
                        Pfx = ("__air_lam_" ++ (TopFn ++ "_")),
                        Pl = al_len(Pfx),
                        ((al_len(Fname) >= Pl) andalso (al_sub(Fname, 0, Pl) =:= Pfx))
                    end;
                false -> nil
            end
    end.

%% Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`.
xa_air_split_top_fn(Funcs, TopFn, Funs, NonAcc, TopAcc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(lists:reverse(NonAcc), lists:reverse(TopAcc));
        false ->
            Afn = al_car(Funcs),
            case (al_truthy(xa_air_top_fn_p(xa_air_fn_name(Afn), TopFn, Funs)) orelse
                (xa_air_fn_bt_owner(Afn, Funs) =:= TopFn)) of
                true -> xa_air_split_top_fn(al_cdr(Funcs), TopFn, Funs, NonAcc, al_cons(Afn, TopAcc));
                false -> xa_air_split_top_fn(al_cdr(Funcs), TopFn, Funs, al_cons(Afn, NonAcc), TopAcc)
            end
    end.

%% Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation.
xa_air_split_top_defs(Defs, TopFn, NonAcc, TopAcc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(lists:reverse(NonAcc), lists:reverse(TopAcc));
        false ->
            D = al_car(Defs),
            case (al_nth(0, D) =:= TopFn) of
                true -> xa_air_split_top_defs(al_cdr(Defs), TopFn, NonAcc, al_cons(D, TopAcc));
                false -> xa_air_split_top_defs(al_cdr(Defs), TopFn, al_cons(D, NonAcc), TopAcc)
            end
    end.

%% Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`.
xa_air_compile_top_irs(Funcs, FnLblMap, DataMap, Cmod, FastRaP, Acc) ->
    case (Funcs =:= nil orelse Funcs =:= []) of
        true -> al_cons(Cmod, lists:reverse(Acc));
        false ->
            Res = xa_be_x64_compile_fn_opts(
                al_car(Funcs),
                FnLblMap,
                DataMap,
                Cmod,
                FastRaP,
                (not al_null(xa_cmod_sandbox_p(Cmod)))
            ),
            case al_truthy(xa_air_err_p(Res)) of
                true -> error(al_cdr(Res));
                false ->
                    Payload = al_cdr(Res),
                    IrList = al_nth(0, Payload),
                    NewCmod = al_nth(1, Payload),
                    xa_air_compile_top_irs(
                        al_cdr(Funcs),
                        FnLblMap,
                        DataMap,
                        xa_cmod_upd(NewCmod, ':code', nil),
                        FastRaP,
                        al_cons(xa_peephole_for_mod(IrList, NewCmod), Acc)
                    )
            end
    end.

%% Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`.
xa_air_stream_irs(Irs, Sst) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Sst;
        false -> xa_air_stream_irs(al_cdr(Irs), xa_stream_add_fn_ir(al_car(Irs), 4194304, Sst))
    end.

%% Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`.
xa_air_merge_chunk_cmod(Cres, Mod) ->
    Csyms = al_nth(6, Cres),
    Cstrs = al_nth(7, Cres),
    Cbigs = al_nth(8, Cres),
    xa_cmod_upd(
        Mod,
        ':code',
        nil,
        ':cold',
        xa_append_fast(al_nth(5, Cres), xa_cmod_xcmcold(Mod)),
        ':id',
        (xa_cmod_xcmid(Mod) + 10000000),
        ':syms',
        xa_par_merge_intern_map(Csyms, xa_cmod_xcmsyms(Mod)),
        ':symord',
        xa_append_fast(Csyms, xa_cmod_xcmsymord(Mod)),
        ':strs',
        xa_par_merge_intern_map(Cstrs, xa_cmod_xcmstrs(Mod)),
        ':strord',
        xa_append_fast(Cstrs, xa_cmod_xcmstrord(Mod)),
        ':bigs',
        xa_par_merge_intern_map(Cbigs, xa_cmod_xcmbigs(Mod)),
        ':bigord',
        xa_append_fast(Cbigs, xa_cmod_xcmbigord(Mod)),
        ':quos',
        xa_append_fast(al_nth(9, Cres), xa_cmod_xcmquos(Mod)),
        ':data',
        xa_append_fast(al_nth(10, Cres), xa_cmod_xcmdata(Mod)),
        ':dbg',
        xa_dws_merge_dbg(
            xa_cmod_xcmdbg(Mod),
            case (xa_list_len(Cres) > 11) of
                true -> al_nth(11, Cres);
                false -> nil
            end
        )
    ).

%% Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`.
xa_air_append_chunk_code(Cres, Vbase, Sst) ->
    Pos0 = al_car(Sst),
    Pad0 = xa_align32_pad(Pos0),
    Pos0a = al_wrap((Pos0 + Pad0)),
    Acc0a = xa_push_nops(Pad0, al_nth(2, Sst)),
    Cpos = al_nth(0, Cres),
    Plen = al_nth(1, Cres),
    Pvec = al_nth(2, Cres),
    Rels = al_nth(3, Cres),
    Sdefs = al_nth(4, Cres),
    Cvbase = al_wrap((Vbase + Pos0a)),
    Gtbl1 = xa_par_shift_defs(Sdefs, Cvbase, al_nth(1, Sst)),
    Acc1 = case (Plen =:= 0) of
        true -> Acc0a;
        false -> al_cons(al_vec([Pvec, Plen, Rels, Cvbase]), Acc0a)
    end,
    [al_wrap((Pos0a + Cpos)), Gtbl1, Acc1].

%% Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_full_prof(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn) ->
    xa_be_a64_build_elf_from_air_opts(Forms, CapsStr, Shk, Prof, Pure, O2, Contracts, TraceFn).

%% Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_full(Forms, CapsStr, Shk, Pure, O2) ->
    xa_be_a64_build_elf_from_air(Forms, CapsStr, Shk, Pure, O2).

%% Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_o0(Forms) ->
    xa_be_a64_build_elf_from_cmod(
        xa_air_prep_cmod_opts(Forms, "all", true, nil, true, nil, nil, nil, true),
        o0
    ).

%% Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_packed(Forms) ->
    xa_be_a64_compile_elf_packed(Forms).

%% Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_eval(Forms) ->
    xa_be_a64_compile_elf_eval(Forms).

%% Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf_o2(Forms) ->
    xa_compile_air_a64_to_elf_full(Forms, "all", true, true, true).

%% Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list).
% !caps: (!jit !io !try)
xa_compile_air_a64_to_elf(Forms) ->
    Packed = xa_compile_air_a64_to_elf_packed(Forms),
    xa_chunks_to_hex_safe(al_cdr(Packed)).

%% Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages.
xa_air_m4b_data_tstr(Lbl, Sval, Acc) ->
    Slen = al_len(Sval),
    Rawlen = (17 + Slen),
    Pad8 = xa_align8_pad(Rawlen),
    Aligned = (Rawlen + Pad8),
    Hdr = ((Aligned * 256) + 16),
    Zpad = (1 + Pad8),
    xa_asm(Acc, align8(), label(Lbl), quad_data(Hdr), quad_data(Slen), ascii(Sval), zero_bytes(Zpad)).

%% Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`.
xa_air_m4b_data_bclos(Refs, Tbl, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> Acc;
        false ->
            Clbl = al_car(Refs),
            Hit = xa_sb_get(Clbl, Tbl),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> xa_air_m4b_data_bclos(al_cdr(Refs), Tbl, Acc);
                false ->
                    Spec = al_cdr(Hit),
                    Flbl = al_nth(0, Spec),
                    Arity = al_nth(1, Spec),
                    xa_air_m4b_data_bclos(al_cdr(Refs), Tbl, xa_rt_data_bclo(Clbl, Flbl, Arity, Acc))
            end
    end.

%% Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB).
% local
xa_air_m4b_data_eb_reg(Acc) ->
    xa_asm(
        Acc,
        align8(),
        label("rt_ext_bytes_default_reg"),
        ascii("TYBTXE2R"),
        quad_data(549755813889),
        quad_data(0),
        quad_data(1),
        quad_data(1),
        quad_data(536870912),
        quad_data(0),
        zero_bytes(24),
        quad_data(1),
        zero_bytes(40)
    ).

%% Emit a labeled zero-initialized byte block of size `n` in M4b `.data`.
xa_air_m4b_data_z(Lbl, N, Acc) ->
    xa_asm(Acc, label(Lbl), zero_bytes(N)).

%% True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
xa_air_m4b_rt_shani_needed_p(RtNames) ->
    ((not al_null(xa_sb_has_p("rt_w1d_sha256_block", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_w1d_sha_update", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_sha256_raw", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_hmac_sha256_raw", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_w1d_hmac_sha256_init_raw", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_w1d_hmac_sha256_mac_raw", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_w1d_sha256_midstate_raw", RtNames))) orelse
        (not al_null(xa_sb_has_p("rt_w1d_sha256_from_mid_raw", RtNames)))).

%% Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b.
xa_air_m4b_rt_data_scalars(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_rt_data_q("rt_cli_argc", 0, _Th1),
    _Th3 = xa_rt_data_q("rt_cli_argv", 0, _Th2),
    _Th4 = xa_rt_data_q("rt_cli_envp", 0, _Th3),
    _Th5 = xa_rt_data_q("rt_main_stk_limit", 0, _Th4),
    _Th6 = xa_rt_data_q("rt_const_frozen", 0, _Th5),
    _Th7 = xa_rt_data_q("rt_perm_lock", 0, _Th6),
    _Th8 = xa_rt_data_q("rt_perm_ptr", 0, _Th7),
    _Th9 = xa_rt_data_q("rt_perm_end", 0, _Th8),
    _Th10 = xa_rt_data_q("rt_sym_lock", 0, _Th9),
    _Th11 = xa_rt_data_q("rt_hash_seed", 0, _Th10),
    _Th12 = xa_rt_data_q("rt_semi_size", 33554432, _Th11),
    _Th13 = xa_rt_data_q("rt_multicore_active", 0, _Th12),
    _Th14 = xa_rt_data_q("rt_weak_swept", 0, _Th13),
    _Th15 = xa_rt_data_q("rt_node_id", 0, _Th14),
    _Th16 = xa_rt_data_q("rt_next_local_id", 2, _Th15),
    _Th17 = xa_rt_data_q("rt_ffi_handle_next_gen", 0, _Th16),
    _Th18 = xa_rt_data_q("rt_actor_lock", 0, _Th17),
    _Th19 = xa_rt_data_q("rt_mon_fl_lock", 0, _Th18),
    _Th20 = xa_rt_data_q("rt_mon_freelist", 0, _Th19),
    _Th21 = xa_rt_data_q("rt_msg_slab_lock", 0, _Th20),
    _Th22 = xa_rt_data_q("rt_msg_slab_head", 0, _Th21),
    _Th23 = xa_rt_data_q("rt_msg_slab_cnt", 0, _Th22),
    _Th24 = xa_rt_data_q("rt_xf_blk_lock", 0, _Th23),
    _Th25 = xa_air_m4b_data_z("rt_xf_blk_head", 40, _Th24),
    _Th26 = xa_air_m4b_data_z("rt_xf_blk_cnt", 40, _Th25),
    _Th27 = xa_rt_data_q("rt_dead_thr_lock", 0, _Th26),
    _Th28 = xa_rt_data_q("rt_dead_thr_head", 0, _Th27),
    _Th29 = xa_rt_data_q("rt_pool_lock", 0, _Th28),
    _Th30 = xa_rt_data_q("rt_pool_inited", 0, _Th29),
    _Th31 = xa_rt_data_q("rt_pool_nworkers", 0, _Th30),
    _Th32 = xa_rt_data_q("rt_pool_wake_seq", 0, _Th31),
    _Th33 = xa_rt_data_q("rt_pool_l0_lock", 0, _Th32),
    _Th34 = xa_rt_data_q("rt_pool_l0_job", 0, _Th33),
    _Th35 = xa_rt_data_q("rt_pool_l0_gen", 0, _Th34),
    _Th36 = xa_rt_data_q("rt_pool_l0_done", 0, _Th35),
    _Th37 = xa_rt_data_q("rt_pool_l0_scratch", 0, _Th36),
    _Th38 = xa_rt_data_q("rt_pool_l1_lock", 0, _Th37),
    _Th39 = xa_rt_data_q("rt_pool_l1_job", 0, _Th38),
    _Th40 = xa_rt_data_q("rt_pool_l1_done", 0, _Th39),
    _Th41 = xa_rt_data_q("rt_pool_l1_helpers", 0, _Th40),
    _Th42 = xa_rt_data_q("rt_pool_fut_lock", 0, _Th41),
    _Th43 = xa_rt_data_q("rt_pool_fut_ring", 0, _Th42),
    _Th44 = xa_rt_data_q("rt_pool_fut_head", 0, _Th43),
    _Th45 = xa_rt_data_q("rt_pool_fut_tail", 0, _Th44),
    _Th46 = xa_rt_data_q("rt_peer_lock", 0, _Th45),
    _Th47 = xa_rt_data_q("rt_listen_fd", -1, _Th46),
    _Th48 = xa_air_m4b_data_eb_reg(_Th47),
    _Th49 = xa_rt_data_q("rt_ext_bytes_reg_ptr", 0, _Th48),
    _Th50 = xa_rt_data_q("rt_ext_bytes_state", 0, _Th49),
    _Th51 = xa_rt_data_q("rt_mut_bytes_gen", 0, _Th50),
    _Th52 = xa_rt_data_q("rt_listen_port", 0, _Th51),
    _Th53 = xa_rt_data_q("rt_tcp_conn_cnt", 0, _Th52),
    _Th54 = xa_rt_data_q("rt_remote_pend", 0, _Th53),
    _Th55 = xa_rt_data_q("rt_cpend_next", 0, _Th54),
    _Th56 = xa_rt_data_q("rt_hs_next", 0, _Th55),
    _Th57 = xa_rt_data_q("rt_ux_fd_lock", 0, _Th56),
    _Th58 = xa_rt_data_q("rt_ux_fd_generation", 0, _Th57),
    _Th59 = xa_rt_data_q("rt_shm_generation", 0, _Th58),
    _Th60 = xa_rt_data_q("rt_proc_lock", 0, _Th59),
    _Th61 = xa_rt_data_q("rt_proc_generation", 0, _Th60),
    _Th62 = xa_rt_data_q("rt_rl_stdin_poison", 0, _Th61),
    _Th63 = xa_rt_data_q("rt_media_hw_flags", 0, _Th62),
    _Th64 = xa_rt_data_q("rt_opt_sbworker", 0, _Th63),
    _Th65 = xa_rt_data_q("m4b_opt_call_cstr", 0, _Th64),
    _Th66 = xa_rt_data_q("m4b_opt_out_cstr", 0, _Th65),
    _Th67 = xa_rt_data_q("m4b_opt_outelf_cstr", 0, _Th66),
    _Th68 = xa_rt_data_q("m4b_opt_outelfhex_cstr", 0, _Th67),
    _Th69 = xa_rt_data_q("m4b_opt_jit_cstr", 0, _Th68),
    _Th70 = xa_rt_data_q("m4b_opt_bench", 0, _Th69),
    _Th71 = xa_rt_data_q("m4b_opt_gcstats", 0, _Th70),
    _Th72 = xa_rt_data_q("m4b_opt_raw", 0, _Th71),
    _Th73 = xa_rt_data_q("m4b_opt_fmtprog", 0, _Th72),
    _Th74 = xa_rt_data_q("m4b_opt_profile", 0, _Th73),
    _Th75 = xa_rt_data_q("m4b_opt_profjson", 0, _Th74),
    _Th76 = xa_rt_data_q("m4b_opt_compd", 0, _Th75),
    _Th77 = xa_rt_data_q("m4b_opt_rinit", 0, _Th76),
    _Th78 = xa_rt_data_q("m4b_opt_rstep", 0, _Th77),
    _Th79 = xa_rt_data_q("m4b_opt_rreply", 0, _Th78),
    _Th80 = xa_rt_data_q("m4b_opt_tsep", 0, _Th79),
    _Th81 = xa_rt_data_q("m4b_opt_sfile", 0, _Th80),
    _Th82 = xa_air_m4b_rt_data_fpx_flags(_Th81),
    _Th83 = xa_rt_data_q("rt_has_sha_ni", 0, _Th82),
    _Th84 = xa_rt_data_q("rt_has_sse42", 0, _Th83),
    _Th85 = xa_rt_data_q("rt_nur_rsv_base", 0, _Th84),
    _Th86 = xa_rt_data_q("rt_nur_rsv_end", 0, _Th85),
    xa_rt_data_q("rt_arena_epoch_gen", 0, _Th86).

%% Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align.
xa_air_m4b_rt_data_cstrs(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_rt_data_packed_cstr("m4b_str_t_raw", "t", _Th1),
    _Th3 = xa_rt_data_packed_cstr("m4b_str_ok_raw", "ok", _Th2),
    _Th4 = xa_rt_data_packed_cstr("m4b_str_err_raw", "err", _Th3),
    _Th5 = xa_rt_data_packed_cstr("m4b_cstr_xa_cli_main", "xa-cli-main", _Th4),
    _Th6 = xa_rt_data_packed_cstr(
        "m4b_msg_init_oom",
        "Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
        _Th5
    ),
    _Th7 = xa_rt_data_packed_cstr("m4b_fl_dashdash", "--", _Th6),
    _Th8 = xa_rt_data_packed_cstr("m4b_fl_gcsize", "--gc-size", _Th7),
    _Th9 = xa_rt_data_packed_cstr("m4b_fl_gcthresh", "--gc-thresh", _Th8),
    _Th10 = xa_rt_data_packed_cstr("m4b_fl_gcs", "-s", _Th9),
    _Th11 = xa_rt_data_packed_cstr("m4b_fl_sbworker", "--sandbox-worker", _Th10),
    _Th12 = xa_rt_data_packed_cstr("m4b_fl_call", "--call", _Th11),
    _Th13 = xa_rt_data_packed_cstr("m4b_fl_arg", "--arg", _Th12),
    _Th14 = xa_rt_data_packed_cstr("m4b_fl_intarg", "--int-arg", _Th13),
    _Th15 = xa_rt_data_packed_cstr("m4b_fl_args", "--args", _Th14),
    _Th16 = xa_rt_data_packed_cstr("m4b_fl_filearg", "--file-arg", _Th15),
    _Th17 = xa_rt_data_packed_cstr("m4b_fl_filearg2", "--file-arg2", _Th16),
    _Th18 = xa_rt_data_packed_cstr("m4b_fl_alnfilearg", "--aln-file-arg", _Th17),
    _Th19 = xa_rt_data_packed_cstr("m4b_fl_alnmanifest", "--aln-manifest", _Th18),
    _Th20 = xa_rt_data_packed_cstr("m4b_fl_out", "--out", _Th19),
    _Th21 = xa_rt_data_packed_cstr("m4b_fl_outelf", "--out-elf", _Th20),
    _Th22 = xa_rt_data_packed_cstr("m4b_fl_outelfhex", "--out-elf-hex", _Th21),
    _Th23 = xa_rt_data_packed_cstr("m4b_fl_jitaln", "--jit-aln", _Th22),
    _Th24 = xa_rt_data_packed_cstr("m4b_fl_bench", "--bench", _Th23),
    _Th25 = xa_rt_data_packed_cstr("m4b_fl_gcstats", "--gc-stats", _Th24),
    _Th26 = xa_rt_data_packed_cstr("m4b_fl_raw", "--raw", _Th25),
    _Th27 = xa_rt_data_packed_cstr("m4b_fl_fmtprog", "--format-program", _Th26),
    _Th28 = xa_rt_data_packed_cstr("m4b_fl_profile", "--profile", _Th27),
    _Th29 = xa_rt_data_packed_cstr("m4b_fl_profjson", "--profile-json", _Th28),
    _Th30 = xa_rt_data_packed_cstr("m4b_fl_compd", "--compile-daemon", _Th29),
    _Th31 = xa_rt_data_packed_cstr("m4b_fl_rinit", "--repl-init", _Th30),
    _Th32 = xa_rt_data_packed_cstr("m4b_fl_rstep", "--repl-step", _Th31),
    _Th33 = xa_rt_data_packed_cstr("m4b_fl_rreply", "--repl-reply", _Th32),
    _Th34 = xa_rt_data_packed_cstr("m4b_fl_tsep", "--turn-sep", _Th33),
    _Th35 = xa_rt_data_packed_cstr("m4b_fl_sfile", "--script-file", _Th34),
    _Th36 = xa_rt_data_packed_cstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", _Th35),
    _Th37 = xa_rt_data_packed_cstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", _Th36),
    _Th38 = xa_rt_data_packed_cstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", _Th37),
    _Th39 = xa_rt_data_packed_cstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", _Th38),
    _Th40 = xa_rt_data_packed_cstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", _Th39),
    _Th41 = xa_rt_data_packed_cstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", _Th40),
    _Th42 = xa_air_m4b_data_tstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", _Th41),
    _Th43 = xa_air_m4b_data_tstr("m4b_msg_sb_try", "xa-try is not available inside a sandbox", _Th42),
    _Th44 = xa_air_m4b_data_tstr("m4b_msg_bad_ret", "return-val outside catch-return\n", _Th43),
    _Th45 = xa_air_m4b_data_tstr("m4b_msg_bad_call", "Unknown exported function\n", _Th44),
    _Th46 = xa_air_m4b_data_tstr("m4b_msg_bad_cli", "Invalid CLI option\n", _Th45),
    _Th47 = xa_air_m4b_data_tstr("m4b_msg_nl", "\n", _Th46),
    _Th48 = xa_air_m4b_data_tstr("m4b_msg_dot", ".", _Th47),
    _Th49 = xa_air_m4b_data_tstr("m4b_msg_bench_pfx", "BENCH_MS=", _Th48),
    _Th50 = xa_air_m4b_data_tstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", _Th49),
    _Th51 = xa_air_m4b_data_tstr("m4b_msg_gc_peak", " PEAK_LIVE=", _Th50),
    _Th52 = xa_air_m4b_data_tstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", _Th51),
    _Th53 = xa_air_m4b_data_tstr("m4b_msg_gc_minor", " MINOR=", _Th52),
    _Th54 = xa_air_m4b_data_tstr("m4b_msg_gc_major", " MAJOR=", _Th53),
    xa_air_m4b_data_tstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", _Th54).

%% Reserve adjacent, independently addressable, file-backed feature flag words.
% local
xa_air_m4b_rt_data_fpx_flags(Acc) ->
    _Th1 = Acc,
    _Th2 = xa_rt_data_q("rt_has_avx2_fma", 0, _Th1),
    _Th3 = xa_rt_data_q("rt_has_f16c", 0, _Th2),
    _Th4 = xa_rt_data_q("rt_has_sse41", 0, _Th3),
    xa_rt_data_q("rt_has_avx512vl_dq", 0, _Th4).

%% Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
%% enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
xa_rt_detect_avx512_onto(Acc) ->
    xa_asm(
        Acc,
        label("m4b_detect_avx512vl_dq"),
        mov_rrip(0, "rt_has_avx2_fma"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_dn"),
        push(3),
        xor_rr(1, 1),
        xgetbv(),
        and_ri(0, 230),
        cmp_ri(0, 230),
        jcc_s("ne", ".Lm4b_a512_pop"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        shr_ri(3, 16),
        and_ri(3, 32771),
        cmp_ri(3, 32771),
        jcc_s("ne", ".Lm4b_a512_pop"),
        pop(3),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        label(".Lm4b_a512_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_a512_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_avx512"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_a512_lp"),
        ret(),
        label(".Lm4b_a512_pop"),
        pop(3),
        ret(),
        label(".Lm4b_a512_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_avx512vl_dq", 0),
        label(".Lm4b_a512_dn"),
        ret()
    ).

%% Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
xa_rt_detect_calls_onto(DetM, Acc) ->
    M = case (DetM =:= true) of
        true -> 3;
        false -> case is_number(DetM) of
            true -> DetM;
            false -> 0
        end
    end,
    A1 = case (not ((M band 1) =:= 0)) of
        true -> xa_asm(Acc, call("m4b_detect_sse41"));
        false -> Acc
    end,
    case (not ((M band 2) =:= 0)) of
        true -> xa_asm(A1, call("m4b_detect_avx512vl_dq"));
        false -> A1
    end.

%% Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
xa_rt_detect_defs_onto(DetM, Acc) ->
    M = case (DetM =:= true) of
        true -> 3;
        false -> case is_number(DetM) of
            true -> DetM;
            false -> 0
        end
    end,
    A1 = case (not ((M band 1) =:= 0)) of
        true -> xa_rt_detect_sse41_onto(Acc);
        false -> Acc
    end,
    case (not ((M band 2) =:= 0)) of
        true -> xa_rt_detect_avx512_onto(A1);
        false -> A1
    end.

%% Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
%% `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
xa_rt_detect_sse41_onto(Acc) ->
    xa_asm(
        Acc,
        label("m4b_detect_sse41"),
        push(3),
        mov_ri(0, 1),
        cpuid(),
        pop(3),
        test_ri(1, 524288),
        jcc_s("e", ".Lm4b_s41_dn"),
        mov_rrip(8, "rt_cli_envp"),
        cmp_ri(8, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        label(".Lm4b_s41_lp"),
        mov_rm(7, 8, 0),
        cmp_ri(7, 0),
        jcc_s("e", ".Lm4b_s41_ok"),
        add_ri(8, 8),
        lea_rip(6, "m4b_env_no_sse41"),
        call("m4b_cstr_eq"),
        cmp_ri(0, 0),
        jcc_s("e", ".Lm4b_s41_lp"),
        ret(),
        label(".Lm4b_s41_ok"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lm4b_s41_dn"),
        ret()
    ).

%% Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
%% `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
%% (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
xa_rt_x64_detect_sse41_onto(Acc) ->
    xa_asm(
        Acc,
        label("rt_x64_detect_sse41"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 1),
        jcc("b", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        cpuid(),
        test_ri(1, 524288),
        jcc("e", ".Lrt_det_sse41_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sse41", 0),
        label(".Lrt_det_sse41_done"),
        pop(3),
        ret(),
        label("rt_x64_detect_sha_ni"),
        push(3),
        mov_ri(0, 0),
        cpuid(),
        cmp_ri(0, 7),
        jcc("b", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        cpuid(),
        and_ri(1, 524800),
        cmp_ri(1, 524800),
        jcc("ne", ".Lrt_det_shani_done"),
        mov_ri(0, 7),
        xor_rr(1, 1),
        cpuid(),
        test_ri(3, 536870912),
        jcc("e", ".Lrt_det_shani_done"),
        mov_ri(0, 1),
        mov_ripr("rt_has_sha_ni", 0),
        label(".Lrt_det_shani_done"),
        pop(3),
        ret()
    ).

%% Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table.
xa_air_m4b_rt_jsym_strs(Syms, Idx, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            xa_air_m4b_rt_jsym_strs(
                al_cdr(Syms),
                (Idx + 1),
                xa_rt_data_cstr(("rt_js_" ++ al_str(Idx)), al_car(Syms), Acc)
            )
    end.

%% Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`.
xa_air_m4b_rt_jsym_ents(Syms, Idx, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> xa_asm(Acc, quad_data(0), quad_data(0));
        false ->
            Lbl = ("rt_js_" ++ al_str(Idx)),
            xa_asm(
                Acc,
                quad_label(Lbl),
                quad_label(al_car(Syms)),
                xa_air_m4b_rt_jsym_ents(al_cdr(Syms), (Idx + 1))
            )
    end.

%% Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
%% AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
xa_air_m4b_rt_symtab_onto(JitSyms, Acc) ->
    case (JitSyms =:= nil orelse JitSyms =:= []) of
        true -> xa_asm(Acc, align8(), label("rt_jit_symtab"), quad_data(0), quad_data(0));
        false ->
            Acc1 = xa_asm(Acc, label("rt_js_arch"), ascii("__xa_arch_x64_air"), zero_bytes(1), align8()),
            _Th1 = Acc1,
            _Th2 = xa_air_m4b_rt_jsym_strs(JitSyms, 0, _Th1),
            _Th3 = xa_asm_lbl("rt_jit_symtab", _Th2),
            _Th4 = xa_op1("quad-label", "rt_js_arch", _Th3),
            _Th5 = xa_op1("quad-data", 1, _Th4),
            xa_air_m4b_rt_jsym_ents(JitSyms, 0, _Th5)
    end.

%% Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper).
xa_asm_lbl(Nm, Acc) ->
    al_cons([0, Nm], Acc).

%% Record all string-named label definitions from an IR data list into an assembler label table.
xa_air_m4b_collect_data_lbls(Xs, Tbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Tbl;
        false ->
            F = al_car(Xs),
            case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= 0) andalso is_list(al_nth(1, F))) of
                true -> xa_air_m4b_collect_data_lbls(al_cdr(Xs), xa_lbl_put(al_nth(1, F), true, Tbl));
                false -> xa_air_m4b_collect_data_lbls(al_cdr(Xs), Tbl)
            end
    end.

%% Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`.
% local
xa_air_m4b_collect_rels_lbls(Rels, M) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> M;
        false ->
            Lbl = al_car(al_cdr(al_car(Rels))),
            xa_air_m4b_collect_rels_lbls(
                al_cdr(Rels),
                case is_list(Lbl) of
                    true -> xa_sb_put(Lbl, true, M);
                    false -> M
                end
            )
    end.

%% Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`.
xa_air_m4b_collect_codeacc_lbls(Codeacc, M) ->
    case (Codeacc =:= nil orelse Codeacc =:= []) of
        true -> M;
        false ->
            El = al_car(Codeacc),
            case (is_list(El) andalso El =/= []) of
                true -> Lbl = al_car(El),
                xa_air_m4b_collect_codeacc_lbls(
                    al_cdr(Codeacc),
                    case is_list(Lbl) of
                        true -> xa_sb_put(Lbl, true, M);
                        false -> M
                    end
                );
                false -> case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                    true -> xa_air_m4b_collect_codeacc_lbls(al_cdr(Codeacc), xa_air_m4b_collect_rels_lbls(al_at(El, 2), M));
                    false -> xa_air_m4b_collect_codeacc_lbls(al_cdr(Codeacc), M)
                end
            end
    end.

%% Collect all label names referenced by user data quad-label entries in `udata` into map `m`.
xa_air_m4b_collect_udata_lbls(Udata, M) ->
    case (Udata =:= nil orelse Udata =:= []) of
        true -> M;
        false ->
            It = al_car(Udata),
            case ((is_list(It) andalso It =/= []) andalso
                ((al_car(It) =:= 47) orelse (al_car(It) =:= "quad-label")) andalso
                is_list(al_nth(1, It))) of
                true -> xa_air_m4b_collect_udata_lbls(al_cdr(Udata), xa_sb_put(al_nth(1, It), true, M));
                false -> xa_air_m4b_collect_udata_lbls(al_cdr(Udata), M)
            end
    end.

%% True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
%% `rt_clo_*`, or `rt_jit_symtab`).
% local
xa_air_m4b_rt_data_keep_lbl_p(Nm, LiveLbls) ->
    case xa_sb_has_p(Nm, LiveLbls) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_rt_bss_buffer_p(Nm) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((Nm =:= "rt_jit_symtab") orelse ((al_len(Nm) >= 7) andalso (al_sub(Nm, 0, 7) =:= "rt_clo_")))
            end
    end.

%% Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`).
% local
xa_air_m4b_merge_align(PendAlign, It) ->
    case ((not (PendAlign =:= nil orelse PendAlign =:= [])) andalso (al_car(PendAlign) =:= 51)) of
        true -> PendAlign;
        false -> It
    end.

%% Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
%% the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
%% (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
% local
xa_air_m4b_shake_rt_data_loop(Xs, LiveLbls, Pin, Keep, PendAlign, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            Op = case (is_list(It) andalso It =/= []) of
                true -> al_car(It);
                false -> nil
            end,
            case ((Op =:= 50) orelse (Op =:= 51)) of
                true -> case (not (Pin =:= nil orelse Pin =:= [])) of
                    true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, Keep, nil, al_cons(It, Acc));
                    false ->
                        xa_air_m4b_shake_rt_data_loop(
                            al_cdr(Xs),
                            LiveLbls,
                            nil,
                            Keep,
                            xa_air_m4b_merge_align(PendAlign, It),
                            Acc
                        )
                end;
                false -> case (Op =:= 0) of
                    true -> Nm = al_nth(1, It),
                    AccA = case (PendAlign =:= nil orelse PendAlign =:= []) of
                        true -> Acc;
                        false -> al_cons(PendAlign, Acc)
                    end,
                    case (Pin =:= roots) of
                        true -> case (Nm =:= "rt_static_roots_end") of
                            true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, nil, nil, al_cons(It, AccA));
                            false -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA))
                        end;
                        false -> case (Pin =:= semi) of
                            true -> case (Nm =:= "rt_peer_lock") of
                                true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                false -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA))
                            end;
                            false -> case (Nm =:= "rt_static_roots_start") of
                                true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, roots, true, nil, al_cons(It, AccA));
                                false -> case (Nm =:= "rt_cli_argc") of
                                    true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, semi, true, nil, al_cons(It, AccA));
                                    false -> case al_truthy(xa_air_m4b_rt_data_keep_lbl_p(Nm, LiveLbls)) of
                                        true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, true, nil, al_cons(It, AccA));
                                        false -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, nil, nil, nil, Acc)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case al_truthy(Keep) of
                        true -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, true, PendAlign, al_cons(It, Acc));
                        false -> xa_air_m4b_shake_rt_data_loop(al_cdr(Xs), LiveLbls, Pin, nil, PendAlign, Acc)
                    end
                end
            end
    end.

%% Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table).
xa_air_m4b_rt_data_opts_tbl(BcloRefs, JitSyms, BcloTbl) ->
    _Th1 = xa_asm(
        nil,
        align8(),
        label("rt_static_roots_start"),
        label("rt_val_t"),
        quad_data(7),
        label("rt_val_empty_str"),
        quad_data(7),
        label("rt_user_cli_list"),
        quad_data(7),
        label("rt_cli_call_args"),
        quad_data(7),
        label("rt_ffi_state_root"),
        quad_data(7),
        label("rt_static_roots_end"),
        label("rt_str_empty"),
        quad_data(6160),
        quad_data(0),
        quad_data(0),
        label("m4b_bench_ts0"),
        zero_bytes(16),
        label("m4b_bench_ts1"),
        zero_bytes(16),
        label("rt_sym_buckets"),
        zero_bytes(8),
        label("rt_actor_buckets"),
        zero_bytes(8192),
        label("rt_pool_l0_inline_job"),
        zero_bytes(2112),
        label("rt_pool_l1_inline_job"),
        zero_bytes(320),
        label("rt_peer_buckets"),
        zero_bytes(2048),
        label("rt_conn_pend"),
        zero_bytes(2048),
        label("rt_hs_slots"),
        zero_bytes(256),
        label("rt_unix_fd_tab"),
        zero_bytes(32768),
        label("rt_shm_tab"),
        zero_bytes(2048),
        label("rt_proc_tab"),
        zero_bytes(2048),
        label("rt_mmap_tab"),
        zero_bytes(8208),
        label("rt_uring_tab"),
        zero_bytes(8208),
        label("rt_slab_pool"),
        zero_bytes(536),
        align16(),
        label("m4b_shani_shuf"),
        xa_rt_act_emit_u32s_onto([66051, 67438087, 134810123, 202182159]),
        align16(),
        label("m4b_shani_k32"),
        xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
        align8()
    ),
    _Th2 = xa_air_m4b_rt_data_scalars(_Th1),
    _Th3 = xa_air_m4b_rt_data_cstrs(_Th2),
    _Th4 = xa_air_m4b_data_bclos(
        BcloRefs,
        case (BcloTbl =:= nil orelse BcloTbl =:= []) of
            true -> xa_air_rt_bclo_table();
            false -> BcloTbl
        end,
        _Th3
    ),
    _Th5 = xa_air_m4b_rt_symtab_onto(JitSyms, _Th4),
    lists:reverse(_Th5).

%% Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab.
xa_air_m4b_rt_data_opts(BcloRefs, JitSyms) ->
    xa_air_m4b_rt_data_opts_tbl(BcloRefs, JitSyms, nil).

%% Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`.
xa_air_m4b_rt_data_shaken_tbl(BcloRefs, JitSyms, LiveLbls, BcloTbl) ->
    Base = xa_air_m4b_rt_data_opts_tbl(BcloRefs, JitSyms, BcloTbl),
    case ((not (JitSyms =:= nil orelse JitSyms =:= [])) orelse (LiveLbls =:= nil orelse LiveLbls =:= [])) of
        true -> Base;
        false -> xa_air_m4b_shake_rt_data_loop(Base, LiveLbls, nil, nil, nil, nil)
    end.

%% Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
%% hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
xa_air_m4b_rt_data_shaken(BcloRefs, JitSyms, LiveLbls) ->
    xa_air_m4b_rt_data_shaken_tbl(BcloRefs, JitSyms, LiveLbls, nil).

%% Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
%% handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
%% never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
xa_air_m4b_rt_data_pal() ->
    lists:reverse(begin
    _Th1 = xa_asm(nil, align8()),
    _Th2 = xa_rt_data_q("rt_perm_chunk_head", 0, _Th1),
    _Th3 = xa_rt_data_q("rt_lib_lifecycle_lock", 0, _Th2),
    _Th4 = xa_rt_data_q("rt_lib_init_state", 0, _Th3),
    _Th5 = xa_rt_data_q("rt_lib_err_active", 0, _Th4),
    _Th6 = xa_rt_data_q("rt_lib_init_owner", 0, _Th5),
    _Th7 = xa_rt_data_q("rt_lib_tc_count", 0, _Th6),
    _Th8 = xa_rt_data_q("rt_lib_tc_key", 0, _Th7),
    _Th9 = xa_rt_data_q("rt_lib_thr_live", 0, _Th8),
    _Th10 = xa_rt_data_q("rt_lib_stopping", 0, _Th9),
    _Th11 = xa_rt_data_q("rt_pool_stop", 0, _Th10),
    _Th12 = xa_rt_data_q("rt_lib_orphan_msgs", 0, _Th11),
    _Th13 = xa_rt_data_q("rt_has_fsgsbase", 0, _Th12),
    _Th14 = xa_air_m4b_data_z("rt_lib_pool_thr", 128, _Th13),
    xa_air_m4b_data_z("rt_lib_init_errbuf", 256, _Th14)
end).

%% PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
%% Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
xa_air_m4b_rt_data_pal_for(Td) ->
    case ((not (Td =:= nil orelse Td =:= [])) andalso al_truthy(xa_air_rt_target_windows_p(Td))) of
        true ->
            xa_append_fast(
                xa_air_m4b_rt_data_pal(),
                lists:reverse(xa_air_m4b_data_z("rt_pal_futex_table", 8192, xa_asm(nil, align8())))
            );
        false -> xa_air_m4b_rt_data_pal()
    end.

%% Advance offset over one normalized data directive, returning the new byte offset.
% local
xa_m4b_data_dir_next(Ins, Pos) ->
    Op = al_car(Ins),
    case Op of
        0 -> Pos;
        AlCase_1 when AlCase_1 =:= 46; AlCase_1 =:= 47 -> al_wrap((Pos + 8));
        48 -> al_wrap((Pos + al_len(al_car(al_cdr(Ins)))));
        49 -> al_wrap((Pos + al_car(al_cdr(Ins))));
        50 -> al_wrap((Pos + xa_align8_pad(Pos)));
        _ -> case is_number(Op) of
            true -> al_wrap((Pos + xa_inst_size(Ins, Pos)));
            false -> Pos
        end
    end.

%% Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order.
% local
xa_m4b_data_objs_walk(Insts, Pos, Vaddr, CurSym, CurStart, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true ->
            case (CurSym =:= nil orelse CurSym =:= []) of
                true -> Acc;
                false -> al_cons([CurSym, al_wrap((Vaddr + CurStart)), al_wrap((Pos - CurStart))], Acc)
            end;
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (Op =:= 0) of
                true ->
                    Acc1 = case (CurSym =:= nil orelse CurSym =:= []) of
                        true -> Acc;
                        false -> al_cons([CurSym, al_wrap((Vaddr + CurStart)), al_wrap((Pos - CurStart))], Acc)
                    end,
                    xa_m4b_data_objs_walk(al_cdr(Insts), Pos, Vaddr, al_nth(1, Ins), Pos, Acc1);
                false -> xa_m4b_data_objs_walk(al_cdr(Insts), xa_m4b_data_dir_next(Ins, Pos), Vaddr, CurSym, CurStart, Acc)
            end
    end.

%% Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list.
% local
xa_m4b_rt_bss_objs(Lbls, Base, Tot, Acc) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> Acc;
        false ->
            E = al_car(Lbls),
            Nxt = al_cdr(Lbls),
            Off = al_cdr(E),
            End = case (Nxt =:= nil orelse Nxt =:= []) of
                true -> Tot;
                false -> al_cdr(al_car(Nxt))
            end,
            xa_m4b_rt_bss_objs(
                Nxt,
                Base,
                Tot,
                al_cons([al_car(E), al_wrap((Base + Off)), al_wrap((End - Off))], Acc)
            )
    end.

%% Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
%% (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
xa_m4b_data_objs_from_parts(Rtdata, Udata, Bsssize, Datavaddr) ->
    RtSplit = xa_rt_bss_split(Rtdata, 0, 49),
    USplit = xa_rt_bss_split(Udata, 0, 49),
    Prd = xa_pass1_data(al_car(RtSplit), 0, Datavaddr, #{}),
    Rtdsz = al_car(al_cdr(Prd)),
    Pud = xa_pass1_data(al_car(USplit), Rtdsz, Datavaddr, al_cdr(al_cdr(Prd))),
    Datasz = al_car(al_cdr(Pud)),
    Bssbase = al_wrap((Datasz + xa_align8_pad(Datasz))),
    Bssend = al_wrap((Bssbase + Bsssize)),
    RtBssSize = al_car(al_cdr(RtSplit)),
    RtBssBase = case (RtBssSize =:= 0) of
        true -> Bssend;
        false -> al_wrap((Bssend + xa_align16_pad(Bssend)))
    end,
    UBssSize = al_car(al_cdr(USplit)),
    UBssBase = begin
        E = al_wrap((RtBssBase + RtBssSize)),
        case (UBssSize =:= 0) of
            true -> E;
            false -> al_wrap((E + xa_align16_pad(E)))
        end
    end,
    _Th1 = xa_m4b_data_objs_walk(al_car(Prd), 0, Datavaddr, nil, 0, nil),
    _Th2 = xa_m4b_data_objs_walk(al_car(Pud), Rtdsz, Datavaddr, nil, Rtdsz, _Th1),
    _Th3 = al_cons(["xa_bss_base", al_wrap((Datavaddr + Bssbase)), Bsssize], _Th2),
    _Th4 = xa_m4b_rt_bss_objs(al_cdr(al_cdr(RtSplit)), al_wrap((Datavaddr + RtBssBase)), RtBssSize, _Th3),
    _Th5 = xa_m4b_rt_bss_objs(al_cdr(al_cdr(USplit)), al_wrap((Datavaddr + UBssBase)), UBssSize, _Th4),
    lists:reverse(_Th5).

%% Read a little-endian 64-bit unsigned word from byte string `s` at `off`.
% local
xa_m4b_u64_at(S, Off, I, Acc) ->
    case (I =:= 8) of
        true -> Acc;
        false ->
            xa_m4b_u64_at(
                S,
                Off,
                al_wrap((I + 1)),
                (Acc + (al_at(S, al_wrap((Off + I))) * al_wrap((1 bsl (al_wrap((8 * I)) band 63)))))
            )
    end.

%% Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil.
% local
xa_m4b_find_item_va(ItemsV, Lo, Hi, Va) ->
    case (Lo >= Hi) of
        true -> nil;
        false ->
            Mid = (al_wrap((Lo + Hi)) bsr 1),
            It = al_at(ItemsV, Mid),
            St = al_nth(2, It),
            En = al_nth(3, It),
            case (Va < St) of
                true -> xa_m4b_find_item_va(ItemsV, Lo, Mid, Va);
                false -> case (Va >= En) of
                    true -> xa_m4b_find_item_va(ItemsV, al_wrap((Mid + 1)), Hi, Va);
                    false -> It
                end
            end
    end.

%% Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`.
% local
xa_m4b_scan_drefs_loop(Elf, DataOff, DataVaddr, J, End, ItemsV, Nitems, Vbase, CodeEnd, Acc) ->
    case (J >= End) of
        true -> lists:reverse(Acc);
        false ->
            W = xa_m4b_u64_at(Elf, al_wrap((DataOff + J)), 0, 0),
            case ((W >= al_wrap((Vbase + 192))) andalso (W < al_wrap((Vbase + CodeEnd)))) of
                true ->
                    It = xa_m4b_find_item_va(ItemsV, 0, Nitems, W),
                    xa_m4b_scan_drefs_loop(
                        Elf,
                        DataOff,
                        DataVaddr,
                        al_wrap((J + 8)),
                        End,
                        ItemsV,
                        Nitems,
                        Vbase,
                        CodeEnd,
                        case (It =:= nil orelse It =:= []) of
                            true -> Acc;
                            false -> al_cons([al_wrap((DataVaddr + J)), al_nth(0, It), W], Acc)
                        end
                    );
                false ->
                    xa_m4b_scan_drefs_loop(
                        Elf,
                        DataOff,
                        DataVaddr,
                        al_wrap((J + 8)),
                        End,
                        ItemsV,
                        Nitems,
                        Vbase,
                        CodeEnd,
                        Acc
                    )
            end
    end.

%% Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs.
xa_m4b_ir_top_labels(Ir, Kind, Seen, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> al_cons(Seen, Acc);
        false ->
            Ins = al_car(Ir),
            Op = al_car(Ins),
            case (((Op =:= 0) orelse (Op =:= label)) andalso
                al_pairp(al_cdr(Ins)) andalso
                is_list(al_nth(1, Ins)) andalso
                (al_len(al_nth(1, Ins)) > 0) andalso
                (not (al_at(al_nth(1, Ins), 0) =:= 46)) andalso
                (not maps:is_key(al_nth(1, Ins), Seen))) of
                true ->
                    xa_m4b_ir_top_labels(
                        al_cdr(Ir),
                        Kind,
                        al_put(Seen, al_nth(1, Ins), true),
                        al_cons(al_cons(al_nth(1, Ins), Kind), Acc)
                    );
                false -> xa_m4b_ir_top_labels(al_cdr(Ir), Kind, Seen, Acc)
            end
    end.

%% Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`.
% local
xa_m4b_ins_item(X, Sorted, Pre) ->
    case (Sorted =:= nil orelse Sorted =:= []) of
        true -> xa_rev_prepend(Pre, [X]);
        false -> case (al_nth(2, X) =< al_nth(2, al_car(Sorted))) of
            true -> xa_rev_prepend(Pre, al_cons(X, Sorted));
            false -> xa_m4b_ins_item(X, al_cdr(Sorted), al_cons(al_car(Sorted), Pre))
        end
    end.

%% Sort a list of `(name kind start-va extra)` entries by ascending `start-va`.
% local
xa_m4b_sort_items(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_m4b_sort_items(al_cdr(Xs), xa_m4b_ins_item(al_car(Xs), Acc, nil))
    end.

%% 32-bit unsigned right-rotate of `x` by `n` bits.
% local
xa_m4b_rotr32(X, N) ->
    (((X bsr (N band 63)) bor al_wrap((X bsl (al_wrap((32 - N)) band 63)))) band 4294967295).

%% Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`.
% local
xa_m4b_sha_pad_byte(S, N, Tot, I) ->
    case (I < N) of
        true -> al_at(S, I);
        false -> case (I =:= N) of
            true -> 128;
            false -> case (I < al_wrap((Tot - 8))) of
                true -> 0;
                false -> ((al_wrap((N * 8)) bsr (al_wrap((al_wrap((al_wrap((Tot - 1)) - I)) * 8)) band 63)) band 255)
            end
        end
    end.

%% Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`.
% local
xa_m4b_sha_blk_w(S, N, Tot, Blk, J) ->
    P = al_wrap((Blk + al_wrap((J * 4)))),
    (al_wrap((xa_m4b_sha_pad_byte(S, N, Tot, P) bsl 24)) bor (al_wrap((xa_m4b_sha_pad_byte(S, N, Tot, al_wrap((P + 1))) bsl 16)) bor (al_wrap((xa_m4b_sha_pad_byte(S, N, Tot, al_wrap((P + 2))) bsl 8)) bor xa_m4b_sha_pad_byte(S, N, Tot, al_wrap((P + 3)))))).

%% Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`.
% local
xa_m4b_sha_sched(S, N, Tot, Blk, W, I) ->
    case (I >= 64) of
        true -> W;
        false -> case (I < 16) of
            true -> xa_m4b_sha_sched(
                S,
                N,
                Tot,
                Blk,
                vec_set(W, I, xa_m4b_sha_blk_w(S, N, Tot, Blk, I)),
                al_wrap((I + 1))
            );
            false -> W15 = al_at(W, al_wrap((I - 15))),
            W2 = al_at(W, al_wrap((I - 2))),
            S0 = (xa_m4b_rotr32(W15, 7) bxor (xa_m4b_rotr32(W15, 18) bxor (W15 bsr 3))),
            S1 = (xa_m4b_rotr32(W2, 17) bxor (xa_m4b_rotr32(W2, 19) bxor (W2 bsr 10))),
            Nv = (al_wrap((al_wrap((al_at(W, al_wrap((I - 16))) + S0)) + al_wrap((al_at(W, al_wrap((I - 7))) + S1)))) band 4294967295),
            xa_m4b_sha_sched(S, N, Tot, Blk, vec_set(W, I, Nv), al_wrap((I + 1)))
        end
    end.

%% Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`.
% local
xa_m4b_sha_rounds(I, W, Kv, A, B, C, D, E, F, G, H) ->
    case (I >= 64) of
        true -> al_vec([A, B, C, D, E, F, G, H]);
        false ->
            S1 = (xa_m4b_rotr32(E, 6) bxor (xa_m4b_rotr32(E, 11) bxor xa_m4b_rotr32(E, 25))),
            Ch = ((E band F) bxor (((E bxor 4294967295) band 4294967295) band G)),
            T1 = (al_wrap((al_wrap((al_wrap((H + S1)) + Ch)) + al_wrap((al_at(Kv, I) + al_at(W, I))))) band 4294967295),
            S0 = (xa_m4b_rotr32(A, 2) bxor (xa_m4b_rotr32(A, 13) bxor xa_m4b_rotr32(A, 22))),
            Maj = ((A band B) bxor ((A band C) bxor (B band C))),
            T2 = (al_wrap((S0 + Maj)) band 4294967295),
            xa_m4b_sha_rounds(
                al_wrap((I + 1)),
                W,
                Kv,
                (al_wrap((T1 + T2)) band 4294967295),
                A,
                B,
                C,
                (al_wrap((D + T1)) band 4294967295),
                E,
                F,
                G
            )
    end.

%% Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`.
% local
xa_m4b_sha_blocks(S, N, Tot, Blk, Kv, W, St) ->
    case (Blk >= Tot) of
        true -> St;
        false ->
            W1 = xa_m4b_sha_sched(S, N, Tot, Blk, W, 0),
            R = xa_m4b_sha_rounds(
                0,
                W1,
                Kv,
                al_at(St, 0),
                al_at(St, 1),
                al_at(St, 2),
                al_at(St, 3),
                al_at(St, 4),
                al_at(St, 5),
                al_at(St, 6),
                al_at(St, 7)
            ),
            St1 = al_vec([
                (al_wrap((al_at(St, 0) + al_at(R, 0))) band 4294967295),
                (al_wrap((al_at(St, 1) + al_at(R, 1))) band 4294967295),
                (al_wrap((al_at(St, 2) + al_at(R, 2))) band 4294967295),
                (al_wrap((al_at(St, 3) + al_at(R, 3))) band 4294967295),
                (al_wrap((al_at(St, 4) + al_at(R, 4))) band 4294967295),
                (al_wrap((al_at(St, 5) + al_at(R, 5))) band 4294967295),
                (al_wrap((al_at(St, 6) + al_at(R, 6))) band 4294967295),
                (al_wrap((al_at(St, 7) + al_at(R, 7))) band 4294967295)
            ]),
            xa_m4b_sha_blocks(S, N, Tot, al_wrap((Blk + 64)), Kv, W1, St1)
    end.

%% Format one 32-bit unsigned integer `u` as 8 lowercase hex digits.
% local
xa_m4b_u32_hex(U, Sh, Acc) ->
    case (Sh < 0) of
        true -> xa_join_rev(Acc);
        false ->
            Nib = ((U bsr (Sh band 63)) band 15),
            Dig = "0123456789abcdef",
            xa_m4b_u32_hex(U, al_wrap((Sh - 4)), al_cons(al_sub(Dig, Nib, al_wrap((Nib + 1))), Acc))
    end.

%% Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest.
% local
xa_m4b_sha_st_hex(St, I, Acc) ->
    case (I >= 8) of
        true -> xa_join_rev(Acc);
        false -> xa_m4b_sha_st_hex(St, al_wrap((I + 1)), al_cons(xa_m4b_u32_hex(al_at(St, I), 28, nil), Acc))
    end.

%% Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding.
xa_m4b_sha256_hex(S) ->
    N = al_len(S),
    Rem = (al_wrap((N + 9)) band 63),
    Tot = case (Rem =:= 0) of
        true -> al_wrap((N + 9));
        false -> al_wrap((al_wrap((N + 9)) + al_wrap((64 - Rem))))
    end,
    Kv = xa_air_list_to_vec(xa_rt_act_sha_k_list()),
    St0 = al_vec([
        1779033703,
        3144134277,
        1013904242,
        2773480762,
        1359893119,
        2600822924,
        528734635,
        1541459225
    ]),
    St1 = xa_m4b_sha_blocks(S, N, Tot, 0, Kv, xa_air_list_to_vec(xa_rt_act_sha_k_list()), St0),
    xa_m4b_sha_st_hex(St1, 0, nil).

%% Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`.
% local
xa_m4b_finalize_items(Xs, Elf, Vbase, CodeEndVa, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            Nxt = al_cdr(Xs),
            St = al_nth(2, It),
            En = case (Nxt =:= nil orelse Nxt =:= []) of
                true -> CodeEndVa;
                false -> al_nth(2, al_car(Nxt))
            end,
            Bs = case (En > St) of
                true -> al_sub(Elf, al_wrap((St - Vbase)), al_wrap((En - Vbase)));
                false -> ""
            end,
            Sh = xa_m4b_sha256_hex(Bs),
            xa_m4b_finalize_items(
                Nxt,
                Elf,
                Vbase,
                CodeEndVa,
                al_cons([al_nth(0, It), al_nth(1, It), St, En, al_nth(3, It), Sh], Acc)
            )
    end.

%% Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name.
% local
xa_m4b_add_rel_edge(Lbl, NextVa, Elf, Vbase, ItemsV, Nitems, Tbl, Em) ->
    RelVa = al_wrap((NextVa - 4)),
    SrcIt = xa_m4b_find_item_va(ItemsV, 0, Nitems, RelVa),
    TgtVa = case (SrcIt =:= nil orelse SrcIt =:= []) of
        true -> nil;
        false -> xa_lbl_get_val(Lbl, Tbl)
    end,
    TgtIt = case is_number(TgtVa) of
        true -> xa_m4b_find_item_va(ItemsV, 0, Nitems, TgtVa);
        false -> nil
    end,
    case ((SrcIt =:= nil orelse SrcIt =:= []) orelse (TgtIt =:= nil orelse TgtIt =:= [])) of
        true -> Em;
        false ->
            Fo = al_wrap((RelVa - Vbase)),
            B1 = case (Fo >= 1) of
                true -> al_at(Elf, al_wrap((Fo - 1)));
                false -> 0
            end,
            B2 = case (Fo >= 2) of
                true -> al_at(Elf, al_wrap((Fo - 2)));
                false -> 0
            end,
            Snm = al_nth(0, SrcIt),
            Tnm = al_nth(0, TgtIt),
            SameP = (Snm =:= Tnm),
            Kd = case (B1 =:= 232) of
                true -> call;
                false -> case (B1 =:= 233) of
                    true -> case al_truthy(SameP) of
                        true -> nil;
                        false -> tail
                    end;
                    false -> case ((B2 =:= 15) andalso (B1 >= 128) andalso (B1 =< 143)) of
                        true -> case al_truthy(SameP) of
                            true -> nil;
                            false -> cjmp
                        end;
                        false -> addr
                    end
                end
            end,
            case (Kd =:= nil orelse Kd =:= []) of
                true -> Em;
                false ->
                    Cur = maps:get(Snm, Em, nil),
                    Ek = al_cons(Kd, Tnm),
                    case al_truthy(member(Ek, Cur)) of
                        true -> Em;
                        false -> al_put(Em, Snm, al_cons(Ek, Cur))
                    end
            end
    end.

%% Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`.
% local
xa_m4b_chunk_edges_loop(Rels, Cvbase, Elf, Vbase, ItemsV, Nitems, Tbl, Em) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> Em;
        false ->
            R = al_car(Rels),
            El = al_cdr(R),
            Lbl = al_car(El),
            Nxt = al_wrap((Cvbase + al_cdr(El))),
            xa_m4b_chunk_edges_loop(
                al_cdr(Rels),
                Cvbase,
                Elf,
                Vbase,
                ItemsV,
                Nitems,
                Tbl,
                xa_m4b_add_rel_edge(Lbl, Nxt, Elf, Vbase, ItemsV, Nitems, Tbl, Em)
            )
    end.

%% Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`.
% local
xa_m4b_collect_code_edges(Codeacc, Elf, Vbase, ItemsV, Nitems, Tbl, Em) ->
    case (Codeacc =:= nil orelse Codeacc =:= []) of
        true -> Em;
        false ->
            El = al_car(Codeacc),
            case (is_list(El) andalso El =/= []) of
                true -> xa_m4b_collect_code_edges(
                    al_cdr(Codeacc),
                    Elf,
                    Vbase,
                    ItemsV,
                    Nitems,
                    Tbl,
                    xa_m4b_add_rel_edge(al_car(El), al_cdr(El), Elf, Vbase, ItemsV, Nitems, Tbl, Em)
                );
                false -> case (is_tuple(El) andalso element(1, El) =:= al_vec) of
                    true -> xa_m4b_collect_code_edges(
                        al_cdr(Codeacc),
                        Elf,
                        Vbase,
                        ItemsV,
                        Nitems,
                        Tbl,
                        xa_m4b_chunk_edges_loop(al_at(El, 2), al_at(El, 3), Elf, Vbase, ItemsV, Nitems, Tbl, Em)
                    );
                    false -> xa_m4b_collect_code_edges(al_cdr(Codeacc), Elf, Vbase, ItemsV, Nitems, Tbl, Em)
                end
            end
    end.

%% Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
% local
xa_m4b_ir_max_gc_slots(Insts, Mx) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Mx;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 142) andalso
                (al_nth(1, Ins) =:= 5) andalso
                (al_nth(2, Ins) =:= -8) andalso
                is_number(al_nth(3, Ins))) of
                true ->
                    xa_m4b_ir_max_gc_slots(
                        al_cdr(Insts),
                        case (al_nth(3, Ins) > Mx) of
                            true -> al_nth(3, Ins);
                            false -> Mx
                        end
                    );
                false -> xa_m4b_ir_max_gc_slots(al_cdr(Insts), Mx)
            end
    end.

%% Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`.
xa_m4b_jtbls_to_map(Jtbls, M) ->
    case (Jtbls =:= nil orelse Jtbls =:= []) of
        true -> M;
        false ->
            Jt = al_car(Jtbls),
            xa_m4b_jtbls_to_map(al_cdr(Jtbls), al_put(M, al_car(Jt), Jt))
    end.

%% Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order).
% local
xa_m4b_fn_jtbls(Insts, JtblM, Seen, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 15) andalso
                is_list(al_nth(2, Ins)) andalso
                maps:is_key(al_nth(2, Ins), JtblM) andalso
                (not maps:is_key(al_nth(2, Ins), Seen))) of
                true ->
                    Lbl = al_nth(2, Ins),
                    xa_m4b_fn_jtbls(
                        al_cdr(Insts),
                        JtblM,
                        al_put(Seen, Lbl, true),
                        al_cons(maps:get(Lbl, JtblM, nil), Acc)
                    );
                false -> xa_m4b_fn_jtbls(al_cdr(Insts), JtblM, Seen, Acc)
            end
    end.

%% Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps.
% local
xa_m4b_irs_by_lbl(Irs, Acc) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Acc;
        false ->
            Ninsts = xa_norm_insts(al_car(Irs)),
            Flbl = case ((is_list(Ninsts) andalso Ninsts =/= []) andalso
                al_pairp(al_car(Ninsts)) andalso
                (al_car(al_car(Ninsts)) =:= 0) andalso
                is_list(al_nth(1, al_car(Ninsts)))) of
                true -> al_nth(1, al_car(Ninsts));
                false -> ""
            end,
            xa_m4b_irs_by_lbl(
                al_cdr(Irs),
                case (Flbl =:= "") of
                    true -> Acc;
                    false -> al_put(Acc, Flbl, Ninsts)
                end
            )
    end.

%% Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence.
% local
xa_m4b_fmt_lfuncs_mir(Lfuncs, FnLblMap, IrM, JtblM, Mdata, Acc) ->
    case (Lfuncs =:= nil orelse Lfuncs =:= []) of
        true -> xa_join_rev(al_cons(")\n", Acc));
        false ->
            Afn = al_car(Lfuncs),
            Flbl = xa_be_x64_fn_lbl(xa_air_fn_name(Afn), FnLblMap),
            Ninsts = case maps:is_key(Flbl, IrM) of
                true -> maps:get(Flbl, IrM, nil);
                false -> nil
            end,
            xa_m4b_fmt_lfuncs_mir(
                al_cdr(Lfuncs),
                FnLblMap,
                IrM,
                JtblM,
                Mdata,
                case (Ninsts =:= nil orelse Ninsts =:= []) of
                    true -> Acc;
                    false ->
                        Ngc = xa_m4b_ir_max_gc_slots(Ninsts, 0),
                        Jts = xa_m4b_fn_jtbls(Ninsts, JtblM, #{}, nil),
                        EvS = xa_be_x64_tier2_dump_ev_data(Afn, Ninsts, Mdata),
                        al_cons(xa_cat5(
                    "(",
                    xa_ir_sexp_esc(Flbl),
                    xa_cat3(" ", al_str(Ngc), " 0 nil\n"),
                    xa_ir_sexp_list(Ninsts),
                    xa_cat4(" ", xa_dump_air_mir_jtbls_sexp(Jts), EvS, ")\n")
                ), Acc)
                end
            )
    end.

%% Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`.
xa_m4b_fmt_user_mir_irs(Irs, Lfuncs, FnLblMap, JtblM, Mdata, Acc) ->
    xa_m4b_fmt_lfuncs_mir(Lfuncs, FnLblMap, xa_m4b_irs_by_lbl(Irs, #{}), JtblM, Mdata, Acc).

%% Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`.
% local
xa_m4b_add_ir_edge(Snm, Kd, Lbl, ItemsV, Nitems, Tbl, Em) ->
    Va = case is_list(Lbl) of
        true -> xa_lbl_get_val(Lbl, Tbl);
        false -> nil
    end,
    Tit = case is_number(Va) of
        true -> xa_m4b_find_item_va(ItemsV, 0, Nitems, Va);
        false -> nil
    end,
    case (Tit =:= nil orelse Tit =:= []) of
        true -> Em;
        false ->
            Tnm = al_nth(0, Tit),
            SameP = (Snm =:= Tnm),
            K1 = case (Kd =:= call) of
                true -> call;
                false -> case (Kd =:= tail) of
                    true -> case al_truthy(SameP) of
                        true -> nil;
                        false -> tail
                    end;
                    false -> case (Kd =:= cjmp) of
                        true -> case al_truthy(SameP) of
                            true -> nil;
                            false -> cjmp
                        end;
                        false -> addr
                    end
                end
            end,
            case (K1 =:= nil orelse K1 =:= []) of
                true -> Em;
                false ->
                    Cur = maps:get(Snm, Em, nil),
                    Ek = al_cons(K1, Tnm),
                    case al_truthy(member(Ek, Cur)) of
                        true -> Em;
                        false -> al_put(Em, Snm, al_cons(Ek, Cur))
                    end
            end
    end.

%% Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`.
% local
xa_m4b_user_ir_edges(Snm, Insts, ItemsV, Nitems, Tbl, Em) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Em;
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            Em1 = case (Op =:= 9) of
                true -> xa_m4b_add_ir_edge(Snm, call, al_nth(1, Ins), ItemsV, Nitems, Tbl, Em);
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> xa_m4b_add_ir_edge(Snm, tail, al_nth(1, Ins), ItemsV, Nitems, Tbl, Em);
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> xa_m4b_add_ir_edge(Snm, cjmp, al_nth(2, Ins), ItemsV, Nitems, Tbl, Em);
                        false -> case (Op =:= 15) of
                            true -> xa_m4b_add_ir_edge(Snm, addr, al_nth(2, Ins), ItemsV, Nitems, Tbl, Em);
                            false -> Em
                        end
                    end
                end
            end,
            xa_m4b_user_ir_edges(Snm, al_cdr(Insts), ItemsV, Nitems, Tbl, Em1)
    end.

%% Walk all streamed user IR lists and record every user item's code edges in `em`.
% local
xa_m4b_collect_user_edges(Irs, ItemsV, Nitems, Tbl, Em) ->
    case (Irs =:= nil orelse Irs =:= []) of
        true -> Em;
        false ->
            Ninsts = xa_norm_insts(al_car(Irs)),
            Flbl = case ((is_list(Ninsts) andalso Ninsts =/= []) andalso
                al_pairp(al_car(Ninsts)) andalso
                (al_car(al_car(Ninsts)) =:= 0) andalso
                is_list(al_nth(1, al_car(Ninsts)))) of
                true -> al_nth(1, al_car(Ninsts));
                false -> ""
            end,
            xa_m4b_collect_user_edges(
                al_cdr(Irs),
                ItemsV,
                Nitems,
                Tbl,
                case (Flbl =:= "") of
                    true -> Em;
                    false -> xa_m4b_user_ir_edges(Flbl, Ninsts, ItemsV, Nitems, Tbl, Em)
                end
            )
    end.

%% Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`.
% local
xa_m4b_rt_has_self_call_p(Elf, Fo, P, Fe) ->
    case (al_wrap((P + 5)) > Fe) of
        true -> nil;
        false -> case ((al_at(Elf, P) =:= 232) andalso
            al_truthy(begin
                U = (al_at(Elf, al_wrap((P + 1))) bor (al_wrap((al_at(Elf, al_wrap((P + 2))) bsl 8)) bor (al_wrap((al_at(Elf, al_wrap((P + 3))) bsl 16)) bor al_wrap((al_at(Elf, al_wrap((P + 4))) bsl 24))))),
                Rel = case (U >= 2147483648) of
                    true -> al_wrap((U - 4294967296));
                    false -> U
                end,
                (al_wrap((al_wrap((P + 5)) + Rel)) =:= Fo)
            end)) of
            true -> true;
            false -> xa_m4b_rt_has_self_call_p(Elf, Fo, al_wrap((P + 1)), Fe)
        end
    end.

%% Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`.
% local
xa_m4b_collect_rt_self_calls(Items, Elf, Vbase, Em) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Em;
        false ->
            It = al_car(Items),
            Nm = al_nth(0, It),
            Kd = al_nth(1, It),
            Fo = al_wrap((al_nth(2, It) - Vbase)),
            Fe = al_wrap((al_nth(3, It) - Vbase)),
            xa_m4b_collect_rt_self_calls(
                al_cdr(Items),
                Elf,
                Vbase,
                case ((Kd =:= rt) andalso al_truthy(xa_m4b_rt_has_self_call_p(Elf, Fo, Fo, Fe))) of
                    true ->
                        Cur = maps:get(Nm, Em, nil),
                        Ek = al_cons(call, Nm),
                        case al_truthy(member(Ek, Cur)) of
                            true -> Em;
                            false -> al_put(Em, Nm, al_cons(Ek, Cur))
                        end;
                    false -> Em
                end
            )
    end.

%% Format `(edges (kind "callee") ...)` for one item.
% local
xa_m4b_fmt_edges(Es, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> xa_join_rev(al_cons(")", Acc));
        false ->
            E = al_car(Es),
            xa_m4b_fmt_edges(
                al_cdr(Es),
                al_cons(xa_cat5(" (", al_str(al_car(E)), " \"", xa_json_esc_str(al_cdr(E)), "\")"), Acc)
            )
    end.

%% Format a list of strings as quoted S-expression atoms separated by spaces.
% local
xa_m4b_fmt_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_join_rev(Acc);
        false -> xa_m4b_fmt_strs(al_cdr(Xs), al_cons(xa_cat3(" \"", xa_json_esc_str(al_car(Xs)), "\""), Acc))
    end.

%% Format `(data-objs ("sym" base size) ...)` as S-expression text.
% local
xa_m4b_fmt_data_objs(Objs, Acc) ->
    case (Objs =:= nil orelse Objs =:= []) of
        true -> xa_join_rev(al_cons(")\n", Acc));
        false ->
            O = al_car(Objs),
            xa_m4b_fmt_data_objs(
                al_cdr(Objs),
                al_cons(xa_cat5(
                    " (\"",
                    xa_json_esc_str(al_nth(0, O)),
                    "\" ",
                    al_str(al_nth(1, O)),
                    xa_cat3(" ", al_str(al_nth(2, O)), ")")
                ), Acc)
            )
    end.

%% Format `(drefs (data-va "item" target-va) ...)` as S-expression text.
% local
xa_m4b_fmt_drefs(Ds, Acc) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> xa_join_rev(al_cons(")\n", Acc));
        false ->
            D = al_car(Ds),
            xa_m4b_fmt_drefs(
                al_cdr(Ds),
                al_cons(xa_cat5(
                    " (",
                    al_str(al_nth(0, D)),
                    " \"",
                    xa_json_esc_str(al_nth(1, D)),
                    xa_cat3("\" ", al_str(al_nth(2, D)), ")")
                ), Acc)
            )
    end.

%% Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3).
% local
xa_m4b_fmt_items(Items, EdgesM, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> xa_join_rev(al_cons("  )\n", Acc));
        false ->
            It = al_car(Items),
            Nm = al_nth(0, It),
            Kd = al_nth(1, It),
            St = al_nth(2, It),
            En = al_nth(3, It),
            Ex = al_nth(4, It),
            Sh = al_nth(5, It),
            Es = xa_m4b_fmt_edges(lists:reverse(maps:get(Nm, EdgesM, nil)), [" (edges"]),
            Line = case (Kd =:= stub) of
                true -> xa_cat5(
                    "    (stub \"",
                    xa_json_esc_str(Nm),
                    "\" tramp ",
                    al_str(St),
                    xa_cat5(" ", al_str(En), " \"", Sh, "\")\n")
                );
                false -> case (Kd =:= rt) of
                    true -> xa_cat5(
                        "    (rt \"",
                        xa_json_esc_str(Nm),
                        "\" tmpl ",
                        al_str(St),
                        xa_cat5(
                            " ",
                            al_str(En),
                            case al_truthy(Ex) of
                                true -> " t \"";
                                false -> " nil \""
                            end,
                            Sh,
                            xa_cat3("\"", Es, ")\n")
                        )
                    );
                    false -> xa_cat5(
                        "    (user \"",
                        xa_json_esc_str(Nm),
                        "\" \"",
                        xa_json_esc_str(
                            case is_list(Ex) of
                                true -> Ex;
                                false -> Nm
                            end
                        ),
                        xa_cat5("\" ", al_str(St), " ", al_str(En), xa_cat5(" \"", Sh, "\"", Es, ")\n"))
                    )
                end
            end,
            xa_m4b_fmt_items(al_cdr(Items), EdgesM, al_cons(Line, Acc))
    end.

%% Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
%% `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
xa_m4b_build_rt_air_v1(Ctx) ->
    Vbase = 4194304,
    Elf = al_at(Ctx, 1),
    Tbl = al_at(Ctx, 2),
    Codeend = al_at(Ctx, 3),
    Dataoff = al_at(Ctx, 4),
    Datasz = al_at(Ctx, 5),
    Dmemsz = al_at(Ctx, 6),
    BcloRefs = al_at(Ctx, 7),
    JitSyms = al_at(Ctx, 8),
    Rtdata = al_at(Ctx, 9),
    Udata = al_at(Ctx, 10),
    Bsssize = al_at(Ctx, 11),
    RawItems = al_at(Ctx, 12),
    CoreRoots = al_at(Ctx, 13),
    ErrRoots = al_at(Ctx, 14),
    StaticRoots = al_at(Ctx, 15),
    Codeacc = case (al_len(Ctx) > 16) of
        true -> al_at(Ctx, 16);
        false -> nil
    end,
    UserIrs = case (al_len(Ctx) > 17) of
        true -> al_at(Ctx, 17);
        false -> nil
    end,
    InitArgs = case (al_len(Ctx) > 18) of
        true -> al_at(Ctx, 18);
        false -> nil
    end,
    Datavaddr = al_wrap((Vbase + Dataoff)),
    Entry = xa_lookup_label("_start", Tbl),
    Sorted = xa_m4b_sort_items(RawItems, nil),
    Items = xa_m4b_finalize_items(Sorted, Elf, Vbase, al_wrap((Vbase + Codeend)), nil),
    ItemsV = xa_air_list_to_vec(Items),
    EdgesM0 = xa_m4b_collect_code_edges(Codeacc, Elf, Vbase, ItemsV, al_len(ItemsV), Tbl, #{}),
    EdgesM1 = xa_m4b_collect_user_edges(UserIrs, ItemsV, al_len(ItemsV), Tbl, EdgesM0),
    EdgesM = xa_m4b_collect_rt_self_calls(Items, Elf, Vbase, EdgesM1),
    Dobjs = xa_m4b_data_objs_from_parts(Rtdata, Udata, Bsssize, Datavaddr),
    Drefs = xa_m4b_scan_drefs_loop(
        Elf,
        Dataoff,
        Datavaddr,
        0,
        (Datasz band -8),
        ItemsV,
        al_len(ItemsV),
        Vbase,
        Codeend,
        nil
    ),
    xa_cat5(
        xa_cat5(
            "\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
            al_str(Codeend),
            ")\n  (data-off ",
            al_str(Dataoff),
            xa_cat5(
                ")\n  (data-filesz ",
                al_str(Datasz),
                ")\n  (data-memsz ",
                al_str(Dmemsz),
                xa_cat3(")\n  (entry ", al_str(Entry), ")\n")
            )
        ),
        xa_cat5(
            "  (data-args (",
            xa_m4b_fmt_strs(BcloRefs, nil),
            ") (",
            xa_m4b_fmt_strs(JitSyms, nil),
            xa_cat3("))\n  ", format_sexp(al_cons('init-args', InitArgs)), "\n")
        ),
        xa_cat3(
            "  (data-objs",
            xa_m4b_fmt_data_objs(Dobjs, nil),
            xa_cat5(
                "  (roots (core",
                xa_m4b_fmt_strs(CoreRoots, nil),
                ") (err",
                xa_m4b_fmt_strs(ErrRoots, nil),
                xa_cat3(") (static", xa_m4b_fmt_strs(StaticRoots, nil), "))\n")
            )
        ),
        xa_cat3("  (drefs", xa_m4b_fmt_drefs(Drefs, nil), "  (items\n"),
        xa_cat3(xa_m4b_fmt_items(Items, EdgesM, nil), ")\n", "")
    ).

%% Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`.
xa_m4b_apply_zero_stub_lbls(Alts, Tbl) ->
    case (Alts =:= nil orelse Alts =:= []) of
        true -> Tbl;
        false ->
            Edge = al_car(Alts),
            Orig = al_car(Edge),
            Alt = al_cdr(Edge),
            Va = case is_number(xa_lbl_get_val(Orig, Tbl)) of
                true -> nil;
                false -> xa_lbl_get_val(Alt, Tbl)
            end,
            xa_m4b_apply_zero_stub_lbls(
                al_cdr(Alts),
                case is_number(Va) of
                    true -> xa_lbl_put(Orig, Va, Tbl);
                    false -> Tbl
                end
            )
    end.

%% Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names.
% local
xa_m4b_lbl_pairs_to_tbl(Ps, Tbl) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> xa_m4b_apply_zero_stub_lbls(xa_air_rt_zero_stub_alts(), Tbl);
        false ->
            P = al_car(Ps),
            Nm = al_nth(0, P),
            case is_number(xa_lbl_get_val(Nm, Tbl)) of
                true -> error(("duplicate label in grounding table: " ++ Nm));
                false -> xa_m4b_lbl_pairs_to_tbl(al_cdr(Ps), xa_lbl_put(Nm, al_nth(1, P), Tbl))
            end
    end.

%% Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
%% Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
% local
xa_m4b_user_ir_safe_p(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> true;
        false -> case (not (is_list(Insts) andalso Insts =/= [])) of
            true -> nil;
            false -> Ins = al_car(Insts),
            case (not ((is_list(Ins) andalso Ins =/= []) andalso is_number(al_car(Ins)))) of
                true -> nil;
                false ->
                    Op = al_car(Ins),
                    case ((Op >= 46) andalso (Op =< 50)) of
                        true -> nil;
                        false -> case (Op =:= 51) of
                            true -> case al_null(al_cdr(Ins)) of
                                true -> xa_m4b_user_ir_safe_p(al_cdr(Insts));
                                false -> nil
                            end;
                            false -> case (Op =:= 191) of
                                true -> case (al_null(al_cdr(Ins)) orelse
                                    (al_pairp(al_cdr(Ins)) andalso
                                        al_null(al_cdr(al_cdr(Ins))) andalso
                                        is_number(al_nth(1, Ins)) andalso
                                        (not is_float(al_nth(1, Ins))) andalso
                                        (al_nth(1, Ins) >= 0) andalso
                                        (al_nth(1, Ins) =< 31))) of
                                    true -> xa_m4b_user_ir_safe_p(al_cdr(Insts));
                                    false -> nil
                                end;
                                false -> xa_m4b_user_ir_safe_p(al_cdr(Insts))
                            end
                        end
                    end
            end
        end
    end.

%% Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`.
% local
xa_m4b_merge_tbl_loop(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            xa_m4b_merge_tbl_loop(al_cdr(Ks), Src, xa_lbl_put(K, maps:get(K, Src, nil), Dst))
    end.

%% Merge all label bindings in `src` onto `dst`.
% local
xa_m4b_merge_tbl(Src, Dst) ->
    xa_m4b_merge_tbl_loop(maps:keys(Src), Src, Dst).

%% Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
%% rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
% local
xa_m4b_reencode_user_loop(Ufns, Vbase, Tbl, RefM, Acc) ->
    case (Ufns =:= nil orelse Ufns =:= []) of
        true -> al_cons(lists:reverse(Acc), RefM);
        false ->
            U = al_car(Ufns),
            Flbl = al_nth(0, U),
            Insts = al_nth(1, U),
            St = xa_lbl_get_val(Flbl, Tbl),
            case (not is_number(St)) of
                true -> error(("unknown user function label in re-encode: " ++ Flbl));
                false -> case (not al_truthy(xa_m4b_user_ir_safe_p(Insts))) of
                    true -> error(("forbidden raw-byte/align op in USER-MIR: " ++ Flbl));
                    false -> Pos0 = al_wrap((St - Vbase)),
                    St1 = xa_stream_add_fn_ir(Insts, Vbase, [Pos0, #{}, nil]),
                    EndOff = al_nth(0, St1),
                    Tbl1 = xa_m4b_merge_tbl(al_nth(1, St1), Tbl),
                    RefM1 = xa_air_m4b_collect_codeacc_lbls(al_nth(2, St1), RefM),
                    Chunks = xa_stream_resolve_loop(al_nth(2, St1), Tbl1, nil),
                    Bs = xa_chunks_to_bytes(Chunks),
                    Sh = xa_m4b_sha256_hex(Bs),
                    xa_m4b_reencode_user_loop(
                        al_cdr(Ufns),
                        Vbase,
                        Tbl,
                        RefM1,
                        al_cons([Flbl, St, al_wrap((EndOff - Pos0)), Sh], Acc)
                    )
                end
            end
    end.

%% Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`.
% local
xa_m4b_tmpl_scan_events(Lut, S, I, End, Dict, Ev) ->
    C = case (I < End) of
        true -> al_at(S, I);
        false -> 0
    end,
    case (not ((C =:= 36) orelse (C =:= 39) orelse (C =:= 38))) of
        true -> al_cons(I, Ev);
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            Colon = string_find(S, ":", I),
            IdS = case ((Colon > I) andalso (Colon < J)) of
                true -> al_sub(S, al_wrap((I + 1)), Colon);
                false -> ""
            end,
            Pfx = case (C =:= 36) of
                true -> "xstr_";
                false -> case (C =:= 39) of
                    true -> "xq_";
                    false -> case (al_wrap((J - Colon)) =:= 3) of
                        true -> al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((Colon + 1))));
                        false -> xa_air_m4b_tmpl_corrupt()
                    end
                end
            end,
            xa_m4b_tmpl_scan_events(Lut, S, al_wrap((J + 1)), End, Dict, al_put(Ev, (Pfx ++ IdS), true))
    end.

%% Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data).
% local
xa_m4b_tmpl_skip_kind(S, I, End, Ch) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= Ch))) of
        true -> I;
        false -> xa_m4b_tmpl_skip_kind(S, al_wrap((xa_air_m4b_tmpl_tok_end(S, I, End) + 1)), End, Ch)
    end.

%% Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`).
% local
xa_m4b_tmpl_scan_defs(Lut, S, I, End, Dict, St, Ltbl) ->
    case ((I >= End) orelse (not (al_at(S, I) =:= 33))) of
        true -> al_cons(I, Ltbl);
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            Lbl = al_at(Dict, xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1)))),
            Off = xa_air_m4b_tmpl_num(S, al_wrap((I + 3)), J),
            xa_m4b_tmpl_scan_defs(
                Lut,
                S,
                al_wrap((J + 1)),
                End,
                Dict,
                St,
                al_put(Ltbl, Lbl, al_wrap((St + Off)))
            )
    end.

%% Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
%% recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
% local
xa_m4b_tmpl_reenc_code(Lut, S, I, End, Sub, St, Pos, Ltbl, Ev, Tbl, RefM, Acc, Opens) ->
    case (I >= End) of
        true -> [Pos, Acc, Opens, RefM];
        false ->
            J = xa_air_m4b_tmpl_tok_end(S, I, End),
            C = al_at(S, I),
            case (C =:= 64) of
                true -> case (not (al_wrap((J - I)) =:= 3)) of
                    true -> xa_air_m4b_tmpl_corrupt();
                    false ->
                        Lbl = al_at(al_at(Sub, 1), xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1)))),
                        Next = al_wrap((Pos + 4)),
                        Lva = maps:get(Lbl, Ltbl, nil),
                        case is_number(Lva) of
                            true -> Rel = al_wrap((Lva - al_wrap((St + Next)))),
                            xa_m4b_tmpl_reenc_code(
                                Lut,
                                S,
                                al_wrap((J + 1)),
                                End,
                                Sub,
                                St,
                                Next,
                                Ltbl,
                                Ev,
                                Tbl,
                                RefM,
                                al_cons((288230376151711744 bor (Rel band 4294967295)), Acc),
                                Opens
                            );
                            false -> case (not maps:is_key(Lbl, Ev)) of
                                true -> Gva = xa_lbl_get_val(Lbl, Tbl),
                                case (not is_number(Gva)) of
                                    true -> error(("unknown label in rt template re-encode: " ++ Lbl));
                                    false ->
                                        Rel_1 = al_wrap((Gva - al_wrap((St + Next)))),
                                        xa_m4b_tmpl_reenc_code(
                                            Lut,
                                            S,
                                            al_wrap((J + 1)),
                                            End,
                                            Sub,
                                            St,
                                            Next,
                                            Ltbl,
                                            Ev,
                                            Tbl,
                                            xa_sb_put(Lbl, true, RefM),
                                            al_cons((288230376151711744 bor (Rel_1 band 4294967295)), Acc),
                                            Opens
                                        )
                                end;
                                false -> xa_m4b_tmpl_reenc_code(
                                    Lut,
                                    S,
                                    al_wrap((J + 1)),
                                    End,
                                    Sub,
                                    St,
                                    Next,
                                    Ltbl,
                                    Ev,
                                    Tbl,
                                    RefM,
                                    al_cons(288230376151711744, Acc),
                                    al_cons(Pos, Opens)
                                )
                            end
                        end
                end;
                false -> case (C =:= 35) of
                    true -> case (not (al_wrap((J - I)) =:= 3)) of
                        true -> xa_air_m4b_tmpl_corrupt();
                        false ->
                            Piece = al_at(al_at(Sub, 2), xa_air_m4b_tmpl_idx(Lut, S, al_wrap((I + 1)))),
                            xa_m4b_tmpl_reenc_code(
                                Lut,
                                S,
                                al_wrap((J + 1)),
                                End,
                                Sub,
                                St,
                                al_wrap((Pos + al_car(Piece))),
                                Ltbl,
                                Ev,
                                Tbl,
                                RefM,
                                xa_rev_prepend(al_cdr(Piece), Acc),
                                Opens
                            )
                    end;
                    false -> xa_m4b_tmpl_reenc_code(
                        Lut,
                        S,
                        al_wrap((J + 1)),
                        End,
                        Sub,
                        St,
                        al_wrap((Pos + xa_air_m4b_tmpl_run_len(I, J))),
                        Ltbl,
                        Ev,
                        Tbl,
                        RefM,
                        xa_air_m4b_tmpl_run(Lut, S, I, J, Acc),
                        Opens
                    )
                end
            end
    end.

%% Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`.
% local
xa_m4b_reencode_rt_one(Index, O2P, Nm, St, Tbl, RefM) ->
    O1 = xa_sb_get_val(Nm, al_at(Index, 3)),
    O2 = case al_truthy(O2P) of
        true -> xa_sb_get_val(Nm, al_at(Index, 5));
        false -> nil
    end,
    Start = case (O2 =:= nil orelse O2 =:= []) of
        true -> O1;
        false -> O2
    end,
    case (Start =:= nil orelse Start =:= []) of
        true -> error(("rt item missing from trusted x86-64 template shards: " ++ Nm));
        false ->
            Sub = al_at(al_at(Index, 0), (Start band 15)),
            S = al_at(Sub, 0),
            Dict = al_at(Sub, 1),
            Lut = al_at(Index, 4),
            Off = (Start bsr 4),
            End = string_find(S, "\n", Off),
            Hend = xa_air_m4b_tmpl_tok_end(S, al_wrap((Off + 3)), End),
            I1 = xa_air_m4b_tmpl_skip_deps(S, al_wrap((Hend + 1)), End),
            Evr = xa_m4b_tmpl_scan_events(Lut, S, I1, End, Dict, #{}),
            I3 = xa_m4b_tmpl_skip_kind(S, al_car(Evr), End, 37),
            Dfr = xa_m4b_tmpl_scan_defs(Lut, S, I3, End, Dict, St, #{}),
            I5 = xa_m4b_tmpl_skip_kind(S, al_car(Dfr), End, 46),
            Cr = xa_m4b_tmpl_reenc_code(Lut, S, I5, End, Sub, St, 0, al_cdr(Dfr), al_cdr(Evr), Tbl, RefM, nil, nil),
            Bs = xa_chunks_to_bytes(lists:reverse(al_nth(1, Cr))),
            al_cons([Nm, al_nth(0, Cr), xa_m4b_sha256_hex(Bs), lists:reverse(al_nth(2, Cr))], al_nth(3, Cr))
    end.

%% Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`.
% local
xa_m4b_reencode_rt_loop(RtItems, Index, O2P, Tbl, RefM, Acc) ->
    case (RtItems =:= nil orelse RtItems =:= []) of
        true -> al_cons(lists:reverse(Acc), RefM);
        false ->
            It = al_car(RtItems),
            Pr = xa_m4b_reencode_rt_one(Index, O2P, al_nth(0, It), al_nth(1, It), Tbl, RefM),
            xa_m4b_reencode_rt_loop(al_cdr(RtItems), Index, O2P, Tbl, al_cdr(Pr), al_cons(al_car(Pr), Acc))
    end.

%% Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`).
% local
xa_m4b_rt_kept_map(RtItems, M) ->
    case (RtItems =:= nil orelse RtItems =:= []) of
        true -> M;
        false -> xa_m4b_rt_kept_map(al_cdr(RtItems), al_put(M, al_nth(0, al_car(RtItems)), true))
    end.

%% Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`.
% local
xa_m4b_collect_stub_vas(Ir, Tbl1, Seen, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 0) andalso is_list(al_nth(1, Ins))) of
                true ->
                    Nm = al_nth(1, Ins),
                    case (maps:is_key(Nm, Seen) orelse al_truthy(string_eq_at(Nm, 0, "."))) of
                        true -> xa_m4b_collect_stub_vas(al_cdr(Ir), Tbl1, Seen, Acc);
                        false ->
                            Va = xa_lbl_get_val(Nm, Tbl1),
                            xa_m4b_collect_stub_vas(
                                al_cdr(Ir),
                                Tbl1,
                                al_put(Seen, Nm, true),
                                case is_number(Va) of
                                    true -> al_cons([Nm, Va], Acc);
                                    false -> Acc
                                end
                            )
                    end;
                false -> xa_m4b_collect_stub_vas(al_cdr(Ir), Tbl1, Seen, Acc)
            end
    end.

%% Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`.
% local
xa_m4b_pin_tramp_mask(CliMainP, Tbl) ->
    M0 = case al_truthy(CliMainP) of
        true -> 1;
        false -> 0
    end,
    M1 = case is_number(xa_lbl_get_val("rt_gc_entry", Tbl)) of
        true -> (M0 bor 2);
        false -> M0
    end,
    HasTry = is_number(xa_lbl_get_val("rt_b_xa_try", Tbl)),
    M2 = case al_truthy(HasTry) of
        true -> (M1 bor 4);
        false -> case is_number(xa_lbl_get_val("rt_catch_barrier", Tbl)) of
            true -> (M1 bor 1024);
            false -> M1
        end
    end,
    M3 = case is_number(xa_lbl_get_val("rt_clone_thread", Tbl)) of
        true -> (M2 bor 8);
        false -> M2
    end,
    M4 = case is_number(xa_lbl_get_val("rt_sb_catch", Tbl)) of
        true -> (M3 bor 16);
        false -> M3
    end,
    M5 = case is_number(xa_lbl_get_val("rt_tail_guard", Tbl)) of
        true -> (M4 bor 32);
        false -> M4
    end,
    M6 = case is_number(xa_lbl_get_val("rt_call_clo_vec", Tbl)) of
        true -> (M5 bor 64);
        false -> M5
    end,
    M7 = case is_number(xa_lbl_get_val("m4b_parse_cli_dashdash", Tbl)) of
        true -> (M6 bor 128);
        false -> M6
    end,
    M8 = case is_number(xa_lbl_get_val("rt_sb_longjmp", Tbl)) of
        true -> (M7 bor 256);
        false -> M7
    end,
    M9 = case is_number(xa_lbl_get_val("rt_crc32c_hw", Tbl)) of
        true -> (M8 bor 512);
        false -> M8
    end,
    M10 = case is_number(xa_lbl_get_val("rt_x64_wr_slow", Tbl)) of
        true -> (M9 bor 2048);
        false -> M9
    end,
    M11 = case is_number(xa_lbl_get_val("m4b_detect_sse41", Tbl)) of
        true -> (M10 bor 4096);
        false -> M10
    end,
    case is_number(xa_lbl_get_val("m4b_detect_avx512vl_dq", Tbl)) of
        true -> (M11 bor 8192);
        false -> M11
    end.

%% Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
%% and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
% local
xa_m4b_pin_stubs(CliMainP, RtItems, Tbl, Vbase, RefM) ->
    RtKept = xa_m4b_rt_kept_map(RtItems, #{}),
    TrampIr = xa_air_m4b_trampoline_ir_mask(xa_m4b_pin_tramp_mask(CliMainP, Tbl)),
    StubIr = xa_air_m4b_nonjit_stubs_ir(RtKept),
    Code0 = xa_elf_code_off(),
    Sst0 = [Code0, #{}, nil],
    Sst1a = xa_stream_add_ir(TrampIr, Vbase, Sst0),
    Sst1 = case (StubIr =:= nil orelse StubIr =:= []) of
        true -> Sst1a;
        false -> xa_stream_add_ir(StubIr, Vbase, Sst1a)
    end,
    Tbl1 = xa_m4b_merge_tbl(al_nth(1, Sst1), Tbl),
    RefM1 = xa_air_m4b_collect_codeacc_lbls(al_nth(2, Sst1), RefM),
    Chunks = xa_stream_resolve_loop(al_nth(2, Sst1), Tbl1, nil),
    Bs = xa_chunks_to_bytes(Chunks),
    S0 = xa_m4b_collect_stub_vas(TrampIr, Tbl1, #{}, nil),
    S1 = xa_m4b_collect_stub_vas(StubIr, Tbl1, #{}, nil),
    al_cons([al_wrap((al_nth(0, Sst1) - Code0)), xa_m4b_sha256_hex(Bs), xa_append_fast(S0, S1)], RefM1).

%% Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization.
% local
xa_m4b_bss_pairs_to_lists(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_m4b_bss_pairs_to_lists(al_cdr(Ps), al_cons([al_car(al_car(Ps)), al_cdr(al_car(Ps))], Acc))
    end.

%% Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values.
% local
xa_m4b_init_pairs_ok_p(Ps) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case (not (is_list(Ps) andalso Ps =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Ps)) andalso
                is_number(al_car(al_car(Ps))) andalso
                (al_car(al_car(Ps)) >= 0) andalso
                is_list(al_cdr(al_car(Ps)))) of
                true -> xa_m4b_init_pairs_ok_p(al_cdr(Ps));
                false -> nil
            end
        end
    end.

%% Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids.
% local
xa_m4b_init_quos_ok_p(Qs) ->
    case (Qs =:= nil orelse Qs =:= []) of
        true -> true;
        false -> case (not (is_list(Qs) andalso Qs =/= [])) of
            true -> nil;
            false -> case (al_pairp(al_car(Qs)) andalso is_number(al_car(al_car(Qs))) andalso (al_car(al_car(Qs)) >= 0)) of
                true -> xa_m4b_init_quos_ok_p(al_cdr(Qs));
                false -> nil
            end
        end
    end.

%% Build a `str -> id` lookup map from validated `(id . str)` pairs.
% local
xa_m4b_init_pairs_to_map(Ps, M) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> M;
        false -> xa_m4b_init_pairs_to_map(al_cdr(Ps), al_put(M, al_cdr(al_car(Ps)), al_car(al_car(Ps))))
    end.

%% True when `ufns` contains a verified user function with label `flbl`.
% local
xa_m4b_ufn_has_p(Ufns, Flbl) ->
    case (Ufns =:= nil orelse Ufns =:= []) of
        true -> nil;
        false -> case (al_nth(0, al_car(Ufns)) =:= Flbl) of
            true -> true;
            false -> xa_m4b_ufn_has_p(al_cdr(Ufns), Flbl)
        end
    end.

%% Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
%% Returns `((init-va init-len init-sha256) . ref-m)`.
% local
xa_m4b_pin_init(InitArgs, Ufns, O2P, Tbl, Vbase, RefM) ->
    case (not ((is_list(InitArgs) andalso InitArgs =/= []) andalso (xa_list_len(InitArgs) =:= 7))) of
        true -> error("malformed init-args for xa_init_program regeneration");
        false ->
            Xcmid = al_nth(0, InitArgs),
            TopFn = al_nth(1, InitArgs),
            HasTop = al_nth(2, InitArgs),
            Symord = al_nth(3, InitArgs),
            Bigord = al_nth(4, InitArgs),
            Strord = al_nth(5, InitArgs),
            Quos = al_nth(6, InitArgs),
            InitVa = xa_lbl_get_val("xa_init_program", Tbl),
            case (not is_number(InitVa)) of
                true -> error("missing xa_init_program label in grounding table");
                false -> case (not (is_number(Xcmid) andalso
                    (Xcmid >= 0) andalso
                    is_list(TopFn) andalso
                    ((HasTop =:= nil orelse HasTop =:= []) orelse (HasTop =:= true)))) of
                    true -> error("invalid init-args header fields");
                    false -> case (al_truthy(HasTop) andalso (not al_truthy(xa_m4b_ufn_has_p(Ufns, ("xfn_" ++ TopFn))))) of
                        true -> error(("init-args top-fn is not a verified user function: " ++ TopFn));
                        false -> case (not (al_truthy(xa_m4b_init_pairs_ok_p(Symord)) andalso
                            al_truthy(xa_m4b_init_pairs_ok_p(Bigord)) andalso
                            al_truthy(xa_m4b_init_pairs_ok_p(Strord)) andalso
                            al_truthy(xa_m4b_init_quos_ok_p(Quos)))) of
                            true -> error("malformed init-args literal/quote tables");
                            false -> CmodInit = make_xa_cmod(
                                nil,
                                nil,
                                Xcmid,
                                #{},
                                nil,
                                #{},
                                nil,
                                case al_truthy(HasTop) of
                                    true -> [true];
                                    false -> nil
                                end,
                                #{},
                                xa_m4b_init_pairs_to_map(Symord, #{}),
                                lists:reverse(Symord),
                                xa_m4b_init_pairs_to_map(Strord, #{}),
                                lists:reverse(Strord),
                                xa_m4b_init_pairs_to_map(Bigord, #{}),
                                lists:reverse(Bigord),
                                lists:reverse(Quos),
                                nil,
                                #{},
                                #{},
                                nil,
                                #{},
                                nil,
                                "",
                                nil,
                                O2P,
                                nil,
                                nil
                            ),
                            Pos0 = al_wrap((InitVa - Vbase)),
                            Res = xa_air_m4b_compile_init_program(CmodInit, TopFn, [Pos0, #{}, nil]),
                            Sst1 = al_cdr(Res),
                            Tbl1 = xa_m4b_merge_tbl(al_nth(1, Sst1), Tbl),
                            RefM1 = xa_air_m4b_collect_codeacc_lbls(al_nth(2, Sst1), RefM),
                            Chunks = xa_stream_resolve_loop(al_nth(2, Sst1), Tbl1, nil),
                            Bs = xa_chunks_to_bytes(Chunks),
                            al_cons([InitVa, al_wrap((al_nth(0, Sst1) - Pos0)), xa_m4b_sha256_hex(Bs)], RefM1)
                        end
                    end
                end
            end
    end.

%% Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
%% relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
xa_m4b_verify_grounding(Req) ->
    BcloRefs = al_nth(0, Req),
    JitSyms = al_nth(1, Req),
    Datavaddr = al_nth(2, Req),
    Vbase = al_nth(3, Req),
    LblPairs = al_nth(4, Req),
    Ufns = al_nth(5, Req),
    RtItems = al_nth(6, Req),
    Opts = al_nth(7, Req),
    InitArgs = al_nth(8, Req),
    O2P = al_nth(0, Opts),
    CliMainP = al_nth(1, Opts),
    CoreRoots = xa_air_rt_compact_core_roots(),
    ErrRoots = xa_air_m4b_tmpl_err_roots(CoreRoots, nil),
    FpreNames = maps:keys(xa_be_x64_fpx_user_table()),
    Tbl = xa_m4b_lbl_pairs_to_tbl(LblPairs, #{}),
    StubPr = xa_m4b_pin_stubs(CliMainP, RtItems, Tbl, Vbase, #{}),
    StubPin = al_car(StubPr),
    Index = xa_comp_tmpl_index(xa_air_m4b_tmpl_texts()),
    RtPr = xa_m4b_reencode_rt_loop(RtItems, Index, O2P, Tbl, al_cdr(StubPr), nil),
    RtReenc = al_car(RtPr),
    UPr = xa_m4b_reencode_user_loop(Ufns, Vbase, Tbl, al_cdr(RtPr), nil),
    Reenc = al_car(UPr),
    InitPr = xa_m4b_pin_init(InitArgs, Ufns, O2P, Tbl, Vbase, al_cdr(UPr)),
    InitPin = al_car(InitPr),
    LiveLbls = al_cdr(InitPr),
    Rtdata = xa_air_m4b_rt_data_shaken(BcloRefs, JitSyms, LiveLbls),
    RtSplit = xa_rt_bss_split(Rtdata, 0, 49),
    Prd = xa_pass1_data(al_car(RtSplit), 0, Datavaddr, #{}),
    Rtdsz = al_car(al_cdr(Prd)),
    RtFbObjs = lists:reverse(xa_m4b_data_objs_walk(al_car(Prd), 0, Datavaddr, nil, 0, nil)),
    RtBssSize = al_car(al_cdr(RtSplit)),
    RtBssLbls = xa_m4b_bss_pairs_to_lists(al_cdr(al_cdr(RtSplit)), nil),
    RtFbBytes = xa_chunks_to_bytes(lists:reverse(xa_pass2_raw_loop(al_car(RtSplit), 0, Datavaddr, Tbl, nil))),
    RtFbSha = xa_m4b_sha256_hex(RtFbBytes),
    [
        RtFbObjs,
        Rtdsz,
        RtBssSize,
        RtBssLbls,
        CoreRoots,
        ErrRoots,
        FpreNames,
        Reenc,
        RtFbSha,
        StubPin,
        RtReenc,
        InitPin
    ].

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

