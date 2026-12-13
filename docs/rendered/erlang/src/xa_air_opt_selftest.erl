% [Alien pure view (erlang) | 129 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_air_opt_st_find_fn/2, xa_air_opt_st_find_fn_loop/2, xa_air_opt_st_count_op_insts/5, xa_air_opt_st_count_op/2, xa_air_opt_st_is_callee_ins_p/2, xa_air_opt_st_is_callee_term_p/2, xa_air_opt_st_count_callee_insts/5, xa_air_opt_st_count_callee_blks/5, xa_air_opt_st_count_callee/2, xa_air_opt_st_count_op_blks/5, xa_air_opt_st_find_inst_op_loop/4, xa_air_opt_st_find_inst/2, xa_air_opt_st_find_inst_blks/4, xa_air_opt_st_count_attr_insts/7, xa_air_opt_st_count_attr/4, xa_air_opt_st_count_attr_blks/7, xa_air_opt_st_has_const_i_p/2, xa_air_opt_st_has_const_blks/4, xa_air_opt_st_has_const_insts/4, xa_air_opt_st_all_heq_true_p/3, xa_air_opt_st_jump_target/2, xa_air_opt_st_jt_bigint_p/0, xa_air_opt_st_jt_fix_word_p/0, xa_air_opt_st_jt_narrow_p/0, xa_air_opt_st_wide_blks/3, xa_air_opt_st_jt_dom/6, xa_air_opt_st_jt_wide_join_p/0, xa_air_opt_st_jt_merge_use_p/0, xa_air_opt_st_refold_e2e_p/0, xa_air_opt_st_src_folds_p/3, xa_air_opt_st_cascade_lets/3, xa_air_opt_st_repeat_str/3, xa_air_opt_st_cascade_src/1, xa_air_opt_st_refold_cascade_p/0, xa_air_opt_st_facts_dead_edge_p/0, xa_air_opt_st_refold_repeat_p/0, xa_air_opt_st_jt_entry_other_p/0, xa_air_opt_st_check/2, xa_air_opt_st_chain_blks/3, xa_air_opt_st_long_chain_p/0, xa_air_opt_st_call_specialization_p/0, xa_air_opt_st_dce_vector_p/0, xa_air_opt_st_shortcuts_p/1, xa_air_opt_st_op_shortcuts_p/0, xa_air_opt_st_gvn_precomputed_complement_p/0, xa_air_opt_st_fd_chain_p/0, xa_air_opt_selftest/0, xa_air_opt_st_w8_opt_p/0, xa_air_opt_st_w8_fd_gates_p/0, xa_air_opt_st_w8_fd_joins_kept_p/2, xa_air_opt_st_collect_fails/2, xa_air_opt_st_lp_gcb_src/2, xa_air_opt_st_lp_lenof_src/0, xa_air_opt_st_blk_named_like/2, xa_air_opt_st_blk_like_loop/4, xa_air_opt_st_lp_lenof_disp_p/1, xa_air_opt_st_param_lenof_ok_p/1, xa_air_opt_st_param_lenof_blks/4, xa_air_opt_st_param_lenof_ps/2, xa_air_opt_st_dangling_lenof_p/2, xa_air_opt_st_loop_rp8c3_checks/0, xa_air_opt_sb_batch_fn/1, xa_air_opt_r496_selftest/0]).

%% Self-test helper looking up an optimized function record by name in an AIR module.
xa_air_opt_st_find_fn(Mod, Fname) ->
    xa_air_opt_st_find_fn_loop(xa_air_mod_funcs(Mod), Fname).

%% Tail-recursive function-list search backing xa-air-opt-st-find-fn.
xa_air_opt_st_find_fn_loop(Fns, Fname) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> nil;
        false -> case (xa_air_fn_name(al_car(Fns)) =:= Fname) of
            true -> al_car(Fns);
            false -> xa_air_opt_st_find_fn_loop(al_cdr(Fns), Fname)
        end
    end.

%% Self-test helper counting instructions with a given opcode within a single block.
xa_air_opt_st_count_op_insts(Insts, I, N, Opname, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ok = (al_str(xa_air_inst_op(al_at(Insts, I))) =:= Opname),
            xa_air_opt_st_count_op_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Opname,
                case al_truthy(Ok) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Self-test helper counting total occurrences of an opcode across an AIR function.
xa_air_opt_st_count_op(Fn, Opname) ->
    xa_air_opt_st_count_op_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Opname, 0).

%% Self-test helper: true when an instruction is a direct `call`/`call.u` to a specific symbolic callee.
xa_air_opt_st_is_callee_ins_p(Ins, Callee) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    (((Op =:= "call") orelse (Op =:= "call.u")) andalso
        (is_list(Args) andalso Args =/= []) andalso
        (xa_air_v_op_tag(al_car(Args)) =:= 'imm-sym') andalso
        (al_str(xa_air_v_op_arg1(al_car(Args))) =:= Callee)).

%% Self-test helper: true when a terminator is a `tailcall`/`tailcall.u` to a specific symbolic callee.
xa_air_opt_st_is_callee_term_p(Term, Callee) ->
    case (Term =:= nil orelse Term =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_term_op(Term)),
            Targs = xa_air_term_args(Term),
            (((Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso
                (is_list(Targs) andalso Targs =/= []) andalso
                (xa_air_v_op_tag(al_car(Targs)) =:= 'imm-sym') andalso
                (al_str(xa_air_v_op_arg1(al_car(Targs))) =:= Callee))
    end.

%% Self-test helper counting `(call|tailcall ... (sym <callee>) ...)` sites across one function.
xa_air_opt_st_count_callee_insts(Insts, I, N, Callee, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            xa_air_opt_st_count_callee_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Callee,
                case al_truthy(xa_air_opt_st_is_callee_ins_p(al_at(Insts, I), Callee)) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Tail-recursive block loop backing xa-air-opt-st-count-callee.
xa_air_opt_st_count_callee_blks(Blocks, B, Nb, Callee, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Blk = al_at(Blocks, B),
            Insts = xa_air_blk_insts(Blk),
            Term = xa_air_blk_term(Blk),
            Ic = xa_air_opt_st_count_callee_insts(Insts, 0, al_len(Insts), Callee, Acc),
            Tc = case al_truthy(xa_air_opt_st_is_callee_term_p(Term, Callee)) of
                true -> al_wrap((Ic + 1));
                false -> Ic
            end,
            xa_air_opt_st_count_callee_blks(Blocks, al_wrap((B + 1)), Nb, Callee, Tc)
    end.

%% Self-test helper counting `(call (sym <callee>) ...)` or tail `(tailcall (sym <callee>) ...)` sites across one function.
xa_air_opt_st_count_callee(Fn, Callee) ->
    xa_air_opt_st_count_callee_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Callee, 0).

%% Tail-recursive block loop backing xa-air-opt-st-count-op.
xa_air_opt_st_count_op_blks(Blocks, B, Nb, Opname, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_st_count_op_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Opname,
                xa_air_opt_st_count_op_insts(Insts, 0, al_len(Insts), Opname, Acc)
            )
    end.

%% Self-test helper returning the first instruction matching an opcode name in a block.
xa_air_opt_st_find_inst_op_loop(Insts, I, N, Opname) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            case (al_str(xa_air_inst_op(Ins)) =:= Opname) of
                true -> Ins;
                false -> xa_air_opt_st_find_inst_op_loop(Insts, al_wrap((I + 1)), N, Opname)
            end
    end.

%% Self-test helper returning the first instruction matching an opcode across a function.
xa_air_opt_st_find_inst(Fn, Opname) ->
    xa_air_opt_st_find_inst_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Opname).

%% Tail-recursive block loop backing xa-air-opt-st-find-inst.
xa_air_opt_st_find_inst_blks(Blocks, B, Nb, Opname) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            R = xa_air_opt_st_find_inst_op_loop(Insts, 0, al_len(Insts), Opname),
            case (not (R =:= nil orelse R =:= [])) of
                true -> R;
                false -> xa_air_opt_st_find_inst_blks(Blocks, al_wrap((B + 1)), Nb, Opname)
            end
    end.

%% Self-test helper counting instructions in a block matching an opcode and (key . val) attribute.
xa_air_opt_st_count_attr_insts(Insts, I, N, Opname, Key, Val, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Insts, I),
            Ah = xa_air_v_get_attr(xa_air_inst_attrs(Ins), Key),
            Ok = ((al_str(xa_air_inst_op(Ins)) =:= Opname) andalso
                (not (Ah =:= nil orelse Ah =:= [])) andalso
                (al_cdr(Ah) =:= Val)),
            xa_air_opt_st_count_attr_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Opname,
                Key,
                Val,
                case al_truthy(Ok) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Self-test helper counting instructions in a function matching an opcode and attribute value (e.g., tag0, alloc-batch-*).
xa_air_opt_st_count_attr(Fn, Opname, Key, Val) ->
    xa_air_opt_st_count_attr_blks(
        xa_air_fn_blocks(Fn),
        0,
        al_len(xa_air_fn_blocks(Fn)),
        Opname,
        Key,
        Val,
        0
    ).

%% Tail-recursive block loop backing xa-air-opt-st-count-attr.
xa_air_opt_st_count_attr_blks(Blocks, B, Nb, Opname, Key, Val, Acc) ->
    case (B >= Nb) of
        true -> Acc;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            xa_air_opt_st_count_attr_blks(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Opname,
                Key,
                Val,
                xa_air_opt_st_count_attr_insts(Insts, 0, al_len(Insts), Opname, Key, Val, Acc)
            )
    end.

%% Self-test predicate checking whether a function contains an (h.const (i val)) matching a target integer.
xa_air_opt_st_has_const_i_p(Fn, Val) ->
    xa_air_opt_st_has_const_blks(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Val).

%% Tail-recursive block loop backing xa-air-opt-st-has-const-i-p.
xa_air_opt_st_has_const_blks(Blocks, B, Nb, Val) ->
    case (B >= Nb) of
        true -> nil;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            case al_truthy(xa_air_opt_st_has_const_insts(Insts, 0, al_len(Insts), Val)) of
                true -> true;
                false -> xa_air_opt_st_has_const_blks(Blocks, al_wrap((B + 1)), Nb, Val)
            end
    end.

%% Tail-recursive instruction scan checking for (h.const (i val)) inside a single block.
xa_air_opt_st_has_const_insts(Insts, I, N, Val) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            case ((al_str(xa_air_inst_op(Ins)) =:= "h.const") andalso
                al_pairp(xa_air_inst_args(Ins)) andalso
                (xa_air_v_op_tag(al_car(xa_air_inst_args(Ins))) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_car(xa_air_inst_args(Ins))) == Val)) of
                true -> true;
                false -> xa_air_opt_st_has_const_insts(Insts, al_wrap((I + 1)), N, Val)
            end
    end.

%% Self-test predicate verifying that every h.eq instruction in a block folded to (h.eq nil nil).
xa_air_opt_st_all_heq_true_p(Insts, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            case (al_str(xa_air_inst_op(Ins)) =:= "h.eq") of
                true ->
                    case (xa_air_inst_args(Ins) =:= [['imm-nil'], ['imm-nil']]) of
                        true -> xa_air_opt_st_all_heq_true_p(Insts, al_wrap((I + 1)), N);
                        false -> nil
                    end;
                false -> xa_air_opt_st_all_heq_true_p(Insts, al_wrap((I + 1)), N)
            end
    end.

%% Self-test helper returning the target block name of a named block's `jump` terminator, or nil.
xa_air_opt_st_jump_target(Fn, Bname) ->
    B = maps:get(Bname, xa_air_fn_blkidx(Fn), nil),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(al_at(xa_air_fn_blocks(Fn), B)),
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "jump") andalso
                (xa_air_v_op_tag(al_car(xa_air_term_args(Term))) =:= 'blk-ref')) of
                true -> xa_air_v_op_arg1(al_car(xa_air_term_args(Term)));
                false -> nil
            end
    end.

%% Checks that a threaded false edge reaches its final target after the second AIR-H pass prunes the empty intermediary.
% local
xa_air_opt_st_false_edge_bypassed_p(Fn, From, Bypassed, Target) ->
    case (Fn =:= nil orelse Fn =:= []) of
        true -> nil;
        false ->
            Idx = xa_air_fn_blkidx(Fn),
            B = maps:get(From, Idx, nil),
            case (not (B =:= nil orelse B =:= [])) of
                true ->
                    case (not maps:is_key(Bypassed, Idx)) of
                        true ->
                            begin
                                Term = xa_air_blk_term(al_at(xa_air_fn_blocks(Fn), B)),
                                case (xa_air_term_op(Term) =:= "br") of
                                    true ->
                                        begin
                                            Edge = al_nth(2, xa_air_term_args(Term)),
                                            ((xa_air_v_op_tag(Edge) =:= 'blk-ref') andalso (xa_air_v_op_arg1(Edge) =:= Target))
                                        end;
                                    false -> nil
                                end
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Self-test: tagged constants beyond +-2^57 only prove tag 0, raw words beyond the fixnum range give nothing, and
%% tag extraction and masking stay BigInt-safe.
xa_air_opt_st_jt_bigint_p() ->
    ((xa_air_opt_jt_imm_info(['imm-i', 144115188075855872], nil) =:= al_cons(true, 0)) andalso
        (xa_air_opt_jt_imm_info(['imm-i', -144115188075855872], nil) =:= al_cons(b, -1152921504606846976)) andalso
        al_null(xa_air_opt_jt_imm_info(['imm-i', 1152921504606846976], true)) andalso
        (xa_air_opt_jt_low3(-9223372036854775807) =:= 1) andalso
        (xa_air_opt_jt_and_info(al_cons(b, 9223372036854775807), al_cons(b, 7)) =:= al_cons(b, 7)) andalso
        al_null(xa_air_opt_jt_and_info(al_cons(b, 9223372036854775807), al_cons(b, 12)))).

