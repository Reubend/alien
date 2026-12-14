% [Alien pure view (erlang) | 38 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xct_entry_c_struct/3, xct_eval_alloca/3, xct_eval_vload/3, xct_eval_vstore/2, xct_rt_ext_probe_apply/4, xct_eval_ext_raw/3, xct_rt_zc_aead_hw/5, xct_rt_zc_shani/4, xct_rt_zc_ffi/4, xcb_rt_extra_arg_n/2, xcb_rt_load_extra/6, xcb_build_alloca_map/4, xcb_try_alloca_mat/3, xcb_alloca_access_check/9, xcb_alloca_all_ids/2, xcb_any_stack_sec_p/1, xcb_alloca_spill_err/3, xcb_step_zc_ops/4, xcb_rt_ext_call/5]).

%% Build a field-tracked raw C-ABI struct/array region at byte offsets 0, 8, 16, ... (untagged pointer, po = 0).
%% Undeclared offsets read as secret fail-closed (`ms = t, cs = t`). Returns `(values c ptr-av)`.
% -spec xct_entry_c_struct(xai_cfg_map(), list(), string()) -> any().
xct_entry_c_struct(C, Fs, Id) ->
    {values, C2, M} = xct_entry_c_fields(C, Fs, Id, 0, 0, #{}),
    {values, xct_fld_init(al_put(xct_rg_put(C2, Id, true, true, nil, "obj"), "sspec", true), Id, M), xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Id, true), nil), 0)}.

%% Populate field-map slots at 8-byte offsets `off` for raw C struct fields `fs`: `(values c slots)`.
% local
% -spec xct_entry_c_fields(xai_cfg_map(), list(), string(), integer(), integer(), xct_amap()) -> any().
xct_entry_c_fields(C, Fs, Id, Off, K, M) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> {values, C, M};
        false ->
            {values, C2, V} = xct_entry_c_field(C, al_car(Fs), (Id ++ "." ++ al_str(K))),
            xct_entry_c_fields(C2, al_cdr(Fs), Id, al_wrap((Off + 8)), al_wrap((K + 1)), al_put(M, Off, V))
    end.

%% Abstract value of one raw C-struct field spec (`p` public i64, `x` secret i64, `b` borrowed secret raw buffer,
%% `B` borrowed public raw buffer, integer `N` exact public constant, or nested `c[...]`): `(values c av)`.
% local
% -spec xct_entry_c_field(xai_cfg_map(), any(), string()) -> any().
xct_entry_c_field(C, F, Id) ->
    case (is_list(F) andalso F =/= []) of
        true -> xct_entry_c_struct(C, al_nth(1, F), Id);
        false -> case is_number(F) of
            true -> {values, C, xct_const(F)};
            false -> case (F =:= "p") of
                true -> {values, C, xct_pub()};
                false -> case (F =:= "x") of
                    true -> {values, C, xct_sec()};
                    false -> case (F =:= "b") of
                        true -> xct_entry_av(C, "rawbuf-s", Id, true);
                        false -> case (F =:= "B") of
                            true -> xct_entry_av(C, "rawbuf-p", Id, nil);
                            false -> {values, C, xct_top()}
                        end
                    end
                end
            end
        end
    end.

%% Level A transfer for `l.alloca (i N)`: creates a fresh field-tracked stack region whose unwritten bytes read as
%% secret (`ms = t, cs = t`, empty `fld` map) and returns an untagged public pointer at object position 0.
% -spec xct_eval_alloca(xai_cfg_map(), string(), list()) -> xai_cfg_map().
xct_eval_alloca(C, Dst, Args) ->
    N = case (is_list(Args) andalso Args =/= []) of
        true -> xct_imm(al_car(Args));
        false -> nil
    end,
    Site = (maps:get("fn", C, nil) ++ "@al@" ++ Dst),
    case ((N =:= nil orelse N =:= []) orelse (N < 1) orelse (N > 65536)) of
        true -> xct_viol(C, (xct_where(C) ++ ": invalid l.alloca size (fail closed)"));
        false ->
            xct_def(
                xct_fld_init(xct_rg_put(C, Site, true, true, nil, "obj"), Site, #{}),
                Dst,
                xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Site, true), nil), 0)
            )
    end.

%% Byte width of an AIR-L vector type `(type (v T N))` or `(type (vec T N))`, or 0 (fail closed) when unrecognized.
% local
% -spec xct_vtype_bytes(any()) -> integer().
xct_vtype_bytes(Tform) ->
    case ((is_list(Tform) andalso Tform =/= []) andalso
        (xav_air_id(al_car(Tform)) =:= "type") andalso
        al_pairp(al_cdr(Tform))) of
        true ->
            Vt = al_car(al_cdr(Tform)),
            Vk = case (is_list(Vt) andalso Vt =/= []) of
                true -> xav_air_id(al_car(Vt));
                false -> ""
            end,
            case ((is_list(Vt) andalso Vt =/= []) andalso
                ((Vk =:= "v") orelse (Vk =:= "vec")) andalso
                (xav_list_len(Vt) =:= 3) andalso
                is_number(al_nth(2, Vt)) andalso
                (al_nth(2, Vt) > 0)) of
                true ->
                    El = xav_air_id(al_nth(1, Vt)),
                    Eb = case ((El =:= "i8") orelse (El =:= "u8")) of
                        true -> 1;
                        false -> case ((El =:= "i16") orelse (El =:= "u16")) of
                            true -> 2;
                            false -> case ((El =:= "i32") orelse (El =:= "u32") orelse (El =:= "f32")) of
                                true -> 4;
                                false -> case ((El =:= "i64") orelse
                                    (El =:= "u64") orelse
                                    (El =:= "f64") orelse
                                    (El =:= "val") orelse
                                    (El =:= "ptr")) of
                                    true -> 8;
                                    false -> 0
                                end
                            end
                        end
                    end,
                    case (Eb > 0) of
                        true -> al_wrap((Eb * al_nth(2, Vt)));
                        false -> 0
                    end;
                false -> 0
            end;
        false -> 0
    end.

%% Level A transfer for `v.load ((type V) base off)`: checks base & offset public, reads vector bytes using exact width.
% -spec xct_eval_vload(xai_cfg_map(), list(), list()) -> xai_cfg_map().
xct_eval_vload(C, Dsts, Args) ->
    case (xav_list_len(Args) < 3) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed v.load arity (fail closed)"));
        false ->
            Base = xct_opnd(C, al_nth(1, Args)),
            Off = xct_opnd(C, al_nth(2, Args)),
            W = xct_vtype_bytes(al_nth(0, Args)),
            case (not al_truthy(xct_all_p([Base, Off]))) of
                true -> C;
                false ->
                    C1 = xct_addr_check(C, "v.load", Base, xct_const(0), Off),
                    Raw = xct_objrel(Base, xct_disp_of(al_nth(2, Args)), nil, nil),
                    Orel = case (W > 0) of
                        true -> xct_orel_w(Raw, W);
                        false -> nil
                    end,
                    {values, S, _Fx} = xct_rg_read_loop(C1, xct_base_ids(Base), Orel, nil, true),
                    xct_def_dsts(C1, Dsts, xct_mk(S, 0, 0, nil, nil, nil, nil))
            end
    end.

