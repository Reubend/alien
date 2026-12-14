% [Alien pure view (erlang) | 186 fns, 0 structs | 0 effectful]
-module(alien_mod).
-export([xav_fp_base_ea/4, xav_fp_mask/1, xav_fp_mask_loop/3, xav_fpm_del_reg/2, xav_fpm_del_mask_loop/3, xav_fpm_del_mask/2, xav_fpm_taint_mask/3, xav_fpm_tc_prov/2, xav_fpm_tc_kind/2, xav_tc_canon/1, xav_tc_canon_fpm/2, xav_fpm_drop_catch_facts/1, xav_tc_prov_add/2, xav_tc_join/2, xav_tc_any_p/3, xav_fpm_tc_taint_mask/3, xav_tc_clean_p/2, xav_tc_load_taint/3, xav_tc_gs_load_prov/2, xav_tc_gs_stack_load_p/2, xav_fpm_add_off/2, xav_step_fpm_core/6, xav_step_fpm/6, xav_fpm_catch_changed/1, xav_fpm_catch_changed_loop/2, xav_fpm_us/1, xav_fpm_us_put/2, xav_fpm_bare_p/1, xav_fpm_nz/1, xav_fpm_nz_put/2, xav_fpm_hp/1, xav_fpm_hp_put/2, xav_hp_join/2, xav_amir_hp_r12_ok_p/3, xav_amir_hp_step/6, xav_amir_hp_step_call/3, xav_amir_hp_prove_edge/6, xav_amir_mark_hp_edges/5, xav_us_add/4, xav_us_sub/4, xav_us_cut/3, xav_us_hit_p/3, xav_us_first_hit/3, xav_us_drop_below/2, xav_us_union/2, xav_fpm_merge/2, xav_fpm_eq_p/2, xav_flag_set/2, xav_flag_clr/2, xav_vk_get/2, xav_vk_set/3, xav_vk_rank/1, xav_vk_join1/2, xav_vk_join/2, xav_inst_rw_masks/1, xav_first_bit_loop/2, xav_a64_first_bit/2, xav_is_gc_slot_p/3, xav_align_down_8/1, xav_taint_gc_loop/3, xav_taint_store_loop/5, xav_taint_store_range/3, xav_uninit_range_loop/4, xav_frame_load_kind/4, xav_hi/1, xav_hi_set/2, xav_vsib_width/1, xav_mem_access_info/1, xav_static_data_tag_p/3, xav_rrip_nonfx_lbl_p/1, xav_rt_nonfx_ret_p/1, xav_update_vkind/13, xav_imm_mov_p/3, xav_imul_imm_kind/1, xav_gpr_write_superset/1, xav_vid_kill_mask/4, xav_vid_sim_loop/5, xav_vid_match_mask_loop/5, xav_eq_identity/0, xav_eq_to_vids/3, xav_eq_canon/4, xav_eq_meet_loop/5, xav_eq_meet/2, xav_impl_kill/3, xav_impl_add/4, xav_impl_get/2, xav_impl_meet/3, xav_impl_idiom_w/4, xav_slot_eq_match_list/2, xav_eqi_sim_loop/8, xav_slot_eq_sim/5, xav_eqi_identity/0, xav_eqi_meet/2, xav_eqi_transfer/4, xav_impl_guard_edge/6, xav_eq_addr_blks/5, xav_eq_has_fx_test_p/3, xav_eq_prop/5, xav_eq_wl/12, xav_eq_seed_roots/2, xav_amir_copy_eq/9, xav_fx_guard_pre_jcc/3, xav_fx_guard_slot/3, xav_fx_flag_slot_edge/5, xav_fx_guard_edge/6, xav_zero_guard_skip_xmm/3, xav_zero_guard_edge/6, xav_nonnil_guard_edge/5, xav_a64_sclo_mark_p/1, xav_a64_xstr_base_len/1, xav_a64_xstr_pay_rem/1, xav_a64_ro_mark_p/1, xav_a64_xstr_step_add/3, xav_a64_ro_load_bounded_p/3, xav_a64_ro_load_ok_p/4, xav_a64_ro_sa_load_ok_p/2, xav_a64_ubnd_alu_val/3, xav_a64_hp_pre_merge/2, xav_a64_hp_pre_step/6, xav_a64_consts_inval_cset/2, xav_a64_build_xstr_lens/3, xav_a64_gc_add_fixvecs/3, xav_a64_sa_step_ro_ubnd/6, xav_a64_sa_refine_ro_ubnd/5, xav_a64_sa_spoff_store/12, xav_a64_sa_prune_order/8, xav_a64_sa_imm_before/4, xav_a64_sa_sum_used8/1, xav_a64_sa_sum_eq_p/2, xav_a64_sa_sum_zero_p/1, xav_a64_sa_fp_bfs/4, xav_a64_sa_wl_enq/4, xav_a64_mv_flags_active_p/5, xav_a64_word_bit_overlap_p/4, xav_a64_load_width/1, xav_a64_load_off/1, xav_a64_code_lbl_mark/0, xav_a64_crec_field_ok_p/3, xav_a64_crec_store_ok_p/3, xav_a64_catch_top_src_ok_p/2, xav_a64_crec_install_src_p/2]).

%% Resolve a memory-access base register to its entry_rsp-relative offset (`i64`), `'raw` (unframed rbp or
%% unknown stack offset), or `nil` when the register is not known to be rbp/rsp-derived (R2-03).
% -spec xav_fp_base_ea(integer(), integer(), boolean(), xai_fp_map()) -> any().
xav_fp_base_ea(Base, Rsp, Framed, Fpm) ->
    case (Base =:= 4) of
        true -> Rsp;
        false -> case (Base =:= 5) of
            true -> case al_truthy(Framed) of
                true -> -8;
                false -> raw
            end;
            false -> case (al_len(Fpm) =:= 0) of
                true -> nil;
                false -> al_map_get_or(Fpm, Base, nil)
            end
        end
    end.

%% 16-bit mask of the GPRs holding a frame address: rsp and rbp (this frame's or, unframed, the caller's) always, plus
%% every register `fpm` tracks as rbp/rsp-derived (keys 0..15; keys 16..31 carry catch-record provenance instead).
% -spec xav_fp_mask(xai_fp_map()) -> integer().
xav_fp_mask(Fpm) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> 48;
        false -> xav_fp_mask_loop(Fpm, 0, 48)
    end.

%% Accumulate into `acc` the bit of every register from `r` up to 15 that `fpm` tracks as frame-derived.
% -spec xav_fp_mask_loop(xai_fp_map(), integer(), integer()) -> integer().
xav_fp_mask_loop(Fpm, R, Acc) ->
    case (R >= 16) of
        true -> Acc;
        false ->
            xav_fp_mask_loop(
                Fpm,
                al_wrap((R + 1)),
                case maps:is_key(R, Fpm) of
                    true -> (Acc bor xav_bitm(R));
                    false -> Acc
                end
            )
    end.

%% Delete a single register `r`'s frame (`r`) and TC (`r+16`) provenance from `fpm` in O(1) without looping.
% -spec xav_fpm_del_reg(xai_fp_map(), integer()) -> xai_fp_map().
xav_fpm_del_reg(Fpm, R) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> Fpm;
        false ->
            F1 = case maps:is_key(R, Fpm) of
                true -> maps:remove(R, Fpm);
                false -> Fpm
            end,
            case maps:is_key(al_wrap((R + 16)), F1) of
                true -> maps:remove(al_wrap((R + 16)), F1);
                false -> F1
            end
    end.