%% Self-test: `l.fix.word` clears the low three bits of an exact word and proves tag 0 otherwise.
xa_air_opt_st_jt_fix_word_p() ->
    Cst = al_cons(#{}, #{}),
    ((xa_air_opt_jt_eval_op("l.fix.word", [['imm-i', 7]], nil, Cst, "val", nil) =:= al_cons(b, 0)) andalso
        (xa_air_opt_jt_eval_op("l.fix.word", [['imm-i', 13]], nil, Cst, "val", nil) =:= al_cons(b, 8)) andalso
        (xa_air_opt_jt_eval_op("l.fix.word", [[var, "w"]], [["w" | al_cons(true, 5)]], Cst, "val", "i64") =:= al_cons(true, 0))).

%% Self-test: raw arithmetic and ordered comparisons fold only at i64, never at a narrower wrapping width.
xa_air_opt_st_jt_narrow_p() ->
    Cst = al_cons(#{}, #{}),
    Big = [['imm-i', 2147483647], ['imm-i', 1]],
    Cmp = [['imm-i', 2147483648], ['imm-i', 0]],
    (al_null(xa_air_opt_jt_eval_op("l.add", Big, nil, Cst, "i32", "i32")) andalso
        (xa_air_opt_jt_eval_op("l.add", Big, nil, Cst, "i64", "i64") =:= al_cons(b, 2147483648)) andalso
        al_null(xa_air_opt_jt_eval_op("l.lt", Cmp, nil, Cst, "b1", "i32")) andalso
        (xa_air_opt_jt_eval_op("l.lt", Cmp, nil, Cst, "b1", "i64") =:= al_cons(b, 0)) andalso
        al_null(xa_air_opt_jt_eval_op("l.eq", Cmp, nil, Cst, "b1", "i8"))).

%% Builds the test-chain blocks of the wide-join self-test: block t<i> compares x with i and on a match jumps to the
%% join with y, else falls through to t<i+1>; the last block passes nil, the only edge the join's null test decides.
% -spec xa_air_opt_st_wide_blks(integer(), integer(), any()) -> any().
xa_air_opt_st_wide_blks(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            Si = al_str(I),
            Line = case (I =:= N) of
                true -> ("    (block t" ++ Si ++ " ()\n      (= (nv val) (h.const nil))\n      (jump (j nv)))\n");
                false -> ("    (block t" ++ Si ++ " ()\n      (= (k" ++ Si ++ " val) (h.const (i " ++ Si ++ ")))\n      (= (c" ++ Si ++ " b1) (h.eq x k" ++ Si ++ "))\n      (br c" ++ Si ++ " (j y) t" ++ al_str(al_wrap((I + 1))) ++ "))\n")
            end,
            xa_air_opt_st_wide_blks(al_wrap((I + 1)), N, (Acc ++ Line))
    end.

%% Self-test helper running the jump-threading dominance check for bypassing join `bn` toward `sn` (other successor
%% `on`, names used in block `un`) over a parsed function's own CFG; returns (ok . fuel-left).
% -spec xa_air_opt_st_jt_dom(any(), any(), any(), any(), any(), integer()) -> any().
xa_air_opt_st_jt_dom(Fn, Bn, On, Sn, Un, Fuel) ->
    Blocks = xa_air_fn_blocks(Fn),
    Blkidx = xa_air_fn_blkidx(Fn),
    Rr = xa_air_opt_blks_rpo_opt(Blocks, Blkidx, nil),
    Pm = xa_air_opt_gvn_preds_opt(al_car(Rr), Blocks, Blkidx, #{}, true),
    Idom = xa_air_opt_jt_idom(al_car(Rr), Pm, al_cdr(Rr), #{}, 6),
    al_cons(case (not (Idom =:= nil orelse Idom =:= [])) of
    true ->
        xa_air_opt_jt_dom_ok_p(
            maps:get(Bn, Blkidx, nil),
            maps:get(On, Blkidx, nil),
            maps:get(Sn, Blkidx, nil),
            [maps:get(Un, Blkidx, nil)],
            al_cons(Idom, Pm)
        );
    false -> nil
end, Fuel).

%% Self-test: a join fed by a 600-deep test chain threads its decided nil edge (the unused entry test only makes the
%% function big enough for GVN), and the dominance check behind that bypass walks only the other successor's own region
%% (no fuel spent) instead of the whole dominator chain.
xa_air_opt_st_jt_wide_join_p() ->
    N = 600,
    Src = ("(air-module jt_wide\n  (func w ((x val) (y val)) -> (val)\n    (attrs (effects trap))\n" ++ "    (block entry ((x val) (y val))\n      (= (q b1) (h.is (kind fix) x))\n      (jump t0))\n" ++ xa_air_opt_st_wide_blks(0, N, "") ++ "    (block j ((v val))\n      (= (z b1) (h.null? v))\n      (br z none some))\n" ++ "    (block none ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n" ++ "    (block some () (ret v))))\n"),
    Pr = xa_air_parse_str(Src),
    Fn0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Pr), "w")
    end,
    Dr = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_jt_dom(Fn0, "j", "some", "none", "some", 100)
    end,
    Or1 = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_h_mod(al_cdr(Pr))
    end,
    Fn = case al_truthy(xa_air_err_p(Or1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Or1), "w")
    end,
    case (is_list(Dr) andalso Dr =/= []) of
        true ->
            case (al_car(Dr) =:= true) of
                true ->
                    case (al_cdr(Dr) =:= 100) of
                        true ->
                            xa_air_opt_st_false_edge_bypassed_p(
                                Fn,
                                ("t" ++ al_str(al_wrap((N - 1)))),
                                ("t" ++ al_str(N)),
                                "none"
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Self-test: a decided edge is not threaded past a join whose parameter is used where the other successor's path
%% merges with the taken one, and a use behind a diamond inside the other successor's region still threads.
xa_air_opt_st_jt_merge_use_p() ->
    Src = ("(air-module jt_merge\n" ++ "  (func m ((x val) (y val)) -> (val)\n" ++ "    (attrs (effects read trap))\n" ++ "    (block entry ((x val) (y val))\n" ++ "      (= (c0 b1) (h.is (kind pair) x))\n" ++ "      (br c0 isp notp))\n" ++ "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n" ++ "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n" ++ "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n" ++ "    (block empty () (= (e0 val) (h.const (i 1))) (jump (tail e0)))\n" ++ "    (block full () (= (e1 val) (h.const (i 2))) (jump (tail e1)))\n" ++ "    (block tail ((k val)) (ret v)))\n" ++ "  (func d ((x val) (y val)) -> (val)\n" ++ "    (attrs (effects read trap))\n" ++ "    (block entry ((x val) (y val))\n" ++ "      (= (c0 b1) (h.is (kind pair) x))\n" ++ "      (br c0 isp notp))\n" ++ "    (block isp ()\n      (= (hd val) (h.car x))\n      (jump (join hd)))\n" ++ "    (block notp ()\n      (= (nv val) (h.const nil))\n      (jump (join nv)))\n" ++ "    (block join ((v val))\n      (= (z b1) (h.null? v))\n      (br z empty full))\n" ++ "    (block empty ()\n      (= (e val) (h.const (i 0)))\n      (ret e))\n" ++ "    (block full ()\n      (= (c1 b1) (h.is (kind fix) y))\n      (br c1 fa fb))\n" ++ "    (block fa () (= (a0 val) (h.const (i 1))) (jump (fj a0)))\n" ++ "    (block fb () (= (b0 val) (h.const (i 2))) (jump (fj b0)))\n" ++ "    (block fj ((k val)) (ret v))))\n"),
    Pr = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Pr), "m")
    end,
    D0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Pr), "d")
    end,
    Mr = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_jt_dom(M0, "join", "full", "empty", "tail", 100)
    end,
    Dr = case (D0 =:= nil orelse D0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_jt_dom(D0, "join", "full", "empty", "fj", 100)
    end,
    Or1 = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_h_mod(al_cdr(Pr))
    end,
    Vr = case al_truthy(xa_air_err_p(Or1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Or1))
    end,
    M1 = case al_truthy(xa_air_err_p(Or1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Or1), "m")
    end,
    D1 = case al_truthy(xa_air_err_p(Or1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Or1), "d")
    end,
    case (is_list(Mr) andalso Mr =/= []) of
        true ->
            case al_null(al_car(Mr)) of
                true ->
                    case (is_list(Dr) andalso Dr =/= []) of
                        true ->
                            case (al_car(Dr) =:= true) of
                                true ->
                                    case (not al_null(al_car(Vr))) of
                                        true ->
                                            case (not (M1 =:= nil orelse M1 =:= [])) of
                                                true ->
                                                    case (not (D1 =:= nil orelse D1 =:= [])) of
                                                        true ->
                                                            case (xa_air_opt_st_jump_target(M1, "notp") =:= "join") of
                                                                true ->
                                                                    xa_air_opt_st_false_edge_bypassed_p(D1, "entry", "notp", "empty");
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

%% Self-test: after jump threading leaves a join with one predecessor, the second fact round folds the type tests on
%% its parameter, so AIR-L carries no header load on the now statically known pair for the verifier to reject.
xa_air_opt_st_refold_e2e_p() ->
    H0 = xa_air_lower_str(
        "opt_refold",
        ("(def rf (x) (let ((v (if x nil (cons x x)))) (if (null v) 0 (list (i64-vecp v) (mapp v) (pairp v)))))" ++ " (rf 1)")
    ),
    H1 = case al_truthy(xa_air_err_p(H0)) of
        true -> H0;
        false -> xa_air_opt_h_mod(al_cdr(H0))
    end,
    Hv = case al_truthy(xa_air_err_p(H1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(H1))
    end,
    L0 = case al_truthy(xa_air_err_p(H1)) of
        true -> H1;
        false -> xa_air_h2l_mod(al_cdr(H1))
    end,
    L1 = case al_truthy(xa_air_err_p(L0)) of
        true -> L0;
        false -> xa_air_opt_l_mod(al_cdr(L0))
    end,
    Lv = case al_truthy(xa_air_err_p(L1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(L1))
    end,
    Fn = case al_truthy(xa_air_err_p(H1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(H1), "rf")
    end,
    ((not al_null(al_car(Hv))) andalso
        (not al_null(al_car(Lv))) andalso
        (not (Fn =:= nil orelse Fn =:= [])) andalso
        (xa_air_opt_st_count_op(Fn, "h.is") =:= 0)).

%% Self-test helper: lowers `src` to AIR-H, optimizes it, and reports whether AIR-H and the optimized AIR-L both
%% verify and function `fname` keeps no h.is type test.
xa_air_opt_st_src_folds_p(ModName, Src, Fname) ->
    H0 = xa_air_lower_str(ModName, Src),
    H1 = case al_truthy(xa_air_err_p(H0)) of
        true -> H0;
        false -> xa_air_opt_h_mod(al_cdr(H0))
    end,
    Hv = case al_truthy(xa_air_err_p(H1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(H1))
    end,
    L0 = case al_truthy(xa_air_err_p(H1)) of
        true -> H1;
        false -> xa_air_h2l_mod(al_cdr(H1))
    end,
    L1 = case al_truthy(xa_air_err_p(L0)) of
        true -> L0;
        false -> xa_air_opt_l_mod(al_cdr(L0))
    end,
    Lv = case al_truthy(xa_air_err_p(L1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(L1))
    end,
    Fn = case al_truthy(xa_air_err_p(H1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(H1), Fname)
    end,
    ((not al_null(al_car(Hv))) andalso
        (not al_null(al_car(Lv))) andalso
        (not (Fn =:= nil orelse Fn =:= [])) andalso
        (xa_air_opt_st_count_op(Fn, "h.is") =:= 0)).

%% Builds stages `i`..`n` of a refold cascade: stage i joins y with (cons v<i-1> z) on (i64-vecp v<i-1>), so its join
%% keeps a single live predecessor only once the previous stage's test folds.
% -spec xa_air_opt_st_cascade_lets(integer(), integer(), any()) -> any().
xa_air_opt_st_cascade_lets(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            Pv = ("v" ++ al_str(al_wrap((I - 1)))),
            xa_air_opt_st_cascade_lets(
                al_wrap((I + 1)),
                N,
                (Acc ++ " (let ((v" ++ al_str(I) ++ " (if (i64-vecp " ++ Pv ++ ") y (cons " ++ Pv ++ " z))))")
            )
    end.

%% Appends `k` copies of `s` to `acc` (the closing parentheses of a generated cascade).
% -spec xa_air_opt_st_repeat_str(any(), integer(), any()) -> any().
xa_air_opt_st_repeat_str(S, K, Acc) ->
    case (K =< 0) of
        true -> Acc;
        false -> xa_air_opt_st_repeat_str(S, al_wrap((K - 1)), (Acc ++ S))
    end.

%% Source of an `n`-stage refold cascade function `casc` (threading the nil edge of v0 starts it).
% -spec xa_air_opt_st_cascade_src(integer()) -> any().
xa_air_opt_st_cascade_src(N) ->
    Vn = ("v" ++ al_str(N)),
    ("(def casc (x y z) (let ((v0 (if x nil (cons x x)))) (if (null v0) 0" ++ xa_air_opt_st_cascade_lets(1, N, "") ++ " (if (i64-vecp " ++ Vn ++ ") 1 (if (pairp " ++ Vn ++ ") (car " ++ Vn ++ ") 3))" ++ xa_air_opt_st_repeat_str(")", N, "") ++ "))) (casc nil 1 2)").

%% Self-test (rev-2 R21 HIGH-1): joins left with one predecessor in a cascade (the second only once the first one's
%% type test folds and its dead arm goes) fold every type test, for the two-stage reproducer and a 24-stage chain, so
%% AIR-L verifies instead of rejecting a header load on a statically known pair.
xa_air_opt_st_refold_cascade_p() ->
    case al_truthy(xa_air_opt_st_src_folds_p(
        "opt_refold2",
        ("(def worker (x y z) (let ((v1 (if x nil (cons x x)))) (if (null v1) 0" ++ " (let ((v2 (if (i64-vecp v1) y (cons v1 z)))) (if (i64-vecp v2) 1 (if (pairp v2) (car v2) 3))))))" ++ " (worker nil 1 2)"),
        "worker"
    )) of
        true ->
            xa_air_opt_st_src_folds_p("opt_refold24", xa_air_opt_st_cascade_src(24), "casc");
        false -> nil
    end.

%% Self-test: one fact pass folds a type test that only a dead edge kept open. Entry's test on the pair `p` folds
%% false, so join `j` takes `v` only from `b` and folds its own test in the same pass, the two-block dead arm `a`/`a2`
%% included; `j`'s check on `z` is elided to `z` itself, not to b's check result (which does not dominate `j` while
%% `a2` still enters it), so the pass output verifies. In `g` the first test stays open and nothing folds.
xa_air_opt_st_facts_dead_edge_p() ->
    Src = ("(air-module dedge\n" ++ "  (func f ((x val) (y val) (z val)) -> (val)\n" ++ "    (attrs (effects read alloc move hp trap))\n" ++ "    (block entry ((x val) (y val) (z val))\n" ++ "      (= (p val) (h.cons x y))\n" ++ "      (= (c1 b1) (h.is (kind i64-vec) p))\n" ++ "      (br c1 a b))\n" ++ "    (block a () (jump a2))\n" ++ "    (block a2 () (jump (j y)))\n" ++ "    (block b ()\n" ++ "      (= (k val) (h.check (kind pair) z))\n" ++ "      (= (q val) (h.cons p k))\n" ++ "      (jump (j q)))\n" ++ "    (block j ((v val))\n" ++ "      (= (k2 val) (h.check (kind pair) z))\n" ++ "      (= (c2 b1) (h.is (kind i64-vec) v))\n" ++ "      (br c2 t2 f2))\n" ++ "    (block t2 () (ret k2))\n" ++ "    (block f2 () (ret v)))\n" ++ "  (func g ((x val) (y val) (z val)) -> (val)\n" ++ "    (attrs (effects read alloc move hp trap))\n" ++ "    (block entry ((x val) (y val) (z val))\n" ++ "      (= (c1 b1) (h.is (kind i64-vec) x))\n" ++ "      (br c1 a b))\n" ++ "    (block a () (jump (j y)))\n" ++ "    (block b ()\n" ++ "      (= (q val) (h.cons x z))\n" ++ "      (jump (j q)))\n" ++ "    (block j ((v val))\n" ++ "      (= (c2 b1) (h.is (kind i64-vec) v))\n" ++ "      (br c2 t2 f2))\n" ++ "    (block t2 () (ret y))\n" ++ "    (block f2 () (ret v))))\n"),
    Pr = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    F0 = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M0, "f")
    end,
    G0 = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M0, "g")
    end,
    F1 = case (F0 =:= nil orelse F0 =:= []) of
        true -> nil;
        false -> xa_air_opt_h_facts(F0)
    end,
    G1 = case (G0 =:= nil orelse G0 =:= []) of
        true -> nil;
        false -> xa_air_opt_h_facts(G0)
    end,
    Vr = case ((F1 =:= nil orelse F1 =:= []) orelse (G1 =:= nil orelse G1 =:= [])) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), [F1, G1], xa_air_mod_attrs(M0)))
    end,
    ((not al_null(al_car(Vr))) andalso
        (xa_air_opt_st_count_op(F1, "h.is") =:= 0) andalso
        (xa_air_opt_st_count_op(F1, "h.check") =:= 1) andalso
        (xa_air_opt_st_count_op(G1, "h.is") =:= 2)).

%% Self-test: refold repeats its round while one folds a branch. The entry branch on `(h.eq k1 k2)` of two distinct
%% constants is left to cfold (the fact pass only folds `cp`), and only the round after that fold sees join `j` with
%% one predecessor and folds its test on the pair `p`; a single round left that h.is for the AIR-L verifier.
xa_air_opt_st_refold_repeat_p() ->
    Src = ("(air-module rrep\n" ++ "  (func g ((x val) (y val)) -> (val)\n" ++ "    (attrs (effects read alloc move hp trap))\n" ++ "    (block entry ((x val) (y val))\n" ++ "      (= (p val) (h.cons x y))\n" ++ "      (= (cp b1) (h.is (kind pair) p))\n" ++ "      (= (k1 val) (h.const (i 1)))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c b1) (h.eq k1 k2))\n" ++ "      (br c a b))\n" ++ "    (block a () (jump (j y)))\n" ++ "    (block b () (jump (j p)))\n" ++ "    (block j ((v val))\n" ++ "      (= (c2 b1) (h.is (kind i64-vec) v))\n" ++ "      (br c2 t2 f2))\n" ++ "    (block t2 () (ret y))\n" ++ "    (block f2 () (ret v))))\n"),
    Pr = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    F0 = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M0, "g")
    end,
    Rf = case (F0 =:= nil orelse F0 =:= []) of
        true -> nil;
        false -> xa_air_opt_h_refold(xa_air_fn_blocks(F0), xa_air_fn_blkidx(F0))
    end,
    F1 = case (is_list(Rf) andalso Rf =/= []) of
        true -> xa_air_opt_rebuild_fn(F0, al_car(Rf));
        false -> nil
    end,
    Vr = case (F1 =:= nil orelse F1 =:= []) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(xa_air_mk_mod(xa_air_mod_name(M0), xa_air_mod_data(M0), [F1], xa_air_mod_attrs(M0)))
    end,
    ((is_list(Rf) andalso Rf =/= []) andalso
        (al_cdr(Rf) =:= true) andalso
        (not al_null(al_car(Vr))) andalso
        (xa_air_opt_st_count_op(F1, "h.is") =:= 0) andalso
        al_null(maps:get("a", xa_air_fn_blkidx(F1), nil))).

%% Self-test (rev-2 R21 CRIT-1): a decided edge is not threaded past a join whose other successor is the entry block,
%% here the target of a self-TCO jump from the join. The call enters it with no CFG edge, so it dominates the taken
%% successor and every use, and threading `notp` to `s` would leave u's use of `v` undominated.
xa_air_opt_st_jt_entry_other_p() ->
    Src = ("(air-module ce1\n" ++ "  (func bad_entry ((x val) (y val)) -> (val)\n" ++ "    (attrs (effects read trap div))\n" ++ "    (block entry ((x val) (y val)) (= (c0 b1) (h.is (kind pair) x)) (br c0 isp notp))\n" ++ "    (block isp () (= (hd val) (h.car x)) (jump (join hd)))\n" ++ "    (block notp () (= (nv val) (h.const nil)) (jump (join nv)))\n" ++ "    (block join ((v val)) (= (k val) (h.car v)) (= (z b1) (h.null? v)) (br z s (entry v y)))\n" ++ "    (block s () (= (t0 val) (h.const (i 1))) (jump u))\n" ++ "    (block u () (ret k))))\n"),
    Pr = xa_air_parse_str(Src),
    V0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Pr))
    end,
    F0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Pr), "bad_entry")
    end,
    Dr = case (F0 =:= nil orelse F0 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_jt_dom(F0, "join", "entry", "s", "u", 100)
    end,
    Or1 = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_h_mod(al_cdr(Pr))
    end,
    V1 = case al_truthy(xa_air_err_p(Or1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Or1))
    end,
    F1 = case al_truthy(xa_air_err_p(Or1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Or1), "bad_entry")
    end,
    ((not al_null(al_car(V0))) andalso
        (is_list(Dr) andalso Dr =/= []) andalso
        al_null(al_car(Dr)) andalso
        (not al_null(al_car(V1))) andalso
        (not (F1 =:= nil orelse F1 =:= [])) andalso
        (xa_air_opt_st_jump_target(F1, "notp") =:= "join")).

%% Converts a self-test boolean assertion into nil on pass or the check's name string on failure.
xa_air_opt_st_check(Ok, Name) ->
    case al_truthy(Ok) of
        true -> nil;
        false -> Name
    end.

%% Builds the body of an n-block trivial parameter chain to verify path-compressed subst resolution > 64 hops.
xa_air_opt_st_chain_blks(I, N, Acc) ->
    case (I > N) of
        true -> Acc;
        false ->
            Si = al_str(I),
            Sn = al_str(al_wrap((I + 1))),
            Line = case (I =:= N) of
                true -> ("    (block b" ++ Si ++ " ((p" ++ Si ++ " i64)) (ret p" ++ Si ++ ")))\n");
                false -> ("    (block b" ++ Si ++ " ((p" ++ Si ++ " i64)) (jump (b" ++ Sn ++ " p" ++ Si ++ ")))\n")
            end,
            xa_air_opt_st_chain_blks(al_wrap((I + 1)), N, (Acc ++ Line))
    end.

%% Verifies that a 68-block trivial block-param chain collapses to 1 block and passes AIR verification.
xa_air_opt_st_long_chain_p() ->
    Src = ("(air-module chain68\n  (func f ((x i64)) -> (i64)\n" ++ "    (block entry ((x i64)) (jump (b1 x)))\n" ++ xa_air_opt_st_chain_blks(1, 68, "") ++ ")\n"),
    Pr = xa_air_parse_str(Src),
    Or1 = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_l_mod(al_cdr(Pr))
    end,
    Vr = case al_truthy(xa_air_err_p(Or1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Or1))
    end,
    Fn = case al_truthy(xa_air_err_p(Or1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Or1), "f")
    end,
    ((not al_null(al_car(Vr))) andalso
        (not (Fn =:= nil orelse Fn =:= [])) andalso
        (al_len(xa_air_fn_blocks(Fn)) =:= 1)).

%% Exercises M4b static closure dispatch, scalar tail truncation, and dynamic-call fallbacks.
xa_air_opt_st_call_specialization_p() ->
    R = xa_air_lower_str(
        "call-test",
        ("(def s (x) (+ 1 (funcall (lambda (a) (fx+ a 2)) x)))\n" ++ "(def tt (x) -> any (let ((f (lambda (a) (fx+ a 2)))) (funcall f x)))\n" ++ "(def gg (x) -> i64 (funcall (lambda (a) (fx+ a 2)) x))\n" ++ "(def cap (x) (funcall (lambda (a) (fx+ a x)) 1))\n" ++ "(def bad (x) (funcall (lambda (a) (fx+ a 2)) x x))\n" ++ "(def mv (x) (bind (a b c) (funcall (lambda (a) (values a 2)) x) (list a b c)))\n" ++ "(def keep (x) (let ((f (lambda (a) (fx+ a 2)))) (list (funcall f x) f)))\n")
    ),
    Fs = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_mod_funcs(al_cdr(R))
    end,
    F1 = xa_air_opt_h_known_clo_local(Fs),
    M = xa_air_mk_mod("call-test", nil, F1, nil),
    S = xa_air_opt_st_find_fn(M, "s"),
    Tt = xa_air_opt_st_find_fn(M, "tt"),
    Gg = xa_air_opt_st_find_fn(M, "gg"),
    Cap = xa_air_opt_st_find_fn(M, "cap"),
    Bad = xa_air_opt_st_find_fn(M, "bad"),
    Mv = xa_air_opt_st_find_fn(M, "mv"),
    Keep = xa_air_opt_st_find_fn(M, "keep"),
    case al_truthy(S) of
        true ->
            case al_truthy(Tt) of
                true ->
                    case al_truthy(Gg) of
                        true ->
                            case al_truthy(Cap) of
                                true ->
                                    case al_truthy(Bad) of
                                        true ->
                                            case al_truthy(Mv) of
                                                true ->
                                                    case al_truthy(Keep) of
                                                        true ->
                                                            ((xa_air_opt_st_count_op(S, "call") =:= 1) andalso
                                                                (xa_air_opt_st_count_op(S, "h.clo.new") =:= 0) andalso
                                                                (xa_air_term_op(xa_air_blk_term(al_at(xa_air_fn_blocks(Tt), 0))) =:= "tailcall") andalso
                                                                al_null(xa_air_term_attrs(xa_air_blk_term(al_at(xa_air_fn_blocks(Tt), 0)))) andalso
                                                                (xa_air_term_attrs(xa_air_blk_term(al_at(xa_air_fn_blocks(Gg), 0))) =:= [["ret-guard", "fix"]]) andalso
                                                                (xa_air_opt_st_count_op(Cap, "h.clo.new") =:= 1) andalso
                                                                (xa_air_opt_st_count_op(Bad, "h.clo.new") =:= 1) andalso
                                                                (xa_air_opt_st_count_op(Mv, "h.clo.new") =:= 1) andalso
                                                                (xa_air_opt_st_count_op(Keep, "h.clo.new") =:= 1));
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

%% Checks that DCE preserves untouched vectors and copies a retained suffix in order after a deletion.
xa_air_opt_st_dce_vector_p() ->
    Keep1 = xa_air_mk_inst([["v1", "i64"]], "l.add", [['imm-i', 1], ['imm-i', 2]], nil, nil, nil),
    Dead = xa_air_mk_inst([["v2", "i64"]], "l.add", [['imm-i', 3], ['imm-i', 4]], nil, nil, nil),
    Keep2 = xa_air_mk_inst([["v3", "i64"]], "l.add", [['imm-i', 5], ['imm-i', 6]], nil, nil, nil),
    Keep3 = xa_air_mk_inst([["v4", "i64"]], "l.add", [['imm-i', 7], ['imm-i', 8]], nil, nil, nil),
    Insts = al_vec([Keep1, Dead, Keep2, Keep3]),
    Uses = #{"v1" => 1, "v3" => 1, "v4" => 1},
    Filtered = xa_air_opt_dce_filter_rev(Insts, 3, Uses, nil, nil),
    Kept = xa_air_opt_dce_filter_rev(Insts, 3, al_put(Uses, "v2", 1), nil, nil),
    ((al_car(Filtered) =:= al_vec([Keep1, Keep2, Keep3])) andalso
        (al_car(Kept) =:= Insts) andalso
        al_null(al_nth(2, Kept))).

%% Check every current shortcut member against the authoritative effects/flags, not the optimized path itself.
xa_air_opt_st_shortcuts_p(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            Op = al_car(Ops),
            Info = xa_air_op_info(Op),
            Pure = xa_air_opt_dce_pure_fast_p(Op),
            case (not (Info =:= nil orelse Info =:= [])) of
                true ->
                    case al_truthy(xa_air_opt_gvn_nonbarrier_fast_p(Op)) of
                        true ->
                            case (not al_truthy(xa_air_opt_gvn_barrier_p(Op, ['test-metadata']))) of
                                true ->
                                    case ((not al_truthy(Pure)) orelse
                                        ((al_nth(4, Info) =:= 0) andalso
                                            (al_nth(5, Info) =:= 0) andalso
                                            (not al_truthy(xa_air_opt_protected_op_p(Op))))) of
                                        true ->
                                            xa_air_opt_st_shortcuts_p(al_cdr(Ops));
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Ensure shortcut opcodes keep their metadata contracts, including purity for the DCE subset.
xa_air_opt_st_op_shortcuts_p() ->
    xa_air_opt_st_shortcuts_p(
        [
            "h.const",
            "h.car",
            "h.cdr",
            "h.eq",
            "h.fx.add",
            "h.fx.sub",
            "h.fx.mul",
            "h.fx.and",
            "h.fx.or",
            "h.fx.xor",
            "h.fx.shl",
            "h.fx.shr",
            "h.fx.eq",
            "h.fx.lt",
            "h.fx.gt",
            "h.fx.le",
            "h.fx.ge",
            "h.is",
            "h.null?",
            "h.refine",
            "h.str.len",
            "h.str.byte",
            "h.vec.len",
            "h.vec.ref",
            "l.add",
            "l.and",
            "l.add.ovf",
            "l.eq",
            "l.fix.word",
            "l.fadd",
            "l.fsub",
            "l.fmul",
            "l.fdiv",
            "l.fsqrt",
            "l.ffloor",
            "l.fceil",
            "l.ftrunc",
            "l.fma",
            "l.fcmp",
            "l.gt",
            "l.ge",
            "l.load",
            "l.loadx",
            "l.load.imm",
            "l.lt",
            "l.le",
            "l.mul",
            "l.mul.ovf",
            "l.ne",
            "l.neg",
            "l.not",
            "l.or",
            "l.sub",
            "l.sub.ovf",
            "l.shl",
            "l.shr",
            "l.sar",
            "l.select",
            "l.sext",
            "l.tag",
            "l.tc.load",
            "l.ult",
            "l.ule",
            "l.ugt",
            "l.uge",
            "l.val.bits",
            "l.xor",
            "l.zext"
        ]
    ).

%% Exercise GVN's own branch fold, not the later jump threader, on both edges and at their merge.
xa_air_opt_st_gvn_precomputed_complement_p() ->
    Lt = "h.fxcmp.lt:vi:x:0",
    Ge = "h.fxcmp.ge:vi:x:0",
    Av = xa_air_opt_pmap_add(
        xa_air_opt_pmap_add(xa_air_opt_pmap_empty(), Lt, ["lt", "b1", nil]),
        Ge,
        ["ge", "b1", nil]
    ),
    State = [Av | [Lt, "taken", "untaken"]],
    Tests = #{"lt" => Lt, "ge" => Ge},
    Term = xa_air_mk_term(
        "br",
        [[var, "ge"], ['blk-ref', "yes", [[var, "x"]]], ['blk-ref', "no", [[var, "y"]]]],
        nil,
        nil
    ),
    Yes = xa_air_opt_gvn_in_edge(State, "untaken"),
    No = xa_air_opt_gvn_in_edge(State, "taken"),
    Jyes = xa_air_opt_gvn_term(Term, Yes, Tests),
    Jno = xa_air_opt_gvn_term(Term, No, Tests),
    ((xa_air_term_op(Jyes) =:= "jump") andalso
        (xa_air_term_args(Jyes) =:= [['blk-ref', "yes", [[var, "x"]]]]) andalso
        (xa_air_term_op(Jno) =:= "jump") andalso
        (xa_air_term_args(Jno) =:= [['blk-ref', "no", [[var, "y"]]]]) andalso
        (Term =:= xa_air_opt_gvn_term(Term, xa_air_opt_pmap_inter(Yes, No), Tests))).

%% Verify that two successive fusions keep all three joins' edge values in SSA order.
xa_air_opt_st_fd_chain_p() ->
    Src = ("(air-module fd_chain\n" ++ "  (func f ((test b1) (x i64) (y i64)) -> (i64)\n" ++ "    (block entry ((test b1) (x i64) (y i64)) (br test h1 c1))\n" ++ "    (block h1 () (jump j1 x))\n" ++ "    (block c1 () (jump j1 y))\n" ++ "    (block j1 ((a i64)) (br test h2 c2))\n" ++ "    (block h2 () (= (xh i64) (l.add a x)) (jump j2 xh))\n" ++ "    (block c2 () (= (yc i64) (l.sub a x)) (jump j2 yc))\n" ++ "    (block j2 ((b i64)) (br test h3 c3))\n" ++ "    (block h3 () (= (rh i64) (l.add a b)) (jump j3 rh))\n" ++ "    (block c3 () (= (rc i64) (l.sub a b)) (jump j3 rc))\n" ++ "    (block j3 ((r i64)) (= (s i64) (l.add a b)) (= (v i64) (l.add s r)) (ret v))))"),
    Pr = xa_air_parse_str(Src),
    M = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    Fn = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "f")
    end,
    case al_truthy(Fn) of
        true ->
            case al_truthy(al_car(xa_air_verify_mod(M))) of
                true ->
                    begin
                        Idx = xa_air_fn_blkidx(Fn),
                        Fd = xa_air_opt_l_fuse_diamonds_core(xa_air_fn_blocks(Fn), Idx, nil, nil),
                        P = xa_air_opt_prune_unreachable_core(al_car(Fd), Idx),
                        F = xa_air_opt_rebuild_fn(Fn, al_nth(0, P)),
                        J = maps:get("j3", xa_air_fn_blkidx(F), nil),
                        case al_truthy(al_cdr(Fd)) of
                            true ->
                                case (al_len(xa_air_fn_blocks(F)) =:= 4) of
                                    true ->
                                        case (not (J =:= nil orelse J =:= [])) of
                                            true ->
                                                case (xa_air_blk_params(al_at(xa_air_fn_blocks(F), J)) =:= [["a", "i64", nil], ["b", "i64", nil], ["r", "i64", nil]]) of
                                                    true ->
                                                        al_car(xa_air_verify_mod(xa_air_mk_mod("fd_chain", nil, [F], nil)));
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
    end.

%% Supply AIR-H cases for propagation, branch-local refinements, and join threading.
% local
xa_air_opt_st_h_flow_src() ->
    ("  (func h_facts ((a val) (b val)) -> (val)\n" ++ "    (attrs (effects alloc trap))\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (s val) (h.fx.add a b))\n" ++ "      (= (s2 val) (h.check (kind fix) s))\n" ++ "      (= (c0 b1) (h.is (kind fix) s2))\n" ++ "      (br c0 ok dead))\n" ++ "    (block ok ()\n" ++ "      (= (p val) (h.cons s2 b))\n" ++ "      (= (p2 val) (h.check (kind pair) p))\n" ++ "      (= (np b1) (h.null? p2))\n" ++ "      (br np dead ok2))\n" ++ "    (block ok2 ()\n" ++ "      (= (v val) (h.vec.new s2 b))\n" ++ "      (= (v2 val) (h.check (kind vec) v))\n" ++ "      (ret v2))\n" ++ "    (block dead ()\n" ++ "      (= (z val) (h.const (i 99)))\n" ++ "      (ret z)))\n" ++ "  (func h_refine_no_hoist ((x val)) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (c0 b1) (h.is (kind pair) x))\n" ++ "      (br c0 then_b else_b))\n" ++ "    (block then_b ()\n" ++ "      (= (xr val) (h.refine x (fact (kind pair))))\n" ++ "      (= (xc val) (h.check (kind pair) xr))\n" ++ "      (ret xc))\n" ++ "    (block else_b ()\n" ++ "      (= (xe val) (h.check (kind pair) x))\n" ++ "      (ret xe)))\n" ++ "  (func h_caret_names ((x val)) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (^r b1) (h.null? x))\n" ++ "      (= (r val) (h.cdr x))\n" ++ "      (br ^r none some))\n" ++ "    (block none ()\n" ++ "      (= (e val) (h.const (i 0)))\n" ++ "      (ret e))\n" ++ "    (block some () (ret r)))\n" ++ "  (func h_jt_join ((x val)) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (c0 b1) (h.is (kind pair) x))\n" ++ "      (br c0 isp notp))\n" ++ "    (block isp ()\n" ++ "      (= (hd val) (h.car x))\n" ++ "      (jump (join hd)))\n" ++ "    (block notp ()\n" ++ "      (= (nv val) (h.const nil))\n" ++ "      (jump (join nv)))\n" ++ "    (block join ((v val))\n" ++ "      (= (z b1) (h.null? v))\n" ++ "      (br z empty full))\n" ++ "    (block empty ()\n" ++ "      (= (e val) (h.const (i 0)))\n" ++ "      (ret e))\n" ++ "    (block full () (ret v)))\n" ++ "  (func h_jt_loop ((x val)) -> (val)\n" ++ "    (attrs (effects alloc move hp trap div))\n" ++ "    (block entry ((x val))\n" ++ "      (= (z val) (h.const (i 0)))\n" ++ "      (= (one val) (h.const (i 1)))\n" ++ "      (= (empty val) (h.const nil))\n" ++ "      (= (start b1) (h.eq z z))\n" ++ "      (= (gate b1) (h.null? x))\n" ++ "      (br gate skip (head start empty z)))\n" ++ "    (block skip () (ret z))\n" ++ "    (block head ((prev b1) (v val) (n val))\n" ++ "      (= (next b1) (h.null? v))\n" ++ "      (br prev body (done n)))\n" ++ "    (block body ()\n" ++ "      (= (m val) (h.add n one))\n" ++ "      (jump (head next z m)))\n" ++ "    (block done ((total val)) (ret total)))\n" ++ "  (func h_cc_chain ((x val)) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (r val) (h.cdr x))\n" ++ "      (= (z b1) (h.null? r))\n" ++ "      (br z none some))\n" ++ "    (block none ()\n" ++ "      (= (e val) (h.const (i 0)))\n" ++ "      (ret e))\n" ++ "    (block some ()\n" ++ "      (= (a val) (h.car x))\n" ++ "      (ret a)))\n").

%% Supply AIR-H cases for value numbering, constant folding, and catch isolation.
% local
xa_air_opt_st_h_fold_src() ->
    ("  (func h_eq_facts ((x val) (y val)) -> (val)\n" ++ "    (attrs (effects alloc trap))\n" ++ "    (block entry ((x val) (y val))\n" ++ "      (= (p val) (h.cons y y))\n" ++ "      (= (e b1) (h.eq x p))\n" ++ "      (br e same diff))\n" ++ "    (block same ()\n" ++ "      (= (a val) (h.car x))\n" ++ "      (ret a))\n" ++ "    (block diff () (ret y)))\n" ++ "  (func h_gvn_diamond ((x val) (f b1)) -> (val val)\n" ++ "    (block entry ((x val) (f b1))\n" ++ "      (= (a val) (h.car x))\n" ++ "      (br f yes no))\n" ++ "    (block yes () (jump join))\n" ++ "    (block no () (jump join))\n" ++ "    (block join ()\n" ++ "      (= (b val) (h.car x))\n" ++ "      (ret a b)))\n" ++ "  (func h_gvn_false ((x val)) -> (b1)\n" ++ "    (block entry ((x val))\n" ++ "      (= (a b1) (h.is (kind pair) x))\n" ++ "      (br a yes no))\n" ++ "    (block yes () (ret a))\n" ++ "    (block no ()\n" ++ "      (= (b b1) (h.is (kind pair) x))\n" ++ "      (ret b)))\n" ++ "  (func h_cfold_wrap ((x val)) -> (val)\n" ++ "    (attrs (effects alloc trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (hi val) (h.const (i 1152921504606846975)))\n" ++ "      (= (one val) (h.const (i 1)))\n" ++ "      (= (w val) (h.fx.add hi one))\n" ++ "      (= (big val) (h.add hi one))\n" ++ "      (= (c0 b1) (h.fx.lt w one))\n" ++ "      (br c0 yes_b no_b))\n" ++ "    (block yes_b ()\n" ++ "      (= (s val) (h.fx.add w big))\n" ++ "      (ret s))\n" ++ "    (block no_b ()\n" ++ "      (ret big)))\n" ++ "  (func h_catch_keep () -> (val)\n" ++ "    (attrs (effects alloc move hp trap))\n" ++ "    (block entry ()\n" ++ "      (h.catch.enter (blk hnd))\n" ++ "      (= (c b1) (h.eq nil nil))\n" ++ "      (br c ok dead))\n" ++ "    (block ok ()\n" ++ "      (h.catch.exit)\n" ++ "      (= (r val) (h.const (i 7)))\n" ++ "      (ret r))\n" ++ "    (block dead ()\n" ++ "      (h.catch.exit)\n" ++ "      (= (d val) (h.const (i 8)))\n" ++ "      (ret d))\n" ++ "    (block hnd ((hv val)) (attrs handler)\n" ++ "      (ret hv)))\n" ++ "  (func catch_leak ((x val)) -> (val)\n" ++ "    (attrs (effects alloc move hp trap))\n" ++ "    (block entry ((x val))\n" ++ "      (h.catch.enter (blk hnd))\n" ++ "      (= (r val) (call may_throw))\n" ++ "      (= (xf val) (h.check (kind fix) x))\n" ++ "      (h.catch.exit)\n" ++ "      (ret xf))\n" ++ "    (block hnd ((hv val)) (attrs handler)\n" ++ "      (= (x2 val) (h.check (kind fix) x))\n" ++ "      (ret x2)))\n" ++ "  (func vec_subkind ((s val)) -> (b1)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((s val))\n" ++ "      (= (v val) (h.check (kind vec) s))\n" ++ "      (= (is_rf b1) (h.is (kind raw-f64-struct) v))\n" ++ "      (ret is_rf)))\n" ++ "  (func h_eq_t_sym () -> (b1 b1)\n" ++ "    (block entry ()\n" ++ "      (= (ct val) (h.const t))\n" ++ "      (= (cst val) (h.const (sym t)))\n" ++ "      (= (e1 b1) (h.eq ct cst))\n" ++ "      (= (cfoo_u val) (h.const (sym FOO)))\n" ++ "      (= (cfoo_l val) (h.const (sym foo)))\n" ++ "      (= (e2 b1) (h.eq cfoo_u cfoo_l))\n" ++ "      (ret e1 e2)))\n").

%% Supply AIR-H caller and callee cases for inlining and runtime return facts.
% local
xa_air_opt_st_h_inline_src() ->
    ("  (func h_inl_leaf ((x val)) -> (val)\n" ++ "    (attrs (effects alloc trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (c1 val) (h.const (i 1)))\n" ++ "      (= (r val) (h.fx.add x c1))\n" ++ "      (ret r)))\n" ++ "  (func h_inl_ret_nil ((x val)) -> (val)\n" ++ "    (block entry ((x val))\n" ++ "      (ret nil)))\n" ++ "  (func h_inl_noinline ((x val)) -> (val)\n" ++ "    (attrs noinline)\n" ++ "    (block entry ((x val))\n" ++ "      (ret x)))\n" ++ "  (func h_inl_cap_io ((x val)) -> (val)\n" ++ "    (attrs (caps io))\n" ++ "    (block entry ((x val))\n" ++ "      (ret x)))\n" ++ "  (func h_inl_2blk ((x val)) -> (val)\n" ++ "    (block entry ((x val))\n" ++ "      (jump (done x)))\n" ++ "    (block done ((y val))\n" ++ "      (ret y)))\n" ++ "  (func h_inl_diamond ((x val)) -> (val)\n" ++ "    (block entry ((x val))\n" ++ "      (= (c b1) (h.null? x))\n" ++ "      (br c tb fb))\n" ++ "    (block tb ()\n" ++ "      (= (t0 val) (h.const (i 10)))\n" ++ "      (jump (join t0)))\n" ++ "    (block fb ()\n" ++ "      (= (f0 val) (h.const (i 20)))\n" ++ "      (jump (join f0)))\n" ++ "    (block join ((res val))\n" ++ "      (ret res)))\n" ++ "  (func h_inl_loop ((x val)) -> (val)\n" ++ "    (block entry ((x val))\n" ++ "      (jump (hdr x)))\n" ++ "    (block hdr ((v val))\n" ++ "      (= (c b1) (h.null? v))\n" ++ "      (br c done hdr_loop))\n" ++ "    (block hdr_loop ()\n" ++ "      (jump (hdr v)))\n" ++ "    (block done ()\n" ++ "      (ret x)))\n" ++ "  (func h_inl_mv ((x val)) -> (val val)\n" ++ "    (block entry ((x val))\n" ++ "      (jump (done x)))\n" ++ "    (block done ((y val))\n" ++ "      (ret y x)))\n" ++ "  (func h_inl_caller ((a val) (b val)) -> (val val)\n" ++ "    (attrs (effects read write alloc move hp trap) (caps))\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (r1 val) (call (sym h_inl_leaf) a))\n" ++ "      (= (r2 val) (call (sym h_inl_ret_nil) nil))\n" ++ "      (= (r3 val) (call (sym h_inl_noinline) r1))\n" ++ "      (= (r4 val) (call (sym h_inl_2blk) r2))\n" ++ "      (= (r5 val) (call (sym h_inl_diamond) r4))\n" ++ "      (= (r6 val) (h.cons r3 r5))\n" ++ "      (ret r6 r1)))\n" ++ "  (func h_inl_rej_multi ((x val)) -> (val val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val))\n" ++ "      (= (a val) (call (sym h_inl_loop) x))\n" ++ "      (= ((b val) (c val)) (call (sym h_inl_mv) a))\n" ++ "      (ret b c)))\n" ++ "  (func h_fxshr_add_fix ((x val)) -> (val val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x val))\n" ++ "      (= (xf val) (h.check (kind fix) x))\n" ++ "      (= (k1 val) (h.const (i 1)))\n" ++ "      (= (sh val) (h.fx.shr xf k1))\n" ++ "      (= (c1 val) (h.const (i 10)))\n" ++ "      (= (c5 val) (h.const (i 5)))\n" ++ "      (= (s1 val) (h.add sh c1))\n" ++ "      (= (s2 val) (h.sub c5 sh))\n" ++ "      (= (c2 val) (h.check (kind fix) s1))\n" ++ "      (= (c3 val) (h.check (kind fix) s2))\n" ++ "      (ret c2 c3)))\n" ++ "  (func h_inl_self ((n val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((n val))\n" ++ "      (= (r val) (call (sym h_inl_self) n))\n" ++ "      (ret r)))\n" ++ "  (func h_inl_cap_ok ((a val)) -> (val)\n" ++ "    (attrs (effects trap) (caps io))\n" ++ "    (block entry ((a val))\n" ++ "      (= (r val) (call (sym h_inl_cap_io) a))\n" ++ "      (ret r)))\n" ++ "  (func h_rt_facts ((a val) (b val)) -> (val val val val val)\n" ++ "    (attrs (effects read write alloc move hp trap div sync))\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (f val) (call.rt (sym rt_b_f64_add) a b))\n" ++ "      (= (fc val) (h.check (kind f64) f))\n" ++ "      (= (s val) (call.rt (sym rt_b_f64_to_str) fc))\n" ++ "      (= (sc val) (h.check (kind string) s))\n" ++ "      (= (n val) (call.rt (sym rt_b_string_length) sc))\n" ++ "      (= (nc val) (h.check (kind fix) n))\n" ++ "      (= (m val) (call.rt (sym rt_b_make_map)))\n" ++ "      (= (mc val) (h.check (kind map) m))\n" ++ "      (= (y val) (call.rt (sym rt_b_sym) sc))\n" ++ "      (= (yc val) (h.check (kind symbol) y))\n" ++ "      (ret fc sc nc mc yc)))\n" ++ "  (func h_tc_cold ((n val)) -> (val)\n" ++ "    (block entry ((n val))\n" ++ "      (= (c val) (h.const (i 9)))\n" ++ "      (ret c)))\n" ++ "  (func h_tc_fast ((n val)) -> (val)\n" ++ "    (block entry ((n val))\n" ++ "      (= (c b1) (h.null? n))\n" ++ "      (br c cold fast))\n" ++ "    (block fast ()\n" ++ "      (= (r val) (h.const (i 7)))\n" ++ "      (ret r))\n" ++ "    (block cold ()\n" ++ "      (tailcall (sym h_tc_cold) n)))\n" ++ "  (func h_tc_caller ((n val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((n val))\n" ++ "      (= (r val) (call (sym h_tc_fast) n))\n" ++ "      (ret r)))\n" ++ "  (func h_tc_self ((n val)) -> (val)\n" ++ "    (attrs (effects div trap))\n" ++ "    (block entry ((n val))\n" ++ "      (= (c b1) (h.null? n))\n" ++ "      (br c done rec))\n" ++ "    (block rec ()\n" ++ "      (tailcall (sym h_tc_self) n))\n" ++ "    (block done ()\n" ++ "      (ret n)))\n" ++ "  (func h_tc_self_caller ((n val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((n val))\n" ++ "      (= (r val) (call (sym h_tc_self) n))\n" ++ "      (ret r)))").

%% Assemble the shared AIR-H fixture as one module for optimization and verification.
% local
xa_air_opt_st_h_src() ->
    ("(air-module opt_h_test\n" ++ xa_air_opt_st_h_flow_src() ++ xa_air_opt_st_h_fold_src() ++ xa_air_opt_st_h_inline_src() ++ ")\n").

%% Supply AIR-L cases for allocation coalescing and integer strength reduction.
% local
xa_air_opt_st_l_strength_src() ->
    ("  (func l_sr_tag0 ((x i64) (fv val fix)) -> (val val i64)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x i64) (fv val fix))\n" ++ "      (= (w0 i64) (l.val.bits fv))\n" ++ "      (= (w1 i64) (l.mul x (i 8)))\n" ++ "      (= (w2 i64) (l.add w0 w1))\n" ++ "      (= (w3 i64) (l.add w2 (i 0)))\n" ++ "      (= (fx0 val) (l.fix.word w3))\n" ++ "      (= (rt1 i64) (l.val.bits fx0))\n" ++ "      (= (rt2 val) (l.fix.word w0))\n" ++ "      (= (dead i64) (l.add (i 10) (i 20)))\n" ++ "      (= (cmp b1) (l.lt (i 3) (i 5)))\n" ++ "      (br cmp pt deadb))\n" ++ "    (block pt ()\n" ++ "      (jump (done fx0 rt2 rt1)))\n" ++ "    (block deadb ()\n" ++ "      (= (z i64) (l.sdiv x (i 0)))\n" ++ "      (ret fv fv x))\n" ++ "    (block done ((r0 val) (r1 val) (r2 i64))\n" ++ "      (ret r0 r1 r2)))\n" ++ "  (func l_coalesce_ok ((a val) (b val) (c val)) -> (val)\n" ++ "    (attrs (effects alloc move hp))\n" ++ "    (block entry ((a val) (b val) (c val))\n" ++ "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p1 (i 8) a)\n" ++ "      (l.store (type val) p1 (i 16) b)\n" ++ "      (= (v1 val) (l.tag p1 (i 1)))\n" ++ "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p2 (i 8) v1)\n" ++ "      (l.store (type val) p2 (i 16) c)\n" ++ "      (= (v2 val) (l.tag p2 (i 1)))\n" ++ "      (ret v2)))\n" ++ "  (func l_coalesce_barrier ((a val) (b val) (d i64) (d2 i64)) -> (val)\n" ++ "    (attrs (effects alloc move hp trap))\n" ++ "    (block entry ((a val) (b val) (d i64) (d2 i64))\n" ++ "      (= (p1 ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p1 (i 8) a)\n" ++ "      (l.store (type val) p1 (i 16) b)\n" ++ "      (= (v1 val) (l.tag p1 (i 1)))\n" ++ "      (= (q i64) (l.sdiv d d2))\n" ++ "      (= (p2 ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p2 (i 8) v1)\n" ++ "      (l.store (type val) p2 (i 16) b)\n" ++ "      (= (v2 val) (l.tag p2 (i 1)))\n" ++ "      (ret v2)))\n" ++ "  (func l_valbits_const ((x i64)) -> (i64)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (c8 val) (h.const (i 8)))\n" ++ "      (= (w8 i64) (l.val.bits c8))\n" ++ "      (= (m i64) (l.mul x w8))\n" ++ "      (= (c0 val) (h.const (i 0)))\n" ++ "      (= (w0 i64) (l.val.bits c0))\n" ++ "      (= (r i64) (l.add m w0))\n" ++ "      (= (cn val) (h.const nil))\n" ++ "      (= (wn i64) (l.val.bits cn))\n" ++ "      (= (rn b1) (l.eq wn (i 7)))\n" ++ "      (br rn then_b else_b))\n" ++ "    (block then_b ()\n" ++ "      (ret r))\n" ++ "    (block else_b ()\n" ++ "      (ret x)))\n" ++ "  (func l_udivrem_sr ((x i64) (y i32)) -> (i64 i64 i64 i64 i64 i32)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x i64) (y i32))\n" ++ "      (= (q8 i64) (l.udiv x (i 8)))\n" ++ "      (= (r8 i64) (l.urem x (i 8)))\n" ++ "      (= (q3 i64) (l.udiv x (i 3)))\n" ++ "      (= (r7 i64) (l.urem x (i 7)))\n" ++ "      (= (q0 i64) (l.udiv x (i 0)))\n" ++ "      (= (q32 i32) (l.udiv y (i 3)))\n" ++ "      (ret q8 r8 q3 r7 q0 q32)))\n").

%% Supply AIR-L cases for select/branch folding, tag extraction, and f64 forwarding.
% local
xa_air_opt_st_l_select_box_src() ->
    ("  (func l_cbr_select ((a f64) (b f64) (flag b1)) -> (i64)\n" ++ "    (block entry ((a f64) (b f64) (flag b1))\n" ++ "      (br flag fast slow))\n" ++ "    (block fast ()\n" ++ "      (= (c b1) (l.fcmp (sym ogt) a b))\n" ++ "      (= (vt val) (h.const t))\n" ++ "      (= (vn val) (h.const nil))\n" ++ "      (= (s val) (l.select c vt vn))\n" ++ "      (jump (join s)))\n" ++ "    (block slow ()\n" ++ "      (= (k b1) (l.fcmp (sym olt) a b))\n" ++ "      (= (vt2 val) (h.const t))\n" ++ "      (= (vn2 val) (h.const nil))\n" ++ "      (= (sv val) (l.select k vt2 vn2))\n" ++ "      (jump (join sv)))\n" ++ "    (block join ((r0 val))\n" ++ "      (= (bits i64) (l.val.bits r0))\n" ++ "      (= (is_nil b1) (l.eq bits (i 7)))\n" ++ "      (br is_nil f_blk t_blk))\n" ++ "    (block t_blk ()\n" ++ "      (ret (i 1)))\n" ++ "    (block f_blk ()\n" ++ "      (ret (i 0))))\n" ++ "  (func l_cbr_keep_multi ((a f64) (b f64)) -> (val)\n" ++ "    (block entry ((a f64) (b f64))\n" ++ "      (= (c b1) (l.fcmp (sym ogt) a b))\n" ++ "      (= (vt val) (h.const t))\n" ++ "      (= (vn val) (h.const nil))\n" ++ "      (= (s val) (l.select c vt vn))\n" ++ "      (jump (join s)))\n" ++ "    (block join ((r0 val))\n" ++ "      (= (bits i64) (l.val.bits r0))\n" ++ "      (= (is_nil b1) (l.eq bits (i 7)))\n" ++ "      (br is_nil f_blk t_blk))\n" ++ "    (block t_blk ()\n" ++ "      (ret r0))\n" ++ "    (block f_blk ()\n" ++ "      (ret r0)))\n" ++ "  (func l_tag_valbits_and7 () -> (i64)\n" ++ "    (attrs (effects alloc move hp))\n" ++ "    (block entry ()\n" ++ "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (= (v val) (l.tag p (i 5)))\n" ++ "      (= (b i64) (l.val.bits v))\n" ++ "      (= (tg i64) (l.and b (i 7)))\n" ++ "      (= (c b1) (l.eq tg (i 5)))\n" ++ "      (br c ok bad))\n" ++ "    (block ok ()\n" ++ "      (ret tg))\n" ++ "    (block bad ()\n" ++ "      (ret (i 0))))\n" ++ "  (func l_f64_box_fwd ((x f64)) -> (f64)\n" ++ "    (attrs (effects read write alloc move hp))\n" ++ "    (block entry ((x f64))\n" ++ "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (l.store (type f64) p (i 8) x)\n" ++ "      (= (v val) (l.tag p (i 5)))\n" ++ "      (= (y f64) (l.load (type f64) v (i 3)))\n" ++ "      (= (z f64) (l.fadd y x))\n" ++ "      (ret z)))\n" ++ "  (func l_f64_box_barrier ((x f64) (k i64)) -> (f64 val)\n" ++ "    (attrs (effects read write alloc move hp))\n" ++ "    (block entry ((x f64) (k i64))\n" ++ "      (= (p ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (l.store (type f64) p (i 8) x)\n" ++ "      (= (v val) (l.tag p (i 5)))\n" ++ "      (= (p2 ptr) (l.alloc (i 16) (i 4312)))\n" ++ "      (l.store (type i64) p2 (i 8) k)\n" ++ "      (= (v2 val) (l.tag p2 (i 5)))\n" ++ "      (= (y f64) (l.load (type f64) v (i 3)))\n" ++ "      (ret y v2)))\n").

%% Supply AIR-L cases for arithmetic rewrites, guarded reuse, and load barriers.
% local
xa_air_opt_st_l_arith_gvn_src() ->
    ("  (func l_sar_shl_61 ((b8 i8) (u i64)) -> (i64 i64)\n" ++ "    (block entry ((b8 i8) (u i64))\n" ++ "      (= (z i64) (l.zext (type i64) b8))\n" ++ "      (= (s1 i64) (l.shl z (i 3)))\n" ++ "      (= (r1 i64) (l.sar s1 (i 3)))\n" ++ "      (= (s2 i64) (l.shl u (i 3)))\n" ++ "      (= (r2 i64) (l.sar s2 (i 3)))\n" ++ "      (ret r1 r2)))\n" ++ "  (func l_masked_shifts ((x i64) (n i64) (w i32)) -> (i64 i32 i64)\n" ++ "    (block entry ((x i64) (n i64) (w i32))\n" ++ "      (= (m i64) (l.and (i 63) n))\n" ++ "      (jump (shift)))\n" ++ "    (block shift ()\n" ++ "      (= (a i64) (l.shr x m))\n" ++ "      (= (b i32) (l.sar w m))\n" ++ "      (ret a b m)))\n" ++ "  (func l_sdivrem_sr ((x i64) (fv val fix)) -> (i64 i64 i64 i64 i64 i64)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x i64) (fv val fix))\n" ++ "      (= (q2 i64) (l.sdiv x (i 2)))\n" ++ "      (= (r4 i64) (l.srem x (i 4)))\n" ++ "      (= (q3 i64) (l.sdiv x (i 3)))\n" ++ "      (= (r7 i64) (l.srem x (i 7)))\n" ++ "      (= (q1b i64) (l.sdiv x (i 1000000007)))\n" ++ "      (= (wb i64) (l.val.bits fv))\n" ++ "      (= (tg0 i64) (l.and wb (i 7)))\n" ++ "      (ret q2 r4 q3 r7 q1b tg0)))\n" ++ "  (func l_add_sub_reassoc ((x i64)) -> (i64 i64 i64 i64)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (a1 i64) (l.add x (i 8)))\n" ++ "      (= (a2 i64) (l.add a1 (i 16)))\n" ++ "      (= (b1 i64) (l.add x (i 10)))\n" ++ "      (= (b2 i64) (l.sub b1 (i 10)))\n" ++ "      (= (c1 i64) (l.add x (i 5)))\n" ++ "      (= (c2 i64) (l.sub c1 (i 12)))\n" ++ "      (= (d1 i64) (l.add x (i 2000000000)))\n" ++ "      (= (d2 i64) (l.add d1 (i 2000000000)))\n" ++ "      (ret a2 b2 c2 d2)))\n" ++ "  (func l_gvn_guard ((x i64) (n i64)) -> (i64)\n" ++ "    (block entry ((x i64) (n i64))\n" ++ "      (= (a b1) (l.ult x n))\n" ++ "      (br a yes no))\n" ++ "    (block yes ()\n" ++ "      (= (yt b1) (l.ult x n))\n" ++ "      (br yt (out (i 1)) wrong))\n" ++ "    (block no ()\n" ++ "      (= (nt b1) (l.ult x n))\n" ++ "      (br nt wrong (out (i 2))))\n" ++ "    (block wrong () (ret (i 3)))\n" ++ "    (block out ((v i64)) (ret v)))\n" ++ "  (func l_gvn_valload ((v val)) -> (i64 i64)\n" ++ "    (block entry ((v val))\n" ++ "      (= (a i64) (l.load (type i64) v (i -5)))\n" ++ "      (= (b i64) (l.load (type i64) v (i -5)))\n" ++ "      (ret a b)))\n" ++ "  (func l_jt_noparam ((x i64) (z i64)) -> (i64)\n" ++ "    (block entry ((x i64) (z i64))\n" ++ "      (= (c b1) (l.eq x (i 7)))\n" ++ "      (br c pa j))\n" ++ "    (block pa ()\n" ++ "      (= (y i64) (l.add x (i 1)))\n" ++ "      (= (e b1) (l.eq z (i 9)))\n" ++ "      (br e out j))\n" ++ "    (block out () (ret y))\n" ++ "    (block j ()\n" ++ "      (= (d b1) (l.eq x (i 7)))\n" ++ "      (br d yes no))\n" ++ "    (block yes () (ret (i 1)))\n" ++ "    (block no () (ret (i 2))))\n" ++ "  (func l_gvn_store ((p ptr)) -> (i64 i64)\n" ++ "    (block entry ((p ptr))\n" ++ "      (= (a i64) (l.load (type i64) p (i 0)))\n" ++ "      (l.store (type i64) p (i 0) (i 42))\n" ++ "      (= (b i64) (l.load (type i64) p (i 0)))\n" ++ "      (ret a b)))\n" ++ "  (func l_gvn_safepoint ((v val) (flag b1)) -> (i64 i64)\n" ++ "    (block entry ((v val) (flag b1))\n" ++ "      (= (a i64) (l.val.bits v))\n" ++ "      (br flag call_arm join))\n" ++ "    (block call_arm ()\n" ++ "      (= (w val) (call.rt (sym rt_b_cons) v v))\n" ++ "      (jump join))\n" ++ "    (block join ()\n" ++ "      (= (b i64) (l.val.bits v))\n" ++ "      (ret a b)))\n" ++ "  (func l_gvn_immutable ((v val (immutable))) -> (i64 i64)\n" ++ "    (block entry ((v val (immutable)))\n" ++ "      (= (a i64) (l.load.imm (type i64) v (i 0)))\n" ++ "      (= (b i64) (l.load.imm (type i64) v (i 0)))\n" ++ "      (ret a b)))\n").

%% Supply AIR-L cases for CFG cleanup and metadata preservation across block rewrites.
% local
xa_air_opt_st_l_cfg_src() ->
    ("  (func l_zext_cmp ((f b1)) -> (b1)\n" ++ "    (block entry ((f b1))\n" ++ "      (= (w i64) (l.zext (type i64) f))\n" ++ "      (= (p b1) (l.eq (i 1) w))\n" ++ "      (ret p)))\n" ++ "  (func l_tag_cse_spred ((v val) (flag b1)) -> (i64 i64)\n" ++ "    (block entry ((v val) (flag b1))\n" ++ "      (= (b0 i64) (l.val.bits v))\n" ++ "      (= (t0 i64) (l.and b0 (i 7)))\n" ++ "      (br flag single_p other_p))\n" ++ "    (block single_p ()\n" ++ "      (= (b1 i64) (l.val.bits v))\n" ++ "      (= (t1 i64) (l.and b1 (i 7)))\n" ++ "      (jump (join t1)))\n" ++ "    (block other_p ()\n" ++ "      (jump (join t0)))\n" ++ "    (block join ((jv i64))\n" ++ "      (= (b2 i64) (l.val.bits v))\n" ++ "      (ret jv b2)))\n" ++ "  (func l_inv_bparam ((x val) (n i64)) -> (val i64)\n" ++ "    (block entry ((x val) (n i64))\n" ++ "      (jump (hdr x n)))\n" ++ "    (block hdr ((px val) (pn i64)) (attrs loop-header)\n" ++ "      (= (c b1) (l.gt pn (i 0)))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (n1 i64) (l.sub pn (i 1)))\n" ++ "      (jump (hdr px n1)))\n" ++ "    (block done ()\n" ++ "      (ret px pn)))\n" ++ "  (func l_merge_chain ((x i64)) -> (i64)\n" ++ "    (block entry ((x i64))\n" ++ "      (= (a i64) (l.add x (i 1)))\n" ++ "      (jump (b1 a)))\n" ++ "    (block b1 ((p1 i64))\n" ++ "      (= (b i64) (l.add p1 (i 2)))\n" ++ "      (jump (b2 b)))\n" ++ "    (block b2 ((p2 i64))\n" ++ "      (ret p2)))\n" ++ "  (func l_merge_cold_split ((x i64) (f b1)) -> (i64)\n" ++ "    (block entry ((x i64) (f b1))\n" ++ "      (br f hot_b cold_pre))\n" ++ "    (block hot_b ()\n" ++ "      (jump cold_dst))\n" ++ "    (block cold_pre ()\n" ++ "      (ret x))\n" ++ "    (block cold_dst () (attrs cold)\n" ++ "      (ret (i 0))))\n" ++ "  (func l_sc_imm_keep ((x val (immutable)) (v val)) -> (val)\n" ++ "    (attrs (effects write) (caps))\n" ++ "    (block entry ((x val (immutable)) (v val))\n" ++ "      (jump (b1 x)))\n" ++ "    (block b1 ((p val))\n" ++ "      (l.store.wb p (i 8) v)\n" ++ "      (ret p)))\n" ++ "  (func l_sc_const_keep ((v val)) -> (val)\n" ++ "    (attrs (effects write) (caps))\n" ++ "    (block entry ((v val))\n" ++ "      (= (c val) (h.const (i 0)))\n" ++ "      (jump (b1 c)))\n" ++ "    (block b1 ((p val))\n" ++ "      (l.store.wb p (i 8) v)\n" ++ "      (ret p)))\n" ++ "  (func l_sc_hrefine_keep ((x val)) -> (val i64)\n" ++ "    (attrs (effects) (caps))\n" ++ "    (block entry ((x val))\n" ++ "      (= (k i64) (l.val.bits x))\n" ++ "      (jump b1))\n" ++ "    (block b1 ()\n" ++ "      (= (rx val) (h.refine x (fact fix)))\n" ++ "      (ret rx k)))\n" ++ "  (func l_sc_hcase_keep ((x val) (a i64) (b i64)) -> (i64)\n" ++ "    (attrs (effects trap) (caps))\n" ++ "    (block entry ((x val) (a i64) (b i64))\n" ++ "      (h.case x (((i 1) (t1 b))) (default (t1 b)))\n" ++ "      (jump (t1 a)))\n" ++ "    (block t1 ((p i64))\n" ++ "      (ret p)))\n" ++ "  (func l_sc_lenof_rename ((x val) (base ptr)) -> (i64)\n" ++ "    (attrs (effects read) (caps))\n" ++ "    (block entry ((x val) (base ptr))\n" ++ "      (jump (b1 x)))\n" ++ "    (block b1 ((p val))\n" ++ "      (= (n i64) (l.load (type i64) base (i 0)) (facts (len-of p)))\n" ++ "      (ret n)))\n" ++ "  (func l_sc_atomic_tag ((x val)) -> (i64)\n" ++ "    (attrs (effects read sync) (caps))\n" ++ "    (block entry ((x val))\n" ++ "      (jump (b1 x)))\n" ++ "    (block b1 ((p val (tag 1)))\n" ++ "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n" ++ "      (ret v)))\n" ++ "  (func l_sc_atomic_kind ((x val)) -> (i64)\n" ++ "    (attrs (effects read sync) (caps))\n" ++ "    (block entry ((x val))\n" ++ "      (jump (b1 x)))\n" ++ "    (block b1 ((p val (kind pair)))\n" ++ "      (= (v i64) (l.load.acq (type i64) p (i 7)))\n" ++ "      (ret v)))").

%% Assemble the shared AIR-L fixture as one module for optimization and verification.
% local
xa_air_opt_st_l_src() ->
    ("(air-module opt_l_test\n" ++ xa_air_opt_st_l_strength_src() ++ xa_air_opt_st_l_select_box_src() ++ xa_air_opt_st_l_arith_gvn_src() ++ xa_air_opt_st_l_cfg_src() ++ ")\n").

%% Optimize the capability-rejected caller for the inlining check, or return nil on error.
% local
xa_air_opt_st_cap_rej_fn() ->
    CapSrc = ("(air-module cap_rej_test\n" ++ "  (func cap_callee ((x val)) -> (val)\n" ++ "    (attrs (caps io))\n" ++ "    (block entry ((x val))\n" ++ "      (ret x)))\n" ++ "  (func cap_caller ((a val)) -> (val)\n" ++ "    (attrs (effects trap) (caps))\n" ++ "    (block entry ((a val))\n" ++ "      (= (r val) (call (sym cap_callee) a))\n" ++ "      (ret r))))\n"),
    CapP = xa_air_parse_str(CapSrc),
    CapO = case al_truthy(xa_air_err_p(CapP)) of
        true -> CapP;
        false -> xa_air_opt_h_mod(al_cdr(CapP))
    end,
    FnCapRej = case al_truthy(xa_air_err_p(CapO)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(CapO), "cap_caller")
    end,
    FnCapRej.

%% Capture the verifier result and optimized caller for the unprivileged effect check.
% local
xa_air_opt_st_unpriv_eff_results() ->
    EffSrc = ("(air-module unpriv_eff_test\n" ++ "  (func f ((a val) (b val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) (caps))\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (p val) (call.rt (sym rt_b_cons) a b) (eff read))\n" ++ "      (ret p))))\n"),
    EffP = xa_air_parse_str(EffSrc),
    EffO = case al_truthy(xa_air_err_p(EffP)) of
        true -> EffP;
        false -> xa_air_opt_l_mod(al_cdr(EffP))
    end,
    EffV = case al_truthy(xa_air_err_p(EffO)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(EffO))
    end,
    FnEffUnpriv = case al_truthy(xa_air_err_p(EffO)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(EffO), "f")
    end,
    al_cons(EffV, FnEffUnpriv).

%% Check optimizer primitives and AIR-H facts, folding, and catch isolation in suite order.
% local
xa_air_opt_st_h_checks(Hver, FnHf, FxInst, ConsInst, VecInst, FnHn, FnHc, FnHk, FnCl, ClHndChkKept, FnVs, RefinedFlist, FnEq, EqInsts) ->
    [
        xa_air_opt_st_check(xa_air_opt_st_dce_vector_p(), "dce-vector-reuse"),
        xa_air_opt_st_check(xa_air_opt_st_op_shortcuts_p(), "op-shortcuts-match-metadata"),
        xa_air_opt_st_check(xa_air_opt_st_gvn_precomputed_complement_p(), "h-gvn-precomputed-complement"),
        xa_air_opt_st_check(xa_air_opt_st_fd_chain_p(), "l-fuse-diamond-chain"),
        xa_air_opt_st_check((not al_null(al_car(Hver))), "h-verify"),
        xa_air_opt_st_check(
            ((not (FnHf =:= nil orelse FnHf =:= [])) andalso
                (xa_air_opt_st_count_op(FnHf, "h.check") =:= 0)),
            "h-check-elided"
        ),
        xa_air_opt_st_check(
            ((not (FnHf =:= nil orelse FnHf =:= [])) andalso (al_len(xa_air_fn_blocks(FnHf)) =:= 3)),
            "h-dead-blk-pruned"
        ),
        xa_air_opt_st_check(
            case (not (FxInst =:= nil orelse FxInst =:= [])) of
                true ->
                    xa_air_v_has_fact_p(xa_air_inst_facts(FxInst), "fix");
                false -> nil
            end,
            "h-fact-fix"
        ),
        xa_air_opt_st_check(
            case (not (ConsInst =:= nil orelse ConsInst =:= [])) of
                true ->
                    xa_air_opt_list_has_eq_p(xa_air_inst_facts(ConsInst), ["kind", "pair"]);
                false -> nil
            end,
            "h-fact-pair"
        ),
        xa_air_opt_st_check(
            case (not (VecInst =:= nil orelse VecInst =:= [])) of
                true ->
                    xa_air_opt_list_has_eq_p(xa_air_inst_facts(VecInst), ["kind", "vec"]);
                false -> nil
            end,
            "h-fact-vec"
        ),
        xa_air_opt_st_check(
            ((not (FnHn =:= nil orelse FnHn =:= [])) andalso
                (xa_air_opt_st_count_op(FnHn, "h.check") =:= 1)),
            "h-no-hoist-refine"
        ),
        xa_air_opt_st_check(
            case (not (FnHc =:= nil orelse FnHc =:= [])) of
                true ->
                    xa_air_opt_st_has_const_i_p(FnHc, -1152921504606846976);
                false -> nil
            end,
            "h-fx-wrap-fold"
        ),
        xa_air_opt_st_check(
            ((not (FnHc =:= nil orelse FnHc =:= [])) andalso (xa_air_opt_st_count_op(FnHc, "h.add") =:= 1)),
            "h-bigint-kept"
        ),
        xa_air_opt_st_check(
            ((not (FnHc =:= nil orelse FnHc =:= [])) andalso (al_len(xa_air_fn_blocks(FnHc)) =:= 2)),
            "h-br-folded"
        ),
        xa_air_opt_st_check(
            ((not (FnHk =:= nil orelse FnHk =:= [])) andalso (al_len(xa_air_fn_blocks(FnHk)) =:= 3)),
            "h-catch-kept"
        ),
        xa_air_opt_st_check(
            case (not (FnCl =:= nil orelse FnCl =:= [])) of
                true ->
                    case al_truthy(ClHndChkKept) of
                        true ->
                            (xa_air_opt_st_count_op(FnCl, "h.check") =:= 2);
                        false -> nil
                    end;
                false -> nil
            end,
            "h-catch-no-leak"
        ),
        xa_air_opt_st_check(
            case (not (FnVs =:= nil orelse FnVs =:= [])) of
                true ->
                    case (xa_air_opt_st_count_op(FnVs, "h.is") =:= 1) of
                        true ->
                            case al_null(xa_air_opt_h_facts_disjoint_p([["kind", "vec"]], "raw-f64-struct")) of
                                true ->
                                    case al_truthy(xa_air_opt_h_facts_satisfy_p([["kind", "raw-f64-struct"]], "vec")) of
                                        true ->
                                            case al_truthy(xa_air_opt_h_facts_satisfy_p(RefinedFlist, "raw-f64-struct")) of
                                                true ->
                                                    xa_air_opt_h_facts_disjoint_p(RefinedFlist, "raw-i64-struct");
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            "h-vec-subkind-sym"
        ),
        xa_air_opt_st_check(
            case (not (FnEq =:= nil orelse FnEq =:= [])) of
                true ->
                    case (not (EqInsts =:= nil orelse EqInsts =:= [])) of
                        true ->
                            case (xa_air_opt_st_count_op(FnEq, "h.eq") =:= 2) of
                                true ->
                                    xa_air_opt_st_all_heq_true_p(EqInsts, 0, al_len(EqInsts));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            "h-eq-t-sym-fold"
        )
    ].

%% Check AIR-L strength reduction, allocation batching, and select rewrites in suite order.
% local
xa_air_opt_st_l_strength_checks(Lver, FnLs, FnLc, FnLb, FnLvc, ShlLvc, FnLms, FnSum2, FnLud, FnCbr, FnCbk) ->
    [
        xa_air_opt_st_check((not al_null(al_car(Lver))), "l-verify"),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso (xa_air_opt_st_count_op(FnLs, "l.mul") =:= 0)),
            "l-sr-mul-to-shl"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso (xa_air_opt_st_count_op(FnLs, "l.shl") =:= 1)),
            "l-sr-shl-emitted"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso
                (xa_air_opt_st_count_attr(FnLs, "l.fix.word", "tag0", true) =:= 1)),
            "l-tag0-fixword"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso
                (xa_air_opt_st_count_op(FnLs, "l.val.bits") =:= 1)),
            "l-roundtrip-valbits"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso
                (xa_air_opt_st_count_op(FnLs, "l.fix.word") =:= 1)),
            "l-roundtrip-fixword"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso (al_len(xa_air_fn_blocks(FnLs)) =:= 1)),
            "l-jump-thread-prune"
        ),
        xa_air_opt_st_check(
            ((not (FnLs =:= nil orelse FnLs =:= [])) andalso ((xa_air_fn_effects(FnLs) band 32) =:= 0)),
            "l-fix-effects"
        ),
        xa_air_opt_st_check(
            ((not (FnLc =:= nil orelse FnLc =:= [])) andalso
                (xa_air_opt_st_count_attr(FnLc, "l.alloc", "alloc-batch-total", 48) =:= 1)),
            "l-coalesce-leader"
        ),
        xa_air_opt_st_check(
            ((not (FnLc =:= nil orelse FnLc =:= [])) andalso
                (xa_air_opt_st_count_attr(FnLc, "l.alloc", "alloc-batch-member", true) =:= 1)),
            "l-coalesce-member"
        ),
        xa_air_opt_st_check(
            ((not (FnLb =:= nil orelse FnLb =:= [])) andalso
                (xa_air_opt_st_count_attr(FnLb, "l.alloc", "alloc-batch-member", true) =:= 0)),
            "l-coalesce-barrier"
        ),
        xa_air_opt_st_check(
            ((not (FnLvc =:= nil orelse FnLvc =:= [])) andalso
                (xa_air_opt_st_count_op(FnLvc, "l.val.bits") =:= 0) andalso
                (xa_air_opt_st_count_op(FnLvc, "l.mul") =:= 0) andalso
                (xa_air_opt_st_count_op(FnLvc, "l.add") =:= 0)),
            "l-valbits-const-fold"
        ),
        xa_air_opt_st_check(
            ((not (ShlLvc =:= nil orelse ShlLvc =:= [])) andalso
                (al_nth(1, xa_air_inst_args(ShlLvc)) =:= ['imm-i', 6])),
            "l-valbits-const-shl6"
        ),
        xa_air_opt_st_check(
            ((not (FnLms =:= nil orelse FnLms =:= [])) andalso
                (xa_air_opt_st_count_op(FnLms, "l.and") =:= 1) andalso
                (al_nth(1, xa_air_inst_args(xa_air_opt_st_find_inst(FnLms, "l.shr"))) =:= [var, "n"]) andalso
                (al_nth(1, xa_air_inst_args(xa_air_opt_st_find_inst(FnLms, "l.sar"))) =:= [var, "n"])),
            "l-bypass-mod64-shift-count-only"
        ),
        xa_air_opt_st_check(
            ((not (FnLvc =:= nil orelse FnLvc =:= [])) andalso (al_len(xa_air_fn_blocks(FnLvc)) =:= 1)),
            "l-valbits-nil-prune"
        ),
        xa_air_opt_st_check(
            ((not (FnSum2 =:= nil orelse FnSum2 =:= [])) andalso
                (xa_air_opt_st_count_op(FnSum2, "l.val.bits") =:= 1) andalso
                (xa_air_opt_st_count_op(FnSum2, "l.add.ovf") =:= 0)),
            "e2e-sum2-const-valbits"
        ),
        xa_air_opt_st_check(
            ((not (FnLud =:= nil orelse FnLud =:= [])) andalso
                (xa_air_opt_st_count_op(FnLud, "l.udiv") =:= 2) andalso
                (xa_air_opt_st_count_op(FnLud, "l.urem") =:= 0) andalso
                (xa_air_opt_st_count_op(FnLud, "l.umulh") =:= 2) andalso
                (xa_air_opt_st_count_op(FnLud, "l.and") =:= 1)),
            "l-udivrem-sr"
        ),
        xa_air_opt_st_check(
            ((not (FnCbr =:= nil orelse FnCbr =:= [])) andalso
                (xa_air_opt_st_count_op(FnCbr, "l.select") =:= 0) andalso
                (xa_air_opt_st_count_op(FnCbr, "l.val.bits") =:= 0)),
            "l-cbr-select-elim"
        ),
        xa_air_opt_st_check(
            ((not (FnCbk =:= nil orelse FnCbk =:= [])) andalso
                (xa_air_opt_st_count_op(FnCbk, "l.select") =:= 1)),
            "l-cbr-keep-multi-use"
        )
    ].

