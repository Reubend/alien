% [Alien pure view (erlang) | 61 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xa_be_x64_check_all_fns_ir/2, xa_be_x64_ir_has_pushi_p/1, xa_be_x64_ir_has_op_p/2, xa_be_x64_ir_has_exact_op_p/2, xa_be_x64_ir_index_exact/3, xa_be_x64_ir_has_r10_copy_p/1, xa_be_x64_ir_has_lbl_ref_p/2, xa_be_x64_ir_has_lbl_def_p/2, xa_be_x64_ir_has_mov_reg_p/2, xa_be_x64_ir_has_src_reg_p/2, xa_be_x64_ir_count_op/3, xa_be_x64_tail_frame_test_loop/4, xa_be_x64_jtbl_arms_text/4, xa_be_x64_ir_has_cmp_imm_p/2, xa_be_x64_adj_evict_selftest/0, xa_be_x64_jtbl_mask_selftest/0, xa_be_x64_tail_frame_selftest/1, xa_be_x64_norm_succs_loop/3, xa_be_x64_arena_edge_refusal/1, xa_be_x64_ir_fuel_tick_tgts/2, xa_be_x64_ir_has_fuel_stub_p/2, xa_be_x64_fuel_loop_tgts_ok_p/3, xa_be_x64_fuel_ticks_ok_p/3, xa_be_x64_ir_refs_fuel_p/1, xa_be_x64_jit_selftest/1, xa_be_x64_simd_selftest/0, xa_be_x64_simd_st_nonnil/2, xa_be_x64_r2_selftest/0, xa_be_x64_ir_has_op_at_p/4, xa_be_x64_cg3_selftest/0, xa_be_x64_all_pairs_t/1, xa_be_x64_steady_selftest/1, xa_be_x64_steady_selftest_fx/2, xa_be_x64_guard_selftest/1, xa_be_x64_backedge_scrub_selftest/0, xa_be_x64_selftest/0, xa_be_x64_selftest_c2/1, xa_be_x64_selftest_c3/1, xa_be_x64_selftest_c4/1, xa_be_x64_selftest_c5/1, xa_be_x64_selftest_c6/1, xa_be_x64_selftest_c7/1, xa_be_x64_selftest_c8/1, xa_be_x64_selftest_c9/1, xa_be_x64_selftest_c10/1, xa_be_x64_selftest_c11/1, xa_be_x64_selftest_c12/1, xa_be_x64_selftest_c13/1, xa_be_x64_selftest_c14/1, xa_be_x64_selftest_c15/1, xa_be_x64_selftest_c16/1, xa_be_x64_selftest_c17/1, xa_be_x64_selftest_c18/1, xa_be_x64_selftest_c19/1, xa_be_x64_selftest_air_src_a/0, xa_be_x64_selftest_air_src_b/0, xa_be_x64_selftest_air_src/0, xa_be_x64_air_elf_cli/0, xa_be_x64_airl_mir_dump_cli/0]).

%% Re-run the post-emission IR checker across every compiled function in a selftest module.
xa_be_x64_check_all_fns_ir(FnIrs, Fns) ->
    case (FnIrs =:= nil orelse FnIrs =:= []) of
        true -> true;
        false ->
            F = al_car(Fns),
            Counted = case (not al_null(xa_air_fn_attrs(F))) of true -> nil; false -> nil end,
            NoguardP = xa_air_v_has_attr_p(xa_air_fn_attrs(F), "noguard"),
            Ir = al_car(FnIrs),
            HasPushI = xa_be_x64_ir_has_pushi_p(Ir),
            C = xa_be_x64_check_ir_opts(Ir, HasPushI, 0, NoguardP),
            case al_truthy(al_car(C)) of
                true -> xa_be_x64_check_all_fns_ir(al_cdr(FnIrs), al_cdr(Fns));
                false -> nil
            end
    end.

%% Selftest helper: check whether an IR list emits a counted-frame `push imm` (opcode 20).
xa_be_x64_ir_has_pushi_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= 20)) of
            true -> true;
            false -> xa_be_x64_ir_has_pushi_p(al_cdr(Ir))
        end
    end.

%% Selftest helper: check whether an IR list contains any instruction with the given opcode number.
xa_be_x64_ir_has_op_p(Ir, Op) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= Op)) of
            true -> true;
            false -> xa_be_x64_ir_has_op_p(al_cdr(Ir), Op)
        end
    end.

%% Selftest helper: check whether an IR list contains an instruction matching an exact tuple.
xa_be_x64_ir_has_exact_op_p(Ir, Pat) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_car(Ir) =:= Pat) of
            true -> true;
            false -> xa_be_x64_ir_has_exact_op_p(al_cdr(Ir), Pat)
        end
    end.

%% Selftest helper: return the 0-based index of the first IR instruction matching `pat`, or -1 if absent.
xa_be_x64_ir_index_exact(Ir, Pat, Idx) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> -1;
        false -> case (al_car(Ir) =:= Pat) of
            true -> Idx;
            false -> xa_be_x64_ir_index_exact(al_cdr(Ir), Pat, al_wrap((Idx + 1)))
        end
    end.

%% Selftest helper: verify that an IR list copies closure-self out of entry register r10 (id 10).
xa_be_x64_ir_has_r10_copy_p(Ir) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            al_truthy(begin
                Ins = al_car(Ir),
                (((al_car(Ins) =:= 1) andalso (al_nth(2, Ins) =:= 10)) orelse
                    ((al_car(Ins) =:= 3) andalso (al_nth(3, Ins) =:= 10)))
            end)) of
            true -> true;
            false -> xa_be_x64_ir_has_r10_copy_p(al_cdr(Ir))
        end
    end.

%% Selftest helper: check whether an IR list references a given RIP-relative symbol label.
xa_be_x64_ir_has_lbl_ref_p(Ir, Lbl) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            al_truthy(begin
                Ins = al_car(Ir),
                ((((al_car(Ins) =:= 16) orelse (al_car(Ins) =:= 15)) andalso (al_nth(2, Ins) =:= Lbl)) orelse
                    ((al_car(Ins) =:= 17) andalso (al_nth(1, Ins) =:= Lbl)))
            end)) of
            true -> true;
            false -> xa_be_x64_ir_has_lbl_ref_p(al_cdr(Ir), Lbl)
        end
    end.

%% Selftest helper: check whether an IR list defines a given assembly label (opcode 0).
xa_be_x64_ir_has_lbl_def_p(Ir, Lbl) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= 0) andalso
            (al_nth(1, al_car(Ir)) =:= Lbl)) of
            true -> true;
            false -> xa_be_x64_ir_has_lbl_def_p(al_cdr(Ir), Lbl)
        end
    end.

%% Selftest helper: check whether an IR list moves from or into a specific GPR id (e.g. hp=r12, hl=r13).
%% Selftest helper: check whether an IR list references a specific GPR id in a mov/load/store/lea/alu op.
xa_be_x64_ir_has_mov_reg_p(Ir, Reg) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            al_truthy(begin
                Ins = al_car(Ir),
                Op = al_car(Ins),
                (((Op =:= 1) andalso ((al_nth(1, Ins) =:= Reg) orelse (al_nth(2, Ins) =:= Reg))) orelse
                    ((Op =:= 2) andalso ((al_nth(1, Ins) =:= Reg) orelse (al_nth(2, Ins) =:= Reg))) orelse
                    ((Op =:= 3) andalso (al_nth(3, Ins) =:= Reg)) orelse
                    ((Op =:= 14) andalso (al_nth(2, Ins) =:= Reg)) orelse
                    ((Op =:= 148) andalso ((al_nth(2, Ins) =:= Reg) orelse (al_nth(3, Ins) =:= Reg))) orelse
                    (((Op =:= 23) orelse (Op =:= 24)) andalso
                        ((al_nth(1, Ins) =:= Reg) orelse (al_nth(2, Ins) =:= Reg))))
            end)) of
            true -> true;
            false -> xa_be_x64_ir_has_mov_reg_p(al_cdr(Ir), Reg)
        end
    end.

%% Selftest helper: check whether an IR list reads a specific GPR id as a move/store source.
xa_be_x64_ir_has_src_reg_p(Ir, Reg) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            al_truthy(begin
                Ins = al_car(Ir),
                Op = al_car(Ins),
                (((Op =:= 1) andalso (al_nth(2, Ins) =:= Reg)) orelse
                    ((Op =:= 3) andalso (al_nth(3, Ins) =:= Reg)))
            end)) of
            true -> true;
            false -> xa_be_x64_ir_has_src_reg_p(al_cdr(Ir), Reg)
        end
    end.

%% Selftest helper: count occurrences of a specific numeric opcode in an IR list.
xa_be_x64_ir_count_op(Ir, Op, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> Acc;
        false -> case (al_pairp(al_car(Ir)) andalso (al_car(al_car(Ir)) =:= Op)) of
            true -> xa_be_x64_ir_count_op(al_cdr(Ir), Op, al_wrap((Acc + 1)));
            false -> xa_be_x64_ir_count_op(al_cdr(Ir), Op, Acc)
        end
    end.

%% Verify tailcall frame-retention and safepoint invariants across fixture functions for x64 or a64.
xa_be_x64_tail_frame_test_loop(Fns, Target, A64P, FastP) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> true;
        false ->
            F = al_car(Fns),
            Name = xa_air_fn_name(F),
            Retains = ((Name =:= "closure_zero") orelse (Name =:= "variadic_zero") orelse (Name =:= "variadic_one")),
            Counted = case Retains of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Name =:= "normal_call")
            end,
            Pr = case al_truthy(A64P) of
                true -> xa_be_a64_build_mir(F, Target);
                false -> xa_be_x64_build_mir(F, Target)
            end,
            Mfn = al_nth(0, Pr),
            Minsts = xa_air_ra_mblk_minsts(al_at(xa_air_ra_mfn_blks(Mfn), 0)),
            Flags = xa_air_ra_minst_flags(al_at(Minsts, al_wrap((al_len(Minsts) - 1)))),
            Ra = case al_truthy(FastP) of
                true -> xa_air_ra_allocate_fast(Mfn, Target);
                false -> xa_air_ra_allocate(Mfn, Target)
            end,
            Fr = case al_truthy(A64P) of
                true -> xa_be_a64_build_frame(F, Mfn, Ra, al_nth(2, Pr));
                false -> xa_be_x64_build_frame(F, Mfn, Ra, al_nth(2, Pr))
            end,
            FrCounted = case al_truthy(A64P) of
                true -> xa_be_a64_fr_counted_p(Fr);
                false -> xa_be_x64_fr_counted_p(Fr)
            end,
            Stage = case al_truthy(A64P) of
                true -> xa_be_a64_fr_max_stage(Fr);
                false -> xa_be_x64_fr_max_stage(Fr)
            end,
            RawRoots = case al_truthy(A64P) of
                true -> xa_be_a64_fr_saved_raw_offs(Fr);
                false -> xa_be_x64_fr_saved_raw_offs(Fr)
            end,
            case (((not al_null(xa_air_ra_mfn_has_safepoint(Mfn))) =:= Counted) andalso
                ((not al_null(xa_air_ra_res_counted_p(Ra))) =:= Counted) andalso
                ((not (FrCounted =:= nil orelse FrCounted =:= [])) =:= Counted) andalso
                al_truthy(case al_truthy(Retains) of
                    true -> ((Flags band 3) =:= 3);
                    false -> ((Flags band 1) =:= 0)
                end) andalso
                (Stage =:= case (Name =:= "variadic_one") of
                    true -> 1;
                    false -> 0
                end) andalso
                ((not al_truthy(Counted)) orelse (RawRoots =:= nil orelse RawRoots =:= [])) andalso
                al_truthy(al_car(xa_air_ra_check_result(Mfn, Target, Ra)))) of
                true -> xa_be_x64_tail_frame_test_loop(al_cdr(Fns), Target, A64P, FastP);
                false -> error(("tail frame layout mismatch in " ++ xa_air_ra_tgt_name(Target) ++ " " ++ Name))
            end
    end.

%% Selftest helper: dense switch arm text `(k (blk))` for keys lo..hi-1.
xa_be_x64_jtbl_arms_text(K, Hi, Blk, Acc) ->
    case (K >= Hi) of
        true -> string_join(lists:reverse(Acc), " ");
        false ->
            xa_be_x64_jtbl_arms_text(
                al_wrap((K + 1)),
                Hi,
                Blk,
                al_cons(("(" ++ (al_str(K) ++ (" (" ++ (Blk ++ "))")))), Acc)
            )
    end.

%% Selftest helper: true when an IR list compares some register against immediate `imm` (op 10).
xa_be_x64_ir_has_cmp_imm_p(Ir, Imm) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= 10) andalso
            (al_nth(2, al_car(Ir)) =:= Imm)) of
            true -> true;
            false -> xa_be_x64_ir_has_cmp_imm_p(al_cdr(Ir), Imm)
        end
    end.

%% Edge-copy adjacency regression: a block param holding its source's register from their shared boundary must not be
%% evicted by another interval starting there (it would touch that source in the same register). Compiles the
%% triggering program through the checked AIR dump pipeline (post-RA checker on), which raises on an overlap.
% !caps: (!jit !io !try)
xa_be_x64_adj_evict_selftest() ->
    Src = "(def opaque (x n) (if (<= n 0) x (opaque x (- n 1))))\n              (def trigger (c a b)\n                (mv-let (p1 p2)\n                  (if c\n                    (let* ((x1 (opaque a 0)) (y1 (opaque b 0))) (values x1 y1))\n                    (let* ((x2 (opaque a 0)) (y2 (opaque b 0))) (values x2 y2)))\n                  (opaque p2 1) (opaque p2 2) (opaque p2 3) (opaque p2 4) (opaque p2 5)\n                  (opaque a 1) (opaque a 2) (opaque a 3) (opaque a 4) (opaque a 5)\n                  (opaque b 1) (opaque b 2) (opaque b 3) (opaque b 4) (opaque b 5)\n                  (opaque a 6) (opaque b 6)\n                  (if (null p1) 1 2)))\n              (print (list (trigger t 10 20) (trigger nil 30 40)))",
    is_list(xa_dump_air_mir_sexp_core(xa_std_parse_lisp(Src), nil, nil)).

%% Jump-table bounds regression: a masked switch index elides its bounds check only when the mask also clears the
%% result type's sign bit (an i8 `l.and` with mask 128 is sign-extended negative and must keep `cmp idx, span`); an
%% i64 index masked below the span drops it. Raises on failure.
xa_be_x64_jtbl_mask_selftest() ->
    Src = string_join(
        [
            "(air-module jtbl_mask (func sw_i8 ((a i8)) -> (i64) (block entry ((a i8))",
            "(= (x i8) (l.and a (i 128))) (switch x",
            xa_be_x64_jtbl_arms_text(0, 64, "b0", nil),
            "(128 (b1)) (default (bd)))) (block b0 () (ret (i 10))) (block b1 () (ret (i 128)))",
            "(block bd () (ret (i 42)))) (func sw_i64 ((a i64)) -> (i64) (block entry ((a i64))",
            "(= (x i64) (l.and a (i 7))) (switch x",
            xa_be_x64_jtbl_arms_text(0, 8, "b0", nil),
            "(default (bd)))) (block b0 () (ret (i 1))) (block bd () (ret (i 2)))))"
        ],
        " "
    ),
    Pr = xa_air_parse_str(Src),
    Res = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), nil);
        false -> xa_air_err("jtbl fixture parse")
    end,
    Irs = case al_truthy(xa_air_err_p(Res)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Res))
    end,
    case ((is_list(Irs) andalso Irs =/= []) andalso
        al_pairp(al_cdr(Irs)) andalso
        al_truthy(xa_be_x64_ir_has_op_p(al_car(Irs), 60)) andalso
        al_truthy(xa_be_x64_ir_has_cmp_imm_p(al_car(Irs), 129)) andalso
        al_truthy(xa_be_x64_ir_has_op_p(al_nth(1, Irs), 60)) andalso
        (not al_truthy(xa_be_x64_ir_has_cmp_imm_p(al_nth(1, Irs), 8)))) of
        true -> true;
        false -> error("x64 selftest: jump-table mask bounds check regression")
    end.

%% Run tailcall frame-layout regression checks under both full and fast RA on x64 or a64.
xa_be_x64_tail_frame_selftest(A64P) ->
    Src = "(air-module tail_frame\n             (func closure_zero ((c val)) -> (val)\n               (block entry ((c val)) (tailcall.clo c)))\n             (func variadic_zero () -> (val)\n               (block entry () (tailcall.rt (sym rt_b_vec))))\n             (func variadic_one ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_vec) v)))\n             (func normal_call () -> (val)\n               (block entry ()\n                 (= (v val) (call.rt (sym rt_b_vec)))\n                 (ret v)))\n             (func fixed_jump ((v val)) -> (val)\n               (block entry ((v val)) (tailcall.rt (sym rt_b_car) v)))\n             (func user_jump () -> (val)\n               (block entry () (tailcall variadic_zero))))",
    Parsed = xa_air_parse_str(Src),
    Fns = case al_truthy(al_car(Parsed)) of
        true -> xa_air_mod_funcs(al_cdr(Parsed));
        false -> error(("tail frame fixture: " ++ al_cdr(Parsed)))
    end,
    Target = case al_truthy(A64P) of
        true -> xa_air_ra_target_a64();
        false -> xa_air_ra_target_x64()
    end,
    case al_truthy(xa_be_x64_tail_frame_test_loop(Fns, Target, A64P, nil)) of
        true ->
            xa_be_x64_tail_frame_test_loop(Fns, Target, A64P, true);
        false -> nil
    end.

%% Normal successor lists (xa-air-ra-mblk-norm-succs) of MIR blocks `blks` from index `i` down to 0, in block order.
xa_be_x64_norm_succs_loop(Blks, I, Acc) ->
    case (I < 0) of
        true -> Acc;
        false ->
            xa_be_x64_norm_succs_loop(
                Blks,
                al_wrap((I - 1)),
                al_cons(xa_air_ra_mblk_norm_succs(al_at(Blks, I)), Acc)
            )
    end.

%% Arena-edge shape `m1` .. `m5` of xa-air-ra-arena-edge-air built by the x86-64 (`x64-`) or AArch64 (`a64-`) backend's
%% own MIR builder, then allocated by linear scan or, under a leading `fast-`, the fast allocator. Each block must get
%% the normal successors the AIR-to-MIR bridge derives (a lost normal edge would escape the arena region checks), so
%% the allocator refuses m3 .. m5 naming the handler and the post-RA checker's `(ok errs)` accepts m1/m2.
xa_be_x64_arena_edge_refusal(Which) ->
    FastP = case (al_len(Which) > 5) of true -> string_eq_at(Which, 0, "fast-"); false -> nil end,
    N0 = case al_truthy(FastP) of
        true -> al_sub(Which, 5, al_len(Which));
        false -> Which
    end,
    A64P = case (al_len(N0) > 4) of true -> string_eq_at(N0, 0, "a64-"); false -> nil end,
    X64P = case (al_len(N0) > 4) of true -> string_eq_at(N0, 0, "x64-"); false -> nil end,
    _Pok = case (al_truthy(A64P) orelse al_truthy(X64P)) of
        true -> true;
        false -> error(("be-arena-edge: expected an x64- or a64- shape, got " ++ Which))
    end,
    Tgt = case al_truthy(A64P) of
        true -> xa_air_ra_target_a64();
        false -> xa_air_ra_target_x64()
    end,
    F = al_cdr(xa_air_parse_func(al_car(xa_std_parse_lisp(xa_air_ra_arena_edge_air(al_sub(N0, 4, al_len(N0))))))),
    Mfn = al_car(case al_truthy(A64P) of
    true -> xa_be_a64_build_mir(F, Tgt);
    false -> xa_be_x64_build_mir(F, Tgt)
end),
    Blks = xa_air_ra_mfn_blks(Mfn),
    Bblks = xa_air_ra_mfn_blks(xa_air_ra_from_air_fn(F, Tgt)),
    case (xa_be_x64_norm_succs_loop(Blks, al_wrap((al_len(Blks) - 1)), nil) =:= xa_be_x64_norm_succs_loop(Bblks, al_wrap((al_len(Bblks) - 1)), nil)) of
        true ->
            xa_air_ra_check_result(
                Mfn,
                Tgt,
                case al_truthy(FastP) of
                    true -> xa_air_ra_allocate_fast(Mfn, Tgt);
                    false -> xa_air_ra_allocate(Mfn, Tgt)
                end
            );
        false -> error(("be-arena-edge: backend MIR normal successors differ from the AIR-to-MIR bridge for " ++ Which))
    end.

%% Selftest helper: collect the `jl` targets of every contiguous sandbox fuel tick (gs:[328] load, `sub 1`, store, `jl`).
xa_be_x64_ir_fuel_tick_tgts(Ir, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(Ir) =:= [70, 11, 328]) andalso
            (al_nth(1, Ir) =:= [12, 11, 1]) andalso
            (al_nth(2, Ir) =:= [71, 328, 11]) andalso
            al_pairp(al_nth(3, Ir)) andalso
            (al_car(al_nth(3, Ir)) =:= 5) andalso
            (al_nth(1, al_nth(3, Ir)) =:= "l")) of
            true -> xa_be_x64_ir_fuel_tick_tgts(al_cdr(Ir), al_cons(al_nth(2, al_nth(3, Ir)), Acc));
            false -> xa_be_x64_ir_fuel_tick_tgts(al_cdr(Ir), Acc)
        end
    end.

%% Selftest helper: true iff `ir` defines label `lbl` immediately followed by `call rt_sandbox_fuel_err; pause`.
xa_be_x64_ir_has_fuel_stub_p(Ir, Lbl) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case ((al_car(Ir) =:= [0, Lbl]) andalso
            (al_nth(1, Ir) =:= [9, "rt_sandbox_fuel_err"]) andalso
            (al_nth(2, Ir) =:= [75])) of
            true -> true;
            false -> xa_be_x64_ir_has_fuel_stub_p(al_cdr(Ir), Lbl)
        end
    end.

%% Selftest helper: every loop-header tick target is a direct `rt_sandbox_fuel_err` (`cold-p` nil) or a local label
%% whose cold stub CALLs it (`cold-p` t).
xa_be_x64_fuel_loop_tgts_ok_p(Ir, Tgts, ColdP) ->
    case (Tgts =:= nil orelse Tgts =:= []) of
        true -> true;
        false -> case al_truthy(case al_truthy(ColdP) of
            true ->
                case is_number(al_car(Tgts)) of
                    true ->
                        xa_be_x64_ir_has_fuel_stub_p(Ir, al_car(Tgts));
                    false -> nil
                end;
            false -> (al_car(Tgts) =:= "rt_sandbox_fuel_err")
        end) of
            true -> xa_be_x64_fuel_loop_tgts_ok_p(Ir, al_cdr(Tgts), ColdP);
            false -> nil
        end
    end.

%% Selftest helper: true iff `ir` carries exactly one direct prologue fuel tick followed by `n-loop` loop-header ticks
%% of the expected kind (direct `jl` when frameless, cold CALL stub when framed).
xa_be_x64_fuel_ticks_ok_p(Ir, NLoop, ColdP) ->
    Tgts = xa_be_x64_ir_fuel_tick_tgts(Ir, nil),
    case (xa_list_len(Tgts) =:= al_wrap((1 + NLoop))) of
        true ->
            case (al_car(Tgts) =:= "rt_sandbox_fuel_err") of
                true ->
                    xa_be_x64_fuel_loop_tgts_ok_p(Ir, al_cdr(Tgts), ColdP);
                false -> nil
            end;
        false -> nil
    end.

%% Selftest helper: true iff `ir` references the sandbox fuel trap anywhere (it must not in non-sandbox code).
xa_be_x64_ir_refs_fuel_p(Ir) ->
    case xa_be_x64_ir_has_exact_op_p(Ir, [5, "l", "rt_sandbox_fuel_err"]) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xa_be_x64_ir_has_exact_op_p(Ir, [9, "rt_sandbox_fuel_err"]) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    (not al_null(xa_be_x64_ir_fuel_tick_tgts(Ir, nil)))
            end
    end.

