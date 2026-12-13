% [Alien pure view (erlang) | 164 fns, 0 structs | 1 effectful]
-module(alien_mod).
-export([xa_obj_mk_bundle/15, xa_obj_b_arch/1, xa_obj_b_os/1, xa_obj_b_fmt/1, xa_obj_b_lib_p/1, xa_obj_b_lib_pfx/1, xa_obj_b_minos/1, xa_obj_b_sdk/1, xa_obj_b_text/1, xa_obj_b_data/1, xa_obj_b_bss/1, xa_obj_b_trelocs/1, xa_obj_b_drelocs/1, xa_obj_b_locals/1, xa_obj_b_globals/1, xa_obj_b_exts/1, xa_obj_mk_treloc/6, xa_obj_tr_off/1, xa_obj_tr_kind/1, xa_obj_tr_skind/1, xa_obj_tr_sname/1, xa_obj_tr_addend/1, xa_obj_tr_nextoff/1, xa_obj_mk_dreloc/4, xa_obj_dr_off/1, xa_obj_dr_skind/1, xa_obj_dr_sname/1, xa_obj_dr_addend/1, xa_obj_mk_sym/5, xa_obj_sym_name/1, xa_obj_sym_sec/1, xa_obj_sym_off/1, xa_obj_sym_size/1, xa_obj_sym_kind/1, xa_obj_sym_display_name/1, xa_obj_lbl_name/1, xa_obj_lbl_off/2, xa_obj_num_lbl_def/5, xa_obj_map_num_trelocs/6, xa_obj_map_num_drelocs/6, xa_obj_elf_push_u16/2, xa_obj_elf_push_u32/2, xa_obj_elf_push_u64/2, xa_obj_elf_push_zeros/2, xa_obj_elf_push_str_loop/4, xa_obj_elf_push_cstr/2, xa_obj_elf_close_blk/2, xa_obj_elf_join_done/1, xa_obj_elf_u64_str/1, xa_obj_elf_blist_str_loop/4, xa_obj_elf_vec_str_loop/6, xa_obj_elf_payload_str/1, xa_obj_elf_zeros_str/1, xa_obj_elf_push_bytes_list/2, xa_obj_elf_push_vec_loop/4, xa_obj_elf_payload_len/1, xa_obj_elf_push_payload/2, xa_obj_elf_align/2, xa_obj_elf_sec_shndx/1, xa_obj_elf_sec_size/4, xa_obj_elf_sym_type/1, xa_obj_elf_insert_sorted/3, xa_obj_elf_sort_unique_strs/2, xa_obj_elf_index_locals/5, xa_obj_elf_check_globals/5, xa_obj_sym_name_valid_p/1, xa_obj_elf_check_exts/2, xa_obj_elf_strtab_add/2, xa_obj_elf_strtab_add_blk/2, xa_obj_elf_strtab_finish/1, xa_obj_elf_blk_finish/1, xa_obj_elf_push_sym/7, xa_obj_elf_symblk_push/7, xa_obj_elf_emit_def_syms_blk/4, xa_obj_elf_emit_ext_syms_blk/5, xa_obj_elf_emit_def_syms/4, xa_obj_elf_emit_ext_syms/5, xa_obj_elf_push_rela/5, xa_obj_elf_relablk_push/5, xa_obj_elf_chk_pic_addend/2, xa_obj_elf_resolve_local/3, xa_obj_elf_resolve_ext/2, xa_obj_elf_decode_x64_treloc/4, xa_obj_elf_emit_x64_treloc/5, xa_obj_elf_decode_a64_treloc/4, xa_obj_elf_emit_a64_treloc/5, xa_obj_elf_emit_trelocs/6, xa_obj_elf_emit_trelocs_str/6, xa_obj_elf_emit_drelocs/6, xa_obj_elf_emit_drelocs_str/6, xa_obj_elf_push_ehdr/5, xa_obj_elf_push_shdr/11, xa_obj_elf_private_lbl_p/1, xa_obj_elf_filter_locals/3, xa_obj_elf_entry_func_p/1, xa_obj_elf_func_offs/2, xa_obj_elf_merge_ints/3, xa_obj_elf_merge_runs/2, xa_obj_elf_sort_runs/1, xa_obj_elf_sort_ints/1, xa_obj_elf_singletons/2, xa_obj_elf_next_map/3, xa_obj_elf_size_funcs_ex/4, xa_obj_elf_size_funcs/3, xa_obj_prune_bss_bundle/1, xa_obj_elf_emit/1, xa_obj_bytes_to_strs/2, xa_obj_write_file/2, xa_ffi_cstr_clone_one/7]).

%% Construct a unified relocatable object bundle consumed by ELF64 and Mach-O emitters.
xa_obj_mk_bundle(Arch, Os, ObjFmt, LibP, LibPfx, Minos, Sdk, TextBytes, DataBytes, BssSize, TextRelocs, DataRelocs, LocalDefs, GlobalDefs, ExtSyms) ->
    [
        Arch,
        Os,
        ObjFmt,
        LibP,
        LibPfx,
        Minos,
        Sdk,
        TextBytes,
        DataBytes,
        BssSize,
        TextRelocs,
        DataRelocs,
        LocalDefs,
        GlobalDefs,
        ExtSyms
    ].

%% Accessors for ObjBundle fields (arch..ext-syms).
xa_obj_b_arch(B) ->
    al_nth(0, B).

%% Return the OS name string ("linux", "darwin", "ios", "ios-sim") of an ObjBundle.
xa_obj_b_os(B) ->
    al_nth(1, B).

%% Return the object format string ("elf64" or "macho64") of an ObjBundle.
xa_obj_b_fmt(B) ->
    al_nth(2, B).

%% Return non-nil when the ObjBundle targets library mode (--lib).
xa_obj_b_lib_p(B) ->
    al_nth(3, B).

%% Return the --lib-prefix string for lifecycle symbol exports.
xa_obj_b_lib_pfx(B) ->
    al_nth(4, B).

%% Return the packed Apple minos version (major<<16 | minor<<8 | patch) or 0.
xa_obj_b_minos(B) ->
    al_nth(5, B).

%% Return the packed Apple sdk version (major<<16 | minor<<8 | patch) or 0.
xa_obj_b_sdk(B) ->
    al_nth(6, B).

%% Return the raw .text byte list/vector of an ObjBundle.
xa_obj_b_text(B) ->
    al_nth(7, B).

%% Return the raw .data byte list/vector of an ObjBundle.
xa_obj_b_data(B) ->
    al_nth(8, B).

%% Return the .bss byte size of an ObjBundle.
xa_obj_b_bss(B) ->
    al_nth(9, B).

%% Return the list of text-section relocation descriptors.
xa_obj_b_trelocs(B) ->
    al_nth(10, B).

%% Return the list of data-section 64-bit pointer relocation descriptors.
xa_obj_b_drelocs(B) ->
    al_nth(11, B).

%% Return the list of local symbol definitions (required for every internal reloc target).
xa_obj_b_locals(B) ->
    al_nth(12, B).

%% Return the list of global exported symbol definitions (unprefixed logical C names).
xa_obj_b_globals(B) ->
    al_nth(13, B).

%% Return the deduplicated list of external undefined C symbol names (unprefixed).
xa_obj_b_exts(B) ->
    al_nth(14, B).

%% Construct one .text relocation record: (off kind sym-kind sym-name addend next-off).
xa_obj_mk_treloc(Off, Kind, SymKind, SymName, Addend, NextOff) ->
    [Off, Kind, SymKind, SymName, Addend, NextOff].

%% Return the byte offset inside .text of a text relocation record.
xa_obj_tr_off(R) ->
    al_car(R).

%% Return the relocation kind symbol (x64-plt32, x64-pc32, a64-call26, a64-adrp, etc.).
xa_obj_tr_kind(R) ->
    al_car(al_cdr(R)).

%% Return the target section/binding symbol (ext, text, data, bss).
xa_obj_tr_skind(R) ->
    al_car(al_cdr(al_cdr(R))).

%% Return the logical target symbol name string.
xa_obj_tr_sname(R) ->
    al_car(al_cdr(al_cdr(al_cdr(R)))).

%% Return the signed byte addend of a text relocation record.
xa_obj_tr_addend(R) ->
    al_car(al_cdr(al_cdr(al_cdr(al_cdr(R))))).

%% Return the byte offset of the instruction immediately following this relocation.
xa_obj_tr_nextoff(R) ->
    al_car(al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(R)))))).

%% Construct one .data 64-bit pointer relocation record: (off sym-kind sym-name addend).
xa_obj_mk_dreloc(Off, SymKind, SymName, Addend) ->
    [Off, SymKind, SymName, Addend].

%% Return the byte offset inside .data of a data relocation record.
xa_obj_dr_off(R) ->
    al_car(R).

%% Return the target section/binding symbol (ext, text, data, bss).
xa_obj_dr_skind(R) ->
    al_car(al_cdr(R)).

%% Return the logical target symbol name string.
xa_obj_dr_sname(R) ->
    al_car(al_cdr(al_cdr(R))).

%% Return the signed byte addend of a data relocation record.
xa_obj_dr_addend(R) ->
    al_car(al_cdr(al_cdr(al_cdr(R)))).

%% Construct one symbol definition record: (name sec off size kind).
xa_obj_mk_sym(Name, Sec, Off, Size, Kind) ->
    [Name, Sec, Off, Size, Kind].

%% Return the symbol name string of a symbol definition record.
xa_obj_sym_name(S) ->
    al_car(S).

%% Return the section symbol (text, data, bss) of a symbol definition record.
xa_obj_sym_sec(S) ->
    al_car(al_cdr(S)).

%% Return the section-relative byte offset of a symbol definition record.
xa_obj_sym_off(S) ->
    al_car(al_cdr(al_cdr(S))).

%% Return the byte size of a symbol definition record.
xa_obj_sym_size(S) ->
    al_car(al_cdr(al_cdr(al_cdr(S)))).

%% Return the symbol kind (func or obj) of a symbol definition record.
xa_obj_sym_kind(S) ->
    al_car(al_cdr(al_cdr(al_cdr(al_cdr(S))))).

%% Return the optional human-readable display name of a symbol definition record, falling back to its internal name.
xa_obj_sym_display_name(S) ->
    T5 = al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(S))))),
    case (is_list(T5) andalso T5 =/= []) of
        true -> al_car(T5);
        false -> al_car(S)
    end.

%% Map a relocation target label to its object-file symbol name: numeric AIR block labels (catch-return handlers,
%% jump-table arms) become local `.Lxa_blk_<n>` symbols, string labels keep their name.
xa_obj_lbl_name(Lbl) ->
    case is_list(Lbl) of
        true -> Lbl;
        false -> (".Lxa_blk_" ++ al_str(Lbl))
    end.

%% Return the section offset recorded for lbl in a label map whose values are offsets or (offset . extra) pairs.
xa_obj_lbl_off(M, Lbl) ->
    Info = maps:get(Lbl, M, nil),
    case (is_list(Info) andalso Info =/= []) of
        true -> al_car(Info);
        false -> Info
    end.

%% Add one local def for numeric block label nm (text if text-m holds it, else data) unless seen already.
xa_obj_num_lbl_def(Nm, TextM, DataM, Seen, Defs) ->
    case maps:is_key(Nm, Seen) of
        true -> Defs;
        false -> case maps:is_key(Nm, TextM) of
            true -> al_cons(xa_obj_mk_sym(xa_obj_lbl_name(Nm), text, xa_obj_lbl_off(TextM, Nm), 0, func), Defs);
            false -> case maps:is_key(Nm, DataM) of
                true -> al_cons(xa_obj_mk_sym(xa_obj_lbl_name(Nm), data, xa_obj_lbl_off(DataM, Nm), 0, obj), Defs);
                false -> error(("xa-obj: relocation against undefined block label " ++ al_str(Nm)))
            end
        end
    end.