%% Check which AIR-H calls inline and which checks survive propagation in suite order.
% local
xa_air_opt_st_h_inline_checks(FnInlc, FnInlrj, FnFxshr, FnInls, FnInlio, FnCapRej, FnRtf, FnTcc, FnTcs) ->
    [
        xa_air_opt_st_check(xa_air_opt_st_call_specialization_p(), "h-known-call-specialization"),
        xa_air_opt_st_check(
            ((not (FnTcc =:= nil orelse FnTcc =:= [])) andalso
                (xa_air_opt_st_count_callee(FnTcc, "h_tc_fast") =:= 0)),
            "h-inline-cold-tailcall-helper"
        ),
        xa_air_opt_st_check(
            ((not (FnTcs =:= nil orelse FnTcs =:= [])) andalso
                (xa_air_opt_st_count_callee(FnTcs, "h_tc_self") >= 1)),
            "h-inline-no-self-tailcall"
        ),
        xa_air_opt_st_check(
            ((not (FnInlc =:= nil orelse FnInlc =:= [])) andalso
                (xa_air_opt_st_count_op(FnInlc, "call") =:= 1) andalso
                (al_len(xa_air_fn_blocks(FnInlc)) >= 5) andalso
                (xa_air_opt_st_count_op(FnInlc, "h.fx.add") =:= 1)),
            "h-inline-leaf-multiblk"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnInlrj) of
                true ->
                    ((xa_air_opt_st_count_op(FnInlrj, "call") =:= 1) andalso
                        (xa_air_v_op_arg1(al_car(xa_air_inst_args(xa_air_opt_st_find_inst(FnInlrj, "call")))) =:= "h_inl_loop"));
                false -> nil
            end,
            "h-inline-reject-loop-accept-mv"
        ),
        xa_air_opt_st_check(
            ((not (FnFxshr =:= nil orelse FnFxshr =:= [])) andalso
                (xa_air_opt_st_count_op(FnFxshr, "h.check") =:= 1)),
            "h-fxshr-add-fix"
        ),
        xa_air_opt_st_check(
            ((not (FnInls =:= nil orelse FnInls =:= [])) andalso
                (xa_air_opt_st_count_op(FnInls, "call") =:= 1)),
            "h-inline-no-self"
        ),
        xa_air_opt_st_check(
            ((not (FnInlio =:= nil orelse FnInlio =:= [])) andalso
                (xa_air_opt_st_count_op(FnInlio, "call") =:= 0)),
            "h-inline-caps-ok"
        ),
        xa_air_opt_st_check(
            ((not (FnCapRej =:= nil orelse FnCapRej =:= [])) andalso
                (xa_air_opt_st_count_op(FnCapRej, "call") =:= 1)),
            "h-inline-caps-reject"
        ),
        xa_air_opt_st_check(
            ((not (FnRtf =:= nil orelse FnRtf =:= [])) andalso
                (xa_air_opt_st_count_op(FnRtf, "h.check") =:= 0)),
            "h-rt-proven-facts"
        )
    ].

