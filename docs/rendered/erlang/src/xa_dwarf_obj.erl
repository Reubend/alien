% [Alien pure view (erlang) | 79 fns, 0 structs | 6 effectful]
-module(alien_mod).
-export([xa_dwo_rd/3, xa_dwo_rd_loop/4, xa_dwo_cstr_at/2, xa_dwo_shdr/3, xa_dwo_shdrs/5, xa_dwo_sec_data/2, xa_dwo_sec_names/4, xa_dwo_layout_ok_p/2, xa_dwo_syms/4, xa_dwo_code_labels/2, xa_dwo_fid_names/3, xa_dwo_sym_names/2, xa_dwo_split_xdbg_locals/3, xa_dwo_split_xdbg_bundle/1, xa_dwo_param_dies/7, xa_dwo_var_dies/8, xa_dwo_inl_dies_kids/5, xa_dwo_inl_dies/6, xa_dwo_dies/11, xa_dwo_cu_info/8, xa_dwo_cu_info_pm/7, xa_dwo_line_rows/6, xa_dwo_line/4, xa_dwo_aranges/3, xa_dwo_aranges_rel/3, xa_dwo_frame_rel/2, xa_dwo_bytes/1, xa_dwo_debug_sections/8, xa_dwo_zero/2, xa_dwo_field_map/2, xa_dwo_zero_loop/5, xa_dwo_rel_runs/1, xa_dwo_sym_index/1, xa_dwo_target_sym/1, xa_dwo_rela/3, xa_dwo_shift_rela/3, xa_dwo_new_name/2, xa_dwo_symtab/5, xa_dwo_symtab_rest/7, xa_dwo_rec_map/2, xa_dwo_keep/3, xa_dwo_sections/10, xa_dwo_assemble/2, xa_dwo_set_nth/5, xa_dw_patch_ehdr_n/4, xa_dwo_build_extra/7, xa_dwarf_obj_add_ext/3, xa_dwarf_obj_add/2, xa_dwo_add_checked/5, xa_dwo_m_layout_ok_p/1, xa_dwo_m_leaf_d/1, xa_dwo_m_name16/1, xa_dwo_m_nlists/6, xa_dwo_m_rel1/1, xa_dwo_m_bundle_syms/5, xa_dwo_m_symtab_lmap/2, xa_dwo_m_cu_info/9, xa_dwo_m_line_rows/7, xa_dwo_m_line/5, xa_dwo_m_ranges/5, xa_dwo_m_aranges/4, xa_dwo_m_aranges_tuples/5, xa_dwo_m_frame_rels/3, xa_dwo_m_debug_sections/9, xa_dwo_m_sym_name_set/2, xa_dwo_m_rename_map/7, xa_dwo_m_shift_bss_syms/3, xa_dwo_m_drop/2, xa_dwo_m_syms_to_list/4, xa_dwo_m_enc_rel/1, xa_dwo_m_header/11, xa_dwo_m_push_sects/2, xa_dwo_m_assemble/3, xa_dwarf_obj_macho_add_ext/4, xa_dwarf_obj_cli_dbg/1, xa_dwo_apple_target_p/1, xa_dwarf_obj_cli_opt/3, xa_dwarf_obj_add_file/2, xa_dwarf_obj_cli_post/2]).

%% Unsigned little-endian integer of `n` bytes at `off`.
xa_dwo_rd(B, Off, N) ->
    xa_dwo_rd_loop(B, Off, al_wrap((N - 1)), 0).

%% Accumulate bytes from the most significant one down.
xa_dwo_rd_loop(B, Off, K, Acc) ->
    case (K < 0) of
        true -> Acc;
        false ->
            xa_dwo_rd_loop(
                B,
                Off,
                al_wrap((K - 1)),
                al_wrap((al_wrap((Acc * 256)) + al_at(B, al_wrap((Off + K)))))
            )
    end.

%% NUL-terminated string of `b` at `off`.
xa_dwo_cstr_at(B, Off) ->
    E = string_find(B, bytes_byte(0), Off),
    al_sub(B, Off, case (E < 0) of
    true -> al_len(B);
    false -> E
end).

%% Section header `i` as `#(name type flags addr off size link info align entsize)` (name is the shstrtab offset).
xa_dwo_shdr(B, Shoff, I) ->
    H = al_wrap((Shoff + al_wrap((I * 64)))),
    al_vec([
        xa_dwo_rd(B, H, 4),
        xa_dwo_rd(B, al_wrap((H + 4)), 4),
        xa_dwo_rd(B, al_wrap((H + 8)), 8),
        xa_dwo_rd(B, al_wrap((H + 16)), 8),
        xa_dwo_rd(B, al_wrap((H + 24)), 8),
        xa_dwo_rd(B, al_wrap((H + 32)), 8),
        xa_dwo_rd(B, al_wrap((H + 40)), 4),
        xa_dwo_rd(B, al_wrap((H + 44)), 4),
        xa_dwo_rd(B, al_wrap((H + 48)), 8),
        xa_dwo_rd(B, al_wrap((H + 56)), 8)
    ]).

%% All section headers of the object, in index order.
xa_dwo_shdrs(B, Shoff, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_dwo_shdrs(B, Shoff, al_wrap((I + 1)), N, al_cons(xa_dwo_shdr(B, Shoff, I), Acc))
    end.

%% Contents of a section header record ("" for SHT_NOBITS).
xa_dwo_sec_data(B, H) ->
    case (al_at(H, 1) =:= 8) of
        true -> "";
        false -> al_sub(B, al_at(H, 4), al_wrap((al_at(H, 4) + al_at(H, 5))))
    end.

%% Names of the sections, resolved through `.shstrtab`.
xa_dwo_sec_names(B, Hs, Stroff, Acc) ->
    case (Hs =:= nil orelse Hs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dwo_sec_names(
                B,
                al_cdr(Hs),
                Stroff,
                al_cons(xa_dwo_cstr_at(B, al_wrap((Stroff + al_at(al_car(Hs), 0)))), Acc)
            )
    end.

%% True when the object has exactly the ten-section layout the Alien object writer emits for x86-64 (EM_X86_64) and
%% AArch64 (EM_AARCH64), optionally followed by the Wave 4A-1 `.note.alien.leaf` leaf metadata section.
xa_dwo_layout_ok_p(B, Names) ->
    case (al_len(B) >= 64) of
        true ->
            case al_truthy(string_eq_at(B, 0, (bytes_byte(127) ++ "ELF"))) of
                true ->
                    case (xa_dwo_rd(B, 16, 2) =:= 1) of
                        true ->
                            case ((xa_dwo_rd(B, 18, 2) =:= 62) orelse (xa_dwo_rd(B, 18, 2) =:= 183)) of
                                true ->
                                    begin
                                        Base = [
                                            "",
                                            ".text",
                                            ".data",
                                            ".bss",
                                            ".rela.text",
                                            ".rela.data",
                                            ".symtab",
                                            ".strtab",
                                            ".shstrtab",
                                            ".note.GNU-stack"
                                        ],
                                        ((Names =:= Base) orelse (Names =:= xa_append_fast(Base, [".note.alien.leaf"])))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Symbols of `.symtab` as `#(name info other shndx value size)` records, in index order.
xa_dwo_syms(St, Strs, Off, Acc) ->
    case (al_wrap((Off + 24)) > al_len(St)) of
        true -> lists:reverse(Acc);
        false ->
            xa_dwo_syms(
                St,
                Strs,
                al_wrap((Off + 24)),
                al_cons(al_vec([
                    xa_dwo_cstr_at(Strs, xa_dwo_rd(St, Off, 4)),
                    al_at(St, al_wrap((Off + 4))),
                    al_at(St, al_wrap((Off + 5))),
                    xa_dwo_rd(St, al_wrap((Off + 6)), 2),
                    xa_dwo_rd(St, al_wrap((Off + 8)), 8),
                    xa_dwo_rd(St, al_wrap((Off + 16)), 8)
                ]), Acc)
            )
    end.

%% Address -> labels map of the `.text` function symbols (jump-table landing and dot labels excluded).
xa_dwo_code_labels(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false ->
            S = al_car(Syms),
            xa_dwo_code_labels(
                al_cdr(Syms),
                case (((al_at(S, 1) band 15) =:= 2) andalso
                    (al_at(S, 3) =:= 1) andalso
                    al_truthy(xa_dw_fn_label_p(al_at(S, 0)))) of
                    true -> al_put(M, al_at(S, 4), al_cons(al_at(S, 0), maps:get(al_at(S, 4), M, nil)));
                    false -> M
                end
            )
    end.

%% fid -> source name map from the `xen_<fid>` name strings in `.data`.
xa_dwo_fid_names(Syms, Data, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false ->
            S = al_car(Syms),
            Fid = case ((al_at(S, 3) =:= 2) andalso al_truthy(xa_dw_prefix_p(al_at(S, 0), "xen_"))) of
                true -> xa_dw_digits(al_at(S, 0), 4);
                false -> nil
            end,
            xa_dwo_fid_names(
                al_cdr(Syms),
                Data,
                case (al_truthy(Fid) andalso (al_at(S, 4) < al_len(Data))) of
                    true -> al_put(M, Fid, xa_dwo_cstr_at(Data, al_at(S, 4)));
                    false -> M
                end
            )
    end.

%% Names of all symbols, for the lambda-owner scan.
xa_dwo_sym_names(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xa_dwo_sym_names(al_cdr(Syms), al_cons(al_at(al_car(Syms), 0), Acc))
    end.

%% Split `xdbg_*` debug labels out of an ObjBundle's `locals` symbol list: returns `(clean-bundle . xdbg-tbl)`
%% where `xdbg-tbl` maps each `xdbg_*` label name to its `.text` offset. Non-`-g` bundles have no `xdbg_*` labels.
xa_dwo_split_xdbg_locals(Locals, Keep, Tbl) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> al_cons(lists:reverse(Keep), Tbl);
        false ->
            S = al_car(Locals),
            Nm = xa_obj_sym_name(S),
            case (is_list(Nm) andalso al_truthy(xa_dw_prefix_p(Nm, "xdbg_"))) of
                true -> xa_dwo_split_xdbg_locals(al_cdr(Locals), Keep, al_put(Tbl, Nm, xa_obj_sym_off(S)));
                false -> xa_dwo_split_xdbg_locals(al_cdr(Locals), al_cons(S, Keep), Tbl)
            end
    end.

%% Return `(clean-bundle . xdbg-tbl)` with all `xdbg_*` symbols moved out of `bundle`'s `locals` list.
xa_dwo_split_xdbg_bundle(Bundle) ->
    Sp = xa_dwo_split_xdbg_locals(xa_obj_b_locals(Bundle), nil, #{}),
    case (al_len(al_cdr(Sp)) =:= 0) of
        true -> al_cons(Bundle, al_cdr(Sp));
        false -> al_cons(xa_dwo_set_nth(Bundle, 12, al_car(Sp), 0, nil), al_cdr(Sp))
    end.

%% Parameter DIEs with `DW_FORM_strp` and optional `.debug_loc` / `.debug_str` relocations (`elf-rel` true for
%% ELF64/COFF, nil for Mach-O 64): returns `#(bytes st1 rels1)`.
xa_dwo_param_dies(Ps, TyMap, Pos, ElfRel, St, Acc, Rel) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Acc)), St, Rel]);
        false ->
            P = al_car(Ps),
            Sr = xa_dw_strtab_add(al_car(P), St),
            Ty = xa_dw_param_ty(P, TyMap),
            Lo = xa_dw_param_loc(P),
            HasLoc = (not (Lo =:= nil orelse Lo =:= [])),
            Die = case al_truthy(HasLoc) of
                true -> xa_dw_join([xa_dw_u8(5), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty), xa_dw_u32(Lo)]);
                false -> xa_dw_join([xa_dw_u8(6), xa_dw_u32(al_car(Sr)), xa_dw_u32(Ty)])
            end,
            Rel0 = case al_truthy(ElfRel) of
                true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], Rel);
                false -> Rel
            end,
            Rel1 = case (al_truthy(ElfRel) andalso al_truthy(HasLoc)) of
                true -> al_cons([al_wrap((Pos + 9)), 10, loc, Lo], Rel0);
                false -> Rel0
            end,
            xa_dwo_param_dies(
                al_cdr(Ps),
                TyMap,
                al_wrap((Pos + al_len(Die))),
                ElfRel,
                al_cdr(Sr),
                al_cons(Die, Acc),
                Rel1
            )
    end.