%% Selftest for the M6 x86-64 AIR JIT: sandbox prologue/loop-header fuel ticks (direct `jl` in frameless bodies,
%% cold CALL stub in framed ones) that survive both peepholes and stay out of non-sandbox code, plus near/far
%% external-reference rewriting, data relocation, and shadow-safe seeding. Returns t or a diagnostic list.
xa_be_x64_jit_selftest(Cmod0) ->
    Pr = xa_air_parse_str("(air-module jit_sb_x64\n                  (func jsb_framed ((n i64) (f f64)) -> (i64)\n                    (attrs (effects read write alloc move hp trap div) (caps))\n                    (block entry ((n i64) (f f64))\n                      (jump (lh n)))\n                    (block lh ((k i64)) (attrs loop-header)\n                      (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex k1) (lh k1)))\n                    (block ex ((res i64))\n                      (ret res)))\n                  (func jsb_leaf ((x i64)) -> (i64)\n                    (attrs (effects div) (caps))\n                    (block entry ((x i64))\n                      (jump (lh2 x)))\n                    (block lh2 ((k i64)) (attrs loop-header)\n                      (= (k1 i64) (l.sub k (i 1)))\n                      (= (done b1) (l.eq k1 (i 0)))\n                      (br done (ex2 k1) (lh2 k1)))\n                    (block ex2 ((res i64))\n                      (ret res))))"),
    Amod = case al_truthy(al_car(Pr)) of
        true -> al_cdr(Pr);
        false -> nil
    end,
    SbCmod = xa_be_x64_cmod_set_pure_o2(Cmod0, [nil, nil, nil, [nil, nil, true]]),
    FaRes = case (Amod =:= nil orelse Amod =:= []) of
        true -> xa_air_err("jit parse");
        false -> xa_be_x64_compile_mod(Amod, #{}, SbCmod, true)
    end,
    FuRes = case (Amod =:= nil orelse Amod =:= []) of
        true -> xa_air_err("jit parse");
        false -> xa_be_x64_compile_mod(Amod, #{}, SbCmod, nil)
    end,
    PlRes = case (Amod =:= nil orelse Amod =:= []) of
        true -> xa_air_err("jit parse");
        false -> xa_be_x64_compile_mod(Amod, #{}, Cmod0, nil)
    end,
    FaIrs = case al_truthy(xa_air_err_p(FaRes)) of
        true -> nil;
        false -> al_nth(0, al_cdr(FaRes))
    end,
    FuIrs = case al_truthy(xa_air_err_p(FuRes)) of
        true -> nil;
        false -> al_nth(0, al_cdr(FuRes))
    end,
    PlIrs = case al_truthy(xa_air_err_p(PlRes)) of
        true -> nil;
        false -> al_nth(0, al_cdr(PlRes))
    end,
    FrIr = al_nth(0, FaIrs),
    LfIr = al_nth(1, FuIrs),
    FuelOk = case (not al_truthy(xa_air_err_p(FaRes))) of
        true ->
            case (not al_truthy(xa_air_err_p(FuRes))) of
                true ->
                    case (not al_truthy(xa_air_err_p(PlRes))) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_exact_op_p(FrIr, [18, 5])) of
                                true ->
                                    case al_truthy(xa_be_x64_fuel_ticks_ok_p(FrIr, 1, true)) of
                                        true ->
                                            case al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(FrIr, SbCmod), 1, true)) of
                                                true ->
                                                    case al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(FrIr), 1, true)) of
                                                        true ->
                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(LfIr, [18, 5]))) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_fuel_ticks_ok_p(LfIr, 1, nil)) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_for_mod(LfIr, SbCmod), 1, nil)) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_fuel_ticks_ok_p(xa_peephole_o2(LfIr), 1, nil)) of
                                                                                        true ->
                                                                                            ((not al_truthy(xa_be_x64_ir_has_exact_op_p(LfIr, [9, "rt_sandbox_fuel_err"]))) andalso
                                                                                                (not al_truthy(xa_be_x64_ir_refs_fuel_p(al_nth(0, PlIrs)))) andalso
                                                                                                (not al_truthy(xa_be_x64_ir_refs_fuel_p(al_nth(1, PlIrs)))));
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
    end,
    Ext = xa_be_x64_jit_ext_tbl(
        [al_cons("rt_alloc", 4200000), al_cons("rt_val_t", 4204096), al_cons("rt_clo_x", 4208192)],
        #{}
    ),
    Lcl = al_put(#{}, "xfn_f", true),
    Src = [
        [0, "xfn_f"],
        [9, "rt_alloc"],
        [6, "e", "rt_alloc"],
        [8, "rt_alloc"],
        [16, 0, "rt_val_t"],
        [15, 1, "rt_clo_x"],
        [17, "rt_val_t", 2],
        [9, "xfn_f"],
        [21]
    ],
    Far = xa_be_x64_jit_rw_loop(Src, [Lcl, Ext, 139637976727552], 0, #{}, nil, nil),
    Near = xa_be_x64_jit_rw_loop(Src, [Lcl, Ext, 134217728], 0, #{}, nil, nil),
    RwOk = case (al_nth(0, Far) =:= [
        [0, "xfn_f"],
        [9, ".Ljit_ven_0"],
        [5, "e", ".Ljit_ven_0"],
        [7, ".Ljit_ven_0"],
        [4, 0, 4204096],
        [2, 0, 0, 0],
        [4, 1, 4208192],
        [4, 11, 4204096],
        [3, 11, 0, 2],
        [9, "xfn_f"],
        [21]
    ]) of
        true ->
            case (al_nth(1, Far) =:= 1) of
                true ->
                    case (lists:reverse(al_nth(3, Far)) =:= [[0, ".Ljit_ven_0"], [46, 796855659068007935], [46, 4200000]]) of
                        true ->
                            case (al_nth(0, Near) =:= [
                                [0, "xfn_f"],
                                [9, "rt_alloc"],
                                [5, "e", "rt_alloc"],
                                [7, "rt_alloc"],
                                [16, 0, "rt_val_t"],
                                [15, 1, "rt_clo_x"],
                                [17, "rt_val_t", 2],
                                [9, "xfn_f"],
                                [21]
                            ]) of
                                true ->
                                    case al_null(al_nth(3, Near)) of
                                        true ->
                                            case (xa_be_x64_jit_rewrite_data([[47, "rt_clo_x"], [47, "xfn_f"], [46, 5]], Lcl, Ext, nil) =:= [[46, 4208192], [47, "xfn_f"], [46, 5]]) of
                                                true ->
                                                    case al_truthy(begin
                                                        Seed = xa_be_x64_jit_seed_tbl([al_cons("xfn_f", 1), al_cons("rt_alloc", 4200000)], Lcl, nil),
                                                        ((maps:get("rt_alloc", Seed, nil) =:= 4200000) andalso (not maps:is_key("xfn_f", Seed)))
                                                    end) of
                                                        true ->
                                                            case al_truthy(begin
                                                                Cv = xa_be_x64_jit_rw_loop(
                                                                    [[9, "rt_alloc"], [9, ".Ljit_ven_0"]],
                                                                    [al_put(Lcl, ".Ljit_ven_0", true), Ext, 139637976727552],
                                                                    0,
                                                                    #{},
                                                                    nil,
                                                                    nil
                                                                ),
                                                                ((al_nth(0, Cv) =:= [[9, ".Ljit_ven_1"], [9, ".Ljit_ven_0"]]) andalso
                                                                    (al_nth(1, Cv) =:= 2) andalso
                                                                    (lists:reverse(al_nth(3, Cv)) =:= [[0, ".Ljit_ven_1"], [46, 796855659068007935], [46, 4200000]]))
                                                            end) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483647), 134217728)) of
                                                                        true ->
                                                                            case (not al_truthy(xa_be_x64_jit_rel32_safe_p((134217728 + 2147483648), 134217728))) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483648), 134217728)) of
                                                                                        true ->
                                                                                            (not al_truthy(xa_be_x64_jit_rel32_safe_p(((134217728 + 33619968) - 2147483649), 134217728)));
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
    end,
    case (al_truthy(FuelOk) andalso al_truthy(RwOk)) of
        true -> true;
        false ->
            [
                fuel,
                FuelOk,
                errs,
                [
                    case al_truthy(xa_air_err_p(FaRes)) of
                        true -> al_cdr(FaRes);
                        false -> true
                    end,
                    case al_truthy(xa_air_err_p(FuRes)) of
                        true -> al_cdr(FuRes);
                        false -> true
                    end,
                    case al_truthy(xa_air_err_p(PlRes)) of
                        true -> al_cdr(PlRes);
                        false -> true
                    end
                ],
                framed,
                xa_be_x64_ir_fuel_tick_tgts(FrIr, nil),
                leaf,
                [xa_be_x64_ir_has_exact_op_p(LfIr, [18, 5]), xa_be_x64_ir_fuel_tick_tgts(LfIr, nil)],
                rw,
                RwOk,
                far,
                al_nth(0, Far)
            ]
    end.

