% [Alien pure view (erlang) | 82 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xa_macho_pack_ver/3, xa_macho_align_up/2, xa_macho_platform_id/1, xa_macho_default_minos/1, xa_macho_sec_ord/1, xa_macho_sec_base/3, xa_macho_push_u8/2, xa_macho_push_u16/2, xa_macho_push_u32/2, xa_macho_push_u64/2, xa_macho_push_zeros/2, xa_macho_push_str_loop/4, xa_macho_push_fixed_str/3, xa_macho_vec_to_list_loop/4, xa_macho_close_blk/2, xa_macho_join_done/1, xa_macho_blist_str_loop/4, xa_macho_bytes_str/1, xa_macho_zeros_str/1, xa_macho_u64_str/1, xa_macho_dedup_strs_loop/3, xa_macho_merge_strs/3, xa_macho_merge_str_runs/2, xa_macho_wrap_runs/2, xa_macho_sort_str_runs/1, xa_macho_sort_dedup_strs/1, xa_macho_merge_relocs/3, xa_macho_merge_reloc_runs/2, xa_macho_sort_reloc_runs/1, xa_macho_relocs_desc_p/2, xa_macho_take_eq_relocs/3, xa_macho_reloc_runs_loop/4, xa_macho_sort_relocs_desc/1, xa_macho_merge_ints_asc/3, xa_macho_merge_int_runs/2, xa_macho_sort_int_runs/1, xa_macho_sort_ints_asc/1, xa_macho_merge_spans_asc/3, xa_macho_merge_span_runs/2, xa_macho_sort_span_runs/1, xa_macho_sort_spans_asc/1, xa_macho_u32_at/2, xa_macho_sext/3, xa_macho_a64_term_p/1, xa_macho_i64v_has_loop/4, xa_macho_i64v_has_p/2, xa_macho_i64v_floor_loop/5, xa_macho_i64v_floor/2, xa_macho_collect_trel_offs/2, xa_macho_adv_ints/2, xa_macho_collect_text_cands/3, xa_macho_add_span/5, xa_macho_scan_word_span/7, xa_macho_scan_spans/10, xa_macho_adv_spans/3, xa_macho_sweep_roots/4, xa_macho_dec_root_idx/3, xa_macho_drain_trels_ge/7, xa_macho_stream_b26_back/16, xa_macho_has_unaligned_text_p/1, xa_macho_analyze_text/5, xa_macho_pos_key/2, xa_macho_scan_sym_defs/5, xa_macho_atom_root_p/4, xa_macho_add_anchors/11, xa_macho_sec_size/2, xa_macho_build_locals/12, xa_macho_build_globals/11, xa_macho_build_exts/5, xa_macho_reloc_word1/5, xa_macho_chk_addend24/2, xa_macho_resolve_target/4, xa_macho_encode_trelocs/5, xa_macho_encode_drelocs/6, xa_macho_build_strtab/4, xa_macho_push_sect64/10, xa_macho_relocs_str_loop/4, xa_macho_nlists_str_loop/4, xa_macho_build_header/24, xa_obj_macho_emit/1]).

%% Pack a major.minor.patch Apple version tuple into LC_BUILD_VERSION u32 format.
xa_macho_pack_ver(Major, Minor, Patch) ->
    (al_wrap(((Major band 65535) bsl 16)) bor (al_wrap(((Minor band 255) bsl 8)) bor (Patch band 255))).

%% Align a non-negative byte offset up to a power-of-two boundary.
xa_macho_align_up(N, Align) ->
    Rem = (N band al_wrap((Align - 1))),
    case (Rem =:= 0) of
        true -> N;
        false -> al_wrap((N + al_wrap((Align - Rem))))
    end.

%% Map an Apple OS string ("darwin", "ios", "ios-sim") to its Mach-O LC_BUILD_VERSION platform id.
xa_macho_platform_id(Os) ->
    case (Os =:= "darwin") of
        true -> 1;
        false -> case (Os =:= "ios") of
            true -> 2;
            false -> case (Os =:= "ios-sim") of
                true -> 7;
                false -> error(("xa-obj-macho-emit: unsupported Apple OS: " ++ al_str(Os)))
            end
        end
    end.

%% Return the default LC_BUILD_VERSION minos value for an Apple OS (14.0.0 macOS, 17.0.0 iOS/iOS-sim).
xa_macho_default_minos(Os) ->
    case (Os =:= "darwin") of
        true -> xa_macho_pack_ver(14, 0, 0);
        false -> xa_macho_pack_ver(17, 0, 0)
    end.

%% Map an ObjBundle section symbol (text, data, bss) to its 1-based Mach-O section ordinal.
xa_macho_sec_ord(Sec) ->
    case (Sec =:= text) of
        true -> 1;
        false -> case (Sec =:= data) of
            true -> 2;
            false -> case (Sec =:= bss) of
                true -> 3;
                false -> error(("xa-obj-macho-emit: invalid section: " ++ al_str(Sec)))
            end
        end
    end.

%% Return the segment-relative virtual address base of a 1-based Mach-O section ordinal.
xa_macho_sec_base(Ord, DataAddr, BssAddr) ->
    case (Ord =:= 1) of
        true -> 0;
        false -> case (Ord =:= 2) of
            true -> DataAddr;
            false -> case (Ord =:= 3) of
                true -> BssAddr;
                false -> error(("xa-obj-macho-emit: invalid section ordinal: " ++ al_str(Ord)))
            end
        end
    end.

%% Push a single unsigned byte onto a reversed byte accumulator.
xa_macho_push_u8(V, Acc) ->
    al_cons((V band 255), Acc).

%% Push a 16-bit little-endian integer onto a reversed byte accumulator.
xa_macho_push_u16(V, Acc) ->
    [((V bsr 8) band 255) | al_cons((V band 255), Acc)].

%% Push a 32-bit little-endian integer onto a reversed byte accumulator.
xa_macho_push_u32(V, Acc) ->
    [((V bsr 24) band 255) | [((V bsr 16) band 255) | [((V bsr 8) band 255) | al_cons((V band 255), Acc)]]].