%% Local variable DIEs with `DW_FORM_strp`, optional `.debug_loc`, `.debug_str`, and `DW_TAG_lexical_block`
%% `low_pc` relocations: returns `#(bytes st1 rels1)`.
xa_dwo_var_dies(Vs, TyMap, Pos, ElfRel, Mrel1, St, Acc, Rel) ->
    case (Vs =:= nil orelse Vs =:= []) of
        true -> al_vec([xa_dw_join(lists:reverse(Acc)), St, Rel]);
        false ->
            V = al_car(Vs),
            Sr = xa_dw_strtab_add(al_at(V, 0), St),
            Ty0 = maps:get(al_at(V, 3), TyMap, nil),
            Ty = case is_number(Ty0) of
                true -> Ty0;
                false -> maps:get("val", TyMap, nil)
            end,
            File = case (al_at(V, 1) > 0) of
                true -> al_at(V, 1);
                false -> 1
            end,
            Line = case (al_at(V, 2) > 0) of
                true -> al_at(V, 2);
                false -> 1
            end,
            Expr = al_at(V, 5),
            Vdie = case is_list(Expr) of
                true ->
                    xa_dw_join(
                        [
                            xa_dw_u8(9),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_uleb(File),
                            xa_dw_uleb(Line),
                            xa_dw_u32(Ty),
                            xa_dw_uleb(al_len(Expr)),
                            Expr
                        ]
                    );
                false ->
                    xa_dw_join(
                        [
                            xa_dw_u8(8),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_uleb(File),
                            xa_dw_uleb(Line),
                            xa_dw_u32(Ty),
                            xa_dw_u32(al_at(V, 4))
                        ]
                    )
            end,
            BlkP = case (al_len(V) > 8) of true -> al_at(V, 6); false -> nil end,
            Vpos = case al_truthy(BlkP) of
                true -> al_wrap((Pos + 13));
                false -> Pos
            end,
            Die = case al_truthy(BlkP) of
                true ->
                    xa_dw_join(
                        [
                            xa_dw_u8(13),
                            xa_dw_u64(al_at(V, 7)),
                            xa_dw_u32(al_wrap((al_at(V, 8) - al_at(V, 7)))),
                            Vdie,
                            xa_dw_u8(0)
                        ]
                    );
                false -> Vdie
            end,
            Rel0 = case al_truthy(BlkP) of
                true ->
                    al_cons(case (Mrel1 =:= nil orelse Mrel1 =:= []) of
    true -> [al_wrap((Pos + 1)), 1, text, al_at(V, 7)];
    false -> al_cons(al_wrap((Pos + 1)), Mrel1)
end, Rel);
                false -> Rel
            end,
            Rel1 = case al_truthy(ElfRel) of
                true -> al_cons([al_wrap((Vpos + 1)), 10, str, al_car(Sr)], Rel0);
                false -> Rel0
            end,
            Rel2 = case (al_truthy(ElfRel) andalso (not is_list(Expr))) of
                true -> al_cons([al_wrap((Vpos + al_wrap((al_len(Vdie) - 4)))), 10, loc, al_at(V, 4)], Rel1);
                false -> Rel1
            end,
            xa_dwo_var_dies(
                al_cdr(Vs),
                TyMap,
                al_wrap((Pos + al_len(Die))),
                ElfRel,
                Mrel1,
                al_cdr(Sr),
                al_cons(Die, Acc),
                Rel2
            )
    end.

%% Mutual helper for nested `DW_TAG_inlined_subroutine` DIEs with relocations (`mrel1` non-nil for Mach-O 64).
xa_dwo_inl_dies_kids(Kids, AbsMap, Pos, Mrel1, Rel) ->
    xa_dwo_inl_dies(Kids, AbsMap, Pos, Mrel1, nil, Rel).

%% `DW_TAG_inlined_subroutine` DIEs with `DW_AT_low_pc` relocations (ELF64 when `mrel1` is nil, Mach-O 64 otherwise).
xa_dwo_inl_dies(Nodes, AbsMap, Pos, Mrel1, Acc, Rel) ->
    case (Nodes =:= nil orelse Nodes =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Acc)), Rel);
        false ->
            Nd = al_car(Nodes),
            Aoff = maps:get(al_at(Nd, 0), AbsMap, nil),
            Kids = al_at(Nd, 5),
            Cf = case (al_at(Nd, 1) > 0) of
                true -> al_at(Nd, 1);
                false -> 1
            end,
            Cl = case (al_at(Nd, 2) > 0) of
                true -> al_at(Nd, 2);
                false -> 1
            end,
            Lo = al_at(Nd, 3),
            Hi = al_at(Nd, 4),
            case ((not is_number(Aoff)) orelse (Lo >= Hi)) of
                true -> xa_dwo_inl_dies(al_cdr(Nodes), AbsMap, Pos, Mrel1, Acc, Rel);
                false ->
                    Head = xa_dw_join(
                        [
                            xa_dw_u8(
                                case (Kids =:= nil orelse Kids =:= []) of
                                    true -> 11;
                                    false -> 12
                                end
                            ),
                            xa_dw_u32(Aoff),
                            xa_dw_u64(Lo),
                            xa_dw_u32(al_wrap((Hi - Lo))),
                            xa_dw_uleb(Cf),
                            xa_dw_uleb(Cl)
                        ]
                    ),
                    Lp = al_wrap((Pos + 5)),
                    Rel1 = al_cons(case (Mrel1 =:= nil orelse Mrel1 =:= []) of
    true -> [Lp, 1, text, Lo];
    false -> al_cons(Lp, Mrel1)
end, Rel),
                    Kr = case (Kids =:= nil orelse Kids =:= []) of
                        true -> al_cons("", Rel1);
                        false -> xa_dwo_inl_dies_kids(Kids, AbsMap, al_wrap((Pos + al_len(Head))), Mrel1, Rel1)
                    end,
                    Die = case (Kids =:= nil orelse Kids =:= []) of
                        true -> Head;
                        false -> xa_dw_join([Head, al_car(Kr), xa_dw_u8(0)])
                    end,
                    xa_dwo_inl_dies(
                        al_cdr(Nodes),
                        AbsMap,
                        al_wrap((Pos + al_len(Die))),
                        Mrel1,
                        al_cons(Die, Acc),
                        al_cdr(Kr)
                    )
            end
    end.

%% Subprogram DIEs of the records from DIE offset `pos` with optional children (`pm`, `vm`, `inlm`), threading
%% `.debug_str` builder `st`: returns `#(bytes-list st1 rels1)`.
xa_dwo_dies(Fs, Pm, Vm, Inlm, TyMap, AbsMap, Pos, Mrel1, St, Parts, Rel) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> al_vec([lists:reverse(Parts), St, Rel]);
        false ->
            F = al_car(Fs),
            ElfRel = (Mrel1 =:= nil orelse Mrel1 =:= []),
            HasLine = (al_at(F, 5) > 0),
            Ps = case (al_truthy(HasLine) andalso is_map(Pm)) of
                true -> maps:get(al_at(F, 0), Pm, nil);
                false -> nil
            end,
            Vs = case (al_truthy(HasLine) andalso is_map(Vm)) of
                true -> maps:get(al_at(F, 0), Vm, nil);
                false -> nil
            end,
            Inls = case (al_truthy(HasLine) andalso is_map(Inlm)) of
                true -> maps:get(al_at(F, 0), Inlm, nil);
                false -> nil
            end,
            Lp = al_wrap((5 + case al_truthy(HasLine) of
    true -> al_wrap((al_len(xa_dw_uleb(al_at(F, 4))) + al_len(xa_dw_uleb(al_at(F, 5)))));
    false -> 0
end)),
            R0 = al_cons(case al_truthy(ElfRel) of
    true -> [al_wrap((Pos + Lp)), 1, text, al_at(F, 0)];
    false -> al_cons(al_wrap((Pos + Lp)), Mrel1)
end, Rel),
            case ((Ps =:= nil orelse Ps =:= []) andalso
                (Vs =:= nil orelse Vs =:= []) andalso
                (Inls =:= nil orelse Inls =:= [])) of
                true ->
                    Dr = xa_dw_subprogram_die(F, St),
                    Die = al_car(Dr),
                    R1 = case al_truthy(ElfRel) of
                        true -> al_cons([al_wrap((Pos + 1)), 10, str, xa_dwo_rd(Die, 1, 4)], R0);
                        false -> R0
                    end,
                    xa_dwo_dies(
                        al_cdr(Fs),
                        Pm,
                        Vm,
                        Inlm,
                        TyMap,
                        AbsMap,
                        al_wrap((Pos + al_len(Die))),
                        Mrel1,
                        al_cdr(Dr),
                        al_cons(Die, Parts),
                        R1
                    );
                false ->
                    Sr = xa_dw_strtab_add(al_at(F, 2), St),
                    Hdr = xa_dw_join(
                        [
                            xa_dw_u8(4),
                            xa_dw_u32(al_car(Sr)),
                            xa_dw_uleb(al_at(F, 4)),
                            xa_dw_uleb(al_at(F, 5)),
                            xa_dw_u64(al_at(F, 0)),
                            xa_dw_u32(al_wrap((al_at(F, 1) - al_at(F, 0)))),
                            xa_dw_u8(1),
                            xa_dw_u8(156)
                        ]
                    ),
                    R1_1 = case al_truthy(ElfRel) of
                        true -> al_cons([al_wrap((Pos + 1)), 10, str, al_car(Sr)], R0);
                        false -> R0
                    end,
                    P1 = al_wrap((Pos + al_len(Hdr))),
                    Pr = case (Ps =:= nil orelse Ps =:= []) of
                        true -> al_vec(["", al_cdr(Sr), R1_1]);
                        false -> xa_dwo_param_dies(Ps, TyMap, P1, ElfRel, al_cdr(Sr), nil, R1_1)
                    end,
                    P2 = al_wrap((P1 + al_len(al_at(Pr, 0)))),
                    Vs1 = case (Vs =:= nil orelse Vs =:= []) of
                        true -> nil;
                        false -> xa_dw_filter_var_blocks(Vs, xa_dw_inl_ranges(Inls, nil), nil)
                    end,
                    Vr = case (Vs1 =:= nil orelse Vs1 =:= []) of
                        true -> al_vec(["", al_at(Pr, 1), al_at(Pr, 2)]);
                        false -> xa_dwo_var_dies(Vs1, TyMap, P2, ElfRel, Mrel1, al_at(Pr, 1), nil, al_at(Pr, 2))
                    end,
                    P3 = al_wrap((P2 + al_len(al_at(Vr, 0)))),
                    Ir = case (Inls =:= nil orelse Inls =:= []) of
                        true -> al_cons("", al_at(Vr, 2));
                        false -> xa_dwo_inl_dies(Inls, AbsMap, P3, Mrel1, nil, al_at(Vr, 2))
                    end,
                    Die_1 = xa_dw_join([Hdr, al_at(Pr, 0), al_at(Vr, 0), al_car(Ir), xa_dw_u8(0)]),
                    xa_dwo_dies(
                        al_cdr(Fs),
                        Pm,
                        Vm,
                        Inlm,
                        TyMap,
                        AbsMap,
                        al_wrap((Pos + al_len(Die_1))),
                        Mrel1,
                        al_at(Vr, 1),
                        al_cons(Die_1, Parts),
                        al_cdr(Ir)
                    )
            end
    end.