%% Rename numeric block-label targets of text relocations to `.Lxa_blk_<n>`, collecting one local def per label.
%% Returns (renamed-relocs new-defs seen).
xa_obj_map_num_trelocs(Rels, TextM, DataM, Seen, Defs, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> [lists:reverse(Acc), Defs, Seen];
        false ->
            R = al_car(Rels),
            Nm = xa_obj_tr_sname(R),
            case is_list(Nm) of
                true -> xa_obj_map_num_trelocs(al_cdr(Rels), TextM, DataM, Seen, Defs, al_cons(R, Acc));
                false ->
                    xa_obj_map_num_trelocs(
                        al_cdr(Rels),
                        TextM,
                        DataM,
                        al_put(Seen, Nm, true),
                        xa_obj_num_lbl_def(Nm, TextM, DataM, Seen, Defs),
                        al_cons(xa_obj_mk_treloc(
                            xa_obj_tr_off(R),
                            xa_obj_tr_kind(R),
                            xa_obj_tr_skind(R),
                            xa_obj_lbl_name(Nm),
                            xa_obj_tr_addend(R),
                            xa_obj_tr_nextoff(R)
                        ), Acc)
                    )
            end
    end.

%% Data-relocation twin of xa-obj-map-num-trelocs. Returns (renamed-relocs new-defs seen).
xa_obj_map_num_drelocs(Rels, TextM, DataM, Seen, Defs, Acc) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> [lists:reverse(Acc), Defs, Seen];
        false ->
            R = al_car(Rels),
            Nm = xa_obj_dr_sname(R),
            case is_list(Nm) of
                true -> xa_obj_map_num_drelocs(al_cdr(Rels), TextM, DataM, Seen, Defs, al_cons(R, Acc));
                false ->
                    xa_obj_map_num_drelocs(
                        al_cdr(Rels),
                        TextM,
                        DataM,
                        al_put(Seen, Nm, true),
                        xa_obj_num_lbl_def(Nm, TextM, DataM, Seen, Defs),
                        al_cons(xa_obj_mk_dreloc(xa_obj_dr_off(R), xa_obj_dr_skind(R), xa_obj_lbl_name(Nm), xa_obj_dr_addend(R)), Acc)
                    )
            end
    end.

%% Emit little-endian unsigned 16-bit integer bytes onto reversed byte accumulator.
xa_obj_elf_push_u16(V, Acc) ->
    [((V bsr 8) band 255) | al_cons((V band 255), Acc)].

%% Emit little-endian unsigned 32-bit integer bytes onto reversed byte accumulator.
xa_obj_elf_push_u32(V, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons((V band 255), _Th1),
    _Th3 = al_cons(((V bsr 8) band 255), _Th2),
    _Th4 = al_cons(((V bsr 16) band 255), _Th3),
    al_cons(((V bsr 24) band 255), _Th4).

%% Emit little-endian 64-bit integer (signed or unsigned, including negative addends) onto reversed byte accumulator.
xa_obj_elf_push_u64(V, Acc) ->
    case ((V >= 0) andalso (V =< 1152921504606846975)) of
        true ->
            Lo = (V band 4294967295),
            Hi = (V bsr 32),
            xa_obj_elf_push_u32(Hi, xa_obj_elf_push_u32(Lo, Acc));
        false ->
            U = case (V < 0) of
                true -> (V + 18446744073709551616);
                false -> V
            end,
            Lo_1 = al_mod(U, 4294967296),
            Hi_1 = al_mod(al_div((U - Lo_1), 4294967296), 4294967296),
            xa_obj_elf_push_u32(Hi_1, xa_obj_elf_push_u32(Lo_1, Acc))
    end.

%% Emit n zero bytes onto reversed byte accumulator.
xa_obj_elf_push_zeros(N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false -> xa_obj_elf_push_zeros(al_wrap((N - 1)), al_cons(0, Acc))
    end.

%% Push ASCII/raw bytes of string s onto reversed byte accumulator, optionally followed by a NUL terminator.
xa_obj_elf_push_str_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_obj_elf_push_str_loop(S, al_wrap((I + 1)), N, al_cons(al_at(S, I), Acc))
    end.

%% Push string bytes with a trailing NUL byte onto reversed byte accumulator.
xa_obj_elf_push_cstr(S, Acc) ->
    al_cons(0, xa_obj_elf_push_str_loop(S, 0, al_len(S), Acc)).

%% Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
xa_obj_elf_close_blk(Blk, Done) ->
    case (Blk =:= nil orelse Blk =:= []) of
        true -> Done;
        false -> al_cons(bytes_concat(lists:reverse(Blk)), Done)
    end.

%% Join a reversed list of finished chunk strings into one flat string ("" when empty).
xa_obj_elf_join_done(Done) ->
    case (Done =:= nil orelse Done =:= []) of
        true -> "";
        false -> bytes_concat(lists:reverse(Done))
    end.

%% Encode a 64-bit signed or unsigned integer as an 8-byte little-endian string.
xa_obj_elf_u64_str(V) ->
    case ((V >= -1152921504606846976) andalso (V =< 1152921504606846975)) of
        true -> bytes_u64(V);
        false ->
            R = al_mod(V, 18446744073709551616),
            bytes_u64(
                case (R < 0) of
                    true -> (R + 18446744073709551616);
                    false -> R
                end
            )
    end.

%% Stream a byte-integer list into a flat string in bounded 4 KiB blocks (avoids per-byte cons OOM on large objects).
xa_obj_elf_blist_str_loop(Bs, Blk, Nblk, Done) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_obj_elf_join_done(xa_obj_elf_close_blk(Blk, Done));
        false -> case (Nblk >= 1024) of
            true -> xa_obj_elf_blist_str_loop(Bs, nil, 0, xa_obj_elf_close_blk(Blk, Done));
            false -> case ((not al_null(al_cdr(Bs))) andalso
                (not al_null(al_cdr(al_cdr(Bs)))) andalso
                (not al_null(al_cdr(al_cdr(al_cdr(Bs)))))) of
                true -> W = ((al_car(Bs) band 255) bor (al_wrap(((al_car(al_cdr(Bs)) band 255) bsl 8)) bor (al_wrap(((al_car(al_cdr(al_cdr(Bs))) band 255) bsl 16)) bor al_wrap(((al_car(al_cdr(al_cdr(al_cdr(Bs)))) band 255) bsl 24))))),
                xa_obj_elf_blist_str_loop(
                    al_cdr(al_cdr(al_cdr(al_cdr(Bs)))),
                    al_cons(bytes_u32(W), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                );
                false -> xa_obj_elf_blist_str_loop(
                    al_cdr(Bs),
                    al_cons(bytes_byte((al_car(Bs) band 255)), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                )
            end
        end
    end.

%% Stream a byte-integer vector directly into a flat string in bounded 4 KiB blocks without building a byte list.
xa_obj_elf_vec_str_loop(V, I, N, Blk, Nblk, Done) ->
    case (I >= N) of
        true -> xa_obj_elf_join_done(xa_obj_elf_close_blk(Blk, Done));
        false -> case (Nblk >= 1024) of
            true -> xa_obj_elf_vec_str_loop(V, I, N, nil, 0, xa_obj_elf_close_blk(Blk, Done));
            false -> case (al_wrap((I + 4)) =< N) of
                true -> W = ((al_at(V, I) band 255) bor (al_wrap(((al_at(V, al_wrap((I + 1))) band 255) bsl 8)) bor (al_wrap(((al_at(V, al_wrap((I + 2))) band 255) bsl 16)) bor al_wrap(((al_at(V, al_wrap((I + 3))) band 255) bsl 24))))),
                xa_obj_elf_vec_str_loop(
                    V,
                    al_wrap((I + 4)),
                    N,
                    al_cons(bytes_u32(W), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                );
                false -> xa_obj_elf_vec_str_loop(
                    V,
                    al_wrap((I + 1)),
                    N,
                    al_cons(bytes_byte((al_at(V, I) band 255)), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                )
            end
        end
    end.

%% Normalize a section payload (nil, binary string, byte list, or byte vec) into one flat byte string.
xa_obj_elf_payload_str(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> "";
        false -> case is_list(P) of
            true -> P;
            false -> case (is_list(P) andalso P =/= []) of
                true -> xa_obj_elf_blist_str_loop(P, nil, 0, nil);
                false -> case (is_tuple(P) andalso element(1, P) =:= al_vec) of
                    true -> xa_obj_elf_vec_str_loop(P, 0, al_len(P), nil, 0, nil);
                    false -> error("xa-obj-elf-emit: section payload must be byte list, string, or vec")
                end
            end
        end
    end.

%% Repeat a 16-byte zero block `k` times onto reversed chunk list `acc` and join with a trailing `rem`-byte slice.
% local
xa_obj_elf_zeros_rep(Z16, K, Rem, Acc) ->
    case (K =< 0) of
        true ->
            bytes_concat(
                case (Rem > 0) of
                    true -> al_cons(al_sub(Z16, 0, Rem), Acc);
                    false -> Acc
                end
            );
        false -> xa_obj_elf_zeros_rep(Z16, al_wrap((K - 1)), Rem, al_cons(Z16, Acc))
    end.

%% Return a flat string of n zero bytes (used for small ELF section alignment pads).
xa_obj_elf_zeros_str(N) ->
    case (N =< 0) of
        true -> "";
        false ->
            Z16 = bytes_concat([bytes_u64(0), bytes_u64(0)]),
            case (N =< 16) of
                true -> al_sub(Z16, 0, N);
                false -> xa_obj_elf_zeros_rep(Z16, (N bsr 4), (N band 15), nil)
            end
    end.

%% Push a byte list in forward order onto reversed byte accumulator (retained for COFF/small-buffer callers).
xa_obj_elf_push_bytes_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_elf_push_bytes_list(al_cdr(Xs), al_cons((al_car(Xs) band 255), Acc))
    end.

%% Normalize raw section payload (list of byte ints, binary string, or vec) into a reversed byte accumulator.
xa_obj_elf_push_vec_loop(V, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_obj_elf_push_vec_loop(V, al_wrap((I + 1)), N, al_cons((al_at(V, I) band 255), Acc))
    end.

%% Return the byte length of a section payload (list, string, or vec).
xa_obj_elf_payload_len(P) ->
    case (P =:= nil orelse P =:= []) of
        true -> 0;
        false -> case (is_list(P) andalso P =/= []) of
            true -> xa_list_len(P);
            false -> case is_list(P) of
                true -> al_len(P);
                false -> case (is_tuple(P) andalso element(1, P) =:= al_vec) of
                    true -> al_len(P);
                    false -> error("xa-obj-elf-emit: section payload must be byte list, string, or vec")
                end
            end
        end
    end.

%% Append a section payload (list, string, or vec) onto reversed byte accumulator.
xa_obj_elf_push_payload(P, Acc) ->
    case (P =:= nil orelse P =:= []) of
        true -> Acc;
        false -> case (is_list(P) andalso P =/= []) of
            true -> xa_obj_elf_push_bytes_list(P, Acc);
            false -> case is_list(P) of
                true -> xa_obj_elf_push_str_loop(P, 0, al_len(P), Acc);
                false -> case (is_tuple(P) andalso element(1, P) =:= al_vec) of
                    true -> xa_obj_elf_push_vec_loop(P, 0, al_len(P), Acc);
                    false -> error("xa-obj-elf-emit: unsupported section payload")
                end
            end
        end
    end.

%% Round n up to a multiple of align (power of two).
xa_obj_elf_align(N, Align) ->
    Mask = al_wrap((Align - 1)),
    (al_wrap((N + Mask)) band al_wrap((0 - Align))).

%% Map logical section symbol (text, data, bss) to its ELF64 section header index (1, 2, 3).
xa_obj_elf_sec_shndx(Sec) ->
    case ((Sec =:= text) orelse (Sec =:= "text")) of
        true -> 1;
        false -> case ((Sec =:= data) orelse (Sec =:= "data")) of
            true -> 2;
            false -> case ((Sec =:= bss) orelse (Sec =:= "bss")) of
                true -> 3;
                false -> error(("xa-obj-elf-emit: invalid section " ++ al_str(Sec)))
            end
        end
    end.

%% Return byte size of section sec from (text-sz data-sz bss-sz).
xa_obj_elf_sec_size(Sec, TextSz, DataSz, BssSz) ->
    case ((Sec =:= text) orelse (Sec =:= "text")) of
        true -> TextSz;
        false -> case ((Sec =:= data) orelse (Sec =:= "data")) of
            true -> DataSz;
            false -> case ((Sec =:= bss) orelse (Sec =:= "bss")) of
                true -> BssSz;
                false -> error(("xa-obj-elf-emit: invalid section " ++ al_str(Sec)))
            end
        end
    end.

%% Map symbol kind (func, obj, notype) to ELF64 STT_* constant.
xa_obj_elf_sym_type(Kind) ->
    case ((Kind =:= func) orelse (Kind =:= "func")) of
        true -> 2;
        false -> case ((Kind =:= obj) orelse (Kind =:= "obj")) of
            true -> 1;
            false -> 0
        end
    end.

%% Merge two ascending string lists using xa-str-cmp, dropping duplicates.
% local
xa_obj_elf_merge_strs(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> C = xa_str_cmp(al_car(A), al_car(B)),
            case (C < 0) of
                true -> xa_obj_elf_merge_strs(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> case (C > 0) of
                    true -> xa_obj_elf_merge_strs(A, al_cdr(B), al_cons(al_car(B), Acc));
                    false -> xa_obj_elf_merge_strs(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc))
                end
            end
        end
    end.

%% One pairwise merge pass over a list of ascending string runs.
% local
xa_obj_elf_merge_str_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_obj_elf_merge_str_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_obj_elf_merge_strs(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Bottom-up O(N log N) merge sort of a string run list down to one ascending duplicate-free run.
% local
xa_obj_elf_sort_str_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_obj_elf_sort_str_runs(xa_obj_elf_merge_str_runs(Runs, nil))
        end
    end.

%% Insert string into sorted unique list using xa-str-cmp.
xa_obj_elf_insert_sorted(S, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xa_rev_prepend(Acc, [S]);
        false -> case (S =:= al_car(Xs)) of
            true -> xa_rev_prepend(Acc, Xs);
            false -> case (xa_str_cmp(S, al_car(Xs)) < 0) of
                true -> xa_rev_prepend(Acc, al_cons(S, Xs));
                false -> xa_obj_elf_insert_sorted(S, al_cdr(Xs), al_cons(al_car(Xs), Acc))
            end
        end
    end.

%% Deduplicate and sort external symbol name strings deterministically in O(N log N) time.
xa_obj_elf_sort_unique_strs(Xs, Acc) ->
    S = xa_obj_elf_sort_str_runs(xa_obj_elf_singletons(Xs, nil)),
    case (Acc =:= nil orelse Acc =:= []) of
        true -> S;
        false -> xa_obj_elf_merge_strs(S, Acc, nil)
    end.

%% Build a lookup map of local-defs (name -> sym-rec) and validate section bounds.
xa_obj_elf_index_locals(Defs, TextSz, DataSz, BssSz, M) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> M;
        false ->
            D = al_car(Defs),
            Nm = xa_obj_sym_name(D),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            Sz = xa_obj_sym_size(D),
            Lim = xa_obj_elf_sec_size(Sec, TextSz, DataSz, BssSz),
            case ((Off < 0) orelse (Off > Lim) orelse (Sz < 0) orelse ((Off + Sz) > Lim)) of
                true -> error(("xa-obj-elf-emit: local symbol out of section bounds: " ++ Nm));
                false -> xa_obj_elf_index_locals(al_cdr(Defs), TextSz, DataSz, BssSz, al_put(M, Nm, D))
            end
    end.

%% Validate global-defs for duplicates and section bounds, returning a set map of global names.
xa_obj_elf_check_globals(Defs, TextSz, DataSz, BssSz, Seen) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Seen;
        false ->
            D = al_car(Defs),
            Nm = xa_obj_sym_name(D),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            Sz = xa_obj_sym_size(D),
            Lim = xa_obj_elf_sec_size(Sec, TextSz, DataSz, BssSz),
            case maps:is_key(Nm, Seen) of
                true -> error(("xa-obj-elf-emit: duplicate global symbol: " ++ Nm));
                false -> case ((Off < 0) orelse (Off > Lim) orelse (Sz < 0) orelse ((Off + Sz) > Lim)) of
                    true -> error(("xa-obj-elf-emit: global symbol out of section bounds: " ++ Nm));
                    false -> xa_obj_elf_check_globals(al_cdr(Defs), TextSz, DataSz, BssSz, al_put(Seen, Nm, true))
                end
            end
    end.

%% Scan bytes [i..n) of string `s` to verify no embedded NUL byte appears in an object symbol name.
% local
xa_obj_sym_no_nul_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (al_at(S, I) =:= 0) of
            true -> nil;
            false -> xa_obj_sym_no_nul_loop(S, al_wrap((I + 1)), N)
        end
    end.

%% Return true when `nm` is a non-empty string free of embedded NUL bytes (valid for ELF/COFF/Mach-O string tables).
xa_obj_sym_name_valid_p(Nm) ->
    case is_list(Nm) of
        true ->
            case (al_len(Nm) > 0) of true -> xa_obj_sym_no_nul_loop(Nm, 0, al_len(Nm)); false -> nil end;
        false -> nil
    end.

%% Verify no external symbol collides with a defined global symbol or carries an invalid name.
xa_obj_elf_check_exts(Exts, Gseen) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> true;
        false -> case al_null(xa_obj_sym_name_valid_p(al_car(Exts))) of
            true -> error("xa-obj-elf-emit: external symbol name must be non-empty and contain no NUL bytes");
            false -> case maps:is_key(al_car(Exts), Gseen) of
                true -> error(("xa-obj-elf-emit: external symbol collides with global definition: " ++ al_car(Exts)));
                false -> xa_obj_elf_check_exts(al_cdr(Exts), Gseen)
            end
        end
    end.

%% Intern a symbol name into the .strtab builder state (off-map . (next-off . rev-bytes)).
xa_obj_elf_strtab_add(S, St) ->
    Om = al_car(St),
    Hit = maps:get(S, Om, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Rest = al_cdr(St),
            Off = al_car(Rest),
            Rbytes = al_cdr(Rest),
            Nbytes = xa_obj_elf_push_cstr(S, Rbytes),
            Noff = al_wrap((Off + al_wrap((al_len(S) + 1)))),
            [Off | [al_put(Om, S, Off) | al_cons(Noff, Nbytes)]]
    end.

%% Intern a symbol name into the chunked .strtab state (off-map next-off blk nblk done).
xa_obj_elf_strtab_add_blk(S, St) ->
    Om = al_nth(0, St),
    Hit = maps:get(S, Om, nil),
    case (not (Hit =:= nil orelse Hit =:= [])) of
        true -> al_cons(Hit, St);
        false ->
            Off = al_nth(1, St),
            Blk0 = al_nth(2, St),
            N0 = al_nth(3, St),
            Done0 = al_nth(4, St),
            Flush = (N0 >= 1024),
            Blk = case al_truthy(Flush) of
                true -> nil;
                false -> Blk0
            end,
            N = case al_truthy(Flush) of
                true -> 0;
                false -> N0
            end,
            Done = case al_truthy(Flush) of
                true -> xa_obj_elf_close_blk(Blk0, Done0);
                false -> Done0
            end,
            Blk1 = [bytes_byte(0) | al_cons(S, Blk)],
            Noff = al_wrap((Off + al_wrap((al_len(S) + 1)))),
            [Off | [al_put(Om, S, Off), Noff, Blk1, al_wrap((N + 2)), Done]]
    end.

%% Finalize a chunked .strtab builder state into one flat byte string.
xa_obj_elf_strtab_finish(St) ->
    xa_obj_elf_join_done(xa_obj_elf_close_blk(al_nth(2, St), al_nth(4, St))).

%% Finalize a bounded-block chunk writer state (blk nblk done) into one flat byte string.
xa_obj_elf_blk_finish(St) ->
    xa_obj_elf_join_done(xa_obj_elf_close_blk(al_nth(0, St), al_nth(2, St))).

%% Encode one 24-byte Elf64_Sym entry onto reversed byte accumulator.
xa_obj_elf_push_sym(StName, StInfo, StOther, StShndx, StValue, StSize, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_elf_push_u32(StName, _Th1),
    _Th3 = al_cons((StInfo band 255), _Th2),
    _Th4 = al_cons((StOther band 255), _Th3),
    _Th5 = xa_obj_elf_push_u16(StShndx, _Th4),
    _Th6 = xa_obj_elf_push_u64(StValue, _Th5),
    xa_obj_elf_push_u64(StSize, _Th6).

%% Append one 24-byte Elf64_Sym entry onto a bounded-block chunk writer state (blk nblk done).
xa_obj_elf_symblk_push(StName, StInfo, StOther, StShndx, StValue, StSize, SymSt) ->
    Blk0 = al_nth(0, SymSt),
    N0 = al_nth(1, SymSt),
    Done0 = al_nth(2, SymSt),
    Flush = (N0 >= 512),
    Blk = case al_truthy(Flush) of
        true -> nil;
        false -> Blk0
    end,
    N = case al_truthy(Flush) of
        true -> 0;
        false -> N0
    end,
    Done = case al_truthy(Flush) of
        true -> xa_obj_elf_close_blk(Blk0, Done0);
        false -> Done0
    end,
    W1 = ((StInfo band 255) bor (al_wrap(((StOther band 255) bsl 8)) bor al_wrap(((StShndx band 65535) bsl 16)))),
    Blk1 = [xa_obj_elf_u64_str(StSize) | [xa_obj_elf_u64_str(StValue) | [bytes_u32(W1) | al_cons(bytes_u32((StName band 4294967295)), Blk)]]],
    [Blk1, al_wrap((N + 1)), Done].

%% Append local or global defined symbols to chunked .symtab and .strtab, returning (sym-st . str-st).
xa_obj_elf_emit_def_syms_blk(Defs, Bind, SymSt, StrSt) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(SymSt, StrSt);
        false ->
            D = al_car(Defs),
            Nm = case (Bind =:= 0) of
                true -> xa_obj_sym_display_name(D);
                false -> xa_obj_sym_name(D)
            end,
            Shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(D)),
            Off = xa_obj_sym_off(D),
            Sz = xa_obj_sym_size(D),
            Stt = xa_obj_elf_sym_type(xa_obj_sym_kind(D)),
            Info = (al_wrap((Bind bsl 4)) bor Stt),
            Sr = xa_obj_elf_strtab_add_blk(Nm, StrSt),
            Nsym = xa_obj_elf_symblk_push(al_car(Sr), Info, 0, Shndx, Off, Sz, SymSt),
            xa_obj_elf_emit_def_syms_blk(al_cdr(Defs), Bind, Nsym, al_cdr(Sr))
    end.

%% Append undefined external symbols to chunked .symtab and .strtab, recording name -> symtab index.
xa_obj_elf_emit_ext_syms_blk(Exts, Idx, ExtIdxM, SymSt, StrSt) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> [ExtIdxM, SymSt, StrSt];
        false ->
            Nm = al_car(Exts),
            Sr = xa_obj_elf_strtab_add_blk(Nm, StrSt),
            Nsym = xa_obj_elf_symblk_push(al_car(Sr), 16, 0, 0, 0, 0, SymSt),
            xa_obj_elf_emit_ext_syms_blk(
                al_cdr(Exts),
                al_wrap((Idx + 1)),
                al_put(ExtIdxM, Nm, Idx),
                Nsym,
                al_cdr(Sr)
            )
    end.

%% Append local or global defined symbols to .symtab and .strtab, returning (rev-sym-bytes . strtab-st).
xa_obj_elf_emit_def_syms(Defs, Bind, SymAcc, StrSt) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(SymAcc, StrSt);
        false ->
            D = al_car(Defs),
            Nm = case (Bind =:= 0) of
                true -> xa_obj_sym_display_name(D);
                false -> xa_obj_sym_name(D)
            end,
            Shndx = xa_obj_elf_sec_shndx(xa_obj_sym_sec(D)),
            Off = xa_obj_sym_off(D),
            Sz = xa_obj_sym_size(D),
            Stt = xa_obj_elf_sym_type(xa_obj_sym_kind(D)),
            Info = (al_wrap((Bind bsl 4)) bor Stt),
            Sr = xa_obj_elf_strtab_add(Nm, StrSt),
            Nsym = xa_obj_elf_push_sym(al_car(Sr), Info, 0, Shndx, Off, Sz, SymAcc),
            xa_obj_elf_emit_def_syms(al_cdr(Defs), Bind, Nsym, al_cdr(Sr))
    end.

%% Append undefined external symbols to .symtab and .strtab, recording name -> symtab index.
xa_obj_elf_emit_ext_syms(Exts, Idx, ExtIdxM, SymAcc, StrSt) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> [ExtIdxM, SymAcc, StrSt];
        false ->
            Nm = al_car(Exts),
            Sr = xa_obj_elf_strtab_add(Nm, StrSt),
            Nsym = xa_obj_elf_push_sym(al_car(Sr), 16, 0, 0, 0, 0, SymAcc),
            xa_obj_elf_emit_ext_syms(
                al_cdr(Exts),
                al_wrap((Idx + 1)),
                al_put(ExtIdxM, Nm, Idx),
                Nsym,
                al_cdr(Sr)
            )
    end.

%% Encode one 24-byte Elf64_Rela entry onto reversed byte accumulator.
xa_obj_elf_push_rela(ROff, SymIdx, RType, RAddend, Acc) ->
    RInfo = ((SymIdx * 4294967296) + RType),
    _Th1 = Acc,
    _Th2 = xa_obj_elf_push_u64(ROff, _Th1),
    _Th3 = xa_obj_elf_push_u64(RInfo, _Th2),
    xa_obj_elf_push_u64(RAddend, _Th3).

%% Append one 24-byte Elf64_Rela entry onto a bounded-block chunk writer state (blk nblk done).
xa_obj_elf_relablk_push(ROff, SymIdx, RType, RAddend, RelaSt) ->
    Blk0 = al_nth(0, RelaSt),
    N0 = al_nth(1, RelaSt),
    Done0 = al_nth(2, RelaSt),
    Flush = (N0 >= 512),
    Blk = case al_truthy(Flush) of
        true -> nil;
        false -> Blk0
    end,
    N = case al_truthy(Flush) of
        true -> 0;
        false -> N0
    end,
    Done = case al_truthy(Flush) of
        true -> xa_obj_elf_close_blk(Blk0, Done0);
        false -> Done0
    end,
    Blk1 = [xa_obj_elf_u64_str(RAddend) | [bytes_u32((SymIdx band 4294967295)) | [bytes_u32((RType band 4294967295)) | al_cons(xa_obj_elf_u64_str(ROff), Blk)]]],
    [Blk1, al_wrap((N + 1)), Done].

%% Fail-closed check that addend fits within small PIC signed 32-bit range (±2 GiB).
xa_obj_elf_chk_pic_addend(A, Ctx) ->
    case ((A < -2147483648) orelse (A > 2147483647)) of
        true -> error(("xa-obj-elf-emit: small-PIC addend overflow in " ++ (Ctx ++ (": " ++ al_str(A)))));
        false -> A
    end.

%% Resolve an internal relocation target symbol against local-defs, verifying existence and section match.
xa_obj_elf_resolve_local(Skind, Sname, LocalM) ->
    Ldef = maps:get(Sname, LocalM, nil),
    case (Ldef =:= nil orelse Ldef =:= []) of
        true -> error(("xa-obj-elf-emit: unresolved internal reloc symbol: " ++ Sname));
        false ->
            Lsec = xa_obj_sym_sec(Ldef),
            case (not (xa_obj_elf_sec_shndx(Lsec) =:= xa_obj_elf_sec_shndx(Skind))) of
                true -> error(("xa-obj-elf-emit: section mismatch for symbol " ++ (Sname ++ (": expected " ++ (al_str(Skind) ++ (", got " ++ al_str(Lsec)))))));
                false -> al_cons(xa_obj_elf_sec_shndx(Skind), xa_obj_sym_off(Ldef))
            end
    end.

%% Resolve an external relocation symbol against the undefined symbol index map.
xa_obj_elf_resolve_ext(Sname, ExtIdxM) ->
    Idx = maps:get(Sname, ExtIdxM, nil),
    case (Idx =:= nil orelse Idx =:= []) of
        true -> error(("xa-obj-elf-emit: unresolved external symbol: " ++ Sname));
        false -> Idx
    end.

%% Validate and resolve one x86-64 .text relocation record into (off sym-idx r-type r-addend).
xa_obj_elf_decode_x64_treloc(R, TextSz, LocalM, ExtIdxM) ->
    Off = xa_obj_tr_off(R),
    Kind = xa_obj_tr_kind(R),
    Skind = xa_obj_tr_skind(R),
    Sname = xa_obj_tr_sname(R),
    Addend = xa_obj_tr_addend(R),
    Nextoff = xa_obj_tr_nextoff(R),
    Delta = case (Nextoff > Off) of
        true -> al_wrap((Nextoff - Off));
        false -> 4
    end,
    case ((Off < 0) orelse ((Off + 4) > TextSz)) of
        true -> error(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " ++ al_str(Off)));
        false -> case ((Kind =:= 'x64-plt32') orelse (Kind =:= "x64-plt32")) of
            true -> case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                true ->
                    Sidx = xa_obj_elf_resolve_ext(Sname, ExtIdxM),
                    Ra = al_wrap((Addend - Delta)),
                    xa_obj_elf_chk_pic_addend(Ra, Sname),
                    [Off, Sidx, 4, Ra];
                false ->
                    Lr = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                    Ra_1 = al_wrap(((al_cdr(Lr) + Addend) - Delta)),
                    xa_obj_elf_chk_pic_addend(Ra_1, Sname),
                    [Off, al_car(Lr), 4, Ra_1]
            end;
            false -> case ((Kind =:= 'x64-pc32') orelse (Kind =:= "x64-pc32")) of
                true -> case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                    true ->
                        Sidx_1 = xa_obj_elf_resolve_ext(Sname, ExtIdxM),
                        Ra_2 = al_wrap((Addend - Delta)),
                        xa_obj_elf_chk_pic_addend(Ra_2, Sname),
                        [Off, Sidx_1, 2, Ra_2];
                    false ->
                        Lr_1 = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                        Ra_3 = al_wrap(((al_cdr(Lr_1) + Addend) - Delta)),
                        xa_obj_elf_chk_pic_addend(Ra_3, Sname),
                        [Off, al_car(Lr_1), 2, Ra_3]
                end;
                false -> error(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " ++ al_str(Kind)))
            end
        end
    end.

%% Encode one x86-64 .text relocation record onto reversed .rela.text byte accumulator.
xa_obj_elf_emit_x64_treloc(R, TextSz, LocalM, ExtIdxM, Acc) ->
    D = xa_obj_elf_decode_x64_treloc(R, TextSz, LocalM, ExtIdxM),
    xa_obj_elf_push_rela(al_nth(0, D), al_nth(1, D), al_nth(2, D), al_nth(3, D), Acc).

%% Validate and resolve one AArch64 .text relocation record into (off sym-idx r-type r-addend).
xa_obj_elf_decode_a64_treloc(R, TextSz, LocalM, ExtIdxM) ->
    Off = xa_obj_tr_off(R),
    Kind = xa_obj_tr_kind(R),
    Skind = xa_obj_tr_skind(R),
    Sname = xa_obj_tr_sname(R),
    Addend = xa_obj_tr_addend(R),
    case ((Off < 0) orelse ((Off + 4) > TextSz) orelse (not ((Off band 3) =:= 0))) of
        true -> error(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " ++ al_str(Off)));
        false -> case ((Kind =:= 'a64-call26') orelse
            (Kind =:= "a64-call26") orelse
            (Kind =:= 'a64-jump26') orelse
            (Kind =:= "a64-jump26")) of
            true -> Rtype = case ((Kind =:= 'a64-call26') orelse (Kind =:= "a64-call26")) of
                true -> 283;
                false -> 282
            end,
            case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                true ->
                    Sidx = xa_obj_elf_resolve_ext(Sname, ExtIdxM),
                    xa_obj_elf_chk_pic_addend(Addend, Sname),
                    [Off, Sidx, Rtype, Addend];
                false ->
                    Lr = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                    Ra = (al_cdr(Lr) + Addend),
                    xa_obj_elf_chk_pic_addend(Ra, Sname),
                    [Off, al_car(Lr), Rtype, Ra]
            end;
            false -> case ((Kind =:= 'a64-adrp') orelse
                (Kind =:= "a64-adrp") orelse
                (Kind =:= 'a64-add-lo12') orelse
                (Kind =:= "a64-add-lo12") orelse
                (Kind =:= 'a64-ldst64-lo12') orelse
                (Kind =:= "a64-ldst64-lo12") orelse
                (Kind =:= 'a64-ldst32-lo12') orelse
                (Kind =:= "a64-ldst32-lo12") orelse
                (Kind =:= 'a64-ldst16-lo12') orelse
                (Kind =:= "a64-ldst16-lo12") orelse
                (Kind =:= 'a64-ldst8-lo12') orelse
                (Kind =:= "a64-ldst8-lo12")) of
                true -> Lr_1 = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                Sidx_1 = al_car(Lr_1),
                Ra_1 = (al_cdr(Lr_1) + Addend),
                Rtype_1 = case ((Kind =:= 'a64-adrp') orelse (Kind =:= "a64-adrp")) of
                    true -> 275;
                    false -> case ((Kind =:= 'a64-add-lo12') orelse (Kind =:= "a64-add-lo12")) of
                        true -> 277;
                        false -> case ((Kind =:= 'a64-ldst64-lo12') orelse (Kind =:= "a64-ldst64-lo12")) of
                            true -> case (not ((Ra_1 band 7) =:= 0)) of
                                true -> error(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " ++ Sname));
                                false -> 286
                            end;
                            false -> case ((Kind =:= 'a64-ldst32-lo12') orelse (Kind =:= "a64-ldst32-lo12")) of
                                true -> case (not ((Ra_1 band 3) =:= 0)) of
                                    true -> error(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " ++ Sname));
                                    false -> 285
                                end;
                                false -> case ((Kind =:= 'a64-ldst16-lo12') orelse (Kind =:= "a64-ldst16-lo12")) of
                                    true -> case (not ((Ra_1 band 1) =:= 0)) of
                                        true -> error(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " ++ Sname));
                                        false -> 284
                                    end;
                                    false -> 278
                                end
                            end
                        end
                    end
                end,
                xa_obj_elf_chk_pic_addend(Ra_1, Sname),
                [Off, Sidx_1, Rtype_1, Ra_1];
                false -> error(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " ++ al_str(Kind)))
            end
        end
    end.

%% Encode one AArch64 .text relocation record onto reversed .rela.text byte accumulator.
xa_obj_elf_emit_a64_treloc(R, TextSz, LocalM, ExtIdxM, Acc) ->
    D = xa_obj_elf_decode_a64_treloc(R, TextSz, LocalM, ExtIdxM),
    xa_obj_elf_push_rela(al_nth(0, D), al_nth(1, D), al_nth(2, D), al_nth(3, D), Acc).

%% Encode all .text relocations into reversed .rela.text byte list.
xa_obj_elf_emit_trelocs(Trelocs, IsX64, TextSz, LocalM, ExtIdxM, Acc) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> Acc;
        false ->
            Nacc = case al_truthy(IsX64) of
                true -> xa_obj_elf_emit_x64_treloc(al_car(Trelocs), TextSz, LocalM, ExtIdxM, Acc);
                false -> xa_obj_elf_emit_a64_treloc(al_car(Trelocs), TextSz, LocalM, ExtIdxM, Acc)
            end,
            xa_obj_elf_emit_trelocs(al_cdr(Trelocs), IsX64, TextSz, LocalM, ExtIdxM, Nacc)
    end.

%% Stream all .text relocations into a flat .rela.text byte string in bounded 512-entry blocks.
xa_obj_elf_emit_trelocs_str(Trelocs, IsX64, TextSz, LocalM, ExtIdxM, RelaSt) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> xa_obj_elf_blk_finish(RelaSt);
        false ->
            D = case al_truthy(IsX64) of
                true -> xa_obj_elf_decode_x64_treloc(al_car(Trelocs), TextSz, LocalM, ExtIdxM);
                false -> xa_obj_elf_decode_a64_treloc(al_car(Trelocs), TextSz, LocalM, ExtIdxM)
            end,
            Nst = xa_obj_elf_relablk_push(al_nth(0, D), al_nth(1, D), al_nth(2, D), al_nth(3, D), RelaSt),
            xa_obj_elf_emit_trelocs_str(al_cdr(Trelocs), IsX64, TextSz, LocalM, ExtIdxM, Nst)
    end.

%% Encode all .data 64-bit pointer relocations into reversed .rela.data byte list.
xa_obj_elf_emit_drelocs(Drelocs, Rtype, DataSz, LocalM, ExtIdxM, Acc) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> Acc;
        false ->
            R = al_car(Drelocs),
            Off = xa_obj_dr_off(R),
            Skind = xa_obj_dr_skind(R),
            Sname = xa_obj_dr_sname(R),
            Addend = xa_obj_dr_addend(R),
            case ((Off < 0) orelse ((Off + 8) > DataSz)) of
                true -> error(("xa-obj-elf-emit: data reloc offset out of bounds: " ++ al_str(Off)));
                false ->
                    Nacc = case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                        true -> xa_obj_elf_push_rela(Off, xa_obj_elf_resolve_ext(Sname, ExtIdxM), Rtype, Addend, Acc);
                        false ->
                            Lr = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                            xa_obj_elf_push_rela(Off, al_car(Lr), Rtype, (al_cdr(Lr) + Addend), Acc)
                    end,
                    xa_obj_elf_emit_drelocs(al_cdr(Drelocs), Rtype, DataSz, LocalM, ExtIdxM, Nacc)
            end
    end.

%% Stream all .data 64-bit pointer relocations into a flat .rela.data byte string in bounded 512-entry blocks.
xa_obj_elf_emit_drelocs_str(Drelocs, Rtype, DataSz, LocalM, ExtIdxM, RelaSt) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> xa_obj_elf_blk_finish(RelaSt);
        false ->
            R = al_car(Drelocs),
            Off = xa_obj_dr_off(R),
            Skind = xa_obj_dr_skind(R),
            Sname = xa_obj_dr_sname(R),
            Addend = xa_obj_dr_addend(R),
            case ((Off < 0) orelse ((Off + 8) > DataSz)) of
                true -> error(("xa-obj-elf-emit: data reloc offset out of bounds: " ++ al_str(Off)));
                false ->
                    Nst = case ((Skind =:= ext) orelse (Skind =:= "ext")) of
                        true -> xa_obj_elf_relablk_push(Off, xa_obj_elf_resolve_ext(Sname, ExtIdxM), Rtype, Addend, RelaSt);
                        false ->
                            Lr = xa_obj_elf_resolve_local(Skind, Sname, LocalM),
                            xa_obj_elf_relablk_push(Off, al_car(Lr), Rtype, (al_cdr(Lr) + Addend), RelaSt)
                    end,
                    xa_obj_elf_emit_drelocs_str(al_cdr(Drelocs), Rtype, DataSz, LocalM, ExtIdxM, Nst)
            end
    end.

%% Encode the 64-byte Elf64_Ehdr for ET_REL onto reversed byte accumulator.
xa_obj_elf_push_ehdr(EMachine, Shoff, Shnum, Shstrndx, Acc) ->
    _Th1 = Acc,
    _Th2 = al_cons(127, _Th1),
    _Th3 = al_cons(69, _Th2),
    _Th4 = al_cons(76, _Th3),
    _Th5 = al_cons(70, _Th4),
    _Th6 = al_cons(2, _Th5),
    _Th7 = al_cons(1, _Th6),
    _Th8 = al_cons(1, _Th7),
    _Th9 = al_cons(0, _Th8),
    _Th10 = xa_obj_elf_push_zeros(8, _Th9),
    _Th11 = xa_obj_elf_push_u16(1, _Th10),
    _Th12 = xa_obj_elf_push_u16(EMachine, _Th11),
    _Th13 = xa_obj_elf_push_u32(1, _Th12),
    _Th14 = xa_obj_elf_push_u64(0, _Th13),
    _Th15 = xa_obj_elf_push_u64(0, _Th14),
    _Th16 = xa_obj_elf_push_u64(Shoff, _Th15),
    _Th17 = xa_obj_elf_push_u32(0, _Th16),
    _Th18 = xa_obj_elf_push_u16(64, _Th17),
    _Th19 = xa_obj_elf_push_u16(0, _Th18),
    _Th20 = xa_obj_elf_push_u16(0, _Th19),
    _Th21 = xa_obj_elf_push_u16(64, _Th20),
    _Th22 = xa_obj_elf_push_u16(Shnum, _Th21),
    xa_obj_elf_push_u16(Shstrndx, _Th22).

%% Encode one 64-byte Elf64_Shdr entry onto reversed byte accumulator.
xa_obj_elf_push_shdr(ShName, ShType, ShFlags, ShAddr, ShOff, ShSize, ShLink, ShInfo, ShAlign, ShEntsz, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_obj_elf_push_u32(ShName, _Th1),
    _Th3 = xa_obj_elf_push_u32(ShType, _Th2),
    _Th4 = xa_obj_elf_push_u64(ShFlags, _Th3),
    _Th5 = xa_obj_elf_push_u64(ShAddr, _Th4),
    _Th6 = xa_obj_elf_push_u64(ShOff, _Th5),
    _Th7 = xa_obj_elf_push_u64(ShSize, _Th6),
    _Th8 = xa_obj_elf_push_u32(ShLink, _Th7),
    _Th9 = xa_obj_elf_push_u32(ShInfo, _Th8),
    _Th10 = xa_obj_elf_push_u64(ShAlign, _Th9),
    xa_obj_elf_push_u64(ShEntsz, _Th10).

%% Return true if symbol name nm is a private assembler label (.L*) that should be omitted from .symtab
%% (keeping .Lxa_blk_* catch-return block symbols visible).
xa_obj_elf_private_lbl_p(Nm) ->
    ((al_len(Nm) >= 2) andalso
        (al_at(Nm, 0) =:= 46) andalso
        (al_at(Nm, 1) =:= 76) andalso
        (not ((al_len(Nm) >= 9) andalso (al_sub(Nm, 0, 9) =:= ".Lxa_blk_")))).

%% Filter out local-defs whose internal names are already exported in global-defs, plus private .L* labels,
%% so .symtab has no duplicate LOCAL+GLOBAL entries or trampoline label bloat.
xa_obj_elf_filter_locals(Defs, Gseen, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Nm = xa_obj_sym_name(D),
            xa_obj_elf_filter_locals(
                al_cdr(Defs),
                Gseen,
                case (maps:is_key(Nm, Gseen) orelse al_truthy(xa_obj_elf_private_lbl_p(Nm))) of
                    true -> Acc;
                    false -> al_cons(D, Acc)
                end
            )
    end.

%% True for a `func` symbol in .text that names a code entry (not a `.L*` block or private label).
xa_obj_elf_entry_func_p(D) ->
    Nm = xa_obj_sym_name(D),
    ((xa_obj_elf_sym_type(xa_obj_sym_kind(D)) =:= 2) andalso
        (xa_obj_elf_sec_shndx(xa_obj_sym_sec(D)) =:= 1) andalso
        is_list(Nm) andalso
        (not ((al_len(Nm) >= 1) andalso (al_at(Nm, 0) =:= 46)))).

%% Offsets of the code-entry `func` symbols of `defs`, prepended to `acc`.
xa_obj_elf_func_offs(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false -> case al_truthy(xa_obj_elf_entry_func_p(al_car(Defs))) of
            true -> xa_obj_elf_func_offs(al_cdr(Defs), al_cons(xa_obj_sym_off(al_car(Defs)), Acc));
            false -> xa_obj_elf_func_offs(al_cdr(Defs), Acc)
        end
    end.

%% Merge two ascending integer lists, dropping duplicates.
xa_obj_elf_merge_ints(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_rev_prepend(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_rev_prepend(Acc, A);
            false -> case (al_car(A) < al_car(B)) of
                true -> xa_obj_elf_merge_ints(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> case (al_car(A) > al_car(B)) of
                    true -> xa_obj_elf_merge_ints(A, al_cdr(B), al_cons(al_car(B), Acc));
                    false -> xa_obj_elf_merge_ints(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc))
                end
            end
        end
    end.

%% One pairwise merge pass over a list of ascending runs.
xa_obj_elf_merge_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_obj_elf_merge_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_obj_elf_merge_ints(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Bottom-up merge sort of a run list down to one ascending run.
xa_obj_elf_sort_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_obj_elf_sort_runs(xa_obj_elf_merge_runs(Runs, nil))
        end
    end.

%% Ascending, duplicate-free copy of the integer list `xs` (singleton runs merged bottom-up).
xa_obj_elf_sort_ints(Xs) ->
    xa_obj_elf_sort_runs(xa_obj_elf_singletons(Xs, nil)).

%% The singleton runs `((x) ...)` of list `xs`.
xa_obj_elf_singletons(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xa_obj_elf_singletons(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Map each offset of ascending list `starts` to the next one, the last to `end`.
xa_obj_elf_next_map(Starts, End, M) ->
    case (Starts =:= nil orelse Starts =:= []) of
        true -> M;
        false -> case al_null(al_cdr(Starts)) of
            true -> al_put(M, al_car(Starts), End);
            false -> xa_obj_elf_next_map(al_cdr(Starts), End, al_put(M, al_car(Starts), al_car(al_cdr(Starts))))
        end
    end.

%% `defs` with every zero-size code-entry `func` symbol sized up to the next code entry (or the end of .text), the
%% extent its DWARF `DW_AT_high_pc` covers; when `explicit-m` names a symbol, its exact non-padded size wins.
xa_obj_elf_size_funcs_ex(Defs, Nxt, ExplicitM, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            D = al_car(Defs),
            Nm = xa_obj_sym_name(D),
            Ex = case ((not (ExplicitM =:= nil orelse ExplicitM =:= [])) andalso maps:is_key(Nm, ExplicitM)) of
                true -> maps:get(Nm, ExplicitM, nil);
                false -> nil
            end,
            Nx = case ((Ex =:= nil orelse Ex =:= []) andalso
                (xa_obj_sym_size(D) =:= 0) andalso
                al_truthy(xa_obj_elf_entry_func_p(D))) of
                true -> maps:get(xa_obj_sym_off(D), Nxt, nil);
                false -> nil
            end,
            Nsz = case is_number(Ex) of
                true -> Ex;
                false -> case (is_number(Nx) andalso (Nx > xa_obj_sym_off(D))) of
                    true -> (Nx - xa_obj_sym_off(D));
                    false -> nil
                end
            end,
            xa_obj_elf_size_funcs_ex(
                al_cdr(Defs),
                Nxt,
                ExplicitM,
                al_cons(case is_number(Nsz) of
                    true ->
                        xa_append_fast(
                            [al_nth(0, D), al_nth(1, D), al_nth(2, D), Nsz, al_nth(4, D)],
                            al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(D)))))
                        );
                    false -> D
                end, Acc)
            )
    end.

%% Backwards-compatible wrapper sizing zero-size code-entry `func` symbols without an explicit size override map.
xa_obj_elf_size_funcs(Defs, Nxt, Acc) ->
    xa_obj_elf_size_funcs_ex(Defs, Nxt, nil, Acc).

%% True when a symbol/reloc section tag denotes `.bss`.
% local
xa_obj_bss_sec_p(Sec) ->
    ((Sec =:= bss) orelse (Sec =:= "bss")).

%% True when `nm` is one of the standalone 16-byte-aligned runtime or static-quote `.bss` buffers moved by `xa-rt-bss-split`.
% local
xa_obj_rt_bss_prunable_p(Nm) ->
    (is_list(Nm) andalso
        ((Nm =:= "rt_actor_buckets") orelse
            (Nm =:= "rt_pool_l0_inline_job") orelse
            (Nm =:= "rt_pool_l1_inline_job") orelse
            (Nm =:= "rt_peer_buckets") orelse
            (Nm =:= "rt_conn_pend") orelse
            (Nm =:= "rt_hs_slots") orelse
            (Nm =:= "rt_unix_fd_tab") orelse
            (Nm =:= "rt_shm_tab") orelse
            (Nm =:= "rt_proc_tab") orelse
            (Nm =:= "rt_mmap_tab") orelse
            (Nm =:= "rt_uring_tab") orelse
            (Nm =:= "rt_pal_futex_table") orelse
            (Nm =:= "rt_lib_init_errbuf") orelse
            (Nm =:= "rt_lib_pool_thr") orelse
            (Nm =:= "xa_qs_cells"))).

%% Mark every target symbol referenced by `.text` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
% local
xa_obj_bss_treloc_refs(Trelocs, M) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> M;
        false ->
            Nm = xa_obj_tr_sname(al_car(Trelocs)),
            xa_obj_bss_treloc_refs(
                al_cdr(Trelocs),
                case is_list(Nm) of
                    true -> al_put(M, Nm, true);
                    false -> M
                end
            )
    end.

%% Mark every target symbol referenced by `.data` relocations regardless of `skind` so no backend tagging quirk drops a `.bss` target.
% local
xa_obj_bss_dreloc_refs(Drelocs, M) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> M;
        false ->
            Nm = xa_obj_dr_sname(al_car(Drelocs)),
            xa_obj_bss_dreloc_refs(
                al_cdr(Drelocs),
                case is_list(Nm) of
                    true -> al_put(M, Nm, true);
                    false -> M
                end
            )
    end.

%% True when any global symbol definition resides in `.bss`.
% local
xa_obj_has_bss_global_p(Gdefs) ->
    case (Gdefs =:= nil orelse Gdefs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(al_car(Gdefs)))) of
            true -> true;
            false -> xa_obj_has_bss_global_p(al_cdr(Gdefs))
        end
    end.

%% Drop the first `n` elements of list `xs`.
% local
xa_obj_bss_drop(Xs, N) ->
    case ((N =< 0) orelse (Xs =:= nil orelse Xs =:= [])) of
        true -> Xs;
        false -> xa_obj_bss_drop(al_cdr(Xs), al_wrap((N - 1)))
    end.

%% Partition local-defs into `(non-bss base-sym bss-syms)`, or `nil` if any non-base `.bss` symbol is not prunable.
% local
xa_obj_split_bss_locals(Locals, NonBss, BaseSym, BssSyms) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> [lists:reverse(NonBss), BaseSym, BssSyms];
        false ->
            S = al_car(Locals),
            case (not al_truthy(xa_obj_bss_sec_p(xa_obj_sym_sec(S)))) of
                true -> xa_obj_split_bss_locals(al_cdr(Locals), al_cons(S, NonBss), BaseSym, BssSyms);
                false ->
                    Nm = xa_obj_sym_name(S),
                    case ((Nm =:= "xa_bss_base") andalso (xa_obj_sym_off(S) =:= 0) andalso (xa_obj_sym_size(S) =:= 0)) of
                        true -> xa_obj_split_bss_locals(al_cdr(Locals), NonBss, S, BssSyms);
                        false -> case al_truthy(xa_obj_rt_bss_prunable_p(Nm)) of
                            true -> xa_obj_split_bss_locals(al_cdr(Locals), NonBss, BaseSym, al_cons(S, BssSyms));
                            false -> nil
                        end
                    end
            end
    end.

%% Tail-recursively insert `.bss` symbol `sym` into offset-ascending list `sorted`.
% local
xa_obj_bss_insert(Sym, Sorted, RevPfx) ->
    case ((Sorted =:= nil orelse Sorted =:= []) orelse
        (xa_obj_sym_off(Sym) =< xa_obj_sym_off(al_car(Sorted)))) of
        true -> xa_rev_prepend(RevPfx, al_cons(Sym, Sorted));
        false -> xa_obj_bss_insert(Sym, al_cdr(Sorted), al_cons(al_car(Sorted), RevPfx))
    end.

%% Sort prunable `.bss` symbols in ascending section-offset order.
% local
xa_obj_bss_sort(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xa_obj_bss_sort(al_cdr(Syms), xa_obj_bss_insert(al_car(Syms), Acc, nil))
    end.

%% Compact contiguous 16-byte-aligned runtime `.bss` symbols, dropping unreferenced tables; returns `(new-bss-sz . kept)` or `nil`.
% local
xa_obj_compact_bss_syms(Sorted, BssSz, RefM, PrevEnd, NewOff, Acc) ->
    case (Sorted =:= nil orelse Sorted =:= []) of
        true ->
            case (PrevEnd =:= BssSz) of
                true -> al_cons(NewOff, lists:reverse(Acc));
                false -> nil
            end;
        false ->
            S = al_car(Sorted),
            Off = xa_obj_sym_off(S),
            NextOff = case al_pairp(al_cdr(Sorted)) of
                true -> xa_obj_sym_off(al_car(al_cdr(Sorted)));
                false -> BssSz
            end,
            Span = al_wrap((NextOff - Off)),
            OrigSz = xa_obj_sym_size(S),
            case ((not (Off =:= PrevEnd)) orelse
                (Span =< 0) orelse
                (not ((Span band 15) =:= 0)) orelse
                (OrigSz < 0) orelse
                (OrigSz > Span)) of
                true -> nil;
                false -> case maps:is_key(xa_obj_sym_name(S), RefM) of
                    true -> S1 = xa_append_fast([al_nth(0, S), al_nth(1, S), NewOff, OrigSz, al_nth(4, S)], xa_obj_bss_drop(S, 5)),
                    xa_obj_compact_bss_syms(
                        al_cdr(Sorted),
                        BssSz,
                        RefM,
                        NextOff,
                        al_wrap((NewOff + Span)),
                        al_cons(S1, Acc)
                    );
                    false -> xa_obj_compact_bss_syms(al_cdr(Sorted), BssSz, RefM, NextOff, NewOff, Acc)
                end
            end
    end.

%% Prune unreferenced standalone runtime `.bss` buffers from a `--lib` ObjBundle before ELF64, Mach-O, or PE/COFF
%% emission (other objects keep the full runtime `.bss`). Fails closed (returning `bundle` unchanged) if `xa_bss_base`
%% is referenced, any global lies in `.bss`, or any non-runtime `.bss` layout is present.
xa_obj_prune_bss_bundle(Bundle) ->
    BssSz = xa_obj_b_bss(Bundle),
    Trelocs = xa_obj_b_trelocs(Bundle),
    Drelocs = xa_obj_b_drelocs(Bundle),
    LocalDefs = xa_obj_b_locals(Bundle),
    GlobalDefs = xa_obj_b_globals(Bundle),
    case ((not al_truthy(xa_obj_b_lib_p(Bundle))) orelse
        (not is_number(BssSz)) orelse
        (BssSz =< 0) orelse
        al_truthy(xa_obj_has_bss_global_p(GlobalDefs))) of
        true -> Bundle;
        false ->
            RefM = xa_obj_bss_dreloc_refs(Drelocs, xa_obj_bss_treloc_refs(Trelocs, #{})),
            case maps:is_key("xa_bss_base", RefM) of
                true -> Bundle;
                false ->
                    Sp = xa_obj_split_bss_locals(LocalDefs, nil, nil, nil),
                    case ((Sp =:= nil orelse Sp =:= []) orelse al_null(al_nth(2, Sp))) of
                        true -> Bundle;
                        false ->
                            Res = xa_obj_compact_bss_syms(xa_obj_bss_sort(al_nth(2, Sp), nil), BssSz, RefM, 0, 0, nil),
                            case ((Res =:= nil orelse Res =:= []) orelse (al_car(Res) =:= BssSz)) of
                                true -> Bundle;
                                false ->
                                    BaseSym = al_nth(1, Sp),
                                    BssDefs = case (BaseSym =:= nil orelse BaseSym =:= []) of
                                        true -> al_cdr(Res);
                                        false -> al_cons(BaseSym, al_cdr(Res))
                                    end,
                                    NewLocals = xa_append_fast(al_nth(0, Sp), BssDefs),
                                    Tail = xa_obj_bss_drop(Bundle, 15),
                                    xa_append_fast(
                                        xa_obj_mk_bundle(
                                            xa_obj_b_arch(Bundle),
                                            xa_obj_b_os(Bundle),
                                            xa_obj_b_fmt(Bundle),
                                            xa_obj_b_lib_p(Bundle),
                                            xa_obj_b_lib_pfx(Bundle),
                                            xa_obj_b_minos(Bundle),
                                            xa_obj_b_sdk(Bundle),
                                            xa_obj_b_text(Bundle),
                                            xa_obj_b_data(Bundle),
                                            al_car(Res),
                                            Trelocs,
                                            Drelocs,
                                            NewLocals,
                                            GlobalDefs,
                                            xa_obj_b_exts(Bundle)
                                        ),
                                        Tail
                                    )
                            end
                    end
            end
    end.

%% Build `.shstrtab` bytes and section-name offset table for executable section `text-sec-name` (default `".text"`).
% local
xa_obj_elf_build_shstr(TextSecName, LeafP) ->
    RtName = (".rela" ++ TextSecName),
    OText = 1,
    OData = al_wrap((OText + al_wrap((al_len(TextSecName) + 1)))),
    OBss = al_wrap((OData + 6)),
    ORt = al_wrap((OBss + 5)),
    ORd = al_wrap((ORt + al_wrap((al_len(RtName) + 1)))),
    OSym = al_wrap((ORd + 11)),
    OStr = al_wrap((OSym + 8)),
    OShstr = al_wrap((OStr + 8)),
    OGnu = al_wrap((OShstr + 10)),
    ShstrRev = begin
        _Th1 = [0],
        _Th2 = xa_obj_elf_push_cstr(TextSecName, _Th1),
        _Th3 = xa_obj_elf_push_cstr(".data", _Th2),
        _Th4 = xa_obj_elf_push_cstr(".bss", _Th3),
        _Th5 = xa_obj_elf_push_cstr(RtName, _Th4),
        _Th6 = xa_obj_elf_push_cstr(".rela.data", _Th5),
        _Th7 = xa_obj_elf_push_cstr(".symtab", _Th6),
        _Th8 = xa_obj_elf_push_cstr(".strtab", _Th7),
        _Th9 = xa_obj_elf_push_cstr(".shstrtab", _Th8),
        xa_obj_elf_push_cstr(".note.GNU-stack", _Th9)
    end,
    OLeaf = al_wrap((OGnu + 16)),
    ShstrStr = xa_obj_elf_blist_str_loop(
        lists:reverse(case al_truthy(LeafP) of
            true -> xa_obj_elf_push_cstr(".note.alien.leaf", ShstrRev);
            false -> ShstrRev
        end),
        nil,
        0,
        nil
    ),
    [ShstrStr, OText, OData, OBss, ORt, ORd, OSym, OStr, OShstr, OGnu, OLeaf].

%% Extract optional tail metadata slot `(text-sec-name text-align explicit-sizes-map)` from `bundle`, defaulting to `(".text" 32 nil)`.
% local
xa_obj_elf_tail_meta(Bundle) ->
    Tail = xa_obj_bss_drop(Bundle, 15),
    M = case ((is_list(Tail) andalso Tail =/= []) andalso al_pairp(al_car(Tail))) of
        true -> al_car(Tail);
        false -> nil
    end,
    Sec = case ((is_list(M) andalso M =/= []) andalso is_list(al_nth(0, M)) andalso (al_len(al_nth(0, M)) > 0)) of
        true -> al_nth(0, M);
        false -> ".text"
    end,
    Al = case ((is_list(M) andalso M =/= []) andalso
        al_pairp(al_cdr(M)) andalso
        is_number(al_nth(1, M)) andalso
        (al_nth(1, M) > 0)) of
        true -> al_nth(1, M);
        false -> 32
    end,
    Szm = case ((is_list(M) andalso M =/= []) andalso al_pairp(al_cdr(M)) andalso al_pairp(al_cdr(al_cdr(M)))) of
        true -> al_nth(2, M);
        false -> nil
    end,
    [Sec, Al, Szm].

%% Map ELF64 section index (1, 2, 3) back to its logical section name for mismatch diagnostics.
% local
xa_obj_elf_shndx_name(Shndx) ->
    case (Shndx =:= 1) of
        true -> "text";
        false -> case (Shndx =:= 2) of
            true -> "data";
            false -> "bss"
        end
    end.

%% Single-pass local symbol indexer: validates bounds, stores `name -> (shndx . off)` in `m`, and collects code-entry func offsets.
% local
xa_obj_elf_index_locals_fast(Defs, TextSz, DataSz, BssSz, M, Foffs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(M, Foffs);
        false ->
            D = al_car(Defs),
            Nm = al_car(D),
            R1 = al_cdr(D),
            Sec = al_car(R1),
            R2 = al_cdr(R1),
            Off = al_car(R2),
            R3 = al_cdr(R2),
            Sz = al_car(R3),
            Kind = al_car(al_cdr(R3)),
            Shndx = xa_obj_elf_sec_shndx(Sec),
            Lim = case (Shndx =:= 1) of
                true -> TextSz;
                false -> case (Shndx =:= 2) of
                    true -> DataSz;
                    false -> BssSz
                end
            end,
            case al_null(xa_obj_sym_name_valid_p(Nm)) of
                true -> error("xa-obj-elf-emit: local symbol name must be non-empty and contain no NUL bytes");
                false -> case ((Off < 0) orelse (Off > Lim) orelse (Sz < 0) orelse ((Off + Sz) > Lim)) of
                    true -> error(("xa-obj-elf-emit: local symbol out of section bounds: " ++ Nm));
                    false -> Foffs1 = case ((Shndx =:= 1) andalso
                        (xa_obj_elf_sym_type(Kind) =:= 2) andalso
                        (not ((al_len(Nm) >= 1) andalso (al_at(Nm, 0) =:= 46)))) of
                        true -> al_cons(Off, Foffs);
                        false -> Foffs
                    end,
                    xa_obj_elf_index_locals_fast(
                        al_cdr(Defs),
                        TextSz,
                        DataSz,
                        BssSz,
                        al_put(M, Nm, al_cons(Shndx, Off)),
                        Foffs1
                    )
                end
            end
    end.

%% Single-pass global symbol validator: checks duplicates/bounds and collects code-entry func offsets into `foffs`.
% local
xa_obj_elf_check_globals_fast(Defs, TextSz, DataSz, BssSz, Seen, Foffs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> al_cons(Seen, Foffs);
        false ->
            D = al_car(Defs),
            Nm = al_car(D),
            R1 = al_cdr(D),
            Sec = al_car(R1),
            R2 = al_cdr(R1),
            Off = al_car(R2),
            R3 = al_cdr(R2),
            Sz = al_car(R3),
            Kind = al_car(al_cdr(R3)),
            Shndx = xa_obj_elf_sec_shndx(Sec),
            Lim = case (Shndx =:= 1) of
                true -> TextSz;
                false -> case (Shndx =:= 2) of
                    true -> DataSz;
                    false -> BssSz
                end
            end,
            case al_null(xa_obj_sym_name_valid_p(Nm)) of
                true -> error("xa-obj-elf-emit: global symbol name must be non-empty and contain no NUL bytes");
                false -> case maps:is_key(Nm, Seen) of
                    true -> error(("xa-obj-elf-emit: duplicate global symbol: " ++ Nm));
                    false -> case ((Off < 0) orelse (Off > Lim) orelse (Sz < 0) orelse ((Off + Sz) > Lim)) of
                        true -> error(("xa-obj-elf-emit: global symbol out of section bounds: " ++ Nm));
                        false -> Foffs1 = case ((Shndx =:= 1) andalso
                            (xa_obj_elf_sym_type(Kind) =:= 2) andalso
                            (not ((al_len(Nm) >= 1) andalso (al_at(Nm, 0) =:= 46)))) of
                            true -> al_cons(Off, Foffs);
                            false -> Foffs
                        end,
                        xa_obj_elf_check_globals_fast(al_cdr(Defs), TextSz, DataSz, BssSz, al_put(Seen, Nm, true), Foffs1)
                    end
                end
            end
    end.

%% Fused single-pass defined-symbol emitter: optionally filters locals, sizes zero-size entry funcs (honoring explicit-sz-m),
%% interns names into `.strtab`, and packs 24-byte `Elf64_Sym` chunks without intermediate list or state-tuple allocations.
% local
xa_obj_elf_emit_syms_fast(Defs, Bind, Gseen, Nxt, ExplicitSzM, FilterP, Om, StrOff, Sblk, Sn, Sdone, Yblk, Yn, Ydone, Cnt, Nul) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> [Cnt, Om, StrOff, Sblk, Sn, Sdone, Yblk, Yn, Ydone];
        false ->
            D = al_car(Defs),
            Nm = al_car(D),
            case (al_truthy(FilterP) andalso
                (maps:is_key(Nm, Gseen) orelse al_truthy(xa_obj_elf_private_lbl_p(Nm)))) of
                true ->
                    xa_obj_elf_emit_syms_fast(
                        al_cdr(Defs),
                        Bind,
                        Gseen,
                        Nxt,
                        ExplicitSzM,
                        FilterP,
                        Om,
                        StrOff,
                        Sblk,
                        Sn,
                        Sdone,
                        Yblk,
                        Yn,
                        Ydone,
                        Cnt,
                        Nul
                    );
                false ->
                    R1 = al_cdr(D),
                    Shndx = xa_obj_elf_sec_shndx(al_car(R1)),
                    R2 = al_cdr(R1),
                    Off = al_car(R2),
                    R3 = al_cdr(R2),
                    Sz0 = al_car(R3),
                    R4 = al_cdr(R3),
                    Stt = xa_obj_elf_sym_type(al_car(R4)),
                    Dnm = case ((Bind =:= 0) andalso al_pairp(al_cdr(R4))) of
                        true -> al_car(al_cdr(R4));
                        false -> Nm
                    end,
                    Ex = case ((not (ExplicitSzM =:= nil orelse ExplicitSzM =:= [])) andalso maps:is_key(Nm, ExplicitSzM)) of
                        true -> maps:get(Nm, ExplicitSzM, nil);
                        false -> nil
                    end,
                    Nx = case ((Ex =:= nil orelse Ex =:= []) andalso
                        (Sz0 =:= 0) andalso
                        (Stt =:= 2) andalso
                        (Shndx =:= 1) andalso
                        is_list(Nm) andalso
                        (not ((al_len(Nm) >= 1) andalso (al_at(Nm, 0) =:= 46)))) of
                        true -> maps:get(Off, Nxt, nil);
                        false -> nil
                    end,
                    Sz = case is_number(Ex) of
                        true -> Ex;
                        false -> case (is_number(Nx) andalso (Nx > Off)) of
                            true -> (Nx - Off);
                            false -> Sz0
                        end
                    end,
                    Hit = maps:get(Dnm, Om, nil),
                    StName = case (Hit =:= nil orelse Hit =:= []) of
                        true -> StrOff;
                        false -> Hit
                    end,
                    Om1 = case (Hit =:= nil orelse Hit =:= []) of
                        true -> al_put(Om, Dnm, StrOff);
                        false -> Om
                    end,
                    StrOff1 = case (Hit =:= nil orelse Hit =:= []) of
                        true -> al_wrap((StrOff + al_wrap((al_len(Dnm) + 1))));
                        false -> StrOff
                    end,
                    Sflush = ((Hit =:= nil orelse Hit =:= []) andalso (Sn >= 1024)),
                    Sdone1 = case al_truthy(Sflush) of
                        true -> xa_obj_elf_close_blk(Sblk, Sdone);
                        false -> Sdone
                    end,
                    Sblk0 = case al_truthy(Sflush) of
                        true -> nil;
                        false -> Sblk
                    end,
                    Sblk1 = case (Hit =:= nil orelse Hit =:= []) of
                        true -> [Nul | al_cons(Dnm, Sblk0)];
                        false -> Sblk
                    end,
                    Sn1 = case (Hit =:= nil orelse Hit =:= []) of
                        true ->
                            al_wrap((case al_truthy(Sflush) of
    true -> 0;
    false -> Sn
end + 2));
                        false -> Sn
                    end,
                    Yflush = (Yn >= 512),
                    Ydone1 = case al_truthy(Yflush) of
                        true -> xa_obj_elf_close_blk(Yblk, Ydone);
                        false -> Ydone
                    end,
                    Yblk0 = case al_truthy(Yflush) of
                        true -> nil;
                        false -> Yblk
                    end,
                    W1 = ((al_wrap((Bind bsl 4)) bor Stt) bor al_wrap((Shndx bsl 16))),
                    Yblk1 = [bytes_u64(Sz) | [bytes_u64(Off) | [bytes_u32(W1) | al_cons(bytes_u32(StName), Yblk0)]]],
                    xa_obj_elf_emit_syms_fast(
                        al_cdr(Defs),
                        Bind,
                        Gseen,
                        Nxt,
                        ExplicitSzM,
                        FilterP,
                        Om1,
                        StrOff1,
                        Sblk1,
                        Sn1,
                        Sdone1,
                        Yblk1,
                        al_wrap((case al_truthy(Yflush) of
                            true -> 0;
                            false -> Yn
                        end + 1)),
                        Ydone1,
                        al_wrap((Cnt + 1)),
                        Nul
                    )
            end
    end.

%% Fused single-pass external undefined symbol emitter: indexes `ext-idx-m`, interns names, and packs `Elf64_Sym` chunks.
% local
xa_obj_elf_emit_exts_fast(Exts, Idx, ExtIdxM, Om, StrOff, Sblk, Sn, Sdone, Yblk, Yn, Ydone, Nul) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true ->
            [
                ExtIdxM,
                xa_obj_elf_join_done(xa_obj_elf_close_blk(Yblk, Ydone)),
                xa_obj_elf_join_done(xa_obj_elf_close_blk(Sblk, Sdone)),
                StrOff
            ];
        false ->
            Nm = al_car(Exts),
            Hit = maps:get(Nm, Om, nil),
            StName = case (Hit =:= nil orelse Hit =:= []) of
                true -> StrOff;
                false -> Hit
            end,
            Om1 = case (Hit =:= nil orelse Hit =:= []) of
                true -> al_put(Om, Nm, StrOff);
                false -> Om
            end,
            StrOff1 = case (Hit =:= nil orelse Hit =:= []) of
                true -> al_wrap((StrOff + al_wrap((al_len(Nm) + 1))));
                false -> StrOff
            end,
            Sflush = ((Hit =:= nil orelse Hit =:= []) andalso (Sn >= 1024)),
            Sdone1 = case al_truthy(Sflush) of
                true -> xa_obj_elf_close_blk(Sblk, Sdone);
                false -> Sdone
            end,
            Sblk0 = case al_truthy(Sflush) of
                true -> nil;
                false -> Sblk
            end,
            Sblk1 = case (Hit =:= nil orelse Hit =:= []) of
                true -> [Nul | al_cons(Nm, Sblk0)];
                false -> Sblk
            end,
            Sn1 = case (Hit =:= nil orelse Hit =:= []) of
                true ->
                    al_wrap((case al_truthy(Sflush) of
    true -> 0;
    false -> Sn
end + 2));
                false -> Sn
            end,
            Yflush = (Yn >= 512),
            Ydone1 = case al_truthy(Yflush) of
                true -> xa_obj_elf_close_blk(Yblk, Ydone);
                false -> Ydone
            end,
            Yblk0 = case al_truthy(Yflush) of
                true -> nil;
                false -> Yblk
            end,
            Z8 = bytes_u64(0),
            Yblk1 = [Z8 | [Z8 | [bytes_u32(16) | al_cons(bytes_u32(StName), Yblk0)]]],
            xa_obj_elf_emit_exts_fast(
                al_cdr(Exts),
                al_wrap((Idx + 1)),
                al_put(ExtIdxM, Nm, Idx),
                Om1,
                StrOff1,
                Sblk1,
                Sn1,
                Sdone1,
                Yblk1,
                al_wrap((case al_truthy(Yflush) of
                    true -> 0;
                    false -> Yn
                end + 1)),
                Ydone1,
                Nul
            )
    end.

%% Resolve an internal relocation against the compact `name -> (shndx . off)` map with exact section validation.
% local
xa_obj_elf_resolve_local_fast(Skind, Sname, LocalM) ->
    Lr = maps:get(Sname, LocalM, nil),
    case (Lr =:= nil orelse Lr =:= []) of
        true -> error(("xa-obj-elf-emit: unresolved internal reloc symbol: " ++ Sname));
        false ->
            Want = xa_obj_elf_sec_shndx(Skind),
            case (not (al_car(Lr) =:= Want)) of
                true -> error(("xa-obj-elf-emit: section mismatch for symbol " ++ (Sname ++ (": expected " ++ (al_str(Skind) ++ (", got " ++ xa_obj_elf_shndx_name(al_car(Lr))))))));
                false -> Lr
            end
    end.

%% Fused zero-tuple x86-64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
% local
xa_obj_elf_emit_x64_trelocs_fast(Trelocs, TextSz, LocalM, ExtIdxM, Blk, Nblk, Done) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> xa_obj_elf_join_done(xa_obj_elf_close_blk(Blk, Done));
        false ->
            R = al_car(Trelocs),
            Off = al_car(R),
            R1 = al_cdr(R),
            Kind = al_car(R1),
            R2 = al_cdr(R1),
            Skind = al_car(R2),
            R3 = al_cdr(R2),
            Sname = al_car(R3),
            R4 = al_cdr(R3),
            Addend = al_car(R4),
            Nextoff = al_car(al_cdr(R4)),
            Delta = case (Nextoff > Off) of
                true -> al_wrap((Nextoff - Off));
                false -> 4
            end,
            case ((Off < 0) orelse ((Off + 4) > TextSz)) of
                true -> error(("xa-obj-elf-emit: x86-64 text reloc offset out of bounds: " ++ al_str(Off)));
                false ->
                    Rtype = case ((Kind =:= 'x64-plt32') orelse (Kind =:= "x64-plt32")) of
                        true -> 4;
                        false -> case ((Kind =:= 'x64-pc32') orelse (Kind =:= "x64-pc32")) of
                            true -> 2;
                            false -> error(("xa-obj-elf-emit: unsupported x86-64 text reloc kind: " ++ al_str(Kind)))
                        end
                    end,
                    IsExt = ((Skind =:= ext) orelse (Skind =:= "ext")),
                    Lr = case al_truthy(IsExt) of
                        true -> nil;
                        false -> xa_obj_elf_resolve_local_fast(Skind, Sname, LocalM)
                    end,
                    Sidx = case al_truthy(IsExt) of
                        true -> xa_obj_elf_resolve_ext(Sname, ExtIdxM);
                        false -> al_car(Lr)
                    end,
                    Ra = case al_truthy(IsExt) of
                        true -> (Addend - Delta);
                        false -> ((al_cdr(Lr) + Addend) - Delta)
                    end,
                    _Chk = xa_obj_elf_chk_pic_addend(Ra, Sname),
                    Flush = (Nblk >= 512),
                    Done1 = case al_truthy(Flush) of
                        true -> xa_obj_elf_close_blk(Blk, Done);
                        false -> Done
                    end,
                    Blk0 = case al_truthy(Flush) of
                        true -> nil;
                        false -> Blk
                    end,
                    Blk1 = [bytes_u64(Ra) | [bytes_u32(Sidx) | [bytes_u32(Rtype) | al_cons(bytes_u64(Off), Blk0)]]],
                    xa_obj_elf_emit_x64_trelocs_fast(
                        al_cdr(Trelocs),
                        TextSz,
                        LocalM,
                        ExtIdxM,
                        Blk1,
                        al_wrap((case al_truthy(Flush) of
                            true -> 0;
                            false -> Nblk
                        end + 1)),
                        Done1
                    )
            end
    end.

%% Map an AArch64 relocation kind to `(rtype . allow-ext-p)`, failing closed on unsupported kinds.
% local
xa_obj_elf_a64_kind_info(Kind) ->
    case ((Kind =:= 'a64-call26') orelse (Kind =:= "a64-call26")) of
        true -> al_cons(283, true);
        false -> case ((Kind =:= 'a64-jump26') orelse (Kind =:= "a64-jump26")) of
            true -> al_cons(282, true);
            false -> case ((Kind =:= 'a64-adrp') orelse (Kind =:= "a64-adrp")) of
                true -> [275];
                false -> case ((Kind =:= 'a64-add-lo12') orelse (Kind =:= "a64-add-lo12")) of
                    true -> [277];
                    false -> case ((Kind =:= 'a64-ldst64-lo12') orelse (Kind =:= "a64-ldst64-lo12")) of
                        true -> [286];
                        false -> case ((Kind =:= 'a64-ldst32-lo12') orelse (Kind =:= "a64-ldst32-lo12")) of
                            true -> [285];
                            false -> case ((Kind =:= 'a64-ldst16-lo12') orelse (Kind =:= "a64-ldst16-lo12")) of
                                true -> [284];
                                false -> case ((Kind =:= 'a64-ldst8-lo12') orelse (Kind =:= "a64-ldst8-lo12")) of
                                    true -> [278];
                                    false -> error(("xa-obj-elf-emit: unsupported AArch64 text reloc kind: " ++ al_str(Kind)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Fused zero-tuple AArch64 `.rela.text` emitter writing directly to bounded 512-entry blocks.
% local
xa_obj_elf_emit_a64_trelocs_fast(Trelocs, TextSz, LocalM, ExtIdxM, Blk, Nblk, Done) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> xa_obj_elf_join_done(xa_obj_elf_close_blk(Blk, Done));
        false ->
            R = al_car(Trelocs),
            Off = al_car(R),
            R1 = al_cdr(R),
            Kind = al_car(R1),
            R2 = al_cdr(R1),
            Skind = al_car(R2),
            R3 = al_cdr(R2),
            Sname = al_car(R3),
            Addend = al_car(al_cdr(R3)),
            case ((Off < 0) orelse ((Off + 4) > TextSz) orelse (not ((Off band 3) =:= 0))) of
                true -> error(("xa-obj-elf-emit: AArch64 text reloc offset invalid/unaligned: " ++ al_str(Off)));
                false ->
                    Ki = xa_obj_elf_a64_kind_info(Kind),
                    Rtype = al_car(Ki),
                    IsExt = case al_truthy(al_cdr(Ki)) of
                        true ->
                            ((Skind =:= ext) orelse (Skind =:= "ext"));
                        false -> nil
                    end,
                    Lr = case al_truthy(IsExt) of
                        true -> nil;
                        false -> xa_obj_elf_resolve_local_fast(Skind, Sname, LocalM)
                    end,
                    Sidx = case al_truthy(IsExt) of
                        true -> xa_obj_elf_resolve_ext(Sname, ExtIdxM);
                        false -> al_car(Lr)
                    end,
                    Ra = case al_truthy(IsExt) of
                        true -> Addend;
                        false -> (al_cdr(Lr) + Addend)
                    end,
                    _Align = case ((Rtype =:= 286) andalso (not ((Ra band 7) =:= 0))) of
                        true -> error(("xa-obj-elf-emit: misaligned 8B target for a64-ldst64-lo12: " ++ Sname));
                        false -> case ((Rtype =:= 285) andalso (not ((Ra band 3) =:= 0))) of
                            true -> error(("xa-obj-elf-emit: misaligned 4B target for a64-ldst32-lo12: " ++ Sname));
                            false -> case ((Rtype =:= 284) andalso (not ((Ra band 1) =:= 0))) of
                                true -> error(("xa-obj-elf-emit: misaligned 2B target for a64-ldst16-lo12: " ++ Sname));
                                false -> nil
                            end
                        end
                    end,
                    _Chk = xa_obj_elf_chk_pic_addend(Ra, Sname),
                    Flush = (Nblk >= 512),
                    Done1 = case al_truthy(Flush) of
                        true -> xa_obj_elf_close_blk(Blk, Done);
                        false -> Done
                    end,
                    Blk0 = case al_truthy(Flush) of
                        true -> nil;
                        false -> Blk
                    end,
                    Blk1 = [bytes_u64(Ra) | [bytes_u32(Sidx) | [bytes_u32(Rtype) | al_cons(bytes_u64(Off), Blk0)]]],
                    xa_obj_elf_emit_a64_trelocs_fast(
                        al_cdr(Trelocs),
                        TextSz,
                        LocalM,
                        ExtIdxM,
                        Blk1,
                        al_wrap((case al_truthy(Flush) of
                            true -> 0;
                            false -> Nblk
                        end + 1)),
                        Done1
                    )
            end
    end.

%% Fused zero-tuple `.rela.data` emitter writing directly to bounded 512-entry blocks.
% local
xa_obj_elf_emit_drelocs_fast(Drelocs, RtypeS, DataSz, LocalM, ExtIdxM, Blk, Nblk, Done) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> xa_obj_elf_join_done(xa_obj_elf_close_blk(Blk, Done));
        false ->
            R = al_car(Drelocs),
            Off = al_car(R),
            R1 = al_cdr(R),
            Skind = al_car(R1),
            R2 = al_cdr(R1),
            Sname = al_car(R2),
            Addend = al_car(al_cdr(R2)),
            case ((Off < 0) orelse ((Off + 8) > DataSz)) of
                true -> error(("xa-obj-elf-emit: data reloc offset out of bounds: " ++ al_str(Off)));
                false ->
                    IsExt = ((Skind =:= ext) orelse (Skind =:= "ext")),
                    Lr = case al_truthy(IsExt) of
                        true -> nil;
                        false -> xa_obj_elf_resolve_local_fast(Skind, Sname, LocalM)
                    end,
                    Sidx = case al_truthy(IsExt) of
                        true -> xa_obj_elf_resolve_ext(Sname, ExtIdxM);
                        false -> al_car(Lr)
                    end,
                    Ra = case al_truthy(IsExt) of
                        true -> Addend;
                        false -> (al_cdr(Lr) + Addend)
                    end,
                    Flush = (Nblk >= 512),
                    Done1 = case al_truthy(Flush) of
                        true -> xa_obj_elf_close_blk(Blk, Done);
                        false -> Done
                    end,
                    Blk0 = case al_truthy(Flush) of
                        true -> nil;
                        false -> Blk
                    end,
                    Blk1 = [xa_obj_elf_u64_str(Ra) | [bytes_u32(Sidx) | [RtypeS | al_cons(bytes_u64(Off), Blk0)]]],
                    xa_obj_elf_emit_drelocs_fast(
                        al_cdr(Drelocs),
                        RtypeS,
                        DataSz,
                        LocalM,
                        ExtIdxM,
                        Blk1,
                        al_wrap((case al_truthy(Flush) of
                            true -> 0;
                            false -> Nblk
                        end + 1)),
                        Done1
                    )
            end
    end.

%% Emit a standard ELF64 relocatable object (ET_REL) as one flat byte string from an ObjBundle (x86-64 or AArch64).
%% Sections, relocations, symbols, and strings stream into bounded string blocks to avoid per-byte cons OOM on large objects.
xa_obj_elf_emit(Bundle0) ->
    Bundle = xa_obj_prune_bss_bundle(Bundle0),
    Tmeta = xa_obj_elf_tail_meta(Bundle),
    TextSecName = al_nth(0, Tmeta),
    TextAlign = al_nth(1, Tmeta),
    ExplicitSzM = al_nth(2, Tmeta),
    Arch = xa_obj_b_arch(Bundle),
    TextP = xa_obj_b_text(Bundle),
    DataP = xa_obj_b_data(Bundle),
    BssSz = xa_obj_b_bss(Bundle),
    Trelocs = xa_obj_b_trelocs(Bundle),
    Drelocs = xa_obj_b_drelocs(Bundle),
    LocalDefs = xa_obj_b_locals(Bundle),
    GlobalDefs = xa_obj_b_globals(Bundle),
    RawExts = xa_obj_b_exts(Bundle),
    IsX64 = (Arch =:= "x86-64"),
    IsA64 = (Arch =:= "aarch64"),
    EMachine = case al_truthy(IsX64) of
        true -> 62;
        false -> case al_truthy(IsA64) of
            true -> 183;
            false -> error(("xa-obj-elf-emit: unsupported arch " ++ al_str(Arch)))
        end
    end,
    TextStr = xa_obj_elf_payload_str(TextP),
    DataStr = xa_obj_elf_payload_str(DataP),
    TextSz = al_len(TextStr),
    DataSz = al_len(DataStr),
    _ = case ((BssSz < 0) orelse
        (TextSz > 2147483647) orelse
        (DataSz > 2147483647) orelse
        (BssSz > 2147483647)) of
        true -> error("xa-obj-elf-emit: section size exceeds small-PIC 2 GiB limit");
        false -> true
    end,
    ExtSyms = xa_obj_elf_sort_unique_strs(RawExts, nil),
    Gpair = xa_obj_elf_check_globals_fast(GlobalDefs, TextSz, DataSz, BssSz, #{}, nil),
    Gseen = al_car(Gpair),
    Lpair = xa_obj_elf_index_locals_fast(LocalDefs, TextSz, DataSz, BssSz, #{}, al_cdr(Gpair)),
    LocalM = al_car(Lpair),
    _ = xa_obj_elf_check_exts(ExtSyms, Gseen),
    Nxt = xa_obj_elf_next_map(xa_obj_elf_sort_ints(al_cdr(Lpair)), TextSz, #{}),
    Nul = bytes_byte(0),
    Z8 = bytes_u64(0),
    Z4 = bytes_u32(0),
    Sym0Blk = [
        Z8,
        Z8,
        bytes_u32(196611),
        Z4,
        Z8,
        Z8,
        bytes_u32(131075),
        Z4,
        Z8,
        Z8,
        bytes_u32(65539),
        Z4,
        Z8,
        Z8,
        Z4,
        Z4
    ],
    LocR = xa_obj_elf_emit_syms_fast(
        LocalDefs,
        0,
        Gseen,
        Nxt,
        ExplicitSzM,
        true,
        #{},
        1,
        [Nul],
        1,
        nil,
        Sym0Blk,
        4,
        nil,
        0,
        Nul
    ),
    FirstGlobal = al_wrap((4 + al_car(LocR))),
    GlobR = xa_obj_elf_emit_syms_fast(
        GlobalDefs,
        1,
        Gseen,
        Nxt,
        ExplicitSzM,
        nil,
        al_nth(1, LocR),
        al_nth(2, LocR),
        al_nth(3, LocR),
        al_nth(4, LocR),
        al_nth(5, LocR),
        al_nth(6, LocR),
        al_nth(7, LocR),
        al_nth(8, LocR),
        0,
        Nul
    ),
    ExtStart = al_wrap((FirstGlobal + al_car(GlobR))),
    ExtR = xa_obj_elf_emit_exts_fast(
        ExtSyms,
        ExtStart,
        #{},
        al_nth(1, GlobR),
        al_nth(2, GlobR),
        al_nth(3, GlobR),
        al_nth(4, GlobR),
        al_nth(5, GlobR),
        al_nth(6, GlobR),
        al_nth(7, GlobR),
        al_nth(8, GlobR),
        Nul
    ),
    ExtIdxM = al_car(ExtR),
    SymStr = al_car(al_cdr(ExtR)),
    StrStr = al_car(al_cdr(al_cdr(ExtR))),
    StrSz = al_car(al_cdr(al_cdr(al_cdr(ExtR)))),
    SymSz = al_len(SymStr),
    RtStr = case al_truthy(IsX64) of
        true -> xa_obj_elf_emit_x64_trelocs_fast(Trelocs, TextSz, LocalM, ExtIdxM, nil, 0, nil);
        false -> xa_obj_elf_emit_a64_trelocs_fast(Trelocs, TextSz, LocalM, ExtIdxM, nil, 0, nil)
    end,
    RdStr = xa_obj_elf_emit_drelocs_fast(
        Drelocs,
        bytes_u32(
            case al_truthy(IsX64) of
                true -> 1;
                false -> 257
            end
        ),
        DataSz,
        LocalM,
        ExtIdxM,
        nil,
        0,
        nil
    ),
    RtSz = al_len(RtStr),
    RdSz = al_len(RdStr),
    LeafNote = begin
        M = xa_obj_b_leaf_meta(Bundle),
        case (M =:= nil orelse M =:= []) of
            true -> nil;
            false -> xa_obj_leaf_elf_note(M)
        end
    end,
    Shs = xa_obj_elf_build_shstr(TextSecName, (not (LeafNote =:= nil orelse LeafNote =:= []))),
    ShstrStr = al_nth(0, Shs),
    ShstrSz = al_len(ShstrStr),
    _Uchk = case ((FirstGlobal > 4294967295) orelse (ExtStart > 4294967295) orelse (StrSz > 4294967295)) of
        true -> error("xa-obj-elf-emit: symbol/string table exceeds 32-bit ELF limit");
        false -> true
    end,
    _Achk = case (is_number(TextAlign) andalso
        (TextAlign > 0) andalso
        ((TextAlign band al_wrap((TextAlign - 1))) =:= 0)) of
        true -> true;
        false -> error(("xa-obj-elf-emit: text section alignment must be a positive power of two: " ++ al_str(TextAlign)))
    end,
    TextOff = xa_obj_elf_align(64, TextAlign),
    PadEhdr = al_wrap((TextOff - 64)),
    DataOff = xa_obj_elf_align(al_wrap((TextOff + TextSz)), 16),
    PadText = al_wrap((DataOff - al_wrap((TextOff + TextSz)))),
    AfterData = al_wrap((DataOff + DataSz)),
    BssOff = xa_obj_elf_align(AfterData, 16),
    RtOff = xa_obj_elf_align(AfterData, 8),
    PadRt = al_wrap((RtOff - AfterData)),
    RdOff = al_wrap((RtOff + RtSz)),
    SymOff = al_wrap((RdOff + RdSz)),
    StrOff = al_wrap((SymOff + SymSz)),
    ShstrOff = al_wrap((StrOff + StrSz)),
    GnustackOff = al_wrap((ShstrOff + ShstrSz)),
    LeafOff = xa_obj_elf_align(GnustackOff, 4),
    LeafEnd = case (LeafNote =:= nil orelse LeafNote =:= []) of
        true -> GnustackOff;
        false -> al_wrap((LeafOff + al_len(LeafNote)))
    end,
    ShdrOff = xa_obj_elf_align(LeafEnd, 8),
    PadShdr = al_wrap((ShdrOff - LeafEnd)),
    EhdrStr = xa_obj_elf_blist_str_loop(
        lists:reverse(xa_obj_elf_push_ehdr(
            EMachine,
            ShdrOff,
            case (LeafNote =:= nil orelse LeafNote =:= []) of
                true -> 10;
                false -> 11
            end,
            8,
            nil
        )),
        nil,
        0,
        nil
    ),
    ShdrRev = begin
        _Th1 = nil,
        _Th2 = xa_obj_elf_push_shdr(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, _Th1),
        _Th3 = xa_obj_elf_push_shdr(al_nth(1, Shs), 1, 6, 0, TextOff, TextSz, 0, 0, TextAlign, 0, _Th2),
        _Th4 = xa_obj_elf_push_shdr(al_nth(2, Shs), 1, 3, 0, DataOff, DataSz, 0, 0, 16, 0, _Th3),
        _Th5 = xa_obj_elf_push_shdr(al_nth(3, Shs), 8, 3, 0, BssOff, BssSz, 0, 0, 16, 0, _Th4),
        _Th6 = xa_obj_elf_push_shdr(al_nth(4, Shs), 4, 64, 0, RtOff, RtSz, 6, 1, 8, 24, _Th5),
        _Th7 = xa_obj_elf_push_shdr(al_nth(5, Shs), 4, 64, 0, RdOff, RdSz, 6, 2, 8, 24, _Th6),
        _Th8 = xa_obj_elf_push_shdr(al_nth(6, Shs), 2, 0, 0, SymOff, SymSz, 7, FirstGlobal, 8, 24, _Th7),
        _Th9 = xa_obj_elf_push_shdr(al_nth(7, Shs), 3, 0, 0, StrOff, StrSz, 0, 0, 1, 0, _Th8),
        _Th10 = xa_obj_elf_push_shdr(al_nth(8, Shs), 3, 0, 0, ShstrOff, ShstrSz, 0, 0, 1, 0, _Th9),
        _Th11 = xa_obj_elf_push_shdr(al_nth(9, Shs), 1, 0, 0, GnustackOff, 0, 0, 0, 1, 0, _Th10),
        xa_be_leaf_elf_note_shdr(LeafNote, al_nth(10, Shs), LeafOff, _Th11)
    end,
    ShdrStr = xa_obj_elf_blist_str_loop(lists:reverse(ShdrRev), nil, 0, nil),
    bytes_concat(
        [
            EhdrStr,
            xa_obj_elf_zeros_str(PadEhdr),
            TextStr,
            xa_obj_elf_zeros_str(PadText),
            DataStr,
            xa_obj_elf_zeros_str(PadRt),
            RtStr,
            RdStr,
            SymStr,
            StrStr,
            ShstrStr,
            case (LeafNote =:= nil orelse LeafNote =:= []) of
                true -> "";
                false -> xa_obj_elf_zeros_str(al_wrap((LeafOff - GnustackOff)))
            end,
            case (LeafNote =:= nil orelse LeafNote =:= []) of
                true -> "";
                false -> LeafNote
            end,
            xa_obj_elf_zeros_str(PadShdr),
            ShdrStr
        ]
    ).

%% Convert a list of byte integers (0..255) into a list of 1-byte strings for bytes-concat.
xa_obj_bytes_to_strs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_obj_bytes_to_strs(al_cdr(Xs), al_cons(bytes_byte(al_car(Xs)), Acc))
    end.

%% Write a raw object binary string (or byte list, streamed in bounded 4 KiB blocks) directly to disk at path.
% !caps: !fs-rw
xa_obj_write_file(Path, ByteList) ->
    Bin = case is_list(ByteList) of
        true -> ByteList;
        false -> xa_obj_elf_blist_str_loop(ByteList, nil, 0, nil)
    end,
    write_file(Path, Bin).

%% Report whether GPR `r` is a SysV callee-saved register allowed in a framed prologue save list (excluding rbp/rsp).
% local
xa_ffi_cstr_csave_reg_p(R) ->
    case is_number(R) of true -> xa_be_x64_leaf_in_p(R, [3, 12, 13, 14, 15]); false -> nil end.

%% Report whether GPR `r` is volatile or saved by the function's own prologue.
% local
xa_ffi_cstr_reg_ok_p(R, Allowed) ->
    case is_number(R) of
        true ->
            case xa_be_x64_leaf_reg_ok_p(R) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_be_x64_leaf_in_p(R, Allowed)
            end;
        false -> nil
    end.

%% Parse optional counted/NHR frame prologue right after entry label & stripped stack guard.
%% Returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
% local
xa_ffi_cstr_parse_pro_push(Xs, SlotOff, Saved, Pro) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        (al_car(al_car(Xs)) =:= 18) andalso
        al_truthy(xa_ffi_cstr_csave_reg_p(al_nth(1, al_car(Xs))))) of
        true -> xa_ffi_cstr_parse_pro_push(
            al_cdr(Xs),
            al_wrap((SlotOff - 8)),
            al_cons(al_cons(al_nth(1, al_car(Xs)), SlotOff), Saved),
            al_cons(al_car(Xs), Pro)
        );
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 20) andalso
            is_number(al_nth(1, al_car(Xs)))) of
            true -> xa_ffi_cstr_parse_pro_push(al_cdr(Xs), al_wrap((SlotOff - 8)), Saved, al_cons(al_car(Xs), Pro));
            false -> [Xs, Saved, Pro]
        end
    end.

%% Parse optional `sub rsp, imm` and raw callee-saved saves `mov [rbp + neg], reg` at end of prologue.
% local
xa_ffi_cstr_parse_pro_raw(Xs, Saved, Pro) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso
        al_pairp(al_car(Xs)) andalso
        (al_car(al_car(Xs)) =:= 3) andalso
        (al_nth(1, al_car(Xs)) =:= 5) andalso
        is_number(al_nth(2, al_car(Xs))) andalso
        (al_nth(2, al_car(Xs)) < 0) andalso
        al_truthy(xa_ffi_cstr_csave_reg_p(al_nth(3, al_car(Xs))))) of
        true -> xa_ffi_cstr_parse_pro_raw(
            al_cdr(Xs),
            al_cons(al_cons(al_nth(3, al_car(Xs)), al_nth(2, al_car(Xs))), Saved),
            al_cons(al_car(Xs), Pro)
        );
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso
            al_pairp(al_car(Xs)) andalso
            (al_car(al_car(Xs)) =:= 142) andalso
            (al_nth(1, al_car(Xs)) =:= 5) andalso
            is_number(al_nth(2, al_car(Xs))) andalso
            (al_nth(2, al_car(Xs)) < 0)) of
            true -> xa_ffi_cstr_parse_pro_raw(al_cdr(Xs), Saved, al_cons(al_car(Xs), Pro));
            false -> [Xs, Saved, Pro]
        end
    end.

%% Parse optional standard Alien frame prologue from `xs`; returns `(list framed-p saved-pairs pro-ir rest)` or `'fail`.
% local
xa_ffi_cstr_parse_prologue(Xs) ->
    case (not ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) =:= [18, 5]))) of
        true -> [nil, nil, nil, Xs];
        false -> case (not (al_pairp(al_cdr(Xs)) andalso
            (al_nth(1, Xs) =:= [1, 5, 4]) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            al_pairp(al_nth(2, Xs)) andalso
            (al_car(al_nth(2, Xs)) =:= 20))) of
            true -> fail;
            false -> P0 = [al_nth(2, Xs), al_nth(1, Xs), al_nth(0, Xs)],
            P1 = xa_ffi_cstr_parse_pro_push(al_cdr(al_cdr(al_cdr(Xs))), -16, nil, P0),
            R1 = al_nth(0, P1),
            HasSub = ((is_list(R1) andalso R1 =/= []) andalso
                al_pairp(al_car(R1)) andalso
                (al_car(al_car(R1)) =:= 12) andalso
                (al_nth(1, al_car(R1)) =:= 4) andalso
                is_number(al_nth(2, al_car(R1))) andalso
                (al_nth(2, al_car(R1)) > 0) andalso
                (al_nth(2, al_car(R1)) =< 2048)),
            R2 = case al_truthy(HasSub) of
                true -> al_cdr(R1);
                false -> R1
            end,
            Pro2 = case al_truthy(HasSub) of
                true -> al_cons(al_car(R1), al_nth(2, P1));
                false -> al_nth(2, P1)
            end,
            P2 = xa_ffi_cstr_parse_pro_raw(R2, al_nth(1, P1), Pro2),
            [true, lists:reverse(al_nth(1, P2)), lists:reverse(al_nth(2, P2)), al_nth(0, P2)]
        end
    end.

%% Extract just the register numbers from `saved-pairs` `((reg . off) ...)`.
% local
xa_ffi_cstr_saved_regs(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false -> xa_ffi_cstr_saved_regs(al_cdr(Pairs), al_cons(al_car(al_car(Pairs)), Acc))
    end.

%% Check whether a non-entry MIR block unconditionally executes a cold bailout `call`/`jmp` before any other exit.
% local
xa_ffi_cstr_mir_bail_blk_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case al_truthy(xa_be_x64_leaf_stack_chk_p(Xs)) of
            true -> xa_ffi_cstr_mir_bail_blk_p(al_cdr(al_cdr(al_cdr(Xs))));
            false -> case (not al_pairp(al_car(Xs))) of
                true -> nil;
                false -> Op = al_car(al_car(Xs)),
                case ((Op =:= 9) orelse (Op =:= 7)) of
                    true -> xa_ffi_cstr_rt_bail_p(al_nth(1, al_car(Xs)));
                    false -> case ((Op =:= 5) orelse (Op =:= 6) orelse (Op =:= 8) orelse (Op =:= 21)) of
                        true -> nil;
                        false -> xa_ffi_cstr_mir_bail_blk_p(al_cdr(Xs))
                    end
                end
            end
        end
    end.

%% Map MIR call/tail-jump target `tgt` to either a whitelisted `rt_lib_cstr_*` helper or a cloned user label in `cl-map`.
% local
xa_ffi_cstr_map_callee(Tgt, ClMap) ->
    Rt = xa_ffi_cstr_rt_map(Tgt),
    case (not (Rt =:= nil orelse Rt =:= [])) of
        true -> Rt;
        false -> maps:get(Tgt, ClMap, nil)
    end.

%% Report whether flags in `live` are dead starting at `xs` (supporting frame/string loads and calls).
% local
xa_ffi_cstr_flags_dead_p(Xs, Live, Tails, Seen) ->
    case (Live =:= nil orelse Live =:= []) of
        true -> true;
        false -> case ((Xs =:= nil orelse Xs =:= []) orelse (not al_pairp(al_car(Xs)))) of
            true -> nil;
            false -> case ((al_car(al_car(Xs)) =:= 21) orelse (al_car(al_car(Xs)) =:= 9)) of
                true -> true;
                false -> case (al_car(al_car(Xs)) =:= 0) of
                    true -> case maps:is_key(al_nth(1, al_car(Xs)), Seen) of
                        true -> nil;
                        false -> xa_ffi_cstr_flags_dead_p(al_cdr(Xs), Live, Tails, al_put(Seen, al_nth(1, al_car(Xs)), true))
                    end;
                    false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [7, 8])) of
                        true -> Tg = al_nth(1, al_car(Xs)),
                        case maps:is_key(Tg, Seen) of
                            true -> nil;
                            false -> case maps:is_key(Tg, Tails) of
                                true -> xa_ffi_cstr_flags_dead_p(maps:get(Tg, Tails, nil), Live, Tails, al_put(Seen, Tg, true));
                                false -> true
                            end
                        end;
                        false -> case al_truthy(xa_be_x64_leaf_flags_use_p(al_car(Xs))) of
                            true -> nil;
                            false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [2, 3, 15, 18, 19, 20, 38, 40, 142])) of
                                true -> xa_ffi_cstr_flags_dead_p(al_cdr(Xs), Live, Tails, Seen);
                                false -> case al_truthy(xa_be_x64_leaf_in_p(
                                    al_car(al_car(Xs)),
                                    [
                                        1,
                                        4,
                                        10,
                                        11,
                                        12,
                                        13,
                                        14,
                                        16,
                                        22,
                                        23,
                                        24,
                                        25,
                                        26,
                                        27,
                                        28,
                                        31,
                                        32,
                                        33,
                                        34,
                                        35,
                                        36,
                                        37,
                                        51,
                                        191,
                                        56,
                                        57,
                                        58,
                                        61,
                                        62,
                                        67,
                                        69,
                                        77,
                                        78,
                                        79,
                                        80,
                                        83,
                                        86,
                                        87,
                                        88,
                                        89,
                                        90,
                                        91,
                                        92,
                                        94,
                                        152,
                                        168,
                                        184,
                                        185,
                                        189,
                                        195,
                                        137,
                                        183,
                                        138,
                                        207,
                                        139,
                                        141,
                                        145,
                                        148,
                                        163,
                                        262
                                    ]
                                )) of
                                    true -> xa_ffi_cstr_flags_dead_p(
                                        al_cdr(Xs),
                                        xa_be_x64_leaf_minus(Live, xa_be_x64_leaf_flags_def(al_car(Xs)), nil),
                                        Tails,
                                        Seen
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

%% Report whether MIR instruction `ins` may read GPR `r` (supporting memory loads/stores, calls, and frame ops).
% local
xa_ffi_cstr_reads_reg_p(Ins, R) ->
    Op = al_car(Ins),
    case al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            0,
            4,
            5,
            6,
            7,
            8,
            15,
            16,
            19,
            20,
            21,
            51,
            80,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            94,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    )) of
        true -> nil;
        false -> case (Op =:= 9) of
            true -> xa_be_x64_leaf_reg_ok_p(R);
            false -> case ((Op =:= 2) orelse (Op =:= 38)) of
                true -> (al_nth(2, Ins) =:= R);
                false -> case (Op =:= 3) of
                    true -> ((al_nth(1, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                    false -> case ((Op =:= 142) orelse (Op =:= 18)) of
                        true -> (al_nth(1, Ins) =:= R);
                        false -> case (Op =:= 40) of
                            true -> ((al_nth(2, Ins) =:= R) orelse (al_nth(3, Ins) =:= R));
                            false -> xa_be_x64_leaf_reads_reg_p(Ins, R)
                        end
                    end
                end
            end
        end
    end.

%% Report whether MIR instruction `ins` may write GPR `r`.
% local
xa_ffi_cstr_writes_reg_p(Ins, R) ->
    Op = al_car(Ins),
    case al_truthy(xa_be_x64_leaf_in_p(
        Op,
        [
            0,
            3,
            5,
            6,
            7,
            8,
            10,
            13,
            18,
            20,
            21,
            22,
            28,
            51,
            79,
            83,
            86,
            87,
            88,
            89,
            90,
            91,
            92,
            94,
            142,
            152,
            168,
            184,
            185,
            191,
            195,
            262
        ]
    )) of
        true -> nil;
        false -> case (Op =:= 9) of
            true -> xa_be_x64_leaf_reg_ok_p(R);
            false -> case al_truthy(xa_be_x64_leaf_in_p(Op, [76, 140, 145])) of
                true -> (al_nth(2, Ins) =:= R);
                false -> case al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [
                        1,
                        2,
                        4,
                        11,
                        12,
                        14,
                        15,
                        16,
                        19,
                        23,
                        24,
                        25,
                        26,
                        27,
                        29,
                        30,
                        31,
                        32,
                        33,
                        34,
                        35,
                        36,
                        37,
                        38,
                        40,
                        56,
                        57,
                        58,
                        61,
                        62,
                        67,
                        69,
                        77,
                        78,
                        80,
                        137,
                        138,
                        139,
                        141,
                        148,
                        163,
                        183,
                        189,
                        207
                    ]
                )) of
                    true -> (al_nth(1, Ins) =:= R);
                    false -> true
                end
            end
        end
    end.

%% Report whether MIR instruction `ins` unconditionally overwrites GPR `r` without reading `r`.
% local
xa_ffi_cstr_defs_reg_p(Ins, R) ->
    Op = al_car(Ins),
    case (Op =:= 9) of
        true -> case al_truthy(xa_be_x64_leaf_reg_ok_p(R)) of
            true ->
                ((not (R =:= 7)) andalso
                    (not (R =:= 6)) andalso
                    (not (R =:= 2)) andalso
                    (not (R =:= 1)) andalso
                    (not (R =:= 8)) andalso
                    (not (R =:= 9)));
            false -> nil
        end;
        false -> case ((Op =:= 15) orelse (Op =:= 70)) of
            true -> (al_nth(1, Ins) =:= R);
            false -> case ((Op =:= 2) orelse (Op =:= 38)) of
                true -> ((al_nth(1, Ins) =:= R) andalso (not (al_nth(2, Ins) =:= R)));
                false -> case (Op =:= 40) of
                    true -> ((al_nth(1, Ins) =:= R) andalso
                        (not (al_nth(2, Ins) =:= R)) andalso
                        (not (al_nth(3, Ins) =:= R)));
                    false -> xa_be_x64_leaf_pure_def_p(Ins, R)
                end
            end
        end
    end.

%% Worklist check proving GPR `r` is dead on every path in `wl` (fails closed at end-of-stream).
% local
xa_ffi_cstr_reg_dead_wl(Wl, R, Tails, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> true;
        false ->
            Xs = al_car(Wl),
            Rest = al_cdr(Wl),
            case ((Xs =:= nil orelse Xs =:= []) orelse (not al_pairp(al_car(Xs)))) of
                true -> nil;
                false -> case (((R =:= 0) orelse (R =:= 10) orelse (R =:= 11)) andalso
                    al_truthy(xa_ffi_cstr_mir_bail_blk_p(Xs))) of
                    true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                    false -> case (al_car(al_car(Xs)) =:= 21) of
                        true -> case (R =:= 0) of
                            true -> nil;
                            false -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen)
                        end;
                        false -> case (al_car(al_car(Xs)) =:= 9) of
                            true -> case ((R =:= 10) orelse (R =:= 11) orelse (R =:= 0)) of
                                true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                                false -> nil
                            end;
                            false -> case (al_car(al_car(Xs)) =:= 0) of
                                true -> L = al_nth(1, al_car(Xs)),
                                case maps:is_key(L, Seen) of
                                    true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                                    false -> xa_ffi_cstr_reg_dead_wl(al_cons(al_cdr(Xs), Rest), R, Tails, al_put(Seen, L, true))
                                end;
                                false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [7, 8])) of
                                    true -> Tg = al_nth(1, al_car(Xs)),
                                    case maps:is_key(Tg, Seen) of
                                        true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                                        false -> case maps:is_key(Tg, Tails) of
                                            true -> xa_ffi_cstr_reg_dead_wl(al_cons(maps:get(Tg, Tails, nil), Rest), R, Tails, al_put(Seen, Tg, true));
                                            false -> case ((R =:= 0) orelse (R =:= 10) orelse (R =:= 11)) of
                                                true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                                                false -> nil
                                            end
                                        end
                                    end;
                                    false -> case al_truthy(xa_be_x64_leaf_in_p(al_car(al_car(Xs)), [5, 6])) of
                                        true -> Tg_1 = al_nth(2, al_car(Xs)),
                                        Wl1 = al_cons(al_cdr(Xs), Rest),
                                        case maps:is_key(Tg_1, Seen) of
                                            true -> xa_ffi_cstr_reg_dead_wl(Wl1, R, Tails, Seen);
                                            false -> case maps:is_key(Tg_1, Tails) of
                                                true -> xa_ffi_cstr_reg_dead_wl(
                                                    al_cons(maps:get(Tg_1, Tails, nil), Wl1),
                                                    R,
                                                    Tails,
                                                    al_put(Seen, Tg_1, true)
                                                );
                                                false -> nil
                                            end
                                        end;
                                        false -> case al_truthy(xa_ffi_cstr_reads_reg_p(al_car(Xs), R)) of
                                            true -> nil;
                                            false -> case al_truthy(xa_ffi_cstr_defs_reg_p(al_car(Xs), R)) of
                                                true -> xa_ffi_cstr_reg_dead_wl(Rest, R, Tails, Seen);
                                                false -> xa_ffi_cstr_reg_dead_wl(al_cons(al_cdr(Xs), Rest), R, Tails, Seen)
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

%% Prune redundant tag-2 checks (`lea tmp, [reg - 2]; test tmp, 7; jne trap`) at entry for proven `c-str` arg regs.
% local
xa_ffi_cstr_strip_tag2(Xs, Cregs, Tails, Acc) ->
    case ((Cregs =:= nil orelse Cregs =:= []) orelse
        (Xs =:= nil orelse Xs =:= []) orelse
        (not al_pairp(al_car(Xs)))) of
        true -> xa_rev_prepend(Acc, Xs);
        false -> case (al_pairp(al_cdr(Xs)) andalso
            al_pairp(al_cdr(al_cdr(Xs))) andalso
            al_pairp(al_nth(1, Xs)) andalso
            al_pairp(al_nth(2, Xs)) andalso
            (al_car(al_car(Xs)) =:= 14) andalso
            al_truthy(xa_be_x64_leaf_in_p(al_nth(2, al_car(Xs)), Cregs)) andalso
            (al_nth(3, al_car(Xs)) =:= -2) andalso
            (al_car(al_nth(1, Xs)) =:= 13) andalso
            (al_nth(1, al_nth(1, Xs)) =:= al_nth(1, al_car(Xs))) andalso
            (al_nth(2, al_nth(1, Xs)) =:= 7) andalso
            al_truthy(xa_be_x64_leaf_in_p(al_car(al_nth(2, Xs)), [5, 6])) andalso
            (al_nth(1, al_nth(2, Xs)) =:= "ne")) of
            true -> Tmp = al_nth(1, al_car(Xs)),
            Rest = al_cdr(al_cdr(al_cdr(Xs))),
            case ((not al_truthy(xa_be_x64_leaf_in_p(Tmp, Cregs))) andalso
                al_truthy(xa_ffi_cstr_flags_dead_p(Rest, xa_be_x64_leaf_all_flags(), Tails, #{})) andalso
                al_truthy(xa_ffi_cstr_reg_dead_wl([Rest], Tmp, Tails, #{}))) of
                true -> xa_ffi_cstr_strip_tag2(Rest, Cregs, Tails, Acc);
                false -> xa_rev_prepend(Acc, Xs)
            end;
            false -> case (al_car(al_car(Xs)) =:= 1) of
                true -> Dst = al_nth(1, al_car(Xs)),
                Src = al_nth(2, al_car(Xs)),
                Cr1 = xa_be_x64_leaf_drop_reg(Dst, Cregs, nil),
                Cr2 = case al_truthy(xa_be_x64_leaf_in_p(Src, Cregs)) of
                    true -> al_cons(Dst, Cr1);
                    false -> Cr1
                end,
                xa_ffi_cstr_strip_tag2(al_cdr(Xs), Cr2, Tails, al_cons(al_car(Xs), Acc));
                false -> xa_rev_prepend(Acc, Xs)
            end
        end
    end.

%% Check whether a single reachable non-bailout block permits dropping an empty `rbp` frame (no rbp spills, tail calls only).
% local
xa_ffi_cstr_ef_insts_ok_p(Xs, ClMap) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((Op =:= 9) andalso
                (not al_null(xa_ffi_cstr_map_callee(al_nth(1, Ins), ClMap))) andalso
                (is_list(Rest) andalso Rest =/= []) andalso
                (al_car(Rest) =:= [1, 4, 5]) andalso
                al_pairp(al_cdr(Rest)) andalso
                (al_nth(1, Rest) =:= [19, 5]) andalso
                al_pairp(al_cdr(al_cdr(Rest))) andalso
                (al_nth(2, Rest) =:= [21])) of
                true -> true;
                false -> case (Op =:= 9) of
                    true -> nil;
                    false -> case ((Ins =:= [1, 4, 5]) andalso
                        (is_list(Rest) andalso Rest =/= []) andalso
                        (al_car(Rest) =:= [19, 5])) of
                        true -> true;
                        false -> case (((Op =:= 2) andalso (al_nth(2, Ins) =:= 5)) orelse
                            (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, Ins) =:= 5))) of
                            true -> nil;
                            false -> xa_ffi_cstr_ef_insts_ok_p(Rest, ClMap)
                        end
                    end
                end
            end
    end.

%% Check whether all reachable non-bailout blocks of a zero-callee-save framed function allow empty-frame elimination.
% local
xa_ffi_cstr_empty_frame_ok_p(Blks, Seen, BailBm, ClMap) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> true;
        false -> case (al_null(maps:get(al_car(al_car(Blks)), Seen, nil)) orelse
            al_truthy(maps:get(al_car(al_car(Blks)), BailBm, nil))) of
            true -> xa_ffi_cstr_empty_frame_ok_p(al_cdr(Blks), Seen, BailBm, ClMap);
            false -> case al_truthy(xa_ffi_cstr_ef_insts_ok_p(al_cdr(al_car(Blks)), ClMap)) of
                true -> xa_ffi_cstr_empty_frame_ok_p(al_cdr(Blks), Seen, BailBm, ClMap);
                false -> nil
            end
        end
    end.

%% Split entry instructions into `(pre . post)` where `pre` ends at the last straight-line `(2 dst r 6)` before any branch/38/40/write-r.
% local
xa_ffi_cstr_hoist_split(Xs, R, Cur, LastPre, LastPost) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(LastPre, LastPost);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case ((not is_number(Op)) orelse
                al_truthy(xa_be_x64_leaf_in_p(Op, [5, 6, 7, 8, 9, 21, 38, 40])) orelse
                al_truthy(xa_ffi_cstr_writes_reg_p(Ins, R))) of
                true -> al_cons(LastPre, LastPost);
                false -> case ((Op =:= 2) andalso (al_nth(2, Ins) =:= R) andalso (al_nth(3, Ins) =:= 6)) of
                    true -> Cur1 = al_cons(Ins, Cur),
                    xa_ffi_cstr_hoist_split(al_cdr(Xs), R, Cur1, lists:reverse(Cur1), al_cdr(Xs));
                    false -> xa_ffi_cstr_hoist_split(al_cdr(Xs), R, al_cons(Ins, Cur), LastPre, LastPost)
                end
            end
    end.

%% Check whether instructions `xs` use `r` strictly as `base` of `38`/`40` (`disp >= 14`, never written, no calls/ext-tails).
%% Returns `(cons ok-p saw-byte-ld-p)`.
% local
xa_ffi_cstr_hoist_tail_ok(Xs, R, Lm, Saw) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(true, Saw);
        false ->
            Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= 9) of
                true -> [nil];
                false -> case (((Op =:= 7) orelse (Op =:= 8)) andalso (not maps:is_key(al_nth(1, Ins), Lm))) of
                    true -> [nil];
                    false -> case al_truthy(xa_ffi_cstr_writes_reg_p(Ins, R)) of
                        true -> [nil];
                        false -> case ((Op =:= 38) andalso (al_nth(2, Ins) =:= R)) of
                            true -> case (is_number(al_nth(3, Ins)) andalso (al_nth(3, Ins) >= 14)) of
                                true -> xa_ffi_cstr_hoist_tail_ok(al_cdr(Xs), R, Lm, true);
                                false -> [nil]
                            end;
                            false -> case ((Op =:= 40) andalso (al_nth(2, Ins) =:= R)) of
                                true -> Disp = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
                                    true -> al_nth(4, Ins);
                                    false -> 0
                                end,
                                case ((not (al_nth(3, Ins) =:= R)) andalso is_number(Disp) andalso (Disp >= 14)) of
                                    true -> xa_ffi_cstr_hoist_tail_ok(al_cdr(Xs), R, Lm, true);
                                    false -> [nil]
                                end;
                                false -> case al_truthy(xa_ffi_cstr_reads_reg_p(Ins, R)) of
                                    true -> [nil];
                                    false -> xa_ffi_cstr_hoist_tail_ok(al_cdr(Xs), R, Lm, Saw)
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Verify `r` satisfies loop-invariant `c_ptr` hoisting across `post` and every other reachable non-bailout block.
% local
xa_ffi_cstr_hoist_blks_ok(Blks, Seen, BailBm, Entry, R, Lm, Saw) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Saw;
        false -> case al_truthy(begin
            Lbl = al_car(al_car(Blks)),
            case (Lbl =:= Entry) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case al_null(maps:get(Lbl, Seen, nil)) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            maps:get(Lbl, BailBm, nil)
                    end
            end
        end) of
            true -> xa_ffi_cstr_hoist_blks_ok(al_cdr(Blks), Seen, BailBm, Entry, R, Lm, Saw);
            false -> Hr = xa_ffi_cstr_hoist_tail_ok(al_cdr(al_car(Blks)), R, Lm, Saw),
            case (not al_truthy(al_car(Hr))) of
                true -> nil;
                false -> xa_ffi_cstr_hoist_blks_ok(al_cdr(Blks), Seen, BailBm, Entry, R, Lm, al_cdr(Hr))
            end
        end
    end.

%% Find the first arg GPR in `regs` eligible for `mov r, [r + 14]` entry hoisting; returns `(r pre post)` or nil.
% local
xa_ffi_cstr_find_hoist(Regs, EntryXs, Blks, Seen, BailBm, Entry, Lm) ->
    case (Regs =:= nil orelse Regs =:= []) of
        true -> nil;
        false ->
            R = al_car(Regs),
            Sp = xa_ffi_cstr_hoist_split(EntryXs, R, nil, nil, EntryXs),
            Pr = xa_ffi_cstr_hoist_tail_ok(al_cdr(Sp), R, Lm, nil),
            case (al_truthy(al_car(Pr)) andalso
                al_truthy(xa_ffi_cstr_hoist_blks_ok(Blks, Seen, BailBm, Entry, R, Lm, al_cdr(Pr)))) of
                true -> [R, al_car(Sp), al_cdr(Sp)];
                false -> xa_ffi_cstr_find_hoist(al_cdr(Regs), EntryXs, Blks, Seen, BailBm, Entry, Lm)
            end
    end.

%% Check one register-only scalar ALU/compare/shift/cmov/setcc instruction against `allowed` GPRs.
% local
xa_ffi_cstr_alu_ok_p(Ins, Allowed) ->
    Op = case (is_list(Ins) andalso Ins =/= []) of
        true -> al_car(Ins);
        false -> nil
    end,
    case (not is_number(Op)) of
        true -> nil;
        false -> case ((Op =:= 51) orelse (Op =:= 191)) of
            true -> true;
            false -> case al_truthy(xa_be_x64_leaf_in_p(
                Op,
                [1, 14, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163]
            )) of
                true -> case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(1, Ins), Allowed)) of
                    true ->
                        xa_ffi_cstr_reg_ok_p(al_nth(2, Ins), Allowed);
                    false -> nil
                end;
                false -> case al_truthy(xa_be_x64_leaf_in_p(
                    Op,
                    [4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 183, 138, 207, 141]
                )) of
                    true -> xa_ffi_cstr_reg_ok_p(al_nth(1, Ins), Allowed);
                    false -> case (Op =:= 148) of
                        true -> case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(1, Ins), Allowed)) of
                            true ->
                                case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(2, Ins), Allowed)) of
                                    true ->
                                        xa_ffi_cstr_reg_ok_p(al_nth(3, Ins), Allowed);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                        false -> case (Op =:= 76) of
                            true -> case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(2, Ins), Allowed)) of
                                true ->
                                    xa_ffi_cstr_reg_ok_p(al_nth(3, Ins), Allowed);
                                false -> nil
                            end;
                            false -> case (Op =:= 140) of
                                true -> xa_ffi_cstr_reg_ok_p(al_nth(2, Ins), Allowed);
                                false -> case (Op =:= 145) of
                                    true -> case al_truthy(xa_be_x64_leaf_in_p(al_nth(1, Ins), [8, 16, 32])) of
                                        true ->
                                            case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(2, Ins), Allowed)) of
                                                true ->
                                                    xa_ffi_cstr_reg_ok_p(al_nth(3, Ins), Allowed);
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                    false -> case (Op =:= 16) of
                                        true -> case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(1, Ins), Allowed)) of
                                            true ->
                                                (al_nth(2, Ins) =:= "rt_val_t");
                                            false -> nil
                                        end;
                                        false -> case (Op =:= 15) of
                                            true -> case al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(1, Ins), Allowed)) of
                                                true ->
                                                    case is_list(al_nth(2, Ins)) of
                                                        true ->
                                                            case case (al_len(al_nth(2, Ins)) >= 5) of
                                                                true ->
                                                                    string_eq_at(al_nth(2, Ins), 0, "xstr_");
                                                                false -> nil
                                                            end of
                                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                                _ ->
                                                                    case (al_len(al_nth(2, Ins)) >= 7) of
                                                                        true ->
                                                                            string_eq_at(al_nth(2, Ins), 0, "xbx_db_");
                                                                        false -> nil
                                                                    end
                                                            end;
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
                    end
                end
            end
        end
    end.

%% Scan one non-bailout MIR block for reachable successor labels; external tail-jumps and cold bail tails are allowed.
% local
xa_ffi_cstr_mir_succs(Xs, Lm, ClMap, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(Acc, true);
        false -> case al_truthy(xa_ffi_cstr_mir_bail_blk_p(Xs)) of
            true -> [Acc];
            false -> Ins = al_car(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case (Op =:= 21) of
                true -> [Acc];
                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                    true -> Tg = al_nth(1, Ins),
                    case maps:is_key(Tg, Lm) of
                        true -> [al_cons(Tg, Acc)];
                        false -> case (not al_null(xa_ffi_cstr_map_callee(Tg, ClMap))) of
                            true -> [Acc];
                            false -> fail
                        end
                    end;
                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                        true -> case maps:is_key(al_nth(2, Ins), Lm) of
                            true -> xa_ffi_cstr_mir_succs(al_cdr(Xs), Lm, ClMap, al_cons(al_nth(2, Ins), Acc));
                            false -> fail
                        end;
                        false -> xa_ffi_cstr_mir_succs(al_cdr(Xs), Lm, ClMap, Acc)
                    end
                end
            end
        end
    end.

%% Reachability walk over MIR blocks, treating bailout blocks as terminal leaves.
% local
xa_ffi_cstr_mir_reach(Wl, Bm, Nxt, Lm, ClMap, BailBm, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false -> case al_truthy(maps:get(al_car(Wl), Seen, nil)) of
            true -> xa_ffi_cstr_mir_reach(al_cdr(Wl), Bm, Nxt, Lm, ClMap, BailBm, Seen);
            false -> case al_truthy(maps:get(al_car(Wl), BailBm, nil)) of
                true -> xa_ffi_cstr_mir_reach(al_cdr(Wl), Bm, Nxt, Lm, ClMap, BailBm, al_put(Seen, al_car(Wl), true));
                false -> Sr = xa_ffi_cstr_mir_succs(maps:get(al_car(Wl), Bm, nil), Lm, ClMap, nil),
                case (Sr =:= fail) of
                    true -> fail;
                    false -> case (al_truthy(al_cdr(Sr)) andalso (not maps:is_key(al_car(Wl), Nxt))) of
                        true -> fail;
                        false -> xa_ffi_cstr_mir_reach(
                            xa_rev_prepend(
                                al_car(Sr),
                                case al_truthy(al_cdr(Sr)) of
                                    true -> al_cons(maps:get(al_car(Wl), Nxt, nil), al_cdr(Wl));
                                    false -> al_cdr(Wl)
                                end
                            ),
                            Bm,
                            Nxt,
                            Lm,
                            ClMap,
                            BailBm,
                            al_put(Seen, al_car(Wl), true)
                        )
                    end
                end
            end
        end
    end.

%% Mark every non-entry MIR block that unconditionally calls/jumps to a bailout routine.
% local
xa_ffi_cstr_mark_bail_blks(Blks, Entry, Bm) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> Bm;
        false ->
            B = al_car(Blks),
            Lbl = al_car(B),
            xa_ffi_cstr_mark_bail_blks(
                al_cdr(Blks),
                Entry,
                case ((not (Lbl =:= Entry)) andalso al_truthy(xa_ffi_cstr_mir_bail_blk_p(al_cdr(B)))) of
                    true -> al_put(Bm, Lbl, true);
                    false -> Bm
                end
            )
    end.

%% Emit rewritten byte load (`movzx-rm8` when `idx` is nil, `movzx-rx8` when `idx` is a GPR) onto reversed `acc`.
% local
xa_ffi_cstr_emit_byte_ld(Dst, Base, Idx, Disp, OnlyBor, Hreg, Pfx, Cnt, Rest, Tails, Acc) ->
    Nd = al_wrap((Disp - 14)),
    case (is_number(Hreg) andalso (Base =:= Hreg)) of
        true ->
            Ld = case (Idx =:= nil orelse Idx =:= []) of
                true -> [38, Dst, Base, Nd];
                false -> case (Nd =:= 0) of
                    true -> [40, Dst, Base, Idx];
                    false -> [40, Dst, Base, Idx, Nd]
                end
            end,
            [Cnt | al_cons(Ld, Acc)];
        false ->
            Ld_1 = case (Idx =:= nil orelse Idx =:= []) of
                true -> [38, Dst, 11, Nd];
                false -> case (Nd =:= 0) of
                    true -> [40, Dst, 11, Idx];
                    false -> [40, Dst, 11, Idx, Nd]
                end
            end,
            R11Ok = case (Dst =:= 11) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xa_ffi_cstr_reg_dead_wl([Rest], 11, Tails, #{})
            end,
            case (not al_truthy(R11Ok)) of
                true -> fail;
                false -> case al_truthy(OnlyBor) of
                    true -> [al_wrap((Cnt + 1)) | [Ld_1 | al_cons([2, 11, Base, 14], Acc)]];
                    false -> case (not al_truthy(xa_ffi_cstr_flags_dead_p(Rest, xa_be_x64_leaf_all_flags(), Tails, #{}))) of
                        true -> fail;
                        false -> LDn = (Pfx ++ ("bd_" ++ al_str(Cnt))),
                        al_cons(al_wrap((Cnt + 1)), xa_rev_prepend(
    [
        [2, 11, Base, -2],
        [28, 11, 11],
        [2, 11, Base, 14],
        [5, "s", LDn],
        [14, 11, Base, 14],
        [0, LDn],
        Ld_1
    ],
    Acc
))
                    end
                end
            end
    end.

%% Emit one reachable non-bailout MIR block's verified/rewritten instructions onto reversed `acc`.
%% `cfg` is `(lm cl-map allowed framed-p drop-frame only-bor hreg l-bail pfx tails nxt)`. Returns `(acc cnt ub)` or `'fail`.
% local
xa_ffi_cstr_emit_insts(Xs, Fall, Cfg, Cnt, Ub, Dead, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Acc, Cnt, Ub];
        false ->
            Lm = al_nth(0, Cfg),
            ClMap = al_nth(1, Cfg),
            Allowed = al_nth(2, Cfg),
            FramedP = al_nth(3, Cfg),
            DropFr = al_nth(4, Cfg),
            OnlyBor = al_nth(5, Cfg),
            Hreg = al_nth(6, Cfg),
            LBail = al_nth(7, Cfg),
            Pfx = al_nth(8, Cfg),
            Tails = al_nth(9, Cfg),
            Ins = al_car(Xs),
            Rest = al_cdr(Xs),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            case al_truthy(Dead) of
                true -> xa_ffi_cstr_emit_insts(
                    Rest,
                    Fall,
                    Cfg,
                    Cnt,
                    Ub,
                    true,
                    case ((Ins =:= [51]) orelse (Ins =:= [191])) of
                        true -> al_cons(Ins, Acc);
                        false -> Acc
                    end
                );
                false -> case al_truthy(xa_ffi_cstr_mir_bail_blk_p(Xs)) of
                    true -> [al_cons([7, LBail], Acc), Cnt, true];
                    false -> case (al_truthy(DropFr) andalso
                        (Op =:= 9) andalso
                        (is_list(Rest) andalso Rest =/= []) andalso
                        (al_car(Rest) =:= [1, 4, 5]) andalso
                        al_pairp(al_cdr(Rest)) andalso
                        (al_nth(1, Rest) =:= [19, 5]) andalso
                        al_pairp(al_cdr(al_cdr(Rest))) andalso
                        (al_nth(2, Rest) =:= [21])) of
                        true -> Mp = xa_ffi_cstr_map_callee(al_nth(1, Ins), ClMap),
                        case (Mp =:= nil orelse Mp =:= []) of
                            true -> fail;
                            false ->
                                xa_ffi_cstr_emit_insts(
                                    al_cdr(al_cdr(al_cdr(Rest))),
                                    Fall,
                                    Cfg,
                                    Cnt,
                                    Ub,
                                    true,
                                    al_cons([7, Mp], Acc)
                                )
                        end;
                        false -> case (al_truthy(FramedP) andalso
                            (Ins =:= [1, 4, 5]) andalso
                            (is_list(Rest) andalso Rest =/= []) andalso
                            (al_car(Rest) =:= [19, 5]) andalso
                            al_pairp(al_cdr(Rest))) of
                            true -> Ex = al_nth(1, Rest),
                            Eop = case (is_list(Ex) andalso Ex =/= []) of
                                true -> al_car(Ex);
                                false -> nil
                            end,
                            Acc1 = case al_truthy(DropFr) of
                                true -> Acc;
                                false -> [[19, 5] | al_cons([1, 4, 5], Acc)]
                            end,
                            case (Eop =:= 21) of
                                true -> xa_ffi_cstr_emit_insts(al_cdr(al_cdr(Rest)), Fall, Cfg, Cnt, Ub, true, al_cons(Ex, Acc1));
                                false -> case (Eop =:= 7) of
                                    true -> Mp_1 = xa_ffi_cstr_map_callee(al_nth(1, Ex), ClMap),
                                    case (Mp_1 =:= nil orelse Mp_1 =:= []) of
                                        true -> fail;
                                        false -> xa_ffi_cstr_emit_insts(al_cdr(al_cdr(Rest)), Fall, Cfg, Cnt, Ub, true, al_cons([7, Mp_1], Acc1))
                                    end;
                                    false -> fail
                                end
                            end;
                            false -> case ((not al_truthy(FramedP)) andalso (Op =:= 21)) of
                                true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, true, al_cons(Ins, Acc));
                                false -> case ((Op =:= 7) orelse (Op =:= 8)) of
                                    true -> Tg = al_nth(1, Ins),
                                    case maps:is_key(Tg, Lm) of
                                        true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, true, al_cons([7, maps:get(Tg, Lm, nil)], Acc));
                                        false -> case ((not al_truthy(FramedP)) andalso (not al_null(xa_ffi_cstr_map_callee(Tg, ClMap)))) of
                                            true -> xa_ffi_cstr_emit_insts(
                                                Rest,
                                                Fall,
                                                Cfg,
                                                Cnt,
                                                Ub,
                                                true,
                                                al_cons([7, xa_ffi_cstr_map_callee(Tg, ClMap)], Acc)
                                            );
                                            false -> fail
                                        end
                                    end;
                                    false -> case ((Op =:= 5) orelse (Op =:= 6)) of
                                        true -> case (is_list(al_nth(1, Ins)) andalso maps:is_key(al_nth(2, Ins), Lm)) of
                                            true ->
                                                xa_ffi_cstr_emit_insts(
                                                    Rest,
                                                    Fall,
                                                    Cfg,
                                                    Cnt,
                                                    Ub,
                                                    nil,
                                                    al_cons([5, al_nth(1, Ins), maps:get(al_nth(2, Ins), Lm, nil)], Acc)
                                                );
                                            false -> fail
                                        end;
                                        false -> case (al_truthy(FramedP) andalso (not al_truthy(DropFr)) andalso (Op =:= 9)) of
                                            true -> Mp_2 = xa_ffi_cstr_map_callee(al_nth(1, Ins), ClMap),
                                            case (Mp_2 =:= nil orelse Mp_2 =:= []) of
                                                true -> fail;
                                                false ->
                                                    xa_ffi_cstr_emit_insts(
                                                        Rest,
                                                        Fall,
                                                        Cfg,
                                                        Cnt,
                                                        true,
                                                        nil,
                                                        [[5, "e", LBail] | [[10, 0, 15] | al_cons([9, Mp_2], Acc)]]
                                                    )
                                            end;
                                            false -> case (Op =:= 2) of
                                                true -> D = al_nth(1, Ins),
                                                B = al_nth(2, Ins),
                                                Disp = al_nth(3, Ins),
                                                case (al_truthy(xa_ffi_cstr_reg_ok_p(D, Allowed)) andalso
                                                    is_number(Disp) andalso
                                                    ((al_truthy(FramedP) andalso (not al_truthy(DropFr)) andalso (B =:= 5) andalso (Disp < 0)) orelse
                                                        (al_truthy(xa_ffi_cstr_reg_ok_p(B, Allowed)) andalso
                                                            ((Disp =:= 6) orelse ((D =:= B) andalso (B =:= Hreg) andalso (Disp =:= 14)))))) of
                                                    true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, nil, al_cons(Ins, Acc));
                                                    false -> fail
                                                end;
                                                false -> case (Op =:= 3) of
                                                    true -> case (al_truthy(FramedP) andalso
                                                        (not al_truthy(DropFr)) andalso
                                                        (al_nth(1, Ins) =:= 5) andalso
                                                        is_number(al_nth(2, Ins)) andalso
                                                        (al_nth(2, Ins) < 0) andalso
                                                        al_truthy(xa_ffi_cstr_reg_ok_p(al_nth(3, Ins), Allowed))) of
                                                        true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, nil, al_cons(Ins, Acc));
                                                        false -> fail
                                                    end;
                                                    false -> case (Op =:= 142) of
                                                        true -> case (al_truthy(FramedP) andalso
                                                            (not al_truthy(DropFr)) andalso
                                                            (al_nth(1, Ins) =:= 5) andalso
                                                            is_number(al_nth(2, Ins)) andalso
                                                            (al_nth(2, Ins) < 0) andalso
                                                            is_number(al_nth(3, Ins))) of
                                                            true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, nil, al_cons(Ins, Acc));
                                                            false -> fail
                                                        end;
                                                        false -> case (Op =:= 38) of
                                                            true -> D_1 = al_nth(1, Ins),
                                                            B_1 = al_nth(2, Ins),
                                                            Disp_1 = al_nth(3, Ins),
                                                            case (al_truthy(xa_ffi_cstr_reg_ok_p(D_1, Allowed)) andalso
                                                                al_truthy(xa_ffi_cstr_reg_ok_p(B_1, Allowed)) andalso
                                                                (not (B_1 =:= 11)) andalso
                                                                is_number(Disp_1) andalso
                                                                (Disp_1 >= 14)) of
                                                                true ->
                                                                    Br = xa_ffi_cstr_emit_byte_ld(
                                                                        D_1,
                                                                        B_1,
                                                                        nil,
                                                                        Disp_1,
                                                                        OnlyBor,
                                                                        Hreg,
                                                                        Pfx,
                                                                        Cnt,
                                                                        xa_append_fast(Rest, Fall),
                                                                        Tails,
                                                                        Acc
                                                                    ),
                                                                    case (Br =:= fail) of
                                                                        true -> fail;
                                                                        false -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, al_car(Br), Ub, nil, al_cdr(Br))
                                                                    end;
                                                                false -> fail
                                                            end;
                                                            false -> case (Op =:= 40) of
                                                                true -> D_2 = al_nth(1, Ins),
                                                                B_2 = al_nth(2, Ins),
                                                                Ix = al_nth(3, Ins),
                                                                Disp_2 = case al_pairp(al_cdr(al_cdr(al_cdr(al_cdr(Ins))))) of
                                                                    true -> al_nth(4, Ins);
                                                                    false -> 0
                                                                end,
                                                                case (al_truthy(xa_ffi_cstr_reg_ok_p(D_2, Allowed)) andalso
                                                                    al_truthy(xa_ffi_cstr_reg_ok_p(B_2, Allowed)) andalso
                                                                    al_truthy(xa_ffi_cstr_reg_ok_p(Ix, Allowed)) andalso
                                                                    (not (B_2 =:= 11)) andalso
                                                                    (not (Ix =:= 11)) andalso
                                                                    is_number(Disp_2) andalso
                                                                    (Disp_2 >= 14)) of
                                                                    true ->
                                                                        Br_1 = xa_ffi_cstr_emit_byte_ld(
                                                                            D_2,
                                                                            B_2,
                                                                            Ix,
                                                                            Disp_2,
                                                                            OnlyBor,
                                                                            Hreg,
                                                                            Pfx,
                                                                            Cnt,
                                                                            xa_append_fast(Rest, Fall),
                                                                            Tails,
                                                                            Acc
                                                                        ),
                                                                        case (Br_1 =:= fail) of
                                                                            true -> fail;
                                                                            false -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, al_car(Br_1), Ub, nil, al_cdr(Br_1))
                                                                        end;
                                                                    false -> fail
                                                                end;
                                                                false -> case al_truthy(xa_ffi_cstr_alu_ok_p(Ins, Allowed)) of
                                                                    true -> xa_ffi_cstr_emit_insts(Rest, Fall, Cfg, Cnt, Ub, nil, al_cons(Ins, Acc));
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
                    end
                end
            end
    end.

%% Emit all reachable blocks of one cloned MIR function onto reversed `acc`, replacing bailout blocks with `jmp l-bail`.
% local
xa_ffi_cstr_emit_blks(Blks, Seen, BailBm, Cfg, ProIr, Entry, Cnt, Ub, Acc) ->
    case (Blks =:= nil orelse Blks =:= []) of
        true -> [Acc, Ub];
        false -> case al_null(maps:get(al_car(al_car(Blks)), Seen, nil)) of
            true -> xa_ffi_cstr_emit_blks(al_cdr(Blks), Seen, BailBm, Cfg, ProIr, Entry, Cnt, Ub, Acc);
            false -> B = al_car(Blks),
            Lbl = al_car(B),
            Lm = al_nth(0, Cfg),
            LBail = al_nth(7, Cfg),
            Tails = al_nth(9, Cfg),
            Nxt = al_nth(10, Cfg),
            Fall = case maps:is_key(Lbl, Nxt) of
                true -> al_cons([0, maps:get(Lbl, Nxt, nil)], maps:get(maps:get(Lbl, Nxt, nil), Tails, nil));
                false -> nil
            end,
            Acc0 = al_cons([0, maps:get(Lbl, Lm, nil)], Acc),
            Acc1 = case (Lbl =:= Entry) of
                true -> xa_rev_prepend(ProIr, Acc0);
                false -> Acc0
            end,
            case al_truthy(maps:get(Lbl, BailBm, nil)) of
                true ->
                    xa_ffi_cstr_emit_blks(
                        al_cdr(Blks),
                        Seen,
                        BailBm,
                        Cfg,
                        ProIr,
                        Entry,
                        Cnt,
                        true,
                        al_cons([7, LBail], Acc1)
                    );
                false ->
                    R = xa_ffi_cstr_emit_insts(al_cdr(B), Fall, Cfg, Cnt, Ub, nil, Acc1),
                    case (R =:= fail) of
                        true -> fail;
                        false ->
                            xa_ffi_cstr_emit_blks(
                                al_cdr(Blks),
                                Seen,
                                BailBm,
                                Cfg,
                                ProIr,
                                Entry,
                                al_nth(1, R),
                                al_nth(2, R),
                                al_nth(0, R)
                            )
                    end
            end
        end
    end.

%% Append callee-saved restores `(mov r, [rbp + off])` onto reversed `acc`.
% local
xa_ffi_cstr_restore_csaves(Pairs, Acc) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> Acc;
        false ->
            xa_ffi_cstr_restore_csaves(
                al_cdr(Pairs),
                al_cons([2, al_car(al_car(Pairs)), 5, al_cdr(al_car(Pairs))], Acc)
            )
    end.

%% Verify and clone one x86-64 MIR function for the zero-copy `c-str` leaf closure; returns IR list or nil.
xa_ffi_cstr_clone_one(Hlbl, UIr, ClMap, OnlyBor, Cregs, LCl, Pfx) ->
    Ir = xa_norm_insts(UIr),
    Body0 = case ((is_list(Ir) andalso Ir =/= []) andalso (al_car(Ir) =:= [0, Hlbl])) of
        true -> xa_be_x64_leaf_strip_gs224(xa_be_x64_leaf_strip_dbg(al_cdr(Ir), nil), nil);
        false -> fail
    end,
    Lm = case (Body0 =:= fail) of
        true -> fail;
        false -> xa_be_x64_leaf_label_map(Body0, Hlbl, Pfx, #{}, #{})
    end,
    Sd = case (not (Lm =:= fail)) of true -> xa_be_x64_leaf_stack_chk_p(Body0); false -> nil end,
    Body1 = case (Lm =:= fail) of
        true -> fail;
        false -> case al_truthy(Sd) of
            true -> al_cdr(al_cdr(al_cdr(Body0)));
            false -> Body0
        end
    end,
    Tails0 = case (Body1 =:= fail) of
        true -> nil;
        false -> xa_be_x64_leaf_label_tails(Body1, #{})
    end,
    SgOk = case (not al_truthy(Sd)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xa_ffi_cstr_flags_dead_p(Body1, xa_be_x64_leaf_all_flags(), Tails0, #{})) of
                true ->
                    xa_ffi_cstr_reg_dead_wl([Body1], 11, Tails0, #{});
                false -> nil
            end
    end,
    Pro = case ((Body1 =:= fail) orelse
        (not al_truthy(SgOk)) orelse
        al_truthy(xa_be_x64_leaf_refs_p(Body1, Hlbl))) of
        true -> fail;
        false -> xa_ffi_cstr_parse_prologue(Body1)
    end,
    case (Pro =:= fail) of
        true -> nil;
        false ->
            FramedP = al_nth(0, Pro),
            Saved = al_nth(1, Pro),
            ProIr0 = al_nth(2, Pro),
            Rest0 = al_nth(3, Pro),
            Tails1 = xa_be_x64_leaf_label_tails(Rest0, #{}),
            Rest = case (Cregs =:= nil orelse Cregs =:= []) of
                true -> Rest0;
                false -> xa_ffi_cstr_strip_tag2(Rest0, Cregs, Tails1, nil)
            end,
            Allowed = xa_ffi_cstr_saved_regs(Saved, nil),
            Blks0 = xa_be_x64_leaf_split(Rest, Hlbl, nil, nil),
            Bm0 = xa_be_x64_leaf_blk_map(Blks0, #{}),
            Nxt0 = xa_be_x64_leaf_next_map(Blks0, #{}),
            BailBm = xa_ffi_cstr_mark_bail_blks(Blks0, Hlbl, #{}),
            Seen = xa_ffi_cstr_mir_reach([Hlbl], Bm0, Nxt0, Lm, ClMap, BailBm, #{}),
            DropFr = case al_truthy(FramedP) of
                true ->
                    case (Saved =:= nil orelse Saved =:= []) of
                        true ->
                            case (not (Seen =:= fail)) of
                                true ->
                                    xa_ffi_cstr_empty_frame_ok_p(Blks0, Seen, BailBm, ClMap);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end,
            ProIr = case al_truthy(DropFr) of
                true -> nil;
                false -> ProIr0
            end,
            Hoist = case (al_truthy(OnlyBor) andalso (not (Seen =:= fail))) of
                true -> xa_ffi_cstr_find_hoist([7, 6, 2, 1, 8, 9], al_cdr(al_car(Blks0)), Blks0, Seen, BailBm, Hlbl, Lm);
                false -> nil
            end,
            Hreg = case (Hoist =:= nil orelse Hoist =:= []) of
                true -> nil;
                false -> al_nth(0, Hoist)
            end,
            Blks = case (Hoist =:= nil orelse Hoist =:= []) of
                true -> Blks0;
                false -> al_cons(al_cons(Hlbl, xa_append_fast(al_nth(1, Hoist), al_cons([2, Hreg, Hreg, 14], al_nth(2, Hoist)))), al_cdr(Blks0))
            end,
            LBail = (Pfx ++ "bail"),
            Tails = xa_be_x64_leaf_label_tails(Rest, #{}),
            Cfg = [al_put(Lm, Hlbl, LCl), ClMap, Allowed, FramedP, DropFr, OnlyBor, Hreg, LBail, Pfx, Tails, Nxt0],
            Er = case (Seen =:= fail) of
                true -> fail;
                false -> xa_ffi_cstr_emit_blks(Blks, Seen, BailBm, Cfg, ProIr, Hlbl, 0, nil, nil)
            end,
            case (Er =:= fail) of
                true -> nil;
                false ->
                    Racc0 = al_nth(0, Er),
                    Ub = al_nth(1, Er),
                    Racc = case (not al_truthy(Ub)) of
                        true -> Racc0;
                        false ->
                            B0 = [[4, 0, 15] | al_cons([0, LBail], Racc0)],
                            case (al_truthy(FramedP) andalso (not al_truthy(DropFr))) of
                                true -> [[21] | [[19, 5] | al_cons([1, 4, 5], xa_ffi_cstr_restore_csaves(Saved, B0))]];
                                false -> al_cons([21], B0)
                            end
                    end,
                    case al_truthy(xa_be_x64_leaf_ends_p(Racc)) of
                        true -> lists:reverse(Racc);
                        false -> nil
                    end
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