%% Level A transfer for `v.store ((type V) base off val)`: checks base & offset public, joins val taint using exact width.
% -spec xct_eval_vstore(xai_cfg_map(), list()) -> xai_cfg_map().
xct_eval_vstore(C, Args) ->
    case (xav_list_len(Args) < 4) of
        true -> xct_viol(C, (xct_where(C) ++ ": malformed v.store arity (fail closed)"));
        false ->
            Base = xct_opnd(C, al_nth(1, Args)),
            Off = xct_opnd(C, al_nth(2, Args)),
            Val = xct_opnd(C, al_nth(3, Args)),
            W = xct_vtype_bytes(al_nth(0, Args)),
            case (not al_truthy(xct_all_p([Base, Off, Val]))) of
                true -> C;
                false ->
                    C1 = xct_addr_check(C, "v.store", Base, xct_const(0), Off),
                    Raw = xct_objrel(Base, xct_disp_of(al_nth(2, Args)), nil, nil),
                    Orel = case (W > 0) of
                        true -> xct_orel_w(Raw, W);
                        false -> nil
                    end,
                    xct_rg_write_loop(C1, xct_base_ids(Base), Orel, xct_store_taint(C1, Val), nil)
            end
    end.

%% Exact public-only summary for OS capability probes (`getenv`, `getauxval`) in `--ct-rt` mode only:
%% rejects any secret, stack, or unattributed pointer passed to `getenv`, and fails closed on every other symbol.
% -spec xct_rt_ext_probe_apply(xai_cfg_map(), string(), list(), string()) -> any().
xct_rt_ext_probe_apply(C, Name, Args, Where) ->
    case (not al_truthy(maps:get("rt-mode", C, nil))) of
        true -> {values, xct_viol(C, (Where ++ ": external C call " ++ Name ++ " forbidden outside --ct-rt (fail closed)")), xct_top(), nil};
        false -> case (Name =:= "getenv") of
            true -> A0 = xct_arg(Args, 0),
            C1 = xct_need_pub(C, A0, "name pointer passed to getenv", Where),
            C2 = case (not al_null(xct_so(A0))) of
                true -> xct_viol(C1, (Where ++ ": stack pointer passed to getenv (fail closed)"));
                false -> case (not al_truthy(xct_zc_attr_ptr_p(A0))) of
                    true -> xct_viol(C1, (Where ++ ": unattributed pointer passed to getenv (fail closed)"));
                    false -> case al_truthy(xct_reach_secret_p(C1, A0)) of
                        true -> xct_viol(C1, (Where ++ ": secret string content passed to getenv (fail closed)"));
                        false -> C1
                    end
                end
            end,
            {values, C2, xct_ptr_av("const", "obj"), true};
            false -> case (Name =:= "getauxval") of
                true -> A0_1 = xct_arg(Args, 0),
                C1_1 = xct_need_pub(C, A0_1, "type passed to getauxval", Where),
                C2_1 = case al_truthy(xct_reach_secret_p(C1_1, A0_1)) of
                    true -> xct_viol(C1_1, (Where ++ ": secret input passed to getauxval (fail closed)"));
                    false -> C1_1
                end,
                {values, C2_1, xct_pub(), true};
                false -> {values, xct_viol(C, (Where ++ ": unaudited external C call " ++ Name ++ " (fail closed)")), xct_top(), nil}
            end
        end
    end.

%% Level A transfer for `call.ext.raw ((sym NAME) (i nfixed) args...)` in `--ct-rt` mode.
% -spec xct_eval_ext_raw(xai_cfg_map(), list(), list()) -> xai_cfg_map().
xct_eval_ext_raw(C, Dsts, Args) ->
    Name = xct_sym_name(al_car(Args)),
    Avs = xct_opnds(C, al_cdr(al_cdr(Args))),
    Where = xct_where(C),
    case (not al_truthy(xct_all_p(Avs))) of
        true -> C;
        false -> case (Name =:= nil orelse Name =:= []) of
            true -> xct_viol(C, (Where ++ ": indirect call.ext.raw (fail closed)"));
            false -> {values, C2, R, _H} = xct_rt_ext_probe_apply(C, Name, Avs, Where),
            xct_def_dsts(C2, Dsts, R)
        end
    end.

%% True when every region in `rs` is attributed (not nil, not `"unk"`, not `"tcb"`).
% local
% -spec xct_zc_attr_ptr_p(any()) -> boolean().
xct_zc_attr_ptr_p(V) ->
    Rs = xct_rs(V),
    case (not (Rs =:= nil orelse Rs =:= [])) of
        true ->
            xav_list_all_p(fun(Id) -> ((not (Id =:= "unk")) andalso (not (Id =:= "tcb"))) end, maps:keys(Rs));
        false -> nil
    end.

%% Read exact aligned 8-byte `ctx` slot `off` from `ids`, verifying it exists in `fld` and is public: `(values c av ok)`.
% local
% -spec xct_zc_ctx_word(xai_cfg_map(), xai_str_list(), integer(), string(), string()) -> any().
xct_zc_ctx_word(C, Ids, Off, Name, Where) ->
    Fv = xct_fld_load(C, Ids, Off, 8),
    case (Fv =:= nil orelse Fv =:= []) of
        true -> {values, xct_viol(
    C,
    (Where ++ ": unverified or missing ctx[" ++ al_str(Off) ++ "] word passed to " ++ Name ++ " (fail closed)")
), xct_top(), nil};
        false -> case al_truthy(xct_s(Fv)) of
            true -> {values, xct_viol(
    C,
    (Where ++ ": secret ctx[" ++ al_str(Off) ++ "] metadata word passed to " ++ Name ++ " (fail closed)")
), Fv, nil};
            false -> {values, C, Fv, true}
        end
    end.

%% Verify all `offs` in `ctx` are present and public, returning `(values c words-map ok)`.
% local
% -spec xct_zc_ctx_check(xai_cfg_map(), xai_str_list(), list(), string(), string(), xct_amap(), boolean()) -> any().
xct_zc_ctx_check(C, Ids, Offs, Name, Where, Wm, Ok) ->
    case (Offs =:= nil orelse Offs =:= []) of
        true -> {values, C, Wm, Ok};
        false ->
            {values, C1, V, Wok} = xct_zc_ctx_word(C, Ids, al_car(Offs), Name, Where),
            xct_zc_ctx_check(
                C1,
                Ids,
                al_cdr(Offs),
                Name,
                Where,
                al_put(Wm, al_car(Offs), V),
                case al_truthy(Ok) of true -> Wok; false -> nil end
            )
    end.

%% True when `fn` is one of the 5 audited `--ct-rt` HW AEAD open wrappers whose HW leaf already discharged the
%% single `--ct-leaf`-audited MAC verdict branch.
% local
% -spec xct_zc_hw_open_owner_p(string()) -> boolean().
xct_zc_hw_open_owner_p(Fn) ->
    ((Fn =:= "rt_zc_aes_gcm_open_k") orelse
        (Fn =:= "rt_zc_aes128_gcm_open_ctx") orelse
        (Fn =:= "rt_zc_aes256_gcm_open_ctx") orelse
        (Fn =:= "rt_zc_cc_aead_hw") orelse
        (Fn =:= "rt_zc_chacha20_poly1305_open_ctx")).