%% One compile unit at `.debug_info` offset `base`, threading `.debug_str` builder `st`: returns `#(bytes st1 relocs)`,
%% with relocations for the abbreviation offset, CU strings, CU base address, range list, line program, and optional
%% params/locals/inlines/structs (`uext`).
xa_dwo_cu_info(Fs, Name, CompDir, RangesOff, LineOff, Base, Uext, St) ->
    Sp0 = xa_dw_strtab_add(xa_dw_producer(), St),
    Sp1 = xa_dw_strtab_add(Name, al_cdr(Sp0)),
    Sp2 = xa_dw_strtab_add(CompDir, al_cdr(Sp1)),
    CuBase = al_wrap((Base + 11)),
    Lowpc = al_wrap((CuBase + 15)),
    Cu = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u32(al_car(Sp0)),
            xa_dw_u16(xa_dw_lang()),
            xa_dw_u32(al_car(Sp1)),
            xa_dw_u32(al_car(Sp2)),
            xa_dw_u64(0),
            xa_dw_u32(RangesOff),
            xa_dw_u32(LineOff)
        ]
    ),
    Pm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 0);
        false -> nil
    end,
    Vm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 1);
        false -> nil
    end,
    Inlm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 2);
        false -> nil
    end,
    Lmap = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 3);
        false -> nil
    end,
    Structs = case ((is_tuple(Uext) andalso element(1, Uext) =:= al_vec) andalso (al_len(Uext) > 6)) of
        true -> al_at(Uext, 6);
        false -> nil
    end,
    Off0 = al_wrap((CuBase + al_len(Cu))),
    CuOff0 = al_wrap((11 + al_len(Cu))),
    NeedBt = ((not (Structs =:= nil orelse Structs =:= [])) orelse
        (is_map(Pm) andalso (al_len(Pm) > 0)) orelse
        (is_map(Vm) andalso (al_len(Vm) > 0))),
    Bt = case al_truthy(NeedBt) of
        true -> xa_dw_base_types_st(CuOff0, Off0, al_cdr(Sp2), true, nil);
        false -> al_vec(["", #{}, al_cdr(Sp2), nil])
    end,
    BtLen = al_len(al_at(Bt, 0)),
    CuOff1 = al_wrap((CuOff0 + BtLen)),
    Off1 = al_wrap((Off0 + BtLen)),
    StTy = case (Structs =:= nil orelse Structs =:= []) of
        true -> al_vec(["", al_at(Bt, 1), al_at(Bt, 2), al_at(Bt, 3)]);
        false -> xa_dw_struct_types_st(Structs, al_at(Bt, 1), CuOff1, Off1, 8, al_at(Bt, 2), true, al_at(Bt, 3), nil)
    end,
    StLen = al_len(al_at(StTy, 0)),
    CuOff2 = al_wrap((CuOff1 + StLen)),
    Off2 = al_wrap((Off1 + StLen)),
    Callees = case (is_map(Inlm) andalso (al_len(Inlm) > 0)) of
        true -> xa_dw_all_inl_callees(xa_dwc_isort(maps:keys(Inlm)), Inlm, #{}, nil);
        false -> nil
    end,
    Ab = case (Callees =:= nil orelse Callees =:= []) of
        true -> al_vec(["", #{}, al_at(StTy, 2), al_at(StTy, 3)]);
        false -> xa_dw_abstract_subs_st(Callees, Lmap, CuOff2, Off2, al_at(StTy, 2), true, al_at(StTy, 3), nil, #{})
    end,
    Dies = xa_dwo_dies(
        Fs,
        Pm,
        Vm,
        Inlm,
        al_at(StTy, 1),
        al_at(Ab, 1),
        al_wrap((Off2 + al_len(al_at(Ab, 0)))),
        nil,
        al_at(Ab, 2),
        nil,
        al_at(Ab, 3)
    ),
    Body = xa_dw_join([Cu | [al_at(Bt, 0) | [al_at(StTy, 0) | al_cons(al_at(Ab, 0), (al_at(Dies, 0) ++ [xa_dw_u8(0)]))]]]),
    Hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)]),
    HeadRels = [
        [al_wrap((Base + 6)), 10, abbrev, 0],
        [al_wrap((CuBase + 1)), 10, str, al_car(Sp0)],
        [al_wrap((CuBase + 7)), 10, str, al_car(Sp1)],
        [al_wrap((CuBase + 11)), 10, str, al_car(Sp2)],
        [Lowpc, 1, text, 0],
        [al_wrap((Lowpc + 8)), 10, ranges, RangesOff],
        [al_wrap((Lowpc + 12)), 10, line, LineOff]
    ],
    al_vec([
        xa_dw_join([xa_dw_u32(al_wrap((al_len(Hdr) + al_len(Body)))), Hdr, Body]),
        al_at(Dies, 1),
        (HeadRels ++ al_at(Dies, 2))
    ]).

%% One compile unit at `.debug_info` offset `base` with optional parameter map `pm`.
xa_dwo_cu_info_pm(Fs, Name, CompDir, RangesOff, LineOff, Base, Pm) ->
    R = xa_dwo_cu_info(
        Fs,
        Name,
        CompDir,
        RangesOff,
        LineOff,
        Base,
        case (Pm =:= nil orelse Pm =:= []) of
            true -> nil;
            false -> al_vec([Pm, nil, nil, nil, "", nil, nil])
        end,
        xa_dw_strtab_new()
    ),
    al_cons(al_at(R, 0), al_at(R, 2)).

%% Line-program rows with relocations: like `xa-dw-line-rows`, tracking byte position `pos` so every sequence
%% start's address operand gets a `.text` relocation, and emitting statement rows `ss` when present.
xa_dwo_line_rows(Fs, Ss, St, Pos, Acc, Rel) ->
    case ((Fs =:= nil orelse Fs =:= []) andalso (St =:= nil orelse St =:= [])) of
        true -> al_cons(Acc, Rel);
        false -> case ((Fs =:= nil orelse Fs =:= []) orelse
            (al_at(al_car(Fs), 5) =:= 0) orelse
            ((is_list(St) andalso St =/= []) andalso (not (al_nth(3, St) =:= al_at(al_car(Fs), 0))))) of
            true -> case (St =:= nil orelse St =:= []) of
                true -> xa_dwo_line_rows(al_cdr(Fs), Ss, nil, Pos, Acc, Rel);
                false ->
                    C = xa_dw_line_close(St),
                    xa_dwo_line_rows(Fs, Ss, nil, al_wrap((Pos + al_len(C))), al_cons(C, Acc), Rel)
            end;
            false -> F = al_car(Fs),
            Row = xa_dw_line_row(F, St),
            Rel1 = case (St =:= nil orelse St =:= []) of
                true -> al_cons([al_wrap((Pos + 3)), 1, text, al_at(F, 0)], Rel);
                false -> Rel
            end,
            Pos1 = al_wrap((Pos + al_len(Row))),
            St1 = [al_at(F, 0), al_at(F, 4), al_at(F, 5), al_at(F, 1)],
            Sr = case (Ss =:= nil orelse Ss =:= []) of
                true -> [nil, St1, nil];
                false -> xa_dw_stmt_rows(xa_dw_rows_from(Ss, al_wrap((al_at(F, 0) + 1))), al_at(F, 1), St1, nil)
            end,
            Sbytes = case al_null(al_nth(2, Sr)) of
                true -> "";
                false -> xa_dw_join(lists:reverse(al_nth(2, Sr)))
            end,
            xa_dwo_line_rows(
                al_cdr(Fs),
                al_car(Sr),
                al_car(al_cdr(Sr)),
                al_wrap((Pos1 + al_len(Sbytes))),
                case (al_len(Sbytes) > 0) of
                    true -> [Sbytes | al_cons(Row, Acc)];
                    false -> al_cons(Row, Acc)
                end,
                Rel1
            )
        end
    end.

%% One line program at `.debug_line` offset `base` (the `xa-dw-line` layout): `(bytes . relocs)`.
xa_dwo_line(Fs, Paths, Ss, Base) ->
    Fixed = xa_dwc_bytes(lists:reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0])),
    Hrest = (Fixed ++ xa_dw_line_files(Paths, nil)),
    Rows = xa_dwo_line_rows(Fs, Ss, nil, al_wrap((al_wrap((Base + 10)) + al_len(Hrest))), nil, nil),
    Prog = xa_dw_join(lists:reverse(al_car(Rows))),
    AfterLen = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(Hrest)), Hrest, Prog]),
    al_cons((xa_dw_u32(al_len(AfterLen)) ++ AfterLen), al_cdr(Rows)).

%% One `.debug_aranges` set at offset `base` for the CU at `.debug_info` offset `cu-off`: `(bytes . relocs)`.
xa_dwo_aranges(Runs, CuOff, Base) ->
    [xa_dw_aranges(Runs, CuOff) | al_cons([al_wrap((Base + 6)), 10, info, CuOff], xa_dwo_aranges_rel(Runs, al_wrap((Base + 16)), nil))].

%% `.text` relocations of the aranges tuple addresses from offset `pos`.
xa_dwo_aranges_rel(Runs, Pos, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> Acc;
        false ->
            xa_dwo_aranges_rel(
                al_cdr(Runs),
                al_wrap((Pos + 16)),
                al_cons([Pos, 1, text, al_car(al_car(Runs))], Acc)
            )
    end.

%% Relocations of `.debug_frame` from the builder's `(field-offset . code-offset)` list: each FDE's CIE pointer
%% (into `.debug_frame`) and initial location (into `.text`).
xa_dwo_frame_rel(Locs, Acc) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> Acc;
        false ->
            L = al_car(Locs),
            xa_dwo_frame_rel(
                al_cdr(Locs),
                [[al_wrap((al_car(L) - 4)), 10, frame, 0] | al_cons([al_car(L), 1, text, al_cdr(L)], Acc)]
            )
    end.

%% The DWARF sections of the program CU (`ufs`, `usrcs`, `comp-dir`) and the runtime CU (`rfs`, `rsrcs`,
%% `rt-comp-dir`) with their relocations: `#(info info-rel line line-rel ranges aranges aranges-rel)`.
%% Byte-string half of a `(bytes . relocs)` pair, narrowed for XAO1 unit compilation.
xa_dwo_bytes(P) ->
    S = al_car(P),
    case is_list(S) of
        true -> S;
        false -> ""
    end.

xa_dwo_debug_sections(Ufs, Uss, Uext, Usrcs, Rfs, Rsrcs, CompDir, RtCompDir) ->
    L1 = xa_dwo_line(Ufs, Usrcs, Uss, 0),
    L1b = xa_dwo_bytes(L1),
    L2 = xa_dwo_line(Rfs, Rsrcs, nil, al_len(L1b)),
    URuns = xa_dwo_rel_runs(Ufs),
    RRuns = xa_dwo_rel_runs(Rfs),
    Rg1 = xa_dw_ranges(URuns, nil),
    I1 = xa_dwo_cu_info(
        Ufs,
        case (Usrcs =:= nil orelse Usrcs =:= []) of
            true -> "<unknown>";
            false -> al_car(Usrcs)
        end,
        CompDir,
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
        RtCompDir,
        al_len(Rg1),
        al_len(L1b),
        al_len(I1b),
        nil,
        al_at(I1, 1)
    ),
    Irels = (al_at(I1, 2) ++ al_at(I2, 2)),
    A1 = xa_dwo_aranges(xa_dw_runs(Ufs, 0, nil, nil), 0, 0),
    A1b = xa_dwo_bytes(A1),
    A2 = xa_dwo_aranges(xa_dw_runs(Rfs, 0, nil, nil), al_len(I1b), al_len(A1b)),
    al_vec([
        xa_dwo_zero((I1b ++ al_at(I2, 0)), Irels),
        Irels,
        xa_dwo_zero((L1b ++ xa_dwo_bytes(L2)), (al_cdr(L1) ++ al_cdr(L2))),
        (al_cdr(L1) ++ al_cdr(L2)),
        (Rg1 ++ xa_dw_ranges(RRuns, nil)),
        xa_dwo_zero((A1b ++ xa_dwo_bytes(A2)), (al_cdr(A1) ++ al_cdr(A2))),
        (al_cdr(A1) ++ al_cdr(A2)),
        case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
            true -> al_at(Uext, 4);
            false -> ""
        end,
        xa_dw_strtab_bytes(al_at(I2, 1))
    ]).

%% Bytes of `s` with every relocated field zeroed (8 bytes for R_X86_64_64, 4 for R_X86_64_32): the value lives in
%% the RELA addend only, as assemblers write it, so linkers that add the field's contents to the addend agree with
%% those that do not.
xa_dwo_zero(S, Rels) ->
    M = xa_dwo_field_map(Rels, #{}),
    xa_dwo_zero_loop(S, xa_dwc_isort(maps:keys(M)), M, 0, nil).

%% Offset -> field size map of relocations.
xa_dwo_field_map(Rels, M) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> M;
        false ->
            xa_dwo_field_map(
                al_cdr(Rels),
                al_put(M, al_nth(0, al_car(Rels)), case (al_nth(1, al_car(Rels)) =:= 1) of
                    true -> 8;
                    false -> 4
                end)
            )
    end.

%% Copy `s` from `pos`, replacing the field at each ascending offset of `offs` with zeros.
xa_dwo_zero_loop(S, Offs, M, Pos, Acc) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> xa_dw_join(lists:reverse(al_cons(al_sub(S, Pos, al_len(S)), Acc)));
        false ->
            O = al_car(Offs),
            xa_dwo_zero_loop(
                S,
                al_cdr(Offs),
                M,
                al_wrap((O + maps:get(O, M, nil))),
                [xa_dw_zeros(maps:get(O, M, nil)) | al_cons(al_sub(S, Pos, O), Acc)]
            )
    end.

%% Range-list runs of the records: absolute `.text` offsets, which are relative to the CU base (`.text` + 0).
xa_dwo_rel_runs(Fs) ->
    xa_dw_runs(Fs, 0, nil, nil).

%% New index of the object's symbol `i`.
xa_dwo_sym_index(I) ->
    case (I < 1) of
        true -> I;
        false -> case (I < 4) of
            true -> al_wrap((I + 1));
            false -> al_wrap((I + 8))
        end
    end.

%% Symbol index of a relocation target key.
xa_dwo_target_sym(K) ->
    case (K =:= text) of
        true -> 2;
        false -> case (K =:= abbrev) of
            true -> 5;
            false -> case (K =:= info) of
                true -> 6;
                false -> case (K =:= line) of
                    true -> 7;
                    false -> case (K =:= ranges) of
                        true -> 8;
                        false -> case (K =:= frame) of
                            true -> 9;
                            false -> case (K =:= loc) of
                                true -> 10;
                                false -> 11
                            end
                        end
                    end
                end
            end
        end
    end.

%% `.rela` bytes of relocations `(offset type target addend)`, type 1 (64-bit absolute), 2 (32-bit PC-relative),
%% or 10 (32-bit absolute), written as R_X86_64_64/PC32/32, or R_AARCH64_ABS64/PREL32/ABS32 (257/261/258) when `a64`.
xa_dwo_rela(Rels, Acc, A64) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            R = al_car(Rels),
            Rt = al_nth(1, R),
            Ty = case al_truthy(A64) of
                true ->
                    case (Rt =:= 1) of
                        true -> 257;
                        false -> case (Rt =:= 2) of
                            true -> 261;
                            false -> 258
                        end
                    end;
                false -> Rt
            end,
            xa_dwo_rela(
                al_cdr(Rels),
                al_cons(xa_dw_join(
                    [
                        xa_dw_u64(al_nth(0, R)),
                        xa_dw_u32(Ty),
                        xa_dw_u32(xa_dwo_target_sym(al_nth(2, R))),
                        xa_dw_u64(al_nth(3, R))
                    ]
                ), Acc),
                A64
            )
    end.

%% Existing `.rela` bytes with every symbol index renumbered by `xa-dwo-sym-index`.
xa_dwo_shift_rela(R, Off, Acc) ->
    case (al_wrap((Off + 24)) > al_len(R)) of
        true -> xa_dw_join(lists:reverse(Acc));
        false ->
            Sym = xa_dwo_rd(R, al_wrap((Off + 12)), 4),
            xa_dwo_shift_rela(
                R,
                al_wrap((Off + 24)),
                al_cons(xa_dw_join(
                    [
                        al_sub(R, Off, al_wrap((Off + 12))),
                        xa_dw_u32(xa_dwo_sym_index(Sym)),
                        al_sub(R, al_wrap((Off + 16)), al_wrap((Off + 24)))
                    ]
                ), Acc)
            )
    end.

%% Source name for a local `xfn_*` function symbol (nil to keep the name): the record at its address when that
%% record is user code.
xa_dwo_new_name(S, Recs) ->
    case (((al_at(S, 1) band 15) =:= 2) andalso
        ((al_at(S, 1) bsr 4) =:= 0) andalso
        al_truthy(xa_dw_prefix_p(al_at(S, 0), "xfn"))) of
        true ->
            F = maps:get(al_at(S, 4), Recs, nil),
            case (al_truthy(F) andalso al_truthy(al_at(F, 3))) of
                true -> al_at(F, 2);
                false -> nil
            end;
        false -> nil
    end.

%% New `.symtab` and `.strtab`: the null symbol, an STT_FILE symbol named `file`, the three section symbols, the
%% seven debug section symbols (including `.debug_str`), then the object's other symbols (local `xfn_*` functions
%% renamed). Names are appended to the original `.strtab`.
xa_dwo_symtab(St, Strs, Syms, Recs, File) ->
    Sec = fun(Shndx) -> xa_dw_join([xa_dw_u32(0), xa_dw_u8(3), xa_dw_u8(0), xa_dw_u16(Shndx), xa_dw_u64(0), xa_dw_u64(0)]) end,
    Fsym = xa_dw_join([xa_dw_u32(al_len(Strs)), xa_dw_u8(4), xa_dw_u8(0), xa_dw_u16(65521), xa_dw_u64(0), xa_dw_u64(0)]),
    Head = xa_dw_join(
        [
            al_sub(St, 0, 24),
            Fsym,
            al_sub(St, 24, 96),
            Sec(10),
            Sec(11),
            Sec(13),
            Sec(15),
            Sec(18),
            Sec(20),
            Sec(21)
        ]
    ),
    Spos = al_wrap((al_wrap((al_len(Strs) + al_len(File))) + 1)),
    Rest = xa_dwo_symtab_rest(St, al_cdr(al_cdr(al_cdr(al_cdr(Syms)))), 96, Recs, Spos, nil, nil),
    al_cons((Head ++ al_car(Rest)), xa_dw_join([Strs, xa_dw_cstr(File), al_cdr(Rest)])).

%% Copy symbol entries from offset `off`, renaming user functions with names appended at `.strtab` offset `spos`.
xa_dwo_symtab_rest(St, Syms, Off, Recs, Spos, Parts, Names) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Parts)), xa_dw_join(lists:reverse(Names)));
        false ->
            Nn = xa_dwo_new_name(al_car(Syms), Recs),
            Ent = al_sub(St, Off, al_wrap((Off + 24))),
            case (Nn =:= nil orelse Nn =:= []) of
                true -> xa_dwo_symtab_rest(St, al_cdr(Syms), al_wrap((Off + 24)), Recs, Spos, al_cons(Ent, Parts), Names);
                false ->
                    xa_dwo_symtab_rest(
                        St,
                        al_cdr(Syms),
                        al_wrap((Off + 24)),
                        Recs,
                        al_wrap((al_wrap((Spos + al_len(Nn))) + 1)),
                        al_cons((xa_dw_u32(Spos) ++ al_sub(Ent, 4, 24)), Parts),
                        al_cons(xa_dw_cstr(Nn), Names)
                    )
            end
    end.

