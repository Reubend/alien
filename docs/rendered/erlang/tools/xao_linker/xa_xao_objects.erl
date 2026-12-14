% [Alien pure view (erlang) | 258 fns, 0 structs | 42 effectful]
% effects: sys-exec=10, spawn=1
-module(alien_mod).
-export([xal_min2/2, xal_list_len_acc/2, xal_list_len/1, xal_rev_append/2, xal_align_pad/2, xal_page_align_4096/1, xal_slice_opt/3, xal_repeat_chunk/3, xal_zeros/1, xal_nops/1, xal_a64_nops/1, xal_bytes_of_loop/2, xal_bytes_of/1, xal_u32_to_i32/1, xal_check_range/4, xal_check_sec_len/2, xal_read_u32_at/2, xal_read_u64_at/2, xal_read_slice_at/4, xal_split_prefix/3, xal_v256_chunks/2, xal_list_to_v256/1, xal_v256_ref/2, xal_str_cmp_byte_loop/4, xal_str_cmp_loop/4, xal_str_lt_/2, xal_merge_str_car/3, xal_merge_str_pass/2, xal_runs_str_car/3, xal_msort_str_runs/1, xal_sort_by_car_str/1, xal_merge_str_list/3, xal_merge_str_list_pass/2, xal_runs_str_list/3, xal_msort_str_list_runs/1, xal_sort_str_list/1, xal_merge_fx_car/3, xal_merge_fx_pass/2, xal_runs_fx_car/3, xal_msort_fx_runs/1, xal_sort_by_car_fx/1, xal_merge_vdesc/4, xal_merge_vdesc_pass/3, xal_runs_vdesc/4, xal_msort_vdesc_runs/2, xal_sort_vdesc/2, xal_rfind_byte/3, xal_path_dirname/1, xal_path_basename/1, xal_path_join/2, xal_strip_ext/1, xal_is_stem_ok/1, xal_safe_stem_loop/5, xal_safe_stem/2, xal_mkdir_p_loop/3, xal_mkdir_p/1, xal_atomic_write_ts/5, xal_atomic_write/4, xal_mac_msg/2, xal_mac_path/1, xal_lstat_or_err/1, xal_stat_quiet/1, xal_lstat_quiet/1, xal_readlink_quiet/1, xal_reg_stat_p/1, xal_read_regular/1, xal_read_authentic/2, xal_read_authentic_notry/2, xal_authentic_p/2, xal_read_plan_objects/3, xal_plan_obj_worker/2, xal_spawn_plan_workers/4, xal_plan_pool_loop/3, xal_mk_idx_path_jobs/3, xal_collect_plan_raws/4, xal_atomic_write_auth_ts/6, xal_atomic_write_auth/5, xal_sh_me_script/0, xal_chk_pfx_script/0, xal_pgsafe_defs_script/0, xal_check_ancestors_script/0, xal_cache_secret_script/0, xal_resolve_cache_secret_with_path/0, xal_output_staging/1, xal_rm_empty_stage/1, xal_publish_elf/2, xal_publish_elf_with_stage/3, xal_hex_ch/1, xal_hash16/1, xal_hash8/1, xal_hash16_multi_loop/2, xal_hash16_multi/1, xal_sha256_hex/1, xal_frame_parts_loop/2, xal_sha256_multi_hex/1, xal_hex_nib/1, xal_hex_dec_tail/4, xal_hex_dec_u32/5, xal_hex_decode/3, xal_hex_enc_loop/4, xal_hex_encode/1, xal_parse_int_digits/4, xal_parse_int_slice/3, xal_parse_uint_slice/3, xal_all_digits_slice/3, xal_is_int_slice/3, xal_parse_u60_digits/4, xal_parse_u60_slice/3, xal_obj_has_local_pfx/1, xal_body_suffix_p/1, xal_body_name_closures/2, xal_is_private_sym/3, xal_is_private_text_sym/2, xal_split_defs_loop/8, xal_split_defs/7, xal_split_cdata_defs_loop/8, xal_split_cdata_defs/3, xal_intern_rels_loop/6, xal_intern_rels/5, xal_pack_rel_pairs_loop/2, xal_pack_rel_pairs/1, xal_tag_off29/2, xal_untag_rel_pairs/2, xal_pack_rel_pairs_a64/1, xal_pack_syms_loop/2, xal_parse_cdata_ref/3, xal_pack_exports_loop/5, xal_has_start_def/1, xal_pack_u64_map_loop/3, xal_pack_u64_map/1, xal_unpack_u64_map_loop/4, xal_unpack_u64_map/1, xal_build_cdata_off_map/2, xal_pack_btbl_field/5, xal_pack_btbl_loop/4, xal_build_obj_full/17, xal_build_obj_arch/15, xal_build_obj/14, xal_encode_xao2/1, xal_btbl_field_end/5, xal_validate_btbl_bin/4, xal_cchk_mask_valid_p/1, xal_validate_cchk_bin/3, xal_decode_xao2/1, xal_decode_xao2_safe/1, xal_load_xao2_file/2, xal_unpack_syms_v256_loop/4, xal_unpack_syms_v256/1, xal_esc_rep/1, xal_esc_loop/5, xal_esc/1, xal_unesc_loop/5, xal_unesc_slice/3, xal_ser_defs_loop/5, xal_ser_rels_loop/6, xal_read_exp_field_str/2, xal_ser_exports_loop/4, xal_ser_btbl_loop/4, xal_ser_uniq_lines_loop/5, xal_a64_rel_tag/1, xal_ser_a64_rels_loop/5, xal_serialize_xao1/1, xal_is_line_ws/1, xal_skip_ws_l/3, xal_trim_ws_r/3, xal_scan_nonws/3, xal_next_tok/3, xal_parse_def_args/3, xal_parse_rel_args/3, xal_parse_exp_args/3, xal_parse_btbl_args/3, xal_check_btbl_field_bounds/6, xal_check_exports_bounds/4, xal_check_btbl_bounds/4, xal_parse_uniq_args/3, xal_parse_flag_arg/3, xal_check_defs_bounds/5, xal_check_rels_bounds/5, xal_xao1_finish/2, xal_xao1_sec_len_ok/2, xal_parse_a64_rel_line/7, xal_xao1_line/5, xal_parse_xao1_loop/5, xal_parse_xao1/1, xal_macho_arm64_valid_p/1, xal_dbg_obj_cli_flags/3, xal_build_macho_manifest/6]).
-export_type([xal_strlist/0, xal_intlist/0, xal_veclist/0, xal_intmap/0, xal_strset/0, xal_vecmap/0, xal_idxintmap/0, xal_idxset/0, xal_idxstrmap/0, xal_idxvecmap/0, xal_uniqstrset/0, xal_uniqintmap/0, xal_uniqvecmap/0, xal_uniqanymap/0, xal_ownermaskmap/0, xal_uniqownermaskmap/0, xal_strpair/0, xal_strintpair/0, xal_intstrpair/0, xal_intpair/0, xal_idxobjpair/0, xal_stranypair/0, xal_strv256/0]).

-type xal_strlist() :: list(string()).

-type xal_intlist() :: list(integer()).

-type xal_veclist() :: list(list()).

-type xal_intmap() :: #{string() => integer()}.

-type xal_strset() :: #{string() => boolean()}.

-type xal_vecmap() :: #{string() => list()}.

-type xal_idxintmap() :: #{integer() => integer()}.

-type xal_idxset() :: #{integer() => boolean()}.

-type xal_idxstrmap() :: #{integer() => string()}.

-type xal_idxvecmap() :: #{integer() => list()}.

-type xal_uniqstrset() :: #{string() => boolean()}.

-type xal_uniqintmap() :: #{string() => integer()}.

-type xal_uniqvecmap() :: #{string() => list()}.

-type xal_uniqanymap() :: #{string() => any()}.

-type xal_ownermaskmap() :: #{string() => {integer(), integer()}}.

-type xal_uniqownermaskmap() :: #{string() => {integer(), integer()}}.

-type xal_strpair() :: {string(), string()}.

-type xal_strintpair() :: {string(), integer()}.

-type xal_intstrpair() :: {integer(), string()}.

-type xal_intpair() :: {integer(), integer()}.

-type xal_idxobjpair() :: {integer(), list()}.

-type xal_stranypair() :: {string(), any()}.

-type xal_strv256() :: list(list(string())).

%% Evaluate a `(values v err)` producer and keep only its err slot (nil on success), flattening check pyramids.
% @macro
xal_err_of(Form) ->
    [bind, ['_v#', 'e#'], Form, 'e#'].