%% Fail-closed `l.alloca` size check for a buffer pointer `pv` accessed for up to `nbytes` bytes: returns error suffix or nil.
% local
% -spec xct_zc_buf_alloca_err(xai_cfg_map(), any(), any(), string(), string()) -> string() | nil.
xct_zc_buf_alloca_err(C, Pv, Nbytes, Role, Name) ->
    Alsz = maps:get("alsz", C, nil),
    case ((Alsz =:= nil orelse Alsz =:= []) orelse al_null(xct_rs(Pv))) of
        true -> nil;
        false ->
            Po = xct_po(Pv),
            Lo = xct_po_lb(Po),
            Hi = xct_po_ub(Po),
            xav_list_fold(
                fun(Acc, Id) -> case (not (Acc =:= nil orelse Acc =:= [])) of
                        true -> Acc;
                        false ->
                            Sz = maps:get(Id, Alsz, nil),
                            case (not is_number(Sz)) of
                                true -> nil;
                                false -> case ((not is_number(Lo)) orelse
                                    (not is_number(Hi)) orelse
                                    (Lo < 0) orelse
                                    (not is_number(Nbytes)) orelse
                                    (Nbytes < 0) orelse
                                    (al_wrap((Hi + Nbytes)) > Sz)) of
                                    true -> (Role ++ " buffer into l.alloca region " ++ Id ++ " (size " ++ al_str(Sz) ++ ") not proven in-bounds in " ++ Name ++ " (fail closed)");
                                    false -> nil
                                end
                            end
                    end end,
                nil,
                maps:keys(xct_rs(Pv))
            )
    end.

