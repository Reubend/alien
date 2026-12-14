% [Alien pure view (erlang) | 247 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_rt_s_form_p/2, xa_air_rt_s_name/1, xa_air_rt_s_binding/2, xa_air_rt_s_slice/2, xa_air_rt_s_mut_slice/2, xa_air_rt_s_params/4, xa_air_rt_s_zero/0, xa_air_rt_s_small_p/1, xa_air_rt_s_fact_add/4, xa_air_rt_s_fact_add_loop/6, xa_air_rt_s_fact_add_all/2, xa_air_rt_s_relax/3, xa_air_rt_s_dists_loop/3, xa_air_rt_s_dists/2, xa_air_rt_s_bound/3, xa_air_rt_s_direct_p/4, xa_air_rt_s_prove/4, xa_air_rt_s_rev/2, xa_air_rt_s_atoms/2, xa_air_rt_s_src_edges/3, xa_air_rt_s_feasible_p/1, xa_air_rt_s_split/5, xa_air_rt_s_elim_pair/3, xa_air_rt_s_elim_ins/3, xa_air_rt_s_digits_p/3, xa_air_rt_s_sar_of_len_p/2, xa_air_rt_s_sar_atoms_for/3, xa_air_rt_s_elim_one/2, xa_air_rt_s_elim_ones/2, xa_air_rt_s_elim_mmio_align/2, xa_air_rt_s_elim/2, xa_air_rt_s_elim_all/2, xa_air_rt_s_shift/4, xa_air_rt_s_max/2, xa_air_rt_s_join_dst/5, xa_air_rt_s_join_src/5, xa_air_rt_s_common/3, xa_air_rt_s_join/2, xa_air_rt_s_join_all/2, xa_air_rt_s_mentions_p/2, xa_air_rt_s_assigned/2, xa_air_rt_s_room_p/3, xa_air_rt_s_room_keys/5, xa_air_rt_s_syms/2, xa_air_rt_s_flow_syms/2, xa_air_rt_s_value_syms/2, xa_air_rt_s_rel_add/3, xa_air_rt_s_rel_any_p/2, xa_air_rt_s_rel_flow/4, xa_air_rt_s_rel_binds/3, xa_air_rt_s_rel_pass/3, xa_air_rt_s_rel_fix/2, xa_air_rt_s_relevant/2, xa_air_rt_s_slice_syms/2, xa_air_rt_s_rel_map/2, xa_air_rt_s_rel_p/2, xa_air_rt_s_small_lit/1, xa_air_rt_s_const_form/2, xa_air_rt_s_small_lit_env/2, xa_air_rt_s_sar_atom/2, xa_air_rt_s_lin_atom/2, xa_air_rt_s_lin_peel/3, xa_air_rt_s_lin_sum/4, xa_air_rt_s_lin/3, xa_air_rt_s_fact_lin/4, xa_air_rt_s_rel_lin/3, xa_air_rt_s_nonneg_p/2, xa_air_rt_s_cmp_facts/6, xa_air_rt_s_cmp_facts_lin/6, xa_air_rt_s_cond_facts/4, xa_air_rt_s_conj_facts/4, xa_air_rt_s_assign_if/4, xa_air_rt_s_upper/3, xa_air_rt_s_mask_upper/3, xa_air_rt_s_upper_atom/3, xa_air_rt_s_upper_merge/3, xa_air_rt_s_upper_loop/4, xa_air_rt_s_unsigned_upper/3, xa_air_rt_s_pow2_shift/1, xa_air_rt_s_scale_expr/2, xa_air_rt_s_sar_margin/4, xa_air_rt_s_sar_bounds_loop/7, xa_air_rt_s_sar_add_bounds/3, xa_air_rt_s_sar_bounds/3, xa_air_rt_s_disp_safe_p/3, xa_air_rt_s_scaled_inbounds_p/5, xa_air_rt_s_assign/4, xa_air_rt_s_assign_lin/3, xa_air_rt_s_check_mode/5, xa_air_rt_s_small_top_p/3, xa_air_rt_s_provable/3, xa_air_rt_s_cands_ys/6, xa_air_rt_s_loop_cands/4, xa_air_rt_s_brk_elim/4, xa_air_rt_s_expr/4, xa_air_rt_s_bool_args/5, xa_air_rt_s_expr_type/3, xa_air_rt_s_unop_p/1, xa_air_rt_s_binop_p/1, xa_air_rt_s_binop_target/1, xa_air_rt_s_shift_p/1, xa_air_rt_s_shift_expr/3, xa_air_rt_s_if_value/3, xa_air_rt_s_eq_root/8, xa_air_rt_s_split_base_off/5, xa_air_rt_s_mem_sym/1, xa_air_rt_s_vmax/1, xa_air_rt_s_val_atom_in_range_p/4, xa_air_rt_s_val_range_loop/3, xa_air_rt_s_val_in_range_p/5, xa_air_rt_s_emit_elided_load/7, xa_air_rt_s_emit_elided_store/9, xa_air_rt_s_add_mmio_align/4, xa_air_rt_s_mmio_aligned_p/4, xa_air_rt_s_read_span/2, xa_air_rt_s_after_access/6, xa_air_rt_s_after_read_loop/4, xa_air_rt_s_after_read/4, xa_air_rt_s_bindings/5, xa_air_rt_s_let_bindings/8, xa_air_rt_s_sym_names/2, xa_air_rt_s_stmts/6, xa_air_rt_s_scope/4, xa_air_rt_s_arm/4, xa_air_rt_s_while_fix/6, xa_air_rt_s_atomic_form/3, xa_air_rt_s_mmio_form/4, xa_air_rt_s_stmt/4, xa_air_rt_s_i64_lit_p/1, xa_air_rt_s_bl_atom_p/2, xa_air_rt_s_bl_term_p/2, xa_air_rt_s_bl_cond_loop/3, xa_air_rt_s_bl_cond_p/2, xa_air_rt_s_neg_cmp/1, xa_air_rt_s_bl_bits/4, xa_air_rt_s_bl_fold/3, xa_air_rt_s_bl_bits_args/5, xa_air_rt_s_bl_if/5, xa_air_rt_s_bl_ret_pair/2, xa_air_rt_s_proven_p/3, xa_air_rt_s_fold_and/3, xa_air_rt_s_fold_and_loop/4, xa_air_rt_s_guard_count/2, xa_air_rt_s_loop_lens/4, xa_air_rt_s_nonneg_lens/2, xa_air_rt_s_lens_test/1, xa_air_rt_s_inv_atom_p/2, xa_air_rt_s_inv_p/2, xa_air_rt_s_inv_term/4, xa_air_rt_s_inv_args/5, xa_air_rt_s_hoist_while/3, xa_air_rt_s_split_last/2, xa_air_rt_s_while/4, xa_air_rt_s_lookup_struct/2, xa_air_rt_s_lookup_field/3, xa_air_rt_s_field_width/1, xa_air_rt_s_align_up/2, xa_air_rt_s_parse_fields/5, xa_air_rt_s_parse_struct/2, xa_air_rt_s_pfx_p/2, xa_air_rt_s_mod_fn_name/1, xa_air_rt_s_param_kinds/3, xa_air_rt_s_call_args/6, xa_air_rt_s_parse_def_attrs/1, xa_air_rt_s_check_def_attrs/2, xa_air_rt_s_expand_call_leaf/4, xa_air_rt_s_io_op_p/1, xa_air_rt_s_push_inits/2, xa_air_rt_s_collect_deps/3, xa_air_rt_s_sync_callee_p/2, xa_air_rt_s_dag_dfs/3, xa_air_rt_s_push_visits/2, xa_air_rt_s_check_dag/3, xa_air_rt_s_scan_mod/6, xa_air_rt_s_expand_in/4, xa_air_rt_s_expand/1, xa_air_rt_s_expand_defs/5, xa_air_rt_s_expand_mod/1, xa_air_rt_s_fold_cond/3, xa_air_rt_s_fold_or_loop/4, xa_air_rt_s_emit_if_fused/4, xa_air_rt_s_has_continue_p/1, xa_air_rt_s_sym_eq_p/3, xa_air_rt_s_try_invert_versioned/6, xa_air_rt_s_emit_versioned/6, xa_air_rt_s_isa_expr_p/1, xa_air_rt_s_isa_stmt_p/1, xa_air_rt_s_isa_mv_p/1, xa_air_rt_s_expand_isa_expr/3, xa_air_rt_s_expand_isa_stmt/3, xa_air_rt_s_expand_let_mv/4]).

%% Returns true if form x is a proper list of exact length n.
xa_air_rt_s_form_p(X, N) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            case al_truthy(xa_air_proper_list_p(X)) of true -> (xa_list_len(X) =:= N); false -> nil end;
        false -> nil
    end.

%% Validates a typed Alien-S identifier symbol, rejecting empty, nil/t, and reserved xa-s- names.
xa_air_rt_s_name(X) ->
    case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
        true ->
            S = al_str(X),
            case (al_len(S) =:= 0) of
                true -> error("Alien-S: empty identifier");
                false -> case ((al_len(S) >= 5) andalso (al_sub(S, 0, 5) =:= "xa-s-")) of
                    true -> error("Alien-S: names beginning with xa-s- are reserved");
                    false -> S
                end
            end;
        false -> error("Alien-S: expected an identifier")
    end.

%% Looks up an identifier in the typed Alien-S lexical environment or fails on unbound names.
xa_air_rt_s_binding(X, Env) ->
    Nm = xa_air_rt_s_name(X),
    Entry = xa_sb_get(Nm, Env),
    case (Entry =:= nil orelse Entry =:= []) of
        true -> error(("Alien-S: unbound name " ++ Nm));
        false -> al_cdr(Entry)
    end.

%% Resolves a borrowed byte-slice parameter binding, rejecting scalar i64 locals.
xa_air_rt_s_slice(X, Env) ->
    B = xa_air_rt_s_binding(X, Env),
    case (is_list(B) andalso B =/= []) of
        true -> B;
        false -> error("Alien-S: expected a (slice u8) parameter")
    end.

%% Resolve a writable (slice u8 mut) parameter binding, rejecting read-only slices and scalars.
xa_air_rt_s_mut_slice(X, Env) ->
    B = xa_air_rt_s_binding(X, Env),
    case ((is_list(B) andalso B =/= []) andalso al_truthy(al_nth(2, B))) of
        true -> B;
        false -> error("Alien-S: put! requires a (slice u8 mut) parameter")
    end.

