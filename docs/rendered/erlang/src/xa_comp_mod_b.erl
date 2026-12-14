% [Alien pure view (erlang) | 122 fns, 0 structs | 11 effectful]
-module(alien_mod).
-export([xa_par_pack_cacc/4, xa_push_nops/2, xa_par_unpack_pvec/7, xa_par_merge_intern_map/2, xa_par_push_vec/3, xa_par_preintern_case_key/2, xa_par_preintern_case_keys/2, xa_par_preintern_case_cls/3, xa_par_preintern_node/3, xa_par_preintern_loop/2, xa_par_preintern_defuns/2, xa_par_merge_chunks_range/18, xa_par_merge_chunks_opts/17, xa_o2_precheck_applies_p/1, xa_air_run_deferred_chk/1, xa_o2_precheck_types_with/2, xa_compile_air_a64_to_jit/3, xa_compile_air_a64_to_jit_sandbox/4, xa_compile_air_x64_to_jit/3, xa_compile_air_x64_to_jit_sandbox/4, xa_jit_host_kind/2, xa_jit_aln_std_roots/2, xa_jit_aln_demand_shake/3, xa_jit_aln_ffi_p/1, xa_jit_aln_scan_insts/4, xa_jit_aln_scan_blks/4, xa_jit_aln_scan_fns/2, xa_jit_aln_qtag/1, xa_jit_aln_qspine/2, xa_jit_aln_qmap_entries/2, xa_jit_aln_qv_ok_p/1, xa_jit_aln_tvec_loop/3, xa_jit_aln_data_ok_p/1, xa_jit_aln_whole_p/2, xa_jit_aln_compile_x64/4, xa_jit_aln_par_min/0, xa_jit_compile/3, xa_jit_compile_demand/4, xa_sbx_push_kids/8, xa_sbx_head_is/2, xa_sbx_arith_head_p/1, xa_sbx_msg_shape/0, xa_sbx_msg_cost/0, xa_sbx_step/7, xa_sbx_depth_loop/5, xa_sbx_check_depth/1, xa_jit_compile_sandbox/4, xa_jit_ext_table/2, xa_jit_x64_emit/6, xa_jit_x64_from_cmod/3, xa_jit_x64_compile/3, xa_jit_aln_fe_mod/1, xa_jit_aln_prep_fast/3, xa_jit_aln_chk_prep/1, xa_jit_aln_canon/5, xa_jit_aln_diag/2, xa_jit_aln_diag_chunk/5, xa_jit_aln_diag_whole_p/3, xa_jit_aln_diag_par/2, xa_jit_aln_chk_unique/1, xa_jit_aln_checked_compile/6, xa_jit_aln_mod_weight/4, xa_jit_aln_overlap_worth_p/2, xa_jit_aln_overlap/6, xa_umac_fw_bind_one/2, xa_umac_fw_bind_ps/2, xa_umac_fw_pat_lex/2, xa_umac_fmr_xr/3, xa_umac_fmr_out/4, xa_fev_plen_lim/3, xa_fev_plen/2, xa_fev_safe_equal/2, xa_fev_safe_member/3, xa_fev_clo_p/1, xa_fev_has_clo_p/1, xa_fev_apply_bi_sym/4, xa_fev_apply_bi/4, xa_umac_fw_mgc/3, xa_umac_fw_arg_ok_p/3, xa_umac_fchk_out_l/8, xa_umac_prescan_top/3, xa_umac_nt_desugar_fast/1, xa_umac_cmap_syms/2, xa_umac_syms_in_next/5]).

%% Split a raw byte-string chunk in reverse code accumulator `cacc` into 1..6 byte packed fixnum chunks for `i64-vec`.
% local
xa_par_pack_str(S, Pos, Cacc, RevIdx, PkFwd, RelsFwd) ->
    case (Pos =< 0) of
        true -> xa_par_pack_cacc(Cacc, RevIdx, PkFwd, RelsFwd);
        false ->
            K = case (Pos >= 6) of
                true -> 6;
                false -> Pos
            end,
            Lo = al_wrap((Pos - K)),
            W = xa_par_pack_str_word(S, Lo, Pos, 0, al_wrap((K bsl 56))),
            xa_par_pack_str(S, Lo, Cacc, al_wrap((RevIdx + 1)), al_cons(W, PkFwd), RelsFwd)
    end.

%% Pack a chunk's code accumulator into an `i64-vec` and indexed relocations (`!i64-vec` native, list fallback on Stage-0 VM).
xa_par_pack_cacc(Cacc, RevIdx, PkFwd, RelsFwd) ->
    case ((RevIdx =:= 0) andalso
        (PkFwd =:= nil orelse PkFwd =:= []) andalso
        (RelsFwd =:= nil orelse RelsFwd =:= []) andalso
        (not (al_vec(lists:duplicate(0, 0)) =:= al_vec(lists:duplicate(0, 0))))) of
        true -> Total = xa_par_count_cacc(Cacc, 0),
        case (Total =:= 0) of
            true -> [0, al_vec(lists:duplicate(0, 0)), nil];
            false -> xa_par_fill_cacc(Cacc, 0, al_wrap((Total - 1)), al_vec(lists:duplicate(Total, 0)), nil)
        end;
        false -> case (Cacc =:= nil orelse Cacc =:= []) of
            true -> [RevIdx, al_vec(PkFwd), RelsFwd];
            false -> El = al_car(Cacc),
            case (is_list(El) andalso El =/= []) of
                true -> xa_par_pack_cacc(
                    al_cdr(Cacc),
                    al_wrap((RevIdx + 1)),
                    al_cons(0, PkFwd),
                    al_cons(al_cons(RevIdx, El), RelsFwd)
                );
                false -> case is_list(El) of
                    true -> xa_par_pack_str(El, al_len(El), al_cdr(Cacc), RevIdx, PkFwd, RelsFwd);
                    false -> xa_par_pack_cacc(al_cdr(Cacc), al_wrap((RevIdx + 1)), al_cons(El, PkFwd), RelsFwd)
                end
            end
        end
    end.

%% Prepend `n` single-byte `nop` (0x90) instructions to 16-byte-align a parallel code chunk.
xa_push_nops(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_push_nops(al_wrap((N - 1)), al_cons(xa_pk1(144), Acc))
    end.

%% Unpack a worker's packed `i64-vec` and shift its relocations by `chunk-vbase` back into the master code accumulator.
xa_par_unpack_pvec(Pvec, Idx, Plen, Last, Rels, ChunkVbase, Acc) ->
    case (Idx >= Plen) of
        true -> Acc;
        false -> case ((not (Rels =:= nil orelse Rels =:= [])) andalso
            (Idx =:= al_wrap((Last - al_car(al_car(Rels)))))) of
            true -> El = al_cdr(al_car(Rels)),
            Ref = al_cons(al_car(El), al_wrap((ChunkVbase + al_cdr(El)))),
            xa_par_unpack_pvec(
                Pvec,
                al_wrap((Idx + 1)),
                Plen,
                Last,
                al_cdr(Rels),
                ChunkVbase,
                al_cons(Ref, Acc)
            );
            false -> xa_par_unpack_pvec(
                Pvec,
                al_wrap((Idx + 1)),
                Plen,
                Last,
                Rels,
                ChunkVbase,
                al_cons(al_at(Pvec, Idx), Acc)
            )
        end
    end.

%% Merge a worker's newly interned symbol/string/bignum entries into the master module intern table.
xa_par_merge_intern_map(Ord, Tbl) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Tbl;
        false ->
            It = al_car(Ord),
            case al_null(xa_sb_get(al_cdr(It), Tbl)) of
                true -> xa_par_merge_intern_map(al_cdr(Ord), xa_sb_put(al_cdr(It), al_car(It), Tbl));
                false -> xa_par_merge_intern_map(al_cdr(Ord), Tbl)
            end
    end.

%% Push all elements of a vector onto the pre-interning traversal stack.
xa_par_push_vec(V, Idx, Acc) ->
    case (Idx < 0) of
        true -> Acc;
        false -> xa_par_push_vec(V, (Idx - 1), al_cons(al_at(V, Idx), Acc))
    end.

%% Pre-intern a `case` datum (string, bignum, or non-keyword symbol) into the master module before forking parallel workers.
xa_par_preintern_case_key(K, Mod) ->
    case (K =:= nil orelse K =:= []) of
        true -> Mod;
        false -> case is_list(K) of
            true -> al_cdr(xa_cmod_intern_str(K, Mod));
            false -> case is_number(K) of
                true -> case al_truthy(xa_fixnum_fits(K)) of
                    true -> Mod;
                    false -> al_cdr(xa_cmod_intern_big(al_str(K), Mod))
                end;
                false -> case is_atom(K) of
                    true -> Low = string:lowercase(al_str(K)),
                    case ((K =:= true) orelse (Low =:= "else") orelse (Low =:= "otherwise") orelse (Low =:= "default")) of
                        true -> Mod;
                        false -> al_cdr(xa_cmod_intern_sym(Low, Mod))
                    end;
                    false -> Mod
                end
            end
        end
    end.

%% Pre-intern a list of `case` datums before parallel compilation.
xa_par_preintern_case_keys(Ks, Mod) ->
    case al_null((is_list(Ks) andalso Ks =/= [])) of
        true -> Mod;
        false -> xa_par_preintern_case_keys(al_cdr(Ks), xa_par_preintern_case_key(al_car(Ks), Mod))
    end.

%% Pre-intern all datum keys of `case` clauses and push their clause bodies onto the pre-intern traversal stack.
xa_par_preintern_case_cls(Cls, Mod, Stk) ->
    case al_null((is_list(Cls) andalso Cls =/= [])) of
        true -> al_cons(Mod, Stk);
        false ->
            Cl = al_car(Cls),
            case (is_list(Cl) andalso Cl =/= []) of
                true ->
                    Kh = al_car(Cl),
                    M1 = case (is_list(Kh) andalso Kh =/= []) of
                        true -> xa_par_preintern_case_keys(Kh, Mod);
                        false -> xa_par_preintern_case_key(Kh, Mod)
                    end,
                    xa_par_preintern_case_cls(al_cdr(Cls), M1, al_cons(al_cdr(Cl), Stk));
                false -> xa_par_preintern_case_cls(al_cdr(Cls), Mod, Stk)
            end
    end.

%% Pre-intern one node directly along list spines, skipping symbol/fixnum heads with zero stack consing while
%% preserving exact left-to-right literal intern order.
xa_par_preintern_node(Cur, Rem, Mod) ->
    case (is_list(Cur) andalso Cur =/= []) of
        true -> Hd = al_car(Cur),
        Tl = al_cdr(Cur),
        case (Hd =:= quote) of
            true -> M1 = case (is_list(Tl) andalso Tl =/= []) of
                true ->
                    Qv = al_car(Tl),
                    case is_list(Qv) of
                        true -> al_cdr(xa_cmod_intern_str(Qv, Mod));
                        false -> case is_number(Qv) of
                            true -> case al_truthy(xa_fixnum_fits(Qv)) of
                                true -> Mod;
                                false -> al_cdr(xa_cmod_intern_big(al_str(Qv), Mod))
                            end;
                            false -> case (is_atom(Qv) andalso (not (Qv =:= nil orelse Qv =:= [])) andalso (not (Qv =:= true))) of
                                true -> al_cdr(xa_cmod_intern_sym(al_str(Qv), Mod));
                                false -> Mod
                            end
                        end
                    end;
                false -> Mod
            end,
            case (Rem =:= nil orelse Rem =:= []) of
                true -> M1;
                false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), M1)
            end;
            false -> case ((Hd =:= 'case') andalso (is_list(Tl) andalso Tl =/= [])) of
                true -> Pr = xa_par_preintern_case_cls(al_cdr(Tl), Mod, al_cons(al_car(Tl), Rem)),
                xa_par_preintern_loop(al_cdr(Pr), al_car(Pr));
                false -> case (is_list(Hd) andalso Hd =/= []) of
                    true -> xa_par_preintern_node(
                        Hd,
                        case (Tl =:= nil orelse Tl =:= []) of
                            true -> Rem;
                            false -> al_cons(Tl, Rem)
                        end,
                        Mod
                    );
                    false -> case (is_atom(Hd) orelse (Hd =:= nil orelse Hd =:= [])) of
                        true -> case (not (Tl =:= nil orelse Tl =:= [])) of
                            true -> xa_par_preintern_node(Tl, Rem, Mod);
                            false -> case (Rem =:= nil orelse Rem =:= []) of
                                true -> Mod;
                                false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), Mod)
                            end
                        end;
                        false -> case is_list(Hd) of
                            true -> M1_1 = al_cdr(xa_cmod_intern_str(Hd, Mod)),
                            case (not (Tl =:= nil orelse Tl =:= [])) of
                                true -> xa_par_preintern_node(Tl, Rem, M1_1);
                                false -> case (Rem =:= nil orelse Rem =:= []) of
                                    true -> M1_1;
                                    false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), M1_1)
                                end
                            end;
                            false -> case is_number(Hd) of
                                true -> M1_2 = case al_truthy(xa_fixnum_fits(Hd)) of
                                    true -> Mod;
                                    false -> al_cdr(xa_cmod_intern_big(al_str(Hd), Mod))
                                end,
                                case (not (Tl =:= nil orelse Tl =:= [])) of
                                    true -> xa_par_preintern_node(Tl, Rem, M1_2);
                                    false -> case (Rem =:= nil orelse Rem =:= []) of
                                        true -> M1_2;
                                        false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), M1_2)
                                    end
                                end;
                                false -> case (is_tuple(Hd) andalso element(1, Hd) =:= al_vec) of
                                    true -> xa_par_preintern_loop(
                                        xa_par_push_vec(
                                            Hd,
                                            (al_len(Hd) - 1),
                                            case (Tl =:= nil orelse Tl =:= []) of
                                                true -> Rem;
                                                false -> al_cons(Tl, Rem)
                                            end
                                        ),
                                        Mod
                                    );
                                    false -> case (not (Tl =:= nil orelse Tl =:= [])) of
                                        true -> xa_par_preintern_node(Tl, Rem, Mod);
                                        false -> case (Rem =:= nil orelse Rem =:= []) of
                                            true -> Mod;
                                            false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), Mod)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        false -> case is_list(Cur) of
            true -> M1_3 = al_cdr(xa_cmod_intern_str(Cur, Mod)),
            case (Rem =:= nil orelse Rem =:= []) of
                true -> M1_3;
                false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), M1_3)
            end;
            false -> case is_number(Cur) of
                true -> M1_4 = case al_truthy(xa_fixnum_fits(Cur)) of
                    true -> Mod;
                    false -> al_cdr(xa_cmod_intern_big(al_str(Cur), Mod))
                end,
                case (Rem =:= nil orelse Rem =:= []) of
                    true -> M1_4;
                    false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), M1_4)
                end;
                false -> case (is_tuple(Cur) andalso element(1, Cur) =:= al_vec) of
                    true -> xa_par_preintern_loop(xa_par_push_vec(Cur, (al_len(Cur) - 1), Rem), Mod);
                    false -> case (Rem =:= nil orelse Rem =:= []) of
                        true -> Mod;
                        false -> xa_par_preintern_node(al_car(Rem), al_cdr(Rem), Mod)
                    end
                end
            end
        end
    end.

%% Visit literals in source order so parallel workers share the same pre-assigned IDs.
xa_par_preintern_loop(Stk, Mod) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Mod;
        false -> xa_par_preintern_node(al_car(Stk), al_cdr(Stk), Mod)
    end.

%% Pre-intern literals across all module functions (including `--trace` wrappers) prior to 4-way parallel codegen.
xa_par_preintern_defuns(Names, Mod) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Mod;
        false ->
            Fname = al_car(Names),
            Frec = al_cdr(xa_sb_get(Fname, xa_cmod_xcmfuns(Mod))),
            Tr = xa_maybe_trace_fn(Fname, al_nth(2, Frec), al_nth(3, Frec), Mod),
            xa_par_preintern_defuns(al_cdr(Names), xa_par_preintern_loop([al_cdr(Tr)], Mod))
    end.

%% Merge parallel worker chunk outputs in `[idx, end-idx)` (relocated code/vecs, labels, cold IR, interned literals, data) into the master module.
xa_par_merge_chunks_range(ResVec, Idx, EndIdx, Mod1b, Vbase, Pos, Gtbl, Acc, Cold, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data, KeepVecP) ->
    case (Idx >= EndIdx) of
        true ->
            Mod2 = xa_cmod_upd(
                Mod1b,
                ':code',
                nil,
                ':cold',
                Cold,
                ':id',
                (xa_cmod_xcmid(Mod1b) + ((EndIdx + 1) * 10000000)),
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
            [Mod2 | [Pos, Gtbl, Acc]];
        false ->
            Cres = al_at(ResVec, Idx),
            Cpos = al_nth(0, Cres),
            Plen = al_nth(1, Cres),
            Pvec = al_nth(2, Cres),
            Rels = al_nth(3, Cres),
            Sdefs = al_nth(4, Cres),
            Cvbase = al_wrap((Vbase + Pos)),
            Gtbl1 = xa_rt_bss_bind_labels(Sdefs, Cvbase, Gtbl),
            Acc1 = case al_truthy(KeepVecP) of
                true ->
                    case (Plen =:= 0) of
                        true -> Acc;
                        false -> al_cons(al_vec([Pvec, Plen, Rels, Cvbase]), Acc)
                    end;
                false -> xa_par_unpack_pvec(Pvec, 0, Plen, al_wrap((Plen - 1)), Rels, Cvbase, Acc)
            end,
            Cold1 = xa_append_fast(al_nth(5, Cres), Cold),
            Csyms = al_nth(6, Cres),
            Cstrs = al_nth(7, Cres),
            Cbigs = al_nth(8, Cres),
            Syms1 = xa_par_merge_intern_map(Csyms, Syms),
            Symord1 = xa_append_fast(Csyms, Symord),
            Strs1 = xa_par_merge_intern_map(Cstrs, Strs),
            Strord1 = xa_append_fast(Cstrs, Strord),
            Bigs1 = xa_par_merge_intern_map(Cbigs, Bigs),
            Bigord1 = xa_append_fast(Cbigs, Bigord),
            Quos1 = xa_append_fast(al_nth(9, Cres), Quos),
            Data1 = xa_append_fast(al_nth(10, Cres), Data),
            xa_par_merge_chunks_range(
                ResVec,
                al_wrap((Idx + 1)),
                EndIdx,
                xa_dws_merge_dbg_cmod(Mod1b, Cres, 11),
                Vbase,
                al_wrap((Pos + Cpos)),
                Gtbl1,
                Acc1,
                Cold1,
                Syms1,
                Symord1,
                Strs1,
                Strord1,
                Bigs1,
                Bigord1,
                Quos1,
                Data1,
                KeepVecP
            )
    end.

%% Merge all parallel worker chunk outputs in `res-vec` into the master module.
xa_par_merge_chunks_opts(ResVec, Idx, Mod1b, Vbase, Pos, Gtbl, Acc, Cold, Syms, Symord, Strs, Strord, Bigs, Bigord, Quos, Data, KeepVecP) ->
    xa_par_merge_chunks_range(
        ResVec,
        Idx,
        al_len(ResVec),
        Mod1b,
        Vbase,
        Pos,
        Gtbl,
        Acc,
        Cold,
        Syms,
        Symord,
        Strs,
        Strord,
        Bigs,
        Bigord,
        Quos,
        Data,
        KeepVecP
    ).

%% Whether `xa-o2-precheck-types-with` checks anything (it returns non-nil exactly then).
xa_o2_precheck_applies_p(Mod) ->
    (not (al_truthy(xa_cmod_no_typecheck_p(Mod)) orelse
    al_truthy(xa_typ_table_empty_p(xa_cmod_typtbl(Mod))))).

%% Run a deferred frontend type check: `(o2pre mod mres)` (the `-O2` declared-type precheck) or `(gtyp names funs tops
%% ft2 st0 msets wlim)` (the generic checker over the pre-strip bodies). Both only validate, raising on a type error, so
%% this returns `t`.
xa_air_run_deferred_chk(Chk) ->
    case (Chk =:= nil orelse Chk =:= []) of
        true -> true;
        false -> case (al_car(Chk) =:= o2pre) of
            true -> _M = xa_o2_precheck_types_with(al_nth(1, Chk), al_nth(2, Chk)),
            true;
            false -> _G = xa_gtyp_check_mod_lim(
                al_nth(1, Chk),
                al_nth(2, Chk),
                al_nth(3, Chk),
                al_nth(4, Chk),
                al_nth(5, Chk),
                al_nth(6, Chk),
                al_nth(7, Chk)
            ),
            true
        end
    end.

%% Type-check declared annotations on the un-rewritten module before `-O2` transforms can simplify expressions away,
%% reusing precomputed `mres-tbl` entries during fixparam inference.
xa_o2_precheck_types_with(Mod, MresTbl) ->
    case (al_truthy(xa_cmod_no_typecheck_p(Mod)) orelse
        al_truthy(xa_typ_table_empty_p(xa_cmod_typtbl(Mod)))) of
        true -> nil;
        false -> xa_infer_types_mod_opts(xa_infer_fixparams_with(Mod, MresTbl), true, nil)
    end.

%% Dispatch AArch64 W^X JIT compilation to the AIR AArch64 backend.
% !caps: (!jit !io !try)
xa_compile_air_a64_to_jit(Forms, Symalist, Jitvbase) ->
    xa_be_a64_compile_jit(Forms, Symalist, Jitvbase).

%% Dispatch sandboxed AArch64 W^X JIT compilation to the AIR AArch64 backend.
% !caps: !io
xa_compile_air_a64_to_jit_sandbox(Forms0, Symalist, Jitvbase, Caps) ->
    xa_be_a64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps).

