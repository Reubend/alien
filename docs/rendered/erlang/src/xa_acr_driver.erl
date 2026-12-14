% [Alien pure view (erlang) | 85 fns, 0 structs | 10 effectful]
-module(alien_mod).
-export([xa_acr_mk_manifest/9, xa_acr_man_name/1, xa_acr_man_rt_forms/1, xa_acr_man_expected_sigs/1, xa_acr_man_bridge_map/1, xa_acr_man_extra_asm_ir/1, xa_acr_man_asm_roots/1, xa_acr_man_extra_data_ir/1, xa_acr_man_data_labels/1, xa_acr_man_reloc_targets/1, xa_acr_ok/1, xa_acr_err/1, xa_acr_ok_p/1, xa_acr_param_types/2, xa_acr_all_val_types_p/1, xa_acr_collect_entry_aliases/2, xa_acr_merge_map_keys/3, xa_acr_merge_map/2, xa_acr_collect_air_data_names/2, xa_acr_prepare_manifest/1, xa_acr_validate_manifest/1, xa_acr_index_expected_sigs/2, xa_acr_scan_asm_ir/3, xa_acr_val_aliases/6, xa_acr_val_rt_forms/11, xa_acr_check_all_sigs_matched/2, xa_acr_check_asm_no_stock_coll/3, xa_acr_join_asm_names/2, xa_acr_val_asm_roots/7, xa_acr_val_data_labels/6, xa_acr_check_no_undeclared_data_lbls/2, xa_acr_val_reloc_targets/3, xa_acr_check_ir_relocs/3, xa_acr_val_bridge_map/3, xa_acr_index_asm_roots/2, xa_acr_check_asm_calls_m/3, xa_acr_check_asm_calls/2, xa_acr_scan_x64_asm_refs/2, xa_acr_scan_a64_asm_refs/2, xa_acr_refs_has_p/2, xa_acr_drop_stash_refs/2, xa_acr_add_stash_opt_refs/2, xa_acr_shake_asm/3, xa_acr_shake_opt_bundle/6, xa_acr_p0_stub_ir/0, xa_acr_p0_data_ir/0, xa_acr_p0_rt_forms/0, xa_acr_p0_expected_sigs/0, xa_acr_p0_manifest/0, xa_acr_rt_qos_stamp_forms/1, xa_acr_compile_elf_rt_qos_packed/1, xa_acr_compile_elf_o2_rt_qos_packed/1, xa_acr_compile_elf_coop_rt_qos_packed/1, xa_acr_compile_a64_elf_rt_qos_packed/1, xa_acr_compile_a64_elf_o2_rt_qos_packed/1, xa_acr_compile_a64_elf_coop_rt_qos_packed/1]).

%% Construct a checked P0 optional runtime manifest record bundling trusted forms, signatures,
%% bridges, handwritten assembly stubs, static data IR, declared data labels, and relocations.
xa_acr_mk_manifest(Name, RtForms, ExpectedSigs, BridgeMap, ExtraAsmIr, AsmRoots, ExtraDataIr, DataLabels, RelocTargets) ->
    [
        Name,
        RtForms,
        ExpectedSigs,
        BridgeMap,
        ExtraAsmIr,
        AsmRoots,
        ExtraDataIr,
        DataLabels,
        RelocTargets
    ].

%% Return the manifest identifier string.
xa_acr_man_name(M) ->
    al_nth(0, M).

%% Return the manifest's trusted Alien-S v2 (data ...) and (routine ...) forms.
xa_acr_man_rt_forms(M) ->
    al_nth(1, M).

%% Return the manifest's exact-signature allowlist entries: ((name param-types ret-types) ...).
xa_acr_man_expected_sigs(M) ->
    al_nth(2, M).

%% Return the manifest's user-to-runtime bridge entries: ((user-fn rt-target arity) ...).
xa_acr_man_bridge_map(M) ->
    al_nth(3, M).

%% Return the manifest's forward x86-64 handwritten ASM IR list.
xa_acr_man_extra_asm_ir(M) ->
    al_nth(4, M).

%% Return the manifest's declared handwritten ASM root entries: ((label param-types ret-types) ...).
xa_acr_man_asm_roots(M) ->
    al_nth(5, M).

%% Return the manifest's forward x86-64 static .data IR list.
xa_acr_man_extra_data_ir(M) ->
    al_nth(6, M).

%% Return the manifest's declared static .data label list.
xa_acr_man_data_labels(M) ->
    al_nth(7, M).

%% Return the manifest's declared quad-label relocation target list.
xa_acr_man_reloc_targets(M) ->
    al_nth(8, M).

%% Return (cons t val) for an internal validation success result.
xa_acr_ok(V) ->
    al_cons(true, V).

%% Return (cons nil msg) for an internal fail-closed validation error.
xa_acr_err(Msg) ->
    al_cons(nil, Msg).

%% True iff a validation result succeeded.
xa_acr_ok_p(R) ->
    ((is_list(R) andalso R =/= []) andalso (not al_null(al_car(R)))).

%% Extract parameter type strings from parsed Alien-S v2 parameter descriptors ((nm ty nil) ...).
xa_acr_param_types(Params, Acc) ->
    case (Params =:= nil orelse Params =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_acr_param_types(al_cdr(Params), al_cons(al_nth(1, al_car(Params)), Acc))
    end.

%% True iff every element of a type-name list equals "val".
xa_acr_all_val_types_p(Tys) ->
    case (Tys =:= nil orelse Tys =:= []) of
        true -> true;
        false -> case (not (al_car(Tys) =:= "val")) of
            true -> nil;
            false -> xa_acr_all_val_types_p(al_cdr(Tys))
        end
    end.

%% Collect (entry ...) alias strings from parsed Alien-S v2 routine attrs.
xa_acr_collect_entry_aliases(Attrs, Acc) ->
    case (Attrs =:= nil orelse Attrs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            A = al_car(Attrs),
            case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= "entry")) of
                true -> xa_acr_collect_entry_aliases(al_cdr(Attrs), xa_rev_prepend(al_cdr(A), Acc));
                false -> xa_acr_collect_entry_aliases(al_cdr(Attrs), Acc)
            end
    end.

%% Merge all key-value pairs from map src into map dst (tail-recursive over src keys).
xa_acr_merge_map_keys(Ks, Src, Dst) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false ->
            K = al_car(Ks),
            Hit = xa_sb_get(K, Src),
            xa_acr_merge_map_keys(
                al_cdr(Ks),
                Src,
                case (Hit =:= nil orelse Hit =:= []) of
                    true -> Dst;
                    false -> xa_sb_put(K, al_cdr(Hit), Dst)
                end
            )
    end.

%% Merge map src onto map dst, overwriting matching keys.
xa_acr_merge_map(Src, Dst) ->
    xa_acr_merge_map_keys(maps:keys(Src), Src, Dst).

%% Collect label names from stock AIR (data ...) records into a membership map.
xa_acr_collect_air_data_names(Items, Acc) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> Acc;
        false -> xa_acr_collect_air_data_names(al_cdr(Items), xa_sb_put(al_nth(0, al_car(Items)), true, Acc))
    end.

