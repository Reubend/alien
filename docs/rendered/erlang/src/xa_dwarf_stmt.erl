% [Alien pure view (erlang) | 125 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xa_dws_src/2, xa_dws_src_pos/1, xa_dws_src_chain/1, xa_dws_src_file/1, xa_dws_src_line/1, xa_dws_inl_ctx/3, xa_dws_inl_merge/2, xa_dws_plen/2, xa_dws_key/1, xa_dws_sig/3, xa_dws_same_p/2, xa_dws_same_loop/2, xa_dws_same_level/4, xa_dws_line_at/4, xa_dws_sym_name/1, xa_dws_def_name/1, xa_dws_child_ctx/2, xa_dws_quote_p/2, xa_dws_visit/10, xa_dws_step/8, xa_dws_bare_dot_p/3, xa_dws_walk_top/8, xa_dws_source_recs/2, xa_dws_add_recs/2, xa_dws_tables/3, xa_dws_ctx/1, xa_dws_dbg_with_ckpts/2, xa_dws_dbg_worker/2, xa_dws_merge_map_loop/3, xa_dws_merge_map/2, xa_dws_dbg_vec_p/1, xa_dws_merge_dbg/2, xa_dws_merge_dbg_cm/2, xa_dws_merge_dbg_cmod/3, xa_dws_intern_inl/2, xa_dws_l_user_local_p/1, xa_dws_l_record_local/3, xa_dws_h2l_remap_locs/3, xa_dws_h2l_remap_attrs/3, xa_dws_h2l_remap_locals/2, xa_dws_l_dedup_locals/3, xa_dws_l_attach_locals/2, xa_dws_def_info/2, xa_dws_def_with_info/3, xa_dws_def_keep/2, xa_dws_pad13/4, xa_dws_pick/5, xa_dws_l_src/2, xa_dws_l_eval_call/6, xa_dws_l_eval_cond/8, xa_dws_l_restore/2, xa_dws_l_stamp/2, xa_dws_l_stamp_term/2, xa_dws_x64_reset/1, xa_dws_dst_names/2, xa_dws_x64_ckpt_at/3, xa_dws_x64_ckpt_end/3, xa_dws_x64_assign/4, xa_dws_x64_bucket/2, xa_dws_x64_map/1, xa_dws_take_eq/3, xa_dws_cs_gpr_p/2, xa_dws_nofall_ir_p/2, xa_dws_unbox_scan_insts/6, xa_dws_unbox_scan_blks/6, xa_dws_unbox_scan/1, xa_dws_airl_remap_locs/4, xa_dws_h_subst_one/3, xa_dws_h_subst_locs/4, xa_dws_h_subst_locals/2, xa_dws_airl_set_locs/3, xa_dws_airl_unbox_locals/1, xa_dws_dwarf_type/1, xa_dws_resolve_one_xloc/8, xa_dws_local_cands/4, xa_dws_resolve_locals/12, xa_dws_mark_defs/4, xa_dws_match_ir_ex/7, xa_dws_match_ir/7, xa_dws_a64_dst_reg/1, xa_dws_x64_dst_loc/1, xa_dws_dst_key/2, xa_dws_vloc_map/2, xa_dws_a64_miss_dnames/7, xa_dws_a64_rem_bucket/6, xa_dws_a64_rem_by_reg/7, xa_dws_a64_pick_in_span/4, xa_dws_a64_pick_miss/3, xa_dws_a64_pick_by_src/3, xa_dws_a64_next_src/2, xa_dws_a64_fused_walk/6, xa_dws_recover_fused/6, xa_dws_a64_recover_fused/4, xa_dws_seq_vars/4, xa_dws_emit_vs_lbls/4, xa_dws_mk_stmt_lbl/4, xa_dws_emit_labels/10, xa_dws_x64_finish_fn/10, xa_dws_a64_finish_fn/11, xa_dws_dbg_label_p/1, xa_dws_ir_marked_p/1, xa_dws_next_is_lbl_p/2, xa_dws_fall_jmp_p/2, xa_dws_split/4, xa_dws_merge/3, xa_dws_split_align_prefix/2, xa_dws_peep/2, xa_dws_a64_ckpt_end/4, xa_dws_a64_save_map/2, xa_dws_a64_non_ins_p/1, xa_dws_parse_label/1, xa_dws_parse_vs_label/1, xa_dws_last_us/2, xa_dws_label_map/5, xa_dws_label_rows/3, xa_dws_rows_of/3, xa_dws_var_starts/5, xa_dws_inline_spans/5, xa_dws_inl_fns/5, xa_dws_skip_below/2, xa_dws_fn_inl_segs/5, xa_dws_inl_build_kids/2, xa_dws_inl_build_level/3, xa_dws_nth_or_nil/2, xa_dws_take_same_frame/4]).

%% Pack a file index and a 1-based line into a source position.
xa_dws_src(File, Line) ->
    al_wrap((al_wrap((File * 16777216)) + Line)).

%% Raw packed position of a plain fixnum `src` or an inlined `#(inl pos chain)` vector.
xa_dws_src_pos(Src) ->
    case is_number(Src) of
        true -> Src;
        false -> case ((is_tuple(Src) andalso element(1, Src) =:= al_vec) andalso (al_at(Src, 0) =:= inl)) of
            true -> al_at(Src, 1);
            false -> 0
        end
    end.

%% Outermost-to-innermost inline chain `((callee . call-pos) ...)` of `src`, or nil when not inlined.
xa_dws_src_chain(Src) ->
    case ((is_tuple(Src) andalso element(1, Src) =:= al_vec) andalso (al_at(Src, 0) =:= inl)) of
        true -> al_at(Src, 2);
        false -> nil
    end.

%% File index of a source position.
xa_dws_src_file(Src) ->
    (xa_dws_src_pos(Src) bsr 24).

%% Line of a source position.
xa_dws_src_line(Src) ->
    (xa_dws_src_pos(Src) band 16777215).

%% Wrap call-site `call-src` with `callee-name` and per-site `site-id` for AIR-H inlining; skips compiler-internal
%% wrapper names (`__*`) and returns nil when `-g` is off.
xa_dws_inl_ctx(CallSrc, CalleeName, SiteId) ->
    case (CallSrc =:= nil orelse CallSrc =:= []) of
        true -> nil;
        false -> case ((not is_list(CalleeName)) orelse
            al_truthy(xa_dw_prefix_p(CalleeName, "__air_lam_")) orelse
            al_truthy(xa_dw_prefix_p(CalleeName, "__"))) of
            true -> CallSrc;
            false -> al_vec(['inl-site', CalleeName, CallSrc, SiteId])
        end
    end.

%% Merge a cloned callee instruction's `inst-src` with `call-src` (nil, plain pos, or `#(inl-site callee orig site)`).
xa_dws_inl_merge(InstSrc, CallSrc) ->
    case (CallSrc =:= nil orelse CallSrc =:= []) of
        true -> InstSrc;
        false -> case ((is_tuple(CallSrc) andalso element(1, CallSrc) =:= al_vec) andalso
            (al_at(CallSrc, 0) =:= 'inl-site')) of
            true -> Callee = al_at(CallSrc, 1),
            Orig = al_at(CallSrc, 2),
            Sid = case (al_len(CallSrc) > 3) of
                true -> al_at(CallSrc, 3);
                false -> 0
            end,
            Cpos = xa_dws_src_pos(Orig),
            Outer = xa_dws_src_chain(Orig),
            Ipos = case (InstSrc =:= nil orelse InstSrc =:= []) of
                true -> Cpos;
                false -> xa_dws_src_pos(InstSrc)
            end,
            _Th1 = case (InstSrc =:= nil orelse InstSrc =:= []) of
                true -> nil;
                false -> xa_dws_src_chain(InstSrc)
            end,
            _Th2 = al_cons([Callee, Cpos, Sid], _Th1),
            _Th3 = (Outer ++ _Th2),
            al_vec([inl, Ipos, _Th3]);
            false -> case (InstSrc =:= nil orelse InstSrc =:= []) of
                true -> CallSrc;
                false -> InstSrc
            end
        end
    end.

%% Number of elements of the proper part of a list.
xa_dws_plen(Xs, N) ->
    case (is_list(Xs) andalso Xs =/= []) of
        true -> xa_dws_plen(al_cdr(Xs), al_wrap((N + 1)));
        false -> N
    end.

%% Bucket key of a list form: `(head-name length signature)`, head-name "" for a non-symbol head, the signature
%% summarizing its first four arguments (symbols by name, numbers, a marker for anything else), so the structurally
%% equal forms the lookup needs share a key while unrelated forms of one shape (a deep `(fx+ (fx+ ...) v)` chain)
%% mostly do not.
xa_dws_key(Form) ->
    [
        case is_atom(al_car(Form)) of
            true -> al_str(al_car(Form));
            false -> ""
        end,
        xa_dws_plen(Form, 0),
        xa_dws_sig(al_cdr(Form), 4, nil)
    ].