%% Regression checks for the AIR SIMD backend fixes: memory-staged v.or/v.widen/v.extract, vfmadd213 aliasing,
%% the post-emission opcode range, fail-closed 256-bit function boundaries and operands, and the AVX2 dual-width loop
%% lowering (xa-be-x64-avx2-dual-selftest). Returns t or failures.
xa_be_x64_simd_selftest() ->
    PosSrc = "(air-module simd_pos (attrs privileged)\n              (func t_vz ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (z (vec f32 4)) (v.broadcast (type (vec f32 4)) (f 0.0)))\n                  (v.store (type (vec f32 4)) p (i 0) z)\n                  (ret)))\n              (func t_or ((p ptr)) -> ()\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (v0 (vec i8 16)) (v.load (type (vec i8 16)) p (i 0)))\n                  (= (v1 (vec i8 16)) (v.load (type (vec i8 16)) p (i 16)))\n                  (= (v2 (vec i8 16)) (v.load (type (vec i8 16)) p (i 32)))\n                  (= (v3 (vec i8 16)) (v.load (type (vec i8 16)) p (i 48)))\n                  (= (v4 (vec i8 16)) (v.load (type (vec i8 16)) p (i 64)))\n                  (= (v5 (vec i8 16)) (v.load (type (vec i8 16)) p (i 80)))\n                  (= (v6 (vec i8 16)) (v.load (type (vec i8 16)) p (i 96)))\n                  (= (v7 (vec i8 16)) (v.load (type (vec i8 16)) p (i 112)))\n                  (= (v8 (vec i8 16)) (v.load (type (vec i8 16)) p (i 128)))\n                  (= (v9 (vec i8 16)) (v.load (type (vec i8 16)) p (i 144)))\n                  (= (v10 (vec i8 16)) (v.load (type (vec i8 16)) p (i 160)))\n                  (= (v11 (vec i8 16)) (v.load (type (vec i8 16)) p (i 176)))\n                  (= (v12 (vec i8 16)) (v.load (type (vec i8 16)) p (i 192)))\n                  (= (v13 (vec i8 16)) (v.load (type (vec i8 16)) p (i 208)))\n                  (= (v14 (vec i8 16)) (v.load (type (vec i8 16)) p (i 224)))\n                  (= (v15 (vec i8 16)) (v.load (type (vec i8 16)) p (i 240)))\n                  (= (v16 (vec i8 16)) (v.load (type (vec i8 16)) p (i 256)))\n                  (= (v17 (vec i8 16)) (v.load (type (vec i8 16)) p (i 272)))\n                  (= (o1 (vec i8 16)) (v.or v17 v16))\n                  (= (o2 (vec i8 16)) (v.or o1 v15))\n                  (= (o3 (vec i8 16)) (v.or o2 v14))\n                  (= (o4 (vec i8 16)) (v.or o3 v13))\n                  (= (o5 (vec i8 16)) (v.or o4 v12))\n                  (= (o6 (vec i8 16)) (v.or o5 v11))\n                  (= (o7 (vec i8 16)) (v.or o6 v10))\n                  (= (o8 (vec i8 16)) (v.or o7 v9))\n                  (= (o9 (vec i8 16)) (v.or o8 v8))\n                  (= (o10 (vec i8 16)) (v.or o9 v7))\n                  (= (o11 (vec i8 16)) (v.or o10 v6))\n                  (= (o12 (vec i8 16)) (v.or o11 v5))\n                  (= (o13 (vec i8 16)) (v.or o12 v4))\n                  (= (o14 (vec i8 16)) (v.or o13 v3))\n                  (= (o15 (vec i8 16)) (v.or o14 v2))\n                  (= (o16 (vec i8 16)) (v.or o15 v1))\n                  (= (o17 (vec i8 16)) (v.or o16 v0))\n                  (v.store (type (vec i8 16)) p (i 0) o17)\n                  (ret)))\n              (func t_we ((p ptr)) -> (i64)\n                (attrs (effects read write) noguard)\n                (block b0 ((p ptr))\n                  (= (a (vec f32 4)) (v.load (type (vec f32 4)) p (i 0)))\n                  (= (w (vec f64 2)) (v.widen (type (vec f64 2)) a))\n                  (v.store (type (vec f64 2)) p (i 16) w)\n                  (= (b (vec i32 4)) (v.load (type (vec i32 4)) p (i 32)))\n                  (= (wi (vec i64 2)) (v.widen (type (vec i64 2)) b))\n                  (v.store (type (vec i64 2)) p (i 48) wi)\n                  (= (h (vec f64 2)) (v.extract (type (vec f64 2)) w (i 0)))\n                  (v.store (type (vec f64 2)) p (i 64) h)\n                  (= (e i32) (v.extract (type i32) b (i 2)))\n                  (= (r i64) (l.sext (type i64) e))\n                  (ret r)))\n              (func t_fma ((p ptr)) -> ()\n                (attrs (effects read write sync) noguard)\n                (block b0 ((p ptr))\n                  (= (has b1) (l.cpu.has (sym avx2-fma)))\n                  (br has (b1 p) (b2)))\n                (block b1 ((p1 ptr))\n                  (= (a (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 0)))\n                  (= (b (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 32)))\n                  (= (c (vec f64 4)) (v.load (type (vec f64 4)) p1 (i 64)))\n                  (= (d (vec f64 4)) (v.fma a b c))\n                  (= (e (vec f64 4)) (v.add d c))\n                  (v.store (type (vec f64 4)) p1 (i 96) e)\n                  (v.zeroupper)\n                  (ret))\n                (block b2 ()\n                  (ret))))",
    NegSrc = "(air-module simd_neg (attrs privileged)\n              (func t_p256 ((v (vec f64 4))) -> ()\n                (attrs noguard)\n                (block b0 ((v (vec f64 4)))\n                  (ret))))",
    PosPr = xa_air_parse_str(PosSrc),
    NegPr = xa_air_parse_str(NegSrc),
    PosRes = case al_truthy(al_car(PosPr)) of
        true -> xa_be_x64_compile_mod_full_opts(al_cdr(PosPr), #{}, xa_cmod_new(), nil, true, true, true);
        false -> xa_air_err(("parse: " ++ al_str(al_cdr(PosPr))))
    end,
    NegRes = case al_truthy(al_car(NegPr)) of
        true -> xa_be_x64_compile_mod_full_opts(al_cdr(NegPr), #{}, xa_cmod_new(), nil, true, true, true);
        false -> xa_air_err(("parse: " ++ al_str(al_cdr(NegPr))))
    end,
    NegMsg = case al_truthy(xa_air_err_p(NegRes)) of
        true -> al_str(al_cdr(NegRes));
        false -> ""
    end,
    V4 = [vec, "f64", 4],
    V2 = [vec, "f64", 2],
    Vt = al_put(al_put(#{}, "n", ["n", V2]), "w", ["w", V4]),
    RedWide = xa_be_x64_v_wide_inst_p("v.reduce", [['imm-sym', "add"], [var, "w"]], "f64", Vt),
    RedNarrow = xa_be_x64_v_wide_inst_p("v.reduce", [['imm-sym', "add"], [var, "n"]], "f64", Vt),
    LgIr = lists:reverse(al_nth(0, xa_be_x64_load_gpr(al_cons('mem-ymm', -64), 0, [nil, nil, xa_cmod_new()]))),
    SgIr = lists:reverse(al_nth(0, xa_be_x64_store_gpr(al_cons('mem-simd', -48), 2, [nil, nil, xa_cmod_new()]))),
    Fails = begin
        _Th1 = nil,
        _Th2 = al_cons(case al_truthy(xa_air_err_p(PosRes)) of
    true -> [pos, al_cdr(PosRes)];
    false -> nil
end, _Th1),
        _Th3 = al_cons(case (al_truthy(xa_air_err_p(NegRes)) andalso
    al_truthy(string_find(NegMsg, "crosses a function boundary", 0))) of
    true -> nil;
    false -> ['neg-abi', NegMsg]
end, _Th2),
        _Th4 = al_cons(case (al_truthy(RedWide) andalso (not al_truthy(RedNarrow))) of
    true -> nil;
    false -> ['wide-reduce', RedWide, RedNarrow]
end, _Th3),
        _Th5 = al_cons(case (al_truthy(xa_be_a64_v_wide_ty_p(V4)) andalso (not al_truthy(xa_be_a64_v_wide_ty_p(V2)))) of
    true -> nil;
    false -> ['a64-wide']
end, _Th4),
        al_cons(case ((LgIr =:= [[2, 0, 5, -64]]) andalso (SgIr =:= [[3, 5, -48, 2]])) of
    true -> nil;
    false -> ['gpr-slot-moves', LgIr, SgIr]
end, _Th5)
    end,
    Bad = xa_be_x64_simd_st_nonnil((Fails ++ xa_be_x64_avx2_dual_selftest()), nil),
    case (Bad =:= nil orelse Bad =:= []) of
        true -> true;
        false -> Bad
    end.

%% Collects the non-nil entries of a failure list.
xa_be_x64_simd_st_nonnil(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_car(Xs)) of
            true -> xa_be_x64_simd_st_nonnil(al_cdr(Xs), Acc);
            false -> xa_be_x64_simd_st_nonnil(al_cdr(Xs), al_cons(al_car(Xs), Acc))
        end
    end.

%% Regression tests for Round 2 peepholes, Rev-NeonPerf3 fixes (stale copy-m on `add d, d` and `jmp-s` edge
%% recording), `imul->lea-sib`, dead-dst `and->test`, `setcc+cmovcc` collapse, and callee-saved frameless recovery.
xa_be_x64_r2_selftest() ->
    Fr0 = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        #{},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    FrCs = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        [al_cons("rbx", -16)],
        #{},
        -32,
        -48,
        -64,
        -80,
        32,
        32,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    Rev1Mov = xa_be_x64_peephole(
        [[0, "xfn_rev1m"], [1, 1, 7], [1, 1, 0], [23, 1, 1], [1, 0, 1], [21]],
        Fr0,
        nil,
        nil
    ),
    Rev1Lea = xa_be_x64_peephole(
        [[0, "xfn_rev1l"], [1, 1, 7], [14, 1, 0, 8], [23, 1, 1], [1, 0, 1], [21]],
        Fr0,
        nil,
        nil
    ),
    Rev2Jmps = xa_be_x64_peephole(
        [
            [0, "xfn_rev2"],
            [1, 1, 7],
            [8, 10],
            [0, 11],
            [4, 0, 0],
            [21],
            [0, 10],
            [10, 1, 7],
            [5, "e", 11],
            [1, 0, 7],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    W2Ir = xa_be_x64_peephole(
        [
            [0, "xfn_w2"],
            [77, 0, 7, 5],
            [1, 2, 6],
            [34, 2, 1],
            [1, 1, 0],
            [31, 1, 7],
            [5, "e", 30],
            [22, 0, 2],
            [140, "l", 8],
            [141, 8],
            [28, 8, 8],
            [76, "ne", 0, 2],
            [0, 30],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    W3Ir = xa_be_x64_remap_callee_saved(
        [
            [0, "xfn_w3"],
            [18, 5],
            [1, 5, 4],
            [20, 0],
            [12, 4, 8],
            [3, 5, -16, 3],
            [1, 3, 7],
            [11, 3, 1],
            [1, 0, 3],
            [2, 3, 5, -16],
            [1, 4, 5],
            [19, 5],
            [21]
        ],
        FrCs,
        nil,
        nil,
        nil
    ),
    Checks = [
        al_cons('rev1m-1', (not al_truthy(xa_be_x64_ir_has_exact_op_p(Rev1Mov, [148, 1, 0, 7, 0, 0])))),
        al_cons('rev1m-2', (not al_truthy(xa_be_x64_ir_has_exact_op_p(Rev1Mov, [148, 0, 0, 7, 0, 0])))),
        al_cons('rev1l-1', (not al_truthy(xa_be_x64_ir_has_exact_op_p(Rev1Lea, [148, 1, 0, 7, 0, 8])))),
        al_cons('rev1l-2', (not al_truthy(xa_be_x64_ir_has_exact_op_p(Rev1Lea, [148, 0, 0, 7, 0, 8])))),
        al_cons('rev2-jmps', xa_be_x64_ir_has_exact_op_p(Rev2Jmps, [10, 7, 7])),
        al_cons('w2-mul5', xa_be_x64_ir_has_exact_op_p(W2Ir, [148, 0, 7, 7, 2, 0])),
        al_cons('w2-shl1', xa_be_x64_ir_has_exact_op_p(W2Ir, [148, 2, 6, 6, 0, 0])),
        al_cons('w2-test', xa_be_x64_ir_has_exact_op_p(W2Ir, [13, 0, 7])),
        al_cons('w2-no-setcc', (not al_truthy(xa_be_x64_ir_has_op_p(W2Ir, 140)))),
        al_cons('w2-cmov', xa_be_x64_ir_has_exact_op_p(W2Ir, [76, "l", 0, 2])),
        al_cons('w3-no-push', (not al_truthy(xa_be_x64_ir_has_op_p(W3Ir, 18)))),
        al_cons('w3-no-pop', (not al_truthy(xa_be_x64_ir_has_op_p(W3Ir, 19))))
    ],
    case al_truthy(xa_be_x64_all_pairs_t(Checks)) of
        true -> true;
        false -> Checks
    end.

%% Selftest helper: true when some instruction of `ir` has opcode `op` and operand `val` at index `idx`.
xa_be_x64_ir_has_op_at_p(Ir, Op, Idx, Val) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Ir)) andalso
            (al_car(al_car(Ir)) =:= Op) andalso
            (al_nth(Idx, al_car(Ir)) =:= Val)) of
            true -> true;
            false -> xa_be_x64_ir_has_op_at_p(al_cdr(Ir), Op, Idx, Val)
        end
    end.

%% Round-3 codegen regressions: fused `lea`+`test` tag checks (and the multi-use mutant that must keep `and`),
%% loop rotation of an aligned loop, back-edge test duplication of an unaligned loop, alignment dropped for a loop
%% that calls, small return-block duplication, redundant-lea elimination and branch-free ctz/clz.
xa_be_x64_cg3_selftest() ->
    Fr0 = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        #{},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    Cmod0 = xa_cmod_new(),
    Src = "(air-module cg3_mod\n                 (func cg3_tag ((x val)) -> (val)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret x))\n                   (block no () (= (v val) (h.const nil)) (ret v)))\n                 (func cg3_tag2 ((x val)) -> (i64)\n                   (attrs (effects read) (caps))\n                   (block entry ((x val))\n                     (= (l0 i64) (l.val.bits x))\n                     (= (l1 i64) (l.and l0 (i 7)))\n                     (= (c b1) (l.eq l1 (i 1)))\n                     (br c yes no))\n                   (block yes () (ret l1))\n                   (block no () (ret l1)))\n                 (func cg3_ctz ((x i64)) -> (i64)\n                   (attrs (effects) (caps))\n                   (block entry ((x i64))\n                     (= (tz i64) (l.ctz x))\n                     (= (lz i64) (l.clz x))\n                     (= (sm i64) (l.add tz lz))\n                     (ret sm))))",
    Pr = xa_air_parse_str(Src),
    Md = case al_truthy(al_car(Pr)) of
        true -> al_cdr(Pr);
        false -> nil
    end,
    Res = case (Md =:= nil orelse Md =:= []) of
        true -> xa_air_err("cg3 parse");
        false -> xa_be_x64_compile_mod(Md, #{}, Cmod0, nil)
    end,
    Irs = case al_truthy(xa_air_err_p(Res)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Res))
    end,
    TagIr = case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> al_nth(0, Irs)
    end,
    Tag2Ir = case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> al_nth(1, Irs)
    end,
    CtzIr = case (Irs =:= nil orelse Irs =:= []) of
        true -> nil;
        false -> al_nth(2, Irs)
    end,
    RotIr = xa_be_x64_peephole(
        [
            [0, "xfn_cg3r"],
            [4, 0, 0],
            [4, 1, 10],
            [51],
            [0, 20],
            [22, 0, 1],
            [5, "ge", 30],
            [0, 21],
            [11, 0, 1],
            [7, 20],
            [0, 30],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    InvIr = xa_be_x64_peephole(
        [
            [0, "xfn_cg3i"],
            [4, 0, 0],
            [0, 20],
            [10, 0, 100],
            [5, "ge", 30],
            [0, 21],
            [11, 0, 1],
            [7, 20],
            [0, 30],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    CallIr = xa_be_x64_peephole(
        [
            [0, "xfn_cg3c"],
            [4, 3, 0],
            [51],
            [0, 20],
            [10, 3, 100],
            [5, "ge", 30],
            [0, 21],
            [9, "rt_cg3_probe"],
            [11, 3, 1],
            [7, 20],
            [0, 30],
            [1, 0, 3],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    LeaIr = xa_be_x64_peephole(
        [
            [0, "xfn_cg3l"],
            [14, 0, 7, -1],
            [13, 0, 7],
            [5, "ne", 30],
            [0, 21],
            [14, 0, 7, -1],
            [2, 1, 0, 16],
            [23, 1, 0],
            [1, 0, 1],
            [21],
            [0, 30],
            [4, 0, 7],
            [21]
        ],
        Fr0,
        nil,
        nil
    ),
    Checks = [
        al_cons(parse, (not (Md =:= nil orelse Md =:= []))),
        al_cons(compile, (not al_truthy(xa_air_err_p(Res)))),
        al_cons('ir-check', case (not (Irs =:= nil orelse Irs =:= [])) of
            true ->
                xa_be_x64_check_all_fns_ir(Irs, xa_air_mod_funcs(Md));
            false -> nil
        end),
        al_cons('tag-test', xa_be_x64_ir_has_op_at_p(TagIr, 13, 2, 7)),
        al_cons('tag-lea', xa_be_x64_ir_has_op_at_p(TagIr, 14, 3, -1)),
        al_cons('tag-no-and', (not al_truthy(xa_be_x64_ir_has_op_p(TagIr, 31)))),
        al_cons('tag-no-cmp1', (not al_truthy(xa_be_x64_ir_has_cmp_imm_p(TagIr, 1)))),
        al_cons('tag2-keeps-and', xa_be_x64_ir_has_op_p(Tag2Ir, 31)),
        al_cons('ctz-bsf', xa_be_x64_ir_has_op_p(CtzIr, 78)),
        al_cons('clz-bsr', xa_be_x64_ir_has_op_p(CtzIr, 139)),
        al_cons('ctz-cmov', (xa_be_x64_ir_count_op(CtzIr, 76, 0) >= 2)),
        al_cons('rot-inv', xa_be_x64_ir_has_exact_op_p(RotIr, [5, "l", 21])),
        al_cons('rot-no-exit', (not al_truthy(xa_be_x64_ir_has_exact_op_p(RotIr, [5, "ge", 30])))),
        al_cons('rot-entry', xa_be_x64_ir_has_exact_op_p(RotIr, [7, 20])),
        al_cons('rot-align', xa_be_x64_ir_has_op_p(RotIr, 51)),
        al_cons('rot-order', (xa_be_x64_ir_index_exact(RotIr, [0, 21], 0) < xa_be_x64_ir_index_exact(RotIr, [0, 20], 0))),
        al_cons('inv-copy', xa_be_x64_ir_has_exact_op_p(InvIr, [5, "l", 21])),
        al_cons('inv-ret-dup', (xa_be_x64_ir_count_op(InvIr, 21, 0) =:= 2)),
        al_cons('call-no-align', (not al_truthy(xa_be_x64_ir_has_op_p(CallIr, 51)))),
        al_cons('lea-cse', (xa_be_x64_ir_count_op(LeaIr, 14, 0) =:= 1))
    ],
    case al_truthy(xa_be_x64_all_pairs_t(Checks)) of
        true -> true;
        false -> Checks
    end.

%% Return true if every `(name . ok)` pair in `xs` has a truthy `cdr`.
xa_be_x64_all_pairs_t(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (not al_truthy(al_cdr(al_car(Xs)))) of
            true -> nil;
            false -> xa_be_x64_all_pairs_t(al_cdr(Xs))
        end
    end.

%% Self-test the steady-state -O2 machine passes on hand-built IR: branch-site stub hoisting (and its refusal when the
%% destination stays live around a `pause` spin loop), join-reload forwarding, runtime tail-call conversion, and
%% stack-guard sinking onto trap frames (refused when a call is reachable before any frame push). Returns t or the
%% name of the failing check.
xa_be_x64_steady_selftest(Cmod0) ->
    Pro = [[0, "xfn_sst"], [18, 5], [1, 5, 4], [20, 0], [12, 4, 16]],
    HoistIn = xa_append_fast(
        Pro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [4, 1, 5],
            [7, ".Lt"],
            [0, ".Ls"],
            [1, 1, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 0, 1],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    HoistOut = xa_be_x64_stub_hoist(HoistIn, nil, nil, -1000000000),
    HoistOk = case (xa_be_x64_ir_index_exact(HoistOut, [1, 1, 0], 0) =:= 6) of
        true ->
            xa_be_x64_ir_has_exact_op_p(HoistOut, [5, "ne", ".Lt"]);
        false -> nil
    end,
    SpinIn = xa_append_fast(
        Pro,
        [
            [4, 0, 0],
            [4, 1, 0],
            [0, ".Lloop"],
            [16, 2, "xd_spin_flag"],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [75],
            [11, 1, 1],
            [10, 1, 256],
            [5, "l", ".Lloop"],
            [7, ".Lexit"],
            [0, ".Ls"],
            [4, 0, 1],
            [7, ".Lexit"],
            [0, ".Lexit"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    SpinOut = xa_be_x64_stub_hoist(SpinIn, nil, nil, -1000000000),
    SpinOk = (SpinOut =:= SpinIn),
    JrfOut = xa_be_x64_join_reload_fwd(
        xa_append_fast(
            Pro,
            [
                [0, ".L1"],
                [3, 5, -24, 6],
                [10, 2, 32],
                [5, "g", ".Lj"],
                [11, 6, 8],
                [3, 5, -24, 6],
                [0, ".Lj"],
                [2, 0, 5, -24],
                [1, 4, 5],
                [19, 5],
                [21]
            ]
        )
    ),
    JrfOk = case al_truthy(xa_be_x64_ir_has_exact_op_p(JrfOut, [1, 0, 6])) of
        true ->
            (not al_truthy(xa_be_x64_ir_has_exact_op_p(JrfOut, [2, 0, 5, -24])));
        false -> nil
    end,
    RtcIn = [
        [0, "xfn_rtc"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [18, 3],
        [9, "rt_b_cons"],
        [2, 3, 5, -16],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    RtcOut = xa_be_x64_rt_tailcall(RtcIn, nil),
    RtcOk = ((al_car(lists:reverse(RtcOut)) =:= [7, "rt_b_cons"]) andalso
        (not al_truthy(xa_be_x64_ir_has_op_p(RtcOut, 9))) andalso
        (xa_be_x64_rt_tailcall([[9, "rt_b_vec_ref"], [1, 4, 5], [19, 5], [21]], nil) =:= [[9, "rt_b_vec_ref"], [1, 4, 5], [19, 5], [21]]) andalso
        (xa_be_x64_rt_tailcall([[9, "rt_b_custom_unknown"], [1, 4, 5], [19, 5], [21]], nil) =:= [[9, "rt_b_custom_unknown"], [1, 4, 5], [19, 5], [21]]) andalso
        ((xa_be_x64_steady_prescan(RtcIn, nil, nil, nil, 0) band 10) =:= 2) andalso
        ((xa_be_x64_steady_prescan(al_cons([14, 7, 5, -40], RtcIn), nil, nil, nil, 0) band 8) =:= 8)),
    GsIn = [
        [0, "xfn_gs"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [28, 7, 7],
        [5, "e", ".Ltrap"],
        [1, 0, 7],
        [21],
        [0, ".Ltrap"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_type"],
        [75]
    ],
    GsOut = xa_be_x64_guard_sink(GsIn, Cmod0),
    GsOk = ((xa_be_x64_ir_index_exact(GsOut, [70, 11, 504], 0) =:= 6) andalso
        (al_nth(9, GsOut) =:= [18, 5])),
    GsCallIn = [
        [0, "xfn_gs2"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [28, 7, 7],
        [5, "e", ".Ltrap"],
        [9, "rt_b_cons"],
        [21],
        [0, ".Ltrap"],
        [18, 5],
        [1, 5, 4],
        [9, "rt_err_type"],
        [75]
    ],
    GsCallOk = (xa_be_x64_guard_sink(GsCallIn, Cmod0) =:= GsCallIn),
    GcPro = [[0, "xfn_gc_hoist2"], [18, 5], [1, 5, 4], [20, 2], [12, 4, 32]],
    GcIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [9, "rt_alloc"],
            [3, 5, -16, 0],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -16, 1],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    GcOk = (xa_be_x64_stub_hoist(GcIn, nil, nil, -1000000000) =:= GcIn),
    RawIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [10, 0, 7],
            [5, "ne", ".Ls"],
            [9, "rt_alloc"],
            [3, 5, -40, 0],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -40, 1],
            [7, ".Lt"],
            [0, ".Lt"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    RawOk = xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(RawIn, nil, nil, -1000000000), [5, "ne", ".Lt"]),
    SibOk = ((xa_be_x64_sh_slot_touch([44, 0, 7, 5], -16, nil) =:= use) andalso
        (xa_be_x64_sh_slot_touch([45, 7, 5, 0], -16, nil) =:= use) andalso
        (xa_be_x64_sh_slot_touch([1, 4, 5], -16, nil) =:= kill) andalso
        (xa_be_x64_sh_slot_touch([9, "rt_alloc"], -16, true) =:= use) andalso
        al_null(xa_be_x64_sh_slot_touch([9, "rt_alloc"], -40, nil))),
    GrowOk = case al_truthy(xa_be_x64_gs_grow_p([11, 4, -8])) of
        true ->
            case al_truthy(xa_be_x64_gs_grow_p([24, 4, 0])) of
                true ->
                    case al_truthy(xa_be_x64_gs_grow_p([14, 4, 4, -64])) of
                        true ->
                            case al_truthy(xa_be_x64_gs_grow_p([72, 5, -16, 4])) of
                                true ->
                                    case al_truthy(xa_be_x64_gs_grow_p([73, 5, -16, 4])) of
                                        true ->
                                            case al_truthy(xa_be_x64_gs_grow_p([177, 4])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_sh_rbp_escape_p([71, 70056, 5])) of
                                                        true ->
                                                            (not al_truthy(xa_be_x64_gs_grow_p([11, 4, 8])));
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
    end,
    NlSlotIn = [
        [0, "xfn_nl_slot"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 48],
        [3, 5, -40, 7],
        [0, ".L1"],
        [10, 6, 0],
        [5, "ne", ".Ls"],
        [10, 2, 10],
        [5, "ae", "xjtd_0"],
        [3, 5, -40, 1],
        [15, 11, "xjtbl_0"],
        [44, 11, 11, 2],
        [60, 11],
        [0, ".Ls"],
        [3, 5, -40, 8],
        [7, ".Lt"],
        [0, "xjtd_0"],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lt"],
        [2, 0, 5, -40],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NlSlotOk = (xa_be_x64_stub_hoist(NlSlotIn, nil, nil, -1000000000) =:= NlSlotIn),
    NlR11In = [
        [0, "xfn_nl_r11"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 16],
        [0, ".L1"],
        [10, 6, 0],
        [5, "ne", ".Ls"],
        [7, "xjtd_0"],
        [0, ".Ls"],
        [4, 11, 999],
        [7, ".Lt"],
        [0, "xjtd_0"],
        [1, 0, 11],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lt"],
        [1, 0, 11],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    NlR11Ok = (xa_be_x64_stub_hoist(NlR11In, nil, nil, -1000000000) =:= NlR11In),
    NlGsCallIn = [
        [0, "xfn_nl_gsc"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [10, 2, 10],
        [5, "ae", "xjtd_0"],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [12, 4, 16],
        [9, "rt_b_cons"],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, "xjtd_0"],
        [9, "rt_b_cons"],
        [21]
    ],
    NlGsCallOk = (xa_be_x64_guard_sink(NlGsCallIn, Cmod0) =:= NlGsCallIn),
    NlGsFlIn = [
        [0, "xfn_nl_gsf"],
        [70, 11, 504],
        [22, 4, 11],
        [5, "be", "rt_sb_stack_err"],
        [10, 7, 0],
        [5, "e", ".Lret"],
        [10, 6, 5],
        [18, 5],
        [1, 5, 4],
        [20, 0],
        [7, "xjtd_0"],
        [0, "xjtd_0"],
        [76, "g", 0, 7],
        [1, 4, 5],
        [19, 5],
        [21],
        [0, ".Lret"],
        [4, 0, 0],
        [21]
    ],
    NlGsFlOk = (xa_be_x64_guard_sink(NlGsFlIn, Cmod0) =:= NlGsFlIn),
    FxOks = xa_be_x64_steady_selftest_fx(Cmod0, GcPro),
    FxGuardOk = al_nth(0, FxOks),
    FxSeteOk = al_nth(1, FxOks),
    XtOk = al_nth(2, FxOks),
    FxGrootIn = nil,
    case (not al_truthy(HoistOk)) of
        true -> 'stub-hoist';
        false -> case (not al_truthy(SpinOk)) of
            true -> 'stub-hoist-spin-pause';
            false -> case (not al_truthy(JrfOk)) of
                true -> 'join-reload-fwd';
                false -> case (not al_truthy(RtcOk)) of
                    true -> 'rt-tailcall';
                    false -> case (not al_truthy(GsOk)) of
                        true -> 'guard-sink';
                        false -> case (not al_truthy(GsCallOk)) of
                            true -> 'guard-sink-call-reach';
                            false -> case (not al_truthy(GcOk)) of
                                true -> 'stub-hoist-gc-root-slot';
                                false -> case (not al_truthy(RawOk)) of
                                    true -> 'stub-hoist-raw-slot';
                                    false -> case (not al_truthy(SibOk)) of
                                        true -> 'slot-touch-sib-rbp';
                                        false -> case (not al_truthy(GrowOk)) of
                                            true -> 'guard-sink-rsp-write';
                                            false -> case (not al_truthy(NlSlotOk)) of
                                                true -> 'stub-hoist-nonlocal-slot';
                                                false -> case (not al_truthy(NlR11Ok)) of
                                                    true -> 'stub-hoist-nonlocal-r11';
                                                    false -> case (not al_truthy(NlGsCallOk)) of
                                                        true -> 'guard-sink-nonlocal-call';
                                                        false -> case (not al_truthy(NlGsFlOk)) of
                                                            true -> 'guard-sink-nonlocal-flags';
                                                            false -> case (not al_truthy(FxGuardOk)) of
                                                                true -> 'stub-hoist-fx-guard-r1';
                                                                false -> case (not al_truthy(FxSeteOk)) of
                                                                    true -> 'stub-hoist-sete-narrow';
                                                                    false -> case (not al_truthy(XtOk)) of
                                                                        true -> 'fix-ext-jcc-stripped-frame';
                                                                        false -> case (not al_truthy(xa_be_x64_steady_ovf_r11_ok_p())) of
                                                                            true -> 'tc-ovf-r11-dead-cfg';
                                                                            false -> true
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

%% Verify `xa-be-x64-tc-ovf-leaf-fwd` drops trailing dead `(70 11 600)` across `test`/`jcc`, keeps live `r11`,
%% and never treats `bsr`/`bsf` (ops 78/139, destination unchanged on zero source on AMD) as killing `r11`.
% local
xa_be_x64_steady_ovf_r11_ok_p() ->
    IrDead = [
        [0, "xfn_d"],
        [70, 11, 600],
        [3, 5, -96, 11],
        [150, 200, 0],
        [29, 7, 7],
        [5, "ne", ".Lt"],
        [2, 0, 5, -96],
        [21],
        [0, ".Lt"],
        [1, 6, 7],
        [9, "rt_err_i64_val"]
    ],
    OutDead = xa_be_x64_tc_ovf_leaf_fwd(IrDead),
    IrLive = [
        [0, "xfn_l"],
        [70, 11, 600],
        [3, 5, -96, 11],
        [150, 200, 0],
        [29, 7, 7],
        [5, "ne", ".Lt"],
        [2, 0, 5, -96],
        [21],
        [0, ".Lt"],
        [1, 0, 11],
        [21]
    ],
    OutLive = xa_be_x64_tc_ovf_leaf_fwd(IrLive),
    IrBsr = [[0, "xfn_b"], [70, 11, 600], [3, 5, -96, 11], [78, 11, 7], [1, 0, 11], [21]],
    OutBsr = xa_be_x64_tc_ovf_leaf_fwd(IrBsr),
    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(OutDead, [70, 11, 600]))) of
        true ->
            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutDead, [70, 0, 600])) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutLive, [70, 11, 600])) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_exact_op_p(OutLive, [70, 0, 600])) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(OutBsr, [70, 11, 600])) of
                                        true ->
                                            (not al_truthy(xa_be_x64_r11_dead_cfg_p([[1, 0, 7]], #{}, nil)));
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

%% Fixnum-guard R1 preservation, sete-narrow refusal, and `xa-be-x64-fix-ext-jcc` stripped-frame xt tests; returns
%% `(fx-guard-ok fx-sete-ok xt-ok)` for `xa-be-x64-steady-selftest`.
xa_be_x64_steady_selftest_fx(Cmod0, GcPro) ->
    FxGrootIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [4, 11, 3],
            [37, 0, 11],
            [13, 0, 7],
            [5, "e", ".Ls"],
            [142, 5, -24, 7],
            [9, "rt_b_cons"],
            [7, ".Lt"],
            [0, ".Ls"],
            [3, 5, -24, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxOrIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [25, 0, 6],
            [13, 0, 7],
            [5, "e", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lt"],
            [0, ".Lt"],
            [3, 5, -24, 6],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxAndIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [31, 0, 7],
            [28, 0, 0],
            [5, "ne", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lend"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxRldIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [3, 5, -56, 7],
            [2, 1, 5, -56],
            [13, 1, 7],
            [5, "e", ".Ls"],
            [4, 8, 7],
            [9, "rt_b_cons"],
            [7, ".Lend"],
            [0, ".Ls"],
            [4, 8, 16],
            [7, ".Lt"],
            [0, ".Lt"],
            [2, 0, 5, -56],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxImplIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxImpl2In = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 6, 7],
            [4, 11, 3],
            [37, 6, 11],
            [1, 1, 6],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 8, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 8, 6],
            [7, ".Lt"],
            [0, ".Lt"],
            [3, 5, -24, 8],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxRawslotIn = [
        [0, "xfn_p"],
        [18, 5],
        [1, 5, 4],
        [20, 4],
        [20, 7],
        [20, 7],
        [20, 7],
        [20, 7],
        [12, 4, 16],
        [0, ".L1"],
        [1, 0, 7],
        [4, 11, 3],
        [37, 0, 11],
        [13, 0, 7],
        [5, "e", ".Ls"],
        [3, 5, -56, 6],
        [9, "rt_b_cons"],
        [7, ".Lend"],
        [0, ".Ls"],
        [3, 5, -56, 0],
        [7, ".Lt"],
        [0, ".Lt"],
        [4, 2, 8],
        [2, 1, 5, -56],
        [3, 5, -40, 1],
        [9, "rt_b_cons"],
        [0, ".Lend"],
        [1, 4, 5],
        [19, 5],
        [21]
    ],
    FxGuardOk = ((xa_be_x64_stub_hoist(FxGrootIn, nil, nil, -1000000000) =:= FxGrootIn) andalso
        (xa_be_x64_stub_hoist(FxOrIn, nil, nil, -1000000000) =:= FxOrIn) andalso
        (xa_be_x64_stub_hoist(FxAndIn, nil, nil, -1000000000) =:= FxAndIn) andalso
        (xa_be_x64_stub_hoist(FxRldIn, nil, nil, -1000000000) =:= FxRldIn) andalso
        (xa_be_x64_stub_hoist(FxImplIn, nil, nil, -1000000000) =:= FxImplIn) andalso
        (xa_be_x64_stub_hoist(FxImpl2In, nil, nil, -1000000000) =:= FxImpl2In) andalso
        (xa_be_x64_stub_hoist(FxRawslotIn, nil, nil, -1000000000) =:= FxRawslotIn)),
    FxSeteGIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "g", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxSeteLdIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [2, 3, 5, -24],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxSeteCmovIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [76, "ne", 2, 6],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxSeteWkIn = xa_append_fast(
        GcPro,
        [
            [0, ".L1"],
            [1, 0, 7],
            [1, 1, 0],
            [31, 1, 7],
            [140, "e", 2],
            [141, 2],
            [7, ".L2"],
            [0, ".L2"],
            [2, 0, 5, -24],
            [28, 2, 2],
            [5, "ne", ".Ls"],
            [4, 3, 7],
            [7, ".Lend"],
            [0, ".Ls"],
            [1, 3, 0],
            [7, ".Lt"],
            [0, ".Lt"],
            [9, "rt_b_cons"],
            [0, ".Lend"],
            [1, 4, 5],
            [19, 5],
            [21]
        ]
    ),
    FxSeteOk = case al_truthy(xa_be_x64_ir_has_exact_op_p(xa_be_x64_stub_hoist(FxSeteGIn, nil, nil, -1000000000), [5, "g", ".Lt"])) of
        true ->
            case al_truthy(xa_be_x64_ir_has_exact_op_p(
                xa_be_x64_stub_hoist(FxSeteLdIn, nil, nil, -1000000000),
                [5, "ne", ".Lt"]
            )) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(
                        xa_be_x64_stub_hoist(FxSeteCmovIn, nil, nil, -1000000000),
                        [5, "ne", ".Lt"]
                    )) of
                        true ->
                            xa_be_x64_ir_has_exact_op_p(
                                xa_be_x64_stub_hoist(FxSeteWkIn, nil, nil, -1000000000),
                                [5, "ne", ".Lt"]
                            );
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    XtIn = [[0, "xfn_xt"], [28, 7, 7], [5, "e", ".Ltail"], [4, 0, 7], [21], [0, ".Ltail"], [7, "rt_b_map_get"]],
    XtFr = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        #{},
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    XtOk = ((al_car(xa_be_x64_fix_ext_jcc(XtIn, XtFr, Cmod0, nil)) =:= XtIn) andalso
        (not al_truthy(xa_be_x64_ir_has_exact_op_p(
            al_car(xa_be_x64_fix_ext_jcc(XtIn, XtFr, Cmod0, true)),
            [5, "e", ".Ltail"]
        )))),
    [FxGuardOk, FxSeteOk, XtOk].

%% Self-test the x86-64 >4 KiB frame-sized stack guard emission (plus <=4 KiB 3-inst fast guard preservation)
%% and strict guard-checker enforcement of minimum frame size and skip-target matching.
xa_be_x64_guard_selftest(Cmod0) ->
    Pr = xa_air_parse_str("(air-module x64_sg_mod (attrs privileged)\n                  (func bigf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 8192)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v)))\n                  (func smallf_alloca ((x i64)) -> (i64)\n                    (attrs (effects read write) (caps))\n                    (block entry ((x i64))\n                      (= (buf ptr) (l.alloca (i 64)))\n                      (l.store (type i64) buf (i 0) x)\n                      (= (v i64) (l.load (type i64) buf (i 0)))\n                      (ret v))))"),
    M = case al_truthy(al_car(Pr)) of
        true -> al_cdr(Pr);
        false -> nil
    end,
    Fmap = al_put(al_put(#{}, "bigf_alloca", ["xfn_bigf_alloca", "xclo_bigf_alloca", 1]), "smallf_alloca", ["xfn_smallf_alloca", "xclo_smallf_alloca", 1]),
    Cr = case (M =:= nil orelse M =:= []) of
        true -> xa_air_err("parse");
        false -> xa_be_x64_compile_mod_opts(M, Fmap, Cmod0, nil, true)
    end,
    Irs = case al_truthy(xa_air_err_p(Cr)) of
        true -> nil;
        false -> al_nth(0, al_cdr(Cr))
    end,
    BigIr = case (is_list(Irs) andalso Irs =/= []) of
        true -> al_nth(0, Irs);
        false -> nil
    end,
    SmlIr = case ((is_list(Irs) andalso Irs =/= []) andalso al_pairp(al_cdr(Irs))) of
        true -> al_nth(1, Irs);
        false -> nil
    end,
    BadFast = xa_be_x64_check_ir_full(
        [[0, "xfn_bf"], [70, 11, 504], [22, 4, 11], [5, "be", "rt_sb_stack_err"], [21]],
        nil,
        0,
        nil,
        8208
    ),
    BadSmall = xa_be_x64_check_ir_full(
        [
            [0, "xfn_bs"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lsg_0"],
            [11, 11, 4112],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        nil,
        0,
        nil,
        8208
    ),
    BadSkip = xa_be_x64_check_ir_full(
        [
            [0, "xfn_bk"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lwrong"],
            [11, 11, 8208],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        nil,
        0,
        nil,
        8208
    ),
    OkBig = xa_be_x64_check_ir_full(
        [
            [0, "xfn_ok"],
            [70, 11, 504],
            [28, 11, 11],
            [5, "e", ".Lsg_0"],
            [11, 11, 8208],
            [5, "b", "rt_sb_stack_err"],
            [22, 4, 11],
            [5, "be", "rt_sb_stack_err"],
            [0, ".Lsg_0"],
            [21]
        ],
        nil,
        0,
        nil,
        8208
    ),
    OkAl16 = xa_be_x64_check_ir_full([[51], [0, "rt_al16"], [21]], nil, 0, true, 0),
    OkAl32 = xa_be_x64_check_ir_full([[191], [0, "rt_al32"], [21]], nil, 0, true, 0),
    BadAl = xa_be_x64_check_ir_full([[51], [21]], nil, 0, true, 0),
    Ok = case (not al_truthy(xa_air_err_p(Cr))) of
        true ->
            case (is_list(BigIr) andalso BigIr =/= []) of
                true ->
                    case al_truthy(xa_be_x64_chk_guard_at_p(al_cdr(BigIr), 8208)) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_exact_op_p(BigIr, [28, 11, 11])) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(BigIr, [5, "b", "rt_sb_stack_err"])) of
                                        true ->
                                            case (is_list(SmlIr) andalso SmlIr =/= []) of
                                                true ->
                                                    case al_truthy(xa_be_x64_chk_guard_at_p(al_cdr(SmlIr), 0)) of
                                                        true ->
                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(SmlIr, [28, 11, 11]))) of
                                                                true ->
                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(SmlIr, [5, "b", "rt_sb_stack_err"]))) of
                                                                        true ->
                                                                            case al_null(al_car(BadFast)) of
                                                                                true ->
                                                                                    case al_null(al_car(BadSmall)) of
                                                                                        true ->
                                                                                            case al_null(al_car(BadSkip)) of
                                                                                                true ->
                                                                                                    case al_truthy(al_car(OkBig)) of
                                                                                                        true ->
                                                                                                            case al_truthy(al_car(OkAl16)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(al_car(OkAl32)) of true -> al_null(al_car(BadAl)); false -> nil end;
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
    end,
    case al_truthy(Ok) of
        true -> true;
        false ->
            [
                cr,
                (not al_truthy(xa_air_err_p(Cr))),
                big,
                case (is_list(BigIr) andalso BigIr =/= []) of
                    true ->
                        xa_be_x64_chk_guard_at_p(al_cdr(BigIr), 8208);
                    false -> nil
                end,
                sml,
                case (is_list(SmlIr) andalso SmlIr =/= []) of
                    true ->
                        xa_be_x64_chk_guard_at_p(al_cdr(SmlIr), 0);
                    false -> nil
                end,
                bf,
                al_car(BadFast),
                bs,
                al_car(BadSmall),
                bk,
                al_car(BadSkip),
                ok,
                al_car(OkBig)
            ]
    end.

%% Count post-prologue nil-scrub stores `(142 5 off 7)` (`off < -8`) appearing after the first local label.
% local
xa_be_x64_count_body_nil_scrubs(Xs, SeenLbl, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Xs),
            Op = al_car(Ins),
            Sl = case SeenLbl of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Op =:= 0) of true -> xa_be_x64_peep_local_lbl_p(al_nth(1, Ins)); false -> nil end
            end,
            Hit = case al_truthy(Sl) of
                true ->
                    ((Op =:= 142) andalso
                        (al_nth(1, Ins) =:= 5) andalso
                        (al_nth(2, Ins) < -8) andalso
                        (al_nth(3, Ins) =:= 7));
                false -> nil
            end,
            xa_be_x64_count_body_nil_scrubs(
                al_cdr(Xs),
                Sl,
                case al_truthy(Hit) of
                    true -> al_wrap((Acc + 1));
                    false -> Acc
                end
            )
    end.

%% Verify loop-header dead GC-slot scrubbing declines fast RA (no backward liveness) and safepoint-free loops,
%% while still scrubbing dead assigned GC slots on allocating loops. Raises on failure.
xa_be_x64_backedge_scrub_selftest() ->
    Src = "(air-module bs_scrub\n              (func f_pure_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (a val) (call.rt (sym rt_b_cons) x x))\n                  (= (b val) (call.rt (sym rt_b_cons) a x))\n                  (= (c val) (call.rt (sym rt_b_cons) b a))\n                  (= (d val) (call.rt (sym rt_b_cons) c b))\n                  (= (e val) (call.rt (sym rt_b_cons) d c))\n                  (= (f1 val) (call.rt (sym rt_b_cons) e a))\n                  (= (f2 val) (call.rt (sym rt_b_cons) f1 b))\n                  (= (f3 val) (call.rt (sym rt_b_cons) f2 c))\n                  (= (f4 val) (call.rt (sym rt_b_cons) f3 d))\n                  (jump (lh (i 0) (i 0))))\n                (block lh ((i i64) (acc i64)) (attrs loop-header)\n                  (= (c0 b1) (l.ge i n))\n                  (br c0 exit body))\n                (block body ()\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (na i64) (l.xor acc ni))\n                  (jump (lh ni na)))\n                (block exit ()\n                  (= (r val) (call.rt (sym rt_b_cons) x x))\n                  (ret r)))\n              (func f_fast_edge ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (= (k val) (call.rt (sym rt_b_cons) x x))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (u val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (ni i64) (l.add i (i 1)))\n                  (= (eq2 b1) (l.eq i (i 2)))\n                  (br eq2 (lh ni k) (lh ni u)))\n                (block exit ()\n                  (ret acc)))\n              (func f_alloc_lp ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val) (n i64))\n                  (jump (lh (i 0) x)))\n                (block lh ((i i64) (acc val)) (attrs loop-header)\n                  (= (c b1) (l.ge i n))\n                  (br c exit body))\n                (block body ()\n                  (= (t1 val) (call.rt (sym rt_b_cons) acc acc))\n                  (= (t2 val) (call.rt (sym rt_b_cons) t1 acc))\n                  (= (t3 val) (call.rt (sym rt_b_cons) t2 acc))\n                  (= (t4 val) (call.rt (sym rt_b_cons) t3 acc))\n                  (= (t5 val) (call.rt (sym rt_b_cons) t4 acc))\n                  (= (t6 val) (call.rt (sym rt_b_cons) t5 t1))\n                  (= (t7 val) (call.rt (sym rt_b_cons) t6 t2))\n                  (= (t8 val) (call.rt (sym rt_b_cons) t7 t3))\n                  (= (t9 val) (call.rt (sym rt_b_cons) t8 t4))\n                  (= (ni i64) (l.add i (i 1)))\n                  (jump (lh ni t9)))\n                (block exit ()\n                  (ret acc))))",
    Pr = xa_air_parse_str(Src),
    RFull = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), nil);
        false -> xa_air_err("bs parse")
    end,
    RFast = case al_truthy(al_car(Pr)) of
        true -> xa_be_x64_compile_mod(al_cdr(Pr), #{}, xa_cmod_new(), true);
        false -> xa_air_err("bs parse")
    end,
    IrsFull = case al_truthy(xa_air_err_p(RFull)) of
        true -> nil;
        false -> al_nth(0, al_cdr(RFull))
    end,
    IrsFast = case al_truthy(xa_air_err_p(RFast)) of
        true -> nil;
        false -> al_nth(0, al_cdr(RFast))
    end,
    case ((is_list(IrsFull) andalso IrsFull =/= []) andalso
        (is_list(IrsFast) andalso IrsFast =/= []) andalso
        (xa_be_x64_count_body_nil_scrubs(al_nth(0, IrsFull), nil, 0) =:= 0) andalso
        (xa_be_x64_count_body_nil_scrubs(al_nth(1, IrsFast), nil, 0) =:= 0) andalso
        (xa_be_x64_count_body_nil_scrubs(al_nth(2, IrsFull), nil, 0) > 0)) of
        true -> true;
        false ->
            error(("x64 selftest: backedge scrub: " ++ al_str([
    case al_truthy(xa_air_err_p(RFull)) of
        true -> RFull;
        false -> ok
    end,
    case al_truthy(xa_air_err_p(RFast)) of
        true -> RFast;
        false -> ok
    end,
    case (is_list(IrsFull) andalso IrsFull =/= []) of
        true -> xa_be_x64_count_body_nil_scrubs(al_nth(0, IrsFull), nil, 0);
        false -> -1
    end,
    case (is_list(IrsFast) andalso IrsFast =/= []) of
        true -> xa_be_x64_count_body_nil_scrubs(al_nth(1, IrsFast), nil, 0);
        false -> -1
    end,
    case (is_list(IrsFull) andalso IrsFull =/= []) of
        true -> xa_be_x64_count_body_nil_scrubs(al_nth(2, IrsFull), nil, 0);
        false -> -1
    end
])))
    end.

%% Comprehensive built-in self-test covering runtime ABIs, full/fast RA codegen, SIMD/FP/atomics,
%% arenas/catches, privileged ops, SIB addressing, branch fusion, jump tables, and frameless retry.
%% Main entry point of x86-64 backend selftest: parses an AIR-L test module and cascades check batches.
xa_be_x64_selftest() ->
    _JtblMaskCheck = xa_be_x64_jtbl_mask_selftest(),
    _BsScrubCheck = xa_be_x64_backedge_scrub_selftest(),
    _PeepSextCheck = xa_be_x64_peep_sext_selftest(),
    _PeepCtzCheck = xa_be_x64_peep_ctz_selftest(),
    _RotateCheck = xa_be_x64_rotate_selftest(),
    _MmioCheck = xa_be_x64_mmio_selftest(),
    _CrfDemoteCheck = xa_be_x64_crf_demote_selftest(),
    _NhrHardenCheck = xa_be_x64_nhr_harden_selftest(),
    _DssNhrCheck = xa_be_x64_dss_nhr_selftest(),
    _VsibCheck = xa_be_x64_vsib_selftest(),
    _RawMvPeepCheck = xa_be_x64_raw_mv_peep_selftest(),
    _NoopTmpsaveCheck = xa_be_x64_noop_tmpsave_selftest(),
    _WordAbiCheck = xa_word_abi_selftest(),
    AbiVec = xa_be_x64_rt_abi("rt_b_vec"),
    AbiCons = xa_be_x64_rt_abi("rt_b_cons"),
    AbiFxadd = xa_be_x64_rt_abi("rt_b_fx_add"),
    AbiVsum = xa_be_x64_rt_abi("rt_b_i64_vec_sum"),
    AbiAuw = xa_be_x64_rt_abi("rt_arena_unwind_to"),
    AbiSelf = xa_be_x64_rt_abi("rt_b_self"),
    AbiUnk = xa_be_x64_rt_abi("rt_b_custom_unknown"),
    AbiSchk = xa_be_x64_rt_abi("rt_slice_chk"),
    AbiSrstr = xa_be_x64_rt_abi("rt_str_range_to_str"),
    AbiSrsym = xa_be_x64_rt_abi("rt_str_range_to_sym"),
    AbiMgsr = xa_be_x64_rt_abi("rt_map_get_str_range"),
    AbiSreq = xa_be_x64_rt_abi("rt_str_range_eq"),
    AbiNump = xa_be_x64_rt_abi("rt_b_numberp"),
    AbiV2i = xa_be_x64_rt_abi("rt_val_to_i64"),
    AbiI2v = xa_be_x64_rt_abi("rt_i64_to_val"),
    AbiFbox = xa_be_x64_rt_abi("rt_f64_box_slow"),
    AbiRst = xa_be_x64_rt_abi("rt_b_recv_stash_take"),
    AbiRsp = xa_be_x64_rt_abi("rt_b_recv_stash_put"),
    AbiRdl = xa_be_x64_rt_abi("rt_b_recv_deadline"),
    AbiRmb = xa_be_x64_rt_abi("rt_b_recv_mbox_raw"),
    AbiPar = xa_be_x64_rt_abi("rt_b_par_run"),
    AbiFut = xa_be_x64_rt_abi("rt_b_future"),
    AbiFrc = xa_be_x64_rt_abi("rt_b_force"),
    AbiSpw = xa_be_x64_rt_abi("rt_b_spawn"),
    AbiSnd = xa_be_x64_rt_abi("rt_b_send"),
    AbiRcv = xa_be_x64_rt_abi("rt_b_recv"),
    AbiRtm = xa_be_x64_rt_abi("rt_b_recv_timeout"),
    AbiMon = xa_be_x64_rt_abi("rt_b_monitor"),
    AbiPmp = xa_be_x64_rt_abi("rt_b_pmap"),
    AbiPmv = xa_be_x64_rt_abi("rt_b_pmap_vec"),
    AbiPfd = xa_be_x64_rt_abi("rt_b_pfold"),
    AbiHmc = xa_be_x64_rt_abi("rt_b_hmac_sha256"),
    HijackFm = al_put(al_put(#{}, "__xa_b_bogus", ["xfn_evil2", "xclo_evil2", 1]), "__xa_b_car", ["xfn_evil", "xclo_evil", 1]),
    xa_be_x64_selftest_c2(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm
        ])
    ).

%% Continuation #1 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c2(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = ((al_nth(2, AbiVec) =:= true) andalso
        (al_nth(5, AbiVec) =:= variadic) andalso
        (al_nth(3, AbiVec) =:= true) andalso
        al_null(al_nth(2, AbiCons)) andalso
        (al_nth(5, AbiCons) =:= fixed) andalso
        (al_nth(1, AbiCons) =:= 2) andalso
        al_null(al_nth(2, AbiFxadd)) andalso
        al_null(al_nth(3, AbiFxadd)) andalso
        (al_nth(3, AbiVsum) =:= true) andalso
        (al_nth(3, AbiSelf) =:= true) andalso
        al_null(al_nth(3, AbiAuw)) andalso
        al_null(al_nth(2, AbiUnk)) andalso
        (al_nth(3, AbiUnk) =:= true) andalso
        (xa_list_len(al_nth(4, AbiUnk)) =:= 25) andalso
        (al_nth(1, AbiSchk) =:= 3) andalso
        al_null(al_nth(2, AbiSchk)) andalso
        al_null(al_nth(3, AbiSchk)) andalso
        (al_nth(1, AbiSrstr) =:= 3) andalso
        al_null(al_nth(2, AbiSrstr)) andalso
        (al_nth(3, AbiSrstr) =:= true) andalso
        (al_nth(1, AbiSrsym) =:= 3) andalso
        al_null(al_nth(2, AbiSrsym)) andalso
        (al_nth(3, AbiSrsym) =:= true) andalso
        (al_nth(1, AbiMgsr) =:= 4) andalso
        al_null(al_nth(2, AbiMgsr)) andalso
        al_null(al_nth(3, AbiMgsr)) andalso
        (al_nth(1, AbiSreq) =:= 4) andalso
        al_null(al_nth(2, AbiSreq)) andalso
        al_null(al_nth(3, AbiSreq)) andalso
        (al_nth(1, AbiNump) =:= 1) andalso
        al_null(al_nth(2, AbiNump)) andalso
        al_null(al_nth(3, AbiNump)) andalso
        (al_nth(1, AbiV2i) =:= 1) andalso
        al_null(al_nth(2, AbiV2i)) andalso
        al_null(al_nth(3, AbiV2i)) andalso
        (al_nth(1, AbiI2v) =:= 1) andalso
        al_null(al_nth(2, AbiI2v)) andalso
        (al_nth(3, AbiI2v) =:= true) andalso
        (al_nth(1, AbiFbox) =:= 1) andalso
        al_null(al_nth(2, AbiFbox)) andalso
        (al_nth(3, AbiFbox) =:= true) andalso
        (al_nth(1, AbiRst) =:= 0) andalso
        al_null(al_nth(2, AbiRst)) andalso
        al_null(al_nth(3, AbiRst)) andalso
        (al_nth(1, AbiRsp) =:= 1) andalso
        al_null(al_nth(2, AbiRsp)) andalso
        al_null(al_nth(3, AbiRsp)) andalso
        (al_nth(1, AbiRdl) =:= 1) andalso
        al_null(al_nth(2, AbiRdl)) andalso
        al_null(al_nth(3, AbiRdl)) andalso
        (al_nth(1, AbiRmb) =:= 1) andalso
        al_null(al_nth(2, AbiRmb)) andalso
        (al_nth(3, AbiRmb) =:= true) andalso
        (al_nth(1, AbiPar) =:= 1) andalso
        al_null(al_nth(2, AbiPar)) andalso
        (al_nth(3, AbiPar) =:= true) andalso
        (al_nth(1, AbiFut) =:= 1) andalso
        al_null(al_nth(2, AbiFut)) andalso
        (al_nth(3, AbiFut) =:= true) andalso
        (al_nth(1, AbiFrc) =:= 1) andalso
        al_null(al_nth(2, AbiFrc)) andalso
        (al_nth(3, AbiFrc) =:= true) andalso
        (al_nth(1, AbiSpw) =:= 2) andalso
        al_null(al_nth(2, AbiSpw)) andalso
        (al_nth(3, AbiSpw) =:= true) andalso
        (al_nth(1, AbiSnd) =:= 2) andalso
        al_null(al_nth(2, AbiSnd)) andalso
        (al_nth(3, AbiSnd) =:= true) andalso
        (al_nth(1, AbiRcv) =:= 0) andalso
        al_null(al_nth(2, AbiRcv)) andalso
        (al_nth(3, AbiRcv) =:= true) andalso
        (al_nth(1, AbiRtm) =:= 1) andalso
        al_null(al_nth(2, AbiRtm)) andalso
        (al_nth(3, AbiRtm) =:= true) andalso
        (al_nth(1, AbiMon) =:= 1) andalso
        al_null(al_nth(2, AbiMon)) andalso
        (al_nth(3, AbiMon) =:= true) andalso
        (al_nth(1, AbiPmp) =:= 2) andalso
        al_null(al_nth(2, AbiPmp)) andalso
        (al_nth(3, AbiPmp) =:= true) andalso
        (al_nth(1, AbiPmv) =:= 2) andalso
        al_null(al_nth(2, AbiPmv)) andalso
        (al_nth(3, AbiPmv) =:= true) andalso
        (al_nth(1, AbiPfd) =:= 4) andalso
        al_null(al_nth(2, AbiPfd)) andalso
        (al_nth(3, AbiPfd) =:= true) andalso
        (al_nth(1, AbiHmc) =:= 2) andalso
        al_null(al_nth(2, AbiHmc)) andalso
        (al_nth(3, AbiHmc) =:= true) andalso
        (xa_be_x64_clo_lbl("__xa_b_car", HijackFm) =:= "rt_clo_car") andalso
        al_null(xa_be_x64_clo_lbl("__xa_b_bogus", HijackFm))),
    AirSrc = xa_be_x64_selftest_air_src(),
    Pr = xa_air_parse_str(AirSrc),
    ParsedOk = al_car(Pr),
    ModIr = case al_truthy(ParsedOk) of
        true -> al_cdr(Pr);
        false -> nil
    end,
    FnLblMap = begin
        M = #{},
        M_1 = al_put(M, "helper", ["xfn_helper", "xclo_helper", 7]),
        M_2 = al_put(M_1, "arith_ops", ["xfn_arith_ops", "xclo_arith_ops", 4]),
        M_3 = al_put(M_2, "fp10_mix", ["xfn_fp10_mix", "xclo_fp10_mix", 11]),
        M_4 = al_put(M_3, "simd_mem", ["xfn_simd_mem", "xclo_simd_mem", 2]),
        M_5 = al_put(M_4, "arena_catch_mv", ["xfn_arena_catch_mv", "xclo_arena_catch_mv", 2]),
        M_6 = al_put(M_5, "tc_catch", ["xfn_tc_catch", "xclo_tc_catch", 3]),
        M_7 = al_put(M_6, "tail_fp_target", ["xfn_tail_fp_target", "xclo_tail_fp_target", 2]),
        M_8 = al_put(M_7, "tail_fp_swap", ["xfn_tail_fp_swap", "xclo_tail_fp_swap", 2]),
        M_9 = al_put(M_8, "tail_leaf", ["xfn_tail_leaf", "xclo_tail_leaf", 2]),
        M_10 = al_put(M_9, "self_gc", ["xfn_self_gc", "xclo_self_gc", 1]),
        M_11 = al_put(M_10, "m3_features", ["xfn_m3_features", "xclo_m3_features", 4]),
        M_11
    end,
    Cmod0 = xa_cmod_new(),
    ResFull = case al_truthy(ParsedOk) of
        true -> xa_be_x64_compile_mod(ModIr, FnLblMap, Cmod0, nil);
        false -> xa_air_err("parse failed")
    end,
    ResFast = case al_truthy(ParsedOk) of
        true -> xa_be_x64_compile_mod(ModIr, FnLblMap, Cmod0, true);
        false -> xa_air_err("parse failed")
    end,
    FullOk = case (not al_truthy(xa_air_err_p(ResFull))) of
        true ->
            xa_be_x64_check_all_fns_ir(al_nth(0, al_cdr(ResFull)), xa_air_mod_funcs(ModIr));
        false -> nil
    end,
    FastOk = case (not al_truthy(xa_air_err_p(ResFast))) of
        true ->
            xa_be_x64_check_all_fns_ir(al_nth(0, al_cdr(ResFast)), xa_air_mod_funcs(ModIr));
        false -> nil
    end,
    M3Ir = case al_truthy(FullOk) of
        true -> al_car(lists:reverse(al_nth(0, al_cdr(ResFull))));
        false -> nil
    end,
    ArithIr = case al_truthy(FullOk) of
        true -> al_nth(1, al_nth(0, al_cdr(ResFull)));
        false -> nil
    end,
    SimdIr = case al_truthy(FullOk) of
        true -> al_nth(3, al_nth(0, al_cdr(ResFull)));
        false -> nil
    end,
    LeafIr = case al_truthy(FullOk) of
        true -> al_nth(8, al_nth(0, al_cdr(ResFull)));
        false -> nil
    end,
    SelfGcIr = case al_truthy(FullOk) of
        true -> al_nth(9, al_nth(0, al_cdr(ResFull)));
        false -> nil
    end,
    xa_be_x64_selftest_c3(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr
        ])
    ).

%% Continuation #2 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c3(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = case al_truthy(FullOk) of
        true ->
            case al_truthy(xa_be_x64_ir_has_op_p(ArithIr, 161)) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_op_p(ArithIr, 162)) of
                        true ->
                            case (not al_truthy(xa_be_x64_ir_has_op_p(ArithIr, 105))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_op_p(SimdIr, 110)) of
                                        true ->
                                            case (not al_truthy(xa_be_x64_ir_has_op_p(SimdIr, 105))) of
                                                true ->
                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(LeafIr, 76))) of
                                                        true ->
                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(LeafIr, 28))) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_op_p(M3Ir, 44)) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_op_p(M3Ir, 60)) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(M3Ir, 68)) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_lbl_ref_p(M3Ir, "xpc_42_c")) of
                                                                                                true ->
                                                                                                    xa_be_x64_ir_has_lbl_ref_p(M3Ir, "xpc_42_t");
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
    end,
    PeepOk = case al_truthy(FullOk) of
        true ->
            P0 = xa_peephole_for_mod(al_car(al_nth(0, al_cdr(ResFull))), al_nth(1, al_cdr(ResFull))),
            ((is_list(P0) andalso P0 =/= []) andalso (al_car(P0) =:= [0, "xfn_helper"]));
        false -> nil
    end,
    VbSrc = "(air-module vb_mod\n              (func vb_test ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (w i64) (l.val.bits x))\n                  (= (y val) (l.fix.word w) (attr tag0 t))\n                  (ret y))))",
    VbPr = xa_air_parse_str(VbSrc),
    VbRes = case al_truthy(al_car(VbPr)) of
        true -> xa_be_x64_compile_fn(al_car(xa_air_mod_funcs(al_cdr(VbPr))), FnLblMap, #{}, Cmod0, nil);
        false -> xa_air_err("vb parse failed")
    end,
    VbOk = case (not al_truthy(xa_air_err_p(VbRes))) of
        true ->
            case al_truthy(al_car(xa_be_x64_check_ir(al_nth(0, al_cdr(VbRes)), nil, 0))) of
                true ->
                    (not al_truthy(xa_be_x64_ir_has_op_p(al_nth(0, al_cdr(VbRes)), 31)));
                false -> nil
            end;
        false -> nil
    end,
    CsSrc = "(air-module cs_mod\n              (func cs_fn ((x val)) -> (val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((x val))\n                  (= (me val) (h.const nil))\n                  (= (p val) (call.rt (sym rt_b_cons) me x))\n                  (= (r val) (call.rt (sym rt_b_cons) p me))\n                  (ret r))))",
    CsPr = xa_air_parse_str(CsSrc),
    CsFn0 = case al_truthy(al_car(CsPr)) of
        true -> al_car(xa_air_mod_funcs(al_cdr(CsPr)));
        false -> nil
    end,
    CsBlk0 = case (CsFn0 =:= nil orelse CsFn0 =:= []) of
        true -> nil;
        false -> xa_air_v_blk_at(xa_air_fn_blocks(CsFn0), 0)
    end,
    CsInsts = case (CsBlk0 =:= nil orelse CsBlk0 =:= []) of
        true -> nil;
        false ->
            xa_air_list_to_vec(
                [
                    xa_air_mk_inst([["me", "val"]], "l.clo.self", nil, nil, nil, nil),
                    xa_air_v_inst_at(xa_air_blk_insts(CsBlk0), 1),
                    xa_air_v_inst_at(xa_air_blk_insts(CsBlk0), 2)
                ]
            )
    end,
    CsFn1 = case (CsFn0 =:= nil orelse CsFn0 =:= []) of
        true -> nil;
        false ->
            xa_air_mk_fn(
                xa_air_fn_name(CsFn0),
                xa_air_fn_params(CsFn0),
                xa_air_fn_rets(CsFn0),
                xa_air_fn_effects(CsFn0),
                xa_air_fn_caps(CsFn0),
                xa_air_list_to_vec(
                    [
                        xa_air_mk_blk(
                            0,
                            "entry",
                            xa_air_blk_params(CsBlk0),
                            CsInsts,
                            xa_air_blk_term(CsBlk0),
                            xa_air_blk_attrs(CsBlk0)
                        )
                    ]
                ),
                xa_air_fn_valtbl(CsFn0),
                xa_air_fn_valord(CsFn0),
                xa_air_fn_blkidx(CsFn0),
                xa_air_fn_attrs(CsFn0)
            )
    end,
    CsResFull = case (CsFn1 =:= nil orelse CsFn1 =:= []) of
        true -> xa_air_err("cs parse");
        false -> xa_be_x64_compile_fn(CsFn1, FnLblMap, #{}, Cmod0, nil)
    end,
    CsResFast = case (CsFn1 =:= nil orelse CsFn1 =:= []) of
        true -> xa_air_err("cs parse");
        false -> xa_be_x64_compile_fn(CsFn1, FnLblMap, #{}, Cmod0, true)
    end,
    xa_be_x64_selftest_c4(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast
        ])
    ).

%% Continuation #3 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c4(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = case (not al_truthy(xa_air_err_p(CsResFull))) of
        true ->
            case (not al_truthy(xa_air_err_p(CsResFast))) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_pushi_p(al_nth(0, al_cdr(CsResFull)))) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_pushi_p(al_nth(0, al_cdr(CsResFast)))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_r10_copy_p(al_nth(0, al_cdr(CsResFull)))) of
                                        true ->
                                            xa_be_x64_ir_has_r10_copy_p(al_nth(0, al_cdr(CsResFast)));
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
    ParCmod = make_xa_cmod(
        xa_cmod_xcmcode(Cmod0),
        xa_cmod_xcmcold(Cmod0),
        xa_cmod_xcmid(Cmod0),
        xa_cmod_xcmfuns(Cmod0),
        xa_cmod_xcmfunord(Cmod0),
        xa_cmod_xcmglobs(Cmod0),
        xa_cmod_xcmglobord(Cmod0),
        xa_cmod_xcmtops(Cmod0),
        xa_cmod_xcmlams(Cmod0),
        xa_cmod_xcmsyms(Cmod0),
        xa_cmod_xcmsymord(Cmod0),
        xa_cmod_xcmstrs(Cmod0),
        xa_cmod_xcmstrord(Cmod0),
        xa_cmod_xcmbigs(Cmod0),
        xa_cmod_xcmbigord(Cmod0),
        xa_cmod_xcmquos(Cmod0),
        xa_cmod_xcmdata(Cmod0),
        xa_cmod_xcminline(Cmod0),
        xa_cmod_xcmlocals(Cmod0),
        xa_cmod_xcmexports(Cmod0),
        xa_cmod_xcmfixparams(Cmod0),
        xa_cmod_xcmprof(Cmod0),
        "_p2_",
        xa_cmod_xcmpure(Cmod0),
        xa_cmod_xcmo2(Cmod0),
        xa_cmod_xcmqlbls(Cmod0),
        nil
    ),
    ParLblOk = (al_car(xa_be_x64_new_data_lbl("xjtbl_", [nil, nil, ParCmod])) =:= "_p2_xjtbl_1"),
    NegChk = xa_be_x64_check_ir([[0, "xfn_bad"], [21]], true, 2),
    NegOk = al_null(al_car(NegChk)),
    H2Src = "(air-module h2_mod\n              (func h2_fn ((x val)) -> (val)\n                (attrs (effects) (caps))\n                (block entry ((x val))\n                  (= (c val) (h.const 576460752303423488))\n                  (= (w i64) (l.val.bits c))\n                  (= (s i64) (l.shl (i 1) w))\n                  (= (r i64) (l.rotr32 (i 305419896) w))\n                  (= (sm i64) (l.add s r))\n                  (= (sh i64) (l.shl sm (i 3)))\n                  (= (out val) (l.fix.word sh) (attr tag0 t))\n                  (ret out))))",
    H2Pr = xa_air_parse_str(H2Src),
    H2Opt = case al_truthy(al_car(H2Pr)) of
        true -> xa_air_opt_l_fn(al_car(xa_air_mod_funcs(al_cdr(H2Pr))));
        false -> nil
    end,
    H2Res = case (H2Opt =:= nil orelse H2Opt =:= []) of
        true -> xa_air_err("h2 parse failed");
        false -> xa_be_x64_compile_fn(H2Opt, FnLblMap, #{}, Cmod0, nil)
    end,
    H2Ok = case (not al_truthy(xa_air_err_p(H2Res))) of
        true ->
            al_car(xa_be_x64_check_ir(al_nth(0, al_cdr(H2Res)), nil, 0));
        false -> nil
    end,
    SelfCountedOk = case al_truthy(FullOk) of true -> xa_be_x64_ir_has_pushi_p(SelfGcIr); false -> nil end,
    PrivSrc = "(air-module priv_mod\n              (attrs privileged)\n              (func rt_priv_test ((x i64)) -> (val)\n                (attrs (effects read hp) noguard (entry \"rt_alias_test\"))\n                (block entry ((x i64))\n                  (= (hp i64) (l.hp.get))\n                  (= (hl i64) (l.hl.get))\n                  (= (fp i64) (l.fp.get))\n                  (= (p0 ptr) (l.i64.to.ptr hp))\n                  (= (p1 ptr) (l.ptr.add p0 (i 16)))\n                  (= (p2 ptr) (l.ptr.add p1 x))\n                  (= (a0 i64) (l.ptr.to.i64 p2))\n                  (= (sa i64) (l.sym.addr (sym rt_val_t)))\n                  (= (sum0 i64) (l.add a0 hl))\n                  (= (sum1 i64) (l.add sum0 fp))\n                  (= (sum2 i64) (l.add sum1 sa))\n                  (l.hp.set hp)\n                  (l.hl.set hl)\n                  (= (out val) (l.val.from.i64 sum2))\n                  (ret out))))",
    PrivPr = xa_air_parse_str(PrivSrc),
    PrivMod = case al_truthy(al_car(PrivPr)) of
        true -> al_cdr(PrivPr);
        false -> nil
    end,
    PrivNoprivErr = case (PrivMod =:= nil orelse PrivMod =:= []) of
        true -> nil;
        false -> xa_air_err_p(xa_be_x64_compile_mod(PrivMod, FnLblMap, Cmod0, nil))
    end,
    PrivResFull = case (PrivMod =:= nil orelse PrivMod =:= []) of
        true -> xa_air_err("priv parse");
        false -> xa_be_x64_compile_mod_opts(PrivMod, FnLblMap, Cmod0, nil, true)
    end,
    xa_be_x64_selftest_c5(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull
        ])
    ).

%% Continuation #4 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c5(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = case (PrivMod =:= nil orelse PrivMod =:= []) of
        true -> xa_air_err("priv parse");
        false -> xa_be_x64_compile_mod_opts(PrivMod, FnLblMap, Cmod0, true, true)
    end,
    PrivIrFull = case al_truthy(xa_air_err_p(PrivResFull)) of
        true -> nil;
        false -> al_car(al_nth(0, al_cdr(PrivResFull)))
    end,
    PrivIrFast = case al_truthy(xa_air_err_p(PrivResFast)) of
        true -> nil;
        false -> al_car(al_nth(0, al_cdr(PrivResFast)))
    end,
    PrivOk = case (not (PrivMod =:= nil orelse PrivMod =:= [])) of
        true ->
            case al_truthy(PrivNoprivErr) of
                true ->
                    case (not al_truthy(xa_air_err_p(PrivResFull))) of
                        true ->
                            case (not al_truthy(xa_air_err_p(PrivResFast))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_lbl_def_p(PrivIrFull, "xfn_rt_priv_test")) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_lbl_def_p(PrivIrFull, "rt_alias_test")) of
                                                true ->
                                                    case al_truthy(xa_be_x64_ir_has_lbl_def_p(PrivIrFast, "xfn_rt_priv_test")) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_lbl_def_p(PrivIrFast, "rt_alias_test")) of
                                                                true ->
                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 70))) of
                                                                        true ->
                                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 70))) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_lbl_ref_p(PrivIrFull, "rt_val_t")) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_lbl_ref_p(PrivIrFast, "rt_val_t")) of
                                                                                                true ->
                                                                                                    case (al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 11)) orelse
                                                                                                        al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 14)) orelse
                                                                                                        al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 148))) of
                                                                                                        true ->
                                                                                                            case (al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 11)) orelse
                                                                                                                al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 14)) orelse
                                                                                                                al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 148))) of
                                                                                                                true ->
                                                                                                                    case (al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 23)) orelse
                                                                                                                        al_truthy(xa_be_x64_ir_has_op_p(PrivIrFull, 148))) of
                                                                                                                        true ->
                                                                                                                            case (al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 23)) orelse
                                                                                                                                al_truthy(xa_be_x64_ir_has_op_p(PrivIrFast, 148))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_x64_ir_has_mov_reg_p(PrivIrFull, 12)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_ir_has_mov_reg_p(PrivIrFast, 12)) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_mov_reg_p(PrivIrFull, 13)) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_mov_reg_p(PrivIrFast, 13)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_src_reg_p(PrivIrFull, 5)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_src_reg_p(PrivIrFast, 5)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(al_car(xa_be_x64_check_ir_opts(PrivIrFull, nil, 0, true))) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            al_car(xa_be_x64_check_ir_opts(PrivIrFast, nil, 0, true));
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
    end,
    M4bSysOk = ((xa_be_x64_sys_num("fchmod") =:= 91) andalso
        (xa_be_x64_sys_num("prctl") =:= 157) andalso
        (xa_be_x64_sys_num("accept4") =:= 288) andalso
        (xa_be_x64_sys_num("prlimit64") =:= 302) andalso
        (xa_be_x64_sys_num("seccomp") =:= 317) andalso
        (xa_be_x64_sys_num("statx") =:= 332) andalso
        (xa_be_x64_sys_num("close_range") =:= 436)),
    M4bSrc = "(air-module m4b_x64_mod (attrs privileged)\n              (func m4b_alloca_only ((n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((n i64))\n                  (= (buf0 ptr) (l.alloca (i 24)))\n                  (= (buf1 ptr) (l.alloca (i 16)))\n                  (l.store (type i64) buf0 (i 0) n)\n                  (l.store (type i64) buf1 (i 0) (i 7))\n                  (= (v0 i64) (l.load (type i64) buf0 (i 0)))\n                  (= (v1 i64) (l.load (type i64) buf1 (i 0)))\n                  (= (a0 i64) (l.ptr.to.i64 buf0))\n                  (= (a1 i64) (l.ptr.to.i64 buf1))\n                  (= (s0 i64) (l.add v0 v1))\n                  (= (s1 i64) (l.xor a0 a1))\n                  (= (out i64) (l.add s0 s1))\n                  (ret out)))\n              (func m4b_flush_only ((p i64) (n i64)) -> (i64)\n                (attrs (effects sync) (caps))\n                (block entry ((p i64) (n i64))\n                  (l.icache.flush p n)\n                  (ret n)))\n              (func m4b_sys ((p i64)) -> (i64)\n                (attrs (effects read write trap div sync) (caps io))\n                (block entry ((p i64))\n                  (= (buf ptr) (l.alloca (i 256)))\n                  (= (bi i64) (l.ptr.to.i64 buf))\n                  (= (s0 i64) (l.sys (sym prctl) (i 0) (i 0) (i 0) (i 0) (i 0)))\n                  (= (s1 i64) (l.sys (sym statx) (i -100) p (i 0) (i 0) bi))\n                  (= (s2 i64) (l.sys (sym seccomp) (i 0) (i 0) (i 0)))\n                  (= (r0 i64) (l.add s0 s1))\n                  (= (out i64) (l.add r0 s2))\n                  (ret out))))",
    xa_be_x64_selftest_c6(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc
        ])
    ).