%% Exact CT summary for the `--ct-leaf`-audited GCM HW leaves (`rt_aead_aes128_gcm_hw`, `rt_aead_aes256_gcm_hw`) and
%% ChaCha20-Poly1305 HW leaves (`rt_aead_chacha20_avx2`, `rt_aead_chacha20_avx512`) in `--ct-rt` mode only.
%% Requires `ctx` public, attributed, at `po = 0`, every metadata word exact & public, `isdec` known 0 or 1, exact
%% fast-path zero aux slots, attributed and `alloca`-bounded `outp`/`tagp`/`ctx`, joins input taints into `outp`
%% (and `tagp` on seal), returns public 1 on seal, and returns secret `{0, 1}` on open unless explicitly declassified
%% or inside an audited `--ct-rt` HW open wrapper.
% -spec xct_rt_zc_aead_hw(xai_cfg_map(), boolean(), string(), list(), string()) -> any().
xct_rt_zc_aead_hw(C, GcmP, Name, Args, Where) ->
    Ctx = xct_arg(Args, 0),
    C1 = xct_need_pub(C, Ctx, ("ctx pointer passed to " ++ Name), Where),
    CtxOk = case (xct_po(Ctx) =:= 0) of true -> xct_zc_attr_ptr_p(Ctx); false -> nil end,
    CtxSz = case al_truthy(GcmP) of
        true -> 112;
        false -> 88
    end,
    CtxAe = case al_truthy(CtxOk) of
        true -> xct_zc_buf_alloca_err(C1, Ctx, CtxSz, "ctx", Name);
        false -> nil
    end,
    C2 = case (not al_truthy(CtxOk)) of
        true -> xct_viol(C1, (Where ++ ": unattributed or misaligned ctx passed to " ++ Name ++ " (fail closed)"));
        false -> case (not (CtxAe =:= nil orelse CtxAe =:= [])) of
            true -> xct_viol(C1, (Where ++ ": " ++ CtxAe));
            false -> C1
        end
    end,
    Offs = case al_truthy(GcmP) of
        true -> [0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80, 88, 96, 104];
        false -> [0, 8, 16, 24, 32, 40, 48, 56, 64, 72, 80]
    end,
    case ((not al_truthy(CtxOk)) orelse (not (CtxAe =:= nil orelse CtxAe =:= []))) of
        true -> {values, C2, xct_sec()};
        false ->
            {values, C3, Wm, Ok} = xct_zc_ctx_check(C2, xct_base_ids(Ctx), Offs, Name, Where, #{}, true),
            case (not al_truthy(Ok)) of
                true -> {values, C3, xct_sec()};
                false ->
                    Kp = maps:get(0, Wm, nil),
                    Np = maps:get(8, Wm, nil),
                    Ap = maps:get(16, Wm, nil),
                    Inp = maps:get(32, Wm, nil),
                    Ilen = maps:get(40, Wm, nil),
                    Outp = maps:get(48, Wm, nil),
                    Tagp = maps:get(56, Wm, nil),
                    Isdec = maps:get(64, Wm, nil),
                    DecKnown = case al_truthy(xct_known_p(Isdec)) of
                        true ->
                            ((xct_ko(Isdec) =:= 0) orelse (xct_ko(Isdec) =:= 1));
                        false -> nil
                    end,
                    FastOk = case al_truthy(GcmP) of
                        true ->
                            case al_truthy(xct_known_p(maps:get(88, Wm, nil))) of
                                true ->
                                    case (xct_ko(maps:get(88, Wm, nil)) =:= 0) of
                                        true ->
                                            case al_truthy(xct_known_p(maps:get(96, Wm, nil))) of
                                                true ->
                                                    case (xct_ko(maps:get(96, Wm, nil)) =:= 0) of
                                                        true ->
                                                            case al_truthy(xct_known_p(maps:get(104, Wm, nil))) of
                                                                true ->
                                                                    (xct_ko(maps:get(104, Wm, nil)) =:= 0);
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
                        false ->
                            case al_truthy(xct_known_p(maps:get(72, Wm, nil))) of
                                true ->
                                    (xct_ko(maps:get(72, Wm, nil)) =:= 0);
                                false -> nil
                            end
                    end,
                    C4a = case al_truthy(DecKnown) of
                        true -> C3;
                        false ->
                            xct_viol(
                                C3,
                                (Where ++ ": non-constant or out-of-range isdec in ctx passed to " ++ Name ++ " (fail closed)")
                            )
                    end,
                    C4 = case al_truthy(FastOk) of
                        true -> C4a;
                        false ->
                            xct_viol(
                                C4a,
                                (Where ++ ": non-zero auxiliary ctx slot outside exact ZC fast path in " ++ Name ++ " (fail closed)")
                            )
                    end,
                    DstOk = case al_truthy(xct_zc_attr_ptr_p(Outp)) of true -> xct_zc_attr_ptr_p(Tagp); false -> nil end,
                    OutAe = xct_zc_buf_alloca_err(
                        C4,
                        Outp,
                        case al_truthy(xct_known_p(Ilen)) of
                            true -> xct_ko(Ilen);
                            false -> nil
                        end,
                        "out",
                        Name
                    ),
                    TagAe = xct_zc_buf_alloca_err(C4, Tagp, 16, "tag", Name),
                    C5 = case (not al_truthy(DstOk)) of
                        true -> xct_viol(
                            C4,
                            (Where ++ ": unattributed out/tag pointer in ctx passed to " ++ Name ++ " (fail closed)")
                        );
                        false -> case (not (OutAe =:= nil orelse OutAe =:= [])) of
                            true -> xct_viol(C4, (Where ++ ": " ++ OutAe));
                            false -> case (not (TagAe =:= nil orelse TagAe =:= [])) of
                                true -> xct_viol(C4, (Where ++ ": " ++ TagAe));
                                false -> C4
                            end
                        end
                    end,
                    InIds = (xct_base_ids(Kp) ++ (xct_base_ids(Np) ++ (xct_base_ids(Ap) ++ (xct_base_ids(Inp) ++ xct_base_ids(Tagp))))),
                    {values, Cs, _Cfx} = xct_rg_read_loop(C5, InIds, nil, nil, true),
                    C6 = xct_rg_write_loop(C5, xct_base_ids(Outp), nil, Cs, nil),
                    OpenOnly = case al_truthy(DecKnown) of true -> (xct_ko(Isdec) =:= 1); false -> nil end,
                    C7 = case al_truthy(OpenOnly) of
                        true -> C6;
                        false -> xct_rg_write_loop(C6, xct_base_ids(Tagp), nil, Cs, nil)
                    end,
                    Fn = maps:get("fn", C, nil),
                    PubOpen = case al_truthy(OpenOnly) of
                        true ->
                            case xct_declass_p(C, Fn) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case al_truthy(maps:get("rt-mode", C, nil)) of
                                        true ->
                                            xct_zc_hw_open_owner_p(Fn);
                                        false -> nil
                                    end
                            end;
                        false -> nil
                    end,
                    Ret = case (al_truthy(DecKnown) andalso (xct_ko(Isdec) =:= 0)) of
                        true -> xct_const(1);
                        false -> case al_truthy(PubOpen) of
                            true -> xct_mk(nil, 65534, 0, true, true, nil, nil);
                            false -> xct_mk(true, 65534, 0, true, true, nil, nil)
                        end
                    end,
                    {values, C7, Ret}
            end
    end.

%% Exact CT summary for `--ct-leaf`-audited void leaf `rt_sha256_blocks_shani(st, blk, nblks)` (`--ct-rt` only):
%% requires all 3 args public, `st` attributed and `alloca`-bounded; joins `st` + `blk` taints into `st`.
%% Returns `(xct-sec)` because the void leaf leaves `rax`/`x0` unmodified (preventing laundering and branch pruning).
% -spec xct_rt_zc_shani(xai_cfg_map(), string(), list(), string()) -> any().
xct_rt_zc_shani(C, Name, Args, Where) ->
    St = xct_arg(Args, 0),
    Blk = xct_arg(Args, 1),
    Nblks = xct_arg(Args, 2),
    C1 = xct_need_pub(
        xct_need_pub(
            xct_need_pub(C, St, ("state pointer passed to " ++ Name), Where),
            Blk,
            ("block pointer passed to " ++ Name),
            Where
        ),
        Nblks,
        ("block count passed to " ++ Name),
        Where
    ),
    StOk = xct_zc_attr_ptr_p(St),
    StAe = case al_truthy(StOk) of
        true -> xct_zc_buf_alloca_err(C1, St, 32, "state", Name);
        false -> nil
    end,
    BlkAe = xct_zc_buf_alloca_err(
        C1,
        Blk,
        case al_truthy(xct_known_p(Nblks)) of
            true -> al_wrap((xct_ko(Nblks) * 64));
            false -> nil
        end,
        "block",
        Name
    ),
    C2 = case (not al_truthy(StOk)) of
        true -> xct_viol(C1, (Where ++ ": unattributed state pointer passed to " ++ Name ++ " (fail closed)"));
        false -> case (not (StAe =:= nil orelse StAe =:= [])) of
            true -> xct_viol(C1, (Where ++ ": " ++ StAe));
            false -> case (not (BlkAe =:= nil orelse BlkAe =:= [])) of
                true -> xct_viol(C1, (Where ++ ": " ++ BlkAe));
                false -> C1
            end
        end
    end,
    {values, Cs, _Cfx} = xct_rg_read_loop(C2, (xct_base_ids(St) ++ xct_base_ids(Blk)), nil, nil, true),
    {values, xct_rg_write_loop(C2, xct_base_ids(St), nil, Cs, nil), xct_sec()}.

%% Conservatively record an arbitrary raw-pointer secret write from `rt_ffi_zc_*`: kills every field-tracked
%% slot and taints every non-TCB heap/global/borrowed-buffer region in `c["store"]` without poisoning `TCB[504]`
%% stack guards or `TCB[512..]` extra-argument spill words.
% local
% -spec xct_zc_ffi_taint_mem(xai_cfg_map()) -> xai_cfg_map().
xct_zc_ffi_taint_mem(C) ->
    C1 = xav_list_fold(fun(Acc, Id) -> xct_fld_kill(Acc, Id) end, C, maps:keys(maps:get("fld", C, nil))),
    xav_list_fold(
        fun(Acc_1, Id_1) -> case (Id_1 =:= "tcb") of
                true -> Acc_1;
                false -> xct_rg_put(xct_mark_dhdr(Acc_1, Id_1), Id_1, true, true, nil, "obj")
            end end,
        C1,
        maps:keys(maps:get("store", C1, nil))
    ).

%% Exact CT summary for the 8 boxed `!ffi` zero-copy crypto builtins (`rt_ffi_zc_*`):
%% requires all 4 / 6 / 12 boxed `(ptr, len)` arguments public (never secret pointers or secret lengths), conservatively
%% applies an unattributed secret memory write over all non-TCB heap/global/buffer regions (killing all `fld` slots),
%% and returns a secret fixnum on `*_open` unless explicitly `--ct-declassify`'d.
% -spec xct_rt_zc_ffi(xai_cfg_map(), string(), list(), string()) -> any().
xct_rt_zc_ffi(C, Name, Args, Where) ->
    N = case (Name =:= "rt_ffi_zc_sha256") of
        true -> 4;
        false -> case (Name =:= "rt_ffi_zc_hmac_sha256") of
            true -> 6;
            false -> 12
        end
    end,
    C1 = case (xav_list_len(Args) < N) of
        true -> xct_viol(C, (Where ++ ": missing arguments to " ++ Name ++ " (fail closed)"));
        false -> xct_rt_zc_ffi_chk(C, Args, 0, N, Name, Where)
    end,
    C2 = xct_zc_ffi_taint_mem(C1),
    OpenP = xav_str_ends_with_p(Name, "_open"),
    SecRet = case al_truthy(OpenP) of
        true ->
            (not al_truthy(xct_declass_p(C, maps:get("fn", C, nil))));
        false -> nil
    end,
    {values, C2, xct_fixnum_av(SecRet)}.

%% Check that boxed arguments `i..n-1` of `rt_ffi_zc_*` are public values carrying no secret pointer targets.
% local
% -spec xct_rt_zc_ffi_chk(xai_cfg_map(), list(), integer(), integer(), string(), string()) -> xai_cfg_map().
xct_rt_zc_ffi_chk(C, Args, I, N, Name, Where) ->
    case (I >= N) of
        true -> C;
        false ->
            V = xct_arg(Args, I),
            C1 = xct_need_pub(C, V, ("argument #" ++ al_str(I) ++ " passed to " ++ Name), Where),
            C2 = case ((not al_null(xct_rs(V))) andalso al_truthy(xct_reach_secret_p(C1, V))) of
                true ->
                    xct_viol(
                        C1,
                        (Where ++ ": argument #" ++ al_str(I) ++ " reaching secret heap data passed to " ++ Name ++ " (fail closed)")
                    );
                false -> C1
            end,
            xct_rt_zc_ffi_chk(C2, Args, al_wrap((I + 1)), N, Name, Where)
    end.

%% Number of extra arguments spilled to TCB `[512 + 8*k]` for a runtime helper on `arch` ("x64": >6, "a64": >8).
% -spec xcb_rt_extra_arg_n(string(), string()) -> integer().
xcb_rt_extra_arg_n(Name, Arch) ->
    Kind = xct_rt_kind(Name),
    Nreg = xcb_nreg(Arch),
    case (Kind =:= "sslot-quic-seal") of
        true -> case (Nreg < 8) of
            true -> al_wrap((8 - Nreg));
            false -> 0
        end;
        false -> case ((Kind =:= "argon2-fill") orelse
            (Kind =:= "sslot-seal-into") orelse
            (Kind =:= "sslot-open-into") orelse
            (Kind =:= "sslot-quic-open")) of
            true -> case (Nreg < 7) of
                true -> al_wrap((7 - Nreg));
                false -> 0
            end;
            false -> case (Kind =:= "zc-ffi-aead") of
                true -> al_wrap((12 - Nreg));
                false -> 0
            end
        end
    end.

%% Load `k` extra arguments from TCB `[512 + 8*i]` (`i = 0..k-1`), appending them onto `acc`: `(values c args)`.
% -spec xcb_rt_load_extra(xai_cfg_map(), any(), integer(), integer(), string(), list()) -> any().
xcb_rt_load_extra(C, St, I, K, Where, Acc) ->
    case (I >= K) of
        true -> {values, C, xav_append_fast(Acc, nil)};
        false ->
            {values, C1, V} = xcb_tc_path_load(C, St, al_wrap((512 + al_wrap((8 * I)))), Where),
            xcb_rt_load_extra(C1, St, al_wrap((I + 1)), K, Where, xav_append_fast(Acc, [V]))
    end.

%% Scan AIR-L function form `f` for all `(l.alloca (i N))` sizes (16-byte aligned), in block/instruction order.
% local
% -spec xcb_scan_alloca_blks(any(), any()) -> list().
xcb_scan_alloca_blks(Bs, Acc) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4)) of
                true -> xcb_scan_alloca_blks(al_cdr(Bs), xcb_scan_alloca_insts(al_cdr(al_cdr(al_cdr(B))), Acc));
                false -> xcb_scan_alloca_blks(al_cdr(Bs), Acc)
            end
    end.