%% Dispatch x86-64 W^X JIT compilation to the AIR x86-64 backend.
% !caps: (!jit !io !try)
xa_compile_air_x64_to_jit(Forms, Symalist, Jitvbase) ->
    xa_be_x64_compile_jit(Forms, Symalist, Jitvbase).

%% Dispatch sandboxed x86-64 W^X JIT compilation to the AIR x86-64 backend.
% !caps: !io
xa_compile_air_x64_to_jit_sandbox(Forms0, Symalist, Jitvbase, Caps) ->
    xa_be_x64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps).

%% Find the JIT host's runtime architecture marker in its `rt_jit_symtab` alist: `air-a64` (AArch64 takes precedence
%% if both markers are present), `air-x64`, or nil when the table carries neither marker. `xa-jit-sym-skip` with the
%% marker lengths 13 and 17 (mask 139264) jumps between the only entries a marker name could match.
xa_jit_host_kind(Symalist, AirX64P) ->
    C = xa_jit_sym_skip(Symalist, 139264),
    case (C =:= nil orelse C =:= []) of
        true -> case al_truthy(AirX64P) of
            true -> 'air-x64';
            false -> nil
        end;
        false -> case (al_car(al_car(C)) =:= "__xa_arch_a64") of
            true -> 'air-a64';
            false -> case (al_car(al_car(C)) =:= "__xa_arch_x64_air") of
                true -> xa_jit_host_kind(al_cdr(C), true);
                false -> xa_jit_host_kind(al_cdr(C), AirX64P)
            end
        end
    end.

%% Embedded-stdlib functions a demand-compiled `--jit-aln` unit keeps as roots: every hook the whole-program JIT
%% shake keeps (`xa-shake-mod`), the variadic `apply` proper-list guard, and the AIR builds' hook-mask roots
%% (`xa-air-std-roots`), since lowering may call them by label; a root the program does not define is ignored.
xa_jit_aln_std_roots(Mod, Uforms) ->
    Aot = xa_air_std_roots(nil, xa_air_needed_hook_mask(Uforms, nil, nil), xa_cmod_trace_fn(Mod)),
    ["xa-std-proper-list-p" | ["xa-std-parse-lisp" | ["xa-std-format-sexp" | ["xa-std-format-program" | ["xa-std-sort-keys" | al_cons("xa-std-f64-parse", Aot)]]]]].

%% Restrict a fully checked JIT module to the functions reachable from `entry`, the top-level forms and the stdlib
%% roots (BFS over the call graph, as AIR builds shake); lowering and codegen then see only the kept functions.
xa_jit_aln_demand_shake(Mod, Uforms, Entry) ->
    R0 = xa_shake_seed_names(xa_jit_aln_std_roots(Mod, Uforms), xa_cmod_xcmfuns(Mod), nil, nil),
    xa_shake_mod_finish(Mod, [Entry], R0).

%% True when the module declares an `extern-c` or `export-c` binding. The x86-64 JIT host links no FFI runtime, so such
%% a unit keeps the whole-program compile and fails exactly as it does, unreachable FFI calls included.
xa_jit_aln_ffi_p(Mod) ->
    Ffi = xa_cmod_ffi(Mod),
    ((is_list(Ffi) andalso Ffi =/= []) andalso
        ((not al_null(al_car(Ffi))) orelse (not al_null(al_cdr(Ffi))))).

%% Scan instructions `i..n-1` of one AIR block: nil on a `call.ext`/`call.ext.raw` (an FFI call the JIT cannot link),
%% else `need` extended with the name of every `call.rt` runtime target.
xa_jit_aln_scan_insts(Insts, I, N, Need) ->
    case (I >= N) of
        true -> Need;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = xa_air_inst_op(Ins),
            case ((Op =:= "call.ext") orelse (Op =:= "call.ext.raw")) of
                true -> nil;
                false -> case (Op =:= "call.rt") of
                    true -> A0 = al_car(xa_air_inst_args(Ins)),
                    Nm = case ((is_list(A0) andalso A0 =/= []) andalso (al_car(A0) =:= 'imm-sym')) of
                        true -> al_nth(1, A0);
                        false -> nil
                    end,
                    xa_jit_aln_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        case (is_list(Nm) andalso (not maps:is_key(Nm, Need))) of
                            true -> al_put(Need, Nm, true);
                            false -> Need
                        end
                    );
                    false -> xa_jit_aln_scan_insts(Insts, al_wrap((I + 1)), N, Need)
                end
            end
    end.

%% Scan blocks `i..n-1` of one AIR function with `xa-jit-aln-scan-insts` (nil stays nil).
xa_jit_aln_scan_blks(Blks, I, N, Need) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> nil;
        false -> case (I >= N) of
            true -> Need;
            false -> Insts = xa_air_blk_insts(xa_air_v_blk_at(Blks, I)),
            xa_jit_aln_scan_blks(
                Blks,
                al_wrap((I + 1)),
                N,
                xa_jit_aln_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Need)
            )
        end
    end.

%% Scan every function of a lowered AIR module: the set of `call.rt` target names, or nil on an FFI call.
xa_jit_aln_scan_fns(Fns, Need) ->
    case (Need =:= nil orelse Need =:= []) of
        true -> nil;
        false -> case (Fns =:= nil orelse Fns =:= []) of
            true -> Need;
            false -> Blks = xa_air_fn_blocks(al_car(Fns)),
            xa_jit_aln_scan_fns(al_cdr(Fns), xa_jit_aln_scan_blks(Blks, 0, xa_air_v_nblks(Blks), Need))
        end
    end.

%% `vec` or `map` when quoted datum `qv` is a cons headed by the `__xa_vec_lit` / `__xa_map_lit` literal tag that
%% `xa-init-build-qval` decodes, else nil.
xa_jit_aln_qtag(Qv) ->
    case ((is_list(Qv) andalso Qv =/= []) andalso is_atom(al_car(Qv))) of
        true ->
            S = al_str(al_car(Qv)),
            case (S =:= "__xa_vec_lit") of
                true -> vec;
                false -> case (S =:= "__xa_map_lit") of
                    true -> map;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Push the elements of a quoted list spine and its tail onto `stk`, stopping like `xa-be-a64-q-list-split` at a cell headed
%% by a literal tag (the init builder decodes that tail as a vector or map literal).
xa_jit_aln_qspine(Xs, Stk) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> al_cons(Xs, Stk);
        false -> case (not al_null(xa_jit_aln_qtag(Xs))) of
            true -> al_cons(Xs, Stk);
            false -> xa_jit_aln_qspine(al_cdr(Xs), al_cons(al_car(Xs), Stk))
        end
    end.

%% Push the entries of a quoted map literal's pair list onto `stk`, or `bad` unless it is a proper list whose every
%% entry builds a cons (`rt_b_map_from_pairs` raises "Expected pair" at JIT init on anything else; conservative).
xa_jit_aln_qmap_entries(Pairs, Stk) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Stk;
        false -> case (not (is_list(Pairs) andalso Pairs =/= [])) of
            true -> bad;
            false -> case ((not al_pairp(al_car(Pairs))) orelse (not al_null(xa_jit_aln_qtag(al_car(Pairs))))) of
                true -> bad;
                false -> xa_jit_aln_qmap_entries(al_cdr(Pairs), al_cons(al_car(Pairs), Stk))
            end
        end
    end.

%% True when every quoted datum on `stk` (normalized as `xa-cmod-add-quote` receives it) builds at JIT init without
%% error: the atoms `xa-init-build-qval` accepts, proper `__xa_vec_lit` element lists, list spines and map literals
%% whose entries are conses. Anything else is reported unsafe.
xa_jit_aln_qv_ok_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Qv = al_car(Stk),
            Rest = al_cdr(Stk),
            case ((Qv =:= nil orelse Qv =:= []) orelse
                is_number(Qv) orelse
                is_list(Qv) orelse
                is_atom(Qv) orelse
                is_float(Qv)) of
                true -> xa_jit_aln_qv_ok_p(Rest);
                false -> case (not (is_list(Qv) andalso Qv =/= [])) of
                    true -> nil;
                    false -> case xa_jit_aln_qtag(Qv) of
                        vec -> case (xa_chk_plen(al_cdr(Qv), 0) < 0) of
                            true -> nil;
                            false -> xa_jit_aln_qv_ok_p(xa_append_fast(al_cdr(Qv), Rest))
                        end;
                        map -> S2 = xa_jit_aln_qmap_entries(al_cdr(Qv), Rest),
                        case (S2 =:= bad) of
                            true -> nil;
                            false -> xa_jit_aln_qv_ok_p(S2)
                        end;
                        _ -> xa_jit_aln_qv_ok_p(xa_jit_aln_qspine(Qv, Rest))
                    end
                end
            end
    end.