%% Delete every register whose bit is set in `mask` from `fpm`, both its frame provenance (key r) and its
%% catch-record provenance (key r + 16), terminating as soon as `mask` or `fpm` becomes empty.
% -spec xav_fpm_del_mask_loop(xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_fpm_del_mask_loop(Fpm, Mask, R) ->
    case ((Mask =:= 0) orelse (R >= 16) orelse (al_len(Fpm) =:= 0)) of
        true -> Fpm;
        false -> case ((Mask band 1) =:= 0) of
            true -> xav_fpm_del_mask_loop(Fpm, (Mask bsr 1), al_wrap((R + 1)));
            false -> F1 = case maps:is_key(R, Fpm) of
                true -> maps:remove(R, Fpm);
                false -> Fpm
            end,
            F2 = case maps:is_key(al_wrap((R + 16)), F1) of
                true -> maps:remove(al_wrap((R + 16)), F1);
                false -> F1
            end,
            xav_fpm_del_mask_loop(F2, (Mask bsr 1), al_wrap((R + 1)))
        end
    end.

%% Clear every GPR in bitmask `mask` (bits 0..15) from the rbp/rsp-derived pointer map `fpm`. When bit 16 (`65536`) is
%% set (vector scratch helpers that return their `rdi` buffer pointer in `rax`), copy `fpm[7]` onto `fpm[0]`.
% -spec xav_fpm_del_mask(xai_fp_map(), integer()) -> xai_fp_map().
xav_fpm_del_mask(Fpm, Mask) ->
    case ((Mask =:= 0) orelse al_truthy(xav_fpm_bare_p(Fpm))) of
        true -> Fpm;
        false ->
            RetRdiFp = (not ((Mask band 65536) =:= 0)),
            Be = case al_truthy(RetRdiFp) of
                true -> al_map_get_or(Fpm, 7, nil);
                false -> nil
            end,
            F1 = xav_fpm_del_mask_loop(Fpm, (Mask band 65535), 0),
            case (al_truthy(RetRdiFp) andalso (not (Be =:= nil orelse Be =:= []))) of
                true -> al_put(F1, 0, Be);
                false -> F1
            end
    end.

%% Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a frame address of unknown offset ('raw), dropping
%% any catch-record provenance it carried.
% -spec xav_fpm_taint_mask(xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_fpm_taint_mask(Fpm, Mask, R) ->
    case (R >= 16) of
        true -> Fpm;
        false -> case (((Mask band xav_bitm(R)) =:= 0) orelse (R =:= 4) orelse (R =:= 5)) of
            true -> xav_fpm_taint_mask(Fpm, Mask, al_wrap((R + 1)));
            false -> xav_fpm_taint_mask(
                al_put(case maps:is_key(al_wrap((R + 16)), Fpm) of
                    true -> maps:remove(al_wrap((R + 16)), Fpm);
                    false -> Fpm
                end, R, raw),
                Mask,
                al_wrap((R + 1))
            )
        end
    end.

%% Thread-context (TC) provenance of register `r` (key r + 16), tracked like its frame provenance (key r): a pair
%% `(kind . off)` for a pointer `off` bytes past a tracked base, 'raw for a TC-derived pointer of unknown base or
%% offset, or nil. Kinds: 'tcb (the TC base, gs:[0]), 'ctop (the innermost catch record, gs:[208]), 'cslot (the free
%% record slot h.catch.enter fills: gs:[208] + 32 or gs:[0] + 8704) and 'cprev (the previous record, `[ctop+0]`).
% -spec xav_fpm_tc_prov(xai_fp_map(), integer()) -> any().
xav_fpm_tc_prov(Fpm, R) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> nil;
        false -> al_map_get_or(Fpm, al_wrap((R + 16)), nil)
    end.

%% Exact catch-record kind of register `r`: the kind of a TC pointer at offset 0 from its base, else nil ('raw and
%% offset pointers included). Only an exact 'cslot base may receive rbp and rsp (xav-amir-escape-allowed-p), and only an
%% exact 'cslot or 'cprev value may become gs:[208] (xav-amir-implicit-mem-err).
% -spec xav_fpm_tc_kind(xai_fp_map(), integer()) -> any().
xav_fpm_tc_kind(Fpm, R) ->
    case al_truthy(xav_fpm_bare_p(Fpm)) of
        true -> nil;
        false ->
            P = al_map_get_or(Fpm, al_wrap((R + 16)), nil),
            case ((is_list(P) andalso P =/= []) andalso (al_cdr(P) =:= 0)) of
                true -> al_car(P);
                false -> nil
            end
    end.

%% Canonical TC provenance: an offset that left the bounded range (see xav-fpm-add-off) makes the pointer 'raw (the
%% free catch slot is made canonical by xav-tc-canon-fpm, which needs the state's catch-chain facts).
xav_tc_canon(P) ->
    case ((is_list(P) andalso P =/= []) andalso (not is_number(al_cdr(P)))) of
        true -> raw;
        false -> P
    end.

%% TC provenance `p` that `lea`/`add`/`sub` computed in state `fpm`, with the free catch-record slot made canonical:
%% `ctop + 32` is the free 'cslot only on a path where the chain is proven non-empty (key 32 'cnonempty, set on the
%% non-zero edge of a gs:[208] test by xav-amir-cnonempty-blk): with gs:[208] == 0 it would be address 0x20, a NULL-page
%% record that the depth check `cmp slot, tcb + 63392; jae` passes, so otherwise it stays a TC pointer of unknown
%% offset; and `tcb + 8704`, the first catch-record slot, is the free 'cslot only while the chain is proven empty (key 32
%% 'cempty, the zero edge, xav-amir-cempty-blk); otherwise it stays a catch-stack pointer that can neither be written
%% through nor become gs:[208].
% -spec xav_tc_canon_fpm(xai_fp_map(), any()) -> any().
xav_tc_canon_fpm(Fpm, P) ->
    Cf = al_map_get_or(Fpm, 32, nil),
    case (not (is_list(P) andalso P =/= [])) of
        true -> P;
        false -> case ((al_car(P) =:= ctop) andalso (al_cdr(P) =:= 32)) of
            true -> case (Cf =:= cnonempty) of
                true -> al_cons(cslot, 0);
                false -> raw
            end;
            false -> case ((Cf =:= cempty) andalso (al_car(P) =:= tcb) andalso (al_cdr(P) =:= 8704)) of
                true -> al_cons(cslot, 0);
                false -> P
            end
        end
    end.

%% Drop the catch-chain facts of `fpm` where gs:[208] may change (calls, unwinds, gs: stores), since each describes the
%% current chain top or its free slot: the emptiness proof (key 32, 'cempty or 'cnonempty), the fill state of the free
%% record (key 33, xav-amir-cslot-fill-step) and the proof that the free slot lies inside the catch-record stack (key 34
%% 'cbound, xav-amir-cbound-blk). The catch stack of the records this function installed (key 35, xav-amir-cstack-step)
%% is kept: every verified function leaves gs:[208] as it found it.
% -spec xav_fpm_drop_catch_facts(xai_fp_map()) -> xai_fp_map().
xav_fpm_drop_catch_facts(Fpm) ->
    F1 = case maps:is_key(32, Fpm) of
        true -> maps:remove(32, Fpm);
        false -> Fpm
    end,
    F2 = case maps:is_key(33, F1) of
        true -> maps:remove(33, F1);
        false -> F1
    end,
    case maps:is_key(34, F2) of
        true -> maps:remove(34, F2);
        false -> F2
    end.

%% Move TC provenance `p` by the immediate `imm` (`lea`, `add`, `sub`): nil stays nil, and 'raw, an unbounded immediate
%% or an overflowing offset give 'raw, so no arithmetic launders a TC pointer.
xav_tc_prov_add(P, Imm) ->
    case (P =:= nil orelse P =:= []) of
        true -> nil;
        false -> case (is_list(P) andalso P =/= []) of
            true -> xav_tc_canon(al_cons(al_car(P), xav_fpm_add_off(al_cdr(P), Imm)));
            false -> raw
        end
    end.

%% Join two TC provenances (`cmovcc`, CFG merges): equal values survive and any disagreement, a TC pointer on one side
%% only included, widens to 'raw.
xav_tc_join(A, B) ->
    case ((A =:= nil orelse A =:= []) andalso (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A =:= B) of
            true -> A;
            false -> raw
        end
    end.

%% True when some GPR of bitmask `mask`, from `r` up, carries TC provenance (keys 16..31 of `fpm`).
% -spec xav_tc_any_p(xai_fp_map(), integer(), integer()) -> boolean().
xav_tc_any_p(Fpm, Mask, R) ->
    case ((R >= 16) orelse ((Mask bsr (R band 63)) =:= 0) orelse al_truthy(xav_fpm_bare_p(Fpm))) of
        true -> nil;
        false -> case ((not ((Mask band xav_bit(R)) =:= 0)) andalso maps:is_key(al_wrap((R + 16)), Fpm)) of
            true -> true;
            false -> xav_tc_any_p(Fpm, Mask, al_wrap((R + 1)))
        end
    end.

%% Mark every GPR in `mask` from `r` on, rsp and rbp excepted, as a TC pointer of unknown base and offset ('raw).
% -spec xav_fpm_tc_taint_mask(xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_fpm_tc_taint_mask(Fpm, Mask, R) ->
    case (R >= 16) of
        true -> Fpm;
        false -> case (((Mask band xav_bit(R)) =:= 0) orelse (R =:= 4) orelse (R =:= 5)) of
            true -> xav_fpm_tc_taint_mask(Fpm, Mask, al_wrap((R + 1)));
            false -> xav_fpm_tc_taint_mask(al_put(Fpm, al_wrap((R + 16)), raw), Mask, al_wrap((R + 1)))
        end
    end.

%% True when `[off, off+w)` overlaps either catch-record stack: the primary one at `[8704..63392)` that h.catch.enter
%% fills and the overflow records the runtime's closure call barrier places at `[66624..69632)`; both hold prev links
%% (TC pointers) and saved rbp/rsp words.
% local
% -spec xav_tc_catch_stack_overlap_p(integer(), integer()) -> boolean().
xav_tc_catch_stack_overlap_p(Off, W) ->
    End = al_wrap((Off + W)),
    (((Off < 63392) andalso (End > 8704)) orelse ((Off < 69632) andalso (End > 66624))).

%% Allowlist of the thread-context bytes a load may read as plain data: `[off, off+w)` lies inside one word that never
%% holds a stack address, a TC pointer or a pointer to runtime memory holding either (docs/internals.md lists the
%% audit of the whole 128 KiB TC block): nursery-start gs:[16] (a GC heap address), nursery-size gs:[32], extra-argc
%% gs:[200], mv-count gs:[216], the GC-scanned value slots mv-roots gs:[232..264), root-stash gs:[65480] and the reader
%% cache gs:[69744..69800), the sandbox mode and fuel gs:[320..336), extra-args gs:[512..8704), arena-base/depth
%% gs:[65488..65504) and the FFI heap pointer and limit gs:[70016..70032). Every other byte (the TC base, the catch
%% chain and both catch-record stacks, the arena stack with its saved rbp and catch-top words, the xa-try / sandbox
%% unwind record, stack limits, JIT root-range pointers, the FFI frame chain, the ACR words at 122880.. and everything
%% outside the block) fails closed: its load is a frame address and a TC pointer of unknown offset.
% -spec xav_tc_clean_p(integer(), integer()) -> boolean().
xav_tc_clean_p(Off, W) ->
    End = al_wrap((Off + W)),
    (((Off >= 16) andalso (End =< 24)) orelse
        ((Off >= 32) andalso (End =< 40)) orelse
        ((Off >= 40) andalso (End =< 48)) orelse
        ((Off >= 56) andalso (End =< 64)) orelse
        ((Off >= 200) andalso (End =< 208)) orelse
        ((Off >= 216) andalso (End =< 224)) orelse
        ((Off >= 232) andalso (End =< 264)) orelse
        ((Off >= 320) andalso (End =< 336)) orelse
        ((Off >= 512) andalso (End =< 8704)) orelse
        ((Off >= 65480) andalso (End =< 65504)) orelse
        ((Off >= 69744) andalso (End =< 69800)) orelse
        ((Off >= 70016) andalso (End =< 70032))).

%% Taint mask of loading `[disp, disp + w)` through TC provenance `p`: bit 1 when the bytes may hold a TC pointer, bit
%% 2 when they may hold a stack address. Through the TC base both bits are set unless the bytes are plain data
%% (xav-tc-clean-p, the allowlist); through a catch record (ctop/cslot/cprev, 32 bytes) bit 1 marks the prev link and
%% bit 2 the saved rbp/rsp; an unknown base, offset or displacement and bytes outside the record set both; 0 when `p`
%% is nil.
% -spec xav_tc_load_taint(any(), any(), integer()) -> integer().
xav_tc_load_taint(P, Disp, W) ->
    case (P =:= nil orelse P =:= []) of
        true -> 0;
        false -> case ((not (is_list(P) andalso P =/= [])) orelse
            (not is_number(al_cdr(P))) orelse
            (not (is_number(Disp) andalso (Disp >= -1000000000) andalso (Disp =< 1000000000)))) of
            true -> 3;
            false -> E = al_wrap((al_cdr(P) + Disp)),
            End = al_wrap((E + W)),
            case (al_car(P) =:= tcb) of
                true -> case al_truthy(xav_tc_clean_p(E, W)) of
                    true -> 0;
                    false -> 3
                end;
                false -> case ((E < 0) orelse (End > 32)) of
                    true -> 3;
                    false -> (case (E < 8) of
    true -> 1;
    false -> 0
end bor case ((E < 24) andalso (End > 8)) of
    true -> 2;
    false -> 0
end)
                end
            end
        end
    end.

%% True when loading `[base+disp .. +w)` may read a saved `rbp`/`rsp` word or another stack address through a TC-derived
%% base (xav-tc-load-taint bit 2): the loaded word is then a frame address of unknown offset.
% local
% -spec xav_fpm_tc_stack_load_p(xai_fp_map(), integer(), any(), integer()) -> boolean().
xav_fpm_tc_stack_load_p(Fpm, Base, Disp, W) ->
    (not ((xav_tc_load_taint(xav_fpm_tc_prov(Fpm, Base), Disp, W) band 2) =:= 0)).

%% True when loading `[base+disp .. +w)` may read a TC pointer through a TC-derived base (xav-tc-load-taint bit 1).
% local
% -spec xav_fpm_tc_ptr_load_p(xai_fp_map(), integer(), any(), integer()) -> boolean().
xav_fpm_tc_ptr_load_p(Fpm, Base, Disp, W) ->
    (not ((xav_tc_load_taint(xav_fpm_tc_prov(Fpm, Base), Disp, W) band 1) =:= 0)).

%% Apply the load taint of `[base+disp .. +w)` (xav-tc-load-taint) to destination `d` of `f0`: a stack address makes it
%% a frame address of unknown offset, a TC pointer a TC pointer of unknown offset.
% local
% -spec xav_fpm_load_dst(xai_fp_map(), xai_fp_map(), integer(), integer(), any(), integer()) -> xai_fp_map().
xav_fpm_load_dst(F0, Fpm, D, Base, Disp, W) ->
    Tm = xav_tc_load_taint(xav_fpm_tc_prov(Fpm, Base), Disp, W),
    F1 = case ((Tm band 2) =:= 0) of
        true -> F0;
        false -> al_put(F0, D, raw)
    end,
    case ((Tm band 1) =:= 0) of
        true -> F1;
        false -> al_put(F1, al_wrap((D + 16)), raw)
    end.

%% TC provenance of a `gs:[off]` load of `w` bytes: the TC base gs:[0] and the catch chain gs:[208] read exactly, nil for
%% plain data (xav-tc-clean-p), and 'raw for every other read (partial or unaligned reads of gs:[0] / gs:[208] included).
% -spec xav_tc_gs_load_prov(any(), integer()) -> any().
xav_tc_gs_load_prov(Off, W) ->
    case (not (is_number(Off) andalso (Off >= -1000000000) andalso (Off =< 1000000000))) of
        true -> raw;
        false -> case ((Off =:= 0) andalso (W =:= 8)) of
            true -> al_cons(tcb, 0);
            false -> case ((Off =:= 208) andalso (W =:= 8)) of
                true -> al_cons(ctop, 0);
                false -> case al_truthy(xav_tc_clean_p(Off, W)) of
                    true -> nil;
                    false -> raw
                end
            end
        end
    end.

%% True when a `gs:[off]` load of `w` bytes may read a stack address, so its destination becomes a frame address of
%% unknown offset: every read but the exact TC base, the exact catch chain and plain data (xav-tc-clean-p).
% -spec xav_tc_gs_stack_load_p(any(), integer()) -> boolean().
xav_tc_gs_stack_load_p(Off, W) ->
    case (not (is_number(Off) andalso (Off >= -1000000000) andalso (Off =< 1000000000))) of
        true -> true;
        false -> case ((W =:= 8) andalso ((Off =:= 0) orelse (Off =:= 208))) of
            true -> nil;
            false -> (not al_truthy(xav_tc_clean_p(Off, W)))
        end
    end.

%% Add a bounded integer displacement `imm` to a tracked stack-pointer offset `base-ea`, yielding `'raw` on overflow or unknown base.
xav_fpm_add_off(BaseEa, Imm) ->
    case (is_number(BaseEa) andalso
        is_number(Imm) andalso
        (BaseEa >= -1000000000) andalso
        (BaseEa =< 1000000000) andalso
        (Imm >= -1000000000) andalso
        (Imm =< 1000000000)) of
        true -> al_wrap((BaseEa + Imm));
        false -> raw
    end.

%% Advance the frame- and TC-provenance map across one non-call instruction, so no arithmetic launders a frame address
%% or a thread-context pointer. Exact transfers: mov copies both provenances, lea and add/sub of an immediate move both
%% offsets (`ctop + 32`, and `tcb + 8704` on a proven-empty chain, become the free 'cslot: xav-tc-canon-fpm), cmov
%% joins, and lea-sib with a tracked base or index is 'raw. gs:[0] / gs:[208] loads start 'tcb / 'ctop, `[ctop+0]` is
%% 'cprev, and a load that may read a stack address or a TC pointer (xav-tc-load-taint, xav-tc-gs-load-prov) gives a
%% 'raw value of that kind; `lock cmpxchg` (74) keeps a tracked `rax` 'raw since a matching memory word leaves `rax`
%% intact. Any other instruction that reads a tracked GPR as data (xor/sub/or/and/adc/sbb on either operand, imul,
%% shifts, partial moves, conversions, ...) makes every GPR it writes 'raw of the same kind. Zeroing idioms define
%% nothing, and neither do general loads whose base is untracked (docs/internals.md, Test-Coverage Gaps).
% -spec xav_step_fpm_core(list(), integer(), boolean(), xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_step_fpm_core(Ins, Rsp, Framed, Fpm, Rmask, Wmask) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 59 -> Fpm;
        1 -> D = xav_i1(Ins),
        S = xav_i2(Ins),
        case ((D =:= 4) orelse (D =:= 5)) of
            true -> xav_fpm_del_mask(Fpm, Wmask);
            false ->
                Src = xav_fp_base_ea(S, Rsp, Framed, Fpm),
                Tp = xav_fpm_tc_prov(Fpm, S),
                F0 = xav_fpm_del_reg(Fpm, D),
                F1 = case (Src =:= nil orelse Src =:= []) of
                    true -> F0;
                    false -> al_put(F0, D, Src)
                end,
                case (Tp =:= nil orelse Tp =:= []) of
                    true -> F1;
                    false -> al_put(F1, al_wrap((D + 16)), Tp)
                end
        end;
        14 -> D_1 = xav_i1(Ins),
        Base = xav_i2(Ins),
        Disp = xav_i3(Ins),
        case ((D_1 =:= 4) orelse (D_1 =:= 5)) of
            true -> xav_fpm_del_mask(Fpm, Wmask);
            false ->
                Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
                Tp_1 = xav_tc_canon_fpm(Fpm, xav_tc_prov_add(xav_fpm_tc_prov(Fpm, Base), Disp)),
                F0_1 = xav_fpm_del_reg(Fpm, D_1),
                F1_1 = case (Be =:= nil orelse Be =:= []) of
                    true -> F0_1;
                    false -> al_put(F0_1, D_1, xav_fpm_add_off(Be, Disp))
                end,
                case (Tp_1 =:= nil orelse Tp_1 =:= []) of
                    true -> F1_1;
                    false -> al_put(F1_1, al_wrap((D_1 + 16)), Tp_1)
                end
        end;
        AlCase_2 when AlCase_2 =:= 11; AlCase_2 =:= 12 -> D_2 = xav_i1(Ins),
        Imm = xav_i2(Ins),
        Delta = case (Op =:= 11) of
            true -> Imm;
            false -> case (is_number(Imm) andalso (Imm >= -1000000000) andalso (Imm =< 1000000000)) of
                true -> al_wrap((0 - Imm));
                false -> raw
            end
        end,
        case ((D_2 =:= 4) orelse (D_2 =:= 5)) of
            true -> xav_fpm_del_mask(Fpm, Wmask);
            false ->
                Tp_2 = xav_tc_canon_fpm(Fpm, xav_tc_prov_add(xav_fpm_tc_prov(Fpm, D_2), Delta)),
                F0_2 = xav_fpm_del_reg(Fpm, D_2),
                F1_2 = case maps:is_key(D_2, Fpm) of
                    true -> al_put(F0_2, D_2, xav_fpm_add_off(maps:get(D_2, Fpm, nil), Delta));
                    false -> F0_2
                end,
                case (Tp_2 =:= nil orelse Tp_2 =:= []) of
                    true -> F1_2;
                    false -> al_put(F1_2, al_wrap((D_2 + 16)), Tp_2)
                end
        end;
        76 -> D_3 = xav_i2(Ins),
        S_1 = xav_i3(Ins),
        case ((D_3 =:= 4) orelse (D_3 =:= 5)) of
            true -> xav_fpm_del_mask(Fpm, Wmask);
            false ->
                Da = case maps:is_key(D_3, Fpm) of
                    true -> maps:get(D_3, Fpm, nil);
                    false -> nil
                end,
                Sa = xav_fp_base_ea(S_1, Rsp, Framed, Fpm),
                Tp_3 = xav_tc_join(xav_fpm_tc_prov(Fpm, D_3), xav_fpm_tc_prov(Fpm, S_1)),
                F0_3 = xav_fpm_del_reg(Fpm, D_3),
                F1_3 = case ((Da =:= nil orelse Da =:= []) andalso (Sa =:= nil orelse Sa =:= [])) of
                    true -> F0_3;
                    false -> case (Da =:= Sa) of
                        true -> al_put(F0_3, D_3, Da);
                        false -> al_put(F0_3, D_3, raw)
                    end
                end,
                case (Tp_3 =:= nil orelse Tp_3 =:= []) of
                    true -> F1_3;
                    false -> al_put(F1_3, al_wrap((D_3 + 16)), Tp_3)
                end
        end;
        148 -> D_4 = xav_i1(Ins),
        case ((D_4 =:= 4) orelse (D_4 =:= 5)) of
            true -> xav_fpm_del_mask(Fpm, Wmask);
            false ->
                F0_4 = xav_fpm_del_reg(Fpm, D_4),
                F1_4 = case ((not al_null(xav_fp_base_ea(xav_i2(Ins), Rsp, Framed, Fpm))) orelse
                    (not al_null(xav_fp_base_ea(xav_i3(Ins), Rsp, Framed, Fpm)))) of
                    true -> al_put(F0_4, D_4, raw);
                    false -> F0_4
                end,
                case ((not al_null(xav_fpm_tc_prov(Fpm, xav_i2(Ins)))) orelse
                    (not al_null(xav_fpm_tc_prov(Fpm, xav_i3(Ins))))) of
                    true -> al_put(F1_4, al_wrap((D_4 + 16)), raw);
                    false -> F1_4
                end
        end;
        70 -> D_5 = xav_i1(Ins),
        Off = xav_i2(Ins),
        F0_5 = xav_fpm_del_reg(Fpm, xav_i1(Ins)),
        case ((D_5 =:= 4) orelse (D_5 =:= 5)) of
            true -> F0_5;
            false ->
                F1_5 = case al_truthy(xav_tc_gs_stack_load_p(Off, 8)) of
                    true -> al_put(F0_5, D_5, raw);
                    false -> F0_5
                end,
                Tp_4 = xav_tc_gs_load_prov(Off, 8),
                case (Tp_4 =:= nil orelse Tp_4 =:= []) of
                    true -> F1_5;
                    false -> al_put(F1_5, al_wrap((D_5 + 16)), Tp_4)
                end
        end;
        2 -> D_6 = xav_i1(Ins),
        Base_1 = xav_i2(Ins),
        Disp_1 = xav_i3(Ins),
        F0_6 = xav_fpm_del_reg(Fpm, xav_i1(Ins)),
        case ((D_6 =:= 4) orelse (D_6 =:= 5)) of
            true -> F0_6;
            false -> case ((xav_fpm_tc_kind(Fpm, Base_1) =:= ctop) andalso (Disp_1 =:= 0)) of
                true -> al_put(F0_6, al_wrap((D_6 + 16)), al_cons(cprev, 0));
                false -> xav_fpm_load_dst(F0_6, Fpm, D_6, Base_1, Disp_1, 8)
            end
        end;
        AlCase_3 when AlCase_3 =:= 38; AlCase_3 =:= 135; AlCase_3 =:= 143; AlCase_3 =:= 245 -> D_7 = xav_i1(Ins),
        W = case Op of
            38 -> 1;
            AlCase_4 when AlCase_4 =:= 143; AlCase_4 =:= 245 -> 2;
            _ -> 4
        end,
        F0_7 = xav_fpm_del_reg(Fpm, xav_i1(Ins)),
        case ((D_7 =:= 4) orelse (D_7 =:= 5)) of
            true -> F0_7;
            false -> xav_fpm_load_dst(F0_7, Fpm, D_7, xav_i2(Ins), xav_i3(Ins), W)
        end;
        261 -> D_8 = xav_i1(Ins),
        F0_8 = xav_fpm_del_reg(Fpm, xav_i1(Ins)),
        case ((D_8 =:= 4) orelse (D_8 =:= 5) orelse al_null(xav_fpm_tc_prov(Fpm, xav_i2(Ins)))) of
            true -> F0_8;
            false -> al_put(al_put(F0_8, D_8, raw), al_wrap((D_8 + 16)), raw)
        end;
        AlCase_5 when AlCase_5 =:= 40; AlCase_5 =:= 42; AlCase_5 =:= 44; AlCase_5 =:= 187; AlCase_5 =:= 120; AlCase_5 =:= 246; AlCase_5 =:= 247 -> D_9 = xav_i1(Ins),
        F0_9 = xav_fpm_del_reg(Fpm, xav_i1(Ins)),
        case ((D_9 =:= 4) orelse
            (D_9 =:= 5) orelse
            (al_null(xav_fpm_tc_prov(Fpm, xav_i2(Ins))) andalso al_null(xav_fpm_tc_prov(Fpm, xav_i3(Ins))))) of
            true -> F0_9;
            false -> al_put(al_put(F0_9, D_9, raw), al_wrap((D_9 + 16)), raw)
        end;
        AlCase_6 when AlCase_6 =:= 72; AlCase_6 =:= 73 -> D_10 = xav_i3(Ins),
        F0_10 = xav_fpm_del_reg(Fpm, xav_i3(Ins)),
        case ((D_10 =:= 4) orelse (D_10 =:= 5)) of
            true -> F0_10;
            false -> xav_fpm_load_dst(F0_10, Fpm, D_10, xav_i1(Ins), xav_i2(Ins), 8)
        end;
        74 -> F0_11 = xav_fpm_del_reg(Fpm, 0),
        Tm = xav_tc_load_taint(xav_fpm_tc_prov(Fpm, xav_i1(Ins)), xav_i2(Ins), 8),
        F1_6 = case (maps:is_key(0, Fpm) orelse (not ((Tm band 2) =:= 0))) of
            true -> al_put(F0_11, 0, raw);
            false -> F0_11
        end,
        case (maps:is_key(16, Fpm) orelse (not ((Tm band 1) =:= 0))) of
            true -> al_put(F1_6, 16, raw);
            false -> F1_6
        end;
        AlCase_7 when AlCase_7 =:= 4; AlCase_7 =:= 15; AlCase_7 =:= 16; AlCase_7 =:= 80; AlCase_7 =:= 93 -> xav_fpm_del_reg(Fpm, xav_i1(Ins));
        _ -> case (Wmask =:= 0) of
            true -> Fpm;
            false ->
                ZeroP = (((Op =:= 24) orelse (Op =:= 27) orelse (Op =:= 163)) andalso (xav_i1(Ins) =:= xav_i2(Ins))),
                F0_12 = case ((not al_truthy(ZeroP)) andalso (not ((Rmask band xav_fp_mask(Fpm)) =:= 0))) of
                    true -> xav_fpm_taint_mask(Fpm, Wmask, 0);
                    false -> xav_fpm_del_mask(Fpm, Wmask)
                end,
                case ((not al_truthy(ZeroP)) andalso al_truthy(xav_tc_any_p(Fpm, Rmask, 0))) of
                    true -> xav_fpm_tc_taint_mask(F0_12, Wmask, 0);
                    false -> F0_12
                end
        end
    end.

%% Advance `fpm` across `ins` (xav-step-fpm-core), first forgetting what the catch chain held (xav-fpm-catch-changed)
%% at an instruction that may change gs:[208]: a call, a syscall or a gs: store overlapping it.
% -spec xav_step_fpm(list(), integer(), boolean(), xai_fp_map(), integer(), integer()) -> xai_fp_map().
xav_step_fpm(Ins, Rsp, Framed, Fpm, Rmask, Wmask) ->
    Op = al_car(Ins),
    xav_step_fpm_core(
        Ins,
        Rsp,
        Framed,
        case ((Op =:= 9) orelse
            (Op =:= 59) orelse
            (Op =:= 53) orelse
            (((Op =:= 71) orelse (Op =:= 150)) andalso
                al_truthy(begin
                    Off = al_nth(1, Ins),
                    ((not is_number(Off)) orelse ((Off < 216) andalso (Off > 200)))
                end))) of
            true -> xav_fpm_catch_changed(Fpm);
            false -> Fpm
        end,
        Rmask,
        Wmask
    ).

%% State `fpm` after gs:[208] may have changed: the proven-empty catch chain marker (key 32) is dropped and a register
%% still holding a pointer relative to the old chain top ('ctop, 'cslot or 'cprev, any offset) becomes a TC pointer of
%% unknown offset, so no stale record pointer proves the chain empty, fills a record or becomes gs:[208] again.
% -spec xav_fpm_catch_changed(xai_fp_map()) -> xai_fp_map().
xav_fpm_catch_changed(Fpm) ->
    F0 = case maps:is_key(42, Fpm) of
        true -> maps:remove(42, Fpm);
        false -> Fpm
    end,
    case al_truthy(xav_fpm_bare_p(F0)) of
        true -> F0;
        false -> xav_fpm_catch_changed_loop(xav_fpm_drop_catch_facts(F0), 0)
    end.

%% Turn the catch-record provenance ('ctop, 'cslot, 'cprev) of every register from `r` up to 15 into 'raw.
% -spec xav_fpm_catch_changed_loop(xai_fp_map(), integer()) -> xai_fp_map().
xav_fpm_catch_changed_loop(Fpm, R) ->
    case (R >= 16) of
        true -> Fpm;
        false ->
            P = al_map_get_or(Fpm, al_wrap((R + 16)), nil),
            xav_fpm_catch_changed_loop(
                case ((is_list(P) andalso P =/= []) andalso (not (al_car(P) =:= tcb))) of
                    true -> al_put(Fpm, al_wrap((R + 16)), raw);
                    false -> Fpm
                end,
                al_wrap((R + 1))
            )
    end.

%% Allocated but unwritten stack bytes of a function (fpm key 40, xav-amir-us-step): an ascending list of disjoint,
%% non-adjacent entry_rsp-relative byte ranges `(lo . hi)`, nil when empty, so equal sets are `equal` lists.
% -spec xav_fpm_us(xai_fp_map()) -> any().
xav_fpm_us(Fpm) ->
    case (al_len(Fpm) =:= 0) of
        true -> nil;
        false -> al_map_get_or(Fpm, 40, nil)
    end.

%% `fpm` with its uninitialized stack byte set (key 40) replaced by `u`; the key is absent when `u` is empty.
% -spec xav_fpm_us_put(xai_fp_map(), any()) -> xai_fp_map().
xav_fpm_us_put(Fpm, U) ->
    case (not (U =:= nil orelse U =:= [])) of
        true -> al_put(Fpm, 40, U);
        false -> case maps:is_key(40, Fpm) of
            true -> maps:remove(40, Fpm);
            false -> Fpm
        end
    end.

%% True when `fpm` holds at most the unwritten stack byte set (key 40), nursery headroom state (key 41), and must-nonzero
%% GPR bitmask (key 42), which no provenance, label, catch or no-heap-regs rule reads, keeping empty-fpm fast paths exact.
% -spec xav_fpm_bare_p(xai_fp_map()) -> boolean().
xav_fpm_bare_p(Fpm) ->
    N = al_len(Fpm),
    case (N =:= 0) of
        true -> true;
        false -> case (N > 3) of
            true -> nil;
            false -> (N =:= al_wrap((case maps:is_key(40, Fpm) of
    true -> 1;
    false -> 0
end + al_wrap((case maps:is_key(41, Fpm) of
    true -> 1;
    false -> 0
end + case maps:is_key(42, Fpm) of
    true -> 1;
    false -> 0
end)))))
        end
    end.

%% Must-nonzero GPR bitmask (fpm key 42): bit `r` is 1 when GPR `r` is proven nonzero on every path to this point.
% -spec xav_fpm_nz(xai_fp_map()) -> integer().
xav_fpm_nz(Fpm) ->
    case (al_len(Fpm) =:= 0) of
        true -> 0;
        false -> al_map_get_or(Fpm, 42, 0)
    end.

%% `fpm` with its must-nonzero GPR bitmask (key 42) replaced by `nz`; key 42 is omitted when `nz` is 0.
% -spec xav_fpm_nz_put(xai_fp_map(), integer()) -> xai_fp_map().
xav_fpm_nz_put(Fpm, Nz) ->
    case (not (Nz =:= 0)) of
        true -> al_put(Fpm, 42, Nz);
        false -> case maps:is_key(42, Fpm) of
            true -> maps:remove(42, Fpm);
            false -> Fpm
        end
    end.

%% Nursery headroom state (fpm key 41): `(list hp-rem alloc-grant rdi-k hp-cand hp-pre)` or nil when all empty.
% -spec xav_fpm_hp(xai_fp_map()) -> any().
xav_fpm_hp(Fpm) ->
    case (al_len(Fpm) =:= 0) of
        true -> nil;
        false -> al_map_get_or(Fpm, 41, nil)
    end.

%% `fpm` with its nursery headroom state (key 41) replaced by `hp`; key 41 is omitted when empty.
% -spec xav_fpm_hp_put(xai_fp_map(), any()) -> xai_fp_map().
xav_fpm_hp_put(Fpm, Hp) ->
    case ((Hp =:= nil orelse Hp =:= []) orelse
        ((al_nth(0, Hp) =:= 0) andalso
            (al_nth(1, Hp) =:= 0) andalso
            (al_nth(2, Hp) =:= 0) andalso
            (al_nth(3, Hp) =:= 0) andalso
            al_null(al_nth(4, Hp)))) of
        true -> case maps:is_key(41, Fpm) of
            true -> maps:remove(41, Fpm);
            false -> Fpm
        end;
        false -> al_put(Fpm, 41, Hp)
    end.

%% Look up register `r` in ascending `hp-pre` alist `pre`, returning its non-negative byte delta above `r12` or -1.
% local
% -spec xav_hp_pre_get(any(), integer()) -> integer().
xav_hp_pre_get(Pre, R) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> -1;
        false -> case (al_car(al_car(Pre)) =:= R) of
            true -> al_cdr(al_car(Pre));
            false -> case (al_car(al_car(Pre)) > R) of
                true -> -1;
                false -> xav_hp_pre_get(al_cdr(Pre), R)
            end
        end
    end.

%% Insert or replace `(r . d)` in ascending `hp-pre` alist `pre`.
% local
% -spec xav_hp_pre_put(any(), integer(), integer(), any()) -> any().
xav_hp_pre_put(Pre, R, D, Acc) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> xav_us_revapp(Acc, [al_cons(R, D)]);
        false -> case (al_car(al_car(Pre)) =:= R) of
            true -> xav_us_revapp(Acc, al_cons(al_cons(R, D), al_cdr(Pre)));
            false -> case (al_car(al_car(Pre)) > R) of
                true -> xav_us_revapp(Acc, al_cons(al_cons(R, D), Pre));
                false -> xav_hp_pre_put(al_cdr(Pre), R, D, al_cons(al_car(Pre), Acc))
            end
        end
    end.

%% Remove every register in `wmask` from ascending `hp-pre` alist `pre`.
% local
% -spec xav_hp_pre_del_mask(any(), integer(), any()) -> any().
xav_hp_pre_del_mask(Pre, Wmask, Acc) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> xav_us_revapp(Acc, nil);
        false -> case (not ((Wmask band xav_bit(al_car(al_car(Pre)))) =:= 0)) of
            true -> xav_hp_pre_del_mask(al_cdr(Pre), Wmask, Acc);
            false -> xav_hp_pre_del_mask(al_cdr(Pre), Wmask, al_cons(al_car(Pre), Acc))
        end
    end.

%% Intersect two ascending `hp-pre` alists keeping only entries with identical `(reg . delta)`.
% local
xav_hp_pre_inter(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> xav_us_revapp(Acc, nil);
        false -> case (al_car(al_car(A)) < al_car(al_car(B))) of
            true -> xav_hp_pre_inter(al_cdr(A), B, Acc);
            false -> case (al_car(al_car(A)) > al_car(al_car(B))) of
                true -> xav_hp_pre_inter(A, al_cdr(B), Acc);
                false -> case (al_cdr(al_car(A)) =:= al_cdr(al_car(B))) of
                    true -> xav_hp_pre_inter(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc));
                    false -> xav_hp_pre_inter(al_cdr(A), al_cdr(B), Acc)
                end
            end
        end
    end.

%% Monotone CFG join of two nursery headroom states `(hp-rem alloc-grant rdi-k hp-cand hp-pre)`.
xav_hp_join(A, B) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> nil;
        false -> case (A =:= B) of
            true -> A;
            false -> R1 = al_nth(0, A),
            R2 = al_nth(0, B),
            G1 = al_nth(1, A),
            G2 = al_nth(1, B),
            K1 = al_nth(2, A),
            K2 = al_nth(2, B),
            Rem = case (R1 < R2) of
                true -> R1;
                false -> R2
            end,
            G = case (G1 < G2) of
                true -> G1;
                false -> G2
            end,
            Rk = case (K1 =:= K2) of
                true -> K1;
                false -> 0
            end,
            Hc = (al_nth(3, A) band al_nth(3, B)),
            Pre = xav_hp_pre_inter(al_nth(4, A), al_nth(4, B), nil),
            case ((Rem =:= 0) andalso
                (G =:= 0) andalso
                (Rk =:= 0) andalso
                (Hc =:= 0) andalso
                (Pre =:= nil orelse Pre =:= [])) of
                true -> nil;
                false -> [Rem, G, Rk, Hc, Pre]
            end
        end
    end.

%% True when an unsaved write to nursery pointer `r12` is aligned, positive, and backed by proven `r13` headroom
%% (`hp-rem` for `add r12, 8k`, `alloc-grant` for `lea r12, [rax + 8k]` after `rt_alloc`, or `hp-cand` for `mov r12, r`).
% -spec xav_amir_hp_r12_ok_p(list(), xai_fp_map(), integer()) -> boolean().
xav_amir_hp_r12_ok_p(Ins, Fpm, R12b) ->
    Op = al_car(Ins),
    Hp = xav_fpm_hp(Fpm),
    Rem = case (Hp =:= nil orelse Hp =:= []) of
        true -> 0;
        false -> al_nth(0, Hp)
    end,
    Grant = case (Hp =:= nil orelse Hp =:= []) of
        true -> 0;
        false -> al_nth(1, Hp)
    end,
    Hc = case (Hp =:= nil orelse Hp =:= []) of
        true -> 0;
        false -> al_nth(3, Hp)
    end,
    case ((Op =:= 11) andalso (xav_i1(Ins) =:= 12)) of
        true -> Step = xav_i2(Ins),
        case al_truthy(fixnump(Step)) of
            true ->
                ((Step > 0) andalso ((Step band 7) =:= 0) andalso (Step =< Rem));
            false -> nil
        end;
        false -> case ((Op =:= 14) andalso (xav_i1(Ins) =:= 12)) of
            true -> Base = xav_i2(Ins),
            Step_1 = xav_i3(Ins),
            case al_truthy(fixnump(Step_1)) of
                true ->
                    ((Step_1 > 0) andalso
                        ((Step_1 band 7) =:= 0) andalso
                        (((Base =:= 0) andalso (Grant > 0) andalso (Step_1 =< Grant)) orelse
                            ((Base =:= 12) andalso (Step_1 =< Rem))));
                false -> nil
            end;
            false -> case ((Op =:= 1) andalso (xav_i1(Ins) =:= 12)) of
                true -> Src = xav_i2(Ins),
                case al_truthy(fixnump(Src)) of
                    true ->
                        ((Src >= 0) andalso
                            (Src < 16) andalso
                            (not ((R12b band xav_bit(Src)) =:= 0)) andalso
                            (not ((Hc band xav_bit(Src)) =:= 0)));
                    false -> nil
                end;
                false -> nil
            end
        end
    end.

%% Step nursery headroom `fpm[41]` across one non-call x86-64 instruction `ins`, reading old state from `fpm` and writing
%% onto `fpm-out` with zero list/map allocations when headroom state is absent or unchanged.
% -spec xav_amir_hp_step(list(), integer(), integer(), boolean(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_hp_step(Ins, Op, Wmask, R12BorrowedP, Fpm, FpmOut) ->
    case al_truthy(R12BorrowedP) of
        true ->
            case ((FpmOut =:= Fpm) andalso al_null(xav_fpm_hp(Fpm))) of
                true -> FpmOut;
                false -> xav_fpm_hp_put(FpmOut, nil)
            end;
        false ->
            Hp = xav_fpm_hp(Fpm),
            case ((Hp =:= nil orelse Hp =:= []) andalso (not ((Op =:= 4) orelse (Op =:= 14) orelse (Op =:= 1)))) of
                true ->
                    case (FpmOut =:= Fpm) of
                        true -> FpmOut;
                        false -> xav_fpm_hp_put(FpmOut, nil)
                    end;
                false ->
                    Rem = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(0, Hp)
                    end,
                    Grant = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(1, Hp)
                    end,
                    Rk = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(2, Hp)
                    end,
                    Hc = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(3, Hp)
                    end,
                    Pre = case (Hp =:= nil orelse Hp =:= []) of
                        true -> nil;
                        false -> al_nth(4, Hp)
                    end,
                    Rk1 = case ((Op =:= 4) andalso (xav_i1(Ins) =:= 7)) of
                        true -> K = xav_i2(Ins),
                        case (al_truthy(fixnump(K)) andalso (K > 0) andalso ((K band 7) =:= 0)) of
                            true -> K;
                            false -> 0
                        end;
                        false -> case (not ((Wmask band 128) =:= 0)) of
                            true -> 0;
                            false -> Rk
                        end
                    end,
                    case (not ((Wmask band 8192) =:= 0)) of
                        true -> case ((Hp =:= nil orelse Hp =:= []) andalso (Rk1 =:= 0) andalso (FpmOut =:= Fpm)) of
                            true -> FpmOut;
                            false -> xav_fpm_hp_put(FpmOut, [0, 0, Rk1, 0, nil])
                        end;
                        false -> case (not ((Wmask band 4096) =:= 0)) of
                            true -> Rem1 = case ((Op =:= 11) andalso
                                (xav_i1(Ins) =:= 12) andalso
                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                (Rem >= xav_i2(Ins))) of
                                true -> al_wrap((Rem - xav_i2(Ins)));
                                false -> case ((Op =:= 14) andalso
                                    (xav_i1(Ins) =:= 12) andalso
                                    (xav_i2(Ins) =:= 0) andalso
                                    al_truthy(fixnump(xav_i3(Ins))) andalso
                                    (Grant >= xav_i3(Ins))) of
                                    true -> al_wrap((Grant - xav_i3(Ins)));
                                    false -> case ((Op =:= 14) andalso
                                        (xav_i1(Ins) =:= 12) andalso
                                        (xav_i2(Ins) =:= 12) andalso
                                        al_truthy(fixnump(xav_i3(Ins))) andalso
                                        (Rem >= xav_i3(Ins))) of
                                        true -> al_wrap((Rem - xav_i3(Ins)));
                                        false -> 0
                                    end
                                end
                            end,
                            case ((Hp =:= nil orelse Hp =:= []) andalso
                                (Rem1 =:= 0) andalso
                                (Rk1 =:= 0) andalso
                                (FpmOut =:= Fpm)) of
                                true -> FpmOut;
                                false -> xav_fpm_hp_put(FpmOut, [Rem1, 0, Rk1, 0, nil])
                            end;
                            false -> Grant1 = case ((Wmask band 1) =:= 0) of
                                true -> Grant;
                                false -> 0
                            end,
                            Hc1 = (Hc band ((Wmask bxor 65535) band 65535)),
                            Pre0 = case (Pre =:= nil orelse Pre =:= []) of
                                true -> nil;
                                false -> xav_hp_pre_del_mask(Pre, Wmask, nil)
                            end,
                            Pre1 = case ((Op =:= 14) andalso
                                (not (xav_i1(Ins) =:= 12)) andalso
                                al_truthy(fixnump(xav_i3(Ins))) andalso
                                (xav_i3(Ins) > 0) andalso
                                ((xav_i3(Ins) band 7) =:= 0)) of
                                true -> B = xav_i2(Ins),
                                case (B =:= 12) of
                                    true -> xav_hp_pre_put(Pre0, xav_i1(Ins), xav_i3(Ins), nil);
                                    false -> case (xav_hp_pre_get(Pre, B) >= 0) of
                                        true -> xav_hp_pre_put(Pre0, xav_i1(Ins), al_wrap((xav_hp_pre_get(Pre, B) + xav_i3(Ins))), nil);
                                        false -> Pre0
                                    end
                                end;
                                false -> case ((Op =:= 11) andalso
                                    (not (xav_i1(Ins) =:= 12)) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    (xav_i2(Ins) > 0) andalso
                                    ((xav_i2(Ins) band 7) =:= 0) andalso
                                    (xav_hp_pre_get(Pre, xav_i1(Ins)) >= 0)) of
                                    true -> xav_hp_pre_put(Pre0, xav_i1(Ins), al_wrap((xav_hp_pre_get(Pre, xav_i1(Ins)) + xav_i2(Ins))), nil);
                                    false -> case ((Op =:= 1) andalso (not (xav_i1(Ins) =:= 12))) of
                                        true -> S = xav_i2(Ins),
                                        case (S =:= 12) of
                                            true -> xav_hp_pre_put(Pre0, xav_i1(Ins), 0, nil);
                                            false -> case (xav_hp_pre_get(Pre, S) >= 0) of
                                                true -> xav_hp_pre_put(Pre0, xav_i1(Ins), xav_hp_pre_get(Pre, S), nil);
                                                false -> Pre0
                                            end
                                        end;
                                        false -> Pre0
                                    end
                                end
                            end,
                            case ((FpmOut =:= Fpm) andalso
                                (Grant1 =:= Grant) andalso
                                (Rk1 =:= Rk) andalso
                                (Hc1 =:= Hc) andalso
                                (Pre1 =:= Pre)) of
                                true -> FpmOut;
                                false -> case ((Rem =:= 0) andalso
                                    (Grant1 =:= 0) andalso
                                    (Rk1 =:= 0) andalso
                                    (Hc1 =:= 0) andalso
                                    (Pre1 =:= nil orelse Pre1 =:= [])) of
                                    true -> case ((Hp =:= nil orelse Hp =:= []) andalso (FpmOut =:= Fpm)) of
                                        true -> FpmOut;
                                        false -> xav_fpm_hp_put(FpmOut, nil)
                                    end;
                                    false -> xav_fpm_hp_put(FpmOut, [Rem, Grant1, Rk1, Hc1, Pre1])
                                end
                            end
                        end
                    end
            end
    end.

%% Step nursery headroom `fpm[41]` across a call to `tgt`: `rt_alloc` grants `alloc-grant = rdi-k` when `0 < rdi-k <= 32768`
%% (requests > 32768 B route to old-gen via `rt_w2s_large_old_p` and leave `r12` unchanged); any other call clears.
% -spec xav_amir_hp_step_call(any(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_amir_hp_step_call(Tgt, FpmIn, FpmOut) ->
    case (Tgt =:= "rt_alloc") of
        true ->
            Hp = xav_fpm_hp(FpmIn),
            Rk = case (Hp =:= nil orelse Hp =:= []) of
                true -> 0;
                false -> al_nth(2, Hp)
            end,
            xav_fpm_hp_put(
                FpmOut,
                case ((Rk > 0) andalso (Rk =< 32768)) of
                    true -> [0, Rk, 0, 0, nil];
                    false -> nil
                end
            );
        false -> xav_fpm_hp_put(FpmOut, nil)
    end.

%% Target block, checked register, and headroom byte count `(values blk reg delta)` proven `reg <= r13` by a `cmp` + `jcc`
%% ending block `[s, e)` when `hp-pre` maps `reg -> delta > 0`, else `(values -1 -1 0)`.
% -spec xav_amir_hp_prove_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), xai_fp_map()) -> {integer(), integer(), integer()}.
xav_amir_hp_prove_edge(Imap, S, E, L2b, FallBlk, Fpm) ->
    Hp = xav_fpm_hp(Fpm),
    case ((Hp =:= nil orelse Hp =:= []) orelse al_null(al_nth(4, Hp)) orelse (al_wrap((E - S)) < 2)) of
        true -> {values, -1, -1, 0};
        false ->
            Ins1 = al_at(Imap, al_wrap((E - 2))),
            Ins0 = al_at(Imap, al_wrap((E - 1))),
            Op1 = al_car(Ins1),
            Op0 = al_car(Ins0),
            case (not ((Op1 =:= 22) andalso ((Op0 =:= 5) orelse (Op0 =:= 6)))) of
                true -> {values, -1, -1, 0};
                false ->
                    R1 = xav_i1(Ins1),
                    R2 = xav_i2(Ins1),
                    Cc = xav_i1(Ins0),
                    Tgt = xav_i2(Ins0),
                    Tk = xav_lbl_key(Tgt),
                    Tb = case maps:is_key(Tk, L2b) of
                        true -> maps:get(Tk, L2b, nil);
                        false -> -1
                    end,
                    Pre = al_nth(4, Hp),
                    case (R2 =:= 13) of
                        true -> D = xav_hp_pre_get(Pre, R1),
                        case (D =< 0) of
                            true -> {values, -1, -1, 0};
                            false -> case ((Cc =:= "a") andalso
                                (al_truthy(xav_trap_label_p(Tgt)) orelse ((Tb >= 0) andalso (not (Tb =:= FallBlk))))) of
                                true -> {values, FallBlk, R1, D};
                                false -> case ((Cc =:= "be") andalso (Tb >= 0) andalso (not (Tb =:= FallBlk))) of
                                    true -> {values, Tb, R1, D};
                                    false -> {values, -1, -1, 0}
                                end
                            end
                        end;
                        false -> case (R1 =:= 13) of
                            true -> D_1 = xav_hp_pre_get(Pre, R2),
                            case (D_1 =< 0) of
                                true -> {values, -1, -1, 0};
                                false -> case ((Cc =:= "b") andalso
                                    (al_truthy(xav_trap_label_p(Tgt)) orelse ((Tb >= 0) andalso (not (Tb =:= FallBlk))))) of
                                    true -> {values, FallBlk, R2, D_1};
                                    false -> case ((Cc =:= "ae") andalso (Tb >= 0) andalso (not (Tb =:= FallBlk))) of
                                        true -> {values, Tb, R2, D_1};
                                        false -> {values, -1, -1, 0}
                                    end
                                end
                            end;
                            false -> {values, -1, -1, 0}
                        end
                    end
            end
    end.

%% Lift `hp-rem` and set `hp-cand` bit for `reg` inside `fpm[41]` on edges entering `hp-blk`.
% -spec xav_amir_mark_hp_edges(xai_edge_list(), integer(), integer(), integer(), xai_edge_list()) -> xai_edge_list().
xav_amir_mark_hp_edges(Edges, HpBlk, HpReg, HpD, Acc) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Ed = al_car(Edges),
            St = al_cdr(Ed),
            case (not (al_car(Ed) =:= HpBlk)) of
                true -> xav_amir_mark_hp_edges(al_cdr(Edges), HpBlk, HpReg, HpD, al_cons(Ed, Acc));
                false ->
                    Fpm = al_at(St, 10),
                    Hp = xav_fpm_hp(Fpm),
                    Rem = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(0, Hp)
                    end,
                    Grant = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(1, Hp)
                    end,
                    Rk = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(2, Hp)
                    end,
                    Hc = case (Hp =:= nil orelse Hp =:= []) of
                        true -> 0;
                        false -> al_nth(3, Hp)
                    end,
                    Pre = case (Hp =:= nil orelse Hp =:= []) of
                        true -> nil;
                        false -> al_nth(4, Hp)
                    end,
                    Rem1 = case (HpD > Rem) of
                        true -> HpD;
                        false -> Rem
                    end,
                    Hc1 = (Hc bor xav_bit(HpReg)),
                    Nfpm = xav_fpm_hp_put(Fpm, [Rem1, Grant, Rk, Hc1, Pre]),
                    Nst = xav_amir_st_cfi_of(
                        xav_amir_mk_st(
                            al_at(St, 0),
                            al_at(St, 1),
                            al_at(St, 2),
                            al_at(St, 3),
                            al_at(St, 4),
                            al_at(St, 5),
                            al_at(St, 6),
                            al_at(St, 7),
                            al_at(St, 8),
                            al_at(St, 9),
                            Nfpm,
                            al_at(St, 11),
                            al_at(St, 12),
                            al_at(St, 13)
                        ),
                        St
                    ),
                    xav_amir_mark_hp_edges(al_cdr(Edges), HpBlk, HpReg, HpD, al_cons(al_cons(al_car(Ed), Nst), Acc))
            end
    end.

%% The reversed range list `acc` prepended onto `tail`.
% local
xav_us_revapp(Acc, Tail) ->
    case (Acc =:= nil orelse Acc =:= []) of
        true -> Tail;
        false -> xav_us_revapp(al_cdr(Acc), al_cons(al_car(Acc), Tail))
    end.

%% Byte range set `u` with `[a, b)` added, overlapping and adjacent ranges coalesced; `acc` holds the kept ranges
%% below `a`, reversed.
% -spec xav_us_add(any(), integer(), integer(), any()) -> any().
xav_us_add(U, A, B, Acc) ->
    case (A >= B) of
        true -> xav_us_revapp(Acc, U);
        false -> case (U =:= nil orelse U =:= []) of
            true -> xav_us_revapp(Acc, [al_cons(A, B)]);
            false -> case (al_cdr(al_car(U)) < A) of
                true -> xav_us_add(al_cdr(U), A, B, al_cons(al_car(U), Acc));
                false -> case (B < al_car(al_car(U))) of
                    true -> xav_us_revapp(Acc, al_cons(al_cons(A, B), U));
                    false -> xav_us_add(
                        al_cdr(U),
                        case (al_car(al_car(U)) < A) of
                            true -> al_car(al_car(U));
                            false -> A
                        end,
                        case (al_cdr(al_car(U)) > B) of
                            true -> al_cdr(al_car(U));
                            false -> B
                        end,
                        Acc
                    )
                end
            end
        end
    end.

%% Byte range set `u` with `[a, b)` removed; `acc` holds the kept ranges below `a`, reversed.
% -spec xav_us_sub(any(), integer(), integer(), any()) -> any().
xav_us_sub(U, A, B, Acc) ->
    case ((U =:= nil orelse U =:= []) orelse (A >= B)) of
        true -> xav_us_revapp(Acc, U);
        false -> case (al_cdr(al_car(U)) =< A) of
            true -> xav_us_sub(al_cdr(U), A, B, al_cons(al_car(U), Acc));
            false -> case (B =< al_car(al_car(U))) of
                true -> xav_us_revapp(Acc, U);
                false -> Lo = al_car(al_car(U)),
                Hi = al_cdr(al_car(U)),
                Acc1 = case (Lo < A) of
                    true -> al_cons(al_cons(Lo, A), Acc);
                    false -> Acc
                end,
                case (B < Hi) of
                    true -> xav_us_revapp(Acc1, al_cons(al_cons(B, Hi), al_cdr(U)));
                    false -> xav_us_sub(al_cdr(U), A, B, Acc1)
                end
            end
        end
    end.

%% Byte range set `u` without `[a, b)`, `u` itself (no allocation) when the two do not meet.
% -spec xav_us_cut(any(), integer(), integer()) -> any().
xav_us_cut(U, A, B) ->
    case al_truthy(xav_us_hit_p(U, A, B)) of
        true -> xav_us_sub(U, A, B, nil);
        false -> U
    end.

%% True when byte range set `u` meets the non-empty byte range `[a, b)`.
% -spec xav_us_hit_p(any(), integer(), integer()) -> boolean().
xav_us_hit_p(U, A, B) ->
    (xav_us_first_hit(U, A, B) >= 0).

%% Offset from `a` of the first byte of `[a, b)` in byte range set `u`, or -1 when none is.
% -spec xav_us_first_hit(any(), integer(), integer()) -> integer().
xav_us_first_hit(U, A, B) ->
    case ((U =:= nil orelse U =:= []) orelse (A >= B) orelse (B =< al_car(al_car(U)))) of
        true -> -1;
        false -> case (A < al_cdr(al_car(U))) of
            true -> case (al_car(al_car(U)) > A) of
                true -> al_wrap((al_car(al_car(U)) - A));
                false -> 0
            end;
            false -> xav_us_first_hit(al_cdr(U), A, B)
        end
    end.

%% Byte range set `u` without its bytes below `r`: the bytes an rsp increase to `r` frees.
% -spec xav_us_drop_below(any(), integer()) -> any().
xav_us_drop_below(U, R) ->
    case (U =:= nil orelse U =:= []) of
        true -> nil;
        false -> case (al_cdr(al_car(U)) =< R) of
            true -> xav_us_drop_below(al_cdr(U), R);
            false -> case (al_car(al_car(U)) < R) of
                true -> al_cons(al_cons(R, al_cdr(al_car(U))), al_cdr(U));
                false -> U
            end
        end
    end.

%% Union of byte range sets `u` and `v`, the CFG join of fpm key 40: a byte left unwritten on some path stays so.
xav_us_union(U, V) ->
    case (V =:= nil orelse V =:= []) of
        true -> U;
        false -> case ((U =:= nil orelse U =:= []) orelse (U =:= V)) of
            true -> V;
            false -> xav_us_union_loop(U, V)
        end
    end.

%% Loop of xav-us-union adding the ranges of `v` one by one.
% local
xav_us_union_loop(U, V) ->
    case (V =:= nil orelse V =:= []) of
        true -> U;
        false -> xav_us_union_loop(xav_us_add(U, al_car(al_car(V)), al_cdr(al_car(V)), nil), al_cdr(V))
    end.

%% Update left-side keys of `a` against `b` for CFG `fpm` join, returning `a` pointer-identical when unchanged.
% local
% -spec xav_fpm_merge_left(xai_int_list(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_fpm_merge_left(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> A;
        false ->
            K = al_car(Ks),
            Va = maps:get(K, A, nil),
            A1 = case ((K =:= 36) orelse (K =:= 37) orelse (K =:= 39)) of
                true -> M = (Va bor al_map_get_or(B, K, 0)),
                case (M =:= Va) of
                    true -> A;
                    false -> case (M =:= 0) of
                        true -> maps:remove(K, A);
                        false -> al_put(A, K, M)
                    end
                end;
                false -> case (K =:= 40) of
                    true -> M_1 = xav_us_union(Va, al_map_get_or(B, K, nil)),
                    case (M_1 =:= Va) of
                        true -> A;
                        false -> al_put(A, K, M_1)
                    end;
                    false -> case (K =:= 41) of
                        true -> M_2 = xav_hp_join(Va, al_map_get_or(B, K, nil)),
                        case (M_2 =:= nil orelse M_2 =:= []) of
                            true -> maps:remove(K, A);
                            false -> case (M_2 =:= Va) of
                                true -> A;
                                false -> al_put(A, K, M_2)
                            end
                        end;
                        false -> case (K =:= 42) of
                            true -> M_3 = (Va band al_map_get_or(B, 42, 0)),
                            case (M_3 =:= Va) of
                                true -> A;
                                false -> case (M_3 =:= 0) of
                                    true -> maps:remove(42, A);
                                    false -> al_put(A, 42, M_3)
                                end
                            end;
                            false -> case (maps:is_key(K, B) andalso (Va =:= maps:get(K, B, nil))) of
                                true -> A;
                                false -> case (K >= 32) of
                                    true -> maps:remove(K, A);
                                    false -> case (Va =:= raw) of
                                        true -> A;
                                        false -> al_put(A, K, raw)
                                    end
                                end
                            end
                        end
                    end
                end
            end,
            xav_fpm_merge_left(al_cdr(Ks), A1, B)
    end.

%% Add right-only keys of `b` (absent from original `orig-a`) into `acc` for CFG `fpm` join.
% local
% -spec xav_fpm_merge_right(xai_int_list(), xai_fp_map(), xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_fpm_merge_right(Ks, OrigA, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case maps:is_key(K, OrigA) of
                true -> xav_fpm_merge_right(al_cdr(Ks), OrigA, B, Acc);
                false ->
                    Acc1 = case ((K =:= 36) orelse (K =:= 37) orelse (K =:= 39)) of
                        true -> Vb = maps:get(K, B, nil),
                        case (Vb =:= 0) of
                            true -> Acc;
                            false -> al_put(Acc, K, Vb)
                        end;
                        false -> case (K =:= 40) of
                            true -> al_put(Acc, K, maps:get(K, B, nil));
                            false -> case (K >= 32) of
                                true -> Acc;
                                false -> al_put(Acc, K, raw)
                            end
                        end
                    end,
                    xav_fpm_merge_right(al_cdr(Ks), OrigA, B, Acc1)
            end
    end.

%% Merge two `fp-map` instances monotonically across a CFG join, returning `a` pointer-identical when `a` subsumes `b`.
% -spec xav_fpm_merge(xai_fp_map(), xai_fp_map()) -> xai_fp_map().
xav_fpm_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((al_len(A) =:= 0) andalso (al_len(B) =:= 0)) of
            true -> A;
            false -> case (al_len(A) =:= 0) of
                true -> xav_fpm_merge_right(maps:keys(B), A, B, A);
                false -> case (al_len(B) =:= 0) of
                    true -> xav_fpm_merge_left(maps:keys(A), A, B);
                    false -> xav_fpm_merge_right(maps:keys(B), A, B, xav_fpm_merge_left(maps:keys(A), A, B))
                end
            end
        end
    end.

%% Compare two `fp-map` instances entry-by-entry without generic HAMT NaN scans.
% local
% -spec xav_fpm_eq_loop(xai_int_list(), xai_fp_map(), xai_fp_map()) -> boolean().
xav_fpm_eq_loop(Ks, A, B) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false -> case al_truthy(begin
            K = al_car(Ks),
            case maps:is_key(K, B) of
                true ->
                    begin
                        Va = maps:get(K, A, nil),
                        Vb = maps:get(K, B, nil),
                        ((Va =:= Vb) orelse (Va =:= Vb))
                    end;
                false -> nil
            end
        end) of
            true -> xav_fpm_eq_loop(al_cdr(Ks), A, B);
            false -> nil
        end
    end.

%% Fast pointer-first equality for `fp-map` instances.
% -spec xav_fpm_eq_p(xai_fp_map(), xai_fp_map()) -> boolean().
xav_fpm_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (not (al_len(A) =:= al_len(B))) of
            true -> nil;
            false -> case (al_len(A) =:= 0) of
                true -> true;
                false -> xav_fpm_eq_loop(maps:keys(A), A, B)
            end
        end
    end.

%% Set a bit in the abstract state's frame/provenance flags word.
% -spec xav_flag_set(integer(), integer()) -> integer().
xav_flag_set(Flags, Bit) ->
    (Flags bor Bit).

%% Clear bit(s) in the frame/provenance flags word (bits 0..12; bits 16.. carry the running-count HI, kept).
% -spec xav_flag_clr(integer(), integer()) -> integer().
xav_flag_clr(Flags, Bit) ->
    (Flags band (Bit bxor -1)).

%% Extract the 2-bit value-kind tag (uninit/tagged/raw/any) for a GPR from the packed 32-bit word.
% -spec xav_vk_get(integer(), integer()) -> integer().
xav_vk_get(Vk, R) ->
    ((Vk bsr (al_wrap((R bsl 1)) band 63)) band 3).

%% Update a single GPR's 2-bit value-kind tag inside the packed 32-bit value-kind word.
% -spec xav_vk_set(integer(), integer(), integer()) -> integer().
xav_vk_set(Vk, R, V) ->
    Sh = al_wrap((R bsl 1)),
    Clr = ((al_wrap((3 bsl (Sh band 63))) bxor 4294967295) band 4294967295),
    ((Vk band Clr) bor al_wrap(((V band 3) bsl (Sh band 63)))).

%% Lattice total order: tagged(1) < any(3) < uninit(0) < raw(2)
% -spec xav_vk_rank(integer()) -> integer().
xav_vk_rank(V) ->
    case V of
        1 -> 0;
        3 -> 1;
        0 -> 2;
        _ -> 3
    end.

%% Join two single-register value kinds using the conservative safety lattice (tagged < any < uninit < raw).
% -spec xav_vk_join1(integer(), integer()) -> integer().
xav_vk_join1(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case (xav_vk_rank(A) >= xav_vk_rank(B)) of
            true -> A;
            false -> B
        end
    end.

%% Pointwise join of 16 two-bit value kinds. The inverted low bit is the high rank bit;
%% the original high bit is the low rank bit. Select the right lane only when its rank is larger.
% -spec xav_vk_join(integer(), integer()) -> integer().
xav_vk_join(V1, V2) ->
    Diff = (V1 bxor V2),
    HiDiff = (Diff band 1431655765),
    RightHiWins = (V1 band HiDiff),
    RightLoWins = ((V2 bsr 1) band (Diff bsr 1)),
    Right = (RightHiWins bor (RightLoWins band (1431655765 bxor HiDiff))),
    Lanes = (Right bor al_wrap((Right bsl 1))),
    (V1 bxor (Lanes band Diff)).

%% Return (values gpr-reads gpr-writes xmm-reads xmm-writes) bitmasks for instruction
xav_inst_rw_masks(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 20; AlCase_1 =:= 21; AlCase_1 =:= 46; AlCase_1 =:= 47; AlCase_1 =:= 48; AlCase_1 =:= 49; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 75; AlCase_1 =:= 105; AlCase_1 =:= 186 -> {values, 0, 0, 0, 0};
        1 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_2 when AlCase_2 =:= 2; AlCase_2 =:= 14; AlCase_2 =:= 38; AlCase_2 =:= 135; AlCase_2 =:= 261 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_3 when AlCase_3 =:= 3; AlCase_3 =:= 39; AlCase_3 =:= 136 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i3(Ins))), 0, 0, 0};
        142 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        AlCase_4 when AlCase_4 =:= 4; AlCase_4 =:= 15; AlCase_4 =:= 16; AlCase_4 =:= 70 -> {values, 0, xav_bitm(xav_i1(Ins)), 0, 0};
        9 -> {values, 0, 0, 0, 0};
        AlCase_5 when AlCase_5 =:= 10; AlCase_5 =:= 13 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        AlCase_6 when AlCase_6 =:= 11; AlCase_6 =:= 12; AlCase_6 =:= 31; AlCase_6 =:= 32; AlCase_6 =:= 33; AlCase_6 =:= 34; AlCase_6 =:= 35; AlCase_6 =:= 36; AlCase_6 =:= 61; AlCase_6 =:= 62; AlCase_6 =:= 137; AlCase_6 =:= 138; AlCase_6 =:= 207; AlCase_6 =:= 183; AlCase_6 =:= 266 -> B = xav_bitm(xav_i1(Ins)),
        {values, B, B, 0, 0};
        AlCase_7 when AlCase_7 =:= 17; AlCase_7 =:= 71 -> {values, xav_bitm(xav_i2(Ins)), 0, 0, 0};
        18 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        19 -> {values, 0, xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_8 when AlCase_8 =:= 22; AlCase_8 =:= 28; AlCase_8 =:= 263 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i2(Ins))), 0, 0, 0};
        AlCase_9 when AlCase_9 =:= 24; AlCase_9 =:= 27; AlCase_9 =:= 163 -> D = xav_i1(Ins),
        S = xav_i2(Ins),
        case (D =:= S) of
            true -> {values, 0, xav_bitm(D), 0, 0};
            false -> {values, (xav_bitm(D) bor xav_bitm(S)), xav_bitm(D), 0, 0}
        end;
        AlCase_10 when AlCase_10 =:= 23; AlCase_10 =:= 25; AlCase_10 =:= 26; AlCase_10 =:= 29; AlCase_10 =:= 30; AlCase_10 =:= 37 -> D_1 = xav_i1(Ins),
        S_1 = xav_i2(Ins),
        {values, (xav_bitm(D_1) bor xav_bitm(S_1)), xav_bitm(D_1), 0, 0};
        AlCase_11 when AlCase_11 =:= 40; AlCase_11 =:= 42; AlCase_11 =:= 44; AlCase_11 =:= 187; AlCase_11 =:= 120; AlCase_11 =:= 246; AlCase_11 =:= 247 -> {values, (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins))), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_12 when AlCase_12 =:= 41; AlCase_12 =:= 43; AlCase_12 =:= 45; AlCase_12 =:= 188; AlCase_12 =:= 190; AlCase_12 =:= 248 -> {values, (xav_bitm(xav_i1(Ins)) bor (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins)))), 0, 0, 0};
        52 -> {values, 1, 4, 0, 0};
        53 -> {values, 1, 2051, 0, 0};
        AlCase_13 when AlCase_13 =:= 54; AlCase_13 =:= 55 -> {values, 194, 194, 0, 0};
        AlCase_14 when AlCase_14 =:= 243; AlCase_14 =:= 244 -> {values, 131, 130, 0, 0};
        AlCase_15 when AlCase_15 =:= 56; AlCase_15 =:= 69; AlCase_15 =:= 189 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_16 when AlCase_16 =:= 78; AlCase_16 =:= 139 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i2(Ins))), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_17 when AlCase_17 =:= 57; AlCase_17 =:= 58; AlCase_17 =:= 67 -> {values, (xav_bitm(xav_i1(Ins)) bor 2), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_18 when AlCase_18 =:= 59; AlCase_18 =:= 60 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        AlCase_19 when AlCase_19 =:= 63; AlCase_19 =:= 64 -> {values, (1 bor xav_bitm(xav_i1(Ins))), 5, 0, 0};
        AlCase_20 when AlCase_20 =:= 65; AlCase_20 =:= 66; AlCase_20 =:= 238 -> {values, (5 bor xav_bitm(xav_i1(Ins))), 5, 0, 0};
        68 -> {values, 0, 5, 0, 0};
        AlCase_21 when AlCase_21 =:= 72; AlCase_21 =:= 73 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i3(Ins))), xav_bitm(xav_i3(Ins)), 0, 0};
        74 -> {values, (1 bor (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i3(Ins)))), 1, 0, 0};
        76 -> D_2 = xav_i2(Ins),
        S_2 = xav_i3(Ins),
        {values, (xav_bitm(D_2) bor xav_bitm(S_2)), xav_bitm(D_2), 0, 0};
        77 -> {values, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins)), 0, 0};
        AlCase_22 when AlCase_22 =:= 79; AlCase_22 =:= 92; AlCase_22 =:= 259 -> {values, xav_bitm(xav_i2(Ins)), 0, 0, xav_bitm(xav_i1(Ins))};
        AlCase_23 when AlCase_23 =:= 80; AlCase_23 =:= 84; AlCase_23 =:= 93; AlCase_23 =:= 132; AlCase_23 =:= 260; AlCase_23 =:= 271; AlCase_23 =:= 272 -> {values, 0, xav_bitm(xav_i1(Ins)), xav_bitm(xav_i2(Ins)), 0};
        AlCase_24 when AlCase_24 =:= 81; AlCase_24 =:= 95; AlCase_24 =:= 97; AlCase_24 =:= 106; AlCase_24 =:= 111; AlCase_24 =:= 114; AlCase_24 =:= 121; AlCase_24 =:= 126; AlCase_24 =:= 127; AlCase_24 =:= 134 -> {values, xav_bitm(xav_i2(Ins)), 0, 0, xav_bitm(xav_i1(Ins))};
        AlCase_25 when AlCase_25 =:= 196; AlCase_25 =:= 197; AlCase_25 =:= 210 -> {values, (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins))), 0, 0, xav_bitm(xav_i1(Ins))};
        211 -> {values, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i2(Ins))), 0, xav_bitm(xav_i3(Ins)), 0};
        180 -> {values, 0, 0, 0, xav_bitm(xav_i1(Ins))};
        AlCase_26 when AlCase_26 =:= 82; AlCase_26 =:= 83; AlCase_26 =:= 85; AlCase_26 =:= 86; AlCase_26 =:= 87; AlCase_26 =:= 88; AlCase_26 =:= 89; AlCase_26 =:= 99; AlCase_26 =:= 100; AlCase_26 =:= 101; AlCase_26 =:= 102; AlCase_26 =:= 118; AlCase_26 =:= 119; AlCase_26 =:= 153; AlCase_26 =:= 154; AlCase_26 =:= 156; AlCase_26 =:= 157; AlCase_26 =:= 159; AlCase_26 =:= 160; AlCase_26 =:= 179; AlCase_26 =:= 181; AlCase_26 =:= 184; AlCase_26 =:= 185; AlCase_26 =:= 192; AlCase_26 =:= 193; AlCase_26 =:= 194; AlCase_26 =:= 195; AlCase_26 =:= 198; AlCase_26 =:= 199; AlCase_26 =:= 200; AlCase_26 =:= 201; AlCase_26 =:= 202; AlCase_26 =:= 203; AlCase_26 =:= 204; AlCase_26 =:= 205; AlCase_26 =:= 206; AlCase_26 =:= 208; AlCase_26 =:= 239; AlCase_26 =:= 240; AlCase_26 =:= 241; AlCase_26 =:= 242 -> D_3 = xav_i1(Ins),
        S_3 = xav_i2(Ins),
        {values, 0, 0, (xav_bitm(D_3) bor xav_bitm(S_3)), xav_bitm(D_3)};
        AlCase_27 when AlCase_27 =:= 90; AlCase_27 =:= 94; AlCase_27 =:= 116; AlCase_27 =:= 117; AlCase_27 =:= 133; AlCase_27 =:= 152; AlCase_27 =:= 155; AlCase_27 =:= 209; AlCase_27 =:= 262 -> {values, 0, 0, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins))};
        158 -> D_4 = xav_i1(Ins),
        S_4 = xav_i2(Ins),
        {values, 0, 0, (1 bor (xav_bitm(D_4) bor xav_bitm(S_4))), xav_bitm(D_4)};
        91 -> {values, 0, 0, (xav_bitm(xav_i1(Ins)) bor xav_bitm(xav_i2(Ins))), 0};
        AlCase_28 when AlCase_28 =:= 96; AlCase_28 =:= 98; AlCase_28 =:= 107; AlCase_28 =:= 115; AlCase_28 =:= 122; AlCase_28 =:= 128; AlCase_28 =:= 151 -> {values, xav_bitm(xav_i1(Ins)), 0, xav_bitm(xav_i3(Ins)), 0};
        103 -> {values, 3, 15, 0, 0};
        104 -> {values, 2, 5, 0, 0};
        AlCase_29 when AlCase_29 =:= 227; AlCase_29 =:= 228; AlCase_29 =:= 229 -> {values, 4, 1, 0, 0};
        AlCase_30 when AlCase_30 =:= 230; AlCase_30 =:= 231; AlCase_30 =:= 232 -> {values, 5, 0, 0, 0};
        233 -> {values, 2, 5, 0, 0};
        234 -> {values, 7, 0, 0, 0};
        AlCase_31 when AlCase_31 =:= 235; AlCase_31 =:= 236 -> {values, 0, xav_bitm(xav_i1(Ins)), 0, 0};
        237 -> {values, 0, 0, 0, 0};
        AlCase_32 when AlCase_32 =:= 108; AlCase_32 =:= 109; AlCase_32 =:= 123; AlCase_32 =:= 124; AlCase_32 =:= 129; AlCase_32 =:= 130; AlCase_32 =:= 131; AlCase_32 =:= 212; AlCase_32 =:= 213 -> {values, 0, 0, (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins))), xav_bitm(xav_i1(Ins))};
        AlCase_33 when AlCase_33 =:= 110; AlCase_33 =:= 125; AlCase_33 =:= 161; AlCase_33 =:= 162; AlCase_33 =:= 215; AlCase_33 =:= 216 -> {values, 0, 0, (xav_bitm(xav_i1(Ins)) bor (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins)))), xav_bitm(xav_i1(Ins))};
        112 -> {values, 0, 0, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins))};
        113 -> D_5 = xav_i1(Ins),
        S1 = xav_i2(Ins),
        S2 = xav_i3(Ins),
        case (S1 =:= S2) of
            true -> {values, 0, 0, 0, xav_bitm(D_5)};
            false -> {values, 0, 0, (xav_bitm(S1) bor xav_bitm(S2)), xav_bitm(D_5)}
        end;
        AlCase_34 when AlCase_34 =:= 164; AlCase_34 =:= 165; AlCase_34 =:= 166; AlCase_34 =:= 167; AlCase_34 =:= 173; AlCase_34 =:= 214; AlCase_34 =:= 225; AlCase_34 =:= 226; AlCase_34 =:= 253; AlCase_34 =:= 254; AlCase_34 =:= 255; AlCase_34 =:= 256; AlCase_34 =:= 258; AlCase_34 =:= 265 -> {values, 0, 0, xav_bitm(xav_i2(Ins)), xav_bitm(xav_i1(Ins))};
        168 -> D_6 = xav_i1(Ins),
        S_5 = xav_i2(Ins),
        case (D_6 =:= S_5) of
            true -> {values, 0, 0, 0, xav_bitm(D_6)};
            false -> {values, 0, 0, (xav_bitm(D_6) bor xav_bitm(S_5)), xav_bitm(D_6)}
        end;
        220 -> {values, 0, 0, xav_bitm(xav_i1(Ins)), xav_bitm(xav_i1(Ins))};
        AlCase_35 when AlCase_35 =:= 169; AlCase_35 =:= 170; AlCase_35 =:= 217; AlCase_35 =:= 218; AlCase_35 =:= 219; AlCase_35 =:= 221; AlCase_35 =:= 222; AlCase_35 =:= 223; AlCase_35 =:= 224 -> D_7 = xav_i1(Ins),
        S_6 = xav_i2(Ins),
        {values, 0, 0, (xav_bitm(D_7) bor xav_bitm(S_6)), xav_bitm(D_7)};
        171 -> {values, xav_bitm(xav_i2(Ins)), 0, 0, xav_bitm(xav_i1(Ins))};
        AlCase_36 when AlCase_36 =:= 172; AlCase_36 =:= 174; AlCase_36 =:= 249; AlCase_36 =:= 250; AlCase_36 =:= 251; AlCase_36 =:= 252; AlCase_36 =:= 257; AlCase_36 =:= 264; AlCase_36 =:= 268; AlCase_36 =:= 269; AlCase_36 =:= 270 -> {values, 0, 0, (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins))), xav_bitm(xav_i1(Ins))};
        AlCase_37 when AlCase_37 =:= 175; AlCase_37 =:= 176 -> {values, 0, 0, (xav_bitm(xav_i1(Ins)) bor (xav_bitm(xav_i2(Ins)) bor xav_bitm(xav_i3(Ins)))), xav_bitm(xav_i1(Ins))};
        177 -> {values, 0, xav_bitm(xav_i1(Ins)), 0, 0};
        178 -> {values, xav_bitm(xav_i1(Ins)), 0, 0, 0};
        _ -> {values, 0, 0, 0, 0}
    end.

