% [Alien pure view (erlang) | 173 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_a64_csp_noreturn_p/1, xav_a64_csp_pro_p/4, xav_a64_csp_pro_end/5, xav_a64_csp_frame/1, xav_a64_csp_prep/3, xav_a64_csp_prep_form/4, xav_a64_csp_strict_tbls/1, xav_a64_csp_raw_lmod/1, xav_a64_csp_legacy_tbls/1, xav_a64_csp_legacy_p/1, xav_a64_csp_air_fn/1, xav_a64_csp_live_across/4, xav_a64_csp_air_sp/2, xav_a64_csp_eligible_p/4, xav_a64_gc_rt_fix_ret_p/1, xav_a64_gc_mv_call_fix/4, xav_a64_sa_str_len_ld_p/9, xav_a64_gc_andbm_t7_mask/4, xav_a64_gc_orrm_kill/3, xav_a64_gc_om_inter/4, xav_a64_gc_om_call_keep/3, xav_a64_gc_cset_om/4, xav_a64_gc_refine_slot_pfix/2, xav_a64_gc_bcond_slot_pfix/3, xav_a64_gc_andbm_slot_om/6, xav_a64_gc_cmp_slot_om/4, xav_a64_sa_str_pay_ld_p/6, xav_a64_sa_bc_str_read_p/5, xav_a64_gc_bm0_fix_p/2, xav_a64_gc_fxv_addr_p/3, xav_a64_gc_fxv_flag_om/3, xav_a64_gc_fxv_bcond/3, xav_a64_nzcv_cc_eval/2]).

%% Symbol or string name of evidence head `x` ("" for anything else).
% local
% -spec xav_a64_csp_head(any()) -> string().
xav_a64_csp_head(X) ->
    case (is_list(X) andalso X =/= []) of
        true ->
            H = al_car(X),
            case (is_atom(H) orelse is_list(H)) of
                true -> al_str(H);
                false -> ""
            end;
        false -> ""
    end.

%% Name of an atom (symbol or string), else "".
% local
% -spec xav_a64_csp_atom(any()) -> string().
xav_a64_csp_atom(X) ->
    case (is_atom(X) orelse is_list(X)) of
        true -> al_str(X);
        false -> ""
    end.

%% The unique `(csp-v1 ...)` section of evidence sections `secs`, or a diagnostic string (unknown or duplicate section).
% local
% -spec xav_a64_csp_find_sec(any(), any()) -> any().
xav_a64_csp_find_sec(Secs, Found) ->
    case (Secs =:= nil orelse Secs =:= []) of
        true -> case (Found =:= nil orelse Found =:= []) of
            true -> "evidence lacks its (csp-v1 ...) section";
            false -> Found
        end;
        false -> case (not (is_list(Secs) andalso Secs =/= [])) of
            true -> "malformed evidence section list";
            false -> case (xav_a64_csp_head(al_car(Secs)) =:= "csp-v1") of
                true -> case (Found =:= nil orelse Found =:= []) of
                    true -> xav_a64_csp_find_sec(al_cdr(Secs), al_car(Secs));
                    false -> "duplicate (csp-v1 ...) evidence section"
                end;
                false -> case al_truthy(begin
                    H = xav_a64_csp_head(al_car(Secs)),
                    ((H =:= "tier2-v1") orelse (H =:= "air-fn") orelse (H =:= "rodata"))
                end) of
                    true -> xav_a64_csp_find_sec(al_cdr(Secs), Found);
                    false -> ("unknown evidence section: " ++ xav_a64_csp_head(al_car(Secs)))
                end
            end
        end
    end.

%% Canonical path name of an imap / def / origin path form: "main", "fast", "slow", "rt-cold", "dup" (`(dup K)`, the
%% K-th duplicate of an instruction's hot code a pass copied, K >= 1) or "pro" (`(pro)`, a shrink-wrapped frame push
%% between a prefix and the body), else "".
% local
% -spec xav_a64_csp_path(any()) -> string().
xav_a64_csp_path(P) ->
    S = case (is_list(P) andalso P =/= []) of
        true -> xav_a64_csp_head(P);
        false -> xav_a64_csp_atom(P)
    end,
    case ((is_list(P) andalso P =/= []) andalso
        (S =:= "rt-cold") andalso
        (xav_list_len(P) =:= 2) andalso
        al_truthy(fixnump(al_nth(1, P)))) of
        true -> "rt-cold";
        false -> case ((is_list(P) andalso P =/= []) andalso
            (S =:= "dup") andalso
            (xav_list_len(P) =:= 2) andalso
            al_truthy(fixnump(al_nth(1, P))) andalso
            (al_nth(1, P) >= 1)) of
            true -> "dup";
            false -> case ((is_list(P) andalso P =/= []) andalso (S =:= "pro") andalso al_null(al_cdr(P))) of
                true -> "pro";
                false -> case (is_list(P) andalso P =/= []) of
                    true -> "";
                    false -> case ((S =:= "main") orelse (S =:= "fast") orelse (S =:= "slow")) of
                        true -> S;
                        false -> ""
                    end
                end
            end
        end
    end.

%% Diagnostic for a malformed `(BLK IDX PATH START END)` imap entry list, or nil.
% local
% -spec xav_a64_csp_imap_shape_err(any()) -> string() | nil.
xav_a64_csp_imap_shape_err(Es) ->
    case (Es =:= nil orelse Es =:= []) of
        true -> nil;
        false -> case (not (is_list(Es) andalso Es =/= [])) of
            true -> "malformed (imap ...) section";
            false -> case al_truthy(begin
                E = al_car(Es),
                (not ((is_list(E) andalso E =/= []) andalso
                (xav_list_len(E) =:= 5) andalso
                al_truthy(fixnump(al_nth(0, E))) andalso
                al_truthy(fixnump(al_nth(1, E))) andalso
                (not (xav_a64_csp_path(al_nth(2, E)) =:= "")) andalso
                al_truthy(fixnump(al_nth(3, E))) andalso
                al_truthy(fixnump(al_nth(4, E)))))
            end) of
                true -> ("malformed imap range: " ++ al_str(al_car(Es)));
                false -> xav_a64_csp_imap_shape_err(al_cdr(Es))
            end
        end
    end.

%% True when `as` is a non-empty list of `(PATH MACH-IDX RES-POS)` anchors.
% local
% -spec xav_a64_csp_anchors_p(any()) -> boolean().
xav_a64_csp_anchors_p(As) ->
    case (is_list(As) andalso As =/= []) of
        true ->
            xav_list_fold(
                fun(Ok, A) -> case al_truthy(Ok) of
                        true ->
                            case (is_list(A) andalso A =/= []) of
                                true ->
                                    case (((xav_list_len(A) =:= 3) andalso (not (xav_a64_csp_path(al_nth(0, A)) =:= ""))) orelse
                                        ((xav_list_len(A) =:= 4) andalso
                                            al_truthy(xav_a64_csp_dup_anchor_p(A)) andalso
                                            is_list(al_nth(3, A)))) of
                                        true ->
                                            case al_truthy(fixnump(al_nth(1, A))) of true -> fixnump(al_nth(2, A)); false -> nil end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end end,
                true,
                As
            );
        false -> nil
    end.

%% True for a duplicate-range anchor `(dup J POS LOC)` (the value computed again by a copy of its position's code, in
%% register LOC of its own).
% local
% -spec xav_a64_csp_dup_anchor_p(any()) -> boolean().
xav_a64_csp_dup_anchor_p(A) ->
    ((is_list(A) andalso A =/= []) andalso
        (xav_list_len(A) =:= 4) andalso
        (xav_a64_csp_atom(al_nth(0, A)) =:= "dup")).

%% Location of anchor `a` of a def record of location `loc`: its own for a duplicate-range anchor.
% local
% -spec xav_a64_csp_anchor_loc(list(), string()) -> string().
xav_a64_csp_anchor_loc(A, Loc) ->
    case al_truthy(xav_a64_csp_dup_anchor_p(A)) of
        true -> al_nth(3, A);
        false -> Loc
    end.

%% Diagnostic for a malformed `(VID ((PATH J RES) | (dup J RES LOC) ...) LOC)` def list, or nil.
% local
% -spec xav_a64_csp_def_shape_err(any()) -> string() | nil.
xav_a64_csp_def_shape_err(Ds) ->
    case (Ds =:= nil orelse Ds =:= []) of
        true -> nil;
        false -> case (not (is_list(Ds) andalso Ds =/= [])) of
            true -> "malformed (def ...) section";
            false -> case al_truthy(begin
                D = al_car(Ds),
                (not ((is_list(D) andalso D =/= []) andalso
                (xav_list_len(D) =:= 3) andalso
                is_list(al_nth(0, D)) andalso
                al_truthy(xav_a64_csp_anchors_p(al_nth(1, D))) andalso
                is_list(al_nth(2, D))))
            end) of
                true -> ("malformed def record: " ++ al_str(al_car(Ds)));
                false -> xav_a64_csp_def_shape_err(al_cdr(Ds))
            end
        end
    end.

%% Diagnostic for a malformed `(IDX ORIGIN SP)` call record list, or nil.
% local
% -spec xav_a64_csp_calls_shape_err(any()) -> string() | nil.
xav_a64_csp_calls_shape_err(Recs) ->
    case (Recs =:= nil orelse Recs =:= []) of
        true -> nil;
        false -> case (not (is_list(Recs) andalso Recs =/= [])) of
            true -> "malformed (calls ...) section";
            false -> case al_truthy(begin
                R = al_car(Recs),
                (not ((is_list(R) andalso R =/= []) andalso
                (xav_list_len(R) =:= 3) andalso
                al_truthy(fixnump(al_nth(0, R))) andalso
                al_pairp(al_nth(1, R)) andalso
                al_truthy(fixnump(al_nth(2, R)))))
            end) of
                true -> ("malformed call record: " ++ al_str(al_car(Recs)));
                false -> xav_a64_csp_calls_shape_err(al_cdr(Recs))
            end
        end
    end.

%% Diagnostic for a malformed `(site IDX (plan (REG CLASS OFF) ...))` record list, or nil (an empty plan is legal: a
%% converted call with nothing live in caller-saved registers).
% local
% -spec xav_a64_csp_sites_shape_err(any()) -> string() | nil.
xav_a64_csp_sites_shape_err(Sites) ->
    case (Sites =:= nil orelse Sites =:= []) of
        true -> nil;
        false -> case (not (is_list(Sites) andalso Sites =/= [])) of
            true -> "malformed site list";
            false -> case al_truthy(begin
                S = al_car(Sites),
                (not ((xav_a64_csp_head(S) =:= "site") andalso
                (xav_list_len(S) =:= 3) andalso
                al_truthy(fixnump(al_nth(1, S))) andalso
                (xav_a64_csp_head(al_nth(2, S)) =:= "plan") andalso
                al_truthy(xav_a64_csp_plan_shape_p(al_cdr(al_nth(2, S))))))
            end) of
                true -> ("malformed site record: " ++ al_str(al_car(Sites)));
                false -> xav_a64_csp_sites_shape_err(al_cdr(Sites))
            end
        end
    end.

%% True when every plan entry is `("xN"|"dN" val|raw|fp OFF)`.
% local
% -spec xav_a64_csp_plan_shape_p(any()) -> boolean().
xav_a64_csp_plan_shape_p(Ents) ->
    case (Ents =:= nil orelse Ents =:= []) of
        true -> true;
        false -> case (not (is_list(Ents) andalso Ents =/= [])) of
            true -> nil;
            false -> case al_truthy(begin
                E = al_car(Ents),
                case (is_list(E) andalso E =/= []) of
                    true ->
                        case (xav_list_len(E) =:= 3) of
                            true ->
                                case is_list(al_nth(0, E)) of
                                    true ->
                                        case al_truthy(fixnump(al_nth(2, E))) of
                                            true ->
                                                begin
                                                    C = xav_a64_csp_atom(al_nth(1, E)),
                                                    ((C =:= "val") orelse (C =:= "raw") orelse (C =:= "fp"))
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end) of
                true -> xav_a64_csp_plan_shape_p(al_cdr(Ents));
                false -> nil
            end
        end
    end.

%% `xs` without its first `k` elements.
% local
% -spec xav_a64_csp_drop(any(), integer()) -> any().
xav_a64_csp_drop(Xs, K) ->
    case ((K =< 0) orelse (not (is_list(Xs) andalso Xs =/= []))) of
        true -> Xs;
        false -> xav_a64_csp_drop(al_cdr(Xs), al_wrap((K - 1)))
    end.

%% True for an instruction that ends a straight-line run: a label, branch, call, return or trap.
% local
% -spec xav_a64_csp_cut_p(list()) -> boolean().
xav_a64_csp_cut_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% True for a branch or return that ends a machine basic block (calls do not).
% local
% -spec xav_a64_csp_br_p(list()) -> boolean().
xav_a64_csp_br_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bcond; AlCase_1 =:= 'bcond-far'; AlCase_1 =:= cbz; AlCase_1 =:= 'cbz-far'; AlCase_1 =:= cbnz; AlCase_1 =:= 'cbnz-far'; AlCase_1 =:= tbz; AlCase_1 =:= 'tbz-far'; AlCase_1 =:= tbnz; AlCase_1 =:= 'tbnz-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% True for an unconditional transfer (no fallthrough successor).
% local
% -spec xav_a64_csp_uncond_p(list()) -> boolean().
xav_a64_csp_uncond_p(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Branch target label of `ins` (the last label-like operand of a branch), or nil.
% local
% -spec xav_a64_csp_br_tgt(list()) -> any().
xav_a64_csp_br_tgt(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xav_i1(Ins);
        AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= 'cbz-far'; AlCase_2 =:= cbnz; AlCase_2 =:= 'cbnz-far' -> xav_i2(Ins);
        AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= 'tbz-far'; AlCase_3 =:= tbnz; AlCase_3 =:= 'tbnz-far' -> xav_i3(Ins);
        _ -> nil
    end.

%% Verifier noreturn routine set (`bl` of one is followed by `brk #0`): every `rt_err_*` except returning `rt_err_i64_msg`,
%% plus the bounds, divide, stack, fuel, capability and out-of-memory traps.
% -spec xav_a64_csp_noreturn_p(any()) -> boolean().
xav_a64_csp_noreturn_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (not (Lbl =:= "rt_err_i64_msg")) of
                true ->
                    case xav_str_starts_with_p(Lbl, "rt_err_") of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Lbl =:= "rt_prim_oob") orelse
                                (Lbl =:= "rt_prim_oob_val") orelse
                                (Lbl =:= "rt_div_zero") orelse
                                (Lbl =:= "rt_sb_stack_err") orelse
                                (Lbl =:= "rt_sandbox_fuel_err") orelse
                                (Lbl =:= "rt_sb_cap_err") orelse
                                (Lbl =:= "rt_gc_oom") orelse
                                (Lbl =:= "rt_fatal_str"))
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% GPR read mask of `ins`: value sources plus the base (and index) register of every memory access.
% local
% -spec xav_a64_csp_gpr_reads(list()) -> integer().
xav_a64_csp_gpr_reads(Ins) ->
    Base = case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'ldr-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'ldr-q'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldaxr-w' -> xav_i2(Ins);
        AlCase_2 when AlCase_2 =:= 'ldp-off'; AlCase_2 =:= 'ldp-d-off'; AlCase_2 =:= 'ldp-q-off'; AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'stp-d-off'; AlCase_2 =:= 'stp-q-off'; AlCase_2 =:= 'ldp-post'; AlCase_2 =:= 'stp-pre' -> xav_i3(Ins);
        _ -> -1
    end,
    Dyn = xav_a64_dyn_index(Ins),
    ((xav_a64_gpr_val_read_mask(Ins) bor case (al_truthy(fixnump(Base)) andalso (Base >= 0) andalso (Base < 31)) of
    true -> xav_bit(Base);
    false -> 0
end) bor case (al_truthy(fixnump(Dyn)) andalso (Dyn >= 0) andalso (Dyn < 31) andalso (not (Dyn =:= Base))) of
    true -> xav_bit(Dyn);
    false -> 0
end).

%% FP/SIMD read mask of `ins`: compute sources plus the stored registers of FP and Q stores.
% local
% -spec xav_a64_csp_fp_reads(list()) -> integer().
xav_a64_csp_fp_reads(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'str-rd' -> xav_a64_vbit(xav_i1(Ins));
        AlCase_2 when AlCase_2 =:= 'stp-d-off'; AlCase_2 =:= 'stp-q-off' -> (xav_a64_vbit(xav_i1(Ins)) bor xav_a64_vbit(xav_i2(Ins)));
        _ -> xav_a64_fp_src_mask(Ins)
    end.

%% `(base . (lo . hi))` of a store to `[base + off]` (single, pair, partial or FP), or nil.
% local
% -spec xav_a64_csp_store_span(list()) -> any().
xav_a64_csp_store_span(Ins) ->
    {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
    case (al_truthy(IsSt) andalso (not (al_car(Ins) =:= 'stp-pre'))) of
        true -> [Base | al_cons(Lo, Hi)];
        false -> nil
    end.

%% `(base . (lo . width))` of an immediate-offset load (single or pair), or nil.
% local
% -spec xav_a64_csp_load_span(list()) -> any().
xav_a64_csp_load_span(Ins) ->
    Op = al_car(Ins),
    W = xav_a64_load_width(Op),
    PairP = member(Op, ['ldp-off', 'ldp-d-off', 'ldp-q-off']),
    case ((W =:= 0) orelse (Op =:= 'ldp-post') orelse (xav_a64_dyn_index(Ins) >= 0)) of
        true -> nil;
        false ->
            [case al_truthy(PairP) of
    true -> xav_i3(Ins);
    false -> xav_i2(Ins)
end | al_cons(xav_a64_load_off(Ins), W)]
    end.

%% True when op stores a full 8-byte X register word (single or pair).
% local
% -spec xav_a64_csp_xstore_p(any()) -> boolean().
xav_a64_csp_xstore_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stp-off' -> true;
        _ -> nil
    end.

%% Constant held by GPR `r` at index `k` from a `movz`/`movk` chain in v[i, k), or -1 when unknown (xzr counts as 0).
% local
% -spec xav_a64_csp_const(list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_csp_const(V, I, K, R, Acc) ->
    case (R =:= 31) of
        true -> 0;
        false -> case (I >= K) of
            true -> Acc;
            false -> Ins = al_at(V, I),
            xav_a64_csp_const(
                V,
                al_wrap((I + 1)),
                K,
                R,
                case ((al_car(Ins) =:= movz) andalso (xav_i1(Ins) =:= R)) of
                    true -> al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63)));
                    false -> case ((al_car(Ins) =:= movk) andalso (xav_i1(Ins) =:= R) andalso (Acc >= 0)) of
                        true -> (al_wrap((Acc - (Acc band al_wrap((65535 bsl (al_wrap((16 * xav_i3(Ins))) band 63)))))) bor al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63))));
                        false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(R)) =:= 0)) of
                            true -> -1;
                            false -> Acc
                        end
                    end
                end
            )
        end
    end.

%% First index of the frame push `(stp-pre 29 30 31 -2)` in v[i, n), or -1.
% local
% -spec xav_a64_csp_push(list(), integer(), integer()) -> integer().
xav_a64_csp_push(V, I, N) ->
    case (I >= N) of
        true -> -1;
        false -> case (al_at(V, I) =:= ['stp-pre', 29, 30, 31, -2]) of
            true -> I;
            false -> xav_a64_csp_push(V, al_wrap((I + 1)), N)
        end
    end.

%% Association lookup of `k` in alist `xs`, or nil.
% local
% -spec xav_a64_csp_alist(any(), any()) -> any().
xav_a64_csp_alist(K, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(al_car(Xs)) =:= K) of
            true -> al_car(Xs);
            false -> xav_a64_csp_alist(K, al_cdr(Xs))
        end
    end.

%% `xb` without register `r` when the write mask `wm` (-1: unconditionally) covers it.
% local
% -spec xav_a64_csp_xb_drop(integer(), any(), integer()) -> any().
xav_a64_csp_xb_drop(R, Xb, Wm) ->
    case ((Wm band xav_bit(R)) =:= 0) of
        true -> Xb;
        false ->
            xav_list_fold(
                fun(Acc, E) -> case (al_car(E) =:= R) of
                        true -> Acc;
                        false -> (Acc ++ [E])
                    end end,
                nil,
                Xb
            )
    end.

%% Straight-line x29-relative address registers `xb` (`(reg . off)`, `off` nil when x29-derived with an unknown
%% offset) after `ins`, over every GPR: moves, `add`/`sub` immediates (`i12` forms shifted by 12) and register adds of
%% a known `movz` constant (`kb`: constant registers) keep exact offsets; any other write of an x29-derived source makes
%% the destination unknown; other writes drop the register.
% local
% -spec xav_a64_csp_xb_step(list(), any(), any()) -> any().
xav_a64_csp_xb_step(Ins, Xb, Kb) ->
    Op = al_car(Ins),
    Wm = xav_a64_gpr_write_mask(Ins),
    D = xav_i1(Ins),
    Src = xav_a64_gpr_val_read_mask(Ins),
    B2 = xav_a64_csp_fb(xav_i2(Ins), Xb),
    B3 = xav_a64_csp_fb(xav_i3(Ins), Xb),
    SubP = member(Op, ['sub-i', 'sub-i12', 'sub-r']),
    Off = case Op of
        'mov-rr' -> B2;
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12' -> case al_truthy(fixnump(B2)) of
            true ->
                K = case al_truthy(member(Op, ['add-i12', 'sub-i12'])) of
                    true -> al_wrap((xav_i3(Ins) * 4096));
                    false -> xav_i3(Ins)
                end,
                case al_truthy(SubP) of
                    true -> al_wrap((B2 - K));
                    false -> al_wrap((B2 + K))
                end;
            false -> B2
        end;
        AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'sub-r' -> C3 = xav_a64_csp_alist(xav_i3(Ins), Kb),
        case (al_truthy(fixnump(B2)) andalso (is_list(C3) andalso C3 =/= [])) of
            true -> case al_truthy(SubP) of
                true -> al_wrap((B2 - al_cdr(C3)));
                false -> al_wrap((B2 + al_cdr(C3)))
            end;
            false -> case ((not (B2 =:= nil orelse B2 =:= [])) orelse (not (B3 =:= nil orelse B3 =:= []))) of
                true -> unk;
                false -> nil
            end
        end;
        _ -> case al_truthy(xav_a64_csp_any_fb_p(Src, Xb)) of
            true -> unk;
            false -> nil
        end
    end,
    case ((Op =:= bl) orelse (Op =:= blr)) of
        true -> xav_a64_csp_xb_drop_mask(Xb, Wm);
        false -> case ((Wm =:= 0) orelse (not al_truthy(fixnump(D))) orelse (D >= 31)) of
            true -> Xb;
            false -> case (Off =:= nil orelse Off =:= []) of
                true -> xav_a64_csp_xb_drop(D, Xb, -1);
                false -> al_cons(al_cons(D, case (Off =:= unk) of
    true -> nil;
    false -> Off
end), xav_a64_csp_xb_drop(D, Xb, -1))
            end
        end
    end.

%% x29 offset of address register `r` under `xb`: 0 for x29 itself, the recorded offset, `unk` for an x29-derived
%% register of unknown offset, else nil.
% local
% -spec xav_a64_csp_fb(any(), any()) -> any().
xav_a64_csp_fb(R, Xb) ->
    case (R =:= 29) of
        true -> 0;
        false -> case (not al_truthy(fixnump(R))) of
            true -> nil;
            false -> case al_pairp(xav_a64_csp_alist(R, Xb)) of
                true -> O = al_cdr(xav_a64_csp_alist(R, Xb)),
                case (O =:= nil orelse O =:= []) of
                    true -> unk;
                    false -> O
                end;
                false -> nil
            end
        end
    end.

%% True when a register of read mask `m` is x29 or x29-derived under `xb`.
% local
% -spec xav_a64_csp_any_fb_p(integer(), any()) -> boolean().
xav_a64_csp_any_fb_p(M, Xb) ->
    case (not ((M band xav_bit(29)) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_list_fold(
                fun(Acc, E) -> case Acc of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (not ((M band xav_bit(al_car(E))) =:= 0))
                    end end,
                nil,
                Xb
            )
    end.

%% `xb` without the registers of write mask `wm`.
% local
% -spec xav_a64_csp_xb_drop_mask(any(), integer()) -> any().
xav_a64_csp_xb_drop_mask(Xb, Wm) ->
    xav_list_fold(
        fun(Acc, E) -> case ((Wm band xav_bit(al_car(E))) =:= 0) of
                true -> (Acc ++ [E]);
                false -> Acc
            end end,
        nil,
        Xb
    ).

%% Constant registers `kb` (`(reg . value)`) after `ins`: `movz` defines, `movk` updates, any other write drops.
% local
% -spec xav_a64_csp_kb_step(list(), any()) -> any().
xav_a64_csp_kb_step(Ins, Kb) ->
    Op = al_car(Ins),
    D = xav_i1(Ins),
    Wm = xav_a64_gpr_write_mask(Ins),
    Old = case al_truthy(fixnump(D)) of
        true -> xav_a64_csp_alist(D, Kb);
        false -> nil
    end,
    Kb1 = xav_a64_csp_xb_drop_mask(Kb, Wm),
    case (Op =:= movz) of
        true -> al_cons(al_cons(D, al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63)))), Kb1);
        false -> case ((Op =:= movk) andalso (is_list(Old) andalso Old =/= [])) of
            true -> Acc = al_cdr(Old),
            al_cons(al_cons(D, (al_wrap((Acc - (Acc band al_wrap((65535 bsl (al_wrap((16 * xav_i3(Ins))) band 63)))))) bor al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63))))), Kb1);
            false -> Kb1
        end
    end.

%% `(lo . hi)` x29-relative byte span of store `ins` under the address registers `xb`, `unk` for a store through an
%% x29-derived register of unknown offset, or nil for a non-frame store.
% local
% -spec xav_a64_csp_fspan(list(), any()) -> any().
xav_a64_csp_fspan(Ins, Xb) ->
    Sp = xav_a64_csp_store_span(Ins),
    Adj = case (is_list(Sp) andalso Sp =/= []) of
        true -> xav_a64_csp_fb(al_car(Sp), Xb);
        false -> nil
    end,
    case (Adj =:= nil orelse Adj =:= []) of
        true -> nil;
        false -> case (Adj =:= unk) of
            true -> unk;
            false -> al_cons(al_wrap((Adj + al_car(al_cdr(Sp)))), al_wrap((Adj + al_cdr(al_cdr(Sp)))))
        end
    end.

%% True when vector register `r` holds a nil vector at `j`: its last write in v(p, j] is `v-dup-gpr` of a GPR holding 7.
% local
% -spec xav_a64_csp_vnil_p(list(), integer(), integer(), any()) -> boolean().
xav_a64_csp_vnil_p(V, P, J, R) ->
    case (J =< P) of
        true -> nil;
        false -> case (not ((xav_a64_fp_dest_mask(al_at(V, J)) band xav_a64_vbit(R)) =:= 0)) of
            true -> Ins = al_at(V, J),
            ((al_car(Ins) =:= 'v-dup-gpr') andalso
                (xav_a64_csp_const(V, al_wrap((P + 1)), J, xav_i3(Ins), -1) =:= 7));
            false -> xav_a64_csp_vnil_p(V, P, al_wrap((J - 1)), R)
        end
    end.

%% True when GPR `r` may source the prologue word at x29 offset `woff` (nil when unknown) at index `i` (push at `p`):
%% `xzr`, a callee-saved GPR `x19..x25`, or `x16`/`x17` holding nil (7), or any known constant for the header word.
%% The GC footprint words are restricted further by xav-a64-csp-pro-store-err.
% local
% -spec xav_a64_csp_pro_src_ok(list(), integer(), integer(), any(), any()) -> boolean().
xav_a64_csp_pro_src_ok(V, P, I, R, Woff) ->
    case (not al_truthy(fixnump(R))) of
        true -> nil;
        false -> case ((R =:= 31) orelse ((R >= 19) andalso (R =< 25))) of
            true -> true;
            false -> case ((R =:= 16) orelse (R =:= 17)) of
                true -> C = xav_a64_csp_const(V, al_wrap((P + 1)), I, R, -1),
                case (Woff =:= -8) of
                    true -> (C >= 0);
                    false -> (C =:= 7)
                end;
                false -> nil
            end
        end
    end.