%% Push a 64-bit little-endian integer onto a reversed byte accumulator (handles negative values via two's complement).
xa_macho_push_u64(V, Acc) ->
    Lo = (V band 4294967295),
    Hi = ((V bsr 32) band 4294967295),
    xa_macho_push_u32(Hi, xa_macho_push_u32(Lo, Acc)).

%% Push `cnt` zero bytes onto a reversed byte accumulator.
xa_macho_push_zeros(Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> Acc;
        false -> xa_macho_push_zeros(al_wrap((Cnt - 1)), al_cons(0, Acc))
    end.

%% Push ASCII characters of string `s` onto a reversed byte accumulator starting at index `i`.
xa_macho_push_str_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> Acc;
        false -> xa_macho_push_str_loop(S, al_wrap((I + 1)), N, al_cons((al_at(S, I) band 255), Acc))
    end.

%% Push a fixed-width NUL-padded ASCII field (e.g. 16-byte segname/sectname) onto a reversed byte accumulator.
xa_macho_push_fixed_str(S, Width, Acc) ->
    N = al_len(S),
    Take = case (N > Width) of
        true -> Width;
        false -> N
    end,
    A1 = xa_macho_push_str_loop(S, 0, Take, Acc),
    xa_macho_push_zeros(al_wrap((Width - Take)), A1).

%% Convert a vector of byte integers into a plain list of byte integers.
xa_macho_vec_to_list_loop(V, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false -> xa_macho_vec_to_list_loop(V, al_wrap((I + 1)), N, al_cons((al_at(V, I) band 255), Acc))
    end.

%% Close a reversed block of small byte strings into one string pushed onto the reversed done list (no-op when empty).
xa_macho_close_blk(Blk, Done) ->
    case (Blk =:= nil orelse Blk =:= []) of
        true -> Done;
        false -> al_cons(bytes_concat(lists:reverse(Blk)), Done)
    end.

%% Join a reversed list of finished chunk strings into one flat string ("" when empty).
xa_macho_join_done(Done) ->
    case (Done =:= nil orelse Done =:= []) of
        true -> "";
        false -> bytes_concat(lists:reverse(Done))
    end.

%% Convert a byte-integer list into a flat string, packing 4 bytes per chunk and closing a 4 KiB block every 1024 chunks
%% so the transient garbage stays bounded and only flat strings stay live (avoids OOM on multi-MB sections).
xa_macho_blist_str_loop(Bs, Blk, Nblk, Done) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> xa_macho_join_done(xa_macho_close_blk(Blk, Done));
        false -> case (Nblk >= 1024) of
            true -> xa_macho_blist_str_loop(Bs, nil, 0, xa_macho_close_blk(Blk, Done));
            false -> case ((not al_null(al_cdr(Bs))) andalso
                (not al_null(al_cdr(al_cdr(Bs)))) andalso
                (not al_null(al_cdr(al_cdr(al_cdr(Bs)))))) of
                true -> W = ((al_car(Bs) band 255) bor (al_wrap(((al_car(al_cdr(Bs)) band 255) bsl 8)) bor (al_wrap(((al_car(al_cdr(al_cdr(Bs))) band 255) bsl 16)) bor al_wrap(((al_car(al_cdr(al_cdr(al_cdr(Bs)))) band 255) bsl 24))))),
                xa_macho_blist_str_loop(
                    al_cdr(al_cdr(al_cdr(al_cdr(Bs)))),
                    al_cons(bytes_u32(W), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                );
                false -> xa_macho_blist_str_loop(
                    al_cdr(Bs),
                    al_cons(bytes_byte((al_car(Bs) band 255)), Blk),
                    al_wrap((Nblk + 1)),
                    Done
                )
            end
        end
    end.

%% Convert raw section bytes (list of ints, vector of ints, or string) into a flat string.
xa_macho_bytes_str(Bs) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> "";
        false -> case is_list(Bs) of
            true -> Bs;
            false -> case (is_tuple(Bs) andalso element(1, Bs) =:= al_vec) of
                true -> xa_macho_blist_str_loop(xa_macho_vec_to_list_loop(Bs, 0, al_len(Bs), nil), nil, 0, nil);
                false -> case (is_list(Bs) andalso Bs =/= []) of
                    true -> xa_macho_blist_str_loop(Bs, nil, 0, nil);
                    false -> error("xa-obj-macho-emit: section bytes must be list, vec, or string")
                end
            end
        end
    end.

%% Return a string of n zero bytes (n is a small alignment pad).
xa_macho_zeros_str(N) ->
    xa_macho_blist_str_loop(xa_macho_push_zeros(N, nil), nil, 0, nil).

%% Return the 8-byte little-endian encoding of a 64-bit value (two's complement for negative addends).
xa_macho_u64_str(V) ->
    case ((V >= -1152921504606846976) andalso (V =< 1152921504606846975)) of
        true -> bytes_u64(V);
        false ->
            U = case (V < 0) of
                true -> (V + 18446744073709551616);
                false -> V
            end,
            Lo = al_mod(U, 4294967296),
            Hi = al_mod(al_div((U - Lo), 4294967296), 4294967296),
            bytes_concat([bytes_u32(Lo), bytes_u32(Hi)])
    end.

%% Apply each ascending .data relocation patch to an already flat payload, copying only the gaps and addends.
% local
xa_macho_patch_data_str(S, Pos, Pats, Acc) ->
    case (Pats =:= nil orelse Pats =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> S;
                false -> bytes_concat(lists:reverse(al_cons(al_sub(S, Pos, al_len(S)), Acc)))
            end;
        false ->
            P = al_car(Pats),
            Off = al_car(P),
            case (Off < Pos) of
                true -> error(("xa-obj-macho-emit: overlapping .data relocations at offset " ++ al_str(Off)));
                false ->
                    xa_macho_patch_data_str(
                        S,
                        al_wrap((Off + 8)),
                        al_cdr(Pats),
                        [xa_macho_u64_str(al_cdr(P)) | al_cons(al_sub(S, Pos, Off), Acc)]
                    )
            end
    end.

%% Deduplicate and sort a list of strings in ascending lexicographic order (insertion/merge helper).
xa_macho_dedup_strs_loop(Xs, Seen, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            S = al_car(Xs),
            case maps:is_key(S, Seen) of
                true -> xa_macho_dedup_strs_loop(al_cdr(Xs), Seen, Acc);
                false -> xa_macho_dedup_strs_loop(al_cdr(Xs), al_put(Seen, S, true), al_cons(S, Acc))
            end
    end.

%% Merge two sorted string lists in ascending order.
xa_macho_merge_strs(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_append_fast(lists:reverse(Acc), A);
            false -> case (xa_str_cmp(al_car(A), al_car(B)) =< 0) of
                true -> xa_macho_merge_strs(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_macho_merge_strs(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Pairwise bottom-up merge pass over a list of sorted string runs.
xa_macho_merge_str_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_macho_merge_str_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_macho_merge_strs(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Wrap each element in a singleton run for bottom-up merge sort.
xa_macho_wrap_runs(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xa_macho_wrap_runs(al_cdr(Xs), al_cons([al_car(Xs)], Acc))
    end.

%% Bottom-up merge-sort driver for string runs.
xa_macho_sort_str_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_macho_sort_str_runs(xa_macho_merge_str_runs(Runs, nil))
        end
    end.

%% Sort and deduplicate a list of symbol name strings deterministically.
xa_macho_sort_dedup_strs(Xs) ->
    xa_macho_sort_str_runs(xa_macho_wrap_runs(xa_macho_dedup_strs_loop(Xs, #{}, nil), nil)).

%% Compare two Mach-O relocation pairs (addr . word1) for strict descending r_address order.
%% When addresses match, preserve original relative order (so ADDEND precedes PAGE21/PAGEOFF12).
xa_macho_merge_relocs(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_append_fast(lists:reverse(Acc), A);
            false -> case (al_car(al_car(A)) >= al_car(al_car(B))) of
                true -> xa_macho_merge_relocs(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_macho_merge_relocs(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Pairwise bottom-up merge pass over sorted relocation runs.
xa_macho_merge_reloc_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_macho_merge_reloc_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_macho_merge_relocs(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Bottom-up merge-sort driver for relocation runs.
xa_macho_sort_reloc_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_macho_sort_reloc_runs(xa_macho_merge_reloc_runs(Runs, nil))
        end
    end.

%% Return true when relocation pairs (r_address . r_word1) are already in non-increasing r_address order.
xa_macho_relocs_desc_p(Xs, PrevK) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case (al_car(al_car(Xs)) > PrevK) of
            true -> nil;
            false -> xa_macho_relocs_desc_p(al_cdr(Xs), al_car(al_car(Xs)))
        end
    end.

%% Take all leading relocation entries whose r_address equals k, preserving their original relative order.
xa_macho_take_eq_relocs(Xs, K, Acc) ->
    case ((not (Xs =:= nil orelse Xs =:= [])) andalso (al_car(al_car(Xs)) =:= K)) of
        true -> xa_macho_take_eq_relocs(al_cdr(Xs), K, al_cons(al_car(Xs), Acc));
        false -> al_cons(lists:reverse(Acc), Xs)
    end.

%% Split relocation entries into maximal stable descending runs (one linear pass on ascending compiler output).
xa_macho_reloc_runs_loop(Xs, PrevK, CurRun, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRun =:= nil orelse CurRun =:= []) of
    true -> Runs;
    false -> al_cons(CurRun, Runs)
end);
        false ->
            K = al_car(al_car(Xs)),
            Gr = xa_macho_take_eq_relocs(Xs, K, nil),
            Grp = al_car(Gr),
            Rest = al_cdr(Gr),
            case (CurRun =:= nil orelse CurRun =:= []) of
                true -> xa_macho_reloc_runs_loop(Rest, K, Grp, Runs);
                false -> case (K > PrevK) of
                    true -> xa_macho_reloc_runs_loop(Rest, K, xa_append_fast(Grp, CurRun), Runs);
                    false -> xa_macho_reloc_runs_loop(Rest, K, Grp, al_cons(CurRun, Runs))
                end
            end
    end.

%% Sort relocation entries (list of (r_address . r_word1)) in descending r_address order,
%% preserving ADDEND-before-target ordering at identical r_address.
xa_macho_sort_relocs_desc(Rels) ->
    case ((Rels =:= nil orelse Rels =:= []) orelse al_null(al_cdr(Rels))) of
        true -> Rels;
        false -> case al_truthy(xa_macho_relocs_desc_p(al_cdr(Rels), al_car(al_car(Rels)))) of
            true -> Rels;
            false -> xa_macho_sort_reloc_runs(xa_macho_reloc_runs_loop(Rels, 0, nil, nil))
        end
    end.

%% Merge two ascending integer lists, dropping duplicates.
xa_macho_merge_ints_asc(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_append_fast(lists:reverse(Acc), A);
            false -> case (al_car(A) < al_car(B)) of
                true -> xa_macho_merge_ints_asc(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> case (al_car(A) > al_car(B)) of
                    true -> xa_macho_merge_ints_asc(A, al_cdr(B), al_cons(al_car(B), Acc));
                    false -> xa_macho_merge_ints_asc(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc))
                end
            end
        end
    end.

%% Pairwise bottom-up merge pass over ascending integer runs.
xa_macho_merge_int_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_macho_merge_int_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_macho_merge_ints_asc(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Bottom-up merge-sort driver for ascending deduplicated integer lists.
xa_macho_sort_int_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_macho_sort_int_runs(xa_macho_merge_int_runs(Runs, nil))
        end
    end.

%% Sort and deduplicate a list of non-negative integers in strictly ascending order.
xa_macho_sort_ints_asc(Xs) ->
    xa_macho_sort_int_runs(xa_macho_wrap_runs(Xs, nil)).

%% Merge two lists of (lo . hi) span pairs sorted ascending by lo.
xa_macho_merge_spans_asc(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xa_append_fast(lists:reverse(Acc), B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xa_append_fast(lists:reverse(Acc), A);
            false -> case (al_car(al_car(A)) =< al_car(al_car(B))) of
                true -> xa_macho_merge_spans_asc(al_cdr(A), B, al_cons(al_car(A), Acc));
                false -> xa_macho_merge_spans_asc(A, al_cdr(B), al_cons(al_car(B), Acc))
            end
        end
    end.

%% Pairwise bottom-up merge pass over sorted span runs.
xa_macho_merge_span_runs(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xa_macho_merge_span_runs(
                al_cdr(al_cdr(Runs)),
                al_cons(xa_macho_merge_spans_asc(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Bottom-up merge-sort driver for span runs.
xa_macho_sort_span_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xa_macho_sort_span_runs(xa_macho_merge_span_runs(Runs, nil))
        end
    end.

%% Sort (lo . hi) span pairs in ascending order of lo.
xa_macho_sort_spans_asc(Xs) ->
    xa_macho_sort_span_runs(xa_macho_wrap_runs(Xs, nil)).

%% Read a little-endian unsigned 32-bit word from flat byte string s at offset off.
xa_macho_u32_at(S, Off) ->
    ((al_at(S, Off) band 255) bor (al_wrap(((al_at(S, al_wrap((Off + 1))) band 255) bsl 8)) bor (al_wrap(((al_at(S, al_wrap((Off + 2))) band 255) bsl 16)) bor al_wrap(((al_at(S, al_wrap((Off + 3))) band 255) bsl 24))))).

%% Sign-extend an unsigned bitfield v given sign-bit = 2^(bits-1) and mod-val = 2^bits.
xa_macho_sext(V, SignBit, ModVal) ->
    case (V >= SignBit) of
        true -> al_wrap((V - ModVal));
        false -> V
    end.

%% Return true if AArch64 instruction word w cannot fall through (zero pad, RET, B, BR, BRK).
xa_macho_a64_term_p(W) ->
    ((W =:= 0) orelse
        ((W band 4294966303) =:= 3596550144) orelse
        ((W band 4227858432) =:= 335544320) orelse
        ((W band 4294966303) =:= 3592355840) orelse
        ((W band 4292870175) =:= 3558866944)).

%% Binary search loop for exact integer x in strictly ascending i64-vec v over inclusive [lo, hi].
xa_macho_i64v_has_loop(V, X, Lo, Hi) ->
    case (Lo > Hi) of
        true -> nil;
        false ->
            Mid = (al_wrap((Lo + Hi)) bsr 1),
            Mv = al_at(V, Mid),
            case (Mv =:= X) of
                true -> true;
                false -> case (Mv < X) of
                    true -> xa_macho_i64v_has_loop(V, X, al_wrap((Mid + 1)), Hi);
                    false -> xa_macho_i64v_has_loop(V, X, Lo, al_wrap((Mid - 1)))
                end
            end
    end.

%% Return true if strictly ascending i64-vec v contains integer x.
xa_macho_i64v_has_p(V, X) ->
    N = al_len(V),
    case (N =< 0) of
        true -> nil;
        false -> xa_macho_i64v_has_loop(V, X, 0, al_wrap((N - 1)))
    end.

%% Binary search loop for the largest element <= x in strictly ascending i64-vec v, or best if none.
xa_macho_i64v_floor_loop(V, X, Lo, Hi, Best) ->
    case (Lo > Hi) of
        true -> Best;
        false ->
            Mid = (al_wrap((Lo + Hi)) bsr 1),
            Mv = al_at(V, Mid),
            case (Mv =< X) of
                true -> xa_macho_i64v_floor_loop(V, X, al_wrap((Mid + 1)), Hi, Mv);
                false -> xa_macho_i64v_floor_loop(V, X, Lo, al_wrap((Mid - 1)), Best)
            end
    end.

%% Return the largest element <= x in strictly ascending i64-vec v, or -1 if v is empty or all elements > x.
xa_macho_i64v_floor(V, X) ->
    N = al_len(V),
    case (N =< 0) of
        true -> -1;
        false -> xa_macho_i64v_floor_loop(V, X, 0, al_wrap((N - 1)), -1)
    end.

%% Collect all explicit .text relocation byte offsets into a list.
xa_macho_collect_trel_offs(Trelocs, Acc) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> Acc;
        false -> xa_macho_collect_trel_offs(al_cdr(Trelocs), al_cons(xa_obj_tr_off(al_car(Trelocs)), Acc))
    end.

%% Advance sorted ascending integer list xs past any elements strictly less than pos.
xa_macho_adv_ints(Xs, Pos) ->
    case ((is_list(Xs) andalso Xs =/= []) andalso (al_car(Xs) < Pos)) of
        true -> xa_macho_adv_ints(al_cdr(Xs), Pos);
        false -> Xs
    end.

%% Collect offsets in [0, text-sz) for all text-section symbols in defs.
xa_macho_collect_text_cands(Defs, TextSz, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            D = al_car(Defs),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            case ((Sec =:= text) andalso (Off >= 0) andalso (Off < TextSz)) of
                true -> xa_macho_collect_text_cands(al_cdr(Defs), TextSz, al_cons(Off, Acc));
                false -> xa_macho_collect_text_cands(al_cdr(Defs), TextSz, Acc)
            end
    end.

%% Record a non-relocatable branch span [min(pos,tgt), max(pos,tgt)] when it crosses [cur-start, cur-next).
xa_macho_add_span(Pos, Tgt, CurStart, CurNext, Spans) ->
    Lo = case (Pos < Tgt) of
        true -> Pos;
        false -> Tgt
    end,
    Hi = case (Pos > Tgt) of
        true -> Pos;
        false -> Tgt
    end,
    case ((Lo < Hi) andalso ((Lo < CurStart) orelse (Hi >= CurNext))) of
        true ->
            case ((is_list(Spans) andalso Spans =/= []) andalso
                (al_car(al_car(Spans)) =< Lo) andalso
                (Hi =< al_cdr(al_car(Spans)))) of
                true -> Spans;
                false -> al_cons(al_cons(Lo, Hi), Spans)
            end;
        false -> Spans
    end.

%% Decode a non-relocated AArch64 instruction at pos without allocating and record any cross-candidate merge span.
xa_macho_scan_word_span(W, Pos, End, CurStart, CurNext, CandsVec, Spans) ->
    Op6 = (W band 4227858432),
    case ((Op6 =:= 335544320) orelse (Op6 =:= 2483027968)) of
        true -> Tgt = al_wrap((Pos + al_wrap((xa_macho_sext((W band 67108863), 33554432, 67108864) * 4)))),
        case ((Tgt >= 0) andalso (Tgt < End) andalso (not al_truthy(xa_macho_i64v_has_p(CandsVec, Tgt)))) of
            true -> xa_macho_add_span(Pos, Tgt, CurStart, CurNext, Spans);
            false -> Spans
        end;
        false -> case (((W band 4278190080) =:= 1409286144) orelse
            ((W band 2113929216) =:= 872415232) orelse
            ((W band 989855744) =:= 402653184)) of
            true -> Tgt_1 = al_wrap((Pos + al_wrap((xa_macho_sext(((W bsr 5) band 524287), 262144, 524288) * 4)))),
            case ((Tgt_1 >= 0) andalso (Tgt_1 < End)) of
                true -> xa_macho_add_span(Pos, Tgt_1, CurStart, CurNext, Spans);
                false -> Spans
            end;
            false -> case ((W band 2113929216) =:= 905969664) of
                true -> Tgt_2 = al_wrap((Pos + al_wrap((xa_macho_sext(((W bsr 5) band 16383), 8192, 16384) * 4)))),
                case ((Tgt_2 >= 0) andalso (Tgt_2 < End)) of
                    true -> xa_macho_add_span(Pos, Tgt_2, CurStart, CurNext, Spans);
                    false -> Spans
                end;
                false -> case ((W band 2667577344) =:= 268435456) of
                    true -> Imm21 = (al_wrap((((W bsr 5) band 524287) bsl 2)) bor ((W bsr 29) band 3)),
                    Tgt_3 = al_wrap((Pos + xa_macho_sext(Imm21, 1048576, 2097152))),
                    case ((Tgt_3 >= 0) andalso (Tgt_3 < End)) of
                        true -> xa_macho_add_span(Pos, Tgt_3, CurStart, CurNext, Spans);
                        false -> Spans
                    end;
                    false -> Spans
                end
            end
        end
    end.

%% Scan __TEXT,__text in Pass 1 to collect fall-through and cross-candidate non-relocatable merge spans.
xa_macho_scan_spans(S, Pos, End, RemCands, CurStart, CurNext, RemTrels, CandsVec, PrevW, Spans) ->
    case (al_wrap((Pos + 4)) > End) of
        true -> Spans;
        false ->
            HitCand = ((is_list(RemCands) andalso RemCands =/= []) andalso (Pos =:= al_car(RemCands))),
            Spans0 = case (al_truthy(HitCand) andalso (Pos > 0) andalso (not al_truthy(xa_macho_a64_term_p(PrevW)))) of
                true -> al_cons(al_cons(al_wrap((Pos - 4)), Pos), Spans);
                false -> Spans
            end,
            CurStart1 = case al_truthy(HitCand) of
                true -> al_car(RemCands);
                false -> CurStart
            end,
            Rem1 = case al_truthy(HitCand) of
                true -> al_cdr(RemCands);
                false -> RemCands
            end,
            CurNext1 = case al_truthy(HitCand) of
                true ->
                    case (is_list(Rem1) andalso Rem1 =/= []) of
                        true -> al_car(Rem1);
                        false -> End
                    end;
                false -> CurNext
            end,
            RemTr1 = xa_macho_adv_ints(RemTrels, Pos),
            HasTrel = ((is_list(RemTr1) andalso RemTr1 =/= []) andalso (al_car(RemTr1) =:= Pos)),
            RemTr2 = case al_truthy(HasTrel) of
                true -> al_cdr(RemTr1);
                false -> RemTr1
            end,
            W = xa_macho_u32_at(S, Pos),
            Spans1 = case al_truthy(HasTrel) of
                true -> Spans0;
                false -> xa_macho_scan_word_span(W, Pos, End, CurStart1, CurNext1, CandsVec, Spans0)
            end,
            xa_macho_scan_spans(
                S,
                al_wrap((Pos + 4)),
                End,
                Rem1,
                CurStart1,
                CurNext1,
                RemTr2,
                CandsVec,
                W,
                Spans1
            )
    end.

%% Advance sorted spans whose lo < c and return (remaining-spans . updated-max-hi).
xa_macho_adv_spans(Spans, C, MaxHi) ->
    case ((is_list(Spans) andalso Spans =/= []) andalso (al_car(al_car(Spans)) < C)) of
        true ->
            Hi = al_cdr(al_car(Spans)),
            xa_macho_adv_spans(
                al_cdr(Spans),
                C,
                case (Hi > MaxHi) of
                    true -> Hi;
                    false -> MaxHi
                end
            );
        false -> al_cons(Spans, MaxHi)
    end.

%% Sweep sorted candidate offsets against sorted merge spans to produce ascending atom root offsets.
xa_macho_sweep_roots(Cands, Spans, MaxHi, RootsAcc) ->
    case (Cands =:= nil orelse Cands =:= []) of
        true -> lists:reverse(RootsAcc);
        false ->
            C = al_car(Cands),
            Adv = xa_macho_adv_spans(Spans, C, MaxHi),
            Sp1 = al_car(Adv),
            Mh1 = al_cdr(Adv),
            case ((C =:= 0) orelse (C > Mh1)) of
                true -> xa_macho_sweep_roots(al_cdr(Cands), Sp1, Mh1, al_cons(C, RootsAcc));
                false -> xa_macho_sweep_roots(al_cdr(Cands), Sp1, Mh1, RootsAcc)
            end
    end.

%% Decrement root index idx in strictly ascending roots-vec so roots-vec[idx] is the owning root for pos.
xa_macho_dec_root_idx(RootsVec, Idx, Pos) ->
    case ((Idx > 0) andalso (al_at(RootsVec, Idx) > Pos)) of
        true -> xa_macho_dec_root_idx(RootsVec, al_wrap((Idx - 1)), Pos);
        false -> Idx
    end.

%% Emit all descending relocations in rem-tr with r_address >= pos into bounded 512-entry string blocks.
xa_macho_drain_trels_ge(RemTr, Pos, HasEq, NTrel, Rblk, Rnblk, Rdone) ->
    case ((RemTr =:= nil orelse RemTr =:= []) orelse (al_car(al_car(RemTr)) < Pos)) of
        true -> [RemTr, HasEq, NTrel, Rblk, Rnblk, Rdone];
        false -> case (Rnblk >= 512) of
            true -> xa_macho_drain_trels_ge(RemTr, Pos, HasEq, NTrel, nil, 0, xa_macho_close_blk(Rblk, Rdone));
            false -> R = al_car(RemTr),
            Ra = al_car(R),
            Rblk1 = [bytes_u32((al_cdr(R) band 4294967295)) | al_cons(bytes_u32((Ra band 4294967295)), Rblk)],
            xa_macho_drain_trels_ge(
                al_cdr(RemTr),
                Pos,
                case HasEq of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> (Ra =:= Pos) end,
                al_wrap((NTrel + 1)),
                Rblk1,
                al_wrap((Rnblk + 1)),
                Rdone
            )
        end
    end.

%% Flush an ascending-order text patch block onto the ascending-order done list when non-empty.
% local
xa_macho_close_tblk(Tblk, Tdone) ->
    case (Tblk =:= nil orelse Tblk =:= []) of
        true -> Tdone;
        false -> al_cons(bytes_concat(Tblk), Tdone)
    end.

%% Stream __TEXT,__text backwards in Pass 2 (when >1 atom root), patching cross-atom B/BL words and merging
%% BRANCH26 relocations directly with descending trel-base into flat string chunks (zero intermediate reloc/patch lists).
xa_macho_stream_b26_back(S, Pos, End, RemTr, RootsVec, Ridx, CandsVec, OffSym, NextEnd, Tblk, Tnblk, Tdone, NTrel, Rblk, Rnblk, Rdone) ->
    case (Pos < 0) of
        true ->
            Dr = xa_macho_drain_trels_ge(RemTr, -1, nil, NTrel, Rblk, Rnblk, Rdone),
            Nt1 = al_nth(2, Dr),
            TrelStr = xa_macho_join_done(xa_macho_close_blk(al_nth(3, Dr), al_nth(5, Dr))),
            TextStr2 = case (NextEnd =:= End) of
                true -> S;
                false -> bytes_concat(xa_macho_close_tblk(al_cons(al_sub(S, 0, NextEnd), Tblk), Tdone))
            end,
            [TextStr2, Nt1, TrelStr];
        false ->
            Dr_1 = xa_macho_drain_trels_ge(RemTr, Pos, nil, NTrel, Rblk, Rnblk, Rdone),
            RemTr1 = al_nth(0, Dr_1),
            HasTrel = al_nth(1, Dr_1),
            Nt1_1 = al_nth(2, Dr_1),
            Rblk1 = al_nth(3, Dr_1),
            Rnblk1 = al_nth(4, Dr_1),
            Rdone1 = al_nth(5, Dr_1),
            Ridx1 = xa_macho_dec_root_idx(RootsVec, Ridx, Pos),
            case al_truthy(HasTrel) of
                true ->
                    xa_macho_stream_b26_back(
                        S,
                        al_wrap((Pos - 4)),
                        End,
                        RemTr1,
                        RootsVec,
                        Ridx1,
                        CandsVec,
                        OffSym,
                        NextEnd,
                        Tblk,
                        Tnblk,
                        Tdone,
                        Nt1_1,
                        Rblk1,
                        Rnblk1,
                        Rdone1
                    );
                false ->
                    W = xa_macho_u32_at(S, Pos),
                    Op6 = (W band 4227858432),
                    case ((Op6 =:= 335544320) orelse (Op6 =:= 2483027968)) of
                        true ->
                            Tgt = al_wrap((Pos + al_wrap((xa_macho_sext((W band 67108863), 33554432, 67108864) * 4)))),
                            case ((Tgt >= 0) andalso (Tgt < End) andalso al_truthy(xa_macho_i64v_has_p(CandsVec, Tgt))) of
                                true ->
                                    SrcRoot = al_at(RootsVec, Ridx1),
                                    DstRoot = xa_macho_i64v_floor(RootsVec, Tgt),
                                    case ((DstRoot < 0) orelse (SrcRoot =:= DstRoot)) of
                                        true ->
                                            xa_macho_stream_b26_back(
                                                S,
                                                al_wrap((Pos - 4)),
                                                End,
                                                RemTr1,
                                                RootsVec,
                                                Ridx1,
                                                CandsVec,
                                                OffSym,
                                                NextEnd,
                                                Tblk,
                                                Tnblk,
                                                Tdone,
                                                Nt1_1,
                                                Rblk1,
                                                Rnblk1,
                                                Rdone1
                                            );
                                        false ->
                                            Sidx = maps:get(Tgt, OffSym, nil),
                                            W0 = case (Op6 =:= 2483027968) of
                                                true -> 2483027968;
                                                false -> 335544320
                                            end,
                                            W1 = xa_macho_reloc_word1(Sidx, 1, 2, 1, 2),
                                            Tdone1 = case (Tnblk >= 1024) of
                                                true -> xa_macho_close_tblk(Tblk, Tdone);
                                                false -> Tdone
                                            end,
                                            Tblk0 = case (Tnblk >= 1024) of
                                                true -> nil;
                                                false -> Tblk
                                            end,
                                            Tnblk0 = case (Tnblk >= 1024) of
                                                true -> 0;
                                                false -> Tnblk
                                            end,
                                            Tblk1 = [bytes_u32(W0) | al_cons(al_sub(S, al_wrap((Pos + 4)), NextEnd), Tblk0)],
                                            Rdone2 = case (Rnblk1 >= 512) of
                                                true -> xa_macho_close_blk(Rblk1, Rdone1);
                                                false -> Rdone1
                                            end,
                                            Rblk0 = case (Rnblk1 >= 512) of
                                                true -> nil;
                                                false -> Rblk1
                                            end,
                                            Rnblk0 = case (Rnblk1 >= 512) of
                                                true -> 0;
                                                false -> Rnblk1
                                            end,
                                            Rblk2 = [bytes_u32((W1 band 4294967295)) | al_cons(bytes_u32((Pos band 4294967295)), Rblk0)],
                                            xa_macho_stream_b26_back(
                                                S,
                                                al_wrap((Pos - 4)),
                                                End,
                                                RemTr1,
                                                RootsVec,
                                                Ridx1,
                                                CandsVec,
                                                OffSym,
                                                Pos,
                                                Tblk1,
                                                al_wrap((Tnblk0 + 1)),
                                                Tdone1,
                                                al_wrap((Nt1_1 + 1)),
                                                Rblk2,
                                                al_wrap((Rnblk0 + 1)),
                                                Rdone2
                                            )
                                    end;
                                false ->
                                    xa_macho_stream_b26_back(
                                        S,
                                        al_wrap((Pos - 4)),
                                        End,
                                        RemTr1,
                                        RootsVec,
                                        Ridx1,
                                        CandsVec,
                                        OffSym,
                                        NextEnd,
                                        Tblk,
                                        Tnblk,
                                        Tdone,
                                        Nt1_1,
                                        Rblk1,
                                        Rnblk1,
                                        Rdone1
                                    )
                            end;
                        false ->
                            xa_macho_stream_b26_back(
                                S,
                                al_wrap((Pos - 4)),
                                End,
                                RemTr1,
                                RootsVec,
                                Ridx1,
                                CandsVec,
                                OffSym,
                                NextEnd,
                                Tblk,
                                Tnblk,
                                Tdone,
                                Nt1_1,
                                Rblk1,
                                Rnblk1,
                                Rdone1
                            )
                    end
            end
    end.

%% Return true if any text-section symbol definition has a non-4-byte-aligned offset.
xa_macho_has_unaligned_text_p(Defs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case ((xa_obj_sym_sec(al_car(Defs)) =:= text) andalso
            (not ((xa_obj_sym_off(al_car(Defs)) band 3) =:= 0))) of
            true -> true;
            false -> xa_macho_has_unaligned_text_p(al_cdr(Defs))
        end
    end.

%% Analyze __TEXT,__text to compute safe MH_SUBSECTIONS_VIA_SYMBOLS atom roots as flat i64-vecs (zero HAMT churn).
%% Fails closed to root 0 only (with no BRANCH26 synthesis) if __text size or any text symbol is not 4-byte aligned.
xa_macho_analyze_text(TextStr, TextSz, Locals, Globals, Trelocs) ->
    case (TextSz =< 0) of
        true -> al_cons(al_vec(nil), al_vec(nil));
        false -> case ((not ((TextSz band 3) =:= 0)) orelse
            al_truthy(xa_macho_has_unaligned_text_p(Locals)) orelse
            al_truthy(xa_macho_has_unaligned_text_p(Globals))) of
            true -> al_cons(al_vec([0]), al_vec(nil));
            false -> C0 = xa_macho_collect_text_cands(Locals, TextSz, xa_macho_collect_text_cands(Globals, TextSz, [0])),
            Cands = xa_macho_sort_ints_asc(C0),
            CandsVec = al_vec(Cands),
            TrelOffs = xa_macho_sort_ints_asc(xa_macho_collect_trel_offs(Trelocs, nil)),
            CNext = case al_pairp(al_cdr(Cands)) of
                true -> al_car(al_cdr(Cands));
                false -> TextSz
            end,
            Spans0 = xa_macho_scan_spans(TextStr, 0, TextSz, al_cdr(Cands), 0, CNext, TrelOffs, CandsVec, 0, nil),
            Spans = xa_macho_sort_spans_asc(Spans0),
            Roots = xa_macho_sweep_roots(Cands, Spans, -1, nil),
            al_cons(al_vec(Roots), CandsVec)
        end
    end.

%% Encode a (section-ordinal, section-offset) pair into a unique non-negative integer key.
xa_macho_pos_key(Ord, Off) ->
    al_wrap((al_wrap((Off bsl 2)) + Ord)).

%% Scan symbol definitions to record which sections have symbols, whether offset 0 is defined, and global positions.
xa_macho_scan_sym_defs(Defs, IsGlob, Gpos, HasSym, HasZero) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> [Gpos, HasSym, HasZero];
        false ->
            D = al_car(Defs),
            Ord = xa_macho_sec_ord(xa_obj_sym_sec(D)),
            Off = xa_obj_sym_off(D),
            Gpos1 = case al_truthy(IsGlob) of
                true -> al_put(Gpos, xa_macho_pos_key(Ord, Off), true);
                false -> Gpos
            end,
            Hs1 = al_put(HasSym, Ord, true),
            Hz1 = case (Off =:= 0) of
                true -> al_put(HasZero, Ord, true);
                false -> HasZero
            end,
            xa_macho_scan_sym_defs(al_cdr(Defs), IsGlob, Gpos1, Hs1, Hz1)
    end.

%% Return true if (ord, off) is an independent atom start under MH_SUBSECTIONS_VIA_SYMBOLS.
xa_macho_atom_root_p(Ord, Off, RootsVec, TextSz) ->
    case (Ord =:= 1) of
        true ->
            case (TextSz =:= 0) of
                true -> (Off =:= 0);
                false -> xa_macho_i64v_has_p(RootsVec, Off)
            end;
        false -> (Off =:= 0)
    end.

%% Synthesize offset-0 local anchor symbols for non-empty sections that have symbols only at off > 0.
xa_macho_add_anchors(Ord, Idx, DataAddr, BssAddr, SecSzs, HasSym, HasZero, NeedB26, PrimUsed, OffSym, SymsAcc) ->
    case (Ord > 3) of
        true -> [Idx, PrimUsed, OffSym, SymsAcc];
        false ->
            Sz = xa_macho_sec_size(Ord, SecSzs),
            case ((Sz > 0) andalso maps:is_key(Ord, HasSym) andalso (not maps:is_key(Ord, HasZero))) of
                true ->
                    Val = xa_macho_sec_base(Ord, DataAddr, BssAddr),
                    Mname = ("l_xa_" ++ al_str(Idx)),
                    Pk = xa_macho_pos_key(Ord, 0),
                    Os1 = case (al_truthy(NeedB26) andalso (Ord =:= 1)) of
                        true -> al_put(OffSym, 0, Idx);
                        false -> OffSym
                    end,
                    xa_macho_add_anchors(
                        al_wrap((Ord + 1)),
                        al_wrap((Idx + 1)),
                        DataAddr,
                        BssAddr,
                        SecSzs,
                        HasSym,
                        HasZero,
                        NeedB26,
                        al_put(PrimUsed, Pk, true),
                        Os1,
                        al_cons([Mname, 14, Ord, 0, Val], SymsAcc)
                    );
                false ->
                    xa_macho_add_anchors(
                        al_wrap((Ord + 1)),
                        Idx,
                        DataAddr,
                        BssAddr,
                        SecSzs,
                        HasSym,
                        HasZero,
                        NeedB26,
                        PrimUsed,
                        OffSym,
                        SymsAcc
                    )
            end
    end.

%% Return the byte size of the Mach-O section identified by ordinal (1=.text, 2=.data, 3=.bss).
xa_macho_sec_size(Ord, SecSzs) ->
    case (Ord =:= 1) of
        true -> al_nth(0, SecSzs);
        false -> case (Ord =:= 2) of
            true -> al_nth(1, SecSzs);
            false -> al_nth(2, SecSzs)
        end
    end.

%% Build local N_SECT symbol entries, name -> (sym-idx sec-ord off) map, and text offset -> sym-idx map,
%% marking non-root or shadowed local symbols with N_ALT_ENTRY (0x0200) for MH_SUBSECTIONS_VIA_SYMBOLS safety.
xa_macho_build_locals(Locals, Idx, DataAddr, BssAddr, SecSzs, RootsVec, NeedB26, Gpos, PrimUsed, OffSym, LocMap, SymsAcc) ->
    case (Locals =:= nil orelse Locals =:= []) of
        true -> [Idx, LocMap, PrimUsed, OffSym, lists:reverse(SymsAcc)];
        false ->
            D = al_car(Locals),
            Nm = xa_obj_sym_name(D),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            Ord = xa_macho_sec_ord(Sec),
            SecSz = xa_macho_sec_size(Ord, SecSzs),
            Val = al_wrap((xa_macho_sec_base(Ord, DataAddr, BssAddr) + Off)),
            Mname = ("l_xa_" ++ al_str(Idx)),
            Pk = xa_macho_pos_key(Ord, Off),
            IsPrim = case al_truthy(xa_macho_atom_root_p(Ord, Off, RootsVec, al_nth(0, SecSzs))) of
                true ->
                    ((not maps:is_key(Pk, Gpos)) andalso (not maps:is_key(Pk, PrimUsed)));
                false -> nil
            end,
            Ndesc = case al_truthy(IsPrim) of
                true -> 0;
                false -> 512
            end,
            Pu1 = case al_truthy(IsPrim) of
                true -> al_put(PrimUsed, Pk, true);
                false -> PrimUsed
            end,
            Os1 = case (al_truthy(NeedB26) andalso (Ord =:= 1) andalso (not maps:is_key(Off, OffSym))) of
                true -> al_put(OffSym, Off, Idx);
                false -> OffSym
            end,
            case ((Off < 0) orelse (Off > SecSz)) of
                true -> error(("xa-obj-macho-emit: local symbol offset out of bounds: " ++ al_str(Nm)));
                false -> case maps:is_key(Nm, LocMap) of
                    true -> error(("xa-obj-macho-emit: duplicate local symbol: " ++ al_str(Nm)));
                    false -> xa_macho_build_locals(
                        al_cdr(Locals),
                        al_wrap((Idx + 1)),
                        DataAddr,
                        BssAddr,
                        SecSzs,
                        RootsVec,
                        NeedB26,
                        Gpos,
                        Pu1,
                        Os1,
                        al_put(LocMap, Nm, [Idx, Ord, Off]),
                        al_cons([Mname, 14, Ord, Ndesc, Val], SymsAcc)
                    )
                end
            end
    end.

%% Build external defined N_SECT|N_EXT symbol entries (with leading '_') and reject duplicate global symbols,
%% marking non-root or duplicate-offset global symbols with N_ALT_ENTRY (0x0200).
xa_macho_build_globals(Globals, Idx, DataAddr, BssAddr, SecSzs, RootsVec, NeedB26, PrimUsed, OffSym, GlobSeen, SymsAcc) ->
    case (Globals =:= nil orelse Globals =:= []) of
        true -> [Idx, GlobSeen, OffSym, lists:reverse(SymsAcc)];
        false ->
            D = al_car(Globals),
            Nm = xa_obj_sym_name(D),
            Sec = xa_obj_sym_sec(D),
            Off = xa_obj_sym_off(D),
            Ord = xa_macho_sec_ord(Sec),
            SecSz = xa_macho_sec_size(Ord, SecSzs),
            Val = al_wrap((xa_macho_sec_base(Ord, DataAddr, BssAddr) + Off)),
            Mname = ("_" ++ Nm),
            Pk = xa_macho_pos_key(Ord, Off),
            IsPrim = case al_truthy(xa_macho_atom_root_p(Ord, Off, RootsVec, al_nth(0, SecSzs))) of
                true ->
                    (not maps:is_key(Pk, PrimUsed));
                false -> nil
            end,
            Ndesc = case al_truthy(IsPrim) of
                true -> 0;
                false -> 512
            end,
            Pu1 = case al_truthy(IsPrim) of
                true -> al_put(PrimUsed, Pk, true);
                false -> PrimUsed
            end,
            Os1 = case (al_truthy(NeedB26) andalso
                (Ord =:= 1) andalso
                (al_truthy(IsPrim) orelse (not maps:is_key(Off, OffSym)))) of
                true -> al_put(OffSym, Off, Idx);
                false -> OffSym
            end,
            case ((Off < 0) orelse (Off > SecSz)) of
                true -> error(("xa-obj-macho-emit: global symbol offset out of bounds: " ++ al_str(Nm)));
                false -> case maps:is_key(Nm, GlobSeen) of
                    true -> error(("xa-obj-macho-emit: duplicate global symbol: " ++ al_str(Nm)));
                    false -> xa_macho_build_globals(
                        al_cdr(Globals),
                        al_wrap((Idx + 1)),
                        DataAddr,
                        BssAddr,
                        SecSzs,
                        RootsVec,
                        NeedB26,
                        Pu1,
                        Os1,
                        al_put(GlobSeen, Nm, Idx),
                        al_cons([Mname, 15, Ord, Ndesc, Val], SymsAcc)
                    )
                end
            end
    end.

%% Build undefined external N_UNDF|N_EXT symbol entries (with leading '_') and name -> sym-idx map.
xa_macho_build_exts(Exts, Idx, GlobSeen, ExtMap, SymsAcc) ->
    case (Exts =:= nil orelse Exts =:= []) of
        true -> [Idx, ExtMap, lists:reverse(SymsAcc)];
        false ->
            Nm = al_car(Exts),
            Mname = ("_" ++ Nm),
            case maps:is_key(Nm, GlobSeen) of
                true -> error(("xa-obj-macho-emit: external symbol collides with defined global: " ++ al_str(Nm)));
                false ->
                    xa_macho_build_exts(
                        al_cdr(Exts),
                        al_wrap((Idx + 1)),
                        GlobSeen,
                        al_put(ExtMap, Nm, Idx),
                        al_cons([Mname, 1, 0, 0, 0], SymsAcc)
                    )
            end
    end.

%% Pack the second 32-bit word of a Mach-O relocation_info entry, failing closed on 24-bit symbol/addend overflow.
xa_macho_reloc_word1(Symnum, Pcrel, Rlen, Ext, Rtype) ->
    case ((Symnum < 0) orelse (Symnum > 16777215)) of
        true -> error(("xa-obj-macho-emit: relocation symbol/addend out of 24-bit range: " ++ al_str(Symnum)));
        false -> ((Symnum band 16777215) bor (al_wrap(((Pcrel band 1) bsl 24)) bor (al_wrap(((Rlen band 3) bsl 25)) bor (al_wrap(((Ext band 1) bsl 27)) bor al_wrap(((Rtype band 15) bsl 28))))))
    end.

%% Validate that a signed addend fits in ARM64_RELOC_ADDEND's 24-bit signed field [-8388608, 8388607].
xa_macho_chk_addend24(Addend, SymName) ->
    case ((Addend >= -8388608) andalso (Addend =< 8388607)) of
        true -> (Addend band 16777215);
        false -> error(("xa-obj-macho-emit: ARM64_RELOC_ADDEND out of 24-bit signed range (" ++ al_str(Addend) ++ ") for symbol " ++ al_str(SymName)))
    end.

%% Resolve a relocation target (sym-kind, sym-name) to (sym-idx . base-off), failing closed if missing.
xa_macho_resolve_target(Skind, Sname, LocMap, ExtMap) ->
    case (Skind =:= ext) of
        true -> Eidx = maps:get(Sname, ExtMap, nil),
        case (Eidx =:= nil orelse Eidx =:= []) of
            true -> error(("xa-obj-macho-emit: missing external symbol in ext-syms: " ++ al_str(Sname)));
            false -> al_cons(Eidx, 0)
        end;
        false -> case ((Skind =:= text) orelse (Skind =:= data) orelse (Skind =:= bss)) of
            true -> Linfo = maps:get(Sname, LocMap, nil),
            case (Linfo =:= nil orelse Linfo =:= []) of
                true -> error(("xa-obj-macho-emit: internal reloc target missing from local-defs: " ++ al_str(Sname)));
                false ->
                    WantOrd = xa_macho_sec_ord(Skind),
                    case (not (al_nth(1, Linfo) =:= WantOrd)) of
                        true -> error(("xa-obj-macho-emit: local symbol section mismatch for " ++ al_str(Sname)));
                        false -> al_cons(al_nth(0, Linfo), al_nth(2, Linfo))
                    end
            end;
            false -> error(("xa-obj-macho-emit: invalid relocation sym-kind: " ++ al_str(Skind)))
        end
    end.

%% Encode all .text relocations into Mach-O relocation_info pairs, validating ranges and alignments.
xa_macho_encode_trelocs(Trelocs, TextSz, LocMap, ExtMap, Acc) ->
    case (Trelocs =:= nil orelse Trelocs =:= []) of
        true -> xa_macho_sort_relocs_desc(lists:reverse(Acc));
        false ->
            R = al_car(Trelocs),
            Off = xa_obj_tr_off(R),
            Kind = xa_obj_tr_kind(R),
            Skind = xa_obj_tr_skind(R),
            Sname = xa_obj_tr_sname(R),
            Addend = xa_obj_tr_addend(R),
            case ((Off < 0) orelse ((Off + 4) > TextSz) orelse (not ((Off band 3) =:= 0))) of
                true -> error(("xa-obj-macho-emit: invalid .text reloc offset " ++ al_str(Off) ++ " for " ++ al_str(Sname)));
                false ->
                    Tgt = xa_macho_resolve_target(Skind, Sname, LocMap, ExtMap),
                    Sidx = al_car(Tgt),
                    BaseOff = al_cdr(Tgt),
                    case ((Kind =:= 'a64-call26') orelse (Kind =:= 'a64-jump26')) of
                        true -> case (not (Addend =:= 0)) of
                            true -> error(("xa-obj-macho-emit: non-zero addend on branch26 for " ++ al_str(Sname)));
                            false ->
                                W1 = xa_macho_reloc_word1(Sidx, 1, 2, 1, 2),
                                xa_macho_encode_trelocs(al_cdr(Trelocs), TextSz, LocMap, ExtMap, al_cons(al_cons(Off, W1), Acc))
                        end;
                        false -> case (Kind =:= 'a64-adrp') of
                            true -> WPg = xa_macho_reloc_word1(Sidx, 1, 2, 1, 3),
                            Acc1 = case (Addend =:= 0) of
                                true -> Acc;
                                false ->
                                    A24 = xa_macho_chk_addend24(Addend, Sname),
                                    al_cons(al_cons(Off, xa_macho_reloc_word1(A24, 0, 2, 0, 10)), Acc)
                            end,
                            xa_macho_encode_trelocs(al_cdr(Trelocs), TextSz, LocMap, ExtMap, al_cons(al_cons(Off, WPg), Acc1));
                            false -> case ((Kind =:= 'a64-add-lo12') orelse
                                (Kind =:= 'a64-ldst64-lo12') orelse
                                (Kind =:= 'a64-ldst32-lo12') orelse
                                (Kind =:= 'a64-ldst16-lo12') orelse
                                (Kind =:= 'a64-ldst8-lo12')) of
                                true -> EffOff = (BaseOff + Addend),
                                _Al = case (Kind =:= 'a64-ldst64-lo12') of
                                    true -> case ((EffOff band 7) =:= 0) of
                                        true -> true;
                                        false -> error(("xa-obj-macho-emit: unaligned ldst64-lo12 for " ++ al_str(Sname)))
                                    end;
                                    false -> case (Kind =:= 'a64-ldst32-lo12') of
                                        true -> case ((EffOff band 3) =:= 0) of
                                            true -> true;
                                            false -> error(("xa-obj-macho-emit: unaligned ldst32-lo12 for " ++ al_str(Sname)))
                                        end;
                                        false -> case (Kind =:= 'a64-ldst16-lo12') of
                                            true -> case ((EffOff band 1) =:= 0) of
                                                true -> true;
                                                false -> error(("xa-obj-macho-emit: unaligned ldst16-lo12 for " ++ al_str(Sname)))
                                            end;
                                            false -> true
                                        end
                                    end
                                end,
                                WLo = xa_macho_reloc_word1(Sidx, 0, 2, 1, 4),
                                Acc1_1 = case (Addend =:= 0) of
                                    true -> Acc;
                                    false ->
                                        A24_1 = xa_macho_chk_addend24(Addend, Sname),
                                        al_cons(al_cons(Off, xa_macho_reloc_word1(A24_1, 0, 2, 0, 10)), Acc)
                                end,
                                xa_macho_encode_trelocs(al_cdr(Trelocs), TextSz, LocMap, ExtMap, al_cons(al_cons(Off, WLo), Acc1_1));
                                false -> error(("xa-obj-macho-emit: unsupported AArch64 text reloc kind: " ++ al_str(Kind)))
                            end
                        end
                    end
            end
    end.

%% Encode all .data 64-bit pointer relocations into ARM64_RELOC_UNSIGNED pairs and collect (off . addend) patches;
%% returns (ascending-patches . descending-relocs).
xa_macho_encode_drelocs(Drelocs, DataSz, LocMap, ExtMap, Pm, Acc) ->
    case (Drelocs =:= nil orelse Drelocs =:= []) of
        true -> al_cons(lists:reverse(xa_macho_sort_relocs_desc(lists:reverse(Pm))), xa_macho_sort_relocs_desc(lists:reverse(Acc)));
        false ->
            R = al_car(Drelocs),
            Off = xa_obj_dr_off(R),
            Skind = xa_obj_dr_skind(R),
            Sname = xa_obj_dr_sname(R),
            Addend = xa_obj_dr_addend(R),
            case ((Off < 0) orelse ((Off + 8) > DataSz)) of
                true -> error(("xa-obj-macho-emit: invalid .data reloc offset " ++ al_str(Off) ++ " for " ++ al_str(Sname)));
                false ->
                    Tgt = xa_macho_resolve_target(Skind, Sname, LocMap, ExtMap),
                    Sidx = al_car(Tgt),
                    Pm1 = al_cons(al_cons(Off, Addend), Pm),
                    W1 = xa_macho_reloc_word1(Sidx, 0, 3, 1, 0),
                    xa_macho_encode_drelocs(
                        al_cdr(Drelocs),
                        DataSz,
                        LocMap,
                        ExtMap,
                        Pm1,
                        al_cons(al_cons(Off, W1), Acc)
                    )
            end
    end.

%% Build the NUL-terminated string table and assign n_strx offsets to each symbol record (name n_type n_sect n_desc n_value).
%% str-acc is a reversed list of chunk strings; returns (size flat-string nlists).
xa_macho_build_strtab(Syms, CurOff, StrAcc, NlistAcc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true ->
            Pad = al_wrap((xa_macho_align_up(CurOff, 8) - CurOff)),
            StrAcc2 = al_cons(xa_macho_zeros_str(Pad), StrAcc),
            [al_wrap((CurOff + Pad)), bytes_concat(lists:reverse(StrAcc2)), lists:reverse(NlistAcc)];
        false ->
            S = al_car(Syms),
            Nm = al_nth(0, S),
            _Nchk = case al_truthy(xa_obj_sym_name_valid_p(Nm)) of
                true -> true;
                false -> error("xa-obj-macho-emit: symbol name must be non-empty and contain no NUL bytes")
            end,
            Nty = al_nth(1, S),
            Nsec = al_nth(2, S),
            Ndesc = al_nth(3, S),
            Nval = al_nth(4, S),
            Slen = al_wrap((al_len(Nm) + 1)),
            StrAcc1 = [bytes_byte(0) | al_cons(Nm, StrAcc)],
            xa_macho_build_strtab(
                al_cdr(Syms),
                al_wrap((CurOff + Slen)),
                StrAcc1,
                al_cons([CurOff, Nty, Nsec, Ndesc, Nval], NlistAcc)
            )
    end.

%% Push an 80-byte Mach-O section_64 header onto the reversed byte accumulator.
xa_macho_push_sect64(Sectname, Segname, Addr, Sz, Off, Align, Reloff, Nreloc, Flags, Acc) ->
    _Th1 = Acc,
    _Th2 = xa_macho_push_fixed_str(Sectname, 16, _Th1),
    _Th3 = xa_macho_push_fixed_str(Segname, 16, _Th2),
    _Th4 = xa_macho_push_u64(Addr, _Th3),
    _Th5 = xa_macho_push_u64(Sz, _Th4),
    _Th6 = xa_macho_push_u32(Off, _Th5),
    _Th7 = xa_macho_push_u32(Align, _Th6),
    _Th8 = xa_macho_push_u32(Reloff, _Th7),
    _Th9 = xa_macho_push_u32(Nreloc, _Th8),
    _Th10 = xa_macho_push_u32(Flags, _Th9),
    _Th11 = xa_macho_push_u32(0, _Th10),
    _Th12 = xa_macho_push_u32(0, _Th11),
    xa_macho_push_u32(0, _Th12).

%% Encode Mach-O relocation_info (r_address . r_word1) pairs as a flat string in bounded 512-entry blocks.
xa_macho_relocs_str_loop(Rels, Blk, Nblk, Done) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> xa_macho_join_done(xa_macho_close_blk(Blk, Done));
        false -> case (Nblk >= 512) of
            true -> xa_macho_relocs_str_loop(Rels, nil, 0, xa_macho_close_blk(Blk, Done));
            false -> R = al_car(Rels),
            xa_macho_relocs_str_loop(
                al_cdr(Rels),
                [bytes_u32((al_cdr(R) band 4294967295)) | al_cons(bytes_u32((al_car(R) band 4294967295)), Blk)],
                al_wrap((Nblk + 1)),
                Done
            )
        end
    end.

%% Encode nlist_64 records (n_strx n_type n_sect n_desc n_value) as a flat string in bounded 512-entry blocks.
xa_macho_nlists_str_loop(Nlists, Blk, Nblk, Done) ->
    case (Nlists =:= nil orelse Nlists =:= []) of
        true -> xa_macho_join_done(xa_macho_close_blk(Blk, Done));
        false -> case (Nblk >= 512) of
            true -> xa_macho_nlists_str_loop(Nlists, nil, 0, xa_macho_close_blk(Blk, Done));
            false -> Nl = al_car(Nlists),
            Ndesc = al_nth(3, Nl),
            xa_macho_nlists_str_loop(
                al_cdr(Nlists),
                [xa_macho_u64_str(al_nth(4, Nl)) | [bytes_byte(((Ndesc bsr 8) band 255)) | [bytes_byte((Ndesc band 255)) | [bytes_byte((al_nth(2, Nl) band 255)) | [bytes_byte((al_nth(1, Nl) band 255)) | al_cons(bytes_u32((al_nth(0, Nl) band 4294967295)), Blk)]]]]],
                al_wrap((Nblk + 1)),
                Done
            )
        end
    end.

%% Emit the Mach-O 64-bit header, load commands (with MH_SUBSECTIONS_VIA_SYMBOLS), and 8-byte pad: 480 bytes, or 560
%% when `leaf` is `#(addr size off)` of the Wave 4A-1 `__ALIEN,__leaf` metadata section (a fourth `section_64` after
%% `__bss`, `S_REGULAR | S_ATTR_DEBUG`, alignment 2^2, no relocations; Section 6.3).
xa_macho_build_header(Plat, Minos, Sdk, TextSz, DataAddr, DataSz, DataOff, BssAddr, BssSz, Vmsize, Filesize, TrelOff, NTrel, DrelOff, NDrel, SymOff, Nsyms, StrOff, StrSz, NLoc, NExtdef, AfterGlob, NUndef, Leaf) ->
    Fo = case (Leaf =:= nil orelse Leaf =:= []) of
        true -> 480;
        false -> 560
    end,
    A0 = begin
        _Th1 = nil,
        _Th2 = xa_macho_push_u32(4277009103, _Th1),
        _Th3 = xa_macho_push_u32(16777228, _Th2),
        _Th4 = xa_macho_push_u32(0, _Th3),
        _Th5 = xa_macho_push_u32(1, _Th4),
        _Th6 = xa_macho_push_u32(4, _Th5),
        _Th7 = xa_macho_push_u32(al_wrap((Fo - 40)), _Th6),
        _Th8 = xa_macho_push_u32(8192, _Th7),
        xa_macho_push_u32(0, _Th8)
    end,
    A1 = begin
        _Th1_1 = A0,
        _Th2_1 = xa_macho_push_u32(25, _Th1_1),
        _Th3_1 = xa_macho_push_u32(al_wrap((Fo - 168)), _Th2_1),
        _Th4_1 = xa_macho_push_fixed_str("", 16, _Th3_1),
        _Th5_1 = xa_macho_push_u64(0, _Th4_1),
        _Th6_1 = xa_macho_push_u64(Vmsize, _Th5_1),
        _Th7_1 = xa_macho_push_u64(Fo, _Th6_1),
        _Th8_1 = xa_macho_push_u64(Filesize, _Th7_1),
        _Th9 = xa_macho_push_u32(7, _Th8_1),
        _Th10 = xa_macho_push_u32(7, _Th9),
        _Th11 = xa_macho_push_u32(
            case (Leaf =:= nil orelse Leaf =:= []) of
                true -> 3;
                false -> 4
            end,
            _Th10
        ),
        xa_macho_push_u32(0, _Th11)
    end,
    A2b = begin
        _Th1_2 = A1,
        _Th2_2 = xa_macho_push_sect64("__text", "__TEXT", 0, TextSz, Fo, 4, TrelOff, NTrel, 2147484672, _Th1_2),
        _Th3_2 = xa_macho_push_sect64("__data", "__DATA", DataAddr, DataSz, DataOff, 4, DrelOff, NDrel, 0, _Th2_2),
        xa_macho_push_sect64("__bss", "__DATA", BssAddr, BssSz, 0, 4, 0, 0, 1, _Th3_2)
    end,
    A2 = case (Leaf =:= nil orelse Leaf =:= []) of
        true -> A2b;
        false ->
            xa_macho_push_sect64(
                "__leaf",
                "__ALIEN",
                al_at(Leaf, 0),
                al_at(Leaf, 1),
                al_at(Leaf, 2),
                2,
                0,
                0,
                33554432,
                A2b
            )
    end,
    A3 = begin
        _Th1_3 = A2,
        _Th2_3 = xa_macho_push_u32(50, _Th1_3),
        _Th3_3 = xa_macho_push_u32(24, _Th2_3),
        _Th4_2 = xa_macho_push_u32(Plat, _Th3_3),
        _Th5_2 = xa_macho_push_u32(Minos, _Th4_2),
        _Th6_2 = xa_macho_push_u32(Sdk, _Th5_2),
        xa_macho_push_u32(0, _Th6_2)
    end,
    A4 = begin
        _Th1_4 = A3,
        _Th2_4 = xa_macho_push_u32(2, _Th1_4),
        _Th3_4 = xa_macho_push_u32(24, _Th2_4),
        _Th4_3 = xa_macho_push_u32(SymOff, _Th3_4),
        _Th5_3 = xa_macho_push_u32(Nsyms, _Th4_3),
        _Th6_3 = xa_macho_push_u32(StrOff, _Th5_3),
        xa_macho_push_u32(StrSz, _Th6_3)
    end,
    A5 = begin
        _Th1_5 = A4,
        _Th2_5 = xa_macho_push_u32(11, _Th1_5),
        _Th3_5 = xa_macho_push_u32(80, _Th2_5),
        _Th4_4 = xa_macho_push_u32(0, _Th3_5),
        _Th5_4 = xa_macho_push_u32(NLoc, _Th4_4),
        _Th6_4 = xa_macho_push_u32(NLoc, _Th5_4),
        _Th7_2 = xa_macho_push_u32(NExtdef, _Th6_4),
        _Th8_2 = xa_macho_push_u32(AfterGlob, _Th7_2),
        _Th9_1 = xa_macho_push_u32(NUndef, _Th8_2),
        xa_macho_push_zeros(48, _Th9_1)
    end,
    xa_macho_blist_str_loop(lists:reverse(xa_macho_push_zeros(8, A5)), nil, 0, nil).

%% Emit a standard Mach-O 64-bit ARM64 relocatable object (MH_OBJECT) with MH_SUBSECTIONS_VIA_SYMBOLS from an ObjBundle
%% as one flat byte string (sections are packed into bounded string blocks, never one cons cell per output byte).
xa_obj_macho_emit(Bundle0) ->
    Bundle = xa_obj_prune_bss_bundle(Bundle0),
    Arch = xa_obj_b_arch(Bundle),
    Os = xa_obj_b_os(Bundle),
    _ChkArch = case (Arch =:= "aarch64") of
        true -> true;
        false -> error(("xa-obj-macho-emit: unsupported arch: " ++ al_str(Arch)))
    end,
    Plat = xa_macho_platform_id(Os),
    Minos0 = xa_obj_b_minos(Bundle),
    Minos = case (is_number(Minos0) andalso (Minos0 > 0)) of
        true -> Minos0;
        false -> xa_macho_default_minos(Os)
    end,
    Sdk0 = xa_obj_b_sdk(Bundle),
    Sdk = case (is_number(Sdk0) andalso (Sdk0 > 0)) of
        true -> Sdk0;
        false -> 0
    end,
    TextStr = xa_macho_bytes_str(xa_obj_b_text(Bundle)),
    DataStr = xa_macho_bytes_str(xa_obj_b_data(Bundle)),
    TextSz = al_len(TextStr),
    DataSz = al_len(DataStr),
    BssRaw = xa_obj_b_bss(Bundle),
    LeafStr = xa_obj_b_leaf_meta(Bundle),
    LeafSz = case (LeafStr =:= nil orelse LeafStr =:= []) of
        true -> 0;
        false -> al_len(LeafStr)
    end,
    _Schk = case ((not is_number(BssRaw)) orelse
        (BssRaw < 0) orelse
        (TextSz > 2147483647) orelse
        (DataSz > 2147483647) orelse
        (BssRaw > 2147483647) orelse
        (LeafSz > 2147483647)) of
        true -> error("xa-obj-macho-emit: section size out of 32-bit Mach-O range");
        false -> true
    end,
    BssSz = BssRaw,
    Fileoff = case (LeafStr =:= nil orelse LeafStr =:= []) of
        true -> 480;
        false -> 560
    end,
    DataAddr = xa_macho_align_up(TextSz, 16),
    TextPad = al_wrap((DataAddr - TextSz)),
    DataOff = al_wrap((Fileoff + DataAddr)),
    LeafAddr = xa_macho_align_up(al_wrap((DataAddr + DataSz)), 4),
    LeafPad = case (LeafStr =:= nil orelse LeafStr =:= []) of
        true -> 0;
        false -> al_wrap((LeafAddr - al_wrap((DataAddr + DataSz))))
    end,
    BssAddr = xa_macho_align_up(
        al_wrap((case (LeafStr =:= nil orelse LeafStr =:= []) of
            true -> al_wrap((DataAddr + DataSz));
            false -> LeafAddr
        end + LeafSz)),
        16
    ),
    Vmsize = al_wrap((BssAddr + BssSz)),
    Filesize = al_wrap((al_wrap((al_wrap((DataOff + DataSz)) + al_wrap((LeafPad + LeafSz)))) - Fileoff)),
    LocalsIn = xa_obj_b_locals(Bundle),
    GlobalsIn = xa_obj_b_globals(Bundle),
    TrelocsIn = xa_obj_b_trelocs(Bundle),
    SecSzs = [TextSz, DataSz, BssSz],
    TAna = xa_macho_analyze_text(TextStr, TextSz, LocalsIn, GlobalsIn, TrelocsIn),
    RootsVec = al_car(TAna),
    CandsVec = al_cdr(TAna),
    Rlen = al_len(RootsVec),
    NeedB26 = (Rlen > 1),
    Si0 = xa_macho_scan_sym_defs(GlobalsIn, true, #{}, #{}, #{}),
    Si1 = xa_macho_scan_sym_defs(LocalsIn, nil, al_nth(0, Si0), al_nth(1, Si0), al_nth(2, Si0)),
    Gpos = al_nth(0, Si1),
    AncRes = xa_macho_add_anchors(
        1,
        0,
        DataAddr,
        BssAddr,
        SecSzs,
        al_nth(1, Si1),
        al_nth(2, Si1),
        NeedB26,
        #{},
        #{},
        nil
    ),
    LocRes = xa_macho_build_locals(
        LocalsIn,
        al_nth(0, AncRes),
        DataAddr,
        BssAddr,
        SecSzs,
        RootsVec,
        NeedB26,
        Gpos,
        al_nth(1, AncRes),
        al_nth(2, AncRes),
        #{},
        al_nth(3, AncRes)
    ),
    NLoc = al_nth(0, LocRes),
    LocMap = al_nth(1, LocRes),
    LocSyms = al_nth(4, LocRes),
    GlobRes = xa_macho_build_globals(
        GlobalsIn,
        NLoc,
        DataAddr,
        BssAddr,
        SecSzs,
        RootsVec,
        NeedB26,
        al_nth(2, LocRes),
        al_nth(3, LocRes),
        #{},
        nil
    ),
    AfterGlob = al_nth(0, GlobRes),
    GlobSeen = al_nth(1, GlobRes),
    OffSym = al_nth(2, GlobRes),
    NExtdef = al_wrap((AfterGlob - NLoc)),
    GlobSyms = al_nth(3, GlobRes),
    ExtsSorted = xa_macho_sort_dedup_strs(xa_obj_b_exts(Bundle)),
    ExtRes = xa_macho_build_exts(ExtsSorted, AfterGlob, GlobSeen, #{}, nil),
    Nsyms = al_nth(0, ExtRes),
    ExtMap = al_nth(1, ExtRes),
    ExtSyms = al_nth(2, ExtRes),
    NUndef = al_wrap((Nsyms - AfterGlob)),
    AllSyms = xa_append_fast(LocSyms, xa_append_fast(GlobSyms, ExtSyms)),
    TrelBase = xa_macho_encode_trelocs(TrelocsIn, TextSz, LocMap, ExtMap, nil),
    TrelRes = case al_truthy(NeedB26) of
        true ->
            xa_macho_stream_b26_back(
                TextStr,
                al_wrap((TextSz - 4)),
                TextSz,
                TrelBase,
                RootsVec,
                al_wrap((Rlen - 1)),
                CandsVec,
                OffSym,
                TextSz,
                nil,
                0,
                nil,
                0,
                nil,
                0,
                nil
            );
        false -> [TextStr, xa_list_len(TrelBase), xa_macho_relocs_str_loop(TrelBase, nil, 0, nil)]
    end,
    TextStr2 = al_nth(0, TrelRes),
    NTrel = al_nth(1, TrelRes),
    TrelStr = al_nth(2, TrelRes),
    DrelRes = xa_macho_encode_drelocs(xa_obj_b_drelocs(Bundle), DataSz, LocMap, ExtMap, nil, nil),
    DataPats = al_car(DrelRes),
    DrelEnc = al_cdr(DrelRes),
    NDrel = xa_list_len(DrelEnc),
    AfterData = al_wrap((al_wrap((DataOff + DataSz)) + al_wrap((LeafPad + LeafSz)))),
    RelBase = xa_macho_align_up(AfterData, 8),
    RelPad = al_wrap((RelBase - AfterData)),
    TrelOff = case (NTrel > 0) of
        true -> RelBase;
        false -> 0
    end,
    DrelBase = al_wrap((RelBase + al_wrap((NTrel * 8)))),
    DrelOff = case (NDrel > 0) of
        true -> DrelBase;
        false -> 0
    end,
    SymOff = xa_macho_align_up(al_wrap((DrelBase + al_wrap((NDrel * 8)))), 8),
    StrOff = al_wrap((SymOff + al_wrap((Nsyms * 16)))),
    StRes = xa_macho_build_strtab(AllSyms, 1, [bytes_byte(0)], nil),
    StrSz = al_nth(0, StRes),
    _Ochk = case ((Nsyms > 16777215) orelse
        (SymOff > 4294967295) orelse
        (StrOff > 4294967295) orelse
        (StrSz > 4294967295)) of
        true -> error("xa-obj-macho-emit: Mach-O symbol/string table exceeds 24/32-bit limits");
        false -> true
    end,
    StrBytes = al_nth(1, StRes),
    Nlists = al_nth(2, StRes),
    HdrStr = xa_macho_build_header(
        Plat,
        Minos,
        Sdk,
        TextSz,
        DataAddr,
        DataSz,
        DataOff,
        BssAddr,
        BssSz,
        Vmsize,
        Filesize,
        TrelOff,
        NTrel,
        DrelOff,
        NDrel,
        SymOff,
        Nsyms,
        StrOff,
        StrSz,
        NLoc,
        NExtdef,
        AfterGlob,
        NUndef,
        case (LeafStr =:= nil orelse LeafStr =:= []) of
            true -> nil;
            false -> al_vec([LeafAddr, LeafSz, al_wrap((Fileoff + LeafAddr))])
        end
    ),
    bytes_concat(
        [
            HdrStr,
            TextStr2,
            xa_macho_zeros_str(TextPad),
            xa_macho_patch_data_str(DataStr, 0, DataPats, nil),
            xa_macho_zeros_str(LeafPad),
            case (LeafStr =:= nil orelse LeafStr =:= []) of
                true -> "";
                false -> LeafStr
            end,
            xa_macho_zeros_str(RelPad),
            TrelStr,
            xa_macho_relocs_str_loop(DrelEnc, nil, 0, nil),
            xa_macho_nlists_str_loop(Nlists, nil, 0, nil),
            StrBytes
        ]
    ).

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