%% Continuation #5 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c6(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = xa_air_parse_str(M4bSrc),
    M4bMod = case al_truthy(al_car(M4bPr)) of
        true -> al_cdr(M4bPr);
        false -> nil
    end,
    M4bRes = case (M4bMod =:= nil orelse M4bMod =:= []) of
        true -> xa_air_err("m4b parse");
        false -> xa_be_x64_compile_mod_opts(M4bMod, FnLblMap, Cmod0, nil, true)
    end,
    M4bIrs = case al_truthy(xa_air_err_p(M4bRes)) of
        true -> nil;
        false -> al_nth(0, al_cdr(M4bRes))
    end,
    M4bAlIr = case (M4bIrs =:= nil orelse M4bIrs =:= []) of
        true -> nil;
        false -> al_nth(0, M4bIrs)
    end,
    M4bFlIr = case (M4bIrs =:= nil orelse M4bIrs =:= []) of
        true -> nil;
        false -> al_nth(1, M4bIrs)
    end,
    M4bSyIr = case (M4bIrs =:= nil orelse M4bIrs =:= []) of
        true -> nil;
        false -> al_nth(2, M4bIrs)
    end,
    M4bOk = case al_truthy(M4bSysOk) of
        true ->
            case (not (M4bMod =:= nil orelse M4bMod =:= [])) of
                true ->
                    case (not al_truthy(xa_air_err_p(M4bRes))) of
                        true ->
                            case al_truthy(xa_be_x64_ir_has_op_p(M4bAlIr, 18)) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_op_p(M4bAlIr, 14)) of
                                        true ->
                                            case al_truthy(al_car(xa_be_x64_check_ir_opts(M4bAlIr, nil, 0, true))) of
                                                true ->
                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(M4bFlIr, 18))) of
                                                        true ->
                                                            case al_truthy(al_car(xa_be_x64_check_ir_opts(M4bFlIr, nil, 0, true))) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_op_p(M4bSyIr, 53)) of
                                                                        true ->
                                                                            al_car(xa_be_x64_check_ir_opts(M4bSyIr, nil, 0, true));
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
    end,
    ShFr = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        #{},
        -16,
        -24,
        -32,
        -40,
        48,
        48,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    ShVm = al_put(al_put(#{}, "b", 1), "a", 0),
    ShLm = al_put(al_put(#{}, 1, "rax"), 0, "rcx"),
    ShIr = lists:reverse(al_nth(0, xa_be_x64_emit_shift(
    57,
    57,
    "shl",
    "i64",
    al_cons(gpr, 0),
    [var, "a"],
    [var, "b"],
    ShLm,
    ShVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    ShOk = case al_truthy(xa_be_x64_ir_has_exact_op_p(ShIr, [1, 11, 0])) of
        true ->
            case al_truthy(xa_be_x64_ir_has_exact_op_p(ShIr, [1, 0, 1])) of
                true ->
                    xa_be_x64_ir_has_exact_op_p(ShIr, [1, 1, 11]);
                false -> nil
            end;
        false -> nil
    end,
    LimOk = case al_truthy(xa_be_x64_mv_off_ok_p(7)) of
        true ->
            case (not al_truthy(xa_be_x64_mv_off_ok_p(8))) of
                true ->
                    case al_truthy(xa_be_x64_fp_ret_count_ok_p(8)) of
                        true ->
                            case (not al_truthy(xa_be_x64_fp_ret_count_ok_p(9))) of
                                true ->
                                    case al_truthy(xa_be_x64_extra_arg_slot_ok_p(1023, gpr)) of
                                        true ->
                                            case (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(1024, gpr))) of
                                                true ->
                                                    case al_truthy(xa_be_x64_extra_arg_slot_ok_p(1022, simd)) of
                                                        true ->
                                                            (not al_truthy(xa_be_x64_extra_arg_slot_ok_p(1023, simd)));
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
    end,
    SxVm = al_put(al_put(al_put(al_put(al_put(al_put(al_put(#{}, "r12", 6), "sp", 5), "r13", 4), "bp", 3), "v", 2), "i", 1), "b", 0),
    SxLm = al_put(al_put(al_put(al_put(al_put(al_put(al_put(#{}, 6, "r12"), 5, "rsp"), 4, "r13"), 3, "rbp"), 2, "rdx"), 1, "rcx"), 0, "rax"),
    SxL64 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "b"], [var, "i"], ['imm-i', 8], ['imm-i', 0]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxL32 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i32"], [var, "b"], [var, "i"], ['imm-i', 4], ['imm-i', 0]],
    "i32",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxL8 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i8"], [var, "b"], [var, "i"], ['imm-i', 1], ['imm-i', 0]],
    "i8",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxS64 = lists:reverse(al_nth(0, xa_be_x64_emit_storex(
    [['imm-type', "i64"], [var, "b"], [var, "i"], ['imm-i', 8], ['imm-i', 0], [var, "v"]],
    #{},
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxS32 = lists:reverse(al_nth(0, xa_be_x64_emit_storex(
    [['imm-type', "i32"], [var, "b"], [var, "i"], ['imm-i', 4], ['imm-i', 0], [var, "v"]],
    #{},
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxS8 = lists:reverse(al_nth(0, xa_be_x64_emit_storex(
    [['imm-type', "i8"], [var, "b"], [var, "i"], ['imm-i', 1], ['imm-i', 0], [var, "v"]],
    #{},
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxRbp = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "bp"], [var, "i"], ['imm-i', 8], ['imm-i', 0]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxR13 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "r13"], [var, "i"], ['imm-i', 8], ['imm-i', 0]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxRsp = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "b"], [var, "sp"], ['imm-i', 8], ['imm-i', 0]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxR12 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "b"], [var, "r12"], ['imm-i', 8], ['imm-i', 0]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxD16 = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "b"], [var, "i"], ['imm-i', 8], ['imm-i', 16]],
    "i64",
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxSd16 = lists:reverse(al_nth(0, xa_be_x64_emit_storex(
    [['imm-type', "i64"], [var, "b"], [var, "i"], ['imm-i', 8], ['imm-i', 16], [var, "v"]],
    #{},
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    xa_be_x64_selftest_c7(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16
        ])
    ).

%% Continuation #6 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c7(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = case al_truthy(xa_be_x64_ir_has_exact_op_p(SxL64, [44, 2, 0, 1])) of
        true ->
            case (xa_list_len(SxL64) =:= 1) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxL32, [120, 2, 0, 1])) of
                        true ->
                            case (xa_be_x64_ir_count_op(SxL32, 34, 0) =:= 0) of
                                true ->
                                    case (xa_be_x64_ir_count_op(SxL32, 36, 0) =:= 0) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxL8, [40, 2, 0, 1])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxS64, [45, 0, 1, 2])) of
                                                        true ->
                                                            case (xa_list_len(SxS64) =:= 1) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxS32, [43, 0, 1, 2])) of
                                                                        true ->
                                                                            case (xa_list_len(SxS32) =:= 1) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxS8, [41, 0, 1, 2])) of
                                                                                        true ->
                                                                                            case (xa_list_len(SxS8) =:= 1) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxRbp, [44, 2, 5, 1])) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxR13, [44, 2, 13, 1])) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(SxRsp, 44))) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxRsp, [148, 11, 0, 11, 3, 0])) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(al_car(xa_be_x64_check_ir_opts(al_cons([0, "xfn_sx"], xa_append_fast(SxRsp, [[21]])), nil, 0, true))) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxR12, [44, 2, 0, 12])) of
                                                                                                                                                true ->
                                                                                                                                                    case (xa_list_len(SxR12) =:= 1) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxD16, [44, 2, 0, 1, 16])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxSd16, [45, 0, 1, 2, 16])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(al_car(xa_be_x64_check_ir_opts(al_cons([0, "xfn_sx"], xa_append_fast(SxRbp, [[21]])), nil, 0, true))) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    al_car(xa_be_x64_check_ir_opts(al_cons([0, "xfn_sx"], xa_append_fast(SxR13, [[21]])), nil, 0, true));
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
    end,
    R3NogcOk = (al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_lt"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_gt"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_le"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_ge"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_num_eq"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_b_nth"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_f64_both"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_big_cmp_abs"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_el_core"))) andalso
        al_null(al_nth(3, xa_be_x64_rt_abi("rt_ryu_ent_mv"))) andalso
        (al_nth(3, xa_be_x64_rt_abi("rt_b_int")) =:= true) andalso
        (al_nth(3, xa_be_x64_rt_abi("rt_b_f64_to_int")) =:= true) andalso
        (al_nth(3, xa_be_x64_rt_abi("rt_b_string_to_number")) =:= true) andalso
        (al_nth(3, xa_be_x64_rt_abi("rt_b_string_ref")) =:= true) andalso
        (al_nth(3, xa_be_x64_rt_abi("rt_b_elt")) =:= true)),
    R3Src = "(air-module r3_mod\n              (func r3_clz_leaf ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (z i64) (l.clz x))\n                  (ret z)))\n              (func r3_sel_leaf ((c b1) (a i64) (b i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((c b1) (a i64) (b i64))\n                  (= (s i64) (l.select c a b))\n                  (ret s)))\n              (func r3_load_leaf ((p ptr)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((p ptr))\n                  (= (v i64) (l.load (type i64) p (i 8)))\n                  (= (w i64) (l.shl v (i 2)))\n                  (ret w)))\n              (func r3_bswap_fallback ((x i64)) -> (i64)\n                (attrs (effects trap) (caps))\n                (block entry ((x i64))\n                  (= (y i64) (l.bswap x))\n                  (= (z i64) (call r3_clz_leaf y))\n                  (ret z)))\n              (func r3_mem_ops ((d ptr) (s ptr) (n i64)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr) (n i64))\n                  (l.memset d (i 65) n)\n                  (l.memcpy d s n)\n                  (ret n))))",
    R3Pr = xa_air_parse_str(R3Src),
    xa_be_x64_selftest_c8(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr
        ])
    ).