%% Scan one block's forms for `l.alloca (i N)` instructions, consing 16-byte aligned sizes onto `acc`.
% local
% -spec xcb_scan_alloca_insts(any(), any()) -> list().
xcb_scan_alloca_insts(Forms, Acc) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Acc;
        false ->
            {values, Ok, P, _Err} = xav_air_parse_inst(al_car(Forms)),
            case (al_truthy(Ok) andalso (al_nth(1, P) =:= "l.alloca") andalso al_pairp(al_nth(2, P))) of
                true ->
                    N = xct_imm(al_car(al_nth(2, P))),
                    case ((not (N =:= nil orelse N =:= [])) andalso (N > 0)) of
                        true -> xcb_scan_alloca_insts(al_cdr(Forms), al_cons((al_wrap((N + 15)) band -16), Acc));
                        false -> xcb_scan_alloca_insts(al_cdr(Forms), Acc)
                    end;
                false -> xcb_scan_alloca_insts(al_cdr(Forms), Acc)
            end
    end.

%% Scan AIR-L blocks for the maximum call argument count (to compute exact Tier-2 outgoing stack area `t2-out`).
% local
% -spec xcb_scan_max_call_blks(any(), integer()) -> integer().
xcb_scan_max_call_blks(Bs, Mx) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> Mx;
        false ->
            B = al_car(Bs),
            case ((is_list(B) andalso B =/= []) andalso
                (xav_air_id(al_car(B)) =:= "block") andalso
                (xav_list_len(B) >= 4)) of
                true -> xcb_scan_max_call_blks(al_cdr(Bs), xcb_scan_max_call_insts(al_cdr(al_cdr(al_cdr(B))), Mx));
                false -> xcb_scan_max_call_blks(al_cdr(Bs), Mx)
            end
    end.

%% Scan one AIR-L block's instructions for maximum call argument count.
% local
% -spec xcb_scan_max_call_insts(any(), integer()) -> integer().
xcb_scan_max_call_insts(Forms, Mx) ->
    case (not (is_list(Forms) andalso Forms =/= [])) of
        true -> Mx;
        false ->
            {values, Ok, P, _Err} = xav_air_parse_inst(al_car(Forms)),
            Op = case al_truthy(Ok) of
                true -> al_nth(1, P);
                false -> ""
            end,
            Na = case ((Op =:= "call") orelse
                (Op =:= "call.rt") orelse
                (Op =:= "call.dir") orelse
                (Op =:= "call.ind") orelse
                (Op =:= "tailcall") orelse
                (Op =:= "tailcall.dir")) of
                true -> al_wrap((xav_list_len(al_nth(2, P)) - 1));
                false -> 0
            end,
            xcb_scan_max_call_insts(
                al_cdr(Forms),
                case (Na > Mx) of
                    true -> Na;
                    false -> Mx
                end
            )
    end.

%% Verify the MIR function prologue's actual stack-pointer reservation below `fp`, returning exact byte size or -1.
% local
% -spec xcb_prol_frame_sz(any(), boolean()) -> integer().
xcb_prol_frame_sz(Iv, A64P) ->
    N = al_len(Iv),
    case al_truthy(A64P) of
        true -> case ((N >= 3) andalso
            al_pairp(al_at(Iv, 1)) andalso
            (al_car(al_at(Iv, 1)) =:= 'stp-pre') andalso
            (al_nth(1, al_at(Iv, 1)) =:= 29) andalso
            (al_nth(2, al_at(Iv, 1)) =:= 30) andalso
            al_pairp(al_at(Iv, 2)) andalso
            (al_car(al_at(Iv, 2)) =:= 'mov-rr') andalso
            (al_nth(1, al_at(Iv, 2)) =:= 29) andalso
            (al_nth(2, al_at(Iv, 2)) =:= 31)) of
            true -> xcb_prol_a64_loop(Iv, 3, N, 0);
            false -> -1
        end;
        false -> case ((N >= 3) andalso
            al_pairp(al_at(Iv, 1)) andalso
            (al_nth(0, al_at(Iv, 1)) =:= 18) andalso
            (al_nth(1, al_at(Iv, 1)) =:= 5) andalso
            al_pairp(al_at(Iv, 2)) andalso
            (al_nth(0, al_at(Iv, 2)) =:= 1) andalso
            (al_nth(1, al_at(Iv, 2)) =:= 5) andalso
            (al_nth(2, al_at(Iv, 2)) =:= 4)) of
            true -> xcb_prol_x64_loop(Iv, 3, N, 0);
            false -> -1
        end
    end.