%% Signature string of up to `k` elements of `xs`.
xa_dws_sig(Xs, K, Acc) ->
    case ((K =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            X = al_car(Xs),
            xa_dws_sig(
                al_cdr(Xs),
                al_wrap((K - 1)),
                al_cons(case is_atom(X) of
                    true -> (al_str(X) ++ " ");
                    false -> case is_number(X) of
                        true -> (al_str(X) ++ " ");
                        false -> case (is_list(X) andalso X =/= []) of
                            true -> "( ";
                            false -> case (X =:= nil orelse X =:= []) of
                                true -> "n ";
                                false -> "? "
                            end
                        end
                    end
                end, Acc)
            )
    end.

%% True when forms `a` and `b` are structurally equal, compared level by level (the atoms of a list before its
%% sublists, so unrelated deep chains differ at once) with an explicit worklist and at most 4096 compared nodes
%% (nil beyond that: such a form keeps the enclosing position). Never recurses on the depth of the forms.
xa_dws_same_p(A, B) ->
    xa_dws_same_loop([al_cons(A, B)], 4096).

%% Compare the pairs of the worklist `wl` within `budget` nodes.
xa_dws_same_loop(Wl, Budget) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false -> case (Budget =< 0) of
            true -> nil;
            false -> X = al_car(al_car(Wl)),
            Y = al_cdr(al_car(Wl)),
            case (X =:= Y) of
                true -> xa_dws_same_loop(al_cdr(Wl), al_wrap((Budget - 1)));
                false -> case ((is_list(X) andalso X =/= []) andalso (is_list(Y) andalso Y =/= [])) of
                    true -> R = xa_dws_same_level(X, Y, al_cdr(Wl), al_wrap((Budget - 1))),
                    case (R =:= nil orelse R =:= []) of
                        true -> nil;
                        false -> xa_dws_same_loop(al_car(R), al_cdr(R))
                    end;
                    false -> case ((is_list(X) andalso X =/= []) orelse
                        (is_list(Y) andalso Y =/= []) orelse
                        (is_tuple(X) andalso element(1, X) =:= al_vec) orelse
                        (is_tuple(Y) andalso element(1, Y) =:= al_vec)) of
                        true -> nil;
                        false -> case (X =:= Y) of
                            true -> xa_dws_same_loop(al_cdr(Wl), al_wrap((Budget - 1)));
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Match the elements of lists `x` and `y` one level deep: atoms now, sublist pairs queued onto `wl`. Returns
%% `(worklist . budget)`, or nil on a mismatch (different lengths, an atom against a list, unequal atoms).
xa_dws_same_level(X, Y, Wl, Budget) ->
    case (Budget < 0) of
        true -> nil;
        false -> case ((is_list(X) andalso X =/= []) andalso (is_list(Y) andalso Y =/= [])) of
            true -> A = al_car(X),
            B = al_car(Y),
            case ((is_list(A) andalso A =/= []) andalso (is_list(B) andalso B =/= [])) of
                true -> xa_dws_same_level(al_cdr(X), al_cdr(Y), al_cons(al_cons(A, B), Wl), al_wrap((Budget - 1)));
                false -> case ((is_list(A) andalso A =/= []) orelse
                    (is_list(B) andalso B =/= []) orelse
                    (is_tuple(A) andalso element(1, A) =:= al_vec) orelse
                    (is_tuple(B) andalso element(1, B) =:= al_vec)) of
                    true -> case ((is_tuple(A) andalso element(1, A) =:= al_vec) andalso
                        (is_tuple(B) andalso element(1, B) =:= al_vec) andalso
                        (A =:= B)) of
                        true -> xa_dws_same_level(al_cdr(X), al_cdr(Y), Wl, al_wrap((Budget - 1)));
                        false -> nil
                    end;
                    false -> case ((A =:= B) orelse (A =:= B)) of
                        true -> xa_dws_same_level(al_cdr(X), al_cdr(Y), Wl, al_wrap((Budget - 1)));
                        false -> nil
                    end
                end
            end;
            false -> case ((is_list(X) andalso X =/= []) orelse (is_list(Y) andalso Y =/= [])) of
                true -> nil;
                false -> case ((X =:= Y) orelse (X =:= Y)) of
                    true -> al_cons(Wl, Budget);
                    false -> nil
                end
            end
        end
    end.

%% Line of offset `to` given that offset `from` is on line `line` (counts the newlines in between).
xa_dws_line_at(S, From, To, Line) ->
    Nl = string_find(S, "\n", From),
    case ((Nl < 0) orelse (Nl >= To)) of
        true -> Line;
        false -> xa_dws_line_at(S, al_wrap((Nl + 1)), To, al_wrap((Line + 1)))
    end.

%% Lowercased name of a symbol, or nil.
xa_dws_sym_name(X) ->
    case is_atom(X) of
        true -> string:lowercase(al_str(X));
        false -> nil
    end.

%% The defined name of a `def`-like form: its plain symbol, or the first symbol of a generic header list.
xa_dws_def_name(Form) ->
    H = case al_pairp(al_cdr(Form)) of
        true -> al_car(al_cdr(Form));
        false -> nil
    end,
    case is_atom(H) of
        true -> xa_dws_sym_name(H);
        false -> case (is_list(H) andalso H =/= []) of
            true -> xa_dws_sym_name(al_car(H));
            false -> nil
        end
    end.

%% Context for the elements of list form `form` met in context `ctx`: inside a function (a name string) everything
%% stays in it; at top level, or in a module or impl body (`#(mod pfx)` / `#(impl tr ty)`), a definition opens its
%% function, `module` and `impl` forms open their bodies, and anything else records nothing.
xa_dws_child_ctx(Form, Ctx) ->
    Hd = xa_dws_sym_name(al_car(Form)),
    case is_list(Ctx) of
        true -> Ctx;
        false -> case (Hd =:= nil orelse Hd =:= []) of
            true -> nil;
            false -> case al_truthy(xa_dw_def_head_p(Hd)) of
                true -> Nm = xa_dws_def_name(Form),
                case (Nm =:= nil orelse Nm =:= []) of
                    true -> nil;
                    false -> case (Ctx =:= nil orelse Ctx =:= []) of
                        true -> Nm;
                        false -> case (al_at(Ctx, 0) =:= mod) of
                            true -> (al_at(Ctx, 1) ++ Nm);
                            false -> xa_tr_impl_name(al_at(Ctx, 1), al_at(Ctx, 2), Nm)
                        end
                    end
                end;
                false -> case ((Hd =:= "module") andalso (Ctx =:= nil orelse Ctx =:= [])) of
                    true -> M = xa_dws_def_name(Form),
                    case (M =:= nil orelse M =:= []) of
                        true -> nil;
                        false -> al_vec([mod, (M ++ "/")])
                    end;
                    false -> case ((Hd =:= "impl") andalso
                        al_pairp(al_cdr(Form)) andalso
                        al_pairp(al_car(al_cdr(Form))) andalso
                        al_pairp(al_cdr(al_car(al_cdr(Form))))) of
                        true -> Tr = xa_dws_sym_name(al_car(al_car(al_cdr(Form)))),
                        Ty = xa_dws_sym_name(al_car(al_cdr(al_car(al_cdr(Form))))),
                        case (al_truthy(Tr) andalso al_truthy(Ty)) of
                            true -> al_vec([impl, Tr, Ty]);
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end
        end
    end.

%% True when `form` is the reader's expansion of the quote prefix at `q` (`'x`, backquote, `,x`, `,@x`).
xa_dws_quote_p(Form, C) ->
    Hd = xa_dws_sym_name(al_car(Form)),
    (al_pairp(al_cdr(Form)) andalso
        al_null(al_cdr(al_cdr(Form))) andalso
        (((C =:= 39) andalso (Hd =:= "quote")) orelse
            ((C =:= 96) andalso (Hd =:= "quasiquote")) orelse
            ((C =:= 44) andalso ((Hd =:= "unquote") orelse (Hd =:= "unquote-splicing"))))).

%% Visit datum `form` of context `ctx` whose text starts at or after `p` (`stk` the open frames, `lp`/`ln` the last
%% offset whose line is known, `acc` the reversed records `(owner form src)`, a def's own record having form nil).
%% Returns `#(end lp ln acc)` once the frames close, or nil when the text and the forms disagree.
xa_dws_visit(Form, Ctx, S, N, Fi, P, Stk, Lp, Ln, Acc) ->
    Q = xa_dw_skip_ws(S, P, N),
    case (Q >= N) of
        true -> nil;
        false ->
            C = al_at(S, Q),
            case (not (is_list(Form) andalso Form =/= [])) of
                true -> xa_dws_step(S, N, Fi, xa_dw_skip_datum(S, Q, N, 0), Stk, Lp, Ln, Acc);
                false -> case (C =:= 40) of
                    true -> Ln2 = xa_dws_line_at(S, Lp, Q, Ln),
                    Src = xa_dws_src(Fi, Ln2),
                    Cctx = xa_dws_child_ctx(Form, Ctx),
                    Acc1 = case is_list(Ctx) of
                        true -> al_cons([Ctx, Form, Src], Acc);
                        false -> Acc
                    end,
                    Acc2 = case (is_list(Cctx) andalso (not is_list(Ctx))) of
                        true -> al_cons([Cctx, nil, Src], Acc1);
                        false -> Acc1
                    end,
                    xa_dws_step(S, N, Fi, al_wrap((Q + 1)), al_cons(al_vec([0, Form, Cctx]), Stk), Q, Ln2, Acc2);
                    false -> case al_truthy(xa_dws_quote_p(Form, C)) of
                        true -> Ln2_1 = xa_dws_line_at(S, Lp, Q, Ln),
                        Acc1_1 = case is_list(Ctx) of
                            true -> al_cons([Ctx, Form, xa_dws_src(Fi, Ln2_1)], Acc);
                            false -> Acc
                        end,
                        W = case ((C =:= 44) andalso (al_wrap((Q + 1)) < N) andalso (al_at(S, al_wrap((Q + 1))) =:= 64)) of
                            true -> 2;
                            false -> 1
                        end,
                        xa_dws_visit(
                            al_car(al_cdr(Form)),
                            Ctx,
                            S,
                            N,
                            Fi,
                            al_wrap((Q + W)),
                            al_cons(al_vec([1, nil, Ctx]), Stk),
                            Q,
                            Ln2_1,
                            Acc1_1
                        );
                        false -> nil
                    end
                end
            end
    end.

%% Continue the walk after a datum ends at `p`: the next element of the innermost open list, its closing
%% parenthesis, the dotted tail before it, or the end of a quote wrapper. A bare `.` is checked first: the reader
%% folds `(a . nil)` into `(a)`, `(a . (b c))` into `(a b c)` and `(a . ,x)` into `(a unquote x)`, so the datum after
%% the dot is the whole remaining list (or atom), whatever shape it now has.
xa_dws_step(S, N, Fi, P, Stk, Lp, Ln, Acc) ->
    case (Stk =:= nil orelse Stk =:= []) of
        true -> al_vec([P, Lp, Ln, Acc]);
        false ->
            Fr = al_car(Stk),
            case (al_at(Fr, 0) =:= 1) of
                true -> xa_dws_step(S, N, Fi, P, al_cdr(Stk), Lp, Ln, Acc);
                false ->
                    Rest = al_at(Fr, 1),
                    Q = xa_dw_skip_ws(S, P, N),
                    case (Q >= N) of
                        true -> nil;
                        false -> case al_truthy(xa_dws_bare_dot_p(S, Q, N)) of
                            true -> xa_dws_visit(
                                Rest,
                                al_at(Fr, 2),
                                S,
                                N,
                                Fi,
                                al_wrap((Q + 1)),
                                al_cons(al_vec([0, nil, al_at(Fr, 2)]), al_cdr(Stk)),
                                Lp,
                                Ln,
                                Acc
                            );
                            false -> case (is_list(Rest) andalso Rest =/= []) of
                                true -> xa_dws_visit(
                                    al_car(Rest),
                                    al_at(Fr, 2),
                                    S,
                                    N,
                                    Fi,
                                    P,
                                    al_cons(al_vec([0, al_cdr(Rest), al_at(Fr, 2)]), al_cdr(Stk)),
                                    Lp,
                                    Ln,
                                    Acc
                                );
                                false -> case (Rest =:= nil orelse Rest =:= []) of
                                    true -> case (al_at(S, Q) =:= 41) of
                                        true -> xa_dws_step(S, N, Fi, al_wrap((Q + 1)), al_cdr(Stk), Lp, Ln, Acc);
                                        false -> nil
                                    end;
                                    false -> nil
                                end
                            end
                        end
                    end
            end
    end.

%% True when the token at `q` is a bare `.` (the dotted-pair marker): a dot followed by a delimiter or the end.
xa_dws_bare_dot_p(S, Q, N) ->
    case (al_at(S, Q) =:= 46) of
        true ->
            case (al_wrap((Q + 1)) >= N) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    begin
                        C = al_at(S, al_wrap((Q + 1))),
                        ((C =< 32) orelse
                            (C =:= 40) orelse
                            (C =:= 41) orelse
                            (C =:= 34) orelse
                            (C =:= 59) orelse
                            (C =:= 39) orelse
                            (C =:= 96) orelse
                            (C =:= 44))
                    end
            end;
        false -> nil
    end.

%% Walk the top-level forms of one source text from offset `p`; the reversed records. A top-level form the walk
%% cannot follow keeps no records of its own and the text is skipped one datum ahead, so the other forms keep theirs.
xa_dws_walk_top(Forms, S, N, Fi, P, Lp, Ln, Acc) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> Acc;
        false ->
            R = xa_dws_visit(al_car(Forms), nil, S, N, Fi, P, nil, Lp, Ln, Acc),
            case (R =:= nil orelse R =:= []) of
                true ->
                    Q = xa_dw_skip_ws(S, P, N),
                    case (Q >= N) of
                        true -> Acc;
                        false -> xa_dws_walk_top(al_cdr(Forms), S, N, Fi, xa_dw_skip_datum(S, Q, N, 0), Lp, Ln, Acc)
                    end;
                false -> xa_dws_walk_top(al_cdr(Forms), S, N, Fi, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3))
            end
    end.

%% Position records of source text `s` (file index `fi`): reversed `(owner form src)`, nil when unreadable.
xa_dws_source_recs(S, Fi) ->
    N = al_len(S),
    Start = case ((N >= 2) andalso al_truthy(string_eq_at(S, 0, "#!"))) of
        true -> xa_std_tok_comment(S, 2, N);
        false -> 0
    end,
    Pr = xa_std_parse_lisp_try(S),
    case (not (al_at(Pr, 0) =:= ok)) of
        true -> nil;
        false -> xa_dws_walk_top(al_at(Pr, 1), S, N, Fi, Start, 0, 1, nil)
    end.

%% Add the records `recs` (latest first) to the tables `tb`: a def record sets the function's def position (the
%% earliest record wins, i.e. the later definition, as the compiler keeps it), a form record joins its bucket.
xa_dws_add_recs(Recs, Tb) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> Tb;
        false ->
            R = al_car(Recs),
            Owner = al_car(R),
            Form = al_car(al_cdr(R)),
            Src = al_nth(2, R),
            Cur = maps:get(Owner, Tb, nil),
            Dsrc = case (Cur =:= nil orelse Cur =:= []) of
                true -> nil;
                false -> al_at(Cur, 0)
            end,
            Km = case (Cur =:= nil orelse Cur =:= []) of
                true -> #{};
                false -> al_at(Cur, 1)
            end,
            xa_dws_add_recs(
                al_cdr(Recs),
                al_put(Tb, Owner, case (Form =:= nil orelse Form =:= []) of
                    true ->
                        al_vec([
                            case (Dsrc =:= nil orelse Dsrc =:= []) of
                                true -> Src;
                                false -> Dsrc
                            end,
                            Km
                        ]);
                    false ->
                        K = xa_dws_key(Form),
                        al_vec([Dsrc, al_put(Km, K, al_cons(al_cons(Form, Src), maps:get(K, Km, nil)))])
                end)
            )
    end.

%% Read every program source of `paths` (file indices from 1) into the function -> `#(def-src keymap)` tables.
% !caps: (!fs-ro !try)
xa_dws_tables(Paths, Fi, Tb) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> Tb;
        false ->
            R = al_try(fun() -> read_file(al_car(Paths)) end),
            Txt = case ((al_at(R, 0) =:= ok) andalso is_list(al_at(R, 1))) of
                true -> al_at(R, 1);
                false -> nil
            end,
            xa_dws_tables(
                al_cdr(Paths),
                al_wrap((Fi + 1)),
                case (Txt =:= nil orelse Txt =:= []) of
                    true -> Tb;
                    false -> xa_dws_add_recs(xa_dws_source_recs(Txt, Fi), Tb)
                end
            )
    end.