%% Self-test binder: bind each `(var arg)` to the first value of `(producer arg)` in order, returning err-msg as soon
%% as a producer reports an error in its second value; body runs only after every producer succeeded.
% @macro
xal_st_let_ok(Producer, ErrMsg, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> ([progn] ++ Body);
        false -> [bind, [al_car(al_car(Bnds)), 'e#'], [Producer, al_car(al_cdr(al_car(Bnds)))], ['if', 'e#', ErrMsg, (['xal-st-let-ok'] ++ [Producer] ++ [ErrMsg] ++ [al_cdr(Bnds)] ++ Body)]]
    end.

%% Bind the next whitespace-separated token bounds of the line slice [p0, end) to each `(start end)` pair in order,
%% evaluating fail when a token is missing or an extra token follows; s and end must be plain variables.
% @macro
xal_with_toks(S, P0, End, Bnds, Fail, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> ['if', ['fx<', ['xal-skip-ws-l', S, P0, End], End], Fail, ([progn] ++ Body)];
        false -> [bind, [al_car(al_car(Bnds)), al_car(al_cdr(al_car(Bnds)))], ['xal-next-tok', S, P0, End], ['if', ['fx<', al_car(al_car(Bnds)), 0], Fail, (['xal-with-toks'] ++ [S] ++ [al_car(al_cdr(al_car(Bnds)))] ++ [End] ++ [al_cdr(Bnds)] ++ [Fail] ++ Body)]]
    end.

%% Flat multi-value binder: `(xal-binds (((v ...) expr) ...) body...)` nests one `bind` per clause, in order.
% @macro
xal_binds(Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> ([progn] ++ Body);
        false -> [bind, al_car(al_car(Bnds)), al_car(al_cdr(al_car(Bnds))), (['xal-binds'] ++ [al_cdr(Bnds)] ++ Body)]
    end.

%% Flat sequential binder for error-propagating pipelines. Each clause is `(var expr)` (sequential let, typed
%% `((var T) expr)` allowed), `(bind (v ...) expr)` (multi-value), `(bind-ok (v ... err) expr)` (multi-value whose
%% last value aborts the chain when non-nil), `(fail-if expr)` (abort with expr's value when non-nil) or
%% `(fail-when test err)` (abort with err when test holds); an abort evaluates `(,@on-err err)`.
% @macro
xal_let_chain(OnErr, Bnds, Body) ->
    case (Bnds =:= nil orelse Bnds =:= []) of
        true -> ([progn] ++ Body);
        false ->
            B = al_car(Bnds),
            Rest = al_cdr(Bnds),
            case (al_car(B) =:= 'bind-ok') of
                true -> Ev = al_car(lists:reverse(al_nth(1, B))),
                [bind, al_nth(1, B), al_nth(2, B), ['if', Ev, (OnErr ++ [Ev]), (['xal-let-chain'] ++ [OnErr] ++ [Rest] ++ Body)]];
                false -> case (al_car(B) =:= bind) of
                    true -> [bind, al_nth(1, B), al_nth(2, B), (['xal-let-chain'] ++ [OnErr] ++ [Rest] ++ Body)];
                    false -> case (al_car(B) =:= 'fail-if') of
                        true -> ['let', [['e#', al_nth(1, B)]], ['if', 'e#', (OnErr ++ ['e#']), (['xal-let-chain'] ++ [OnErr] ++ [Rest] ++ Body)]];
                        false -> case (al_car(B) =:= 'fail-when') of
                            true -> ['if', al_nth(1, B), (OnErr ++ [al_nth(2, B)]), (['xal-let-chain'] ++ [OnErr] ++ [Rest] ++ Body)];
                            false -> ['let', [B], (['xal-let-chain'] ++ [OnErr] ++ [Rest] ++ Body)]
                        end
                    end
                end
            end
    end.

%% Return the smaller of two fixnum integers.
% -spec xal_min2(integer(), integer()) -> integer().
xal_min2(A, B) ->
    case (A < B) of
        true -> A;
        false -> B
    end.

%% Tail-recursive accumulator helper counting elements in a list.
% -spec xal_list_len_acc(list(A), integer()) -> integer().
xal_list_len_acc(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xal_list_len_acc(al_cdr(Xs), al_wrap((Acc + 1)))
    end.

%% Compute list length in O(1) stack space.
% -spec xal_list_len(list(A)) -> integer().
xal_list_len(Xs) ->
    xal_list_len_acc(Xs, 0).

%% Reverse-append a list onto an accumulator in O(n) tail-recursive steps.
% -spec xal_rev_append(list(A), list(A)) -> list(A).
xal_rev_append(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xal_rev_append(al_cdr(Xs), al_cons(al_car(Xs), Acc))
    end.

%% Compute the byte padding needed to round offset n up to a multiple of align.
% -spec xal_align_pad(integer(), integer()) -> integer().
xal_align_pad(N, Align) ->
    Rem = al_mod(N, Align),
    case (Rem =:= 0) of
        true -> 0;
        false -> al_wrap((Align - Rem))
    end.

%% Round a byte offset or size up to the next 4 KiB ELF page boundary.
% -spec xal_page_align_4096(integer()) -> integer().
xal_page_align_4096(N) ->
    (al_wrap((N + 4095)) band -4096).

%% Slice bytes [p0, p1) from a binary string, returning empty string when p0 >= p1.
% -spec xal_slice_opt(string(), integer(), integer()) -> string().
xal_slice_opt(S, P0, P1) ->
    case (P0 >= P1) of
        true -> "";
        false -> al_sub(S, P0, P1)
    end.

%% Repeat a byte chunk cnt times via exponentiation-by-squaring for fast padding generation.
% -spec xal_repeat_chunk(string(), integer(), xal_strlist()) -> string().
xal_repeat_chunk(Chunk, Cnt, Acc) ->
    case (Cnt =< 0) of
        true -> bytes_concat(Acc);
        false ->
            Nacc = case ((Cnt band 1) =:= 1) of
                true -> al_cons(Chunk, Acc);
                false -> Acc
            end,
            Nh = (Cnt bsr 1),
            case (Nh =< 0) of
                true -> bytes_concat(Nacc);
                false -> xal_repeat_chunk((Chunk ++ Chunk), Nh, Nacc)
            end
    end.

%% Allocate a zero-filled binary string of n bytes using 8-byte word chunks plus tail bytes.
% -spec xal_zeros(integer()) -> string().
xal_zeros(N) ->
    case (N =< 0) of
        true -> "";
        false ->
            Q = (N bsr 3),
            R = (N band 7),
            Qstr = case (Q > 0) of
                true -> xal_repeat_chunk(bytes_u64(0), Q, nil);
                false -> ""
            end,
            Rstr = case (R > 0) of
                true -> xal_repeat_chunk(bytes_byte(0), R, nil);
                false -> ""
            end,
            case (Q =:= 0) of
                true -> Rstr;
                false -> case (R =:= 0) of
                    true -> Qstr;
                    false -> (Qstr ++ Rstr)
                end
            end
    end.

%% Generate n bytes of x86-64 single-byte NOP (0x90) instructions for .text alignment padding.
% -spec xal_nops(integer()) -> string().
xal_nops(N) ->
    case (N =< 0) of
        true -> "";
        false -> xal_repeat_chunk(bytes_byte(144), N, nil)
    end.

%% Generate n bytes of 4-byte AArch64 NOP (0xD503201F) instructions for .text alignment padding.
% -spec xal_a64_nops(integer()) -> string().
xal_a64_nops(N) ->
    case (N =< 0) of
        true -> "";
        false -> case (not ((N band 3) =:= 0)) of
            true -> error("AArch64 NOP padding must be a multiple of 4");
            false -> xal_repeat_chunk(bytes_u32(3573751839), (N bsr 2), nil)
        end
    end.

%% Tail-recursively convert a list of byte values into a binary string.
% -spec xal_bytes_of_loop(xal_intlist(), xal_strlist()) -> string().
xal_bytes_of_loop(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false -> xal_bytes_of_loop(al_cdr(Bs), al_cons(bytes_byte(al_car(Bs)), Acc))
    end.

%% Pack a list of unsigned byte integers into a binary string.
% -spec xal_bytes_of(xal_intlist()) -> string().
xal_bytes_of(Bs) ->
    xal_bytes_of_loop(Bs, nil).

%% Sign-extend a 32-bit unsigned integer into a signed fixnum.
% -spec xal_u32_to_i32(integer()) -> integer().
xal_u32_to_i32(U) ->
    case (U >= 2147483648) of
        true -> al_wrap((U - 4294967296));
        false -> U
    end.

%% Bounds-check a binary slice [pos, pos+rlen) against buffer length and the 256 MiB section cap.
% -spec xal_check_range(string(), integer(), integer(), string()) -> any().
xal_check_range(Buf, Pos, Rlen, What) ->
    N = al_len(Buf),
    case ((Pos < 0) orelse
        (Pos > N) orelse
        (Rlen < 0) orelse
        (Rlen > 268435456) orelse
        (Rlen > al_wrap((N - Pos)))) of
        true -> error(("Truncated or malformed binary " ++ What));
        false -> nil
    end.

%% Validate that a decoded XAO7 section length is non-negative and within the 256 MiB cap.
% -spec xal_check_sec_len(integer(), string()) -> integer().
xal_check_sec_len(V, What) ->
    case ((V < 0) orelse (V > 268435456)) of
        true -> error(("Invalid or oversized section length: " ++ What));
        false -> V
    end.

%% Bounds-check and read a little-endian u32 from a binary buffer at pos.
% -spec xal_read_u32_at(string(), integer()) -> integer().
xal_read_u32_at(Buf, Pos) ->
    xal_check_range(Buf, Pos, 4, "u32"),
    bytes_u32_at(Buf, Pos).

%% Bounds-check and read a little-endian u64 from a binary buffer at pos (returns BigInt for values >= 2^60).
% -spec xal_read_u64_at(string(), integer()) -> any().
xal_read_u64_at(Buf, Pos) ->
    xal_check_range(Buf, Pos, 8, "u64"),
    bytes_u64_at(Buf, Pos).

%% Bounds-check and extract a binary slice of length rlen starting at pos.
% -spec xal_read_slice_at(string(), integer(), integer(), string()) -> string().
xal_read_slice_at(Buf, Pos, Rlen, What) ->
    xal_check_range(Buf, Pos, Rlen, What),
    xal_slice_opt(Buf, Pos, al_wrap((Pos + Rlen))).

%% Decode a length-prefixed string and its next offset, checking both fields against one buffer length.
% local
% -spec xal_read_str_at(string(), integer()) -> any().
xal_read_str_at(Buf, Pos) ->
    N = al_len(Buf),
    case ((Pos < 0) orelse (Pos > al_wrap((N - 4)))) of
        true -> error("Truncated or malformed binary u32");
        false ->
            Slen = bytes_u32_at(Buf, Pos),
            S0 = al_wrap((Pos + 4)),
            case ((Slen > 268435456) orelse (Slen > al_wrap((N - S0)))) of
                true -> error("Truncated or malformed binary string");
                false ->
                    S1 = al_wrap((S0 + Slen)),
                    {values, case (Slen =:= 0) of
    true -> "";
    false -> al_sub(Buf, S0, S1)
end, S1}
            end
    end.

%% 2-level 256-way vector (O(1) lookup, <= 2KB stack for any size!)
%% Split up to remaining elements off the front of a list for 256-way vector chunking.
% -spec xal_split_prefix(list(A), integer(), list(A)) -> any().
xal_split_prefix(Xs, Remaining, Acc) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse (Remaining =< 0)) of
        true -> {values, lists:reverse(Acc), Xs};
        false -> xal_split_prefix(al_cdr(Xs), al_wrap((Remaining - 1)), al_cons(al_car(Xs), Acc))
    end.

%% Partition a flat list into 256-element vector blocks to build a bounded-stack 2-level vector.
% -spec xal_v256_chunks(list(A), list(list(A))) -> list(list(A)).
xal_v256_chunks(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_apply(vec, lists:reverse(Acc));
        false ->
            {values, Blk, Rem} = xal_split_prefix(Xs, 256, nil),
            xal_v256_chunks(Rem, al_cons(al_apply(vec, Blk), Acc))
    end.

%% Convert a list into a 2-level 256-way vector for O(1) indexed relocation lookup.
% -spec xal_list_to_v256(list(A)) -> list(list(A)).
xal_list_to_v256(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_vec([]);
        false -> xal_v256_chunks(Xs, nil)
    end.

%% Bounds-checked O(1) lookup into a 2-level 256-way vector by flat index.
% -spec xal_v256_ref(list(list(A)), integer()) -> A.
xal_v256_ref(V, Idx) ->
    Hi = (Idx bsr 8),
    Lo = (Idx band 255),
    case ((Idx < 0) orelse (Hi >= al_len(V))) of
        true -> error("Relocation symbol index out of bounds");
        false ->
            Blk = al_at(V, Hi),
            case (Lo >= al_len(Blk)) of
                true -> error("Relocation symbol index out of bounds");
                false -> al_at(Blk, Lo)
            end
    end.

%% String comparison & 100% tail-recursive natural bottom-up merge sort
%% Compare bytes from the first nonmatching word or the remaining short suffix.
% -spec xal_str_cmp_byte_loop(string(), string(), integer(), integer()) -> integer().
xal_str_cmp_byte_loop(A, B, I, Lim) ->
    case (I >= Lim) of
        true -> 0;
        false ->
            Ca = al_at(A, I),
            Cb = al_at(B, I),
            case (Ca =:= Cb) of
                true -> xal_str_cmp_byte_loop(A, B, al_wrap((I + 1)), Lim);
                false -> case (Ca < Cb) of
                    true -> -1;
                    false -> 1
                end
            end
    end.

%% Skip equal four-byte chunks of shared prefixes without changing byte order on a mismatch.
% -spec xal_str_cmp_loop(string(), string(), integer(), integer()) -> integer().
xal_str_cmp_loop(A, B, I, Lim) ->
    case ((al_wrap((I + 4)) =< Lim) andalso (bytes_u32_at(A, I) =:= bytes_u32_at(B, I))) of
        true -> xal_str_cmp_loop(A, B, al_wrap((I + 4)), Lim);
        false -> xal_str_cmp_byte_loop(A, B, I, Lim)
    end.

%% Return true if string a is lexicographically less than string b.
% -spec xal_str_lt_(string(), string()) -> boolean().
xal_str_lt_(A, B) ->
    La = al_len(A),
    Lb = al_len(B),
    Lim = case (La < Lb) of
        true -> La;
        false -> Lb
    end,
    C = xal_str_cmp_loop(A, B, 0, Lim),
    case (C =:= 0) of
        true -> (La < Lb);
        false -> (C < 0)
    end.

%% Merge two sorted lists of (string . value) pairs in ascending car order.
% -spec xal_merge_str_car(list({string(), V}), list({string(), V}), list({string(), V})) -> list({string(), V}).
xal_merge_str_car(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xal_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xal_rev_append(Acc, A);
            false -> case al_truthy(xal_str_lt_(caar(B), caar(A))) of
                true -> xal_merge_str_car(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xal_merge_str_car(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Pairwise-merge adjacent sorted runs of (string . value) pairs.
% -spec xal_merge_str_pass(list(list({string(), V})), list(list({string(), V}))) -> list(list({string(), V})).
xal_merge_str_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xal_merge_str_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xal_merge_str_car(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Extract ascending natural runs from a list of (string . value) pairs for bottom-up merge sort.
% -spec xal_runs_str_car(list({string(), V}), list({string(), V}), list(list({string(), V}))) -> list(list({string(), V})).
xal_runs_str_car(Xs, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse
                (not al_truthy(xal_str_lt_(al_car(X), caar(CurRev))))) of
                true -> xal_runs_str_car(al_cdr(Xs), al_cons(X, CurRev), Runs);
                false -> xal_runs_str_car(al_cdr(Xs), [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end.

%% Repeatedly merge sorted (string . value) runs until a single sorted list remains.
% -spec xal_msort_str_runs(list(list({string(), V}))) -> list({string(), V}).
xal_msort_str_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xal_msort_str_runs(xal_merge_str_pass(Runs, nil))
        end
    end.

%% Tail-recursively sort an association list by ascending string key for deterministic output.
% -spec xal_sort_by_car_str(list({string(), V})) -> list({string(), V}).
xal_sort_by_car_str(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xal_msort_str_runs(xal_runs_str_car(Xs, nil, nil))
    end.

%% Merge two sorted lists of strings in ascending lexicographical order.
% -spec xal_merge_str_list(xal_strlist(), xal_strlist(), xal_strlist()) -> xal_strlist().
xal_merge_str_list(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xal_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xal_rev_append(Acc, A);
            false -> case al_truthy(xal_str_lt_(al_car(B), al_car(A))) of
                true -> xal_merge_str_list(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xal_merge_str_list(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Pairwise-merge adjacent sorted runs of strings.
% -spec xal_merge_str_list_pass(list(xal_strlist()), list(xal_strlist())) -> list(xal_strlist()).
xal_merge_str_list_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xal_merge_str_list_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xal_merge_str_list(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Extract ascending natural runs from a string list for bottom-up merge sort.
% -spec xal_runs_str_list(xal_strlist(), xal_strlist(), list(xal_strlist())) -> list(xal_strlist()).
xal_runs_str_list(Xs, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse (not al_truthy(xal_str_lt_(X, al_car(CurRev))))) of
                true -> xal_runs_str_list(al_cdr(Xs), al_cons(X, CurRev), Runs);
                false -> xal_runs_str_list(al_cdr(Xs), [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end.

%% Repeatedly merge sorted string runs until one sorted list remains.
% -spec xal_msort_str_list_runs(list(xal_strlist())) -> xal_strlist().
xal_msort_str_list_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xal_msort_str_list_runs(xal_merge_str_list_pass(Runs, nil))
        end
    end.

%% Tail-recursively sort a list of strings lexicographically for canonical cache/table hashing.
% -spec xal_sort_str_list(xal_strlist()) -> xal_strlist().
xal_sort_str_list(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xal_msort_str_list_runs(xal_runs_str_list(Xs, nil, nil))
    end.

%% Merge two sorted lists of (fixnum . value) pairs in ascending car order.
% -spec xal_merge_fx_car(list({integer(), V}), list({integer(), V}), list({integer(), V})) -> list({integer(), V}).
xal_merge_fx_car(A, B, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xal_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xal_rev_append(Acc, A);
            false -> case (caar(B) < caar(A)) of
                true -> xal_merge_fx_car(A, al_cdr(B), al_cons(al_car(B), Acc));
                false -> xal_merge_fx_car(al_cdr(A), B, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Pairwise-merge adjacent sorted runs of (fixnum . value) pairs.
% -spec xal_merge_fx_pass(list(list({integer(), V})), list(list({integer(), V}))) -> list(list({integer(), V})).
xal_merge_fx_pass(Runs, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xal_merge_fx_pass(
                al_cdr(al_cdr(Runs)),
                al_cons(xal_merge_fx_car(al_car(Runs), al_car(al_cdr(Runs)), nil), Acc)
            )
        end
    end.

%% Extract ascending natural runs from a list of (fixnum . value) pairs.
% -spec xal_runs_fx_car(list({integer(), V}), list({integer(), V}), list(list({integer(), V}))) -> list(list({integer(), V})).
xal_runs_fx_car(Xs, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse (al_car(X) >= caar(CurRev))) of
                true -> xal_runs_fx_car(al_cdr(Xs), al_cons(X, CurRev), Runs);
                false -> xal_runs_fx_car(al_cdr(Xs), [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end.

%% Repeatedly merge sorted (fixnum . value) runs until one sorted list remains.
% -spec xal_msort_fx_runs(list(list({integer(), V}))) -> list({integer(), V}).
xal_msort_fx_runs(Runs) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xal_msort_fx_runs(xal_merge_fx_pass(Runs, nil))
        end
    end.

%% Sort relocation or offset pairs in ascending fixnum order for single-pass binary patching.
% -spec xal_sort_by_car_fx(list({integer(), V})) -> list({integer(), V}).
xal_sort_by_car_fx(Xs) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xal_msort_fx_runs(xal_runs_fx_car(Xs, nil, nil))
    end.

%% Sort job vectors descending by slot `slot` (for LPT scheduling)
%% Merge two descending-sorted lists of vectors keyed by fixnum element at slot.
% -spec xal_merge_vdesc(xal_veclist(), xal_veclist(), integer(), xal_veclist()) -> xal_veclist().
xal_merge_vdesc(A, B, Slot, Acc) ->
    case (A =:= nil orelse A =:= []) of
        true -> xal_rev_append(Acc, B);
        false -> case (B =:= nil orelse B =:= []) of
            true -> xal_rev_append(Acc, A);
            false -> case (al_at(al_car(B), Slot) > al_at(al_car(A), Slot)) of
                true -> xal_merge_vdesc(A, al_cdr(B), Slot, al_cons(al_car(B), Acc));
                false -> xal_merge_vdesc(al_cdr(A), B, Slot, al_cons(al_car(A), Acc))
            end
        end
    end.

%% Pairwise-merge adjacent descending-sorted vector runs by slot.
% -spec xal_merge_vdesc_pass(list(xal_veclist()), integer(), list(xal_veclist())) -> list(xal_veclist()).
xal_merge_vdesc_pass(Runs, Slot, Acc) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> lists:reverse(Acc);
        false -> case al_null(al_cdr(Runs)) of
            true -> lists:reverse(al_cons(al_car(Runs), Acc));
            false -> xal_merge_vdesc_pass(
                al_cdr(al_cdr(Runs)),
                Slot,
                al_cons(xal_merge_vdesc(al_car(Runs), al_car(al_cdr(Runs)), Slot, nil), Acc)
            )
        end
    end.

%% Extract descending natural runs of job vectors by slot for Longest-Processing-Time scheduling.
% -spec xal_runs_vdesc(xal_veclist(), integer(), xal_veclist(), list(xal_veclist())) -> list(xal_veclist()).
xal_runs_vdesc(Xs, Slot, CurRev, Runs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true ->
            lists:reverse(case (CurRev =:= nil orelse CurRev =:= []) of
    true -> Runs;
    false -> al_cons(lists:reverse(CurRev), Runs)
end);
        false ->
            X = al_car(Xs),
            case ((CurRev =:= nil orelse CurRev =:= []) orelse (al_at(X, Slot) =< al_at(al_car(CurRev), Slot))) of
                true -> xal_runs_vdesc(al_cdr(Xs), Slot, al_cons(X, CurRev), Runs);
                false -> xal_runs_vdesc(al_cdr(Xs), Slot, [X], al_cons(lists:reverse(CurRev), Runs))
            end
    end.

%% Repeatedly merge descending vector runs until a single sorted list remains.
% -spec xal_msort_vdesc_runs(list(xal_veclist()), integer()) -> xal_veclist().
xal_msort_vdesc_runs(Runs, Slot) ->
    case (Runs =:= nil orelse Runs =:= []) of
        true -> nil;
        false -> case al_null(al_cdr(Runs)) of
            true -> al_car(Runs);
            false -> xal_msort_vdesc_runs(xal_merge_vdesc_pass(Runs, Slot, nil), Slot)
        end
    end.

%% Sort parallel compile job vectors descending by estimated cost (size) for LPT load balancing.
% -spec xal_sort_vdesc(xal_veclist(), integer()) -> xal_veclist().
xal_sort_vdesc(Xs, Slot) ->
    case ((Xs =:= nil orelse Xs =:= []) orelse al_null(al_cdr(Xs))) of
        true -> Xs;
        false -> xal_msort_vdesc_runs(xal_runs_vdesc(Xs, Slot, nil, nil), Slot)
    end.

%% Path Helpers
%% Scan backward from index i to find the last occurrence of byte b, or -1 if absent.
% -spec xal_rfind_byte(string(), integer(), integer()) -> integer().
xal_rfind_byte(S, B, I) ->
    case (I < 0) of
        true -> -1;
        false -> case (al_at(S, I) =:= B) of
            true -> I;
            false -> xal_rfind_byte(S, B, al_wrap((I - 1)))
        end
    end.

%% Return the parent directory portion of a POSIX path.
% -spec xal_path_dirname(string()) -> string().
xal_path_dirname(P) ->
    N = al_len(P),
    Idx = xal_rfind_byte(P, 47, al_wrap((N - 1))),
    case (Idx < 0) of
        true -> ".";
        false -> case (Idx =:= 0) of
            true -> "/";
            false -> al_sub(P, 0, Idx)
        end
    end.

%% Return the final filename component of a POSIX path.
% -spec xal_path_basename(string()) -> string().
xal_path_basename(P) ->
    N = al_len(P),
    Idx = xal_rfind_byte(P, 47, al_wrap((N - 1))),
    case (Idx < 0) of
        true -> P;
        false -> al_sub(P, al_wrap((Idx + 1)), N)
    end.

%% Join two path components with a single slash, omitting empty or '.' prefixes.
% -spec xal_path_join(string(), string()) -> string().
xal_path_join(A, B) ->
    La = al_len(A),
    case ((La =:= 0) orelse (A =:= ".")) of
        true -> B;
        false -> case (al_at(A, al_wrap((La - 1))) =:= 47) of
            true -> (A ++ B);
            false -> (A ++ "/" ++ B)
        end
    end.

%% Strip the trailing '.ext' suffix from a filename when a dot appears after index 0.
% -spec xal_strip_ext(string()) -> string().
xal_strip_ext(Name) ->
    N = al_len(Name),
    Idx = xal_rfind_byte(Name, 46, al_wrap((N - 1))),
    case (Idx > 0) of
        true -> al_sub(Name, 0, Idx);
        false -> Name
    end.

%% Check whether a byte is safe for sanitized cache filenames (alphanumeric, '_', '-', '.').
% -spec xal_is_stem_ok(integer()) -> boolean().
xal_is_stem_ok(C) ->
    (((C >= 48) andalso (C =< 57)) orelse
        ((C >= 65) andalso (C =< 90)) orelse
        ((C >= 97) andalso (C =< 122)) orelse
        (C =:= 95) orelse
        (C =:= 45) orelse
        (C =:= 46)).

%% Collapse runs of unsafe path characters into single underscores to form a safe cache stem.
% -spec xal_safe_stem_loop(string(), integer(), integer(), boolean(), xal_strlist()) -> string().
xal_safe_stem_loop(S, I, N, InBad, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            C = al_at(S, I),
            case al_truthy(xal_is_stem_ok(C)) of
                true -> xal_safe_stem_loop(S, al_wrap((I + 1)), N, nil, al_cons(bytes_byte(C), Acc));
                false -> case al_truthy(InBad) of
                    true -> xal_safe_stem_loop(S, al_wrap((I + 1)), N, true, Acc);
                    false -> xal_safe_stem_loop(S, al_wrap((I + 1)), N, true, al_cons("_", Acc))
                end
            end
    end.

%% Sanitize a source filename stem for cache artifact naming, using fallback if empty.
% -spec xal_safe_stem(string(), string()) -> string().
xal_safe_stem(Raw, Fallback) ->
    Res = xal_safe_stem_loop(Raw, 0, al_len(Raw), nil, nil),
    case (al_len(Res) =:= 0) of
        true -> Fallback;
        false -> Res
    end.

%% Create each missing directory prefix along dir using sys-mkdir.
% !caps: !fs-rw
% -spec xal_mkdir_p_loop(string(), integer(), integer()) -> boolean().
xal_mkdir_p_loop(Dir, Pos, N) ->
    case (Pos >= N) of
        true -> sys_mkdir(Dir);
        false ->
            Sl = string_find(Dir, "/", Pos),
            case (Sl < 0) of
                true -> sys_mkdir(Dir);
                false ->
                    case (Sl > 0) of
                        true -> sys_mkdir(al_sub(Dir, 0, Sl));
                        false -> nil
                    end,
                    xal_mkdir_p_loop(Dir, al_wrap((Sl + 1)), N)
            end
    end.

%% Ensure a directory and all its parents exist on disk.
% !caps: !fs
% -spec xal_mkdir_p(string()) -> boolean().
xal_mkdir_p(Dir) ->
    case ((Dir =:= "") orelse (Dir =:= ".") orelse (Dir =:= "/")) of
        true -> true;
        false ->
            St = sys_stat(Dir),
            case (al_truthy(St) andalso al_truthy(al_nth(3, St))) of
                true -> true;
                false -> xal_mkdir_p_loop(Dir, 1, al_len(Dir))
            end
    end.

%% Write bytes to a timestamped temp file beside path and atomically rename into place.
% !caps: (!io !fs)
% -spec xal_atomic_write_ts(string(), string(), integer(), string(), string()) -> boolean().
xal_atomic_write_ts(Data, Path, Mode, Tag, Ts) ->
    Dir = xal_path_dirname(Path),
    Base = xal_path_basename(Path),
    Tmp = xal_path_join(Dir, (".tmp_" ++ Tag ++ "_" ++ Ts ++ "_" ++ Base)),
    xal_mkdir_p(Dir),
    bytes_write_file(Data, Tmp, Mode),
    case al_truthy(sys_rename(Tmp, Path)) of
        true -> true;
        false ->
            sys_unlink(Tmp),
            nil
    end.

%% Atomically write a file using the current nanosecond clock to disambiguate temp names.
% !caps: (!io !fs)
% -spec xal_atomic_write(string(), string(), integer(), string()) -> boolean().
xal_atomic_write(Data, Path, Mode, Tag) ->
    xal_atomic_write_ts(Data, Path, Mode, Tag, al_str(sys_time_ns())).

%% Construct the domain-separated HMAC-SHA256 input binding an artifact's basename and exact bytes.
% -spec xal_mac_msg(string(), string()) -> string().
xal_mac_msg(Path, Data) ->
    Base = xal_path_basename(Path),
    bytes_concat(["alien-xao-cache-v1\n", al_str(al_len(Base)), ":", Base, "\n", Data]).

%% Derive the sidecar HMAC-SHA256 tag path ('<path>.mac') for a cached artifact.
% -spec xal_mac_path(string()) -> string().
xal_mac_path(Path) ->
    (Path ++ ".mac").

%% sys-lstat under xa-try: the stat record, nil when the path is missing, or 'err when the probe itself traps
%% (EACCES, ENOTDIR, ELOOP, ENAMETOOLONG), so native path walkers fail closed instead of dying with a raw LispError.
% !caps: (!fs-ro !try)
% -spec xal_lstat_or_err(string()) -> any().
xal_lstat_or_err(P) ->
    R = al_try(fun() -> sys_lstat(P) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> err
    end.

%% sys-stat under xa-try that reports an inaccessible path (EACCES, ENOTDIR, ELOOP) like a missing one (nil).
% !caps: (!fs-ro !try)
% -spec xal_stat_quiet(string()) -> any().
xal_stat_quiet(P) ->
    R = al_try(fun() -> sys_stat(P) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% sys-lstat under xa-try that reports an inaccessible path like a missing one (nil).
% !caps: (!fs-ro !try)
% -spec xal_lstat_quiet(string()) -> any().
xal_lstat_quiet(P) ->
    R = xal_lstat_or_err(P),
    case (R =:= err) of
        true -> nil;
        false -> R
    end.

%% sys-readlink under xa-try, returning nil when the link cannot be read.
% !caps: (!fs-ro !try)
% -spec xal_readlink_quiet(string()) -> any().
xal_readlink_quiet(P) ->
    R = al_try(fun() -> sys_readlink(P) end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% Test whether a stat record represents a regular file (S_IFREG), excluding directories, FIFOs, sockets, and devices.
% -spec xal_reg_stat_p(any()) -> boolean().
xal_reg_stat_p(St) ->
    ((not (St =:= nil orelse St =:= [])) andalso ((al_nth(2, St) band 61440) =:= 32768)).

%% Read a regular file under xa-try, returning nil if missing, non-regular (dir/FIFO/device), or unreadable.
% !caps: (!fs-ro !try)
% -spec xal_read_regular(string()) -> any().
xal_read_regular(Path) ->
    St = xal_stat_quiet(Path),
    case (not al_truthy(xal_reg_stat_p(St))) of
        true -> nil;
        false -> xal_read_input(Path)
    end.

%% Return data only when mac is the 32-byte HMAC-SHA256 tag of exactly these bytes under key; else nil.
% local
% -spec xal_mac_verified(string(), string(), any(), any()) -> any().
xal_mac_verified(Key, Path, Data, Mac) ->
    case (al_truthy(Data) andalso
        al_truthy(Mac) andalso
        (al_len(Mac) =:= 32) andalso
        (Mac =:= hmac_sha256(Key, xal_mac_msg(Path, Data)))) of
        true -> Data;
        false -> nil
    end.

%% Returns the file bytes only if a valid tag for exactly these bytes exists; else nil.
% !caps: (!fs-ro !try)
% -spec xal_read_authentic(string(), string()) -> any().
xal_read_authentic(Key, Path) ->
    xal_mac_verified(Key, Path, xal_read_regular(Path), xal_read_regular(xal_mac_path(Path))).

%% Verify an artifact's 32-byte HMAC-SHA256 sidecar without !try, returning its bytes or nil on mismatch.
% !caps: !fs-ro
% -spec xal_read_authentic_notry(string(), string()) -> any().
xal_read_authentic_notry(Key, Path) ->
    xal_mac_verified(Key, Path, xal_read_input_notry(Path), xal_read_input_notry(xal_mac_path(Path))).

%% Return true if a cached file exists and passes HMAC-SHA256 authentication under key.
% !caps: (!fs-ro !try)
% -spec xal_authentic_p(string(), string()) -> boolean().
xal_authentic_p(Key, Path) ->
    (not al_null(xal_read_authentic(Key, Path))).

%% Keep the authenticated object bytes for decoding after the entire plan has passed validation.
% !caps: (!fs-ro !try)
% -spec xal_read_plan_objects(string(), xal_strlist(), xal_strlist()) -> any().
xal_read_plan_objects(Key, Paths, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> {values, lists:reverse(Acc), true};
        false ->
            Raw = xal_read_authentic(Key, al_car(Paths)),
            case (Raw =:= nil orelse Raw =:= []) of
                true -> {values, nil, nil};
                false -> xal_read_plan_objects(Key, al_cdr(Paths), al_cons(Raw, Acc))
            end
    end.

%% Actor worker authenticating plan .xao2 object files in parallel until receiving nil shutdown (catching I/O traps cleanly).
% !caps: (!fs-ro !actors !try)
xal_plan_obj_worker(Parent, Key) ->
    Cont = receive
        nil -> nil;
        Job -> R = al_try(fun() -> xal_read_authentic_notry(Key, al_cdr(Job)) end),
        Raw = case (al_at(R, 0) =:= ok) of
            true -> al_at(R, 1);
            false -> nil
        end,
        (Parent ! al_vec([ok, self(), al_car(Job), Raw])),
        true
    end,
    case al_truthy(Cont) of
        true -> xal_plan_obj_worker(Parent, Key);
        false -> nil
    end.

%% Spawn n actor workers for parallel plan-object HMAC authentication.
% !caps: (!fs-ro !actors !try)
xal_spawn_plan_workers(Parent, Key, N, Acc) ->
    case (N =< 0) of
        true -> Acc;
        false ->
            xal_spawn_plan_workers(
                Parent,
                Key,
                al_wrap((N - 1)),
                al_cons(spawn(fun() -> xal_plan_obj_worker(Parent, Key) end), Acc)
            )
    end.

%% Coordinator loop feeding indexed plan object paths to workers and collecting authenticated byte buffers.
% !caps: !actors
xal_plan_pool_loop(RemJobs, Pending, ResMap) ->
    case (Pending =< 0) of
        true -> ResMap;
        false ->
            Msg = receive
                {al_vec, [ok, Wpid, Idx, Raw]} -> al_vec([Wpid, Idx, Raw])
            end,
            Wpid_1 = al_at(Msg, 0),
            Idx_1 = al_at(Msg, 1),
            Raw_1 = al_at(Msg, 2),
            Nmap = al_put(ResMap, Idx_1, Raw_1),
            case (RemJobs =:= nil orelse RemJobs =:= []) of
                true ->
                    (Wpid_1 ! nil),
                    xal_plan_pool_loop(nil, al_wrap((Pending - 1)), Nmap);
                false ->
                    (Wpid_1 ! al_car(RemJobs)),
                    xal_plan_pool_loop(al_cdr(RemJobs), Pending, Nmap)
            end
    end.

%% Build indexed `(idx . path)` jobs for parallel plan-object authentication.
xal_mk_idx_path_jobs(Paths, Idx, Acc) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_mk_idx_path_jobs(al_cdr(Paths), al_wrap((Idx + 1)), al_cons(al_cons(Idx, al_car(Paths)), Acc))
    end.

%% Reassemble indexed plan-object byte buffers in exact order, returning `(values nil nil)` if any failed auth.
xal_collect_plan_raws(ResMap, I, N, Acc) ->
    case (I >= N) of
        true -> {values, lists:reverse(Acc), true};
        false ->
            Raw = maps:get(I, ResMap, nil),
            case (Raw =:= nil orelse Raw =:= []) of
                true -> {values, nil, nil};
                false -> xal_collect_plan_raws(ResMap, al_wrap((I + 1)), N, al_cons(Raw, Acc))
            end
    end.

%% Authenticate every plan object. Only dispatch actors when count and byte volume justify copying results.
% local
% !caps: (!fs-ro !actors !try)
% -spec xal_read_plan_objects_par(string(), xal_strlist(), integer(), boolean()) -> any().
xal_read_plan_objects_par(Key, Paths, Workers, ParallelWork) ->
    N = xal_list_len(Paths),
    case ((not al_truthy(ParallelWork)) orelse (Workers =< 1) orelse (N < 16)) of
        true -> xal_read_plan_objects(Key, Paths, nil);
        false ->
            Jobs = xal_mk_idx_path_jobs(Paths, 0, nil),
            Nw = xal_min2(Workers, N),
            Pids = xal_spawn_plan_workers(self(), Key, Nw, nil),
            {values, Rem, Pend} = xal_dispatch_init(Pids, Jobs, 0),
            ResMap = xal_plan_pool_loop(Rem, Pend, #{}),
            xal_collect_plan_raws(ResMap, 0, N, nil)
    end.

%% Atomically write a cached artifact and its mode-0600 HMAC-SHA256 sidecar tag.
% !caps: (!io !fs)
% -spec xal_atomic_write_auth_ts(string(), string(), string(), integer(), string(), string()) -> boolean().
xal_atomic_write_auth_ts(Key, Data, Path, Mode, Tag, Ts) ->
    case al_truthy(xal_atomic_write_ts(Data, Path, Mode, Tag, Ts)) of
        true ->
            xal_atomic_write_ts(
                hmac_sha256(Key, xal_mac_msg(Path, Data)),
                xal_mac_path(Path),
                384,
                (Tag ++ "m"),
                Ts
            );
        false -> nil
    end.

%% Atomically write an authenticated cache artifact and sidecar tag using a fresh timestamp.
% !caps: (!io !fs)
% -spec xal_atomic_write_auth(string(), string(), string(), integer(), string()) -> boolean().
xal_atomic_write_auth(Key, Data, Path, Mode, Tag) ->
    xal_atomic_write_auth_ts(Key, Data, Path, Mode, Tag, al_str(sys_time_ns())).

%% Return a POSIX shell snippet setting $me to effective UID via /proc/self/status with /usr/bin/id fallback.
% -spec xal_sh_me_script() -> string().
xal_sh_me_script() ->
    "me=; if [ -r /proc/self/status ]; then while IFS= read -r _sl; do case $_sl in Uid:*) set -- $_sl; me=$3; break;; esac; done < /proc/self/status; fi; [ -n \"$me\" ] || me=$(/usr/bin/id -u); ".

%% Keep BSD detection and the narrowly allowed, root-owned Apple path aliases in one shell fragment.
% local
% -spec xal_bsd_host_script() -> string().
xal_bsd_host_script() ->
    ("xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; " ++ "os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; [ \"$(/usr/bin/stat -f %u -- \"$1\")\" = 0 ] || return 1; case $(/usr/bin/readlink \"$1\") in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; for _pv in /private \"/private$1\"; do [ -d \"$_pv\" ] && [ ! -L \"$_pv\" ] && [ \"$(/usr/bin/stat -f %u -- \"$_pv\")\" = 0 ] || return 1; done; }; ").

%% Translate the linker's three stat formats and absolute utility paths without changing the GNU invocations.
% local
% -spec xal_bsd_stat_script() -> string().
xal_bsd_stat_script() ->
    ("st() { _fmt=$1; shift; if ! xp_bsd; then /usr/bin/stat -c \"$_fmt\" -- \"$@\"; return; fi; case $_fmt in '%u %a') _fmt='%u @%Mp%Lp';; '%u %a %h') _fmt='%u @%Mp%Lp %l';; '%u %a %h %F') _fmt='%u @%Mp%Lp %l %HT';; *) return 1;; esac; _raw=$(LC_ALL=C /usr/bin/stat -f \"$_fmt\" -- \"$@\") || return 1; printf '%s\\n' \"$_raw\" | /usr/bin/sed -e 's/ @0*\\([0-7]\\)/ \\1/' -e 's/ Regular File$/ regular file/'; }; " ++ "_mkdir() { if xp_bsd; then /bin/mkdir -p -- \"$1\"; else /usr/bin/mkdir -p -- \"$1\"; fi; }; " ++ "_key_cat() { if xp_bsd; then /bin/cat -- \"$1\"; else /usr/bin/cat -- \"$1\"; fi; }; " ++ "_mktemp() { if xp_bsd; then /usr/bin/mktemp \"$@\"; elif [ $# -eq 1 ]; then /usr/bin/mktemp -- \"$1\"; else /usr/bin/mktemp -d -- \"$2\"; fi; }; ").

%% Resolve missing paths and symlink chains on BSD while retaining GNU realpath's batched Linux path.
% local
% -spec xal_bsd_realpath_script() -> string().
xal_bsd_realpath_script() ->
    ("_rp_one() ( _todo=$1; _cur=; _hops=0; _nl=$(printf '\\n.'); _nl=${_nl%.}; case $_todo in '') return 1;; /*) ;; *) _cwd=$(pwd -P && printf .) || return 1; _todo=${_cwd%\"$_nl.\"}/$_todo;; esac; " ++ "while [ -n \"$_todo\" ]; do case $_todo in *\"$_nl\"*) return 1;; esac; _s=${_todo%%/*}; case $_todo in */*) _todo=${_todo#*/};; *) _todo=;; esac; case $_s in ''|.) continue;; ..) _cur=${_cur%/*}; continue;; esac; _next=$_cur/$_s; " ++ "if [ -L \"$_next\" ]; then _hops=$((_hops+1)); [ \"$_hops\" -le 40 ] || return 1; _link=$(/usr/bin/readlink \"$_next\" && printf .) || return 1; _link=${_link%\"$_nl.\"}; case $_link in '') return 1;; /*) _cur=;; esac; _todo=$_link/$_todo; else _cur=$_next; fi; done; printf '%s\\n' \"${_cur:-/}\"; ); _rp_m() { if ! xp_bsd; then /usr/bin/realpath -m -- \"$@\"; return; fi; for _path do _rp_one \"$_path\" || return 1; done; }; ").

%% Select the BSD directory-service checks only on macOS, rejecting ambiguous, nested or shared primary groups.
% local
% -spec xal_bsd_pgsafe_script() -> string().
xal_bsd_pgsafe_script() ->
    ("pg_bsd() ( unset IFS; set -f; g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; case $gn in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; case $n in ''|*[!a-zA-Z0-9_.-]*) return 1;; esac; [ -n \"$g\" ] && [ \"$(/usr/bin/stat -f %g -- \"$1\")\" = \"$g\" ] && [ $((0$2 & 002)) -eq 0 ] || return 1; " ++ "record=$(/usr/bin/dscl . -read /Groups/\"$gn\") || return 1; printf '%s\\n' \"$record\" | /usr/bin/awk -v g=\"$g\" -v n=\"$n\" '/^[^[:space:]]/ { attr=$1 } /^PrimaryGroupID:/ { gids++; if (NF != 2 || $2 != g) bad=1 } /^GroupMembership:/ { members++; if (NF > 2 || (NF == 2 && $2 != n)) bad=1 } /^(GroupMembers|NestedGroups):/ { if (NF > 1) bad=1 } /^[[:space:]]/ && attr ~ /^(PrimaryGroupID|GroupMembership|GroupMembers|NestedGroups):$/ { bad=1 } END { exit (bad || gids != 1 || members > 1) }' || return 1; " ++ "members=$(/usr/bin/dscl /Search -read /Groups/\"$gn\" GroupMembership NestedGroups 2>&1) || return 1; printf '%s\\n' \"$members\" | /usr/bin/awk -v n=\"$n\" '$0 == \"GroupMembership:\" || $0 == \"GroupMembership: \" n || $0 == \"No such key: GroupMembership\" { m++; next } $0 == \"NestedGroups:\" || $0 == \"No such key: NestedGroups\" { nested++; next } { bad=1 } END { exit (bad || m != 1 || nested > 1) }' || return 1; " ++ "for node in . /Search; do for kind in Groups Users; do hits=$(/usr/bin/dscl \"$node\" -search /\"$kind\" PrimaryGroupID \"$g\" 2>&1 && printf .) || return 1; want=$gn; [ \"$kind\" = Groups ] || want=$n; " ++ "printf '%s\\n' \"$hits\" | /usr/bin/awk -v n=\"$want\" -v g=\"$g\" 'NR == 1 && (\"n\" $1) == (\"n\" n) && $0 ~ /^[^[:blank:]]+[[:blank:]]+PrimaryGroupID = \\($/ { next } NR == 2 && $0 ~ /^[[:blank:]]+[0-9]+$/ && (\"g\" $1) == (\"g\" g) { next } NR == 3 && $0 == \")\" { next } NR == 4 && $0 == \".\" { next } { bad=1 } END { exit (bad || NR != 4) }' || return 1; done; done; ); pg_safe() { if xp_bsd; then pg_bsd \"$@\"; else pgsafe \"$@\"; fi; }; ").

%% Return the POSIX shell definition of chk_pfx(), which fails when any prefix of a (logical-$PWD-expanded) path is a symlink.
% -spec xal_chk_pfx_script() -> string().
xal_chk_pfx_script() ->
    "chk_pfx() { p=\"$1\"; while [ \"${#p}\" -gt 1 ]; do case \"$p\" in */) p=\"${p%/}\";; *) break;; esac; done; case \"$p\" in /*) ;; *) lp=$(pwd -L 2>/dev/null) || return 1; case \"$lp\" in /) p=\"/$p\";; *) p=\"$lp/$p\";; esac ;; esac; cur=\"/\"; p=\"${p#/}\"; while [ -n \"$p\" ]; do seg=\"${p%%/*}\"; if [ \"$seg\" = \"$p\" ]; then p=\"\"; else p=\"${p#*/}\"; fi; case \"$seg\" in ''|.) continue ;; ..) if [ \"$cur\" != \"/\" ]; then cur=\"${cur%/*}\"; [ -n \"$cur\" ] || cur=\"/\"; fi; continue ;; esac; if [ \"$cur\" = \"/\" ]; then cur=\"/$seg\"; else cur=\"$cur/$seg\"; fi; if [ -L \"$cur\" ]; then os_lnk \"$cur\" || return 1; cur=\"/private$cur\"; fi; done; return 0; }; ".

%% Return the POSIX shell definitions of pgdecide() and pgsafe() (single source of truth audited by xat-pg-fixtures-script).
% -spec xal_pgsafe_defs_script() -> string().
xal_pgsafe_defs_script() ->
    ("pgdecide() { dg=$1; dgn=$2; dn=$3; dme=$4; dgr=$5; dpw=$6; gc() { case $1 in 0) return 0;; [1-9]*) case $1 in *[!0-9]*) return 1;; esac; [ ${#1} -le 10 ] && [ \"$1\" -le 4294967295 ];; *) return 1;; esac; }; gc \"$dg\" || return 1; [ -n \"$dgr\" ] && [ -n \"$dpw\" ] || return 1; nl=$(printf '\\n_'); nl=${nl%_}; cnt=0; own=0; bad=0; set -f; IFS=$nl; for l in $dgr; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*) ;; *) continue;; esac; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then cnt=$((cnt+1)); [ \"${l%%:*}\" = \"$dgn\" ] || bad=1; mem=${r#*:}; case $mem in ''|\"$dn\") ;; *) bad=1;; esac; fi; done; for l in $dpw; do case $l in ''|'#'*) continue;; esac; r=${l#*:}; r=${r#*:}; case $r in *:*:*) ;; *) continue;; esac; pu=${r%%:*}; r=${r#*:}; gv=${r%%:*}; gc \"$gv\" || { bad=1; continue; }; if [ \"$gv\" -eq \"$dg\" ]; then if [ \"$pu\" = \"$dme\" ]; then own=1; else bad=1; fi; fi; done; unset IFS; set +f; [ \"$cnt\" -eq 1 ] && [ \"$own\" -eq 1 ] && [ \"$bad\" -eq 0 ]; }; " ++ "pgsafe() { g=$(/usr/bin/id -g) && gn=$(/usr/bin/id -gn) && n=$(/usr/bin/id -un) || return 1; [ -n \"$g\" ] && [ -n \"$gn\" ] && [ -n \"$n\" ] || return 1; [ \"$(/usr/bin/stat -c %g -- \"$1\")\" = \"$g\" ] || return 1; [ $((0$2 & 002)) -eq 0 ] || return 1; [ -x /usr/bin/getent ] && [ -r /etc/group ] && [ -r /etc/passwd ] || return 1; gg=$(/usr/bin/getent group) || return 1; pp=$(/usr/bin/getent passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$gg\" \"$pp\" || return 1; eg=$(/usr/bin/cat /etc/group) || return 1; ep=$(/usr/bin/cat /etc/passwd) || return 1; pgdecide \"$g\" \"$gn\" \"$n\" \"$me\" \"$eg\" \"$ep\"; }; " ++ "").

%% Return the POSIX shell guard validating ancestor ownership and non-world/group-writable permissions (with UPG check) using one batched stat call.
xal_check_ancestors_script() ->
    (xal_pgsafe_defs_script() ++ xal_bsd_pgsafe_script() ++ "set --; parent=$directory; while :; do if [ -e \"$parent\" ]; then set -- \"$@\" \"$parent\"; fi; [ \"$parent\" != / ] || break; parent=${parent%/*}; parent=${parent:-/}; done; " ++ "if [ $# -gt 0 ]; then _st=$(st '%u %a' \"$@\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; for _p do _ln=${_st%%\"$_nl\"*}; _st=${_st#*\"$_nl\"}; owner=${_ln%% *}; mode=${_ln#* }; [ \"$owner\" = \"$me\" ] || [ \"$owner\" = 0 ]; [ $((0$mode & 022)) -eq 0 ] || [ $((0$mode & 01000)) -ne 0 ] || pg_safe \"$_p\" \"$mode\"; done; fi; ").

%% Return the shell script that verifies/generates the per-user 0600 XAO HMAC key outside the cache directory.
% -spec xal_cache_secret_script() -> string().
xal_cache_secret_script() ->
    ("set -eu; PATH=/usr/bin:/bin; umask 077; " ++ xal_bsd_host_script() ++ xal_bsd_stat_script() ++ xal_bsd_realpath_script() ++ xal_sh_me_script() ++ "if [ -n \"${ALIEN_XAO_KEY_FILE:-}\" ]; then kf=$ALIEN_XAO_KEY_FILE; kd=${kf%/*}; kd=${kd:-/}; else kd=${XDG_CONFIG_HOME:-${HOME:?HOME not set}/.config}/alien; kf=$kd/xao-cache.key; fi; case $kf in /*) ;; *) exit 1;; esac; while [ \"${kd%/}\" != \"$kd\" ] && [ \"$kd\" != / ]; do kd=${kd%/}; done; [ ! -L \"$kd\" ]; directory=$(_rp_m \"$kd\"); " ++ xal_check_ancestors_script() ++ "if [ -z \"${ALIEN_XAO_KEY_FILE:-}\" ] && [ ! -d \"$directory\" ]; then _mkdir \"$directory\"; fi; kd=$directory; kf=$kd/${kf##*/}; [ -d \"$kd\" ] && [ ! -L \"$kd\" ]; " ++ "if [ ! -e \"$kf\" ] && [ ! -L \"$kf\" ]; then t=$(_mktemp \"$kd/.key.XXXXXX\"); head -c 32 /dev/urandom | od -An -v -tx1 | tr -d ' \\n' > \"$t\"; { mv -n -- \"$t\" \"$kf\" || true; }; rm -f -- \"$t\"; fi; [ -f \"$kf\" ] && [ ! -L \"$kf\" ]; " ++ "_ks=$(st '%u %a %h' \"$kd\" \"$kf\"); _nl=$(printf '\\n_'); _nl=${_nl%_}; _l1=${_ks%%\"$_nl\"*}; _l2=${_ks#*\"$_nl\"}; set -- $_l1; [ \"$1\" = \"$me\" ]; [ $((0$2 & 022)) -eq 0 ]; set -- $_l2; [ \"$1\" = \"$me\" ]; [ $((0$2 & 077)) -eq 0 ]; [ \"$3\" = 1 ]; k=$(_key_cat \"$kf\"); [ ${#k} -ge 32 ]; printf '%s\\0%s' \"$kf\" \"$k\"").

%% Returns (values secret-or-nil key-path-or-nil err-or-nil)
%% Establish or load the private per-user HMAC cache key and return both the secret and its file path.
% !caps: !exec
xal_resolve_cache_secret_with_path() ->
    Res = sys_exec(["/bin/sh", "-c", xal_cache_secret_script()], ""),
    Out = al_car(al_cdr(Res)),
    Nul = case (al_car(Res) =:= 0) of
        true -> bytes_find_byte(Out, 0, 0);
        false -> -1
    end,
    case ((al_car(Res) =:= 0) andalso
        (Nul > 0) andalso
        (al_wrap((al_len(Out) - al_wrap((Nul + 1)))) >= 32)) of
        true -> {values, al_sub(Out, al_wrap((Nul + 1)), al_len(Out)), al_sub(Out, 0, Nul), nil};
        false -> {values, nil, nil, ("Cannot establish the private XAO cache authentication key (set ALIEN_XAO_KEY_FILE to a 0600 user-owned file in a private directory): " ++ xal_tail_str(al_nth(2, Res), 300))}
    end.

%% Verify output ancestor permissions and create a private 0700 staging directory beside the final ELF path.
% !caps: (!fs !exec)
% -spec xal_output_staging(string()) -> any().
xal_output_staging(Path) ->
    Dir = xal_path_dirname(Path),
    Check = ("set -eu; umask 077; " ++ xal_bsd_host_script() ++ xal_bsd_stat_script() ++ xal_bsd_realpath_script() ++ "directory=$(_rp_m \"$1\"); " ++ xal_sh_me_script() ++ xal_check_ancestors_script() ++ "[ -d \"$directory\" ] || _mkdir \"$directory\"; _mktemp -d \"$directory/.alien-xao.XXXXXXXX\""),
    Res = sys_exec(["/bin/sh", "-c", Check, "_", Dir], ""),
    Out = al_car(al_cdr(Res)),
    case ((not (al_car(Res) =:= 0)) orelse (al_len(Out) < 2)) of
        true -> {values, nil, "Cannot stage XAO output under an untrusted or inaccessible directory"};
        false -> {values, al_sub(Out, 0, al_wrap((al_len(Out) - 1))), nil}
    end.

%% Remove an empty staging directory via /bin/rmdir (falling back to /bin/rm -rf if files remain).
% !caps: !exec
xal_rm_empty_stage(Dir) ->
    case (al_truthy(Dir) andalso (al_len(Dir) > 0)) of
        true ->
            R = sys_exec(["/bin/rmdir", "--", Dir], ""),
            case (al_car(R) =:= 0) of
                true -> nil;
                false -> xal_rm_temp_dir(Dir)
            end;
        false -> nil
    end.

%% Write the ELF64 bytes (mode 0755) into an existing trusted staging dir, rename them beside it and drop the stage.
% local
% !caps: (!fs !exec !try)
% -spec xal_publish_from_staging(string(), string(), string()) -> boolean().
xal_publish_from_staging(Data, Path, Staging) ->
    File = xal_path_join(Staging, "elf"),
    Destination = xal_path_join(xal_path_dirname(Staging), xal_path_basename(Path)),
    Written = al_try(fun() -> bytes_write_file(Data, File, 493) end),
    Published = case (al_at(Written, 0) =:= ok) of true -> sys_rename(File, Destination); false -> nil end,
    xal_rm_empty_stage(Staging),
    Published.

%% Write the linked ELF64 executable (mode 0755) into a trusted staging dir and atomically rename it into place.
% !caps: (!fs !exec !try)
% -spec xal_publish_elf(string(), string()) -> boolean().
xal_publish_elf(Data, Path) ->
    {values, Staging, Err} = xal_output_staging(Path),
    case al_truthy(Err) of
        true -> nil;
        false -> xal_publish_from_staging(Data, Path, Staging)
    end.

%% Publish a linked ELF64 binary using preflight-verified private dir (zero forks) or pre-created staging dir.
% !caps: (!fs !exec !try)
xal_publish_elf_with_stage(Data, Path, StageInfo) ->
    case (StageInfo =:= nil orelse StageInfo =:= []) of
        true -> xal_publish_elf(Data, Path);
        false -> case (al_at(StageInfo, 0) =:= priv) of
            true -> Odir = al_at(StageInfo, 1),
            Ts = al_at(StageInfo, 2),
            Base = xal_path_basename(Path),
            Dest = xal_path_join(Odir, Base),
            Tmp = xal_path_join(Odir, (".tmp_elf_" ++ Ts ++ "_" ++ al_sub(xal_hash16(Base), 0, 8))),
            Written = al_try(fun() -> bytes_write_file(Data, Tmp, 493) end),
            case ((al_at(Written, 0) =:= ok) andalso al_truthy(sys_rename(Tmp, Dest))) of
                true -> true;
                false ->
                    sys_unlink(Tmp),
                    nil
            end;
            false -> xal_publish_from_staging(Data, Path, al_at(StageInfo, 1))
        end
    end.

%% Map a 4-bit nibble (0..15) to its lowercase hexadecimal digit string.
% -spec xal_hex_ch(integer()) -> string().
xal_hex_ch(N) ->
    case N of
        0 -> "0";
        1 -> "1";
        2 -> "2";
        3 -> "3";
        4 -> "4";
        5 -> "5";
        6 -> "6";
        7 -> "7";
        8 -> "8";
        9 -> "9";
        10 -> "a";
        11 -> "b";
        12 -> "c";
        13 -> "d";
        14 -> "e";
        _ -> "f"
    end.

%% Pack one byte's two lowercase hex digits into a little-endian 16-bit word.
% local
% -spec xal_hex_pair_word(integer()) -> integer().
xal_hex_pair_word(B) ->
    Digits = "0123456789abcdef",
    Hi = al_at(Digits, (B bsr 4)),
    Lo = al_at(Digits, (B band 15)),
    (Hi bor al_wrap((Lo bsl 8))).

%% Encode pairs of digest bytes with a single string allocation per four hex digits.
% local
% -spec xal_digest_hex_loop(string(), integer(), integer(), xal_strlist()) -> string().
xal_digest_hex_loop(D, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            A = xal_hex_pair_word(al_at(D, I)),
            B = xal_hex_pair_word(al_at(D, al_wrap((I + 1)))),
            Four = bytes_u32((A bor al_wrap((B bsl 16)))),
            xal_digest_hex_loop(D, al_wrap((I + 2)), N, al_cons(Four, Acc))
    end.

%% Compute the full 64-character lowercase SHA-256 hex digest of a byte string.
% -spec xal_hash16(string()) -> string().
xal_hash16(S) ->
    xal_digest_hex_loop(sha256(S), 0, 32, nil).

%% Return the 8-hex-char prefix of a string's SHA-256 digest for compact artifact naming.
% -spec xal_hash8(string()) -> string().
xal_hash8(S) ->
    xal_digest_hex_loop(sha256(S), 0, 4, nil).

%% SHA-256 over an unambiguous (u64 length-prefixed) encoding of the parts.
% -spec xal_hash16_multi_loop(xal_strlist(), xal_strlist()) -> string().
xal_hash16_multi_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> xal_hash16(bytes_concat(lists:reverse(Acc)));
        false -> xal_hash16_multi_loop(al_cdr(Xs), [al_car(Xs) | al_cons(bytes_u64(al_len(al_car(Xs))), Acc)])
    end.

%% Compute a length-prefixed SHA-256 content identity over a list of byte strings.
% -spec xal_hash16_multi(xal_strlist()) -> string().
xal_hash16_multi(Xs) ->
    xal_hash16_multi_loop(Xs, nil).

%% Hash a string with SHA-256 and return its lowercase hex digest.
% -spec xal_sha256_hex(string()) -> string().
xal_sha256_hex(S) ->
    xal_hash16(S).

%% Encode a list of strings with '<len>:<bytes>\n' framing for unambiguous multi-part hashing.
% -spec xal_frame_parts_loop(xal_strlist(), xal_strlist()) -> string().
xal_frame_parts_loop(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            X = al_car(Xs),
            xal_frame_parts_loop(al_cdr(Xs), ["\n" | [X | [":" | al_cons(al_str(al_len(X)), Acc)]]])
    end.

%% Compute an unambiguous SHA-256 hex digest over framed multi-part inputs.
% -spec xal_sha256_multi_hex(xal_strlist()) -> string().
xal_sha256_multi_hex(Xs) ->
    xal_sha256_hex(xal_frame_parts_loop(Xs, nil)).

%% Decode one ASCII hex digit byte to 0..15, or -1 if invalid.
% -spec xal_hex_nib(integer()) -> integer().
xal_hex_nib(C) ->
    case ((C >= 48) andalso (C =< 57)) of
        true -> al_wrap((C - 48));
        false -> case ((C >= 97) andalso (C =< 102)) of
            true -> al_wrap((C - 87));
            false -> case ((C >= 65) andalso (C =< 70)) of
                true -> al_wrap((C - 55));
                false -> -1
            end
        end
    end.

%% Decode the remaining (<8 hex chars) byte pairs at the end of a hex-encoded XAO1 section.
% -spec xal_hex_dec_tail(string(), integer(), integer(), xal_strlist()) -> any().
xal_hex_dec_tail(S, I, End, Acc) ->
    case (I >= End) of
        true -> {values, bytes_concat(lists:reverse(Acc)), nil};
        false ->
            Hi = xal_hex_nib(al_at(S, I)),
            Lo = xal_hex_nib(al_at(S, al_wrap((I + 1)))),
            case ((Hi < 0) orelse (Lo < 0)) of
                true -> {values, nil, "Invalid hex digit"};
                false -> xal_hex_dec_tail(S, al_wrap((I + 2)), End, al_cons(bytes_byte((al_wrap((Hi bsl 4)) bor Lo)), Acc))
            end
    end.

%% Fast-path decode 8 hex digits (4 bytes) per iteration into little-endian u32 chunks.
% -spec xal_hex_dec_u32(string(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_hex_dec_u32(S, I, Lim, End, Acc) ->
    case (I > Lim) of
        true -> xal_hex_dec_tail(S, I, End, Acc);
        false ->
            N0 = xal_hex_nib(al_at(S, I)),
            N1 = xal_hex_nib(al_at(S, al_wrap((I + 1)))),
            N2 = xal_hex_nib(al_at(S, al_wrap((I + 2)))),
            N3 = xal_hex_nib(al_at(S, al_wrap((I + 3)))),
            N4 = xal_hex_nib(al_at(S, al_wrap((I + 4)))),
            N5 = xal_hex_nib(al_at(S, al_wrap((I + 5)))),
            N6 = xal_hex_nib(al_at(S, al_wrap((I + 6)))),
            N7 = xal_hex_nib(al_at(S, al_wrap((I + 7)))),
            case ((((N0 bor N1) bor (N2 bor N3)) bor ((N4 bor N5) bor (N6 bor N7))) < 0) of
                true -> {values, nil, "Invalid hex digit"};
                false ->
                    B0 = (al_wrap((N0 bsl 4)) bor N1),
                    B1 = (al_wrap((N2 bsl 4)) bor N3),
                    B2 = (al_wrap((N4 bsl 4)) bor N5),
                    B3 = (al_wrap((N6 bsl 4)) bor N7),
                    W = (B0 bor (al_wrap((B1 bsl 8)) bor (al_wrap((B2 bsl 16)) bor al_wrap((B3 bsl 24))))),
                    xal_hex_dec_u32(S, al_wrap((I + 8)), Lim, End, al_cons(bytes_u32(W), Acc))
            end
    end.

%% Decode an even-length hex slice [start, end) into raw section bytes.
% -spec xal_hex_decode(string(), integer(), integer()) -> any().
xal_hex_decode(S, Start, End) ->
    Len = al_wrap((End - Start)),
    case (Len =:= 0) of
        true -> {values, "", nil};
        false -> case (not ((Len band 1) =:= 0)) of
            true -> {values, nil, "Odd-length hex string"};
            false -> xal_hex_dec_u32(S, Start, al_wrap((End - 8)), End, nil)
        end
    end.

%% Tail-recursively encode raw section bytes into lowercase hexadecimal.
% -spec xal_hex_enc_loop(string(), integer(), integer(), xal_strlist()) -> string().
xal_hex_enc_loop(S, I, N, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            B = al_at(S, I),
            xal_hex_enc_loop(
                S,
                al_wrap((I + 1)),
                N,
                [xal_hex_ch((B band 15)) | al_cons(xal_hex_ch((B bsr 4)), Acc)]
            )
    end.

%% Encode a binary string into lowercase hexadecimal for XAO1 ASCII serialization.
% -spec xal_hex_encode(string()) -> string().
xal_hex_encode(S) ->
    xal_hex_enc_loop(S, 0, al_len(S), nil).

%% Parse unsigned decimal digits within a slice, guarding against fixnum overflow.
% -spec xal_parse_int_digits(string(), integer(), integer(), integer()) -> any().
xal_parse_int_digits(S, I, End, Acc) ->
    case (I >= End) of
        true -> {values, Acc, true};
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    case (Acc > 100000000000000) of
                        true -> {values, 0, nil};
                        false -> xal_parse_int_digits(S, al_wrap((I + 1)), End, al_wrap((al_wrap((Acc * 10)) + al_wrap((C - 48)))))
                    end;
                false -> {values, 0, nil}
            end
    end.

%% Parse an optional-sign decimal integer directly from a string slice without allocating substrings.
% -spec xal_parse_int_slice(string(), integer(), integer()) -> any().
xal_parse_int_slice(S, Start, End) ->
    case (Start >= End) of
        true -> {values, 0, nil};
        false -> case (al_at(S, Start) =:= 45) of
            true -> case (al_wrap((Start + 1)) =:= End) of
                true -> {values, 0, nil};
                false ->
                    {values, V, Ok} = xal_parse_int_digits(S, al_wrap((Start + 1)), End, 0),
                    case al_truthy(Ok) of
                        true -> {values, al_wrap((0 - V)), true};
                        false -> {values, 0, nil}
                    end
            end;
            false -> xal_parse_int_digits(S, Start, End, 0)
        end
    end.

%% Parse an unsigned non-negative decimal integer from a string slice (rejecting '-' including '-0').
% -spec xal_parse_uint_slice(string(), integer(), integer()) -> any().
xal_parse_uint_slice(S, Start, End) ->
    case (Start >= End) of
        true -> {values, 0, nil};
        false -> xal_parse_int_digits(S, Start, End, 0)
    end.

%% Check that every byte in [i, end) is an ASCII decimal digit.
% -spec xal_all_digits_slice(string(), integer(), integer()) -> boolean().
xal_all_digits_slice(S, I, End) ->
    case (I >= End) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true -> xal_all_digits_slice(S, al_wrap((I + 1)), End);
                false -> nil
            end
    end.

%% Test whether slice [start, end) syntactically represents an optional-sign decimal integer.
% -spec xal_is_int_slice(string(), integer(), integer()) -> boolean().
xal_is_int_slice(S, Start, End) ->
    case (Start >= End) of
        true -> nil;
        false -> case (al_at(S, Start) =:= 45) of
            true -> case (al_wrap((Start + 1)) < End) of
                true ->
                    xal_all_digits_slice(S, al_wrap((Start + 1)), End);
                false -> nil
            end;
            false -> xal_all_digits_slice(S, Start, End)
        end
    end.

%% Parse unsigned decimal digits up to the signed 61-bit fixnum maximum for capability/uniqueness masks.
% -spec xal_parse_u60_digits(string(), integer(), integer(), integer()) -> any().
xal_parse_u60_digits(S, I, End, Acc) ->
    case (I >= End) of
        true -> {values, Acc, true};
        false ->
            C = al_at(S, I),
            case ((C >= 48) andalso (C =< 57)) of
                true ->
                    D = al_wrap((C - 48)),
                    case ((Acc > 115292150460684697) orelse ((Acc =:= 115292150460684697) andalso (D > 5))) of
                        true -> {values, 0, nil};
                        false -> xal_parse_u60_digits(S, al_wrap((I + 1)), End, al_wrap((al_wrap((Acc * 10)) + D)))
                    end;
                false -> {values, 0, nil}
            end
    end.

%% Parse a non-negative 60-bit mask integer directly from a string slice.
% -spec xal_parse_u60_slice(string(), integer(), integer()) -> any().
xal_parse_u60_slice(S, Start, End) ->
    case (Start >= End) of
        true -> {values, 0, nil};
        false -> xal_parse_u60_digits(S, Start, End, 0)
    end.

%% Detect whether obj-id uses the per-unit local symbol prefix ('o..._') separating private symbols from globals.
% -spec xal_obj_has_local_pfx(string()) -> boolean().
xal_obj_has_local_pfx(ObjId) ->
    N = al_len(ObjId),
    ((N >= 3) andalso
        (not (ObjId =:= "_runtime")) andalso
        (al_at(ObjId, 0) =:= 111) andalso
        (al_at(ObjId, al_wrap((N - 1))) =:= 95)).

%% Check whether a symbol name ends with '_body' (used to identify internal tail-entry labels).
% -spec xal_body_suffix_p(string()) -> boolean().
xal_body_suffix_p(Sym) ->
    N = al_len(Sym),
    case (N >= 5) of true -> string_eq_at(Sym, al_wrap((N - 5)), "_body"); false -> nil end.

%% Every compiler-emitted public function has a corresponding closure.
%% Older XAO1 compilers also emitted tail entries under xfn:*_body.
% -spec xal_body_name_closures(list(xal_strintpair()), xal_strset()) -> xal_strset().
xal_body_name_closures(Defs, Acc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Acc;
        false ->
            Sym = al_car(al_car(Defs)),
            xal_body_name_closures(
                al_cdr(Defs),
                case (al_truthy(string_eq_at(Sym, 0, "xclo:")) andalso al_truthy(xal_body_suffix_p(Sym))) of
                    true -> al_put(Acc, Sym, true);
                    false -> Acc
                end
            )
    end.

%% Test whether a symbol belongs exclusively to this object unit via its obj-id prefix.
% -spec xal_is_private_sym(string(), string(), boolean()) -> boolean().
xal_is_private_sym(Sym, ObjId, HasPfx) ->
    case al_truthy(HasPfx) of true -> string_eq_at(Sym, 0, ObjId); false -> nil end.

%% Identify unit-private .text labels (xbody:* and unexported xfn:*_body tail entries).
% -spec xal_is_private_text_sym(string(), xal_strset()) -> boolean().
xal_is_private_text_sym(Sym, BodyClosures) ->
    case string_eq_at(Sym, 0, "xbody:") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(string_eq_at(Sym, 0, "xfn:")) of
                true ->
                    case al_truthy(xal_body_suffix_p(Sym)) of
                        true ->
                            (not maps:is_key(("xclo:" ++ xal_slice_opt(Sym, 4, al_len(Sym))), BodyClosures));
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Split defs into (global-defs-bin, updated-loc-map) where loc-map[sym] = 0x80000000 | (sec<<29) | off
% -spec xal_split_defs_loop(list(xal_strintpair()), string(), boolean(), integer(), integer(), xal_intmap(), any(), xal_strlist()) -> list().
xal_split_defs_loop(Defs, ObjId, HasPfx, Sec, SecLen, LocMap, BodyClosures, Gacc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            al_vec([
                case (Gacc =:= nil orelse Gacc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Gacc))
                end,
                LocMap
            ]);
        false ->
            D = al_car(Defs),
            Sym = al_car(D),
            Off = al_cdr(D),
            case ((Off < 0) orelse
                (Off > SecLen) orelse
                (Off >= 536870912) orelse
                (((Sec =:= 1) orelse (Sec =:= 2)) andalso (SecLen =:= 0))) of
                true -> error(("Object " ++ ObjId ++ ": def " ++ Sym ++ " offset " ++ al_str(Off) ++ " out of range"));
                false -> case (al_truthy(xal_is_private_sym(Sym, ObjId, HasPfx)) orelse
                    ((Sec =:= 0) andalso al_truthy(xal_is_private_text_sym(Sym, BodyClosures)))) of
                    true -> Code = (2147483648 bor (al_wrap((Sec bsl 29)) bor Off)),
                    xal_split_defs_loop(
                        al_cdr(Defs),
                        ObjId,
                        HasPfx,
                        Sec,
                        SecLen,
                        al_put(LocMap, Sym, Code),
                        BodyClosures,
                        Gacc
                    );
                    false -> xal_split_defs_loop(
                        al_cdr(Defs),
                        ObjId,
                        HasPfx,
                        Sec,
                        SecLen,
                        LocMap,
                        BodyClosures,
                        [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Gacc)]]
                    )
                end
            end
    end.

%% Partition section definitions into packed global defs binary and a local target-code map.
% -spec xal_split_defs(list(xal_strintpair()), string(), boolean(), integer(), integer(), xal_intmap(), any()) -> any().
xal_split_defs(Defs, ObjId, HasPfx, Sec, SecLen, LocMap, BodyClosures) ->
    R = xal_split_defs_loop(Defs, ObjId, HasPfx, Sec, SecLen, LocMap, BodyClosures, nil),
    {values, al_at(R, 0), al_at(R, 1)}.

%% Split cdata defs into (other-global-defs-bin, xclo-defs-bin, updated-loc-map, local-xclo-map)
% -spec xal_split_cdata_defs_loop(list(xal_strintpair()), string(), boolean(), integer(), xal_intmap(), xal_intmap(), xal_strlist(), xal_strlist()) -> list().
xal_split_cdata_defs_loop(Defs, ObjId, HasPfx, Clen, LocMap, XcloMap, Gacc, Xacc) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true ->
            al_vec([
                case (Gacc =:= nil orelse Gacc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Gacc))
                end,
                case (Xacc =:= nil orelse Xacc =:= []) of
                    true -> "";
                    false -> bytes_concat(lists:reverse(Xacc))
                end,
                LocMap,
                XcloMap
            ]);
        false ->
            D = al_car(Defs),
            Sym = al_car(D),
            Off = al_cdr(D),
            case ((Off < 0) orelse (Off > Clen) orelse (Off >= 536870912) orelse (Clen =:= 0)) of
                true -> error(("Object " ++ ObjId ++ ": CDATA_DEF " ++ Sym ++ " offset " ++ al_str(Off) ++ " out of range"));
                false -> case al_truthy(xal_is_private_sym(Sym, ObjId, HasPfx)) of
                    true -> Code = (2147483648 bor (1610612736 bor Off)),
                    xal_split_cdata_defs_loop(
                        al_cdr(Defs),
                        ObjId,
                        HasPfx,
                        Clen,
                        al_put(LocMap, Sym, Code),
                        XcloMap,
                        Gacc,
                        Xacc
                    );
                    false -> case ((al_len(Sym) >= 5) andalso al_truthy(string_eq_at(Sym, 0, "xclo:"))) of
                        true -> xal_split_cdata_defs_loop(
                            al_cdr(Defs),
                            ObjId,
                            HasPfx,
                            Clen,
                            LocMap,
                            al_put(XcloMap, Sym, Off),
                            Gacc,
                            [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Xacc)]]
                        );
                        false -> xal_split_cdata_defs_loop(
                            al_cdr(Defs),
                            ObjId,
                            HasPfx,
                            Clen,
                            LocMap,
                            XcloMap,
                            [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(Off), Gacc)]],
                            Xacc
                        )
                    end
                end
            end
    end.

%% Partition .cdata defs into global defs, deferred xclo:* closure defs, and unit-local offset maps.
% -spec xal_split_cdata_defs(list(xal_strintpair()), list(), xal_intmap()) -> any().
xal_split_cdata_defs(Defs, Meta, LocMap) ->
    R = xal_split_cdata_defs_loop(
        Defs,
        al_at(Meta, 0),
        al_at(Meta, 1),
        al_at(Meta, 2),
        LocMap,
        #{},
        nil,
        nil
    ),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Resolve relocations against local target codes or intern external symbol names into dense indices.
% -spec xal_intern_rels_loop(list(xal_intstrpair()), xal_intmap(), xal_intmap(), xal_strlist(), integer(), list(xal_intpair())) -> list().
xal_intern_rels_loop(Rels, LocMap, Smap, Srev, Cnt, Out) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> al_vec([lists:reverse(Out), Smap, Srev, Cnt]);
        false ->
            R = al_car(Rels),
            Off = al_car(R),
            Sym = al_cdr(R),
            Lv = maps:get(Sym, LocMap, nil),
            case al_truthy(Lv) of
                true -> xal_intern_rels_loop(al_cdr(Rels), LocMap, Smap, Srev, Cnt, al_cons(al_cons(Off, Lv), Out));
                false ->
                    Sv = maps:get(Sym, Smap, nil),
                    case al_truthy(Sv) of
                        true -> xal_intern_rels_loop(al_cdr(Rels), LocMap, Smap, Srev, Cnt, al_cons(al_cons(Off, Sv), Out));
                        false ->
                            xal_intern_rels_loop(
                                al_cdr(Rels),
                                LocMap,
                                al_put(Smap, Sym, Cnt),
                                al_cons(Sym, Srev),
                                al_wrap((Cnt + 1)),
                                al_cons(al_cons(Off, Cnt), Out)
                            )
                    end
            end
    end.

%% Intern a section's relocations into local target codes and external symbol table indices.
% -spec xal_intern_rels(list(xal_intstrpair()), xal_intmap(), xal_intmap(), xal_strlist(), integer()) -> any().
xal_intern_rels(Rels, LocMap, Smap, Srev, Cnt) ->
    R = xal_intern_rels_loop(Rels, LocMap, Smap, Srev, Cnt, nil),
    {values, al_at(R, 0), al_at(R, 1), al_at(R, 2), al_at(R, 3)}.

%% Serialize sorted (offset . target_code) relocation pairs into packed 8-byte binary records.
% -spec xal_pack_rel_pairs_loop(list(xal_intpair()), xal_strlist()) -> string().
xal_pack_rel_pairs_loop(Rps, Acc) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            P = al_car(Rps),
            xal_pack_rel_pairs_loop(al_cdr(Rps), [bytes_u32(al_cdr(P)) | al_cons(bytes_u32(al_car(P)), Acc)])
    end.

%% Sort x86-64 relocations by offset and pack them into the XAO7 binary relocation table.
% -spec xal_pack_rel_pairs(list(xal_intpair())) -> string().
xal_pack_rel_pairs(Rps) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> "";
        false -> xal_pack_rel_pairs_loop(xal_sort_by_car_fx(Rps), nil)
    end.

%% Pair each AArch64 relocation with its low 29-bit byte offset so sorting ignores the 3-bit kind tag.
% -spec xal_tag_off29(list({integer(), V}), list({integer(), {integer(), V}})) -> list({integer(), {integer(), V}}).
xal_tag_off29(Rps, Acc) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Rps),
            xal_tag_off29(al_cdr(Rps), al_cons(al_cons((al_car(P) band 536870911), P), Acc))
    end.

%% Strip temporary 29-bit sort keys after ordering AArch64 relocations by byte offset.
% -spec xal_untag_rel_pairs(list({integer(), V}), list(V)) -> list(V).
xal_untag_rel_pairs(Tagged, Acc) ->
    case (Tagged =:= nil orelse Tagged =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_untag_rel_pairs(al_cdr(Tagged), al_cons(al_cdr(al_car(Tagged)), Acc))
    end.

%% Sort AArch64 relocations by low-29-bit offset and pack them into the XAO7 relocation table.
% -spec xal_pack_rel_pairs_a64(list(xal_intpair())) -> string().
xal_pack_rel_pairs_a64(Rps) ->
    case (Rps =:= nil orelse Rps =:= []) of
        true -> "";
        false -> xal_pack_rel_pairs_loop(xal_untag_rel_pairs(xal_sort_by_car_fx(xal_tag_off29(Rps, nil)), nil), nil)
    end.

%% Serialize interned external symbol names into u32-length-prefixed binary records.
% -spec xal_pack_syms_loop(xal_strlist(), xal_strlist()) -> string().
xal_pack_syms_loop(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            S = al_car(Syms),
            xal_pack_syms_loop(al_cdr(Syms), [S | al_cons(bytes_u32(al_len(S)), Acc)])
    end.

%% Parse an '@cdata+<off>' reference into a validated .cdata byte offset (or nil if sym is not an @cdata+ token).
% -spec xal_parse_cdata_ref(string(), integer(), integer()) -> any().
xal_parse_cdata_ref(Sym, Clen, Need) ->
    case ((al_len(Sym) >= 7) andalso al_truthy(string_eq_at(Sym, 0, "@cdata+"))) of
        true ->
            {values, Off, Ok} = xal_parse_int_slice(Sym, 7, al_len(Sym)),
            case (al_truthy(Ok) andalso (Off >= 0) andalso (al_wrap((Off + Need)) =< Clen)) of
                true -> Off;
                false -> error(("Malformed @cdata offset: " ++ Sym))
            end;
        false -> nil
    end.

%% Pack EXPORT entries, replacing local xclo/cstr symbols (and @cdata+<off> refs) with validated direct .cdata offsets.
% -spec xal_pack_exports_loop(xal_veclist(), xal_intmap(), xal_intmap(), integer(), xal_strlist()) -> string().
xal_pack_exports_loop(Exps, LocMap, XcloMap, Clen, Acc) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> bytes_concat(lists:reverse(Acc));
        false ->
            E = al_car(Exps),
            Fn = al_at(E, 0),
            Clo = al_at(E, 1),
            Cstr = al_at(E, 2),
            Ar = al_at(E, 3),
            A0 = [Fn | al_cons(bytes_u32(al_len(Fn)), Acc)],
            Xoff0 = xal_parse_cdata_ref(Clo, Clen, 16),
            Xoff = case (Xoff0 =:= nil orelse Xoff0 =:= []) of
                true -> maps:get(Clo, XcloMap, nil);
                false -> Xoff0
            end,
            A1 = case (Xoff =:= nil orelse Xoff =:= []) of
                true -> [Clo | [bytes_u32(al_len(Clo)) | al_cons(bytes_u32(4294967295), A0)]];
                false -> case ((Xoff >= 0) andalso (al_wrap((Xoff + 16)) =< Clen)) of
                    true -> al_cons(bytes_u32(Xoff), A0);
                    false -> error(("Malformed EXPORT local closure offset: " ++ Clo))
                end
            end,
            Coff0 = xal_parse_cdata_ref(Cstr, Clen, 8),
            Lv = case (Coff0 =:= nil orelse Coff0 =:= []) of
                true -> maps:get(Cstr, LocMap, nil);
                false -> nil
            end,
            case (not (Coff0 =:= nil orelse Coff0 =:= [])) of
                true -> xal_pack_exports_loop(
                    al_cdr(Exps),
                    LocMap,
                    XcloMap,
                    Clen,
                    [bytes_u32(Ar) | al_cons(bytes_u32(Coff0), A1)]
                );
                false -> case (al_truthy(Lv) andalso (((Lv bsr 29) band 3) =:= 3)) of
                    true -> Coff = (Lv band 536870911),
                    case ((Coff >= 0) andalso (al_wrap((Coff + 8)) =< Clen)) of
                        true ->
                            xal_pack_exports_loop(
                                al_cdr(Exps),
                                LocMap,
                                XcloMap,
                                Clen,
                                [bytes_u32(Ar) | al_cons(bytes_u32(Coff), A1)]
                            );
                        false -> error(("Malformed EXPORT local cstring offset: " ++ Cstr))
                    end;
                    false -> xal_pack_exports_loop(
                        al_cdr(Exps),
                        LocMap,
                        XcloMap,
                        Clen,
                        [bytes_u32(Ar) | [Cstr | [bytes_u32(al_len(Cstr)) | al_cons(bytes_u32(4294967295), A1)]]]
                    )
                end
            end
    end.

%% Check whether a .text definition list defines '_start', identifying the runtime object.
% -spec xal_has_start_def(list(xal_strintpair())) -> boolean().
xal_has_start_def(Defs) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false -> case (caar(Defs) =:= "_start") of
            true -> true;
            false -> xal_has_start_def(al_cdr(Defs))
        end
    end.

%% Serialize a sorted string->u64 map into packed binary [u32 slen, name, u64 val] entries.
% -spec xal_pack_u64_map_loop(xal_strlist(), xal_intmap(), xal_strlist()) -> string().
xal_pack_u64_map_loop(Keys, Mp, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            K = al_car(Keys),
            xal_pack_u64_map_loop(
                al_cdr(Keys),
                Mp,
                [bytes_u64(al_map_get_or(Mp, K, 0)) | [K | al_cons(bytes_u32(al_len(K)), Acc)]]
            )
    end.

%% Deterministically pack a uniqueness or capability bitmask map into canonical XAO7 binary form.
% -spec xal_pack_u64_map(xal_intmap()) -> string().
xal_pack_u64_map(Mp) ->
    Keys = maps:keys(Mp),
    case (Keys =:= nil orelse Keys =:= []) of
        true -> "";
        false -> xal_pack_u64_map_loop(xal_sort_str_list(Keys), Mp, nil)
    end.

%% Tail-recursively unpack [u32 slen, name, u64 val] entries into a HAMT map.
% -spec xal_unpack_u64_map_loop(string(), integer(), integer(), xal_intmap()) -> xal_intmap().
xal_unpack_u64_map_loop(Bin, Pos, N, Mp) ->
    case (Pos >= N) of
        true -> Mp;
        false ->
            {values, Nm, P1} = xal_read_str_at(Bin, Pos),
            Val = xal_read_u64_at(Bin, P1),
            xal_unpack_u64_map_loop(Bin, al_wrap((P1 + 8)), N, al_put(Mp, Nm, Val))
    end.

%% Unpack a binary uniqueness or capability bitmask table from an XAO7 object.
% -spec xal_unpack_u64_map(string()) -> xal_intmap().
xal_unpack_u64_map(Bin) ->
    case (al_len(Bin) =:= 0) of
        true -> #{};
        false -> xal_unpack_u64_map_loop(Bin, 0, al_len(Bin), #{})
    end.

%% Build a lookup map from every .cdata label to its local byte offset for compact XAO7 BTBL packing.
% -spec xal_build_cdata_off_map(list(xal_strintpair()), xal_intmap()) -> xal_intmap().
xal_build_cdata_off_map(Defs, Mp) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> Mp;
        false ->
            D = al_car(Defs),
            xal_build_cdata_off_map(al_cdr(Defs), al_put(Mp, al_car(D), al_cdr(D)))
    end.

%% Pack one BTBL closure or cstring field as a direct .cdata u32 offset (rejecting out-of-bounds local defs) or external symbol name.
% -spec xal_pack_btbl_field(string(), xal_intmap(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_pack_btbl_field(Sym, Cmap, Clen, Need, Acc) ->
    case ((al_len(Sym) >= 7) andalso al_truthy(string_eq_at(Sym, 0, "@cdata+"))) of
        true ->
            {values, Off, Ok} = xal_parse_int_slice(Sym, 7, al_len(Sym)),
            case (al_truthy(Ok) andalso (Off >= 0) andalso (al_wrap((Off + Need)) =< Clen)) of
                true -> al_cons(bytes_u32(Off), Acc);
                false -> error(("Malformed BTBL @cdata offset: " ++ Sym))
            end;
        false ->
            Off_1 = maps:get(Sym, Cmap, nil),
            case (not (Off_1 =:= nil orelse Off_1 =:= [])) of
                true ->
                    case ((Off_1 >= 0) andalso (al_wrap((Off_1 + Need)) =< Clen)) of
                        true -> al_cons(bytes_u32(Off_1), Acc);
                        false -> error(("Malformed BTBL local .cdata offset: " ++ Sym))
                    end;
                false -> [Sym | [bytes_u32(al_len(Sym)) | al_cons(bytes_u32(4294967295), Acc)]]
            end
    end.

%% Pack BTBL (clo . cstr) pairs into compact XAO7 binary records.
% -spec xal_pack_btbl_loop(list(xal_strpair()), xal_intmap(), integer(), xal_strlist()) -> string().
xal_pack_btbl_loop(Btbl, Cmap, Clen, Acc) ->
    case (Btbl =:= nil orelse Btbl =:= []) of
        true ->
            case (Acc =:= nil orelse Acc =:= []) of
                true -> "";
                false -> bytes_concat(lists:reverse(Acc))
            end;
        false ->
            E = al_car(Btbl),
            _Th1 = Acc,
            _Th2 = xal_pack_btbl_field(al_car(E), Cmap, Clen, 16, _Th1),
            _Th3 = xal_pack_btbl_field(al_cdr(E), Cmap, Clen, 1, _Th2),
            xal_pack_btbl_loop(al_cdr(Btbl), Cmap, Clen, _Th3)
    end.

%% Assemble the 25-slot packed XaoObject vector from raw parsed sections, pre-resolving local relocs, exports, and BTBL.
% -spec xal_build_obj_full(string(), any(), boolean(), string(), list(xal_strintpair()), list(xal_intstrpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), list(xal_intstrpair()), xal_veclist(), boolean(), list(xal_strpair()), any()) -> list().
xal_build_obj_full(ObjId, InitSym, IsRt, TextB, TextDefs, TextRel32, GdataB, GdataDefs, MdataB, MdataDefs, CdataB, CdataDefs, CdataRel64, Exports, IsA64, Btbl, UserTextEnd) ->
    Rt = case IsRt of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (ObjId =:= "_runtime") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (ObjId =:= "rt") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (ObjId =:= "runtime") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    xal_has_start_def(TextDefs)
                            end
                    end
            end
    end,
    HasPfx = case (not al_truthy(Rt)) of true -> xal_obj_has_local_pfx(ObjId); false -> nil end,
    Clen = al_len(CdataB),
    Cmap = case (Btbl =:= nil orelse Btbl =:= []) of
        true -> #{};
        false -> xal_build_cdata_off_map(CdataDefs, #{})
    end,
    xal_binds(
        ((td_bin(lm1))(xal_split_defs(
            TextDefs,
            ObjId,
            HasPfx,
            0,
            al_len(TextB),
            #{},
            xal_body_name_closures(CdataDefs, #{})
        )))((gd_bin(lm2))(xal_split_defs(GdataDefs, ObjId, HasPfx, 1, al_len(GdataB), lm1, nil)), (md_bin(lm3))(xal_split_defs(MdataDefs, ObjId, HasPfx, 2, al_len(MdataB), lm2, nil)), (cd_bin('xc-bin', lm4, 'xclo-map'))(xal_split_cdata_defs(CdataDefs, al_vec([ObjId, HasPfx, Clen]), lm3)), (tr_idx(smap1, srev1, cnt1))(xal_intern_rels(TextRel32, lm4, #{}, nil, 0)), (cr_idx('_smap2', srev2, '_cnt2'))(xal_intern_rels(CdataRel64, lm4, smap1, srev1, cnt1))),
        [al_vec([
            ObjId,
            InitSym,
            Rt,
            TextB,
            GdataB,
            MdataB,
            CdataB,
            'td-bin',
            'gd-bin',
            'md-bin',
            'cd-bin',
            case al_truthy(IsA64) of
                true -> xal_pack_rel_pairs_a64('tr-idx');
                false -> xal_pack_rel_pairs('tr-idx')
            end,
            xal_pack_rel_pairs('cr-idx'),
            case (srev2 =:= nil orelse srev2 =:= []) of
                true -> "";
                false -> xal_pack_syms_loop(lists:reverse(srev2), nil)
            end,
            case (Exports =:= nil orelse Exports =:= []) of
                true -> "";
                false -> xal_pack_exports_loop(Exports, lm4, 'xclo-map', Clen, nil)
            end,
            'xc-bin',
            "",
            "",
            "",
            "",
            nil,
            nil,
            case al_truthy(IsA64) of
                true -> true;
                false -> nil
            end,
            case (Btbl =:= nil orelse Btbl =:= []) of
                true -> "";
                false -> xal_pack_btbl_loop(Btbl, Cmap, Clen, nil)
            end,
            UserTextEnd,
            "",
            ""
        ])]
    ).

%% Assemble a 25-slot packed XaoObject vector with no BTBL or user-text-end metadata.
% -spec xal_build_obj_arch(string(), any(), boolean(), string(), list(xal_strintpair()), list(xal_intstrpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), list(xal_intstrpair()), xal_veclist(), boolean()) -> list().
xal_build_obj_arch(ObjId, InitSym, IsRt, TextB, TextDefs, TextRel32, GdataB, GdataDefs, MdataB, MdataDefs, CdataB, CdataDefs, CdataRel64, Exports, IsA64) ->
    xal_build_obj_full(
        ObjId,
        InitSym,
        IsRt,
        TextB,
        TextDefs,
        TextRel32,
        GdataB,
        GdataDefs,
        MdataB,
        MdataDefs,
        CdataB,
        CdataDefs,
        CdataRel64,
        Exports,
        IsA64,
        nil,
        nil
    ).

%% Assemble an x86-64 XaoObject vector from raw parsed XAO1 sections.
% -spec xal_build_obj(string(), any(), boolean(), string(), list(xal_strintpair()), list(xal_intstrpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), string(), list(xal_strintpair()), list(xal_intstrpair()), xal_veclist()) -> list().
xal_build_obj(ObjId, InitSym, IsRt, TextB, TextDefs, TextRel32, GdataB, GdataDefs, MdataB, MdataDefs, CdataB, CdataDefs, CdataRel64, Exports) ->
    xal_build_obj_full(
        ObjId,
        InitSym,
        IsRt,
        TextB,
        TextDefs,
        TextRel32,
        GdataB,
        GdataDefs,
        MdataB,
        MdataDefs,
        CdataB,
        CdataDefs,
        CdataRel64,
        Exports,
        nil,
        nil,
        nil
    ).

%% XAO7 wire section names in header order (the section bytes follow the 92-byte header in the same order).
% local
% -spec xal_xao7_sec_names() -> xal_strlist().
xal_xao7_sec_names() ->
    [
        "obj_id",
        "init_sym",
        "text",
        "gdata",
        "mdata",
        "cdata",
        "text_defs",
        "gdata_defs",
        "mdata_defs",
        "cdata_defs",
        "text_rel32",
        "cdata_rel64",
        "rel_syms",
        "exports",
        "xclo_defs",
        "uexp",
        "uchk",
        "cexp",
        "cchk",
        "btbl"
    ].

%% Collect slots [i, end) of v in order in front of tail.
% local
% -spec xal_vec_slots(list(), integer(), integer(), any()) -> list().
xal_vec_slots(V, I, End, Tail) ->
    case (I >= End) of
        true -> Tail;
        false -> xal_vec_slots(V, I, al_wrap((End - 1)), al_cons(al_at(V, al_wrap((End - 1))), Tail))
    end.

%% Prepend the u32 length word of every section (in reverse order) to acc.
% local
% -spec xal_u32_lens_rev(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_u32_lens_rev(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> xal_u32_lens_rev(al_cdr(Xs), al_cons(bytes_u32(al_len(al_car(Xs))), Acc))
    end.

%% XAO2 (wire magic "XAO7" with pre-resolved local relocs, local export clo/cstr offsets, lazy xclo defs, !unique & effect cap tables, arch flag, BTBL & user_text_end)
% -spec xal_encode_xao2(list()) -> string().
xal_encode_xao2(Obj) ->
    InitSym = al_at(Obj, 1),
    IsA64 = al_vec_get_or(Obj, 22, nil),
    Flags = (case al_truthy(al_at(Obj, 2)) of
    true -> 1;
    false -> 0
end bor (case al_truthy(InitSym) of
    true -> 2;
    false -> 0
end bor (case al_truthy(al_at(Obj, 20)) of
    true -> 4;
    false -> 0
end bor (case al_truthy(al_at(Obj, 21)) of
    true -> 8;
    false -> 0
end bor case al_truthy(IsA64) of
    true -> 16;
    false -> 0
end)))),
    Secs = [al_at(Obj, 0) | al_cons(case InitSym of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "" end, xal_vec_slots(Obj, 3, 20, [xal_obj_btbl(Obj)]))],
    Ute = case (al_len(Obj) > 24) of
        true -> al_at(Obj, 24);
        false -> nil
    end,
    UteU32 = case (Ute =:= nil orelse Ute =:= []) of
        true -> 4294967295;
        false -> Ute
    end,
    Be = xal_t18c_obj_bexp(Obj),
    Bc = xal_t18c_obj_bchk(Obj),
    Is8 = ((al_len(Be) > 0) orelse (al_len(Bc) > 0)),
    Secs8 = case al_truthy(Is8) of
        true -> xal_rev_append(lists:reverse(Secs), [Be, Bc]);
        false -> Secs
    end,
    bytes_concat(
        [case al_truthy(Is8) of
            true -> "XAO8";
            false -> "XAO7"
        end | al_cons(bytes_u32(Flags), xal_rev_append(xal_u32_lens_rev(Secs8, nil), al_cons(bytes_u32(UteU32), Secs8)))]
    ).

%% Return the next packed BTBL/EXPORT field offset, or -1 for truncated or out-of-bounds data.
% -spec xal_btbl_field_end(string(), integer(), integer(), integer(), integer()) -> integer().
xal_btbl_field_end(Bin, Pos, N, Clen, Need) ->
    P1 = al_wrap((Pos + 4)),
    case (P1 > N) of
        true -> -1;
        false ->
            Off = bytes_u32_at(Bin, Pos),
            case (Off =:= 4294967295) of
                true -> P2 = al_wrap((P1 + 4)),
                case (P2 > N) of
                    true -> -1;
                    false ->
                        Slen = bytes_u32_at(Bin, P1),
                        case ((Slen > 268435456) orelse (Slen > al_wrap((N - P2)))) of
                            true -> -1;
                            false -> al_wrap((P2 + Slen))
                        end
                end;
                false -> case (al_wrap((Off + Need)) =< Clen) of
                    true -> P1;
                    false -> -1
                end
            end
    end.

%% Validate packed BTBL framing and local .cdata bounds before exposing an XAO7 payload.
% -spec xal_validate_btbl_bin(string(), integer(), integer(), integer()) -> boolean().
xal_validate_btbl_bin(Bin, Pos, N, Clen) ->
    case (Pos =:= N) of
        true -> true;
        false -> case (al_wrap((Pos + 8)) > N) of
            true -> nil;
            false -> Clo = bytes_u32_at(Bin, Pos),
            Name = bytes_u32_at(Bin, al_wrap((Pos + 4))),
            case ((not (Clo =:= 4294967295)) andalso (not (Name =:= 4294967295))) of
                true ->
                    case (al_wrap((Clo + 16)) =< Clen) of
                        true ->
                            case (Name < Clen) of
                                true ->
                                    xal_validate_btbl_bin(Bin, al_wrap((Pos + 8)), N, Clen);
                                false -> nil
                            end;
                        false -> nil
                    end;
                false ->
                    P1 = xal_btbl_field_end(Bin, Pos, N, Clen, 16),
                    case (P1 < 0) of
                        true -> nil;
                        false ->
                            P2 = xal_btbl_field_end(Bin, P1, N, Clen, 1),
                            case (P2 >= 0) of true -> xal_validate_btbl_bin(Bin, P2, N, Clen); false -> nil end
                    end
            end
        end
    end.

%% Accept only CAP_CHECKED masks built from defined capability bits (0..9 = 1023) plus optional verified
%% effect-poly closure bit 16, which is meaningless without a non-zero capability mask. BigInt-safe range
%% guards run first so a forged 64-bit word can never reach `fxand`.
% -spec xal_cchk_mask_valid_p(any()) -> boolean().
xal_cchk_mask_valid_p(V) ->
    ((V >= 0) andalso
        (V =< 131071) andalso
        ((V band 66559) =:= V) andalso
        (((V band 65536) =:= 0) orelse ((V band 1023) > 0))).

%% Walk a packed CAP_CHECKED section ([u32 slen, name, u64 cmask]*) rejecting bad framing, a non-zero mask
%% high word, and any mask bit the linker never validated, so a stale or forged .xao2 cannot smuggle one in.
% -spec xal_validate_cchk_bin(string(), integer(), integer()) -> boolean().
xal_validate_cchk_bin(Bin, Pos, End) ->
    case (Pos >= End) of
        true -> (Pos =:= End);
        false -> case (al_wrap((Pos + 4)) > End) of
            true -> nil;
            false -> Slen = bytes_u32_at(Bin, Pos),
            case ((Slen > 268435456) orelse (Slen > al_wrap((End - al_wrap((Pos + 4)))))) of
                true -> nil;
                false ->
                    Vpos = al_wrap((al_wrap((Pos + 4)) + Slen)),
                    Npos = al_wrap((Vpos + 8)),
                    case (Npos > End) of
                        true -> nil;
                        false ->
                            case (bytes_u32_at(Bin, al_wrap((Vpos + 4))) =:= 0) of
                                true ->
                                    case al_truthy(xal_cchk_mask_valid_p(bytes_u32_at(Bin, Vpos))) of
                                        true ->
                                            xal_validate_cchk_bin(Bin, Npos, End);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Bound-check each u32 section length of the XAO7 header from hpos, returning the 21 section start offsets
%% p0..p20 (p20 is the end of the last section) as a vector.
% local
% -spec xal_xao7_bounds(string(), xal_strlist(), integer(), integer(), xal_intlist()) -> list().
xal_xao7_bounds(Raw, Names, Hpos, Pos, Acc) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> al_apply(vec, lists:reverse(al_cons(Pos, Acc)));
        false ->
            xal_xao7_bounds(
                Raw,
                al_cdr(Names),
                al_wrap((Hpos + 4)),
                al_wrap((Pos + xal_check_sec_len(bytes_u32_at(Raw, Hpos), al_car(Names)))),
                al_cons(Pos, Acc)
            )
    end.

%% Slice XAO7 sections [i, end) out of raw by their start offsets pv, in order, in front of tail.
% local
% -spec xal_xao7_slices(string(), list(), integer(), integer(), any()) -> list().
xal_xao7_slices(Raw, Pv, I, End, Tail) ->
    case (I >= End) of
        true -> Tail;
        false ->
            xal_xao7_slices(
                Raw,
                Pv,
                I,
                al_wrap((End - 1)),
                al_cons(xal_slice_opt(Raw, al_at(Pv, al_wrap((End - 1))), al_at(Pv, End)), Tail)
            )
    end.

%% Validate packed `[u32 off, u32 slen, sym]*` definition table framing and optional max-offset bound (`max-off < 0` skips).
% local
% -spec xal_validate_defs_bin(string(), integer(), integer(), integer()) -> boolean().
xal_validate_defs_bin(Bin, Pos, End, MaxOff) ->
    case (Pos >= End) of
        true -> (Pos =:= End);
        false -> case (al_wrap((Pos + 8)) > End) of
            true -> nil;
            false -> Off = bytes_u32_at(Bin, Pos),
            Slen = bytes_u32_at(Bin, al_wrap((Pos + 4))),
            case (((MaxOff >= 0) andalso (Off > MaxOff)) orelse
                (Slen > 268435456) orelse
                (Slen > al_wrap((End - al_wrap((Pos + 8)))))) of
                true -> nil;
                false -> xal_validate_defs_bin(Bin, al_wrap((al_wrap((Pos + 8)) + Slen)), End, MaxOff)
            end
        end
    end.

%% Validate packed `[u32 slen, sym]*` string table framing (`rel_syms`), returning entry count or -1 if malformed.
% local
% -spec xal_count_syms_bin(string(), integer(), integer(), integer()) -> integer().
xal_count_syms_bin(Bin, Pos, End, Cnt) ->
    case (Pos >= End) of
        true -> case (Pos =:= End) of
            true -> Cnt;
            false -> -1
        end;
        false -> case (al_wrap((Pos + 4)) > End) of
            true -> -1;
            false -> Slen = bytes_u32_at(Bin, Pos),
            case ((Slen > 268435456) orelse (Slen > al_wrap((End - al_wrap((Pos + 4)))))) of
                true -> -1;
                false -> xal_count_syms_bin(Bin, al_wrap((al_wrap((Pos + 4)) + Slen)), End, al_wrap((Cnt + 1)))
            end
        end
    end.

%% Validate packed EXPORT records (`[u32 fnlen, fn, clo-field, cstr-field, u32 arity]*`) and local .cdata bounds.
% local
% -spec xal_validate_exports_bin(string(), integer(), integer(), integer()) -> boolean().
xal_validate_exports_bin(Bin, Pos, End, Clen) ->
    case (Pos >= End) of
        true -> (Pos =:= End);
        false -> case (al_wrap((Pos + 4)) > End) of
            true -> nil;
            false -> Fnlen = bytes_u32_at(Bin, Pos),
            case ((Fnlen > 268435456) orelse (Fnlen > al_wrap((End - al_wrap((Pos + 4)))))) of
                true -> nil;
                false ->
                    P1 = al_wrap((al_wrap((Pos + 4)) + Fnlen)),
                    P2 = xal_btbl_field_end(Bin, P1, End, Clen, 16),
                    case (P2 < 0) of
                        true -> nil;
                        false ->
                            P3 = xal_btbl_field_end(Bin, P2, End, Clen, 8),
                            case (P3 >= 0) of
                                true ->
                                    case (al_wrap((P3 + 4)) =< End) of
                                        true ->
                                            xal_validate_exports_bin(Bin, al_wrap((P3 + 4)), End, Clen);
                                        false -> nil
                                    end;
                                false -> nil
                            end
                    end
            end
        end
    end.

%% Validate packed relocation records (`[u32 off, u32 tc]*`): patch site bounds, local section bounds, and ext sym index.
% local
% -spec xal_validate_rels_bin(string(), integer(), integer(), list(integer()), integer(), boolean(), boolean()) -> boolean().
xal_validate_rels_bin(Bin, Pos, End, SecLens, Nsyms, IsText, IsA64) ->
    case (Pos >= End) of
        true -> (Pos =:= End);
        false -> case (al_wrap((Pos + 8)) > End) of
            true -> nil;
            false -> RawOff = bytes_u32_at(Bin, Pos),
            Tc = bytes_u32_at(Bin, al_wrap((Pos + 4))),
            SiteOk = case (al_truthy(IsText) andalso al_truthy(IsA64)) of
                true -> Kind = (RawOff bsr 29),
                Off = (RawOff band 536870911),
                Sz = case (Kind >= 2) of
                    true -> 8;
                    false -> 4
                end,
                ((Kind =< 3) andalso
                    ((Kind =:= 3) orelse ((Off band 3) =:= 0)) andalso
                    (al_wrap((Off + Sz)) =< al_at(SecLens, 0)));
                false -> case al_truthy(IsText) of
                    true -> (al_wrap((RawOff + 4)) =< al_at(SecLens, 0));
                    false -> (al_wrap((RawOff + 8)) =< al_at(SecLens, 3))
                end
            end,
            TgtOk = case (Tc >= 2147483648) of
                true -> ((Tc band 536870911) =< al_at(SecLens, ((Tc bsr 29) band 3)));
                false -> (Tc < Nsyms)
            end,
            case al_truthy(SiteOk) of
                true ->
                    case al_truthy(TgtOk) of
                        true ->
                            xal_validate_rels_bin(Bin, al_wrap((Pos + 8)), End, SecLens, Nsyms, IsText, IsA64);
                        false -> nil
                    end;
                false -> nil
            end
        end
    end.

%% Validate packed `[u32 slen, name, u64 val]*` metadata table framing (`uexp`, `uchk`, `cexp`).
% local
% -spec xal_validate_u64_tbl_bin(string(), integer(), integer()) -> boolean().
xal_validate_u64_tbl_bin(Bin, Pos, End) ->
    case (Pos >= End) of
        true -> (Pos =:= End);
        false -> case (al_wrap((Pos + 4)) > End) of
            true -> nil;
            false -> Slen = bytes_u32_at(Bin, Pos),
            case ((Slen > 268435456) orelse (al_wrap((Slen + 8)) > al_wrap((End - al_wrap((Pos + 4)))))) of
                true -> nil;
                false -> xal_validate_u64_tbl_bin(Bin, al_wrap((al_wrap((Pos + 12)) + Slen)), End)
            end
        end
    end.

%% Validate XAO7 / XAO8 magic, section lengths, user_text_end, and alignment, and slice a cached binary into a 27-slot
%% XaoObject. An `XAO8` object (Wave-T18) carries two more sections, the borrow masks `bexp` / `bchk` (slots 25 and
%% 26); an `XAO7` object decodes with both empty.
% -spec xal_decode_xao2(string()) -> any().
xal_decode_xao2(Raw) ->
    N = al_len(Raw),
    Is8 = xal_t18c_xao8_p(Raw),
    Hdr = case al_truthy(Is8) of
        true -> 100;
        false -> 92
    end,
    Last = case al_truthy(Is8) of
        true -> 22;
        false -> 20
    end,
    case ((N < Hdr) orelse (not (al_truthy(Is8) orelse al_truthy(string_eq_at(Raw, 0, "XAO7"))))) of
        true -> error("Invalid XAO7 magic or truncated header");
        false ->
            Flags = bytes_u32_at(Raw, 4),
            IsA64 = (not ((Flags band 16) =:= 0)),
            Pv = xal_xao7_bounds(
                Raw,
                case al_truthy(Is8) of
                    true -> xal_t18c_xao8_sec_names();
                    false -> xal_xao7_sec_names()
                end,
                8,
                Hdr,
                nil
            ),
            LId = al_wrap((al_at(Pv, 1) - al_at(Pv, 0))),
            LTb = al_wrap((al_at(Pv, 3) - al_at(Pv, 2))),
            LGb = al_wrap((al_at(Pv, 4) - al_at(Pv, 3))),
            LMb = al_wrap((al_at(Pv, 5) - al_at(Pv, 4))),
            LCb = al_wrap((al_at(Pv, 6) - al_at(Pv, 5))),
            LTr = al_wrap((al_at(Pv, 11) - al_at(Pv, 10))),
            LCr = al_wrap((al_at(Pv, 12) - al_at(Pv, 11))),
            UteRaw = bytes_u32_at(Raw, al_wrap((Hdr - 4))),
            Ute = case (UteRaw =:= 4294967295) of
                true -> nil;
                false -> UteRaw
            end,
            Nsyms = case (al_at(Pv, Last) =:= N) of
                true -> xal_count_syms_bin(Raw, al_at(Pv, 12), al_at(Pv, 13), 0);
                false -> -1
            end,
            SecLens = al_vec([LTb, LGb, LMb, LCb]),
            case (not ((Flags band -32) =:= 0)) of
                true -> error("Malformed XAO7 flags");
                false -> case (LId =:= 0) of
                    true -> error("Malformed XAO7 empty obj_id");
                    false -> case (al_truthy(IsA64) andalso (not ((LTb band 3) =:= 0))) of
                        true -> error("Malformed XAO7 AArch64 .text length (not a multiple of 4)");
                        false -> case ((not ((LTr band 7) =:= 0)) orelse (not ((LCr band 7) =:= 0))) of
                            true -> error("Malformed XAO7 relocation table length");
                            false -> case (not (al_at(Pv, Last) =:= N)) of
                                true -> error("Corrupted XAO7 payload length mismatch");
                                false -> case ((not (Ute =:= nil orelse Ute =:= [])) andalso
                                    ((Ute < 0) orelse (Ute > LTb) orelse (al_truthy(IsA64) andalso (not ((Ute band 3) =:= 0))))) of
                                    true -> error("Malformed XAO7 user_text_end");
                                    false -> case (not ((Nsyms >= 0) andalso
                                        al_truthy(xal_validate_defs_bin(Raw, al_at(Pv, 6), al_at(Pv, 7), LTb)) andalso
                                        al_truthy(xal_validate_defs_bin(Raw, al_at(Pv, 7), al_at(Pv, 8), LGb)) andalso
                                        al_truthy(xal_validate_defs_bin(Raw, al_at(Pv, 8), al_at(Pv, 9), LMb)) andalso
                                        al_truthy(xal_validate_defs_bin(Raw, al_at(Pv, 9), al_at(Pv, 10), LCb)) andalso
                                        al_truthy(xal_validate_rels_bin(Raw, al_at(Pv, 10), al_at(Pv, 11), SecLens, Nsyms, true, IsA64)) andalso
                                        al_truthy(xal_validate_rels_bin(Raw, al_at(Pv, 11), al_at(Pv, 12), SecLens, Nsyms, nil, IsA64)) andalso
                                        al_truthy(xal_validate_exports_bin(Raw, al_at(Pv, 13), al_at(Pv, 14), LCb)) andalso
                                        al_truthy(case (al_at(Pv, 14) =:= al_at(Pv, 15)) of
                                            true -> true;
                                            false ->
                                                case (LCb >= 16) of
                                                    true ->
                                                        xal_validate_defs_bin(Raw, al_at(Pv, 14), al_at(Pv, 15), al_wrap((LCb - 16)));
                                                    false -> nil
                                                end
                                        end) andalso
                                        al_truthy(xal_validate_u64_tbl_bin(Raw, al_at(Pv, 15), al_at(Pv, 16))) andalso
                                        al_truthy(xal_validate_u64_tbl_bin(Raw, al_at(Pv, 16), al_at(Pv, 17))) andalso
                                        al_truthy(xal_validate_u64_tbl_bin(Raw, al_at(Pv, 17), al_at(Pv, 18))))) of
                                        true -> error("Malformed XAO7 packed symbol or metadata table");
                                        false -> case (not al_truthy(xal_validate_cchk_bin(Raw, al_at(Pv, 18), al_at(Pv, 19)))) of
                                            true -> error("Malformed XAO7 cchk section");
                                            false -> case (not al_truthy(xal_validate_btbl_bin(Raw, al_at(Pv, 19), al_at(Pv, 20), LCb))) of
                                                true -> error("Malformed XAO7 btbl section");
                                                false -> case (al_truthy(Is8) andalso (not al_truthy(xal_t18c_bor_secs_ok(Raw, Pv)))) of
                                                    true -> error("Malformed XAO8 borrow-mask section");
                                                    false -> {values, al_apply(vec, [xal_slice_opt(Raw, al_at(Pv, 0), al_at(Pv, 1)) | [case ((Flags band 2) =:= 0) of
    true -> nil;
    false -> xal_slice_opt(Raw, al_at(Pv, 1), al_at(Pv, 2))
end | al_cons((not ((Flags band 1) =:= 0)), xal_xao7_slices(
    Raw,
    Pv,
    2,
    19,
    [
        (not ((Flags band 4) =:= 0)),
        (not ((Flags band 8) =:= 0)),
        IsA64,
        xal_slice_opt(Raw, al_at(Pv, 19), al_at(Pv, 20)),
        Ute,
        case al_truthy(Is8) of
            true -> xal_slice_opt(Raw, al_at(Pv, 20), al_at(Pv, 21));
            false -> ""
        end,
        case al_truthy(Is8) of
            true -> xal_slice_opt(Raw, al_at(Pv, 21), al_at(Pv, 22));
            false -> ""
        end
    ]
))]]), nil}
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

%% Decode an XAO7 binary payload, converting decoder errors into `(values nil err)` instead of raising.
% !caps: !try
% -spec xal_decode_xao2_safe(string()) -> any().
xal_decode_xao2_safe(Raw) ->
    R = al_try(fun() -> {values, O, E} = xal_decode_xao2(Raw),
    al_cons(O, E) end),
    case (al_at(R, 0) =:= ok) of
        true -> {values, al_car(al_at(R, 1)), al_cdr(al_at(R, 1))};
        false -> {values, nil, al_str(al_at(R, 1))}
    end.

%% Authenticate a cached .xao2 file via HMAC-SHA256 and decode its XAO7 payload.
% !caps: (!fs-ro !try)
% -spec xal_load_xao2_file(string(), string()) -> any().
xal_load_xao2_file(Key, Path) ->
    Raw = xal_read_authentic(Key, Path),
    case (Raw =:= nil orelse Raw =:= []) of
        true -> {values, nil, ("Missing or unauthenticated XAO2 cache file: " ++ Path)};
        false -> xal_decode_xao2_safe(Raw)
    end.

%% XAO1 ASCII Serializer (canonical format matching xa_xao_builder)
%% Unpack length-prefixed external relocation symbol strings into a 2-level 256-way vector.
% -spec xal_unpack_syms_v256_loop(string(), integer(), integer(), xal_strlist()) -> xal_strv256().
xal_unpack_syms_v256_loop(Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> xal_list_to_v256(lists:reverse(Acc));
        false ->
            {values, S, Npos} = xal_read_str_at(Bin, Pos),
            xal_unpack_syms_v256_loop(Bin, Npos, N, al_cons(S, Acc))
    end.

%% Build an O(1) 256-way symbol lookup vector from an XAO7 object's rel-syms binary.
% -spec xal_unpack_syms_v256(string()) -> xal_strv256().
xal_unpack_syms_v256(Bin) ->
    xal_unpack_syms_v256_loop(Bin, 0, al_len(Bin), nil).

%% XAO1 name escaping (see xa-xao-esc in src/xa_comp_mod_xao.aln): \\ \s \t \n \r for backslash/space/TAB/LF/CR, \e for "".
%% Map a special byte (backslash, space, tab, LF, CR) to its XAO1 ASCII escape sequence.
% -spec xal_esc_rep(integer()) -> any().
xal_esc_rep(C) ->
    case (C =:= 92) of
        true -> "\\\\";
        false -> case (C =:= 32) of
            true -> "\\s";
            false -> case (C =:= 9) of
                true -> "\\t";
                false -> case (C =:= 10) of
                    true -> "\\n";
                    false -> case (C =:= 13) of
                        true -> "\\r";
                        false -> nil
                    end
                end
            end
        end
    end.

%% Tail-recursively escape special characters in a symbol name for XAO1 ASCII serialization.
% -spec xal_esc_loop(string(), integer(), integer(), integer(), xal_strlist()) -> string().
xal_esc_loop(S, I, N, Start, Acc) ->
    case (I >= N) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(S, Start, N), Acc)));
        false ->
            R = xal_esc_rep(al_at(S, I)),
            case (R =:= nil orelse R =:= []) of
                true -> xal_esc_loop(S, al_wrap((I + 1)), N, Start, Acc);
                false -> xal_esc_loop(S, al_wrap((I + 1)), N, al_wrap((I + 1)), [R | al_cons(al_sub(S, Start, I), Acc)])
            end
    end.

%% Escape an arbitrary symbol name into a single whitespace-free XAO1 ASCII token (empty -> \e).
% -spec xal_esc(string()) -> string().
xal_esc(S) ->
    case (al_len(S) =:= 0) of
        true -> "\\e";
        false -> xal_esc_loop(S, 0, al_len(S), 0, nil)
    end.

%% Reverse of xal-esc on text[a,b): returns the name, or nil when the token holds a malformed escape.
% -spec xal_unesc_loop(string(), integer(), integer(), integer(), xal_strlist()) -> any().
xal_unesc_loop(S, I, B, Start, Acc) ->
    case (I >= B) of
        true -> bytes_concat(lists:reverse(al_cons(al_sub(S, Start, B), Acc)));
        false -> case (not (al_at(S, I) =:= 92)) of
            true -> xal_unesc_loop(S, al_wrap((I + 1)), B, Start, Acc);
            false -> case (al_wrap((I + 1)) >= B) of
                true -> nil;
                false -> C = al_at(S, al_wrap((I + 1))),
                Rep = case (C =:= 92) of
                    true -> "\\";
                    false -> case (C =:= 115) of
                        true -> " ";
                        false -> case (C =:= 116) of
                            true -> "\t";
                            false -> case (C =:= 110) of
                                true -> "\n";
                                false -> case (C =:= 114) of
                                    true -> "\r";
                                    false -> nil
                                end
                            end
                        end
                    end
                end,
                case (Rep =:= nil orelse Rep =:= []) of
                    true -> nil;
                    false -> xal_unesc_loop(S, al_wrap((I + 2)), B, al_wrap((I + 2)), [Rep | al_cons(al_sub(S, Start, I), Acc)])
                end
            end
        end
    end.

%% Unescape an XAO1 symbol token slice (decoding \e to empty string), returning nil on malformed escapes.
% -spec xal_unesc_slice(string(), integer(), integer()) -> any().
xal_unesc_slice(S, A, B) ->
    case ((al_wrap((B - A)) =:= 2) andalso
        (al_at(S, A) =:= 92) andalso
        (al_at(S, al_wrap((A + 1))) =:= 101)) of
        true -> "";
        false -> xal_unesc_loop(S, A, B, A, nil)
    end.

%% Serialize packed binary section definitions into XAO1 '<TAG> <sym> <off>' lines.
% -spec xal_ser_defs_loop(string(), string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_ser_defs_loop(Tag, Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            Off = xal_read_u32_at(Bin, Pos),
            Slen = xal_read_u32_at(Bin, al_wrap((Pos + 4))),
            S0 = al_wrap((Pos + 8)),
            Sym = xal_read_slice_at(Bin, S0, Slen, "def sym"),
            S1 = al_wrap((S0 + Slen)),
            Ln = bytes_concat([Tag, " ", xal_esc(Sym), " ", al_str(Off), "\n"]),
            xal_ser_defs_loop(Tag, Bin, S1, N, al_cons(Ln, Acc))
    end.

%% Serialize packed x86-64 relocations into XAO1 '<TAG> <off> <sym>' lines.
% -spec xal_ser_rels_loop(string(), string(), integer(), integer(), xal_strv256(), xal_strlist()) -> xal_strlist().
xal_ser_rels_loop(Tag, Bin, Pos, N, Sv256, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            Off = xal_read_u32_at(Bin, Pos),
            Idx = xal_read_u32_at(Bin, al_wrap((Pos + 4))),
            Sym = xal_v256_ref(Sv256, Idx),
            Ln = bytes_concat([Tag, " ", al_str(Off), " ", xal_esc(Sym), "\n"]),
            xal_ser_rels_loop(Tag, Bin, al_wrap((Pos + 8)), N, Sv256, al_cons(Ln, Acc))
    end.

%% Read an EXPORT closure/cstring field as either an external symbol name or '@cdata+<off>'.
% -spec xal_read_exp_field_str(string(), integer()) -> any().
xal_read_exp_field_str(Bin, Pos) ->
    Off = xal_read_u32_at(Bin, Pos),
    case (Off =:= 4294967295) of
        true -> xal_read_str_at(Bin, al_wrap((Pos + 4)));
        false -> {values, ("@cdata+" ++ al_str(Off)), al_wrap((Pos + 4))}
    end.

%% Serialize packed binary EXPORT records into XAO1 ASCII lines.
% -spec xal_ser_exports_loop(string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_ser_exports_loop(Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            xal_binds(
                ((fn(p1))(xal_read_str_at(Bin, Pos)))((clo(p2))(xal_read_exp_field_str(Bin, p1)), (cstr(p3))(xal_read_exp_field_str(Bin, p2))),
                [begin
                    Ar = xal_u32_to_i32(xal_read_u32_at(Bin, p3)),
                    Ln = bytes_concat(["EXPORT ", xal_esc(fn), " ", xal_esc(clo), " ", xal_esc(cstr), " ", al_str(Ar), "\n"]),
                    xal_ser_exports_loop(Bin, al_wrap((p3 + 4)), N, al_cons(Ln, Acc))
                end]
            )
    end.

%% Serialize packed binary BTBL records into XAO1 'BTBL <clo> <cstr>' lines.
% -spec xal_ser_btbl_loop(string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_ser_btbl_loop(Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Clo, P1} = xal_read_exp_field_str(Bin, Pos),
            {values, Cstr, P2} = xal_read_exp_field_str(Bin, P1),
            Ln = bytes_concat(["BTBL ", xal_esc(Clo), " ", xal_esc(Cstr), "\n"]),
            xal_ser_btbl_loop(Bin, P2, N, al_cons(Ln, Acc))
    end.

%% Serialize packed uniqueness/capability u64 mask tables into XAO1 ASCII lines.
% -spec xal_ser_uniq_lines_loop(string(), string(), integer(), integer(), xal_strlist()) -> xal_strlist().
xal_ser_uniq_lines_loop(Tag, Bin, Pos, N, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            {values, Nm, P1} = xal_read_str_at(Bin, Pos),
            Um = xal_read_u64_at(Bin, P1),
            Ln = bytes_concat([Tag, " ", xal_esc(Nm), " ", al_str(Um), "\n"]),
            xal_ser_uniq_lines_loop(Tag, Bin, al_wrap((P1 + 8)), N, al_cons(Ln, Acc))
    end.

%% Map an AArch64 3-bit relocation kind (0..3) to its XAO1 directive name.
% -spec xal_a64_rel_tag(integer()) -> string().
xal_a64_rel_tag(Kind) ->
    case Kind of
        0 -> "TEXT_REL_A64_CALL26";
        1 -> "TEXT_REL_A64_JUMP26";
        2 -> "TEXT_REL_A64_ADR21";
        3 -> "TEXT_REL_A64_ABS64";
        _ -> error("Invalid AArch64 relocation kind")
    end.

%% Serialize packed AArch64 relocations (unpacking kind and 29-bit offset) into XAO1 ASCII lines.
% -spec xal_ser_a64_rels_loop(string(), integer(), integer(), xal_strv256(), xal_strlist()) -> xal_strlist().
xal_ser_a64_rels_loop(Bin, Pos, N, Sv256, Acc) ->
    case (Pos >= N) of
        true -> Acc;
        false ->
            RawOff = xal_read_u32_at(Bin, Pos),
            Kind = ((RawOff bsr 29) band 7),
            Off = (RawOff band 536870911),
            Idx = xal_read_u32_at(Bin, al_wrap((Pos + 4))),
            Sym = xal_v256_ref(Sv256, Idx),
            Tag = xal_a64_rel_tag(Kind),
            Ln = bytes_concat([Tag, " ", al_str(Off), " ", xal_esc(Sym), "\n"]),
            xal_ser_a64_rels_loop(Bin, al_wrap((Pos + 8)), N, Sv256, al_cons(Ln, Acc))
    end.

%% Serialize an in-memory XaoObject back into canonical XAO1 ASCII format.
% -spec xal_serialize_xao1(list()) -> string().
xal_serialize_xao1(Obj) ->
    ObjId = al_at(Obj, 0),
    InitSym = al_at(Obj, 1),
    Tb = al_at(Obj, 3),
    Gb = al_at(Obj, 4),
    Mb = al_at(Obj, 5),
    Cb = al_at(Obj, 6),
    Td = al_at(Obj, 7),
    Gd = al_at(Obj, 8),
    Md = al_at(Obj, 9),
    Cd = al_at(Obj, 10),
    Tr = al_at(Obj, 11),
    Cr = al_at(Obj, 12),
    Sv = xal_unpack_syms_v256(al_at(Obj, 13)),
    Ex = al_at(Obj, 14),
    Xc = al_at(Obj, 15),
    Ue = al_at(Obj, 16),
    Uc = al_at(Obj, 17),
    Ce = al_at(Obj, 18),
    Cc = al_at(Obj, 19),
    Ee = al_at(Obj, 20),
    Pi = al_at(Obj, 21),
    IsA64 = al_vec_get_or(Obj, 22, nil),
    Bt = xal_obj_btbl(Obj),
    Ute = case (al_len(Obj) > 24) of
        true -> al_at(Obj, 24);
        false -> nil
    end,
    A0 = [("XAO1 " ++ ObjId ++ "\n")],
    A0a = case al_truthy(IsA64) of
        true -> al_cons("ARCH aarch64\n", A0);
        false -> A0
    end,
    A1 = al_cons(("INIT " ++ case InitSym of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> "NONE" end ++ "\n"), A0a),
    A2 = al_cons(("TEXT_LEN " ++ al_str(al_len(Tb)) ++ "\n"), A1),
    A3 = al_cons(("TEXT_HEX " ++ xal_hex_encode(Tb) ++ "\n"), A2),
    A4 = xal_ser_defs_loop("TEXT_DEF", Td, 0, al_len(Td), A3),
    A5 = case al_truthy(IsA64) of
        true -> xal_ser_a64_rels_loop(Tr, 0, al_len(Tr), Sv, A4);
        false -> xal_ser_rels_loop("TEXT_REL32", Tr, 0, al_len(Tr), Sv, A4)
    end,
    A6 = al_cons(("GDATA_LEN " ++ al_str(al_len(Gb)) ++ "\n"), A5),
    A7 = al_cons(("GDATA_HEX " ++ xal_hex_encode(Gb) ++ "\n"), A6),
    A8 = xal_ser_defs_loop("GDATA_DEF", Gd, 0, al_len(Gd), A7),
    A9 = case ((al_len(Mb) > 0) orelse (al_len(Md) > 0)) of
        true ->
            _Th1 = A8,
            _Th2 = al_cons(("MDATA_LEN " ++ al_str(al_len(Mb)) ++ "\n"), _Th1),
            _Th3 = al_cons(("MDATA_HEX " ++ xal_hex_encode(Mb) ++ "\n"), _Th2),
            xal_ser_defs_loop("MDATA_DEF", Md, 0, al_len(Md), _Th3);
        false -> A8
    end,
    A10 = al_cons(("CDATA_LEN " ++ al_str(al_len(Cb)) ++ "\n"), A9),
    A11 = al_cons(("CDATA_HEX " ++ xal_hex_encode(Cb) ++ "\n"), A10),
    A12 = xal_ser_defs_loop("CDATA_DEF", Cd, 0, al_len(Cd), A11),
    A12b = xal_ser_defs_loop("CDATA_DEF", Xc, 0, al_len(Xc), A12),
    A13 = xal_ser_rels_loop("CDATA_REL64", Cr, 0, al_len(Cr), Sv, A12b),
    A14 = xal_ser_exports_loop(Ex, 0, al_len(Ex), A13),
    A14b = xal_ser_btbl_loop(Bt, 0, al_len(Bt), A14),
    A14t = case (Ute =:= nil orelse Ute =:= []) of
        true -> A14b;
        false -> al_cons(("USER_TEXT_END " ++ al_str(Ute) ++ "\n"), A14b)
    end,
    A14u = xal_ser_uniq_lines_loop("UNIQ_EXPORT", Ue, 0, al_len(Ue), A14t),
    A14c0 = xal_ser_uniq_lines_loop("UNIQ_CHECKED", Uc, 0, al_len(Uc), A14u),
    A14bx = xal_ser_uniq_lines_loop(
        "UNIQ_BORROW",
        xal_t18c_obj_bexp(Obj),
        0,
        al_len(xal_t18c_obj_bexp(Obj)),
        A14c0
    ),
    A14c = xal_ser_uniq_lines_loop(
        "UNIQ_BORROW_CHECKED",
        xal_t18c_obj_bchk(Obj),
        0,
        al_len(xal_t18c_obj_bchk(Obj)),
        A14bx
    ),
    A14ce = xal_ser_uniq_lines_loop("CAP_EXPORT", Ce, 0, al_len(Ce), A14c),
    A14cc = xal_ser_uniq_lines_loop("CAP_CHECKED", Cc, 0, al_len(Cc), A14ce),
    A14ee = case al_truthy(Ee) of
        true -> al_cons("EFF_ESCAPE 1\n", A14cc);
        false -> A14cc
    end,
    _Th1_1 = case al_truthy(Pi) of
        true -> al_cons("PURE_IND_CALL 1\n", A14ee);
        false -> A14ee
    end,
    _Th2_1 = al_cons("END\n", _Th1_1),
    _Th3_1 = lists:reverse(_Th2_1),
    bytes_concat(_Th3_1).

%% XAO1 ASCII Parser (zero-line-copy fast path using string-find)
%% Check whether a byte is horizontal/CR line whitespace inside an XAO1 line (space, tab, CR).
% -spec xal_is_line_ws(integer()) -> boolean().
xal_is_line_ws(C) ->
    ((C =:= 32) orelse (C =:= 9) orelse (C =:= 13)).

%% Advance past leading horizontal whitespace within an XAO1 line slice.
% -spec xal_skip_ws_l(string(), integer(), integer()) -> integer().
xal_skip_ws_l(S, I, End) ->
    case ((I < End) andalso al_truthy(xal_is_line_ws(al_at(S, I)))) of
        true -> xal_skip_ws_l(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Retreat past trailing horizontal whitespace within an XAO1 line slice.
% -spec xal_trim_ws_r(string(), integer(), integer()) -> integer().
xal_trim_ws_r(S, Start, I) ->
    case ((I > Start) andalso al_truthy(xal_is_line_ws(al_at(S, al_wrap((I - 1)))))) of
        true -> xal_trim_ws_r(S, Start, al_wrap((I - 1)));
        false -> I
    end.

%% Scan forward to the next whitespace byte or line end to delimit an XAO1 token.
% -spec xal_scan_nonws(string(), integer(), integer()) -> integer().
xal_scan_nonws(S, I, End) ->
    case ((I < End) andalso (not al_truthy(xal_is_line_ws(al_at(S, I))))) of
        true -> xal_scan_nonws(S, al_wrap((I + 1)), End);
        false -> I
    end.

%% Return the [start, end) bounds of the next whitespace-separated token in an XAO1 line.
% -spec xal_next_tok(string(), integer(), integer()) -> any().
xal_next_tok(S, I, End) ->
    T0 = xal_skip_ws_l(S, I, End),
    case (T0 >= End) of
        true -> {values, -1, -1};
        false -> {values, T0, xal_scan_nonws(S, T0, End)}
    end.

%% Parse '<sym> <offset>' arguments from an XAO1 *_DEF directive.
% -spec xal_parse_def_args(string(), integer(), integer()) -> any().
xal_parse_def_args(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(b0(b1)),
        {values, nil, 0, nil},
        [begin
            {values, Off, Ok} = xal_parse_int_slice(S, b0, b1),
            Nm = xal_unesc_slice(S, a0, a1),
            case (al_truthy(Ok) andalso al_truthy(Nm)) of
                true -> {values, Nm, Off, true};
                false -> {values, nil, 0, nil}
            end
        end]
    ).

%% Parse '<offset> <sym>' arguments from an XAO1 *_REL* directive.
% -spec xal_parse_rel_args(string(), integer(), integer()) -> any().
xal_parse_rel_args(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(b0(b1)),
        {values, 0, nil, nil},
        [begin
            {values, Off, Ok} = xal_parse_int_slice(S, a0, a1),
            Nm = xal_unesc_slice(S, b0, b1),
            case (al_truthy(Ok) andalso al_truthy(Nm)) of
                true -> {values, Off, Nm, true};
                false -> {values, 0, nil, nil}
            end
        end]
    ).

%% Parse '<fn> <clo> <cstr> <arity>' arguments from an XAO1 EXPORT directive.
% -spec xal_parse_exp_args(string(), integer(), integer()) -> any().
xal_parse_exp_args(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(b0(b1), c0(c1), d0(d1)),
        {values, nil, nil},
        [begin
            {values, Ar, Ok} = xal_parse_int_slice(S, d0, d1),
            N1 = xal_unesc_slice(S, a0, a1),
            N2 = xal_unesc_slice(S, b0, b1),
            N3 = xal_unesc_slice(S, c0, c1),
            case (al_truthy(Ok) andalso
                (Ar >= 0) andalso
                al_truthy(N1) andalso
                al_truthy(N2) andalso
                al_truthy(N3)) of
                true -> {values, al_vec([N1, N2, N3, Ar]), true};
                false -> {values, nil, nil}
            end
        end]
    ).

%% Parse '<clo> <cstr>' arguments from an XAO1 BTBL directive.
% -spec xal_parse_btbl_args(string(), integer(), integer()) -> any().
xal_parse_btbl_args(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(b0(b1)),
        {values, nil, nil},
        [begin
            N1 = xal_unesc_slice(S, a0, a1),
            N2 = xal_unesc_slice(S, b0, b1),
            case (al_truthy(N1) andalso al_truthy(N2)) of
                true -> {values, al_cons(N1, N2), true};
                false -> {values, nil, nil}
            end
        end]
    ).

%% Validate '@cdata+<off>' and local CDATA_DEF symbol refs in parsed XAO1 EXPORT or BTBL entries against .cdata length.
% -spec xal_check_btbl_field_bounds(string(), xal_intmap(), integer(), integer(), string(), string()) -> any().
xal_check_btbl_field_bounds(Sym, Cmap, Clen, Need, ObjId, Tag) ->
    case ((al_len(Sym) >= 7) andalso al_truthy(string_eq_at(Sym, 0, "@cdata+"))) of
        true ->
            {values, Off, Ok} = xal_parse_int_slice(Sym, 7, al_len(Sym)),
            case (al_truthy(Ok) andalso (Off >= 0) andalso (al_wrap((Off + Need)) =< Clen)) of
                true -> nil;
                false -> ("Object " ++ ObjId ++ ": " ++ Tag ++ " @cdata offset out of range: " ++ Sym)
            end;
        false ->
            Off_1 = maps:get(Sym, Cmap, nil),
            case ((not (Off_1 =:= nil orelse Off_1 =:= [])) andalso
                ((Off_1 < 0) orelse (al_wrap((Off_1 + Need)) > Clen))) of
                true -> ("Object " ++ ObjId ++ ": " ++ Tag ++ " local symbol offset out of range: " ++ Sym);
                false -> nil
            end
    end.

%% Validate all parsed XAO1 EXPORT entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
% -spec xal_check_exports_bounds(xal_veclist(), xal_intmap(), integer(), string()) -> any().
xal_check_exports_bounds(Exps, Cmap, Clen, ObjId) ->
    case (Exps =:= nil orelse Exps =:= []) of
        true -> nil;
        false ->
            E = al_car(Exps),
            E1 = xal_check_btbl_field_bounds(al_at(E, 1), Cmap, Clen, 16, ObjId, "EXPORT"),
            case al_truthy(E1) of
                true -> E1;
                false ->
                    E2 = xal_check_btbl_field_bounds(al_at(E, 2), Cmap, Clen, 8, ObjId, "EXPORT"),
                    case al_truthy(E2) of
                        true -> E2;
                        false -> xal_check_exports_bounds(al_cdr(Exps), Cmap, Clen, ObjId)
                    end
            end
    end.

%% Validate all parsed XAO1 BTBL entries for in-bounds '@cdata+<off>' and local CDATA_DEF offsets before packing.
% -spec xal_check_btbl_bounds(list(xal_strpair()), xal_intmap(), integer(), string()) -> any().
xal_check_btbl_bounds(Btbl, Cmap, Clen, ObjId) ->
    case (Btbl =:= nil orelse Btbl =:= []) of
        true -> nil;
        false ->
            E = al_car(Btbl),
            E1 = xal_check_btbl_field_bounds(al_car(E), Cmap, Clen, 16, ObjId, "BTBL"),
            case al_truthy(E1) of
                true -> E1;
                false ->
                    E2 = xal_check_btbl_field_bounds(al_cdr(E), Cmap, Clen, 1, ObjId, "BTBL"),
                    case al_truthy(E2) of
                        true -> E2;
                        false -> xal_check_btbl_bounds(al_cdr(Btbl), Cmap, Clen, ObjId)
                    end
            end
    end.

%% Parse '<name> <u60-mask>' arguments from XAO1 UNIQ_* or CAP_* directives.
% -spec xal_parse_uniq_args(string(), integer(), integer()) -> any().
xal_parse_uniq_args(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(b0(b1)),
        {values, nil, 0, nil},
        [begin
            {values, Um, Ok} = xal_parse_u60_slice(S, b0, b1),
            Nm = xal_unesc_slice(S, a0, a1),
            case (al_truthy(Ok) andalso al_truthy(Nm)) of
                true -> {values, Nm, Um, true};
                false -> {values, nil, 0, nil}
            end
        end]
    ).

%% Parse a strict 0/1 boolean flag argument from EFF_ESCAPE or PURE_IND_CALL directives.
% -spec xal_parse_flag_arg(string(), integer(), integer()) -> any().
xal_parse_flag_arg(S, P0, End) ->
    xal_with_toks(
        S,
        P0,
        End,
        (a0(a1))(),
        {values, nil, nil},
        [begin
            {values, V, Ok} = xal_parse_int_slice(S, a0, a1),
            case (al_truthy(Ok) andalso ((V =:= 0) orelse (V =:= 1))) of
                true -> {values, (V =:= 1), true};
                false -> {values, nil, nil}
            end
        end]
    ).

%% Parse state vec (30 slots):
%%  0:obj-id 1:init-sym 2:tlen 3:tb 4:tdefs 5:trels
%%  6:glen 7:gb 8:gdefs 9:mlen 10:mb 11:mdefs
%% 12:clen 13:cb 14:cdefs 15:crels 16:exps 17:uexp-map 18:uchk-map
%% 19:cexp-map 20:cchk-map 21:eff-escape 22:pure-ind-call
%% 23:is-a64 24:saw-a64-rel 25:saw-x64-rel 26:seen-arch
%% 27:btbl 28:user-text-end 29:seen-ute
%% Verify every section definition offset is within [0, sec-len] and below the 29-bit local-reloc limit.
% -spec xal_check_defs_bounds(list(xal_strintpair()), integer(), boolean(), string(), string()) -> any().
xal_check_defs_bounds(Defs, SecLen, DisallowEmpty, Kind, ObjId) ->
    case (Defs =:= nil orelse Defs =:= []) of
        true -> nil;
        false ->
            D = al_car(Defs),
            Sym = al_car(D),
            Off = al_cdr(D),
            case ((Off < 0) orelse
                (Off > SecLen) orelse
                (Off >= 536870912) orelse
                (al_truthy(DisallowEmpty) andalso (SecLen =:= 0))) of
                true -> ("Object " ++ ObjId ++ ": " ++ Kind ++ " " ++ Sym ++ " offset " ++ al_str(Off) ++ " out of range");
                false -> xal_check_defs_bounds(al_cdr(Defs), SecLen, DisallowEmpty, Kind, ObjId)
            end
    end.

%% Verify every parsed XAO1 text/cdata relocation offset lies within the section bounds (preventing 32-bit wraparound).
% -spec xal_check_rels_bounds(list(xal_intstrpair()), integer(), boolean(), boolean(), string()) -> any().
xal_check_rels_bounds(Rels, SecLen, IsA64, IsCdata, ObjId) ->
    case (Rels =:= nil orelse Rels =:= []) of
        true -> nil;
        false ->
            R = al_car(Rels),
            Raw = al_car(R),
            Kind = case (al_truthy(IsA64) andalso (not al_truthy(IsCdata))) of
                true -> (Raw bsr 29);
                false -> 0
            end,
            Off = case (al_truthy(IsA64) andalso (not al_truthy(IsCdata))) of
                true -> (Raw band 536870911);
                false -> Raw
            end,
            Need = case al_truthy(IsCdata) of
                true -> 8;
                false -> case (al_truthy(IsA64) andalso (Kind >= 2)) of
                    true -> 8;
                    false -> 4
                end
            end,
            Tag = case al_truthy(IsCdata) of
                true -> "CDATA_REL64";
                false -> case al_truthy(IsA64) of
                    true -> "TEXT_REL_A64";
                    false -> "TEXT_REL32"
                end
            end,
            case ((Off < 0) orelse (al_wrap((Off + Need)) > SecLen)) of
                true -> ("Object " ++ ObjId ++ ": " ++ Tag ++ " offset out of range");
                false -> xal_check_rels_bounds(al_cdr(Rels), SecLen, IsA64, IsCdata, ObjId)
            end
    end.

%% Validate section sizes, arch/reloc consistency, and def/reloc bounds, then build the packed XaoObject.
% -spec xal_xao1_finish(list(), boolean()) -> any().
xal_xao1_finish(St, SawEnd) ->
    ObjId = al_at(St, 0),
    InitSym = al_at(St, 1),
    Tlen = al_at(St, 2),
    Tb = al_at(St, 3),
    Glen = al_at(St, 6),
    Gb = al_at(St, 7),
    Mlen = al_at(St, 9),
    Mb = al_at(St, 10),
    Clen = al_at(St, 12),
    Cb = al_at(St, 13),
    IsA64 = al_at(St, 23),
    SawA64Rel = al_at(St, 24),
    SawX64Rel = al_at(St, 25),
    Tdefs = lists:reverse(al_at(St, 4)),
    Trels = lists:reverse(al_at(St, 5)),
    Gdefs = lists:reverse(al_at(St, 8)),
    Mdefs = lists:reverse(al_at(St, 11)),
    Cdefs = lists:reverse(al_at(St, 14)),
    Crels = lists:reverse(al_at(St, 15)),
    Exps = lists:reverse(al_at(St, 16)),
    Btbl = lists:reverse(al_at(St, 27)),
    Ute = al_at(St, 28),
    DefErr = case al_truthy(ObjId) of
        true ->
            begin
                Cmap = case ((Exps =:= nil orelse Exps =:= []) andalso (Btbl =:= nil orelse Btbl =:= [])) of
                    true -> #{};
                    false -> xal_build_cdata_off_map(Cdefs, #{})
                end,
                case xal_check_defs_bounds(Tdefs, al_len(Tb), nil, "TEXT_DEF", ObjId) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case xal_check_defs_bounds(Gdefs, al_len(Gb), true, "GDATA_DEF", ObjId) of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case xal_check_defs_bounds(Mdefs, al_len(Mb), true, "MDATA_DEF", ObjId) of
                                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                    _ ->
                                        case xal_check_defs_bounds(Cdefs, al_len(Cb), true, "CDATA_DEF", ObjId) of
                                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                            _ ->
                                                case xal_check_exports_bounds(Exps, Cmap, al_len(Cb), ObjId) of
                                                    AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                    _ ->
                                                        case xal_check_btbl_bounds(Btbl, Cmap, al_len(Cb), ObjId) of
                                                            AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                            _ ->
                                                                case xal_check_rels_bounds(Trels, al_len(Tb), IsA64, nil, ObjId) of
                                                                    AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                    _ ->
                                                                        xal_check_rels_bounds(Crels, al_len(Cb), IsA64, true, ObjId)
                                                                end
                                                        end
                                                end
                                        end
                                end
                        end
                end
            end;
        false -> nil
    end,
    case (ObjId =:= nil orelse ObjId =:= []) of
        true -> {values, nil, "Missing XAO1 header"};
        false -> case (SawEnd =:= nil orelse SawEnd =:= []) of
            true -> {values, nil, ("Object " ++ ObjId ++ ": missing END directive")};
            false -> case ((al_len(Tb) > 268435456) orelse
                (al_len(Gb) > 268435456) orelse
                (al_len(Mb) > 268435456) orelse
                (al_len(Cb) > 268435456)) of
                true -> {values, nil, ("Object " ++ ObjId ++ ": section exceeds 256 MiB limit")};
                false -> case ((Tlen >= 0) andalso (not (al_len(Tb) =:= Tlen))) of
                    true -> {values, nil, ("Object " ++ ObjId ++ ": TEXT_LEN mismatch")};
                    false -> case (al_truthy(IsA64) andalso (not ((al_len(Tb) band 3) =:= 0))) of
                        true -> {values, nil, ("Object " ++ ObjId ++ ": malformed AArch64 .text length (not a multiple of 4)")};
                        false -> case ((not (Ute =:= nil orelse Ute =:= [])) andalso
                            ((Ute < 0) orelse
                                (Ute > al_len(Tb)) orelse
                                (al_truthy(IsA64) andalso (not ((Ute band 3) =:= 0))))) of
                            true -> {values, nil, ("Object " ++ ObjId ++ ": malformed USER_TEXT_END")};
                            false -> case (al_truthy(IsA64) andalso al_truthy(SawX64Rel)) of
                                true -> {values, nil, ("Object " ++ ObjId ++ ": TEXT_REL32 not valid in ARCH aarch64 object")};
                                false -> case ((not al_truthy(IsA64)) andalso al_truthy(SawA64Rel)) of
                                    true -> {values, nil, ("Object " ++ ObjId ++ ": AArch64 text relocations require ARCH aarch64")};
                                    false -> case ((Glen >= 0) andalso (not (al_len(Gb) =:= Glen))) of
                                        true -> {values, nil, ("Object " ++ ObjId ++ ": GDATA_LEN mismatch")};
                                        false -> case ((Mlen >= 0) andalso (not (al_len(Mb) =:= Mlen))) of
                                            true -> {values, nil, ("Object " ++ ObjId ++ ": MDATA_LEN mismatch")};
                                            false -> case ((Clen >= 0) andalso (not (al_len(Cb) =:= Clen))) of
                                                true -> {values, nil, ("Object " ++ ObjId ++ ": CDATA_LEN mismatch")};
                                                false -> case al_truthy(DefErr) of
                                                    true -> {values, nil, DefErr};
                                                    false -> Obj0 = xal_build_obj_full(
                                                        ObjId,
                                                        InitSym,
                                                        nil,
                                                        Tb,
                                                        Tdefs,
                                                        Trels,
                                                        Gb,
                                                        Gdefs,
                                                        Mb,
                                                        Mdefs,
                                                        Cb,
                                                        Cdefs,
                                                        Crels,
                                                        Exps,
                                                        IsA64,
                                                        Btbl,
                                                        Ute
                                                    ),
                                                    Obj1 = al_put(al_put(al_put(al_put(al_put(al_put(Obj0, 16, xal_pack_u64_map(al_at(St, 17))), 17, xal_pack_u64_map(al_at(St, 18))), 18, xal_pack_u64_map(al_at(St, 19))), 19, xal_pack_u64_map(al_at(St, 20))), 20, al_at(St, 21)), 21, al_at(St, 22)),
                                                    {values, al_put(al_put(Obj1, 25, xal_pack_u64_map(al_at(St, 30))), 26, xal_pack_u64_map(al_at(St, 31))), nil}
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

%% Check that a parsed XAO1 *_LEN value succeeded and lies within [0, 256 MiB].
% -spec xal_xao1_sec_len_ok(integer(), boolean()) -> boolean().
xal_xao1_sec_len_ok(V, Ok) ->
    case al_truthy(Ok) of true -> ((V >= 0) andalso (V =< 268435456)); false -> nil end.

%% Parse and alignment-check an AArch64 relocation line, packing (kind<<29 | off) into parse state.
% -spec xal_parse_a64_rel_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_parse_a64_rel_line(Text, R0, L1, Lineno, St, Kind, Tag) ->
    {values, Off, Sym, Ok} = xal_parse_rel_args(Text, R0, L1),
    case (al_truthy(Ok) andalso
        (Off >= 0) andalso
        (Off < 536870912) andalso
        ((Kind =:= 3) orelse ((Off band 3) =:= 0))) of
        true ->
            Packed = (al_wrap((Kind bsl 29)) bor Off),
            St1 = al_put(St, 5, al_cons(al_cons(Packed, Sym), al_at(St, 5))),
            {values, al_put(St1, 24, true), nil, nil};
        false -> {values, nil, nil, ("Line " ++ al_str(Lineno) ++ ": malformed " ++ Tag)}
    end.

%% Reject the current XAO1 line with the standard "Line N: <msg>" parser diagnostic.
% local
% -spec xal_xao1_bad(integer(), string()) -> any().
xal_xao1_bad(Lineno, Msg) ->
    {values, nil, nil, ("Line " ++ al_str(Lineno) ++ ": " ++ Msg)}.

%% Parse a `<TAG> sym off` definition line, consing (sym . off) onto parse-state list slot.
% local
% -spec xal_xao1_def_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_xao1_def_line(Text, R0, L1, Lineno, St, Slot, Tag) ->
    {values, Sym, Off, Ok} = xal_parse_def_args(Text, R0, L1),
    case al_truthy(Ok) of
        true -> {values, al_put(St, Slot, al_cons(al_cons(Sym, Off), al_at(St, Slot))), nil, nil};
        false -> xal_xao1_bad(Lineno, ("malformed " ++ Tag))
    end.

%% Parse a `<TAG> off sym` x86-64 relocation line (offset within 256 MiB), consing (off . sym) onto slot.
% local
% -spec xal_xao1_rel_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_xao1_rel_line(Text, R0, L1, Lineno, St, Slot, Tag) ->
    {values, Off, Sym, Ok} = xal_parse_rel_args(Text, R0, L1),
    case (al_truthy(Ok) andalso (Off >= 0) andalso (Off =< 268435456)) of
        true -> {values, al_put(St, Slot, al_cons(al_cons(Off, Sym), al_at(St, Slot))), nil, nil};
        false -> xal_xao1_bad(Lineno, ("malformed " ++ Tag))
    end.

%% Parse a `<TAG> name mask` !unique/capability line into the map at slot; zero masks are dropped when skip-zero.
% local
% -spec xal_xao1_mask_line(string(), integer(), integer(), integer(), list(), integer(), string(), boolean(), boolean()) -> any().
xal_xao1_mask_line(Text, R0, L1, Lineno, St, Slot, Tag, SkipZero, CapChk) ->
    {values, Nm, M, Ok} = xal_parse_uniq_args(Text, R0, L1),
    case (not (al_truthy(Ok) andalso ((not al_truthy(CapChk)) orelse al_truthy(xal_cchk_mask_valid_p(M))))) of
        true -> xal_xao1_bad(Lineno, ("malformed " ++ Tag));
        false -> case (al_truthy(SkipZero) andalso (not (M > 0))) of
            true -> {values, St, nil, nil};
            false -> {values, al_put(St, Slot, al_put(al_at(St, Slot), string:lowercase(Nm), M)), nil, nil}
        end
    end.

%% Parse a `<TAG> 0|1` boolean flag line into slot.
% local
% -spec xal_xao1_flag_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_xao1_flag_line(Text, R0, L1, Lineno, St, Slot, Tag) ->
    {values, Flg, Ok} = xal_parse_flag_arg(Text, R0, L1),
    case al_truthy(Ok) of
        true -> {values, al_put(St, Slot, Flg), nil, nil};
        false -> xal_xao1_bad(Lineno, ("malformed " ++ Tag))
    end.

%% Parse a `<SEC>_LEN n` declared section length (0..256 MiB) into slot.
% local
% -spec xal_xao1_len_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_xao1_len_line(Text, R0, L1, Lineno, St, Slot, Tag) ->
    {values, V, Ok} = xal_parse_int_slice(Text, R0, L1),
    case al_truthy(xal_xao1_sec_len_ok(V, Ok)) of
        true -> {values, al_put(St, Slot, V), nil, nil};
        false -> xal_xao1_bad(Lineno, ("bad " ++ Tag))
    end.

%% Decode a `<SEC>_HEX bytes` section payload (at most 256 MiB of bytes) into slot.
% local
% -spec xal_xao1_hex_line(string(), integer(), integer(), integer(), list(), integer(), string()) -> any().
xal_xao1_hex_line(Text, R0, L1, Lineno, St, Slot, Tag) ->
    case (al_wrap((L1 - R0)) > 536870912) of
        true -> xal_xao1_bad(Lineno, (Tag ++ " exceeds 256 MiB limit"));
        false ->
            {values, B, Err} = xal_hex_decode(Text, R0, L1),
            case al_truthy(Err) of
                true -> xal_xao1_bad(Lineno, Err);
                false -> {values, al_put(St, Slot, B), nil, nil}
            end
    end.

%% Read the single value token after a one-shot directive, as (values a0 a1 err-msg); err-msg is nil on success.
% local
% -spec xal_xao1_one_tok(string(), integer(), integer(), string()) -> any().
xal_xao1_one_tok(Text, R0, L1, Tag) ->
    {values, A0, A1} = xal_next_tok(Text, R0, L1),
    case (A0 < 0) of
        true -> {values, A0, A1, ("missing " ++ Tag ++ " value")};
        false -> case (xal_skip_ws_l(Text, A1, L1) >= L1) of
            true -> {values, A0, A1, nil};
            false -> {values, A0, A1, ("malformed " ++ Tag)}
        end
    end.

%% Dispatch and parse a single non-empty XAO1 directive line into the 30-slot parser state vector.
% -spec xal_xao1_line(string(), integer(), integer(), integer(), list()) -> any().
xal_xao1_line(Text, L0, L1, Lineno, St) ->
    {values, K0, K1} = xal_next_tok(Text, L0, L1),
    Tag = al_sub(Text, K0, K1),
    R0 = xal_skip_ws_l(Text, K1, L1),
    case (Tag =:= "TEXT_REL32") of
        true -> {values, St2, Done, Err} = xal_xao1_rel_line(Text, R0, L1, Lineno, St, 5, Tag),
        {values, case al_truthy(Err) of
    true -> nil;
    false -> al_put(St2, 25, true)
end, Done, Err};
        false -> case (Tag =:= "TEXT_REL_A64_CALL26") of
            true -> xal_parse_a64_rel_line(Text, R0, L1, Lineno, St, 0, Tag);
            false -> case (Tag =:= "TEXT_REL_A64_JUMP26") of
                true -> xal_parse_a64_rel_line(Text, R0, L1, Lineno, St, 1, Tag);
                false -> case (Tag =:= "TEXT_REL_A64_ADR21") of
                    true -> xal_parse_a64_rel_line(Text, R0, L1, Lineno, St, 2, Tag);
                    false -> case (Tag =:= "TEXT_REL_A64_ABS64") of
                        true -> xal_parse_a64_rel_line(Text, R0, L1, Lineno, St, 3, Tag);
                        false -> case (Tag =:= "ARCH") of
                            true -> case al_truthy(al_at(St, 26)) of
                                true -> xal_xao1_bad(Lineno, "Duplicate ARCH directive in XAO1");
                                false ->
                                    {values, A0, A1, Terr} = xal_xao1_one_tok(Text, R0, L1, Tag),
                                    Arch = case al_truthy(Terr) of
                                        true -> "";
                                        false -> al_sub(Text, A0, A1)
                                    end,
                                    St1 = al_put(St, 26, true),
                                    case al_truthy(Terr) of
                                        true -> xal_xao1_bad(Lineno, Terr);
                                        false -> case (Arch =:= "aarch64") of
                                            true -> {values, al_put(St1, 23, true), nil, nil};
                                            false -> case (Arch =:= "x86_64") of
                                                true -> {values, al_put(St1, 23, nil), nil, nil};
                                                false -> xal_xao1_bad(Lineno, ("unknown ARCH " ++ Arch))
                                            end
                                        end
                                    end
                            end;
                            false -> case (Tag =:= "TEXT_DEF") of
                                true -> xal_xao1_def_line(Text, R0, L1, Lineno, St, 4, Tag);
                                false -> case (Tag =:= "CDATA_DEF") of
                                    true -> xal_xao1_def_line(Text, R0, L1, Lineno, St, 14, Tag);
                                    false -> case (Tag =:= "CDATA_REL64") of
                                        true -> xal_xao1_rel_line(Text, R0, L1, Lineno, St, 15, Tag);
                                        false -> case (Tag =:= "GDATA_DEF") of
                                            true -> xal_xao1_def_line(Text, R0, L1, Lineno, St, 8, Tag);
                                            false -> case (Tag =:= "MDATA_DEF") of
                                                true -> xal_xao1_def_line(Text, R0, L1, Lineno, St, 11, Tag);
                                                false -> case (Tag =:= "EXPORT") of
                                                    true -> {values, Exp, Ok} = xal_parse_exp_args(Text, R0, L1),
                                                    case al_truthy(Ok) of
                                                        true -> {values, al_put(St, 16, al_cons(Exp, al_at(St, 16))), nil, nil};
                                                        false -> xal_xao1_bad(Lineno, "malformed EXPORT")
                                                    end;
                                                    false -> case (Tag =:= "BTBL") of
                                                        true -> {values, Bt, Ok_1} = xal_parse_btbl_args(Text, R0, L1),
                                                        case al_truthy(Ok_1) of
                                                            true -> {values, al_put(St, 27, al_cons(Bt, al_at(St, 27))), nil, nil};
                                                            false -> xal_xao1_bad(Lineno, "malformed BTBL")
                                                        end;
                                                        false -> case (Tag =:= "USER_TEXT_END") of
                                                            true -> case al_truthy(al_at(St, 29)) of
                                                                true -> xal_xao1_bad(Lineno, "Duplicate USER_TEXT_END directive in XAO1");
                                                                false ->
                                                                    {values, A0_1, A1_1, Terr_1} = xal_xao1_one_tok(Text, R0, L1, Tag),
                                                                    case al_truthy(Terr_1) of
                                                                        true -> xal_xao1_bad(Lineno, Terr_1);
                                                                        false ->
                                                                            {values, V, Ok_2} = xal_parse_int_slice(Text, A0_1, A1_1),
                                                                            case al_truthy(xal_xao1_sec_len_ok(V, Ok_2)) of
                                                                                true -> {values, al_put(al_put(St, 28, V), 29, true), nil, nil};
                                                                                false -> xal_xao1_bad(Lineno, "bad USER_TEXT_END")
                                                                            end
                                                                    end
                                                            end;
                                                            false -> case (Tag =:= "UNIQ_EXPORT") of
                                                                true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 17, Tag, true, nil);
                                                                false -> case (Tag =:= "UNIQ_CHECKED") of
                                                                    true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 18, Tag, nil, nil);
                                                                    false -> case (Tag =:= "UNIQ_BORROW") of
                                                                        true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 30, Tag, true, nil);
                                                                        false -> case (Tag =:= "UNIQ_BORROW_CHECKED") of
                                                                            true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 31, Tag, nil, nil);
                                                                            false -> case (Tag =:= "CAP_EXPORT") of
                                                                                true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 19, Tag, true, nil);
                                                                                false -> case (Tag =:= "CAP_CHECKED") of
                                                                                    true -> xal_xao1_mask_line(Text, R0, L1, Lineno, St, 20, Tag, nil, true);
                                                                                    false -> case (Tag =:= "EFF_ESCAPE") of
                                                                                        true -> xal_xao1_flag_line(Text, R0, L1, Lineno, St, 21, Tag);
                                                                                        false -> case (Tag =:= "PURE_IND_CALL") of
                                                                                            true -> xal_xao1_flag_line(Text, R0, L1, Lineno, St, 22, Tag);
                                                                                            false -> case (Tag =:= "END") of
                                                                                                true -> {values, St, true, nil};
                                                                                                false -> case (Tag =:= "XAO1") of
                                                                                                    true -> case (not al_null(al_at(St, 0))) of
                                                                                                        true -> xal_xao1_bad(Lineno, "Duplicate XAO1 directive");
                                                                                                        false -> case (R0 >= L1) of
                                                                                                            true -> xal_xao1_bad(Lineno, "XAO1 missing obj_id");
                                                                                                            false -> {values, al_put(St, 0, al_sub(Text, R0, L1)), nil, nil}
                                                                                                        end
                                                                                                    end;
                                                                                                    false -> case (Tag =:= "INIT") of
                                                                                                        true -> V_1 = case (R0 >= L1) of
                                                                                                            true -> "";
                                                                                                            false -> al_sub(Text, R0, L1)
                                                                                                        end,
                                                                                                        {values, al_put(St, 1, case ((V_1 =:= "") orelse (V_1 =:= "NONE")) of
    true -> nil;
    false -> V_1
end), nil, nil};
                                                                                                        false -> case (Tag =:= "TEXT_LEN") of
                                                                                                            true -> xal_xao1_len_line(Text, R0, L1, Lineno, St, 2, Tag);
                                                                                                            false -> case (Tag =:= "TEXT_HEX") of
                                                                                                                true -> xal_xao1_hex_line(Text, R0, L1, Lineno, St, 3, Tag);
                                                                                                                false -> case (Tag =:= "GDATA_LEN") of
                                                                                                                    true -> xal_xao1_len_line(Text, R0, L1, Lineno, St, 6, Tag);
                                                                                                                    false -> case (Tag =:= "GDATA_HEX") of
                                                                                                                        true -> xal_xao1_hex_line(Text, R0, L1, Lineno, St, 7, Tag);
                                                                                                                        false -> case (Tag =:= "MDATA_LEN") of
                                                                                                                            true -> xal_xao1_len_line(Text, R0, L1, Lineno, St, 9, Tag);
                                                                                                                            false -> case (Tag =:= "MDATA_HEX") of
                                                                                                                                true -> xal_xao1_hex_line(Text, R0, L1, Lineno, St, 10, Tag);
                                                                                                                                false -> case (Tag =:= "CDATA_LEN") of
                                                                                                                                    true -> xal_xao1_len_line(Text, R0, L1, Lineno, St, 12, Tag);
                                                                                                                                    false -> case (Tag =:= "CDATA_HEX") of
                                                                                                                                        true -> xal_xao1_hex_line(Text, R0, L1, Lineno, St, 13, Tag);
                                                                                                                                        false -> xal_xao1_bad(Lineno, ("unknown XAO1 directive " ++ Tag))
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
                end
            end
        end
    end.

%% Stream through XAO1 text line by line without copying lines until END or EOF.
% -spec xal_parse_xao1_loop(string(), integer(), integer(), integer(), list()) -> any().
xal_parse_xao1_loop(Text, Pos, N, Lineno, St) ->
    case (Pos >= N) of
        true -> xal_xao1_finish(St, nil);
        false ->
            Nl = bytes_find_byte(Text, Pos, 10),
            RawEnd = case (Nl < 0) of
                true -> N;
                false -> Nl
            end,
            Nxt = case (Nl < 0) of
                true -> N;
                false -> al_wrap((Nl + 1))
            end,
            L0 = xal_skip_ws_l(Text, Pos, RawEnd),
            L1 = xal_trim_ws_r(Text, L0, RawEnd),
            case (L0 >= L1) of
                true -> xal_parse_xao1_loop(Text, Nxt, N, al_wrap((Lineno + 1)), St);
                false ->
                    {values, St2, Done, Err} = xal_xao1_line(Text, L0, L1, Lineno, St),
                    case al_truthy(Err) of
                        true -> {values, nil, Err};
                        false -> case al_truthy(Done) of
                            true -> xal_xao1_finish(St2, true);
                            false -> xal_parse_xao1_loop(Text, Nxt, N, al_wrap((Lineno + 1)), St2)
                        end
                    end
            end
    end.

%% Parse XAO1 ASCII compiler output inside a temporary arena into a packed XaoObject.
% -spec xal_parse_xao1(string()) -> any().
xal_parse_xao1(Text) ->
    R = begin
        % with-arena
        {values, Obj, Err} = xal_parse_xao1_loop(
            Text,
            0,
            al_len(Text),
            1,
            al_vec([
                nil,
                nil,
                -1,
                "",
                nil,
                nil,
                -1,
                "",
                nil,
                -1,
                "",
                nil,
                -1,
                "",
                nil,
                nil,
                nil,
                #{},
                #{},
                #{},
                #{},
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                nil,
                #{},
                #{}
            ])
        ),
        al_vec([Obj, Err])
    end,
    {values, al_at(R, 0), al_at(R, 1)}.

%% Check whether raw bytes start with a valid 64-bit ARM64 Mach-O MH_OBJECT header (0xFEEDFACF, CPU_TYPE_ARM64).
% -spec xal_macho_arm64_valid_p(string()) -> boolean().
xal_macho_arm64_valid_p(Bs) ->
    (is_list(Bs) andalso
        (al_len(Bs) >= 32) andalso
        (al_at(Bs, 0) =:= 207) andalso
        (al_at(Bs, 1) =:= 250) andalso
        (al_at(Bs, 2) =:= 237) andalso
        (al_at(Bs, 3) =:= 254) andalso
        (al_at(Bs, 4) =:= 12) andalso
        (al_at(Bs, 5) =:= 0) andalso
        (al_at(Bs, 6) =:= 0) andalso
        (al_at(Bs, 7) =:= 1) andalso
        (al_at(Bs, 12) =:= 1) andalso
        (al_at(Bs, 13) =:= 0) andalso
        (al_at(Bs, 14) =:= 0) andalso
        (al_at(Bs, 15) =:= 0)).

%% Read a little-endian unsigned 32-bit integer at byte offset `off` inside `bs`.
% local
% -spec xal_u32_le(string(), integer()) -> integer().
xal_u32_le(Bs, Off) ->
    (al_at(Bs, Off) bor (al_wrap((al_at(Bs, al_wrap((Off + 1))) bsl 8)) bor (al_wrap((al_at(Bs, al_wrap((Off + 2))) bsl 16)) bor al_wrap((al_at(Bs, al_wrap((Off + 3))) bsl 24))))).

%% Encode a 32-bit unsigned integer `v` as 4 little-endian raw bytes.
% local
% -spec xal_put_u32_le(integer()) -> string().
xal_put_u32_le(V) ->
    bytes_concat(
        [
            bytes_byte((V band 255)),
            bytes_byte(((V bsr 8) band 255)),
            bytes_byte(((V bsr 16) band 255)),
            bytes_byte(((V bsr 24) band 255))
        ]
    ).

%% Scan Mach-O 64-bit load commands to locate `LC_SYMTAB` (cmd == 2); returns `(vec symoff nsyms stroff strsize)` or nil.
% local
% -spec xal_macho_find_symtab(string(), integer(), integer(), integer()) -> any().
xal_macho_find_symtab(Bs, Off, Rem, N) ->
    case ((Rem =< 0) orelse (al_wrap((Off + 8)) > N)) of
        true -> nil;
        false ->
            Cmd = xal_u32_le(Bs, Off),
            Csz = xal_u32_le(Bs, al_wrap((Off + 4))),
            case (Csz < 8) of
                true -> nil;
                false -> case ((Cmd =:= 2) andalso (Csz >= 24) andalso (al_wrap((Off + 24)) =< N)) of
                    true -> al_vec([
                        xal_u32_le(Bs, al_wrap((Off + 8))),
                        xal_u32_le(Bs, al_wrap((Off + 12))),
                        xal_u32_le(Bs, al_wrap((Off + 16))),
                        xal_u32_le(Bs, al_wrap((Off + 20)))
                    ]);
                    false -> xal_macho_find_symtab(Bs, al_wrap((Off + Csz)), al_wrap((Rem - 1)), N)
                end
            end
    end.

%% Extract all external defined (`N_SECT | N_EXT`, non-stab, non-private-ext) symbol names from a Mach-O 64-bit symtab,
%% deduplicating `strx` offsets and bounding total extracted bytes to O(N) so hostile overlapping strtab bombs cannot OOM.
% local
% -spec xal_macho_collect_ext_syms(string(), integer(), integer(), integer(), integer(), integer(), integer(), #{integer() => boolean()}, integer(), xal_strlist()) -> xal_strlist().
xal_macho_collect_ext_syms(Bs, Symoff, I, Nsyms, Stroff, Strlim, N, Seen, Rem, Acc) ->
    case ((I >= Nsyms) orelse (Rem =< 0)) of
        true -> Acc;
        false ->
            Eoff = al_wrap((Symoff + al_wrap((I * 16)))),
            case (al_wrap((Eoff + 16)) > N) of
                true -> Acc;
                false ->
                    Strx = xal_u32_le(Bs, Eoff),
                    Ntype = al_at(Bs, al_wrap((Eoff + 4))),
                    case ((Ntype =:= 15) andalso
                        (Strx > 0) andalso
                        (not maps:is_key(Strx, Seen)) andalso
                        (al_wrap((Stroff + Strx)) < Strlim)) of
                        true ->
                            S0 = al_wrap((Stroff + Strx)),
                            Nul = bytes_find_byte_in(Bs, S0, Strlim, 0),
                            S1 = case (Nul >= S0) of
                                true -> Nul;
                                false -> Strlim
                            end,
                            Slen = al_wrap((S1 - S0)),
                            case ((Slen =< 0) orelse (Slen > Rem)) of
                                true ->
                                    xal_macho_collect_ext_syms(
                                        Bs,
                                        Symoff,
                                        al_wrap((I + 1)),
                                        Nsyms,
                                        Stroff,
                                        Strlim,
                                        N,
                                        al_put(Seen, Strx, true),
                                        case (Slen > Rem) of
                                            true -> 0;
                                            false -> Rem
                                        end,
                                        Acc
                                    );
                                false ->
                                    xal_macho_collect_ext_syms(
                                        Bs,
                                        Symoff,
                                        al_wrap((I + 1)),
                                        Nsyms,
                                        Stroff,
                                        Strlim,
                                        N,
                                        al_put(Seen, Strx, true),
                                        al_wrap((Rem - Slen)),
                                        al_cons(al_sub(Bs, S0, S1), Acc)
                                    )
                            end;
                        false -> xal_macho_collect_ext_syms(Bs, Symoff, al_wrap((I + 1)), Nsyms, Stroff, Strlim, N, Seen, Rem, Acc)
                    end
            end
    end.

%% Tail-recursively deduplicate adjacent repeats from an already-sorted string list.
% local
% -spec xal_dedup_sorted_strs(xal_strlist(), any(), xal_strlist()) -> xal_strlist().
xal_dedup_sorted_strs(Xs, Prev, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            X = al_car(Xs),
            case (is_list(Prev) andalso (X =:= Prev)) of
                true -> xal_dedup_sorted_strs(al_cdr(Xs), Prev, Acc);
                false -> xal_dedup_sorted_strs(al_cdr(Xs), X, al_cons(X, Acc))
            end
    end.

%% Extract sorted, deduplicated external defined symbol names from a Mach-O 64-bit object file in O(N log N).
% local
% -spec xal_macho_ext_syms(string()) -> xal_strlist().
xal_macho_ext_syms(Bs) ->
    N = al_len(Bs),
    Ncmds = case (N >= 32) of
        true -> xal_u32_le(Bs, 16);
        false -> 0
    end,
    St = xal_macho_find_symtab(Bs, 32, Ncmds, N),
    case (St =:= nil orelse St =:= []) of
        true -> nil;
        false ->
            Stroff = al_at(St, 2),
            Strsize = al_at(St, 3),
            Strlim = case ((Stroff < 0) orelse (Stroff > N)) of
                true -> N;
                false ->
                    E = al_wrap((Stroff + Strsize)),
                    case (E < N) of
                        true -> E;
                        false -> N
                    end
            end,
            xal_dedup_sorted_strs(
                xal_sort_str_list(
                    xal_macho_collect_ext_syms(
                        Bs,
                        al_at(St, 0),
                        0,
                        al_at(St, 1),
                        Stroff,
                        Strlim,
                        N,
                        #{},
                        al_wrap((al_wrap((N * 2)) + 65536)),
                        nil
                    )
                ),
                nil,
                nil
            )
    end.

%% Right-pad ASCII string `s` with spaces to exact width `w` for deterministic BSD `ar` headers.
% local
% -spec xal_ar_pad_right(string(), integer()) -> string().
xal_ar_pad_right(S, W) ->
    N = al_len(S),
    case (N >= W) of
        true -> al_sub(S, 0, W);
        false -> xal_ar_pad_right((S ++ " "), W)
    end.

%% Encode one BSD `ar` member header + payload (with even-byte padding).
% local
% -spec xal_ar_member(string(), string(), string()) -> string().
xal_ar_member(Name, Mode, Payload) ->
    Sz = al_len(Payload),
    Hdr = bytes_concat(
        [
            xal_ar_pad_right(Name, 16),
            xal_ar_pad_right("0", 12),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right("0", 6),
            xal_ar_pad_right(Mode, 8),
            xal_ar_pad_right(al_str(Sz), 10),
            "`\n"
        ]
    ),
    Pad = case ((Sz band 1) =:= 1) of
        true -> "\n";
        false -> ""
    end,
    bytes_concat([Hdr, Payload, Pad]).

%% Build `(ranlib-entries-rev . strtab-parts-rev . strtab-len)` for sorted external symbols pointing at `member-off`.
% local
% -spec xal_symdef_build_loop(xal_strlist(), integer(), integer(), xal_strlist(), xal_strlist()) -> any().
xal_symdef_build_loop(Syms, MemberOff, Strx, RlAcc, StAcc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> {values, bytes_concat(lists:reverse(RlAcc)), bytes_concat(lists:reverse(StAcc)), Strx};
        false ->
            S = al_car(Syms),
            Entry = bytes_concat([xal_put_u32_le(Strx), xal_put_u32_le(MemberOff)]),
            SNul = (S ++ bytes_byte(0)),
            xal_symdef_build_loop(
                al_cdr(Syms),
                MemberOff,
                al_wrap((Strx + al_len(SNul))),
                al_cons(Entry, RlAcc),
                al_cons(SNul, StAcc)
            )
    end.

%% Return `k` zero bytes for 8-byte alignment padding in BSD `__.SYMDEF SORTED` tables and `#1/N` names.
% local
% -spec xal_nul_pad(integer(), xal_strlist()) -> string().
xal_nul_pad(K, Acc) ->
    case (K =< 0) of
        true -> bytes_concat(Acc);
        false -> xal_nul_pad(al_wrap((K - 1)), al_cons(bytes_byte(0), Acc))
    end.

%% Pack a single Mach-O arm64 `.o` object into a real Apple/BSD `ar` archive with a `__.SYMDEF SORTED` TOC
%% and 8-byte aligned 64-bit Mach-O member payload (matching `llvm-ar --format=darwin` and Apple `ld64`).
% local
% -spec xal_bsd_ar_pack(string(), string()) -> string().
xal_bsd_ar_pack(ObjName, ObjBytes) ->
    Syms = xal_macho_ext_syms(ObjBytes),
    Nsyms = al_len(Syms),
    RlBytes = al_wrap((Nsyms * 8)),
    StRawLen = xal_symdef_strtab_len(Syms, 0),
    StPad = (al_wrap((8 - (StRawLen band 7))) band 7),
    StLen = al_wrap((StRawLen + StPad)),
    TocBodyLen = al_wrap((20 + al_wrap((4 + al_wrap((RlBytes + al_wrap((4 + StLen)))))))),
    ObjOff = al_wrap((68 + TocBodyLen)),
    NameLen = al_len(ObjName),
    NameMin = al_wrap((NameLen + 1)),
    ExtNameLen = al_wrap((NameMin + (al_wrap((4 - (NameMin band 7))) band 7))),
    ExtNameBytes = (ObjName ++ xal_nul_pad(al_wrap((ExtNameLen - NameLen)), nil)),
    {values, RlBlob, StBlob, _Sl} = xal_symdef_build_loop(Syms, ObjOff, 0, nil, nil),
    TocName = ("__.SYMDEF SORTED" ++ xal_nul_pad(4, nil)),
    TocBody = bytes_concat([TocName, xal_put_u32_le(RlBytes), RlBlob, xal_put_u32_le(StLen), StBlob, xal_nul_pad(StPad, nil)]),
    M1 = xal_ar_member("#1/20", "0", TocBody),
    M2 = xal_ar_member(("#1/" ++ al_str(ExtNameLen)), "100644", (ExtNameBytes ++ ObjBytes)),
    bytes_concat(["!<arch>\n", M1, M2]).

%% Sum exact NUL-terminated string table bytes across `syms`.
% local
% -spec xal_symdef_strtab_len(xal_strlist(), integer()) -> integer().
xal_symdef_strtab_len(Syms, Acc) ->
    case (Syms =:= nil orelse Syms =:= []) of
        true -> Acc;
        false -> xal_symdef_strtab_len(al_cdr(Syms), al_wrap((Acc + al_wrap((al_len(al_car(Syms)) + 1)))))
    end.

%% Extract `(mod-names . import-names)` from top-level parsed forms of one source file.
% local
% -spec xal_macho_scan_forms(any(), xal_strlist(), xal_strlist()) -> {xal_strlist(), xal_strlist()}.
xal_macho_scan_forms(Forms, Mods, Imps) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> al_cons(lists:reverse(Mods), lists:reverse(Imps));
        false ->
            F = al_car(Forms),
            case ((is_list(F) andalso F =/= []) andalso is_atom(al_car(F)) andalso al_pairp(al_cdr(F))) of
                true ->
                    Hn = string:lowercase(al_str(al_car(F))),
                    case ((Hn =:= "module") andalso is_atom(al_car(al_cdr(F)))) of
                        true -> Mn = string:lowercase(al_str(al_car(al_cdr(F)))),
                        SubRes = xal_macho_scan_forms(al_cdr(al_cdr(F)), nil, nil),
                        xal_macho_scan_forms(al_cdr(Forms), al_cons(Mn, Mods), (al_cdr(SubRes) ++ Imps));
                        false -> case ((Hn =:= "import") andalso is_atom(al_car(al_cdr(F)))) of
                            true -> xal_macho_scan_forms(
                                al_cdr(Forms),
                                Mods,
                                al_cons(string:lowercase(al_str(al_car(al_cdr(F)))), Imps)
                            );
                            false -> xal_macho_scan_forms(al_cdr(Forms), Mods, Imps)
                        end
                    end;
                false -> xal_macho_scan_forms(al_cdr(Forms), Mods, Imps)
            end
    end.

%% Parse one source string and return `(mod-names . import-names)` for Mach-O dependency ordering.
% local
% -spec xal_macho_file_meta(string()) -> {xal_strlist(), xal_strlist()}.
xal_macho_file_meta(Src) ->
    Pr = al_try_parse_lisp(Src),
    case (al_at(Pr, 0) =:= ok) of
        true -> xal_macho_scan_forms(al_at(Pr, 1), nil, nil);
        false -> [nil]
    end.

%% Return true when `xs` is a proper list containing only strings.
% local
% -spec xal_macho_str_list_p(any()) -> boolean().
xal_macho_str_list_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false -> case ((is_list(Xs) andalso Xs =/= []) andalso is_list(al_car(Xs))) of
            true -> xal_macho_str_list_p(al_cdr(Xs));
            false -> nil
        end
    end.

%% Read a cached per-module metadata entry `(mod-names . import-names)` from `cache-dir`, or nil on miss/corruption.
% local
% !caps: (!fs-ro !try)
% -spec xal_macho_read_meta_cache(string(), string()) -> any().
xal_macho_read_meta_cache(Path, Mkey) ->
    Raw = xal_read_input(Path),
    case ((Raw =:= nil orelse Raw =:= []) orelse
        (al_len(Raw) < 74) orelse
        (not (al_sub(Raw, 0, 7) =:= "ALNMM1\n")) orelse
        (not (al_at(Raw, 71) =:= 10))) of
        true -> nil;
        false ->
            Csum = al_sub(Raw, 7, 71),
            Payload = al_sub(Raw, 72, al_len(Raw)),
            Want = xal_sha256_hex(("ALNMM1-SUM\n" ++ Mkey ++ "\n" ++ Payload)),
            case (not (Want =:= Csum)) of
                true -> nil;
                false ->
                    Pr = al_try_parse_lisp(Payload),
                    case ((al_at(Pr, 0) =:= ok) andalso
                        al_pairp(al_at(Pr, 1)) andalso
                        al_null(al_cdr(al_at(Pr, 1))) andalso
                        al_pairp(al_car(al_at(Pr, 1)))) of
                        true ->
                            Rec = al_car(al_at(Pr, 1)),
                            case (al_truthy(xal_macho_str_list_p(al_car(Rec))) andalso
                                al_truthy(xal_macho_str_list_p(al_cdr(Rec)))) of
                                true -> Rec;
                                false -> nil
                            end;
                        false -> nil
                    end
            end
    end.

%% Atomically write a key-bound per-module metadata cache entry inside `cache-dir` (mode 0600).
% local
% !caps: (!io !fs !try)
% -spec xal_macho_write_meta_cache(string(), string(), {xal_strlist(), xal_strlist()}) -> any().
xal_macho_write_meta_cache(Path, Mkey, Meta) ->
    Payload = format_sexp(Meta),
    Csum = xal_sha256_hex(("ALNMM1-SUM\n" ++ Mkey ++ "\n" ++ Payload)),
    Body = ("ALNMM1\n" ++ Csum ++ "\n" ++ Payload),
    Tmp = (Path ++ ".tmp." ++ al_str(sys_time_ns())),
    Wr = al_try(fun() -> case al_truthy(bytes_write_file(Body, Tmp, 384)) of
        true ->
            sys_rename(Tmp, Path);
        false -> nil
    end end),
    case ((al_at(Wr, 0) =:= ok) andalso al_truthy(al_at(Wr, 1))) of
        true -> nil;
        false ->
            al_try(fun() -> sys_unlink(Tmp) end),
            nil
    end.

%% Load or parse per-module metadata for every manifest entry, counting genuine parse cache hits and misses.
% local
% !caps: (!io !fs !try)
% -spec xal_macho_load_metas_loop(integer(), integer(), list(), any(), string(), string(), list(any()), #{string() => integer()}, integer(), integer()) -> any().
xal_macho_load_metas_loop(Idx, N, Fvec, SrcMap, CompKey, CacheDir, MetasAcc, ModOwner, Hits, Misses) ->
    case (Idx >= N) of
        true -> {values, al_apply(vec, lists:reverse(MetasAcc)), ModOwner, Hits, Misses};
        false ->
            Fs = al_at(Fvec, Idx),
            Fpath = al_at(Fs, 1),
            Fhash = al_at(Fs, 4),
            Mkey = xal_hash16_multi(["macho-meta-v1", CompKey, Fhash]),
            Mpath = xal_path_join(CacheDir, ("mmeta_" ++ Mkey ++ ".meta")),
            Hit = xal_macho_read_meta_cache(Mpath, Mkey),
            case (not (Hit =:= nil orelse Hit =:= [])) of
                true ->
                    xal_macho_load_metas_loop(
                        al_wrap((Idx + 1)),
                        N,
                        Fvec,
                        SrcMap,
                        CompKey,
                        CacheDir,
                        al_cons(Hit, MetasAcc),
                        xal_macho_reg_mods(al_car(Hit), Idx, ModOwner),
                        al_wrap((Hits + 1)),
                        Misses
                    );
                false ->
                    Cached = case al_truthy(SrcMap) of
                        true -> maps:get(Idx, SrcMap, nil);
                        false -> nil
                    end,
                    Src = case Cached of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xal_read_matching_source(Fpath, Fhash) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    case xal_read_input(Fpath) of
                                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                        _ ->
                                            ""
                                    end
                            end
                    end,
                    Meta = xal_macho_file_meta(Src),
                    xal_macho_write_meta_cache(Mpath, Mkey, Meta),
                    xal_macho_load_metas_loop(
                        al_wrap((Idx + 1)),
                        N,
                        Fvec,
                        SrcMap,
                        CompKey,
                        CacheDir,
                        al_cons(Meta, MetasAcc),
                        xal_macho_reg_mods(al_car(Meta), Idx, ModOwner),
                        Hits,
                        al_wrap((Misses + 1))
                    )
            end
    end.

%% Record every module name in `mnames` as provided by manifest index `idx` inside `mod-owner`.
% local
% -spec xal_macho_reg_mods(xal_strlist(), integer(), #{string() => integer()}) -> #{string() => integer()}.
xal_macho_reg_mods(Mnames, Idx, ModOwner) ->
    case (Mnames =:= nil orelse Mnames =:= []) of
        true -> ModOwner;
        false -> xal_macho_reg_mods(al_cdr(Mnames), Idx, al_put(ModOwner, al_car(Mnames), Idx))
    end.

%% Resolve import names of index `idx` to manifest dependency indices (order-independent across the whole manifest).
% local
% -spec xal_macho_imp_idxs(xal_strlist(), integer(), #{string() => integer()}, list(integer())) -> list(integer()).
xal_macho_imp_idxs(Imps, SelfIdx, ModOwner, Acc) ->
    case (Imps =:= nil orelse Imps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Owner = maps:get(al_car(Imps), ModOwner, nil),
            case ((not (Owner =:= nil orelse Owner =:= [])) andalso (not (Owner =:= SelfIdx))) of
                true -> xal_macho_imp_idxs(al_cdr(Imps), SelfIdx, ModOwner, al_cons(Owner, Acc));
                false -> xal_macho_imp_idxs(al_cdr(Imps), SelfIdx, ModOwner, Acc)
            end
    end.

%% Iterative DFS post-order topological sort over all manifest indices so dependencies always precede importers.
% local
% -spec xal_macho_topo_dfs(list(any()), list(), #{string() => integer()}, #{integer() => boolean()}, #{integer() => boolean()}, list(integer())) -> {#{integer() => boolean()}, list(integer())}.
xal_macho_topo_dfs(Stack, Metas, ModOwner, Visiting, Visited, OrderRev) ->
    case (Stack =:= nil orelse Stack =:= []) of
        true -> al_cons(Visited, OrderRev);
        false ->
            Fr = al_car(Stack),
            Rem = al_cdr(Stack),
            Tag = al_car(Fr),
            Idx = al_cdr(Fr),
            case (Tag =:= done) of
                true -> xal_macho_topo_dfs(
                    Rem,
                    Metas,
                    ModOwner,
                    maps:remove(Idx, Visiting),
                    al_put(Visited, Idx, true),
                    al_cons(Idx, OrderRev)
                );
                false -> case (maps:is_key(Idx, Visited) orelse maps:is_key(Idx, Visiting)) of
                    true -> xal_macho_topo_dfs(Rem, Metas, ModOwner, Visiting, Visited, OrderRev);
                    false -> Deps = xal_macho_imp_idxs(al_cdr(al_at(Metas, Idx)), Idx, ModOwner, nil),
                    St1 = al_cons(al_cons(done, Idx), Rem),
                    St2 = xal_macho_push_visit(Deps, St1),
                    xal_macho_topo_dfs(St2, Metas, ModOwner, al_put(Visiting, Idx, true), Visited, OrderRev)
                end
            end
    end.

%% Push `(cons 'visit idx)` frames onto the DFS stack in reverse so dependencies visit in source order.
% local
% -spec xal_macho_push_visit(list(integer()), list(any())) -> list(any()).
xal_macho_push_visit(Idxs, Stack) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> Stack;
        false -> xal_macho_push_visit(al_cdr(Idxs), al_cons(al_cons(visit, al_car(Idxs)), Stack))
    end.

%% Compute a complete topological ordering of manifest indices `0..n-1`.
% local
% -spec xal_macho_topo_all(integer(), integer(), list(), #{string() => integer()}, #{integer() => boolean()}, list(integer())) -> list(integer()).
xal_macho_topo_all(I, N, Metas, ModOwner, Visited, OrderRev) ->
    case (I >= N) of
        true -> lists:reverse(OrderRev);
        false -> case maps:is_key(I, Visited) of
            true -> xal_macho_topo_all(al_wrap((I + 1)), N, Metas, ModOwner, Visited, OrderRev);
            false -> Res = xal_macho_topo_dfs([al_cons(visit, I)], Metas, ModOwner, #{}, Visited, OrderRev),
            xal_macho_topo_all(al_wrap((I + 1)), N, Metas, ModOwner, al_car(Res), al_cdr(Res))
        end
    end.

%% Map a list of manifest indices `idxs` to their source paths or hashes from `fstats` vector `fvec`.
% local
% -spec xal_macho_idx_field(list(integer()), list(), integer(), xal_strlist()) -> xal_strlist().
xal_macho_idx_field(Idxs, Fvec, Slot, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_macho_idx_field(al_cdr(Idxs), Fvec, Slot, al_cons(al_at(al_at(Fvec, al_car(Idxs)), Slot), Acc))
    end.

%% Push repeated `flag val` pairs onto `acc` in original list order.
% local
% -spec xal_dbg_push_kv_loop(string(), xal_strlist(), xal_strlist()) -> xal_strlist().
xal_dbg_push_kv_loop(Flag, Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_dbg_push_kv_loop(Flag, al_cdr(Xs), [al_car(Xs) | al_cons(Flag, Acc)])
    end.

%% Push repeated `--debug-map OLD=NEW` pairs onto `acc` preserving exact CLI order.
% local
% -spec xal_dbg_push_map_loop(list(xal_strpair()), xal_strlist()) -> xal_strlist().
xal_dbg_push_map_loop(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Ps),
            xal_dbg_push_map_loop(al_cdr(Ps), [(al_car(P) ++ "=" ++ al_cdr(P)) | al_cons("--debug-map", Acc)])
    end.

%% Build `xa-compile-air-obj-cli` `-g` flags (`--debug-comp-dir`, `--debug-src`, `--debug-map`), or nil when `-g` is off.
% -spec xal_dbg_obj_cli_flags(string(), string(), xal_strlist()) -> xal_strlist().
xal_dbg_obj_cli_flags(TcMode, Cwd, DbgSrcs) ->
    case (not al_truthy(xal_dbg_mode_p(TcMode))) of
        true -> nil;
        false ->
            Pmaps = xal_dbg_extract_maps(TcMode, 0, nil),
            SFlags = xal_dbg_push_kv_loop("--debug-src", DbgSrcs, nil),
            MFlags = xal_dbg_push_map_loop(Pmaps, nil),
            (["--debug-comp-dir", Cwd] ++ (SFlags ++ MFlags))
    end.

%% Build `xa-compile-air-obj-cli` argv for whole-program Mach-O arm64 compilation, forwarding all supported flags.
% local
% -spec xal_macho_obj_argv(string(), string(), string(), string(), string(), string(), xal_strlist()) -> xal_strlist().
xal_macho_obj_argv(CompBin, TcMode, InFlag, InVal, OutObj, Cwd, DbgSrcs) ->
    B0 = [
        CompBin,
        "--call",
        "xa-compile-air-obj-cli",
        "--",
        "--target",
        "aarch64-apple-darwin",
        "--out-obj",
        OutObj
    ],
    B1 = case al_truthy(xal_o2_mode_p(TcMode)) of
        true -> (B0 ++ ["-O2"]);
        false -> (B0 ++ ["-O1"])
    end,
    B2 = case (string_find(TcMode, "strict", 0) >= 0) of
        true -> (B1 ++ ["--strict-types"]);
        false -> case (string_find(TcMode, "notc", 0) >= 0) of
            true -> (B1 ++ ["--no-typecheck"]);
            false -> B1
        end
    end,
    B3 = case (string_find(TcMode, "verify-ir", 0) >= 0) of
        true -> (B2 ++ ["--verify-ir"]);
        false -> B2
    end,
    B4 = case (string_find(TcMode, "+fp-contract=fast", 0) >= 0) of
        true -> (B3 ++ ["--fp-contract=fast"]);
        false -> B3
    end,
    Lse = xal_a64_lse_dd_flag(TcMode),
    Dp = xal_a64_dp_dd_flag(TcMode),
    B5 = case al_truthy(Lse) of
        true -> (B4 ++ [Lse]);
        false -> B4
    end,
    B6 = case al_truthy(Dp) of
        true -> (B5 ++ [Dp]);
        false -> B5
    end,
    Dflags = xal_dbg_obj_cli_flags(TcMode, Cwd, DbgSrcs),
    B7 = case al_truthy(Dflags) of
        true -> (B6 ++ Dflags);
        false -> B6
    end,
    (B7 ++ [InFlag, InVal]).

%% Join manifest file paths with trailing newlines for temporary ordered compilation manifests.
% local
% -spec xal_macho_man_lines(xal_strlist(), xal_strlist()) -> xal_strlist().
xal_macho_man_lines(Ps, Acc) ->
    case (Ps =:= nil orelse Ps =:= []) of
        true -> lists:reverse(Acc);
        false -> xal_macho_man_lines(al_cdr(Ps), al_cons((al_car(Ps) ++ "\n"), Acc))
    end.

%% Encode a list of strings as a JSON array of quoted strings.
% local
% -spec xal_macho_json_arr(xal_strlist(), xal_strlist()) -> string().
xal_macho_json_arr(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> ("[" ++ bytes_concat(lists:reverse(Acc)) ++ "]");
        false ->
            xal_macho_json_arr(
                al_cdr(Xs),
                al_cons((case (Acc =:= nil orelse Acc =:= []) of
                    true -> "";
                    false -> ", "
                end ++ xal_json_str(al_car(Xs))), Acc)
            )
    end.

%% Derive a safe executable output path for `.darwin-link.json` that never overwrites a `.a` archive.
% local
% -spec xal_macho_exe_out_path(string()) -> string().
xal_macho_exe_out_path(OutPath) ->
    N = al_len(OutPath),
    case ((N > 2) andalso (al_sub(OutPath, al_wrap((N - 2)), N) =:= ".a")) of
        true -> al_sub(OutPath, 0, al_wrap((N - 2)));
        false -> (OutPath ++ ".out")
    end.

%% Build deterministic JSON link plan describing the cached Mach-O `.o` object, BSD archive, and Apple `clang` command.
% local
% -spec xal_macho_link_plan_json(string(), string(), integer(), integer(), boolean(), boolean()) -> string().
xal_macho_link_plan_json(OutPath, ObjPath, ParseHits, ParseMisses, ObjHit, DbgP) ->
    ExeOut = xal_macho_exe_out_path(OutPath),
    Cmd = ["clang", "-arch", "arm64", "-Wl,-dead_strip", ObjPath, "-o", ExeOut],
    bytes_concat(
        [
            "{\n",
            "  \"target\": \"aarch64-apple-darwin\",\n",
            "  \"archive\": ",
            xal_json_str(OutPath),
            ",\n",
            "  \"object\": ",
            xal_json_str(ObjPath),
            ",\n",
            "  \"exe_out\": ",
            xal_json_str(ExeOut),
            ",\n",
            "  \"link_cmd\": ",
            xal_macho_json_arr(Cmd, nil),
            ",\n",
            "  \"mod_parse_hits\": ",
            al_str(ParseHits),
            ",\n",
            "  \"mod_parse_misses\": ",
            al_str(ParseMisses),
            ",\n",
            "  \"obj_hit\": ",
            case al_truthy(ObjHit) of
                true -> "true";
                false -> "false"
            end,
            ",\n",
            "  \"debug\": ",
            case al_truthy(DbgP) of
                true -> "true";
                false -> "false"
            end,
            "\n",
            "}\n"
        ]
    ).

%% True when running natively on macOS (`uname -s` == "Darwin") so `clang -arch arm64 -Wl,-dead_strip` can link directly.
% local
% !caps: (!exec !try)
% -spec xal_host_darwin_p() -> boolean().
xal_host_darwin_p() ->
    R = al_try(fun() -> sys_exec(["/usr/bin/uname", "-s"], "") end),
    ((al_at(R, 0) =:= ok) andalso
        (al_car(al_at(R, 1)) =:= 0) andalso
        (string_find(al_car(al_cdr(al_at(R, 1))), "Darwin", 0) >= 0)).

%% Unlink every file path in `paths`, ignoring missing files.
% local
% !caps: (!fs !try)
% -spec xal_macho_unlink_list(xal_strlist()) -> any().
xal_macho_unlink_list(Paths) ->
    case (Paths =:= nil orelse Paths =:= []) of
        true -> nil;
        false ->
            al_try(fun() -> sys_unlink(al_car(Paths)) end),
            xal_macho_unlink_list(al_cdr(Paths))
    end.

%% Write scanned `src-map` snapshots (or hash-verified reads) into private `stage-dir` so live source edits cannot poison the Mach-O cache.
% local
% !caps: (!fs !try)
% -spec xal_macho_stage_srcs(list(integer()), list(), any(), string(), integer(), xal_strlist()) -> any().
xal_macho_stage_srcs(Idxs, Fvec, SrcMap, StageDir, OutI, Acc) ->
    case (Idxs =:= nil orelse Idxs =:= []) of
        true -> {values, lists:reverse(Acc), nil};
        false ->
            Midx = al_car(Idxs),
            Fs = al_at(Fvec, Midx),
            P = al_at(Fs, 1),
            Fhash = al_at(Fs, 4),
            Cached = case al_truthy(SrcMap) of
                true -> maps:get(Midx, SrcMap, nil);
                false -> nil
            end,
            Src = case Cached of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xal_read_matching_source(P, Fhash)
            end,
            case (not is_list(Src)) of
                true -> {values, lists:reverse(Acc), ("Source changed or unreadable during Mach-O staging: " ++ P)};
                false ->
                    Stem = xal_safe_stem(xal_strip_ext(xal_path_basename(P)), "mod"),
                    Sp = xal_path_join(StageDir, ("u" ++ al_str(OutI) ++ "_" ++ Stem ++ ".aln")),
                    case al_truthy(bytes_write_file(Src, Sp, 384)) of
                        true -> xal_macho_stage_srcs(al_cdr(Idxs), Fvec, SrcMap, StageDir, al_wrap((OutI + 1)), al_cons(Sp, Acc));
                        false -> {values, lists:reverse(Acc), ("Cannot write staged Mach-O source snapshot: " ++ Sp)}
                    end
            end
    end.

%% Compile or reuse the cached Mach-O arm64 `.o` object using the verified private compiler snapshot
%% and private staged copies of the scanned `src-map` bytes (eliminating mid-build TOCTOU).
% local
% !caps: (!io !fs !exec !try)
% -spec xal_macho_ensure_obj(list(integer()), list(), xal_strlist(), any(), list(), string(), string()) -> any().
xal_macho_ensure_obj(TopoIdxs, Fvec, OrderedHashes, SrcMap, Compiler, TcMode, CacheDir) ->
    CompKey = al_at(Compiler, 1),
    DbgP = xal_dbg_mode_p(TcMode),
    Cwd = case al_truthy(DbgP) of
        true -> xal_dbg_cwd();
        false -> ""
    end,
    AbsPaths = case al_truthy(DbgP) of
        true -> xal_dbg_abs_paths(Cwd, xal_macho_idx_field(TopoIdxs, Fvec, 1, nil), nil);
        false -> nil
    end,
    DbgSrcs = case al_truthy(DbgP) of
        true -> lists:reverse(AbsPaths);
        false -> nil
    end,
    Okey = case al_truthy(DbgP) of
        true -> xal_hash16_multi(["macho-obj-dbg-v1" | [CompKey | ["aarch64-apple-darwin" | [TcMode | al_cons(Cwd, (AbsPaths ++ OrderedHashes))]]]]);
        false -> xal_hash16_multi(["macho-obj-v2" | [CompKey | ["aarch64-apple-darwin" | al_cons(TcMode, OrderedHashes)]]])
    end,
    ObjPath = xal_path_join(CacheDir, ("macho_" ++ Okey ++ ".o")),
    ShaPath = xal_path_join(CacheDir, ("macho_" ++ Okey ++ ".sha256")),
    CObj = xal_read_input(ObjPath),
    CSha = xal_read_input(ShaPath),
    HitP = case is_list(CObj) of
        true ->
            case is_list(CSha) of
                true ->
                    case al_truthy(xal_macho_arm64_valid_p(CObj)) of
                        true ->
                            (xal_sha256_hex(("MACHO-OBJ-V2\n" ++ Okey ++ "\n" ++ CObj)) =:= CSha);
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end,
    case al_truthy(HitP) of
        true -> {values, ObjPath, CObj, true, nil};
        false ->
            Snap0 = al_at(Compiler, 0),
            CompBytes = al_vec_get_or(Compiler, 7, nil),
            CompBin = case (is_list(Snap0) andalso (al_len(Snap0) > 0)) of
                true -> Snap0;
                false -> case is_list(CompBytes) of
                    true -> xal_ensure_cached_compiler_snap(CacheDir, CompKey, CompBytes);
                    false -> nil
                end
            end,
            case (CompBin =:= nil orelse CompBin =:= []) of
                true -> {values, nil, nil, nil, "Cannot materialize private compiler snapshot for Mach-O build"};
                false ->
                    TmpTag = al_str(sys_time_ns()),
                    StageDir = (ObjPath ++ ".src." ++ TmpTag),
                    case (not al_truthy(sys_mkdir(StageDir))) of
                        true -> {values, nil, nil, nil, ("Cannot create private Mach-O source staging directory: " ++ StageDir)};
                        false ->
                            {values, StagedPaths, Serr} = xal_macho_stage_srcs(TopoIdxs, Fvec, SrcMap, StageDir, 0, nil),
                            case al_truthy(Serr) of
                                true ->
                                    xal_macho_unlink_list(StagedPaths),
                                    xal_rm_empty_stage(StageDir),
                                    {values, nil, nil, nil, Serr};
                                false ->
                                    TmpObj = (ObjPath ++ ".tmp." ++ TmpTag),
                                    SingleP = ((is_list(StagedPaths) andalso StagedPaths =/= []) andalso al_null(al_cdr(StagedPaths))),
                                    TmpMan = case al_truthy(SingleP) of
                                        true -> nil;
                                        false -> (ObjPath ++ ".man." ++ TmpTag)
                                    end,
                                    _Wm = case al_truthy(TmpMan) of
                                        true -> bytes_write_file(bytes_concat(xal_macho_man_lines(StagedPaths, nil)), TmpMan, 384);
                                        false -> nil
                                    end,
                                    Argv = xal_macho_obj_argv(
                                        CompBin,
                                        TcMode,
                                        case al_truthy(TmpMan) of
                                            true -> "--aln-manifest";
                                            false -> "--file"
                                        end,
                                        case TmpMan of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                al_car(StagedPaths)
                                        end,
                                        TmpObj,
                                        Cwd,
                                        DbgSrcs
                                    ),
                                    Ex = sys_exec(Argv, ""),
                                    case al_truthy(TmpMan) of
                                        true -> sys_unlink(TmpMan);
                                        false -> nil
                                    end,
                                    xal_macho_unlink_list(StagedPaths),
                                    xal_rm_empty_stage(StageDir),
                                    case (not (al_car(Ex) =:= 0)) of
                                        true ->
                                            sys_unlink(TmpObj),
                                            {values, nil, nil, nil, ("Mach-O arm64 compile failed: " ++ al_nth(2, Ex) ++ al_car(al_cdr(Ex)))};
                                        false ->
                                            Bs = xal_read_input(TmpObj),
                                            case (not al_truthy(xal_macho_arm64_valid_p(Bs))) of
                                                true ->
                                                    sys_unlink(TmpObj),
                                                    {values, nil, nil, nil, "Invalid Mach-O arm64 object emitted"};
                                                false ->
                                                    Dig = xal_sha256_hex(("MACHO-OBJ-V2\n" ++ Okey ++ "\n" ++ Bs)),
                                                    TmpSha = (ShaPath ++ ".tmp." ++ TmpTag),
                                                    ChOk = (al_car(sys_exec(["/bin/chmod", "0600", TmpObj], "")) =:= 0),
                                                    PubOk = case al_truthy(ChOk) of
                                                        true ->
                                                            case al_truthy(bytes_write_file(Dig, TmpSha, 384)) of
                                                                true ->
                                                                    case al_truthy(sys_rename(TmpObj, ObjPath)) of
                                                                        true ->
                                                                            sys_rename(TmpSha, ShaPath);
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end,
                                                    case al_truthy(PubOk) of
                                                        true -> {values, ObjPath, Bs, nil, nil};
                                                        false ->
                                                            al_try(fun() -> sys_unlink(TmpObj) end),
                                                            al_try(fun() -> sys_unlink(TmpSha) end),
                                                            {values, nil, nil, nil, ("Cannot publish cached Mach-O object: " ++ ObjPath)}
                                                    end
                                            end
                                    end
                            end
                    end
            end
    end.

%% Human-readable label for a link-plan sidecar path based on its target suffix.
% local
% -spec xal_plan_label(string()) -> string().
xal_plan_label(PlanP) ->
    case (string_find(PlanP, ".win64-link.json", 0) >= 0) of
        true -> "Win64 link plan";
        false -> case (string_find(PlanP, ".ios-link.json", 0) >= 0) of
            true -> "iOS link plan";
            false -> "Darwin link plan"
        end
    end.

%% Validate link-plan sidecar path against symlinks, directories, cache aliasing, and input aliasing.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_macho_plan_safe_err(string(), string(), any(), any(), string(), string(), xal_strlist()) -> any().
xal_macho_plan_safe_err(PlanP, CacheDir, KeyPath, StagingDir, CompilerLabel, ManifestPath, UserPaths) ->
    Lbl = xal_plan_label(PlanP),
    case al_truthy(xal_lstat_symlink_p(PlanP)) of
        true -> ("Refusing symlinked " ++ Lbl ++ " output: " ++ PlanP);
        false -> case al_truthy(begin
            St = xal_lstat_or_err(PlanP),
            case (is_list(St) andalso St =/= []) of true -> al_nth(3, St); false -> nil end
        end) of
            true -> (Lbl ++ " output is a directory: " ++ PlanP);
            false -> {values, Calias, Cerr} = xal_output_cache_alias(PlanP, CacheDir, KeyPath, nil, StagingDir),
            case al_truthy(Cerr) of
                true -> Cerr;
                false -> case al_truthy(Calias) of
                    true -> Calias;
                    false -> {values, Ialias, Ierr} = xal_output_input_alias(PlanP, [CompilerLabel | al_cons(ManifestPath, UserPaths)]),
                    case al_truthy(Ierr) of
                        true -> Ierr;
                        false -> case al_truthy(Ialias) of
                            true -> (Lbl ++ " output aliases a build input: " ++ Ialias);
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Publish archive `out-path` and sidecar `plan-p` (each by rename) from a private mode-0700 staging directory, or
%% from temp names inside the preflight-verified private output directory ('priv, zero forks, like xal-publish-elf-with-stage).
% local
% !caps: (!io !fs !exec !try)
% -spec xal_macho_publish_pair(string(), string(), string(), string(), any()) -> any().
xal_macho_publish_pair(OutPath, ArBytes, PlanP, PlanJson, StageInfo) ->
    Lbl = xal_plan_label(PlanP),
    HaveStage = case al_truthy(StageInfo) of true -> (al_at(StageInfo, 0) =:= stage); false -> nil end,
    Priv = case al_truthy(StageInfo) of true -> (al_at(StageInfo, 0) =:= priv); false -> nil end,
    StRes = case al_truthy(HaveStage) of
        true -> [al_at(StageInfo, 1)];
        false -> case al_truthy(Priv) of
            true -> [al_at(StageInfo, 1)];
            false -> {values, D, E} = xal_output_staging(OutPath),
            al_cons(D, E)
        end
    end,
    Staging = al_car(StRes),
    Serr = al_cdr(StRes),
    case al_truthy(Serr) of
        true -> Serr;
        false ->
            Odir = case al_truthy(Priv) of
                true -> Staging;
                false -> xal_path_dirname(Staging)
            end,
            Ts = al_str(sys_time_ns()),
            ArTmp = case al_truthy(Priv) of
                true -> xal_path_join(Odir, (".tmp_mar_" ++ Ts ++ "_" ++ al_sub(xal_hash16(OutPath), 0, 8)));
                false -> xal_path_join(Staging, "archive.a")
            end,
            PlTmp = case al_truthy(Priv) of
                true -> xal_path_join(Odir, (".tmp_mpl_" ++ Ts ++ "_" ++ al_sub(xal_hash16(PlanP), 0, 8)));
                false -> xal_path_join(Staging, "plan.json")
            end,
            ArDst = xal_path_join(Odir, xal_path_basename(OutPath)),
            PlDst = xal_path_join(Odir, xal_path_basename(PlanP)),
            WAr = al_try(fun() -> bytes_write_file(ArBytes, ArTmp, 420) end),
            WPl = case ((al_at(WAr, 0) =:= ok) andalso al_truthy(al_at(WAr, 1))) of
                true -> al_try(fun() -> bytes_write_file(PlanJson, PlTmp, 420) end);
                false -> al_vec([err, nil])
            end,
            Err = case (not ((al_at(WAr, 0) =:= ok) andalso al_truthy(al_at(WAr, 1)))) of
                true -> ("Cannot write archive: " ++ OutPath);
                false -> case (not ((al_at(WPl, 0) =:= ok) andalso al_truthy(al_at(WPl, 1)))) of
                    true -> ("Cannot write " ++ Lbl ++ ": " ++ PlanP);
                    false -> case (not al_truthy(sys_rename(ArTmp, ArDst))) of
                        true -> ("Cannot publish archive: " ++ OutPath);
                        false -> case (not al_truthy(sys_rename(PlTmp, PlDst))) of
                            true -> ("Cannot publish " ++ Lbl ++ ": " ++ PlanP);
                            false -> nil
                        end
                    end
                end
            end,
            case al_truthy(Err) of
                true ->
                    al_try(fun() -> sys_unlink(ArTmp) end),
                    al_try(fun() -> sys_unlink(PlTmp) end);
                false -> nil
            end,
            case (al_truthy(HaveStage) orelse al_truthy(Priv)) of
                true -> nil;
                false -> xal_rm_empty_stage(Staging)
            end,
            Err
    end.

%% True when `p` is an absolute path to a regular executable file accessible via `sys-stat`.
% local
% !caps: (!fs-ro !try)
% -spec xal_darwin_exec_file_p(string()) -> boolean().
xal_darwin_exec_file_p(P) ->
    case is_list(P) of
        true ->
            case (al_len(P) > 0) of
                true ->
                    case (al_at(P, 0) =:= 47) of
                        true ->
                            begin
                                St = xal_stat_quiet(P),
                                ((is_list(St) andalso St =/= []) andalso
                                    ((al_nth(2, St) band 61440) =:= 32768) andalso
                                    (not ((al_nth(2, St) band 73) =:= 0)))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Locate `dsymutil` via absolute executable `$DSYMUTIL`, `/usr/bin/dsymutil`, `/opt/llvm/bin/dsymutil`, or `PATH`, returning `""` if absent.
% local
% !caps: (!fs-ro !exec !try)
% -spec xal_darwin_find_dsymutil() -> string().
xal_darwin_find_dsymutil() ->
    Ev = xal_getenv("DSYMUTIL"),
    case (is_list(Ev) andalso al_truthy(xal_darwin_exec_file_p(Ev))) of
        true -> Ev;
        false -> case al_truthy(xal_darwin_exec_file_p("/usr/bin/dsymutil")) of
            true -> "/usr/bin/dsymutil";
            false -> case al_truthy(xal_darwin_exec_file_p("/opt/llvm/bin/dsymutil")) of
                true -> "/opt/llvm/bin/dsymutil";
                false -> R = sys_exec(["/bin/sh", "-c", "command -v dsymutil 2>/dev/null || true"], ""),
                O0 = case (al_car(R) =:= 0) of
                    true -> al_car(al_cdr(R));
                    false -> ""
                end,
                N = al_len(O0),
                O = case ((N > 1) andalso (al_at(O0, al_wrap((N - 1))) =:= 10)) of
                    true -> al_sub(O0, 0, al_wrap((N - 1)));
                    false -> O0
                end,
                case al_truthy(xal_darwin_exec_file_p(O)) of
                    true -> O;
                    false -> ""
                end
            end
        end
    end.

%% Run `dsymutil` inside the private staging dir, verify success, then publish `<out>` and `<out>.dSYM` safely.
% local
% !caps: (!fs !exec !try)
% -spec xal_darwin_finish_dsym(string(), string(), string(), string(), string()) -> any().
xal_darwin_finish_dsym(Dsymutil, StagedExe, StagedDsym, StagedObj, OutDst) ->
    DsymDst = (OutDst ++ ".dSYM"),
    Dx = sys_exec([Dsymutil, "-o", StagedDsym, StagedExe], ""),
    al_try(fun() -> sys_unlink(StagedObj) end),
    case (not (al_car(Dx) =:= 0)) of
        true -> ("dsymutil failed: " ++ al_nth(2, Dx) ++ al_car(al_cdr(Dx)));
        false -> case al_null(xal_stat_quiet(StagedDsym)) of
            true -> ("dsymutil did not produce expected bundle: " ++ DsymDst);
            false -> case al_truthy(xal_lstat_symlink_p(OutDst)) of
                true -> ("Refusing symlinked Darwin output: " ++ OutDst);
                false -> case al_truthy(begin
                    Ost = xal_lstat_or_err(OutDst),
                    case (is_list(Ost) andalso Ost =/= []) of true -> al_nth(3, Ost); false -> nil end
                end) of
                    true -> ("Darwin output is a directory: " ++ OutDst);
                    false -> case al_truthy(xal_lstat_symlink_p(DsymDst)) of
                        true -> ("Refusing symlinked dSYM output: " ++ DsymDst);
                        false -> case al_pairp(xal_lstat_or_err(DsymDst)) of
                            true -> xal_rm_temp_dir(DsymDst);
                            false -> nil
                        end,
                        case (not al_truthy(sys_rename(StagedDsym, DsymDst))) of
                            true -> ("Cannot publish dSYM bundle: " ++ DsymDst);
                            false -> case (not al_truthy(sys_rename(StagedExe, OutDst))) of
                                true -> xal_rm_temp_dir(DsymDst),
                                ("Cannot publish Darwin executable: " ++ OutDst);
                                false -> nil
                            end
                        end
                    end
                end
            end
        end
    end.

%% Link a cached `-g` Mach-O arm64 `.o` on macOS inside a private `mkdtemp` staging dir and publish `<out>` + `<out>.dSYM`.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_darwin_link_dbg(string(), string(), any()) -> any().
xal_darwin_link_dbg(OutPath, ObjBytes, StageInfo) ->
    DsymOut = (OutPath ++ ".dSYM"),
    Base = xal_path_basename(OutPath),
    Dsymutil = xal_darwin_find_dsymutil(),
    case ((Base =:= "") orelse (Base =:= ".") orelse (Base =:= "..")) of
        true -> ("Invalid Darwin output path: " ++ OutPath);
        false -> case al_truthy(xal_lstat_symlink_p(OutPath)) of
            true -> ("Refusing symlinked Darwin output: " ++ OutPath);
            false -> case al_truthy(xal_lstat_symlink_p(DsymOut)) of
                true -> ("Refusing symlinked dSYM output: " ++ DsymOut);
                false -> case (Dsymutil =:= "") of
                    true -> "-g direct Darwin linking requires 'dsymutil' to generate <out>.dSYM (install Xcode Command Line Tools or set DSYMUTIL=/abs/path/dsymutil)";
                    false -> HaveStage = case al_truthy(StageInfo) of true -> (al_at(StageInfo, 0) =:= stage); false -> nil end,
                    StRes = case al_truthy(HaveStage) of
                        true -> [al_at(StageInfo, 1)];
                        false ->
                            {values, D, E} = xal_output_staging(OutPath),
                            al_cons(D, E)
                    end,
                    Staging = al_car(StRes),
                    Serr = al_cdr(StRes),
                    case al_truthy(Serr) of
                        true -> Serr;
                        false ->
                            Odir = xal_path_dirname(Staging),
                            Ts = al_str(sys_time_ns()),
                            StagedObj = xal_path_join(Staging, (".tmp_mobj_" ++ Ts ++ ".o")),
                            StagedExe = xal_path_join(Staging, Base),
                            StagedDsym = xal_path_join(Staging, (Base ++ ".dSYM")),
                            OutDst = xal_path_join(Odir, Base),
                            WObj = al_try(fun() -> bytes_write_file(ObjBytes, StagedObj, 384) end),
                            Err = case (not ((al_at(WObj, 0) =:= ok) andalso al_truthy(al_at(WObj, 1)))) of
                                true -> ("Cannot stage Mach-O -g object for Darwin link: " ++ StagedObj);
                                false ->
                                    Lx = sys_exec(["clang", "-arch", "arm64", "-Wl,-dead_strip", StagedObj, "-o", StagedExe], ""),
                                    case (not (al_car(Lx) =:= 0)) of
                                        true -> ("clang arm64 link failed: " ++ al_nth(2, Lx) ++ al_car(al_cdr(Lx)));
                                        false -> xal_darwin_finish_dsym(Dsymutil, StagedExe, StagedDsym, StagedObj, OutDst)
                                    end
                            end,
                            case al_truthy(Err) of
                                true -> xal_rm_temp_dir(Staging);
                                false -> case al_truthy(HaveStage) of
                                    true -> nil;
                                    false -> xal_rm_empty_stage(Staging)
                                end
                            end,
                            Err
                    end
                end
            end
        end
    end.

%% Link a cached non-debug Mach-O arm64 `.o` on macOS into a private staging dir and atomically rename to `out-path`.
% local
% !caps: (!io !fs !exec !try)
% -spec xal_darwin_link_plain(string(), string(), any()) -> any().
xal_darwin_link_plain(OutPath, ObjPath, StageInfo) ->
    Base = xal_path_basename(OutPath),
    case ((Base =:= "") orelse (Base =:= ".") orelse (Base =:= "..")) of
        true -> ("Invalid Darwin output path: " ++ OutPath);
        false -> case al_truthy(xal_lstat_symlink_p(OutPath)) of
            true -> ("Refusing symlinked Darwin output: " ++ OutPath);
            false -> HaveStage = case al_truthy(StageInfo) of true -> (al_at(StageInfo, 0) =:= stage); false -> nil end,
            StRes = case al_truthy(HaveStage) of
                true -> [al_at(StageInfo, 1)];
                false ->
                    {values, D, E} = xal_output_staging(OutPath),
                    al_cons(D, E)
            end,
            Staging = al_car(StRes),
            Serr = al_cdr(StRes),
            case al_truthy(Serr) of
                true -> Serr;
                false ->
                    Odir = xal_path_dirname(Staging),
                    StagedExe = xal_path_join(Staging, Base),
                    OutDst = xal_path_join(Odir, Base),
                    Lx = sys_exec(["clang", "-arch", "arm64", "-Wl,-dead_strip", ObjPath, "-o", StagedExe], ""),
                    Err = case (not (al_car(Lx) =:= 0)) of
                        true -> ("clang arm64 link failed: " ++ al_nth(2, Lx));
                        false -> case al_truthy(xal_lstat_symlink_p(OutDst)) of
                            true -> ("Refusing symlinked Darwin output: " ++ OutDst);
                            false -> case (not al_truthy(sys_rename(StagedExe, OutDst))) of
                                true -> ("Cannot publish Darwin executable: " ++ OutDst);
                                false -> nil
                            end
                        end
                    end,
                    case al_truthy(Err) of
                        true -> xal_rm_temp_dir(Staging);
                        false -> case al_truthy(HaveStage) of
                            true -> nil;
                            false -> xal_rm_empty_stage(Staging)
                        end
                    end,
                    Err
            end
        end
    end.

%% Incremental Mach-O frontend + object cache builder for `--target aarch64-apple-darwin`.
%% Caches per-module metadata/parse results + whole-program Mach-O `.o` object, and emits a valid
%% Apple/BSD `__.SYMDEF SORTED` `.a` archive + `.darwin-link.json` (or links directly on macOS).
% !caps: (!io !fs !exec !actors !try)
% -spec xal_build_macho_manifest(string(), string(), list(), string(), xal_intpair(), integer()) -> any().
xal_build_macho_manifest(ManifestPath, OutPath, Compiler, CacheDir, WbPair, TTot0) ->
    Nw = case (al_car(WbPair) =< 0) of
        true -> xal_default_workers();
        false -> al_car(WbPair)
    end,
    CompKey = al_at(Compiler, 1),
    CompilerLabel = al_at(Compiler, 2),
    KeyPath = al_vec_get_or(Compiler, 5, nil),
    StagingDir = al_vec_get_or(Compiler, 6, nil),
    StageInfo = al_vec_get_or(Compiler, 8, nil),
    PreUpaths = al_vec_get_or(Compiler, 9, nil),
    TcMode = al_vec_get_or(Compiler, 10, ""),
    DbgP = xal_dbg_mode_p(TcMode),
    AcrM = xal_acr_mode_of(TcMode),
    TScan0 = sys_time_ns(),
    case (not (AcrM =:= "")) of
        true ->
            xal_fail_staged(
                StageInfo,
                "--acr / --acr-coop is not supported on --target aarch64-apple-darwin in alien-link"
            );
        false ->
            {values, UserPaths, Merr} = case al_truthy(PreUpaths) of
                true -> {values, PreUpaths, nil};
                false -> xal_read_manifest(ManifestPath)
            end,
            case al_truthy(Merr) of
                true -> xal_fail_staged(StageInfo, Merr);
                false ->
                    IsArOut = ((al_len(OutPath) >= 2) andalso
                        (al_sub(OutPath, al_wrap((al_len(OutPath) - 2)), al_len(OutPath)) =:= ".a")),
                    UseDarwinLd = case al_truthy(xal_host_darwin_p()) of true -> (not al_truthy(IsArOut)); false -> nil end,
                    PlanP = (OutPath ++ ".darwin-link.json"),
                    PlanErr = case al_truthy(UseDarwinLd) of
                        true -> nil;
                        false ->
                            xal_macho_plan_safe_err(
                                PlanP,
                                CacheDir,
                                KeyPath,
                                StagingDir,
                                CompilerLabel,
                                ManifestPath,
                                UserPaths
                            )
                    end,
                    case al_truthy(PlanErr) of
                        true -> xal_fail_staged(StageInfo, PlanErr);
                        false ->
                            {values, Fstats, SrcMap, Ferr} = xal_hash_all_sources_with_srcs(UserPaths, Nw),
                            case al_truthy(Ferr) of
                                true -> xal_fail_staged(StageInfo, Ferr);
                                false ->
                                    Fvec = al_apply(vec, Fstats),
                                    NUser = al_len(Fvec),
                                    {values, Metas, ModOwner, ParseHits, ParseMisses} = xal_macho_load_metas_loop(0, NUser, Fvec, SrcMap, CompKey, CacheDir, nil, #{}, 0, 0),
                                    ScanNs = al_wrap((sys_time_ns() - TScan0)),
                                    TComp0 = sys_time_ns(),
                                    TopoIdxs = xal_macho_topo_all(0, NUser, Metas, ModOwner, #{}, nil),
                                    OrdHashes = xal_macho_idx_field(TopoIdxs, Fvec, 4, nil),
                                    {values, ObjPath, ObjBytes, ObjHit, Oerr} = xal_macho_ensure_obj(TopoIdxs, Fvec, OrdHashes, SrcMap, Compiler, TcMode, CacheDir),
                                    case al_truthy(Oerr) of
                                        true -> xal_fail_staged(StageInfo, Oerr);
                                        false ->
                                            CompNs = al_wrap((sys_time_ns() - TComp0)),
                                            TLnk0 = sys_time_ns(),
                                            LinkErr = case (al_truthy(UseDarwinLd) andalso al_truthy(DbgP)) of
                                                true -> xal_darwin_link_dbg(OutPath, ObjBytes, StageInfo);
                                                false -> case al_truthy(UseDarwinLd) of
                                                    true -> xal_darwin_link_plain(OutPath, ObjPath, StageInfo);
                                                    false -> ArBytes = xal_bsd_ar_pack("app.o", ObjBytes),
                                                    PlanJson = xal_macho_link_plan_json(OutPath, ObjPath, ParseHits, ParseMisses, ObjHit, DbgP),
                                                    xal_macho_publish_pair(OutPath, ArBytes, PlanP, PlanJson, StageInfo)
                                                end
                                            end,
                                            case al_truthy(LinkErr) of
                                                true -> xal_fail_staged(StageInfo, LinkErr);
                                                false ->
                                                    LnkNs = al_wrap((sys_time_ns() - TLnk0)),
                                                    TotNs = al_wrap((sys_time_ns() - TTot0)),
                                                    OutBs = case xal_read_input(OutPath) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            ""
                                                    end,
                                                    OutSz = al_len(OutBs),
                                                    xal_cleanup_stage_info(StageInfo),
                                                    {values, al_vec([
    OutPath,
    ManifestPath,
    CompilerLabel,
    CacheDir,
    NUser,
    NUser,
    nil,
    ParseHits,
    ParseMisses,
    ParseHits,
    ParseMisses,
    ObjHit,
    nil,
    al_wrap(al_div(al_wrap((ScanNs + 50000)), 100000)),
    al_wrap(al_div(al_wrap((CompNs + 50000)), 100000)),
    0,
    al_wrap(al_div(al_wrap((LnkNs + 50000)), 100000)),
    al_wrap(al_div(al_wrap((TotNs + 50000)), 100000)),
    OutSz,
    al_len(ObjBytes),
    0,
    0,
    0,
    0,
    0,
    "aarch64-apple-darwin",
    case al_truthy(UseDarwinLd) of
        true -> "";
        false -> PlanP
    end
]), nil}
                                            end
                                    end
                            end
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    case K >= 0 andalso K < Len of
        true -> lists:nth(K + 1, L);
        false -> D
    end;
al_vec_get_or(_, _, _) -> erlang:error(badarg).

al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);
al_try_parse_lisp(_) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