%% Continuation #7 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c8(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = case al_truthy(al_car(R3Pr)) of
        true -> al_cdr(R3Pr);
        false -> nil
    end,
    R3FnMap = begin
        M = #{},
        M_1 = al_put(M, "r3_clz_leaf", ["xfn_r3_clz", "xclo_r3_clz", 1]),
        M_2 = al_put(M_1, "r3_sel_leaf", ["xfn_r3_sel", "xclo_r3_sel", 3]),
        M_3 = al_put(M_2, "r3_load_leaf", ["xfn_r3_load", "xclo_r3_load", 1]),
        M_4 = al_put(M_3, "r3_bswap_fallback", ["xfn_r3_bswap", "xclo_r3_bswap", 1]),
        M_5 = al_put(M_4, "r3_mem_ops", ["xfn_r3_mem", "xclo_r3_mem", 3]),
        M_5
    end,
    R3Res = case (R3Mod =:= nil orelse R3Mod =:= []) of
        true -> xa_air_err("r3 parse");
        false -> xa_be_x64_compile_mod(R3Mod, R3FnMap, Cmod0, nil)
    end,
    R3Irs = case al_truthy(xa_air_err_p(R3Res)) of
        true -> nil;
        false -> al_nth(0, al_cdr(R3Res))
    end,
    R3ClzIr = case (R3Irs =:= nil orelse R3Irs =:= []) of
        true -> nil;
        false -> al_nth(0, R3Irs)
    end,
    R3SelIr = case (R3Irs =:= nil orelse R3Irs =:= []) of
        true -> nil;
        false -> al_nth(1, R3Irs)
    end,
    R3LoadIr = case (R3Irs =:= nil orelse R3Irs =:= []) of
        true -> nil;
        false -> al_nth(2, R3Irs)
    end,
    R3BswIr = case (R3Irs =:= nil orelse R3Irs =:= []) of
        true -> nil;
        false -> al_nth(3, R3Irs)
    end,
    R3MemIr = case (R3Irs =:= nil orelse R3Irs =:= []) of
        true -> nil;
        false -> al_nth(4, R3Irs)
    end,
    SelVm = al_put(al_put(al_put(#{}, "f", 2), "t", 1), "c", 0),
    SelLmC = al_put(al_put(al_put(#{}, 2, "rdx"), 1, "rcx"), 0, "rax"),
    SelCAlias = lists:reverse(al_nth(0, xa_be_x64_emit_select(
    al_cons(gpr, 0),
    [var, "c"],
    [var, "t"],
    ['imm-i', 9],
    SelLmC,
    SelVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SelTAlias = lists:reverse(al_nth(0, xa_be_x64_emit_select(
    al_cons(gpr, 1),
    [var, "c"],
    [var, "t"],
    ['imm-i', 9],
    SelLmC,
    SelVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SelFAlias = lists:reverse(al_nth(0, xa_be_x64_emit_select(
    al_cons(gpr, 2),
    [var, "c"],
    ['imm-i', 4],
    [var, "f"],
    SelLmC,
    SelVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    SelStrC = lists:reverse(al_nth(0, xa_be_x64_emit_select(
    al_cons(gpr, 0),
    [var, "c"],
    ['imm-str', "hi"],
    ['imm-nil'],
    SelLmC,
    SelVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    ClzAlias = lists:reverse(al_nth(0, xa_be_x64_emit_clz_clean(al_cons(gpr, 0), [var, "c"], SelLmC, SelVm, ShFr, #{}, [nil, nil, Cmod0]))),
    R3Ok = case al_truthy(R3NogcOk) of
        true ->
            case (not (R3Mod =:= nil orelse R3Mod =:= [])) of
                true ->
                    case (not al_truthy(xa_air_err_p(R3Res))) of
                        true ->
                            case al_truthy(xa_be_x64_check_all_fns_ir(R3Irs, xa_air_mod_funcs(R3Mod))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_op_p(R3ClzIr, 139)) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_op_p(R3ClzIr, 33)) of
                                                true ->
                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(R3ClzIr, 18))) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(ClzAlias, [1, 11, 0])) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(ClzAlias, [4, 0, 127])) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(ClzAlias, [139, 11, 11])) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(ClzAlias, [76, "ne", 0, 11])) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R3MemIr, [4, 0, 72340172838076673])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R3MemIr, 37)) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R3MemIr, [3, 7, 0, 0])) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R3MemIr, 39)) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(R3MemIr, 55)) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R3MemIr, 54)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(R3SelIr, 76)) of
                                                                                                                                                true ->
                                                                                                                                                    case (xa_be_x64_ir_count_op(R3SelIr, 5, 0) =:= 1) of
                                                                                                                                                        true ->
                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(R3SelIr, 7))) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(R3SelIr, 18))) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SelCAlias, [28, 0, 0])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SelCAlias, [76, "ne", 0, 1])) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SelTAlias, [76, "e", 1, 11])) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SelFAlias, [76, "ne", 2, 11])) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(SelStrC, 5)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(R3LoadIr, 18))) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            xa_be_x64_ir_has_op_p(R3BswIr, 18);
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
    end,
    R4eSrc = "(air-module r4e_mod\n              (func r4e_mcp_imm ((d ptr) (s ptr)) -> (i64)\n                (attrs (effects read write) (caps))\n                (block entry ((d ptr) (s ptr))\n                  (l.memcpy d s (i 15))\n                  (ret (i 15))))\n              (func r4e_call_clo_fast ((c val) (a val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync) (caps dyn))\n                (block entry ((c val) (a val))\n                  (= (r val) (call.clo c c a))\n                  (ret r))))",
    xa_be_x64_selftest_c9(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc
        ])
    ).

%% Continuation #8 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c9(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = xa_air_parse_str(R4eSrc),
    R4eMod = case al_truthy(al_car(R4ePr)) of
        true -> al_cdr(R4ePr);
        false -> nil
    end,
    R4eRes = case (R4eMod =:= nil orelse R4eMod =:= []) of
        true -> xa_air_err("r4e parse");
        false -> xa_be_x64_compile_mod(R4eMod, #{}, Cmod0, nil)
    end,
    R4eIrs = case al_truthy(xa_air_err_p(R4eRes)) of
        true -> nil;
        false -> al_nth(0, al_cdr(R4eRes))
    end,
    R4eMcpIr = case (R4eIrs =:= nil orelse R4eIrs =:= []) of
        true -> nil;
        false -> al_nth(0, R4eIrs)
    end,
    R4eCloIr = case (R4eIrs =:= nil orelse R4eIrs =:= []) of
        true -> nil;
        false -> al_nth(1, R4eIrs)
    end,
    R4eOk = case (not (R4eMod =:= nil orelse R4eMod =:= [])) of
        true ->
            case (not al_truthy(xa_air_err_p(R4eRes))) of
                true ->
                    case al_truthy(xa_be_x64_check_all_fns_ir(R4eIrs, xa_air_mod_funcs(R4eMod))) of
                        true ->
                            case (not al_truthy(xa_be_x64_ir_has_op_p(R4eMcpIr, 55))) of
                                true ->
                                    case (not al_truthy(xa_be_x64_ir_has_op_p(R4eMcpIr, 54))) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R4eMcpIr, [2, 11, 6, 0])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(R4eMcpIr, [2, 1, 6, 7])) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R4eMcpIr, [3, 7, 0, 11])) of
                                                                true ->
                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(R4eMcpIr, [3, 7, 7, 1])) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_cmp_imm_p(R3MemIr, 64)) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R3MemIr, 38)) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R4eCloIr, [59, 11])) of
                                                                                                true ->
                                                                                                    xa_be_x64_ir_has_exact_op_p(R4eCloIr, [9, "rt_call_clo"]);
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
    end,
    AbiF64str = xa_be_x64_rt_abi("rt_f64_to_str_raw"),
    R5Src = "(air-module r5_mod\n              (func r5_ops ((p ptr) (x i64) (y i64)) -> (i64)\n                (attrs (effects read write div) (caps))\n                (block entry ((p ptr) (x i64) (y i64))\n                  (l.store (type i64) p (i 8) (i 0))\n                  (= (w16 i16) (l.load (type i16) p (i 16)))\n                  (l.store (type i16) p (i 16) w16)\n                  (= (w32 i32) (l.trunc x))\n                  (= (w32e i64) (l.sext w32))\n                  (= (m5 i64) (l.mul x (i 5)))\n                  (= (a3 i64) (l.add y w32e))\n                  (= (negp b1) (l.lt x (i 0)))\n                  (= (neg64 i64) (l.zext negp))\n                  (= (s0 i64) (l.add m5 a3))\n                  (= (s1 i64) (l.add s0 neg64))\n                  (jump (loop_hdr s1)))\n                (block loop_hdr ((k i64)) (attrs loop-header)\n                  (= (k1 i64) (l.sub k (i 1)))\n                  (= (done b1) (l.eq k1 (i 0)))\n                  (br done (exit_b k1) (loop_hdr k1)))\n                (block exit_b ((res i64))\n                  (ret res)))\n              (func r5_f64_str ((f f64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((f f64))\n                  (= (s val) (call.rt (sym rt_f64_to_str_raw) f))\n                  (ret s)))\n              (func r5_cret ((a0 val) (a1 val)) -> (val)\n                (attrs (effects read write move hp trap noreturn) (caps))\n                (block entry ((a0 val) (a1 val))\n                  (h.catch-ret a0 a1))))",
    R5Pr = xa_air_parse_str(R5Src),
    R5Mod = case al_truthy(al_car(R5Pr)) of
        true -> al_cdr(R5Pr);
        false -> nil
    end,
    R5Res = case (R5Mod =:= nil orelse R5Mod =:= []) of
        true -> xa_air_err("r5 parse");
        false -> xa_be_x64_compile_mod(R5Mod, #{}, Cmod0, nil)
    end,
    R5Irs = case al_truthy(xa_air_err_p(R5Res)) of
        true -> nil;
        false -> al_nth(0, al_cdr(R5Res))
    end,
    R5OpsIr = case (R5Irs =:= nil orelse R5Irs =:= []) of
        true -> nil;
        false -> al_nth(0, R5Irs)
    end,
    R5F64Ir = case (R5Irs =:= nil orelse R5Irs =:= []) of
        true -> nil;
        false -> al_nth(1, R5Irs)
    end,
    R5CrIr = case (R5Irs =:= nil orelse R5Irs =:= []) of
        true -> nil;
        false -> al_nth(2, R5Irs)
    end,
    TcAuwIdx = xa_be_x64_ir_index_exact(R5CrIr, [9, "rt_arena_unwind_to"], 0),
    TcMvcIdx = xa_be_x64_ir_index_exact(R5CrIr, [71, 216, 11], 0),
    TcMvmIdx = xa_be_x64_ir_index_exact(R5CrIr, [71, 224, 10], 0),
    xa_be_x64_selftest_c10(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx
        ])
    ).

