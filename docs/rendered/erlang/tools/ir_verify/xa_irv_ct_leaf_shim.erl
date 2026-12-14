% [Alien pure view (erlang) | 36 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xcl_shim_ops/0, xcl_shim_policy/2, xcl_shim_known_names/1, xcl_global_p/1, xcl_global_ci/1, xcl_global_with_ci/1, xcl_addr_sym_map_sec/2, xcl_addr_sym_map/1, xcl_elf_text_relas/4, xcl_shim_check_relas/9, xcl_shim_aead12_p/1, xcl_shim_stack_arg_ok_p/4, xcl_shim_ext_branch_kind/3, xcl_shim_call_kind/3, xcl_shim_tc_reg_err/3, xcl_shim_tc_helper_err/2, xcl_shim_fallthrough_ok_p/1, xcl_shim_step_call/3, xcl_shim_prop_catch/4, xcl_shim_step_op/4, xcl_x86_gs_dec/7, xcl_x86_lock_dec/6]).

%% Table of the 8 zero-copy C-ABI crypto exports: (c-sym fast-rt alien-export aead12-p).
xcl_shim_ops() ->
    [
        ["alien_aes128_gcm_seal", "rt_zc_aes128_gcm_seal_ctx", "crypto_cabi/alien-aes128-gcm-seal", true],
        ["alien_aes128_gcm_open", "rt_zc_aes128_gcm_open_ctx", "crypto_cabi/alien-aes128-gcm-open", true],
        ["alien_aes256_gcm_seal", "rt_zc_aes256_gcm_seal_ctx", "crypto_cabi/alien-aes256-gcm-seal", true],
        ["alien_aes256_gcm_open", "rt_zc_aes256_gcm_open_ctx", "crypto_cabi/alien-aes256-gcm-open", true],
        [
            "alien_chacha20_poly1305_seal",
            "rt_zc_chacha20_poly1305_seal_ctx",
            "crypto_cabi/alien-chacha20-poly1305-seal",
            true
        ],
        [
            "alien_chacha20_poly1305_open",
            "rt_zc_chacha20_poly1305_open_ctx",
            "crypto_cabi/alien-chacha20-poly1305-open",
            true
        ],
        ["alien_sha256", "rt_zc_sha256_raw", "crypto_cabi/alien-sha256", nil],
        ["alien_hmac_sha256", "rt_zc_hmac_sha256_raw", "crypto_cabi/alien-hmac-sha256", nil]
    ].

%% Look up an entry in `xcl-shim-ops` by base C symbol name, or nil.
% local
% -spec xcl_shim_op_find(any(), string()) -> any().
xcl_shim_op_find(Tbl, Base) ->
    case (Tbl =:= nil orelse Tbl =:= []) of
        true -> nil;
        false -> case (caar(Tbl) =:= Base) of
            true -> al_car(Tbl);
            false -> xcl_shim_op_find(al_cdr(Tbl), Base)
        end
    end.

%% Resolve shim policy (vec pk 0 op-row) for a C-ABI shim or AArch64 TC helper, or nil.
% -spec xcl_shim_policy(string(), string()) -> any().
xcl_shim_policy(Arch, Name) ->
    case ((Arch =:= "aarch64") andalso
        ((Name =:= "__xa_a64_tramp_tc_save") orelse (Name =:= "__xa_a64_tramp_tc_rest"))) of
        true -> al_vec([7, 0, nil]);
        false -> case ((al_len(Name) > 11) andalso (al_sub(Name, 0, 11) =:= "xa_lf_fast_")) of
            true -> Row = xcl_shim_op_find(xcl_shim_ops(), al_sub(Name, 11, al_len(Name))),
            case (Row =:= nil orelse Row =:= []) of
                true -> nil;
                false -> al_vec([5, 0, Row])
            end;
            false -> case ((al_len(Name) > 11) andalso (al_sub(Name, 0, 11) =:= "xa_lf_slow_")) of
                true -> Row_1 = xcl_shim_op_find(xcl_shim_ops(), al_sub(Name, 11, al_len(Name))),
                case (Row_1 =:= nil orelse Row_1 =:= []) of
                    true -> nil;
                    false -> al_vec([6, 0, Row_1])
                end;
                false -> Row_2 = xcl_shim_op_find(xcl_shim_ops(), Name),
                case (Row_2 =:= nil orelse Row_2 =:= []) of
                    true -> nil;
                    false -> al_vec([4, 0, Row_2])
                end
            end
        end
    end.

%% List of all C-ABI shim symbol names (plus AArch64 TC helpers) for default `--ct-leaf` discovery.
% -spec xcl_shim_known_names(string()) -> any().
xcl_shim_known_names(Arch) ->
    xcl_shim_known_loop(
        xcl_shim_ops(),
        case (Arch =:= "aarch64") of
            true -> ["__xa_a64_tramp_tc_save", "__xa_a64_tramp_tc_rest"];
            false -> nil
        end
    ).

%% Accumulate `(base xa_lf_fast_<base> xa_lf_slow_<base>)` for every row of `xcl-shim-ops`.
% local
xcl_shim_known_loop(Rows, Acc) ->
    case (Rows =:= nil orelse Rows =:= []) of
        true -> Acc;
        false ->
            B = caar(Rows),
            xcl_shim_known_loop(al_cdr(Rows), [B | [("xa_lf_fast_" ++ B) | al_cons(("xa_lf_slow_" ++ B), Acc)]])
    end.

%% True when `v` is a `GLOBAL` pointer (plain `27` or catch-tagged `27 + 64*(ci+1)`).
% -spec xcl_global_p(integer()) -> boolean().
xcl_global_p(V) ->
    ((V band 63) =:= 27).

%% Extract catch-handler instruction index from a catch-tagged `GLOBAL(ci)`, or -1 if untagged.
% -spec xcl_global_ci(integer()) -> integer().
xcl_global_ci(V) ->
    case (al_truthy(xcl_global_p(V)) andalso (V > 27)) of
        true -> al_wrap(((V bsr 6) - 1));
        false -> -1
    end.

%% Tag `GLOBAL` with catch-handler instruction index `ci` (`ci >= 0`).
% -spec xcl_global_with_ci(integer()) -> integer().
xcl_global_with_ci(Ci) ->
    al_wrap((27 + al_wrap((64 * al_wrap((Ci + 1)))))).