%% True for the instruction at `i` of the frame-setup sequence after the push at `p` (`xb`: x29-derived address
%% registers): frame pointer and stack adjustments, `x16`/`x17` constants and frame addresses, the nil vector, stores of
%% prologue sources (xav-a64-csp-pro-src-ok, `d8..d15`, nil vectors) and the uncounted `stp Rt, xzr, [x29, #-16]` raw
%% save with its zero count. The first other instruction ends it.
% -spec xav_a64_csp_pro_p(list(), integer(), integer(), any()) -> boolean().
xav_a64_csp_pro_p(V, P, I, Xb) ->
    Ins = al_at(V, I),
    Op = al_car(Ins),
    Fs = xav_a64_csp_fspan(Ins, Xb),
    W0 = case (is_list(Fs) andalso Fs =/= []) of
        true -> al_car(Fs);
        false -> nil
    end,
    W1 = case (is_list(Fs) andalso Fs =/= []) of
        true -> al_wrap((al_car(Fs) + 8));
        false -> nil
    end,
    case Op of
        'mov-rr' -> (Ins =:= ['mov-rr', 29, 31]);
        AlCase_1 when AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'sub-i12' -> (((xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31)) orelse
            (((xav_i1(Ins) =:= 16) orelse (xav_i1(Ins) =:= 17)) andalso (xav_i2(Ins) =:= 29)));
        'add-i' -> (((xav_i1(Ins) =:= 16) orelse (xav_i1(Ins) =:= 17)) andalso (xav_i2(Ins) =:= 29));
        'sub-ext' -> ((xav_i1(Ins) =:= 31) andalso (xav_i2(Ins) =:= 31));
        AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movk -> ((xav_i1(Ins) =:= 16) orelse (xav_i1(Ins) =:= 17));
        'v-dup-gpr' -> ((xav_i3(Ins) =:= 16) orelse (xav_i3(Ins) =:= 17));
        AlCase_3 when AlCase_3 =:= 'stur-x'; AlCase_3 =:= 'str-x' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                xav_a64_csp_pro_src_ok(V, P, I, xav_i1(Ins), W0);
            false -> nil
        end;
        'stp-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case ((xav_i2(Ins) =:= 31) andalso (xav_i3(Ins) =:= 29) andalso (xav_i4(Ins) =:= -2)) of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        case al_truthy(xav_a64_csp_pro_src_ok(V, P, I, xav_i1(Ins), W0)) of
                            true ->
                                xav_a64_csp_pro_src_ok(V, P, I, xav_i2(Ins), W1);
                            false -> nil
                        end
                end;
            false -> nil
        end;
        AlCase_4 when AlCase_4 =:= 'stur-d'; AlCase_4 =:= 'str-d' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case al_truthy(fixnump(xav_i1(Ins))) of
                    true ->
                        ((xav_i1(Ins) >= 8) andalso (xav_i1(Ins) =< 15));
                    false -> nil
                end;
            false -> nil
        end;
        'stp-d-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case al_truthy(fixnump(xav_i1(Ins))) of
                    true ->
                        case (xav_i1(Ins) >= 8) of
                            true ->
                                case (xav_i1(Ins) =< 15) of
                                    true ->
                                        case al_truthy(fixnump(xav_i2(Ins))) of
                                            true ->
                                                ((xav_i2(Ins) >= 8) andalso (xav_i2(Ins) =< 15));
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
        AlCase_5 when AlCase_5 =:= 'stur-q'; AlCase_5 =:= 'str-q' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                xav_a64_csp_vnil_p(V, P, al_wrap((I - 1)), xav_i1(Ins));
            false -> nil
        end;
        'stp-q-off' -> case (is_list(Fs) andalso Fs =/= []) of
            true ->
                case al_truthy(xav_a64_csp_vnil_p(V, P, al_wrap((I - 1)), xav_i1(Ins))) of
                    true ->
                        xav_a64_csp_vnil_p(V, P, al_wrap((I - 1)), xav_i2(Ins));
                    false -> nil
                end;
            false -> nil
        end;
        _ -> nil
    end.

%% First index at or after `i` outside the prologue region of the push at `p`, or n.
% -spec xav_a64_csp_pro_end(list(), integer(), integer(), integer(), any()) -> integer().
xav_a64_csp_pro_end(V, P, I, N, Xb) ->
    case (I >= N) of
        true -> N;
        false -> case al_truthy(xav_a64_csp_pro_p(V, P, I, Xb)) of
            true -> xav_a64_csp_pro_end(V, P, al_wrap((I + 1)), N, xav_a64_csp_xb_step(al_at(V, I), Xb, nil));
            false -> I
        end
    end.

%% Index of the count-header store (span covering `[x29 - 8, x29)`) in the region v[i, e), or -1.
% local
% -spec xav_a64_csp_hdr(list(), integer(), integer(), any()) -> integer().
xav_a64_csp_hdr(V, I, E, Xb) ->
    case (I >= E) of
        true -> -1;
        false ->
            Fs = xav_a64_csp_fspan(al_at(V, I), Xb),
            case ((is_list(Fs) andalso Fs =/= []) andalso (al_car(Fs) < 0) andalso (al_cdr(Fs) > -8)) of
                true -> I;
                false -> xav_a64_csp_hdr(V, al_wrap((I + 1)), E, xav_a64_csp_xb_step(al_at(V, I), Xb, nil))
            end
    end.

%% Last index in the region v[i, e) of a store overlapping `[x29 - 8*(N+1), x29)`, at least `last`.
% local
% -spec xav_a64_csp_last_fp_store(list(), integer(), integer(), integer(), integer(), any()) -> integer().
xav_a64_csp_last_fp_store(V, I, E, Nn, Last, Xb) ->
    case (I >= E) of
        true -> Last;
        false ->
            Fs = xav_a64_csp_fspan(al_at(V, I), Xb),
            xav_a64_csp_last_fp_store(
                V,
                al_wrap((I + 1)),
                E,
                Nn,
                case ((is_list(Fs) andalso Fs =/= []) andalso
                    (al_car(Fs) < 0) andalso
                    (al_cdr(Fs) > al_wrap((-8 * al_wrap((Nn + 1)))))) of
                    true -> I;
                    false -> Last
                end,
                xav_a64_csp_xb_step(al_at(V, I), Xb, nil)
            )
    end.

%% Slot count written by the header store `h` of the region of the push at `p`: the constant of `Rt2` of
%% `stp Rt1, Rt2, [x29, #-16]` or of `Rt` of `stur Rt, [x29, #-8]`; 0 for any other shape.
% local
% -spec xav_a64_csp_hdr_count(list(), integer(), integer()) -> integer().
xav_a64_csp_hdr_count(V, P, H) ->
    Ins = al_at(V, H),
    case ((al_car(Ins) =:= 'stp-off') andalso (xav_i3(Ins) =:= 29) andalso (xav_i4(Ins) =:= -2)) of
        true -> xav_a64_csp_const(V, al_wrap((P + 1)), H, xav_i2(Ins), -1);
        false -> case ((al_car(Ins) =:= 'stur-x') andalso (xav_i2(Ins) =:= 29) andalso (xav_i3(Ins) =:= -8)) of
            true -> xav_a64_csp_const(V, al_wrap((P + 1)), H, xav_i1(Ins), -1);
            false -> 0
        end
    end.

%% `(N . PEND)` of the first counted prologue region of v[i, n): the count its header writes and the index of its last
%% footprint store, or `(0 . -1)` when no frame-push region writes a count (frameless, uncounted, bare trap pads).
% local
% -spec xav_a64_csp_frame_from(list(), integer(), integer()) -> any().
xav_a64_csp_frame_from(V, I, N) ->
    P = xav_a64_csp_push(V, I, N),
    E = case (P < 0) of
        true -> -1;
        false -> xav_a64_csp_pro_end(V, P, al_wrap((P + 1)), N, nil)
    end,
    H = case (P < 0) of
        true -> -1;
        false -> xav_a64_csp_hdr(V, al_wrap((P + 1)), E, nil)
    end,
    Nn = case (H < 0) of
        true -> 0;
        false -> xav_a64_csp_hdr_count(V, P, H)
    end,
    case (P < 0) of
        true -> al_cons(0, -1);
        false -> case (Nn > 0) of
            true -> al_cons(Nn, xav_a64_csp_last_fp_store(V, al_wrap((P + 1)), E, Nn, H, nil));
            false -> xav_a64_csp_frame_from(V, al_wrap((P + 1)), N)
        end
    end.

%% `(N . PEND)` re-derived from the prologue regions of `v` (xav-a64-csp-frame-from).
% -spec xav_a64_csp_frame(list()) -> any().
xav_a64_csp_frame(V) ->
    xav_a64_csp_frame_from(V, 0, al_len(V)).

%% Prologue-region map of `v`: a vector holding, at every index inside a frame-push region, the index of its push
%% (-1 elsewhere).
% local
% -spec xav_a64_csp_pro_map(list(), integer(), integer(), list(), integer(), integer()) -> list().
xav_a64_csp_pro_map(V, I, N, Acc, P, Pe) ->
    case (I >= N) of
        true -> al_apply(vec, lists:reverse(Acc));
        false ->
            PushP = (al_at(V, I) =:= ['stp-pre', 29, 30, 31, -2]),
            P1 = case al_truthy(PushP) of
                true -> I;
                false -> P
            end,
            Pe1 = case al_truthy(PushP) of
                true -> xav_a64_csp_pro_end(V, I, al_wrap((I + 1)), N, nil);
                false -> case (I >= Pe) of
                    true -> -1;
                    false -> Pe
                end
            end,
            xav_a64_csp_pro_map(
                V,
                al_wrap((I + 1)),
                N,
                al_cons(case ((not al_truthy(PushP)) andalso (Pe1 >= 0) andalso (I < Pe1)) of
                    true -> P1;
                    false -> -1
                end, Acc),
                P1,
                Pe1
            )
    end.

%% True when GPR `r` holds `7` at index `i` (region from `p`) or is a root register `x19..x22`.
% local
% -spec xav_a64_csp_root_or_nil_p(list(), integer(), integer(), any()) -> boolean().
xav_a64_csp_root_or_nil_p(V, P, I, R) ->
    case al_truthy(fixnump(R)) of
        true ->
            (((R >= 19) andalso (R =< 22)) orelse (xav_a64_csp_const(V, al_wrap((P + 1)), I, R, -1) =:= 7));
        false -> nil
    end.

%% Diagnostic for a prologue-region store `ins` at `i` writing the count header (count `nn`, push at `p`), or nil:
%% `stp Rt1, Rt2, [x29, #-16]` with `Rt2` the count and `Rt1` nil or a root register, `stur Rt, [x29, #-8]` with the
%% count, or a zero count in an uncounted frame.
% local
% -spec xav_a64_csp_pro_hdr_err(list(), integer(), integer(), integer(), list()) -> string() | nil.
xav_a64_csp_pro_hdr_err(V, P, I, Nn, Ins) ->
    StpP = ((al_car(Ins) =:= 'stp-off') andalso (xav_i3(Ins) =:= 29) andalso (xav_i4(Ins) =:= -2)),
    SturP = ((al_car(Ins) =:= 'stur-x') andalso (xav_i2(Ins) =:= 29) andalso (xav_i3(Ins) =:= -8)),
    case (not (al_truthy(StpP) orelse al_truthy(SturP))) of
        true -> ("@" ++ al_str(I) ++ ": count header written by a store that is no counted header shape");
        false -> case (not (xav_a64_csp_hdr_count(V, P, I) =:= Nn)) of
            true -> ("@" ++ al_str(I) ++ ": prologue count header does not store the slot count " ++ al_str(Nn));
            false -> case (al_truthy(StpP) andalso
                (Nn > 0) andalso
                (not al_truthy(xav_a64_csp_root_or_nil_p(V, P, I, xav_i1(Ins))))) of
                true -> ("@" ++ al_str(I) ++ ": counted prologue stp slot 0 holds neither nil nor a root register");
                false -> nil
            end
        end
    end.

%% True when the word at x29 offset `w` lies in the GC slot footprint `[x29 - 8*(N+1), x29 - 8)`.
% local
% -spec xav_a64_csp_in_fp_p(integer(), integer()) -> boolean().
xav_a64_csp_in_fp_p(W, Nn) ->
    ((Nn > 0) andalso (W < -8) andalso (W >= al_wrap((-8 * al_wrap((Nn + 1)))))).

%% Diagnostic for one prologue-region store at `i` (fs its x29 span, count `nn`, push at `p`), or nil: a header store
%% must have a counted header shape (xav-a64-csp-pro-hdr-err); every GC slot word is written by an aligned 8-byte X
%% store of nil or a root register `x19..x22` (never a D register, a raw callee-saved `x23..x25` or `xzr`) or by a
%% nil Q vector.
% local
% -spec xav_a64_csp_pro_store_err(list(), integer(), integer(), integer(), any()) -> string() | nil.
xav_a64_csp_pro_store_err(V, P, I, Nn, Fs) ->
    Ins = al_at(V, I),
    Op = al_car(Ins),
    W0 = case (is_list(Fs) andalso Fs =/= []) of
        true -> al_car(Fs);
        false -> 0
    end,
    case (not ((is_list(Fs) andalso Fs =/= []) andalso
        (al_car(Fs) < 0) andalso
        (al_cdr(Fs) > al_wrap((-8 * al_wrap((Nn + 1))))))) of
        true -> nil;
        false -> case (al_cdr(Fs) > -8) of
            true -> xav_a64_csp_pro_hdr_err(V, P, I, Nn, Ins);
            false -> case (not ((al_wrap((0 - W0)) band 7) =:= 0)) of
                true -> ("@" ++ al_str(I) ++ ": prologue stores a misaligned word into a GC slot");
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x' -> xav_a64_csp_pro_word_ok_p(V, P, I, Nn, xav_i1(Ins), W0);
                    'stp-off' -> case al_truthy(xav_a64_csp_pro_word_ok_p(V, P, I, Nn, xav_i1(Ins), W0)) of
                        true ->
                            xav_a64_csp_pro_word_ok_p(V, P, I, Nn, xav_i2(Ins), al_wrap((W0 + 8)));
                        false -> nil
                    end;
                    AlCase_2 when AlCase_2 =:= 'stur-q'; AlCase_2 =:= 'str-q' -> true;
                    'stp-q-off' -> true;
                    _ -> nil
                end) of
                    true -> nil;
                    false -> ("@" ++ al_str(I) ++ ": prologue " ++ al_str(Op) ++ " writes a raw, FP or non-root word into the GC slot footprint")
                end
            end
        end
    end.

%% True when GPR `r` may source the prologue word at x29 offset `w`: any prologue source outside the GC footprint, nil or
%% a root register `x19..x22` inside it.
% local
% -spec xav_a64_csp_pro_word_ok_p(list(), integer(), integer(), integer(), any(), integer()) -> boolean().
xav_a64_csp_pro_word_ok_p(V, P, I, Nn, R, W) ->
    case (not al_truthy(xav_a64_csp_in_fp_p(W, Nn))) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_a64_csp_root_or_nil_p(V, P, I, R)
    end.

%% Runtime routines the compiler lowers as non-safepoint `call.rt` (the verifier's copy of xa-be-a64-rt-nogc-p, its word
%% builtins and the portable FFI helpers).
% local
% -spec xav_a64_csp_rt_nogc_names() -> list().
xav_a64_csp_rt_nogc_names() ->
    [
        "rt_cmp",
        "rt_b_eq",
        "rt_b_lt",
        "rt_b_gt",
        "rt_b_le",
        "rt_b_ge",
        "rt_b_not",
        "rt_cmp_i",
        "rt_b_len",
        "rt_b_nth",
        "rt_b_fxor",
        "rt_b_null",
        "rt_b_vecp",
        "rt_b_mapp",
        "rt_b_pidp",
        "rt_b_f64p",
        "rt_b_fx_lt",
        "rt_b_fx_gt",
        "rt_b_fx_le",
        "rt_b_fx_ge",
        "rt_b_fx_eq",
        "rt_b_fxand",
        "rt_b_fxxor",
        "rt_b_fxshl",
        "rt_b_fxshr",
        "rt_b_pairp",
        "rt_b_equal",
        "rt_el_core",
        "rt_b_fx_add",
        "rt_b_fx_sub",
        "rt_b_fx_mul",
        "rt_b_fx_div",
        "rt_b_fx_mod",
        "rt_b_slicep",
        "rt_b_length",
        "rt_b_f64_lt",
        "rt_b_f64_gt",
        "rt_b_f64_eq",
        "rt_rem_slot",
        "rt_b_num_eq",
        "rt_f64_both",
        "rt_b_symbolp",
        "rt_b_stringp",
        "rt_b_numberp",
        "rt_b_futurep",
        "rt_b_u8_vecp",
        "rt_b_vec_len",
        "rt_b_map_len",
        "rt_slice_chk",
        "rt_b_map_has",
        "rt_b_map_get",
        "rt_f64_unbox",
        "rt_f64_from_i64_u",
        "rt_crc32c_hw",
        "rt_b_fx_sub_v",
        "rt_b_f64_vecp",
        "rt_b_i64_vecp",
        "rt_b_f32_vecp",
        "rt_b_i32_vecp",
        "rt_equal_bool",
        "rt_b_slice_eq",
        "rt_val_to_i64",
        "rt_ryu_ent_mv",
        "rt_ryu_format",
        "rt_err_u8_rng",
        "rt_err_i32_rng",
        "rt_b_functionp",
        "rt_b_slice_len",
        "rt_b_char_code",
        "rt_b_slice_ref",
        "rt_arena_enter",
        "rt_big_cmp_abs",
        "rt_b_u8_vec_len",
        "rt_b_u8_vec_ref",
        "rt_b_u8_vec_sum",
        "rt_str_range_eq",
        "rt_b_bytes_byte",
        "rt_b_unix_close",
        "rt_b_f64_vec_len",
        "rt_b_i64_vec_len",
        "rt_b_f32_vec_len",
        "rt_b_i32_vec_len",
        "rt_b_string_find",
        "rt_b_i32_vec_ref",
        "rt_b_u8_vec_find",
        "rt_b_map_get_raw",
        "rt_b_map_has_raw",
        "rt_arena_exit_mv",
        "rt_b_char_code_at",
        "rt_b_string_eq_at",
        "rt_b_bytes_u32_at",
        "rt_val_to_raw_i64",
        "rt_w1d_in_nursery",
        "rt_b_string_length",
        "rt_b_bytes_skip_ws",
        "rt_arena_unwind_to",
        "rt_b_recv_deadline",
        "rt_b_f64_vec_sum_u",
        "rt_b_f64_vec_dot_u",
        "rt_b_recv_stash_put",
        "rt_b_shm_ring_close",
        "rt_w1d_vec_writable",
        "rt_w1d_hash_seed",
        "rt_map_get_str_range",
        "rt_b_map_get_sym_raw",
        "rt_b_map_has_sym_raw",
        "rt_b_map_get_id_sub",
        "rt_b_map_get_str_sub",
        "rt_b_bytes_find_byte",
        "rt_b_recv_stash_take",
        "rt_b_shm_ring_attach",
        "rt_sha1_blocks_shani",
        "rt_sha256_blocks_shani",
        "rt_arena_unwind_to_depth",
        "rt_b_bytes_find_non_ascii",
        "rt_b_bytes_find_html_special",
        "rt_b_i64_popcnt",
        "rt_b_i64_ctz",
        "rt_b_i64_clz",
        "rt_b_bytes_u16_at",
        "rt_b_bytes_u56_at",
        "rt_b_bytes_u16be_at",
        "rt_b_bytes_u32be_at",
        "rt_b_u8_vec_u16_at",
        "rt_b_u8_vec_u32_at",
        "rt_b_u8_vec_u56_at",
        "rt_b_fxmulhi",
        "rt_b_i64_bit_raw",
        "rt_w1d_strbuf_writable",
        "rt_aead_hw_probe",
        "rt_w1d_val_to_low_u64",
        "rt_b_u64_add_carry",
        "rt_b_u64_sub_borrow",
        "rt_b_u64_eq",
        "rt_b_u64_lt",
        "rt_b_u64_le",
        "rt_b_u64_gt",
        "rt_b_u64_ge",
        "rt_aead_aes128_ecb_hw",
        "rt_aead_aes_ecb_hw",
        "rt_aead_aes128_cbcmac_hw",
        "rt_aead_aes128_ctr_hw",
        "rt_aead_aes128_gcm_hw",
        "rt_aead_aes256_gcm_hw",
        "rt_aead_chacha20_avx2",
        "rt_aead_chacha20_avx512",
        "rt_aead_aes256_gcm_siv_hw",
        "rt_argon2_fill_block_avx512",
        "rt_argon2_fill_block_avx2",
        "rt_media_hw_probe",
        "rt_crc32_ieee_hw",
        "rt_adler32_hw",
        "rt_r4_byte_op_hw",
        "rt_r4_swizzle4_hw",
        "rt_r4_deinterleave_hw",
        "rt_r4_interleave_hw",
        "rt_r4_macc_u8_hw",
        "rt_r4_resample_h_hw",
        "rt_r4_resample_v16_hw",
        "rt_b_crc32_ieee_str",
        "rt_b_crc32_ieee_u8_vec",
        "rt_b_adler32_update",
        "rt_b_adler32_combine",
        "rt_ext_bytes_len",
        "rt_ext_bytes_u8_at",
        "rt_ext_bytes_u16_at",
        "rt_ext_bytes_u32_at",
        "rt_ext_bytes_eq",
        "rt_ext_bytes_eq_str_at",
        "rt_ext_bytes_cmp_str_range",
        "rt_ext_bytes_crc32c",
        "rt_mut_bytes_len",
        "rt_mut_bytes_u8_at",
        "rt_mut_bytes_u16_at",
        "rt_mut_bytes_u32_at",
        "rt_mut_bytes_set_u8",
        "rt_mut_bytes_set_u16",
        "rt_mut_bytes_set_u32",
        "rt_mut_bytes_set_i64",
        "rt_mut_bytes_fill",
        "rt_mut_bytes_copy_from",
        "rt_mut_bytes_swizzle4",
        "rt_mut_bytes_color_conv",
        "rt_mut_bytes_png_unfilter",
        "rt_mut_bytes_yuv420_to_rgba",
        "rt_ffi_find_json_special",
        "rt_ffi_skip_json_ws",
        "rt_ffi_span_eq",
        "rt_ffi_memeq",
        "rt_ffi_copy_at",
        "rt_ffi_memcpy",
        "rt_ffi_memset",
        "rt_ffi_read_u8",
        "rt_ffi_write_u8",
        "rt_ffi_read_i64_fx",
        "rt_ffi_read_i32",
        "rt_ffi_read_u32",
        "rt_ffi_write_i32",
        "rt_ffi_write_i64",
        "rt_ffi_write_f64",
        "rt_ffi_write_f32",
        "rt_ffi_read_u32_be",
        "rt_ffi_write_u32_be",
        "rt_ffi_write_u64_be",
        "rt_ffi_f64_dot_ptr_u",
        "rt_ffi_scan_copy_json_str",
        "rt_ffi_parse_i64_to",
        "rt_ffi_parse_f64_to",
        "rt_ffi_read_leb128_to",
        "rt_ffi_read_zigzag_to",
        "rt_ffi_read_zigzag_array",
        "rt_ffi_write_leb128",
        "rt_ffi_write_zigzag",
        "rt_ffi_write_zigzag_from",
        "rt_ffi_write_zigzag_array",
        "rt_ffi_write_bytes",
        "rt_ffi_write_i64_dec",
        "rt_ffi_zc_aes128_gcm_seal",
        "rt_ffi_zc_aes128_gcm_open",
        "rt_ffi_zc_aes256_gcm_seal",
        "rt_ffi_zc_aes256_gcm_open",
        "rt_ffi_zc_chacha20_poly1305_seal",
        "rt_ffi_zc_chacha20_poly1305_open",
        "rt_ffi_zc_sha256",
        "rt_ffi_zc_hmac_sha256",
        "rt_ext_bytes_f32_dot_at_u",
        "rt_ext_bytes_f32_l2_at_u",
        "rt_r5_fdct8x8_hw",
        "rt_r5_idct8x8_hw",
        "rt_r5_png_unfilter_hw",
        "rt_r5_media_ext_hw",
        "rt_r5_inflate_hw",
        "rt_r5_color_hw",
        "rt_r5_jdec_hw",
        "rt_r5_jenc_hw",
        "rt_r5_vp8_lpf_hw",
        "rt_r5_vp8l_xform_hw",
        "rt_ffi_memcpy_raw"
    ].

%% nogc runtime routines that are still no no-heap-regs callees (arena, variadic argv, GC metadata and the fixnum
%% helpers that may promote), the verifier's copy of xa-be-a64-rt-nhr-p's exclusions.
% local
% -spec xav_a64_csp_rt_nhr_excl_p(string()) -> boolean().
xav_a64_csp_rt_nhr_excl_p(C) ->
    case xav_str_starts_with_p(C, "rt_arena_") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            member(
                C,
                [
                    "rt_b_vec",
                    "rt_b_add",
                    "rt_b_sub",
                    "rt_b_mul",
                    "rt_b_list",
                    "rt_b_print",
                    "rt_b_apply",
                    "rt_b_error",
                    "rt_b_append",
                    "rt_b_funcall",
                    "rt_b_map_new",
                    "rt_b_fx_sub_v",
                    "rt_b_print_err",
                    "rt_b_string_append",
                    "rt_b_xa_jit_sandbox",
                    "rt_b_xa_jit_sandbox_stats",
                    "rt_b_xa_jit_sandbox_isolated",
                    "rt_rem_slot",
                    "rt_b_recv_stash_put",
                    "rt_ffi_memset",
                    "rt_fatal_str",
                    "rt_w1d_in_nursery",
                    "rt_w1d_vec_writable",
                    "rt_w1d_hash_seed",
                    "rt_w1d_strbuf_writable",
                    "rt_b_fx_add",
                    "rt_b_fx_sub",
                    "rt_b_fx_mul",
                    "rt_b_fx_div",
                    "rt_b_fx_mod"
                ]
            )
    end.

%% AIR-L `l.*` opcodes no no-heap-regs function may contain (allocation, polls, syscalls, barriers, heap and
%% thread-context registers, arenas).
% local
% -spec xav_a64_csp_nhr_l_bad_p(string()) -> boolean().
xav_a64_csp_nhr_l_bad_p(Op) ->
    case member(
        Op,
        [
            "l.alloc",
            "l.alloc.fill",
            "l.gc.poll",
            "l.sys",
            "l.store.wb",
            "l.fp.get",
            "l.hp.get",
            "l.hp.set",
            "l.hl.get",
            "l.hl.set",
            "l.tc.load",
            "l.tc.store"
        ]
    ) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            xav_str_starts_with_p(Op, "l.arena")
    end.

%% Callee name of a call's operands (`(sym NAME)`, a string or a symbol first operand), or "".
% local
% -spec xav_a64_csp_callee(any()) -> string().
xav_a64_csp_callee(Args) ->
    case (not (is_list(Args) andalso Args =/= [])) of
        true -> "";
        false ->
            A0 = al_car(Args),
            case ((is_list(A0) andalso A0 =/= []) andalso
                al_truthy(member(xav_a64_csp_head(A0), ["sym", "str"])) andalso
                al_pairp(al_cdr(A0))) of
                true -> xav_a64_csp_atom(al_nth(1, A0));
                false -> xav_a64_csp_atom(A0)
            end
    end.

%% No-heap-regs dependency state after one call (the verifier's copy of xa-be-a64-nhr-call-deps): `deps` (t: none yet,
%% a list: module callees) or nil when the call is not provably heap-register free.
% local
% -spec xav_a64_csp_nhr_call(string(), any(), any(), any(), map()) -> any().
xav_a64_csp_nhr_call(Op, Args, Cls, Deps, Nogc) ->
    C = xav_a64_csp_callee(Args),
    case ((C =:= "") orelse al_truthy(xav_air_clauses_has_attr_p(Cls, "safepoint"))) of
        true -> nil;
        false -> case al_truthy(member(Op, ["call", "call.u", "tailcall", "tailcall.u"])) of
            true -> al_cons(C, case (Deps =:= true) of
    true -> nil;
    false -> Deps
end);
            false -> case (maps:is_key(C, Nogc) andalso (not al_truthy(xav_a64_csp_rt_nhr_excl_p(C)))) of
                true -> Deps;
                false -> nil
            end
        end
    end.