%% Parses typed Alien-S parameters into the lexical env, flattened 64-bit ABI params, and hoisted ptr binds.
xa_air_rt_s_params(Ps, Env, AbiRev, PtrRev) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> [Env, lists:reverse(AbiRev), lists:reverse(PtrRev)];
        false ->
            P = al_car(Ps),
            Valid = case al_truthy(xa_air_rt_s_form_p(P, 2)) of
                true -> true;
                false -> error("Alien-S: expected (name type) parameter")
            end,
            Nm = xa_air_rt_s_name(al_car(P)),
            Ty = al_nth(1, P),
            case (not al_null(xa_sb_get(Nm, Env))) of
                true -> error(("Alien-S: duplicate parameter " ++ Nm));
                false -> case (Ty =:= i64) of
                    true -> xa_air_rt_s_params(al_cdr(Ps), xa_sb_put(Nm, i64, Env), al_cons(P, AbiRev), PtrRev);
                    false -> case ((Ty =:= [slice, u8]) orelse (Ty =:= [slice, u8, mut])) of
                        true -> Base = al_sym(("xa-s-base-" ++ Nm)),
                        Len = al_sym(("xa-s-len-" ++ Nm)),
                        Ptr = al_sym(("xa-s-ptr-" ++ Nm)),
                        Mut = (Ty =:= [slice, u8, mut]),
                        xa_air_rt_s_params(
                            al_cdr(Ps),
                            xa_sb_put(Nm, [Ptr, Len, Mut, Base], Env),
                            [[Len, i64] | al_cons([Base, i64], AbiRev)],
                            al_cons([Ptr, ptr, ['i64->ptr', Base]], PtrRev)
                        );
                        false -> error("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
                    end
                end
            end
    end.

%% Atom naming the constant zero in bounds facts.
xa_air_rt_s_zero() ->
    "xa-s-zero".

%% Returns true if k is an integer with |k| < 2^31, the only constants bounds facts carry.
xa_air_rt_s_small_p(K) ->
    (is_number(K) andalso (not is_float(K)) andalso (K >= -2147483648) andalso (K =< 2147483647)).

%% Records the tightest fact per pair. Bounds relative to zero may describe the entire signed range.
xa_air_rt_s_fact_add(Fs, A, B, C) ->
    case (not (al_truthy(xa_air_rt_s_small_p(C)) orelse
        (((A =:= xa_air_rt_s_zero()) orelse (B =:= xa_air_rt_s_zero())) andalso
            (C >= -9223372036854775808) andalso
            (C =< 9223372036854775808)))) of
        true -> Fs;
        false -> case ((A =:= B) andalso (C >= 0)) of
            true -> Fs;
            false -> xa_air_rt_s_fact_add_loop(Fs, Fs, A, B, C, nil)
        end
    end.

%% Scans for an existing (a b c') fact: keeps fs when c' <= c, replaces it when c is tighter, else prepends.
xa_air_rt_s_fact_add_loop(Fs, Xs, A, B, C, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons([A, B, C], Fs);
        false -> case ((al_nth(0, al_car(Xs)) =:= A) andalso (al_nth(1, al_car(Xs)) =:= B)) of
            true -> case (al_nth(2, al_car(Xs)) =< C) of
                true -> Fs;
                false -> xa_rev_prepend(Acc, al_cons([A, B, C], al_cdr(Xs)))
            end;
            false -> xa_air_rt_s_fact_add_loop(Fs, al_cdr(Xs), A, B, C, al_cons(al_car(Xs), Acc))
        end
    end.

%% Records every fact of xs into fs.
xa_air_rt_s_fact_add_all(Fs, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Fs;
        false ->
            xa_air_rt_s_fact_add_all(
                xa_air_rt_s_fact_add(Fs, al_nth(0, al_car(Xs)), al_nth(1, al_car(Xs)), al_nth(2, al_car(Xs))),
                al_cdr(Xs)
            )
    end.

%% One Bellman-Ford pass: each fact (a b c) relaxes edge b -> a with weight c; returns (changed . dist).
xa_air_rt_s_relax(Cs, Dist, Changed) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> al_cons(Changed, Dist);
        false ->
            C = al_car(Cs),
            Db = xa_sb_get_val(al_nth(1, C), Dist),
            case (Db =:= nil orelse Db =:= []) of
                true -> xa_air_rt_s_relax(al_cdr(Cs), Dist, Changed);
                false ->
                    Nd = (Db + al_nth(2, C)),
                    Da = xa_sb_get_val(al_nth(0, C), Dist),
                    case ((Da =:= nil orelse Da =:= []) orelse (Nd < Da)) of
                        true -> xa_air_rt_s_relax(al_cdr(Cs), xa_sb_put(al_nth(0, C), Nd, Dist), true);
                        false -> xa_air_rt_s_relax(al_cdr(Cs), Dist, Changed)
                    end
            end
    end.

%% Repeats relaxation passes until stable; returns nil if a pass still changes after the bound (contradictory facts).
xa_air_rt_s_dists_loop(Fs, Dist, Rounds) ->
    R = xa_air_rt_s_relax(Fs, Dist, nil),
    case al_null(al_car(R)) of
        true -> al_cdr(R);
        false -> case (Rounds =< 0) of
            true -> nil;
            false -> xa_air_rt_s_dists_loop(Fs, al_cdr(R), al_wrap((Rounds - 1)))
        end
    end.

%% Maps each atom x reachable from src to the tightest c with x - src <= c, or nil when the facts contradict.
xa_air_rt_s_dists(Fs, Src) ->
    xa_air_rt_s_dists_loop(Fs, xa_sb_put(Src, 0, #{}), xa_list_len(Fs)).

%% Returns the tightest derivable c with a - b <= c, or nil when unbounded or contradictory.
xa_air_rt_s_bound(Fs, A, B) ->
    case (A =:= B) of
        true -> 0;
        false ->
            D = xa_air_rt_s_dists(Fs, B),
            case (D =:= nil orelse D =:= []) of
                true -> nil;
                false -> xa_sb_get_val(A, D)
            end
    end.

%% Returns true if fs holds a direct fact (a b c') with c' <= c (the common one-step case, no path search).
xa_air_rt_s_direct_p(Fs, A, B, C) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case ((al_nth(0, al_car(Fs)) =:= A) andalso
            (al_nth(1, al_car(Fs)) =:= B) andalso
            (al_nth(2, al_car(Fs)) =< C)) of
            true -> true;
            false -> xa_air_rt_s_direct_p(al_cdr(Fs), A, B, C)
        end
    end.

%% Returns true if a - b <= c follows from fs.
xa_air_rt_s_prove(Fs, A, B, C) ->
    case al_truthy(xa_air_rt_s_direct_p(Fs, A, B, C)) of
        true -> true;
        false ->
            K = xa_air_rt_s_bound(Fs, A, B),
            ((not (K =:= nil orelse K =:= [])) andalso (K =< C))
    end.

%% Reverses every fact edge, so distances from x give bounds of x - y instead of y - x.
xa_air_rt_s_rev(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            xa_air_rt_s_rev(
                al_cdr(Fs),
                al_cons([al_nth(1, al_car(Fs)), al_nth(0, al_car(Fs)), al_nth(2, al_car(Fs))], Acc)
            )
    end.

%% Collects the distinct atoms mentioned by fs onto acc.
xa_air_rt_s_atoms(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            A = al_nth(0, al_car(Fs)),
            B = al_nth(1, al_car(Fs)),
            Acc1 = case al_truthy(xa_air_rt_in_list_p(A, Acc)) of
                true -> Acc;
                false -> al_cons(A, Acc)
            end,
            xa_air_rt_s_atoms(
                al_cdr(Fs),
                case al_truthy(xa_air_rt_in_list_p(B, Acc1)) of
                    true -> Acc1;
                    false -> al_cons(B, Acc1)
                end
            )
    end.

%% Adds edge (atom src 0) for every atom, giving one source that reaches the whole fact graph.
xa_air_rt_s_src_edges(Atoms, Src, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> Acc;
        false -> xa_air_rt_s_src_edges(al_cdr(Atoms), Src, al_cons([al_car(Atoms), Src, 0], Acc))
    end.

%% Returns true unless fs is contradictory (a negative cycle, i.e. an unreachable program point).
xa_air_rt_s_feasible_p(Fs) ->
    (not al_null(xa_air_rt_s_dists(xa_air_rt_s_src_edges(xa_air_rt_s_atoms(Fs, nil), "xa-s-src", Fs), "xa-s-src"))).

%% Splits fs around atom x into (ins outs rest): ins are (u x c) facts and outs are (x v c) facts. A self-loop
%% (x x c) (c < 0: contradictory facts, an unreachable point) moves to rest as (zero zero c), keeping the
%% contradiction without mentioning x.
xa_air_rt_s_split(Fs, X, Ins, Outs, Rest) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> [Ins, Outs, Rest];
        false -> case ((al_nth(0, al_car(Fs)) =:= X) andalso (al_nth(1, al_car(Fs)) =:= X)) of
            true -> xa_air_rt_s_split(
                al_cdr(Fs),
                X,
                Ins,
                Outs,
                al_cons([xa_air_rt_s_zero(), xa_air_rt_s_zero(), al_nth(2, al_car(Fs))], Rest)
            );
            false -> case (al_nth(1, al_car(Fs)) =:= X) of
                true -> xa_air_rt_s_split(al_cdr(Fs), X, al_cons(al_car(Fs), Ins), Outs, Rest);
                false -> case (al_nth(0, al_car(Fs)) =:= X) of
                    true -> xa_air_rt_s_split(al_cdr(Fs), X, Ins, al_cons(al_car(Fs), Outs), Rest);
                    false -> xa_air_rt_s_split(al_cdr(Fs), X, Ins, Outs, al_cons(al_car(Fs), Rest))
                end
            end
        end
    end.

%% Combines one (u x c1) fact with every (x v c2) fact into u - v <= c1 + c2.
xa_air_rt_s_elim_pair(In, Outs, Fs) ->
    case (Outs =:= nil orelse Outs =:= []) of
        true -> Fs;
        false ->
            xa_air_rt_s_elim_pair(
                In,
                al_cdr(Outs),
                xa_air_rt_s_fact_add(
                    Fs,
                    al_nth(0, In),
                    al_nth(1, al_car(Outs)),
                    (al_nth(2, In) + al_nth(2, al_car(Outs)))
                )
            )
    end.

%% Combines every (u x c1) fact with every (x v c2) fact.
xa_air_rt_s_elim_ins(Ins, Outs, Fs) ->
    case (Ins =:= nil orelse Ins =:= []) of
        true -> Fs;
        false -> xa_air_rt_s_elim_ins(al_cdr(Ins), Outs, xa_air_rt_s_elim_pair(al_car(Ins), Outs, Fs))
    end.

%% True when string s[i..end-1] consists of one or more ASCII digits.
xa_air_rt_s_digits_p(S, I, End) ->
    case (I >= End) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xa_air_rt_s_digits_p(S, al_wrap((I + 1)), End);
                false -> nil
            end
    end.

%% True when atom a is a derived `xa-s-sar-<k>-<len-nm>` atom for slice length atom `len-nm`.
xa_air_rt_s_sar_of_len_p(A, LenNm) ->
    Slen = (1 + al_len(LenNm)),
    Alen = al_len(A),
    case (Alen > (9 + Slen)) of
        true ->
            case (al_sub(A, 0, 9) =:= "xa-s-sar-") of
                true ->
                    case (al_sub(A, (Alen - Slen), Alen) =:= ("-" ++ LenNm)) of
                        true ->
                            xa_air_rt_s_digits_p(A, 9, (Alen - Slen));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Collects all derived `xa-s-sar-<k>-<len-nm>` atoms present in `atoms`.
xa_air_rt_s_sar_atoms_for(Atoms, LenNm, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> Acc;
        false ->
            A = al_car(Atoms),
            xa_air_rt_s_sar_atoms_for(
                al_cdr(Atoms),
                LenNm,
                case al_truthy(xa_air_rt_s_sar_of_len_p(A, LenNm)) of
                    true -> al_cons(A, Acc);
                    false -> Acc
                end
            )
    end.

%% Forgets a single atom x while keeping every implied fact between other atoms (Fourier-Motzkin elimination).
xa_air_rt_s_elim_one(Fs, X) ->
    Sp = xa_air_rt_s_split(Fs, X, nil, nil, nil),
    xa_air_rt_s_elim_ins(al_nth(0, Sp), al_nth(1, Sp), al_nth(2, Sp)).

%% Eliminates each atom in xs using single-atom Fourier-Motzkin elimination.
xa_air_rt_s_elim_ones(Fs, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Fs;
        false -> xa_air_rt_s_elim_ones(xa_air_rt_s_elim_one(Fs, al_car(Xs)), al_cdr(Xs))
    end.

%% Forgets derived MMIO base-alignment atoms (`xa-s-al4-<len-nm>`, `xa-s-al8-<len-nm>`) for slice length `len-nm`.
xa_air_rt_s_elim_mmio_align(Fs, LenNm) ->
    xa_air_rt_s_elim_ones(Fs, [("xa-s-al4-" ++ LenNm), ("xa-s-al8-" ++ LenNm)]).

%% Forgets atom x (and any derived `xa-s-sar-*-<x>` and MMIO-alignment atoms when x is a slice length), keeping implied facts.
xa_air_rt_s_elim(Fs, X) ->
    Fs1 = xa_air_rt_s_elim_one(Fs, X),
    case ((al_len(X) >= 9) andalso (al_sub(X, 0, 9) =:= "xa-s-len-")) of
        true ->
            xa_air_rt_s_elim_mmio_align(
                xa_air_rt_s_elim_ones(Fs1, xa_air_rt_s_sar_atoms_for(xa_air_rt_s_atoms(Fs1, nil), X, nil)),
                X
            );
        false -> Fs1
    end.

%% Eliminates every atom named in xs.
xa_air_rt_s_elim_all(Fs, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Fs;
        false -> xa_air_rt_s_elim_all(xa_air_rt_s_elim(Fs, al_car(Xs)), al_cdr(Xs))
    end.

%% Rewrites facts for x := x + k: (x b c) becomes (x b c+k) and (a x c) becomes (a x c-k); a self-loop
%% (x x c) is unchanged by the shift.
xa_air_rt_s_shift(Fs, X, K, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            A = al_nth(0, F),
            B = al_nth(1, F),
            C = al_nth(2, F),
            xa_air_rt_s_shift(
                al_cdr(Fs),
                X,
                K,
                case ((A =:= X) andalso (B =:= X)) of
                    true -> xa_air_rt_s_fact_add(Acc, A, B, C);
                    false -> case (A =:= X) of
                        true -> xa_air_rt_s_fact_add(Acc, A, B, (C + K));
                        false -> case (B =:= X) of
                            true -> xa_air_rt_s_fact_add(Acc, A, B, (C - K));
                            false -> xa_air_rt_s_fact_add(Acc, A, B, C)
                        end
                    end
                end
            )
    end.

%% Returns the larger of two bounds.
xa_air_rt_s_max(A, B) ->
    case (A > B) of
        true -> A;
        false -> B
    end.

%% Adds the join of both paths' bounds of each a - src (a in atoms) to acc.
xa_air_rt_s_join_dst(Atoms, Src, D1, D2, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> Acc;
        false ->
            A = al_car(Atoms),
            E1 = case ((D1 =:= nil orelse D1 =:= []) orelse (A =:= Src)) of
                true -> nil;
                false -> xa_sb_get_val(A, D1)
            end,
            E2 = case ((D2 =:= nil orelse D2 =:= []) orelse (A =:= Src)) of
                true -> nil;
                false -> xa_sb_get_val(A, D2)
            end,
            xa_air_rt_s_join_dst(
                al_cdr(Atoms),
                Src,
                D1,
                D2,
                case ((E1 =:= nil orelse E1 =:= []) orelse (E2 =:= nil orelse E2 =:= [])) of
                    true -> Acc;
                    false -> xa_air_rt_s_fact_add(Acc, A, Src, xa_air_rt_s_max(E1, E2))
                end
            )
    end.

%% Adds joined bounds for every source atom in srcs.
xa_air_rt_s_join_src(Srcs, Atoms, F1, F2, Acc) ->
    case (Srcs =:= nil orelse Srcs =:= []) of
        true -> Acc;
        false ->
            B = al_car(Srcs),
            xa_air_rt_s_join_src(
                al_cdr(Srcs),
                Atoms,
                F1,
                F2,
                xa_air_rt_s_join_dst(Atoms, B, xa_air_rt_s_dists(F1, B), xa_air_rt_s_dists(F2, B), Acc)
            )
    end.

%% Keeps the atoms of xs that also occur in ys.
xa_air_rt_s_common(Xs, Ys, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_air_rt_in_list_p(al_car(Xs), Ys)) of
            true -> xa_air_rt_s_common(al_cdr(Xs), Ys, al_cons(al_car(Xs), Acc));
            false -> xa_air_rt_s_common(al_cdr(Xs), Ys, Acc)
        end
    end.

%% Facts holding after either of two paths: every bound derivable on both, at the weaker constant
%% (only atoms mentioned on both paths can be bounded on both; a contradictory path contributes nothing).
xa_air_rt_s_join(F1, F2) ->
    case (F1 =:= F2) of
        true -> F1;
        false -> case (not al_truthy(xa_air_rt_s_feasible_p(F1))) of
            true -> F2;
            false -> case (not al_truthy(xa_air_rt_s_feasible_p(F2))) of
                true -> F1;
                false -> Atoms = xa_air_rt_s_common(xa_air_rt_s_atoms(F1, nil), xa_air_rt_s_atoms(F2, nil), nil),
                xa_air_rt_s_join_src(Atoms, Atoms, F1, F2, nil)
            end
        end
    end.

%% Joins a list of break-point fact sets into fs.
xa_air_rt_s_join_all(Fss, Fs) ->
    case (Fss =:= nil orelse Fss =:= []) of
        true -> Fs;
        false -> xa_air_rt_s_join_all(al_cdr(Fss), xa_air_rt_s_join(al_car(Fss), Fs))
    end.

%% Returns true if the source expression x mentions any symbol in names.
xa_air_rt_s_mentions_p(Stk, Names) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false -> case is_atom(al_car(Stk)) of
            true -> case al_truthy(xa_air_rt_in_list_p(al_car(Stk), Names)) of
                true -> true;
                false -> xa_air_rt_s_mentions_p(al_cdr(Stk), Names)
            end;
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_air_rt_s_mentions_p([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Names);
                false -> xa_air_rt_s_mentions_p(al_cdr(Stk), Names)
            end
        end
    end.

%% Collects the names assigned by set! anywhere in a statement worklist (conservatively ignoring shadowing).
xa_air_rt_s_assigned(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_rt_s_assigned(al_cdr(Stk), Acc);
            false -> case ((al_car(al_car(Stk)) =:= 'set!') andalso
                al_pairp(al_cdr(al_car(Stk))) andalso
                is_atom(al_nth(1, al_car(Stk)))) of
                true -> Nm = al_str(al_nth(1, al_car(Stk))),
                xa_air_rt_s_assigned(
                    al_cdr(Stk),
                    case al_truthy(xa_air_rt_in_list_p(Nm, Acc)) of
                        true -> Acc;
                        false -> al_cons(Nm, Acc)
                    end
                );
                false -> xa_air_rt_s_assigned([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc)
            end
        end
    end.

%% Returns true if atom p plus constant k stays in i64 range: some fact bounds p away from the end k moves toward.
%% Against zero the bound itself must leave room (k > 0: p <= e needs e <= INT64_MAX - k; k < 0: p >= -e needs
%% e <= 2^63 + k); against another atom y (itself in i64 range) it must keep a margin of |k|.
xa_air_rt_s_room_p(Fs, P, K) ->
    case ((P =:= xa_air_rt_s_zero()) orelse (K == 0)) of
        true -> true;
        false -> case ((al_len(P) >= 9) andalso
            (al_sub(P, 0, 9) =:= "xa-s-sar-") andalso
            al_truthy(xa_air_rt_s_small_p(K))) of
            true -> true;
            false -> case (K > 0) of
                true -> xa_air_rt_s_room_keys(
                    xa_air_rt_s_atoms(Fs, nil),
                    xa_air_rt_s_dists(xa_air_rt_s_rev(Fs, nil), P),
                    P,
                    (0 - K),
                    (9223372036854775807 - K)
                );
                false -> xa_air_rt_s_room_keys(
                    xa_air_rt_s_atoms(Fs, nil),
                    xa_air_rt_s_dists(Fs, P),
                    P,
                    K,
                    (9223372036854775808 + K)
                )
            end
        end
    end.

%% Scans atoms ks for zero bounded by at most zcap in distance map d, or another non-p atom bounded by at most lim.
xa_air_rt_s_room_keys(Ks, D, P, Lim, Zcap) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (D =:= nil orelse D =:= [])) of
        true -> nil;
        false ->
            E = case (al_car(Ks) =:= P) of
                true -> nil;
                false -> xa_sb_get_val(al_car(Ks), D)
            end,
            case (E =:= nil orelse E =:= []) of
                true -> xa_air_rt_s_room_keys(al_cdr(Ks), D, P, Lim, Zcap);
                false -> case (al_car(Ks) =:= xa_air_rt_s_zero()) of
                    true -> case (E =< Zcap) of
                        true -> true;
                        false -> xa_air_rt_s_room_keys(al_cdr(Ks), D, P, Lim, Zcap)
                    end;
                    false -> case (E =< Lim) of
                        true -> true;
                        false -> xa_air_rt_s_room_keys(al_cdr(Ks), D, P, Lim, Zcap)
                    end
                end
            end
    end.

%% Collects the symbols occurring anywhere in the forms of worklist stk onto acc.
xa_air_rt_s_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Stk)) of
            true -> xa_air_rt_s_syms(
                al_cdr(Stk),
                case (al_null(al_car(Stk)) orelse al_truthy(xa_air_rt_in_list_p(al_car(Stk), Acc))) of
                    true -> Acc;
                    false -> al_cons(al_car(Stk), Acc)
                end
            );
            false -> case al_pairp(al_car(Stk)) of
                true -> xa_air_rt_s_syms([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc);
                false -> xa_air_rt_s_syms(al_cdr(Stk), Acc)
            end
        end
    end.

%% Collects the symbols of the forms in stk that can carry an index-relevant value onto acc: subforms headed by
%% slice/field loads yield loaded data, so neither their slice nor their index symbols count.
xa_air_rt_s_flow_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false -> case is_atom(al_car(Stk)) of
            true -> xa_air_rt_s_flow_syms(
                al_cdr(Stk),
                case (al_null(al_car(Stk)) orelse al_truthy(xa_air_rt_in_list_p(al_car(Stk), Acc))) of
                    true -> Acc;
                    false -> al_cons(al_car(Stk), Acc)
                end
            );
            false -> case (al_pairp(al_car(Stk)) andalso
                al_truthy(xa_air_rt_in_list_p(
                    al_car(al_car(Stk)),
                    [at, 'at-unchecked', 'load-u16', 'load-u32', 'load-u64', 'field-get']
                ))) of
                true -> xa_air_rt_s_flow_syms(al_cdr(Stk), Acc);
                false -> case al_pairp(al_car(Stk)) of
                    true -> xa_air_rt_s_flow_syms([al_car(al_car(Stk)) | al_cons(al_cdr(al_car(Stk)), al_cdr(Stk))], Acc);
                    false -> xa_air_rt_s_flow_syms(al_cdr(Stk), Acc)
                end
            end
        end
    end.

%% Collects locals and slice lengths that can affect an index through a linear alias or a bounded ALU op.
xa_air_rt_s_value_syms(Stk, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Acc;
        false ->
            X = al_car(Stk),
            case is_atom(X) of
                true -> xa_air_rt_s_value_syms(
                    al_cdr(Stk),
                    case ((X =:= nil orelse X =:= []) orelse al_truthy(xa_air_rt_in_list_p(X, Acc))) of
                        true -> Acc;
                        false -> al_cons(X, Acc)
                    end
                );
                false -> case (al_truthy(xa_air_rt_s_form_p(X, 2)) andalso (al_car(X) =:= len)) of
                    true -> xa_air_rt_s_value_syms(al_cons(al_nth(1, X), al_cdr(Stk)), Acc);
                    false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso
                        al_truthy(xa_air_rt_in_list_p(al_car(X), ['+', '-', '*', 'bit-and', shr, shl, sar]))) of
                        true -> xa_air_rt_s_value_syms([al_nth(1, X) | al_cons(al_nth(2, X), al_cdr(Stk))], Acc);
                        false -> case (al_truthy(xa_air_rt_s_form_p(X, 4)) andalso (al_car(X) =:= 'if')) of
                            true -> xa_air_rt_s_value_syms([al_nth(2, X) | al_cons(al_nth(3, X), al_cdr(Stk))], Acc);
                            false -> xa_air_rt_s_value_syms(al_cdr(Stk), Acc)
                        end
                    end
                end
            end
    end.

%% Adds the symbols of xs missing from rel; returns (changed . rel).
xa_air_rt_s_rel_add(Xs, Rel, Changed) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Changed, Rel);
        false -> case al_truthy(xa_air_rt_in_list_p(al_car(Xs), Rel)) of
            true -> xa_air_rt_s_rel_add(al_cdr(Xs), Rel, Changed);
            false -> xa_air_rt_s_rel_add(al_cdr(Xs), al_cons(al_car(Xs), Rel), true)
        end
    end.

%% Returns true if any symbol of xs is in rel.
xa_air_rt_s_rel_any_p(Xs, Rel) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_rt_in_list_p(al_car(Xs), Rel)) of
            true -> true;
            false -> xa_air_rt_s_rel_any_p(al_cdr(Xs), Rel)
        end
    end.

%% Relevance flows both ways across one assignment or binding of name x to e: a relevant x makes the symbols
%% e may alias relevant, and a relevant one of them makes x relevant (x may alias it). Returns (changed . rel).
xa_air_rt_s_rel_flow(X, E, Rel, Changed) ->
    Xs = xa_air_rt_s_value_syms([E], nil),
    case al_truthy(xa_air_rt_in_list_p(X, Rel)) of
        true -> xa_air_rt_s_rel_add(Xs, Rel, Changed);
        false -> case al_truthy(xa_air_rt_s_rel_any_p(Xs, Rel)) of
            true -> xa_air_rt_s_rel_add([X], Rel, Changed);
            false -> al_cons(Changed, Rel)
        end
    end.

%% Applies the relevance flow rule to every (name i64 init) binding of a let/let* list.
xa_air_rt_s_rel_binds(Bs, Rel, Changed) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> al_cons(Changed, Rel);
        false -> case (al_truthy(xa_air_rt_s_form_p(al_car(Bs), 3)) andalso is_atom(al_car(al_car(Bs)))) of
            true -> R = xa_air_rt_s_rel_flow(al_car(al_car(Bs)), al_nth(2, al_car(Bs)), Rel, Changed),
            xa_air_rt_s_rel_binds(al_cdr(Bs), al_cdr(R), al_car(R));
            false -> xa_air_rt_s_rel_binds(al_cdr(Bs), Rel, Changed)
        end
    end.

%% Returns `(list v)` if `while` form `f` has a constant-bound `(while (<|<= v HI) ... (set! v (+ v STEP)))` shape.
% local
xa_air_rt_s_const_loop_var(F) ->
    C = al_nth(1, F),
    Body = al_cdr(al_cdr(F)),
    case (al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        ((al_car(C) =:= '<') orelse (al_car(C) =:= '<=')) andalso
        is_atom(al_nth(1, C)) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body)) andalso
        al_truthy(begin
            Hi = al_nth(2, C),
            ((is_number(Hi) andalso (not is_float(Hi))) orelse
                ((is_list(Hi) andalso Hi =/= []) andalso
                    ((al_car(Hi) =:= sizeof) orelse (al_car(Hi) =:= offsetof))))
        end)) of
        true ->
            V = al_nth(1, C),
            Last = al_cdr(xa_air_rt_s_split_last(Body, nil)),
            case (al_truthy(xa_air_rt_s_form_p(Last, 3)) andalso
                (al_car(Last) =:= 'set!') andalso
                (al_nth(1, Last) =:= V) andalso
                al_truthy(xa_air_rt_s_form_p(al_nth(2, Last), 3)) andalso
                (al_car(al_nth(2, Last)) =:= '+') andalso
                (al_nth(1, al_nth(2, Last)) =:= V) andalso
                is_number(al_nth(2, al_nth(2, Last))) andalso
                (not is_float(al_nth(2, al_nth(2, Last)))) andalso
                (al_nth(2, al_nth(2, Last)) >= 1)) of
                true -> [V];
                false -> nil
            end;
        false -> nil
    end.

%% One relevance pass over a worklist of source forms: index operands of slice/field loads and stores are relevant;
%% relevance flows both ways across assignments and bindings and to every symbol of a comparison that mentions a
%% relevant one, plus counters of constant-bound loops eligible for unrolling. Returns (changed . rel).
xa_air_rt_s_rel_pass(Stk, Rel, Changed) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Changed, Rel);
        false ->
            F = al_car(Stk),
            case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xa_air_proper_list_p(F)))) of
                true -> xa_air_rt_s_rel_pass(al_cdr(Stk), Rel, Changed);
                false ->
                    Op = al_car(F),
                    N = xa_list_len(F),
                    R = case (al_truthy(xa_air_rt_in_list_p(
                            Op,
                            [
                                at,
                                'load-u16',
                                'load-u32',
                                'load-u64',
                                'put!',
                                'put-u16!',
                                'put-u32!',
                                'put-u64!',
                                'mmio-load-u8',
                                'mmio-load-u16',
                                'mmio-load-u32',
                                'mmio-load-u64',
                                'mmio-put-u8!',
                                'mmio-put-u16!',
                                'mmio-put-u32!',
                                'mmio-put-u64!',
                                'atomic-load-acq-u64',
                                'atomic-store-rel-u64!',
                                'atomic-cas-u64!',
                                'atomic-xadd-u64!'
                            ]
                        )) andalso
                        (N >= 3)) of
                        true -> xa_air_rt_s_rel_add(xa_air_rt_s_syms([al_nth(2, F)], nil), Rel, Changed);
                        false -> case (((Op =:= 'field-get') orelse (Op =:= 'field-put!')) andalso (N >= 5)) of
                            true -> xa_air_rt_s_rel_add(xa_air_rt_s_syms([al_nth(4, F)], nil), Rel, Changed);
                            false -> case ((Op =:= 'set!') andalso (N =:= 3) andalso is_atom(al_nth(1, F))) of
                                true -> xa_air_rt_s_rel_flow(al_nth(1, F), al_nth(2, F), Rel, Changed);
                                false -> case (((Op =:= 'let') orelse (Op =:= 'let*')) andalso (N >= 2)) of
                                    true -> xa_air_rt_s_rel_binds(al_nth(1, F), Rel, Changed);
                                    false -> case ((Op =:= while) andalso (N >= 3)) of
                                        true -> Cv = xa_air_rt_s_const_loop_var(F),
                                        case (Cv =:= nil orelse Cv =:= []) of
                                            true -> al_cons(Changed, Rel);
                                            false -> xa_air_rt_s_rel_add(Cv, Rel, Changed)
                                        end;
                                        false -> case ((N =:= 3) andalso
                                            al_truthy(xa_air_rt_in_list_p(Op, ['<', '<=', '>', '>=', '=', '!=', 'u<', 'u<=', 'u>', 'u>=']))) of
                                            true -> Xs = xa_air_rt_s_flow_syms(al_cdr(F), nil),
                                            case al_truthy(xa_air_rt_s_rel_any_p(Xs, Rel)) of
                                                true -> xa_air_rt_s_rel_add(Xs, Rel, Changed);
                                                false -> al_cons(Changed, Rel)
                                            end;
                                            false -> al_cons(Changed, Rel)
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    xa_air_rt_s_rel_pass(
                        xa_append_fast(
                            case (is_list(Op) andalso Op =/= []) of
                                true -> F;
                                false -> al_cdr(F)
                            end,
                            al_cdr(Stk)
                        ),
                        al_cdr(R),
                        al_car(R)
                    )
            end
    end.

%% Repeats relevance passes over the body until no symbol is added.
xa_air_rt_s_rel_fix(Body, Rel) ->
    R = xa_air_rt_s_rel_pass(Body, Rel, nil),
    case al_truthy(al_car(R)) of
        true -> xa_air_rt_s_rel_fix(Body, al_cdr(R));
        false -> al_cdr(R)
    end.

%% Map of locals that can matter to a bounds proof (by name, flow-insensitively), seeded with the slice
%% parameter names so locals tied to a length count; facts about other locals are never recorded, which keeps
%% the fact graph small and only ever loses precision.
xa_air_rt_s_relevant(Body, Seeds) ->
    xa_air_rt_s_rel_map(xa_air_rt_s_rel_fix(Body, Seeds), #{}).

%% Symbols of the slice parameters in a typed parameter list (the relevance seeds).
xa_air_rt_s_slice_syms(Ps, Acc) ->
    case (not (is_list(Ps) andalso Ps =/= [])) of
        true -> Acc;
        false -> case (al_truthy(xa_air_rt_s_form_p(al_car(Ps), 2)) andalso
            al_pairp(al_nth(1, al_car(Ps))) andalso
            is_atom(al_car(al_car(Ps)))) of
            true -> xa_air_rt_s_slice_syms(al_cdr(Ps), al_cons(al_car(al_car(Ps)), Acc));
            false -> xa_air_rt_s_slice_syms(al_cdr(Ps), Acc)
        end
    end.

%% Converts a symbol list into a name-string set.
xa_air_rt_s_rel_map(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xa_air_rt_s_rel_map(al_cdr(Syms), xa_sb_put(al_str(al_car(Syms)), true, M))
    end.

%% Returns true if fact atom a may carry facts: zero, slice lengths, sar-scaled lengths, and relevant locals.
xa_air_rt_s_rel_p(A, Env) ->
    Rel = xa_sb_get_val("xa-s-rel", Env),
    case (Rel =:= nil orelse Rel =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (A =:= xa_air_rt_s_zero()) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case ((al_len(A) >= 9) andalso (al_sub(A, 0, 9) =:= "xa-s-len-")) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case ((al_len(A) >= 9) andalso (al_sub(A, 0, 9) =:= "xa-s-sar-")) of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xa_sb_has_p(A, Rel)
                            end
                    end
            end
    end.

%% Returns k when x is an integer literal usable as a bounds-fact constant (|k| < 2^31), else nil.
xa_air_rt_s_small_lit(X) ->
    case (is_number(X) andalso (not is_float(X)) andalso al_truthy(xa_air_rt_s_small_p(X))) of
        true -> X;
        false -> nil
    end.

%% Resolves a compile-time `(sizeof S)` or `(offsetof S f)` constant against env's struct-layout table, or nil.
xa_air_rt_s_const_form(X, Env) ->
    Stbl = xa_sb_get_val("xa-s-structs", Env),
    case ((Stbl =:= nil orelse Stbl =:= []) orelse (not (is_list(X) andalso X =/= []))) of
        true -> nil;
        false -> case (al_truthy(xa_air_rt_s_form_p(X, 2)) andalso
            (al_car(X) =:= sizeof) andalso
            is_atom(al_nth(1, X))) of
            true -> Se = xa_sb_get(al_str(al_nth(1, X)), Stbl),
            case (Se =:= nil orelse Se =:= []) of
                true -> nil;
                false -> al_nth(0, al_cdr(Se))
            end;
            false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso
                (al_car(X) =:= offsetof) andalso
                is_atom(al_nth(1, X)) andalso
                is_atom(al_nth(2, X))) of
                true -> Se_1 = xa_sb_get(al_str(al_nth(1, X)), Stbl),
                case (Se_1 =:= nil orelse Se_1 =:= []) of
                    true -> nil;
                    false ->
                        Fe = xa_sb_get(al_str(al_nth(2, X)), al_nth(2, al_cdr(Se_1))),
                        case (Fe =:= nil orelse Fe =:= []) of
                            true -> nil;
                            false -> al_nth(0, al_cdr(Fe))
                        end
                end;
                false -> nil
            end
        end
    end.

%% Returns k when x is an integer literal or struct sizeof/offsetof constant with |k| < 2^31, else nil.
xa_air_rt_s_small_lit_env(X, Env) ->
    K = xa_air_rt_s_small_lit(X),
    case (not (K =:= nil orelse K =:= [])) of
        true -> K;
        false ->
            Ck = xa_air_rt_s_const_form(X, Env),
            case ((not (Ck =:= nil orelse Ck =:= [])) andalso al_truthy(xa_air_rt_s_small_p(Ck))) of
                true -> Ck;
                false -> nil
            end
    end.

%% Canonical fact atom name for `(sar (len s) k)` given shift k and slice length atom `len-nm`.
xa_air_rt_s_sar_atom(K, LenNm) ->
    ("xa-s-sar-" ++ (al_str(K) ++ ("-" ++ LenNm))).

%% Resolves the innermost term of a constant chain: an i64 local, `(len s)`, `(sar (len s) k)`, or a literal/const.
xa_air_rt_s_lin_atom(X, Env) ->
    K = xa_air_rt_s_small_lit_env(X, Env),
    case (not (K =:= nil orelse K =:= [])) of
        true -> al_cons(xa_air_rt_s_zero(), K);
        false -> case is_atom(X) of
            true -> E = case (X =:= nil orelse X =:= []) of
                true -> nil;
                false -> xa_sb_get(al_str(X), Env)
            end,
            case ((not (E =:= nil orelse E =:= [])) andalso (al_cdr(E) =:= i64)) of
                true -> al_cons(al_str(X), 0);
                false -> nil
            end;
            false -> case (al_truthy(xa_air_rt_s_form_p(X, 2)) andalso (al_car(X) =:= len) andalso is_atom(al_nth(1, X))) of
                true -> E_1 = case al_null(al_nth(1, X)) of
                    true -> nil;
                    false -> xa_sb_get(al_str(al_nth(1, X)), Env)
                end,
                case ((not (E_1 =:= nil orelse E_1 =:= [])) andalso al_pairp(al_cdr(E_1))) of
                    true -> al_cons(al_str(al_nth(1, al_cdr(E_1))), 0);
                    false -> nil
                end;
                false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso
                    (al_car(X) =:= sar) andalso
                    al_truthy(xa_air_rt_s_form_p(al_nth(1, X), 2)) andalso
                    (al_car(al_nth(1, X)) =:= len) andalso
                    is_atom(al_nth(1, al_nth(1, X)))) of
                    true -> Sh = xa_air_rt_s_small_lit_env(al_nth(2, X), Env),
                    E_2 = case al_null(al_nth(1, al_nth(1, X))) of
                        true -> nil;
                        false -> xa_sb_get(al_str(al_nth(1, al_nth(1, X))), Env)
                    end,
                    case ((not (Sh =:= nil orelse Sh =:= [])) andalso
                        (Sh >= 1) andalso
                        (Sh =< 30) andalso
                        (not (E_2 =:= nil orelse E_2 =:= [])) andalso
                        al_pairp(al_cdr(E_2))) of
                        true -> al_cons(xa_air_rt_s_sar_atom(Sh, al_str(al_nth(1, al_cdr(E_2)))), 0);
                        false -> nil
                    end;
                    false -> nil
                end
            end
        end
    end.

%% Peels `(+ e k)`, `(+ k e)` and `(- e k)` layers off x, pushing each constant (outermost last) onto ks.
%% Returns (innermost-term . constants innermost-first).
xa_air_rt_s_lin_peel(X, Env, Ks) ->
    case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso ((al_car(X) =:= '+') orelse (al_car(X) =:= '-'))) of
        true ->
            Kr = xa_air_rt_s_small_lit_env(al_nth(2, X), Env),
            Kl = case (al_car(X) =:= '+') of
                true -> xa_air_rt_s_small_lit_env(al_nth(1, X), Env);
                false -> nil
            end,
            case (not (Kr =:= nil orelse Kr =:= [])) of
                true -> xa_air_rt_s_lin_peel(
                    al_nth(1, X),
                    Env,
                    al_cons(case (al_car(X) =:= '+') of
                        true -> Kr;
                        false -> (0 - Kr)
                    end, Ks)
                );
                false -> case (not (Kl =:= nil orelse Kl =:= [])) of
                    true -> xa_air_rt_s_lin_peel(al_nth(2, X), Env, al_cons(Kl, Ks));
                    false -> al_cons(X, Ks)
                end
            end;
        false -> al_cons(X, Ks)
    end.

%% Adds the peeled constants innermost-first, requiring each partial sum atom + k to stay in i64 range.
xa_air_rt_s_lin_sum(Fs, P, K, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(P, K);
        false -> K1 = (K + al_car(Ks)),
        case (al_truthy(xa_air_rt_s_small_p(K1)) andalso al_truthy(xa_air_rt_s_room_p(Fs, P, K1))) of
            true -> xa_air_rt_s_lin_sum(Fs, P, K1, al_cdr(Ks));
            false -> nil
        end
    end.

%% Returns (atom . k) when expression x equals atom + k without wrapping, or nil when x is not such a linear term.
xa_air_rt_s_lin(X, Env, Fs) ->
    Pk = xa_air_rt_s_lin_peel(X, Env, nil),
    Base = xa_air_rt_s_lin_atom(al_car(Pk), Env),
    case (Base =:= nil orelse Base =:= []) of
        true -> nil;
        false -> xa_air_rt_s_lin_sum(Fs, al_car(Base), al_cdr(Base), al_cdr(Pk))
    end.

%% Records lin(a) - lin(b) <= c when both sides are linear terms.
xa_air_rt_s_fact_lin(Fs, La, Lb, C) ->
    case ((La =:= nil orelse La =:= []) orelse (Lb =:= nil orelse Lb =:= [])) of
        true -> Fs;
        false -> xa_air_rt_s_fact_add(Fs, al_car(La), al_car(Lb), ((C - al_cdr(La)) + al_cdr(Lb)))
    end.

%% Linear term of x when its atom may carry facts (see xa-air-rt-s-rel-p), else nil.
xa_air_rt_s_rel_lin(X, Env, Fs) ->
    L = xa_air_rt_s_lin(X, Env, Fs),
    case ((not (L =:= nil orelse L =:= [])) andalso al_truthy(xa_air_rt_s_rel_p(al_car(L), Env))) of
        true -> L;
        false -> nil
    end.

%% Returns true if linear term l is provably >= 0.
xa_air_rt_s_nonneg_p(Fs, L) ->
    case (not (L =:= nil orelse L =:= [])) of
        true ->
            xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), al_car(L), al_cdr(L));
        false -> nil
    end.

%% Adds the facts implied by comparison `(op a b)` evaluating to pol.
xa_air_rt_s_cmp_facts(Op, A, B, Pol, Env, Fs) ->
    case (Op =:= '>') of
        true -> xa_air_rt_s_cmp_facts_lin('<', B, A, Pol, Env, Fs);
        false -> case (Op =:= '>=') of
            true -> xa_air_rt_s_cmp_facts_lin('<=', B, A, Pol, Env, Fs);
            false -> case (Op =:= 'u>') of
                true -> xa_air_rt_s_cmp_facts_lin('u<', B, A, Pol, Env, Fs);
                false -> case (Op =:= 'u>=') of
                    true -> xa_air_rt_s_cmp_facts_lin('u<=', B, A, Pol, Env, Fs);
                    false -> xa_air_rt_s_cmp_facts_lin(Op, A, B, Pol, Env, Fs)
                end
            end
        end
    end.

%% Adds the facts of a normalized comparison (op is <, <=, =, !=, u< or u<=) evaluating to pol.
xa_air_rt_s_cmp_facts_lin(Op, A, B, Pol, Env, Fs) ->
    Fa = xa_air_rt_s_after_read(A, Env, Fs, Fs),
    Fs_1 = xa_air_rt_s_after_read(B, Env, Fs, Fa),
    La = xa_air_rt_s_rel_lin(A, Env, Fs_1),
    Lb = xa_air_rt_s_rel_lin(B, Env, Fs_1),
    Z = al_cons(xa_air_rt_s_zero(), 0),
    case (Op =:= '<') of
        true -> case al_truthy(Pol) of
            true -> xa_air_rt_s_fact_lin(Fs_1, La, Lb, -1);
            false -> xa_air_rt_s_fact_lin(Fs_1, Lb, La, 0)
        end;
        false -> case (Op =:= '<=') of
            true -> case al_truthy(Pol) of
                true -> xa_air_rt_s_fact_lin(Fs_1, La, Lb, 0);
                false -> xa_air_rt_s_fact_lin(Fs_1, Lb, La, -1)
            end;
            false -> case (((Op =:= '=') andalso al_truthy(Pol)) orelse ((Op =:= '!=') andalso (not al_truthy(Pol)))) of
                true -> xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(Fs_1, La, Lb, 0), Lb, La, 0);
                false -> case ((Op =:= 'u<') orelse (Op =:= 'u<=')) of
                    true -> Strict = case (Op =:= 'u<') of
                        true -> -1;
                        false -> 0
                    end,
                    case (al_truthy(Pol) andalso al_truthy(xa_air_rt_s_nonneg_p(Fs_1, Lb))) of
                        true -> xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(Fs_1, Z, La, 0), La, Lb, Strict);
                        false -> case ((not al_truthy(Pol)) andalso al_truthy(xa_air_rt_s_nonneg_p(Fs_1, La))) of
                            true -> xa_air_rt_s_fact_lin(xa_air_rt_s_fact_lin(Fs_1, Z, Lb, 0), Lb, La, (-1 - Strict));
                            false -> Fs_1
                        end
                    end;
                    false -> Fs_1
                end
            end
        end
    end.

%% Adds the facts implied by bool condition c evaluating to pol (and/or/not follow short-circuit order).
xa_air_rt_s_cond_facts(C, Pol, Env, Fs) ->
    case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xa_air_proper_list_p(C)))) of
        true -> Fs;
        false ->
            Op = al_car(C),
            N = xa_list_len(C),
            case ((Op =:= 'not') andalso (N =:= 2)) of
                true -> xa_air_rt_s_cond_facts(al_nth(1, C), (not al_truthy(Pol)), Env, Fs);
                false -> case (Op =:= 'and') of
                    true -> case al_truthy(Pol) of
                        true -> xa_air_rt_s_conj_facts(al_cdr(C), true, Env, Fs);
                        false -> Fs
                    end;
                    false -> case (Op =:= 'or') of
                        true -> case al_truthy(Pol) of
                            true -> Fs;
                            false -> xa_air_rt_s_conj_facts(al_cdr(C), nil, Env, Fs)
                        end;
                        false -> case ((N =:= 3) andalso
                            al_truthy(xa_air_rt_in_list_p(Op, ['<', '<=', '>', '>=', '=', '!=', 'u<', 'u<=', 'u>', 'u>=']))) of
                            true -> xa_air_rt_s_cmp_facts(Op, al_nth(1, C), al_nth(2, C), Pol, Env, Fs);
                            false -> Fs
                        end
                    end
                end
            end
    end.

%% Adds the facts of every operand of an and (pol true) or or (pol false) in evaluation order.
xa_air_rt_s_conj_facts(Cs, Pol, Env, Fs) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Fs;
        false -> xa_air_rt_s_conj_facts(al_cdr(Cs), Pol, Env, xa_air_rt_s_cond_facts(al_car(Cs), Pol, Env, Fs))
    end.

%% Facts after local x takes the value of an if-expression: the join of both arms under their conditions.
xa_air_rt_s_assign_if(Fs, X, E, Env) ->
    xa_air_rt_s_join(
        xa_air_rt_s_assign(xa_air_rt_s_cond_facts(al_nth(1, E), true, Env, Fs), X, al_nth(2, E), Env),
        xa_air_rt_s_assign(xa_air_rt_s_cond_facts(al_nth(1, E), nil, Env, Fs), X, al_nth(3, E), Env)
    ).

%% Returns the absolute upper bound of a linear expression, if known against zero.
xa_air_rt_s_upper(E, Env, Fs) ->
    L = xa_air_rt_s_lin(E, Env, Fs),
    Hi = case (L =:= nil orelse L =:= []) of
        true -> nil;
        false -> xa_air_rt_s_bound(Fs, al_car(L), xa_air_rt_s_zero())
    end,
    case (Hi =:= nil orelse Hi =:= []) of
        true -> nil;
        false -> (Hi + al_cdr(L))
    end.

%% A nonnegative AND operand bounds the result above and clears its sign bit.
xa_air_rt_s_mask_upper(E, Env, Fs) ->
    C = xa_air_rt_s_const_form(E, Env),
    K = case is_number(E) of
        true -> E;
        false -> C
    end,
    Hi = case (K =:= nil orelse K =:= []) of
        true -> xa_air_rt_s_upper(E, Env, Fs);
        false -> K
    end,
    case ((not (Hi =:= nil orelse Hi =:= [])) andalso
        (Hi >= 0) andalso
        ((not (K =:= nil orelse K =:= [])) orelse
            al_truthy(xa_air_rt_s_nonneg_p(Fs, xa_air_rt_s_lin(E, Env, Fs))))) of
        true -> Hi;
        false -> nil
    end.

%% Bounds directly recognizable unsigned loads, logical shifts, and nonnegative linear expressions.
xa_air_rt_s_upper_atom(E, Env, Fs) ->
    Span = xa_air_rt_s_read_span(E, Env),
    case (not (Span =:= nil orelse Span =:= [])) of
        true -> W = al_nth(3, Span),
        case (W < 8) of
            true -> (xa_air_h2l_pow2_val_loop((8 * W), 1) - 1);
            false -> nil
        end;
        false -> case (al_truthy(xa_air_rt_s_form_p(E, 3)) andalso (al_car(E) =:= shr)) of
            true -> K = al_nth(2, E),
            N = case is_number(K) of
                true -> al_mod((al_mod(K, 64) + 64), 64);
                false -> 0
            end,
            case (N > 0) of
                true -> (xa_air_h2l_pow2_val_loop((64 - N), 1) - 1);
                false -> nil
            end;
            false -> xa_air_rt_s_mask_upper(E, Env, Fs)
        end
    end.

%% Combines two bounds, rejecting additions and multiplications that can wrap into the signed range.
xa_air_rt_s_upper_merge(Op, A, B) ->
    case (Op =:= 'bit-and') of
        true -> case (A =:= nil orelse A =:= []) of
            true -> B;
            false -> case (B =:= nil orelse B =:= []) of
                true -> A;
                false -> case (A < B) of
                    true -> A;
                    false -> B
                end
            end
        end;
        false -> case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
            true -> nil;
            false -> Hi = case (Op =:= '*') of
                true -> (A * B);
                false -> (A + B)
            end,
            case (Hi =< 9223372036854775807) of
                true -> Hi;
                false -> nil
            end
        end
    end.

%% Evaluates bounds in postorder using an explicit stack, keeping Stage-0 recursion tail-only.
xa_air_rt_s_upper_loop(Work, Vals, Env, Fs) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_car(Vals);
        false ->
            Op = al_car(al_car(Work)),
            Rest = al_cdr(Work),
            case (Op =:= expr) of
                true -> E = al_nth(1, al_car(Work)),
                Bin = case al_truthy(xa_air_rt_s_form_p(E, 3)) of
                    true -> al_car(E);
                    false -> nil
                end,
                case al_truthy(xa_air_rt_in_list_p(Bin, ['bit-and', '+', '*'])) of
                    true -> xa_air_rt_s_upper_loop(
                        [[expr, al_nth(1, E)] | [[expr, al_nth(2, E)] | al_cons([Bin], Rest)]],
                        Vals,
                        Env,
                        Fs
                    );
                    false -> case ((Bin =:= shl) andalso
                        al_truthy(begin
                            K0 = al_nth(2, E),
                            K = case is_number(K0) of
                                true -> K0;
                                false -> xa_air_rt_s_const_form(K0, Env)
                            end,
                            (is_number(K) andalso (not is_float(K)) andalso (K >= 0) andalso (K =< 62))
                        end)) of
                        true -> K0_1 = al_nth(2, E),
                        K_1 = case is_number(K0_1) of
                            true -> K0_1;
                            false -> xa_air_rt_s_const_form(K0_1, Env)
                        end,
                        xa_air_rt_s_upper_loop([[expr, al_nth(1, E)] | al_cons(['shl-k', K_1], Rest)], Vals, Env, Fs);
                        false -> xa_air_rt_s_upper_loop(Rest, al_cons(xa_air_rt_s_upper_atom(E, Env, Fs), Vals), Env, Fs)
                    end
                end;
                false -> case (Op =:= 'shl-k') of
                    true -> A = al_car(Vals),
                    K_2 = al_nth(1, al_car(Work)),
                    Hi = case (A =:= nil orelse A =:= []) of
                        true -> nil;
                        false -> (A * xa_air_h2l_pow2_val_loop(K_2, 1))
                    end,
                    xa_air_rt_s_upper_loop(
                        Rest,
                        al_cons(case ((not (Hi =:= nil orelse Hi =:= [])) andalso (Hi =< 9223372036854775807)) of
                            true -> Hi;
                            false -> nil
                        end, al_cdr(Vals)),
                        Env,
                        Fs
                    );
                    false -> xa_air_rt_s_upper_loop(
                        Rest,
                        al_cons(xa_air_rt_s_upper_merge(Op, al_car(Vals), al_nth(1, Vals)), al_cdr(al_cdr(Vals))),
                        Env,
                        Fs
                    )
                end
            end
    end.

%% Returns an absolute upper bound for a nonnegative expression, or nil when it cannot be proved.
xa_air_rt_s_unsigned_upper(E, Env, Fs) ->
    xa_air_rt_s_upper_loop([[expr, E]], nil, Env, Fs).

%% Returns exponent k (1..30) when c == 2^k, or nil otherwise.
xa_air_rt_s_pow2_shift(C) ->
    case (is_number(C) andalso (not is_float(C)) andalso (C >= 2) andalso (C =< 1073741824)) of
        true ->
            K = xa_air_opt_u64_pow2_exp(C),
            case ((K >= 1) andalso (K =< 30)) of
                true -> K;
                false -> nil
            end;
        false -> nil
    end.

%% Recognizes a power-of-two scaled expression `(* base 2^k)`, `(* 2^k base)`, or `(shl base k)` for 1 <= k <= 30.
xa_air_rt_s_scale_expr(E, Env) ->
    case (not al_truthy(xa_air_rt_s_form_p(E, 3))) of
        true -> nil;
        false ->
            Op = al_car(E),
            case (Op =:= shl) of
                true -> K = xa_air_rt_s_small_lit_env(al_nth(2, E), Env),
                case ((not (K =:= nil orelse K =:= [])) andalso (K >= 1) andalso (K =< 30)) of
                    true -> al_cons(al_nth(1, E), K);
                    false -> nil
                end;
                false -> case (Op =:= '*') of
                    true -> Kr = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(al_nth(2, E), Env)),
                    Kl = xa_air_rt_s_pow2_shift(xa_air_rt_s_small_lit_env(al_nth(1, E), Env)),
                    case (not (Kr =:= nil orelse Kr =:= [])) of
                        true -> al_cons(al_nth(1, E), Kr);
                        false -> case (not (Kl =:= nil orelse Kl =:= [])) of
                            true -> al_cons(al_nth(2, E), Kl);
                            false -> nil
                        end
                    end;
                    false -> nil
                end
            end
    end.

%% Given linear term lb >= 0 and shift k (1..30), proves margin c*2^k when fs shows lb <= sar(len, k) - c (c >= 1).
%% Since floor(len / 2^k) >= lb + c >= 1 and len <= INT64_MAX, lb * 2^k cannot wrap and satisfies 0 <= lb*2^k <= len - margin.
xa_air_rt_s_sar_margin(Fs, Lb, SarAtom, K) ->
    case (not al_truthy(xa_air_rt_s_nonneg_p(Fs, Lb))) of
        true -> nil;
        false ->
            Ub = xa_air_rt_s_bound(Fs, al_car(Lb), SarAtom),
            case (Ub =:= nil orelse Ub =:= []) of
                true -> nil;
                false ->
                    D = (Ub + al_cdr(Lb)),
                    case (D >= 0) of
                        true -> nil;
                        false ->
                            C = (0 - D),
                            Stride = xa_air_h2l_pow2_val_loop(K, 1),
                            M = (C * Stride),
                            case al_truthy(xa_air_rt_s_small_p(M)) of
                                true -> M;
                                false -> Stride
                            end
                    end
            end
    end.

%% Collects (len-name . margin) bounds implied by `e = base * 2^k` against every `xa-s-sar-k-<len>` atom in fs.
xa_air_rt_s_sar_bounds_loop(Atoms, Pfx, Plen, Fs, Lb, K, Acc) ->
    case (Atoms =:= nil orelse Atoms =:= []) of
        true -> Acc;
        false ->
            A = al_car(Atoms),
            case ((al_len(A) > Plen) andalso (al_sub(A, 0, Plen) =:= Pfx)) of
                true ->
                    M = xa_air_rt_s_sar_margin(Fs, Lb, A, K),
                    xa_air_rt_s_sar_bounds_loop(
                        al_cdr(Atoms),
                        Pfx,
                        Plen,
                        Fs,
                        Lb,
                        K,
                        case (M =:= nil orelse M =:= []) of
                            true -> Acc;
                            false -> al_cons(al_cons(al_sub(A, Plen, al_len(A)), M), Acc)
                        end
                    );
                false -> xa_air_rt_s_sar_bounds_loop(al_cdr(Atoms), Pfx, Plen, Fs, Lb, K, Acc)
            end
    end.

%% Adds proven `(0 <= x <= len - margin)` and `(len >= margin)` facts for every `(len . margin)` pair in bs.
xa_air_rt_s_sar_add_bounds(Fs, X, Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Fs;
        false ->
            LenNm = al_car(al_car(Bs)),
            M = al_cdr(al_car(Bs)),
            Fs1 = xa_air_rt_s_fact_add(Fs, xa_air_rt_s_zero(), X, 0),
            Fs2 = xa_air_rt_s_fact_add(Fs1, X, LenNm, (0 - M)),
            Fs3 = xa_air_rt_s_fact_add(Fs2, xa_air_rt_s_zero(), LenNm, (0 - M)),
            xa_air_rt_s_sar_add_bounds(Fs3, X, al_cdr(Bs))
    end.

%% Derives slice-relative bounds when local x is assigned a power-of-two multiple of a `sar(len, k)`-bounded index.
xa_air_rt_s_sar_bounds(Fs, E, Env) ->
    Sc = xa_air_rt_s_scale_expr(E, Env),
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false ->
            Lb = xa_air_rt_s_lin(al_car(Sc), Env, Fs),
            K = al_cdr(Sc),
            Pfx = ("xa-s-sar-" ++ (al_str(K) ++ "-")),
            case al_truthy(xa_air_rt_s_nonneg_p(Fs, Lb)) of
                true -> xa_air_rt_s_sar_bounds_loop(xa_air_rt_s_atoms(Fs, nil), Pfx, al_len(Pfx), Fs, Lb, K, nil);
                false -> nil
            end
    end.

%% Checks that every partial constant offset sum stays inside `[0, max-disp]`, preventing intermediate i64 wraparound.
xa_air_rt_s_disp_safe_p(Ks, Cur, MaxDisp) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            S = (Cur + al_car(Ks)),
            case ((S >= 0) andalso (S =< MaxDisp)) of
                true -> xa_air_rt_s_disp_safe_p(al_cdr(Ks), S, MaxDisp);
                false -> nil
            end
    end.

%% Proves direct scaled index `(* base 2^k) + disp` in bounds for slice length `n` and span `w` from `sar(len, k)` facts.
xa_air_rt_s_scaled_inbounds_p(Idx, N, W, Env, Fs) ->
    Pk = xa_air_rt_s_lin_peel(Idx, Env, nil),
    Sc = xa_air_rt_s_scale_expr(al_car(Pk), Env),
    case (Sc =:= nil orelse Sc =:= []) of
        true -> nil;
        false ->
            Lb = xa_air_rt_s_lin(al_car(Sc), Env, Fs),
            K = al_cdr(Sc),
            SarAtom = xa_air_rt_s_sar_atom(K, N),
            Margin = case (Lb =:= nil orelse Lb =:= []) of
                true -> nil;
                false -> xa_air_rt_s_sar_margin(Fs, Lb, SarAtom, K)
            end,
            case (not (Margin =:= nil orelse Margin =:= [])) of
                true ->
                    case (Margin >= W) of
                        true ->
                            xa_air_rt_s_disp_safe_p(al_cdr(Pk), 0, (Margin - W));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Facts after local x takes the value of e: use linear relations first, then sar-scaled and nonnegative intervals.
xa_air_rt_s_assign(Fs, X, E, Env) ->
    case (not al_truthy(xa_air_rt_s_rel_p(X, Env))) of
        true -> xa_air_rt_s_elim(Fs, X);
        false -> case (al_truthy(xa_air_rt_s_form_p(E, 4)) andalso (al_car(E) =:= 'if')) of
            true -> xa_air_rt_s_assign_if(Fs, X, E, Env);
            false -> L = xa_air_rt_s_rel_lin(E, Env, Fs),
            Sbs = case (L =:= nil orelse L =:= []) of
                true -> xa_air_rt_s_sar_bounds(Fs, E, Env);
                false -> nil
            end,
            Next = xa_air_rt_s_sar_add_bounds(xa_air_rt_s_assign_lin(Fs, X, L), X, Sbs),
            Hi = case (L =:= nil orelse L =:= []) of
                true -> xa_air_rt_s_unsigned_upper(E, Env, Fs);
                false -> nil
            end,
            case (Hi =:= nil orelse Hi =:= []) of
                true -> Next;
                false ->
                    xa_air_rt_s_fact_add(
                        xa_air_rt_s_fact_add(Next, xa_air_rt_s_zero(), X, 0),
                        X,
                        xa_air_rt_s_zero(),
                        Hi
                    )
            end
        end
    end.

%% Facts after local x takes the value lin l = (atom . k) (or an unknown value when l is nil).
xa_air_rt_s_assign_lin(Fs, X, L) ->
    case (L =:= nil orelse L =:= []) of
        true -> xa_air_rt_s_elim(Fs, X);
        false -> case (al_car(L) =:= X) of
            true -> xa_air_rt_s_shift(Fs, X, al_cdr(L), nil);
            false -> Fs1 = xa_air_rt_s_elim(Fs, X),
            xa_air_rt_s_fact_add(
                xa_air_rt_s_fact_add(Fs1, X, al_car(L), al_cdr(L)),
                al_car(L),
                X,
                (0 - al_cdr(L))
            )
        end
    end.

%% Selects residual guards. A proven minimum length permits one unsigned index comparison for wide accesses.
xa_air_rt_s_check_mode(Idx, Sl, W, Env, Fs) ->
    L = xa_air_rt_s_lin(Idx, Env, Fs),
    N = al_str(al_nth(1, Sl)),
    Lo = xa_air_rt_s_nonneg_p(Fs, L),
    Hi = case (not (L =:= nil orelse L =:= [])) of
        true ->
            xa_air_rt_s_prove(Fs, al_car(L), N, (0 - (al_cdr(L) + W)));
        false -> nil
    end,
    case ((al_truthy(Lo) andalso al_truthy(Hi)) orelse
        al_truthy(xa_air_rt_s_scaled_inbounds_p(Idx, N, W, Env, Fs))) of
        true -> none;
        false -> case al_truthy(Hi) of
            true -> neg;
            false -> case ((W > 1) andalso al_truthy(xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), N, (0 - W)))) of
                true -> range;
                false -> case (al_truthy(Lo) andalso (W > 1) andalso al_truthy(xa_air_rt_s_small_top_p(Fs, L, W))) of
                    true -> bounded;
                    false -> case al_truthy(Lo) of
                        true -> 'end';
                        false -> both
                    end
                end
            end
        end
    end.