%% The `-g` debug context stored on the compiler module: `#(xa-dwarf tables checkpoints inl-ctx fn-locals)` for `paths`.
% !caps: (!fs-ro !try)
xa_dws_ctx(Paths) ->
    al_vec(['xa-dwarf', xa_dws_tables(Paths, 1, #{}), nil, al_vec([1, #{}, #{}]), #{}]).

%% Rebuild the 5-slot `:dbg` vector preserving slots 3 (`inl-ctx`) and 4 (`fn-locals`) when present.
xa_dws_dbg_with_ckpts(D, Ckpts) ->
    al_vec([
        al_at(D, 0),
        al_at(D, 1),
        Ckpts,
        case (al_len(D) > 3) of
            true -> al_at(D, 3);
            false -> al_vec([1, #{}, #{}])
        end,
        case (al_len(D) > 4) of
            true -> al_at(D, 4);
            false -> #{}
        end
    ]).

%% Initialize a worker chunk's `:dbg` vector with a disjoint `inl-ctx` id range starting at `base-id + 1`.
xa_dws_dbg_worker(D, BaseId) ->
    case (not (is_tuple(D) andalso element(1, D) =:= al_vec)) of
        true -> D;
        false -> al_vec([al_at(D, 0), al_at(D, 1), nil, al_vec([al_wrap((BaseId + 1)), #{}, #{}]), #{}])
    end.

%% Copy all key/value pairs from map `src` into map `dst`.
xa_dws_merge_map_loop(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> xa_dws_merge_map_loop(al_cdr(Ks), Src, al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)))
    end.

%% Merge map `src` into map `dst` (nil-safe).
xa_dws_merge_map(Src, Dst) ->
    case ((not is_map(Src)) orelse (al_len(Src) =:= 0)) of
        true ->
            case is_map(Dst) of
                true -> Dst;
                false -> #{}
            end;
        false ->
            xa_dws_merge_map_loop(
                maps:keys(Src),
                Src,
                case is_map(Dst) of
                    true -> Dst;
                    false -> #{}
                end
            )
    end.

%% True when `d` is a genuine `'xa-dwarf` `:dbg` metadata vector.
xa_dws_dbg_vec_p(D) ->
    ((is_tuple(D) andalso element(1, D) =:= al_vec) andalso
        (al_len(D) > 0) andalso
        (al_at(D, 0) =:= 'xa-dwarf')).

%% Merge worker `:dbg` vector `d2` (slots 3 `id->chain` and 4 `fn-locals`) into master `:dbg` vector `d1`.
xa_dws_merge_dbg(D1, D2) ->
    case ((not al_truthy(xa_dws_dbg_vec_p(D1))) orelse (not al_truthy(xa_dws_dbg_vec_p(D2)))) of
        true -> D1;
        false ->
            Ic1 = case (al_len(D1) > 3) of
                true -> al_at(D1, 3);
                false -> al_vec([1, #{}, #{}])
            end,
            Ic2 = case (al_len(D2) > 3) of
                true -> al_at(D2, 3);
                false -> nil
            end,
            Icm = case (is_tuple(Ic2) andalso element(1, Ic2) =:= al_vec) of
                true ->
                    al_vec([
                        case (al_at(Ic2, 0) > al_at(Ic1, 0)) of
                            true -> al_at(Ic2, 0);
                            false -> al_at(Ic1, 0)
                        end,
                        xa_dws_merge_map(al_at(Ic2, 1), al_at(Ic1, 1)),
                        xa_dws_merge_map(al_at(Ic2, 2), al_at(Ic1, 2))
                    ]);
                false -> Ic1
            end,
            Fl1 = case (al_len(D1) > 4) of
                true -> al_at(D1, 4);
                false -> #{}
            end,
            Fl2 = case (al_len(D2) > 4) of
                true -> al_at(D2, 4);
                false -> nil
            end,
            al_vec([al_at(D1, 0), al_at(D1, 1), al_at(D1, 2), Icm, xa_dws_merge_map(Fl2, Fl1)])
    end.

%% Merge worker `cmod`'s `:dbg` into master `mod` (no-op when `-g` is off).
xa_dws_merge_dbg_cm(Mod, Cm) ->
    D1 = xa_cmod_xcmdbg(Mod),
    D2 = xa_cmod_xcmdbg(Cm),
    case ((not al_truthy(xa_dws_dbg_vec_p(D1))) orelse (not al_truthy(xa_dws_dbg_vec_p(D2)))) of
        true -> Mod;
        false -> xa_cmod_upd(Mod, ':dbg', xa_dws_merge_dbg(D1, D2))
    end.

%% Merge element `idx` (worker `:dbg`) of chunk result `cres` into master `mod` (no-op when `-g` is off).
xa_dws_merge_dbg_cmod(Mod, Cres, Idx) ->
    case ((not al_truthy(xa_dws_dbg_vec_p(xa_cmod_xcmdbg(Mod)))) orelse (xa_list_len(Cres) =< Idx)) of
        true -> Mod;
        false ->
            D2 = al_nth(Idx, Cres),
            case (not al_truthy(xa_dws_dbg_vec_p(D2))) of
                true -> Mod;
                false -> xa_cmod_upd(Mod, ':dbg', xa_dws_merge_dbg(xa_cmod_xcmdbg(Mod), D2))
            end
    end.

%% Intern an inline chain `chain` in `inl-ctx` (`#(next-id id->chain chain->id)`), returning `(id . new-inl-ctx)`.
xa_dws_intern_inl(Chain, InlCtx) ->
    Hit = maps:get(Chain, al_at(InlCtx, 2), nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, InlCtx);
        false ->
            Id = al_at(InlCtx, 0),
            al_cons(Id, al_vec([
    al_wrap((Id + 1)),
    al_put(al_at(InlCtx, 1), Id, Chain),
    al_put(al_at(InlCtx, 2), Chain, Id)
]))
    end.

%% True when lexical binding name `nm` is a user-authored local variable (not a compiler-generated temp or gensym).
xa_dws_l_user_local_p(Nm) ->
    (is_list(Nm) andalso
        (al_len(Nm) > 0) andalso
        (not (Nm =:= "_")) andalso
        (not al_truthy(xa_dw_prefix_p(Nm, "__"))) andalso
        (not al_truthy(xa_dw_prefix_p(Nm, "_xa_"))) andalso
        (not al_truthy(xa_dw_prefix_p(Nm, "tcd_"))) andalso
        (string_find(Nm, "#", 0) < 0) andalso
        (string_find(Nm, "@", 0) < 0)).

%% Record a named `let`/`let*`/`mv-let` binding on the lowering state's `-g` debug slot (no-op without `-g`),
%% using the just-finished binding initializer's line when available.
xa_dws_l_record_local(St, Nm, SsaVar) ->
    D = xa_air_l_st_dbg(St),
    case ((D =:= nil orelse D =:= []) orelse
        (not is_list(SsaVar)) orelse
        (not al_truthy(xa_dws_l_user_local_p(Nm)))) of
        true -> St;
        false ->
            Locs = case (al_len(D) > 2) of
                true -> al_at(D, 2);
                false -> nil
            end,
            Dsrc = case ((al_len(D) > 3) andalso is_number(al_at(D, 3))) of
                true -> al_at(D, 3);
                false -> al_at(D, 0)
            end,
            xa_air_l_st_set_dbg(
                St,
                al_vec([al_at(D, 0), al_at(D, 1), al_cons(al_vec([Nm, Dsrc, SsaVar, "val"]), Locs), nil])
            )
    end.

%% Remap `"dbg-locals"` SSA names through H2L's `f64map` so unboxed `f64` locals track their `f64` vreg.
xa_dws_h2l_remap_locs(Locs, F64map, Acc) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Locs),
            V = al_at(It, 2),
            Hit = maps:get(V, F64map, nil),
            xa_dws_h2l_remap_locs(
                al_cdr(Locs),
                F64map,
                al_cons(case is_list(Hit) of
                    true -> al_vec([al_at(It, 0), al_at(It, 1), Hit, "f64"]);
                    false -> It
                end, Acc)
            )
    end.

%% Update the `"dbg-locals"` attribute in `attrs` using H2L's `f64map` (O(1) no-op when `-g` is off or `f64map` empty).
xa_dws_h2l_remap_attrs(Attrs, F64map, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "dbg-locals") andalso al_pairp(al_cdr(A))) of
                true ->
                    xa_dws_h2l_remap_attrs(
                        al_cdr(Attrs),
                        F64map,
                        al_cons(["dbg-locals", xa_dws_h2l_remap_locs(al_car(al_cdr(A)), F64map, nil)], Acc)
                    );
                false -> xa_dws_h2l_remap_attrs(al_cdr(Attrs), F64map, al_cons(A, Acc))
            end
    end.

%% Remap `"dbg-locals"` function attribute entries when `f64map` is non-empty (no-op without `-g`).
xa_dws_h2l_remap_locals(Attrs, F64map) ->
    case ((Attrs =:= nil orelse Attrs =:= []) orelse
        (not is_map(F64map)) orelse
        (al_len(F64map) =:= 0) orelse
        al_null(xa_air_v_get_attr(Attrs, "dbg-locals"))) of
        true -> Attrs;
        false -> xa_dws_h2l_remap_attrs(Attrs, F64map, nil)
    end.

%% Deduplicate recorded `(name, ssa-var)` local entries in program order, keeping the first declaration per pair.
xa_dws_l_dedup_locals(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            It = al_car(Xs),
            K = al_cons(al_at(It, 0), al_at(It, 2)),
            case maps:is_key(K, Seen) of
                true -> xa_dws_l_dedup_locals(al_cdr(Xs), Seen, Acc);
                false -> xa_dws_l_dedup_locals(al_cdr(Xs), al_put(Seen, K, true), al_cons(It, Acc))
            end
    end.

%% Attach recorded `-g` local bindings as a `"dbg-locals"` function attribute when present (unchanged without `-g`).
xa_dws_l_attach_locals(St, Attrs) ->
    D = xa_air_l_st_dbg(St),
    case ((D =:= nil orelse D =:= []) orelse (al_len(D) =< 2) orelse al_null(al_at(D, 2))) of
        true -> Attrs;
        false -> al_cons(["dbg-locals", xa_dws_l_dedup_locals(lists:reverse(al_at(D, 2)), #{}, nil)], Attrs)
    end.

%% Debug info of definition `fname` under `-g`: its own table, else that of its source owner (lambda owner or generic
%% function of a trait specialization); nil without `-g` or when the function has no table.
xa_dws_def_info(Fname, Cmod) ->
    D = xa_cmod_xcmdbg(Cmod),
    case (not (is_tuple(D) andalso element(1, D) =:= al_vec)) of
        true -> nil;
        false ->
            Hit = maps:get(Fname, al_at(D, 1), nil),
            case (Hit =:= nil orelse Hit =:= []) of
                true -> maps:get(xa_dw_line_key(Fname), al_at(D, 1), nil);
                false -> Hit
            end
    end.

%% Definition record `def` with field 13 set to the `-g` debug info of `fname` (unchanged when there is none).
xa_dws_def_with_info(Def, Fname, Cmod) ->
    Info = xa_dws_def_info(Fname, Cmod),
    case ((Info =:= nil orelse Info =:= []) orelse al_null(al_at(Info, 0))) of
        true -> Def;
        false -> (Def ++ [Info])
    end.

%% Rebuilt definition record `nd` with the debug field 13 of the original record `d` carried over (fields up to 12
%% padded with nil), for the passes that keep only the first fields.
xa_dws_def_keep(D, Nd) ->
    case (xa_list_len(D) > 13) of
        true -> xa_dws_pad13(Nd, 0, al_nth(13, D), nil);
        false -> Nd
    end.

%% The first 13 fields of `xs` (nil-padded) followed by `info`.
xa_dws_pad13(Xs, I, Info, Acc) ->
    case (I >= 13) of
        true -> lists:reverse(al_cons(Info, Acc));
        false ->
            xa_dws_pad13(
                case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_cdr(Xs);
                    false -> nil
                end,
                al_wrap((I + 1)),
                Info,
                al_cons(case (is_list(Xs) andalso Xs =/= []) of
                    true -> al_car(Xs);
                    false -> nil
                end, Acc)
            )
    end.

%% Best candidate position of `form` among `cs`: the nearest at or after the current position `cur`, else the
%% nearest before it; nil when no candidate is structurally equal.
xa_dws_pick(Cs, Form, Cur, After, Before) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true ->
            case (After =:= nil orelse After =:= []) of
                true -> Before;
                false -> After
            end;
        false ->
            C = al_car(Cs),
            case (not al_truthy(xa_dws_same_p(al_car(C), Form))) of
                true -> xa_dws_pick(al_cdr(Cs), Form, Cur, After, Before);
                false ->
                    S = al_cdr(C),
                    case (S >= Cur) of
                        true ->
                            xa_dws_pick(
                                al_cdr(Cs),
                                Form,
                                Cur,
                                case ((After =:= nil orelse After =:= []) orelse (S < After)) of
                                    true -> S;
                                    false -> After
                                end,
                                Before
                            );
                        false ->
                            xa_dws_pick(
                                al_cdr(Cs),
                                Form,
                                Cur,
                                After,
                                case ((Before =:= nil orelse Before =:= []) orelse (S > Before)) of
                                    true -> S;
                                    false -> Before
                                end
                            )
                    end
            end
    end.

%% Source position of list form `form` for the debug slot `d`, or nil when it has no different known line.
xa_dws_l_src(Form, D) ->
    Cs = maps:get(xa_dws_key(Form), al_at(D, 1), nil),
    S = case (Cs =:= nil orelse Cs =:= []) of
        true -> nil;
        false -> xa_dws_pick(Cs, Form, al_at(D, 0), nil, nil)
    end,
    case ((S =:= nil orelse S =:= []) orelse (S =:= al_at(D, 0))) of
        true -> nil;
        false -> S
    end.

%% `-g` twin of the list arm of `xa-air-l-eval`: lower `expr` at its own line when it has one.
xa_dws_l_eval_call(Expr, Env, InTail, WantMv, Kstk, St) ->
    D = xa_air_l_st_dbg(St),
    S = xa_dws_l_src(Expr, D),
    case (S =:= nil orelse S =:= []) of
        true -> xa_air_l_eval_call(Expr, Env, InTail, WantMv, Kstk, St);
        false ->
            xa_air_l_eval_call(
                Expr,
                Env,
                InTail,
                WantMv,
                al_cons(['dbg-src', al_at(D, 0)], Kstk),
                xa_air_l_st_set_dbg(
                    St,
                    al_vec([
                        S,
                        al_at(D, 1),
                        case (al_len(D) > 2) of
                            true -> al_at(D, 2);
                            false -> nil
                        end,
                        nil
                    ])
                )
            )
    end.

%% `-g` twin of `xa-air-l-eval-cond`: lower a branch condition at its own line when it has one.
xa_dws_l_eval_cond(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St) ->
    D = xa_air_l_st_dbg(St),
    S = case (is_list(Test) andalso Test =/= []) of
        true -> xa_dws_l_src(Test, D);
        false -> nil
    end,
    case (S =:= nil orelse S =:= []) of
        true -> xa_air_l_eval_cond_at(Test, Env, TrueBlk, FalseBlk, AllowT, AllowF, Kstk, St);
        false ->
            xa_air_l_eval_cond_at(
                Test,
                Env,
                TrueBlk,
                FalseBlk,
                AllowT,
                AllowF,
                al_cons(['dbg-src', al_at(D, 0)], Kstk),
                xa_air_l_st_set_dbg(
                    St,
                    al_vec([
                        S,
                        al_at(D, 1),
                        case (al_len(D) > 2) of
                            true -> al_at(D, 2);
                            false -> nil
                        end,
                        nil
                    ])
                )
            )
    end.

%% Restore the current source position `src` saved by a `dbg-src` frame, remembering the popped child line in slot 3.
xa_dws_l_restore(St, Src) ->
    D = xa_air_l_st_dbg(St),
    case (D =:= nil orelse D =:= []) of
        true -> St;
        false ->
            xa_air_l_st_set_dbg(
                St,
                al_vec([
                    Src,
                    al_at(D, 1),
                    case (al_len(D) > 2) of
                        true -> al_at(D, 2);
                        false -> nil
                    end,
                    al_at(D, 0)
                ])
            )
    end.

%% Instruction `ins` stamped with the current position of debug slot `d` when it has no `src` yet.
xa_dws_l_stamp(Ins, D) ->
    IsInst = case (is_tuple(Ins) andalso element(1, Ins) =:= al_vec) of
        true -> (al_at(Ins, 0) =:= 'air-inst');
        false -> ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 'air-inst'))
    end,
    case ((not al_truthy(IsInst)) orelse al_null(al_at(D, 0)) orelse (not al_null(xa_air_inst_src(Ins)))) of
        true -> Ins;
        false ->
            xa_air_mk_inst(
                xa_air_inst_dsts(Ins),
                xa_air_inst_op(Ins),
                xa_air_inst_args(Ins),
                xa_air_inst_facts(Ins),
                al_at(D, 0),
                xa_air_inst_attrs(Ins)
            )
    end.

%% Terminator `term` stamped with the current position of debug slot `d` when it has no `src` yet.
xa_dws_l_stamp_term(Term, D) ->
    IsTerm = case (is_tuple(Term) andalso element(1, Term) =:= al_vec) of
        true -> (al_at(Term, 0) =:= 'air-term');
        false -> ((is_list(Term) andalso Term =/= []) andalso (al_car(Term) =:= 'air-term'))
    end,
    case ((not al_truthy(IsTerm)) orelse
        al_null(al_at(D, 0)) orelse
        (not al_null(xa_air_term_src(Term)))) of
        true -> Term;
        false -> xa_air_mk_term(xa_air_term_op(Term), xa_air_term_args(Term), al_at(D, 0), xa_air_term_attrs(Term))
    end.

%% Compiler module `cmod` with an empty checkpoint list (unchanged when `-g` is off or the list is empty).
xa_dws_x64_reset(Cmod) ->
    D = xa_cmod_xcmdbg(Cmod),
    case ((not (is_tuple(D) andalso element(1, D) =:= al_vec)) orelse al_null(al_at(D, 2))) of
        true -> Cmod;
        false -> xa_cmod_upd(Cmod, ':dbg', xa_dws_dbg_with_ckpts(D, nil))
    end.

%% Destination vreg names of an AIR-L instruction's `dsts` list.
xa_dws_dst_names(Dsts, Acc) ->
    case (Dsts =:= nil orelse Dsts =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Nm = xa_air_v_dst_name(al_car(Dsts)),
            xa_dws_dst_names(
                al_cdr(Dsts),
                case is_list(Nm) of
                    true -> al_cons(Nm, Acc);
                    false -> Acc
                end
            )
    end.

%% Codegen state `st` with a checkpoint for AIR-L instruction `i` of `insts` (unchanged without `-g`).
xa_dws_x64_ckpt_at(Insts, I, St) ->
    D = xa_cmod_xcmdbg(al_nth(2, St)),
    case (not (is_tuple(D) andalso element(1, D) =:= al_vec)) of
        true -> St;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Src = xa_air_inst_src(Ins),
            Dns = xa_dws_dst_names(xa_air_inst_dsts(Ins), nil),
            case ((Src =:= nil orelse Src =:= []) andalso (Dns =:= nil orelse Dns =:= [])) of
                true -> St;
                false ->
                    [
                        al_nth(0, St),
                        al_nth(1, St),
                        xa_cmod_upd(
                            al_nth(2, St),
                            ':dbg',
                            xa_dws_dbg_with_ckpts(D, al_cons([al_nth(0, St), al_nth(1, St), Src, Dns], al_at(D, 2)))
                        )
                    ]
            end
    end.

%% Checkpoint at the end of a block's separately lowered instructions: the first instruction fused into the
%% terminator, when there is one.
xa_dws_x64_ckpt_end(Insts, N, St) ->
    case ((not al_vecp(xa_cmod_xcmdbg(al_nth(2, St)))) orelse (N >= xa_air_v_ninsts(Insts))) of
        true -> St;
        false -> xa_dws_x64_ckpt_at(Insts, N, St)
    end.

%% `(instruction . (src . dst-names))` pairs of the reversed IR list `pos`, split by the checkpoints `ks` (latest
%% first) whose list `w` (0 hot, 1 cold) marks where each one began; prepended to `acc` in program order.
%% Cold slow-path stubs (`w = 1`) keep `src` for lines/inlines but drop `dst-names` so they never hijack hot local defs.
xa_dws_x64_assign(Pos, Ks, W, Acc) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (not (is_list(Pos) andalso Pos =/= []))) of
        true -> Acc;
        false -> case (Pos =:= al_nth(W, al_car(Ks))) of
            true -> xa_dws_x64_assign(Pos, al_cdr(Ks), W, Acc);
            false -> xa_dws_x64_assign(
                al_cdr(Pos),
                Ks,
                W,
                al_cons([al_car(Pos) | al_cons(al_nth(2, al_car(Ks)), case (W =:= 0) of
                    true -> al_nth(3, al_car(Ks));
                    false -> nil
                end)], Acc)
            )
        end
    end.

%% Bucket the `(instruction . info)` pairs `rev` (reverse program order) by instruction content.
xa_dws_x64_bucket(Rev, M) ->
    case (Rev =:= nil orelse Rev =:= []) of
        true -> M;
        false ->
            Ins = al_car(al_car(Rev)),
            xa_dws_x64_bucket(al_cdr(Rev), al_put(M, Ins, al_cons(al_car(Rev), maps:get(Ins, M, nil))))
    end.

%% The content -> `(object . (src . dst-names))` map of one function's freshly lowered IR `st3`, or nil without `-g`.
xa_dws_x64_map(St3) ->
    D = xa_cmod_xcmdbg(al_nth(2, St3)),
    case ((not (is_tuple(D) andalso element(1, D) =:= al_vec)) orelse al_null(al_at(D, 2))) of
        true -> nil;
        false ->
            Hot = xa_dws_x64_assign(al_nth(0, St3), al_at(D, 2), 0, nil),
            Cold = xa_dws_x64_assign(al_nth(1, St3), al_at(D, 2), 1, nil),
            xa_dws_x64_bucket(lists:reverse((Hot ++ Cold)), #{})
    end.

%% Remove the entry for object `ins` from bucket `es`: `(info . remaining)`, or nil when absent.
xa_dws_take_eq(Es, Ins, Pre) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Es)) =:= Ins) of
            true -> al_cons(al_cdr(al_car(Es)), xa_rev_prepend(Pre, al_cdr(Es)));
            false -> xa_dws_take_eq(al_cdr(Es), Ins, al_cons(al_car(Es), Pre))
        end
    end.

%% True when GPR id `r` is callee-saved on `a64` (x19..x25, x28) or x86-64 (rbx=3, r14=14, r15=15).
xa_dws_cs_gpr_p(R, A64) ->
    case al_truthy(A64) of
        true -> (((R >= 19) andalso (R =< 25)) orelse (R =:= 28));
        false -> ((R =:= 3) orelse (R =:= 14) orelse (R =:= 15))
    end.

%% True when final backend IR instruction `ins` does not fall through (jump, branch-reg, return, trap).
xa_dws_nofall_ir_p(Ins, A64) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            case al_truthy(A64) of
                true ->
                    ((Op =:= b) orelse
                        (Op =:= 'b-far') orelse
                        (Op =:= br) orelse
                        (Op =:= ret) orelse
                        (Op =:= brk) orelse
                        (Op =:= udf));
                false ->
                    (is_number(Op) andalso
                        ((Op =:= 7) orelse (Op =:= 8) orelse (Op =:= 21) orelse (Op =:= 60) orelse (Op =:= 115)))
            end
    end.

%% Scan one AIR-L block's instructions for `f64` boxing (`l.store f64` + `l.tag 5`), `i64` fixnum tagging
%% (`l.shl 3` + `l.fix.word`), and tagged-fixnum `l.fix.word` aliases, recording `boxed-var -> (var ty primary-p)` in `ubm`.
xa_dws_unbox_scan_insts(Insts, I, N, F64p, Shl3, Ubm) ->
    case (I >= N) of
        true -> al_vec([F64p, Shl3, Ubm]);
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Args = xa_air_inst_args(Ins),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case (is_list(Dsts) andalso Dsts =/= []) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case ((Op =:= "l.store") andalso
                (xa_list_len(Args) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, Args)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, Args))) =:= "f64") andalso
                (xa_air_v_op_tag(al_nth(1, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(3, Args)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Args)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, Args)) =:= 8)) of
                true -> xa_dws_unbox_scan_insts(
                    Insts,
                    al_wrap((I + 1)),
                    N,
                    al_put(F64p, xa_air_v_op_arg1(al_nth(1, Args)), xa_air_v_op_arg1(al_nth(3, Args))),
                    Shl3,
                    Ubm
                );
                false -> case ((Op =:= "l.tag") andalso
                    is_list(D0) andalso
                    (xa_list_len(Args) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                    (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, Args)) =:= 5) andalso
                    maps:is_key(xa_air_v_op_arg1(al_nth(0, Args)), F64p)) of
                    true -> xa_dws_unbox_scan_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        F64p,
                        Shl3,
                        al_put(Ubm, D0, [maps:get(xa_air_v_op_arg1(al_nth(0, Args)), F64p, nil), "f64", true])
                    );
                    false -> case ((Op =:= "l.shl") andalso
                        is_list(D0) andalso
                        (xa_list_len(Args) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, Args)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, Args)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Args)) =:= 3)) of
                        true -> xa_dws_unbox_scan_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            F64p,
                            al_put(Shl3, D0, xa_air_v_op_arg1(al_nth(0, Args))),
                            Ubm
                        );
                        false -> case ((Op =:= "l.fix.word") andalso
                            is_list(D0) andalso
                            (is_list(Args) andalso Args =/= []) andalso
                            (xa_air_v_op_tag(al_car(Args)) =:= var)) of
                            true -> Srcv = xa_air_v_op_arg1(al_car(Args)),
                            xa_dws_unbox_scan_insts(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                F64p,
                                Shl3,
                                case maps:is_key(Srcv, Shl3) of
                                    true -> al_put(Ubm, D0, [maps:get(Srcv, Shl3, nil), "i64", true]);
                                    false -> al_put(Ubm, D0, [Srcv, "val", nil])
                                end
                            );
                            false -> xa_dws_unbox_scan_insts(Insts, al_wrap((I + 1)), N, F64p, Shl3, Ubm)
                        end
                    end
                end
            end
    end.