%% Continuation #9 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c10(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = xa_air_parse_str("(air-module wb_only_x64\n                (func wb ((p val) (v val)) -> (val)\n                  (attrs (effects write) (caps))\n                  (block entry ((p val) (v val))\n                    (l.store.wb (type val) p (i 7) v)\n                    (ret p))))"),
    WbOnlyRefs = case al_truthy(al_car(WbOnlyPr)) of
        true -> xa_air_rt_shake_scan_mod_fns(xa_air_mod_funcs(al_cdr(WbOnlyPr)), nil);
        false -> nil
    end,
    R5Cmp0 = lists:reverse(al_nth(0, xa_be_x64_emit_cmp_b1(
    "l",
    al_cons(gpr, 0),
    [var, "b"],
    ['imm-i', 0],
    SxLm,
    SxVm,
    ShFr,
    #{},
    [nil, nil, Cmod0]
))),
    R5Ok = case (al_nth(1, AbiF64str) =:= 1) of
        true ->
            case al_null(al_nth(2, AbiF64str)) of
                true ->
                    case (al_nth(3, AbiF64str) =:= true) of
                        true ->
                            case (not (R5Mod =:= nil orelse R5Mod =:= [])) of
                                true ->
                                    case (not al_truthy(xa_air_err_p(R5Res))) of
                                        true ->
                                            case al_truthy(xa_be_x64_check_all_fns_ir(R5Irs, xa_air_mod_funcs(R5Mod))) of
                                                true ->
                                                    case (TcAuwIdx >= 0) of
                                                        true ->
                                                            case (TcAuwIdx < TcMvcIdx) of
                                                                true ->
                                                                    case (TcAuwIdx < TcMvmIdx) of
                                                                        true ->
                                                                            case al_truthy(xa_air_rt_in_list_p("rt_rem_slot", WbOnlyRefs)) of
                                                                                true ->
                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(R5Cmp0, [28, 0, 0])) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R5Cmp0, [140, "s", 0])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(R5Cmp0, [141, 0])) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 140)) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 141)) of
                                                                                                                        true ->
                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 31))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 142)) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 143)) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 144)) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 145)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 148)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R5OpsIr, [150, 224, 0])) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(R5OpsIr, 51)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(R5F64Ir, [9, "rt_f64_to_str_raw"])) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(R5F64Ir, 80))) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            xa_be_x64_ir_has_exact_op_p(R5F64Ir, [150, 224, 0]);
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
    end,
    BjPr = xa_air_parse_str("(air-module bj_mod (attrs privileged)\n                     (func bj_bug ((a i64) (b i64)) -> (i64)\n                       (attrs (effects div) (caps))\n                       (block entry ((a i64) (b i64))\n                         (= (c b1) (l.lt a b))\n                         (jump (j c)))\n                       (block j ((p b1))\n                         (br p (exit c) (retry)))\n                       (block retry ()\n                         (= (t1 b1) (l.eq a a))\n                         (jump (j t1)))\n                       (block exit ((res b1))\n                         (= (z i64) (l.zext res))\n                         (ret z))))"),
    BjMod = case al_truthy(al_car(BjPr)) of
        true -> al_cdr(BjPr);
        false -> error(("bj parse: " ++ al_cdr(BjPr)))
    end,
    BjFmap = al_put(#{}, "bj_bug", ["xfn_bj_bug", "xclo_bj_bug", 2]),
    BjRes = xa_be_x64_compile_mod_opts(BjMod, BjFmap, Cmod0, nil, true),
    BjIr = case al_truthy(xa_air_err_p(BjRes)) of
        true -> nil;
        false -> al_nth(0, al_nth(0, al_cdr(BjRes)))
    end,
    BiAndOk = al_null(xa_be_x64_and_test_info(
    xa_air_mk_inst([["t", "i64"]], "l.and", [[var, "x"], ['imm-i', 7]], nil, nil, nil),
    xa_air_mk_inst([["c", "b1"]], "l.eq", [[var, "t"], ['imm-i', -9223372036854775808]], nil, nil, nil),
    al_put(#{}, "t", 1),
    #{},
    #{},
    nil
)),
    xa_be_x64_selftest_c11(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk
        ])
    ).