%% True when linear term l has a derivable upper bound that keeps `l + w` far from i64 overflow, so the single
%% guard `len < idx + w` is exact for a nonnegative index ("bounded" check mode).
xa_air_rt_s_small_top_p(Fs, L, W) ->
    U = xa_air_rt_s_bound(Fs, al_car(L), xa_air_rt_s_zero()),
    ((not (U =:= nil orelse U =:= [])) andalso ((U + (al_cdr(L) + W)) =< 4611686018427387904)).

%% Keeps the facts of cands that still follow from fs.
xa_air_rt_s_provable(Fs, Cands, Acc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(Acc);
        false ->
            C = al_car(Cands),
            xa_air_rt_s_provable(
                Fs,
                al_cdr(Cands),
                case al_truthy(xa_air_rt_s_prove(Fs, al_nth(0, C), al_nth(1, C), al_nth(2, C))) of
                    true -> al_cons(C, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds candidate invariants relating assigned local x to every atom y the loop leaves unchanged.
xa_air_rt_s_cands_ys(Ys, X, Dfw, Dbw, Assigned, Acc) ->
    case (Ys =:= nil orelse Ys =:= []) of
        true -> Acc;
        false ->
            Y = al_car(Ys),
            Ef = case ((Dfw =:= nil orelse Dfw =:= []) orelse al_truthy(xa_air_rt_in_list_p(Y, Assigned))) of
                true -> nil;
                false -> xa_sb_get_val(Y, Dfw)
            end,
            Eb = case ((Dbw =:= nil orelse Dbw =:= []) orelse al_truthy(xa_air_rt_in_list_p(Y, Assigned))) of
                true -> nil;
                false -> xa_sb_get_val(Y, Dbw)
            end,
            Acc1 = case (Ef =:= nil orelse Ef =:= []) of
                true -> Acc;
                false -> xa_air_rt_s_fact_add(Acc, Y, X, Ef)
            end,
            xa_air_rt_s_cands_ys(
                al_cdr(Ys),
                X,
                Dfw,
                Dbw,
                Assigned,
                case (Eb =:= nil orelse Eb =:= []) of
                    true -> Acc1;
                    false -> xa_air_rt_s_fact_add(Acc1, X, Y, Eb)
                end
            )
    end.

%% Candidate loop invariants: every bound between an assigned local and an atom the loop leaves unchanged.
xa_air_rt_s_loop_cands(Xs, Fs, Assigned, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            X = al_car(Xs),
            xa_air_rt_s_loop_cands(
                al_cdr(Xs),
                Fs,
                Assigned,
                xa_air_rt_s_cands_ys(
                    xa_air_rt_s_atoms(Fs, nil),
                    X,
                    xa_air_rt_s_dists(Fs, X),
                    xa_air_rt_s_dists(xa_air_rt_s_rev(Fs, nil), X),
                    Assigned,
                    Acc
                )
            )
    end.

%% Drops facts about names from the break-point fact sets recorded since old (they leave a let scope).
xa_air_rt_s_brk_elim(Brk, Old, Names, Acc) ->
    case ((Brk =:= Old) orelse (not (is_list(Brk) andalso Brk =/= []))) of
        true -> xa_rev_prepend(Acc, Brk);
        false ->
            xa_air_rt_s_brk_elim(
                al_cdr(Brk),
                Old,
                Names,
                al_cons(xa_air_rt_s_elim_all(al_car(Brk), Names), Acc)
            )
    end.

%% Typechecks and expands a typed Alien-S expression, enforcing that its inferred type equals want.
xa_air_rt_s_expr(X, Want, Env, Fs) ->
    Typed = xa_air_rt_s_expr_type(X, Env, Fs),
    Actual = al_car(Typed),
    case (Actual =:= Want) of
        true -> al_cdr(Typed);
        false -> error(("Alien-S: expected " ++ al_str(Want) ++ ", got " ++ al_str(Actual)))
    end.

%% Expands and/or operands in order, each under the facts its evaluation implies (and: earlier true, or: earlier false).
xa_air_rt_s_bool_args(Xs, Pol, Env, Fs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            E = xa_air_rt_s_expr(al_car(Xs), bool, Env, Fs),
            xa_air_rt_s_bool_args(
                al_cdr(Xs),
                Pol,
                Env,
                xa_air_rt_s_cond_facts(al_car(Xs), Pol, Env, Fs),
                al_cons(E, Acc)
            )
    end.

%% Infers type ('i64 or 'bool) and expands a whitelisted typed Alien-S expression into routine-DSL form.
xa_air_rt_s_expr_type(X, Env, Fs) ->
    case (is_number(X) andalso (not is_float(X))) of
        true -> case ((X < -9223372036854775808) orelse (X > 9223372036854775807)) of
            true -> error("Alien-S: i64 literal out of range");
            false -> al_cons(i64, X)
        end;
        false -> case is_atom(X) of
            true -> case (xa_air_rt_s_binding(X, Env) =:= i64) of
                true -> al_cons(i64, X);
                false -> error("Alien-S: a slice isn't a scalar; use len or at")
            end;
            false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
                true -> Op = al_car(X),
                case ((Op =:= len) andalso al_truthy(xa_air_rt_s_form_p(X, 2))) of
                    true -> al_cons(i64, al_nth(1, xa_air_rt_s_slice(al_nth(1, X), Env)));
                    false -> case ((Op =:= at) andalso al_truthy(xa_air_rt_s_form_p(X, 3))) of
                        true -> Sl = xa_air_rt_s_slice(al_nth(1, X), Env),
                        Idx = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                        Mode = xa_air_rt_s_check_mode(al_nth(2, X), Sl, 1, Env, Fs),
                        al_cons(i64, case (Mode =:= none) of
    true -> xa_air_rt_s_emit_elided_load(1, 0, Sl, al_nth(2, X), Idx, Env, Fs);
    false -> ['xa-s-byte-at', Mode, al_car(Sl), al_nth(1, Sl), Idx]
end);
                        false -> case ((Op =:= 'at-unchecked') andalso al_truthy(xa_air_rt_s_form_p(X, 3))) of
                            true -> Sl_1 = xa_air_rt_s_slice(al_nth(1, X), Env),
                            Idx_1 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                            [i64 | [zext, i64, [load, i8, al_car(Sl_1), Idx_1]]];
                            false -> case ((Op =:= 'load-u64') andalso al_truthy(xa_air_rt_s_form_p(X, 3))) of
                                true -> Sl_2 = xa_air_rt_s_slice(al_nth(1, X), Env),
                                Idx_2 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                                Mode_1 = xa_air_rt_s_check_mode(al_nth(2, X), Sl_2, 8, Env, Fs),
                                al_cons(i64, case (Mode_1 =:= none) of
    true -> xa_air_rt_s_emit_elided_load(8, 0, Sl_2, al_nth(2, X), Idx_2, Env, Fs);
    false -> ['xa-s-load-u64', Mode_1, al_car(Sl_2), al_nth(1, Sl_2), Idx_2]
end);
                                false -> case (((Op =:= 'load-u16') orelse (Op =:= 'load-u32')) andalso al_truthy(xa_air_rt_s_form_p(X, 3))) of
                                    true -> W = case (Op =:= 'load-u16') of
                                        true -> 2;
                                        false -> 4
                                    end,
                                    Sl_3 = xa_air_rt_s_slice(al_nth(1, X), Env),
                                    Idx_3 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                                    Mode_2 = xa_air_rt_s_check_mode(al_nth(2, X), Sl_3, W, Env, Fs),
                                    al_cons(i64, case (Mode_2 =:= none) of
    true -> xa_air_rt_s_emit_elided_load(W, 0, Sl_3, al_nth(2, X), Idx_3, Env, Fs);
    false -> ['xa-s-load-w', W, 0, Mode_2, al_car(Sl_3), al_nth(1, Sl_3), Idx_3]
end);
                                    false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['mmio-load-u8', 'mmio-load-u16', 'mmio-load-u32', 'mmio-load-u64'])) andalso
                                        al_truthy(xa_air_rt_s_form_p(X, 3))) of
                                        true -> al_cons(i64, xa_air_rt_s_mmio_form(X, Env, Fs, nil));
                                        false -> case al_truthy(xa_air_rt_s_isa_expr_p(Op)) of
                                            true -> al_cons(i64, xa_air_rt_s_expand_isa_expr(X, Env, Fs));
                                            false -> case (((Op =:= 'atomic-load-acq-u64') andalso al_truthy(xa_air_rt_s_form_p(X, 3))) orelse
                                                ((Op =:= 'atomic-xadd-u64!') andalso al_truthy(xa_air_rt_s_form_p(X, 4))) orelse
                                                ((Op =:= 'atomic-cas-u64!') andalso al_truthy(xa_air_rt_s_form_p(X, 5)))) of
                                                true -> al_cons(i64, xa_air_rt_s_atomic_form(X, Env, Fs));
                                                false -> case ((Op =:= sizeof) andalso al_truthy(xa_air_rt_s_form_p(X, 2))) of
                                                    true -> al_cons(i64, al_nth(0, xa_air_rt_s_lookup_struct(al_nth(1, X), Env)));
                                                    false -> case ((Op =:= offsetof) andalso al_truthy(xa_air_rt_s_form_p(X, 3))) of
                                                        true -> al_cons(i64, al_nth(0, xa_air_rt_s_lookup_field(al_nth(1, X), al_nth(2, X), Env)));
                                                        false -> case ((Op =:= 'field-get') andalso al_truthy(xa_air_rt_s_form_p(X, 5))) of
                                                            true -> Fld = xa_air_rt_s_lookup_field(al_nth(1, X), al_nth(2, X), Env),
                                                            Off = al_nth(0, Fld),
                                                            W_1 = al_nth(1, Fld),
                                                            Sl_4 = xa_air_rt_s_slice(al_nth(3, X), Env),
                                                            Idx_4 = xa_air_rt_s_expr(al_nth(4, X), i64, Env, Fs),
                                                            Mode_3 = xa_air_rt_s_check_mode(al_nth(4, X), Sl_4, (Off + W_1), Env, Fs),
                                                            al_cons(i64, case (Mode_3 =:= none) of
    true -> xa_air_rt_s_emit_elided_load(W_1, Off, Sl_4, al_nth(4, X), Idx_4, Env, Fs);
    false -> ['xa-s-load-w', W_1, Off, Mode_3, al_car(Sl_4), al_nth(1, Sl_4), Idx_4]
end);
                                                            false -> case ((Op =:= 'call-leaf') andalso (xa_list_len(X) >= 2)) of
                                                                true -> al_cons(i64, xa_air_rt_s_expand_call_leaf(al_nth(1, X), al_cdr(al_cdr(X)), Env, Fs));
                                                                false -> case (al_truthy(xa_air_rt_s_unop_p(Op)) andalso al_truthy(xa_air_rt_s_form_p(X, 2))) of
                                                                    true -> _Isr = case ((Op =:= popcnt) andalso al_truthy(xa_sb_get_val("xa-s-isr", Env))) of
                                                                        true -> error("Alien-S: popcnt is not ISR-safe; use popcnt-swar in (attrs isr) leaves");
                                                                        false -> true
                                                                    end,
                                                                    E = xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs),
                                                                    al_cons(i64, case (Op =:= 'bit-not') of
    true -> ['xor', E, -1];
    false -> [Op, E]
end);
                                                                    false -> case ((Op =:= 'if') andalso
                                                                        al_truthy(xa_air_rt_s_form_p(X, 4)) andalso
                                                                        (not al_null(xa_air_rt_s_bl_if(al_nth(1, X), al_nth(2, X), al_nth(3, X), Env, Fs)))) of
                                                                        true -> al_cons(i64, xa_air_rt_s_bl_if(al_nth(1, X), al_nth(2, X), al_nth(3, X), Env, Fs));
                                                                        false -> case ((Op =:= 'if') andalso al_truthy(xa_air_rt_s_form_p(X, 4))) of
                                                                            true -> C = xa_air_rt_s_expr(al_nth(1, X), bool, Env, Fs),
                                                                            A = xa_air_rt_s_expr(al_nth(2, X), i64, Env, xa_air_rt_s_cond_facts(al_nth(1, X), true, Env, Fs)),
                                                                            B = xa_air_rt_s_expr(al_nth(3, X), i64, Env, xa_air_rt_s_cond_facts(al_nth(1, X), nil, Env, Fs)),
                                                                            al_cons(i64, case ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
    al_truthy(xa_air_rt_s_bl_cond_p(al_nth(1, X), Env)) andalso
    ((al_truthy(xa_air_rt_s_form_p(al_nth(2, X), 3)) andalso
            (al_car(al_nth(2, X)) =:= '-') andalso
            (al_nth(1, al_nth(2, X)) =:= 0) andalso
            is_atom(al_nth(3, X)) andalso
            (al_nth(2, al_nth(2, X)) =:= al_nth(3, X))) orelse
        (al_truthy(xa_air_rt_s_form_p(al_nth(3, X), 3)) andalso
            (al_car(al_nth(3, X)) =:= '-') andalso
            (al_nth(1, al_nth(3, X)) =:= 0) andalso
            is_atom(al_nth(2, X)) andalso
            (al_nth(2, al_nth(3, X)) =:= al_nth(2, X))))) of
    true -> [select, C, A, B];
    false -> xa_air_rt_s_if_value(C, A, B)
end);
                                                                            false -> case (((Op =:= 'and') orelse (Op =:= 'or')) andalso (xa_list_len(X) >= 2)) of
                                                                                true -> [bool | al_cons(Op, xa_air_rt_s_bool_args(al_cdr(X), (Op =:= 'and'), Env, Fs, nil))];
                                                                                false -> case ((Op =:= 'not') andalso al_truthy(xa_air_rt_s_form_p(X, 2))) of
                                                                                    true -> [bool | ['not', xa_air_rt_s_expr(al_nth(1, X), bool, Env, Fs)]];
                                                                                    false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso al_truthy(xa_air_rt_s_binop_p(Op))) of
                                                                                        true -> Math = xa_air_rt_in_list_p(Op, ['+', '-', '*', umulh, mulh, 'bit-and', 'bit-or', 'bit-xor']),
                                                                                        A_1 = xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs),
                                                                                        B_1 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                                                                                        [case al_truthy(Math) of
    true -> i64;
    false -> bool
end | [xa_air_rt_s_binop_target(Op), A_1, B_1]];
                                                                                        false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso al_truthy(xa_air_rt_s_shift_p(Op))) of
                                                                                            true -> A_2 = xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs),
                                                                                            B_2 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                                                                                            al_cons(i64, xa_air_rt_s_shift_expr(Op, A_2, B_2));
                                                                                            false -> error("Alien-S: unsupported expression or wrong operand count")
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
                false -> error("Alien-S: expected an i64 expression")
            end
        end
    end.

%% Returns true if op is a whitelisted total 64-bit unary ALU operator.
xa_air_rt_s_unop_p(Op) ->
    xa_air_rt_in_list_p(Op, [ctz, clz, popcnt, 'popcnt-swar', bswap64, neg, 'bit-not']).

%% Returns true if op is a whitelisted binary arithmetic, bitwise, or signed/unsigned comparison operator.
xa_air_rt_s_binop_p(Op) ->
    xa_air_rt_in_list_p(
        Op,
        [
            '+',
            '-',
            '*',
            umulh,
            mulh,
            'bit-and',
            'bit-or',
            'bit-xor',
            '=',
            '!=',
            '<',
            '<=',
            '>',
            '>=',
            'u<',
            'u<=',
            'u>',
            'u>='
        ]
    ).

%% Map a typed Alien-S binary operator symbol to the underlying routine-DSL operator.
xa_air_rt_s_binop_target(Op) ->
    case (Op =:= 'bit-and') of
        true -> 'and';
        false -> case (Op =:= 'bit-or') of
            true -> 'or';
            false -> case (Op =:= 'bit-xor') of
                true -> 'xor';
                false -> case (Op =:= '=') of
                    true -> '==';
                    false -> Op
                end
            end
        end
    end.

%% Return true if op is one of the 64-bit i64 shift operators (shl, shr, sar).
xa_air_rt_s_shift_p(Op) ->
    xa_air_rt_in_list_p(Op, [shl, shr, sar]).

%% Fold constant left shifts to the signed i64 bit pattern; other shifts keep AIR's modulo-64 semantics.
xa_air_rt_s_shift_expr(Op, A, B) ->
    N = case is_number(B) of
        true -> al_mod((al_mod(B, 64) + 64), 64);
        false -> B
    end,
    case ((Op =:= shl) andalso is_number(A) andalso is_number(N)) of
        true ->
            U = al_mod((al_mod((A * xa_air_h2l_pow2_val_loop(N, 1)), 18446744073709551616) + 18446744073709551616), 18446744073709551616),
            xa_air_opt_i64_wrap(U);
        false -> [Op, A, N]
    end.

%% Materialize a single-bit mask from a boolean without branching. All other conditional arms stay lazy.
xa_air_rt_s_if_value(C, A, B) ->
    case (is_number(A) andalso is_number(B)) of
        true ->
            Flip = (A == 0),
            Bit = case al_truthy(Flip) of
                true -> B;
                false -> A
            end,
            Z = case al_truthy(Flip) of
                true -> A;
                false -> B
            end,
            K = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(Bit)),
            case ((Z == 0) andalso (Bit == 1)) of
                true -> [
                    zext,
                    i64,
                    case al_truthy(Flip) of
                        true -> ['not', C];
                        false -> C
                    end
                ];
                false -> case ((Z == 0) andalso (K >= 0)) of
                    true -> [
                        shl,
                        [
                            zext,
                            i64,
                            case al_truthy(Flip) of
                                true -> ['not', C];
                                false -> C
                            end
                        ],
                        K
                    ];
                    false -> ['if', C, A, B]
                end
            end;
        false -> ['if', C, A, B]
    end.

%% Finds the tightest strictly smaller exact-equality local `root` in `fs` with `atom == root + d` (`d > 0`)
%% such that `0 <= base-k + d <= max-off`; returns `(root . (+ base-k d))` or `(atom . base-k)`.
xa_air_rt_s_eq_root(Fs, Cur, Atom, BaseK, MaxOff, Env, BestR, BestD) ->
    case (Cur =:= nil orelse Cur =:= []) of
        true ->
            case (BestR =:= nil orelse BestR =:= []) of
                true -> al_cons(Atom, BaseK);
                false -> al_cons(BestR, (BaseK + BestD))
            end;
        false ->
            F = al_car(Cur),
            A = al_nth(0, F),
            B = al_nth(1, F),
            D = al_nth(2, F),
            case ((A =:= Atom) andalso
                (not (B =:= Atom)) andalso
                (D > BestD) andalso
                (xa_sb_get_val(B, Env) =:= i64) andalso
                ((BaseK + D) >= 0) andalso
                ((BaseK + D) =< MaxOff) andalso
                al_truthy(xa_air_rt_s_direct_p(Fs, B, Atom, (0 - D)))) of
                true -> xa_air_rt_s_eq_root(Fs, al_cdr(Cur), Atom, BaseK, MaxOff, Env, B, D);
                false -> xa_air_rt_s_eq_root(Fs, al_cdr(Cur), Atom, BaseK, MaxOff, Env, BestR, BestD)
            end
    end.

%% Splits a proven-in-bounds index expression into `('const . k)` or `(base-sym . off)` (with `0 <= off <= 65544 - w`),
%% canonicalizing linear offsets and exact equality aliases so nearby accesses share one `l.ptr.add` base pointer.
xa_air_rt_s_split_base_off(IdxSrc, ExtraOff, W, Env, Fs) ->
    L = xa_air_rt_s_lin(IdxSrc, Env, Fs),
    case (L =:= nil orelse L =:= []) of
        true -> nil;
        false ->
            Atom = al_car(L),
            K = (al_cdr(L) + ExtraOff),
            MaxOff = (65544 - W),
            case (Atom =:= xa_air_rt_s_zero()) of
                true -> case ((K >= 0) andalso ((K + W) =< 2147483647)) of
                    true -> al_cons(const, K);
                    false -> nil
                end;
                false -> case (xa_sb_get_val(Atom, Env) =:= i64) of
                    true -> Rr = xa_air_rt_s_eq_root(Fs, Fs, Atom, K, MaxOff, Env, nil, 0),
                    case ((al_cdr(Rr) >= 0) andalso (al_cdr(Rr) =< MaxOff)) of
                        true -> al_cons(al_sym(al_car(Rr)), al_cdr(Rr));
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Maps byte width 1/2/4/8 to its Alien-S v2 memory type symbol (`i8`/`i16`/`i32`/`i64`).
xa_air_rt_s_mem_sym(W) ->
    case (W == 1) of
        true -> i8;
        false -> case (W == 2) of
            true -> i16;
            false -> case (W == 4) of
                true -> i32;
                false -> i64
            end
        end
    end.

%% Maximum unsigned value for sub-64-bit store widths 1/2/4, or -1 for u64.
xa_air_rt_s_vmax(W) ->
    case (W == 1) of
        true -> 255;
        false -> case (W == 2) of
            true -> 65535;
            false -> case (W == 4) of
                true -> 4294967295;
                false -> -1
            end
        end
    end.

%% Single-node non-recursive check that expression `e` lies in `[0, vmax]` (literals, narrow reads, linear bounds).
xa_air_rt_s_val_atom_in_range_p(E, Vmax, Env, Fs) ->
    case (is_number(E) andalso (not is_float(E))) of
        true -> ((E >= 0) andalso (E =< Vmax));
        false -> case (not al_null(xa_air_rt_s_read_span(E, Env))) of
            true -> Rw = al_nth(3, xa_air_rt_s_read_span(E, Env)),
            ((Rw < 8) andalso ((xa_air_h2l_pow2_val_loop((8 * Rw), 1) - 1) =< Vmax));
            false -> L = xa_air_rt_s_lin(E, Env, Fs),
            Hi = case al_truthy(xa_air_rt_s_nonneg_p(Fs, L)) of
                true -> xa_air_rt_s_upper(E, Env, Fs);
                false -> nil
            end,
            ((not (Hi =:= nil orelse Hi =:= [])) andalso (Hi =< Vmax))
        end
    end.

%% Tail-recursive worklist proving every `(expr vmax fs)` obligation in `stk` lies in `[0, vmax]` (`vmax = 2^k - 1`).
xa_air_rt_s_val_range_loop(Stk, Env, Fuel) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> true;
        false -> case (Fuel =< 0) of
            true -> nil;
            false -> It = al_car(Stk),
            Rest = al_cdr(Stk),
            E = al_nth(0, It),
            Vmax = al_nth(1, It),
            Fs = al_nth(2, It),
            case (Vmax < 0) of
                true -> nil;
                false -> case al_truthy(xa_air_rt_s_val_atom_in_range_p(E, Vmax, Env, Fs)) of
                    true -> xa_air_rt_s_val_range_loop(Rest, Env, al_wrap((Fuel - 1)));
                    false -> case (al_truthy(xa_air_rt_s_form_p(E, 3)) andalso (al_car(E) =:= 'bit-and')) of
                        true -> case (al_truthy(xa_air_rt_s_val_atom_in_range_p(al_nth(1, E), Vmax, Env, Fs)) orelse
                            al_truthy(xa_air_rt_s_val_atom_in_range_p(al_nth(2, E), Vmax, Env, Fs))) of
                            true -> xa_air_rt_s_val_range_loop(Rest, Env, al_wrap((Fuel - 1)));
                            false -> xa_air_rt_s_val_range_loop(al_cons([al_nth(2, E), Vmax, Fs], Rest), Env, al_wrap((Fuel - 1)))
                        end;
                        false -> case (al_truthy(xa_air_rt_s_form_p(E, 3)) andalso
                            ((al_car(E) =:= 'bit-or') orelse (al_car(E) =:= 'bit-xor'))) of
                            true -> xa_air_rt_s_val_range_loop(
                                [[al_nth(1, E), Vmax, Fs] | al_cons([al_nth(2, E), Vmax, Fs], Rest)],
                                Env,
                                al_wrap((Fuel - 1))
                            );
                            false -> case (al_truthy(xa_air_rt_s_form_p(E, 3)) andalso
                                (al_car(E) =:= shr) andalso
                                is_number(al_nth(2, E)) andalso
                                (not is_float(al_nth(2, E)))) of
                                true -> N = al_mod((al_mod(al_nth(2, E), 64) + 64), 64),
                                case ((N > 0) andalso ((xa_air_h2l_pow2_val_loop((64 - N), 1) - 1) =< Vmax)) of
                                    true -> xa_air_rt_s_val_range_loop(Rest, Env, al_wrap((Fuel - 1)));
                                    false -> case ((N > 0) andalso (N =< 30)) of
                                        true -> Hi = (((Vmax + 1) * xa_air_h2l_pow2_val_loop(N, 1)) - 1),
                                        xa_air_rt_s_val_range_loop(
                                            al_cons([
                                                al_nth(1, E),
                                                case (Hi > 9223372036854775807) of
                                                    true -> 9223372036854775807;
                                                    false -> Hi
                                                end,
                                                Fs
                                            ], Rest),
                                            Env,
                                            al_wrap((Fuel - 1))
                                        );
                                        false -> nil
                                    end
                                end;
                                false -> case (al_truthy(xa_air_rt_s_form_p(E, 4)) andalso (al_car(E) =:= 'if')) of
                                    true -> xa_air_rt_s_val_range_loop(
                                        [[al_nth(2, E), Vmax, xa_air_rt_s_cond_facts(al_nth(1, E), true, Env, Fs)] | al_cons([al_nth(3, E), Vmax, xa_air_rt_s_cond_facts(al_nth(1, E), nil, Env, Fs)], Rest)],
                                        Env,
                                        al_wrap((Fuel - 1))
                                    );
                                    false -> nil
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when expression `e` is statically proven to lie in `[0, vmax]` (with `vmax = 2^k - 1`), eliding `l.ugt`.
xa_air_rt_s_val_in_range_p(E, Vmax, Env, Fs, Fuel) ->
    xa_air_rt_s_val_range_loop([[E, Vmax, Fs]], Env, al_wrap((Fuel * 4))).

%% Emits a proven-in-bounds slice load, sharing `ptr+` base pointers across offsets and direct displacements for constants.
xa_air_rt_s_emit_elided_load(W, ExtraOff, Sl, IdxSrc, Idx, Env, Fs) ->
    Ptr = al_car(Sl),
    Slen = al_nth(1, Sl),
    Ms = xa_air_rt_s_mem_sym(W),
    Sp = xa_air_rt_s_split_base_off(IdxSrc, ExtraOff, W, Env, Fs),
    case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_car(Sp) =:= const)) of
        true -> Ld = [load, Ms, Ptr, al_cdr(Sp)],
        case (W == 8) of
            true -> Ld;
            false -> [zext, i64, Ld]
        end;
        false -> case ((W == 8) andalso (ExtraOff == 0)) of
            true -> [load, i64, Ptr, Idx];
            false -> case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_cdr(Sp) > 0)) of
                true -> ['xa-s-load-w', W, al_cdr(Sp), none, Ptr, Slen, al_car(Sp)];
                false -> case ((not (Sp =:= nil orelse Sp =:= [])) andalso ((W == 2) orelse (W == 4))) of
                    true -> [zext, i64, [load, Ms, ['ptr+', Ptr, al_car(Sp)], 0]];
                    false -> case (ExtraOff == 0) of
                        true -> case (W == 8) of
                            true -> [load, i64, Ptr, Idx];
                            false -> case (W == 1) of
                                true -> [zext, i64, [load, i8, Ptr, Idx]];
                                false -> ['xa-s-load-w', W, 0, none, Ptr, Slen, Idx]
                            end
                        end;
                        false -> ['xa-s-load-w', W, ExtraOff, none, Ptr, Slen, Idx]
                    end
                end
            end
        end
    end.