%% Scan all blocks of AIR-L function `fn` to recover unboxed `f64`/`i64` and tagged-fixnum SSA vars for boxed `val` locals.
xa_dws_unbox_scan_blks(Blocks, B, Nb, F64p, Shl3, Ubm) ->
    case (B >= Nb) of
        true -> Ubm;
        false ->
            Insts = xa_air_blk_insts(xa_air_v_blk_at(Blocks, B)),
            R = xa_dws_unbox_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), F64p, Shl3, Ubm),
            xa_dws_unbox_scan_blks(Blocks, al_wrap((B + 1)), Nb, al_at(R, 0), al_at(R, 1), al_at(R, 2))
    end.

%% Build `boxed-vname -> (unboxed-vname ty primary-p)` map for an AIR-L function.
xa_dws_unbox_scan(AirLFn) ->
    Blocks = xa_air_fn_blocks(AirLFn),
    xa_dws_unbox_scan_blks(Blocks, 0, xa_air_v_nblks(Blocks), #{}, #{}, #{}).

%% Remap `"dbg-locals"` entries with pre-DCE `ubm` so dead `l.tag`/`l.fix.word` boxing never drops `-g` local bindings.
xa_dws_airl_remap_locs(Locs, Ubm, Acc, Chg) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            It = al_car(Locs),
            V = al_at(It, 2),
            Hit = maps:get(V, Ubm, nil),
            case ((is_list(Hit) andalso Hit =/= []) andalso
                is_list(al_car(Hit)) andalso
                (not (al_car(Hit) =:= V))) of
                true ->
                    U = al_car(Hit),
                    Uty = al_car(al_cdr(Hit)),
                    Pri = al_nth(2, Hit),
                    Nit = case al_truthy(Pri) of
                        true -> al_vec([al_at(It, 0), al_at(It, 1), U, Uty, V, al_at(It, 3)]);
                        false -> case (al_len(It) > 4) of
                            true -> It;
                            false -> al_vec([al_at(It, 0), al_at(It, 1), V, al_at(It, 3), U, Uty])
                        end
                    end,
                    xa_dws_airl_remap_locs(
                        al_cdr(Locs),
                        Ubm,
                        al_cons(Nit, Acc),
                        case Chg of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (not (Nit =:= It)) end
                    );
                false -> xa_dws_airl_remap_locs(al_cdr(Locs), Ubm, al_cons(It, Acc), Chg)
            end
    end.

%% Follow `ret-subst` (`vname -> (var next)`) up to `lim` hops to find the surviving SSA variable name.
xa_dws_h_subst_one(V, RetSubst, Lim) ->
    case ((Lim =< 0) orelse (not is_list(V))) of
        true -> V;
        false ->
            Hit = maps:get(V, RetSubst, nil),
            case ((is_list(Hit) andalso Hit =/= []) andalso
                (al_car(Hit) =:= var) andalso
                is_list(al_car(al_cdr(Hit))) andalso
                (not (al_car(al_cdr(Hit)) =:= V))) of
                true -> xa_dws_h_subst_one(al_car(al_cdr(Hit)), RetSubst, al_wrap((Lim - 1)));
                false -> V
            end
    end.

%% Remap `"dbg-locals"` SSA names through AIR-H inliner `ret-subst`: `(new-locs . chg-p)`.
xa_dws_h_subst_locs(Locs, RetSubst, Acc, Chg) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> al_cons(lists:reverse(Acc), Chg);
        false ->
            It = al_car(Locs),
            V = al_at(It, 2),
            Nv = xa_dws_h_subst_one(V, RetSubst, 8),
            case (Nv =:= V) of
                true -> xa_dws_h_subst_locs(al_cdr(Locs), RetSubst, al_cons(It, Acc), Chg);
                false ->
                    xa_dws_h_subst_locs(
                        al_cdr(Locs),
                        RetSubst,
                        al_cons(al_vec([al_at(It, 0), al_at(It, 1), Nv, al_at(It, 3)]), Acc),
                        true
                    )
            end
    end.

%% Preserve `-g` `"dbg-locals"` bindings across AIR-H single-block inlining `ret-subst` (O(1) no-op without `-g`).
xa_dws_h_subst_locals(Fn, RetSubst) ->
    Attrs = xa_air_fn_attrs(Fn),
    Dl = case ((Attrs =:= nil orelse Attrs =:= []) orelse
        (not is_map(RetSubst)) orelse
        (al_len(RetSubst) =:= 0)) of
        true -> nil;
        false -> xa_air_v_get_attr(Attrs, "dbg-locals")
    end,
    case ((Dl =:= nil orelse Dl =:= []) orelse (not al_pairp(al_cdr(Dl)))) of
        true -> Fn;
        false ->
            R = xa_dws_h_subst_locs(al_cdr(Dl), RetSubst, nil, nil),
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false ->
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        xa_air_fn_blocks(Fn),
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        xa_dws_airl_set_locs(Attrs, al_car(R), nil)
                    )
            end
    end.

%% Replace the `"dbg-locals"` attribute in `attrs` with `nlocs`.
xa_dws_airl_set_locs(Attrs, Nlocs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "dbg-locals")) of
                true -> xa_dws_airl_set_locs(al_cdr(Attrs), Nlocs, al_cons(["dbg-locals", Nlocs], Acc));
                false -> xa_dws_airl_set_locs(al_cdr(Attrs), Nlocs, al_cons(A, Acc))
            end
    end.