%% Check AIR-L numeric and tagged-value rewrites in suite order.
% local
xa_air_opt_st_l_numeric_checks(FnLtg, FnLff, FnLfb, FnLss, FnLsd, FnLas, FnLtc) ->
    [
        xa_air_opt_st_check(
            ((not (FnLtg =:= nil orelse FnLtg =:= [])) andalso
                (xa_air_opt_st_count_op(FnLtg, "l.and") =:= 0) andalso
                (al_len(xa_air_fn_blocks(FnLtg)) =:= 1)),
            "l-tag-valbits-and7"
        ),
        xa_air_opt_st_check(
            ((not (FnLff =:= nil orelse FnLff =:= [])) andalso
                (xa_air_opt_st_count_op(FnLff, "l.load") =:= 0)),
            "l-f64-box-fwd"
        ),
        xa_air_opt_st_check(
            ((not (FnLfb =:= nil orelse FnLfb =:= [])) andalso
                (xa_air_opt_st_count_op(FnLfb, "l.load") =:= 1)),
            "l-f64-box-barrier"
        ),
        xa_air_opt_st_check(
            ((not (FnLss =:= nil orelse FnLss =:= [])) andalso
                (xa_air_opt_st_count_op(FnLss, "l.sar") =:= 1) andalso
                (xa_air_opt_st_count_op(FnLss, "l.shl") =:= 1)),
            "l-sar-shl-61"
        ),
        xa_air_opt_st_check(
            ((not (FnLsd =:= nil orelse FnLsd =:= [])) andalso
                (xa_air_opt_st_count_op(FnLsd, "l.sdiv") =:= 0) andalso
                (xa_air_opt_st_count_op(FnLsd, "l.srem") =:= 0) andalso
                (xa_air_opt_st_count_op(FnLsd, "l.mulh") =:= 3) andalso
                (xa_air_opt_st_count_op(FnLsd, "l.and") =:= 0)),
            "l-sdivrem-sr-tag0"
        ),
        xa_air_opt_st_check(
            ((not (FnLas =:= nil orelse FnLas =:= [])) andalso
                (xa_air_opt_st_count_op(FnLas, "l.add") =:= 3) andalso
                (xa_air_opt_st_count_op(FnLas, "l.sub") =:= 1)),
            "l-add-sub-reassoc"
        ),
        xa_air_opt_st_check(
            ((not (FnLtc =:= nil orelse FnLtc =:= [])) andalso
                (xa_air_opt_st_count_op(FnLtc, "l.val.bits") =:= 1) andalso
                (xa_air_opt_st_count_op(FnLtc, "l.and") =:= 1)),
            "l-tag-cse-at-join"
        )
    ].

%% Check value numbering, edge facts, and jump threading across both IR levels in suite order.
% local
xa_air_opt_st_edge_checks(FnGvh, FnGvf, FnGvg, FnGvs, FnGva, FnGvi, FnJtj, FnJtloop, FnCcc, FnEqf, FnGvv, FnJtl, FnCrt) ->
    [
        xa_air_opt_st_check(
            case al_truthy(FnGvh) of
                true ->
                    (xa_air_opt_st_count_op(FnGvh, "h.car") =:= 1);
                false -> nil
            end,
            "h-gvn-diamond"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGvf) of
                true ->
                    ((xa_air_opt_st_count_op(FnGvf, "h.is") =:= 1) andalso
                        (xa_air_opt_st_count_op(FnGvf, "h.eq") =:= 1));
                false -> nil
            end,
            "h-gvn-false-edge"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGvg) of
                true ->
                    ((xa_air_opt_st_count_op(FnGvg, "l.ult") =:= 1) andalso
                        al_null(maps:get("wrong", xa_air_fn_blkidx(FnGvg), nil)));
                false -> nil
            end,
            "l-gvn-both-bounds-edges"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGvs) of
                true ->
                    (xa_air_opt_st_count_op(FnGvs, "l.load") =:= 2);
                false -> nil
            end,
            "l-gvn-mutable-load"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGva) of
                true ->
                    (xa_air_opt_st_count_op(FnGva, "l.val.bits") =:= 2);
                false -> nil
            end,
            "l-gvn-safepoint-arm"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGvi) of
                true ->
                    (xa_air_opt_st_count_op(FnGvi, "l.load.imm") =:= 1);
                false -> nil
            end,
            "l-gvn-immutable-load"
        ),
        xa_air_opt_st_check(
            case al_truthy(xa_air_opt_st_false_edge_bypassed_p(FnJtj, "entry", "notp", "empty")) of
                true ->
                    (xa_air_opt_st_count_op(FnJtj, "h.null?") =:= 1);
                false -> nil
            end,
            "h-jt-decided-nil-edge"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnJtloop) of
                true ->
                    (xa_air_opt_st_jump_target(FnJtloop, "body") =:= "head");
                false -> nil
            end,
            "h-jt-unannotated-loop"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnCcc) of
                true ->
                    (xa_air_opt_st_count_attr(FnCcc, "h.car", "k0", "pair") =:= 1);
                false -> nil
            end,
            "h-cdr-non-nil-pair-src"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnEqf) of
                true ->
                    (xa_air_opt_st_count_attr(FnEqf, "h.car", "k0", "pair") =:= 1);
                false -> nil
            end,
            "h-eq-edge-shares-facts"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnGvv) of
                true ->
                    (xa_air_opt_st_count_op(FnGvv, "l.load") =:= 1);
                false -> nil
            end,
            "l-gvn-val-base-load"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnJtl) of
                true ->
                    (al_null(maps:get("j", xa_air_fn_blkidx(FnJtl), nil)) andalso
                        (xa_air_opt_st_count_op(FnJtl, "l.eq") =:= 2));
                false -> nil
            end,
            "l-jt-paramless-join"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnCrt) of
                true ->
                    (xa_air_opt_st_count_op(FnCrt, "h.cdr") =:= 1);
                false -> nil
            end,
            "h-caret-ssa-names"
        ),
        xa_air_opt_st_check(xa_air_opt_st_jt_bigint_p(), "jt-bigint-words"),
        xa_air_opt_st_check(xa_air_opt_st_jt_fix_word_p(), "jt-fix-word-masks"),
        xa_air_opt_st_check(xa_air_opt_st_jt_narrow_p(), "jt-narrow-int-no-fold"),
        xa_air_opt_st_check(xa_air_opt_st_jt_wide_join_p(), "jt-wide-join-region-walk"),
        xa_air_opt_st_check(xa_air_opt_st_jt_merge_use_p(), "jt-merge-use-not-threaded"),
        xa_air_opt_st_check(xa_air_opt_st_refold_e2e_p(), "h-refold-single-pred-kind"),
        xa_air_opt_st_check(xa_air_opt_st_jt_entry_other_p(), "jt-entry-other-not-threaded"),
        xa_air_opt_st_check(xa_air_opt_st_refold_cascade_p(), "h-refold-cascade-fixpoint"),
        xa_air_opt_st_check(xa_air_opt_st_refold_repeat_p(), "h-refold-repeat-after-cfold"),
        xa_air_opt_st_check(xa_air_opt_st_facts_dead_edge_p(), "h-facts-dead-edge-joins")
    ].

%% Check AIR-L block simplification and the diamond fusion safety gates in suite order.
% local
xa_air_opt_st_cfg_checks(FnZb, FnInvp, FnMch, FnMcs, LenofLd) ->
    [
        xa_air_opt_st_check(
            case al_truthy(FnZb) of
                true ->
                    ((xa_air_opt_st_count_op(FnZb, "l.zext") =:= 0) andalso
                        (xa_air_opt_st_count_op(FnZb, "l.eq") =:= 0));
                false -> nil
            end,
            "l-zext-b1-cmp"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnInvp) of
                true ->
                    (xa_list_len(xa_air_blk_params(al_at(xa_air_fn_blocks(FnInvp), 1))) =:= 1);
                false -> nil
            end,
            "l-inv-bparam-elim"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnMch) of true -> (al_len(xa_air_fn_blocks(FnMch)) =:= 1); false -> nil end,
            "l-merge-chain-1blk"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnMcs) of
                true ->
                    (not al_null(maps:get("cold_dst", xa_air_fn_blkidx(FnMcs), nil)));
                false -> nil
            end,
            "l-merge-cold-kept"
        ),
        xa_air_opt_st_check(
            case al_truthy(LenofLd) of
                true ->
                    xa_air_opt_list_has_eq_p(xa_air_inst_facts(LenofLd), ["len-of", "x"]);
                false -> nil
            end,
            "l-sc-lenof-renamed"
        ),
        xa_air_opt_st_check(xa_air_opt_st_long_chain_p(), "l-sc-chain68"),
        xa_air_opt_st_check(xa_air_opt_st_w8_opt_p(), "w8-h-jt-pre-nan-l-fuse-dia"),
        xa_air_opt_st_check(xa_air_opt_st_w8_fd_gates_p(), "w8-l-fuse-dia-safety-gates")
    ].

%% Check end-to-end verification and optimizer boundary cases in suite order.
% local
xa_air_opt_st_e2e_checks(E2eHv, E2eLv, EffResults) ->
    EffV = al_car(EffResults),
    FnEffUnpriv = al_cdr(EffResults),
    [
        xa_air_opt_st_check((not al_null(al_car(E2eHv))), "e2e-h-verify"),
        xa_air_opt_st_check((not al_null(al_car(E2eLv))), "e2e-l-verify"),
        xa_air_opt_st_check(
            ((not al_null(al_car(EffV))) andalso
                (not (FnEffUnpriv =:= nil orelse FnEffUnpriv =:= [])) andalso
                (xa_air_fn_effects(FnEffUnpriv) =:= 127)),
            "l-unpriv-callrt-no-eff-forge"
        ),
        xa_air_opt_st_check(
            begin
                Er = xa_air_opt_blks_rpo_opt(al_vec([]), nil, nil),
                (al_null(al_car(Er)) andalso (xa_air_opt_rn_count(al_cdr(Er)) =:= 0))
            end,
            "rpo-empty-blocks"
        ),
        xa_air_opt_st_check(xa_air_opt_st_hcase_kept_p(), "h-l-hcase-targets-kept")
    ].

%% Check that known runtime returns lose their guards without misclassifying byte strings or wide integers.
% local
xa_air_opt_st_ffi_facts_p() ->
    P = xa_air_parse_str(("(air-module ffi_facts (func f ((p val) (q val) (n val)) -> (val val val val) " ++ "(attrs (effects read write alloc move hp trap div sync)) (block entry ((p val) (q val) (n val)) " ++ "(= (a val) (call.rt (sym rt_b_bytes_find_json_special) p q n)) (= (aa val) (h.check (kind fix) a)) " ++ "(= (b val) (call.rt (sym rt_ffi_read_u8) p q)) (= (bb val) (h.check (kind fix) b)) " ++ "(= (c val) (call.rt (sym rt_ffi_memcpy) p q n)) (= (cc val) (h.check (kind fix) c)) " ++ "(= (d val) (call.rt (sym rt_b_bytes_byte) n)) (= (dd val) (h.check (kind string) d)) " ++ "(ret aa bb cc dd))))")),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_h_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            ((xa_air_opt_st_count_op(Fn, "h.check") =:= 0) andalso
                (xa_air_opt_h_rt_proven_fact("rt_b_bytes_byte") =:= ["kind", "string"]) andalso
                al_null(xa_air_opt_h_rt_proven_fact("rt_ffi_read_i64")) andalso
                al_null(xa_air_opt_h_rt_proven_fact("rt_ffi_ptr_add")) andalso
                al_null(xa_air_opt_h_rt_proven_fact("rt_ffi_read_cstr")) andalso
                al_null(xa_air_opt_h_rt_proven_fact("rt_b_bytes_i64_at")) andalso
                al_null(xa_air_opt_h_rt_proven_fact("rt_b_bytes_u64_at")));
        false -> nil
    end.

%% Test tag-mask and comparison elimination through bitwise operations and dynamic left shifts.
% local
xa_air_opt_st_ffi_tag0_p() ->
    P = xa_air_parse_str(("(air-module tag0_bits (func f ((x i64) (y i64)) -> (i64) (block entry ((x i64) (y i64)) " ++ "(= (a i64) (l.shl x (i 3))) (= (b i64) (l.shl y (i 4))) " ++ "(= (c i64) (l.or a b)) (= (d i64) (l.xor c b)) " ++ "(= (e i64) (l.and d y)) (= (f0 i64) (l.mul e x)) (= (g i64) (l.shl f0 y)) " ++ "(= (mask i64) (l.and g (i 7))) (= (ok b1) (l.eq mask (i 0))) " ++ "(br ok good bad)) (block good () (ret g)) (block bad () (ret y))))")),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            ((xa_air_opt_st_count_op(Fn, "l.and") =:= 1) andalso (xa_air_opt_st_count_op(Fn, "l.eq") =:= 0));
        false -> nil
    end.

%% Run the same guard diamond with or without an intervening effect on one arm.
% local
xa_air_opt_st_ffi_sandbox_p(Cmp, Arm, Loads) ->
    P = xa_air_parse_str(
        ("(air-module sb_guard " ++ case al_truthy(string_eq_at(Arm, 0, "(l.tc.store")) of
            true -> "(attrs privileged) ";
            false -> ""
        end ++ "(func f ((x i64) (flag b1) (ptr0 ptr)) -> (i64) " ++ "(attrs (effects read write alloc move hp trap div sync)) (block entry ((x i64) (flag b1) (ptr0 ptr)) " ++ "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) (= (s b1) (l.eq sb (i 2))) (br s cold fast)) " ++ "(block fast () (= (p b1) (" ++ Cmp ++ " x (i 0))) (br p split cold)) " ++ "(block split () (br flag dirty clean)) (block dirty () " ++ Arm ++ " (jump join)) " ++ "(block clean () (jump join)) (block join () " ++ "(= (p2 b1) (" ++ Cmp ++ " x (i 0))) (br p2 check cold)) " ++ "(block check () (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) " ++ "(= (s2 b1) (l.eq sb2 (i 2))) (br s2 cold done)) " ++ "(block cold () (ret (i 0))) (block done () (ret (i 1)))))")
    ),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.tc.load") =:= Loads) of
                true ->
                    case (xa_air_opt_st_count_op(Fn, "l.eq") =:= Loads) of
                        true ->
                            case ((Loads =:= 2) orelse (xa_air_opt_st_count_op(Fn, Cmp) =:= 1)) of
                                true ->
                                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% A catch handler and a loop header reached after a call both need a fresh sandbox read.
% local
xa_air_opt_st_ffi_sandbox_abnormal_p() ->
    P = xa_air_parse_str(("(air-module sb_paths " ++ "(func catches () -> (i64) (attrs (effects read write alloc move hp trap div sync)) " ++ "(block entry () (= (s i64) (l.tc.load (type i64) (sym sandbox))) " ++ "(h.catch.enter (blk handler0)) (call.rt (sym rt_sandbox_tick)) (h.catch.exit) (ret s)) " ++ "(block handler0 ((err val)) (attrs handler) " ++ "(= (s2 i64) (l.tc.load (type i64) (sym sandbox))) (ret s2))) " ++ "(func loops ((again b1)) -> (i64) (attrs (effects read write alloc move hp trap div sync)) " ++ "(block entry ((again b1)) (= (s i64) (l.tc.load (type i64) (sym sandbox))) " ++ "(= (c b1) (l.eq s (i 2))) (br c cold loop)) " ++ "(block loop () (= (s2 i64) (l.tc.load (type i64) (sym sandbox))) " ++ "(= (d b1) (l.eq s2 (i 2))) (br d cold go)) " ++ "(block go () (br again back done)) (block back () (call.rt (sym rt_sandbox_tick)) (jump loop)) " ++ "(block cold () (ret (i 2))) (block done () (ret (i 0)))))")),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    H = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "catches")
    end,
    L = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "loops")
    end,
    case al_truthy(H) of
        true ->
            case al_truthy(L) of
                true ->
                    ((xa_air_opt_st_count_op(H, "l.tc.load") =:= 2) andalso
                        (xa_air_opt_st_count_op(L, "l.tc.load") =:= 2));
                false -> nil
            end;
        false -> nil
    end.

%% Only the canonical one-slot access can share the sandbox key, never an explicit base or another slot/type.
% local
xa_air_opt_st_ffi_sandbox_key_p() ->
    case al_truthy(xa_air_opt_gvn_sandbox_key([['imm-type', "i64"], ['imm-sym', "sandbox"]], nil)) of
        true ->
            (al_null(xa_air_opt_gvn_sandbox_key([['imm-type', "i64"], ['imm-sym', "sandbox"], [var, "p"]], nil)) andalso
                al_null(xa_air_opt_gvn_sandbox_key([['imm-type', "i32"], ['imm-sym', "sandbox"]], nil)) andalso
                al_null(xa_air_opt_gvn_sandbox_key([['imm-type', "i64"], ['imm-sym', "fuel"]], nil)));
        false -> nil
    end.

