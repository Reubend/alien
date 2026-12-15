% [Alien pure view (erlang) | 26 fns, 0 structs | 3 effectful]
-module(alien_mod).
-export([xav_elf_image_layout/1, xav_elf_bind_bytes/2, xav_elf_jmap/3, xav_elf_encode/5, xav_elf_bind_form/4, xav_elf_bind_files/4]).

%% Read a small unsigned ELF field after its enclosing header has been bounds checked.
% local
% -spec xav_elf_le(string(), integer(), integer(), integer(), integer()) -> integer().
xav_elf_le(S, Off, N, I, Acc) ->
    case (I =:= N) of
        true -> Acc;
        false ->
            xav_elf_le(
                S,
                Off,
                N,
                al_wrap((I + 1)),
                (Acc bor al_wrap((al_at(S, al_wrap((Off + I))) bsl (al_wrap((8 * I)) band 63))))
            )
    end.

%% Read an ELF64 address or size restricted to 32 bits, without truncating hostile high words.
% local
% -spec xav_elf_small64(string(), integer()) -> integer().
xav_elf_small64(S, Off) ->
    case (xav_elf_le(S, al_wrap((Off + 4)), 4, 0, 0) =:= 0) of
        true -> xav_elf_le(S, Off, 4, 0, 0);
        false -> -1
    end.

%% Check a canonical PT_LOAD at program header `ph` whose file part `filesz` is bounded by the actual file length and
%% whose memory image `memsz` (BSS included) is at least as large.
% local
% -spec xav_elf_load2_p(string(), integer(), integer(), integer(), integer(), integer()) -> boolean().
xav_elf_load2_p(S, Ph, Flags, Off, Filesz, Memsz) ->
    Addr = al_wrap((4194304 + Off)),
    ((Off >= 0) andalso
        (Filesz >= 0) andalso
        (Memsz >= Filesz) andalso
        (Off =< al_len(S)) andalso
        (Filesz =< al_wrap((al_len(S) - Off))) andalso
        (xav_elf_le(S, Ph, 4, 0, 0) =:= 1) andalso
        (xav_elf_le(S, al_wrap((Ph + 4)), 4, 0, 0) =:= Flags) andalso
        (xav_elf_small64(S, al_wrap((Ph + 8))) =:= Off) andalso
        (xav_elf_small64(S, al_wrap((Ph + 16))) =:= Addr) andalso
        (xav_elf_small64(S, al_wrap((Ph + 24))) =:= Addr) andalso
        (xav_elf_small64(S, al_wrap((Ph + 32))) =:= Filesz) andalso
        (xav_elf_small64(S, al_wrap((Ph + 40))) =:= Memsz) andalso
        (xav_elf_small64(S, al_wrap((Ph + 48))) =:= 4096)).

%% Check a canonical fully file-backed PT_LOAD. Its end is bounded by the actual file length.
% local
% -spec xav_elf_load_p(string(), integer(), integer(), integer(), integer()) -> boolean().
xav_elf_load_p(S, Ph, Flags, Off, Size) ->
    xav_elf_load2_p(S, Ph, Flags, Off, Size, Size).

%% True for the ELF identity of the packed and linked x86-64 writers (magic, class, data, version, ET_EXEC, x86-64,
%% `e_phoff = 64`, header sizes, two program headers, no section headers); `e_entry` is checked by the callers.
% local
% -spec xav_elf_ident_p(string()) -> boolean().
xav_elf_ident_p(S) ->
    ((xav_elf_le(S, 0, 4, 0, 0) =:= 1179403647) andalso
        (xav_elf_le(S, 4, 4, 0, 0) =:= 65794) andalso
        (xav_elf_le(S, 16, 4, 0, 0) =:= 4063234) andalso
        (xav_elf_le(S, 20, 4, 0, 0) =:= 1) andalso
        (xav_elf_small64(S, 32) =:= 64) andalso
        (xav_elf_small64(S, 40) =:= 0) andalso
        (xav_elf_le(S, 48, 4, 0, 0) =:= 0) andalso
        (xav_elf_le(S, 52, 2, 0, 0) =:= 64) andalso
        (xav_elf_le(S, 54, 2, 0, 0) =:= 56) andalso
        (xav_elf_le(S, 56, 2, 0, 0) =:= 2) andalso
        (xav_elf_le(S, 58, 4, 0, 0) =:= 0) andalso
        (xav_elf_le(S, 62, 2, 0, 0) =:= 0)).