%% Preserve `-g` `"dbg-locals"` bindings across AIR-L DCE by recording unboxed `f64`/`i64` and tagged-fixnum aliases
%% before dead `l.tag`/`l.fix.word` instructions are removed; O(1) no-op when `-g` is off.
xa_dws_airl_unbox_locals(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Dl = case (Attrs =:= nil orelse Attrs =:= []) of
        true -> nil;
        false -> xa_air_v_get_attr(Attrs, "dbg-locals")
    end,
    case ((Dl =:= nil orelse Dl =:= []) orelse (not al_pairp(al_cdr(Dl)))) of
        true -> Fn;
        false ->
            Ubm = xa_dws_unbox_scan(Fn),
            R = case (al_len(Ubm) =:= 0) of
                true -> [nil];
                false -> xa_dws_airl_remap_locs(al_cdr(Dl), Ubm, nil, nil)
            end,
            case (not al_truthy(al_cdr(R))) of
                true -> Fn;
                false ->
                    xa_air_mk_fn(
                        xa_air_fn_name(Fn),
                        xa_air_fn_params(Fn),
                        xa_air_fn_rets(Fn),
                        xa_air_fn_effects(Fn),
                        xa_air_fn_caps(Fn),
                        xa_air_fn_blocks(Fn),
                        xa_air_fn_valtbl(Fn),
                        xa_air_fn_valord(Fn),
                        xa_air_fn_blkidx(Fn),
                        xa_dws_airl_set_locs(Attrs, al_car(R), nil)
                    )
            end
    end.

%% True when AIR type string `ty` is a supported DWARF base type (`val`, `i64`, `f64`, `b1`).
xa_dws_dwarf_type(Ty) ->
    case (Ty =:= "i64") of
        true -> "i64";
        false -> case (Ty =:= "f64") of
            true -> "f64";
            false -> case (Ty =:= "b1") of
                true -> "b1";
                false -> "val"
            end
        end
    end.

%% Resolve one SSA variable `vname` of DWARF type `vty` to a backend location `xloc`, or nil when ineligible.
xa_dws_resolve_one_xloc(Vname, Vty, LocMap, Vmap, Fr, A64, SkipCsP, SkipRawP) ->
    Vid = case is_map(Vmap) of
        true -> xa_air_ra_vmap_get(Vmap, Vname);
        false -> nil
    end,
    Loc = case (is_number(Vid) andalso is_map(LocMap)) of
        true -> maps:get(Vid, LocMap, nil);
        false -> nil
    end,
    Frameless = case al_truthy(A64) of
        true -> xa_be_a64_fr_frameless_p(Fr);
        false -> xa_be_x64_fr_frameless_p(Fr)
    end,
    RawP = ((is_list(Loc) andalso Loc =/= []) andalso (al_car(Loc) =:= 'raw-slot')),
    Ok0 = ((not (Loc =:= nil orelse Loc =:= [])) andalso
        (not (al_truthy(SkipRawP) andalso al_truthy(RawP))) andalso
        (not ((is_list(Loc) andalso Loc =/= []) andalso
            ((al_car(Loc) =:= 'simd-slot') orelse
                (al_car(Loc) =:= 'scratch-slot') orelse
                (al_car(Loc) =:= 'fp-tmp') orelse
                (al_car(Loc) =:= 'fp-tmp2') orelse
                (al_car(Loc) =:= 'simd-tmp') orelse
                (al_car(Loc) =:= 'simd-tmp2') orelse
                (al_car(Loc) =:= 'ymm-tmp'))))),
    Xloc = case al_truthy(Ok0) of
        true ->
            case al_truthy(A64) of
                true -> xa_be_a64_resolve_loc(Loc, Fr);
                false -> xa_be_x64_resolve_loc(Loc, Fr)
            end;
        false -> nil
    end,
    case ((is_list(Xloc) andalso Xloc =/= []) andalso
        (not ((al_car(Xloc) =:= mem) andalso al_truthy(Frameless))) andalso
        (not ((al_car(Xloc) =:= gpr) andalso
            al_truthy(SkipCsP) andalso
            al_truthy(xa_dws_cs_gpr_p(al_cdr(Xloc), A64)))) andalso
        (not (al_car(Xloc) =:= ymm)) andalso
        ((al_car(Xloc) =:= gpr) orelse
            (al_car(Xloc) =:= mem) orelse
            ((Vty =:= "f64") andalso ((al_car(Xloc) =:= xmm) orelse (al_car(Xloc) =:= fpr))))) of
        true -> Xloc;
        false -> nil
    end.

%% Pick primary and fallback `(var . ty)` pair for one `"dbg-locals"` item using `ubm` and any pre-DCE slot 4/5 fallback.
xa_dws_local_cands(It, V0, Vty0, Ubm) ->
    Uh = case is_map(Ubm) of
        true -> maps:get(V0, Ubm, nil);
        false -> nil
    end,
    PriU = case (is_list(Uh) andalso Uh =/= []) of
        true ->
            case al_truthy(al_nth(2, Uh)) of true -> (not (al_car(Uh) =:= V0)); false -> nil end;
        false -> nil
    end,
    FbU = ((is_list(Uh) andalso Uh =/= []) andalso
        (not al_truthy(al_nth(2, Uh))) andalso
        (not (al_car(Uh) =:= V0))),
    HasS4 = ((al_len(It) > 5) andalso is_list(al_at(It, 4)) andalso (not (al_at(It, 4) =:= V0))),
    case al_truthy(PriU) of
        true -> [al_car(Uh), al_car(al_cdr(Uh)), V0, Vty0];
        false -> case al_truthy(FbU) of
            true -> [V0, Vty0, al_car(Uh), al_car(al_cdr(Uh))];
            false -> case al_truthy(HasS4) of
                true -> [V0, Vty0, al_at(It, 4), xa_dws_dwarf_type(al_at(It, 5))];
                false -> [V0, Vty0, nil, nil]
            end
        end
    end.

%% Resolve a function's recorded `"dbg-locals"` against RA `loc-map`, `vmap`, and frame `fr`.
%% Returns `(resolved-list . vname->idxs-map)` where each resolved entry is `#(idx nm file line vty xloc ssa-var fb)`.
xa_dws_resolve_locals(Locs, LocMap, Vmap, Fr, Valtbl, Ubm, A64, SkipCsP, SkipRawP, Idx, Acc, Vm) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> al_cons(lists:reverse(Acc), Vm);
        false ->
            It = al_car(Locs),
            Nm = al_at(It, 0),
            Dsrc = al_at(It, 1),
            Fi = xa_dws_src_file(Dsrc),
            Ln = xa_dws_src_line(Dsrc),
            V0 = al_at(It, 2),
            Vty00 = case is_map(Valtbl) of
                true -> xa_air_v_val_type(V0, Valtbl);
                false -> al_at(It, 3)
            end,
            Vty0 = xa_dws_dwarf_type(
                case is_list(Vty00) of
                    true -> Vty00;
                    false -> al_at(It, 3)
                end
            ),
            Cs = xa_dws_local_cands(It, V0, Vty0, Ubm),
            Vp = al_nth(0, Cs),
            Tp = al_nth(1, Cs),
            Vf = al_nth(2, Cs),
            Tf = al_nth(3, Cs),
            Xp = xa_dws_resolve_one_xloc(Vp, Tp, LocMap, Vmap, Fr, A64, SkipCsP, SkipRawP),
            Xf = case is_list(Vf) of
                true -> xa_dws_resolve_one_xloc(Vf, Tf, LocMap, Vmap, Fr, A64, SkipCsP, SkipRawP);
                false -> nil
            end,
            case (not (Xp =:= nil orelse Xp =:= [])) of
                true -> HasFb = (not (Xf =:= nil orelse Xf =:= [])),
                FbIdx = al_wrap((Idx + 1)),
                Fb = case al_truthy(HasFb) of
                    true -> al_vec([FbIdx, Nm, Fi, Ln, Tf, Xf, Vf, nil]);
                    false -> nil
                end,
                Rec = al_vec([Idx, Nm, Fi, Ln, Tp, Xp, Vp, Fb]),
                Vm1 = al_put(Vm, Vp, al_cons(Idx, maps:get(Vp, Vm, nil))),
                Vm2 = case al_truthy(HasFb) of
                    true -> al_put(Vm1, Vf, al_cons(FbIdx, maps:get(Vf, Vm1, nil)));
                    false -> Vm1
                end,
                xa_dws_resolve_locals(
                    al_cdr(Locs),
                    LocMap,
                    Vmap,
                    Fr,
                    Valtbl,
                    Ubm,
                    A64,
                    SkipCsP,
                    SkipRawP,
                    case al_truthy(HasFb) of
                        true -> al_wrap((Idx + 2));
                        false -> al_wrap((Idx + 1))
                    end,
                    al_cons(Rec, Acc),
                    Vm2
                );
                false -> case (not (Xf =:= nil orelse Xf =:= [])) of
                    true -> Rec_1 = al_vec([Idx, Nm, Fi, Ln, Tf, Xf, Vf, nil]),
                    xa_dws_resolve_locals(
                        al_cdr(Locs),
                        LocMap,
                        Vmap,
                        Fr,
                        Valtbl,
                        Ubm,
                        A64,
                        SkipCsP,
                        SkipRawP,
                        al_wrap((Idx + 1)),
                        al_cons(Rec_1, Acc),
                        al_put(Vm, Vf, al_cons(Idx, maps:get(Vf, Vm, nil)))
                    );
                    false -> xa_dws_resolve_locals(
                        al_cdr(Locs),
                        LocMap,
                        Vmap,
                        Fr,
                        Valtbl,
                        Ubm,
                        A64,
                        SkipCsP,
                        SkipRawP,
                        Idx,
                        Acc,
                        Vm
                    )
                end
            end
    end.

%% Update `last-def` map (`vname -> seq`) for all names in `dnames` that appear in `vm`.
xa_dws_mark_defs(Dnames, Vm, Seq, LastDef) ->
    case (Dnames =:= nil orelse Dnames =:= []) of
        true -> LastDef;
        false ->
            V = al_car(Dnames),
            xa_dws_mark_defs(
                al_cdr(Dnames),
                Vm,
                Seq,
                case maps:is_key(V, Vm) of
                    true -> al_put(LastDef, V, Seq);
                    false -> LastDef
                end
            )
    end.

%% Match every instruction in `xs` against `dm`, producing `(list matched-list last-def-map rem-dm)` in program order.
xa_dws_match_ir_ex(Xs, Dm, Vm, A64, Seq, Acc, LastDef) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [lists:reverse(Acc), LastDef, Dm];
        false ->
            Ins = al_car(Xs),
            case al_truthy(case al_truthy(A64) of
                true -> xa_dws_a64_non_ins_p(Ins);
                false -> ((not (is_list(Ins) andalso Ins =/= [])) orelse (al_car(Ins) =:= 0))
            end) of
                true -> xa_dws_match_ir_ex(al_cdr(Xs), Dm, Vm, A64, al_wrap((Seq + 1)), al_cons([Ins], Acc), LastDef);
                false ->
                    Hit = xa_dws_take_eq(maps:get(Ins, Dm, nil), Ins, nil),
                    Info = case (Hit =:= nil orelse Hit =:= []) of
                        true -> nil;
                        false -> al_car(Hit)
                    end,
                    Dm1 = case (Hit =:= nil orelse Hit =:= []) of
                        true -> Dm;
                        false -> al_put(Dm, Ins, al_cdr(Hit))
                    end,
                    Ld1 = case ((is_list(Info) andalso Info =/= []) andalso
                        al_pairp(al_cdr(Info)) andalso
                        (not (Vm =:= nil orelse Vm =:= [])) andalso
                        (not al_truthy(xa_dws_nofall_ir_p(Ins, A64)))) of
                        true -> xa_dws_mark_defs(al_cdr(Info), Vm, Seq, LastDef);
                        false -> LastDef
                    end,
                    xa_dws_match_ir_ex(
                        al_cdr(Xs),
                        Dm1,
                        Vm,
                        A64,
                        al_wrap((Seq + 1)),
                        al_cons(al_cons(Ins, Info), Acc),
                        Ld1
                    )
            end
    end.

%% Match every instruction in `xs` against `dm`, producing `(matched-list . last-def-map)` in program order.
xa_dws_match_ir(Xs, Dm, Vm, A64, Seq, Acc, LastDef) ->
    R = xa_dws_match_ir_ex(Xs, Dm, Vm, A64, Seq, Acc, LastDef),
    al_cons(al_nth(0, R), al_nth(1, R)).

%% Return destination register key `(kind . reg)` (`'gpr` or `'fpr`) of an AArch64 IR instruction, or nil.
xa_dws_a64_dst_reg(Ins) ->
    case ((not (is_list(Ins) andalso Ins =/= [])) orelse
        (not al_pairp(al_cdr(Ins))) orelse
        (not is_number(al_nth(1, Ins)))) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            Rd = al_nth(1, Ins),
            case ((Op =:= 'ldur-d') orelse
                (Op =:= 'ldr-d') orelse
                (Op =:= 'ldr-d-rx') orelse
                (Op =:= 'ldr-d-sx') orelse
                (Op =:= 'fmov-dd') orelse
                (Op =:= 'fmov-dx') orelse
                (Op =:= 'fadd-d') orelse
                (Op =:= 'fsub-d') orelse
                (Op =:= 'fmul-d') orelse
                (Op =:= 'fdiv-d') orelse
                (Op =:= 'fsqrt-d') orelse
                (Op =:= 'fneg-d') orelse
                (Op =:= 'fabs-d') orelse
                (Op =:= 'fmadd-d') orelse
                (Op =:= 'fmsub-d') orelse
                (Op =:= 'scvtf-dx') orelse
                (Op =:= 'fcsel-d') orelse
                (Op =:= 'fcvt-ds')) of
                true -> al_cons(fpr, Rd);
                false -> case ((Op =:= 'add-r') orelse
                    (Op =:= 'sub-r') orelse
                    (Op =:= 'and-r') orelse
                    (Op =:= 'orr-r') orelse
                    (Op =:= 'eor-r') orelse
                    (Op =:= 'add-i') orelse
                    (Op =:= 'sub-i') orelse
                    (Op =:= 'mov-rr') orelse
                    (Op =:= movz) orelse
                    (Op =:= movn) orelse
                    (Op =:= mul) orelse
                    (Op =:= madd) orelse
                    (Op =:= msub) orelse
                    (Op =:= ubfm) orelse
                    (Op =:= sbfm) orelse
                    (Op =:= 'ldur-x') orelse
                    (Op =:= 'ldr-x') orelse
                    (Op =:= ldursw) orelse
                    (Op =:= 'ldrsw-rx') orelse
                    (Op =:= 'ldr-rx') orelse
                    (Op =:= 'add-r-lsl') orelse
                    (Op =:= 'add-r-lsr') orelse
                    (Op =:= 'add-r-asr') orelse
                    (Op =:= 'sub-r-lsl') orelse
                    (Op =:= 'sub-r-lsr') orelse
                    (Op =:= 'sub-r-asr') orelse
                    (Op =:= 'and-r-lsl') orelse
                    (Op =:= 'and-r-lsr') orelse
                    (Op =:= 'and-r-asr') orelse
                    (Op =:= 'orr-r-lsl') orelse
                    (Op =:= 'orr-r-lsr') orelse
                    (Op =:= 'orr-r-asr') orelse
                    (Op =:= 'eor-r-lsl') orelse
                    (Op =:= 'eor-r-lsr') orelse
                    (Op =:= 'eor-r-asr')) of
                    true -> al_cons(gpr, Rd);
                    false -> nil
                end
            end
    end.

%% Return destination location key `(kind . loc)` (`'mem`, `'gpr`, or `'xmm`) of an x86-64 IR instruction, or nil.
xa_dws_x64_dst_loc(Ins) ->
    case ((not (is_list(Ins) andalso Ins =/= [])) orelse
        (not is_number(al_car(Ins))) orelse
        (not al_pairp(al_cdr(Ins)))) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            A1 = al_nth(1, Ins),
            case (((Op =:= 3) orelse (Op =:= 96) orelse (Op =:= 115) orelse (Op =:= 136) orelse (Op =:= 142)) andalso
                is_number(A1) andalso
                (A1 =:= 5) andalso
                al_pairp(al_cdr(al_cdr(Ins))) andalso
                is_number(al_nth(2, Ins))) of
                true -> al_cons(mem, al_nth(2, Ins));
                false -> case ((Op =:= 76) andalso al_pairp(al_cdr(al_cdr(Ins))) andalso is_number(al_nth(2, Ins))) of
                    true -> al_cons(gpr, al_nth(2, Ins));
                    false -> case (not is_number(A1)) of
                        true -> nil;
                        false -> case ((Op =:= 79) orelse
                            (Op =:= 86) orelse
                            (Op =:= 87) orelse
                            (Op =:= 88) orelse
                            (Op =:= 89) orelse
                            (Op =:= 90) orelse
                            (Op =:= 92) orelse
                            (Op =:= 94) orelse
                            (Op =:= 95) orelse
                            (Op =:= 114) orelse
                            (Op =:= 116) orelse
                            (Op =:= 117) orelse
                            (Op =:= 118) orelse
                            (Op =:= 119) orelse
                            (Op =:= 152) orelse
                            (Op =:= 161) orelse
                            (Op =:= 168) orelse
                            (Op =:= 184) orelse
                            (Op =:= 185) orelse
                            (Op =:= 215)) of
                            true -> al_cons(xmm, A1);
                            false -> case ((Op =:= 1) orelse
                                (Op =:= 2) orelse
                                (Op =:= 4) orelse
                                (Op =:= 11) orelse
                                (Op =:= 12) orelse
                                (Op =:= 14) orelse
                                (Op =:= 15) orelse
                                (Op =:= 16) orelse
                                (Op =:= 23) orelse
                                (Op =:= 24) orelse
                                (Op =:= 25) orelse
                                (Op =:= 26) orelse
                                (Op =:= 27) orelse
                                (Op =:= 31) orelse
                                (Op =:= 32) orelse
                                (Op =:= 33) orelse
                                (Op =:= 34) orelse
                                (Op =:= 35) orelse
                                (Op =:= 36) orelse
                                (Op =:= 37) orelse
                                (Op =:= 38) orelse
                                (Op =:= 56) orelse
                                (Op =:= 61) orelse
                                (Op =:= 62) orelse
                                (Op =:= 77) orelse
                                (Op =:= 80) orelse
                                (Op =:= 93) orelse
                                (Op =:= 120) orelse
                                (Op =:= 135) orelse
                                (Op =:= 141) orelse
                                (Op =:= 145) orelse
                                (Op =:= 148)) of
                                true -> al_cons(gpr, A1);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Return target-appropriate destination location key for `ins` (`a64` selects AArch64 vs x86-64).
xa_dws_dst_key(Ins, A64) ->
    case al_truthy(A64) of
        true -> xa_dws_a64_dst_reg(Ins);
        false -> xa_dws_x64_dst_loc(Ins)
    end.

%% Build `vname -> xloc` map from resolved local records `rlocs` (including slot-7 fallbacks) so fused-def recovery
%% only matches instructions writing a variable's actual resolved home (`(mem . off)` / `(gpr . r)` / `(fpr|xmm . r)`).
xa_dws_vloc_map(Rlocs, M) ->
    case (Rlocs =:= nil orelse Rlocs =:= []) of
        true -> M;
        false ->
            Rec = al_car(Rlocs),
            M1 = al_put(M, al_at(Rec, 6), al_at(Rec, 5)),
            Fb = case (al_len(Rec) > 7) of
                true -> al_at(Rec, 7);
                false -> nil
            end,
            M2 = case (is_tuple(Fb) andalso element(1, Fb) =:= al_vec) of
                true -> al_put(M1, al_at(Fb, 6), al_at(Fb, 5));
                false -> M1
            end,
            xa_dws_vloc_map(al_cdr(Rlocs), M2)
    end.

%% Collect missing `(src . vname)` pairs from `dnames` (in `vm`, absent from `last-def`, matching `rk`) onto `acc`.
xa_dws_a64_miss_dnames(Dnames, Src, Vm, LastDef, VlocM, Rk, Acc) ->
    case (Dnames =:= nil orelse Dnames =:= []) of
        true -> Acc;
        false ->
            V = al_car(Dnames),
            xa_dws_a64_miss_dnames(
                al_cdr(Dnames),
                Src,
                Vm,
                LastDef,
                VlocM,
                Rk,
                case (maps:is_key(V, Vm) andalso
                    (not maps:is_key(V, LastDef)) andalso
                    ((VlocM =:= nil orelse VlocM =:= []) orelse (maps:get(V, VlocM, nil) =:= Rk))) of
                    true -> al_cons(al_cons(Src, V), Acc);
                    false -> Acc
                end
            )
    end.

%% Collect missing `(src . vname)` entries from remaining unmatched `dm` bucket `es` onto `acc`.
xa_dws_a64_rem_bucket(Es, Vm, LastDef, VlocM, Rk, Acc) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> Acc;
        false ->
            Info = al_cdr(al_car(Es)),
            Src = case (is_list(Info) andalso Info =/= []) of
                true -> al_car(Info);
                false -> nil
            end,
            Ms = case ((is_list(Info) andalso Info =/= []) andalso al_pairp(al_cdr(Info))) of
                true -> xa_dws_a64_miss_dnames(al_cdr(Info), Src, Vm, LastDef, VlocM, Rk, nil);
                false -> nil
            end,
            xa_dws_a64_rem_bucket(al_cdr(Es), Vm, LastDef, VlocM, Rk, (Ms ++ Acc))
    end.

%% Index remaining unmatched defining instructions in `rem-dm` by destination key `(kind . loc)`.
xa_dws_a64_rem_by_reg(Ks, RemDm, Vm, LastDef, VlocM, A64, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false ->
            Ins = al_car(Ks),
            Es = maps:get(Ins, RemDm, nil),
            Rk = case (is_list(Es) andalso Es =/= []) of
                true -> xa_dws_dst_key(Ins, A64);
                false -> nil
            end,
            case (not (Rk =:= nil orelse Rk =:= [])) of
                true ->
                    Ms = xa_dws_a64_rem_bucket(Es, Vm, LastDef, VlocM, Rk, nil),
                    xa_dws_a64_rem_by_reg(
                        al_cdr(Ks),
                        RemDm,
                        Vm,
                        LastDef,
                        VlocM,
                        A64,
                        case (Ms =:= nil orelse Ms =:= []) of
                            true -> M;
                            false -> al_put(M, Rk, (Ms ++ maps:get(Rk, M, nil)))
                        end
                    );
                false -> xa_dws_a64_rem_by_reg(al_cdr(Ks), RemDm, Vm, LastDef, VlocM, A64, M)
            end
    end.

%% Collect variable names from `(src . vname)` list `ms` whose `src` falls in same file and `[lo-ln, hi-ln]` inclusive.
xa_dws_a64_pick_in_span(Ms, CurSrc, NextSrc, Acc) ->
    case ((Ms =:= nil orelse Ms =:= []) orelse
        (CurSrc =:= nil orelse CurSrc =:= []) orelse
        (NextSrc =:= nil orelse NextSrc =:= [])) of
        true -> Acc;
        false ->
            It = al_car(Ms),
            S = al_car(It),
            Cf = xa_dws_src_file(CurSrc),
            Nf = xa_dws_src_file(NextSrc),
            Cl = xa_dws_src_line(CurSrc),
            Nl = xa_dws_src_line(NextSrc),
            Ok = ((not (S =:= nil orelse S =:= [])) andalso
                (Cf =:= Nf) andalso
                (xa_dws_src_file(S) =:= Cf) andalso
                (Cl =< Nl) andalso
                (xa_dws_src_line(S) >= Cl) andalso
                (xa_dws_src_line(S) =< Nl)),
            xa_dws_a64_pick_in_span(
                al_cdr(Ms),
                CurSrc,
                NextSrc,
                case al_truthy(Ok) of
                    true -> al_cons(al_cdr(It), Acc);
                    false -> Acc
                end
            )
    end.

%% Pick a unique matching variable from `(src . vname)` candidates `ms` using surrounding source locations `cur-src`
%% and `next-src`, preferring an exact file+line match, else a unique candidate within `[cur-line, next-line]`.
xa_dws_a64_pick_miss(Ms, CurSrc, NextSrc) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Ms)) of
            true -> al_cdr(al_car(Ms));
            false -> H1 = xa_dws_a64_pick_by_src(Ms, CurSrc, nil),
            case ((is_list(H1) andalso H1 =/= []) andalso al_null(al_cdr(H1))) of
                true -> al_car(H1);
                false ->
                    H2 = xa_dws_a64_pick_by_src(Ms, NextSrc, nil),
                    case ((is_list(H2) andalso H2 =/= []) andalso al_null(al_cdr(H2))) of
                        true -> al_car(H2);
                        false ->
                            H3 = xa_dws_a64_pick_in_span(Ms, CurSrc, NextSrc, nil),
                            case ((is_list(H3) andalso H3 =/= []) andalso al_null(al_cdr(H3))) of
                                true -> al_car(H3);
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Collect variable names from `(src . vname)` list `ms` whose `src` matches `want` (same file and line).
xa_dws_a64_pick_by_src(Ms, Want, Acc) ->
    case ((Ms =:= nil orelse Ms =:= []) orelse (Want =:= nil orelse Want =:= [])) of
        true -> Acc;
        false ->
            It = al_car(Ms),
            S = al_car(It),
            Ok = ((not (S =:= nil orelse S =:= [])) andalso
                (xa_dws_src_file(S) =:= xa_dws_src_file(Want)) andalso
                (xa_dws_src_line(S) =:= xa_dws_src_line(Want))),
            xa_dws_a64_pick_by_src(
                al_cdr(Ms),
                Want,
                case al_truthy(Ok) of
                    true -> al_cons(al_cdr(It), Acc);
                    false -> Acc
                end
            )
    end.

