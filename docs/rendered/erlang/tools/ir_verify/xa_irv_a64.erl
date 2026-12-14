% [Alien pure view (erlang) | 135 fns, 0 structs | 4 effectful]
-module(alien_mod).
-export([xav_a64_priv_op_p/1, xav_a64_check_inst_op/6, xav_a64_local_lbl_p/1, xav_a64_trap_lbl_p/1, xav_a64_target_policy_err/5, xav_a64_fp_dest_mask/1, xav_a64_verify_form_rt/2, xav_a64_verify_air_file_rt/2, xav_a64_verify_lisp_rt/6, xav_a64_verify_s_lisp_rt/5, xav_a64_run_file_mode/3]).

%% Return true when `x` is a fixnum integer (not a float or BigInt).
% local
% -spec xav_a64_fx_p(any()) -> boolean().
xav_a64_fx_p(X) ->
    fixnump(X).

%% Return true when `r` is a valid AArch64 register index in `0..31`.
% local
% -spec xav_a64_reg31_p(any()) -> boolean().
xav_a64_reg31_p(R) ->
    case al_truthy(fixnump(R)) of true -> ((R >= 0) andalso (R =< 31)); false -> nil end.

%% Return true when `r` is a valid non-SP/XZR GPR index in `0..30`.
% local
% -spec xav_a64_gpr30_p(any()) -> boolean().
xav_a64_gpr30_p(R) ->
    case al_truthy(fixnump(R)) of true -> ((R >= 0) andalso (R =< 30)); false -> nil end.

%% Return true when `cc` is a valid ARMv8 condition code string.
% local
% -spec xav_a64_cc_p(any()) -> boolean().
xav_a64_cc_p(Cc) ->
    (is_list(Cc) andalso
        ((Cc =:= "eq") orelse
            (Cc =:= "e") orelse
            (Cc =:= "ne") orelse
            (Cc =:= "cs") orelse
            (Cc =:= "hs") orelse
            (Cc =:= "ae") orelse
            (Cc =:= "cc") orelse
            (Cc =:= "lo") orelse
            (Cc =:= "b") orelse
            (Cc =:= "mi") orelse
            (Cc =:= "s") orelse
            (Cc =:= "pl") orelse
            (Cc =:= "ns") orelse
            (Cc =:= "vs") orelse
            (Cc =:= "o") orelse
            (Cc =:= "vc") orelse
            (Cc =:= "no") orelse
            (Cc =:= "hi") orelse
            (Cc =:= "a") orelse
            (Cc =:= "ls") orelse
            (Cc =:= "be") orelse
            (Cc =:= "ge") orelse
            (Cc =:= "lt") orelse
            (Cc =:= "l") orelse
            (Cc =:= "gt") orelse
            (Cc =:= "g") orelse
            (Cc =:= "le") orelse
            (Cc =:= "al"))).

%% Return true when `op` is a forbidden privileged, exception, system-register, PAC/BTI, or cache-maintenance mnemonic.
% -spec xav_a64_priv_op_p(any()) -> boolean().
xav_a64_priv_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= svc; AlCase_1 =:= hvc; AlCase_1 =:= smc; AlCase_1 =:= eret; AlCase_1 =:= wfi; AlCase_1 =:= msr; AlCase_1 =:= mrs; AlCase_1 =:= 'msr-tpidr'; AlCase_1 =:= 'mrs-tpidr'; AlCase_1 =:= 'mrs-ctr-el0'; AlCase_1 =:= 'mrs-cntvct'; AlCase_1 =:= 'mrs-sysreg'; AlCase_1 =:= 'msr-sysreg'; AlCase_1 =:= 'dc-cvau'; AlCase_1 =:= 'dc-zva'; AlCase_1 =:= 'dc-civac'; AlCase_1 =:= 'dc-cvac'; AlCase_1 =:= 'dc-ivac'; AlCase_1 =:= 'ic-ivau'; AlCase_1 =:= 'ic-iallu'; AlCase_1 =:= sys; AlCase_1 =:= sysl; AlCase_1 =:= at; AlCase_1 =:= tlbi; AlCase_1 =:= 'tlbi-aside1is'; AlCase_1 =:= 'tlbi-vae1is'; AlCase_1 =:= 'msr-daifset'; AlCase_1 =:= 'msr-daifclr'; AlCase_1 =:= paciasp; AlCase_1 =:= autiasp; AlCase_1 =:= pacibsp; AlCase_1 =:= autibsp; AlCase_1 =:= pacia; AlCase_1 =:= autia; AlCase_1 =:= pacib; AlCase_1 =:= autib; AlCase_1 =:= bti; AlCase_1 =:= retaa; AlCase_1 =:= retab; AlCase_1 =:= braa; AlCase_1 =:= brab; AlCase_1 =:= blraa; AlCase_1 =:= blrab; AlCase_1 =:= xpaclri -> true;
        _ -> nil
    end.

%% Return true when `arr` is an encodable NEON arrangement for vector opcode `op`.
% local
% -spec xav_a64_v_arr_p(any(), any()) -> boolean().
xav_a64_v_arr_p(Op, Arr) ->
    case Op of
        'v-fmls' -> ((Arr =:= s4) orelse (Arr =:= d2));
        AlCase_1 when AlCase_1 =:= 'v-fadd'; AlCase_1 =:= 'v-fsub'; AlCase_1 =:= 'v-fmul'; AlCase_1 =:= 'v-fdiv'; AlCase_1 =:= 'v-fsqrt'; AlCase_1 =:= 'v-fmla'; AlCase_1 =:= 'v-fcmeq'; AlCase_1 =:= 'v-fcmgt' -> ((Arr =:= s2) orelse (Arr =:= s4) orelse (Arr =:= d2));
        AlCase_2 when AlCase_2 =:= 'v-mul'; AlCase_2 =:= 'v-mla'; AlCase_2 =:= 'v-smin'; AlCase_2 =:= 'v-smax' -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4));
        AlCase_3 when AlCase_3 =:= 'v-addv'; AlCase_3 =:= 'v-sminv'; AlCase_3 =:= 'v-smaxv' -> ((Arr =:= b8) orelse (Arr =:= b16) orelse (Arr =:= h4) orelse (Arr =:= h8) orelse (Arr =:= s4));
        AlCase_4 when AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-eor'; AlCase_4 =:= 'v-bsl' -> ((Arr =:= b8) orelse (Arr =:= b16));
        _ -> ((Arr =:= b8) orelse
            (Arr =:= b16) orelse
            (Arr =:= h4) orelse
            (Arr =:= h8) orelse
            (Arr =:= s2) orelse
            (Arr =:= s4) orelse
            (Arr =:= d2))
    end.

%% Return the element bit-width for a NEON arrangement symbol, or 0 if invalid.
% local
% -spec xav_a64_v_ebits(any()) -> integer().
xav_a64_v_ebits(Arr) ->
    case Arr of
        AlCase_1 when AlCase_1 =:= b8; AlCase_1 =:= b16 -> 8;
        AlCase_2 when AlCase_2 =:= h4; AlCase_2 =:= h8 -> 16;
        AlCase_3 when AlCase_3 =:= s2; AlCase_3 =:= s4 -> 32;
        d2 -> 64;
        _ -> 0
    end.

%% Return true when `idx` is a valid lane index for `ebits`-bit elements inside a 128-bit NEON register.
% local
% -spec xav_a64_v_lane_p(integer(), any()) -> boolean().
xav_a64_v_lane_p(Ebits, Idx) ->
    case al_truthy(fixnump(Idx)) of
        true ->
            ((Idx >= 0) andalso
                (Idx =< case Ebits of
                    8 -> 15;
                    16 -> 7;
                    32 -> 3;
                    64 -> 1;
                    _ -> -1
                end));
        false -> nil
    end.

%% Return scaled byte alignment for a scaled AArch64 load/store mnemonic.
% local
% -spec xav_a64_mem_scale(any()) -> integer().
xav_a64_mem_scale(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'ldr-d'; AlCase_1 =:= 'str-d' -> 8;
        AlCase_2 when AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'str-s' -> 4;
        AlCase_3 when AlCase_3 =:= 'ldr-h'; AlCase_3 =:= 'str-h'; AlCase_3 =:= 'ldrsh-x' -> 2;
        AlCase_4 when AlCase_4 =:= 'ldr-q'; AlCase_4 =:= 'str-q' -> 16;
        _ -> 1
    end.

%% Validate operands for AArch64 instruction group 1 (ALU, bitfield, select, scalar/vector memory).
% local
% -spec xav_a64_chk_inst_g1(list(), string(), integer(), any()) -> string().
xav_a64_chk_inst_g1(Ins, FnName, Idx, Op) ->
    N = xav_list_len(Ins),
    case Op of
        lbl -> L = xav_i1(Ins),
        case (not ((N =:= 2) andalso (not (L =:= nil orelse L =:= [])))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid lbl");
            false -> case al_truthy(fixnump(L)) of
                true -> "";
                false -> case (not is_list(L)) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid lbl");
                    false -> case ((L =:= FnName) andalso ((Idx =:= 0) orelse (Idx =:= 1))) of
                        true -> "";
                        false -> case (al_truthy(xav_a64_local_lbl_p(L)) andalso
                            (not al_truthy(xav_amir_rt_reserved_lbl_p(L))) andalso
                            (not al_truthy(xav_str_contains_p(L, "#")))) of
                            true -> "";
                            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden AArch64 label definition outside local code namespaces: " ++ L)
                        end
                    end
                end
            end
        end;
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movk; AlCase_1 =:= movn -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 65535) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 3)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid movw operand")
        end;
        AlCase_2 when AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= clz; AlCase_2 =:= rbit; AlCase_2 =:= rev; AlCase_2 =:= rev32; AlCase_2 =:= 'fsqrt-d'; AlCase_2 =:= 'frintm-d'; AlCase_2 =:= 'frintp-d'; AlCase_2 =:= 'frintz-d'; AlCase_2 =:= 'fmov-dd'; AlCase_2 =:= 'fmov-dx'; AlCase_2 =:= 'fmov-xd'; AlCase_2 =:= 'scvtf-dx'; AlCase_2 =:= 'fcvtzs-xd'; AlCase_2 =:= 'fsqrt-s'; AlCase_2 =:= 'fmov-ss'; AlCase_2 =:= 'fmov-sx'; AlCase_2 =:= 'fmov-xs'; AlCase_2 =:= 'fcvt-ds'; AlCase_2 =:= 'fcvt-sd'; AlCase_2 =:= 'fcvt-sh'; AlCase_2 =:= 'fcvt-hs'; AlCase_2 =:= 'cnt-8b'; AlCase_2 =:= 'addv-8b'; AlCase_2 =:= 'ldar-x'; AlCase_2 =:= 'stlr-x'; AlCase_2 =:= 'ldar-w'; AlCase_2 =:= 'stlr-w'; AlCase_2 =:= 'ldar-h'; AlCase_2 =:= 'stlr-h'; AlCase_2 =:= 'ldar-b'; AlCase_2 =:= 'stlr-b'; AlCase_2 =:= 'ldaxr-x'; AlCase_2 =:= 'ldaxr-w'; AlCase_2 =:= 'ldaxr-h'; AlCase_2 =:= 'ldaxr-b'; AlCase_2 =:= 'fcmp-d'; AlCase_2 =:= 'fcmp-s'; AlCase_2 =:= 'cmp-r'; AlCase_2 =:= 'cmp-sp'; AlCase_2 =:= 'cmp-r-asr63'; AlCase_2 =:= 'tst-r' -> case ((N =:= 3) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid 2-reg operand")
        end;
        AlCase_3 when AlCase_3 =:= 'stlxr-x'; AlCase_3 =:= 'stlxr-w'; AlCase_3 =:= 'stlxr-h'; AlCase_3 =:= 'stlxr-b' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid stlxr operand")
        end;
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'subs-r'; AlCase_4 =:= 'add-ext'; AlCase_4 =:= 'sub-ext'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'orn-r'; AlCase_4 =:= mul; AlCase_4 =:= smulh; AlCase_4 =:= umulh; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= udiv32; AlCase_4 =:= lslv; AlCase_4 =:= lsrv; AlCase_4 =:= asrv; AlCase_4 =:= rorv; AlCase_4 =:= rorv32; AlCase_4 =:= 'fadd-d'; AlCase_4 =:= 'fsub-d'; AlCase_4 =:= 'fmul-d'; AlCase_4 =:= 'fdiv-d'; AlCase_4 =:= 'fadd-s'; AlCase_4 =:= 'fsub-s'; AlCase_4 =:= 'fmul-s'; AlCase_4 =:= 'fdiv-s'; AlCase_4 =:= crc32cb; AlCase_4 =:= crc32ch; AlCase_4 =:= crc32cw; AlCase_4 =:= crc32cx; AlCase_4 =:= 'v-sha1c'; AlCase_4 =:= 'v-sha1p'; AlCase_4 =:= 'v-sha1m'; AlCase_4 =:= 'v-sha1su0'; AlCase_4 =:= 'v-sha256h'; AlCase_4 =:= 'v-sha256h2'; AlCase_4 =:= 'v-sha256su1'; AlCase_4 =:= 'v-smull-h8'; AlCase_4 =:= 'v-smull2-h8'; AlCase_4 =:= 'v-smull-s4'; AlCase_4 =:= 'v-smull2-s4'; AlCase_4 =:= 'v-addp-s4'; AlCase_4 =:= 'v-sdot-s4'; AlCase_4 =:= 'v-zip1-d'; AlCase_4 =:= 'casal-x'; AlCase_4 =:= 'casal-w'; AlCase_4 =:= 'casal-h'; AlCase_4 =:= 'casal-b'; AlCase_4 =:= 'ldaddal-x'; AlCase_4 =:= 'ldaddal-w'; AlCase_4 =:= 'ldaddal-h'; AlCase_4 =:= 'ldaddal-b'; AlCase_4 =:= 'swpal-x'; AlCase_4 =:= 'swpal-w'; AlCase_4 =:= 'swpal-h'; AlCase_4 =:= 'swpal-b'; AlCase_4 =:= 'ldsetal-x'; AlCase_4 =:= 'ldsetal-w'; AlCase_4 =:= 'ldclral-x'; AlCase_4 =:= 'ldclral-w' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid 3-reg operand")
        end;
        AlCase_5 when AlCase_5 =:= 'add-r-lsl'; AlCase_5 =:= 'add-r-lsr'; AlCase_5 =:= 'add-r-asr'; AlCase_5 =:= 'sub-r-lsl'; AlCase_5 =:= 'sub-r-lsr'; AlCase_5 =:= 'sub-r-asr'; AlCase_5 =:= 'and-r-lsl'; AlCase_5 =:= 'and-r-lsr'; AlCase_5 =:= 'and-r-asr'; AlCase_5 =:= 'orr-r-lsl'; AlCase_5 =:= 'orr-r-lsr'; AlCase_5 =:= 'orr-r-asr'; AlCase_5 =:= 'eor-r-lsl'; AlCase_5 =:= 'eor-r-lsr'; AlCase_5 =:= 'eor-r-asr' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= 0) andalso
            (xav_i4(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid shifted 3-reg operand")
        end;
        AlCase_6 when AlCase_6 =:= 'cmp-r-lsl'; AlCase_6 =:= 'cmp-r-lsr'; AlCase_6 =:= 'cmp-r-asr'; AlCase_6 =:= 'tst-r-lsl'; AlCase_6 =:= 'tst-r-lsr'; AlCase_6 =:= 'tst-r-asr' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid shifted cmp/tst operand")
        end;
        AlCase_7 when AlCase_7 =:= msub; AlCase_7 =:= madd; AlCase_7 =:= 'fmadd-d'; AlCase_7 =:= 'fmadd-s'; AlCase_7 =:= 'fmsub-d'; AlCase_7 =:= 'fmsub-s' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i4(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid 4-reg operand")
        end;
        AlCase_8 when AlCase_8 =:= 'add-i'; AlCase_8 =:= 'add-i12'; AlCase_8 =:= 'sub-i'; AlCase_8 =:= 'sub-i12'; AlCase_8 =:= 'adds-i'; AlCase_8 =:= 'adds-i12'; AlCase_8 =:= 'subs-i'; AlCase_8 =:= 'subs-i12' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 4095)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid imm12 operand")
        end;
        AlCase_9 when AlCase_9 =:= 'cmp-i'; AlCase_9 =:= 'cmp-i12'; AlCase_9 =:= 'cmn-i'; AlCase_9 =:= 'cmn-i12' -> case ((N =:= 3) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 4095)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid cmp-i operand")
        end;
        'ccmp-i' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 31) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 15) andalso
            al_truthy(xav_a64_cc_p(xav_i4(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid ccmp-i operand")
        end;
        AlCase_10 when AlCase_10 =:= 'ror-i32'; AlCase_10 =:= 'ror-i64' -> Lim = case (Op =:= 'ror-i32') of
            true -> 31;
            false -> 63
        end,
        case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< Lim)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid rotate operand")
        end;
        AlCase_11 when AlCase_11 =:= 'and-bm'; AlCase_11 =:= 'orr-bm'; AlCase_11 =:= 'eor-bm'; AlCase_11 =:= 'and-bm0'; AlCase_11 =:= 'orr-bm0'; AlCase_11 =:= 'eor-bm0' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_gpr30_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 63) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= 0) andalso
            (xav_i4(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid logical bitmask operand (rd=31 writes sp)")
        end;
        AlCase_12 when AlCase_12 =:= ubfm; AlCase_12 =:= sbfm -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 63) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= 0) andalso
            (xav_i4(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid bitfield operand")
        end;
        AlCase_13 when AlCase_13 =:= 'tst-bm'; AlCase_13 =:= 'tst-bm0' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 63) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid tst-bm operand")
        end;
        AlCase_14 when AlCase_14 =:= csel; AlCase_14 =:= csinc; AlCase_14 =:= csinv; AlCase_14 =:= csneg; AlCase_14 =:= 'fcsel-d' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_cc_p(xav_i4(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid csel operand")
        end;
        cset -> case ((N =:= 3) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_cc_p(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid cset operand")
        end;
        _ -> xav_a64_chk_inst_g2(Ins, FnName, Idx, Op, N)
    end.

%% Validate operands for AArch64 instruction group 2 (loads/stores, pairs, branches, barriers, NEON).
% local
% -spec xav_a64_chk_inst_g2(list(), string(), integer(), any(), integer()) -> string().
xav_a64_chk_inst_g2(Ins, FnName, Idx, Op, N) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'stur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldur-d'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'ldur-s'; AlCase_1 =:= 'stur-s'; AlCase_1 =:= 'ldur-q'; AlCase_1 =:= 'stur-q' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= -256) andalso
            (xav_i3(Ins) =< 255)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid unscaled mem simm9 operand")
        end;
        AlCase_2 when AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'str-x'; AlCase_2 =:= 'ldr-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'ldrsw-x'; AlCase_2 =:= 'ldr-h'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'ldrsh-x'; AlCase_2 =:= 'ldr-b'; AlCase_2 =:= 'str-b'; AlCase_2 =:= 'ldrsb-x'; AlCase_2 =:= 'ldr-d'; AlCase_2 =:= 'str-d'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'ldr-q'; AlCase_2 =:= 'str-q' -> Sc = xav_a64_mem_scale(Op),
        case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< al_wrap((4095 * Sc))) andalso
            (al_mod(xav_i3(Ins), Sc) =:= 0)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid scaled mem operand")
        end;
        AlCase_3 when AlCase_3 =:= 'ldr-rx'; AlCase_3 =:= 'str-rx'; AlCase_3 =:= 'ldr-rw'; AlCase_3 =:= 'str-rw'; AlCase_3 =:= 'ldrsw-rx'; AlCase_3 =:= 'ldr-rh'; AlCase_3 =:= 'str-rh'; AlCase_3 =:= 'ldrsh-rx'; AlCase_3 =:= 'ldr-rb'; AlCase_3 =:= 'str-rb'; AlCase_3 =:= 'ldrsb-rx'; AlCase_3 =:= 'ldr-rd'; AlCase_3 =:= 'str-rd'; AlCase_3 =:= 'ldr-rs'; AlCase_3 =:= 'str-rs'; AlCase_3 =:= 'ldr-rq'; AlCase_3 =:= 'str-rq' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            ((xav_i4(Ins) =:= 0) orelse (xav_i4(Ins) =:= 1))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid reg-offset mem operand")
        end;
        'stp-pre' -> case (not ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= -64) andalso
            (xav_i4(Ins) =< 63))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid stp-pre operand");
            false -> case (not (xav_i3(Ins) =:= 31)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden stp-pre writeback on non-sp base x" ++ al_str(xav_i3(Ins)));
                false -> ""
            end
        end;
        AlCase_4 when AlCase_4 =:= 'stp-off'; AlCase_4 =:= 'stp-d-off'; AlCase_4 =:= 'stp-q-off' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= -64) andalso
            (xav_i4(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid stp pair operand")
        end;
        'ldp-post' -> case (not ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= -64) andalso
            (xav_i4(Ins) =< 63))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid ldp-post operand");
            false -> case (not (xav_i3(Ins) =:= 31)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden ldp-post writeback on non-sp base x" ++ al_str(xav_i3(Ins)));
                false -> ""
            end
        end;
        AlCase_5 when AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'ldp-d-off'; AlCase_5 =:= 'ldp-q-off' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= -64) andalso
            (xav_i4(Ins) =< 63)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid ldp pair operand")
        end;
        AlCase_6 when AlCase_6 =:= b; AlCase_6 =:= bl -> case ((N =:= 2) andalso (not al_null(xav_i1(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": missing branch target")
        end;
        bcond -> case ((N =:= 3) andalso al_truthy(xav_a64_cc_p(xav_i1(Ins))) andalso (not al_null(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid bcond operand")
        end;
        AlCase_7 when AlCase_7 =:= cbz; AlCase_7 =:= cbnz -> case ((N =:= 3) andalso al_truthy(xav_a64_gpr30_p(xav_i1(Ins))) andalso (not al_null(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid cbz/cbnz operand")
        end;
        AlCase_8 when AlCase_8 =:= tbz; AlCase_8 =:= tbnz -> case ((N =:= 4) andalso
            al_truthy(xav_a64_gpr30_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 63) andalso
            (not al_null(xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid tbz/tbnz operand")
        end;
        'adr-lbl' -> case ((N =:= 3) andalso al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso (not al_null(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid adr-lbl operand")
        end;
        'adr-lbl-add' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_gpr30_p(xav_i1(Ins))) andalso
            (not al_null(xav_i2(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i3(Ins))) andalso
            (xav_i3(Ins) >= 0) andalso
            (xav_i3(Ins) =< 7)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid adr-lbl-add operand")
        end;
        'adr-ldr-x' -> case ((N =:= 3) andalso al_truthy(xav_a64_gpr30_p(xav_i1(Ins))) andalso (not al_null(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid adr-ldr-x operand")
        end;
        'adr-str-x' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_gpr30_p(xav_i2(Ins))) andalso
            (not (xav_i1(Ins) =:= xav_i2(Ins))) andalso
            (not al_null(xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid adr-str-x operand")
        end;
        AlCase_9 when AlCase_9 =:= br; AlCase_9 =:= blr -> case ((N =:= 2) andalso al_truthy(xav_a64_gpr30_p(xav_i1(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid indirect branch operand")
        end;
        AlCase_10 when AlCase_10 =:= ret; AlCase_10 =:= nop; AlCase_10 =:= 'dmb-ish'; AlCase_10 =:= 'dmb-ishld'; AlCase_10 =:= 'dmb-oshld'; AlCase_10 =:= 'dmb-osh'; AlCase_10 =:= 'dsb-ish'; AlCase_10 =:= 'dsb-ishst'; AlCase_10 =:= 'dsb-sy'; AlCase_10 =:= isb; AlCase_10 =:= yield; AlCase_10 =:= clrex -> case (N =:= 1) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": unexpected operand on nullary op")
        end;
        align32 -> case ((N =:= 1) andalso (Idx =:= 0)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": align32 is only allowed at function entry (index 0)")
        end;
        brk -> case ((N =:= 2) andalso al_truthy(xav_a64_fx_p(xav_i1(Ins))) andalso (xav_i1(Ins) =:= 0)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid brk immediate")
        end;
        AlCase_11 when AlCase_11 =:= 'v-add'; AlCase_11 =:= 'v-sub'; AlCase_11 =:= 'v-mul'; AlCase_11 =:= 'v-mla'; AlCase_11 =:= 'v-smin'; AlCase_11 =:= 'v-smax'; AlCase_11 =:= 'v-cmeq'; AlCase_11 =:= 'v-cmgt'; AlCase_11 =:= 'v-fadd'; AlCase_11 =:= 'v-fsub'; AlCase_11 =:= 'v-fmul'; AlCase_11 =:= 'v-fdiv'; AlCase_11 =:= 'v-fmla'; AlCase_11 =:= 'v-fmls'; AlCase_11 =:= 'v-fcmeq'; AlCase_11 =:= 'v-fcmgt'; AlCase_11 =:= 'v-orr'; AlCase_11 =:= 'v-and'; AlCase_11 =:= 'v-bsl' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_v_arr_p(Op, xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i4(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON 3-reg operand")
        end;
        'v-eor' -> case (((N =:= 5) andalso
                al_truthy(xav_a64_v_arr_p(Op, xav_i1(Ins))) andalso
                al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
                al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
                al_truthy(xav_a64_reg31_p(xav_i4(Ins)))) orelse
            ((N =:= 4) andalso
                al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
                al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
                al_truthy(xav_a64_reg31_p(xav_i3(Ins))))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON v-eor operand")
        end;
        AlCase_12 when AlCase_12 =:= 'v-mov'; AlCase_12 =:= 'v-fcvtl'; AlCase_12 =:= 'v-fcvtl2'; AlCase_12 =:= 'v-fcvtl-h'; AlCase_12 =:= 'v-fcvtl2-h'; AlCase_12 =:= 'v-fcvtn-h'; AlCase_12 =:= 'v-fcvtn2-h'; AlCase_12 =:= 'v-sxtl'; AlCase_12 =:= 'v-addp-d'; AlCase_12 =:= 'v-faddp-d'; AlCase_12 =:= 'v-rev32'; AlCase_12 =:= 'v-sha1h'; AlCase_12 =:= 'v-sha1su1'; AlCase_12 =:= 'v-sha256su0'; AlCase_12 =:= 'v-saddlp-s4' -> case ((N =:= 3) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON 2-reg operand")
        end;
        AlCase_13 when AlCase_13 =:= 'v-addv'; AlCase_13 =:= 'v-sminv'; AlCase_13 =:= 'v-smaxv'; AlCase_13 =:= 'v-dup-gpr'; AlCase_13 =:= 'v-fsqrt' -> case ((N =:= 4) andalso
            al_truthy(xav_a64_v_arr_p(Op, xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON 2-reg-arr operand")
        end;
        AlCase_14 when AlCase_14 =:= 'v-ushr'; AlCase_14 =:= 'v-usra' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_v_arr_p(Op, xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i4(Ins))) andalso
            (xav_i4(Ins) >= 1) andalso
            (xav_i4(Ins) =< xav_a64_v_ebits(xav_i1(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON shift operand")
        end;
        'v-dup-elt' -> case ((N =:= 5) andalso
            al_truthy(xav_a64_v_arr_p(Op, xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i3(Ins))) andalso
            al_truthy(xav_a64_v_lane_p(xav_a64_v_ebits(xav_i1(Ins)), xav_i4(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON dup-elt operand")
        end;
        AlCase_15 when AlCase_15 =:= 'v-dup-s'; AlCase_15 =:= 'v-dup-d'; AlCase_15 =:= 'v-umov-b'; AlCase_15 =:= 'v-umov-h'; AlCase_15 =:= 'v-umov-s'; AlCase_15 =:= 'v-umov-d'; AlCase_15 =:= 'v-smov-b'; AlCase_15 =:= 'v-smov-h'; AlCase_15 =:= 'v-smov-s' -> Eb = case Op of
            AlCase_16 when AlCase_16 =:= 'v-umov-b'; AlCase_16 =:= 'v-smov-b' -> 8;
            AlCase_17 when AlCase_17 =:= 'v-umov-h'; AlCase_17 =:= 'v-smov-h' -> 16;
            AlCase_18 when AlCase_18 =:= 'v-dup-s'; AlCase_18 =:= 'v-umov-s'; AlCase_18 =:= 'v-smov-s' -> 32;
            _ -> 64
        end,
        case ((N =:= 4) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_reg31_p(xav_i2(Ins))) andalso
            al_truthy(xav_a64_v_lane_p(Eb, xav_i3(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON lane operand")
        end;
        'v-movi0' -> case ((N =:= 2) andalso al_truthy(xav_a64_reg31_p(xav_i1(Ins)))) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid NEON movi0 operand")
        end;
        'fmov-di' -> case ((N =:= 3) andalso
            al_truthy(xav_a64_reg31_p(xav_i1(Ins))) andalso
            al_truthy(xav_a64_fx_p(xav_i2(Ins))) andalso
            (xav_i2(Ins) >= 0) andalso
            (xav_i2(Ins) =< 255)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid fmov immediate operand")
        end;
        _ -> (FnName ++ "@" ++ al_str(Idx) ++ ": unknown or disallowed AArch64 opcode: " ++ al_str(Op))
    end.

%% Validate one symbolic AArch64 instruction for privileged opcodes, standalone `brk`, and operand legality.
% -spec xav_a64_check_inst_op(any(), string(), integer(), boolean(), boolean(), boolean()) -> string().
xav_a64_check_inst_op(Ins, FnName, Idx, PrevTrapBl, StrictP, AllowPriv) ->
    case (not (is_list(Ins) andalso Ins =/= [])) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": non-list AArch64 instruction");
        false -> case al_truthy(xav_a64_d4a_priv_op_p(al_car(Ins))) of
            true -> xav_a64_chk_d4a_op(Ins, FnName, Idx, StrictP, AllowPriv);
            false -> case al_truthy(xav_a64_priv_op_p(al_car(Ins))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden privileged/system instruction: " ++ al_str(al_car(Ins)));
                false -> case ((al_car(Ins) =:= brk) andalso (not al_truthy(PrevTrapBl))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden standalone brk instruction outside trap stub");
                    false -> xav_a64_chk_inst_g1(Ins, FnName, Idx, al_car(Ins))
                end
            end
        end
    end.

%% Return true when `lbl` names an intra-function local block or trampoline label.
% -spec xav_a64_local_lbl_p(any()) -> boolean().
xav_a64_local_lbl_p(Lbl) ->
    case al_truthy(fixnump(Lbl)) of
        true -> true;
        false -> case (not is_list(Lbl)) of
            true -> nil;
            false -> case ((al_len(Lbl) >= 2) andalso al_truthy(string_eq_at(Lbl, 0, ".L"))) of
                true -> true;
                false -> case ((al_len(Lbl) >= 5) andalso
                    (al_truthy(string_eq_at(Lbl, 0, "xjta_")) orelse
                        al_truthy(string_eq_at(Lbl, 0, "xjtd_")) orelse
                        al_truthy(string_eq_at(Lbl, 0, "xjtb_")))) of
                    true -> true;
                    false -> nil
                end
            end
        end
    end.

%% Return true when `lbl` names a static data/table/closure object that must never be jumped or called directly.
% local
% -spec xav_a64_data_lbl_p(any()) -> boolean().
xav_a64_data_lbl_p(Lbl) ->
    case (not is_list(Lbl)) of
        true -> nil;
        false ->
            case xav_str_starts_with_p(Lbl, "xjtbl_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "xstr_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "xraw_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_str_starts_with_p(Lbl, "xglb_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            case xav_str_starts_with_p(Lbl, "xbig_") of
                                                AlOr_5 when AlOr_5 =/= nil, AlOr_5 =/= false -> AlOr_5;
                                                _ ->
                                                    case xav_str_starts_with_p(Lbl, "xsym_") of
                                                        AlOr_6 when AlOr_6 =/= nil, AlOr_6 =/= false -> AlOr_6;
                                                        _ ->
                                                            case xav_str_starts_with_p(Lbl, "xquo_") of
                                                                AlOr_7 when AlOr_7 =/= nil, AlOr_7 =/= false -> AlOr_7;
                                                                _ ->
                                                                    case xav_str_starts_with_p(Lbl, "xf64_") of
                                                                        AlOr_8 when AlOr_8 =/= nil, AlOr_8 =/= false -> AlOr_8;
                                                                        _ ->
                                                                            case xav_str_starts_with_p(Lbl, "xclo_") of
                                                                                AlOr_9 when AlOr_9 =/= nil, AlOr_9 =/= false -> AlOr_9;
                                                                                _ ->
                                                                                    case xav_str_starts_with_p(Lbl, "xrt_") of
                                                                                        AlOr_10 when AlOr_10 =/= nil, AlOr_10 =/= false -> AlOr_10;
                                                                                        _ ->
                                                                                            case xav_str_starts_with_p(Lbl, "rt_clo_") of
                                                                                                AlOr_11 when AlOr_11 =/= nil, AlOr_11 =/= false -> AlOr_11;
                                                                                                _ ->
                                                                                                    xav_str_starts_with_p(Lbl, "rt_acr_clo_")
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

%% Return true when `lbl` is a noreturn runtime trap or unwind label (never wildcarding `rt_sb_`, since
%% `rt_sandbox_tick` and `rt_sb_chk_cap` return normally).
% -spec xav_a64_trap_lbl_p(any()) -> boolean().
xav_a64_trap_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case (not (Lbl =:= "rt_err_i64_msg")) of
                true ->
                    case xav_trap_label_p(Lbl) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "rt_err_") of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    ((Lbl =:= "rt_sb_stack_err") orelse
                                        (Lbl =:= "rt_sb_cap_err") orelse
                                        (Lbl =:= "rt_sandbox_fuel_err") orelse
                                        (Lbl =:= "rt_prim_oob") orelse
                                        (Lbl =:= "rt_div_zero") orelse
                                        (Lbl =:= "rt_fx_ovf") orelse
                                        (Lbl =:= "rt_type_err") orelse
                                        (Lbl =:= "rt_gc_oom") orelse
                                        (Lbl =:= "rt_fatal_str") orelse
                                        (Lbl =:= "rt_bad_ret") orelse
                                        (Lbl =:= "rt_error") orelse
                                        (Lbl =:= "rt_b_error") orelse
                                        (Lbl =:= "rt_unwind_return"))
                            end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Check call/tail-branch target `tgt` against Tier A (defined function entries, callable `rt_*`, or externally
%% callable entries xav-env-ext-call-p) and Tier B (`--strict-unpriv`) runtime/module policies.
% -spec xav_a64_target_policy_err(any(), xai_str_set(), boolean(), string(), integer()) -> string().
xav_a64_target_policy_err(Tgt, FnEntries, StrictP, FnName, Idx) ->
    case (not is_list(Tgt)) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": invalid non-string external target: " ++ al_str(Tgt));
        false -> case al_truthy(xav_a64_data_lbl_p(Tgt)) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden transfer to data/closure label: " ++ Tgt);
            false -> case al_truthy(xav_str_starts_with_p(Tgt, "rt_")) of
                true -> case (xav_amir_vec_scratch_size(Tgt) > 0) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": x86-64-only scratch helper on AArch64: " ++ Tgt);
                    false -> case (Tgt =:= "rt_x64_wr_slow") of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": x86-64-only helper on AArch64: " ++ Tgt);
                        false -> case (not al_truthy(xav_amir_rt_callable_p(Tgt))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": non-user-callable runtime routine: " ++ Tgt);
                            false -> case (al_truthy(StrictP) andalso (not al_truthy(xav_amir_rt_strict_unpriv_p(Tgt)))) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden effectful runtime routine under --strict-unpriv: " ++ Tgt);
                                false -> ""
                            end
                        end
                    end
                end;
                false -> case maps:is_key(Tgt, FnEntries) of
                    true -> "";
                    false -> case al_truthy(StrictP) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit call/jump under --strict-unpriv: " ++ Tgt);
                        false -> case (not al_truthy(xav_env_ext_call_p(Tgt))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit call/jump to non-exported label: " ++ Tgt);
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Check `adr-lbl` / `adr-lbl-add` target `lbl` against Tier A/B closure and cross-unit policies, and (both tiers)
%% reject runtime data, trampoline, or internal labels other than static closures and user-callable routines (the
%% address of a runtime cell such as `rt_sa_main_tc` would hand MIR an untracked thread-context alias).
% local
% -spec xav_a64_adr_policy_err(any(), xai_str_set(), xai_str_set(), boolean(), string(), integer()) -> string().
xav_a64_adr_policy_err(Lbl, FnEntries, LocalLbls, StrictP, FnName, Idx) ->
    case (not is_list(Lbl)) of
        true -> case (al_truthy(fixnump(Lbl)) andalso maps:is_key(xav_lbl_key(Lbl), LocalLbls)) of
            true -> "";
            false -> (FnName ++ "@" ++ al_str(Idx) ++ ": adr-lbl references undefined local label: " ++ al_str(Lbl))
        end;
        false -> case al_truthy(xav_a64_local_lbl_p(Lbl)) of
            true -> case maps:is_key(Lbl, LocalLbls) of
                true -> "";
                false -> (FnName ++ "@" ++ al_str(Idx) ++ ": adr-lbl references undefined local label: " ++ Lbl)
            end;
            false -> case (al_truthy(xav_amir_rt_reserved_lbl_p(Lbl)) orelse al_truthy(xav_amir_rt_tramp_code_lbl_p(Lbl))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-lbl of runtime or trampoline label: " ++ Lbl);
                false -> case (al_truthy(xav_str_starts_with_p(Lbl, "rt_")) andalso
                    (not al_truthy(xav_a64_clo_lbl_p(Lbl))) andalso
                    ((not al_truthy(xav_amir_rt_callable_p(Lbl))) orelse
                        (xav_amir_vec_scratch_size(Lbl) > 0) orelse
                        (Lbl =:= "rt_x64_wr_slow"))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-lbl of runtime data or internal label: " ++ Lbl);
                    false -> case (al_truthy(StrictP) andalso (not al_truthy(xav_amir_clo_strict_unpriv_p(Lbl)))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-lbl of effectful builtin closure under --strict-unpriv: " ++ Lbl);
                        false -> case ((al_truthy(xav_amir_user_ns_p(Lbl, "xfn_")) orelse al_truthy(xav_amir_user_ns_p(Lbl, "xfn:"))) andalso
                            (not maps:is_key(Lbl, FnEntries))) of
                            true -> case al_truthy(StrictP) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit code address under --strict-unpriv: " ++ Lbl);
                                false -> case (not al_truthy(xav_env_ext_call_p(Lbl))) of
                                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden cross-unit adr-lbl of non-exported code label: " ++ Lbl);
                                    false -> ""
                                end
                            end;
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Check the `adr-ldr-x` (PC-relative load) label: only static value cells (module data, `rt_val_*`) may be read, never
%% a local or function code label, a jump table, or another runtime cell (e.g. the thread-context pointer
%% `rt_sa_main_tc`, which would escape TC provenance tracking).
% local
% -spec xav_a64_adr_ldr_policy_err(any(), xai_str_set(), string(), integer()) -> string().
xav_a64_adr_ldr_policy_err(Lbl, FnEntries, FnName, Idx) ->
    case (not is_list(Lbl)) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-ldr-x of local code label: " ++ al_str(Lbl));
        false -> case (al_truthy(xav_a64_local_lbl_p(Lbl)) orelse
            maps:is_key(Lbl, FnEntries) orelse
            al_truthy(xav_amir_user_ns_p(Lbl, "xfn_")) orelse
            al_truthy(xav_amir_user_ns_p(Lbl, "xfn:")) orelse
            al_truthy(xav_amir_user_ns_p(Lbl, "xjtbl_")) orelse
            al_truthy(xav_amir_rt_tramp_code_lbl_p(Lbl))) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-ldr-x of code or jump-table label: " ++ Lbl);
            false -> case (al_truthy(xav_amir_rt_reserved_lbl_p(Lbl)) orelse
                (al_truthy(xav_str_starts_with_p(Lbl, "rt_")) andalso
                    (not al_truthy(xav_str_starts_with_p(Lbl, "rt_val_"))))) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-ldr-x of runtime cell: " ++ Lbl);
                false -> ""
            end
        end
    end.

%% True when `adr-ldr-x` label `lbl` names a cell holding a tagged Alien value (module global `xglb_*`, interned symbol
%% `xsym_*`, quoted constant `xq_*`, bignum `xbig_*`, runtime constant `rt_val_*`), not raw constant-pool bits.
% local
% -spec xav_a64_value_cell_lbl_p(any()) -> boolean().
xav_a64_value_cell_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case xav_str_starts_with_p(Lbl, "xglb_") of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "xsym_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case xav_str_starts_with_p(Lbl, "xq_") of
                                AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                                _ ->
                                    case xav_str_starts_with_p(Lbl, "xbig_") of
                                        AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                        _ ->
                                            xav_str_starts_with_p(Lbl, "rt_val_")
                                    end
                            end
                    end
            end;
        false -> nil
    end.

%% Return the bitmask of GPRs `0..30` written by `ins` (excluding `sp=31`, including `stp-pre`/`ldp-post` base
%% writeback and `bl`/`blr` caller-saved `x0..x17` + `x30`).
% local
% -spec xav_a64_gpr_write_mask(list()) -> integer().
xav_a64_gpr_write_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= movz; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= cset; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= movk; AlCase_1 =:= csel; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= mul; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= movn; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= 'bic-r'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i'; AlCase_1 =:= 'adds-r'; AlCase_1 =:= 'subs-r'; AlCase_1 =:= sdiv; AlCase_1 =:= udiv -> R1 = xav_i1(Ins),
        case (al_truthy(fixnump(R1)) andalso (R1 >= 0) andalso (R1 < 31)) of
            true -> xav_bit(R1);
            false -> 0
        end;
        AlCase_2 when AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'str-x'; AlCase_2 =:= lbl; AlCase_2 =:= bcond; AlCase_2 =:= 'cmp-i'; AlCase_2 =:= b; AlCase_2 =:= 'cmp-r'; AlCase_2 =:= cbz; AlCase_2 =:= cbnz; AlCase_2 =:= 'tst-bm'; AlCase_2 =:= ret; AlCase_2 =:= brk -> 0;
        AlCase_3 when AlCase_3 =:= bl; AlCase_3 =:= blr -> (262143 bor xav_bit(30));
        'ldp-off' -> R1_1 = xav_i1(Ins),
        R2 = xav_i2(Ins),
        (case (R1_1 < 31) of
    true -> xav_bit(R1_1);
    false -> 0
end bor case (R2 < 31) of
    true -> xav_bit(R2);
    false -> 0
end);
        'stp-pre' -> Rb = xav_i3(Ins),
        case (Rb < 31) of
            true -> xav_bit(Rb);
            false -> 0
        end;
        'ldp-post' -> R1_2 = xav_i1(Ins),
        R2_1 = xav_i2(Ins),
        Rb_1 = xav_i3(Ins),
        (case (R1_2 < 31) of
    true -> xav_bit(R1_2);
    false -> 0
end bor (case (R2_1 < 31) of
    true -> xav_bit(R2_1);
    false -> 0
end bor case (Rb_1 < 31) of
    true -> xav_bit(Rb_1);
    false -> 0
end));
        AlCase_4 when AlCase_4 =:= tbz; AlCase_4 =:= tbnz; AlCase_4 =:= br; AlCase_4 =:= nop; AlCase_4 =:= align32; AlCase_4 =:= 'dmb-ish'; AlCase_4 =:= 'dmb-ishld'; AlCase_4 =:= 'dmb-oshld'; AlCase_4 =:= 'dmb-osh'; AlCase_4 =:= 'dsb-ish'; AlCase_4 =:= 'dsb-ishst'; AlCase_4 =:= 'dsb-sy'; AlCase_4 =:= isb; AlCase_4 =:= wfi; AlCase_4 =:= yield; AlCase_4 =:= clrex; AlCase_4 =:= 'msr-sysreg'; AlCase_4 =:= 'dc-cvac'; AlCase_4 =:= 'dc-civac'; AlCase_4 =:= 'dc-ivac'; AlCase_4 =:= 'ic-ivau'; AlCase_4 =:= 'tlbi-aside1is'; AlCase_4 =:= 'tlbi-vae1is'; AlCase_4 =:= 'msr-daifset'; AlCase_4 =:= 'msr-daifclr'; AlCase_4 =:= 'cmp-sp'; AlCase_4 =:= 'cmp-r-asr63'; AlCase_4 =:= 'cmp-r-lsl'; AlCase_4 =:= 'cmp-r-lsr'; AlCase_4 =:= 'cmp-r-asr'; AlCase_4 =:= 'cmp-i12'; AlCase_4 =:= 'cmn-i'; AlCase_4 =:= 'cmn-i12'; AlCase_4 =:= 'ccmp-i'; AlCase_4 =:= 'tst-r'; AlCase_4 =:= 'tst-r-lsl'; AlCase_4 =:= 'tst-r-lsr'; AlCase_4 =:= 'tst-r-asr'; AlCase_4 =:= 'tst-bm0'; AlCase_4 =:= 'str-w'; AlCase_4 =:= 'str-h'; AlCase_4 =:= 'str-b'; AlCase_4 =:= 'str-d'; AlCase_4 =:= 'str-s'; AlCase_4 =:= 'str-q'; AlCase_4 =:= 'stur-w'; AlCase_4 =:= 'stur-h'; AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'stur-d'; AlCase_4 =:= 'stur-s'; AlCase_4 =:= 'stur-q'; AlCase_4 =:= 'str-rx'; AlCase_4 =:= 'str-rw'; AlCase_4 =:= 'str-rh'; AlCase_4 =:= 'str-rb'; AlCase_4 =:= 'str-rd'; AlCase_4 =:= 'str-rs'; AlCase_4 =:= 'str-rq'; AlCase_4 =:= 'stp-d-off'; AlCase_4 =:= 'stp-q-off'; AlCase_4 =:= 'stlr-x'; AlCase_4 =:= 'stlr-w'; AlCase_4 =:= 'stlr-h'; AlCase_4 =:= 'stlr-b'; AlCase_4 =:= 'ldr-d'; AlCase_4 =:= 'ldr-s'; AlCase_4 =:= 'ldr-q'; AlCase_4 =:= 'ldur-d'; AlCase_4 =:= 'ldur-s'; AlCase_4 =:= 'ldur-q'; AlCase_4 =:= 'ldr-rd'; AlCase_4 =:= 'ldr-rs'; AlCase_4 =:= 'ldr-rq'; AlCase_4 =:= 'ldp-d-off'; AlCase_4 =:= 'ldp-q-off'; AlCase_4 =:= 'fadd-d'; AlCase_4 =:= 'fsub-d'; AlCase_4 =:= 'fmul-d'; AlCase_4 =:= 'fdiv-d'; AlCase_4 =:= 'fsqrt-d'; AlCase_4 =:= 'frintm-d'; AlCase_4 =:= 'frintp-d'; AlCase_4 =:= 'frintz-d'; AlCase_4 =:= 'fmadd-d'; AlCase_4 =:= 'fmsub-d'; AlCase_4 =:= 'fcmp-d'; AlCase_4 =:= 'fcsel-d'; AlCase_4 =:= 'fmov-dd'; AlCase_4 =:= 'fmov-dx'; AlCase_4 =:= 'scvtf-dx'; AlCase_4 =:= 'fadd-s'; AlCase_4 =:= 'fsub-s'; AlCase_4 =:= 'fmul-s'; AlCase_4 =:= 'fdiv-s'; AlCase_4 =:= 'fsqrt-s'; AlCase_4 =:= 'fmadd-s'; AlCase_4 =:= 'fmsub-s'; AlCase_4 =:= 'fcmp-s'; AlCase_4 =:= 'fmov-ss'; AlCase_4 =:= 'fmov-sx'; AlCase_4 =:= 'fcvt-ds'; AlCase_4 =:= 'fcvt-sd'; AlCase_4 =:= 'fcvt-sh'; AlCase_4 =:= 'fcvt-hs'; AlCase_4 =:= 'cnt-8b'; AlCase_4 =:= 'addv-8b'; AlCase_4 =:= 'v-add'; AlCase_4 =:= 'v-sub'; AlCase_4 =:= 'v-mul'; AlCase_4 =:= 'v-mla'; AlCase_4 =:= 'v-smin'; AlCase_4 =:= 'v-smax'; AlCase_4 =:= 'v-cmeq'; AlCase_4 =:= 'v-cmgt'; AlCase_4 =:= 'v-fadd'; AlCase_4 =:= 'v-fsub'; AlCase_4 =:= 'v-fmul'; AlCase_4 =:= 'v-fdiv'; AlCase_4 =:= 'v-fsqrt'; AlCase_4 =:= 'v-fmla'; AlCase_4 =:= 'v-fmls'; AlCase_4 =:= 'v-fcmeq'; AlCase_4 =:= 'v-fcmgt'; AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-eor'; AlCase_4 =:= 'v-bsl'; AlCase_4 =:= 'v-mov'; AlCase_4 =:= 'v-fcvtl'; AlCase_4 =:= 'v-fcvtl2'; AlCase_4 =:= 'v-sxtl'; AlCase_4 =:= 'v-ushr'; AlCase_4 =:= 'v-usra'; AlCase_4 =:= 'v-addv'; AlCase_4 =:= 'v-sminv'; AlCase_4 =:= 'v-smaxv'; AlCase_4 =:= 'v-addp-d'; AlCase_4 =:= 'v-faddp-d'; AlCase_4 =:= 'v-dup-gpr'; AlCase_4 =:= 'v-dup-elt'; AlCase_4 =:= 'v-dup-s'; AlCase_4 =:= 'v-dup-d'; AlCase_4 =:= 'v-movi0'; AlCase_4 =:= 'fmov-di'; AlCase_4 =:= 'v-smull-h8'; AlCase_4 =:= 'v-smull2-h8'; AlCase_4 =:= 'v-smull-s4'; AlCase_4 =:= 'v-smull2-s4'; AlCase_4 =:= 'v-addp-s4'; AlCase_4 =:= 'v-saddlp-s4'; AlCase_4 =:= 'v-sdot-s4'; AlCase_4 =:= 'v-zip1-d'; AlCase_4 =:= 'v-fcvtl-h'; AlCase_4 =:= 'v-fcvtl2-h'; AlCase_4 =:= 'v-fcvtn-h'; AlCase_4 =:= 'v-fcvtn2-h'; AlCase_4 =:= 'v-rev32'; AlCase_4 =:= 'v-sha1c'; AlCase_4 =:= 'v-sha1p'; AlCase_4 =:= 'v-sha1m'; AlCase_4 =:= 'v-sha1su0'; AlCase_4 =:= 'v-sha1h'; AlCase_4 =:= 'v-sha1su1'; AlCase_4 =:= 'v-sha256h'; AlCase_4 =:= 'v-sha256h2'; AlCase_4 =:= 'v-sha256su0'; AlCase_4 =:= 'v-sha256su1' -> 0;
        AlCase_5 when AlCase_5 =:= hvc; AlCase_5 =:= smc -> 262143;
        'adr-str-x' -> R2_2 = xav_i2(Ins),
        case (R2_2 < 31) of
            true -> xav_bit(R2_2);
            false -> 0
        end;
        AlCase_6 when AlCase_6 =:= 'casal-x'; AlCase_6 =:= 'casal-w'; AlCase_6 =:= 'casal-h'; AlCase_6 =:= 'casal-b' -> Rs = xav_i1(Ins),
        case (Rs < 31) of
            true -> xav_bit(Rs);
            false -> 0
        end;
        AlCase_7 when AlCase_7 =:= 'ldaddal-x'; AlCase_7 =:= 'ldaddal-w'; AlCase_7 =:= 'ldaddal-h'; AlCase_7 =:= 'ldaddal-b'; AlCase_7 =:= 'swpal-x'; AlCase_7 =:= 'swpal-w'; AlCase_7 =:= 'swpal-h'; AlCase_7 =:= 'swpal-b'; AlCase_7 =:= 'ldsetal-x'; AlCase_7 =:= 'ldsetal-w'; AlCase_7 =:= 'ldclral-x'; AlCase_7 =:= 'ldclral-w' -> Rt = xav_i2(Ins),
        case (Rt < 31) of
            true -> xav_bit(Rt);
            false -> 0
        end;
        _ -> R1_3 = xav_i1(Ins),
        case (al_truthy(fixnump(R1_3)) andalso (R1_3 >= 0) andalso (R1_3 < 31)) of
            true -> xav_bit(R1_3);
            false -> 0
        end
    end.

%% Return bitmask `(1 << r)` for GPR `r`, including bit 31 only when `sp-p` is true (`reg 31` is SP, not XZR).
% local
% -spec xav_a64_reg_bit(integer(), boolean()) -> integer().
xav_a64_reg_bit(R, SpP) ->
    case ((R < 0) orelse (R > 31)) of
        true -> 0;
        false -> case (R =:= 31) of
            true -> case al_truthy(SpP) of
                true -> xav_bit(31);
                false -> 0
            end;
            false -> xav_bit(R)
        end
    end.

%% Return the bitmask of GPR value-source operands read by `ins` (excluding memory base registers on loads/stores,
%% and distinguishing `reg 31` = SP vs XZR per opcode matching `xa-be-a64-inst-word`).
% local
% -spec xav_a64_gpr_val_read_mask(list()) -> integer().
xav_a64_gpr_val_read_mask(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= lbl; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= b; AlCase_1 =:= ret; AlCase_1 =:= cset; AlCase_1 =:= 'adr-lbl'; AlCase_1 =:= 'adr-ldr-x'; AlCase_1 =:= 'ldp-post'; AlCase_1 =:= brk -> 0;
        AlCase_2 when AlCase_2 =:= 'add-i'; AlCase_2 =:= 'mov-rr'; AlCase_2 =:= 'sub-i' -> xav_a64_reg_bit(xav_i2(Ins), true);
        AlCase_3 when AlCase_3 =:= 'and-bm'; AlCase_3 =:= ubfm; AlCase_3 =:= sbfm; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= 'neg-r' -> xav_a64_reg_bit(xav_i2(Ins), nil);
        AlCase_4 when AlCase_4 =:= 'add-r'; AlCase_4 =:= 'sub-r'; AlCase_4 =:= 'orr-r'; AlCase_4 =:= 'eor-r'; AlCase_4 =:= 'and-r'; AlCase_4 =:= 'bic-r'; AlCase_4 =:= mul; AlCase_4 =:= csel; AlCase_4 =:= 'adds-r'; AlCase_4 =:= 'subs-r' -> (xav_a64_reg_bit(xav_i2(Ins), nil) bor xav_a64_reg_bit(xav_i3(Ins), nil));
        'stp-off' -> (xav_a64_reg_bit(xav_i1(Ins), nil) bor xav_a64_reg_bit(xav_i2(Ins), nil));
        AlCase_5 when AlCase_5 =:= 'stur-x'; AlCase_5 =:= 'str-x'; AlCase_5 =:= 'msr-sysreg'; AlCase_5 =:= 'dc-cvac'; AlCase_5 =:= 'dc-civac'; AlCase_5 =:= 'dc-ivac'; AlCase_5 =:= 'ic-ivau'; AlCase_5 =:= 'tlbi-aside1is'; AlCase_5 =:= 'tlbi-vae1is' -> xav_a64_reg_bit(xav_i1(Ins), nil);
        'cmp-i' -> xav_a64_reg_bit(xav_i1(Ins), true);
        AlCase_6 when AlCase_6 =:= hvc; AlCase_6 =:= smc -> 15;
        AlCase_7 when AlCase_7 =:= nop; AlCase_7 =:= align32; AlCase_7 =:= 'dmb-ish'; AlCase_7 =:= 'dmb-ishld'; AlCase_7 =:= 'dmb-oshld'; AlCase_7 =:= 'dmb-osh'; AlCase_7 =:= 'dsb-ish'; AlCase_7 =:= 'dsb-ishst'; AlCase_7 =:= 'dsb-sy'; AlCase_7 =:= isb; AlCase_7 =:= wfi; AlCase_7 =:= yield; AlCase_7 =:= clrex; AlCase_7 =:= movn; AlCase_7 =:= 'mrs-sysreg'; AlCase_7 =:= 'msr-daifset'; AlCase_7 =:= 'msr-daifclr'; AlCase_7 =:= 'ldr-w'; AlCase_7 =:= 'ldrsw-x'; AlCase_7 =:= 'ldr-h'; AlCase_7 =:= 'ldrsh-x'; AlCase_7 =:= 'ldr-b'; AlCase_7 =:= 'ldrsb-x'; AlCase_7 =:= 'ldr-d'; AlCase_7 =:= 'ldr-s'; AlCase_7 =:= 'ldr-q'; AlCase_7 =:= 'ldur-w'; AlCase_7 =:= 'ldursw-x'; AlCase_7 =:= 'ldur-h'; AlCase_7 =:= 'ldursh-x'; AlCase_7 =:= 'ldur-b'; AlCase_7 =:= 'ldursb-x'; AlCase_7 =:= 'ldur-d'; AlCase_7 =:= 'ldur-s'; AlCase_7 =:= 'ldur-q'; AlCase_7 =:= 'ldp-d-off'; AlCase_7 =:= 'ldp-q-off'; AlCase_7 =:= 'ldar-x'; AlCase_7 =:= 'ldar-w'; AlCase_7 =:= 'ldar-h'; AlCase_7 =:= 'ldar-b'; AlCase_7 =:= 'ldaxr-x'; AlCase_7 =:= 'ldaxr-w'; AlCase_7 =:= 'ldaxr-h'; AlCase_7 =:= 'ldaxr-b'; AlCase_7 =:= 'ldr-rx'; AlCase_7 =:= 'ldr-rw'; AlCase_7 =:= 'ldrsw-rx'; AlCase_7 =:= 'ldr-rh'; AlCase_7 =:= 'ldrsh-rx'; AlCase_7 =:= 'ldr-rb'; AlCase_7 =:= 'ldrsb-rx'; AlCase_7 =:= 'ldr-rd'; AlCase_7 =:= 'ldr-rs'; AlCase_7 =:= 'ldr-rq'; AlCase_7 =:= 'fadd-d'; AlCase_7 =:= 'fsub-d'; AlCase_7 =:= 'fmul-d'; AlCase_7 =:= 'fdiv-d'; AlCase_7 =:= 'fsqrt-d'; AlCase_7 =:= 'frintm-d'; AlCase_7 =:= 'frintp-d'; AlCase_7 =:= 'frintz-d'; AlCase_7 =:= 'fmadd-d'; AlCase_7 =:= 'fmsub-d'; AlCase_7 =:= 'fcmp-d'; AlCase_7 =:= 'fcsel-d'; AlCase_7 =:= 'fmov-dd'; AlCase_7 =:= 'fmov-xd'; AlCase_7 =:= 'fcvtzs-xd'; AlCase_7 =:= 'fadd-s'; AlCase_7 =:= 'fsub-s'; AlCase_7 =:= 'fmul-s'; AlCase_7 =:= 'fdiv-s'; AlCase_7 =:= 'fsqrt-s'; AlCase_7 =:= 'fmadd-s'; AlCase_7 =:= 'fmsub-s'; AlCase_7 =:= 'fcmp-s'; AlCase_7 =:= 'fmov-ss'; AlCase_7 =:= 'fmov-xs'; AlCase_7 =:= 'fcvt-ds'; AlCase_7 =:= 'fcvt-sd'; AlCase_7 =:= 'fcvt-sh'; AlCase_7 =:= 'fcvt-hs'; AlCase_7 =:= 'cnt-8b'; AlCase_7 =:= 'addv-8b'; AlCase_7 =:= 'v-add'; AlCase_7 =:= 'v-sub'; AlCase_7 =:= 'v-mul'; AlCase_7 =:= 'v-mla'; AlCase_7 =:= 'v-smin'; AlCase_7 =:= 'v-smax'; AlCase_7 =:= 'v-cmeq'; AlCase_7 =:= 'v-cmgt'; AlCase_7 =:= 'v-fadd'; AlCase_7 =:= 'v-fsub'; AlCase_7 =:= 'v-fmul'; AlCase_7 =:= 'v-fdiv'; AlCase_7 =:= 'v-fsqrt'; AlCase_7 =:= 'v-fmla'; AlCase_7 =:= 'v-fmls'; AlCase_7 =:= 'v-fcmeq'; AlCase_7 =:= 'v-fcmgt'; AlCase_7 =:= 'v-orr'; AlCase_7 =:= 'v-and'; AlCase_7 =:= 'v-eor'; AlCase_7 =:= 'v-bsl'; AlCase_7 =:= 'v-mov'; AlCase_7 =:= 'v-fcvtl'; AlCase_7 =:= 'v-fcvtl2'; AlCase_7 =:= 'v-sxtl'; AlCase_7 =:= 'v-ushr'; AlCase_7 =:= 'v-usra'; AlCase_7 =:= 'v-addv'; AlCase_7 =:= 'v-sminv'; AlCase_7 =:= 'v-smaxv'; AlCase_7 =:= 'v-addp-d'; AlCase_7 =:= 'v-faddp-d'; AlCase_7 =:= 'v-dup-elt'; AlCase_7 =:= 'v-dup-s'; AlCase_7 =:= 'v-dup-d'; AlCase_7 =:= 'v-movi0'; AlCase_7 =:= 'fmov-di'; AlCase_7 =:= 'v-smull-h8'; AlCase_7 =:= 'v-smull2-h8'; AlCase_7 =:= 'v-smull-s4'; AlCase_7 =:= 'v-smull2-s4'; AlCase_7 =:= 'v-addp-s4'; AlCase_7 =:= 'v-saddlp-s4'; AlCase_7 =:= 'v-sdot-s4'; AlCase_7 =:= 'v-zip1-d'; AlCase_7 =:= 'v-umov-b'; AlCase_7 =:= 'v-umov-h'; AlCase_7 =:= 'v-umov-s'; AlCase_7 =:= 'v-umov-d'; AlCase_7 =:= 'v-smov-b'; AlCase_7 =:= 'v-smov-h'; AlCase_7 =:= 'v-smov-s'; AlCase_7 =:= 'v-fcvtl-h'; AlCase_7 =:= 'v-fcvtl2-h'; AlCase_7 =:= 'v-fcvtn-h'; AlCase_7 =:= 'v-fcvtn2-h'; AlCase_7 =:= 'v-rev32'; AlCase_7 =:= 'v-sha1c'; AlCase_7 =:= 'v-sha1p'; AlCase_7 =:= 'v-sha1m'; AlCase_7 =:= 'v-sha1su0'; AlCase_7 =:= 'v-sha1h'; AlCase_7 =:= 'v-sha1su1'; AlCase_7 =:= 'v-sha256h'; AlCase_7 =:= 'v-sha256h2'; AlCase_7 =:= 'v-sha256su0'; AlCase_7 =:= 'v-sha256su1' -> 0;
        movk -> xav_a64_reg_bit(xav_i1(Ins), nil);
        AlCase_8 when AlCase_8 =:= 'add-i12'; AlCase_8 =:= 'sub-i12'; AlCase_8 =:= 'adds-i'; AlCase_8 =:= 'adds-i12'; AlCase_8 =:= 'subs-i'; AlCase_8 =:= 'subs-i12' -> xav_a64_reg_bit(xav_i2(Ins), true);
        AlCase_9 when AlCase_9 =:= 'add-ext'; AlCase_9 =:= 'sub-ext' -> (xav_a64_reg_bit(xav_i2(Ins), true) bor xav_a64_reg_bit(xav_i3(Ins), nil));
        AlCase_10 when AlCase_10 =:= 'cmp-i12'; AlCase_10 =:= 'cmn-i'; AlCase_10 =:= 'cmn-i12' -> xav_a64_reg_bit(xav_i1(Ins), true);
        'cmp-sp' -> (xav_a64_reg_bit(xav_i1(Ins), true) bor xav_a64_reg_bit(xav_i2(Ins), nil));
        AlCase_11 when AlCase_11 =:= clz; AlCase_11 =:= rbit; AlCase_11 =:= rev; AlCase_11 =:= rev32; AlCase_11 =:= 'fmov-dx'; AlCase_11 =:= 'fmov-sx'; AlCase_11 =:= 'scvtf-dx'; AlCase_11 =:= 'ror-i32'; AlCase_11 =:= 'ror-i64'; AlCase_11 =:= 'and-bm0'; AlCase_11 =:= 'orr-bm0'; AlCase_11 =:= 'eor-bm0' -> xav_a64_reg_bit(xav_i2(Ins), nil);
        'v-dup-gpr' -> xav_a64_reg_bit(xav_i3(Ins), nil);
        AlCase_12 when AlCase_12 =:= 'add-r-lsl'; AlCase_12 =:= 'add-r-lsr'; AlCase_12 =:= 'add-r-asr'; AlCase_12 =:= 'sub-r-lsl'; AlCase_12 =:= 'sub-r-lsr'; AlCase_12 =:= 'sub-r-asr'; AlCase_12 =:= 'orn-r'; AlCase_12 =:= 'and-r-lsl'; AlCase_12 =:= 'and-r-lsr'; AlCase_12 =:= 'and-r-asr'; AlCase_12 =:= 'orr-r-lsl'; AlCase_12 =:= 'orr-r-lsr'; AlCase_12 =:= 'orr-r-asr'; AlCase_12 =:= 'eor-r-lsl'; AlCase_12 =:= 'eor-r-lsr'; AlCase_12 =:= 'eor-r-asr'; AlCase_12 =:= smulh; AlCase_12 =:= umulh; AlCase_12 =:= sdiv; AlCase_12 =:= udiv; AlCase_12 =:= udiv32; AlCase_12 =:= lslv; AlCase_12 =:= lsrv; AlCase_12 =:= asrv; AlCase_12 =:= rorv; AlCase_12 =:= rorv32; AlCase_12 =:= crc32cb; AlCase_12 =:= crc32ch; AlCase_12 =:= crc32cw; AlCase_12 =:= crc32cx; AlCase_12 =:= csinc; AlCase_12 =:= csinv; AlCase_12 =:= csneg -> (xav_a64_reg_bit(xav_i2(Ins), nil) bor xav_a64_reg_bit(xav_i3(Ins), nil));
        AlCase_13 when AlCase_13 =:= madd; AlCase_13 =:= msub -> (xav_a64_reg_bit(xav_i2(Ins), nil) bor (xav_a64_reg_bit(xav_i3(Ins), nil) bor xav_a64_reg_bit(xav_i4(Ins), nil)));
        AlCase_14 when AlCase_14 =:= 'cmp-r'; AlCase_14 =:= 'cmp-r-asr63'; AlCase_14 =:= 'cmp-r-lsl'; AlCase_14 =:= 'cmp-r-lsr'; AlCase_14 =:= 'cmp-r-asr'; AlCase_14 =:= 'tst-r'; AlCase_14 =:= 'tst-r-lsl'; AlCase_14 =:= 'tst-r-lsr'; AlCase_14 =:= 'tst-r-asr' -> (xav_a64_reg_bit(xav_i1(Ins), nil) bor xav_a64_reg_bit(xav_i2(Ins), nil));
        AlCase_15 when AlCase_15 =:= 'ccmp-i'; AlCase_15 =:= 'tst-bm'; AlCase_15 =:= 'tst-bm0'; AlCase_15 =:= cbz; AlCase_15 =:= cbnz; AlCase_15 =:= tbz; AlCase_15 =:= tbnz; AlCase_15 =:= br; AlCase_15 =:= blr; AlCase_15 =:= 'adr-str-x'; AlCase_15 =:= 'str-w'; AlCase_15 =:= 'str-h'; AlCase_15 =:= 'str-b'; AlCase_15 =:= 'stur-w'; AlCase_15 =:= 'stur-h'; AlCase_15 =:= 'stur-b'; AlCase_15 =:= 'stlr-x'; AlCase_15 =:= 'stlr-w'; AlCase_15 =:= 'stlr-h'; AlCase_15 =:= 'stlr-b'; AlCase_15 =:= 'str-rx'; AlCase_15 =:= 'str-rw'; AlCase_15 =:= 'str-rh'; AlCase_15 =:= 'str-rb' -> xav_a64_reg_bit(xav_i1(Ins), nil);
        'stp-pre' -> (xav_a64_reg_bit(xav_i1(Ins), nil) bor xav_a64_reg_bit(xav_i2(Ins), nil));
        AlCase_16 when AlCase_16 =:= 'stlxr-x'; AlCase_16 =:= 'stlxr-w'; AlCase_16 =:= 'stlxr-h'; AlCase_16 =:= 'stlxr-b' -> xav_a64_reg_bit(xav_i2(Ins), nil);
        AlCase_17 when AlCase_17 =:= 'casal-x'; AlCase_17 =:= 'casal-w'; AlCase_17 =:= 'casal-h'; AlCase_17 =:= 'casal-b' -> (xav_a64_reg_bit(xav_i1(Ins), nil) bor xav_a64_reg_bit(xav_i2(Ins), nil));
        AlCase_18 when AlCase_18 =:= 'ldaddal-x'; AlCase_18 =:= 'ldaddal-w'; AlCase_18 =:= 'ldaddal-h'; AlCase_18 =:= 'ldaddal-b'; AlCase_18 =:= 'swpal-x'; AlCase_18 =:= 'swpal-w'; AlCase_18 =:= 'swpal-h'; AlCase_18 =:= 'swpal-b'; AlCase_18 =:= 'ldsetal-x'; AlCase_18 =:= 'ldsetal-w'; AlCase_18 =:= 'ldclral-x'; AlCase_18 =:= 'ldclral-w' -> xav_a64_reg_bit(xav_i1(Ins), nil);
        _ -> 0
    end.

%% Construct a 32-slot AArch64 abstract state vector:
%%   0:sp-off 1:framed 2:fp-saved 3:fp-off 4:cs-dirty (bits 0..6 x19..x25, 7..14 d8..d15)
%%   5:cs-saves (keys 19..25 GPR, 108..115 d8..d15) 6:ubnds 7:um 8:hp-pre 9:hp-cand 10:hp-rem 11:clo-m 12:clofn-m
%%   13:consts 14:tc-ptrs 15:stk-ptrs 16:unk-m 17:ctop-m 18:ccand-m 19:crec-m
%%   20:flags 21:x9-save-sp (0 when unsaved, else exact negative sp-off of saved x9)
%%   22:elig-m (closure-eligible GPRs) 23:eslots (stack words: bit 1 eligible, bit 2 static-address tainted, bit 4
%%      a spilled dead scratch register, xav-a64-dead-spill-p)
%%   24:tcf (TC words written here: bit 1 forged / not eligible, bit 2 static-address tainted)
%%   25:sa-m (GPRs holding or derived from a static label address)
%%   26:hstk (own installed catch handlers: nil never installed, (h (blk sp fp) ...) innermost first, or unk)
%%   27:ftop-m (GPRs holding the current catch top, loaded from [x28 + 208] since the last catch-top store or call)
%%   28:fsa-m (FP/SIMD registers v0..v31 holding bits derived from a static label address)
%%   29:fuel-m (sandbox fuel copies, xav-a64-step-fuel: bits 0..29 x0..x29 equal [x28 + 328], bits 30..59 x0..x29
%%      hold it minus a positive immediate)
%%   30:env-w (closure-environment identity, xav-a64-step-env: bits 0..28 Q (x0..x28 other than x9 known bit-identical
%%      to x9), bits 29..57 WR (clofn-m code words of a guarded closure bit-identical to the current x9), bit 58 EN (x9
%%      still holds the closure an x9 reader was entered with, xav-a64-env-en-p)) 31:hdlv (xav-a64-hdlv-post)
%%   32:us (allocated but unwritten stack bytes as ascending disjoint entry-SP-relative `(lo . hi)` ranges, xav-a64-step-us)
%%   33:cd-m (call-clobbered-dead GPR bitmask for x0..x30, mirroring x86-64 slot 13, xav-a64-step-cd)
%%   flags (20): 1 after rt_alloc, 2 x9 verified non-null catch top, 4 x9 spilled, 8 catch top proven null (ztop), 16 mv-marker cleared
% local
% -spec xav_a64_mk_st(integer(), any(), any(), integer(), integer(), xai_int_int_map(), xai_int_int_map(), integer(), xai_int_int_map(), integer(), integer(), integer(), integer(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer(), integer(), integer(), integer(), integer(), integer(), integer(), xai_int_int_map(), xai_int_int_map(), integer(), any(), integer(), integer(), integer(), integer(), integer(), any(), integer()) -> list().
xav_a64_mk_st(SpOff, Framed, FpSaved, FpOff, CsDirty, CsSaves, Ubnds, Um, HpPre, HpCand, HpRem, CloM, ClofnM, Consts, TcPtrs, StkPtrs, UnkM, CtopM, CcandM, CrecM, Flags, X9SaveSp, EligM, Eslots, Tcf, SaM, Hstk, FtopM, FsaM, FuelM, EnvW, Hdlv, Us, CdM) ->
    al_vec([
        SpOff,
        Framed,
        FpSaved,
        FpOff,
        CsDirty,
        CsSaves,
        Ubnds,
        Um,
        HpPre,
        HpCand,
        HpRem,
        CloM,
        ClofnM,
        Consts,
        TcPtrs,
        StkPtrs,
        UnkM,
        CtopM,
        CcandM,
        CrecM,
        Flags,
        X9SaveSp,
        EligM,
        Eslots,
        Tcf,
        SaM,
        Hstk,
        FtopM,
        FsaM,
        FuelM,
        EnvW,
        Hdlv,
        Us,
        CdM
    ]).

%% Return the initial AArch64 entry state (sp-off=0, unframed, all callee-saved clean, x28 -> TC+0, only the
%% parameter registers x0..x7 closure-eligible).
% local
% -spec xav_a64_entry_st() -> list().
xav_a64_entry_st() ->
    xav_a64_mk_st(
        0,
        nil,
        nil,
        0,
        0,
        #{},
        #{},
        0,
        #{},
        0,
        0,
        0,
        0,
        #{},
        al_put(#{}, 28, 0),
        #{},
        0,
        0,
        0,
        0,
        31744,
        0,
        255,
        #{},
        #{},
        0,
        nil,
        0,
        0,
        0,
        0,
        0,
        nil,
        0
    ).

%% True when catch-handler stack `h` may hold a record this function installed (or is unknown), so the frame must not
%% be left and a potential throw reaches one of its handlers.
% local
% -spec xav_a64_hstk_live_p(any()) -> boolean().
xav_a64_hstk_live_p(H) ->
    ((H =:= unk) orelse ((is_list(H) andalso H =/= []) andalso al_pairp(al_cdr(H)))).

%% Merge two catch-handler stacks at a CFG join: equal stacks stay, two empty ones become installed-before `(h)`, and
%% any other pair is a mismatch (`unk`, which the caller rejects).
% local
xav_a64_hstk_merge(A, B) ->
    case (A =:= B) of
        true -> A;
        false -> case ((not al_truthy(xav_a64_hstk_live_p(A))) andalso (not al_truthy(xav_a64_hstk_live_p(B)))) of
            true -> [h];
            false -> unk
        end
    end.

%% Intersect two `int -> int` maps keeping only keys mapped to the exact same value on both sides.
% local
% -spec xav_a64_map_eq_inter_loop(xai_int_list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map()) -> xai_int_int_map().
xav_a64_map_eq_inter_loop(Ks, A, B, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            case (maps:is_key(K, B) andalso (maps:get(K, A, nil) =:= maps:get(K, B, nil))) of
                true -> xav_a64_map_eq_inter_loop(al_cdr(Ks), A, B, al_put(Acc, K, maps:get(K, A, nil)));
                false -> xav_a64_map_eq_inter_loop(al_cdr(Ks), A, B, Acc)
            end
    end.

%% Compare two `int -> int` maps by pointer identity, length, then entries (every entry of `a` in `b` with the same
%% value: an unordered map-fold, so no sorted key list is built).
% local
% -spec xav_a64_imap_eq_p(xai_int_int_map(), xai_int_int_map()) -> boolean().
xav_a64_imap_eq_p(A, B) ->
    case (A =:= B) of
        true -> true;
        false -> case (not (al_len(A) =:= al_len(B))) of
            true -> nil;
            false -> case (al_len(A) =:= 0) of
                true -> true;
                false -> al_map_fold(fun(Acc, K, V) -> case al_truthy(Acc) of
        true ->
            (maps:is_key(K, B) andalso (V =:= maps:get(K, B, nil)));
        false -> nil
    end end, true, A)
            end
        end
    end.

%% Merge two AArch64 unsigned upper-bound maps (`r in 0..30`, bitmask `um`), keeping `max` on common regs.
% local
% -spec xav_a64_ubnd_merge_loop(xai_int_list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer()) -> {xai_int_int_map(), integer()}.
xav_a64_ubnd_merge_loop(Ks, U1, U2, Acc, Am) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Acc, Am};
        false ->
            R = al_car(Ks),
            case maps:is_key(R, U2) of
                true ->
                    V1 = maps:get(R, U1, nil),
                    V2 = maps:get(R, U2, nil),
                    case ((not (V1 =:= V2)) andalso ((V1 >= 2147483648) orelse (V2 >= 2147483648))) of
                        true -> xav_a64_ubnd_merge_loop(al_cdr(Ks), U1, U2, Acc, Am);
                        false ->
                            xav_a64_ubnd_merge_loop(
                                al_cdr(Ks),
                                U1,
                                U2,
                                al_put(Acc, R, case (V2 > V1) of
                                    true -> V2;
                                    false -> V1
                                end),
                                (Am bor xav_bit(R))
                            )
                    end;
                false -> xav_a64_ubnd_merge_loop(al_cdr(Ks), U1, U2, Acc, Am)
            end
    end.

%% Delete every GPR in 31-bit mask `kill` from an `int -> int` map.
% local
% -spec xav_a64_del_mask_loop(xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_del_mask_loop(M, Kill, R) ->
    case ((Kill =:= 0) orelse (al_len(M) =:= 0)) of
        true -> M;
        false -> case ((Kill band 1) =:= 0) of
            true -> xav_a64_del_mask_loop(M, (Kill bsr 1), al_wrap((R + 1)));
            false -> xav_a64_del_mask_loop(maps:remove(R, M), (Kill bsr 1), al_wrap((R + 1)))
        end
    end.

%% Clear bitmask `kill` from `(ubnds, um)` for GPRs `0..30`.
% local
% -spec xav_a64_ubnd_kill(xai_int_int_map(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_a64_ubnd_kill(Ubnds, Um, Kill) ->
    K = (Um band Kill),
    case (K =:= 0) of
        true -> {values, Ubnds, Um};
        false -> {values, xav_a64_del_mask_loop(Ubnds, K, 0), (Um band (K bxor 2147483647))}
    end.

%% Tighten GPR `r`'s exclusive unsigned upper bound (`0 <= unsigned(r) < u`, `u > 0`).
% local
% -spec xav_a64_ubnd_tighten(xai_int_int_map(), integer(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_a64_ubnd_tighten(Ubnds, Um, R, U) ->
    case ((R < 0) orelse (R >= 31) orelse (U =< 0)) of
        true -> {values, Ubnds, Um};
        false ->
            Bit = xav_bit(R),
            case (not ((Um band Bit) =:= 0)) of
                true ->
                    case (U < maps:get(R, Ubnds, nil)) of
                        true -> {values, al_put(Ubnds, R, U), Um};
                        false -> {values, Ubnds, Um}
                    end;
                false -> {values, al_put(Ubnds, R, U), (Um bor Bit)}
            end
    end.

%% Exact structural equality of two AArch64 abstract states.
% local
% -spec xav_a64_st_eq_p(list(), list()) -> boolean().
xav_a64_st_eq_p(A, B) ->
    case (A =:= B) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (al_at(A, 0) =:= al_at(B, 0)) of
                true ->
                    case (al_at(A, 1) =:= al_at(B, 1)) of
                        true ->
                            case (al_at(A, 2) =:= al_at(B, 2)) of
                                true ->
                                    case (al_at(A, 3) =:= al_at(B, 3)) of
                                        true ->
                                            case (al_at(A, 4) =:= al_at(B, 4)) of
                                                true ->
                                                    case (al_at(A, 7) =:= al_at(B, 7)) of
                                                        true ->
                                                            case (al_at(A, 9) =:= al_at(B, 9)) of
                                                                true ->
                                                                    case (al_at(A, 10) =:= al_at(B, 10)) of
                                                                        true ->
                                                                            case (al_at(A, 11) =:= al_at(B, 11)) of
                                                                                true ->
                                                                                    case (al_at(A, 12) =:= al_at(B, 12)) of
                                                                                        true ->
                                                                                            case (al_at(A, 16) =:= al_at(B, 16)) of
                                                                                                true ->
                                                                                                    case (al_at(A, 17) =:= al_at(B, 17)) of
                                                                                                        true ->
                                                                                                            case (al_at(A, 18) =:= al_at(B, 18)) of
                                                                                                                true ->
                                                                                                                    case (al_at(A, 19) =:= al_at(B, 19)) of
                                                                                                                        true ->
                                                                                                                            case (al_at(A, 20) =:= al_at(B, 20)) of
                                                                                                                                true ->
                                                                                                                                    case (al_at(A, 21) =:= al_at(B, 21)) of
                                                                                                                                        true ->
                                                                                                                                            case (al_at(A, 22) =:= al_at(B, 22)) of
                                                                                                                                                true ->
                                                                                                                                                    case (al_at(A, 25) =:= al_at(B, 25)) of
                                                                                                                                                        true ->
                                                                                                                                                            case ((al_at(A, 26) =:= al_at(B, 26)) orelse (al_at(A, 26) =:= al_at(B, 26))) of
                                                                                                                                                                true ->
                                                                                                                                                                    case (al_at(A, 27) =:= al_at(B, 27)) of
                                                                                                                                                                        true ->
                                                                                                                                                                            case (al_at(A, 28) =:= al_at(B, 28)) of
                                                                                                                                                                                true ->
                                                                                                                                                                                    case (al_at(A, 29) =:= al_at(B, 29)) of
                                                                                                                                                                                        true ->
                                                                                                                                                                                            case (al_at(A, 30) =:= al_at(B, 30)) of
                                                                                                                                                                                                true ->
                                                                                                                                                                                                    case (al_at(A, 31) =:= al_at(B, 31)) of
                                                                                                                                                                                                        true ->
                                                                                                                                                                                                            case (al_at(A, 33) =:= al_at(B, 33)) of
                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                    case ((al_at(A, 32) =:= al_at(B, 32)) orelse (al_at(A, 32) =:= al_at(B, 32))) of
                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                            case ((al_at(A, 23) =:= al_at(B, 23)) orelse
                                                                                                                                                                                                                                al_truthy(xav_a64_imap_eq_p(al_at(A, 23), al_at(B, 23)))) of
                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                    case ((al_at(A, 24) =:= al_at(B, 24)) orelse
                                                                                                                                                                                                                                        al_truthy(xav_a64_imap_eq_p(al_at(A, 24), al_at(B, 24)))) of
                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                            case ((al_at(A, 5) =:= al_at(B, 5)) orelse al_truthy(xav_a64_imap_eq_p(al_at(A, 5), al_at(B, 5)))) of
                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                    case ((al_at(A, 6) =:= al_at(B, 6)) orelse al_truthy(xav_a64_imap_eq_p(al_at(A, 6), al_at(B, 6)))) of
                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                            case ((al_at(A, 8) =:= al_at(B, 8)) orelse al_truthy(xav_a64_imap_eq_p(al_at(A, 8), al_at(B, 8)))) of
                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                    case ((al_at(A, 13) =:= al_at(B, 13)) orelse
                                                                                                                                                                                                                                                                        al_truthy(xav_a64_imap_eq_p(al_at(A, 13), al_at(B, 13)))) of
                                                                                                                                                                                                                                                                        true ->
                                                                                                                                                                                                                                                                            case ((al_at(A, 14) =:= al_at(B, 14)) orelse
                                                                                                                                                                                                                                                                                al_truthy(xav_a64_imap_eq_p(al_at(A, 14), al_at(B, 14)))) of
                                                                                                                                                                                                                                                                                true ->
                                                                                                                                                                                                                                                                                    case (al_at(A, 15) =:= al_at(B, 15)) of
                                                                                                                                                                                                                                                                                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                                                                                                                                                                                                                                        _ ->
                                                                                                                                                                                                                                                                                            xav_a64_imap_eq_p(al_at(A, 15), al_at(B, 15))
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
    end.

%% Collect bitmask of keys in `ks` that are missing from `other`, for union tainting at CFG merge.
% local
% -spec xav_a64_ptr_only_b_loop(xai_int_list(), xai_int_int_map(), integer()) -> integer().
xav_a64_ptr_only_b_loop(Ks, Other, Unk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Unk;
        false ->
            K = al_car(Ks),
            xav_a64_ptr_only_b_loop(
                al_cdr(Ks),
                Other,
                case maps:is_key(K, Other) of
                    true -> Unk;
                    false -> (Unk bor xav_bit(K))
                end
            )
    end.

%% Merge two `tc-ptrs` or `stk-ptrs` maps over their key UNION: identical offsets stay exact; one-sided or
%% disagreeing keys are tainted into `unk` (with `crec-keep` masking registers proven valid catch records on both edges).
% local
% -spec xav_a64_ptr_merge_a(xai_int_list(), xai_int_int_map(), xai_int_int_map(), integer(), xai_int_int_map(), integer()) -> {xai_int_int_map(), integer()}.
xav_a64_ptr_merge_a(Ks, A, B, CrecKeep, Acc, Unk) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> {values, Acc, Unk};
        false ->
            K = al_car(Ks),
            case (maps:is_key(K, B) andalso (maps:get(K, A, nil) =:= maps:get(K, B, nil))) of
                true -> xav_a64_ptr_merge_a(al_cdr(Ks), A, B, CrecKeep, al_put(Acc, K, maps:get(K, A, nil)), Unk);
                false -> case (not ((CrecKeep band xav_bit(K)) =:= 0)) of
                    true -> xav_a64_ptr_merge_a(al_cdr(Ks), A, B, CrecKeep, Acc, Unk);
                    false -> xav_a64_ptr_merge_a(al_cdr(Ks), A, B, CrecKeep, Acc, (Unk bor xav_bit(K)))
                end
            end
    end.

%% Collect bitmask of GPRs mapped to exact catch-record base offset `8704` in `tc-ptrs`.
% local
% -spec xav_a64_tc_crec_mask(xai_int_list(), xai_int_int_map(), integer()) -> integer().
xav_a64_tc_crec_mask(Ks, Tc, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            xav_a64_tc_crec_mask(
                al_cdr(Ks),
                Tc,
                case (maps:get(K, Tc, nil) =:= 8704) of
                    true -> (Acc bor xav_bit(K));
                    false -> Acc
                end
            )
    end.

%% Merge two AArch64 abstract states at a CFG join; fails closed when stack depth or frame status disagrees.
% local
% -spec xav_a64_st_merge(list(), list(), string(), integer()) -> {boolean(), list(), string()}.
xav_a64_st_merge(A, B, FnName, Blk) ->
    case (not ((al_at(A, 0) =:= al_at(B, 0)) andalso
        (al_at(A, 1) =:= al_at(B, 1)) andalso
        (al_at(A, 2) =:= al_at(B, 2)) andalso
        (al_at(A, 3) =:= al_at(B, 3)))) of
        true -> {values, nil, A, (FnName ++ "@B" ++ al_str(Blk) ++ ": stack/frame mismatch at CFG merge (sp=" ++ al_str(al_at(A, 0)) ++ " vs " ++ al_str(al_at(B, 0)) ++ ", framed=" ++ al_str(al_at(A, 1)) ++ " vs " ++ al_str(al_at(B, 1)) ++ ")")};
        false -> case al_truthy(xav_a64_st_eq_p(A, B)) of
            true -> {values, true, A, ""};
            false -> case (xav_a64_hstk_merge(al_at(A, 26), al_at(B, 26)) =:= unk) of
                true -> {values, nil, A, (FnName ++ "@B" ++ al_str(Blk) ++ ": catch handler stack mismatch at CFG merge")};
                false -> {values, Nu, Num} = case (al_at(A, 6) =:= al_at(B, 6)) of
                    true -> {values, al_at(A, 6), al_at(A, 7)};
                    false -> case ((al_at(A, 7) band al_at(B, 7)) =:= 0) of
                        true -> {values, #{}, 0};
                        false -> xav_a64_ubnd_merge_loop(maps:keys(al_at(A, 6)), al_at(A, 6), al_at(B, 6), #{}, 0)
                    end
                end,
                CrecA = (al_at(A, 19) bor case ((al_at(A, 20) band 8) =:= 0) of
    true -> 0;
    false -> xav_a64_tc_crec_mask(maps:keys(al_at(A, 14)), al_at(A, 14), 0)
end),
                CrecB = (al_at(B, 19) bor case ((al_at(B, 20) band 8) =:= 0) of
    true -> 0;
    false -> xav_a64_tc_crec_mask(maps:keys(al_at(B, 14)), al_at(B, 14), 0)
end),
                Ncrec = (CrecA band CrecB),
                NotCrec = (Ncrec bxor 2147483647),
                DiffBm = (((al_at(A, 17) bxor al_at(B, 17)) bor ((al_at(A, 18) bxor al_at(B, 18)) bor (CrecA bxor CrecB))) band NotCrec),
                Unk0 = (((al_at(A, 16) bor al_at(B, 16)) band NotCrec) bor DiffBm),
                {values, Ntc, Unk1b} = case (al_at(A, 14) =:= al_at(B, 14)) of
                    true -> {values, al_at(A, 14), (Unk0 band NotCrec)};
                    false ->
                        {values, Ntc0, Unk1} = xav_a64_ptr_merge_a(maps:keys(al_at(A, 14)), al_at(A, 14), al_at(B, 14), Ncrec, #{}, Unk0),
                        {values, Ntc0, (xav_a64_ptr_only_b_loop(maps:keys(al_at(B, 14)), al_at(A, 14), Unk1) band NotCrec)}
                end,
                {values, Nstk, Unk3} = case (al_at(A, 15) =:= al_at(B, 15)) of
                    true -> {values, al_at(A, 15), Unk1b};
                    false ->
                        {values, Nstk0, Unk2} = xav_a64_ptr_merge_a(maps:keys(al_at(A, 15)), al_at(A, 15), al_at(B, 15), 0, #{}, Unk1b),
                        {values, Nstk0, xav_a64_ptr_only_b_loop(maps:keys(al_at(B, 15)), al_at(A, 15), Unk2)}
                end,
                CsSaves = case (al_at(A, 5) =:= al_at(B, 5)) of
                    true -> al_at(A, 5);
                    false -> case ((al_len(al_at(A, 5)) =:= 0) orelse (al_len(al_at(B, 5)) =:= 0)) of
                        true -> #{};
                        false -> xav_a64_map_eq_inter_loop(maps:keys(al_at(A, 5)), al_at(A, 5), al_at(B, 5), #{})
                    end
                end,
                HpPre = xav_a64_hp_pre_merge(al_at(A, 8), al_at(B, 8)),
                Consts0 = case (al_at(A, 13) =:= al_at(B, 13)) of
                    true -> al_at(A, 13);
                    false -> case ((al_len(al_at(A, 13)) =:= 0) orelse (al_len(al_at(B, 13)) =:= 0)) of
                        true -> #{};
                        false -> xav_a64_map_eq_inter_loop(maps:keys(al_at(A, 13)), al_at(A, 13), al_at(B, 13), #{})
                    end
                end,
                Consts = xav_a64_merge_disc_consts(
                    Consts0,
                    al_at(A, 13),
                    al_at(B, 13),
                    al_at(A, 23),
                    al_at(B, 23),
                    al_at(A, 25),
                    al_at(B, 25)
                ),
                HpRem = case (al_at(A, 10) < al_at(B, 10)) of
                    true -> al_at(A, 10);
                    false -> al_at(B, 10)
                end,
                SameX9s = ((al_at(A, 21) < 0) andalso (al_at(A, 21) =:= al_at(B, 21))),
                Nx9s = case al_truthy(SameX9s) of
                    true -> al_at(A, 21);
                    false -> 0
                end,
                Nflags = xav_a64_flags_merge(al_at(A, 20), al_at(B, 20), SameX9s),
                {values, Nelig, Neslots, Ntcf} = xav_a64_elig_merge(A, B),
                {values, true, xav_a64_mk_st(
    al_at(A, 0),
    al_at(A, 1),
    al_at(A, 2),
    al_at(A, 3),
    (al_at(A, 4) bor al_at(B, 4)),
    CsSaves,
    Nu,
    Num,
    HpPre,
    (al_at(A, 9) band al_at(B, 9)),
    HpRem,
    (al_at(A, 11) band al_at(B, 11)),
    (al_at(A, 12) band al_at(B, 12)),
    Consts,
    Ntc,
    Nstk,
    Unk3,
    (al_at(A, 17) band al_at(B, 17)),
    (al_at(A, 18) band al_at(B, 18)),
    Ncrec,
    Nflags,
    Nx9s,
    Nelig,
    Neslots,
    Ntcf,
    (al_at(A, 25) bor al_at(B, 25)),
    xav_a64_hstk_merge(al_at(A, 26), al_at(B, 26)),
    (al_at(A, 27) band al_at(B, 27)),
    (al_at(A, 28) bor al_at(B, 28)),
    (al_at(A, 29) band al_at(B, 29)),
    (al_at(A, 30) band al_at(B, 30)),
    xav_a64_hdlv_merge(A, B),
    xav_us_union(al_at(A, 32), al_at(B, 32)),
    (al_at(A, 33) bor al_at(B, 33))
), ""}
            end
        end
    end.

%% Return true when byte span `[elo, ehi)` is completely contained within audited public writable Thread-Context
%% (`x28`) slots (Appendix B of docs/AIR.md: 200=extra-argc, 208=catch-top, 216=mv-count, 224=mv-marker,
%% 232..263=mv-roots, 328=sandbox-fuel, 512..8703=extra-args [zero control/cap fields], 8704..8735=initial
%% catch frame; FFI slots 70016/70024/70056 forbidden under --strict-unpriv). Rejects wide stores spilling out.
% local
% -spec xav_a64_tc_store_span_ok_p(integer(), integer(), boolean()) -> boolean().
xav_a64_tc_store_span_ok_p(Elo, Ehi, StrictP) ->
    W = al_wrap((Ehi - Elo)),
    (((W =:= 8) andalso
            ((Elo =:= 200) orelse
                (Elo =:= 208) orelse
                (Elo =:= 216) orelse
                (Elo =:= 224) orelse
                (Elo =:= 328) orelse
                ((not al_truthy(StrictP)) andalso
                    ((Elo =:= 70016) orelse (Elo =:= 70024) orelse (Elo =:= 70056))))) orelse
        ((Elo >= 232) andalso (Ehi =< 264) andalso ((Elo band 7) =:= 0)) orelse
        ((Elo >= 512) andalso (Ehi =< 8704) andalso ((Elo band 7) =:= 0)) orelse
        ((Elo >= 8704) andalso (Ehi =< 8736) andalso ((Elo band 7) =:= 0))).

%% Compute `[lo, hi)` byte bounds of a memory store relative to its base register, or `(values nil -1 0 0)`.
% local
% -spec xav_a64_store_span(list()) -> {boolean(), integer(), integer(), integer()}.
xav_a64_store_span(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stur-d'; AlCase_1 =:= 'str-d' -> O = xav_i3(Ins),
        {values, true, xav_i2(Ins), O, al_wrap((O + 8))};
        AlCase_2 when AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'str-s' -> O_1 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_1, al_wrap((O_1 + 4))};
        AlCase_3 when AlCase_3 =:= 'stur-h'; AlCase_3 =:= 'str-h' -> O_2 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_2, al_wrap((O_2 + 2))};
        AlCase_4 when AlCase_4 =:= 'stur-b'; AlCase_4 =:= 'str-b' -> O_3 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_3, al_wrap((O_3 + 1))};
        AlCase_5 when AlCase_5 =:= 'stur-q'; AlCase_5 =:= 'str-q' -> O_4 = xav_i3(Ins),
        {values, true, xav_i2(Ins), O_4, al_wrap((O_4 + 16))};
        AlCase_6 when AlCase_6 =:= 'stp-off'; AlCase_6 =:= 'stp-d-off' -> O_5 = al_wrap((8 * xav_i4(Ins))),
        {values, true, xav_i3(Ins), O_5, al_wrap((O_5 + 16))};
        'stp-q-off' -> O_6 = al_wrap((16 * xav_i4(Ins))),
        {values, true, xav_i3(Ins), O_6, al_wrap((O_6 + 32))};
        'stp-pre' -> O_7 = al_wrap((8 * xav_i4(Ins))),
        {values, true, xav_i3(Ins), O_7, al_wrap((O_7 + 16))};
        _ -> {values, nil, -1, 0, 0}
    end.

%% Return the index register `Rm` of a register-offset load or store (`ldr-r*`, `ldrs*-r*`, `str-r*`), or -1. The
%% address is `Rn + (Rm << s)`, so with `s = 0` the index is as much an address operand as the base.
% local
% -spec xav_a64_dyn_index(list()) -> integer().
xav_a64_dyn_index(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'ldr-rx'; AlCase_1 =:= 'ldr-rw'; AlCase_1 =:= 'ldrsw-rx'; AlCase_1 =:= 'ldr-rh'; AlCase_1 =:= 'ldrsh-rx'; AlCase_1 =:= 'ldr-rb'; AlCase_1 =:= 'ldrsb-rx'; AlCase_1 =:= 'ldr-rd'; AlCase_1 =:= 'ldr-rs'; AlCase_1 =:= 'ldr-rq' -> xav_i3(Ins);
        _ -> -1
    end.

%% True when GPR `r` (0..30) holds a frame, stack, TC, catch or unknown-offset pointer (x28, x29, `tc-ptrs`, `stk-ptrs`,
%% `unk-m`, `ctop-m`, `ccand-m`, `crec-m`), which no indexed or atomic store may use as an address operand.
% local
% -spec xav_a64_frame_ptr_reg_p(integer(), list()) -> boolean().
xav_a64_frame_ptr_reg_p(R, St) ->
    ((R =:= 28) orelse
        (R =:= 29) orelse
        (R =:= 30) orelse
        maps:is_key(R, al_at(St, 14)) orelse
        maps:is_key(R, al_at(St, 15)) orelse
        ((R < 31) andalso
            (not (((al_at(St, 16) bor (al_at(St, 17) bor (al_at(St, 18) bor al_at(St, 19)))) band xav_bit(R)) =:= 0)))).

%% Return base register for an indexed or atomic store (`str-r*`, `stlr-*`, `stlxr-*`, LSE atomics), or -1.
% local
% -spec xav_a64_dyn_store_base(list()) -> integer().
xav_a64_dyn_store_base(Ins) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= 'str-rx'; AlCase_1 =:= 'str-rw'; AlCase_1 =:= 'str-rh'; AlCase_1 =:= 'str-rb'; AlCase_1 =:= 'str-rd'; AlCase_1 =:= 'str-rs'; AlCase_1 =:= 'str-rq'; AlCase_1 =:= 'stlr-x'; AlCase_1 =:= 'stlr-w'; AlCase_1 =:= 'stlr-h'; AlCase_1 =:= 'stlr-b' -> xav_i2(Ins);
        AlCase_2 when AlCase_2 =:= 'stlxr-x'; AlCase_2 =:= 'stlxr-w'; AlCase_2 =:= 'stlxr-h'; AlCase_2 =:= 'stlxr-b'; AlCase_2 =:= 'casal-x'; AlCase_2 =:= 'casal-w'; AlCase_2 =:= 'casal-h'; AlCase_2 =:= 'casal-b'; AlCase_2 =:= 'ldaddal-x'; AlCase_2 =:= 'ldaddal-w'; AlCase_2 =:= 'ldaddal-h'; AlCase_2 =:= 'ldaddal-b'; AlCase_2 =:= 'swpal-x'; AlCase_2 =:= 'swpal-w'; AlCase_2 =:= 'swpal-h'; AlCase_2 =:= 'swpal-b'; AlCase_2 =:= 'ldsetal-x'; AlCase_2 =:= 'ldsetal-w'; AlCase_2 =:= 'ldclral-x'; AlCase_2 =:= 'ldclral-w' -> xav_i3(Ins);
        _ -> -1
    end.

%% Return the bitmask of the GPR keys (0..30) of register map `m` (an unordered map-fold over its keys).
% local
% -spec xav_a64_map_bitmask(xai_int_int_map()) -> integer().
xav_a64_map_bitmask(M) ->
    case (al_len(M) =:= 0) of
        true -> 0;
        false ->
            al_map_fold(fun(Acc, R, _V) -> case ((R >= 0) andalso (R < 31)) of
        true -> (Acc bor xav_bit(R));
        false -> Acc
    end end, 0, M)
    end.

%% Return the bitmask of all GPRs (0..30) holding tracked or unknown TC/frame/stack/catch pointer provenance.
% local
% -spec xav_a64_all_ptr_mask(list()) -> integer().
xav_a64_all_ptr_mask(St) ->
    (1879048192 bor (al_at(St, 16) bor (al_at(St, 17) bor (al_at(St, 18) bor (al_at(St, 19) bor (case (al_len(al_at(St, 14)) =< 1) of
    true -> 0;
    false -> xav_a64_map_bitmask(al_at(St, 14))
end bor xav_a64_map_bitmask(al_at(St, 15)))))))).

%% Resolve a stack base register (`31`=SP, `29`=FP when framed, or `stk-ptrs`) to its entry-SP-relative offset.
% local
% -spec xav_a64_stk_base_off(integer(), list()) -> {boolean(), integer()}.
xav_a64_stk_base_off(Base, St) ->
    case (Base =:= 31) of
        true -> {values, true, al_at(St, 0)};
        false -> case ((Base =:= 29) andalso al_truthy(al_at(St, 1))) of
            true -> {values, true, al_at(St, 3)};
            false -> case maps:is_key(Base, al_at(St, 15)) of
                true -> {values, true, maps:get(Base, al_at(St, 15), nil)};
                false -> {values, nil, 0}
            end
        end
    end.

%% True when `[base + disp]` is the thread-context word at byte offset `off` in state `st` (through x28 or an exact
%% `tc-ptrs` copy of it).
% local
% -spec xav_a64_tc_off_p(list(), any(), any(), integer()) -> boolean().
xav_a64_tc_off_p(St, Base, Disp, Off) ->
    case al_truthy(fixnump(Base)) of
        true ->
            case al_truthy(fixnump(Disp)) of
                true ->
                    (((Base =:= 28) andalso (Disp =:= Off)) orelse
                        (maps:is_key(Base, al_at(St, 14)) andalso
                            (al_wrap((maps:get(Base, al_at(St, 14), nil) + Disp)) =:= Off)));
                false -> nil
            end;
        false -> nil
    end.

%% True when TC store `ins` at offset `elo` may write the sandbox fuel word: only a whole `str-x` / `stur-x` of a GPR
%% holding the current fuel minus a positive immediate (fuel-m bits 30..59), the compiler's fuel tick, so guest code
%% can never reset or raise its own budget (W6-A R3).
% local
% -spec xav_a64_fuel_store_ok_p(list(), list(), integer()) -> boolean().
xav_a64_fuel_store_ok_p(Ins, St, Elo) ->
    Rt = xav_i1(Ins),
    case ((al_car(Ins) =:= 'str-x') orelse (al_car(Ins) =:= 'stur-x')) of
        true ->
            case (Elo =:= 328) of
                true ->
                    case al_truthy(fixnump(Rt)) of
                        true ->
                            ((Rt < 30) andalso (not (((al_at(St, 29) bsr 30) band xav_bit(Rt)) =:= 0)));
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when local label `lbl` of `imap` starts a block whose first instruction calls or branches to
%% rt_sandbox_fuel_err (a cold fuel-exhaustion stub).
% local
% -spec xav_a64_fuel_stub_p(list(), any(), integer(), integer()) -> boolean().
xav_a64_fuel_stub_p(Imap, Lbl, I, N) ->
    case (I >= N) of
        true -> nil;
        false -> case al_truthy(begin
            Ins = al_at(Imap, I),
            ((al_car(Ins) =:= lbl) andalso (xav_lbl_key(xav_i1(Ins)) =:= xav_lbl_key(Lbl)))
        end) of
            true -> J = xav_a64_skip_lbl_idx(Imap, al_wrap((I + 1)), N),
            case (J < N) of
                true ->
                    begin
                        Nx = al_at(Imap, J),
                        (((al_car(Nx) =:= bl) orelse (al_car(Nx) =:= b)) andalso (xav_i1(Nx) =:= "rt_sandbox_fuel_err"))
                    end;
                false -> nil
            end;
            false -> xav_a64_fuel_stub_p(Imap, Lbl, al_wrap((I + 1)), N)
        end
    end.

%% First index at or after `i` (below `n`) of `imap` that is no `lbl` pseudo-instruction.
% local
% -spec xav_a64_skip_lbl_idx(list(), integer(), integer()) -> integer().
xav_a64_skip_lbl_idx(Imap, I, N) ->
    case ((I < N) andalso (al_car(al_at(Imap, I)) =:= lbl)) of
        true -> xav_a64_skip_lbl_idx(Imap, al_wrap((I + 1)), N);
        false -> I
    end.

%% Fuel tick shape check of instruction `i` of block `[s, ..)` in state `st` (before it): "" unless it stores to the
%% fuel word [x28 + 328] without the instruction before it being the `subs-i` that produced the stored register (its
%% flags reach the check) and the one after it `b.lt` to rt_sandbox_fuel_err or a cold stub calling it, the compiler
%% fuel tick; without that trap a guest could keep storing smaller budgets past zero until the signed fuel wraps.
% local
% -spec xav_a64_fuel_tick_err(list(), integer(), integer(), list(), string()) -> string().
xav_a64_fuel_tick_err(Imap, S, I, St, FnName) ->
    Ins = al_at(Imap, I),
    case (not (((al_car(Ins) =:= 'str-x') orelse (al_car(Ins) =:= 'stur-x')) andalso
        al_truthy(xav_a64_tc_off_p(St, xav_i2(Ins), xav_i3(Ins), 328)))) of
        true -> "";
        false ->
            N = al_len(Imap),
            Rt = xav_i1(Ins),
            Pv = case (I > S) of
                true -> al_at(Imap, al_wrap((I - 1)));
                false -> [none]
            end,
            Nx = case (al_wrap((I + 1)) < N) of
                true -> al_at(Imap, al_wrap((I + 1)));
                false -> [none]
            end,
            Tgt = case (al_car(Nx) =:= bcond) of
                true -> xav_i2(Nx);
                false -> nil
            end,
            case (not ((al_car(Pv) =:= 'subs-i') andalso (xav_i1(Pv) =:= Rt))) of
                true -> (FnName ++ "@" ++ al_str(I) ++ ": sandbox fuel [x28 + 328] store not directly after the subs-i of its fuel tick");
                false -> case (not ((al_car(Nx) =:= bcond) andalso
                    ((xav_i1(Nx) =:= "lt") orelse (xav_i1(Nx) =:= "l")) andalso
                    ((Tgt =:= "rt_sandbox_fuel_err") orelse al_truthy(xav_a64_fuel_stub_p(Imap, Tgt, 0, N))))) of
                    true -> (FnName ++ "@" ++ al_str(I) ++ ": sandbox fuel [x28 + 328] store not directly followed by the b.lt" ++ " rt_sandbox_fuel_err trap of its fuel tick");
                    false -> ""
                end
            end
    end.

%% Sandbox fuel copies (slot 29) after `ins` from state `st` (`wmask` its GPR write mask): bits 0..29 mark x0..x29
%% equal to the current fuel [x28 + 328] (a qword load of it, or a copy), bits 30..59 mark them holding it minus a
%% positive immediate (one flag-setting `subs-i` of a current-fuel copy, the compiler tick, or a copy); the fuel store
%% leaves its source the only copy equal to the new fuel, and a call (whose callee ticks the fuel) or any other write
%% drops the marks.
% local
% -spec xav_a64_step_fuel(list(), list(), integer()) -> integer().
xav_a64_step_fuel(Ins, St, Wmask) ->
    Op = al_car(Ins),
    Fm = al_at(St, 29),
    Keep = ((Wmask bxor -1) band 1073741823),
    F0 = ((Fm band Keep) bor al_wrap((((Fm bsr 30) band Keep) bsl 30))),
    case Op of
        AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr -> 0;
        AlCase_2 when AlCase_2 =:= 'ldr-x'; AlCase_2 =:= 'ldur-x' -> Rd = xav_i1(Ins),
        case (al_truthy(fixnump(Rd)) andalso
            (Rd < 30) andalso
            al_truthy(xav_a64_tc_off_p(St, xav_i2(Ins), xav_i3(Ins), 328))) of
            true -> (F0 bor xav_bit(Rd));
            false -> F0
        end;
        'subs-i' -> Rd_1 = xav_i1(Ins),
        Rn = xav_i2(Ins),
        K = xav_i3(Ins),
        case ((Rd_1 < 30) andalso
            (Rn < 30) andalso
            al_truthy(fixnump(K)) andalso
            (K >= 1) andalso
            (not ((Fm band xav_bit(Rn)) =:= 0))) of
            true -> (F0 bor al_wrap((xav_bit(Rd_1) bsl 30)));
            false -> F0
        end;
        'mov-rr' -> Rd_2 = xav_i1(Ins),
        Rn_1 = xav_i2(Ins),
        case ((Rd_2 < 30) andalso (Rn_1 < 30)) of
            true ->
                (F0 bor (case ((Fm band xav_bit(Rn_1)) =:= 0) of
    true -> 0;
    false -> xav_bit(Rd_2)
end bor case (((Fm bsr 30) band xav_bit(Rn_1)) =:= 0) of
    true -> 0;
    false -> al_wrap((xav_bit(Rd_2) bsl 30))
end));
            false -> F0
        end;
        AlCase_3 when AlCase_3 =:= 'str-x'; AlCase_3 =:= 'stur-x' -> Rt = xav_i1(Ins),
        case (al_truthy(fixnump(Rt)) andalso
            (Rt < 30) andalso
            al_truthy(xav_a64_tc_off_p(St, xav_i2(Ins), xav_i3(Ins), 328))) of
            true -> xav_bit(Rt);
            false -> F0
        end;
        _ -> F0
    end.

%% Invalidate any callee-saved slot entry in `cs-saves` whose 8-byte slot overlaps `[lo, hi)` (except `keep1`/`keep2`).
% local
% -spec xav_a64_inval_cs_slots(xai_int_list(), xai_int_int_map(), integer(), integer(), integer(), integer()) -> xai_int_int_map().
xav_a64_inval_cs_slots(Ks, Cs, Lo, Hi, Keep1, Keep2) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cs;
        false ->
            R = al_car(Ks),
            Off = maps:get(R, Cs, nil),
            case ((not (R =:= Keep1)) andalso
                (not (R =:= Keep2)) andalso
                (Off < Hi) andalso
                (al_wrap((Off + 8)) > Lo)) of
                true -> xav_a64_inval_cs_slots(al_cdr(Ks), maps:remove(R, Cs), Lo, Hi, Keep1, Keep2);
                false -> xav_a64_inval_cs_slots(al_cdr(Ks), Cs, Lo, Hi, Keep1, Keep2)
            end
    end.

%% Update callee-saved `(cs-dirty, cs-saves)` across one instruction in unified entry-SP-relative coordinates
%% (covering `x29`, `sp`, and derived `stk-ptrs` saves, reloads, and clobbering stores).
% local
% -spec xav_a64_step_cs(list(), list(), integer()) -> {integer(), xai_int_int_map()}.
xav_a64_step_cs(Ins, St, Wmask) ->
    Op = al_car(Ins),
    Dirty = al_at(St, 4),
    Saves = al_at(St, 5),
    case ((Op =:= 'stur-x') orelse (Op =:= 'str-x')) of
        true -> {values, IsStk, Boff} = xav_a64_stk_base_off(xav_i2(Ins), St),
        case (not al_truthy(IsStk)) of
            true -> {values, Dirty, Saves};
            false ->
                Rt = xav_i1(Ins),
                Off = al_wrap((Boff + xav_i3(Ins))),
                IsSave = ((Rt >= 19) andalso (Rt =< 25) andalso ((Dirty band xav_bit(al_wrap((Rt - 19)))) =:= 0)),
                S1 = xav_a64_inval_cs_slots(
                    maps:keys(Saves),
                    Saves,
                    Off,
                    al_wrap((Off + 8)),
                    case al_truthy(IsSave) of
                        true -> Rt;
                        false -> -1
                    end,
                    -1
                ),
                {values, Dirty, case al_truthy(IsSave) of
    true -> al_put(S1, Rt, Off);
    false -> S1
end}
        end;
        false -> case (Op =:= 'stp-off') of
            true -> {values, IsStk_1, Boff_1} = xav_a64_stk_base_off(xav_i3(Ins), St),
            case (not al_truthy(IsStk_1)) of
                true -> {values, Dirty, Saves};
                false ->
                    R1 = xav_i1(Ins),
                    R2 = xav_i2(Ins),
                    Off_1 = al_wrap((Boff_1 + al_wrap((8 * xav_i4(Ins))))),
                    S1Ok = ((R1 >= 19) andalso (R1 =< 25) andalso ((Dirty band xav_bit(al_wrap((R1 - 19)))) =:= 0)),
                    S2Ok = ((R2 >= 19) andalso (R2 =< 25) andalso ((Dirty band xav_bit(al_wrap((R2 - 19)))) =:= 0)),
                    S0 = xav_a64_inval_cs_slots(
                        maps:keys(Saves),
                        Saves,
                        Off_1,
                        al_wrap((Off_1 + 16)),
                        case al_truthy(S1Ok) of
                            true -> R1;
                            false -> -1
                        end,
                        case al_truthy(S2Ok) of
                            true -> R2;
                            false -> -1
                        end
                    ),
                    S1_1 = case al_truthy(S1Ok) of
                        true -> al_put(S0, R1, Off_1);
                        false -> S0
                    end,
                    S2 = case al_truthy(S2Ok) of
                        true -> al_put(S1_1, R2, al_wrap((Off_1 + 8)));
                        false -> S1_1
                    end,
                    {values, Dirty, S2}
            end;
            false -> case ((Op =:= 'ldur-x') orelse (Op =:= 'ldr-x')) of
                true -> Rt_1 = xav_i1(Ins),
                {values, IsStk_2, Boff_2} = xav_a64_stk_base_off(xav_i2(Ins), St),
                case (al_truthy(IsStk_2) andalso (Rt_1 >= 19) andalso (Rt_1 =< 25)) of
                    true ->
                        B = xav_bit(al_wrap((Rt_1 - 19))),
                        Off_2 = al_wrap((Boff_2 + xav_i3(Ins))),
                        case (maps:is_key(Rt_1, Saves) andalso (maps:get(Rt_1, Saves, nil) =:= Off_2)) of
                            true -> {values, (Dirty band (B bxor 32767)), Saves};
                            false -> {values, (Dirty bor B), Saves}
                        end;
                    false -> {values, (Dirty bor ((Wmask bsr 19) band 127)), Saves}
                end;
                false -> case (Op =:= 'ldp-off') of
                    true -> {values, IsStk_3, Boff_3} = xav_a64_stk_base_off(xav_i3(Ins), St),
                    case (not al_truthy(IsStk_3)) of
                        true -> {values, (Dirty bor ((Wmask bsr 19) band 127)), Saves};
                        false ->
                            R1_1 = xav_i1(Ins),
                            R2_1 = xav_i2(Ins),
                            Off_3 = al_wrap((Boff_3 + al_wrap((8 * xav_i4(Ins))))),
                            D1 = case ((R1_1 >= 19) andalso (R1_1 =< 25)) of
                                true ->
                                    B_1 = xav_bit(al_wrap((R1_1 - 19))),
                                    case (maps:is_key(R1_1, Saves) andalso (maps:get(R1_1, Saves, nil) =:= Off_3)) of
                                        true -> (Dirty band (B_1 bxor 32767));
                                        false -> (Dirty bor B_1)
                                    end;
                                false -> Dirty
                            end,
                            D2 = case ((R2_1 >= 19) andalso (R2_1 =< 25)) of
                                true ->
                                    B_2 = xav_bit(al_wrap((R2_1 - 19))),
                                    case (maps:is_key(R2_1, Saves) andalso (maps:get(R2_1, Saves, nil) =:= al_wrap((Off_3 + 8)))) of
                                        true -> (D1 band (B_2 bxor 32767));
                                        false -> (D1 bor B_2)
                                    end;
                                false -> D1
                            end,
                            {values, D2, Saves}
                    end;
                    false -> case ((Op =:= movz) orelse
                        (Op =:= 'mov-rr') orelse
                        (Op =:= 'add-i') orelse
                        (Op =:= 'sub-i') orelse
                        (Op =:= 'cmp-i') orelse
                        (Op =:= 'cmp-r') orelse
                        (Op =:= lbl) orelse
                        (Op =:= bl) orelse
                        (Op =:= blr) orelse
                        (Op =:= 'tst-bm') orelse
                        (Op =:= 'and-bm') orelse
                        (Op =:= cset) orelse
                        (Op =:= movk) orelse
                        (Op =:= ubfm) orelse
                        (Op =:= sbfm)) of
                        true -> {values, (Dirty bor ((Wmask bsr 19) band 127)), Saves};
                        false -> {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
                        {values, IsStk_4, Boff_4} = case al_truthy(IsSt) of
                            true -> xav_a64_stk_base_off(Base, St);
                            false -> {values, nil, 0}
                        end,
                        S1_2 = case al_truthy(IsStk_4) of
                            true ->
                                xav_a64_inval_cs_slots(
                                    maps:keys(Saves),
                                    Saves,
                                    al_wrap((Boff_4 + Lo)),
                                    al_wrap((Boff_4 + Hi)),
                                    -1,
                                    -1
                                );
                            false -> Saves
                        end,
                        CsW = ((Wmask bsr 19) band 127),
                        {values, (Dirty bor CsW), S1_2}
                    end
                end
            end
        end
    end.

%% Return the `cs-dirty` bit (7..14) of callee-saved FP/SIMD register `r` in 8..15 (AAPCS64 preserves the low 64 bits
%% d8..d15 of v8..v15), or 0 for any other register.
% local
% -spec xav_a64_fp_cs_bit(any()) -> integer().
xav_a64_fp_cs_bit(R) ->
    case (al_truthy(fixnump(R)) andalso (R >= 8) andalso (R =< 15)) of
        true -> xav_bit(al_wrap((R - 1)));
        false -> 0
    end.

%% Return the bit of FP/SIMD register `r` (0..31), or 0.
% local
% -spec xav_a64_vbit(any()) -> integer().
xav_a64_vbit(R) ->
    case (al_truthy(fixnump(R)) andalso (R >= 0) andalso (R =< 31)) of
        true -> xav_bit(R);
        false -> 0
    end.

%% Return the bitmask of FP/SIMD destination registers v0..v31 written by `ins` (scalar FP ops, FP loads, NEON lane and
%% vector ops, `fmov-dx`/`scvtf-dx`/`v-dup-gpr` from a GPR); `bl`/`blr` count none here.
% -spec xav_a64_fp_dest_mask(list()) -> integer().
xav_a64_fp_dest_mask(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'add-i'; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= movz; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'adr-lbl-add'; AlCase_1 =:= 'str-x'; AlCase_1 =:= lbl; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= bl; AlCase_1 =:= bcond; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= b; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'and-bm' -> 0;
        AlCase_2 when AlCase_2 =:= 'fsqrt-d'; AlCase_2 =:= 'frintm-d'; AlCase_2 =:= 'frintp-d'; AlCase_2 =:= 'frintz-d'; AlCase_2 =:= 'fmov-dd'; AlCase_2 =:= 'fmov-dx'; AlCase_2 =:= 'scvtf-dx'; AlCase_2 =:= 'fsqrt-s'; AlCase_2 =:= 'fmov-ss'; AlCase_2 =:= 'fmov-sx'; AlCase_2 =:= 'fcvt-ds'; AlCase_2 =:= 'fcvt-sd'; AlCase_2 =:= 'fcvt-sh'; AlCase_2 =:= 'fcvt-hs'; AlCase_2 =:= 'cnt-8b'; AlCase_2 =:= 'addv-8b'; AlCase_2 =:= 'fadd-d'; AlCase_2 =:= 'fsub-d'; AlCase_2 =:= 'fmul-d'; AlCase_2 =:= 'fdiv-d'; AlCase_2 =:= 'fadd-s'; AlCase_2 =:= 'fsub-s'; AlCase_2 =:= 'fmul-s'; AlCase_2 =:= 'fdiv-s'; AlCase_2 =:= 'v-sha1c'; AlCase_2 =:= 'v-sha1p'; AlCase_2 =:= 'v-sha1m'; AlCase_2 =:= 'v-sha1su0'; AlCase_2 =:= 'v-sha256h'; AlCase_2 =:= 'v-sha256h2'; AlCase_2 =:= 'v-sha256su1'; AlCase_2 =:= 'fmadd-d'; AlCase_2 =:= 'fmadd-s'; AlCase_2 =:= 'fmsub-d'; AlCase_2 =:= 'fmsub-s'; AlCase_2 =:= 'fcsel-d'; AlCase_2 =:= 'ldr-d'; AlCase_2 =:= 'ldr-s'; AlCase_2 =:= 'ldr-q'; AlCase_2 =:= 'ldur-d'; AlCase_2 =:= 'ldur-s'; AlCase_2 =:= 'ldur-q'; AlCase_2 =:= 'ldr-rd'; AlCase_2 =:= 'ldr-rs'; AlCase_2 =:= 'ldr-rq'; AlCase_2 =:= 'v-mov'; AlCase_2 =:= 'v-fcvtl'; AlCase_2 =:= 'v-fcvtl2'; AlCase_2 =:= 'v-sxtl'; AlCase_2 =:= 'v-addp-d'; AlCase_2 =:= 'v-faddp-d'; AlCase_2 =:= 'v-rev32'; AlCase_2 =:= 'v-sha1h'; AlCase_2 =:= 'v-sha1su1'; AlCase_2 =:= 'v-sha256su0'; AlCase_2 =:= 'v-dup-s'; AlCase_2 =:= 'v-dup-d'; AlCase_2 =:= 'v-movi0'; AlCase_2 =:= 'fmov-di'; AlCase_2 =:= 'v-fcvtl-h'; AlCase_2 =:= 'v-fcvtl2-h'; AlCase_2 =:= 'v-fcvtn-h'; AlCase_2 =:= 'v-fcvtn2-h'; AlCase_2 =:= 'v-smull-h8'; AlCase_2 =:= 'v-smull2-h8'; AlCase_2 =:= 'v-smull-s4'; AlCase_2 =:= 'v-smull2-s4'; AlCase_2 =:= 'v-addp-s4'; AlCase_2 =:= 'v-sdot-s4'; AlCase_2 =:= 'v-zip1-d'; AlCase_2 =:= 'v-saddlp-s4' -> xav_a64_vbit(xav_i1(Ins));
        AlCase_3 when AlCase_3 =:= 'ldp-d-off'; AlCase_3 =:= 'ldp-q-off' -> (xav_a64_vbit(xav_i1(Ins)) bor xav_a64_vbit(xav_i2(Ins)));
        AlCase_4 when AlCase_4 =:= 'v-add'; AlCase_4 =:= 'v-sub'; AlCase_4 =:= 'v-mul'; AlCase_4 =:= 'v-mla'; AlCase_4 =:= 'v-smin'; AlCase_4 =:= 'v-smax'; AlCase_4 =:= 'v-cmeq'; AlCase_4 =:= 'v-cmgt'; AlCase_4 =:= 'v-fadd'; AlCase_4 =:= 'v-fsub'; AlCase_4 =:= 'v-fmul'; AlCase_4 =:= 'v-fmla'; AlCase_4 =:= 'v-fmls'; AlCase_4 =:= 'v-fcmeq'; AlCase_4 =:= 'v-fcmgt'; AlCase_4 =:= 'v-orr'; AlCase_4 =:= 'v-and'; AlCase_4 =:= 'v-bsl'; AlCase_4 =:= 'v-addv'; AlCase_4 =:= 'v-sminv'; AlCase_4 =:= 'v-smaxv'; AlCase_4 =:= 'v-dup-gpr'; AlCase_4 =:= 'v-ushr'; AlCase_4 =:= 'v-usra'; AlCase_4 =:= 'v-dup-elt'; AlCase_4 =:= 'v-fdiv'; AlCase_4 =:= 'v-fsqrt' -> xav_a64_vbit(xav_i2(Ins));
        'v-eor' -> xav_a64_vbit(
            case (xav_list_len(Ins) =:= 4) of
                true -> xav_i1(Ins);
                false -> xav_i2(Ins)
            end
        );
        _ -> 0
    end.

%% Return the d8..d15 `cs-dirty` bits (7..14) for the FP/SIMD destinations of `ins` (xav-a64-fp-dest-mask).
% local
% -spec xav_a64_fp_cs_wmask(list()) -> integer().
xav_a64_fp_cs_wmask(Ins) ->
    ((xav_a64_fp_dest_mask(Ins) bsr 1) band 32640).

%% Return the bitmask of FP/SIMD source registers of an FP/SIMD compute op or FP-to-GPR move `ins` (accumulating,
%% SHA and high-half-inserting `v-fcvtn2-h` ops also read their destination); 0 for loads/stores, GPR-to-FP moves, immediates.
% local
% -spec xav_a64_fp_src_mask(list()) -> integer().
xav_a64_fp_src_mask(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'fsqrt-d'; AlCase_1 =:= 'frintm-d'; AlCase_1 =:= 'frintp-d'; AlCase_1 =:= 'frintz-d'; AlCase_1 =:= 'fmov-dd'; AlCase_1 =:= 'fsqrt-s'; AlCase_1 =:= 'fmov-ss'; AlCase_1 =:= 'fcvt-ds'; AlCase_1 =:= 'fcvt-sd'; AlCase_1 =:= 'fcvt-sh'; AlCase_1 =:= 'fcvt-hs'; AlCase_1 =:= 'cnt-8b'; AlCase_1 =:= 'addv-8b'; AlCase_1 =:= 'v-mov'; AlCase_1 =:= 'v-fcvtl'; AlCase_1 =:= 'v-fcvtl2'; AlCase_1 =:= 'v-fcvtl-h'; AlCase_1 =:= 'v-fcvtl2-h'; AlCase_1 =:= 'v-fcvtn-h'; AlCase_1 =:= 'v-sxtl'; AlCase_1 =:= 'v-addp-d'; AlCase_1 =:= 'v-faddp-d'; AlCase_1 =:= 'v-rev32'; AlCase_1 =:= 'v-sha1h'; AlCase_1 =:= 'v-dup-s'; AlCase_1 =:= 'v-dup-d'; AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s'; AlCase_1 =:= 'v-saddlp-s4' -> xav_a64_vbit(xav_i2(Ins));
        AlCase_2 when AlCase_2 =:= 'fadd-d'; AlCase_2 =:= 'fsub-d'; AlCase_2 =:= 'fmul-d'; AlCase_2 =:= 'fdiv-d'; AlCase_2 =:= 'fadd-s'; AlCase_2 =:= 'fsub-s'; AlCase_2 =:= 'fmul-s'; AlCase_2 =:= 'fdiv-s'; AlCase_2 =:= 'fcsel-d'; AlCase_2 =:= 'v-smull-h8'; AlCase_2 =:= 'v-smull2-h8'; AlCase_2 =:= 'v-smull-s4'; AlCase_2 =:= 'v-smull2-s4'; AlCase_2 =:= 'v-addp-s4'; AlCase_2 =:= 'v-zip1-d' -> (xav_a64_vbit(xav_i2(Ins)) bor xav_a64_vbit(xav_i3(Ins)));
        AlCase_3 when AlCase_3 =:= 'v-sha1c'; AlCase_3 =:= 'v-sha1p'; AlCase_3 =:= 'v-sha1m'; AlCase_3 =:= 'v-sha1su0'; AlCase_3 =:= 'v-sha256h'; AlCase_3 =:= 'v-sha256h2'; AlCase_3 =:= 'v-sha256su1'; AlCase_3 =:= 'v-sdot-s4' -> (xav_a64_vbit(xav_i1(Ins)) bor (xav_a64_vbit(xav_i2(Ins)) bor xav_a64_vbit(xav_i3(Ins))));
        AlCase_4 when AlCase_4 =:= 'v-sha1su1'; AlCase_4 =:= 'v-sha256su0'; AlCase_4 =:= 'v-fcvtn2-h' -> (xav_a64_vbit(xav_i1(Ins)) bor xav_a64_vbit(xav_i2(Ins)));
        AlCase_5 when AlCase_5 =:= 'fmadd-d'; AlCase_5 =:= 'fmadd-s'; AlCase_5 =:= 'fmsub-d'; AlCase_5 =:= 'fmsub-s' -> (xav_a64_vbit(xav_i2(Ins)) bor (xav_a64_vbit(xav_i3(Ins)) bor xav_a64_vbit(xav_i4(Ins))));
        AlCase_6 when AlCase_6 =:= 'v-add'; AlCase_6 =:= 'v-sub'; AlCase_6 =:= 'v-mul'; AlCase_6 =:= 'v-smin'; AlCase_6 =:= 'v-smax'; AlCase_6 =:= 'v-cmeq'; AlCase_6 =:= 'v-cmgt'; AlCase_6 =:= 'v-fadd'; AlCase_6 =:= 'v-fsub'; AlCase_6 =:= 'v-fmul'; AlCase_6 =:= 'v-fdiv'; AlCase_6 =:= 'v-fcmeq'; AlCase_6 =:= 'v-fcmgt'; AlCase_6 =:= 'v-orr'; AlCase_6 =:= 'v-and' -> (xav_a64_vbit(xav_i3(Ins)) bor xav_a64_vbit(xav_i4(Ins)));
        'v-eor' -> case (xav_list_len(Ins) =:= 4) of
            true -> (xav_a64_vbit(xav_i2(Ins)) bor xav_a64_vbit(xav_i3(Ins)));
            false -> (xav_a64_vbit(xav_i3(Ins)) bor xav_a64_vbit(xav_i4(Ins)))
        end;
        AlCase_7 when AlCase_7 =:= 'v-mla'; AlCase_7 =:= 'v-fmla'; AlCase_7 =:= 'v-fmls'; AlCase_7 =:= 'v-bsl' -> (xav_a64_vbit(xav_i2(Ins)) bor (xav_a64_vbit(xav_i3(Ins)) bor xav_a64_vbit(xav_i4(Ins))));
        AlCase_8 when AlCase_8 =:= 'v-addv'; AlCase_8 =:= 'v-sminv'; AlCase_8 =:= 'v-smaxv'; AlCase_8 =:= 'v-ushr'; AlCase_8 =:= 'v-dup-elt'; AlCase_8 =:= 'v-fsqrt' -> xav_a64_vbit(xav_i3(Ins));
        'v-usra' -> (xav_a64_vbit(xav_i2(Ins)) bor xav_a64_vbit(xav_i3(Ins)));
        _ -> 0
    end.

%% Advance `fsa-m` (FP/SIMD registers holding bits of a static label address): a GPR-to-FP move or conversion of a
%% `sa-m` register, an FP load of a tainted own stack/TC word, and any FP compute op with a tainted source taint their
%% destination; other writes clean it, and calls keep v8..v15 plus any callee-returned `fsa`.
% local
% -spec xav_a64_step_fsa(list(), list(), integer()) -> integer().
xav_a64_step_fsa(Ins, St, Csa) ->
    Op = al_car(Ins),
    F = al_at(St, 28),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= lbl; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= cset; AlCase_1 =:= movk; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm -> F;
        AlCase_2 when AlCase_2 =:= bl; AlCase_2 =:= blr -> ((F band 65280) bor ((Csa bsr 8) band 4294902015));
        _ -> Dm = xav_a64_fp_dest_mask(Ins),
        case (Dm =:= 0) of
            true -> F;
            false ->
                F0 = (F band (Dm bxor 4294967295)),
                SaRaw = al_at(St, 25),
                SaAll = ((SaRaw band 1073741823) bor (SaRaw bsr 30)),
                Taint = case Op of
                    AlCase_3 when AlCase_3 =:= 'fmov-dx'; AlCase_3 =:= 'fmov-sx'; AlCase_3 =:= 'scvtf-dx' -> (not ((SaAll band xav_a64_reg_bit(xav_i2(Ins), nil)) =:= 0));
                    'v-dup-gpr' -> (not ((SaAll band xav_a64_reg_bit(xav_i3(Ins), nil)) =:= 0));
                    AlCase_4 when AlCase_4 =:= 'ldr-d'; AlCase_4 =:= 'ldur-d'; AlCase_4 =:= 'ldr-s'; AlCase_4 =:= 'ldur-s'; AlCase_4 =:= 'ldr-q'; AlCase_4 =:= 'ldur-q'; AlCase_4 =:= 'ldr-rd'; AlCase_4 =:= 'ldr-rs'; AlCase_4 =:= 'ldr-rq'; AlCase_4 =:= 'ldp-d-off'; AlCase_4 =:= 'ldp-q-off' -> B = al_nth(case ((Op =:= 'ldp-d-off') orelse (Op =:= 'ldp-q-off')) of
    true -> 3;
    false -> 2
end, Ins),
                    RoF64 = xav_a64_ro_load_ok_p(Ins, al_map_get_or(al_at(St, 13), B, 0), al_at(St, 6), al_at(St, 7)),
                    BT = case al_truthy(RoF64) of
                        true -> 0;
                        false -> xav_a64_reg_bit(B, nil)
                    end,
                    IT = case (xav_a64_dyn_index(Ins) >= 0) of
                        true -> xav_a64_reg_bit(xav_i3(Ins), nil);
                        false -> 0
                    end,
                    case case (not al_truthy(RoF64)) of
                        true ->
                            case xav_a64_load_reads_sa_p(Ins, St) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    case (al_len(al_at(St, 23)) > 0) of true -> xav_a64_load_reads_hi_p(Ins, St); false -> nil end
                            end;
                        false -> nil
                    end of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            (not ((SaAll band (BT bor IT)) =:= 0))
                    end;
                    _ -> (not ((F band xav_a64_fp_src_mask(Ins)) =:= 0))
                end,
                case al_truthy(Taint) of
                    true -> (F0 bor Dm);
                    false -> F0
                end
        end
    end.

%% True when FP register `r` is a clean (unclobbered) callee-saved d8..d15 register, so storing it records a save.
% local
% -spec xav_a64_fp_cs_clean_p(any(), integer()) -> boolean().
xav_a64_fp_cs_clean_p(R, Dirty) ->
    B = xav_a64_fp_cs_bit(R),
    ((B > 0) andalso ((Dirty band B) =:= 0)).

%% Reload transfer for callee-saved FP register `r` from entry-SP-relative slot `off`: restoring from the exact slot its
%% clean value was saved to clears its dirty bit, any other write of d8..d15 sets it.
% local
% -spec xav_a64_fp_cs_reload(any(), boolean(), integer(), integer(), xai_int_int_map()) -> integer().
xav_a64_fp_cs_reload(R, Stk, Off, Dirty, Saves) ->
    B = xav_a64_fp_cs_bit(R),
    case (B =:= 0) of
        true -> Dirty;
        false -> case (al_truthy(Stk) andalso
            maps:is_key(al_wrap((100 + R)), Saves) andalso
            (maps:get(al_wrap((100 + R)), Saves, nil) =:= Off)) of
            true -> (Dirty band (B bxor 32767));
            false -> (Dirty bor B)
        end
    end.

%% Update the d8..d15 part of `(cs-dirty, cs-saves)` (keys 108..115) after the GPR step `xav-a64-step-cs` (which already
%% invalidated every save slot a store overlaps): stack saves by `str-d`/`stur-d`/`str-q`/`stur-q`/`stp-d-off`/
%% `stp-q-off` of a clean register, exact-slot reloads by `ldr-d`/`ldur-d`/`ldr-q`/`ldur-q`/`ldp-d-off`/`ldp-q-off`.
% local
% -spec xav_a64_step_cs_fp(list(), list(), integer(), xai_int_int_map()) -> {integer(), xai_int_int_map()}.
xav_a64_step_cs_fp(Ins, St, Dirty, Saves) ->
    Op = al_car(Ins),
    case Op of
        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldp-off'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'str-x'; AlCase_1 =:= 'stp-off'; AlCase_1 =:= lbl; AlCase_1 =:= bl; AlCase_1 =:= blr; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= cset; AlCase_1 =:= movk; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm -> {values, Dirty, Saves};
        AlCase_2 when AlCase_2 =:= 'str-d'; AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-q' -> {values, IsStk, Boff} = xav_a64_stk_base_off(xav_i2(Ins), St),
        case (al_truthy(IsStk) andalso al_truthy(xav_a64_fp_cs_clean_p(xav_i1(Ins), Dirty))) of
            true -> {values, Dirty, al_put(Saves, al_wrap((100 + xav_i1(Ins))), al_wrap((Boff + xav_i3(Ins))))};
            false -> {values, Dirty, Saves}
        end;
        AlCase_3 when AlCase_3 =:= 'stp-d-off'; AlCase_3 =:= 'stp-q-off' -> {values, IsStk_1, Boff_1} = xav_a64_stk_base_off(xav_i3(Ins), St),
        case (not al_truthy(IsStk_1)) of
            true -> {values, Dirty, Saves};
            false ->
                Sc = case (Op =:= 'stp-d-off') of
                    true -> 8;
                    false -> 16
                end,
                Off = al_wrap((Boff_1 + al_wrap((Sc * xav_i4(Ins))))),
                R1 = xav_i1(Ins),
                R2 = xav_i2(Ins),
                S1 = case al_truthy(xav_a64_fp_cs_clean_p(R1, Dirty)) of
                    true -> al_put(Saves, al_wrap((100 + R1)), Off);
                    false -> Saves
                end,
                {values, Dirty, case al_truthy(xav_a64_fp_cs_clean_p(R2, Dirty)) of
    true -> al_put(S1, al_wrap((100 + R2)), al_wrap((Off + Sc)));
    false -> S1
end}
        end;
        AlCase_4 when AlCase_4 =:= 'ldr-d'; AlCase_4 =:= 'ldur-d'; AlCase_4 =:= 'ldr-q'; AlCase_4 =:= 'ldur-q' -> {values, IsStk_2, Boff_2} = xav_a64_stk_base_off(xav_i2(Ins), St),
        {values, xav_a64_fp_cs_reload(xav_i1(Ins), IsStk_2, al_wrap((Boff_2 + xav_i3(Ins))), Dirty, Saves), Saves};
        AlCase_5 when AlCase_5 =:= 'ldp-d-off'; AlCase_5 =:= 'ldp-q-off' -> {values, IsStk_3, Boff_3} = xav_a64_stk_base_off(xav_i3(Ins), St),
        Sc_1 = case (Op =:= 'ldp-d-off') of
            true -> 8;
            false -> 16
        end,
        Off_1 = al_wrap((Boff_3 + al_wrap((Sc_1 * xav_i4(Ins))))),
        D1 = xav_a64_fp_cs_reload(xav_i1(Ins), IsStk_3, Off_1, Dirty, Saves),
        {values, xav_a64_fp_cs_reload(xav_i2(Ins), IsStk_3, al_wrap((Off_1 + Sc_1)), D1, Saves), Saves};
        _ -> {values, (Dirty bor xav_a64_fp_cs_wmask(Ins)), Saves}
    end.

%% Advance per-GPR unsigned upper bounds `(ubnds, um)` across one AArch64 instruction.
% local
% -spec xav_a64_step_ubnds(list(), xai_int_int_map(), integer(), integer()) -> {xai_int_int_map(), integer()}.
xav_a64_step_ubnds(Ins, Ubnds, Um, Wmask) ->
    Op = al_car(Ins),
    case Op of
        movz -> Rd = xav_i1(Ins),
        Imm = xav_i2(Ins),
        Hw = xav_i3(Ins),
        case ((Rd < 31) andalso (Hw =:= 0)) of
            true -> {values, al_put(Ubnds, Rd, al_wrap((Imm + 1))), (Um bor xav_bit(Rd))};
            false -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
        end;
        'mov-rr' -> Rd_1 = xav_i1(Ins),
        Rn = xav_i2(Ins),
        case ((Rd_1 < 31) andalso (Rn < 31) andalso (not ((Um band xav_bit(Rn)) =:= 0))) of
            true -> {values, al_put(Ubnds, Rd_1, maps:get(Rn, Ubnds, nil)), (Um bor xav_bit(Rd_1))};
            false -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
        end;
        AlCase_1 when AlCase_1 =:= 'and-bm'; AlCase_1 =:= ubfm -> Rd_2 = xav_i1(Ins),
        Rn_1 = xav_i2(Ins),
        Sub = case ((Rn_1 < 31) andalso (not ((Um band xav_bit(Rn_1)) =:= 0))) of
            true -> maps:get(Rn_1, Ubnds, nil);
            false -> 0
        end,
        Ub = case (Rd_2 < 31) of
            true -> xav_a64_ubnd_alu_val(Op, Ins, Sub);
            false -> 0
        end,
        case (Ub > 0) of
            true -> {values, al_put(Ubnds, Rd_2, Ub), (Um bor xav_bit(Rd_2))};
            false -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
        end;
        AlCase_2 when AlCase_2 =:= sbfm; AlCase_2 =:= 'add-i' -> Rd_3 = xav_i1(Ins),
        Rn_2 = xav_i2(Ins),
        case ((Rd_3 < 31) andalso (Rn_2 < 31) andalso (not ((Um band xav_bit(Rn_2)) =:= 0))) of
            true ->
                Ub_1 = xav_a64_ubnd_alu_val(Op, Ins, maps:get(Rn_2, Ubnds, nil)),
                case (Ub_1 > 0) of
                    true -> {values, al_put(Ubnds, Rd_3, Ub_1), (Um bor xav_bit(Rd_3))};
                    false -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
                end;
            false -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
        end;
        AlCase_3 when AlCase_3 =:= 'ldr-b'; AlCase_3 =:= 'ldur-b'; AlCase_3 =:= 'ldr-rb' -> Rd_4 = xav_i1(Ins),
        case (Rd_4 < 31) of
            true -> {values, al_put(Ubnds, Rd_4, 256), (Um bor xav_bit(Rd_4))};
            false -> {values, Ubnds, Um}
        end;
        AlCase_4 when AlCase_4 =:= 'ldr-h'; AlCase_4 =:= 'ldur-h'; AlCase_4 =:= 'ldr-rh' -> Rd_5 = xav_i1(Ins),
        case (Rd_5 < 31) of
            true -> {values, al_put(Ubnds, Rd_5, 65536), (Um bor xav_bit(Rd_5))};
            false -> {values, Ubnds, Um}
        end;
        cset -> Rd_6 = xav_i1(Ins),
        case (Rd_6 < 31) of
            true -> {values, al_put(Ubnds, Rd_6, 2), (Um bor xav_bit(Rd_6))};
            false -> {values, Ubnds, Um}
        end;
        _ -> xav_a64_ubnd_kill(Ubnds, Um, Wmask)
    end.

%% Advance tracked small GPR constants `consts` (used for large `sub-ext sp` and `add-r x27` checks), plus the code
%% address markers of `adr-lbl` (local labels, and verified function entries / closure dispatchers for the A7 sinks; an
%% x9 reader's own entry gets the self marker). `movz`/`movn`/`movk` keep an exact 48-bit sign-extended word exact
%% (xav-a64-put-k48); a `movk` on a far-negative marker would drop its high bits and turn a code address into a small
%% exact constant (W9-3), so it untracks the register.
% local
% -spec xav_a64_step_consts(list(), xai_int_int_map(), integer(), xai_str_set(), boolean(), string(), boolean(), xai_str_int_map()) -> xai_int_int_map().
xav_a64_step_consts(Ins, Consts, Wmask, FnEntries, StrictP, FnName, RoP, Xlens) ->
    Op = al_car(Ins),
    C0 = xav_a64_consts_inval_cset(Consts, Wmask),
    case ((Op =:= 'adr-lbl') andalso
        (xav_i1(Ins) < 31) andalso
        al_truthy(xav_a64_local_lbl_p(xav_i2(Ins)))) of
        true -> al_put(C0, xav_i1(Ins), xav_a64_code_lbl_mark());
        false -> case ((Op =:= 'adr-lbl') andalso
            (xav_i1(Ins) < 31) andalso
            (not (xav_a64_code_addr_mark(xav_i2(Ins), FnEntries, StrictP) =:= 0))) of
            true -> Mk = xav_a64_code_addr_mark(xav_i2(Ins), FnEntries, StrictP),
            al_put(C0, xav_i1(Ins), case ((Mk =:= xav_a64_env_entry_mark()) andalso (xav_i2(Ins) =:= FnName)) of
    true -> xav_a64_self_entry_mark();
    false -> Mk
end);
            false -> case (al_truthy(RoP) andalso
                (Op =:= 'adr-lbl') andalso
                (xav_i1(Ins) < 31) andalso
                is_list(xav_i2(Ins)) andalso
                al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xba_dfk_"))) of
                true -> al_put(C0, xav_i1(Ins), -281474976710667);
                false -> case (al_truthy(RoP) andalso
                    (Op =:= 'adr-lbl-add') andalso
                    (xav_i1(Ins) < 31) andalso
                    (xav_i3(Ins) =:= 2) andalso
                    is_list(xav_i2(Ins)) andalso
                    al_truthy(xav_amir_user_ns_p(xav_i2(Ins), "xstr_"))) of
                    true -> Bl = al_map_get_or(Xlens, xav_i2(Ins), -1),
                    case ((Bl > 0) andalso (Bl =< 16777215)) of
                        true -> al_put(C0, xav_i1(Ins), al_wrap((-281474976720000 - Bl)));
                        false -> xav_a64_del_mask_loop(C0, Wmask, 0)
                    end;
                    false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                        (xav_i1(Ins) < 31) andalso
                        (xav_i2(Ins) < 31) andalso
                        (not (xav_a64_xstr_step_add(Op, Ins, al_map_get_or(C0, xav_i2(Ins), 0)) =:= 0))) of
                        true -> al_put(C0, xav_i1(Ins), xav_a64_xstr_step_add(Op, Ins, al_map_get_or(C0, xav_i2(Ins), 0)));
                        false -> case (((Op =:= movz) orelse (Op =:= movn)) andalso (xav_i1(Ins) < 31)) of
                            true -> xav_a64_put_k48(
                                C0,
                                xav_i1(Ins),
                                xav_a64_movw_lo(Op, xav_i2(Ins), xav_i3(Ins)),
                                xav_a64_movw_hi(Op, xav_i2(Ins), xav_i3(Ins))
                            );
                            false -> case ((Op =:= movk) andalso
                                (xav_i1(Ins) < 31) andalso
                                maps:is_key(xav_i1(Ins), C0) andalso
                                al_truthy(xav_a64_k48_p(maps:get(xav_i1(Ins), C0, nil)))) of
                                true -> Rd = xav_i1(Ins),
                                Old = maps:get(Rd, C0, nil),
                                Hw = xav_i3(Ins),
                                Lo = (Old band 281474976710655),
                                case (Hw =< 2) of
                                    true ->
                                        xav_a64_put_k48(
                                            C0,
                                            Rd,
                                            ((Lo band (al_wrap((65535 bsl (al_wrap((Hw * 16)) band 63))) bxor 281474976710655)) bor al_wrap((xav_i2(Ins) bsl (al_wrap((Hw * 16)) band 63)))),
                                            case (Old < 0) of
                                                true -> 65535;
                                                false -> 0
                                            end
                                        );
                                    false -> xav_a64_put_k48(C0, Rd, Lo, xav_i2(Ins))
                                end;
                                false -> case ((Op =:= 'mov-rr') andalso
                                    (xav_i1(Ins) < 31) andalso
                                    (xav_i2(Ins) < 31) andalso
                                    maps:is_key(xav_i2(Ins), C0)) of
                                    true -> al_put(C0, xav_i1(Ins), maps:get(xav_i2(Ins), C0, nil));
                                    false -> xav_a64_del_mask_loop(C0, Wmask, 0)
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Advance stack/frame fields `(sp-off framed fp-saved fp-off)` and check `x29`/`x30`/`sp` invariants.
% local
% -spec xav_a64_step_frame(list(), list(), integer(), string(), integer(), boolean()) -> {boolean(), integer(), boolean(), boolean(), integer(), string()}.
xav_a64_step_frame(Ins, St, Wmask, FnName, Idx, NextBrk) ->
    Op = al_car(Ins),
    Sp = al_at(St, 0),
    Fr = al_at(St, 1),
    Fps = al_at(St, 2),
    Fpo = al_at(St, 3),
    Consts = al_at(St, 13),
    case ((al_car(Ins) =:= 'stp-pre') andalso (Ins =:= ['stp-pre', 29, 30, 31, -2])) of
        true -> case (al_truthy(Fr) orelse al_truthy(Fps)) of
            true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": nested stp-pre x29/x30 while frame is active")};
            false -> {values, true, al_wrap((Sp - 16)), nil, true, al_wrap((Sp - 16)), ""}
        end;
        false -> case ((Op =:= 'stp-pre') andalso (xav_i3(Ins) =:= 31)) of
            true -> D = al_wrap((8 * xav_i4(Ins))),
            case ((D < 0) andalso ((D band 15) =:= 0)) of
                true -> {values, true, al_wrap((Sp + D)), Fr, Fps, Fpo, ""};
                false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned or non-negative stp-pre on sp")}
            end;
            false -> case ((al_car(Ins) =:= 'ldp-post') andalso (Ins =:= ['ldp-post', 29, 30, 31, 2])) of
                true -> case (al_truthy(Fps) andalso (Sp =:= Fpo)) of
                    true -> {values, true, al_wrap((Sp + 16)), nil, nil, 0, ""};
                    false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unbalanced ldp-post x29/x30 (fps=" ++ al_str(Fps) ++ " sp=" ++ al_str(Sp) ++ " fp=" ++ al_str(Fpo) ++ ")")}
                end;
                false -> case ((Op =:= 'ldp-post') andalso (xav_i3(Ins) =:= 31)) of
                    true -> D_1 = al_wrap((8 * xav_i4(Ins))),
                    Nsp = al_wrap((Sp + D_1)),
                    case ((not ((Wmask band (xav_bit(29) bor xav_bit(30))) =:= 0)) andalso
                        (not ((al_car(Ins) =:= 'ldp-post') andalso
                            (Ins =:= ['ldp-post', 9, 30, 31, 2]) andalso
                            (not ((al_at(St, 20) band 4) =:= 0)) andalso
                            (al_at(St, 21) < 0) andalso
                            (Sp =:= al_at(St, 21))))) of
                        true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": ldp-post reloads x29/x30 from an unverified stack slot")};
                        false -> case ((D_1 > 0) andalso
                            ((D_1 band 15) =:= 0) andalso
                            (Nsp =< case (al_truthy(Fr) orelse al_truthy(Fps)) of
                                true -> Fpo;
                                false -> 0
                            end)) of
                            true -> {values, true, Nsp, Fr, Fps, Fpo, ""};
                            false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unbalanced ldp-post on sp")}
                        end
                    end;
                    false -> case ((al_car(Ins) =:= 'mov-rr') andalso (Ins =:= ['mov-rr', 29, 31])) of
                        true -> case (al_truthy(Fps) andalso (not al_truthy(Fr)) andalso (Sp =:= Fpo)) of
                            true -> {values, true, Sp, true, true, Fpo, ""};
                            false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": corrupted frame pointer x29 setup")}
                        end;
                        false -> case ((al_car(Ins) =:= 'mov-rr') andalso (Ins =:= ['mov-rr', 31, 29])) of
                            true -> case al_truthy(Fr) of
                                true -> {values, true, Fpo, Fr, Fps, Fpo, ""};
                                false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": mov sp, x29 without active frame")}
                            end;
                            false -> case ((Op =:= 'mov-rr') andalso (xav_i1(Ins) =:= 31)) of
                                true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": untracked modification of sp")};
                                false -> case (((Op =:= 'sub-i') orelse (Op =:= 'sub-i12') orelse (Op =:= 'add-i') orelse (Op =:= 'add-i12')) andalso
                                    (xav_i1(Ins) =:= 31)) of
                                    true -> case (not (xav_i2(Ins) =:= 31)) of
                                        true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": sp set from non-sp base register")};
                                        false ->
                                            Mag = case ((Op =:= 'sub-i12') orelse (Op =:= 'add-i12')) of
                                                true -> al_wrap((xav_i3(Ins) * 4096));
                                                false -> xav_i3(Ins)
                                            end,
                                            Nsp_1 = case ((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) of
                                                true -> al_wrap((Sp - Mag));
                                                false -> al_wrap((Sp + Mag))
                                            end,
                                            case (not ((Nsp_1 band 15) =:= 0)) of
                                                true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned stack pointer sp (" ++ al_str(Nsp_1) ++ ")")};
                                                false -> case (Nsp_1 > case (al_truthy(Fr) orelse al_truthy(Fps)) of
                                                    true -> Fpo;
                                                    false -> 0
                                                end) of
                                                    true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": stack pointer sp raised above frame base")};
                                                    false -> {values, true, Nsp_1, Fr, Fps, Fpo, ""}
                                                end
                                            end
                                    end;
                                    false -> case (((Op =:= 'sub-ext') orelse (Op =:= 'add-ext')) andalso (xav_i1(Ins) =:= 31)) of
                                        true -> case ((xav_i2(Ins) =:= 31) andalso maps:is_key(xav_i3(Ins), Consts)) of
                                            true ->
                                                Mag_1 = maps:get(xav_i3(Ins), Consts, nil),
                                                Nsp_2 = case (Op =:= 'sub-ext') of
                                                    true -> al_wrap((Sp - Mag_1));
                                                    false -> al_wrap((Sp + Mag_1))
                                                end,
                                                case ((Mag_1 > 0) andalso
                                                    ((Nsp_2 band 15) =:= 0) andalso
                                                    (Nsp_2 =< case (al_truthy(Fr) orelse al_truthy(Fps)) of
                                                        true -> Fpo;
                                                        false -> 0
                                                    end)) of
                                                    true -> {values, true, Nsp_2, Fr, Fps, Fpo, ""};
                                                    false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned or out-of-range sp ext adjustment")}
                                                end;
                                            false -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unknown dynamic sp adjustment")}
                                        end;
                                        false -> case (not ((Wmask band xav_bit(29)) =:= 0)) of
                                            true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": corrupted frame pointer x29")};
                                            false -> case ((Op =:= bl) orelse (Op =:= blr)) of
                                                true -> NoreturnTrap = case (Op =:= bl) of
                                                    true ->
                                                        case al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins))) of true -> NextBrk; false -> nil end;
                                                    false -> nil
                                                end,
                                                case (not ((Sp band 15) =:= 0)) of
                                                    true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": unaligned stack pointer sp at call")};
                                                    false -> case ((not al_truthy(Fps)) andalso (not al_truthy(NoreturnTrap))) of
                                                        true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": call clobbers unsaved link register x30")};
                                                        false -> case ((not al_truthy(Fr)) andalso
                                                            (not al_truthy(NoreturnTrap)) andalso
                                                            (not ((Op =:= bl) andalso al_truthy(xav_a64_rt_mv_clr_p(xav_i1(Ins)))))) of
                                                            true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": call before frame pointer x29 is set up")};
                                                            false -> {values, true, Sp, Fr, Fps, Fpo, ""}
                                                        end
                                                    end
                                                end;
                                                false -> case (not ((Wmask band xav_bit(30)) =:= 0)) of
                                                    true -> {values, nil, Sp, Fr, Fps, Fpo, (FnName ++ "@" ++ al_str(Idx) ++ ": corrupted link register x30")};
                                                    false -> {values, true, Sp, Fr, Fps, Fpo, ""}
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

%% Check function exit invariants at `ret`, non-trap tail-`b`, or closure tail-`br`.
% local
% -spec xav_a64_check_exit(list(), string(), integer(), string(), integer()) -> string().
xav_a64_check_exit(St, FnName, Idx, What, RetM) ->
    case (al_truthy(al_at(St, 1)) orelse al_truthy(al_at(St, 2))) of
        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ What ++ " with unbalanced x29/x30 frame still active");
        false -> case (not (al_at(St, 0) =:= 0)) of
            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ What ++ " with unbalanced stack pointer sp (" ++ al_str(al_at(St, 0)) ++ ")");
            false -> case (not (al_at(St, 4) =:= 0)) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ What ++ " with unrestored callee-saved register(s) mask=" ++ al_str(al_at(St, 4)));
                false -> case al_truthy(xav_a64_hstk_live_p(al_at(St, 26))) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ What ++ " with own catch record still installed");
                    false -> case (not (xav_a64_exit_ptr_err(St, What, RetM) =:= "")) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": " ++ xav_a64_exit_ptr_err(St, What, RetM));
                        false -> ""
                    end
                end
            end
        end
    end.

%% Advance exact `tc-ptrs`, `stk-ptrs` (unified entry-SP-relative, framed or unframed), `unk-m`, and catch-record
%% provenance `(ctop-m, ccand-m, crec-m)` using a strict whitelist: ANY non-whitelisted op reading a pointer value
%% taints its written GPRs into `unk-m`, and non-plain TC loads taint their destination into `unk-m`.
% local
% -spec xav_a64_step_ptrs(list(), list(), integer(), boolean(), integer(), integer(), integer()) -> {xai_int_int_map(), xai_int_int_map(), integer(), integer(), integer(), integer()}.
xav_a64_step_ptrs(Ins, St, Wmask, Framed, SpOff, FpOff, T2InB) ->
    case ((Wmask band 2147483647) =:= 0) of
        true -> {values, al_at(St, 14), al_at(St, 15), al_at(St, 16), al_at(St, 17), al_at(St, 18), al_at(St, 19)};
        false ->
            Op = al_car(Ins),
            Keep = (Wmask bxor 2147483647),
            TcIn = al_at(St, 14),
            StkIn = al_at(St, 15),
            UnkIn = al_at(St, 16),
            CtopIn = al_at(St, 17),
            CcandIn = al_at(St, 18),
            CrecIn = al_at(St, 19),
            Tc0 = case (al_len(TcIn) =< 1) of
                true -> TcIn;
                false -> al_put(xav_a64_del_mask_loop(TcIn, Wmask, 0), 28, 0)
            end,
            Stk0 = xav_a64_del_mask_loop(StkIn, Wmask, 0),
            Unk0 = (UnkIn band Keep),
            Ctop0 = (CtopIn band Keep),
            Ccand0 = (CcandIn band Keep),
            Crec0 = (CrecIn band Keep),
            Consts = al_at(St, 13),
            Rd = case (al_pairp(al_cdr(Ins)) andalso al_truthy(fixnump(xav_i1(Ins)))) of
                true -> xav_i1(Ins);
                false -> -1
            end,
            Rbit = case ((Rd >= 0) andalso (Rd < 31)) of
                true -> xav_bit(Rd);
                false -> 0
            end,
            case ((al_car(Ins) =:= 'ldp-post') andalso
                (Ins =:= ['ldp-post', 9, 30, 31, 2]) andalso
                (not ((al_at(St, 20) band 4) =:= 0)) andalso
                (al_at(St, 21) < 0) andalso
                (al_at(St, 0) =:= al_at(St, 21))) of
                true -> {values, Tc0, Stk0, (Unk0 bor xav_bit(9)), (Ctop0 bor xav_bit(9)), Ccand0, Crec0};
                false -> case (((Op =:= 'ldr-x') orelse
                        (Op =:= 'ldur-x') orelse
                        (Op =:= 'ldr-w') orelse
                        (Op =:= 'ldur-w') orelse
                        (Op =:= 'ldrsw-x') orelse
                        (Op =:= 'ldursw-x') orelse
                        (Op =:= 'ldr-h') orelse
                        (Op =:= 'ldur-h') orelse
                        (Op =:= 'ldrsh-x') orelse
                        (Op =:= 'ldursh-x') orelse
                        (Op =:= 'ldr-b') orelse
                        (Op =:= 'ldur-b') orelse
                        (Op =:= 'ldrsb-x') orelse
                        (Op =:= 'ldursb-x')) andalso
                    (Rbit > 0)) of
                    true -> {values, IsTc, Toff} = xav_a64_tc_base_off(xav_i2(Ins), TcIn),
                    case ((not al_truthy(IsTc)) andalso
                        (Op =:= 'ldr-x') andalso
                        (xav_i3(Ins) =:= 0) andalso
                        (xav_i2(Ins) < 31) andalso
                        (not (((CtopIn bor CrecIn) band xav_bit(xav_i2(Ins))) =:= 0))) of
                        true -> {values, Tc0, Stk0, (Unk0 bor Rbit), (Ctop0 bor Rbit), Ccand0, Crec0};
                        false -> case (not al_truthy(IsTc)) of
                            true -> {values, Tc0, Stk0, (Unk0 bor xav_a64_link_taint_mask(Ins, St, Wmask, T2InB)), Ctop0, Ccand0, Crec0};
                            false -> case ((Op =:= 'ldr-x') andalso (al_wrap((Toff + xav_i3(Ins))) =:= 208)) of
                                true -> {values, Tc0, Stk0, (Unk0 bor Rbit), (Ctop0 bor Rbit), Ccand0, Crec0};
                                false -> case al_truthy(xav_a64_tc_plain_load_p(Ins, Toff)) of
                                    true -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, Crec0};
                                    false -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0}
                                end
                            end
                        end
                    end;
                    false -> case (((Op =:= 'ldp-off') orelse (Op =:= 'ldp-post')) andalso
                        ((xav_i3(Ins) =:= 28) orelse maps:is_key(xav_i3(Ins), TcIn))) of
                        true -> {values, Tc0, Stk0, (Unk0 bor Wmask), Ctop0, Ccand0, Crec0};
                        false -> case ((Wmask band 2147483647) =:= 0) of
                            true -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, Crec0};
                            false -> case ((Op =:= 'mov-rr') andalso (Rbit > 0)) of
                                true -> Rn = xav_i2(Ins),
                                case (Rn =:= 28) of
                                    true -> {values, al_put(Tc0, Rd, 0), Stk0, Unk0, Ctop0, Ccand0, Crec0};
                                    false -> case maps:is_key(Rn, TcIn) of
                                        true -> {values, al_put(Tc0, Rd, maps:get(Rn, TcIn, nil)), Stk0, Unk0, Ctop0, Ccand0, Crec0};
                                        false -> case (al_truthy(Framed) andalso (Rn =:= 29)) of
                                            true -> {values, Tc0, al_put(Stk0, Rd, FpOff), Unk0, Ctop0, Ccand0, Crec0};
                                            false -> case ((Rn =:= 29) orelse (Rn =:= 30)) of
                                                true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0};
                                                false -> case (Rn =:= 31) of
                                                    true -> {values, Tc0, al_put(Stk0, Rd, SpOff), Unk0, Ctop0, Ccand0, Crec0};
                                                    false -> case maps:is_key(Rn, StkIn) of
                                                        true -> {values, Tc0, al_put(Stk0, Rd, maps:get(Rn, StkIn, nil)), Unk0, Ctop0, Ccand0, Crec0};
                                                        false -> case ((Rn < 31) andalso (not ((CrecIn band xav_bit(Rn)) =:= 0))) of
                                                            true -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, (Crec0 bor Rbit)};
                                                            false -> case ((Rn < 31) andalso (not ((CtopIn band xav_bit(Rn)) =:= 0))) of
                                                                true -> {values, Tc0, Stk0, (Unk0 bor Rbit), (Ctop0 bor Rbit), Ccand0, Crec0};
                                                                false -> case ((Rn < 31) andalso (not ((CcandIn band xav_bit(Rn)) =:= 0))) of
                                                                    true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, (Ccand0 bor Rbit), Crec0};
                                                                    false -> case ((Rn < 31) andalso (not ((UnkIn band xav_bit(Rn)) =:= 0))) of
                                                                        true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0};
                                                                        false -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, Crec0}
                                                                    end
                                                                end
                                                            end
                                                        end
                                                    end
                                                end
                                            end
                                        end
                                    end
                                end;
                                false -> case (((Op =:= 'add-i') orelse (Op =:= 'add-i12') orelse (Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) andalso
                                    (Rbit > 0)) of
                                    true -> Rn_1 = xav_i2(Ins),
                                    Mag = case ((Op =:= 'add-i12') orelse (Op =:= 'sub-i12')) of
                                        true -> al_wrap((xav_i3(Ins) * 4096));
                                        false -> xav_i3(Ins)
                                    end,
                                    Delta = case ((Op =:= 'sub-i') orelse (Op =:= 'sub-i12')) of
                                        true -> al_wrap((0 - Mag));
                                        false -> Mag
                                    end,
                                    case ((Rn_1 =:= 28) orelse maps:is_key(Rn_1, TcIn)) of
                                        true -> {values, al_put(Tc0, Rd, al_wrap((case (Rn_1 =:= 28) of
    true -> 0;
    false -> maps:get(Rn_1, TcIn, nil)
end + Delta))), Stk0, Unk0, Ctop0, Ccand0, Crec0};
                                        false -> case ((al_truthy(Framed) andalso (Rn_1 =:= 29)) orelse (Rn_1 =:= 31) orelse maps:is_key(Rn_1, StkIn)) of
                                            true -> Bo = case (Rn_1 =:= 29) of
                                                true -> FpOff;
                                                false -> case (Rn_1 =:= 31) of
                                                    true -> SpOff;
                                                    false -> maps:get(Rn_1, StkIn, nil)
                                                end
                                            end,
                                            {values, Tc0, al_put(Stk0, Rd, al_wrap((Bo + Delta))), Unk0, Ctop0, Ccand0, Crec0};
                                            false -> case ((Op =:= 'add-i') andalso
                                                (Delta =:= 32) andalso
                                                (Rn_1 < 31) andalso
                                                (not ((al_at(St, 27) band xav_bit(Rn_1)) =:= 0))) of
                                                true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, (Ccand0 bor Rbit), Crec0};
                                                false -> case ((Rn_1 =:= 29) orelse
                                                    (Rn_1 =:= 30) orelse
                                                    ((Rn_1 < 31) andalso
                                                        (not (((UnkIn bor (CtopIn bor (CcandIn bor CrecIn))) band xav_bit(Rn_1)) =:= 0)))) of
                                                    true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0};
                                                    false -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, Crec0}
                                                end
                                            end
                                        end
                                    end;
                                    false -> case (((Op =:= 'add-r') orelse (Op =:= 'sub-r') orelse (Op =:= 'add-ext') orelse (Op =:= 'sub-ext')) andalso
                                        (Rbit > 0)) of
                                        true -> Rn_2 = xav_i2(Ins),
                                        Rm = xav_i3(Ins),
                                        IsSub = ((Op =:= 'sub-r') orelse (Op =:= 'sub-ext')),
                                        HasC = (maps:is_key(Rm, Consts) andalso (maps:get(Rm, Consts, nil) >= 0)),
                                        Delta_1 = case al_truthy(HasC) of
                                            true ->
                                                case al_truthy(IsSub) of
                                                    true -> al_wrap((0 - maps:get(Rm, Consts, nil)));
                                                    false -> maps:get(Rm, Consts, nil)
                                                end;
                                            false -> 0
                                        end,
                                        Pm = (xav_a64_all_ptr_mask(St) bor case ((Op =:= 'add-ext') orelse (Op =:= 'sub-ext')) of
    true -> xav_bit(31);
    false -> 0
end),
                                        RmPtr = ((Rm < 31) andalso (not ((Pm band xav_bit(Rm)) =:= 0))),
                                        case ((not al_truthy(RmPtr)) andalso ((Rn_2 =:= 28) orelse maps:is_key(Rn_2, TcIn))) of
                                            true -> case al_truthy(HasC) of
                                                true ->
                                                    {values, al_put(Tc0, Rd, al_wrap((case (Rn_2 =:= 28) of
    true -> 0;
    false -> maps:get(Rn_2, TcIn, nil)
end + Delta_1))), Stk0, Unk0, Ctop0, Ccand0, Crec0};
                                                false -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0}
                                            end;
                                            false -> case ((not al_truthy(RmPtr)) andalso
                                                ((al_truthy(Framed) andalso (Rn_2 =:= 29)) orelse
                                                    (((Op =:= 'add-ext') orelse (Op =:= 'sub-ext')) andalso (Rn_2 =:= 31)) orelse
                                                    maps:is_key(Rn_2, StkIn))) of
                                                true -> case al_truthy(HasC) of
                                                    true ->
                                                        Bo_1 = case (Rn_2 =:= 29) of
                                                            true -> FpOff;
                                                            false -> case (Rn_2 =:= 31) of
                                                                true -> SpOff;
                                                                false -> maps:get(Rn_2, StkIn, nil)
                                                            end
                                                        end,
                                                        {values, Tc0, al_put(Stk0, Rd, al_wrap((Bo_1 + Delta_1))), Unk0, Ctop0, Ccand0, Crec0};
                                                    false -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0}
                                                end;
                                                false -> case (not ((xav_a64_gpr_val_read_mask(Ins) band Pm) =:= 0)) of
                                                    true -> {values, Tc0, Stk0, (Unk0 bor Rbit), Ctop0, Ccand0, Crec0};
                                                    false -> {values, Tc0, Stk0, Unk0, Ctop0, Ccand0, Crec0}
                                                end
                                            end
                                        end;
                                        false -> Pm_1 = (xav_a64_all_ptr_mask(St) bor xav_bit(31)),
                                        ReadsPtr = (not ((xav_a64_gpr_val_read_mask(Ins) band Pm_1) =:= 0)),
                                        {values, Tc0, Stk0, (Unk0 bor case al_truthy(ReadsPtr) of
    true -> (Wmask band 2147483647);
    false -> xav_a64_link_taint_mask(Ins, St, Wmask, T2InB)
end), Ctop0, Ccand0, Crec0}
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Write mask of `ins` for facts anchored on the current `x27` (`hp-pre`, `hp-cand`): a call may allocate or collect,
%% moving `x27` and `x26`, so `bl`/`blr` count as writing both.
% local
% -spec xav_a64_hp_wmask(list(), integer()) -> integer().
xav_a64_hp_wmask(Ins, Wmask) ->
    case ((al_car(Ins) =:= bl) orelse (al_car(Ins) =:= blr)) of
        true -> (Wmask bor (xav_bit(27) bor xav_bit(26)));
        false -> Wmask
    end.

%% Advance `hp-pre` (positive 8-byte-aligned deltas above `x27` and dynamic alignment mask `100`, xav-a64-hp-pre-step).
% local
% -spec xav_a64_step_hp_pre(list(), xai_int_int_map(), xai_int_int_map(), xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_step_hp_pre(Ins, HpPre, Consts, Ubnds, Um, Wmask) ->
    Op = al_car(Ins),
    case ((al_len(HpPre) =:= 0) andalso
        (not ((Op =:= 'add-i') orelse
            (Op =:= 'add-i12') orelse
            (Op =:= 'add-r') orelse
            (Op =:= 'add-ext') orelse
            (Op =:= ubfm) orelse
            ((Op =:= 'and-bm') andalso (xav_i3(Ins) =:= 61) andalso (xav_i4(Ins) =:= 60))))) of
        true -> HpPre;
        false -> xav_a64_hp_pre_step(Ins, HpPre, Consts, Ubnds, Um, Wmask)
    end.

%% True when `lbl` names a static closure object (`rt_clo_*` excluding code routines `rt_clo_name` and
%% `rt_clo_name_in_table`, `rt_acr_clo_*`, `xclo_*` / `xclo:*` bare or behind an object prefix, xav-sclo-lbl-p),
%% whose tagged address `+ 4` is a real closure value.
% local
% -spec xav_a64_clo_lbl_p(any()) -> boolean().
xav_a64_clo_lbl_p(Lbl) ->
    case is_list(Lbl) of
        true ->
            case case al_truthy(xav_str_starts_with_p(Lbl, "rt_clo_")) of
                true ->
                    ((not (Lbl =:= "rt_clo_name")) andalso (not (Lbl =:= "rt_clo_name_in_table")));
                false -> nil
            end of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_str_starts_with_p(Lbl, "rt_acr_clo_") of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            xav_sclo_lbl_p(Lbl)
                    end
            end;
        false -> nil
    end.

%% Return how runtime routine `lbl` receives the closure it calls after only a tag check (so a forged tag-4 word reaches
%% an arbitrary code address, exactly like an inline `blr`): 1 in x0 (`rt_call_clo*`), 2 as `argv[0]` of the variadic
%% `(x0 = argc, x1 = argv)` convention (`rt_b_funcall`, `rt_b_apply`), or 0 for any other label.
% local
% -spec xav_a64_clo_disp_kind(any()) -> integer().
xav_a64_clo_disp_kind(Lbl) ->
    case (not is_list(Lbl)) of
        true -> 0;
        false -> case ((Lbl =:= "rt_call_clo") orelse
            (Lbl =:= "rt_call_clo_vec") orelse
            (Lbl =:= "rt_call_clo_task") orelse
            (Lbl =:= "rt_call_clo_task_vec")) of
            true -> 1;
            false -> case ((Lbl =:= "rt_b_funcall") orelse (Lbl =:= "rt_b_apply")) of
                true -> 2;
                false -> 0
            end
        end
    end.

%% Marker value in `consts` of a register holding the address of a verified, callable function entry or runtime routine
%% from `adr-lbl` (a legal rt_tail_guard target or rt_alloc_clo code pointer); far negative like xav-a64-code-lbl-mark.
% local
% -spec xav_a64_fn_entry_mark() -> integer().
xav_a64_fn_entry_mark() ->
    -1152921504606846973.

%% Marker value in `consts` of a register holding the address of a verified function entry that reads x9 as its
%% closure environment (xav-a64-env-fn-p): a legal rt_alloc_clo code pointer, never a rt_tail_guard target (W9-3: only
%% the reader's own entry, xav-a64-self-entry-mark, while x9 is its unmodified entry closure).
% local
% -spec xav_a64_env_entry_mark() -> integer().
xav_a64_env_entry_mark() ->
    -1152921504606846972.

%% Marker value in `consts` of a register holding the address of a closure dispatcher of kind `k` (xav-a64-clo-disp-kind)
%% from `adr-lbl`: a legal rt_tail_guard target only when xav-a64-clo-disp-ok-p holds, never closure code.
% local
% -spec xav_a64_disp_mark(integer()) -> integer().
xav_a64_disp_mark(K) ->
    al_wrap((-1152921504606846973 + al_wrap((2 * K)))).

%% Return the `consts` marker for `adr-lbl` of non-local label `lbl`: the dispatcher or function-entry marker when a
%% direct `bl`/`b` to it would pass xav-a64-target-policy-err, or 0 for trap/unwind labels, the register-target
%% trampolines (`rt_tail_guard*`, `rt_alloc_clo`) and every rejected or data label.
% local
% -spec xav_a64_code_addr_mark(any(), xai_str_set(), boolean()) -> integer().
xav_a64_code_addr_mark(Lbl, FnEntries, StrictP) ->
    case (not is_list(Lbl)) of
        true -> 0;
        false -> case (al_truthy(xav_a64_trap_lbl_p(Lbl)) orelse
            al_truthy(xav_str_starts_with_p(Lbl, "rt_tail_guard")) orelse
            (Lbl =:= "rt_alloc_clo") orelse
            (Lbl =:= "rt_arena_unwind_to")) of
            true -> 0;
            false -> case (not (xav_a64_target_policy_err(Lbl, FnEntries, StrictP, "", 0) =:= "")) of
                true -> 0;
                false -> case (xav_a64_clo_disp_kind(Lbl) > 0) of
                    true -> xav_a64_disp_mark(xav_a64_clo_disp_kind(Lbl));
                    false -> case al_truthy(xav_rt_variadic_name_p(Lbl)) of
                        true -> 0;
                        false -> case al_truthy(xav_a64_env_fn_p(Lbl, FnEntries)) of
                            true -> xav_a64_env_entry_mark();
                            false -> xav_a64_fn_entry_mark()
                        end
                    end
                end
            end
        end
    end.

%% `m` without every key whose 8-byte word `[k, k + 8)` overlaps the byte span `[lo, hi)` (an unordered map-fold: the
%% deletions do not depend on the visiting order, so no sorted key list is built).
% local
% -spec xav_a64_del_overlap(xai_int_int_map(), integer(), integer()) -> xai_int_int_map().
xav_a64_del_overlap(M, Lo, Hi) ->
    case (al_len(M) =:= 0) of
        true -> M;
        false ->
            al_map_fold(fun(Acc, K, _V) -> case ((K < Hi) andalso (al_wrap((K + 8)) > Lo)) of
        true -> maps:remove(K, Acc);
        false -> Acc
    end end, M, M)
    end.

%% `m` with every key below `lim` released (stack words under sp, which a callee, the unwinder or a signal frame may
%% overwrite): such a word loses its eligibility (bit 1) but keeps its static-address (bit 2) and dead scratch (bit 4)
%% taint, since lowering sp again exposes the same bytes; a key left with no bit is dropped.
% local
% -spec xav_a64_del_below(xai_int_int_map(), integer()) -> xai_int_int_map().
xav_a64_del_below(M, Lim) ->
    al_map_fold(fun(Acc, K, V) -> case (K >= Lim) of
        true -> Acc;
        false -> case ((V band 6) =:= 0) of
            true -> maps:remove(K, Acc);
            false -> case ((V band 1) =:= 0) of
                true -> Acc;
                false -> al_put(Acc, K, (V band 6))
            end
        end
    end end, M, M).

%% True when GPR `r` (0..30) is closure-eligible in mask `em`.
% local
% -spec xav_a64_elig_reg_p(any(), integer()) -> boolean().
xav_a64_elig_reg_p(R, Em) ->
    case al_truthy(fixnump(R)) of
        true ->
            ((R >= 0) andalso (R < 31) andalso (not ((Em band xav_bit(R)) =:= 0)));
        false -> nil
    end.

%% True when a 64-bit load of `[base + off]` may yield a closure-eligible word: an own stack slot only when it was last
%% written whole by an eligible register, a TC word only in the extra-argument (512..8703) or multi-value root
%% (232..263) areas and not forged in this function, never through x26/x27 or a TC/frame/catch pointer of unknown
%% offset, and otherwise heap or global memory under the AIR-verified typed-value invariant.
% local
% -spec xav_a64_load_elig_p(integer(), integer(), list()) -> boolean().
xav_a64_load_elig_p(Base, Off, St) ->
    {values, IsStk, Boff} = xav_a64_stk_base_off(Base, St),
    case al_truthy(IsStk) of
        true -> ((al_map_get_or(al_at(St, 23), al_wrap((Boff + Off)), 0) band 1) =:= 1);
        false ->
            {values, IsTc, Toff} = xav_a64_tc_base_off(Base, al_at(St, 14)),
            case al_truthy(IsTc) of
                true ->
                    W = al_wrap((Toff + Off)),
                    (((W band 7) =:= 0) andalso
                        ((al_map_get_or(al_at(St, 24), W, 0) band 1) =:= 0) andalso
                        (not maps:is_key(-16, al_at(St, 24))) andalso
                        (((W >= 232) andalso (W < 264)) orelse ((W >= 512) andalso (W < 8704))));
                false ->
                    SaRaw = al_at(St, 25),
                    SaAll = ((SaRaw band 1073741823) bor (SaRaw bsr 30)),
                    ((Base < 31) andalso
                        (not (Base =:= 26)) andalso
                        (not (Base =:= 27)) andalso
                        (((SaAll bor xav_a64_all_ptr_mask(St)) band xav_bit(Base)) =:= 0))
            end
    end.

%% True when register-offset index `x` keeps a load in heap memory: XZR, or a register that is neither a frame / stack /
%% TC / catch pointer, x26/x27, nor a static label address (with shift 0 the index is a full address operand).
% local
% -spec xav_a64_heap_index_p(integer(), list()) -> boolean().
xav_a64_heap_index_p(X, St) ->
    case (X =:= 31) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            begin
                SaRaw = al_at(St, 25),
                SaAll = ((SaRaw band 1073741823) bor (SaRaw bsr 30)),
                ((not (X =:= 26)) andalso
                    (not (X =:= 27)) andalso
                    (not al_truthy(xav_a64_frame_ptr_reg_p(X, St))) andalso
                    ((SaAll band xav_bit(X)) =:= 0))
            end
    end.

%% Return the closure-eligibility bits a GPR-writing `ins` generates (A7). A register is eligible when, if its low 3
%% bits are the closure tag 4, it holds a real closure: call results x0..x7, copies and `csel` of eligible registers,
%% 64-bit loads passing xav-a64-load-elig-p (a dynamic `ldr-rx` only from heap memory), an `adr-lbl-add` of a closure
%% label + 4, an `adr-ldr-x` of a value cell, `cset`, and an exact `movz`/`movk` constant (post-step `nconsts`)
%% whose low 3 bits are not 4; 0 for every other op.
% local
% -spec xav_a64_elig_gen(list(), list(), integer(), xai_int_int_map()) -> integer().
xav_a64_elig_gen(Ins, St, Rbit, Nconsts) ->
    Op = al_car(Ins),
    Em = al_at(St, 22),
    case Op of
        AlCase_1 when AlCase_1 =:= bl; AlCase_1 =:= blr -> 255;
        cset -> Rbit;
        AlCase_2 when AlCase_2 =:= movz; AlCase_2 =:= movk -> Rd = xav_i1(Ins),
        case (maps:is_key(Rd, Nconsts) andalso
            (maps:get(Rd, Nconsts, nil) >= 0) andalso
            (not ((maps:get(Rd, Nconsts, nil) band 7) =:= 4))) of
            true -> Rbit;
            false -> 0
        end;
        'mov-rr' -> case al_truthy(xav_a64_elig_reg_p(xav_i2(Ins), Em)) of
            true -> Rbit;
            false -> 0
        end;
        csel -> case (al_truthy(xav_a64_elig_reg_p(xav_i2(Ins), Em)) andalso
            al_truthy(xav_a64_elig_reg_p(xav_i3(Ins), Em))) of
            true -> Rbit;
            false -> 0
        end;
        AlCase_3 when AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'ldur-x' -> case al_truthy(xav_a64_load_elig_p(xav_i2(Ins), xav_i3(Ins), St)) of
            true -> Rbit;
            false -> 0
        end;
        AlCase_4 when AlCase_4 =:= 'ldar-x'; AlCase_4 =:= 'ldaxr-x' -> case al_truthy(xav_a64_load_elig_p(xav_i2(Ins), 0, St)) of
            true -> Rbit;
            false -> 0
        end;
        'ldr-rx' -> B = xav_i2(Ins),
        X = xav_i3(Ins),
        case ((not (B =:= 31)) andalso
            (not (B =:= 29)) andalso
            (not (B =:= 28)) andalso
            (not maps:is_key(B, al_at(St, 14))) andalso
            (not maps:is_key(B, al_at(St, 15))) andalso
            al_truthy(xav_a64_heap_index_p(X, St)) andalso
            al_truthy(xav_a64_load_elig_p(B, 0, St))) of
            true -> Rbit;
            false -> 0
        end;
        AlCase_5 when AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'ldp-post' -> R1 = xav_i1(Ins),
        R2 = xav_i2(Ins),
        B_1 = xav_i3(Ins),
        Off = case (Op =:= 'ldp-post') of
            true -> 0;
            false -> al_wrap((8 * xav_i4(Ins)))
        end,
        (case ((R1 < 31) andalso al_truthy(xav_a64_load_elig_p(B_1, Off, St))) of
    true -> xav_bit(R1);
    false -> 0
end bor case ((R2 < 31) andalso al_truthy(xav_a64_load_elig_p(B_1, al_wrap((Off + 8)), St))) of
    true -> xav_bit(R2);
    false -> 0
end);
        'adr-lbl-add' -> case (al_truthy(xav_a64_clo_lbl_p(xav_i2(Ins))) andalso (xav_i3(Ins) =:= 4)) of
            true -> Rbit;
            false -> 0
        end;
        'adr-ldr-x' -> case al_truthy(xav_a64_value_cell_lbl_p(xav_i2(Ins))) of
            true -> Rbit;
            false -> 0
        end;
        _ -> 0
    end.

%% Return the address-register bitmask (base, plus index for `ldr-r*`) of a GPR load `ins`, or -1 for any other op.
% local
% -spec xav_a64_load_addr_mask(list()) -> integer().
xav_a64_load_addr_mask(Ins) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'ldr-x'; AlCase_1 =:= 'ldr-w'; AlCase_1 =:= 'ldrsw-x'; AlCase_1 =:= 'ldr-h'; AlCase_1 =:= 'ldrsh-x'; AlCase_1 =:= 'ldr-b'; AlCase_1 =:= 'ldrsb-x'; AlCase_1 =:= 'ldur-x'; AlCase_1 =:= 'ldur-w'; AlCase_1 =:= 'ldursw-x'; AlCase_1 =:= 'ldur-h'; AlCase_1 =:= 'ldursh-x'; AlCase_1 =:= 'ldur-b'; AlCase_1 =:= 'ldursb-x'; AlCase_1 =:= 'ldar-x'; AlCase_1 =:= 'ldar-w'; AlCase_1 =:= 'ldar-h'; AlCase_1 =:= 'ldar-b'; AlCase_1 =:= 'ldaxr-x'; AlCase_1 =:= 'ldaxr-w'; AlCase_1 =:= 'ldaxr-h'; AlCase_1 =:= 'ldaxr-b' -> xav_a64_reg_bit(xav_i2(Ins), nil);
        AlCase_2 when AlCase_2 =:= 'ldr-rx'; AlCase_2 =:= 'ldr-rw'; AlCase_2 =:= 'ldrsw-rx'; AlCase_2 =:= 'ldr-rh'; AlCase_2 =:= 'ldrsh-rx'; AlCase_2 =:= 'ldr-rb'; AlCase_2 =:= 'ldrsb-rx' -> (xav_a64_reg_bit(xav_i2(Ins), nil) bor xav_a64_reg_bit(xav_i3(Ins), nil));
        AlCase_3 when AlCase_3 =:= 'ldp-off'; AlCase_3 =:= 'ldp-post' -> xav_a64_reg_bit(xav_i3(Ins), nil);
        _ -> -1
    end.

%% Advance `ftop-m`: a 64-bit load of the catch top word [x28 + 208] (directly or through an exact TC pointer) and copies
%% of it hold the current top; any catch-top store or call clears the mask (the top may have changed).
% local
% -spec xav_a64_step_ftop(list(), list(), integer()) -> integer().
xav_a64_step_ftop(Ins, St, Wmask) ->
    Op = al_car(Ins),
    F0 = (al_at(St, 27) band ((Wmask band 2147483647) bxor 2147483647)),
    Rd = case (al_pairp(al_cdr(Ins)) andalso al_truthy(fixnump(xav_i1(Ins)))) of
        true -> xav_i1(Ins);
        false -> -1
    end,
    case ((Op =:= bl) orelse (Op =:= blr) orelse al_truthy(xav_a64_top_store_p(Ins, St))) of
        true -> 0;
        false -> case ((Rd < 0) orelse (Rd >= 31)) of
            true -> F0;
            false -> case ((Op =:= 'mov-rr') andalso
                (xav_i2(Ins) < 31) andalso
                (not ((al_at(St, 27) band xav_bit(xav_i2(Ins))) =:= 0))) of
                true -> (F0 bor xav_bit(Rd));
                false -> case ((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) of
                    true -> {values, IsTc, Toff} = xav_a64_tc_base_off(xav_i2(Ins), al_at(St, 14)),
                    case (al_truthy(IsTc) andalso (al_wrap((Toff + xav_i3(Ins))) =:= 208)) of
                        true -> (F0 bor xav_bit(Rd));
                        false -> F0
                    end;
                    false -> F0
                end
            end
        end
    end.

%% Advance the static-label-address taint `sa-m` (bits 0..29 intra-procedural and direct-call static addresses; bits
%% 30..59 imprecise `clo-gen` union from indirect `blr`/`rt_call_clo`/`rt_b_funcall`/`rt_b_apply` calls): stores through
%% either half are rejected (xav-a64-check-store), and loads through low `sa-m` propagate taint and block closure
%% eligibility (xav-a64-load-elig-p).
% local
% -spec xav_a64_step_sa(list(), list(), integer(), integer(), boolean()) -> integer().
xav_a64_step_sa(Ins, St, Wmask, Csa, XstrB) ->
    Op = al_car(Ins),
    SaRaw = al_at(St, 25),
    W30 = (Wmask band 1073741823),
    case (W30 =:= 0) of
        true -> SaRaw;
        false -> case ((Op =:= bl) orelse (Op =:= blr)) of
            true -> Keep = (W30 bxor 1073741823),
            IsInd = ((Op =:= blr) orelse
                (xav_i1(Ins) =:= "rt_call_clo") orelse
                (xav_i1(Ins) =:= "rt_b_funcall") orelse
                (xav_i1(Ins) =:= "rt_b_apply")),
            IndHi = case al_truthy(IsInd) of true -> ((Csa band 2199023255552) =:= 0); false -> nil end,
            G8 = (Csa band 255),
            X0Hi = (not ((Csa band 8796093022208) =:= 0)),
            X1Hi = (not ((Csa band 4398046511104) =:= 0)),
            HiM = (case al_truthy(X0Hi) of
    true -> 1;
    false -> 0
end bor case al_truthy(X1Hi) of
    true -> 2;
    false -> 0
end),
            Lo = ((SaRaw band Keep) bor case al_truthy(IndHi) of
    true -> 0;
    false -> case al_truthy(IsInd) of
        true -> G8;
        false -> (G8 band (HiM bxor 255))
    end
end),
            Hi = (((SaRaw bsr 30) band Keep) bor case al_truthy(IndHi) of
    true -> G8;
    false -> case al_truthy(IsInd) of
        true -> 0;
        false -> HiM
    end
end),
            (Lo bor al_wrap((Hi bsl 30)));
            false -> case ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add')) of
                true -> Keep_1 = (W30 bxor 1073741823),
                Lo_1 = ((SaRaw band Keep_1) bor W30),
                Hi_1 = ((SaRaw bsr 30) band Keep_1),
                (Lo_1 bor al_wrap((Hi_1 bsl 30)));
                false -> case ((SaRaw =:= 0) andalso
                    (al_at(St, 28) =:= 0) andalso
                    al_truthy(case Op of
                        AlCase_1 when AlCase_1 =:= movz; AlCase_1 =:= movn; AlCase_1 =:= 'mov-rr'; AlCase_1 =:= 'add-i'; AlCase_1 =:= 'sub-i'; AlCase_1 =:= 'add-i12'; AlCase_1 =:= 'sub-i12'; AlCase_1 =:= 'add-r'; AlCase_1 =:= 'sub-r'; AlCase_1 =:= 'orr-r'; AlCase_1 =:= 'eor-r'; AlCase_1 =:= 'and-r'; AlCase_1 =:= 'and-bm'; AlCase_1 =:= 'orr-bm'; AlCase_1 =:= 'eor-bm'; AlCase_1 =:= ubfm; AlCase_1 =:= sbfm; AlCase_1 =:= cset; AlCase_1 =:= movk; AlCase_1 =:= csel; AlCase_1 =:= 'neg-r'; AlCase_1 =:= 'mvn-r'; AlCase_1 =:= mul; AlCase_1 =:= 'adds-i'; AlCase_1 =:= 'subs-i' -> true;
                        _ -> (xav_a64_load_addr_mask(Ins) < 0)
                    end)) of
                    true -> 0;
                    false -> Keep_2 = (W30 bxor 1073741823),
                    Sa = (SaRaw band 1073741823),
                    Hi_2 = (SaRaw bsr 30),
                    Sa0 = (Sa band Keep_2),
                    Hi0 = (Hi_2 band Keep_2),
                    Lm = xav_a64_load_addr_mask(Ins),
                    case al_truthy(xav_a64_fp_to_gpr_op_p(Op)) of
                        true -> case ((al_at(St, 28) band xav_a64_fp_src_mask(Ins)) =:= 0) of
                            true -> (Sa0 bor al_wrap((Hi0 bsl 30)));
                            false -> ((Sa0 bor W30) bor al_wrap((Hi0 bsl 30)))
                        end;
                        false -> case ((Op =:= 'ldp-off') orelse (Op =:= 'ldp-post')) of
                            true -> case ((SaRaw =:= 0) andalso
                                (al_len(al_at(St, 23)) =:= 0) andalso
                                (al_len(al_at(St, 24)) =:= 0) andalso
                                (Op =:= 'ldp-off') andalso
                                (xav_i3(Ins) =:= 29) andalso
                                al_truthy(al_at(St, 1)) andalso
                                (al_wrap((al_at(St, 3) + al_wrap((8 * xav_i4(Ins))))) >= al_at(St, 0))) of
                                true -> 0;
                                false -> xav_a64_step_sa_ldp(Ins, St, Sa0, Sa, Hi0, Hi_2, W30)
                            end;
                            false -> case (Lm >= 0) of
                                true -> Lm1 = case al_truthy(XstrB) of
                                    true -> (Lm band (xav_a64_reg_bit(xav_i2(Ins), nil) bxor 2147483647));
                                    false -> Lm
                                end,
                                LSa = case (not ((Lm1 band Sa) =:= 0)) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case (not al_truthy(XstrB)) of true -> xav_a64_load_reads_sa_p(Ins, St); false -> nil end
                                end,
                                LHi = case (not ((Lm1 band Hi_2) =:= 0)) of
                                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                    _ ->
                                        case (not al_truthy(XstrB)) of
                                            true ->
                                                case (al_len(al_at(St, 23)) > 0) of true -> xav_a64_load_reads_hi_p(Ins, St); false -> nil end;
                                            false -> nil
                                        end
                                end,
                                (case al_truthy(LSa) of
    true -> (Sa0 bor W30);
    false -> Sa0
end bor al_wrap((case al_truthy(LHi) of
    true -> (Hi0 bor W30);
    false -> Hi0
end bsl 30)));
                                false -> case ((Op =:= 'and-bm') andalso
                                    (xav_i4(Ins) =< 15) andalso
                                    ((al_wrap((xav_i4(Ins) + (al_wrap((64 - xav_i3(Ins))) band 63))) < 16) orelse
                                        (xav_i3(Ins) =:= 61))) of
                                    true -> (Sa0 bor al_wrap((Hi0 bsl 30)));
                                    false -> Rm = xav_a64_gpr_val_read_mask(Ins),
                                    Nlo = case ((Rm band Sa) =:= 0) of
                                        true -> Sa0;
                                        false -> (Sa0 bor W30)
                                    end,
                                    Nhi = case ((Rm band Hi_2) =:= 0) of
                                        true -> Hi0;
                                        false -> (Hi0 bor W30)
                                    end,
                                    (Nlo bor al_wrap((Nhi bsl 30)))
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when `op` moves or converts an FP/SIMD register into a GPR.
% local
% -spec xav_a64_fp_to_gpr_op_p(any()) -> boolean().
xav_a64_fp_to_gpr_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= 'fmov-xd'; AlCase_1 =:= 'fmov-xs'; AlCase_1 =:= 'fcvtzs-xd'; AlCase_1 =:= 'v-umov-b'; AlCase_1 =:= 'v-umov-h'; AlCase_1 =:= 'v-umov-s'; AlCase_1 =:= 'v-umov-d'; AlCase_1 =:= 'v-smov-b'; AlCase_1 =:= 'v-smov-h'; AlCase_1 =:= 'v-smov-s' -> true;
        _ -> nil
    end.

%% True when load `ins` may read a static-address tainted word of the own frame or thread context: an overlapping tainted
%% stack or TC word, a frame read below sp (a callee's stale data), or a register-offset load whose base or index is a
%% frame/stack/TC pointer (its slot is unknown). Spilling a label address and reloading it therefore keeps the taint.
% local
% -spec xav_a64_load_reads_sa_p(list(), list()) -> boolean().
xav_a64_load_reads_sa_p(Ins, St) ->
    Op = al_car(Ins),
    W = xav_a64_load_width(Op),
    Di = xav_a64_dyn_index(Ins),
    case (W =:= 0) of
        true -> nil;
        false -> case (Di >= 0) of
            true -> B = xav_i2(Ins),
            case (B =:= 31) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    case xav_a64_frame_ptr_reg_p(B, St) of
                        AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                        _ ->
                            case (Di < 31) of true -> xav_a64_frame_ptr_reg_p(Di, St); false -> nil end
                    end
            end;
            false -> B_1 = case ((Op =:= 'ldp-off') orelse
                (Op =:= 'ldp-post') orelse
                (Op =:= 'ldp-d-off') orelse
                (Op =:= 'ldp-q-off')) of
                true -> xav_i3(Ins);
                false -> xav_i2(Ins)
            end,
            Off = xav_a64_load_off(Ins),
            {values, IsStk, Boff} = xav_a64_stk_base_off(B_1, St),
            case al_truthy(IsStk) of
                true ->
                    Lo = al_wrap((Boff + Off)),
                    case (Lo < al_at(St, 0)) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            xav_a64_word_bit_overlap_p(al_at(St, 23), Lo, al_wrap((Lo + W)), 2)
                    end;
                false ->
                    {values, IsTc, Toff} = xav_a64_tc_base_off(B_1, al_at(St, 14)),
                    case al_truthy(IsTc) of
                        true ->
                            begin
                                Lo_1 = al_wrap((Toff + Off)),
                                case xav_a64_word_bit_overlap_p(al_at(St, 24), Lo_1, al_wrap((Lo_1 + W)), 2) of
                                    AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
                                    _ ->
                                        case maps:is_key(-16, al_at(St, 24)) of
                                            true ->
                                                xav_a64_tc_wr_overlap_p(Lo_1, al_wrap((Lo_1 + W)));
                                            false -> nil
                                        end
                                end
                            end;
                        false -> nil
                    end
            end
        end
    end.

%% Return the data register stored whole into the 8-byte word at `w` by a GPR store `ins` spanning from `elo`
%% (`str-x`/`stur-x` Rt, `stp-off`/`stp-pre` Rt1 or Rt2), or -1 for any partial, FP/SIMD or other store.
% local
% -spec xav_a64_word_src(list(), integer(), integer()) -> integer().
xav_a64_word_src(Ins, W, Elo) ->
    Op = al_car(Ins),
    case (not ((Elo band 7) =:= 0)) of
        true -> -1;
        false -> case (((Op =:= 'str-x') orelse (Op =:= 'stur-x')) andalso (W =:= Elo)) of
            true -> xav_i1(Ins);
            false -> case (((Op =:= 'stp-off') orelse (Op =:= 'stp-pre')) andalso (W =:= Elo)) of
                true -> xav_i1(Ins);
                false -> case (((Op =:= 'stp-off') orelse (Op =:= 'stp-pre')) andalso (W =:= al_wrap((Elo + 8)))) of
                    true -> xav_i2(Ins);
                    false -> -1
                end
            end
        end
    end.

%% True when a GPR store `ins` writes a static-address tainted data register (`sa`) into memory (Rt, and Rt2 of a pair).
% local
% -spec xav_a64_store_data_sa_p(list(), integer()) -> boolean().
xav_a64_store_data_sa_p(Ins, Sa) ->
    case al_car(Ins) of
        AlCase_1 when AlCase_1 =:= 'str-x'; AlCase_1 =:= 'str-w'; AlCase_1 =:= 'str-h'; AlCase_1 =:= 'str-b'; AlCase_1 =:= 'stur-x'; AlCase_1 =:= 'stur-w'; AlCase_1 =:= 'stur-h'; AlCase_1 =:= 'stur-b' -> (not ((Sa band xav_a64_reg_bit(xav_i1(Ins), nil)) =:= 0));
        AlCase_2 when AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'stp-pre' -> (not ((Sa band (xav_a64_reg_bit(xav_i1(Ins), nil) bor xav_a64_reg_bit(xav_i2(Ins), nil))) =:= 0));
        _ -> nil
    end.

%% True when x9 of `st` is a guarded closure that is no static closure record: no static-label-address taint (sa-m),
%% which every `adr-lbl` / `adr-lbl-add` result carries, so a 40-byte record without captured slots never becomes the
%% environment of a function that reads x9 (xav-sclo-err).
% local
% -spec xav_a64_env_x9_ok_p(list()) -> boolean().
xav_a64_env_x9_ok_p(St) ->
    ((not ((al_at(St, 11) band 512) =:= 0)) andalso ((al_at(St, 25) band 549755814400) =:= 0)).

%% Check per-instruction policy rules (calls, indirect calls, `adr-lbl`/`adr-str-x`, and FP/SIMD pointer escape).
% local
% -spec xav_a64_check_inst_policy(list(), list(), xai_str_set(), xai_str_set(), boolean(), string(), integer(), list()) -> string().
xav_a64_check_inst_policy(Ins, St, FnEntries, LocalLbls, StrictP, FnName, Idx, Ctx) ->
    Op = al_car(Ins),
    case (Op =:= bl) of
        true -> Pe = xav_a64_target_policy_err(xav_i1(Ins), FnEntries, StrictP, FnName, Idx),
        case (Pe =:= "") of
            true -> xav_a64_sink_err(xav_i1(Ins), St, FnEntries, Ctx, FnName, Idx);
            false -> Pe
        end;
        false -> case (Op =:= blr) of
            true -> Bad0 = (255 band (xav_a64_all_ptr_mask(St) bor al_at(St, 33))),
            Am = case ((not (Bad0 =:= 0)) orelse (not (al_at(al_at(Ctx, 9), 4) =:= 0))) of
                true -> xav_env_a_clo_use(al_at(Ctx, 3), al_wrap((Idx - 1)), 32, xav_i1(Ins), true);
                false -> 0
            end,
            Bad = (Bad0 band Am),
            case ((al_at(St, 12) band xav_bit(xav_i1(Ins))) =:= 0) of
                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": unvalidated indirect call blr x" ++ al_str(xav_i1(Ins)));
                false -> case ((al_at(St, 11) band xav_bit(9)) =:= 0) of
                    true -> (FnName ++ "@" ++ al_str(Idx) ++ ": closure call blr x" ++ al_str(xav_i1(Ins)) ++ " without a guarded closure environment in x9");
                    false -> case (not al_truthy(xav_a64_env_wr_p(St, xav_i1(Ins)))) of
                        true -> (FnName ++ "@" ++ al_str(Idx) ++ ": closure call blr x" ++ al_str(xav_i1(Ins)) ++ " with the code word of a guarded closure" ++ " other than the closure environment x9 (mixed closure code word and environment)");
                        false -> case (not (Bad =:= 0)) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": frame/stack/TC pointer passed in x" ++ al_str(xav_first_bit_loop(Bad, 0)) ++ " to closure call blr");
                            false -> xav_a64_sa_ind_store_err(St, Ctx, Am, FnName, Idx, "closure call blr")
                        end
                    end
                end
            end;
            false -> case ((Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add')) of
                true -> xav_a64_adr_policy_err(xav_i2(Ins), FnEntries, LocalLbls, StrictP, FnName, Idx);
                false -> case (Op =:= 'adr-ldr-x') of
                    true -> xav_a64_adr_ldr_policy_err(xav_i2(Ins), FnEntries, FnName, Idx);
                    false -> case (Op =:= 'adr-str-x') of
                        true -> Glbl = xav_i3(Ins),
                        case (not (is_list(Glbl) andalso
                            (al_truthy(xav_str_starts_with_p(Glbl, "xglb_")) orelse
                                al_truthy(xav_str_starts_with_p(Glbl, "xpc_"))))) of
                            true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-str-x to non-global/counter label: " ++ al_str(Glbl));
                            false -> case (not ((xav_a64_gpr_val_read_mask(Ins) band (xav_a64_all_ptr_mask(St) bor al_at(St, 33))) =:= 0)) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden adr-str-x escaping TC/frame/stack pointer to global: " ++ Glbl);
                                false -> ""
                            end
                        end;
                        false -> case ((Op =:= 'fmov-dx') orelse
                            (Op =:= 'fmov-sx') orelse
                            (Op =:= 'scvtf-dx') orelse
                            (Op =:= 'v-dup-gpr')) of
                            true -> case (not ((xav_a64_gpr_val_read_mask(Ins) band (xav_a64_all_ptr_mask(St) bor al_at(St, 33))) =:= 0)) of
                                true -> (FnName ++ "@" ++ al_str(Idx) ++ ": forbidden move of TC/frame/stack pointer into FP/SIMD register");
                                false -> ""
                            end;
                            false -> ""
                        end
                    end
                end
            end
        end
    end.

%% Update saved catch-top spill tracking `(flags, x9-save-sp)` across one instruction, invalidating `x9-save-sp`
%% if any stack store overlaps `[x9-save-sp, x9-save-sp + 16)` or if `sp` rises above it.
% local
% -spec xav_a64_step_x9_save(list(), list(), integer(), integer(), integer()) -> {integer(), integer()}.
xav_a64_step_x9_save(Ins, St, Wmask, Nsp, F1) ->
    X9s = al_at(St, 21),
    case ((al_car(Ins) =:= 'stp-pre') andalso
        (Ins =:= ['stp-pre', 9, 30, 31, -2]) andalso
        (not ((F1 band 2) =:= 0))) of
        true -> {values, (F1 bor 4), Nsp};
        false -> case ((al_car(Ins) =:= 'ldp-post') andalso
            (Ins =:= ['ldp-post', 9, 30, 31, 2]) andalso
            (not ((F1 band 4) =:= 0)) andalso
            (X9s < 0) andalso
            (al_at(St, 0) =:= X9s)) of
            true -> {values, ((F1 band (4 bxor 67108863)) bor 2), 0};
            false -> FW9 = case (not ((Wmask band xav_bit(9)) =:= 0)) of
                true -> (F1 band (2 bxor 67108863));
                false -> F1
            end,
            Clob = case (X9s >= 0) of
                true -> nil;
                false ->
                    case (Nsp > X9s) of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            begin
                                {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
                                case (not al_truthy(IsSt)) of
                                    true -> nil;
                                    false ->
                                        {values, IsStk, Boff} = xav_a64_stk_base_off(Base, St),
                                        case al_truthy(IsStk) of
                                            true ->
                                                ((al_wrap((Boff + Lo)) < al_wrap((X9s + 16))) andalso (al_wrap((Boff + Hi)) > X9s));
                                            false -> nil
                                        end
                                end
                            end
                    end
            end,
            case al_truthy(Clob) of
                true -> {values, (FW9 band (4 bxor 67108863)), 0};
                false -> {values, FW9, X9s}
            end
        end
    end.

%% Advance the closure masks across one instruction: `clo-m` (guarded closures, kept by copies), `clofn-m` (code words
%% loaded by `ldur-x d s 4` from a guarded, untainted closure) and `elig-m` (xav-a64-elig-gen on written GPRs).
% local
% -spec xav_a64_step_clo(list(), list(), integer(), xai_int_int_map()) -> {integer(), integer(), integer()}.
xav_a64_step_clo(Ins, St, Wmask, Nconsts) ->
    Op = al_car(Ins),
    Keep = (Wmask bxor 2147483647),
    Rd = case (al_pairp(al_cdr(Ins)) andalso al_truthy(fixnump(xav_i1(Ins)))) of
        true -> xav_i1(Ins);
        false -> -1
    end,
    Rbit = case ((Rd >= 0) andalso (Rd < 31) andalso (not ((Wmask band xav_bit(Rd)) =:= 0))) of
        true -> xav_bit(Rd);
        false -> 0
    end,
    Clo0 = (al_at(St, 11) band Keep),
    Clofn0 = (al_at(St, 12) band Keep),
    {values, case ((Op =:= 'mov-rr') andalso
    (Rbit > 0) andalso
    (xav_i2(Ins) < 31) andalso
    (not ((al_at(St, 11) band xav_bit(xav_i2(Ins))) =:= 0))) of
    true -> (Clo0 bor Rbit);
    false -> case ((Op =:= 'adr-lbl-add') andalso
        (Rbit > 0) andalso
        al_truthy(xav_a64_clo_lbl_p(xav_i2(Ins))) andalso
        (xav_i3(Ins) =:= 4)) of
        true -> (Clo0 bor Rbit);
        false -> Clo0
    end
end, case ((Op =:= 'ldur-x') andalso
    (Rbit > 0) andalso
    (xav_i3(Ins) =:= 4) andalso
    (not ((al_at(St, 11) band xav_bit(xav_i2(Ins))) =:= 0)) andalso
    (((xav_a64_all_ptr_mask(St) bor al_at(St, 33)) band xav_bit(xav_i2(Ins))) =:= 0)) of
    true -> (Clofn0 bor Rbit);
    false -> Clofn0
end, ((al_at(St, 22) band Keep) bor (xav_a64_elig_gen(Ins, St, Rbit, Nconsts) band Wmask))}.

%% True when GPR `s` holds the value of x9 in environment word `e` (x9 itself or a Q copy among x0..x28).
% local
% -spec xav_a64_env_x9_p(integer(), any()) -> boolean().
xav_a64_env_x9_p(E, S) ->
    case al_truthy(fixnump(S)) of
        true ->
            ((S >= 0) andalso (S < 29) andalso ((S =:= 9) orelse (not ((E band xav_bit(S)) =:= 0))));
        false -> nil
    end.

%% Environment word (slot 30) after `ins` from `st` (`wmask` its GPR write mask, `nclofn` the post-step clofn-m): a
%% write that may change x9 empties Q and WR (`mov-rr x9, s` of a register outside Q restarts Q as {s}; a copy from x9
%% or a Q register keeps x9's value); a `mov-rr` copy of x9 or a Q register joins Q, any other write leaves it; the
%% code-word load `ldur-x d s 4` of a guarded closure is WR when `s` is x9 or in Q. WR stays a subset of clofn-m, so
%% a blr / br / rt_tail_guard closure transfer passes the very closure its code word came from as the environment;
%% EN survives exactly while x9 keeps its value.
% local
% -spec xav_a64_step_env(list(), list(), integer(), integer()) -> integer().
xav_a64_step_env(Ins, St, Wmask, Nclofn) ->
    Ew = al_at(St, 30),
    case ((Wmask band 1073741823) =:= 0) of
        true -> (Ew band (288230376151711744 bor (536870911 bor al_wrap(((Nclofn band 536870911) bsl 29)))));
        false ->
            Op = al_car(Ins),
            En = (Ew band 288230376151711744),
            Q = (Ew band 536870911),
            Wr = ((Ew bsr 29) band 536870911),
            Keep = ((Wmask bxor -1) band 536870911),
            Q1 = (Q band Keep),
            Wr1 = ((Wr band Keep) band Nclofn),
            Mv = (Op =:= 'mov-rr'),
            D = case al_pairp(al_cdr(Ins)) of
                true -> xav_i1(Ins);
                false -> -1
            end,
            S = case ((al_truthy(Mv) orelse (Op =:= 'ldur-x')) andalso al_pairp(al_cdr(al_cdr(Ins)))) of
                true -> xav_i2(Ins);
                false -> -1
            end,
            SX9 = xav_a64_env_x9_p(Q, S),
            case (not ((Wmask band 512) =:= 0)) of
                true -> case (al_truthy(Mv) andalso (D =:= 9) andalso al_truthy(SX9)) of
                    true -> (En bor (Q bor al_wrap(((Wr band Nclofn) bsl 29))));
                    false -> case (al_truthy(Mv) andalso
                        (D =:= 9) andalso
                        al_truthy(fixnump(S)) andalso
                        (S >= 0) andalso
                        (S < 29)) of
                        true -> xav_bit(S);
                        false -> 0
                    end
                end;
                false -> case (al_truthy(Mv) andalso
                    al_truthy(SX9) andalso
                    al_truthy(fixnump(D)) andalso
                    (D >= 0) andalso
                    (D < 29)) of
                    true -> (En bor ((Q1 bor xav_bit(D)) bor al_wrap((Wr1 bsl 29))));
                    false -> case ((Op =:= 'ldur-x') andalso
                        al_truthy(SX9) andalso
                        (xav_i3(Ins) =:= 4) andalso
                        al_truthy(fixnump(D)) andalso
                        (D >= 0) andalso
                        (D < 29)) of
                        true -> (En bor (Q1 bor al_wrap((((Wr1 bor xav_bit(D)) band Nclofn) bsl 29))));
                        false -> (En bor (Q1 bor al_wrap((Wr1 bsl 29))))
                    end
                end
            end
    end.

%% True when code-word register `r` holds the code word of a guarded closure bit-identical to x9 (env-w WR, slot 30).
% local
% -spec xav_a64_env_wr_p(list(), any()) -> boolean().
xav_a64_env_wr_p(St, R) ->
    case al_truthy(fixnump(R)) of
        true ->
            ((R >= 0) andalso (R < 29) andalso (not (((al_at(St, 30) bsr 29) band xav_bit(R)) =:= 0)));
        false -> nil
    end.

%% Step one non-branch AArch64 instruction (including `bl`/`blr`), returning `(values ok next-st err)`.
% local
% -spec xav_a64_step_inst(list(), list(), xai_str_set(), xai_str_set(), boolean(), string(), integer(), boolean(), boolean(), integer(), list()) -> {boolean(), list(), string()}.
xav_a64_step_inst(Ins, St, FnEntries, LocalLbls, StrictP, FnName, Idx, NextBrk, InPat, T2InB, Ctx) ->
    Op = al_car(Ins),
    Wmask = xav_a64_gpr_write_mask(Ins),
    W30 = (Wmask band 1073741823),
    IsCall = ((Op =:= bl) orelse (Op =:= blr)),
    NonstGpr = ((not (W30 =:= 0)) andalso
        (not al_truthy(IsCall)) andalso
        (not al_truthy(case Op of
            AlCase_1 when AlCase_1 =:= 'stlxr-x'; AlCase_1 =:= 'stlxr-w'; AlCase_1 =:= 'stlxr-h'; AlCase_1 =:= 'stlxr-b'; AlCase_1 =:= 'casal-x'; AlCase_1 =:= 'casal-w'; AlCase_1 =:= 'casal-h'; AlCase_1 =:= 'casal-b'; AlCase_1 =:= 'swpal-x'; AlCase_1 =:= 'swpal-w'; AlCase_1 =:= 'swpal-h'; AlCase_1 =:= 'swpal-b'; AlCase_1 =:= 'ldaddal-x'; AlCase_1 =:= 'ldaddal-w'; AlCase_1 =:= 'ldaddal-h'; AlCase_1 =:= 'ldaddal-b'; AlCase_1 =:= 'ldsetal-x'; AlCase_1 =:= 'ldsetal-w'; AlCase_1 =:= 'ldclral-x'; AlCase_1 =:= 'ldclral-w'; AlCase_1 =:= 'stp-pre'; AlCase_1 =:= 'adr-str-x' -> true;
            _ -> nil
        end))),
    PureAlu = case al_truthy(NonstGpr) of
        true ->
            case Op of
                AlCase_2 when AlCase_2 =:= movn; AlCase_2 =:= 'and-bm'; AlCase_2 =:= 'orr-bm'; AlCase_2 =:= 'eor-bm'; AlCase_2 =:= ubfm; AlCase_2 =:= sbfm; AlCase_2 =:= 'sub-i'; AlCase_2 =:= 'add-i12'; AlCase_2 =:= 'sub-i12'; AlCase_2 =:= 'adds-i'; AlCase_2 =:= 'subs-i'; AlCase_2 =:= 'neg-r'; AlCase_2 =:= 'mvn-r'; AlCase_2 =:= 'add-r'; AlCase_2 =:= 'sub-r'; AlCase_2 =:= 'orr-r'; AlCase_2 =:= 'eor-r'; AlCase_2 =:= 'and-r'; AlCase_2 =:= 'bic-r'; AlCase_2 =:= mul; AlCase_2 =:= sdiv; AlCase_2 =:= udiv -> true;
                _ -> nil
            end;
        false -> nil
    end,
    ESt = case al_truthy(NonstGpr) of
        true -> "";
        false -> xav_a64_check_store(Ins, St, StrictP, FnName, Idx, InPat, al_at(Ctx, 10))
    end,
    case (not (ESt =:= "")) of
        true -> {values, nil, St, ESt};
        false ->
            {values, ERes, NhpRem} = case (((Wmask band 470024192) =:= 0) andalso (not al_truthy(IsCall))) of
                true -> {values, "", al_at(St, 10)};
                false -> xav_a64_check_reserved_writes(Ins, St, Wmask, StrictP, FnName, Idx)
            end,
            EPol = case (not (ERes =:= "")) of
                true -> ERes;
                false -> case al_truthy(PureAlu) of
                    true -> "";
                    false -> xav_a64_inst_policy_err(Ins, St, FnEntries, LocalLbls, StrictP, FnName, Idx, T2InB, Ctx)
                end
            end,
            case (not (EPol =:= "")) of
                true -> {values, nil, St, EPol};
                false ->
                    {values, Okf, Nsp, Nfr, Nfps, Nfpo, Ef} = case (((Wmask band 1610612736) =:= 0) andalso
                        (not ((Op =:= 'stp-pre') orelse (Op =:= 'ldp-post') orelse al_truthy(IsCall))) andalso
                        (not (al_pairp(al_cdr(Ins)) andalso (xav_i1(Ins) =:= 31)))) of
                        true -> {values, true, al_at(St, 0), al_at(St, 1), al_at(St, 2), al_at(St, 3), ""};
                        false -> xav_a64_step_frame(Ins, St, Wmask, FnName, Idx, NextBrk)
                    end,
                    case (not al_truthy(Okf)) of
                        true -> {values, nil, St, Ef};
                        false ->
                            {values, Ndirty0, Nsaves0} = case (al_truthy(NonstGpr) andalso ((Wmask band 66584576) =:= 0)) of
                                true -> {values, al_at(St, 4), al_at(St, 5)};
                                false -> xav_a64_step_cs(Ins, St, Wmask)
                            end,
                            {values, Ndirty, Nsaves1} = case (not (W30 =:= 0)) of
                                true -> {values, Ndirty0, Nsaves0};
                                false -> xav_a64_step_cs_fp(Ins, St, Ndirty0, Nsaves0)
                            end,
                            Nsaves = case (al_truthy(al_at(St, 2)) andalso (not al_truthy(Nfps))) of
                                true -> #{};
                                false -> Nsaves1
                            end,
                            {values, Nub, Num} = case (((Wmask band 2147483647) =:= 0) orelse
                                ((al_at(St, 7) =:= 0) andalso
                                    al_truthy(case Op of
                                        AlCase_3 when AlCase_3 =:= 'mov-rr'; AlCase_3 =:= movn; AlCase_3 =:= movk; AlCase_3 =:= 'add-i'; AlCase_3 =:= 'sub-i'; AlCase_3 =:= 'add-i12'; AlCase_3 =:= 'sub-i12'; AlCase_3 =:= 'adds-i'; AlCase_3 =:= 'subs-i'; AlCase_3 =:= 'orr-bm'; AlCase_3 =:= 'eor-bm'; AlCase_3 =:= sbfm; AlCase_3 =:= 'neg-r'; AlCase_3 =:= 'mvn-r'; AlCase_3 =:= 'add-r'; AlCase_3 =:= 'sub-r'; AlCase_3 =:= 'orr-r'; AlCase_3 =:= 'eor-r'; AlCase_3 =:= 'and-r'; AlCase_3 =:= 'bic-r'; AlCase_3 =:= mul; AlCase_3 =:= sdiv; AlCase_3 =:= udiv; AlCase_3 =:= csel; AlCase_3 =:= 'ldur-x'; AlCase_3 =:= 'ldr-x'; AlCase_3 =:= 'ldp-off'; AlCase_3 =:= 'adr-lbl'; AlCase_3 =:= 'adr-lbl-add' -> true;
                                        _ -> nil
                                    end))) of
                                true -> {values, al_at(St, 6), al_at(St, 7)};
                                false -> xav_a64_step_ubnds(Ins, al_at(St, 6), al_at(St, 7), Wmask)
                            end,
                            {values, Ntc, Nstk, Nunk, Nctop, Nccand, Ncrec} = case ((Nsp =:= al_at(St, 0)) andalso
                                (Nfr =:= al_at(St, 1)) andalso
                                (Nfpo =:= al_at(St, 3)) andalso
                                (((Wmask band 2147483647) =:= 0) orelse
                                    ((al_len(al_at(St, 14)) =:= 0) andalso
                                        (al_len(al_at(St, 15)) =:= 0) andalso
                                        (al_at(St, 16) =:= 0) andalso
                                        (al_at(St, 17) =:= 0) andalso
                                        (al_at(St, 18) =:= 0) andalso
                                        (al_at(St, 19) =:= 0) andalso
                                        al_truthy(case Op of
                                            AlCase_4 when AlCase_4 =:= movz; AlCase_4 =:= movn; AlCase_4 =:= cset; AlCase_4 =:= movk; AlCase_4 =:= 'and-bm'; AlCase_4 =:= 'orr-bm'; AlCase_4 =:= 'eor-bm'; AlCase_4 =:= ubfm; AlCase_4 =:= sbfm; AlCase_4 =:= 'neg-r'; AlCase_4 =:= 'mvn-r'; AlCase_4 =:= mul; AlCase_4 =:= sdiv; AlCase_4 =:= udiv; AlCase_4 =:= 'adr-lbl'; AlCase_4 =:= 'adr-lbl-add' -> true;
                                            _ -> nil
                                        end)))) of
                                true -> {values, al_at(St, 14), al_at(St, 15), al_at(St, 16), al_at(St, 17), al_at(St, 18), al_at(St, 19)};
                                false -> xav_a64_step_ptrs(Ins, St, Wmask, Nfr, Nsp, Nfpo, T2InB)
                            end,
                            Nconsts0 = case (((Wmask band 2147483647) =:= 0) orelse
                                ((al_len(al_at(St, 13)) =:= 0) andalso
                                    (not ((Op =:= movz) orelse (Op =:= movn) orelse (Op =:= 'adr-lbl') orelse (Op =:= 'adr-lbl-add'))))) of
                                true -> al_at(St, 13);
                                false ->
                                    xav_a64_step_consts(
                                        Ins,
                                        al_at(St, 13),
                                        Wmask,
                                        FnEntries,
                                        StrictP,
                                        FnName,
                                        maps:is_key(FnName, al_at(al_at(Ctx, 9), 7)),
                                        al_at(al_at(Ctx, 9), 9)
                                    )
                            end,
                            Nconsts1 = case (not maps:is_key(101, Nconsts0)) of
                                true -> Nconsts0;
                                false -> xav_a64_inval_disc_consts(Nconsts0, Ins, St, Wmask, Nsp)
                            end,
                            Hwm = xav_a64_hp_wmask(Ins, Wmask),
                            NhpPre = xav_a64_step_hp_pre(Ins, al_at(St, 8), al_at(St, 13), al_at(St, 6), al_at(St, 7), Hwm),
                            Keep = (Wmask bxor 2147483647),
                            HpCand = case (not ((Hwm band (xav_bit(27) bor xav_bit(26))) =:= 0)) of
                                true -> 0;
                                false -> (al_at(St, 9) band Keep)
                            end,
                            F0 = (al_at(St, 20) band case (al_truthy(IsCall) orelse
    (((Op =:= 'str-x') orelse (Op =:= 'stur-x') orelse (Op =:= 'stp-off') orelse (Op =:= 'stp-pre')) andalso
        al_truthy(xav_a64_top_store_p(Ins, St)))) of
    true -> (9 bxor 67108863);
    false -> (1 bxor 67108863)
end),
                            F0b = case ((Op =:= bl) andalso (xav_i1(Ins) =:= "rt_alloc")) of
                                true -> (F0 bor 1);
                                false -> F0
                            end,
                            F1 = case al_truthy(xav_a64_mv_flags_active_p(Op, Ins, F0b, IsCall, Ctx)) of
                                true -> xav_a64_step_mv_flags(Ins, St, F0b, Wmask, al_at(Ctx, 4), al_at(Ctx, 2));
                                false -> F0b
                            end,
                            Ncd = case al_truthy(IsCall) of
                                true -> xav_a64_step_cd(Ins, St, Wmask, al_at(Ctx, 1));
                                false -> case ((al_at(St, 33) =:= 0) orelse ((Wmask band 2147483647) =:= 0)) of
                                    true -> al_at(St, 33);
                                    false -> xav_a64_step_cd(Ins, St, Wmask, al_at(Ctx, 1))
                                end
                            end,
                            Nus = case (al_null(al_at(St, 32)) andalso (Nsp =:= al_at(St, 0))) of
                                true -> nil;
                                false -> xav_a64_step_us(Ins, St, Nsp)
                            end,
                            {values, CloM, ClofnM, Nelig} = case ((Wmask band 2147483647) =:= 0) of
                                true -> {values, al_at(St, 11), al_at(St, 12), al_at(St, 22)};
                                false -> case al_truthy(PureAlu) of
                                    true -> {values, (al_at(St, 11) band Keep), (al_at(St, 12) band Keep), (al_at(St, 22) band Keep)};
                                    false -> xav_a64_step_clo(Ins, St, Wmask, Nconsts1)
                                end
                            end,
                            Csa = case al_truthy(IsCall) of
                                true -> xav_a64_call_sa_pack(Ins, St, Ctx);
                                false -> 0
                            end,
                            {values, Neslots, Ntcf} = case (al_truthy(NonstGpr) andalso (Nsp =:= al_at(St, 0))) of
                                true -> {values, al_at(St, 23), al_at(St, 24)};
                                false -> xav_a64_step_words(Ins, St, Nsp, Csa, al_at(al_at(Ctx, 9), 8))
                            end,
                            {values, F2, Nx9s} = case ((al_at(St, 21) >= 0) andalso ((Wmask band 512) =:= 0) andalso (not (Op =:= 'stp-pre'))) of
                                true -> {values, F1, al_at(St, 21)};
                                false -> xav_a64_step_x9_save(Ins, St, Wmask, Nsp, F1)
                            end,
                            F2b = case al_truthy(IsCall) of
                                true ->
                                    ((F2 band (33554432 bxor 67108863)) bor case (not ((Csa band 2199023255552) =:= 0)) of
    true -> 33554432;
    false -> 0
end);
                                false -> F2
                            end,
                            Nconsts = begin
                                Nc1 = case ((not al_truthy(NonstGpr)) andalso maps:is_key(4000, Nconsts1)) of
                                    true -> xav_a64_consts_slot_inval(Nconsts1, Ins, St);
                                    false -> Nconsts1
                                end,
                                case Op of
                                    AlCase_5 when AlCase_5 =:= bl; AlCase_5 =:= csel; AlCase_5 =:= cset; AlCase_5 =:= 'stur-x'; AlCase_5 =:= 'str-x'; AlCase_5 =:= 'stp-off'; AlCase_5 =:= 'ldur-x'; AlCase_5 =:= 'ldr-x'; AlCase_5 =:= 'ldp-off'; AlCase_5 =:= 'adr-lbl-add' -> xav_a64_step_consts_extra(Op, Ins, St, Ctx, Csa, Nc1, Idx);
                                    _ -> Nc1
                                end
                            end,
                            SaZero = ((al_at(St, 25) =:= 0) andalso (Csa =:= 0) andalso (al_at(St, 28) =:= 0)),
                            Lw = case (al_truthy(SaZero) andalso
                                (not al_truthy(PureAlu)) andalso
                                (not (Op =:= 'mov-rr')) andalso
                                (not (Op =:= 'add-i'))) of
                                true -> xav_a64_load_width(Op);
                                false -> 0
                            end,
                            Nsa = case (W30 =:= 0) of
                                true -> al_at(St, 25);
                                false -> case (al_truthy(SaZero) andalso
                                    (Lw =:= 0) andalso
                                    (not (Op =:= 'adr-lbl')) andalso
                                    (not (Op =:= 'adr-lbl-add'))) of
                                    true -> 0;
                                    false -> xav_a64_step_sa(
                                        Ins,
                                        St,
                                        Wmask,
                                        Csa,
                                        case ((Op =:= 'ldr-rb') orelse (Op =:= 'ldr-rx') orelse (Op =:= 'ldr-rw') orelse (Op =:= 'ldr-rh')) of
                                            true ->
                                                xav_a64_ro_load_ok_p(Ins, al_map_get_or(al_at(St, 13), xav_i2(Ins), 0), al_at(St, 6), al_at(St, 7));
                                            false -> nil
                                        end
                                    )
                                end
                            end,
                            Nfsa = case (al_truthy(SaZero) andalso ((not (W30 =:= 0)) orelse (Lw =:= 0))) of
                                true -> 0;
                                false -> xav_a64_step_fsa(Ins, St, Csa)
                            end,
                            Nst0 = xav_a64_mk_st(
                                Nsp,
                                Nfr,
                                Nfps,
                                Nfpo,
                                Ndirty,
                                Nsaves,
                                Nub,
                                Num,
                                NhpPre,
                                HpCand,
                                NhpRem,
                                CloM,
                                ClofnM,
                                Nconsts,
                                Ntc,
                                Nstk,
                                Nunk,
                                Nctop,
                                Nccand,
                                Ncrec,
                                F2b,
                                Nx9s,
                                case (Ncd =:= 0) of
                                    true -> Nelig;
                                    false -> (Nelig band (Ncd bxor 2147483647))
                                end,
                                Neslots,
                                Ntcf,
                                Nsa,
                                al_at(St, 26),
                                case ((al_at(St, 27) =:= 0) andalso (not (Op =:= 'ldr-x')) andalso (not (Op =:= 'ldur-x'))) of
                                    true -> 0;
                                    false -> xav_a64_step_ftop(Ins, St, Wmask)
                                end,
                                Nfsa,
                                case ((al_at(St, 29) =:= 0) andalso (not (Op =:= 'ldr-x')) andalso (not (Op =:= 'ldur-x'))) of
                                    true -> 0;
                                    false -> xav_a64_step_fuel(Ins, St, Wmask)
                                end,
                                case ((al_at(St, 30) =:= 0) andalso (not (Op =:= 'mov-rr')) andalso (not (Op =:= 'ldur-x'))) of
                                    true -> 0;
                                    false -> xav_a64_step_env(Ins, St, Wmask, ClofnM)
                                end,
                                al_at(St, 31),
                                Nus,
                                Ncd
                            ),
                            {values, true, case ((al_at(St, 31) =:= 0) andalso
    ((al_truthy(NonstGpr) andalso
            ((al_len(al_at(St, 23)) =:= 0) orelse (not ((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x'))))) orelse
        (not (al_truthy(IsCall) orelse
            (Op =:= 'str-x') orelse
            (Op =:= 'stur-x') orelse
            (Op =:= 'stp-off') orelse
            (Op =:= 'stp-pre') orelse
            (((Op =:= 'ldr-x') orelse (Op =:= 'ldur-x')) andalso (al_len(al_at(St, 23)) > 0)))))) of
    true -> Nst0;
    false -> xav_a64_step_post(Ins, St, Nst0, al_at(Ctx, 7))
end, ""}
                    end
            end
    end.

%% Return true when AArch64 opcode `op` terminates a basic block.
% local
% -spec xav_a64_term_op_p(any()) -> boolean().
xav_a64_term_op_p(Op) ->
    case Op of
        AlCase_1 when AlCase_1 =:= b; AlCase_1 =:= br; AlCase_1 =:= ret; AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz; AlCase_1 =:= brk -> true;
        _ -> nil
    end.

%% Build `(imap bmap l2b local-lbls)` for one AArch64 function's instruction list.
% local
% -spec xav_a64_index_loop(list(), integer(), integer(), integer(), boolean(), list(), xai_str_int_map(), xai_str_set()) -> list().
xav_a64_index_loop(Insts, Idx, CurS, Nb, PrevTerm, BlksRev, L2b, Llbls) ->
    case (Insts =:= nil orelse Insts =:= []) of
        true ->
            B2 = case (Idx > CurS) of
                true -> al_cons(al_cons(CurS, Idx), BlksRev);
                false -> BlksRev
            end,
            [lists:reverse(B2), L2b, Llbls];
        false ->
            Ins = al_car(Insts),
            Op = case (is_list(Ins) andalso Ins =/= []) of
                true -> al_car(Ins);
                false -> nil
            end,
            IsLbl = (Op =:= lbl),
            Split = case (Idx > CurS) of
                true ->
                    case IsLbl of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> PrevTerm end;
                false -> nil
            end,
            Blks1 = case al_truthy(Split) of
                true -> al_cons(al_cons(CurS, Idx), BlksRev);
                false -> BlksRev
            end,
            Ns = case al_truthy(Split) of
                true -> Idx;
                false -> CurS
            end,
            Nb1 = case al_truthy(Split) of
                true -> al_wrap((Nb + 1));
                false -> Nb
            end,
            Lk = case al_truthy(IsLbl) of
                true -> xav_lbl_key(xav_i1(Ins));
                false -> nil
            end,
            L2b1 = case al_truthy(IsLbl) of
                true -> al_put(L2b, Lk, Nb1);
                false -> L2b
            end,
            Ll1 = case al_truthy(IsLbl) of
                true -> al_put(Llbls, Lk, true);
                false -> Llbls
            end,
            xav_a64_index_loop(
                al_cdr(Insts),
                al_wrap((Idx + 1)),
                Ns,
                Nb1,
                xav_a64_term_op_p(Op),
                Blks1,
                L2b1,
                Ll1
            )
    end.

%% Validate all instructions in `imap` linearly (opcode legality, operand bounds, `brk`, `--strict-unpriv`, `--allow-priv-isa`).
% local
% -spec xav_a64_precheck_loop_opts(list(), integer(), integer(), boolean(), string(), boolean(), boolean()) -> string().
xav_a64_precheck_loop_opts(Imap, I, N, PrevTrapBl, FnName, StrictP, AllowPriv) ->
    case (I >= N) of
        true -> "";
        false ->
            Ins = al_at(Imap, I),
            E = xav_a64_check_inst_op(Ins, FnName, I, PrevTrapBl, StrictP, AllowPriv),
            case (not (E =:= "")) of
                true -> E;
                false ->
                    IsTrapBl = case (is_list(Ins) andalso Ins =/= []) of
                        true ->
                            case (al_car(Ins) =:= bl) of true -> xav_a64_trap_lbl_p(xav_i1(Ins)); false -> nil end;
                        false -> nil
                    end,
                    xav_a64_precheck_loop_opts(Imap, al_wrap((I + 1)), N, IsTrapBl, FnName, StrictP, AllowPriv)
            end
    end.

%% Validate all instructions in `imap` linearly with `--allow-priv-isa` disabled (interprocedural CFG builder entrypoint).
% local
% -spec xav_a64_precheck_loop(list(), integer(), integer(), boolean(), string(), boolean()) -> string().
xav_a64_precheck_loop(Imap, I, N, PrevTrapBl, FnName, StrictP) ->
    xav_a64_precheck_loop_opts(Imap, I, N, PrevTrapBl, FnName, StrictP, nil).

%% Clone an AArch64 34-slot abstract state vector for an edge refinement.
% local
% -spec xav_a64_st_clone(list()) -> list().
xav_a64_st_clone(St) ->
    al_vec([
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
        al_at(St, 10),
        al_at(St, 11),
        al_at(St, 12),
        al_at(St, 13),
        al_at(St, 14),
        al_at(St, 15),
        al_at(St, 16),
        al_at(St, 17),
        al_at(St, 18),
        al_at(St, 19),
        al_at(St, 20),
        al_at(St, 21),
        al_at(St, 22),
        al_at(St, 23),
        al_at(St, 24),
        al_at(St, 25),
        al_at(St, 26),
        al_at(St, 27),
        al_at(St, 28),
        al_at(St, 29),
        al_at(St, 30),
        al_at(St, 31),
        al_at(St, 32),
        al_at(St, 33)
    ]).

%% Apply `(r < u)` to `st`, also tightening `sr` to `u - c` when `imap[i0 - 2]` is `(add-i r sr c)` on non-wrapping `sr`,
%% or tightening an adjacent same-block `(mov-rr d r)` / `(mov-rr r sr)` copy to `u`.
% local
% -spec xav_a64_st_with_ubnd_add(list(), list(), integer(), integer(), integer(), integer()) -> list().
xav_a64_st_with_ubnd_add(St, Imap, S, I0, R, U) ->
    St1 = xav_a64_st_with_ubnd(St, R, U),
    case (I0 < al_wrap((S + 2))) of
        true -> St1;
        false ->
            P2 = al_at(Imap, al_wrap((I0 - 2))),
            case ((al_car(P2) =:= 'mov-rr') andalso
                al_truthy(fixnump(xav_i1(P2))) andalso
                al_truthy(fixnump(xav_i2(P2))) andalso
                (xav_i1(P2) >= 0) andalso
                (xav_i1(P2) < 30) andalso
                (xav_i2(P2) >= 0) andalso
                (xav_i2(P2) < 30) andalso
                (not (xav_i1(P2) =:= xav_i2(P2))) andalso
                ((xav_i1(P2) =:= R) orelse (xav_i2(P2) =:= R))) of
                true -> xav_a64_st_with_ubnd(
                    St1,
                    case (xav_i1(P2) =:= R) of
                        true -> xav_i2(P2);
                        false -> xav_i1(P2)
                    end,
                    U
                );
                false -> case ((al_car(P2) =:= 'add-i') andalso
                    (xav_i1(P2) =:= R) andalso
                    al_truthy(fixnump(xav_i2(P2))) andalso
                    (xav_i2(P2) >= 0) andalso
                    (xav_i2(P2) < 30) andalso
                    (not (xav_i2(P2) =:= R)) andalso
                    al_truthy(fixnump(xav_i3(P2))) andalso
                    (xav_i3(P2) >= 1) andalso
                    (xav_i3(P2) < U) andalso
                    (not ((al_at(St, 7) band xav_bit(xav_i2(P2))) =:= 0))) of
                    true -> xav_a64_st_with_ubnd(St1, xav_i2(P2), al_wrap((U - xav_i3(P2))));
                    false -> St1
                end
            end
    end.

%% Apply an unsigned upper-bound refinement `(r < u)` onto an AArch64 abstract state.
% local
% -spec xav_a64_st_with_ubnd(list(), integer(), integer()) -> list().
xav_a64_st_with_ubnd(St, R, U) ->
    {values, Nu, Nm} = xav_a64_ubnd_tighten(al_at(St, 6), al_at(St, 7), R, U),
    al_put(al_put(xav_a64_st_clone(St), 6, Nu), 7, Nm).

%% `st` with the static-label taint (both `sa-m` halves) of `r` dropped: used only on edges that prove `r` equals a
%% small constant (`cbz` taken, `cmp-i r k` + `eq` taken / `ne` fallthrough), never on range bounds, since a value in
%% `[0, 4096)` may still carry bits of a label address (e.g. its low 12 bits).
% local
% -spec xav_a64_st_drop_sa(list(), integer()) -> list().
xav_a64_st_drop_sa(St, R) ->
    Sa = al_at(St, 25),
    case ((not (Sa =:= 0)) andalso
        (R >= 0) andalso
        (R < 30) andalso
        (not ((((Sa band 1073741823) bor (Sa bsr 30)) band xav_bit(R)) =:= 0))) of
        true ->
            K = (xav_bit(R) bxor 1073741823),
            al_put(xav_a64_st_clone(St), 25, ((Sa band K) bor al_wrap((((Sa bsr 30) band K) bsl 30))));
        false -> St
    end.

%% Set bit `bit` on slot `slot` of an AArch64 abstract state (for `hp-cand`, `clo-m`, `flags` edge refinements).
% local
% -spec xav_a64_st_set_bit(list(), integer(), integer()) -> list().
xav_a64_st_set_bit(St, Slot, Bit) ->
    Nv = xav_a64_st_clone(St),
    al_put(Nv, Slot, (al_at(St, Slot) bor Bit)).

%% Promote `r` to verified catch-record `crec-m` (clearing `unk-m` and `ccand-m` bits) on a proven `< x28+63392` edge.
% local
% -spec xav_a64_st_promote_crec(list(), integer()) -> list().
xav_a64_st_promote_crec(St, R) ->
    B = xav_bit(R),
    Clr = (B bxor 2147483647),
    Nv = xav_a64_st_clone(St),
    al_put(al_put(al_put(Nv, 16, (al_at(St, 16) band Clr)), 18, (al_at(St, 18) band Clr)), 19, (al_at(St, 19) bor B)).

%% Record a proven nursery limit check (`r <= x26`): set `hp-cand` bit and lift `hp-rem` if `hp-pre[r] > 0`.
% local
% -spec xav_a64_st_prove_hp(list(), integer()) -> list().
xav_a64_st_prove_hp(St, R) ->
    Nv = xav_a64_st_set_bit(St, 9, xav_bit(R)),
    D = al_map_get_or(al_at(St, 8), R, 0),
    case (D > al_at(St, 10)) of
        true -> al_put(Nv, 10, D);
        false -> Nv
    end.

%% Compute taken and fallthrough refined states for a conditional branch ending block `[s, e)`.
% local
% -spec xav_a64_refine_branch(list(), integer(), integer(), list()) -> {list(), list()}.
xav_a64_refine_branch(Imap, S, E, St) ->
    I0 = al_wrap((E - 1)),
    Ins0 = al_at(Imap, I0),
    Op0 = al_car(Ins0),
    case (Op0 =:= cbz) of
        true -> R = xav_i1(Ins0),
        StT0 = xav_a64_st_drop_sa(xav_a64_st_with_ubnd(St, R, 1), R),
        StT = case ((R < 31) andalso (not ((al_at(St, 27) band xav_bit(R)) =:= 0))) of
            true -> al_put(StT0, 20, (al_at(StT0, 20) bor 8));
            false -> StT0
        end,
        IsCatch = ((R =:= 9) andalso (not ((al_at(St, 17) band xav_bit(9)) =:= 0))),
        StF0 = case al_truthy(IsCatch) of
            true -> xav_a64_st_set_bit(St, 20, 2);
            false -> St
        end,
        Wr = case ((R =:= 0) andalso
            (I0 >= al_wrap((S + 2))) andalso
            (al_car(al_at(Imap, al_wrap((I0 - 1)))) =:= bl)) of
            true -> xav_a64_sa_bl_wr_reg(xav_i1(al_at(Imap, al_wrap((I0 - 1)))), Imap, S, al_wrap((I0 - 1)));
            false -> 31
        end,
        StF1 = case (Wr < 31) of
            true -> xav_a64_st_drop_sa(StF0, Wr);
            false -> StF0
        end,
        StF = case (maps:is_key(5030, al_at(St, 13)) andalso maps:is_key(al_wrap((5000 + R)), al_at(St, 13))) of
            true ->
                Pv = maps:get(al_wrap((5000 + R)), al_at(St, 13), nil),
                xav_a64_st_with_ubnd(StF1, ((Pv bsr 12) band 31), (Pv band 4095));
            false -> StF1
        end,
        {values, StT, StF};
        false -> case (Op0 =:= bcond) of
            true -> Cc = xav_i1(Ins0),
            case (I0 < al_wrap((S + 1))) of
                true -> {values, St, St};
                false ->
                    Ins1 = al_at(Imap, al_wrap((I0 - 1))),
                    Op1 = al_car(Ins1),
                    case ((Op1 =:= 'cmp-i') andalso (xav_i1(Ins1) < 31)) of
                        true -> R_1 = xav_i1(Ins1),
                        K = xav_i2(Ins1),
                        CloSrc = case ((K =:= 4) andalso (I0 >= al_wrap((S + 2)))) of
                            true ->
                                Ins2 = al_at(Imap, al_wrap((I0 - 2))),
                                case ((al_car(Ins2) =:= 'and-bm') andalso
                                    (xav_i1(Ins2) =:= R_1) andalso
                                    (xav_i2(Ins2) < 31) andalso
                                    (not (xav_i2(Ins2) =:= R_1)) andalso
                                    (xav_i3(Ins2) =:= 0) andalso
                                    (xav_i4(Ins2) =:= 2) andalso
                                    al_truthy(xav_a64_elig_reg_p(xav_i2(Ins2), al_at(St, 22)))) of
                                    true -> xav_i2(Ins2);
                                    false -> -1
                                end;
                            false -> -1
                        end,
                        case (((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) andalso (K >= 1)) of
                            true -> {values, St, xav_a64_st_with_ubnd_add(St, Imap, S, I0, R_1, K)};
                            false -> case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                true -> {values, St, xav_a64_st_with_ubnd_add(St, Imap, S, I0, R_1, al_wrap((K + 1)))};
                                false -> case (((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) andalso (K >= 1)) of
                                    true -> {values, xav_a64_st_with_ubnd_add(St, Imap, S, I0, R_1, K), St};
                                    false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                        true -> {values, xav_a64_st_with_ubnd_add(St, Imap, S, I0, R_1, al_wrap((K + 1))), St};
                                        false -> case ((Cc =:= "eq") orelse (Cc =:= "e")) of
                                            true -> StT1 = case ((K >= 0) andalso (K < 4096)) of
                                                true ->
                                                    xav_a64_st_drop_slot_from_ld(
                                                        xav_a64_st_drop_sa(xav_a64_st_with_ubnd(St, R_1, al_wrap((K + 1))), R_1),
                                                        Imap,
                                                        al_wrap((I0 - 2)),
                                                        R_1,
                                                        true
                                                    );
                                                false -> xav_a64_st_with_ubnd(St, R_1, al_wrap((K + 1)))
                                            end,
                                            {values, case (CloSrc >= 0) of
    true -> xav_a64_st_set_bit(StT1, 11, xav_bit(CloSrc));
    false -> StT1
end, St};
                                            false -> case (Cc =:= "ne") of
                                                true -> StF0_1 = case ((K >= 0) andalso (K < 4096)) of
                                                    true ->
                                                        xav_a64_st_drop_slot_from_ld(
                                                            xav_a64_st_drop_sa(xav_a64_st_with_ubnd(St, R_1, al_wrap((K + 1))), R_1),
                                                            Imap,
                                                            al_wrap((I0 - 2)),
                                                            R_1,
                                                            true
                                                        );
                                                    false -> xav_a64_st_with_ubnd(St, R_1, al_wrap((K + 1)))
                                                end,
                                                {values, St, case (CloSrc >= 0) of
    true -> xav_a64_st_set_bit(StF0_1, 11, xav_bit(CloSrc));
    false -> StF0_1
end};
                                                false -> {values, St, St}
                                            end
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case ((Op1 =:= 'cmp-r') andalso
                            (xav_i2(Ins1) =:= 26) andalso
                            (xav_i1(Ins1) < 31) andalso
                            maps:is_key(xav_i1(Ins1), al_at(St, 8))) of
                            true -> R_2 = xav_i1(Ins1),
                            case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                true -> {values, St, xav_a64_st_prove_hp(St, R_2)};
                                false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                    true -> {values, xav_a64_st_prove_hp(St, R_2), St};
                                    false -> {values, St, St}
                                end
                            end;
                            false -> case ((Op1 =:= 'cmp-r') andalso
                                (xav_i1(Ins1) < 31) andalso
                                (not ((al_at(St, 18) band xav_bit(xav_i1(Ins1))) =:= 0)) andalso
                                maps:is_key(xav_i2(Ins1), al_at(St, 14)) andalso
                                (maps:get(xav_i2(Ins1), al_at(St, 14), nil) =:= 63392)) of
                                true -> R_3 = xav_i1(Ins1),
                                case ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) of
                                    true -> {values, St, xav_a64_st_promote_crec(St, R_3)};
                                    false -> case ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) of
                                        true -> {values, xav_a64_st_promote_crec(St, R_3), St};
                                        false -> {values, St, St}
                                    end
                                end;
                                false -> case ((Op1 =:= 'cmp-r') andalso
                                    (xav_i1(Ins1) < 31) andalso
                                    (xav_i2(Ins1) < 31) andalso
                                    maps:is_key(xav_i2(Ins1), al_at(St, 13))) of
                                    true -> R_4 = xav_i1(Ins1),
                                    K_1 = maps:get(xav_i2(Ins1), al_at(St, 13), nil),
                                    case ((K_1 =< 0) orelse (K_1 > 1073741824)) of
                                        true -> {values, St, St};
                                        false -> case ((Cc =:= "hi") orelse (Cc =:= "a")) of
                                            true -> {values, St, xav_a64_st_with_ubnd(St, R_4, al_wrap((K_1 + 1)))};
                                            false -> case ((Cc =:= "ls") orelse (Cc =:= "be")) of
                                                true -> {values, xav_a64_st_with_ubnd(St, R_4, al_wrap((K_1 + 1))), St};
                                                false -> case ((Cc =:= "cs") orelse (Cc =:= "hs") orelse (Cc =:= "ae")) of
                                                    true -> {values, St, xav_a64_st_with_ubnd(St, R_4, K_1)};
                                                    false -> case ((Cc =:= "cc") orelse (Cc =:= "lo") orelse (Cc =:= "b")) of
                                                        true -> {values, xav_a64_st_with_ubnd(St, R_4, K_1), St};
                                                        false -> {values, St, St}
                                                    end
                                                end
                                            end
                                        end
                                    end;
                                    false -> {values, St, St}
                                end
                            end
                        end
                    end
            end;
            false -> {values, St, St}
        end
    end.

%% Match a jump-table dispatch ending at `(br dst)` (`adr-lbl base xjtbl_*` -> `ldr-rx dst base idx 1` -> `br dst`),
%% returning `(values t jtbl-lbl idx-reg)` or `(values nil nil -1)`.
% local
% -spec xav_a64_match_jtbl_br(list(), integer(), integer(), integer()) -> {boolean(), string(), integer()}.
xav_a64_match_jtbl_br(Imap, S, I0, Dst) ->
    case (I0 < al_wrap((S + 2))) of
        true -> {values, nil, "", -1};
        false ->
            Ld = al_at(Imap, al_wrap((I0 - 1))),
            Ad = al_at(Imap, al_wrap((I0 - 2))),
            case ((al_car(Ld) =:= 'ldr-rx') andalso
                (xav_i1(Ld) =:= Dst) andalso
                (xav_i4(Ld) =:= 1) andalso
                (xav_i3(Ld) < 31) andalso
                (not (xav_i2(Ld) =:= xav_i3(Ld))) andalso
                (al_car(Ad) =:= 'adr-lbl') andalso
                (xav_i1(Ad) =:= xav_i2(Ld)) andalso
                is_list(xav_i2(Ad)) andalso
                al_truthy(xav_str_starts_with_p(xav_i2(Ad), "xjtbl_"))) of
                true -> {values, true, xav_i2(Ad), xav_i3(Ld)};
                false -> {values, nil, "", -1}
            end
    end.

%% Resolve every slot target in a jump-table manifest to its local block index, rejecting any non-local/undefined slot.
% local
% -spec xav_a64_jtbl_targets(list(), xai_str_int_map(), list(), string(), string(), integer(), list()) -> {boolean(), list(), string()}.
xav_a64_jtbl_targets(Slots, L2b, St, Tlbl, FnName, Idx, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> {values, true, Acc, ""};
        false ->
            T0 = al_car(Slots),
            Tk = xav_lbl_key(T0),
            case (not maps:is_key(Tk, L2b)) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(Idx) ++ ": jump-table " ++ Tlbl ++ " target " ++ al_str(T0) ++ " is not a local label")};
                false ->
                    xav_a64_jtbl_targets(
                        al_cdr(Slots),
                        L2b,
                        St,
                        Tlbl,
                        FnName,
                        Idx,
                        al_cons(al_cons(maps:get(Tk, L2b, nil), St), Acc)
                    )
            end
    end.

%% True when `[k, k + 6)` inside `[s, lim)` is the exact compiler catch-enter sequence installing record R with handler
%% L: `(stp-off P 29 R 0) (mov-rr T 31) (str-x T R 16) (adr-lbl T L) (str-x T R 24) (str-x R 28 208)`, so the record
%% holds the current x29 and sp and the unwinder lands at a block verified with exactly that frame.
% local
% -spec xav_a64_catch_enter_at_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_catch_enter_at_p(Imap, S, Lim, K) ->
    case (K >= S) of
        true ->
            case (al_wrap((K + 5)) < Lim) of
                true ->
                    begin
                        I0 = al_at(Imap, K),
                        I1 = al_at(Imap, al_wrap((K + 1))),
                        I3 = al_at(Imap, al_wrap((K + 3))),
                        case (al_car(I0) =:= 'stp-off') of
                            true ->
                                case (xav_i2(I0) =:= 29) of
                                    true ->
                                        case (xav_i4(I0) =:= 0) of
                                            true ->
                                                case (xav_i3(I0) < 31) of
                                                    true ->
                                                        case (al_car(I1) =:= 'mov-rr') of
                                                            true ->
                                                                case (xav_i2(I1) =:= 31) of
                                                                    true ->
                                                                        case (xav_i1(I1) < 31) of
                                                                            true ->
                                                                                case (not (xav_i1(I1) =:= xav_i3(I0))) of
                                                                                    true ->
                                                                                        begin
                                                                                            R = xav_i3(I0),
                                                                                            Tt = xav_i1(I1),
                                                                                            case (al_at(Imap, al_wrap((K + 2))) =:= ['str-x', Tt, R, 16]) of
                                                                                                true ->
                                                                                                    case (al_car(I3) =:= 'adr-lbl') of
                                                                                                        true ->
                                                                                                            case (al_nth(1, I3) =:= Tt) of
                                                                                                                true ->
                                                                                                                    case al_truthy(xav_a64_local_lbl_p(al_nth(2, I3))) of
                                                                                                                        true ->
                                                                                                                            ((al_at(Imap, al_wrap((K + 4))) =:= ['str-x', Tt, R, 24]) andalso
                                                                                                                                (al_at(Imap, al_wrap((K + 5))) =:= ['str-x', R, 28, 208]));
                                                                                                                        false -> nil
                                                                                                                    end;
                                                                                                                false -> nil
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
                                                end;
                                            false -> nil
                                        end;
                                    false -> nil
                                end;
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when `[k, k + 5)` inside `[s, lim)` is the 5-instruction paired catch-enter sequence:
%% `(stp-off P 29 R 0) (mov-rr T1 31) (adr-lbl T2 L) (stp-off T1 T2 R 2) (str-x R 28 208)`.
% local
% -spec xav_a64_catch_enter_5_at_p(list(), integer(), integer(), integer()) -> boolean().
xav_a64_catch_enter_5_at_p(Imap, S, Lim, K) ->
    case (K >= S) of
        true ->
            case (al_wrap((K + 4)) < Lim) of
                true ->
                    begin
                        I0 = al_at(Imap, K),
                        I1 = al_at(Imap, al_wrap((K + 1))),
                        I2 = al_at(Imap, al_wrap((K + 2))),
                        case (al_car(I0) =:= 'stp-off') of
                            true ->
                                case (xav_i2(I0) =:= 29) of
                                    true ->
                                        case (xav_i4(I0) =:= 0) of
                                            true ->
                                                case (xav_i3(I0) < 31) of
                                                    true ->
                                                        case (al_car(I1) =:= 'mov-rr') of
                                                            true ->
                                                                case (xav_i2(I1) =:= 31) of
                                                                    true ->
                                                                        case (xav_i1(I1) < 31) of
                                                                            true ->
                                                                                case (not (xav_i1(I1) =:= xav_i3(I0))) of
                                                                                    true ->
                                                                                        case (al_car(I2) =:= 'adr-lbl') of
                                                                                            true ->
                                                                                                case (xav_i1(I2) < 31) of
                                                                                                    true ->
                                                                                                        case (not (xav_i1(I2) =:= xav_i3(I0))) of
                                                                                                            true ->
                                                                                                                case (not (xav_i1(I2) =:= xav_i1(I1))) of
                                                                                                                    true ->
                                                                                                                        case al_truthy(xav_a64_local_lbl_p(al_nth(2, I2))) of
                                                                                                                            true ->
                                                                                                                                begin
                                                                                                                                    R = xav_i3(I0),
                                                                                                                                    T1 = xav_i1(I1),
                                                                                                                                    T2 = xav_i1(I2),
                                                                                                                                    ((al_at(Imap, al_wrap((K + 3))) =:= ['stp-off', T1, T2, R, 2]) andalso
                                                                                                                                        (al_at(Imap, al_wrap((K + 4))) =:= ['str-x', R, 28, 208]))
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
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return the start of the 6- or 5-instruction catch-enter sequence that store instruction `i` belongs to, or -1.
% local
% -spec xav_a64_catch_enter_k(list(), integer(), integer(), integer()) -> integer().
xav_a64_catch_enter_k(Imap, S, Lim, I) ->
    Op = al_car(al_at(Imap, I)),
    case (not ((Op =:= 'str-x') orelse (Op =:= 'stp-off'))) of
        true -> -1;
        false -> case al_truthy(xav_a64_catch_enter_at_p(Imap, S, Lim, I)) of
            true -> I;
            false -> case al_truthy(xav_a64_catch_enter_at_p(Imap, S, Lim, al_wrap((I - 2)))) of
                true -> al_wrap((I - 2));
                false -> case al_truthy(xav_a64_catch_enter_at_p(Imap, S, Lim, al_wrap((I - 4)))) of
                    true -> al_wrap((I - 4));
                    false -> case al_truthy(xav_a64_catch_enter_at_p(Imap, S, Lim, al_wrap((I - 5)))) of
                        true -> al_wrap((I - 5));
                        false -> case al_truthy(xav_a64_catch_enter_5_at_p(Imap, S, Lim, I)) of
                            true -> I;
                            false -> case al_truthy(xav_a64_catch_enter_5_at_p(Imap, S, Lim, al_wrap((I - 3)))) of
                                true -> al_wrap((I - 3));
                                false -> case al_truthy(xav_a64_catch_enter_5_at_p(Imap, S, Lim, al_wrap((I - 4)))) of
                                    true -> al_wrap((I - 4));
                                    false -> -1
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% True when store `i` is the compiler's catch-record pop `(ldr-x R 28 208) (ldr-x R R 0) (str-x R 28 208)`: it
%% reinstalls the link word of the current catch top.
% local
% -spec xav_a64_catch_pop_at_p(list(), integer(), integer()) -> boolean().
xav_a64_catch_pop_at_p(Imap, S, I) ->
    Ins = al_at(Imap, I),
    case (I >= al_wrap((S + 2))) of
        true ->
            case (al_car(Ins) =:= 'str-x') of
                true ->
                    case (xav_i2(Ins) =:= 28) of
                        true ->
                            case (xav_i3(Ins) =:= 208) of
                                true ->
                                    begin
                                        R = xav_i1(Ins),
                                        ((R < 28) andalso
                                            (al_at(Imap, al_wrap((I - 1))) =:= ['ldr-x', R, R, 0]) andalso
                                            (al_at(Imap, al_wrap((I - 2))) =:= ['ldr-x', R, 28, 208]))
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Build the CFG edge from a potential throw point in state `st` (a call, or with `trap-p` a trap branch) to the
%% innermost own catch handler of stack `h`: the unwinder pops the record and lands with the record's sp and x29, every
%% callee-saved register dirty (skipped frames never restore them). It restores nothing else: x0 is the delivered value
%% (on a trap edge this function's own x0), every x1..x25 is an unknown-offset pointer (the lanes x1..x7 dead until a
%% verified multi-value receive revives them, x9/x10 the popped record and its prev link, x19..x25 and the caller-saved
%% scratch what the thrower or the unwinder left; xav-a64-hdl-unk-m, xav-a64-hdl-hdlv), and pre-throw pointers and
%% static addresses (FP/SIMD ones too) stay tainted (xav-a64-hdl-sa-m), like the stack words below the record's sp
%% (released by xav-a64-del-below). Fails on an unknown stack, a dead frame or an sp above the record's.
% local
% -spec xav_a64_unwind_edges(list(), any(), string(), integer(), boolean()) -> {boolean(), list(), string()}.
xav_a64_unwind_edges(St, H, FnName, Idx, TrapP) ->
    case (H =:= unk) of
        true -> {values, nil, nil, (FnName ++ "@" ++ al_str(Idx) ++ ": potential throw with an unknown catch handler stack")};
        false -> case (not al_truthy(xav_a64_hstk_live_p(H))) of
            true -> {values, true, nil, ""};
            false -> E = al_car(al_cdr(H)),
            Hsp = al_nth(1, E),
            Hfp = al_nth(2, E),
            case (not (al_truthy(al_at(St, 1)) andalso
                al_truthy(al_at(St, 2)) andalso
                (al_at(St, 3) =:= Hfp) andalso
                (al_at(St, 0) =< Hsp))) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(Idx) ++ ": potential throw outside the frame of its installed catch record")};
                false ->
                    {values, true, [
    al_cons(al_car(E), xav_a64_mk_st(
        Hsp,
        true,
        true,
        Hfp,
        32767,
        xav_a64_inval_cs_slots(maps:keys(al_at(St, 5)), al_at(St, 5), -1099511627776, Hsp, -1, -1),
        #{},
        0,
        #{},
        0,
        0,
        0,
        0,
        #{},
        al_put(#{}, 28, 0),
        #{},
        xav_a64_hdl_unk_m(St, TrapP),
        0,
        0,
        0,
        31744,
        0,
        xav_a64_hdl_elig_m(St, TrapP),
        case (al_len(al_at(St, 23)) =:= 0) of
            true -> al_at(St, 23);
            false -> xav_a64_del_below(al_at(St, 23), Hsp)
        end,
        al_at(St, 24),
        xav_a64_hdl_sa_m(St, TrapP),
        al_cons(h, al_cdr(al_cdr(H))),
        0,
        al_at(St, 28),
        0,
        0,
        xav_a64_hdl_hdlv(St),
        xav_us_drop_below(al_at(St, 32), Hsp),
        (al_at(St, 33) band case al_truthy(TrapP) of
            true -> 2415918849;
            false -> 2415918848
        end)
    ))
], ""}
            end
        end
    end.

%% Advance the catch-handler stack across instruction `i` (pre-state `st`, post-state `nst`): the catch-enter install
%% pushes `(handler-block sp fp)`, the compiler pop idiom pops, any other catch-top store makes an installed stack
%% unknown, and a call (a potential throw) yields an unwind edge to the innermost own handler (a trap edge for a direct
%% call of rt_unwind_return, which delivers this function's own x0).
% local
% -spec xav_a64_catch_step(list(), list(), list(), list(), integer(), integer(), integer(), integer(), xai_str_int_map(), string()) -> {boolean(), list(), string(), list()}.
xav_a64_catch_step(Ins, St, Nst, Imap, S, Lim, K, I, L2b, FnName) ->
    Op = al_car(Ins),
    H = al_at(St, 26),
    case ((Op =:= bl) orelse (Op =:= blr)) of
        true -> {values, Ok, Edges, Err} = xav_a64_unwind_edges(St, H, FnName, I, ((Op =:= bl) andalso (xav_i1(Ins) =:= "rt_unwind_return"))),
        {values, Ok, Nst, Err, Edges};
        false -> case (not al_truthy(xav_a64_top_store_p(Ins, St))) of
            true -> {values, true, Nst, "", nil};
            false -> case ((K >= 0) andalso
                (((I =:= al_wrap((K + 5))) andalso al_truthy(xav_a64_catch_enter_at_p(Imap, S, Lim, K))) orelse
                    ((I =:= al_wrap((K + 4))) andalso al_truthy(xav_a64_catch_enter_5_at_p(Imap, S, Lim, K))))) of
                true -> Lk = xav_lbl_key(al_nth(2, al_at(Imap, al_wrap((I - 2))))),
                R = xav_i1(Ins),
                case (not maps:is_key(Lk, L2b)) of
                    true -> {values, nil, Nst, (FnName ++ "@" ++ al_str(I) ++ ": catch handler label is not a local block"), nil};
                    false -> case (not al_truthy(al_at(St, 1))) of
                        true -> {values, nil, Nst, (FnName ++ "@" ++ al_str(I) ++ ": catch record installed outside an active x29 frame"), nil};
                        false -> case (((al_at(St, 19) band xav_bit(R)) =:= 0) andalso ((al_at(St, 20) band 8) =:= 0)) of
                            true -> {values, nil, Nst, (FnName ++ "@" ++ al_str(I) ++ ": TC initial catch frame installed while the catch top may be non-null"), nil};
                            false -> case (H =:= unk) of
                                true -> {values, true, xav_a64_top_store_clear(Nst), "", nil};
                                false -> {values, true, al_put(xav_a64_top_store_clear(Nst), 26, [h | al_cons([maps:get(Lk, L2b, nil), al_at(St, 0), al_at(St, 3)], case (is_list(H) andalso H =/= []) of
    true -> al_cdr(H);
    false -> nil
end)]), "", nil}
                            end
                        end
                    end
                end;
                false -> case al_truthy(xav_a64_catch_pop_at_p(Imap, S, I)) of
                    true -> N2 = xav_a64_top_store_clear(Nst),
                    {values, true, case al_truthy(xav_a64_hstk_live_p(H)) of
    true ->
        al_put(N2, 26, case (H =:= unk) of
    true -> H;
    false -> al_cons(h, al_cdr(al_cdr(H)))
end);
    false -> N2
end, "", nil};
                    false -> case (H =:= nil orelse H =:= []) of
                        true -> {values, true, xav_a64_top_store_clear(Nst), "", nil};
                        false -> {values, true, al_put(xav_a64_top_store_clear(Nst), 26, unk), "", nil}
                    end
                end
            end
        end
    end.

%% State after any store to the catch top: every record built so far (`crec-m`) or about to be (`ccand-m`) may now alias
%% a live record and keeps only its unknown-pointer taint, and `ftop-m` plus the proven-null top flag 8 are void, so a
%% new record must be rebuilt from a fresh catch-top load (it then lies strictly above every live record).
% local
% -spec xav_a64_top_store_clear(list()) -> list().
xav_a64_top_store_clear(Nst) ->
    N2 = xav_a64_st_clone(Nst),
    al_put(al_put(al_put(al_put(al_put(N2, 16, (al_at(Nst, 16) bor (al_at(Nst, 18) bor al_at(Nst, 19)))), 18, 0), 19, 0), 27, 0), 20, (al_at(Nst, 20) band (8 bxor 67108863))).

%% True when `ins` stores to the catch top word [x28 + 208] (directly or through an exact TC pointer).
% local
% -spec xav_a64_top_store_p(list(), list()) -> boolean().
xav_a64_top_store_p(Ins, St) ->
    Op = al_car(Ins),
    case ((Op =:= 'str-x') orelse
        (Op =:= 'stur-x') orelse
        (Op =:= 'stp-off') orelse
        (Op =:= 'stp-pre') orelse
        (Op =:= 'str-w') orelse
        (Op =:= 'stur-w') orelse
        (Op =:= 'str-h') orelse
        (Op =:= 'stur-h') orelse
        (Op =:= 'str-b') orelse
        (Op =:= 'stur-b') orelse
        (Op =:= 'str-d') orelse
        (Op =:= 'stur-d') orelse
        (Op =:= 'str-s') orelse
        (Op =:= 'stur-s') orelse
        (Op =:= 'str-q') orelse
        (Op =:= 'stur-q') orelse
        (Op =:= 'stp-d-off') orelse
        (Op =:= 'stp-q-off')) of
        true ->
            {values, IsSt, Base, Lo, Hi} = xav_a64_store_span(Ins),
            case al_truthy(IsSt) of
                true ->
                    begin
                        {values, IsTc, Toff} = xav_a64_tc_base_off(Base, al_at(St, 14)),
                        case al_truthy(IsTc) of
                            true ->
                                ((al_wrap((Toff + Lo)) < 216) andalso (al_wrap((Toff + Hi)) > 208));
                            false -> nil
                        end
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Return the unwind edges of a block terminator that is a potential throw (a direct or conditional branch to a
%% noreturn trap / unwind label), taken from the pre-terminator state `st`.
% local
% -spec xav_a64_term_throw_edges(list(), list(), string(), integer()) -> {boolean(), list(), string()}.
xav_a64_term_throw_edges(Ins0, St, FnName, Idx) ->
    Op0 = al_car(Ins0),
    Tgt = case Op0 of
        b -> xav_i1(Ins0);
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz -> xav_i2(Ins0);
        AlCase_2 when AlCase_2 =:= tbz; AlCase_2 =:= tbnz -> xav_i3(Ins0);
        _ -> nil
    end,
    case (is_list(Tgt) andalso al_truthy(xav_a64_trap_lbl_p(Tgt))) of
        true -> xav_a64_trap_unwind_edges(St, Tgt, FnName, Idx);
        false -> {values, true, nil, ""}
    end.

%% Step all non-terminator instructions in block `[s, lim)`, returning `(values ok st err extra-edges dead)` where the
%% extra edges lead from potential throw points to the function's own catch handlers and `dead` marks a block cut short
%% by a call to a noreturn trap / unwind label (xav-a64-trap-lbl-p), whose fallthrough never executes.
% local
% -spec xav_a64_step_blk_body(list(), integer(), integer(), integer(), list(), xai_str_set(), xai_str_set(), xai_str_int_map(), boolean(), string(), list(), integer(), list()) -> {boolean(), list(), string(), list(), boolean()}.
xav_a64_step_blk_body(Imap, S, I, Lim, St, FnEntries, LocalLbls, L2b, StrictP, FnName, Acc, T2InB, Ctx) ->
    case (I >= Lim) of
        true -> {values, true, St, "", Acc, nil};
        false ->
            Ins = al_at(Imap, I),
            Op = al_car(Ins),
            case (al_truthy(case Op of
                    AlCase_1 when AlCase_1 =:= lbl; AlCase_1 =:= nop; AlCase_1 =:= align32; AlCase_1 =:= 'cmp-i'; AlCase_1 =:= 'cmp-r'; AlCase_1 =:= 'cmp-r-lsl'; AlCase_1 =:= 'tst-bm'; AlCase_1 =:= 'tst-r'; AlCase_1 =:= 'ccmp-i'; AlCase_1 =:= 'cmp-sp'; AlCase_1 =:= 'fcmp-d'; AlCase_1 =:= 'fcmp-s'; AlCase_1 =:= 'cmn-i'; AlCase_1 =:= 'cmn-r' -> true;
                    _ -> nil
                end) andalso
                ((al_at(St, 20) band 65537) =:= 0) andalso
                (al_at(St, 31) =:= 0) andalso
                ((not al_truthy(al_at(Ctx, 8))) orelse (((al_at(St, 20) bsr 10) band 31) >= 30))) of
                true ->
                    xav_a64_step_blk_body(
                        Imap,
                        S,
                        al_wrap((I + 1)),
                        Lim,
                        St,
                        FnEntries,
                        LocalLbls,
                        L2b,
                        StrictP,
                        FnName,
                        Acc,
                        T2InB,
                        Ctx
                    );
                false ->
                    NextBrk = ((Op =:= bl) andalso
                        (al_wrap((I + 1)) < al_len(Imap)) andalso
                        (al_at(Imap, al_wrap((I + 1))) =:= [brk, 0])),
                    K = case ((Op =:= 'str-x') orelse (Op =:= 'stp-off')) of
                        true -> xav_a64_catch_enter_k(Imap, S, Lim, I);
                        false -> -1
                    end,
                    {values, Ok, Nst, Err} = xav_a64_step_inst(Ins, St, FnEntries, LocalLbls, StrictP, FnName, I, NextBrk, (K >= 0), T2InB, Ctx),
                    Fe = case (al_truthy(Ok) andalso ((Op =:= 'str-x') orelse (Op =:= 'stur-x'))) of
                        true -> xav_a64_fuel_tick_err(Imap, S, I, St, FnName);
                        false -> ""
                    end,
                    case ((not al_truthy(Ok)) orelse (not (Fe =:= ""))) of
                        true -> {values, nil, St, case (not al_truthy(Ok)) of
    true -> Err;
    false -> Fe
end, Acc, nil};
                        false -> case (not al_truthy(case Op of
                            AlCase_2 when AlCase_2 =:= bl; AlCase_2 =:= blr; AlCase_2 =:= 'str-x'; AlCase_2 =:= 'stur-x'; AlCase_2 =:= 'stp-off'; AlCase_2 =:= 'stp-pre'; AlCase_2 =:= 'str-w'; AlCase_2 =:= 'stur-w'; AlCase_2 =:= 'str-h'; AlCase_2 =:= 'stur-h'; AlCase_2 =:= 'str-b'; AlCase_2 =:= 'stur-b'; AlCase_2 =:= 'str-d'; AlCase_2 =:= 'stur-d'; AlCase_2 =:= 'str-s'; AlCase_2 =:= 'stur-s'; AlCase_2 =:= 'str-q'; AlCase_2 =:= 'stur-q'; AlCase_2 =:= 'stp-d-off'; AlCase_2 =:= 'stp-q-off' -> true;
                            _ -> nil
                        end)) of
                            true -> xav_a64_step_blk_body(
                                Imap,
                                S,
                                al_wrap((I + 1)),
                                Lim,
                                Nst,
                                FnEntries,
                                LocalLbls,
                                L2b,
                                StrictP,
                                FnName,
                                Acc,
                                T2InB,
                                Ctx
                            );
                            false -> {values, Okc, Nst2, Errc, Edges} = xav_a64_catch_step(Ins, St, Nst, Imap, S, Lim, K, I, L2b, FnName),
                            Acc1 = case (Edges =:= nil orelse Edges =:= []) of
                                true -> Acc;
                                false -> (Edges ++ Acc)
                            end,
                            case (not al_truthy(Okc)) of
                                true -> {values, nil, St, Errc, Acc, nil};
                                false -> case ((Op =:= bl) andalso al_truthy(xav_a64_trap_lbl_p(xav_i1(Ins)))) of
                                    true -> {values, true, Nst2, "", Acc1, true};
                                    false -> xav_a64_step_blk_body(
                                        Imap,
                                        S,
                                        al_wrap((I + 1)),
                                        Lim,
                                        Nst2,
                                        FnEntries,
                                        LocalLbls,
                                        L2b,
                                        StrictP,
                                        FnName,
                                        Acc1,
                                        T2InB,
                                        Ctx
                                    )
                                end
                            end
                        end
                    end
            end
    end.

%% Validate a block terminator and return its outgoing `(dst-blk . dst-st)` edge list.
% local
% -spec xav_a64_step_term(list(), integer(), integer(), integer(), integer(), list(), xai_str_int_map(), #{string() => list()}, xai_str_set(), boolean(), string(), list()) -> {boolean(), list(), string()}.
xav_a64_step_term(Imap, B, Nb, S, E, St, L2b, JtblM, FnEntries, StrictP, FnName, Ctx) ->
    I0 = al_wrap((E - 1)),
    Ins0 = al_at(Imap, I0),
    Op0 = al_car(Ins0),
    case Op0 of
        ret -> Ee = xav_a64_check_exit(St, FnName, I0, "ret", al_at(Ctx, 6)),
        case (Ee =:= "") of
            true -> {values, true, nil, ""};
            false -> {values, nil, nil, Ee}
        end;
        brk -> {values, true, nil, ""};
        b -> Tgt = xav_i1(Ins0),
        Tk = xav_lbl_key(Tgt),
        case maps:is_key(Tk, L2b) of
            true -> {values, true, [al_cons(maps:get(Tk, L2b, nil), St)], ""};
            false -> case al_truthy(xav_a64_local_lbl_p(Tgt)) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": branch to undefined local label: " ++ al_str(Tgt))};
                false -> Pe = xav_a64_target_policy_err(Tgt, FnEntries, StrictP, FnName, I0),
                Ee_1 = case al_truthy(xav_a64_trap_lbl_p(Tgt)) of
                    true -> "";
                    false -> xav_a64_check_exit(St, FnName, I0, ("tail branch to " ++ al_str(Tgt)), al_at(Ctx, 6))
                end,
                Se = xav_a64_sink_err(Tgt, St, FnEntries, Ctx, FnName, I0),
                Re = xav_a64_rmv_tail_err(Tgt, al_at(Ctx, 1), al_at(Ctx, 6), FnName, I0),
                case (not (Pe =:= "")) of
                    true -> {values, nil, nil, Pe};
                    false -> case ((not (Ee_1 =:= "")) andalso
                        (not al_truthy(xav_str_starts_with_p(Tgt, "rt_"))) andalso
                        (not al_truthy(xav_a64_env_fn_p(Tgt, FnEntries)))) of
                        true -> {values, nil, nil, Ee_1};
                        false -> case (not (Se =:= "")) of
                            true -> {values, nil, nil, Se};
                            false -> case al_truthy(xav_a64_trap_lbl_p(Tgt)) of
                                true -> {values, true, nil, ""};
                                false -> case (not (Ee_1 =:= "")) of
                                    true -> {values, nil, nil, Ee_1};
                                    false -> case (not (Re =:= "")) of
                                        true -> {values, nil, nil, Re};
                                        false -> {values, true, nil, ""}
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end;
        AlCase_1 when AlCase_1 =:= bcond; AlCase_1 =:= cbz; AlCase_1 =:= cbnz; AlCase_1 =:= tbz; AlCase_1 =:= tbnz -> case (al_wrap((B + 1)) >= Nb) of
            true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": conditional branch falls off end of function")};
            false ->
                Tgt_1 = case ((Op0 =:= tbz) orelse (Op0 =:= tbnz)) of
                    true -> xav_i3(Ins0);
                    false -> xav_i2(Ins0)
                end,
                Tk_1 = xav_lbl_key(Tgt_1),
                {values, StT, StF} = xav_a64_refine_branch_mv(Imap, S, E, St, al_at(Ctx, 9)),
                case maps:is_key(Tk_1, L2b) of
                    true -> Ck = case ((Op0 =:= bcond) andalso (I0 >= al_wrap((S + 1)))) of
                        true ->
                            Ins1 = al_at(Imap, al_wrap((I0 - 1))),
                            Cs = al_at(St, 13),
                            case ((al_car(Ins1) =:= 'cmp-r') andalso
                                maps:is_key(xav_i1(Ins1), Cs) andalso
                                maps:is_key(xav_i2(Ins1), Cs) andalso
                                al_truthy(xav_a64_k48_p(maps:get(xav_i1(Ins1), Cs, nil))) andalso
                                al_truthy(xav_a64_k48_p(maps:get(xav_i2(Ins1), Cs, nil)))) of
                                true ->
                                    Eqp = (maps:get(xav_i1(Ins1), Cs, nil) =:= maps:get(xav_i2(Ins1), Cs, nil)),
                                    Cc = xav_i1(Ins0),
                                    case (((Cc =:= "eq") andalso al_truthy(Eqp)) orelse ((Cc =:= "ne") andalso (not al_truthy(Eqp)))) of
                                        true -> 1;
                                        false -> case (((Cc =:= "eq") andalso (not al_truthy(Eqp))) orelse ((Cc =:= "ne") andalso al_truthy(Eqp))) of
                                            true -> 2;
                                            false -> 0
                                        end
                                    end;
                                false -> 0
                            end;
                        false -> 0
                    end,
                    case (Ck =:= 1) of
                        true -> {values, true, [al_cons(maps:get(Tk_1, L2b, nil), StT)], ""};
                        false -> case (Ck =:= 2) of
                            true -> {values, true, [al_cons(al_wrap((B + 1)), StF)], ""};
                            false -> {values, true, [al_cons(maps:get(Tk_1, L2b, nil), StT), al_cons(al_wrap((B + 1)), StF)], ""}
                        end
                    end;
                    false -> case al_truthy(xav_a64_local_lbl_p(Tgt_1)) of
                        true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": conditional branch to undefined local label: " ++ al_str(Tgt_1))};
                        false -> Pe_1 = xav_a64_target_policy_err(Tgt_1, FnEntries, StrictP, FnName, I0),
                        Ee_2 = case al_truthy(xav_a64_trap_lbl_p(Tgt_1)) of
                            true -> "";
                            false -> xav_a64_check_exit(StT, FnName, I0, ("conditional tail branch to " ++ al_str(Tgt_1)), al_at(Ctx, 6))
                        end,
                        Se_1 = xav_a64_sink_err(Tgt_1, StT, FnEntries, Ctx, FnName, I0),
                        Re_1 = xav_a64_rmv_tail_err(Tgt_1, al_at(Ctx, 1), al_at(Ctx, 6), FnName, I0),
                        case (not (Pe_1 =:= "")) of
                            true -> {values, nil, nil, Pe_1};
                            false -> case ((not (Ee_2 =:= "")) andalso
                                (not al_truthy(xav_str_starts_with_p(Tgt_1, "rt_"))) andalso
                                (not al_truthy(xav_a64_env_fn_p(Tgt_1, FnEntries)))) of
                                true -> {values, nil, nil, Ee_2};
                                false -> case (not (Se_1 =:= "")) of
                                    true -> {values, nil, nil, Se_1};
                                    false -> case al_truthy(xav_a64_trap_lbl_p(Tgt_1)) of
                                        true -> {values, true, [al_cons(al_wrap((B + 1)), StF)], ""};
                                        false -> case (not (Ee_2 =:= "")) of
                                            true -> {values, nil, nil, Ee_2};
                                            false -> case (not (Re_1 =:= "")) of
                                                true -> {values, nil, nil, Re_1};
                                                false -> {values, true, [al_cons(al_wrap((B + 1)), StF)], ""}
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
        end;
        br -> R = xav_i1(Ins0),
        {values, IsJt, Tlbl, Ireg} = xav_a64_match_jtbl_br(Imap, S, I0, R),
        case al_truthy(IsJt) of
            true -> Slots = al_map_get_or(JtblM, Tlbl, nil),
            case (not (is_list(Slots) andalso Slots =/= [])) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": missing jump-table metadata for " ++ al_str(Tlbl))};
                false ->
                    Span = xav_list_len(Slots),
                    Ubnds = al_at(St, 6),
                    Um = al_at(St, 7),
                    case ((Um band xav_bit(Ireg)) =:= 0) of
                        true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": jump-table " ++ al_str(Tlbl) ++ " index x" ++ al_str(Ireg) ++ " not proven in [0, " ++ al_str(Span) ++ ")")};
                        false -> case (maps:get(Ireg, Ubnds, nil) > Span) of
                            true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": jump-table " ++ al_str(Tlbl) ++ " index x" ++ al_str(Ireg) ++ " bound " ++ al_str(maps:get(Ireg, Ubnds, nil)) ++ " exceeds table span " ++ al_str(Span))};
                            false -> xav_a64_jtbl_targets(Slots, L2b, St, Tlbl, FnName, I0, nil)
                        end
                    end
            end;
            false -> case ((not ((al_at(St, 12) band xav_bit(R)) =:= 0)) andalso ((al_at(St, 11) band xav_bit(9)) =:= 0)) of
                true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": closure tail br x" ++ al_str(R) ++ " without a guarded closure environment in x9")};
                false -> case ((not ((al_at(St, 12) band xav_bit(R)) =:= 0)) andalso (not al_truthy(xav_a64_env_wr_p(St, R)))) of
                    true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": closure tail br x" ++ al_str(R) ++ " with the code word of a guarded" ++ " closure other than the closure environment x9 (mixed closure code word and environment)")};
                    false -> case (not ((al_at(St, 12) band xav_bit(R)) =:= 0)) of
                        true -> Ee_3 = xav_a64_check_exit(St, FnName, I0, "closure tail br", al_at(Ctx, 6)),
                        Re_2 = xav_a64_rmv_tail_err("closure", al_at(Ctx, 1), al_at(Ctx, 6), FnName, I0),
                        Bad0 = (255 band (xav_a64_all_ptr_mask(St) bor al_at(St, 33))),
                        Am = case ((not (Bad0 =:= 0)) orelse (not (al_at(al_at(Ctx, 9), 4) =:= 0))) of
                            true -> xav_env_a_clo_use(Imap, al_wrap((I0 - 1)), 32, R, true);
                            false -> 0
                        end,
                        Bad = (Bad0 band Am),
                        Ie = xav_a64_sa_ind_store_err(St, Ctx, Am, FnName, I0, "closure tail br"),
                        case (not (Ee_3 =:= "")) of
                            true -> {values, nil, nil, Ee_3};
                            false -> case (not (Re_2 =:= "")) of
                                true -> {values, nil, nil, Re_2};
                                false -> case (not (Bad =:= 0)) of
                                    true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": frame/stack/TC pointer passed in x" ++ al_str(xav_first_bit_loop(Bad, 0)) ++ " to closure tail br")};
                                    false -> case (not (Ie =:= "")) of
                                        true -> {values, nil, nil, Ie};
                                        false -> {values, true, nil, ""}
                                    end
                                end
                            end
                        end;
                        false -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": unvalidated indirect branch br x" ++ al_str(R))}
                    end
                end
            end
        end;
        _ -> case (al_wrap((B + 1)) >= Nb) of
            true -> {values, nil, nil, (FnName ++ "@" ++ al_str(I0) ++ ": control falls off end of function")};
            false -> {values, true, [al_cons(al_wrap((B + 1)), St)], ""}
        end
    end.

%% Push outgoing CFG edges into the worklist, merging states at already-visited blocks.
% local
% -spec xav_a64_push_edges(list(), #{integer() => list()}, list(), string()) -> {boolean(), #{integer() => list()}, list(), string()}.
xav_a64_push_edges(Edges, InMap, Wl, FnName) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> {values, true, InMap, Wl, ""};
        false ->
            Ed = al_car(Edges),
            Dst = al_car(Ed),
            Nst = al_cdr(Ed),
            case (not maps:is_key(Dst, InMap)) of
                true -> xav_a64_push_edges(al_cdr(Edges), al_put(InMap, Dst, Nst), al_cons(Dst, Wl), FnName);
                false ->
                    Old = maps:get(Dst, InMap, nil),
                    {values, Okm, Mst, Em} = xav_a64_st_merge(Old, Nst, FnName, Dst),
                    case (not al_truthy(Okm)) of
                        true -> {values, nil, InMap, nil, Em};
                        false -> case al_truthy(xav_a64_st_eq_p(Old, Mst)) of
                            true -> xav_a64_push_edges(al_cdr(Edges), InMap, Wl, FnName);
                            false -> xav_a64_push_edges(al_cdr(Edges), al_put(InMap, Dst, Mst), al_cons(Dst, Wl), FnName)
                        end
                    end
            end
    end.

%% The state of the first edge of `edges` that enters block 0 (the function entry) without the unmodified entry closure
%% in x9 (EN, xav-a64-env-en-p), or nil.
% local
% -spec xav_a64_entry_edges_bad(list()) -> any().
xav_a64_entry_edges_bad(Edges) ->
    case (Edges =:= nil orelse Edges =:= []) of
        true -> nil;
        false -> case ((al_car(al_car(Edges)) =:= 0) andalso (not al_truthy(xav_a64_env_en_p(al_cdr(al_car(Edges)))))) of
            true -> al_cdr(al_car(Edges));
            false -> xav_a64_entry_edges_bad(al_cdr(Edges))
        end
    end.

%% xav-a64-push-edges after the entry check of a function that reads x9 on entry (xav-a64-env-fn-p): a branch back to
%% its entry block re-enters its body with that environment, so it must still carry its unmodified entry closure in
%% x9 (instruction `i` names the branch in the diagnostic).
% local
% -spec xav_a64_push_edges_env(list(), #{integer() => list()}, list(), string(), xai_str_set(), integer()) -> {boolean(), #{integer() => list()}, list(), string()}.
xav_a64_push_edges_env(Edges, InMap, Wl, FnName, FnEntries, I) ->
    Bad = xav_a64_entry_edges_bad(Edges),
    case ((not (Bad =:= nil orelse Bad =:= [])) andalso al_truthy(xav_a64_env_fn_p(FnName, FnEntries))) of
        true ->
            {values, nil, InMap, nil, (FnName ++ "@" ++ al_str(I) ++ ": branch back to the entry of a function that reads x9 as its closure" ++ " environment with an x9 " ++ case al_truthy(xav_a64_env_x9_ok_p(Bad)) of
    true -> "other than its unmodified entry closure";
    false -> "that is not a guarded closure (or is a static closure record)"
end)};
        false -> xav_a64_push_edges(Edges, InMap, Wl, FnName)
    end.

%% Run worklist fixpoint dataflow verification over all reachable AArch64 basic blocks.
% local
% -spec xav_a64_wl_loop(list(), #{integer() => list()}, list(), list(), xai_str_int_map(), xai_str_set(), #{string() => list()}, xai_str_set(), boolean(), string(), integer(), integer(), integer(), list()) -> {boolean(), string()}.
xav_a64_wl_loop(Wl, InMap, Bmap, Imap, L2b, Llbls, JtblM, FnEntries, StrictP, FnName, Steps, MaxSteps, T2InB, Ctx) ->
    case (Wl =:= nil orelse Wl =:= []) of
        true -> {values, true, "OK"};
        false -> case (Steps > MaxSteps) of
            true -> {values, nil, (FnName ++ ": AArch64 CFG dataflow exceeded step budget")};
            false -> B = al_car(Wl),
            Nb = al_len(Bmap),
            Rng = al_at(Bmap, B),
            S = al_car(Rng),
            E = al_cdr(Rng),
            St0 = maps:get(B, InMap, nil),
            TailN = xav_a64_catch_unwind_len(Imap, S, E),
            IsCatchTail = (TailN > 0),
            LastOp = al_car(al_at(Imap, al_wrap((E - 1)))),
            BodyEnd = case al_truthy(IsCatchTail) of
                true -> al_wrap((E - TailN));
                false -> case al_truthy(xav_a64_term_op_p(LastOp)) of
                    true -> al_wrap((E - 1));
                    false -> E
                end
            end,
            {values, Okb, St1, Eb, Xedges, Dead} = xav_a64_step_blk_body(
                Imap,
                S,
                S,
                BodyEnd,
                St0,
                FnEntries,
                Llbls,
                L2b,
                StrictP,
                FnName,
                nil,
                T2InB,
                Ctx
            ),
            case (not al_truthy(Okb)) of
                true -> {values, nil, Eb};
                false -> case al_truthy(Dead) of
                    true -> {values, Okp, Nim, Nwl, Ep} = xav_a64_push_edges_env(Xedges, InMap, al_cdr(Wl), FnName, FnEntries, al_wrap((E - 1))),
                    case (not al_truthy(Okp)) of
                        true -> {values, nil, Ep};
                        false ->
                            xav_a64_wl_loop(
                                Nwl,
                                Nim,
                                Bmap,
                                Imap,
                                L2b,
                                Llbls,
                                JtblM,
                                FnEntries,
                                StrictP,
                                FnName,
                                al_wrap((Steps + 1)),
                                MaxSteps,
                                T2InB,
                                Ctx
                            )
                    end;
                    false -> case al_truthy(IsCatchTail) of
                        true -> Ce = xav_a64_catch_tail_err(St1, Imap, S, BodyEnd),
                        case (not (Ce =:= "")) of
                            true -> {values, nil, (FnName ++ "@" ++ al_str(al_wrap((E - TailN))) ++ ": " ++ Ce)};
                            false ->
                                {values, Okp_1, Nim_1, Nwl_1, Ep_1} = xav_a64_push_edges_env(Xedges, InMap, al_cdr(Wl), FnName, FnEntries, al_wrap((E - 1))),
                                case (not al_truthy(Okp_1)) of
                                    true -> {values, nil, Ep_1};
                                    false ->
                                        xav_a64_wl_loop(
                                            Nwl_1,
                                            Nim_1,
                                            Bmap,
                                            Imap,
                                            L2b,
                                            Llbls,
                                            JtblM,
                                            FnEntries,
                                            StrictP,
                                            FnName,
                                            al_wrap((Steps + 1)),
                                            MaxSteps,
                                            T2InB,
                                            Ctx
                                        )
                                end
                        end;
                        false -> {values, Okt, Edges, Et} = xav_a64_step_term(Imap, B, Nb, S, E, St1, L2b, JtblM, FnEntries, StrictP, FnName, Ctx),
                        {values, Okw, Wedges, Ew} = case al_truthy(Okt) of
                            true -> xav_a64_term_throw_edges(al_at(Imap, al_wrap((E - 1))), St1, FnName, al_wrap((E - 1)));
                            false -> {values, true, nil, ""}
                        end,
                        case (not al_truthy(Okt)) of
                            true -> {values, nil, Et};
                            false -> case (not al_truthy(Okw)) of
                                true -> {values, nil, Ew};
                                false -> {values, Okp_2, Nim_2, Nwl_2, Ep_2} = xav_a64_push_edges_env(
                                    (Wedges ++ (Xedges ++ Edges)),
                                    InMap,
                                    al_cdr(Wl),
                                    FnName,
                                    FnEntries,
                                    al_wrap((E - 1))
                                ),
                                case (not al_truthy(Okp_2)) of
                                    true -> {values, nil, Ep_2};
                                    false ->
                                        xav_a64_wl_loop(
                                            Nwl_2,
                                            Nim_2,
                                            Bmap,
                                            Imap,
                                            L2b,
                                            Llbls,
                                            JtblM,
                                            FnEntries,
                                            StrictP,
                                            FnName,
                                            al_wrap((Steps + 1)),
                                            MaxSteps,
                                            T2InB,
                                            Ctx
                                        )
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Build a map `xjtbl-lbl -> ordered slot target list` from a function's 6th-element jump-table manifest.
% local
% -spec xav_a64_build_jtbl_map(any(), #{string() => list()}) -> #{string() => list()}.
xav_a64_build_jtbl_map(Jtbls, Acc) ->
    case (not (is_list(Jtbls) andalso Jtbls =/= [])) of
        true -> Acc;
        false ->
            Jt = al_car(Jtbls),
            case ((is_list(Jt) andalso Jt =/= []) andalso is_list(al_car(Jt))) of
                true -> xav_a64_build_jtbl_map(al_cdr(Jtbls), al_put(Acc, al_car(Jt), al_cdr(Jt)));
                false -> xav_a64_build_jtbl_map(al_cdr(Jtbls), Acc)
            end
    end.

%% Collect all declared function entry labels from an AArch64 MIR function list.
% local
% -spec xav_a64_collect_entries(any(), xai_str_set()) -> xai_str_set().
xav_a64_collect_entries(Fents, M) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> M;
        false ->
            Fe = al_car(Fents),
            case ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_car(Fe))) of
                true -> xav_a64_collect_entries(al_cdr(Fents), al_put(M, al_car(Fe), true));
                false -> xav_a64_collect_entries(al_cdr(Fents), M)
            end
    end.

%% Check for malformed, forbidden-namespace (xav-a64-fn-lbl-ok-p), or duplicate function entry labels in an AArch64 MIR dump.
% local
% -spec xav_a64_dup_entry_err(any(), xai_str_set(), boolean()) -> string() | nil.
xav_a64_dup_entry_err(Fents, Seen, SModeP) ->
    case (not (is_list(Fents) andalso Fents =/= [])) of
        true -> nil;
        false ->
            Fe = al_car(Fents),
            case (not ((is_list(Fe) andalso Fe =/= []) andalso is_list(al_car(Fe)))) of
                true -> "malformed AArch64 MIR function entry";
                false -> case (not al_truthy(xav_a64_fn_lbl_ok_p(al_car(Fe), SModeP))) of
                    true -> ("forbidden AArch64 MIR function label outside the user code namespaces: " ++ al_car(Fe));
                    false -> case maps:is_key(al_car(Fe), Seen) of
                        true -> ("duplicate AArch64 MIR function label: " ++ al_car(Fe));
                        false -> xav_a64_dup_entry_err(al_cdr(Fents), al_put(Seen, al_car(Fe), true), SModeP)
                    end
                end
            end
    end.

%% xav-a64-verify-fn with the function's liveness CFG `cfg` (xav-a64-x9-cfg, nil when absent): a CFG that exists already
%% passed the operand pre-check over the same instruction vector, so its vector, blocks and label maps are reused.
%% A verified body is then handed to the W13 cold-safepoint and Tier-2 shards with the dump's AIR-L module `lmod`.
% local
% -spec xav_a64_verify_fn_cfg(list(), xai_str_set(), boolean(), any(), any(), list()) -> {boolean(), string(), integer()}.
xav_a64_verify_fn_cfg(Fent, FnEntries, StrictP, Cfg, Lmod, Ctx) ->
    Flen = xav_list_len(Fent),
    case (not (((Flen =:= 5) orelse
            (Flen =:= 6) orelse
            ((Flen =:= 7) andalso al_truthy(xav_mir_ev_elem_p(al_nth(6, Fent))))) andalso
        is_list(al_nth(0, Fent)) andalso
        al_truthy(fixnump(al_nth(1, Fent))) andalso
        al_truthy(fixnump(al_nth(2, Fent))) andalso
        al_pairp(al_nth(4, Fent)))) of
        true -> {values, nil, "malformed AArch64 MIR function entry shape", 0};
        false ->
            FnName = al_nth(0, Fent),
            Insts = al_nth(4, Fent),
            Jtbls = case (Flen >= 6) of
                true -> al_nth(5, Fent);
                false -> nil
            end,
            N = xav_list_len(Insts),
            case (N =< 0) of
                true -> {values, nil, (FnName ++ ": empty or dotted AArch64 instruction list"), 0};
                false ->
                    Imap = case (is_list(Cfg) andalso Cfg =/= []) of
                        true -> al_nth(0, Cfg);
                        false -> al_apply(vec, Insts)
                    end,
                    I0 = al_at(Imap, 0),
                    HasAlign = ((is_list(I0) andalso I0 =/= []) andalso (al_car(I0) =:= align32) andalso (N > 1)),
                    EntryIns = case al_truthy(HasAlign) of
                        true -> al_at(Imap, 1);
                        false -> I0
                    end,
                    case (not ((is_list(EntryIns) andalso EntryIns =/= []) andalso
                        (al_car(EntryIns) =:= lbl) andalso
                        (al_nth(1, EntryIns) =:= FnName))) of
                        true -> {values, nil, (FnName ++ ": AArch64 function must start with (lbl \"" ++ FnName ++ "\")"), 0};
                        false ->
                            AllowPriv = ((al_len(Ctx) > 11) andalso (not al_null(al_at(Ctx, 11)))),
                            Pe = case ((is_list(Cfg) andalso Cfg =/= []) andalso (not al_truthy(AllowPriv))) of
                                true -> "";
                                false -> xav_a64_precheck_loop_opts(Imap, 0, N, nil, FnName, StrictP, AllowPriv)
                            end,
                            case (not (Pe =:= "")) of
                                true -> {values, nil, Pe, 0};
                                false ->
                                    Ix = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> nil;
                                        false -> xav_a64_index_loop(Insts, 0, 0, 0, nil, nil, #{}, #{})
                                    end,
                                    Bmap = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> al_nth(1, Cfg);
                                        false -> al_apply(vec, al_nth(0, Ix))
                                    end,
                                    L2b = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> al_nth(3, Cfg);
                                        false -> al_nth(1, Ix)
                                    end,
                                    Llbls = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> al_nth(7, Cfg);
                                        false -> al_nth(2, Ix)
                                    end,
                                    Nb = al_len(Bmap),
                                    JtblM = xav_a64_build_jtbl_map(Jtbls, #{}),
                                    EnvP = xav_a64_env_fn_p(FnName, FnEntries),
                                    T2Pm = al_at(Ctx, 5),
                                    Ecd = (case al_truthy(EnvP) of
    true -> 523520;
    false -> 524032
end bor case ((not (T2Pm =:= nil orelse T2Pm =:= [])) andalso maps:is_key(FnName, T2Pm)) of
    true -> (255 band (maps:get(FnName, T2Pm, nil) bxor 255));
    false -> 0
end),
                                    Est0 = case al_truthy(EnvP) of
                                        true -> xav_a64_st_set_bit(xav_a64_st_set_bit(xav_a64_entry_st(), 11, xav_bit(9)), 30, 288230376151711744);
                                        false -> xav_a64_entry_st()
                                    end,
                                    InMap = al_put(#{}, 0, xav_a64_st_set_bit(Est0, 33, Ecd)),
                                    MvEn = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> maps:is_key(FnName, al_at(al_at(Ctx, 4), 2));
                                        false -> xav_a64_fn_reads_mv_p(Imap, 0, N)
                                    end,
                                    MvWr = case (is_list(Cfg) andalso Cfg =/= []) of
                                        true -> maps:is_key(FnName, al_at(al_at(Ctx, 4), 0));
                                        false -> true
                                    end,
                                    {values, Ok, Msg} = xav_a64_wl_loop(
                                        [0],
                                        InMap,
                                        Bmap,
                                        Imap,
                                        L2b,
                                        Llbls,
                                        JtblM,
                                        FnEntries,
                                        StrictP,
                                        FnName,
                                        0,
                                        al_wrap((256 + al_wrap((Nb * 32)))),
                                        xav_t2_fn_in_bytes(Fent, Lmod),
                                        al_vec([
                                            al_at(Ctx, 0),
                                            al_at(Ctx, 1),
                                            al_at(Ctx, 2),
                                            Imap,
                                            al_at(Ctx, 4),
                                            T2Pm,
                                            al_map_get_or(al_at(Ctx, 1), FnName, 1),
                                            MvEn,
                                            MvWr,
                                            al_at(Ctx, 9),
                                            maps:is_key(FnName, al_at(Ctx, 10)),
                                            AllowPriv
                                        ])
                                    ),
                                    {values, Ok1, Msg1} = case al_truthy(Ok) of
                                        true -> xav_a64_csp_check(Fent, Imap, Cfg, Lmod);
                                        false -> {values, Ok, Msg}
                                    end,
                                    {values, Ok1, Msg1, N}
                            end
                    end
            end
    end.

%% Verify all AArch64 MIR functions in a dump sequentially, totaling verified instruction count; a root entrypoint
%% that reads x9 on entry (`roots` value t, xav-a64-env-roots) or a function materializing a refused static closure
%% record (`roots` value its diagnostic) is rejected once its body verifies. `cfgm` maps each function to its liveness
%% CFG (xav-a64-env-cfgs) and `ctx` holds `(vec arg-masks raw-mv-map)`.
% local
% -spec xav_a64_verify_fns_loop(any(), xai_str_set(), boolean(), map(), map(), list(), integer(), integer(), any()) -> {boolean(), string(), integer(), integer()}.
xav_a64_verify_fns_loop(Fents, FnEntries, StrictP, Roots, Cfgm, Ctx, Nf, Ni, Lmod) ->
    case (Fents =:= nil orelse Fents =:= []) of
        true -> {values, true, "OK", Nf, Ni};
        false ->
            {values, Ok, Msg, Cnt} = xav_a64_verify_fn_cfg(
                al_car(Fents),
                FnEntries,
                StrictP,
                case (al_pairp(al_car(Fents)) andalso is_list(al_nth(0, al_car(Fents)))) of
                    true -> al_map_get_or(Cfgm, al_nth(0, al_car(Fents)), nil);
                    false -> nil
                end,
                Lmod,
                Ctx
            ),
            case (not al_truthy(Ok)) of
                true -> {values, nil, Msg, Nf, Ni};
                false -> case ((al_len(Roots) > 0) andalso is_list(al_map_get_or(Roots, al_nth(0, al_car(Fents)), nil))) of
                    true -> {values, nil, (al_nth(0, al_car(Fents)) ++ maps:get(al_nth(0, al_car(Fents)), Roots, nil)), Nf, Ni};
                    false -> case ((al_len(Roots) > 0) andalso maps:is_key(al_nth(0, al_car(Fents)), Roots)) of
                        true -> Fn = al_nth(0, al_car(Fents)),
                        Rv = maps:get(Fn, Roots, nil),
                        {values, nil, case al_truthy(xav_env_ext_entry_p(Fn)) of
    true -> (Fn ++ ": externally callable entry reads x9 as its closure environment on entry;" ++ " another unit can enter it without a verified environment");
    false -> case (Rv =:= 'wp-top') of
        true -> (Fn ++ ": top-level function reads x9 as its closure environment on entry;" ++ " the host enters it through its static closure record");
        false -> (Fn ++ ": root entrypoint reads x9 as its closure environment on entry, but no" ++ " verified caller in this dump passes it one (no function that does not read x9 itself reaches it" ++ " through direct transfers or entry addresses)")
    end
end, Nf, Ni};
                        false -> xav_a64_verify_fns_loop(
                            al_cdr(Fents),
                            FnEntries,
                            StrictP,
                            Roots,
                            Cfgm,
                            Ctx,
                            al_wrap((Nf + 1)),
                            al_wrap((Ni + Cnt)),
                            Lmod
                        )
                    end
                end
            end
    end.

%% Verify a `(xa-air-a64-mir-dump[-v2] <mode> <air-h> <air-l> <mir-fns>)` form (`-v2` entries carry their evidence).
% -spec xav_a64_verify_form_rt(any(), list()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_a64_verify_form_rt(Form, RtTbls) ->
    case (not (al_pairp(xav_mir_dump_root_of(Form, "a64")) andalso
        al_truthy(xav_mir_dump_len_ok_p(xav_mir_dump_root_of(Form, "a64"), Form)) andalso
        is_list(al_nth(1, Form)))) of
        true -> {values, nil, "malformed xa-air-a64-mir-dump root form", 0, 0, 0};
        false -> case (al_null(al_nth(2, Form)) andalso al_null(al_nth(3, Form)) andalso al_null(al_nth(4, Form))) of
            true -> {values, nil, "empty xa-air-a64-mir-dump (no AIR or AArch64 MIR input)", 0, 0, 0};
            false -> case ((al_nth(1, xav_mir_dump_root_of(Form, "a64")) =:= 1) andalso
                (not al_truthy(xav_a64_csp_legacy_p(RtTbls)))) of
                true -> {values, nil, "-v1 xa-air-a64-mir-dump root requires --legacy-dump (use the versioned -v2 dump)", 0, 0, 0};
                false -> case (not al_null(xav_mir_dump_form_ev_err(Form, "a64"))) of
                    true -> {values, nil, ("[" ++ al_nth(1, Form) ++ " A64-MIR] " ++ al_str(xav_mir_dump_form_ev_err(Form, "a64"))), 0, 0, 0};
                    false -> Mode = al_nth(1, Form),
                    Hmod = al_nth(2, Form),
                    Lmod = al_nth(3, Form),
                    MirFns = al_nth(4, Form),
                    StrictP = xav_rt_strict_unpriv_p(RtTbls),
                    AllowPriv = xav_rt_allow_priv_isa_p(RtTbls),
                    {values, OkH, MsgH, NfH} = case (Hmod =:= nil orelse Hmod =:= []) of
                        true -> {values, true, "OK", 0};
                        false -> xav_air_verify_mod_opts(Hmod, (MirFns =:= nil orelse MirFns =:= []))
                    end,
                    case (OkH =:= nil orelse OkH =:= []) of
                        true -> {values, nil, ("[" ++ Mode ++ " AIR-H] " ++ MsgH), 0, 0, 0};
                        false ->
                            {values, OkL, MsgL, NfL} = case (Lmod =:= nil orelse Lmod =:= []) of
                                true -> {values, true, "OK", 0};
                                false -> xav_air_verify_mod_opts(Lmod, (MirFns =:= nil orelse MirFns =:= []))
                            end,
                            case (OkL =:= nil orelse OkL =:= []) of
                                true -> {values, nil, ("[" ++ Mode ++ " AIR-L] " ++ MsgL), NfH, 0, 0};
                                false -> case ((not (MirFns =:= nil orelse MirFns =:= [])) andalso (xav_list_len(MirFns) < 0)) of
                                    true -> {values, nil, ("[" ++ Mode ++ " A64-MIR] malformed mir-fns list"), al_wrap((NfH + NfL)), 0, 0};
                                    false -> case (MirFns =:= nil orelse MirFns =:= []) of
                                        true -> {values, true, "OK", al_wrap((NfH + NfL)), 0, 0};
                                        false -> Dup = case xav_a64_dup_entry_err(MirFns, #{}, (Mode =:= "a64-alien-s")) of
                                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                            _ ->
                                                case ((not al_truthy(StrictP)) andalso
                                                    ((not (Hmod =:= nil orelse Hmod =:= [])) orelse (not (Lmod =:= nil orelse Lmod =:= [])))) of
                                                    true -> xav_a64_check_unpriv_d4a_fns(MirFns);
                                                    false -> nil
                                                end
                                        end,
                                        case (not (Dup =:= nil orelse Dup =:= [])) of
                                            true -> {values, nil, ("[" ++ Mode ++ " A64-MIR] " ++ Dup), al_wrap((NfH + NfL)), 0, 0};
                                            false ->
                                                {values, Cfgs, Env1, Added} = xav_a64_env_cfgs(
                                                    MirFns,
                                                    xav_a64_collect_entries(MirFns, #{}),
                                                    case al_truthy(StrictP) of true -> (not al_truthy(AllowPriv)); false -> nil end
                                                ),
                                                Entries = case (al_len(Added) =:= 0) of
                                                    true -> Env1;
                                                    false -> xav_a64_env_fix_rounds(Cfgs, Env1, Added, 63)
                                                end,
                                                {values, Roots, Am} = xav_a64_alloc_roots_am(
                                                    Cfgs,
                                                    Entries,
                                                    xav_a64_env_extents(Cfgs, Entries, #{}),
                                                    StrictP,
                                                    xav_a64_env_roots(Cfgs, Entries, StrictP)
                                                ),
                                                Cfgm = xav_list_fold(
                                                    fun(Acc, C) -> case al_pairp(al_cdr(C)) of
                                                            true -> al_put(Acc, al_car(C), al_cdr(C));
                                                            false -> Acc
                                                        end end,
                                                    #{},
                                                    Cfgs
                                                ),
                                                Am1 = case ((Am =:= nil orelse Am =:= []) andalso
                                                    al_truthy(xav_list_fold(
                                                        fun(Acc_1, C_1) -> case Acc_1 of
                                                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                                                _ ->
                                                                    case al_pairp(al_cdr(C_1)) of
                                                                        true ->
                                                                            xav_a64_any_in_set_p(al_nth(6, al_cdr(C_1)), Cfgm);
                                                                        false -> nil
                                                                    end
                                                            end end,
                                                        nil,
                                                        Cfgs
                                                    ))) of
                                                    true -> xav_a64_arg_masks(Cfgs);
                                                    false -> Am
                                                end,
                                                MvSets = xav_a64_build_mv_sets(Cfgs, Cfgm),
                                                V2P = (al_nth(1, xav_mir_dump_root_of(Form, "a64")) =:= 2),
                                                {values, RmvM, T2Pm} = xav_t2_a64_air_maps(MirFns, Lmod),
                                                SaInfo = xav_a64_build_sa_ret(Cfgs, Cfgm, MvSets, RmvM, MirFns, Lmod),
                                                Ctx = al_vec([
                                                    Am1,
                                                    RmvM,
                                                    Cfgm,
                                                    nil,
                                                    MvSets,
                                                    T2Pm,
                                                    1,
                                                    nil,
                                                    nil,
                                                    SaInfo,
                                                    xav_t2_raw_mv_set(MirFns, Lmod),
                                                    AllowPriv
                                                ]),
                                                {values, OkM, MsgM, Mf, Mi} = xav_a64_verify_fns_loop(
                                                    MirFns,
                                                    Entries,
                                                    StrictP,
                                                    Roots,
                                                    Cfgm,
                                                    Ctx,
                                                    0,
                                                    0,
                                                    xav_a64_csp_prep_form(Form, Lmod, MirFns, RtTbls)
                                                ),
                                                case (not al_truthy(OkM)) of
                                                    true -> {values, nil, xav_a64_mir_fail_msg(MirFns, Lmod, V2P, Mode, MsgM), al_wrap((NfH + NfL)), Mf, Mi};
                                                    false ->
                                                        {values, OkT2, MsgT2} = xav_a64_tier2_verify_mod(MirFns, Lmod, V2P),
                                                        case (not al_truthy(OkT2)) of
                                                            true -> {values, nil, ("[" ++ Mode ++ " A64-MIR-T2] " ++ MsgT2), al_wrap((NfH + NfL)), Mf, Mi};
                                                            false ->
                                                                {values, OkGc, MsgGc} = xav_a64_gc_r14_verify_mod(MirFns, Lmod, Cfgm, xav_rt_strict_noalloc_set()),
                                                                case (not al_truthy(OkGc)) of
                                                                    true -> {values, nil, ("[" ++ Mode ++ " A64-MIR-GC] " ++ MsgGc), al_wrap((NfH + NfL)), Mf, Mi};
                                                                    false -> {values, true, "OK", al_wrap((NfH + NfL)), Mf, Mi}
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

%% Verify a parsed dump file containing either an AArch64 MIR dump or a standard AIR/x86-64 MIR dump.
% !caps: (!fs-ro !try)
% -spec xav_a64_verify_air_file_rt(string(), list()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_a64_verify_air_file_rt(AirPath, RtTbls) ->
    case (not al_truthy(xav_file_exists_p(AirPath))) of
        true -> {values, nil, ("AIR file not found: " ++ AirPath), 0, 0, 0};
        false ->
            Rf = al_try(fun() -> read_file(AirPath) end),
            case (not ((is_tuple(Rf) andalso element(1, Rf) =:= al_vec) andalso (al_at(Rf, 0) =:= ok))) of
                true -> {values, nil, ("AIR read error in " ++ AirPath ++ ": " ++ al_str(al_at(Rf, 1))), 0, 0, 0};
                false ->
                    Pr = al_try_parse_lisp(al_at(Rf, 1)),
                    case (not ((is_tuple(Pr) andalso element(1, Pr) =:= al_vec) andalso (al_at(Pr, 0) =:= ok))) of
                        true -> {values, nil, ("AIR parse error in " ++ AirPath ++ ": " ++ al_str(al_at(Pr, 1))), 0, 0, 0};
                        false ->
                            Forms = al_at(Pr, 1),
                            case (Forms =:= nil orelse Forms =:= []) of
                                true -> {values, nil, ("empty AIR file: " ++ AirPath), 0, 0, 0};
                                false -> case (not al_null(al_cdr(Forms))) of
                                    true -> {values, nil, ("unexpected top-level forms after the AIR dump in " ++ AirPath), 0, 0, 0};
                                    false -> case al_pairp(xav_mir_dump_root_of(al_car(Forms), "a64")) of
                                        true -> xav_a64_verify_form_rt(al_car(Forms), RtTbls);
                                        false -> xav_verify_air_forms_rt(Forms, RtTbls, AirPath)
                                    end
                                end
                            end
                    end
            end
    end.

%% Dump and verify a `.aln` source file through AArch64 MIR at `-O1` or `-O2`.
% !caps: (!fs-ro !exec !try)
% -spec xav_a64_verify_lisp_rt(string(), string(), string(), string(), boolean(), list()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_a64_verify_lisp_rt(Comp, LispPath, Td, Tag, O2, RtTbls) ->
    Ap = xav_path_join(Td, (Tag ++ ".a64dump")),
    FnName = case al_truthy(O2) of
        true -> "xa-dump-air-a64-mir-o2-to";
        false -> "xa-dump-air-a64-mir-to"
    end,
    {values, OkD, MsgD} = xav_run_cmd([Comp, "--call", FnName, "--aln-file-arg", LispPath, "--arg", Ap], ("dump-a64 " ++ Tag)),
    case (OkD =:= nil orelse OkD =:= []) of
        true -> {values, nil, MsgD, 0, 0, 0};
        false -> xav_a64_verify_air_file_rt(Ap, RtTbls)
    end.

%% Dump and verify a Typed Alien-S `.aln` module file through AArch64 MIR.
% !caps: (!fs-ro !exec !try)
% -spec xav_a64_verify_s_lisp_rt(string(), string(), string(), string(), list()) -> {boolean(), string(), integer(), integer(), integer()}.
xav_a64_verify_s_lisp_rt(Comp, SPath, Td, Tag, RtTbls) ->
    Ap = xav_path_join(Td, (Tag ++ ".a64sdump")),
    {values, OkD, MsgD} = xav_run_cmd(
        [Comp, "--call", "xa-dump-air-a64-s-mir-to", "--aln-file-arg", SPath, "--arg", Ap],
        ("dump-a64-s " ++ Tag)
    ),
    case (OkD =:= nil orelse OkD =:= []) of
        true -> {values, nil, MsgD, 0, 0, 0};
        false -> xav_a64_verify_air_file_rt(Ap, RtTbls)
    end.

%% CLI `--arch aarch64 --file <aln>` mode: verify AArch64 MIR at both `-O1` and `-O2`.
% !caps: (!io !fs-ro !exec !try)
% -spec xav_a64_run_file_mode(xai_cfg_map(), string(), any()) -> integer().
xav_a64_run_file_mode(Cfg, Td, T0) ->
    Comp = maps:get("compiler", Cfg, nil),
    Lp = maps:get("file", Cfg, nil),
    Lbl = xav_file_label(Cfg),
    case (not al_truthy(xav_file_exists_p(Lp))) of
        true -> xav_finish(Td, T0, nil, ("source file not found: " ++ Lp));
        false ->
            RtTbls = xav_make_rt_tables_opts(maps:get("strict-unpriv", Cfg, nil)),
            {values, Ok1, M1, Af1, Mf1, Mi1} = xav_a64_verify_lisp_rt(Comp, Lp, Td, "file_a64_o1", nil, RtTbls),
            case (Ok1 =:= nil orelse Ok1 =:= []) of
                true -> xav_finish(Td, T0, nil, (Lbl ++ " (AArch64 -O1): " ++ M1));
                false ->
                    {values, Ok2, M2, Af2, Mf2, Mi2} = xav_a64_verify_lisp_rt(Comp, Lp, Td, "file_a64_o2", true, RtTbls),
                    case (Ok2 =:= nil orelse Ok2 =:= []) of
                        true -> xav_finish(Td, T0, nil, (Lbl ++ " (AArch64 -O2): " ++ M2));
                        false ->
                            xav_finish(
                                Td,
                                T0,
                                true,
                                ("file=" ++ Lbl ++ " a64-o1(air_fns=" ++ al_str(Af1) ++ ",mir_fns=" ++ al_str(Mf1) ++ ",mir_insts=" ++ al_str(Mi1) ++ ")" ++ " a64-o2(air_fns=" ++ al_str(Af2) ++ ",mir_fns=" ++ al_str(Mf2) ++ ",mir_insts=" ++ al_str(Mi2) ++ ")")
                            )
                    end
            end
    end.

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