%% Emits a proven-in-bounds slice store, sharing `ptr+` base pointers and dropping `l.ugt` when value range is proven.
xa_air_rt_s_emit_elided_store(W, ExtraOff, Sl, IdxSrc, Idx, ValSrc, Val, Env, Fs) ->
    Ptr = al_car(Sl),
    Slen = al_nth(1, Sl),
    Ms = xa_air_rt_s_mem_sym(W),
    Vmax = xa_air_rt_s_vmax(W),
    LitOk = ((Vmax >= 0) andalso
        is_number(Val) andalso
        (not is_float(Val)) andalso
        (Val >= 0) andalso
        (Val =< Vmax)),
    ValOk = case (W == 8) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case LitOk of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xa_air_rt_s_val_in_range_p(ValSrc, Vmax, Env, Fs, 8)
            end
    end,
    Sp = xa_air_rt_s_split_base_off(IdxSrc, ExtraOff, W, Env, Fs),
    Vform = case (W == 8) of
        true -> Val;
        false -> [trunc, Ms, Val]
    end,
    case (al_truthy(ValOk) andalso (not (Sp =:= nil orelse Sp =:= [])) andalso (al_car(Sp) =:= const)) of
        true -> [store, Ms, Ptr, al_cdr(Sp), Vform];
        false -> case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_car(Sp) =:= const)) of
            true -> case (W == 1) of
                true -> ['xa-s-byte-put', none, Ptr, Slen, al_cdr(Sp), Val];
                false -> ['xa-s-put-w', W, 0, none, Ptr, Slen, al_cdr(Sp), Val]
            end;
            false -> case (((W == 8) orelse al_truthy(LitOk)) andalso
                (not (Sp =:= nil orelse Sp =:= [])) andalso
                (al_cdr(Sp) > 0)) of
                true -> ['xa-s-put-w', W, al_cdr(Sp), none, Ptr, Slen, al_car(Sp), Val];
                false -> case (al_truthy(ValOk) andalso
                    (not (Sp =:= nil orelse Sp =:= [])) andalso
                    ((al_cdr(Sp) > 0) orelse (W == 2) orelse (W == 4))) of
                    true -> [store, Ms, ['ptr+', Ptr, al_car(Sp)], al_cdr(Sp), Vform];
                    false -> case (al_truthy(ValOk) andalso (ExtraOff == 0) andalso ((W == 1) orelse (W == 8))) of
                        true -> [store, Ms, Ptr, Idx, Vform];
                        false -> case ((not (Sp =:= nil orelse Sp =:= [])) andalso (al_cdr(Sp) > 0)) of
                            true -> ['xa-s-put-w', W, al_cdr(Sp), none, Ptr, Slen, al_car(Sp), Val];
                            false -> case ((W == 1) andalso (ExtraOff == 0)) of
                                true -> ['xa-s-byte-put', none, Ptr, Slen, Idx, Val];
                                false -> ['xa-s-put-w', W, ExtraOff, none, Ptr, Slen, Idx, Val]
                            end
                        end
                    end
                end
            end
        end
    end.

%% Records proven natural base alignment (`2`, `4`, or `8` bytes) for slice `sl` only when `idx` is an integer literal
%% divisible by `w` (`idx mod w == 0`, so `(base | idx) & (w-1) == 0` / `(base + idx) & (w-1) == 0` strictly implies `base mod w == 0`).
xa_air_rt_s_add_mmio_align(Sl, Idx, W, Fs) ->
    case ((W >= 2) andalso is_number(Idx) andalso (not is_float(Idx)) andalso (al_mod(Idx, W) == 0)) of
        true ->
            N = al_str(al_nth(1, Sl)),
            Z = xa_air_rt_s_zero(),
            Fs1 = xa_air_rt_s_fact_add(Fs, ("xa-s-al2-" ++ N), Z, 0),
            Fs2 = case (W >= 4) of
                true -> xa_air_rt_s_fact_add(Fs1, ("xa-s-al4-" ++ N), Z, 0);
                false -> Fs1
            end,
            case (W == 8) of
                true -> xa_air_rt_s_fact_add(Fs2, ("xa-s-al8-" ++ N), Z, 0);
                false -> Fs2
            end;
        false -> Fs
    end.

%% True when `fs` already proves slice `sl` is naturally `w`-byte aligned and `idx` is an aligned constant offset.
xa_air_rt_s_mmio_aligned_p(Sl, Idx, W, Fs) ->
    case (W == 1) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_number(Idx) of
                true ->
                    case (not is_float(Idx)) of
                        true ->
                            case (al_mod(Idx, W) == 0) of
                                true ->
                                    xa_air_rt_s_direct_p(
                                        Fs,
                                        (case (W == 8) of
                                            true -> "xa-s-al8-";
                                            false -> case (W == 4) of
                                                true -> "xa-s-al4-";
                                                false -> "xa-s-al2-"
                                            end
                                        end ++ al_str(al_nth(1, Sl))),
                                        xa_air_rt_s_zero(),
                                        0
                                    );
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Describes a checked read as (slice index span width), or nil for a different expression.
xa_air_rt_s_read_span(E, Env) ->
    case (not (is_list(E) andalso E =/= [])) of
        true -> nil;
        false -> case al_truthy(xa_air_rt_s_form_p(E, 3)) of
            true -> Op = al_car(E),
            case (Op =:= at) of
                true -> [al_nth(1, E), al_nth(2, E), 1, 1];
                false -> case (Op =:= 'load-u16') of
                    true -> [al_nth(1, E), al_nth(2, E), 2, 2];
                    false -> case (Op =:= 'load-u32') of
                        true -> [al_nth(1, E), al_nth(2, E), 4, 4];
                        false -> case (Op =:= 'load-u64') of
                            true -> [al_nth(1, E), al_nth(2, E), 8, 8];
                            false -> case (Op =:= 'mmio-load-u8') of
                                true -> [al_nth(1, E), al_nth(2, E), 1, 1];
                                false -> case (Op =:= 'mmio-load-u16') of
                                    true -> [al_nth(1, E), al_nth(2, E), 2, 2];
                                    false -> case (Op =:= 'mmio-load-u32') of
                                        true -> [al_nth(1, E), al_nth(2, E), 4, 4];
                                        false -> case (Op =:= 'mmio-load-u64') of
                                            true -> [al_nth(1, E), al_nth(2, E), 8, 8];
                                            false -> case (Op =:= 'atomic-load-acq-u64') of
                                                true -> [al_nth(1, E), al_nth(2, E), 8, 8];
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end;
            false -> case ((al_car(E) =:= 'atomic-xadd-u64!') andalso al_truthy(xa_air_rt_s_form_p(E, 4))) of
                true -> [al_nth(1, E), al_nth(2, E), 8, 8];
                false -> case ((al_car(E) =:= 'atomic-cas-u64!') andalso al_truthy(xa_air_rt_s_form_p(E, 5))) of
                    true -> [al_nth(1, E), al_nth(2, E), 8, 8];
                    false -> case ((al_car(E) =:= 'field-get') andalso al_truthy(xa_air_rt_s_form_p(E, 5))) of
                        true -> Fld = xa_air_rt_s_lookup_field(al_nth(1, E), al_nth(2, E), Env),
                        [al_nth(3, E), al_nth(4, E), (al_nth(0, Fld) + al_nth(1, Fld)), al_nth(1, Fld)];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Learns the minimum length and index bounds on the continuation of a checked access.
%% Linearization uses entry facts; the caller ensures neither operand is shadowed in fs.
xa_air_rt_s_after_access(Sl, Index, Span, Env, Entry, Fs) ->
    N = al_str(al_nth(1, Sl)),
    Z = xa_air_rt_s_zero(),
    Idx = xa_air_rt_s_rel_lin(Index, Env, Entry),
    Next = xa_air_rt_s_fact_add(Fs, Z, N, (0 - Span)),
    case (Idx =:= nil orelse Idx =:= []) of
        true -> Next;
        false ->
            xa_air_rt_s_fact_add(
                xa_air_rt_s_fact_add(Next, Z, al_car(Idx), al_cdr(Idx)),
                al_car(Idx),
                N,
                (0 - (al_cdr(Idx) + Span))
            )
    end.

%% Worklist walk learning bounds and MMIO alignment from strictly evaluated checked reads (never into if/and/or).
xa_air_rt_s_after_read_loop(Stk, Env, Entry, Fs) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Fs;
        false ->
            E = al_car(Stk),
            Rest = al_cdr(Stk),
            Span = xa_air_rt_s_read_span(E, Env),
            case (not (Span =:= nil orelse Span =:= [])) of
                true -> Sl = xa_air_rt_s_slice(al_car(Span), Env),
                Op = al_car(E),
                Fs1 = xa_air_rt_s_after_access(Sl, al_nth(1, Span), al_nth(2, Span), Env, Entry, Fs),
                Fs2 = case (Op =:= 'mmio-load-u16') of
                    true -> xa_air_rt_s_add_mmio_align(Sl, al_nth(1, Span), 2, Fs1);
                    false -> case (Op =:= 'mmio-load-u32') of
                        true -> xa_air_rt_s_add_mmio_align(Sl, al_nth(1, Span), 4, Fs1);
                        false -> case ((Op =:= 'mmio-load-u64') orelse
                            (Op =:= 'atomic-load-acq-u64') orelse
                            (Op =:= 'atomic-xadd-u64!') orelse
                            (Op =:= 'atomic-cas-u64!')) of
                            true -> xa_air_rt_s_add_mmio_align(Sl, al_nth(1, Span), 8, Fs1);
                            false -> Fs1
                        end
                    end
                end,
                xa_air_rt_s_after_read_loop(al_cons(al_nth(1, Span), Rest), Env, Entry, Fs2);
                false -> case ((is_list(E) andalso E =/= []) andalso al_truthy(xa_air_proper_list_p(E))) of
                    true -> Op_1 = al_car(E),
                    N = xa_list_len(E),
                    case ((N =:= 2) andalso al_truthy(xa_air_rt_s_unop_p(Op_1))) of
                        true -> xa_air_rt_s_after_read_loop(al_cons(al_nth(1, E), Rest), Env, Entry, Fs);
                        false -> case ((N =:= 3) andalso
                            (al_truthy(xa_air_rt_s_binop_p(Op_1)) orelse al_truthy(xa_air_rt_s_shift_p(Op_1)))) of
                            true -> xa_air_rt_s_after_read_loop([al_nth(1, E) | al_cons(al_nth(2, E), Rest)], Env, Entry, Fs);
                            false -> xa_air_rt_s_after_read_loop(Rest, Env, Entry, Fs)
                        end
                    end;
                    false -> xa_air_rt_s_after_read_loop(Rest, Env, Entry, Fs)
                end
            end
    end.

%% Learn from strictly evaluated checked reads (and MMIO alignment), never from unchecked or conditional subexpressions.
xa_air_rt_s_after_read(E, Env, Entry, Fs) ->
    xa_air_rt_s_after_read_loop([E], Env, Entry, Fs).

%% Expands sequential let* scalar bindings left-to-right, returning (bindings env facts names).
xa_air_rt_s_bindings(Bs, Env, Fs, Acc, Names) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [lists:reverse(Acc), Env, Fs, Names];
        false ->
            B = al_car(Bs),
            Valid = case (al_truthy(xa_air_rt_s_form_p(B, 3)) andalso (al_nth(1, B) =:= i64)) of
                true -> true;
                false -> error("Alien-S: expected (name i64 initializer)")
            end,
            Nm = xa_air_rt_s_name(al_car(B)),
            E = al_nth(2, B),
            Init = xa_air_rt_s_expr(E, i64, Env, Fs),
            xa_air_rt_s_bindings(
                al_cdr(Bs),
                xa_sb_put(Nm, i64, Env),
                xa_air_rt_s_assign(xa_air_rt_s_after_read(E, Env, Fs, Fs), Nm, E, Env),
                al_cons([al_car(B), i64, Init], Acc),
                al_cons(Nm, Names)
            )
    end.

%% Expand parallel let bindings in outer-env, rejecting duplicate names in the same binding list.
%% Initializers expand under the entry facts fs0 (they read the outer scope); fs accumulates the bindings.
%% Returns (bindings body-env facts names); an initializer naming an earlier sibling records no facts.
xa_air_rt_s_let_bindings(Bs, OuterEnv, BodyEnv, Fs0, Fs, Seen, Acc, Syms) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [lists:reverse(Acc), BodyEnv, Fs, xa_air_rt_s_sym_names(Syms, nil)];
        false ->
            B = al_car(Bs),
            Valid = case (al_truthy(xa_air_rt_s_form_p(B, 3)) andalso (al_nth(1, B) =:= i64)) of
                true -> true;
                false -> error("Alien-S: expected (name i64 initializer)")
            end,
            Nm = xa_air_rt_s_name(al_car(B)),
            Dup = case al_null(xa_sb_get(Nm, Seen)) of
                true -> true;
                false -> error(("Alien-S: duplicate let binding " ++ Nm))
            end,
            E = al_nth(2, B),
            Init = xa_air_rt_s_expr(E, i64, OuterEnv, Fs0),
            Fs1 = case al_truthy(xa_air_rt_s_mentions_p([E], Syms)) of
                true -> xa_air_rt_s_elim(Fs, Nm);
                false -> xa_air_rt_s_assign(xa_air_rt_s_after_read(E, OuterEnv, Fs0, Fs), Nm, E, OuterEnv)
            end,
            xa_air_rt_s_let_bindings(
                al_cdr(Bs),
                OuterEnv,
                xa_sb_put(Nm, i64, BodyEnv),
                Fs0,
                Fs1,
                xa_sb_put(Nm, true, Seen),
                al_cons([al_car(B), i64, Init], Acc),
                al_cons(al_car(B), Syms)
            )
    end.

%% Converts bound symbols to their name strings.
xa_air_rt_s_sym_names(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xa_air_rt_s_sym_names(al_cdr(Syms), al_cons(al_str(al_car(Syms)), Acc))
    end.

%% Expands statements in order, threading facts; returns (stmts facts exits brk).
%% After a statement that never falls through, the rest is unreachable and keeps the earlier facts.
xa_air_rt_s_stmts(Xs, Env, Fs, Brk, Acc, Exits) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc), Fs, Exits, Brk];
        false ->
            Ys = xa_air_rt_s_bl_ret_pair(Xs, Env),
            R = xa_air_rt_s_stmt(al_car(Ys), Env, Fs, Brk),
            xa_air_rt_s_stmts(
                al_cdr(Ys),
                Env,
                case al_truthy(al_nth(2, R)) of
                    true -> Fs;
                    false -> al_nth(1, R)
                end,
                al_nth(3, R),
                al_cons(al_nth(0, R), Acc),
                case Exits of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_nth(2, R) end
            )
    end.

%% Expands a let/let* body and leaves its scope: facts about the bound names are forgotten (also at breaks inside).
xa_air_rt_s_scope(Head, B, Body, Brk) ->
    R = xa_air_rt_s_stmts(Body, al_nth(1, B), al_nth(2, B), Brk, nil, nil),
    Names = al_nth(3, B),
    [
        [Head | al_cons(al_nth(0, B), al_nth(0, R))],
        xa_air_rt_s_elim_all(al_nth(1, R), Names),
        al_nth(2, R),
        xa_air_rt_s_brk_elim(al_nth(3, R), Brk, Names, nil)
    ].

%% Expands one if arm as a single statement, returning (stmt facts exits brk) like xa-air-rt-s-stmt.
xa_air_rt_s_arm(X, Env, Fs, Brk) ->
    R = xa_air_rt_s_stmts([X], Env, Fs, Brk, nil, nil),
    [al_car(al_nth(0, R)), al_nth(1, R), al_nth(2, R), al_nth(3, R)].

%% Returns `(i-sym k bound-form bound-atom)` when `c` is `(<=|< (+ i K) bound)` (or `(+ K i)`) with `1 <= K <= 4096`
%% and loop-invariant `i64` `bound` (local symbol or `(len s)`), else `nil`.
% local
xa_air_rt_s_match_add_cmp(C, Env, Assigned) ->
    case (not (al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        ((al_car(C) =:= '<=') orelse (al_car(C) =:= '<')) andalso
        al_truthy(xa_air_rt_s_form_p(al_nth(1, C), 3)) andalso
        (al_car(al_nth(1, C)) =:= '+'))) of
        true -> nil;
        false ->
            Lhs = al_nth(1, C),
            Rhs = al_nth(2, C),
            A = al_nth(1, Lhs),
            B = al_nth(2, Lhs),
            Ik = case (is_atom(A) andalso
                (xa_air_rt_s_binding(A, Env) =:= i64) andalso
                is_number(B) andalso
                (not is_float(B)) andalso
                (B >= 1) andalso
                (B =< 4096)) of
                true -> al_cons(A, B);
                false -> case (is_atom(B) andalso
                    (xa_air_rt_s_binding(B, Env) =:= i64) andalso
                    is_number(A) andalso
                    (not is_float(A)) andalso
                    (A >= 1) andalso
                    (A =< 4096)) of
                    true -> al_cons(B, A);
                    false -> nil
                end
            end,
            case (Ik =:= nil orelse Ik =:= []) of
                true -> nil;
                false ->
                    Bat = case (is_atom(Rhs) andalso
                        (xa_air_rt_s_binding(Rhs, Env) =:= i64) andalso
                        (not al_truthy(xa_air_rt_in_list_p(al_str(Rhs), Assigned)))) of
                        true -> al_str(Rhs);
                        false -> case (al_truthy(xa_air_rt_s_form_p(Rhs, 2)) andalso
                            (al_car(Rhs) =:= len) andalso
                            is_atom(al_nth(1, Rhs))) of
                            true -> E = xa_sb_get(al_str(al_nth(1, Rhs)), Env),
                            case ((not (E =:= nil orelse E =:= [])) andalso al_pairp(al_cdr(E))) of
                                true -> al_str(al_nth(1, al_cdr(E)));
                                false -> nil
                            end;
                            false -> nil
                        end
                    end,
                    case (Bat =:= nil orelse Bat =:= []) of
                        true -> nil;
                        false -> [al_car(Ik), al_cdr(Ik), Rhs, Bat]
                    end
            end
    end.

%% Rewrites `(<=|< (+ i K) bound)` to `(<=|< i (- bound K))` when `fs` proves neither `i + K` nor `bound - K` wraps.
% local
xa_air_rt_s_rewrite_add_cmp(C, Env, Fs, Assigned) ->
    M = xa_air_rt_s_match_add_cmp(C, Env, Assigned),
    case ((not (M =:= nil orelse M =:= [])) andalso
        al_truthy(xa_air_rt_s_room_p(Fs, al_str(al_nth(0, M)), al_nth(1, M))) andalso
        al_truthy(xa_air_rt_s_room_p(Fs, al_nth(3, M), (0 - al_nth(1, M))))) of
        true -> [al_car(C), al_nth(0, M), ['-', al_nth(2, M), al_nth(1, M)]];
        false -> C
    end.

%% Expands a while loop: candidate invariants that fail at the end of the body are dropped and the body re-expanded.
xa_air_rt_s_while_fix(X, Env, Base, Cands, Brk, Assigned) ->
    Head = xa_air_rt_s_fact_add_all(Base, Cands),
    C0 = xa_air_rt_s_rewrite_add_cmp(xa_air_rt_s_fold_and(al_nth(1, X), Env, Head), Env, Head, Assigned),
    C = xa_air_rt_s_expr(C0, bool, Env, Head),
    R = xa_air_rt_s_stmts(
        al_cdr(al_cdr(X)),
        Env,
        xa_air_rt_s_cond_facts(al_nth(1, X), true, Env, Head),
        nil,
        nil,
        nil
    ),
    Kept = case al_truthy(al_nth(2, R)) of
        true -> Cands;
        false -> xa_air_rt_s_provable(al_nth(1, R), Cands, nil)
    end,
    case (xa_list_len(Kept) < xa_list_len(Cands)) of
        true -> xa_air_rt_s_while_fix(X, Env, Base, Kept, Brk, Assigned);
        false ->
            [
                [while | al_cons(C, al_nth(0, R))],
                xa_air_rt_s_join_all(al_nth(3, R), xa_air_rt_s_cond_facts(al_nth(1, X), nil, Env, Head)),
                nil,
                Brk
            ]
    end.

%% Expands a checked aligned 64-bit atomic slice op (`atomic-load-acq-u64`, `atomic-store-rel-u64!`,
%% `atomic-cas-u64!`, `atomic-xadd-u64!`), reusing BCE bounds mode and proven 8-byte alignment facts from `fs`.
xa_air_rt_s_atomic_form(X, Env, Fs) ->
    Op = al_car(X),
    IsLd = (Op =:= 'atomic-load-acq-u64'),
    Sl = case al_truthy(IsLd) of
        true -> xa_air_rt_s_slice(al_nth(1, X), Env);
        false -> xa_air_rt_s_mut_slice(al_nth(1, X), Env)
    end,
    Mode = xa_air_rt_s_check_mode(al_nth(2, X), Sl, 8, Env, Fs),
    Idx = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
    AlP = xa_air_rt_s_mmio_aligned_p(Sl, Idx, 8, Fs),
    Tag = al_cons(AlP, Mode),
    BaseArgs = [Tag, al_car(Sl), al_nth(1, Sl), al_nth(3, Sl), Idx],
    case al_truthy(IsLd) of
        true -> case (al_truthy(AlP) andalso (Mode =:= none)) of
            true -> ['load-acq', i64, al_car(Sl), Idx];
            false -> al_cons('xa-s-atomic-load', BaseArgs)
        end;
        false -> case (Op =:= 'atomic-store-rel-u64!') of
            true -> Val = xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs),
            case (al_truthy(AlP) andalso (Mode =:= none)) of
                true -> ['store-rel', i64, al_car(Sl), Idx, Val];
                false -> al_cons('xa-s-atomic-store', (BaseArgs ++ [Val]))
            end;
            false -> case (Op =:= 'atomic-xadd-u64!') of
                true -> Delta = xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs),
                case (al_truthy(AlP) andalso (Mode =:= none)) of
                    true -> [xadd, i64, al_car(Sl), Idx, Delta];
                    false -> al_cons('xa-s-atomic-xadd', (BaseArgs ++ [Delta]))
                end;
                false -> Exp = xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs),
                Des = xa_air_rt_s_expr(al_nth(4, X), i64, Env, Fs),
                al_cons('xa-s-atomic-cas', (BaseArgs ++ [Exp, Des]))
            end
        end
    end.

%% Keeps the slice's raw ABI base for alignment and selects residual bounds mode from `fs`.
%% Emits a direct volatile load when bounds and natural base+offset alignment are already proven in `fs`.
xa_air_rt_s_mmio_form(X, Env, Fs, WriteP) ->
    Op = al_car(X),
    W = case ((Op =:= 'mmio-load-u8') orelse (Op =:= 'mmio-put-u8!')) of
        true -> 1;
        false -> case ((Op =:= 'mmio-load-u16') orelse (Op =:= 'mmio-put-u16!')) of
            true -> 2;
            false -> case ((Op =:= 'mmio-load-u32') orelse (Op =:= 'mmio-put-u32!')) of
                true -> 4;
                false -> 8
            end
        end
    end,
    Sl = case al_truthy(WriteP) of
        true -> xa_air_rt_s_mut_slice(al_nth(1, X), Env);
        false -> xa_air_rt_s_slice(al_nth(1, X), Env)
    end,
    Mode = xa_air_rt_s_check_mode(al_nth(2, X), Sl, W, Env, Fs),
    Idx = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
    Args = [al_cons(W, Mode), al_car(Sl), al_nth(1, Sl), al_nth(3, Sl), Idx],
    case al_truthy(WriteP) of
        true -> al_cons('xa-s-mmio-put', (Args ++ [xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs)]));
        false -> case ((Mode =:= none) andalso al_truthy(xa_air_rt_s_mmio_aligned_p(Sl, Idx, W, Fs))) of
            true -> case (W == 8) of
                true -> ['load-vol', i64, al_car(Sl), Idx];
                false -> [zext, i64, ['load-vol', xa_air_rt_s_mem_sym(W), al_car(Sl), Idx]]
            end;
            false -> al_cons('xa-s-mmio-load', Args)
        end
    end.