%% Nearest non-nil statement `src` within the next `k` matched pairs.
xa_dws_a64_next_src(Pairs, K) ->
    case ((Pairs =:= nil orelse Pairs =:= []) orelse (K =< 0)) of
        true -> nil;
        false -> case (al_pairp(al_cdr(al_car(Pairs))) andalso (not al_null(al_car(al_cdr(al_car(Pairs)))))) of
            true -> al_car(al_cdr(al_car(Pairs)));
            false -> xa_dws_a64_next_src(al_cdr(Pairs), al_wrap((K - 1)))
        end
    end.

%% Walk matched `(ins . info)` pairs to recover `last-def` entries for peephole-rewritten/fused defining ops.
xa_dws_a64_fused_walk(Pairs, ByReg, CurSrc, Seq, A64, LastDef) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> LastDef;
        false ->
            P = al_car(Pairs),
            Ins = al_car(P),
            Info = al_cdr(P),
            Cur1 = case ((is_list(Info) andalso Info =/= []) andalso (not al_null(al_car(Info)))) of
                true -> al_car(Info);
                false -> CurSrc
            end,
            Rk = case (Info =:= nil orelse Info =:= []) of
                true -> xa_dws_dst_key(Ins, A64);
                false -> nil
            end,
            Ms = case (Rk =:= nil orelse Rk =:= []) of
                true -> nil;
                false -> maps:get(Rk, ByReg, nil)
            end,
            V = case (Ms =:= nil orelse Ms =:= []) of
                true -> nil;
                false -> xa_dws_a64_pick_miss(Ms, Cur1, xa_dws_a64_next_src(al_cdr(Pairs), 4))
            end,
            Ld1 = case is_list(V) of
                true -> al_put(LastDef, V, Seq);
                false -> LastDef
            end,
            xa_dws_a64_fused_walk(al_cdr(Pairs), ByReg, Cur1, al_wrap((Seq + 1)), A64, Ld1)
    end.