%% Dependency state of one parsed instruction `pi` = `(dsts op args clauses)`.
% local
% -spec xav_a64_csp_nhr_inst(list(), any(), map()) -> any().
xav_a64_csp_nhr_inst(Pi, Deps, Nogc) ->
    Op = al_nth(1, Pi),
    case (Deps =:= nil orelse Deps =:= []) of
        true -> nil;
        false -> case (al_truthy(member(Op, ["call", "call.u", "tailcall", "tailcall.u"])) orelse
            (Op =:= "call.rt") orelse
            (Op =:= "tailcall.rt")) of
            true -> xav_a64_csp_nhr_call(Op, al_nth(2, Pi), al_nth(3, Pi), Deps, Nogc);
            false -> case ((Op =:= "h.const") orelse
                (Op =:= "h.refine") orelse
                al_truthy(xav_str_starts_with_p(Op, "v."))) of
                true -> Deps;
                false -> case (al_truthy(xav_str_starts_with_p(Op, "l.")) andalso
                    (not al_truthy(xav_a64_csp_nhr_l_bad_p(Op)))) of
                    true -> Deps;
                    false -> case al_truthy(member(Op, ["ret", "jump", "br", "switch", "unreachable"])) of
                        true -> Deps;
                        false -> case ((Op =:= "trap") andalso (not (xav_a64_csp_callee(al_nth(2, Pi)) =:= "user"))) of
                            true -> Deps;
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% No-heap-regs dependency state of the parsed AIR function model `af` (xav-a64-csp-air-fn).
% local
% -spec xav_a64_csp_nhr_fn_deps(list(), map()) -> any().
xav_a64_csp_nhr_fn_deps(Af, Nogc) ->
    case al_truthy(al_at(Af, 9)) of
        true -> nil;
        false ->
            xav_list_fold(
                fun(Deps, B) -> xav_a64_csp_nhr_inst(
                        al_at(B, 4),
                        xav_list_fold(fun(D, Pi) -> xav_a64_csp_nhr_inst(Pi, D, Nogc) end, Deps, al_at(B, 3)),
                        Nogc
                    ) end,
                true,
                al_at(Af, 1)
            )
    end.