%% Build a section-scoped reverse map `(addr -> sym-name | 'dup)` over executable symbols in section `want-shndx`
%% (or all executable sections when `want-shndx < 0` on linked ELFs). Collisions record `'dup` fail-closed.
% -spec xcl_addr_sym_map_sec(any(), integer()) -> any().
xcl_addr_sym_map_sec(Syms, WantShndx) ->
    xcl_addr_sym_loop(maps:keys(Syms), Syms, WantShndx, #{}).

%% Backwards-compatible wrapper over `xcl-addr-sym-map-sec` without section filtering.
xcl_addr_sym_map(Syms) ->
    xcl_addr_sym_map_sec(Syms, -1).

%% Fold helper for `xcl-addr-sym-map-sec`.
% local
% -spec xcl_addr_sym_loop(any(), any(), integer(), any()) -> any().
xcl_addr_sym_loop(Ks, Syms, WantShndx, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            Nm = al_car(Ks),
            E = maps:get(Nm, Syms, nil),
            Ok = ((is_tuple(E) andalso element(1, E) =:= al_vec) andalso
                ((WantShndx < 0) orelse ((al_len(E) > 3) andalso (al_at(E, 3) =:= WantShndx)))),
            case (not al_truthy(Ok)) of
                true -> xcl_addr_sym_loop(al_cdr(Ks), Syms, WantShndx, Acc);
                false ->
                    A = al_at(E, 1),
                    Prev = maps:get(A, Acc, nil),
                    Nv = case (Prev =:= nil orelse Prev =:= []) of
                        true -> Nm;
                        false -> case (Prev =:= Nm) of
                            true -> Nm;
                            false -> dup
                        end
                    end,
                    xcl_addr_sym_loop(al_cdr(Ks), Syms, WantShndx, al_put(Acc, A, Nv))
            end
    end.

%% Find section index matching `name` in ELF section header string table with strict bounds checking, or -1.
% local
% -spec xcl_find_sec_named(string(), integer(), integer(), integer(), integer(), string()) -> integer().
xcl_find_sec_named(S, Shoff, Shnum, ShstrOff, I, Name) ->
    case (I >= Shnum) of
        true -> -1;
        false ->
            Noff = bytes_u32_at(S, al_wrap((Shoff + al_wrap((I * 64))))),
            P = al_wrap((ShstrOff + Noff)),
            case ((Noff >= 0) andalso (P < al_len(S)) andalso (xcl_cstr(S, P) =:= Name)) of
                true -> I;
                false -> xcl_find_sec_named(S, Shoff, Shnum, ShstrOff, al_wrap((I + 1)), Name)
            end
    end.

%% Collect ALL `.rela.text` relocation records for `ET_REL` validation and catch-handler discovery:
%% returns `(vec etype text-idx relas)` where each entry in `relas` is
%% `(vec r-off r-type sym-type sym-shndx sym-val addend)` (or `'bad` on truncated/overflowing fields).
% -spec xcl_elf_text_relas(string(), integer(), integer(), integer()) -> any().
xcl_elf_text_relas(S, Shoff, Shnum, Etype) ->
    ShstrIdx = bytes_u16_at(S, 62),
    case ((ShstrIdx =< 0) orelse (ShstrIdx >= Shnum)) of
        true -> al_vec([Etype, -1, nil]);
        false ->
            ShstrSh = xcl_shdr(S, Shoff, ShstrIdx),
            ShstrOff = al_at(ShstrSh, 3),
            TextIdx = xcl_find_sec_named(S, Shoff, Shnum, ShstrOff, 0, ".text"),
            RelaIdx = xcl_find_sec_named(S, Shoff, Shnum, ShstrOff, 0, ".rela.text"),
            SymIdx = xcl_find_symtab(S, Shoff, 0, Shnum),
            case ((TextIdx < 0) orelse (RelaIdx < 0) orelse (SymIdx < 0)) of
                true -> al_vec([Etype, TextIdx, nil]);
                false ->
                    Rsh = xcl_shdr(S, Shoff, RelaIdx),
                    Ssh = xcl_shdr(S, Shoff, SymIdx),
                    Roff = al_at(Rsh, 3),
                    Rsz = al_at(Rsh, 4),
                    Soff = al_at(Ssh, 3),
                    Ssz = al_at(Ssh, 4),
                    case ((Roff < 0) orelse
                        (Rsz < 0) orelse
                        (al_wrap((Roff + Rsz)) > al_len(S)) orelse
                        (Soff < 0) orelse
                        (Ssz < 0) orelse
                        (al_wrap((Soff + Ssz)) > al_len(S))) of
                        true -> al_vec([Etype, TextIdx, bad]);
                        false ->
                            al_vec([
                                Etype,
                                TextIdx,
                                xcl_elf_rela_loop(S, Roff, al_wrap(al_div(Rsz, 24)), Soff, al_wrap(al_div(Ssz, 24)), 0, nil)
                            ])
                    end
            end
    end.

%% Scan every `.rela.text` entry safely using `bytes-u32-at` (`r_type`, `r_sym`) and signed `bytes-i64-at` (`r_addend`).
% local
% -spec xcl_elf_rela_loop(string(), integer(), integer(), integer(), integer(), integer(), any()) -> any().
xcl_elf_rela_loop(S, Roff, Rn, Soff, Sn, I, Acc) ->
    case (I >= Rn) of
        true -> lists:reverse(Acc);
        false ->
            E = al_wrap((Roff + al_wrap((I * 24)))),
            Off = bytes_u64_at(S, E),
            Rt = bytes_u32_at(S, al_wrap((E + 8))),
            Si = bytes_u32_at(S, al_wrap((E + 12))),
            Addend = bytes_i64_at(S, al_wrap((E + 16))),
            case (not (al_truthy(fixnump(Off)) andalso
                al_truthy(fixnump(Addend)) andalso
                (Off >= 0) andalso
                (Si >= 0) andalso
                (Si < Sn))) of
                true ->
                    xcl_elf_rela_loop(
                        S,
                        Roff,
                        Rn,
                        Soff,
                        Sn,
                        al_wrap((I + 1)),
                        al_cons(al_vec([-1, Rt, -1, -1, 0, 0]), Acc)
                    );
                false ->
                    Se = al_wrap((Soff + al_wrap((Si * 24)))),
                    StType = (al_at(S, al_wrap((Se + 4))) band 15),
                    StShndx = bytes_u16_at(S, al_wrap((Se + 6))),
                    StVal = bytes_u64_at(S, al_wrap((Se + 8))),
                    case (not al_truthy(fixnump(StVal))) of
                        true ->
                            xcl_elf_rela_loop(
                                S,
                                Roff,
                                Rn,
                                Soff,
                                Sn,
                                al_wrap((I + 1)),
                                al_cons(al_vec([Off, Rt, -1, -1, 0, 0]), Acc)
                            );
                        false ->
                            xcl_elf_rela_loop(
                                S,
                                Roff,
                                Rn,
                                Soff,
                                Sn,
                                al_wrap((I + 1)),
                                al_cons(al_vec([Off, Rt, StType, StShndx, StVal, Addend]), Acc)
                            )
                    end
            end
    end.

%% Find the instruction index containing byte offset `rel-off` (`0 <= rel-off < size`), or -1.
% local
% -spec xcl_find_ins_at_off(any(), integer(), integer(), integer()) -> integer().
xcl_find_ins_at_off(Im, N, RelOff, I) ->
    case (I >= N) of
        true -> -1;
        false ->
            Ins = maps:get(I, Im, nil),
            Ioff = al_at(Ins, 11),
            Ilen = al_at(Ins, 0),
            case ((RelOff >= Ioff) andalso (RelOff < al_wrap((Ioff + Ilen)))) of
                true -> I;
                false -> xcl_find_ins_at_off(Im, N, RelOff, al_wrap((I + 1)))
            end
    end.

%% Validate EVERY `.rela.text` relocation overlapping `[addr, addr + size)` in an `ET_REL` object (fail closed on any
%% branch/call relocation, symbol-targeted relocation, or unexpected type) and extract intra-function catch leaders
%% for slow shims (`pk == 6`). Returns `(vec catch-map catch-leaders errs)`.
% -spec xcl_shim_check_relas(any(), any(), any(), integer(), integer(), integer(), string(), integer(), any()) -> any().
xcl_shim_check_relas(RelInfo, Im, Om, N, Addr, Size, Arch, Pk, Asym) ->
    case ((RelInfo =:= nil orelse RelInfo =:= []) orelse
        (not (is_tuple(RelInfo) andalso element(1, RelInfo) =:= al_vec))) of
        true -> al_vec([#{}, nil, nil]);
        false ->
            Etype = al_at(RelInfo, 0),
            TextIdx = al_at(RelInfo, 1),
            Relas = al_at(RelInfo, 2),
            case (not (Etype =:= 1)) of
                true -> al_vec([#{}, nil, nil]);
                false -> case (Relas =:= bad) of
                    true -> al_vec([#{}, nil, [": corrupt .rela.text section in ET_REL object"]]);
                    false -> xcl_shim_rela_loop(
                        Relas,
                        TextIdx,
                        Im,
                        Om,
                        N,
                        Addr,
                        al_wrap((Addr + Size)),
                        Arch,
                        Pk,
                        Asym,
                        #{},
                        nil,
                        nil
                    )
                end
            end
    end.

%% Fold `.rela.text` records overlapping `[addr, end)`, validating each relocation and building `(cm leaders errs)`.
% local
% -spec xcl_shim_rela_loop(any(), integer(), any(), any(), integer(), integer(), integer(), string(), integer(), any(), any(), any(), any()) -> any().
xcl_shim_rela_loop(Relas, TextIdx, Im, Om, N, Addr, End, Arch, Pk, Asym, Cm, Leaders, Errs) ->
    case (Relas =:= nil orelse Relas =:= []) of
        true -> al_vec([Cm, Leaders, lists:reverse(Errs)]);
        false ->
            R = al_car(Relas),
            Roff = al_at(R, 0),
            Rt = al_at(R, 1),
            StTy = al_at(R, 2),
            StSh = al_at(R, 3),
            StVal = al_at(R, 4),
            Addend = al_at(R, 5),
            case (Roff < 0) of
                true -> xcl_shim_rela_loop(
                    al_cdr(Relas),
                    TextIdx,
                    Im,
                    Om,
                    N,
                    Addr,
                    End,
                    Arch,
                    Pk,
                    Asym,
                    Cm,
                    Leaders,
                    al_cons(": malformed .rela.text entry (out-of-range offset/sym/addend)", Errs)
                );
                false -> case ((Roff < Addr) orelse (Roff >= End)) of
                    true -> xcl_shim_rela_loop(al_cdr(Relas), TextIdx, Im, Om, N, Addr, End, Arch, Pk, Asym, Cm, Leaders, Errs);
                    false -> Ii = xcl_find_ins_at_off(Im, N, al_wrap((Roff - Addr)), 0),
                    Ins = case (Ii >= 0) of
                        true -> maps:get(Ii, Im, nil);
                        false -> nil
                    end,
                    Op = case (Ins =:= nil orelse Ins =:= []) of
                        true -> -1;
                        false -> al_at(Ins, 1)
                    end,
                    Mem = case (Ins =:= nil orelse Ins =:= []) of
                        true -> nil;
                        false -> al_at(Ins, 4)
                    end,
                    A64 = (Arch =:= "aarch64"),
                    KindOk = case (StTy =:= 3) of
                        true ->
                            case al_truthy(A64) of
                                true -> (((Rt =:= 275) orelse (Rt =:= 277)) andalso ((Op =:= 12) orelse (Op =:= 11) orelse (Op =:= 1)));
                                false ->
                                    ((Rt =:= 2) andalso
                                        ((Op =:= 0) orelse (Op =:= 1) orelse (Op =:= 12)) andalso
                                        (not (Mem =:= nil orelse Mem =:= [])) andalso
                                        (al_at(Mem, 0) =:= -2))
                            end;
                        false -> nil
                    end,
                    case (not al_truthy(KindOk)) of
                        true -> xcl_shim_rela_loop(
                            al_cdr(Relas),
                            TextIdx,
                            Im,
                            Om,
                            N,
                            Addr,
                            End,
                            Arch,
                            Pk,
                            Asym,
                            Cm,
                            Leaders,
                            al_cons(("+0x" ++ xcl_hex(al_wrap((Roff - Addr))) ++ ": forbidden or unmodeled .rela.text relocation (type " ++ al_str(Rt) ++ ", sym-type " ++ al_str(StTy) ++ ") on op " ++ al_str(Op)), Errs)
                        );
                        false -> case (StSh =:= TextIdx) of
                            true -> Tgt = case al_truthy(A64) of
                                true -> al_wrap((StVal + Addend));
                                false -> al_wrap((al_wrap((StVal + Addend)) + 4))
                            end,
                            Tnm = case (Asym =:= nil orelse Asym =:= []) of
                                true -> nil;
                                false -> maps:get(Tgt, Asym, nil)
                            end,
                            InFn = ((Tgt > Addr) andalso (Tgt < End)),
                            Ti = case al_truthy(InFn) of
                                true -> maps:get(al_wrap((Tgt - Addr)), Om, nil);
                                false -> nil
                            end,
                            case (not (Pk =:= 6)) of
                                true -> xcl_shim_rela_loop(
                                    al_cdr(Relas),
                                    TextIdx,
                                    Im,
                                    Om,
                                    N,
                                    Addr,
                                    End,
                                    Arch,
                                    Pk,
                                    Asym,
                                    Cm,
                                    Leaders,
                                    al_cons(("+0x" ++ xcl_hex(al_wrap((Roff - Addr))) ++ ": .text relocation forbidden outside slow shim"), Errs)
                                );
                                false -> case (al_truthy(InFn) andalso (not (Ti =:= nil orelse Ti =:= []))) of
                                    true -> xcl_shim_rela_loop(
                                        al_cdr(Relas),
                                        TextIdx,
                                        Im,
                                        Om,
                                        N,
                                        Addr,
                                        End,
                                        Arch,
                                        Pk,
                                        Asym,
                                        al_put(Cm, Ii, Ti),
                                        case al_truthy(member(Ti, Leaders)) of
                                            true -> Leaders;
                                            false -> al_cons(Ti, Leaders)
                                        end,
                                        Errs
                                    );
                                    false -> case (Tnm =:= "rt_bad_ret") of
                                        true -> xcl_shim_rela_loop(al_cdr(Relas), TextIdx, Im, Om, N, Addr, End, Arch, Pk, Asym, Cm, Leaders, Errs);
                                        false -> xcl_shim_rela_loop(
                                            al_cdr(Relas),
                                            TextIdx,
                                            Im,
                                            Om,
                                            N,
                                            Addr,
                                            End,
                                            Arch,
                                            Pk,
                                            Asym,
                                            Cm,
                                            Leaders,
                                            al_cons(("+0x" ++ xcl_hex(al_wrap((Roff - Addr))) ++ ": unallowlisted .text relocation target 0x" ++ xcl_hex(Tgt)), Errs)
                                        )
                                    end
                                end
                            end;
                            false -> xcl_shim_rela_loop(al_cdr(Relas), TextIdx, Im, Om, N, Addr, End, Arch, Pk, Asym, Cm, Leaders, Errs)
                        end
                    end
                end
            end
    end.

%% True when `pol` describes a 12-argument AEAD fast or slow shim (with caller stack arguments).
% -spec xcl_shim_aead12_p(any()) -> boolean().
xcl_shim_aead12_p(Pol) ->
    Pk = al_at(Pol, 0),
    case ((Pk =:= 5) orelse (Pk =:= 6)) of
        true ->
            case (al_len(Pol) > 2) of
                true ->
                    case (not al_null(al_at(Pol, 2))) of true -> al_nth(3, al_at(Pol, 2)); false -> nil end;
                false -> nil
            end;
        false -> nil
    end.

%% True when an incoming stack-arg read over `[lo, end)` is inside the exact 12-arg caller window.
% -spec xcl_shim_stack_arg_ok_p(string(), any(), integer(), integer()) -> boolean().
xcl_shim_stack_arg_ok_p(Arch, Pol, Lo, End) ->
    case (not al_truthy(xcl_shim_aead12_p(Pol))) of
        true -> nil;
        false -> case (Arch =:= "aarch64") of
            true -> ((Lo >= 0) andalso
                (End =< 32) andalso
                ((Lo band 7) =:= 0) andalso
                ((al_wrap((End - Lo)) =:= 8) orelse (al_wrap((End - Lo)) =:= 16)));
            false -> ((Lo >= 8) andalso (End =< 56) andalso ((Lo band 7) =:= 0) andalso (al_wrap((End - Lo)) =:= 8))
        end
    end.

%% Check whether an external branch (`op` in 3..5) to symbol `tnm` is exact-allowlisted for `pol`.
%% Returns -2 (allowed external transfer checking balanced sp + zero secrets), -3 (noreturn trap), or -1 (reject).
% -spec xcl_shim_ext_branch_kind(any(), integer(), any()) -> integer().
xcl_shim_ext_branch_kind(Pol, Op, Tnm) ->
    Pk = al_at(Pol, 0),
    Row = case (al_len(Pol) > 2) of
        true -> al_at(Pol, 2);
        false -> nil
    end,
    case ((Tnm =:= nil orelse Tnm =:= []) orelse (not is_list(Tnm)) orelse (Pk < 4)) of
        true -> -1;
        false -> case ((Pk =:= 4) andalso
            ((Op =:= 3) orelse (Op =:= 4)) andalso
            (not (Row =:= nil orelse Row =:= [])) andalso
            (Tnm =:= ("xa_lf_slow_" ++ al_nth(0, Row)))) of
            true -> -2;
            false -> case ((Pk =:= 5) andalso
                (Op =:= 5) andalso
                (not (Row =:= nil orelse Row =:= [])) andalso
                (not al_truthy(al_nth(3, Row))) andalso
                (Tnm =:= al_nth(1, Row))) of
                true -> -2;
                false -> case ((Pk =:= 6) andalso (Tnm =:= "rt_err_catch_depth")) of
                    true -> -3;
                    false -> -1
                end
            end
        end
    end.

%% Check whether a direct `call`/`bl` to symbol `tnm` is exact-allowlisted for `pol`, returning its summary tag or nil.
% -spec xcl_shim_call_kind(string(), any(), any()) -> any().
xcl_shim_call_kind(Arch, Pol, Tnm) ->
    Pk = al_at(Pol, 0),
    Row = case (al_len(Pol) > 2) of
        true -> al_at(Pol, 2);
        false -> nil
    end,
    case ((Tnm =:= nil orelse Tnm =:= []) orelse (not is_list(Tnm))) of
        true -> nil;
        false -> case ((Pk =:= 5) andalso
            (not (Row =:= nil orelse Row =:= [])) andalso
            al_truthy(al_nth(3, Row)) andalso
            (Tnm =:= al_nth(1, Row))) of
            true -> 'rt-zc';
            false -> case (not (Pk =:= 6)) of
                true -> nil;
                false -> case ((Tnm =:= "rt_lib_enter") orelse (Tnm =:= "rt_lib_attach_tc")) of
                    true -> 'tc-init';
                    false -> case ((Arch =:= "aarch64") andalso (Tnm =:= "__xa_a64_tramp_tc_save")) of
                        true -> 'tc-save';
                        false -> case ((Arch =:= "aarch64") andalso (Tnm =:= "__xa_a64_tramp_tc_rest")) of
                            true -> 'tc-rest';
                            false -> case ((Tnm =:= "rt_ffi_u64_to_val") orelse
                                (Tnm =:= "rt_ffi_i64_to_val") orelse
                                (Tnm =:= "rt_ffi_val_to_i64")) of
                                true -> 'ffi-box';
                                false -> case ((not (Row =:= nil orelse Row =:= [])) andalso (Tnm =:= al_nth(2, Row))) of
                                    true -> export;
                                    false -> case ((Tnm =:= "rt_ffi_cleanup_unwind") orelse
                                        (Tnm =:= "rt_ffi_set_last_err_val") orelse
                                        (Tnm =:= "rt_arena_unwind_to_depth")) of
                                        true -> cleanup;
                                        false -> nil
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Check TC-free register discipline on `pk in {4, 5}`: forbid ALL reads, writes, or memory references of
%% `r15` (x86-64) or `x28`/`x18` (AArch64). Invoked centrally in `xcl-walk` for every instruction.
% -spec xcl_shim_tc_reg_err(string(), integer(), any()) -> any().
xcl_shim_tc_reg_err(Arch, Pk, Ins) ->
    case (not ((Pk =:= 4) orelse (Pk =:= 5))) of
        true -> nil;
        false ->
            Mem = al_at(Ins, 4),
            Mregs = case (Mem =:= nil orelse Mem =:= []) of
                true -> nil;
                false -> xcl_mregs(Mem)
            end,
            All = xav_append_fast(al_at(Ins, 2), xav_append_fast(al_at(Ins, 3), Mregs)),
            case (Arch =:= "aarch64") of
                true -> case (al_truthy(member(28, All)) orelse al_truthy(member(18, All))) of
                    true -> "TC-free shim must not read or write x28/x18";
                    false -> nil
                end;
                false -> case al_truthy(member(15, All)) of
                    true -> "TC-free shim must not read or write r15";
                    false -> nil
                end
            end
    end.

%% Check callee register-preservation contract on `pk == 7` (`__xa_a64_tramp_tc_{save,rest}`):
%% may write ONLY `x16`, `x17`, and `flags (80)` (preserving x0..x15, x18..x30, sp, v0..v31).
% -spec xcl_shim_tc_helper_err(integer(), any()) -> any().
xcl_shim_tc_helper_err(Pk, Ins) ->
    case (not (Pk =:= 7)) of
        true -> nil;
        false ->
            xcl_shim_tc_helper_dsts(
                xav_append_fast(
                    al_at(Ins, 2),
                    case al_null(al_at(Ins, 8)) of
                        true -> nil;
                        false -> al_at(Ins, 8)
                    end
                )
            )
    end.

%% Check every destination key in `ds` lies in `'(16 17 80)`.
% local
xcl_shim_tc_helper_dsts(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case al_truthy(member(al_car(Ds), [16, 17, 80])) of
            true -> xcl_shim_tc_helper_dsts(al_cdr(Ds));
            false -> "TC save/restore helper must only write x16/x17/flags"
        end
    end.

%% Check whether falling off the end of symbol `sym` at `addr + size` is allowed (only `alien_<op>` -> `xa_lf_fast_<op>`).
% -spec xcl_shim_fallthrough_ok_p(any()) -> boolean().
xcl_shim_fallthrough_ok_p(Cx) ->
    Pol = maps:get("pol", Cx, nil),
    Pk = al_at(Pol, 0),
    Row = case (al_len(Pol) > 2) of
        true -> al_at(Pol, 2);
        false -> nil
    end,
    Asym = maps:get("asym", Cx, nil),
    ((Pk =:= 4) andalso
        (not (Row =:= nil orelse Row =:= [])) andalso
        ((Asym =:= nil orelse Asym =:= []) orelse
            (maps:get(al_wrap((maps:get("addr", Cx, nil) + maps:get("size", Cx, nil))), Asym, nil) =:= ("xa_lf_fast_" ++ al_nth(0, Row))))).

%% Apply a caller-saved register clobber set (setting each key to `1` = public P) after an allowlisted call.
% local
xcl_shim_clobber(St, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false -> xcl_shim_clobber(xcl_set(St, al_car(Ks), 1), al_cdr(Ks))
    end.

%% Check that none of `ks` hold a secret (`2`) before an allowlisted shim call; returns error message or nil.
% local
% -spec xcl_shim_check_pub_regs(any(), any(), string()) -> any().
xcl_shim_check_pub_regs(St, Ks, Msg) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (xcl_rv(St, al_car(Ks)) =:= 2) of
            true -> Msg;
            false -> xcl_shim_check_pub_regs(St, al_cdr(Ks), Msg)
        end
    end.

%% All caller-saved GPRs + vector registers + flags for SysV x86-64 or AAPCS64.
% local
% -spec xcl_shim_call_clob(boolean()) -> any().
xcl_shim_call_clob(A64) ->
    case al_truthy(A64) of
        true ->
            xav_append_fast(
                [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 30, 80],
                xav_append_fast(xcl_range(32, 40, nil), xcl_range(48, 64, nil))
            );
        false -> xav_append_fast([0, 1, 2, 6, 7, 8, 9, 10, 11, 80], xcl_range(16, 80, nil))
    end.

%% Execute an allowlisted direct `call`/`bl` (`op == 18`) inside a fast or slow shim: returns `(cons st1 errs)`.
%% Enforces exact 16B-aligned `sp <= 0`, zero secrets in ALL GPRs/vecs/stack, full 96B `ctx` init on `'rt-zc`,
%% and exact `x28=TCB(11)` + bounded `[lo, lo+120) <= 0` on `'tc-save`/`'tc-rest`.
xcl_shim_step_call(St, Ins, Cx) ->
    Arch = maps:get("arch", Cx, nil),
    A64 = (Arch =:= "aarch64"),
    Ck = al_at(Ins, 10),
    Clob = xcl_shim_call_clob(A64),
    SpK = case al_truthy(A64) of
        true -> 31;
        false -> 4
    end,
    Sp = xcl_rv(St, SpK),
    SpOk = ((xcl_k(Sp) =:= 5) andalso
        (xcl_splo(Sp) =:= xcl_sphi(Sp)) andalso
        (xcl_splo(Sp) =< 0) andalso
        ((xcl_splo(Sp) band 15) =:= case al_truthy(A64) of
            true -> 0;
            false -> 8
        end)),
    Cs = xcl_sec_keys_c(St, maps:keys(al_at(St, 1)), nil),
    VecKs = xcl_sec_keys(St, al_at(maps:get("av", Cx, nil), 2), nil),
    GprKs = xcl_sec_keys(
        St,
        xcl_range(
            0,
            case al_truthy(A64) of
                true -> 31;
                false -> 16
            end,
            [80]
        ),
        nil
    ),
    E0 = case (not al_truthy(SpOk)) of
        true -> ["call with untracked, positive, or misaligned stack pointer"];
        false -> case (not (Cs =:= nil orelse Cs =:= [])) of
            true -> ["secret left on stack across shim call"];
            false -> case (not (VecKs =:= nil orelse VecKs =:= [])) of
                true -> ["secret left in vector register across shim call"];
                false -> case (not (GprKs =:= nil orelse GprKs =:= [])) of
                    true -> ["secret left in GPR/flags across shim call"];
                    false -> nil
                end
            end
        end
    end,
    case (Ck =:= 'rt-zc') of
        true -> Argk = case al_truthy(A64) of
            true -> 0;
            false -> 7
        end,
        Av = xcl_rv(St, Argk),
        Lo = case (xcl_k(Av) =:= 5) of
            true -> xcl_splo(Av);
            false -> 1
        end,
        CtxOk = case (xcl_k(Av) =:= 5) of
            true ->
                case (xcl_splo(Av) =:= xcl_sphi(Av)) of
                    true ->
                        case al_truthy(SpOk) of
                            true ->
                                ((Lo >= xcl_splo(Sp)) andalso
                                    (al_wrap((Lo + 96)) =< 0) andalso
                                    ((Lo band 3) =:= 0) andalso
                                    (not (xcl_cjoin_range(St, xcl_ckey(Lo), xcl_ckey(al_wrap((Lo + 95))), 1) =:= 2)));
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        E1 = case al_truthy(CtxOk) of
            true -> E0;
            false -> al_cons("untracked, out-of-frame, or uninitialized/secret 96B ctx passed to rt_zc_*", E0)
        end,
        St1 = xcl_set(xcl_shim_clobber(St, Clob), 0, 2),
        al_cons(xcl_set(St1, 81, -1), E1);
        false -> case (Ck =:= 'tc-init') of
            true -> St0 = xcl_set(xcl_shim_clobber(St, Clob), 0, 11),
            St1_1 = case al_truthy(A64) of
                true -> St0;
                false -> xcl_set(xcl_set(St0, 2, 43), 85, 1)
            end,
            al_cons(xcl_set(St1_1, 81, -1), E0);
            false -> case ((Ck =:= 'tc-save') orelse (Ck =:= 'tc-rest')) of
                true -> Sv = xcl_rv(St, 9),
                Lo_1 = case (xcl_k(Sv) =:= 5) of
                    true -> xcl_splo(Sv);
                    false -> 1
                end,
                BufOk = case (xcl_rv(St, 28) =:= 11) of
                    true ->
                        case (xcl_k(Sv) =:= 5) of
                            true ->
                                case (xcl_splo(Sv) =:= xcl_sphi(Sv)) of
                                    true ->
                                        case al_truthy(SpOk) of
                                            true ->
                                                ((Lo_1 >= xcl_sphi(Sp)) andalso (al_wrap((Lo_1 + 120)) =< 0) andalso ((Lo_1 band 7) =:= 0));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                RestOk = case (Ck =:= 'tc-save') of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(BufOk) of
                            true ->
                                (not (xcl_cjoin_range(St, xcl_ckey(Lo_1), xcl_ckey(al_wrap((Lo_1 + 119))), 1) =:= 2));
                            false -> nil
                        end
                end,
                E1_1 = case (not al_truthy(BufOk)) of
                    true -> al_cons("invalid x28 (must be TCB) or out-of-frame/unaligned x9 save buffer", E0);
                    false -> case (not al_truthy(RestOk)) of
                        true -> al_cons("uninitialized or secret save buffer passed to __xa_a64_tramp_tc_rest", E0);
                        false -> E0
                    end
                end,
                St0_1 = case ((Ck =:= 'tc-save') andalso al_truthy(BufOk)) of
                    true ->
                        xcl_cstore(
                            St,
                            xcl_ckey(Lo_1),
                            xcl_ckey(al_wrap((Lo_1 + 119))),
                            Lo_1,
                            al_wrap((Lo_1 + 120)),
                            1,
                            true
                        );
                    false -> St
                end,
                St1_2 = xcl_shim_clobber(St0_1, [16, 17, 30, 80]),
                al_cons(xcl_set(St1_2, 81, -1), E1_1);
                false -> case ((Ck =:= 'ffi-box') orelse (Ck =:= cleanup) orelse (Ck =:= export)) of
                    true -> al_cons(xcl_set(xcl_shim_clobber(St, Clob), 81, -1), E0);
                    false -> [St | al_cons("unallowlisted call target in shim", E0)]
                end
            end
        end
    end.

%% Propagate post-call throwing state to the active slow-shim catch handler recorded in `st[86]`.
% -spec xcl_shim_prop_catch(any(), integer(), any(), any()) -> any().
xcl_shim_prop_catch(Cx, I, Ins, StPost) ->
    Pol = maps:get("pol", Cx, nil),
    Pk = al_at(Pol, 0),
    Ck = al_at(Ins, 10),
    Ci = xcl_rv(StPost, 86),
    case (not ((Pk =:= 6) andalso al_truthy(member(Ck, ['ffi-box', export, cleanup])) andalso (Ci >= 0))) of
        true -> Cx;
        false ->
            A64 = (maps:get("arch", Cx, nil) =:= "aarch64"),
            Tfp = al_map_get_or(al_at(StPost, 1), -1, 1),
            Tsp = al_map_get_or(al_at(StPost, 1), -2, 1),
            case (not ((xcl_k(Tfp) =:= 5) andalso (xcl_k(Tsp) =:= 5))) of
                true -> xcl_err(Cx, I, "throwing call with untracked TCB_TRAP_FP/SP for catch handler");
                false ->
                    St0 = xcl_set(xcl_set(StPost, 0, 1), 81, -1),
                    St1 = case al_truthy(A64) of
                        true -> St0;
                        false -> xcl_set(xcl_set(St0, 5, Tfp), 4, Tsp)
                    end,
                    xcl_prop(Cx, Ci, St1)
            end
    end.

%% Verify the exact 3-instruction linear `arch_prctl(ARCH_SET_GS, old_gs)` syscall sequence at index `i`:
%% `mov $0x9e, %eax; mov $0x1001, %edi; syscall` with `rsi == OLD_GS (43)` and zero secrets.
% local
% -spec xcl_shim_step_syscall(any(), integer(), any()) -> any().
xcl_shim_step_syscall(St, I, Cx) ->
    Im = maps:get("ins", Cx, nil),
    Lead = maps:get("lead", Cx, nil),
    I1 = case (I >= 1) of
        true -> maps:get(al_wrap((I - 1)), Im, nil);
        false -> nil
    end,
    I2 = case (I >= 2) of
        true -> maps:get(al_wrap((I - 2)), Im, nil);
        false -> nil
    end,
    SeqOk = ((not (I1 =:= nil orelse I1 =:= [])) andalso
        (not (I2 =:= nil orelse I2 =:= [])) andalso
        (not maps:is_key(I, Lead)) andalso
        (not maps:is_key(al_wrap((I - 1)), Lead)) andalso
        (al_at(I2, 1) =:= 2) andalso
        (al_at(I2, 2) =:= [0]) andalso
        (al_at(I2, 9) =:= 158) andalso
        (al_at(I1, 1) =:= 2) andalso
        (al_at(I1, 2) =:= [7]) andalso
        (al_at(I1, 9) =:= 4097) andalso
        (xcl_rv(St, 6) =:= 43)),
    Cs = xcl_sec_keys_c(St, maps:keys(al_at(St, 1)), nil),
    Vs = xcl_sec_keys(St, al_at(maps:get("av", Cx, nil), 2), nil),
    Gs = xcl_sec_keys(St, xcl_range(0, 16, [80]), nil),
    St1 = xcl_set(xcl_shim_clobber(St, [0, 1, 11, 80]), 85, 0),
    case (not al_truthy(SeqOk)) of
        true -> [St1 | ["syscall must be exact linear arch_prctl(ARCH_SET_GS, old_gs)"]];
        false -> case ((not (Cs =:= nil orelse Cs =:= [])) orelse
            (not (Vs =:= nil orelse Vs =:= [])) orelse
            (not (Gs =:= nil orelse Gs =:= []))) of
            true -> [St1 | ["secret live across arch_prctl syscall"]];
            false -> [xcl_set(St1, 81, -1)]
        end
    end.

%% Execute a validated `%gs:[disp32]` load or store (`op == 20`) inside a slow trampoline (`pk == 6`).
% local
xcl_shim_step_gs(St, Ins, Av) ->
    Mem = al_at(Ins, 4),
    Dir = al_at(Mem, 4),
    Disp = al_at(Mem, 2),
    Ss = al_at(Ins, 3),
    case (not (xcl_rv(St, 85) =:= 1)) of
        true -> [St | ["%gs: access when %gs.base is not proven to be TCB"]];
        false -> case (Dir =:= 1) of
            true -> Lv = case (Disp =:= 0) of
                true -> 11;
                false -> case (Disp =:= 208) of
                    true -> 19;
                    false -> case (Disp =:= 344) of
                        true -> al_map_get_or(al_at(St, 1), -1, 1);
                        false -> case (Disp =:= 352) of
                            true -> al_map_get_or(al_at(St, 1), -2, 1);
                            false -> case (Disp =:= 360) of
                                true -> 27;
                                false -> case (Disp =:= 70032) of
                                    true -> 43;
                                    false -> 1
                                end
                            end
                        end
                    end
                end
            end,
            xcl_finish(St, vec_set(Ins, 4, nil), Lv, Av, nil);
            false -> Sv = case (Ss =:= nil orelse Ss =:= []) of
                true -> xcl_pv(al_at(Ins, 9));
                false -> xcl_jkeys(St, Ss, -1)
            end,
            R = xcl_store_ex(St, al_vec([2, Disp, 11]), 8, Sv, xcl_rv(St, 4), 6),
            al_cons(al_car(R), case al_null(al_cdr(R)) of
    true -> nil;
    false -> [al_cdr(R)]
end)
        end
    end.

%% Execute shim-only ops `19..24` (`push imm8`, `%gs:` mov, `wrgsbase`/`syscall`/`lock xadd`, AArch64 `stp-pre`/`ldp-post`,
%% `ldaxr`/`stlxr`, `ldar`/`ldarb`). Fails closed whenever `pk` does not admit the opcode.
% -spec xcl_shim_step_op(any(), any(), integer(), any()) -> any().
xcl_shim_step_op(St, Ins, I, Cx) ->
    Op = al_at(Ins, 1),
    Pol = maps:get("pol", Cx, nil),
    Pk = al_at(Pol, 0),
    Av = maps:get("av", Cx, nil),
    Arch = maps:get("arch", Cx, nil),
    Txt = al_at(Ins, 6),
    case (Op =:= 19) of
        true -> case (not (Pk =:= 6)) of
            true -> [St | ["push imm8 is only permitted in slow trampolines"]];
            false ->
                Sp = xcl_rv(St, 4),
                case (not ((xcl_k(Sp) =:= 5) andalso (xcl_splo(Sp) =:= xcl_sphi(Sp)))) of
                    true -> [St | ["push imm8 with untracked stack pointer"]];
                    false ->
                        O = al_wrap((xcl_splo(Sp) - 8)),
                        xcl_finish(
                            xcl_set(St, 4, xcl_spv(O, O)),
                            al_vec([0, 0, nil, nil, al_vec([4, -1, 0, 8, 2, 1]), -1, "", nil, nil, 0, nil, 0]),
                            xcl_pv(al_at(Ins, 9)),
                            Av,
                            nil
                        )
                end
        end;
        false -> case (Op =:= 20) of
            true -> case (not (Pk =:= 6)) of
                true -> [St | ["TC-free shim must not access %gs:"]];
                false -> xcl_shim_step_gs(St, Ins, Av)
            end;
            false -> case (Op =:= 21) of
                true -> case (not (Pk =:= 6)) of
                    true -> [St | ["TC-free shim must not execute wrgsbase/syscall/lock"]];
                    false -> case (Txt =:= "syscall") of
                        true -> xcl_shim_step_syscall(St, I, Cx);
                        false -> case (Txt =:= "wrgsbase") of
                            true -> Sv = xcl_rv(St, al_car(al_at(Ins, 3))),
                            case (not (Sv =:= 43)) of
                                true -> [xcl_set(St, 85, 0) | ["wrgsbase requires OLD_GS provenance from rt_lib_enter"]];
                                false -> [xcl_set(St, 85, 0)]
                            end;
                            false -> case (Txt =:= "rdgsbase") of
                                true -> xcl_finish(St, vec_set(Ins, 4, nil), 43, Av, nil);
                                false -> case (Txt =:= "lock xadd") of
                                    true -> Mem = al_at(Ins, 4),
                                    Ea = xcl_ea(St, Mem),
                                    Sv_1 = xcl_rv(St, al_car(al_at(Ins, 3))),
                                    OkM = case (al_at(Ea, 0) =:= 2) of
                                        true ->
                                            case al_truthy(xcl_global_p(al_at(Ea, 2))) of true -> (al_at(Ea, 1) =:= 0); false -> nil end;
                                        false -> nil
                                    end,
                                    OkV = ((xcl_k(Sv_1) =:= 1) orelse (xcl_k(Sv_1) =:= 6)),
                                    case (not al_truthy(OkM)) of
                                        true -> [St | ["lock xadd must target a public GLOBAL address"]];
                                        false -> case (not al_truthy(OkV)) of
                                            true -> [St | ["lock xadd operand must be a public scalar"]];
                                            false -> xcl_finish(St, vec_set(Ins, 4, nil), 1, Av, nil)
                                        end
                                    end;
                                    false -> [St | [("unmodeled op 21: " ++ Txt)]]
                                end
                            end
                        end
                    end
                end;
                false -> case (Op =:= 22) of
                    true -> case (not ((Pk =:= 5) orelse (Pk =:= 6))) of
                        true -> [St | ["writeback stp/ldp is only permitted in shims"]];
                        false -> xcl_shim_step_a64_pair(St, Ins, Pol, Arch)
                    end;
                    false -> case (Op =:= 23) of
                        true -> case (not (Pk =:= 6)) of
                            true -> [St | ["ldaxr/stlxr is only permitted in slow trampolines"]];
                            false ->
                                Rn = al_car(al_at(Ins, 3)),
                                Bv = xcl_rv(St, Rn),
                                Sv_2 = case al_pairp(al_cdr(al_at(Ins, 3))) of
                                    true -> xcl_rv(St, al_car(al_cdr(al_at(Ins, 3))));
                                    false -> 1
                                end,
                                OkV_1 = ((xcl_k(Sv_2) =:= 1) orelse (xcl_k(Sv_2) =:= 6)),
                                case (not al_truthy(xcl_global_p(Bv))) of
                                    true -> [St | ["ldaxr/stlxr must target a public GLOBAL address"]];
                                    false -> case (not al_truthy(OkV_1)) of
                                        true -> [St | ["stlxr operand must be a public scalar"]];
                                        false -> xcl_finish(St, vec_set(Ins, 4, nil), 1, Av, nil)
                                    end
                                end
                        end;
                        false -> case (Op =:= 24) of
                            true -> case (Pk < 4) of
                                true -> [St | ["ldar/ldarb is only permitted in shims"]];
                                false ->
                                    Fe = xcl_a64_frame_err(St, Ins, Av),
                                    Ml = xcl_mload_ex(St, Ins, nil, Pol, Arch),
                                    Lv = al_car(Ml),
                                    Err = case Fe of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> al_cdr(Ml) end,
                                    E0 = case (Err =:= nil orelse Err =:= []) of
                                        true -> nil;
                                        false -> [Err]
                                    end,
                                    xcl_finish(
                                        St,
                                        vec_set(Ins, 4, nil),
                                        case (Lv =:= -1) of
                                            true -> 1;
                                            false -> Lv
                                        end,
                                        Av,
                                        E0
                                    )
                            end;
                            false -> [St | [("unmodeled shim op " ++ al_str(Op))]]
                        end
                    end
                end
            end
        end
    end.

%% Execute AArch64 64-bit GPR `stp-pre` (dir=2) or `ldp-post` (dir=1) using exact raw `(vec rt rt2)` in `ins[10]`,
%% enforcing 16-byte SP alignment, exact `xzr` (`31`) slot mapping, and frame / caller-stack-arg bounds.
% local
% -spec xcl_shim_step_a64_pair(any(), any(), any(), string()) -> any().
xcl_shim_step_a64_pair(St, Ins, Pol, Arch) ->
    Mem = al_at(Ins, 4),
    Dir = al_at(Mem, 4),
    Imm = al_at(Ins, 9),
    Pair = al_at(Ins, 10),
    Pk = al_at(Pol, 0),
    Sp = xcl_rv(St, 31),
    case (not ((is_tuple(Pair) andalso element(1, Pair) =:= al_vec) andalso
        (al_at(Mem, 0) =:= 31) andalso
        (xcl_k(Sp) =:= 5) andalso
        (xcl_splo(Sp) =:= xcl_sphi(Sp)))) of
        true -> [St | ["writeback stp/ldp with non-sp or untracked stack pointer"]];
        false ->
            Cur = xcl_splo(Sp),
            Nlo = al_wrap((Cur + Imm)),
            Rt = al_at(Pair, 0),
            Rt2 = al_at(Pair, 1),
            case (not (((Cur band 15) =:= 0) andalso ((Nlo band 15) =:= 0) andalso (Nlo =< 0))) of
                true -> [St | ["writeback stp/ldp violates 16-byte SP alignment or entry_sp bound"]];
                false -> case (Dir =:= 2) of
                    true -> case (Imm >= 0) of
                        true -> [St | ["stp-pre must decrement sp"]];
                        false ->
                            St1 = xcl_set(St, 31, xcl_spv(Nlo, Nlo)),
                            V0 = case (Rt =:= 31) of
                                true -> xcl_pv(0);
                                false -> xcl_rv(St1, Rt)
                            end,
                            V1 = case (Rt2 =:= 31) of
                                true -> xcl_pv(0);
                                false -> xcl_rv(St1, Rt2)
                            end,
                            R0 = xcl_store_ex(St1, al_vec([0, Nlo, Nlo]), 8, V0, xcl_spv(Nlo, Nlo), Pk),
                            R1 = xcl_store_ex(
                                al_car(R0),
                                al_vec([0, al_wrap((Nlo + 8)), al_wrap((Nlo + 8))]),
                                8,
                                V1,
                                xcl_spv(Nlo, Nlo),
                                Pk
                            ),
                            E0 = case al_null(al_cdr(R0)) of
                                true -> nil;
                                false -> [al_cdr(R0)]
                            end,
                            E1 = case al_null(al_cdr(R1)) of
                                true -> E0;
                                false -> al_cons(al_cdr(R1), E0)
                            end,
                            al_cons(al_car(R1), E1)
                    end;
                    false -> RdOk = case (Imm > 0) of
                        true ->
                            case (al_wrap((Cur + 16)) =< 0) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    xcl_shim_stack_arg_ok_p(Arch, Pol, Cur, al_wrap((Cur + 16)))
                            end;
                        false -> nil
                    end,
                    case (not al_truthy(RdOk)) of
                        true -> [St | ["ldp-post reads outside frame/stack-arg window or has non-positive imm"]];
                        false ->
                            InArg = (al_wrap((Cur + 16)) > 0),
                            V0a = case al_truthy(InArg) of
                                true -> 1;
                                false -> xcl_load_ex(St, al_vec([0, Cur, Cur]), 8, nil, Pk)
                            end,
                            V1a = case al_truthy(InArg) of
                                true -> 1;
                                false -> xcl_load_ex(St, al_vec([0, al_wrap((Cur + 8)), al_wrap((Cur + 8))]), 8, nil, Pk)
                            end,
                            V0_1 = case ((xcl_k(V0a) =:= 6) andalso (not (Pk =:= 6))) of
                                true -> 1;
                                false -> V0a
                            end,
                            V1_1 = case ((xcl_k(V1a) =:= 6) andalso (not (Pk =:= 6))) of
                                true -> 1;
                                false -> V1a
                            end,
                            St1_1 = case (Rt =:= 31) of
                                true -> St;
                                false -> xcl_set(St, Rt, V0_1)
                            end,
                            St2 = case (Rt2 =:= 31) of
                                true -> St1_1;
                                false -> xcl_set(St1_1, Rt2, V1_1)
                            end,
                            [xcl_set(xcl_set(St2, 31, xcl_spv(Nlo, Nlo)), 81, -1)]
                    end
                end
            end
    end.

%% Decode x86-64 `%gs:`-prefixed 64-bit `[disp32]` `mov` / `movq` (`89`, `8b`, `c7`) as shim op `20`, or fail closed.
%% Rejects `0x66`/`0xF0`/`0xF2`/`0xF3` prefixes, non-REX.W partial-width forms, and any register base/index.
% -spec xcl_x86_gs_dec(string(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_gs_dec(Code, P0, Q, End, Pf, Rex, B) ->
    case (not (Pf =:= 8)) of
        true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "forbidden extra prefix with %gs:");
        false -> case ((Rex band 8) =:= 0) of
            true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "non-64-bit %gs: mov (REX.W required)");
            false -> case (not ((B =:= 137) orelse (B =:= 139) orelse (B =:= 199))) of
                true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "unmodeled %gs:-prefixed instruction");
                false -> Mr = xcl_modrm(Code, al_wrap((Q + 1)), End, Rex),
                case ((Mr =:= nil orelse Mr =:= []) orelse (al_at(Mr, 1) =:= 3)) of
                    true -> xcl_bad(0, "truncated or register %gs: mov");
                    false ->
                        Isz = case (B =:= 199) of
                            true -> 4;
                            false -> 0
                        end,
                        Ip = al_wrap((al_wrap((Q + 1)) + al_at(Mr, 0))),
                        N = al_wrap((al_wrap((Ip - P0)) + Isz)),
                        Gk = al_at(Mr, 2),
                        M = al_at(Mr, 4),
                        case (al_wrap((Ip + Isz)) > End) of
                            true -> xcl_bad(0, "truncated");
                            false -> case (not ((al_at(M, 0) =:= -1) andalso (al_at(M, 1) =:= -1))) of
                                true -> xcl_bad(N, "%gs: mov must use absolute [disp32] addressing");
                                false -> case ((B =:= 199) andalso (not ((Gk band 7) =:= 0))) of
                                    true -> xcl_bad(N, "unmodeled %gs: C7");
                                    false -> case (B =:= 139) of
                                        true -> xcl_ins(N, 20, [Gk], nil, xcl_memw(M, 8, 1), -1, "mov %gs:,r");
                                        false -> case (B =:= 137) of
                                            true -> xcl_ins(N, 20, nil, [Gk], xcl_memw(M, 8, 2), -1, "mov r,%gs:");
                                            false -> vec_set(xcl_ins(N, 20, nil, nil, xcl_memw(M, 8, 2), -1, "movq imm,%gs:"), 9, xcl_s32(Code, Ip))
                                        end
                                    end
                                end
                            end
                        end
                end
            end
        end
    end.

%% Decode x86-64 64-bit `lock xadd` (`f0 REX.W 0f c1 /r`) as shim op `21`, or fail closed.
% -spec xcl_x86_lock_dec(string(), integer(), integer(), integer(), integer(), integer()) -> any().
xcl_x86_lock_dec(Code, P0, Q, End, Pf, Rex) ->
    case (not (Pf =:= 16)) of
        true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "forbidden extra prefix with lock");
        false -> case ((Rex band 8) =:= 0) of
            true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "non-64-bit lock xadd (REX.W required)");
            false -> case ((al_wrap((Q + 1)) >= End) orelse
                (not (al_at(Code, Q) =:= 15)) orelse
                (not (al_at(Code, al_wrap((Q + 1))) =:= 193))) of
                true -> xcl_bad(al_wrap((al_wrap((Q - P0)) + 1)), "unmodeled lock-prefixed instruction");
                false -> Mr = xcl_modrm(Code, al_wrap((Q + 2)), End, Rex),
                case ((Mr =:= nil orelse Mr =:= []) orelse (al_at(Mr, 1) =:= 3)) of
                    true -> xcl_bad(0, "truncated or register lock xadd");
                    false ->
                        N = al_wrap((al_wrap((Q - P0)) + al_wrap((2 + al_at(Mr, 0))))),
                        Gk = al_at(Mr, 2),
                        M = al_at(Mr, 4),
                        xcl_ins(N, 21, [Gk, 80], al_cons(Gk, xcl_mregs(M)), xcl_memw(M, 8, 0), -1, "lock xadd")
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