%% Recover `last-def` positions for locals whose defining instruction was copy-forwarded or fused by peephole.
xa_dws_recover_fused(Pairs, RemDm, Vm, LastDef, Rlocs, A64) ->
    case ((Vm =:= nil orelse Vm =:= []) orelse (not is_map(RemDm)) orelse (al_len(RemDm) =:= 0)) of
        true -> LastDef;
        false ->
            VlocM = case (Rlocs =:= nil orelse Rlocs =:= []) of
                true -> nil;
                false -> xa_dws_vloc_map(Rlocs, #{})
            end,
            ByReg = xa_dws_a64_rem_by_reg(maps:keys(RemDm), RemDm, Vm, LastDef, VlocM, A64, #{}),
            case (al_len(ByReg) =:= 0) of
                true -> LastDef;
                false -> xa_dws_a64_fused_walk(Pairs, ByReg, nil, 0, A64, LastDef)
            end
    end.

%% Recover `last-def` positions for AArch64 locals whose defining instruction was copy-forwarded or fused by peephole.
xa_dws_a64_recover_fused(Pairs, RemDm, Vm, LastDef) ->
    xa_dws_recover_fused(Pairs, RemDm, Vm, LastDef, nil, true).

%% Build `seq -> (list of var-idxs)` map from `last-def` (`vname -> seq`) and `vm` (`vname -> idxs`).
xa_dws_seq_vars(Vnames, Vm, LastDef, M) ->
    case (Vnames =:= nil orelse Vnames =:= []) of
        true -> M;
        false ->
            V = al_car(Vnames),
            S = maps:get(V, LastDef, nil),
            xa_dws_seq_vars(
                al_cdr(Vnames),
                Vm,
                LastDef,
                case (S =:= nil orelse S =:= []) of
                    true -> M;
                    false -> al_put(M, S, (maps:get(V, Vm, nil) ++ maps:get(S, M, nil)))
                end
            )
    end.

%% Prepend `xdbg_vs_<fl>_<idx>` label instructions for each index in `idxs` onto reversed `acc`.
xa_dws_emit_vs_lbls(Idxs, Fl, A64, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Acc;
        false ->
            Lbl = xa_dw_join(["xdbg_vs_", Fl, "_", al_str(al_car(Idxs))]),
            xa_dws_emit_vs_lbls(
                al_cdr(Idxs),
                Fl,
                A64,
                al_cons(case al_truthy(A64) of
                    true -> [lbl, Lbl];
                    false -> [0, Lbl]
                end, Acc)
            )
    end.

%% Build a statement or inline-site label name for `src`, updating `inl-ctx`: `(label-name . new-inl-ctx)`.
xa_dws_mk_stmt_lbl(Fl, K, Src, InlCtx) ->
    Chain = xa_dws_src_chain(Src),
    case (Chain =:= nil orelse Chain =:= []) of
        true -> al_cons(xa_dw_join(["xdbg_", Fl, "_", al_str(K), "_", al_str(xa_dws_src_pos(Src))]), InlCtx);
        false ->
            Ir = xa_dws_intern_inl(Chain, InlCtx),
            al_cons(xa_dw_join(["xdbg_", Fl, "_", al_str(K), "_", al_str(xa_dws_src_pos(Src)), "_i", al_str(al_car(Ir))]), al_cdr(Ir))
    end.

%% Walk matched `(ins . info)` pairs, emitting statement/inline labels before instructions and `xdbg_vs_*` labels
%% after fall-through defining instructions. Resets inline chain when a real AIR-L instruction has `src = nil`
%% or when an unlabeled backend stub (`info = nil`) follows a no-fall-through terminator (`after-nf`).
xa_dws_emit_labels(Pairs, Fl, Cur, K, Seq, SvM, InlCtx, A64, AfterNf, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> al_cons(lists:reverse(Acc), InlCtx);
        false ->
            P = al_car(Pairs),
            Ins = al_car(P),
            Info = al_cdr(P),
            IsNon = case al_truthy(A64) of
                true -> xa_dws_a64_non_ins_p(Ins);
                false -> ((not (is_list(Ins) andalso Ins =/= [])) orelse (al_car(Ins) =:= 0))
            end,
            Src0 = case (is_list(Info) andalso Info =/= []) of
                true -> al_car(Info);
                false -> nil
            end,
            CurCh = xa_dws_src_chain(Cur),
            CloseInl = case (not al_truthy(IsNon)) of
                true ->
                    case (is_list(CurCh) andalso CurCh =/= []) of
                        true ->
                            case ((is_list(Info) andalso Info =/= []) andalso (Src0 =:= nil orelse Src0 =:= [])) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(AfterNf) of true -> (Info =:= nil orelse Info =:= []); false -> nil end
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            Src = case al_truthy(CloseInl) of
                true -> al_nth(1, al_car(CurCh));
                false -> Src0
            end,
            SkipPre = ((not al_truthy(A64)) andalso (is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 150)),
            EmitS = ((not al_truthy(SkipPre)) andalso
                (not (Src =:= nil orelse Src =:= [])) andalso
                (not (Src =:= Cur))),
            Sr = case al_truthy(EmitS) of
                true -> xa_dws_mk_stmt_lbl(Fl, K, Src, InlCtx);
                false -> nil
            end,
            Acc1 = case al_truthy(EmitS) of
                true ->
                    [Ins | al_cons(case al_truthy(A64) of
    true -> [lbl, al_car(Sr)];
    false -> [0, al_car(Sr)]
end, Acc)];
                false -> al_cons(Ins, Acc)
            end,
            Inl1 = case al_truthy(EmitS) of
                true -> al_cdr(Sr);
                false -> InlCtx
            end,
            Cur1 = case al_truthy(EmitS) of
                true -> Src;
                false -> Cur
            end,
            K1 = case al_truthy(EmitS) of
                true -> al_wrap((K + 1));
                false -> K
            end,
            NfP = case (not al_truthy(IsNon)) of true -> xa_dws_nofall_ir_p(Ins, A64); false -> nil end,
            Vidxs = case ((SvM =:= nil orelse SvM =:= []) orelse al_truthy(NfP)) of
                true -> nil;
                false -> maps:get(Seq, SvM, nil)
            end,
            Next150 = ((not al_truthy(A64)) andalso
                al_pairp(al_cdr(Pairs)) andalso
                al_pairp(al_car(al_car(al_cdr(Pairs)))) andalso
                (al_car(al_car(al_car(al_cdr(Pairs)))) =:= 150)),
            Acc2 = case ((is_list(Vidxs) andalso Vidxs =/= []) andalso (not al_truthy(Next150))) of
                true -> xa_dws_emit_vs_lbls(Vidxs, Fl, A64, Acc1);
                false -> Acc1
            end,
            xa_dws_emit_labels(
                al_cdr(Pairs),
                Fl,
                Cur1,
                K1,
                al_wrap((Seq + 1)),
                SvM,
                Inl1,
                A64,
                case al_truthy(IsNon) of
                    true -> AfterNf;
                    false -> NfP
                end,
                Acc2
            )
    end.

%% Final x86-64 IR labeling & `-g` metadata capture for one function: emits statement, inline-site, and local-var
%% start labels, stores resolved locals and interned inline chains in `cmod`'s `:dbg`, and resets checkpoints.
xa_dws_x64_finish_fn(Ir, Dm, FnLbl, AirLFn, LocMap, Vmap, Fr, SkipCsP, SkipRawP, Cmod) ->
    D = xa_cmod_xcmdbg(Cmod),
    case ((not (is_tuple(D) andalso element(1, D) =:= al_vec)) orelse
        (Dm =:= nil orelse Dm =:= []) orelse
        (not (is_list(Ir) andalso Ir =/= []))) of
        true -> al_cons(Ir, xa_dws_x64_reset(Cmod));
        false ->
            Fl = case is_list(FnLbl) of
                true -> FnLbl;
                false -> format_sexp(FnLbl)
            end,
            Lattr = xa_air_v_get_attr(xa_air_fn_attrs(AirLFn), "dbg-locals"),
            Ubm = case (Lattr =:= nil orelse Lattr =:= []) of
                true -> nil;
                false -> xa_dws_unbox_scan(AirLFn)
            end,
            Lr = case (Lattr =:= nil orelse Lattr =:= []) of
                true -> [nil];
                false ->
                    xa_dws_resolve_locals(
                        al_cdr(Lattr),
                        LocMap,
                        Vmap,
                        Fr,
                        xa_air_fn_valtbl(AirLFn),
                        Ubm,
                        nil,
                        SkipCsP,
                        SkipRawP,
                        0,
                        nil,
                        #{}
                    )
            end,
            Rlocs = al_car(Lr),
            Vm = al_cdr(Lr),
            Mr = xa_dws_match_ir_ex(al_cdr(Ir), Dm, Vm, nil, 0, nil, #{}),
            Ld = xa_dws_recover_fused(al_nth(0, Mr), al_nth(2, Mr), Vm, al_nth(1, Mr), Rlocs, nil),
            SvM = case (Vm =:= nil orelse Vm =:= []) of
                true -> nil;
                false -> xa_dws_seq_vars(maps:keys(Vm), Vm, Ld, #{})
            end,
            Inl0 = case (al_len(D) > 3) of
                true -> al_at(D, 3);
                false -> al_vec([1, #{}, #{}])
            end,
            Er = xa_dws_emit_labels(al_nth(0, Mr), Fl, nil, 0, 0, SvM, Inl0, nil, nil, nil),
            Flm0 = case (al_len(D) > 4) of
                true -> al_at(D, 4);
                false -> #{}
            end,
            Flm1 = case (Rlocs =:= nil orelse Rlocs =:= []) of
                true -> Flm0;
                false -> al_put(Flm0, Fl, Rlocs)
            end,
            Cmod1 = xa_cmod_upd(Cmod, ':dbg', al_vec([al_at(D, 0), al_at(D, 1), nil, al_cdr(Er), Flm1])),
            al_cons([al_car(Ir) | al_cons([0, xa_dw_join(["xdbg_", Fl, "_m"])], al_car(Er))], Cmod1)
    end.

%% Final AArch64 IR labeling & `-g` metadata capture for one function (twin of `xa-dws-x64-finish-fn`).
xa_dws_a64_finish_fn(Ir, DmCmod, FnLbl, AirLFn, LocMap, Vmap, Fr, SkipCsP, SkipRawP, Cmod, EvP) ->
    D0 = xa_cmod_xcmdbg(DmCmod),
    Dm = case ((is_tuple(D0) andalso element(1, D0) =:= al_vec) andalso is_map(al_at(D0, 2))) of
        true -> al_at(D0, 2);
        false -> nil
    end,
    D = xa_cmod_xcmdbg(Cmod),
    case (al_truthy(EvP) orelse
        (not (is_tuple(D) andalso element(1, D) =:= al_vec)) orelse
        (Dm =:= nil orelse Dm =:= []) orelse
        (not (is_list(Ir) andalso Ir =/= []))) of
        true -> al_cons(Ir, xa_dws_x64_reset(Cmod));
        false ->
            Fl = case is_list(FnLbl) of
                true -> FnLbl;
                false -> format_sexp(FnLbl)
            end,
            Lattr = xa_air_v_get_attr(xa_air_fn_attrs(AirLFn), "dbg-locals"),
            Ubm = case (Lattr =:= nil orelse Lattr =:= []) of
                true -> nil;
                false -> xa_dws_unbox_scan(AirLFn)
            end,
            Lr = case (Lattr =:= nil orelse Lattr =:= []) of
                true -> [nil];
                false ->
                    xa_dws_resolve_locals(
                        al_cdr(Lattr),
                        LocMap,
                        Vmap,
                        Fr,
                        xa_air_fn_valtbl(AirLFn),
                        Ubm,
                        true,
                        SkipCsP,
                        SkipRawP,
                        0,
                        nil,
                        #{}
                    )
            end,
            Rlocs = al_car(Lr),
            Vm = al_cdr(Lr),
            Mr = xa_dws_match_ir_ex(al_cdr(Ir), Dm, Vm, true, 0, nil, #{}),
            Ld = xa_dws_recover_fused(al_nth(0, Mr), al_nth(2, Mr), Vm, al_nth(1, Mr), Rlocs, true),
            SvM = case (Vm =:= nil orelse Vm =:= []) of
                true -> nil;
                false -> xa_dws_seq_vars(maps:keys(Vm), Vm, Ld, #{})
            end,
            Inl0 = case (al_len(D) > 3) of
                true -> al_at(D, 3);
                false -> al_vec([1, #{}, #{}])
            end,
            Er = xa_dws_emit_labels(al_nth(0, Mr), Fl, nil, 0, 0, SvM, Inl0, true, nil, nil),
            Flm0 = case (al_len(D) > 4) of
                true -> al_at(D, 4);
                false -> #{}
            end,
            Flm1 = case (Rlocs =:= nil orelse Rlocs =:= []) of
                true -> Flm0;
                false -> al_put(Flm0, Fl, Rlocs)
            end,
            Cmod1 = xa_cmod_upd(Cmod, ':dbg', al_vec([al_at(D, 0), al_at(D, 1), nil, al_cdr(Er), Flm1])),
            al_cons(al_cons(al_car(Ir), al_car(Er)), Cmod1)
    end.

%% True for a `-g` statement or marker label instruction.
xa_dws_dbg_label_p(Ins) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case (al_car(Ins) =:= 0) of
                true ->
                    case al_pairp(al_cdr(Ins)) of
                        true ->
                            case is_list(al_car(al_cdr(Ins))) of
                                true ->
                                    xa_dw_prefix_p(al_car(al_cdr(Ins)), "xdbg_");
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when function IR `insts` carries `-g` statement labels (the marker label right after its entry label, which
%% may follow an entry align16/align32).
xa_dws_ir_marked_p(Insts) ->
    case ((is_list(Insts) andalso Insts =/= []) andalso
        al_pairp(al_car(Insts)) andalso
        ((al_car(Insts) =:= [51]) orelse (al_car(Insts) =:= [191]))) of
        true -> xa_dws_ir_marked_p(al_cdr(Insts));
        false ->
            case (is_list(Insts) andalso Insts =/= []) of
                true ->
                    case al_pairp(al_cdr(Insts)) of
                        true ->
                            xa_dws_dbg_label_p(al_car(al_cdr(Insts)));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% True when the first non-`xdbg_*` item in `xs` is label `(0 lbl)`.
xa_dws_next_is_lbl_p(Xs, Lbl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_dws_dbg_label_p(al_car(Xs))) of
            true -> xa_dws_next_is_lbl_p(al_cdr(Xs), Lbl);
            false -> (al_pairp(al_car(Xs)) andalso
                (al_car(al_car(Xs)) =:= 0) andalso
                al_pairp(al_cdr(al_car(Xs))) andalso
                (al_car(al_cdr(al_car(Xs))) =:= Lbl))
        end
    end.

%% True when `ins` is a fallthrough jump `(7|8 L)` targeting the immediately following label `(0 L)`,
%% which `xa-peephole` / `xa-peephole-o2` elides so `-g` labels must anchor to the post-label instruction instead.
xa_dws_fall_jmp_p(Ins, Rest) ->
    case (is_list(Ins) andalso Ins =/= []) of
        true ->
            case ((al_car(Ins) =:= 7) orelse (al_car(Ins) =:= 8)) of
                true ->
                    case al_pairp(al_cdr(Ins)) of
                        true ->
                            xa_dws_next_is_lbl_p(Rest, al_car(al_cdr(Ins)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Remove the statement labels of `xs`: `(stripped . anchors)`, anchors mapping instruction content to the
%% `(object . labels)` entries (program order) of the instructions they preceded.
xa_dws_split(Xs, Pend, Acc, M) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Acc), M);
        false -> case al_truthy(xa_dws_dbg_label_p(al_car(Xs))) of
            true -> xa_dws_split(al_cdr(Xs), al_cons(al_car(Xs), Pend), Acc, M);
            false -> case ((Pend =:= nil orelse Pend =:= []) orelse
                (not al_pairp(al_car(Xs))) orelse
                (al_car(al_car(Xs)) =:= 0) orelse
                al_truthy(xa_dws_fall_jmp_p(al_car(Xs), al_cdr(Xs)))) of
                true -> xa_dws_split(al_cdr(Xs), Pend, al_cons(al_car(Xs), Acc), M);
                false -> Ins = al_car(Xs),
                xa_dws_split(
                    al_cdr(Xs),
                    nil,
                    al_cons(Ins, Acc),
                    al_put(M, Ins, (maps:get(Ins, M, nil) ++ [al_cons(Ins, lists:reverse(Pend))]))
                )
            end
        end
    end.

%% Put the anchored labels of `m` back before their instruction objects in the peephole output `xs`.
xa_dws_merge(Xs, M, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Xs),
            case ((not (is_list(Ins) andalso Ins =/= [])) orelse (al_car(Ins) =:= 0)) of
                true -> xa_dws_merge(al_cdr(Xs), M, al_cons(Ins, Acc));
                false ->
                    Hit = xa_dws_take_eq(maps:get(Ins, M, nil), Ins, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> xa_dws_merge(al_cdr(Xs), M, al_cons(Ins, Acc));
                        false ->
                            xa_dws_merge(
                                al_cdr(Xs),
                                al_put(M, Ins, al_cdr(Hit)),
                                al_cons(Ins, xa_rev_prepend(al_car(Hit), Acc))
                            )
                    end
            end
    end.

%% Split leading `(51)`/`(191)` alignment ops off `insts`, returning `(rev-lead . rest)`.
xa_dws_split_align_prefix(Insts, Acc) ->
    case ((is_list(Insts) andalso Insts =/= []) andalso
        al_pairp(al_car(Insts)) andalso
        ((al_car(Insts) =:= [51]) orelse (al_car(Insts) =:= [191]))) of
        true -> xa_dws_split_align_prefix(al_cdr(Insts), al_cons(al_car(Insts), Acc));
        false -> al_cons(Acc, Insts)
    end.

%% The `-O2` (`o2` true) or `-O1` production peephole of marked IR `insts`, statement labels kept in place.
xa_dws_peep(Insts, O2) ->
    Ap = xa_dws_split_align_prefix(Insts, nil),
    Lead = al_car(Ap),
    Body = al_cdr(Ap),
    Sp = xa_dws_split(al_cdr(al_cdr(Body)), nil, nil, #{}),
    Plain = al_cons(al_car(Body), al_car(Sp)),
    Res = case al_truthy(O2) of
        true -> xa_peephole_o2(Plain);
        false -> xa_peephole(Plain)
    end,
    Out = case (is_list(Res) andalso Res =/= []) of
        true -> [al_car(Res) | al_cons(al_car(al_cdr(Body)), xa_dws_merge(al_cdr(Res), al_cdr(Sp), nil))];
        false -> Res
    end,
    xa_rev_prepend(Lead, Out).

%% Checkpoint at the end of an AArch64 block's separately lowered instructions: the first instruction fused into the
%% terminator when present, else the terminator's own position.
xa_dws_a64_ckpt_end(Insts, N, Term, St) ->
    D = xa_cmod_xcmdbg(al_nth(2, St)),
    case (not (is_tuple(D) andalso element(1, D) =:= al_vec)) of
        true -> St;
        false ->
            InB = (N < xa_air_v_ninsts(Insts)),
            Ins = case al_truthy(InB) of
                true -> xa_air_v_inst_at(Insts, N);
                false -> nil
            end,
            Src = case (al_truthy(InB) andalso (not al_null(xa_air_inst_src(Ins)))) of
                true -> xa_air_inst_src(Ins);
                false -> case ((not (Term =:= nil orelse Term =:= [])) andalso (not al_null(xa_air_term_src(Term)))) of
                    true -> xa_air_term_src(Term);
                    false -> nil
                end
            end,
            Dns = case al_truthy(InB) of
                true -> xa_dws_dst_names(xa_air_inst_dsts(Ins), nil);
                false -> nil
            end,
            case ((Src =:= nil orelse Src =:= []) andalso (Dns =:= nil orelse Dns =:= [])) of
                true -> St;
                false ->
                    [
                        al_nth(0, St),
                        al_nth(1, St),
                        xa_cmod_upd(
                            al_nth(2, St),
                            ':dbg',
                            xa_dws_dbg_with_ckpts(D, al_cons([al_nth(0, St), al_nth(1, St), Src, Dns], al_at(D, 2)))
                        )
                    ]
            end
    end.

%% Store the freshly lowered AArch64 instruction -> position map `dm` in slot 2 of `cmod`'s `:dbg` vector so the
%% post-peephole pass can attach `xdbg_*` labels without changing `xa-be-a64-emit-fn-body-ex`'s return shape.
xa_dws_a64_save_map(Cmod, Dm) ->
    D = xa_cmod_xcmdbg(Cmod),
    case (not (is_tuple(D) andalso element(1, D) =:= al_vec)) of
        true -> Cmod;
        false -> xa_cmod_upd(Cmod, ':dbg', xa_dws_dbg_with_ckpts(D, Dm))
    end.

%% True for an AArch64 IR entry that is a label, alignment directive or inline data word rather than an instruction.
xa_dws_a64_non_ins_p(Ins) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                Op = al_car(Ins),
                ((Op =:= lbl) orelse
                    (Op =:= align8) orelse
                    (Op =:= align16) orelse
                    (Op =:= align32) orelse
                    (Op =:= zeros) orelse
                    (Op =:= u64) orelse
                    (Op =:= 'u64-lbl') orelse
                    (Op =:= bytes) orelse
                    (Op =:= 'air-mark'))
            end
    end.

%% Parse `xdbg_<fn>_<k>_<src>` or `xdbg_<fn>_<k>_<src>_i<id>`: `#(k src inl-id)`, or nil for any other label.
xa_dws_parse_label(L) ->
    case ((not (is_list(L) andalso al_truthy(xa_dw_prefix_p(L, "xdbg_")))) orelse
        al_truthy(xa_dw_prefix_p(L, "xdbg_vs_"))) of
        true -> nil;
        false ->
            U2 = xa_dws_last_us(L, al_wrap((al_len(L) - 1))),
            HasI = ((U2 > 5) andalso (al_wrap((U2 + 2)) < al_len(L)) andalso (al_at(L, al_wrap((U2 + 1))) =:= 105)),
            InlId = case al_truthy(HasI) of
                true -> xa_dw_digits(L, al_wrap((U2 + 2)));
                false -> 0
            end,
            EndS = case al_truthy(HasI) of
                true -> U2;
                false -> al_len(L)
            end,
            Us = case al_truthy(HasI) of
                true -> xa_dws_last_us(L, al_wrap((U2 - 1)));
                false -> U2
            end,
            Uk = case (Us > 0) of
                true -> xa_dws_last_us(L, al_wrap((Us - 1)));
                false -> -1
            end,
            case ((InlId =:= nil orelse InlId =:= []) orelse (Uk < 5)) of
                true -> nil;
                false ->
                    K = xa_dw_digits(al_sub(L, al_wrap((Uk + 1)), Us), 0),
                    Src = xa_dw_digits(al_sub(L, al_wrap((Us + 1)), EndS), 0),
                    case ((K =:= nil orelse K =:= []) orelse (Src =:= nil orelse Src =:= [])) of
                        true -> nil;
                        false -> al_vec([K, Src, InlId])
                    end
            end
    end.

%% Parse `xdbg_vs_<fn>_<idx>`: `(fn . idx)`, or nil for any other label.
xa_dws_parse_vs_label(L) ->
    case (not (is_list(L) andalso al_truthy(xa_dw_prefix_p(L, "xdbg_vs_")))) of
        true -> nil;
        false ->
            U = xa_dws_last_us(L, al_wrap((al_len(L) - 1))),
            case (U =< 8) of
                true -> nil;
                false ->
                    Idx = xa_dw_digits(L, al_wrap((U + 1))),
                    case (Idx =:= nil orelse Idx =:= []) of
                        true -> nil;
                        false -> al_cons(al_sub(L, 8, U), Idx)
                    end
            end
    end.

%% Index of the last `_` at or before `i`, or -1.
xa_dws_last_us(S, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= 95) of
            true -> I;
            false -> xa_dws_last_us(S, al_wrap((I - 1)))
        end
    end.

%% Address -> `#(k src inl-id)` map of the `xdbg_*` statement labels of `lbls` in `[lo, hi)`; at one address the
%% label with the larger k (the later one, which the following bytes belong to) wins.
xa_dws_label_map(Lbls, Tbl, Lo, Hi, M) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> M;
        false ->
            L = al_car(Lbls),
            Ks = xa_dws_parse_label(L),
            A = case (Ks =:= nil orelse Ks =:= []) of
                true -> nil;
                false -> xa_dw_lbl_addr(maps:get(L, Tbl, nil))
            end,
            Old = case is_number(A) of
                true -> maps:get(A, M, nil);
                false -> nil
            end,
            xa_dws_label_map(
                al_cdr(Lbls),
                Tbl,
                Lo,
                Hi,
                case (is_number(A) andalso
                    (A >= Lo) andalso
                    (A < Hi) andalso
                    ((Old =:= nil orelse Old =:= []) orelse (al_at(Ks, 0) > al_at(Old, 0)))) of
                    true -> al_put(M, A, Ks);
                    false -> M
                end
            )
    end.

%% Ascending `(addr . src)` statement rows from the final label table `tbl`, code range `[lo, hi)`.
xa_dws_label_rows(Tbl, Lo, Hi) ->
    M = xa_dws_label_map(maps:keys(Tbl), Tbl, Lo, Hi, #{}),
    xa_dws_rows_of(xa_dwc_isort(maps:keys(M)), M, nil).

%% `(addr . src)` of the ascending addresses `as` from the address -> `#(k src inl-id)` map `m`.
xa_dws_rows_of(As, M, Acc) ->
    case (As =:= nil orelse As =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dws_rows_of(
                al_cdr(As),
                M,
                al_cons(al_cons(al_car(As), al_at(maps:get(al_car(As), M, nil), 1)), Acc)
            )
    end.

%% Collect `fn-lbl -> (idx -> addr)` map from `xdbg_vs_<fn>_<idx>` labels in `tbl` within `[lo, hi)`.
xa_dws_var_starts(Lbls, Tbl, Lo, Hi, M) ->
    case (Lbls =:= nil orelse Lbls =:= []) of
        true -> M;
        false ->
            L = al_car(Lbls),
            Vs = xa_dws_parse_vs_label(L),
            A = case (Vs =:= nil orelse Vs =:= []) of
                true -> nil;
                false -> xa_dw_lbl_addr(maps:get(L, Tbl, nil))
            end,
            case (is_number(A) andalso (A >= Lo) andalso (A < Hi)) of
                true ->
                    Fn = al_car(Vs),
                    Sub = maps:get(Fn, M, nil),
                    Sub1 = al_put(case is_map(Sub) of
    true -> Sub;
    false -> #{}
end, al_cdr(Vs), A),
                    xa_dws_var_starts(al_cdr(Lbls), Tbl, Lo, Hi, al_put(M, Fn, Sub1));
                false -> xa_dws_var_starts(al_cdr(Lbls), Tbl, Lo, Hi, M)
            end
    end.

%% Build per-function inline span trees from `tbl` and `id->chain` (`inl-map`): returns `fn-start-addr -> tree-list`.
%% Each tree node is `#(callee call-file call-line low-pc high-pc children)`.
xa_dws_inline_spans(Tbl, InlMap, Ufs, Lo, Hi) ->
    case ((InlMap =:= nil orelse InlMap =:= []) orelse (al_len(InlMap) =:= 0)) of
        true -> #{};
        false ->
            M = xa_dws_label_map(maps:keys(Tbl), Tbl, Lo, Hi, #{}),
            As = xa_dwc_isort(maps:keys(M)),
            xa_dws_inl_fns(Ufs, As, M, InlMap, #{})
    end.

%% Build inline span trees for each user function record `fs`, advancing through ascending label addresses `as`.
xa_dws_inl_fns(Fs, As, M, InlMap, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> Acc;
        false ->
            F = al_car(Fs),
            Flo = al_at(F, 0),
            Fhi = al_at(F, 1),
            As1 = xa_dws_skip_below(As, Flo),
            Segs = xa_dws_fn_inl_segs(As1, Fhi, M, InlMap, nil),
            Tree = xa_dws_inl_build_level(Segs, 0, nil),
            xa_dws_inl_fns(
                al_cdr(Fs),
                As1,
                M,
                InlMap,
                case (Tree =:= nil orelse Tree =:= []) of
                    true -> Acc;
                    false -> al_put(Acc, Flo, Tree)
                end
            )
    end.

%% Skip addresses strictly below `lo`.
xa_dws_skip_below(As, Lo) ->
    case ((is_list(As) andalso As =/= []) andalso (al_car(As) < Lo)) of
        true -> xa_dws_skip_below(al_cdr(As), Lo);
        false -> As
    end.

%% Collect `(seg-lo seg-hi chain)` segments inside one function `[flo, fhi)` from ascending label addresses `as`.
xa_dws_fn_inl_segs(As, Fhi, M, InlMap, Acc) ->
    case ((As =:= nil orelse As =:= []) orelse (al_car(As) >= Fhi)) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(As),
            Nxt = case (al_pairp(al_cdr(As)) andalso (al_car(al_cdr(As)) < Fhi)) of
                true -> al_car(al_cdr(As));
                false -> Fhi
            end,
            Id = al_at(maps:get(A, M, nil), 2),
            Ch = case (Id > 0) of
                true -> maps:get(Id, InlMap, nil);
                false -> nil
            end,
            xa_dws_fn_inl_segs(
                al_cdr(As),
                Fhi,
                M,
                InlMap,
                case (A < Nxt) of
                    true -> al_cons(al_vec([A, Nxt, Ch]), Acc);
                    false -> Acc
                end
            )
    end.

%% Build nested inline children at `depth` (capped at depth 8 so nesting always terminates cleanly).
xa_dws_inl_build_kids(Gsegs, Depth) ->
    case (Depth >= 8) of
        true -> nil;
        false -> xa_dws_inl_build_level(Gsegs, Depth, nil)
    end.

%% Group contiguous segments at inline depth `depth` into `#(callee call-file call-line lo hi children)` nodes.
xa_dws_inl_build_level(Segs, Depth, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Segs),
            Ch = al_at(S, 2),
            Frame = xa_dws_nth_or_nil(Ch, Depth),
            case (Frame =:= nil orelse Frame =:= []) of
                true -> xa_dws_inl_build_level(al_cdr(Segs), Depth, Acc);
                false ->
                    Grp = xa_dws_take_same_frame(Segs, Depth, Frame, nil),
                    Gsegs = al_car(Grp),
                    Rest = al_cdr(Grp),
                    Glo = al_at(al_car(Gsegs), 0),
                    Ghi = al_at(xa_dw_last(Gsegs), 1),
                    Kids = xa_dws_inl_build_kids(Gsegs, al_wrap((Depth + 1))),
                    Cpos = al_nth(1, Frame),
                    xa_dws_inl_build_level(
                        Rest,
                        Depth,
                        case (Glo < Ghi) of
                            true -> al_cons(al_vec([al_car(Frame), xa_dws_src_file(Cpos), xa_dws_src_line(Cpos), Glo, Ghi, Kids]), Acc);
                            false -> Acc
                        end
                    )
            end
    end.

%% Element `n` of list `xs`, or nil if out of range.
xa_dws_nth_or_nil(Xs, N) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (N =:= 0) of
            true -> al_car(Xs);
            false -> xa_dws_nth_or_nil(al_cdr(Xs), al_wrap((N - 1)))
        end
    end.

%% Take leading contiguous segments in `segs` whose frame at `depth` equals `frame`: `(taken . remaining)`.
xa_dws_take_same_frame(Segs, Depth, Frame, Acc) ->
    case (Segs =:= nil orelse Segs =:= []) of
        true -> [lists:reverse(Acc)];
        false ->
            S = al_car(Segs),
            case ((xa_dws_nth_or_nil(al_at(S, 2), Depth) =:= Frame) andalso
                ((Acc =:= nil orelse Acc =:= []) orelse (al_at(al_car(Acc), 1) =:= al_at(S, 0)))) of
                true -> xa_dws_take_same_frame(al_cdr(Segs), Depth, Frame, al_cons(S, Acc));
                false -> al_cons(lists:reverse(Acc), Segs)
            end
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

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