%% Continuation #10 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c11(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_null(xa_be_x64_bool_join_info(
    [
        'air-blk',
        1,
        "j",
        [["p", "i64", nil]],
        xa_air_list_to_vec([xa_air_mk_inst([["q", "b1"]], "l.eq", [[var, "p"], ['imm-i', -9223372036854775808]], nil, nil, nil)]),
        xa_air_mk_term(br, [[var, "q"], ['blk-ref', "t", nil], ['blk-ref', "f", nil]], nil, nil),
        nil
    ],
    1,
    al_put(al_put(#{}, "q", 1), "p", 1)
)),
    FlPeep = xa_be_x64_peep_run(
        [[23, 0, 1], [28, 0, 0], [5, "e", 10], [10, 3, 0], [0, 10], [76, "o", 2, 1]],
        al_cons(al_put(#{}, 10, true), #{}),
        -1000000000,
        true,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    LiveFlags = [[22, 2, 3], [4, 8, 0], [7, 10], [0, 9], [21], [0, 10], [76, "b", 8, 9]],
    ZeroLive = xa_be_x64_peep_run(
        LiveFlags,
        xa_be_x64_peep_label_info(LiveFlags, #{}, #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    JumpDead = [[4, 8, 0], [7, 10], [0, 9], [21], [0, 10], [22, 2, 3], [21]],
    ZeroJump = xa_be_x64_peep_run(
        JumpDead,
        xa_be_x64_peep_label_info(JumpDead, #{}, #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    ZeroDead = xa_be_x64_peep_run(
        [[4, 8, 0], [1, 3, 2], [28, 8, 8], [21]],
        al_cons(#{}, #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    RemovedSink = [[10, 7, 0], [4, 11, 0], [1, 8, 9], [1, 10, 12], [32, 6, 0], [5, "e", 9], [4, 0, 7], [0, 9], [21]],
    ZeroThroughO2 = xa_peephole_o2(
        xa_be_x64_peep_run(
            RemovedSink,
            xa_be_x64_peep_label_info(RemovedSink, #{}, #{}),
            -1000000000,
            nil,
            nil,
            nil,
            nil,
            nil,
            nil
        )
    ),
    TestAfterNop = [[32, 6, 0], [28, 6, 6], [5, "e", 9], [4, 0, 1], [0, 9], [21]],
    TestThroughO2 = xa_peephole_o2(xa_be_x64_peep_run(TestAfterNop, al_cons(#{}, #{}), -1000000000, nil, nil, nil, nil, nil, nil)),
    TestO2Tail = [[5, "e", 9], [4, 0, 1], [0, 9], [21]],
    LeaCopy = xa_be_x64_peep_run(
        [[14, 11, 2, 8], [1, 2, 11], [14, 11, 2, 8], [21]],
        al_cons(#{}, #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    LeaLive = [[14, 11, 2, 8], [1, 2, 11], [14, 11, 11, 8], [21]],
    PInv = xa_be_x64_peep_run(
        [[5, "e", 10], [7, 20], [51], [0, 9], [0, 10], [7, 11], [0, 11], [0, 20]],
        al_cons(al_put(al_put(al_put(#{}, 20, true), 11, true), 10, true), #{}),
        -1000000000,
        true,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    PDmv = xa_be_x64_peep_run(
        [[1, 3, 11], [1, 3, 10], [4, 1, 0], [51], [0, 10], [14, 2, 3, 8], [22, 2, 1]],
        al_cons(al_put(#{}, 10, true), #{}),
        -1000000000,
        true,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    PAdd = xa_be_x64_peep_run(
        [[11, 0, 16], [11, 0, 7], [1, 1, 3], [12, 1, 5], [2, 1, 1, 16], [21]],
        al_cons(#{}, #{}),
        -1000000000,
        true,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    SxSpVm = al_put(al_put(al_put(#{}, "v", 2), "i", 1), "b", 0),
    SxSpLm = al_put(al_put(al_put(#{}, 2, "rdx"), 1, ['raw-slot', 0]), 0, "rax"),
    SxSpFr = al_vec([
        'x64-frame',
        nil,
        nil,
        0,
        0,
        0,
        0,
        nil,
        nil,
        al_put(#{}, 0, -16),
        -32,
        -48,
        -64,
        -80,
        96,
        96,
        #{},
        nil,
        #{},
        nil,
        0,
        0,
        #{},
        0,
        0,
        #{}
    ]),
    SxSpSt = lists:reverse(al_nth(0, xa_be_x64_emit_storex(
    [['imm-type', "i32"], [var, "b"], [var, "i"], ['imm-i', 4], ['imm-i', 16], [var, "v"]],
    #{},
    SxSpLm,
    SxSpVm,
    SxSpFr,
    #{},
    [nil, nil, Cmod0]
))),
    SxSpLd = lists:reverse(al_nth(0, xa_be_x64_emit_loadx(
    al_cons(gpr, 2),
    [['imm-type', "i64"], [var, "b"], [var, "i"], ['imm-i', 8], ['imm-i', 16]],
    "i64",
    SxSpLm,
    SxSpVm,
    SxSpFr,
    #{},
    [nil, nil, Cmod0]
))),
    xa_be_x64_selftest_c12(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd
        ])
    ).

%% Continuation #11 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c12(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = case (not al_truthy(xa_air_err_p(BjRes))) of
        true ->
            case al_truthy(xa_be_x64_ir_has_op_p(BjIr, 140)) of
                true ->
                    case al_truthy(BiAndOk) of
                        true ->
                            case al_truthy(BiBjOk) of
                                true ->
                                    case (ZeroLive =:= LiveFlags) of
                                        true ->
                                            case (ZeroJump =:= al_cons([163, 8, 8], al_cdr(JumpDead))) of
                                                true ->
                                                    case (ZeroDead =:= [[163, 8, 8], [1, 3, 2], [28, 8, 8], [21]]) of
                                                        true ->
                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(ZeroThroughO2, [32, 6, 0])) of
                                                                true ->
                                                                    case (al_truthy(xa_be_x64_ir_has_exact_op_p(ZeroThroughO2, [4, 11, 0])) orelse
                                                                        al_truthy(xa_be_x64_ir_has_exact_op_p(ZeroThroughO2, [163, 11, 11]))) of
                                                                        true ->
                                                                            case ((TestThroughO2 =:= al_cons([32, 6, 0], TestO2Tail)) orelse
                                                                                (TestThroughO2 =:= al_cons([28, 6, 6], TestO2Tail)) orelse
                                                                                (TestThroughO2 =:= [[32, 6, 0] | al_cons([28, 6, 6], TestO2Tail)])) of
                                                                                true ->
                                                                                    case (LeaCopy =:= [[14, 2, 2, 8], [14, 11, 2, 8], [21]]) of
                                                                                        true ->
                                                                                            case (LeaLive =:= xa_be_x64_peep_run(LeaLive, al_cons(#{}, #{}), -1000000000, nil, nil, nil, nil, nil, nil)) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(FlPeep, [28, 0, 0])) of
                                                                                                        true ->
                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(PInv, [5, "ne", 20])) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(PInv, 7))) of
                                                                                                                        true ->
                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(PDmv, [1, 3, 11]))) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(PDmv, [163, 1, 1])) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(PAdd, [11, 0, 23])) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(PAdd, [2, 1, 3, 11])) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxSpSt, [2, 11, 5, -16])) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxSpSt, [43, 0, 11, 2, 16])) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (xa_list_len(SxSpSt) =:= 2) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(SxSpLd, [2, 11, 5, -16])) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(SxSpLd, [44, 2, 0, 11, 16])) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    (xa_list_len(SxSpLd) =:= 2);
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
    end,
    P2Src = "(air-module p2_opt_mod (attrs privileged)\n              (func p2_cmp_sel ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (c b1) (l.ult x (i 4)))\n                  (= (r i64) (l.select c x (i 4)))\n                  (ret r)))\n              (func p2_sib_ld ((b ptr) (i i64)) -> (i64)\n                (attrs (effects read) (caps))\n                (block entry ((b ptr) (i i64))\n                  (= (s i64) (l.shl i (i 3)))\n                  (= (p ptr) (l.ptr.add b s))\n                  (= (v i64) (l.load (type i64) p (i 0)))\n                  (ret v)))\n              (func p2_neg ((x i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64))\n                  (= (r i64) (l.sub (i 0) x))\n                  (ret r))))",
    P2Pr = xa_air_parse_str(P2Src),
    P2Mod = case al_truthy(al_car(P2Pr)) of
        true -> al_cdr(P2Pr);
        false -> nil
    end,
    P2Res = case (P2Mod =:= nil orelse P2Mod =:= []) of
        true -> xa_air_err("p2 parse");
        false -> xa_be_x64_compile_mod_opts(P2Mod, #{}, Cmod0, nil, true)
    end,
    P2Irs = case al_truthy(xa_air_err_p(P2Res)) of
        true -> nil;
        false -> al_nth(0, al_cdr(P2Res))
    end,
    P2Cs = case (P2Irs =:= nil orelse P2Irs =:= []) of
        true -> nil;
        false -> al_nth(0, P2Irs)
    end,
    P2Sl = case (P2Irs =:= nil orelse P2Irs =:= []) of
        true -> nil;
        false -> al_nth(1, P2Irs)
    end,
    P2Ng = case (P2Irs =:= nil orelse P2Irs =:= []) of
        true -> nil;
        false -> al_nth(2, P2Irs)
    end,
    P2DupCmp = xa_be_x64_peep_run(
        [[10, 0, 10], [5, "g", 1], [10, 0, 10], [5, "e", 2], [21], [0, 1], [21], [0, 2], [21]],
        al_cons(al_put(al_put(#{}, 1, true), 2, true), #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    P2Lr = xa_be_x64_peep_run(
        [[15, 0, "g_sym"], [2, 0, 0, 0], [148, 1, 2, 3, 3, 0], [2, 1, 1, 8], [21]],
        al_cons(#{}, #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil
    ),
    xa_be_x64_selftest_c13(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr
        ])
    ).

%% Continuation #12 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c13(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = xa_be_x64_liveness_opt(
        [
            [0, "xfn_lv"],
            [1, 8, 7],
            [10, 7, 4],
            [140, "b", 9],
            [141, 9],
            [28, 9, 9],
            [5, "ne", 1],
            [14, 10, 7, 8],
            [1, 0, 10],
            [21],
            [0, 1],
            [4, 0, 0],
            [21]
        ]
    ),
    P2FwdIr = xa_be_x64_peephole(
        [
            [0, "xfn_fwd"],
            [1, 1, 7],
            [10, 6, 0],
            [5, "e", 10],
            [10, 6, 1],
            [5, "e", 10],
            [4, 0, 1],
            [21],
            [0, 10],
            [10, 1, 7],
            [1, 0, 1],
            [21]
        ],
        SxSpFr,
        nil,
        nil
    ),
    P2LoopIr = xa_be_x64_peephole(
        [
            [0, "xfn_lp"],
            [1, 1, 7],
            [0, 20],
            [10, 1, 0],
            [5, "e", 21],
            [12, 1, 1],
            [7, 20],
            [0, 21],
            [1, 0, 1],
            [21]
        ],
        SxSpFr,
        nil,
        nil
    ),
    P2DblMov = xa_be_x64_peephole(
        [[0, "xfn_dm"], [1, 8, 9], [3, 6, 0, 8], [1, 8, 7], [23, 8, 8], [1, 0, 8], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2DblLea = xa_be_x64_peephole(
        [[0, "xfn_dl"], [1, 8, 9], [3, 6, 0, 8], [14, 8, 7, 5], [23, 8, 8], [1, 0, 8], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2Boom5 = xa_be_x64_peephole(
        [[0, "xfn_b5"], [1, 8, 7], [3, 6, 0, 8], [11, 8, 5], [23, 8, 8], [1, 0, 8], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2Jmps = xa_be_x64_peephole(
        [[0, "xfn_js"], [1, 1, 7], [10, 6, 0], [5, "e", 30], [1, 1, 2], [8, 30], [0, 30], [1, 0, 1], [21]],
        SxSpFr,
        nil,
        nil
    ),
    xa_be_x64_selftest_c14(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps
        ])
    ).

%% Continuation #13 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c14(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_r11"], [4, 11, 99], [15, 8, "ext_g"], [3, 8, 0, 7], [1, 0, 11], [21]]),
    P2RiprMv11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_mv11"], [4, 11, 42], [1, 8, 11], [17, "ext_g", 8], [21]]),
    P2RiprChain11 = xa_be_x64_liveness_opt([[0, "xfn_ripr_chain11"], [4, 11, 42], [1, 9, 11], [15, 10, "ext_g"], [3, 10, 0, 9], [21]]),
    P2RiprJc = [
        al_put(al_put(#{}, "xfn_ripr_mv11", true), "xfn_ripr_chain11", true),
        al_put(#{}, "ext_g", 140737488355328),
        4194304
    ],
    P2RiprJitMv = xa_be_x64_jit_rw_loop(P2RiprMv11, P2RiprJc, 0, #{}, nil, nil),
    P2RiprJitCh = xa_be_x64_jit_rw_loop(P2RiprChain11, P2RiprJc, 0, #{}, nil, nil),
    P2SetccLive = xa_be_x64_liveness_opt(
        [
            [0, "xfn_setcc_live"],
            [22, 7, 6],
            [140, "l", 8],
            [141, 8],
            [10, 8, 0],
            [6, "e", 10],
            [1, 0, 8],
            [21],
            [0, 10],
            [14, 0, 8, 5],
            [21]
        ]
    ),
    P2SibSt = xa_be_x64_peephole(
        [[0, "xfn_sib_st"], [3, 5, -16, 7], [45, 5, 8, 6, -16], [2, 0, 5, -16], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2OvlSt = xa_be_x64_peephole(
        [[0, "xfn_ovl_st"], [3, 5, -16, 7], [3, 5, -20, 6], [2, 0, 5, -16], [21]],
        SxSpFr,
        nil,
        nil
    ),
    xa_be_x64_selftest_c15(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps,
            P2RiprR11,
            P2RiprMv11,
            P2RiprChain11,
            P2RiprJc,
            P2RiprJitMv,
            P2RiprJitCh,
            P2SetccLive,
            P2SibSt,
            P2OvlSt
        ])
    ).

%% Continuation #14 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c15(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = al_at(S, 205),
    P2RiprMv11 = al_at(S, 206),
    P2RiprChain11 = al_at(S, 207),
    P2RiprJc = al_at(S, 208),
    P2RiprJitMv = al_at(S, 209),
    P2RiprJitCh = al_at(S, 210),
    P2SetccLive = al_at(S, 211),
    P2SibSt = al_at(S, 212),
    P2OvlSt = al_at(S, 213),
    P2SibEsc = xa_be_x64_peephole(
        [[0, "xfn_sib_esc"], [3, 5, -16, 7], [148, 8, 5, 9, 0, -16], [3, 8, 0, 6], [2, 0, 5, -16], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2MvTcst = xa_be_x64_peephole(
        [[0, "xfn_mv_tcst"], [9, "rt_add2"], [70, 10, 0], [3, 10, 224, 7], [150, 224, 0], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2SwDropEt = xa_be_x64_sw_build_stub(
        [direct | [[[1, 7, 3]] | [7, "fn_other"]]],
        al_put(#{}, 3, 7),
        61496,
        nil,
        nil
    ),
    P2RiprPeep11 = xa_be_x64_peephole(
        [[0, "xfn_ripr_peep11"], [1, 11, 7], [17, "ext_g", 6], [1, 0, 11], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2DropInv = xa_be_x64_peephole(
        [[0, "xfn_drop_inv"], [10, 7, 0], [5, "e", 10], [7, 10], [0, 10], [1, 0, 7], [21]],
        SxSpFr,
        nil,
        nil
    ),
    P2SvOnlyM = al_put(#{}, "xfn_sv", true),
    P2DdbRes = xa_be_x64_drop_dead_blks([[0, "xfn_ddb"], [4, 0, 1], [21], [0, 99], [7, "xfn_98"]], nil),
    P2DdbAddr = [[0, "xfn_ddb_addr"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [15, 0, 99], [21]],
    P2DdbRip17 = [[0, "xfn_ddb_r17"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [17, 99, 0], [21]],
    P2DdbQuad47 = [[0, "xfn_ddb_q47"], [5, "e", 99], [21], [0, 99], [7, 100], [0, 100], [47, 99], [21]],
    P2DdbCyc3 = xa_be_x64_drop_dead_blks(
        [[0, "xfn_ddb_c3"], [5, "e", 10], [21], [0, 10], [7, 20], [0, 20], [7, 30], [0, 30], [7, 10]],
        nil
    ),
    P2DdbAlign = xa_be_x64_drop_dead_blks(
        [[0, "xfn_ddb_al"], [7, 10], [0, 99], [4, 0, 1], [21], [51], [0, 10], [4, 0, 2], [21]],
        nil
    ),
    xa_be_x64_selftest_c16(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps,
            P2RiprR11,
            P2RiprMv11,
            P2RiprChain11,
            P2RiprJc,
            P2RiprJitMv,
            P2RiprJitCh,
            P2SetccLive,
            P2SibSt,
            P2OvlSt,
            P2SibEsc,
            P2MvTcst,
            P2SwDropEt,
            P2RiprPeep11,
            P2DropInv,
            P2SvOnlyM,
            P2DdbRes,
            P2DdbAddr,
            P2DdbRip17,
            P2DdbQuad47,
            P2DdbCyc3,
            P2DdbAlign
        ])
    ).

%% Continuation #15 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c16(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = al_at(S, 205),
    P2RiprMv11 = al_at(S, 206),
    P2RiprChain11 = al_at(S, 207),
    P2RiprJc = al_at(S, 208),
    P2RiprJitMv = al_at(S, 209),
    P2RiprJitCh = al_at(S, 210),
    P2SetccLive = al_at(S, 211),
    P2SibSt = al_at(S, 212),
    P2OvlSt = al_at(S, 213),
    P2SibEsc = al_at(S, 214),
    P2MvTcst = al_at(S, 215),
    P2SwDropEt = al_at(S, 216),
    P2RiprPeep11 = al_at(S, 217),
    P2DropInv = al_at(S, 218),
    P2SvOnlyM = al_at(S, 219),
    P2DdbRes = al_at(S, 220),
    P2DdbAddr = al_at(S, 221),
    P2DdbRip17 = al_at(S, 222),
    P2DdbQuad47 = al_at(S, 223),
    P2DdbCyc3 = al_at(S, 224),
    P2DdbAlign = al_at(S, 225),
    P2JtblNostatic = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_jtbl_ns"],
            [4, 7, 0],
            [10, 7, 1],
            [5, "e", 10],
            [4, 0, 42],
            [21],
            [0, 10],
            [4, 0, 99],
            [21]
        ],
        al_cons(al_put(#{}, 10, true), #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        al_vec([#{}, #{}, al_put(#{}, "xjta_0", true), nil, true]),
        #{},
        nil
    ),
    P2CcwRax = xa_be_x64_ccw_scan_hot(
        [[2, 3, 5, -16], [1, 4, 5], [19, 5], [21]],
        [al_cons(3, -16)],
        -16,
        #{},
        #{},
        0,
        #{},
        #{}
    ),
    P2ExtTg = xa_be_x64_ext_tail_lbls([[0, 10], [7, "rt_tail_guard"], [0, 20], [7, "xfn_other"]], #{}),
    P2FxguardConst = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_fxg_c"],
            [10, 2, 7],
            [5, "ne", 10],
            [1, 1, 2],
            [25, 1, 0],
            [13, 1, 7],
            [5, "ne", 20],
            [148, 6, 2, 0, 0, 0],
            [0, 10],
            [21],
            [0, 20],
            [75]
        ],
        al_cons(al_put(al_put(#{}, 10, true), 20, true), #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        #{},
        nil
    ),
    P2PredCopyConst = xa_be_x64_peep_run_ex(
        [
            [0, "xfn_pcc"],
            [10, 0, 7],
            [5, "ne", 30],
            [4, 0, 7],
            [1, 15, 0],
            [7, 20],
            [0, 11],
            [10, 0, 7],
            [5, "ne", 30],
            [1, 14, 0],
            [8, 21],
            [0, 12],
            [1, 0, 3],
            [10, 3, 7],
            [5, "ne", 30],
            [1, 15, 0],
            [51],
            [0, 20],
            [1, 0, 15],
            [13, 0, 7],
            [5, "ne", 30],
            [21],
            [0, 21],
            [21],
            [0, 30],
            [75]
        ],
        al_cons(al_put(al_put(al_put(al_put(al_put(#{}, 11, true), 12, true), 20, true), 21, true), 30, true), #{}),
        -1000000000,
        nil,
        nil,
        nil,
        nil,
        nil,
        nil,
        al_vec([
            al_put(al_put(#{}, 20, true), 21, true),
            al_put(al_put(#{}, 20, [copy | al_cons(15, 0)]), 21, [copy | al_cons(14, 0)]),
            #{},
            nil,
            nil
        ]),
        #{},
        nil
    ),
    xa_be_x64_selftest_c17(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps,
            P2RiprR11,
            P2RiprMv11,
            P2RiprChain11,
            P2RiprJc,
            P2RiprJitMv,
            P2RiprJitCh,
            P2SetccLive,
            P2SibSt,
            P2OvlSt,
            P2SibEsc,
            P2MvTcst,
            P2SwDropEt,
            P2RiprPeep11,
            P2DropInv,
            P2SvOnlyM,
            P2DdbRes,
            P2DdbAddr,
            P2DdbRip17,
            P2DdbQuad47,
            P2DdbCyc3,
            P2DdbAlign,
            P2JtblNostatic,
            P2CcwRax,
            P2ExtTg,
            P2FxguardConst,
            P2PredCopyConst
        ])
    ).

%% Continuation #16 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c17(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = al_at(S, 205),
    P2RiprMv11 = al_at(S, 206),
    P2RiprChain11 = al_at(S, 207),
    P2RiprJc = al_at(S, 208),
    P2RiprJitMv = al_at(S, 209),
    P2RiprJitCh = al_at(S, 210),
    P2SetccLive = al_at(S, 211),
    P2SibSt = al_at(S, 212),
    P2OvlSt = al_at(S, 213),
    P2SibEsc = al_at(S, 214),
    P2MvTcst = al_at(S, 215),
    P2SwDropEt = al_at(S, 216),
    P2RiprPeep11 = al_at(S, 217),
    P2DropInv = al_at(S, 218),
    P2SvOnlyM = al_at(S, 219),
    P2DdbRes = al_at(S, 220),
    P2DdbAddr = al_at(S, 221),
    P2DdbRip17 = al_at(S, 222),
    P2DdbQuad47 = al_at(S, 223),
    P2DdbCyc3 = al_at(S, 224),
    P2DdbAlign = al_at(S, 225),
    P2JtblNostatic = al_at(S, 226),
    P2CcwRax = al_at(S, 227),
    P2ExtTg = al_at(S, 228),
    P2FxguardConst = al_at(S, 229),
    P2PredCopyConst = al_at(S, 230),
    Peep2Ok = case (not (P2Mod =:= nil orelse P2Mod =:= [])) of
        true ->
            case (not al_truthy(xa_air_err_p(P2Res))) of
                true ->
                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2FxguardConst, [1, 1, 2])) of
                        true ->
                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2FxguardConst, [4, 1, 7]))) of
                                true ->
                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2PredCopyConst, [1, 15, 0])) of
                                        true ->
                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2PredCopyConst, [1, 14, 0])) of
                                                true ->
                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2PredCopyConst, [1, 15, 3])) of
                                                        true ->
                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2PredCopyConst, [4, 15, 7]))) of
                                                                true ->
                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2PredCopyConst, [4, 14, 7]))) of
                                                                        true ->
                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2MvTcst, [150, 224, 0])) of
                                                                                true ->
                                                                                    case (P2SwDropEt =:= nil orelse P2SwDropEt =:= []) of
                                                                                        true ->
                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2RiprPeep11, [1, 0, 11])) of
                                                                                                true ->
                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DropInv, [1, 0, 7])) of
                                                                                                        true ->
                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DropInv, [4, 0, 0]))) of
                                                                                                                true ->
                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DropInv, [163, 0, 0]))) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_sv", P2SvOnlyM, nil)) of
                                                                                                                                true ->
                                                                                                                                    case (not al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", P2SvOnlyM, nil))) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(xa_be_x64_sw_fc_callee_ok_p("xfn_mv", P2SvOnlyM, true)) of
                                                                                                                                                true ->
                                                                                                                                                    case (not al_truthy(xa_be_x64_sw_fc_callee_ok_p("rt_cmp", P2SvOnlyM, true))) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(xa_be_x64_sw_fc_callee_ok_p("rt_b_vec_ref", P2SvOnlyM, nil)) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbRes, [0, 99]))) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (xa_be_x64_drop_dead_blks(P2DdbAddr, nil) =:= P2DdbAddr) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (xa_be_x64_drop_dead_blks(P2DdbRip17, nil) =:= P2DdbRip17) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (xa_be_x64_drop_dead_blks(P2DdbQuad47, nil) =:= P2DdbQuad47) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbCyc3, [0, 10]))) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbCyc3, [0, 20]))) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbCyc3, [0, 30])) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbCyc3, [7, 30])) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbAlign, [0, 99]))) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbAlign, [51])) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DdbAlign, [0, 10])) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2JtblNostatic, [5, "e", 10])) of
                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                    case (not (P2CcwRax =:= nil orelse P2CcwRax =:= [])) of
                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                            case (not ((al_nth(0, P2CcwRax) band 1) =:= 0)) of
                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                    case (not maps:is_key(10, P2ExtTg)) of
                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                            case maps:is_key(20, P2ExtTg) of
                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_op_p(P2Cs, 76)) of
                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(P2Cs, 140))) of
                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2Cs, 141))) of
                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(P2Sl, 44)) of
                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2Sl, 34))) of
                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_op_p(P2Ng, 61)) of
                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                    case (xa_be_x64_ir_count_op(P2DupCmp, 10, 0) =:= 1) of
                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lr, [16, 0, "g_sym"])) of
                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lr, [44, 1, 2, 3, 8])) of
                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lv, [1, 8, 7]))) of
                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2Lv, 140))) of
                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lv, [5, "b", 1])) of
                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lv, [14, 0, 7, 8])) of
                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Lv, [163, 0, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2FwdIr, [10, 7, 7])) of
                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2FwdIr, [1, 1, 7]))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2LoopIr, [10, 1, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2LoopIr, [1, 1, 7])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DblMov, [148, 0, 7, 7, 0, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2DblLea, [148, 0, 8, 8, 0, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Boom5, [148, 0, 8, 8, 0, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2Jmps, [1, 0, 1])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2RiprR11, 17))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2RiprMv11, [17, "ext_g", 11]))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_exact_op_p(P2RiprChain11, [17, "ext_g", 11]))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_pairp(al_nth(0, P2RiprJitMv)) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_pairp(al_nth(0, P2RiprJitCh)) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case (not al_truthy(xa_be_x64_ir_has_op_p(P2SetccLive, 140))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2SetccLive, 141))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SetccLive, [5, "ge", 10])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SetccLive, [4, 8, 1])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SetccLive, [4, 8, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case (not al_truthy(xa_be_x64_ir_has_op_p(P2SetccLive, 10))) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(begin
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                Mp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    [
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [0, "xfn_setcc_mp"],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [22, 7, 6],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [140, "l", 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [141, 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [10, 8, 0],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [6, "e", 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [1, 0, 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [21],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [0, 11],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [4, 8, 3],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [7, 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [0, 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        [21]
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    ]
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                ),
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                case al_truthy(xa_be_x64_ir_has_exact_op_p(Mp, [140, "l", 8])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        case al_truthy(xa_be_x64_ir_has_exact_op_p(Mp, [141, 8])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                case al_truthy(xa_be_x64_ir_has_exact_op_p(Mp, [6, "ge", 10])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        (not al_truthy(xa_be_x64_ir_has_op_p(Mp, 10)));
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        end;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                end
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            end) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(begin
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        P2SetccMp = xa_be_x64_liveness_opt(
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            [
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [0, "xfn_setcc_mp2"],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [10, 9, 0],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [5, "e", 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [22, 7, 6],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [140, "l", 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [141, 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [10, 8, 0],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [6, "e", 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [1, 0, 8],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [21],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [0, 10],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [14, 0, 8, 5],
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                [21]
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            ]
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        ),
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SetccMp, [140, "l", 8])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SetccMp, [141, 8])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        xa_be_x64_ir_has_exact_op_p(P2SetccMp, [6, "ge", 10]);
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                end;
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            false -> nil
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        end
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    end) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SibSt, [2, 0, 5, -16])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_truthy(xa_be_x64_ir_has_exact_op_p(P2OvlSt, [2, 0, 5, -16])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            case al_truthy(xa_be_x64_ir_has_exact_op_p(P2SibEsc, [2, 0, 5, -16])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    case al_null(xa_be_x64_peep_fold_lea_load([14, 8, 5, -16], [148, 8, 7, 8, 0, 0])) of
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                            xa_be_x64_ins_rbp_below_p([148, 8, 7, 5, 0, -16], -8);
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
    end,
    xa_be_x64_selftest_c18(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps,
            P2RiprR11,
            P2RiprMv11,
            P2RiprChain11,
            P2RiprJc,
            P2RiprJitMv,
            P2RiprJitCh,
            P2SetccLive,
            P2SibSt,
            P2OvlSt,
            P2SibEsc,
            P2MvTcst,
            P2SwDropEt,
            P2RiprPeep11,
            P2DropInv,
            P2SvOnlyM,
            P2DdbRes,
            P2DdbAddr,
            P2DdbRip17,
            P2DdbQuad47,
            P2DdbCyc3,
            P2DdbAlign,
            P2JtblNostatic,
            P2CcwRax,
            P2ExtTg,
            P2FxguardConst,
            Peep2Ok
        ])
    ).

%% Continuation #17 of `xa-be-x64-selftest`: unpacks state vec and runs next batch of checks.
xa_be_x64_selftest_c18(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = al_at(S, 205),
    P2RiprMv11 = al_at(S, 206),
    P2RiprChain11 = al_at(S, 207),
    P2RiprJc = al_at(S, 208),
    P2RiprJitMv = al_at(S, 209),
    P2RiprJitCh = al_at(S, 210),
    P2SetccLive = al_at(S, 211),
    P2SibSt = al_at(S, 212),
    P2OvlSt = al_at(S, 213),
    P2SibEsc = al_at(S, 214),
    P2MvTcst = al_at(S, 215),
    P2SwDropEt = al_at(S, 216),
    P2RiprPeep11 = al_at(S, 217),
    P2DropInv = al_at(S, 218),
    P2SvOnlyM = al_at(S, 219),
    P2DdbRes = al_at(S, 220),
    P2DdbAddr = al_at(S, 221),
    P2DdbRip17 = al_at(S, 222),
    P2DdbQuad47 = al_at(S, 223),
    P2DdbCyc3 = al_at(S, 224),
    P2DdbAlign = al_at(S, 225),
    P2JtblNostatic = al_at(S, 226),
    P2CcwRax = al_at(S, 227),
    P2ExtTg = al_at(S, 228),
    P2FxguardConst = al_at(S, 229),
    Peep2Ok = al_at(S, 230),
    R2St = xa_be_x64_r2_selftest(),
    R2Ok = (R2St =:= true),
    Cg3St = xa_be_x64_cg3_selftest(),
    Cg3Ok = (Cg3St =:= true),
    LepSt = xa_be_x64_load_extra_params(true, nil, SxSpFr, [nil, nil, Cmod0]),
    LepOk = xa_be_x64_ir_has_exact_op_p(al_nth(0, LepSt), [150, 200, 0]),
    RawOk = case al_truthy(LepOk) of
        true ->
            case al_truthy(xa_be_x64_raw_str_align_ok_p(24)) of
                true ->
                    xa_be_x64_bclo_align_ok_p();
                false -> nil
            end;
        false -> nil
    end,
    JitRes = xa_be_x64_jit_selftest(Cmod0),
    JitOk = (JitRes =:= true),
    SimdSt = xa_be_x64_simd_selftest(),
    SimdOk = (SimdSt =:= true),
    SgSt = xa_be_x64_guard_selftest(Cmod0),
    SgOk = (SgSt =:= true),
    SsSt = xa_be_x64_steady_selftest(Cmod0),
    SsOk = (SsSt =:= true),
    AllOk = case al_truthy(AbiOk) of
        true ->
            case al_truthy(ParsedOk) of
                true ->
                    case al_truthy(FullOk) of
                        true ->
                            case al_truthy(FastOk) of
                                true ->
                                    case al_truthy(M3Checks) of
                                        true ->
                                            case al_truthy(PeepOk) of
                                                true ->
                                                    case al_truthy(VbOk) of
                                                        true ->
                                                            case al_truthy(CsOk) of
                                                                true ->
                                                                    case al_truthy(ParLblOk) of
                                                                        true ->
                                                                            case al_truthy(NegOk) of
                                                                                true ->
                                                                                    case al_truthy(H2Ok) of
                                                                                        true ->
                                                                                            case al_truthy(SelfCountedOk) of
                                                                                                true ->
                                                                                                    case al_truthy(PrivOk) of
                                                                                                        true ->
                                                                                                            case al_truthy(M4bOk) of
                                                                                                                true ->
                                                                                                                    case al_truthy(ShOk) of
                                                                                                                        true ->
                                                                                                                            case al_truthy(LimOk) of
                                                                                                                                true ->
                                                                                                                                    case al_truthy(SxOk) of
                                                                                                                                        true ->
                                                                                                                                            case al_truthy(R3Ok) of
                                                                                                                                                true ->
                                                                                                                                                    case al_truthy(R4eOk) of
                                                                                                                                                        true ->
                                                                                                                                                            case al_truthy(R5Ok) of
                                                                                                                                                                true ->
                                                                                                                                                                    case al_truthy(AdvOk) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case al_truthy(Peep2Ok) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case al_truthy(R2Ok) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case al_truthy(Cg3Ok) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case al_truthy(RawOk) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case al_truthy(JitOk) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case al_truthy(SimdOk) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case al_truthy(SgOk) of true -> SsOk; false -> nil end;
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
    end,
    xa_be_x64_selftest_c19(
        al_vec([
            _JtblMaskCheck,
            AbiVec,
            AbiCons,
            AbiFxadd,
            AbiVsum,
            AbiAuw,
            AbiSelf,
            AbiUnk,
            AbiSchk,
            AbiSrstr,
            AbiSrsym,
            AbiMgsr,
            AbiSreq,
            AbiNump,
            AbiV2i,
            AbiI2v,
            AbiFbox,
            AbiRst,
            AbiRsp,
            AbiRdl,
            AbiRmb,
            AbiPar,
            AbiFut,
            AbiFrc,
            AbiSpw,
            AbiSnd,
            AbiRcv,
            AbiRtm,
            AbiMon,
            AbiPmp,
            AbiPmv,
            AbiPfd,
            AbiHmc,
            HijackFm,
            AbiOk,
            AirSrc,
            Pr,
            ParsedOk,
            ModIr,
            FnLblMap,
            Cmod0,
            ResFull,
            ResFast,
            FullOk,
            FastOk,
            M3Ir,
            ArithIr,
            SimdIr,
            LeafIr,
            SelfGcIr,
            M3Checks,
            PeepOk,
            VbSrc,
            VbPr,
            VbRes,
            VbOk,
            CsSrc,
            CsPr,
            CsFn0,
            CsBlk0,
            CsInsts,
            CsFn1,
            CsResFull,
            CsResFast,
            CsOk,
            ParCmod,
            ParLblOk,
            NegChk,
            NegOk,
            H2Src,
            H2Pr,
            H2Opt,
            H2Res,
            H2Ok,
            SelfCountedOk,
            PrivSrc,
            PrivPr,
            PrivMod,
            PrivNoprivErr,
            PrivResFull,
            PrivResFast,
            PrivIrFull,
            PrivIrFast,
            PrivOk,
            M4bSysOk,
            M4bSrc,
            M4bPr,
            M4bMod,
            M4bRes,
            M4bIrs,
            M4bAlIr,
            M4bFlIr,
            M4bSyIr,
            M4bOk,
            ShFr,
            ShVm,
            ShLm,
            ShIr,
            ShOk,
            LimOk,
            SxVm,
            SxLm,
            SxL64,
            SxL32,
            SxL8,
            SxS64,
            SxS32,
            SxS8,
            SxRbp,
            SxR13,
            SxRsp,
            SxR12,
            SxD16,
            SxSd16,
            SxOk,
            R3NogcOk,
            R3Src,
            R3Pr,
            R3Mod,
            R3FnMap,
            R3Res,
            R3Irs,
            R3ClzIr,
            R3SelIr,
            R3LoadIr,
            R3BswIr,
            R3MemIr,
            SelVm,
            SelLmC,
            SelCAlias,
            SelTAlias,
            SelFAlias,
            SelStrC,
            ClzAlias,
            R3Ok,
            R4eSrc,
            R4ePr,
            R4eMod,
            R4eRes,
            R4eIrs,
            R4eMcpIr,
            R4eCloIr,
            R4eOk,
            AbiF64str,
            R5Src,
            R5Pr,
            R5Mod,
            R5Res,
            R5Irs,
            R5OpsIr,
            R5F64Ir,
            R5CrIr,
            TcAuwIdx,
            TcMvcIdx,
            TcMvmIdx,
            WbOnlyPr,
            WbOnlyRefs,
            R5Cmp0,
            R5Ok,
            BjPr,
            BjMod,
            BjFmap,
            BjRes,
            BjIr,
            BiAndOk,
            BiBjOk,
            FlPeep,
            LiveFlags,
            ZeroLive,
            JumpDead,
            ZeroJump,
            ZeroDead,
            RemovedSink,
            ZeroThroughO2,
            TestAfterNop,
            TestThroughO2,
            TestO2Tail,
            LeaCopy,
            LeaLive,
            PInv,
            PDmv,
            PAdd,
            SxSpVm,
            SxSpLm,
            SxSpFr,
            SxSpSt,
            SxSpLd,
            AdvOk,
            P2Src,
            P2Pr,
            P2Mod,
            P2Res,
            P2Irs,
            P2Cs,
            P2Sl,
            P2Ng,
            P2DupCmp,
            P2Lr,
            P2Lv,
            P2FwdIr,
            P2LoopIr,
            P2DblMov,
            P2DblLea,
            P2Boom5,
            P2Jmps,
            P2RiprR11,
            P2RiprMv11,
            P2RiprChain11,
            P2RiprJc,
            P2RiprJitMv,
            P2RiprJitCh,
            P2SetccLive,
            P2SibSt,
            P2OvlSt,
            P2SibEsc,
            P2MvTcst,
            P2SwDropEt,
            P2RiprPeep11,
            P2DropInv,
            P2SvOnlyM,
            P2DdbRes,
            P2DdbAddr,
            P2DdbRip17,
            P2DdbQuad47,
            P2DdbCyc3,
            P2DdbAlign,
            P2JtblNostatic,
            P2CcwRax,
            P2ExtTg,
            P2FxguardConst,
            Peep2Ok,
            R2St,
            R2Ok,
            Cg3St,
            Cg3Ok,
            LepSt,
            LepOk,
            RawOk,
            JitRes,
            JitOk,
            SimdSt,
            SimdOk,
            SgSt,
            SgOk,
            SsSt,
            SsOk,
            AllOk
        ])
    ).

%% Final continuation of `xa-be-x64-selftest`: unpacks the full state vec and returns the combined check report.
xa_be_x64_selftest_c19(S) ->
    _JtblMaskCheck = al_at(S, 0),
    AbiVec = al_at(S, 1),
    AbiCons = al_at(S, 2),
    AbiFxadd = al_at(S, 3),
    AbiVsum = al_at(S, 4),
    AbiAuw = al_at(S, 5),
    AbiSelf = al_at(S, 6),
    AbiUnk = al_at(S, 7),
    AbiSchk = al_at(S, 8),
    AbiSrstr = al_at(S, 9),
    AbiSrsym = al_at(S, 10),
    AbiMgsr = al_at(S, 11),
    AbiSreq = al_at(S, 12),
    AbiNump = al_at(S, 13),
    AbiV2i = al_at(S, 14),
    AbiI2v = al_at(S, 15),
    AbiFbox = al_at(S, 16),
    AbiRst = al_at(S, 17),
    AbiRsp = al_at(S, 18),
    AbiRdl = al_at(S, 19),
    AbiRmb = al_at(S, 20),
    AbiPar = al_at(S, 21),
    AbiFut = al_at(S, 22),
    AbiFrc = al_at(S, 23),
    AbiSpw = al_at(S, 24),
    AbiSnd = al_at(S, 25),
    AbiRcv = al_at(S, 26),
    AbiRtm = al_at(S, 27),
    AbiMon = al_at(S, 28),
    AbiPmp = al_at(S, 29),
    AbiPmv = al_at(S, 30),
    AbiPfd = al_at(S, 31),
    AbiHmc = al_at(S, 32),
    HijackFm = al_at(S, 33),
    AbiOk = al_at(S, 34),
    AirSrc = al_at(S, 35),
    Pr = al_at(S, 36),
    ParsedOk = al_at(S, 37),
    ModIr = al_at(S, 38),
    FnLblMap = al_at(S, 39),
    Cmod0 = al_at(S, 40),
    ResFull = al_at(S, 41),
    ResFast = al_at(S, 42),
    FullOk = al_at(S, 43),
    FastOk = al_at(S, 44),
    M3Ir = al_at(S, 45),
    ArithIr = al_at(S, 46),
    SimdIr = al_at(S, 47),
    LeafIr = al_at(S, 48),
    SelfGcIr = al_at(S, 49),
    M3Checks = al_at(S, 50),
    PeepOk = al_at(S, 51),
    VbSrc = al_at(S, 52),
    VbPr = al_at(S, 53),
    VbRes = al_at(S, 54),
    VbOk = al_at(S, 55),
    CsSrc = al_at(S, 56),
    CsPr = al_at(S, 57),
    CsFn0 = al_at(S, 58),
    CsBlk0 = al_at(S, 59),
    CsInsts = al_at(S, 60),
    CsFn1 = al_at(S, 61),
    CsResFull = al_at(S, 62),
    CsResFast = al_at(S, 63),
    CsOk = al_at(S, 64),
    ParCmod = al_at(S, 65),
    ParLblOk = al_at(S, 66),
    NegChk = al_at(S, 67),
    NegOk = al_at(S, 68),
    H2Src = al_at(S, 69),
    H2Pr = al_at(S, 70),
    H2Opt = al_at(S, 71),
    H2Res = al_at(S, 72),
    H2Ok = al_at(S, 73),
    SelfCountedOk = al_at(S, 74),
    PrivSrc = al_at(S, 75),
    PrivPr = al_at(S, 76),
    PrivMod = al_at(S, 77),
    PrivNoprivErr = al_at(S, 78),
    PrivResFull = al_at(S, 79),
    PrivResFast = al_at(S, 80),
    PrivIrFull = al_at(S, 81),
    PrivIrFast = al_at(S, 82),
    PrivOk = al_at(S, 83),
    M4bSysOk = al_at(S, 84),
    M4bSrc = al_at(S, 85),
    M4bPr = al_at(S, 86),
    M4bMod = al_at(S, 87),
    M4bRes = al_at(S, 88),
    M4bIrs = al_at(S, 89),
    M4bAlIr = al_at(S, 90),
    M4bFlIr = al_at(S, 91),
    M4bSyIr = al_at(S, 92),
    M4bOk = al_at(S, 93),
    ShFr = al_at(S, 94),
    ShVm = al_at(S, 95),
    ShLm = al_at(S, 96),
    ShIr = al_at(S, 97),
    ShOk = al_at(S, 98),
    LimOk = al_at(S, 99),
    SxVm = al_at(S, 100),
    SxLm = al_at(S, 101),
    SxL64 = al_at(S, 102),
    SxL32 = al_at(S, 103),
    SxL8 = al_at(S, 104),
    SxS64 = al_at(S, 105),
    SxS32 = al_at(S, 106),
    SxS8 = al_at(S, 107),
    SxRbp = al_at(S, 108),
    SxR13 = al_at(S, 109),
    SxRsp = al_at(S, 110),
    SxR12 = al_at(S, 111),
    SxD16 = al_at(S, 112),
    SxSd16 = al_at(S, 113),
    SxOk = al_at(S, 114),
    R3NogcOk = al_at(S, 115),
    R3Src = al_at(S, 116),
    R3Pr = al_at(S, 117),
    R3Mod = al_at(S, 118),
    R3FnMap = al_at(S, 119),
    R3Res = al_at(S, 120),
    R3Irs = al_at(S, 121),
    R3ClzIr = al_at(S, 122),
    R3SelIr = al_at(S, 123),
    R3LoadIr = al_at(S, 124),
    R3BswIr = al_at(S, 125),
    R3MemIr = al_at(S, 126),
    SelVm = al_at(S, 127),
    SelLmC = al_at(S, 128),
    SelCAlias = al_at(S, 129),
    SelTAlias = al_at(S, 130),
    SelFAlias = al_at(S, 131),
    SelStrC = al_at(S, 132),
    ClzAlias = al_at(S, 133),
    R3Ok = al_at(S, 134),
    R4eSrc = al_at(S, 135),
    R4ePr = al_at(S, 136),
    R4eMod = al_at(S, 137),
    R4eRes = al_at(S, 138),
    R4eIrs = al_at(S, 139),
    R4eMcpIr = al_at(S, 140),
    R4eCloIr = al_at(S, 141),
    R4eOk = al_at(S, 142),
    AbiF64str = al_at(S, 143),
    R5Src = al_at(S, 144),
    R5Pr = al_at(S, 145),
    R5Mod = al_at(S, 146),
    R5Res = al_at(S, 147),
    R5Irs = al_at(S, 148),
    R5OpsIr = al_at(S, 149),
    R5F64Ir = al_at(S, 150),
    R5CrIr = al_at(S, 151),
    TcAuwIdx = al_at(S, 152),
    TcMvcIdx = al_at(S, 153),
    TcMvmIdx = al_at(S, 154),
    WbOnlyPr = al_at(S, 155),
    WbOnlyRefs = al_at(S, 156),
    R5Cmp0 = al_at(S, 157),
    R5Ok = al_at(S, 158),
    BjPr = al_at(S, 159),
    BjMod = al_at(S, 160),
    BjFmap = al_at(S, 161),
    BjRes = al_at(S, 162),
    BjIr = al_at(S, 163),
    BiAndOk = al_at(S, 164),
    BiBjOk = al_at(S, 165),
    FlPeep = al_at(S, 166),
    LiveFlags = al_at(S, 167),
    ZeroLive = al_at(S, 168),
    JumpDead = al_at(S, 169),
    ZeroJump = al_at(S, 170),
    ZeroDead = al_at(S, 171),
    RemovedSink = al_at(S, 172),
    ZeroThroughO2 = al_at(S, 173),
    TestAfterNop = al_at(S, 174),
    TestThroughO2 = al_at(S, 175),
    TestO2Tail = al_at(S, 176),
    LeaCopy = al_at(S, 177),
    LeaLive = al_at(S, 178),
    PInv = al_at(S, 179),
    PDmv = al_at(S, 180),
    PAdd = al_at(S, 181),
    SxSpVm = al_at(S, 182),
    SxSpLm = al_at(S, 183),
    SxSpFr = al_at(S, 184),
    SxSpSt = al_at(S, 185),
    SxSpLd = al_at(S, 186),
    AdvOk = al_at(S, 187),
    P2Src = al_at(S, 188),
    P2Pr = al_at(S, 189),
    P2Mod = al_at(S, 190),
    P2Res = al_at(S, 191),
    P2Irs = al_at(S, 192),
    P2Cs = al_at(S, 193),
    P2Sl = al_at(S, 194),
    P2Ng = al_at(S, 195),
    P2DupCmp = al_at(S, 196),
    P2Lr = al_at(S, 197),
    P2Lv = al_at(S, 198),
    P2FwdIr = al_at(S, 199),
    P2LoopIr = al_at(S, 200),
    P2DblMov = al_at(S, 201),
    P2DblLea = al_at(S, 202),
    P2Boom5 = al_at(S, 203),
    P2Jmps = al_at(S, 204),
    P2RiprR11 = al_at(S, 205),
    P2RiprMv11 = al_at(S, 206),
    P2RiprChain11 = al_at(S, 207),
    P2RiprJc = al_at(S, 208),
    P2RiprJitMv = al_at(S, 209),
    P2RiprJitCh = al_at(S, 210),
    P2SetccLive = al_at(S, 211),
    P2SibSt = al_at(S, 212),
    P2OvlSt = al_at(S, 213),
    P2SibEsc = al_at(S, 214),
    P2MvTcst = al_at(S, 215),
    P2SwDropEt = al_at(S, 216),
    P2RiprPeep11 = al_at(S, 217),
    P2DropInv = al_at(S, 218),
    P2SvOnlyM = al_at(S, 219),
    P2DdbRes = al_at(S, 220),
    P2DdbAddr = al_at(S, 221),
    P2DdbRip17 = al_at(S, 222),
    P2DdbQuad47 = al_at(S, 223),
    P2DdbCyc3 = al_at(S, 224),
    P2DdbAlign = al_at(S, 225),
    P2JtblNostatic = al_at(S, 226),
    P2CcwRax = al_at(S, 227),
    P2ExtTg = al_at(S, 228),
    P2FxguardConst = al_at(S, 229),
    Peep2Ok = al_at(S, 230),
    R2St = al_at(S, 231),
    R2Ok = al_at(S, 232),
    Cg3St = al_at(S, 233),
    Cg3Ok = al_at(S, 234),
    LepSt = al_at(S, 235),
    LepOk = al_at(S, 236),
    RawOk = al_at(S, 237),
    JitRes = al_at(S, 238),
    JitOk = al_at(S, 239),
    SimdSt = al_at(S, 240),
    SimdOk = al_at(S, 241),
    SgSt = al_at(S, 242),
    SgOk = al_at(S, 243),
    SsSt = al_at(S, 244),
    SsOk = al_at(S, 245),
    AllOk = al_at(S, 246),
    case al_truthy(AllOk) of
        true ->
            xa_air_ok(
                [
                    abi,
                    AbiOk,
                    full,
                    FullOk,
                    fast,
                    FastOk,
                    m3,
                    M3Checks,
                    peephole,
                    PeepOk,
                    'val-bits',
                    VbOk,
                    'clo-self',
                    CsOk,
                    'par-lbl',
                    ParLblOk,
                    'neg-caught',
                    NegOk,
                    'h2-big-shift',
                    H2Ok,
                    priv,
                    PrivOk,
                    m4b,
                    M4bOk,
                    'shift-clobber',
                    ShOk,
                    limits,
                    LimOk,
                    'sib-loadx-storex',
                    SxOk,
                    r3,
                    R3Ok,
                    r4e,
                    R4eOk,
                    r5,
                    R5Ok,
                    peep2,
                    Peep2Ok,
                    r2,
                    R2Ok,
                    cg3,
                    Cg3Ok,
                    'raw-data',
                    RawOk,
                    jit,
                    JitOk,
                    simd,
                    SimdOk,
                    'stack-guard',
                    SgOk,
                    steady,
                    SsOk,
                    'n-funcs',
                    case al_truthy(FullOk) of
                        true -> xa_list_len(al_nth(0, al_cdr(ResFull)));
                        false -> 0
                    end
                ]
            );
        false ->
            xa_air_err(
                [
                    abi,
                    AbiOk,
                    parsed,
                    case al_truthy(ParsedOk) of
                        true -> true;
                        false -> al_cdr(Pr)
                    end,
                    full,
                    case al_truthy(xa_air_err_p(ResFull)) of
                        true -> al_cdr(ResFull);
                        false -> FullOk
                    end,
                    fast,
                    case al_truthy(xa_air_err_p(ResFast)) of
                        true -> al_cdr(ResFast);
                        false -> FastOk
                    end,
                    m3,
                    M3Checks,
                    peephole,
                    PeepOk,
                    'val-bits',
                    case al_truthy(xa_air_err_p(VbRes)) of
                        true -> al_cdr(VbRes);
                        false -> VbOk
                    end,
                    'clo-self',
                    case al_truthy(xa_air_err_p(CsResFull)) of
                        true -> al_cdr(CsResFull);
                        false -> CsOk
                    end,
                    'par-lbl',
                    ParLblOk,
                    'neg-caught',
                    NegOk,
                    'h2-big-shift',
                    case al_truthy(xa_air_err_p(H2Res)) of
                        true -> al_cdr(H2Res);
                        false -> H2Ok
                    end,
                    priv,
                    case al_truthy(xa_air_err_p(PrivResFull)) of
                        true -> al_cdr(PrivResFull);
                        false -> PrivOk
                    end,
                    m4b,
                    case al_truthy(xa_air_err_p(M4bRes)) of
                        true -> al_cdr(M4bRes);
                        false -> case al_truthy(M4bOk) of
                            true -> true;
                            false -> [
                                sys,
                                M4bSysOk,
                                al18,
                                xa_be_x64_ir_has_op_p(M4bAlIr, 18),
                                al14,
                                xa_be_x64_ir_has_op_p(M4bAlIr, 14),
                                alchk,
                                xa_be_x64_check_ir_opts(M4bAlIr, nil, 0, true),
                                fl18,
                                xa_be_x64_ir_has_op_p(M4bFlIr, 18),
                                flchk,
                                xa_be_x64_check_ir_opts(M4bFlIr, nil, 0, true),
                                sy53,
                                xa_be_x64_ir_has_op_p(M4bSyIr, 53),
                                sychk,
                                xa_be_x64_check_ir_opts(M4bSyIr, nil, 0, true)
                            ]
                        end
                    end,
                    'shift-clobber',
                    ShOk,
                    limits,
                    LimOk,
                    'sib-loadx-storex',
                    [
                        l64,
                        xa_be_x64_ir_has_exact_op_p(SxL64, [44, 2, 0, 1]),
                        l64len,
                        xa_list_len(SxL64),
                        l32,
                        xa_be_x64_ir_has_exact_op_p(SxL32, [120, 2, 0, 1]),
                        l32sh,
                        xa_be_x64_ir_count_op(SxL32, 34, 0),
                        l32sa,
                        xa_be_x64_ir_count_op(SxL32, 36, 0),
                        l8,
                        xa_be_x64_ir_has_exact_op_p(SxL8, [40, 2, 0, 1]),
                        s64,
                        xa_be_x64_ir_has_exact_op_p(SxS64, [45, 0, 1, 2]),
                        s32,
                        xa_be_x64_ir_has_exact_op_p(SxS32, [43, 0, 1, 2]),
                        s8,
                        xa_be_x64_ir_has_exact_op_p(SxS8, [41, 0, 1, 2]),
                        rbp,
                        xa_be_x64_ir_has_exact_op_p(SxRbp, [44, 2, 5, 1]),
                        r13,
                        xa_be_x64_ir_has_exact_op_p(SxR13, [44, 2, 13, 1]),
                        rsp,
                        [
                            (not al_truthy(xa_be_x64_ir_has_op_p(SxRsp, 44))),
                            xa_be_x64_ir_has_exact_op_p(SxRsp, [148, 11, 0, 11, 3, 0])
                        ],
                        r12,
                        [xa_be_x64_ir_has_exact_op_p(SxR12, [44, 2, 0, 12]), xa_list_len(SxR12)],
                        d16,
                        xa_be_x64_ir_has_exact_op_p(SxD16, [44, 2, 0, 1, 16]),
                        sd16,
                        xa_be_x64_ir_has_exact_op_p(SxSd16, [45, 0, 1, 2, 16]),
                        chk1,
                        xa_be_x64_check_ir_opts(al_cons([0, "xfn_sx"], xa_append_fast(SxRbp, [[21]])), nil, 0, true),
                        chk2,
                        xa_be_x64_check_ir_opts(al_cons([0, "xfn_sx"], xa_append_fast(SxR13, [[21]])), nil, 0, true)
                    ],
                    r3,
                    case al_truthy(xa_air_err_p(R3Res)) of
                        true -> al_cdr(R3Res);
                        false -> case al_truthy(R3Ok) of
                            true -> true;
                            false -> [
                                nogc,
                                R3NogcOk,
                                chk,
                                xa_be_x64_check_all_fns_ir(R3Irs, xa_air_mod_funcs(R3Mod)),
                                clz,
                                [xa_be_x64_ir_has_op_p(R3ClzIr, 139), (not al_truthy(xa_be_x64_ir_has_op_p(R3ClzIr, 18)))],
                                mem,
                                [
                                    xa_be_x64_ir_has_exact_op_p(R3MemIr, [4, 0, 72340172838076673]),
                                    xa_be_x64_ir_has_op_p(R3MemIr, 37),
                                    xa_be_x64_ir_has_exact_op_p(R3MemIr, [3, 7, 0, 0]),
                                    xa_be_x64_ir_has_op_p(R3MemIr, 39),
                                    xa_be_x64_ir_has_op_p(R3MemIr, 55),
                                    xa_be_x64_ir_has_op_p(R3MemIr, 54)
                                ],
                                sel,
                                [
                                    xa_be_x64_ir_has_op_p(R3SelIr, 76),
                                    xa_be_x64_ir_count_op(R3SelIr, 5, 0),
                                    (not al_truthy(xa_be_x64_ir_has_op_p(R3SelIr, 7))),
                                    (not al_truthy(xa_be_x64_ir_has_op_p(R3SelIr, 18))),
                                    xa_be_x64_ir_has_exact_op_p(SelCAlias, [28, 0, 0]),
                                    xa_be_x64_ir_has_exact_op_p(SelCAlias, [76, "ne", 0, 1]),
                                    xa_be_x64_ir_has_exact_op_p(SelTAlias, [76, "e", 1, 11]),
                                    xa_be_x64_ir_has_exact_op_p(SelFAlias, [76, "ne", 2, 11]),
                                    xa_be_x64_ir_has_op_p(SelStrC, 5)
                                ],
                                frameless,
                                [(not al_truthy(xa_be_x64_ir_has_op_p(R3LoadIr, 18))), xa_be_x64_ir_has_op_p(R3BswIr, 18)]
                            ]
                        end
                    end,
                    r4e,
                    case al_truthy(xa_air_err_p(R4eRes)) of
                        true -> al_cdr(R4eRes);
                        false -> R4eOk
                    end,
                    r5,
                    case al_truthy(xa_air_err_p(R5Res)) of
                        true -> al_cdr(R5Res);
                        false -> R5Ok
                    end,
                    adv,
                    AdvOk,
                    'self-counted',
                    SelfCountedOk,
                    peep2,
                    case al_truthy(xa_air_err_p(P2Res)) of
                        true -> al_cdr(P2Res);
                        false -> Peep2Ok
                    end,
                    r2,
                    R2St,
                    cg3,
                    Cg3St,
                    'raw-data',
                    RawOk,
                    jit,
                    JitRes,
                    simd,
                    SimdSt,
                    'stack-guard',
                    SgSt,
                    steady,
                    SsSt
                ]
            )
    end.

%% Alien-S AIR-L test module source (part a) consumed by `xa-be-x64-selftest`.
xa_be_x64_selftest_air_src_a() ->
    "(air-module be_x64_test\n              (data d_str string \"hello\")\n              (data d_big bigint 123456789012345678901234567890)\n              (data d_f64 f64 3.5)\n              (data d_pair pair (1 . 2))\n              (func helper ((a val) (b val) (c val) (d val) (e val) (f val) (g val)) -> (val val)\n                (attrs (effects read write alloc move hp) (caps))\n                (block entry ((a val) (b val) (c val) (d val) (e val) (f val) (g val))\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) a)\n                  (l.store (type val) p (i 16) g)\n                  (= (pv val) (l.tag p (i 1)))\n                  (l.store.wb (type val) pv (i 7) b)\n                  (ret pv g)))\n              (func arith_ops ((x i64) (y i64) (fx f64) (fy f64)) -> (i64)\n                (attrs (effects div trap) (caps))\n                (block entry ((x i64) (y i64) (fx f64) (fy f64))\n                  (= ((s i64) (ovf b1)) (l.add.ovf x y))\n                  (= (q i64) (l.sdiv s y))\n                  (= (r i64) (l.srem x y))\n                  (= (sh i64) (l.shl q r))\n                  (= (rt i32) (l.trunc q))\n                  (= (r32 i32) (l.trunc r))\n                  (= (rr i32) (l.rotr32 rt r32))\n                  (= (pc i64) (l.popcnt sh))\n                  (= (lz i64) (l.clz pc))\n                  (= (tz i64) (l.ctz lz))\n                  (= (has_sse2 b1) (l.cpu.has (sym sse2)))\n                  (= (fz f64) (l.fadd fx fy))\n                  (= (fm f64) (l.fma fx fy fz))\n                  (= (fs f64) (l.fsqrt fm))\n                  (= (fc b1) (l.fcmp (sym ult) fx fs))\n                  (= (f32a f32) (l.cvt.f32.f64 fx))\n                  (= (f32b f32) (l.cvt.f32.f64 fy))\n                  (= (f32m f32) (l.fma f32a f32b f32a))\n                  (= (f32s f32) (l.fsqrt f32m))\n                  (= (f32c b1) (l.fcmp (sym oeq) f32a f32s))\n                  (= (fc64 i64) (l.zext fc))\n                  (= (f32c64 i64) (l.zext f32c))\n                  (= (cboth i64) (l.or fc64 f32c64))\n                  (= (tzc i64) (l.add tz cboth))\n                  (= (rri i64) (l.zext rr))\n                  (= (tzi i64) (l.add tzc rri))\n                  (= (fi i64) (l.cvt.i64.f64 fm))\n                  (= (sel i64) (l.select ovf fi tzi))\n                  (switch sel ((i 0) (b0 sel)) ((i 1) (b1 sel)) (default (bdef sel))))\n                (block b0 ((v0 i64))\n                  (= (b0v i64) (l.add v0 (i 10)))\n                  (ret b0v))\n                (block b1 ((v1 i64))\n                  (= (b1v i64) (l.sub v1 (i 1)))\n                  (ret b1v))\n                (block bdef ((vd i64))\n                  (ret vd)))\n              (func fp10_mix ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val)) -> (val f64)\n                (attrs (effects) (caps))\n                (block entry ((a0 f64) (a1 f64) (a2 f64) (a3 f64) (a4 f64) (a5 f64) (a6 f64) (a7 f64) (a8 f64) (a9 f64) (unused val))\n                  (= (s89 f64) (l.fadd a8 a9))\n                  (= (s f64) (l.fadd a0 s89))\n                  (= (cinf val) (h.const (f inf)))\n                  (ret cinf s)))\n              (func simd_mem ((p ptr) (n i64)) -> (i64)\n                (attrs (effects read write alloc move hp sync) (caps))\n                (block entry ((p ptr) (n i64))\n                  (l.storex (type i64) p n (i 8) (i 0) (i 42))\n                  (= (lv i64) (l.loadx (type i64) p n (i 8) (i 0)))\n                  (= (c1 i32) (l.trunc (i 1)))\n                  (= (c2 i32) (l.trunc (i 2)))\n                  (= ((old32 i32) (ok b1)) (l.cas (type i32) p (i 0) c1 c2) (ord sc))\n                  (= (cnil val) (h.const nil))\n                  (= (dynp ptr) (l.alloc.fill (i 24) (i 6152) cnil))\n                  (= (dynt val) (l.tag dynp (i 1)))\n                  (= (va (vec f64 2)) (v.broadcast (type (vec f64 2)) (f 1.5)))\n                  (= (vb (vec f64 2)) (v.load (type (vec f64 2)) dynp (i 0)))\n                  (= (vc (vec f64 2)) (v.fma va vb va))\n                  (v.store (type (vec f64 2)) dynp (i 0) vc)\n                  (= (rsum f64) (v.reduce vc))\n                  (= (c7 i32) (l.trunc (i 7)))\n                  (= (vi (vec i32 4)) (v.broadcast (type (vec i32 4)) c7))\n                  (= (vj (vec i32 4)) (v.add vi vi))\n                  (= (vceq (vec i32 4)) (v.cmpeq vj vi))\n                  (= (vcgt (vec i32 4)) (v.cmpgt vj vi))\n                  (= (msk i64) (v.movemask vceq))\n                  (= (mskg i64) (v.movemask vcgt))\n                  (= (vb32 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 32)))\n                  (= (vb0 (vec i8 16)) (v.broadcast (type (vec i8 16)) (i 0)))\n                  (= (vbg (vec i8 16)) (v.cmpgt vb32 vb0))\n                  (= (mskb i64) (v.movemask vbg))\n                  (= (ri i64) (l.cvt.i64.f64 rsum))\n                  (= (s0 i64) (l.add msk mskg))\n                  (= (s0b i64) (l.add s0 mskb))\n                  (= (s1 i64) (l.add s0b ri))\n                  (= (s2 i64) (l.add lv s1))\n                  (ret s2)))\n              (func arena_catch_mv ((x val) (n i64)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps dyn))\n                (block entry ((x val) (n i64))\n                  (= cnil (h.const nil))\n                  (= ct (h.const t))\n".

%% Alien-S AIR-L test module source (part b) consumed by `xa-be-x64-selftest`.
xa_be_x64_selftest_air_src_b() ->
    "                  (= csym (h.const (sym foo)))\n                  (= cstr (h.const \"hi\"))\n                  (= cs (h.const (data d_str)))\n                  (= cb (h.const (data d_big)))\n                  (= cf (h.const (data d_f64)))\n                  (= cp (h.const (data d_pair)))\n                  (= clo0 (h.clo.new (sym helper)))\n                  (= ((r0 val) (r1 val)) (call helper cnil ct csym cstr cs cb cf))\n                  (h.arena.enter)\n                  (= (p ptr) (l.alloc (i 24) (i 6152)))\n                  (l.store (type val) p (i 8) r0)\n                  (l.store (type val) p (i 16) r1)\n                  (= (av val) (l.tag p (i 1)))\n                  (= ((e0 val) (e1 val)) (h.arena.exit av cp))\n                  (= (vv val) (call.rt (sym rt_b_vec) e0 e1))\n                  (h.catch.enter (blk hblk))\n                  (= (cv val) (call.clo clo0 e0 vv cnil ct csym cstr cs))\n                  (h.catch.exit)\n                  (ret cv))\n                (block hblk ((hv0 val) (unused1 val) (unused2 val)) (attrs handler)\n                  (ret hv0)))\n              (func tc_catch ((c val) (a0 val) (a1 val)) -> (val)\n                (attrs (effects read write alloc move hp trap div sync noreturn) (caps dyn))\n                (block entry ((c val) (a0 val) (a1 val))\n                  (= (x0 i64) (l.tc.load (type i64) (sym extra-argc)))\n                  (l.tc.store (sym mv-roots) (i 1) a0)\n                  (l.tc.store (type i64) (sym mv-count) x0)\n                  (h.catch.enter (blk hblk))\n                  (h.catch-ret a0 a1))\n                (block hblk ((hv0 val) (hv1 val)) (attrs handler)\n                  (tailcall.clo c hv0 hv1 c c c c c)))\n              (func tail_fp_target ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (= (s f64) (l.fadd a b))\n                  (ret s)))\n              (func tail_fp_swap ((a f64) (b f64)) -> (f64)\n                (attrs (effects) (caps))\n                (block entry ((a f64) (b f64))\n                  (tailcall tail_fp_target b a)))\n              (func tail_leaf ((x i64) (y i64)) -> (i64)\n                (attrs (effects) (caps))\n                (block entry ((x i64) (y i64))\n                  (= (c b1) (l.lt x y))\n                  (br c tblk fblk))\n                (block tblk ()\n                  (ret x))\n                (block fblk ()\n                  (ret y)))\n              (func self_gc ((x val)) -> (val)\n                (attrs (effects read write alloc move hp trap div) (caps))\n                (block entry ((x val))\n                  (= (me val) (call.rt (sym rt_b_self)))\n                  (l.store.wb (type val) x (i 7) me)\n                  (ret x)))\n              (func m3_features ((x val) (y i64) (fx f64) (fy f64)) -> (val)\n                (attrs (effects read write alloc move hp) (caps) (prof-fid 42))\n                (block entry ((x val) (y i64) (fx f64) (fy f64))\n                  (= (p1 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-total 48))\n                  (l.store (type val) p1 (i 8) x)\n                  (l.store (type val) p1 (i 16) x)\n                  (= (t1 val) (l.tag p1 (i 1)))\n                  (= (p2 ptr) (l.alloc (i 24) (i 6152)) (attr alloc-batch-member t))\n                  (l.store (type val) p2 (i 8) t1)\n                  (l.store (type val) p2 (i 16) t1)\n                  (= (t2 val) (l.tag p2 (i 1)))\n                  (= (clo1 val) (h.clo.new (sym tail_leaf) t1 t2))\n                  (= (w1 i64) (l.shl y (i 3)))\n                  (= (v1 val) (l.fix.word w1) (attr tag0 t))\n                  (= ((s i64) (ovf b1)) (l.add.ovf y (i 1)))\n                  (br ovf (bovf s) (bfcmp s)))\n                (block bovf ((sv i64))\n                  (= (fv val) (l.fix.word sv))\n                  (ret fv))\n                (block bfcmp ((sv2 i64))\n                  (= (fc2 b1) (l.fcmp (sym oeq) fx fy))\n                  (br fc2 (bsw x) (bdef x)))\n                (block bsw ((k val))\n                  (switch k\n                    ((i 10) (barm0 k))\n                    ((i 11) (barm1 k))\n                    ((i 12) (barm0 k))\n                    ((i 13) (barm1 k))\n                    ((i 14) (barm0 k))\n                    (default (bdef k))))\n                (block barm0 ((a0 val))\n                  (ret a0))\n                (block barm1 ((a1 val))\n                  (ret a1))\n                (block bdef ((ad val))\n                  (ret ad))))".

%% Concatenated AIR-L test source used by `xa-be-x64-selftest`.
xa_be_x64_selftest_air_src() ->
    (xa_be_x64_selftest_air_src_a() ++ xa_be_x64_selftest_air_src_b()).

%% Compile a standalone privileged AIR-L module with `main () -> (i64)` to a Linux x86-64 ELF64 executable
%% whose `_start` calls `xfn_main` and exits with its return code (for multi-target regression tests).
% !caps: (!io !fs-rw)
xa_be_x64_air_elf_cli() ->
    Args = xa_obj_cli_after_dd(sys_argv()),
    InPath = al_nth(0, Args),
    OutPath = al_nth(1, Args),
    Pr = xa_air_parse_str(read_file(InPath)),
    M = case al_truthy(al_car(Pr)) of
        true -> al_cdr(Pr);
        false -> error(("x64 AIR-L parse failed: " ++ al_str(al_cdr(Pr))))
    end,
    Res = xa_be_x64_compile_mod_opts(M, #{}, xa_cmod_new(), nil, true),
    Irs = case al_truthy(xa_air_err_p(Res)) of
        true -> error(al_str(al_cdr(Res)));
        false -> al_nth(1, Res)
    end,
    FnIr = xa_obj_flatten_irs_rev(Irs, nil),
    CmodOut = al_nth(2, Res),
    StartIr = [
        [0, "_start"],
        [4, 0, 158],
        [4, 7, 4097],
        [15, 6, "tc_stub"],
        [53],
        [9, "xfn_main"],
        [1, 7, 0],
        [4, 0, 231],
        [53]
    ],
    Sst = xa_stream_add_ir(xa_append_fast(StartIr, FnIr), 4194304, xa_stream_new(xa_elf_code_off(), nil)),
    Udata = xa_append_fast(lists:reverse(xa_cmod_xcmdata(CmodOut)), [[50], [0, "tc_stub"], [49, 4096]]),
    Elf = xa_stream_finish_elf_opts(Sst, nil, Udata, 0, nil),
    xa_obj_write_file(OutPath, xa_chunks_to_bytes(al_cdr(Elf))),
    0.

%% Lower a standalone verified AIR-L module to `(xa-air-mir-dump-v2 "air" nil <air-l> <mir-fns>)`
%% for standalone `alien-ir-verify --air-file` regression checks.
% !caps: (!io !fs-rw)
xa_be_x64_airl_mir_dump_cli() ->
    Args = xa_obj_cli_after_dd(sys_argv()),
    InPath = al_nth(0, Args),
    OutPath = al_nth(1, Args),
    Pr = xa_air_parse_str(read_file(InPath)),
    M = case al_truthy(al_car(Pr)) of
        true -> al_cdr(Pr);
        false -> error(("x64 AIR-L parse failed: " ++ al_str(al_cdr(Pr))))
    end,
    Vr = xa_air_verify_mod_opts(M, true),
    _ = case al_truthy(al_car(Vr)) of
        true -> true;
        false -> error(xa_air_drv_join_errs(al_nth(1, Vr), ""))
    end,
    Funcs = xa_air_mod_funcs(M),
    Dm = xa_air_build_data_map_loop(xa_air_mod_data(M), #{}),
    Sl = xa_air_print_mod(M),
    Smir = xa_dump_air_mir_fns_loop(Funcs, #{}, Dm, xa_cmod_new(), nil, nil, ["(\n"]),
    xa_dump_air_a64_write(
        OutPath,
        [xa_cat3("(", xa_be_x64_mir_dump_root(), " \"air\"\nnil\n"), Sl, "\n", Smir, ")\n"]
    ),
    0.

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

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