%% Typechecks and expands one statement; returns (stmt facts exits brk), where brk lists break-point facts
%% of the innermost while (or is 'none outside loops) and exits is true when control never falls through.
xa_air_rt_s_stmt(X, Env, Fs, Brk) ->
    case (not ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X)))) of
        true -> error("Alien-S: expected a statement");
        false ->
            Op = al_car(X),
            N = xa_list_len(X),
            case ((Op =:= return) andalso (N =:= 2)) of
                true -> [[ret, xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs)], Fs, true, Brk];
                false -> case ((Op =:= 'set!') andalso (N =:= 3)) of
                    true -> V = al_nth(1, X),
                    case (xa_air_rt_s_binding(V, Env) =:= i64) of
                        true ->
                            [
                                ['set!', V, xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs)],
                                xa_air_rt_s_assign(xa_air_rt_s_after_read(al_nth(2, X), Env, Fs, Fs), al_str(V), al_nth(2, X), Env),
                                nil,
                                Brk
                            ];
                        false -> error("Alien-S: slice parameters cannot be assigned")
                    end;
                    false -> case ((Op =:= 'put!') andalso (N =:= 4)) of
                        true -> Sl = xa_air_rt_s_mut_slice(al_nth(1, X), Env),
                        Idx = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                        Fs1 = xa_air_rt_s_after_read(al_nth(2, X), Env, Fs, Fs),
                        Val = xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs1),
                        Fs2 = xa_air_rt_s_after_read(al_nth(3, X), Env, Fs1, Fs1),
                        Mode = xa_air_rt_s_check_mode(al_nth(2, X), Sl, 1, Env, Fs1),
                        [
                            case (Mode =:= none) of
                                true -> xa_air_rt_s_emit_elided_store(1, 0, Sl, al_nth(2, X), Idx, al_nth(3, X), Val, Env, Fs1);
                                false -> ['xa-s-byte-put', Mode, al_car(Sl), al_nth(1, Sl), Idx, Val]
                            end,
                            xa_air_rt_s_after_access(Sl, al_nth(2, X), 1, Env, Fs2, Fs2),
                            nil,
                            Brk
                        ];
                        false -> case (((Op =:= 'put-u16!') orelse (Op =:= 'put-u32!') orelse (Op =:= 'put-u64!')) andalso (N =:= 4)) of
                            true -> W = case (Op =:= 'put-u16!') of
                                true -> 2;
                                false -> case (Op =:= 'put-u32!') of
                                    true -> 4;
                                    false -> 8
                                end
                            end,
                            Sl_1 = xa_air_rt_s_mut_slice(al_nth(1, X), Env),
                            Idx_1 = xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs),
                            Fs1_1 = xa_air_rt_s_after_read(al_nth(2, X), Env, Fs, Fs),
                            Val_1 = xa_air_rt_s_expr(al_nth(3, X), i64, Env, Fs1_1),
                            Fs2_1 = xa_air_rt_s_after_read(al_nth(3, X), Env, Fs1_1, Fs1_1),
                            Mode_1 = xa_air_rt_s_check_mode(al_nth(2, X), Sl_1, W, Env, Fs1_1),
                            [
                                case (Mode_1 =:= none) of
                                    true -> xa_air_rt_s_emit_elided_store(W, 0, Sl_1, al_nth(2, X), Idx_1, al_nth(3, X), Val_1, Env, Fs1_1);
                                    false -> ['xa-s-put-w', W, 0, Mode_1, al_car(Sl_1), al_nth(1, Sl_1), Idx_1, Val_1]
                                end,
                                xa_air_rt_s_after_access(Sl_1, al_nth(2, X), W, Env, Fs2_1, Fs2_1),
                                nil,
                                Brk
                            ];
                            false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['mmio-put-u8!', 'mmio-put-u16!', 'mmio-put-u32!', 'mmio-put-u64!'])) andalso
                                (N =:= 4)) of
                                true -> W_1 = case (Op =:= 'mmio-put-u8!') of
                                    true -> 1;
                                    false -> case (Op =:= 'mmio-put-u16!') of
                                        true -> 2;
                                        false -> case (Op =:= 'mmio-put-u32!') of
                                            true -> 4;
                                            false -> 8
                                        end
                                    end
                                end,
                                Sl_2 = xa_air_rt_s_mut_slice(al_nth(1, X), Env),
                                [
                                    xa_air_rt_s_mmio_form(X, Env, Fs, true),
                                    xa_air_rt_s_add_mmio_align(
                                        Sl_2,
                                        al_nth(2, X),
                                        W_1,
                                        xa_air_rt_s_after_access(Sl_2, al_nth(2, X), W_1, Env, Fs, Fs)
                                    ),
                                    nil,
                                    Brk
                                ];
                                false -> case al_truthy(xa_air_rt_s_isa_stmt_p(Op)) of
                                    true -> [xa_air_rt_s_expand_isa_stmt(X, Env, Fs), Fs, nil, Brk];
                                    false -> case ((Op =:= 'let-mv') andalso (N >= 4) andalso al_truthy(xa_air_proper_list_p(al_nth(1, X)))) of
                                        true -> xa_air_rt_s_expand_let_mv(X, Env, Fs, Brk);
                                        false -> case ((((Op =:= 'atomic-store-rel-u64!') orelse (Op =:= 'atomic-xadd-u64!')) andalso (N =:= 4)) orelse
                                            ((Op =:= 'atomic-cas-u64!') andalso (N =:= 5))) of
                                            true -> Sl_3 = xa_air_rt_s_mut_slice(al_nth(1, X), Env),
                                            [
                                                xa_air_rt_s_atomic_form(X, Env, Fs),
                                                xa_air_rt_s_add_mmio_align(
                                                    Sl_3,
                                                    al_nth(2, X),
                                                    8,
                                                    xa_air_rt_s_after_access(Sl_3, al_nth(2, X), 8, Env, Fs, Fs)
                                                ),
                                                nil,
                                                Brk
                                            ];
                                            false -> case ((N =:= 1) andalso al_truthy(xa_air_rt_in_list_p(Op, ['fence-acq', 'fence-rel', 'fence-seq']))) of
                                                true -> [
                                                    [
                                                        fence,
                                                        case (Op =:= 'fence-acq') of
                                                            true -> 'io-acq';
                                                            false -> case (Op =:= 'fence-rel') of
                                                                true -> 'io-rel';
                                                                false -> 'io-seq'
                                                            end
                                                        end
                                                    ],
                                                    Fs,
                                                    nil,
                                                    Brk
                                                ];
                                                false -> case ((Op =:= 'field-put!') andalso (N =:= 6)) of
                                                    true -> Fld = xa_air_rt_s_lookup_field(al_nth(1, X), al_nth(2, X), Env),
                                                    Off = al_nth(0, Fld),
                                                    W_2 = al_nth(1, Fld),
                                                    Sl_4 = xa_air_rt_s_mut_slice(al_nth(3, X), Env),
                                                    Idx_2 = xa_air_rt_s_expr(al_nth(4, X), i64, Env, Fs),
                                                    Fs1_2 = xa_air_rt_s_after_read(al_nth(4, X), Env, Fs, Fs),
                                                    Val_2 = xa_air_rt_s_expr(al_nth(5, X), i64, Env, Fs1_2),
                                                    Fs2_2 = xa_air_rt_s_after_read(al_nth(5, X), Env, Fs1_2, Fs1_2),
                                                    Mode_2 = xa_air_rt_s_check_mode(al_nth(4, X), Sl_4, (Off + W_2), Env, Fs1_2),
                                                    [
                                                        case (Mode_2 =:= none) of
                                                            true -> xa_air_rt_s_emit_elided_store(W_2, Off, Sl_4, al_nth(4, X), Idx_2, al_nth(5, X), Val_2, Env, Fs1_2);
                                                            false -> ['xa-s-put-w', W_2, Off, Mode_2, al_car(Sl_4), al_nth(1, Sl_4), Idx_2, Val_2]
                                                        end,
                                                        xa_air_rt_s_after_access(Sl_4, al_nth(4, X), (Off + W_2), Env, Fs2_2, Fs2_2),
                                                        nil,
                                                        Brk
                                                    ];
                                                    false -> case ((Op =:= break) andalso (N =:= 1)) of
                                                        true -> case (Brk =:= none) of
                                                            true -> error("Alien-S: break outside while");
                                                            false -> [[break], Fs, true, al_cons(Fs, Brk)]
                                                        end;
                                                        false -> case ((Op =:= 'let') andalso (N >= 3) andalso al_truthy(xa_air_proper_list_p(al_nth(1, X)))) of
                                                            true -> xa_air_rt_s_scope(
                                                                'let',
                                                                xa_air_rt_s_let_bindings(al_nth(1, X), Env, Env, Fs, Fs, #{}, nil, nil),
                                                                al_cdr(al_cdr(X)),
                                                                Brk
                                                            );
                                                            false -> case ((Op =:= 'let*') andalso (N >= 3) andalso al_truthy(xa_air_proper_list_p(al_nth(1, X)))) of
                                                                true -> xa_air_rt_s_scope(
                                                                    'let*',
                                                                    xa_air_rt_s_bindings(al_nth(1, X), Env, Fs, nil, nil),
                                                                    al_cdr(al_cdr(X)),
                                                                    Brk
                                                                );
                                                                false -> case ((Op =:= 'if') andalso ((N =:= 3) orelse (N =:= 4))) of
                                                                    true -> C = xa_air_rt_s_expr(xa_air_rt_s_fold_cond(al_nth(1, X), Env, Fs), bool, Env, Fs),
                                                                    Rt = xa_air_rt_s_arm(al_nth(2, X), Env, xa_air_rt_s_cond_facts(al_nth(1, X), true, Env, Fs), Brk),
                                                                    Fe = xa_air_rt_s_cond_facts(al_nth(1, X), nil, Env, Fs),
                                                                    Re = case (N =:= 4) of
                                                                        true -> xa_air_rt_s_arm(al_nth(3, X), Env, Fe, al_nth(3, Rt));
                                                                        false -> [nil, Fe, nil, al_nth(3, Rt)]
                                                                    end,
                                                                    Ext = al_nth(2, Rt),
                                                                    Exe = al_nth(2, Re),
                                                                    [
                                                                        xa_air_rt_s_emit_if_fused(C, al_nth(0, Rt), al_nth(0, Re), (N =:= 4)),
                                                                        case (al_truthy(Ext) andalso al_truthy(Exe)) of
                                                                            true -> Fs;
                                                                            false -> case al_truthy(Ext) of
                                                                                true -> al_nth(1, Re);
                                                                                false -> case al_truthy(Exe) of
                                                                                    true -> al_nth(1, Rt);
                                                                                    false -> xa_air_rt_s_join(al_nth(1, Rt), al_nth(1, Re))
                                                                                end
                                                                            end
                                                                        end,
                                                                        case al_truthy(Ext) of true -> Exe; false -> nil end,
                                                                        al_nth(3, Re)
                                                                    ];
                                                                    false -> case ((Op =:= while) andalso (N >= 3)) of
                                                                        true -> xa_air_rt_s_while(X, Env, Fs, Brk);
                                                                        false -> case (Op =:= progn) of
                                                                            true -> R = xa_air_rt_s_stmts(al_cdr(X), Env, Fs, Brk, nil, nil),
                                                                            [al_cons(progn, al_nth(0, R)), al_nth(1, R), al_nth(2, R), al_nth(3, R)];
                                                                            false -> error("Alien-S: unsupported statement or wrong operand count")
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

%% True when x is an integer literal in the i64 range (the only literals xa-air-rt-s-expr-type accepts).
xa_air_rt_s_i64_lit_p(X) ->
    (is_number(X) andalso
        (not is_float(X)) andalso
        (X >= -9223372036854775808) andalso
        (X =< 9223372036854775807)).

%% True when x is an integer literal or an i64 local: an operand that costs nothing to evaluate and cannot trap.
xa_air_rt_s_bl_atom_p(X, Env) ->
    case is_number(X) of
        true -> xa_air_rt_s_i64_lit_p(X);
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
            true -> E = xa_sb_get(al_str(X), Env),
            ((not (E =:= nil orelse E =:= [])) andalso (al_cdr(E) =:= i64));
            false -> nil
        end
    end.

%% True when x is an atom or one total ALU operation over atoms (no slice access or call, so evaluating it never traps).
xa_air_rt_s_bl_term_p(X, Env) ->
    case al_truthy(xa_air_rt_s_bl_atom_p(X, Env)) of
        true -> true;
        false -> case (al_truthy(xa_air_rt_s_form_p(X, 2)) andalso al_truthy(xa_air_rt_s_unop_p(al_car(X)))) of
            true -> xa_air_rt_s_bl_atom_p(al_nth(1, X), Env);
            false -> case (al_truthy(xa_air_rt_s_form_p(X, 3)) andalso
                (al_truthy(xa_air_rt_in_list_p(al_car(X), ['+', '-', '*', 'bit-and', 'bit-or', 'bit-xor'])) orelse
                    al_truthy(xa_air_rt_s_shift_p(al_car(X))))) of
                true -> case al_truthy(xa_air_rt_s_bl_atom_p(al_nth(1, X), Env)) of
                    true ->
                        xa_air_rt_s_bl_atom_p(al_nth(2, X), Env);
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Worklist check for xa-air-rt-s-bl-cond-p: k counts the comparisons seen so far (at most 4 are eager).
xa_air_rt_s_bl_cond_loop(Stk, Env, K) ->
    case (K > 4) of
        true -> nil;
        false -> case (Stk =:= nil orelse Stk =:= []) of
            true -> true;
            false -> C = al_car(Stk),
            case (not ((is_list(C) andalso C =/= []) andalso al_truthy(xa_air_proper_list_p(C)))) of
                true -> nil;
                false -> case ((al_car(C) =:= 'not') andalso al_truthy(xa_air_rt_s_form_p(C, 2))) of
                    true -> xa_air_rt_s_bl_cond_loop(al_cons(al_nth(1, C), al_cdr(Stk)), Env, K);
                    false -> case (((al_car(C) =:= 'and') orelse (al_car(C) =:= 'or')) andalso (xa_list_len(C) >= 2)) of
                        true -> xa_air_rt_s_bl_cond_loop(xa_append_fast(al_cdr(C), al_cdr(Stk)), Env, K);
                        false -> case (al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
                            al_truthy(xa_air_rt_in_list_p(al_car(C), ['<', '<=', '>', '>=', '=', '!=', 'u<', 'u<=', 'u>', 'u>=']))) of
                            true -> case al_truthy(xa_air_rt_s_bl_term_p(al_nth(1, C), Env)) of
                                true ->
                                    case al_truthy(xa_air_rt_s_bl_term_p(al_nth(2, C), Env)) of
                                        true ->
                                            xa_air_rt_s_bl_cond_loop(al_cdr(Stk), Env, al_wrap((K + 1)));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% True when condition c is at most 4 comparisons of trap-free terms joined by and/or/not, so evaluating all of it
%% eagerly (no short circuit) has the same result and no effect.
xa_air_rt_s_bl_cond_p(C, Env) ->
    xa_air_rt_s_bl_cond_loop([C], Env, 0).

%% The comparison that holds exactly when `(op a b)` does not.
xa_air_rt_s_neg_cmp(Op) ->
    case (Op =:= '<') of
        true -> '>=';
        false -> case (Op =:= '>=') of
            true -> '<';
            false -> case (Op =:= '>') of
                true -> '<=';
                false -> case (Op =:= '<=') of
                    true -> '>';
                    false -> case (Op =:= '=') of
                        true -> '!=';
                        false -> case (Op =:= '!=') of
                            true -> '=';
                            false -> case (Op =:= 'u<') of
                                true -> 'u>=';
                                false -> case (Op =:= 'u>=') of
                                    true -> 'u<';
                                    false -> case (Op =:= 'u>') of
                                        true -> 'u<=';
                                        false -> 'u>'
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Expands an eager condition (xa-air-rt-s-bl-cond-p) to an i64 that is 1 when c evaluates to pol and 0 otherwise:
%% each comparison (negated for pol false) becomes a zext bit and and/or become bitwise and/or (De Morgan).
xa_air_rt_s_bl_bits(C, Pol, Env, Fs) ->
    Op = al_car(C),
    case (Op =:= 'not') of
        true -> xa_air_rt_s_bl_bits(al_nth(1, C), (not al_truthy(Pol)), Env, Fs);
        false -> case ((Op =:= 'and') orelse (Op =:= 'or')) of
            true -> Bits = xa_air_rt_s_bl_bits_args(al_cdr(C), Pol, Env, Fs, nil),
            xa_air_rt_s_bl_fold(
                case ((Op =:= 'and') =:= Pol) of
                    true -> 'and';
                    false -> 'or'
                end,
                al_car(Bits),
                al_cdr(Bits)
            );
            false -> [
                zext,
                i64,
                xa_air_rt_s_expr(
                    case al_truthy(Pol) of
                        true -> C;
                        false -> [xa_air_rt_s_neg_cmp(Op), al_nth(1, C), al_nth(2, C)]
                    end,
                    bool,
                    Env,
                    Fs
                )
            ]
        end
    end.

%% Folds expanded 0/1 operands into nested binary bitwise `(op (op a b) c)` forms (a single operand is itself).
xa_air_rt_s_bl_fold(Op, Acc, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_rt_s_bl_fold(Op, [Op, Acc, al_car(Xs)], al_cdr(Xs))
    end.

%% Expands each operand of an eager and/or with xa-air-rt-s-bl-bits.
xa_air_rt_s_bl_bits_args(Xs, Pol, Env, Fs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_s_bl_bits_args(
                al_cdr(Xs),
                Pol,
                Env,
                Fs,
                al_cons(xa_air_rt_s_bl_bits(al_car(Xs), Pol, Env, Fs), Acc)
            )
    end.

%% Branch-free `(if c a b)` for eager `c`: handles `{0, 2^k}` on all leaves, and `{-1, 1}` / 3-way `(-1, 1, 0)` on module leaves.
xa_air_rt_s_bl_if(C, A, B, Env, Fs) ->
    case (not al_truthy(xa_air_rt_s_bl_cond_p(C, Env))) of
        true -> nil;
        false -> case ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
            (A =:= -1) andalso
            al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
            (al_car(C) =:= '<') andalso
            al_truthy(xa_air_rt_s_form_p(B, 4)) andalso
            (al_car(B) =:= 'if') andalso
            (al_nth(2, B) =:= 1) andalso
            (al_nth(3, B) =:= 0) andalso
            al_truthy(xa_air_rt_s_form_p(al_nth(1, B), 3)) andalso
            (al_car(al_nth(1, B)) =:= '>') andalso
            (al_nth(1, C) =:= al_nth(1, al_nth(1, B))) andalso
            (al_nth(2, C) =:= al_nth(2, al_nth(1, B)))) of
            true -> ['-', xa_air_rt_s_bl_bits(al_nth(1, B), true, Env, Fs), xa_air_rt_s_bl_bits(C, true, Env, Fs)];
            false -> case (not (al_truthy(xa_air_rt_s_i64_lit_p(A)) andalso
                al_truthy(xa_air_rt_s_i64_lit_p(B)) andalso
                (not (A == B)))) of
                true -> nil;
                false -> case ((A == 0) orelse (B == 0)) of
                    true -> Pol = (not (A == 0)),
                    Bit = case al_truthy(Pol) of
                        true -> A;
                        false -> B
                    end,
                    K = xa_air_opt_u64_pow2_exp(xa_air_opt_u64_wrap(Bit)),
                    case (Bit == 1) of
                        true -> xa_air_rt_s_bl_bits(C, Pol, Env, Fs);
                        false -> case (K >= 0) of
                            true -> [shl, xa_air_rt_s_bl_bits(C, Pol, Env, Fs), K];
                            false -> nil
                        end
                    end;
                    false -> case ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
                        (((A == -1) andalso (B == 1)) orelse ((A == 1) andalso (B == -1)))) of
                        true -> ['-', [shl, xa_air_rt_s_bl_bits(C, (A == 1), Env, Fs), 1], 1];
                        false -> nil
                    end
                end
            end
        end
    end.

%% Rewrites `(if c (return a))` followed by `(return b)`, for integer literals a/b, into `(return (if c a b))`, which
%% xa-air-rt-s-bl-if can then expand branch-free; other statement lists are returned unchanged.
xa_air_rt_s_bl_ret_pair(Xs, Env) ->
    S1 = al_car(Xs),
    S2 = case al_pairp(al_cdr(Xs)) of
        true -> al_car(al_cdr(Xs));
        false -> nil
    end,
    case (al_truthy(xa_air_rt_s_form_p(S1, 3)) andalso
        (al_car(S1) =:= 'if') andalso
        al_truthy(xa_air_rt_s_form_p(al_nth(2, S1), 2)) andalso
        (al_car(al_nth(2, S1)) =:= return) andalso
        al_truthy(xa_air_rt_s_form_p(S2, 2)) andalso
        (al_car(S2) =:= return) andalso
        al_truthy(xa_air_rt_s_i64_lit_p(al_nth(1, al_nth(2, S1)))) andalso
        al_truthy(xa_air_rt_s_i64_lit_p(al_nth(1, S2))) andalso
        al_truthy(xa_air_rt_s_bl_cond_p(al_nth(1, S1), Env))) of
        true -> al_cons([return, ['if', al_nth(1, S1), al_nth(1, al_nth(2, S1)), al_nth(1, S2)]], al_cdr(al_cdr(Xs)));
        false -> Xs
    end.

%% True when facts fs prove that eager condition c holds: assuming its negation leaves the facts contradictory.
xa_air_rt_s_proven_p(C, Env, Fs) ->
    case al_truthy(xa_air_rt_s_bl_cond_p(C, Env)) of
        true ->
            (not al_truthy(xa_air_rt_s_feasible_p(xa_air_rt_s_cond_facts(C, nil, Env, Fs))));
        false -> nil
    end.

%% Drops the operands of a top-level `and` that the facts (plus the earlier operands) already prove, keeping at
%% least the last operand; c is unchanged when it is not an `and`. The result evaluates the same under fs.
xa_air_rt_s_fold_and(C, Env, Fs) ->
    case ((is_list(C) andalso C =/= []) andalso
        (al_car(C) =:= 'and') andalso
        al_truthy(xa_air_proper_list_p(C)) andalso
        (xa_list_len(C) >= 3)) of
        true ->
            Kept = xa_air_rt_s_fold_and_loop(al_cdr(C), Env, Fs, nil),
            case (Kept =:= nil orelse Kept =:= []) of
                true -> al_car(lists:reverse(al_cdr(C)));
                false -> case al_null(al_cdr(Kept)) of
                    true -> al_car(Kept);
                    false -> al_cons('and', Kept)
                end
            end;
        false -> C
    end.

%% Keeps each operand of xs not proven by fs, threading every operand's facts left to right.
xa_air_rt_s_fold_and_loop(Xs, Env, Fs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_s_fold_and_loop(
                al_cdr(Xs),
                Env,
                xa_air_rt_s_cond_facts(al_car(Xs), true, Env, Fs),
                case al_truthy(xa_air_rt_s_proven_p(al_car(Xs), Env, Fs)) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% Counts the residual bounds guards (accesses with a mode other than none) in an expanded statement worklist.
xa_air_rt_s_guard_count(Stk, K) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> K;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_rt_s_guard_count(al_cdr(Stk), K);
            false -> F = al_car(Stk),
            Hd = al_car(F),
            Mode = case (al_truthy(xa_air_rt_in_list_p(Hd, ['xa-s-byte-at', 'xa-s-load-u64', 'xa-s-byte-put'])) andalso
                al_pairp(al_cdr(F))) of
                true -> al_nth(1, F);
                false -> case (al_truthy(xa_air_rt_in_list_p(Hd, ['xa-s-load-w', 'xa-s-put-w'])) andalso
                    (xa_list_len(F) >= 4)) of
                    true -> al_nth(3, F);
                    false -> case (al_truthy(xa_air_rt_in_list_p(
                            Hd,
                            [
                                'xa-s-mmio-load',
                                'xa-s-mmio-put',
                                'xa-s-atomic-load',
                                'xa-s-atomic-store',
                                'xa-s-atomic-cas',
                                'xa-s-atomic-xadd'
                            ]
                        )) andalso
                        al_pairp(al_cdr(F)) andalso
                        al_pairp(al_nth(1, F))) of
                        true -> al_cdr(al_nth(1, F));
                        false -> none
                    end
                end
            end,
            xa_air_rt_s_guard_count(
                [al_car(F) | al_cons(al_cdr(F), al_cdr(Stk))],
                case (Mode =:= none) of
                    true -> K;
                    false -> al_wrap((K + 1))
                end
            )
        end
    end.

%% True when `sym` is proven equal to any symbol in `xs` under bounds facts `fs`.
% local
xa_air_rt_s_sym_eq_any_p(Sym, Xs, Fs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_air_rt_s_sym_eq_p(Sym, al_car(Xs), Fs)) of
            true -> true;
            false -> xa_air_rt_s_sym_eq_any_p(Sym, al_cdr(Xs), Fs)
        end
    end.

%% True when atom `nm` is already proven to lie in `[0, 2^62 - 1]` under `fs`.
% local
xa_air_rt_s_len_in_range_p(Fs, Nm) ->
    case al_truthy(xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), Nm, 0)) of
        true ->
            xa_air_rt_s_prove(Fs, Nm, xa_air_rt_s_zero(), 4611686018427387903);
        false -> nil
    end.

%% Length atoms (xa-s-len-NAME symbols) of the slices loop x mentions whose length fs does not prove in `[0, 2^62 - 1]`.
xa_air_rt_s_loop_lens(Syms, Env, Fs, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false ->
            E = xa_sb_get(al_str(al_car(Syms)), Env),
            Ln = case ((not (E =:= nil orelse E =:= [])) andalso al_pairp(al_cdr(E))) of
                true -> al_nth(1, al_cdr(E));
                false -> nil
            end,
            xa_air_rt_s_loop_lens(
                al_cdr(Syms),
                Env,
                Fs,
                case ((Ln =:= nil orelse Ln =:= []) orelse
                    al_truthy(xa_air_rt_s_sym_eq_any_p(Ln, Acc, Fs)) orelse
                    al_truthy(xa_air_rt_s_len_in_range_p(Fs, al_str(Ln)))) of
                    true -> Acc;
                    false -> al_cons(Ln, Acc)
                end
            )
    end.

%% Also appends loop-invariant `bound` symbol of `(<=|< (+ i K) bound)` to `lens` when not proven in `[0, 2^62 - 1]`.
% local
xa_air_rt_s_add_cond_bound(C, Env, Fs, Assigned, Lens) ->
    M = xa_air_rt_s_match_add_cmp(C, Env, Assigned),
    case ((not (M =:= nil orelse M =:= [])) andalso
        is_atom(al_nth(2, M)) andalso
        (not al_truthy(xa_air_rt_s_sym_eq_any_p(al_nth(2, M), Lens, Fs))) andalso
        (not al_truthy(xa_air_rt_s_len_in_range_p(Fs, al_nth(3, M))))) of
        true -> al_cons(al_nth(2, M), Lens);
        false -> Lens
    end.

%% Adds `0 <= s <= 2^62 - 1` (`4611686018427387903`) for every symbol in `lens` to `fs`.
xa_air_rt_s_nonneg_lens(Lens, Fs) ->
    case (Lens =:= nil orelse Lens =:= []) of
        true -> Fs;
        false ->
            Nm = al_str(al_car(Lens)),
            Z = xa_air_rt_s_zero(),
            Fs1 = xa_air_rt_s_fact_add(Fs, Z, Nm, 0),
            Fs2 = xa_air_rt_s_fact_add(Fs1, Nm, Z, 4611686018427387903),
            xa_air_rt_s_nonneg_lens(al_cdr(Lens), Fs2)
    end.

%% Folds a non-empty symbol list into nested routine-DSL bitwise `(or ...)` expressions.
% local
xa_air_rt_s_or_syms(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_rt_s_or_syms(al_cdr(Xs), ['or', Acc, al_car(Xs)])
    end.

%% Routine-DSL test that some symbol in `lens` lies outside `[0, 2^62 - 1]` (`(!= (shr (or l1 ...) 62) 0)`).
xa_air_rt_s_lens_test(Lens) ->
    ['!=', [shr, xa_air_rt_s_or_syms(al_cdr(Lens), al_car(Lens)), 62], 0].

%% True when `rhs` is `(+ v step)` or `(+ step v)` matching `k` (`k == 0` accepts any literal `1..4096`; `k > 0` requires exact `k`).
% local
xa_air_rt_s_step_rhs_p(V, Rhs, K) ->
    case al_truthy(xa_air_rt_s_form_p(Rhs, 3)) of
        true ->
            case (al_car(Rhs) =:= '+') of
                true ->
                    begin
                        C = case (al_nth(1, Rhs) =:= V) of
                            true -> al_nth(2, Rhs);
                            false -> case (al_nth(2, Rhs) =:= V) of
                                true -> al_nth(1, Rhs);
                                false -> nil
                            end
                        end,
                        case is_number(C) of
                            true ->
                                case (not is_float(C)) of
                                    true ->
                                        case (K =:= 0) of
                                            true -> ((C >= 1) andalso (C =< 4096));
                                            false -> (C =:= K)
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Worklist check: returns `t` when `v` has >= 1 `set!` in `stk` and every `set!` matches `xa-air-rt-s-step-rhs-p` with `k`.
% local
xa_air_rt_s_step_walk(Stk, V, K, Seen) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> Seen;
        false -> case (not al_pairp(al_car(Stk))) of
            true -> xa_air_rt_s_step_walk(al_cdr(Stk), V, K, Seen);
            false -> F = al_car(Stk),
            case ((al_car(F) =:= 'set!') andalso al_pairp(al_cdr(F)) andalso (al_nth(1, F) =:= V)) of
                true -> case (al_truthy(xa_air_rt_s_form_p(F, 3)) andalso
                    al_truthy(xa_air_rt_s_step_rhs_p(V, al_nth(2, F), K))) of
                    true -> xa_air_rt_s_step_walk(al_cdr(Stk), V, K, true);
                    false -> nil
                end;
                false -> case (((al_car(F) =:= 'let') orelse (al_car(F) =:= 'let*')) andalso
                    al_pairp(al_cdr(F)) andalso
                    al_truthy(xa_air_rt_s_binds_sym_p(al_nth(1, F), V))) of
                    true -> nil;
                    false -> xa_air_rt_s_step_walk([al_car(F) | al_cons(al_cdr(F), al_cdr(Stk))], V, K, Seen)
                end
            end
        end
    end.

%% Collects relevant monotonically-incremented `i64` IVs in `assigned` not yet proven `>= 0` in `fs`.
% local
xa_air_rt_s_mono_ivs(Assigned, Body, Env, Fs, Acc) ->
    case (Assigned =:= nil orelse Assigned =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = al_car(Assigned),
            Sym = al_sym(Nm),
            E = xa_sb_get(Nm, Env),
            Ok = case (not (E =:= nil orelse E =:= [])) of
                true ->
                    case (al_cdr(E) =:= i64) of
                        true ->
                            case al_truthy(xa_air_rt_s_rel_p(Nm, Env)) of
                                true ->
                                    case (not al_truthy(xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), Nm, 0))) of
                                        true ->
                                            xa_air_rt_s_step_walk(Body, Sym, 0, nil);
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            xa_air_rt_s_mono_ivs(
                al_cdr(Assigned),
                Body,
                Env,
                Fs,
                case al_truthy(Ok) of
                    true -> al_cons(Sym, Acc);
                    false -> Acc
                end
            )
    end.

%% Adds `0 <= v` for each IV symbol in `ivs` to `fs`.
% local
xa_air_rt_s_nonneg_ivs(Ivs, Fs) ->
    case (Ivs =:= nil orelse Ivs =:= []) of
        true -> Fs;
        false ->
            xa_air_rt_s_nonneg_ivs(
                al_cdr(Ivs),
                xa_air_rt_s_fact_add(Fs, xa_air_rt_s_zero(), al_str(al_car(Ivs)), 0)
            )
    end.

%% Routine-DSL test that some IV in `ivs` is negative (`(< (or v1 ...) 0)`).
% local
xa_air_rt_s_ivs_test(Ivs) ->
    ['<', xa_air_rt_s_or_syms(al_cdr(Ivs), al_car(Ivs)), 0].

%% True when x is an integer literal or a symbol the loop never assigns (names in assigned).
xa_air_rt_s_inv_atom_p(X, Assigned) ->
    case is_number(X) of
        true -> (not is_float(X));
        false -> case (is_atom(X) andalso (not (X =:= nil orelse X =:= [])) andalso (not (X =:= true))) of
            true -> (not al_truthy(xa_air_rt_in_list_p(al_str(X), Assigned)));
            false -> nil
        end
    end.

%% True when routine-DSL x is a total i64 ALU operation of two loop-invariant atoms, at least one a symbol. `and`/`or`
%% are never hoisted: in a loop test they may be the boolean short-circuit forms rather than bitwise ops.
xa_air_rt_s_inv_p(X, Assigned) ->
    case al_truthy(xa_air_rt_s_form_p(X, 3)) of
        true ->
            case al_truthy(xa_air_rt_in_list_p(al_car(X), ['+', '-', '*', shl, shr, sar, 'xor'])) of
                true ->
                    case al_truthy(xa_air_rt_s_inv_atom_p(al_nth(1, X), Assigned)) of
                        true ->
                            case al_truthy(xa_air_rt_s_inv_atom_p(al_nth(2, X), Assigned)) of
                                true ->
                                    (not (is_number(al_nth(1, X)) andalso is_number(al_nth(2, X))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Replaces each loop-invariant term (xa-air-rt-s-inv-p) of routine-DSL form x by a fresh local named pfx + K;
%% st is (next-K . reversed let bindings). Returns (x' . st').
xa_air_rt_s_inv_term(X, Assigned, Pfx, St) ->
    case al_truthy(xa_air_rt_s_inv_p(X, Assigned)) of
        true -> Nm = al_sym((Pfx ++ al_str(al_car(St)))),
        [Nm | [al_wrap((al_car(St) + 1)) | al_cons([Nm, i64, X], al_cdr(St))]];
        false -> case ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X))) of
            true -> R = xa_air_rt_s_inv_args(al_cdr(X), Assigned, Pfx, St, nil),
            al_cons(al_cons(al_car(X), al_car(R)), al_cdr(R));
            false -> al_cons(X, St)
        end
    end.

%% Applies xa-air-rt-s-inv-term to each operand of a routine-DSL form.
xa_air_rt_s_inv_args(Xs, Assigned, Pfx, St, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), St);
        false ->
            R = xa_air_rt_s_inv_term(al_car(Xs), Assigned, Pfx, St),
            xa_air_rt_s_inv_args(al_cdr(Xs), Assigned, Pfx, al_cdr(R), al_cons(al_car(R), Acc))
    end.

%% Inverts an expanded `(while c body...)` to bottom-tested form when `fs` proves eager condition `src-c` holds on
%% entry and `body` contains no `continue`, eliminating the initial jump and redundant entry test.
% local
xa_air_rt_s_invert_proven(Stmt, SrcC, Env, Fs) ->
    case ((is_list(Stmt) andalso Stmt =/= []) andalso
        (al_car(Stmt) =:= while) andalso
        (not (al_nth(1, Stmt) =:= ['==', 1, 1])) andalso
        al_truthy(xa_air_rt_s_feasible_p(Fs)) andalso
        al_truthy(xa_air_rt_s_proven_p(SrcC, Env, Fs)) andalso
        (not al_truthy(xa_air_rt_s_has_continue_p(al_cdr(al_cdr(Stmt)))))) of
        true -> [while | al_cons(['==', 1, 1], (al_cdr(al_cdr(Stmt)) ++ [['if', ['not', al_nth(1, Stmt)], [break]]]))];
        false -> Stmt
    end.

%% Hoists the loop-invariant total ALU terms of an expanded `(while c body...)` test into a `let` around the loop, so
%% they are computed once (operands never change in the loop and the operations cannot trap). The locals are named
%% xa-s-inv-<loop depth>-<k>, so a nested loop's hoisted names never shadow an enclosing loop's.
xa_air_rt_s_hoist_while(Stmt, Assigned, Depth) ->
    R = xa_air_rt_s_inv_term(al_nth(1, Stmt), Assigned, ("xa-s-inv-" ++ al_str(Depth) ++ "-"), [0]),
    case al_null(al_cdr(al_cdr(R))) of
        true -> Stmt;
        false -> ['let', lists:reverse(al_cdr(al_cdr(R))), [while | al_cons(al_car(R), al_cdr(al_cdr(Stmt)))]]
    end.

%% Hoists invariant loop test terms and inverts the loop to bottom-tested form when entry facts prove `src-c`.
% local
xa_air_rt_s_hoist_and_invert(Stmt, SrcC, Env, Fs, Assigned, Depth) ->
    R = xa_air_rt_s_inv_term(al_nth(1, Stmt), Assigned, ("xa-s-inv-" ++ al_str(Depth) ++ "-"), [0]),
    W1 = xa_air_rt_s_invert_proven([while | al_cons(al_car(R), al_cdr(al_cdr(Stmt)))], SrcC, Env, Fs),
    case al_null(al_cdr(al_cdr(R))) of
        true -> W1;
        false -> ['let', lists:reverse(al_cdr(al_cdr(R))), W1]
    end.

%% Splits non-empty list `xs` into `(prefix . last)` (tail-recursive for Stage-0).
xa_air_rt_s_split_last(Xs, Acc) ->
    case al_null(al_cdr(Xs)) of
        true -> al_cons(lists:reverse(Acc), al_car(Xs));
        false -> xa_air_rt_s_split_last(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% True when any binding in `bs` declares symbol `v` or names `v` as its type.
% local
xa_air_rt_s_binds_sym_p(Bs, V) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Bs)) andalso
            ((al_car(al_car(Bs)) =:= V) orelse
                (al_pairp(al_cdr(al_car(Bs))) andalso (al_nth(1, al_car(Bs)) =:= V)))) of
            true -> true;
            false -> xa_air_rt_s_binds_sym_p(al_cdr(Bs), V)
        end
    end.

%% Checks that worklist `wl` has <= `lim` nodes and no disallowed ops (mutating/shadowing `v`, loops, exits, calls,
%% MMIO, quoted data, or `v` appearing in a non-expression struct/field/slice name slot).
% local
% -spec xa_air_rt_s_unroll_body_ok_p(any(), any(), integer()) -> any().
xa_air_rt_s_unroll_body_ok_p(Wl, V, Lim) ->
    case (Lim < 0) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> true;
            false -> F = al_car(Wl),
            case (F =:= nil orelse F =:= []) of
                true -> xa_air_rt_s_unroll_body_ok_p(al_cdr(Wl), V, Lim);
                false -> case (not (is_list(F) andalso F =/= [])) of
                    true -> xa_air_rt_s_unroll_body_ok_p(al_cdr(Wl), V, al_wrap((Lim - 1)));
                    false -> Hd = al_car(F),
                    case (Hd =:= V) of
                        true -> nil;
                        false -> case al_truthy(xa_air_rt_in_list_p(
                            Hd,
                            [
                                while,
                                break,
                                continue,
                                return,
                                'call-leaf',
                                quote,
                                quasiquote,
                                'let-mv',
                                'mmio-load-u8',
                                'mmio-load-u16',
                                'mmio-load-u32',
                                'mmio-load-u64',
                                'mmio-put-u8!',
                                'mmio-put-u16!',
                                'mmio-put-u32!',
                                'mmio-put-u64!',
                                'fence-acq',
                                'fence-rel',
                                'fence-seq',
                                'x64-in8',
                                'x64-in16',
                                'x64-in32',
                                'x64-out8!',
                                'x64-out16!',
                                'x64-out32!',
                                'x64-rdmsr',
                                'x64-wrmsr!',
                                'x64-cpuid',
                                'x64-rdtsc',
                                'x64-rdrand',
                                'x64-rdseed',
                                'x64-hlt',
                                'a64-mrs',
                                'a64-msr!',
                                'a64-rndr',
                                'a64-rndrrs',
                                'a64-hvc0',
                                'a64-smc0',
                                'a64-wfi',
                                'a64-dc-cvac',
                                'a64-dc-civac',
                                'a64-dc-ivac',
                                'a64-ic-ivau',
                                'a64-dsb-sy',
                                'a64-dsb-ish',
                                'a64-dsb-ishst',
                                'a64-isb'
                            ]
                        )) of
                            true -> nil;
                            false -> case ((Hd =:= 'set!') andalso al_pairp(al_cdr(F)) andalso (al_nth(1, F) =:= V)) of
                                true -> nil;
                                false -> case (((Hd =:= 'let') orelse (Hd =:= 'let*')) andalso
                                    al_pairp(al_cdr(F)) andalso
                                    al_truthy(xa_air_rt_s_binds_sym_p(al_nth(1, F), V))) of
                                    true -> nil;
                                    false -> case (((Hd =:= 'field-get') orelse (Hd =:= 'field-put!')) andalso
                                        (xa_list_len(F) >= 4) andalso
                                        ((al_nth(1, F) =:= V) orelse (al_nth(2, F) =:= V) orelse (al_nth(3, F) =:= V))) of
                                        true -> nil;
                                        false -> case (al_truthy(xa_air_rt_in_list_p(
                                                Hd,
                                                [
                                                    sizeof,
                                                    offsetof,
                                                    len,
                                                    at,
                                                    'at-unchecked',
                                                    'load-u16',
                                                    'load-u32',
                                                    'load-u64',
                                                    'put!',
                                                    'put-u16!',
                                                    'put-u32!',
                                                    'put-u64!',
                                                    'atomic-load-acq-u64',
                                                    'atomic-store-rel-u64!',
                                                    'atomic-xadd-u64!',
                                                    'atomic-cas-u64!'
                                                ]
                                            )) andalso
                                            al_pairp(al_cdr(F)) andalso
                                            (al_nth(1, F) =:= V)) of
                                            true -> nil;
                                            false -> case (is_list(Hd) andalso Hd =/= []) of
                                                true -> xa_air_rt_s_unroll_body_ok_p(
                                                    al_cons(Hd, xa_append_fast(al_cdr(F), al_cdr(Wl))),
                                                    V,
                                                    al_wrap((Lim - 1))
                                                );
                                                false -> xa_air_rt_s_unroll_body_ok_p(xa_append_fast(al_cdr(F), al_cdr(Wl)), V, al_wrap((Lim - 1)))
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

%% Number of leading non-expression list items (operator + non-expr name/binder slots) preserved verbatim by `subst`.
% local
xa_air_rt_s_subst_keep_n(Hd) ->
    case ((Hd =:= 'field-get') orelse (Hd =:= 'field-put!')) of
        true -> 4;
        false -> case (Hd =:= 'set!') of
            true -> 2;
            false -> case al_truthy(xa_air_rt_in_list_p(
                Hd,
                [
                    len,
                    at,
                    'at-unchecked',
                    'load-u16',
                    'load-u32',
                    'load-u64',
                    'put!',
                    'put-u16!',
                    'put-u32!',
                    'put-u64!',
                    'atomic-load-acq-u64',
                    'atomic-store-rel-u64!',
                    'atomic-xadd-u64!',
                    'atomic-cas-u64!'
                ]
            )) of
                true -> 2;
                false -> 1
            end
        end
    end.