%% Greatest no-heap-regs fixpoint over `cands` (name -> deps): drop every candidate with a callee outside the set.
% local
% -spec xav_a64_csp_nhr_fix(map()) -> map().
xav_a64_csp_nhr_fix(Cands) ->
    Next = al_map_fold(fun(Acc, K, Deps) -> case ((is_list(Deps) andalso Deps =/= []) andalso
        (not al_truthy(xav_list_fold(
            fun(Ok, C) -> case al_truthy(Ok) of true -> maps:is_key(C, Cands); false -> nil end end,
            true,
            Deps
        )))) of
        true -> Acc;
        false -> al_put(Acc, K, Deps)
    end end, #{}, Cands),
    case (al_len(Next) =:= al_len(Cands)) of
        true -> Cands;
        false -> xav_a64_csp_nhr_fix(Next)
    end.

%% Prepared module of a dump for the csp shard: `(vec 'csp-prep lmod fns nhr legacy-p labels nogc)` with `fns` the parsed
%% AIR function models by name, `nhr` the no-heap-regs function set, `labels` AIR name -> entry label from the entries'
%% `(imap (fn NAME))` claims. A nil `lmod` prepares an AIR-free dump.
% -spec xav_a64_csp_prep(any(), any(), list()) -> list().
xav_a64_csp_prep(Lmod, MirFns, RtTbls) ->
    Nogc = xav_list_fold(fun(M, S) -> al_put(M, S, true) end, #{}, xav_a64_csp_rt_nogc_names()),
    Items = case ((is_list(Lmod) andalso Lmod =/= []) andalso al_pairp(al_cdr(Lmod))) of
        true -> al_cdr(al_cdr(Lmod));
        false -> nil
    end,
    Fns = xav_list_fold(
        fun(M_1, It) -> case ((is_list(It) andalso It =/= []) andalso
                (xav_a64_csp_head(It) =:= "func") andalso
                (xav_list_len(It) >= 6)) of
                true ->
                    Af = xav_a64_csp_air_fn(It),
                    case (is_tuple(Af) andalso element(1, Af) =:= al_vec) of
                        true -> al_put(M_1, al_at(Af, 0), Af);
                        false -> M_1
                    end;
                false -> M_1
            end end,
        #{},
        case (xav_list_len(Items) >= 0) of
            true -> Items;
            false -> nil
        end
    ),
    Cands = al_map_fold(fun(M_2, K, Af_1) -> D = xav_a64_csp_nhr_fn_deps(Af_1, Nogc),
    case (D =:= nil orelse D =:= []) of
        true -> M_2;
        false -> al_put(M_2, K, D)
    end end, #{}, Fns),
    al_vec([
        'csp-prep',
        Lmod,
        Fns,
        xav_a64_csp_nhr_fix(Cands),
        xav_a64_csp_legacy_p(RtTbls),
        xav_a64_csp_labels(MirFns, #{}),
        Nogc,
        xav_a64_gc_air_gfp_fixret(Lmod)
    ]).

%% Like xav-a64-csp-prep, recording whether `form` uses a historical `-v1` root under `--legacy-dump`.
% -spec xav_a64_csp_prep_form(any(), any(), any(), list()) -> list().
xav_a64_csp_prep_form(Form, Lmod, MirFns, RtTbls) ->
    P = xav_a64_csp_prep(Lmod, MirFns, RtTbls),
    al_put(P, 4, case al_truthy(al_at(P, 4)) of
    true ->
        (al_nth(1, xav_mir_dump_root_of(Form, "a64")) =:= 1);
    false -> nil
end).

%% `rt-tbls` for `--strict-binding`, kept for command-line compatibility: every binding inconsistency is fatal by default.
% -spec xav_a64_csp_strict_tbls(list()) -> list().
xav_a64_csp_strict_tbls(RtTbls) ->
    RtTbls.

%% AIR name -> entry label map of the entries `fents` (their `(imap (fn NAME) ...)` claims).
% local
% -spec xav_a64_csp_labels(any(), map()) -> map().
xav_a64_csp_labels(Fents, M) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> M;
        false ->
            Fe = al_car(Fents),
            Sec = case ((is_list(Fe) andalso Fe =/= []) andalso
                (xav_list_len(Fe) =:= 7) andalso
                al_pairp(al_nth(6, Fe))) of
                true -> xav_a64_csp_find_sec(al_cdr(al_cdr(al_nth(6, Fe))), nil);
                false -> nil
            end,
            Im = case ((is_list(Sec) andalso Sec =/= []) andalso (xav_list_len(Sec) >= 4)) of
                true -> al_nth(3, Sec);
                false -> nil
            end,
            Fnf = case ((is_list(Im) andalso Im =/= []) andalso al_pairp(al_cdr(Im))) of
                true -> al_nth(1, Im);
                false -> nil
            end,
            xav_a64_csp_labels(
                al_cdr(Fents),
                case ((is_list(Fnf) andalso Fnf =/= []) andalso
                    (xav_a64_csp_head(Fnf) =:= "fn") andalso
                    al_pairp(al_cdr(Fnf)) andalso
                    is_list(al_nth(0, Fe))) of
                    true -> al_put(M, xav_a64_csp_atom(al_nth(1, Fnf)), al_nth(0, Fe));
                    false -> M
                end
            )
    end.

%% The raw AIR-L module behind a prepared module (or `x` itself), for shards that read the dump's own AIR-L.
% -spec xav_a64_csp_raw_lmod(any()) -> any().
xav_a64_csp_raw_lmod(X) ->
    case ((is_tuple(X) andalso element(1, X) =:= al_vec) andalso
        (al_len(X) > 1) andalso
        (al_at(X, 0) =:= 'csp-prep')) of
        true -> al_at(X, 1);
        false -> X
    end.

%% `rt-tbls` marked to accept historical `-v1` dump roots (`--legacy-dump`).
% -spec xav_a64_csp_legacy_tbls(list()) -> list().
xav_a64_csp_legacy_tbls(RtTbls) ->
    (RtTbls ++ ['legacy-dump']).

%% True when `rt-tbls` carries the `--legacy-dump` mark.
% -spec xav_a64_csp_legacy_p(list()) -> boolean().
xav_a64_csp_legacy_p(RtTbls) ->
    xav_list_fold(
        fun(Acc, X) -> case Acc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (X =:= 'legacy-dump')
            end end,
        nil,
        RtTbls
    ).

%% Raw `(attrs ...)` clause list of a raw block form (its 4th element when it is an attrs form), else nil.
% local
% -spec xav_a64_csp_battrs(any()) -> any().
xav_a64_csp_battrs(Bf) ->
    B0 = xav_a64_csp_drop(Bf, 3),
    case ((is_list(B0) andalso B0 =/= []) andalso
        al_pairp(al_car(B0)) andalso
        (xav_a64_csp_head(al_car(B0)) =:= "attrs")) of
        true -> al_cdr(al_car(B0));
        false -> nil
    end.

%% Parsed model of a `(func NAME PARAMS -> RETS [attrs] blocks...)` form, or a diagnostic string:
%% `(vec name blocks b2i val-ty fparams fattrs nblk succs fn-ok handler-p bvec fix-names)` with each block
%% `(vec bid bname bparams insts term battrs insts-vec cold-p)` (instructions parsed `(dsts op args clauses)`).
% -spec xav_a64_csp_air_fn(any()) -> any().
xav_a64_csp_air_fn(Form) ->
    Name = xav_a64_csp_atom(al_nth(1, Form)),
    Body0 = xav_a64_csp_drop(Form, 5),
    HasA = ((is_list(Body0) andalso Body0 =/= []) andalso
        al_pairp(al_car(Body0)) andalso
        (xav_a64_csp_head(al_car(Body0)) =:= "attrs")),
    Bforms = case al_truthy(HasA) of
        true -> al_cdr(Body0);
        false -> Body0
    end,
    {values, OkP, Fparams, ErrP} = case al_null(al_nth(2, Form)) of
        true -> {values, true, nil, nil};
        false -> xav_air_parse_params_loop(al_nth(2, Form), nil)
    end,
    {values, OkB, Blks, B2i, B2a, B2h, ErrB} = case al_truthy(OkP) of
        true -> xav_air_parse_blocks_loop(Bforms, 0, nil, #{}, #{}, #{}, Name);
        false -> {values, nil, nil, nil, nil, nil, ErrP}
    end,
    case (not al_truthy(OkB)) of
        true -> ("unparsable AIR-L function " ++ Name ++ ": " ++ al_str(ErrB));
        false ->
            xav_a64_csp_air_fn_mk(
                Name,
                Blks,
                Bforms,
                B2i,
                Fparams,
                case al_truthy(HasA) of
                    true -> al_cdr(al_car(Body0));
                    false -> nil
                end,
                xav_a64_csp_fix_names(Form, #{})
            )
    end.

%% Set of the value names form `x` (a raw AIR-L function) declares fixnums: a parameter `(NAME val (... fix ...))` and the
%% single destination of an instruction carrying `(facts ... fix ...)` (the facts the register allocator keeps a value
%% out of the roots by: a fixnum is no heap pointer).
% local
% -spec xav_a64_csp_fix_names(any(), map()) -> map().
xav_a64_csp_fix_names(X, M) ->
    case (not (is_list(X) andalso X =/= [])) of
        true -> M;
        false -> case ((xav_list_len(X) =:= 3) andalso
            (is_atom(al_nth(0, X)) orelse is_list(al_nth(0, X))) andalso
            (xav_a64_csp_atom(al_nth(1, X)) =:= "val") andalso
            al_pairp(al_nth(2, X)) andalso
            al_truthy(xav_list_fold(
                fun(A, F) -> case A of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            (xav_a64_csp_atom(F) =:= "fix")
                    end end,
                nil,
                al_nth(2, X)
            ))) of
            true -> al_put(M, xav_a64_csp_atom(al_nth(0, X)), true);
            false -> case ((xav_a64_csp_head(X) =:= "=") andalso
                al_pairp(al_cdr(X)) andalso
                al_pairp(al_nth(1, X)) andalso
                (xav_list_len(al_nth(1, X)) =:= 2) andalso
                al_truthy(xav_list_fold(
                    fun(Acc, C) -> case Acc of
                            AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                            _ ->
                                case (is_list(C) andalso C =/= []) of
                                    true ->
                                        case (xav_a64_csp_head(C) =:= "facts") of
                                            true ->
                                                xav_list_fold(
                                                    fun(A_1, F_1) -> case A_1 of
                                                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                                            _ ->
                                                                (xav_a64_csp_atom(F_1) =:= "fix")
                                                        end end,
                                                    nil,
                                                    al_cdr(C)
                                                );
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                        end end,
                    nil,
                    xav_a64_csp_drop(X, 3)
                ))) of
                true -> al_put(M, xav_a64_csp_atom(al_nth(0, al_nth(1, X))), true);
                false -> xav_list_fold(fun(Acc_1, Y) -> xav_a64_csp_fix_names(Y, Acc_1) end, M, X)
            end
        end
    end.

%% Assemble the model of xav-a64-csp-air-fn from its parsed blocks.
% local
% -spec xav_a64_csp_air_fn_mk(string(), list(), list(), map(), list(), any(), map()) -> list().
xav_a64_csp_air_fn_mk(Name, Blks, Bforms, B2i, Fparams, Fattrs, Fixm) ->
    Bl = xav_a64_csp_blk_models(Blks, Bforms, nil),
    Vt = xav_list_fold(
        fun(M, B) -> xav_a64_csp_blk_types(B, M) end,
        xav_list_fold(fun(M_1, P) -> al_put(M_1, al_car(P), al_cdr(P)) end, #{}, Fparams),
        Bl
    ),
    Hp = xav_list_fold(
        fun(Acc, B_1) -> case Acc of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    xav_air_list_has_id_p(al_at(B_1, 5), "handler")
            end end,
        nil,
        Bl
    ),
    Bad = xav_list_fold(
        fun(Acc_1, B_2) -> case Acc_1 of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    xav_list_fold(
                        fun(A, Pi) -> case A of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    member(al_nth(1, Pi), ["h.catch.enter", "h.arena.enter", "h.arena.exit"])
                            end end,
                        nil,
                        al_at(B_2, 3)
                    )
            end end,
        nil,
        Bl
    ),
    Ok = ((not al_truthy(Hp)) andalso
        (not al_truthy(Bad)) andalso
        (not al_truthy(xav_air_list_has_id_p(Fattrs, "isr"))) andalso
        (not al_truthy(xav_air_list_has_id_p(Fattrs, "acr-preempt")))),
    al_vec([
        Name,
        Bl,
        B2i,
        Vt,
        Fparams,
        Fattrs,
        xav_list_len(Bl),
        xav_a64_csp_succs(Bl, B2i),
        Ok,
        Hp,
        al_apply(vec, Bl),
        Fixm
    ]).

%% Block models of the parsed blocks `blks` with their raw forms `bfs`, on `acc`.
% local
% -spec xav_a64_csp_blk_models(list(), list(), list()) -> list().
xav_a64_csp_blk_models(Blks, Bfs, Acc) ->
    case ((Blks =:= nil orelse Blks =:= []) orelse (not (is_list(Bfs) andalso Bfs =/= []))) of
        true -> lists:reverse(Acc);
        false ->
            B = al_car(Blks),
            Ba = xav_a64_csp_battrs(al_car(Bfs)),
            xav_a64_csp_blk_models(
                al_cdr(Blks),
                al_cdr(Bfs),
                al_cons(al_vec([
                    al_nth(0, B),
                    al_nth(1, B),
                    al_nth(2, B),
                    al_nth(3, B),
                    al_nth(4, B),
                    Ba,
                    al_apply(vec, al_nth(3, B)),
                    xav_air_list_has_id_p(Ba, "cold")
                ]), Acc)
            )
    end.

%% `val-ty` extended with the types of block model `b`'s parameters and destinations.
% local
% -spec xav_a64_csp_blk_types(list(), map()) -> map().
xav_a64_csp_blk_types(B, M) ->
    xav_list_fold(
        fun(Acc, Pi) -> xav_list_fold(fun(A, D) -> al_put(A, al_car(D), al_cdr(D)) end, Acc, al_nth(0, Pi)) end,
        xav_list_fold(fun(Acc_1, P) -> al_put(Acc_1, al_car(P), al_cdr(P)) end, M, al_at(B, 2)),
        al_at(B, 3)
    ).

%% Successor vector of the block models `bl`: per block the `(target-bid . args)` edges of its terminator and of the
%% `(blk ...)` operands of its instructions.
% local
% -spec xav_a64_csp_succs(list(), map()) -> list().
xav_a64_csp_succs(Bl, B2i) ->
    al_apply(vec, xav_a64_csp_rev_fold(
    fun(Acc, B) -> {values, Ok, Tg, Vs, Er} = xav_air_term_info(al_at(B, 4)),
        Edges = (case al_truthy(Ok) of
        true -> Tg;
        false -> nil
    end ++ xav_list_fold(
        fun(A, Pi) -> (A ++ xav_air_collect_blk_opnds_loop(al_nth(2, Pi), nil)) end,
        nil,
        al_at(B, 3)
    )),
        al_cons(lists:reverse(xav_list_fold(
        fun(A_1, E) -> case maps:is_key(al_car(E), B2i) of
                true -> al_cons(al_cons(maps:get(al_car(E), B2i, nil), al_cdr(E)), A_1);
                false -> A_1
            end end,
        nil,
        Edges
    )), Acc) end,
    nil,
    Bl
)).

%% Value names an instruction or terminator `pi` reads (its operands, edge arguments included).
% local
% -spec xav_a64_csp_uses(list(), boolean()) -> list().
xav_a64_csp_uses(Pi, TermP) ->
    case al_truthy(TermP) of
        true ->
            {values, Ok, Tg, Vs, Er} = xav_air_term_info(Pi),
            case al_truthy(Ok) of
                true -> Vs;
                false -> xav_air_opnds_vars_loop(al_nth(2, Pi), nil)
            end;
        false -> xav_air_opnds_vars_loop(al_nth(2, Pi), nil)
    end.

%% `fold` of `f` over `xs` consing onto a list, reversed at the end (linear in the length of `xs`).
% local
% -spec xav_a64_csp_rev_fold(any(), list(), list()) -> list().
xav_a64_csp_rev_fold(F, Acc, Xs) ->
    lists:reverse(xav_list_fold(F, Acc, Xs)).

%% Live-in sets (vector of maps) of the AIR blocks of `af`, each block's live parameters included: backward SSA
%% liveness to a fixpoint (an edge argument is a use of the predecessor's terminator when its target parameter is live,
%% block parameters are definitions of the successor). The sweeps keep the sets in a `bid -> set` map, so one sweep is
%% linear in the function size.
% local
% -spec xav_a64_csp_live_in(list()) -> list().
xav_a64_csp_live_in(Af) ->
    M = xav_a64_csp_live_iter(Af, #{}, 0),
    al_apply(vec, xav_a64_csp_map_list(M, al_wrap((al_at(Af, 6) - 1)), #{}, nil)).

%% Values of map `m` at keys 0 .. `i` in order (`dflt` for an absent key), onto `acc`.
% local
% -spec xav_a64_csp_map_list(map(), integer(), any(), list()) -> list().
xav_a64_csp_map_list(M, I, Dflt, Acc) ->
    case (I < 0) of
        true -> Acc;
        false -> xav_a64_csp_map_list(M, al_wrap((I - 1)), Dflt, al_cons(al_map_get_or(M, I, Dflt), Acc))
    end.

%% One backward sweep of xav-a64-csp-live-in, repeated until no set grows (bounded by the block count plus 2).
% local
% -spec xav_a64_csp_live_iter(list(), map(), integer()) -> map().
xav_a64_csp_live_iter(Af, Li, It) ->
    Nl = xav_a64_csp_live_sweep(Af, Li, al_wrap((al_at(Af, 6) - 1))),
    case ((It > al_wrap((al_at(Af, 6) + 2))) orelse
        al_truthy(xav_a64_csp_live_same_p(Nl, Li, al_wrap((al_at(Af, 6) - 1))))) of
        true -> Nl;
        false -> xav_a64_csp_live_iter(Af, Nl, al_wrap((It + 1)))
    end.

%% True when the live-in maps `a` and `b` hold sets of equal sizes for blocks `i` down to 0 (sets only grow).
% local
% -spec xav_a64_csp_live_same_p(map(), map(), integer()) -> boolean().
xav_a64_csp_live_same_p(A, B, I) ->
    case (I < 0) of
        true -> true;
        false -> case (not (al_len(al_map_get_or(A, I, #{})) =:= al_len(al_map_get_or(B, I, #{})))) of
            true -> nil;
            false -> xav_a64_csp_live_same_p(A, B, al_wrap((I - 1)))
        end
    end.

%% Backward sweep over blocks `i` down to 0 updating their live-in sets.
% local
% -spec xav_a64_csp_live_sweep(list(), map(), integer()) -> map().
xav_a64_csp_live_sweep(Af, Li, I) ->
    case (I < 0) of
        true -> Li;
        false -> xav_a64_csp_live_sweep(Af, al_put(Li, I, xav_a64_csp_live_entry(Af, Li, I)), al_wrap((I - 1)))
    end.

%% Values live at the entry of block `bid`, its live parameters included.
% local
% -spec xav_a64_csp_live_entry(list(), any(), integer()) -> map().
xav_a64_csp_live_entry(Af, Li, Bid) ->
    Iv = al_at(al_at(al_at(Af, 10), Bid), 6),
    xav_a64_csp_live_back(Iv, al_wrap((al_len(Iv) - 1)), -1, xav_a64_csp_live_term(Af, Li, Bid)).

%% Values live just before the terminator of block `bid`: its live-out set and the terminator's reads.
% local
% -spec xav_a64_csp_live_term(list(), any(), integer()) -> map().
xav_a64_csp_live_term(Af, Li, Bid) ->
    xav_list_fold(
        fun(M, U) -> al_put(M, U, true) end,
        xav_a64_csp_live_out(Af, Li, Bid),
        xav_a64_csp_term_uses(Af, Li, al_at(al_at(al_at(Af, 10), Bid), 4))
    ).

%% Value names terminator `term` reads under the live-in sets `li`: its operands outside its edges and every edge
%% argument whose target parameter is live (an argument of a dead parameter is no use, the register allocator drops it).
% local
% -spec xav_a64_csp_term_uses(list(), any(), list()) -> list().
xav_a64_csp_term_uses(Af, Li, Term) ->
    {values, Ok, Tg, Vs, Er} = xav_air_term_info(Term),
    case (not al_truthy(Ok)) of
        true -> xav_air_opnds_vars_loop(al_nth(2, Term), nil);
        false ->
            xav_list_fold(
                fun(Acc, E) -> Sb = al_map_get_or(al_at(Af, 2), al_car(E), -1),
                    Ps = case (Sb >= 0) of
                        true -> al_at(al_at(al_at(Af, 10), Sb), 2);
                        false -> nil
                    end,
                    Lv = case (Sb >= 0) of
                        true -> xav_a64_csp_li_at(Li, Sb);
                        false -> #{}
                    end,
                    xav_a64_csp_edge_uses(al_cdr(E), Ps, Lv, (Sb < 0), Acc) end,
                xav_list_fold(
                    fun(Acc_1, E_1) -> xav_a64_csp_msub(Acc_1, xav_air_opnds_vars_loop(al_cdr(E_1), nil)) end,
                    Vs,
                    Tg
                ),
                Tg
            )
    end.

%% `acc` with the variables of the edge arguments `as` whose parameter of `ps` is live in `lv` (all when `all-p`).
% local
% -spec xav_a64_csp_edge_uses(any(), list(), map(), boolean(), list()) -> list().
xav_a64_csp_edge_uses(As, Ps, Lv, AllP, Acc) ->
    case (not (is_list(As) andalso As =/= [])) of
        true -> Acc;
        false ->
            xav_a64_csp_edge_uses(
                al_cdr(As),
                case (is_list(Ps) andalso Ps =/= []) of
                    true -> al_cdr(Ps);
                    false -> nil
                end,
                Lv,
                AllP,
                case (al_truthy(AllP) orelse
                    (not (is_list(Ps) andalso Ps =/= [])) orelse
                    maps:is_key(al_car(al_car(Ps)), Lv)) of
                    true -> (xav_air_opnd_vars(al_car(As), nil) ++ Acc);
                    false -> Acc
                end
            )
    end.

%% `xs` without one occurrence of each element of `ys`.
% local
% -spec xav_a64_csp_msub(list(), list()) -> list().
xav_a64_csp_msub(Xs, Ys) ->
    case (Ys =:= nil orelse Ys =:= []) of
        true -> Xs;
        false -> xav_a64_csp_msub(xav_a64_csp_del1(Xs, al_car(Ys)), al_cdr(Ys))
    end.

%% `xs` without its first occurrence of `y`.
% local
% -spec xav_a64_csp_del1(list(), any()) -> list().
xav_a64_csp_del1(Xs, Y) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= Y) of
            true -> al_cdr(Xs);
            false -> al_cons(al_car(Xs), xav_a64_csp_del1(al_cdr(Xs), Y))
        end
    end.

%% Live-in set of block `i` from the live-in sets `li` (the final vector, or the sweep's map).
% local
% -spec xav_a64_csp_li_at(any(), integer()) -> map().
xav_a64_csp_li_at(Li, I) ->
    case (is_tuple(Li) andalso element(1, Li) =:= al_vec) of
        true -> al_at(Li, I);
        false -> al_map_get_or(Li, I, #{})
    end.

%% Live-out set of block `bid`: the union of its successors' live-in sets without their parameters.
% local
% -spec xav_a64_csp_live_out(list(), any(), integer()) -> map().
xav_a64_csp_live_out(Af, Li, Bid) ->
    xav_list_fold(
        fun(M, E) -> Ps = al_at(al_at(al_at(Af, 10), al_car(E)), 2),
            al_map_fold(fun(A, K, V) -> case al_truthy(xav_a64_csp_alist(K, Ps)) of
                true -> A;
                false -> al_put(A, K, true)
            end end, M, xav_a64_csp_li_at(Li, al_car(E))) end,
        #{},
        al_at(al_at(Af, 7), Bid)
    ).

%% Values live just after instruction `idx` of block `bid` (-1: the block entry, block parameters removed).
% local
% -spec xav_a64_csp_live_before(list(), any(), integer(), integer()) -> map().
xav_a64_csp_live_before(Af, Li, Bid, Idx) ->
    B = al_at(al_at(Af, 10), Bid),
    Iv = al_at(B, 6),
    L0 = xav_a64_csp_live_term(Af, Li, Bid),
    L1 = xav_a64_csp_live_back(Iv, al_wrap((al_len(Iv) - 1)), Idx, L0),
    case (Idx < 0) of
        true -> xav_list_fold(fun(M, P) -> maps:remove(al_car(P), M) end, L1, al_at(B, 2));
        false -> L1
    end.

%% Backward liveness over instructions iv[k] down to (excluding) `stop`.
% local
% -spec xav_a64_csp_live_back(list(), integer(), integer(), map()) -> map().
xav_a64_csp_live_back(Iv, K, Stop, Live) ->
    case (K =< Stop) of
        true -> Live;
        false ->
            Pi = al_at(Iv, K),
            L1 = xav_list_fold(fun(M, D) -> maps:remove(al_car(D), M) end, Live, al_nth(0, Pi)),
            xav_a64_csp_live_back(
                Iv,
                al_wrap((K - 1)),
                Stop,
                xav_list_fold(fun(M_1, U) -> al_put(M_1, U, true) end, L1, xav_a64_csp_uses(Pi, nil))
            )
    end.

%% `L(c)`: names of the values live across instruction `idx` of block `bid` (live after it, its own results removed).
% -spec xav_a64_csp_live_across(list(), list(), integer(), integer()) -> list().
xav_a64_csp_live_across(Af, Li, Bid, Idx) ->
    case ((Bid < 0) orelse (Idx < 0) orelse (Idx >= al_len(al_at(al_at(al_at(Af, 10), Bid), 6)))) of
        true -> nil;
        false -> xav_a64_csp_live_across_ins(Af, Li, Bid, Idx)
    end.

%% xav-a64-csp-live-across of an instruction (not a terminator) position.
% local
% -spec xav_a64_csp_live_across_ins(list(), list(), integer(), integer()) -> list().
xav_a64_csp_live_across_ins(Af, Li, Bid, Idx) ->
    B = al_at(al_at(Af, 10), Bid),
    Pi = al_at(al_at(B, 6), Idx),
    L = xav_list_fold(
        fun(M, D) -> maps:remove(al_car(D), M) end,
        xav_a64_csp_live_before(Af, Li, Bid, Idx),
        al_nth(0, Pi)
    ),
    maps:keys(L).

%% Parsed AIR instruction `idx` of block `bid` (the terminator when `idx` is the instruction count), or nil.
% local
% -spec xav_a64_csp_air_ins(list(), integer(), integer()) -> any().
xav_a64_csp_air_ins(Af, Bid, Idx) ->
    case ((Bid < 0) orelse (Bid >= al_at(Af, 6))) of
        true -> nil;
        false ->
            B = al_at(al_at(Af, 10), Bid),
            case (Idx < 0) of
                true -> nil;
                false -> case (Idx < al_len(al_at(B, 6))) of
                    true -> al_at(al_at(B, 6), Idx);
                    false -> case (Idx =:= al_len(al_at(B, 6))) of
                        true -> al_at(B, 4);
                        false -> nil
                    end
                end
            end
    end.

%% True for the AIR call opcodes with a machine call per lowering path.
% local
% -spec xav_a64_csp_call_op_p(any()) -> boolean().
xav_a64_csp_call_op_p(Op) ->
    member(Op, ["call", "call.u", "call.rt", "call.clo", "h.mv.call", "call.ext", "call.ext.raw"]).

%% Recomputed safepoint bit of AIR call `pi` (the verifier's copy of the MIR rules): `call.ext*` none; `call.rt` none
%% for a nogc routine or a pure `(nogc ...)` attribute without `safepoint`; `call` / `call.u` none for a no-heap-regs
%% callee without `safepoint`; every other call one.
% -spec xav_a64_csp_air_sp(list(), list()) -> integer().
xav_a64_csp_air_sp(Prep, Pi) ->
    Op = al_nth(1, Pi),
    C = xav_a64_csp_callee(al_nth(2, Pi)),
    SpAttr = xav_air_clauses_has_attr_p(al_nth(3, Pi), "safepoint"),
    case al_truthy(member(Op, ["call.ext", "call.ext.raw"])) of
        true -> 0;
        false -> case (Op =:= "call.rt") of
            true -> case ((not al_truthy(SpAttr)) andalso
                (maps:is_key(C, al_at(Prep, 6)) orelse al_truthy(xav_a64_csp_pure_nogc_p(al_nth(3, Pi))))) of
                true -> 0;
                false -> 1
            end;
            false -> case al_truthy(member(Op, ["call", "call.u"])) of
                true -> case ((not al_truthy(SpAttr)) andalso maps:is_key(C, al_at(Prep, 3))) of
                    true -> 0;
                    false -> 1
                end;
                false -> 1
            end
        end
    end.

%% True when the instruction clauses `cls` carry a non-empty `(attr nogc ...)` whose effect masks clear alloc, move
%% and hp (bits 4, 8 and 16, as xa-air-v-attr-eff-mask reads them).
% local
% -spec xav_a64_csp_pure_nogc_p(any()) -> boolean().
xav_a64_csp_pure_nogc_p(Cls) ->
    Ng = xav_list_fold(
        fun(Acc, C) -> case ((Acc =:= nil orelse Acc =:= []) andalso
                (is_list(C) andalso C =/= []) andalso
                (xav_a64_csp_head(C) =:= "attr") andalso
                al_pairp(al_cdr(C)) andalso
                (xav_a64_csp_atom(al_nth(1, C)) =:= "nogc") andalso
                al_pairp(al_cdr(al_cdr(C)))) of
                true -> al_cdr(al_cdr(C));
                false -> Acc
            end end,
        nil,
        case (is_list(Cls) andalso Cls =/= []) of
            true -> Cls;
            false -> nil
        end
    ),
    ((is_list(Ng) andalso Ng =/= []) andalso
        (not al_null(al_car(Ng))) andalso
        ((xav_a64_csp_eff_mask(Cls, 0) band 28) =:= 0)).

%% Union of the numeric effect masks of an attribute list: `(eff N)` / `(effects N)` and `(attr eff N)` clauses.
% local
% -spec xav_a64_csp_eff_mask(any(), integer()) -> integer().
xav_a64_csp_eff_mask(Xs, Acc) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> Acc;
        false -> case al_truthy(begin
            C = al_car(Xs),
            case (is_list(C) andalso C =/= []) of
                true ->
                    case al_truthy(member(xav_a64_csp_head(C), ["eff", "effects"])) of
                        true ->
                            case al_pairp(al_cdr(C)) of true -> fixnump(al_nth(1, C)); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end
        end) of
            true -> xav_a64_csp_eff_mask(al_cdr(Xs), (Acc bor al_nth(1, al_car(Xs))));
            false -> case al_truthy(begin
                C_1 = al_car(Xs),
                case (is_list(C_1) andalso C_1 =/= []) of
                    true ->
                        case (xav_a64_csp_head(C_1) =:= "attr") of
                            true ->
                                case (xav_list_len(C_1) =:= 3) of
                                    true ->
                                        case al_truthy(member(xav_a64_csp_atom(al_nth(1, C_1)), ["eff", "effects"])) of
                                            true ->
                                                fixnump(al_nth(2, C_1));
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end
            end) of
                true -> xav_a64_csp_eff_mask(al_cdr(Xs), (Acc bor al_nth(2, al_car(Xs))));
                false -> xav_a64_csp_eff_mask(al_cdr(Xs), Acc)
            end
        end
    end.

%% True when AIR instruction `(bid, idx)` of `af` is an eligible A1 cold safepoint call: `call`, `call.u` or `call.rt`
%% with a recomputed safepoint, in a cold block of a function without handler, catch or arena region (or `isr` /
%% `acr-preempt` attribute).
% -spec xav_a64_csp_eligible_p(list(), list(), integer(), integer()) -> boolean().
xav_a64_csp_eligible_p(Prep, Af, Bid, Idx) ->
    Pi = xav_a64_csp_air_ins(Af, Bid, Idx),
    case al_truthy(al_at(Af, 8)) of
        true ->
            case (is_list(Pi) andalso Pi =/= []) of
                true ->
                    case (Idx < al_len(al_at(al_at(al_at(Af, 10), Bid), 6))) of
                        true ->
                            case al_truthy(member(al_nth(1, Pi), ["call", "call.u", "call.rt"])) of
                                true ->
                                    case al_truthy(al_at(al_at(al_at(Af, 10), Bid), 7)) of
                                        true ->
                                            (xav_a64_csp_air_sp(Prep, Pi) =:= 1);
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

%% True for a frame address token `(f . OFF)` or `fpu`.
% local
% -spec xav_a64_csp_frame_tok_p(any()) -> boolean().
xav_a64_csp_frame_tok_p(X) ->
    ((X =:= fpu) orelse ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= f))).

%% Join of two tokens: equal tokens stay, two value tokens keep the names they share (weak unless both are strong), `clob` and
%% `undef` dominate, mixing a frame address with anything else gives `fpu` (a store through it fails closed), two
%% different words no path makes a heap pointer (xav-a64-csp-fxk-p) join to `fxk`, two other GC-safe words
%% (xav-a64-csp-gc-safe-p over the GC-safe value names `gcs`) join to `gcok` (a word the
%% collector may scan, of no known value), any other mix `unk`.
% local
% -spec xav_a64_csp_tjoin(any(), any(), map()) -> any().
xav_a64_csp_tjoin(A, B, Gcs) ->
    case (A =:= B) of
        true -> A;
        false -> case (al_pairp(xav_a64_csp_tnames(A)) andalso
            al_pairp(xav_a64_csp_tnames(B)) andalso
            al_pairp(xav_a64_csp_tinter(xav_a64_csp_tnames(A), xav_a64_csp_tnames(B)))) of
            true -> Inter = xav_a64_csp_tinter(xav_a64_csp_tnames(A), xav_a64_csp_tnames(B)),
            Res = xav_a64_csp_tmk(
                case (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) andalso
                    al_truthy(xav_a64_csp_tag0_p(B, Gcs)) andalso
                    ((al_car(A) =:= f0) orelse
                        (al_car(B) =:= f0) orelse
                        (not al_truthy(xav_a64_csp_tag0_p(xav_a64_csp_tmk(w, Inter), Gcs))))) of
                    true -> f0;
                    false -> case ((al_car(A) =:= v) andalso (al_car(B) =:= v)) of
                        true -> v;
                        false -> w
                    end
                end,
                Inter
            ),
            case ((al_truthy(xav_a64_csp_dp_join_p(A, Gcs)) orelse al_truthy(xav_a64_csp_dp_join_p(B, Gcs))) andalso
                (not al_truthy(xav_a64_csp_dp_join_p(Res, Gcs)))) of
                true ->
                    case (al_truthy(xav_a64_csp_gc_safe_p(A, Gcs)) andalso al_truthy(xav_a64_csp_gc_safe_p(B, Gcs))) of
                        true -> gcok;
                        false -> dp
                    end;
                false -> Res
            end;
            false -> case ((A =:= clob) orelse (B =:= clob)) of
                true -> clob;
                false -> case ((A =:= stale) orelse (B =:= stale)) of
                    true -> stale;
                    false -> case ((A =:= undef) orelse (B =:= undef)) of
                        true -> undef;
                        false -> case (al_truthy(xav_a64_csp_frame_tok_p(A)) orelse al_truthy(xav_a64_csp_frame_tok_p(B))) of
                            true -> fpu;
                            false -> case (al_truthy(xav_a64_csp_tc_tok_p(A)) orelse al_truthy(xav_a64_csp_tc_tok_p(B))) of
                                true -> tcu;
                                false -> case (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) andalso al_truthy(xav_a64_csp_tag0_p(B, Gcs))) of
                                    true -> tag0;
                                    false -> case (al_truthy(xav_a64_csp_fxk_p(A, Gcs)) andalso al_truthy(xav_a64_csp_fxk_p(B, Gcs))) of
                                        true -> fxk;
                                        false -> case (al_truthy(xav_a64_csp_gc_safe_p(A, Gcs)) andalso al_truthy(xav_a64_csp_gc_safe_p(B, Gcs))) of
                                            true -> gcok;
                                            false -> case ((al_truthy(xav_a64_csp_gc_safe_p(A, Gcs)) orelse
                                                    (A =:= eroot) orelse
                                                    ((is_list(A) andalso A =/= []) andalso
                                                        (al_car(A) =:= e) andalso
                                                        (al_cdr(A) >= 19) andalso
                                                        (al_cdr(A) =< 22))) andalso
                                                (al_truthy(xav_a64_csp_gc_safe_p(B, Gcs)) orelse
                                                    (B =:= eroot) orelse
                                                    ((is_list(B) andalso B =/= []) andalso
                                                        (al_car(B) =:= e) andalso
                                                        (al_cdr(B) >= 19) andalso
                                                        (al_cdr(B) =< 22)))) of
                                                true -> eroot;
                                                false -> case (al_truthy(xav_a64_csp_dp_join_p(A, Gcs)) orelse al_truthy(xav_a64_csp_dp_join_p(B, Gcs))) of
                                                    true -> dp;
                                                    false -> unk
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

%% True for a word no path makes a heap pointer: nil, t, a fixnum constant, a `b1` value or tag-0 fixnum (`gcs` maps
%% their names to `b1`/`tag0`, xav-a64-csp-gc-names), `tag0`, or `fxk` (a join of such words).
% local
% -spec xav_a64_csp_fxk_p(any(), map()) -> boolean().
xav_a64_csp_fxk_p(X, Gcs) ->
    case ((X =:= fxk) orelse (X =:= tag0)) of
        true -> true;
        false -> case (not (is_list(X) andalso X =/= [])) of
            true -> nil;
            false -> case (al_car(X) =:= f0) of
                true -> true;
                false -> case (al_car(X) =:= csel) of
                    true -> case al_truthy(xav_a64_csp_fxk_p(al_nth(1, X), Gcs)) of
                        true ->
                            xav_a64_csp_fxk_p(al_nth(2, X), Gcs);
                        false -> nil
                    end;
                    false -> case (al_car(X) =:= k) of
                        true -> ((al_cdr(X) =:= 7) orelse (al_cdr(X) =:= 15) orelse ((al_cdr(X) band 7) =:= 0));
                        false -> case al_truthy(member(al_car(X), [v, w])) of
                            true -> Ns = xav_a64_csp_tnames(X),
                            case (is_list(Ns) andalso Ns =/= []) of
                                true ->
                                    case al_truthy(xav_list_fold(
                                        fun(Acc, Nm) -> case Acc of
                                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                _ ->
                                                    (not al_null(member(al_map_get_or(Gcs, Nm, nil), [b1, tag0])))
                                            end end,
                                        nil,
                                        Ns
                                    )) of
                                        true ->
                                            xav_list_fold(
                                                fun(Acc_1, Nm_1) -> case al_truthy(Acc_1) of
                                                        true ->
                                                            (not (al_map_get_or(Gcs, Nm_1, nil) =:= true));
                                                        false -> nil
                                                    end end,
                                                true,
                                                Ns
                                            );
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
    end.

%% True for a token a GC slot may hold: nil or a fixnum constant, `gcok`, `fxk`, `tag0`, or a value whose name is in `gcs`
%% (`val`, `b1`, and `tag0` values by identity class, xav-a64-csp-gc-names).
% local
% -spec xav_a64_csp_gc_safe_p(any(), map()) -> boolean().
xav_a64_csp_gc_safe_p(X, Gcs) ->
    case ((X =:= gcok) orelse (X =:= fxk) orelse (X =:= tag0)) of
        true -> true;
        false -> case (not (is_list(X) andalso X =/= [])) of
            true -> nil;
            false -> case (al_car(X) =:= f0) of
                true -> true;
                false -> case (al_car(X) =:= csel) of
                    true -> case al_truthy(xav_a64_csp_gc_safe_p(al_nth(1, X), Gcs)) of
                        true ->
                            xav_a64_csp_gc_safe_p(al_nth(2, X), Gcs);
                        false -> nil
                    end;
                    false -> case (al_car(X) =:= k) of
                        true -> ((al_cdr(X) =:= 7) orelse (al_cdr(X) =:= 15) orelse ((al_cdr(X) band 7) =:= 0));
                        false -> case al_truthy(member(al_car(X), [v, w])) of
                            true -> xav_list_fold(
                                fun(Acc, Nm) -> case Acc of
                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                        _ ->
                                            maps:is_key(Nm, Gcs)
                                    end end,
                                nil,
                                xav_a64_csp_tnames(X)
                            );
                            false -> nil
                        end
                    end
                end
            end
        end
    end.

%% Value names of a value token: `(v . NAME)` / `(w . NAME)` / `(f0 . NAME)` (strong / weak / tag-000), or
%% `(kind . (NAME ...))` for the several SSA values whose bits one word holds; nil for any other token.
% local
% -spec xav_a64_csp_tnames(any()) -> list().
xav_a64_csp_tnames(X) ->
    case (not ((is_list(X) andalso X =/= []) andalso
        ((al_car(X) =:= v) orelse (al_car(X) =:= w) orelse (al_car(X) =:= f0)))) of
        true -> nil;
        false -> case is_list(al_cdr(X)) of
            true -> [al_cdr(X)];
            false -> al_cdr(X)
        end
    end.

%% Value token of kind `kind` over the names `ns` (deduplicated and sorted, so equal sets are equal tokens), `unk` when
%% empty.
% local
% -spec xav_a64_csp_tmk(any(), list()) -> any().
xav_a64_csp_tmk(Kind, Ns) ->
    Ss = xav_list_fold(fun(Acc, Nm) -> xav_a64_csp_sins(Acc, Nm) end, nil, Ns),
    case (Ss =:= nil orelse Ss =:= []) of
        true -> unk;
        false -> case al_null(al_cdr(Ss)) of
            true -> al_cons(Kind, al_car(Ss));
            false -> al_cons(Kind, Ss)
        end
    end.

%% Sorted string list `xs` with `nm` inserted once.
% local
% -spec xav_a64_csp_sins(list(), any()) -> list().
xav_a64_csp_sins(Xs, Nm) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> [Nm];
        false -> case (al_car(Xs) =:= Nm) of
            true -> Xs;
            false -> case al_truthy(xav_a64_csp_str_lt(Nm, al_car(Xs), 0)) of
                true -> al_cons(Nm, Xs);
                false -> al_cons(al_car(Xs), xav_a64_csp_sins(al_cdr(Xs), Nm))
            end
        end
    end.

%% True when string `a` sorts before `b` (bytewise from `i`, a prefix first).
% local
% -spec xav_a64_csp_str_lt(string(), string(), integer()) -> boolean().
xav_a64_csp_str_lt(A, B, I) ->
    case (I >= al_len(B)) of
        true -> nil;
        false -> case (I >= al_len(A)) of
            true -> true;
            false -> case (al_at(A, I) < al_at(B, I)) of
                true -> true;
                false -> case (al_at(A, I) > al_at(B, I)) of
                    true -> nil;
                    false -> xav_a64_csp_str_lt(A, B, al_wrap((I + 1)))
                end
            end
        end
    end.

%% Names of `a` also in `b`.
% local
% -spec xav_a64_csp_tinter(list(), list()) -> list().
xav_a64_csp_tinter(A, B) ->
    xav_list_fold(
        fun(Acc, Nm) -> case al_truthy(member(Nm, B)) of
                true -> al_cons(Nm, Acc);
                false -> Acc
            end end,
        nil,
        A
    ).

%% True when value token `x` names `nm`.
% local
% -spec xav_a64_csp_tok_has_p(any(), any()) -> boolean().
xav_a64_csp_tok_has_p(X, Nm) ->
    (not al_null(member(Nm, xav_a64_csp_tnames(X)))).

%% Entry state of a function: registers hold their entry values, x28 the TC base, x29 the frame base, frame unwritten.
% local
% -spec xav_a64_csp_st_entry() -> list().
xav_a64_csp_st_entry() ->
    xav_a64_csp_st_fill(
        0,
        [#{}, undef, #{}],
        fun(R) -> case (R =:= 29) of
                true -> al_cons(f, 0);
                false -> case (R =:= 28) of
                    true -> al_cons(tc, 0);
                    false -> case (R =:= 31) of
                        true -> unk;
                        false -> al_cons(e, R)
                    end
                end
            end end
    ).

%% State of a block reached only by the unwinder or an address (no CFG predecessor): every token unknown.
% local
% -spec xav_a64_csp_st_unknown() -> list().
xav_a64_csp_st_unknown() ->
    xav_a64_csp_st_fill(
        0,
        [#{}, unk, #{}],
        fun(R) -> case (R =:= 29) of
                true -> al_cons(f, 0);
                false -> case (R =:= 28) of
                    true -> al_cons(tc, 0);
                    false -> unk
                end
            end end
    ).

%% 67-slot state with register `r < 64` set by `f` and the three trailing slots `tail`, built from index `r`.
% local
% -spec xav_a64_csp_st_fill(integer(), list(), fun((integer()) -> any())) -> list().
xav_a64_csp_st_fill(R, Tail, F) ->
    al_apply(vec, (xav_a64_csp_st_regs(63, F, nil) ++ Tail)).

%% Register tokens `f(0) .. f(r)` as a list.
% local
% -spec xav_a64_csp_st_regs(integer(), fun((integer()) -> any()), list()) -> list().
xav_a64_csp_st_regs(R, F, Acc) ->
    case (R < 0) of
        true -> Acc;
        false -> xav_a64_csp_st_regs(al_wrap((R - 1)), F, al_cons(F(R), Acc))
    end.

%% Join of two states (slot by slot; frame words absent on one side read as its absent-word token; `kmap` intersected).
% local
% -spec xav_a64_csp_st_join(list(), list(), map()) -> list().
xav_a64_csp_st_join(A, B, Gcs) ->
    Da = al_at(A, 65),
    Db = al_at(B, 65),
    Fa = al_at(A, 64),
    Fb = al_at(B, 64),
    Ka = al_at(A, 66),
    Kb = al_at(B, 66),
    Tda = al_map_get_or(Fa, 1000000, unk),
    Tdb = al_map_get_or(Fb, 1000000, unk),
    Fm = case ((Fa =:= Fb) andalso (Da =:= Db)) of
        true -> Fa;
        false -> al_map_fold(fun(M, K, T1) -> case maps:is_key(K, Fb) of
        true -> M;
        false ->
            J1 = xav_a64_csp_tjoin(
                T1,
                case (K >= 1000000) of
                    true -> Tdb;
                    false -> Db
                end,
                Gcs
            ),
            case (J1 =:= T1) of
                true -> M;
                false -> al_put(M, K, J1)
            end
    end end, al_map_fold(fun(M_1, K_1, T2) -> T1_1 = al_map_get_or(Fa, K_1, case (K_1 >= 1000000) of
    true -> Tda;
    false -> Da
end),
    J1_1 = xav_a64_csp_tjoin(T1_1, T2, Gcs),
    case (maps:is_key(K_1, Fa) andalso (J1_1 =:= T1_1)) of
        true -> M_1;
        false -> al_put(M_1, K_1, J1_1)
    end end, Fa, Fb), Fa)
    end,
    Km = case (Ka =:= Kb) of
        true -> Ka;
        false -> case ((al_len(Ka) =:= 0) orelse (al_len(Kb) =:= 0)) of
            true -> #{};
            false -> al_map_fold(fun(M_2, R, C1) -> case (maps:is_key(R, Kb) andalso (C1 =:= maps:get(R, Kb, nil))) of
        true -> al_put(M_2, R, C1);
        false -> M_2
    end end, #{}, Ka)
        end
    end,
    al_put(al_put(al_put(xav_a64_csp_reg_join(A, B, 0, A, Gcs), 64, Fm), 65, xav_a64_csp_tjoin(Da, Db, Gcs)), 66, Km).

%% `acc` with registers [r, 64) joined from `a` and `b`.
% local
% -spec xav_a64_csp_reg_join(list(), list(), integer(), list(), map()) -> list().
xav_a64_csp_reg_join(A, B, R, Acc, Gcs) ->
    case (R >= 64) of
        true -> Acc;
        false -> case (al_at(A, R) =:= al_at(B, R)) of
            true -> xav_a64_csp_reg_join(A, B, al_wrap((R + 1)), Acc, Gcs);
            false -> xav_a64_csp_reg_join(
                A,
                B,
                al_wrap((R + 1)),
                al_put(Acc, R, xav_a64_csp_tjoin(al_at(A, R), al_at(B, R), Gcs)),
                Gcs
            )
        end
    end.

%% True when states `a` and `b` are equal.
% local
% -spec xav_a64_csp_st_eq_p(list(), list()) -> boolean().
xav_a64_csp_st_eq_p(A, B) ->
    case al_truthy(xav_a64_csp_reg_eq_p(A, B, 0)) of
        true ->
            case (al_at(A, 65) =:= al_at(B, 65)) of
                true ->
                    case (al_len(al_at(A, 64)) =:= al_len(al_at(B, 64))) of
                        true ->
                            case (al_len(al_at(A, 66)) =:= al_len(al_at(B, 66))) of
                                true ->
                                    case al_truthy(al_map_fold(fun(Ok, K, T1) -> case al_truthy(Ok) of true -> (T1 =:= al_map_get_or(al_at(B, 64), K, none)); false -> nil end end, true, al_at(A, 64))) of
                                        true ->
                                            al_map_fold(fun(Ok_1, R, C1) -> case al_truthy(Ok_1) of
        true ->
            (maps:is_key(R, al_at(B, 66)) andalso (C1 =:= maps:get(R, al_at(B, 66), nil)));
        false -> nil
    end end, true, al_at(A, 66));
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

%% True when the register slots [r, 64) of `a` and `b` are equal.
% local
% -spec xav_a64_csp_reg_eq_p(list(), list(), integer()) -> boolean().
xav_a64_csp_reg_eq_p(A, B, R) ->
    case (R >= 64) of
        true -> true;
        false -> case (not (al_at(A, R) =:= al_at(B, R))) of
            true -> nil;
            false -> xav_a64_csp_reg_eq_p(A, B, al_wrap((R + 1)))
        end
    end.

%% State `st` renamed by the alist `pairs`, all at once. A `(from . to)` entry of value tokens adds the name of `to` to
%% every word holding `from`'s name (the edge argument keeps its own: it may still be live); a token entry (`(e . r)`,
%% the entry registers) replaces the token. A `(slot from . to)` entry names only register `slot`, when it holds
%% `from`'s name or, for `from` = `(c . gc-names)` (a constant `val` argument, which the allocator may take from any
%% register known to hold it), any GC-safe word, or, for `(sel . 0)`, a fresh word (the branchless select of two edges);
%% else, the parameter not in its register, it acts like a plain entry. Every parameter name is first dropped from
%% every word (it is redefined on this edge).
% local
% -spec xav_a64_csp_rename(list(), list(), map()) -> list().
xav_a64_csp_rename(St, Pairs, Gcs) ->
    case (Pairs =:= nil orelse Pairs =:= []) of
        true -> St;
        false ->
            Tn = fun(Pr) -> case al_truthy(fixnump(al_car(Pr))) of
                    true -> al_cdr(al_cdr(al_cdr(Pr)));
                    false -> al_cdr(al_cdr(Pr))
                end end,
            Hits = xav_list_fold(
                fun(M, Pr_1) -> X = case (not al_truthy(fixnump(al_car(Pr_1)))) of
                        true -> nil;
                        false -> case (al_car(Pr_1) >= 0) of
                            true -> al_at(St, al_car(Pr_1));
                            false -> al_map_get_or(al_at(St, 64), al_car(Pr_1), al_at(St, 65))
                        end
                    end,
                    Fr = case al_truthy(fixnump(al_car(Pr_1))) of
                        true -> al_car(al_cdr(Pr_1));
                        false -> nil
                    end,
                    case (not al_truthy(fixnump(al_car(Pr_1)))) of
                        true -> M;
                        false -> case (al_pairp(xav_a64_csp_tnames(Fr)) andalso
                            al_truthy(xav_a64_csp_tok_has_p(X, al_car(xav_a64_csp_tnames(Fr))))) of
                            true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                            false -> case ((is_list(Fr) andalso Fr =/= []) andalso (al_car(Fr) =:= k) andalso (X =:= Fr)) of
                                true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                                false -> case ((is_list(Fr) andalso Fr =/= []) andalso
                                    (al_car(Fr) =:= c) andalso
                                    al_truthy(xav_a64_csp_gc_safe_p(X, al_cdr(Fr)))) of
                                    true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                                    false -> case ((is_list(Fr) andalso Fr =/= []) andalso
                                        (al_car(Fr) =:= c0) andalso
                                        al_truthy(xav_a64_csp_tag0_p(X, al_cdr(Fr)))) of
                                        true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                                        false -> case ((is_list(Fr) andalso Fr =/= []) andalso
                                            (al_car(Fr) =:= cf) andalso
                                            al_truthy(xav_a64_csp_fxk_p(X, al_cdr(Fr)))) of
                                            true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                                            false -> case ((is_list(Fr) andalso Fr =/= []) andalso
                                                (al_car(Fr) =:= sel) andalso
                                                al_truthy(xav_a64_csp_sel_match_p(X, al_cdr(Fr), Gcs))) of
                                                true -> al_put(M, al_car(Pr_1), Tn(Pr_1));
                                                false -> M
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end end,
                #{},
                Pairs
            ),
            Ph = al_map_fold(fun(M_1, K, X_1) -> al_put(M_1, X_1, true) end, #{}, Hits),
            Ent = xav_list_fold(
                fun(Acc, Pr_2) -> Fr_1 = case al_truthy(fixnump(al_car(Pr_2))) of
                        true -> al_car(al_cdr(Pr_2));
                        false -> al_car(Pr_2)
                    end,
                    To = case al_truthy(fixnump(al_car(Pr_2))) of
                        true -> al_cdr(al_cdr(Pr_2));
                        false -> al_cdr(Pr_2)
                    end,
                    Fn = xav_a64_csp_tnames(Fr_1),
                    case ((not al_truthy(fixnump(al_car(Pr_2)))) andalso
                        (is_list(Fr_1) andalso Fr_1 =/= []) andalso
                        al_truthy(member(al_car(Fr_1), [e, k]))) of
                        true -> Tm = al_at(Acc, 1),
                        T1 = case (maps:is_key(Fr_1, Tm) andalso (is_list(To) andalso To =/= []) andalso is_list(al_cdr(To))) of
                            true -> xav_a64_csp_tok_add(maps:get(Fr_1, Tm, nil), al_cdr(To));
                            false -> To
                        end,
                        al_vec([al_at(Acc, 0), al_put(Tm, Fr_1, T1), al_at(Acc, 2)]);
                        false -> case (Fn =:= nil orelse Fn =:= []) of
                            true -> al_vec([
                                al_at(Acc, 0),
                                al_at(Acc, 1),
                                case (is_list(To) andalso To =/= []) of
                                    true -> al_put(al_at(Acc, 2), al_cdr(To), true);
                                    false -> al_at(Acc, 2)
                                end
                            ]);
                            false -> case (al_truthy(fixnump(al_car(Pr_2))) andalso maps:is_key(al_cdr(To), Ph)) of
                                true -> al_vec([al_at(Acc, 0), al_at(Acc, 1), al_put(al_at(Acc, 2), al_cdr(To), true)]);
                                false -> al_vec([
                                    al_put(al_at(Acc, 0), al_car(Fn), xav_a64_csp_sins(al_map_get_or(al_at(Acc, 0), al_car(Fn), nil), al_cdr(To))),
                                    al_at(Acc, 1),
                                    al_put(al_at(Acc, 2), al_cdr(To), true)
                                ])
                            end
                        end
                    end end,
                al_vec([#{}, #{}, #{}]),
                Pairs
            ),
            Rn = fun(X_2) -> xav_a64_csp_ren_tok(X_2, al_at(Ent, 0), al_at(Ent, 1), al_at(Ent, 2), Gcs) end,
            S1 = al_put(xav_a64_csp_st_map_regs(St, 0, Rn), 64, al_map_fold(fun(M_2, K_1, T1_1) -> al_put(M_2, K_1, Rn(T1_1)) end, #{}, al_at(St, 64))),
            al_map_fold(fun(S2, K_2, Nm) -> case (K_2 >= 0) of
        true -> al_put(S2, K_2, xav_a64_csp_tok_add(al_at(S2, K_2), Nm));
        false -> al_put(S2, 64, al_put(al_at(S2, 64), K_2, xav_a64_csp_tok_add(al_map_get_or(al_at(S2, 64), K_2, unk), Nm)))
    end end, S1, Hits)
    end.

%% Token `x` renamed (xav-a64-csp-rename): a replaced entry token, or a value token without the redefined names `tos`
%% and with every name `gm` maps one of its names to (preserving `fxk`/`gcok` if the last name of a GC-safe word is
%% dropped); any other token unchanged.
% local
% -spec xav_a64_csp_ren_tok(any(), map(), map(), map(), map()) -> any().
xav_a64_csp_ren_tok(X, Gm, Tm, Tos, Gcs) ->
    Ns = xav_a64_csp_tnames(X),
    case ((is_list(X) andalso X =/= []) andalso maps:is_key(X, Tm)) of
        true -> maps:get(X, Tm, nil);
        false -> case (Ns =:= nil orelse Ns =:= []) of
            true -> X;
            false -> R = xav_a64_csp_tmk(
                al_car(X),
                xav_list_fold(
                    fun(Acc, Nm) -> (al_map_get_or(Gm, Nm, nil) ++ case maps:is_key(Nm, Tos) of
                        true -> Acc;
                        false -> al_cons(Nm, Acc)
                    end) end,
                    nil,
                    Ns
                )
            ),
            case ((not (R =:= unk)) andalso
                ((not al_truthy(xav_a64_csp_dp_join_p(X, Gcs))) orelse al_truthy(xav_a64_csp_dp_join_p(R, Gcs)))) of
                true -> R;
                false -> case al_truthy(xav_a64_csp_tag0_p(X, Gcs)) of
                    true -> tag0;
                    false -> case al_truthy(xav_a64_csp_fxk_p(X, Gcs)) of
                        true -> fxk;
                        false -> case al_truthy(xav_a64_csp_gc_safe_p(X, Gcs)) of
                            true -> gcok;
                            false -> unk
                        end
                    end
                end
            end
        end
    end.

%% Token `x` with the name `nm` added (a weak token of `nm` when `x` names no value).
% local
% -spec xav_a64_csp_tok_add(any(), any()) -> any().
xav_a64_csp_tok_add(X, Nm) ->
    case al_pairp(xav_a64_csp_tnames(X)) of
        true -> xav_a64_csp_tmk(al_car(X), al_cons(Nm, xav_a64_csp_tnames(X)));
        false -> al_cons(w, Nm)
    end.

%% `st` with every register token [r, 64) mapped through `f`, skipping vector copy when unchanged.
% local
% -spec xav_a64_csp_st_map_regs(list(), integer(), fun((any()) -> any())) -> list().
xav_a64_csp_st_map_regs(St, R, F) ->
    case (R >= 64) of
        true -> St;
        false ->
            V = al_at(St, R),
            Nv = F(V),
            xav_a64_csp_st_map_regs(
                case (Nv =:= V) of
                    true -> St;
                    false -> al_put(St, R, Nv)
                end,
                al_wrap((R + 1)),
                F
            )
    end.

%% Token of GPR operand `r` (`sp-p`: register 31 is sp, else the zero register).
% local
% -spec xav_a64_csp_gtok(list(), any(), boolean()) -> any().
xav_a64_csp_gtok(St, R, SpP) ->
    case (not al_truthy(fixnump(R))) of
        true -> unk;
        false -> case (R =:= 31) of
            true -> case al_truthy(SpP) of
                true -> al_at(St, 31);
                false -> al_cons(k, 0)
            end;
            false -> case (R < 0) of
                true -> unk;
                false -> al_at(St, R)
            end
        end
    end.

%% `st` with GPR `r` set to `x` (writes to register 31 as the zero register are dropped).
% local
% -spec xav_a64_csp_gset(list(), any(), any()) -> list().
xav_a64_csp_gset(St, R, X) ->
    case (al_truthy(fixnump(R)) andalso (R >= 0) andalso (R < 31)) of
        true -> al_put(St, R, X);
        false -> St
    end.

%% Token of `a + k` for a token `a`: frame addresses and constants offset exactly, `fpu` stays, tag-000 words plus a
%% multiple of 8 stay `tag0`, others become fresh.
% local
% -spec xav_a64_csp_tadd(any(), integer(), any()) -> any().
xav_a64_csp_tadd(A, K, Fresh) ->
    case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= f)) of
        true -> al_cons(f, al_wrap((al_cdr(A) + K)));
        false -> case (A =:= fpu) of
            true -> fpu;
            false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= tc)) of
                true -> al_cons(tc, al_wrap((al_cdr(A) + K)));
                false -> case (A =:= tcu) of
                    true -> tcu;
                    false -> case ((is_list(A) andalso A =/= []) andalso (al_car(A) =:= k)) of
                        true -> al_cons(k, al_wrap((al_cdr(A) + K)));
                        false -> case ((A =:= tag0) andalso ((K band 7) =:= 0)) of
                            true -> tag0;
                            false -> Fresh
                        end
                    end
                end
            end
        end
    end.

%% Token of a register add / subtract of tokens `a` and `b`: frame/TC address plus constant exact, any other mix with a
%% frame/TC address `fpu`/`tcu`, two constants folded, two tag-000 words stay `tag0`, anything else fresh.
% local
% -spec xav_a64_csp_tadd_r(any(), any(), boolean(), any(), map()) -> any().
xav_a64_csp_tadd_r(A, B, SubP, Fresh, Gcs) ->
    Kc = fun(X) -> ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= k)) end,
    case (al_truthy(Kc(B)) andalso (not al_truthy(Kc(A)))) of
        true -> xav_a64_csp_tadd(
            A,
            case al_truthy(SubP) of
                true -> al_wrap((0 - al_cdr(B)));
                false -> al_cdr(B)
            end,
            case al_truthy(xav_a64_csp_frame_tok_p(A)) of
                true -> fpu;
                false -> case al_truthy(xav_a64_csp_tc_tok_p(A)) of
                    true -> tcu;
                    false -> Fresh
                end
            end
        );
        false -> case (al_truthy(Kc(A)) andalso
            (not al_truthy(SubP)) andalso
            (al_truthy(xav_a64_csp_frame_tok_p(B)) orelse al_truthy(xav_a64_csp_tc_tok_p(B)))) of
            true -> xav_a64_csp_tadd(
                B,
                al_cdr(A),
                case al_truthy(xav_a64_csp_frame_tok_p(B)) of
                    true -> fpu;
                    false -> tcu
                end
            );
            false -> case (al_truthy(Kc(A)) andalso al_truthy(Kc(B))) of
                true -> al_cons(k, case al_truthy(SubP) of
    true -> al_wrap((al_cdr(A) - al_cdr(B)));
    false -> al_wrap((al_cdr(A) + al_cdr(B)))
end);
                false -> case (al_truthy(xav_a64_csp_frame_tok_p(A)) orelse al_truthy(xav_a64_csp_frame_tok_p(B))) of
                    true -> fpu;
                    false -> case (al_truthy(xav_a64_csp_tc_tok_p(A)) orelse al_truthy(xav_a64_csp_tc_tok_p(B))) of
                        true -> tcu;
                        false -> case (al_truthy(xav_a64_csp_tag0_p(A, Gcs)) andalso al_truthy(xav_a64_csp_tag0_p(B, Gcs))) of
                            true -> tag0;
                            false -> Fresh
                        end
                    end
                end
            end
        end
    end.

%% State after a fresh write of every GPR of mask `wm` and FP register of mask `fm` by instruction `j`, fresh tokens
%% becoming `fpu`/`tcu` when a source operand (`src` GPR mask) is a frame/TC address or `(dp . j)` when `dp-p` holds.
% local
% -spec xav_a64_csp_write_fresh(list(), integer(), integer(), integer(), integer(), boolean()) -> list().
xav_a64_csp_write_fresh(St, Wm, Fm, J, Src, DpP) ->
    X = case al_truthy(xav_a64_csp_mask_frame_p(St, Src, 0)) of
        true -> fpu;
        false -> case al_truthy(xav_a64_csp_mask_tc_p(St, Src, 0)) of
            true -> tcu;
            false -> case al_truthy(DpP) of
                true -> al_cons(dp, J);
                false -> al_cons(i, J)
            end
        end
    end,
    xav_a64_csp_fresh_loop(
        xav_a64_csp_fresh_loop(St, Wm, 0, 31, 0, X),
        Fm,
        0,
        32,
        32,
        case al_truthy(DpP) of
            true -> al_cons(dp, J);
            false -> al_cons(i, J)
        end
    ).

%% True when a GPR of mask `m` (from `r`) holds a frame address token.
% local
% -spec xav_a64_csp_mask_frame_p(list(), integer(), integer()) -> boolean().
xav_a64_csp_mask_frame_p(St, M, R) ->
    case (R >= 31) of
        true -> nil;
        false -> case ((not ((M band xav_bit(R)) =:= 0)) andalso al_truthy(xav_a64_csp_frame_tok_p(al_at(St, R)))) of
            true -> true;
            false -> xav_a64_csp_mask_frame_p(St, M, al_wrap((R + 1)))
        end
    end.

%% `st` with slot `base + r` set to `x` for every bit `r < lim` of mask `m` (a fresh `(i . J)` / `(dp . J)` made
%% distinct per slot, `(tag . 64 J + slot)`, since the written registers hold different words).
% local
% -spec xav_a64_csp_fresh_loop(list(), integer(), integer(), integer(), integer(), any()) -> list().
xav_a64_csp_fresh_loop(St, M, R, Lim, Base, X) ->
    case ((R >= Lim) orelse (M =:= 0)) of
        true -> St;
        false -> case ((M band xav_bit(R)) =:= 0) of
            true -> xav_a64_csp_fresh_loop(St, M, al_wrap((R + 1)), Lim, Base, X);
            false -> xav_a64_csp_fresh_loop(
                al_put(St, al_wrap((Base + R)), case ((is_list(X) andalso X =/= []) andalso ((al_car(X) =:= i) orelse (al_car(X) =:= dp))) of
                    true -> al_cons(al_car(X), al_wrap((al_wrap((al_cdr(X) * 64)) + al_wrap((Base + R)))));
                    false -> X
                end),
                al_wrap((M - xav_bit(R))),
                al_wrap((R + 1)),
                Lim,
                Base,
                X
            )
        end
    end.

%% Frame word map `fm` after a store of bytes [lo, hi): every overlapped word dropped, then the aligned 8-byte words
%% of `ws` (`(off . token)`) written.
% local
% -spec xav_a64_csp_fm_store(map(), integer(), integer(), list()) -> map().
xav_a64_csp_fm_store(Fm, Lo, Hi, Ws) ->
    M1 = case (al_len(Fm) < al_wrap((Hi - Lo))) of
        true ->
            al_map_fold(fun(M, K, T1) -> case ((K < Hi) andalso (al_wrap((K + 8)) > Lo)) of
        true -> M;
        false -> al_put(M, K, T1)
    end end, #{}, Fm);
        false -> xav_a64_csp_fm_del(Fm, al_wrap((Lo - 7)), Hi)
    end,
    xav_list_fold(fun(M_1, W) -> al_put(M_1, al_car(W), al_cdr(W)) end, M1, Ws).

%% `m` without the word keys [k, hi) (the words a store of [k + 7, hi) overlaps).
% local
% -spec xav_a64_csp_fm_del(map(), integer(), integer()) -> map().
xav_a64_csp_fm_del(M, K, Hi) ->
    case (K >= Hi) of
        true -> M;
        false ->
            xav_a64_csp_fm_del(
                case maps:is_key(K, M) of
                    true -> maps:remove(K, M);
                    false -> M
                end,
                al_wrap((K + 1)),
                Hi
            )
    end.

%% State after store `ins` at `j` through a frame base of offset `o` (its span from xav-a64-csp-store-span): 8-byte X
%% and D words take their source tokens, nil-vector Q words the vector's constant, partial and other words fresh.
% local
% -spec xav_a64_csp_step_store(list(), list(), integer(), integer(), list()) -> list().
xav_a64_csp_step_store(St, Ins, J, O, Cx) ->
    Sp = xav_a64_csp_store_span(Ins),
    Lo = al_wrap((O + al_car(al_cdr(Sp)))),
    Hi = al_wrap((O + al_cdr(al_cdr(Sp)))),
    Op = al_car(Ins),
    Fr = al_cons(i, al_wrap((al_wrap((J * 64)) + 62))),
    Ws = case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x' -> [al_cons(Lo, xav_a64_csp_gtok(St, xav_i1(Ins), nil))];
        AlCase_2 when AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'str-d' -> [al_cons(Lo, al_at(St, al_wrap((32 + xav_i1(Ins)))))];
        'stp-off' -> [
            al_cons(Lo, xav_a64_csp_gtok(St, xav_i1(Ins), nil)),
            al_cons(al_wrap((Lo + 8)), xav_a64_csp_gtok(St, xav_i2(Ins), nil))
        ];
        'stp-d-off' -> [
            al_cons(Lo, al_at(St, al_wrap((32 + xav_i1(Ins))))),
            al_cons(al_wrap((Lo + 8)), al_at(St, al_wrap((32 + xav_i2(Ins)))))
        ];
        AlCase_3 when AlCase_3 =:= 'stur-q'; AlCase_3 =:= 'str-q' -> Q = xav_a64_csp_qtok(al_at(St, al_wrap((32 + xav_i1(Ins)))), Fr, al_at(Cx, 2), al_at(Cx, 6)),
        [al_cons(Lo, Q), al_cons(al_wrap((Lo + 8)), Q)];
        'stp-q-off' -> Q1 = xav_a64_csp_qtok(al_at(St, al_wrap((32 + xav_i1(Ins)))), Fr, al_at(Cx, 2), al_at(Cx, 6)),
        Q2 = xav_a64_csp_qtok(al_at(St, al_wrap((32 + xav_i2(Ins)))), Fr, al_at(Cx, 2), al_at(Cx, 6)),
        [
            al_cons(Lo, Q1),
            al_cons(al_wrap((Lo + 8)), Q1),
            al_cons(al_wrap((Lo + 16)), Q2),
            al_cons(al_wrap((Lo + 24)), Q2)
        ];
        _ -> xav_a64_csp_fresh_words(Lo, Hi, Fr)
    end,
    al_put(St, 64, xav_a64_csp_fm_store(al_at(St, 64), Lo, Hi, Ws)).

%% Fresh tokens for the aligned words of a partial store of [lo, hi) that lie fully inside it (none for a sub-word).
% local
% -spec xav_a64_csp_fresh_words(integer(), integer(), any()) -> list().
xav_a64_csp_fresh_words(Lo, Hi, Fr) ->
    case (((al_wrap((0 - Lo)) band 7) =:= 0) andalso (al_wrap((Hi - Lo)) >= 8)) of
        true -> [al_cons(Lo, Fr)];
        false -> nil
    end.

%% State after a call at `j`: the result registers `x0 .. x(g-1)` and `d0 .. d(f-1)` fresh, every other caller-saved
%% register (`x0..x18`, `x30`, `d0..d7`, `d16..d31`) clobbered; at a safepoint (`sp-p`) every `val` token outside the
%% root registers and the GC footprint (`nn` slots) turns stale.
% local
% -spec xav_a64_csp_step_call(list(), integer(), integer(), integer(), boolean(), any(), integer(), map()) -> list().
xav_a64_csp_step_call(St, J, G, F, SpP, Vt, Nn, Raw) ->
    S1 = xav_a64_csp_clob_range(St, 0, 19, G, J),
    S2a = al_put(xav_a64_csp_clob_range(xav_a64_csp_clob_range(S1, 32, 40, al_wrap((32 + F)), J), 48, 64, 0, J), 30, clob),
    Td = case (al_truthy(SpP) andalso is_map(Vt)) of
        true -> stale;
        false -> clob
    end,
    S2 = al_put(S2a, 64, al_put(al_map_fold(fun(M, K, T1) -> al_put(M, K, case (K >= 1000000) of
    true -> Td;
    false -> T1
end) end, #{}, al_at(S2a, 64)), 1000000, Td)),
    case (al_truthy(SpP) andalso is_map(Vt)) of
        true -> xav_a64_csp_stale(S2, Vt, Nn, Raw);
        false -> S2
    end.

%% `st` with slots [r, e) clobbered, except the slots below `keep`, which become fresh results of `j` (one distinct
%% token per result register).
% local
% -spec xav_a64_csp_clob_range(list(), integer(), integer(), integer(), integer()) -> list().
xav_a64_csp_clob_range(St, R, E, Keep, J) ->
    case (R >= E) of
        true -> St;
        false ->
            xav_a64_csp_clob_range(
                al_put(St, R, case (R < Keep) of
                    true -> al_cons(i, al_wrap((al_wrap((J * 64)) + R)));
                    false -> clob
                end),
                al_wrap((R + 1)),
                E,
                Keep,
                J
            )
    end.

%% True for a value token naming a value whose AIR type (`vt`) is `val`, unless a name of it is in `raw` (an identity
%% class only raw members of which, `l.val.bits` copies, live across the call, or a pointer-free one: the token's bits,
%% which all its names share, stay a raw word).
% local
% -spec xav_a64_csp_val_tok_p(any(), map(), map()) -> boolean().
xav_a64_csp_val_tok_p(X, Vt, Raw) ->
    case (not ((is_list(X) andalso X =/= []) andalso (al_car(X) =:= f0))) of
        true ->
            xav_list_fold(
                fun(Acc, Nm) -> case Acc of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((al_map_get_or(Vt, Nm, "val") =:= "val") andalso (not maps:is_key(Nm, Raw)))
                    end end,
                nil,
                xav_a64_csp_tnames(X)
            );
        false -> nil
    end.

%% Safepoint invalidation: `val` tokens and GC-safe words of unknown value (`gcok`, a `val` a join lost the name of) in
%% `x23..x25`, FP registers and frame words outside the GC footprint become `stale` (the collector moves the object and
%% updates only roots and GC slots); reading a stale word is rejected like a clobbered one (xav-a64-csp-clob-read-err).
% local
% -spec xav_a64_csp_stale(list(), map(), integer(), map()) -> list().
xav_a64_csp_stale(St, Vt, Nn, Raw) ->
    S1 = xav_a64_csp_stale_regs(St, Vt, 23, 26, Raw),
    S2 = xav_a64_csp_stale_dp_regs(xav_a64_csp_stale_regs(S1, Vt, 32, 64, Raw), 19, 23),
    al_put(S2, 64, al_map_fold(fun(M, K, T1) -> al_put(M, K, case (al_truthy(xav_a64_csp_stale_tok_p(T1, Vt, Raw)) andalso
    (not al_truthy(xav_a64_csp_in_fp_p(K, Nn))) andalso
    (K < 1000000)) of
    true -> stale;
    false -> T1
end) end, #{}, al_at(S2, 64))).

%% `st` with the `val`, `gcok`, and entry-root tokens of slots [r, e) stale.
% local
% -spec xav_a64_csp_stale_regs(list(), map(), integer(), integer(), map()) -> list().
xav_a64_csp_stale_regs(St, Vt, R, E, Raw) ->
    case (R >= E) of
        true -> St;
        false -> case al_truthy(xav_a64_csp_stale_tok_p(al_at(St, R), Vt, Raw)) of
            true -> xav_a64_csp_stale_regs(al_put(St, R, stale), Vt, al_wrap((R + 1)), E, Raw);
            false -> xav_a64_csp_stale_regs(St, Vt, al_wrap((R + 1)), E, Raw)
        end
    end.

%% Step `csinc`/`csinv` in A-CSP using either an explicit `(k . C)` token or exact machine-computed `kmap` entry (slot 66).
% local
% -spec xav_a64_csp_step_csop(atom(), list(), list(), any(), integer(), list()) -> list().
xav_a64_csp_step_csop(Op, St, Ins, D, J, Cx) ->
    A = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
    R2 = xav_i3(Ins),
    B = xav_a64_csp_gtok(St, R2, nil),
    Kb = case ((is_list(B) andalso B =/= []) andalso (al_car(B) =:= k) andalso al_truthy(fixnump(al_cdr(B)))) of
        true -> al_cdr(B);
        false -> case (al_truthy(fixnump(R2)) andalso
            (R2 >= 0) andalso
            (R2 < 31) andalso
            maps:is_key(R2, al_at(St, 66))) of
            true -> maps:get(R2, al_at(St, 66), nil);
            false -> nil
        end
    end,
    case (al_truthy(fixnump(Kb)) andalso (Kb >= -140737488355328) andalso (Kb < 140737488355327)) of
        true ->
            xav_a64_csp_gset(
                St,
                D,
                xav_a64_csp_csel_tok(
                    A,
                    al_cons(k, case (Op =:= csinc) of
                        true -> al_wrap((Kb + 1));
                        false -> (Kb bxor -1)
                    end),
                    al_at(Cx, 6)
                )
            );
        false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
    end.

%% State after instruction `ins` at `j` (`cx` = `(vec defs calls vt nn names raw)`: def anchors `j -> ((name . slot)
%% ...)`, call facts `j -> (g f sp-p)`, fresh-word names of xav-a64-csp-move-names, the raw roots of each safepoint call,
%% xav-a64-csp-raw-roots), before its def anchors are applied (xav-a64-csp-step).
% local
% -spec xav_a64_csp_step_raw(list(), list(), integer(), list()) -> list().
xav_a64_csp_step_raw(St, Ins, J, Cx) ->
    Op = al_car(Ins),
    D = xav_i1(Ins),
    Fr = al_cons(i, al_wrap((al_wrap((J * 64)) + 63))),
    case Op of
        lbl -> case al_null(al_at(Cx, 2)) of
            true -> St;
            false -> al_put(al_put(St, 16, clob), 17, clob)
        end;
        'mov-rr' -> case ((D =:= 29) andalso (xav_i2(Ins) =:= 31)) of
            true -> al_put(al_put(St, 29, al_cons(f, 0)), 31, al_cons(f, 0));
            false -> case (D =:= 31) of
                true -> al_put(St, 31, xav_a64_csp_gtok(St, xav_i2(Ins), true));
                false -> xav_a64_csp_gset(St, D, xav_a64_csp_gtok(St, xav_i2(Ins), true))
            end
        end;
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i' -> K = case al_truthy(member(Op, ['add-i12', 'sub-i12'])) of
            true -> al_wrap((xav_i3(Ins) * 4096));
            false -> xav_i3(Ins)
        end,
        Src = xav_a64_csp_gtok(St, xav_i2(Ins), true),
        X0 = xav_a64_csp_tadd(
            Src,
            case al_truthy(member(Op, ['sub-i', 'sub-i12', 'subs-i'])) of
                true -> al_wrap((0 - K));
                false -> K
            end,
            Fr
        ),
        X = case ((X0 =:= Fr) andalso
            ((K band 7) =:= 0) andalso
            al_truthy(xav_a64_csp_tag0_p(Src, al_at(Cx, 6)))) of
            true -> tag0;
            false -> case ((X0 =:= Fr) andalso al_truthy(xav_a64_csp_ptr_src_p(Src, al_at(Cx, 2), al_at(Cx, 6)))) of
                true -> al_cons(dp, al_cdr(Fr));
                false -> X0
            end
        end,
        case (D =:= 31) of
            true -> al_put(St, 31, X);
            false -> xav_a64_csp_gset(St, D, X)
        end;
        AlCase_2 when AlCase_2 =:= 'add-r'; AlCase_2 =:= 'sub-r'; AlCase_2 =:= 'adds-r'; AlCase_2 =:= 'subs-r' -> A = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        B = xav_a64_csp_gtok(St, xav_i3(Ins), nil),
        X0_1 = xav_a64_csp_tadd_r(A, B, member(Op, ['sub-r', 'subs-r']), Fr, al_at(Cx, 6)),
        X_1 = case ((X0_1 =:= Fr) andalso
            (al_truthy(xav_a64_csp_ptr_src_p(A, al_at(Cx, 2), al_at(Cx, 6))) orelse
                al_truthy(xav_a64_csp_ptr_src_p(B, al_at(Cx, 2), al_at(Cx, 6))))) of
            true -> al_cons(dp, al_cdr(Fr));
            false -> X0_1
        end,
        xav_a64_csp_gset(St, D, X_1);
        mul -> A_1 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        B_1 = xav_a64_csp_gtok(St, xav_i3(Ins), nil),
        case ((not al_truthy(xav_a64_csp_frame_tok_p(A_1))) andalso
            (not al_truthy(xav_a64_csp_frame_tok_p(B_1))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(A_1))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(B_1))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(A_1, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(B_1, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            (al_truthy(xav_a64_csp_tag0_p(A_1, al_at(Cx, 6))) orelse
                al_truthy(xav_a64_csp_tag0_p(B_1, al_at(Cx, 6))))) of
            true -> xav_a64_csp_gset(St, D, tag0);
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        'adr-ldr-x' -> Sym = xav_i2(Ins),
        case (Sym =:= "rt_val_t") of
            true -> xav_a64_csp_gset(St, D, al_cons(k, 15));
            false -> case (is_list(Sym) andalso
                ((Sym =:= "rt_val_empty_str") orelse
                    al_truthy(xav_str_starts_with_p(Sym, "xsym_")) orelse
                    al_truthy(xav_str_starts_with_p(Sym, "xq_")) orelse
                    al_truthy(xav_str_starts_with_p(Sym, "xbig_")))) of
                true -> xav_a64_csp_gset(St, D, gcok);
                false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
            end
        end;
        'adr-lbl-add' -> Sym_1 = xav_i2(Ins),
        case (is_list(Sym_1) andalso
            al_truthy(xav_str_starts_with_p(Sym_1, "xstr_")) andalso
            (xav_i3(Ins) =:= 2)) of
            true -> xav_a64_csp_gset(St, D, gcok);
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        movz -> xav_a64_csp_gset(
            St,
            D,
            al_cons(k, al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63))))
        );
        movn -> xav_a64_csp_gset(
            St,
            D,
            al_cons(k, al_wrap((-1 - al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63))))))
        );
        ubfm -> C = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        case ((not al_truthy(xav_a64_csp_frame_tok_p(C))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(C))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(C, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            al_truthy(fixnump(xav_i3(Ins))) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (xav_i3(Ins) >= 1) andalso
            (xav_i3(Ins) =< 61) andalso
            (xav_i4(Ins) >= 0) andalso
            (xav_i4(Ins) < xav_i3(Ins))) of
            true -> xav_a64_csp_gset(St, D, tag0);
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        csel -> xav_a64_csp_gset(
            St,
            D,
            xav_a64_csp_csel_tok(
                xav_a64_csp_gtok(St, xav_i2(Ins), nil),
                xav_a64_csp_gtok(St, xav_i3(Ins), nil),
                al_at(Cx, 6)
            )
        );
        csneg -> A_2 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        B_2 = xav_a64_csp_gtok(St, xav_i3(Ins), nil),
        case ((not al_truthy(xav_a64_csp_frame_tok_p(B_2))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(B_2))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(B_2, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            al_truthy(xav_a64_csp_tag0_p(B_2, al_at(Cx, 6)))) of
            true -> xav_a64_csp_gset(St, D, xav_a64_csp_csel_tok(A_2, tag0, al_at(Cx, 6)));
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        AlCase_3 when AlCase_3 =:= csinc; AlCase_3 =:= csinv -> xav_a64_csp_step_csop(Op, St, Ins, D, J, Cx);
        AlCase_4 when AlCase_4 =:= 'orr-r-lsl'; AlCase_4 =:= 'add-r-lsl'; AlCase_4 =:= 'sub-r-lsl'; AlCase_4 =:= 'eor-r-lsl'; AlCase_4 =:= 'and-r-lsl' -> A_3 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        B_3 = xav_a64_csp_gtok(St, xav_i3(Ins), nil),
        Sh = xav_i4(Ins),
        case ((not al_truthy(xav_a64_csp_frame_tok_p(A_3))) andalso
            (not al_truthy(xav_a64_csp_frame_tok_p(B_3))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(A_3))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(B_3))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(A_3, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(B_3, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            al_truthy(fixnump(Sh)) andalso
            (Sh >= 0) andalso
            (Sh < 64)) of
            true ->
                case (((Op =:= 'add-r-lsl') orelse (Op =:= 'sub-r-lsl')) andalso
                    (is_list(A_3) andalso A_3 =/= []) andalso
                    (al_car(A_3) =:= k) andalso
                    (is_list(B_3) andalso B_3 =/= []) andalso
                    (al_car(B_3) =:= k) andalso
                    (Sh < 60)) of
                    true -> xav_a64_csp_gset(
                        St,
                        D,
                        al_cons(k, case (Op =:= 'add-r-lsl') of
                            true -> al_wrap((al_cdr(A_3) + al_wrap((al_cdr(B_3) bsl (Sh band 63)))));
                            false -> al_wrap((al_cdr(A_3) - al_wrap((al_cdr(B_3) bsl (Sh band 63)))))
                        end)
                    );
                    false -> case (((Sh >= 3) orelse al_truthy(xav_a64_csp_tag0_p(B_3, al_at(Cx, 6)))) andalso
                        ((Op =:= 'and-r-lsl') orelse al_truthy(xav_a64_csp_tag0_p(A_3, al_at(Cx, 6))))) of
                        true -> xav_a64_csp_gset(St, D, tag0);
                        false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
                    end
                end;
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        AlCase_5 when AlCase_5 =:= 'and-bm'; AlCase_5 =:= 'orr-bm'; AlCase_5 =:= 'eor-bm' -> C_1 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        M8 = case al_truthy(fixnump(xav_i3(Ins))) of
            true ->
                case al_truthy(fixnump(xav_i4(Ins))) of
                    true ->
                        ((xav_i3(Ins) > 0) andalso
                            (xav_i3(Ins) =< 61) andalso
                            (xav_i4(Ins) >= 0) andalso
                            (xav_i4(Ins) < xav_i3(Ins)));
                    false -> nil
                end;
            false -> nil
        end,
        case (al_truthy(M8) andalso
            (not al_truthy(xav_a64_csp_frame_tok_p(C_1))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(C_1))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(C_1, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            ((Op =:= 'and-bm') orelse al_truthy(xav_a64_csp_tag0_p(C_1, al_at(Cx, 6))))) of
            true -> xav_a64_csp_gset(St, D, tag0);
            false -> case ((is_list(C_1) andalso C_1 =/= []) andalso
                (al_car(C_1) =:= k) andalso
                (xav_i3(Ins) =:= 0) andalso
                al_truthy(fixnump(xav_i4(Ins))) andalso
                (xav_i4(Ins) >= 0) andalso
                (xav_i4(Ins) < 60)) of
                true -> M = al_wrap((al_wrap((1 bsl (al_wrap((xav_i4(Ins) + 1)) band 63))) - 1)),
                xav_a64_csp_gset(
                    St,
                    D,
                    al_cons(k, case Op of
                        'and-bm' -> (al_cdr(C_1) band M);
                        'orr-bm' -> ((al_cdr(C_1) band al_wrap((-1 - M))) bor M);
                        _ -> (al_cdr(C_1) bxor M)
                    end)
                );
                false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
            end
        end;
        AlCase_6 when AlCase_6 =:= 'and-bm0'; AlCase_6 =:= 'orr-bm0'; AlCase_6 =:= 'eor-bm0' -> C_2 = xav_a64_csp_gtok(St, xav_i2(Ins), nil),
        case (al_truthy(fixnump(xav_i3(Ins))) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            al_truthy(xav_a64_gc_bm0_fix_p(xav_i3(Ins), xav_i4(Ins))) andalso
            (not al_truthy(xav_a64_csp_frame_tok_p(C_2))) andalso
            (not al_truthy(xav_a64_csp_tc_tok_p(C_2))) andalso
            (not al_truthy(xav_a64_csp_ptr_src_p(C_2, al_at(Cx, 2), al_at(Cx, 6)))) andalso
            ((Op =:= 'and-bm0') orelse al_truthy(xav_a64_csp_tag0_p(C_2, al_at(Cx, 6))))) of
            true -> xav_a64_csp_gset(St, D, tag0);
            false -> xav_a64_csp_step_mem(St, Ins, J, Cx)
        end;
        AlCase_7 when AlCase_7 =:= 'orr-r'; AlCase_7 =:= 'eor-r'; AlCase_7 =:= 'and-r'; AlCase_7 =:= madd; AlCase_7 =:= msub; AlCase_7 =:= 'neg-r'; AlCase_7 =:= lslv -> S1 = xav_a64_csp_step_tag0(St, Ins, D, al_at(Cx, 2), al_at(Cx, 6)),
        case (S1 =:= nil orelse S1 =:= []) of
            true -> xav_a64_csp_step_mem(St, Ins, J, Cx);
            false -> S1
        end;
        movk -> C_3 = xav_a64_csp_gtok(St, D, nil),
        xav_a64_csp_gset(
            St,
            D,
            case ((is_list(C_3) andalso C_3 =/= []) andalso (al_car(C_3) =:= k)) of
                true -> al_cons(k, (al_wrap((al_cdr(C_3) - (al_cdr(C_3) band al_wrap((65535 bsl (al_wrap((16 * xav_i3(Ins))) band 63)))))) bor al_wrap((xav_i2(Ins) bsl (al_wrap((16 * xav_i3(Ins))) band 63)))));
                false -> case al_truthy(xav_a64_csp_frame_tok_p(C_3)) of
                    true -> fpu;
                    false -> case al_truthy(xav_a64_csp_tc_tok_p(C_3)) of
                        true -> tcu;
                        false -> case al_truthy(xav_a64_csp_ptr_src_p(C_3, al_at(Cx, 2), al_at(Cx, 6))) of
                            true -> al_cons(dp, al_cdr(Fr));
                            false -> Fr
                        end
                    end
                end
            end
        );
        AlCase_8 when AlCase_8 =:= 'fmov-dd'; AlCase_8 =:= 'v-mov' -> al_put(St, al_wrap((32 + D)), al_at(St, al_wrap((32 + xav_i2(Ins)))));
        'fmov-xd' -> xav_a64_csp_gset(St, D, al_at(St, al_wrap((32 + xav_i2(Ins)))));
        'fmov-dx' -> al_put(St, al_wrap((32 + D)), xav_a64_csp_gtok(St, xav_i2(Ins), nil));
        'v-dup-gpr' -> al_put(St, al_wrap((32 + xav_i2(Ins))), begin
    C_4 = xav_a64_csp_gtok(St, xav_i3(Ins), nil),
    case ((is_list(C_4) andalso C_4 =/= []) andalso (al_car(C_4) =:= k)) of
        true -> C_4;
        false -> case al_truthy(xav_a64_csp_frame_tok_p(C_4)) of
            true -> fpu;
            false -> case al_truthy(xav_a64_csp_tc_tok_p(C_4)) of
                true -> tcu;
                false -> case al_truthy(xav_a64_csp_ptr_src_p(C_4, al_at(Cx, 2), al_at(Cx, 6))) of
                    true -> al_cons(dp, al_cdr(Fr));
                    false -> Fr
                end
            end
        end
    end
end);
        AlCase_9 when AlCase_9 =:= bl; AlCase_9 =:= blr -> Ci = al_map_get_or(al_at(Cx, 1), J, [8, 8, true]),
        S3 = xav_a64_csp_step_call(
            St,
            J,
            al_nth(0, Ci),
            al_nth(1, Ci),
            al_nth(2, Ci),
            al_at(Cx, 2),
            al_at(Cx, 3),
            al_map_get_or(al_at(Cx, 5), J, #{})
        ),
        case ((Op =:= bl) andalso
            is_list(xav_i1(Ins)) andalso
            al_truthy(xav_a64_gc_rt_fix_ret_p(xav_i1(Ins)))) of
            true -> al_put(S3, 0, tag0);
            false -> case ((Op =:= bl) andalso al_truthy(xav_a64_csp_rt_val_ret_p(xav_i1(Ins)))) of
                true -> al_put(S3, 0, gcok);
                false -> S3
            end
        end;
        'stp-pre' -> xav_a64_csp_step_stp_pre(St, Ins);
        'ldp-post' -> xav_a64_csp_step_ldp_post(St, Ins, J, Cx);
        AlCase_10 when AlCase_10 =:= 'add-ext'; AlCase_10 =:= 'sub-ext' -> case (D =:= 31) of
            true ->
                al_put(St, 31, xav_a64_csp_tadd_r(
    xav_a64_csp_gtok(St, xav_i2(Ins), true),
    xav_a64_csp_gtok(St, xav_i3(Ins), nil),
    (Op =:= 'sub-ext'),
    unk,
    al_at(Cx, 6)
));
            false ->
                Src_1 = xav_a64_gpr_val_read_mask(Ins),
                xav_a64_csp_write_fresh(
                    St,
                    xav_a64_gpr_write_mask(Ins),
                    0,
                    J,
                    Src_1,
                    xav_a64_csp_mask_ptr_p(St, Src_1, 0, al_at(Cx, 2), al_at(Cx, 6))
                )
        end;
        _ -> xav_a64_csp_step_mem(St, Ins, J, Cx)
    end.

%% Apply one checked `l.select` def anchor `(sl tk)` onto `s` using `s0[sl]` and arm `specs`: accepts a matching `csel`
%% or valid arm copy, clobbers a pure-variable heap-`val` `csel` with a definite wrong operand, and drops non-selects.
% local
% -spec xav_a64_csp_apply_lsel(list(), list(), integer(), any(), any(), list(), map(), any(), any()) -> list().
xav_a64_csp_apply_lsel(S, S0, Sl, Tk, Src, Specs, Gcs, Nm, KillP) ->
    Cur = al_at(S0, Sl),
    S1 = xav_a64_csp_kill_if(S, Nm, KillP, Gcs),
    case ((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= csel)) of
        true -> case al_truthy(xav_a64_csp_sel_match_p(Cur, Specs, Gcs)) of
            true -> al_put(S1, Sl, Tk);
            false -> case ((not al_truthy(xav_a64_csp_specs_has_k_p(Specs))) andalso
                (al_truthy(xav_a64_csp_def_wrong_sel_op_p(al_nth(1, Cur), Specs, Gcs)) orelse
                    al_truthy(xav_a64_csp_def_wrong_sel_op_p(al_nth(2, Cur), Specs, Gcs)))) of
                true -> al_put(S1, Sl, clob);
                false -> S1
            end
        end;
        false -> case ((not (Src =:= nil orelse Src =:= [])) andalso
            al_truthy(xav_a64_csp_sel_op_ok_p(Cur, Specs, Gcs))) of
            true -> al_put(S1, Sl, Tk);
            false -> case ((not al_truthy(xav_a64_csp_specs_has_k_p(Specs))) andalso
                (((is_list(Cur) andalso Cur =/= []) andalso (al_car(Cur) =:= i)) orelse
                    al_truthy(xav_a64_csp_dp_tok_p(Cur)))) of
                true -> al_put(S1, Sl, clob);
                false -> S1
            end
        end
    end.

%% State after instruction `ins` at `j` with its checked def anchors applied: each `(token slot . root-p)` writes the token
%% into the slot (the anchor of an identity-class root first drops the name from every older copy).
%% An anchor on a register move or frame reload (xav-a64-csp-copy-src) also names the copied bits: when the source held a fresh word `(i . J)`, every copy of
%% that word takes the value's token (a pass may compute a value into a scratch register and move it to the RA's
%% register later, keeping a copy); when the source holds another AIR value, the move copies that value and the anchor
%% claim is dropped (conservative: the claimed value is then just not held there).
%% Exact machine-computed constant map `kmap` (GPR 0..30 -> 64-bit constant) after `ins` stepped `st` -> `s0`.
%% Clears every GPR written by `ins` (plus x0..x18/x30 on calls and x16/x17 on labels), then records exact `(k . c)`
%% constants computed by `xav-a64-csp-step-raw` or copied via `mov-rr`.
% local
% -spec xav_a64_csp_step_kmap(list(), list(), list()) -> map().
xav_a64_csp_step_kmap(St, S0, Ins) ->
    Km0 = al_at(St, 66),
    Op = al_car(Ins),
    Wm = case al_truthy(member(Op, [bl, blr])) of
        true -> 1074266111;
        false -> case (Op =:= lbl) of
            true -> 196608;
            false -> xav_a64_gpr_write_mask(Ins)
        end
    end,
    Km1 = case ((al_len(Km0) =:= 0) orelse (Wm =:= 0)) of
        true -> Km0;
        false ->
            al_map_fold(fun(M, R, C) -> case (not ((Wm band xav_bit(R)) =:= 0)) of
        true -> M;
        false -> al_put(M, R, C)
    end end, #{}, Km0)
    end,
    D = xav_i1(Ins),
    case (al_truthy(fixnump(D)) andalso
        (D >= 0) andalso
        (D < 31) andalso
        (not al_truthy(member(Op, [bl, blr, lbl]))) andalso
        (not ((Wm band xav_bit(D)) =:= 0))) of
        true ->
            T0 = al_at(S0, D),
            case ((is_list(T0) andalso T0 =/= []) andalso
                (al_car(T0) =:= k) andalso
                al_truthy(fixnump(al_cdr(T0)))) of
                true -> al_put(Km1, D, al_cdr(T0));
                false -> case ((Op =:= 'mov-rr') andalso
                    al_truthy(fixnump(xav_i2(Ins))) andalso
                    maps:is_key(xav_i2(Ins), Km0)) of
                    true -> al_put(Km1, D, maps:get(xav_i2(Ins), Km0, nil));
                    false -> Km1
                end
            end;
        false -> Km1
    end.

% local
% -spec xav_a64_csp_step(list(), list(), integer(), list()) -> list().
xav_a64_csp_step(St, Ins, J, Cx) ->
    S0 = xav_a64_csp_step_raw(St, Ins, J, Cx),
    Nm = al_map_get_or(al_at(Cx, 4), J, nil),
    S1 = case (Nm =:= nil orelse Nm =:= []) of
        true -> S0;
        false ->
            xav_list_fold(
                fun(S, Pr) -> xav_a64_csp_subst_tok(xav_a64_csp_kill(S, al_cdr(al_cdr(Pr)), al_at(Cx, 6)), al_car(Pr), al_cdr(Pr)) end,
                S0,
                Nm
            )
    end,
    S2 = xav_list_fold(
        fun(S_1, D) -> Sl = al_car(al_cdr(D)),
            Src = xav_a64_csp_copy_src(St, Ins, Sl),
            Tk = case (al_truthy(xav_a64_csp_tag0_p(al_at(S0, Sl), al_at(Cx, 6))) andalso
                al_pairp(al_car(D)) andalso
                al_truthy(member(al_car(al_car(D)), [v, w]))) of
                true -> al_cons(f0, al_cdr(al_car(D)));
                false -> al_car(D)
            end,
            Specs = case ((al_len(Cx) > 7) andalso al_pairp(al_car(D))) of
                true -> al_map_get_or(al_at(Cx, 7), al_cdr(al_car(D)), nil);
                false -> nil
            end,
            case (al_truthy(xav_a64_csp_frame_tok_p(al_at(S0, Sl))) orelse
                al_truthy(xav_a64_csp_tc_tok_p(al_at(S0, Sl)))) of
                true -> S_1;
                false -> case (is_list(Specs) andalso Specs =/= []) of
                    true -> xav_a64_csp_apply_lsel(
                        S_1,
                        S0,
                        Sl,
                        Tk,
                        Src,
                        Specs,
                        al_at(Cx, 6),
                        al_cdr(al_car(D)),
                        al_cdr(al_cdr(D))
                    );
                    false -> case al_pairp(xav_a64_csp_tnames(Src)) of
                        true -> S_1;
                        false -> case ((is_list(Src) andalso Src =/= []) andalso (al_car(Src) =:= i)) of
                            true -> xav_a64_csp_subst_tok(
                                al_put(xav_a64_csp_kill_if(S_1, al_cdr(al_car(D)), al_cdr(al_cdr(D)), al_at(Cx, 6)), Sl, Tk),
                                Src,
                                Tk
                            );
                            false -> al_put(xav_a64_csp_kill_if(S_1, al_cdr(al_car(D)), al_cdr(al_cdr(D)), al_at(Cx, 6)), Sl, Tk)
                        end
                    end
                end
            end end,
        S1,
        al_map_get_or(al_at(Cx, 0), J, nil)
    ),
    Km = xav_a64_csp_step_kmap(St, S0, Ins),
    case (Km =:= al_at(S2, 66)) of
        true -> S2;
        false -> al_put(S2, 66, Km)
    end.

%% `st` with the value name `nm` dropped from every word (a def anchor of `nm` redefines it: older copies hold an older
%% instance's bits, preserving `fxk`/`gcok` GC-safety when the last name of a GC-safe token is dropped).
% local
% -spec xav_a64_csp_kill(list(), any(), map()) -> list().
xav_a64_csp_kill(St, Nm, Gcs) ->
    Rn = fun(X) -> case al_truthy(xav_a64_csp_tok_has_p(X, Nm)) of
            true ->
                R = xav_a64_csp_tmk(
                    al_car(X),
                    xav_list_fold(
                        fun(A, N) -> case (N =:= Nm) of
                                true -> A;
                                false -> al_cons(N, A)
                            end end,
                        nil,
                        xav_a64_csp_tnames(X)
                    )
                ),
                case ((not (R =:= unk)) andalso
                    ((not al_truthy(xav_a64_csp_dp_join_p(X, Gcs))) orelse al_truthy(xav_a64_csp_dp_join_p(R, Gcs)))) of
                    true -> R;
                    false -> case al_truthy(xav_a64_csp_tag0_p(X, Gcs)) of
                        true -> tag0;
                        false -> case al_truthy(xav_a64_csp_fxk_p(X, Gcs)) of
                            true -> fxk;
                            false -> case al_truthy(xav_a64_csp_gc_safe_p(X, Gcs)) of
                                true -> gcok;
                                false -> unk
                            end
                        end
                    end
                end;
            false -> X
        end end,
    S1 = xav_a64_csp_st_map_regs(St, 0, Rn),
    M0 = al_at(S1, 64),
    M1 = al_map_fold(fun(M, K, T1) -> T2 = Rn(T1),
    case (T2 =:= T1) of
        true -> M;
        false -> al_put(M, K, T2)
    end end, M0, M0),
    case (M1 =:= M0) of
        true -> S1;
        false -> al_put(S1, 64, M1)
    end.

%% `st` with `nm` dropped (xav-a64-csp-kill) when `kill-p` (an anchor of the identity class's root itself; a copy's
%% anchor names the same bits).
% local
% -spec xav_a64_csp_kill_if(list(), any(), any(), map()) -> list().
xav_a64_csp_kill_if(St, Nm, KillP, Gcs) ->
    case al_truthy(KillP) of
        true -> xav_a64_csp_kill(St, Nm, Gcs);
        false -> St
    end.

%% `st` with every word holding token `from` set to `to`.
% local
% -spec xav_a64_csp_subst_tok(list(), any(), any()) -> list().
xav_a64_csp_subst_tok(St, From, To) ->
    Rn = fun(X) -> case (X =:= From) of
            true -> To;
            false -> X
        end end,
    S1 = xav_a64_csp_st_map_regs(St, 0, Rn),
    M0 = al_at(S1, 64),
    M1 = al_map_fold(fun(M, K, T1) -> T2 = Rn(T1),
    case (T2 =:= T1) of
        true -> M;
        false -> al_put(M, K, T2)
    end end, M0, M0),
    case (M1 =:= M0) of
        true -> S1;
        false -> al_put(S1, 64, M1)
    end.

%% Token a copying instruction `ins` copies in state `st`: the source of a register move, or the frame word of an 8-byte
%% load through a frame address (a reload); nil for any other instruction.
% local
% -spec xav_a64_csp_copy_src(list(), list(), integer()) -> any().
xav_a64_csp_copy_src(St, Ins, Sl) ->
    case al_car(Ins) of
        'mov-rr' -> xav_a64_csp_gtok(St, xav_i2(Ins), true);
        AlCase_1 when AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'v-mov' -> al_at(St, al_wrap((32 + xav_i2(Ins))));
        'fmov-dx' -> xav_a64_csp_gtok(St, xav_i2(Ins), nil);
        AlCase_2 when AlCase_2 =:= 'ldur-x'; AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'ldr-d' -> B = xav_a64_csp_gtok(St, xav_i2(Ins), true),
        case ((is_list(B) andalso B =/= []) andalso
            (al_car(B) =:= f) andalso
            al_truthy(fixnump(xav_i3(Ins)))) of
            true -> al_map_get_or(al_at(St, 64), al_wrap((al_cdr(B) + al_car(al_cdr(xav_a64_csp_load_span(Ins))))), al_at(St, 65));
            false -> nil
        end;
        'ldp-off' -> B_1 = xav_a64_csp_gtok(St, xav_i3(Ins), true),
        case ((is_list(B_1) andalso B_1 =/= []) andalso
            (al_car(B_1) =:= f) andalso
            al_truthy(fixnump(xav_i4(Ins)))) of
            true ->
                Lo = al_wrap((al_cdr(B_1) + al_car(al_cdr(xav_a64_csp_load_span(Ins))))),
                case (Sl =:= xav_i1(Ins)) of
                    true -> al_map_get_or(al_at(St, 64), Lo, al_at(St, 65));
                    false -> case (Sl =:= xav_i2(Ins)) of
                        true -> al_map_get_or(al_at(St, 64), al_wrap((Lo + 8)), al_at(St, 65));
                        false -> nil
                    end
                end;
            false -> nil
        end;
        _ -> nil
    end.

%% True when runtime helper `tgt` always returns a tagged fixnum (`(w & 7) == 0`) in `x0`.
% -spec xav_a64_gc_rt_fix_ret_p(string()) -> boolean().
xav_a64_gc_rt_fix_ret_p(Tgt) ->
    case (Tgt =:= "rt_b_len") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Tgt =:= "rt_b_length") of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Tgt =:= "rt_b_string_length") of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            case (Tgt =:= "rt_b_vec_len") of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    case (Tgt =:= "rt_b_u8_vec_len") of
                                        AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                        _ ->
                                            case (Tgt =:= "rt_b_i64_vec_len") of
                                                AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                _ ->
                                                    case (Tgt =:= "rt_b_f64_vec_len") of
                                                        AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                        _ ->
                                                            case (Tgt =:= "rt_b_i32_vec_len") of
                                                                AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                _ ->
                                                                    case (Tgt =:= "rt_b_f32_vec_len") of
                                                                        AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                        _ ->
                                                                            case (Tgt =:= "rt_b_map_len") of
                                                                                AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                _ ->
                                                                                    case (Tgt =:= "rt_b_slice_len") of
                                                                                        AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                        _ ->
                                                                                            case (Tgt =:= "rt_b_strbuf_len") of
                                                                                                AlOr_12 when AlOr_12 =/= nil, AlOr_12 =/= false -> AlOr_12;
                                                                                                _ ->
                                                                                                    case (Tgt =:= "rt_b_u8_vec_ref") of
                                                                                                        AlOr_13 when AlOr_13 =/= nil, AlOr_13 =/= false -> AlOr_13;
                                                                                                        _ ->
                                                                                                            case (Tgt =:= "rt_b_i32_vec_ref") of
                                                                                                                AlOr_14 when AlOr_14 =/= nil, AlOr_14 =/= false -> AlOr_14;
                                                                                                                _ ->
                                                                                                                    case (Tgt =:= "rt_b_char_code") of
                                                                                                                        AlOr_15 when AlOr_15 =/= nil, AlOr_15 =/= false -> AlOr_15;
                                                                                                                        _ ->
                                                                                                                            case (Tgt =:= "rt_b_char_code_at") of
                                                                                                                                AlOr_16 when AlOr_16 =/= nil, AlOr_16 =/= false -> AlOr_16;
                                                                                                                                _ ->
                                                                                                                                    case (Tgt =:= "rt_b_bytes_byte") of
                                                                                                                                        AlOr_17 when AlOr_17 =/= nil, AlOr_17 =/= false -> AlOr_17;
                                                                                                                                        _ ->
                                                                                                                                            case (Tgt =:= "rt_b_bytes_u16_at") of
                                                                                                                                                AlOr_18 when AlOr_18 =/= nil, AlOr_18 =/= false -> AlOr_18;
                                                                                                                                                _ ->
                                                                                                                                                    case (Tgt =:= "rt_b_bytes_u32_at") of
                                                                                                                                                        AlOr_19 when AlOr_19 =/= nil, AlOr_19 =/= false -> AlOr_19;
                                                                                                                                                        _ ->
                                                                                                                                                            case (Tgt =:= "rt_b_bytes_find_byte") of
                                                                                                                                                                AlOr_20 when AlOr_20 =/= nil, AlOr_20 =/= false -> AlOr_20;
                                                                                                                                                                _ ->
                                                                                                                                                                    case (Tgt =:= "rt_b_bytes_find_byte_in") of
                                                                                                                                                                        AlOr_21 when AlOr_21 =/= nil, AlOr_21 =/= false -> AlOr_21;
                                                                                                                                                                        _ ->
                                                                                                                                                                            case (Tgt =:= "rt_b_bytes_find_json_special") of
                                                                                                                                                                                AlOr_22 when AlOr_22 =/= nil, AlOr_22 =/= false -> AlOr_22;
                                                                                                                                                                                _ ->
                                                                                                                                                                                    case (Tgt =:= "rt_b_bytes_find_html_special") of
                                                                                                                                                                                        AlOr_23 when AlOr_23 =/= nil, AlOr_23 =/= false -> AlOr_23;
                                                                                                                                                                                        _ ->
                                                                                                                                                                                            case (Tgt =:= "rt_b_bytes_skip_ws") of
                                                                                                                                                                                                AlOr_24 when AlOr_24 =/= nil, AlOr_24 =/= false -> AlOr_24;
                                                                                                                                                                                                _ ->
                                                                                                                                                                                                    case (Tgt =:= "rt_b_bytes_skip_json_ws") of
                                                                                                                                                                                                        AlOr_25 when AlOr_25 =/= nil, AlOr_25 =/= false -> AlOr_25;
                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                            case (Tgt =:= "rt_b_bytes_scan_atom") of
                                                                                                                                                                                                                AlOr_26 when AlOr_26 =/= nil, AlOr_26 =/= false -> AlOr_26;
                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                    case (Tgt =:= "rt_b_bytes_crc32c") of
                                                                                                                                                                                                                        AlOr_27 when AlOr_27 =/= nil, AlOr_27 =/= false -> AlOr_27;
                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                            case (Tgt =:= "rt_b_string_find") of
                                                                                                                                                                                                                                AlOr_28 when AlOr_28 =/= nil, AlOr_28 =/= false -> AlOr_28;
                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                    case (Tgt =:= "rt_b_string_index_of") of
                                                                                                                                                                                                                                        AlOr_29 when AlOr_29 =/= nil, AlOr_29 =/= false -> AlOr_29;
                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                            case (Tgt =:= "rt_ext_bytes_len") of
                                                                                                                                                                                                                                                AlOr_30 when AlOr_30 =/= nil, AlOr_30 =/= false -> AlOr_30;
                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ext_bytes_u8_at") of
                                                                                                                                                                                                                                                        AlOr_31 when AlOr_31 =/= nil, AlOr_31 =/= false -> AlOr_31;
                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                            case (Tgt =:= "rt_ext_bytes_u16_at") of
                                                                                                                                                                                                                                                                AlOr_32 when AlOr_32 =/= nil, AlOr_32 =/= false -> AlOr_32;
                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ext_bytes_u32_at") of
                                                                                                                                                                                                                                                                        AlOr_33 when AlOr_33 =/= nil, AlOr_33 =/= false -> AlOr_33;
                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_ext_bytes_crc32c") of
                                                                                                                                                                                                                                                                                AlOr_34 when AlOr_34 =/= nil, AlOr_34 =/= false -> AlOr_34;
                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_ext_bytes_cmp_str_range") of
                                                                                                                                                                                                                                                                                        AlOr_35 when AlOr_35 =/= nil, AlOr_35 =/= false -> AlOr_35;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_mut_bytes_len") of
                                                                                                                                                                                                                                                                                                AlOr_36 when AlOr_36 =/= nil, AlOr_36 =/= false -> AlOr_36;
                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_mut_bytes_u8_at") of
                                                                                                                                                                                                                                                                                                        AlOr_37 when AlOr_37 =/= nil, AlOr_37 =/= false -> AlOr_37;
                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_mut_bytes_u16_at") of
                                                                                                                                                                                                                                                                                                                AlOr_38 when AlOr_38 =/= nil, AlOr_38 =/= false -> AlOr_38;
                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_mut_bytes_u32_at") of
                                                                                                                                                                                                                                                                                                                        AlOr_39 when AlOr_39 =/= nil, AlOr_39 =/= false -> AlOr_39;
                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_b_i64_popcnt") of
                                                                                                                                                                                                                                                                                                                                AlOr_40 when AlOr_40 =/= nil, AlOr_40 =/= false -> AlOr_40;
                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                    case (Tgt =:= "rt_b_i64_ctz") of
                                                                                                                                                                                                                                                                                                                                        AlOr_41 when AlOr_41 =/= nil, AlOr_41 =/= false -> AlOr_41;
                                                                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                                                                            case (Tgt =:= "rt_b_i64_clz") of
                                                                                                                                                                                                                                                                                                                                                AlOr_42 when AlOr_42 =/= nil, AlOr_42 =/= false -> AlOr_42;
                                                                                                                                                                                                                                                                                                                                                _ ->
                                                                                                                                                                                                                                                                                                                                                    xav_str_starts_with_p(Tgt, "rt_b_fx_")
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

%% Mark multi-value `call`/`call.u` destinations `dsts[i]` whose lane `i < 8` is set in callee fixnum mask `cm`.
% -spec xav_a64_gc_mv_call_fix(any(), integer(), integer(), xai_str_set()) -> xai_str_set().
xav_a64_gc_mv_call_fix(Dsts, I, Cm, Acc) ->
    case ((not (is_list(Dsts) andalso Dsts =/= [])) orelse (I >= 8) orelse (Cm =:= 0)) of
        true -> Acc;
        false ->
            D = al_car(Dsts),
            Dnm = case (is_list(D) andalso D =/= []) of
                true -> xav_air_id(al_car(D));
                false -> nil
            end,
            Dty = case ((is_list(D) andalso D =/= []) andalso al_pairp(al_cdr(D))) of
                true -> xav_air_id(al_nth(1, D));
                false -> ""
            end,
            Hit = (is_list(Dnm) andalso (Dty =:= "val") andalso (not ((Cm band xav_bit(I)) =:= 0))),
            xav_a64_gc_mv_call_fix(
                al_cdr(Dsts),
                al_wrap((I + 1)),
                Cm,
                case al_truthy(Hit) of
                    true -> al_put(Acc, Dnm, true);
                    false -> Acc
                end
            )
    end.

%% Scan prologue/preheader `imap[k..lim)` tracking regs/slots holding `rstr` (`sp` set: reg `0..29` or `1000-off` for
%% `[x29+off]`) and regs/slots holding `sat_sub([rstr + 6], slack)` (`lm` map: key -> slack `>= 0`).
% local
% -spec xav_a64_bcs_scan_len(list(), integer(), integer(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_bcs_scan_len(Imap, K, Lim, Sp, Lm) ->
    case (K >= Lim) of
        true -> Lm;
        false ->
            Ins = al_at(Imap, K),
            Op = al_car(Ins),
            case ((Op =:= 'ldur-x') andalso
                (xav_i3(Ins) =:= 6) andalso
                al_truthy(fixnump(xav_i1(Ins))) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                maps:is_key(xav_i2(Ins), Sp)) of
                true -> xav_a64_bcs_scan_len(
                    Imap,
                    al_wrap((K + 1)),
                    Lim,
                    maps:remove(xav_i1(Ins), Sp),
                    al_put(Lm, xav_i1(Ins), 0)
                );
                false -> case ((Op =:= 'ldur-x') andalso
                    (xav_i2(Ins) =:= 29) andalso
                    al_truthy(fixnump(xav_i1(Ins))) andalso
                    al_truthy(fixnump(xav_i3(Ins))) andalso
                    (xav_i3(Ins) < 0)) of
                    true -> D = xav_i1(Ins),
                    Sk = al_wrap((1000 - xav_i3(Ins))),
                    Sp1 = case maps:is_key(Sk, Sp) of
                        true -> al_put(Sp, D, 1);
                        false -> maps:remove(D, Sp)
                    end,
                    Lm1 = case maps:is_key(Sk, Lm) of
                        true -> al_put(Lm, D, maps:get(Sk, Lm, nil));
                        false -> maps:remove(D, Lm)
                    end,
                    xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, Sp1, Lm1);
                    false -> case ((Op =:= 'stur-x') andalso
                        (xav_i2(Ins) =:= 29) andalso
                        al_truthy(fixnump(xav_i1(Ins))) andalso
                        al_truthy(fixnump(xav_i3(Ins))) andalso
                        (xav_i3(Ins) < 0)) of
                        true -> S = xav_i1(Ins),
                        Sk_1 = al_wrap((1000 - xav_i3(Ins))),
                        Sp1_1 = case maps:is_key(S, Sp) of
                            true -> al_put(Sp, Sk_1, 1);
                            false -> maps:remove(Sk_1, Sp)
                        end,
                        Lm1_1 = case maps:is_key(S, Lm) of
                            true -> al_put(Lm, Sk_1, maps:get(S, Lm, nil));
                            false -> maps:remove(Sk_1, Lm)
                        end,
                        xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, Sp1_1, Lm1_1);
                        false -> case ((Op =:= 'ldp-off') andalso
                            (xav_i3(Ins) =:= 29) andalso
                            al_truthy(fixnump(xav_i4(Ins))) andalso
                            (xav_i4(Ins) < 0)) of
                            true -> R0 = xav_i1(Ins),
                            R1 = xav_i2(Ins),
                            O0 = al_wrap((8 * xav_i4(Ins))),
                            K0 = al_wrap((1000 - O0)),
                            K1 = al_wrap((1000 - al_wrap((O0 + 8)))),
                            Sp0 = case maps:is_key(K0, Sp) of
                                true -> al_put(Sp, R0, 1);
                                false -> maps:remove(R0, Sp)
                            end,
                            Sp1_2 = case maps:is_key(K1, Sp) of
                                true -> al_put(Sp0, R1, 1);
                                false -> maps:remove(R1, Sp0)
                            end,
                            Lm0 = case maps:is_key(K0, Lm) of
                                true -> al_put(Lm, R0, maps:get(K0, Lm, nil));
                                false -> maps:remove(R0, Lm)
                            end,
                            Lm1_2 = case maps:is_key(K1, Lm) of
                                true -> al_put(Lm0, R1, maps:get(K1, Lm, nil));
                                false -> maps:remove(R1, Lm0)
                            end,
                            xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, Sp1_2, Lm1_2);
                            false -> case ((Op =:= 'stp-off') andalso
                                (xav_i3(Ins) =:= 29) andalso
                                al_truthy(fixnump(xav_i4(Ins))) andalso
                                (xav_i4(Ins) < 0)) of
                                true -> R0_1 = xav_i1(Ins),
                                R1_1 = xav_i2(Ins),
                                O0_1 = al_wrap((8 * xav_i4(Ins))),
                                K0_1 = al_wrap((1000 - O0_1)),
                                K1_1 = al_wrap((1000 - al_wrap((O0_1 + 8)))),
                                Sp0_1 = case maps:is_key(R0_1, Sp) of
                                    true -> al_put(Sp, K0_1, 1);
                                    false -> maps:remove(K0_1, Sp)
                                end,
                                Sp1_3 = case maps:is_key(R1_1, Sp) of
                                    true -> al_put(Sp0_1, K1_1, 1);
                                    false -> maps:remove(K1_1, Sp0_1)
                                end,
                                Lm0_1 = case maps:is_key(R0_1, Lm) of
                                    true -> al_put(Lm, K0_1, maps:get(R0_1, Lm, nil));
                                    false -> maps:remove(K0_1, Lm)
                                end,
                                Lm1_3 = case maps:is_key(R1_1, Lm) of
                                    true -> al_put(Lm0_1, K1_1, maps:get(R1_1, Lm, nil));
                                    false -> maps:remove(K1_1, Lm0_1)
                                end,
                                xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, Sp1_3, Lm1_3);
                                false -> case ((Op =:= 'mov-rr') andalso
                                    al_truthy(fixnump(xav_i1(Ins))) andalso
                                    al_truthy(fixnump(xav_i2(Ins)))) of
                                    true -> D_1 = xav_i1(Ins),
                                    S_1 = xav_i2(Ins),
                                    Sp1_4 = case maps:is_key(S_1, Sp) of
                                        true -> al_put(Sp, D_1, 1);
                                        false -> maps:remove(D_1, Sp)
                                    end,
                                    Lm1_4 = case maps:is_key(S_1, Lm) of
                                        true -> al_put(Lm, D_1, maps:get(S_1, Lm, nil));
                                        false -> maps:remove(D_1, Lm)
                                    end,
                                    xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, Sp1_4, Lm1_4);
                                    false -> case ((Op =:= csel) andalso
                                        (xav_i3(Ins) =:= 31) andalso
                                        (((xav_i4(Ins) =:= "cs") andalso
                                                (K >= 2) andalso
                                                al_truthy(begin
                                                    I1 = al_at(Imap, al_wrap((K - 1))),
                                                    I2 = al_at(Imap, al_wrap((K - 2))),
                                                    case (al_car(I1) =:= 'sub-i') of
                                                        true ->
                                                            case (xav_i1(I1) =:= xav_i2(Ins)) of
                                                                true ->
                                                                    case al_truthy(fixnump(xav_i3(I1))) of
                                                                        true ->
                                                                            ((xav_i3(I1) > 0) andalso
                                                                                (al_car(I2) =:= 'cmp-i') andalso
                                                                                (xav_i1(I2) =:= xav_i2(I1)) andalso
                                                                                (xav_i2(I2) =:= xav_i3(I1)) andalso
                                                                                maps:is_key(xav_i2(I1), Lm));
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end
                                                end)) orelse
                                            ((xav_i4(Ins) =:= "ne") andalso
                                                (K >= 4) andalso
                                                al_truthy(begin
                                                    I1_1 = al_at(Imap, al_wrap((K - 1))),
                                                    I2_1 = al_at(Imap, al_wrap((K - 2))),
                                                    I3 = al_at(Imap, al_wrap((K - 3))),
                                                    I4 = al_at(Imap, al_wrap((K - 4))),
                                                    case (al_car(I1_1) =:= 'cmp-i') of
                                                        true ->
                                                            case (xav_i2(I1_1) =:= 0) of
                                                                true ->
                                                                    case (al_car(I3) =:= cset) of
                                                                        true ->
                                                                            case (xav_i1(I3) =:= xav_i1(I1_1)) of
                                                                                true ->
                                                                                    case (xav_i2(I3) =:= "cs") of
                                                                                        true ->
                                                                                            case (al_car(I2_1) =:= 'sub-i') of
                                                                                                true ->
                                                                                                    case (xav_i1(I2_1) =:= xav_i2(Ins)) of
                                                                                                        true ->
                                                                                                            case al_truthy(fixnump(xav_i3(I2_1))) of
                                                                                                                true ->
                                                                                                                    ((xav_i3(I2_1) > 0) andalso
                                                                                                                        (al_car(I4) =:= 'cmp-i') andalso
                                                                                                                        (xav_i1(I4) =:= xav_i2(I2_1)) andalso
                                                                                                                        (xav_i2(I4) =:= xav_i3(I2_1)) andalso
                                                                                                                        maps:is_key(xav_i2(I2_1), Lm));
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
                                                    end
                                                end)))) of
                                        true -> D_2 = xav_i1(Ins),
                                        Subi = al_at(Imap, case (xav_i4(Ins) =:= "cs") of
    true -> al_wrap((K - 1));
    false -> al_wrap((K - 2))
end),
                                        Sl = al_wrap((maps:get(xav_i2(Subi), Lm, nil) + xav_i3(Subi))),
                                        xav_a64_bcs_scan_len(Imap, al_wrap((K + 1)), Lim, maps:remove(D_2, Sp), al_put(Lm, D_2, Sl));
                                        false -> case al_truthy(case Op of
                                            AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr -> true;
                                            _ -> nil
                                        end) of
                                            true -> xav_a64_bcs_scan_len(
                                                Imap,
                                                al_wrap((K + 1)),
                                                Lim,
                                                xav_a64_bcs_del_caller(Sp, 0),
                                                xav_a64_bcs_del_caller(Lm, 0)
                                            );
                                            false -> Wm = xav_a64_gpr_write_mask(Ins),
                                            xav_a64_bcs_scan_len(
                                                Imap,
                                                al_wrap((K + 1)),
                                                Lim,
                                                xav_a64_bcs_del_mask(Sp, Wm, 0),
                                                xav_a64_bcs_del_mask(Lm, Wm, 0)
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Delete caller-saved GPR keys `0..18` from `m`.
% local
% -spec xav_a64_bcs_del_caller(xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_bcs_del_caller(M, R) ->
    case (R >= 19) of
        true -> M;
        false ->
            xav_a64_bcs_del_caller(
                case maps:is_key(R, M) of
                    true -> maps:remove(R, M);
                    false -> M
                end,
                al_wrap((R + 1))
            )
    end.

%% Delete GPR keys `0..29` set in bitmask `wm` from `m`.
% local
% -spec xav_a64_bcs_del_mask(xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_bcs_del_mask(M, Wm, R) ->
    case ((Wm =:= 0) orelse (R >= 30)) of
        true -> M;
        false -> case (not ((Wm band xav_bit(R)) =:= 0)) of
            true -> xav_a64_bcs_del_mask(
                case maps:is_key(R, M) of
                    true -> maps:remove(R, M);
                    false -> M
                end,
                Wm,
                al_wrap((R + 1))
            );
            false -> xav_a64_bcs_del_mask(M, Wm, al_wrap((R + 1)))
        end
    end.

%% Scan backward `imap[j..lim)` (stopping on any write to `rlen`, label, or call) for `(ldur-x rlen 29 off)` in `lm`.
% local
% -spec xav_a64_bcs_find_rlen_ld(list(), integer(), integer(), integer(), xai_int_int_map()) -> integer().
xav_a64_bcs_find_rlen_ld(Imap, J, Lim, Rlen, Lm) ->
    case (J < Lim) of
        true -> -1;
        false ->
            P = al_at(Imap, J),
            Op = al_car(P),
            case ((Op =:= 'ldur-x') andalso
                (xav_i1(P) =:= Rlen) andalso
                (xav_i2(P) =:= 29) andalso
                al_truthy(fixnump(xav_i3(P))) andalso
                (xav_i3(P) < 0) andalso
                maps:is_key(al_wrap((1000 - xav_i3(P))), Lm)) of
                true -> maps:get(al_wrap((1000 - xav_i3(P))), Lm, nil);
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                    _ -> nil
                end) of
                    true -> -1;
                    false -> case (not ((xav_a64_gpr_write_mask(P) band xav_bit(Rlen)) =:= 0)) of
                        true -> -1;
                        false -> xav_a64_bcs_find_rlen_ld(Imap, al_wrap((J - 1)), Lim, Rlen, Lm)
                    end
                end
            end
    end.

%% Resolve string-length slack (`>= 0`) of register `rlen` at `imap[k]` using `lm` (directly or via `(ldur-x rlen 29 off)`).
% local
% -spec xav_a64_bcs_rlen_slack(list(), integer(), integer(), xai_int_int_map()) -> integer().
xav_a64_bcs_rlen_slack(Imap, K, Rlen, Lm) ->
    case maps:is_key(Rlen, Lm) of
        true -> maps:get(Rlen, Lm, nil);
        false ->
            xav_a64_bcs_find_rlen_ld(
                Imap,
                al_wrap((K - 1)),
                case (al_wrap((K - 10)) > 0) of
                    true -> al_wrap((K - 10));
                    false -> 0
                end,
                Rlen,
                Lm
            )
    end.

%% Find the tagged fixnum source register `rfix` of `(sbfm didx rfix 3 63)` in `imap[j..lim)` without overwriting `didx`.
% local
% -spec xav_a64_bcs_fix_src(list(), integer(), integer(), integer()) -> integer().
xav_a64_bcs_fix_src(Imap, J, Lim, Didx) ->
    case (J < Lim) of
        true -> -1;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= sbfm) andalso
                (xav_i1(Ins) =:= Didx) andalso
                (xav_i3(Ins) =:= 3) andalso
                (xav_i4(Ins) =:= 63) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) >= 0) andalso
                (xav_i2(Ins) < 28)) of
                true -> xav_i2(Ins);
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                    _ -> nil
                end) of
                    true -> -1;
                    false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(Didx)) =:= 0)) of
                        true -> -1;
                        false -> xav_a64_bcs_fix_src(Imap, al_wrap((J - 1)), Lim, Didx)
                    end
                end
            end
    end.

%% Find sole branch targeting `lbl` in `imap[k..n)` (`-1` if none, `-2` if multiple).
% local
% -spec xav_a64_bcs_sole_br(list(), integer(), integer(), any(), integer()) -> integer().
xav_a64_bcs_sole_br(Imap, K, N, Lbl, Found) ->
    case (K >= N) of
        true -> Found;
        false ->
            Ins = al_at(Imap, K),
            Op = al_car(Ins),
            Tg = case Op of
                AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far' -> xav_i1(Ins);
                AlCase_2 when AlCase_2 =:= bcond; AlCase_2 =:= 'bcond-far'; AlCase_2 =:= cbz; AlCase_2 =:= cbnz -> xav_i2(Ins);
                AlCase_3 when AlCase_3 =:= tbz; AlCase_3 =:= tbnz -> xav_i3(Ins);
                _ -> nil
            end,
            case ((not (Tg =:= nil orelse Tg =:= [])) andalso (Tg =:= Lbl)) of
                true ->
                    case (Found >= 0) of
                        true -> -2;
                        false -> xav_a64_bcs_sole_br(Imap, al_wrap((K + 1)), N, Lbl, K)
                    end;
                false -> xav_a64_bcs_sole_br(Imap, al_wrap((K + 1)), N, Lbl, Found)
            end
    end.

%% Scan backward `j..lim` for `(cmp-r didx rlen); (bcond "cs" _)` (and optional `+M` high-byte check) proving
%% `0 <= didx` and `didx + req < len(rstr)`. `has-lo` tracks `didx < len`, `max-m` tracks proved margin `>= req`.
% local
% -spec xav_a64_bcs_find_chk(list(), integer(), integer(), integer(), integer(), integer(), xai_int_int_map(), boolean(), integer(), boolean()) -> boolean().
xav_a64_bcs_find_chk(Imap, J, Lim, Didx, Rfix, Req, Lm, HasLo, MaxM, AllowLbl) ->
    case (al_truthy(HasLo) andalso (MaxM >= Req)) of
        true -> true;
        false -> case (J < Lim) of
            true -> nil;
            false -> Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= bcond) andalso
                (xav_i1(Ins) =:= "cs") andalso
                (J > 0) andalso
                (al_car(al_at(Imap, al_wrap((J - 1)))) =:= 'cmp-r') andalso
                al_truthy(fixnump(xav_i2(al_at(Imap, al_wrap((J - 1))))))) of
                true -> Ci = al_at(Imap, al_wrap((J - 1))),
                R1 = xav_i1(Ci),
                Sl = xav_a64_bcs_rlen_slack(Imap, al_wrap((J - 1)), xav_i2(Ci), Lm),
                Ak = case ((J >= 3) andalso
                    (al_car(al_at(Imap, al_wrap((J - 2)))) =:= 'ldur-x') andalso
                    (xav_i1(al_at(Imap, al_wrap((J - 2)))) =:= xav_i2(Ci))) of
                    true -> al_wrap((J - 3));
                    false -> al_wrap((J - 2))
                end,
                case ((Sl >= 0) andalso (R1 =:= Didx)) of
                    true -> xav_a64_bcs_find_chk(
                        Imap,
                        al_wrap((J - 2)),
                        Lim,
                        Didx,
                        Rfix,
                        Req,
                        Lm,
                        true,
                        case (Sl > MaxM) of
                            true -> Sl;
                            false -> MaxM
                        end,
                        AllowLbl
                    );
                    false -> case ((Sl >= 0) andalso
                        (Ak >= 0) andalso
                        (al_car(al_at(Imap, Ak)) =:= 'add-i') andalso
                        (xav_i1(al_at(Imap, Ak)) =:= R1) andalso
                        (xav_i2(al_at(Imap, Ak)) =:= Didx) andalso
                        al_truthy(fixnump(xav_i3(al_at(Imap, Ak)))) andalso
                        (xav_i3(al_at(Imap, Ak)) > 0)) of
                        true -> M1 = al_wrap((Sl + xav_i3(al_at(Imap, Ak)))),
                        xav_a64_bcs_find_chk(
                            Imap,
                            al_wrap((Ak - 1)),
                            Lim,
                            Didx,
                            Rfix,
                            Req,
                            Lm,
                            HasLo,
                            case (M1 > MaxM) of
                                true -> M1;
                                false -> MaxM
                            end,
                            AllowLbl
                        );
                        false -> case ((Sl >= 0) andalso
                            (Rfix >= 0) andalso
                            (J >= 3) andalso
                            (al_car(al_at(Imap, al_wrap((J - 2)))) =:= sbfm) andalso
                            (xav_i1(al_at(Imap, al_wrap((J - 2)))) =:= R1) andalso
                            (xav_i3(al_at(Imap, al_wrap((J - 2)))) =:= 3) andalso
                            (xav_i4(al_at(Imap, al_wrap((J - 2)))) =:= 63) andalso
                            (al_car(al_at(Imap, al_wrap((J - 3)))) =:= 'add-i') andalso
                            (xav_i1(al_at(Imap, al_wrap((J - 3)))) =:= xav_i2(al_at(Imap, al_wrap((J - 2))))) andalso
                            (xav_i2(al_at(Imap, al_wrap((J - 3)))) =:= Rfix) andalso
                            al_truthy(fixnump(xav_i3(al_at(Imap, al_wrap((J - 3)))))) andalso
                            (xav_i3(al_at(Imap, al_wrap((J - 3)))) > 0) andalso
                            ((xav_i3(al_at(Imap, al_wrap((J - 3)))) band 7) =:= 0)) of
                            true -> M1_1 = al_wrap((Sl + (xav_i3(al_at(Imap, al_wrap((J - 3)))) bsr 3))),
                            xav_a64_bcs_find_chk(
                                Imap,
                                al_wrap((J - 4)),
                                Lim,
                                Didx,
                                Rfix,
                                Req,
                                Lm,
                                HasLo,
                                case (M1_1 > MaxM) of
                                    true -> M1_1;
                                    false -> MaxM
                                end,
                                AllowLbl
                            );
                            false -> xav_a64_bcs_find_chk(Imap, al_wrap((J - 1)), Lim, Didx, Rfix, Req, Lm, HasLo, MaxM, AllowLbl)
                        end
                    end
                end;
                false -> case ((Op =:= lbl) andalso al_truthy(AllowLbl) andalso (Req =:= 0)) of
                    true -> xav_a64_bcs_find_chk(Imap, al_wrap((J - 1)), Lim, Didx, Rfix, Req, Lm, HasLo, MaxM, nil);
                    false -> case ((Op =:= lbl) andalso
                        al_truthy(AllowLbl) andalso
                        (not al_truthy(HasLo)) andalso
                        (MaxM >= Req) andalso
                        (J > 0) andalso
                        al_truthy(case al_car(al_at(Imap, al_wrap((J - 1)))) of
                            AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                            _ -> nil
                        end)) of
                        true -> Pj = xav_a64_bcs_sole_br(Imap, 0, al_len(Imap), xav_i1(Ins), -1),
                        case (Pj > 0) of
                            true ->
                                xav_a64_bcs_find_chk(
                                    Imap,
                                    al_wrap((Pj - 1)),
                                    case (al_wrap((Pj - 12)) > 0) of
                                        true -> al_wrap((Pj - 12));
                                        false -> 0
                                    end,
                                    Didx,
                                    -1,
                                    0,
                                    Lm,
                                    nil,
                                    -1,
                                    nil
                                );
                            false -> nil
                        end;
                        false -> case al_truthy(case Op of
                            AlCase_2 when AlCase_2 =:= lbl; AlCase_2 =:= bl; AlCase_2 =:= blr; AlCase_2 =:= b; AlCase_2 =:= 'b-far'; AlCase_2 =:= ret; AlCase_2 =:= br; AlCase_2 =:= brk -> true;
                            _ -> nil
                        end) of
                            true -> nil;
                            false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(Didx)) =:= 0)) of
                                true -> case ((Req =:= 0) andalso
                                    (Op =:= 'add-i') andalso
                                    (xav_i1(Ins) =:= Didx) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    al_truthy(fixnump(xav_i3(Ins))) andalso
                                    (xav_i3(Ins) >= 1) andalso
                                    (xav_i3(Ins) =< 8)) of
                                    true -> xav_a64_bcs_find_chk(Imap, al_wrap((J - 1)), Lim, xav_i2(Ins), -1, xav_i3(Ins), Lm, nil, -1, nil);
                                    false -> nil
                                end;
                                false -> xav_a64_bcs_find_chk(Imap, al_wrap((J - 1)), Lim, Didx, Rfix, Req, Lm, HasLo, MaxM, AllowLbl)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Find `(add-i base rstr 13/14)` in `imap[j..lim)` without intervening write to `base` or call, returning `(values pos rstr off)`.
% local
% -spec xav_a64_bcs_find_base(list(), integer(), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
xav_a64_bcs_find_base(Imap, J, Lim, Base, W) ->
    case (J < Lim) of
        true -> {values, -1, -1, 0};
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 'add-i') andalso
                (xav_i1(Ins) =:= Base) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) >= 0) andalso
                (xav_i2(Ins) < 28) andalso
                ((xav_i3(Ins) =:= 14) orelse ((xav_i3(Ins) =:= 13) andalso (W =:= 8)))) of
                true -> {values, J, xav_i2(Ins), xav_i3(Ins)};
                false -> case al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= ret; AlCase_1 =:= br; AlCase_1 =:= brk -> true;
                    _ -> nil
                end) of
                    true -> {values, -1, -1, 0};
                    false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(Base)) =:= 0)) of
                        true -> {values, -1, -1, 0};
                        false -> xav_a64_bcs_find_base(Imap, al_wrap((J - 1)), Lim, Base, W)
                    end
                end
            end
    end.