%% Accumulate x86-64 prologue `push imm` (`op 20`) / `sub rsp, k` (`op 12`) reservation after `mov rbp, rsp`.
% local
% -spec xcb_prol_x64_loop(any(), integer(), integer(), integer()) -> integer().
xcb_prol_x64_loop(Iv, I, N, Acc) ->
    case ((I >= N) orelse (I > 8)) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_nth(0, Ins) =:= 20) andalso
                (xav_list_len(Ins) =:= 2)) of
                true -> xcb_prol_x64_loop(Iv, al_wrap((I + 1)), N, al_wrap((Acc + 8)));
                false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                    (al_nth(0, Ins) =:= 12) andalso
                    (xav_list_len(Ins) =:= 3) andalso
                    (al_nth(1, Ins) =:= 4) andalso
                    is_number(al_nth(2, Ins)) andalso
                    (al_nth(2, Ins) >= 0)) of
                    true -> xcb_prol_x64_loop(Iv, al_wrap((I + 1)), N, al_wrap((Acc + al_nth(2, Ins))));
                    false -> Acc
                end
            end
    end.

%% Accumulate AArch64 prologue `sub-i`/`sub-i12 sp, sp, k` reservation after `mov x29, sp`.
% local
% -spec xcb_prol_a64_loop(any(), integer(), integer(), integer()) -> integer().
xcb_prol_a64_loop(Iv, I, N, Acc) ->
    case ((I >= N) orelse (I > 8)) of
        true -> Acc;
        false ->
            Ins = al_at(Iv, I),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 'sub-i') andalso
                (xav_list_len(Ins) =:= 4) andalso
                (al_nth(1, Ins) =:= 31) andalso
                (al_nth(2, Ins) =:= 31) andalso
                is_number(al_nth(3, Ins)) andalso
                (al_nth(3, Ins) >= 0)) of
                true -> xcb_prol_a64_loop(Iv, al_wrap((I + 1)), N, al_wrap((Acc + al_nth(3, Ins))));
                false -> case ((is_list(Ins) andalso Ins =/= []) andalso
                    (al_car(Ins) =:= 'sub-i12') andalso
                    (xav_list_len(Ins) =:= 4) andalso
                    (al_nth(1, Ins) =:= 31) andalso
                    (al_nth(2, Ins) =:= 31) andalso
                    is_number(al_nth(3, Ins)) andalso
                    (al_nth(3, Ins) >= 0)) of
                    true -> xcb_prol_a64_loop(Iv, al_wrap((I + 1)), N, al_wrap((Acc + al_wrap((al_nth(3, Ins) * 4096)))));
                    false -> Acc
                end
            end
    end.