%% Layout `#(text-end data-off data-filesz data-memsz entry)` of a production-linked x86-64 executable (Section 8.2 of
%% the W13 design: RX load from offset 0, RW load at the next page with BSS, `e_entry` inside the code interval and
%% zero padding between the loads), or a zero tuple for any other layout. Used by the W13-D `--image` binding.
% -spec xav_elf_image_layout(string()) -> list().
xav_elf_image_layout(S) ->
    case (not ((al_len(S) >= 192) andalso (al_len(S) =< 16777216) andalso al_truthy(xav_elf_ident_p(S)))) of
        true -> al_vec([0, 0, 0, 0, 0]);
        false ->
            TextEnd = xav_elf_small64(S, 96),
            DataOff = (al_wrap((TextEnd + 4095)) band -4096),
            DataFilesz = al_wrap((al_len(S) - DataOff)),
            DataMemsz = xav_elf_small64(S, 160),
            Entry = xav_elf_small64(S, 24),
            case ((TextEnd > 192) andalso
                (DataFilesz >= 0) andalso
                (Entry >= al_wrap((4194304 + 192))) andalso
                (Entry < al_wrap((4194304 + TextEnd))) andalso
                al_truthy(xav_elf_load2_p(S, 64, 5, 0, TextEnd, TextEnd)) andalso
                al_truthy(xav_elf_load2_p(S, 120, 6, DataOff, DataFilesz, DataMemsz)) andalso
                al_truthy(xav_elf_zero_p(S, 8, 16)) andalso
                al_truthy(xav_elf_zero_p(S, 176, 192)) andalso
                al_truthy(xav_elf_zero_p(S, TextEnd, DataOff))) of
                true -> al_vec([TextEnd, DataOff, DataFilesz, DataMemsz, Entry]);
                false -> al_vec([0, 0, 0, 0, 0])
            end
    end.