%% Find the entry register `s` copied into `rstr` via `(mov-rr rstr s)` or `(stur-x s 29 ssl)` in `imap[k..lim)`.
% local
% -spec xav_a64_bcs_orig_reg(list(), integer(), integer(), integer(), integer()) -> integer().
xav_a64_bcs_orig_reg(Imap, K, Lim, Rstr, Ssl) ->
    case (K >= Lim) of
        true -> -1;
        false ->
            Ins = al_at(Imap, K),
            Op = al_car(Ins),
            case ((Ssl =:= 0) andalso
                (Op =:= 'mov-rr') andalso
                (xav_i1(Ins) =:= Rstr) andalso
                al_truthy(fixnump(xav_i2(Ins))) andalso
                (xav_i2(Ins) < 8)) of
                true -> xav_i2(Ins);
                false -> case ((Ssl < 0) andalso
                    (Op =:= 'stur-x') andalso
                    (xav_i2(Ins) =:= 29) andalso
                    (xav_i3(Ins) =:= Ssl) andalso
                    al_truthy(fixnump(xav_i1(Ins))) andalso
                    (xav_i1(Ins) < 8)) of
                    true -> xav_i1(Ins);
                    false -> case ((Ssl < 0) andalso
                        (Op =:= 'stp-off') andalso
                        (xav_i3(Ins) =:= 29) andalso
                        al_truthy(fixnump(xav_i4(Ins)))) of
                        true -> O0 = al_wrap((8 * xav_i4(Ins))),
                        Sr = case (O0 =:= Ssl) of
                            true -> xav_i1(Ins);
                            false -> case (al_wrap((O0 + 8)) =:= Ssl) of
                                true -> xav_i2(Ins);
                                false -> -1
                            end
                        end,
                        case (al_truthy(fixnump(Sr)) andalso (Sr >= 0) andalso (Sr < 8)) of
                            true -> Sr;
                            false -> case (al_truthy(fixnump(Sr)) andalso
                                (Sr >= 8) andalso
                                (K > 0) andalso
                                (al_car(al_at(Imap, al_wrap((K - 1)))) =:= 'ldur-x') andalso
                                (xav_i1(al_at(Imap, al_wrap((K - 1)))) =:= Sr) andalso
                                (xav_i2(al_at(Imap, al_wrap((K - 1)))) =:= 29) andalso
                                al_truthy(fixnump(xav_i3(al_at(Imap, al_wrap((K - 1)))))) andalso
                                (xav_i3(al_at(Imap, al_wrap((K - 1)))) < 0)) of
                                true -> xav_a64_bcs_orig_reg(Imap, 0, K, Rstr, xav_i3(al_at(Imap, al_wrap((K - 1)))));
                                false -> xav_a64_bcs_orig_reg(Imap, al_wrap((K + 1)), Lim, Rstr, Ssl)
                            end
                        end;
                        false -> xav_a64_bcs_orig_reg(Imap, al_wrap((K + 1)), Lim, Rstr, Ssl)
                    end
                end
            end
    end.