%% Find first set bit index in 16-bit mask (for diagnostic reporting)
% -spec xav_first_bit_loop(integer(), integer()) -> integer().
xav_first_bit_loop(Mask, I) ->
    case (I >= 16) of
        true -> -1;
        false -> case (not ((Mask band al_wrap((1 bsl (I band 63)))) =:= 0)) of
            true -> I;
            false -> xav_first_bit_loop(Mask, al_wrap((I + 1)))
        end
    end.

%% Return the lowest set bit index in `[i, 32)` of 32-bit mask `mask`, or `-1` (for AArch64 32-register/32-slot masks).
% -spec xav_a64_first_bit(integer(), integer()) -> integer().
xav_a64_first_bit(Mask, I) ->
    case (I >= 32) of
        true -> -1;
        false -> case (not ((Mask band al_wrap((1 bsl (I band 63)))) =:= 0)) of
            true -> I;
            false -> xav_a64_first_bit(Mask, al_wrap((I + 1)))
        end
    end.

%% Check whether [rbp + off] is inside the GC-scanned local slot window [-8*(nslots+1), -40]
% -spec xav_is_gc_slot_p(boolean(), integer(), integer()) -> boolean().
xav_is_gc_slot_p(Framed, Nslots, Off) ->
    case al_truthy(Framed) of
        true ->
            ((Nslots > 3) andalso (Off =< -40) andalso (Off >= al_wrap((-8 * al_wrap((Nslots + 1))))));
        false -> nil
    end.

%% Floor-align signed byte offset to 8-byte slot boundary via two's-complement bitmask
% -spec xav_align_down_8(integer()) -> integer().
xav_align_down_8(X) ->
    (X band -8).

%% Taint every 8-byte GC slot in [gc-lo, -40] overlapping half-open byte range [lo, hi), keeping `'clob` and `'adr`.
% -spec xav_taint_gc_loop(integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_taint_gc_loop(Slot, EndSlot, Rslots) ->
    case (Slot > EndSlot) of
        true -> Rslots;
        false ->
            xav_taint_gc_loop(
                al_wrap((Slot + 8)),
                EndSlot,
                begin
                    Tg = xav_rs_get(Rslots, Slot),
                    case ((Tg =:= clob) orelse (Tg =:= adr)) of
                        true -> Rslots;
                        false -> xav_rs_put(Rslots, Slot, true)
                    end
                end
            )
    end.

%% Taint 8-byte stack slots overlapped by a raw/partial/unaligned store over [lo, hi): fully covered slots become raw (t),
%% while a partially covered 'uninit or 'adr slot keeps its tag so unwritten bytes stay unreadable and address bytes keep
%% provenance, and a call-clobbered dead spill ('clob) always stays 'clob.
% -spec xav_taint_store_loop(integer(), integer(), integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_taint_store_loop(Slot, EndSlot, Lo, Hi, Rslots) ->
    case (Slot > EndSlot) of
        true -> Rslots;
        false ->
            xav_taint_store_loop(
                al_wrap((Slot + 8)),
                EndSlot,
                Lo,
                Hi,
                begin
                    Tag = xav_rs_get(Rslots, Slot),
                    case ((Tag =:= clob) orelse
                        (((Slot < Lo) orelse (al_wrap((Slot + 8)) > Hi)) andalso
                            ((Tag =:= uninit) orelse (Tag =:= adr)))) of
                        true -> Rslots;
                        false -> xav_rs_put(Rslots, Slot, true)
                    end
                end
            )
    end.

%% Clip a stack store span [lo, hi) below the frame header (-32) and apply coverage-aware raw tainting at any depth: a
%% raw store far below the GC window still taints its slot, so a later 8-byte reload of it is raw, never "any".
% -spec xav_taint_store_range(integer(), integer(), xai_rslots_map()) -> xai_rslots_map().
xav_taint_store_range(Lo, Hi, Rslots) ->
    Ahi = case (Hi < -32) of
        true -> Hi;
        false -> -32
    end,
    case (Lo >= Ahi) of
        true -> Rslots;
        false -> xav_taint_store_loop(xav_align_down_8(Lo), xav_align_down_8(al_wrap((Ahi - 1))), Lo, Hi, Rslots)
    end.

%% Mark the 8-byte stack slots at rbp offsets from OFF down to END (step 8) 'uninit (unknown contents); `'clob` dead
%% spills and `'adr` address spills always keep their tag across slot reuse, and with KEEP-RAW plain raw slots stay raw.
xav_uninit_range_loop(Off, End, Rslots, KeepRaw) ->
    case (Off < End) of
        true -> Rslots;
        false ->
            xav_uninit_range_loop(
                al_wrap((Off - 8)),
                End,
                begin
                    Tag = xav_rs_get(Rslots, Off),
                    case ((Tag =:= clob) orelse (Tag =:= adr) orelse (al_truthy(KeepRaw) andalso (Tag =:= true))) of
                        true -> Rslots;
                        false -> xav_rs_put(Rslots, Off, uninit)
                    end
                end,
                KeepRaw
            )
    end.

%% Value kind of an 8-byte load from the frame slot at rbp offset ROFF (tracked when 8-aligned and <= TOP): 'nfx is a
%% tagged pointer (1) and a raw tag is raw (2). An 'uninit GC slot of the counted window (GC-P: never written, or not
%% scanned by the last GC) holds garbage, never a root, so it is raw (2); an 'uninit spill slot outside the window keeps
%% "any" (3), as the allocator spills only non-pointer values there (a fixnum may live across a GC call unscanned).
%% Other tracked slots are "any" (3) unless GC-P marks a scanned root (1). Above TOP, the frame header words (GC count
%% word [rbp-8], saved rbp [rbp+0], return address [rbp+8]) are raw machine words (2) and only the caller's stack
%% arguments ([rbp+16] and up) are "any" (3). A misaligned load splices the bytes of two slots: raw (2).
% -spec xav_frame_load_kind(integer(), integer(), xai_rslots_map(), boolean()) -> integer().
xav_frame_load_kind(Roff, Top, Rslots, GcP) ->
    case (not ((Roff band 7) =:= 0)) of
        true -> 2;
        false -> case (Roff > Top) of
            true -> case ((Roff >= -8) andalso (Roff < 16)) of
                true -> 2;
                false -> 3
            end;
            false -> Rtag = xav_rs_get(Rslots, Roff),
            case ((Rtag =:= nfx) orelse (Rtag =:= 'nfx-nil') orelse (Rtag =:= fx)) of
                true -> 1;
                false -> case (Rtag =:= uninit) of
                    true -> case al_truthy(GcP) of
                        true -> 2;
                        false -> 3
                    end;
                    false -> case (not (Rtag =:= nil orelse Rtag =:= [])) of
                        true -> 2;
                        false -> case al_truthy(GcP) of
                            true -> 1;
                            false -> 3
                        end
                    end
                end
            end
        end
    end.

%% Running GC slot counts: bits 16.. of the frame flags word hold HI, the largest count any path into this point may
%% have in [rbp-8], while nslots holds the smallest (xav-state-merge keeps both).
xav_hi(Flags) ->
    (Flags bsr 16).

%% Replace HI in a frame flags word.
xav_hi_set(Flags, H) ->
    ((Flags band 65535) bor al_wrap((H bsl 16))).

%% Access width of a SIB vector move (210 / 211): 32 bytes for the ymm kinds 2 / 3, else 16.
% -spec xav_vsib_width(list()) -> integer().
xav_vsib_width(Ins) ->
    K = al_nth(6, Ins),
    case (al_truthy(fixnump(K)) andalso (K >= 2)) of
        true -> 32;
        false -> 16
    end.

%% Classify memory access via [base+disp] or SIB, returning (values mkind base disp width):
%%   mkind: 0=none, 1=int-load, 2=flt-load, 3=int-store8 (mov-mr), 4=partial/atomic-store,
%%          5=flt/simd-store, 6=sib-load, 7=sib-store
xav_mem_access_info(Ins) ->
    Op = al_car(Ins),
    case Op of
        2 -> {values, 1, xav_i2(Ins), xav_i3(Ins), 8};
        AlCase_1 when AlCase_1 =:= 135; AlCase_1 =:= 261 -> {values, 1, xav_i2(Ins), xav_i3(Ins), 4};
        136 -> {values, 4, xav_i1(Ins), xav_i2(Ins), 4};
        38 -> {values, 1, xav_i2(Ins), xav_i3(Ins), 1};
        81 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 16};
        95 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 8};
        97 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 16};
        106 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 32};
        111 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 8};
        114 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 4};
        121 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 32};
        134 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 16};
        171 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 16};
        126 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 4};
        127 -> {values, 2, xav_i2(Ins), xav_i3(Ins), 32};
        3 -> {values, 3, xav_i1(Ins), xav_i2(Ins), 8};
        142 -> {values, 3, xav_i1(Ins), xav_i2(Ins), 8};
        39 -> {values, 4, xav_i1(Ins), xav_i2(Ins), 1};
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74 -> {values, 4, xav_i1(Ins), xav_i2(Ins), 8};
        96 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 8};
        98 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 16};
        151 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 16};
        107 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 32};
        115 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 4};
        122 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 32};
        128 -> {values, 5, xav_i1(Ins), xav_i2(Ins), 32};
        40 -> {values, 6, xav_i2(Ins), 0, 1};
        246 -> {values, 6, xav_i2(Ins), 0, 2};
        AlCase_3 when AlCase_3 =:= 42; AlCase_3 =:= 247 -> {values, 6, xav_i2(Ins), 0, 4};
        44 -> {values, 6, xav_i2(Ins), 0, 8};
        187 -> {values, 6, xav_i2(Ins), 0, 8};
        196 -> {values, 6, xav_i2(Ins), 0, 8};
        197 -> {values, 6, xav_i2(Ins), 0, 4};
        210 -> {values, 6, xav_i2(Ins), 0, xav_vsib_width(Ins)};
        120 -> {values, 6, xav_i2(Ins), 0, 4};
        41 -> {values, 7, xav_i1(Ins), 0, 1};
        AlCase_4 when AlCase_4 =:= 43; AlCase_4 =:= 248 -> {values, 7, xav_i1(Ins), 0, 4};
        45 -> {values, 7, xav_i1(Ins), 0, 8};
        188 -> {values, 7, xav_i1(Ins), 0, 8};
        190 -> {values, 7, xav_i1(Ins), 0, 8};
        211 -> {values, 7, xav_i1(Ins), 0, xav_vsib_width(Ins)};
        _ -> {values, 0, 0, 0, 0}
    end.

%% Static .rodata object labels that may be tagged immediately after (15 dst lbl) via (11 dst tag), each only by its
%% own tag and classified by its exact namespace (xav-amir-user-ns-p, never a namespace spelled inside a user function
%% name such as `xclo:foo_xstr_1`). Excludes all defined .text code labels (code-lbls), function entries and the
%% runtime code routines named like static closures (rt_clo_name, rt_clo_name_in_table) so raw code pointers cannot be
%% laundered!
% -spec xav_static_data_tag_p(any(), integer(), xai_str_set()) -> boolean().
xav_static_data_tag_p(Lbl, Tag, CodeLbls) ->
    case ((not is_list(Lbl)) orelse
        ((not (CodeLbls =:= nil orelse CodeLbls =:= [])) andalso
            maps:is_key(xav_lbl_key(Lbl), CodeLbls)) orelse
        al_truthy(xav_amir_user_ns_p(Lbl, "xfn_")) orelse
        al_truthy(xav_amir_user_ns_p(Lbl, "xfn:")) orelse
        (Lbl =:= "rt_clo_name") orelse
        (Lbl =:= "rt_clo_name_in_table")) of
        true -> nil;
        false ->
            case Tag of
                2 -> case xav_amir_user_ns_p(Lbl, "xstr_") of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        xav_amir_user_ns_p(Lbl, "xbx_db_")
                end;
                4 -> case xav_amir_user_ns_p(Lbl, "xclo_") of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case xav_amir_user_ns_p(Lbl, "xclo:") of
                            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                            _ ->
                                xav_str_starts_with_p(Lbl, "rt_clo_")
                        end
                end;
                5 -> case xav_amir_user_ns_p(Lbl, "xbx_df64_") of
                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                    _ ->
                        xav_amir_user_ns_p(Lbl, "xbx_dtv_")
                end;
                _ -> nil
            end
    end.