%% True when elements `i..n-1` of a typed-vector data payload are all fixnums.
xa_jit_aln_tvec_loop(V, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(begin
            X = al_at(V, I),
            case is_number(X) of true -> xa_fixnum_fits(X); false -> nil end
        end) of
            true -> xa_jit_aln_tvec_loop(V, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% True when every data item of a lowered module (`(label kind payload)`) is one the x86-64 backend emits and the JIT
%% init builds without error: quoted pair/vector/map literals pass `xa-jit-aln-qv-ok-p`, typed-vector payloads are nil
%% or vectors of fixnums, and other kinds never fail.
xa_jit_aln_data_ok_p(Items) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> true;
        false ->
            It = al_car(Items),
            Kind = al_nth(1, It),
            Payload = al_nth(2, It),
            Ok = case ((Kind =:= "pair") orelse (Kind =:= "vec") orelse (Kind =:= "map")) of
                true -> xa_jit_aln_qv_ok_p([xa_be_x64_norm_qval(Payload)]);
                false -> case ((Kind =:= "u8-vec") orelse (Kind =:= "i32-vec") orelse (Kind =:= "i64-vec")) of
                    true -> case (Payload =:= nil orelse Payload =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (is_tuple(Payload) andalso element(1, Payload) =:= al_vec) of
                                true ->
                                    xa_jit_aln_tvec_loop(Payload, 0, al_len(Payload));
                                false -> nil
                            end
                    end;
                    false -> true
                end
            end,
            case al_truthy(Ok) of
                true -> xa_jit_aln_data_ok_p(al_cdr(Items));
                false -> nil
            end
    end.

%% True when the whole module, lowered for diagnostics, holds something whose codegen, linking or init could fail:
%% an FFI call, a `call.rt` target missing from the host JIT symbol table, or quoted/typed-vector data the init could
%% reject. Such a unit keeps the whole-program compile, so unreachable code fails exactly as it does there.
xa_jit_aln_whole_p(Hmod, Symalist) ->
    Need = xa_jit_aln_scan_fns(xa_air_mod_funcs(Hmod), #{}),
    case (Need =:= nil orelse Need =:= []) of
        true -> true;
        false -> case (not al_truthy(xa_jit_aln_data_ok_p(xa_air_mod_data(Hmod)))) of
            true -> true;
            false -> case (al_len(Need) =:= 0) of
                true -> nil;
                false -> (not (al_len(xa_jit_ext_table(Symalist, Need)) =:= al_len(Need)))
            end
        end
    end.

%% Demand-driven x86-64 compile of the top-level `--jit-aln <file> --call <entry>` unit: every front-end, lowering,
%% codegen, link and init diagnostic of the whole program fires as in the whole-program compile (`xa-jit-aln-canon`).
%% After user macro expansion the overlapped pipeline (`xa-jit-aln-overlap`) runs; if it raises anything, the
%% backend's whole-program JIT front end and the canonical demand compile run instead, outside the trap, so every
%% error (and which error wins) is exactly the canonical one. User macros are pure (sandboxed expanders), so the
%% fallback may expand them again.
% !caps: (!jit !io !try)
xa_jit_aln_compile_x64(Forms, Symalist, Jitvbase, Entry) ->
    Upm = xa_expand_user_macros_pm(Forms, nil, nil),
    Uforms = al_car(Upm),
    Pm = al_cdr(Upm),
    Embed = case xa_forms_use_std_p([Uforms]) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_air_rest_apply_plp_p(Uforms)
    end,
    R = al_try(fun() -> xa_jit_aln_overlap(Uforms, Embed, Symalist, Jitvbase, Entry, Pm) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false ->
            Fr = xa_be_x64_jit_frontend(Forms),
            xa_jit_aln_canon(al_car(Fr), al_cdr(Fr), Symalist, Jitvbase, Entry)
    end.

%% Function count from which `xa-jit-x64-from-cmod` fans its optimizer and codegen out over the worker pool
%% (`xa-air-opt-hl-fns`, `xa-be-x64-jit-compile-irs`). A parallel map nested in a pool task runs inline, so a module
%% this large compiles on the calling thread after the overlapped checks rather than inside one of their tasks (the
%% checks themselves, and the diagnostics lowering, are single-threaded).
xa_jit_aln_par_min() ->
    24.

%% W^X JIT entry the runtime looks up by name: compile user forms into a relocatable code/data payload at `jitvbase`
%% with the AIR backend matching the host runtime's architecture marker; raises when the host carries no marker.
% !caps: (!jit !io !try)
xa_jit_compile(Forms, Symalist, Jitvbase) ->
    case xa_jit_host_kind(Symalist, nil) of
        'air-a64' -> xa_be_a64_compile_jit(Forms, Symalist, Jitvbase);
        'air-x64' -> xa_jit_x64_compile(Forms, Symalist, Jitvbase);
        _ -> error("xa-jit-compile: the JIT host runtime carries no architecture marker")
    end.

%% W^X JIT entry `rt_w2s_jit_cli_exec` alone calls (out of band, by export name) for the top-level
%% `--jit-aln <file> --call <entry>` unit; nested `xa-jit-call` compiles and source forms cannot reach it. The x86-64
%% backend compiles only what `entry` and the top-level forms reach (`xa-jit-aln-compile-x64`); AArch64 compiles the
%% whole program.
% !caps: (!jit !io !try)
xa_jit_compile_demand(Forms, Symalist, Jitvbase, Entry) ->
    case xa_jit_host_kind(Symalist, nil) of
        'air-a64' -> xa_be_a64_compile_jit(Forms, Symalist, Jitvbase);
        'air-x64' -> case (is_list(Entry) andalso (al_len(Entry) > 0)) of
            true -> xa_jit_aln_compile_x64(Forms, Symalist, Jitvbase, Entry);
            false -> xa_jit_x64_compile(Forms, Symalist, Jitvbase)
        end;
        _ -> error("xa-jit-compile: the JIT host runtime carries no architecture marker")
    end.

%% Sandbox source shape/cost guard. Compilation runs before fuel applies and the compiler recurses over the
%% source shape, so hostile sources could (a) overflow the native stack of the host/daemon (nested ~10^5
%% deep, one list ~10^5 wide, or a few hundred wide levels whose pending cdr frames add up) or (b) burn
%% minutes of compile CPU in super-linear paths: n-ary + - * (quadratic desugaring, ~0.6 s at 1024 args),
%% nested lambdas (closure conversion ~cubic in the nesting depth, ~20 s at depth 250) and lambdas that
%% capture many variables (~0.14 ms per captured reference per enclosing lambda, ~10 s at 2000 x 24).
%% Iterative walk (explicit stack of (form depth lambda-ctx)); every list element sits one level below its
%% list (quoted data counts too). Limits: nesting depth 256, 2048 elements per list, 10000 list elements in
%% total, lambda nesting depth 24, sum over (+ - *) forms of (argument count)^2 <= 131072 (one 362-argument
%% form), and a lambda-capture budget of 1500 (every symbol element inside a lambda, call heads included --
%% captured variables can be called, `(v0) (v1) ...` --, counts once per enclosing lambda: an upper bound on
%% the captured references). Worst-case compile time at the limits is
%% ~0.5 s (many distinct quoted symbols dominate). The loop returns t or the error text.
xa_sbx_push_kids(X, D, Ld, Inq, Wlim, N, Syms, Stk) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case (N >= Wlim) of
                true -> "wide";
                false ->
                    Stk1 = case al_pairp(al_car(X)) of
                        true -> al_cons([al_car(X), D, Ld, Inq], Stk);
                        false -> Stk
                    end,
                    Syms1 = case is_atom(al_car(X)) of
                        true -> (Syms + 1);
                        false -> Syms
                    end,
                    xa_sbx_push_kids(al_cdr(X), D, Ld, Inq, Wlim, (N + 1), Syms1, Stk1)
            end;
        false -> [Stk, N, Syms]
    end.

%% Check whether a list form's head is a symbol matching `nm` for sandbox source shape/cost guards.
xa_sbx_head_is(Form, Nm) ->
    case (is_list(Form) andalso Form =/= []) of
        true ->
            Hd = al_car(Form),
            case is_atom(Hd) of
                true -> (al_str(Hd) =:= Nm);
                false -> nil
            end;
        false -> nil
    end.

%% Check whether a form is an n-ary `+`, `-`, or `*` expression subject to the quadratic argument budget.
xa_sbx_arith_head_p(Form) ->
    case al_truthy(xa_sbx_head_is(Form, "+")) of
        true -> true;
        false -> case al_truthy(xa_sbx_head_is(Form, "-")) of
            true -> true;
            false -> xa_sbx_head_is(Form, "*")
        end
    end.

%% Return the canonical error message for sandbox sources exceeding nesting depth or list-element size limits.
xa_sbx_msg_shape() ->
    "Sandbox source too large (list nesting > 256, > 2048 elements per list or > 10000 in total)".

%% Return the canonical error message for sandbox sources exceeding arithmetic, lambda-depth, or capture-budget limits.
xa_sbx_msg_cost() ->
    "Sandbox source too expensive to compile (n-ary + - * argument budget, lambda nesting > 24 or lambda capture budget exceeded)".

%% Update total element count, quadratic arithmetic weight, and lambda-capture budget after expanding one list node.
xa_sbx_step(R, Form, Ld, Tot, Wtot, Lw, Maxd) ->
    Tot2 = (Tot + al_nth(1, R)),
    case (Tot2 > 10000) of
        true -> xa_sbx_msg_shape();
        false ->
            Argc = (al_nth(1, R) - 1),
            W2 = case al_truthy(xa_sbx_arith_head_p(Form)) of
                true -> (Wtot + (Argc * Argc));
                false -> Wtot
            end,
            Lw2 = (Lw + (Ld * al_nth(2, R))),
            case (W2 > 131072) of
                true -> xa_sbx_msg_cost();
                false -> case (Lw2 > 1500) of
                    true -> xa_sbx_msg_cost();
                    false -> xa_sbx_depth_loop(al_car(R), Maxd, Tot2, W2, Lw2)
                end
            end
    end.

%% Iterative worklist checker enforcing nesting depth, list width, total size, lambda depth, and compile-cost budgets on sandbox input.
xa_sbx_depth_loop(Stk, Maxd, Tot, Wtot, Lw) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false ->
            Top = al_car(Stk),
            Form = al_car(Top),
            D = al_nth(1, Top),
            Ld = (al_nth(2, Top) + case al_truthy(xa_sbx_head_is(Form, "lambda")) of
    true -> 1;
    false -> 0
end),
            Inq = case al_nth(3, Top) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_sbx_head_is(Form, "quote")
            end,
            case (D > Maxd) of
                true -> xa_sbx_msg_shape();
                false -> case (Ld > 24) of
                    true -> xa_sbx_msg_cost();
                    false -> R = xa_sbx_push_kids(
                        Form,
                        (D + 1),
                        Ld,
                        Inq,
                        case al_truthy(Inq) of
                            true -> 4096;
                            false -> 2048
                        end,
                        0,
                        0,
                        al_cdr(Stk)
                    ),
                    case is_list(R) of
                        true -> xa_sbx_msg_shape();
                        false -> xa_sbx_step(R, Form, Ld, Tot, Wtot, Lw, Maxd)
                    end
                end
            end
    end.

%% Validate sandbox source shape and compile-cost limits before running macro expansion or codegen.
xa_sbx_check_depth(Forms) ->
    R = xa_sbx_depth_loop([[Forms, 0, 0, nil]], 256, 0, 0, 0),
    case is_list(R) of
        true -> error(R);
        false -> true
    end.

%% Sandbox JIT entry the runtime looks up by name: the hardened AIR sandbox compile (AST shape/cost limits, purity,
%% capability isolation, fuel checks, no defmacro) for the host runtime's architecture, routed like `xa-jit-compile`.
% !caps: !io
xa_jit_compile_sandbox(Forms0, Symalist, Jitvbase, Caps) ->
    case xa_jit_host_kind(Symalist, nil) of
        'air-a64' -> xa_be_a64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps);
        'air-x64' -> xa_be_x64_compile_jit_sandbox(Forms0, Symalist, Jitvbase, Caps);
        _ -> error("xa-jit-compile-sandbox: the JIT host runtime carries no architecture marker")
    end.

%% The first cell of `symalist` (or nil) whose entry name is a string with length bit set in `lmask` (lengths of 60
%% and more always pass), see `xa-jit-sym-len-mask`. A call-free loop (one tag and one length test per entry, no string
%% comparison or hashing) that walks the ~1,170-entry runtime alist in registers; it takes `(car (car cell))` of every
%% cell it passes, so a malformed alist raises exactly where a name-comparing walk would.
% local
xa_jit_sym_skip(Symalist, Lmask) ->
    case (Symalist =:= nil orelse Symalist =:= []) of
        true -> nil;
        false ->
            Nm = al_car(al_car(Symalist)),
            case (is_list(Nm) andalso
                al_truthy(begin
                    N = al_len(Nm),
                    ((N >= 60) orelse (not ((Lmask band al_wrap((1 bsl (N band 63)))) =:= 0)))
                end)) of
                true -> Symalist;
                false -> xa_jit_sym_skip(al_cdr(Symalist), Lmask)
            end
    end.

%% Bit `n` of the result is set for every name length `n` < 60 in `names`; -1 (every bit) once a name is 60 bytes or
%% longer, so `xa-jit-sym-skip` can rule out an alist entry by its length alone without missing a needed name.
% local
xa_jit_sym_len_mask(Names, Mask) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Mask;
        false -> case (Mask < 0) of
            true -> Mask;
            false -> N = al_len(al_car(Names)),
            xa_jit_sym_len_mask(
                al_cdr(Names),
                case (N < 60) of
                    true -> (Mask bor al_wrap((1 bsl (N band 63))));
                    false -> -1
                end
            )
        end
    end.

%% Bind the host symbols in `need` to their `rt_jit_symtab` addresses in one walk over `symalist`, inserting exactly
%% what `xa-be-x64-jit-ext-need` inserts in the same order (only names in `need`; a later duplicate wins), so the
%% external table and the linked bytes are identical. `xa-jit-sym-skip` passes over every entry whose name length bit
%% is clear in `lmask` (`xa-jit-sym-len-mask` of the needed names) without hashing its name: a unit typically needs a
%% handful of the ~1,170 host symbols, so only the few same-length names reach the string-keyed `need` probe.
% local
xa_jit_ext_bind(Symalist, Need, Lmask, Tbl) ->
    C = xa_jit_sym_skip(Symalist, Lmask),
    case (C =:= nil orelse C =:= []) of
        true -> Tbl;
        false ->
            Ent = al_car(C),
            Nm = al_car(Ent),
            xa_jit_ext_bind(
                al_cdr(C),
                Need,
                Lmask,
                case maps:is_key(Nm, Need) of
                    true -> al_put(Tbl, Nm, al_cdr(Ent));
                    false -> Tbl
                end
            )
    end.

%% The external table of a unit needing the host symbols in `need` (empty when it needs none).
xa_jit_ext_table(Symalist, Need) ->
    case (al_len(Need) =:= 0) of
        true -> #{};
        false -> xa_jit_ext_bind(Symalist, Need, xa_jit_sym_len_mask(maps:keys(Need), 0), #{})
    end.

%% `xa-be-x64-emit-jit` (keep the two in step) with the host-symbol table bound by `xa-jit-ext-table`: links user, init
%% and top-level IR plus data into a W^X JIT package at `jitvbase` (user functions precede `xa_init_program`, top-level
%% code and far veneers follow it). The table holds only the externals the unit references (per call, nothing shared
%% or stale across threads or units) and doubles as the assembler seed, so the package is byte-identical to the
%% backend entry's (`xa-compile-air-x64-to-jit`).
xa_jit_x64_emit(UIrs, InitIr, TopIrs, Udata, Symalist, Jitvbase) ->
    UN = xa_be_x64_jit_norm_irs(UIrs, nil),
    InitN = xa_norm_insts(InitIr),
    TopN = xa_be_x64_jit_norm_irs(TopIrs, nil),
    UdataN = xa_norm_insts(Udata),
    LocalLbls = begin
        _Th1 = #{},
        _Th2 = xa_be_x64_jit_collect_irs_lbls(UN, _Th1),
        _Th3 = xa_be_x64_jit_collect_lbls(InitN, _Th2),
        _Th4 = xa_be_x64_jit_collect_irs_lbls(TopN, _Th3),
        xa_be_x64_jit_collect_lbls(UdataN, _Th4)
    end,
    Need = begin
        _Th1_1 = #{},
        _Th2_1 = xa_be_x64_jit_need_irs(UN, LocalLbls, _Th1_1),
        _Th3_1 = xa_be_x64_jit_need_lbls(InitN, LocalLbls, _Th2_1),
        _Th4_1 = xa_be_x64_jit_need_irs(TopN, LocalLbls, _Th3_1),
        xa_be_x64_jit_need_lbls(UdataN, LocalLbls, _Th4_1)
    end,
    ExtTbl = xa_jit_ext_table(Symalist, Need),
    Jc = [LocalLbls, ExtTbl, Jitvbase],
    Sst0 = xa_stream_new(0, ExtTbl),
    R1 = xa_be_x64_jit_stream_irs(UN, Jc, 0, #{}, nil, Sst0),
    R2 = xa_be_x64_jit_stream_irs([InitN], Jc, al_nth(1, R1), al_nth(2, R1), al_nth(3, R1), al_nth(0, R1)),
    R3 = xa_be_x64_jit_stream_irs(TopN, Jc, al_nth(1, R2), al_nth(2, R2), al_nth(3, R2), al_nth(0, R2)),
    VenRev = al_nth(3, R3),
    Sst4 = case (VenRev =:= nil orelse VenRev =:= []) of
        true -> al_nth(0, R3);
        false -> xa_stream_add_ir(lists:reverse(VenRev), Jitvbase, al_nth(0, R3))
    end,
    xa_stream_finish_jit(Sst4, xa_be_x64_jit_rewrite_data(UdataN, LocalLbls, ExtTbl, nil), Jitvbase).

%% `xa-be-x64-compile-jit-from-cmod` (keep the two in step) linked by `xa-jit-x64-emit`: lowers a prepared cmod through
%% AIR (full H/L optimization, or verify-only with fast RA and post-RA checks for sandboxes) to x86-64 and links a W^X
%% JIT package; the top-level function and its lifted lambdas are split past `xa_init_program` like the AOT layout.
xa_jit_x64_from_cmod(Cmod0, Symalist, Jitvbase) ->
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Cmod0), 0),
    FnLblMap0 = xa_air_build_fn_lbl_map(Cmod0, TopFn),
    Lr = xa_air_l_lower_mod_cmod_opts(Cmod0, TopFn, ["jit", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    DataMap = xa_air_build_data_map_loop(xa_air_mod_data(Hmod), #{}),
    Sb = (not al_null(xa_cmod_sandbox_p(Cmod0))),
    Lmod = case al_truthy(Sb) of
        true -> xa_air_opt_verify_hmod(true, Hmod);
        false -> xa_air_opt_compile_hmod(nil, Hmod)
    end,
    Lfuncs = xa_air_mod_funcs(Lmod),
    FnLblMap = xa_air_reg_lifted_lams_loop(Lfuncs, FnLblMap0, 0),
    Cmod0b = xa_air_emit_lam_clos(Lfuncs, FnLblMap, TopFn, Cmod0),
    Target = xa_air_ra_target_x64(),
    FSp = xa_air_split_top_fn(Lfuncs, TopFn, xa_cmod_xcmfuns(Cmod0b), nil, nil),
    Upr = xa_be_x64_jit_compile_irs(
        al_car(FSp),
        FnLblMap,
        DataMap,
        Cmod0b,
        Sb,
        Sb,
        (not al_truthy(Sb)),
        Target,
        nil
    ),
    Tpr = xa_be_x64_jit_compile_irs(al_cdr(FSp), FnLblMap, DataMap, al_cdr(Upr), Sb, Sb, nil, Target, nil),
    Ipr = xa_be_x64_jit_init_program_ir(al_cdr(Tpr), TopFn, FnLblMap),
    xa_jit_x64_emit(
        al_car(Upr),
        al_cdr(Ipr),
        al_car(Tpr),
        xa_build_user_data(al_car(Ipr)),
        Symalist,
        Jitvbase
    ).

%% x86-64 W^X JIT compile of raw forms (the backend's whole-program JIT front end, then `xa-jit-x64-from-cmod`).
% !caps: (!jit !io !try)
xa_jit_x64_compile(Forms, Symalist, Jitvbase) ->
    xa_jit_x64_from_cmod(al_car(xa_be_x64_jit_frontend(Forms)), Symalist, Jitvbase).

%% Front end of the overlapped demand compile from the prepared forms `mforms` through the function-caps check: scan,
%% `&rest` lowering, export uniqueness and function caps, the steps `xa-be-x64-jit-frontend` runs between its stdlib
%% prelude and its uniqueness check (keep the two in step; the canonical fallback calls that front end itself).
% !caps: (!jit !io !try)
xa_jit_aln_fe_mod(Mforms) ->
    NoTc = xa_cli_no_typecheck_p(),
    StrictTc = xa_cli_strict_types_p(),
    Mod0a = xa_cmod_new(),
    Mod0 = case (al_truthy(NoTc) orelse al_truthy(StrictTc)) of
        true -> xa_cmod_set_o2(Mod0a, [nil, nil, nil, xa_cflags_with_tc(nil, NoTc, StrictTc)]);
        false -> Mod0a
    end,
    Mod1 = xa_rstl_lower_cmod(xa_scan_top_loop_pre(Mforms, Mod0)),
    xa_check_fn_caps_mod(xa_check_jit_export_uniq(Mod1), nil).

%% `xa-prep-forms-with` of the user-macro-expanded forms for the overlapped compile, returning `(forms . rchk)`. With
%% the stdlib embedded it runs unchanged (`rchk` nil). Otherwise the passes of `xa-prep-forms-opts` run (keep the two
%% in step) without its final reserved-name check, which parses the embedded stdlib; `rchk` (`(uforms . forms)`)
%% hands that check to the overlapped wave, where `xa-jit-aln-chk-prep` reruns the canonical prelude.
xa_jit_aln_prep_fast(Uforms, Embed, Pm) ->
    case al_truthy(Embed) of
        true -> [xa_mod_localize_gen_privs(xa_prep_forms_with(Uforms, true), Pm)];
        false ->
            Flags = xa_fe_scan_forms_opts(Uforms, nil),
            Forms = case (not ((Flags band 1) =:= 0)) of
                true -> xa_nvl_forms(Uforms);
                false -> Uforms
            end,
            Hasmod = (not ((Flags band 2) =:= 0)),
            Modded = case al_truthy(Hasmod) of
                true -> xa_expand_modules(Forms);
                false -> Forms
            end,
            Expanded0 = case al_truthy(Hasmod) of
                true -> xa_expand_macros(Modded);
                false -> case (not ((Flags band 4) =:= 0)) of
                    true -> xa_expand_macros_body(Modded, 0);
                    false -> case al_truthy(xa_tr_needs_p(Modded)) of
                        true -> xa_expand_macros_body(Modded, 0);
                        false -> case al_truthy(xa_ref_needs_p(Modded)) of
                            true -> xa_expand_macros_body(Modded, 0);
                            false -> Modded
                        end
                    end
                end
            end,
            Expanded = xa_mod_localize_gen_privs(Expanded0, Pm),
            [Expanded | [Uforms, Expanded, Pm]]
    end.

%% Deferred half of `xa-jit-aln-prep-fast` (nil: nothing pending): the canonical `xa-prep-forms-with`, reserved-name
%% check included, must reproduce the fast prelude's forms. A reserved name, or any drift between the two preludes,
%% raises and sends the compile down the canonical order; returns t.
xa_jit_aln_chk_prep(Rchk) ->
    case (Rchk =:= nil orelse Rchk =:= []) of
        true -> true;
        false -> case (xa_mod_localize_gen_privs(xa_prep_forms_with(al_nth(0, Rchk), nil), al_nth(2, Rchk)) =:= al_nth(1, Rchk)) of
            true -> true;
            false -> error("xa-jit-aln: the fast stdlib prelude differs from xa-prep-forms-with")
        end
    end.

%% Canonical demand compile of a checked module: the whole program `full` goes through the same AIR lowering call the
%% whole-program compile makes when the shake drops anything, so every lowering diagnostic fires in code that never
%% runs. A unit with FFI declarations, or whose lowered module `xa-jit-aln-whole-p` flags (codegen, link or init
%% failures the shaken compile would skip), takes the whole-program compile; otherwise only the functions that `entry`
%% and the top-level forms reach are lowered for codegen, optimized, register-allocated and JIT-compiled.
xa_jit_aln_canon(Full, Uforms, Symalist, Jitvbase, Entry) ->
    Kept = xa_jit_aln_demand_shake(Full, Uforms, Entry),
    case (xa_list_len(xa_cmod_xcmfunord(Kept)) =:= xa_list_len(xa_cmod_xcmfunord(Full))) of
        true -> xa_jit_x64_from_cmod(Kept, Symalist, Jitvbase);
        false -> case al_truthy(xa_jit_aln_ffi_p(Full)) of
            true -> xa_jit_x64_from_cmod(Full, Symalist, Jitvbase);
            false -> case (xa_jit_aln_diag(Full, Symalist) =:= whole) of
                true -> xa_jit_x64_from_cmod(Full, Symalist, Jitvbase);
                false -> xa_jit_x64_from_cmod(Kept, Symalist, Jitvbase)
            end
        end
    end.

%% Diagnostics half of a demand compile: lower the whole checked module with the whole-program compile's AIR lowering
%% call (raising the same lowering diagnostics) and report `whole` when `xa-jit-aln-whole-p` finds a codegen, link or
%% init failure the shaken compile would skip, else `kept`.
xa_jit_aln_diag(Full, Symalist) ->
    Lr = xa_air_l_lower_mod_cmod_opts(Full, xa_air_pick_top_fn(xa_cmod_xcmfuns(Full), 0), ["jit", true, nil]),
    Hmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> error(al_cdr(Lr));
        false -> al_cdr(Lr)
    end,
    case al_truthy(xa_jit_aln_whole_p(Hmod, Symalist)) of
        true -> whole;
        false -> kept
    end.

%% `xa-jit-aln-whole-p` evidence of one slice of a module's scanned definitions, lowered exactly as
%% `xa-air-l-lower-mod-cmod-opts` lowers them (the module's resolved signatures `fn-sigs`, FFI callback table `cbt`
%% and options, fresh lowering state) and raising its first lowering error: the slice's `call.rt` target set (nil on
%% an FFI call) consed with whether every data item it produced builds at JIT init.
xa_jit_aln_diag_chunk(Defs, FnSigs, Cbt, PureClo, TopFn) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(#{}, true);
        false ->
            St0 = xa_air_l_mk_st(FnSigs, Cbt, nil, 0),
            St0a = xa_air_l_st_set_opts(St0, PureClo, nil, nil, TopFn),
            Lr = xa_air_l_lower_defs_loop(Defs, St0a, nil),
            case al_truthy(xa_air_err_p(Lr)) of
                true -> error(al_cdr(Lr));
                false -> al_cons(xa_jit_aln_scan_fns(al_car(al_cdr(Lr)), #{}), xa_jit_aln_data_ok_p(al_cdr(al_cdr(Lr))))
            end
    end.

%% `xa-jit-aln-whole-p` over the per-slice evidence `rs` of `xa-jit-aln-diag-chunk`: t on an FFI call, on data the init
%% could reject, or when the slices' `call.rt` targets are not all bound in `symalist`.
xa_jit_aln_diag_whole_p(Rs, Symalist, Need) ->
    case (Rs =:= nil orelse Rs =:= []) of
        true -> case (al_len(Need) =:= 0) of
            true -> nil;
            false -> (not (al_len(xa_jit_ext_table(Symalist, Need)) =:= al_len(Need)))
        end;
        false -> case al_null(al_car(al_car(Rs))) of
            true -> true;
            false -> case (not al_truthy(al_cdr(al_car(Rs)))) of
                true -> true;
                false -> xa_jit_aln_diag_whole_p(
                    al_cdr(Rs),
                    Symalist,
                    xa_be_wasm_vlh_merge_skip(maps:keys(al_car(al_car(Rs))), al_car(al_car(Rs)), Need)
                )
            end
        end
    end.

%% Parallel `xa-jit-aln-diag` of the overlapped demand compile: the whole-program AIR scan of `full` (closed-world
%% analysis and resolved signatures, raising its diagnostics), then its definitions lowered as four LPT-balanced slices
%% in one nested `par-let`, each returning only the small `xa-jit-aln-whole-p` evidence (no lowered CFG crosses
%% threads). Lowering a definition depends only on the scan result, so a slice raises exactly the errors the
%% sequential lowering raises for its definitions (the AOT build lowers whole programs the same way); the effect
%% fixpoint that follows lowering only rewrites effect masks, which no part of the verdict reads.
xa_jit_aln_diag_par(Full, Symalist) ->
    Op = xa_air_l_cmod_parse_opts(["jit", true, nil]),
    PureClo = xa_air_l_cmod_pure_clo_p(Full, al_nth(1, Op)),
    TopFn = xa_air_pick_top_fn(xa_cmod_xcmfuns(Full), 0),
    Sr = xa_air_l_scan_cmod(Full, TopFn, al_nth(2, Op)),
    case al_truthy(xa_air_err_p(Sr)) of
        true -> error(al_cdr(Sr));
        false ->
            FnSigs = al_nth(0, al_cdr(Sr)),
            Cbt = xa_air_l_cb_data_tbl(xa_ffi_collect_callback_map(Full)),
            Ch = xa_air_lpt_partition(xa_air_weight_defs_loop(al_nth(1, al_cdr(Sr)), nil), 4),
            Rs = begin
                % par-let
                R0 = xa_jit_aln_diag_chunk(al_nth(0, Ch), FnSigs, Cbt, PureClo, TopFn),
                R1 = xa_jit_aln_diag_chunk(al_nth(1, Ch), FnSigs, Cbt, PureClo, TopFn),
                R2 = xa_jit_aln_diag_chunk(al_nth(2, Ch), FnSigs, Cbt, PureClo, TopFn),
                R3 = xa_jit_aln_diag_chunk(al_nth(3, Ch), FnSigs, Cbt, PureClo, TopFn),
                [R0, R1, R2, R3]
            end,
            case al_truthy(xa_jit_aln_diag_whole_p(Rs, Symalist, #{})) of
                true -> whole;
                false -> kept
            end
    end.

%% Deferred uniqueness check of the overlapped demand compile: `xa-check-unique-mod` validates and hands back its
%% module unchanged, which this re-verifies (a check that rewrote its module raises here, so the compile falls back
%% to the canonical order); returns t.
xa_jit_aln_chk_unique(Mod) ->
    case (xa_check_unique_mod(Mod) =:= Mod) of
        true -> true;
        false -> error("xa-jit-aln: the uniqueness check changed its module")
    end.

%% `xa-jit-x64-from-cmod` of `mod` overlapped with the deferred prelude, uniqueness and generic type checks:
%% inside one `par-let` when `mod` compiles sequentially anyway, else after them on the calling thread (see
%% `xa-jit-aln-par-min`).
xa_jit_aln_checked_compile(Rchk, Mod1c, Gchk, Mod, Symalist, Jitvbase) ->
    case (xa_list_len(xa_cmod_xcmfunord(Mod)) >= xa_jit_aln_par_min()) of
        true ->
            _C = begin
                % par-let
                Cr = xa_jit_aln_chk_prep(Rchk),
                Cu = xa_jit_aln_chk_unique(Mod1c),
                Cg = xa_air_run_deferred_chk(Gchk),
                case al_truthy(Cr) of
                    true ->
                        case al_truthy(Cu) of true -> Cg; false -> nil end;
                    false -> nil
                end
            end,
            xa_jit_x64_from_cmod(Mod, Symalist, Jitvbase);
        false ->
            % par-let
            Cr_1 = xa_jit_aln_chk_prep(Rchk),
            Cu_1 = xa_jit_aln_chk_unique(Mod1c),
            Cg_1 = xa_air_run_deferred_chk(Gchk),
            P = xa_jit_x64_from_cmod(Mod, Symalist, Jitvbase),
            P
    end.

%% Unquoted AST weight of the functions `names` of a module (`funs` records, see `xa-air-expr-weight-loop`), added to
%% `acc` and capped near `lim`.
xa_jit_aln_mod_weight(Names, Funs, Acc, Lim) ->
    case ((Names =:= nil orelse Names =:= []) orelse (Acc >= Lim)) of
        true -> Acc;
        false ->
            Hit = xa_sb_get(al_car(Names), Funs),
            xa_jit_aln_mod_weight(
                al_cdr(Names),
                Funs,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Acc;
                    false -> xa_air_expr_weight_loop([al_nth(3, al_cdr(Hit))], Acc, Lim)
                end,
                Lim
            )
    end.

%% True when a checked demand module is large enough for the overlapped wave to pay for entering the worker pool
%% (thread start-up, the shared-heap publication GC): 8192 weight units of whole-program diagnostics lowering, or 2048
%% when the generic type checker (`gchk`, typically the embedded stdlib's typed helpers) rides along. Smaller units
%% stay single-threaded.
xa_jit_aln_overlap_worth_p(Full, Gchk) ->
    W = xa_jit_aln_mod_weight(xa_cmod_xcmfunord(Full), xa_cmod_xcmfuns(Full), 0, 8192),
    ((W >= 8192) orelse ((not (Gchk =:= nil orelse Gchk =:= [])) andalso (W >= 2048))).

%% Overlapped demand compile from the user-macro-expanded forms: the same front end and decisions as the canonical
%% order (`xa-be-x64-jit-frontend`, `xa-jit-aln-canon`) on the same module, with the validation-only checks (the
%% prelude's reserved-name check, uniqueness, and the generic type checker handed back by
%% `xa-infer-types-mod-core`) deferred into one `par-let` wave together with the parallel whole-program diagnostics
%% lowering and the speculative compile of the kept functions; a compile that turns out to need the whole program
%% recompiles it afterwards. Every check runs before a package is returned and deferring changes no module, so the
%% package equals the canonical one; any raise sends `xa-jit-aln-compile-x64` down the canonical order instead.
% !caps: (!jit !io !try)
xa_jit_aln_overlap(Uforms, Embed, Symalist, Jitvbase, Entry, Pm) ->
    Pr = xa_jit_aln_prep_fast(Uforms, Embed, Pm),
    Rchk = al_cdr(Pr),
    Mod1c = xa_jit_aln_fe_mod(al_car(Pr)),
    Tr = xa_infer_types_mod_core(xa_infer_fixparams(xa_shake_mod(Mod1c, nil)), true, true, true),
    Full = al_car(Tr),
    Gchk = al_cdr(Tr),
    Kept = xa_jit_aln_demand_shake(Full, Uforms, Entry),
    Nk = xa_list_len(xa_cmod_xcmfunord(Kept)),
    case (not al_truthy(xa_jit_aln_overlap_worth_p(Full, Gchk))) of
        true -> _R = xa_jit_aln_chk_prep(Rchk),
        _U = xa_jit_aln_chk_unique(Mod1c),
        _G = xa_air_run_deferred_chk(Gchk),
        xa_jit_aln_canon(Full, Uforms, Symalist, Jitvbase, Entry);
        false -> case (Nk =:= xa_list_len(xa_cmod_xcmfunord(Full))) of
            true -> xa_jit_aln_checked_compile(Rchk, Mod1c, Gchk, Kept, Symalist, Jitvbase);
            false -> case al_truthy(xa_jit_aln_ffi_p(Full)) of
                true -> xa_jit_aln_checked_compile(Rchk, Mod1c, Gchk, Full, Symalist, Jitvbase);
                false -> case (Nk >= xa_jit_aln_par_min()) of
                    true -> D = begin
                        % par-let
                        Cr = xa_jit_aln_chk_prep(Rchk),
                        Cu = xa_jit_aln_chk_unique(Mod1c),
                        Cg = xa_air_run_deferred_chk(Gchk),
                        W = xa_jit_aln_diag_par(Full, Symalist),
                        W
                    end,
                    xa_jit_x64_from_cmod(
                        case (D =:= whole) of
                            true -> Full;
                            false -> Kept
                        end,
                        Symalist,
                        Jitvbase
                    );
                    false -> R = begin
                        % par-let
                        Cr_1 = xa_jit_aln_chk_prep(Rchk),
                        Cu_1 = xa_jit_aln_chk_unique(Mod1c),
                        Cg_1 = xa_air_run_deferred_chk(Gchk),
                        W_1 = xa_jit_aln_diag_par(Full, Symalist),
                        P = xa_jit_x64_from_cmod(Kept, Symalist, Jitvbase),
                        al_cons(W_1, P)
                    end,
                    case (al_car(R) =:= whole) of
                        true -> xa_jit_x64_from_cmod(Full, Symalist, Jitvbase);
                        false -> al_cdr(R)
                    end
                end
            end
        end
    end.

%% Bind one parameter spec `p` into lexical map `lex` (mirror of `__xam_bind_one`).
xa_umac_fw_bind_one(P, Lex) ->
    S = case (is_list(P) andalso P =/= []) of
        true -> al_car(P);
        false -> P
    end,
    case (is_atom(S) andalso (not (S =:= nil orelse S =:= []))) of
        true ->
            Sn = string:lowercase(al_str(S)),
            case (Sn =:= "&rest") of
                true -> Lex;
                false -> al_put(Lex, Sn, true)
            end;
        false -> Lex
    end.

%% Bind all parameter specs `ps` into lexical map `lex`.
xa_umac_fw_bind_ps(Ps, Lex) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Lex;
        false -> case (is_list(Ps) andalso Ps =/= []) of
            true -> xa_umac_fw_bind_ps(al_cdr(Ps), xa_umac_fw_bind_one(al_car(Ps), Lex));
            false -> xa_umac_fw_bind_one(Ps, Lex)
        end
    end.

%% Collect pattern-bound variable names into `lex` (returns `nil` on `record` pattern to fall back to sandbox JIT).
% local
xa_umac_fw_pat_lex_l(Stk, Lex) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Lex;
        false ->
            P = al_car(Stk),
            Rem = al_cdr(Stk),
            case ((P =:= nil orelse P =:= []) orelse (P =:= true) orelse is_number(P) orelse is_list(P)) of
                true -> xa_umac_fw_pat_lex_l(Rem, Lex);
                false -> case is_atom(P) of
                    true -> S = string:lowercase(al_str(P)),
                    xa_umac_fw_pat_lex_l(
                        Rem,
                        case (S =:= "_") of
                            true -> Lex;
                            false -> al_put(Lex, S, true)
                        end
                    );
                    false -> case (is_list(P) andalso P =/= []) of
                        true -> Hd = al_car(P),
                        case (is_atom(Hd) andalso
                            ((string:lowercase(al_str(Hd)) =:= "quote") orelse
                                (string:lowercase(al_str(Hd)) =:= "__xa_vec_lit"))) of
                            true -> xa_umac_fw_pat_lex_l(Rem, Lex);
                            false -> case (is_atom(Hd) andalso (string:lowercase(al_str(Hd)) =:= "record")) of
                                true -> nil;
                                false -> case (is_atom(Hd) andalso (al_str(Hd) =:= ":") andalso (xa_ffi_list_len_loop(P, 0) =:= 3)) of
                                    true -> xa_umac_fw_pat_lex_l(al_cons(al_nth(1, P), Rem), Lex);
                                    false -> xa_umac_fw_pat_lex_l(xa_ffi_push_any(al_cdr(P), Rem), Lex)
                                end
                            end
                        end;
                        false -> xa_umac_fw_pat_lex_l(Rem, Lex)
                    end
                end
            end
    end.

%% Pattern lexical binder honoring `else` wildcard arm.
xa_umac_fw_pat_lex(Pat, Lex) ->
    case (is_atom(Pat) andalso (string:lowercase(al_str(Pat)) =:= "else")) of
        true -> Lex;
        false -> xa_umac_fw_pat_lex_l([Pat], Lex)
    end.

%% Fast zero-alloc scan checking whether `x` contains any symbol in module resolution map `mm`.
% local
xa_umac_fmrq(X, Stk, Mm) ->
    case (is_list(X) andalso X =/= []) of
        true -> A = al_car(X),
        case (is_list(A) andalso A =/= []) of
            true -> xa_umac_fmrq(A, al_cons(al_cdr(X), Stk), Mm);
            false -> case (is_atom(A) andalso
                (not (A =:= nil orelse A =:= [])) andalso
                maps:is_key(string:lowercase(al_str(A)), Mm)) of
                true -> true;
                false -> xa_umac_fmrq(al_cdr(X), Stk, Mm)
            end
        end;
        false -> case (is_atom(X) andalso
            (not (X =:= nil orelse X =:= [])) andalso
            maps:is_key(string:lowercase(al_str(X)), Mm)) of
            true -> true;
            false -> case (Stk =:= nil orelse Stk =:= []) of
                true -> nil;
                false -> xa_umac_fmrq(al_car(Stk), al_cdr(Stk), Mm)
            end
        end
    end.

%% Pop `n` values from `vs` onto `acc` and push the resulting list onto the remaining stack (mirror of `__xam_mr_pop`).
% local
xa_umac_fmr_pop(N, Vs, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vs);
        false -> xa_umac_fmr_pop(al_wrap((N - 1)), al_cdr(Vs), al_cons(al_car(Vs), Acc))
    end.

%% Queue reversed expressions `rxs` under scope `sc` onto module-resolution worklist `wk`.
xa_umac_fmr_xr(Rxs, Sc, Wk) ->
    case (Rxs =:= nil orelse Rxs =:= []) of
        true -> Wk;
        false -> xa_umac_fmr_xr(al_cdr(Rxs), Sc, al_cons([0, al_car(Rxs), Sc], Wk))
    end.

%% Queue forward expressions `xs` under scope `sc` onto `wk`.
% local
xa_umac_fmr_xs(Xs, Sc, Wk) ->
    xa_umac_fmr_xr(lists:reverse(Xs), Sc, Wk).

%% Queue reversed parameter specs `rps` (resolving 3-element refinement predicates) onto `wk`.
% local
xa_umac_fmr_pr(Rps, Psc, Wk) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> Wk;
        false ->
            P = al_car(Rps),
            xa_umac_fmr_pr(
                al_cdr(Rps),
                Psc,
                case ((is_list(P) andalso P =/= []) andalso al_pairp(al_cdr(P)) andalso al_pairp(al_cdr(al_cdr(P)))) of
                    true -> [[1, al_car(P)] | [[1, al_nth(1, P)] | [[0, al_nth(2, P), Psc] | [[1, al_cdr(al_cdr(al_cdr(P)))] | [[4] | [[4] | al_cons([4], Wk)]]]]]];
                    false -> al_cons([1, P], Wk)
                end
            )
    end.

%% Queue `let`/`let*`/`par-let` bindings and body for module-output resolution.
% local
xa_umac_fmr_bn(Bs, Osc, Isstar, Nsc, Racc, Nb, X, Wk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true ->
            xa_rev_prepend(
                Racc,
                al_cons([2, Nb, nil], xa_umac_fmr_xs(al_cdr(al_cdr(X)), Nsc, al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)))
            );
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso (xa_ffi_list_len_loop(B, 0) =:= 2)) of
                true ->
                    xa_umac_fmr_bn(
                        al_cdr(Bs),
                        Osc,
                        Isstar,
                        xa_umac_fw_bind_one(al_car(B), Nsc),
                        [[2, 2, nil] | [[
                            0,
                            al_nth(1, B),
                            case al_truthy(Isstar) of
                                true -> Nsc;
                                false -> Osc
                            end
                        ] | al_cons([1, al_car(B)], Racc)]],
                        al_wrap((Nb + 1)),
                        X,
                        Wk
                    );
                false ->
                    xa_umac_fmr_bn(
                        al_cdr(Bs),
                        Osc,
                        Isstar,
                        xa_umac_fw_bind_one(B, Nsc),
                        al_cons([1, B], Racc),
                        al_wrap((Nb + 1)),
                        X,
                        Wk
                    )
            end
    end.

%% Queue reversed `cond`/`case`/`match`/`recv-match` clauses for module-output resolution; returns `nil` on `record` pat.
% local
xa_umac_fmr_clr(Rcls, Sc, Mode, Wk) ->
    case (Rcls =:= nil orelse Rcls =:= []) of
        true -> Wk;
        false ->
            Cl = al_car(Rcls),
            case (xa_ffi_list_len_loop(Cl, 0) < 1) of
                true -> xa_umac_fmr_clr(al_cdr(Rcls), Sc, Mode, al_cons([1, Cl], Wk));
                false -> case (Mode =:= 0) of
                    true -> xa_umac_fmr_clr(al_cdr(Rcls), Sc, Mode, al_cons([5, Cl, Sc], Wk));
                    false -> case (Mode =:= 1) of
                        true -> xa_umac_fmr_clr(
                            al_cdr(Rcls),
                            Sc,
                            Mode,
                            al_cons([1, al_car(Cl)], xa_umac_fmr_xs(al_cdr(Cl), Sc, al_cons([2, xa_ffi_list_len_loop(Cl, 0), nil], Wk)))
                        );
                        false -> case ((Mode =:= 3) andalso
                            al_pairp(al_car(Cl)) andalso
                            is_atom(al_car(al_car(Cl))) andalso
                            (not al_null(al_car(al_car(Cl)))) andalso
                            (string:lowercase(al_str(al_car(al_car(Cl)))) =:= ":after") andalso
                            al_pairp(al_cdr(al_car(Cl)))) of
                            true -> xa_umac_fmr_clr(
                                al_cdr(Rcls),
                                Sc,
                                Mode,
                                [[1, al_car(al_car(Cl))] | [[0, al_nth(1, al_car(Cl)), Sc] | [[1, al_cdr(al_cdr(al_car(Cl)))] | [[4] | al_cons([4], xa_umac_fmr_xs(al_cdr(Cl), Sc, al_cons([2, xa_ffi_list_len_loop(Cl, 0), nil], Wk)))]]]]
                            );
                            false -> Nsc = xa_umac_fw_pat_lex(al_car(Cl), Sc),
                            case (Nsc =:= nil orelse Nsc =:= []) of
                                true -> nil;
                                false ->
                                    xa_umac_fmr_clr(
                                        al_cdr(Rcls),
                                        Sc,
                                        Mode,
                                        al_cons([1, al_car(Cl)], xa_umac_fmr_xs(al_cdr(Cl), Nsc, al_cons([2, xa_ffi_list_len_loop(Cl, 0), nil], Wk)))
                                    )
                            end
                        end
                    end
                end
            end
    end.

%% Queue `if-some`/`when-some` sequential bindings and branches for module-output resolution.
% local
xa_umac_fmr_sbn(Bs, Osc, Nsc, Racc, Nb, Rest, Isif, Lenx, Wk) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true ->
            xa_rev_prepend(
                Racc,
                al_cons([2, Nb, nil], case (al_truthy(Isif) andalso (is_list(Rest) andalso Rest =/= [])) of
                    true -> al_cons([0, al_car(Rest), Nsc], xa_umac_fmr_xs(al_cdr(Rest), Osc, al_cons([2, Lenx, nil], Wk)));
                    false -> xa_umac_fmr_xs(Rest, Nsc, al_cons([2, Lenx, nil], Wk))
                end)
            );
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso (xa_ffi_list_len_loop(B, 0) =:= 2)) of
                true ->
                    xa_umac_fmr_sbn(
                        al_cdr(Bs),
                        Osc,
                        xa_umac_fw_bind_one(al_car(B), Nsc),
                        [[2, 2, nil] | [[0, al_nth(1, B), Nsc] | al_cons([1, al_car(B)], Racc)]],
                        al_wrap((Nb + 1)),
                        Rest,
                        Isif,
                        Lenx,
                        Wk
                    );
                false ->
                    xa_umac_fmr_sbn(
                        al_cdr(Bs),
                        Osc,
                        xa_umac_fw_bind_one(B, Nsc),
                        al_cons([1, B], Racc),
                        al_wrap((Nb + 1)),
                        Rest,
                        Isif,
                        Lenx,
                        Wk
                    )
            end
    end.

%% Queue `if-some`/`when-some` onto the module-output resolution stack.
% local
xa_umac_fmr_some(X, Isif, Sc, Wk) ->
    Lx = xa_ffi_list_len_loop(X, 0),
    case ((Lx < 3) orelse al_null(al_pairp(al_nth(1, X)))) of
        true -> al_cons([1, X], Wk);
        false ->
            Sp = al_nth(1, X),
            Rest = al_cdr(al_cdr(X)),
            case (is_atom(al_car(Sp)) andalso (xa_ffi_list_len_loop(Sp, 0) =:= 2)) of
                true -> Bsc = xa_umac_fw_bind_one(al_car(Sp), Sc),
                [[1, al_car(X)] | [[1, al_car(Sp)] | [[0, al_nth(1, Sp), Sc] | al_cons([2, 2, nil], case (al_truthy(Isif) andalso (is_list(Rest) andalso Rest =/= [])) of
    true -> al_cons([0, al_car(Rest), Bsc], xa_umac_fmr_xs(al_cdr(Rest), Sc, al_cons([2, Lx, nil], Wk)));
    false -> xa_umac_fmr_xs(Rest, Bsc, al_cons([2, Lx, nil], Wk))
end)]]];
                false -> case (xa_ffi_list_len_loop(Sp, 0) >= 0) of
                    true -> xa_umac_fmr_sbn(Sp, Sc, Sc, [[1, al_car(X)]], 0, Rest, Isif, Lx, Wk);
                    false -> al_cons([1, X], Wk)
                end
            end
    end.

%% Queue `if-match`/`when-match` onto the module-output resolution stack; returns `nil` on `record` patterns.
% local
xa_umac_fmr_ifm(X, Isif, Sc, Wk) ->
    Lx = xa_ffi_list_len_loop(X, 0),
    case (Lx < 4) of
        true -> al_cons([1, X], Wk);
        false ->
            Pat = al_nth(1, X),
            Psc = xa_umac_fw_pat_lex(al_nth(1, X), Sc),
            Rest = al_cdr(al_cdr(al_cdr(X))),
            case (Psc =:= nil orelse Psc =:= []) of
                true -> nil;
                false ->
                    [[1, al_car(X)] | [[1, Pat] | al_cons([0, al_nth(2, X), Sc], case (al_truthy(Isif) andalso (is_list(Rest) andalso Rest =/= [])) of
    true -> al_cons([0, al_car(Rest), Psc], xa_umac_fmr_xs(al_cdr(Rest), Sc, al_cons([2, Lx, nil], Wk)));
    false -> xa_umac_fmr_xs(Rest, Psc, al_cons([2, Lx, nil], Wk))
end)]]
            end
    end.

%% Queue one form `x` with head `hn` onto module-output resolution stack `wk`; returns `nil` on unsupported construct.
% local
xa_umac_fmr_form(X, Hn, Sc, Wk) ->
    case (al_truthy(xa_str_in(
            Hn,
            "quote",
            "__xa_vec_lit",
            "unquote",
            "unquote-splicing",
            "struct",
            "defstruct",
            "data",
            "type",
            "trait",
            "impl",
            "defmacro",
            "module",
            "import",
            "export",
            "export-c",
            "extern-c",
            "law",
            "bidi-law",
            "verify-theorem"
        )) orelse
        ((string_find(Hn, "__xa_", 0) =:= 0) andalso (string_find(Hn, "meta", 0) >= 0))) of
        true -> al_cons([1, X], Wk);
        false -> case (Hn =:= "quasiquote") of
            true -> case (xa_ffi_list_len_loop(X, 0) =:= 2) of
                true -> [[1, al_car(X)] | [[3, al_nth(1, X), 0, Sc] | al_cons([2, 2, nil], Wk)]];
                false -> al_cons([1, X], Wk)
            end;
            false -> case ((Hn =:= "let") orelse (Hn =:= "let*") orelse (Hn =:= "par-let")) of
                true -> case ((xa_ffi_list_len_loop(X, 0) < 2) orelse (xa_ffi_list_len_loop(al_nth(1, X), 0) < 0)) of
                    true -> al_cons([1, X], Wk);
                    false -> xa_umac_fmr_bn(al_nth(1, X), Sc, (Hn =:= "let*"), Sc, [[1, al_car(X)]], 0, X, Wk)
                end;
                false -> case (Hn =:= "lambda") of
                    true -> case (xa_ffi_list_len_loop(X, 0) < 2) of
                        true -> al_cons([1, X], Wk);
                        false ->
                            Ps = al_nth(1, X),
                            Psc = xa_umac_fw_bind_ps(Ps, Sc),
                            Aft = al_cdr(al_cdr(X)),
                            Hasr = ((is_list(Aft) andalso Aft =/= []) andalso
                                is_atom(al_car(Aft)) andalso
                                (al_str(al_car(Aft)) =:= "->") andalso
                                al_pairp(al_cdr(Aft))),
                            Tl = xa_umac_fmr_xs(
                                case al_truthy(Hasr) of
                                    true -> al_cdr(al_cdr(Aft));
                                    false -> Aft
                                end,
                                Psc,
                                al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)
                            ),
                            Tl2 = case al_truthy(Hasr) of
                                true -> [[1, al_car(Aft)] | al_cons([1, al_nth(1, Aft)], Tl)];
                                false -> Tl
                            end,
                            al_cons([1, al_car(X)], case (xa_ffi_list_len_loop(Ps, 0) < 0) of
    true -> al_cons([1, Ps], Tl2);
    false -> xa_umac_fmr_pr(lists:reverse(Ps), Psc, al_cons([2, xa_ffi_list_len_loop(Ps, 0), nil], Tl2))
end)
                    end;
                    false -> case ((Hn =:= "bind") orelse (Hn =:= "mv-let")) of
                        true -> case (xa_ffi_list_len_loop(X, 0) >= 3) of
                            true ->
                                [[1, al_car(X)] | [[1, al_nth(1, X)] | al_cons([0, al_nth(2, X), Sc], xa_umac_fmr_xs(
    al_cdr(al_cdr(al_cdr(X))),
    xa_umac_fw_bind_ps(al_nth(1, X), Sc),
    al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)
))]];
                            false -> al_cons([1, X], Wk)
                        end;
                        false -> case ((Hn =:= "if-some") orelse (Hn =:= "when-some")) of
                            true -> xa_umac_fmr_some(X, (Hn =:= "if-some"), Sc, Wk);
                            false -> case ((Hn =:= "if-match") orelse (Hn =:= "when-match")) of
                                true -> xa_umac_fmr_ifm(X, (Hn =:= "if-match"), Sc, Wk);
                                false -> case ((Hn =:= "def") orelse (Hn =:= "defun") orelse (Hn =:= "def-") orelse (Hn =:= "defun-local")) of
                                    true -> nil;
                                    false -> case (Hn =:= "cond") of
                                        true -> W1 = xa_umac_fmr_clr(lists:reverse(al_cdr(X)), Sc, 0, al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)),
                                        case (W1 =:= nil orelse W1 =:= []) of
                                            true -> nil;
                                            false -> al_cons([1, al_car(X)], W1)
                                        end;
                                        false -> case ((Hn =:= "case") orelse (Hn =:= "match")) of
                                            true -> case (xa_ffi_list_len_loop(X, 0) >= 2) of
                                                true ->
                                                    W1_1 = xa_umac_fmr_clr(
                                                        lists:reverse(al_cdr(al_cdr(X))),
                                                        Sc,
                                                        case (Hn =:= "case") of
                                                            true -> 1;
                                                            false -> 2
                                                        end,
                                                        al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)
                                                    ),
                                                    case (W1_1 =:= nil orelse W1_1 =:= []) of
                                                        true -> nil;
                                                        false -> [[1, al_car(X)] | al_cons([0, al_nth(1, X), Sc], W1_1)]
                                                    end;
                                                false -> al_cons([1, X], Wk)
                                            end;
                                            false -> case (Hn =:= "recv-match") of
                                                true -> W1_2 = xa_umac_fmr_clr(lists:reverse(al_cdr(X)), Sc, 3, al_cons([2, xa_ffi_list_len_loop(X, 0), nil], Wk)),
                                                case (W1_2 =:= nil orelse W1_2 =:= []) of
                                                    true -> nil;
                                                    false -> al_cons([1, al_car(X)], W1_2)
                                                end;
                                                false -> case al_truthy(xa_str_in(
                                                    Hn,
                                                    "if",
                                                    "and",
                                                    "or",
                                                    "progn",
                                                    "values",
                                                    "with-arena",
                                                    "catch-return",
                                                    "return-val",
                                                    "future",
                                                    "->>",
                                                    "__xa_while",
                                                    "__xa_setq"
                                                )) of
                                                    true -> al_cons([6, X, Sc], Wk);
                                                    false -> al_cons([5, X, Sc], Wk)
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

%% Explicit-stack module-output resolver (mirror of `__xam_mr_run`); returns `(t . resolved)` or `nil` on fallback.
% local
xa_umac_fmr_run(Wk, Vs, Mm) ->
    case (Wk =:= nil orelse Wk =:= []) of
        true -> al_cons(true, al_car(Vs));
        false ->
            It = al_car(Wk),
            Rem = al_cdr(Wk),
            K = al_car(It),
            case (K =:= 0) of
                true -> X = al_nth(1, It),
                Sc = al_nth(2, It),
                case is_atom(X) of
                    true -> Res = case (X =:= nil orelse X =:= []) of
                        true -> X;
                        false ->
                            Nm = string:lowercase(al_str(X)),
                            case maps:is_key(Nm, Sc) of
                                true -> X;
                                false ->
                                    Q = maps:get(Nm, Mm, nil),
                                    case (Q =:= nil orelse Q =:= []) of
                                        true -> X;
                                        false -> Q
                                    end
                            end
                    end,
                    xa_umac_fmr_run(Rem, al_cons(Res, Vs), Mm);
                    false -> case (al_null((is_list(X) andalso X =/= [])) orelse (xa_ffi_list_len_loop(X, 0) < 0)) of
                        true -> xa_umac_fmr_run(Rem, al_cons(X, Vs), Mm);
                        false -> case (al_null(al_car(X)) orelse al_null(is_atom(al_car(X)))) of
                            true -> xa_umac_fmr_run(al_cons([5, X, Sc], Rem), Vs, Mm);
                            false -> Nw = xa_umac_fmr_form(X, string:lowercase(al_str(al_car(X))), Sc, Rem),
                            case (Nw =:= nil orelse Nw =:= []) of
                                true -> nil;
                                false -> xa_umac_fmr_run(Nw, Vs, Mm)
                            end
                        end
                    end
                end;
                false -> case (K =:= 1) of
                    true -> xa_umac_fmr_run(Rem, al_cons(al_nth(1, It), Vs), Mm);
                    false -> case (K =:= 2) of
                        true -> xa_umac_fmr_run(Rem, xa_umac_fmr_pop(al_nth(1, It), Vs, al_nth(2, It)), Mm);
                        false -> case (K =:= 3) of
                            true -> Q_1 = al_nth(1, It),
                            D = al_nth(2, It),
                            Sc_1 = al_nth(3, It),
                            case al_null((is_list(Q_1) andalso Q_1 =/= [])) of
                                true -> xa_umac_fmr_run(Rem, al_cons(Q_1, Vs), Mm);
                                false ->
                                    Hd = al_car(Q_1),
                                    Hn = case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                                        true -> string:lowercase(al_str(Hd));
                                        false -> ""
                                    end,
                                    One = (al_pairp(al_cdr(Q_1)) andalso al_null(al_cdr(al_cdr(Q_1)))),
                                    case (al_truthy(One) andalso ((Hn =:= "unquote") orelse (Hn =:= "unquote-splicing"))) of
                                        true -> xa_umac_fmr_run(
                                            [[1, Hd] | [case (D =:= 0) of
                                                true -> [0, al_nth(1, Q_1), Sc_1];
                                                false -> [3, al_nth(1, Q_1), al_wrap((D - 1)), Sc_1]
                                            end | al_cons([2, 2, nil], Rem)]],
                                            Vs,
                                            Mm
                                        );
                                        false -> case (al_truthy(One) andalso (Hn =:= "quasiquote")) of
                                            true -> xa_umac_fmr_run(
                                                [[1, Hd] | [[3, al_nth(1, Q_1), al_wrap((D + 1)), Sc_1] | al_cons([2, 2, nil], Rem)]],
                                                Vs,
                                                Mm
                                            );
                                            false -> xa_umac_fmr_run([[3, Hd, D, Sc_1] | [[3, al_cdr(Q_1), D, Sc_1] | al_cons([4], Rem)]], Vs, Mm)
                                        end
                                    end
                            end;
                            false -> case (K =:= 4) of
                                true -> xa_umac_fmr_run(Rem, al_cons(al_cons(al_car(al_cdr(Vs)), al_car(Vs)), al_cdr(al_cdr(Vs))), Mm);
                                false -> case (K =:= 5) of
                                    true -> xa_umac_fmr_run(
                                        xa_umac_fmr_xs(
                                            al_nth(1, It),
                                            al_nth(2, It),
                                            al_cons([2, xa_ffi_list_len_loop(al_nth(1, It), 0), nil], Rem)
                                        ),
                                        Vs,
                                        Mm
                                    );
                                    false -> xa_umac_fmr_run(
                                        al_cons([1, al_car(al_nth(1, It))], xa_umac_fmr_xs(
                                            al_cdr(al_nth(1, It)),
                                            al_nth(2, It),
                                            al_cons([2, xa_ffi_list_len_loop(al_nth(1, It), 0), nil], Rem)
                                        )),
                                        Vs,
                                        Mm
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Resolve free module-local names in macro output `ex` when a module macro expands inside its own module;
%% returns `(t . ex2)` or `nil` on fallback.
xa_umac_fmr_out(Ex, Hn, Lex, Ctx) ->
    M = maps:get(0, Lex, nil),
    case ((not (M =:= nil orelse M =:= [])) andalso (M =:= maps:get(Hn, al_at(Ctx, 3), nil))) of
        true ->
            Mm = maps:get(M, al_at(Ctx, 5), nil),
            case ((not (Mm =:= nil orelse Mm =:= [])) andalso al_truthy(xa_umac_fmrq(Ex, nil, Mm))) of
                true -> xa_umac_fmr_run([[0, Ex, Lex]], nil, Mm);
                false -> al_cons(true, Ex)
            end;
        false -> al_cons(true, Ex)
    end.

%% Return proper-list length of `xs` (>= 0), -1 if improper, or -2 if exceeding step budget `lim`.
xa_fev_plen_lim(Xs, Acc, Lim) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case (Lim =< 0) of
            true -> -2;
            false -> case (not (is_list(Xs) andalso Xs =/= [])) of
                true -> -1;
                false -> xa_fev_plen_lim(al_cdr(Xs), al_wrap((Acc + 1)), al_wrap((Lim - 1)))
            end
        end
    end.

%% Return proper-list length of `xs` (>= 0), or -1 if improper.
xa_fev_plen(Xs, Acc) ->
    xa_fev_plen_lim(Xs, Acc, 200000).

%% Safe `nth` charging fuel per step; returns `(list t val rem-fuel rem-mem)` or `nil`.
% local
xa_fev_safe_nth(I, Xs, Fuel, Mem) ->
    case ((Fuel =< 0) orelse (I < 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> nil;
        false -> case (I =:= 0) of
            true -> [true, al_car(Xs), al_wrap((Fuel - 1)), Mem];
            false -> xa_fev_safe_nth(al_wrap((I - 1)), al_cdr(Xs), al_wrap((Fuel - 1)), Mem)
        end
    end.

%% Tail-recursive safe `append` charging fuel and allocation bytes per copied element and requiring EVERY argument
%% (including the last) to be a proper list; returns `(list t val rem-fuel rem-mem)` or `nil`.
% local
xa_fev_safe_append_loop(Args, RevLists, Fuel, Mem) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> [true, xa_air_rt_w1d_concat_rev(RevLists, nil), Fuel, Mem];
        false ->
            Pl = xa_fev_plen_lim(al_car(Args), 0, Fuel),
            case (Pl < 0) of
                true -> nil;
                false ->
                    F1 = al_wrap((Fuel - al_wrap((Pl + 1)))),
                    case al_null(al_cdr(Args)) of
                        true ->
                            case (F1 =< 0) of
                                true -> nil;
                                false -> [true, xa_air_rt_w1d_concat_rev(RevLists, al_car(Args)), F1, Mem]
                            end;
                        false ->
                            M1 = al_wrap((Mem - al_wrap((Pl * 32)))),
                            case ((F1 =< 0) orelse (M1 =< 0)) of
                                true -> nil;
                                false -> xa_fev_safe_append_loop(al_cdr(Args), al_cons(al_car(Args), RevLists), F1, M1)
                            end
                    end
            end
    end.

%% Safe `cat`/`string-append` over string arguments capped at 262,144 bytes and charged against both `fuel` and `mem`.
% local
xa_fev_safe_cat(Args, Tot, RevAcc, Fuel, Mem) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> F1 = al_wrap((Fuel - al_wrap((1 + (Tot bsr 4))))),
        M1 = al_wrap((Mem - al_wrap((Tot + 32)))),
        case ((F1 =< 0) orelse (M1 =< 0)) of
            true -> nil;
            false -> [true, xa_join_rev(RevAcc), F1, M1]
        end;
        false -> case (not is_list(al_car(Args))) of
            true -> nil;
            false -> Nt = al_wrap((Tot + al_len(al_car(Args)))),
            case (Nt > 262144) of
                true -> nil;
                false -> xa_fev_safe_cat(al_cdr(Args), Nt, al_cons(al_car(Args), RevAcc), Fuel, Mem)
            end
        end
    end.

%% Fuel-bounded structural equality over `(a . b)` pairs on `stk` (short-circuiting on `eq`), returning `(list t bool rem-fuel)` or `nil`.
xa_fev_safe_equal(Stk, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> [true, true, Fuel];
            false -> A = al_car(al_car(Stk)),
            B = al_cdr(al_car(Stk)),
            Rem = al_cdr(Stk),
            F1 = al_wrap((Fuel - 1)),
            case (al_truthy(xa_fev_clo_p(A)) orelse al_truthy(xa_fev_clo_p(B))) of
                true -> nil;
                false -> case (A =:= B) of
                    true -> xa_fev_safe_equal(Rem, F1);
                    false -> case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
                        true -> xa_fev_safe_equal([al_cons(al_car(A), al_car(B)) | al_cons(al_cons(al_cdr(A), al_cdr(B)), Rem)], F1);
                        false -> case ((is_list(A) andalso A =/= []) orelse
                            (is_list(B) andalso B =/= []) orelse
                            (is_tuple(A) andalso element(1, A) =:= al_vec) orelse
                            (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                            true -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                                (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                                true -> nil;
                                false -> [true, nil, F1]
                            end;
                            false -> case (A =:= B) of
                                true -> xa_fev_safe_equal(Rem, F1);
                                false -> [true, nil, F1]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Verify an AST value fits within `lim` tree nodes before calling host `format-sexp`, returning remaining budget or -1.
% local
xa_fev_tree_ok(Stk, Lim) ->
    case (Lim =< 0) of
        true -> -1;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> Lim;
            false -> X = al_car(Stk),
            Rem = al_cdr(Stk),
            case (is_list(X) andalso X =/= []) of
                true -> xa_fev_tree_ok([al_car(X) | al_cons(al_cdr(X), Rem)], al_wrap((Lim - 1)));
                false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                    true -> -1;
                    false -> xa_fev_tree_ok(Rem, al_wrap((Lim - 1)))
                end
            end
        end
    end.

%% Safe `member` using fuel-bounded equality over a proper list; returns `(list t sublist-or-nil rem-fuel)` or `nil`.
xa_fev_safe_member(X, Xs, Fuel) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> [true, nil, Fuel];
            false -> case (not (is_list(Xs) andalso Xs =/= [])) of
                true -> nil;
                false -> Eqr = xa_fev_safe_equal([al_cons(X, al_car(Xs))], Fuel),
                case (Eqr =:= nil orelse Eqr =:= []) of
                    true -> nil;
                    false -> case al_truthy(al_nth(1, Eqr)) of
                        true -> [true, Xs, al_nth(2, Eqr)];
                        false -> xa_fev_safe_member(X, al_cdr(Xs), al_nth(2, Eqr))
                    end
                end
            end
        end
    end.

%% Safe `assoc` using fuel-bounded equality over an alist of pairs; returns `(list t pair-or-nil rem-fuel rem-mem)` or `nil`.
% local
xa_fev_safe_assoc(K, Xs, Fuel, Mem) ->
    case (Fuel =< 0) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> [true, nil, Fuel, Mem];
            false -> case ((not (is_list(Xs) andalso Xs =/= [])) orelse (not al_pairp(al_car(Xs)))) of
                true -> nil;
                false -> Eqr = xa_fev_safe_equal([al_cons(K, al_car(al_car(Xs)))], Fuel),
                case (Eqr =:= nil orelse Eqr =:= []) of
                    true -> nil;
                    false -> case al_truthy(al_nth(1, Eqr)) of
                        true -> [true, al_car(Xs), al_nth(2, Eqr), Mem];
                        false -> xa_fev_safe_assoc(K, al_cdr(Xs), al_nth(2, Eqr), Mem)
                    end
                end
            end
        end
    end.

%% Drop `n` leading pairs from `xs` for `__xam_drop`.
% local
xa_fev_drop(N, Xs) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= []) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xa_fev_drop(al_wrap((N - 1)), al_cdr(Xs))
    end.

%% True when `x` is a host fixnum (non-f64 number fitting in signed 61-bit fixnum range).
% local
xa_fev_fixp(X) ->
    case is_number(X) of
        true ->
            case (not is_float(X)) of true -> xa_fixnum_fits(X); false -> nil end;
        false -> nil
    end.

%% Variadic fixnum sum loop for `+` with 2+ arguments; returns `(list t sum fuel mem)` or `nil` on overflow/non-fixnum.
% local
xa_fev_sum_loop(Xs, Acc, Fuel, Mem) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true, Acc, Fuel, Mem];
        false -> case (not al_truthy(xa_fev_fixp(al_car(Xs)))) of
            true -> nil;
            false -> R = (Acc + al_car(Xs)),
            case al_truthy(xa_fixnum_fits(R)) of
                true -> xa_fev_sum_loop(al_cdr(Xs), R, Fuel, Mem);
                false -> nil
            end
        end
    end.

%% Variadic fixnum product loop for `*` with 2+ arguments; returns `(list t prod fuel mem)` or `nil` on overflow/non-fixnum.
% local
xa_fev_mul_loop(Xs, Acc, Fuel, Mem) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [true, Acc, Fuel, Mem];
        false -> case (not al_truthy(xa_fev_fixp(al_car(Xs)))) of
            true -> nil;
            false -> B = al_car(Xs),
            case ((Acc >= -100000000) andalso
                (Acc =< 100000000) andalso
                (B >= -100000000) andalso
                (B =< 100000000)) of
                true -> xa_fev_mul_loop(al_cdr(Xs), al_wrap((Acc * B)), Fuel, Mem);
                false -> nil
            end
        end
    end.

%% Safe fixnum arithmetic & comparisons; returns `(list t val fuel mem)` or `nil` on overflow/bignum/div0.
% local
xa_fev_bi_num(Hn, Args, Fuel, Mem) ->
    case ((Hn =:= "+") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> xa_fev_sum_loop(Args, 0, Fuel, Mem);
        false -> case ((Hn =:= "*") andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
            true -> xa_fev_mul_loop(Args, 1, Fuel, Mem);
            false -> case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_null(al_cdr(al_cdr(Args)))) of
                true -> A = al_car(Args),
                B = al_nth(1, Args),
                case (al_truthy(xa_fev_fixp(A)) andalso al_truthy(xa_fev_fixp(B))) of
                    true ->
                        case (Hn =:= "fx+") of
                            true -> R = (A + B),
                            case al_truthy(xa_fixnum_fits(R)) of
                                true -> [true, R, Fuel, Mem];
                                false -> nil
                            end;
                            false -> case ((Hn =:= "fx-") orelse (Hn =:= "-")) of
                                true -> R_1 = (A - B),
                                case al_truthy(xa_fixnum_fits(R_1)) of
                                    true -> [true, R_1, Fuel, Mem];
                                    false -> nil
                                end;
                                false -> case (Hn =:= "fx*") of
                                    true -> case ((A >= -100000000) andalso (A =< 100000000) andalso (B >= -100000000) andalso (B =< 100000000)) of
                                        true -> [true, al_wrap((A * B)), Fuel, Mem];
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "fx/") of
                                        true -> case (B =:= 0) of
                                            true -> nil;
                                            false -> [true, al_wrap(al_div(A, B)), Fuel, Mem]
                                        end;
                                        false -> case (Hn =:= "/") of
                                            true -> case (B =:= 0) of
                                                true -> nil;
                                                false ->
                                                    R_2 = al_div(A, B),
                                                    case al_truthy(xa_fixnum_fits(R_2)) of
                                                        true -> [true, R_2, Fuel, Mem];
                                                        false -> nil
                                                    end
                                            end;
                                            false -> case ((Hn =:= "fxmod") orelse (Hn =:= "mod")) of
                                                true -> case (B =:= 0) of
                                                    true -> nil;
                                                    false -> [true, al_mod(A, B), Fuel, Mem]
                                                end;
                                                false -> case ((Hn =:= "fx=") orelse (Hn =:= "=")) of
                                                    true -> [true, (A =:= B), Fuel, Mem];
                                                    false -> case ((Hn =:= "fx<") orelse (Hn =:= "<")) of
                                                        true -> [true, (A < B), Fuel, Mem];
                                                        false -> case ((Hn =:= "fx>") orelse (Hn =:= ">")) of
                                                            true -> [true, (A > B), Fuel, Mem];
                                                            false -> case ((Hn =:= "fx<=") orelse (Hn =:= "<=")) of
                                                                true -> [true, (A =< B), Fuel, Mem];
                                                                false -> case ((Hn =:= "fx>=") orelse (Hn =:= ">=")) of
                                                                    true -> [true, (A >= B), Fuel, Mem];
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
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% True when `v` is an internal direct-host evaluator closure object (must never leak as a vector or AST datum).
xa_fev_clo_p(V) ->
    ((is_tuple(V) andalso element(1, V) =:= al_vec) andalso
        (al_len(V) =:= 4) andalso
        (al_at(V, 0) =:= '__fev_clo')).

%% True when any node in bounded worklist `stk` is an internal direct-host closure object.
xa_fev_has_clo_p(Stk) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case al_truthy(xa_fev_clo_p(X)) of
                true -> true;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_fev_has_clo_p([al_car(X) | al_cons(al_cdr(X), Rem)]);
                    false -> xa_fev_has_clo_p(Rem)
                end
            end
    end.

%% Validate a proper list of strings for `bytes-concat` while charging fuel and summing byte lengths.
% local
xa_fev_safe_bcat_scan(Xs, Tot, Fuel, Mem) ->
    case ((Fuel =< 0) orelse (Mem =< 0)) of
        true -> nil;
        false -> case (Xs =:= nil orelse Xs =:= []) of
            true -> al_cons(Tot, Fuel);
            false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs))) of
                true -> Nt = al_wrap((Tot + al_len(al_car(Xs)))),
                case (al_wrap((Mem - al_wrap((Nt + 32)))) =< 0) of
                    true -> nil;
                    false -> xa_fev_safe_bcat_scan(al_cdr(Xs), Nt, al_wrap((Fuel - 1)), Mem)
                end;
                false -> nil
            end
        end
    end.

%% Safe string/symbol/index builtins charging fuel & allocation bytes and rejecting bignum indices cleanly.
% local
xa_fev_bi_str(Hn, Args, N, Fuel, Mem) ->
    case (Hn =:= "str") of
        true -> case ((N =:= 1) andalso
            al_truthy(begin
                A = al_car(Args),
                ((A =:= nil orelse A =:= []) orelse
                    (A =:= true) orelse
                    is_atom(A) orelse
                    is_list(A) orelse
                    is_number(A))
            end)) of
            true ->
                S = al_str(al_car(Args)),
                M1 = al_wrap((Mem - al_wrap((al_len(S) + 32)))),
                case (M1 =< 0) of
                    true -> nil;
                    false -> [true, S, Fuel, M1]
                end;
            false -> nil
        end;
        false -> case (Hn =:= "symbol-to-string") of
            true -> case ((N =:= 1) andalso is_atom(al_car(Args))) of
                true ->
                    S_1 = al_str(al_car(Args)),
                    M1_1 = al_wrap((Mem - al_wrap((al_len(S_1) + 32)))),
                    case (M1_1 =< 0) of
                        true -> nil;
                        false -> [true, S_1, Fuel, M1_1]
                    end;
                false -> nil
            end;
            false -> case (Hn =:= "bytes-byte") of
                true -> case ((N =:= 1) andalso
                    al_truthy(xa_fev_fixp(al_car(Args))) andalso
                    (al_car(Args) >= 0) andalso
                    (al_car(Args) =< 255) andalso
                    (Mem > 32)) of
                    true -> [true, bytes_byte(al_car(Args)), Fuel, al_wrap((Mem - 32))];
                    false -> nil
                end;
                false -> case (Hn =:= "bytes-u32") of
                    true -> case ((N =:= 1) andalso
                        al_truthy(xa_fev_fixp(al_car(Args))) andalso
                        (al_car(Args) >= 0) andalso
                        (al_car(Args) =< 4294967295) andalso
                        (Mem > 32)) of
                        true -> [true, bytes_u32(al_car(Args)), Fuel, al_wrap((Mem - 32))];
                        false -> nil
                    end;
                    false -> case (Hn =:= "bytes-concat") of
                        true -> case (N =:= 1) of
                            true ->
                                Sc = xa_fev_safe_bcat_scan(al_car(Args), 0, Fuel, Mem),
                                case (Sc =:= nil orelse Sc =:= []) of
                                    true -> nil;
                                    false ->
                                        M1_2 = al_wrap((Mem - al_wrap((al_car(Sc) + 32)))),
                                        case (M1_2 =< 0) of
                                            true -> nil;
                                            false -> [true, bytes_concat(al_car(Args)), al_cdr(Sc), M1_2]
                                        end
                                end;
                            false -> nil
                        end;
                        false -> case ((Hn =:= "sym") orelse (Hn =:= "string-to-symbol")) of
                            true -> case ((N =:= 1) andalso
                                is_list(al_car(Args)) andalso
                                (al_len(al_car(Args)) > 0) andalso
                                (al_len(al_car(Args)) =< 4096)) of
                                true -> M1_3 = al_wrap((Mem - al_wrap((al_len(al_car(Args)) + 32)))),
                                case (M1_3 =< 0) of
                                    true -> nil;
                                    false -> [true, al_sym(al_car(Args)), Fuel, M1_3]
                                end;
                                false -> case ((Hn =:= "sym") andalso (N =:= 1) andalso is_atom(al_car(Args))) of
                                    true -> [true, al_car(Args), Fuel, Mem];
                                    false -> nil
                                end
                            end;
                            false -> case (Hn =:= "string-downcase") of
                                true -> case ((N =:= 1) andalso is_list(al_car(Args))) of
                                    true ->
                                        Ln = al_len(al_car(Args)),
                                        F1 = al_wrap((Fuel - al_wrap((1 + (Ln bsr 4))))),
                                        M1_4 = al_wrap((Mem - al_wrap((Ln + 32)))),
                                        case ((F1 =< 0) orelse (M1_4 =< 0)) of
                                            true -> nil;
                                            false -> [true, string:lowercase(al_car(Args)), F1, M1_4]
                                        end;
                                    false -> nil
                                end;
                                false -> case ((Hn =:= "cat") orelse (Hn =:= "string-append")) of
                                    true -> xa_fev_safe_cat(Args, 0, nil, Fuel, Mem);
                                    false -> case ((Hn =:= "len") orelse (Hn =:= "length") orelse (Hn =:= "string-length")) of
                                        true -> case (N =:= 1) of
                                            true ->
                                                A_1 = al_car(Args),
                                                case is_list(A_1) of
                                                    true -> [true, al_len(A_1), Fuel, Mem];
                                                    false -> case ((not (Hn =:= "string-length")) andalso
                                                        (is_tuple(A_1) andalso element(1, A_1) =:= al_vec) andalso
                                                        (not al_truthy(xa_fev_clo_p(A_1)))) of
                                                        true -> [true, al_len(A_1), Fuel, Mem];
                                                        false -> case ((not (Hn =:= "string-length")) andalso
                                                            ((A_1 =:= nil orelse A_1 =:= []) orelse (is_list(A_1) andalso A_1 =/= []))) of
                                                            true -> Pl = xa_fev_plen_lim(A_1, 0, Fuel),
                                                            case (Pl >= 0) of
                                                                true -> [true, Pl, al_wrap((Fuel - al_wrap((Pl + 1)))), Mem];
                                                                false -> nil
                                                            end;
                                                            false -> nil
                                                        end
                                                    end
                                                end;
                                            false -> nil
                                        end;
                                        false -> case ((Hn =:= "sub") orelse (Hn =:= "substring")) of
                                            true -> case ((N =:= 3) andalso
                                                is_list(al_car(Args)) andalso
                                                al_truthy(xa_fev_fixp(al_nth(1, Args))) andalso
                                                al_truthy(xa_fev_fixp(al_nth(2, Args)))) of
                                                true ->
                                                    S_2 = al_car(Args),
                                                    I = al_nth(1, Args),
                                                    J = al_nth(2, Args),
                                                    case ((I >= 0) andalso (I =< J) andalso (J =< al_len(S_2))) of
                                                        true ->
                                                            M1_5 = al_wrap((Mem - al_wrap((al_wrap((J - I)) + 32)))),
                                                            case (M1_5 =< 0) of
                                                                true -> nil;
                                                                false -> [true, al_sub(S_2, I, J), Fuel, M1_5]
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "string-find") of
                                                true -> case ((N =:= 3) andalso
                                                    is_list(al_car(Args)) andalso
                                                    is_list(al_nth(1, Args)) andalso
                                                    al_truthy(xa_fev_fixp(al_nth(2, Args)))) of
                                                    true ->
                                                        S_3 = al_car(Args),
                                                        I_1 = al_nth(2, Args),
                                                        case ((I_1 >= 0) andalso (I_1 =< al_len(S_3))) of
                                                            true -> [true, string_find(S_3, al_nth(1, Args), I_1), Fuel, Mem];
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                                false -> case (Hn =:= "string-eq-at") of
                                                    true -> case ((N =:= 3) andalso
                                                        is_list(al_car(Args)) andalso
                                                        al_truthy(xa_fev_fixp(al_nth(1, Args))) andalso
                                                        is_list(al_nth(2, Args)) andalso
                                                        (al_nth(1, Args) >= 0)) of
                                                        true -> [true, string_eq_at(al_car(Args), al_nth(1, Args), al_nth(2, Args)), Fuel, Mem];
                                                        false -> nil
                                                    end;
                                                    false -> case ((Hn =:= "char-code-at") orelse (Hn =:= "byte") orelse (Hn =:= "at")) of
                                                        true -> case ((N =:= 2) andalso al_truthy(xa_fev_fixp(al_nth(1, Args)))) of
                                                            true ->
                                                                A_2 = al_car(Args),
                                                                I_2 = al_nth(1, Args),
                                                                case (is_list(A_2) andalso (I_2 >= 0) andalso (I_2 < al_len(A_2))) of
                                                                    true -> [true, al_at(A_2, I_2), Fuel, Mem];
                                                                    false -> case ((Hn =:= "at") andalso
                                                                        (is_tuple(A_2) andalso element(1, A_2) =:= al_vec) andalso
                                                                        (not al_truthy(xa_fev_clo_p(A_2))) andalso
                                                                        (I_2 >= 0) andalso
                                                                        (I_2 < al_len(A_2))) of
                                                                        true -> [true, al_at(A_2, I_2), Fuel, Mem];
                                                                        false -> case ((Hn =:= "at") andalso (is_list(A_2) andalso A_2 =/= [])) of
                                                                            true -> xa_fev_safe_nth(I_2, A_2, Fuel, Mem);
                                                                            false -> nil
                                                                        end
                                                                    end
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> case (Hn =:= "format-sexp") of
                                                            true -> case (N =:= 1) of
                                                                true ->
                                                                    Cap = case (Fuel < 8192) of
                                                                        true -> Fuel;
                                                                        false -> 8192
                                                                    end,
                                                                    Rem = xa_fev_tree_ok([al_car(Args)], Cap),
                                                                    case (Rem < 0) of
                                                                        true -> nil;
                                                                        false ->
                                                                            Fs = format_sexp(al_car(Args)),
                                                                            M1_6 = al_wrap((Mem - al_wrap((al_len(Fs) + 32)))),
                                                                            case (M1_6 =< 0) of
                                                                                true -> nil;
                                                                                false -> [true, Fs, al_wrap((Fuel - al_wrap((Cap - Rem)))), M1_6]
                                                                            end
                                                                    end;
                                                                false -> nil
                                                            end;
                                                            false -> xa_fev_bi_num(Hn, Args, Fuel, Mem)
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

%% Fast symbol-keyed dispatch for hot pure builtins in `xa-fev-apply-call`, falling back to string-keyed `xa-fev-apply-bi`.
xa_fev_apply_bi_sym(Hd, Args, Fuel, Mem) ->
    case ((Fuel =< 1) orelse (Mem =< 0)) of
        true -> nil;
        false -> case (Hd =:= cons) of
            true -> case ((is_list(Args) andalso Args =/= []) andalso
                al_pairp(al_cdr(Args)) andalso
                al_null(al_cdr(al_cdr(Args))) andalso
                (Mem > 32)) of
                true -> [true, al_cons(al_car(Args), al_car(al_cdr(Args))), al_wrap((Fuel - 3)), al_wrap((Mem - 32))];
                false -> nil
            end;
            false -> case (Hd =:= car) of
                true -> case ((is_list(Args) andalso Args =/= []) andalso
                    al_null(al_cdr(Args)) andalso
                    al_pairp(al_car(Args))) of
                    true -> [true, al_car(al_car(Args)), al_wrap((Fuel - 2)), Mem];
                    false -> nil
                end;
                false -> case (Hd =:= cdr) of
                    true -> case ((is_list(Args) andalso Args =/= []) andalso
                        al_null(al_cdr(Args)) andalso
                        al_pairp(al_car(Args))) of
                        true -> [true, al_cdr(al_car(Args)), al_wrap((Fuel - 2)), Mem];
                        false -> nil
                    end;
                    false -> case ((Hd =:= null) orelse (Hd =:= 'not')) of
                        true -> case ((is_list(Args) andalso Args =/= []) andalso al_null(al_cdr(Args))) of
                            true -> [true, al_null(al_car(Args)), al_wrap((Fuel - 2)), Mem];
                            false -> nil
                        end;
                        false -> case (Hd =:= byte) of
                            true -> case ((is_list(Args) andalso Args =/= []) andalso
                                al_pairp(al_cdr(Args)) andalso
                                al_null(al_cdr(al_cdr(Args))) andalso
                                is_list(al_car(Args)) andalso
                                al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                true ->
                                    S = al_car(Args),
                                    I = al_car(al_cdr(Args)),
                                    case ((I >= 0) andalso (I < al_len(S))) of
                                        true -> [true, al_at(S, I), al_wrap((Fuel - 3)), Mem];
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> case ((Hd =:= '=') orelse (Hd =:= 'fx=')) of
                                true -> case ((is_list(Args) andalso Args =/= []) andalso
                                    al_pairp(al_cdr(Args)) andalso
                                    al_null(al_cdr(al_cdr(Args))) andalso
                                    al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                    al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                    true -> [true, (al_car(Args) =:= al_car(al_cdr(Args))), al_wrap((Fuel - 3)), Mem];
                                    false -> nil
                                end;
                                false -> case ((Hd =:= '<') orelse (Hd =:= 'fx<')) of
                                    true -> case ((is_list(Args) andalso Args =/= []) andalso
                                        al_pairp(al_cdr(Args)) andalso
                                        al_null(al_cdr(al_cdr(Args))) andalso
                                        al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                        al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                        true -> [true, (al_car(Args) < al_car(al_cdr(Args))), al_wrap((Fuel - 3)), Mem];
                                        false -> nil
                                    end;
                                    false -> case ((Hd =:= '>=') orelse (Hd =:= 'fx>=')) of
                                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                                            al_pairp(al_cdr(Args)) andalso
                                            al_null(al_cdr(al_cdr(Args))) andalso
                                            al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                            al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                            true -> [true, (al_car(Args) >= al_car(al_cdr(Args))), al_wrap((Fuel - 3)), Mem];
                                            false -> nil
                                        end;
                                        false -> case ((Hd =:= '<=') orelse (Hd =:= 'fx<=')) of
                                            true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                al_pairp(al_cdr(Args)) andalso
                                                al_null(al_cdr(al_cdr(Args))) andalso
                                                al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                                al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                                true -> [true, (al_car(Args) =< al_car(al_cdr(Args))), al_wrap((Fuel - 3)), Mem];
                                                false -> nil
                                            end;
                                            false -> case ((Hd =:= '+') orelse (Hd =:= 'fx+')) of
                                                true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                    al_pairp(al_cdr(Args)) andalso
                                                    al_null(al_cdr(al_cdr(Args))) andalso
                                                    al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                                    al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                                    true ->
                                                        R = (al_car(Args) + al_car(al_cdr(Args))),
                                                        case al_truthy(xa_fixnum_fits(R)) of
                                                            true -> [true, R, al_wrap((Fuel - 3)), Mem];
                                                            false -> nil
                                                        end;
                                                    false -> xa_fev_apply_bi(al_str(Hd), Args, Fuel, Mem)
                                                end;
                                                false -> case ((Hd =:= '-') orelse (Hd =:= 'fx-')) of
                                                    true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                        al_pairp(al_cdr(Args)) andalso
                                                        al_null(al_cdr(al_cdr(Args))) andalso
                                                        al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                                        al_truthy(xa_fev_fixp(al_car(al_cdr(Args))))) of
                                                        true ->
                                                            R_1 = (al_car(Args) - al_car(al_cdr(Args))),
                                                            case al_truthy(xa_fixnum_fits(R_1)) of
                                                                true -> [true, R_1, al_wrap((Fuel - 3)), Mem];
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                    false -> case (Hd =:= 'bytes-byte') of
                                                        true -> case ((is_list(Args) andalso Args =/= []) andalso
                                                            al_null(al_cdr(Args)) andalso
                                                            al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                                            (al_car(Args) >= 0) andalso
                                                            (al_car(Args) =< 255) andalso
                                                            (Mem > 32)) of
                                                            true -> [true, bytes_byte(al_car(Args)), al_wrap((Fuel - 2)), al_wrap((Mem - 32))];
                                                            false -> nil
                                                        end;
                                                        false -> xa_fev_apply_bi(al_str(Hd), Args, Fuel, Mem)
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

%% Apply a pure builtin `hn` to evaluated argument list `args` charging fuel & allocation bytes; returns
%% `(list t val rem-fuel rem-mem)` or `nil` to fall back cleanly to the sandbox JIT.
xa_fev_apply_bi(Hn, Args, Fuel, Mem) ->
    N = xa_fev_plen_lim(Args, 0, Fuel),
    case (N < 0) of
        true -> nil;
        false ->
            F1 = al_wrap((Fuel - al_wrap((N + 1)))),
            case ((F1 =< 0) orelse (Mem =< 0)) of
                true -> nil;
                false -> case (Hn =:= "cons") of
                    true -> case ((N =:= 2) andalso (Mem > 32)) of
                        true -> [true, al_cons(al_car(Args), al_nth(1, Args)), F1, al_wrap((Mem - 32))];
                        false -> nil
                    end;
                    false -> case (Hn =:= "car") of
                        true -> case ((N =:= 1) andalso al_pairp(al_car(Args))) of
                            true -> [true, al_car(al_car(Args)), F1, Mem];
                            false -> nil
                        end;
                        false -> case (Hn =:= "cdr") of
                            true -> case ((N =:= 1) andalso al_pairp(al_car(Args))) of
                                true -> [true, al_cdr(al_car(Args)), F1, Mem];
                                false -> nil
                            end;
                            false -> case (Hn =:= "caar") of
                                true -> case ((N =:= 1) andalso al_pairp(al_car(Args)) andalso al_pairp(al_car(al_car(Args)))) of
                                    true -> [true, al_car(al_car(al_car(Args))), F1, Mem];
                                    false -> nil
                                end;
                                false -> case (Hn =:= "cadr") of
                                    true -> case ((N =:= 1) andalso al_pairp(al_car(Args)) andalso al_pairp(al_cdr(al_car(Args)))) of
                                        true -> [true, al_car(al_cdr(al_car(Args))), F1, Mem];
                                        false -> nil
                                    end;
                                    false -> case (Hn =:= "cdar") of
                                        true -> case ((N =:= 1) andalso al_pairp(al_car(Args)) andalso al_pairp(al_car(al_car(Args)))) of
                                            true -> [true, al_cdr(al_car(al_car(Args))), F1, Mem];
                                            false -> nil
                                        end;
                                        false -> case (Hn =:= "cddr") of
                                            true -> case ((N =:= 1) andalso al_pairp(al_car(Args)) andalso al_pairp(al_cdr(al_car(Args)))) of
                                                true -> [true, al_cdr(al_cdr(al_car(Args))), F1, Mem];
                                                false -> nil
                                            end;
                                            false -> case (Hn =:= "list") of
                                                true -> M1 = al_wrap((Mem - al_wrap((N * 32)))),
                                                case (M1 =< 0) of
                                                    true -> nil;
                                                    false -> [true, Args, F1, M1]
                                                end;
                                                false -> case (Hn =:= "append") of
                                                    true -> xa_fev_safe_append_loop(Args, nil, F1, Mem);
                                                    false -> case (Hn =:= "reverse") of
                                                        true -> case (N =:= 1) of
                                                            true ->
                                                                Pl = xa_fev_plen_lim(al_car(Args), 0, F1),
                                                                case (Pl < 0) of
                                                                    true -> nil;
                                                                    false ->
                                                                        M1_1 = al_wrap((Mem - al_wrap((Pl * 32)))),
                                                                        case (M1_1 =< 0) of
                                                                            true -> nil;
                                                                            false -> [true, lists:reverse(al_car(Args)), al_wrap((F1 - al_wrap((Pl + 1)))), M1_1]
                                                                        end
                                                                end;
                                                            false -> nil
                                                        end;
                                                        false -> case (Hn =:= "nth") of
                                                            true -> case ((N =:= 2) andalso al_truthy(xa_fev_fixp(al_car(Args)))) of
                                                                true -> xa_fev_safe_nth(al_car(Args), al_nth(1, Args), F1, Mem);
                                                                false -> nil
                                                            end;
                                                            false -> case ((Hn =:= "null") orelse (Hn =:= "not")) of
                                                                true -> case (N =:= 1) of
                                                                    true -> [true, al_null(al_car(Args)), F1, Mem];
                                                                    false -> nil
                                                                end;
                                                                false -> case (Hn =:= "pairp") of
                                                                    true -> case (N =:= 1) of
                                                                        true -> [true, al_pairp(al_car(Args)), F1, Mem];
                                                                        false -> nil
                                                                    end;
                                                                    false -> case (Hn =:= "symbolp") of
                                                                        true -> case (N =:= 1) of
                                                                            true -> [true, is_atom(al_car(Args)), F1, Mem];
                                                                            false -> nil
                                                                        end;
                                                                        false -> case (Hn =:= "stringp") of
                                                                            true -> case (N =:= 1) of
                                                                                true -> [true, is_list(al_car(Args)), F1, Mem];
                                                                                false -> nil
                                                                            end;
                                                                            false -> case (Hn =:= "numberp") of
                                                                                true -> case (N =:= 1) of
                                                                                    true -> [true, is_number(al_car(Args)), F1, Mem];
                                                                                    false -> nil
                                                                                end;
                                                                                false -> case (Hn =:= "f64p") of
                                                                                    true -> case (N =:= 1) of
                                                                                        true -> [true, is_float(al_car(Args)), F1, Mem];
                                                                                        false -> nil
                                                                                    end;
                                                                                    false -> case (Hn =:= "vecp") of
                                                                                        true -> case ((N =:= 1) andalso (not al_truthy(xa_fev_clo_p(al_car(Args))))) of
                                                                                            true -> [true, al_vecp(al_car(Args)), F1, Mem];
                                                                                            false -> nil
                                                                                        end;
                                                                                        false -> case (Hn =:= "eq") of
                                                                                            true -> case (N =:= 2) of
                                                                                                true ->
                                                                                                    A = al_car(Args),
                                                                                                    B = al_nth(1, Args),
                                                                                                    case (al_truthy(xa_fev_clo_p(A)) orelse al_truthy(xa_fev_clo_p(B))) of
                                                                                                        true -> nil;
                                                                                                        false -> case (A =:= B) of
                                                                                                            true -> [true, true, F1, Mem];
                                                                                                            false -> case ((is_list(A) andalso is_list(B)) orelse
                                                                                                                (is_float(A) andalso is_float(B)) orelse
                                                                                                                (is_number(A) andalso
                                                                                                                    is_number(B) andalso
                                                                                                                    (not al_truthy(xa_fev_fixp(A))) andalso
                                                                                                                    (not al_truthy(xa_fev_fixp(B))))) of
                                                                                                                true -> nil;
                                                                                                                false -> [true, nil, F1, Mem]
                                                                                                            end
                                                                                                        end
                                                                                                    end;
                                                                                                false -> nil
                                                                                            end;
                                                                                            false -> case (Hn =:= "equal") of
                                                                                                true -> case ((N =:= 2) andalso
                                                                                                    (not al_truthy(xa_fev_clo_p(al_car(Args)))) andalso
                                                                                                    (not al_truthy(xa_fev_clo_p(al_nth(1, Args))))) of
                                                                                                    true ->
                                                                                                        R = xa_fev_safe_equal([al_cons(al_car(Args), al_nth(1, Args))], F1),
                                                                                                        case (R =:= nil orelse R =:= []) of
                                                                                                            true -> nil;
                                                                                                            false -> [true, al_nth(1, R), al_nth(2, R), Mem]
                                                                                                        end;
                                                                                                    false -> nil
                                                                                                end;
                                                                                                false -> case (Hn =:= "member") of
                                                                                                    true -> case (N =:= 2) of
                                                                                                        true ->
                                                                                                            R_1 = xa_fev_safe_member(al_car(Args), al_nth(1, Args), F1),
                                                                                                            case (R_1 =:= nil orelse R_1 =:= []) of
                                                                                                                true -> nil;
                                                                                                                false -> [true, al_nth(1, R_1), al_nth(2, R_1), Mem]
                                                                                                            end;
                                                                                                        false -> nil
                                                                                                    end;
                                                                                                    false -> case (Hn =:= "assoc") of
                                                                                                        true -> case (N =:= 2) of
                                                                                                            true -> xa_fev_safe_assoc(al_car(Args), al_nth(1, Args), F1, Mem);
                                                                                                            false -> nil
                                                                                                        end;
                                                                                                        false -> case (Hn =:= "__xam_mg") of
                                                                                                            true -> case ((N =:= 2) andalso
                                                                                                                is_number(al_car(Args)) andalso
                                                                                                                (not is_float(al_car(Args))) andalso
                                                                                                                is_list(al_nth(1, Args)) andalso
                                                                                                                (al_len(al_nth(1, Args)) =< 1024)) of
                                                                                                                true ->
                                                                                                                    Res = al_sym(("__mg_" ++ (al_str(al_car(Args)) ++ ("_" ++ al_nth(1, Args))))),
                                                                                                                    M1_2 = al_wrap((Mem - 64)),
                                                                                                                    case (M1_2 =< 0) of
                                                                                                                        true -> nil;
                                                                                                                        false -> [true, Res, F1, M1_2]
                                                                                                                    end;
                                                                                                                false -> nil
                                                                                                            end;
                                                                                                            false -> case (Hn =:= "__xam_spl") of
                                                                                                                true -> case (N =:= 1) of
                                                                                                                    true ->
                                                                                                                        Pl_1 = xa_fev_plen_lim(al_car(Args), 0, F1),
                                                                                                                        case (Pl_1 >= 0) of
                                                                                                                            true -> [true, al_car(Args), al_wrap((F1 - al_wrap((Pl_1 + 1)))), Mem];
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                    false -> nil
                                                                                                                end;
                                                                                                                false -> case (Hn =:= "xa-std-proper-list-p") of
                                                                                                                    true -> case (N =:= 1) of
                                                                                                                        true ->
                                                                                                                            Pl_2 = xa_fev_plen_lim(al_car(Args), 0, F1),
                                                                                                                            case (Pl_2 >= 0) of
                                                                                                                                true -> [true, true, al_wrap((F1 - al_wrap((Pl_2 + 1)))), Mem];
                                                                                                                                false -> case (Pl_2 =:= -1) of
                                                                                                                                    true -> [true, nil, F1, Mem];
                                                                                                                                    false -> nil
                                                                                                                                end
                                                                                                                            end;
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                    false -> case (Hn =:= "__xam_len") of
                                                                                                                        true -> case ((N =:= 2) andalso al_truthy(xa_fev_fixp(al_nth(1, Args)))) of
                                                                                                                            true ->
                                                                                                                                Pl_3 = xa_fev_plen_lim(al_car(Args), 0, F1),
                                                                                                                                case (Pl_3 >= 0) of
                                                                                                                                    true -> [true, al_wrap((al_nth(1, Args) + Pl_3)), al_wrap((F1 - al_wrap((Pl_3 + 1)))), Mem];
                                                                                                                                    false -> case (Pl_3 =:= -1) of
                                                                                                                                        true -> [true, -1, F1, Mem];
                                                                                                                                        false -> nil
                                                                                                                                    end
                                                                                                                                end;
                                                                                                                            false -> nil
                                                                                                                        end;
                                                                                                                        false -> case (Hn =:= "__xam_drop") of
                                                                                                                            true -> case ((N =:= 2) andalso
                                                                                                                                al_truthy(xa_fev_fixp(al_car(Args))) andalso
                                                                                                                                (al_car(Args) >= 0) andalso
                                                                                                                                (al_car(Args) < F1)) of
                                                                                                                                true -> [true, xa_fev_drop(al_car(Args), al_nth(1, Args)), al_wrap((F1 - al_car(Args))), Mem];
                                                                                                                                false -> nil
                                                                                                                            end;
                                                                                                                            false -> case (Hn =:= "error") of
                                                                                                                                true -> nil;
                                                                                                                                false -> xa_fev_bi_str(Hn, Args, N, F1, Mem)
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

%% Add `__mg_<id>_*` symbol `x` to `am` when valid (generic `>=` handles bignum ids safely).
% local
xa_umac_fw_mg_add(X, Am) ->
    case is_atom(X) of
        true ->
            S = string:lowercase(al_str(X)),
            case ((al_len(S) >= 7) andalso
                al_truthy(string_eq_at(S, 0, "__mg_")) andalso
                (xa_umac_parse_mg_id_loop(S, 5, al_len(S), 0) >= 0)) of
                true -> al_put(Am, S, true);
                false -> Am
            end;
        false -> Am
    end.

%% Collect all `__mg_<id>_*` symbols across AST worklist into map `am`.
xa_umac_fw_mgc(X, Rem, Am) ->
    case (is_list(X) andalso X =/= []) of
        true -> A = al_car(X),
        case ((is_list(A) andalso A =/= []) orelse (is_tuple(A) andalso element(1, A) =:= al_vec)) of
            true -> xa_umac_fw_mgc(A, al_cons(al_cdr(X), Rem), Am);
            false -> xa_umac_fw_mgc(al_cdr(X), Rem, xa_umac_fw_mg_add(A, Am))
        end;
        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
            true -> R2 = xa_umac_push_vec(X, 0, al_len(X), Rem),
            case (R2 =:= nil orelse R2 =:= []) of
                true -> Am;
                false -> xa_umac_fw_mgc(al_car(R2), al_cdr(R2), Am)
            end;
            false -> case (Rem =:= nil orelse Rem =:= []) of
                true -> xa_umac_fw_mg_add(X, Am);
                false -> xa_umac_fw_mgc(al_car(Rem), al_cdr(Rem), xa_umac_fw_mg_add(X, Am))
            end
        end
    end.

%% Budget-charged check whether `s` is derived from a gensym prefix in `am` (`__mg_<id>_<pfx><non-alnum>...`);
%% returns `(cons matched-bool rem-bud)` or `nil` when `bud` is exhausted (sealing O(N^2) long-symbol CPU DoS).
% local
xa_umac_fw_derived_bud(S, Am, I, N, Bud) ->
    case (Bud =< 0) of
        true -> nil;
        false -> case (I >= N) of
            true -> al_cons(nil, Bud);
            false -> case al_truthy(begin
                C = al_at(S, I),
                (not (((C >= 48) andalso (C =< 57)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                ((C >= 65) andalso (C =< 90))))
            end) of
                true -> B1 = al_wrap((Bud - al_wrap((I + 1)))),
                case (B1 =< 0) of
                    true -> nil;
                    false -> case maps:is_key(al_sub(S, 0, I), Am) of
                        true -> al_cons(true, B1);
                        false -> xa_umac_fw_derived_bud(S, Am, al_wrap((I + 1)), N, B1)
                    end
                end;
                false -> xa_umac_fw_derived_bud(S, Am, al_wrap((I + 1)), N, al_wrap((Bud - 1)))
            end
        end
    end.

%% True when `sh` is one of the allowed `__xa_b_<builtin>` alias heads in macro output.
% local
xa_umac_fw_ok_bi_p(Sh) ->
    case (al_len(Sh) > 7) of
        true ->
            case al_truthy(string_eq_at(Sh, 0, "__xa_b_")) of
                true ->
                    begin
                        Bn = al_sub(Sh, 7, al_len(Sh)),
                        ((string_find(Bn, "|", 0) < 0) andalso
                            (string_find(
                                "|error|xa-try|read-file|mmap-file|write-file|append-file|bytes-write-file|sys-exec|proc-spawn|proc-write|proc-read-line|proc-wait|print|print-err|write-stdout|read-line|cli-args|sys-argv|sys-time-ns|sys-wall-seconds|sys-stat|sys-readdir|sys-lstat|sys-readlink|sys-getcwd|sys-mkdir|sys-rename|sys-unlink|make-pid|node-listen|node-connect|unix-listen|unix-accept|unix-connect|unix-read-line|unix-read-line-bounded|unix-write|unix-write-bounded|unix-close|shm-ring-attach|shm-ring-call|shm-ring-close|spawn|self|send|recv|recv-timeout|monitor|pmap|xa-write-elf-raw|xa-jit-call|xa-jit-sandbox|xa-jit-sandbox-stats|xa-jit-sandbox-isolated|",
                                ("|" ++ (Bn ++ "|")),
                                0
                            ) >= 0))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check whether lowercase symbol `target` appears anywhere in bounded AST worklist `stk`.
% local
xa_umac_fw_sym_in_p(Stk, Target) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            X = al_car(Stk),
            Rem = al_cdr(Stk),
            case is_atom(X) of
                true -> case (string:lowercase(al_str(X)) =:= Target) of
                    true -> true;
                    false -> xa_umac_fw_sym_in_p(Rem, Target)
                end;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_umac_fw_sym_in_p([al_car(X) | al_cons(al_cdr(X), Rem)], Target);
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> xa_umac_fw_sym_in_p(xa_umac_push_vec(X, 0, al_len(X), Rem), Target);
                        false -> xa_umac_fw_sym_in_p(Rem, Target)
                    end
                end
            end
    end.

%% Bounded check that macro input `args` stays within `rem-nodes` (16,384) and nesting `max-d` (256), matching
%% sandbox pre-checks so oversized inputs fall back immediately to the real OS sandbox.
xa_umac_fw_arg_ok_p(Stk, RemN, MaxD) ->
    case (RemN =< 0) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> true;
            false -> It = al_car(Stk),
            X = al_car(It),
            D = al_cdr(It),
            Rem = al_cdr(Stk),
            case (D > MaxD) of
                true -> nil;
                false -> case (is_list(X) andalso X =/= []) of
                    true -> xa_umac_fw_arg_ok_p(
                        [al_cons(al_car(X), al_wrap((D + 1))) | al_cons(al_cons(al_cdr(X), D), Rem)],
                        al_wrap((RemN - 1)),
                        MaxD
                    );
                    false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                        true -> nil;
                        false -> case (is_atom(X) andalso (al_len(al_str(X)) > 4096)) of
                            true -> nil;
                            false -> case (is_list(X) andalso (al_len(X) > 4096)) of
                                true -> nil;
                                false -> xa_umac_fw_arg_ok_p(Rem, al_wrap((RemN - 1)), MaxD)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Compiled host mirror of `__xam_chk_out_l`: validates hygiene, privacy, gensyms (bignum-safe and budget-charged),
%% serializability, tree node budget `bud`, and nesting depth `<= 256`; returns `(cons gm rem-bud)` or `nil` on fallback.
xa_umac_fchk_out_l(Stk, Args, Mid, Am, Hn, Ctx, Gm, Bud) ->
    case (Bud =< 0) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> al_cons(Gm, Bud);
            false -> It = al_car(Stk),
            X = al_car(It),
            D = al_cdr(It),
            Rem = al_cdr(Stk),
            B1 = al_wrap((Bud - 1)),
            case (D > 256) of
                true -> nil;
                false -> case is_atom(X) of
                    true -> S = string:lowercase(al_str(X)),
                    Sn = al_len(S),
                    case (Sn > 4096) of
                        true -> nil;
                        false -> case ((Sn >= 5) andalso
                            (al_truthy(string_eq_at(S, 0, "__xa_")) orelse
                                ((Sn >= 6) andalso al_truthy(string_eq_at(S, 0, "__xam_"))))) of
                            true -> nil;
                            false -> case al_truthy(begin
                                Pm = maps:get(S, al_at(Ctx, 2), nil),
                                ((not (Pm =:= nil orelse Pm =:= [])) andalso
                                    (not (Pm =:= maps:get(Hn, al_at(Ctx, 3), nil))) andalso
                                    al_null(xa_umac_fw_sym_in_p([Args], S)))
                            end) of
                                true -> nil;
                                false -> case ((Sn >= 7) andalso al_truthy(string_eq_at(S, 0, "__mg_"))) of
                                    true -> Id = xa_umac_parse_mg_id_loop(S, 5, Sn, 0),
                                    case (Id < 0) of
                                        true -> xa_umac_fchk_out_l(Rem, Args, Mid, Am, Hn, Ctx, Gm, B1);
                                        false -> case (Id =:= Mid) of
                                            true -> xa_umac_fchk_out_l(Rem, Args, Mid, Am, Hn, Ctx, al_put(Gm, S, Mid), B1);
                                            false -> Am2 = case is_number(Am) of
                                                true -> xa_obj_x64_str_set(maps:get(Hn, al_at(Ctx, 4), nil), xa_umac_fw_mgc(Args, nil, #{}));
                                                false -> Am
                                            end,
                                            case maps:is_key(S, Am2) of
                                                true -> xa_umac_fchk_out_l(Rem, Args, Mid, Am2, Hn, Ctx, Gm, B1);
                                                false ->
                                                    Dr = xa_umac_fw_derived_bud(S, Am2, 7, Sn, al_wrap((B1 - Sn))),
                                                    case ((not (Dr =:= nil orelse Dr =:= [])) andalso
                                                        al_truthy(al_car(Dr)) andalso
                                                        al_truthy(begin
                                                            Ow = maps:get(S, Gm, nil),
                                                            ((Ow =:= nil orelse Ow =:= []) orelse (Ow =:= Mid))
                                                        end)) of
                                                        true -> xa_umac_fchk_out_l(Rem, Args, Mid, Am2, Hn, Ctx, al_put(Gm, S, Mid), al_cdr(Dr));
                                                        false -> nil
                                                    end
                                            end
                                        end
                                    end;
                                    false -> xa_umac_fchk_out_l(Rem, Args, Mid, Am, Hn, Ctx, Gm, B1)
                                end
                            end
                        end
                    end;
                    false -> case (is_list(X) andalso X =/= []) of
                        true -> case (is_atom(al_car(X)) andalso
                            al_truthy(begin
                                Sh = string:lowercase(al_str(al_car(X))),
                                case (Sh =:= "__xa_vec_lit") of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        xa_umac_fw_ok_bi_p(Sh)
                                end
                            end)) of
                            true ->
                                xa_umac_fchk_out_l(
                                    al_cons(al_cons(al_cdr(X), al_wrap((D + 1))), Rem),
                                    Args,
                                    Mid,
                                    Am,
                                    Hn,
                                    Ctx,
                                    Gm,
                                    B1
                                );
                            false ->
                                xa_umac_fchk_out_l(
                                    [al_cons(al_car(X), al_wrap((D + 1))) | al_cons(al_cons(al_cdr(X), D), Rem)],
                                    Args,
                                    Mid,
                                    Am,
                                    Hn,
                                    Ctx,
                                    Gm,
                                    B1
                                )
                        end;
                        false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                            true -> nil;
                            false -> case ((X =:= nil orelse X =:= []) orelse is_number(X) orelse is_float(X) orelse is_list(X)) of
                                true -> xa_umac_fchk_out_l(Rem, Args, Mid, Am, Hn, Ctx, Gm, B1);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when symbol string `s` (length `n`) spells `module`, `import`, `newtype`, or `<alias>/newtype` (case-insensitive).
% local
% -spec xa_umac_decl_cand_p(any(), integer()) -> boolean().
xa_umac_decl_cand_p(S, N) ->
    case (N =:= 6) of
        true -> C0 = al_at(S, 0),
        C1 = al_at(S, 1),
        case (((C0 =:= 109) orelse (C0 =:= 77)) andalso ((C1 =:= 111) orelse (C1 =:= 79))) of
            true -> (string:lowercase(S) =:= "module");
            false -> case (((C0 =:= 105) orelse (C0 =:= 73)) andalso ((C1 =:= 109) orelse (C1 =:= 77))) of
                true -> (string:lowercase(S) =:= "import");
                false -> nil
            end
        end;
        false -> case (N =:= 7) of
            true -> C0_1 = al_at(S, 0),
            C1_1 = al_at(S, 1),
            (((C0_1 =:= 110) orelse (C0_1 =:= 78)) andalso
                ((C1_1 =:= 101) orelse (C1_1 =:= 69)) andalso
                (string:lowercase(S) =:= "newtype"));
            false -> case ((N > 8) andalso (al_at(S, al_wrap((N - 8))) =:= 47)) of
                true -> C1_2 = al_at(S, al_wrap((N - 7))),
                C2 = al_at(S, al_wrap((N - 6))),
                case ((C1_2 =:= 110) orelse (C1_2 =:= 78)) of
                    true ->
                        case ((C2 =:= 101) orelse (C2 =:= 69)) of
                            true ->
                                string_eq_at(string:lowercase(S), al_wrap((N - 8)), "/newtype");
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Inspect symbol `x` and update fused prescan flags (bit 2: `__*`, bit 32: `__mg_*`).
% local
% -spec xa_umac_ps_sym(any(), integer()) -> integer().
xa_umac_ps_sym(X, Fl) ->
    S = al_str(X),
    N = al_len(S),
    case ((N >= 2) andalso (al_at(S, 0) =:= 95) andalso (al_at(S, 1) =:= 95)) of
        true ->
            Fl1 = (Fl bor 2),
            case ((N >= 7) andalso
                (al_at(S, 4) =:= 95) andalso
                al_truthy(begin
                    C2 = al_at(S, 2),
                    C3 = al_at(S, 3),
                    (((C2 =:= 109) orelse (C2 =:= 77)) andalso ((C3 =:= 103) orelse (C3 =:= 71)))
                end)) of
                true -> (Fl1 bor 32);
                false -> Fl1
            end;
        false -> Fl
    end.

%% Fast zero-alloc cdr-spine prescan inside a single form body (below declaration level), updating `fl`
%% (bit 1: vecp or f64p, bit 2: `__*`, bit 4: nested decl head, bit 32: `__mg_*`). Over-approximates across `quote`
%% heads so `case`/`match`/`let` clauses headed by `quote` never bypass `xa-nt-desugar-forms` or `xa-mod-chk-nested-modimp`.
% local
% -spec xa_umac_ps_walk(any(), any(), any(), integer()) -> integer().
xa_umac_ps_walk(X, IsHd, Stk, Fl) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        Tl = al_cdr(X),
        case (is_list(Hd) andalso Hd =/= []) of
            true -> Hd0 = al_car(Hd),
            Fl1 = case (is_atom(Hd0) andalso (not (Hd0 =:= nil orelse Hd0 =:= []))) of
                true ->
                    S = al_str(Hd0),
                    N = al_len(S),
                    Fl0 = xa_umac_ps_sym(Hd0, Fl),
                    case al_truthy(xa_umac_decl_cand_p(S, N)) of
                        true -> (Fl0 bor 4);
                        false -> Fl0
                    end;
                false -> Fl
            end,
            xa_umac_ps_walk(
                case is_atom(Hd0) of
                    true -> al_cdr(Hd);
                    false -> Hd
                end,
                (not is_atom(Hd0)),
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> Stk;
                    false -> al_cons([Tl], Stk)
                end,
                Fl1
            );
            false -> case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> Fl0_1 = xa_umac_ps_sym(Hd, Fl),
                Fl1_1 = case (al_truthy(IsHd) andalso al_truthy(xa_umac_decl_cand_p(al_str(Hd), al_len(al_str(Hd))))) of
                    true -> (Fl0_1 bor 4);
                    false -> Fl0_1
                end,
                xa_umac_ps_walk(Tl, nil, Stk, Fl1_1);
                false -> case (is_tuple(Hd) andalso element(1, Hd) =:= al_vec) of
                    true -> xa_umac_ps_walk(Tl, nil, xa_umac_push_vec_q(Hd, 0, al_len(Hd), Stk), (Fl bor 1));
                    false -> case is_float(Hd) of
                        true -> xa_umac_ps_walk(Tl, nil, Stk, (Fl bor 1));
                        false -> xa_umac_ps_walk(Tl, nil, Stk, Fl)
                    end
                end
            end
        end;
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
            true -> Fl1_2 = xa_umac_ps_sym(X, Fl),
            case (Stk =:= nil orelse Stk =:= []) of
                true -> Fl1_2;
                false ->
                    It = al_car(Stk),
                    xa_umac_ps_walk(al_car(It), al_cdr(It), al_cdr(Stk), Fl1_2)
            end;
            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> S1 = xa_umac_push_vec_q(X, 0, al_len(X), Stk),
                Fl1_3 = (Fl bor 1),
                case (S1 =:= nil orelse S1 =:= []) of
                    true -> Fl1_3;
                    false ->
                        It_1 = al_car(S1),
                        xa_umac_ps_walk(al_car(It_1), al_cdr(It_1), al_cdr(S1), Fl1_3)
                end;
                false -> case is_float(X) of
                    true -> Fl1_4 = (Fl bor 1),
                    case (Stk =:= nil orelse Stk =:= []) of
                        true -> Fl1_4;
                        false ->
                            It_2 = al_car(Stk),
                            xa_umac_ps_walk(al_car(It_2), al_cdr(It_2), al_cdr(Stk), Fl1_4)
                    end;
                    false -> case (Stk =:= nil orelse Stk =:= []) of
                        true -> Fl;
                        false -> It_3 = al_car(Stk),
                        xa_umac_ps_walk(al_car(It_3), al_cdr(It_3), al_cdr(Stk), Fl)
                    end
                end
            end
        end
    end.

%% Push elements of vector `v[i..n)` (`is-hd` true per element) onto prescan stack `stk`.
% local
% -spec xa_umac_push_vec_q(any(), integer(), integer(), any()) -> any().
xa_umac_push_vec_q(V, I, N, Stk) ->
    case (I >= N) of
        true -> Stk;
        false -> xa_umac_push_vec_q(V, al_wrap((I + 1)), N, al_cons(al_cons(al_at(V, I), true), Stk))
    end.

%% Tail-recursive worker for `xa-umac-prescan-top` using explicit continuation stack `stk` for top-level `(module ...)` bodies.
% local
% -spec xa_umac_prescan_top_stk(any(), any(), any(), integer()) -> integer().
xa_umac_prescan_top_stk(Forms, InMod, Stk, Fl) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true ->
            Fl1 = case (Forms =:= nil orelse Forms =:= []) of
                true -> Fl;
                false -> xa_umac_ps_walk(Forms, true, nil, Fl)
            end,
            case (Stk =:= nil orelse Stk =:= []) of
                true -> Fl1;
                false -> xa_umac_prescan_top_stk(al_car(al_car(Stk)), al_cdr(al_car(Stk)), al_cdr(Stk), Fl1)
            end;
        false ->
            F = al_car(Forms),
            Rem = al_cdr(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso (not al_null(al_car(F)))) of
                true ->
                    Hd = al_car(F),
                    S = al_str(Hd),
                    N = al_len(S),
                    Fl0 = xa_umac_ps_sym(Hd, Fl),
                    case ((N =:= 6) andalso
                        al_truthy(begin
                            C0 = al_at(S, 0),
                            ((C0 =:= 109) orelse (C0 =:= 77))
                        end) andalso
                        (string:lowercase(S) =:= "module")) of
                        true -> Fl1_1 = case al_truthy(InMod) of
                            true -> (Fl0 bor 12);
                            false -> (Fl0 bor 8)
                        end,
                        case ((not al_truthy(InMod)) andalso al_pairp(al_cdr(F))) of
                            true ->
                                xa_umac_prescan_top_stk(
                                    al_cdr(al_cdr(F)),
                                    true,
                                    al_cons([Rem], Stk),
                                    xa_umac_ps_walk(al_car(al_cdr(F)), true, nil, Fl1_1)
                                );
                            false -> xa_umac_prescan_top_stk(Rem, InMod, Stk, xa_umac_ps_walk(al_cdr(F), nil, nil, Fl1_1))
                        end;
                        false -> case ((N =:= 6) andalso
                            al_truthy(begin
                                C0_1 = al_at(S, 0),
                                ((C0_1 =:= 105) orelse (C0_1 =:= 73))
                            end) andalso
                            (string:lowercase(S) =:= "import")) of
                            true -> xa_umac_prescan_top_stk(Rem, InMod, Stk, xa_umac_ps_walk(al_cdr(F), nil, nil, (Fl0 bor 8)));
                            false -> case al_truthy(xa_umac_decl_cand_p(S, N)) of
                                true -> Low = string:lowercase(S),
                                Fl1_2 = case al_truthy(xa_nt_head_any_p(Low)) of
                                    true -> (Fl0 bor 16);
                                    false -> Fl0
                                end,
                                xa_umac_prescan_top_stk(Rem, InMod, Stk, xa_umac_ps_walk(al_cdr(F), nil, nil, Fl1_2));
                                false -> xa_umac_prescan_top_stk(Rem, InMod, Stk, xa_umac_ps_walk(al_cdr(F), nil, nil, Fl0))
                            end
                        end
                    end;
                false -> xa_umac_prescan_top_stk(Rem, InMod, Stk, xa_umac_ps_walk(F, true, nil, Fl))
            end
    end.

%% Scan one top-level or direct module-body form list `forms` for the fused `xa-expand-user-macros-pm` prescan:
%% bit 1 `vecp`, bit 2 non-quoted `__*`, bit 4 nested decl, bit 8 top `module`/`import`, bit 16 top/mod `newtype`, bit 32 `__mg_*`.
% -spec xa_umac_prescan_top(any(), any(), integer()) -> integer().
xa_umac_prescan_top(Forms, InMod, Fl) ->
    xa_umac_prescan_top_stk(Forms, InMod, nil, Fl).

%% Fast post-expansion `xa-nt-desugar-forms` skipping `xa-nt-chk-nested` when no `newtype` candidate appears anywhere.
xa_umac_nt_desugar_fast(Forms) ->
    Pf = xa_umac_prescan_top(Forms, nil, 0),
    case ((Pf band 20) =:= 0) of
        true -> Forms;
        false -> xa_nt_desugar_forms(Forms)
    end.

%% Build symbol-keyed `!map` `csym` from candidate map key list `ks` (lowercase symbol -> lowercase name string).
% !unique: Acc: !map, -> !map
% -spec xa_umac_cmap_syms(any(), map()) -> map().
xa_umac_cmap_syms(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> xa_umac_cmap_syms(al_cdr(Ks), al_put(Acc, al_sym(al_car(Ks)), al_car(Ks)))
    end.

%% Direct-spine candidate symbol collector caching lowercase non-candidate symbols as `0` in `!map` `csym`.
% local
% !unique: Csym: !map
% -spec xa_umac_syms_in_walk(any(), any(), any(), any(), any(), map(), any()) -> any().
xa_umac_syms_in_walk(Forms, Cmap, Dups, X, Stk, Csym, Out) ->
    case (is_list(X) andalso X =/= []) of
        true -> Hd = al_car(X),
        Tl = al_cdr(X),
        case (is_list(Hd) andalso Hd =/= []) of
            true -> xa_umac_syms_in_walk(
                Forms,
                Cmap,
                Dups,
                Hd,
                case (Tl =:= nil orelse Tl =:= []) of
                    true -> Stk;
                    false -> al_cons(Tl, Stk)
                end,
                Csym,
                Out
            );
            false -> case (is_atom(Hd) andalso (not (Hd =:= nil orelse Hd =:= []))) of
                true -> R0 = maps:get(Hd, Csym, nil),
                case (R0 =:= 0) of
                    true -> case (not (Tl =:= nil orelse Tl =:= [])) of
                        true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, Tl, Stk, Csym, Out);
                        false -> case (is_list(Stk) andalso Stk =/= []) of
                            true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, Out);
                            false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out)
                        end
                    end;
                    false -> case (not (R0 =:= nil orelse R0 =:= [])) of
                        true -> O1 = al_cons(R0, Out),
                        case (not (Tl =:= nil orelse Tl =:= [])) of
                            true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, Tl, Stk, Csym, O1);
                            false -> case (is_list(Stk) andalso Stk =/= []) of
                                true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, O1);
                                false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, O1)
                            end
                        end;
                        false -> S = al_str(Hd),
                        Up = xa_str_has_upper_p(S, 0, al_len(S)),
                        Low = case al_truthy(Up) of
                            true -> string:lowercase(S);
                            false -> S
                        end,
                        Hit = case al_truthy(Up) of
                            true -> xa_sb_has_p(Low, Cmap);
                            false -> nil
                        end,
                        O1_1 = case al_truthy(Hit) of
                            true -> al_cons(Low, Out);
                            false -> Out
                        end,
                        C1 = al_put(Csym, Hd, case al_truthy(Hit) of
    true -> Low;
    false -> 0
end),
                        case (not (Tl =:= nil orelse Tl =:= [])) of
                            true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, Tl, Stk, C1, O1_1);
                            false -> case (is_list(Stk) andalso Stk =/= []) of
                                true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), C1, O1_1);
                                false -> xa_umac_syms_in_next(Forms, Cmap, Dups, C1, O1_1)
                            end
                        end
                    end
                end;
                false -> case (is_tuple(Hd) andalso element(1, Hd) =:= al_vec) of
                    true -> xa_umac_syms_in_walk(
                        Forms,
                        Cmap,
                        Dups,
                        case (Tl =:= nil orelse Tl =:= []) of
                            true -> nil;
                            false -> Tl
                        end,
                        xa_umac_push_vec(Hd, 0, al_len(Hd), Stk),
                        Csym,
                        Out
                    );
                    false -> case (not (Tl =:= nil orelse Tl =:= [])) of
                        true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, Tl, Stk, Csym, Out);
                        false -> case (is_list(Stk) andalso Stk =/= []) of
                            true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, Out);
                            false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out)
                        end
                    end
                end
            end
        end;
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= []))) of
            true -> R0_1 = maps:get(X, Csym, nil),
            case (R0_1 =:= 0) of
                true -> case (is_list(Stk) andalso Stk =/= []) of
                    true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, Out);
                    false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out)
                end;
                false -> case (not (R0_1 =:= nil orelse R0_1 =:= [])) of
                    true -> case (is_list(Stk) andalso Stk =/= []) of
                        true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, al_cons(R0_1, Out));
                        false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, al_cons(R0_1, Out))
                    end;
                    false -> S_1 = al_str(X),
                    Up_1 = xa_str_has_upper_p(S_1, 0, al_len(S_1)),
                    Low_1 = case al_truthy(Up_1) of
                        true -> string:lowercase(S_1);
                        false -> S_1
                    end,
                    Hit_1 = case al_truthy(Up_1) of
                        true -> xa_sb_has_p(Low_1, Cmap);
                        false -> nil
                    end,
                    O1_2 = case al_truthy(Hit_1) of
                        true -> al_cons(Low_1, Out);
                        false -> Out
                    end,
                    C1_1 = al_put(Csym, X, case al_truthy(Hit_1) of
    true -> Low_1;
    false -> 0
end),
                    case (is_list(Stk) andalso Stk =/= []) of
                        true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), C1_1, O1_2);
                        false -> xa_umac_syms_in_next(Forms, Cmap, Dups, C1_1, O1_2)
                    end
                end
            end;
            false -> case (is_tuple(X) andalso element(1, X) =:= al_vec) of
                true -> S1 = xa_umac_push_vec(X, 0, al_len(X), Stk),
                case (is_list(S1) andalso S1 =/= []) of
                    true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(S1), al_cdr(S1), Csym, Out);
                    false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out)
                end;
                false -> case (is_list(Stk) andalso Stk =/= []) of
                    true -> xa_umac_syms_in_walk(Forms, Cmap, Dups, al_car(Stk), al_cdr(Stk), Csym, Out);
                    false -> xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out)
                end
            end
        end
    end.

%% Advance fused non-candidate symbol scan to the next non-prunable top-level form.
% !unique: Csym: !map
% -spec xa_umac_syms_in_next(any(), any(), any(), map(), any()) -> any().
xa_umac_syms_in_next(Forms, Cmap, Dups, Csym, Out) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Out;
        false ->
            F = al_car(Forms),
            case al_truthy(xa_umac_is_prunable_cand_p(F, Cmap, Dups)) of
                true -> xa_umac_syms_in_next(al_cdr(Forms), Cmap, Dups, Csym, Out);
                false -> xa_umac_syms_in_walk(al_cdr(Forms), Cmap, Dups, F, nil, Csym, Out)
            end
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