%% True when `sub` is a tag-5 vector subtype whose `[rb + 3]` word is an immutable 64-bit integer element count.
% local
% -spec xav_a64_sa_vec_sub_p(any()) -> boolean().
xav_a64_sa_vec_sub_p(Sub) ->
    case al_truthy(fixnump(Sub)) of
        true ->
            ((Sub =:= 56) orelse
                (Sub =:= 88) orelse
                (Sub =:= 104) orelse
                (Sub =:= 136) orelse
                (Sub =:= 184) orelse
                (Sub =:= 248));
        false -> nil
    end.

%% Backward scan in `[lo, k]` confirming straight-line dominating `(and-bm t2 rb 0 2; cmp-i t2 5; bcond ne)` and
%% `(ldur-x t rb -5; and-bm t t 61 4; cmp-i t vec-sub; bcond ne)` guards on `rb` with no intervening label, call,
%% store, or write to `rb`.
% local
% -spec xav_a64_sa_vec_len_guard_p(list(), integer(), integer(), integer(), boolean()) -> boolean().
xav_a64_sa_vec_len_guard_p(Imap, K, Lo, Rb, SubOk) ->
    case (K < Lo) of
        true -> nil;
        false ->
            Ins = al_at(Imap, K),
            Op = al_car(Ins),
            case al_truthy(case Op of
                AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= b; AlCase_1 =:= 'b-far'; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= brk; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= 'str-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'stp-d-off'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'str-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'str-q'; AlCase_1 =:= 'stur-q'; AlCase_1 =:= 'stp-q-off'; AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rh' -> true;
                _ -> nil
            end) of
                true -> nil;
                false -> case (not ((xav_a64_gpr_write_mask(Ins) band xav_bit(Rb)) =:= 0)) of
                    true -> nil;
                    false -> case ((not al_truthy(SubOk)) andalso
                        (K >= 3) andalso
                        (Op =:= bcond) andalso
                        (xav_i1(Ins) =:= "ne") andalso
                        al_truthy(begin
                            I1 = al_at(Imap, al_wrap((K - 1))),
                            I2 = al_at(Imap, al_wrap((K - 2))),
                            I3 = al_at(Imap, al_wrap((K - 3))),
                            case (al_car(I1) =:= 'cmp-i') of
                                true ->
                                    case al_truthy(xav_a64_sa_vec_sub_p(xav_i2(I1))) of
                                        true ->
                                            begin
                                                T1 = xav_i1(I1),
                                                case al_truthy(fixnump(T1)) of
                                                    true ->
                                                        ((T1 >= 0) andalso
                                                            (T1 < 30) andalso
                                                            (not (T1 =:= Rb)) andalso
                                                            (al_car(I2) =:= 'and-bm') andalso
                                                            (xav_i1(I2) =:= T1) andalso
                                                            (xav_i2(I2) =:= T1) andalso
                                                            (xav_i3(I2) =:= 61) andalso
                                                            (xav_i4(I2) =:= 4) andalso
                                                            (al_car(I3) =:= 'ldur-x') andalso
                                                            (xav_i1(I3) =:= T1) andalso
                                                            (xav_i2(I3) =:= Rb) andalso
                                                            (xav_i3(I3) =:= -5));
                                                    false -> nil
                                                end
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end
                        end)) of
                        true -> xav_a64_sa_vec_len_guard_p(Imap, al_wrap((K - 4)), Lo, Rb, true);
                        false -> case (al_truthy(SubOk) andalso
                            (K >= 2) andalso
                            (Op =:= bcond) andalso
                            (xav_i1(Ins) =:= "ne") andalso
                            al_truthy(begin
                                I1_1 = al_at(Imap, al_wrap((K - 1))),
                                I2_1 = al_at(Imap, al_wrap((K - 2))),
                                case (al_car(I1_1) =:= 'cmp-i') of
                                    true ->
                                        case (xav_i2(I1_1) =:= 5) of
                                            true ->
                                                begin
                                                    T2 = xav_i1(I1_1),
                                                    case al_truthy(fixnump(T2)) of
                                                        true ->
                                                            ((T2 >= 0) andalso
                                                                (T2 < 30) andalso
                                                                (not (T2 =:= Rb)) andalso
                                                                (al_car(I2_1) =:= 'and-bm') andalso
                                                                (xav_i1(I2_1) =:= T2) andalso
                                                                (xav_i2(I2_1) =:= Rb) andalso
                                                                (xav_i3(I2_1) =:= 0) andalso
                                                                (xav_i4(I2_1) =:= 2));
                                                        false -> nil
                                                    end
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end
                            end)) of
                            true -> true;
                            false -> xav_a64_sa_vec_len_guard_p(Imap, al_wrap((K - 1)), Lo, Rb, SubOk)
                        end
                    end
                end
            end
    end.