%% Pushes `('lit . elem)` for the first `keep` items of `xs` and `('down . elem)` for the remaining expression items.
% local
% -spec xa_air_rt_s_push_form(any(), integer(), any()) -> any().
xa_air_rt_s_push_form(Xs, Keep, Rest) ->
    xa_obj_wasm_bs(lists:reverse(xa_air_rt_s_tag_form(Xs, Keep, nil)), Rest).

%% Tags the first `keep` elements of `xs` as `'lit` (non-expression positions) and the rest as `'down` (expressions).
% local
% -spec xa_air_rt_s_tag_form(any(), integer(), any()) -> any().
xa_air_rt_s_tag_form(Xs, Keep, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_s_tag_form(
                al_cdr(Xs),
                al_wrap((Keep - 1)),
                al_cons(al_cons(case (Keep > 0) of
                    true -> lit;
                    false -> down
                end, al_car(Xs)), Acc)
            )
    end.

%% Pushes `let`/`let*` bindings `(name [ty] init)` so `name`/`ty` stay `'lit` and `init` substitutes as `'down`.
% local
xa_air_rt_s_push_binds(Binds, Rest) ->
    xa_air_rt_s_push_binds_rev(lists:reverse(Binds), al_cons(al_cons(up, xa_list_len(Binds)), Rest)).

%% Reversed helper for `xa-air-rt-s-push-binds`.
% local
xa_air_rt_s_push_binds_rev(Rbs, Rest) ->
    case (Rbs =:= nil orelse Rbs =:= []) of
        true -> Rest;
        false ->
            B = al_car(Rbs),
            xa_air_rt_s_push_binds_rev(
                al_cdr(Rbs),
                case ((is_list(B) andalso B =/= []) andalso al_pairp(al_cdr(B))) of
                    true ->
                        N = xa_list_len(B),
                        xa_air_rt_s_push_form(
                            B,
                            case (N >= 3) of
                                true -> 2;
                                false -> 1
                            end,
                            al_cons(al_cons(up, N), Rest)
                        );
                    false -> al_cons(al_cons(lit, B), Rest)
                end
            )
    end.

%% Expression-position-only substitution of `v -> k` inside a statement list (skips quotes, binders, and name slots).
% local
xa_air_rt_s_subst_sym_stk(Stmts, V, K) ->
    W0 = xa_obj_wasm_bs(
        lists:reverse(xa_air_rt_s_tag_form(Stmts, 0, nil)),
        [al_cons(up, xa_list_len(Stmts))]
    ),
    xa_air_rt_s_subst_stk_loop(W0, nil, V, K).

%% Stack machine for `xa-air-rt-s-subst-sym-stk`: `work` entries are `('down . node)`, `('lit . node)`, or `('up . n)`.
% local
xa_air_rt_s_subst_stk_loop(Work, Vals, V, K) ->
    case (Work =:= nil orelse Work =:= []) of
        true -> al_car(Vals);
        false ->
            Item = al_car(Work),
            Rest = al_cdr(Work),
            case (al_car(Item) =:= up) of
                true -> R = xa_air_rt_s_pop_n(Vals, al_cdr(Item), nil),
                xa_air_rt_s_subst_stk_loop(Rest, al_cons(al_car(R), al_cdr(R)), V, K);
                false -> case (al_car(Item) =:= lit) of
                    true -> xa_air_rt_s_subst_stk_loop(Rest, al_cons(al_cdr(Item), Vals), V, K);
                    false -> Nd = al_cdr(Item),
                    case (Nd =:= V) of
                        true -> xa_air_rt_s_subst_stk_loop(Rest, al_cons(K, Vals), V, K);
                        false -> case (not (is_list(Nd) andalso Nd =/= [])) of
                            true -> xa_air_rt_s_subst_stk_loop(Rest, al_cons(Nd, Vals), V, K);
                            false -> case al_truthy(xa_air_rt_in_list_p(al_car(Nd), [quote, quasiquote, sizeof, offsetof])) of
                                true -> xa_air_rt_s_subst_stk_loop(Rest, al_cons(Nd, Vals), V, K);
                                false -> case (((al_car(Nd) =:= 'let') orelse (al_car(Nd) =:= 'let*')) andalso
                                    al_pairp(al_cdr(Nd)) andalso
                                    al_pairp(al_nth(1, Nd))) of
                                    true -> WBody = xa_air_rt_s_push_form(al_cdr(al_cdr(Nd)), 0, al_cons(al_cons(up, xa_list_len(Nd)), Rest)),
                                    WBnd = xa_air_rt_s_push_binds(al_nth(1, Nd), WBody),
                                    xa_air_rt_s_subst_stk_loop(al_cons(al_cons(lit, al_car(Nd)), WBnd), Vals, V, K);
                                    false -> W1 = xa_air_rt_s_push_form(
                                        Nd,
                                        xa_air_rt_s_subst_keep_n(al_car(Nd)),
                                        al_cons(al_cons(up, xa_list_len(Nd)), Rest)
                                    ),
                                    xa_air_rt_s_subst_stk_loop(W1, Vals, V, K)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Pops `n` values from `vals` into a list in order, returning `(list . remaining-vals)`.
% local
% -spec xa_air_rt_s_pop_n(any(), integer(), any()) -> any().
xa_air_rt_s_pop_n(Vals, N, Acc) ->
    case (N =< 0) of
        true -> al_cons(Acc, Vals);
        false -> xa_air_rt_s_pop_n(al_cdr(Vals), al_wrap((N - 1)), al_cons(al_car(Vals), Acc))
    end.

%% Computes `f^n(u)` over GF(2) where `f(x) = (x >> 1) ^ (if (x & 1) == 1 then c else 0)` for non-negative `u, c`.
% local
% -spec xa_air_rt_s_gf2_pow(any(), any(), integer()) -> any().
xa_air_rt_s_gf2_pow(U, C, N) ->
    case (N =< 0) of
        true -> U;
        false ->
            Odd = (al_mod(U, 2) == 1),
            H = al_div(U, 2),
            xa_air_rt_s_gf2_pow(
                case al_truthy(Odd) of
                    true -> (H bxor C);
                    false -> H
                end,
                C,
                al_wrap((N - 1))
            )
    end.

%% Builds the list of bit-masked GF(2) terms `(bit-and (sar (shl acc (63 - b)) 63) f^n(2^b))` for `b = 0..n-1`.
% local
% -spec xa_air_rt_s_gf2_terms(any(), any(), integer(), integer(), any()) -> any().
xa_air_rt_s_gf2_terms(Acc, C, B, N, Out) ->
    case (B >= N) of
        true -> lists:reverse(Out);
        false ->
            Mb = xa_air_rt_s_gf2_pow(xa_air_h2l_pow2_val_loop(B, 1), C, N),
            Term = case (Mb == 0) of
                true -> nil;
                false -> ['bit-and', [sar, [shl, Acc, al_wrap((63 - B))], 63], Mb]
            end,
            xa_air_rt_s_gf2_terms(
                Acc,
                C,
                al_wrap((B + 1)),
                N,
                case (Term =:= nil orelse Term =:= []) of
                    true -> Out;
                    false -> al_cons(Term, Out)
                end
            )
    end.

%% Folds expression list `xs` into a left-associative `bit-xor` chain onto `acc`.
% local
xa_air_rt_s_xor_chain(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_air_rt_s_xor_chain(al_cdr(Xs), ['bit-xor', Acc, al_car(Xs)])
    end.

%% Splits `xs` into alternating even/odd lists `(evens . odds)` for low-register 2-accumulator XOR reduction.
% local
xa_air_rt_s_split_eo(Xs, Ev, Od) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Ev), lists:reverse(Od));
        false -> case al_null(al_cdr(Xs)) of
            true -> al_cons(lists:reverse(al_cons(al_car(Xs), Ev)), lists:reverse(Od));
            false -> xa_air_rt_s_split_eo(al_cdr(al_cdr(Xs)), al_cons(al_car(Xs), Ev), al_cons(al_nth(1, Xs), Od))
        end
    end.

%% Reduces `xs` into a 2-accumulator `bit-xor` tree (halves serial depth while keeping at most 2 live temps).
% local
xa_air_rt_s_xor_tree(Xs) ->
    Sp = xa_air_rt_s_split_eo(Xs, nil, nil),
    Ev = al_car(Sp),
    Od = al_cdr(Sp),
    case (Od =:= nil orelse Od =:= []) of
        true -> xa_air_rt_s_xor_chain(al_cdr(Ev), al_car(Ev));
        false ->
            [
                'bit-xor',
                xa_air_rt_s_xor_chain(al_cdr(Ev), al_car(Ev)),
                xa_air_rt_s_xor_chain(al_cdr(Od), al_car(Od))
            ]
    end.

%% True when `e` matches `(- 0 (bit-and acc 1))` or `(- 0 (bit-and 1 acc))`.
% local
xa_air_rt_s_bit0_mask_p(E, Acc) ->
    case al_truthy(xa_air_rt_s_form_p(E, 3)) of
        true ->
            case (al_car(E) =:= '-') of
                true ->
                    case (al_nth(1, E) =:= 0) of
                        true ->
                            case al_truthy(xa_air_rt_s_form_p(al_nth(2, E), 3)) of
                                true ->
                                    ((al_car(al_nth(2, E)) =:= 'bit-and') andalso
                                        (((al_nth(1, al_nth(2, E)) =:= Acc) andalso (al_nth(2, al_nth(2, E)) =:= 1)) orelse
                                            ((al_nth(1, al_nth(2, E)) =:= 1) andalso (al_nth(2, al_nth(2, E)) =:= Acc))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Matches `(bit-and C (- 0 (bit-and acc 1)))` (either operand order) for non-negative constant `C < 2^60`; returns `C` or `nil`.
% local
xa_air_rt_s_lfsr_poly(E, Acc) ->
    case (not (al_truthy(xa_air_rt_s_form_p(E, 3)) andalso (al_car(E) =:= 'bit-and'))) of
        true -> nil;
        false ->
            A = al_nth(1, E),
            B = al_nth(2, E),
            case (is_number(A) andalso
                (not is_float(A)) andalso
                (A >= 1) andalso
                (A =< 1152921504606846975) andalso
                al_truthy(xa_air_rt_s_bit0_mask_p(B, Acc))) of
                true -> A;
                false -> case (is_number(B) andalso
                    (not is_float(B)) andalso
                    (B >= 1) andalso
                    (B =< 1152921504606846975) andalso
                    al_truthy(xa_air_rt_s_bit0_mask_p(A, Acc))) of
                    true -> B;
                    false -> nil
                end
            end
    end.

%% Matches a 1-bit shift-xor LFSR/CRC step `(set! acc (bit-xor (shr acc 1) (bit-and C (- 0 (bit-and acc 1)))))`
%% (either `bit-xor` operand order) where `acc != v` and `1 <= C < 2^60`; returns `(acc . C)` or `nil`.
% local
xa_air_rt_s_match_lfsr(Prefix, V) ->
    case ((Prefix =:= nil orelse Prefix =:= []) orelse (not al_null(al_cdr(Prefix)))) of
        true -> nil;
        false ->
            S = al_car(Prefix),
            case (not (al_truthy(xa_air_rt_s_form_p(S, 3)) andalso
                (al_car(S) =:= 'set!') andalso
                is_atom(al_nth(1, S)) andalso
                (not (al_nth(1, S) =:= V)) andalso
                al_truthy(xa_air_rt_s_form_p(al_nth(2, S), 3)) andalso
                (al_car(al_nth(2, S)) =:= 'bit-xor'))) of
                true -> nil;
                false ->
                    Acc = al_nth(1, S),
                    X = al_nth(2, S),
                    A = al_nth(1, X),
                    B = al_nth(2, X),
                    Sa = case al_truthy(xa_air_rt_s_form_p(A, 3)) of
                        true ->
                            ((al_car(A) =:= shr) andalso (al_nth(1, A) =:= Acc) andalso (al_nth(2, A) =:= 1));
                        false -> nil
                    end,
                    Sb = case al_truthy(xa_air_rt_s_form_p(B, 3)) of
                        true ->
                            ((al_car(B) =:= shr) andalso (al_nth(1, B) =:= Acc) andalso (al_nth(2, B) =:= 1));
                        false -> nil
                    end,
                    Poly = case al_truthy(Sa) of
                        true -> xa_air_rt_s_lfsr_poly(B, Acc);
                        false -> case al_truthy(Sb) of
                            true -> xa_air_rt_s_lfsr_poly(A, Acc);
                            false -> nil
                        end
                    end,
                    case (Poly =:= nil orelse Poly =:= []) of
                        true -> nil;
                        false -> al_cons(Acc, Poly)
                    end
            end
    end.

%% Builds a single parallel GF(2) `n`-bit (`2 <= n <= 8`) linear-composed LFSR/CRC step followed by `(set! v endv)`.
% local
% -spec xa_air_rt_s_lfsr_unroll(any(), any(), integer(), any(), any()) -> any().
xa_air_rt_s_lfsr_unroll(Acc, C, Ntrips, V, Endv) ->
    Terms = al_cons([shr, Acc, Ntrips], xa_air_rt_s_gf2_terms(Acc, C, 0, Ntrips, nil)),
    Step = ['set!', Acc, xa_air_rt_s_xor_tree(Terms)],
    [Step, ['set!', V, Endv]].

%% Builds the `N`-iteration unrolled statement list for `v = lo, lo+step, ..., lo+(n-1)*step` followed by `(set! v end)`.
% local
% -spec xa_air_rt_s_unroll_build(any(), any(), integer(), integer(), integer(), any()) -> any().
xa_air_rt_s_unroll_build(Prefix, V, Cur, Step, Rem, Acc) ->
    case (Rem =< 0) of
        true -> xa_append_fast(lists:reverse(Acc), [['set!', V, Cur]]);
        false ->
            xa_air_rt_s_unroll_build(
                Prefix,
                V,
                (Cur + Step),
                Step,
                al_wrap((Rem - 1)),
                xa_rev_prepend(xa_air_rt_s_subst_sym_stk(Prefix, V, Cur), Acc)
            )
    end.

%% Fully unrolls a tiny constant-trip-count (2..8 iters) `(while (<|<= v HI) prefix... (set! v (+ v STEP)))`
%% when `fs` proves `v == LO` on entry and `prefix` is small, `v`/`HI` are unmutated, and `prefix` is exit/call/MMIO-free.
% local
xa_air_rt_s_try_unroll_const(X, Env, Fs, Brk) ->
    C = al_nth(1, X),
    Body = al_cdr(al_cdr(X)),
    case (not (al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        ((al_car(C) =:= '<') orelse (al_car(C) =:= '<=')) andalso
        is_atom(al_nth(1, C)) andalso
        (xa_air_rt_s_binding(al_nth(1, C), Env) =:= i64) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body)) andalso
        al_truthy(xa_air_rt_s_feasible_p(Fs)))) of
        true -> nil;
        false ->
            V = al_nth(1, C),
            Vn = al_str(V),
            Z = xa_air_rt_s_zero(),
            Hi = case (is_number(al_nth(2, C)) andalso (not is_float(al_nth(2, C)))) of
                true -> al_nth(2, C);
                false -> xa_air_rt_s_const_form(al_nth(2, C), Env)
            end,
            HiV = xa_air_rt_s_bound(Fs, Vn, Z),
            LoNeg = xa_air_rt_s_bound(Fs, Z, Vn),
            Lo = case ((not (HiV =:= nil orelse HiV =:= [])) andalso
                (not (LoNeg =:= nil orelse LoNeg =:= [])) andalso
                (HiV == (0 - LoNeg))) of
                true -> HiV;
                false -> nil
            end,
            Sp = xa_air_rt_s_split_last(Body, nil),
            Prefix = al_car(Sp),
            Last = al_cdr(Sp),
            Step = case (al_truthy(xa_air_rt_s_form_p(Last, 3)) andalso
                (al_car(Last) =:= 'set!') andalso
                (al_nth(1, Last) =:= V) andalso
                al_truthy(xa_air_rt_s_form_p(al_nth(2, Last), 3)) andalso
                (al_car(al_nth(2, Last)) =:= '+') andalso
                (al_nth(1, al_nth(2, Last)) =:= V) andalso
                is_number(al_nth(2, al_nth(2, Last))) andalso
                (not is_float(al_nth(2, al_nth(2, Last))))) of
                true -> al_nth(2, al_nth(2, Last));
                false -> nil
            end,
            case (not ((not (Lo =:= nil orelse Lo =:= [])) andalso
                (not (Hi =:= nil orelse Hi =:= [])) andalso
                (not (Step =:= nil orelse Step =:= [])) andalso
                (Step >= 1) andalso
                (Step =< 4096))) of
                true -> nil;
                false ->
                    IncP = (al_car(C) =:= '<='),
                    Lim = case al_truthy(IncP) of
                        true -> Hi;
                        false -> (Hi - 1)
                    end,
                    Ntrips = case (Lo > Lim) of
                        true -> 0;
                        false -> (al_div((Lim - Lo), Step) + 1)
                    end,
                    Endv = (Lo + (Ntrips * Step)),
                    PAsgn = xa_air_rt_s_assigned(Prefix, nil),
                    case ((Ntrips >= 2) andalso
                        (Ntrips =< 8) andalso
                        (Endv =< 2147483647) andalso
                        (Endv >= -2147483648) andalso
                        (not al_truthy(xa_air_rt_in_list_p(Vn, PAsgn))) andalso
                        (not al_truthy(xa_air_rt_s_mentions_p([al_nth(2, C)], xa_air_rt_s_assigned(Body, nil)))) andalso
                        al_truthy(xa_air_rt_s_unroll_body_ok_p(Prefix, V, 80))) of
                        true ->
                            Lfsr = xa_air_rt_s_match_lfsr(Prefix, V),
                            Unrolled = case (Lfsr =:= nil orelse Lfsr =:= []) of
                                true -> xa_air_rt_s_unroll_build(Prefix, V, Lo, Step, Ntrips, nil);
                                false -> xa_air_rt_s_lfsr_unroll(al_car(Lfsr), al_cdr(Lfsr), Ntrips, V, Endv)
                            end,
                            R = xa_air_rt_s_stmts(Unrolled, Env, Fs, Brk, nil, nil),
                            [al_cons(progn, al_nth(0, R)), al_nth(1, R), al_nth(2, R), al_nth(3, R)];
                        false -> nil
                    end
            end
    end.

%% True when expression worklist `stk` strictly evaluates a checked slice access at index `iv` with span >= `min-w`
%% (never descending into short-circuit/conditional `if`/`and`/`or` subexpressions).
% local
xa_air_rt_s_expr_strict_hit_p(Stk, Iv, MinW, Env) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> nil;
        false ->
            E = al_car(Stk),
            Rest = al_cdr(Stk),
            Sp = xa_air_rt_s_read_span(E, Env),
            case ((not (Sp =:= nil orelse Sp =:= [])) andalso
                (al_nth(1, Sp) =:= Iv) andalso
                (al_nth(2, Sp) >= MinW)) of
                true -> true;
                false -> case (not (Sp =:= nil orelse Sp =:= [])) of
                    true -> xa_air_rt_s_expr_strict_hit_p(al_cons(al_nth(1, Sp), Rest), Iv, MinW, Env);
                    false -> case ((is_list(E) andalso E =/= []) andalso al_truthy(xa_air_proper_list_p(E))) of
                        true -> Op = al_car(E),
                        N = xa_list_len(E),
                        case ((N =:= 2) andalso al_truthy(xa_air_rt_s_unop_p(Op))) of
                            true -> xa_air_rt_s_expr_strict_hit_p(al_cons(al_nth(1, E), Rest), Iv, MinW, Env);
                            false -> case ((N =:= 3) andalso
                                (al_truthy(xa_air_rt_s_binop_p(Op)) orelse al_truthy(xa_air_rt_s_shift_p(Op)))) of
                                true -> xa_air_rt_s_expr_strict_hit_p([al_nth(1, E) | al_cons(al_nth(2, E), Rest)], Iv, MinW, Env);
                                false -> xa_air_rt_s_expr_strict_hit_p(Rest, Iv, MinW, Env)
                            end
                        end;
                        false -> xa_air_rt_s_expr_strict_hit_p(Rest, Iv, MinW, Env)
                    end
                end
            end
    end.

%% True when expression worklist `wl` has <= `lim` nodes and uses ONLY the strict positive allowlist of pure
%% side-effect-free Typed Alien-S operators (no calls, writes, MMIO, atomics, fences, or ISA intrinsics).
% local
% -spec xa_air_rt_s_ro_small_p(any(), integer()) -> any().
xa_air_rt_s_ro_small_p(Wl, Lim) ->
    case (Lim < 0) of
        true -> nil;
        false -> case (Wl =:= nil orelse Wl =:= []) of
            true -> true;
            false -> case (not al_pairp(al_car(Wl))) of
                true -> xa_air_rt_s_ro_small_p(al_cdr(Wl), al_wrap((Lim - 1)));
                false -> Hd = al_car(al_car(Wl)),
                case (is_atom(Hd) andalso
                    al_truthy(xa_air_rt_in_list_p(
                        Hd,
                        [
                            '+',
                            '-',
                            '*',
                            umulh,
                            mulh,
                            'bit-and',
                            'bit-or',
                            'bit-xor',
                            shl,
                            shr,
                            sar,
                            ctz,
                            clz,
                            popcnt,
                            'popcnt-swar',
                            bswap64,
                            neg,
                            'bit-not',
                            '=',
                            '!=',
                            '<',
                            '<=',
                            '>',
                            '>=',
                            'u<',
                            'u<=',
                            'u>',
                            'u>=',
                            'and',
                            'or',
                            'not',
                            'if',
                            len,
                            at,
                            'at-unchecked',
                            'load-u16',
                            'load-u32',
                            'load-u64',
                            'field-get',
                            sizeof,
                            offsetof
                        ]
                    ))) of
                    true -> xa_air_rt_s_ro_small_p(xa_append_fast(al_cdr(al_car(Wl)), al_cdr(Wl)), al_wrap((Lim - 1)));
                    false -> nil
                end
            end
        end
    end.

%% True when every `(name ty init)` binding in `bs` does not shadow `iv` and has a pure `init` within `lim` nodes.
% local
% -spec xa_air_rt_s_ro_binds_p(any(), any(), integer()) -> any().
xa_air_rt_s_ro_binds_p(Bs, Iv, Lim) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> true;
        false -> case ((is_list(Bs) andalso Bs =/= []) andalso
            al_truthy(xa_air_rt_s_form_p(al_car(Bs), 3)) andalso
            is_atom(al_car(al_car(Bs))) andalso
            (not (al_car(al_car(Bs)) =:= Iv)) andalso
            al_truthy(xa_air_rt_s_ro_small_p([al_nth(2, al_car(Bs))], Lim))) of
            true -> xa_air_rt_s_ro_binds_p(al_cdr(Bs), Iv, Lim);
            false -> nil
        end
    end.

%% Checks `let`/`let*` binding initializers strictly for a checked access at `iv` (`span >= min-w`), stopping
%% immediately if any initializer is not strictly pure or shadows `iv`. Returns `'hit`, `'stop`, or `'cont`.
% local
xa_air_rt_s_binds_strict_hit(Bs, Iv, MinW, Env) ->
    case (not (is_list(Bs) andalso Bs =/= [])) of
        true -> cont;
        false -> case (al_truthy(xa_air_rt_s_form_p(al_car(Bs), 3)) andalso is_atom(al_car(al_car(Bs)))) of
            true -> Init = al_nth(2, al_car(Bs)),
            case (not al_truthy(xa_air_rt_s_ro_small_p([Init], 64))) of
                true -> stop;
                false -> case al_truthy(xa_air_rt_s_expr_strict_hit_p([Init], Iv, MinW, Env)) of
                    true -> hit;
                    false -> case (al_car(al_car(Bs)) =:= Iv) of
                        true -> stop;
                        false -> xa_air_rt_s_binds_strict_hit(al_cdr(Bs), Iv, MinW, Env)
                    end
                end
            end;
            false -> stop
        end
    end.

%% True when statement list `xs` unconditionally evaluates a checked slice access at `iv` (`span >= min-w`)
%% before any observable side effect (writes, calls, MMIO, atomics, ISA), control-flow branch/exit, or `iv` mutation.
% local
xa_air_rt_s_strict_access_p(Xs, Iv, MinW, Env) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> nil;
        false ->
            S = al_car(Xs),
            case (not ((is_list(S) andalso S =/= []) andalso al_truthy(xa_air_proper_list_p(S)))) of
                true -> nil;
                false ->
                    Op = al_car(S),
                    N = xa_list_len(S),
                    case (((Op =:= 'let') orelse (Op =:= 'let*')) andalso (N >= 3)) of
                        true -> Br = xa_air_rt_s_binds_strict_hit(al_nth(1, S), Iv, MinW, Env),
                        case (Br =:= hit) of
                            true -> true;
                            false -> case (Br =:= stop) of
                                true -> nil;
                                false -> xa_air_rt_s_strict_access_p(al_cdr(al_cdr(S)), Iv, MinW, Env)
                            end
                        end;
                        false -> case ((Op =:= 'set!') andalso (N =:= 3)) of
                            true -> Rhs = al_nth(2, S),
                            case (not al_truthy(xa_air_rt_s_ro_small_p([Rhs], 64))) of
                                true -> nil;
                                false -> case al_truthy(xa_air_rt_s_expr_strict_hit_p([Rhs], Iv, MinW, Env)) of
                                    true -> true;
                                    false -> case (al_nth(1, S) =:= Iv) of
                                        true -> nil;
                                        false -> xa_air_rt_s_strict_access_p(al_cdr(Xs), Iv, MinW, Env)
                                    end
                                end
                            end;
                            false -> case ((Op =:= 'if') andalso ((N =:= 3) orelse (N =:= 4))) of
                                true -> case al_truthy(xa_air_rt_s_ro_small_p([al_nth(1, S)], 64)) of
                                    true ->
                                        xa_air_rt_s_expr_strict_hit_p([al_nth(1, S)], Iv, MinW, Env);
                                    false -> nil
                                end;
                                false -> case ((Op =:= return) andalso (N =:= 2)) of
                                    true -> case al_truthy(xa_air_rt_s_ro_small_p([al_nth(1, S)], 64)) of
                                        true ->
                                            xa_air_rt_s_expr_strict_hit_p([al_nth(1, S)], Iv, MinW, Env);
                                        false -> nil
                                    end;
                                    false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['put!', 'put-u16!', 'put-u32!', 'put-u64!'])) andalso
                                        (N =:= 4)) of
                                        true -> W = case (Op =:= 'put!') of
                                            true -> 1;
                                            false -> case (Op =:= 'put-u16!') of
                                                true -> 2;
                                                false -> case (Op =:= 'put-u32!') of
                                                    true -> 4;
                                                    false -> 8
                                                end
                                            end
                                        end,
                                        case al_truthy(xa_air_rt_s_ro_small_p([al_nth(2, S), al_nth(3, S)], 64)) of
                                            true ->
                                                case ((al_nth(2, S) =:= Iv) andalso (W >= MinW)) of
                                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                    _ ->
                                                        xa_air_rt_s_expr_strict_hit_p([al_nth(2, S), al_nth(3, S)], Iv, MinW, Env)
                                                end;
                                            false -> nil
                                        end;
                                        false -> case (Op =:= progn) of
                                            true -> xa_air_rt_s_strict_access_p(xa_append_fast(al_cdr(S), al_cdr(Xs)), Iv, MinW, Env);
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Shared 2x stride-`2*k` bottom-tested loop builder; returns `(cons inv2 bot2)` when zero guards remain, else `nil`.
% local
xa_air_rt_s_u2_build(ISym, K, BForm, BAtom, BrkStep, Env2, Fs, Assigned, Depth) ->
    K2 = al_wrap((K * 2)),
    Step1 = xa_air_rt_s_subst_sym_stk(BrkStep, ISym, ['+', ISym, K]),
    U2Body = xa_append_fast(BrkStep, xa_append_fast(Step1, [['set!', ISym, ['+', ISym, K2]]])),
    XU2 = [while | al_cons(['<=', ISym, ['-', BForm, K2]], U2Body)],
    FsU2 = xa_air_rt_s_fact_add(Fs, xa_air_rt_s_zero(), BAtom, (0 - K2)),
    RU2 = xa_air_rt_s_while_fix(
        XU2,
        Env2,
        xa_air_rt_s_elim_all(FsU2, Assigned),
        xa_air_rt_s_loop_cands(Assigned, FsU2, Assigned, nil),
        nil,
        Assigned
    ),
    case (not (xa_air_rt_s_guard_count([al_car(RU2)], 0) =:= 0)) of
        true -> nil;
        false ->
            Inv2 = al_sym(("xa-s-inv2-" ++ al_str(Depth) ++ "-0")),
            [Inv2 | [while | al_cons(['==', 1, 1], (al_cdr(al_cdr(al_car(RU2))) ++ [['if', ['>', ISym, Inv2], [break]]]))]]
    end.

%% True when statement `s` unconditionally exits via `return` or `break` (directly or as the tail of `let`/`let*`/`progn`).
% local
xa_air_rt_s_exit_stmt_p(S) ->
    case (not ((is_list(S) andalso S =/= []) andalso al_truthy(xa_air_proper_list_p(S)))) of
        true -> nil;
        false -> case ((al_car(S) =:= return) orelse (al_car(S) =:= break)) of
            true -> true;
            false -> case (((al_car(S) =:= 'let') orelse (al_car(S) =:= 'let*')) andalso (xa_list_len(S) >= 3)) of
                true -> xa_air_rt_s_exit_stmt_p(al_cdr(xa_air_rt_s_split_last(al_cdr(al_cdr(S)), nil)));
                false -> case ((al_car(S) =:= progn) andalso al_pairp(al_cdr(S))) of
                    true -> xa_air_rt_s_exit_stmt_p(al_cdr(xa_air_rt_s_split_last(al_cdr(S), nil)));
                    false -> nil
                end
            end
        end
    end.

%% Rewrites a read-only single-statement early-exit scan `body` ending literally in `(set! i (+ i k))` (or `(+ k i)`)
%% into `(cons direct-p rewritten-step)`, or `nil` when ineligible.
% local
xa_air_rt_s_scan_to_break(Body, ISym, K) ->
    Sp = xa_air_rt_s_split_last(Body, nil),
    Prefix = al_car(Sp),
    Last = al_cdr(Sp),
    StepOk = case al_truthy(xa_air_rt_s_form_p(Last, 3)) of
        true ->
            case (al_car(Last) =:= 'set!') of
                true ->
                    case (al_nth(1, Last) =:= ISym) of
                        true ->
                            case al_truthy(xa_air_rt_s_form_p(al_nth(2, Last), 3)) of
                                true ->
                                    ((al_car(al_nth(2, Last)) =:= '+') andalso
                                        (((al_nth(1, al_nth(2, Last)) =:= ISym) andalso (al_nth(2, al_nth(2, Last)) =:= K)) orelse
                                            ((al_nth(1, al_nth(2, Last)) =:= K) andalso (al_nth(2, al_nth(2, Last)) =:= ISym))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case ((not al_truthy(StepOk)) orelse
        (Prefix =:= nil orelse Prefix =:= []) orelse
        (not al_null(al_cdr(Prefix)))) of
        true -> nil;
        false ->
            S = al_car(Prefix),
            case (al_truthy(xa_air_rt_s_form_p(S, 3)) andalso
                (al_car(S) =:= 'if') andalso
                al_truthy(xa_air_rt_s_exit_stmt_p(al_nth(2, S))) andalso
                al_truthy(xa_air_rt_s_ro_small_p([al_nth(1, S)], 30))) of
                true -> LitRet = case al_truthy(xa_air_rt_s_form_p(al_nth(2, S), 2)) of
                    true ->
                        case (al_car(al_nth(2, S)) =:= return) of
                            true ->
                                xa_air_rt_s_i64_lit_p(al_nth(1, al_nth(2, S)));
                            false -> nil
                        end;
                    false -> nil
                end,
                [LitRet | [
    [
        'if',
        al_nth(1, S),
        case al_truthy(LitRet) of
            true -> al_nth(2, S);
            false -> [break]
        end
    ]
]];
                false -> case ((is_list(S) andalso S =/= []) andalso
                    ((al_car(S) =:= 'let*') orelse (al_car(S) =:= 'let')) andalso
                    (xa_list_len(S) =:= 3) andalso
                    al_truthy(xa_air_rt_s_form_p(al_nth(2, S), 3)) andalso
                    (al_car(al_nth(2, S)) =:= 'if') andalso
                    al_truthy(xa_air_rt_s_exit_stmt_p(al_nth(2, al_nth(2, S)))) andalso
                    al_truthy(xa_air_rt_s_ro_binds_p(al_nth(1, S), ISym, 30)) andalso
                    al_truthy(xa_air_rt_s_ro_small_p([al_nth(1, al_nth(2, S))], 25))) of
                    true -> [nil | [[al_car(S), al_nth(1, S), ['if', al_nth(1, al_nth(2, S)), [break]]]]];
                    false -> nil
                end
            end
    end.

%% Builds a 2x-unrolled stride-`2*k` pre-loop before the 1x cleanup when `body` is a small read-only early-exit scan
%% ending strictly in `(set! i (+ i k))` and `i` is the sole loop-mutated local, else `nil`.
% local
xa_air_rt_s_try_unroll_2x(ISym, K, BForm, BExp, BAtom, Body, Env, Env2, Fs, Assigned, Depth, R1) ->
    Sb = case ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
        (Assigned =:= [al_str(ISym)]) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body))) of
        true -> xa_air_rt_s_scan_to_break(Body, ISym, K);
        false -> nil
    end,
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false ->
            Ub = xa_air_rt_s_u2_build(ISym, K, BForm, BAtom, al_cdr(Sb), Env2, Fs, Assigned, Depth),
            case (Ub =:= nil orelse Ub =:= []) of
                true -> nil;
                false ->
                    Inv2 = al_car(Ub),
                    Bot2 = al_cdr(Ub),
                    K2 = al_wrap((K * 2)),
                    Inv1 = al_sym(("xa-s-inv-" ++ al_str(Depth) ++ "-0")),
                    WrapE = ['+', ISym, K],
                    R1Body = al_cdr(al_cdr(al_car(R1))),
                    Tail1 = case al_truthy(al_car(Sb)) of
                        true -> ['if', ['<=', ISym, Inv1], al_cons(progn, R1Body)];
                        false -> [while | al_cons(['<=', ISym, Inv1], R1Body)]
                    end,
                    U2If = ['if', ['>=', BExp, K2], ['let', [[Inv2, i64, ['-', Inv1, K]]], Bot2]],
                    [
                        'if',
                        ['>=', BExp, K],
                        [
                            'let',
                            [[Inv1, i64, ['-', BExp, K]]],
                            U2If,
                            Tail1,
                            ['if', ['and', ['>', ISym, Inv1], ['<', WrapE, 0]], [trap, bounds]]
                        ]
                    ]
            end
    end.