%% Check full result binding for valid calls and defensive rejection of malformed guard/arity shapes.
% local
xa_air_opt_st_mv_inline_p(Rets, Dests, Guard, Calls) ->
    P = xa_air_parse_str(
        ("(air-module mv_inline (func callee ((c b1) (a val) (b val) (v val)) -> (" ++ Rets ++ ") " ++ "(block entry ((c b1) (a val) (b val) (v val)) (br c lhs rhs)) " ++ "(block lhs () (ret a b" ++ case (Rets =:= "val val") of
            true -> "";
            false -> " v"
        end ++ ")) " ++ "(block rhs () (ret b a" ++ case (Rets =:= "val val") of
            true -> "";
            false -> " a"
        end ++ "))) " ++ "(func caller ((c b1) (a val) (b val) (v val)) -> (val val) " ++ "(attrs (effects read write alloc move hp trap div sync)) (block entry ((c b1) (a val) (b val) (v val)) " ++ "(= (" ++ Dests ++ ") (call (sym callee) c a b v) " ++ Guard ++ ") (ret r s))))")
    ),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_h_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "caller")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "call") =:= Calls) of
                true ->
                    case (Calls =:= 1) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            al_car(xa_air_verify_mod(al_cdr(R)))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verify AIR-H inliner refuses to inline an `!ffi` callee into a pure (`caps == 0`) caller, while inlining it
%% into an `!ffi` caller (cap-subset soundness + real `(cap ffi)` call.rt acceptance).
% local
xa_air_opt_st_ffi_cap_isolated_p() ->
    Src = ("(air-module t (attrs)\n" ++ "  (func f_leaf ((p val) (lo val) (hi val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n" ++ "    (block entry ((p val) (lo val) (hi val))\n" ++ "      (= (r val) (call.rt (sym rt_ffi_find_json_special) p lo hi) (cap ffi))\n" ++ "      (ret r)))\n" ++ "  (func pure_caller ((p val) (lo val) (hi val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((p val) (lo val) (hi val))\n" ++ "      (= (r val) (call (sym f_leaf) p lo hi))\n" ++ "      (ret r)))\n" ++ "  (func ffi_caller ((p val) (lo val) (hi val)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div) (caps ffi))\n" ++ "    (block entry ((p val) (lo val) (hi val))\n" ++ "      (= (r val) (call (sym f_leaf) p lo hi))\n" ++ "      (ret r))))\n"),
    P = xa_air_parse_str(Src),
    M = case al_truthy(xa_air_err_p(P)) of
        true -> nil;
        false -> xa_air_opt_h_inline_mod(al_cdr(P))
    end,
    Fp = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "pure_caller")
    end,
    Ff = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "ffi_caller")
    end,
    case al_truthy(Fp) of
        true ->
            case al_truthy(Ff) of
                true ->
                    ((xa_air_opt_st_count_op(Fp, "call") =:= 1) andalso
                        (xa_air_opt_st_count_op(Ff, "call") =:= 0) andalso
                        (xa_air_opt_st_count_op(Ff, "call.rt") =:= 1));
                false -> nil
            end;
        false -> nil
    end.

%% Backtrace-frame regression: `xa-air-opt-h-inline-mod` (the default, JIT, AArch64 and ACR pipelines) keeps a callee
%% whose non-tail direct call keeps its frame live (`kf_wrap` stays called, so `kf_wrap` shows in backtraces raised
%% under `kf_slow`), still splices a tailcall-only fast path (`kf_tc`), while the x86-64 `-O2` M4b path inlines both.
% local
xa_air_opt_st_keep_frames_p() ->
    Src = ("(air-module kf " ++ "(func kf_slow ((x val)) -> (val) (attrs noinline) (block entry ((x val)) (ret x))) " ++ "(func kf_wrap ((x val)) -> (val) (block entry ((x val)) " ++ "(= (r val) (call (sym kf_slow) x)) (= (c val) (h.cons x r)) (ret c))) " ++ "(func kf_tc ((x val)) -> (val) (block entry ((x val)) (= (n b1) (h.null? x)) (br n fast cold)) " ++ "(block fast () (ret x)) (block cold () (tailcall (sym kf_slow) x))) " ++ "(func kf_caller ((x val)) -> (val val) (attrs (effects read write alloc move hp trap div)) " ++ "(block entry ((x val)) (= (a val) (call (sym kf_wrap) x)) (= (b val) (call (sym kf_tc) x)) (ret a b))))"),
    P = xa_air_parse_str(Src),
    M1 = case al_truthy(xa_air_err_p(P)) of
        true -> nil;
        false -> xa_air_opt_h_inline_mod(al_cdr(P))
    end,
    F1 = case (M1 =:= nil orelse M1 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M1, "kf_caller")
    end,
    Fs2 = case al_truthy(xa_air_err_p(P)) of
        true -> nil;
        false ->
            xa_air_opt_h_inline_m4b_fns(
                xa_air_mod_funcs(al_cdr(P)),
                xa_air_opt_h_inline_build_data_kinds(xa_air_mod_data(al_cdr(P)), #{})
            )
    end,
    F2 = xa_air_opt_st_find_fn_loop(Fs2, "kf_caller"),
    case al_truthy(F1) of
        true ->
            case al_truthy(F2) of
                true ->
                    ((xa_air_opt_st_count_callee(F1, "kf_wrap") =:= 1) andalso
                        (xa_air_opt_st_count_callee(F1, "kf_tc") =:= 0) andalso
                        (xa_air_opt_st_count_callee(F2, "kf_wrap") =:= 0) andalso
                        (xa_air_opt_st_count_callee(F2, "kf_tc") =:= 0));
                false -> nil
            end;
        false -> nil
    end.

%% W8A regression: `xa-air-opt-h-fn-slot-fix-build` proves every slot fix for a mv helper whose only `ret`
%% returns fixnum-fitting `imm-i` operands (soundness positive); a mixed-ret helper where one slot returns
%% `nil` leaves that slot unproven (soundness negative).
% local
xa_air_opt_st_w8a_fn_fix_map_p() ->
    Src = ("(air-module w8a_fix " ++ "(func mv_fix ((x i64)) -> (val val) " ++ "(block entry ((x i64)) (ret (i 1) (i 2)))) " ++ "(func mv_mix ((x i64)) -> (val val) " ++ "(block entry ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0)) " ++ "(block t0 () (ret (i 3) (i 4))) " ++ "(block f0 () (ret (i 5) nil))))"),
    P = xa_air_parse_str(Src),
    Mod = case al_truthy(xa_air_err_p(P)) of
        true -> nil;
        false -> al_cdr(P)
    end,
    Funcs = case (Mod =:= nil orelse Mod =:= []) of
        true -> nil;
        false -> xa_air_mod_funcs(Mod)
    end,
    Fm = case (Funcs =:= nil orelse Funcs =:= []) of
        true -> #{};
        false -> xa_air_opt_h_fn_slot_fix_build(Funcs)
    end,
    FixBs = maps:get("mv_fix", Fm, nil),
    MixBs = maps:get("mv_mix", Fm, nil),
    Csrc = ("(air-module w8a_chain " ++ "(func f0 ((x i64)) -> (val val) (block e ((x i64)) (= (c b1) (l.eq x (i 0))) (br c t0 f0b)) (block t0 () (ret (i 1) (i 2))) (block f0b () (tailcall (sym f1) x))) " ++ "(func f1 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f2) x))) " ++ "(func f2 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f3) x))) " ++ "(func f3 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f4) x))) " ++ "(func f4 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f5) x))) " ++ "(func f5 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f6) x))) " ++ "(func f6 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f7) x))) " ++ "(func f7 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f8) x))) " ++ "(func f8 ((x i64)) -> (val val) (block e ((x i64)) (tailcall (sym f9) x))) " ++ "(func f9 ((x i64)) -> (val val) (block e ((x i64)) (ret (i 1) nil))))"),
    Cp = xa_air_parse_str(Csrc),
    Cfm = case al_truthy(xa_air_err_p(Cp)) of
        true -> nil;
        false -> xa_air_opt_h_fn_slot_fix_build(xa_air_mod_funcs(al_cdr(Cp)))
    end,
    F0Bs = case (Cfm =:= nil orelse Cfm =:= []) of
        true -> [true, true];
        false -> maps:get("f0", Cfm, nil)
    end,
    ((not (FixBs =:= nil orelse FixBs =:= [])) andalso
        (not (MixBs =:= nil orelse MixBs =:= [])) andalso
        (FixBs =:= [true, true]) andalso
        (MixBs =:= [true, nil]) andalso
        ((F0Bs =:= nil orelse F0Bs =:= []) orelse (not al_truthy(al_nth(1, F0Bs))))).

%% W8A regression: `xa-air-opt-l-sbpos-init-fix-v-params` seeds entry fix-v from (facts fix) params.
% local
xa_air_opt_st_w8a_init_fix_v_p() ->
    M = xa_air_opt_l_sbpos_init_fix_v_params(
        [["p", i64, ["fix"]], ["q", i64], ["r", val, ["kind", "vec"]]],
        #{}
    ),
    ((al_len(M) =:= 1) andalso maps:is_key("p", M)).

%% W8A regression: new FFI builtins (`rt_ffi_scan_copy_json_str`, `rt_ffi_parse_i64_to`,
%% `rt_ffi_parse_f64_to`) propagate nz facts on their pointer slots (slots 0 and 3).
% local
xa_air_opt_st_w8a_rt_nz_args_p() ->
    Args = [
        ['imm-sym', "rt_ffi_scan_copy_json_str"],
        [var, "p"],
        [var, "i"],
        [var, "n"],
        [var, "dst"],
        [var, "cap"],
        [var, "pos"]
    ],
    M = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_scan_copy_json_str", Args, #{}, #{}),
    Args2 = [
        ['imm-sym', "rt_ffi_parse_i64_to"],
        [var, "src"],
        [var, "i"],
        [var, "n"],
        [var, "out"],
        [var, "neg"]
    ],
    M2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_i64_to", Args2, #{}, #{}),
    Args3 = [
        ['imm-sym', "rt_ffi_parse_f64_to"],
        [var, "src"],
        [var, "i"],
        [var, "n"],
        [var, "out"],
        [var, "neg"]
    ],
    M3 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_parse_f64_to", Args3, #{}, #{}),
    (maps:is_key("p", M) andalso
        maps:is_key("dst", M) andalso
        (al_len(M) =:= 2) andalso
        maps:is_key("src", M2) andalso
        maps:is_key("out", M2) andalso
        (al_len(M2) =:= 2) andalso
        maps:is_key("src", M3) andalso
        maps:is_key("out", M3) andalso
        (al_len(M3) =:= 2)).

%% W8A regression: the `l.gt > 0` guard on a `(p i64)` param with `(facts fix)` folds to a b1 constant after
%% a gated FFI runtime call, because init-fix-v is now seeded from parameter facts.
% local
xa_air_opt_st_w8a_sbpos_param_fold_p() ->
    Src = ("(air-module w8a_fold " ++ "(func f ((p i64 fix) (lo i64) (hi i64)) -> (i64) " ++ "(attrs (effects read write alloc move hp trap div sync) (caps ffi)) " ++ "(block entry ((p i64 fix) (lo i64) (hi i64)) " ++ "(= (sb i64) (l.tc.load (type i64) (sym sandbox))) " ++ "(= (s b1) (l.eq sb (i 2))) (br s cold fast)) " ++ "(block fast () (= (r0 val) (call.rt (sym rt_ffi_skip_json_ws) p lo hi) (cap ffi)) " ++ "(= (pb i64) (l.val.bits p)) (= (gt b1) (l.gt pb (i 0))) (br gt use cold)) " ++ "(block use () (ret (i 1))) (block cold () (ret (i 0)))))"),
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.gt") =:= 0) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% W9A: `l.store` + gated `call.rt` preserves both `sb-not2` and `nz`, folding second guards.
% local
xa_air_opt_st_w9a_store_preserves_sb_p() ->
    xa_air_opt_st_ffi_sandbox_p(
        "l.gt",
        "(l.store (type i64) ptr0 (i 0) x) (= (q val) (call.rt (sym rt_ffi_write_i64) x x x))",
        1
    ).

%% W9A negative: `l.tc.store` STILL kills `sb-not2` (delegates to existing ffi-guard-tc-store-diamond).
% local
xa_air_opt_st_w9a_tc_store_kills_sb_p() ->
    xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2).

%% W9A: `rt_ffi_write_i64` with non-zero offset unconditionally marks `p1` as `nz`.
% local
xa_air_opt_st_w9a_nz_unconditional_p() ->
    Args = [['imm-sym', "rt_ffi_write_i64"], [var, "p"], [var, "off"], [var, "v"]],
    M = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_write_i64", Args, #{}, #{}),
    Args2 = [['imm-sym', "rt_ffi_ptr_add"], [var, "q"], [var, "d"]],
    M2 = xa_air_opt_l_sbpos_rt_nz_args("rt_ffi_ptr_add", Args2, #{}, #{}),
    (maps:is_key("p", M) andalso
        (al_len(M) =:= 1) andalso
        maps:is_key("q", M2) andalso
        (al_len(M2) =:= 1)).

%% W9A positive: `(facts fix)` param and `rt_ffi_scan_copy_json_str` return fold `(l.eq (l.and (l.val.bits v) 7) 0)` to true.
% local
xa_air_opt_st_w9a_fix_tag_fold_p() ->
    Src = "(air-module w9a_fixtag (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (vb i64) (l.val.bits p)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))) (func g ((a val) (b val) (c val) (d val) (e val) (h val)) -> (i64) (attrs (effects read write trap)) (block entry ((a val) (b val) (c val) (d val) (e val) (h val)) (= (rv val) (call.rt (sym rt_ffi_scan_copy_json_str) a b c d e h)) (jump (join rv))) (block join ((jv val fix)) (= (rb i64) (l.val.bits jv)) (= (a7 i64) (l.and rb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg ok cold)) (block ok () (ret (i 1))) (block cold () (ret (i 0)))))",
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    Gn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "g")
    end,
    case al_truthy(Fn) of
        true ->
            case al_truthy(Gn) of
                true ->
                    case (xa_air_opt_st_count_op(Fn, "l.and") =:= 0) of
                        true ->
                            case (xa_air_opt_st_count_op(Gn, "l.and") =:= 0) of
                                true ->
                                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% W9A: `(l.ne (l.and (l.val.bits v) 7) 0)` folds to false when v is known fix.
% local
xa_air_opt_st_w9a_nfix_tag_fold_p() ->
    Src = "(air-module w9a_nfix (func f ((p i64 fix)) -> (i64) (attrs (effects read trap)) (block entry ((p i64 fix)) (= (pb i64) (l.val.bits p)) (= (a7 i64) (l.and pb (i 7))) (= (tg b1) (l.ne a7 (i 0))) (br tg cold done)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))",
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.ne") =:= 0) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% W9A negative: an unknown `val` param does NOT fold fixnum tag checks.
% local
xa_air_opt_st_w9a_unknown_no_fold_p() ->
    Src = "(air-module w9a_unk (func f ((v val)) -> (i64) (attrs (effects read trap)) (block entry ((v val)) (= (vb i64) (l.val.bits v)) (= (a7 i64) (l.and vb (i 7))) (= (tg b1) (l.eq a7 (i 0))) (br tg done cold)) (block done () (ret (i 1))) (block cold () (ret (i 0)))))",
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.eq") =:= 1) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% W10B positive: diamond join where one arm refines an unknown `val` via a fixnum branch guard and the other
%% passes a fixnum constant folds the join param's redundant fixnum tag check to true and collapses to 1 block (0 l.eq).
% local
xa_air_opt_st_w10b_join_diamond_p() ->
    Src = ("(air-module w10b_dia (func f ((x val)) -> (i64) (attrs (effects read trap)) " ++ "(block entry ((x val)) (= (xb i64) (l.val.bits x)) (= (xa i64) (l.and xb (i 7))) " ++ "(= (isx b1) (l.eq xa (i 0))) (br isx (join x) armf)) " ++ "(block armf () (= (c0 val) (h.const (i 42))) (jump (join c0))) " ++ "(block join ((p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " ++ "(= (tg b1) (l.eq pa (i 0))) (br tg ok cold)) " ++ "(block ok () (ret (i 1))) (block cold () (ret (i 0)))))"),
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.eq") =:= 0) of
                true ->
                    case (al_len(xa_air_fn_blocks(Fn)) =:= 1) of
                        true ->
                            al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% W10B positive: loop header whose preheader passes a fixnum and whose backedges pass self-param or l.fix.word
%% folds the loop param's fixnum tag test to true.
% local
xa_air_opt_st_w10b_join_loop_p() ->
    Src = ("(air-module w10b_lp (func f ((n i64)) -> (i64) (attrs (effects read trap)) " ++ "(block entry ((n i64)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) " ++ "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " ++ "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " ++ "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " ++ "(block step () (= (k1 i64) (l.sub k (i 1))) (= (e b1) (l.eq k1 (i 1))) " ++ "(= (p1 val) (l.fix.word (i 8))) (br e (hdr k1 p) (hdr k1 p1))) " ++ "(block done () (ret (i 1))) (block cold () (ret (i 0)))))"),
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.and") =:= 0) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% W10B negative: a loop header with a fixnum preheader but an unproven backedge MUST keep its fixnum tag check
%% (verifying stale loop-header facts from sweep 1 are cleared on non-fix backedges).
% local
xa_air_opt_st_w10b_bad_backedge_p() ->
    Src = ("(air-module w10b_neg1 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) " ++ "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z))) " ++ "(block hdr ((k i64) (p val)) (= (pb i64) (l.val.bits p)) (= (pa i64) (l.and pb (i 7))) " ++ "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " ++ "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " ++ "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 u))) " ++ "(block done () (ret (i 1))) (block cold () (ret (i 0)))))"),
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.eq") =:= 1) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% W10B negative: a loop header with swapped params (p1, p0) from (fix, unknown) MUST keep its fixnum tag check.
% local
xa_air_opt_st_w10b_swap_params_p() ->
    Src = ("(air-module w10b_neg2 (func f ((n i64) (u val)) -> (i64) (attrs (effects read trap)) " ++ "(block entry ((n i64) (u val)) (= (z val) (l.fix.word (i 0))) (jump (hdr n z u))) " ++ "(block hdr ((k i64) (p0 val) (p1 val)) (= (pb i64) (l.val.bits p0)) (= (pa i64) (l.and pb (i 7))) " ++ "(= (tg b1) (l.eq pa (i 0))) (br tg body cold)) " ++ "(block body () (= (d b1) (l.le k (i 0))) (br d done step)) " ++ "(block step () (= (k1 i64) (l.sub k (i 1))) (jump (hdr k1 p1 p0))) " ++ "(block done () (ret (i 1))) (block cold () (ret (i 0)))))"),
    P = xa_air_parse_str(Src),
    R = case al_truthy(xa_air_err_p(P)) of
        true -> P;
        false -> xa_air_opt_l_mod(al_cdr(P))
    end,
    Fn = case al_truthy(xa_air_err_p(R)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(R), "f")
    end,
    case al_truthy(Fn) of
        true ->
            case (xa_air_opt_st_count_op(Fn, "l.eq") =:= 1) of
                true ->
                    al_car(xa_air_verify_mod_opts(al_cdr(R), true));
                false -> nil
            end;
        false -> nil
    end.

%% Collect optimizer regressions for correctly classified runtime returns, FFI guards, and multi-value calls.
% local
xa_air_opt_st_ffi_mv_checks() ->
    [
        xa_air_opt_st_check(xa_air_opt_st_ffi_facts_p(), "ffi-rt-facts"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_tag0_p(), "ffi-bitwise-tag0"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.gt", "", 1), "ffi-guards-clean-diamond"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_p("l.ge", "", 1), "ffi-guards-nonnegative"),
        xa_air_opt_st_check(
            xa_air_opt_st_ffi_sandbox_p("l.gt", "(call.rt (sym rt_sandbox_tick))", 2),
            "ffi-guard-call-diamond"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_ffi_sandbox_p("l.gt", "(call.rt (sym rt_ffi_find_json_special) x x x)", 2),
            "ffi-guard-leaf-rt-call-diamond"
        ),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.load:var:0:i64:p"), "gvn-mem-l-load"),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.loadx:var:0:i64:p"), "gvn-mem-l-loadx"),
        xa_air_opt_st_check(xa_air_opt_gvn_key_mem_p("l.tc.load:sandbox"), "gvn-mem-tc-load"),
        xa_air_opt_st_check((not al_truthy(xa_air_opt_gvn_key_mem_p("l.gt:i0:wp"))), "gvn-pure-l-gt"),
        xa_air_opt_st_check((not al_truthy(xa_air_opt_gvn_key_mem_p("l.and:7:wp"))), "gvn-pure-l-and"),
        xa_air_opt_st_check(
            (not al_truthy(xa_air_opt_gvn_key_mem_p("l.load.imm:data:0:val:cst"))),
            "gvn-pure-l-load-imm"
        ),
        xa_air_opt_st_check(xa_air_opt_st_ffi_cap_isolated_p(), "ffi-inline-cap-isolated"),
        xa_air_opt_st_check(xa_air_opt_st_keep_frames_p(), "h-inline-keep-frames"),
        xa_air_opt_st_check(
            xa_air_opt_h_inline_leaf_rt_p("rt_ffi_find_json_special"),
            "h-inline-leaf-rt-ffi"
        ),
        xa_air_opt_st_check(
            (not al_truthy(xa_air_opt_h_inline_leaf_rt_p("rt_sandbox_tick"))),
            "h-inline-leaf-rt-not-tick"
        ),
        xa_air_opt_st_check(
            (not al_truthy(xa_air_opt_h_inline_leaf_rt_p("rt_b_char_code_at"))),
            "h-inline-leaf-rt-not-non-ffi"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.store (type i64) ptr0 (i 0) x)", 1),
            "ffi-guard-store-diamond"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_ffi_sandbox_p("l.gt", "(l.tc.store (type i64) (sym sandbox) x)", 2),
            "ffi-guard-tc-store-diamond"
        ),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_abnormal_p(), "ffi-guard-handler-loop"),
        xa_air_opt_st_check(xa_air_opt_st_ffi_sandbox_key_p(), "ffi-guard-canonical-key"),
        xa_air_opt_st_check(
            xa_air_opt_st_mv_inline_p("val val", "(r val) (s val)", "", 0),
            "inline-two-results"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val) (t0 val)", "", 0),
            "inline-three-results"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_mv_inline_p("val val", "(r val) (s val)", "(attr ret-guard fix)", 1),
            "inline-ret-guard-kept"
        ),
        xa_air_opt_st_check(
            xa_air_opt_st_mv_inline_p("val val val", "(r val) (s val)", "", 1),
            "inline-arity-mismatch"
        ),
        xa_air_opt_st_check(xa_air_opt_st_w8a_fn_fix_map_p(), "w8a-fn-slot-fix-map"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_init_fix_v_p(), "w8a-init-fix-v-params"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_rt_nz_args_p(), "w8a-rt-nz-args-new-ffi"),
        xa_air_opt_st_check(xa_air_opt_st_w8a_sbpos_param_fold_p(), "w8a-sbpos-param-fix-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_store_preserves_sb_p(), "w9a-store-preserves-sb"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_tc_store_kills_sb_p(), "w9a-tc-store-kills-sb"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_nz_unconditional_p(), "w9a-nz-unconditional"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_fix_tag_fold_p(), "w9a-fix-tag-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_nfix_tag_fold_p(), "w9a-nfix-tag-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w9a_unknown_no_fold_p(), "w9a-unknown-no-fold"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_join_diamond_p(), "w10b-join-diamond-fix"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_join_loop_p(), "w10b-join-loop-fix"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_bad_backedge_p(), "w10b-bad-backedge-kept"),
        xa_air_opt_st_check(xa_air_opt_st_w10b_swap_params_p(), "w10b-swap-params-kept"),
        xa_air_opt_st_check(al_null(xa_air_wproof_selftest()), "w13c-wproof"),
        xa_air_opt_st_check(xa_word_loop_post_selftest(), "word-loop-post-sound")
    ].