%% Build per-function `l.alloca` map `entry_sp_off -> size` and `altop` boundary for `--ct-rt` MIR function `lbl`:
%% verifies the MIR prologue's actual stack reservation equals `tot` and accounts for Tier-2 outgoing stack args.
%% Returns `(values almap altop)` (both nil on mismatch, when `rt-mode` is off, or when the function has no `l.alloca`).
% -spec xcb_build_alloca_map(xai_cfg_map(), string(), integer(), any()) -> any().
xcb_build_alloca_map(C, Lbl, Tot, Iv) ->
    case (not al_truthy(maps:get("rt-mode", C, nil))) of
        true -> {values, nil, nil};
        false ->
            Fname = al_map_get_or(maps:get("mnames", C, nil), Lbl, Lbl),
            Afn = maps:get(Fname, maps:get("afns", C, nil), nil),
            Sizes = case ((is_list(Afn) andalso Afn =/= []) andalso (xav_list_len(Afn) >= 4)) of
                true -> xcb_scan_alloca_blks(al_cdr(al_cdr(al_cdr(Afn))), nil);
                false -> nil
            end,
            case (Sizes =:= nil orelse Sizes =:= []) of
                true -> {values, nil, nil};
                false ->
                    A64P = (maps:get("arch", C, nil) =:= "a64"),
                    Prol = xcb_prol_frame_sz(Iv, A64P),
                    case ((Tot =< 0) orelse (not (Prol =:= Tot))) of
                        true -> {values, nil, nil};
                        false ->
                            FpOff = case al_truthy(A64P) of
                                true -> -16;
                                false -> -8
                            end,
                            Nreg = case al_truthy(A64P) of
                                true -> 8;
                                false -> 6
                            end,
                            Mxa = xcb_scan_max_call_blks(al_cdr(al_cdr(al_cdr(Afn))), 0),
                            Extra = case (Mxa > Nreg) of
                                true -> al_wrap((Mxa - Nreg));
                                false -> 0
                            end,
                            T2Out = case (Extra > 0) of
                                true -> (al_wrap((al_wrap((Extra * 8)) + 15)) band -16);
                                false -> 0
                            end,
                            Base = al_wrap((FpOff - al_wrap((Tot - T2Out)))),
                            case (T2Out > Tot) of
                                true -> {values, nil, nil};
                                false -> xcb_build_alloca_loop(Sizes, Base, FpOff, #{})
                            end
                    end
            end
    end.

%% Accumulate `(lo -> size)` entries from `cur` upward; fails closed (`nil`) if allocas would exceed `fp-off`.
% local
% -spec xcb_build_alloca_loop(list(), integer(), integer(), xct_amap()) -> any().
xcb_build_alloca_loop(Sizes, Cur, FpOff, M) ->
    case (Sizes =:= nil orelse Sizes =:= []) of
        true ->
            case (Cur =< FpOff) of
                true -> {values, M, Cur};
                false -> {values, nil, nil}
            end;
        false ->
            Sz = al_car(Sizes),
            xcb_build_alloca_loop(al_cdr(Sizes), al_wrap((Cur + Sz)), FpOff, al_put(M, Cur, Sz))
    end.

%% Check whether computing `so + disp` into a non-SP register in `--ct-rt` mode materializes an exact `l.alloca`
%% buffer base from `c["almap"]`: returns `(values c av)` when matched, else `(values c nil)`.
% -spec xcb_try_alloca_mat(xai_cfg_map(), any(), integer()) -> any().
xcb_try_alloca_mat(C, Base, Disp) ->
    Almap = maps:get("almap", C, nil),
    So = xct_so(Base),
    case ((Almap =:= nil orelse Almap =:= []) orelse (So =:= nil orelse So =:= [])) of
        true -> {values, C, nil};
        false ->
            Eff = xcb_fx_add(So, Disp),
            Sz = case (Eff =:= nil orelse Eff =:= []) of
                true -> nil;
                false -> maps:get(Eff, Almap, nil)
            end,
            case (Sz =:= nil orelse Sz =:= []) of
                true -> {values, C, nil};
                false ->
                    Id = ("al:" ++ maps:get("fn", C, nil) ++ "@" ++ al_str(Eff)),
                    C1 = xct_fld_init(xct_rg_put(C, Id, true, true, nil, "obj"), Id, #{}),
                    C2 = al_put(C1, "alsz", al_put(al_map_get_or(C1, "alsz", #{}), Id, Sz)),
                    {values, C2, xct_with_po(xct_mk(nil, 0, 0, nil, nil, al_put(#{}, Id, true), nil), 0)}
            end
    end.

%% Sound bounds check on an access `[ab + disp (+ ix*sc)]` of width `w` when `ids` includes any `al:...` region.
%% Evaluates raw `raw-orel` (before `xct-orel-w`) and indexed offsets: returns `(values oerr widen-p)` where `oerr`
%% flags a provably out-of-bounds constant access and `widen-p` flags an unproved dynamic/indexed access that must
%% conservatively widen across all `al:...` regions and active stack slots.
% -spec xcb_alloca_access_check(xai_cfg_map(), xai_str_list(), any(), integer(), any(), integer(), integer(), any(), integer()) -> any().
xcb_alloca_access_check(C, Ids, Ab, Ix, Ixv, Sc, Disp, RawOrel, W) ->
    Alsz = maps:get("alsz", C, nil),
    case ((Alsz =:= nil orelse Alsz =:= []) orelse
        (not al_truthy(xav_list_any_p(fun(Id) -> maps:is_key(Id, Alsz) end, Ids)))) of
        true -> {values, nil, nil};
        false ->
            Po = xct_po(Ab),
            ExactOff = case ((Ix < 0) andalso is_number(RawOrel)) of
                true -> RawOrel;
                false -> case ((Ix >= 0) andalso
                    is_number(Po) andalso
                    (not (Ixv =:= nil orelse Ixv =:= [])) andalso
                    al_truthy(xct_known_p(Ixv))) of
                    true -> K = xct_ko(Ixv),
                    P1 = xcb_fx_add(Po, Disp),
                    case ((P1 =:= nil orelse P1 =:= []) orelse (K < 0) orelse (K > 67108864)) of
                        true -> nil;
                        false -> xcb_fx_add(P1, al_wrap((K * Sc)))
                    end;
                    false -> nil
                end
            end,
            BndHi = case (not (ExactOff =:= nil orelse ExactOff =:= [])) of
                true -> nil;
                false -> case ((Ix < 0) andalso
                    (is_list(RawOrel) andalso RawOrel =/= []) andalso
                    is_number(al_cdr(RawOrel)) andalso
                    (al_car(RawOrel) >= 0)) of
                    true -> xcb_fx_add(al_cdr(RawOrel), W);
                    false -> case ((Ix >= 0) andalso
                        is_number(xct_po_lb(Po)) andalso
                        is_number(xct_po_ub(Po)) andalso
                        (not (Ixv =:= nil orelse Ixv =:= [])) andalso
                        al_truthy(xct_nn(Ixv)) andalso
                        is_number(xct_max_of(Ixv)) andalso
                        (xct_max_of(Ixv) =< 67108864)) of
                        true -> Lo1 = xcb_fx_add(xct_po_lb(Po), Disp),
                        Hi1 = xcb_fx_add(xct_po_ub(Po), Disp),
                        case ((not (Lo1 =:= nil orelse Lo1 =:= [])) andalso
                            (Lo1 >= 0) andalso
                            (not (Hi1 =:= nil orelse Hi1 =:= []))) of
                            true -> xcb_fx_add(Hi1, al_wrap((al_wrap((xct_max_of(Ixv) * Sc)) + W)));
                            false -> nil
                        end;
                        false -> nil
                    end
                end
            end,
            xcb_alloca_chk_ids(Alsz, Ids, ExactOff, BndHi, W, nil, nil)
    end.

%% Fold helper for `xcb-alloca-access-check` over `ids`: `(values oerr widen-p)`.
% local
% -spec xcb_alloca_chk_ids(any(), xai_str_list(), any(), any(), integer(), any(), boolean()) -> any().
xcb_alloca_chk_ids(Alsz, Ids, ExactOff, BndHi, W, Oerr, Widen) ->
    case (Ids =:= nil orelse Ids =:= []) of
        true -> {values, Oerr, Widen};
        false ->
            Id = al_car(Ids),
            Sz = maps:get(Id, Alsz, nil),
            case (not is_number(Sz)) of
                true -> xcb_alloca_chk_ids(Alsz, al_cdr(Ids), ExactOff, BndHi, W, Oerr, Widen);
                false -> case is_number(ExactOff) of
                    true -> case ((ExactOff < 0) orelse (al_wrap((ExactOff + W)) > Sz)) of
                        true -> {values, ("out-of-bounds access [" ++ al_str(ExactOff) ++ ".." ++ al_str(al_wrap((ExactOff + W))) ++ ") on l.alloca region " ++ Id ++ " (size " ++ al_str(Sz) ++ ") (fail closed)"), true};
                        false -> xcb_alloca_chk_ids(Alsz, al_cdr(Ids), ExactOff, BndHi, W, Oerr, Widen)
                    end;
                    false -> case (is_number(BndHi) andalso (BndHi =< Sz)) of
                        true -> xcb_alloca_chk_ids(Alsz, al_cdr(Ids), ExactOff, BndHi, W, Oerr, Widen);
                        false -> xcb_alloca_chk_ids(Alsz, al_cdr(Ids), ExactOff, BndHi, W, Oerr, true)
                    end
                end
            end
    end.

%% Return all `al:...` region ids in `c["alsz"]` appended onto `ids` (for conservative dynamic-offset widening).
% -spec xcb_alloca_all_ids(xai_cfg_map(), xai_str_list()) -> xai_str_list().
xcb_alloca_all_ids(C, Ids) ->
    Alsz = maps:get("alsz", C, nil),
    case (Alsz =:= nil orelse Alsz =:= []) of
        true -> Ids;
        false -> (maps:keys(Alsz) ++ Ids)
    end.

%% True when any tracked active stack slot in `st` holds a secret value (used when widening an unproved dynamic `al:` load).
% -spec xcb_any_stack_sec_p(any()) -> boolean().
xcb_any_stack_sec_p(St) ->
    xav_list_any_p(fun(A) -> xct_s(maps:get(A, al_at(St, 2), nil)) end, maps:keys(al_at(St, 2))).

%% Fail-closed disjointness check on a direct stack access `[off, off + w)` in a function with `l.alloca` buffers.
% -spec xcb_alloca_spill_err(xai_cfg_map(), integer(), integer()) -> string() | nil.
xcb_alloca_spill_err(C, Off, W) ->
    Altop = maps:get("altop", C, nil),
    case (is_number(Altop) andalso (Off < Altop)) of
        true -> ("direct stack spill [" ++ al_str(Off) ++ ".." ++ al_str(al_wrap((Off + W))) ++ ") overlaps l.alloca area below " ++ al_str(Altop) ++ " (fail closed)");
        false -> nil
    end.

%% Level B x86-64 MIR transfer for opcodes 54 (`rep movsb`), 55 (`rep movsq`), and 73 (`lock xchg [b+disp], r`).
% -spec xcb_step_zc_ops(xai_cfg_map(), any(), any(), integer()) -> any().
xcb_step_zc_ops(C, St, Ins, Idx) ->
    Op = al_nth(0, Ins),
    Al = xav_list_len(Ins),
    case ((Op =:= 54) orelse (Op =:= 55)) of
        true -> case (not (Al =:= 1)) of
            true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": malformed rep movs arity (fail closed)")), St, 3, nil};
            false ->
                Dv = xcb_reg(St, 7),
                Sv = xcb_reg(St, 6),
                Cv = xcb_reg(St, 1),
                Step = case (Op =:= 55) of
                    true -> 8;
                    false -> 1
                end,
                Nbytes = case al_truthy(xct_known_p(Cv)) of
                    true -> al_wrap((xct_ko(Cv) * Step));
                    false -> case (al_truthy(xct_nn(Cv)) andalso is_number(xct_max_of(Cv)) andalso (xct_max_of(Cv) =< 67108864)) of
                        true -> al_wrap((xct_max_of(Cv) * Step));
                        false -> nil
                    end
                end,
                Where = xcb_where(C, Idx),
                C1 = xct_need_pub(
                    xct_need_pub(
                        xct_need_pub(C, Dv, "destination pointer in rep movs", Where),
                        Sv,
                        "source pointer in rep movs",
                        Where
                    ),
                    Cv,
                    "count in rep movs",
                    Where
                ),
                TcHit = case xca_tc_p(Dv) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xca_tc_p(Sv)
                end,
                DAe = xct_zc_buf_alloca_err(C1, Dv, Nbytes, "destination", "rep movs"),
                SAe = xct_zc_buf_alloca_err(C1, Sv, Nbytes, "source", "rep movs"),
                C2 = case al_truthy(TcHit) of
                    true -> xct_viol(C1, (Where ++ ": rep movs through TCB pointer (fail closed)"));
                    false -> case (not al_null(xct_so(Dv))) of
                        true -> xct_viol(C1, (Where ++ ": rep movs into unpartitioned stack frame (fail closed)"));
                        false -> case (not al_null(xct_so(Sv))) of
                            true -> xct_viol(C1, (Where ++ ": rep movs from unpartitioned stack frame (fail closed)"));
                            false -> case (not (DAe =:= nil orelse DAe =:= [])) of
                                true -> xct_viol(C1, (Where ++ ": " ++ DAe));
                                false -> case (not (SAe =:= nil orelse SAe =:= [])) of
                                    true -> xct_viol(C1, (Where ++ ": " ++ SAe));
                                    false -> C1
                                end
                            end
                        end
                    end
                end,
                {values, Rs0, _Rfx} = xct_rg_read_loop(
                    C2,
                    case (SAe =:= nil orelse SAe =:= []) of
                        true -> xct_base_ids(Sv);
                        false -> xcb_alloca_all_ids(C2, xct_base_ids(Sv))
                    end,
                    nil,
                    nil,
                    true
                ),
                Rs = case Rs0 of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (not (SAe =:= nil orelse SAe =:= [])) of true -> xcb_any_stack_sec_p(St); false -> nil end
                end,
                Dids0 = xct_base_ids(Dv),
                UnkD = case TcHit of
                    AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                    _ ->
                        case (not (DAe =:= nil orelse DAe =:= [])) of
                            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                            _ ->
                                xav_list_any_p(fun(Id) -> (Id =:= "unk") end, Dids0)
                        end
                end,
                Dids = case (not (DAe =:= nil orelse DAe =:= [])) of
                    true -> al_cons("unk", xcb_alloca_all_ids(C2, Dids0));
                    false -> case al_truthy(TcHit) of
                        true -> al_cons("unk", Dids0);
                        false -> Dids0
                    end
                end,
                C3 = xct_rg_write_loop(C2, Dids, nil, Rs, nil),
                Ndv = xct_mk(xct_s(Dv), 0, 0, nil, nil, xct_mem_rs(Dv), nil),
                Nsv = xct_mk(xct_s(Sv), 0, 0, nil, nil, xct_mem_rs(Sv), nil),
                St1 = xcb_set(xcb_set(xcb_set(St, 1, xct_const(0)), 7, Ndv), 6, Nsv),
                case al_truthy(UnkD) of
                    true ->
                        {values, C4, St4} = xcb_unk_store(C3, St1, xct_mk(Rs, 0, 0, nil, nil, xct_unk_rs(), nil)),
                        {values, C4, St4, 0, nil};
                    false -> {values, C3, St1, 0, nil}
                end
        end;
        false -> case (Op =:= 73) of
            true -> case (not ((Al =:= 4) andalso
                al_truthy(xav_reg_ok_p(al_nth(1, Ins))) andalso
                al_truthy(xav_i32_ok_p(al_nth(2, Ins))) andalso
                al_truthy(xav_reg_ok_p(al_nth(3, Ins))))) of
                true -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": invalid operand in lock xchg (fail closed)")), St, 3, nil};
                false ->
                    B = al_nth(1, Ins),
                    Disp = al_nth(2, Ins),
                    R = al_nth(3, Ins),
                    {values, C1_1, Old} = xcb_load(C, St, B, -1, Disp, 8, nil, Idx),
                    {values, C2_1, St2} = xcb_store(C1_1, St, B, -1, Disp, 8, xcb_reg(St, R), Idx),
                    {values, C2_1, xcb_set_vn(St2, R, Old, xcb_fresh(Idx)), 0, nil}
            end;
            false -> {values, xct_viol(C, (xcb_where(C, Idx) ++ ": unmodeled MIR opcode " ++ al_str(Op) ++ " (fail closed)")), St, 3, nil}
        end
    end.

%% Level B external C probe call (`getenv`, `getauxval`) in `--ct-rt` mode only (x86-64 / AArch64): `(values c st-or-nil)`.
% -spec xcb_rt_ext_call(xai_cfg_map(), any(), string(), integer(), boolean()) -> any().
xcb_rt_ext_call(C, St, Name, Idx, A64P) ->
    Where = xcb_where(C, Idx),
    Args = case al_truthy(A64P) of
        true -> xca_arg_avs(St);
        false -> xcb_arg_avs(St)
    end,
    {values, C2, R, Handled} = xct_rt_ext_probe_apply(C, Name, Args, Where),
    case (not al_truthy(Handled)) of
        true -> {values, C2, nil};
        false -> case al_truthy(A64P) of
            true -> {values, C2, xcb_drop_sv(
    xcb_kill_below_sp(
        xcb_drop_tc_words(xcb_set_flags(xcb_set(xcb_set(xca_clobber(St, 0), 0, R), 30, xct_pub()), true, nil)),
        xca_sp(St)
    )
)};
            false -> St2 = xcb_clobber(xcb_clobber(xcb_drop_tc_words(St), 4039, 0, 0), 65535, 16, 0),
            {values, C2, xcb_drop_sv(xcb_kill_below_sp(xcb_set_flags(xcb_set(St2, 0, R), true, nil), xcb_sp(St2)))}
        end
    end.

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

