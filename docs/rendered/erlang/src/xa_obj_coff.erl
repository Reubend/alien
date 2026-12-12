% [Alien pure view (erlang) | 156 fns, 0 structs | 2 effectful]
-module(alien_mod).
-export([xa_obj_coff_payload_len/1, xa_obj_coff_patch_u32/3, xa_obj_coff_patch_u64/3, xa_obj_coff_push_list_patched/4, xa_obj_coff_push_str_patched/5, xa_obj_coff_push_payload_patched/3, xa_obj_coff_push_name8/2, xa_obj_coff_intern_str/3, xa_obj_coff_push_sym/9, xa_obj_coff_push_aux_sec/4, xa_obj_coff_push_reloc/4, xa_obj_coff_push_fhdr/4, xa_obj_coff_push_shdr/7, xa_obj_coff_has_post_fp_rsp_p/2, xa_obj_coff_pick_fpreg_loop/1, xa_obj_coff_pick_fpreg/1, xa_obj_coff_encode_uop/3, xa_obj_coff_encode_uops_loop/3, xa_obj_coff_push_u16_list/2, xa_obj_coff_uop_offs_ok_p/2, xa_obj_coff_check_unwind/3, xa_obj_coff_build_unwind_loop/6, xa_obj_coff_sec_num/1, xa_obj_coff_sec_sym_idx/1, xa_obj_coff_global_set/2, xa_obj_coff_index_locals/2, xa_obj_coff_filter_locals/3, xa_obj_coff_emit_def_syms/6, xa_obj_coff_emit_ext_syms/6, xa_obj_coff_proc_trelocs/6, xa_obj_coff_proc_drelocs/6, xa_obj_coff_push_relocs_loop/2, xa_obj_coff_push_reloc_tbl/3, xa_obj_coff_reloc_tbl_sz/1, xa_obj_coff_emit/1, xa_obj_coff_qs_routines_ir/0, xa_obj_coff_init_program_ir_qs/3, xa_obj_coff_dw_rels_check/2, xa_obj_coff_emit_dbg/3, xa_be_leaf_has_f64_p/1, xa_be_leaf_count_regs/3, xa_be_leaf_op_var_p/1, xa_be_leaf_op_immi_p/2, xa_be_leaf_op_ty_p/2, xa_be_leaf_ub_resolve/3, xa_be_leaf_ub_op_ok_p/1, xa_be_leaf_ub_chk_ssa/6, xa_be_leaf_ub_chk_insts/4, xa_be_leaf_ub_seed/5, xa_be_leaf_ub_var_imm/2, xa_be_leaf_ub_scan_inst/3, xa_be_leaf_ub_scan_insts/5, xa_be_leaf_ub_scan_blks/7, xa_be_leaf_ub_allocs_ok_p/2, xa_be_leaf_ub_edges/8, xa_be_leaf_ub_bparams/5, xa_be_leaf_ub_bparam_collect/4, xa_be_leaf_ub_rw_op/4, xa_be_leaf_ub_rw_ops/4, xa_be_leaf_ub_rw_eargs/6, xa_be_leaf_ub_rw_bref/5, xa_be_leaf_ub_rw_term/6, xa_be_leaf_ub_rw_params/3, xa_be_leaf_ub_rw_insts/9, xa_be_leaf_ub_rw_blks/15, xa_be_leaf_ub_params_match_p/2, xa_be_leaf_ub_params_ffi_ok_p/2, xa_be_leaf_ub_add_vtype/2, xa_be_leaf_ub_param_kinds/2, xa_be_leaf_ub_param_tys/2, xa_be_leaf_ub_vt_insts/4, xa_be_leaf_ub_build_vt/7, xa_be_leaf_ub_op_kind/2, xa_be_leaf_ub_op_ty_str/2, xa_be_leaf_ub_all_raw_int_p/4, xa_be_leaf_ub_eargs_ok_p/5, xa_be_leaf_ub_edge_ok_p/6, xa_be_leaf_ub_v_inst_p/3, xa_be_leaf_ub_v_insts/6, xa_be_leaf_ub_verify_blks/14, xa_be_leaf_ub_verify_fn/4, xa_be_leaf_ub_rets_f64_p/5, xa_be_leaf_unbox_air/3, xa_be_x64_leaf_ra_tgt_sysv/0, xa_be_x64_leaf_ra_tgt_win64/0, xa_be_x64_leaf_sig_ok_td_p/5, xa_be_x64_leaf_fix_regs_td/4, xa_be_x64_leaf_cnt_i64/2, xa_be_x64_leaf_chk_loop_td/6, xa_be_x64_leaf_chk_args_td/3, xa_be_x64_leaf_tag_args_td/6, xa_be_x64_leaf_emit_tramp_td/7, xa_be_x64_leaf_pure_def_p/2, xa_be_x64_leaf_r11_dead_wl/4, xa_be_x64_leaf_r11_dead_p/4, xa_be_x64_leaf_compile_clone_opts/8, xa_be_x64_leaf_compile_clone/7, xa_be_a64_leaf_ra_tgt/0, xa_be_a64_leaf_compile_clone_opts/6, xa_be_a64_leaf_compile_clone/5, xa_be_leaf_ut_peel/7, xa_be_leaf_ut_reach/5, xa_be_leaf_ut_cfg_ok_p/3, xa_be_leaf_untag_air/3, xa_be_x64_leaf_untag_clone_try/4, xa_be_a64_leaf_untag_clone_try/3]).

%% Return byte length of a raw section payload (list of byte ints or binary string).
xa_obj_coff_payload_len(Payload) ->
    case is_list(Payload) of
        true -> al_len(Payload);
        false -> xa_list_len(Payload)
    end.

%% Record a little-endian 32-bit inline relocation patch into byte patch-map m at offset off.
xa_obj_coff_patch_u32(M, Off, Val) ->
    U = case (Val < 0) of
        true -> (Val + 4294967296);
        false -> Val
    end,
    M0 = al_put(M, Off, (U band 255)),
    M1 = al_put(M0, al_wrap((Off + 1)), ((U bsr 8) band 255)),
    M2 = al_put(M1, al_wrap((Off + 2)), ((U bsr 16) band 255)),
    al_put(M2, al_wrap((Off + 3)), ((U bsr 24) band 255)).

%% Record a little-endian 64-bit inline relocation patch into byte patch-map m at offset off.
xa_obj_coff_patch_u64(M, Off, Val) ->
    U = case (Val < 0) of
        true -> (Val + 18446744073709551616);
        false -> Val
    end,
    Lo = al_mod(U, 4294967296),
    Hi = al_mod(al_div((U - Lo), 4294967296), 4294967296),
    M1 = xa_obj_coff_patch_u32(M, Off, Lo),
    xa_obj_coff_patch_u32(M1, al_wrap((Off + 4)), Hi).