%% Run the AIR-H, AIR-L, and H-to-L optimizer regressions and report the count or failed labels.
xa_air_opt_selftest() ->
    HSrc = xa_air_opt_st_h_src(),
    Hp = xa_air_parse_str(HSrc),
    Hr = case al_truthy(xa_air_err_p(Hp)) of
        true -> Hp;
        false -> xa_air_opt_h_mod(al_cdr(Hp))
    end,
    Hmod = case al_truthy(xa_air_err_p(Hr)) of
        true -> nil;
        false -> al_cdr(Hr)
    end,
    Hver = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> [nil, ["parse/opt error"]];
        false -> xa_air_verify_mod(Hmod)
    end,
    FnHf = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_facts")
    end,
    FnHn = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_refine_no_hoist")
    end,
    FnHc = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_cfold_wrap")
    end,
    FnHk = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_catch_keep")
    end,
    FnCl = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "catch_leak")
    end,
    FnVs = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "vec_subkind")
    end,
    FnEq = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_eq_t_sym")
    end,
    FnInlc = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_inl_caller")
    end,
    FnInls = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_inl_self")
    end,
    FnInlio = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_inl_cap_ok")
    end,
    FnInlrj = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_inl_rej_multi")
    end,
    FnTcCaller = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_tc_caller")
    end,
    FnTcSelfc = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_tc_self_caller")
    end,
    FnFxshr = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_fxshr_add_fix")
    end,
    FnRtf = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_rt_facts")
    end,
    ClHndInsts = case ((not (FnCl =:= nil orelse FnCl =:= [])) andalso (al_len(xa_air_fn_blocks(FnCl)) >= 2)) of
        true -> xa_air_blk_insts(al_at(xa_air_fn_blocks(FnCl), 1));
        false -> nil
    end,
    ClHndChkKept = ((not (ClHndInsts =:= nil orelse ClHndInsts =:= [])) andalso
        (xa_air_opt_st_count_op_insts(ClHndInsts, 0, al_len(ClHndInsts), "h.check", 0) =:= 1)),
    EqInsts = case ((not (FnEq =:= nil orelse FnEq =:= [])) andalso (al_len(xa_air_fn_blocks(FnEq)) >= 1)) of
        true -> xa_air_blk_insts(al_at(xa_air_fn_blocks(FnEq), 0));
        false -> nil
    end,
    RefinedFlist = [["kind", "vec"], ["kind", "raw-f64-struct"]],
    FxInst = case (FnHf =:= nil orelse FnHf =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_inst(FnHf, "h.fx.add")
    end,
    ConsInst = case (FnHf =:= nil orelse FnHf =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_inst(FnHf, "h.cons")
    end,
    VecInst = case (FnHf =:= nil orelse FnHf =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_inst(FnHf, "h.vec.new")
    end,
    LSrc = xa_air_opt_st_l_src(),
    Lp = xa_air_parse_str(LSrc),
    Lr = case al_truthy(xa_air_err_p(Lp)) of
        true -> Lp;
        false -> xa_air_opt_l_mod(al_cdr(Lp))
    end,
    Lmod = case al_truthy(xa_air_err_p(Lr)) of
        true -> nil;
        false -> al_cdr(Lr)
    end,
    Lver = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> [nil, ["parse/opt error"]];
        false -> xa_air_verify_mod(Lmod)
    end,
    FnLs = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_sr_tag0")
    end,
    FnLc = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_coalesce_ok")
    end,
    FnLb = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_coalesce_barrier")
    end,
    FnLvc = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_valbits_const")
    end,
    FnLud = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_udivrem_sr")
    end,
    FnCbr = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_cbr_select")
    end,
    FnCbk = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_cbr_keep_multi")
    end,
    FnLtg = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_tag_valbits_and7")
    end,
    FnLff = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_f64_box_fwd")
    end,
    FnLfb = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_f64_box_barrier")
    end,
    FnLss = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_sar_shl_61")
    end,
    FnLsd = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_sdivrem_sr")
    end,
    FnLms = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_masked_shifts")
    end,
    FnLas = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_add_sub_reassoc")
    end,
    FnLtc = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_tag_cse_spred")
    end,
    FnGvh = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_gvn_diamond")
    end,
    FnGvf = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_gvn_false")
    end,
    FnGvg = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_gvn_guard")
    end,
    FnGvs = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_gvn_store")
    end,
    FnGva = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_gvn_safepoint")
    end,
    FnGvi = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_gvn_immutable")
    end,
    FnJtj = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_jt_join")
    end,
    FnJtloop = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_jt_loop")
    end,
    FnCrt = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_caret_names")
    end,
    FnCcc = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_cc_chain")
    end,
    FnEqf = case (Hmod =:= nil orelse Hmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Hmod, "h_eq_facts")
    end,
    FnGvv = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_gvn_valload")
    end,
    FnJtl = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_jt_noparam")
    end,
    FnZb = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_zext_cmp")
    end,
    FnInvp = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_inv_bparam")
    end,
    FnMch = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_merge_chain")
    end,
    FnMcs = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_merge_cold_split")
    end,
    FnLenof = case (Lmod =:= nil orelse Lmod =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(Lmod, "l_sc_lenof_rename")
    end,
    LenofLd = case (FnLenof =:= nil orelse FnLenof =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_inst(FnLenof, "l.load")
    end,
    ShlLvc = case (FnLvc =:= nil orelse FnLvc =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_inst(FnLvc, "l.shl")
    end,
    E2eSrc = "(def sum2 ((x fixnum)) (+ (fx+ x 10) 0)) (sum2 32)",
    E2eH0 = xa_air_lower_str("opt_e2e", E2eSrc),
    E2eH1 = case al_truthy(xa_air_err_p(E2eH0)) of
        true -> E2eH0;
        false -> xa_air_opt_h_mod(al_cdr(E2eH0))
    end,
    E2eHv = case al_truthy(xa_air_err_p(E2eH1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(E2eH1))
    end,
    E2eL0 = case al_truthy(xa_air_err_p(E2eH1)) of
        true -> E2eH1;
        false -> xa_air_h2l_mod(al_cdr(E2eH1))
    end,
    E2eL1 = case al_truthy(xa_air_err_p(E2eL0)) of
        true -> E2eL0;
        false -> xa_air_opt_l_mod(al_cdr(E2eL0))
    end,
    E2eLv = case al_truthy(xa_air_err_p(E2eL1)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(E2eL1))
    end,
    FnSum2 = case al_truthy(xa_air_err_p(E2eL1)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(E2eL1), "sum2")
    end,
    FnCapRej = xa_air_opt_st_cap_rej_fn(),
    EffResults = xa_air_opt_st_unpriv_eff_results(),
    HChecks = xa_air_opt_st_h_checks(
        Hver,
        FnHf,
        FxInst,
        ConsInst,
        VecInst,
        FnHn,
        FnHc,
        FnHk,
        FnCl,
        ClHndChkKept,
        FnVs,
        RefinedFlist,
        FnEq,
        EqInsts
    ),
    LChecks = xa_air_opt_st_l_strength_checks(
        Lver,
        FnLs,
        FnLc,
        FnLb,
        FnLvc,
        ShlLvc,
        FnLms,
        FnSum2,
        FnLud,
        FnCbr,
        FnCbk
    ),
    InlineChecks = xa_air_opt_st_h_inline_checks(
        FnInlc,
        FnInlrj,
        FnFxshr,
        FnInls,
        FnInlio,
        FnCapRej,
        FnRtf,
        FnTcCaller,
        FnTcSelfc
    ),
    NumericChecks = xa_air_opt_st_l_numeric_checks(FnLtg, FnLff, FnLfb, FnLss, FnLsd, FnLas, FnLtc),
    EdgeChecks = xa_air_opt_st_edge_checks(
        FnGvh,
        FnGvf,
        FnGvg,
        FnGvs,
        FnGva,
        FnGvi,
        FnJtj,
        FnJtloop,
        FnCcc,
        FnEqf,
        FnGvv,
        FnJtl,
        FnCrt
    ),
    CfgChecks = xa_air_opt_st_cfg_checks(FnZb, FnInvp, FnMch, FnMcs, LenofLd),
    E2eChecks = xa_air_opt_st_e2e_checks(E2eHv, E2eLv, EffResults),
    Checks = (HChecks ++ (LChecks ++ (InlineChecks ++ (NumericChecks ++ (EdgeChecks ++ (CfgChecks ++ (E2eChecks ++ xa_air_opt_st_ffi_mv_checks()))))))),
    Fails = (xa_air_opt_st_collect_fails(
    (Checks ++ (xa_air_opt_st_loop_rp8c3_checks() ++ xa_air_opt_st_w6c_checks())),
    nil
) ++ (xa_air_opt_licm_selftest() ++ (xa_air_opt_kb_selftest() ++ (xa_air_opt_loop_selftest() ++ (xa_air_opt_lv_selftest() ++ (xa_air_sroa_selftest() ++ (xa_air_ipa_selftest() ++ xa_air_opt_st_scan_iv_selftest()))))))),
    case (Fails =:= nil orelse Fails =:= []) of
        true -> [true, "xa-air-opt-selftest", al_wrap((xa_list_len(Checks) + 2))];
        false -> [nil, "xa-air-opt-selftest", Fails]
    end.

%% Self-test: both AIR-H and AIR-L optimizers preserve h.case arm target blocks and stay verifier-clean.
% local
xa_air_opt_st_hcase_kept_p() ->
    Src = "(air-module st_hcase (func f ((x val)) -> (val) (attrs (effects trap) (caps)) (block entry ((x val)) (= (r val) (h.case x (foo (b1)) (default (b2)))) (ret r)) (block b1 () (ret x)) (block b2 () (ret x))))",
    Pr = xa_air_parse_str(Src),
    Ho = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_h_mod(al_cdr(Pr))
    end,
    Hv = case al_truthy(xa_air_err_p(Ho)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Ho))
    end,
    Hfn = case al_truthy(xa_air_err_p(Ho)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Ho), "f")
    end,
    Lo = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_l_mod(al_cdr(Pr))
    end,
    Lv = case al_truthy(xa_air_err_p(Lo)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Lo))
    end,
    Lfn = case al_truthy(xa_air_err_p(Lo)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Lo), "f")
    end,
    case (not al_null(al_car(Hv))) of
        true ->
            case (not (Hfn =:= nil orelse Hfn =:= [])) of
                true ->
                    case (al_len(xa_air_fn_blocks(Hfn)) =:= 3) of
                        true ->
                            case (not al_null(al_car(Lv))) of
                                true ->
                                    case (not (Lfn =:= nil orelse Lfn =:= [])) of
                                        true ->
                                            case (al_len(xa_air_fn_blocks(Lfn)) =:= 3) of
                                                true ->
                                                    xa_air_ipa2_soundness_st_p();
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

%% Tests AIR-H fixnum-cmp complement + passthrough threading + first-inst read-only PRE, NaN safety for non-fixnum
%% comparisons, and AIR-L consecutive same-condition diamond fusion (all verified by xa-air-verify-mod).
xa_air_opt_st_w8_opt_p() ->
    Hsrc = ("(air-module w8_h\n" ++ "  (func jt_pre ((s val ((kind string))) (i0 val (fix)) (n val (fix))) -> (val)\n" ++ "    (attrs (effects read trap))\n" ++ "    (block entry ((s val ((kind string))) (i0 val (fix)) (n val (fix)))\n" ++ "      (= (c1 b1) (h.lt i0 n))\n" ++ "      (br c1 and_2 els_1))\n" ++ "    (block and_2 ()\n" ++ "      (= (v2 val) (h.str.byte s i0))\n" ++ "      (= (v3 val) (h.const (i 59)))\n" ++ "      (= (c4 b1) (h.num.eq v2 v3))\n" ++ "      (br c4 thn_0 els_1))\n" ++ "    (block thn_0 ()\n" ++ "      (= (v5 val) (h.const (i 1)))\n" ++ "      (= (r5 val) (h.fx.add i0 v5))\n" ++ "      (jump ifj_3 r5))\n" ++ "    (block els_1 ()\n" ++ "      (jump ifj_3 i0))\n" ++ "    (block ifj_3 ((mr val))\n" ++ "      (= (c7 b1) (h.ge mr n))\n" ++ "      (br c7 thn_4 els_5))\n" ++ "    (block thn_4 ()\n" ++ "      (= (z val) (h.const (i 0)))\n" ++ "      (ret z))\n" ++ "    (block els_5 ()\n" ++ "      (= (v9 val) (h.str.byte s mr))\n" ++ "      (ret v9)))\n" ++ "  (func lift_chain ((flag b1) (x val (fix)) (y val (fix)) (n val (fix))) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((flag b1) (x val (fix)) (y val (fix)) (n val (fix)))\n" ++ "      (br flag e1 p3))\n" ++ "    (block p3 () (jump b2 y))\n" ++ "    (block e1 ()\n" ++ "      (= (c0 b1) (h.lt x n))\n" ++ "      (br c0 p1 p2))\n" ++ "    (block p1 () (jump b x))\n" ++ "    (block p2 () (jump b y))\n" ++ "    (block b ((mr val))\n" ++ "      (= (cb b1) (h.ge mr n))\n" ++ "      (br cb (b2 mr) s))\n" ++ "    (block s () (ret mr))\n" ++ "    (block b2 ((k val))\n" ++ "      (= (c2 b1) (h.lt k n))\n" ++ "      (br c2 t2 (o2 k)))\n" ++ "    (block t2 () (ret x))\n" ++ "    (block o2 ((r val)) (ret r)))\n" ++ "  (func nan_safe ((a val) (b val)) -> (val)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((a val) (b val))\n" ++ "      (= (c1 b1) (h.lt a b))\n" ++ "      (br c1 t1 f1))\n" ++ "    (block t1 ()\n" ++ "      (= (r1 val) (h.const (i 1)))\n" ++ "      (ret r1))\n" ++ "    (block f1 ()\n" ++ "      (= (c2 b1) (h.ge a b))\n" ++ "      (br c2 t2 f2))\n" ++ "    (block t2 ()\n" ++ "      (= (r2 val) (h.const (i 2)))\n" ++ "      (ret r2))\n" ++ "    (block f2 ()\n" ++ "      (= (r3 val) (h.const (i 3)))\n" ++ "      (ret r3))))"),
    Hp = xa_air_parse_str(Hsrc),
    Ho = case al_truthy(xa_air_err_p(Hp)) of
        true -> Hp;
        false -> xa_air_opt_h_mod_opts(al_cdr(Hp), true)
    end,
    Hv = case al_truthy(xa_air_err_p(Ho)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Ho))
    end,
    FPre = case al_truthy(xa_air_err_p(Ho)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Ho), "jt_pre")
    end,
    FNan = case al_truthy(xa_air_err_p(Ho)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Ho), "nan_safe")
    end,
    Lsrc = ("(air-module w8_l\n" ++ "  (func fuse_dia ((x val) (k i64)) -> (val)\n" ++ "    (attrs (effects read))\n" ++ "    (block entry ((x val) (k i64))\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (a1 val) (l.load (type val) x (i 19)))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b () (attrs cold)\n" ++ "      (= (b1 val) (l.load (type val) x (i 11)))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 val))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (a2 val) (l.load (type val) x (i 27)))\n" ++ "      (jump j2 a2))\n" ++ "    (block c2b () (attrs cold)\n" ++ "      (= (b2 val) (l.load (type val) k2 (i 0)))\n" ++ "      (jump j2 b2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p1))))"),
    Lp = xa_air_parse_str(Lsrc),
    Lo = case al_truthy(xa_air_err_p(Lp)) of
        true -> Lp;
        false -> xa_air_opt_l_mod(al_cdr(Lp))
    end,
    Lv = case al_truthy(xa_air_err_p(Lo)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Lo))
    end,
    FFd = case al_truthy(xa_air_err_p(Lo)) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(al_cdr(Lo), "fuse_dia")
    end,
    ((not (Hv =:= nil orelse Hv =:= [])) andalso
        (not al_null(al_car(Hv))) andalso
        (not (FPre =:= nil orelse FPre =:= [])) andalso
        al_null(maps:get("els_1", xa_air_fn_blkidx(FPre), nil)) andalso
        (xa_list_len(xa_air_blk_params(al_at(xa_air_fn_blocks(FPre), maps:get("els_5", xa_air_fn_blkidx(FPre), nil)))) =:= 2) andalso
        (not (FNan =:= nil orelse FNan =:= [])) andalso
        (xa_air_opt_st_count_op(FNan, "h.lt") =:= 1) andalso
        (xa_air_opt_st_count_op(FNan, "h.ge") =:= 1) andalso
        (not (Lv =:= nil orelse Lv =:= [])) andalso
        (not al_null(al_car(Lv))) andalso
        (not (FFd =:= nil orelse FFd =:= [])) andalso
        al_null(maps:get("j1", xa_air_fn_blkidx(FFd), nil)) andalso
        (xa_air_opt_st_count_op(FFd, "l.eq") =:= 1)).

%% Regression gate for AIR-L diamond fusion safety: every join parameter that is `ptr`-typed or carries a
%% non-droppable fact (`unique`, `young`), every arm that kills carried values (`h.arena.exit`, consuming
%% reuse), and every arm whose leading instruction is pinned (`h.refine`) must block fusion, keeping `j1`
%% alive and `xa-air-verify-mod` clean after `xa-air-opt-l-mod`.
xa_air_opt_st_w8_fd_gates_p() ->
    Src = ("(air-module w8_fd_gates\n" ++ "  (func fd_arena ((x val) (y val) (k i64)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val) (y val) (k i64))\n" ++ "      (h.arena.enter)\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (a1 val) (call.rt (sym rt_b_cons) x y))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b ()\n" ++ "      (= (b1 val) (call.rt (sym rt_b_cons) y x))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 val))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (v1 val) (l.load (type val) p1 (i 7)))\n" ++ "      (= (r1 val) (h.arena.exit v1))\n" ++ "      (jump j2 r1))\n" ++ "    (block c2b ()\n" ++ "      (= (v2 val) (l.load (type val) p1 (i 15)))\n" ++ "      (= (r2 val) (h.arena.exit k2))\n" ++ "      (jump j2 r2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p2)))\n" ++ "  (func fd_ptr ((x val) (y val) (k i64)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val) (y val) (k i64))\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (a1 ptr) (l.addr x))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b ()\n" ++ "      (= (b1 ptr) (l.addr y))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 ptr))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (v1 val) (l.load (type val) p1 (i 8)))\n" ++ "      (= (r1 val) (call.rt (sym rt_b_cons) v1 x))\n" ++ "      (jump j2 r1))\n" ++ "    (block c2b ()\n" ++ "      (= (v2 val) (l.load (type val) p1 (i 8)))\n" ++ "      (= (r2 val) (call.rt (sym rt_b_cons) v2 k2))\n" ++ "      (jump j2 r2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p2)))\n" ++ "  (func fd_unique ((x val) (idx val (fix)) (k i64)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val) (idx val (fix)) (k i64))\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (p0 ptr) (l.alloc (i 32) (i 8296)))\n" ++ "      (l.store (type i64) p0 (i 8) (i 2))\n" ++ "      (l.store (type val) p0 (i 16) x)\n" ++ "      (l.store (type val) p0 (i 24) x)\n" ++ "      (= (a1 val) (l.tag p0 (i 5)) (facts unique))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b ()\n" ++ "      (= (p0b ptr) (l.alloc (i 32) (i 8296)))\n" ++ "      (l.store (type i64) p0b (i 8) (i 2))\n" ++ "      (l.store (type val) p0b (i 16) x)\n" ++ "      (l.store (type val) p0b (i 24) idx)\n" ++ "      (= (b1 val) (l.tag p0b (i 5)) (facts unique))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 val (unique)))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (r1 val) (call.rt (sym rt_fbip_vec_set) p1 idx x) (reuse t))\n" ++ "      (jump j2 r1))\n" ++ "    (block c2b ()\n" ++ "      (= (r2 val) (l.load (type val) k2 (i 0)))\n" ++ "      (jump j2 r2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p2)))\n" ++ "  (func fd_young ((x val) (y val) (k i64)) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div))\n" ++ "    (block entry ((x val) (y val) (k i64))\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (p0 ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p0 (i 8) x)\n" ++ "      (l.store (type val) p0 (i 16) y)\n" ++ "      (= (a1 val) (l.tag p0 (i 1)) (facts young))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b ()\n" ++ "      (= (p0b ptr) (l.alloc (i 24) (i 6152)))\n" ++ "      (l.store (type val) p0b (i 8) y)\n" ++ "      (l.store (type val) p0b (i 16) x)\n" ++ "      (= (b1 val) (l.tag p0b (i 1)) (facts young))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 val (young)))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (r1 val) (call.rt (sym rt_b_cons) p1 x))\n" ++ "      (jump j2 r1))\n" ++ "    (block c2b ()\n" ++ "      (= (r2 val) (call.rt (sym rt_b_cons) p1 k2))\n" ++ "      (jump j2 r2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p1)))\n" ++ "  (func fd_refine ((x val) (y val) (k i64)) -> (val)\n" ++ "    (attrs (effects read))\n" ++ "    (block entry ((x val) (y val) (k i64))\n" ++ "      (= (c1 b1) (l.eq k (i 104)))\n" ++ "      (br c1 h1 c1b))\n" ++ "    (block h1 ()\n" ++ "      (= (a1 val) (l.load (type val) x (i 19)))\n" ++ "      (jump j1 a1))\n" ++ "    (block c1b ()\n" ++ "      (= (b1 val) (l.load (type val) y (i 11)))\n" ++ "      (jump j1 b1))\n" ++ "    (block j1 ((p1 val))\n" ++ "      (= (k2 val) (h.const (i 2)))\n" ++ "      (= (c2 b1) (l.eq k (i 104)))\n" ++ "      (br c2 h2 c2b))\n" ++ "    (block h2 ()\n" ++ "      (= (r1 val) (h.refine p1 (tag 0)))\n" ++ "      (jump j2 r1))\n" ++ "    (block c2b ()\n" ++ "      (= (r2 val) (l.load (type val) k2 (i 0)))\n" ++ "      (jump j2 r2))\n" ++ "    (block j2 ((p2 val))\n" ++ "      (ret p2))))"),
    Pr = xa_air_parse_str(Src),
    Pv = case al_truthy(xa_air_err_p(Pr)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Pr))
    end,
    Lo = case al_truthy(xa_air_err_p(Pr)) of
        true -> Pr;
        false -> xa_air_opt_l_mod(al_cdr(Pr))
    end,
    Lv = case al_truthy(xa_air_err_p(Lo)) of
        true -> [nil, nil];
        false -> xa_air_verify_mod(al_cdr(Lo))
    end,
    Names = ["fd_arena", "fd_ptr", "fd_unique", "fd_young", "fd_refine"],
    case (not al_null(al_car(Pv))) of
        true ->
            case (not al_truthy(xa_air_err_p(Lo))) of
                true ->
                    case (not al_null(al_car(Lv))) of
                        true ->
                            xa_air_opt_st_w8_fd_joins_kept_p(al_cdr(Lo), Names);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Confirms each named function still owns its unfused `j1` join block after the AIR-L pipeline ran.
xa_air_opt_st_w8_fd_joins_kept_p(M, Names) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> true;
        false -> Fn = xa_air_opt_st_find_fn(M, al_car(Names)),
        case ((Fn =:= nil orelse Fn =:= []) orelse al_null(maps:get("j1", xa_air_fn_blkidx(Fn), nil))) of
            true -> nil;
            false -> xa_air_opt_st_w8_fd_joins_kept_p(M, al_cdr(Names))
        end
    end.

%% Filters a list of self-test check outcomes to collect only non-nil failure names.
xa_air_opt_st_collect_fails(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_air_opt_st_collect_fails(
                al_cdr(Xs),
                case al_null(al_car(Xs)) of
                    true -> Acc;
                    false -> al_cons(al_car(Xs), Acc)
                end
            )
    end.

%% rp8c3 loop-pass fixture: a tagged-IV vector loop with a safepoint (`rt_b_cons`) whose limit `n` is `(fix)` when
%% `nfix` holds and an unproven `val` (possibly a heap pointer) otherwise.
xa_air_opt_st_lp_gcb_src(Fname, Nfix) ->
    ("  (func " ++ Fname ++ " ((v val ((kind i64-vec))) (i val (fix)) (n val" ++ case al_truthy(Nfix) of
    true -> " (fix)";
    false -> ""
end ++ ") (acc val (fix))) -> (val)\n" ++ "    (attrs (effects read write alloc move hp trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val" ++ case al_truthy(Nfix) of
    true -> " (fix)";
    false -> ""
end ++ ") (acc val (fix)))\n" ++ "      (jump (hdr i acc)))\n" ++ "    (block hdr ((bi val (fix)) (ba val (fix))) (attrs loop-header)\n" ++ "      (= (x i64) (l.val.bits bi))\n" ++ "      (= (lim i64) (l.val.bits n))\n" ++ "      (= (c b1) (l.lt x lim))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (x8 i64) (l.add x (i 8)))\n" ++ "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" ++ "      (= (ix i64) (l.sar x (i 3)))\n" ++ "      (= (ln i64) (l.load (type i64) v (i 3)))\n" ++ "      (= (ok b1) (l.ult ix ln))\n" ++ "      (br ok rd oob))\n" ++ "    (block rd ()\n" ++ "      (= (w i64) (l.loadx (type i64) v ix (i 8) (i 11)))\n" ++ "      (= (cc val) (call.rt (sym rt_b_cons) ba ba))\n" ++ "      (= (ws i64) (l.shl w (i 3)))\n" ++ "      (= (ab i64) (l.val.bits ba))\n" ++ "      (= (s i64) (l.add ab ws))\n" ++ "      (= (na val) (l.fix.word s) (attr tag0 t))\n" ++ "      (jump (hdr nx na)))\n" ++ "    (block oob () (attrs cold)\n" ++ "      (trap (sym bounds)))\n" ++ "    (block done ()\n" ++ "      (ret ba)))\n").

%% rp8c3 loop-pass fixture: the header carries the vector `hv` and its length `hl` with a `(len-of hv)` fact, both
%% loop invariant, so the versioning dispatch block copies a `len-of` parameter fact.
xa_air_opt_st_lp_lenof_src() ->
    ("  (func lp_lenof ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix))) -> (val)\n" ++ "    (attrs (effects read trap div noreturn) loop-opt)\n" ++ "    (block entry ((v val ((kind i64-vec))) (i val (fix)) (n val (fix)) (acc val (fix)))\n" ++ "      (= (l0 i64) (l.load (type i64) v (i 3)) (facts (len-of v)))\n" ++ "      (jump (hdr i acc v l0)))\n" ++ "    (block hdr ((bi val (fix)) (ba val (fix)) (hv val ((kind i64-vec))) (hl i64 ((len-of hv))))\n" ++ "      (attrs loop-header)\n" ++ "      (= (x i64) (l.val.bits bi))\n" ++ "      (= (lim i64) (l.val.bits n))\n" ++ "      (= (c b1) (l.lt x lim))\n" ++ "      (br c body done))\n" ++ "    (block body ()\n" ++ "      (= (x8 i64) (l.add x (i 8)))\n" ++ "      (= (nx val) (l.fix.word x8) (attr tag0 t))\n" ++ "      (= (ix i64) (l.sar x (i 3)))\n" ++ "      (= (ln i64) (l.load (type i64) hv (i 3)))\n" ++ "      (= (ok b1) (l.ult ix ln))\n" ++ "      (br ok rd oob))\n" ++ "    (block rd ()\n" ++ "      (= (w i64) (l.loadx (type i64) hv ix (i 8) (i 11)))\n" ++ "      (= (ws i64) (l.shl w (i 3)))\n" ++ "      (= (ab i64) (l.val.bits ba))\n" ++ "      (= (s i64) (l.add ab ws))\n" ++ "      (= (na val) (l.fix.word s) (attr tag0 t))\n" ++ "      (jump (hdr nx na hv hl)))\n" ++ "    (block oob () (attrs cold)\n" ++ "      (trap (sym bounds)))\n" ++ "    (block done ()\n" ++ "      (ret ba)))\n").

%% First block of `fn` whose name contains `part`, or nil.
xa_air_opt_st_blk_named_like(Fn, Part) ->
    xa_air_opt_st_blk_like_loop(xa_air_fn_blocks(Fn), 0, al_len(xa_air_fn_blocks(Fn)), Part).

%% Tail-recursive block loop backing xa-air-opt-st-blk-named-like.
xa_air_opt_st_blk_like_loop(Blocks, I, N, Part) ->
    case (I >= N) of
        true -> nil;
        false -> case (string_find(al_str(xa_air_blk_name(al_at(Blocks, I))), Part, 0) >= 0) of
            true -> al_at(Blocks, I);
            false -> xa_air_opt_st_blk_like_loop(Blocks, al_wrap((I + 1)), N, Part)
        end
    end.

%% True when the BCE phase versions `lp_lenof` (before any cleanup) with a dispatch block whose length parameter's
%% `len-of` fact names the dispatch block's own vector parameter, not the header's `hv`.
xa_air_opt_st_lp_lenof_disp_p(Fn0) ->
    F1 = case (Fn0 =:= nil orelse Fn0 =:= []) of
        true -> nil;
        false -> al_nth(0, xa_air_opt_loop_phase(bce, Fn0, #{}, 0, 6))
    end,
    D = case (F1 =:= nil orelse F1 =:= []) of
        true -> nil;
        false -> xa_air_opt_st_blk_named_like(F1, "_lvd")
    end,
    Ps = case (D =:= nil orelse D =:= []) of
        true -> nil;
        false -> xa_air_blk_params(D)
    end,
    ((xa_list_len(Ps) =:= 4) andalso
        (not (al_nth(0, al_nth(2, Ps)) =:= "hv")) andalso
        (al_nth(2, al_nth(3, Ps)) =:= [["len-of", al_nth(0, al_nth(2, Ps))]])).

%% True when every block-parameter `len-of` fact of `fn` names a value of its value table (no dangling referent).
xa_air_opt_st_param_lenof_ok_p(Fn) ->
    xa_air_opt_st_param_lenof_blks(
        xa_air_fn_blocks(Fn),
        0,
        al_len(xa_air_fn_blocks(Fn)),
        xa_air_fn_valtbl(Fn)
    ).

%% Tail-recursive block loop backing xa-air-opt-st-param-lenof-ok-p.
xa_air_opt_st_param_lenof_blks(Blocks, I, N, Vt) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(xa_air_opt_st_param_lenof_ps(xa_air_blk_params(al_at(Blocks, I)), Vt))) of
            true -> nil;
            false -> xa_air_opt_st_param_lenof_blks(Blocks, al_wrap((I + 1)), N, Vt)
        end
    end.

%% True when no parameter of the list has a `len-of` fact naming a value missing from `vt`.
xa_air_opt_st_param_lenof_ps(Ps, Vt) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> true;
        false -> case al_truthy(xa_air_opt_st_dangling_lenof_p(al_nth(2, al_car(Ps)), Vt)) of
            true -> nil;
            false -> xa_air_opt_st_param_lenof_ps(al_cdr(Ps), Vt)
        end
    end.

%% True when a fact list holds a `len-of` fact naming a value missing from `vt`.
xa_air_opt_st_dangling_lenof_p(Facts, Vt) ->
    case (not (is_list(Facts) andalso Facts =/= [])) of
        true -> nil;
        false -> case (al_pairp(al_car(Facts)) andalso
            (al_car(al_car(Facts)) =:= "len-of") andalso
            (not al_pairp(maps:get(al_nth(1, al_car(Facts)), Vt, nil)))) of
            true -> true;
            false -> xa_air_opt_st_dangling_lenof_p(al_cdr(Facts), Vt)
        end
    end.

%% rp8c3 regressions for the loop pass: no stale pre-GC pointer bits materialized at the loop entry across a loop
%% safepoint (with a `(fix)` positive control), and dispatch parameter `len-of` facts renamed to dispatch names and
%% never left dangling after the cleanup, with the transformed module verifier clean.
xa_air_opt_st_loop_rp8c3_checks() ->
    Src = ("(air-module loop_rp8c3 (attrs privileged)\n" ++ xa_air_opt_st_lp_gcb_src("lp_gcb_ptr", nil) ++ xa_air_opt_st_lp_gcb_src("lp_gcb_fix", true) ++ xa_air_opt_st_lp_lenof_src() ++ ")\n"),
    Pr = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    M = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_loop_mod(M0)
    end,
    Fp = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "lp_gcb_ptr")
    end,
    Ff = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "lp_gcb_fix")
    end,
    Fl = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "lp_lenof")
    end,
    [
        xa_air_opt_st_check(
            case al_truthy(M0) of true -> al_car(xa_air_verify_mod_opts(M0, true)); false -> nil end,
            "loop-rp8c3-fixture-verify"
        ),
        xa_air_opt_st_check(
            case al_truthy(M) of true -> al_car(xa_air_verify_mod_opts(M, true)); false -> nil end,
            "loop-rp8c3-out-verify"
        ),
        xa_air_opt_st_check(
            case al_truthy(Fp) of true -> (Fp =:= xa_air_opt_st_find_fn(M0, "lp_gcb_ptr")); false -> nil end,
            "loop-valbits-ptr-not-materialized"
        ),
        xa_air_opt_st_check(
            case al_truthy(Ff) of
                true ->
                    (not al_null(xa_air_opt_st_blk_named_like(Ff, "_lf")));
                false -> nil
            end,
            "loop-valbits-fix-versioned"
        ),
        xa_air_opt_st_check(
            case al_truthy(M0) of
                true ->
                    xa_air_opt_st_lp_lenof_disp_p(xa_air_opt_st_find_fn(M0, "lp_lenof"));
                false -> nil
            end,
            "loop-disp-lenof-renamed"
        ),
        xa_air_opt_st_check(
            case al_truthy(Fl) of
                true ->
                    case (not al_null(xa_air_opt_st_blk_named_like(Fl, "_lf"))) of
                        true ->
                            xa_air_opt_st_param_lenof_ok_p(Fl);
                        false -> nil
                    end;
                false -> nil
            end,
            "loop-lenof-versioned-no-dangling"
        )
    ].