%% Address -> record map of the function records.
xa_dwo_rec_map(Fs, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> M;
        false -> xa_dwo_rec_map(al_cdr(Fs), al_put(M, al_at(al_car(Fs), 0), al_car(Fs)))
    end.

%% The original section `h` (named `nm`) as a section record carrying data `d` (nil for SHT_NOBITS).
xa_dwo_keep(H, Nm, D) ->
    xa_dw_sec(
        Nm,
        al_at(H, 1),
        al_at(H, 2),
        al_at(H, 3),
        0,
        al_at(H, 5),
        al_at(H, 6),
        al_at(H, 7),
        al_at(H, 8),
        al_at(H, 9),
        D
    ).

%% Section records of the rewritten object (`.shstrtab` data filled in by `xa-dwo-assemble`).
xa_dwo_sections(B, Hs, Names, Dw, Frames, Frel, Eh, Ehrel, Symtab, A64) ->
    H = fun(I) -> al_nth(I, Hs) end,
    D = fun(I_1) -> xa_dwo_sec_data(B, al_nth(I_1, Hs)) end,
    xa_be_leaf_drop_nils(
        [
            xa_dw_sec("", 0, 0, 0, 0, 0, 0, 0, 0, 0, nil),
            xa_dwo_keep(H(1), ".text", D(1)),
            xa_dwo_keep(H(2), ".data", D(2)),
            xa_dwo_keep(H(3), ".bss", nil),
            xa_dwo_keep(H(4), ".rela.text", xa_dwo_shift_rela(D(4), 0, nil)),
            xa_dwo_keep(H(5), ".rela.data", xa_dwo_shift_rela(D(5), 0, nil)),
            xa_dw_sec(".symtab", 2, 0, 0, 0, 0, 7, al_wrap((al_at(H(6), 7) + 8)), 8, 24, al_car(Symtab)),
            xa_dw_sec(".strtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, al_cdr(Symtab)),
            xa_dw_sec(".shstrtab", 3, 0, 0, 0, 0, 0, 0, 1, 0, ""),
            xa_dwo_keep(H(9), ".note.GNU-stack", ""),
            xa_dw_sec(".debug_abbrev", 1, 0, 0, 0, 0, 0, 0, 1, 0, xa_dw_abbrev()),
            xa_dw_sec(".debug_info", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 0)),
            xa_dw_sec(".rela.debug_info", 4, 64, 0, 0, 0, 6, 11, 8, 24, xa_dwo_rela(al_at(Dw, 1), nil, A64)),
            xa_dw_sec(".debug_line", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 2)),
            xa_dw_sec(".rela.debug_line", 4, 64, 0, 0, 0, 6, 13, 8, 24, xa_dwo_rela(al_at(Dw, 3), nil, A64)),
            xa_dw_sec(".debug_ranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 4)),
            xa_dw_sec(".debug_aranges", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 5)),
            xa_dw_sec(".rela.debug_aranges", 4, 64, 0, 0, 0, 6, 16, 8, 24, xa_dwo_rela(al_at(Dw, 6), nil, A64)),
            xa_dw_sec(".debug_frame", 1, 0, 0, 0, 0, 0, 0, 8, 0, Frames),
            xa_dw_sec(".rela.debug_frame", 4, 64, 0, 0, 0, 6, 18, 8, 24, xa_dwo_rela(Frel, nil, A64)),
            xa_dw_sec(".debug_loc", 1, 0, 0, 0, 0, 0, 0, 1, 0, al_at(Dw, 7)),
            xa_dw_sec(".debug_str", 1, 48, 0, 0, 0, 0, 0, 1, 1, al_at(Dw, 8)),
            xa_dw_sec(
                ".eh_frame",
                case al_truthy(A64) of
                    true -> 1;
                    false -> 1879048193
                end,
                2,
                0,
                0,
                0,
                0,
                0,
                8,
                0,
                Eh
            ),
            xa_dw_sec(".rela.eh_frame", 4, 64, 0, 0, 0, 6, 22, 8, 24, xa_dwo_rela(Ehrel, nil, A64)),
            case (xa_list_len(Hs) =:= 11) of
                true -> xa_dwo_keep(H(10), ".note.alien.leaf", D(10));
                false -> nil
            end
        ],
        nil
    ).

%% Lay the sections out after the original ELF header `ehdr`, put `.bss` right after `.data`, append the section
%% header table and point the header at it.
xa_dwo_assemble(Ehdr, Secs0) ->
    Names = xa_dw_shstrtab(Secs0, 0, nil, nil),
    Secs1 = xa_dwo_set_nth(Secs0, 8, xa_dw_set_data(al_nth(8, Secs0), al_car(Names)), 0, nil),
    Pl = xa_dw_place(Secs1, 64, nil, nil),
    Data = al_nth(2, al_cdr(Pl)),
    Bss = al_nth(3, al_cdr(Pl)),
    Secs2 = xa_dwo_set_nth(
        al_cdr(Pl),
        3,
        xa_dw_sec(
            al_at(Bss, 0),
            al_at(Bss, 1),
            al_at(Bss, 2),
            al_at(Bss, 3),
            al_wrap((al_at(Data, 4) + al_at(Data, 5))),
            al_at(Bss, 5),
            al_at(Bss, 6),
            al_at(Bss, 7),
            al_at(Bss, 8),
            al_at(Bss, 9),
            nil
        ),
        0,
        nil
    ),
    Endpos = al_wrap((64 + al_len(al_car(Pl)))),
    Pad = xa_dw_pad(Endpos, 8),
    Shoff = al_wrap((Endpos + al_len(Pad))),
    xa_dw_join(
        [
            xa_dw_patch_ehdr_n(Ehdr, Shoff, al_len(Secs2), 8),
            al_car(Pl),
            Pad,
            xa_dw_shdrs(Secs2, al_cdr(Names), nil)
        ]
    ).