%% Theorem 1: zero-slow-loop lowering for `(while (<= (+ i K) bound) body...)` when `i == 0` on entry, exact step `K`,
%% no `continue`, strict checked slice access of span >= `K` at `i`, and `fs + (K <= bound)` elides every guard.
% local
xa_air_rt_s_try_zero_slow_add(X, Env, Env2, Fs, Assigned, Depth, Brk) ->
    C = al_nth(1, X),
    Body = al_cdr(al_cdr(X)),
    case (not ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
        al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        (al_car(C) =:= '<=') andalso
        (not al_truthy(xa_air_rt_s_has_continue_p(Body))))) of
        true -> nil;
        false ->
            M = xa_air_rt_s_match_add_cmp(C, Env, Assigned),
            case (M =:= nil orelse M =:= []) of
                true -> nil;
                false ->
                    ISym = al_nth(0, M),
                    K = al_nth(1, M),
                    BForm = al_nth(2, M),
                    BAtom = al_nth(3, M),
                    INm = al_str(ISym),
                    Z = xa_air_rt_s_zero(),
                    case (not (al_truthy(xa_air_rt_s_prove(Fs, Z, INm, 0)) andalso
                        al_truthy(xa_air_rt_s_prove(Fs, INm, Z, 0)) andalso
                        al_truthy(xa_air_rt_s_step_walk(Body, ISym, K, nil)) andalso
                        al_truthy(xa_air_rt_s_strict_access_p(Body, ISym, K, Env)))) of
                        true -> nil;
                        false ->
                            FsF = xa_air_rt_s_fact_add(Fs, Z, BAtom, (0 - K)),
                            XInv = [while | al_cons(['<=', ISym, ['-', BForm, K]], Body)],
                            Cands = xa_air_rt_s_loop_cands(Assigned, FsF, Assigned, nil),
                            Base = xa_air_rt_s_elim_all(FsF, Assigned),
                            R2 = xa_air_rt_s_while_fix(XInv, Env2, Base, Cands, Brk, Assigned),
                            case (not (xa_air_rt_s_guard_count([al_car(R2)], 0) =:= 0)) of
                                true -> nil;
                                false ->
                                    BExp = xa_air_rt_s_expr(BForm, i64, Env, Fs),
                                    U2 = xa_air_rt_s_try_unroll_2x(ISym, K, BForm, BExp, BAtom, Body, Env, Env2, Fs, Assigned, Depth, R2),
                                    case (not (U2 =:= nil orelse U2 =:= [])) of
                                        true -> [U2, xa_air_rt_s_join(Fs, al_nth(1, R2)), nil, Brk];
                                        false ->
                                            InvSym = al_sym(("xa-s-inv-" ++ al_str(Depth) ++ "-0")),
                                            WrapE = ['+', ISym, K],
                                            ExitChk = ['if', ['>', ISym, InvSym], [progn, ['if', ['<', WrapE, 0], [trap, bounds]], [break]]],
                                            BotLoop = [while | al_cons(['==', 1, 1], (al_cdr(al_cdr(al_car(R2))) ++ [ExitChk]))],
                                            Stmt = ['if', ['>=', BExp, K], ['let', [[InvSym, i64, ['-', BExp, K]]], BotLoop]],
                                            [Stmt, xa_air_rt_s_join(Fs, al_nth(1, R2)), nil, Brk]
                                    end
                            end
                    end
            end
    end.

%% Theorem 2: zero-slow-loop lowering for `(while (<|<= i bound) body...)` with single monotonic IV `i` not proven `>= 0`
%% on entry, no `continue`, strict checked slice access at `i`, and `fs + (0 <= i)` eliding every guard in `body`.
%% Emits `(if (<|<= i bound) (progn (if (< i 0) (trap bounds)) (while 1 fast-body (if (not-op i bound) (break)))))`.
% local
xa_air_rt_s_try_zero_slow_iv(X, Env, Fs, Ivs, R2, Depth, Assigned, Brk) ->
    C = al_nth(1, X),
    Body = al_cdr(al_cdr(X)),
    case (not ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
        (is_list(Ivs) andalso Ivs =/= []) andalso
        al_null(al_cdr(Ivs)) andalso
        al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        ((al_car(C) =:= '<') orelse (al_car(C) =:= '<=')) andalso
        (al_nth(1, C) =:= al_car(Ivs)) andalso
        (not al_truthy(xa_air_rt_s_has_continue_p(Body))) andalso
        al_truthy(xa_air_rt_s_strict_access_p(Body, al_car(Ivs), 1, Env)))) of
        true -> nil;
        false ->
            ISym = al_car(Ivs),
            BExp = xa_air_rt_s_expr(al_nth(2, C), i64, Env, Fs),
            CExp = [al_car(C), ISym, BExp],
            NegC = [
                case (al_car(C) =:= '<') of
                    true -> '>=';
                    false -> '>'
                end,
                ISym,
                BExp
            ],
            BotLoop = [while | al_cons(['==', 1, 1], (al_cdr(al_cdr(al_car(R2))) ++ [['if', NegC, [break]]]))],
            Stmt = ['if', CExp, [progn, ['if', ['<', ISym, 0], [trap, bounds]], BotLoop]],
            [Stmt, xa_air_rt_s_join(xa_air_rt_s_cond_facts(C, nil, Env, Fs), al_nth(1, R2)), nil, Brk]
    end.

%% Tries one versioning fact set `fs-cand` for loop `x`; returns `(list r-cand guard-count)`.
% local
xa_air_rt_s_try_ver(X, Env2, FsCand, Assigned, Brk) ->
    Rc = xa_air_rt_s_while_fix(
        X,
        Env2,
        xa_air_rt_s_elim_all(FsCand, Assigned),
        xa_air_rt_s_loop_cands(Assigned, FsCand, Assigned, nil),
        Brk,
        Assigned
    ),
    [Rc, xa_air_rt_s_guard_count([al_car(Rc)], 0)].

%% Selects and emits the cleanest versioned loop (preferring zero-slow-loop, IV-only, lens-only, then combined) or `r1`.
% local
xa_air_rt_s_while_version(X, Env, Env2, Fs, Assigned, Depth, Brk, R1, G1, Lens, Ivs) ->
    ZsAdd = xa_air_rt_s_try_zero_slow_add(X, Env, Env2, Fs, Assigned, Depth, Brk),
    case (not (ZsAdd =:= nil orelse ZsAdd =:= [])) of
        true -> ZsAdd;
        false ->
            TryIv = case (Ivs =:= nil orelse Ivs =:= []) of
                true -> nil;
                false -> xa_air_rt_s_try_ver(X, Env2, xa_air_rt_s_nonneg_ivs(Ivs, Fs), Assigned, Brk)
            end,
            GIv = case (TryIv =:= nil orelse TryIv =:= []) of
                true -> G1;
                false -> al_nth(1, TryIv)
            end,
            ZsIv = case ((not (TryIv =:= nil orelse TryIv =:= [])) andalso (GIv =:= 0)) of
                true -> xa_air_rt_s_try_zero_slow_iv(X, Env, Fs, Ivs, al_nth(0, TryIv), Depth, Assigned, Brk);
                false -> nil
            end,
            case (not (ZsIv =:= nil orelse ZsIv =:= [])) of
                true -> ZsIv;
                false ->
                    TryLn = case ((GIv =:= 0) orelse (Lens =:= nil orelse Lens =:= [])) of
                        true -> nil;
                        false -> xa_air_rt_s_try_ver(X, Env2, xa_air_rt_s_nonneg_lens(Lens, Fs), Assigned, Brk)
                    end,
                    GLn = case (TryLn =:= nil orelse TryLn =:= []) of
                        true -> G1;
                        false -> al_nth(1, TryLn)
                    end,
                    TryB = case ((GIv =:= 0) orelse
                        (GLn =:= 0) orelse
                        (Ivs =:= nil orelse Ivs =:= []) orelse
                        (Lens =:= nil orelse Lens =:= [])) of
                        true -> nil;
                        false ->
                            xa_air_rt_s_try_ver(
                                X,
                                Env2,
                                xa_air_rt_s_nonneg_ivs(Ivs, xa_air_rt_s_nonneg_lens(Lens, Fs)),
                                Assigned,
                                Brk
                            )
                    end,
                    GB = case (TryB =:= nil orelse TryB =:= []) of
                        true -> G1;
                        false -> al_nth(1, TryB)
                    end,
                    case ((not (TryIv =:= nil orelse TryIv =:= [])) andalso
                        (GIv < G1) andalso
                        (GIv =< GLn) andalso
                        (GIv =< GB)) of
                        true -> R2 = al_nth(0, TryIv),
                        [
                            [
                                'if',
                                xa_air_rt_s_ivs_test(Ivs),
                                xa_air_rt_s_hoist_while(al_car(R1), Assigned, Depth),
                                xa_air_rt_s_hoist_while(al_car(R2), Assigned, Depth)
                            ],
                            xa_air_rt_s_join(al_nth(1, R2), al_nth(1, R1)),
                            nil,
                            Brk
                        ];
                        false -> case ((not (TryLn =:= nil orelse TryLn =:= [])) andalso (GLn < G1) andalso (GLn =< GB)) of
                            true -> R2_1 = al_nth(0, TryLn),
                            [
                                xa_air_rt_s_emit_versioned(Lens, al_car(R1), al_car(R2_1), Fs, Depth, Assigned),
                                xa_air_rt_s_join(al_nth(1, R2_1), al_nth(1, R1)),
                                nil,
                                Brk
                            ];
                            false -> case ((not (TryB =:= nil orelse TryB =:= [])) andalso (GB < G1)) of
                                true -> R2_2 = al_nth(0, TryB),
                                [
                                    [
                                        'if',
                                        ['or', xa_air_rt_s_lens_test(Lens), xa_air_rt_s_ivs_test(Ivs)],
                                        xa_air_rt_s_hoist_while(al_car(R1), Assigned, Depth),
                                        xa_air_rt_s_hoist_while(al_car(R2_2), Assigned, Depth)
                                    ],
                                    xa_air_rt_s_join(al_nth(1, R2_2), al_nth(1, R1)),
                                    nil,
                                    Brk
                                ];
                                false -> [
                                    xa_air_rt_s_hoist_and_invert(al_car(R1), al_nth(1, X), Env, Fs, Assigned, Depth),
                                    al_nth(1, R1),
                                    al_nth(2, R1),
                                    al_nth(3, R1)
                                ]
                            end
                        end
                    end
            end
    end.

%% 2x-unrolls an already-proven zero-guard counted stride-8 scan `(while (<|<= i bound) ... (set! i (+ i 8)))`
%% on module leaves using `inv2 = bound - 16` (`bound >= 16`, so `i + 16 <= bound` never wraps even at `INT64_MAX`).
% local
xa_air_rt_s_try_unroll_2x_g0(X, Env, Env2, Fs, Assigned, Depth, R1) ->
    C = al_nth(1, X),
    Body = al_cdr(al_cdr(X)),
    Sb = case ((not al_null(xa_sb_get("xa-s-fns", Env))) andalso
        al_null(xa_sb_get("xa-s-nover", Env)) andalso
        al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
        ((al_car(C) =:= '<') orelse (al_car(C) =:= '<=')) andalso
        is_atom(al_nth(1, C)) andalso
        is_atom(al_nth(2, C)) andalso
        (Assigned =:= [al_str(al_nth(1, C))]) andalso
        (not al_truthy(xa_air_rt_in_list_p(al_str(al_nth(2, C)), Assigned))) andalso
        (xa_air_rt_s_binding(al_nth(1, C), Env) =:= i64) andalso
        (xa_air_rt_s_binding(al_nth(2, C), Env) =:= i64) andalso
        al_truthy(xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), al_str(al_nth(1, C)), 0)) andalso
        (not al_truthy(xa_air_rt_s_has_continue_p(Body))) andalso
        (is_list(Body) andalso Body =/= []) andalso
        al_pairp(al_cdr(Body)) andalso
        al_truthy(xa_air_rt_s_step_walk(Body, al_nth(1, C), 8, nil))) of
        true -> xa_air_rt_s_scan_to_break(Body, al_nth(1, C), 8);
        false -> nil
    end,
    case (Sb =:= nil orelse Sb =:= []) of
        true -> nil;
        false ->
            ISym = al_nth(1, C),
            BSym = al_nth(2, C),
            Ub = xa_air_rt_s_u2_build(ISym, 8, BSym, al_str(BSym), al_cdr(Sb), Env2, Fs, Assigned, Depth),
            case (Ub =:= nil orelse Ub =:= []) of
                true -> nil;
                false ->
                    [
                        progn,
                        [
                            'if',
                            ['>=', BSym, 16],
                            ['let', [[al_car(Ub), i64, ['-', BSym, 16]]], ['if', ['<=', ISym, al_car(Ub)], al_cdr(Ub)]]
                        ],
                        xa_air_rt_s_hoist_while(al_car(R1), Assigned, Depth)
                    ]
            end
    end.

%% Expands a while loop, unrolling tiny constant-trip loops or hoisting invariant test terms and versioning lengths/IVs.
xa_air_rt_s_while(X, Env, Fs, Brk) ->
    Ur = xa_air_rt_s_try_unroll_const(X, Env, Fs, Brk),
    case (not (Ur =:= nil orelse Ur =:= [])) of
        true -> Ur;
        false ->
            Assigned = xa_air_rt_s_assigned(al_cdr(al_cdr(X)), nil),
            D0 = xa_sb_get_val("xa-s-depth", Env),
            Depth = case (D0 =:= nil orelse D0 =:= []) of
                true -> 0;
                false -> D0
            end,
            Env2 = xa_sb_put("xa-s-depth", al_wrap((Depth + 1)), xa_sb_put("xa-s-nover", true, Env)),
            R1 = xa_air_rt_s_while_fix(
                X,
                Env2,
                xa_air_rt_s_elim_all(Fs, Assigned),
                xa_air_rt_s_loop_cands(Assigned, Fs, Assigned, nil),
                Brk,
                Assigned
            ),
            G1 = xa_air_rt_s_guard_count([al_car(R1)], 0),
            U2g0 = case (G1 =:= 0) of
                true -> xa_air_rt_s_try_unroll_2x_g0(X, Env, Env2, Fs, Assigned, Depth, R1);
                false -> nil
            end,
            case (not (U2g0 =:= nil orelse U2g0 =:= [])) of
                true -> [U2g0, al_nth(1, R1), al_nth(2, R1), al_nth(3, R1)];
                false ->
                    CanVer = ((G1 > 0) andalso al_null(xa_sb_get("xa-s-nover", Env))),
                    Lens0 = case al_truthy(CanVer) of
                        true -> xa_air_rt_s_loop_lens(xa_air_rt_s_syms([X], nil), Env, Fs, nil);
                        false -> nil
                    end,
                    Lens = case (Lens0 =:= nil orelse Lens0 =:= []) of
                        true -> nil;
                        false -> xa_air_rt_s_add_cond_bound(al_nth(1, X), Env, Fs, Assigned, Lens0)
                    end,
                    Ivs = case al_truthy(CanVer) of
                        true -> xa_air_rt_s_mono_ivs(Assigned, al_cdr(al_cdr(X)), Env, Fs, nil);
                        false -> nil
                    end,
                    case ((Lens =:= nil orelse Lens =:= []) andalso (Ivs =:= nil orelse Ivs =:= [])) of
                        true ->
                            [
                                xa_air_rt_s_hoist_and_invert(al_car(R1), al_nth(1, X), Env, Fs, Assigned, Depth),
                                al_nth(1, R1),
                                al_nth(2, R1),
                                al_nth(3, R1)
                            ];
                        false -> xa_air_rt_s_while_version(X, Env, Env2, Fs, Assigned, Depth, Brk, R1, G1, Lens, Ivs)
                    end
            end
    end.

%% Looks up a declared struct-layout descriptor `(size align field-map)` in env or fails with an error.
xa_air_rt_s_lookup_struct(Sname, Env) ->
    Nm = xa_air_rt_s_name(Sname),
    Stbl = xa_sb_get_val("xa-s-structs", Env),
    E = case (Stbl =:= nil orelse Stbl =:= []) of
        true -> nil;
        false -> xa_sb_get(Nm, Stbl)
    end,
    case (E =:= nil orelse E =:= []) of
        true -> error(("Alien-S: unknown struct-layout " ++ Nm));
        false -> al_cdr(E)
    end.

%% Looks up a field descriptor `(offset width)` inside a declared struct-layout or fails with an error.
xa_air_rt_s_lookup_field(Sname, Fname, Env) ->
    Sd = xa_air_rt_s_lookup_struct(Sname, Env),
    Fnm = xa_air_rt_s_name(Fname),
    Fe = xa_sb_get(Fnm, al_nth(2, Sd)),
    case (Fe =:= nil orelse Fe =:= []) of
        true -> error(("Alien-S: unknown field " ++ Fnm ++ " in struct-layout " ++ xa_air_rt_s_name(Sname)));
        false -> al_cdr(Fe)
    end.

%% Returns the byte width of a supported struct-layout field type (`u8`/`u16`/`u32`/`u64`/`i64`) or errors.
xa_air_rt_s_field_width(Ty) ->
    case (Ty =:= u8) of
        true -> 1;
        false -> case (Ty =:= u16) of
            true -> 2;
            false -> case (Ty =:= u32) of
                true -> 4;
                false -> case ((Ty =:= u64) orelse (Ty =:= i64)) of
                    true -> 8;
                    false -> error("Alien-S: struct-layout field type must be u8, u16, u32, u64, or i64")
                end
            end
        end
    end.

%% Rounds non-negative byte offset up to the next multiple of power-of-two alignment `align`.
xa_air_rt_s_align_up(Off, Align) ->
    Rem = al_mod(Off, Align),
    case (Rem == 0) of
        true -> Off;
        false -> (Off + (Align - Rem))
    end.

%% Parses struct-layout fields into `(total-size max-align field-map)`, enforcing natural or packed alignment.
xa_air_rt_s_parse_fields(Fs, PackedP, Off, Maxa, Fmap) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true ->
            Tot = case al_truthy(PackedP) of
                true -> Off;
                false -> xa_air_rt_s_align_up(Off, Maxa)
            end,
            case (Tot > 65536) of
                true -> error("Alien-S: struct-layout exceeds 65536-byte limit");
                false -> [Tot, Maxa, Fmap]
            end;
        false ->
            F = al_car(Fs),
            Ok = case al_truthy(xa_air_rt_s_form_p(F, 2)) of
                true -> true;
                false -> error("Alien-S: expected (field type) in struct-layout")
            end,
            Fnm = xa_air_rt_s_name(al_car(F)),
            Dup = case al_null(xa_sb_get(Fnm, Fmap)) of
                true -> true;
                false -> error(("Alien-S: duplicate struct field " ++ Fnm))
            end,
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
            xa_air_rt_s_parse_fields(al_cdr(Fs), PackedP, (Aoff + W), Nmaxa, xa_sb_put(Fnm, [Aoff, W], Fmap))
    end.

%% Parses one `(struct-layout [:packed] Name (field ty) ...)` form and inserts it into `stbl`.
xa_air_rt_s_parse_struct(Form, Stbl) ->
    Rest = al_cdr(Form),
    PackedP = ((is_list(Rest) andalso Rest =/= []) andalso
        is_atom(al_car(Rest)) andalso
        (al_str(al_car(Rest)) =:= ":packed")),
    After = case al_truthy(PackedP) of
        true -> al_cdr(Rest);
        false -> Rest
    end,
    case (not ((is_list(After) andalso After =/= []) andalso al_pairp(al_cdr(After)))) of
        true -> error("Alien-S: expected (struct-layout [:packed] Name (field ty) ...)");
        false ->
            Snm = xa_air_rt_s_name(al_car(After)),
            Dup = case al_null(xa_sb_get(Snm, Stbl)) of
                true -> true;
                false -> error(("Alien-S: duplicate struct-layout " ++ Snm))
            end,
            Desc = xa_air_rt_s_parse_fields(al_cdr(After), PackedP, 0, 1, #{}),
            xa_sb_put(Snm, Desc, Stbl)
    end.

%% Returns true if `s` starts with prefix `pfx`.
xa_air_rt_s_pfx_p(S, Pfx) ->
    N = al_len(Pfx),
    ((al_len(S) >= N) andalso (al_sub(S, 0, N) =:= Pfx)).

%% Validates a module-level typed Alien-S leaf name, rejecting reserved runtime and assembler namespaces.
xa_air_rt_s_mod_fn_name(X) ->
    Nm = xa_air_rt_s_name(X),
    case (al_truthy(xa_air_rt_s_pfx_p(Nm, "rt_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "xa_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "m4b_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "acr_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "xfn_")) orelse
        al_truthy(xa_air_rt_s_pfx_p(Nm, "alien_")) orelse
        (Nm =:= "main")) of
        true -> error(("Alien-S: reserved leaf name " ++ Nm));
        false -> Nm
    end.

%% Extracts parameter kinds (`i64`, `slice-ro`, `slice-mut`) and flattened ABI word count for a leaf signature.
xa_air_rt_s_param_kinds(Ps, KindsRev, Nwords) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true ->
            case (Nwords > 6) of
                true -> error("Alien-S: leaf exceeds 6 flattened ABI parameter words");
                false -> lists:reverse(KindsRev)
            end;
        false ->
            P = al_car(Ps),
            Ok = case al_truthy(xa_air_rt_s_form_p(P, 2)) of
                true -> true;
                false -> error("Alien-S: expected (name type) parameter")
            end,
            Ty = al_nth(1, P),
            case (Ty =:= i64) of
                true -> xa_air_rt_s_param_kinds(al_cdr(Ps), al_cons(i64, KindsRev), al_wrap((Nwords + 1)));
                false -> case (Ty =:= [slice, u8]) of
                    true -> xa_air_rt_s_param_kinds(al_cdr(Ps), al_cons('slice-ro', KindsRev), al_wrap((Nwords + 2)));
                    false -> case (Ty =:= [slice, u8, mut]) of
                        true -> xa_air_rt_s_param_kinds(al_cdr(Ps), al_cons('slice-mut', KindsRev), al_wrap((Nwords + 2)));
                        false -> error("Alien-S: expected i64, (slice u8), or (slice u8 mut) parameter")
                    end
                end
            end
    end.

%% Typechecks and lowers arguments for `(call-leaf callee arg...)`, checking slice mutability and double-mut lint.
xa_air_rt_s_call_args(Args, Kinds, Env, Fs, SeenSl, Acc) ->
    case ((Args =:= nil orelse Args =:= []) andalso (Kinds =:= nil orelse Kinds =:= [])) of
        true -> lists:reverse(Acc);
        false -> case ((Args =:= nil orelse Args =:= []) orelse (Kinds =:= nil orelse Kinds =:= [])) of
            true -> error("Alien-S: call-leaf argument count mismatch");
            false -> A = al_car(Args),
            K = al_car(Kinds),
            case (K =:= i64) of
                true -> xa_air_rt_s_call_args(
                    al_cdr(Args),
                    al_cdr(Kinds),
                    Env,
                    Fs,
                    SeenSl,
                    al_cons(xa_air_rt_s_expr(A, i64, Env, Fs), Acc)
                );
                false -> case ((K =:= 'slice-ro') orelse (K =:= 'slice-mut')) of
                    true -> Sl = case (K =:= 'slice-mut') of
                        true -> xa_air_rt_s_mut_slice(A, Env);
                        false -> xa_air_rt_s_slice(A, Env)
                    end,
                    Snm = xa_air_rt_s_name(A),
                    Prev = xa_sb_get(Snm, SeenSl),
                    IsMut = (K =:= 'slice-mut'),
                    AliasOk = case ((not (Prev =:= nil orelse Prev =:= [])) andalso
                        (al_truthy(IsMut) orelse al_truthy(al_cdr(Prev)))) of
                        true -> error(("Alien-S: call-leaf passes same slice twice with mutable access: " ++ Snm));
                        false -> true
                    end,
                    Seen1 = xa_sb_put(
                        Snm,
                        case IsMut of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                case (not (Prev =:= nil orelse Prev =:= [])) of true -> al_cdr(Prev); false -> nil end
                        end,
                        SeenSl
                    ),
                    xa_air_rt_s_call_args(
                        al_cdr(Args),
                        al_cdr(Kinds),
                        Env,
                        Fs,
                        Seen1,
                        [al_nth(1, Sl) | al_cons(al_nth(3, Sl), Acc)]
                    );
                    false -> error("Alien-S: internal invalid call-leaf parameter kind")
                end
            end
        end
    end.

%% Parses optional `(attrs isr)` immediately after `-> i64` on a Typed Alien-S `def`, returning `(isr-p . body-stmts)`.
xa_air_rt_s_parse_def_attrs(Tail) ->
    case ((is_list(Tail) andalso Tail =/= []) andalso
        al_pairp(al_car(Tail)) andalso
        al_truthy(xa_air_proper_list_p(al_car(Tail))) andalso
        (al_car(al_car(Tail)) =:= attrs)) of
        true ->
            As = al_cdr(al_car(Tail)),
            Body = al_cdr(Tail),
            _Body = case (is_list(Body) andalso Body =/= []) of
                true -> true;
                false -> error("Alien-S: missing body statements after (attrs ...)")
            end,
            al_cons(xa_air_rt_s_check_def_attrs(As, nil), Body);
        false -> al_cons(nil, Tail)
    end.

%% Validates Typed Alien-S leaf attributes (currently only `isr`) and returns true when `isr` is present.
xa_air_rt_s_check_def_attrs(As, IsrP) ->
    case (As =:= nil orelse As =:= []) of
        true -> IsrP;
        false ->
            A = al_car(As),
            case (A =:= isr) of
                true -> xa_air_rt_s_check_def_attrs(al_cdr(As), true);
                false -> error(("Alien-S: unsupported leaf attribute " ++ format_sexp(A)))
            end
    end.

%% Selects a sync-bearing call only when the checked module graph marks the callee as doing I/O.
%% Enforces that `(attrs isr)` leaves may only call other `(attrs isr)` leaves.
xa_air_rt_s_expand_call_leaf(Callee, Args, Env, Fs) ->
    Cnm = xa_air_rt_s_name(Callee),
    Ftbl = xa_sb_get_val("xa-s-fns", Env),
    E = case (Ftbl =:= nil orelse Ftbl =:= []) of
        true -> nil;
        false -> xa_sb_get(Cnm, Ftbl)
    end,
    case (E =:= nil orelse E =:= []) of
        true -> error(("Alien-S: unknown call-leaf callee " ++ Cnm));
        false ->
            Info = al_cdr(E),
            CalleeIsr = al_car(Info),
            Kinds = al_cdr(Info),
            _Isr = case (al_truthy(xa_sb_get_val("xa-s-isr", Env)) andalso (not al_truthy(CalleeIsr))) of
                true -> error(("Alien-S: ISR leaf cannot call non-ISR leaf " ++ Cnm));
                false -> true
            end,
            Syncs = xa_sb_get_val("xa-s-syncs", Env),
            Op = case (xa_sb_get_val(Cnm, Syncs) =:= sync) of
                true -> 'xa-s-call-leaf-sync';
                false -> 'xa-s-call-leaf'
            end,
            [Op | al_cons(Cnm, xa_air_rt_s_call_args(Args, Kinds, Env, Fs, #{}, nil))]
    end.

%% Identifies the Typed Alien-S operations that introduce hardware I/O, ISA, or atomic synchronization.
xa_air_rt_s_io_op_p(Op) ->
    case (Op =:= 'fence-acq') of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Op =:= 'fence-rel') of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Op =:= 'fence-seq') of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Op =:= 'mmio-load-u8') of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Op =:= 'mmio-load-u16') of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Op =:= 'mmio-load-u32') of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Op =:= 'mmio-load-u64') of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Op =:= 'mmio-put-u8!') of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Op =:= 'mmio-put-u16!') of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Op =:= 'mmio-put-u32!') of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Op =:= 'mmio-put-u64!') of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Op =:= 'atomic-load-acq-u64') of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Op =:= 'atomic-store-rel-u64!') of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Op =:= 'atomic-cas-u64!') of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Op =:= 'atomic-xadd-u64!') of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case xa_air_rt_s_isa_expr_p(Op) of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case xa_air_rt_s_isa_stmt_p(Op) of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            xa_air_rt_s_isa_mv_p(Op)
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

%% Pushes let initializers, not bindings themselves: a variable name is not an operator.
xa_air_rt_s_push_inits(Bindings, Stk) ->
    case (not (is_list(Bindings) andalso Bindings =/= [])) of
        true -> Stk;
        false ->
            B = al_car(Bindings),
            xa_air_rt_s_push_inits(
                al_cdr(Bindings),
                case ((is_list(B) andalso B =/= []) andalso
                    al_truthy(xa_air_proper_list_p(B)) andalso
                    (xa_list_len(B) =:= 3)) of
                    true -> al_cons(al_nth(2, B), Stk);
                    false -> Stk
                end
            )
    end.

%% Collects dependencies as (distinct-callees . direct-sync) from expression and statement nodes.
xa_air_rt_s_collect_deps(Stk, Callees, Sync) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_cons(Callees, Sync);
        false ->
            X = al_car(Stk),
            Rest = al_cdr(Stk),
            case (not ((is_list(X) andalso X =/= []) andalso al_truthy(xa_air_proper_list_p(X)))) of
                true -> xa_air_rt_s_collect_deps(Rest, Callees, Sync);
                false ->
                    Op = al_car(X),
                    Args = al_cdr(X),
                    case (((Op =:= 'let') orelse (Op =:= 'let*')) andalso (is_list(Args) andalso Args =/= [])) of
                        true -> xa_air_rt_s_collect_deps(
                            xa_air_rt_s_push_inits(al_car(Args), xa_append_fast(al_cdr(Args), Rest)),
                            Callees,
                            Sync
                        );
                        false -> case ((Op =:= 'let-mv') andalso (is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
                            true -> xa_air_rt_s_collect_deps(xa_append_fast(al_cdr(Args), Rest), Callees, Sync);
                            false -> case ((Op =:= 'call-leaf') andalso (is_list(Args) andalso Args =/= []) andalso is_atom(al_car(Args))) of
                                true -> Nm = al_str(al_car(Args)),
                                Cs = case al_truthy(xa_air_rt_in_list_p(Nm, Callees)) of
                                    true -> Callees;
                                    false -> al_cons(Nm, Callees)
                                end,
                                xa_air_rt_s_collect_deps(xa_append_fast(al_cdr(Args), Rest), Cs, Sync);
                                false -> Tail = xa_append_fast(Args, Rest),
                                Todo = case (is_list(Op) andalso Op =/= []) of
                                    true -> al_cons(Op, Tail);
                                    false -> Tail
                                end,
                                xa_air_rt_s_collect_deps(
                                    Todo,
                                    Callees,
                                    case Sync of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            xa_air_rt_s_io_op_p(Op)
                                    end
                                )
                            end
                        end
                    end
            end
    end.

%% Queries already-completed callees in dependency order to propagate synchronization transitively.
xa_air_rt_s_sync_callee_p(Callees, State) ->
    case (Callees =:= nil orelse Callees =:= []) of
        true -> nil;
        false -> case (xa_sb_get_val(al_car(Callees), State) =:= sync) of
            true -> true;
            false -> xa_air_rt_s_sync_callee_p(al_cdr(Callees), State)
        end
    end.

%% Checks the leaf graph for cycles and finalizes each callee's synchronization effect before its callers.
xa_air_rt_s_dag_dfs(Stk, Edges, State) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> State;
        false ->
            Top = al_car(Stk),
            Kind = al_car(Top),
            Nm = al_cdr(Top),
            Mark = xa_sb_get_val(Nm, State),
            case (Kind =:= done) of
                true -> Dep = xa_sb_get_val(Nm, Edges),
                Sync = case (is_list(Dep) andalso Dep =/= []) of
                    true ->
                        case al_cdr(Dep) of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                xa_air_rt_s_sync_callee_p(al_car(Dep), State)
                        end;
                    false -> nil
                end,
                xa_air_rt_s_dag_dfs(
                    al_cdr(Stk),
                    Edges,
                    xa_sb_put(
                        Nm,
                        case al_truthy(Sync) of
                            true -> sync;
                            false -> nosync
                        end,
                        State
                    )
                );
                false -> case (Mark =:= gray) of
                    true -> error(("Alien-S: recursive call-leaf cycle involving " ++ Nm));
                    false -> case (not (Mark =:= nil orelse Mark =:= [])) of
                        true -> xa_air_rt_s_dag_dfs(al_cdr(Stk), Edges, State);
                        false -> Dep_1 = xa_sb_get_val(Nm, Edges),
                        xa_air_rt_s_dag_dfs(
                            xa_air_rt_s_push_visits(
                                case (is_list(Dep_1) andalso Dep_1 =/= []) of
                                    true -> al_car(Dep_1);
                                    false -> nil
                                end,
                                al_cons(al_cons(done, Nm), al_cdr(Stk))
                            ),
                            Edges,
                            xa_sb_put(Nm, gray, State)
                        )
                    end
                end
            end
    end.

%% Pushes `(visit . callee)` entries onto the DFS worklist.
xa_air_rt_s_push_visits(Cs, Stk) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> Stk;
        false -> xa_air_rt_s_push_visits(al_cdr(Cs), al_cons(al_cons(visit, al_car(Cs)), Stk))
    end.

%% Checks every leaf and returns the finalized name-to-sync-mark map.
xa_air_rt_s_check_dag(Names, Edges, State) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> State;
        false ->
            xa_air_rt_s_check_dag(
                al_cdr(Names),
                Edges,
                xa_air_rt_s_dag_dfs([al_cons(visit, al_car(Names))], Edges, State)
            )
    end.

%% Scans a typed Alien-S module's forms into `(structs fns edges def-forms def-names)`.
xa_air_rt_s_scan_mod(Forms, Stbl, Ftbl, Edges, Defs, Names) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> [Stbl, Ftbl, Edges, lists:reverse(Defs), lists:reverse(Names)];
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xa_air_proper_list_p(F)))) of
                true -> error("Alien-S: expected (struct-layout ...) or (def ...) in module");
                false -> case (al_car(F) =:= 'struct-layout') of
                    true -> xa_air_rt_s_scan_mod(al_cdr(Forms), xa_air_rt_s_parse_struct(F, Stbl), Ftbl, Edges, Defs, Names);
                    false -> case ((al_car(F) =:= def) andalso
                        (xa_list_len(F) >= 6) andalso
                        al_truthy(xa_air_proper_list_p(al_nth(2, F))) andalso
                        (al_nth(3, F) =:= '->') andalso
                        (al_nth(4, F) =:= i64)) of
                        true -> Nm = xa_air_rt_s_mod_fn_name(al_nth(1, F)),
                        Dup = case al_null(xa_sb_get(Nm, Ftbl)) of
                            true -> true;
                            false -> error(("Alien-S: duplicate leaf def " ++ Nm))
                        end,
                        Kinds = xa_air_rt_s_param_kinds(al_nth(2, F), nil, 0),
                        Ap = xa_air_rt_s_parse_def_attrs(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(F)))))),
                        IsrP = al_car(Ap),
                        Src = al_cdr(Ap),
                        Dep = xa_air_rt_s_collect_deps(Src, nil, nil),
                        xa_air_rt_s_scan_mod(
                            al_cdr(Forms),
                            Stbl,
                            xa_sb_put(Nm, al_cons(IsrP, Kinds), Ftbl),
                            xa_sb_put(Nm, Dep, Edges),
                            al_cons(F, Defs),
                            al_cons(Nm, Names)
                        );
                        false -> error("Alien-S: expected (struct-layout ...) or (def name (params...) -> i64 ...) in module")
                    end
                end
            end
    end.