%% Returns the target block name of arm `arm-i` (1=true, 2=false) of a `br` terminator in `bname`, or nil.
% local
% -spec xa_air_opt_st_br_arm_target(any(), any(), integer()) -> any().
xa_air_opt_st_br_arm_target(Fn, Bname, ArmI) ->
    B = maps:get(Bname, xa_air_fn_blkidx(Fn), nil),
    case (B =:= nil orelse B =:= []) of
        true -> nil;
        false ->
            Term = xa_air_blk_term(al_at(xa_air_fn_blocks(Fn), B)),
            case ((not (Term =:= nil orelse Term =:= [])) andalso
                (al_str(xa_air_term_op(Term)) =:= "br") andalso
                (xa_air_v_op_tag(al_nth(ArmI, xa_air_term_args(Term))) =:= 'blk-ref')) of
                true -> xa_air_v_op_arg1(al_nth(ArmI, xa_air_term_args(Term)));
                false -> nil
            end
    end.

%% Regression tests for W6-C soundness fixes: signed-negative unsigned-cmp edge bounds and AIR-L jump-threading
%% purity (`l.load.vol`, `l.store`, `l.sdiv`) and join-parameter dominance checks.
% local
xa_air_opt_st_w6c_checks() ->
    Src = ("(air-module w6c_sound (attrs privileged)\n" ++ "  (func l_dp_ult_neg_no ((a i64) (b i64)) -> (i64)\n" ++ "    (block entry ((a i64) (b i64))\n" ++ "      (= (c1 b1) (l.ge b (i -5)))\n" ++ "      (br c1 chk_hi bad))\n" ++ "    (block chk_hi () (= (c2 b1) (l.le b (i 10))) (br c2 chk_u bad))\n" ++ "    (block chk_u () (= (cu b1) (l.ult a b)) (br cu inner bad))\n" ++ "    (block inner () (= (ca b1) (l.lt a (i 10))) (br ca ok bad))\n" ++ "    (block ok () (ret (i 1))) (block bad () (ret (i 0))))\n" ++ "  (func l_jt_vol_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n" ++ "    (attrs (effects read sync))\n" ++ "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" ++ "    (block pa () (br f2 out1 (j (i 0))))\n" ++ "    (block pb () (br f2 out2 (j (i -1))))\n" ++ "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" ++ "    (block j ((r i64)) (= (v i64) (l.load.vol (type i64) p (i 0))) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" ++ "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" ++ "  (func l_jt_store_no ((p ptr) (x i64) (f2 b1)) -> (i64)\n" ++ "    (attrs (effects write))\n" ++ "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" ++ "    (block pa () (br f2 out1 (j (i 0))))\n" ++ "    (block pb () (br f2 out2 (j (i -1))))\n" ++ "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" ++ "    (block j ((r i64)) (l.store (type i64) p (i 0) (i 9)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" ++ "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" ++ "  (func l_jt_trap_no ((x i64) (f2 b1)) -> (i64)\n" ++ "    (attrs (effects trap))\n" ++ "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" ++ "    (block pa () (br f2 out1 (j (i 0))))\n" ++ "    (block pb () (br f2 out2 (j (i -1))))\n" ++ "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" ++ "    (block j ((r i64)) (= (q i64) (l.sdiv x r)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" ++ "    (block neg () (ret (i -1))) (block pos () (ret (i 1))))\n" ++ "  (func l_jt_param_use_no ((x i64) (f2 b1)) -> (i64)\n" ++ "    (block entry ((x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" ++ "    (block pa () (br f2 out1 (j (i 0))))\n" ++ "    (block pb () (br f2 out2 (j x)))\n" ++ "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" ++ "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" ++ "    (block neg () (ret (i -1))) (block pos () (ret r)))\n" ++ "  (func l_jt_param_ok ((p ptr) (x i64) (f2 b1)) -> (i64)\n" ++ "    (attrs (effects write))\n" ++ "    (block entry ((p ptr) (x i64) (f2 b1)) (= (f1 b1) (l.ge x (i 10))) (br f1 pa pb))\n" ++ "    (block pa () (br f2 out1 (j (i 0))))\n" ++ "    (block pb () (br f2 out2 (j x)))\n" ++ "    (block out1 () (ret (i 10))) (block out2 () (ret (i 20)))\n" ++ "    (block j ((r i64)) (= (c b1) (l.ge r (i 0))) (br c pos neg))\n" ++ "    (block neg () (ret (i -1))) (block pos () (l.store (type i64) p (i 0) (i 7)) (ret (i 7)))))\n"),
    Pr = xa_air_parse_str(Src),
    M0 = case al_truthy(xa_air_err_p(Pr)) of
        true -> nil;
        false -> al_cdr(Pr)
    end,
    R = case (M0 =:= nil orelse M0 =:= []) of
        true -> nil;
        false -> xa_air_opt_l_mod(M0)
    end,
    M = case ((R =:= nil orelse R =:= []) orelse al_truthy(xa_air_err_p(R))) of
        true -> nil;
        false -> al_cdr(R)
    end,
    FnUlt = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_dp_ult_neg_no")
    end,
    FnVol = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_jt_vol_no")
    end,
    FnSt = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_jt_store_no")
    end,
    FnTr = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_jt_trap_no")
    end,
    FnPu = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_jt_param_use_no")
    end,
    FnOk = case (M =:= nil orelse M =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn(M, "l_jt_param_ok")
    end,
    [
        xa_air_opt_st_check(
            case al_truthy(M) of true -> al_car(xa_air_verify_mod_opts(M, true)); false -> nil end,
            "w6c-sound-verify"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnUlt) of true -> (xa_air_opt_st_count_op(FnUlt, "l.lt") =:= 1); false -> nil end,
            "w6c-dp-ult-neg-no-fold"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnVol) of
                true ->
                    ((xa_air_opt_st_count_op(FnVol, "l.load.vol") =:= 1) andalso
                        (xa_air_opt_st_br_arm_target(FnVol, "pa", 2) =:= "j"));
                false -> nil
            end,
            "w6c-jt-vol-no-bypass"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnSt) of
                true ->
                    ((xa_air_opt_st_count_op(FnSt, "l.store") =:= 1) andalso
                        (xa_air_opt_st_br_arm_target(FnSt, "pa", 2) =:= "j"));
                false -> nil
            end,
            "w6c-jt-store-no-bypass"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnTr) of
                true ->
                    ((xa_air_opt_st_count_op(FnTr, "l.sdiv") =:= 1) andalso
                        (xa_air_opt_st_br_arm_target(FnTr, "pa", 2) =:= "j"));
                false -> nil
            end,
            "w6c-jt-trap-no-bypass"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnPu) of
                true ->
                    (xa_air_opt_st_br_arm_target(FnPu, "pa", 2) =:= "j");
                false -> nil
            end,
            "w6c-jt-param-use-no-bypass"
        ),
        xa_air_opt_st_check(
            case al_truthy(FnOk) of
                true ->
                    (xa_air_opt_st_br_arm_target(FnOk, "pa", 2) =:= "pos");
                false -> nil
            end,
            "w6c-jt-param-ok-threaded"
        ),
        xa_air_opt_st_r1_brs_check()
    ].

%% True when `v` has a `(kind strbuf)` fact in `valtbl`.
% local
xa_air_sbb_strbuf_p(V, Valtbl) ->
    xa_air_sbb_has_kind_p(xa_air_v_val_facts(V, Valtbl), "strbuf").

% local
xa_air_sbb_has_kind_p(Fs, K) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "kind") andalso
            al_pairp(al_cdr(al_car(Fs))) andalso
            (al_str(al_nth(1, al_car(Fs))) =:= K)) of
            true -> true;
            false -> xa_air_sbb_has_kind_p(al_cdr(Fs), K)
        end
    end.

%% Parse cap-check block `cblk`: `(l.load i64 sb 3)`, `(l.load i64 sb 11)`, `(l.add ln A)`, `(l.ule nx cp)`, `(br ok F G)`.
%% Returns `(vec c-id sb ln cp A f-id g-nm nx ok)` or nil.
% local
xa_air_sbb_match_cap(Cblk, Blkidx, Valtbl, NeedSbP) ->
    Insts = xa_air_blk_insts(Cblk),
    Tm = xa_air_blk_term(Cblk),
    case ((not (al_len(Insts) =:= 4)) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "br"))) of
        true -> nil;
        false ->
            I0 = al_at(Insts, 0),
            I1 = al_at(Insts, 1),
            I2 = al_at(Insts, 2),
            I3 = al_at(Insts, 3),
            A0 = xa_air_inst_args(I0),
            A1 = xa_air_inst_args(I1),
            A2 = xa_air_inst_args(I2),
            A3 = xa_air_inst_args(I3),
            D0 = xa_air_inst_dsts(I0),
            D1 = xa_air_inst_dsts(I1),
            D2 = xa_air_inst_dsts(I2),
            D3 = xa_air_inst_dsts(I3),
            Tas = xa_air_term_args(Tm),
            case (not ((al_str(xa_air_inst_op(I0)) =:= "l.load") andalso
                (al_str(xa_air_inst_op(I1)) =:= "l.load") andalso
                (al_str(xa_air_inst_op(I2)) =:= "l.add") andalso
                (al_str(xa_air_inst_op(I3)) =:= "l.ule") andalso
                (is_list(D0) andalso D0 =/= []) andalso
                (is_list(D1) andalso D1 =/= []) andalso
                (is_list(D2) andalso D2 =/= []) andalso
                (is_list(D3) andalso D3 =/= []) andalso
                (xa_list_len(A0) =:= 3) andalso
                (xa_list_len(A1) =:= 3) andalso
                (xa_list_len(A2) =:= 2) andalso
                (xa_list_len(A3) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, A0)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, A0))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(0, A1)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, A1))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, A0)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A0)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A0)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(1, A1)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, A1)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, A1)) =:= 11) andalso
                (xa_air_v_op_arg1(al_nth(1, A0)) =:= xa_air_v_op_arg1(al_nth(1, A1))) andalso
                ((not al_truthy(NeedSbP)) orelse
                    al_truthy(xa_air_sbb_strbuf_p(xa_air_v_op_arg1(al_nth(1, A0)), Valtbl))) andalso
                (xa_air_v_op_tag(al_nth(0, A2)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A2)) =:= xa_air_v_dst_name(al_car(D0))) andalso
                (xa_air_v_op_tag(al_nth(1, A2)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, A2))) andalso
                (xa_air_v_op_tag(al_nth(0, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, A3)) =:= xa_air_v_dst_name(al_car(D2))) andalso
                (xa_air_v_op_tag(al_nth(1, A3)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, A3)) =:= xa_air_v_dst_name(al_car(D1))) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Tas)) =:= xa_air_v_dst_name(al_car(D3))) andalso
                (xa_air_v_op_tag(al_nth(1, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(1, Tas))) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas))))) of
                true -> nil;
                false ->
                    Fid = maps:get(xa_air_v_op_arg1(al_nth(1, Tas)), Blkidx, nil),
                    A = xa_air_v_op_arg1(al_nth(1, A2)),
                    case ((not (Fid =:= nil orelse Fid =:= [])) andalso (A >= 1) andalso (A =< 8)) of
                        true ->
                            al_vec([
                                xa_air_blk_id(Cblk),
                                xa_air_v_op_arg1(al_nth(1, A0)),
                                xa_air_v_dst_name(al_car(D0)),
                                xa_air_v_dst_name(al_car(D1)),
                                A,
                                Fid,
                                xa_air_v_op_arg1(al_nth(2, Tas)),
                                xa_air_v_dst_name(al_car(D2)),
                                xa_air_v_dst_name(al_car(D3))
                            ]);
                        false -> nil
                    end
            end
    end.

%% True when `v` has an immutable `(kind string)` fact in `valtbl` (cannot alias any mutable `!strbuf`).
% local
xa_air_sbb_imm_str_p(V, Valtbl) ->
    xa_air_opt_licm_str_kind_p(xa_air_v_val_facts(V, Valtbl)).

%% True when instruction `ins` uses no variable in `forbid` (map `name -> t`).
% local
xa_air_sbb_uses_none_p(As, Forbid) ->
    case (As =:= nil orelse As =:= []) of
        true -> true;
        false -> case ((xa_air_v_op_tag(al_car(As)) =:= var) andalso
            maps:is_key(xa_air_v_op_arg1(al_car(As)), Forbid)) of
            true -> nil;
            false -> xa_air_sbb_uses_none_p(al_cdr(As), Forbid)
        end
    end.

%% Parse fast-store block `fblk` matching `cap`: pure prep insts (never reading `sb`, `cap`'s defs `{ln, cp, nx, ok}`,
%% or `extra-forb`) + `(l.storex T sb ln 1 19 val)` + `ln1 = (l.add ln W)` + `(l.store i64 sb 3 ln1)` + `(jump J sb [(i 1)])`.
% local
xa_air_sbb_match_fast(Fblk, Cap, Blkidx, Valtbl, ExtraForb) ->
    Sb = al_at(Cap, 1),
    Ln = al_at(Cap, 2),
    F0 = case (ExtraForb =:= nil orelse ExtraForb =:= []) of
        true -> #{};
        false -> ExtraForb
    end,
    Forb = al_put(al_put(al_put(al_put(al_put(F0, Sb, true), Ln, true), al_at(Cap, 3), true), al_at(Cap, 7), true), al_at(Cap, 8), true),
    Insts = xa_air_blk_insts(Fblk),
    N = al_len(Insts),
    Tm = xa_air_blk_term(Fblk),
    case ((N < 3) orelse
        (Tm =:= nil orelse Tm =:= []) orelse
        (not (al_str(xa_air_term_op(Tm)) =:= "jump"))) of
        true -> nil;
        false ->
            Sx = al_at(Insts, al_wrap((N - 3))),
            Ad = al_at(Insts, al_wrap((N - 2))),
            St = al_at(Insts, al_wrap((N - 1))),
            Sxa = xa_air_inst_args(Sx),
            Ada = xa_air_inst_args(Ad),
            Sta = xa_air_inst_args(St),
            Add = xa_air_inst_dsts(Ad),
            Tas = xa_air_term_args(Tm),
            Jref = case ((is_list(Tas) andalso Tas =/= []) andalso
                al_null(al_cdr(Tas)) andalso
                (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref')) of
                true -> al_car(Tas);
                false -> nil
            end,
            Jargs = case (Jref =:= nil orelse Jref =:= []) of
                true -> nil;
                false -> xa_air_v_op_arg2(Jref)
            end,
            Jn = xa_list_len(Jargs),
            case (not ((al_str(xa_air_inst_op(Sx)) =:= "l.storex") andalso
                (xa_list_len(Sxa) =:= 6) andalso
                (xa_air_v_op_tag(al_nth(1, Sxa)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Sxa)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, Sxa)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(2, Sxa)) =:= Ln) andalso
                (xa_air_v_op_tag(al_nth(3, Sxa)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(3, Sxa)) =:= 1) andalso
                (xa_air_v_op_tag(al_nth(4, Sxa)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(4, Sxa)) =:= 19) andalso
                al_truthy(xa_air_sbb_uses_none_p([al_nth(5, Sxa)], Forb)) andalso
                (al_str(xa_air_inst_op(Ad)) =:= "l.add") andalso
                (is_list(Add) andalso Add =/= []) andalso
                (xa_list_len(Ada) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, Ada)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Ada)) =:= Ln) andalso
                (xa_air_v_op_tag(al_nth(1, Ada)) =:= 'imm-i') andalso
                is_number(xa_air_v_op_arg1(al_nth(1, Ada))) andalso
                (al_str(xa_air_inst_op(St)) =:= "l.store") andalso
                (xa_list_len(Sta) =:= 4) andalso
                (xa_air_v_op_tag(al_nth(0, Sta)) =:= 'imm-type') andalso
                (al_str(xa_air_v_op_arg1(al_nth(0, Sta))) =:= "i64") andalso
                (xa_air_v_op_tag(al_nth(1, Sta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(1, Sta)) =:= Sb) andalso
                (xa_air_v_op_tag(al_nth(2, Sta)) =:= 'imm-i') andalso
                (xa_air_v_op_arg1(al_nth(2, Sta)) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(3, Sta)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(3, Sta)) =:= xa_air_v_dst_name(al_car(Add))) andalso
                (not (Jref =:= nil orelse Jref =:= [])) andalso
                ((Jn =:= 1) orelse (Jn =:= 2)) andalso
                (xa_air_v_op_tag(al_nth(0, Jargs)) =:= var) andalso
                (xa_air_v_op_arg1(al_nth(0, Jargs)) =:= Sb) andalso
                ((Jn =:= 1) orelse
                    ((xa_air_v_op_tag(al_nth(1, Jargs)) =:= 'imm-i') andalso
                        (xa_air_v_op_arg1(al_nth(1, Jargs)) =:= 1))) andalso
                al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, al_wrap((N - 3)), Forb, Valtbl)))) of
                true -> nil;
                false ->
                    Jid = maps:get(xa_air_v_op_arg1(Jref), Blkidx, nil),
                    W = xa_air_v_op_arg1(al_nth(1, Ada)),
                    case ((not (Jid =:= nil orelse Jid =:= [])) andalso (W >= 1) andalso (W =< 8)) of
                        true ->
                            al_vec([
                                lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 3)), nil)),
                                Sx,
                                W,
                                Jid,
                                (Jn =:= 2),
                                Tm,
                                xa_air_v_dst_name(al_car(Add))
                            ]);
                        false -> nil
                    end
            end
    end.

%% True when every instruction in `insts[i..n)` is pure (or an `l.loadx` on an immutable `(kind string)` container
%% that can never alias a mutable `!strbuf`) and never references any variable in `forbid`.
% local
% -spec xa_air_sbb_pure_slice_p(list(), integer(), integer(), any(), any()) -> any().
xa_air_sbb_pure_slice_p(Insts, I, N, Forbid, Valtbl) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            OkOp = case ((Op =:= "l.add") orelse
                (Op =:= "l.sub") orelse
                (Op =:= "l.mul") orelse
                (Op =:= "l.and") orelse
                (Op =:= "l.or") orelse
                (Op =:= "l.xor") orelse
                (Op =:= "l.shl") orelse
                (Op =:= "l.shr") orelse
                (Op =:= "l.sar") orelse
                (Op =:= "l.zext") orelse
                (Op =:= "l.sext") orelse
                (Op =:= "l.trunc") orelse
                (Op =:= "l.bswap") orelse
                (Op =:= "l.val.bits") orelse
                (Op =:= "l.fix.word") orelse
                (Op =:= "h.const")) of
                true -> true;
                false -> case ((Op =:= "l.loadx") andalso
                    (is_list(As) andalso As =/= []) andalso
                    al_pairp(al_cdr(As)) andalso
                    (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                    (not al_truthy(xa_air_opt_licm_tag_p(xa_air_inst_attrs(Ins), "volatile"))) andalso
                    al_truthy(xa_air_sbb_imm_str_p(xa_air_v_op_arg1(al_nth(1, As)), Valtbl))) of
                    true -> true;
                    false -> nil
                end
            end,
            case (al_truthy(OkOp) andalso al_truthy(xa_air_sbb_uses_none_p(As, Forbid))) of
                true -> xa_air_sbb_pure_slice_p(Insts, al_wrap((I + 1)), N, Forbid, Valtbl);
                false -> nil
            end
    end.

%% Check if join block `jblk` (entered with `(sb [1])`) runs only pure / immutable-string work and ends by branching/jumping
%% to the next cap-check block `c2-id` on `sb-p`. Returns `(list j-id sb-p body-insts c2-id pwf-eq-or-nil)` or nil.
% local
xa_air_sbb_match_join(Jblk, PwfP, Blkidx, Valtbl, ExtraForb) ->
    Ps = xa_air_blk_params(Jblk),
    Insts = xa_air_blk_insts(Jblk),
    N = al_len(Insts),
    Tm = xa_air_blk_term(Jblk),
    case ((Tm =:= nil orelse Tm =:= []) orelse
        (not (xa_list_len(Ps) =:= case al_truthy(PwfP) of
            true -> 2;
            false -> 1
        end))) of
        true -> nil;
        false ->
            SbP = xa_air_v_dst_name(al_nth(0, Ps)),
            PwfNm = case al_truthy(PwfP) of
                true -> xa_air_v_dst_name(al_nth(1, Ps));
                false -> nil
            end,
            F0 = case (ExtraForb =:= nil orelse ExtraForb =:= []) of
                true -> #{};
                false -> ExtraForb
            end,
            Forb = case (PwfNm =:= nil orelse PwfNm =:= []) of
                true -> al_put(F0, SbP, true);
                false -> al_put(al_put(F0, SbP, true), PwfNm, true)
            end,
            Top = al_str(xa_air_term_op(Tm)),
            Tas = xa_air_term_args(Tm),
            case (al_truthy(PwfP) andalso
                (Top =:= "br") andalso
                (N >= 1) andalso
                (xa_list_len(Tas) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, Tas)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(2, Tas)) =:= 'blk-ref') andalso
                al_null(xa_air_v_op_arg2(al_nth(2, Tas)))) of
                true -> Last = al_at(Insts, al_wrap((N - 1))),
                La = xa_air_inst_args(Last),
                Ld = xa_air_inst_dsts(Last),
                C2id = maps:get(xa_air_v_op_arg1(al_nth(2, Tas)), Blkidx, nil),
                case ((not (C2id =:= nil orelse C2id =:= [])) andalso
                    (al_str(xa_air_inst_op(Last)) =:= "l.eq") andalso
                    (is_list(Ld) andalso Ld =/= []) andalso
                    (xa_air_v_dst_name(al_car(Ld)) =:= xa_air_v_op_arg1(al_nth(0, Tas))) andalso
                    (xa_list_len(La) =:= 2) andalso
                    (xa_air_v_op_tag(al_nth(0, La)) =:= var) andalso
                    (xa_air_v_op_arg1(al_nth(0, La)) =:= PwfNm) andalso
                    (xa_air_v_op_tag(al_nth(1, La)) =:= 'imm-i') andalso
                    (xa_air_v_op_arg1(al_nth(1, La)) =:= 0) andalso
                    al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, al_wrap((N - 1)), Forb, Valtbl))) of
                    true ->
                        [
                            xa_air_blk_id(Jblk),
                            SbP,
                            lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, al_wrap((N - 1)), nil)),
                            C2id,
                            xa_air_v_dst_name(al_car(Ld)),
                            PwfNm
                        ];
                    false -> nil
                end;
                false -> case ((Top =:= "jump") andalso
                    (xa_list_len(Tas) =:= 1) andalso
                    (xa_air_v_op_tag(al_car(Tas)) =:= 'blk-ref') andalso
                    al_null(xa_air_v_op_arg2(al_car(Tas))) andalso
                    al_truthy(xa_air_sbb_pure_slice_p(Insts, 0, N, Forb, Valtbl))) of
                    true -> C2id_1 = maps:get(xa_air_v_op_arg1(al_car(Tas)), Blkidx, nil),
                    case (C2id_1 =:= nil orelse C2id_1 =:= []) of
                        true -> nil;
                        false ->
                            [
                                xa_air_blk_id(Jblk),
                                SbP,
                                lists:reverse(xa_air_opt_gvn_prefix(Insts, 0, N, nil)),
                                C2id_1,
                                nil,
                                PwfNm
                            ]
                    end;
                    false -> nil
                end
            end
    end.

%% Collect a chain of `strbuf-push-*!` sites starting at `c0-id`: list of `(list cap-v fast-v join-or-nil)` (max 16).
% local
% -spec xa_air_sbb_chain(any(), any(), any(), any(), any(), any(), any(), any(), integer(), any()) -> any().
xa_air_sbb_chain(Cid, ExpSb, Blocks, Blkidx, PredCnt, Valtbl, Cforb, Seen, Rem, Acc) ->
    case ((Rem =< 0) orelse maps:is_key(Cid, Seen)) of
        true -> lists:reverse(Acc);
        false ->
            Cap = xa_air_sbb_match_cap(al_at(Blocks, Cid), Blkidx, Valtbl, (ExpSb =:= nil orelse ExpSb =:= [])),
            case ((Cap =:= nil orelse Cap =:= []) orelse
                ((not (ExpSb =:= nil orelse ExpSb =:= [])) andalso (not (al_at(Cap, 1) =:= ExpSb)))) of
                true -> lists:reverse(Acc);
                false ->
                    Fid = al_at(Cap, 5),
                    Cf1 = al_put(al_put(case (Cforb =:= nil orelse Cforb =:= []) of
    true -> #{};
    false -> Cforb
end, al_at(Cap, 7), true), al_at(Cap, 8), true),
                    Cf2 = case (ExpSb =:= nil orelse ExpSb =:= []) of
                        true -> Cf1;
                        false -> al_put(al_put(Cf1, al_at(Cap, 2), true), al_at(Cap, 3), true)
                    end,
                    Fst = case (maps:get(Fid, PredCnt, nil) =:= 1) of
                        true -> xa_air_sbb_match_fast(al_at(Blocks, Fid), Cap, Blkidx, Valtbl, Cf2);
                        false -> nil
                    end,
                    case (Fst =:= nil orelse Fst =:= []) of
                        true -> lists:reverse(Acc);
                        false ->
                            Jid = al_at(Fst, 3),
                            Cf3 = al_put(Cf2, al_at(Fst, 6), true),
                            Jn = case (Rem > 1) of
                                true -> xa_air_sbb_match_join(al_at(Blocks, Jid), al_at(Fst, 4), Blkidx, Valtbl, Cf3);
                                false -> nil
                            end,
                            case (Jn =:= nil orelse Jn =:= []) of
                                true -> lists:reverse(al_cons([Cap, Fst, nil], Acc));
                                false ->
                                    C2 = al_nth(3, Jn),
                                    case al_null(xa_air_sbb_match_cap(al_at(Blocks, C2), Blkidx, Valtbl, nil)) of
                                        true -> lists:reverse(al_cons([Cap, Fst, nil], Acc));
                                        false ->
                                            xa_air_sbb_chain(
                                                C2,
                                                al_nth(1, Jn),
                                                Blocks,
                                                Blkidx,
                                                PredCnt,
                                                Valtbl,
                                                Cf3,
                                                al_put(Seen, Cid, true),
                                                al_wrap((Rem - 1)),
                                                al_cons([Cap, Fst, Jn], Acc)
                                            )
                                    end
                            end
                    end
            end
    end.

%% Add all defs from instruction list `is` into set `m`.
% local
xa_air_sbb_add_defs(Is, M) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> M;
        false ->
            Ds = xa_air_inst_dsts(al_car(Is)),
            xa_air_sbb_add_defs(
                al_cdr(Is),
                case (is_list(Ds) andalso Ds =/= []) of
                    true -> al_put(M, xa_air_v_dst_name(al_car(Ds)), true);
                    false -> M
                end
            )
    end.

%% Collect internal block IDs (`F_j`, intermediate `J_j`, and bypassed `C_{j+1}`/`G_{j+1}`/`pwf-cold` blocks strictly
%% before `J_k`) and internal defined SSA vars of chain `ch`.
% local
% -spec xa_air_sbb_add_cold(any(), any(), any(), integer()) -> any().
xa_air_sbb_add_cold(Blk, Blkidx, Bset, Depth) ->
    case ((Depth =< 0) orelse (Blk =:= nil orelse Blk =:= [])) of
        true -> Bset;
        false ->
            Id = xa_air_blk_id(Blk),
            case maps:is_key(Id, Bset) of
                true -> Bset;
                false ->
                    B1 = al_put(Bset, Id, true),
                    Tm = xa_air_blk_term(Blk),
                    Op = case (Tm =:= nil orelse Tm =:= []) of
                        true -> "";
                        false -> al_str(xa_air_term_op(Tm))
                    end,
                    Tas = case (Tm =:= nil orelse Tm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Tm)
                    end,
                    case (((Op =:= "jump") orelse (Op =:= "br")) andalso (is_list(Tas) andalso Tas =/= [])) of
                        true -> xa_air_sbb_add_cold_refs(Tas, Blkidx, B1, al_wrap((Depth - 1)));
                        false -> B1
                    end
            end
    end.

% local
% -spec xa_air_sbb_add_cold_refs(any(), any(), any(), integer()) -> any().
xa_air_sbb_add_cold_refs(Tas, Blkidx, Bset, Depth) ->
    case (Tas =:= nil orelse Tas =:= []) of
        true -> Bset;
        false ->
            A = al_car(Tas),
            Tid = case (xa_air_v_op_tag(A) =:= 'blk-ref') of
                true -> maps:get(xa_air_v_op_arg1(A), Blkidx, nil);
                false -> nil
            end,
            xa_air_sbb_add_cold_refs(
                al_cdr(Tas),
                Blkidx,
                case ((Tid =:= nil orelse Tid =:= []) orelse maps:is_key(Tid, Bset)) of
                    true -> Bset;
                    false -> al_put(Bset, Tid, true)
                end,
                Depth
            )
    end.