%% True when bytes `[i, end)` of `s` are all zero (the writer's padding between the two loads).
% local
% -spec xav_elf_zero_p(string(), integer(), integer()) -> boolean().
xav_elf_zero_p(S, I, End) ->
    case (I >= End) of
        true -> true;
        false -> case (al_at(S, I) =:= 0) of
            true -> xav_elf_zero_p(S, al_wrap((I + 1)), End);
            false -> nil
        end
    end.

%% Find text end and table-data start by parsing PT_LOAD. A zero pair denotes an unsupported layout.
% local
% -spec xav_elf_packed_layout(string()) -> {integer(), integer()}.
xav_elf_packed_layout(S) ->
    case ((al_len(S) >= 4096) andalso
        (al_len(S) =< 16777216) andalso
        (xav_elf_le(S, 0, 4, 0, 0) =:= 1179403647) andalso
        (xav_elf_le(S, 4, 4, 0, 0) =:= 65794) andalso
        (xav_elf_le(S, 16, 4, 0, 0) =:= 4063234) andalso
        (xav_elf_le(S, 20, 4, 0, 0) =:= 1) andalso
        (xav_elf_small64(S, 24) =:= 4194496) andalso
        (xav_elf_small64(S, 32) =:= 64) andalso
        (xav_elf_small64(S, 40) =:= 0) andalso
        (xav_elf_le(S, 48, 4, 0, 0) =:= 0) andalso
        (xav_elf_le(S, 52, 2, 0, 0) =:= 64) andalso
        (xav_elf_le(S, 54, 2, 0, 0) =:= 56) andalso
        (xav_elf_le(S, 56, 2, 0, 0) =:= 2) andalso
        (xav_elf_le(S, 58, 4, 0, 0) =:= 0) andalso
        (xav_elf_le(S, 62, 2, 0, 0) =:= 0)) of
        true ->
            TextEnd = xav_elf_small64(S, 96),
            DataOff = (al_wrap((TextEnd + 4095)) band -4096),
            DataSize = al_wrap((al_len(S) - DataOff)),
            case ((TextEnd > 192) andalso
                (DataSize >= 0) andalso
                ((DataSize band 7) =:= 0) andalso
                al_truthy(xav_elf_load_p(S, 64, 5, 0, TextEnd)) andalso
                al_truthy(xav_elf_load_p(S, 120, 6, DataOff, DataSize))) of
                true -> al_cons(TextEnd, DataOff);
                false -> al_cons(0, 0)
            end;
        false -> al_cons(0, 0)
    end.

%% Compare the exact mapped code and ordered table bytes, then reject changes in headers or padding too.
% -spec xav_elf_bind_bytes(string(), string()) -> string().
xav_elf_bind_bytes(Elf, Expected) ->
    Layout = xav_elf_packed_layout(Elf),
    Want = xav_elf_packed_layout(Expected),
    case (al_car(Layout) =:= 0) of
        true -> "unsupported ELF layout (expected closed packed x86-64 ELF)";
        false -> case (not (Layout =:= Want)) of
            true -> "ELF load ranges do not match re-encoded MIR";
            false -> case (not (al_sub(Elf, 192, al_car(Layout)) =:= al_sub(Expected, 192, al_car(Want)))) of
                true -> "ELF text differs from re-encoded MIR";
                false -> case (not (al_sub(Elf, al_cdr(Layout), al_len(Elf)) =:= al_sub(Expected, al_cdr(Want), al_len(Expected)))) of
                    true -> "ELF jump-table data differs from the MIR manifest";
                    false -> case (not (Elf =:= Expected)) of
                        true -> "ELF headers or padding differ from the canonical encoding";
                        false -> ""
                    end
                end
            end
        end
    end.

%% Restrict strings crossing the encoder subprocess boundary to printable ASCII (then escape quotes and backslashes).
% local
% -spec xav_elf_printable_p(string(), integer()) -> boolean().
xav_elf_printable_p(S, I) ->
    case (I =:= al_len(S)) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (C >= 32) of
                true ->
                    case (C =< 126) of true -> xav_elf_printable_p(S, al_wrap((I + 1))); false -> nil end;
                false -> nil
            end
    end.

%% Check operands before serializing verified instructions back into the native reader.
% local
% -spec xav_elf_operands_p(list()) -> boolean().
xav_elf_operands_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> true;
        false ->
            case (al_truthy(integerp(al_car(Xs))) orelse
                (is_list(al_car(Xs)) andalso al_truthy(xav_elf_printable_p(al_car(Xs), 0)))) of
                true ->
                    xav_elf_operands_p(al_cdr(Xs));
                false -> nil
            end
    end.

%% Collect code in reverse order. The synthetic entry alias must never shadow a verified code label.
% local
% -spec xav_elf_text_rev(list(), list()) -> any().
xav_elf_text_rev(Insts, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            Op = al_car(Ins),
            case (((Op =:= 0) andalso (xav_i1(Ins) =:= "_start")) orelse
                ((Op >= 46) andalso (Op =< 50)) orelse
                (not al_truthy(xav_elf_operands_p(al_cdr(Ins))))) of
                true -> nil;
                false -> xav_elf_text_rev(al_cdr(Insts), al_cons(Ins, Acc))
            end
    end.

%% Emit absolute 64-bit relocations in manifest order, including duplicated targets if present.
% local
% -spec xav_elf_slots_rev(list(), list()) -> list().
xav_elf_slots_rev(Slots, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Acc;
        false -> xav_elf_slots_rev(al_cdr(Slots), al_cons([47, al_car(Slots)], Acc))
    end.

%% Emit only the validated table manifests, never take raw data instructions from the dump.
% local
% -spec xav_elf_tables_rev(list(), list()) -> list().
xav_elf_tables_rev(Tables, Acc) ->
    case (Tables =:= nil orelse Tables =:= []) of
        true -> Acc;
        false ->
            Jt = al_car(Tables),
            xav_elf_tables_rev(al_cdr(Tables), xav_elf_slots_rev(al_cdr(Jt), al_cons([0, al_car(Jt)], Acc)))
    end.

%% Reject table names or targets that cannot round trip through the encoder's reader.
% local
% -spec xav_elf_table_names_p(list()) -> boolean().
xav_elf_table_names_p(Tables) ->
    case (Tables =:= nil orelse Tables =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case al_truthy(xav_elf_operands_p(al_car(Tables))) of
                true ->
                    xav_elf_table_names_p(al_cdr(Tables));
                false -> nil
            end
    end.

%% Push a block's successors onto the reachability worklist, newest first.
% local
% -spec xav_elf_push_blks(list(), list()) -> list().
xav_elf_push_blks(Xs, Wl) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Wl;
        false -> xav_elf_push_blks(al_cdr(Xs), al_cons(al_car(Xs), Wl))
    end.

%% Mark the blocks the entry reaches through the MIR verifier's own CFG (`cx` is
%% `(vec imap bmap nb l2b llist fn-name has-jtbl jtbl-map)`), so verified jump-table arms count as reached.
% local
% -spec xav_elf_reach(list(), list(any()), xai_int_set()) -> xai_int_set().
xav_elf_reach(Wl, Cx, Seen) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> Seen;
        false ->
            B = al_car(Wl),
            case ((B < 0) orelse (B >= al_at(Cx, 2)) orelse maps:is_key(B, Seen)) of
                true -> xav_elf_reach(al_cdr(Wl), Cx, Seen);
                false ->
                    {values, Succs, _J, _E, _D} = xav_amir_block_succs(
                        B,
                        al_at(Cx, 2),
                        al_at(Cx, 1),
                        al_at(Cx, 0),
                        al_at(Cx, 4),
                        al_at(Cx, 3),
                        al_at(Cx, 5),
                        al_at(Cx, 6),
                        al_at(Cx, 7)
                    ),
                    xav_elf_reach(xav_elf_push_blks(Succs, al_cdr(Wl)), Cx, al_put(Seen, B, true))
            end
    end.

%% Index of the first instruction of block `[s, e)` that emits bytes; a bare label emits none.
% local
% -spec xav_elf_blk_code(xai_inst_vec(), integer(), integer()) -> integer().
xav_elf_blk_code(Imap, S, E) ->
    case (S >= E) of
        true -> -1;
        false -> case (al_car(al_at(Imap, S)) =:= 0) of
            true -> xav_elf_blk_code(Imap, al_wrap((S + 1)), E);
            false -> S
        end
    end.

%% Report the first unreached block that emits bytes. The dataflow pass visits reachable blocks only, so such
%% bytes (an unguarded indirect jump, an absolute store, a thread-context write) would enter the bound image
%% with no check beyond opcode and label bounds.
% local
% -spec xav_elf_dead_err(integer(), integer(), xai_blk_vec(), xai_inst_vec(), xai_int_set(), string()) -> string().
xav_elf_dead_err(B, Nb, Bmap, Imap, Seen, Fname) ->
    case (B >= Nb) of
        true -> "";
        false -> case maps:is_key(B, Seen) of
            true -> xav_elf_dead_err(al_wrap((B + 1)), Nb, Bmap, Imap, Seen, Fname);
            false -> I = xav_elf_blk_code(Imap, al_car(al_at(Bmap, B)), al_cdr(al_at(Bmap, B))),
            case (I < 0) of
                true -> xav_elf_dead_err(al_wrap((B + 1)), Nb, Bmap, Imap, Seen, Fname);
                false -> (Fname ++ "@" ++ al_str(I) ++ ": unreachable instruction in the closed packed profile" ++ " (no dataflow check verifies its bytes)")
            end
        end
    end.

%% Resolve a function's jump-table manifest to target blocks exactly as the dispatch verifier does.
% -spec xav_elf_jmap(any(), xai_str_int_map(), string()) -> xai_jtbl_map().
xav_elf_jmap(Jtbls, L2b, Fname) ->
    {values, Ok, _Err, Jm, _Cl} = xav_amir_build_jtbl_map(Jtbls, L2b, Fname, #{}, #{}),
    case al_truthy(Ok) of
        true -> Jm;
        false -> #{}
    end.

%% Build one function's CFG and report its first unreachable instruction, or "" when every block is reached.
% local
% -spec xav_elf_fn_dead_err(any()) -> string().
xav_elf_fn_dead_err(Fe) ->
    Fname = al_str(al_nth(0, Fe)),
    Idx = xav_index_fn(al_nth(4, Fe)),
    L2b = al_nth(4, Idx),
    HasJ = (xav_list_len(Fe) =:= 6),
    Jmap = case al_truthy(HasJ) of
        true -> xav_elf_jmap(al_nth(5, Fe), L2b, Fname);
        false -> #{}
    end,
    Cx = al_vec([al_nth(1, Idx), al_nth(2, Idx), al_nth(3, Idx), L2b, al_nth(5, Idx), Fname, HasJ, Jmap]),
    xav_elf_dead_err(
        0,
        al_nth(3, Idx),
        al_nth(2, Idx),
        al_nth(1, Idx),
        xav_elf_reach([0], Cx, #{}),
        Fname
    ).

%% Every emitted byte must belong to verified code, so one unreachable instruction rejects the whole image.
% local
% -spec xav_elf_dead_code_err(list()) -> string().
xav_elf_dead_code_err(Fns) ->
    case (not (is_list(Fns) andalso Fns =/= [])) of
        true -> "";
        false ->
            E = xav_elf_fn_dead_err(al_car(Fns)),
            case (E =:= "") of
                true -> xav_elf_dead_code_err(al_cdr(Fns));
                false -> E
            end
    end.

%% Commit to the complete function list and every table; legacy entries lack a binding manifest.
% local
% -spec xav_elf_plan(list(), list(), list()) -> {boolean(), list(), list()}.
xav_elf_plan(Fns, CodeRev, DataRev) ->
    case (Fns =:= nil orelse Fns =:= []) of
        true -> {values, true, lists:reverse(CodeRev), lists:reverse(DataRev)};
        false ->
            Fe = al_car(Fns),
            Code = xav_elf_text_rev(al_nth(4, Fe), CodeRev),
            case ((Code =:= nil orelse Code =:= []) orelse
                (not (xav_list_len(Fe) =:= 6)) orelse
                (not al_truthy(xav_elf_table_names_p(al_nth(5, Fe))))) of
                true -> {values, nil, nil, nil};
                false -> xav_elf_plan(al_cdr(Fns), Code, xav_elf_tables_rev(al_nth(5, Fe), DataRev))
            end
    end.

%% Invoke the same native encoder used by the exhaustive oracle check, without running the candidate ELF.
% !caps: (!fs !exec)
% -spec xav_elf_encode(string(), string(), list(), list(), string()) -> {boolean(), string()}.
xav_elf_encode(Comp, Td, Code, Data, Out) ->
    Cp = xav_path_join(Td, "elf-bind-code.aln"),
    Dp = xav_path_join(Td, "elf-bind-data.aln"),
    write_file(Cp, xav_fmt_ir_loop(Code, nil)),
    write_file(Dp, xav_fmt_ir_loop(Data, nil)),
    xav_run_cmd(
        [
            Comp,
            "--call",
            "xa-emit-elf-packed",
            "--aln-file-arg",
            Cp,
            "--aln-file-arg",
            Dp,
            "--args",
            "(0)",
            "--out-elf",
            Out
        ],
        "re-encode MIR"
    ).

%% Verify and re-encode the exact same parsed MIR, rejecting AIR-only dumps or unresolved external symbols.
% !caps: (!fs !exec)
% -spec xav_elf_bind_form(string(), any(), string(), string()) -> string().
xav_elf_bind_form(Elf, Form0, Comp, Td) ->
    Ri = case (is_list(Form0) andalso Form0 =/= []) of
        true -> xav_mir_dump_root_info(al_car(Form0));
        false -> nil
    end,
    case (not ((is_list(Form0) andalso Form0 =/= []) andalso
        (is_list(Ri) andalso Ri =/= []) andalso
        al_truthy(xav_mir_dump_len_ok_p(Ri, Form0)) andalso
        (al_nth(0, Ri) =:= "x64"))) of
        true -> "ELF binding requires a nonempty x86-64 MIR dump";
        false -> case (xav_list_len(Form0) =:= 6) of
            true -> "rt-air-v1 requires linked-image verification, not packed ELF binding";
            false -> case (al_car(xav_elf_packed_layout(Elf)) =:= 0) of
                true -> "unsupported ELF layout (expected closed packed x86-64 ELF)";
                false -> case (not al_pairp(al_nth(4, Form0))) of
                    true -> "ELF binding requires a nonempty x86-64 MIR dump";
                    false -> case (not al_null(xav_mir_dump_ev_err(al_nth(1, Ri), al_nth(4, Form0)))) of
                        true -> al_str(xav_mir_dump_ev_err(al_nth(1, Ri), al_nth(4, Form0)));
                        false -> Form = [
                            'xa-air-mir-dump',
                            al_nth(1, Form0),
                            al_nth(2, Form0),
                            al_nth(3, Form0),
                            xav_mir_dump_strip_ev_fns(al_nth(4, Form0))
                        ],
                        {values, Ok, Msg, _Af, _Mf, _Mi} = xav_verify_air_form_rt(Form, xav_make_rt_tables_opts(true)),
                        Dead = case al_truthy(Ok) of
                            true -> xav_elf_dead_code_err(al_nth(4, Form));
                            false -> ""
                        end,
                        case (not al_truthy(Ok)) of
                            true -> Msg;
                            false -> case (not (Dead =:= "")) of
                                true -> Dead;
                                false -> {values, Planned, Code, Data} = xav_elf_plan(al_nth(4, Form), [[0, "_start"]], nil),
                                case (not al_truthy(Planned)) of
                                    true -> "MIR is not in the closed packed ELF profile";
                                    false ->
                                        Out = xav_path_join(Td, "elf-bind-expected"),
                                        {values, Encoded, Why} = xav_elf_encode(Comp, Td, Code, Data, Out),
                                        case al_truthy(Encoded) of
                                            true -> xav_elf_bind_bytes(Elf, read_file(Out));
                                            false -> Why
                                        end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Parse a single dump snapshot and bind it to a single candidate snapshot; I/O or reader errors reject.
% !caps: (!fs !exec !try)
% -spec xav_elf_bind_files(string(), string(), string(), string()) -> string().
xav_elf_bind_files(ElfPath, MirPath, Comp, Td) ->
    R = al_try(fun() -> Forms = parse_lisp(read_file(MirPath)),
    case ((is_list(Forms) andalso Forms =/= []) andalso al_null(al_cdr(Forms))) of
        true -> xav_elf_bind_form(read_file(ElfPath), al_car(Forms), Comp, Td);
        false -> "expected exactly one MIR dump form"
    end end),
    case (al_at(R, 0) =:= ok) of
        true -> al_at(R, 1);
        false -> ("ELF binding error: " ++ al_str(al_at(R, 1)))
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