%% Expands a typed Alien-S leaf with explicit struct-layout and sibling-leaf tables into a noguard routine form.
xa_air_rt_s_expand_in(Form, Stbl, Ftbl, Syncs) ->
    case (not ((is_list(Form) andalso Form =/= []) andalso
        al_truthy(xa_air_proper_list_p(Form)) andalso
        (xa_list_len(Form) >= 6) andalso
        (al_car(Form) =:= def) andalso
        al_truthy(xa_air_proper_list_p(al_nth(2, Form))) andalso
        (al_nth(3, Form) =:= '->') andalso
        (al_nth(4, Form) =:= i64))) of
        true -> error("Alien-S: expected (def name (params...) -> i64 statements...)");
        false ->
            Name = xa_air_rt_s_name(al_nth(1, Form)),
            P = xa_air_rt_s_params(al_nth(2, Form), #{}, nil, nil),
            Ap = xa_air_rt_s_parse_def_attrs(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Form)))))),
            IsrP = al_car(Ap),
            Src = al_cdr(Ap),
            Env0 = xa_sb_put(
                "xa-s-rel",
                xa_air_rt_s_relevant(Src, xa_air_rt_s_slice_syms(al_nth(2, Form), nil)),
                al_nth(0, P)
            ),
            Env1 = case (Stbl =:= nil orelse Stbl =:= []) of
                true -> Env0;
                false -> xa_sb_put("xa-s-structs", Stbl, Env0)
            end,
            Env2 = case (Ftbl =:= nil orelse Ftbl =:= []) of
                true -> Env1;
                false -> xa_sb_put("xa-s-syncs", Syncs, xa_sb_put("xa-s-fns", Ftbl, Env1))
            end,
            Env = case al_truthy(IsrP) of
                true -> xa_sb_put("xa-s-isr", true, Env2);
                false -> Env2
            end,
            Body = al_nth(0, xa_air_rt_s_stmts(Src, Env, nil, none, nil, nil)),
            Ptrs = al_nth(2, P),
            Stmts = case (Ptrs =:= nil orelse Ptrs =:= []) of
                true -> Body;
                false -> [['let' | al_cons(Ptrs, Body)]]
            end,
            Rattrs = case al_truthy(IsrP) of
                true -> [attrs, noguard, 'no-tc', isr];
                false -> case (Ftbl =:= nil orelse Ftbl =:= []) of
                    true -> [attrs, noguard];
                    false -> [attrs, noguard, 'no-tc']
                end
            end,
            ([routine, Name, al_nth(1, P), '->', [i64], Rattrs] ++ Stmts)
    end.

%% Expands a single standalone typed Alien-S leaf `(def name (params...) -> i64 stmts...)` into a noguard routine form.
xa_air_rt_s_expand(Form) ->
    xa_air_rt_s_expand_in(Form, nil, nil, nil).

%% Expands all def forms in a scanned module into routine ASTs in declaration order.
xa_air_rt_s_expand_defs(Defs, Stbl, Ftbl, Syncs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_rt_s_expand_defs(
                al_cdr(Defs),
                Stbl,
                Ftbl,
                Syncs,
                al_cons(xa_air_rt_s_expand_in(al_car(Defs), Stbl, Ftbl, Syncs), Acc)
            )
    end.

%% Expands a typed Alien-S module containing `(struct-layout ...)` and `(def ...)` leaves into noguard routines.
xa_air_rt_s_expand_mod(Forms) ->
    Sc = xa_air_rt_s_scan_mod(Forms, #{}, #{}, #{}, nil, nil),
    Stbl = al_nth(0, Sc),
    Ftbl = al_nth(1, Sc),
    Edges = al_nth(2, Sc),
    Defs = al_nth(3, Sc),
    Names = al_nth(4, Sc),
    Syncs = xa_air_rt_s_check_dag(Names, Edges, #{}),
    xa_air_rt_s_expand_defs(Defs, Stbl, Ftbl, Syncs, nil).

%% Returns `(e . K)` (`0 <= K <= 2147483647`) matching signed upper-bound on `i64` local `e` (`hi-p` = `t`: `>`/`>=`; `nil`: `<=`/`<`).
% local
xa_air_rt_s_urange_k(C, Env, HiP) ->
    case (not al_truthy(xa_air_rt_s_form_p(C, 3))) of
        true -> nil;
        false ->
            Op = al_car(C),
            A = al_nth(1, C),
            B = al_nth(2, C),
            S1 = case al_truthy(HiP) of
                true -> '>';
                false -> '<='
            end,
            S2 = case al_truthy(HiP) of
                true -> '<';
                false -> '>='
            end,
            W1 = case al_truthy(HiP) of
                true -> '>=';
                false -> '<'
            end,
            W2 = case al_truthy(HiP) of
                true -> '<=';
                false -> '>'
            end,
            P = case ((Op =:= S1) orelse (Op =:= W1)) of
                true -> al_cons(A, B);
                false -> case ((Op =:= S2) orelse (Op =:= W2)) of
                    true -> al_cons(B, A);
                    false -> nil
                end
            end,
            Adj = case ((Op =:= W1) orelse (Op =:= W2)) of
                true -> 1;
                false -> 0
            end,
            case ((not (P =:= nil orelse P =:= [])) andalso
                is_atom(al_car(P)) andalso
                is_number(al_cdr(P)) andalso
                (not is_float(al_cdr(P))) andalso
                (al_cdr(P) >= Adj) andalso
                (al_cdr(P) =< (2147483647 + Adj)) andalso
                (xa_air_rt_s_binding(al_car(P), Env) =:= i64)) of
                true -> al_cons(al_car(P), (al_cdr(P) - Adj));
                false -> nil
            end
    end.

%% Returns local `i64` symbol `e` when `c` is `(< e 0)`/`(> 0 e)` (`or-p` true) or `(>= e 0)`/`(<= 0 e)` (`or-p` nil).
% local
xa_air_rt_s_zero_cmp_sym(C, Env, OrP) ->
    O1 = case al_truthy(OrP) of
        true -> '<';
        false -> '>='
    end,
    O2 = case al_truthy(OrP) of
        true -> '>';
        false -> '<='
    end,
    case (not al_truthy(xa_air_rt_s_form_p(C, 3))) of
        true -> nil;
        false ->
            S = case ((al_car(C) =:= O1) andalso (al_nth(2, C) =:= 0)) of
                true -> al_nth(1, C);
                false -> case ((al_car(C) =:= O2) andalso (al_nth(1, C) =:= 0)) of
                    true -> al_nth(2, C);
                    false -> nil
                end
            end,
            case (is_atom(S) andalso (xa_air_rt_s_binding(S, Env) =:= i64)) of
                true -> S;
                false -> nil
            end
    end.

%% Fuses adjacent 1-bit-differing `(!= e C1)`+`(!= e C2)` (`and`) or `(= e C1)`+`(= e C2)` (`or`) on `i64` local `e`.
% local
xa_air_rt_s_fuse_1bit(C1, C2, Env, OrP) ->
    Op = case al_truthy(OrP) of
        true -> '=';
        false -> '!='
    end,
    case (al_truthy(xa_air_rt_s_form_p(C1, 3)) andalso
        al_truthy(xa_air_rt_s_form_p(C2, 3)) andalso
        (al_car(C1) =:= Op) andalso
        (al_car(C2) =:= Op) andalso
        is_atom(al_nth(1, C1)) andalso
        (al_nth(1, C1) =:= al_nth(1, C2)) andalso
        (xa_air_rt_s_binding(al_nth(1, C1), Env) =:= i64) andalso
        is_number(al_nth(2, C1)) andalso
        (not is_float(al_nth(2, C1))) andalso
        is_number(al_nth(2, C2)) andalso
        (not is_float(al_nth(2, C2))) andalso
        (al_nth(2, C1) >= 0) andalso
        (al_nth(2, C1) =< 2147483647) andalso
        (al_nth(2, C2) >= 0) andalso
        (al_nth(2, C2) =< 2147483647)) of
        true ->
            D = (al_nth(2, C1) bxor al_nth(2, C2)),
            case ((D > 0) andalso ((D band al_wrap((D - 1))) =:= 0)) of
                true -> [Op, ['bit-and', al_nth(1, C1), ['bit-not', D]], (al_nth(2, C1) band al_nth(2, C2))];
                false -> nil
            end;
        false -> nil
    end.

%% Fuses adjacent signed zero+bound comparisons or 1-bit-differing constant equalities in `or`/`and`.
%% Bit-exact for all 64-bit signed `e` (including `INT64_MIN` and `-1`) when `0 <= K <= 2^31 - 1`.
% local
xa_air_rt_s_fuse_urange(Cs, Env, OrP, Acc) ->
    JoinOp = case al_truthy(OrP) of
        true -> 'or';
        false -> 'and'
    end,
    Uop = case al_truthy(OrP) of
        true -> 'u>';
        false -> 'u<='
    end,
    case (Cs =:= nil orelse Cs =:= []) of
        true -> R = lists:reverse(Acc),
        case al_null(al_cdr(R)) of
            true -> al_car(R);
            false -> al_cons(JoinOp, R)
        end;
        false -> case al_null(al_cdr(Cs)) of
            true -> xa_air_rt_s_fuse_urange(nil, Env, OrP, al_cons(al_car(Cs), Acc));
            false -> C1 = al_car(Cs),
            C2 = al_car(al_cdr(Cs)),
            B1 = xa_air_rt_s_fuse_1bit(C1, C2, Env, OrP),
            S1 = case (B1 =:= nil orelse B1 =:= []) of
                true -> xa_air_rt_s_zero_cmp_sym(C1, Env, OrP);
                false -> nil
            end,
            P2 = case (S1 =:= nil orelse S1 =:= []) of
                true -> nil;
                false -> xa_air_rt_s_urange_k(C2, Env, OrP)
            end,
            S2 = case ((B1 =:= nil orelse B1 =:= []) andalso (P2 =:= nil orelse P2 =:= [])) of
                true -> xa_air_rt_s_zero_cmp_sym(C2, Env, OrP);
                false -> nil
            end,
            P1 = case (S2 =:= nil orelse S2 =:= []) of
                true -> nil;
                false -> xa_air_rt_s_urange_k(C1, Env, OrP)
            end,
            case (not (B1 =:= nil orelse B1 =:= [])) of
                true -> xa_air_rt_s_fuse_urange(al_cdr(al_cdr(Cs)), Env, OrP, al_cons(B1, Acc));
                false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                    (not (P2 =:= nil orelse P2 =:= [])) andalso
                    (S1 =:= al_car(P2))) of
                    true -> xa_air_rt_s_fuse_urange(al_cdr(al_cdr(Cs)), Env, OrP, al_cons([Uop, S1, al_cdr(P2)], Acc));
                    false -> case ((not (S2 =:= nil orelse S2 =:= [])) andalso
                        (not (P1 =:= nil orelse P1 =:= [])) andalso
                        (S2 =:= al_car(P1))) of
                        true -> xa_air_rt_s_fuse_urange(al_cdr(al_cdr(Cs)), Env, OrP, al_cons([Uop, S2, al_cdr(P1)], Acc));
                        false -> xa_air_rt_s_fuse_urange(al_cdr(Cs), Env, OrP, al_cons(C1, Acc))
                    end
                end
            end
        end
    end.

%% Drops operands of a top-level `and` proven true (or `or` proven false) by `fs`, fuses signed range checks on pure
%% `i64` locals into unsigned `(u> e K)` / `(u<= e K)`, and simplifies `(>=|< a (+ b 1))` when `b + 1` cannot overflow.
xa_air_rt_s_fold_cond(C, Env, Fs) ->
    case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= 'and') andalso al_pairp(al_cdr(C))) of
        true -> C1 = xa_air_rt_s_fold_and(C, Env, Fs),
        case ((is_list(C1) andalso C1 =/= []) andalso (al_car(C1) =:= 'and') andalso al_pairp(al_cdr(C1))) of
            true -> xa_air_rt_s_fuse_urange(al_cdr(C1), Env, nil, nil);
            false -> C1
        end;
        false -> case ((is_list(C) andalso C =/= []) andalso (al_car(C) =:= 'or') andalso al_pairp(al_cdr(C))) of
            true -> C1_1 = xa_air_rt_s_fold_or_loop(al_cdr(C), Env, Fs, nil),
            case ((is_list(C1_1) andalso C1_1 =/= []) andalso
                (al_car(C1_1) =:= 'or') andalso
                al_pairp(al_cdr(C1_1))) of
                true -> xa_air_rt_s_fuse_urange(al_cdr(C1_1), Env, true, nil);
                false -> C1_1
            end;
            false -> case (al_truthy(xa_air_rt_s_form_p(C, 3)) andalso
                ((al_car(C) =:= '>=') orelse (al_car(C) =:= '<')) andalso
                al_truthy(xa_air_rt_s_form_p(al_nth(2, C), 3)) andalso
                (al_car(al_nth(2, C)) =:= '+') andalso
                is_atom(al_nth(1, al_nth(2, C))) andalso
                (al_nth(2, al_nth(2, C)) =:= 1) andalso
                al_truthy(xa_air_rt_s_prove(Fs, al_str(al_nth(1, al_nth(2, C))), xa_air_rt_s_zero(), 4294967295))) of
                true -> [
                    case (al_car(C) =:= '>=') of
                        true -> '>';
                        false -> '<='
                    end,
                    al_nth(1, C),
                    al_nth(1, al_nth(2, C))
                ];
                false -> C
            end
        end
    end.

%% Walks `or` operands, skipping any proven false under `fs` and assuming each kept operand false for the rest.
xa_air_rt_s_fold_or_loop(Cs, Env, Fs, Acc) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> case al_null(al_cdr(Acc)) of
            true -> al_car(Acc);
            false -> al_cons('or', lists:reverse(Acc))
        end;
        false -> case (al_null(al_cdr(Cs)) andalso (Acc =:= nil orelse Acc =:= [])) of
            true -> al_car(Cs);
            false -> case al_truthy(xa_air_rt_s_proven_p(['not', al_car(Cs)], Env, Fs)) of
                true -> xa_air_rt_s_fold_or_loop(al_cdr(Cs), Env, Fs, Acc);
                false -> xa_air_rt_s_fold_or_loop(
                    al_cdr(Cs),
                    Env,
                    xa_air_rt_s_cond_facts(al_car(Cs), nil, Env, Fs),
                    al_cons(al_car(Cs), Acc)
                )
            end
        end
    end.

%% Combines `(or (< a 0) (< b K) rest...)` (`a`, `b` symbols, `1 <= K <= 4096`) into a single sign test
%% `(< (or (or a b) (- b K)) 0)`, sharing `xa-s-lim-0 = (- b K)` when `rest` checks `(> off (- b K))`.
%% Exact for all 64-bit signed `(a, b)` including `INT64_MIN`.
xa_air_rt_s_emit_if_fused(C, ThenS, ElseS, HasElse) ->
    case ((is_list(C) andalso C =/= []) andalso
        (al_car(C) =:= 'or') andalso
        al_pairp(al_cdr(C)) andalso
        al_pairp(al_cdr(al_cdr(C)))) of
        true -> C1 = al_nth(1, C),
        C2 = al_nth(2, C),
        Rest = al_cdr(al_cdr(al_cdr(C))),
        case (al_truthy(xa_air_rt_s_form_p(C1, 3)) andalso
            (al_car(C1) =:= '<') andalso
            is_atom(al_nth(1, C1)) andalso
            (al_nth(2, C1) =:= 0) andalso
            al_truthy(xa_air_rt_s_form_p(C2, 3)) andalso
            (al_car(C2) =:= '<') andalso
            is_atom(al_nth(1, C2)) andalso
            al_truthy(begin
                K = al_nth(2, C2),
                (is_number(K) andalso (not is_float(K)) andalso (K >= 1) andalso (K =< 4096))
            end)) of
            true -> A = al_nth(1, C1),
            B = al_nth(1, C2),
            K_1 = al_nth(2, C2),
            case ((is_list(Rest) andalso Rest =/= []) andalso
                al_null(al_cdr(Rest)) andalso
                al_truthy(xa_air_rt_s_form_p(al_car(Rest), 3)) andalso
                (al_car(al_car(Rest)) =:= '>') andalso
                (al_nth(2, al_car(Rest)) =:= ['-', B, K_1])) of
                true ->
                    Lim = 'xa-s-lim-0',
                    Nc = ['or', ['<', ['or', ['or', A, B], Lim], 0], ['>', al_nth(1, al_car(Rest)), Lim]],
                    [
                        'let',
                        [[Lim, i64, ['-', B, K_1]]],
                        case al_truthy(HasElse) of
                            true -> ['if', Nc, ThenS, ElseS];
                            false -> ['if', Nc, ThenS]
                        end
                    ];
                false ->
                    STest = ['<', ['or', ['or', A, B], ['-', B, K_1]], 0],
                    Nc_1 = case (Rest =:= nil orelse Rest =:= []) of
                        true -> STest;
                        false -> ['or' | al_cons(STest, Rest)]
                    end,
                    case al_truthy(HasElse) of
                        true -> ['if', Nc_1, ThenS, ElseS];
                        false -> ['if', Nc_1, ThenS]
                    end
            end;
            false -> case al_truthy(HasElse) of
                true -> ['if', C, ThenS, ElseS];
                false -> ['if', C, ThenS]
            end
        end;
        false -> case al_truthy(HasElse) of
            true -> ['if', C, ThenS, ElseS];
            false -> ['if', C, ThenS]
        end
    end.

%% True when worklist `wl` contains a `(continue)` outside any nested `while` loop (tail-recursive for Stage-0).
xa_air_rt_s_has_continue_p(Wl) ->
    case (not (is_list(Wl) andalso Wl =/= [])) of
        true -> nil;
        false -> F = al_car(Wl),
        case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= continue)) of
            true -> true;
            false -> case ((is_list(F) andalso F =/= []) andalso (al_car(F) =:= while)) of
                true -> xa_air_rt_s_has_continue_p(al_cdr(Wl));
                false -> case (is_list(F) andalso F =/= []) of
                    true -> xa_air_rt_s_has_continue_p([al_car(F) | al_cons(al_cdr(F), al_cdr(Wl))]);
                    false -> xa_air_rt_s_has_continue_p(al_cdr(Wl))
                end
            end
        end
    end.

%% True when symbol `a` is proven equal to symbol `b` in bounds facts `fs` (or syntactically identical).
xa_air_rt_s_sym_eq_p(A, B, Fs) ->
    case (A =:= B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case is_atom(A) of
                true ->
                    case is_atom(B) of
                        true ->
                            begin
                                An = al_str(A),
                                Bn = al_str(B),
                                case al_truthy(xa_air_rt_s_prove(Fs, An, Bn, 0)) of
                                    true ->
                                        xa_air_rt_s_prove(Fs, Bn, An, 0);
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Inverts a versioned fast loop `(while (<= v (- bound K)) body...)` into a single range guard plus bottom-tested loop
%% `(if (lens-test lens) slow (if (>= bound K) (let ((inv (- bound K))) (while 1 body... (if (> v inv) (break))))))`
%% whenever `v` is proven 0 on entry, `1 <= K <= 4096`, `bound` is invariant and non-wrapping for `bound - K`, and `body` has no `continue`.
xa_air_rt_s_try_invert_versioned(Lens, SlowHoisted, FastStmt, Fs, Depth, Assigned) ->
    case ((Lens =:= nil orelse Lens =:= []) orelse
        (not (is_list(FastStmt) andalso FastStmt =/= [])) orelse
        (not (al_car(FastStmt) =:= while))) of
        true -> nil;
        false ->
            CondE = al_nth(1, FastStmt),
            Body = al_cdr(al_cdr(FastStmt)),
            case (al_truthy(xa_air_rt_s_form_p(CondE, 3)) andalso
                (al_car(CondE) =:= '<=') andalso
                is_atom(al_nth(1, CondE)) andalso
                al_truthy(xa_air_rt_s_form_p(al_nth(2, CondE), 3)) andalso
                (al_car(al_nth(2, CondE)) =:= '-') andalso
                is_atom(al_nth(1, al_nth(2, CondE))) andalso
                (not al_truthy(xa_air_rt_in_list_p(al_str(al_nth(1, al_nth(2, CondE))), Assigned))) andalso
                al_truthy(begin
                    K = al_nth(2, al_nth(2, CondE)),
                    Bs = al_nth(1, al_nth(2, CondE)),
                    case is_number(K) of
                        true ->
                            case (not is_float(K)) of
                                true ->
                                    case (K >= 1) of
                                        true ->
                                            case (K =< 4096) of
                                                true ->
                                                    case xa_air_rt_s_sym_eq_any_p(Bs, Lens, Fs) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            xa_air_rt_s_room_p(Fs, al_str(Bs), (0 - K))
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                end) andalso
                al_truthy(begin
                    Vn = al_str(al_nth(1, CondE)),
                    case al_truthy(xa_air_rt_s_prove(Fs, xa_air_rt_s_zero(), Vn, 0)) of
                        true ->
                            xa_air_rt_s_prove(Fs, Vn, xa_air_rt_s_zero(), 0);
                        false -> nil
                    end
                end) andalso
                (not al_truthy(xa_air_rt_s_has_continue_p(Body)))) of
                true ->
                    VSym = al_nth(1, CondE),
                    BoundSym = al_nth(1, al_nth(2, CondE)),
                    K_1 = al_nth(2, al_nth(2, CondE)),
                    InvSym = al_sym(("xa-s-inv-" ++ al_str(Depth) ++ "-0")),
                    BotLoop = [while | al_cons(['==', 1, 1], (Body ++ [['if', ['>', VSym, InvSym], [break]]]))],
                    [
                        'if',
                        xa_air_rt_s_lens_test(Lens),
                        SlowHoisted,
                        ['if', ['>=', BoundSym, K_1], ['let', [[InvSym, i64, ['-', BoundSym, K_1]]], BotLoop]]
                    ];
                false -> nil
            end
    end.

%% Emit a versioned while loop, preferring bottom-tested single-guard inversion when eligible.
xa_air_rt_s_emit_versioned(Lens, Slow, Fast, Fs, Depth, Assigned) ->
    SlowH = xa_air_rt_s_hoist_while(Slow, Assigned, Depth),
    Inv = xa_air_rt_s_try_invert_versioned(Lens, SlowH, Fast, Fs, Depth, Assigned),
    case (not (Inv =:= nil orelse Inv =:= [])) of
        true -> Inv;
        false -> ['if', xa_air_rt_s_lens_test(Lens), SlowH, xa_air_rt_s_hoist_while(Fast, Assigned, Depth)]
    end.

%% True when `op` is a single-value Typed Alien-S ISA expression intrinsic.
xa_air_rt_s_isa_expr_p(Op) ->
    xa_air_rt_in_list_p(Op, ['x64-in8', 'x64-in16', 'x64-in32', 'x64-rdmsr', 'x64-rdtsc', 'a64-mrs']).

%% True when `op` is a void Typed Alien-S ISA statement intrinsic.
xa_air_rt_s_isa_stmt_p(Op) ->
    xa_air_rt_in_list_p(
        Op,
        [
            'x64-out8!',
            'x64-out16!',
            'x64-out32!',
            'x64-wrmsr!',
            'x64-hlt',
            'a64-msr!',
            'a64-wfi',
            'a64-dc-cvac',
            'a64-dc-civac',
            'a64-dc-ivac',
            'a64-ic-ivau',
            'a64-dsb-sy',
            'a64-dsb-ish',
            'a64-dsb-ishst',
            'a64-isb'
        ]
    ).

%% True when `op` is a multi-value Typed Alien-S ISA intrinsic bound via `let-mv`.
xa_air_rt_s_isa_mv_p(Op) ->
    xa_air_rt_in_list_p(
        Op,
        ['x64-cpuid', 'x64-rdrand', 'x64-rdseed', 'a64-rndr', 'a64-rndrrs', 'a64-hvc0', 'a64-smc0']
    ).

%% Validates an allowlisted AArch64 system register symbol for read (`"r"`) or write (`"w"`) access.
% local
xa_air_rt_s_chk_sysreg(Sym, Dir) ->
    OkSym = case (is_atom(Sym) andalso (not (Sym =:= nil orelse Sym =:= []))) of
        true -> true;
        false -> error("Alien-S: a64-mrs/a64-msr! expects a system register symbol")
    end,
    Nm = al_str(Sym),
    Info = xa_air_a64_sysreg_info(Nm),
    case (Info =:= nil orelse Info =:= []) of
        true -> error(("Alien-S: disallowed or unknown AArch64 sysreg " ++ Nm));
        false -> case ((Dir =:= "r") andalso (al_nth(1, Info) =:= "wo")) of
            true -> error(("Alien-S: cannot read write-only AArch64 sysreg " ++ Nm));
            false -> case ((Dir =:= "w") andalso (al_nth(1, Info) =:= "ro")) of
                true -> error(("Alien-S: cannot write read-only AArch64 sysreg " ++ Nm));
                false -> Nm
            end
        end
    end.

%% Expands a list of `i64` ISA arguments left-to-right.
% local
xa_air_rt_s_isa_args(Xs, Env, Fs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_air_rt_s_isa_args(al_cdr(Xs), Env, Fs, al_cons(xa_air_rt_s_expr(al_car(Xs), i64, Env, Fs), Acc))
    end.

%% Expands a single-value Typed Alien-S ISA expression into an Alien-S v2 `(isa ...)` form.
xa_air_rt_s_expand_isa_expr(X, Env, Fs) ->
    Op = al_car(X),
    N = xa_list_len(X),
    case ((Op =:= 'a64-mrs') andalso (N =:= 2)) of
        true -> [isa, "a64-mrs", xa_air_rt_s_chk_sysreg(al_nth(1, X), "r")];
        false -> case ((Op =:= 'x64-rdtsc') andalso (N =:= 1)) of
            true -> [isa, "x64-rdtsc"];
            false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['x64-in8', 'x64-in16', 'x64-in32', 'x64-rdmsr'])) andalso
                (N =:= 2)) of
                true -> [isa, al_str(Op), xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs)];
                false -> error(("Alien-S: wrong operand count for ISA intrinsic " ++ al_str(Op)))
            end
        end
    end.

%% Expands a void Typed Alien-S ISA statement into an Alien-S v2 `(isa-void ...)` form.
xa_air_rt_s_expand_isa_stmt(X, Env, Fs) ->
    Op = al_car(X),
    N = xa_list_len(X),
    case ((Op =:= 'a64-msr!') andalso (N =:= 3)) of
        true -> [
            'isa-void',
            "a64-msr",
            xa_air_rt_s_chk_sysreg(al_nth(1, X), "w"),
            xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs)
        ];
        false -> case (al_truthy(xa_air_rt_in_list_p(
                Op,
                ['x64-hlt', 'a64-wfi', 'a64-dsb-sy', 'a64-dsb-ish', 'a64-dsb-ishst', 'a64-isb']
            )) andalso
            (N =:= 1)) of
            true -> ['isa-void', al_str(Op)];
            false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['a64-dc-cvac', 'a64-dc-civac', 'a64-dc-ivac', 'a64-ic-ivau'])) andalso
                (N =:= 2)) of
                true -> ['isa-void', al_str(Op), xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs)];
                false -> case (al_truthy(xa_air_rt_in_list_p(Op, ['x64-out8!', 'x64-out16!', 'x64-out32!', 'x64-wrmsr!'])) andalso
                    (N =:= 3)) of
                    true -> Kind = case (Op =:= 'x64-out8!') of
                        true -> "x64-out8";
                        false -> case (Op =:= 'x64-out16!') of
                            true -> "x64-out16";
                            false -> case (Op =:= 'x64-out32!') of
                                true -> "x64-out32";
                                false -> "x64-wrmsr"
                            end
                        end
                    end,
                    [
                        'isa-void',
                        Kind,
                        xa_air_rt_s_expr(al_nth(1, X), i64, Env, Fs),
                        xa_air_rt_s_expr(al_nth(2, X), i64, Env, Fs)
                    ];
                    false -> error(("Alien-S: wrong operand count for ISA statement " ++ al_str(Op)))
                end
            end
        end
    end.

%% Validates `(let-mv ((name i64) ...) ...)` binding slots, returning `(bindings body-env facts names)`.
% local
xa_air_rt_s_mv_binds(Bs, Env, Fs, Seen, Acc, Names) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> [lists:reverse(Acc), Env, Fs, Names];
        false ->
            B = al_car(Bs),
            _Ok = case (al_truthy(xa_air_rt_s_form_p(B, 2)) andalso (al_nth(1, B) =:= i64)) of
                true -> true;
                false -> error("Alien-S: let-mv binding must be (name i64)")
            end,
            Nm = xa_air_rt_s_name(al_car(B)),
            _Dup = case al_null(xa_sb_get(Nm, Seen)) of
                true -> true;
                false -> error(("Alien-S: duplicate let-mv binding " ++ Nm))
            end,
            xa_air_rt_s_mv_binds(
                al_cdr(Bs),
                xa_sb_put(Nm, i64, Env),
                xa_air_rt_s_elim(Fs, Nm),
                xa_sb_put(Nm, true, Seen),
                al_cons([al_car(B), i64], Acc),
                al_cons(Nm, Names)
            )
    end.

%% Expands `(let-mv ((name i64) ...) <mv-isa-form> body...)` into Alien-S v2 `let-mv` over `(isa ...)`.
xa_air_rt_s_expand_let_mv(X, Env, Fs, Brk) ->
    BsRaw = al_nth(1, X),
    Mve = al_nth(2, X),
    Body = al_cdr(al_cdr(al_cdr(X))),
    _Ok = case ((is_list(Mve) andalso Mve =/= []) andalso
        al_truthy(xa_air_proper_list_p(Mve)) andalso
        al_truthy(xa_air_rt_s_isa_mv_p(al_car(Mve)))) of
        true -> true;
        false -> error("Alien-S: let-mv expects a multi-value ISA intrinsic")
    end,
    Kind = al_str(al_car(Mve)),
    Info = xa_air_isa_info(Kind),
    Nargs = al_nth(1, Info),
    Ndsts = al_nth(2, Info),
    _Aok = case (xa_list_len(al_cdr(Mve)) =:= Nargs) of
        true -> true;
        false -> error(("Alien-S: wrong operand count for " ++ Kind))
    end,
    _Dok = case (xa_list_len(BsRaw) =:= Ndsts) of
        true -> true;
        false -> error(("Alien-S: wrong let-mv binding count for " ++ Kind))
    end,
    Eargs = xa_air_rt_s_isa_args(al_cdr(Mve), Env, Fs, nil),
    B = xa_air_rt_s_mv_binds(BsRaw, Env, Fs, #{}, nil, nil),
    R = xa_air_rt_s_stmts(Body, al_nth(1, B), al_nth(2, B), Brk, nil, nil),
    Names = al_nth(3, B),
    [
        ['let-mv' | [al_nth(0, B) | al_cons([isa | al_cons(Kind, Eargs)], al_nth(0, R))]],
        xa_air_rt_s_elim_all(al_nth(1, R), Names),
        al_nth(2, R),
        xa_air_rt_s_brk_elim(al_nth(3, R), Brk, Names, nil)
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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