%% List `xs` with element `n` replaced by `v`.
xa_dwo_set_nth(Xs, N, V, I, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            xa_dwo_set_nth(
                al_cdr(Xs),
                N,
                V,
                al_wrap((I + 1)),
                al_cons(case (I =:= N) of
                    true -> V;
                    false -> al_car(Xs)
                end, Acc)
            )
    end.

%% ELF header bytes with e_shoff, e_shnum and e_shstrndx replaced (e_shentsize kept).
xa_dw_patch_ehdr_n(H, Shoff, Shnum, Shstrndx) ->
    xa_dw_join([al_sub(H, 0, 40), xa_dw_u64(Shoff), al_sub(H, 48, 60), xa_dw_u16(Shnum), xa_dw_u16(Shstrndx)]).

%% Build `uext` (`#(pm vm inlm lmap loc-bytes loc-rels structs)`) and statement rows `uss` for an object when
%% `extra` (`#(tbl dctx funs ftypes)`) is provided; returns `(uss . uext)`.
xa_dwo_build_extra(Ufs, Text, Sc, Extra, A64, Rel1, Structs) ->
    case (not (is_tuple(Extra) andalso element(1, Extra) =:= al_vec)) of
        true ->
            case (Structs =:= nil orelse Structs =:= []) of
                true -> [nil];
                false -> al_cons(nil, al_vec([#{}, #{}, #{}, al_at(Sc, 0), "", nil, Structs]))
            end;
        false ->
            Tbl = al_at(Extra, 0),
            Dctx = al_at(Extra, 1),
            Funs = al_at(Extra, 2),
            Ftypes = al_at(Extra, 3),
            Tsz = al_len(Text),
            Uss = case is_map(Tbl) of
                true -> xa_dws_label_rows(Tbl, 0, Tsz);
                false -> nil
            end,
            InlMap = case ((is_tuple(Dctx) andalso element(1, Dctx) =:= al_vec) andalso
                (al_len(Dctx) > 3) andalso
                al_vecp(al_at(Dctx, 3))) of
                true -> al_at(al_at(Dctx, 3), 1);
                false -> nil
            end,
            FnLocs = case ((is_tuple(Dctx) andalso element(1, Dctx) =:= al_vec) andalso (al_len(Dctx) > 4)) of
                true -> al_at(Dctx, 4);
                false -> nil
            end,
            Vstarts = case is_map(Tbl) of
                true -> xa_dws_var_starts(maps:keys(Tbl), Tbl, 0, Tsz, #{});
                false -> #{}
            end,
            Jts = case is_map(Tbl) of
                true -> xa_dwl_jt_addrs(maps:keys(Tbl), Tbl, 0, Tsz, nil);
                false -> nil
            end,
            Inlm = case is_map(Tbl) of
                true -> xa_dws_inline_spans(Tbl, InlMap, Ufs, 0, Tsz);
                false -> #{}
            end,
            Va = xa_dwl_cu_all(Ufs, Funs, Ftypes, Text, 0, FnLocs, Vstarts, Jts, A64, Rel1, #{}, #{}, 0, nil, nil),
            al_cons(Uss, al_vec([al_at(Va, 0), al_at(Va, 1), Inlm, al_at(Sc, 0), al_at(Va, 2), al_at(Va, 3), Structs]))
    end.

%% Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`,
%% with optional in-memory `extra` (`#(tbl dctx funs ftypes)`) for statement lines, params, locals and inlined frames.
% !caps: (!fs-ro !try)
xa_dwarf_obj_add_ext(B, Dbg, Extra) ->
    case ((al_len(B) >= 32) andalso (xa_dwo_rd(B, 0, 4) =:= 4277009103)) of
        true -> xa_dwarf_obj_macho_add_ext(B, Dbg, nil, Extra);
        false ->
            Shoff = xa_dwo_rd(B, 40, 8),
            Hs = xa_dwo_shdrs(B, Shoff, 0, xa_dwo_rd(B, 60, 2), nil),
            Names = xa_dwo_sec_names(B, Hs, al_at(al_nth(xa_dwo_rd(B, 62, 2), Hs), 4), nil),
            case (not al_truthy(xa_dwo_layout_ok_p(B, Names))) of
                true -> error("-g: debug info supports the x86-64/AArch64 ELF and Apple Mach-O 64 objects of the Alien object writer only");
                false -> xa_dwo_add_checked(B, Hs, Dbg, (xa_dwo_rd(B, 18, 2) =:= 183), Extra)
            end
    end.

%% Add DWARF debug info, CFI and source-named symbols to the x86-64/AArch64 ELF object or Apple Mach-O 64 object `b`.
% !caps: (!fs-ro !try)
xa_dwarf_obj_add(B, Dbg) ->
    xa_dwarf_obj_add_ext(B, Dbg, nil).

%% `xa-dwarf-obj-add` once the layout is known (`a64` for an AArch64 object): function model, CFI, DWARF, symbol
%% table and the rewritten object.
% !caps: (!fs-ro !try)
xa_dwo_add_checked(B, Hs, Dbg, A64, Extra) ->
    Text = xa_dwo_sec_data(B, al_nth(1, Hs)),
    Data = xa_dwo_sec_data(B, al_nth(2, Hs)),
    St = xa_dwo_sec_data(B, al_nth(6, Hs)),
    Strs = xa_dwo_sec_data(B, al_nth(7, Hs)),
    Syms = xa_dwo_syms(St, Strs, 0, nil),
    Lmap = xa_dwo_code_labels(Syms, #{}),
    Usrcs = al_nth(1, Dbg),
    Rsrcs = al_nth(2, Dbg),
    Sc = xa_dw_scan_sources(Usrcs),
    Ctx = al_vec([
        Lmap,
        xa_dwo_fid_names(Syms, Data, #{}),
        xa_dw_lam_owners(xa_dwo_sym_names(Syms, nil), #{}),
        al_at(Sc, 0),
        al_at(Sc, 1),
        xa_dw_scan_rt_sources(Rsrcs, 1, #{}, A64),
        al_wrap((al_len(Rsrcs) + 1))
    ]),
    Fs = xa_dw_fill_lines(
        xa_dw_fn_records(xa_dwc_isort(maps:keys(Lmap)), al_len(Text), Ctx, nil),
        al_at(Sc, 2)
    ),
    Recs = xa_be_leaf_extra_recs(Extra),
    Cf = xa_be_leaf_cfi_funcs(xa_dw_cfi_funcs(Fs, 0, nil), Recs, nil),
    Fr = xa_dw_debug_frame(Text, 0, Cf, A64),
    Frel = xa_dwo_frame_rel(al_at(Fr, 3), nil),
    Eh = xa_dw_eh_frame(Text, Cf, A64),
    Disp = xa_dw_display(Dbg),
    Ufs = xa_dw_filter_user(Fs, true, nil),
    Ex = xa_dwo_build_extra(Ufs, Text, Sc, Extra, A64, nil, xa_dw_scan_structs(Usrcs)),
    Dw = xa_dwo_debug_sections(
        Ufs,
        al_car(Ex),
        al_cdr(Ex),
        al_at(Disp, 1),
        xa_dw_filter_user(Fs, nil, nil),
        (al_at(Disp, 3) ++ ["<alien-runtime>"]),
        al_at(Disp, 0),
        al_at(Disp, 2)
    ),
    xa_dwo_assemble(
        al_sub(B, 0, 64),
        xa_dwo_sections(
            B,
            Hs,
            nil,
            Dw,
            xa_dwo_zero(al_at(Fr, 0), Frel),
            Frel,
            al_at(Eh, 0),
            al_at(Eh, 3),
            xa_dwo_symtab(
                St,
                Strs,
                Syms,
                xa_dwo_rec_map(Fs, #{}),
                case al_null(al_at(Disp, 1)) of
                    true -> "<unknown>";
                    false -> al_car(al_at(Disp, 1))
                end
            ),
            A64
        )
    ).

%% True when `b` has the exact 4-command ARM64 `MH_OBJECT` layout of `xa-obj-macho-emit`: 3 sections, or 4 when
%% the Wave 4A-1 `__ALIEN,__leaf` metadata section follows `__bss` (`xa-dwo-m-leaf-d` gives the command shift).
xa_dwo_m_layout_ok_p(B) ->
    D = xa_dwo_m_leaf_d(B),
    ((al_len(B) >= al_wrap((480 + D))) andalso
        (xa_dwo_rd(B, 0, 4) =:= 4277009103) andalso
        (xa_dwo_rd(B, 4, 4) =:= 16777228) andalso
        (xa_dwo_rd(B, 12, 4) =:= 1) andalso
        (xa_dwo_rd(B, 16, 4) =:= 4) andalso
        (xa_dwo_rd(B, 20, 4) =:= al_wrap((440 + D))) andalso
        (xa_dwo_rd(B, 32, 4) =:= 25) andalso
        (xa_dwo_rd(B, 36, 4) =:= al_wrap((312 + D))) andalso
        (xa_dwo_rd(B, 96, 4) =:= case (D =:= 0) of
            true -> 3;
            false -> 4
        end) andalso
        (xa_dwo_rd(B, al_wrap((344 + D)), 4) =:= 50) andalso
        (xa_dwo_rd(B, al_wrap((368 + D)), 4) =:= 2) andalso
        (xa_dwo_rd(B, al_wrap((392 + D)), 4) =:= 11)).

%% Load-command shift of a writer object: 80 when its segment holds the fourth section `__ALIEN,__leaf` (no
%% relocations, `S_ATTR_DEBUG`), else 0.
xa_dwo_m_leaf_d(B) ->
    case ((al_len(B) >= 560) andalso
        (xa_dwo_rd(B, 96, 4) =:= 4) andalso
        (al_sub(B, 344, 360) =:= xa_dwo_m_name16("__leaf")) andalso
        (al_sub(B, 360, 376) =:= xa_dwo_m_name16("__ALIEN")) andalso
        (xa_dwo_rd(B, 404, 4) =:= 0) andalso
        (xa_dwo_rd(B, 408, 4) =:= 33554432)) of
        true -> 80;
        false -> 0
    end.

%% 16-byte NUL-padded Mach-O section or segment name field of s.
xa_dwo_m_name16(S) ->
    xa_macho_blist_str_loop(lists:reverse(xa_macho_push_fixed_str(S, 16, nil)), nil, 0, nil).

%% Parse `n` `nlist_64` records starting at `off` in `b`, resolving names through `strtab`, into a list of
%% `#(name n_type n_sect n_desc n_value)` records.
xa_dwo_m_nlists(B, Off, I, N, Strtab, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            P = al_wrap((Off + al_wrap((I * 16)))),
            Strx = xa_dwo_rd(B, P, 4),
            Nm = case (Strx < al_len(Strtab)) of
                true -> xa_dwo_cstr_at(Strtab, Strx);
                false -> ""
            end,
            xa_dwo_m_nlists(
                B,
                Off,
                al_wrap((I + 1)),
                N,
                Strtab,
                al_cons(al_vec([
                    Nm,
                    al_at(B, al_wrap((P + 4))),
                    al_at(B, al_wrap((P + 5))),
                    xa_dwo_rd(B, al_wrap((P + 6)), 2),
                    xa_dwo_rd(B, al_wrap((P + 8)), 8)
                ]), Acc)
            )
    end.

%% Pack `r_word1` of a section-relative `ARM64_RELOC_UNSIGNED` (type 0, length 3 = 8-byte, extern = 0, pcrel = 0)
%% targeting 1-based section ordinal `sect-ord` (1 = `__TEXT,__text`), matching `llvm-mc`.
xa_dwo_m_rel1(SectOrd) ->
    ((SectOrd band 16777215) bor 100663296).

%% Build `lmap` (`offset -> label-list`), `fidn` (`fid -> source-name`) and `all-names` from ObjBundle `locals`/`globals`.
xa_dwo_m_bundle_syms(Defs, Data, Lmap, Fidn, Names) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_vec([Lmap, Fidn, Names]);
        false ->
            D = al_car(Defs),
            Nm = xa_obj_sym_name(D),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            Lmap1 = case ((Sec =:= text) andalso al_truthy(xa_dw_fn_label_p(Nm))) of
                true -> al_put(Lmap, Off, al_cons(Nm, maps:get(Off, Lmap, nil)));
                false -> Lmap
            end,
            Fid = case ((Sec =:= data) andalso al_truthy(xa_dw_prefix_p(Nm, "xen_"))) of
                true -> xa_dw_digits(Nm, 4);
                false -> nil
            end,
            Fidn1 = case (al_truthy(Fid) andalso (Off < al_len(Data))) of
                true -> al_put(Fidn, Fid, xa_dwo_cstr_at(Data, Off));
                false -> Fidn
            end,
            xa_dwo_m_bundle_syms(al_cdr(Defs), Data, Lmap1, Fidn1, al_cons(Nm, Names))
    end.

%% Build fallback `lmap` from Mach-O `LC_SYMTAB` `__text` symbols when called without ObjBundle metadata.
xa_dwo_m_symtab_lmap(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false ->
            S = al_car(Syms),
            Nm0 = al_at(S, 0),
            Nty = al_at(S, 1),
            Nm = case (((Nty band 1) =:= 1) andalso (al_len(Nm0) > 1) andalso (al_at(Nm0, 0) =:= 95)) of
                true -> al_sub(Nm0, 1, al_len(Nm0));
                false -> Nm0
            end,
            xa_dwo_m_symtab_lmap(
                al_cdr(Syms),
                case ((al_at(S, 2) =:= 1) andalso ((Nty band 14) =:= 14) andalso al_truthy(xa_dw_fn_label_p(Nm))) of
                    true -> al_put(M, al_at(S, 4), al_cons(Nm, maps:get(al_at(S, 4), M, nil)));
                    false -> M
                end
            )
    end.

%% One Mach-O compile unit at `__debug_info` offset `base`, threading `.debug_str` builder `st`: returns
%% `#(bytes st1 relocs)`. Cross-section offsets are in-place; CU `DW_AT_low_pc` is unrelocated 0.
xa_dwo_m_cu_info(Fs, Name, CompDir, RangesOff, LineOff, Base, Rel1, Uext, St) ->
    Sp0 = xa_dw_strtab_add(xa_dw_producer(), St),
    Sp1 = xa_dw_strtab_add(Name, al_cdr(Sp0)),
    Sp2 = xa_dw_strtab_add(CompDir, al_cdr(Sp1)),
    Cu = xa_dw_join(
        [
            xa_dw_u8(1),
            xa_dw_u32(al_car(Sp0)),
            xa_dw_u16(xa_dw_lang()),
            xa_dw_u32(al_car(Sp1)),
            xa_dw_u32(al_car(Sp2)),
            xa_dw_u64(0),
            xa_dw_u32(RangesOff),
            xa_dw_u32(LineOff)
        ]
    ),
    Pm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 0);
        false -> nil
    end,
    Vm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 1);
        false -> nil
    end,
    Inlm = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 2);
        false -> nil
    end,
    Lmap = case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
        true -> al_at(Uext, 3);
        false -> nil
    end,
    Structs = case ((is_tuple(Uext) andalso element(1, Uext) =:= al_vec) andalso (al_len(Uext) > 6)) of
        true -> al_at(Uext, 6);
        false -> nil
    end,
    CuOff0 = al_wrap((11 + al_len(Cu))),
    NeedBt = ((not (Structs =:= nil orelse Structs =:= [])) orelse
        (is_map(Pm) andalso (al_len(Pm) > 0)) orelse
        (is_map(Vm) andalso (al_len(Vm) > 0))),
    Bt = case al_truthy(NeedBt) of
        true -> xa_dw_base_types_st(CuOff0, 0, al_cdr(Sp2), nil, nil);
        false -> al_vec(["", #{}, al_cdr(Sp2), nil])
    end,
    CuOff1 = al_wrap((CuOff0 + al_len(al_at(Bt, 0)))),
    StTy = case (Structs =:= nil orelse Structs =:= []) of
        true -> al_vec(["", al_at(Bt, 1), al_at(Bt, 2), nil]);
        false -> xa_dw_struct_types_st(Structs, al_at(Bt, 1), CuOff1, 0, 8, al_at(Bt, 2), nil, nil, nil)
    end,
    CuOff2 = al_wrap((CuOff1 + al_len(al_at(StTy, 0)))),
    Callees = case (is_map(Inlm) andalso (al_len(Inlm) > 0)) of
        true -> xa_dw_all_inl_callees(xa_dwc_isort(maps:keys(Inlm)), Inlm, #{}, nil);
        false -> nil
    end,
    Ab = case (Callees =:= nil orelse Callees =:= []) of
        true -> al_vec(["", #{}, al_at(StTy, 2), nil]);
        false -> xa_dw_abstract_subs_st(Callees, Lmap, CuOff2, 0, al_at(StTy, 2), nil, nil, nil, #{})
    end,
    Dies = xa_dwo_dies(
        Fs,
        Pm,
        Vm,
        Inlm,
        al_at(StTy, 1),
        al_at(Ab, 1),
        al_wrap((Base + al_wrap((CuOff2 + al_len(al_at(Ab, 0)))))),
        Rel1,
        al_at(Ab, 2),
        nil,
        nil
    ),
    Body = xa_dw_join([Cu | [al_at(Bt, 0) | [al_at(StTy, 0) | al_cons(al_at(Ab, 0), (al_at(Dies, 0) ++ [xa_dw_u8(0)]))]]]),
    Hdr = xa_dw_join([xa_dw_u16(4), xa_dw_u32(0), xa_dw_u8(8)]),
    al_vec([
        xa_dw_join([xa_dw_u32(al_wrap((al_len(Hdr) + al_len(Body)))), Hdr, Body]),
        al_at(Dies, 1),
        al_at(Dies, 2)
    ]).

%% Mach-O line-program rows with section-relative `ARM64_RELOC_UNSIGNED` (`rel1`) and optional statement rows `ss`.
xa_dwo_m_line_rows(Fs, Ss, St, Pos, Rel1, Acc, Rel) ->
    case ((Fs =:= nil orelse Fs =:= []) andalso (St =:= nil orelse St =:= [])) of
        true -> al_cons(Acc, Rel);
        false -> case ((Fs =:= nil orelse Fs =:= []) orelse
            (al_at(al_car(Fs), 5) =:= 0) orelse
            ((is_list(St) andalso St =/= []) andalso (not (al_nth(3, St) =:= al_at(al_car(Fs), 0))))) of
            true -> case (St =:= nil orelse St =:= []) of
                true -> xa_dwo_m_line_rows(al_cdr(Fs), Ss, nil, Pos, Rel1, Acc, Rel);
                false ->
                    C = xa_dw_line_close(St),
                    xa_dwo_m_line_rows(Fs, Ss, nil, al_wrap((Pos + al_len(C))), Rel1, al_cons(C, Acc), Rel)
            end;
            false -> F = al_car(Fs),
            Row = xa_dw_line_row(F, St),
            Rel2 = case (St =:= nil orelse St =:= []) of
                true -> al_cons(al_cons(al_wrap((Pos + 3)), Rel1), Rel);
                false -> Rel
            end,
            Pos1 = al_wrap((Pos + al_len(Row))),
            St1 = [al_at(F, 0), al_at(F, 4), al_at(F, 5), al_at(F, 1)],
            Sr = case (Ss =:= nil orelse Ss =:= []) of
                true -> [nil, St1, nil];
                false -> xa_dw_stmt_rows(xa_dw_rows_from(Ss, al_wrap((al_at(F, 0) + 1))), al_at(F, 1), St1, nil)
            end,
            Sbytes = case al_null(al_nth(2, Sr)) of
                true -> "";
                false -> xa_dw_join(lists:reverse(al_nth(2, Sr)))
            end,
            xa_dwo_m_line_rows(
                al_cdr(Fs),
                al_car(Sr),
                al_car(al_cdr(Sr)),
                al_wrap((Pos1 + al_len(Sbytes))),
                Rel1,
                case (al_len(Sbytes) > 0) of
                    true -> [Sbytes | al_cons(Row, Acc)];
                    false -> al_cons(Row, Acc)
                end,
                Rel2
            )
        end
    end.

%% One Mach-O line program at `__debug_line` offset `base`: `(bytes . relocs)`.
xa_dwo_m_line(Fs, Paths, Ss, Base, Rel1) ->
    Fixed = xa_dwc_bytes(lists:reverse([1, 1, 1, 251, 14, 13, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1, 0])),
    Hrest = (Fixed ++ xa_dw_line_files(Paths, nil)),
    Rows = xa_dwo_m_line_rows(Fs, Ss, nil, al_wrap((al_wrap((Base + 10)) + al_len(Hrest))), Rel1, nil, nil),
    Prog = xa_dw_join(lists:reverse(al_car(Rows))),
    AfterLen = xa_dw_join([xa_dw_u16(4), xa_dw_u32(al_len(Hrest)), Hrest, Prog]),
    al_cons((xa_dw_u32(al_len(AfterLen)) ++ AfterLen), al_cdr(Rows)).

%% One Mach-O `__debug_ranges` list from offset `pos`: `(bytes . relocs)`, with `ARM64_RELOC_UNSIGNED` on every entry.
xa_dwo_m_ranges(Runs, Pos, Rel1, Acc, Rel) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse([xa_dw_u64(0) | al_cons(xa_dw_u64(0), Acc)])), Rel);
        false ->
            R = al_car(Runs),
            xa_dwo_m_ranges(
                al_cdr(Runs),
                al_wrap((Pos + 16)),
                Rel1,
                [xa_dw_u64(al_cdr(R)) | al_cons(xa_dw_u64(al_car(R)), Acc)],
                [al_cons(al_wrap((Pos + 8)), Rel1) | al_cons(al_cons(Pos, Rel1), Rel)]
            )
    end.

%% One Mach-O `__debug_aranges` set at offset `base` for CU at `cu-off`: `(bytes . relocs)`.
xa_dwo_m_aranges(Runs, CuOff, Base, Rel1) ->
    Tr = xa_dwo_m_aranges_tuples(Runs, al_wrap((Base + 16)), Rel1, nil, nil),
    Body = xa_dw_join(
        [
            xa_dw_u16(2),
            xa_dw_u32(CuOff),
            xa_dw_u8(8),
            xa_dw_u8(0),
            xa_dw_u32(0),
            al_car(Tr),
            xa_dw_u64(0),
            xa_dw_u64(0)
        ]
    ),
    al_cons((xa_dw_u32(al_len(Body)) ++ Body), al_cdr(Tr)).

%% Mach-O aranges `(addr, len)` tuple bytes and `ARM64_RELOC_UNSIGNED` relocations from offset `pos`.
xa_dwo_m_aranges_tuples(Runs, Pos, Rel1, Acc, Rel) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> al_cons(xa_dw_join(lists:reverse(Acc)), Rel);
        false ->
            R = al_car(Runs),
            xa_dwo_m_aranges_tuples(
                al_cdr(Runs),
                al_wrap((Pos + 16)),
                Rel1,
                al_cons((xa_dw_u64(al_car(R)) ++ xa_dw_u64(al_wrap((al_cdr(R) - al_car(R))))), Acc),
                al_cons(al_cons(Pos, Rel1), Rel)
            )
    end.

%% Collect Mach-O `ARM64_RELOC_UNSIGNED` relocation pairs for FDE initial locations (addresses already in place).
xa_dwo_m_frame_rels(Locs, Rel1, Acc) ->
    case (Locs =:= nil orelse Locs =:= []) of
        true -> Acc;
        false -> xa_dwo_m_frame_rels(al_cdr(Locs), Rel1, al_cons(al_cons(al_car(al_car(Locs)), Rel1), Acc))
    end.

%% Build all Mach-O `__DWARF` sections and their `ARM64_RELOC_UNSIGNED` relocation lists:
%% `#(info info-rel line line-rel ranges ranges-rel aranges aranges-rel loc loc-rel str)`.
xa_dwo_m_debug_sections(Ufs, Uss, Uext, Usrcs, Rfs, Rsrcs, CompDir, RtCompDir, Rel1) ->
    L1 = xa_dwo_m_line(Ufs, Usrcs, Uss, 0, Rel1),
    L1b = xa_dwo_bytes(L1),
    L2 = xa_dwo_m_line(Rfs, Rsrcs, nil, al_len(L1b), Rel1),
    URuns = xa_dw_runs(Ufs, 0, nil, nil),
    RRuns = xa_dw_runs(Rfs, 0, nil, nil),
    Rg1 = xa_dwo_m_ranges(URuns, 0, Rel1, nil, nil),
    Rg1b = xa_dwo_bytes(Rg1),
    Rg2 = xa_dwo_m_ranges(RRuns, al_len(Rg1b), Rel1, nil, nil),
    I1 = xa_dwo_m_cu_info(
        Ufs,
        case (Usrcs =:= nil orelse Usrcs =:= []) of
            true -> "<unknown>";
            false -> al_car(Usrcs)
        end,
        CompDir,
        0,
        0,
        0,
        Rel1,
        Uext,
        xa_dw_strtab_new()
    ),
    I1b = al_at(I1, 0),
    I2 = xa_dwo_m_cu_info(
        Rfs,
        "<alien-runtime>",
        RtCompDir,
        al_len(Rg1b),
        al_len(L1b),
        al_len(I1b),
        Rel1,
        nil,
        al_at(I1, 1)
    ),
    A1 = xa_dwo_m_aranges(URuns, 0, 0, Rel1),
    A1b = xa_dwo_bytes(A1),
    A2 = xa_dwo_m_aranges(RRuns, al_len(I1b), al_len(A1b), Rel1),
    al_vec([
        (I1b ++ al_at(I2, 0)),
        (al_at(I1, 2) ++ al_at(I2, 2)),
        (L1b ++ xa_dwo_bytes(L2)),
        (al_cdr(L1) ++ al_cdr(L2)),
        (Rg1b ++ xa_dwo_bytes(Rg2)),
        (al_cdr(Rg1) ++ al_cdr(Rg2)),
        (A1b ++ xa_dwo_bytes(A2)),
        (al_cdr(A1) ++ al_cdr(A2)),
        case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
            true -> al_at(Uext, 4);
            false -> ""
        end,
        case (is_tuple(Uext) andalso element(1, Uext) =:= al_vec) of
            true -> al_at(Uext, 5);
            false -> nil
        end,
        xa_dw_strtab_bytes(al_at(I2, 1))
    ]).

%% Collect the set of all existing symbol names in parsed `syms` to prevent rename collisions.
xa_dwo_m_sym_name_set(Syms, M) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> M;
        false -> xa_dwo_m_sym_name_set(al_cdr(Syms), al_put(M, al_at(al_car(Syms), 0), true))
    end.

%% Map local symbol index -> `"_<source-name>"` for local `xfn_*` user functions, skipping any candidate name that
%% collides with an existing symbol (such as `_main`, `export-c` globals, libc undefs, or an earlier rename).
xa_dwo_m_rename_map(Locals, Syms, NAnc, I, Recs, Used, M) ->
    case ((Locals =:= nil orelse Locals =:= []) orelse (Syms =:= nil orelse Syms =:= [])) of
        true -> M;
        false ->
            D = al_car(Locals),
            S = al_car(Syms),
            Nm = xa_obj_sym_name(D),
            Off = xa_obj_sym_off(D),
            F = case ((xa_obj_sym_sec(D) =:= text) andalso
                (al_at(S, 2) =:= 1) andalso
                (al_at(S, 4) =:= Off) andalso
                al_truthy(xa_dw_prefix_p(Nm, "xfn"))) of
                true -> maps:get(Off, Recs, nil);
                false -> nil
            end,
            Cand = case (al_truthy(F) andalso (al_at(F, 3) =:= true)) of
                true -> ("_" ++ al_at(F, 2));
                false -> nil
            end,
            Ok = ((not (Cand =:= nil orelse Cand =:= [])) andalso (not maps:is_key(Cand, Used))),
            xa_dwo_m_rename_map(
                al_cdr(Locals),
                al_cdr(Syms),
                NAnc,
                al_wrap((I + 1)),
                Recs,
                case al_truthy(Ok) of
                    true -> al_put(Used, Cand, true);
                    false -> Used
                end,
                case al_truthy(Ok) of
                    true -> al_put(M, al_wrap((NAnc + I)), Cand);
                    false -> M
                end
            )
    end.

%% Shift `n_value` of every defined `__DATA,__bss` (`n_sect == 3`, `N_SECT`, non-STAB) symbol by `delta`.
xa_dwo_m_shift_bss_syms(SymList, Delta, Acc) ->
    case (Delta =:= 0) of
        true -> SymList;
        false -> case (SymList =:= nil orelse SymList =:= []) of
            true -> lists:reverse(Acc);
            false -> S = al_car(SymList),
            Nty = al_nth(1, S),
            Nsec = al_nth(2, S),
            InBss = (((Nty band 224) =:= 0) andalso ((Nty band 14) =:= 14) andalso (Nsec =:= 3)),
            xa_dwo_m_shift_bss_syms(
                al_cdr(SymList),
                Delta,
                al_cons(case al_truthy(InBss) of
                    true -> [al_nth(0, S), Nty, Nsec, al_nth(3, S), al_wrap((al_nth(4, S) + Delta))];
                    false -> S
                end, Acc)
            )
        end
    end.

%% Drop the first `k` elements of list `xs`.
xa_dwo_m_drop(Xs, K) ->
    case ((K =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_dwo_m_drop(al_cdr(Xs), al_wrap((K - 1)))
    end.

%% Convert parsed `#(name n_type n_sect n_desc n_value)` records to `(name n_type n_sect n_desc n_value)` for
%% `xa-macho-build-strtab`, applying local symbol renames from `rmap` without changing any index.
xa_dwo_m_syms_to_list(Syms, I, Rmap, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Syms),
            Rn = maps:get(I, Rmap, nil),
            Nm = case (Rn =:= nil orelse Rn =:= []) of
                true -> al_at(S, 0);
                false -> Rn
            end,
            xa_dwo_m_syms_to_list(
                al_cdr(Syms),
                al_wrap((I + 1)),
                Rmap,
                al_cons([Nm, al_at(S, 1), al_at(S, 2), al_at(S, 3), al_at(S, 4)], Acc)
            )
    end.

%% Sort and serialize a Mach-O relocation list `(r_address . r_word1)` into `(count . flat-bytes)`.
xa_dwo_m_enc_rel(Rels) ->
    Sorted = xa_macho_sort_relocs_desc(Rels),
    al_cons(xa_list_len(Sorted), xa_macho_relocs_str_loop(Sorted, nil, 0, nil)).

%% Emit the Mach-O 64 header and load commands (`LC_SEGMENT_64` with 11 sections, or 12 with `__ALIEN,__leaf`,
%% `LC_BUILD_VERSION`, `LC_SYMTAB`, `LC_DYSYMTAB`, 8-byte pad): `hsz` bytes, 1120 or 1200.
xa_dwo_m_header(MhFlags, LcBver, LcDysym, Vmsize, Filesize, Sects, SymOff, Nsyms, StrOff, StrSz, Hsz) ->
    A0 = begin
        _Th1 = nil,
        _Th2 = xa_macho_push_u32(4277009103, _Th1),
        _Th3 = xa_macho_push_u32(16777228, _Th2),
        _Th4 = xa_macho_push_u32(0, _Th3),
        _Th5 = xa_macho_push_u32(1, _Th4),
        _Th6 = xa_macho_push_u32(4, _Th5),
        _Th7 = xa_macho_push_u32(al_wrap((Hsz - 40)), _Th6),
        _Th8 = xa_macho_push_u32(MhFlags, _Th7),
        xa_macho_push_u32(0, _Th8)
    end,
    A1 = begin
        _Th1_1 = A0,
        _Th2_1 = xa_macho_push_u32(25, _Th1_1),
        _Th3_1 = xa_macho_push_u32(al_wrap((Hsz - 168)), _Th2_1),
        _Th4_1 = xa_macho_push_fixed_str("", 16, _Th3_1),
        _Th5_1 = xa_macho_push_u64(0, _Th4_1),
        _Th6_1 = xa_macho_push_u64(Vmsize, _Th5_1),
        _Th7_1 = xa_macho_push_u64(Hsz, _Th6_1),
        _Th8_1 = xa_macho_push_u64(Filesize, _Th7_1),
        _Th9 = xa_macho_push_u32(7, _Th8_1),
        _Th10 = xa_macho_push_u32(7, _Th9),
        _Th11 = xa_macho_push_u32(al_div(al_wrap((Hsz - 240)), 80), _Th10),
        xa_macho_push_u32(0, _Th11)
    end,
    A2 = xa_dwo_m_push_sects(Sects, A1),
    Head = xa_macho_blist_str_loop(lists:reverse(A2), nil, 0, nil),
    Symcmd = xa_macho_blist_str_loop(
        lists:reverse(begin
            _Th1_2 = nil,
            _Th2_2 = xa_macho_push_u32(2, _Th1_2),
            _Th3_2 = xa_macho_push_u32(24, _Th2_2),
            _Th4_2 = xa_macho_push_u32(SymOff, _Th3_2),
            _Th5_2 = xa_macho_push_u32(Nsyms, _Th4_2),
            _Th6_2 = xa_macho_push_u32(StrOff, _Th5_2),
            xa_macho_push_u32(StrSz, _Th6_2)
        end),
        nil,
        0,
        nil
    ),
    bytes_concat([Head, LcBver, Symcmd, LcDysym, xa_dw_zeros(8)]).

%% Push a list of 11 (or 12) section descriptors `#(sect seg addr sz off align reloff nreloc flags)` onto byte accumulator `acc`.
xa_dwo_m_push_sects(Sects, Acc) ->
    case (Sects =:= nil orelse Sects =:= []) of
        true -> Acc;
        false ->
            S = al_car(Sects),
            xa_dwo_m_push_sects(
                al_cdr(Sects),
                xa_macho_push_sect64(
                    al_at(S, 0),
                    al_at(S, 1),
                    al_at(S, 2),
                    al_at(S, 3),
                    al_at(S, 4),
                    al_at(S, 5),
                    al_at(S, 6),
                    al_at(S, 7),
                    al_at(S, 8),
                    Acc
                )
            )
    end.

%% Assemble the rewritten Mach-O 64 object with untouched `__text`/`__data` bytes, 8 `__DWARF` sections (including
%% `__debug_str`), relocations, renamed `LC_SYMTAB` and `strtab`. `orig` carries `#(mh-flags lc-bver lc-dysym text
%% data bss-addr bss-sz text-pad data-addr trel-n trel-bytes drel-n drel-bytes leaf)` and `dw` carries the 8 DWARF
%% blobs + 6 encoded reloc pairs. A non-nil `leaf` (the `__ALIEN,__leaf` payload) is copied verbatim as the fourth
%% section, its bytes after `__debug_str`, with `__bss` (zerofill) still last in the address space.
xa_dwo_m_assemble(Orig, Dw, SymList) ->
    Leaf = al_at(Orig, 13),
    Hsz = case (Leaf =:= nil orelse Leaf =:= []) of
        true -> 1120;
        false -> 1200
    end,
    Lsz = case (Leaf =:= nil orelse Leaf =:= []) of
        true -> 0;
        false -> al_len(Leaf)
    end,
    Text = al_at(Orig, 3),
    Data = al_at(Orig, 4),
    TextSz = al_len(Text),
    DataSz = al_len(Data),
    DataAddr = al_at(Orig, 8),
    TextPad = al_at(Orig, 7),
    DataOff = al_wrap((Hsz + DataAddr)),
    BssAddr = al_at(Orig, 5),
    BssSz = al_at(Orig, 6),
    Ab = al_at(Dw, 0),
    Inf = al_at(Dw, 1),
    Ln = al_at(Dw, 2),
    Rg = al_at(Dw, 3),
    Ar = al_at(Dw, 4),
    Fr = al_at(Dw, 5),
    Lc = al_at(Dw, 6),
    Dstr = al_at(Dw, 13),
    AfterData = al_wrap((DataOff + DataSz)),
    D0Off = xa_macho_align_up(AfterData, 8),
    D0Pad = al_wrap((D0Off - AfterData)),
    D0Addr = al_wrap((D0Off - Hsz)),
    AbOff = D0Off,
    AbAddr = D0Addr,
    InOff = al_wrap((AbOff + al_len(Ab))),
    InAddr = al_wrap((AbAddr + al_len(Ab))),
    LnOff = al_wrap((InOff + al_len(Inf))),
    LnAddr = al_wrap((InAddr + al_len(Inf))),
    RgOff = al_wrap((LnOff + al_len(Ln))),
    RgAddr = al_wrap((LnAddr + al_len(Ln))),
    ArOff = al_wrap((RgOff + al_len(Rg))),
    ArAddr = al_wrap((RgAddr + al_len(Rg))),
    ArEndOff = al_wrap((ArOff + al_len(Ar))),
    ArEndAddr = al_wrap((ArAddr + al_len(Ar))),
    FrOff = xa_macho_align_up(ArEndOff, 8),
    FrPad = al_wrap((FrOff - ArEndOff)),
    FrAddr = xa_macho_align_up(ArEndAddr, 8),
    LcOff = al_wrap((FrOff + al_len(Fr))),
    LcAddr = al_wrap((FrAddr + al_len(Fr))),
    DsOff = al_wrap((LcOff + al_len(Lc))),
    DsAddr = al_wrap((LcAddr + al_len(Lc))),
    DsEnd0 = al_wrap((DsOff + al_len(Dstr))),
    LfOff = xa_macho_align_up(DsEnd0, 4),
    LfPad = case (Leaf =:= nil orelse Leaf =:= []) of
        true -> 0;
        false -> al_wrap((LfOff - DsEnd0))
    end,
    LfAddr = al_wrap((LfOff - Hsz)),
    DsEndOff = al_wrap((al_wrap((DsEnd0 + LfPad)) + Lsz)),
    NewBssAddr = xa_macho_align_up(al_wrap((DsEndOff - Hsz)), 16),
    Vmsize = al_wrap((NewBssAddr + BssSz)),
    Filesize = al_wrap((DsEndOff - Hsz)),
    Rel0 = xa_macho_align_up(DsEndOff, 8),
    Rel0Pad = al_wrap((Rel0 - DsEndOff)),
    Tn = al_at(Orig, 9),
    Tb = al_at(Orig, 10),
    Dn = al_at(Orig, 11),
    Db = al_at(Orig, 12),
    InR = al_at(Dw, 7),
    LnR = al_at(Dw, 8),
    RgR = al_at(Dw, 9),
    ArR = al_at(Dw, 10),
    FrR = al_at(Dw, 11),
    LcR = al_at(Dw, 12),
    TrelOff = case (Tn > 0) of
        true -> Rel0;
        false -> 0
    end,
    P1 = al_wrap((Rel0 + al_len(Tb))),
    DrelOff = case (Dn > 0) of
        true -> P1;
        false -> 0
    end,
    P2 = al_wrap((P1 + al_len(Db))),
    IrelOff = case (al_car(InR) > 0) of
        true -> P2;
        false -> 0
    end,
    P3 = al_wrap((P2 + al_len(al_cdr(InR)))),
    LrelOff = case (al_car(LnR) > 0) of
        true -> P3;
        false -> 0
    end,
    P4 = al_wrap((P3 + al_len(al_cdr(LnR)))),
    RgrelOff = case (al_car(RgR) > 0) of
        true -> P4;
        false -> 0
    end,
    P5 = al_wrap((P4 + al_len(al_cdr(RgR)))),
    ArelOff = case (al_car(ArR) > 0) of
        true -> P5;
        false -> 0
    end,
    P6 = al_wrap((P5 + al_len(al_cdr(ArR)))),
    FrelOff = case (al_car(FrR) > 0) of
        true -> P6;
        false -> 0
    end,
    P7 = al_wrap((P6 + al_len(al_cdr(FrR)))),
    LcrelOff = case (al_car(LcR) > 0) of
        true -> P7;
        false -> 0
    end,
    P8 = al_wrap((P7 + al_len(al_cdr(LcR)))),
    SymOff = xa_macho_align_up(P8, 8),
    SymPad = al_wrap((SymOff - P8)),
    SymList2 = xa_dwo_m_shift_bss_syms(SymList, al_wrap((NewBssAddr - BssAddr)), nil),
    Nsyms = xa_list_len(SymList2),
    StrOff = al_wrap((SymOff + al_wrap((Nsyms * 16)))),
    StRes = xa_macho_build_strtab(SymList2, 1, [bytes_byte(0)], nil),
    Sects = [
        al_vec(["__text", "__TEXT", 0, TextSz, Hsz, 4, TrelOff, Tn, 2147484672]),
        al_vec(["__data", "__DATA", DataAddr, DataSz, DataOff, 4, DrelOff, Dn, 0]),
        al_vec(["__bss", "__DATA", NewBssAddr, BssSz, 0, 4, 0, 0, 1]),
        case (Leaf =:= nil orelse Leaf =:= []) of
            true -> nil;
            false -> al_vec(["__leaf", "__ALIEN", LfAddr, Lsz, LfOff, 2, 0, 0, 33554432])
        end,
        al_vec(["__debug_abbrev", "__DWARF", AbAddr, al_len(Ab), AbOff, 0, 0, 0, 33554432]),
        al_vec(["__debug_info", "__DWARF", InAddr, al_len(Inf), InOff, 0, IrelOff, al_car(InR), 33554432]),
        al_vec(["__debug_line", "__DWARF", LnAddr, al_len(Ln), LnOff, 0, LrelOff, al_car(LnR), 33554432]),
        al_vec(["__debug_ranges", "__DWARF", RgAddr, al_len(Rg), RgOff, 0, RgrelOff, al_car(RgR), 33554432]),
        al_vec(["__debug_aranges", "__DWARF", ArAddr, al_len(Ar), ArOff, 0, ArelOff, al_car(ArR), 33554432]),
        al_vec(["__debug_frame", "__DWARF", FrAddr, al_len(Fr), FrOff, 3, FrelOff, al_car(FrR), 33554432]),
        al_vec(["__debug_loc", "__DWARF", LcAddr, al_len(Lc), LcOff, 0, LcrelOff, al_car(LcR), 33554432]),
        al_vec(["__debug_str", "__DWARF", DsAddr, al_len(Dstr), DsOff, 0, 0, 0, 33554432])
    ],
    Hdr = xa_dwo_m_header(
        al_at(Orig, 0),
        al_at(Orig, 1),
        al_at(Orig, 2),
        Vmsize,
        Filesize,
        xa_be_leaf_drop_nils(Sects, nil),
        SymOff,
        Nsyms,
        StrOff,
        al_nth(0, StRes),
        Hsz
    ),
    bytes_concat(
        [
            Hdr,
            Text,
            xa_dw_zeros(TextPad),
            Data,
            xa_dw_zeros(D0Pad),
            Ab,
            Inf,
            Ln,
            Rg,
            Ar,
            xa_dw_zeros(FrPad),
            Fr,
            Lc,
            Dstr,
            xa_dw_zeros(LfPad),
            case (Leaf =:= nil orelse Leaf =:= []) of
                true -> "";
                false -> Leaf
            end,
            xa_dw_zeros(Rel0Pad),
            Tb,
            Db,
            al_cdr(InR),
            al_cdr(LnR),
            al_cdr(RgR),
            al_cdr(ArR),
            al_cdr(FrR),
            al_cdr(LcR),
            xa_dw_zeros(SymPad),
            xa_macho_nlists_str_loop(al_nth(2, StRes), nil, 0, nil),
            al_nth(1, StRes)
        ]
    ).

%% Add Apple `__DWARF` 4 sections, AArch64 CFI (including callee-saved x19..x28) and `ARM64_RELOC_UNSIGNED`
%% relocations to the Mach-O 64 `MH_OBJECT` byte string `b`, with optional `sym-info` and in-memory `extra`.
% !caps: (!fs-ro !try)
xa_dwarf_obj_macho_add_ext(B, Dbg, SymInfo, Extra) ->
    case al_truthy(xa_obj_leaf_twin_bytes_p(B)) of
        true -> B;
        false -> case (not al_truthy(xa_dwo_m_layout_ok_p(B))) of
            true -> error("-g: debug info supports the ARM64 Mach-O 64 objects of the Alien object writer only");
            false -> D = xa_dwo_m_leaf_d(B),
            TextSz = xa_dwo_rd(B, 144, 8),
            TextOff = xa_dwo_rd(B, 152, 4),
            TrelOff = xa_dwo_rd(B, 160, 4),
            NTrel = xa_dwo_rd(B, 164, 4),
            DataAddr = xa_dwo_rd(B, 216, 8),
            DataSz = xa_dwo_rd(B, 224, 8),
            DataOff = xa_dwo_rd(B, 232, 4),
            DrelOff = xa_dwo_rd(B, 240, 4),
            NDrel = xa_dwo_rd(B, 244, 4),
            BssAddr = xa_dwo_rd(B, 296, 8),
            BssSz = xa_dwo_rd(B, 304, 8),
            SymOff = xa_dwo_rd(B, al_wrap((376 + D)), 4),
            Nsyms = xa_dwo_rd(B, al_wrap((380 + D)), 4),
            StrOff = xa_dwo_rd(B, al_wrap((384 + D)), 4),
            StrSz = xa_dwo_rd(B, al_wrap((388 + D)), 4),
            NLoc = xa_dwo_rd(B, al_wrap((404 + D)), 4),
            Leaf = case (D =:= 0) of
                true -> nil;
                false -> al_sub(B, xa_dwo_rd(B, 392, 4), al_wrap((xa_dwo_rd(B, 392, 4) + xa_dwo_rd(B, 384, 8))))
            end,
            Text = al_sub(B, TextOff, al_wrap((TextOff + TextSz))),
            Data = al_sub(B, DataOff, al_wrap((DataOff + DataSz))),
            Strtab = al_sub(B, StrOff, al_wrap((StrOff + StrSz))),
            Syms = xa_dwo_m_nlists(B, SymOff, 0, Nsyms, Strtab, nil),
            Rel1 = xa_dwo_m_rel1(1),
            Bs = case (is_list(SymInfo) andalso SymInfo =/= []) of
                true -> xa_dwo_m_bundle_syms((al_car(SymInfo) ++ al_cdr(SymInfo)), Data, #{}, #{}, nil);
                false -> al_vec([xa_dwo_m_symtab_lmap(Syms, #{}), #{}, nil])
            end,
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
                xa_dw_scan_rt_sources(Rsrcs, 1, #{}, true),
                al_wrap((al_len(Rsrcs) + 1))
            ]),
            Fs = xa_dw_fill_lines(xa_dw_fn_records(xa_dwc_isort(maps:keys(Lmap)), TextSz, Ctx, nil), al_at(Sc, 2)),
            Fr0 = xa_dw_debug_frame(
                Text,
                0,
                xa_be_leaf_cfi_funcs(xa_dw_cfi_funcs(Fs, 0, nil), xa_be_leaf_extra_recs(Extra), nil),
                true
            ),
            Frels = xa_dwo_m_frame_rels(al_at(Fr0, 3), Rel1, nil),
            Disp = xa_dw_display(Dbg),
            Ufs = xa_dw_filter_user(Fs, true, nil),
            Ex = xa_dwo_build_extra(Ufs, Text, Sc, Extra, true, Rel1, xa_dw_scan_structs(Usrcs)),
            Dw0 = xa_dwo_m_debug_sections(
                Ufs,
                al_car(Ex),
                al_cdr(Ex),
                al_at(Disp, 1),
                xa_dw_filter_user(Fs, nil, nil),
                (al_at(Disp, 3) ++ ["<alien-runtime>"]),
                al_at(Disp, 0),
                al_at(Disp, 2),
                Rel1
            ),
            NAnc = case (is_list(SymInfo) andalso SymInfo =/= []) of
                true -> al_wrap((NLoc - xa_list_len(al_car(SymInfo))));
                false -> -1
            end,
            Rmap = case ((is_list(SymInfo) andalso SymInfo =/= []) andalso (NAnc >= 0)) of
                true ->
                    xa_dwo_m_rename_map(
                        al_car(SymInfo),
                        xa_dwo_m_drop(Syms, NAnc),
                        NAnc,
                        0,
                        xa_dwo_rec_map(Fs, #{}),
                        xa_dwo_m_sym_name_set(Syms, #{}),
                        #{}
                    );
                false -> #{}
            end,
            SymList = xa_dwo_m_syms_to_list(Syms, 0, Rmap, nil),
            Orig = al_vec([
                xa_dwo_rd(B, 24, 4),
                al_sub(B, al_wrap((344 + D)), al_wrap((368 + D))),
                al_sub(B, al_wrap((392 + D)), al_wrap((472 + D))),
                Text,
                Data,
                BssAddr,
                BssSz,
                al_wrap((DataAddr - TextSz)),
                DataAddr,
                NTrel,
                case (NTrel > 0) of
                    true -> al_sub(B, TrelOff, al_wrap((TrelOff + al_wrap((NTrel * 8)))));
                    false -> ""
                end,
                NDrel,
                case (NDrel > 0) of
                    true -> al_sub(B, DrelOff, al_wrap((DrelOff + al_wrap((NDrel * 8)))));
                    false -> ""
                end,
                Leaf
            ]),
            Dw = al_vec([
                xa_dw_abbrev(),
                al_at(Dw0, 0),
                al_at(Dw0, 2),
                al_at(Dw0, 4),
                al_at(Dw0, 6),
                al_at(Fr0, 0),
                al_at(Dw0, 8),
                xa_dwo_m_enc_rel(al_at(Dw0, 1)),
                xa_dwo_m_enc_rel(al_at(Dw0, 3)),
                xa_dwo_m_enc_rel(al_at(Dw0, 5)),
                xa_dwo_m_enc_rel(al_at(Dw0, 7)),
                xa_dwo_m_enc_rel(Frels),
                xa_dwo_m_enc_rel(al_at(Dw0, 9)),
                al_at(Dw0, 10)
            ]),
            xa_dwo_m_assemble(Orig, Dw, SymList)
        end
    end.

%% Build the `-g` source description list from parsed `xa-compile-air-obj-cli` options, or nil when `-g` is off.
xa_dwarf_obj_cli_dbg(Opts) ->
    case al_null(maps:get("debug-comp-dir", Opts, nil)) of
        true -> nil;
        false ->
            [
                maps:get("debug-comp-dir", Opts, nil),
                lists:reverse(maps:get("debug-src", Opts, nil)),
                lists:reverse(maps:get("debug-rt", Opts, nil)),
                lists:reverse(maps:get("debug-map", Opts, nil)),
                maps:get("debug-rt-root", Opts, nil)
            ]
    end.

%% True for an Apple Mach-O 64 target triple supported by `-g`.
xa_dwo_apple_target_p(Tgt) ->
    ((Tgt =:= "aarch64-apple-darwin") orelse
        (Tgt =:= "aarch64-apple-ios") orelse
        (Tgt =:= "aarch64-apple-ios-sim")).

%% Options of `xa-compile-air-obj-cli` beyond its own table: the `-g` source description (`--debug-comp-dir <dir>`,
%% repeated `--debug-src <path>`, `--debug-rt <path>` and `--debug-map OLD=NEW`, and `--debug-rt-root <dir>`), and the
%% Apple qualification twin flags `--leaf-twin-elf` / `--leaf-twin-manifest` (`src/xa_be_leaf_meta.aln`); anything
%% else is the unknown-option error.
xa_dwarf_obj_cli_opt(A, Rest, Opts) ->
    case (A =:= "--leaf-twin-elf") of
        true -> xa_obj_cli_parse(Rest, al_put(Opts, "leaf-twin", elf));
        false -> case (A =:= "--leaf-twin-manifest") of
            true -> xa_obj_cli_parse(Rest, al_put(Opts, "leaf-twin", manifest));
            false -> case (Rest =:= nil orelse Rest =:= []) of
                true -> error(("xa-compile-air-obj-cli: unknown option: " ++ al_str(A)));
                false -> case (A =:= "--debug-comp-dir") of
                    true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts, "debug-comp-dir", al_car(Rest)));
                    false -> case (A =:= "--debug-src") of
                        true -> xa_obj_cli_parse(
                            al_cdr(Rest),
                            al_put(Opts, "debug-src", al_cons(al_car(Rest), maps:get("debug-src", Opts, nil)))
                        );
                        false -> case (A =:= "--debug-rt") of
                            true -> xa_obj_cli_parse(
                                al_cdr(Rest),
                                al_put(Opts, "debug-rt", al_cons(al_car(Rest), maps:get("debug-rt", Opts, nil)))
                            );
                            false -> case (A =:= "--debug-rt-root") of
                                true -> xa_obj_cli_parse(al_cdr(Rest), al_put(Opts, "debug-rt-root", al_car(Rest)));
                                false -> case (A =:= "--debug-map") of
                                    true -> Eqp = string_find(al_car(Rest), "=", 0),
                                    case (Eqp =< 0) of
                                        true -> error(("xa-compile-air-obj-cli: --debug-map expects OLD=NEW, got: " ++ al_car(Rest)));
                                        false ->
                                            xa_obj_cli_parse(
                                                al_cdr(Rest),
                                                al_put(Opts, "debug-map", al_cons(al_cons(al_sub(al_car(Rest), 0, Eqp), al_sub(al_car(Rest), al_wrap((Eqp + 1)), al_len(al_car(Rest)))), maps:get("debug-map", Opts, nil)))
                                            )
                                    end;
                                    false -> error(("xa-compile-air-obj-cli: unknown option: " ++ al_str(A)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Rewrite object file `path` in place with DWARF debug info using `xa-dwarf-obj-add` (auto-detecting ELF64 or
%% Mach-O 64 by magic bytes). Returns 0.
% !caps: (!fs !try)
xa_dwarf_obj_add_file(Path, Dbg) ->
    write_file(Path, xa_dwarf_obj_add(read_file(Path), Dbg)),
    0.

%% After `xa-compile-air-obj-cli` wrote `out-obj`: supported targets (`x86-64-linux`, `aarch64-linux`,
%% `x86-64-linux-android`, `aarch64-linux-android`, and Apple Silicon Mach-O 64) already receive full DWARF in
%% `xa-obj-finish-*`; unsupported targets fail closed here.
% !caps: (!fs !try)
xa_dwarf_obj_cli_post(Opts, OutObj) ->
    Tgt = maps:get("target", Opts, nil),
    case al_null(maps:get("debug-comp-dir", Opts, nil)) of
        true -> 0;
        false -> case (al_truthy(xa_dwo_apple_target_p(Tgt)) orelse
            (Tgt =:= "x86-64-linux") orelse
            (Tgt =:= "aarch64-linux") orelse
            (Tgt =:= "x86-64-linux-android") orelse
            (Tgt =:= "aarch64-linux-android")) of
            true -> 0;
            false -> error(("-g: debug info is not supported for --target " ++ al_str(Tgt) ++ " yet"))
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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