% local
xa_air_sbb_chain_sets(Ch, Blocks, Blkidx, Bset, Dset, FirstP) ->
    case (Ch =:= nil orelse Ch =:= []) of
        true -> al_cons(Bset, Dset);
        false ->
            E = al_car(Ch),
            Cap = al_nth(0, E),
            Fst = al_nth(1, E),
            Jn = al_nth(2, E),
            B1 = al_put(Bset, al_at(Cap, 5), true),
            D0 = al_put(al_put(al_put(Dset, al_at(Fst, 6), true), al_at(Cap, 7), true), al_at(Cap, 8), true),
            D0b = case al_truthy(FirstP) of
                true -> D0;
                false -> al_put(al_put(D0, al_at(Cap, 2), true), al_at(Cap, 3), true)
            end,
            D1 = xa_air_sbb_add_defs(al_at(Fst, 0), D0b),
            case ((Jn =:= nil orelse Jn =:= []) orelse al_null(al_cdr(Ch))) of
                true -> xa_air_sbb_chain_sets(al_cdr(Ch), Blocks, Blkidx, B1, D1, nil);
                false ->
                    Jid = al_nth(0, Jn),
                    Jblk = al_at(Blocks, Jid),
                    Jtm = xa_air_blk_term(Jblk),
                    Jtas = case (Jtm =:= nil orelse Jtm =:= []) of
                        true -> nil;
                        false -> xa_air_term_args(Jtm)
                    end,
                    PwfId = case ((al_str(xa_air_term_op(Jtm)) =:= "br") andalso
                        (xa_list_len(Jtas) =:= 3) andalso
                        (xa_air_v_op_tag(al_nth(1, Jtas)) =:= 'blk-ref')) of
                        true -> maps:get(xa_air_v_op_arg1(al_nth(1, Jtas)), Blkidx, nil);
                        false -> nil
                    end,
                    C2 = al_nth(0, al_car(al_cdr(Ch))),
                    C2id = al_at(C2, 0),
                    G2id = maps:get(al_at(C2, 6), Blkidx, nil),
                    B2 = al_put(al_put(B1, Jid, true), C2id, true),
                    B3 = case (G2id =:= nil orelse G2id =:= []) of
                        true -> B2;
                        false -> al_put(B2, G2id, true)
                    end,
                    B4 = case (PwfId =:= nil orelse PwfId =:= []) of
                        true -> B3;
                        false -> xa_air_sbb_add_cold(al_at(Blocks, PwfId), Blkidx, B3, 2)
                    end,
                    Peq = al_nth(4, Jn),
                    Pnm = al_nth(5, Jn),
                    D1b = al_put(D1, al_nth(1, Jn), true),
                    D1c = case (Pnm =:= nil orelse Pnm =:= []) of
                        true -> D1b;
                        false -> al_put(D1b, Pnm, true)
                    end,
                    D2 = xa_air_sbb_add_defs(
                        al_nth(2, Jn),
                        case (Peq =:= nil orelse Peq =:= []) of
                            true -> D1c;
                            false -> al_put(D1c, Peq, true)
                        end
                    ),
                    xa_air_sbb_chain_sets(al_cdr(Ch), Blocks, Blkidx, B4, D2, nil)
            end
    end.

%% Clone instruction list `is` with fresh `valtbl`-checked destination names and operand map `vm`; returns `(list rev-insts vm1 taken1)`.
% local
xa_air_sbb_clone_insts(Is, Pfx, Vm, Valtbl, Taken, Acc) ->
    case (Is =:= nil orelse Is =:= []) of
        true -> [Acc, Vm, Taken];
        false ->
            Ins = al_car(Is),
            Ds = xa_air_inst_dsts(Ins),
            Nargs = xa_air_opt_subst_ops(xa_air_inst_args(Ins), Vm, nil),
            HasD = ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))),
            Onm = case al_truthy(HasD) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            Nnm = case al_truthy(HasD) of
                true -> xa_air_opt_loop_fresh_blk((Pfx ++ Onm), "_", 0, Valtbl, Taken);
                false -> nil
            end,
            Tk1 = case al_truthy(HasD) of
                true -> al_put(Taken, Nnm, true);
                false -> Taken
            end,
            Nds = case al_truthy(HasD) of
                true -> [[Nnm, xa_air_v_dst_type(al_car(Ds))]];
                false -> Ds
            end,
            Nins = xa_air_mk_inst(
                Nds,
                xa_air_inst_op(Ins),
                Nargs,
                xa_air_inst_facts(Ins),
                xa_air_inst_src(Ins),
                xa_air_inst_attrs(Ins)
            ),
            xa_air_sbb_clone_insts(
                al_cdr(Is),
                Pfx,
                case al_truthy(HasD) of
                    true -> al_put(Vm, Onm, [var, Nnm]);
                    false -> Vm
                end,
                Valtbl,
                Tk1,
                al_cons(Nins, Acc)
            )
    end.

%% Build fused block instructions for chain `ch` using base `(sb, ln)` and byte offset `off`; returns `(vec rev-insts off need last-term taken)`.
% local
% -spec xa_air_sbb_build_body(any(), any(), any(), integer(), integer(), any(), any(), any(), any(), any()) -> any().
xa_air_sbb_build_body(Ch, Sb, Ln, Off, Need, Pfx, Vm, Valtbl, Taken, Acc) ->
    E = al_car(Ch),
    Cap = al_nth(0, E),
    Fst = al_nth(1, E),
    Jn = al_nth(2, E),
    Cl1 = xa_air_sbb_clone_insts(al_at(Fst, 0), Pfx, Vm, Valtbl, Taken, Acc),
    Vm1 = al_nth(1, Cl1),
    Tk1 = al_nth(2, Cl1),
    Sx = al_at(Fst, 1),
    Sxa = xa_air_inst_args(Sx),
    Vop = al_car(xa_air_opt_subst_ops([al_nth(5, Sxa)], Vm1, nil)),
    Nsx = xa_air_mk_inst(
        nil,
        "l.storex",
        [al_nth(0, Sxa), [var, Sb], [var, Ln], ['imm-i', 1], ['imm-i', al_wrap((19 + Off))], Vop],
        xa_air_inst_facts(Sx),
        xa_air_inst_src(Sx),
        xa_air_inst_attrs(Sx)
    ),
    A = al_at(Cap, 4),
    W = al_at(Fst, 2),
    Need1 = begin
        C = al_wrap((Off + A)),
        case (C > Need) of
            true -> C;
            false -> Need
        end
    end,
    Off1 = al_wrap((Off + W)),
    Acc1 = al_cons(Nsx, al_nth(0, Cl1)),
    case al_null(al_cdr(Ch)) of
        true ->
            LnEnd = xa_air_opt_loop_fresh_blk((Pfx ++ "ln_end"), "_", 0, Valtbl, Tk1),
            Tk2 = al_put(Tk1, LnEnd, true),
            Iad = xa_air_mk_inst([[LnEnd, "i64"]], "l.add", [[var, Ln], ['imm-i', Off1]], nil, nil, nil),
            Ist = xa_air_mk_inst(
                nil,
                "l.store",
                [['imm-type', "i64"], [var, Sb], ['imm-i', 3], [var, LnEnd]],
                nil,
                nil,
                nil
            ),
            Ltm = al_at(Fst, 5),
            Jref = al_car(xa_air_term_args(Ltm)),
            Njargs = xa_air_opt_subst_ops(xa_air_v_op_arg2(Jref), Vm1, nil),
            Ntm = xa_air_mk_term(
                "jump",
                [['blk-ref', xa_air_v_op_arg1(Jref), Njargs]],
                xa_air_term_src(Ltm),
                xa_air_term_attrs(Ltm)
            ),
            al_vec([[Ist | al_cons(Iad, Acc1)], Off1, Need1, Ntm, Tk2]);
        false ->
            Vm2 = al_put(Vm1, al_nth(1, Jn), [var, Sb]),
            Cl2 = xa_air_sbb_clone_insts(al_nth(2, Jn), Pfx, Vm2, Valtbl, Tk1, Acc1),
            xa_air_sbb_build_body(
                al_cdr(Ch),
                Sb,
                Ln,
                Off1,
                Need1,
                Pfx,
                al_nth(1, Cl2),
                Valtbl,
                al_nth(2, Cl2),
                al_nth(0, Cl2)
            )
    end.

%% Walk blocks `b..nb-1`, fusing every qualifying `strbuf-push-*!` chain of length >= 2.
% local
% -spec xa_air_sbb_scan(list(), integer(), integer(), any(), any(), any(), any(), any(), any(), any(), integer()) -> any().
xa_air_sbb_scan(Blocks, B, Nb, Blkidx, PredCnt, Valtbl, Taken, SkipM, Edits, Extra, Seq) ->
    case (B >= Nb) of
        true -> [Edits, lists:reverse(Extra)];
        false -> case maps:is_key(B, SkipM) of
            true -> xa_air_sbb_scan(
                Blocks,
                al_wrap((B + 1)),
                Nb,
                Blkidx,
                PredCnt,
                Valtbl,
                Taken,
                SkipM,
                Edits,
                Extra,
                Seq
            );
            false -> Ch = xa_air_sbb_chain(B, nil, Blocks, Blkidx, PredCnt, Valtbl, nil, #{}, 16, nil),
            case (xa_list_len(Ch) < 2) of
                true ->
                    xa_air_sbb_scan(
                        Blocks,
                        al_wrap((B + 1)),
                        Nb,
                        Blkidx,
                        PredCnt,
                        Valtbl,
                        Taken,
                        SkipM,
                        Edits,
                        Extra,
                        Seq
                    );
                false ->
                    LastJid = al_at(al_nth(1, al_car(lists:reverse(Ch))), 3),
                    Sets = xa_air_sbb_chain_sets(Ch, Blocks, Blkidx, al_put(#{}, B, true), #{}, true),
                    Bset = maps:remove(LastJid, al_car(Sets)),
                    case (not al_truthy(xa_air_sbb_no_escape_p(Blocks, 0, Nb, Bset, al_cdr(Sets)))) of
                        true ->
                            xa_air_sbb_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                Valtbl,
                                Taken,
                                SkipM,
                                Edits,
                                Extra,
                                Seq
                            );
                        false ->
                            C0 = al_nth(0, al_car(Ch)),
                            Sb = al_at(C0, 1),
                            Ln = al_at(C0, 2),
                            Cp = al_at(C0, 3),
                            Cblk = al_at(Blocks, B),
                            Cinsts = xa_air_blk_insts(Cblk),
                            Pfx = (xa_air_opt_loop_fresh_blk("sbb", "_", Seq, Valtbl, Taken) ++ "_"),
                            BfNm = xa_air_opt_loop_fresh_blk("sbb_f", "", Seq, Blkidx, Taken),
                            BsNm = xa_air_opt_loop_fresh_blk("sbb_s", "", Seq, Blkidx, al_put(Taken, BfNm, true)),
                            Tk2 = al_put(al_put(Taken, BfNm, true), BsNm, true),
                            Bd = xa_air_sbb_build_body(Ch, Sb, Ln, 0, 0, Pfx, #{}, Valtbl, Tk2, nil),
                            Need = al_at(Bd, 2),
                            Tk3 = al_at(Bd, 4),
                            LeNm = xa_air_opt_loop_fresh_blk((Pfx ++ "le"), "_", 0, Valtbl, Tk3),
                            RmNm = xa_air_opt_loop_fresh_blk((Pfx ++ "rm"), "_", 0, Valtbl, al_put(Tk3, LeNm, true)),
                            OkNm = xa_air_opt_loop_fresh_blk(
                                (Pfx ++ "ok"),
                                "_",
                                0,
                                Valtbl,
                                al_put(al_put(Tk3, LeNm, true), RmNm, true)
                            ),
                            C1Nm = xa_air_opt_loop_fresh_blk(
                                "sbb_c",
                                "",
                                Seq,
                                Blkidx,
                                al_put(al_put(al_put(Tk3, LeNm, true), RmNm, true), OkNm, true)
                            ),
                            Tk4 = al_put(al_put(al_put(al_put(Tk3, LeNm, true), RmNm, true), OkNm, true), C1Nm, true),
                            NcInsts = xa_air_list_to_vec(
                                [
                                    al_at(Cinsts, 0),
                                    al_at(Cinsts, 1),
                                    xa_air_mk_inst([[LeNm, "b1"]], "l.ule", [[var, Ln], [var, Cp]], nil, nil, nil)
                                ]
                            ),
                            NcBlk = xa_air_mk_blk(
                                B,
                                xa_air_blk_name(Cblk),
                                xa_air_blk_params(Cblk),
                                NcInsts,
                                xa_air_mk_term("br", [[var, LeNm], ['blk-ref', C1Nm, nil], ['blk-ref', BsNm, nil]], nil, nil),
                                xa_air_blk_attrs(Cblk)
                            ),
                            C1Blk = xa_air_mk_blk(
                                -1,
                                C1Nm,
                                nil,
                                xa_air_list_to_vec(
                                    [
                                        xa_air_mk_inst([[RmNm, "i64"]], "l.sub", [[var, Cp], [var, Ln]], nil, nil, nil),
                                        xa_air_mk_inst([[OkNm, "b1"]], "l.ule", [['imm-i', Need], [var, RmNm]], nil, nil, nil)
                                    ]
                                ),
                                xa_air_mk_term("br", [[var, OkNm], ['blk-ref', BfNm, nil], ['blk-ref', BsNm, nil]], nil, nil),
                                nil
                            ),
                            BfBlk = xa_air_mk_blk(-1, BfNm, nil, xa_air_list_to_vec(lists:reverse(al_at(Bd, 0))), al_at(Bd, 3), nil),
                            BsBlk = xa_air_mk_blk(
                                -1,
                                BsNm,
                                nil,
                                xa_air_list_to_vec([al_at(Cinsts, 2), al_at(Cinsts, 3)]),
                                xa_air_blk_term(Cblk),
                                ["cold"]
                            ),
                            Skip1 = xa_air_sbb_mark_chain(Ch, SkipM),
                            xa_air_sbb_scan(
                                Blocks,
                                al_wrap((B + 1)),
                                Nb,
                                Blkidx,
                                PredCnt,
                                Valtbl,
                                Tk4,
                                Skip1,
                                al_put(Edits, B, NcBlk),
                                [BsBlk | [BfBlk | al_cons(C1Blk, Extra)]],
                                al_wrap((Seq + 1))
                            )
                    end
            end
        end
    end.

% local
xa_air_sbb_mark_chain(Ch, M) ->
    case (Ch =:= nil orelse Ch =:= []) of
        true -> M;
        false -> xa_air_sbb_mark_chain(al_cdr(Ch), al_put(M, al_at(al_nth(0, al_car(Ch)), 0), true))
    end.

%% Public entry: Coalesce straight-line `strbuf-push-*!` chains on `-O2` functions.
xa_air_opt_sb_batch_fn(Fn) ->
    Attrs = xa_air_fn_attrs(Fn),
    Blocks = xa_air_fn_blocks(Fn),
    Nb = al_len(Blocks),
    case ((Nb < 6) orelse
        al_truthy(xa_air_v_has_attr_p(Attrs, "opt-size")) orelse
        (not al_truthy(xa_air_opt_loop_enabled_p(Fn)))) of
        true -> xa_air_opt_sar3_cancel_fn(Fn);
        false ->
            Blkidx = xa_air_fn_blkidx(Fn),
            Valtbl = xa_air_fn_valtbl(Fn),
            PredCnt = xa_air_opt_l_dp_pred_counts(Blocks, 0, Nb, Blkidx, #{}),
            Res = xa_air_sbb_scan(Blocks, 0, Nb, Blkidx, PredCnt, Valtbl, #{}, #{}, #{}, nil, 0),
            Edits = al_nth(0, Res),
            Extra = al_nth(1, Res),
            case (Extra =:= nil orelse Extra =:= []) of
                true -> xa_air_opt_sar3_cancel_fn(Fn);
                false ->
                    Merged = xa_air_opt_h_merge_blks(Blocks, 0, Nb, Edits, nil),
                    xa_air_opt_sar3_cancel_fn(xa_air_opt_dce_fn(xa_air_opt_rebuild_fn(Fn, xa_air_opt_l_append_blks(Merged, 0, Nb, Extra, nil))))
            end
    end.

%% Build a 3-site PWF chain AIR-L fixture whose intermediate join `j1` loads `(len-of vj1)` so chain fusion clones it.
% local
xa_air_opt_r496_pwf_src() ->
    ("(air-module r496_pwf (func f ((v0 val ((kind u8-vec))) (x val (fix))) -> (val) (attrs (effects read write alloc move hp trap div) loop-opt)\n" ++ "  (block h1 ((v0 val ((kind u8-vec))) (x val (fix)))\n" ++ "    (= (sb1 i64) (l.tc.load (type i64) (sym sandbox))) (= (c1 b1) (l.ne sb1 (i 2))) (br c1 w1 f1))\n" ++ "  (block w1 () (= (b1 i64) (l.val.bits v0)) (= (o1 i64) (l.sub b1 (i 5)))\n" ++ "    (= (ow1 i64) (call.rt (sym rt_w1d_vec_writable) o1)) (= (wc1 b1) (l.ne ow1 (i 0))) (br wc1 p1 f1))\n" ++ "  (block p1 () (= (z1 i8) (l.trunc (type i8) (i 1))) (l.store (type i8) v0 (i 11) z1) (jump j1 v0))\n" ++ "  (block f1 () (attrs cold) (= (r1 val) (call.rt (sym rt_fbip_u8_vec_set) v0 (i 0) x)) (jump j1 r1))\n" ++ "  (block j1 ((vj1 val)) (= (ln1 i64) (l.load (type i64) vj1 (i 3)) (facts (len-of vj1)))\n" ++ "    (= (sb2 i64) (l.tc.load (type i64) (sym sandbox))) (= (c2 b1) (l.ne sb2 (i 2))) (br c2 w2 f2))\n" ++ "  (block w2 () (= (b2 i64) (l.val.bits vj1)) (= (o2 i64) (l.sub b2 (i 5)))\n" ++ "    (= (ow2 i64) (call.rt (sym rt_w1d_vec_writable) o2)) (= (wc2 b1) (l.ne ow2 (i 0))) (br wc2 p2 f2))\n" ++ "  (block p2 () (= (t2 i8) (l.trunc (type i8) ln1)) (l.store (type i8) vj1 (i 12) t2) (jump j2 vj1))\n" ++ "  (block f2 () (attrs cold) (= (r2 val) (call.rt (sym rt_fbip_u8_vec_set) vj1 (i 8) x)) (jump j2 r2))\n" ++ "  (block j2 ((vj2 val)) (= (sb3 i64) (l.tc.load (type i64) (sym sandbox))) (= (c3 b1) (l.ne sb3 (i 2))) (br c3 w3 f3))\n" ++ "  (block w3 () (= (b3 i64) (l.val.bits vj2)) (= (o3 i64) (l.sub b3 (i 5)))\n" ++ "    (= (ow3 i64) (call.rt (sym rt_w1d_vec_writable) o3)) (= (wc3 b1) (l.ne ow3 (i 0))) (br wc3 p3 f3))\n" ++ "  (block p3 () (= (z3 i8) (l.trunc (type i8) (i 3))) (l.store (type i8) vj2 (i 13) z3) (jump j3 vj2))\n" ++ "  (block f3 () (attrs cold) (= (r3 val) (call.rt (sym rt_fbip_u8_vec_set) vj2 (i 16) x)) (jump j3 r3))\n" ++ "  (block j3 ((vj3 val)) (ret vj3))))\n").

%% True when every instruction `len-of` fact in `blocks[b..nb)` references a value present in `vt` and none names `bad`.
% local
xa_air_opt_r496_inst_lenof_ok_p(Blocks, B, Nb, Vt, Bad) ->
    case (B >= Nb) of
        true -> true;
        false ->
            Insts = xa_air_blk_insts(al_at(Blocks, B)),
            Ok = xa_air_opt_r496_insts_lenof_ok_p(Insts, 0, al_len(Insts), Vt, Bad),
            case al_truthy(Ok) of
                true -> xa_air_opt_r496_inst_lenof_ok_p(Blocks, al_wrap((B + 1)), Nb, Vt, Bad);
                false -> nil
            end
    end.

%% Inner loop for `xa-air-opt-r496-inst-lenof-ok-p`.
% local
xa_air_opt_r496_insts_lenof_ok_p(Insts, I, N, Vt, Bad) ->
    case (I >= N) of
        true -> true;
        false ->
            Fs = xa_air_inst_facts(al_at(Insts, I)),
            case al_truthy(xa_air_opt_r496_facts_ok_p(Fs, Vt, Bad)) of
                true -> xa_air_opt_r496_insts_lenof_ok_p(Insts, al_wrap((I + 1)), N, Vt, Bad);
                false -> nil
            end
    end.

%% True when no `("len-of" v)` in `fs` is absent from `vt` or equals `bad`.
% local
xa_air_opt_r496_facts_ok_p(Fs, Vt, Bad) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false -> case (al_pairp(al_car(Fs)) andalso
            (al_str(al_car(al_car(Fs))) =:= "len-of") andalso
            al_pairp(al_cdr(al_car(Fs)))) of
            true -> Vn = al_str(al_nth(1, al_car(Fs))),
            case ((Vn =:= Bad) orelse al_null(maps:get(Vn, Vt, nil))) of
                true -> nil;
                false -> xa_air_opt_r496_facts_ok_p(al_cdr(Fs), Vt, Bad)
            end;
            false -> xa_air_opt_r496_facts_ok_p(al_cdr(Fs), Vt, Bad)
        end
    end.

%% Regressions for 05712de25 AIR passes: (1) dom-prop must not alias raw-struct `vec` across `rt_b_vec_set` into `s104:`/`vl:`,
%% and (2) PWF straight-line store-chain fusion must rewrite `(len-of vj1)` facts on cloned instructions to `v0`.
xa_air_opt_r496_selftest() ->
    SDp = ("(air-module r496_dp (func f ((v val ((kind vec))) (k val (fix)) (x val)) -> (i64)\n" ++ "  (attrs (effects write alloc trap) loop-opt)\n" ++ "  (block e ((v val ((kind vec))) (k val (fix)) (x val))\n" ++ "    (= (v2 val) (call.rt (sym rt_b_vec_set) v k x))\n" ++ "    (= (h2 i64) (l.load (type i64) v2 (i -5))) (= (sub2 i64) (l.and h2 (i 248)))\n" ++ "    (= (c b1) (l.eq sub2 (i 104))) (br c ok bad))\n" ++ "  (block ok () (= (l2 i64) (l.load (type i64) v2 (i 3))) (= (l1 i64) (l.load (type i64) v (i 3)))\n" ++ "    (= (sum i64) (l.add l2 l1)) (ret sum))\n" ++ "  (block bad () (attrs cold) (ret (i 0)))))\n"),
    PDp = xa_air_parse_str(SDp),
    FDp = case al_truthy(xa_air_err_p(PDp)) of
        true -> nil;
        false -> xa_air_opt_l_dom_prop_fn(al_car(xa_air_mod_funcs(al_cdr(PDp))))
    end,
    DpOk = ((not (FDp =:= nil orelse FDp =:= [])) andalso (xa_air_opt_st_count_op(FDp, "l.load") =:= 3)),
    PPw = xa_air_parse_str(xa_air_opt_r496_pwf_src()),
    MPw = case al_truthy(xa_air_err_p(PPw)) of
        true -> nil;
        false -> al_cdr(PPw)
    end,
    FPw0 = case (MPw =:= nil orelse MPw =:= []) of
        true -> nil;
        false -> al_car(xa_air_mod_funcs(MPw))
    end,
    FPw = case (FPw0 =:= nil orelse FPw0 =:= []) of
        true -> nil;
        false -> xa_air_pwf_run(FPw0, xa_air_fn_blocks(FPw0), al_len(xa_air_fn_blocks(FPw0)), #{})
    end,
    P1Blk = case (FPw =:= nil orelse FPw =:= []) of
        true -> nil;
        false -> xa_air_opt_st_blk_named_like(FPw, "p1")
    end,
    VrPw = case (FPw =:= nil orelse FPw =:= []) of
        true -> nil;
        false -> xa_air_verify_mod_opts(xa_air_mk_mod("r496_pwf", nil, [FPw], nil), true)
    end,
    PwOk = case (not (FPw =:= nil orelse FPw =:= [])) of
        true ->
            case (not (P1Blk =:= nil orelse P1Blk =:= [])) of
                true ->
                    case (al_len(xa_air_blk_insts(P1Blk)) >= 4) of
                        true ->
                            case al_truthy(xa_air_opt_r496_inst_lenof_ok_p(al_vec([P1Blk]), 0, 1, xa_air_fn_valtbl(FPw), "vj1")) of
                                true ->
                                    ((not (VrPw =:= nil orelse VrPw =:= [])) andalso (not al_null(al_car(VrPw))));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    Pst = al_put(al_put(al_put(al_put(#{}, "v0", al_cons(f64, "p0")), "v1", al_cons(f64, "p1")), "v2", al_cons(f64, "p0")), "v3", [f64]),
    Pl2 = [al_cons(0, "a"), al_cons(1, "b")],
    Pl1 = [al_cons(0, "a")],
    PtwProvOk = case al_truthy(xa_air_ptw_call_args_ok_p(Pl2, [[var, "v0"], [var, "v1"]], Pst, f64)) of
        true ->
            case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl2, [[var, "v0"], [var, "v2"]], Pst, f64))) of
                true ->
                    case (not al_truthy(xa_air_ptw_call_args_ok_p(Pl2, [[var, "v0"], [var, "v3"]], Pst, f64))) of
                        true ->
                            case al_truthy(xa_air_ptw_call_args_ok_p(Pl1, [[var, "v3"]], Pst, f64)) of
                                true ->
                                    ((xa_air_ptw_meet_val(al_cons(f64, "p0"), al_cons(f64, "p1")) =:= [f64]) andalso
                                        (xa_air_ptw_meet_val(al_cons(f64, "p0"), al_cons(f64, "p0")) =:= al_cons(f64, "p0")));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    SRg = ("(air-module c3_sl_retguard\n" ++ "  (func lp_any ((x val) (n i64)) -> (val) (attrs (effects div) loop-opt)\n" ++ "    (block e ((x val) (n i64)) (jump (h x n)))\n" ++ "    (block h ((px val) (pn i64)) (attrs loop-header) (= (c b1) (l.le pn (i 0))) (br c d s))\n" ++ "    (block s () (= (nn i64) (l.sub pn (i 1))) (jump (h px nn)))\n" ++ "    (block d () (ret px)))\n" ++ "  (func caller ((v val) (n i64)) -> (val) (attrs (effects trap div) loop-opt)\n" ++ "    (block e ((v val) (n i64)) (tailcall (sym lp_any) v n (attr ret-guard \"fix\")))))\n"),
    PRg = xa_air_parse_str(SRg),
    FnsRg = case al_truthy(xa_air_err_p(PRg)) of
        true -> nil;
        false -> xa_air_opt_l_inline_straight_mod(xa_air_mod_funcs(al_cdr(PRg)))
    end,
    FcRg = case (FnsRg =:= nil orelse FnsRg =:= []) of
        true -> nil;
        false -> xa_air_opt_st_find_fn_loop(FnsRg, "caller")
    end,
    VrRg = case (FnsRg =:= nil orelse FnsRg =:= []) of
        true -> nil;
        false -> xa_air_verify_mod(xa_air_mk_mod("c3_sl_retguard", nil, FnsRg, nil))
    end,
    RgOk = ((not (FcRg =:= nil orelse FcRg =:= [])) andalso
        (not (VrRg =:= nil orelse VrRg =:= [])) andalso
        (not al_null(al_car(VrRg))) andalso
        (xa_air_opt_st_count_callee(FcRg, "lp_any") =:= 1)),
    (xa_air_opt_licm_st_fails(
    [
        xa_air_opt_licm_st_check(DpOk, "r496-dp-raw-vec-set-no-vl-cse"),
        xa_air_opt_licm_st_check(PwOk, "r496-pwf-chain-lenof-fact-subst"),
        xa_air_opt_licm_st_check(PtwProvOk, "ptw-provenance-alias-guard"),
        xa_air_opt_licm_st_check(RgOk, "c3-sl-loop-retguard-fix-kept"),
        xa_air_opt_licm_st_check(xa_air_opt_r2_st_guards_p(), "r2-trm-width-and-r3-sink-refine")
    ],
    nil
) ++ xa_air_opt_l_c3_selftest()).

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