%% Stream list-of-ints payload onto reversed byte accumulator, applying inline patches from patch-m.
xa_obj_coff_push_list_patched(Xs, I, PatchM, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            B = case maps:is_key(I, PatchM) of
                true -> maps:get(I, PatchM, nil);
                false -> (al_car(Xs) band 255)
            end,
            xa_obj_coff_push_list_patched(al_cdr(Xs), al_wrap((I + 1)), PatchM, al_cons(B, Acc))
    end.

%% Stream binary string payload onto reversed byte accumulator, applying inline patches from patch-m.
xa_obj_coff_push_str_patched(S, I, N, PatchM, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            B = case maps:is_key(I, PatchM) of
                true -> maps:get(I, PatchM, nil);
                false -> al_at(S, I)
            end,
            xa_obj_coff_push_str_patched(S, al_wrap((I + 1)), N, PatchM, al_cons(B, Acc))
    end.

%% Stream section payload (list or string) onto reversed byte accumulator with inline reloc patches applied.
xa_obj_coff_push_payload_patched(Payload, PatchM, Acc) ->
    case is_list(Payload) of
        true -> xa_obj_coff_push_str_patched(Payload, 0, al_len(Payload), PatchM, Acc);
        false -> xa_obj_coff_push_list_patched(Payload, 0, PatchM, Acc)
    end.

%% Push an 8-byte NUL-padded ASCII section or short symbol name onto reversed byte accumulator.
xa_obj_coff_push_name8(S, Acc) ->
    N = al_len(S),
    K = case (N > 8) of
        true -> 8;
        false -> N
    end,
    A1 = xa_obj_elf_push_str_loop(S, 0, K, Acc),
    xa_obj_elf_push_zeros(al_wrap((8 - K)), A1).

%% Intern symbol name into COFF string table if len > 8, returning (inline-p off str-rev str-off).
xa_obj_coff_intern_str(Name, StrRev, StrOff) ->
    case (al_len(Name) =< 8) of
        true -> [true, 0, StrRev, StrOff];
        false ->
            N = al_len(Name),
            S1 = al_cons(0, xa_obj_elf_push_str_loop(Name, 0, N, StrRev)),
            [nil, StrOff, S1, al_wrap((StrOff + al_wrap((N + 1))))]
    end.

%% Push one 18-byte COFF symbol table entry onto reversed byte accumulator.
xa_obj_coff_push_sym(Name, Val, SecNum, SymType, Sclass, Naux, StrRev, StrOff, Acc) ->
    _Nchk = case al_truthy(xa_obj_sym_name_valid_p(Name)) of
        true -> true;
        false -> error("xa-obj-coff-emit: symbol name must be non-empty and contain no NUL bytes")
    end,
    Ir = xa_obj_coff_intern_str(Name, StrRev, StrOff),
    InlineP = al_nth(0, Ir),
    Soff = al_nth(1, Ir),
    NstrRev = al_nth(2, Ir),
    NstrOff = al_nth(3, Ir),
    A1 = case al_truthy(InlineP) of
        true -> xa_obj_coff_push_name8(Name, Acc);
        false -> xa_obj_elf_push_u32(Soff, xa_obj_elf_push_u32(0, Acc))
    end,
    A2 = xa_obj_elf_push_u32(Val, A1),
    A3 = xa_obj_elf_push_u16((SecNum band 65535), A2),
    A4 = xa_obj_elf_push_u16(SymType, A3),
    A5 = [(Naux band 255) | al_cons((Sclass band 255), A4)],
    [A5, NstrRev, NstrOff].

%% Push one 18-byte COFF Auxiliary Section Definition record (IMAGE_AUX_SYMBOL_SECTION).
xa_obj_coff_push_aux_sec(SecLen, Nrelocs, SecNum, Acc) ->
    Nr16 = case (Nrelocs >= 65535) of
        true -> 65535;
        false -> Nrelocs
    end,
    _Th1 = Acc,
    _Th2 = xa_obj_elf_push_u32(SecLen, _Th1),
    _Th3 = xa_obj_elf_push_u16(Nr16, _Th2),
    _Th4 = xa_obj_elf_push_u16(0, _Th3),
    _Th5 = xa_obj_elf_push_u32(0, _Th4),
    _Th6 = xa_obj_elf_push_u16(SecNum, _Th5),
    xa_obj_elf_push_zeros(4, _Th6).

%% Push one 10-byte COFF relocation entry (VirtualAddress:u32, SymbolTableIndex:u32, Type:u16).
xa_obj_coff_push_reloc(Vaddr, SymIdx, Rtype, Acc) ->
    xa_obj_elf_push_u16(Rtype, xa_obj_elf_push_u32(SymIdx, xa_obj_elf_push_u32(Vaddr, Acc))).

%% Push a 20-byte COFF File Header (IMAGE_FILE_MACHINE_AMD64 = 0x8664, TimeDateStamp = 0).
xa_obj_coff_push_fhdr(Nsec, SymOff, Nsyms, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_elf_push_u16(34404, _Th1),
    _Th3 = xa_obj_elf_push_u16(Nsec, _Th2),
    _Th4 = xa_obj_elf_push_u32(0, _Th3),
    _Th5 = xa_obj_elf_push_u32(SymOff, _Th4),
    _Th6 = xa_obj_elf_push_u32(Nsyms, _Th5),
    _Th7 = xa_obj_elf_push_u16(0, _Th6),
    xa_obj_elf_push_u16(0, _Th7).

%% Push a 40-byte COFF Section Header, setting IMAGE_SCN_LNK_NRELOC_OVFL when nrelocs >= 65535.
xa_obj_coff_push_shdr(Name, RawSz, RawPtr, RelPtr, Nrelocs, Chars, Acc) ->
    OvflP = (Nrelocs >= 65535),
    Nr16 = case al_truthy(OvflP) of
        true -> 65535;
        false -> Nrelocs
    end,
    Ch = case al_truthy(OvflP) of
        true -> (Chars + 16777216);
        false -> Chars
    end,
    _Th1 = Acc,
    _Th2 = xa_obj_coff_push_name8(Name, _Th1),
    _Th3 = xa_obj_elf_push_u32(0, _Th2),
    _Th4 = xa_obj_elf_push_u32(0, _Th3),
    _Th5 = xa_obj_elf_push_u32(RawSz, _Th4),
    _Th6 = xa_obj_elf_push_u32(RawPtr, _Th5),
    _Th7 = xa_obj_elf_push_u32(RelPtr, _Th6),
    _Th8 = xa_obj_elf_push_u32(0, _Th7),
    _Th9 = xa_obj_elf_push_u16(Nr16, _Th8),
    _Th10 = xa_obj_elf_push_u16(0, _Th9),
    xa_obj_elf_push_u32(Ch, _Th10).

%% Return true if ops-asc has any push-nonvol or alloc after a set-fpreg (making FrameRegister unsafe).
xa_obj_coff_has_post_fp_rsp_p(Ops, SeenFp) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> nil;
        false ->
            Kind = al_nth(0, al_car(Ops)),
            case (Kind =:= 'set-fpreg') of
                true -> xa_obj_coff_has_post_fp_rsp_p(al_cdr(Ops), true);
                false -> case (al_truthy(SeenFp) andalso ((Kind =:= 'push-nonvol') orelse (Kind =:= alloc))) of
                    true -> true;
                    false -> xa_obj_coff_has_post_fp_rsp_p(al_cdr(Ops), SeenFp)
                end
            end
    end.

%% Extract (frame-reg . frame-off) from ops-asc if set-fpreg is unambiguous, else (0 . 0).
xa_obj_coff_pick_fpreg_loop(Ops) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> al_cons(0, 0);
        false ->
            Op = al_car(Ops),
            case (al_nth(0, Op) =:= 'set-fpreg') of
                true -> al_cons(al_nth(2, Op), al_nth(3, Op));
                false -> xa_obj_coff_pick_fpreg_loop(al_cdr(Ops))
            end
    end.

%% Determine (frame-reg . frame-off) for a function's UNWIND_INFO header.
xa_obj_coff_pick_fpreg(OpsAsc) ->
    case al_truthy(xa_obj_coff_has_post_fp_rsp_p(OpsAsc, nil)) of
        true -> al_cons(0, 0);
        false -> xa_obj_coff_pick_fpreg_loop(OpsAsc)
    end.

%% Encode one prologue op into reversed 16-bit UNWIND_CODE slot list (in execution-order slots, to be reversed).
xa_obj_coff_encode_uop(Op, UseFpP, SlotsRev) ->
    Kind = al_nth(0, Op),
    Off = (al_nth(1, Op) band 255),
    case (Kind =:= 'push-nonvol') of
        true -> Reg = (al_nth(2, Op) band 15),
        al_cons((Off bor al_wrap(((0 bor al_wrap((Reg bsl 4))) bsl 8))), SlotsRev);
        false -> case (Kind =:= 'set-fpreg') of
            true -> case al_truthy(UseFpP) of
                true -> al_cons((Off bor al_wrap((3 bsl 8))), SlotsRev);
                false -> SlotsRev
            end;
            false -> case (Kind =:= alloc) of
                true -> Sz = al_nth(2, Op),
                case (not (is_number(Sz) andalso
                    (not is_float(Sz)) andalso
                    (Sz > 0) andalso
                    (Sz =< 4294967288) andalso
                    ((Sz band 7) =:= 0))) of
                    true -> error(("xa-obj-coff-emit: invalid Win64 unwind alloc size: " ++ al_str(Sz)));
                    false -> case ((Sz >= 8) andalso (Sz =< 128)) of
                        true -> Info = al_wrap(((Sz bsr 3) - 1)),
                        al_cons((Off bor al_wrap(((2 bor al_wrap((Info bsl 4))) bsl 8))), SlotsRev);
                        false -> case (Sz =< 524280) of
                            true -> S0 = (Off bor al_wrap((1 bsl 8))),
                            S1 = (Sz bsr 3),
                            [S1 | al_cons(S0, SlotsRev)];
                            false -> S0_1 = (Off bor al_wrap(((1 bor al_wrap((1 bsl 4))) bsl 8))),
                            S1_1 = (Sz band 65535),
                            S2 = ((Sz bsr 16) band 65535),
                            [S2 | [S1_1 | al_cons(S0_1, SlotsRev)]]
                        end
                    end
                end;
                false -> case (Kind =:= 'save-xmm128') of
                    true -> Xmm = (al_nth(2, Op) band 15),
                    Disp = al_nth(3, Op),
                    case (not (is_number(Disp) andalso
                        (not is_float(Disp)) andalso
                        (Disp >= 0) andalso
                        (Disp =< 4294967280) andalso
                        ((Disp band 15) =:= 0))) of
                        true -> error(("xa-obj-coff-emit: invalid Win64 unwind save-xmm128 offset: " ++ al_str(Disp)));
                        false ->
                            Scaled = (Disp bsr 4),
                            case (Scaled =< 65535) of
                                true ->
                                    S0_2 = (Off bor al_wrap(((8 bor al_wrap((Xmm bsl 4))) bsl 8))),
                                    [Scaled | al_cons(S0_2, SlotsRev)];
                                false ->
                                    S0_3 = (Off bor al_wrap(((9 bor al_wrap((Xmm bsl 4))) bsl 8))),
                                    S1_2 = (Disp band 65535),
                                    S2_1 = ((Disp bsr 16) band 65535),
                                    [S2_1 | [S1_2 | al_cons(S0_3, SlotsRev)]]
                            end
                    end;
                    false -> SlotsRev
                end
            end
        end
    end.

%% Encode descending-offset prologue ops into forward list of 16-bit UNWIND_CODE slots.
xa_obj_coff_encode_uops_loop(OpsDesc, UseFpP, SlotsRev) ->
    case (OpsDesc =:= nil orelse OpsDesc =:= []) of
        true -> lists:reverse(SlotsRev);
        false ->
            xa_obj_coff_encode_uops_loop(
                al_cdr(OpsDesc),
                UseFpP,
                xa_obj_coff_encode_uop(al_car(OpsDesc), UseFpP, SlotsRev)
            )
    end.

%% Push a list of 16-bit UNWIND_CODE slots onto reversed byte accumulator.
xa_obj_coff_push_u16_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_coff_push_u16_list(al_cdr(Xs), xa_obj_elf_push_u16(al_car(Xs), Acc))
    end.

%% True when every prologue op of `ops` sits at an offset inside the prolog `[0, pro-sz]` (an UNWIND_CODE offset byte).
xa_obj_coff_uop_offs_ok_p(Ops, ProSz) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false -> case al_truthy(begin
            O = al_nth(1, al_car(Ops)),
            (is_number(O) andalso (O >= 0) andalso (O =< ProSz))
        end) of
            true -> xa_obj_coff_uop_offs_ok_p(al_cdr(Ops), ProSz);
            false -> nil
        end
    end.

%% Fail closed unless the Win64 unwind entries describe ascending, disjoint, non-empty `.text` ranges whose prolog
%% (size, op offsets and UNWIND_CODE count) fits the one-byte UNWIND_INFO fields; returns t. A corrupt entry would
%% otherwise make the OS unwinder misread every frame of that function.
xa_obj_coff_check_unwind(Entries, PrevEnd, TextSz) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> true;
        false ->
            E = al_car(Entries),
            St = al_nth(1, E),
            En = al_nth(2, E),
            Pro = al_nth(3, E),
            Ops = al_nth(4, E),
            Nm = al_str(al_nth(0, E)),
            case (not (is_number(St) andalso
                is_number(En) andalso
                (St >= PrevEnd) andalso
                (St < En) andalso
                (En =< TextSz))) of
                true -> error(("xa-obj-coff-emit: Win64 unwind range out of order or out of .text bounds: " ++ Nm));
                false -> case (not (is_number(Pro) andalso
                    (Pro >= 0) andalso
                    (Pro =< 255) andalso
                    (Pro =< al_wrap((En - St))) andalso
                    al_truthy(xa_obj_coff_uop_offs_ok_p(Ops, Pro)))) of
                    true -> error(("xa-obj-coff-emit: Win64 unwind prolog exceeds UNWIND_INFO limits: " ++ Nm));
                    false -> case (xa_list_len(xa_obj_coff_encode_uops_loop(lists:reverse(Ops), true, nil)) > 255) of
                        true -> error(("xa-obj-coff-emit: Win64 unwind code count exceeds 255: " ++ Nm));
                        false -> xa_obj_coff_check_unwind(al_cdr(Entries), En, TextSz)
                    end
                end
            end
    end.

%% Build .xdata bytes, .pdata bytes, and .pdata relocations from Win64 unwind entries.
%% Section symbol indices: .text = 0, .xdata = 8.
xa_obj_coff_build_unwind_loop(Entries, Xrev, Xoff, Prev, Poff, PrelRev) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> [lists:reverse(Xrev), Xoff, lists:reverse(Prev), Poff, lists:reverse(PrelRev)];
        false ->
            Ent = al_car(Entries),
            FnStart = al_nth(1, Ent),
            FnEnd = al_nth(2, Ent),
            ProSz = al_nth(3, Ent),
            OpsAsc = al_nth(4, Ent),
            FpPr = xa_obj_coff_pick_fpreg(OpsAsc),
            Freg = al_car(FpPr),
            Foff = al_cdr(FpPr),
            UseFpP = (not (Freg =:= 0)),
            Slots = xa_obj_coff_encode_uops_loop(lists:reverse(OpsAsc), UseFpP, nil),
            Ncodes = xa_list_len(Slots),
            OddP = ((Ncodes band 1) =:= 1),
            UinfoSz = al_wrap((4 + al_wrap((case al_truthy(OddP) of
    true -> al_wrap((Ncodes + 1));
    false -> Ncodes
end * 2)))),
            X1 = begin
                _Th1 = Xrev,
                _Th2 = al_cons(1, _Th1),
                _Th3 = al_cons((ProSz band 255), _Th2),
                _Th4 = al_cons((Ncodes band 255), _Th3),
                _Th5 = al_cons(((Freg band 15) bor al_wrap(((Foff band 15) bsl 4))), _Th4),
                xa_obj_coff_push_u16_list(Slots, _Th5)
            end,
            X2 = case al_truthy(OddP) of
                true -> xa_obj_elf_push_u16(0, X1);
                false -> X1
            end,
            P1 = begin
                _Th1_1 = Prev,
                _Th2_1 = xa_obj_elf_push_u32(FnStart, _Th1_1),
                _Th3_1 = xa_obj_elf_push_u32(FnEnd, _Th2_1),
                xa_obj_elf_push_u32(Xoff, _Th3_1)
            end,
            _Th1_2 = PrelRev,
            _Th2_2 = al_cons([Poff, 0, 3], _Th1_2),
            _Th3_2 = al_cons([al_wrap((Poff + 4)), 0, 3], _Th2_2),
            _Th4_1 = al_cons([al_wrap((Poff + 8)), 8, 3], _Th3_2),
            xa_obj_coff_build_unwind_loop(
                al_cdr(Entries),
                X2,
                al_wrap((Xoff + UinfoSz)),
                P1,
                al_wrap((Poff + 12)),
                _Th4_1
            )
    end.

%% Map logical section symbol (text/data/bss) to COFF section number (1=.text, 3=.data, 4=.bss).
xa_obj_coff_sec_num(Sec) ->
    case ((Sec =:= text) orelse (Sec =:= "text")) of
        true -> 1;
        false -> case ((Sec =:= data) orelse (Sec =:= "data")) of
            true -> 3;
            false -> case ((Sec =:= bss) orelse (Sec =:= "bss")) of
                true -> 4;
                false -> 1
            end
        end
    end.

%% Map logical section symbol (text/data/bss) to its COFF section symbol table index (0, 4, 6).
xa_obj_coff_sec_sym_idx(Sec) ->
    case ((Sec =:= text) orelse (Sec =:= "text")) of
        true -> 0;
        false -> case ((Sec =:= data) orelse (Sec =:= "data")) of
            true -> 4;
            false -> case ((Sec =:= bss) orelse (Sec =:= "bss")) of
                true -> 6;
                false -> error(("xa-obj-coff-emit: unknown section kind: " ++ al_str(Sec)))
            end
        end
    end.

%% Build a map of symbol-name -> t from global symbol definition records.
xa_obj_coff_global_set(Gdefs, M) ->
    case (Gdefs =:= nil orelse Gdefs =:= []) of
        true -> M;
        false -> xa_obj_coff_global_set(al_cdr(Gdefs), al_put(M, xa_obj_sym_name(al_car(Gdefs)), true))
    end.

%% Index local symbol definitions (name -> (sec-sym-idx . offset)) for resolving internal relocations.
xa_obj_coff_index_locals(Locals, M) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> M;
        false ->
            S = al_car(Locals),
            Nm = xa_obj_sym_name(S),
            Sidx = xa_obj_coff_sec_sym_idx(xa_obj_sym_sec(S)),
            Off = xa_obj_sym_off(S),
            xa_obj_coff_index_locals(al_cdr(Locals), al_put(M, Nm, al_cons(Sidx, Off)))
    end.

%% Filter local non-dot symbols that are not already in gset.
xa_obj_coff_filter_locals(Locals, Gset, Acc) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Locals),
            Nm = xa_obj_sym_name(S),
            case (al_truthy(xa_obj_dot_lbl_p(Nm)) orelse maps:is_key(Nm, Gset)) of
                true -> xa_obj_coff_filter_locals(al_cdr(Locals), Gset, Acc);
                false -> xa_obj_coff_filter_locals(al_cdr(Locals), Gset, al_cons(S, Acc))
            end
    end.

%% Emit symbol table entries for a list of defined symbols (locals or globals).
xa_obj_coff_emit_def_syms(Syms, Sclass, Idx, StrRev, StrOff, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> [Idx, StrRev, StrOff, Acc];
        false ->
            S = al_car(Syms),
            Nm = xa_obj_sym_name(S),
            Secn = xa_obj_coff_sec_num(xa_obj_sym_sec(S)),
            Off = xa_obj_sym_off(S),
            Kind = xa_obj_sym_kind(S),
            Sty = case ((Kind =:= func) orelse (Kind =:= "func")) of
                true -> 32;
                false -> 0
            end,
            R = xa_obj_coff_push_sym(Nm, Off, Secn, Sty, Sclass, 0, StrRev, StrOff, Acc),
            xa_obj_coff_emit_def_syms(
                al_cdr(Syms),
                Sclass,
                al_wrap((Idx + 1)),
                al_nth(1, R),
                al_nth(2, R),
                al_nth(0, R)
            )
    end.

%% Emit symbol table entries for external undefined symbols and populate ext-idx-m (name -> sym-idx).
xa_obj_coff_emit_ext_syms(Exts, Idx, ExtM, StrRev, StrOff, Acc) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> [Idx, ExtM, StrRev, StrOff, Acc];
        false ->
            Nm = al_car(Exts),
            case maps:is_key(Nm, ExtM) of
                true -> xa_obj_coff_emit_ext_syms(al_cdr(Exts), Idx, ExtM, StrRev, StrOff, Acc);
                false ->
                    R = xa_obj_coff_push_sym(Nm, 0, 0, 0, 2, 0, StrRev, StrOff, Acc),
                    xa_obj_coff_emit_ext_syms(
                        al_cdr(Exts),
                        al_wrap((Idx + 1)),
                        al_put(ExtM, Nm, Idx),
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(0, R)
                    )
            end
    end.

%% Validate that an inline COFF REL32 addend fits in signed 32-bit range [-2^31, 2^31-1], failing closed on overflow.
% local
xa_obj_coff_chk_rel32(Val, Sname) ->
    case (is_number(Val) andalso
        (not is_float(Val)) andalso
        (Val >= -2147483648) andalso
        (Val =< 2147483647)) of
        true -> Val;
        false -> error(("xa-obj-coff-emit: 32-bit relocation addend out of range for " ++ (al_str(Sname) ++ (": " ++ al_str(Val)))))
    end.

%% Resolve .text relocations into (relocs . patch-map) for inline COFF REL32* patching.
xa_obj_coff_proc_trelocs(Trelocs, TextSz, LocalM, ExtM, PatchM, Acc) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> al_cons(lists:reverse(Acc), PatchM);
        false ->
            R = al_car(Trelocs),
            Off = xa_obj_tr_off(R),
            Skind = xa_obj_tr_skind(R),
            Sname = xa_obj_tr_sname(R),
            Addend = xa_obj_tr_addend(R),
            Nextoff = xa_obj_tr_nextoff(R),
            Delta = case (Nextoff > Off) of
                true -> al_wrap((Nextoff - Off));
                false -> 4
            end,
            Trailing = al_wrap((Delta - 4)),
            case ((Off < 0) orelse ((Off + 4) > TextSz)) of
                true -> error(("xa-obj-coff-emit: .text reloc offset out of bounds: " ++ al_str(Off)));
                false -> case ((Trailing < 0) orelse (Trailing > 5)) of
                    true -> error(("xa-obj-coff-emit: unsupported COFF REL32 trailing byte count: " ++ al_str(Trailing)));
                    false -> Rtype = al_wrap((4 + Trailing)),
                    case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                        true ->
                            Sidx = maps:get(Sname, ExtM, nil),
                            case (Sidx =:= nil orelse Sidx =:= []) of
                                true -> error(("xa-obj-coff-emit: undefined external symbol: " ++ Sname));
                                false ->
                                    A32 = xa_obj_coff_chk_rel32(Addend, Sname),
                                    Pm1 = case (not (A32 =:= 0)) of
                                        true -> xa_obj_coff_patch_u32(PatchM, Off, A32);
                                        false -> PatchM
                                    end,
                                    xa_obj_coff_proc_trelocs(
                                        al_cdr(Trelocs),
                                        TextSz,
                                        LocalM,
                                        ExtM,
                                        Pm1,
                                        al_cons([Off, Sidx, Rtype], Acc)
                                    )
                            end;
                        false ->
                            Hit = maps:get(Sname, LocalM, nil),
                            case (Hit =:= nil orelse Hit =:= []) of
                                true -> error(("xa-obj-coff-emit: undefined local symbol: " ++ Sname));
                                false ->
                                    Sidx_1 = al_car(Hit),
                                    Want = xa_obj_coff_sec_sym_idx(Skind),
                                    case (not (Sidx_1 =:= Want)) of
                                        true -> error(("xa-obj-coff-emit: section mismatch for local symbol: " ++ Sname));
                                        false ->
                                            Inl = xa_obj_coff_chk_rel32((al_cdr(Hit) + Addend), Sname),
                                            Pm1_1 = xa_obj_coff_patch_u32(PatchM, Off, Inl),
                                            xa_obj_coff_proc_trelocs(
                                                al_cdr(Trelocs),
                                                TextSz,
                                                LocalM,
                                                ExtM,
                                                Pm1_1,
                                                al_cons([Off, Sidx_1, Rtype], Acc)
                                            )
                                    end
                            end
                    end
                end
            end
    end.

%% Resolve .data 64-bit relocations into (relocs . patch-map) for inline COFF ADDR64 patching.
xa_obj_coff_proc_drelocs(Drelocs, DataSz, LocalM, ExtM, PatchM, Acc) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> al_cons(lists:reverse(Acc), PatchM);
        false ->
            R = al_car(Drelocs),
            Off = xa_obj_dr_off(R),
            Skind = xa_obj_dr_skind(R),
            Sname = xa_obj_dr_sname(R),
            Addend = xa_obj_dr_addend(R),
            case ((Off < 0) orelse ((Off + 8) > DataSz)) of
                true -> error(("xa-obj-coff-emit: .data reloc offset out of bounds: " ++ al_str(Off)));
                false -> case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                    true -> Sidx = maps:get(Sname, ExtM, nil),
                    case (Sidx =:= nil orelse Sidx =:= []) of
                        true -> error(("xa-obj-coff-emit: undefined external .data symbol: " ++ Sname));
                        false ->
                            Pm1 = xa_obj_coff_patch_u64(PatchM, Off, Addend),
                            xa_obj_coff_proc_drelocs(al_cdr(Drelocs), DataSz, LocalM, ExtM, Pm1, al_cons([Off, Sidx, 1], Acc))
                    end;
                    false -> Hit = maps:get(Sname, LocalM, nil),
                    case (Hit =:= nil orelse Hit =:= []) of
                        true -> error(("xa-obj-coff-emit: undefined local .data symbol: " ++ Sname));
                        false ->
                            Sidx_1 = al_car(Hit),
                            Want = xa_obj_coff_sec_sym_idx(Skind),
                            case (not (Sidx_1 =:= Want)) of
                                true -> error(("xa-obj-coff-emit: section mismatch for local .data symbol: " ++ Sname));
                                false ->
                                    Inl = (al_cdr(Hit) + Addend),
                                    Pm1_1 = xa_obj_coff_patch_u64(PatchM, Off, Inl),
                                    xa_obj_coff_proc_drelocs(
                                        al_cdr(Drelocs),
                                        DataSz,
                                        LocalM,
                                        ExtM,
                                        Pm1_1,
                                        al_cons([Off, Sidx_1, 1], Acc)
                                    )
                            end
                    end
                end
            end
    end.

%% Emit a COFF relocation table (prepending NRELOC_OVFL sentinel when count >= 65535).
xa_obj_coff_push_relocs_loop(Rels, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> Acc;
        false ->
            R = al_car(Rels),
            xa_obj_coff_push_relocs_loop(
                al_cdr(Rels),
                xa_obj_coff_push_reloc(al_nth(0, R), al_nth(1, R), al_nth(2, R), Acc)
            )
    end.

%% Emit a full COFF section relocation table with NRELOC_OVFL support.
xa_obj_coff_push_reloc_tbl(Rels, Nrels, Acc) ->
    A1 = case (Nrels >= 65535) of
        true -> xa_obj_coff_push_reloc(al_wrap((Nrels + 1)), 0, 0, Acc);
        false -> Acc
    end,
    xa_obj_coff_push_relocs_loop(Rels, A1).

%% Return total byte size of a COFF relocation table (including optional NRELOC_OVFL sentinel).
xa_obj_coff_reloc_tbl_sz(Nrels) ->
    case (Nrels =:= 0) of
        true -> 0;
        false ->
            al_wrap((case (Nrels >= 65535) of
    true -> al_wrap((Nrels + 1));
    false -> Nrels
end * 10))
    end.

%% Emit a complete PE/COFF AMD64 .obj byte list from an already-pruned x86-64 ObjBundle and optional DWARF 4 section
%% list `dsecs`. Keeps `.text`, `.rdata`, `.data`, `.bss`, `.xdata`, and `.pdata` section bytes identical whether
%% `dsecs` is nil or not.
% local
xa_obj_coff_emit_with_dsecs(Bundle, Dsecs) ->
    TextPayload = xa_obj_b_text(Bundle),
    TextSz = xa_obj_coff_payload_len(TextPayload),
    DataPayload = xa_obj_b_data(Bundle),
    DataSz = xa_obj_coff_payload_len(DataPayload),
    BssSz = xa_obj_b_bss(Bundle),
    _Schk = case ((not is_number(BssSz)) orelse
        (BssSz < 0) orelse
        (TextSz > 2147483647) orelse
        (DataSz > 2147483647) orelse
        (BssSz > 2147483647)) of
        true -> error("xa-obj-coff-emit: section size out of 32-bit COFF range");
        false -> true
    end,
    TrelocsIn = xa_obj_b_trelocs(Bundle),
    DrelocsIn = xa_obj_b_drelocs(Bundle),
    LocalsIn = xa_obj_b_locals(Bundle),
    GlobalsIn = xa_obj_b_globals(Bundle),
    ExtsIn = xa_obj_b_exts(Bundle),
    UnwIn = case (xa_list_len(Bundle) > 15) of
        true -> al_nth(15, Bundle);
        false -> nil
    end,
    _ = xa_obj_coff_check_unwind(UnwIn, 0, TextSz),
    UnwRes = xa_obj_coff_build_unwind_loop(UnwIn, nil, 0, nil, 0, nil),
    XdataBytes = al_nth(0, UnwRes),
    XdataSz = al_nth(1, UnwRes),
    PdataBytes = al_nth(2, UnwRes),
    PdataSz = al_nth(3, UnwRes),
    Prelocs = al_nth(4, UnwRes),
    NpRels = xa_list_len(Prelocs),
    Ndw = xa_list_len(Dsecs),
    Nsec = al_wrap((6 + Ndw)),
    Gset = xa_obj_coff_global_set(GlobalsIn, #{}),
    LocalM = xa_obj_coff_index_locals(LocalsIn, #{}),
    Flocals = xa_obj_coff_filter_locals(LocalsIn, Gset, nil),
    NtRels = xa_list_len(TrelocsIn),
    NdRels = xa_list_len(DrelocsIn),
    Sr0 = xa_obj_coff_push_sym(".text", 0, 1, 0, 3, 1, nil, 4, nil),
    Sa0 = xa_obj_coff_push_aux_sec(TextSz, NtRels, 1, al_nth(0, Sr0)),
    Sr1 = xa_obj_coff_push_sym(".rdata", 0, 2, 0, 3, 1, al_nth(1, Sr0), al_nth(2, Sr0), Sa0),
    Sa1 = xa_obj_coff_push_aux_sec(0, 0, 2, al_nth(0, Sr1)),
    Sr2 = xa_obj_coff_push_sym(".data", 0, 3, 0, 3, 1, al_nth(1, Sr1), al_nth(2, Sr1), Sa1),
    Sa2 = xa_obj_coff_push_aux_sec(DataSz, NdRels, 3, al_nth(0, Sr2)),
    Sr3 = xa_obj_coff_push_sym(".bss", 0, 4, 0, 3, 1, al_nth(1, Sr2), al_nth(2, Sr2), Sa2),
    Sa3 = xa_obj_coff_push_aux_sec(BssSz, 0, 4, al_nth(0, Sr3)),
    Sr4 = xa_obj_coff_push_sym(".xdata", 0, 5, 0, 3, 1, al_nth(1, Sr3), al_nth(2, Sr3), Sa3),
    Sa4 = xa_obj_coff_push_aux_sec(XdataSz, 0, 5, al_nth(0, Sr4)),
    Sr5 = xa_obj_coff_push_sym(".pdata", 0, 6, 0, 3, 1, al_nth(1, Sr4), al_nth(2, Sr4), Sa4),
    Sa5 = xa_obj_coff_push_aux_sec(PdataSz, NpRels, 6, al_nth(0, Sr5)),
    Sdw = xa_obj_coff_push_dw_syms(Dsecs, 7, al_nth(1, Sr5), al_nth(2, Sr5), Sa5, nil),
    DwShnames = al_nth(3, Sdw),
    Srf = xa_obj_coff_push_sym("@feat.00", 0, -1, 0, 3, 0, al_nth(0, Sdw), al_nth(1, Sdw), al_nth(2, Sdw)),
    Sl = xa_obj_coff_emit_def_syms(
        Flocals,
        3,
        al_wrap((13 + al_wrap((2 * Ndw)))),
        al_nth(1, Srf),
        al_nth(2, Srf),
        al_nth(0, Srf)
    ),
    Sg = xa_obj_coff_emit_def_syms(GlobalsIn, 2, al_nth(0, Sl), al_nth(1, Sl), al_nth(2, Sl), al_nth(3, Sl)),
    Se = xa_obj_coff_emit_ext_syms(ExtsIn, al_nth(0, Sg), #{}, al_nth(1, Sg), al_nth(2, Sg), al_nth(3, Sg)),
    Nsyms = al_nth(0, Se),
    ExtM = al_nth(1, Se),
    StrRev = al_nth(2, Se),
    StrSz = al_nth(3, Se),
    SymBytes = lists:reverse(al_nth(4, Se)),
    TrPair = xa_obj_coff_proc_trelocs(TrelocsIn, TextSz, LocalM, ExtM, #{}, nil),
    Trelocs = al_car(TrPair),
    TpatchM = al_cdr(TrPair),
    DrPair = xa_obj_coff_proc_drelocs(DrelocsIn, DataSz, LocalM, ExtM, #{}, nil),
    Drelocs = al_car(DrPair),
    DpatchM = al_cdr(DrPair),
    HdrEnd = al_wrap((20 + al_wrap((Nsec * 40)))),
    TextPtr = case (TextSz > 0) of
        true -> HdrEnd;
        false -> 0
    end,
    AfterText = al_wrap((HdrEnd + TextSz)),
    TrelPtr = case (NtRels > 0) of
        true -> AfterText;
        false -> 0
    end,
    AfterTrel = al_wrap((AfterText + xa_obj_coff_reloc_tbl_sz(NtRels))),
    DataOff = xa_obj_elf_align(AfterTrel, 4),
    PadData = al_wrap((DataOff - AfterTrel)),
    DataPtr = case (DataSz > 0) of
        true -> DataOff;
        false -> 0
    end,
    AfterData = al_wrap((DataOff + DataSz)),
    DrelPtr = case (NdRels > 0) of
        true -> AfterData;
        false -> 0
    end,
    AfterDrel = al_wrap((AfterData + xa_obj_coff_reloc_tbl_sz(NdRels))),
    XdataOff = xa_obj_elf_align(AfterDrel, 4),
    PadXdata = al_wrap((XdataOff - AfterDrel)),
    XdataPtr = case (XdataSz > 0) of
        true -> XdataOff;
        false -> 0
    end,
    AfterXdata = al_wrap((XdataOff + XdataSz)),
    PdataOff = xa_obj_elf_align(AfterXdata, 4),
    PadPdata = al_wrap((PdataOff - AfterXdata)),
    PdataPtr = case (PdataSz > 0) of
        true -> PdataOff;
        false -> 0
    end,
    AfterPdata = al_wrap((PdataOff + PdataSz)),
    PrelPtr = case (NpRels > 0) of
        true -> AfterPdata;
        false -> 0
    end,
    AfterPrel = al_wrap((AfterPdata + xa_obj_coff_reloc_tbl_sz(NpRels))),
    DwLayRes = xa_obj_coff_layout_dw(Dsecs, AfterPrel, nil),
    SymPtr = al_car(DwLayRes),
    _Ochk = case ((SymPtr > 4294967295) orelse (StrSz > 4294967295) orelse (Nsyms > 4294967295)) of
        true -> error("xa-obj-coff-emit: COFF symbol/string table offset exceeds 32-bit limit");
        false -> true
    end,
    DwLays = al_cdr(DwLayRes),
    OutRev = begin
        _Th1 = nil,
        _Th2 = xa_obj_coff_push_fhdr(Nsec, SymPtr, Nsyms, _Th1),
        _Th3 = xa_obj_coff_push_shdr(".text", TextSz, TextPtr, TrelPtr, NtRels, 1615855648, _Th2),
        _Th4 = xa_obj_coff_push_shdr(".rdata", 0, 0, 0, 0, 1077936192, _Th3),
        _Th5 = xa_obj_coff_push_shdr(".data", DataSz, DataPtr, DrelPtr, NdRels, 3226468416, _Th4),
        _Th6 = xa_obj_coff_push_shdr(".bss", BssSz, 0, 0, 0, 3226468480, _Th5),
        _Th7 = xa_obj_coff_push_shdr(".xdata", XdataSz, XdataPtr, 0, 0, 1076887616, _Th6),
        _Th8 = xa_obj_coff_push_shdr(".pdata", PdataSz, PdataPtr, PrelPtr, NpRels, 1076887616, _Th7),
        _Th9 = xa_obj_coff_push_dw_shdrs(DwShnames, DwLays, _Th8),
        _Th10 = xa_obj_coff_push_payload_patched(TextPayload, TpatchM, _Th9),
        _Th11 = xa_obj_coff_push_reloc_tbl(Trelocs, NtRels, _Th10),
        _Th12 = xa_obj_elf_push_zeros(PadData, _Th11),
        _Th13 = xa_obj_coff_push_payload_patched(DataPayload, DpatchM, _Th12),
        _Th14 = xa_obj_coff_push_reloc_tbl(Drelocs, NdRels, _Th13),
        _Th15 = xa_obj_elf_push_zeros(PadXdata, _Th14),
        _Th16 = xa_obj_elf_push_bytes_list(XdataBytes, _Th15),
        _Th17 = xa_obj_elf_push_zeros(PadPdata, _Th16),
        _Th18 = xa_obj_elf_push_bytes_list(PdataBytes, _Th17),
        _Th19 = xa_obj_coff_push_reloc_tbl(Prelocs, NpRels, _Th18),
        _Th20 = xa_obj_coff_push_dw_bodies(Dsecs, DwLays, _Th19),
        _Th21 = xa_obj_elf_push_bytes_list(SymBytes, _Th20),
        _Th22 = xa_obj_elf_push_u32(StrSz, _Th21),
        xa_obj_elf_push_bytes_list(lists:reverse(StrRev), _Th22)
    end,
    lists:reverse(OutRev).

%% Emit a complete PE/COFF AMD64 .obj byte list from an x86-64 ObjBundle (with optional 16th unwind field).
xa_obj_coff_emit(Bundle0) ->
    xa_obj_coff_emit_with_dsecs(xa_obj_prune_bss_bundle(Bundle0), nil).

%% Win64-safe `xa_qs_chk` / `xa_qs_slow` / `xa_qs_fix` routines (forward IR): pure user-space x86-64 with
%% `lock cmpxchg` + `pause` spinwait, zero `gs:` TLS accesses, zero Linux syscalls, preserving RFLAGS and every
%% register. Both `xa_qs_chk` and `xa_qs_slow` open with `push rbp; mov rbp, rsp` (which leaves RFLAGS untouched)
%% so the SEH unwind collector emits exact `SET_FPREG` + `PUSH_NONVOL` records; `xa_qs_fix` is a frameless leaf.
xa_obj_coff_qs_routines_ir() ->
    Pushfq = bytes_byte(156),
    Popfq = bytes_byte(157),
    A0 = xa_asm(
        nil,
        label("xa_qs_chk"),
        push(5),
        mov_rr(5, 4),
        ascii(Pushfq),
        push(0),
        mov_rrip(0, "xa_qs_state"),
        test_rr(0, 0),
        jcc("e", ".Lxa_qs_call_slow"),
        label(".Lxa_qs_ret"),
        pop(0),
        ascii(Popfq),
        pop(5),
        ret(),
        label(".Lxa_qs_call_slow"),
        call("xa_qs_slow"),
        jmp(".Lxa_qs_ret"),
        label("xa_qs_slow"),
        push(5),
        mov_rr(5, 4),
        push(3),
        push(6),
        push(7),
        push(1),
        push(2),
        push(8),
        push(9),
        push(10),
        push(11),
        lea_rip(3, "xa_qs_state"),
        label(".Lxa_qs_retry"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_out"),
        mov_ri(0, 0),
        mov_ri(1, 1),
        lock_cmpxchg_mr(3, 8, 1),
        jcc("ne", ".Lxa_qs_spin"),
        mov_rm(0, 3, 0),
        test_rr(0, 0),
        jcc("ne", ".Lxa_qs_unlock"),
        call("xa_qs_fix"),
        mov_ri(0, 1),
        mov_mr(3, 0, 0),
        label(".Lxa_qs_unlock"),
        mov_ri(0, 0),
        mov_mr(3, 8, 0),
        jmp(".Lxa_qs_out"),
        label(".Lxa_qs_spin"),
        pause(),
        jmp(".Lxa_qs_retry"),
        label(".Lxa_qs_out"),
        pop(11),
        pop(10),
        pop(9),
        pop(8),
        pop(2),
        pop(1),
        pop(7),
        pop(6),
        pop(3),
        pop(5),
        ret()
    ),
    xa_qs_fix_ir(A0).

%% Emit Win64 `xa_init_program` plus lazy 8B/cell global-DAG static quote data (`xqp_all`, `.bss` `xa_qs_cells`)
%% and `xa_qs_chk`/`xa_qs_slow`/`xa_qs_fix`, returning `(modf init-ir qs-data)` (zero overhead when no static quotes).
xa_obj_coff_init_program_ir_qs(Cmod, TopFn, TcR15P) ->
    Qmod0 = [nil | al_cons(nil, al_cdr(al_cdr(Cmod)))],
    Sq = case al_truthy(xa_cmod_sandbox_p(Qmod0)) of
        true -> nil;
        false -> xa_qs_static_quos(lists:reverse(xa_cmod_xcmquos(Qmod0)), nil)
    end,
    case (Sq =:= nil orelse Sq =:= []) of
        true ->
            Ipr = xa_obj_x64_init_program_ir_opts(Cmod, TopFn, TcR15P),
            [al_car(Ipr), al_cdr(Ipr), nil];
        false ->
            St0 = al_vec([Qmod0, #{}, nil, 0, #{}, nil, 0, #{}, #{}, nil, 0]),
            Ir = xa_qs_images_loop(Sq, nil, St0),
            St1 = al_at(Ir, 1),
            Qmod1 = al_at(St1, 0),
            Ncells = al_at(St1, 10),
            Eager = xa_qs_eager_quos(lists:reverse(xa_cmod_xcmquos(Qmod1)), xa_qs_qid_set(Sq, #{}), nil),
            Ipr_1 = xa_obj_x64_init_program_ir_for(Qmod1, Eager, TopFn, TcR15P),
            Packed = bytes_concat(lists:reverse(al_at(St1, 9))),
            Qsd = xa_qs_data(al_at(Ir, 0), al_at(St1, 5), lists:reverse(al_at(St1, 2)), Packed, Ncells, Qmod1),
            [al_car(Ipr_1), xa_append_fast(al_cdr(Ipr_1), xa_obj_coff_qs_routines_ir()), Qsd]
    end.

%% Convert a section payload (binary string or list of byte ints) to a binary string.
% local
xa_obj_coff_as_str(Payload) ->
    case is_list(Payload) of
        true -> Payload;
        false -> xa_dwc_bytes(lists:reverse(Payload))
    end.

%% Map logical DWARF relocation target symbol to its COFF section symbol table index (sections 7..14 = syms 12..26).
% local
xa_obj_coff_dw_target_sym(K) ->
    case (K =:= text) of
        true -> 0;
        false -> case (K =:= abbrev) of
            true -> 12;
            false -> case (K =:= info) of
                true -> 14;
                false -> case (K =:= line) of
                    true -> 16;
                    false -> case (K =:= ranges) of
                        true -> 18;
                        false -> case (K =:= frame) of
                            true -> 22;
                            false -> case (K =:= loc) of
                                true -> 24;
                                false -> case (K =:= str) of
                                    true -> 26;
                                    false -> error(("xa-obj-coff-emit-dbg: unknown DWARF reloc target: " ++ al_str(K)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Convert DWARF relocs `(off ty tgt addend)` into `(coff-rels . patch-map)` using ADDR64 (1) and SECREL (11),
%% failing closed if a relocation type is unknown or its patched bytes fall outside `[0, sec-sz]`.
% local
xa_obj_coff_proc_dw_rels(Rels, SecSz, PatchM, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> al_cons(lists:reverse(Acc), PatchM);
        false ->
            R = al_car(Rels),
            Off = al_nth(0, R),
            Ty = al_nth(1, R),
            Sidx = xa_obj_coff_dw_target_sym(al_nth(2, R)),
            Add = al_nth(3, R),
            W = case (Ty =:= 1) of
                true -> 8;
                false -> case (Ty =:= 10) of
                    true -> 4;
                    false -> error(("xa-obj-coff-emit-dbg: unsupported DWARF reloc type: " ++ al_str(Ty)))
                end
            end,
            _Bchk = case (is_number(Off) andalso (Off >= 0) andalso (Off =< al_wrap((SecSz - W)))) of
                true -> true;
                false -> error(("xa-obj-coff-emit-dbg: DWARF reloc offset out of bounds: " ++ al_str(Off)))
            end,
            Rtype = case (Ty =:= 1) of
                true -> 1;
                false -> 11
            end,
            Pm1 = case (Ty =:= 1) of
                true -> xa_obj_coff_patch_u64(PatchM, Off, Add);
                false -> xa_obj_coff_patch_u32(PatchM, Off, Add)
            end,
            xa_obj_coff_proc_dw_rels(al_cdr(Rels), SecSz, Pm1, al_cons([Off, Sidx, Rtype], Acc))
    end.

%% Public entry point for validating and lowering DWARF relocations `(off ty tgt addend)` against section size `sec-sz`.
xa_obj_coff_dw_rels_check(Rels, SecSz) ->
    xa_obj_coff_proc_dw_rels(Rels, SecSz, #{}, nil).

%% Build all 8 DWARF 4 section records for Win64 COFF from assembled `.text`/`.data`, ObjBundle symbols, `-g` spec
%% and optional `extra` (`#(xdbg-tbl dctx funs ftypes)` for locals, statement lines, inlined frames and structs).
%% Returns a list of 8 records `(name payload patch-map relocs align-chars)` for `.debug_abbrev`..`.debug_str`.
% local
% !caps: (!fs-ro !try)
xa_obj_coff_build_dwarf(TextS, DataS, Locals, Globals, Dbg, Extra) ->
    Bs = xa_dwo_m_bundle_syms((Locals ++ Globals), DataS, #{}, #{}, nil),
    Lmap = al_at(Bs, 0),
    Usrcs = al_nth(1, Dbg),
    Rsrcs = al_nth(2, Dbg),
    Sc = xa_dw_scan_sources(Usrcs),
    Ctx = al_vec([
        Lmap,
        al_at(Bs, 1),
        xa_dw_lam_owners(al_at(Bs, 2), #{}),
        al_at(Sc, 0),
        al_at(Sc, 1),
        xa_dw_scan_rt_sources(Rsrcs, 1, #{}, nil),
        al_wrap((al_len(Rsrcs) + 1))
    ]),
    Fs = xa_dw_fill_lines(
        xa_dw_fn_records(xa_dwc_isort(maps:keys(Lmap)), al_len(TextS), Ctx, nil),
        al_at(Sc, 2)
    ),
    Ufs = xa_dw_filter_user(Fs, true, nil),
    Rfs = xa_dw_filter_user(Fs, nil, nil),
    Disp = xa_dw_display(Dbg),
    Ex = xa_dwo_build_extra(Ufs, TextS, Sc, Extra, nil, nil, xa_dw_scan_structs(Usrcs)),
    Uss = al_car(Ex),
    Uext = al_cdr(Ex),
    LocS = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 4);
        false -> ""
    end,
    L1 = xa_dwo_line(Ufs, al_at(Disp, 1), Uss, 0),
    L1b = xa_dwo_bytes(L1),
    L2 = xa_dwo_line(Rfs, (al_at(Disp, 3) ++ ["<alien-runtime>"]), nil, al_len(L1b)),
    LineS = (L1b ++ xa_dwo_bytes(L2)),
    Rg1 = xa_dw_ranges(xa_dwo_rel_runs(Ufs), nil),
    RgS = (Rg1 ++ xa_dw_ranges(xa_dwo_rel_runs(Rfs), nil)),
    I1 = xa_dwo_cu_info(
        Ufs,
        case al_null(al_at(Disp, 1)) of
            true -> "<unknown>";
            false -> al_car(al_at(Disp, 1))
        end,
        al_at(Disp, 0),
        0,
        0,
        0,
        Uext,
        xa_dw_strtab_new()
    ),
    I1b = al_at(I1, 0),
    I2 = xa_dwo_cu_info(
        Rfs,
        "<alien-runtime>",
        al_at(Disp, 2),
        al_len(Rg1),
        al_len(L1b),
        al_len(I1b),
        nil,
        al_at(I1, 1)
    ),
    InfoS = (I1b ++ al_at(I2, 0)),
    StrS = xa_dw_strtab_bytes(al_at(I2, 1)),
    A1 = xa_dwo_aranges(xa_dw_runs(Ufs, 0, nil, nil), 0, 0),
    A1b = xa_dwo_bytes(A1),
    A2 = xa_dwo_aranges(xa_dw_runs(Rfs, 0, nil, nil), al_len(I1b), al_len(A1b)),
    ArS = (A1b ++ xa_dwo_bytes(A2)),
    Fr = xa_dwc_debug_frame(TextS, 0, xa_dw_cfi_funcs(Fs, 0, nil), nil),
    FrS = al_at(Fr, 0),
    Ir = xa_obj_coff_proc_dw_rels((al_at(I1, 2) ++ al_at(I2, 2)), al_len(InfoS), #{}, nil),
    Lr = xa_obj_coff_proc_dw_rels((al_cdr(L1) ++ al_cdr(L2)), al_len(LineS), #{}, nil),
    Ar = xa_obj_coff_proc_dw_rels((al_cdr(A1) ++ al_cdr(A2)), al_len(ArS), #{}, nil),
    Frr = xa_obj_coff_proc_dw_rels(xa_dwo_frame_rel(al_at(Fr, 3), nil), al_len(FrS), #{}, nil),
    C1 = 1108344896,
    C8 = 1111490624,
    [
        [".debug_abbrev", xa_dw_abbrev(), #{}, nil, C1],
        [".debug_info", InfoS, al_cdr(Ir), al_car(Ir), C1],
        [".debug_line", LineS, al_cdr(Lr), al_car(Lr), C1],
        [".debug_ranges", RgS, #{}, nil, C1],
        [".debug_aranges", ArS, al_cdr(Ar), al_car(Ar), C1],
        [".debug_frame", FrS, al_cdr(Frr), al_car(Frr), C8],
        [".debug_loc", LocS, #{}, nil, C1],
        [".debug_str", StrS, #{}, nil, C1]
    ].

%% Emit COFF section + aux symbol entries for DWARF sections `dsecs` from section number `secn`, returning
%% `(str-rev str-off acc shdr-names)` with inline names for <= 8 bytes or `"/<str-table-offset>"` for > 8 bytes.
% local
xa_obj_coff_push_dw_syms(Dsecs, Secn, StrRev, StrOff, Acc, NamesRev) ->
    case (Dsecs =:= nil orelse Dsecs =:= []) of
        true -> [StrRev, StrOff, Acc, lists:reverse(NamesRev)];
        false ->
            Ds = al_car(Dsecs),
            Nm = al_nth(0, Ds),
            Sz = al_len(al_nth(1, Ds)),
            Nr = xa_list_len(al_nth(3, Ds)),
            Shname = case (al_len(Nm) =< 8) of
                true -> Nm;
                false -> ("/" ++ al_str(StrOff))
            end,
            _Nchk = case (al_len(Shname) =< 8) of
                true -> true;
                false -> error(("xa-obj-coff-emit-dbg: COFF /offset section name exceeds 8 bytes: " ++ Shname))
            end,
            Sr = xa_obj_coff_push_sym(Nm, 0, Secn, 0, 3, 1, StrRev, StrOff, Acc),
            Sa = xa_obj_coff_push_aux_sec(Sz, Nr, Secn, al_nth(0, Sr)),
            xa_obj_coff_push_dw_syms(
                al_cdr(Dsecs),
                al_wrap((Secn + 1)),
                al_nth(1, Sr),
                al_nth(2, Sr),
                Sa,
                al_cons(Shname, NamesRev)
            )
    end.

%% Compute `(file-off raw-ptr rel-ptr nrels pad)` layout tuples for DWARF sections `dsecs` starting at `pos`.
% local
xa_obj_coff_layout_dw(Dsecs, Pos, Acc) ->
    case (Dsecs =:= nil orelse Dsecs =:= []) of
        true -> al_cons(Pos, lists:reverse(Acc));
        false ->
            Ds = al_car(Dsecs),
            Sz = al_len(al_nth(1, Ds)),
            Nr = xa_list_len(al_nth(3, Ds)),
            Al = case (al_nth(4, Ds) =:= 1111490624) of
                true -> 8;
                false -> 4
            end,
            Off = xa_obj_elf_align(Pos, Al),
            Pad = al_wrap((Off - Pos)),
            Rptr = case (Sz > 0) of
                true -> Off;
                false -> 0
            end,
            AfterD = al_wrap((Off + Sz)),
            RelPtr = case (Nr > 0) of
                true -> AfterD;
                false -> 0
            end,
            RelSz = xa_obj_coff_reloc_tbl_sz(Nr),
            xa_obj_coff_layout_dw(
                al_cdr(Dsecs),
                al_wrap((AfterD + RelSz)),
                al_cons([Sz, Rptr, RelPtr, Nr, Pad, al_nth(4, Ds)], Acc)
            )
    end.

%% Push 40-byte COFF section headers for DWARF sections using their `/offset` string-table names.
% local
xa_obj_coff_push_dw_shdrs(Names, Lays, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> Acc;
        false ->
            L = al_car(Lays),
            xa_obj_coff_push_dw_shdrs(
                al_cdr(Names),
                al_cdr(Lays),
                xa_obj_coff_push_shdr(
                    al_car(Names),
                    al_nth(0, L),
                    al_nth(1, L),
                    al_nth(2, L),
                    al_nth(3, L),
                    al_nth(5, L),
                    Acc
                )
            )
    end.

%% Push raw payloads (with inline reloc patches) and relocation tables for DWARF sections `dsecs`.
% local
xa_obj_coff_push_dw_bodies(Dsecs, Lays, Acc) ->
    case (Dsecs =:= nil orelse Dsecs =:= []) of
        true -> Acc;
        false ->
            Ds = al_car(Dsecs),
            L = al_car(Lays),
            _Th1 = Acc,
            _Th2 = xa_obj_elf_push_zeros(al_nth(4, L), _Th1),
            _Th3 = xa_obj_coff_push_payload_patched(al_nth(1, Ds), al_nth(2, Ds), _Th2),
            _Th4 = xa_obj_coff_push_reloc_tbl(al_nth(3, Ds), al_nth(3, L), _Th3),
            xa_obj_coff_push_dw_bodies(al_cdr(Dsecs), al_cdr(Lays), _Th4)
    end.

%% Emit a PE/COFF AMD64 .obj byte list with DWARF 4 debug sections (`.debug_abbrev`..`.debug_str`) and 0-byte
%% `.text`/`.data`/`.bss`/`.xdata`/`.pdata` section drift vs `xa-obj-coff-emit`.
% !caps: (!fs-ro !try)
xa_obj_coff_emit_dbg(Bundle0, Dbg, Extra) ->
    Bundle = xa_obj_prune_bss_bundle(Bundle0),
    Dsecs = xa_obj_coff_build_dwarf(
        xa_obj_coff_as_str(xa_obj_b_text(Bundle)),
        xa_obj_coff_as_str(xa_obj_b_data(Bundle)),
        xa_obj_b_locals(Bundle),
        xa_obj_b_globals(Bundle),
        Dbg,
        Extra
    ),
    xa_obj_coff_emit_with_dsecs(Bundle, Dsecs).

%% True when any FFI parameter descriptor in `params` has C type `"f64"`.
xa_be_leaf_has_f64_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> nil;
        false -> case (xa_be_x64_param_fty(al_car(Params)) =:= "f64") of
            true -> true;
            false -> xa_be_leaf_has_f64_p(al_cdr(Params))
        end
    end.

%% Count GPR (integer/pointer/bool) and FPR (`f64`) parameters in `params`, returning `(ngpr . nfpr)`.
xa_be_leaf_count_regs(Params, Ng, Nf) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> al_cons(Ng, Nf);
        false -> case (xa_be_x64_param_fty(al_car(Params)) =:= "f64") of
            true -> xa_be_leaf_count_regs(al_cdr(Params), Ng, al_wrap((Nf + 1)));
            false -> xa_be_leaf_count_regs(al_cdr(Params), al_wrap((Ng + 1)), Nf)
        end
    end.

%% True when AIR operand `o` is `(var name)`.
xa_be_leaf_op_var_p(O) ->
    ((is_list(O) andalso O =/= []) andalso
        (al_car(O) =:= var) andalso
        al_pairp(al_cdr(O)) andalso
        is_list(al_nth(1, O))).

%% True when AIR operand `o` is `(imm-i v)`.
xa_be_leaf_op_immi_p(O, V) ->
    ((is_list(O) andalso O =/= []) andalso (al_car(O) =:= 'imm-i') andalso (al_nth(1, O) =:= V)).

%% True when AIR operand `o` is `(imm-type ty)`.
xa_be_leaf_op_ty_p(O, Ty) ->
    ((is_list(O) andalso O =/= []) andalso
        (al_car(O) =:= 'imm-type') andalso
        (al_str(al_nth(1, O)) =:= Ty)).

%% Chase `f64-subst` replacement chains with a bounded step count.
xa_be_leaf_ub_resolve(Nm, Subst, Fuel) ->
    case ((Fuel =< 0) orelse (not maps:is_key(Nm, Subst))) of
        true -> Nm;
        false -> xa_be_leaf_ub_resolve(maps:get(Nm, Subst, nil), Subst, al_wrap((Fuel - 1)))
    end.

%% Pure scalar AIR-L opcode allowlist for unboxed `f64` and integer/bool leaf clones.
xa_be_leaf_ub_op_ok_p(Op) ->
    case xa_be_x64_leaf_air_op_ok_p(Op) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_be_x64_leaf_in_p(
                Op,
                [
                    "l.fadd",
                    "l.fsub",
                    "l.fmul",
                    "l.fdiv",
                    "l.fsqrt",
                    "l.fmin",
                    "l.fmax",
                    "l.fcmp",
                    "l.cvt.f64.i64",
                    "l.bitcast"
                ]
            )
    end.

%% Check all blocks for unique block names and unique SSA definitions, building `name -> blk-index` or `'fail`.
xa_be_leaf_ub_chk_ssa(Blks, B, Nb, Entry, Defs, Bidx) ->
    case (B >= Nb) of
        true -> al_cons(Defs, Bidx);
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bnm = xa_air_blk_name(Blk),
            Dup = ((B > 0) andalso (maps:is_key(Bnm, Bidx) orelse (Bnm =:= Entry))),
            Bps = case (B =:= 0) of
                true -> nil;
                false -> xa_air_blk_params(Blk)
            end,
            D1 = case al_truthy(Dup) of
                true -> fail;
                false -> xa_be_x64_leaf_add_defs(Bps, Defs)
            end,
            Insts = xa_air_blk_insts(Blk),
            D2 = case (D1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_chk_insts(Insts, 0, xa_air_v_ninsts(Insts), D1)
            end,
            case (D2 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_chk_ssa(Blks, al_wrap((B + 1)), Nb, Entry, D2, al_put(Bidx, Bnm, B))
            end
    end.

%% Add all instruction destination SSA names of `insts[i..n)` into `defs`, failing on duplicates.
xa_be_leaf_ub_chk_insts(Insts, I, N, Defs) ->
    case (I >= N) of
        true -> Defs;
        false ->
            D1 = xa_be_x64_leaf_add_defs(xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)), Defs),
            case (D1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_chk_insts(Insts, al_wrap((I + 1)), N, D1)
            end
    end.

%% Seed initial `(f64-val fix-val f64-params)` maps from AIR params `fps` and FFI params `params`.
xa_be_leaf_ub_seed(Fps, Params, Fv, Fxv, Fp) ->
    case ((Fps =:= nil orelse Fps =:= []) orelse (Params =:= nil orelse Params =:= [])) of
        true -> [Fv, Fxv, Fp];
        false ->
            Pn = xa_air_v_param_name(al_car(Fps)),
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> xa_be_leaf_ub_seed(al_cdr(Fps), al_cdr(Params), al_put(Fv, Pn, Pn), Fxv, al_put(Fp, Pn, true));
                false -> case al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) of
                    true -> xa_be_leaf_ub_seed(al_cdr(Fps), al_cdr(Params), Fv, al_put(Fxv, Pn, true), Fp);
                    false -> xa_be_leaf_ub_seed(al_cdr(Fps), al_cdr(Params), Fv, Fxv, Fp)
                end
            end
    end.

%% Match a binary op comparing `(var x)` with `(imm-i c)` in either operand order, returning `(x . c)` or nil.
xa_be_leaf_ub_var_imm(A0, A1) ->
    case (al_truthy(xa_be_leaf_op_var_p(A0)) andalso
        (is_list(A1) andalso A1 =/= []) andalso
        (al_car(A1) =:= 'imm-i') andalso
        is_number(al_nth(1, A1))) of
        true -> al_cons(al_nth(1, A0), al_nth(1, A1));
        false -> case (al_truthy(xa_be_leaf_op_var_p(A1)) andalso
            (is_list(A0) andalso A0 =/= []) andalso
            (al_car(A0) =:= 'imm-i') andalso
            is_number(al_nth(1, A0))) of
            true -> al_cons(al_nth(1, A1), al_nth(1, A0));
            false -> nil
        end
    end.

%% Analyze one AIR-L instruction `ins` in block `bid`, updating unboxing state vector `st` (11 slots) or `'fail`.
%% Slots: 0=f64-val 1=fix-val 2=k-tag 3=k-hdr 4=k-const 5=k-b1 6=f64-subst 7=drop-defs 8=opt-drop 9=allocs 10=sel-f64.
xa_be_leaf_ub_scan_inst(Ins, Bid, St) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Dsts = xa_air_inst_dsts(Ins),
    D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> xa_air_v_dst_name(al_car(Dsts));
        false -> nil
    end,
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    A1 = case ((is_list(Args) andalso Args =/= []) andalso al_pairp(al_cdr(Args))) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    Fv = al_at(St, 0),
    Fxv = al_at(St, 1),
    Kt = al_at(St, 2),
    Kh = al_at(St, 3),
    Kc = al_at(St, 4),
    Kb = al_at(St, 5),
    Fs = al_at(St, 6),
    Dd = al_at(St, 7),
    Od = al_at(St, 8),
    Al = al_at(St, 9),
    Sf = al_at(St, 10),
    case ((Op =:= "h.refine") andalso al_truthy(D0) andalso al_truthy(xa_be_leaf_op_var_p(A0))) of
        true -> V = al_nth(1, A0),
        case maps:is_key(V, Fv) of
            true -> al_vec([
                al_put(Fv, D0, maps:get(V, Fv, nil)),
                Fxv,
                Kt,
                Kh,
                Kc,
                Kb,
                Fs,
                al_put(Dd, D0, true),
                Od,
                Al,
                Sf
            ]);
            false -> case maps:is_key(V, Fxv) of
                true -> al_vec([Fv, al_put(Fxv, D0, true), Kt, Kh, Kc, Kb, Fs, Dd, Od, Al, Sf]);
                false -> St
            end
        end;
        false -> case ((Op =:= "l.val.bits") andalso al_truthy(D0) andalso al_truthy(xa_be_leaf_op_var_p(A0))) of
            true -> V_1 = al_nth(1, A0),
            case maps:is_key(V_1, Fv) of
                true -> al_vec([Fv, Fxv, al_put(Kt, D0, 5), Kh, Kc, Kb, Fs, al_put(Dd, D0, true), Od, Al, Sf]);
                false -> case maps:is_key(V_1, Fxv) of
                    true -> al_vec([Fv, Fxv, al_put(Kt, D0, 0), Kh, Kc, Kb, Fs, Dd, Od, Al, Sf]);
                    false -> St
                end
            end;
            false -> case ((Op =:= "l.or") andalso
                al_truthy(D0) andalso
                al_truthy(xa_be_leaf_op_var_p(A0)) andalso
                al_truthy(xa_be_leaf_op_var_p(A1))) of
                true -> case ((maps:get(al_nth(1, A0), Kt, nil) =:= 0) andalso (maps:get(al_nth(1, A1), Kt, nil) =:= 0)) of
                    true -> al_vec([Fv, Fxv, al_put(Kt, D0, 0), Kh, Kc, Kb, Fs, Dd, Od, Al, Sf]);
                    false -> St
                end;
                false -> case (Op =:= "l.load") of
                    true -> A2 = case (xa_list_len(Args) >= 3) of
                        true -> al_nth(2, Args);
                        false -> nil
                    end,
                    case (al_truthy(D0) andalso
                        al_truthy(xa_be_leaf_op_ty_p(A0, "i64")) andalso
                        al_truthy(xa_be_leaf_op_var_p(A1)) andalso
                        maps:is_key(al_nth(1, A1), Fv) andalso
                        al_truthy(xa_be_leaf_op_immi_p(A2, -5))) of
                        true -> al_vec([Fv, Fxv, Kt, al_put(Kh, D0, true), Kc, Kb, Fs, al_put(Dd, D0, true), Od, Al, Sf]);
                        false -> case (al_truthy(D0) andalso
                            al_truthy(xa_be_leaf_op_ty_p(A0, "f64")) andalso
                            al_truthy(xa_be_leaf_op_var_p(A1)) andalso
                            maps:is_key(al_nth(1, A1), Fv) andalso
                            al_truthy(xa_be_leaf_op_immi_p(A2, 3))) of
                            true -> al_vec([
                                Fv,
                                Fxv,
                                Kt,
                                Kh,
                                Kc,
                                Kb,
                                al_put(Fs, D0, xa_be_leaf_ub_resolve(maps:get(al_nth(1, A1), Fv, nil), Fs, 32)),
                                al_put(Dd, D0, true),
                                Od,
                                Al,
                                Sf
                            ]);
                            false -> fail
                        end
                    end;
                    false -> case ((Op =:= "l.and") andalso al_truthy(D0)) of
                        true -> Vi = xa_be_leaf_ub_var_imm(A0, A1),
                        case (Vi =:= nil orelse Vi =:= []) of
                            true -> St;
                            false -> case ((al_cdr(Vi) =:= 7) andalso (maps:get(al_car(Vi), Kt, nil) =:= 5)) of
                                true -> al_vec([Fv, Fxv, Kt, Kh, al_put(Kc, D0, 5), Kb, Fs, al_put(Dd, D0, true), Od, Al, Sf]);
                                false -> case ((al_cdr(Vi) =:= 7) andalso (maps:get(al_car(Vi), Kt, nil) =:= 0)) of
                                    true -> al_vec([Fv, Fxv, Kt, Kh, al_put(Kc, D0, 0), Kb, Fs, Dd, al_put(Od, D0, true), Al, Sf]);
                                    false -> case ((al_cdr(Vi) =:= 248) andalso maps:is_key(al_car(Vi), Kh)) of
                                        true -> al_vec([Fv, Fxv, Kt, Kh, al_put(Kc, D0, 216), Kb, Fs, al_put(Dd, D0, true), Od, Al, Sf]);
                                        false -> St
                                    end
                                end
                            end
                        end;
                        false -> case (((Op =:= "l.eq") orelse (Op =:= "l.ne")) andalso al_truthy(D0)) of
                            true -> Vi_1 = xa_be_leaf_ub_var_imm(A0, A1),
                            case (al_truthy(Vi_1) andalso maps:is_key(al_car(Vi_1), Kc)) of
                                true ->
                                    Eqp = (maps:get(al_car(Vi_1), Kc, nil) =:= al_cdr(Vi_1)),
                                    Bv = case (Op =:= "l.eq") of
                                        true -> Eqp;
                                        false -> (not al_truthy(Eqp))
                                    end,
                                    Kb1 = al_put(Kb, D0, case al_truthy(Bv) of
    true -> '$alien:sym:true';
    false -> '$alien:sym:false'
end),
                                    case maps:is_key(al_car(Vi_1), Dd) of
                                        true -> al_vec([Fv, Fxv, Kt, Kh, Kc, Kb1, Fs, al_put(Dd, D0, true), Od, Al, Sf]);
                                        false -> al_vec([Fv, Fxv, Kt, Kh, Kc, Kb1, Fs, Dd, al_put(Od, D0, true), Al, Sf])
                                    end;
                                false -> St
                            end;
                            false -> case ((Op =:= "l.alloc") andalso
                                al_truthy(D0) andalso
                                al_truthy(xa_be_leaf_op_immi_p(A0, 16)) andalso
                                al_truthy(xa_be_leaf_op_immi_p(A1, 4312))) of
                                true -> al_vec([
                                    Fv,
                                    Fxv,
                                    Kt,
                                    Kh,
                                    Kc,
                                    Kb,
                                    Fs,
                                    al_put(Dd, D0, true),
                                    Od,
                                    al_put(Al, D0, [alloc, Bid, nil]),
                                    Sf
                                ]);
                                false -> case (Op =:= "l.store") of
                                    true -> A2_1 = case (xa_list_len(Args) >= 4) of
                                        true -> al_nth(2, Args);
                                        false -> nil
                                    end,
                                    A3 = case (xa_list_len(Args) >= 4) of
                                        true -> al_nth(3, Args);
                                        false -> nil
                                    end,
                                    P = case al_truthy(xa_be_leaf_op_var_p(A1)) of
                                        true -> al_nth(1, A1);
                                        false -> nil
                                    end,
                                    Ae = case (al_truthy(P) andalso maps:is_key(P, Al)) of
                                        true -> maps:get(P, Al, nil);
                                        false -> nil
                                    end,
                                    case ((Dsts =:= nil orelse Dsts =:= []) andalso
                                        al_truthy(xa_be_leaf_op_ty_p(A0, "f64")) andalso
                                        al_truthy(Ae) andalso
                                        (al_nth(0, Ae) =:= alloc) andalso
                                        (al_nth(1, Ae) =:= Bid) andalso
                                        al_truthy(xa_be_leaf_op_immi_p(A2_1, 8)) andalso
                                        al_truthy(xa_be_leaf_op_var_p(A3))) of
                                        true ->
                                            al_vec([
                                                Fv,
                                                Fxv,
                                                Kt,
                                                Kh,
                                                Kc,
                                                Kb,
                                                Fs,
                                                Dd,
                                                Od,
                                                al_put(Al, P, [stored, Bid, xa_be_leaf_ub_resolve(al_nth(1, A3), Fs, 32)]),
                                                Sf
                                            ]);
                                        false -> fail
                                    end;
                                    false -> case (Op =:= "l.tag") of
                                        true -> P_1 = case al_truthy(xa_be_leaf_op_var_p(A0)) of
                                            true -> al_nth(1, A0);
                                            false -> nil
                                        end,
                                        Ae_1 = case (al_truthy(P_1) andalso maps:is_key(P_1, Al)) of
                                            true -> maps:get(P_1, Al, nil);
                                            false -> nil
                                        end,
                                        case (al_truthy(D0) andalso
                                            al_truthy(Ae_1) andalso
                                            (al_nth(0, Ae_1) =:= stored) andalso
                                            (al_nth(1, Ae_1) =:= Bid) andalso
                                            al_truthy(xa_be_leaf_op_immi_p(A1, 5))) of
                                            true ->
                                                al_vec([
                                                    al_put(Fv, D0, al_nth(2, Ae_1)),
                                                    Fxv,
                                                    Kt,
                                                    Kh,
                                                    Kc,
                                                    Kb,
                                                    Fs,
                                                    al_put(Dd, D0, true),
                                                    Od,
                                                    al_put(Al, P_1, [tagged, Bid, al_nth(2, Ae_1)]),
                                                    Sf
                                                ]);
                                            false -> fail
                                        end;
                                        false -> case (Op =:= "call.rt") of
                                            true -> case (al_truthy(D0) andalso
                                                (xa_list_len(Args) =:= 2) andalso
                                                (is_list(A0) andalso A0 =/= []) andalso
                                                (al_car(A0) =:= 'imm-sym') andalso
                                                (al_str(al_nth(1, A0)) =:= "rt_f64_box") andalso
                                                al_truthy(xa_be_leaf_op_var_p(A1))) of
                                                true ->
                                                    al_vec([
                                                        al_put(Fv, D0, xa_be_leaf_ub_resolve(al_nth(1, A1), Fs, 32)),
                                                        Fxv,
                                                        Kt,
                                                        Kh,
                                                        Kc,
                                                        Kb,
                                                        Fs,
                                                        al_put(Dd, D0, true),
                                                        Od,
                                                        Al,
                                                        Sf
                                                    ]);
                                                false -> fail
                                            end;
                                            false -> case ((Op =:= "l.select") andalso
                                                al_truthy(D0) andalso
                                                (xa_list_len(Args) =:= 3) andalso
                                                al_truthy(xa_be_leaf_op_var_p(A1)) andalso
                                                al_truthy(xa_be_leaf_op_var_p(al_nth(2, Args))) andalso
                                                maps:is_key(al_nth(1, A1), Fv) andalso
                                                maps:is_key(al_nth(1, al_nth(2, Args)), Fv)) of
                                                true -> Fa = xa_be_leaf_ub_resolve(maps:get(al_nth(1, A1), Fv, nil), Fs, 32),
                                                Fb = xa_be_leaf_ub_resolve(maps:get(al_nth(1, al_nth(2, Args)), Fv, nil), Fs, 32),
                                                al_vec([al_put(Fv, D0, D0), Fxv, Kt, Kh, Kc, Kb, Fs, Dd, Od, Al, al_put(Sf, D0, [A0, Fa, Fb])]);
                                                false -> case al_truthy(xa_be_leaf_ub_op_ok_p(Op)) of
                                                    true -> St;
                                                    false -> fail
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

%% Scan all instructions `insts[i..n)` of block `bid`, threading unboxing state `st`.
xa_be_leaf_ub_scan_insts(Insts, I, N, Bid, St) ->
    case ((St =:= fail) orelse (I >= N)) of
        true -> St;
        false ->
            xa_be_leaf_ub_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                Bid,
                xa_be_leaf_ub_scan_inst(xa_air_v_inst_at(Insts, I), Bid, St)
            )
    end.

%% BFS over reachable blocks starting from worklist `wl`, folding proven-constant `br` terminators to `jump`.
%% Returns `(vis folded st)` or `'fail` when a reachable block traps, jumps to entry, or fails instruction checks.
xa_be_leaf_ub_scan_blks(Blks, Bidx, Entry, Wl, Vis, Folded, St) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> [Vis, Folded, St];
        false ->
            Bi = al_car(Wl),
            case maps:is_key(Bi, Vis) of
                true -> xa_be_leaf_ub_scan_blks(Blks, Bidx, Entry, al_cdr(Wl), Vis, Folded, St);
                false -> Blk = xa_air_v_blk_at(Blks, Bi),
                Insts = xa_air_blk_insts(Blk),
                St1 = xa_be_leaf_ub_scan_insts(Insts, 0, xa_air_v_ninsts(Insts), Bi, St),
                case (St1 =:= fail) of
                    true -> fail;
                    false ->
                        Tm = xa_air_blk_term(Blk),
                        Top = al_str(xa_air_term_op(Tm)),
                        Targs = xa_air_term_args(Tm),
                        Vis1 = al_put(Vis, Bi, true),
                        case ((Top =:= "ret") andalso (xa_list_len(Targs) =:= 1)) of
                            true -> xa_be_leaf_ub_scan_blks(Blks, Bidx, Entry, al_cdr(Wl), Vis1, Folded, St1);
                            false -> case ((Top =:= "jump") andalso
                                (xa_list_len(Targs) =:= 1) andalso
                                al_truthy(xa_be_x64_leaf_bref_p(al_car(Targs))) andalso
                                (not (al_nth(1, al_car(Targs)) =:= Entry)) andalso
                                maps:is_key(al_nth(1, al_car(Targs)), Bidx)) of
                                true -> xa_be_leaf_ub_scan_blks(
                                    Blks,
                                    Bidx,
                                    Entry,
                                    al_cons(maps:get(al_nth(1, al_car(Targs)), Bidx, nil), al_cdr(Wl)),
                                    Vis1,
                                    Folded,
                                    St1
                                );
                                false -> case ((Top =:= "br") andalso
                                    (xa_list_len(Targs) =:= 3) andalso
                                    al_truthy(xa_be_leaf_op_var_p(al_car(Targs))) andalso
                                    al_truthy(xa_be_x64_leaf_bref_p(al_nth(1, Targs))) andalso
                                    al_truthy(xa_be_x64_leaf_bref_p(al_nth(2, Targs)))) of
                                    true -> Cv = maps:get(al_nth(1, al_car(Targs)), al_at(St1, 5), nil),
                                    Rt = al_nth(1, Targs),
                                    Rf = al_nth(2, Targs),
                                    case (Cv =:= '$alien:sym:true') of
                                        true -> case ((al_nth(1, Rt) =:= Entry) orelse (not maps:is_key(al_nth(1, Rt), Bidx))) of
                                            true -> fail;
                                            false ->
                                                xa_be_leaf_ub_scan_blks(
                                                    Blks,
                                                    Bidx,
                                                    Entry,
                                                    al_cons(maps:get(al_nth(1, Rt), Bidx, nil), al_cdr(Wl)),
                                                    Vis1,
                                                    al_put(Folded, Bi, xa_air_mk_term("jump", [Rt], xa_air_term_src(Tm), xa_air_term_attrs(Tm))),
                                                    St1
                                                )
                                        end;
                                        false -> case (Cv =:= '$alien:sym:false') of
                                            true -> case ((al_nth(1, Rf) =:= Entry) orelse (not maps:is_key(al_nth(1, Rf), Bidx))) of
                                                true -> fail;
                                                false ->
                                                    xa_be_leaf_ub_scan_blks(
                                                        Blks,
                                                        Bidx,
                                                        Entry,
                                                        al_cons(maps:get(al_nth(1, Rf), Bidx, nil), al_cdr(Wl)),
                                                        Vis1,
                                                        al_put(Folded, Bi, xa_air_mk_term("jump", [Rf], xa_air_term_src(Tm), xa_air_term_attrs(Tm))),
                                                        St1
                                                    )
                                            end;
                                            false -> case ((al_nth(1, Rt) =:= Entry) orelse
                                                (al_nth(1, Rf) =:= Entry) orelse
                                                (not maps:is_key(al_nth(1, Rt), Bidx)) orelse
                                                (not maps:is_key(al_nth(1, Rf), Bidx))) of
                                                true -> fail;
                                                false -> xa_be_leaf_ub_scan_blks(
                                                    Blks,
                                                    Bidx,
                                                    Entry,
                                                    [maps:get(al_nth(1, Rt), Bidx, nil) | al_cons(maps:get(al_nth(1, Rf), Bidx, nil), al_cdr(Wl))],
                                                    Vis1,
                                                    Folded,
                                                    St1
                                                )
                                            end
                                        end
                                    end;
                                    false -> fail
                                end
                            end
                        end
                end
            end
    end.

%% Verify that every recognized `l.alloc` candidate in `al` reached its `'tagged` state.
xa_be_leaf_ub_allocs_ok_p(Ks, Al) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case (al_nth(0, maps:get(al_car(Ks), Al, nil)) =:= tagged) of
            true -> xa_be_leaf_ub_allocs_ok_p(al_cdr(Ks), Al);
            false -> nil
        end
    end.

%% Collect non-entry reachable block parameters and incoming edges `(target . args)` from folded terminators.
xa_be_leaf_ub_edges(Blks, B, Nb, Vis, Folded, Edges, Bpm, Pns) ->
    case (B >= Nb) of
        true -> [Edges, Bpm, Pns];
        false -> case (not maps:is_key(B, Vis)) of
            true -> xa_be_leaf_ub_edges(Blks, al_wrap((B + 1)), Nb, Vis, Folded, Edges, Bpm, Pns);
            false -> Blk = xa_air_v_blk_at(Blks, B),
            Bps = case (B =:= 0) of
                true -> nil;
                false -> xa_air_blk_params(Blk)
            end,
            Bnames = xa_be_x64_leaf_names(Bps, nil),
            Bpm1 = case (B =:= 0) of
                true -> Bpm;
                false -> al_put(Bpm, xa_air_blk_name(Blk), Bnames)
            end,
            Pns1 = xa_rev_prepend(Bnames, Pns),
            Tm = case maps:is_key(B, Folded) of
                true -> maps:get(B, Folded, nil);
                false -> xa_air_blk_term(Blk)
            end,
            Top = al_str(xa_air_term_op(Tm)),
            Ta = xa_air_term_args(Tm),
            E1 = case (Top =:= "jump") of
                true -> al_cons(al_cons(al_nth(1, al_car(Ta)), al_nth(2, al_car(Ta))), Edges);
                false -> case (Top =:= "br") of
                    true -> [al_cons(al_nth(1, al_nth(1, Ta)), al_nth(2, al_nth(1, Ta))) | al_cons(al_cons(al_nth(1, al_nth(2, Ta)), al_nth(2, al_nth(2, Ta))), Edges)];
                    false -> Edges
                end
            end,
            xa_be_leaf_ub_edges(Blks, al_wrap((B + 1)), Nb, Vis, Folded, E1, Bpm1, Pns1)
        end
    end.

%% Promote non-entry reachable `val` block parameters whose every incoming edge passes an `f64-val`, returning
%% `(f64-val-updated . f64-bparams-map)` or `'fail` on edge mismatch.
xa_be_leaf_ub_bparams(Blks, Nb, Vis, Folded, Fv0) ->
    Er = xa_be_leaf_ub_edges(Blks, 0, Nb, Vis, Folded, nil, #{}, nil),
    Srcs = xa_be_x64_leaf_edge_srcs(al_nth(0, Er), al_nth(1, Er), #{}),
    case (Srcs =:= fail) of
        true -> fail;
        false ->
            Rules = xa_be_x64_leaf_bparam_rules(al_nth(2, Er), Srcs, nil),
            Seed = xa_be_x64_leaf_fm_init(Rules, Fv0),
            Fm = xa_be_x64_leaf_fm_fix(Rules, Seed, al_wrap((xa_list_len(Rules) + 1))),
            case (Fm =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_bparam_collect(al_nth(2, Er), Fm, Fv0, #{})
            end
    end.

%% Add surviving promoted `f64` block parameters from `pns` into `(fv . fbp)`.
xa_be_leaf_ub_bparam_collect(Pns, Fm, Fv, Fbp) ->
    case (Pns =:= nil orelse Pns =:= []) of
        true -> al_cons(Fv, Fbp);
        false ->
            P = al_car(Pns),
            case ((not al_null(maps:get(P, Fm, nil))) andalso (not maps:is_key(P, Fv))) of
                true -> xa_be_leaf_ub_bparam_collect(al_cdr(Pns), Fm, al_put(Fv, P, P), al_put(Fbp, P, true));
                false -> xa_be_leaf_ub_bparam_collect(al_cdr(Pns), Fm, Fv, Fbp)
            end
    end.

%% Rewrite a single AIR operand, substituting `(var v)` through `fs` (and `fv` when `unbox-p` is true).
xa_be_leaf_ub_rw_op(O, Fv, Fs, UnboxP) ->
    case al_truthy(xa_be_leaf_op_var_p(O)) of
        true ->
            V = al_nth(1, O),
            V1 = case (al_truthy(UnboxP) andalso maps:is_key(V, Fv)) of
                true -> maps:get(V, Fv, nil);
                false -> V
            end,
            [var, xa_be_leaf_ub_resolve(V1, Fs, 32)];
        false -> O
    end.

%% Rewrite an instruction's operand list through `fs`.
xa_be_leaf_ub_rw_ops(Os, Fv, Fs, Acc) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_ub_rw_ops(al_cdr(Os), Fv, Fs, al_cons(xa_be_leaf_ub_rw_op(al_car(Os), Fv, Fs, nil), Acc))
    end.

%% Rewrite edge argument operands against target block parameter names `pns`, unboxing promoted `f64` params.
xa_be_leaf_ub_rw_eargs(Pns, Args, Fv, Fs, Fbp, Acc) ->
    case ((Pns =:= nil orelse Pns =:= []) orelse (Args =:= nil orelse Args =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_rw_eargs(
                al_cdr(Pns),
                al_cdr(Args),
                Fv,
                Fs,
                Fbp,
                al_cons(xa_be_leaf_ub_rw_op(al_car(Args), Fv, Fs, maps:is_key(al_car(Pns), Fbp)), Acc)
            )
    end.

%% Rewrite a block reference `(blk-ref name args)`.
xa_be_leaf_ub_rw_bref(Br, Bpm, Fv, Fs, Fbp) ->
    Bn = al_nth(1, Br),
    ['blk-ref', Bn, xa_be_leaf_ub_rw_eargs(maps:get(Bn, Bpm, nil), al_nth(2, Br), Fv, Fs, Fbp, nil)].

%% Rewrite one block's terminator, unboxing `ret` operands when `ret-f64-p` is set.
xa_be_leaf_ub_rw_term(Tm, Bpm, Fv, Fs, Fbp, RetF64P) ->
    Top = al_str(xa_air_term_op(Tm)),
    Ta = xa_air_term_args(Tm),
    case (Top =:= "ret") of
        true -> xa_air_mk_term(
            "ret",
            [xa_be_leaf_ub_rw_op(al_car(Ta), Fv, Fs, RetF64P)],
            xa_air_term_src(Tm),
            xa_air_term_attrs(Tm)
        );
        false -> case (Top =:= "jump") of
            true -> xa_air_mk_term(
                "jump",
                [xa_be_leaf_ub_rw_bref(al_car(Ta), Bpm, Fv, Fs, Fbp)],
                xa_air_term_src(Tm),
                xa_air_term_attrs(Tm)
            );
            false -> case (Top =:= "br") of
                true -> xa_air_mk_term(
                    "br",
                    [
                        xa_be_leaf_ub_rw_op(al_car(Ta), Fv, Fs, nil),
                        xa_be_leaf_ub_rw_bref(al_nth(1, Ta), Bpm, Fv, Fs, Fbp),
                        xa_be_leaf_ub_rw_bref(al_nth(2, Ta), Bpm, Fv, Fs, Fbp)
                    ],
                    xa_air_term_src(Tm),
                    xa_air_term_attrs(Tm)
                );
                false -> Tm
            end
        end
    end.

%% Rewrite parameter list `ps`, changing parameter types to `"f64"` for every name in `fmap`.
xa_be_leaf_ub_rw_params(Ps, Fmap, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            Pn = xa_air_v_param_name(P),
            xa_be_leaf_ub_rw_params(
                al_cdr(Ps),
                Fmap,
                al_cons(case maps:is_key(Pn, Fmap) of
                    true -> [Pn, "f64", nil];
                    false -> [Pn, xa_air_v_param_type(P), nil]
                end, Acc)
            )
    end.

%% Rewrite block instructions `insts[i..n)`, dropping unboxed/boxed/guard defs and rewriting `select-f64`.
xa_be_leaf_ub_rw_insts(Insts, I, N, Dd, Sf, Fv, Fs, Al, Acc) ->
    case (I >= N) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            Args = xa_air_inst_args(Ins),
            case (al_truthy(D0) andalso maps:is_key(D0, Dd)) of
                true -> xa_be_leaf_ub_rw_insts(Insts, al_wrap((I + 1)), N, Dd, Sf, Fv, Fs, Al, Acc);
                false -> case ((Op =:= "l.store") andalso
                    (xa_list_len(Args) >= 4) andalso
                    al_truthy(xa_be_leaf_op_var_p(al_nth(1, Args))) andalso
                    maps:is_key(al_nth(1, al_nth(1, Args)), Al)) of
                    true -> xa_be_leaf_ub_rw_insts(Insts, al_wrap((I + 1)), N, Dd, Sf, Fv, Fs, Al, Acc);
                    false -> case (al_truthy(D0) andalso maps:is_key(D0, Sf)) of
                        true -> Se = maps:get(D0, Sf, nil),
                        xa_be_leaf_ub_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Dd,
                            Sf,
                            Fv,
                            Fs,
                            Al,
                            al_cons(xa_air_mk_inst(
                                [[D0, "f64"]],
                                "l.select",
                                [
                                    xa_be_leaf_ub_rw_op(al_nth(0, Se), Fv, Fs, nil),
                                    [var, xa_be_leaf_ub_resolve(al_nth(1, Se), Fs, 32)],
                                    [var, xa_be_leaf_ub_resolve(al_nth(2, Se), Fs, 32)]
                                ],
                                nil,
                                xa_air_inst_src(Ins),
                                nil
                            ), Acc)
                        );
                        false -> xa_be_leaf_ub_rw_insts(
                            Insts,
                            al_wrap((I + 1)),
                            N,
                            Dd,
                            Sf,
                            Fv,
                            Fs,
                            Al,
                            al_cons(xa_air_mk_inst(
                                Dsts,
                                Op,
                                xa_be_leaf_ub_rw_ops(Args, Fv, Fs, nil),
                                xa_air_inst_facts(Ins),
                                xa_air_inst_src(Ins),
                                xa_air_inst_attrs(Ins)
                            ), Acc)
                        )
                    end
                end
            end
    end.

%% Rewrite all reachable blocks `b..nb-1` into a list of clean AIR-L blocks.
xa_be_leaf_ub_rw_blks(Blks, B, Nb, Vis, Folded, Bpm, Fp, Fbp, Fv, Fs, Dd, Sf, Al, RetF64P, Acc) ->
    case (B >= Nb) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false -> case (not maps:is_key(B, Vis)) of
            true -> xa_be_leaf_ub_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vis,
                Folded,
                Bpm,
                Fp,
                Fbp,
                Fv,
                Fs,
                Dd,
                Sf,
                Al,
                RetF64P,
                Acc
            );
            false -> Blk = xa_air_v_blk_at(Blks, B),
            Tm0 = case maps:is_key(B, Folded) of
                true -> maps:get(B, Folded, nil);
                false -> xa_air_blk_term(Blk)
            end,
            Bps = xa_be_leaf_ub_rw_params(
                xa_air_blk_params(Blk),
                case (B =:= 0) of
                    true -> Fp;
                    false -> Fbp
                end,
                nil
            ),
            Insts = xa_be_leaf_ub_rw_insts(
                xa_air_blk_insts(Blk),
                0,
                xa_air_v_ninsts(xa_air_blk_insts(Blk)),
                Dd,
                Sf,
                Fv,
                Fs,
                Al,
                nil
            ),
            Tm = xa_be_leaf_ub_rw_term(Tm0, Bpm, Fv, Fs, Fbp, RetF64P),
            xa_be_leaf_ub_rw_blks(
                Blks,
                al_wrap((B + 1)),
                Nb,
                Vis,
                Folded,
                Bpm,
                Fp,
                Fbp,
                Fv,
                Fs,
                Dd,
                Sf,
                Al,
                RetF64P,
                al_cons(xa_air_mk_blk(-1, xa_air_blk_name(Blk), Bps, Insts, Tm, nil), Acc)
            )
        end
    end.

%% Check that two AIR parameter lists match in length, SSA names, and declared types.
xa_be_leaf_ub_params_match_p(Ps1, Ps2) ->
    case ((Ps1 =:= nil orelse Ps1 =:= []) andalso (Ps2 =:= nil orelse Ps2 =:= [])) of
        true -> true;
        false -> case ((Ps1 =:= nil orelse Ps1 =:= []) orelse (Ps2 =:= nil orelse Ps2 =:= [])) of
            true -> nil;
            false -> case ((xa_air_v_param_name(al_car(Ps1)) =:= xa_air_v_param_name(al_car(Ps2))) andalso
                (al_str(xa_air_v_param_type(al_car(Ps1))) =:= al_str(xa_air_v_param_type(al_car(Ps2))))) of
                true -> xa_be_leaf_ub_params_match_p(al_cdr(Ps1), al_cdr(Ps2));
                false -> nil
            end
        end
    end.

%% Check that rewritten entry AIR params `fps` match FFI `params` (`"f64"` iff FFI `"f64"`, else `"val"`).
xa_be_leaf_ub_params_ffi_ok_p(Fps, Params) ->
    case ((Fps =:= nil orelse Fps =:= []) andalso (Params =:= nil orelse Params =:= [])) of
        true -> true;
        false -> case ((Fps =:= nil orelse Fps =:= []) orelse (Params =:= nil orelse Params =:= [])) of
            true -> nil;
            false -> case al_truthy(begin
                Want = case (xa_be_x64_param_fty(al_car(Params)) =:= "f64") of
                    true -> "f64";
                    false -> "val"
                end,
                (al_str(xa_air_v_param_type(al_car(Fps))) =:= Want)
            end) of
                true -> xa_be_leaf_ub_params_ffi_ok_p(al_cdr(Fps), al_cdr(Params));
                false -> nil
            end
        end
    end.

%% Add block parameter or instruction destination SSA names to `vt` (`name -> 'f64 | 'non-f64`), rejecting dupes/`f32`.
xa_be_leaf_ub_add_vtype(Ps, Vt) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> Vt;
        false ->
            Nm = xa_air_v_dst_name(al_car(Ps)),
            Ty = al_str(xa_air_v_dst_type(al_car(Ps))),
            case ((Nm =:= nil orelse Nm =:= []) orelse maps:is_key(Nm, Vt) orelse (Ty =:= "f32")) of
                true -> fail;
                false ->
                    xa_be_leaf_ub_add_vtype(
                        al_cdr(Ps),
                        al_put(Vt, Nm, case (Ty =:= "f64") of
                            true -> f64;
                            false -> 'non-f64'
                        end)
                    )
            end
    end.

%% Collect `'f64 | 'non-f64` kinds for block parameter list `ps` in order.
xa_be_leaf_ub_param_kinds(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_be_leaf_ub_param_kinds(
                al_cdr(Ps),
                al_cons(case (al_str(xa_air_v_param_type(al_car(Ps))) =:= "f64") of
                    true -> f64;
                    false -> 'non-f64'
                end, Acc)
            )
    end.

%% Collect exact AIR type strings for block parameter list `ps` in order.
xa_be_leaf_ub_param_tys(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_be_leaf_ub_param_tys(al_cdr(Ps), al_cons(al_str(xa_air_v_param_type(al_car(Ps))), Acc))
    end.

%% Record all single-dst instruction outputs of `insts[i..n)` into `vt`, failing on multi-dst/0-dst/duplicates.
xa_be_leaf_ub_vt_insts(Insts, I, N, Vt) ->
    case (I >= N) of
        true -> Vt;
        false ->
            Dsts = xa_air_inst_dsts(xa_air_v_inst_at(Insts, I)),
            Vt1 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_be_leaf_ub_add_vtype(Dsts, Vt);
                false -> fail
            end,
            case (Vt1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_vt_insts(Insts, al_wrap((I + 1)), N, Vt1)
            end
    end.

%% Build `(vtype bpt bpty)` from every block param and instruction dst of rewritten `lfn`, or `'fail`.
xa_be_leaf_ub_build_vt(Blks, B, Nb, Entry, Vt, Bpt, Bpty) ->
    case (B >= Nb) of
        true -> [Vt, Bpt, Bpty];
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bnm = xa_air_blk_name(Blk),
            Bps = xa_air_blk_params(Blk),
            Dup = ((B > 0) andalso (maps:is_key(Bnm, Bpt) orelse (Bnm =:= Entry))),
            Vt1 = case al_truthy(Dup) of
                true -> fail;
                false -> xa_be_leaf_ub_add_vtype(Bps, Vt)
            end,
            Insts = xa_air_blk_insts(Blk),
            Vt2 = case (Vt1 =:= fail) of
                true -> fail;
                false -> xa_be_leaf_ub_vt_insts(Insts, 0, xa_air_v_ninsts(Insts), Vt1)
            end,
            case (Vt2 =:= fail) of
                true -> fail;
                false ->
                    xa_be_leaf_ub_build_vt(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Entry,
                        Vt2,
                        case (B =:= 0) of
                            true -> Bpt;
                            false -> al_put(Bpt, Bnm, xa_be_leaf_ub_param_kinds(Bps, nil))
                        end,
                        case (B =:= 0) of
                            true -> Bpty;
                            false -> al_put(Bpty, Bnm, xa_be_leaf_ub_param_tys(Bps, nil))
                        end
                    )
            end
    end.

%% Classify AIR operand `o` via `vt` as `'f64`, `'non-f64`, `'meta`, or `'bad` (undefined var or disallowed literal).
xa_be_leaf_ub_op_kind(O, Vt) ->
    case (not (is_list(O) andalso O =/= [])) of
        true -> bad;
        false ->
            Tag = al_car(O),
            case (Tag =:= var) of
                true -> case (al_pairp(al_cdr(O)) andalso is_list(al_nth(1, O)) andalso maps:is_key(al_nth(1, O), Vt)) of
                    true -> maps:get(al_nth(1, O), Vt, nil);
                    false -> bad
                end;
                false -> case (Tag =:= 'imm-f') of
                    true -> f64;
                    false -> case ((Tag =:= 'imm-i') orelse (Tag =:= 'imm-nil') orelse (Tag =:= 'imm-t')) of
                        true -> 'non-f64';
                        false -> case ((Tag =:= 'imm-type') orelse (Tag =:= 'imm-sym') orelse (Tag =:= 'imm-fact')) of
                            true -> meta;
                            false -> bad
                        end
                    end
                end
            end
    end.

%% Return the exact AIR type string of operand `o` from `valtbl`, or `""` when unknown.
xa_be_leaf_ub_op_ty_str(O, Valtbl) ->
    Ty = xa_air_v_op_type(O, Valtbl),
    case (Ty =:= nil orelse Ty =:= []) of
        true -> "";
        false -> al_str(Ty)
    end.

%% Verify that every operand in `os` is `'non-f64` with a raw integer (or optionally `ptr`) AIR type.
xa_be_leaf_ub_all_raw_int_p(Os, Vt, Valtbl, AllowPtrP) ->
    case (Os =:= nil orelse Os =:= []) of
        true -> true;
        false -> case ((xa_be_leaf_ub_op_kind(al_car(Os), Vt) =:= 'non-f64') andalso
            al_truthy(begin
                Ty = xa_be_leaf_ub_op_ty_str(al_car(Os), Valtbl),
                case xa_air_v_raw_int_type_p(Ty) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(AllowPtrP) of true -> (Ty =:= "ptr"); false -> nil end
                end
            end)) of
            true -> xa_be_leaf_ub_all_raw_int_p(al_cdr(Os), Vt, Valtbl, AllowPtrP);
            false -> nil
        end
    end.

%% Verify exact arity and `'f64`/exact-type parity of edge arguments `args` against target param kinds `ks` and `tys`.
xa_be_leaf_ub_eargs_ok_p(Args, Ks, Tys, Vt, Valtbl) ->
    case ((Args =:= nil orelse Args =:= []) andalso
        (Ks =:= nil orelse Ks =:= []) andalso
        (Tys =:= nil orelse Tys =:= [])) of
        true -> true;
        false -> case ((Args =:= nil orelse Args =:= []) orelse
            (Ks =:= nil orelse Ks =:= []) orelse
            (Tys =:= nil orelse Tys =:= [])) of
            true -> nil;
            false -> case ((xa_be_leaf_ub_op_kind(al_car(Args), Vt) =:= al_car(Ks)) andalso
                (xa_be_leaf_ub_op_ty_str(al_car(Args), Valtbl) =:= al_car(Tys))) of
                true -> xa_be_leaf_ub_eargs_ok_p(al_cdr(Args), al_cdr(Ks), al_cdr(Tys), Vt, Valtbl);
                false -> nil
            end
        end
    end.

%% Verify one block-ref terminator edge `(blk-ref tgt args)` against target block parameter signatures.
xa_be_leaf_ub_edge_ok_p(Br, Entry, Bpt, Bpty, Vt, Valtbl) ->
    case al_truthy(xa_be_x64_leaf_bref_p(Br)) of
        true ->
            begin
                Tgt = al_nth(1, Br),
                case (not (Tgt =:= Entry)) of
                    true ->
                        case maps:is_key(Tgt, Bpt) of
                            true ->
                                xa_be_leaf_ub_eargs_ok_p(
                                    al_nth(2, Br),
                                    maps:get(Tgt, Bpt, nil),
                                    maps:get(Tgt, Bpty, nil),
                                    Vt,
                                    Valtbl
                                );
                            false -> nil
                        end;
                    false -> nil
                end
            end;
        false -> nil
    end.

%% Strictly type-check one rewritten leaf instruction (destination + every operand) against `vt` and `valtbl`.
xa_be_leaf_ub_v_inst_p(Ins, Vt, Valtbl) ->
    Op = al_str(xa_air_inst_op(Ins)),
    Args = xa_air_inst_args(Ins),
    Nargs = xa_list_len(Args),
    Dsts = xa_air_inst_dsts(Ins),
    Dty = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
        true -> al_str(xa_air_v_dst_type(al_car(Dsts)));
        false -> ""
    end,
    A0 = case (is_list(Args) andalso Args =/= []) of
        true -> al_car(Args);
        false -> nil
    end,
    A1 = case (Nargs >= 2) of
        true -> al_nth(1, Args);
        false -> nil
    end,
    case al_truthy(xa_be_leaf_ub_op_ok_p(Op)) of
        true ->
            case (al_len(Dty) > 0) of
                true ->
                    case (Op =:= "h.const") of
                        true -> ((Dty =:= "val") andalso
                            (Nargs =:= 1) andalso
                            (is_list(A0) andalso A0 =/= []) andalso
                            ((al_car(A0) =:= 'imm-i') orelse (al_car(A0) =:= 'imm-nil') orelse (al_car(A0) =:= 'imm-t')));
                        false -> case (Op =:= "h.refine") of
                            true -> ((Dty =:= "val") andalso
                                (Nargs =:= 2) andalso
                                (xa_be_leaf_ub_op_kind(A0, Vt) =:= 'non-f64') andalso
                                (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "val") andalso
                                (is_list(A1) andalso A1 =/= []) andalso
                                (al_car(A1) =:= 'imm-fact'));
                            false -> case (Op =:= "l.val.bits") of
                                true -> ((Dty =:= "i64") andalso
                                    (Nargs =:= 1) andalso
                                    (xa_be_leaf_ub_op_kind(A0, Vt) =:= 'non-f64') andalso
                                    (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "val"));
                                false -> case (Op =:= "l.fix.word") of
                                    true -> ((Dty =:= "val") andalso
                                        (Nargs =:= 1) andalso
                                        (xa_be_leaf_ub_op_kind(A0, Vt) =:= 'non-f64') andalso
                                        (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "i64"));
                                    false -> case (Op =:= "l.select") of
                                        true -> case (Nargs =:= 3) of
                                            true ->
                                                case (not (Dty =:= "f32")) of
                                                    true ->
                                                        case (xa_be_leaf_ub_op_kind(A0, Vt) =:= 'non-f64') of
                                                            true ->
                                                                case (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "b1") of
                                                                    true ->
                                                                        begin
                                                                            A2 = al_nth(2, Args),
                                                                            Wk = case (Dty =:= "f64") of
                                                                                true -> f64;
                                                                                false -> 'non-f64'
                                                                            end,
                                                                            ((xa_be_leaf_ub_op_kind(A1, Vt) =:= Wk) andalso
                                                                                (xa_be_leaf_ub_op_kind(A2, Vt) =:= Wk) andalso
                                                                                (xa_be_leaf_ub_op_ty_str(A1, Valtbl) =:= Dty) andalso
                                                                                (xa_be_leaf_ub_op_ty_str(A2, Valtbl) =:= Dty))
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                            false -> nil
                                                        end;
                                                    false -> nil
                                                end;
                                            false -> nil
                                        end;
                                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.fadd", "l.fsub", "l.fmul", "l.fdiv", "l.fmin", "l.fmax"])) of
                                            true -> ((Dty =:= "f64") andalso
                                                (Nargs =:= 2) andalso
                                                (xa_be_leaf_ub_op_kind(A0, Vt) =:= f64) andalso
                                                (xa_be_leaf_ub_op_kind(A1, Vt) =:= f64) andalso
                                                (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "f64") andalso
                                                (xa_be_leaf_ub_op_ty_str(A1, Valtbl) =:= "f64"));
                                            false -> case (Op =:= "l.fsqrt") of
                                                true -> ((Dty =:= "f64") andalso
                                                    (Nargs =:= 1) andalso
                                                    (xa_be_leaf_ub_op_kind(A0, Vt) =:= f64) andalso
                                                    (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "f64"));
                                                false -> case (Op =:= "l.fcmp") of
                                                    true -> Rem = case ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(A0) =:= 'imm-sym')) of
                                                        true -> al_cdr(Args);
                                                        false -> Args
                                                    end,
                                                    ((Dty =:= "b1") andalso
                                                        (xa_list_len(Rem) =:= 2) andalso
                                                        (xa_be_leaf_ub_op_kind(al_nth(0, Rem), Vt) =:= f64) andalso
                                                        (xa_be_leaf_ub_op_kind(al_nth(1, Rem), Vt) =:= f64) andalso
                                                        (xa_be_leaf_ub_op_ty_str(al_nth(0, Rem), Valtbl) =:= "f64") andalso
                                                        (xa_be_leaf_ub_op_ty_str(al_nth(1, Rem), Valtbl) =:= "f64"));
                                                    false -> case (Op =:= "l.cvt.f64.i64") of
                                                        true -> ((Dty =:= "f64") andalso
                                                            (Nargs =:= 1) andalso
                                                            (xa_be_leaf_ub_op_kind(A0, Vt) =:= 'non-f64') andalso
                                                            (xa_be_leaf_ub_op_ty_str(A0, Valtbl) =:= "i64"));
                                                        false -> case (Op =:= "l.bitcast") of
                                                            true -> case ((Dty =:= "f64") orelse (Dty =:= "i64")) of
                                                                true ->
                                                                    case (Nargs =:= 2) of
                                                                        true ->
                                                                            case al_truthy(xa_be_leaf_op_ty_p(A0, Dty)) of
                                                                                true ->
                                                                                    begin
                                                                                        K1 = xa_be_leaf_ub_op_kind(A1, Vt),
                                                                                        T1 = xa_be_leaf_ub_op_ty_str(A1, Valtbl),
                                                                                        (((K1 =:= f64) orelse (K1 =:= 'non-f64')) andalso ((T1 =:= "f64") orelse (T1 =:= "i64")))
                                                                                    end;
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, ["l.zext", "l.sext", "l.trunc"])) of
                                                                true -> HasTy = ((is_list(Args) andalso Args =/= []) andalso (xa_air_v_op_tag(A0) =:= 'imm-type')),
                                                                Src = case al_truthy(HasTy) of
                                                                    true -> A1;
                                                                    false -> A0
                                                                end,
                                                                St = xa_be_leaf_ub_op_ty_str(Src, Valtbl),
                                                                case al_truthy(xa_air_v_raw_int_type_p(Dty)) of
                                                                    true ->
                                                                        case al_truthy(case al_truthy(HasTy) of
                                                                            true -> case (Nargs =:= 2) of true -> xa_be_leaf_op_ty_p(A0, Dty); false -> nil end;
                                                                            false -> (Nargs =:= 1)
                                                                        end) of
                                                                            true ->
                                                                                case (xa_be_leaf_ub_op_kind(Src, Vt) =:= 'non-f64') of
                                                                                    true ->
                                                                                        case xa_air_v_raw_int_type_p(St) of
                                                                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                                            _ ->
                                                                                                ((Op =:= "l.zext") andalso (St =:= "b1"))
                                                                                        end;
                                                                                    false -> nil
                                                                                end;
                                                                            false -> nil
                                                                        end;
                                                                    false -> nil
                                                                end;
                                                                false -> case al_truthy(xa_be_x64_leaf_in_p(
                                                                    Op,
                                                                    ["l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"]
                                                                )) of
                                                                    true -> case (Dty =:= "b1") of
                                                                        true ->
                                                                            case (Nargs =:= 2) of
                                                                                true ->
                                                                                    xa_be_leaf_ub_all_raw_int_p(Args, Vt, Valtbl, true);
                                                                                false -> nil
                                                                            end;
                                                                        false -> nil
                                                                    end;
                                                                    false -> case al_truthy(xa_air_v_raw_int_type_p(Dty)) of
                                                                        true ->
                                                                            case (Nargs >= 1) of
                                                                                true ->
                                                                                    xa_be_leaf_ub_all_raw_int_p(Args, Vt, Valtbl, nil);
                                                                                false -> nil
                                                                            end;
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Verify all instructions `i..n-1` of one rewritten leaf block, also collecting fixnum rules onto `rules`.
xa_be_leaf_ub_v_insts(Insts, I, N, Vt, Valtbl, Rules) ->
    case (I >= N) of
        true -> Rules;
        false ->
            Ins = xa_air_v_inst_at(Insts, I),
            Dsts = xa_air_inst_dsts(Ins),
            D0 = case ((is_list(Dsts) andalso Dsts =/= []) andalso al_null(al_cdr(Dsts))) of
                true -> xa_air_v_dst_name(al_car(Dsts));
                false -> nil
            end,
            case (not al_truthy(xa_be_leaf_ub_v_inst_p(Ins, Vt, Valtbl))) of
                true -> fail;
                false ->
                    xa_be_leaf_ub_v_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        Vt,
                        Valtbl,
                        xa_be_x64_leaf_inst_rule(al_str(xa_air_inst_op(Ins)), xa_air_inst_args(Ins), D0, Rules)
                    )
            end
    end.

%% Independently verify every block, instruction, terminator, and edge of rewritten `lfn` against `vt`/`bpt`/`bpty`.
xa_be_leaf_ub_verify_blks(Blks, B, Nb, Entry, Vt, Bpt, Bpty, Valtbl, RetAirTy, Rules, Edges, Rets, Bpm, Pns) ->
    case (B >= Nb) of
        true -> [Rules, Edges, Rets, Bpm, Pns];
        false ->
            Blk = xa_air_v_blk_at(Blks, B),
            Bps = case (B =:= 0) of
                true -> nil;
                false -> xa_air_blk_params(Blk)
            end,
            Bnames = xa_be_x64_leaf_names(Bps, nil),
            Bpm1 = case (B =:= 0) of
                true -> Bpm;
                false -> al_put(Bpm, xa_air_blk_name(Blk), Bnames)
            end,
            Pns1 = xa_rev_prepend(Bnames, Pns),
            Insts = xa_air_blk_insts(Blk),
            R1 = xa_be_leaf_ub_v_insts(Insts, 0, xa_air_v_ninsts(Insts), Vt, Valtbl, Rules),
            Tm = xa_air_blk_term(Blk),
            Top = al_str(xa_air_term_op(Tm)),
            Ta = xa_air_term_args(Tm),
            RetK = case (RetAirTy =:= "f64") of
                true -> f64;
                false -> 'non-f64'
            end,
            case (R1 =:= fail) of
                true -> fail;
                false -> case ((Top =:= "ret") andalso
                    (xa_list_len(Ta) =:= 1) andalso
                    (al_truthy(xa_be_leaf_op_var_p(al_car(Ta))) orelse
                        ((RetAirTy =:= "f64") andalso al_pairp(al_car(Ta)) andalso (al_car(al_car(Ta)) =:= 'imm-f'))) andalso
                    (xa_be_leaf_ub_op_kind(al_car(Ta), Vt) =:= RetK) andalso
                    (xa_be_leaf_ub_op_ty_str(al_car(Ta), Valtbl) =:= RetAirTy)) of
                    true -> xa_be_leaf_ub_verify_blks(
                        Blks,
                        al_wrap((B + 1)),
                        Nb,
                        Entry,
                        Vt,
                        Bpt,
                        Bpty,
                        Valtbl,
                        RetAirTy,
                        R1,
                        Edges,
                        al_cons(al_car(Ta), Rets),
                        Bpm1,
                        Pns1
                    );
                    false -> case ((Top =:= "jump") andalso
                        (xa_list_len(Ta) =:= 1) andalso
                        al_truthy(xa_be_leaf_ub_edge_ok_p(al_car(Ta), Entry, Bpt, Bpty, Vt, Valtbl))) of
                        true -> xa_be_leaf_ub_verify_blks(
                            Blks,
                            al_wrap((B + 1)),
                            Nb,
                            Entry,
                            Vt,
                            Bpt,
                            Bpty,
                            Valtbl,
                            RetAirTy,
                            R1,
                            al_cons(al_cons(al_nth(1, al_car(Ta)), al_nth(2, al_car(Ta))), Edges),
                            Rets,
                            Bpm1,
                            Pns1
                        );
                        false -> case ((Top =:= "br") andalso
                            (xa_list_len(Ta) =:= 3) andalso
                            (xa_be_leaf_ub_op_kind(al_car(Ta), Vt) =:= 'non-f64') andalso
                            (xa_be_leaf_ub_op_ty_str(al_car(Ta), Valtbl) =:= "b1") andalso
                            al_truthy(xa_be_leaf_ub_edge_ok_p(al_nth(1, Ta), Entry, Bpt, Bpty, Vt, Valtbl)) andalso
                            al_truthy(xa_be_leaf_ub_edge_ok_p(al_nth(2, Ta), Entry, Bpt, Bpty, Vt, Valtbl))) of
                            true -> xa_be_leaf_ub_verify_blks(
                                Blks,
                                al_wrap((B + 1)),
                                Nb,
                                Entry,
                                Vt,
                                Bpt,
                                Bpty,
                                Valtbl,
                                RetAirTy,
                                R1,
                                [al_cons(al_nth(1, al_nth(1, Ta)), al_nth(2, al_nth(1, Ta))) | al_cons(al_cons(al_nth(1, al_nth(2, Ta)), al_nth(2, al_nth(2, Ta))), Edges)],
                                Rets,
                                Bpm1,
                                Pns1
                            );
                            false -> fail
                        end
                    end
                end
            end
    end.

%% Independently verify rewritten leaf AIR-L function `lfn` against FFI `params` and `ret-ty` (fail-closed on any type mismatch).
xa_be_leaf_ub_verify_fn(Lfn, Params, RetTy, RetAirTy) ->
    Blks = xa_air_fn_blocks(Lfn),
    Nb = xa_air_v_nblks(Blks),
    Valtbl = xa_air_fn_valtbl(Lfn),
    Fps = xa_air_fn_params(Lfn),
    B0 = case (Nb > 0) of
        true -> xa_air_v_blk_at(Blks, 0);
        false -> nil
    end,
    Vtr = case ((B0 =:= nil orelse B0 =:= []) orelse
        (not al_truthy(xa_be_leaf_ub_params_match_p(Fps, xa_air_blk_params(B0)))) orelse
        (not al_truthy(xa_be_leaf_ub_params_ffi_ok_p(Fps, Params)))) of
        true -> fail;
        false -> xa_be_leaf_ub_build_vt(Blks, 0, Nb, xa_air_blk_name(B0), #{}, #{}, #{})
    end,
    Vr = case (Vtr =:= fail) of
        true -> fail;
        false ->
            xa_be_leaf_ub_verify_blks(
                Blks,
                0,
                Nb,
                xa_air_blk_name(B0),
                al_nth(0, Vtr),
                al_nth(1, Vtr),
                al_nth(2, Vtr),
                Valtbl,
                RetAirTy,
                xa_be_x64_leaf_param_rules(Fps, Params, nil),
                nil,
                nil,
                #{},
                nil
            )
    end,
    case ((Vr =:= fail) orelse al_null(al_nth(2, Vr))) of
        true -> nil;
        false ->
            Srcs = xa_be_x64_leaf_edge_srcs(al_nth(1, Vr), al_nth(3, Vr), #{}),
            case (Srcs =:= fail) of
                true -> nil;
                false -> case ((RetTy =:= "i64") orelse (RetTy =:= "int")) of
                    true -> Rules = xa_be_x64_leaf_bparam_rules(al_nth(4, Vr), Srcs, al_nth(0, Vr)),
                    Fm = xa_be_x64_leaf_fm_fix(Rules, xa_be_x64_leaf_fm_init(Rules, #{}), al_wrap((xa_list_len(Rules) + 1))),
                    case (not (Fm =:= fail)) of
                        true ->
                            xa_be_x64_leaf_all_fix_p(al_nth(2, Vr), Fm);
                        false -> nil
                    end;
                    false -> true
                end
            end
    end.

%% Check whether `ret` values across reachable blocks `vis` are all unboxed `f64` (for `void` returning `f64`).
xa_be_leaf_ub_rets_f64_p(Blks, B, Nb, Vis, Fv) ->
    case (B >= Nb) of
        true -> true;
        false -> case (not maps:is_key(B, Vis)) of
            true -> xa_be_leaf_ub_rets_f64_p(Blks, al_wrap((B + 1)), Nb, Vis, Fv);
            false -> Tm = xa_air_blk_term(xa_air_v_blk_at(Blks, B)),
            case (al_str(xa_air_term_op(Tm)) =:= "ret") of
                true ->
                    A0 = al_car(xa_air_term_args(Tm)),
                    case al_truthy(xa_be_leaf_op_var_p(A0)) of
                        true ->
                            case maps:is_key(al_nth(1, A0), Fv) of
                                true ->
                                    xa_be_leaf_ub_rets_f64_p(Blks, al_wrap((B + 1)), Nb, Vis, Fv);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> xa_be_leaf_ub_rets_f64_p(Blks, al_wrap((B + 1)), Nb, Vis, Fv)
            end
        end
    end.

%% Unbox an `export-c` AIR-L function `fn` with scalar `f64`/int/bool FFI signature `(params, ret-ty)` into a pure
%% register-only AIR-L leaf function (unboxed `f64` params/returns, dead entry guards folded, `f64` boxes eliminated),
%% returning the rebuilt verified AIR-L function or `nil` when any proof obligation fails.
xa_be_leaf_unbox_air(Fn, Params, RetTy) ->
    Fps = xa_air_fn_params(Fn),
    Rets = xa_air_fn_rets(Fn),
    Blks = xa_air_fn_blocks(Fn),
    Nb = xa_air_v_nblks(Blks),
    B0 = case (Nb > 0) of
        true -> xa_air_v_blk_at(Blks, 0);
        false -> nil
    end,
    Defs0 = xa_be_x64_leaf_add_defs(Fps, #{}),
    Ssa = case ((B0 =:= nil orelse B0 =:= []) orelse
        (Defs0 =:= fail) orelse
        (not al_truthy(xa_be_x64_leaf_all_val_p(Fps))) orelse
        (not ((is_list(Rets) andalso Rets =/= []) andalso
            al_null(al_cdr(Rets)) andalso
            al_truthy(xa_air_v_type_is_p(al_car(Rets), "val")))) orelse
        (not (xa_list_len(Fps) =:= xa_list_len(Params))) orelse
        (not (xa_be_x64_leaf_names(xa_air_blk_params(B0), nil) =:= xa_be_x64_leaf_names(Fps, nil)))) of
        true -> fail;
        false -> xa_be_leaf_ub_chk_ssa(Blks, 0, Nb, xa_air_blk_name(B0), Defs0, #{})
    end,
    case (Ssa =:= fail) of
        true -> nil;
        false ->
            Sd = xa_be_leaf_ub_seed(Fps, Params, #{}, #{}, #{}),
            St0 = al_vec([al_nth(0, Sd), al_nth(1, Sd), #{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}, #{}]),
            Sc = xa_be_leaf_ub_scan_blks(Blks, al_cdr(Ssa), xa_air_blk_name(B0), [0], #{}, #{}, St0),
            case (Sc =:= fail) of
                true -> nil;
                false ->
                    Vis = al_nth(0, Sc),
                    Folded = al_nth(1, Sc),
                    St1 = al_nth(2, Sc),
                    Al = al_at(St1, 9),
                    Bp = case al_truthy(xa_be_leaf_ub_allocs_ok_p(maps:keys(Al), Al)) of
                        true -> xa_be_leaf_ub_bparams(Blks, Nb, Vis, Folded, al_at(St1, 0));
                        false -> fail
                    end,
                    case (Bp =:= fail) of
                        true -> nil;
                        false ->
                            Fv = al_car(Bp),
                            Fbp = al_cdr(Bp),
                            Er = xa_be_leaf_ub_edges(Blks, 0, Nb, Vis, Folded, nil, #{}, nil),
                            RetF64P = case (RetTy =:= "f64") of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (RetTy =:= "void") of
                                        true ->
                                            xa_be_leaf_ub_rets_f64_p(Blks, 0, Nb, Vis, Fv);
                                        false -> nil
                                    end
                            end,
                            RetAirTy = case al_truthy(RetF64P) of
                                true -> "f64";
                                false -> "val"
                            end,
                            Nfps = xa_be_leaf_ub_rw_params(Fps, al_nth(2, Sd), nil),
                            Nblks = xa_be_leaf_ub_rw_blks(
                                Blks,
                                0,
                                Nb,
                                Vis,
                                Folded,
                                al_nth(1, Er),
                                al_nth(2, Sd),
                                Fbp,
                                Fv,
                                al_at(St1, 6),
                                al_at(St1, 7),
                                al_at(St1, 10),
                                Al,
                                RetF64P,
                                nil
                            ),
                            Fn0 = xa_air_mk_fn(xa_air_fn_name(Fn), Nfps, [RetAirTy], 0, 0, Nblks, nil, nil, nil, ["noguard"]),
                            Lfn = xa_air_opt_rebuild_fn(Fn0, Nblks),
                            case al_truthy(xa_be_leaf_ub_verify_fn(Lfn, Params, RetTy, RetAirTy)) of
                                true -> Lfn;
                                false -> nil
                            end
                    end
            end
    end.

%% SysV x86-64 volatile-only RA target for compiling register-only leaf clones (zero callee-saved registers).
xa_be_x64_leaf_ra_tgt_sysv() ->
    xa_air_ra_mk_target(
        "x86-64",
        nil,
        nil,
        ["rax", "rcx", "rdx", "rsi", "rdi", "r8", "r9", "r10"],
        [
            "xmm0",
            "xmm1",
            "xmm2",
            "xmm3",
            "xmm4",
            "xmm5",
            "xmm6",
            "xmm7",
            "xmm8",
            "xmm9",
            "xmm10",
            "xmm11",
            "xmm12",
            "xmm13",
            "xmm14"
        ],
        nil,
        ["rbx", "rbp", "rsp", "r12", "r13", "r14", "r15"],
        ["r11", "xmm15"],
        8,
        ["rdi", "rsi", "rdx", "rcx", "r8", "r9"],
        ["rax", "rdx", "rcx", "r8"]
    ).

%% Win64 x86-64 volatile-only RA target for compiling register-only leaf clones (zero rdi/rsi/rbx/rbp/r12..r15/xmm6..15).
xa_be_x64_leaf_ra_tgt_win64() ->
    xa_air_ra_mk_target(
        "x86-64",
        nil,
        nil,
        ["rax", "rcx", "rdx", "r8", "r9", "r10"],
        ["xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5"],
        nil,
        ["rbx", "rbp", "rsp", "rsi", "rdi", "r12", "r13", "r14", "r15"],
        ["r11"],
        8,
        ["rcx", "rdx", "r8", "r9"],
        ["rax", "rdx", "rcx", "r8"]
    ).

%% Check an x86-64 export-c signature against target ABI limits: Win64 <= 4 positional args, SysV <= 6 GPR + <= 8 XMM.
xa_be_x64_leaf_sig_ok_td_p(Params, RetTy, Win64P, Gi, Fi) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> xa_be_x64_leaf_in_p(RetTy, ["i64", "int", "bool", "void", "f64"]);
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> case al_truthy(case al_truthy(Win64P) of
                    true -> (al_wrap((Gi + Fi)) < 4);
                    false -> (Fi < 8)
                end) of
                    true -> xa_be_x64_leaf_sig_ok_td_p(al_cdr(Params), RetTy, Win64P, Gi, al_wrap((Fi + 1)));
                    false -> nil
                end;
                false -> case (al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) orelse (Fty =:= "bool")) of
                    true -> case al_truthy(case al_truthy(Win64P) of
                        true -> (al_wrap((Gi + Fi)) < 4);
                        false -> (Gi < 6)
                    end) of
                        true -> xa_be_x64_leaf_sig_ok_td_p(al_cdr(Params), RetTy, Win64P, al_wrap((Gi + 1)), Fi);
                        false -> nil
                    end;
                    false -> nil
                end
            end
    end.

%% Return the argument GPRs holding tagged fixnums after leaf-entry packing and tagging (skipping `f64` params).
xa_be_x64_leaf_fix_regs_td(Params, Regs, Gi, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> xa_be_x64_leaf_fix_regs_td(al_cdr(Params), Regs, Gi, Acc);
                false -> case al_truthy(xa_be_x64_leaf_int_fty_p(Fty)) of
                    true -> xa_be_x64_leaf_fix_regs_td(al_cdr(Params), Regs, al_wrap((Gi + 1)), al_cons(al_nth(Gi, Regs), Acc));
                    false -> xa_be_x64_leaf_fix_regs_td(al_cdr(Params), Regs, al_wrap((Gi + 1)), Acc)
                end
            end
    end.

%% Count `i64`/`int` parameters in `params` for 61-bit range-check bias amortization.
xa_be_x64_leaf_cnt_i64(Params, N) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> N;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            xa_be_x64_leaf_cnt_i64(
                al_cdr(Params),
                case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                    true -> al_wrap((N + 1));
                    false -> N
                end
            )
    end.

%% Range-check integer/pointer arguments into `r11` without modifying any C argument GPR or XMM register.
%% On Win64, slot `pos` is in `(rcx rdx r8 r9)`; on SysV, integer slot `gi` is in `(rdi rsi rdx rcx r8 r9)`.
xa_be_x64_leaf_chk_loop_td(Params, Pos, Gi, Win64P, UseBias, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> xa_be_x64_leaf_chk_loop_td(al_cdr(Params), al_wrap((Pos + 1)), Gi, Win64P, UseBias, Acc);
                false ->
                    Reg = case al_truthy(Win64P) of
                        true -> al_nth(Pos, [1, 2, 8, 9]);
                        false -> al_nth(Gi, [7, 6, 2, 1, 8, 9])
                    end,
                    case (al_truthy(UseBias) andalso ((Fty =:= "i64") orelse (Fty =:= "int"))) of
                        true -> _Th1 = Acc,
                        _Th2 = al_cons([148, 0, Reg, 10, 0, 0], _Th1),
                        _Th3 = al_cons([35, 0, 61], _Th2),
                        _Th4 = al_cons([25, 11, 0], _Th3),
                        xa_be_x64_leaf_chk_loop_td(
                            al_cdr(Params),
                            al_wrap((Pos + 1)),
                            al_wrap((Gi + 1)),
                            Win64P,
                            UseBias,
                            _Th4
                        );
                        false -> case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                            true -> _Th1_1 = Acc,
                            _Th2_1 = al_cons([1, 0, Reg], _Th1_1),
                            _Th3_1 = al_cons([34, 0, 3], _Th2_1),
                            _Th4_1 = al_cons([36, 0, 3], _Th3_1),
                            _Th5 = al_cons([27, 0, Reg], _Th4_1),
                            _Th6 = al_cons([25, 11, 0], _Th5),
                            xa_be_x64_leaf_chk_loop_td(
                                al_cdr(Params),
                                al_wrap((Pos + 1)),
                                al_wrap((Gi + 1)),
                                Win64P,
                                UseBias,
                                _Th6
                            );
                            false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                                true -> _Th1_2 = Acc,
                                _Th2_2 = al_cons([1, 0, Reg], _Th1_2),
                                _Th3_2 = al_cons([35, 0, 60], _Th2_2),
                                _Th4_2 = al_cons([25, 11, 0], _Th3_2),
                                xa_be_x64_leaf_chk_loop_td(
                                    al_cdr(Params),
                                    al_wrap((Pos + 1)),
                                    al_wrap((Gi + 1)),
                                    Win64P,
                                    UseBias,
                                    _Th4_2
                                );
                                false -> xa_be_x64_leaf_chk_loop_td(
                                    al_cdr(Params),
                                    al_wrap((Pos + 1)),
                                    al_wrap((Gi + 1)),
                                    Win64P,
                                    UseBias,
                                    Acc
                                )
                            end
                        end
                    end
            end
    end.

%% Count total non-f64 (GPR) parameters in `params`.
% local
xa_be_x64_leaf_cnt_gpr(Params, N) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> N;
        false ->
            xa_be_x64_leaf_cnt_gpr(
                al_cdr(Params),
                case (xa_be_x64_param_fty(al_car(Params)) =:= "f64") of
                    true -> N;
                    false -> al_wrap((N + 1))
                end
            )
    end.

%% Fast SysV path for 2..5 GPR params with >=2 `i64`/`int` args: accumulate `(arg + 2^60)` via OR into `rax`
%% (using unused volatile `r9`) and perform ONE `shr rax, 61; or r11, rax` instead of N serial shifts.
% local
xa_be_x64_leaf_chk_i64_or_loop(Params, Gi, SeenI64, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true ->
            case al_truthy(SeenI64) of
                true -> [[25, 11, 0] | al_cons([35, 0, 61], Acc)];
                false -> Acc
            end;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true -> xa_be_x64_leaf_chk_i64_or_loop(al_cdr(Params), Gi, SeenI64, Acc);
                false ->
                    Reg = al_nth(Gi, [7, 6, 2, 1, 8, 9]),
                    case ((Fty =:= "i64") orelse (Fty =:= "int")) of
                        true -> A1 = case al_truthy(SeenI64) of
                            true -> [[25, 0, 9] | al_cons([148, 9, Reg, 10, 0, 0], Acc)];
                            false -> al_cons([148, 0, Reg, 10, 0, 0], Acc)
                        end,
                        xa_be_x64_leaf_chk_i64_or_loop(al_cdr(Params), al_wrap((Gi + 1)), true, A1);
                        false -> case ((Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                            true -> A1_1 = [[25, 11, 9] | [[35, 9, 60] | al_cons([1, 9, Reg], Acc)]],
                            xa_be_x64_leaf_chk_i64_or_loop(al_cdr(Params), al_wrap((Gi + 1)), SeenI64, A1_1);
                            false -> xa_be_x64_leaf_chk_i64_or_loop(al_cdr(Params), al_wrap((Gi + 1)), SeenI64, Acc)
                        end
                    end
            end
    end.

%% Emit target-aware 61-bit range checks for all integer/pointer params onto reversed accumulator `acc`.
xa_be_x64_leaf_chk_args_td(Params, Win64P, Acc) ->
    Ni64 = xa_be_x64_leaf_cnt_i64(Params, 0),
    UseBias = (Ni64 >= 2),
    A0 = case al_truthy(UseBias) of
        true -> al_cons([4, 10, 1152921504606846976], Acc);
        false -> Acc
    end,
    case (al_truthy(UseBias) andalso
        (not al_truthy(Win64P)) andalso
        (xa_be_x64_leaf_cnt_gpr(Params, 0) =< 5)) of
        true -> xa_be_x64_leaf_chk_i64_or_loop(Params, 0, nil, A0);
        false -> xa_be_x64_leaf_chk_loop_td(Params, 0, 0, Win64P, UseBias, A0)
    end.

%% Pack Win64 positional arguments (`pos -> gi` for GPRs, `pos -> fi` for XMMs; always `gi <= pos` and `fi <= pos` so
%% ascending order is cycle-free) and tag integer/bool scalars in place for both SysV and Win64 leaf entries.
xa_be_x64_leaf_tag_args_td(Params, Pos, Gi, Fi, Win64P, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> Acc;
        false ->
            Fty = xa_be_x64_param_fty(al_car(Params)),
            case (Fty =:= "f64") of
                true ->
                    A1 = case (al_truthy(Win64P) andalso (not (Fi =:= Pos))) of
                        true -> al_cons([94, Fi, Pos], Acc);
                        false -> Acc
                    end,
                    xa_be_x64_leaf_tag_args_td(al_cdr(Params), al_wrap((Pos + 1)), Gi, al_wrap((Fi + 1)), Win64P, A1);
                false ->
                    Src = case al_truthy(Win64P) of
                        true -> al_nth(Pos, [1, 2, 8, 9]);
                        false -> al_nth(Gi, [7, 6, 2, 1, 8, 9])
                    end,
                    Reg = case al_truthy(Win64P) of
                        true -> al_nth(Gi, [1, 2, 8, 9]);
                        false -> Src
                    end,
                    A0 = case (not (Reg =:= Src)) of
                        true -> al_cons([1, Reg, Src], Acc);
                        false -> Acc
                    end,
                    A1_1 = case ((Fty =:= "i64") orelse (Fty =:= "int") orelse (Fty =:= "u64") orelse (Fty =:= "c-ptr")) of
                        true -> al_cons([34, Reg, 3], A0);
                        false -> case (Fty =:= "i32") of
                            true -> [[34, Reg, 3] | al_cons([145, 32, Reg, Reg], A0)];
                            false -> case (Fty =:= "u32") of
                                true -> [[34, Reg, 3] | al_cons([56, Reg, Reg], A0)];
                                false -> case (Fty =:= "bool") of
                                    true -> _Th1 = A0,
                                    _Th2 = al_cons([141, Reg], _Th1),
                                    _Th3 = al_cons([28, Reg, Reg], _Th2),
                                    _Th4 = al_cons([4, 11, 7], _Th3),
                                    _Th5 = al_cons([16, 10, "rt_val_t"], _Th4),
                                    _Th6 = al_cons([76, "ne", 11, 10], _Th5),
                                    al_cons([1, Reg, 11], _Th6);
                                    false -> error(("xa-be-x64-leaf-tag-args-td: unsupported type: " ++ Fty))
                                end
                            end
                        end
                    end,
                    xa_be_x64_leaf_tag_args_td(al_cdr(Params), al_wrap((Pos + 1)), al_wrap((Gi + 1)), Fi, Win64P, A1_1)
            end
    end.

%% Emit a target-aware x86-64 `--lib` leaf-entry trampoline (Linux SysV, Android `tc-r15`, or Win64 COFF).
%% On Win64, the slow trampoline begins at non-dot local label `xa_lf_slow_<c-sym>` so `xa-obj-x64-collect-unwind`
%% emits exact `.pdata`/`.xdata` SEH unwind info for the framed slow path while `c-sym` remains a frameless leaf.
%% The SysV v2 slow arm (`gs:` or `tc-r15`) already clears ffi-last-err with balanced rt_lib_err_active accounting.
xa_be_x64_leaf_emit_tramp_td(CSym, AlienFn, Params, RetTy, OnErr, Clone, Td) ->
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    TcR15P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_tc_r15_p(Td); false -> nil end,
    LSlow = (case al_truthy(Win64P) of
    true -> "xa_lf_slow_";
    false -> ".Ltramp_slow_"
end ++ CSym),
    Slow0 = case al_truthy(Win64P) of
        true -> xa_be_x64_emit_export_c_tramp_win64_err(CSym, AlienFn, Params, RetTy, OnErr);
        false -> xa_be_x64_emit_export_c_tramp_sysv_v2_err(CSym, AlienFn, Params, RetTy, TcR15P, OnErr)
    end,
    G0 = begin
        _Th1 = [[0, CSym]],
        _Th2 = al_cons([16, 11, "rt_lib_init_state"], _Th1),
        _Th3 = al_cons([33, 11, 1], _Th2),
        _Th4 = al_cons([16, 10, "rt_lib_err_active"], _Th3),
        _Th5 = al_cons([25, 11, 10], _Th4),
        _Th6 = al_cons([16, 10, "rt_lib_init_errbuf"], _Th5),
        _Th7 = al_cons([31, 10, 255], _Th6),
        al_cons([25, 11, 10], _Th7)
    end,
    G1 = al_cons([5, "ne", LSlow], xa_be_x64_leaf_chk_args_td(Params, Win64P, G0)),
    G2 = xa_be_x64_leaf_tag_args_td(Params, 0, 0, 0, Win64P, G1),
    case (al_car(Slow0) =:= [0, CSym]) of
        true -> xa_rev_prepend(G2, xa_append_fast(Clone, al_cons([0, LSlow], al_cdr(Slow0))));
        false -> error(("xa-be-x64-leaf-emit-tramp-td: general trampoline must start at its C symbol: " ++ CSym))
    end.

%% True when x86-64 MIR instruction `ins` unconditionally defines GPR `r` without reading `r` first.
xa_be_x64_leaf_pure_def_p(Ins, R) ->
    Op = al_car(Ins),
    case (Op =:= 145) of
        true -> ((al_nth(2, Ins) =:= R) andalso (not (al_nth(3, Ins) =:= R)));
        false -> case (not (al_nth(1, Ins) =:= R)) of
            true -> nil;
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [4, 16, 80])) of
                true -> true;
                false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [1, 14, 56, 77])) of
                    true -> (not (al_nth(2, Ins) =:= R));
                    false -> case (Op =:= 148) of
                        true -> ((not (al_nth(2, Ins) =:= R)) andalso (not (al_nth(3, Ins) =:= R)));
                        false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [27, 163])) of
                            true -> (al_nth(2, Ins) =:= R);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Tail-recursive worklist walk proving GPR `r` is never read before being defined on any path in `wl`.
xa_be_x64_leaf_r11_dead_wl(Wl, R, Tails, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            Xs = al_car(Wl),
            Rest = al_cdr(Wl),
            case (Xs =:= nil orelse Xs =:= []) of
                true -> xa_be_x64_leaf_r11_dead_wl(Rest, R, Tails, Seen);
                false -> case (not al_pairp(al_car(Xs))) of
                    true -> nil;
                    false -> case (al_car(al_car(Xs)) =:= 21) of
                        true -> xa_be_x64_leaf_r11_dead_wl(Rest, R, Tails, Seen);
                        false -> case (al_car(al_car(Xs)) =:= 0) of
                            true -> L = al_nth(1, al_car(Xs)),
                            case maps:is_key(L, Seen) of
                                true -> xa_be_x64_leaf_r11_dead_wl(Rest, R, Tails, Seen);
                                false -> xa_be_x64_leaf_r11_dead_wl(al_cons(al_cdr(Xs), Rest), R, Tails, al_put(Seen, L, true))
                            end;
                            false -> case (al_car(al_car(Xs)) =:= 7) of
                                true -> Tgt = al_nth(1, al_car(Xs)),
                                case maps:is_key(Tgt, Seen) of
                                    true -> xa_be_x64_leaf_r11_dead_wl(Rest, R, Tails, Seen);
                                    false -> case maps:is_key(Tgt, Tails) of
                                        true -> xa_be_x64_leaf_r11_dead_wl(
                                            al_cons(maps:get(Tgt, Tails, nil), Rest),
                                            R,
                                            Tails,
                                            al_put(Seen, Tgt, true)
                                        );
                                        false -> nil
                                    end
                                end;
                                false -> case (al_car(al_car(Xs)) =:= 5) of
                                    true -> Tgt_1 = al_nth(2, al_car(Xs)),
                                    case maps:is_key(Tgt_1, Seen) of
                                        true -> xa_be_x64_leaf_r11_dead_wl(al_cons(al_cdr(Xs), Rest), R, Tails, Seen);
                                        false -> case maps:is_key(Tgt_1, Tails) of
                                            true -> xa_be_x64_leaf_r11_dead_wl(
                                                [al_cdr(Xs) | al_cons(maps:get(Tgt_1, Tails, nil), Rest)],
                                                R,
                                                Tails,
                                                al_put(Seen, Tgt_1, true)
                                            );
                                            false -> nil
                                        end
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_pure_def_p(al_car(Xs), R)) of
                                        true -> xa_be_x64_leaf_r11_dead_wl(Rest, R, Tails, Seen);
                                        false -> case al_truthy(xa_be_x64_leaf_reads_reg_p(al_car(Xs), R)) of
                                            true -> nil;
                                            false -> xa_be_x64_leaf_r11_dead_wl(al_cons(al_cdr(Xs), Rest), R, Tails, Seen)
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Prove GPR `r` (specifically `r11` after a dropped entry stack guard) is never read before being defined on any path.
xa_be_x64_leaf_r11_dead_p(Xs, R, Tails, Seen) ->
    xa_be_x64_leaf_r11_dead_wl([Xs], R, Tails, Seen).

%% Compile an unboxed, untagged, or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
%% When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `test r, 7`).
xa_be_x64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Params, RetTy, Win64P, Td, UntagP) ->
    RaTgt = case al_truthy(Win64P) of
        true -> xa_be_x64_leaf_ra_tgt_win64();
        false -> xa_be_x64_leaf_ra_tgt_sysv()
    end,
    Fm = al_put(#{}, xa_air_fn_name(Lfn), [Flbl, ""]),
    Cr = xa_be_x64_compile_fn_ra_sv_td_nhr(Lfn, Fm, #{}, xa_cmod_new(), nil, true, RaTgt, #{}, Td, nil, nil),
    case al_truthy(xa_air_err_p(Cr)) of
        true -> nil;
        false ->
            Pl = al_cdr(Cr),
            Ir = al_nth(0, Pl),
            CmOut = al_nth(1, Pl),
            case (not al_null(xa_cmod_xcmdata(CmOut))) of
                true -> nil;
                false ->
                    xa_be_x64_leaf_clone_ir_opts(
                        Ir,
                        Flbl,
                        (".Lleaf_" ++ CSym),
                        (".Llf_" ++ (CSym ++ "_")),
                        case al_truthy(UntagP) of
                            true -> nil;
                            false ->
                                xa_be_x64_leaf_fix_regs_td(
                                    Params,
                                    case al_truthy(Win64P) of
                                        true -> [1, 2, 8, 9];
                                        false -> [7, 6, 2, 1, 8, 9]
                                    end,
                                    0,
                                    nil
                                )
                        end,
                        RetTy,
                        Win64P
                    )
            end
    end.

%% Compile an unboxed or Win64-volatile AIR-L leaf candidate `lfn` into x86-64 MIR and verify/clone it; nil on reject.
xa_be_x64_leaf_compile_clone(Lfn, Flbl, CSym, Params, RetTy, Win64P, Td) ->
    xa_be_x64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Params, RetTy, Win64P, Td, nil).

%% AAPCS64 volatile-only RA target for compiling register-only `f64` leaf clones (zero x18..x30 or d8..d15).
xa_be_a64_leaf_ra_tgt() ->
    xa_air_ra_mk_target(
        "aarch64",
        nil,
        nil,
        [
            "x0",
            "x1",
            "x2",
            "x3",
            "x4",
            "x5",
            "x6",
            "x7",
            "x8",
            "x9",
            "x10",
            "x11",
            "x12",
            "x13",
            "x14",
            "x15"
        ],
        [
            "d0",
            "d1",
            "d2",
            "d3",
            "d4",
            "d5",
            "d6",
            "d7",
            "d16",
            "d17",
            "d18",
            "d19",
            "d20",
            "d21",
            "d22",
            "d23",
            "d24",
            "d25",
            "d26",
            "d27",
            "d28",
            "d29"
        ],
        nil,
        [
            "x18",
            "x19",
            "x20",
            "x21",
            "x22",
            "x23",
            "x24",
            "x25",
            "x26",
            "x27",
            "x28",
            "x29",
            "x30",
            "sp",
            "d8",
            "d9",
            "d10",
            "d11",
            "d12",
            "d13",
            "d14",
            "d15"
        ],
        ["x16", "x17"],
        16,
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"],
        ["x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"]
    ).

%% Compile an unboxed or untagged AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
%% When `untag-p` is true, parameter registers hold raw untagged `i64` values, so `fixr` MUST be `nil` (never strip user `tst xN, #7`).
xa_be_a64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Ps, Rt, UntagP) ->
    Fm = al_put(#{}, xa_air_fn_name(Lfn), [Flbl, ""]),
    Cr = xa_be_a64_compile_fn_with_tgt_sv_nhr(
        Lfn,
        Fm,
        #{},
        xa_cmod_new(),
        nil,
        true,
        xa_be_a64_leaf_ra_tgt(),
        #{},
        nil
    ),
    case al_truthy(xa_air_err_p(Cr)) of
        true -> nil;
        false ->
            Pl = al_cdr(Cr),
            Ir = al_nth(0, Pl),
            CmOut = al_nth(1, Pl),
            Rc = xa_be_leaf_count_regs(Ps, 0, 0),
            case (not al_null(xa_cmod_xcmdata(CmOut))) of
                true -> nil;
                false ->
                    xa_be_a64_leaf_clone_fp(
                        Ir,
                        Flbl,
                        CSym,
                        case al_truthy(UntagP) of
                            true -> nil;
                            false -> xa_be_a64_leaf_fix_regs(Ps, 0, nil)
                        end,
                        al_car(Rc),
                        al_cdr(Rc),
                        Rt
                    )
            end
    end.

%% Compile an unboxed AArch64 AIR-L leaf candidate `lfn` and verify/clone it; returns nil on any rejection.
xa_be_a64_leaf_compile_clone(Lfn, Flbl, CSym, Ps, Rt) ->
    xa_be_a64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Ps, Rt, nil).

%% True when every FFI parameter in `params` is a 61-bit range-checked `i64`/`int`.
% local
xa_be_leaf_ut_params_i64_p(Params) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> true;
        false -> case al_truthy(begin
            Fty = xa_be_x64_param_fty(al_car(Params)),
            ((Fty =:= "i64") orelse (Fty =:= "int"))
        end) of
            true -> xa_be_leaf_ut_params_i64_p(al_cdr(Params));
            false -> nil
        end
    end.

%% Divide tagged multiple-of-8 integer constant `k` by 8 if `k` is a multiple of 8 and `k/8` fits in signed 60 bits.
% local
xa_be_leaf_ut_div8(K) ->
    case (is_number(K) andalso (not is_float(K)) andalso (al_mod(K, 8) == 0)) of
        true ->
            Q = al_div(K, 8),
            case ((Q >= -1152921504606846976) andalso (Q =< 1152921504606846975)) of
                true -> Q;
                false -> nil
            end;
        false -> nil
    end.

%% Peel linear single-pred entry fixnum guards from `bid`; returns `(list body-bid rev-alias-pairs)`.
xa_be_leaf_ut_peel(Bid, Blks, Blkidx, Ic, Seen, Left, Aliases) ->
    case ((Left =< 0) orelse maps:is_key(Bid, Seen)) of
        true -> [Bid, Aliases];
        false ->
            G = xa_air_opt_l_sl_fix_guard(al_at(Blks, Bid), Blks, Blkidx),
            case (G =:= nil orelse G =:= []) of
                true -> [Bid, Aliases];
                false ->
                    Nid = al_nth(1, G),
                    Bi = al_nth(2, G),
                    case ((Nid =:= 0) orelse (not (maps:get(Nid, Ic, nil) =:= 1))) of
                        true -> [Bid, Aliases];
                        false ->
                            Dn = xa_air_v_dst_name(al_car(xa_air_inst_dsts(Bi))),
                            xa_be_leaf_ut_peel(
                                Nid,
                                Blks,
                                Blkidx,
                                Ic,
                                al_put(Seen, Bid, true),
                                al_wrap((Left - 1)),
                                al_cons(al_cons(Dn, al_nth(0, G)), Aliases)
                            )
                    end
            end
    end.

%% Collect target block IDs from terminator `tm` onto `wl`.
% local
xa_be_leaf_ut_term_succs(Tm, Blkidx, Wl) ->
    case (Tm =:= nil orelse Tm =:= []) of
        true -> Wl;
        false -> xa_be_leaf_ut_ops_succs(xa_air_term_args(Tm), Blkidx, Wl)
    end.

% local
xa_be_leaf_ut_ops_succs(Ops, Blkidx, Wl) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Wl;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= 'blk-ref') of
                true -> Id = maps:get(al_nth(1, O), Blkidx, nil),
                xa_be_leaf_ut_ops_succs(
                    al_cdr(Ops),
                    Blkidx,
                    case (Id =:= nil orelse Id =:= []) of
                        true -> Wl;
                        false -> al_cons(Id, Wl)
                    end
                );
                false -> case ((Tg =:= 'sw-arm') andalso al_pairp(al_nth(2, O)) andalso (al_car(al_nth(2, O)) =:= 'blk-ref')) of
                    true -> Id_1 = maps:get(al_nth(1, al_nth(2, O)), Blkidx, nil),
                    xa_be_leaf_ut_ops_succs(
                        al_cdr(Ops),
                        Blkidx,
                        case (Id_1 =:= nil orelse Id_1 =:= []) of
                            true -> Wl;
                            false -> al_cons(Id_1, Wl)
                        end
                    );
                    false -> xa_be_leaf_ut_ops_succs(al_cdr(Ops), Blkidx, Wl)
                end
            end
    end.

%% BFS/DFS reachability from `body-bid`, returning `(cons reach-map order-fwd)`.
xa_be_leaf_ut_reach(Wl, Blks, Blkidx, Seen, Ord) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Seen, lists:reverse(Ord));
        false ->
            B = al_car(Wl),
            Rest = al_cdr(Wl),
            case maps:is_key(B, Seen) of
                true -> xa_be_leaf_ut_reach(Rest, Blks, Blkidx, Seen, Ord);
                false ->
                    Tm = xa_air_blk_term(al_at(Blks, B)),
                    xa_be_leaf_ut_reach(
                        xa_be_leaf_ut_term_succs(Tm, Blkidx, Rest),
                        Blks,
                        Blkidx,
                        al_put(Seen, B, true),
                        al_cons(B, Ord)
                    )
            end
    end.

%% True when no terminator operand in `ops` targets block name `bnm`.
% local
xa_be_leaf_ut_ops_no_tgt_p(Ops, Bnm) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> true;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case ((Tg =:= 'blk-ref') andalso (al_nth(1, O) =:= Bnm)) of
                true -> nil;
                false -> case ((Tg =:= 'sw-arm') andalso
                    al_pairp(al_nth(2, O)) andalso
                    (al_car(al_nth(2, O)) =:= 'blk-ref') andalso
                    (al_nth(1, al_nth(2, O)) =:= Bnm)) of
                    true -> nil;
                    false -> xa_be_leaf_ut_ops_no_tgt_p(al_cdr(Ops), Bnm)
                end
            end
    end.

%% Verify reachable blocks have no non-entry block params, no `trap`/`switch` terminators, and no back-edges to `body-bid`.
xa_be_leaf_ut_cfg_ok_p(Ord, BodyBid, Blks) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> true;
        false ->
            B = al_car(Ord),
            Blk = al_at(Blks, B),
            Tm = xa_air_blk_term(Blk),
            Top = case (Tm =:= nil orelse Tm =:= []) of
                true -> "";
                false -> al_str(xa_air_term_op(Tm))
            end,
            BodyNm = xa_air_blk_name(al_at(Blks, BodyBid)),
            case (((not (B =:= 0)) andalso (not al_null(xa_air_blk_params(Blk)))) orelse
                (Top =:= "trap") orelse
                (Top =:= "switch") orelse
                ((not (Tm =:= nil orelse Tm =:= [])) andalso
                    (not al_truthy(xa_be_leaf_ut_ops_no_tgt_p(xa_air_term_args(Tm), BodyNm))))) of
                true -> nil;
                false -> xa_be_leaf_ut_cfg_ok_p(al_cdr(Ord), BodyBid, Blks)
            end
    end.

%% Build per-var total use count map `uc` and single-dst def map `fdef` across reachable blocks `ord`.
% local
xa_be_leaf_ut_add_uc(Ops, Uc) ->
    case (Ops =:= nil orelse Ops =:= []) of
        true -> Uc;
        false ->
            O = al_car(Ops),
            Tg = xa_air_v_op_tag(O),
            case (Tg =:= var) of
                true -> Vn = xa_air_v_op_arg1(O),
                C = maps:get(Vn, Uc, nil),
                xa_be_leaf_ut_add_uc(
                    al_cdr(Ops),
                    al_put(Uc, Vn, case (C =:= nil orelse C =:= []) of
                        true -> 1;
                        false -> al_wrap((C + 1))
                    end)
                );
                false -> case (Tg =:= 'blk-ref') of
                    true -> xa_be_leaf_ut_add_uc(xa_append_fast(al_nth(2, O), al_cdr(Ops)), Uc);
                    false -> xa_be_leaf_ut_add_uc(al_cdr(Ops), Uc)
                end
            end
    end.

% local
xa_be_leaf_ut_scan_insts(Insts, I, N, Fdef, Uc) ->
    case (I >= N) of
        true -> al_cons(Fdef, Uc);
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            F1 = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> al_put(Fdef, xa_air_v_dst_name(al_car(Ds)), Ins);
                false -> Fdef
            end,
            xa_be_leaf_ut_scan_insts(
                Insts,
                al_wrap((I + 1)),
                N,
                F1,
                xa_be_leaf_ut_add_uc(xa_air_inst_args(Ins), Uc)
            )
    end.

% local
xa_be_leaf_ut_scan_ord(Ord, Blks, Fdef, Uc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> al_cons(Fdef, Uc);
        false ->
            Blk = al_at(Blks, al_car(Ord)),
            Insts = xa_air_blk_insts(Blk),
            R = xa_be_leaf_ut_scan_insts(Insts, 0, al_len(Insts), Fdef, Uc),
            Tm = xa_air_blk_term(Blk),
            Uc1 = case (Tm =:= nil orelse Tm =:= []) of
                true -> al_cdr(R);
                false -> xa_be_leaf_ut_add_uc(xa_air_term_args(Tm), al_cdr(R))
            end,
            xa_be_leaf_ut_scan_ord(al_cdr(Ord), Blks, al_car(R), Uc1)
    end.

%% Resolve SSA alias through `l.val.bits`, `l.fix.word`, `h.refine`, `l.copy`, and peeled entry aliases.
% local
xa_be_leaf_ut_root(Vn, Fdef, PAl, Left) ->
    case (Left =< 0) of
        true -> Vn;
        false ->
            Pa = maps:get(Vn, PAl, nil),
            case (not (Pa =:= nil orelse Pa =:= [])) of
                true -> Pa;
                false ->
                    Di = maps:get(Vn, Fdef, nil),
                    case (Di =:= nil orelse Di =:= []) of
                        true -> Vn;
                        false ->
                            Op = al_str(xa_air_inst_op(Di)),
                            As = xa_air_inst_args(Di),
                            case (((Op =:= "l.val.bits") orelse
                                    (Op =:= "l.fix.word") orelse
                                    (Op =:= "h.refine") orelse
                                    (Op =:= "l.copy")) andalso
                                (is_list(As) andalso As =/= []) andalso
                                (xa_air_v_op_tag(al_car(As)) =:= var)) of
                                true -> xa_be_leaf_ut_root(xa_air_v_op_arg1(al_car(As)), Fdef, PAl, al_wrap((Left - 1)));
                                false -> Vn
                            end
                    end
            end
    end.

%% Extract upper/lower bound on unscaled `x` when condition `cn` has truth value `want-t`:
%% returns `(list root-x kind bound-val)` where `kind` is `'lo` (`x >= bound`) or `'hi` (`x <= bound`), or nil.
% local
xa_be_leaf_ut_cmp_bound(Cn, WantT, Fdef, PAl) ->
    Ci = maps:get(Cn, Fdef, nil),
    case (Ci =:= nil orelse Ci =:= []) of
        true -> nil;
        false ->
            Op = al_str(xa_air_inst_op(Ci)),
            As = xa_air_inst_args(Ci),
            case (not ((xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i'))) of
                true -> nil;
                false ->
                    Q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(1, As))),
                    Rx = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(0, As)), Fdef, PAl, 12),
                    case ((Q =:= nil orelse Q =:= []) orelse (Q < -1000000000) orelse (Q > 1000000000)) of
                        true -> nil;
                        false -> case ((al_truthy(WantT) andalso (Op =:= "l.lt")) orelse
                            ((not al_truthy(WantT)) andalso (Op =:= "l.ge"))) of
                            true -> [Rx, hi, (Q - 1)];
                            false -> case ((al_truthy(WantT) andalso (Op =:= "l.le")) orelse
                                ((not al_truthy(WantT)) andalso (Op =:= "l.gt"))) of
                                true -> [Rx, hi, Q];
                                false -> case ((al_truthy(WantT) andalso (Op =:= "l.gt")) orelse
                                    ((not al_truthy(WantT)) andalso (Op =:= "l.le"))) of
                                    true -> [Rx, lo, (Q + 1)];
                                    false -> case ((al_truthy(WantT) andalso (Op =:= "l.ge")) orelse
                                        ((not al_truthy(WantT)) andalso (Op =:= "l.lt"))) of
                                        true -> [Rx, lo, Q];
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Evaluate interval `[lo, hi]` for single-block pure linear DAG rooted at `root-v` with `rx in [xlo, xhi]`.
%% Verifies every node has zero uses outside the DAG + `root-v` and stays in `[-10^15, 10^15]`. Returns node-map or nil.
% local
xa_be_leaf_ut_dag_collect(Wl, Rx, Bdef, Fdef, PAl, Seen, Ord) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> al_cons(Seen, Ord);
        false ->
            V = al_car(Wl),
            Rest = al_cdr(Wl),
            case ((xa_be_leaf_ut_root(V, Fdef, PAl, 12) =:= Rx) orelse maps:is_key(V, Seen)) of
                true -> xa_be_leaf_ut_dag_collect(Rest, Rx, Bdef, Fdef, PAl, Seen, Ord);
                false -> Di = maps:get(V, Bdef, nil),
                case (Di =:= nil orelse Di =:= []) of
                    true -> nil;
                    false ->
                        Op = al_str(xa_air_inst_op(Di)),
                        As = xa_air_inst_args(Di),
                        case (((Op =:= "l.val.bits") orelse
                                (Op =:= "l.fix.word") orelse
                                (Op =:= "h.refine") orelse
                                (Op =:= "l.copy")) andalso
                            (is_list(As) andalso As =/= []) andalso
                            (xa_air_v_op_tag(al_car(As)) =:= var)) of
                            true -> xa_be_leaf_ut_dag_collect(
                                al_cons(xa_air_v_op_arg1(al_car(As)), Rest),
                                Rx,
                                Bdef,
                                Fdef,
                                PAl,
                                al_put(Seen, V, true),
                                al_cons(V, Ord)
                            );
                            false -> case (((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso (xa_list_len(As) =:= 2)) of
                                true -> W1 = case (xa_air_v_op_tag(al_nth(0, As)) =:= var) of
                                    true -> al_cons(xa_air_v_op_arg1(al_nth(0, As)), Rest);
                                    false -> Rest
                                end,
                                W2 = case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                                    true -> al_cons(xa_air_v_op_arg1(al_nth(1, As)), W1);
                                    false -> W1
                                end,
                                xa_be_leaf_ut_dag_collect(W2, Rx, Bdef, Fdef, PAl, al_put(Seen, V, true), al_cons(V, Ord));
                                false -> case (((Op =:= "l.shl") orelse (Op =:= "l.sar") orelse (Op =:= "l.and")) andalso
                                    (xa_list_len(As) =:= 2) andalso
                                    (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                                    true -> xa_be_leaf_ut_dag_collect(
                                        al_cons(xa_air_v_op_arg1(al_nth(0, As)), Rest),
                                        Rx,
                                        Bdef,
                                        Fdef,
                                        PAl,
                                        al_put(Seen, V, true),
                                        al_cons(V, Ord)
                                    );
                                    false -> nil
                                end
                            end
                        end
                end
            end
    end.

%% Count internal uses of nodes in `seen` across `ord` (plus 1 for `root-v`) and verify exact match with global `uc`.
% local
xa_be_leaf_ut_dag_iuc(Ord, Bdef, Seen, Iuc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Iuc;
        false ->
            Di = maps:get(al_car(Ord), Bdef, nil),
            xa_be_leaf_ut_dag_iuc(al_cdr(Ord), Bdef, Seen, xa_be_leaf_ut_add_uc(xa_air_inst_args(Di), Iuc))
    end.

% local
xa_be_leaf_ut_dag_closed_p(Ord, Uc, Iuc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> true;
        false ->
            V = al_car(Ord),
            case (maps:get(V, Uc, nil) =:= maps:get(V, Iuc, nil)) of
                true -> xa_be_leaf_ut_dag_closed_p(al_cdr(Ord), Uc, Iuc);
                false -> nil
            end
    end.

%% Evaluate exact intervals `[lo, hi]` across `insts[i..n-1]` for DAG nodes in `seen` (order matches SSA def order!).
% local
xa_be_leaf_ut_iv_op(O, Rx, Xlo, Xhi, Ivm, Fdef, PAl) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= 'imm-i') of
        true -> Q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(O)),
        case (Q =:= nil orelse Q =:= []) of
            true -> nil;
            false -> al_cons(Q, Q)
        end;
        false -> case (Tg =:= var) of
            true -> Vn = xa_air_v_op_arg1(O),
            case (xa_be_leaf_ut_root(Vn, Fdef, PAl, 12) =:= Rx) of
                true -> al_cons(Xlo, Xhi);
                false -> maps:get(Vn, Ivm, nil)
            end;
            false -> nil
        end
    end.

% local
xa_be_leaf_ut_iv_ok(Lo, Hi) ->
    ((Lo >= -1000000000000000) andalso (Hi =< 1000000000000000)).

% local
xa_be_leaf_ut_dag_eval(Insts, I, N, Seen, Rx, Xlo, Xhi, Fdef, PAl, Ivm) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = al_at(Insts, I),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((Dn =:= nil orelse Dn =:= []) orelse (not maps:is_key(Dn, Seen))) of
                true -> xa_be_leaf_ut_dag_eval(Insts, al_wrap((I + 1)), N, Seen, Rx, Xlo, Xhi, Fdef, PAl, Ivm);
                false ->
                    Op = al_str(xa_air_inst_op(Ins)),
                    As = xa_air_inst_args(Ins),
                    Iv = case ((Op =:= "l.val.bits") orelse
                        (Op =:= "l.fix.word") orelse
                        (Op =:= "h.refine") orelse
                        (Op =:= "l.copy")) of
                        true -> xa_be_leaf_ut_iv_op(al_nth(0, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl);
                        false -> case (Op =:= "l.add") of
                            true -> A = xa_be_leaf_ut_iv_op(al_nth(0, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                            B = xa_be_leaf_ut_iv_op(al_nth(1, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                            case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
                                true -> nil;
                                false -> al_cons((al_car(A) + al_car(B)), (al_cdr(A) + al_cdr(B)))
                            end;
                            false -> case (Op =:= "l.sub") of
                                true -> A_1 = xa_be_leaf_ut_iv_op(al_nth(0, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                                B_1 = xa_be_leaf_ut_iv_op(al_nth(1, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                                case ((A_1 =:= nil orelse A_1 =:= []) orelse (B_1 =:= nil orelse B_1 =:= [])) of
                                    true -> nil;
                                    false -> al_cons((al_car(A_1) - al_cdr(B_1)), (al_cdr(A_1) - al_car(B_1)))
                                end;
                                false -> case (Op =:= "l.shl") of
                                    true -> A_2 = xa_be_leaf_ut_iv_op(al_nth(0, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                                    Sh = xa_air_v_op_arg1(al_nth(1, As)),
                                    case ((A_2 =:= nil orelse A_2 =:= []) orelse (Sh < 1) orelse (Sh > 16)) of
                                        true -> nil;
                                        false ->
                                            Lim = (1000000000000000 bsr (Sh band 63)),
                                            case ((al_car(A_2) >= (0 - Lim)) andalso (al_cdr(A_2) =< Lim)) of
                                                true -> al_cons(al_wrap((al_car(A_2) bsl (Sh band 63))), al_wrap((al_cdr(A_2) bsl (Sh band 63))));
                                                false -> nil
                                            end
                                    end;
                                    false -> case (Op =:= "l.sar") of
                                        true -> A_3 = xa_be_leaf_ut_iv_op(al_nth(0, As), Rx, Xlo, Xhi, Ivm, Fdef, PAl),
                                        Sh_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                        case ((A_3 =:= nil orelse A_3 =:= []) orelse (Sh_1 < 1) orelse (Sh_1 > 16)) of
                                            true -> nil;
                                            false ->
                                                D = al_wrap((1 bsl (Sh_1 band 63))),
                                                al_cons((al_div(al_car(A_3), D) - 1), (al_div(al_cdr(A_3), D) + 1))
                                        end;
                                        false -> case ((Op =:= "l.and") andalso (al_nth(1, As) =:= ['imm-i', -8])) of
                                            true -> Sv = xa_air_v_op_arg1(al_nth(0, As)),
                                            Si = maps:get(Sv, Fdef, nil),
                                            case ((not (Si =:= nil orelse Si =:= [])) andalso (al_str(xa_air_inst_op(Si)) =:= "l.sar")) of
                                                true -> maps:get(Sv, Ivm, nil);
                                                false -> nil
                                            end;
                                            false -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    case ((not (Iv =:= nil orelse Iv =:= [])) andalso
                        al_truthy(xa_be_leaf_ut_iv_ok(al_car(Iv), al_cdr(Iv)))) of
                        true ->
                            xa_be_leaf_ut_dag_eval(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Seen,
                                Rx,
                                Xlo,
                                Xhi,
                                Fdef,
                                PAl,
                                al_put(Ivm, Dn, Iv)
                            );
                        false -> nil
                    end
            end
    end.

% local
xa_be_leaf_ut_mark_set(Ks, M) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> M;
        false -> xa_be_leaf_ut_mark_set(al_cdr(Ks), al_put(M, al_car(Ks), true))
    end.

%% Rule 6a: scan `l.select` pairs in block `insts[i..n-1]` for window-clamped linear DAGs.
% local
xa_be_leaf_ut_try_clamp_arm(C2, Wt2, S1Var, Insts, N, Bdef, Fdef, PAl, Uc, Aok) ->
    S1 = maps:get(S1Var, Bdef, nil),
    S1Op = case (S1 =:= nil orelse S1 =:= []) of
        true -> "";
        false -> al_str(xa_air_inst_op(S1))
    end,
    S1As = case (S1 =:= nil orelse S1 =:= []) of
        true -> nil;
        false -> xa_air_inst_args(S1)
    end,
    case (not ((S1Op =:= "l.select") andalso
        (xa_list_len(S1As) =:= 3) andalso
        (maps:get(S1Var, Uc, nil) =:= 1) andalso
        (xa_air_v_op_tag(al_nth(0, S1As)) =:= var))) of
        true -> Aok;
        false ->
            B2 = xa_be_leaf_ut_cmp_bound(C2, Wt2, Fdef, PAl),
            case (B2 =:= nil orelse B2 =:= []) of
                true -> Aok;
                false ->
                    C1 = xa_air_v_op_arg1(al_nth(0, S1As)),
                    Aok1 = xa_be_leaf_ut_try_clamp_ev(B2, C1, nil, al_nth(2, S1As), Insts, N, Bdef, Fdef, PAl, Uc, Aok),
                    xa_be_leaf_ut_try_clamp_ev(B2, C1, true, al_nth(1, S1As), Insts, N, Bdef, Fdef, PAl, Uc, Aok1)
            end
    end.

% local
xa_be_leaf_ut_try_clamp_ev(B2, C1, Wt1, EvOp, Insts, N, Bdef, Fdef, PAl, Uc, Aok) ->
    case (not (xa_air_v_op_tag(EvOp) =:= var)) of
        true -> Aok;
        false ->
            B1 = xa_be_leaf_ut_cmp_bound(C1, Wt1, Fdef, PAl),
            case ((B1 =:= nil orelse B1 =:= []) orelse
                (not (al_nth(0, B1) =:= al_nth(0, B2))) orelse
                (al_nth(1, B1) =:= al_nth(1, B2))) of
                true -> Aok;
                false ->
                    Rx = al_nth(0, B1),
                    Lo = case (al_nth(1, B1) =:= lo) of
                        true -> al_nth(2, B1);
                        false -> al_nth(2, B2)
                    end,
                    Hi = case (al_nth(1, B1) =:= hi) of
                        true -> al_nth(2, B1);
                        false -> al_nth(2, B2)
                    end,
                    Ev = xa_air_v_op_arg1(EvOp),
                    case (Lo > Hi) of
                        true -> Aok;
                        false ->
                            Dc = xa_be_leaf_ut_dag_collect([Ev], Rx, Bdef, Fdef, PAl, #{}, nil),
                            case ((Dc =:= nil orelse Dc =:= []) orelse (al_len(al_car(Dc)) =:= 0)) of
                                true -> Aok;
                                false ->
                                    Seen = al_car(Dc),
                                    Ord = al_cdr(Dc),
                                    Iuc = xa_be_leaf_ut_dag_iuc(Ord, Bdef, Seen, al_put(#{}, Ev, 1)),
                                    case (al_truthy(xa_be_leaf_ut_dag_closed_p(Ord, Uc, Iuc)) andalso
                                        al_truthy(xa_be_leaf_ut_dag_eval(Insts, 0, N, Seen, Rx, Lo, Hi, Fdef, PAl, #{}))) of
                                        true -> xa_be_leaf_ut_mark_set(Ord, Aok);
                                        false -> Aok
                                    end
                            end
                    end
            end
    end.

% local
xa_be_leaf_ut_scan_clamps(Insts, I, N, Bdef, Fdef, PAl, Uc, Aok) ->
    case (I >= N) of
        true -> Aok;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            case ((Op =:= "l.select") andalso
                (xa_list_len(As) =:= 3) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var)) of
                true ->
                    C2 = xa_air_v_op_arg1(al_nth(0, As)),
                    A1 = case (xa_air_v_op_tag(al_nth(2, As)) =:= var) of
                        true ->
                            xa_be_leaf_ut_try_clamp_arm(
                                C2,
                                nil,
                                xa_air_v_op_arg1(al_nth(2, As)),
                                Insts,
                                N,
                                Bdef,
                                Fdef,
                                PAl,
                                Uc,
                                Aok
                            );
                        false -> Aok
                    end,
                    A2 = case (xa_air_v_op_tag(al_nth(1, As)) =:= var) of
                        true ->
                            xa_be_leaf_ut_try_clamp_arm(
                                C2,
                                true,
                                xa_air_v_op_arg1(al_nth(1, As)),
                                Insts,
                                N,
                                Bdef,
                                Fdef,
                                PAl,
                                Uc,
                                A1
                            );
                        false -> A1
                    end,
                    xa_be_leaf_ut_scan_clamps(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, A2);
                false -> xa_be_leaf_ut_scan_clamps(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, Aok)
            end
    end.

%% Rule 6b: collect `b1` conditions AND-ed exclusively into conjunction root `root-v` (requiring `uc == 1` on every
%% interior `l.and`, `l.zext`, and `b1` comparison below `root-v` so no branch/select can observe them outside the guards).
% local
xa_be_leaf_ut_and_cs(Wl, RootV, Bdef, Uc, Cs) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Cs;
        false ->
            V = al_car(Wl),
            Rest = al_cdr(Wl),
            Di = maps:get(V, Bdef, nil),
            OkU = ((V =:= RootV) orelse (maps:get(V, Uc, nil) =:= 1)),
            case ((Di =:= nil orelse Di =:= []) orelse (not al_truthy(OkU))) of
                true -> xa_be_leaf_ut_and_cs(Rest, RootV, Bdef, Uc, Cs);
                false ->
                    Op = al_str(xa_air_inst_op(Di)),
                    As = xa_air_inst_args(Di),
                    case ((Op =:= "l.and") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                        true -> xa_be_leaf_ut_and_cs(
                            [xa_air_v_op_arg1(al_nth(0, As)) | al_cons(xa_air_v_op_arg1(al_nth(1, As)), Rest)],
                            RootV,
                            Bdef,
                            Uc,
                            Cs
                        );
                        false -> case ((Op =:= "l.zext") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                            true -> Cn = xa_air_v_op_arg1(al_nth(1, As)),
                            xa_be_leaf_ut_and_cs(
                                Rest,
                                RootV,
                                Bdef,
                                Uc,
                                case (maps:get(Cn, Uc, nil) =:= 1) of
                                    true -> al_put(Cs, Cn, true);
                                    false -> Cs
                                end
                            );
                            false -> xa_be_leaf_ut_and_cs(Rest, RootV, Bdef, Uc, Cs)
                        end
                    end
            end
    end.

%% Collect root vars in an `l.or` tree `wl` known `>= 0` (when `(l.ge root 0)` holds).
% local
xa_be_leaf_ut_or_roots(Wl, Bdef, Fdef, PAl, Acc) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Acc;
        false ->
            V = al_car(Wl),
            Rest = al_cdr(Wl),
            Di = maps:get(V, Bdef, nil),
            case ((not (Di =:= nil orelse Di =:= [])) andalso
                (al_str(xa_air_inst_op(Di)) =:= "l.or") andalso
                (xa_list_len(xa_air_inst_args(Di)) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, xa_air_inst_args(Di))) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, xa_air_inst_args(Di))) =:= var)) of
                true ->
                    xa_be_leaf_ut_or_roots(
                        [xa_air_v_op_arg1(al_nth(0, xa_air_inst_args(Di))) | al_cons(xa_air_v_op_arg1(al_nth(1, xa_air_inst_args(Di))), Rest)],
                        Bdef,
                        Fdef,
                        PAl,
                        Acc
                    );
                false ->
                    xa_be_leaf_ut_or_roots(
                        Rest,
                        Bdef,
                        Fdef,
                        PAl,
                        al_put(Acc, xa_be_leaf_ut_root(V, Fdef, PAl, 12), true)
                    )
            end
    end.

%% Build non-negative root-var set and `b <= a` pair-key set `"b|a"` from AND-ed conditions `cs`.
% local
xa_be_leaf_ut_cs_facts(Ks, Bdef, Fdef, PAl, Nn, LeM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_cons(Nn, LeM);
        false ->
            Ci = maps:get(al_car(Ks), Bdef, nil),
            case (Ci =:= nil orelse Ci =:= []) of
                true -> xa_be_leaf_ut_cs_facts(al_cdr(Ks), Bdef, Fdef, PAl, Nn, LeM);
                false ->
                    Op = al_str(xa_air_inst_op(Ci)),
                    As = xa_air_inst_args(Ci),
                    case ((Op =:= "l.ge") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                        (al_nth(1, As) =:= ['imm-i', 0])) of
                        true -> xa_be_leaf_ut_cs_facts(
                            al_cdr(Ks),
                            Bdef,
                            Fdef,
                            PAl,
                            xa_be_leaf_ut_or_roots([xa_air_v_op_arg1(al_nth(0, As))], Bdef, Fdef, PAl, Nn),
                            LeM
                        );
                        false -> case ((Op =:= "l.le") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                            true -> Rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(0, As)), Fdef, PAl, 12),
                            Ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(1, As)), Fdef, PAl, 12),
                            xa_be_leaf_ut_cs_facts(al_cdr(Ks), Bdef, Fdef, PAl, Nn, al_put(LeM, (Rb ++ ("|" ++ Ra)), true));
                            false -> case ((Op =:= "l.ge") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                                true -> Ra_1 = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(0, As)), Fdef, PAl, 12),
                                Rb_1 = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(1, As)), Fdef, PAl, 12),
                                xa_be_leaf_ut_cs_facts(al_cdr(Ks), Bdef, Fdef, PAl, Nn, al_put(LeM, (Rb_1 ++ ("|" ++ Ra_1)), true));
                                false -> xa_be_leaf_ut_cs_facts(al_cdr(Ks), Bdef, Fdef, PAl, Nn, LeM)
                            end
                        end
                    end
            end
    end.

%% Walk single-use alias chain `l.fix.word`/`l.val.bits` to check if `sub-var` is ONLY used by one cmp in `cs`.
% local
xa_be_leaf_ut_sub_only_in_cs_p(SubV, Insts, I, N, Uc, Cs) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                (maps:get(SubV, Uc, nil) =:= 1) andalso
                ((Op =:= "l.fix.word") orelse
                    (Op =:= "l.val.bits") orelse
                    (Op =:= "h.refine") orelse
                    (Op =:= "l.copy")) andalso
                (is_list(As) andalso As =/= []) andalso
                (al_car(As) =:= [var, SubV])) of
                true -> xa_be_leaf_ut_sub_only_in_cs_p(Dn, Insts, al_wrap((I + 1)), N, Uc, Cs);
                false -> case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                    (maps:get(SubV, Uc, nil) =:= 1) andalso
                    maps:is_key(Dn, Cs) andalso
                    ((Op =:= "l.le") orelse
                        (Op =:= "l.lt") orelse
                        (Op =:= "l.ge") orelse
                        (Op =:= "l.gt") orelse
                        (Op =:= "l.eq") orelse
                        (Op =:= "l.ne")) andalso
                    (xa_list_len(As) =:= 2) andalso
                    ((al_nth(0, As) =:= [var, SubV]) orelse (al_nth(1, As) =:= [var, SubV]))) of
                    true -> true;
                    false -> xa_be_leaf_ut_sub_only_in_cs_p(SubV, Insts, al_wrap((I + 1)), N, Uc, Cs)
                end
            end
    end.

% local
xa_be_leaf_ut_scan_conj_subs(Insts, I, N, Bdef, Fdef, PAl, Uc, Cs, Nn, LeM, Aok) ->
    case (I >= N) of
        true -> Aok;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso
                (Op =:= "l.sub") andalso
                (xa_list_len(As) =:= 2) andalso
                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                (xa_air_v_op_tag(al_nth(1, As)) =:= var)) of
                true ->
                    Ra = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(0, As)), Fdef, PAl, 12),
                    Rb = xa_be_leaf_ut_root(xa_air_v_op_arg1(al_nth(1, As)), Fdef, PAl, 12),
                    case (maps:is_key(Ra, Nn) andalso
                        maps:is_key(Rb, Nn) andalso
                        maps:is_key((Rb ++ ("|" ++ Ra)), LeM) andalso
                        al_truthy(xa_be_leaf_ut_sub_only_in_cs_p(Dn, Insts, al_wrap((I + 1)), N, Uc, Cs))) of
                        true ->
                            xa_be_leaf_ut_scan_conj_subs(
                                Insts,
                                al_wrap((I + 1)),
                                N,
                                Bdef,
                                Fdef,
                                PAl,
                                Uc,
                                Cs,
                                Nn,
                                LeM,
                                al_put(Aok, Dn, true)
                            );
                        false -> xa_be_leaf_ut_scan_conj_subs(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, Cs, Nn, LeM, Aok)
                    end;
                false -> xa_be_leaf_ut_scan_conj_subs(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, Cs, Nn, LeM, Aok)
            end
    end.

%% Collect Rule 6a + Rule 6b arith-ok vars across block `insts`.
% local
xa_be_leaf_ut_blk_aok(Insts, N, Fdef, PAl, Uc, Aok) ->
    Bdef = al_car(xa_be_leaf_ut_scan_insts(Insts, 0, N, #{}, #{})),
    Aok1 = xa_be_leaf_ut_scan_clamps(Insts, 0, N, Bdef, Fdef, PAl, Uc, Aok),
    xa_be_leaf_ut_scan_conj_roots(Insts, 0, N, Bdef, Fdef, PAl, Uc, Aok1).

% local
xa_be_leaf_ut_scan_conj_roots(Insts, I, N, Bdef, Fdef, PAl, Uc, Aok) ->
    case (I >= N) of
        true -> Aok;
        false ->
            Ins = al_at(Insts, I),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Ds = xa_air_inst_dsts(Ins),
            Dn = case ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds))) of
                true -> xa_air_v_dst_name(al_car(Ds));
                false -> nil
            end,
            case ((not (Dn =:= nil orelse Dn =:= [])) andalso (Op =:= "l.and") andalso (xa_list_len(As) =:= 2)) of
                true ->
                    Cs = xa_be_leaf_ut_and_cs([Dn], Dn, Bdef, Uc, #{}),
                    Facts = case (al_len(Cs) >= 3) of
                        true -> xa_be_leaf_ut_cs_facts(maps:keys(Cs), Bdef, Fdef, PAl, #{}, #{});
                        false -> nil
                    end,
                    Aok1 = case (Facts =:= nil orelse Facts =:= []) of
                        true -> Aok;
                        false ->
                            xa_be_leaf_ut_scan_conj_subs(
                                Insts,
                                0,
                                N,
                                Bdef,
                                Fdef,
                                PAl,
                                Uc,
                                Cs,
                                al_car(Facts),
                                al_cdr(Facts),
                                Aok
                            )
                    end,
                    xa_be_leaf_ut_scan_conj_roots(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, Aok1);
                false -> xa_be_leaf_ut_scan_conj_roots(Insts, al_wrap((I + 1)), N, Bdef, Fdef, PAl, Uc, Aok)
            end
    end.

% local
xa_be_leaf_ut_ord_aok(Ord, Blks, Fdef, PAl, Uc, Aok) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> Aok;
        false ->
            Insts = xa_air_blk_insts(al_at(Blks, al_car(Ord))),
            xa_be_leaf_ut_ord_aok(
                al_cdr(Ord),
                Blks,
                Fdef,
                PAl,
                Uc,
                xa_be_leaf_ut_blk_aok(Insts, al_len(Insts), Fdef, PAl, Uc, Aok)
            )
    end.

%% Rewrite a scaled operand (`var` in `sc-m` as `'scaled`, or multiple-of-8 `imm-i`); returns new operand or nil.
% local
xa_be_leaf_ut_sc_op(O, ScM) ->
    Tg = xa_air_v_op_tag(O),
    case ((Tg =:= var) andalso (maps:get(xa_air_v_op_arg1(O), ScM, nil) =:= scaled)) of
        true -> O;
        false -> case (Tg =:= 'imm-i') of
            true -> Q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(O)),
            case (Q =:= nil orelse Q =:= []) of
                true -> nil;
                false -> ['imm-i', Q]
            end;
            false -> nil
        end
    end.

% local
xa_be_leaf_ut_raw_op_p(O, ScM) ->
    Tg = xa_air_v_op_tag(O),
    ((Tg =:= 'imm-i') orelse
        ((Tg =:= var) andalso (maps:get(xa_air_v_op_arg1(O), ScM, nil) =:= raw))).

%% Safe non-negative upper bound of a scaled operand from `ub-m`, or nil.
% local
xa_be_leaf_ut_op_ub(O, UbM) ->
    Tg = xa_air_v_op_tag(O),
    case (Tg =:= 'imm-i') of
        true -> Q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(O)),
        case ((not (Q =:= nil orelse Q =:= [])) andalso (Q >= 0) andalso (Q =< 1000000000000000)) of
            true -> Q;
            false -> nil
        end;
        false -> case (Tg =:= var) of
            true -> maps:get(xa_air_v_op_arg1(O), UbM, nil);
            false -> nil
        end
    end.

% local
xa_be_leaf_ut_ub_cap(V) ->
    case ((not (V =:= nil orelse V =:= [])) andalso (V >= 0) andalso (V =< 1000000000000000)) of
        true -> V;
        false -> nil
    end.

%% Rewrite one instruction for untagged `i64` execution; returns `(list new-inst sc-m b01-m sar-m ub-m)` or nil.
% local
xa_be_leaf_ut_rw_inst(Ins, ScM, B01M, SarM, UbM, Aok) ->
    Ds = xa_air_inst_dsts(Ins),
    case (not ((is_list(Ds) andalso Ds =/= []) andalso al_null(al_cdr(Ds)))) of
        true -> nil;
        false ->
            D0 = al_car(Ds),
            Dn = xa_air_v_dst_name(D0),
            Op = al_str(xa_air_inst_op(Ins)),
            As = xa_air_inst_args(Ins),
            Src = xa_air_inst_src(Ins),
            DI64 = [[Dn, "i64"]],
            case ((Op =:= "l.val.bits") orelse
                (Op =:= "l.fix.word") orelse
                (Op =:= "h.refine") orelse
                (Op =:= "l.copy")) of
                true -> case ((is_list(As) andalso As =/= []) andalso (xa_air_v_op_tag(al_car(As)) =:= var)) of
                    true ->
                        Sv = xa_air_v_op_arg1(al_car(As)),
                        Sk = maps:get(Sv, ScM, nil),
                        Su = maps:get(Sv, UbM, nil),
                        case ((Sk =:= scaled) orelse (Sk =:= raw)) of
                            true ->
                                [
                                    xa_air_mk_inst(DI64, "l.or", [al_car(As), ['imm-i', 0]], nil, Src, nil),
                                    al_put(ScM, Dn, Sk),
                                    B01M,
                                    SarM,
                                    case (Su =:= nil orelse Su =:= []) of
                                        true -> UbM;
                                        false -> al_put(UbM, Dn, Su)
                                    end
                                ];
                            false -> nil
                        end;
                    false -> nil
                end;
                false -> case (Op =:= "h.const") of
                    true -> case ((is_list(As) andalso As =/= []) andalso
                        (xa_air_v_op_tag(al_car(As)) =:= 'imm-i') andalso
                        al_truthy(xa_air_opt_l_af_s60_p(xa_air_v_op_arg1(al_car(As))))) of
                        true ->
                            Cv = xa_air_v_op_arg1(al_car(As)),
                            Ub1 = case ((Cv >= 0) andalso (Cv =< 1000000000000000)) of
                                true -> al_put(UbM, Dn, Cv);
                                false -> UbM
                            end,
                            [
                                xa_air_mk_inst(DI64, "l.or", [al_car(As), ['imm-i', 0]], nil, Src, nil),
                                al_put(ScM, Dn, scaled),
                                B01M,
                                SarM,
                                Ub1
                            ];
                        false -> nil
                    end;
                    false -> case ((Op =:= "l.zext") andalso
                        (xa_list_len(As) =:= 2) andalso
                        (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                        (maps:get(xa_air_v_op_arg1(al_nth(1, As)), ScM, nil) =:= b1)) of
                        true -> [Ins, al_put(ScM, Dn, raw), al_put(B01M, Dn, true), SarM, UbM];
                        false -> case ((Op =:= "l.shl") andalso
                            (xa_list_len(As) =:= 2) andalso
                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                            (al_nth(1, As) =:= ['imm-i', 3]) andalso
                            maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), B01M)) of
                            true -> [
                                xa_air_mk_inst(DI64, "l.or", [al_nth(0, As), ['imm-i', 0]], nil, Src, nil),
                                al_put(ScM, Dn, scaled),
                                B01M,
                                SarM,
                                al_put(UbM, Dn, 1)
                            ];
                            false -> case ((Op =:= "l.and") andalso
                                (xa_list_len(As) =:= 2) andalso
                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i') andalso
                                (not al_null(maps:get(xa_air_v_op_arg1(al_nth(0, As)), SarM, nil))) andalso
                                (not al_null(xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(1, As)))))) of
                                true -> Sv_1 = xa_air_v_op_arg1(al_nth(0, As)),
                                Sr = maps:get(Sv_1, SarM, nil),
                                Q = xa_be_leaf_ut_div8(xa_air_v_op_arg1(al_nth(1, As))),
                                U0 = xa_be_leaf_ut_op_ub(al_car(Sr), UbM),
                                Nu = case ((Q >= 0) andalso (Q =< 1000000000000000)) of
                                    true -> case ((not (U0 =:= nil orelse U0 =:= [])) andalso (U0 < Q)) of
                                        true -> U0;
                                        false -> Q
                                    end;
                                    false -> U0
                                end,
                                Ub1_1 = case (Nu =:= nil orelse Nu =:= []) of
                                    true -> UbM;
                                    false -> al_put(UbM, Dn, Nu)
                                end,
                                Ni = case (Q == -1) of
                                    true -> xa_air_mk_inst(DI64, "l.or", [[var, Sv_1], ['imm-i', 0]], nil, Src, nil);
                                    false -> xa_air_mk_inst(DI64, "l.and", [[var, Sv_1], ['imm-i', Q]], nil, Src, nil)
                                end,
                                [Ni, al_put(ScM, Dn, scaled), B01M, SarM, Ub1_1];
                                false -> case (((Op =:= "l.and") orelse (Op =:= "l.or") orelse (Op =:= "l.xor")) andalso
                                    (xa_list_len(As) =:= 2)) of
                                    true -> S0 = xa_be_leaf_ut_sc_op(al_nth(0, As), ScM),
                                    S1 = xa_be_leaf_ut_sc_op(al_nth(1, As), ScM),
                                    case ((not (S0 =:= nil orelse S0 =:= [])) andalso (not (S1 =:= nil orelse S1 =:= []))) of
                                        true -> U0_1 = xa_be_leaf_ut_op_ub(al_nth(0, As), UbM),
                                        U1 = xa_be_leaf_ut_op_ub(al_nth(1, As), UbM),
                                        Nu_1 = case (Op =:= "l.and") of
                                            true -> case ((not (U0_1 =:= nil orelse U0_1 =:= [])) andalso (not (U1 =:= nil orelse U1 =:= []))) of
                                                true -> case (U0_1 < U1) of
                                                    true -> U0_1;
                                                    false -> U1
                                                end;
                                                false -> case (not (U0_1 =:= nil orelse U0_1 =:= [])) of
                                                    true -> U0_1;
                                                    false -> case (not (U1 =:= nil orelse U1 =:= [])) of
                                                        true -> U1;
                                                        false -> nil
                                                    end
                                                end
                                            end;
                                            false -> case ((not (U0_1 =:= nil orelse U0_1 =:= [])) andalso (not (U1 =:= nil orelse U1 =:= []))) of
                                                true -> xa_be_leaf_ut_ub_cap((U0_1 + U1));
                                                false -> nil
                                            end
                                        end,
                                        Ub1_2 = case (Nu_1 =:= nil orelse Nu_1 =:= []) of
                                            true -> UbM;
                                            false -> al_put(UbM, Dn, Nu_1)
                                        end,
                                        [xa_air_mk_inst(DI64, Op, [S0, S1], nil, Src, nil), al_put(ScM, Dn, scaled), B01M, SarM, Ub1_2];
                                        false -> case (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(0, As), ScM)) andalso
                                            al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(1, As), ScM))) of
                                            true -> B01 = ((Op =:= "l.and") andalso
                                                (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                                (xa_air_v_op_tag(al_nth(1, As)) =:= var) andalso
                                                maps:is_key(xa_air_v_op_arg1(al_nth(0, As)), B01M) andalso
                                                maps:is_key(xa_air_v_op_arg1(al_nth(1, As)), B01M)),
                                            [
                                                Ins,
                                                al_put(ScM, Dn, raw),
                                                case al_truthy(B01) of
                                                    true -> al_put(B01M, Dn, true);
                                                    false -> B01M
                                                end,
                                                SarM,
                                                UbM
                                            ];
                                            false -> nil
                                        end
                                    end;
                                    false -> case (((Op =:= "l.eq") orelse
                                            (Op =:= "l.ne") orelse
                                            (Op =:= "l.lt") orelse
                                            (Op =:= "l.le") orelse
                                            (Op =:= "l.gt") orelse
                                            (Op =:= "l.ge")) andalso
                                        (xa_list_len(As) =:= 2)) of
                                        true -> S0_1 = xa_be_leaf_ut_sc_op(al_nth(0, As), ScM),
                                        S1_1 = xa_be_leaf_ut_sc_op(al_nth(1, As), ScM),
                                        case ((not (S0_1 =:= nil orelse S0_1 =:= [])) andalso (not (S1_1 =:= nil orelse S1_1 =:= []))) of
                                            true -> [xa_air_mk_inst(Ds, Op, [S0_1, S1_1], nil, Src, nil), al_put(ScM, Dn, b1), B01M, SarM, UbM];
                                            false -> case (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(0, As), ScM)) andalso
                                                al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(1, As), ScM))) of
                                                true -> [Ins, al_put(ScM, Dn, b1), B01M, SarM, UbM];
                                                false -> nil
                                            end
                                        end;
                                        false -> case ((Op =:= "l.select") andalso
                                            (xa_list_len(As) =:= 3) andalso
                                            (xa_air_v_op_tag(al_nth(0, As)) =:= var) andalso
                                            (maps:get(xa_air_v_op_arg1(al_nth(0, As)), ScM, nil) =:= b1)) of
                                            true -> S1_2 = xa_be_leaf_ut_sc_op(al_nth(1, As), ScM),
                                            S2 = xa_be_leaf_ut_sc_op(al_nth(2, As), ScM),
                                            case ((not (S1_2 =:= nil orelse S1_2 =:= [])) andalso (not (S2 =:= nil orelse S2 =:= []))) of
                                                true -> U1_1 = xa_be_leaf_ut_op_ub(al_nth(1, As), UbM),
                                                U2 = xa_be_leaf_ut_op_ub(al_nth(2, As), UbM),
                                                Ub1_3 = case ((not (U1_1 =:= nil orelse U1_1 =:= [])) andalso (not (U2 =:= nil orelse U2 =:= []))) of
                                                    true ->
                                                        al_put(UbM, Dn, case (U1_1 > U2) of
    true -> U1_1;
    false -> U2
end);
                                                    false -> UbM
                                                end,
                                                [
                                                    xa_air_mk_inst(DI64, "l.select", [al_nth(0, As), S1_2, S2], nil, Src, nil),
                                                    al_put(ScM, Dn, scaled),
                                                    B01M,
                                                    SarM,
                                                    Ub1_3
                                                ];
                                                false -> case (al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(1, As), ScM)) andalso
                                                    al_truthy(xa_be_leaf_ut_raw_op_p(al_nth(2, As), ScM))) of
                                                    true -> [Ins, al_put(ScM, Dn, raw), B01M, SarM, UbM];
                                                    false -> nil
                                                end
                                            end;
                                            false -> case (maps:is_key(Dn, Aok) andalso
                                                ((Op =:= "l.add") orelse (Op =:= "l.sub")) andalso
                                                (xa_list_len(As) =:= 2)) of
                                                true -> S0_2 = xa_be_leaf_ut_sc_op(al_nth(0, As), ScM),
                                                S1_3 = xa_be_leaf_ut_sc_op(al_nth(1, As), ScM),
                                                case ((not (S0_2 =:= nil orelse S0_2 =:= [])) andalso (not (S1_3 =:= nil orelse S1_3 =:= []))) of
                                                    true -> [xa_air_mk_inst(DI64, Op, [S0_2, S1_3], nil, Src, nil), al_put(ScM, Dn, scaled), B01M, SarM, UbM];
                                                    false -> nil
                                                end;
                                                false -> case ((Op =:= "l.shl") andalso
                                                    (xa_list_len(As) =:= 2) andalso
                                                    (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                                                    true -> S0_3 = xa_be_leaf_ut_sc_op(al_nth(0, As), ScM),
                                                    Sh = xa_air_v_op_arg1(al_nth(1, As)),
                                                    U0_2 = xa_be_leaf_ut_op_ub(al_nth(0, As), UbM),
                                                    UbOk = ((not (U0_2 =:= nil orelse U0_2 =:= [])) andalso
                                                        (Sh >= 1) andalso
                                                        (Sh =< 30) andalso
                                                        (U0_2 =< (1000000000000000 bsr (Sh band 63)))),
                                                    case ((not (S0_3 =:= nil orelse S0_3 =:= [])) andalso (maps:is_key(Dn, Aok) orelse al_truthy(UbOk))) of
                                                        true ->
                                                            [
                                                                xa_air_mk_inst(DI64, "l.shl", [S0_3, al_nth(1, As)], nil, Src, nil),
                                                                al_put(ScM, Dn, scaled),
                                                                B01M,
                                                                SarM,
                                                                case al_truthy(UbOk) of
                                                                    true -> al_put(UbM, Dn, al_wrap((U0_2 bsl (Sh band 63))));
                                                                    false -> UbM
                                                                end
                                                            ];
                                                        false -> nil
                                                    end;
                                                    false -> case ((Op =:= "l.sar") andalso
                                                        (xa_list_len(As) =:= 2) andalso
                                                        (xa_air_v_op_tag(al_nth(1, As)) =:= 'imm-i')) of
                                                        true -> S0_4 = xa_be_leaf_ut_sc_op(al_nth(0, As), ScM),
                                                        Sh_1 = xa_air_v_op_arg1(al_nth(1, As)),
                                                        case ((not (S0_4 =:= nil orelse S0_4 =:= [])) andalso (Sh_1 >= 1) andalso (Sh_1 =< 60)) of
                                                            true ->
                                                                [
                                                                    xa_air_mk_inst(DI64, "l.sar", [S0_4, al_nth(1, As)], nil, Src, nil),
                                                                    al_put(ScM, Dn, 'sar-tmp'),
                                                                    B01M,
                                                                    al_put(SarM, Dn, al_cons(S0_4, Sh_1)),
                                                                    UbM
                                                                ];
                                                            false -> nil
                                                        end;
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
    end.

% local
xa_be_leaf_ut_rw_insts(Insts, I, N, ScM, B01M, SarM, UbM, Aok, Acc) ->
    case (I >= N) of
        true -> [lists:reverse(Acc), ScM, B01M, SarM, UbM];
        false ->
            R = xa_be_leaf_ut_rw_inst(al_at(Insts, I), ScM, B01M, SarM, UbM, Aok),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    xa_be_leaf_ut_rw_insts(
                        Insts,
                        al_wrap((I + 1)),
                        N,
                        al_nth(1, R),
                        al_nth(2, R),
                        al_nth(3, R),
                        al_nth(4, R),
                        Aok,
                        al_cons(al_nth(0, R), Acc)
                    )
            end
    end.

%% Emit initial `l.or x 0` alias instructions for peeled guard `l.val.bits` vars onto `acc`.
% local
xa_be_leaf_ut_alias_insts(Aliases, ScM, Acc) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> al_cons(lists:reverse(Acc), ScM);
        false ->
            A = al_car(Aliases),
            Dn = al_car(A),
            Pn = al_cdr(A),
            Ins = xa_air_mk_inst([[Dn, "i64"]], "l.or", [[var, Pn], ['imm-i', 0]], nil, nil, nil),
            xa_be_leaf_ut_alias_insts(al_cdr(Aliases), al_put(ScM, Dn, scaled), al_cons(Ins, Acc))
    end.

%% Retype entry parameters `val -> i64` and seed `sc-m` with `'scaled`.
% local
xa_be_leaf_ut_retype_params(Fps, ScM, Acc) ->
    case (Fps =:= nil orelse Fps =:= []) of
        true -> al_cons(lists:reverse(Acc), ScM);
        false ->
            Pn = xa_air_v_param_name(al_car(Fps)),
            xa_be_leaf_ut_retype_params(al_cdr(Fps), al_put(ScM, Pn, scaled), al_cons([Pn, "i64", nil], Acc))
    end.

% local
xa_be_leaf_ut_rw_blks(Ord, Idx, Blks, BodyBid, Nfps, AlInsts, ScM, B01M, SarM, UbM, Aok, Acc) ->
    case (Ord =:= nil orelse Ord =:= []) of
        true -> xa_air_list_to_vec(lists:reverse(Acc));
        false ->
            B = al_car(Ord),
            Blk = al_at(Blks, B),
            Insts = xa_air_blk_insts(Blk),
            R = xa_be_leaf_ut_rw_insts(Insts, 0, al_len(Insts), ScM, B01M, SarM, UbM, Aok, nil),
            case (R =:= nil orelse R =:= []) of
                true -> nil;
                false ->
                    Tm = xa_air_blk_term(Blk),
                    Top = al_str(xa_air_term_op(Tm)),
                    Ta = xa_air_term_args(Tm),
                    RetOk = case (Top =:= "ret") of
                        true ->
                            ((xa_list_len(Ta) =:= 1) andalso
                                (xa_air_v_op_tag(al_car(Ta)) =:= var) andalso
                                (maps:get(xa_air_v_op_arg1(al_car(Ta)), al_nth(1, R), nil) =:= scaled));
                        false -> true
                    end,
                    case (not al_truthy(RetOk)) of
                        true -> nil;
                        false ->
                            IsE = (B =:= BodyBid),
                            Ni = case al_truthy(IsE) of
                                true -> xa_air_list_to_vec(xa_append_fast(AlInsts, al_nth(0, R)));
                                false -> xa_air_list_to_vec(al_nth(0, R))
                            end,
                            Nb = xa_air_mk_blk(
                                Idx,
                                xa_air_blk_name(Blk),
                                case al_truthy(IsE) of
                                    true -> Nfps;
                                    false -> nil
                                end,
                                Ni,
                                Tm,
                                xa_air_blk_attrs(Blk)
                            ),
                            xa_be_leaf_ut_rw_blks(
                                al_cdr(Ord),
                                al_wrap((Idx + 1)),
                                Blks,
                                BodyBid,
                                Nfps,
                                nil,
                                al_nth(1, R),
                                al_nth(2, R),
                                al_nth(3, R),
                                al_nth(4, R),
                                Aok,
                                al_cons(Nb, Acc)
                            )
                    end
            end
    end.

% local
xa_be_leaf_ut_al_map(Aliases, M) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> M;
        false -> xa_be_leaf_ut_al_map(al_cdr(Aliases), al_put(M, al_car(al_car(Aliases)), al_cdr(al_car(Aliases))))
    end.

%% Sound untagged `i64 -> i64` AIR-L specialization for pure-scalar `i64`/`int` leaf exports.
%% Eliminates entry fixnum guards, `shl 3`, `sar 3`, and `and -8` when bit-exactness is proven for all 61-bit inputs.
xa_be_leaf_untag_air(Fn, Params, RetTy) ->
    case (not (((RetTy =:= "i64") orelse (RetTy =:= "int")) andalso
        al_truthy(xa_be_leaf_ut_params_i64_p(Params)) andalso
        al_truthy(xa_be_x64_leaf_air_ok_p(Fn, Params, RetTy)))) of
        true -> nil;
        false ->
            Blks = xa_air_fn_blocks(Fn),
            Nb = al_len(Blks),
            Bi = xa_air_fn_blkidx(Fn),
            Ic = xa_air_opt_l_ic_incnts(Blks, 0, Nb, Bi, #{}),
            Pl = xa_be_leaf_ut_peel(0, Blks, Bi, Ic, #{}, 8, nil),
            BodyBid = al_nth(0, Pl),
            Aliases = lists:reverse(al_nth(1, Pl)),
            Rc = xa_be_leaf_ut_reach([BodyBid], Blks, Bi, #{}, nil),
            Ord = al_cdr(Rc),
            case (not al_truthy(xa_be_leaf_ut_cfg_ok_p(Ord, BodyBid, Blks))) of
                true -> nil;
                false ->
                    PAl = xa_be_leaf_ut_al_map(Aliases, #{}),
                    Sc = xa_be_leaf_ut_scan_ord(Ord, Blks, #{}, #{}),
                    Aok = xa_be_leaf_ut_ord_aok(Ord, Blks, al_car(Sc), PAl, al_cdr(Sc), #{}),
                    Pr = xa_be_leaf_ut_retype_params(xa_air_fn_params(Fn), #{}, nil),
                    Ar = xa_be_leaf_ut_alias_insts(Aliases, al_cdr(Pr), nil),
                    Nblks = xa_be_leaf_ut_rw_blks(
                        Ord,
                        0,
                        Blks,
                        BodyBid,
                        al_car(Pr),
                        al_car(Ar),
                        al_cdr(Ar),
                        #{},
                        #{},
                        #{},
                        Aok,
                        nil
                    ),
                    case (Nblks =:= nil orelse Nblks =:= []) of
                        true -> nil;
                        false ->
                            Fn0 = xa_air_mk_fn(
                                xa_air_fn_name(Fn),
                                al_car(Pr),
                                ["i64"],
                                0,
                                0,
                                Nblks,
                                nil,
                                nil,
                                nil,
                                ["noguard", "loop-opt"]
                            ),
                            Fn1 = xa_air_opt_dce_fn(xa_air_opt_l_fn_core(xa_air_opt_rebuild_fn(Fn0, Nblks))),
                            Chk = xa_air_verify_mod_opts(xa_air_mk_mod("untag_chk", nil, [Fn1], ["privileged"]), true),
                            case al_truthy(al_car(Chk)) of
                                true -> Fn1;
                                false -> nil
                            end
                    end
            end
    end.

%% Try compiling an untagged x86-64 leaf clone (no `shl 3` on args, no `sar 3` on return); returns MIR or nil.
xa_be_x64_leaf_untag_clone_try(D, Flbl, Idx, Td) ->
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    CSym = xa_ffi_exp_c_sym(D),
    Win64P = case (not (Td =:= nil orelse Td =:= [])) of true -> xa_tgt_win64_abi_p(Td); false -> nil end,
    Hit = maps:get(Flbl, Idx, nil),
    case ((is_list(Hit) andalso Hit =/= []) andalso
        (not al_truthy(Win64P)) andalso
        al_truthy(xa_be_x64_leaf_sig_ok_td_p(Params, RetTy, nil, 0, 0)) andalso
        (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))))) of
        true ->
            Lfn = xa_be_leaf_untag_air(al_car(Hit), Params, RetTy),
            case (Lfn =:= nil orelse Lfn =:= []) of
                true -> nil;
                false -> xa_be_x64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Params, "void", nil, Td, true)
            end;
        false -> nil
    end.

%% Try compiling an untagged AArch64 leaf clone (no `lsl #3` on args, no `asr #3` on return); returns MIR or nil.
xa_be_a64_leaf_untag_clone_try(D, Flbl, Idx) ->
    Params = xa_ffi_exp_params(D),
    RetTy = al_str(xa_ffi_exp_ret(D)),
    CSym = xa_ffi_exp_c_sym(D),
    Hit = case (Idx =:= nil orelse Idx =:= []) of
        true -> nil;
        false -> maps:get(Flbl, Idx, nil)
    end,
    case ((is_list(Hit) andalso Hit =/= []) andalso
        al_truthy(xa_be_a64_leaf_sig_ok_p(Params, RetTy, 0)) andalso
        (string:lowercase(al_str(xa_air_fn_name(al_car(Hit)))) =:= string:lowercase(al_str(xa_ffi_exp_alien_fn(D))))) of
        true ->
            Lfn = xa_be_leaf_untag_air(al_car(Hit), Params, RetTy),
            case (Lfn =:= nil orelse Lfn =:= []) of
                true -> nil;
                false -> xa_be_a64_leaf_compile_clone_opts(Lfn, Flbl, CSym, Params, "void", true)
            end;
        false -> nil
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