%% Known non-fixnum mov-rrip data labels (symbols, empty string, bigints, quoted constants; not xg_* globals), by exact
%% namespace (xav-amir-user-ns-p), so neither `xfn:foo_xsym_1` nor `alien_foo_xq_1` (code) counts as a value slot.
xav_rrip_nonfx_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (Lbl =:= "rt_val_t") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (Lbl =:= "rt_val_empty_str") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_amir_user_ns_p(Lbl, "xsym_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_amir_user_ns_p(Lbl, "xbig_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xav_amir_user_ns_p(Lbl, "xq_")
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Runtime helpers known to return non-fixnum tagged pointers (never fixnums)
xav_rt_nonfx_ret_p(Tgt) ->
    (is_list(Tgt) andalso
        ((Tgt =:= "rt_b_cons") orelse
            (Tgt =:= "rt_alloc_clo") orelse
            (Tgt =:= "rt_make_clo") orelse
            (Tgt =:= "rt_b_vec") orelse
            (Tgt =:= "rt_b_cat") orelse
            (Tgt =:= "rt_b_str") orelse
            (Tgt =:= "rt_b_list") orelse
            (Tgt =:= "rt_b_map") orelse
            (Tgt =:= "rt_b_f64_box"))).

%% Update reg-vkind, raw-slots, and non-fixnum mask (nfx) for a non-call instruction.
%% raw (2) is STICKY through arithmetic/bitwise/shift/lea/mul ops so raw cannot be laundered to any (3)!
%% Non-fixnum tagged values (nil=7, heap/static pointers) are tracked in nfx so tag-forging ALU ops yield raw (2)!
% -spec xav_update_vkind(list(), any(), integer(), integer(), integer(), boolean(), integer(), integer(), xai_rslots_map(), boolean(), integer(), xai_str_set(), xai_fp_map()) -> any().
xav_update_vkind(Ins, PrevIns, PrevVk, PrevNfx, Rsp, Framed, Nslots, Vk, Rslots, R10Alloc, Nfx, CodeLbls, Fpm) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 56; AlCase_1 =:= 69; AlCase_1 =:= 78; AlCase_1 =:= 189; AlCase_1 =:= 80; AlCase_1 =:= 84; AlCase_1 =:= 93; AlCase_1 =:= 120; AlCase_1 =:= 132; AlCase_1 =:= 135; AlCase_1 =:= 137; AlCase_1 =:= 138; AlCase_1 =:= 207; AlCase_1 =:= 139; AlCase_1 =:= 177; AlCase_1 =:= 183; AlCase_1 =:= 235; AlCase_1 =:= 236; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 260; AlCase_1 =:= 261; AlCase_1 =:= 266; AlCase_1 =:= 271; AlCase_1 =:= 272 -> D = xav_i1(Ins),
        {values, xav_vk_set(Vk, D, 2), Rslots, xav_nfx_clr(Nfx, D)};
        53 -> {values, xav_vk_set(xav_vk_set(xav_vk_set(Vk, 0, 2), 1, 2), 11, 2), Rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(Nfx, 0), 1), 11)};
        AlCase_2 when AlCase_2 =:= 227; AlCase_2 =:= 228; AlCase_2 =:= 229 -> {values, xav_vk_set(Vk, 0, 2), Rslots, xav_nfx_clr(Nfx, 0)};
        AlCase_3 when AlCase_3 =:= 35; AlCase_3 =:= 36 -> Dst = xav_i1(Ins),
        Cnt = xav_i2(Ins),
        IsPow2Mod = ((Op =:= 35) andalso
            (not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
            (al_car(PrevIns) =:= 34) andalso
            (xav_i1(PrevIns) =:= Dst) andalso
            (xav_i2(PrevIns) =:= Cnt) andalso
            (xav_vk_get(PrevVk, Dst) =:= 1) andalso
            (not al_truthy(xav_nfx_p(PrevNfx, Dst)))),
        case (Cnt =:= 0) of
            true -> {values, Vk, Rslots, Nfx};
            false -> case al_truthy(IsPow2Mod) of
                true -> {values, xav_vk_set(Vk, Dst, 1), Rslots, xav_nfx_clr(Nfx, Dst)};
                false -> {values, xav_vk_set(Vk, Dst, 2), Rslots, xav_nfx_clr(Nfx, Dst)}
            end
        end;
        AlCase_4 when AlCase_4 =:= 58; AlCase_4 =:= 67 -> D_1 = xav_i1(Ins),
        {values, xav_vk_set(Vk, D_1, 2), Rslots, xav_nfx_clr(Nfx, D_1)};
        34 -> Dst_1 = xav_i1(Ins),
        Cnt_1 = (xav_i2(Ins) band 63),
        Cur = xav_vk_get(Vk, Dst_1),
        K = case (Cnt_1 =:= 0) of
            true -> Cur;
            false -> case (Cnt_1 >= 3) of
                true -> 1;
                false -> case ((Cur =:= 2) orelse al_truthy(xav_nfx_p(Nfx, Dst_1))) of
                    true -> 2;
                    false -> case (Cur =:= 1) of
                        true -> 1;
                        false -> 3
                    end
                end
            end
        end,
        Nnfx = case (Cnt_1 =:= 0) of
            true -> Nfx;
            false -> xav_nfx_clr(Nfx, Dst_1)
        end,
        {values, xav_vk_set(Vk, Dst_1, K), Rslots, Nnfx};
        52 -> {values, xav_vk_set(Vk, 2, 2), Rslots, xav_nfx_clr(Nfx, 2)};
        AlCase_5 when AlCase_5 =:= 65; AlCase_5 =:= 66; AlCase_5 =:= 68; AlCase_5 =:= 233; AlCase_5 =:= 238 -> {values, xav_vk_set(xav_vk_set(Vk, 0, 2), 2, 2), Rslots, xav_nfx_clr(xav_nfx_clr(Nfx, 0), 2)};
        77 -> Dst_2 = xav_i1(Ins),
        Src = xav_i2(Ins),
        Imm = xav_i3(Ins),
        Sk = xav_vk_get(Vk, Src),
        K_1 = case ((Imm band 7) =:= 0) of
            true -> 1;
            false -> case ((Sk =:= 2) orelse al_truthy(xav_nfx_p(Nfx, Src))) of
                true -> 2;
                false -> case (Sk =:= 1) of
                    true -> 1;
                    false -> 3
                end
            end
        end,
        {values, xav_vk_set(Vk, Dst_2, K_1), Rslots, xav_nfx_clr(Nfx, Dst_2)};
        4 -> Dst_3 = xav_i1(Ins),
        Imm_1 = xav_i2(Ins),
        IsNil = (Imm_1 =:= 7),
        K_2 = case (al_truthy(IsNil) orelse (al_mod(Imm_1, 8) =:= 0)) of
            true -> 1;
            false -> 2
        end,
        {values, xav_vk_set(Vk, Dst_3, K_2), Rslots, xav_nfx_put(Nfx, Dst_3, IsNil)};
        16 -> Dst_4 = xav_i1(Ins),
        Lbl = xav_i2(Ins),
        {values, xav_vk_set(Vk, Dst_4, 1), Rslots, xav_nfx_put(Nfx, Dst_4, xav_rrip_nonfx_lbl_p(Lbl))};
        15 -> Dst_5 = xav_i1(Ins),
        {values, xav_vk_set(Vk, Dst_5, 2), Rslots, xav_nfx_clr(Nfx, Dst_5)};
        14 -> Dst_6 = xav_i1(Ins),
        Base = xav_i2(Ins),
        Disp = xav_i3(Ins),
        Lo = (Disp band 7),
        Bk = xav_vk_get(Vk, Base),
        Bnfx = xav_nfx_p(Nfx, Base),
        IsStaticTag = case (not (PrevIns =:= nil orelse PrevIns =:= [])) of
            true ->
                case (al_car(PrevIns) =:= 15) of
                    true ->
                        case (xav_i1(PrevIns) =:= Base) of
                            true ->
                                xav_static_data_tag_p(xav_i2(PrevIns), Disp, CodeLbls);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        IsPtrTag = case IsStaticTag of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case ((Base =:= 12) andalso is_number(Disp) andalso (Disp >= 1) andalso (Disp =< 6)) of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        case (Base =:= 10) of
                            true ->
                                case is_number(Disp) of
                                    true ->
                                        case (Disp >= 1) of
                                            true ->
                                                case (Disp =< 6) of true -> R10Alloc; false -> nil end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                end
        end,
        K_3 = case al_truthy(IsPtrTag) of
            true -> 1;
            false -> case ((Base =:= 12) andalso (Lo =:= 0)) of
                true -> 2;
                false -> case (Bk =:= 2) of
                    true -> 2;
                    false -> case (not (Lo =:= 0)) of
                        true -> 2;
                        false -> case (al_truthy(Bnfx) andalso (not (Disp =:= 0))) of
                            true -> 2;
                            false -> case (Bk =:= 1) of
                                true -> 1;
                                false -> 3
                            end
                        end
                    end
                end
            end
        end,
        Dnfx = case IsPtrTag of
            AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
            _ ->
                case al_truthy(Bnfx) of true -> ((Disp =:= 0) andalso (not (K_3 =:= 2))); false -> nil end
        end,
        {values, xav_vk_set(Vk, Dst_6, K_3), Rslots, xav_nfx_put(Nfx, Dst_6, Dnfx)};
        1 -> D_2 = xav_i1(Ins),
        S = xav_i2(Ins),
        {values, xav_vk_set(Vk, D_2, xav_vk_get(Vk, S)), Rslots, xav_nfx_put(Nfx, D_2, xav_nfx_p(Nfx, S))};
        2 -> Dst_7 = xav_i1(Ins),
        Base_1 = xav_i2(Ins),
        Off = xav_i3(Ins),
        Be = xav_fp_base_ea(Base_1, Rsp, Framed, Fpm),
        case (Be =:= raw) of
            true -> {values, xav_vk_set(Vk, Dst_7, 2), Rslots, xav_nfx_clr(Nfx, Dst_7)};
            false -> case (al_truthy(Framed) andalso is_number(Be)) of
                true -> Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                {values, xav_vk_set(
    Vk,
    Dst_7,
    xav_frame_load_kind(Roff, -40, Rslots, xav_is_gc_slot_p(Framed, Nslots, Roff))
), Rslots, xav_nfx_put(
    Nfx,
    Dst_7,
    case ((Roff band 7) =:= 0) of
        true ->
            begin
                Rt = xav_rs_get(Rslots, Roff),
                ((Rt =:= nfx) orelse (Rt =:= 'nfx-nil'))
            end;
        false -> nil
    end
)};
                false -> case is_number(Be) of
                    true -> {values, xav_vk_set(Vk, Dst_7, 2), Rslots, xav_nfx_clr(Nfx, Dst_7)};
                    false -> {values, xav_vk_set(Vk, Dst_7, 3), Rslots, xav_nfx_clr(Nfx, Dst_7)}
                end
            end
        end;
        _ -> xav_update_vkind_mem(
            Ins,
            PrevIns,
            PrevVk,
            PrevNfx,
            Rsp,
            Framed,
            Nslots,
            Vk,
            Rslots,
            R10Alloc,
            Nfx,
            CodeLbls,
            Fpm
        )
    end.

%% Continues xav-update-vkind for stores (mov-mr, mov-mi64, partial, lock RMW, float/SIMD) and immediate/register ALU ops.
% local
% -spec xav_update_vkind_mem(list(), any(), integer(), integer(), integer(), boolean(), integer(), integer(), xai_rslots_map(), boolean(), integer(), xai_str_set(), xai_fp_map()) -> any().
xav_update_vkind_mem(Ins, PrevIns, PrevVk, PrevNfx, Rsp, Framed, Nslots, Vk, Rslots, R10Alloc, Nfx, CodeLbls, Fpm) ->
    Op = al_car(Ins),
    case Op of
        3 -> Base = al_nth(1, Ins),
        Off = al_nth(2, Ins),
        Src = al_nth(3, Ins),
        Be = xav_fp_base_ea(Base, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be)) of
            true ->
                Roff = al_wrap((al_wrap((Be + Off)) + 8)),
                case (((Roff band 7) =:= 0) andalso (Roff =< -40)) of
                    true -> Sk = xav_vk_get(Vk, Src),
                    case ((Sk =:= 2) orelse (Sk =:= 0)) of
                        true -> {values, Vk, xav_rs_put(Rslots, Roff, true), Nfx};
                        false -> case al_truthy(xav_nfx_p(Nfx, Src)) of
                            true -> {values, Vk, xav_rs_put(Rslots, Roff, nfx), Nfx};
                            false -> {values, Vk, xav_rs_del(Rslots, Roff), Nfx}
                        end
                    end;
                    false -> {values, Vk, xav_taint_store_range(Roff, al_wrap((Roff + 8)), Rslots), Nfx}
                end;
            false -> {values, Vk, Rslots, Nfx}
        end;
        142 -> Base_1 = al_nth(1, Ins),
        Off_1 = al_nth(2, Ins),
        Imm = al_nth(3, Ins),
        Be_1 = xav_fp_base_ea(Base_1, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be_1)) of
            true ->
                Roff_1 = al_wrap((al_wrap((Be_1 + Off_1)) + 8)),
                case (((Roff_1 band 7) =:= 0) andalso (Roff_1 =< -40)) of
                    true -> {values, Vk, case (Imm =:= 7) of
    true -> xav_rs_put(Rslots, Roff_1, nfx);
    false -> case ((Imm band 7) =:= 0) of
        true -> xav_rs_del(Rslots, Roff_1);
        false -> xav_rs_put(Rslots, Roff_1, true)
    end
end, Nfx};
                    false -> {values, Vk, xav_taint_store_range(Roff_1, al_wrap((Roff_1 + 8)), Rslots), Nfx}
                end;
            false -> {values, Vk, Rslots, Nfx}
        end;
        AlCase_1 when AlCase_1 =:= 39; AlCase_1 =:= 136 -> Base_2 = al_nth(1, Ins),
        Off_2 = al_nth(2, Ins),
        Width = case (Op =:= 136) of
            true -> 4;
            false -> 1
        end,
        Be_2 = xav_fp_base_ea(Base_2, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be_2)) of
            true ->
                Roff_2 = al_wrap((al_wrap((Be_2 + Off_2)) + 8)),
                {values, Vk, xav_taint_store_range(Roff_2, al_wrap((Roff_2 + Width)), Rslots), Nfx};
            false -> {values, Vk, Rslots, Nfx}
        end;
        AlCase_2 when AlCase_2 =:= 72; AlCase_2 =:= 73; AlCase_2 =:= 74 -> Base_3 = al_nth(1, Ins),
        Off_3 = al_nth(2, Ins),
        D = case (Op =:= 74) of
            true -> 0;
            false -> al_nth(3, Ins)
        end,
        Be_3 = xav_fp_base_ea(Base_3, Rsp, Framed, Fpm),
        Fp = case al_truthy(Framed) of true -> is_number(Be_3); false -> nil end,
        Roff_3 = case al_truthy(Fp) of
            true -> al_wrap((al_wrap((Be_3 + Off_3)) + 8));
            false -> 0
        end,
        Lk = case (Be_3 =:= raw) of
            true -> 2;
            false -> case al_truthy(Fp) of
                true -> xav_frame_load_kind(Roff_3, -40, Rslots, xav_is_gc_slot_p(Framed, Nslots, Roff_3));
                false -> case is_number(Be_3) of
                    true -> 2;
                    false -> 3
                end
            end
        end,
        Dk = case (Op =:= 74) of
            true -> xav_vk_join1(Lk, xav_vk_get(Vk, 0));
            false -> Lk
        end,
        Ln = case al_truthy(Fp) of
            true ->
                case ((Roff_3 band 7) =:= 0) of
                    true ->
                        begin
                            Rt = xav_rs_get(Rslots, Roff_3),
                            ((Rt =:= nfx) orelse (Rt =:= 'nfx-nil'))
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        Dnfx = case (Op =:= 74) of
            true -> case Ln of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> xav_nfx_p(Nfx, 0) end;
            false -> Ln
        end,
        Nrslots = case al_truthy(Fp) of
            true -> xav_taint_store_range(Roff_3, al_wrap((Roff_3 + 8)), Rslots);
            false -> Rslots
        end,
        {values, xav_vk_set(Vk, D, Dk), Nrslots, xav_nfx_put(Nfx, D, Dnfx)};
        AlCase_3 when AlCase_3 =:= 96; AlCase_3 =:= 98; AlCase_3 =:= 107; AlCase_3 =:= 115; AlCase_3 =:= 122; AlCase_3 =:= 128; AlCase_3 =:= 151 -> Base_4 = al_nth(1, Ins),
        Off_4 = al_nth(2, Ins),
        Width_1 = case Op of
            115 -> 4;
            96 -> 8;
            AlCase_4 when AlCase_4 =:= 98; AlCase_4 =:= 151 -> 16;
            _ -> 32
        end,
        Be_4 = xav_fp_base_ea(Base_4, Rsp, Framed, Fpm),
        case (al_truthy(Framed) andalso is_number(Be_4)) of
            true ->
                Roff_4 = al_wrap((al_wrap((Be_4 + Off_4)) + 8)),
                {values, Vk, xav_taint_store_range(Roff_4, al_wrap((Roff_4 + Width_1)), Rslots), Nfx};
            false -> {values, Vk, Rslots, Nfx}
        end;
        AlCase_5 when AlCase_5 =:= 11; AlCase_5 =:= 12; AlCase_5 =:= 32; AlCase_5 =:= 33 -> Dst = al_nth(1, Ins),
        Imm_1 = al_nth(2, Ins),
        Cur = xav_vk_get(Vk, Dst),
        Dnfx_1 = xav_nfx_p(Nfx, Dst),
        IsStaticTag = case (Op =:= 11) of
            true ->
                case (not (PrevIns =:= nil orelse PrevIns =:= [])) of
                    true ->
                        case (al_car(PrevIns) =:= 15) of
                            true ->
                                case (al_nth(1, PrevIns) =:= Dst) of
                                    true ->
                                        xav_static_data_tag_p(al_nth(2, PrevIns), Imm_1, CodeLbls);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        IsAllocTag = case (Op =:= 11) of
            true ->
                case (Dst =:= 10) of
                    true ->
                        case al_truthy(R10Alloc) of true -> ((Imm_1 >= 1) andalso (Imm_1 =< 6)); false -> nil end;
                    false -> nil
                end;
            false -> nil
        end,
        K = case (al_truthy(IsStaticTag) orelse al_truthy(IsAllocTag)) of
            true -> 1;
            false -> case (Cur =:= 2) of
                true -> 2;
                false -> case (not ((Imm_1 band 7) =:= 0)) of
                    true -> 2;
                    false -> case (al_truthy(Dnfx_1) andalso (not (Imm_1 =:= 0))) of
                        true -> 2;
                        false -> Cur
                    end
                end
            end
        end,
        Nnfx = case (al_truthy(IsStaticTag) orelse al_truthy(IsAllocTag)) of
            true -> xav_nfx_set(Nfx, Dst);
            false -> case (al_truthy(Dnfx_1) andalso (Imm_1 =:= 0) andalso (not (K =:= 2))) of
                true -> Nfx;
                false -> xav_nfx_clr(Nfx, Dst)
            end
        end,
        {values, xav_vk_set(Vk, Dst, K), Rslots, Nnfx};
        31 -> Dst_1 = al_nth(1, Ins),
        Imm_2 = al_nth(2, Ins),
        K_1 = case ((Imm_2 band 7) =:= 0) of
            true -> 1;
            false -> 2
        end,
        {values, xav_vk_set(Vk, Dst_1, K_1), Rslots, xav_nfx_clr(Nfx, Dst_1)};
        AlCase_6 when AlCase_6 =:= 24; AlCase_6 =:= 27 -> D_1 = al_nth(1, Ins),
        S = al_nth(2, Ins),
        case (D_1 =:= S) of
            true -> {values, xav_vk_set(Vk, D_1, 1), Rslots, xav_nfx_clr(Nfx, D_1)};
            false ->
                Dk_1 = xav_vk_get(Vk, D_1),
                Sk_1 = xav_vk_get(Vk, S),
                {values, xav_vk_set(
    Vk,
    D_1,
    case ((Dk_1 =:= 2) orelse
        (Sk_1 =:= 2) orelse
        al_truthy(xav_nfx_p(Nfx, D_1)) orelse
        al_truthy(xav_nfx_p(Nfx, S))) of
        true -> 2;
        false -> case ((Dk_1 =:= 1) andalso (Sk_1 =:= 1)) of
            true -> 1;
            false -> 3
        end
    end
), Rslots, xav_nfx_clr(Nfx, D_1)}
        end;
        163 -> D_2 = al_nth(1, Ins),
        {values, xav_vk_set(
    Vk,
    D_2,
    case (D_2 =:= al_nth(2, Ins)) of
        true -> 1;
        false -> 2
    end
), Rslots, xav_nfx_clr(Nfx, D_2)};
        AlCase_7 when AlCase_7 =:= 23; AlCase_7 =:= 25; AlCase_7 =:= 26 -> D_3 = al_nth(1, Ins),
        S_1 = al_nth(2, Ins),
        Dk_2 = xav_vk_get(Vk, D_3),
        Sk_2 = xav_vk_get(Vk, S_1),
        {values, xav_vk_set(
    Vk,
    D_3,
    case ((Dk_2 =:= 2) orelse
        (Sk_2 =:= 2) orelse
        al_truthy(xav_nfx_p(Nfx, D_3)) orelse
        al_truthy(xav_nfx_p(Nfx, S_1))) of
        true -> 2;
        false -> case ((Dk_2 =:= 1) andalso (Sk_2 =:= 1)) of
            true -> 1;
            false -> 3
        end
    end
), Rslots, xav_nfx_clr(Nfx, D_3)};
        AlCase_8 when AlCase_8 =:= 29; AlCase_8 =:= 30 -> D_4 = al_nth(1, Ins),
        {values, xav_vk_set(Vk, D_4, 2), Rslots, xav_nfx_clr(Nfx, D_4)};
        _ -> xav_update_vkind_alu(
            Ins,
            PrevIns,
            PrevVk,
            PrevNfx,
            Rsp,
            Framed,
            Nslots,
            Vk,
            Rslots,
            R10Alloc,
            Nfx,
            CodeLbls,
            Fpm
        )
    end.

%% Finishes xav-update-vkind for imul-rr, neg/not, SIB lea, pop, gs: loads, cmov, mul and cpuid/xgetbv; others keep state.
% local
% -spec xav_update_vkind_alu(list(), any(), integer(), integer(), integer(), boolean(), integer(), integer(), xai_rslots_map(), boolean(), integer(), xai_str_set(), xai_fp_map()) -> any().
xav_update_vkind_alu(Ins, PrevIns, PrevVk, PrevNfx, Rsp, Framed, Nslots, Vk, Rslots, R10Alloc, Nfx, CodeLbls, Fpm) ->
    Op = al_car(Ins),
    case Op of
        37 -> D = al_nth(1, Ins),
        S = al_nth(2, Ins),
        Dk = xav_vk_get(Vk, D),
        Sk = xav_vk_get(Vk, S),
        IsFxMul = case (not (PrevIns =:= nil orelse PrevIns =:= [])) of
            true ->
                case (al_car(PrevIns) =:= 36) of
                    true ->
                        case (al_nth(2, PrevIns) =:= 3) of
                            true ->
                                case case (al_nth(1, PrevIns) =:= D) of
                                    true ->
                                        begin
                                            Pk = xav_vk_get(PrevVk, D),
                                            (((Pk =:= 1) orelse (Pk =:= 3)) andalso
                                                (not al_truthy(xav_nfx_p(PrevNfx, D))) andalso
                                                ((Sk =:= 1) orelse (Sk =:= 3)) andalso
                                                (not al_truthy(xav_nfx_p(Nfx, S))))
                                        end;
                                    false -> nil
                                end of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (al_nth(1, PrevIns) =:= S) of
                                            true ->
                                                begin
                                                    Pk_1 = xav_vk_get(PrevVk, S),
                                                    (((Pk_1 =:= 1) orelse (Pk_1 =:= 3)) andalso
                                                        (not al_truthy(xav_nfx_p(PrevNfx, S))) andalso
                                                        ((Dk =:= 1) orelse (Dk =:= 3)) andalso
                                                        (not al_truthy(xav_nfx_p(Nfx, D))))
                                                end;
                                            false -> nil
                                        end
                                end;
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        {values, xav_vk_set(
    Vk,
    D,
    case al_truthy(IsFxMul) of
        true -> 1;
        false -> case al_truthy(xav_imm_mov_p(PrevIns, S, D)) of
            true -> xav_imul_imm_kind(al_nth(2, PrevIns));
            false -> case al_truthy(xav_imm_mov_p(PrevIns, D, S)) of
                true -> xav_imul_imm_kind(al_nth(2, PrevIns));
                false -> case ((Dk =:= 2) orelse
                    (Sk =:= 2) orelse
                    al_truthy(xav_nfx_p(Nfx, D)) orelse
                    al_truthy(xav_nfx_p(Nfx, S))) of
                    true -> 2;
                    false -> case ((Dk =:= 1) andalso (Sk =:= 1)) of
                        true -> 1;
                        false -> 3
                    end
                end
            end
        end
    end
), Rslots, xav_nfx_clr(Nfx, D)};
        AlCase_1 when AlCase_1 =:= 57; AlCase_1 =:= 61 -> D_1 = al_nth(1, Ins),
        Dk_1 = xav_vk_get(Vk, D_1),
        K = case ((Dk_1 =:= 2) orelse al_truthy(xav_nfx_p(Nfx, D_1))) of
            true -> 2;
            false -> case (Dk_1 =:= 1) of
                true -> 1;
                false -> 3
            end
        end,
        {values, xav_vk_set(Vk, D_1, K), Rslots, xav_nfx_clr(Nfx, D_1)};
        62 -> D_2 = al_nth(1, Ins),
        {values, xav_vk_set(Vk, D_2, 2), Rslots, xav_nfx_clr(Nfx, D_2)};
        AlCase_2 when AlCase_2 =:= 44; AlCase_2 =:= 187 -> D_3 = al_nth(1, Ins),
        Be = xav_fp_base_ea(al_nth(2, Ins), Rsp, Framed, Fpm),
        {values, xav_vk_set(
    Vk,
    D_3,
    case (not (Be =:= nil orelse Be =:= [])) of
        true -> 2;
        false -> 3
    end
), Rslots, xav_nfx_clr(Nfx, D_3)};
        19 -> D_4 = al_nth(1, Ins),
        {values, xav_vk_set(
    Vk,
    D_4,
    case ((D_4 =:= 5) orelse (not al_truthy(Framed))) of
        true -> 2;
        false -> 3
    end
), Rslots, xav_nfx_clr(Nfx, D_4)};
        70 -> Dst = al_nth(1, Ins),
        Off = al_nth(2, Ins),
        {values, xav_vk_set(
    Vk,
    Dst,
    case (not al_truthy(xav_tc_value_off_p(Off))) of
        true -> 2;
        false -> case ((Off >= 232) andalso (Off =< 256)) of
            true -> 1;
            false -> 3
        end
    end
), Rslots, xav_nfx_clr(Nfx, Dst)};
        76 -> D_5 = al_nth(2, Ins),
        S_1 = al_nth(3, Ins),
        {values, xav_vk_set(Vk, D_5, xav_vk_join1(xav_vk_get(Vk, D_5), xav_vk_get(Vk, S_1))), Rslots, xav_nfx_put(
    Nfx,
    D_5,
    case xav_nfx_p(Nfx, D_5) of
        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
        _ ->
            xav_nfx_p(Nfx, S_1)
    end
)};
        AlCase_3 when AlCase_3 =:= 54; AlCase_3 =:= 55 -> {values, xav_vk_set(xav_vk_set(xav_vk_set(Vk, 1, 2), 6, 2), 7, 2), Rslots, xav_nfx_clr(xav_nfx_clr(xav_nfx_clr(Nfx, 1), 6), 7)};
        AlCase_4 when AlCase_4 =:= 243; AlCase_4 =:= 244 -> {values, xav_vk_set(xav_vk_set(Vk, 1, 2), 7, 2), Rslots, xav_nfx_clr(xav_nfx_clr(Nfx, 1), 7)};
        AlCase_5 when AlCase_5 =:= 63; AlCase_5 =:= 64 -> R = al_nth(1, Ins),
        K_1 = case ((xav_vk_get(Vk, 0) =:= 2) orelse
            (xav_vk_get(Vk, R) =:= 2) orelse
            al_truthy(xav_nfx_p(Nfx, 0)) orelse
            al_truthy(xav_nfx_p(Nfx, R))) of
            true -> 2;
            false -> 3
        end,
        {values, xav_vk_set(xav_vk_set(Vk, 0, K_1), 2, 2), Rslots, xav_nfx_clr(xav_nfx_clr(Nfx, 0), 2)};
        104 -> {values, xav_vk_set(xav_vk_set(Vk, 0, 2), 2, 2), Rslots, xav_nfx_clr(xav_nfx_clr(Nfx, 0), 2)};
        103 -> {values, xav_vk_set(xav_vk_set(xav_vk_set(xav_vk_set(Vk, 0, 2), 1, 2), 2, 2), 3, 2), Rslots, (Nfx band (15 bxor -1))};
        _ -> {values, Vk, Rslots, Nfx}
    end.

%% True when the previous instruction loaded the integer constant multiplier into register r (`mov r, imm`) and the
%% other imul operand is a different register, so `imul` multiplies by a known immediate like imul-rri (77).
% -spec xav_imm_mov_p(any(), integer(), integer()) -> boolean().
xav_imm_mov_p(PrevIns, R, Other) ->
    ((not (PrevIns =:= nil orelse PrevIns =:= [])) andalso
        (al_car(PrevIns) =:= 4) andalso
        (al_nth(1, PrevIns) =:= R) andalso
        (not (R =:= Other)) andalso
        is_number(al_nth(2, PrevIns))).

%% Value kind of an integer-constant product (`mov r, imm; imul`): imm % 8 == 0 always produces low 3 bits == 0
%% (valid tagged fixnum; `mod` handles 64-bit BigInts without crashing). An odd immediate can forge tags on any
%% non-fixnum operand (including tagged heap pointers and 'any' values), so it stays raw (2) unless AIR MIR's
%% `aux.fx` already proved the other operand is a fixnum.
% -spec xav_imul_imm_kind(any()) -> integer().
xav_imul_imm_kind(Imm) ->
    case (al_mod(Imm, 8) =:= 0) of
        true -> 1;
        false -> 2
    end.