%% True when `(ldur-x d rb 6)` reads a verified-AIR-L string length word, or `(ldur-x d rb 3)` reads a length word
%% of a straight-line tag-5 vector-subtype-guarded register (never frame/TCB/sp-off).
% -spec xav_a64_sa_str_len_ld_p(atom(), integer(), any(), xai_str_int_map(), integer(), integer(), any(), list(), integer()) -> boolean().
xav_a64_sa_str_len_ld_p(Op, Off, Rb, Xlens, Spm, Tcm, SpOff, Imap, Idx) ->
    case (Op =:= 'ldur-x') of
        true ->
            case al_truthy(fixnump(Rb)) of
                true ->
                    case (Rb >= 0) of
                        true ->
                            case (Rb < 28) of
                                true ->
                                    case (((Spm bor Tcm) band xav_bit(Rb)) =:= 0) of
                                        true ->
                                            case ((SpOff =:= nil orelse SpOff =:= []) orelse (not maps:is_key(Rb, SpOff))) of
                                                true ->
                                                    case ((Off =:= 6) andalso (al_len(Xlens) > 0)) of
                                                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                                        _ ->
                                                            case (Off =:= 3) of
                                                                true ->
                                                                    case (Idx > 5) of
                                                                        true ->
                                                                            xav_a64_sa_vec_len_guard_p(
                                                                                Imap,
                                                                                al_wrap((Idx - 1)),
                                                                                case (al_wrap((Idx - 24)) > 0) of
                                                                                    true -> al_wrap((Idx - 24));
                                                                                    false -> 0
                                                                                end,
                                                                                Rb,
                                                                                nil
                                                                            );
                                                                        false -> nil
                                                                    end;
                                                                false -> nil
                                                            end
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
    end.