%% Build the complete set of stock .data and AIR (data ...) labels to prevent collisions.
% local
xa_acr_stock_data_names_from(Items) ->
    xa_acr_collect_air_data_names(
        Items,
        xa_air_m4b_collect_data_lbls(xa_air_m4b_rt_data_opts(nil, nil), #{})
    ).

%% Index trusted stock symbols once and pass the same snapshot to validation and runtime lowering.
%% Returns (validation-result . stock-raw), so no caller can supply a competing stock symbol set.
xa_acr_prepare_manifest(Man) ->
    StockRaw = xa_air_rt_full_raw_and_lbl_map(),
    al_cons(xa_acr_validate_manifest_with_stock(Man, StockRaw), StockRaw).

%% Validate a standalone optional runtime manifest using the compiler's bundled stock runtime.
xa_acr_validate_manifest(Man) ->
    al_car(xa_acr_prepare_manifest(Man)).

%% Index expected signature allowlist ((name ptypes rtypes) ...) into a map; fail closed on duplicates.
xa_acr_index_expected_sigs(Xs, Seen) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_acr_ok(Seen);
        false ->
            It = al_car(Xs),
            case (not ((is_list(It) andalso It =/= []) andalso
                al_truthy(xa_air_proper_list_p(It)) andalso
                (xa_list_len(It) == 3) andalso
                is_list(al_nth(0, It)))) of
                true -> xa_acr_err("acr-manifest: malformed expected-sigs entry");
                false ->
                    Nm = al_nth(0, It),
                    case (not al_null(xa_sb_get(Nm, Seen))) of
                        true -> xa_acr_err(("acr-manifest: duplicate expected signature for " ++ Nm));
                        false -> xa_acr_index_expected_sigs(al_cdr(Xs), xa_sb_put(Nm, al_cons(al_nth(1, It), al_nth(2, It)), Seen))
                    end
            end
    end.

%% Scan normalized x86-64 IR instructions for (label name) [opcode 0] and (quad-label name) [opcode 47].
%% Returns (cons label-map reloc-list) or (xa-acr-err ...) on duplicate label definitions.
xa_acr_scan_asm_ir(Insts, Lbls, Relocs) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> xa_acr_ok(al_cons(Lbls, lists:reverse(Relocs)));
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case (is_number(Op) andalso (Op == 0)) of
                true -> Nm = al_nth(1, Ins),
                case (not is_list(Nm)) of
                    true -> xa_acr_err("acr-manifest: non-string label in IR");
                    false -> case (not al_null(xa_sb_get(Nm, Lbls))) of
                        true -> xa_acr_err(("acr-manifest: duplicate IR label " ++ Nm));
                        false -> xa_acr_scan_asm_ir(al_cdr(Insts), xa_sb_put(Nm, true, Lbls), Relocs)
                    end
                end;
                false -> case (is_number(Op) andalso (Op == 47)) of
                    true -> Tgt = al_nth(1, Ins),
                    case (not is_list(Tgt)) of
                        true -> xa_acr_err("acr-manifest: non-string quad-label target in IR");
                        false -> xa_acr_scan_asm_ir(al_cdr(Insts), Lbls, al_cons(Tgt, Relocs))
                    end;
                    false -> xa_acr_scan_asm_ir(al_cdr(Insts), Lbls, Relocs)
                end
            end
    end.

%% Register and validate (entry ...) aliases for one optional routine against stock and seen sets.
xa_acr_val_aliases(Aliases, Arity, StockRt, StockData, OptLbls, SeenSyms) ->
    case (Aliases =:= nil orelse Aliases =:= []) of
        true -> xa_acr_ok(al_cons(OptLbls, SeenSyms));
        false ->
            Al = al_car(Aliases),
            case (not is_list(Al)) of
                true -> xa_acr_err("acr-manifest: non-string entry alias");
                false -> case (not al_null(xa_sb_get(Al, StockRt))) of
                    true -> xa_acr_err(("acr-manifest: entry alias collides with stock routine " ++ Al));
                    false -> case (not al_null(xa_sb_get(Al, StockData))) of
                        true -> xa_acr_err(("acr-manifest: entry alias collides with stock data " ++ Al));
                        false -> case (not al_null(xa_sb_get(Al, SeenSyms))) of
                            true -> xa_acr_err(("acr-manifest: duplicate symbol/alias " ++ Al));
                            false -> xa_acr_val_aliases(
                                al_cdr(Aliases),
                                Arity,
                                StockRt,
                                StockData,
                                xa_sb_put(Al, [Al, nil, Arity], OptLbls),
                                xa_sb_put(Al, true, SeenSyms)
                            )
                        end
                    end
                end
            end
    end.

%% Validate trusted Alien-S v2 (data ...) and (routine ...) forms against stock symbols and expected-sigs.
xa_acr_val_rt_forms(Forms, ExpSigs, StockRt, StockData, DataRev, RformsRev, OptSigs, OptLbls, SeenSyms, MatchedSigs, RtPtypes) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true ->
            xa_acr_ok(
                [
                    lists:reverse(DataRev),
                    lists:reverse(RformsRev),
                    OptSigs,
                    OptLbls,
                    SeenSyms,
                    MatchedSigs,
                    RtPtypes
                ]
            );
        false ->
            F = al_car(Forms),
            case (not ((is_list(F) andalso F =/= []) andalso al_truthy(xa_air_proper_list_p(F)))) of
                true -> xa_acr_err("acr-manifest: malformed form in rt-forms");
                false ->
                    Kw = xa_air_rt_kw_str(al_car(F)),
                    case (Kw =:= "data") of
                        true -> Dr = xa_air_parse_data(F),
                        case al_truthy(xa_air_err_p(Dr)) of
                            true -> xa_acr_err(("acr-manifest: invalid data form: " ++ al_cdr(Dr)));
                            false ->
                                Drec = al_cdr(Dr),
                                Dnm = al_nth(0, Drec),
                                case (not al_null(xa_sb_get(Dnm, StockRt))) of
                                    true -> xa_acr_err(("acr-manifest: AIR data collides with stock routine " ++ Dnm));
                                    false -> case (not al_null(xa_sb_get(Dnm, StockData))) of
                                        true -> xa_acr_err(("acr-manifest: AIR data collides with stock data " ++ Dnm));
                                        false -> case (not al_null(xa_sb_get(Dnm, SeenSyms))) of
                                            true -> xa_acr_err(("acr-manifest: duplicate AIR data symbol " ++ Dnm));
                                            false -> xa_acr_val_rt_forms(
                                                al_cdr(Forms),
                                                ExpSigs,
                                                StockRt,
                                                StockData,
                                                al_cons(Drec, DataRev),
                                                RformsRev,
                                                OptSigs,
                                                OptLbls,
                                                xa_sb_put(Dnm, true, SeenSyms),
                                                MatchedSigs,
                                                RtPtypes
                                            )
                                        end
                                    end
                                end
                        end;
                        false -> case (Kw =:= "routine") of
                            true -> Hdr = xa_air_rt_parse_routine_hdr(F),
                            Nm = al_nth(0, Hdr),
                            Params = al_nth(1, Hdr),
                            Rets = al_nth(2, Hdr),
                            Attrs = al_nth(3, Hdr),
                            Ptypes = xa_acr_param_types(Params, nil),
                            Arity = xa_list_len(Ptypes),
                            Aliases = xa_acr_collect_entry_aliases(Attrs, nil),
                            Ehit = xa_sb_get(Nm, ExpSigs),
                            case (not al_null(xa_sb_get(Nm, StockRt))) of
                                true -> xa_acr_err(("acr-manifest: routine overrides stock symbol " ++ Nm));
                                false -> case (not al_null(xa_sb_get(Nm, StockData))) of
                                    true -> xa_acr_err(("acr-manifest: routine collides with stock data " ++ Nm));
                                    false -> case (not al_null(xa_sb_get(Nm, SeenSyms))) of
                                        true -> xa_acr_err(("acr-manifest: duplicate routine " ++ Nm));
                                        false -> case (Ehit =:= nil orelse Ehit =:= []) of
                                            true -> xa_acr_err(("acr-manifest: routine not in signature allowlist: " ++ Nm));
                                            false -> case ((not (Ptypes =:= al_car(al_cdr(Ehit)))) orelse (not (Rets =:= al_cdr(al_cdr(Ehit))))) of
                                                true -> xa_acr_err(("acr-manifest: signature mismatch for routine " ++ Nm));
                                                false -> OptLbls1 = xa_sb_put(Nm, [Nm, nil, Arity], OptLbls),
                                                Seen1 = xa_sb_put(Nm, true, SeenSyms),
                                                Ar = xa_acr_val_aliases(Aliases, Arity, StockRt, StockData, OptLbls1, Seen1),
                                                case (not al_truthy(xa_acr_ok_p(Ar))) of
                                                    true -> Ar;
                                                    false ->
                                                        xa_acr_val_rt_forms(
                                                            al_cdr(Forms),
                                                            ExpSigs,
                                                            StockRt,
                                                            StockData,
                                                            DataRev,
                                                            al_cons(F, RformsRev),
                                                            xa_sb_put(Nm, Rets, OptSigs),
                                                            al_car(al_cdr(Ar)),
                                                            al_cdr(al_cdr(Ar)),
                                                            xa_sb_put(Nm, true, MatchedSigs),
                                                            xa_sb_put(Nm, al_cons(Ptypes, Rets), RtPtypes)
                                                        )
                                                end
                                            end
                                        end
                                    end
                                end
                            end;
                            false -> xa_acr_err(("acr-manifest: unsupported form kind in rt-forms: " ++ Kw))
                        end
                    end
            end
    end.

%% Ensure every allowlisted entry in expected-sigs corresponded to an actual routine in rt-forms.
xa_acr_check_all_sigs_matched(Ks, Matched) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_acr_ok(true);
        false -> case al_null(xa_sb_get(al_car(Ks), Matched)) of
            true -> xa_acr_err(("acr-manifest: expected-sigs routine missing from rt-forms: " ++ al_car(Ks)));
            false -> xa_acr_check_all_sigs_matched(al_cdr(Ks), Matched)
        end
    end.

%% Ensure no label defined in extra-asm-ir collides with any stock runtime or stock data symbol.
xa_acr_check_asm_no_stock_coll(Ks, StockRt, StockData) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_acr_ok(true);
        false -> case ((al_car(Ks) =:= "_start") orelse (al_car(Ks) =:= "xa_bss_base")) of
            true -> xa_acr_err(("acr-manifest: reserved ELF label " ++ al_car(Ks)));
            false -> case (not al_null(xa_sb_get(al_car(Ks), StockRt))) of
                true -> xa_acr_err(("acr-manifest: extra-asm-ir label collides with stock routine " ++ al_car(Ks)));
                false -> case (not al_null(xa_sb_get(al_car(Ks), StockData))) of
                    true -> xa_acr_err(("acr-manifest: extra-asm-ir label collides with stock data " ++ al_car(Ks)));
                    false -> xa_acr_check_asm_no_stock_coll(al_cdr(Ks), StockRt, StockData)
                end
            end
        end
    end.

%% Add every assembler definition to the combined text/data namespace, not only callable roots.
xa_acr_join_asm_names(Ks, Seen) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_acr_ok(Seen);
        false -> case (not al_null(xa_sb_get(al_car(Ks), Seen))) of
            true -> xa_acr_err(("acr-manifest: duplicate text/data label " ++ al_car(Ks)));
            false -> xa_acr_join_asm_names(al_cdr(Ks), xa_sb_put(al_car(Ks), true, Seen))
        end
    end.

%% Validate declared handwritten ASM roots against normalized extra-asm-ir labels and stock symbols.
xa_acr_val_asm_roots(Roots, AsmLbls, StockRt, StockData, OptSigs, OptLbls, SeenSyms) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> xa_acr_ok([OptSigs, OptLbls, SeenSyms]);
        false ->
            It = al_car(Roots),
            case (not ((is_list(It) andalso It =/= []) andalso
                al_truthy(xa_air_proper_list_p(It)) andalso
                (xa_list_len(It) == 3) andalso
                is_list(al_nth(0, It)) andalso
                al_truthy(xa_air_proper_list_p(al_nth(1, It))) andalso
                al_truthy(xa_air_proper_list_p(al_nth(2, It))))) of
                true -> xa_acr_err("acr-manifest: malformed asm-roots entry");
                false ->
                    Nm = al_nth(0, It),
                    Arity = xa_list_len(al_nth(1, It)),
                    Rets = al_nth(2, It),
                    case (not al_null(xa_sb_get(Nm, StockRt))) of
                        true -> xa_acr_err(("acr-manifest: asm root collides with stock routine " ++ Nm));
                        false -> case (not al_null(xa_sb_get(Nm, StockData))) of
                            true -> xa_acr_err(("acr-manifest: asm root collides with stock data " ++ Nm));
                            false -> case (not al_null(xa_sb_get(Nm, SeenSyms))) of
                                true -> xa_acr_err(("acr-manifest: duplicate asm root " ++ Nm));
                                false -> case al_null(xa_sb_get(Nm, AsmLbls)) of
                                    true -> xa_acr_err(("acr-manifest: asm root not defined in extra-asm-ir: " ++ Nm));
                                    false -> xa_acr_val_asm_roots(
                                        al_cdr(Roots),
                                        AsmLbls,
                                        StockRt,
                                        StockData,
                                        xa_sb_put(Nm, Rets, OptSigs),
                                        xa_sb_put(Nm, [Nm, nil, Arity], OptLbls),
                                        xa_sb_put(Nm, true, SeenSyms)
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Validate declared static .data labels against extra-data-ir definitions and stock symbols.
xa_acr_val_data_labels(Dlbls, IrLbls, StockRt, StockData, SeenSyms, DeclMap) ->
    case (Dlbls =:= nil orelse Dlbls =:= []) of
        true -> xa_acr_ok(al_cons(SeenSyms, DeclMap));
        false ->
            Nm = al_car(Dlbls),
            case (not is_list(Nm)) of
                true -> xa_acr_err("acr-manifest: non-string entry in data-labels");
                false -> case ((Nm =:= "_start") orelse (Nm =:= "xa_bss_base")) of
                    true -> xa_acr_err(("acr-manifest: reserved ELF label " ++ Nm));
                    false -> case (not al_null(xa_sb_get(Nm, StockRt))) of
                        true -> xa_acr_err(("acr-manifest: data label collides with stock routine " ++ Nm));
                        false -> case (not al_null(xa_sb_get(Nm, StockData))) of
                            true -> xa_acr_err(("acr-manifest: data label collides with stock data " ++ Nm));
                            false -> case (not al_null(xa_sb_get(Nm, SeenSyms))) of
                                true -> xa_acr_err(("acr-manifest: duplicate data label " ++ Nm));
                                false -> case al_null(xa_sb_get(Nm, IrLbls)) of
                                    true -> xa_acr_err(("acr-manifest: declared data label missing from extra-data-ir: " ++ Nm));
                                    false -> xa_acr_val_data_labels(
                                        al_cdr(Dlbls),
                                        IrLbls,
                                        StockRt,
                                        StockData,
                                        xa_sb_put(Nm, true, SeenSyms),
                                        xa_sb_put(Nm, true, DeclMap)
                                    )
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Ensure every (label ...) emitted in extra-data-ir is explicitly listed in data-labels.
xa_acr_check_no_undeclared_data_lbls(Ks, DeclMap) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> xa_acr_ok(true);
        false -> case al_null(xa_sb_get(al_car(Ks), DeclMap)) of
            true -> xa_acr_err(("acr-manifest: undeclared label in extra-data-ir: " ++ al_car(Ks)));
            false -> xa_acr_check_no_undeclared_data_lbls(al_cdr(Ks), DeclMap)
        end
    end.

%% Build a membership map of declared relocation targets and verify each resolves to a known optional symbol.
xa_acr_val_reloc_targets(Targets, KnownSyms, Acc) ->
    case (Targets =:= nil orelse Targets =:= []) of
        true -> xa_acr_ok(Acc);
        false ->
            Tgt = al_car(Targets),
            case (not is_list(Tgt)) of
                true -> xa_acr_err("acr-manifest: non-string relocation target");
                false -> case al_null(xa_sb_get(Tgt, KnownSyms)) of
                    true -> xa_acr_err(("acr-manifest: unresolved relocation target " ++ Tgt));
                    false -> xa_acr_val_reloc_targets(al_cdr(Targets), KnownSyms, xa_sb_put(Tgt, true, Acc))
                end
            end
    end.

%% Ensure every (quad-label ...) found in extra-data-ir is declared in reloc-targets and resolves.
xa_acr_check_ir_relocs(IrRelocs, DeclRelocs, KnownSyms) ->
    case (IrRelocs =:= nil orelse IrRelocs =:= []) of
        true -> xa_acr_ok(true);
        false ->
            Tgt = al_car(IrRelocs),
            case al_null(xa_sb_get(Tgt, DeclRelocs)) of
                true -> xa_acr_err(("acr-manifest: undeclared quad-label relocation in extra-data-ir: " ++ Tgt));
                false -> case al_null(xa_sb_get(Tgt, KnownSyms)) of
                    true -> xa_acr_err(("acr-manifest: unresolved quad-label target in extra-data-ir: " ++ Tgt));
                    false -> xa_acr_check_ir_relocs(al_cdr(IrRelocs), DeclRelocs, KnownSyms)
                end
            end
    end.

%% Validate bridge-map entries ((user-fn rt-target arity) ...) against optional routines only.
xa_acr_val_bridge_map(Bmap, RtPtypes, SeenUsers) ->
    case (Bmap =:= nil orelse Bmap =:= []) of
        true -> xa_acr_ok(SeenUsers);
        false ->
            It = al_car(Bmap),
            case (not ((is_list(It) andalso It =/= []) andalso
                al_truthy(xa_air_proper_list_p(It)) andalso
                (xa_list_len(It) == 3) andalso
                is_list(al_nth(0, It)) andalso
                is_list(al_nth(1, It)) andalso
                is_number(al_nth(2, It)))) of
                true -> xa_acr_err("acr-manifest: malformed bridge-map entry");
                false ->
                    Ufn = al_nth(0, It),
                    Rtgt = al_nth(1, It),
                    Arity = al_nth(2, It),
                    Rhit = xa_sb_get(Rtgt, RtPtypes),
                    case (not al_null(xa_sb_get(Ufn, SeenUsers))) of
                        true -> xa_acr_err(("acr-manifest: duplicate bridge user function " ++ Ufn));
                        false -> case (Rhit =:= nil orelse Rhit =:= []) of
                            true -> xa_acr_err(("acr-manifest: bridge target is not an optional routine: " ++ Rtgt));
                            false -> case (not (xa_list_len(al_car(al_cdr(Rhit))) == Arity)) of
                                true -> xa_acr_err(("acr-manifest: bridge arity mismatch for " ++ Ufn));
                                false -> case (not al_truthy(xa_acr_all_val_types_p(al_car(al_cdr(Rhit))))) of
                                    true -> xa_acr_err(("acr-manifest: bridge target must take val parameters: " ++ Rtgt));
                                    false -> case (not (al_cdr(al_cdr(Rhit)) =:= ["val"])) of
                                        true -> xa_acr_err(("acr-manifest: bridge target must return (val): " ++ Rtgt));
                                        false -> xa_acr_val_bridge_map(al_cdr(Bmap), RtPtypes, xa_sb_put(Ufn, It, SeenUsers))
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Validate against stock labels and data indexed from the compiler's own bundled runtime.
% local
xa_acr_validate_manifest_with_stock(Man, StockRaw) ->
    case (not ((is_list(Man) andalso Man =/= []) andalso
        al_truthy(xa_air_proper_list_p(Man)) andalso
        (xa_list_len(Man) == 9) andalso
        is_list(xa_acr_man_name(Man)))) of
        true -> xa_acr_err("acr-manifest: malformed manifest record");
        false ->
            Esr = xa_acr_index_expected_sigs(xa_acr_man_expected_sigs(Man), #{}),
            case (not al_truthy(xa_acr_ok_p(Esr))) of
                true -> Esr;
                false ->
                    ExpSigs = al_cdr(Esr),
                    StockRt = xa_sb_put("_start", true, xa_sb_put("xa_bss_base", true, al_nth(3, StockRaw))),
                    StockData = xa_acr_stock_data_names_from(al_nth(0, StockRaw)),
                    Rtr = xa_acr_val_rt_forms(
                        xa_acr_man_rt_forms(Man),
                        ExpSigs,
                        StockRt,
                        StockData,
                        nil,
                        nil,
                        #{},
                        #{},
                        #{},
                        #{},
                        #{}
                    ),
                    case (not al_truthy(xa_acr_ok_p(Rtr))) of
                        true -> Rtr;
                        false ->
                            Rtv = al_cdr(Rtr),
                            OptData = al_nth(0, Rtv),
                            OptRforms = al_nth(1, Rtv),
                            OptSigs0 = al_nth(2, Rtv),
                            OptLbls0 = al_nth(3, Rtv),
                            Seen0 = al_nth(4, Rtv),
                            MatchedSigs = al_nth(5, Rtv),
                            RtPtypes = al_nth(6, Rtv),
                            Msr = xa_acr_check_all_sigs_matched(maps:keys(ExpSigs), MatchedSigs),
                            case (not al_truthy(xa_acr_ok_p(Msr))) of
                                true -> Msr;
                                false ->
                                    AsmNorm = xa_norm_insts(xa_acr_man_extra_asm_ir(Man)),
                                    Asr = xa_acr_scan_asm_ir(AsmNorm, #{}, nil),
                                    case (not al_truthy(xa_acr_ok_p(Asr))) of
                                        true -> Asr;
                                        false ->
                                            AsmLbls = al_car(al_cdr(Asr)),
                                            AsmNames = maps:keys(AsmLbls),
                                            Acr = xa_acr_check_asm_no_stock_coll(AsmNames, StockRt, StockData),
                                            Asj = xa_acr_join_asm_names(AsmNames, Seen0),
                                            case (not (al_truthy(xa_acr_ok_p(Acr)) andalso
                                                al_truthy(xa_acr_ok_p(Asj)) andalso
                                                al_null(al_cdr(al_cdr(Asr))))) of
                                                true ->
                                                    case (not al_truthy(xa_acr_ok_p(Acr))) of
                                                        true -> Acr;
                                                        false -> case (not al_truthy(xa_acr_ok_p(Asj))) of
                                                            true -> Asj;
                                                            false -> xa_acr_err("acr-manifest: quad-label outside data")
                                                        end
                                                    end;
                                                false ->
                                                    Arr = xa_acr_val_asm_roots(
                                                        xa_acr_man_asm_roots(Man),
                                                        AsmLbls,
                                                        StockRt,
                                                        StockData,
                                                        OptSigs0,
                                                        OptLbls0,
                                                        Seen0
                                                    ),
                                                    case (not al_truthy(xa_acr_ok_p(Arr))) of
                                                        true -> Arr;
                                                        false ->
                                                            Arv = al_cdr(Arr),
                                                            OptSigs = al_nth(0, Arv),
                                                            OptLbls = al_nth(1, Arv),
                                                            Seen1 = al_cdr(Asj),
                                                            DataNorm = xa_norm_insts(xa_acr_man_extra_data_ir(Man)),
                                                            Dsr = xa_acr_scan_asm_ir(DataNorm, #{}, nil),
                                                            case (not al_truthy(xa_acr_ok_p(Dsr))) of
                                                                true -> Dsr;
                                                                false ->
                                                                    IrDlbls = al_car(al_cdr(Dsr)),
                                                                    IrRelocs = al_cdr(al_cdr(Dsr)),
                                                                    Dlr = xa_acr_val_data_labels(xa_acr_man_data_labels(Man), IrDlbls, StockRt, StockData, Seen1, #{}),
                                                                    case (not al_truthy(xa_acr_ok_p(Dlr))) of
                                                                        true -> Dlr;
                                                                        false ->
                                                                            Seen2 = al_car(al_cdr(Dlr)),
                                                                            DeclDlbls = al_cdr(al_cdr(Dlr)),
                                                                            Udr = xa_acr_check_no_undeclared_data_lbls(maps:keys(IrDlbls), DeclDlbls),
                                                                            case (not al_truthy(xa_acr_ok_p(Udr))) of
                                                                                true -> Udr;
                                                                                false ->
                                                                                    Rtr2 = xa_acr_val_reloc_targets(xa_acr_man_reloc_targets(Man), Seen2, #{}),
                                                                                    case (not al_truthy(xa_acr_ok_p(Rtr2))) of
                                                                                        true -> Rtr2;
                                                                                        false ->
                                                                                            Irr = xa_acr_check_ir_relocs(IrRelocs, al_cdr(Rtr2), Seen2),
                                                                                            case (not al_truthy(xa_acr_ok_p(Irr))) of
                                                                                                true -> Irr;
                                                                                                false ->
                                                                                                    Bmr = xa_acr_val_bridge_map(xa_acr_man_bridge_map(Man), RtPtypes, #{}),
                                                                                                    case (not al_truthy(xa_acr_ok_p(Bmr))) of
                                                                                                        true -> Bmr;
                                                                                                        false -> xa_acr_ok([OptData, OptRforms, OptSigs, OptLbls, AsmNorm, DataNorm, al_cdr(Bmr)])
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

%% Index handwritten ASM root signatures into a map (name -> root-entry) for O(1) call-site lookup.
xa_acr_index_asm_roots(Roots, Acc) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> Acc;
        false -> xa_acr_index_asm_roots(al_cdr(Roots), xa_sb_put(al_car(al_car(Roots)), al_car(Roots), Acc))
    end.

%% Check explicit native ABI argument types, including the exact count.
% local
xa_acr_asm_args_match(Args, Types, Table) ->
    case (Args =:= nil orelse Args =:= []) of
        true -> (Types =:= nil orelse Types =:= []);
        false -> case (Types =:= nil orelse Types =:= []) of
            true -> nil;
            false -> case (xa_air_v_op_type(al_car(Args), Table) =:= al_car(Types)) of
                true -> xa_acr_asm_args_match(al_cdr(Args), al_cdr(Types), Table);
                false -> nil
            end
        end
    end.

%% AIR's built-in verifier does not enforce handwritten call.rt signatures.
% local
xa_acr_asm_signature_ok(Args, Rets, Table, RootsM) ->
    Root = xa_sb_get_val(xa_air_v_callee_name(Args), RootsM),
    case (Root =:= nil orelse Root =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_nth(2, Root) =:= Rets) of
                true ->
                    xa_acr_asm_args_match(al_cdr(Args), al_nth(1, Root), Table);
                false -> nil
            end
    end.

%% Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
% local
xa_acr_check_asm_insts(Is, I, N, Table, RootsM, Pfx) ->
    case (I >= N) of
        true -> true;
        false ->
            Ins = xa_air_v_inst_at(Is, I),
            Op = xa_air_inst_op(Ins),
            case (al_truthy(xa_air_v_any_call_op_p(Op)) andalso
                (not al_truthy(xa_acr_asm_signature_ok(
                    xa_air_inst_args(Ins),
                    xa_acr_param_types(xa_air_inst_dsts(Ins), nil),
                    Table,
                    RootsM
                )))) of
                true -> error((Pfx ++ (": ASM call signature mismatch: " ++ xa_air_v_callee_name(xa_air_inst_args(Ins)))));
                false -> xa_acr_check_asm_insts(Is, al_wrap((I + 1)), N, Table, RootsM, Pfx)
            end
    end.

%% Tail calls use the enclosing ABI return type instead of lowered destinations.
% local
xa_acr_check_asm_blocks(Bs, I, N, Table, Rets, RootsM, Pfx) ->
    case (I >= N) of
        true -> true;
        false ->
            B = xa_air_v_blk_at(Bs, I),
            Is = xa_air_blk_insts(B),
            Term = xa_air_blk_term(B),
            Op = xa_air_term_op(Term),
            xa_acr_check_asm_insts(Is, 0, xa_air_v_ninsts(Is), Table, RootsM, Pfx),
            case (((Op =:= "tailcall.rt") orelse (Op =:= "tailcall") orelse (Op =:= "tailcall.u")) andalso
                (not al_truthy(xa_acr_asm_signature_ok(xa_air_term_args(Term), Rets, Table, RootsM)))) of
                true -> error((Pfx ++ (": ASM tailcall signature mismatch: " ++ xa_air_v_callee_name(xa_air_term_args(Term)))));
                false -> xa_acr_check_asm_blocks(Bs, al_wrap((I + 1)), N, Table, Rets, RootsM, Pfx)
            end
    end.

%% Walk every lowered optional routine against the indexed handwritten ASM root map with error prefix pfx.
xa_acr_check_asm_calls_m(Fs, RootsM, Pfx) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> true;
        false ->
            F = al_car(Fs),
            Bs = xa_air_fn_blocks(F),
            xa_acr_check_asm_blocks(
                Bs,
                0,
                xa_air_v_nblks(Bs),
                xa_air_fn_valtbl(F),
                xa_air_fn_rets(F),
                RootsM,
                Pfx
            ),
            xa_acr_check_asm_calls_m(al_cdr(Fs), RootsM, Pfx)
    end.

%% Check all handwritten call boundaries before emitting native code.
xa_acr_check_asm_calls(Fs, Roots) ->
    xa_acr_check_asm_calls_m(Fs, xa_acr_index_asm_roots(Roots, #{}), "acr-adapter").

%% Match one normalized 6-instruction xa-rt-data-bclo record at the head of xs; returns (list clbl flbl tail) or nil.
% local
xa_acr_data_bclo_at_p(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs)) orelse al_null(al_cdr(al_cdr(Xs)))) of
        true -> nil;
        false ->
            I0 = al_car(Xs),
            Xs1 = al_cdr(Xs),
            I1 = al_car(Xs1),
            Xs2 = al_cdr(Xs1),
            I2 = al_car(Xs2),
            Xs3 = al_cdr(Xs2),
            case ((is_list(I0) andalso I0 =/= []) andalso
                (al_car(I0) =:= 0) andalso
                is_list(al_nth(1, I0)) andalso
                (is_list(I1) andalso I1 =/= []) andalso
                (al_car(I1) =:= 46) andalso
                (al_nth(1, I1) =:= 10272) andalso
                (is_list(I2) andalso I2 =/= []) andalso
                (al_car(I2) =:= 47) andalso
                is_list(al_nth(1, I2)) andalso
                (is_list(Xs3) andalso Xs3 =/= []) andalso
                al_pairp(al_cdr(Xs3)) andalso
                al_pairp(al_cdr(al_cdr(Xs3)))) of
                true ->
                    I3 = al_car(Xs3),
                    Xs4 = al_cdr(Xs3),
                    I4 = al_car(Xs4),
                    Xs5 = al_cdr(Xs4),
                    I5 = al_car(Xs5),
                    case ((is_list(I3) andalso I3 =/= []) andalso
                        (al_car(I3) =:= 46) andalso
                        (is_list(I4) andalso I4 =/= []) andalso
                        (al_car(I4) =:= 46) andalso
                        (al_nth(1, I4) =:= 0) andalso
                        (is_list(I5) andalso I5 =/= []) andalso
                        (al_car(I5) =:= 46) andalso
                        (al_nth(1, I5) =:= 7)) of
                        true -> [al_nth(1, I0), al_nth(1, I2), al_cdr(Xs5)];
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Scan normalized static .data IR into (cons bclo-target-map non-bclo-relocs) for optional runtime shaking.
% local
xa_acr_scan_data_bclos(Xs, BcloM, ExtraRelocs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(BcloM, ExtraRelocs);
        false ->
            Hit = xa_acr_data_bclo_at_p(Xs),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    xa_acr_scan_data_bclos(
                        al_nth(2, Hit),
                        xa_sb_put(al_nth(0, Hit), al_nth(1, Hit), BcloM),
                        ExtraRelocs
                    );
                false ->
                    Ins = al_car(Xs),
                    xa_acr_scan_data_bclos(
                        al_cdr(Xs),
                        BcloM,
                        case ((is_list(Ins) andalso Ins =/= []) andalso (al_car(Ins) =:= 47) andalso is_list(al_nth(1, Ins))) of
                            true -> al_cons(al_nth(1, Ins), ExtraRelocs);
                            false -> ExtraRelocs
                        end
                    )
            end
    end.

%% Keep all non-bclo static .data items and only bclo records whose target routine survived tree-shaking.
% local
xa_acr_shake_data_norm(Xs, Visited, AliasM0, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Hit = xa_acr_data_bclo_at_p(Xs),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    Flbl = al_nth(1, Hit),
                    Canon = xa_sb_get_val(Flbl, AliasM0),
                    Keep = case (Canon =:= nil orelse Canon =:= []) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            xa_sb_has_p(Canon, Visited)
                    end,
                    case al_truthy(Keep) of
                        true ->
                            Xs1 = al_cdr(Xs),
                            Xs2 = al_cdr(Xs1),
                            Xs3 = al_cdr(Xs2),
                            Xs4 = al_cdr(Xs3),
                            Xs5 = al_cdr(Xs4),
                            xa_acr_shake_data_norm(
                                al_nth(2, Hit),
                                Visited,
                                AliasM0,
                                [al_car(Xs5) | [al_car(Xs4) | [al_car(Xs3) | [al_car(Xs2) | [al_car(Xs1) | al_cons(al_car(Xs), Acc)]]]]]
                            );
                        false -> xa_acr_shake_data_norm(al_nth(2, Hit), Visited, AliasM0, Acc)
                    end;
                false -> xa_acr_shake_data_norm(al_cdr(Xs), Visited, AliasM0, al_cons(al_car(Xs), Acc))
            end
    end.

%% Map each bclo label clbl in bclo-m to the canonical optional routine name of its target flbl.
% local
xa_acr_add_bclo_aliases(Ks, BcloM, AliasM0, AliasM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> AliasM;
        false ->
            Clbl = al_car(Ks),
            Flbl = xa_sb_get_val(Clbl, BcloM),
            Canon = case is_list(Flbl) of
                true -> xa_sb_get_val(Flbl, AliasM0);
                false -> nil
            end,
            xa_acr_add_bclo_aliases(
                al_cdr(Ks),
                BcloM,
                AliasM0,
                case (Canon =:= nil orelse Canon =:= []) of
                    true -> AliasM;
                    false -> xa_sb_put(Clbl, Canon, AliasM)
                end
            )
    end.

%% Map every fn-lbl-map key (e.g. __acr_b_*) whose target routine is in alias-m0 to that canonical routine name.
% local
xa_acr_add_fnlbl_aliases(Ks, FnLblMap, AliasM0, AliasM) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> AliasM;
        false ->
            K = al_car(Ks),
            Ent = xa_sb_get_val(K, FnLblMap),
            Rtgt = case (is_list(Ent) andalso Ent =/= []) of
                true -> al_nth(0, Ent);
                false -> nil
            end,
            Canon = case is_list(Rtgt) of
                true -> xa_sb_get_val(Rtgt, AliasM0);
                false -> nil
            end,
            xa_acr_add_fnlbl_aliases(
                al_cdr(Ks),
                FnLblMap,
                AliasM0,
                case (Canon =:= nil orelse Canon =:= []) of
                    true -> AliasM;
                    false -> xa_sb_put(K, Canon, AliasM)
                end
            )
    end.

%% Collect all string label references from normalized x86-64 handwritten ASM IR (jcc, jmp, call, rip-rel, quad-label).
xa_acr_scan_x64_asm_refs(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> -1
            end,
            case ((Op =:= 5) orelse (Op =:= 15) orelse (Op =:= 16)) of
                true -> T2 = al_nth(2, Ins),
                xa_acr_scan_x64_asm_refs(
                    al_cdr(Insts),
                    case is_list(T2) of
                        true -> al_cons(T2, Acc);
                        false -> Acc
                    end
                );
                false -> case ((Op =:= 7) orelse (Op =:= 9) orelse (Op =:= 17) orelse (Op =:= 47)) of
                    true -> T1 = al_nth(1, Ins),
                    xa_acr_scan_x64_asm_refs(
                        al_cdr(Insts),
                        case is_list(T1) of
                            true -> al_cons(T1, Acc);
                            false -> Acc
                        end
                    );
                    false -> xa_acr_scan_x64_asm_refs(al_cdr(Insts), Acc)
                end
            end
    end.

%% Collect all string label references from AArch64 handwritten ASM IR (branches, calls, adr, reloc words).
xa_acr_scan_a64_asm_refs(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((Op =:= b) orelse
                (Op =:= 'b-far') orelse
                (Op =:= bl) orelse
                (Op =:= 'u64-lbl') orelse
                (Op =:= addr)) of
                true -> T1 = al_nth(1, Ins),
                xa_acr_scan_a64_asm_refs(
                    al_cdr(Insts),
                    case is_list(T1) of
                        true -> al_cons(T1, Acc);
                        false -> Acc
                    end
                );
                false -> case ((Op =:= bcond) orelse
                    (Op =:= 'bcond-far') orelse
                    (Op =:= cbz) orelse
                    (Op =:= cbnz) orelse
                    (Op =:= 'cbz-far') orelse
                    (Op =:= 'cbnz-far') orelse
                    (Op =:= 'adr-lbl') orelse
                    (Op =:= 'adr-lbl-add') orelse
                    (Op =:= 'adr-ldr-x')) of
                    true -> T2 = al_nth(2, Ins),
                    xa_acr_scan_a64_asm_refs(
                        al_cdr(Insts),
                        case is_list(T2) of
                            true -> al_cons(T2, Acc);
                            false -> Acc
                        end
                    );
                    false -> case ((Op =:= tbz) orelse
                        (Op =:= tbnz) orelse
                        (Op =:= 'tbz-far') orelse
                        (Op =:= 'tbnz-far') orelse
                        (Op =:= 'adr-str-x')) of
                        true -> T3 = al_nth(3, Ins),
                        xa_acr_scan_a64_asm_refs(
                            al_cdr(Insts),
                            case is_list(T3) of
                                true -> al_cons(T3, Acc);
                                false -> Acc
                            end
                        );
                        false -> xa_acr_scan_a64_asm_refs(al_cdr(Insts), Acc)
                    end
                end
            end
    end.

%% Preserve the original ISA/PAL impl chain, adding only the disabled ACR feature arms.
%% stash-mode: 'open (object/--lib), 'none (closed binary with no recv-match), or 'tracked (closed binary with recv-match).
% local
xa_acr_feature_target(Target, NodeP, ReactorP, StashMode) ->
    case (al_truthy(NodeP) andalso al_truthy(ReactorP) andalso (StashMode =:= tracked)) of
        true -> Target;
        false ->
            Td = case is_list(Target) of
                true -> xa_tgt_lookup(Target);
                false -> Target
            end,
            Chain = xa_air_rt_target_chain(Target),
            R0 = case (StashMode =:= none) of
                true -> al_cons("acr-no-recv-stash", Chain);
                false -> case (StashMode =:= open) of
                    true -> al_cons("acr-open-stash", Chain);
                    false -> Chain
                end
            end,
            R = case al_truthy(ReactorP) of
                true -> R0;
                false -> al_cons("acr-no-reactor", R0)
            end,
            [
                al_nth(0, Td),
                al_nth(1, Td),
                al_nth(2, Td),
                al_nth(3, Td),
                al_nth(4, Td),
                al_nth(5, Td),
                al_nth(6, Td),
                case al_truthy(NodeP) of
                    true -> R;
                    false -> al_cons("acr-no-node", R)
                end
            ]
    end.

%% Detect any visited routine from the reactor manifest, including UDP, Unix, signals and probe hooks.
% local
xa_acr_reached_reactor_p(Sigs, Visited) ->
    case (is_list(Sigs) andalso Sigs =/= []) of
        true ->
            case xa_sb_has_p(al_car(al_car(Sigs)), Visited) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_acr_reached_reactor_p(al_cdr(Sigs), Visited)
            end;
        false -> nil
    end.

%% Stock node builtin labels may also be roots (e.g. address-taken aliases).
% local
xa_acr_stock_node_ref_p(Refs) ->
    case (is_list(Refs) andalso Refs =/= []) of
        true ->
            case (al_car(Refs) =:= "rt_b_node_listen") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(Refs) =:= "rt_b_node_connect") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_car(Refs) =:= "rt_clo_node_listen") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case (al_car(Refs) =:= "rt_clo_node_connect") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xa_acr_stock_node_ref_p(al_cdr(Refs))
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Return true iff refs contains string name nm.
xa_acr_refs_has_p(Nm, Refs) ->
    case (is_list(Refs) andalso Refs =/= []) of
        true ->
            case (al_car(Refs) =:= Nm) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_acr_refs_has_p(Nm, al_cdr(Refs))
            end;
        false -> nil
    end.

%% Remove stock rt_b_recv_stash_{put,take} from refs when a closed ACR executable links its own TC+122968 wrappers.
xa_acr_drop_stash_refs(Refs, Acc) ->
    case (Refs =:= nil orelse Refs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Refs),
            xa_acr_drop_stash_refs(
                al_cdr(Refs),
                case ((X =:= "rt_b_recv_stash_put") orelse (X =:= "rt_b_recv_stash_take")) of
                    true -> Acc;
                    false -> al_cons(X, Acc)
                end
            )
    end.

%% Add rt_acr_recv_stash_{put,take} to optional roots whenever user code references stock rt_b_recv_stash_{put,take}.
xa_acr_add_stash_opt_refs(URefs, OptRefs) ->
    R1 = case al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", URefs)) of
        true -> al_cons("rt_acr_recv_stash_put", OptRefs);
        false -> OptRefs
    end,
    case al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", URefs)) of
        true -> al_cons("rt_acr_recv_stash_take", R1);
        false -> R1
    end.

%% Recognize any node routine or remote registration endpoint, even without a node builtin root.
% local
xa_acr_reached_node_p(Names) ->
    case (is_list(Names) andalso Names =/= []) of
        true ->
            case xa_acr_p_starts_with_p(al_car(Names), "rt_acr_node_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_car(Names) =:= "rt_acr_rmon_add") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (al_car(Names) =:= "rt_acr_rwatch_attach") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    xa_acr_reached_node_p(al_cdr(Names))
                            end
                    end
            end;
        false -> nil
    end.

%% Probe the closed call graph without passive scheduler/actor hooks. Re-enable features reached by any
%% independent root, then rescan for their newly exposed dependencies. Each feature can only be added.
% local
xa_acr_feature_reach(Roots, Aliases, Bodies, Target, NodeP, ReactorP, StashMode) ->
    Td = xa_acr_feature_target(Target, NodeP, ReactorP, StashMode),
    Seen = xa_air_rt_raw_worklist(Roots, #{}, Aliases, Bodies, Td, #{}),
    Node1 = case NodeP of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_acr_reached_node_p(maps:keys(Seen))
    end,
    Reactor1 = case ReactorP of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            case Node1 of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    xa_acr_reached_reactor_p(xa_acr_reactor_expected_sigs(), Seen)
            end
    end,
    case ((Node1 =:= NodeP) andalso (Reactor1 =:= ReactorP)) of
        true -> al_cons(Seen, Td);
        false -> xa_acr_feature_reach(Roots, Aliases, Bodies, Target, Node1, Reactor1, StashMode)
    end.

%% Index reactor syscall stubs as graph leaves, so unused assembly does not escape AIR pruning.
% local
xa_acr_reactor_asm_leaves(Roots, M) ->
    case (Roots =:= nil orelse Roots =:= []) of
        true -> M;
        false ->
            Nm = al_car(al_car(Roots)),
            xa_acr_reactor_asm_leaves(al_cdr(Roots), xa_sb_put(Nm, Nm, M))
    end.

%% Add the optional reactor syscall labels to the assembly leaf map.
% local
xa_acr_optional_asm_leaves(M) ->
    xa_acr_reactor_asm_leaves(xa_acr_reactor_asm_roots(true), M).

%% Omit unreferenced syscall stub bodies. The x86-64 sigreturn failure label is local to its stub.
% local
xa_acr_prune_asm_leaves(Ir, LblOp, Leaves, Visited, Keep, Acc) ->
    case (Ir =:= nil orelse Ir =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ins = al_car(Ir),
            Label = case (al_car(Ins) =:= LblOp) of
                true -> al_nth(1, Ins);
                false -> nil
            end,
            Keep1 = case ((Label =:= nil orelse Label =:= []) orelse (Label =:= "rt_acr_signal_return_failed")) of
                true -> Keep;
                false -> case al_truthy(xa_sb_has_p(Label, Leaves)) of
                    true -> xa_sb_has_p(Label, Visited);
                    false -> true
                end
            end,
            xa_acr_prune_asm_leaves(
                al_cdr(Ir),
                LblOp,
                Leaves,
                Visited,
                Keep1,
                case al_truthy(Keep1) of
                    true -> al_cons(Ins, Acc);
                    false -> Acc
                end
            )
    end.

%% Closed ELF images retain only reachable optional syscall stubs.
xa_acr_shake_asm(Ir, LblOp, Shaken) ->
    xa_acr_prune_asm_leaves(Ir, LblOp, xa_acr_optional_asm_leaves(#{}), al_nth(2, Shaken), true, nil).

%% Pre-shake optional ACR routines and builtin closure records from lowered AIR, ASM and relocations.
%% Return (kept-rforms kept-data-norm visited optional-target); stock lowering keeps its original target.
xa_acr_shake_opt_bundle(OptRforms, DataNorm, AsmRefs, UserRefs, FnLblMap, Target) ->
    Ds = xa_acr_scan_data_bclos(DataNorm, #{}, nil),
    BcloM = al_car(Ds),
    ExtraRelocs = al_cdr(Ds),
    Maps = xa_air_rt_raw_build_maps_and_lbls(OptRforms, #{}, #{}, #{}, nil, #{}),
    BodyM = al_nth(0, Maps),
    AliasM0 = al_nth(1, Maps),
    AliasM1 = xa_acr_add_bclo_aliases(maps:keys(BcloM), BcloM, AliasM0, AliasM0),
    AliasM = xa_acr_optional_asm_leaves(xa_acr_add_fnlbl_aliases(maps:keys(FnLblMap), FnLblMap, AliasM0, AliasM1)),
    Wl0 = xa_rev_prepend(AsmRefs, xa_rev_prepend(ExtraRelocs, UserRefs)),
    NodeP = case (is_list(Target) andalso Target =/= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xa_acr_stock_node_ref_p(Wl0)
    end,
    StashMode = case (is_list(Target) andalso Target =/= []) of
        true -> open;
        false -> case (al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_put", Wl0)) orelse
            al_truthy(xa_acr_refs_has_p("rt_b_recv_stash_take", Wl0))) of
            true -> tracked;
            false -> none
        end
    end,
    Reach = xa_acr_feature_reach(Wl0, AliasM, BodyM, Target, NodeP, NodeP, StashMode),
    Visited = al_car(Reach),
    KeptRforms = xa_air_rt_raw_filter_forms(OptRforms, Visited, nil),
    KeptData = xa_acr_shake_data_norm(DataNorm, Visited, AliasM0, nil),
    [KeptRforms, KeptData, Visited, al_cdr(Reach)].

%% Handwritten x86-64 leaf stub rt_acr_probe_stub(a: i64 in rdi, b: i64 in rsi) -> (a * 3) + b + 7.
xa_acr_p0_stub_ir() ->
    lists:reverse(xa_asm(
    nil,
    label("rt_acr_probe_stub"),
    mov_rr(0, 7),
    add_rr(0, 7),
    add_rr(0, 7),
    add_rr(0, 6),
    add_ri(0, 7),
    ret()
)).

%% Private P0 static .data IR with scalar word, mutable state, data-to-data relocs, and data-to-code reloc.
xa_acr_p0_data_ir() ->
    lists:reverse(xa_asm(
    nil,
    align8(),
    label("acr_probe_magic"),
    quad_data(322420463),
    label("acr_probe_state"),
    quad_data(100),
    label("acr_probe_table"),
    quad_label("acr_probe_magic"),
    quad_label("acr_probe_state"),
    quad_label("rt_acr_probe_stub")
)).

%% Trusted bundled Alien-S v2 P0 fixture forms proving live lowering, AIR data, static relocs, and ASM dispatch.
xa_acr_p0_rt_forms() ->
    [
        [data, "acr_d_probe_bytes", "raw", [66, 69, 65, 77, 48]],
        [
            routine,
            "rt_acr_probe_helper",
            [[x, i64]],
            '->',
            [i64],
            [attrs, noguard],
            [
                'let*',
                [
                    [tbl, i64, ['sym-addr', "acr_probe_table"]],
                    [magic_p, i64, [load, i64, ['i64->ptr', tbl], 0]],
                    [state_p, i64, [load, i64, ['i64->ptr', tbl], 8]],
                    [stub_p, i64, [load, i64, ['i64->ptr', tbl], 16]],
                    [stub_sym, i64, ['sym-addr', "rt_acr_probe_stub"]],
                    [magic, i64, [load, i64, ['i64->ptr', magic_p], 0]],
                    [old_s, i64, [load, i64, ['i64->ptr', state_p], 0]],
                    [bp, i64, ['val->i64', [data, "acr_d_probe_bytes"]]],
                    [b0, i64, [zext, i64, [load, i8, ['i64->ptr', bp], 0]]],
                    [b4, i64, [zext, i64, [load, i8, ['i64->ptr', bp], 4]]]
                ],
                [
                    'if',
                    ['or', ['!=', magic, 322420463], ['!=', stub_p, stub_sym], ['!=', b0, 66], ['!=', b4, 48]],
                    [ret, -1]
                ],
                [store, i64, ['i64->ptr', state_p], 0, ['+', old_s, x]],
                [
                    'let',
                    [[stub_res, i64, [call, "rt_acr_probe_stub", x, old_s]]],
                    [ret, ['+', ['+', stub_res, old_s], x]]
                ]
            ]
        ],
        [
            routine,
            "rt_acr_probe_entry",
            [[arg, val]],
            '->',
            [val],
            [attrs, noguard, [entry, "rt_acr_probe_alias"]],
            [
                'let*',
                [[raw_x, i64, [sar, ['val->i64', arg], 3]], [res, i64, [call, "rt_acr_probe_helper", raw_x]]],
                [ret, ['i64->val', [shl, res, 3]]]
            ]
        ],
        [
            routine,
            "rt_acr_probe_read_state",
            nil,
            '->',
            [val],
            [attrs, noguard],
            [
                'let*',
                [[sp, i64, ['sym-addr', "acr_probe_state"]], [v, i64, [load, i64, ['i64->ptr', sp], 0]]],
                [ret, ['i64->val', [shl, v, 3]]]
            ]
        ]
    ].

%% Exact-signature allowlist matching xa-acr-p0-rt-forms.
xa_acr_p0_expected_sigs() ->
    [
        ["rt_acr_probe_helper", ["i64"], ["i64"]],
        ["rt_acr_probe_entry", ["val"], ["val"]],
        ["rt_acr_probe_read_state", nil, ["val"]]
    ].

%% Construct the checked P0 synthetic fixture manifest.
xa_acr_p0_manifest() ->
    xa_acr_mk_manifest(
        "xa_acr_p0_probe",
        xa_acr_p0_rt_forms(),
        xa_acr_p0_expected_sigs(),
        [["acr-probe-step", "rt_acr_probe_entry", 1], ["acr-probe-state", "rt_acr_probe_read_state", 0]],
        xa_acr_p0_stub_ir(),
        [["rt_acr_probe_stub", ["i64", "i64"], ["i64"]]],
        xa_acr_p0_data_ir(),
        ["acr_probe_magic", "acr_probe_state", "acr_probe_table"],
        ["acr_probe_magic", "acr_probe_state", "rt_acr_probe_stub"]
    ).

%% True iff f is exactly lib/acr_qos.aln's compile-time stamp `(def- qos-build-flag-p () -> bool nil)`;
%% a same-named definition with any other shape (another body, params, or return type) is left alone.
% local
xa_acr_rt_qos_flag_def_p(F) ->
    ((F =:= ['def-', 'qos-build-flag-p', nil, '->', bool, nil]) orelse
        (F =:= ['defun-local', 'qos-build-flag-p', nil, '->', bool, nil])).

%% True iff f is the module-flattened top-level form of lib/acr_qos.aln's compile-time stamp
%% (produced when Tier-1 macro caching or `--expand-macros` lowers `(module acr_qos ...)` ahead of codegen).
% local
xa_acr_rt_qos_flat_flag_def_p(F) ->
    ((F =:= ['defun-local', 'acr_qos/qos-build-flag-p', nil, '->', bool, nil]) orelse
        (F =:= ['def-', 'acr_qos/qos-build-flag-p', nil, '->', bool, nil])).

%% Replace the stamp definition inside one module body; returns (cons hit-count new-body).
% local
xa_acr_rt_qos_stamp_body(Body, Acc, Hits) ->
    case (Body =:= nil orelse Body =:= []) of
        true -> al_cons(Hits, lists:reverse(Acc));
        false -> case al_truthy(xa_acr_rt_qos_flag_def_p(al_car(Body))) of
            true -> xa_acr_rt_qos_stamp_body(
                al_cdr(Body),
                al_cons([al_car(al_car(Body)), 'qos-build-flag-p', nil, '->', bool, true], Acc),
                (Hits + 1)
            );
            false -> xa_acr_rt_qos_stamp_body(al_cdr(Body), al_cons(al_car(Body), Acc), Hits)
        end
    end.

%% True iff f is the `(module acr_qos ...)` form.
% local
xa_acr_rt_qos_module_p(F) ->
    ((is_list(F) andalso F =/= []) andalso
        (al_car(F) =:= module) andalso
        al_pairp(al_cdr(F)) andalso
        (al_nth(1, F) =:= acr_qos)).

%% Walk top-level forms, stamping the flag inside `(module acr_qos ...)` or its flattened top-level lowering;
%% returns (cons hit-count forms).
% local
xa_acr_rt_qos_stamp_loop(Forms, Acc, Hits) ->
    case (Forms =:= nil orelse Forms =:= []) of
        true -> al_cons(Hits, lists:reverse(Acc));
        false ->
            F = al_car(Forms),
            case al_truthy(xa_acr_rt_qos_module_p(F)) of
                true -> R = xa_acr_rt_qos_stamp_body(al_cdr(al_cdr(F)), nil, 0),
                xa_acr_rt_qos_stamp_loop(
                    al_cdr(Forms),
                    al_cons([module | al_cons(acr_qos, al_cdr(R))], Acc),
                    (Hits + al_car(R))
                );
                false -> case al_truthy(xa_acr_rt_qos_flat_flag_def_p(F)) of
                    true -> xa_acr_rt_qos_stamp_loop(
                        al_cdr(Forms),
                        al_cons([al_car(F), 'acr_qos/qos-build-flag-p', nil, '->', bool, true], Acc),
                        (Hits + 1)
                    );
                    false -> xa_acr_rt_qos_stamp_loop(al_cdr(Forms), al_cons(F, Acc), Hits)
                end
            end
    end.

%% Stamp `--acr-rt-qos` into user forms: lib/acr_qos.aln's `qos-build-flag-p` becomes t. Programs
%% that do not import acr_qos compile byte-identically to the stock ACR entry.
xa_acr_rt_qos_stamp_forms(Forms) ->
    al_cdr(xa_acr_rt_qos_stamp_loop(Forms, nil, 0)).

%% `--acr-rt-qos` variant of xa-acr-compile-elf-packed (x86-64, -O1, preemptive).
% !caps: (!jit !io !try)
xa_acr_compile_elf_rt_qos_packed(Forms) ->
    xa_acr_compile_elf_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% `--acr-rt-qos` variant of xa-acr-compile-elf-o2-packed (x86-64, -O2, preemptive).
% !caps: (!jit !io !try)
xa_acr_compile_elf_o2_rt_qos_packed(Forms) ->
    xa_acr_compile_elf_o2_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% `--acr-rt-qos` variant of xa-acr-compile-elf-coop-packed (x86-64, -O1, cooperative).
% !caps: (!jit !io !try)
xa_acr_compile_elf_coop_rt_qos_packed(Forms) ->
    xa_acr_compile_elf_coop_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% `--acr-rt-qos` variant of xa-acr-compile-a64-elf-packed (AArch64, -O1, preemptive).
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_rt_qos_packed(Forms) ->
    xa_acr_compile_a64_elf_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% `--acr-rt-qos` variant of xa-acr-compile-a64-elf-o2-packed (AArch64, -O2, preemptive).
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_o2_rt_qos_packed(Forms) ->
    xa_acr_compile_a64_elf_o2_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% `--acr-rt-qos` variant of xa-acr-compile-a64-elf-coop-packed (AArch64, -O1, cooperative).
% !caps: (!jit !io !try)
xa_acr_compile_a64_elf_coop_rt_qos_packed(Forms) ->
    xa_acr_compile_a64_elf_coop_packed(xa_acr_rt_qos_stamp_forms(Forms)).

%% Run xa-acr-verify-post-ra-cfg-norm with explicit TC-addressing mode r15-p and assert acr-cfg fails closed.
% local
% !caps: !try
xa_acr_st_expect_cfg_err_mode(Label, FnName, Ir, R15P) ->
    R = al_try(fun() -> xa_acr_verify_post_ra_cfg_norm(FnName, xa_norm_insts(Ir), nil, R15P) end),
    case ((al_at(R, 0) =:= err) andalso al_truthy(xa_acr_p_starts_with_p(al_at(R, 1), "acr-cfg:"))) of
        true -> true;
        false -> error(("acr-pass-selftest FAILED (expected acr-cfg reject for " ++ (Label ++ ("): " ++ format_sexp(R)))))
    end.

%% Run xa-acr-verify-post-ra-cfg on a mutant IR list and assert that acr-cfg fails closed.
% local
% !caps: !try
xa_acr_st_expect_cfg_err(Label, FnName, Ir) ->
    xa_acr_st_expect_cfg_err_jt(Label, FnName, Ir, nil).

%% Run xa-acr-verify-post-ra-cfg-opts with jump-table map jm on a mutant IR list and assert that acr-cfg fails closed.
% local
% !caps: !try
xa_acr_st_expect_cfg_err_jt(Label, FnName, Ir, Jm) ->
    R = al_try(fun() -> xa_acr_verify_post_ra_cfg_opts(FnName, Ir, Jm) end),
    case ((al_at(R, 0) =:= err) andalso al_truthy(xa_acr_p_starts_with_p(al_at(R, 1), "acr-cfg:"))) of
        true -> true;
        false -> error(("acr-pass-selftest FAILED (expected acr-cfg reject for " ++ (Label ++ ("): " ++ format_sexp(R)))))
    end.

%% Assert that condition cond-p holds, otherwise abort selftest with msg.
% local
xa_acr_st_assert(CondP, Msg) ->
    case al_truthy(CondP) of
        true -> true;
        false -> error(("acr-pass-selftest FAILED: " ++ Msg))
    end.

%% Verify inline 2-instruction x86-64 preemption fast-path acceptance (GS + tc-r15) and fail-closed mutation rejection.
% local
% !caps: !try
xa_acr_st_inline_poll_cases() ->
    GsB = xa_acr_inline_dec_bytes_gs(),
    R15B = xa_acr_inline_dec_bytes_r15(),
    BadOffB = bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122888), bytes_byte(1)]),
    BadImmB = bytes_concat([bytes_u32(746801253), bytes_byte(37), bytes_u32(122880), bytes_byte(0)]),
    LoopSrc = [
        [0, "xfn_ip_ok"],
        [9, "rt_acr_poll"],
        [0, ".Lhdr"],
        [9, "rt_acr_poll"],
        [12, 7, 8],
        [10, 7, 0],
        [5, "ne", ".Lhdr"],
        [21]
    ],
    GsIr = xa_acr_inline_poll_x64(LoopSrc, "ip_ok", nil),
    R15Ir = xa_acr_inline_poll_x64(LoopSrc, "ip_ok_r15", true),
    GsV = xa_acr_verify_post_ra_cfg_norm("ip_ok", GsIr, nil, nil),
    R15V = xa_acr_verify_post_ra_cfg_norm("ip_ok_r15", R15Ir, nil, true),
    xa_acr_st_assert((al_car(GsV) =:= true), "valid GS inline poll loop rejected"),
    xa_acr_st_assert((al_car(R15V) =:= true), "valid tc-r15 inline poll loop rejected"),
    xa_acr_st_expect_cfg_err_mode("inline-r15-loop-in-gs-mode", "ip_r15_gs", R15Ir, nil),
    xa_acr_st_expect_cfg_err_mode("inline-gs-loop-in-r15-mode", "ip_gs_r15", GsIr, true),
    xa_acr_st_expect_cfg_err_mode(
        "inline-r15-tail-in-gs-mode",
        "ip_r15_t_gs",
        [
            [0, "xfn_ip_rg"],
            [48, R15B],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ],
        nil
    ),
    xa_acr_st_expect_cfg_err_mode(
        "inline-gs-tail-in-r15-mode",
        "ip_gs_t_r15",
        [
            [0, "xfn_ip_gr"],
            [48, GsB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ],
        true
    ),
    xa_acr_st_expect_cfg_err(
        "inline-missing-dec",
        "ip_no_dec",
        [
            [0, "xfn_ip_nd"],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-wrong-off",
        "ip_bad_off",
        [
            [0, "xfn_ip_bo"],
            [48, BadOffB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-wrong-imm",
        "ip_bad_imm",
        [
            [0, "xfn_ip_bi"],
            [48, BadImmB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-wrong-cc",
        "ip_bad_cc",
        [
            [0, "xfn_ip_cc"],
            [48, GsB],
            [5, "l", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-wrong-callee",
        "ip_bad_callee",
        [
            [0, "xfn_ip_cal"],
            [48, GsB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_self"],
            [7, ".Lacr_pr_0"]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-missing-resume-jmp",
        "ip_no_jmp",
        [
            [0, "xfn_ip_nj"],
            [48, GsB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [21]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-wrong-resume-target",
        "ip_bad_res",
        [
            [0, "xfn_ip_br"],
            [48, GsB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_other"],
            [0, ".Lacr_other"],
            [21]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-dup-cold-lbl",
        "ip_dup_cold",
        [
            [0, "xfn_ip_dc"],
            [48, GsB],
            [5, "le", ".Lacr_p_0"],
            [0, ".Lacr_pr_0"],
            [7, "xfn_other"],
            [0, ".Lacr_p_0"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_0"],
            [0, ".Lacr_p_0"],
            [21]
        ]
    ),
    xa_acr_st_expect_cfg_err(
        "inline-loop-bad-cc",
        "ip_loop_cc",
        [
            [0, "xfn_ip_lc"],
            [9, "rt_acr_poll"],
            [0, ".Lhdr"],
            [48, GsB],
            [5, "l", ".Lacr_p_1"],
            [0, ".Lacr_pr_1"],
            [12, 7, 8],
            [5, "ne", ".Lhdr"],
            [21],
            [0, ".Lacr_p_1"],
            [9, "rt_acr_poll_slow"],
            [7, ".Lacr_pr_1"]
        ]
    ).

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