%% Return a conservative 16-bit superset of all GPRs written by `ins`, failing closed (65535) on calls or unknown ops.
% -spec xav_gpr_write_superset(list()) -> integer().
xav_gpr_write_superset(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 9; AlCase_1 =:= 59 -> 65535;
        AlCase_2 when AlCase_2 =:= 18; AlCase_2 =:= 20 -> 16;
        19 -> (xav_bitm(xav_i1(Ins)) bor 16);
        AlCase_3 when AlCase_3 =:= 0; AlCase_3 =:= 3; AlCase_3 =:= 5; AlCase_3 =:= 6; AlCase_3 =:= 7; AlCase_3 =:= 8; AlCase_3 =:= 10; AlCase_3 =:= 13; AlCase_3 =:= 17; AlCase_3 =:= 21; AlCase_3 =:= 22; AlCase_3 =:= 28; AlCase_3 =:= 39; AlCase_3 =:= 41; AlCase_3 =:= 43; AlCase_3 =:= 45; AlCase_3 =:= 188; AlCase_3 =:= 190; AlCase_3 =:= 248; AlCase_3 =:= 46; AlCase_3 =:= 47; AlCase_3 =:= 48; AlCase_3 =:= 49; AlCase_3 =:= 50; AlCase_3 =:= 51; AlCase_3 =:= 191; AlCase_3 =:= 267; AlCase_3 =:= 60; AlCase_3 =:= 71; AlCase_3 =:= 75; AlCase_3 =:= 79; AlCase_3 =:= 81; AlCase_3 =:= 82; AlCase_3 =:= 83; AlCase_3 =:= 85; AlCase_3 =:= 86; AlCase_3 =:= 87; AlCase_3 =:= 88; AlCase_3 =:= 89; AlCase_3 =:= 90; AlCase_3 =:= 91; AlCase_3 =:= 92; AlCase_3 =:= 94; AlCase_3 =:= 95; AlCase_3 =:= 96; AlCase_3 =:= 97; AlCase_3 =:= 98; AlCase_3 =:= 99; AlCase_3 =:= 100; AlCase_3 =:= 101; AlCase_3 =:= 102; AlCase_3 =:= 105; AlCase_3 =:= 106; AlCase_3 =:= 107; AlCase_3 =:= 108; AlCase_3 =:= 109; AlCase_3 =:= 110; AlCase_3 =:= 111; AlCase_3 =:= 112; AlCase_3 =:= 113; AlCase_3 =:= 114; AlCase_3 =:= 115; AlCase_3 =:= 116; AlCase_3 =:= 117; AlCase_3 =:= 118; AlCase_3 =:= 119; AlCase_3 =:= 121; AlCase_3 =:= 122; AlCase_3 =:= 123; AlCase_3 =:= 124; AlCase_3 =:= 125; AlCase_3 =:= 126; AlCase_3 =:= 127; AlCase_3 =:= 128; AlCase_3 =:= 129; AlCase_3 =:= 130; AlCase_3 =:= 131; AlCase_3 =:= 133; AlCase_3 =:= 134; AlCase_3 =:= 136; AlCase_3 =:= 142; AlCase_3 =:= 144; AlCase_3 =:= 150; AlCase_3 =:= 151; AlCase_3 =:= 152; AlCase_3 =:= 153; AlCase_3 =:= 154; AlCase_3 =:= 155; AlCase_3 =:= 156; AlCase_3 =:= 157; AlCase_3 =:= 158; AlCase_3 =:= 159; AlCase_3 =:= 160; AlCase_3 =:= 161; AlCase_3 =:= 162; AlCase_3 =:= 164; AlCase_3 =:= 165; AlCase_3 =:= 166; AlCase_3 =:= 167; AlCase_3 =:= 168; AlCase_3 =:= 169; AlCase_3 =:= 170; AlCase_3 =:= 171; AlCase_3 =:= 172; AlCase_3 =:= 173; AlCase_3 =:= 174; AlCase_3 =:= 175; AlCase_3 =:= 176; AlCase_3 =:= 178; AlCase_3 =:= 179; AlCase_3 =:= 180; AlCase_3 =:= 181; AlCase_3 =:= 184; AlCase_3 =:= 185; AlCase_3 =:= 186; AlCase_3 =:= 192; AlCase_3 =:= 193; AlCase_3 =:= 194; AlCase_3 =:= 195; AlCase_3 =:= 196; AlCase_3 =:= 197; AlCase_3 =:= 198; AlCase_3 =:= 199; AlCase_3 =:= 200; AlCase_3 =:= 201; AlCase_3 =:= 202; AlCase_3 =:= 203; AlCase_3 =:= 204; AlCase_3 =:= 205; AlCase_3 =:= 206; AlCase_3 =:= 208; AlCase_3 =:= 209; AlCase_3 =:= 210; AlCase_3 =:= 211; AlCase_3 =:= 212; AlCase_3 =:= 213; AlCase_3 =:= 214; AlCase_3 =:= 215; AlCase_3 =:= 216; AlCase_3 =:= 217; AlCase_3 =:= 218; AlCase_3 =:= 219; AlCase_3 =:= 220; AlCase_3 =:= 221; AlCase_3 =:= 222; AlCase_3 =:= 223; AlCase_3 =:= 224; AlCase_3 =:= 225; AlCase_3 =:= 226; AlCase_3 =:= 230; AlCase_3 =:= 231; AlCase_3 =:= 232; AlCase_3 =:= 234; AlCase_3 =:= 237; AlCase_3 =:= 239; AlCase_3 =:= 240; AlCase_3 =:= 241; AlCase_3 =:= 242; AlCase_3 =:= 249; AlCase_3 =:= 250; AlCase_3 =:= 251; AlCase_3 =:= 252; AlCase_3 =:= 253; AlCase_3 =:= 254; AlCase_3 =:= 255; AlCase_3 =:= 256; AlCase_3 =:= 257; AlCase_3 =:= 258; AlCase_3 =:= 259; AlCase_3 =:= 262; AlCase_3 =:= 263; AlCase_3 =:= 264; AlCase_3 =:= 265; AlCase_3 =:= 268; AlCase_3 =:= 269; AlCase_3 =:= 270 -> 0;
        _ -> {values, _R, Wm, _Xr, _Xw} = xav_amir_rw_masks(Ins),
        case (Wm =:= 0) of
            true -> 65535;
            false -> Wm
        end
    end.

%% Assign fresh distinct value IDs to every GPR bit set in `wmask`, returning `(values new-vids new-nid)`.
% -spec xav_vid_kill_mask(xai_int_int_map(), integer(), integer(), integer()) -> any().
xav_vid_kill_mask(Vids, Wmask, R, Nid) ->
    case ((Wmask =:= 0) orelse (R >= 16)) of
        true -> {values, Vids, Nid};
        false -> case ((Wmask band 1) =:= 0) of
            true -> xav_vid_kill_mask(Vids, (Wmask bsr 1), al_wrap((R + 1)), Nid);
            false -> xav_vid_kill_mask(al_put(Vids, R, Nid), (Wmask bsr 1), al_wrap((R + 1)), al_wrap((Nid + 1)))
        end
    end.

%% Forward-simulate intra-block register copy equivalence over `[idx, limit)` where equal IDs guarantee bit-identical 64-bit GPR contents.
% -spec xav_vid_sim_loop(xai_inst_vec(), integer(), integer(), xai_int_int_map(), integer()) -> xai_int_int_map().
xav_vid_sim_loop(Imap, Idx, Limit, Vids, Nid) ->
    case (Idx >= Limit) of
        true -> Vids;
        false ->
            Ins = al_at(Imap, Idx),
            Op = al_car(Ins),
            case (Op =:= 1) of
                true -> D = xav_i1(Ins),
                S = xav_i2(Ins),
                xav_vid_sim_loop(
                    Imap,
                    al_wrap((Idx + 1)),
                    Limit,
                    case (D =:= S) of
                        true -> Vids;
                        false -> al_put(Vids, D, al_map_get_or(Vids, S, S))
                    end,
                    Nid
                );
                false -> case (al_len(Vids) =:= 0) of
                    true -> xav_vid_sim_loop(Imap, al_wrap((Idx + 1)), Limit, Vids, Nid);
                    false -> Wm = xav_gpr_write_superset(Ins),
                    case (Wm =:= 0) of
                        true -> xav_vid_sim_loop(Imap, al_wrap((Idx + 1)), Limit, Vids, Nid);
                        false -> case (Wm =:= 65535) of
                            true -> xav_vid_sim_loop(Imap, al_wrap((Idx + 1)), Limit, #{}, 16);
                            false -> {values, V2, Nid2} = xav_vid_kill_mask(Vids, Wm, 0, Nid),
                            xav_vid_sim_loop(Imap, al_wrap((Idx + 1)), Limit, V2, Nid2)
                        end
                    end
                end
            end
    end.

%% Collect the 16-bit mask of all GPRs whose simulated value ID equals `v1` or `v2`.
% -spec xav_vid_match_mask_loop(xai_int_int_map(), integer(), integer(), integer(), integer()) -> integer().
xav_vid_match_mask_loop(Vids, V1, V2, R, Acc) ->
    case (R >= 16) of
        true -> Acc;
        false ->
            Vr = al_map_get_or(Vids, R, R),
            xav_vid_match_mask_loop(
                Vids,
                V1,
                V2,
                al_wrap((R + 1)),
                case ((Vr =:= V1) orelse (Vr =:= V2)) of
                    true -> (Acc bor xav_bit(R));
                    false -> Acc
                end
            )
    end.

%% Copy-equivalence partitions: a list of 16 class representatives (the lowest-numbered GPR holding the same 64-bit
%% value), so `(0 1 ... 15)` means no two registers are known equal.
% -spec xav_eq_identity() -> list().
xav_eq_identity() ->
    [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15].

%% Seed vid map for a partition (each register mapped to its representative, singletons left implicit); nil is identity.
% -spec xav_eq_to_vids(any(), integer(), xai_int_int_map()) -> xai_int_int_map().
xav_eq_to_vids(Eq0, R, M) ->
    case (not (is_list(Eq0) andalso Eq0 =/= [])) of
        true -> M;
        false -> case (al_car(Eq0) =:= R) of
            true -> xav_eq_to_vids(al_cdr(Eq0), al_wrap((R + 1)), M);
            false -> xav_eq_to_vids(al_cdr(Eq0), al_wrap((R + 1)), al_put(M, R, al_car(Eq0)))
        end
    end.

%% Canonical partition of a simulated vid map: each register maps to the lowest register sharing its vid (`first`
%% remembers the first register seen per vid), in one pass.
% -spec xav_eq_canon(xai_int_int_map(), integer(), xai_int_int_map(), list()) -> list().
xav_eq_canon(Vids, R, First, Acc) ->
    case (R >= 16) of
        true -> lists:reverse(Acc);
        false ->
            Id = al_map_get_or(Vids, R, R),
            F = maps:get(Id, First, nil),
            case (F =:= nil orelse F =:= []) of
                true -> xav_eq_canon(Vids, al_wrap((R + 1)), al_put(First, Id, R), al_cons(R, Acc));
                false -> xav_eq_canon(Vids, al_wrap((R + 1)), First, al_cons(F, Acc))
            end
    end.

%% One-pass meet of two partitions keyed by the representative pair `16 * a + b`: registers stay equal only when equal
%% in both.
% -spec xav_eq_meet_loop(list(), list(), integer(), xai_int_int_map(), list()) -> list().
xav_eq_meet_loop(A, B, R, First, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false ->
            K = al_wrap((al_wrap((al_car(A) * 16)) + al_car(B))),
            F = maps:get(K, First, nil),
            case (F =:= nil orelse F =:= []) of
                true -> xav_eq_meet_loop(al_cdr(A), al_cdr(B), al_wrap((R + 1)), al_put(First, K, R), al_cons(R, Acc));
                false -> xav_eq_meet_loop(al_cdr(A), al_cdr(B), al_wrap((R + 1)), First, al_cons(F, Acc))
            end
    end.

%% Meet (intersection) of two copy partitions at a CFG join.
% -spec xav_eq_meet(list(), list()) -> list().
xav_eq_meet(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> xav_eq_meet_loop(A, B, 0, #{}, nil)
    end.

%% Fixnum-test implications: an alist of `(f . enc)` sorted by `f`, where `enc < 16` means `f != 0` proves `w = enc` a
%% fixnum (`setcc/movzx` idiom) and `enc >= 16` means `f == 0` proves `w = enc - 16` a fixnum (`(1 f w) (31 f 7)` idiom).
% -spec xav_impl_kill(list(), integer(), list()) -> list().
xav_impl_kill(Impl, Wm, Acc) ->
    case (Impl =:= nil orelse Impl =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((not ((Wm band xav_bit(al_car(al_car(Impl)))) =:= 0)) orelse
            (not ((Wm band xav_bit((al_cdr(al_car(Impl)) band 15))) =:= 0))) of
            true -> xav_impl_kill(al_cdr(Impl), Wm, Acc);
            false -> xav_impl_kill(al_cdr(Impl), Wm, al_cons(al_car(Impl), Acc))
        end
    end.

%% Insert implication `(f . w)` into a sorted alist that holds no entry for `f`.
% -spec xav_impl_add(list(), integer(), integer(), list()) -> list().
xav_impl_add(Impl, F, W, Acc) ->
    case ((Impl =:= nil orelse Impl =:= []) orelse (al_car(al_car(Impl)) > F)) of
        true -> xav_append_fast(lists:reverse(Acc), al_cons(al_cons(F, W), Impl));
        false -> xav_impl_add(al_cdr(Impl), F, W, al_cons(al_car(Impl), Acc))
    end.

%% Witness register an implication alist records for flag `f`, or -1.
% -spec xav_impl_get(list(), integer()) -> integer().
xav_impl_get(Impl, F) ->
    case (Impl =:= nil orelse Impl =:= []) of
        true -> -1;
        false -> case (al_car(al_car(Impl)) =:= F) of
            true -> al_cdr(al_car(Impl));
            false -> xav_impl_get(al_cdr(Impl), F)
        end
    end.

%% Meet of sorted implication alists at a CFG join: keep the entries both paths carry.
% -spec xav_impl_meet(list(), list(), list()) -> list().
xav_impl_meet(A, B, Acc) ->
    case ((A =:= nil orelse A =:= []) orelse (B =:= nil orelse B =:= [])) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(A)) < al_car(al_car(B))) of
            true -> xav_impl_meet(al_cdr(A), B, Acc);
            false -> case (al_car(al_car(A)) > al_car(al_car(B))) of
                true -> xav_impl_meet(A, al_cdr(B), Acc);
                false -> case (al_cdr(al_car(A)) =:= al_cdr(al_car(B))) of
                    true -> xav_impl_meet(al_cdr(A), al_cdr(B), al_cons(al_car(A), Acc));
                    false -> xav_impl_meet(al_cdr(A), al_cdr(B), Acc)
                end
            end
        end
    end.

%% Witness `w` when the `(141 f)` at `idx` completes `(1 t w) (31 t 7) (140 "e" f) (141 f)` inside the block range that
%% starts at `lo` (so f = 1 exactly when `w & 7 == 0`), else -1. `w` must survive the test (w != t, w != f).
% -spec xav_impl_idiom_w(xai_inst_vec(), integer(), integer(), integer()) -> integer().
xav_impl_idiom_w(Imap, Lo, Idx, F) ->
    case (al_wrap((Idx - 3)) < Lo) of
        true -> -1;
        false ->
            I1 = al_at(Imap, al_wrap((Idx - 1))),
            I2 = al_at(Imap, al_wrap((Idx - 2))),
            I3 = al_at(Imap, al_wrap((Idx - 3))),
            case ((al_car(I1) =:= 140) andalso
                (al_nth(1, I1) =:= "e") andalso
                (al_nth(2, I1) =:= F) andalso
                (al_car(I2) =:= 31) andalso
                (al_nth(2, I2) =:= 7) andalso
                (al_car(I3) =:= 1) andalso
                (al_nth(1, I3) =:= al_nth(1, I2)) andalso
                is_number(al_nth(2, I3)) andalso
                (not (al_nth(2, I3) =:= al_nth(1, I2))) andalso
                (not (al_nth(2, I3) =:= F))) of
                true -> al_nth(2, I3);
                false -> -1
            end
    end.

%% Encoded zero-polarity witness `w + 16` when `(31 f 7)` at `idx` immediately follows `(1 f w)` (`w != f`) inside `[lo, ...)`,
%% meaning `f == (w & 7)` so `f == 0` proves `w` is a fixnum; returns -1 otherwise.
% local
% -spec xav_impl_tag7_w(xai_inst_vec(), integer(), integer(), integer()) -> integer().
xav_impl_tag7_w(Imap, Lo, Idx, F) ->
    case (Idx =< Lo) of
        true -> -1;
        false ->
            I1 = al_at(Imap, al_wrap((Idx - 1))),
            case ((al_car(I1) =:= 1) andalso
                (xav_i1(I1) =:= F) andalso
                al_truthy(fixnump(xav_i2(I1))) andalso
                (xav_i2(I1) >= 0) andalso
                (xav_i2(I1) < 16) andalso
                (not (xav_i2(I1) =:= F))) of
                true -> al_wrap((xav_i2(I1) + 16));
                false -> -1
            end
    end.

%% True when x86-64 MIR opcode `op` never writes to stack or heap memory (fail-closed allowlist for must frame-slot equality).
% local
% -spec xav_slot_eq_pure_op_p(integer()) -> boolean().
xav_slot_eq_pure_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 0; AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 5; AlCase_1 =:= 6; AlCase_1 =:= 7; AlCase_1 =:= 8; AlCase_1 =:= 10; AlCase_1 =:= 11; AlCase_1 =:= 12; AlCase_1 =:= 13; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 21; AlCase_1 =:= 22; AlCase_1 =:= 23; AlCase_1 =:= 24; AlCase_1 =:= 25; AlCase_1 =:= 26; AlCase_1 =:= 27; AlCase_1 =:= 28; AlCase_1 =:= 263; AlCase_1 =:= 266; AlCase_1 =:= 29; AlCase_1 =:= 31; AlCase_1 =:= 32; AlCase_1 =:= 33; AlCase_1 =:= 34; AlCase_1 =:= 35; AlCase_1 =:= 36; AlCase_1 =:= 37; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 50; AlCase_1 =:= 51; AlCase_1 =:= 52; AlCase_1 =:= 56; AlCase_1 =:= 57; AlCase_1 =:= 58; AlCase_1 =:= 60; AlCase_1 =:= 61; AlCase_1 =:= 62; AlCase_1 =:= 63; AlCase_1 =:= 64; AlCase_1 =:= 65; AlCase_1 =:= 66; AlCase_1 =:= 67; AlCase_1 =:= 68; AlCase_1 =:= 69; AlCase_1 =:= 70; AlCase_1 =:= 71; AlCase_1 =:= 75; AlCase_1 =:= 76; AlCase_1 =:= 77; AlCase_1 =:= 78; AlCase_1 =:= 79; AlCase_1 =:= 80; AlCase_1 =:= 81; AlCase_1 =:= 82; AlCase_1 =:= 83; AlCase_1 =:= 84; AlCase_1 =:= 85; AlCase_1 =:= 86; AlCase_1 =:= 87; AlCase_1 =:= 88; AlCase_1 =:= 89; AlCase_1 =:= 90; AlCase_1 =:= 91; AlCase_1 =:= 92; AlCase_1 =:= 93; AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 97; AlCase_1 =:= 99; AlCase_1 =:= 100; AlCase_1 =:= 101; AlCase_1 =:= 102; AlCase_1 =:= 114; AlCase_1 =:= 116; AlCase_1 =:= 117; AlCase_1 =:= 118; AlCase_1 =:= 119; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 139; AlCase_1 =:= 140; AlCase_1 =:= 141; AlCase_1 =:= 143; AlCase_1 =:= 145; AlCase_1 =:= 148; AlCase_1 =:= 150; AlCase_1 =:= 152; AlCase_1 =:= 153; AlCase_1 =:= 154; AlCase_1 =:= 155; AlCase_1 =:= 156; AlCase_1 =:= 157; AlCase_1 =:= 163; AlCase_1 =:= 168; AlCase_1 =:= 169; AlCase_1 =:= 170; AlCase_1 =:= 179; AlCase_1 =:= 180; AlCase_1 =:= 181; AlCase_1 =:= 183; AlCase_1 =:= 184; AlCase_1 =:= 185; AlCase_1 =:= 186; AlCase_1 =:= 187; AlCase_1 =:= 189; AlCase_1 =:= 191; AlCase_1 =:= 267; AlCase_1 =:= 192; AlCase_1 =:= 193; AlCase_1 =:= 195; AlCase_1 =:= 196; AlCase_1 =:= 197; AlCase_1 =:= 199; AlCase_1 =:= 200; AlCase_1 =:= 201; AlCase_1 =:= 202; AlCase_1 =:= 203; AlCase_1 =:= 204; AlCase_1 =:= 205; AlCase_1 =:= 206; AlCase_1 =:= 210; AlCase_1 =:= 212; AlCase_1 =:= 213; AlCase_1 =:= 214; AlCase_1 =:= 215; AlCase_1 =:= 216; AlCase_1 =:= 225; AlCase_1 =:= 226; AlCase_1 =:= 238; AlCase_1 =:= 239; AlCase_1 =:= 240; AlCase_1 =:= 241; AlCase_1 =:= 242; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 249; AlCase_1 =:= 250; AlCase_1 =:= 251; AlCase_1 =:= 252; AlCase_1 =:= 253; AlCase_1 =:= 254; AlCase_1 =:= 255; AlCase_1 =:= 256; AlCase_1 =:= 257; AlCase_1 =:= 258; AlCase_1 =:= 259; AlCase_1 =:= 260; AlCase_1 =:= 261; AlCase_1 =:= 262; AlCase_1 =:= 264; AlCase_1 =:= 265; AlCase_1 =:= 268; AlCase_1 =:= 269; AlCase_1 =:= 270; AlCase_1 =:= 271; AlCase_1 =:= 272 -> true;
        _ -> nil
    end.

%% Clear GPR bitmask `wm` from every tracked rbp-slot equality in `slots`, resetting to empty if rbp (bit 5) is written.
% local
% -spec xav_slot_eq_kill_mask(xai_int_int_map(), integer()) -> xai_int_int_map().
xav_slot_eq_kill_mask(Slots, Wm) ->
    case (al_len(Slots) =:= 0) of
        true -> Slots;
        false -> case (not ((Wm band 32) =:= 0)) of
            true -> #{};
            false -> Keep = ((Wm bxor 65535) band 65535),
            al_map_fold(fun(Acc, K, Rm) -> Nrm = (Rm band Keep),
    case (Nrm =:= Rm) of
        true -> Acc;
        false -> case (Nrm =:= 0) of
            true -> maps:remove(K, Acc);
            false -> al_put(Acc, K, Nrm)
        end
    end end, Slots, Slots)
        end
    end.

%% Update tracked rbp-slot equalities across `mov d, s` (resetting if `d` is rbp).
% local
% -spec xav_slot_eq_copy(xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_slot_eq_copy(Slots, D, S) ->
    case (D =:= 5) of
        true -> #{};
        false -> case ((D =:= S) orelse (al_len(Slots) =:= 0)) of
            true -> Slots;
            false -> Db = xav_bitm(D),
            Sb = xav_bitm(S),
            Ndb = ((xav_bitm(D) bxor 65535) band 65535),
            al_map_fold(fun(Acc, K, Rm) -> Nrm = case (not ((Rm band Sb) =:= 0)) of
        true -> (Rm bor Db);
        false -> (Rm band Ndb)
    end,
    case (Nrm =:= Rm) of
        true -> Acc;
        false -> case (Nrm =:= 0) of
            true -> maps:remove(K, Acc);
            false -> al_put(Acc, K, Nrm)
        end
    end end, Slots, Slots)
        end
    end.

%% Advance tracked rbp-slot equalities across one instruction `ins` with pre-step copy `vids` (fail-closed on any store
%% other than an exact aligned `[rbp+disp]` qword store or any non-pure opcode).
% local
% -spec xav_slot_eq_step(list(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_slot_eq_step(Ins, Vids, Slots) ->
    Op = al_car(Ins),
    case (Op =:= 1) of
        true -> xav_slot_eq_copy(Slots, xav_i1(Ins), xav_i2(Ins));
        false -> case (Op =:= 3) of
            true -> B = xav_i1(Ins),
            Disp = xav_i2(Ins),
            R = xav_i3(Ins),
            case ((B =:= 5) andalso
                is_number(Disp) andalso
                (Disp =< -16) andalso
                ((Disp band 7) =:= 0) andalso
                al_truthy(fixnump(R)) andalso
                (R >= 0) andalso
                (R < 16) andalso
                (not (R =:= 4)) andalso
                (not (R =:= 5))) of
                true ->
                    Vr = al_map_get_or(Vids, R, R),
                    Rm = (xav_vid_match_mask_loop(Vids, Vr, Vr, 0, 0) band 65487),
                    case (Rm =:= 0) of
                        true -> maps:remove(Disp, Slots);
                        false -> al_put(Slots, Disp, Rm)
                    end;
                false -> #{}
            end;
            false -> case (Op =:= 2) of
                true -> D = xav_i1(Ins),
                B_1 = xav_i2(Ins),
                Disp_1 = xav_i3(Ins),
                case (D =:= 5) of
                    true -> #{};
                    false ->
                        S1 = xav_slot_eq_kill_mask(Slots, xav_bitm(D)),
                        case ((B_1 =:= 5) andalso
                            is_number(Disp_1) andalso
                            (Disp_1 =< -16) andalso
                            ((Disp_1 band 7) =:= 0) andalso
                            al_truthy(fixnump(D)) andalso
                            (D >= 0) andalso
                            (D < 16) andalso
                            (not (D =:= 4))) of
                            true -> al_put(S1, Disp_1, (al_map_get_or(S1, Disp_1, 0) bor xav_bitm(D)));
                            false -> S1
                        end
                end;
                false -> case (Op =:= 142) of
                    true -> B_2 = xav_i1(Ins),
                    Disp_2 = xav_i2(Ins),
                    case ((B_2 =:= 5) andalso is_number(Disp_2) andalso (Disp_2 =< -16) andalso ((Disp_2 band 7) =:= 0)) of
                        true -> maps:remove(Disp_2, Slots);
                        false -> case ((B_2 =:= 5) andalso (Disp_2 =:= -8)) of
                            true -> Slots;
                            false -> #{}
                        end
                    end;
                    false -> case al_truthy(xav_slot_eq_pure_op_p(Op)) of
                        true -> Wm = xav_gpr_write_superset(Ins),
                        case (Wm =:= 0) of
                            true -> Slots;
                            false -> case (Wm =:= 65535) of
                                true -> #{};
                                false -> xav_slot_eq_kill_mask(Slots, Wm)
                            end
                        end;
                        false -> #{}
                    end
                end
            end
        end
    end.

%% Meet (intersection) of two rbp-slot equality maps at a CFG join.
% local
% -spec xav_slot_eq_meet(xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_slot_eq_meet(A, B) ->
    case ((al_len(A) =:= 0) orelse (al_len(B) =:= 0)) of
        true -> #{};
        false -> case (A =:= B) of
            true -> A;
            false -> al_map_fold(fun(Acc, K, Rm) -> Nrm = (Rm band al_map_get_or(B, K, 0)),
    case (Nrm =:= 0) of
        true -> Acc;
        false -> al_put(Acc, K, Nrm)
    end end, #{}, A)
        end
    end.

%% Collect rbp slot offsets in `slots` whose equal-GPR bitmask intersects `mask`.
% -spec xav_slot_eq_match_list(xai_int_int_map(), integer()) -> xai_int_list().
xav_slot_eq_match_list(Slots, Mask) ->
    case ((Mask =:= 0) orelse (al_len(Slots) =:= 0)) of
        true -> nil;
        false ->
            al_map_fold(fun(Acc, K, Rm) -> case ((Rm band Mask) =:= 0) of
        true -> Acc;
        false -> al_cons(K, Acc)
    end end, nil, Slots)
    end.

%% Forward-simulate copy vids, implications, and rbp-slot equalities together over `[idx, limit)` of the block range
%% starting at `lo` (copies as in xav-vid-sim-loop; every write, by the fail-closed xav-gpr-write-superset, kills the
%% implications it touches before a completed fixnum test adds one), returning `(values vids impl slots)`.
% -spec xav_eqi_sim_loop(xai_inst_vec(), integer(), integer(), integer(), xai_int_int_map(), integer(), list(), xai_int_int_map()) -> any().
xav_eqi_sim_loop(Imap, Lo, Idx, Limit, Vids, Nid, Impl, Slots) ->
    case (Idx >= Limit) of
        true -> {values, Vids, Impl, Slots};
        false ->
            Ins = al_at(Imap, Idx),
            Op = al_car(Ins),
            Slots2 = xav_slot_eq_step(Ins, Vids, Slots),
            case (Op =:= 1) of
                true -> D = xav_i1(Ins),
                S = xav_i2(Ins),
                xav_eqi_sim_loop(
                    Imap,
                    Lo,
                    al_wrap((Idx + 1)),
                    Limit,
                    case (D =:= S) of
                        true -> Vids;
                        false -> al_put(Vids, D, al_map_get_or(Vids, S, S))
                    end,
                    Nid,
                    case (Impl =:= nil orelse Impl =:= []) of
                        true -> Impl;
                        false -> xav_impl_kill(Impl, xav_bitm(D), nil)
                    end,
                    Slots2
                );
                false -> case ((al_len(Vids) =:= 0) andalso
                    (Impl =:= nil orelse Impl =:= []) andalso
                    (not (Op =:= 141)) andalso
                    (not ((Op =:= 31) andalso (xav_i2(Ins) =:= 7)))) of
                    true -> xav_eqi_sim_loop(Imap, Lo, al_wrap((Idx + 1)), Limit, Vids, Nid, nil, Slots2);
                    false -> Wm = xav_gpr_write_superset(Ins),
                    case (Wm =:= 0) of
                        true -> xav_eqi_sim_loop(Imap, Lo, al_wrap((Idx + 1)), Limit, Vids, Nid, Impl, Slots2);
                        false -> case (Wm =:= 65535) of
                            true -> xav_eqi_sim_loop(Imap, Lo, al_wrap((Idx + 1)), Limit, #{}, 16, nil, Slots2);
                            false -> {values, V2, Nid2} = case (al_len(Vids) =:= 0) of
                                true -> {values, Vids, Nid};
                                false -> xav_vid_kill_mask(Vids, Wm, 0, Nid)
                            end,
                            K = case (Impl =:= nil orelse Impl =:= []) of
                                true -> Impl;
                                false -> xav_impl_kill(Impl, Wm, nil)
                            end,
                            W = case ((Op =:= 141) andalso is_number(xav_i1(Ins))) of
                                true -> xav_impl_idiom_w(Imap, Lo, Idx, xav_i1(Ins));
                                false -> case ((Op =:= 31) andalso (xav_i2(Ins) =:= 7) andalso is_number(xav_i1(Ins))) of
                                    true -> xav_impl_tag7_w(Imap, Lo, Idx, xav_i1(Ins));
                                    false -> -1
                                end
                            end,
                            xav_eqi_sim_loop(
                                Imap,
                                Lo,
                                al_wrap((Idx + 1)),
                                Limit,
                                V2,
                                Nid2,
                                case (W < 0) of
                                    true -> K;
                                    false -> xav_impl_add(K, xav_i1(Ins), W, nil)
                                end,
                                Slots2
                            )
                        end
                    end
                end
            end
    end.

%% Forward-simulate `(vids, slots)` over `[s, limit)` from block-entry `(eq0, slots0)` for closure-guard matching.
% -spec xav_slot_eq_sim(xai_inst_vec(), integer(), integer(), any(), xai_int_int_map()) -> any().
xav_slot_eq_sim(Imap, S, Limit, Eq0, Slots0) ->
    {values, Vids, _Impl, Slots} = xav_eqi_sim_loop(Imap, S, S, Limit, xav_eq_to_vids(Eq0, 0, #{}), 16, nil, Slots0),
    {values, Vids, Slots}.

%% Entry facts of the must pre-pass: the identity copy partition, no implications, and no rbp-slot equalities.
% -spec xav_eqi_identity() -> list().
xav_eqi_identity() ->
    [xav_eq_identity(), nil, #{}].

%% Meet of pre-pass facts `(partition impl slots)` at a CFG join.
% -spec xav_eqi_meet(list(), list()) -> list().
xav_eqi_meet(A, B) ->
    case (A =:= B) of
        true -> A;
        false ->
            [
                xav_eq_meet(al_nth(0, A), al_nth(0, B)),
                xav_impl_meet(al_nth(1, A), al_nth(1, B), nil),
                xav_slot_eq_meet(al_nth(2, A), al_nth(2, B))
            ]
    end.

%% Exit facts of block `[s, e)` entered with pre-pass facts `st`.
% -spec xav_eqi_transfer(xai_inst_vec(), integer(), integer(), list()) -> list().
xav_eqi_transfer(Imap, S, E, St) ->
    {values, Vids, Impl, Slots} = xav_eqi_sim_loop(
        Imap,
        S,
        S,
        E,
        xav_eq_to_vids(al_nth(0, St), 0, #{}),
        16,
        al_nth(1, St),
        al_nth(2, St)
    ),
    [
        case (al_len(Vids) =:= 0) of
            true -> xav_eq_identity();
            false -> xav_eq_canon(Vids, 0, #{}, nil)
        end,
        Impl,
        Slots
    ].

%% Edge on which the flag tested by a block-ending `(28 f f) (5|6 cc tgt)` proves a witness register a fixnum according
%% to `impl0` (nonzero polarity `enc < 16` or zero polarity `enc >= 16`); returns `(values blk mask)` or `(values -1 0)`.
% -spec xav_impl_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), any()) -> any().
xav_impl_guard_edge(Imap, S, E, L2b, FallBlk, Impl0) ->
    I0 = al_wrap((E - 1)),
    case ((not (is_list(Impl0) andalso Impl0 =/= [])) orelse (al_wrap((I0 - 1)) < S)) of
        true -> {values, -1, 0};
        false ->
            Ins0 = al_at(Imap, I0),
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            case (not (((al_car(Ins0) =:= 5) orelse (al_car(Ins0) =:= 6)) andalso
                (al_car(Ins1) =:= 28) andalso
                is_number(al_nth(1, Ins1)) andalso
                (al_nth(1, Ins1) =:= al_nth(2, Ins1)))) of
                true -> {values, -1, 0};
                false ->
                    Cc = al_nth(1, Ins0),
                    case (not ((Cc =:= "e") orelse (Cc =:= "ne"))) of
                        true -> {values, -1, 0};
                        false ->
                            {values, _Vids, Impl, _Slots} = xav_eqi_sim_loop(Imap, S, S, al_wrap((I0 - 1)), #{}, 16, Impl0, #{}),
                            W = xav_impl_get(Impl, al_nth(1, Ins1)),
                            case (W < 0) of
                                true -> {values, -1, 0};
                                false ->
                                    Tgt = al_nth(2, Ins0),
                                    Tk = xav_lbl_key(Tgt),
                                    Zpol = (W >= 16),
                                    OnTgt = case al_truthy(Zpol) of
                                        true -> (Cc =:= "e");
                                        false -> (Cc =:= "ne")
                                    end,
                                    Blk = case al_truthy(OnTgt) of
                                        true -> case (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                                            true -> maps:get(Tk, L2b, nil);
                                            false -> -1
                                        end;
                                        false -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                                            (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))) of
                                            true -> FallBlk;
                                            false -> -1
                                        end
                                    end,
                                    case (Blk < 0) of
                                        true -> {values, -1, 0};
                                        false -> {values, Blk, xav_bit((W band 15))}
                                    end
                            end
                    end
            end
    end.

%% Blocks entered through lea-rip-taken local labels (catch handlers and any other address-taken target): their
%% entry facts stay identity because such edges carry no register copies or tests the pre-pass can see.
% -spec xav_eq_addr_blks(xai_inst_vec(), integer(), integer(), xai_str_int_map(), xai_int_set()) -> xai_int_set().
xav_eq_addr_blks(Imap, I, N, L2b, Acc) ->
    case (I >= N) of
        true -> Acc;
        false ->
            Ins = al_at(Imap, I),
            xav_eq_addr_blks(
                Imap,
                al_wrap((I + 1)),
                N,
                L2b,
                case ((al_car(Ins) =:= 15) andalso maps:is_key(xav_lbl_key(al_nth(2, Ins)), L2b)) of
                    true -> al_put(Acc, maps:get(xav_lbl_key(al_nth(2, Ins)), L2b, nil), true);
                    false -> Acc
                end
            )
    end.

%% True when the function holds a fixnum tag test (`(13 r 7)` or `(31 r 7)`), the only shapes whose guard edges read
%% the pre-pass facts; other functions skip the pre-pass.
% -spec xav_eq_has_fx_test_p(xai_inst_vec(), integer(), integer()) -> boolean().
xav_eq_has_fx_test_p(Imap, I, N) ->
    case (I >= N) of
        true -> nil;
        false ->
            Ins = al_at(Imap, I),
            case (((al_car(Ins) =:= 13) orelse (al_car(Ins) =:= 31)) andalso (al_nth(2, Ins) =:= 7)) of
                true -> true;
                false -> xav_eq_has_fx_test_p(Imap, al_wrap((I + 1)), N)
            end
    end.

%% Propagate block exit facts `out` to successors, meeting at joins and pinning address-taken blocks to identity.
% -spec xav_eq_prop(xai_int_list(), list(), xai_int_set(), map(), xai_int_list()) -> any().
xav_eq_prop(Succs, Out, Addr, InM, Wl) ->
    case (Succs =:= nil orelse Succs =:= []) of
        true -> {values, InM, Wl};
        false ->
            Sb = al_car(Succs),
            Old = maps:get(Sb, InM, nil),
            New = case maps:is_key(Sb, Addr) of
                true -> xav_eqi_identity();
                false -> case (Old =:= nil orelse Old =:= []) of
                    true -> Out;
                    false -> xav_eqi_meet(Old, Out)
                end
            end,
            case (New =:= Old) of
                true -> xav_eq_prop(al_cdr(Succs), Out, Addr, InM, Wl);
                false -> xav_eq_prop(al_cdr(Succs), Out, Addr, al_put(InM, Sb, New), al_cons(Sb, Wl))
            end
    end.

%% Worklist for the must pre-pass; on a step-budget overrun it returns an empty map (every block identity).
% -spec xav_eq_wl(xai_int_list(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map(), xai_int_set(), map(), integer()) -> any().
xav_eq_wl(Wl, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap, Addr, InM, Steps) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> InM;
        false -> case (Steps =< 0) of
            true -> #{};
            false -> B = al_car(Wl),
            Br = al_at(Bmap, B),
            Out = xav_eqi_transfer(Imap, al_car(Br), al_cdr(Br), maps:get(B, InM, nil)),
            {values, Succs, _IsJtbl, Err, _Disp} = xav_amir_block_succs(B, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap),
            case (not (Err =:= nil orelse Err =:= [])) of
                true ->
                    xav_eq_wl(
                        al_cdr(Wl),
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        HasJtblMeta,
                        JtblMap,
                        Addr,
                        InM,
                        al_wrap((Steps - 1))
                    );
                false ->
                    {values, In2, Wl2} = xav_eq_prop(Succs, Out, Addr, InM, al_cdr(Wl)),
                    xav_eq_wl(
                        Wl2,
                        Nb,
                        Bmap,
                        Imap,
                        Llist,
                        L2b,
                        FnName,
                        HasJtblMeta,
                        JtblMap,
                        Addr,
                        In2,
                        al_wrap((Steps - 1))
                    )
            end
        end
    end.

%% Seed the pre-pass with identity facts at every block in `bs` (the address-taken roots).
% -spec xav_eq_seed_roots(xai_int_list(), map()) -> map().
xav_eq_seed_roots(Bs, InM) ->
    case (Bs =:= nil orelse Bs =:= []) of
        true -> InM;
        false -> xav_eq_seed_roots(al_cdr(Bs), al_put(InM, al_car(Bs), xav_eqi_identity()))
    end.

%% Must pre-pass for one MIR function: block -> `(partition . implications)`, the GPRs proven bit-identical and the
%% fixnum-test flags valid on every path into the block (meet = intersection). The entry and every address-taken block
%% (catch handlers, entered by unwinding rather than by a CFG edge) are roots with identity facts, so a handler's
%% successors meet the handler path too. Only fixnum-guard edges consume the result.
% -spec xav_amir_copy_eq(integer(), integer(), xai_blk_vec(), xai_inst_vec(), list(), xai_str_int_map(), string(), boolean(), xai_jtbl_map()) -> map().
xav_amir_copy_eq(N, Nb, Bmap, Imap, Llist, L2b, FnName, HasJtblMeta, JtblMap) ->
    case (not al_truthy(xav_eq_has_fx_test_p(Imap, 0, N))) of
        true -> #{};
        false ->
            Addr = xav_eq_addr_blks(Imap, 0, N, L2b, #{}),
            Roots = maps:keys(Addr),
            xav_eq_wl(
                al_cons(0, Roots),
                Nb,
                Bmap,
                Imap,
                Llist,
                L2b,
                FnName,
                HasJtblMeta,
                JtblMap,
                Addr,
                xav_eq_seed_roots(Roots, al_put(#{}, 0, xav_eqi_identity())),
                al_wrap((1000 + al_wrap((64 * Nb))))
            )
    end.

%% Pure non-store GPR load/move opcodes whose destination `(nth 1 ins)` is their only write (safe to skip when
%% scanning backward from `(13 tr 7)` to a matching frame-slot load/spill of `tr` in the same basic block).
% local
% -spec xav_fx_slot_skip_p(list(), integer()) -> boolean().
xav_fx_slot_skip_p(Ins, Tr) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 1; AlCase_1 =:= 2; AlCase_1 =:= 4; AlCase_1 =:= 14; AlCase_1 =:= 15; AlCase_1 =:= 16; AlCase_1 =:= 38; AlCase_1 =:= 40; AlCase_1 =:= 42; AlCase_1 =:= 44; AlCase_1 =:= 56; AlCase_1 =:= 120; AlCase_1 =:= 135; AlCase_1 =:= 143; AlCase_1 =:= 148; AlCase_1 =:= 163; AlCase_1 =:= 187; AlCase_1 =:= 245; AlCase_1 =:= 246; AlCase_1 =:= 247; AlCase_1 =:= 261 -> D = al_nth(1, Ins),
        (is_number(D) andalso (not (D =:= Tr)) andalso (not (D =:= 5)));
        _ -> nil
    end.

%% True when integer `x` appears in integer list `xs`.
% local
% -spec xav_fx_slot_memq(integer(), xai_int_list()) -> boolean().
xav_fx_slot_memq(X, Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> nil;
        false -> case (al_car(Xs) =:= X) of
            true -> true;
            false -> xav_fx_slot_memq(X, al_cdr(Xs))
        end
    end.

%% Walk backward in `[s, j]` from `(13 tr 7)` for `(2 tr 5 off)` or `(3 5 off tr)`, skipping only pure non-store
%% instructions that write neither `tr` nor `rbp` and aligned 8-byte rbp stores to other slots (recording every
%% overwritten slot in `killed` so a later store to `off` always blocks refining `off`).
% local
% -spec xav_fx_guard_slot_scan(xai_inst_vec(), integer(), integer(), integer(), xai_int_list()) -> any().
xav_fx_guard_slot_scan(Imap, S, J, Tr, Killed) ->
    case (J < S) of
        true -> nil;
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 2) andalso (al_nth(1, Ins) =:= Tr) andalso (al_nth(2, Ins) =:= 5)) of
                true -> Off = al_nth(3, Ins),
                case (is_number(Off) andalso
                    ((Off band 7) =:= 0) andalso
                    (Off =< -16) andalso
                    (not al_truthy(xav_fx_slot_memq(Off, Killed)))) of
                    true -> Off;
                    false -> nil
                end;
                false -> case ((Op =:= 3) andalso (al_nth(1, Ins) =:= 5)) of
                    true -> Off_1 = al_nth(2, Ins),
                    case (not (is_number(Off_1) andalso ((Off_1 band 7) =:= 0) andalso (Off_1 =< -16))) of
                        true -> nil;
                        false -> case ((al_nth(3, Ins) =:= Tr) andalso (not al_truthy(xav_fx_slot_memq(Off_1, Killed)))) of
                            true -> Off_1;
                            false -> xav_fx_guard_slot_scan(Imap, S, al_wrap((J - 1)), Tr, al_cons(Off_1, Killed))
                        end
                    end;
                    false -> case ((Op =:= 142) andalso (al_nth(1, Ins) =:= 5)) of
                        true -> Off_2 = al_nth(2, Ins),
                        case (is_number(Off_2) andalso ((Off_2 band 7) =:= 0) andalso (Off_2 =< -16)) of
                            true -> xav_fx_guard_slot_scan(Imap, S, al_wrap((J - 1)), Tr, al_cons(Off_2, Killed));
                            false -> nil
                        end;
                        false -> case ((Op =:= 1) andalso
                            (al_nth(1, Ins) =:= Tr) andalso
                            is_number(al_nth(2, Ins)) andalso
                            (not (al_nth(2, Ins) =:= 5))) of
                            true -> xav_fx_guard_slot_scan(Imap, S, al_wrap((J - 1)), al_nth(2, Ins), Killed);
                            false -> case al_truthy(xav_fx_slot_skip_p(Ins, Tr)) of
                                true -> xav_fx_guard_slot_scan(Imap, S, al_wrap((J - 1)), Tr, Killed);
                                false -> nil
                            end
                        end
                    end
                end
            end
    end.

%% Step `i0 - 1` back past an optional flag-preserving `(140 cc f) (141 f)` pair or lone `(140 cc f)` (as rewritten
%% by `xor32 + cmp + setcc`) right before the jcc at `i0`, returning `(values k kill-mask)` where `k` is the
%% flag-setting instruction index and `kill-mask` masks out `f`.
% -spec xav_fx_guard_pre_jcc(xai_inst_vec(), integer(), integer()) -> {integer(), integer()}.
xav_fx_guard_pre_jcc(Imap, S, I0) ->
    K1 = al_wrap((I0 - 1)),
    case ((al_wrap((I0 - 3)) >= S) andalso
        al_truthy(begin
            A = al_at(Imap, K1),
            B = al_at(Imap, al_wrap((I0 - 2))),
            ((al_car(A) =:= 141) andalso
                is_number(al_nth(1, A)) andalso
                (al_nth(1, A) >= 0) andalso
                (al_nth(1, A) < 16) andalso
                (al_car(B) =:= 140) andalso
                (al_nth(2, B) =:= al_nth(1, A)))
        end)) of
        true -> {values, al_wrap((I0 - 3)), xav_bitm(al_nth(1, al_at(Imap, K1)))};
        false -> case ((al_wrap((I0 - 2)) >= S) andalso
            al_truthy(begin
                A_1 = al_at(Imap, K1),
                ((al_car(A_1) =:= 140) andalso
                    is_number(al_nth(2, A_1)) andalso
                    (al_nth(2, A_1) >= 0) andalso
                    (al_nth(2, A_1) < 16))
            end)) of
            true -> {values, al_wrap((I0 - 2)), xav_bitm(al_nth(2, al_at(Imap, K1)))};
            false -> {values, K1, 0}
        end
    end.

%% List of 0..2 rbp offsets of frame slots that a fixnum guard tests after reloading or spilling them, `(2 tr 5 off)
%% ... (13 tr 7) [(140 cc f) (141 f)] (5|6 ..)` or `(3 5 off tr) ... (13 tr 7) ...` (and both operands of a fused
%% `(25 tr r2) (13 tr 7)` check, since `(a | b) & 7 == 0` iff `a & 7 == 0` and `b & 7 == 0`) ending block `[s, e)`:
%% on the guard's ZF=1 edge each slot holds a proven fixnum (applied only to slots already holding tagged values).
% -spec xav_fx_guard_slot(xai_inst_vec(), integer(), integer()) -> xai_int_list().
xav_fx_guard_slot(Imap, S, E) ->
    I0 = al_wrap((E - 1)),
    case (al_wrap((I0 - 2)) < S) of
        true -> nil;
        false ->
            {values, K, KillM} = xav_fx_guard_pre_jcc(Imap, S, I0),
            case (K =< S) of
                true -> nil;
                false ->
                    Ins1 = al_at(Imap, K),
                    Tr = case ((al_car(Ins1) =:= 13) andalso (al_nth(2, Ins1) =:= 7)) of
                        true -> al_nth(1, Ins1);
                        false -> -1
                    end,
                    case ((Tr < 0) orelse (Tr =:= 5) orelse (not ((KillM band xav_bitm(Tr)) =:= 0))) of
                        true -> nil;
                        false ->
                            Prev = al_at(Imap, al_wrap((K - 1))),
                            case ((al_car(Prev) =:= 25) andalso (al_nth(1, Prev) =:= Tr) andalso (al_wrap((K - 2)) >= S)) of
                                true ->
                                    R2 = al_nth(2, Prev),
                                    S1 = xav_fx_guard_slot_scan(Imap, S, al_wrap((K - 2)), Tr, nil),
                                    S2 = case (is_number(R2) andalso (not (R2 =:= 5)) andalso (not (R2 =:= Tr))) of
                                        true -> xav_fx_guard_slot_scan(Imap, S, al_wrap((K - 2)), R2, nil);
                                        false -> nil
                                    end,
                                    case ((not (S1 =:= nil orelse S1 =:= [])) andalso
                                        (not (S2 =:= nil orelse S2 =:= [])) andalso
                                        (not (S1 =:= S2))) of
                                        true -> [S1, S2];
                                        false -> case (not (S1 =:= nil orelse S1 =:= [])) of
                                            true -> [S1];
                                            false -> case (not (S2 =:= nil orelse S2 =:= [])) of
                                                true -> [S2];
                                                false -> nil
                                            end
                                        end
                                    end;
                                false ->
                                    S1_1 = xav_fx_guard_slot_scan(Imap, S, al_wrap((K - 1)), Tr, nil),
                                    case (S1_1 =:= nil orelse S1_1 =:= []) of
                                        true -> nil;
                                        false -> [S1_1]
                                    end
                            end
                    end
            end
    end.

%% Scan backward in `[s, j]` from `(28 f f)` / `(10 f 0)` for `(13 tr 7) (140 "e"|"ne" f) (141 f)`, skipping only
%% pure non-`f`-writing ops and aligned 8-byte `[rbp-k]` stores (recording every overwritten slot in `killed`).
% local
% -spec xav_fx_flag_slot_find(xai_inst_vec(), integer(), integer(), integer(), xai_int_list()) -> {integer(), integer(), string(), xai_int_list()}.
xav_fx_flag_slot_find(Imap, S, J, F, Killed) ->
    case (al_wrap((J - 2)) < S) of
        true -> {values, -1, -1, "", nil};
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 141) andalso (al_nth(1, Ins) =:= F)) of
                true -> B = al_at(Imap, al_wrap((J - 1))),
                C = al_at(Imap, al_wrap((J - 2))),
                case ((al_car(B) =:= 140) andalso
                    (al_nth(2, B) =:= F) andalso
                    ((al_nth(1, B) =:= "e") orelse (al_nth(1, B) =:= "ne")) andalso
                    (al_car(C) =:= 13) andalso
                    (al_nth(2, C) =:= 7) andalso
                    is_number(al_nth(1, C)) andalso
                    (al_nth(1, C) >= 0) andalso
                    (al_nth(1, C) < 16) andalso
                    (not (al_nth(1, C) =:= 5))) of
                    true -> {values, al_wrap((J - 2)), al_nth(1, C), al_nth(1, B), Killed};
                    false -> {values, -1, -1, "", nil}
                end;
                false -> case (((Op =:= 3) orelse (Op =:= 142)) andalso (al_nth(1, Ins) =:= 5)) of
                    true -> Off = al_nth(2, Ins),
                    case (is_number(Off) andalso ((Off band 7) =:= 0) andalso (Off =< -16)) of
                        true -> xav_fx_flag_slot_find(Imap, S, al_wrap((J - 1)), F, al_cons(Off, Killed));
                        false -> {values, -1, -1, "", nil}
                    end;
                    false -> case al_truthy(xav_fx_slot_skip_p(Ins, F)) of
                        true -> xav_fx_flag_slot_find(Imap, S, al_wrap((J - 1)), F, Killed);
                        false -> {values, -1, -1, "", nil}
                    end
                end
            end
    end.

%% Identify a materialized-flag fixnum slot guard `(2 tr 5 off) ... (13 tr 7) (140 "e"|"ne" f) (141 f) [pure/other-slot]
%% (28 f f | 10 f 0) (5|6 "e"|"ne" tgt)` ending block `[s, e)`, returning `(values fl-blk slots)` with exact polarity.
% -spec xav_fx_flag_slot_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> {integer(), xai_int_list()}.
xav_fx_flag_slot_edge(Imap, S, E, L2b, FallBlk) ->
    I0 = al_wrap((E - 1)),
    case (al_wrap((I0 - 4)) < S) of
        true -> {values, -1, nil};
        false ->
            Ins0 = al_at(Imap, I0),
            Op0 = al_car(Ins0),
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            Op1 = al_car(Ins1),
            F = case ((Op1 =:= 28) andalso is_number(al_nth(1, Ins1)) andalso (al_nth(1, Ins1) =:= al_nth(2, Ins1))) of
                true -> al_nth(1, Ins1);
                false -> case ((Op1 =:= 10) andalso is_number(al_nth(1, Ins1)) andalso (al_nth(2, Ins1) =:= 0)) of
                    true -> al_nth(1, Ins1);
                    false -> -1
                end
            end,
            case ((not ((Op0 =:= 5) orelse (Op0 =:= 6))) orelse
                (not ((al_nth(1, Ins0) =:= "e") orelse (al_nth(1, Ins0) =:= "ne"))) orelse
                (F < 0) orelse
                (F >= 16) orelse
                (F =:= 5)) of
                true -> {values, -1, nil};
                false ->
                    {values, K, Tr, CcS, Killed} = xav_fx_flag_slot_find(Imap, S, al_wrap((I0 - 2)), F, nil),
                    case (K =< S) of
                        true -> {values, -1, nil};
                        false ->
                            Cc = al_nth(1, Ins0),
                            Tgt = al_nth(2, Ins0),
                            Tk = xav_lbl_key(Tgt),
                            FallP = case (CcS =:= "e") of
                                true -> (Cc =:= "e");
                                false -> (Cc =:= "ne")
                            end,
                            FlBlk = case al_truthy(FallP) of
                                true -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                                    (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))) of
                                    true -> FallBlk;
                                    false -> -1
                                end;
                                false -> case (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                                    true -> maps:get(Tk, L2b, nil);
                                    false -> -1
                                end
                            end,
                            S1 = case (FlBlk < 0) of
                                true -> nil;
                                false -> xav_fx_guard_slot_scan(Imap, S, al_wrap((K - 1)), Tr, Killed)
                            end,
                            case (S1 =:= nil orelse S1 =:= []) of
                                true -> {values, -1, nil};
                                false -> {values, FlBlk, [S1]}
                            end
                    end
            end
    end.

%% Compute the proven fixnum register bitmask for an `and`/`test` guard at index `k` (with optional preceding
%% `(25 reg r2)`), excluding any register overwritten by a trailing flag-preserving `setcc`+`movzx` (`kill-m`).
% local
% -spec xav_fx_guard_mask(xai_inst_vec(), integer(), integer(), integer(), integer(), any()) -> integer().
xav_fx_guard_mask(Imap, S, K, Reg, KillM, Eq0) ->
    Km = ((65535 bxor KillM) band 65535),
    case ((al_wrap((K - 1)) >= S) andalso
        al_truthy(begin
            P = al_at(Imap, al_wrap((K - 1))),
            ((al_car(P) =:= 25) andalso (al_nth(1, P) =:= Reg))
        end)) of
        true ->
            P_1 = al_at(Imap, al_wrap((K - 1))),
            R2 = al_nth(2, P_1),
            Vids = xav_vid_sim_loop(Imap, S, al_wrap((K - 1)), xav_eq_to_vids(Eq0, 0, #{}), 16),
            V1 = al_map_get_or(Vids, Reg, Reg),
            V2 = al_map_get_or(Vids, R2, R2),
            (xav_vid_match_mask_loop(Vids, V1, V2, 0, 0) band Km);
        false ->
            Vids_1 = xav_vid_sim_loop(Imap, S, K, xav_eq_to_vids(Eq0, 0, #{}), 16),
            V1_1 = al_map_get_or(Vids_1, Reg, Reg),
            (xav_vid_match_mask_loop(Vids_1, V1_1, V1_1, 0, 0) band Km)
    end.

%% Scan backward in `[s, j]` from `(28 tmp tmp)` / `(10 tmp 0)` for `(31 tmp 7)` defining `tmp`, accumulating every
%% intervening GPR write into `kill-m` (stopping on any call/syscall or any other write to `tmp`), returning `(values idx kill-m)`.
% local
% -spec xav_fx_guard_find_and7(xai_inst_vec(), integer(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_fx_guard_find_and7(Imap, S, J, Tmp, KillM) ->
    case (J < S) of
        true -> {values, -1, KillM};
        false ->
            Ins = al_at(Imap, J),
            Op = al_car(Ins),
            case ((Op =:= 9) orelse (Op =:= 53) orelse (Op =:= 59)) of
                true -> {values, -1, KillM};
                false -> case ((Op =:= 31) andalso (al_nth(1, Ins) =:= Tmp) andalso (al_nth(2, Ins) =:= 7)) of
                    true -> {values, J, KillM};
                    false -> Wm = xav_gpr_write_superset(Ins),
                    case (not ((Wm band xav_bitm(Tmp)) =:= 0)) of
                        true -> {values, -1, KillM};
                        false -> xav_fx_guard_find_and7(Imap, S, al_wrap((J - 1)), Tmp, (KillM bor Wm))
                    end
                end
            end
    end.

%% Identify a fixnum tag-guard exit on basic block `[s, e)` proving `(reg & 7) == 0` along a single outgoing edge.
%% Handles `(5|6 "ne"|"e" tgt)` preceded by optional flag-preserving `(140 cc f) (141 f)` and either
%% `[or tr r2] (13 tr 7)`, `[or tmp r2] (31 tmp 7)`, or `[or tmp r2] (31 tmp 7) ... (28 tmp tmp | 10 tmp 0)`.
%% Returns `(values fx-blk fx-mask)` where `fx-blk` is the ZF=1 successor block ID (`-1` if none); `eq0` seeds the copy
%% simulation with the registers proven equal at block entry (xav-amir-copy-eq), so copies made in predecessors count.
% -spec xav_fx_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), any()) -> any().
xav_fx_guard_edge(Imap, S, E, L2b, FallBlk, Eq0) ->
    I0 = al_wrap((E - 1)),
    case (I0 < al_wrap((S + 1))) of
        true -> {values, -1, 0};
        false ->
            Ins0 = al_at(Imap, I0),
            Op0 = al_car(Ins0),
            FxBlk = case (not ((Op0 =:= 5) orelse (Op0 =:= 6))) of
                true -> -1;
                false ->
                    Cc = al_nth(1, Ins0),
                    Tgt = al_nth(2, Ins0),
                    case (Cc =:= "ne") of
                        true -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                            al_truthy(begin
                                Tk = xav_lbl_key(Tgt),
                                (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))
                            end)) of
                            true -> FallBlk;
                            false -> -1
                        end;
                        false -> case (Cc =:= "e") of
                            true -> Tk_1 = xav_lbl_key(Tgt),
                            case (maps:is_key(Tk_1, L2b) andalso (not (maps:get(Tk_1, L2b, nil) =:= FallBlk))) of
                                true -> maps:get(Tk_1, L2b, nil);
                                false -> -1
                            end;
                            false -> -1
                        end
                    end
            end,
            case (FxBlk < 0) of
                true -> {values, -1, 0};
                false ->
                    {values, K, KillM} = xav_fx_guard_pre_jcc(Imap, S, I0),
                    Ins1 = al_at(Imap, K),
                    case ((al_car(Ins1) =:= 13) andalso (al_nth(2, Ins1) =:= 7)) of
                        true -> {values, FxBlk, xav_fx_guard_mask(Imap, S, K, al_nth(1, Ins1), KillM, Eq0)};
                        false -> case ((al_car(Ins1) =:= 31) andalso (al_nth(2, Ins1) =:= 7)) of
                            true -> {values, FxBlk, xav_fx_guard_mask(Imap, S, K, al_nth(1, Ins1), KillM, Eq0)};
                            false -> case ((K >= al_wrap((S + 1))) andalso
                                (((al_car(Ins1) =:= 28) andalso (al_nth(1, Ins1) =:= al_nth(2, Ins1))) orelse
                                    ((al_car(Ins1) =:= 10) andalso (al_nth(2, Ins1) =:= 0)))) of
                                true -> {values, J, Km} = xav_fx_guard_find_and7(Imap, S, al_wrap((K - 1)), al_nth(1, Ins1), KillM),
                                case (J >= S) of
                                    true -> {values, FxBlk, xav_fx_guard_mask(Imap, S, J, al_nth(1, Ins1), Km, Eq0)};
                                    false -> {values, -1, 0}
                                end;
                                false -> {values, -1, 0}
                            end
                        end
                    end
            end
    end.

%% Exact x86-64 condition-code inversion for zero-extended `setcc` + `jcc` zero-guard refinement, or `""` if unknown.
% local
% -spec xav_cc_neg(string()) -> string().
xav_cc_neg(Cc) ->
    case Cc of
        "e" -> "ne";
        "ne" -> "e";
        "g" -> "le";
        "le" -> "g";
        "ge" -> "l";
        "l" -> "ge";
        "a" -> "be";
        "be" -> "a";
        "ae" -> "b";
        "b" -> "ae";
        "s" -> "ns";
        "ns" -> "s";
        "o" -> "no";
        "no" -> "o";
        _ -> ""
    end.

%% Step `k` backward past pure flag-preserving, zero-GPR-writing XMM/SIMD move/zeroing ops inside `[s, k]`.
% -spec xav_zero_guard_skip_xmm(xai_inst_vec(), integer(), integer()) -> integer().
xav_zero_guard_skip_xmm(Imap, S, K) ->
    case (K < S) of
        true -> K;
        false ->
            case al_car(al_at(Imap, K)) of
                AlCase_1 when AlCase_1 =:= 94; AlCase_1 =:= 95; AlCase_1 =:= 96; AlCase_1 =:= 97; AlCase_1 =:= 98; AlCase_1 =:= 152; AlCase_1 =:= 168; AlCase_1 =:= 180 -> xav_zero_guard_skip_xmm(Imap, S, al_wrap((K - 1)));
                _ -> K
            end
    end.

%% Zero-equality guard shape ending at the jcc `i0` of a block starting at `s`: `(values r pol copies-p)` with the
%% guarded register `r` (-1 for no shape), the jcc polarity `pol` of its ZF=1-like edge ("e": the jcc target, "ne": the
%% fallthrough) and whether registers proven equal to `r` share the proof. `(28 r r)` and `(10 r imm)` prove r == 0 or
%% r == imm on ZF=1; 64-bit `(31 r imm)` (`and r, imm`) and `(25|26|27 r s)` (`or/and/xor r, s`) leave the written
%% r == 0 on ZF=1 without constraining prior copies (`copies-p` nil); `(140 cc r) (141 r)` (setcc + movzx, with optional
%% pure flag-preserving XMM ops before the jcc) leave r == 0 where cc is false (fallthrough of cc, target of neg(cc)).
% local
% -spec xav_zero_guard_shape(xai_inst_vec(), integer(), integer()) -> {integer(), string(), boolean()}.
xav_zero_guard_shape(Imap, S, I0) ->
    K = xav_zero_guard_skip_xmm(Imap, S, al_wrap((I0 - 1))),
    case (K < S) of
        true -> {values, -1, "", nil};
        false ->
            Cc0 = al_nth(1, al_at(Imap, I0)),
            Ins1 = al_at(Imap, K),
            Op1 = al_car(Ins1),
            case ((Op1 =:= 28) andalso is_number(al_nth(1, Ins1)) andalso (al_nth(1, Ins1) =:= al_nth(2, Ins1))) of
                true -> {values, al_nth(1, Ins1), Cc0, true};
                false -> case ((Op1 =:= 10) andalso
                    is_number(al_nth(1, Ins1)) andalso
                    is_number(al_nth(2, Ins1)) andalso
                    (not is_float(al_nth(2, Ins1))) andalso
                    al_truthy(xav_i32_ok_p(al_nth(2, Ins1))) andalso
                    ((al_nth(2, Ins1) band 7) =:= 0)) of
                    true -> {values, al_nth(1, Ins1), Cc0, true};
                    false -> case ((Op1 =:= 31) andalso
                        is_number(al_nth(1, Ins1)) andalso
                        is_number(al_nth(2, Ins1)) andalso
                        (not is_float(al_nth(2, Ins1))) andalso
                        al_truthy(xav_i32_ok_p(al_nth(2, Ins1)))) of
                        true -> {values, al_nth(1, Ins1), Cc0, nil};
                        false -> case (((Op1 =:= 25) orelse (Op1 =:= 26) orelse (Op1 =:= 27)) andalso
                            al_truthy(xav_reg_ok_p(al_nth(1, Ins1))) andalso
                            al_truthy(xav_reg_ok_p(al_nth(2, Ins1)))) of
                            true -> {values, al_nth(1, Ins1), Cc0, nil};
                            false -> case ((Op1 =:= 141) andalso is_number(al_nth(1, Ins1)) andalso (al_wrap((K - 1)) >= S)) of
                                true -> Ins2 = al_at(Imap, al_wrap((K - 1))),
                                R = al_nth(1, Ins1),
                                case (not ((al_car(Ins2) =:= 140) andalso is_list(al_nth(1, Ins2)) andalso (al_nth(2, Ins2) =:= R))) of
                                    true -> {values, -1, "", nil};
                                    false -> case (Cc0 =:= al_nth(1, Ins2)) of
                                        true -> {values, R, "ne", nil};
                                        false -> case (Cc0 =:= xav_cc_neg(al_nth(1, Ins2))) of
                                            true -> {values, R, "e", nil};
                                            false -> {values, -1, "", nil}
                                        end
                                    end
                                end;
                                false -> case ((Op1 =:= 140) andalso
                                    is_list(al_nth(1, Ins1)) andalso
                                    is_number(al_nth(2, Ins1)) andalso
                                    (al_wrap((K - 2)) >= S)) of
                                    true -> Ins2_1 = al_at(Imap, al_wrap((K - 1))),
                                    Ins3 = al_at(Imap, al_wrap((K - 2))),
                                    R_1 = al_nth(2, Ins1),
                                    case (not (((al_car(Ins2_1) =:= 10) orelse (al_car(Ins2_1) =:= 22)) andalso
                                        (al_car(Ins3) =:= 163) andalso
                                        (al_nth(1, Ins3) =:= R_1) andalso
                                        (al_nth(2, Ins3) =:= R_1))) of
                                        true -> {values, -1, "", nil};
                                        false -> case (Cc0 =:= al_nth(1, Ins1)) of
                                            true -> {values, R_1, "ne", nil};
                                            false -> case (Cc0 =:= xav_cc_neg(al_nth(1, Ins1))) of
                                                true -> {values, R_1, "e", nil};
                                                false -> {values, -1, "", nil}
                                            end
                                        end
                                    end;
                                    false -> {values, -1, "", nil}
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Identify a 64-bit fixnum-constant equality branch ending block `[s, e)` (xav-zero-guard-shape: `(28 r r)` proving
%% `r == 0`, `(10 r imm)` with `(imm & 7) == 0` proving `r == sign_ext(imm32)`, `(31 r imm)` leaving the written
%% `r == 0`, or a zero-extended setcc proving `r == 0`), followed by `(5|6 "e"|"ne" tgt)`. On that successor edge
%% (`z-blk`), `r` (and, for the `test` / `cmp` shapes only, every register proven equal to `r` via `eq0` and intra-block
%% copies; an `and` rewrites `r`, so a copy of its old value proves nothing) holds a valid tagged fixnum, returning
%% `(values z-blk mask)` (still subject to `xav-fx-vk-mask` R2-03 filtering).
% -spec xav_zero_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer(), any()) -> any().
xav_zero_guard_edge(Imap, S, E, L2b, FallBlk, Eq0) ->
    I0 = al_wrap((E - 1)),
    case ((I0 < al_wrap((S + 1))) orelse
        (not ((al_car(al_at(Imap, I0)) =:= 5) orelse (al_car(al_at(Imap, I0)) =:= 6)))) of
        true -> {values, -1, 0};
        false ->
            {values, R, Cc, CopiesP} = xav_zero_guard_shape(Imap, S, I0),
            case ((R < 0) orelse (R >= 16)) of
                true -> {values, -1, 0};
                false ->
                    Tgt = al_nth(2, al_at(Imap, I0)),
                    Tk = xav_lbl_key(Tgt),
                    ZBlk = case (Cc =:= "ne") of
                        true -> case (al_truthy(xav_trap_label_p(Tgt)) orelse
                            (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk)))) of
                            true -> FallBlk;
                            false -> -1
                        end;
                        false -> case (Cc =:= "e") of
                            true -> case (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                                true -> maps:get(Tk, L2b, nil);
                                false -> -1
                            end;
                            false -> -1
                        end
                    end,
                    case (ZBlk < 0) of
                        true -> {values, -1, 0};
                        false -> case (not al_truthy(CopiesP)) of
                            true -> {values, ZBlk, xav_bitm(R)};
                            false -> Vids = xav_vid_sim_loop(Imap, S, al_wrap((I0 - 1)), xav_eq_to_vids(Eq0, 0, #{}), 16),
                            V1 = al_map_get_or(Vids, R, R),
                            {values, ZBlk, xav_vid_match_mask_loop(Vids, V1, V1, 0, 0)}
                        end
                    end
            end
    end.

%% Identify a 64-bit signed immediate comparison `(10 r imm) (5|6 cc tgt)` ending block `[s, e)` whose proven
%% comparison strictly excludes `nil` (7) on one outgoing edge, returning `(values nn-blk r)` (`-1 -1` if none).
% -spec xav_nonnil_guard_edge(xai_inst_vec(), integer(), integer(), xai_str_int_map(), integer()) -> {integer(), integer()}.
xav_nonnil_guard_edge(Imap, S, E, L2b, FallBlk) ->
    I0 = al_wrap((E - 1)),
    case ((I0 < al_wrap((S + 1))) orelse
        (not ((al_car(al_at(Imap, I0)) =:= 5) orelse (al_car(al_at(Imap, I0)) =:= 6)))) of
        true -> {values, -1, -1};
        false ->
            Ins0 = al_at(Imap, I0),
            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
            Cc = al_nth(1, Ins0),
            Tgt = al_nth(2, Ins0),
            R = case ((al_car(Ins1) =:= 10) andalso
                is_number(al_nth(1, Ins1)) andalso
                is_number(al_nth(2, Ins1)) andalso
                (not is_float(al_nth(2, Ins1))) andalso
                al_truthy(xav_i32_ok_p(al_nth(2, Ins1)))) of
                true -> al_nth(1, Ins1);
                false -> -1
            end,
            case ((R < 0) orelse (R >= 16)) of
                true -> {values, -1, -1};
                false ->
                    Imm = al_nth(2, Ins1),
                    Tk = xav_lbl_key(Tgt),
                    TBlk = case (maps:is_key(Tk, L2b) andalso (not (maps:get(Tk, L2b, nil) =:= FallBlk))) of
                        true -> maps:get(Tk, L2b, nil);
                        false -> -1
                    end,
                    FBlk = case (al_truthy(xav_trap_label_p(Tgt)) orelse (TBlk >= 0)) of
                        true -> FallBlk;
                        false -> -1
                    end,
                    NnBlk = case (Cc =:= "e") of
                        true -> case (Imm =:= 7) of
                            true -> FBlk;
                            false -> TBlk
                        end;
                        false -> case (Cc =:= "ne") of
                            true -> case (Imm =:= 7) of
                                true -> TBlk;
                                false -> FBlk
                            end;
                            false -> case (Cc =:= "l") of
                                true -> case (Imm > 7) of
                                    true -> FBlk;
                                    false -> TBlk
                                end;
                                false -> case (Cc =:= "le") of
                                    true -> case (Imm >= 7) of
                                        true -> FBlk;
                                        false -> TBlk
                                    end;
                                    false -> case (Cc =:= "g") of
                                        true -> case (Imm >= 7) of
                                            true -> TBlk;
                                            false -> FBlk
                                        end;
                                        false -> case (Cc =:= "ge") of
                                            true -> case (Imm > 7) of
                                                true -> TBlk;
                                                false -> FBlk
                                            end;
                                            false -> -1
                                        end
                                    end
                                end
                            end
                        end
                    end,
                    case (NnBlk < 0) of
                        true -> {values, -1, -1};
                        false -> {values, NnBlk, R}
                    end
            end
    end.

%% True when `consts`/`sp-off` value `c` is a static- or heap-closure exact sink marker `[-281474976712023, -281474976711000]`.
% -spec xav_a64_sclo_mark_p(integer()) -> boolean().
xav_a64_sclo_mark_p(C) ->
    ((C =< -281474976711000) andalso (C >= -281474976712023)).

%% Byte length encoded by a bounded `xstr_*` tagged-base marker `[-281474993497215, -281474976720001]`, or -1.
% -spec xav_a64_xstr_base_len(integer()) -> integer().
xav_a64_xstr_base_len(C) ->
    case ((C =< -281474976720001) andalso (C >= -281474993497215)) of
        true -> al_wrap((-281474976720000 - C));
        false -> -1
    end.

%% Remaining readable payload bytes encoded by an `xstr_*` payload marker `[-281475011777215, -281474995000001]`, or -1.
% -spec xav_a64_xstr_pay_rem(integer()) -> integer().
xav_a64_xstr_pay_rem(C) ->
    case ((C =< -281474995000001) andalso (C >= -281475011777215)) of
        true -> al_wrap((-281474995000000 - C));
        false -> -1
    end.

%% True when `v` is a spillable closure, `xba_dfk_*`, or bounded `xstr_*` marker for `4000+off` frame slots.
% -spec xav_a64_ro_mark_p(integer()) -> boolean().
xav_a64_ro_mark_p(V) ->
    case (V =:= -281474976710667) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case xav_a64_sclo_mark_p(V) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    ((xav_a64_xstr_base_len(V) > 0) orelse (xav_a64_xstr_pay_rem(V) > 0))
            end
    end.

%% Advance a bounded `xstr_*` base or payload marker `sc` across `(add-i d s k)` or `(add-i12 d s k12)`, returning the new
%% payload marker `-281474995000000 - rem` when `rem > 0`, else 0.
% -spec xav_a64_xstr_step_add(atom(), list(), integer()) -> integer().
xav_a64_xstr_step_add(Op, Ins, Sc) ->
    Delta = case ((Op =:= 'add-i') andalso al_truthy(fixnump(xav_i3(Ins))) andalso (xav_i3(Ins) >= 0)) of
        true -> xav_i3(Ins);
        false -> case ((Op =:= 'add-i12') andalso al_truthy(fixnump(xav_i3(Ins))) andalso (xav_i3(Ins) >= 1)) of
            true -> al_wrap((4096 * xav_i3(Ins)));
            false -> -1
        end
    end,
    Blen = xav_a64_xstr_base_len(Sc),
    Rem0 = xav_a64_xstr_pay_rem(Sc),
    case (Delta < 0) of
        true -> 0;
        false -> case ((Blen > 0) andalso (Delta >= 14)) of
            true -> Rem = al_wrap((Blen - al_wrap((Delta - 14)))),
            case (Rem > 0) of
                true -> al_wrap((-281474995000000 - Rem));
                false -> 0
            end;
            false -> case (Rem0 > 0) of
                true -> Rem_1 = al_wrap((Rem0 - Delta)),
                case (Rem_1 > 0) of
                    true -> al_wrap((-281474995000000 - Rem_1));
                    false -> 0
                end;
                false -> 0
            end
        end
    end.

%% True when load `ins` from base marker `bc` stays strictly within its proven read-only `xba_dfk_*` or `xstr_*` payload
%% using unsigned index upper-bound `ub0` (low 31 bits = `< ub`, bit 31 = arithmetic-derived flag, `0` = unknown).
% -spec xav_a64_ro_load_bounded_p(list(), integer(), integer()) -> boolean().
xav_a64_ro_load_bounded_p(Ins, Bc, Ub0) ->
    Op = al_car(Ins),
    Ub = (Ub0 band 2147483647),
    case ((Op =:= 'ldur-d') orelse (Op =:= 'ldr-d')) of
        true -> Off = xav_i3(Ins),
        Blen = xav_a64_xstr_base_len(Bc),
        Rem = xav_a64_xstr_pay_rem(Bc),
        case al_truthy(fixnump(Off)) of
            true ->
                (((Off =:= 0) andalso (Bc =:= -281474976710667)) orelse
                    ((Blen > 0) andalso (Off >= 14) andalso (al_wrap((Off - 6)) =< Blen)) orelse
                    ((Rem > 0) andalso (Off >= 0) andalso (al_wrap((Off + 8)) =< Rem)));
            false -> nil
        end;
        false -> case ((Op =:= 'ldr-rd') orelse
            (Op =:= 'ldr-rb') orelse
            (Op =:= 'ldr-rx') orelse
            (Op =:= 'ldr-rw') orelse
            (Op =:= 'ldr-rh')) of
            true -> Rem_1 = xav_a64_xstr_pay_rem(Bc),
            Sh = xav_i4(Ins),
            W = case Op of
                AlCase_1 when AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rx' -> 8;
                'ldr-rw' -> 4;
                'ldr-rh' -> 2;
                _ -> 1
            end,
            case (Rem_1 > 0) of
                true ->
                    case (Ub > 0) of
                        true ->
                            case al_truthy(fixnump(Sh)) of
                                true ->
                                    case (Sh =:= 0) of
                                        true -> (al_wrap((al_wrap((Ub - 1)) + W)) =< Rem_1);
                                        false -> case (Sh =:= 1) of
                                            true -> (al_wrap((Ub * W)) =< Rem_1);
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
        end
    end.

%% Main-pass bounded read-only literal check reading index upper bound from `(ubnds, um)`.
% -spec xav_a64_ro_load_ok_p(list(), integer(), xai_int_int_map(), integer()) -> boolean().
xav_a64_ro_load_ok_p(Ins, Bc, Ubnds, Um) ->
    case (Bc >= -281474976710666) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            Ub = case ((Op =:= 'ldr-rd') orelse
                (Op =:= 'ldr-rb') orelse
                (Op =:= 'ldr-rx') orelse
                (Op =:= 'ldr-rw') orelse
                (Op =:= 'ldr-rh')) of
                true ->
                    Di = xav_i3(Ins),
                    case (al_truthy(fixnump(Di)) andalso
                        (Di >= 0) andalso
                        (Di < 31) andalso
                        (not ((Um band xav_bit(Di)) =:= 0))) of
                        true -> maps:get(Di, Ubnds, nil);
                        false -> 0
                    end;
                false -> 0
            end,
            xav_a64_ro_load_bounded_p(Ins, Bc, Ub)
    end.

%% Summary-pass bounded read-only literal check reading base marker `300+b` and upper bound `500+di` from `sp-off`.
% -spec xav_a64_ro_sa_load_ok_p(list(), any()) -> boolean().
xav_a64_ro_sa_load_ok_p(Ins, SpOff) ->
    case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false ->
            Op = al_car(Ins),
            B = xav_i2(Ins),
            Bc = case al_truthy(fixnump(B)) of
                true -> al_map_get_or(SpOff, al_wrap((300 + B)), 0);
                false -> 0
            end,
            case (Bc >= -281474976710666) of
                true -> nil;
                false ->
                    Ub = case ((Op =:= 'ldr-rd') orelse
                        (Op =:= 'ldr-rb') orelse
                        (Op =:= 'ldr-rx') orelse
                        (Op =:= 'ldr-rw') orelse
                        (Op =:= 'ldr-rh')) of
                        true ->
                            Di = xav_i3(Ins),
                            case al_truthy(fixnump(Di)) of
                                true -> al_map_get_or(SpOff, al_wrap((500 + Di)), 0);
                                false -> 0
                            end;
                        false -> 0
                    end,
                    xav_a64_ro_load_bounded_p(Ins, Bc, Ub)
            end
    end.

%% Compute the exact strict unsigned upper bound (`> 0`, or `0` if unknown; bit 31 flags growing arithmetic-derived bounds
%% so loop merges widen immediately in 1 iteration) of `and-bm`, `ubfm`, `sbfm`, or `add-i` from source bound `sub0`.
% -spec xav_a64_ubnd_alu_val(atom(), list(), integer()) -> integer().
xav_a64_ubnd_alu_val(Op, Ins, Sub0) ->
    Sub = (Sub0 band 2147483647),
    Hi = (Sub0 band 2147483648),
    case Op of
        'and-bm' -> Immr = xav_i3(Ins),
        Imms = xav_i4(Ins),
        case ((Immr =:= 0) andalso (Imms >= 0) andalso (Imms =< 30)) of
            true -> al_wrap((1 bsl (al_wrap((Imms + 1)) band 63)));
            false -> case ((Immr > 0) andalso
                (Immr < 64) andalso
                (Imms >= 0) andalso
                (Imms < Immr) andalso
                (al_wrap((al_wrap((64 - Immr)) + al_wrap((Imms + 1)))) =< 31)) of
                true -> al_wrap((al_wrap((al_wrap((al_wrap((1 bsl (al_wrap((Imms + 1)) band 63))) - 1)) bsl (al_wrap((64 - Immr)) band 63))) + 1));
                false -> case (Sub > 0) of
                    true -> Sub0;
                    false -> 0
                end
            end
        end;
        ubfm -> Immr_1 = xav_i3(Ins),
        Imms_1 = xav_i4(Ins),
        case ((Imms_1 =:= 63) andalso (Immr_1 >= 33)) of
            true -> al_wrap((1 bsl (al_wrap((64 - Immr_1)) band 63)));
            false -> case ((Imms_1 >= Immr_1) andalso (al_wrap((Imms_1 - Immr_1)) =< 30)) of
                true -> al_wrap((1 bsl (al_wrap((al_wrap((Imms_1 - Immr_1)) + 1)) band 63)));
                false -> case ((Sub > 0) andalso
                    (Immr_1 =:= al_wrap((Imms_1 + 1))) andalso
                    (Immr_1 >= 34) andalso
                    (Immr_1 =< 63)) of
                    true -> Sh = al_wrap((64 - Immr_1)),
                    Mx = al_wrap((Sub - 1)),
                    case (Mx =< (2147483646 bsr (Sh band 63))) of
                        true -> (2147483648 bor al_wrap((al_wrap((Mx bsl (Sh band 63))) + 1)));
                        false -> 0
                    end;
                    false -> 0
                end
            end
        end;
        sbfm -> Immr_2 = xav_i3(Ins),
        Imms_2 = xav_i4(Ins),
        case ((Sub > 0) andalso (Imms_2 =:= 63) andalso (Immr_2 >= 1) andalso (Immr_2 =< 31)) of
            true -> (Hi bor al_wrap(((al_wrap((Sub - 1)) bsr (Immr_2 band 63)) + 1)));
            false -> 0
        end;
        'add-i' -> K = xav_i3(Ins),
        case ((Sub > 0) andalso
            al_truthy(fixnump(K)) andalso
            (K >= 0) andalso
            (K =< al_wrap((2147483647 - Sub)))) of
            true -> (2147483648 bor al_wrap((Sub + K)));
            false -> 0
        end;
        _ -> 0
    end.

%% Merge two AArch64 `hp-pre` maps at a CFG join: keep identical register deltas (`0..30`) and intersect the 8-byte
%% alignment bitmask stored under key `100` via bitwise `and`.
% -spec xav_a64_hp_pre_merge(xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_hp_pre_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((al_len(A) =:= 0) orelse (al_len(B) =:= 0)) of
            true -> #{};
            false -> A8 = (al_map_get_or(A, 100, 0) band al_map_get_or(B, 100, 0)),
            M0 = al_map_fold(fun(Acc, K, V) -> case ((K < 31) andalso maps:is_key(K, B) andalso (V =:= maps:get(K, B, nil))) of
        true -> al_put(Acc, K, V);
        false -> Acc
    end end, #{}, A),
            case (A8 =:= 0) of
                true -> M0;
                false -> al_put(M0, 100, A8)
            end
        end
    end.

%% Advance AArch64 `hp-pre` (`0..30 -> positive 8-byte-aligned delta above x27`, or `-1` for a dynamic bump proven
%% non-negative, non-wrapping `<= 1 GiB` via `ubnds` and 8-byte aligned via key `100`); clears on any `x27`/`x26` write.
% -spec xav_a64_hp_pre_step(list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_hp_pre_step(Ins, HpPre, Consts, Ubnds, Um, Wmask) ->
    case (not ((Wmask band (xav_bit(27) bor xav_bit(26))) =:= 0)) of
        true -> #{};
        false ->
            Op = al_car(Ins),
            Hp0 = case (al_len(HpPre) =:= 0) of
                true -> HpPre;
                false ->
                    al_map_fold(fun(Acc, K, _V) -> case ((K < 31) andalso (not ((Wmask band xav_bit(K)) =:= 0))) of
        true -> maps:remove(K, Acc);
        false -> Acc
    end end, HpPre, HpPre)
            end,
            A8In = al_map_get_or(HpPre, 100, 0),
            A80 = (A8In band (Wmask bxor 2147483647)),
            Rd = case (al_pairp(al_cdr(Ins)) andalso al_truthy(fixnump(xav_i1(Ins)))) of
                true -> xav_i1(Ins);
                false -> -1
            end,
            A8Gen = case ((Rd < 0) orelse (Rd >= 31)) of
                true -> 0;
                false -> case ((Op =:= 'and-bm') andalso (xav_i3(Ins) =:= 61) andalso (xav_i4(Ins) =:= 60)) of
                    true -> xav_bit(Rd);
                    false -> case ((Op =:= ubfm) andalso
                        al_truthy(fixnump(xav_i3(Ins))) andalso
                        al_truthy(fixnump(xav_i4(Ins))) andalso
                        (xav_i3(Ins) >= 1) andalso
                        (xav_i3(Ins) =< 61) andalso
                        (xav_i4(Ins) >= 0) andalso
                        (xav_i4(Ins) < xav_i3(Ins))) of
                        true -> xav_bit(Rd);
                        false -> case ((Op =:= 'mov-rr') andalso
                            al_truthy(fixnump(xav_i2(Ins))) andalso
                            (xav_i2(Ins) < 31) andalso
                            (not ((A8In band xav_bit(xav_i2(Ins))) =:= 0))) of
                            true -> xav_bit(Rd);
                            false -> case (((Op =:= 'add-i') orelse (Op =:= 'sub-i')) andalso
                                al_truthy(fixnump(xav_i2(Ins))) andalso
                                (xav_i2(Ins) < 31) andalso
                                (not ((A8In band xav_bit(xav_i2(Ins))) =:= 0)) andalso
                                ((xav_i3(Ins) band 7) =:= 0)) of
                                true -> xav_bit(Rd);
                                false -> case (((Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) andalso
                                    al_truthy(fixnump(xav_i2(Ins))) andalso
                                    (xav_i2(Ins) < 31) andalso
                                    (not ((A8In band xav_bit(xav_i2(Ins))) =:= 0))) of
                                    true -> xav_bit(Rd);
                                    false -> 0
                                end
                            end
                        end
                    end
                end
            end,
            A81 = (A80 bor A8Gen),
            Hp1 = case (not (A81 =:= 0)) of
                true -> al_put(Hp0, 100, A81);
                false -> case maps:is_key(100, Hp0) of
                    true -> maps:remove(100, Hp0);
                    false -> Hp0
                end
            end,
            case ((Rd < 0) orelse (Rd >= 31)) of
                true -> Hp1;
                false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso (xav_i2(Ins) =:= 27)) of
                    true -> D = case (Op =:= 'add-i12') of
                        true -> al_wrap((xav_i3(Ins) * 4096));
                        false -> xav_i3(Ins)
                    end,
                    case ((D > 0) andalso ((D band 7) =:= 0) andalso (D =< 1073741824)) of
                        true -> al_put(Hp1, Rd, D);
                        false -> Hp1
                    end;
                    false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                        (xav_i2(Ins) < 31) andalso
                        maps:is_key(xav_i2(Ins), HpPre)) of
                        true -> B = maps:get(xav_i2(Ins), HpPre, nil),
                        D_1 = case (Op =:= 'add-i12') of
                            true -> al_wrap((xav_i3(Ins) * 4096));
                            false -> xav_i3(Ins)
                        end,
                        case ((B > 0) andalso
                            ((B band 7) =:= 0) andalso
                            (D_1 > 0) andalso
                            ((D_1 band 7) =:= 0) andalso
                            (al_wrap((B + D_1)) =< 1073741824)) of
                            true -> al_put(Hp1, Rd, al_wrap((B + D_1)));
                            false -> Hp1
                        end;
                        false -> case (((Op =:= 'add-r') orelse (Op =:= 'add-ext')) andalso (xav_i2(Ins) =:= 27)) of
                            true -> Rm = xav_i3(Ins),
                            case maps:is_key(Rm, Consts) of
                                true -> C = maps:get(Rm, Consts, nil),
                                case ((C > 0) andalso (C =< 1073741824) andalso ((C band 7) =:= 0)) of
                                    true -> al_put(Hp1, Rd, C);
                                    false -> Hp1
                                end;
                                false -> case ((Rm < 31) andalso
                                    (not ((Um band xav_bit(Rm)) =:= 0)) andalso
                                    (not ((A8In band xav_bit(Rm)) =:= 0)) andalso
                                    al_truthy(begin
                                        U = (maps:get(Rm, Ubnds, nil) band 2147483647),
                                        ((U > 0) andalso (U =< 1073741824))
                                    end)) of
                                    true -> al_put(Hp1, Rd, -1);
                                    false -> Hp1
                                end
                            end;
                            false -> Hp1
                        end
                    end
                end
            end
    end.

%% Drop tracked `cset` unsigned-bound keys `5000+d` from `consts` when `wmask` writes `d` or source `r` (O(1) skip via `5030`).
% -spec xav_a64_consts_inval_cset(xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_consts_inval_cset(Consts, Wmask) ->
    case ((Wmask =:= 0) orelse (not maps:is_key(5030, Consts))) of
        true -> Consts;
        false ->
            C1 = al_map_fold(fun(M, K, V) -> case ((K >= 5000) andalso
        (K < 5030) andalso
        (not ((Wmask band (xav_bit(al_wrap((K - 5000))) bor xav_bit(((V bsr 12) band 31)))) =:= 0))) of
        true -> maps:remove(K, M);
        false -> M
    end end, Consts, Consts),
            case al_truthy(al_map_fold(fun(A, K_1, _V) -> case A of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((K_1 >= 5000) andalso (K_1 < 5030))
                end end, nil, C1)) of
                true -> C1;
                false -> maps:remove(5030, C1)
            end
    end.

%% Extract `(data NAME kind payload)` byte lengths and `(func NAME ...)` forms from AIR-L module `lmod`.
% local
% -spec xav_a64_lmod_data_fns(list(), xai_str_int_map(), map()) -> {xai_str_int_map(), map()}.
xav_a64_lmod_data_fns(Items, Dmap, Fmap) ->
    case (Items =:= nil orelse Items =:= []) of
        true -> {values, Dmap, Fmap};
        false ->
            It = al_car(Items),
            H = case (is_list(It) andalso It =/= []) of
                true -> xav_air_id(al_car(It));
                false -> ""
            end,
            case ((H =:= "data") andalso (xav_list_len(It) >= 4)) of
                true -> Dn = xav_air_id(al_nth(1, It)),
                Dk = xav_air_id(al_nth(2, It)),
                P = al_nth(3, It),
                Bl = case ((Dk =:= "string") orelse (Dk =:= "bytes")) of
                    true ->
                        case is_list(P) of
                            true -> al_len(P);
                            false -> case (is_tuple(P) andalso element(1, P) =:= al_vec) of
                                true -> al_len(P);
                                false -> case (is_list(P) andalso P =/= []) of
                                    true -> xav_list_len(P);
                                    false -> -1
                                end
                            end
                        end;
                    false -> -1
                end,
                xav_a64_lmod_data_fns(
                    al_cdr(Items),
                    case (Bl >= 0) of
                        true -> al_put(Dmap, Dn, Bl);
                        false -> Dmap
                    end,
                    Fmap
                );
                false -> case ((H =:= "func") andalso al_pairp(al_cdr(It))) of
                    true -> xav_a64_lmod_data_fns(al_cdr(Items), Dmap, al_put(Fmap, xav_air_id(al_nth(1, It)), It));
                    false -> xav_a64_lmod_data_fns(al_cdr(Items), Dmap, Fmap)
                end
            end
    end.

%% Extract `(data DNAME)` name from an AIR-L `(= _ (h.const/l.const (data DNAME)) ...)` form, or "".
% local
% -spec xav_a64_air_const_data_nm(any()) -> string().
xav_a64_air_const_data_nm(Ains) ->
    case ((is_list(Ains) andalso Ains =/= []) andalso
        (xav_air_id(al_car(Ains)) =:= "=") andalso
        al_pairp(al_cdr(al_cdr(Ains)))) of
        true ->
            Rhs = al_nth(2, Ains),
            case ((is_list(Rhs) andalso Rhs =/= []) andalso
                ((xav_air_id(al_car(Rhs)) =:= "h.const") orelse (xav_air_id(al_car(Rhs)) =:= "l.const")) andalso
                al_pairp(al_cdr(Rhs)) andalso
                al_pairp(al_nth(1, Rhs)) andalso
                (xav_air_id(al_car(al_nth(1, Rhs))) =:= "data") andalso
                al_pairp(al_cdr(al_nth(1, Rhs)))) of
                true -> xav_air_id(al_nth(1, al_nth(1, Rhs)));
                false -> ""
            end;
        false -> ""
    end.

%% Build a vector of per-block instruction vectors for raw AIR-L `(func ...)` form `afn`.
% local
% -spec xav_a64_air_fn_bvecs(any()) -> list().
xav_a64_air_fn_bvecs(Afn) ->
    B0 = case ((is_list(Afn) andalso Afn =/= []) andalso (xav_list_len(Afn) >= 5)) of
        true -> al_cdr(al_cdr(al_cdr(al_cdr(al_cdr(Afn)))));
        false -> nil
    end,
    Blks = case ((is_list(B0) andalso B0 =/= []) andalso
        al_pairp(al_car(B0)) andalso
        (xav_air_id(al_car(al_car(B0))) =:= "attrs")) of
        true -> al_cdr(B0);
        false -> B0
    end,
    al_apply(vec, lists:reverse(xav_list_fold(
    fun(Acc, Bf) -> case ((is_list(Bf) andalso Bf =/= []) andalso
            (xav_air_id(al_car(Bf)) =:= "block") andalso
            (xav_list_len(Bf) >= 3)) of
            true ->
                I0 = al_cdr(al_cdr(al_cdr(Bf))),
                Is = case ((is_list(I0) andalso I0 =/= []) andalso
                    al_pairp(al_car(I0)) andalso
                    (xav_air_id(al_car(al_car(I0))) =:= "attrs")) of
                    true -> al_cdr(I0);
                    false -> I0
                end,
                al_cons(al_apply(vec, Is), Acc);
            false -> Acc
        end end,
    nil,
    Blks
))).

%% Locate the `(bid aidx path lo hi)` entry in `entries` covering MIR index `idx`, returning `(cons bid aidx)` or nil.
% local
% -spec xav_a64_imap_find(list(), integer()) -> any().
xav_a64_imap_find(Entries, Idx) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> nil;
        false ->
            E = al_car(Entries),
            case ((is_list(E) andalso E =/= []) andalso
                (xav_list_len(E) >= 5) andalso
                al_truthy(fixnump(al_nth(3, E))) andalso
                al_truthy(fixnump(al_nth(4, E))) andalso
                (al_nth(3, E) =< Idx) andalso
                (Idx < al_nth(4, E))) of
                true -> al_cons(al_nth(0, E), al_nth(1, E));
                false -> xav_a64_imap_find(al_cdr(Entries), Idx)
            end
    end.

%% Scan MIR `insts` of one `ro-set` function, binding each `(adr-lbl-add _ "xstr_*" 2)` via `imap` + AIR `bvecs` to its
%% exact `(data ...)` byte length in `xlens` (recording `-1` on any missing or conflicting length to fail closed).
% local
% -spec xav_a64_scan_xstr_fn(list(), integer(), list(), list(), xai_str_int_map(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_scan_xstr_fn(Insts, Idx, Entries, Bvecs, Dmap, Xlens) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Xlens;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 'adr-lbl-add') andalso
                (xav_i3(Ins) =:= 2) andalso
                is_list(xav_i2(Ins)) andalso
                al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xstr_"))) of
                true ->
                    Lbl = xav_i2(Ins),
                    Loc = xav_a64_imap_find(Entries, Idx),
                    Bl = case ((is_list(Loc) andalso Loc =/= []) andalso
                        al_truthy(fixnump(al_car(Loc))) andalso
                        al_truthy(fixnump(al_cdr(Loc))) andalso
                        (al_car(Loc) >= 0) andalso
                        (al_car(Loc) < al_len(Bvecs))) of
                        true ->
                            Iv = al_at(Bvecs, al_car(Loc)),
                            case ((al_cdr(Loc) >= 0) andalso (al_cdr(Loc) < al_len(Iv))) of
                                true ->
                                    Dn = xav_a64_air_const_data_nm(al_at(Iv, al_cdr(Loc))),
                                    case (Dn =:= "") of
                                        true -> -1;
                                        false -> al_map_get_or(Dmap, Dn, -1)
                                    end;
                                false -> -1
                            end;
                        false -> -1
                    end,
                    Nv = case (Bl < 0) of
                        true -> -1;
                        false -> case maps:is_key(Lbl, Xlens) of
                            true -> case (maps:get(Lbl, Xlens, nil) =:= Bl) of
                                true -> Bl;
                                false -> -1
                            end;
                            false -> Bl
                        end
                    end,
                    xav_a64_scan_xstr_fn(
                        al_cdr(Insts),
                        al_wrap((Idx + 1)),
                        Entries,
                        Bvecs,
                        Dmap,
                        al_put(Xlens, Lbl, Nv)
                    );
                false -> xav_a64_scan_xstr_fn(al_cdr(Insts), al_wrap((Idx + 1)), Entries, Bvecs, Dmap, Xlens)
            end
    end.

%% True when MIR instruction list `insts` contains any `(adr-lbl-add _ "xstr_*" 2)`.
% local
% -spec xav_a64_insts_has_xstr_p(list(), integer()) -> boolean().
xav_a64_insts_has_xstr_p(Insts, Fl) ->
    case (not (Fl =:= 0)) of
        true -> true;
        false -> case (Insts =:= nil orelse Insts =:= []) of
            true -> nil;
            false -> Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            F1 = case ((Op =:= 'adr-lbl-add') andalso
                (xav_i3(Ins) =:= 2) andalso
                is_list(xav_i2(Ins)) andalso
                al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xstr_"))) of
                true -> 1;
                false -> Fl
            end,
            xav_a64_insts_has_xstr_p(al_cdr(Insts), F1)
        end
    end.

%% Walk `mir-fns`, populating `xstr_* -> byte_len` from `-v2` `imap` + `lmod` `(data ...)`.
% local
% -spec xav_a64_xstr_lens_loop(list(), xai_str_set(), xai_str_int_map(), map(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_xstr_lens_loop(Fents, RoSet, Dmap, Fmap, Xlens) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> Xlens;
        false ->
            Fe = al_car(Fents),
            Nm = case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_nth(0, Fe))) of
                true -> al_nth(0, Fe);
                false -> ""
            end,
            case ((Nm =:= "") orelse
                (not (xav_list_len(Fe) =:= 7)) orelse
                (not al_pairp(al_nth(4, Fe))) orelse
                (not al_truthy(xav_a64_insts_has_xstr_p(al_nth(4, Fe), 0)))) of
                true -> xav_a64_xstr_lens_loop(al_cdr(Fents), RoSet, Dmap, Fmap, Xlens);
                false ->
                    Ev = al_nth(6, Fe),
                    Sec = case ((is_list(Ev) andalso Ev =/= []) andalso
                        al_pairp(al_cdr(Ev)) andalso
                        al_pairp(al_cdr(al_cdr(Ev)))) of
                        true ->
                            xav_list_fold(
                                fun(Acc, X) -> case ((Acc =:= nil orelse Acc =:= []) andalso
                                        (is_list(X) andalso X =/= []) andalso
                                        (xav_air_id(al_car(X)) =:= "csp-v1")) of
                                        true -> X;
                                        false -> Acc
                                    end end,
                                nil,
                                al_cdr(al_cdr(Ev))
                            );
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
                    Afn = case ((is_list(Fnf) andalso Fnf =/= []) andalso
                        (xav_air_id(al_car(Fnf)) =:= "fn") andalso
                        al_pairp(al_cdr(Fnf))) of
                        true -> al_map_get_or(Fmap, xav_air_id(al_nth(1, Fnf)), nil);
                        false -> nil
                    end,
                    case (Afn =:= nil orelse Afn =:= []) of
                        true -> xav_a64_xstr_lens_loop(al_cdr(Fents), RoSet, Dmap, Fmap, Xlens);
                        false ->
                            xav_a64_xstr_lens_loop(
                                al_cdr(Fents),
                                RoSet,
                                Dmap,
                                Fmap,
                                xav_a64_scan_xstr_fn(al_nth(4, Fe), 0, al_cdr(al_cdr(Im)), xav_a64_air_fn_bvecs(Afn), Dmap, Xlens)
                            )
                    end
            end
    end.

%% Build `xstr_* -> byte_len` map from AIR-L module `lmod` and `-v2` `imap` evidence (empty map when `lmod` is absent,
%% so literal exemptions fail closed without AIR data).
% -spec xav_a64_build_xstr_lens(list(), any(), xai_str_set()) -> xai_str_int_map().
xav_a64_build_xstr_lens(MirFns, Lmod, RoSet) ->
    case ((Lmod =:= nil orelse Lmod =:= []) orelse
        (not (is_list(Lmod) andalso Lmod =/= [])) orelse
        (not al_pairp(al_cdr(Lmod)))) of
        true -> #{};
        false ->
            {values, Dmap, Fmap} = xav_a64_lmod_data_fns(al_cdr(al_cdr(Lmod)), #{}, #{}),
            case (al_len(Dmap) =:= 0) of
                true -> #{};
                false -> xav_a64_xstr_lens_loop(MirFns, RoSet, Dmap, Fmap, #{})
            end
    end.

%% True when every element of vector `v[i..n)` is a fixnum (`fixnump`).
% local
% -spec xav_a64_fixvec_elems_ok_p(list(), integer(), integer()) -> boolean().
xav_a64_fixvec_elems_ok_p(V, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case (not al_truthy(fixnump(al_at(V, I)))) of
            true -> nil;
            false -> xav_a64_fixvec_elems_ok_p(V, al_wrap((I + 1)), N)
        end
    end.

%% Collect `(values fixvec-data-names air-fn-map)` from verified AIR-L module items `xs`.
% local
% -spec xav_a64_lmod_fixvecs(any(), xai_str_set(), map()) -> {xai_str_set(), map()}.
xav_a64_lmod_fixvecs(Xs, Fv, Fmap) ->
    case (not (is_list(Xs) andalso Xs =/= [])) of
        true -> {values, Fv, Fmap};
        false ->
            It = al_car(Xs),
            case (is_list(It) andalso It =/= []) of
                true ->
                    Tag = xav_air_id(al_car(It)),
                    case ((Tag =:= "data") andalso
                        (xav_list_len(It) >= 4) andalso
                        (xav_air_id(al_nth(2, It)) =:= "vec") andalso
                        al_vecp(al_nth(3, It)) andalso
                        al_truthy(xav_a64_fixvec_elems_ok_p(al_nth(3, It), 0, al_len(al_nth(3, It))))) of
                        true -> xav_a64_lmod_fixvecs(al_cdr(Xs), al_put(Fv, xav_air_id(al_nth(1, It)), true), Fmap);
                        false -> case ((Tag =:= "func") andalso (xav_list_len(It) >= 5)) of
                            true -> xav_a64_lmod_fixvecs(al_cdr(Xs), Fv, al_put(Fmap, xav_air_id(al_nth(1, It)), It));
                            false -> xav_a64_lmod_fixvecs(al_cdr(Xs), Fv, Fmap)
                        end
                    end;
                false -> xav_a64_lmod_fixvecs(al_cdr(Xs), Fv, Fmap)
            end
    end.

%% True when `insts` contains any `(adr-ldr-x _ "xq_*")` literal load.
% local
% -spec xav_a64_insts_has_xq_p(list()) -> boolean().
xav_a64_insts_has_xq_p(Insts) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> nil;
        false -> case (al_pairp(al_car(Insts)) andalso
            (al_car(al_car(Insts)) =:= 'adr-ldr-x') andalso
            is_list(xav_i2(al_car(Insts))) andalso
            al_truthy(xav_amir_user_ns_p(xav_i2(al_car(Insts)), "xq_"))) of
            true -> true;
            false -> xav_a64_insts_has_xq_p(al_cdr(Insts))
        end
    end.

%% Scan `insts` of one MIR function, recording `256` for `"xq_*"` labels proven all-fixnum constant vectors via `imap`
%% (`-1` on any missing/non-fixvec use to fail closed).
% local
% -spec xav_a64_scan_fxv_fn(list(), integer(), list(), list(), xai_str_set(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_scan_fxv_fn(Insts, Idx, Entries, Bvecs, Fv, Acc) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true -> Acc;
        false ->
            Ins = al_car(Insts),
            case ((is_list(Ins) andalso Ins =/= []) andalso
                (al_car(Ins) =:= 'adr-ldr-x') andalso
                is_list(xav_i2(Ins)) andalso
                al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xq_"))) of
                true ->
                    Lbl = xav_i2(Ins),
                    Loc = xav_a64_imap_find(Entries, Idx),
                    Ok = case (is_list(Loc) andalso Loc =/= []) of
                        true ->
                            case al_truthy(fixnump(al_car(Loc))) of
                                true ->
                                    case al_truthy(fixnump(al_cdr(Loc))) of
                                        true ->
                                            case (al_car(Loc) >= 0) of
                                                true ->
                                                    case (al_car(Loc) < al_len(Bvecs)) of
                                                        true ->
                                                            begin
                                                                Iv = al_at(Bvecs, al_car(Loc)),
                                                                case (al_cdr(Loc) >= 0) of
                                                                    true ->
                                                                        case (al_cdr(Loc) < al_len(Iv)) of
                                                                            true ->
                                                                                begin
                                                                                    Dn = xav_a64_air_const_data_nm(al_at(Iv, al_cdr(Loc))),
                                                                                    ((not (Dn =:= "")) andalso maps:is_key(Dn, Fv))
                                                                                end;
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
                    end,
                    Nv = case (not al_truthy(Ok)) of
                        true -> -1;
                        false -> case maps:is_key(Lbl, Acc) of
                            true -> case (maps:get(Lbl, Acc, nil) =:= 256) of
                                true -> 256;
                                false -> -1
                            end;
                            false -> 256
                        end
                    end,
                    xav_a64_scan_fxv_fn(al_cdr(Insts), al_wrap((Idx + 1)), Entries, Bvecs, Fv, al_put(Acc, Lbl, Nv));
                false -> xav_a64_scan_fxv_fn(al_cdr(Insts), al_wrap((Idx + 1)), Entries, Bvecs, Fv, Acc)
            end
    end.

%% Walk `fents` collecting all-fixnum `"xq_*"` quote labels from `-v2` `imap` + `lmod` `(data ... vec #(...))`.
% local
% -spec xav_a64_fxv_loop(list(), xai_str_set(), map(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_fxv_loop(Fents, Fv, Fmap, Acc) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> Acc;
        false ->
            Fe = al_car(Fents),
            case ((not (is_list(Fe) andalso Fe =/= [])) orelse
                (not (xav_list_len(Fe) =:= 7)) orelse
                (not al_pairp(al_nth(4, Fe))) orelse
                (not al_truthy(xav_a64_insts_has_xq_p(al_nth(4, Fe))))) of
                true -> xav_a64_fxv_loop(al_cdr(Fents), Fv, Fmap, Acc);
                false ->
                    Ev = al_nth(6, Fe),
                    Sec = case ((is_list(Ev) andalso Ev =/= []) andalso
                        al_pairp(al_cdr(Ev)) andalso
                        al_pairp(al_cdr(al_cdr(Ev)))) of
                        true ->
                            xav_list_fold(
                                fun(A, X) -> case ((A =:= nil orelse A =:= []) andalso
                                        (is_list(X) andalso X =/= []) andalso
                                        (xav_air_id(al_car(X)) =:= "csp-v1")) of
                                        true -> X;
                                        false -> A
                                    end end,
                                nil,
                                al_cdr(al_cdr(Ev))
                            );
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
                    Afn = case ((is_list(Fnf) andalso Fnf =/= []) andalso
                        (xav_air_id(al_car(Fnf)) =:= "fn") andalso
                        al_pairp(al_cdr(Fnf))) of
                        true -> al_map_get_or(Fmap, xav_air_id(al_nth(1, Fnf)), nil);
                        false -> nil
                    end,
                    case (Afn =:= nil orelse Afn =:= []) of
                        true -> xav_a64_fxv_loop(al_cdr(Fents), Fv, Fmap, Acc);
                        false ->
                            xav_a64_fxv_loop(
                                al_cdr(Fents),
                                Fv,
                                Fmap,
                                xav_a64_scan_fxv_fn(al_nth(4, Fe), 0, al_cdr(al_cdr(Im)), xav_a64_air_fn_bvecs(Afn), Fv, Acc)
                            )
                    end
            end
    end.

%% Merge verified all-fixnum quote vector labels (bit 8 = `256`) into `lf` from `lmod` + `-v2` `imap` (no-op without `lmod`).
% -spec xav_a64_gc_add_fixvecs(list(), any(), xai_str_int_map()) -> xai_str_int_map().
xav_a64_gc_add_fixvecs(MirFns, Lmod, Lf) ->
    case ((Lmod =:= nil orelse Lmod =:= []) orelse
        (not (is_list(Lmod) andalso Lmod =/= [])) orelse
        (not al_pairp(al_cdr(Lmod)))) of
        true -> Lf;
        false ->
            {values, Fv, Fmap} = xav_a64_lmod_fixvecs(al_cdr(al_cdr(Lmod)), #{}, #{}),
            case (al_len(Fv) =:= 0) of
                true -> Lf;
                false ->
                    Found = xav_a64_fxv_loop(MirFns, Fv, Fmap, #{}),
                    al_map_fold(fun(M, K, V) -> case (V =:= 256) of
        true -> al_put(M, K, (al_map_get_or(M, K, 0) bor 256));
        false -> M
    end end, Lf, Found)
            end
    end.

%% Update `sp-off` summary upper bounds `500+d` and `cset` flag-bound `5000` for an `is-ro` function, reading source
%% bounds from pre-write `old-so` and writing into post-delete `new-so`.
% -spec xav_a64_sa_step_ro_ubnd(atom(), list(), list(), integer(), any(), any()) -> any().
xav_a64_sa_step_ro_ubnd(Op, Ins, Imap, I, OldSo, NewSo) ->
    D = case (al_pairp(al_cdr(Ins)) andalso al_truthy(fixnump(xav_i1(Ins)))) of
        true -> xav_i1(Ins);
        false -> -1
    end,
    case ((D < 0) orelse (D >= 30)) of
        true -> NewSo;
        false ->
            case Op of
                movz -> case (xav_i3(Ins) =:= 0) of
                    true ->
                        al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), al_wrap((xav_i2(Ins) + 1)));
                    false -> NewSo
                end;
                'mov-rr' -> Sr = xav_i2(Ins),
                case ((not (OldSo =:= nil orelse OldSo =:= [])) andalso
                    al_truthy(fixnump(Sr)) andalso
                    (Sr >= 0) andalso
                    (Sr < 30) andalso
                    maps:is_key(al_wrap((500 + Sr)), OldSo)) of
                    true ->
                        al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), maps:get(al_wrap((500 + Sr)), OldSo, nil));
                    false -> NewSo
                end;
                AlCase_1 when AlCase_1 =:= 'and-bm'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'add-i' -> Sr_1 = xav_i2(Ins),
                Sub = case ((not (OldSo =:= nil orelse OldSo =:= [])) andalso
                    al_truthy(fixnump(Sr_1)) andalso
                    (Sr_1 >= 0) andalso
                    (Sr_1 < 30)) of
                    true -> al_map_get_or(OldSo, al_wrap((500 + Sr_1)), 0);
                    false -> 0
                end,
                Ub = xav_a64_ubnd_alu_val(Op, Ins, Sub),
                case (Ub > 0) of
                    true ->
                        al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), Ub);
                    false -> NewSo
                end;
                AlCase_2 when AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'ldur-b'; AlCase_2 =:= 'ldr-rb' -> al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), 256);
                AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldr-rh' -> al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), 65536);
                cset -> S1 = al_put(case (NewSo =:= nil orelse NewSo =:= []) of
    true -> #{};
    false -> NewSo
end, al_wrap((500 + D)), 2),
                Cc = xav_i2(Ins),
                case (((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) andalso (I > 0)) of
                    true ->
                        P1 = al_at(Imap, al_wrap((I - 1))),
                        case ((al_car(P1) =:= 'cmp-i') andalso
                            al_truthy(fixnump(xav_i1(P1))) andalso
                            (xav_i1(P1) >= 0) andalso
                            (xav_i1(P1) < 30) andalso
                            (not (xav_i1(P1) =:= D)) andalso
                            al_truthy(fixnump(xav_i2(P1))) andalso
                            (xav_i2(P1) >= 1) andalso
                            (xav_i2(P1) < 4096)) of
                            true -> al_put(al_put(S1, al_wrap((5000 + D)), (al_wrap((xav_i1(P1) bsl 12)) bor xav_i2(P1))), 5030, 1);
                            false -> S1
                        end;
                    false -> S1
                end;
                _ -> NewSo
            end
    end.

%% Refine `sp-off[500+r]` upper bound on the outgoing edge of `bcond` (including `(add-i t r c) (cmp-i t k)` when `r`
%% already has a non-wrapping bound) or `cbz` (via `5000+d`) for an `is-ro` summary function.
% -spec xav_a64_sa_refine_ro_ubnd(list(), list(), integer(), integer(), boolean()) -> list().
xav_a64_sa_refine_ro_ubnd(Sv, Imap, S, I0, Taken) ->
    Ins0 = al_at(Imap, I0),
    Op0 = al_car(Ins0),
    So = al_at(Sv, 15),
    case ((Op0 =:= cbz) andalso
        (not al_truthy(Taken)) andalso
        (not (So =:= nil orelse So =:= [])) andalso
        maps:is_key(al_wrap((5000 + xav_i1(Ins0))), So)) of
        true -> Pv = maps:get(al_wrap((5000 + xav_i1(Ins0))), So, nil),
        Sr = ((Pv bsr 12) band 31),
        K = (Pv band 4095),
        Ov = al_map_get_or(So, al_wrap((500 + Sr)), 0),
        case ((Ov > 0) andalso ((Ov band 2147483647) =< K)) of
            true -> Sv;
            false -> al_put(Sv, 15, al_put(So, al_wrap((500 + Sr)), K))
        end;
        false -> case ((Op0 =:= bcond) andalso (I0 >= al_wrap((S + 1)))) of
            true -> P1 = al_at(Imap, al_wrap((I0 - 1))),
            Cc = xav_i1(Ins0),
            case ((al_car(P1) =:= 'cmp-i') andalso
                al_truthy(fixnump(xav_i1(P1))) andalso
                (xav_i1(P1) >= 0) andalso
                (xav_i1(P1) < 30) andalso
                al_truthy(fixnump(xav_i2(P1)))) of
                true ->
                    R = xav_i1(P1),
                    K_1 = xav_i2(P1),
                    Nb = case ((not al_truthy(Taken)) andalso
                        ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) andalso
                        (K_1 >= 1)) of
                        true -> K_1;
                        false -> case ((not al_truthy(Taken)) andalso ((Cc =:= "hi") orelse (Cc =:= "a")) andalso (K_1 >= 0)) of
                            true -> al_wrap((K_1 + 1));
                            false -> case (al_truthy(Taken) andalso
                                ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) andalso
                                (K_1 >= 1)) of
                                true -> K_1;
                                false -> case (al_truthy(Taken) andalso ((Cc =:= "ls") orelse (Cc =:= "be")) andalso (K_1 >= 0)) of
                                    true -> al_wrap((K_1 + 1));
                                    false -> 0
                                end
                            end
                        end
                    end,
                    case (Nb =< 0) of
                        true -> Sv;
                        false ->
                            Ov_1 = case (So =:= nil orelse So =:= []) of
                                true -> 0;
                                false -> al_map_get_or(So, al_wrap((500 + R)), 0)
                            end,
                            So1 = case ((Ov_1 > 0) andalso ((Ov_1 band 2147483647) =< Nb)) of
                                true -> So;
                                false ->
                                    al_put(case (So =:= nil orelse So =:= []) of
    true -> #{};
    false -> So
end, al_wrap((500 + R)), Nb)
                            end,
                            So2 = case (I0 >= al_wrap((S + 2))) of
                                true ->
                                    P2 = al_at(Imap, al_wrap((I0 - 2))),
                                    case ((al_car(P2) =:= 'add-i') andalso
                                        (xav_i1(P2) =:= R) andalso
                                        al_truthy(fixnump(xav_i2(P2))) andalso
                                        (xav_i2(P2) >= 0) andalso
                                        (xav_i2(P2) < 30) andalso
                                        (not (xav_i2(P2) =:= R)) andalso
                                        al_truthy(fixnump(xav_i3(P2))) andalso
                                        (xav_i3(P2) >= 1) andalso
                                        (xav_i3(P2) < Nb)) of
                                        true ->
                                            Sr_1 = xav_i2(P2),
                                            C = xav_i3(P2),
                                            Sub = case (So =:= nil orelse So =:= []) of
                                                true -> 0;
                                                false -> (al_map_get_or(So, al_wrap((500 + Sr_1)), 0) band 2147483647)
                                            end,
                                            Nb2 = al_wrap((Nb - C)),
                                            case ((Sub > 0) andalso (Nb2 < Sub)) of
                                                true -> al_put(So1, al_wrap((500 + Sr_1)), Nb2);
                                                false -> So1
                                            end;
                                        false -> So1
                                    end;
                                false -> So1
                            end,
                            case (So2 =:= So) of
                                true -> Sv;
                                false -> al_put(Sv, 15, So2)
                            end
                    end;
                false -> Sv
            end;
            false -> Sv
        end
    end.

%% Update `sp-off` across a store instruction `ins`: drop overwritten `x29` alias slots and `4000+off` markers across any
%% overlapping store (via `x29`, `sp`, known alias, or unknown frame alias), and track/invalidate key `380` and `4000+off`.
% -spec xav_a64_sa_spoff_store(atom(), list(), integer(), any(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), integer()) -> any().
xav_a64_sa_spoff_store(Op, Ins, SpRel, SpOff, Spm, Tcm, P0, P1, P2, P3, P4, P5) ->
    So1a = case (SpOff =:= nil orelse SpOff =:= []) of
        true -> nil;
        false ->
            {values, IsSt, B, Lo, Hi} = xav_a64_store_span(Ins),
            case (not al_truthy(IsSt)) of
                true -> SpOff;
                false -> case (B =:= 29) of
                    true -> xav_a64_spoff_inval_slot(SpOff, Lo, Hi, nil);
                    false -> case ((B =:= 31) andalso (SpRel =< 0)) of
                        true -> xav_a64_spoff_inval_slot(SpOff, al_wrap((SpRel + Lo)), al_wrap((SpRel + Hi)), nil);
                        false -> case ((B >= 0) andalso (B < 30) andalso maps:is_key(B, SpOff)) of
                            true -> Xo = maps:get(B, SpOff, nil),
                            xav_a64_spoff_inval_slot(SpOff, al_wrap((Xo + Lo)), al_wrap((Xo + Hi)), nil);
                            false -> case ((B =:= 31) orelse ((B >= 0) andalso (B < 30) andalso (not ((Spm band xav_bit(B)) =:= 0)))) of
                                true -> xav_a64_spoff_inval_slot(SpOff, 0, 0, true);
                                false -> SpOff
                            end
                        end
                    end
                end
            end
    end,
    So1b = case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
        (xav_i2(Ins) =:= 29) andalso
        (xav_i3(Ins) < 0) andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        al_truthy(xav_a64_tcm_nt5_p(Tcm, xav_i1(Ins))) andalso
        (not ((xav_a64_p_get(xav_i1(Ins), P0, P1, P2, P3, P4, P5) band 1024) =:= 0))) of
        true -> al_put(case (So1a =:= nil orelse So1a =:= []) of
    true -> #{};
    false -> So1a
end, 380, xav_i3(Ins));
        false -> case ((Op =:= 'stp-off') andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (xav_i4(Ins) < 0)) of
            true -> xav_a64_sa_generic_spoff(Op, Ins, So1a, Tcm, P0, P1, P2, P3, P4, P5);
            false -> case ((not (So1a =:= nil orelse So1a =:= [])) andalso
                maps:is_key(380, So1a) andalso
                al_truthy(begin
                    {values, IsSt_1, B_1, Lo_1, Hi_1} = xav_a64_store_span(Ins),
                    case al_truthy(IsSt_1) of
                        true ->
                            ((B_1 =:= 29) andalso
                                (Lo_1 < al_wrap((maps:get(380, So1a, nil) + 8))) andalso
                                (Hi_1 > maps:get(380, So1a, nil)));
                        false -> nil
                    end
                end)) of
                true -> maps:remove(380, So1a);
                false -> So1a
            end
        end
    end,
    case (((Op =:= 'stur-x') orelse (Op =:= 'str-x')) andalso
        (xav_i2(Ins) =:= 29) andalso
        (xav_i3(Ins) < 0) andalso
        (xav_i3(Ins) >= -1000) andalso
        al_truthy(fixnump(xav_i1(Ins))) andalso
        (not (SpOff =:= nil orelse SpOff =:= []))) of
        true -> K = al_wrap((4000 + xav_i3(Ins))),
        V = al_map_get_or(SpOff, al_wrap((300 + xav_i1(Ins))), 0),
        case al_truthy(xav_a64_ro_mark_p(V)) of
            true -> al_put(al_put(case (So1b =:= nil orelse So1b =:= []) of
    true -> #{};
    false -> So1b
end, K, V), 4000, 1);
            false -> case ((not (So1b =:= nil orelse So1b =:= [])) andalso maps:is_key(K, So1b)) of
                true -> maps:remove(K, So1b);
                false -> So1b
            end
        end;
        false -> case ((Op =:= 'stp-off') andalso
            (xav_i3(Ins) =:= 29) andalso
            al_truthy(fixnump(xav_i4(Ins))) andalso
            (xav_i4(Ins) < 0) andalso
            (xav_i4(Ins) >= -125) andalso
            (not (SpOff =:= nil orelse SpOff =:= []))) of
            true -> O1 = al_wrap((8 * xav_i4(Ins))),
            O2 = al_wrap((O1 + 8)),
            K1 = al_wrap((4000 + O1)),
            K2 = al_wrap((4000 + O2)),
            R1 = xav_i1(Ins),
            R2 = xav_i2(Ins),
            V1 = case al_truthy(fixnump(R1)) of
                true -> al_map_get_or(SpOff, al_wrap((300 + R1)), 0);
                false -> 0
            end,
            V2 = case al_truthy(fixnump(R2)) of
                true -> al_map_get_or(SpOff, al_wrap((300 + R2)), 0);
                false -> 0
            end,
            S1 = case al_truthy(xav_a64_ro_mark_p(V1)) of
                true -> al_put(al_put(case (So1b =:= nil orelse So1b =:= []) of
    true -> #{};
    false -> So1b
end, K1, V1), 4000, 1);
                false -> case ((not (So1b =:= nil orelse So1b =:= [])) andalso maps:is_key(K1, So1b)) of
                    true -> maps:remove(K1, So1b);
                    false -> So1b
                end
            end,
            case al_truthy(xav_a64_ro_mark_p(V2)) of
                true -> al_put(al_put(case (S1 =:= nil orelse S1 =:= []) of
    true -> #{};
    false -> S1
end, K2, V2), 4000, 1);
                false -> case ((not (S1 =:= nil orelse S1 =:= [])) andalso maps:is_key(K2, S1)) of
                    true -> maps:remove(K2, S1);
                    false -> S1
                end
            end;
            false -> So1b
        end
    end.

%% Push unvisited names `ns` present in `cfgm` onto FIFO tail `qb` and `seen`.
% local
% -spec xav_a64_sa_bfs_enq(list(), map(), list(), xai_str_set()) -> {list(), xai_str_set()}.
xav_a64_sa_bfs_enq(Ns, Cfgm, Qb, Seen) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> {values, Qb, Seen};
        false ->
            C = al_car(Ns),
            case ((not is_list(C)) orelse maps:is_key(C, Seen) orelse (not maps:is_key(C, Cfgm))) of
                true -> xav_a64_sa_bfs_enq(al_cdr(Ns), Cfgm, Qb, Seen);
                false -> xav_a64_sa_bfs_enq(al_cdr(Ns), Cfgm, al_cons(C, Qb), al_put(Seen, C, true))
            end
    end.

%% Upward call-graph BFS computing every function that can generate or transitively return static-label taint (`can-gen`),
%% propagating through `icall-ls` once any `ataken` closure (or external closure) can generate taint.
% local
% -spec xav_a64_sa_cangen_bfs(list(), list(), map(), map(), map(), list(), boolean(), xai_str_set()) -> xai_str_set().
xav_a64_sa_cangen_bfs(Qf, Qb, Callers, Cfgm, Ataken, IcallLs, IcDone, Seen) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> Seen;
        false -> case (Qf =:= nil orelse Qf =:= []) of
            true -> xav_a64_sa_cangen_bfs(lists:reverse(Qb), nil, Callers, Cfgm, Ataken, IcallLs, IcDone, Seen);
            false -> U = al_car(Qf),
            Trig = ((not al_truthy(IcDone)) andalso ((al_len(Ataken) =:= 0) orelse maps:is_key(U, Ataken))),
            {values, Qb1, S1} = xav_a64_sa_bfs_enq(al_map_get_or(Callers, U, nil), Cfgm, Qb, Seen),
            {values, Qb2, S2} = case (al_truthy(Trig) andalso (is_list(IcallLs) andalso IcallLs =/= [])) of
                true -> xav_a64_sa_bfs_enq(IcallLs, Cfgm, Qb1, S1);
                false -> {values, Qb1, S1}
            end,
            xav_a64_sa_cangen_bfs(
                al_cdr(Qf),
                Qb2,
                Callers,
                Cfgm,
                Ataken,
                IcallLs,
                case IcDone of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Trig end,
                S2
            )
        end
    end.

%% Downward call-graph BFS from `can-gen` computing every function reachable from a taint generator (`can-gen U can-recv`),
%% including all `ataken` closures when an indirect call site is reachable.
% local
% -spec xav_a64_sa_need_bfs(list(), list(), map(), xai_str_set(), list(), boolean(), xai_str_set()) -> xai_str_set().
xav_a64_sa_need_bfs(Qf, Qb, Cfgm, Icalls, AtLs, AtDone, Seen) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> Seen;
        false -> case (Qf =:= nil orelse Qf =:= []) of
            true -> xav_a64_sa_need_bfs(lists:reverse(Qb), nil, Cfgm, Icalls, AtLs, AtDone, Seen);
            false -> U = al_car(Qf),
            Cfg = al_map_get_or(Cfgm, U, nil),
            Trig = ((not al_truthy(AtDone)) andalso maps:is_key(U, Icalls)),
            {values, Qb1, S1} = case (is_list(Cfg) andalso Cfg =/= []) of
                true -> xav_a64_sa_bfs_enq(al_nth(6, Cfg), Cfgm, Qb, Seen);
                false -> {values, Qb, Seen}
            end,
            {values, Qb2, S2} = case (al_truthy(Trig) andalso (is_list(AtLs) andalso AtLs =/= [])) of
                true -> xav_a64_sa_bfs_enq(AtLs, Cfgm, Qb1, S1);
                false -> {values, Qb1, S1}
            end,
            xav_a64_sa_need_bfs(
                al_cdr(Qf),
                Qb2,
                Cfgm,
                Icalls,
                AtLs,
                case AtDone of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> Trig end,
                S2
            )
        end
    end.

%% Filter callee-first `order` to only functions that can generate or receive static-label taint (`can-gen U can-recv`),
%% returning `(values pruned-order need-set)`.
% -spec xav_a64_sa_prune_order(list(), list(), map(), map(), xai_str_set(), list(), map(), boolean()) -> {list(), xai_str_set()}.
xav_a64_sa_prune_order(Order, AdrFns, Callers, Cfgm, Icalls, IcallLs, Ataken, ExtClo) ->
    Seeds0 = case al_truthy(ExtClo) of
        true -> (IcallLs ++ AdrFns);
        false -> AdrFns
    end,
    Cg0 = xav_list_fold(fun(M, Nm) -> al_put(M, Nm, true) end, #{}, Seeds0),
    Cangen = xav_a64_sa_cangen_bfs(maps:keys(Cg0), nil, Callers, Cfgm, Ataken, IcallLs, ExtClo, Cg0),
    Need = xav_a64_sa_need_bfs(maps:keys(Cangen), nil, Cfgm, Icalls, maps:keys(Ataken), nil, Cangen),
    {values, lists:reverse(xav_list_fold(
    fun(Acc, Nm_1) -> case maps:is_key(Nm_1, Need) of
            true -> al_cons(Nm_1, Acc);
            false -> Acc
        end end,
    nil,
    Order
)), Need}.

%% Extract exact 48-bit constant materialized into register `rc` immediately before `imap[cmp-i]` (`movz` or `movz`+`movk`),
%% or `-281474976710657` if absent.
% -spec xav_a64_sa_imm_before(list(), integer(), integer(), integer()) -> integer().
xav_a64_sa_imm_before(Imap, S, CmpI, Rc) ->
    case (CmpI =< S) of
        true -> -281474976710657;
        false ->
            P1 = al_at(Imap, al_wrap((CmpI - 1))),
            case ((al_car(P1) =:= movz) andalso (xav_i1(P1) =:= Rc) andalso (xav_i3(P1) =< 2)) of
                true -> al_wrap((xav_i2(P1) bsl (al_wrap((xav_i3(P1) * 16)) band 63)));
                false -> case ((al_car(P1) =:= movk) andalso
                    (xav_i1(P1) =:= Rc) andalso
                    (xav_i3(P1) =< 2) andalso
                    (CmpI >= al_wrap((S + 2)))) of
                    true -> P2 = al_at(Imap, al_wrap((CmpI - 2))),
                    case ((al_car(P2) =:= movz) andalso (xav_i1(P2) =:= Rc) andalso (xav_i3(P2) =< 2)) of
                        true ->
                            Lo = al_wrap((xav_i2(P2) bsl (al_wrap((xav_i3(P2) * 16)) band 63))),
                            Hw = xav_i3(P1),
                            ((Lo band (al_wrap((65535 bsl (al_wrap((Hw * 16)) band 63))) bxor 281474976710655)) bor al_wrap((xav_i2(P1) bsl (al_wrap((Hw * 16)) band 63))));
                        false -> -281474976710657
                    end;
                    false -> -281474976710657
                end
            end
    end.

%% Extract the 8-bit union of input bits `0..7` that reached any return lane, TC-out, or store sink in summary `sv`.
% -spec xav_a64_sa_sum_used8(list()) -> integer().
xav_a64_sa_sum_used8(Sv) ->
    G0 = al_at(Sv, 1),
    G1 = al_at(Sv, 2),
    F0 = al_at(Sv, 3),
    F1 = al_at(Sv, 4),
    M = al_at(Sv, 5),
    U = ((M band 255) bor (((M bsr 10) band 255) bor ((M bsr 20) band 255))),
    U1 = (U bor ((G0 band 255) bor (((G0 bsr 10) band 255) bor (((G0 bsr 20) band 255) bor ((G0 bsr 30) band 255))))),
    U2 = (U1 bor ((G1 band 255) bor (((G1 bsr 10) band 255) bor (((G1 bsr 20) band 255) bor ((G1 bsr 30) band 255))))),
    U3 = (U2 bor ((F0 band 255) bor (((F0 bsr 10) band 255) bor (((F0 bsr 20) band 255) bor ((F0 bsr 30) band 255))))),
    (U3 bor ((F1 band 255) bor (((F1 bsr 10) band 255) bor (((F1 bsr 20) band 255) bor ((F1 bsr 30) band 255))))).

%% Exact equality of two 8-element function summaries.
% -spec xav_a64_sa_sum_eq_p(list(), list()) -> boolean().
xav_a64_sa_sum_eq_p(A, B) ->
    ((al_at(A, 0) =:= al_at(B, 0)) andalso
        (al_at(A, 1) =:= al_at(B, 1)) andalso
        (al_at(A, 2) =:= al_at(B, 2)) andalso
        (al_at(A, 3) =:= al_at(B, 3)) andalso
        (al_at(A, 4) =:= al_at(B, 4)) andalso
        (al_at(A, 5) =:= al_at(B, 5)) andalso
        (al_at(A, 6) =:= al_at(B, 6)) andalso
        (al_at(A, 7) =:= al_at(B, 7))).

%% True when an 8-element function summary is completely empty (all provenance & TC-read words zero).
% -spec xav_a64_sa_sum_zero_p(list()) -> boolean().
xav_a64_sa_sum_zero_p(S) ->
    ((al_at(S, 0) =:= 0) andalso
        (al_at(S, 1) =:= 0) andalso
        (al_at(S, 2) =:= 0) andalso
        (al_at(S, 3) =:= 0) andalso
        (al_at(S, 4) =:= 0) andalso
        (al_at(S, 5) =:= 0) andalso
        (al_at(S, 7) =:= 0)).

%% Enqueue callers `cs` not yet in `fpfns` onto FIFO tail `qb`.
% local
% -spec xav_a64_sa_fp_enq(list(), list(), xai_str_set()) -> {list(), xai_str_set()}.
xav_a64_sa_fp_enq(Cs, Qb, Fpfns) ->
    case (Cs =:= nil orelse Cs =:= []) of
        true -> {values, Qb, Fpfns};
        false ->
            C = al_car(Cs),
            case maps:is_key(C, Fpfns) of
                true -> xav_a64_sa_fp_enq(al_cdr(Cs), Qb, Fpfns);
                false -> xav_a64_sa_fp_enq(al_cdr(Cs), al_cons(C, Qb), al_put(Fpfns, C, true))
            end
    end.

%% Transitive backward BFS along `callers` expanding `fpfns` to every function that directly or transitively touches FP.
% -spec xav_a64_sa_fp_bfs(list(), list(), map(), xai_str_set()) -> xai_str_set().
xav_a64_sa_fp_bfs(Qf, Qb, Callers, Fpfns) ->
    case ((Qf =:= nil orelse Qf =:= []) andalso (Qb =:= nil orelse Qb =:= [])) of
        true -> Fpfns;
        false -> case (Qf =:= nil orelse Qf =:= []) of
            true -> xav_a64_sa_fp_bfs(lists:reverse(Qb), nil, Callers, Fpfns);
            false -> {values, Qb1, Fp1} = xav_a64_sa_fp_enq(al_map_get_or(Callers, al_car(Qf), nil), Qb, Fpfns),
            xav_a64_sa_fp_bfs(al_cdr(Qf), Qb1, Callers, Fp1)
        end
    end.

%% Enqueue every name in `ns` that is in `cfgm` and not yet in `inq` onto FIFO tail `qb`.
% -spec xav_a64_sa_wl_enq(list(), map(), list(), xai_str_set()) -> {list(), xai_str_set()}.
xav_a64_sa_wl_enq(Ns, Cfgm, Qb, Inq) ->
    case (Ns =:= nil orelse Ns =:= []) of
        true -> {values, Qb, Inq};
        false ->
            C = al_car(Ns),
            case (maps:is_key(C, Inq) orelse (not maps:is_key(C, Cfgm))) of
                true -> xav_a64_sa_wl_enq(al_cdr(Ns), Cfgm, Qb, Inq);
                false -> xav_a64_sa_wl_enq(al_cdr(Ns), Cfgm, al_cons(C, Qb), al_put(Inq, C, true))
            end
    end.

%% True when `xav-a64-step-mv-flags` must run for `ins` given `f0b`, `is-call`, and `ctx`.
% -spec xav_a64_mv_flags_active_p(any(), list(), integer(), boolean(), list()) -> boolean().
xav_a64_mv_flags_active_p(Op, Ins, F0b, IsCall, Ctx) ->
    case (not ((F0b band 65536) =:= 0)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case case al_truthy(al_at(Ctx, 7)) of
                true ->
                    case IsCall of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso (xav_i2(Ins) =:= 28))
                    end;
                false -> nil
            end of
                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                _ ->
                    case al_truthy(al_at(Ctx, 8)) of
                        true ->
                            case IsCall of
                                AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                _ ->
                                    ((Op =:= 'ldp-post') orelse
                                        (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso (xav_i2(Ins) =:= 28)) orelse
                                        (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) andalso
                                            (xav_i2(Ins) =:= 29) andalso
                                            (xav_i3(Ins) =:= 0)) orelse
                                        (((F0b bsr 10) band 31) < 30))
                            end;
                        false -> nil
                    end
            end
    end.

%% True when a key `k` of word map `m` with a bit of `bit` set overlaps the byte span `[lo, hi)` (an unordered map-fold).
% -spec xav_a64_word_bit_overlap_p(xai_int_int_map(), integer(), integer(), integer()) -> boolean().
xav_a64_word_bit_overlap_p(M, Lo, Hi, Bit) ->
    case (al_len(M) > 0) of
        true ->
            al_map_fold(fun(Acc, K, V) -> case Acc of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ((K < Hi) andalso (al_wrap((K + 8)) > Lo) andalso (not ((V band Bit) =:= 0)))
    end end, nil, M);
        false -> nil
    end.

%% Return the byte width read by GPR or FP/SIMD load `op` (a pair counts both registers), or 0 for any other op.
% -spec xav_a64_load_width(any()) -> integer().
xav_a64_load_width(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rd' -> 8;
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'ldur-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldursw-x'; AlCase_2 =:= 'ldar-w'; AlCase_2 =:= 'ldaxr-w'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'ldur-s'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rs' -> 4;
        AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'ldur-h'; AlCase_3 =:= 'ldrsh-x'; AlCase_3 =:= 'ldursh-x'; AlCase_3 =:= 'ldar-h'; AlCase_3 =:= 'ldaxr-h'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'ldrsh-rx' -> 2;
        AlCase_4 when AlCase_4 =:= 'ldr-b'; AlCase_4 =:= 'ldur-b'; AlCase_4 =:= 'ldrsb-x'; AlCase_4 =:= 'ldursb-x'; AlCase_4 =:= 'ldar-b'; AlCase_4 =:= 'ldaxr-b'; AlCase_4 =:= 'ldr-rb'; AlCase_4 =:= 'ldrsb-rx' -> 1;
        AlCase_5 when AlCase_5 =:= 'ldr-q'; AlCase_5 =:= 'ldur-q'; AlCase_5 =:= 'ldr-rq'; AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'ldp-post'; AlCase_5 =:= 'ldp-d-off' -> 16;
        'ldp-q-off' -> 32;
        _ -> 0
    end.

%% Return the immediate byte offset of a non-register-offset load `ins` (0 for `ldar`/`ldaxr`/`ldp-post`).
% -spec xav_a64_load_off(list()) -> integer().
xav_a64_load_off(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'ldp-d-off' -> al_wrap((8 * xav_i4(Ins)));
        'ldp-q-off' -> al_wrap((16 * xav_i4(Ins)));
        AlCase_2 when AlCase_2 =:= 'ldp-post'; AlCase_2 =:= 'ldar-x'; AlCase_2 =:= 'ldar-w'; AlCase_2 =:= 'ldar-h'; AlCase_2 =:= 'ldar-b'; AlCase_2 =:= 'ldaxr-x'; AlCase_2 =:= 'ldaxr-w'; AlCase_2 =:= 'ldaxr-h'; AlCase_2 =:= 'ldaxr-b' -> 0;
        _ -> xav_i3(Ins)
    end.

%% Marker value in `consts` (slot 13) of a register holding a local code label address from `adr-lbl` (a catch
%% handler); a far-negative fixnum, so arithmetic with it never yields an accepted offset or size.
% -spec xav_a64_code_lbl_mark() -> integer().
xav_a64_code_lbl_mark() ->
    -1152921504606846975.

%% True when register rt may be stored into catch record field f (byte offset): 0 the previous catch top (catch-top
%% provenance), 8 the frame pointer x29, 16 a stack pointer, 24 a local code label (the handler).
% -spec xav_a64_crec_field_ok_p(integer(), integer(), list()) -> boolean().
xav_a64_crec_field_ok_p(Rt, F, St) ->
    case (F =:= 0) of
        true -> ((Rt < 31) andalso (not ((al_at(St, 17) band xav_bit(Rt)) =:= 0)));
        false -> case (F =:= 8) of
            true -> (Rt =:= 29);
            false -> case (F =:= 16) of
                true -> maps:is_key(Rt, al_at(St, 15));
                false -> case (F =:= 24) of
                    true -> (maps:is_key(Rt, al_at(St, 13)) andalso
                        (maps:get(Rt, al_at(St, 13), nil) =:= xav_a64_code_lbl_mark()));
                    false -> nil
                end
            end
        end
    end.

%% True when store ins writes catch record fields from field offset f only with verified values: one `str-x` field,
%% or an `stp-off` pair ({previous top, x29} at field 0 or {sp, handler} at field 16).
% -spec xav_a64_crec_store_ok_p(list(), integer(), list()) -> boolean().
xav_a64_crec_store_ok_p(Ins, F, St) ->
    case (al_car(Ins) =:= 'str-x') of
        true -> xav_a64_crec_field_ok_p(xav_i1(Ins), F, St);
        false -> case (al_car(Ins) =:= 'stp-off') of
            true -> case case (F =:= 0) of
                true ->
                    case al_truthy(xav_a64_crec_field_ok_p(xav_i1(Ins), 0, St)) of
                        true ->
                            xav_a64_crec_field_ok_p(xav_i2(Ins), 8, St);
                        false -> nil
                    end;
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case (F =:= 16) of
                        true ->
                            case al_truthy(xav_a64_crec_field_ok_p(xav_i1(Ins), 16, St)) of
                                true ->
                                    xav_a64_crec_field_ok_p(xav_i2(Ins), 24, St);
                                false -> nil
                            end;
                        false -> nil
                    end
            end;
            false -> nil
        end
    end.

%% True when a store to the catch top [x28 + 208] installs a verified catch record, restores a previous catch top or
%% installs the TC initial catch frame (x28 + 8704).
% -spec xav_a64_catch_top_src_ok_p(list(), list()) -> boolean().
xav_a64_catch_top_src_ok_p(Ins, St) ->
    Rt = xav_i1(Ins),
    ((al_car(Ins) =:= 'str-x') andalso
        (Rt < 31) andalso
        ((not (((al_at(St, 17) bor al_at(St, 19)) band xav_bit(Rt)) =:= 0)) orelse
            (maps:is_key(Rt, al_at(St, 14)) andalso (maps:get(Rt, al_at(St, 14), nil) =:= 8704)))).

%% True when storing GPR `rt` to the catch top would install a new record (a verified record or the TC initial catch
%% frame), as opposed to restoring a previous catch top.
% -spec xav_a64_crec_install_src_p(integer(), list()) -> boolean().
xav_a64_crec_install_src_p(Rt, St) ->
    ((Rt < 31) andalso
        ((not ((al_at(St, 19) band xav_bit(Rt)) =:= 0)) orelse
            (maps:is_key(Rt, al_at(St, 14)) andalso (maps:get(Rt, al_at(St, 14), nil) =:= 8704)))).

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_pairp([_ | _]) -> true;
al_pairp(_) -> false.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

al_vecp({al_vec, _}) -> true;
al_vecp(_) -> false.