%% Compute tag-7 fixnum-proven mask for `(and-bm rd rn 0 2)`: for in-place `rd == rn`, expand live copies of `rn`
%% before `rd` is overwritten and clear `rd`'s own bit.
% -spec xav_a64_gc_andbm_t7_mask(integer(), integer(), xai_int_int_map(), integer()) -> integer().
xav_a64_gc_andbm_t7_mask(Rd, Rn, Om, ExpM) ->
    B = (case (Rd =:= Rn) of
    true -> ExpM;
    false -> xav_bit(Rn)
end bor al_map_get_or(Om, Rn, 0)),
    case ((Rd >= 0) andalso (Rd < 31)) of
        true -> (B band (xav_bit(Rd) bxor -1));
        false -> B
    end.

%% Drop or narrow `orr-m` entries affected by GPR write mask `wm` (narrowing `700..780` tag-test bitmasks when only
%% a subset of tested registers is overwritten, and deleting when the tag/boolean register itself is written).
% -spec xav_a64_gc_orrm_kill(list(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_gc_orrm_kill(Ks, Om, Wm) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Om;
        false ->
            K = al_car(Ks),
            V = maps:get(K, Om, nil),
            case (((K >= 700) andalso (K < 731)) orelse ((K >= 750) andalso (K < 781))) of
                true -> R = case (K >= 750) of
                    true -> al_wrap((K - 750));
                    false -> al_wrap((K - 700))
                end,
                case (not ((Wm band xav_bit(R)) =:= 0)) of
                    true -> xav_a64_gc_orrm_kill(al_cdr(Ks), maps:remove(K, Om), Wm);
                    false -> case (not ((Wm band V) =:= 0)) of
                        true -> Nv = (V band (Wm bxor -1)),
                        xav_a64_gc_orrm_kill(
                            al_cdr(Ks),
                            case (Nv =:= 0) of
                                true -> maps:remove(K, Om);
                                false -> al_put(Om, K, Nv)
                            end,
                            Wm
                        );
                        false -> xav_a64_gc_orrm_kill(al_cdr(Ks), Om, Wm)
                    end
                end;
                false -> Hit = case ((K >= 600) andalso (K < 631)) of
                    true -> ((not ((Wm band xav_bit(al_wrap((K - 600)))) =:= 0)) orelse
                        ((V >= 10) andalso (V =< 40) andalso (not ((Wm band xav_bit(al_wrap((V - 10)))) =:= 0))) orelse
                        ((V >= 50) andalso (V =< 80) andalso (not ((Wm band xav_bit(al_wrap((V - 50)))) =:= 0))));
                    false -> case (K =:= 640) of
                        true -> ((not ((Wm band xav_bit((V bsr 5))) =:= 0)) orelse (not ((Wm band xav_bit((V band 31))) =:= 0)));
                        false -> case ((K >= 512) andalso (K < 543)) of
                            true -> (not ((Wm band xav_bit(al_wrap((K - 512)))) =:= 0));
                            false -> case ((K >= 800) andalso (K < 831)) of
                                true -> (not ((Wm band xav_bit(al_wrap((K - 800)))) =:= 0));
                                false -> case ((K >= 256) andalso (K < 287)) of
                                    true -> ((not ((Wm band xav_bit(al_wrap((K - 256)))) =:= 0)) orelse (not ((Wm band xav_bit(V)) =:= 0)));
                                    false -> case ((K >= 64) andalso (K < 95)) of
                                        true -> (not ((Wm band xav_bit(al_wrap((K - 64)))) =:= 0));
                                        false -> case ((K =:= 130) orelse (K =:= 132)) of
                                            true -> (not ((Wm band xav_bit(V)) =:= 0));
                                            false -> case ((K >= 0) andalso (K < 31)) of
                                                true -> ((not ((Wm band xav_bit(K)) =:= 0)) orelse (not ((Wm band V) =:= 0)));
                                                false -> nil
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end,
                xav_a64_gc_orrm_kill(
                    al_cdr(Ks),
                    case al_truthy(Hit) of
                        true -> maps:remove(K, Om);
                        false -> Om
                    end,
                    Wm
                )
            end
    end.

%% Intersect two `orr-m` maps at a CFG join: bitmask-intersect `700..780` tag-proof sets, exact-match all other keys.
% -spec xav_a64_gc_om_inter(list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_om_inter(Ks, A, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (not maps:is_key(K, B)) of
                true -> xav_a64_gc_om_inter(al_cdr(Ks), A, B, Acc);
                false ->
                    Va = maps:get(K, A, nil),
                    Vb = maps:get(K, B, nil),
                    case (((K >= 700) andalso (K < 731)) orelse ((K >= 750) andalso (K < 781))) of
                        true -> Nv = (Va band Vb),
                        xav_a64_gc_om_inter(
                            al_cdr(Ks),
                            A,
                            B,
                            case (Nv =:= 0) of
                                true -> Acc;
                                false -> al_put(Acc, K, Nv)
                            end
                        );
                        false -> case (Va =:= Vb) of
                            true -> xav_a64_gc_om_inter(al_cdr(Ks), A, B, al_put(Acc, K, Va));
                            false -> xav_a64_gc_om_inter(al_cdr(Ks), A, B, Acc)
                        end
                    end
            end
    end.

%% Preserve callee-saved (`x19..x25`, mask `66584576`) `700..780` tag-proof entries across a call (ABI preserves
%% `x19..x25`, and GC relocation preserves low 3 tag bits of `x19..x22`).
% -spec xav_a64_gc_om_call_keep(list(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_gc_om_call_keep(Ks, Om, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (((K >= 719) andalso (K =< 725)) orelse ((K >= 769) andalso (K =< 775))) of
                true ->
                    Nv = (maps:get(K, Om, nil) band 66584576),
                    xav_a64_gc_om_call_keep(
                        al_cdr(Ks),
                        Om,
                        case (Nv =:= 0) of
                            true -> Acc;
                            false -> al_put(Acc, K, Nv)
                        end
                    );
                false -> xav_a64_gc_om_call_keep(al_cdr(Ks), Om, Acc)
            end
    end.

%% Record `cset rd eq/ne` tag-test boolean provenance in `om[750+rd]` (`eq`) or `om[700+rd]` (`ne`) when `st0` holds
%% an active NZCV fixnum test (`cinv == -1`, `cfxm != 0`), clearing `rd`'s own bit from the proven register mask.
% -spec xav_a64_gc_cset_om(list(), list(), integer(), any()) -> list().
xav_a64_gc_cset_om(St0, S1, Rd, Cc) ->
    Cfxm = al_at(St0, 12),
    Cinv = al_at(St0, 13),
    case ((Cinv =:= -1) andalso
        (not (Cfxm =:= 0)) andalso
        (Rd >= 0) andalso
        (Rd < 31) andalso
        is_list(Cc)) of
        true ->
            Fm = (Cfxm band (xav_bit(Rd) bxor -1)),
            case (Fm =:= 0) of
                true -> S1;
                false -> case ((Cc =:= "eq") orelse (Cc =:= "e")) of
                    true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((750 + Rd)), Fm));
                    false -> case (Cc =:= "ne") of
                        true -> al_put(S1, 15, al_put(al_at(S1, 15), al_wrap((700 + Rd)), Fm));
                        false -> S1
                    end
                end
            end;
        false -> S1
    end.

%% Upgrade a proven-tagged stack slot `[x29 + w]` (`sl[w] == 1`) to `3` (`pfix`) on a proven `(slot & 7) == 0` edge.
% -spec xav_a64_gc_refine_slot_pfix(list(), integer()) -> list().
xav_a64_gc_refine_slot_pfix(St, W) ->
    case ((W =< -16) andalso ((W band 7) =:= 0) andalso (al_map_get_or(al_at(St, 8), W, 2) =:= 1)) of
        true -> al_put(St, 8, al_put(al_at(St, 8), W, 3));
        false -> St
    end.

%% Refine an NZCV stack-slot tag-test (`om[850] == w`) to `pfix` on a matching `bcond` edge (`eq` taken / `ne` fallthrough).
% -spec xav_a64_gc_bcond_slot_pfix(list(), atom(), boolean()) -> list().
xav_a64_gc_bcond_slot_pfix(St, Top, OkP) ->
    case ((Top =:= bcond) andalso al_truthy(OkP) andalso maps:is_key(850, al_at(St, 15))) of
        true -> xav_a64_gc_refine_slot_pfix(St, maps:get(850, al_at(St, 15), nil));
        false -> St
    end.

%% Record GPR tag-test (`om[700+rd] = fm`) and stack-slot tag-test (`om[800+rd] = w` from `om[512+rn]`) after `and-bm rd rn 0 2`.
% -spec xav_a64_gc_andbm_slot_om(list(), xai_int_int_map(), boolean(), integer(), integer(), integer()) -> list().
xav_a64_gc_andbm_slot_om(S1, Om, IsT7, Rd, Rn, Fm) ->
    case (not ((Rd >= 0) andalso (Rd < 31))) of
        true -> S1;
        false ->
            M0 = al_at(S1, 15),
            M1 = case (not (Fm =:= 0)) of
                true -> al_put(M0, al_wrap((700 + Rd)), Fm);
                false -> M0
            end,
            Sw = case (al_truthy(IsT7) andalso
                (Rn >= 0) andalso
                (Rn < 31) andalso
                maps:is_key(al_wrap((512 + Rn)), Om)) of
                true -> maps:get(al_wrap((512 + Rn)), Om, nil);
                false -> 0
            end,
            M2 = case ((Sw =< -16) andalso ((Sw band 7) =:= 0)) of
                true -> al_put(M1, al_wrap((800 + Rd)), Sw);
                false -> M1
            end,
            case (M2 =:= M0) of
                true -> S1;
                false -> al_put(S1, 15, M2)
            end
    end.

%% Update NZCV stack-slot tag-test `om[850]` on a flag-setting instruction: bind `om[800+r]` on `cmp-i r 0`, else clear.
% -spec xav_a64_gc_cmp_slot_om(xai_int_int_map(), atom(), any(), any()) -> xai_int_int_map().
xav_a64_gc_cmp_slot_om(Om, Op, R, Imm) ->
    case ((Op =:= 'cmp-i') andalso
        (Imm =:= 0) andalso
        al_truthy(fixnump(R)) andalso
        (R >= 0) andalso
        (R < 31) andalso
        maps:is_key(al_wrap((800 + R)), Om)) of
        true -> al_put(Om, 850, maps:get(al_wrap((800 + R)), Om, nil));
        false -> case maps:is_key(850, Om) of
            true -> maps:remove(850, Om);
            false -> Om
        end
    end.

%% True when `ins` at `imap[i]` is either an `ro` string load or a verified-AIR-L in-bounds tag-2 string payload read.
% -spec xav_a64_sa_str_pay_ld_p(atom(), list(), list(), integer(), any(), xai_str_int_map()) -> boolean().
xav_a64_sa_str_pay_ld_p(Op, Ins, Imap, I, SpOff, Xlens) ->
    case ((Op =:= 'ldr-rb') orelse (Op =:= 'ldr-rx') orelse (Op =:= 'ldr-rw') orelse (Op =:= 'ldr-rh')) of
        true ->
            case xav_a64_ro_sa_load_ok_p(Ins, SpOff) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (al_len(Xlens) > 0) of
                        true ->
                            case (xav_i4(Ins) =:= 0) of
                                true ->
                                    xav_a64_sa_bc_str_read_p(Imap, I, xav_i2(Ins), xav_i3(Ins), xav_a64_load_width(Op));
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
        false -> nil
    end.

%% True when `(ldr-r{b,h,w,x} d base didx 0)` at `imap[idx]` is a proven in-bounds read of a tag-2 string's UTF-8 payload
%% (`base = rstr + 14` with `didx + w - 1 < [rstr + 6]`, or `base = rstr + 13` with `w == 8` and `didx + 6 < [rstr + 6]`).
% -spec xav_a64_sa_bc_str_read_p(list(), integer(), integer(), integer(), integer()) -> boolean().
xav_a64_sa_bc_str_read_p(Imap, Idx, Base, Didx, W) ->
    case ((Idx < 3) orelse
        (Base < 0) orelse
        (Base >= 28) orelse
        (Didx < 0) orelse
        (Didx >= 30) orelse
        (Base =:= Didx)) of
        true -> nil;
        false ->
            {values, Jb, Rstr, Off} = xav_a64_bcs_find_base(
                Imap,
                al_wrap((Idx - 1)),
                case (al_wrap((Idx - 80)) > 0) of
                    true -> al_wrap((Idx - 80));
                    false -> 0
                end,
                Base,
                W
            ),
            case (Jb < 1) of
                true -> nil;
                false ->
                    Req = case (Off =:= 13) of
                        true -> 6;
                        false -> al_wrap((W - 1))
                    end,
                    Pv = al_at(Imap, al_wrap((Jb - 1))),
                    Ssl = case ((al_car(Pv) =:= 'ldur-x') andalso
                        (xav_i1(Pv) =:= Rstr) andalso
                        (xav_i2(Pv) =:= 29) andalso
                        al_truthy(fixnump(xav_i3(Pv))) andalso
                        (xav_i3(Pv) < 0)) of
                        true -> xav_i3(Pv);
                        false -> 0
                    end,
                    Oreg = xav_a64_bcs_orig_reg(
                        Imap,
                        0,
                        case (40 < Idx) of
                            true -> 40;
                            false -> Idx
                        end,
                        Rstr,
                        Ssl
                    ),
                    Sp0a = case (Ssl < 0) of
                        true -> al_put(#{}, al_wrap((1000 - Ssl)), 1);
                        false -> al_put(#{}, Rstr, 1)
                    end,
                    Sp0 = case (Oreg >= 0) of
                        true -> al_put(Sp0a, Oreg, 1);
                        false -> Sp0a
                    end,
                    Lm = xav_a64_bcs_scan_len(
                        Imap,
                        0,
                        case (100 < Idx) of
                            true -> 100;
                            false -> Idx
                        end,
                        Sp0,
                        #{}
                    ),
                    case (al_len(Lm) =:= 0) of
                        true -> nil;
                        false ->
                            Lim = case (al_wrap((Idx - 16)) > 0) of
                                true -> al_wrap((Idx - 16));
                                false -> 0
                            end,
                            Rfix = xav_a64_bcs_fix_src(
                                Imap,
                                al_wrap((Idx - 1)),
                                case (al_wrap((Idx - 16)) > 0) of
                                    true -> al_wrap((Idx - 16));
                                    false -> 0
                                end,
                                Didx
                            ),
                            xav_a64_bcs_find_chk(Imap, al_wrap((Idx - 1)), Lim, Didx, Rfix, Req, Lm, nil, -1, true)
                    end
            end
    end.

%% True when an `N=0` AArch64 logical bitmask immediate `(immr, imms)` clears all low 3 bits `(w & 7) == 0`.
% -spec xav_a64_gc_bm0_fix_p(integer(), integer()) -> boolean().
xav_a64_gc_bm0_fix_p(Immr, Imms) ->
    case ((Immr < 0) orelse (Immr > 63) orelse (Imms < 0) orelse (Imms > 59)) of
        true -> nil;
        false ->
            Es = case (Imms < 32) of
                true -> 32;
                false -> case (Imms < 48) of
                    true -> 16;
                    false -> case (Imms < 56) of
                        true -> 8;
                        false -> 4
                    end
                end
            end,
            M = al_wrap((Es - 1)),
            R = (Immr band M),
            S = (Imms band M),
            ((R >= 1) andalso (R =< al_wrap((Es - 3))) andalso (S < R))
    end.

%% True when `(add-r rd r1 r2)` computes `v + 8*k` for verified all-fixnum quote vector `v` and bounds-checked byte offset `8*k`.
% -spec xav_a64_gc_fxv_addr_p(xai_int_int_map(), integer(), integer()) -> boolean().
xav_a64_gc_fxv_addr_p(Om, R1, R2) ->
    ((R1 >= 0) andalso
        (R1 < 31) andalso
        (R2 >= 0) andalso
        (R2 < 31) andalso
        (((al_map_get_or(Om, al_wrap((600 + R1)), 0) =:= 1) andalso
                (al_map_get_or(Om, al_wrap((600 + R2)), 0) =:= al_wrap((50 + R1)))) orelse
            ((al_map_get_or(Om, al_wrap((600 + R2)), 0) =:= 1) andalso
                (al_map_get_or(Om, al_wrap((600 + R1)), 0) =:= al_wrap((50 + R2)))))).

%% Update pending verified-fixvec bounds check `om[640]` on a flag-setting instruction (`cmp-r-lsl ridx rlen 3` sets `ridx*32+rv`; others clear).
% -spec xav_a64_gc_fxv_flag_om(list(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_gc_fxv_flag_om(Ins, Om, Pfix) ->
    Om0 = case maps:is_key(640, Om) of
        true -> maps:remove(640, Om);
        false -> Om
    end,
    Op = al_car(Ins),
    case ((Op =:= 'cmp-r-lsl') andalso
        (xav_i3(Ins) =:= 3) andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        al_truthy(fixnump(xav_i2(Ins)))) of
        true ->
            Ri = xav_i1(Ins),
            Rl = xav_i2(Ins),
            Lv = case ((Rl >= 0) andalso (Rl < 31)) of
                true -> al_map_get_or(Om0, al_wrap((600 + Rl)), 0);
                false -> 0
            end,
            case ((Lv >= 10) andalso
                (Lv =< 40) andalso
                (Ri >= 0) andalso
                (Ri < 31) andalso
                (not (Ri =:= al_wrap((Lv - 10)))) andalso
                (not ((Pfix band xav_bit(Ri)) =:= 0))) of
                true -> al_put(Om0, 640, (al_wrap((Ri bsl 5)) bor al_wrap((Lv - 10))));
                false -> Om0
            end;
        false -> Om0
    end.

%% Refine `st` on `bcond cc` (`taken-p`: branch taken vs fallthrough) using pending `om[640]` (`ridx < len(rv)*8` unsigned).
% -spec xav_a64_gc_fxv_bcond(list(), string(), boolean()) -> list().
xav_a64_gc_fxv_bcond(St, Cc, TakenP) ->
    Om = al_at(St, 15),
    case (not maps:is_key(640, Om)) of
        true -> St;
        false ->
            P = maps:get(640, Om, nil),
            Ri = (P bsr 5),
            Rv = (P band 31),
            Om0 = maps:remove(640, Om),
            Ok = case al_truthy(TakenP) of
                true -> ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b"));
                false -> ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae"))
            end,
            al_put(St, 15, case (al_truthy(Ok) andalso (al_map_get_or(Om0, al_wrap((600 + Rv)), 0) =:= 1)) of
    true -> al_put(Om0, al_wrap((600 + Ri)), al_wrap((50 + Rv)));
    false -> Om0
end)
    end.

%% Evaluate AArch64 condition code `cc` against 4-bit NZCV flags (`N=8, Z=4, C=2, V=1`): 1=true, 0=false, -1=unknown.
% -spec xav_a64_nzcv_cc_eval(string(), integer()) -> integer().
xav_a64_nzcv_cc_eval(Cc, Nzcv) ->
    N = (not ((Nzcv band 8) =:= 0)),
    Z = (not ((Nzcv band 4) =:= 0)),
    C = (not ((Nzcv band 2) =:= 0)),
    V = (not ((Nzcv band 1) =:= 0)),
    Nv = (N =:= V),
    case ((Cc =:= "eq") orelse (Cc =:= "e")) of
        true -> case al_truthy(Z) of
            true -> 1;
            false -> 0
        end;
        false -> case (Cc =:= "ne") of
            true -> case al_truthy(Z) of
                true -> 0;
                false -> 1
            end;
            false -> case ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) of
                true -> case al_truthy(C) of
                    true -> 1;
                    false -> 0
                end;
                false -> case ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) of
                    true -> case al_truthy(C) of
                        true -> 0;
                        false -> 1
                    end;
                    false -> case (Cc =:= "mi") of
                        true -> case al_truthy(N) of
                            true -> 1;
                            false -> 0
                        end;
                        false -> case (Cc =:= "pl") of
                            true -> case al_truthy(N) of
                                true -> 0;
                                false -> 1
                            end;
                            false -> case (Cc =:= "vs") of
                                true -> case al_truthy(V) of
                                    true -> 1;
                                    false -> 0
                                end;
                                false -> case (Cc =:= "vc") of
                                    true -> case al_truthy(V) of
                                        true -> 0;
                                        false -> 1
                                    end;
                                    false -> case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                        true -> case (al_truthy(C) andalso (not al_truthy(Z))) of
                                            true -> 1;
                                            false -> 0
                                        end;
                                        false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                            true -> case ((not al_truthy(C)) orelse al_truthy(Z)) of
                                                true -> 1;
                                                false -> 0
                                            end;
                                            false -> case (Cc =:= "ge") of
                                                true -> case al_truthy(Nv) of
                                                    true -> 1;
                                                    false -> 0
                                                end;
                                                false -> case ((Cc =:= "lt") orelse (Cc =:= "l")) of
                                                    true -> case al_truthy(Nv) of
                                                        true -> 0;
                                                        false -> 1
                                                    end;
                                                    false -> case ((Cc =:= "gt") orelse (Cc =:= "g")) of
                                                        true -> case ((not al_truthy(Z)) andalso al_truthy(Nv)) of
                                                            true -> 1;
                                                            false -> 0
                                                        end;
                                                        false -> case (Cc =:= "le") of
                                                            true -> case (al_truthy(Z) orelse (not al_truthy(Nv))) of
                                                                true -> 1;
                                                                false -> 0
                                                            end;
                                                            false -> -1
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

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->
    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);
al_map_fold(_, _, _) -> erlang:error(badarg).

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

